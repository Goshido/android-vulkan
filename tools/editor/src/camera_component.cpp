#include <precompiled_headers.hpp>
#include <av_assert.hpp>
#include <camera_component.hpp>
#include <property_tool.hpp>


namespace editor {

namespace {

constexpr uint32_t VERSION = 1U;

} // end of anonymous namespace

//----------------------------------------------------------------------------------------------------------------------

CameraComponent::CameraComponent () noexcept:
    Component ( VERSION, "camera" )
{
    // NOTHING
}

CameraComponent::CameraComponent ( SaveState::Container const &info ) noexcept:
    Component ( info )
{
    AV_ASSERT ( _version == VERSION )
    // FUCK
}

ComponentRef CameraComponent::Duplicate ( Actor &/*owner*/ ) const noexcept
{
    // FUCK
    return {};
}

void CameraComponent::ShowProperties ( PropertyTool &/*propertyTool*/ ) noexcept
{
    // FUCK
}

void CameraComponent::Register ( Actor &actor ) noexcept
{
    Component::Register ( actor );
    // FUCK
}

void CameraComponent::Unregister () noexcept
{
    // FUCK
    Component::Unregister ();
}

void CameraComponent::Save ( SaveState::Container &root ) const noexcept
{
    Component::Save ( root );
    root.Write ( TYPE_KEY, TYPE );
    // FUCK
}

} // namespace editor
