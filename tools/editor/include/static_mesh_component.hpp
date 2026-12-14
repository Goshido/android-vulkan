#ifndef EDITOR_STATIC_MESH_COMPONENT_HPP
#define EDITOR_STATIC_MESH_COMPONENT_HPP


#include "bool_property.hpp"
#include "component.hpp"
#include "float_property.hpp"
#include "gbuffer_mesh_node.hpp"
#include "int_property.hpp"
#include "mesh_geometry_ref.hpp"
#include "outline_mesh_node.hpp"


namespace editor {

class StaticMeshComponent final : public Component
{
    private:
        MeshGeometryRef                         _mesh {};
        GBufferMeshNode                         _gbufferNode {};
        OutlineMeshNode                         _outlineNode {};
        PBRMaterial                             _material {};

        // FUCK - remove
        BoolProperty                            _fuck = true;
        FloatProperty                           _slider = 0.5F;
        FloatProperty                           _floatProperty = 42.777F;
        IntProperty                             _intProperty = 333;

    public:
        constexpr static std::string_view       TYPE = "StaticMesh";

    public:
        explicit StaticMeshComponent () noexcept;

        StaticMeshComponent ( StaticMeshComponent const &other ) noexcept;
        StaticMeshComponent &operator = ( StaticMeshComponent const & ) = delete;

        StaticMeshComponent ( StaticMeshComponent && ) = delete;
        StaticMeshComponent &operator = ( StaticMeshComponent && ) = delete;

        explicit StaticMeshComponent ( SaveState::Container const &info ) noexcept;
        explicit StaticMeshComponent ( std::string_view mesh, std::string_view emission ) noexcept;

        ~StaticMeshComponent () noexcept override;

    private:
        [[nodiscard]] ComponentRef Duplicate () const noexcept override;
        void ShowProperties ( PropertyTool &propertyTool ) noexcept override;
        void Register ( Actor &actor ) noexcept override;
        void Unregister () noexcept override;
        void Select () noexcept override;
        void Deselect () noexcept override;
        void ActorTransformChanged () noexcept override;
        void Save ( SaveState::Container &root ) const noexcept override;

        void LoadResources ( std::string_view mesh, std::string_view emission ) noexcept;

        void JoinRendering () noexcept;
        void QuitRendering () noexcept;

        void UpdateTransform () noexcept;
};

} // namespace editor


#endif // EDITOR_STATIC_MESH_COMPONENT_HPP
