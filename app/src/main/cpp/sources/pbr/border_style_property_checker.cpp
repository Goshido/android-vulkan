#include <precompiled_headers.hpp>
#include <logger.hpp>
#include <pbr/border_style_property_checker.hpp>
#include <pbr/utf8_parser.hpp>


namespace pbr {

namespace {

std::unordered_map<std::u32string_view, BorderStyleProperty::eValue> const VALUES =
{
    { U"none", BorderStyleProperty::eValue::None },
    { U"solid", BorderStyleProperty::eValue::Solid }
};

} // end of anonymous namespace

//----------------------------------------------------------------------------------------------------------------------

BorderStylePropertyChecker::BorderStylePropertyChecker ( char const *css,
    BorderStyleProperty::eValue &target
) noexcept:
    PropertyChecker ( css, Property::eType::BorderStyle ),
    _target ( target )
{
    // NOTHING
}

PropertyChecker::Result BorderStylePropertyChecker::Process ( PropertyParser::Result &result ) noexcept
{
    auto const baseCheck = PropertyChecker::Process ( result );

    if ( !baseCheck || !baseCheck.value () )
        return baseCheck;

    auto const values = PropertyParser::TokenizeGeneric ( result._value );

    if ( values.size () != 1UZ )
    {
        android_vulkan::LogError ( "pbr::BorderStylePropertyChecker::Process - %s:%zu: "
            "the 'border-style' property must contain a single value due to current implementation constraints.",
            _css,
            result._newStream._line
        );

        return std::nullopt;
    }

    std::u32string_view const v = values.front ();

    if ( auto const findResult = VALUES.find ( v ); findResult != VALUES.cend () )
    {
        _target = findResult->second;
        return Result { true };
    }

    std::string supported {};
    constexpr std::string_view separator = " | ";
    constexpr char const *s = separator.data ();

    for ( auto const &value : VALUES )
        supported += *UTF8Parser::ToUTF8 ( value.first ) + s;

    supported.resize ( supported.size () - separator.size () );

    android_vulkan::LogError ( "pbr::BorderStylePropertyChecker::Process - %s:%zu: Unsupported 'border-style' "
        "value '%s'. It should be: %s.",
        _css,
        result._newStream._line,
        UTF8Parser::ToUTF8 ( v )->c_str (),
        supported.c_str ()
    );

    return std::nullopt;
}

} // namespace pbr
