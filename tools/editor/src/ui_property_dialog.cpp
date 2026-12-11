#include <precompiled_headers.hpp>
#include <message_queue.hpp>
#include <theme.hpp>
#include <ui_property_dialog.hpp>
#include <workspace.hpp>


namespace editor {

namespace {

class SetFloatPropertyAction final : public Action
{
    private:
        FloatProperty       *_property = nullptr;
        float               *_committed = nullptr;
        float               _before = 0.0F;
        float               _after = 0.0F;

    public:
        SetFloatPropertyAction () = delete;

        SetFloatPropertyAction ( SetFloatPropertyAction const & ) = delete;
        SetFloatPropertyAction &operator = ( SetFloatPropertyAction const & ) = delete;

        SetFloatPropertyAction ( SetFloatPropertyAction && ) = default;
        SetFloatPropertyAction &operator = ( SetFloatPropertyAction && ) = default;

        explicit SetFloatPropertyAction ( FloatProperty &property,
            float &committed,
            float after
        ) noexcept;

        ~SetFloatPropertyAction () override = default;

    private:
        void Redo () noexcept override;
        void Undo () noexcept override;
};

SetFloatPropertyAction::SetFloatPropertyAction ( FloatProperty &property,
    float &committed,
    float after
) noexcept:
    _property ( &property ),
    _committed ( &committed ),
    _before ( committed ),
    _after ( after )
{
    // NOTHING
}

void SetFloatPropertyAction::Redo () noexcept
{
    *_committed = _after;
    *_property = _after;
}

void SetFloatPropertyAction::Undo () noexcept
{
    *_committed = _before;
    *_property = _before;
}

//----------------------------------------------------------------------------------------------------------------------

class SetSliderAction final : public Action
{
    private:
        FloatProperty       *_property = nullptr;
        float               _before = 0.0F;
        float               _after = 0.0F;

    public:
        SetSliderAction () = delete;

        SetSliderAction ( SetSliderAction const & ) = delete;
        SetSliderAction &operator = ( SetSliderAction const & ) = delete;

        SetSliderAction ( SetSliderAction && ) = default;
        SetSliderAction &operator = ( SetSliderAction && ) = default;

        explicit SetSliderAction ( FloatProperty &property, float before, float after ) noexcept;

        ~SetSliderAction () override = default;

    private:
        void Redo () noexcept override;
        void Undo () noexcept override;
};

SetSliderAction::SetSliderAction ( FloatProperty &property, float before, float after ) noexcept:
    _property ( &property ),
    _before ( before ),
    _after ( after )
{
    // NOTHING
}

void SetSliderAction::Redo () noexcept
{
    *_property = _after;
}

void SetSliderAction::Undo () noexcept
{
    *_property = _before;
}

//----------------------------------------------------------------------------------------------------------------------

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

SetStringPropertyAction::SetStringPropertyAction ( StringProperty &property, std::string const &now ) noexcept:
    _property ( &property ),
    _before ( property ),
    _after ( now )
{
    // NOTHING
}

void SetStringPropertyAction::Redo () noexcept
{
    *_property = _after;
}

void SetStringPropertyAction::Undo () noexcept
{
    *_property = _before;
}

//----------------------------------------------------------------------------------------------------------------------

class SetBoolPropertyAction final : public Action
{
    private:
        BoolProperty    *_property = nullptr;
        bool            _before = false;
        bool            _after = true;

    public:
        SetBoolPropertyAction () = delete;

        SetBoolPropertyAction ( SetBoolPropertyAction const & ) = delete;
        SetBoolPropertyAction &operator = ( SetBoolPropertyAction const & ) = delete;

        SetBoolPropertyAction ( SetBoolPropertyAction && ) = default;
        SetBoolPropertyAction &operator = ( SetBoolPropertyAction && ) = default;

        explicit SetBoolPropertyAction ( BoolProperty &property, bool after ) noexcept;

        ~SetBoolPropertyAction () override = default;

