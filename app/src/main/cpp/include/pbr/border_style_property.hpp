#ifndef PBR_BORDER_STYLE_PROPERTY_HPP
#define PBR_BORDER_STYLE_PROPERTY_HPP


#include "property.hpp"


namespace pbr {

class BorderStyleProperty final : public Property
{
    public:
        enum class eValue : uint8_t
        {
            None,
            Solid
        };

    private:
        eValue      _value = eValue::None;

    public:
        BorderStyleProperty () = delete;

        BorderStyleProperty ( BorderStyleProperty const & ) = default;
        BorderStyleProperty &operator = ( BorderStyleProperty const & ) = default;

        BorderStyleProperty ( BorderStyleProperty && ) = default;
        BorderStyleProperty &operator = ( BorderStyleProperty && ) = default;

        explicit BorderStyleProperty ( eValue value ) noexcept;

        ~BorderStyleProperty () override = default;

        [[nodiscard]] eValue GetValue () const noexcept;
};

} // namespace pbr


#endif // PBR_BORDER_STYLE_PROPERTY_HPP
