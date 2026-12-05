#include <precompiled_headers.hpp>
#include <platform/android/rotating_mesh/bindings.inc>
#include <platform/android/rotating_mesh/game_lut.hpp>
#include <half_types.hpp>


namespace rotating_mesh {

namespace {

constexpr char const *FRAGMENT_SHADER = "shaders/blinn_phong_lut.ps.spv";

constexpr size_t SPECULAR_ANGLE_SAMPLES = 512UZ;
constexpr size_t SPECULAR_EXPONENT_SAMPLES = 150UZ;
constexpr size_t SPECULAR_GENERATOR_THREADS = 4UZ;

constexpr size_t TEXTURE_COMMAND_BUFFERS = 7UZ;

} // end of anonymous namespace

//----------------------------------------------------------------------------------------------------------------------

GameLUT::GameLUT () noexcept:
    Game ( FRAGMENT_SHADER )
{
    // NOTHING
}

bool GameLUT::CreateMaterialDescriptorSetLayout ( android_vulkan::Renderer &renderer ) noexcept
{
    constexpr VkDescriptorSetLayoutBinding const materialBindings[] = {
        {
            .binding = BIND_DIFFUSE_TEXTURE,
            .descriptorType = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE,
            .descriptorCount = 1U,
            .stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT,
            .pImmutableSamplers = nullptr
        },
        {
            .binding = BIND_NORMAL_TEXTURE,
            .descriptorType = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE,
            .descriptorCount = 1U,
            .stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT,
            .pImmutableSamplers = nullptr
        },
        {
            .binding = BIND_LUT_TEXTURE,
            .descriptorType = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE,
            .descriptorCount = 1U,
            .stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT,
            .pImmutableSamplers = nullptr
        }
    };

    VkDescriptorSetLayoutCreateInfo dsInfo {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
        .pNext = nullptr,
        .flags = 0U,
        .bindingCount = static_cast<uint32_t> ( std::size ( materialBindings ) ),
        .pBindings = materialBindings
    };

    VkDevice device = renderer.GetDevice ();

    bool result = android_vulkan::Renderer::CheckVkResult (
        vkCreateDescriptorSetLayout ( device, &dsInfo, nullptr, &_materialDSLayout ),
        "GameLUT::CreateMaterialDescriptorSetLayout",
        "Can't create material descriptor set layout"
    );

    if ( !result ) [[unlikely]]
        return false;

    AV_SET_VULKAN_OBJECT_NAME ( device,
        _materialDSLayout,
        VK_OBJECT_TYPE_DESCRIPTOR_SET_LAYOUT,
        "Game::_materialDSLayout"
    )

    return true;
}

bool GameLUT::CreateDescriptorSet ( android_vulkan::Renderer &renderer ) noexcept
{
    size_t const materialEntries = MATERIAL_COUNT * 3UZ;

    VkDescriptorPoolSize poolSizes[] = {
        {
            .type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
            .descriptorCount = FIF_COUNT
        },
        {
            .type = VK_DESCRIPTOR_TYPE_SAMPLER,
            .descriptorCount = 1U,
        },
        {
            .type = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE,
            .descriptorCount = static_cast<uint32_t> ( materialEntries )
        }
    };

    VkDescriptorPoolCreateInfo const poolInfo
    {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
        .pNext = nullptr,
        .flags = 0U,
        .maxSets = static_cast<uint32_t> ( MATERIAL_COUNT ) + FIF_COUNT + 1U,
        .poolSizeCount = static_cast<uint32_t> ( std::size ( poolSizes ) ),
        .pPoolSizes = poolSizes
    };

    VkDevice device = renderer.GetDevice ();

    bool result = android_vulkan::Renderer::CheckVkResult (
        vkCreateDescriptorPool ( device, &poolInfo, nullptr, &_descriptorPool ),
        "GameLUT::CreateDescriptorSet",
        "Can't create descriptor pool"
    );

    if ( !result ) [[unlikely]]
        return false;

    AV_SET_VULKAN_OBJECT_NAME ( device, _descriptorPool, VK_OBJECT_TYPE_DESCRIPTOR_POOL, "Game::_descriptorPool" )

    VkDescriptorSetAllocateInfo setAllocateInfo
    {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
        .pNext = nullptr,
        .descriptorPool = _descriptorPool,
        .descriptorSetCount = 1U,
        .pSetLayouts = &_fixedDSLayout
    };

    result = android_vulkan::Renderer::CheckVkResult ( vkAllocateDescriptorSets ( device, &setAllocateInfo, &_fixedDS ),
        "GameLUT::CreateDescriptorSet",
        "Can't allocate descriptor set"
    );

    if ( !result ) [[unlikely]]
        return false;

    AV_SET_VULKAN_OBJECT_NAME ( device, _fixedDS, VK_OBJECT_TYPE_DESCRIPTOR_SET, "Fixed" )

    VkDescriptorImageInfo const samplerInfo {
        .sampler = _sampler,
        .imageView = VK_NULL_HANDLE,
        .imageLayout = VK_IMAGE_LAYOUT_UNDEFINED
    };

    VkWriteDescriptorSet const fixedWrite {
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .pNext = nullptr,
        .dstSet = _fixedDS,
        .dstBinding = BIND_SAMPLER,
        .dstArrayElement = 0U,
        .descriptorCount = 1U,
        .descriptorType = VK_DESCRIPTOR_TYPE_SAMPLER,
        .pImageInfo = &samplerInfo,
        .pBufferInfo = nullptr,
        .pTexelBufferView = nullptr
    };

    vkUpdateDescriptorSets ( device, 1U, &fixedWrite, 0U, nullptr );

    std::vector<VkDescriptorSetLayout> materialLayouts ( MATERIAL_COUNT, _materialDSLayout );
    setAllocateInfo.descriptorSetCount = static_cast<uint32_t> ( MATERIAL_COUNT );
    setAllocateInfo.pSetLayouts = materialLayouts.data ();

    result = android_vulkan::Renderer::CheckVkResult (
        vkAllocateDescriptorSets ( device, &setAllocateInfo, _materialDS ),
        "GameLUT::CreateDescriptorSet",
        "Can't allocate material descriptor sets"
    );

    if ( !result ) [[unlikely]]
        return false;

#if defined ( AV_ENABLE_VVL ) || defined ( AV_ENABLE_RENDERDOC )

    for ( size_t i = 0U; i < MATERIAL_COUNT; ++i )
        AV_SET_VULKAN_OBJECT_NAME ( device, _materialDS[ i ], VK_OBJECT_TYPE_DESCRIPTOR_SET, "Material #%zu", i )

#endif // AV_ENABLE_VVL || AV_ENABLE_RENDERDOC

    constexpr VkDescriptorImageInfo templateImageInfo {
        .sampler = VK_NULL_HANDLE,
        .imageView = VK_NULL_HANDLE,
        .imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL
    };

    std::vector<VkDescriptorImageInfo> imageInfo ( materialEntries, templateImageInfo );

    constexpr VkWriteDescriptorSet writeTemplate {
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .pNext = nullptr,
        .dstSet = VK_NULL_HANDLE,
        .dstBinding = 0U,
        .dstArrayElement = 0U,
        .descriptorCount = 1U,
        .descriptorType = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE,
        .pImageInfo = nullptr,
        .pBufferInfo = nullptr,
        .pTexelBufferView = nullptr
    };

    std::vector<VkWriteDescriptorSet> writes ( materialEntries, writeTemplate );

    for ( size_t i = 0UZ; i < MATERIAL_COUNT; ++i )
    {
        Drawcall& drawcall = _drawcalls[ i ];

        VkDescriptorSet ds = _materialDS[ i ];
        drawcall._descriptorSet = ds;

        size_t idx = i * 3UZ;
        VkDescriptorImageInfo &diffuseImage = imageInfo[ idx ];
        diffuseImage.imageView = drawcall._diffuse.GetImageView ();

        VkWriteDescriptorSet &materialDiffuseWrite = writes[ idx ];
        materialDiffuseWrite.dstSet = ds;
        materialDiffuseWrite.dstBinding = BIND_DIFFUSE_TEXTURE;
        materialDiffuseWrite.pImageInfo = &diffuseImage;

        VkDescriptorImageInfo &normalImage = imageInfo[ ++idx ];
        normalImage.imageView = drawcall._normal.GetImageView ();

        VkWriteDescriptorSet &materialNormalWrite = writes[ idx ];
        materialNormalWrite.dstSet = ds;
        materialNormalWrite.dstBinding = BIND_NORMAL_TEXTURE;
        materialNormalWrite.pImageInfo = &normalImage;

        VkDescriptorImageInfo &lutImage = imageInfo[ ++idx ];
        lutImage.imageView = _specularLUTTexture.GetImageView ();

        VkWriteDescriptorSet &materialLutWrite = writes[ idx ];
        materialLutWrite.dstSet = ds;
        materialLutWrite.dstBinding = BIND_LUT_TEXTURE;
        materialLutWrite.pImageInfo = &lutImage;
    }

    vkUpdateDescriptorSets ( device, static_cast<uint32_t> ( materialEntries ), writes.data (), 0U, nullptr );

    std::vector<VkDescriptorSetLayout> onceLayouts ( FIF_COUNT, _onceDSLayout );
    setAllocateInfo.descriptorSetCount = static_cast<uint32_t> ( FIF_COUNT );
    setAllocateInfo.pSetLayouts = onceLayouts.data ();

    return android_vulkan::Renderer::CheckVkResult (
        vkAllocateDescriptorSets ( device, &setAllocateInfo, _onceDS ),
        "GameLUT::CreateDescriptorSet",
        "Can't allocate once descriptor sets"
    );
}

bool GameLUT::LoadGPUContent ( android_vulkan::Renderer &renderer, VkCommandPool commandPool ) noexcept
{
    constexpr size_t commandBufferCount = TEXTURE_COMMAND_BUFFERS + MATERIAL_COUNT;
    VkCommandBuffer commandBuffers[ commandBufferCount ] {};

    VkCommandBufferAllocateInfo const allocateInfo
    {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .pNext = nullptr,
        .commandPool = commandPool,
        .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
        .commandBufferCount = static_cast<uint32_t> ( commandBufferCount )
    };

    bool result = android_vulkan::Renderer::CheckVkResult (
        vkAllocateCommandBuffers ( renderer.GetDevice (), &allocateInfo, commandBuffers ),
        "GameLUT::LoadGPUContent",
        "Can't allocate command buffers"
    );

    if ( !result || !CreateCommonTextures ( renderer, commandBuffers ) ) [[unlikely]]
        return false;

    if ( !CreateSpecularLUTTexture ( renderer, commandBuffers[ 6U ] ) ) [[unlikely]]
        return false;

    if ( !CreateMeshes ( renderer ) ) [[unlikely]]
        return false;

    result = android_vulkan::Renderer::CheckVkResult ( vkQueueWaitIdle ( renderer.GetQueue () ),
        "GameLUT::LoadGPUContent",
        "Can't run upload commands"
    );

    if ( !result ) [[unlikely]]
        return false;

    for ( auto &item : _drawcalls )
    {
        item._diffuse.FreeTransferResources ( renderer );
        item._normal.FreeTransferResources ( renderer );
    }

    _specularLUTTexture.FreeTransferResources ( renderer );

    vkFreeCommandBuffers ( renderer.GetDevice (), commandPool, allocateInfo.commandBufferCount, commandBuffers );
    return true;
}

void GameLUT::DestroyTextures ( android_vulkan::Renderer &renderer ) noexcept
{
    DestroySpecularLUTTexture ( renderer );
    Game::DestroyTextures ( renderer );
}

bool GameLUT::CreateSpecularLUTTexture ( android_vulkan::Renderer &renderer, VkCommandBuffer commandBuffer ) noexcept
{
    constexpr const size_t totalSamples = SPECULAR_ANGLE_SAMPLES * SPECULAR_EXPONENT_SAMPLES;

    std::vector<uint8_t> lutData ( totalSamples * sizeof ( android_vulkan::Half ) );
    auto *samples = reinterpret_cast<android_vulkan::Half *> ( lutData.data () );

    auto jobThread = [ samples ] ( size_t startIndex, size_t shininess ) {
        do
        {
            constexpr auto nextOffset = SPECULAR_GENERATOR_THREADS * SPECULAR_ANGLE_SAMPLES;
            constexpr auto convert = 1.0F / static_cast<const float> ( SPECULAR_ANGLE_SAMPLES );
            auto const s = static_cast<float> ( shininess );

            for ( size_t i = 0UZ; i < SPECULAR_ANGLE_SAMPLES; ++i )
                samples[ startIndex + i ] = std::pow ( static_cast<float> ( i ) * convert, s );

            shininess += static_cast<int> ( SPECULAR_GENERATOR_THREADS );
            startIndex += nextOffset;
        }
        while ( startIndex < totalSamples );
    };

    std::array<std::thread, SPECULAR_GENERATOR_THREADS> jobPool;

    for ( size_t i = 0UZ; i < SPECULAR_GENERATOR_THREADS; ++i )
        jobPool[ i ] = std::thread ( jobThread, i * SPECULAR_ANGLE_SAMPLES, i );

    for ( size_t i = 0UZ; i < SPECULAR_GENERATOR_THREADS; ++i )
        jobPool[ i ].join ();

    return
        _specularLUTTexture.UploadToStagingBuffer ( renderer,
            lutData.data (),
            lutData.size (),

            VkExtent2D
            {
                .width = static_cast<uint32_t> ( SPECULAR_ANGLE_SAMPLES ),
                .height = static_cast<uint32_t> ( SPECULAR_EXPONENT_SAMPLES )
            },

            VK_FORMAT_R16_SFLOAT,
            VK_IMAGE_USAGE_SAMPLED_BIT,
            false
        ) &&

        _specularLUTTexture.UploadToGPU ( renderer,
            commandBuffer,
            VK_ACCESS_SHADER_READ_BIT,
            VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
            VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
            false,
            VK_NULL_HANDLE
        );
}

void GameLUT::DestroySpecularLUTTexture ( android_vulkan::Renderer &renderer ) noexcept
{
    _specularLUTTexture.FreeResources ( renderer );
}

} // namespace rotating_mesh