    private:
        void Redo () noexcept override;
        void Undo () noexcept override;
};

SetBoolPropertyAction::SetBoolPropertyAction ( BoolProperty &property, bool after ) noexcept:
    _property ( &property ),
    _before ( !after ),
    _after ( after )
{
    // NOTHING
}

void SetBoolPropertyAction::Redo () noexcept
{
    *_property = _after;
}

void SetBoolPropertyAction::Undo () noexcept
{
    *_property = _before;
}

} // end of anonymous namespace

//----------------------------------------------------------------------------------------------------------------------

UIPropertyDialog::EditBoxInfo::EditBoxInfo ( EditBoxInfo &&other ) noexcept:
    _editBox ( std::move ( other._editBox ) ),
    _property ( std::exchange ( other._property, nullptr ) ),
    _connection ( std::exchange ( other._connection, 42U ) )
{
    // NOTHING
}

UIPropertyDialog::EditBoxInfo &UIPropertyDialog::EditBoxInfo::operator = (
    UIPropertyDialog::EditBoxInfo &&other
) noexcept
{
    if ( this == &other ) [[unlikely]]
        return *this;

    _property = std::exchange ( other._property, nullptr );
    _editBox = std::move ( other._editBox );
    _connection = std::exchange ( other._connection, 42U );
    return *this;
}

UIPropertyDialog::EditBoxInfo::EditBoxInfo ( DIVUIElement &root,
    std::string_view caption,
    StringProperty &property
) noexcept:
    _editBox (
        std::make_unique<UIEditBox> ( root,
            theme::PROPERTY_FIRST_COLUMN_WIDTH,
            caption,
            property,
            "property " + std::string ( caption ) + ": " + property
        )
    ),

    _property ( &property )
{
    UIEditBox &editBox = *_editBox;

    editBox.ConnectOnNewValue (
        [ &property ] ( std::string const &value ) noexcept {
            History &history = Workspace::GetHistory ();
            history.Begin ();
            history.Append ( std::make_unique<SetStringPropertyAction> ( property, value ) );
            history.End ();
        }
    );

    _connection = property.Connect (
        [ &editBox, &property ] () noexcept {
            editBox.SetText ( property );
        }
    );
}

UIPropertyDialog::EditBoxInfo::~EditBoxInfo () noexcept
{
    if ( _property )
    {
        _property->Disconnect ( _connection );
    }
}

void UIPropertyDialog::EditBoxInfo::Disconnect () noexcept
{
    std::exchange ( _property, nullptr )->Disconnect ( _connection );
}

void UIPropertyDialog::EditBoxInfo::DumpLayout ( pbr::SVGWriter &writer ) const noexcept
{
    _editBox->DumpLayout ( writer );
}

//----------------------------------------------------------------------------------------------------------------------

UIPropertyDialog::CheckBoxInfo::CheckBoxInfo ( CheckBoxInfo &&other ) noexcept:
    _checkBox ( std::move ( other._checkBox ) ),
    _property ( std::exchange ( other._property, nullptr ) ),
    _connection ( std::exchange ( other._connection, 42U ) )
{
    // NOTHING
}

UIPropertyDialog::CheckBoxInfo &UIPropertyDialog::CheckBoxInfo::operator = (
    UIPropertyDialog::CheckBoxInfo &&other
) noexcept
{
    if ( this == &other ) [[unlikely]]
        return *this;

    _property = std::exchange ( other._property, nullptr );
    _checkBox = std::move ( other._checkBox );
    _connection = std::exchange ( other._connection, 42U );
    return *this;
}

UIPropertyDialog::CheckBoxInfo::CheckBoxInfo ( DIVUIElement &root,
    std::string_view caption,
    BoolProperty &property
) noexcept:
    _checkBox (
        std::make_unique<UICheckBox> ( root,
            caption,
            property ? UICheckBox::eState::Check : UICheckBox::eState::Uncheck,
            "property " + std::string ( caption )
        )
    ),

