#include <precompiled_headers.hpp>
#include <glyphs.hpp>
#include <mesh_storage.hpp>
#include <property_tool.hpp>
#include <static_mesh_component.hpp>
#include <texture2D_storage.hpp>
#include <workspace.hpp>


namespace editor {

namespace {

constexpr uint32_t VERSION = 1U;
constexpr std::string_view DEFAULT_MESH = "pbr/system/unit-cube.mesh2";
constexpr std::string_view DEFAULT_ALBEDO = "pbr/system/white.tga";
constexpr std::string_view DEFAULT_NAME = "static mesh";

constexpr std::string_view MESH_KEY = "mesh";

} // end of anonymous namespace

//----------------------------------------------------------------------------------------------------------------------

StaticMeshComponent::StaticMeshComponent () noexcept:
    Component ( VERSION, std::string ( DEFAULT_NAME ) )
{
    LoadResources ( DEFAULT_MESH, DEFAULT_ALBEDO );
}

StaticMeshComponent::StaticMeshComponent ( StaticMeshComponent const &other ) noexcept:
    Component ( other )
{
    LoadResources ( other._mesh->GetName (), other._material._emission->_resource.GetName () );
}

StaticMeshComponent::StaticMeshComponent ( SaveState::Container const &info ) noexcept:
    Component ( info )
{
    LoadResources ( info.Read ( MESH_KEY, DEFAULT_MESH ), DEFAULT_ALBEDO );
}

StaticMeshComponent::StaticMeshComponent ( std::string_view mesh, std::string_view emission ) noexcept:
    Component ( VERSION, std::string ( DEFAULT_NAME ) )
{
    LoadResources ( mesh, emission );
}

StaticMeshComponent::~StaticMeshComponent () noexcept
{
    if ( _mesh ) [[likely]]
        MeshStorage::Instance ().Unload ( std::move ( _mesh ) );

    Texture2DStorage &storage = Texture2DStorage::Instance ();

    if ( _material._albedo )
        storage.Unload ( std::move ( _material._albedo ) );

    if ( _material._emission )
        storage.Unload ( std::move ( _material._emission ) );

    if ( _material._mask )
        storage.Unload ( std::move ( _material._mask ) );

    if ( _material._normal )
        storage.Unload ( std::move ( _material._normal ) );

    if ( _material._param )
    {
        storage.Unload ( std::move ( _material._param ) );
    }
}

ComponentRef StaticMeshComponent::Duplicate () const noexcept
{
    return std::make_unique<StaticMeshComponent> ( *this );
}

void StaticMeshComponent::ShowProperties ( PropertyTool &propertyTool ) noexcept
{
    propertyTool.Append ( _name, _collapse, _edit, glyph::COMPONENT_STATIC_MESH );

    if ( _collapse )
        return;

    // FUCK - remove
    propertyTool.Append ( "Property A", _fuck );
    propertyTool.Append ( "Property B", _slider, 0.0F, 1.0F, 0.5F );
    propertyTool.Append ( "Property C", _floatProperty );
    propertyTool.Append ( "Property D", _intProperty );
}

void StaticMeshComponent::Register ( Actor &actor ) noexcept
{
    Component::Register ( actor );
    JoinRendering ();
}

void StaticMeshComponent::Unregister () noexcept
{
    QuitRendering ();
    Deselect ();
    Component::Unregister ();
}

void StaticMeshComponent::Select () noexcept
{
    _outlineNode = Workspace::Instance ().RegisterOutline ( _mesh );
    UpdateTransform ();
}

void StaticMeshComponent::Deselect () noexcept
{
    _outlineNode = {};
}

void StaticMeshComponent::ActorTransformChanged () noexcept
{
    UpdateTransform ();
}

void StaticMeshComponent::Save ( SaveState::Container &root ) const noexcept
{
    Component::Save ( root );
    root.Write ( TYPE_KEY, TYPE );
    root.Write ( MESH_KEY, _mesh->GetName () );
}

void StaticMeshComponent::LoadResources ( std::string_view mesh, std::string_view emission ) noexcept
{
    MeshStorage::Instance ().Load ( mesh,
        [ this ] ( std::optional<MeshGeometryRef> &&mesh ) noexcept {
            _mesh = std::move ( *mesh );
            JoinRendering ();
        }
    );

    Texture2DStorage::Instance ().Load ( emission,
        [ this ] ( std::optional<Texture2DRef> &&texture ) noexcept {
            _material._emission = std::move ( *texture );
            JoinRendering ();
        }
    );
}

void StaticMeshComponent::JoinRendering () noexcept
{
    if ( !_actor || !_mesh ) [[unlikely]]
        return;

    if ( !_gbufferNode.IsConnected () ) [[unlikely]]
        _gbufferNode = Workspace::Instance ().RegisterOpaqueMesh ( _mesh );

    GXColorUNORM const c ( 255U, 255U, 255U, 255 );
    _gbufferNode.SetColor ( c, c, c, c, 1.0F );
    _gbufferNode.SetMaterial ( _material );
    _gbufferNode.SetID ( _actor );

    if ( _actor->IsSelected () )
        Select ();

    UpdateTransform ();
}

void StaticMeshComponent::QuitRendering () noexcept
{
    _gbufferNode = {};
    _outlineNode = {};
}

void StaticMeshComponent::UpdateTransform () noexcept
{
    bool const hasOutline = _outlineNode.IsConnected ();

    if ( !_gbufferNode.IsConnected () & !hasOutline ) [[unlikely]]
        return;

    GXQuat rotation {};
    Actor &parent = *_actor;
    GXQuat const &parentRotation = parent.GetRotation ();
    rotation.Multiply ( parentRotation, _rotation );

    GXVec3 scale {};
    scale.Multiply ( parent.GetScale (), _scale );

    GXVec3 location {};
    parentRotation.TransformFast ( location, _location );
    location.Sum ( parent.GetLocation (), location );

    if ( hasOutline )
    {
        _outlineNode.SetLocal ( rotation, location, scale );
        _outlineNode.SetBounds ( _mesh->GetBounds () );
    }

    _gbufferNode.SetLocal ( rotation, location, scale );
    _gbufferNode.SetBounds ( _mesh->GetBounds () );
}

} // namespace editor
