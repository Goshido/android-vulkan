#ifndef PBR_COLOR_PROPERTY_CHECKER_HPP
#define PBR_COLOR_PROPERTY_CHECKER_HPP


#include "property_checker.hpp"
#include "color_value_parser.hpp"


namespace pbr {

class ColorPropertyChecker final : public PropertyChecker
{
    private:
        ColorValue      &_target;
        char const      *_tooManyColors = nullptr;

    public:
        ColorPropertyChecker () = delete;

        ColorPropertyChecker ( ColorPropertyChecker const & ) = delete;
        ColorPropertyChecker &operator = ( ColorPropertyChecker const & ) = delete;

        ColorPropertyChecker ( ColorPropertyChecker && ) = delete;
        ColorPropertyChecker &operator = ( ColorPropertyChecker && ) = delete;

        explicit ColorPropertyChecker ( char const *css,
            Property::eType property,
            ColorValue &target,
            char const *tooManyColors
        ) noexcept;

        ~ColorPropertyChecker () override = default;

        [[nodiscard]] Result Process ( PropertyParser::Result &result ) noexcept override;

    private:
        [[nodiscard]] Result CheckParseResult ( size_t line, ColorValueParser::Result &&result ) noexcept;
};

} // namespace pbr


#endif // PBR_COLOR_PROPERTY_CHECKER_HPP
