#ifndef PBR_BORDER_STYLE_PROPERTY_CHECKER_HPP
#define PBR_BORDER_STYLE_PROPERTY_CHECKER_HPP


#include "property_checker.hpp"
#include "border_style_property.hpp"


namespace pbr {

class BorderStylePropertyChecker final : public PropertyChecker
{
    private:
        BorderStyleProperty::eValue     &_target;

    public:
        BorderStylePropertyChecker () = delete;

        BorderStylePropertyChecker ( BorderStylePropertyChecker const & ) = delete;
        BorderStylePropertyChecker &operator = ( BorderStylePropertyChecker const & ) = delete;

        BorderStylePropertyChecker ( BorderStylePropertyChecker && ) = delete;
        BorderStylePropertyChecker &operator = ( BorderStylePropertyChecker && ) = delete;

        explicit BorderStylePropertyChecker ( char const *css, BorderStyleProperty::eValue &target ) noexcept;

        ~BorderStylePropertyChecker () override = default;

        [[nodiscard]] Result Process ( PropertyParser::Result &result ) noexcept override;
};

} // namespace pbr


#endif // PBR_BORDER_STYLE_PROPERTY_CHECKER_HPP
