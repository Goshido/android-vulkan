#ifndef EDITOR_SET_STRING_PROPERTY_ACTION_HPP
#define EDITOR_SET_STRING_PROPERTY_ACTION_HPP


#include "action.hpp"
#include "string_property.hpp"


namespace editor {

class SetStringPropertyAction final : public Action
{
    private:
        StringProperty      *_property = nullptr;
        std::string         _before {};
        std::string         _after {};

    public:
        SetStringPropertyAction () = delete;

        SetStringPropertyAction ( SetStringPropertyAction const & ) = delete;
        SetStringPropertyAction &operator = ( SetStringPropertyAction const & ) = delete;

        SetStringPropertyAction ( SetStringPropertyAction && ) = default;
        SetStringPropertyAction &operator = ( SetStringPropertyAction && ) = default;

        explicit SetStringPropertyAction ( StringProperty &property, std::string const &now ) noexcept;

        ~SetStringPropertyAction () override = default;

    private:
        void Redo () noexcept override;
        void Undo () noexcept override;
};

} // namespace editor


#endif // EDITOR_SET_STRING_PROPERTY_ACTION_HPP
