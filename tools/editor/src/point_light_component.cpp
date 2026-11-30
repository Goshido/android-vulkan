#include <precompiled_headers.hpp>
#include <av_assert.hpp>
#include <point_light_component.hpp>
#include <property_tool.hpp>


namespace editor {

namespace {

constexpr uint32_t VERSION = 1U;

} // end of anonymous namespace

//----------------------------------------------------------------------------------------------------------------------

PointLightComponent::PointLightComponent () noexcept:
    Component ( VERSION, "point light" )
{
    // NOTHING
}

PointLightComponent::PointLightComponent ( SaveState::Container const &info ) noexcept:
    Component ( info )
{
    AV_ASSERT ( _version == VERSION )
    // FUCK
}

ComponentRef PointLightComponent::Duplicate ( Actor &/*owner*/ ) const noexcept
{
    // FUCK
    return {};
}

void PointLightComponent::ShowProperties ( PropertyTool &/*propertyTool*/ ) noexcept
{
    // FUCK
}

void PointLightComponent::Register ( Actor &actor ) noexcept
{
    Component::Register ( actor );
    // FUCK
}

void PointLightComponent::Unregister () noexcept
{
    // FUCK
    Component::Unregister ();
}

void PointLightComponent::Save ( SaveState::Container &root ) const noexcept
{
    Component::Save ( root );
    root.Write ( TYPE_KEY, TYPE );
    // FUCK
}

} // namespace editor
