#ifndef PBR_BORDER_WIDTH_PROPERTY_CHECKER_HPP
#define PBR_BORDER_WIDTH_PROPERTY_CHECKER_HPP


#include "length_value.hpp"
#include "property_checker.hpp"


namespace pbr {

class BorderWidthPropertyChecker final : public PropertyChecker
{
    private:
        LengthValue     &_target;

    public:
        BorderWidthPropertyChecker () = delete;

        BorderWidthPropertyChecker ( BorderWidthPropertyChecker const & ) = delete;
        BorderWidthPropertyChecker &operator = ( BorderWidthPropertyChecker const & ) = delete;

        BorderWidthPropertyChecker ( BorderWidthPropertyChecker && ) = delete;
        BorderWidthPropertyChecker &operator = ( BorderWidthPropertyChecker && ) = delete;

        explicit BorderWidthPropertyChecker ( char const *css, LengthValue &target ) noexcept;

        ~BorderWidthPropertyChecker () override = default;

        [[nodiscard]] Result Process ( PropertyParser::Result &result ) noexcept override;
};

} // namespace pbr


#endif // PBR_BORDER_WIDTH_PROPERTY_CHECKER_HPP
