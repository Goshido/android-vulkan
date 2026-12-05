#include <precompiled_headers.hpp>
#include <android_vulkan_sdk/mesh2.hpp>
#include <av_assert.hpp>
#include <file.hpp>
#include <logger.hpp>
#include <platform/windows/mesh_geometry.hpp>
#include <vulkan_api.hpp>
#include <vulkan_utils.hpp>


namespace android_vulkan {

namespace {

constexpr VkBufferUsageFlags USAGE = AV_VK_FLAG ( VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT ) |
    AV_VK_FLAG ( VK_BUFFER_USAGE_STORAGE_BUFFER_BIT ) |
    AV_VK_FLAG ( VK_BUFFER_USAGE_TRANSFER_DST_BIT );

} // end of anonymous namespace

//----------------------------------------------------------------------------------------------------------------------

MeshGeometry::MeshGeometry ( MeshGeometry &&other ) noexcept:
    MeshGeometryBase ( std::move ( other ) ),
    _transferBuffer ( std::exchange ( other._transferBuffer, VK_NULL_HANDLE ) ),

    _transferAllocation (
        {
            ._memory = std::exchange ( other._transferAllocation._memory, VK_NULL_HANDLE ),
            ._offset = std::exchange ( other._transferAllocation._offset, 0U ),
            ._range = std::exchange ( other._transferAllocation._range, 0U )
        }
    ),

