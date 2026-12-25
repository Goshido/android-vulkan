#include <precompiled_headers.hpp>
#include <logger.hpp>
#include <pbr/border_width_property_checker.hpp>
#include <pbr/length_value_parser.hpp>


namespace pbr {

BorderWidthPropertyChecker::BorderWidthPropertyChecker ( char const *css, LengthValue &target ) noexcept:
    PropertyChecker ( css, Property::eType::BorderWidth ),
    _target ( target )
{
    // NOTHING
}

PropertyChecker::Result BorderWidthPropertyChecker::Process ( PropertyParser::Result &result ) noexcept
{
    auto const baseCheck = PropertyChecker::Process ( result );

    if ( !baseCheck || !baseCheck.value () )
        return baseCheck;

    auto const values = PropertyParser::TokenizeGeneric ( result._value );

    if ( values.size () == 1UZ )
    {
        auto length = LengthValueParser::Parse ( _css, result._newStream._line, values.front (), false, false );

        if ( !length )
            return std::nullopt;

        _target = std::move ( *length );
        return Result { true };
    }

    android_vulkan::LogError ( "pbr::BorderWidthPropertyChecker::Process - %s:%zu: "
        "The 'border-width' property must contain a single value due to current implementation constraints.",
        _css,
        result._newStream._line
    );

    return std::nullopt;
}

} // namespace pbr
