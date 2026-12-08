#include <precompiled_headers.hpp>
#include <av_assert.hpp>
#include <cursor.hpp>
#include <theme.hpp>
#include <ui_slider.hpp>


namespace editor {

UISlider::UISlider ( DIVUIElement &parent,
    std::string_view caption,
    float value,
    float minimum,
    float maximum,
    float defaultValue,
    std::string &&name
) noexcept:
    _lineDIV ( parent,

        {
            ._backgroundColor = theme::TRANSPARENT_COLOR,
            ._backgroundSize = theme::ZERO_LENGTH,
            ._bottom = theme::AUTO_LENGTH,
            ._left = theme::AUTO_LENGTH,
            ._right = theme::ZERO_LENGTH,
            ._top = theme::ZERO_LENGTH,
            ._color = theme::TRANSPARENT_COLOR,
            ._display = pbr::DisplayProperty::eValue::Block,
            ._fontFile {},
            ._fontSize = theme::ZERO_LENGTH,
            ._lineHeight = theme::AUTO_LENGTH,
            ._marginBottom = theme::ZERO_LENGTH,
            ._marginLeft = theme::ZERO_LENGTH,
            ._marginRight = theme::ZERO_LENGTH,
            ._marginTop = theme::ZERO_LENGTH,
            ._paddingBottom = pbr::LengthValue ( pbr::LengthValue::eType::PX, 3.0F ),
            ._paddingLeft = pbr::LengthValue ( pbr::LengthValue::eType::PX, 6.0F ),
            ._paddingRight = pbr::LengthValue ( pbr::LengthValue::eType::PX, 6.0F ),
            ._paddingTop = pbr::LengthValue ( pbr::LengthValue::eType::PX, 3.0F ),
            ._position = pbr::PositionProperty::eValue::Static,
            ._textAlign = pbr::TextAlignProperty::eValue::Left,
            ._verticalAlign = pbr::VerticalAlignProperty::eValue::Top,
            ._width = theme::AUTO_LENGTH,
            ._height = pbr::LengthValue ( pbr::LengthValue::eType::PX, 20.0F )
        },

        name + " (line)"
    ),

    _captionDIV ( _lineDIV,

        {
            ._backgroundColor = theme::TRANSPARENT_COLOR,
            ._backgroundSize = theme::ZERO_LENGTH,
            ._bottom = theme::AUTO_LENGTH,
            ._left = theme::AUTO_LENGTH,
            ._right = theme::ZERO_LENGTH,
            ._top = theme::ZERO_LENGTH,
            ._color = theme::TEXT_COLOR_NORMAL,
            ._display = pbr::DisplayProperty::eValue::InlineBlock,
            ._fontFile { theme::NORMAL_FONT_FAMILY },
            ._fontSize = theme::NORMAL_FONT_SIZE,
            ._lineHeight = theme::AUTO_LENGTH,
            ._marginBottom = theme::ZERO_LENGTH,
            ._marginLeft = theme::ZERO_LENGTH,
            ._marginRight = theme::ZERO_LENGTH,
            ._marginTop = theme::ZERO_LENGTH,
            ._paddingBottom = theme::ZERO_LENGTH,
            ._paddingLeft = theme::ZERO_LENGTH,
            ._paddingRight = theme::ZERO_LENGTH,
            ._paddingTop = pbr::LengthValue ( pbr::LengthValue::eType::PX, 3.0F ),
            ._position = pbr::PositionProperty::eValue::Static,
            ._textAlign = pbr::TextAlignProperty::eValue::Left,
            ._verticalAlign = pbr::VerticalAlignProperty::eValue::Top,
            ._width = theme::PROPERTY_FIRST_COLUMN_WIDTH,
            ._height = theme::AUTO_LENGTH
        },

        name + " (caption)"
    ),

    _captionText ( _captionDIV, caption, name + " (caption)" ),

    _valueDIV ( _lineDIV,

        {
            ._backgroundColor = theme::WIDGET_BACKGROUND_COLOR,
            ._backgroundSize = theme::ZERO_LENGTH,
            ._bottom = theme::AUTO_LENGTH,
            ._left = theme::ZERO_LENGTH,
            ._right = theme::AUTO_LENGTH,
            ._top = theme::ZERO_LENGTH,
            ._color = theme::MAIN_COLOR,
            ._display = pbr::DisplayProperty::eValue::InlineBlock,
            ._fontFile {},
            ._fontSize = theme::NORMAL_FONT_SIZE,
            ._lineHeight = theme::AUTO_LENGTH,
            ._marginBottom = theme::ZERO_LENGTH,
            ._marginLeft = theme::ZERO_LENGTH,
            ._marginRight = theme::ZERO_LENGTH,
            ._marginTop = theme::ZERO_LENGTH,
            ._paddingBottom = theme::ZERO_LENGTH,
            ._paddingLeft = theme::ZERO_LENGTH,
            ._paddingRight = theme::ZERO_LENGTH,
            ._paddingTop = pbr::LengthValue ( pbr::LengthValue::eType::PX, 3.0F ),
            ._position = pbr::PositionProperty::eValue::Relative,
            ._textAlign = pbr::TextAlignProperty::eValue::Center,
            ._verticalAlign = pbr::VerticalAlignProperty::eValue::Top,

            ._width = pbr::LengthValue ( pbr::LengthValue::eType::Percent,
                100.0F,

                {
                    {
                        ._value = -theme::PROPERTY_FIRST_COLUMN_WIDTH.GetValue (),
                        ._type = theme::PROPERTY_FIRST_COLUMN_WIDTH.GetType ()
                    }
                }
            ),

            ._height = theme::WHOLE_LENGTH
        },

        name + " (value)"
    ),

