#include <precompiled_headers.hpp>
#include <pbr/fif_count.hpp>
#include <platform/android/pbr/skin.inc>
#include <platform/android/pbr/skin_pool.hpp>
#include <renderer.hpp>
#include <vulkan_utils.hpp>


namespace pbr {

namespace {

constexpr size_t BARRIER_PER_SET = 2UZ;
constexpr size_t BIND_PER_SET = 6UZ;

constexpr size_t MAX_SKIN_MESHES_PER_FRAME = 8096UZ;
constexpr size_t SKIN_MESHES = FIF_COUNT * MAX_SKIN_MESHES_PER_FRAME;

} // end of anonymous namespace

//----------------------------------------------------------------------------------------------------------------------

VkDescriptorSet SkinPool::Acquire () noexcept
{
    VkDescriptorSet set = _descriptorSets[ _itemReadIndex ];
    _itemReadIndex = ( _itemReadIndex + 1UZ ) % SKIN_MESHES;
    return set;
}

bool SkinPool::Init ( VkDevice device ) noexcept
{
    constexpr size_t totalBuffers = SKIN_MESHES * BIND_PER_SET;

    VkDescriptorPoolSize const poolSizes[] =
    {
        {
            .type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
            .descriptorCount = static_cast<uint32_t> ( totalBuffers )
        }
    };

    VkDescriptorPoolCreateInfo const poolInfo
    {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
        .pNext = nullptr,
        .flags = 0U,
        .maxSets = static_cast<uint32_t> ( SKIN_MESHES ),
        .poolSizeCount = static_cast<uint32_t> ( std::size ( poolSizes ) ),
        .pPoolSizes = poolSizes
    };

    bool result = android_vulkan::Renderer::CheckVkResult (
        vkCreateDescriptorPool ( device, &poolInfo, nullptr, &_descriptorPool ),
        "pbr::SkinPool::Init",
        "Can't create descriptor pool"
    );

    if ( !result ) [[unlikely]]
        return false;

    AV_SET_VULKAN_OBJECT_NAME ( device, _descriptorPool, VK_OBJECT_TYPE_DESCRIPTOR_POOL, "Skin pool" )

    if ( !_layout.Init ( device ) ) [[unlikely]]
        return false;

    _descriptorSets.resize ( SKIN_MESHES );
    VkDescriptorSet *descriptorSets = _descriptorSets.data ();
    std::vector<VkDescriptorSetLayout> const layouts ( SKIN_MESHES, _layout.GetLayout () );

    VkDescriptorSetAllocateInfo const allocateInfo
    {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
        .pNext = nullptr,
        .descriptorPool = _descriptorPool,
        .descriptorSetCount = poolInfo.maxSets,
        .pSetLayouts = layouts.data ()
    };

    result = android_vulkan::Renderer::CheckVkResult (
        vkAllocateDescriptorSets ( device, &allocateInfo, descriptorSets ),
        "pbr::SkinPool::Init",
        "Can't allocate descriptor sets"
    );

    if ( !result ) [[unlikely]]
        return false;

#if defined ( AV_ENABLE_VVL ) || defined ( AV_ENABLE_RENDERDOC )

    for ( size_t i = 0U; i < SKIN_MESHES; ++i )
        AV_SET_VULKAN_OBJECT_NAME ( device, descriptorSets[ i ], VK_OBJECT_TYPE_DESCRIPTOR_SET, "Skin #%zu", i )

#endif // AV_ENABLE_VVL || AV_ENABLE_RENDERDOC

    // Initialize all immutable constant fields.

    constexpr VkDescriptorBufferInfo buffer
    {
        .buffer = VK_NULL_HANDLE,
        .offset = 0UZ,
        .range = 0UZ
    };

    _bufferInfo.resize ( totalBuffers, buffer );
    VkDescriptorBufferInfo *bufferInfo = _bufferInfo.data ();

    constexpr VkWriteDescriptorSet writeSet
    {
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .pNext = nullptr,
        .dstSet = VK_NULL_HANDLE,
        .dstBinding = 0U,
        .dstArrayElement = 0U,
        .descriptorCount = 1U,
        .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
        .pImageInfo = nullptr,
        .pBufferInfo = nullptr,
        .pTexelBufferView = nullptr
    };

    _writeSets.resize ( totalBuffers, writeSet );
    VkWriteDescriptorSet *writeSets = _writeSets.data ();

    const auto assign = [ &writeSets, &bufferInfo ] ( VkDescriptorSet set, size_t bind ) noexcept {
        VkWriteDescriptorSet &pose = writeSets[ bind ];
        pose.dstSet = set;
        pose.dstBinding = bind;
        pose.pBufferInfo = bufferInfo + bind;
    };

    for ( size_t i = 0UZ; i < SKIN_MESHES; ++i )
    {
        VkDescriptorSet set = descriptorSets[ i ];

        assign ( set, BIND_POSE );
        assign ( set, BIND_REFERENCE_POSITIONS );
        assign ( set, BIND_REFERENCE_REST );
        assign ( set, BIND_SKIN_VERTICES );
        assign ( set, BIND_SKIN_POSITIONS );
        assign ( set, BIND_SKIN_REST );

        writeSets += BIND_PER_SET;
        bufferInfo += BIND_PER_SET;
    }

    // Now all what is needed to do is to init "_bufferInfo::buffer" and "_bufferInfo::range".
    // Then to invoke vkUpdateDescriptorSets.

    constexpr VkBufferMemoryBarrier barrier
    {
        .sType = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER,
        .pNext = nullptr,
        .srcAccessMask = AV_VK_FLAG ( VK_ACCESS_VERTEX_ATTRIBUTE_READ_BIT ) | AV_VK_FLAG ( VK_ACCESS_SHADER_WRITE_BIT ),
        .dstAccessMask = AV_VK_FLAG ( VK_ACCESS_VERTEX_ATTRIBUTE_READ_BIT ) | AV_VK_FLAG ( VK_ACCESS_SHADER_WRITE_BIT ),
        .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .buffer = VK_NULL_HANDLE,
        .offset = 0UZ,
        .size = 0UZ
    };

    constexpr size_t barrierCount = SKIN_MESHES * BARRIER_PER_SET;
    _barriers.resize ( barrierCount, barrier );

    // Now all what is needed to do is to init "_barriers::buffer" and "_barriers::size".
    // Then to invoke vkCmdPipelineBarrier.

    _itemBaseIndex = 0UZ;
    _itemReadIndex = 0UZ;
    _itemWriteIndex = 0UZ;
    _itemWritten = 0UZ;

    return true;
}

void SkinPool::Destroy ( VkDevice device ) noexcept
{
    _layout.Destroy ( device );

    if ( _descriptorPool != VK_NULL_HANDLE )
    {
        vkDestroyDescriptorPool ( device, _descriptorPool, nullptr );
        _descriptorPool = VK_NULL_HANDLE;
    }

    constexpr auto clean = [] ( auto &vector ) noexcept {
        vector.clear ();
        vector.shrink_to_fit ();
    };

    clean ( _barriers );
    clean ( _bufferInfo );
    clean ( _descriptorSets );
    clean ( _writeSets );
}

void SkinPool::Push ( android_vulkan::BufferInfo const &pose,
    android_vulkan::BufferInfo const &skin,
    android_vulkan::MeshBufferInfo const &referenceMesh,
    VkBuffer skinMeshBuffer
) noexcept
{
    VkDescriptorBufferInfo *buffers = _bufferInfo.data ();
    size_t const baseBufferInfoIdx = _itemWriteIndex * BIND_PER_SET;

    buffers[ baseBufferInfoIdx + BIND_POSE ] =
    {
        .buffer = pose._buffer,
        .offset = 0UZ,
        .range = pose._range
    };

    buffers[ baseBufferInfoIdx + BIND_SKIN_VERTICES ] =
    {
        .buffer = skin._buffer,
        .offset = 0UZ,
        .range = skin._range
    };

    VkBuffer referenceBuffer = referenceMesh._buffer;

    VkDeviceSize const positionOffset = referenceMesh._vertexDataOffsets[ 0UZ ];
    VkDeviceSize const positionRange = referenceMesh._vertexDataRanges[ 0UZ ];

    VkDeviceSize const restOffset = referenceMesh._vertexDataOffsets[ 1UZ ];
    VkDeviceSize const restRange = referenceMesh._vertexDataRanges[ 1UZ ];

    buffers[ baseBufferInfoIdx + BIND_REFERENCE_POSITIONS ] =
    {
        .buffer = referenceBuffer,
        .offset = positionOffset,
        .range = positionRange
    };

    buffers[ baseBufferInfoIdx + BIND_REFERENCE_REST ] =
    {
        .buffer = referenceBuffer,
        .offset = restOffset,
        .range = restRange
    };


    buffers[ baseBufferInfoIdx + BIND_SKIN_POSITIONS ] =
    {
        .buffer = skinMeshBuffer,
        .offset = positionOffset,
        .range = positionRange
    };

    buffers[ baseBufferInfoIdx + BIND_SKIN_REST ] =
    {
        .buffer = skinMeshBuffer,
        .offset = restOffset,
        .range = restRange
    };

    size_t baseBarrierIdx = _itemWriteIndex * BARRIER_PER_SET;
    VkBufferMemoryBarrier &positionBarrier = _barriers[ baseBarrierIdx++ ];
    positionBarrier.buffer = skinMeshBuffer;
    positionBarrier.offset = positionOffset;
    positionBarrier.size = positionRange;

    VkBufferMemoryBarrier &restBarrier = _barriers[ baseBarrierIdx ];
    restBarrier.buffer = skinMeshBuffer;
    restBarrier.offset = restOffset;
    restBarrier.size = restRange;

    _itemWriteIndex = ( _itemWriteIndex + 1UZ ) % SKIN_MESHES;
    ++_itemWritten;
}

void SkinPool::SubmitPipelineBarriers ( VkCommandBuffer commandBuffer ) noexcept
{
    size_t const idx = _itemBaseIndex + _itemWritten;
    size_t const cases[] = { 0UZ, idx - SKIN_MESHES };
    size_t const more = cases[ static_cast<size_t> ( idx > SKIN_MESHES ) ];
    size_t const available = _itemWritten - more;

    VkBufferMemoryBarrier const *barriers = _barriers.data ();

    constexpr VkPipelineStageFlags stages = AV_VK_FLAG ( VK_PIPELINE_STAGE_VERTEX_INPUT_BIT ) |
        AV_VK_FLAG ( VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT );

    vkCmdPipelineBarrier ( commandBuffer,
        stages,
        stages,
        0U,
        0U,
        nullptr,
        static_cast<uint32_t> ( available * BARRIER_PER_SET ),
        barriers + _itemBaseIndex * BARRIER_PER_SET,
        0U,
        nullptr
    );

    if ( more > 0UZ ) [[unlikely]]
    {
        vkCmdPipelineBarrier ( commandBuffer,
            stages,
            stages,
            0U,
            0U,
            nullptr,
            static_cast<uint32_t> ( more * BARRIER_PER_SET ),
            barriers,
            0U,
            nullptr
        );
    }

    _itemBaseIndex = _itemWriteIndex;
    _itemReadIndex = _itemWriteIndex;
    _itemWritten = 0UZ;
}

void SkinPool::UpdateDescriptorSets ( VkDevice device ) const noexcept
{
    size_t const idx = _itemBaseIndex + _itemWritten;
    size_t const cases[] = { 0UZ, idx - SKIN_MESHES };
    size_t const more = cases[ static_cast<size_t> ( idx > SKIN_MESHES ) ];
    size_t const available = _itemWritten - more;

    VkWriteDescriptorSet const *writeSets = _writeSets.data ();

    vkUpdateDescriptorSets ( device,
        static_cast<uint32_t> ( BIND_PER_SET * available ),
        writeSets + BIND_PER_SET * _itemBaseIndex,
        0U,
        nullptr
    );

    if ( more > 0UZ ) [[unlikely]]
    {
        vkUpdateDescriptorSets ( device, static_cast<uint32_t> ( BIND_PER_SET * more ), writeSets, 0U, nullptr );
    }
}

} // namespace pbr
