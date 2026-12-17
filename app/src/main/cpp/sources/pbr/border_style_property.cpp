#include <precompiled_headers.hpp>
#include <pbr/border_style_property.hpp>


namespace pbr {

BorderStyleProperty::BorderStyleProperty ( eValue value ) noexcept:
    Property ( Property::eType::BorderStyle ),
    _value ( value )
{
    // NOTHING
}

BorderStyleProperty::eValue BorderStyleProperty::GetValue () const noexcept
{
    return _value;
}

} // namespace pbr
