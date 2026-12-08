#include <precompiled_headers.hpp>
#include <float_property.hpp>


namespace editor {

FloatProperty &FloatProperty::operator = ( float value ) noexcept
{
    _value = value;
    OnUpdated ();
    return *this;
}

FloatProperty::FloatProperty ( float value ) noexcept:
    _value ( value )
{
    // NOTHING
}

FloatProperty::operator float () const noexcept
{
    return _value;
}

} // namespace editor
