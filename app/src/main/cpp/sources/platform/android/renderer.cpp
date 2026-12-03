#include <precompiled_headers.hpp>
#include <av_assert.hpp>
#include <bitwise.hpp>
#include <file.hpp>
#include <logger.hpp>
#include <platform/android/core.hpp>
#include <renderer.hpp>
#include <trace.hpp>
#include <vulkan_utils.hpp>


namespace android_vulkan {

namespace {

constexpr Renderer::VulkanVersion VERSION
{
    ._major = 1U,
    ._minor = 1U,
    ._patch = 0U,
};

constexpr char const INDENT_2[] = "        ";

//----------------------------------------------------------------------------------------------------------------------

[[nodiscard]] bool CheckExtensionScalarBlockLayout ( VkPhysicalDevice physicalDevice,
    std::set<std::string> const &allExtensions,
    bool initLogs
) noexcept
{
    bool status = Renderer::CheckExtensionCommon ( allExtensions, VK_EXT_SCALAR_BLOCK_LAYOUT_EXTENSION_NAME, initLogs );

    if ( !status ) [[unlikely]]
        return false;

    VkPhysicalDeviceScalarBlockLayoutFeaturesEXT hardwareSupport
    {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SCALAR_BLOCK_LAYOUT_FEATURES_EXT,
        .pNext = nullptr,
        .scalarBlockLayout = VK_FALSE
    };

    VkPhysicalDeviceFeatures2 probe
    {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
        .pNext = &hardwareSupport,
        .features {}
    };

    vkGetPhysicalDeviceFeatures2 ( physicalDevice, &probe );
    status = hardwareSupport.scalarBlockLayout == VK_TRUE;

    if ( !initLogs )
        return status;

    if ( status ) [[likely]]
    {
        LogInfo ( "%sOK: scalarBlockLayout", INDENT_2 );
        return true;
    }

    LogError ( "%sFAIL: scalarBlockLayout", INDENT_2 );
    return false;
}

[[nodiscard]] bool CheckExtensionShaderFloat16Int8 ( VkPhysicalDevice physicalDevice,
    std::set<std::string> const &allExtensions,
    bool initLogs
) noexcept
{
    bool status = Renderer::CheckExtensionCommon ( allExtensions, VK_KHR_SHADER_FLOAT16_INT8_EXTENSION_NAME, initLogs );

    if ( !status ) [[unlikely]]
        return false;

    VkPhysicalDeviceFloat16Int8FeaturesKHR hardwareSupport
    {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FLOAT16_INT8_FEATURES_KHR,
        .pNext = nullptr,
        .shaderFloat16 = VK_FALSE,
        .shaderInt8 = VK_FALSE
    };

    VkPhysicalDeviceFeatures2 probe
    {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
        .pNext = &hardwareSupport,
        .features {}
    };

    vkGetPhysicalDeviceFeatures2 ( physicalDevice, &probe );
    status = hardwareSupport.shaderFloat16 == VK_TRUE;

    if ( !initLogs )
        return status;

    if ( status ) [[likely]]
    {
        LogInfo ( "%sOK: shaderFloat16", INDENT_2 );
        return true;
    }

    LogError ( "%sFAIL: shaderFloat16", INDENT_2 );
    return false;
}

} // end of anonymous namespace

//----------------------------------------------------------------------------------------------------------------------

bool Renderer::CreateShader ( VkShaderModule &shader,
    std::string &&shaderFile,
    char const *errorMessage
) const noexcept
{
    File vertexShader ( shaderFile );

    if ( !vertexShader.LoadContent () ) [[unlikely]]
        return false;

    std::vector<uint8_t> const &spirV = vertexShader.GetContent ();

    VkShaderModuleCreateInfo const shaderModuleCreateInfo
    {
        .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
        .pNext = nullptr,
        .flags = 0U,
        .codeSize = spirV.size (),
        .pCode = reinterpret_cast<uint32_t const *> ( spirV.data () )
    };

    return CheckVkResult ( vkCreateShaderModule ( _device, &shaderModuleCreateInfo, nullptr, &shader ),
        "Renderer::CreateShader",
        errorMessage
    );
}

void Renderer::MakeVulkanMemorySnapshot () noexcept
{
    AV_TRACE ( "Vulkan memory snapshot" )
    _memoryAllocator.MakeSnapshot ( Core::GetCacheDirectory ().c_str () );
}

bool Renderer::DeployNativeSurface ( WindowHandle nativeWindow ) noexcept
{
    VkAndroidSurfaceCreateInfoKHR const androidSurfaceCreateInfoKHR
    {
        .sType = VK_STRUCTURE_TYPE_ANDROID_SURFACE_CREATE_INFO_KHR,
        .pNext = nullptr,
        .flags = 0U,
        .window = reinterpret_cast<ANativeWindow *> ( nativeWindow )
    };

    return CheckVkResult (
        vkCreateAndroidSurfaceKHR ( _instance, &androidSurfaceCreateInfoKHR, nullptr, &_surface ),
        "Renderer::DeployNativeSurface",
        "Can't create Vulkan surface"
    );
}

bool Renderer::SelectTargetHardware ( std::string_view const &/*userGPU*/ ) noexcept
{
    // Find physical device with graphic and compute queues.

    constexpr auto target = static_cast<VkFlags> (
        AV_VK_FLAG ( VK_QUEUE_COMPUTE_BIT ) | AV_VK_FLAG ( VK_QUEUE_GRAPHICS_BIT )
    );

    for ( auto const &device : _physicalDeviceInfo )
    {
        auto const &queueFamilyInfo = device.second._queueFamilyInfo;
        size_t const count = queueFamilyInfo.size ();

        for ( size_t i = 0U; i < count; ++i )
        {
            VkFlags const queueFamilyFlags = queueFamilyInfo[ i ].first;

            if ( ( queueFamilyFlags & target ) != target )
                continue;

            VkPhysicalDevice physicalDevice = device.first;
            _physicalDevice = physicalDevice;
            vkGetPhysicalDeviceMemoryProperties ( physicalDevice, &_physicalDeviceMemoryProperties );
            _queueFamilyIndex = static_cast<uint32_t> ( i );
            return true;
        }
    }

    LogError ( "Renderer::SelectTargetHardware - Can't find target hardware!" );
    return false;
}

#ifdef AV_ENABLE_VVL

void Renderer::DeployValidationFeatures ( VkInstanceCreateInfo &instanceCreateInfo,
    VkLayerSettingsCreateInfoEXT &vvlSettings,
    VkValidationFeaturesEXT &validationInfo,
    VkDebugUtilsMessengerCreateInfoEXT const &debugCallback
) noexcept
{
    // [2024/08/28] Starting from VVL v1.3.290 3ffe98fe2781166df58903c18a71af7b717365aa
    // it's needed to additionaly activate 'syncval_shader_accesses_heuristic' to use sync validation.
    // See https://github.com/KhronosGroup/Vulkan-ValidationLayers/issues/8467
    constexpr static char const *const vvlLayerName = "VK_LAYER_KHRONOS_validation";
    constexpr static VkBool32 enable = VK_TRUE;

    // [2026/06/23] From <VVL repo>/layers/layer_options.cpp
    constexpr static VkLayerSettingEXT const vvlChecks[] =
    {
        {
            .pLayerName = vvlLayerName,
            .pSettingName = "syncval_full_validation",
            .type = VK_LAYER_SETTING_TYPE_BOOL32_EXT,
            .valueCount = 1U,
            .pValues = &enable
        },
        {
            .pLayerName = vvlLayerName,
            .pSettingName = "syncval_record_time_validation",
            .type = VK_LAYER_SETTING_TYPE_BOOL32_EXT,
            .valueCount = 1U,
            .pValues = &enable
        },
        {
            .pLayerName = vvlLayerName,
            .pSettingName = "syncval_shader_accesses_heuristic",
            .type = VK_LAYER_SETTING_TYPE_BOOL32_EXT,
            .valueCount = 1U,
            .pValues = &enable
        },
        {
            .pLayerName = vvlLayerName,
            .pSettingName = "syncval_load_op_after_store_op_validation",
            .type = VK_LAYER_SETTING_TYPE_BOOL32_EXT,
            .valueCount = 1U,
            .pValues = &enable
        },
        {
            .pLayerName = vvlLayerName,
            .pSettingName = "syncval_message_extra_properties",
            .type = VK_LAYER_SETTING_TYPE_BOOL32_EXT,
            .valueCount = 1U,
            .pValues = &enable
        }
    };

    vvlSettings =
    {
        .sType = VK_STRUCTURE_TYPE_LAYER_SETTINGS_CREATE_INFO_EXT,
        .pNext = &debugCallback,
        .settingCount = static_cast<uint32_t> ( std::size( vvlChecks ) ),
        .pSettings = vvlChecks
    };

    // [2022/07/26] GPU assisted validation is impossible on MALI G76 (driver 26) due to lack of required
    // feature - VkPhysicalDeviceFeatures::vertexPipelineStoresAndAtomics.
    constexpr static VkValidationFeatureEnableEXT const features[] =
    {
        VK_VALIDATION_FEATURE_ENABLE_BEST_PRACTICES_EXT,
        VK_VALIDATION_FEATURE_ENABLE_SYNCHRONIZATION_VALIDATION_EXT
    };

    validationInfo =
    {
        .sType = VK_STRUCTURE_TYPE_VALIDATION_FEATURES_EXT,
        .pNext = &vvlSettings,
        .enabledValidationFeatureCount = static_cast<uint32_t> ( std::size ( features ) ),
        .pEnabledValidationFeatures = features,
        .disabledValidationFeatureCount = 0U,
        .pDisabledValidationFeatures = nullptr
    };

    instanceCreateInfo.pNext = &validationInfo;
    instanceCreateInfo.enabledLayerCount = 1U;
    instanceCreateInfo.ppEnabledLayerNames = &vvlLayerName;
}

#endif // AV_ENABLE_VVL

std::span<char const *const> Renderer::GetDeviceExtensions () noexcept
{
    constexpr static char const *extensions[] =
    {
        VK_EXT_SCALAR_BLOCK_LAYOUT_EXTENSION_NAME,
        VK_KHR_CREATE_RENDERPASS_2_EXTENSION_NAME,
        VK_KHR_SEPARATE_DEPTH_STENCIL_LAYOUTS_EXTENSION_NAME,
        VK_KHR_SHADER_FLOAT16_INT8_EXTENSION_NAME,
        VK_KHR_SHADER_FLOAT_CONTROLS_EXTENSION_NAME,
        VK_KHR_SPIRV_1_4_EXTENSION_NAME,
        VK_KHR_SWAPCHAIN_EXTENSION_NAME
    };

    return extensions;
}

std::span<char const *const> Renderer::GetInstanceExtensions () noexcept
{

    constexpr static char const *extensions[] =
    {

#ifdef AV_ENABLE_VVL

        VK_EXT_DEBUG_UTILS_EXTENSION_NAME,

#endif // AV_ENABLE_VVL

        VK_KHR_ANDROID_SURFACE_EXTENSION_NAME,
        VK_KHR_SURFACE_EXTENSION_NAME
    };

    return extensions;
}

bool Renderer::CheckRequiredFeatures ( std::vector<std::string> const &deviceExtensions ) noexcept
{
    VkPhysicalDeviceVulkan11Features features11
    {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES,
        .pNext = nullptr,
        .storageBuffer16BitAccess = VK_FALSE,
        .uniformAndStorageBuffer16BitAccess = VK_FALSE,
        .storagePushConstant16 = VK_FALSE,
        .storageInputOutput16 = VK_FALSE,
        .multiview = VK_FALSE,
        .multiviewGeometryShader = VK_FALSE,
        .multiviewTessellationShader = VK_FALSE,
        .variablePointersStorageBuffer = VK_FALSE,
        .variablePointers = VK_FALSE,
        .protectedMemory = VK_FALSE,
        .samplerYcbcrConversion = VK_FALSE,
        .shaderDrawParameters = VK_FALSE
    };

    VkPhysicalDeviceFeatures2 probe
    {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
        .pNext = &features11,
        .features {}
    };

    vkGetPhysicalDeviceFeatures2 ( _physicalDevice, &probe );
    VkPhysicalDeviceFeatures const &features = probe.features;

    std::set<std::string> allExtensions;
    allExtensions.insert ( deviceExtensions.cbegin (), deviceExtensions.cend () );

    if ( _initLogs )
        LogInfo ( ">>> Checking required device features..." );

    // Note bitwise '&' is intentional. All checks must be done to view whole picture.

    return AV_BITWISE ( CheckExtensionScalarBlockLayout ( _physicalDevice, allExtensions, _initLogs ) ) &
        AV_BITWISE ( CheckExtensionShaderFloat16Int8 ( _physicalDevice, allExtensions, _initLogs ) ) &
        AV_BITWISE ( CheckExtensionCommon ( allExtensions, VK_KHR_CREATE_RENDERPASS_2_EXTENSION_NAME, _initLogs ) ) &

        AV_BITWISE (
            CheckExtensionCommon ( allExtensions,
                VK_KHR_SEPARATE_DEPTH_STENCIL_LAYOUTS_EXTENSION_NAME,
                _initLogs
            )
        ) &

        AV_BITWISE ( CheckExtensionCommon ( allExtensions, VK_KHR_SHADER_FLOAT_CONTROLS_EXTENSION_NAME, _initLogs ) ) &
        AV_BITWISE ( CheckExtensionCommon ( allExtensions, VK_KHR_SPIRV_1_4_EXTENSION_NAME, _initLogs ) ) &
        AV_BITWISE ( CheckExtensionCommon ( allExtensions, VK_KHR_SWAPCHAIN_EXTENSION_NAME, _initLogs ) ) &
        AV_BITWISE ( CheckFeature ( features.fullDrawIndexUint32, "fullDrawIndexUint32", _initLogs ) );
        AV_BITWISE ( CheckFeature ( features.shaderInt16, "shaderInt16", _initLogs ) );
        AV_BITWISE ( CheckFeature ( features.textureCompressionASTC_LDR, "textureCompressionASTC_LDR", _initLogs ) );
        AV_BITWISE ( CheckFeature ( features11.multiview, "multiview", _initLogs ) );
}

void Renderer::GetPlatformFeatureProperties () noexcept
{
    // NOTHING
}

std::span<std::pair<VkFormat, char const *const> const> Renderer::GetRequiredFormats () noexcept
{
    constexpr static std::pair<VkFormat, char const *const> const formats[] =
    {
        { VK_FORMAT_A2R10G10B10_UNORM_PACK32, "VK_FORMAT_A2R10G10B10_UNORM_PACK32" },
        { VK_FORMAT_ASTC_6x6_SRGB_BLOCK, "VK_FORMAT_ASTC_6x6_SRGB_BLOCK" },
        { VK_FORMAT_ASTC_6x6_UNORM_BLOCK, "VK_FORMAT_ASTC_6x6_UNORM_BLOCK" },
        { VK_FORMAT_D16_UNORM, "VK_FORMAT_D16_UNORM" },
        { VK_FORMAT_D24_UNORM_S8_UINT, "VK_FORMAT_D24_UNORM_S8_UINT" },
        { VK_FORMAT_D32_SFLOAT, "VK_FORMAT_D32_SFLOAT" },
        { VK_FORMAT_R16_SFLOAT, "VK_FORMAT_R16_SFLOAT" },
        { VK_FORMAT_R16G16B16A16_SFLOAT, "VK_FORMAT_R16G16B16A16_SFLOAT" },
        { VK_FORMAT_R8_SRGB, "VK_FORMAT_R8_SRGB" },
        { VK_FORMAT_R8_UNORM, "VK_FORMAT_R8_UNORM" },
        { VK_FORMAT_R8G8B8A8_SRGB, "VK_FORMAT_R8G8B8A8_SRGB" },
        { VK_FORMAT_R8G8B8A8_UNORM, "VK_FORMAT_R8G8B8A8_UNORM" },
        { VK_FORMAT_S8_UINT, "VK_FORMAT_S8_UINT" },
        { VK_FORMAT_X8_D24_UNORM_PACK32, "VK_FORMAT_X8_D24_UNORM_PACK32" }
    };

    return formats;
}

VkPhysicalDeviceFeatures2 Renderer::GetRequiredPhysicalDeviceFeatures () noexcept
{
    constexpr static VkPhysicalDeviceSeparateDepthStencilLayoutsFeatures separateDSLayoutFeatures
    {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SEPARATE_DEPTH_STENCIL_LAYOUTS_FEATURES,
        .pNext = nullptr,
        .separateDepthStencilLayouts = VK_TRUE
    };

    constexpr static VkPhysicalDeviceFloat16Int8FeaturesKHR float16Int8Features
    {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FLOAT16_INT8_FEATURES_KHR,
        .pNext = const_cast<VkPhysicalDeviceSeparateDepthStencilLayoutsFeatures *> ( &separateDSLayoutFeatures ),
        .shaderFloat16 = VK_TRUE,
        .shaderInt8 = VK_FALSE
    };

    constexpr static VkPhysicalDeviceScalarBlockLayoutFeaturesEXT scalarBlockFeatures
    {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SCALAR_BLOCK_LAYOUT_FEATURES_EXT,
        .pNext = const_cast<VkPhysicalDeviceFloat16Int8FeaturesKHR *> ( &float16Int8Features ),
        .scalarBlockLayout = VK_TRUE
    };

    constexpr static VkPhysicalDeviceVulkan11Features features11
    {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES,
        .pNext = const_cast<VkPhysicalDeviceScalarBlockLayoutFeaturesEXT *> ( &scalarBlockFeatures ),
        .storageBuffer16BitAccess = VK_FALSE,
        .uniformAndStorageBuffer16BitAccess = VK_FALSE,
        .storagePushConstant16 = VK_FALSE,
        .storageInputOutput16 = VK_FALSE,
        .multiview = VK_TRUE,
        .multiviewGeometryShader = VK_FALSE,
        .multiviewTessellationShader = VK_FALSE,
        .variablePointersStorageBuffer = VK_FALSE,
        .variablePointers = VK_FALSE,
        .protectedMemory = VK_FALSE,
        .samplerYcbcrConversion = VK_FALSE,
        .shaderDrawParameters = VK_FALSE
    };

    return
    {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
        .pNext = const_cast<VkPhysicalDeviceVulkan11Features *> ( &features11 ),

        .features
        {
            .robustBufferAccess = VK_FALSE,
            .fullDrawIndexUint32 = VK_TRUE,
            .imageCubeArray = VK_FALSE,
            .independentBlend = VK_FALSE,
            .geometryShader = VK_FALSE,
            .tessellationShader = VK_FALSE,
            .sampleRateShading = VK_FALSE,
            .dualSrcBlend = VK_FALSE,
            .logicOp = VK_FALSE,
            .multiDrawIndirect = VK_FALSE,
            .drawIndirectFirstInstance = VK_FALSE,
            .depthClamp = VK_FALSE,
            .depthBiasClamp = VK_FALSE,
            .fillModeNonSolid = VK_FALSE,
            .depthBounds = VK_FALSE,
            .wideLines = VK_FALSE,
            .largePoints = VK_FALSE,
            .alphaToOne = VK_FALSE,
            .multiViewport = VK_FALSE,
            .samplerAnisotropy = VK_FALSE,
            .textureCompressionETC2 = VK_FALSE,
            .textureCompressionASTC_LDR = VK_TRUE,
            .textureCompressionBC = VK_FALSE,
            .occlusionQueryPrecise = VK_FALSE,
            .pipelineStatisticsQuery = VK_FALSE,
            .vertexPipelineStoresAndAtomics = VK_FALSE,
            .fragmentStoresAndAtomics = VK_FALSE,
            .shaderTessellationAndGeometryPointSize = VK_FALSE,
            .shaderImageGatherExtended = VK_FALSE,
            .shaderStorageImageExtendedFormats = VK_FALSE,
            .shaderStorageImageMultisample = VK_FALSE,
            .shaderStorageImageReadWithoutFormat = VK_FALSE,
            .shaderStorageImageWriteWithoutFormat = VK_FALSE,
            .shaderUniformBufferArrayDynamicIndexing = VK_FALSE,
            .shaderSampledImageArrayDynamicIndexing = VK_FALSE,
            .shaderStorageBufferArrayDynamicIndexing = VK_FALSE,
            .shaderStorageImageArrayDynamicIndexing = VK_FALSE,
            .shaderClipDistance = VK_FALSE,
            .shaderCullDistance = VK_FALSE,
            .shaderFloat64 = VK_FALSE,
            .shaderInt64 = VK_FALSE,
            .shaderInt16 = VK_TRUE,
            .shaderResourceResidency = VK_FALSE,
            .shaderResourceMinLod = VK_FALSE,
            .sparseBinding = VK_FALSE,
            .sparseResidencyBuffer = VK_FALSE,
            .sparseResidencyImage2D = VK_FALSE,
            .sparseResidencyImage3D = VK_FALSE,
            .sparseResidency2Samples = VK_FALSE,
            .sparseResidency4Samples = VK_FALSE,
            .sparseResidency8Samples = VK_FALSE,
            .sparseResidency16Samples = VK_FALSE,
            .sparseResidencyAliased = VK_FALSE,
            .variableMultisampleRate = VK_FALSE,
            .inheritedQueries = VK_FALSE
        }
    };
}

Renderer::VulkanVersion Renderer::GetRequiredVulkanVersion () noexcept
{
    return VERSION;
}

VkImageUsageFlags Renderer::GetSwapchainUsage () noexcept
{
    return VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
}

} // namespace android_vulkan
