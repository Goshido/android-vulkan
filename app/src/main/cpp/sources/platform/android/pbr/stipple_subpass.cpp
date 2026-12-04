#include <precompiled_headers.hpp>
#include <platform/android/pbr/stipple_subpass.hpp>


namespace pbr {

bool StippleSubpass::Init ( android_vulkan::Renderer &renderer,
    VkExtent2D const &resolution,
    VkRenderPass renderPass
) noexcept
{
    return _program.Init ( renderer, renderPass, resolution );
}

void StippleSubpass::Destroy ( VkDevice device ) noexcept
{
    _program.Destroy ( device );
}

void StippleSubpass::Execute ( VkCommandBuffer commandBuffer,
    GeometryPool &geometryPool,
    MaterialPool &materialPool,
    RenderSessionStats &renderSessionStats,
    VkDescriptorSet samplerDescriptorSet,
    bool &isSamplerUsed
) noexcept
{
    AV_VULKAN_GROUP ( commandBuffer, "Stipple geometry" )

    if ( _sceneData.empty () )
        return;

    if ( !isSamplerUsed )
    {
        _program.SetDescriptorSet ( commandBuffer, &samplerDescriptorSet, 0U, 1U );
        isSamplerUsed = true;
    }

    AppendDrawcalls ( commandBuffer, _program, geometryPool, materialPool, renderSessionStats );
}

void StippleSubpass::UpdateGPUData ( GeometryPool &geometryPool,
    MaterialPool &materialPool,
    GXMat4 const &view,
    GXMat4 const &viewProjection
) noexcept
{
    // Note all stipple objects already pass frustum test at RenderSession::SubmitMesh call.
    // So all meshes are visible.

    for ( auto const &[material, call] : _sceneData )
        materialPool.Push ( const_cast<GeometryPassMaterial &> ( material ) );

    GeometryPassProgram::InstancePositionData positionData {};
    GeometryPassProgram::InstanceNormalData normalData {};
    GeometryPassProgram::InstanceColorData colorData {};
    constexpr size_t normalIndexMask = ~( std::numeric_limits<size_t>::max () - 1UZ );

    for ( auto const &call : _sceneData )
    {
        GeometryCall const &geometryCall = call.second;

        for ( auto const &[mesh, geometryData] : geometryCall.GetUniqueList () )
        {
            GXMat4 const &local = geometryData._local;
            positionData._localViewProj[ 0U ].Multiply ( local, viewProjection );

            GXMat4 localView {};
            localView.Multiply ( local, view );
            auto &x = *reinterpret_cast<GXVec3 *> ( localView._data[ 0UZ ] );
            auto &y = *reinterpret_cast<GXVec3 *> ( localView._data[ 1UZ ] );
            x.Normalize ();

            auto &z = *reinterpret_cast<GXVec3 *> ( localView._data[ 2UZ ] );
            y.Normalize ();
            z.Normalize ();

            GXQuat q {};
            q.FromFast ( localView );
            normalData._localView[ 0UZ ]._q0 = q.ToQuat64 ();

            colorData._colorData[ 0UZ ] = geometryData._colorData;
            geometryPool.Push ( positionData, normalData, colorData, 1UZ );
        }

        for ( auto const &item : geometryCall.GetBatchList () )
        {
            MeshGroup const &group = item.second;
            size_t instanceIndex = 0UZ;

            for ( auto const &opaqueData : group._geometryData )
            {
                if ( instanceIndex >= PBR_OPAQUE_MAX_INSTANCE_COUNT )
                {
                    geometryPool.Push ( positionData, normalData, colorData, PBR_OPAQUE_MAX_INSTANCE_COUNT );
                    instanceIndex = 0UZ;
                }

                GXMat4 const &local = opaqueData._local;
                positionData._localViewProj[ instanceIndex ].Multiply ( local, viewProjection );

                GXMat4 localView {};
                localView.Multiply ( local, view );
                auto &x = *reinterpret_cast<GXVec3 *> ( localView._data[ 0UZ ] );
                auto &y = *reinterpret_cast<GXVec3 *> ( localView._data[ 1UZ ] );
                x.Normalize ();

                auto &z = *reinterpret_cast<GXVec3 *> ( localView._data[ 2UZ ] );
                y.Normalize ();
                z.Normalize ();

                GXQuat q {};
                q.FromFast ( localView );
                uint64_t const tbn64 = q.ToQuat64 ();

                GeometryPassProgram::TBN64 &dst = normalData._localView[ instanceIndex >> 1U ];
                size_t const ind = instanceIndex & normalIndexMask;
                uint64_t const casesQ0[] = { tbn64, dst._q0 };
                uint64_t const casesQ1[] = { dst._q1, tbn64 };
                dst._q0 = casesQ0[ ind ];
                dst._q1 = casesQ1[ ind ];

                colorData._colorData[ instanceIndex++ ] = opaqueData._colorData;
            }

            if ( !instanceIndex ) [[likely]]
                continue;

            geometryPool.Push ( positionData, normalData, colorData, instanceIndex );
        }
    }
}

void StippleSubpass::ReportGeometry ( RenderSessionStats &renderSessionStats,
    uint32_t vertexCount,
    uint32_t instanceCount
) noexcept
{
    renderSessionStats.RenderStipple ( vertexCount, instanceCount );
}

} // namespace pbr