    _property ( &property )
{
    UICheckBox &checkBox = *_checkBox;

    checkBox.Connect (
        [ &property ]( UICheckBox::eState state ) noexcept {
            History &history = Workspace::GetHistory ();
            history.Begin ();
            history.Append ( std::make_unique<SetBoolPropertyAction> ( property, state == UICheckBox::eState::Check ) );
            history.End ();
        }
    );

    _connection = property.Connect (
        [ &checkBox, &property ] () noexcept {
            checkBox.SetValue ( property ? UICheckBox::eState::Check : UICheckBox::eState::Uncheck );
        }
    );
}

UIPropertyDialog::CheckBoxInfo::~CheckBoxInfo () noexcept
{
    if ( _property )
    {
        _property->Disconnect ( _connection );
    }
}

void UIPropertyDialog::CheckBoxInfo::Disconnect () noexcept
{
    std::exchange ( _property, nullptr )->Disconnect ( _connection );
}

void UIPropertyDialog::CheckBoxInfo::DumpLayout ( pbr::SVGWriter &writer ) const noexcept
{
    _checkBox->DumpLayout ( writer );
}

//----------------------------------------------------------------------------------------------------------------------

UIPropertyDialog::SliderInfo::SliderInfo ( SliderInfo &&other ) noexcept:
    _slider ( std::move ( other._slider ) ),
    _property ( std::exchange ( other._property, nullptr ) ),
    _connection ( std::exchange ( other._connection, 42U ) )
{
    // NOTHING
}

UIPropertyDialog::SliderInfo &UIPropertyDialog::SliderInfo::operator = ( UIPropertyDialog::SliderInfo &&other ) noexcept
{
    if ( this == &other ) [[unlikely]]
        return *this;

    _slider = std::move ( other._slider );
    _property = std::exchange ( other._property, nullptr );
    _connection = std::exchange ( other._connection, 42U );
    return *this;
}

UIPropertyDialog::SliderInfo::SliderInfo ( DIVUIElement &root,
    std::string_view caption,
    FloatProperty &property,
    float minimum,
    float maximum,
    float defaultValue
) noexcept:
    _slider (
        std::make_unique<UISlider> ( root,
            caption,
            property,
            minimum,
            maximum,
            defaultValue,
            "property " + std::string ( caption )
        )
    ),

    _property ( &property )
{
    UISlider &slider = *_slider;

    slider.ConnectOnChange (
        [ &property ] ( float value ) noexcept {
            property = value;
        }
    );

    slider.ConnectOnNewValue (
        [ committed = static_cast<float> ( property ), &property ] ( float value ) mutable noexcept {
            if ( committed == value ) [[unlikely]]
                return;

            History &history = Workspace::GetHistory ();
            history.Begin ();

            history.Append (
                std::make_unique<SetSliderAction> ( property, std::exchange ( committed, value ), value )
            );

            history.End ();
        }
    );

    _connection = property.Connect (
        [ &slider, &property ] () noexcept {
            slider.SetValue ( property );
        }
    );
}

UIPropertyDialog::SliderInfo::~SliderInfo () noexcept
{
    if ( _property )
    {
        _property->Disconnect ( _connection );
    }
}

void UIPropertyDialog::SliderInfo::Disconnect () noexcept
{
    std::exchange ( _property, nullptr )->Disconnect ( _connection );
}

void UIPropertyDialog::SliderInfo::DumpLayout ( pbr::SVGWriter &writer ) const noexcept
{
    _slider->DumpLayout ( writer );
}

//----------------------------------------------------------------------------------------------------------------------

UIPropertyDialog::FloatInfo::FloatInfo ( FloatInfo &&other ) noexcept:
    _editBox ( std::move ( other._editBox ) ),
    _property ( std::exchange ( other._property, nullptr ) ),
    _connection ( std::exchange ( other._connection, 42U ) ),
    _committed ( std::move ( other._committed ) )
{
    // NOTHING
}

UIPropertyDialog::FloatInfo &UIPropertyDialog::FloatInfo::operator = ( UIPropertyDialog::FloatInfo &&other ) noexcept
{
    if ( this == &other ) [[unlikely]]
        return *this;

    _editBox = std::move ( other._editBox );
    _property = std::exchange ( other._property, nullptr );
    _connection = std::exchange ( other._connection, 42U );
    _committed = std::move ( other._committed );
    return *this;
}

UIPropertyDialog::FloatInfo::FloatInfo ( DIVUIElement &root,
    std::string_view caption,
    FloatProperty &property
) noexcept:
    _editBox (
        std::make_unique<UIEditBox> ( root,
            theme::PROPERTY_FIRST_COLUMN_WIDTH,
            caption,
            ToString ( property ),
            "property " + std::string ( caption )
        )
    ),

