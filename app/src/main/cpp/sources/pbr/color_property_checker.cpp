#include <precompiled_headers.hpp>
#include <logger.hpp>
#include <pbr/color_property_checker.hpp>


namespace pbr {

ColorPropertyChecker::ColorPropertyChecker ( char const *css,
    Property::eType property,
    ColorValue &target,
    char const *tooManyColors
) noexcept:
    PropertyChecker ( css, property ),
    _target ( target ),
    _tooManyColors ( tooManyColors )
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
        _target = ColorValue {};
        return Result { true };
    }

    size_t const line = result._newStream._line;
    ColorValueParser::Result res = ColorValueParser::TryNamedColor ( value );

    if ( res._status != ColorValueParser::eStatus::NotMatched )
        return CheckParseResult ( line, std::move ( res ) );

    res = ColorValueParser::TryRGBColor ( _css, line, value );

    if ( res._status != ColorValueParser::eStatus::NotMatched )
        return CheckParseResult ( line, std::move ( res ) );

    res = ColorValueParser::TryHEXColor ( _css, line, value );

    if ( res._status != ColorValueParser::eStatus::NotMatched )
        return CheckParseResult ( line, std::move ( res ) );

    res = ColorValueParser::TryHSLColor ( _css, line, value );

    if ( res._status != ColorValueParser::eStatus::NotMatched )
        return CheckParseResult ( line, std::move ( res ) );

    android_vulkan::LogError ( "pbr::ColorPropertyChecker::Process - %s:%zu: Only named color, HEX, rgb, rgba, hsl "
        "and hsla color formats are supported.",
        _css,
        line
    );

    return std::nullopt;
}

ColorPropertyChecker::Result ColorPropertyChecker::CheckParseResult ( size_t line,
    ColorValueParser::Result &&result
) noexcept
{
    if ( result._status == ColorValueParser::eStatus::Error )
        return std::nullopt;

    if ( result._tail.empty () )
    {
        _target = std::move ( result._color );
        return Result { true };
    }

    android_vulkan::LogError ( "pbr::ColorPropertyChecker::CheckParseResult - %s:%zu: %s", _css, line, _tooManyColors );
    return std::nullopt;
}

} // namespace pbr