    _meshBufferInfo (
        {
            ._buffer = std::exchange ( other._meshBufferInfo._buffer, VK_NULL_HANDLE ),
            ._bdaIndex = std::exchange ( other._meshBufferInfo._bdaIndex, 0U ),
            ._bdaStream0 = std::exchange ( other._meshBufferInfo._bdaStream0, 0U ),
            ._bdaStream1 = std::exchange ( other._meshBufferInfo._bdaStream1, 0U ),
            ._vertexDataOffsets = std::move ( other._meshBufferInfo._vertexDataOffsets ),
            ._vertexDataRanges = std::move ( other._meshBufferInfo._vertexDataRanges ),
            ._indexType = std::exchange ( other._meshBufferInfo._indexType, VK_INDEX_TYPE_NONE_KHR )
        }
    )
{
    // NOTHING
}

MeshGeometry &MeshGeometry::operator = ( MeshGeometry &&other ) noexcept
{
    if ( this == &other ) [[unlikely]]
        return *this;

    MeshGeometryBase::operator = ( std::move ( other ) );
    _transferBuffer = std::exchange ( other._transferBuffer, VK_NULL_HANDLE );

    _transferAllocation =
    {
        ._memory = std::exchange ( other._transferAllocation._memory, VK_NULL_HANDLE ),
        ._offset = std::exchange ( other._transferAllocation._offset, 0U ),
        ._range = std::exchange ( other._transferAllocation._range, 0U )
    };

    _meshBufferInfo =
    {
        ._buffer = std::exchange ( other._meshBufferInfo._buffer, VK_NULL_HANDLE ),
        ._bdaIndex = std::exchange ( other._meshBufferInfo._bdaIndex, 0U ),
        ._bdaStream0 = std::exchange ( other._meshBufferInfo._bdaStream0, 0U ),
        ._bdaStream1 = std::exchange ( other._meshBufferInfo._bdaStream1, 0U ),
        ._vertexDataOffsets = std::move ( other._meshBufferInfo._vertexDataOffsets ),
        ._vertexDataRanges = std::move ( other._meshBufferInfo._vertexDataRanges ),
        ._indexType = std::exchange ( other._meshBufferInfo._indexType, VK_INDEX_TYPE_NONE_KHR )
    };

    return *this;
}

void MeshGeometry::FreeResources ( Renderer &renderer ) noexcept
{
    FreeTransferResources ( renderer );
    FreeResourceInternal ( renderer );
    MakeUnique ();
}

void MeshGeometry::FreeTransferResources ( Renderer &renderer ) noexcept
{
    if ( _transferBuffer != VK_NULL_HANDLE )
        vkDestroyBuffer ( renderer.GetDevice (), std::exchange ( _transferBuffer, VK_NULL_HANDLE ), nullptr );

    Allocation &allocation = _transferAllocation;

    if ( allocation._memory == VK_NULL_HANDLE )
        return;

    renderer.FreeMemory ( std::exchange ( allocation._memory, VK_NULL_HANDLE ),
        std::exchange ( allocation._offset, 0U )
    );
}

MeshBufferInfo const &MeshGeometry::GetMeshBufferInfo () const noexcept
{
    return _meshBufferInfo;
}

MeshGeometry::LoadResult MeshGeometry::LoadMesh ( Renderer& renderer, std::string_view fileName ) noexcept
{
    return LoadMesh ( renderer, std::string ( fileName ) );
}

[[maybe_unused]] MeshGeometry::LoadResult MeshGeometry::LoadMesh ( Renderer &renderer, std::string &&fileName ) noexcept
{
    if ( fileName.empty () ) [[unlikely]]
    {
        LogError ( "MeshGeometry::LoadMesh - Can't upload data. Filename is empty." );
        return std::nullopt;
    }

    static std::regex const isMesh2 ( R"__(^.+?\.mesh2$)__" );
    std::smatch match;

    if ( !std::regex_match ( fileName, match, isMesh2 ) ) [[unlikely]]
    {
        LogError ( "MeshGeometry::LoadMesh - Mesh format is not supported: %s", fileName.c_str () );
        return std::nullopt;
    }

    return LoadFromMesh2 ( renderer, std::move ( fileName ) );
}

[[maybe_unused]] MeshGeometry::LoadResult MeshGeometry::LoadMesh ( Renderer &renderer,
    AbstractData data,
    uint32_t vertexCount
) noexcept
{
    FreeResources ( renderer );

    VkBufferCreateInfo const bufferInfo
    {
        .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        .pNext = nullptr,
        .flags = 0U,
        .size =  static_cast<VkDeviceSize> ( data.size () ),
        .usage = USAGE,
        .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
        .queueFamilyIndexCount = 0U,
        .pQueueFamilyIndices = nullptr
    };

    bool result = CreateBuffer ( renderer,
        _meshBufferInfo._buffer,
        _gpuAllocation,
        bufferInfo,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
        "Mesh"
    );

    if ( !result ) [[unlikely]]
        return std::nullopt;

    auto const jobs = std::to_array (
        {
            UploadJob
            {
                ._data = data.data (),
                ._dstOffset = 0UZ,
                ._size = _gpuAllocation._range
            }
        }
    );

    if ( !CreateStagingBuffer ( renderer, jobs ) ) [[unlikely]]
        return std::nullopt;

    _vertexCount = vertexCount;
    _vertexBufferVertexCount = vertexCount;

    return LoadResult
    (
        {
            ._indexType = VK_INDEX_TYPE_NONE_KHR,

            ._stream0
            {
                ._offset = 0UZ,
                ._range = static_cast<size_t> ( _gpuAllocation._range )
            },

            ._stream1 = std::nullopt,
            ._jobs { jobs[ 0UZ ] },
            ._jobCount = static_cast<uint8_t> ( jobs.size () )
        }
    );
}

[[maybe_unused]] MeshGeometry::LoadResult MeshGeometry::LoadMesh ( Renderer &renderer,
    Indices16 indices,
    Positions positions,
    GXAABB const &bounds
) noexcept
{
    FreeResources ( renderer );

    size_t const indexCount = indices.size ();
    size_t const positionCount = positions.size ();

    _vertexCount = static_cast<uint32_t> ( indexCount );
    _vertexBufferVertexCount = static_cast<uint32_t> ( positionCount );
    _bounds = bounds;

    return Upload ( renderer,
        { reinterpret_cast<uint8_t const *> ( indices.data () ), indexCount * sizeof ( uint16_t ) },
        VK_INDEX_TYPE_UINT16,
        { reinterpret_cast<uint8_t const *> ( positions.data () ), positionCount * sizeof ( GXVec3 ) },
        {},
        static_cast<uint32_t> ( positionCount )
    );
}

[[maybe_unused]] MeshGeometry::LoadResult MeshGeometry::LoadMesh ( Renderer &renderer,
    Indices32 indices,
    Positions positions,
    GXAABB const &bounds
) noexcept
{
    FreeResources ( renderer );

    size_t const indexCount = indices.size ();
    size_t const positionCount = positions.size ();

    _vertexCount = static_cast<uint32_t> ( indexCount );
    _vertexBufferVertexCount = static_cast<uint32_t> ( positionCount );
    _bounds = bounds;

    return Upload ( renderer,
        { reinterpret_cast<uint8_t const *> ( indices.data () ), indexCount * sizeof ( uint32_t ) },
        VK_INDEX_TYPE_UINT32,
        { reinterpret_cast<uint8_t const *> ( positions.data () ), positionCount * sizeof ( GXVec3 ) },
        {},
        static_cast<uint32_t> ( positionCount )
    );
}

[[maybe_unused]] MeshGeometry::LoadResult MeshGeometry::LoadMesh ( Renderer &renderer,
    Indices16 indices,
    Positions positions,
    Vertices vertices,
    GXAABB const &bounds
) noexcept
{
    FreeResources ( renderer );

    size_t const indexCount = indices.size ();
    size_t const positionCount = positions.size ();
    size_t const vertexCount = vertices.size ();

    AV_ASSERT ( positionCount == vertexCount )

    _vertexCount = static_cast<uint32_t> ( indexCount );
    _vertexBufferVertexCount = static_cast<uint32_t> ( positionCount );
    _bounds = bounds;

    return Upload ( renderer,
        { reinterpret_cast<uint8_t const *> ( indices.data () ), indexCount * sizeof ( uint16_t ) },
        VK_INDEX_TYPE_UINT16,
        { reinterpret_cast<uint8_t const *> ( positions.data () ), positionCount * sizeof ( GXVec3 ) },
        { vertices.data (), vertexCount },
        static_cast<uint32_t> ( positionCount )
    );
}

[[maybe_unused]] MeshGeometry::LoadResult MeshGeometry::LoadMesh ( Renderer &renderer,
    Indices32 indices,
    Positions positions,
    Vertices vertices,
    GXAABB const &bounds
) noexcept
{
    FreeResources ( renderer );

    size_t const indexCount = indices.size ();
    size_t const positionCount = positions.size ();
    size_t const vertexCount = vertices.size ();

    AV_ASSERT ( positionCount == vertexCount )

    _vertexCount = static_cast<uint32_t> ( indexCount );
    _vertexBufferVertexCount = static_cast<uint32_t> ( positionCount );
    _bounds = bounds;

    return Upload ( renderer,
        { reinterpret_cast<uint8_t const *> ( indices.data () ), indexCount * sizeof ( uint32_t ) },
        VK_INDEX_TYPE_UINT32,
        { reinterpret_cast<uint8_t const *> ( positions.data () ), positionCount * sizeof ( GXVec3 ) },
        { vertices.data (), vertexCount },
        static_cast<uint32_t> ( positionCount )
    );
}

bool MeshGeometry::UploadToGPU ( Renderer &renderer,
    VkCommandBuffer commandBuffer,
    VkFence fence,
    Info &&info
) noexcept
{
    bool const result = GPUTransfer ( renderer,
        commandBuffer,
        true,
        fence,
        { info._jobs.data (), static_cast<size_t> ( info._jobCount )}
    );

    if ( !result ) [[unlikely]]
        return false;

    CommitMeshInfo ( renderer.GetDevice (), info._indexType, std::move ( info._stream0 ), std::move ( info._stream1 ) );
    return true;
}

void MeshGeometry::FreeResourceInternal ( Renderer &renderer ) noexcept
{
    _vertexCount = 0U;

    if ( VkBuffer &buffer = _meshBufferInfo._buffer; buffer != VK_NULL_HANDLE ) [[likely]]
        vkDestroyBuffer ( renderer.GetDevice (), std::exchange ( buffer, VK_NULL_HANDLE ), nullptr );

    if ( _gpuAllocation._memory == VK_NULL_HANDLE ) [[unlikely]]
        return;

    renderer.FreeMemory ( std::exchange ( _gpuAllocation._memory, VK_NULL_HANDLE ),
        std::exchange ( _gpuAllocation._offset, 0U )
    );
}

void MeshGeometry::CommitMeshInfo ( VkDevice device,
    VkIndexType indexType,
    StreamInfo &&stream0,
    std::optional<StreamInfo> &&stream1
) noexcept
{
    _meshBufferInfo._indexType = indexType;

    VkBufferDeviceAddressInfo const info
    {
        .sType = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO,
        .pNext = nullptr,
        .buffer = _meshBufferInfo._buffer
    };

    VkDeviceAddress const address = vkGetBufferDeviceAddress ( device, &info );
    bool const hasStream1 = stream1.has_value ();

    constexpr auto assign = [] ( VkDeviceSize &offset, VkDeviceSize &range, StreamInfo const &stream ) noexcept {
        offset = static_cast<VkDeviceSize> ( stream._offset );
        range = static_cast<VkDeviceSize> ( stream._range );
    };

    assign ( _meshBufferInfo._vertexDataOffsets[ 0UZ ], _meshBufferInfo._vertexDataRanges[ 0UZ ], stream0 );

    if ( hasStream1 )
        assign ( _meshBufferInfo._vertexDataOffsets[ 1UZ ], _meshBufferInfo._vertexDataRanges[ 1UZ ], *stream1 );

    GX_DISABLE_WARNING ( 4061 )

    switch ( indexType )
    {
        case VK_INDEX_TYPE_NONE_KHR:
            _meshBufferInfo._bdaStream0 = address;

            if ( hasStream1 )
            {
                _meshBufferInfo._bdaStream1 = address + static_cast<VkDeviceAddress> ( stream1->_offset );
            }
        break;

        case VK_INDEX_TYPE_UINT16:
            [[fallthrough]];
        case VK_INDEX_TYPE_UINT32:
            _meshBufferInfo._bdaIndex = address;
            _meshBufferInfo._bdaStream0 = address + static_cast<VkDeviceAddress> ( stream0._offset );

            if ( hasStream1 )
            {
                _meshBufferInfo._bdaStream1 = address + static_cast<VkDeviceAddress> ( stream1->_offset );
            }
        break;

        default:
            // IMPOSSIBLE
            AV_ASSERT ( false )
        break;
    }

    GX_ENABLE_WARNING ( 4061 )
}

bool MeshGeometry::GPUTransfer ( Renderer &renderer,
    VkCommandBuffer commandBuffer,
    bool externalCommandBuffer,
    VkFence fence,
    UploadJobs jobs
) noexcept
{
    if ( !externalCommandBuffer ) [[unlikely]]
    {
        constexpr VkCommandBufferBeginInfo commandBufferBeginInfo
        {
            .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
            .pNext = nullptr,
            .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT,
            .pInheritanceInfo = nullptr
        };

        bool const result = Renderer::CheckVkResult ( vkBeginCommandBuffer ( commandBuffer, &commandBufferBeginInfo ),
            "MeshGeometry::GPUTransfer",
            "Can't begin command buffer"
        );

        if ( !result ) [[unlikely]]
        {
            return false;
        }
    }

    // Note most extreme case is 3 upload jobs: index buffer, position buffer and 'rest data' buffer.
    VkBufferCopy bufferCopy[ 3UZ ];
    size_t const jobCount = jobs.size ();
    AV_ASSERT ( jobCount <= std::size ( bufferCopy ) )
    VkDeviceSize offset = 0UZ;

    for ( size_t i = 0UZ; i < jobCount; ++i )
    {
        UploadJob const &job = jobs[ i ];
        VkDeviceSize const size = job._size;

        bufferCopy[ i ] =
        {
            .srcOffset = offset,
            .dstOffset = job._dstOffset,
            .size = size
        };

        offset += size;
    }

    VkBuffer buffer = _meshBufferInfo._buffer;
    vkCmdCopyBuffer ( commandBuffer, _transferBuffer, buffer, static_cast<uint32_t> ( jobCount ), bufferCopy );
    UploadJob const &last = jobs.back ();

    VkBufferMemoryBarrier2 const barrier
    {
        .sType = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER_2,
        .pNext = nullptr,
        .srcStageMask = VK_PIPELINE_STAGE_2_TRANSFER_BIT,
        .srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT,
        .dstStageMask = VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,
        .dstAccessMask = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT,
        .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .buffer = buffer,
        .offset = 0UZ,
        .size = last._dstOffset + last._size
    };

    VkDependencyInfo const depInfo
    {
        .sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO,
        .pNext = nullptr,
        .dependencyFlags = 0U,
        .memoryBarrierCount = 0U,
        .pMemoryBarriers = nullptr,
        .bufferMemoryBarrierCount = 1U,
        .pBufferMemoryBarriers = &barrier,
        .imageMemoryBarrierCount = 0U,
        .pImageMemoryBarriers = nullptr
    };

    vkCmdPipelineBarrier2 ( commandBuffer, &depInfo );

    if ( externalCommandBuffer ) [[likely]]
        return true;

    bool const result = Renderer::CheckVkResult ( vkEndCommandBuffer ( commandBuffer ),
        "MeshGeometry::GPUTransfer",
        "Can't end command buffer"
    );

    if ( !result ) [[unlikely]]
        return false;

    VkSubmitInfo const submitInfo
    {
        .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
        .pNext = nullptr,
        .waitSemaphoreCount = 0U,
        .pWaitSemaphores = nullptr,
        .pWaitDstStageMask = nullptr,
        .commandBufferCount = 1U,
        .pCommandBuffers = &commandBuffer,
        .signalSemaphoreCount = 0U,
        .pSignalSemaphores = nullptr
    };

    return Renderer::CheckVkResult (
        vkQueueSubmit ( renderer.GetQueue (), 1U, &submitInfo, fence ),
        "MeshGeometry::GPUTransfer",
        "Can't submit command"
    );
}

MeshGeometry::LoadResult MeshGeometry::LoadFromMesh2 ( Renderer &renderer, std::string &&fileName ) noexcept
{
    FreeResourceInternal ( renderer );
    File file ( fileName );

    if ( !file.LoadContent () ) [[unlikely]]
        return std::nullopt;

    std::vector<uint8_t> const &content = file.GetContent ();
    uint8_t const *rawData = content.data ();
    auto const &header = *reinterpret_cast<Mesh2Header const *> ( rawData );

    auto const selector = static_cast<size_t> ( header._indexCount >= INDEX16_LIMIT );
    constexpr VkIndexType const cases[] = { VK_INDEX_TYPE_UINT16, VK_INDEX_TYPE_UINT32 };

    Vec3 const &mins = header._bounds._min;
    Vec3 const &maxs = header._bounds._max;
    _bounds.Empty ();
    _bounds.AddVertex ( mins[ 0UZ ], mins[ 1UZ ], mins[ 2UZ ] );
    _bounds.AddVertex ( maxs[ 0UZ ], maxs[ 1UZ ], maxs[ 2UZ ] );

    _vertexCount = static_cast<uint32_t> ( header._indexCount );
    _vertexBufferVertexCount = header._vertexCount;
    _fileName = std::move ( file.GetPath () );

    return Upload ( renderer,
        {
            rawData + static_cast<size_t> ( header._indexDataOffset ),
            header._indexCount * INDEX_SIZES[ selector ]
        },

        cases[ selector ],

        {
            rawData + static_cast<size_t> ( header._positionDataOffset ),
            static_cast<size_t> ( header._vertexCount ) * sizeof ( GXVec3 )
        },

        {
            reinterpret_cast<VertexInfo const *> ( rawData + static_cast<size_t> ( header._vertexDataOffset ) ),
            static_cast<size_t> ( header._vertexCount )
        },

        static_cast<uint32_t> ( header._vertexCount )
    );
}

MeshGeometry::LoadResult MeshGeometry::Upload ( Renderer &renderer,
    AbstractData indices,
    VkIndexType indexType,
    AbstractData vertexStream0,
    Vertices vertexStream1,
    uint32_t vertexCount
) noexcept
{
    AV_ASSERT ( indexType == VK_INDEX_TYPE_UINT16 || indexType == VK_INDEX_TYPE_UINT32 )

    size_t const indSize = indices.size ();

    size_t const posSize = vertexStream0.size ();
    auto const restSize = static_cast<size_t> ( vertexCount * sizeof ( VertexInfo ) );

    size_t const vertexAlignment = std::max ( 4UZ, renderer.GetMinStorageBufferOffsetAlignment () );
    size_t sizeLeft = vertexAlignment + posSize + vertexAlignment + restSize;
    auto *ptr = reinterpret_cast<void *> ( indSize );

    auto const posOffset = reinterpret_cast<size_t> ( std::align ( vertexAlignment, posSize, ptr, sizeLeft ) );
    ptr = static_cast<uint8_t *> ( ptr ) + posSize;
    sizeLeft -= posSize;

    auto const restOffset = reinterpret_cast<size_t> ( std::align ( vertexAlignment, restSize, ptr, sizeLeft ) );

    VkBufferCreateInfo bufferInfo
    {
        .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        .pNext = nullptr,
        .flags = 0U,
        .size = static_cast<VkDeviceSize> ( restOffset + restSize ),
        .usage = USAGE,
        .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
        .queueFamilyIndexCount = 0U,
        .pQueueFamilyIndices = nullptr
    };

    bool result = CreateBuffer ( renderer,
        _meshBufferInfo._buffer,
        _gpuAllocation,
        bufferInfo,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
        "Mesh"
    );

    if ( !result ) [[unlikely]]
        return std::nullopt;

    if ( vertexStream1.empty () )
    {
        auto const jobs = std::to_array(
            {
                UploadJob
                {
                    ._data = indices.data (),
                    ._dstOffset = 0UZ,
                    ._size = static_cast<VkDeviceSize> ( indSize )
                },
                UploadJob
                {
                    ._data = vertexStream0.data (),
                    ._dstOffset = static_cast<VkDeviceSize> ( posOffset ),
                    ._size = static_cast<VkDeviceSize> ( posSize )
                }
            }
        );

        if ( !CreateStagingBuffer ( renderer, jobs ) ) [[unlikely]]
            return std::nullopt;

        return
        {
            {
                ._indexType = indexType,

                ._stream0
                {
                    ._offset = posOffset,
                    ._range = posSize
                },

                ._stream1 = std::nullopt,
                ._jobs { jobs[ 0UZ ], jobs[ 1UZ ] },
                ._jobCount = static_cast<uint8_t> ( jobs.size () )
            }
        };
    }

    auto const jobs = std::to_array (
        {
            UploadJob
            {
                ._data = indices.data (),
                ._dstOffset = 0UZ,
                ._size = static_cast<VkDeviceSize> ( indSize )
            },
            UploadJob
            {
                ._data = vertexStream0.data (),
                ._dstOffset = static_cast<VkDeviceSize> ( posOffset ),
                ._size = static_cast<VkDeviceSize> ( posSize )
            },
            UploadJob
            {
                ._data = vertexStream1.data (),
                ._dstOffset = static_cast<VkDeviceSize> ( restOffset ),
                ._size = static_cast<VkDeviceSize> ( restSize )
            }
        }
    );

    if ( !CreateStagingBuffer ( renderer, jobs ) ) [[unlikely]]
        return std::nullopt;

    return
    {
        {
            ._indexType = indexType,

            ._stream0
            {
                ._offset = posOffset,
                ._range = posSize
            },

            ._stream1 = std::optional<StreamInfo> {
                {
                    ._offset = restOffset,
                    ._range = restSize
                }
            },

            ._jobs = jobs,
            ._jobCount = static_cast<uint8_t> ( jobs.size () )
        }
    };
}

bool MeshGeometry::CreateStagingBuffer ( Renderer &renderer, UploadJobs jobs ) noexcept
{
    size_t const dataSize = [ &jobs ] () noexcept -> size_t {
        size_t size = 0UZ;

        for ( UploadJob const &job : jobs )
            size += job._size;

        return size;
    } ();

    constexpr VkMemoryPropertyFlags flags = AV_VK_FLAG ( VK_MEMORY_PROPERTY_HOST_COHERENT_BIT ) |
        AV_VK_FLAG ( VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT );

    bool result = CreateBuffer ( renderer,
        _transferBuffer,
        _transferAllocation,

        {
            .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0U,
            .size = static_cast<VkDeviceSize> ( dataSize ),
            .usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
            .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
            .queueFamilyIndexCount = 0U,
            .pQueueFamilyIndices = nullptr
        },

        flags,
        "Mesh staging buffer"
    );

    if ( !result ) [[unlikely]]
        return false;

    void *transferData = nullptr;

    result = renderer.MapMemory ( transferData,
        _transferAllocation._memory,
        _transferAllocation._offset,
        "MeshGeometry::CreateStagingBuffer",
        "Can't map data"
    );

    if ( !result ) [[unlikely]]
        return false;

    auto *writePtr = static_cast<uint8_t *> ( transferData );

    for ( UploadJob const &job : jobs )
    {
        std::memcpy ( writePtr, job._data , job._size );
        writePtr += static_cast<size_t> ( job._size );
    }

    renderer.UnmapMemory ( _transferAllocation._memory );
    return true;
}

} // namespace android_vulkan
