#include <precompiled_headers.hpp>
#include <edit_box_info.hpp>
#include <set_string_property_action.hpp>
#include <theme.hpp>
#include <workspace.hpp>


namespace editor {

EditBoxInfo::EditBoxInfo ( EditBoxInfo &&other ) noexcept:
    _editBox ( std::move ( other._editBox ) ),
    _property ( std::exchange ( other._property, nullptr ) ),
    _connection ( std::exchange ( other._connection, 42U ) ),
    _committed ( std::move ( other._committed ) )
{
    // NOTHING
}

EditBoxInfo &EditBoxInfo::operator = ( EditBoxInfo &&other ) noexcept
{
    if ( this == &other ) [[unlikely]]
        return *this;

    _property = std::exchange ( other._property, nullptr );
    _editBox = std::move ( other._editBox );
    _connection = std::exchange ( other._connection, 42U );
    _committed = std::move ( other._committed );
    return *this;
}

EditBoxInfo::EditBoxInfo ( DIVUIElement &root, std::string_view caption, StringProperty &property ) noexcept:
    _editBox (
        std::make_unique<UIEditBox> ( root,
            theme::PROPERTY_FIRST_COLUMN_WIDTH,
            caption,
            property,
            "property " + std::string ( caption ) + ": " + property
        )
    ),

    _property ( &property ),
    _committed ( std::make_unique<std::string> ( property ) )
{
    UIEditBox &editBox = *_editBox;
    std::string &committed = *_committed.get ();

    editBox.ConnectOnNewValue (
        [ &committed, &property ] ( std::string const &value ) noexcept {
            Commit ( property, committed, value );
        }
    );

    editBox.ConnectOnCancel (
        [ &committed, &editBox, &property ] () noexcept {
            editBox.SetText ( committed );
            property = committed;
        }
    );

    editBox.ConnectOnChange (
        [ &editBox ] ( std::string const &value ) mutable noexcept {
            editBox.SetText ( value );
        }
    );

    editBox.ConnectOnNext (
        [ &committed, &property ] ( std::string const &value ) noexcept {
            Commit ( property, committed, value );
        }
    );

    _connection = property.Connect (
        [ &editBox, &property ] () noexcept {
            editBox.SetText ( property );
        }
    );
}

EditBoxInfo::~EditBoxInfo () noexcept
{
    if ( _property )
    {
        _property->Disconnect ( _connection );
    }
}

void EditBoxInfo::Disconnect () noexcept
{
    std::exchange ( _property, nullptr )->Disconnect ( _connection );
}

void EditBoxInfo::DumpLayout ( pbr::SVGWriter &writer ) const noexcept
{
    _editBox->DumpLayout ( writer );
}

void EditBoxInfo::Commit ( StringProperty &property, std::string &committed, std::string const &value ) noexcept
{
    if ( committed == value ) [[unlikely]]
        return;

    committed = value;

    History &history = Workspace::GetHistory ();
    history.Begin ();
    history.Append ( std::make_unique<SetStringPropertyAction> ( property, value ) );
    history.End ();
}

} // namespace editor
