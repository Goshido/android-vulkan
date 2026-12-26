#include <precompiled_headers.hpp>
#include <message_queue.hpp>
#include <theme.hpp>
#include <ui_property_dialog.hpp>
#include <workspace.hpp>


namespace editor {

UIPropertyDialog::UIPropertyDialog ( UICloseButton::Callback &&onClose ) noexcept:
    UIDialogBox ( "Properties" ),

    _headerLine ( _div,

        {
            ._borderColor = theme::TRANSPARENT_COLOR,
            ._borderWidth = theme::ZERO_LENGTH,
            ._backgroundColor = theme::HEADER_COLOR,
            ._backgroundSize = theme::ZERO_LENGTH,
            ._bottom = theme::AUTO_LENGTH,
            ._left = theme::AUTO_LENGTH,
            ._right = theme::ZERO_LENGTH,
            ._top = theme::ZERO_LENGTH,
            ._color = theme::TRANSPARENT_COLOR,
            ._display = pbr::DisplayProperty::eValue::Block,
            ._fontFile { theme::NORMAL_FONT_FAMILY.data (), theme::NORMAL_FONT_FAMILY.size () },
            ._fontSize = theme::HEADER_FONT_SIZE,
            ._lineHeight = theme::AUTO_LENGTH,
            ._marginBottom = pbr::LengthValue ( pbr::LengthValue::eType::PX, 2.0F ),
            ._marginLeft = theme::ZERO_LENGTH,
            ._marginRight = theme::ZERO_LENGTH,
            ._marginTop = theme::ZERO_LENGTH,
            ._paddingBottom = theme::ZERO_LENGTH,
            ._paddingLeft = theme::ZERO_LENGTH,
            ._paddingRight = theme::ZERO_LENGTH,
            ._paddingTop = theme::ZERO_LENGTH,
            ._borderStyle = pbr::BorderStyleProperty::eValue::None,
            ._position = pbr::PositionProperty::eValue::Relative,
            ._textAlign = pbr::TextAlignProperty::eValue::Left,
            ._verticalAlign = pbr::VerticalAlignProperty::eValue::Top,
            ._width = theme::WHOLE_LENGTH,
            ._height = theme::HEADER_HEIGHT
        },

        "Header line"
    ),

