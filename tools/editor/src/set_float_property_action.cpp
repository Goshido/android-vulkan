#include <precompiled_headers.hpp>
#include <set_float_property_action.hpp>


namespace editor {

SetFloatPropertyAction::SetFloatPropertyAction ( FloatProperty &property, float before, float after ) noexcept:
    _property ( &property ),
    _before ( before ),
    _after ( after )
{
    // NOTHING
}

void SetFloatPropertyAction::Redo () noexcept
{
    *_property = _after;
}

void SetFloatPropertyAction::Undo () noexcept
{
    *_property = _before;
}

} // namespace editor
