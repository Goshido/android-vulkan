#include <precompiled_headers.hpp>
#include <av_assert.hpp>
#include <property_tool.hpp>
#include <script_component.hpp>


namespace editor {

namespace {

constexpr uint32_t VERSION = 1U;

} // end of anonymous namespace

//----------------------------------------------------------------------------------------------------------------------

ScriptComponent::ScriptComponent () noexcept:
    Component ( VERSION, "script" )
{
    // NOTHING
}

ScriptComponent::ScriptComponent ( SaveState::Container const &info ) noexcept:
    Component ( info )
{
    AV_ASSERT ( _version == VERSION )
    // FUCK
}

ComponentRef ScriptComponent::Duplicate ( Actor &/*owner*/ ) const noexcept
{
    // FUCK
    return {};
}

void ScriptComponent::ShowProperties ( PropertyTool &/*propertyTool*/ ) noexcept
{
    // FUCK
}

void ScriptComponent::Register ( Actor &actor ) noexcept
{
    Component::Register ( actor );
    // FUCK
}

void ScriptComponent::Unregister () noexcept
{
    // FUCK
    Component::Unregister ();
}

void ScriptComponent::Save ( SaveState::Container &root ) const noexcept
{
    Component::Save ( root );
    root.Write ( TYPE_KEY, TYPE );
    // FUCK
}

} // namespace editor