    _property ( &property ),
    _committed ( std::make_unique<float> ( property ) )
{
    UIEditBox &editBox = *_editBox;
    float &committed = *_committed.get ();

    editBox.ConnectOnCancel (
        [ &committed, &property ] ( std::string const &/*value*/ ) noexcept {
            if ( property != committed ) [[likely]]
            {
                property = committed;
            }
        }
    );

    editBox.ConnectOnChange (
        [ &property ] ( std::string const &value ) mutable noexcept {
            if ( UIEditBox::Float const v = UIEditBox::ToFloat ( value ); v ) [[likely]]
            {
                // FUCK - refactor committed value system inside UIEditBox. Refactor transform tool also.
                property = *v;
                static size_t fuck = 0UZ;
                android_vulkan::LogInfo ( "%zu", ++fuck );
            }
        }
    );

    editBox.ConnectOnNewValue (
        [ &committed, &property ] ( std::string const &value ) noexcept {
            Commit ( property, committed, value );
        }
    );

    editBox.ConnectOnNext (
        [ &committed, &property ] ( std::string const &value ) noexcept {
            Commit ( property, committed, value );
        }
    );

    _connection = property.Connect (
        [ &editBox, &property ] () noexcept {
            editBox.SetText ( ToString ( property ) );
        }
    );
}

UIPropertyDialog::FloatInfo::~FloatInfo () noexcept
{
    if ( _property )
    {
        _property->Disconnect ( _connection );
    }
}

void UIPropertyDialog::FloatInfo::Disconnect () noexcept
{
    std::exchange ( _property, nullptr )->Disconnect ( _connection );
}

void UIPropertyDialog::FloatInfo::DumpLayout ( pbr::SVGWriter &writer ) const noexcept
{
    _editBox->DumpLayout ( writer );
}

void UIPropertyDialog::FloatInfo::Commit ( FloatProperty &property,
    float &committed,
    std::string const &value
) noexcept
{
    UIEditBox::Float const v = UIEditBox::ToFloat ( value );

    if ( !v ) [[unlikely]]
    {
        property = committed;
        return;
    }

    float const newValue = *v;

    if ( committed == newValue ) [[unlikely]]
        return;

    History &history = Workspace::GetHistory ();
    history.Begin ();
    history.Append ( std::make_unique<SetFloatPropertyAction> ( property, committed, newValue ) );
    history.End ();
}

std::string_view UIPropertyDialog::FloatInfo::ToString ( float value ) noexcept
{
    // Static buffer is safe unless all calls are originated from UI thread. This is true in 2026/12/11.
    static char buffer[ 128UZ ];
    return { buffer, static_cast<size_t> ( std::snprintf ( buffer, std::size ( buffer ), "%g", value ) ) };
}

//----------------------------------------------------------------------------------------------------------------------

UIPropertyDialog::UIPropertyDialog ( UICloseButton::Callback &&onClose ) noexcept:
    UIDialogBox ( "Properties" ),

