#ifndef EDITOR_SET_FLOAT_PROPERTY_ACTION_HPP
#define EDITOR_SET_FLOAT_PROPERTY_ACTION_HPP


#include "action.hpp"
#include "float_property.hpp"


namespace editor {

class SetFloatPropertyAction final : public Action
{
    private:
        FloatProperty       *_property = nullptr;
        float               _before = 0.0F;
        float               _after = 0.0F;

    public:
        SetFloatPropertyAction () = delete;

        SetFloatPropertyAction ( SetFloatPropertyAction const & ) = delete;
        SetFloatPropertyAction &operator = ( SetFloatPropertyAction const & ) = delete;

        SetFloatPropertyAction ( SetFloatPropertyAction && ) = default;
        SetFloatPropertyAction &operator = ( SetFloatPropertyAction && ) = default;

        explicit SetFloatPropertyAction ( FloatProperty &property, float before, float after ) noexcept;

        ~SetFloatPropertyAction () override = default;

    private:
        void Redo () noexcept override;
        void Undo () noexcept override;
};

} // namespace editor


#endif // EDITOR_SET_FLOAT_PROPERTY_ACTION_HPP
