#include <precompiled_headers.hpp>
#include <av_assert.hpp>
#include <platform/android/pbr/uma_uniform_buffer.hpp>
#include <vulkan_utils.hpp>


namespace pbr {

size_t UMAUniformBuffer::GetAvailableItemCount () const noexcept
{
    return _itemCount - _index;
}

void UMAUniformBuffer::Push ( void const *item, size_t size ) noexcept
{
    std::memcpy ( _data + ( _index++ ) * _bufferInfo._stepSize, item, size );
}

UMAUniformBuffer::BufferInfo const &UMAUniformBuffer::GetBufferInfo () noexcept
{
    return _bufferInfo;
}

void UMAUniformBuffer::Reset () noexcept
{
    _index = 0UZ;
}

bool UMAUniformBuffer::Init ( android_vulkan::Renderer &renderer,
    eUniformSize size,
    size_t itemSize,
    [[maybe_unused]] char const *name
) noexcept
{
    AV_ASSERT ( itemSize > 0UZ )
    AV_ASSERT ( itemSize <= renderer.GetMaxUniformBufferRange () )

    constexpr size_t kilobytesToBytesShift = 10UZ;
    size_t const bufferSize = static_cast<size_t> ( size ) << kilobytesToBytesShift;

    VkBufferCreateInfo const bufferCreateInfo
    {
        .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        .pNext = nullptr,
        .flags = 0U,
        .size = static_cast<VkDeviceSize> ( bufferSize ),
        .usage = VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
        .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
        .queueFamilyIndexCount = 0U,
        .pQueueFamilyIndices = nullptr
    };

    VkDevice device = renderer.GetDevice ();

    bool result = android_vulkan::Renderer::CheckVkResult (
        vkCreateBuffer ( device, &bufferCreateInfo, nullptr, &_bufferInfo._buffer ),
        "pbr::UMAUniformBuffer::Init",
        "Can't create uniform buffer"
    );

    if ( !result ) [[unlikely]]
        return false;

    AV_SET_VULKAN_OBJECT_NAME ( device, _bufferInfo._buffer, VK_OBJECT_TYPE_BUFFER, "UMA uniform buffer (%s)", name )

    VkMemoryRequirements requirements;
    vkGetBufferMemoryRequirements ( device, _bufferInfo._buffer, &requirements );

    constexpr VkMemoryPropertyFlags memoryFlags = AV_VK_FLAG ( VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT ) |
        AV_VK_FLAG ( VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT ) |
        AV_VK_FLAG ( VK_MEMORY_PROPERTY_HOST_CACHED_BIT );

    void *ptr;

    result = renderer.TryAllocateMemory ( _bufferInfo._memory,
            _bufferInfo._offset,
            requirements,
            memoryFlags,
            "Can't allocate GPU memory (pbr::UMAUniformBuffer::Init)"
        ) &&

        android_vulkan::Renderer::CheckVkResult (
            vkBindBufferMemory ( device, _bufferInfo._buffer, _bufferInfo._memory, _bufferInfo._offset ),
            "pbr::UMAUniformBuffer::Init",
            "Can't bind memory"
        ) &&

        renderer.MapMemory ( ptr,
            _bufferInfo._memory,
            _bufferInfo._offset,
            "pbr::UMAUniformBuffer::Init",
            "Can't map memory"
        );

    if ( !result ) [[unlikely]]
        return false;

    _data = static_cast<uint8_t *> ( ptr );
    size_t const nonCoherentAtomSize = renderer.GetNonCoherentAtomSize ();
    size_t const minUniformBufferOffsetAlignment = renderer.GetMinUniformBufferOffsetAlignment ();
    size_t alignment;

    if ( nonCoherentAtomSize != 0UZ && minUniformBufferOffsetAlignment != 0UZ ) [[likely]]
    {
        alignment = std::lcm ( nonCoherentAtomSize, minUniformBufferOffsetAlignment );
    }
    else
    {
        size_t const cases[] = { std::max ( nonCoherentAtomSize, minUniformBufferOffsetAlignment ), itemSize };
        alignment = cases[ static_cast<size_t> ( cases[ 0UZ ] == 0UZ ) ];
    }

    size_t const alpha = itemSize - 1U;
    _bufferInfo._stepSize = alpha + alignment - ( alpha % alignment );
    _itemCount = bufferSize / _bufferInfo._stepSize;

    return true;
}

void UMAUniformBuffer::Destroy ( android_vulkan::Renderer &renderer ) noexcept
{
    if ( _bufferInfo._buffer != VK_NULL_HANDLE ) [[likely]]
    {
        vkDestroyBuffer ( renderer.GetDevice (), _bufferInfo._buffer, nullptr );
        _bufferInfo._buffer = VK_NULL_HANDLE;
    }

    if ( _bufferInfo._memory == VK_NULL_HANDLE ) [[unlikely]]
        return;

    if ( _data ) [[likely]]
    {
        renderer.UnmapMemory ( _bufferInfo._memory );
        _data = nullptr;
    }

    renderer.FreeMemory ( _bufferInfo._memory, _bufferInfo._offset );
    _bufferInfo._memory = VK_NULL_HANDLE;
    _bufferInfo._offset = 0UZ;
}

} // namespace pbr
