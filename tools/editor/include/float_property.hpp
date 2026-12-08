#ifndef EDITOR_FLOAT_PROPERTY_HPP
#define EDITOR_FLOAT_PROPERTY_HPP


#include "property.hpp"


namespace editor {

class FloatProperty final : public Property
{
    private:
        float       _value = false;

    public:
        explicit FloatProperty () = default;

        FloatProperty ( FloatProperty const & ) = delete;
        FloatProperty &operator = ( FloatProperty const & ) = delete;
        FloatProperty &operator = ( float value ) noexcept;

        FloatProperty ( FloatProperty && ) = delete;
        FloatProperty &operator = ( FloatProperty && ) = delete;

        FloatProperty ( float value ) noexcept;

        ~FloatProperty () override = default;

        [[nodiscard]] operator float () const noexcept;
};

} // namespace editor


#endif // EDITOR_FLOAT_PROPERTY_HPP
