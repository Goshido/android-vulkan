#ifndef EDITOR_CHECK_BOX_INFO_HPP
#define EDITOR_CHECK_BOX_INFO_HPP


#include "bool_property.hpp"
#include "ui_check_box.hpp"


namespace editor {


class CheckBoxInfo final
{
    public:
        std::unique_ptr<UICheckBox>     _checkBox {};

    private:
        BoolProperty                    *_property = nullptr;
        Property::Connection            _connection = 42U;

    public:
        CheckBoxInfo () = delete;

        CheckBoxInfo ( CheckBoxInfo const & ) = delete;
        CheckBoxInfo &operator = ( CheckBoxInfo const & ) = delete;

        CheckBoxInfo ( CheckBoxInfo &&other ) noexcept;
        CheckBoxInfo &operator = ( CheckBoxInfo &&other ) noexcept;

        explicit CheckBoxInfo ( DIVUIElement &root, std::string_view caption, BoolProperty &property ) noexcept;

        ~CheckBoxInfo () noexcept;

        void Disconnect () noexcept;
        void DumpLayout ( pbr::SVGWriter &writer ) const noexcept;
};


} // namespace editor


#endif // EDITOR_CHECK_BOX_INFO_HPP