    _progressDIV ( _valueDIV,

        {
            ._backgroundColor = pbr::ColorValue ( 0U, 0U, 0U, 64U ),
            ._backgroundSize = theme::ZERO_LENGTH,
            ._bottom = theme::AUTO_LENGTH,
            ._left = theme::ZERO_LENGTH,
            ._right = theme::AUTO_LENGTH,
            ._top = theme::ZERO_LENGTH,
            ._color = theme::MAIN_COLOR,
            ._display = pbr::DisplayProperty::eValue::Block,
            ._fontFile {},
            ._fontSize = theme::INHERIT_LENGTH,
            ._lineHeight = theme::AUTO_LENGTH,
            ._marginBottom = theme::ZERO_LENGTH,
            ._marginLeft = theme::ZERO_LENGTH,
            ._marginRight = theme::ZERO_LENGTH,
            ._marginTop = theme::ZERO_LENGTH,
            ._paddingBottom = theme::ZERO_LENGTH,
            ._paddingLeft = theme::ZERO_LENGTH,
            ._paddingRight = theme::ZERO_LENGTH,
            ._paddingTop = theme::ZERO_LENGTH,
            ._position = pbr::PositionProperty::eValue::Absolute,
            ._textAlign = pbr::TextAlignProperty::eValue::Inherit,
            ._verticalAlign = pbr::VerticalAlignProperty::eValue::Top,
            ._width = pbr::LengthValue ( pbr::LengthValue::eType::Percent, 10.0F ),
            ._height = theme::WHOLE_LENGTH
        },

        name + " (progress)"
    ),

    _numberDIV ( _valueDIV,

        {
            ._backgroundColor = theme::TRANSPARENT_COLOR,
            ._backgroundSize = theme::ZERO_LENGTH,
            ._bottom = theme::AUTO_LENGTH,
            ._left = theme::ZERO_LENGTH,
            ._right = theme::AUTO_LENGTH,
            ._top = theme::ZERO_LENGTH,
            ._color = theme::MAIN_COLOR,
            ._display = pbr::DisplayProperty::eValue::Block,
            ._fontFile {},
            ._fontSize = theme::NORMAL_FONT_SIZE,
            ._lineHeight = theme::AUTO_LENGTH,
            ._marginBottom = theme::ZERO_LENGTH,
            ._marginLeft = theme::ZERO_LENGTH,
            ._marginRight = theme::ZERO_LENGTH,
            ._marginTop = theme::ZERO_LENGTH,
            ._paddingBottom = theme::ZERO_LENGTH,
            ._paddingLeft = theme::ZERO_LENGTH,
            ._paddingRight = theme::ZERO_LENGTH,
            ._paddingTop = pbr::LengthValue ( pbr::LengthValue::eType::PX, 3.0F ),
            ._position = pbr::PositionProperty::eValue::Absolute,
            ._textAlign = pbr::TextAlignProperty::eValue::Center,
            ._verticalAlign = pbr::VerticalAlignProperty::eValue::Top,
            ._width = theme::WHOLE_LENGTH,
            ._height = theme::WHOLE_LENGTH
        },

        name + " (number)"
    ),

