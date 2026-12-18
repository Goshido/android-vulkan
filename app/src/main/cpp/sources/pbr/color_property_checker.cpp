#include <precompiled_headers.hpp>
#include <logger.hpp>
#include <pbr/color_property_checker.hpp>
#include <pbr/color_value_parser.hpp>


namespace pbr {

ColorPropertyChecker::ColorPropertyChecker ( char const *css, Property::eType property, ColorValue &target ) noexcept:
    PropertyChecker ( css, property ),
    _target ( target )
{
    // NOTHING
}

PropertyChecker::Result ColorPropertyChecker::Process ( PropertyParser::Result &result ) noexcept
{
    auto const baseCheck = PropertyChecker::Process ( result );

    if ( !baseCheck || !baseCheck.value () )
        return baseCheck;

    std::u32string_view value = result._value;

    if ( value == U"inherit" )
    {
        _target = ColorValue{};
        return Result{ true };
    }

    ColorValueParser::Result res = ColorValueParser::TryNamedColor ( value );

    if ( auto &color = *res; color )
    {
        _target = std::move ( *color );
        return Result{ true };
    }

    char32_t const c = value.front ();
    size_t const l = result._newStream._line;

    if ( c == U'#' )
    {
        res = ColorValueParser::TryHEXColor ( _css, l, value );

        if ( !res )
            return std::nullopt;

        if ( auto &color = *res; color )
        {
            _target = std::move ( *color );
            return Result{ true };
        }
    }

    res = ColorValueParser::TryRGBColor ( _css, l, value );

    if ( !res )
        return std::nullopt;

    if ( auto &color = *res; color )
    {
        _target = std::move ( *color );
        return Result{ true };
    }

    res = ColorValueParser::TryHSLColor ( _css, l, value );

    if ( !res )
        return std::nullopt;

    if ( auto &color = *res; color )
    {
        _target = std::move ( *color );
        return Result{ true };
    }

    android_vulkan::LogError ( "pbr::ColorPropertyChecker::Process - %s:%zu: Only named color, HEX, rgb, rgba, hsl "
        "and hsla color formats are supported.",
        _css,
        l
    );

    return std::nullopt;
}

} // namespace pbr
