#include <precompiled_headers.hpp>
#include <set_string_property_action.hpp>


namespace editor {

SetStringPropertyAction::SetStringPropertyAction ( StringProperty &property, std::string const &now ) noexcept:
    _property ( &property ),
    _before ( property ),
    _after ( now )
{
    // NOTHING
}

void SetStringPropertyAction::Redo () noexcept
{
    *_property = _after;
}

void SetStringPropertyAction::Undo () noexcept
{
    *_property = _before;
}

} // namespace editor
