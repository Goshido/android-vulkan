#ifndef PBR_COLOR_PROPERTY_CHECKER_HPP
#define PBR_COLOR_PROPERTY_CHECKER_HPP


#include "color_value.hpp"
#include "property_checker.hpp"


namespace pbr {

class ColorPropertyChecker final : public PropertyChecker
{
    private:
        ColorValue                                                          &_target;

    public:
        ColorPropertyChecker () = delete;

        ColorPropertyChecker ( ColorPropertyChecker const & ) = delete;
        ColorPropertyChecker &operator = ( ColorPropertyChecker const & ) = delete;

        ColorPropertyChecker ( ColorPropertyChecker && ) = delete;
        ColorPropertyChecker &operator = ( ColorPropertyChecker && ) = delete;

        explicit ColorPropertyChecker ( char const *css, Property::eType property, ColorValue &target ) noexcept;

        ~ColorPropertyChecker () override = default;

        [[nodiscard]] Result Process ( PropertyParser::Result &result ) noexcept override;
};

} // namespace pbr


#endif // PBR_COLOR_PROPERTY_CHECKER_HPP
