#ifndef EDITOR_INT_PROPERTY_HPP
#define EDITOR_INT_PROPERTY_HPP


#include "property.hpp"


namespace editor {

class IntProperty final : public Property
{
    private:
        int32_t     _value = false;

    public:
        explicit IntProperty () = default;

        IntProperty ( IntProperty const & ) = delete;
        IntProperty &operator = ( IntProperty const & ) = delete;
        IntProperty &operator = ( int32_t value ) noexcept;

        IntProperty ( IntProperty && ) = delete;
        IntProperty &operator = ( IntProperty && ) = delete;

        IntProperty ( int32_t value ) noexcept;

        ~IntProperty () override = default;

        [[nodiscard]] operator int32_t () const noexcept;
};

} // namespace editor


#endif // EDITOR_INT_PROPERTY_HPP
