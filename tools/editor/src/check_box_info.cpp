#include <precompiled_headers.hpp>
#include <check_box_info.hpp>
#include <workspace.hpp>


namespace editor {

namespace {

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

CheckBoxInfo::CheckBoxInfo ( CheckBoxInfo &&other ) noexcept:
    _checkBox ( std::move ( other._checkBox ) ),
    _property ( std::exchange ( other._property, nullptr ) ),
    _connection ( std::exchange ( other._connection, 42U ) )
{
    // NOTHING
}

CheckBoxInfo &CheckBoxInfo::operator = ( CheckBoxInfo &&other ) noexcept
{
    if ( this == &other ) [[unlikely]]
        return *this;

    _property = std::exchange ( other._property, nullptr );
    _checkBox = std::move ( other._checkBox );
    _connection = std::exchange ( other._connection, 42U );
    return *this;
}

CheckBoxInfo::CheckBoxInfo ( DIVUIElement &root, std::string_view caption, BoolProperty &property ) noexcept:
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

CheckBoxInfo::~CheckBoxInfo () noexcept
{
    if ( _property )
    {
        _property->Disconnect ( _connection );
    }
}

void CheckBoxInfo::Disconnect () noexcept
{
    std::exchange ( _property, nullptr )->Disconnect ( _connection );
}

void CheckBoxInfo::DumpLayout ( pbr::SVGWriter &writer ) const noexcept
{
    _checkBox->DumpLayout ( writer );
}

} // namespace editor