    _headerLine ( _div,

        {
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

    for ( auto const &header : _headers )
        header->Disconnect ();

    for ( auto &slider : _sliders )
    {
        slider.Disconnect ();
    }
}

DIVUIElement &UIPropertyDialog::GetBody () noexcept
{
    return _div;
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
    std::unique_ptr<UIComponentHeader> header = std::make_unique<UIComponentHeader> ( _div,
        componentName,
        componentGlyph,
        componentCollapse,
        componentEdit
    );

    UIComponentHeader &h = *header;
    _headers.push_back ( std::move ( header ) );

    if ( componentCollapse )
        return;

    EditBoxInfo control ( _div, "Name", componentName );
    UIEditBox &c = *control._editBox;
    _editBoxes.push_back ( std::move ( control ) );

    c.ConnectOnCancel (
        [ &h ] ( std::string const &value ) noexcept {
            h.SetName ( value );
        }
    );

    c.ConnectOnChange (
        [ &h ] ( std::string const &value ) noexcept {
            h.SetName ( value );
        }
    );
}

void UIPropertyDialog::AppendSeparator () noexcept
{
    _separators.push_back ( std::make_unique<UISeparator> ( _div, "property: separator" ) );
}

bool UIPropertyDialog::HasChild ( Widget const &child ) const noexcept
{
    if ( this == &child || _closeButton.HasChild ( child ) )
        return true;

    for ( auto const &info : _sliders )
    {
        if ( info._slider.get () == &child )
        {
            return true;
        }
    }

    for ( auto const &header : _headers )
    {
        if ( header.get () == &child )
        {
            return true;
        }
    }

    for ( auto const &info : _editBoxes )
    {
        if ( info._editBox.get () == &child )
        {
            return true;
        }
    }

    for ( auto const &info : _floats )
    {
        if ( info._editBox.get () == &child )
        {
            return true;
        }
    }

    for ( auto const &info : _checkBoxes )
    {
        if ( info._checkBox.get () == &child )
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

    for ( auto const &slider : _sliders )
    {
        if ( UISlider &control = *slider._slider; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseButtonDown ( event );
            return;
        }
    }

    for ( auto const &header : _headers )
    {
        if ( UIComponentHeader &control = *header; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseButtonDown ( event );
            return;
        }
    }

    for ( auto const &value : _floats )
    {
        if ( UIEditBox &control = *value._editBox; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseButtonDown ( event );
            return;
        }
    }

    for ( auto const &editBox : _editBoxes )
    {
        if ( UIEditBox &control = *editBox._editBox; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseButtonDown ( event );
            return;
        }
    }

    for ( auto const &checkBox : _checkBoxes )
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

    for ( auto const &slider : _sliders )
    {
        if ( UISlider &control = *slider._slider; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseButtonUp ( event );
            return;
        }
    }

    for ( auto const &header : _headers )
    {
        if ( UIComponentHeader &control = *header; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseButtonUp ( event );
            return;
        }
    }

    for ( auto const &value : _floats )
    {
        if ( UIEditBox &control = *value._editBox; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseButtonUp ( event );
            return;
        }
    }

    for ( auto const &editBox : _editBoxes )
    {
        if ( UIEditBox &control = *editBox._editBox; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseButtonUp ( event );
            return;
        }
    }

    for ( auto const &checkBox : _checkBoxes )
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

    for ( auto const &slider : _sliders )
    {
        if ( UISlider &control = *slider._slider; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseMove ( event );
            return;
        }
    }

    for ( auto const &header : _headers )
    {
        if ( UIComponentHeader &control = *header; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseMove ( event );
            return;
        }
    }

    for ( auto const &value : _floats )
    {
        if ( UIEditBox &control = *value._editBox; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseMove ( event );
            return;
        }
    }

    for ( auto const &editBox : _editBoxes )
    {
        if ( UIEditBox &control = *editBox._editBox; control.IsOverlapped ( event._x, event._y ) )
        {
            control.OnMouseMove ( event );
            return;
        }
    }

    for ( auto const &checkBox : _checkBoxes )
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

    for ( auto const &checkBox : _checkBoxes )
        checkBox.DumpLayout ( writer );

    for ( auto const &editBox : _editBoxes )
        editBox.DumpLayout ( writer );

    for ( auto const &value : _floats )
        value.DumpLayout ( writer );

    for ( auto const &header : _headers )
        header->DumpLayout ( writer );

    for ( auto const &separator : _separators )
        separator->DumpLayout ( writer );

    for ( auto const &slider : _sliders )
    {
        slider.DumpLayout ( writer );
    }
}

void UIPropertyDialog::Submit ( pbr::UIElement::SubmitInfo &info ) noexcept
{
    UIDialogBox::Submit ( info );

    for ( auto const &checkBox : _checkBoxes )
        checkBox._checkBox->UpdatedRect ();

    for ( auto const &editBox : _editBoxes )
        editBox._editBox->UpdatedRect ();

    for ( auto const &value : _floats )
        value._editBox->UpdatedRect ();

    for ( auto const &slider : _sliders )
        slider._slider->UpdatedRect ();

    for ( auto const &header : _headers )
        header->UpdatedRect ();

    _closeButton.UpdatedRect ();

    if ( std::exchange ( _firstSubmit, false ) ) [[unlikely]]
    {
        MessageQueue::Instance ().EnqueueBack ( Message ( eMessageType::TriggerMouseMove ) );
    }
}

} // namespace editor
