#include <precompiled_headers.hpp>
#include <int_property.hpp>


namespace editor {

IntProperty &IntProperty::operator = ( int32_t value ) noexcept
{
    _value = value;
    OnUpdated ();
    return *this;
}

IntProperty::IntProperty ( int32_t value ) noexcept:
    _value ( value )
{
    // NOTHING
}

IntProperty::operator int32_t () const noexcept
{
    return _value;
}

} // namespace editor
