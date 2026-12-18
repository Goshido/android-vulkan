#ifndef PBR_COLOR_VALUE_PARSER_HPP
#define PBR_COLOR_VALUE_PARSER_HPP


#include "color_value.hpp"
#include "number_parser.hpp"

GX_DISABLE_COMMON_WARNINGS

#include <optional>
#include <string_view>

GX_RESTORE_WARNING_STATE


namespace pbr {

class ColorValueParser final
{
    public:
        // Rules:
        // - top level std::nullopt means the error during parsing
        // - inner level std::nullopt means the parsing category does not matched.
        //   Try another: named color, HEX, RGB, HSL
        using Result = std::optional<std::optional<ColorValue>>;

    private:
        struct ParseInfo final
        {
            // Can't be empty.
            std::u32string_view     _value;

            // Can't be empty.
            std::u32string_view     _tail;
        };

        using ParseResult = std::optional<ParseInfo>;

    public:
        ColorValueParser () = delete;

        ColorValueParser ( ColorValueParser const & ) = delete;
        ColorValueParser &operator = ( ColorValueParser const & ) = delete;

        ColorValueParser ( ColorValueParser && ) = delete;
        ColorValueParser &operator = ( ColorValueParser && ) = delete;

        ~ColorValueParser () = delete;

        [[nodiscard]] static Result TryHEXColor ( char const *css, size_t line, std::u32string_view value ) noexcept;
        [[nodiscard]] static Result TryHSLColor ( char const *css, size_t line, std::u32string_view value ) noexcept;
        [[nodiscard]] static Result TryNamedColor ( std::u32string_view value ) noexcept;
        [[nodiscard]] static Result TryRGBColor ( char const *css, size_t line, std::u32string_view value ) noexcept;

    private:
        [[nodiscard]] static Result HandleHEXColor3 ( char const *css,
            size_t line,
            std::u32string_view value
        ) noexcept;

        [[nodiscard]] static Result HandleHEXColor4 ( char const *css,
            size_t line,
            std::u32string_view value
        ) noexcept;

        [[nodiscard]] static Result HandleHEXColor6 ( char const *css,
            size_t line,
            std::u32string_view value
        ) noexcept;

        [[nodiscard]] static Result HandleHEXColor8 ( char const *css,
            size_t line,
            std::u32string_view value
        ) noexcept;

        [[nodiscard]] static bool Convert ( GXColorRGB &color,
            std::optional<NumberParser::Result> const &number,
            char const *css,
            size_t line,
            size_t component,
            float pureMin,
            float pureMax,
            float pureScale,
            float percentScale
        ) noexcept;

        [[nodiscard]] static uint8_t FromHEX ( char32_t c ) noexcept;
        [[nodiscard]] static bool IsHEX ( char32_t c ) noexcept;

        [[nodiscard]] static uint8_t ToComponent ( char32_t c ) noexcept;
        [[nodiscard]] static uint8_t ToComponent ( char32_t high, char32_t low ) noexcept;

        [[nodiscard]] static ParseResult ParseParameter ( char const *css,
            size_t line,
            std::u32string_view value
        ) noexcept;
};

} // namespace pbr


#endif // PBR_COLOR_VALUE_PARSER_HPP
