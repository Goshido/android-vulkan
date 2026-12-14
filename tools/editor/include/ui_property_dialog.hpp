#ifndef EDITOR_UI_PROPERTY_DIALOG_HPP
#define EDITOR_UI_PROPERTY_DIALOG_HPP


#include "bool_property.hpp"
#include "float_property.hpp"
#include "int_property.hpp"
#include "string_property.hpp"
#include "ui_check_box.hpp"
#include "ui_close_button.hpp"
#include "ui_component_header.hpp"
#include "ui_dialog_box.hpp"
#include "ui_edit_box.hpp"
#include "ui_separator.hpp"
#include "ui_slider.hpp"


namespace editor {

class UIPropertyDialog final : public UIDialogBox
{
    private:
        class CheckBoxInfo final
        {
            public:
                std::unique_ptr<UICheckBox>                 _checkBox {};

            private:
                BoolProperty                                *_property = nullptr;
                Property::Connection                        _connection = 42U;

            public:
                CheckBoxInfo () = delete;

                CheckBoxInfo ( CheckBoxInfo const & ) = delete;
                CheckBoxInfo &operator = ( CheckBoxInfo const & ) = delete;

                CheckBoxInfo ( CheckBoxInfo &&other ) noexcept;
                CheckBoxInfo &operator = ( CheckBoxInfo &&other ) noexcept;

                explicit CheckBoxInfo ( DIVUIElement &root,
                    std::string_view caption,
                    BoolProperty &property
                ) noexcept;

                ~CheckBoxInfo () noexcept;

                void Disconnect () noexcept;
                void DumpLayout ( pbr::SVGWriter &writer ) const noexcept;
        };

        class EditBoxInfo final
        {
            public:
                std::unique_ptr<UIEditBox>                  _editBox {};

            private:
                StringProperty                              *_property = nullptr;
                Property::Connection                        _connection = 42U;
                std::unique_ptr<std::string>                _committed {};

            public:
                EditBoxInfo () = delete;

                EditBoxInfo ( EditBoxInfo const & ) = delete;
                EditBoxInfo &operator = ( EditBoxInfo const & ) = delete;

                EditBoxInfo ( EditBoxInfo &&other ) noexcept;
                EditBoxInfo &operator = ( EditBoxInfo &&other ) noexcept;

                explicit EditBoxInfo ( DIVUIElement &root,
                    std::string_view caption,
                    StringProperty &property
                ) noexcept;

                ~EditBoxInfo () noexcept;

                void Disconnect () noexcept;
                void DumpLayout ( pbr::SVGWriter &writer ) const noexcept;
        };

        class FloatInfo final
        {
            public:
                std::unique_ptr<UIEditBox>                  _editBox {};

            private:
                FloatProperty                               *_property = nullptr;
                Property::Connection                        _connection = 42U;
                std::unique_ptr<float>                      _committed {};

            public:
                FloatInfo () = delete;

                FloatInfo ( FloatInfo const & ) = delete;
                FloatInfo &operator = ( FloatInfo const & ) = delete;

                FloatInfo ( FloatInfo &&other ) noexcept;
                FloatInfo &operator = ( FloatInfo &&other ) noexcept;

                explicit FloatInfo ( DIVUIElement &root,
                    std::string_view caption,
                    FloatProperty &property
                ) noexcept;

                ~FloatInfo () noexcept;

                void Disconnect () noexcept;
                void DumpLayout ( pbr::SVGWriter &writer ) const noexcept;

            private:
                static void Commit ( FloatProperty &property, float &committed, std::string const &value ) noexcept;
                [[nodiscard]] static std::string_view ToString ( float value ) noexcept;
        };

        class IntInfo final
        {
            public:
                std::unique_ptr<UIEditBox>                  _editBox {};

            private:
                IntProperty                                 *_property = nullptr;
                Property::Connection                        _connection = 42U;
                std::unique_ptr<int32_t>                    _committed {};

            public:
                IntInfo () = delete;

                IntInfo ( IntInfo const & ) = delete;
                IntInfo &operator = ( IntInfo const & ) = delete;

                IntInfo ( IntInfo &&other ) noexcept;
                IntInfo &operator = ( IntInfo &&other ) noexcept;

                explicit IntInfo ( DIVUIElement &root,
                    std::string_view caption,
                    IntProperty &property
                ) noexcept;

                ~IntInfo () noexcept;

                void Disconnect () noexcept;
                void DumpLayout ( pbr::SVGWriter &writer ) const noexcept;

            private:
                static void Commit ( IntProperty &property, int32_t &committed, std::string const &value ) noexcept;
                [[nodiscard]] static std::string_view ToString ( int32_t value ) noexcept;
        };

        class NameInfo final
        {
            public:
                std::unique_ptr<UIComponentHeader>          _header {};
                std::unique_ptr<UIEditBox>                  _editBox {};

            private:
                StringProperty                              *_property = nullptr;
                Property::Connection                        _connection = 42U;
                std::unique_ptr<std::string>                _committed {};

            public:
                NameInfo () = delete;

                NameInfo ( NameInfo const & ) = delete;
                NameInfo &operator = ( NameInfo const & ) = delete;

                NameInfo ( NameInfo &&other ) noexcept;
                NameInfo &operator = ( NameInfo &&other ) noexcept;

                explicit NameInfo ( DIVUIElement &root,
                    StringProperty &componentName,
                    bool &componentCollapse,
                    bool &componentEdit,
                    std::string_view componentGlyph
                ) noexcept;

                ~NameInfo () noexcept;

                void Disconnect () noexcept;
                void DumpLayout ( pbr::SVGWriter &writer ) const noexcept;
                [[nodiscard]] bool HasChild ( Widget const &child ) const noexcept;
                void UpdateRect () const noexcept;

                [[nodiscard]] bool OnMouseButtonDown ( MouseButtonEvent const &event ) const noexcept;
                [[nodiscard]] bool OnMouseButtonUp ( MouseButtonEvent const &event ) const noexcept;
                [[nodiscard]] bool OnMouseMove ( MouseMoveEvent const &event ) const noexcept;
        };

        class SliderInfo final
        {
            public:
                std::unique_ptr<UISlider>                   _slider {};

            private:
                FloatProperty                               *_property = nullptr;
                Property::Connection                        _connection = 42U;

            public:
                SliderInfo () = delete;

                SliderInfo ( SliderInfo const & ) = delete;
                SliderInfo &operator = ( SliderInfo const & ) = delete;

                SliderInfo ( SliderInfo &&other ) noexcept;
                SliderInfo &operator = ( SliderInfo &&other ) noexcept;

                explicit SliderInfo ( DIVUIElement &root,
                    std::string_view caption,
                    FloatProperty &property,
                    float minimum,
                    float maximum,
                    float defaultValue
                ) noexcept;

                ~SliderInfo () noexcept;

                void Disconnect () noexcept;
                void DumpLayout ( pbr::SVGWriter &writer ) const noexcept;
        };

    private:
        DIVUIElement                                        _headerLine;
        UILabel                                             _headerText;
        UICloseButton                                       _closeButton;

        std::vector<CheckBoxInfo>                           _checkBoxes {};
        std::vector<EditBoxInfo>                            _editBoxes {};
        std::vector<FloatInfo>                              _floats {};
        std::vector<IntInfo>                                _integers {};
        std::vector<NameInfo>                               _names {};
        std::vector<std::unique_ptr<UISeparator>>           _separators {};
        std::vector<SliderInfo>                             _sliders {};

        bool                                                _firstSubmit = true;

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
