#include <precompiled_headers.hpp>
#include <av_assert.hpp>
#include <property_tool.hpp>
#include <rigid_body_component.hpp>


namespace editor {

namespace {

constexpr uint32_t VERSION = 1U;

} // end of anonymous namespace

//----------------------------------------------------------------------------------------------------------------------

RigidBodyComponent::RigidBodyComponent () noexcept:
    Component ( VERSION, "rigid body" )
{
    // NOTHING
}

RigidBodyComponent::RigidBodyComponent ( SaveState::Container const &info ) noexcept:
    Component ( info )
{
    AV_ASSERT ( _version == VERSION )
    // FUCK
}

ComponentRef RigidBodyComponent::Duplicate ( Actor &/*owner*/ ) const noexcept
{
    // FUCK
    return {};
}

void RigidBodyComponent::ShowProperties ( PropertyTool &/*propertyTool*/ ) noexcept
{
    // FUCK
}

void RigidBodyComponent::Register ( Actor &actor ) noexcept
{
    Component::Register ( actor );
    // FUCK
}

void RigidBodyComponent::Unregister () noexcept
{
    // FUCK
    Component::Unregister ();
}

void RigidBodyComponent::Save ( SaveState::Container &root ) const noexcept
{
    Component::Save ( root );
    root.Write ( TYPE_KEY, TYPE );
    // FUCK
}

} // namespace editor
