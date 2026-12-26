#ifndef EDITOR_UI_PROPERTY_DIALOG_HPP
#define EDITOR_UI_PROPERTY_DIALOG_HPP


#include "check_box_info.hpp"
#include "edit_box_info.hpp"
#include "float_info.hpp"
#include "int_info.hpp"
#include "name_info.hpp"
#include "slider_info.hpp"
#include "ui_close_button.hpp"
#include "ui_dialog_box.hpp"
#include "ui_separator.hpp"


namespace editor {

class UIPropertyDialog final : public UIDialogBox
{
    private:
        DIVUIElement                                    _headerLine;
        UILabel                                         _headerText;
        UICloseButton                                   _closeButton;

        std::vector<CheckBoxInfo>                       _checkBoxes {};
        std::vector<EditBoxInfo>                        _editBoxes {};
        std::vector<FloatInfo>                          _floats {};
        std::vector<IntInfo>                            _integers {};
        std::vector<NameInfo>                           _names {};
        std::vector<std::unique_ptr<UISeparator>>       _separators {};
        std::vector<SliderInfo>                         _sliders {};

        bool                                            _firstSubmit = true;

    public:
        UIPropertyDialog () = delete;

        UIPropertyDialog ( UIPropertyDialog const & ) = delete;
        UIPropertyDialog &operator = ( UIPropertyDialog const & ) = delete;

        UIPropertyDialog ( UIPropertyDialog && ) = delete;
        UIPropertyDialog &operator = ( UIPropertyDialog && ) = delete;

        explicit UIPropertyDialog ( UICloseButton::Callback &&onClose ) noexcept;

        ~UIPropertyDialog () override = default;

        void GetRect ( Rect &target ) const noexcept;
        void Disconnect () noexcept;
        [[nodiscard]] DIVUIElement &GetBody () noexcept;

        void AppendSeparator () noexcept;
        void Append ( std::string_view name, StringProperty &property ) noexcept;
        void Append ( std::string_view name, BoolProperty &property ) noexcept;
        void Append ( std::string_view name, FloatProperty &property ) noexcept;
        void Append ( std::string_view name, IntProperty &property ) noexcept;

        void Append ( std::string_view name,
            FloatProperty &property,
            float minimum,
            float maximum,
            float defaultValue
        ) noexcept;

        void Append ( StringProperty &componentName,
            bool &componentCollapse,
            bool &componentEdit,
            std::string_view componentGlyph
        ) noexcept;

    private:
        [[nodiscard]] bool HasChild ( Widget const &child ) const noexcept override;
        void OnMouseButtonDown ( MouseButtonEvent const &event ) noexcept override;
        void OnMouseButtonUp ( MouseButtonEvent const &event ) noexcept;
        void OnMouseMove ( MouseMoveEvent const &event ) noexcept override;

        void DumpLayout ( pbr::SVGWriter &writer ) const noexcept override;
        void Submit ( pbr::UIElement::SubmitInfo &info ) noexcept override;
};

} // namespace editor


#endif // EDITOR_UI_PROPERTY_DIALOG_HPP
