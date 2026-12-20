#include <precompiled_headers.hpp>
#include <cursor.hpp>
#include <glyphs.hpp>
#include <theme.hpp>
#include <ui_check_box.hpp>


namespace editor {

UICheckBox::UICheckBox ( DIVUIElement &parent,
    std::string_view caption,
    eState state,
    std::string &&name
) noexcept:
    _lineDIV ( parent,

        {
            ._borderColor = theme::TRANSPARENT_COLOR,
            ._borderWidth = theme::ZERO_LENGTH,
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
            ._borderStyle = pbr::BorderStyleProperty::eValue::None,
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
            ._borderColor = theme::TRANSPARENT_COLOR,
            ._borderWidth = theme::ZERO_LENGTH,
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
            ._borderStyle = pbr::BorderStyleProperty::eValue::None,
            ._position = pbr::PositionProperty::eValue::Static,
            ._textAlign = pbr::TextAlignProperty::eValue::Left,
            ._verticalAlign = pbr::VerticalAlignProperty::eValue::Top,
            ._width = theme::PROPERTY_FIRST_COLUMN_WIDTH,
            ._height = theme::AUTO_LENGTH
        },

        name + " (caption)"
    ),

    _captionText ( _captionDIV, caption, name + " (caption)" ),

    _stateDIV ( _lineDIV,

        {
            ._borderColor = theme::TRANSPARENT_COLOR,
            ._borderWidth = theme::ZERO_LENGTH,
            ._backgroundColor = theme::TRANSPARENT_COLOR,
            ._backgroundSize = theme::ZERO_LENGTH,
            ._bottom = theme::AUTO_LENGTH,
            ._left = theme::AUTO_LENGTH,
            ._right = theme::ZERO_LENGTH,
            ._top = theme::ZERO_LENGTH,
            ._color = theme::MAIN_COLOR,
            ._display = pbr::DisplayProperty::eValue::InlineBlock,
            ._fontFile { glyph::FONT_FAMILY },
            ._fontSize = theme::NORMAL_FONT_SIZE,
            ._lineHeight = theme::AUTO_LENGTH,
            ._marginBottom = theme::ZERO_LENGTH,
            ._marginLeft = theme::ZERO_LENGTH,
            ._marginRight = theme::ZERO_LENGTH,
            ._marginTop = pbr::LengthValue ( pbr::LengthValue::eType::PX, 1.0F ),
            ._paddingBottom = theme::ZERO_LENGTH,
            ._paddingLeft = theme::ZERO_LENGTH,
            ._paddingRight = theme::ZERO_LENGTH,
            ._paddingTop = pbr::LengthValue ( pbr::LengthValue::eType::PX, 3.0F ),
            ._borderStyle = pbr::BorderStyleProperty::eValue::None,
            ._position = pbr::PositionProperty::eValue::Static,
            ._textAlign = pbr::TextAlignProperty::eValue::Left,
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

        name + " (state)"
    ),

    _stateIcon ( _stateDIV,

        state == eState::Check ?
            glyph::CHECKBOX_CHECK :
            state == eState::Uncheck ? glyph::CHECKBOX_UNCHECK : glyph::CHECKBOX_MULTI,

        name + " (icon)"
    ),

    _state ( state )
{
    _captionDIV.AppendChildElement ( _captionText );
    _lineDIV.AppendChildElement ( _captionDIV );

    _stateDIV.AppendChildElement ( _stateIcon );
    _lineDIV.AppendChildElement ( _stateDIV );

    parent.AppendChildElement ( _lineDIV );
}

void UICheckBox::OnMouseButtonDown ( MouseButtonEvent const &event ) noexcept
{
    if ( event._key == eKey::LeftMouseButton ) [[likely]]
    {
        _stateIcon.SetColor ( theme::PRESS_COLOR );
    }
}

void UICheckBox::OnMouseButtonUp ( MouseButtonEvent const &event ) noexcept
{
    if ( event._key != eKey::LeftMouseButton ) [[unlikely]]
        return;

    switch ( _state )
    {
        case eState::Check:
            _state = eState::Uncheck;
            _stateIcon.SetText ( glyph::CHECKBOX_UNCHECK );
        break;

        case eState::Uncheck:
            [[fallthrough]];
        case eState::Multi:
            _state = eState::Check;
            _stateIcon.SetText ( glyph::CHECKBOX_CHECK );
        break;

        default:
            // IMPOSSIBLE
        break;
    }

    _callback ( _state );
    _stateIcon.SetColor ( theme::HOVER_COLOR );
}

void UICheckBox::OnMouseMove ( MouseMoveEvent const &event ) noexcept
{
    Widget::OnMouseMove ( event );

    if ( event._eventID - std::exchange ( _eventID, event._eventID ) >= 2U ) [[unlikely]]
    {
        ChangeCursor ( eCursor::Arrow );
        _stateIcon.SetColor ( theme::HOVER_COLOR );
    }
}

void UICheckBox::UpdateRect () noexcept
{
    _rect.From ( _stateDIV.GetAbsoluteRect () );
}

void UICheckBox::DumpLayout ( pbr::SVGWriter &writer ) const noexcept
{
    _lineDIV.DumpLayout ( writer );
    _captionDIV.DumpLayout ( writer );
    _stateDIV.DumpLayout ( writer );
}

void UICheckBox::Connect ( Callback &&callback ) noexcept
{
    _callback = std::move ( callback );
}

void UICheckBox::SetValue ( eState state ) noexcept
{
    _state = state;

    switch ( _state )
    {
        case eState::Check:
            _stateIcon.SetText ( glyph::CHECKBOX_CHECK );
        break;

        case eState::Uncheck:
            _stateIcon.SetText ( glyph::CHECKBOX_UNCHECK );
        break;

        case eState::Multi:
            _stateIcon.SetText ( glyph::CHECKBOX_MULTI );
        break;

        default:
            // IMPOSSIBLE
        break;
    }
}

void UICheckBox::OnMouseLeave () noexcept
{
    _stateIcon.SetColor ( theme::MAIN_COLOR );
}

} // namespace editor