    _headerText ( _headerLine, "Properties", "Header"),
    _closeButton ( _headerLine, "Close button" )
{
    pbr::CSSComputedValues &headerTextStyle = _headerText.GetCSS ();
    headerTextStyle._fontSize = theme::HEADER_FONT_SIZE;
    headerTextStyle._textAlign = pbr::TextAlignProperty::eValue::Center;
    headerTextStyle._paddingTop = theme::HEADER_VERTICAL_PADDING;
    headerTextStyle._width = theme::WHOLE_LENGTH;

    pbr::CSSComputedValues &closeButtonStyle = _closeButton.GetCSS ();
    closeButtonStyle._top = pbr::LengthValue ( pbr::LengthValue::eType::PX, 4.0F );
    closeButtonStyle._right = pbr::LengthValue ( pbr::LengthValue::eType::PX, 4.0F );

    _closeButton.Connect ( std::move ( onClose ) );
    _div.PrependChildElement ( _headerLine );
}

void UIPropertyDialog::GetRect ( Rect &target ) const noexcept
{
    target.From ( _div.GetAbsoluteRect () );
}

void UIPropertyDialog::Disconnect () noexcept
{
    for ( auto &checkBox : _checkBoxes )
        checkBox.Disconnect ();

    for ( auto &editBox : _editBoxes )
        editBox.Disconnect ();

    for ( auto &value : _floats )
        value.Disconnect ();

    for ( auto &value : _integers )
        value.Disconnect ();

    for ( auto &name : _names )
        name.Disconnect ();

    for ( auto &slider : _sliders )
    {
        slider.Disconnect ();
    }
}

DIVUIElement &UIPropertyDialog::GetBody () noexcept
{
    return _div;
}

void UIPropertyDialog::AppendSeparator () noexcept
{
    _separators.push_back ( std::make_unique<UISeparator> ( _div, "property: separator" ) );
}

void UIPropertyDialog::Append ( std::string_view name, StringProperty &property ) noexcept
{
    _editBoxes.push_back ( EditBoxInfo ( _div, name, property ) );
}

void UIPropertyDialog::Append ( std::string_view name, BoolProperty &property ) noexcept
{
    _checkBoxes.push_back ( CheckBoxInfo ( _div, name, property ) );
}

void UIPropertyDialog::Append ( std::string_view name, FloatProperty &property ) noexcept
{
    _floats.push_back ( FloatInfo ( _div, name, property ) );
}

void UIPropertyDialog::Append ( std::string_view name, IntProperty &property ) noexcept
{
    _integers.push_back ( IntInfo ( _div, name, property ) );
}

void UIPropertyDialog::Append ( std::string_view name,
    FloatProperty &property,
    float minimum,
    float maximum,
    float defaultValue
) noexcept
{
    _sliders.push_back ( SliderInfo ( _div, name, property, minimum, maximum, defaultValue ) );
}

void UIPropertyDialog::Append ( StringProperty &componentName,
    bool &componentCollapse,
    bool &componentEdit,
    std::string_view componentGlyph
) noexcept
{
    _names.push_back ( NameInfo ( _div, componentName, componentCollapse, componentEdit, componentGlyph ) );
}

bool UIPropertyDialog::HasChild ( Widget const &child ) const noexcept
{
    if ( this == &child || _closeButton.HasChild ( child ) )
        return true;

    for ( SliderInfo const &slider : _sliders )
    {
        if ( slider._slider.get () == &child )
        {
            return true;
        }
    }

    for ( NameInfo const &name : _names )
    {
        if ( name.HasChild ( child ) )
        {
            return true;
        }
    }

    for ( EditBoxInfo const &editBox : _editBoxes )
    {
        if ( editBox._editBox.get () == &child )
        {
            return true;
        }
    }

    for ( FloatInfo const &value : _floats )
    {
        if ( value._editBox.get () == &child )
        {
            return true;
        }
    }

    for ( IntInfo const &value : _integers )
    {
        if ( value._editBox.get () == &child )
        {
            return true;
        }
    }

    for ( CheckBoxInfo const &checkBox : _checkBoxes )
    {
        if ( checkBox._checkBox.get () == &child )
        {
            return true;
        }
    }

    return false;
}

void UIPropertyDialog::OnMouseButtonDown ( MouseButtonEvent const &event ) noexcept
{
    if ( _closeButton.IsOverlapped ( event._x, event._y ) )
    {
        _closeButton.OnMouseButtonDown ( event );
        return;
    }

    for ( SliderInfo const &slider : _sliders )
    {
        if ( UISlider &control = *slider._slider; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseButtonDown ( event );
            return;
        }
    }

    for ( NameInfo const &name : _names )
    {
        if ( name.OnMouseButtonDown ( event ) )
        {
            return;
        }
    }

    for ( FloatInfo const &value : _floats )
    {
        if ( UIEditBox &control = *value._editBox; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseButtonDown ( event );
            return;
        }
    }

    for ( IntInfo const &value : _integers )
    {
        if ( UIEditBox &control = *value._editBox; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseButtonDown ( event );
            return;
        }
    }

    for ( EditBoxInfo const &editBox : _editBoxes )
    {
        if ( UIEditBox &control = *editBox._editBox; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseButtonDown ( event );
            return;
        }
    }

    for ( CheckBoxInfo const &checkBox : _checkBoxes )
    {
        if ( UICheckBox &control = *checkBox._checkBox; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseButtonDown ( event );
            return;
        }
    }

    UIDialogBox::OnMouseButtonDown ( event );
}

void UIPropertyDialog::OnMouseButtonUp ( MouseButtonEvent const &event ) noexcept
{
    if ( _closeButton.IsOverlapped ( event._x, event._y ) )
    {
        _closeButton.OnMouseButtonUp ( event );
        return;
    }

    for ( SliderInfo const &slider : _sliders )
    {
        if ( UISlider &control = *slider._slider; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseButtonUp ( event );
            return;
        }
    }

    for ( NameInfo const &name : _names )
    {
        if ( name.OnMouseButtonUp ( event ) )
        {
            return;
        }
    }

    for ( FloatInfo const &value : _floats )
    {
        if ( UIEditBox &control = *value._editBox; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseButtonUp ( event );
            return;
        }
    }

    for ( IntInfo const &value : _integers )
    {
        if ( UIEditBox &control = *value._editBox; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseButtonUp ( event );
            return;
        }
    }

    for ( EditBoxInfo const &editBox : _editBoxes )
    {
        if ( UIEditBox &control = *editBox._editBox; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseButtonUp ( event );
            return;
        }
    }

    for ( CheckBoxInfo const &checkBox : _checkBoxes )
    {
        if ( UICheckBox &control = *checkBox._checkBox; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseButtonUp ( event );
            return;
        }
    }

    UIDialogBox::OnMouseButtonUp ( event );
}

void UIPropertyDialog::OnMouseMove ( MouseMoveEvent const &event ) noexcept
{
    if ( _dragState )
    {
        UIDialogBox::OnMouseMove ( event );
        return;
    }

    if ( _closeButton.IsOverlapped ( event._x, event._y ) )
    {
        _closeButton.OnMouseMove ( event );
        return;
    }

    for ( SliderInfo const &slider : _sliders )
    {
        if ( UISlider &control = *slider._slider; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseMove ( event );
            return;
        }
    }

    for ( NameInfo const &name : _names )
    {
        if ( name.OnMouseMove ( event ) )
        {
            return;
        }
    }

    for ( FloatInfo const &value : _floats )
    {
        if ( UIEditBox &control = *value._editBox; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseMove ( event );
            return;
        }
    }

    for ( IntInfo const &value : _integers )
    {
        if ( UIEditBox &control = *value._editBox; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseMove ( event );
            return;
        }
    }

    for ( EditBoxInfo const &editBox : _editBoxes )
    {
        if ( UIEditBox &control = *editBox._editBox; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseMove ( event );
            return;
        }
    }

    for ( CheckBoxInfo const &checkBox : _checkBoxes )
    {
        if ( UICheckBox &control = *checkBox._checkBox; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseMove ( event );
            return;
        }
    }

    UIDialogBox::OnMouseMove ( event );
}

void UIPropertyDialog::DumpLayout ( pbr::SVGWriter &writer ) const noexcept
{
    _div.DumpLayout ( writer );
    _headerLine.DumpLayout ( writer );

    _headerText.DumpLayout ( writer );
    _closeButton.DumpLayout ( writer );

    for ( CheckBoxInfo const &checkBox : _checkBoxes )
        checkBox.DumpLayout ( writer );

    for ( EditBoxInfo const &editBox : _editBoxes )
        editBox.DumpLayout ( writer );

    for ( FloatInfo const &value : _floats )
        value.DumpLayout ( writer );

    for ( IntInfo const &value : _integers )
        value.DumpLayout ( writer );

    for ( NameInfo const &name : _names )
        name.DumpLayout ( writer );

    for ( auto const &separator : _separators )
        separator->DumpLayout ( writer );

    for ( SliderInfo const &slider : _sliders )
    {
        slider.DumpLayout ( writer );
    }
}

void UIPropertyDialog::Submit ( pbr::UIElement::SubmitInfo &info ) noexcept
{
    UIDialogBox::Submit ( info );

    for ( CheckBoxInfo const &checkBox : _checkBoxes )
        checkBox._checkBox->UpdateRect ();

    for ( EditBoxInfo const &editBox : _editBoxes )
        editBox._editBox->UpdateRect ();

    for ( FloatInfo const &value : _floats )
        value._editBox->UpdateRect ();

    for ( IntInfo const &value : _integers )
        value._editBox->UpdateRect ();

    for ( SliderInfo const &slider : _sliders )
        slider._slider->UpdateRect ();

    for ( NameInfo const &name : _names )
        name.UpdateRect ();

    _closeButton.UpdateRect ();

    if ( std::exchange ( _firstSubmit, false ) ) [[unlikely]]
    {
        MessageQueue::Instance ().EnqueueBack ( Message ( eMessageType::TriggerMouseMove ) );
    }
}

} // namespace editor