    _number ( _numberDIV, "", name + " (number)" ),
    _minimum ( static_cast<double> ( minimum ) ),
    _maximum ( static_cast<double> ( maximum ) ),
    _range ( _maximum - _minimum ),
    _invRange ( 1.0 / _range ),
    _value ( static_cast<double> ( value )  ),
    _defaultValue ( static_cast<double> ( defaultValue ) )
{
    AV_ASSERT ( minimum < maximum && defaultValue >= minimum && defaultValue <= maximum )

    _captionDIV.AppendChildElement ( _captionText );
    _numberDIV.AppendChildElement ( _number );

    _valueDIV.AppendChildElement ( _progressDIV );
    _valueDIV.AppendChildElement ( _numberDIV );

    _lineDIV.AppendChildElement ( _captionDIV );
    _lineDIV.AppendChildElement ( _valueDIV );

    parent.AppendChildElement ( _lineDIV );

    SwitchToNormalState ();
    UpdateProgress ( ( _value - _minimum ) * _invRange );
}

void UISlider::OnMouseButtonDown ( MouseButtonEvent const &event ) noexcept
{
    ( this->*_onMouseKeyDown ) ( event );
}

void UISlider::OnMouseButtonUp ( MouseButtonEvent const &event ) noexcept
{
    ( this->*_onMouseKeyUp ) ( event );
}

void UISlider::OnMouseMove ( MouseMoveEvent const &event ) noexcept
{
    ( this->*_onMouseMove ) ( event );
}

void UISlider::UpdatedRect () noexcept
{
    _rect.From ( _valueDIV.GetAbsoluteRect () );
}

void UISlider::DumpLayout ( pbr::SVGWriter &writer ) const noexcept
{
    _lineDIV.DumpLayout ( writer );
    _captionDIV.DumpLayout ( writer );
    _valueDIV.DumpLayout ( writer );
    _progressDIV.DumpLayout ( writer );
    _numberDIV.DumpLayout ( writer );
}

void UISlider::Connect ( Callback &&callback ) noexcept
{
    _callback = std::move ( callback );
}

void UISlider::SetValue ( float value ) noexcept
{
    _value = std::clamp ( static_cast<double> ( value ), _minimum, _maximum );
    UpdateProgress ( ( _value - _minimum ) * _invRange );
}

void UISlider::OnMouseLeave () noexcept
{
    _number.SetColor ( theme::MAIN_COLOR );
}

void UISlider::OnMouseButtonDownDrag ( MouseButtonEvent const &/*event*/ ) noexcept
{
    // NOTHING
}

void UISlider::OnMouseButtonUpDrag ( MouseButtonEvent const &event ) noexcept
{
    if ( event._key != eKey::LeftMouseButton ) [[unlikely]]
        return;

    ReleaseMouse ();

    --_eventID;
    SwitchToNormalState ();
}

void UISlider::OnMouseMoveDrag ( MouseMoveEvent const &event ) noexcept
{
    UpdateValue ( event._x );
}

void UISlider::OnMouseButtonDownNormal ( MouseButtonEvent const &event ) noexcept
{
    if ( event._key == eKey::RightMouseButton ) [[unlikely]]
    {
        _value = _defaultValue;
        UpdateProgress ( ( _defaultValue - _minimum ) * _invRange );
        _callback ( _defaultValue );
        return;
    }

    if ( event._key != eKey::LeftMouseButton ) [[unlikely]]
        return;

    _number.SetColor ( theme::PRESS_COLOR );
    UpdateValue ( event._x );
    SwitchToDragState ();
}

void UISlider::OnMouseButtonUpNormal ( MouseButtonEvent const &/*event*/ ) noexcept
{
    // NOTHING
}

void UISlider::OnMouseMoveNormal ( MouseMoveEvent const &event ) noexcept
{
    Widget::OnMouseMove ( event );

    if ( event._eventID - std::exchange ( _eventID, event._eventID ) < 2U ) [[likely]]
        return;

    ChangeCursor ( eCursor::Arrow );
    _number.SetColor ( theme::HOVER_COLOR );
}

void UISlider::SwitchToDragState () noexcept
{
    _onMouseKeyDown = &UISlider::OnMouseButtonDownDrag;
    _onMouseKeyUp = &UISlider::OnMouseButtonUpDrag;
    _onMouseMove = &UISlider::OnMouseMoveDrag;

    CaptureMouse ();
}

void UISlider::SwitchToNormalState () noexcept
{
    _onMouseKeyDown = &UISlider::OnMouseButtonDownNormal;
    _onMouseKeyUp = &UISlider::OnMouseButtonUpNormal;
    _onMouseMove = &UISlider::OnMouseMoveNormal;
}

void UISlider::UpdateProgress ( double progress ) noexcept
{
    _progressDIV.GetCSS ()._width = pbr::LengthValue ( pbr::LengthValue::eType::Percent,
        100.0F * static_cast<float> ( progress )
    );

    char buf[ 128U ];

    _number.SetText (
        std::string ( buf, static_cast<size_t> ( std::snprintf ( buf, std::size ( buf ), "%.05f", _value ) ) )
    );
}

void UISlider::UpdateValue ( int32_t mouseX ) noexcept
{
    int32_t const x = std::clamp ( mouseX, _rect._left, _rect._right );
    auto const progress = static_cast<double> ( x - _rect._left ) / static_cast<double> ( _rect.GetWidth () );

    if ( double const old = std::exchange ( _value, _minimum + _range * progress ); old != _value ) [[likely]]
    {
        UpdateProgress ( progress );
        _callback ( _value );
    }
}

} // namespace editor
