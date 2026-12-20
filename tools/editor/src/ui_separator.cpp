#include <precompiled_headers.hpp>
#include <theme.hpp>
#include <ui_separator.hpp>


namespace editor {

UISeparator::UISeparator ( DIVUIElement &parent, std::string &&name ) noexcept:
    _div ( parent,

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
            ._fontFile { theme::NORMAL_FONT_FAMILY.data (), theme::NORMAL_FONT_FAMILY.size () },
            ._fontSize = theme::ZERO_LENGTH,
            ._lineHeight = theme::AUTO_LENGTH,
            ._marginBottom = theme::ZERO_LENGTH,
            ._marginLeft = theme::ZERO_LENGTH,
            ._marginRight = theme::ZERO_LENGTH,
            ._marginTop = theme::ZERO_LENGTH,
            ._paddingBottom = theme::ZERO_LENGTH,
            ._paddingLeft = theme::ZERO_LENGTH,
            ._paddingRight = theme::ZERO_LENGTH,
            ._paddingTop = theme::ZERO_LENGTH,
            ._borderStyle = pbr::BorderStyleProperty::eValue::None,
            ._position = pbr::PositionProperty::eValue::Static,
            ._textAlign = pbr::TextAlignProperty::eValue::Left,
            ._verticalAlign = pbr::VerticalAlignProperty::eValue::Top,
            ._width = theme::AUTO_LENGTH,
            ._height = theme::SEPARATOR_HEIGHT
        },

        std::move ( name )
    )
{
    parent.AppendChildElement ( _div );
}

void UISeparator::DumpLayout ( pbr::SVGWriter &writer ) const noexcept
{
    if ( !_div.IsVisible () )
        return;

    pbr::DIVUIElement::Rect const &rect = _div.GetAbsoluteRect ();
    writer.AddRect ( _div.GetName (), rect._topLeft, rect._bottomRight );
}

} // namespace editor
