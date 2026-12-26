#include <precompiled_headers.hpp>
#include <name_info.hpp>
#include <set_string_property_action.hpp>
#include <theme.hpp>
#include <workspace.hpp>


namespace editor {

NameInfo::NameInfo ( NameInfo &&other ) noexcept:
    _header ( std::move ( other._header ) ),
    _editBox ( std::move ( other._editBox ) ),
    _property ( std::exchange ( other._property, nullptr ) ),
    _connection ( std::exchange ( other._connection, 42U ) ),
    _committed ( std::move ( other._committed ) )
{
    // NOTHING
}

NameInfo &NameInfo::operator = ( NameInfo &&other ) noexcept
{
    if ( this == &other ) [[unlikely]]
        return *this;

    _header = std::move ( other._header );
    _editBox = std::move ( other._editBox );
    _property = std::exchange ( other._property, nullptr );
    _connection = std::exchange ( other._connection, 42U );
    _committed = std::move ( other._committed );
    return *this;
}

NameInfo::NameInfo ( DIVUIElement &root,
    StringProperty &name,
    bool &collapse,
    bool &edit,
    std::string_view glyph
) noexcept:
    _header (
        std::make_unique<UIComponentHeader> ( root,
            name,
            glyph,
            collapse,
            edit
        )
    ),

    _property ( &name ),
    _committed ( std::make_unique<std::string> ( name ) )
{
    if ( collapse )
        return;

    _editBox = std::make_unique<UIEditBox> ( root,
        theme::PROPERTY_FIRST_COLUMN_WIDTH,
        "Name",
        name,
        "property: Name"
    );

    UIEditBox &editBox = *_editBox;
    std::string &committed = *_committed.get ();

    editBox.ConnectOnNewValue (
        [ &committed, &name ] ( std::string const &value ) noexcept {
            Commit ( name, committed, value );
        }
    );

    editBox.ConnectOnCancel (
        [ &committed, &editBox, &name ] () noexcept {
            editBox.SetText ( committed );
            name = committed;
        }
    );

    UIComponentHeader &header = *_header;

    editBox.ConnectOnChange (
        [ &header ] ( std::string const &value ) noexcept {
            header.SetName ( value );
        }
    );

    editBox.ConnectOnNext (
        [ &committed, &name ] ( std::string const &value ) noexcept {
            Commit ( name, committed, value );
        }
    );

    _connection = name.Connect (
        [ &editBox, &header, &name ] () noexcept {
            editBox.SetText ( name );
            header.SetName ( name );
        }
    );
}

NameInfo::~NameInfo () noexcept
{
    if ( _property )
    {
        _property->Disconnect ( _connection );
    }
}

void NameInfo::Disconnect () noexcept
{
    _header->Disconnect ();
    std::exchange ( _property, nullptr )->Disconnect ( _connection );
}

void NameInfo::DumpLayout ( pbr::SVGWriter &writer ) const noexcept
{
    _editBox->DumpLayout ( writer );
    _header->DumpLayout ( writer );
}

bool NameInfo::HasChild ( Widget const &child ) const noexcept
{
    return ( _editBox.get () == &child ) | ( _header.get () == &child );
}

void NameInfo::UpdateRect () const noexcept
{
    _header->UpdateRect ();

    if ( UIEditBox *editBox = _editBox.get (); editBox )
    {
        editBox->UpdateRect ();
    }
}

bool NameInfo::OnMouseButtonDown ( MouseButtonEvent const &event ) const noexcept
{
    if ( UIComponentHeader &control = *_header; control.IsOverlapped ( event._x, event._y ) )
    {
        control.OnMouseButtonDown ( event );
        return true;
    }

    if ( UIEditBox *editBox = _editBox.get (); editBox && editBox->IsOverlapped ( event._x, event._y ) )
    {
        editBox->OnMouseButtonDown ( event );
        return true;
    }

    return false;
}

bool NameInfo::OnMouseButtonUp ( MouseButtonEvent const &event ) const noexcept
{
    if ( UIComponentHeader &control = *_header; control.IsOverlapped ( event._x, event._y ) )
    {
        control.OnMouseButtonUp ( event );
        return true;
    }

    if ( UIEditBox *editBox = _editBox.get (); editBox && editBox->IsOverlapped ( event._x, event._y ) )
    {
        editBox->OnMouseButtonUp ( event );
        return true;
    }

    return false;
}

bool NameInfo::OnMouseMove ( MouseMoveEvent const &event ) const noexcept
{
    if ( UIComponentHeader &control = *_header; control.IsOverlapped ( event._x, event._y ) )
    {
        control.OnMouseMove ( event );
        return true;
    }

    if ( UIEditBox *editBox = _editBox.get (); editBox && editBox->IsOverlapped ( event._x, event._y ) )
    {
        editBox->OnMouseMove ( event );
        return true;
    }

    return false;
}

void NameInfo::Commit ( StringProperty &name, std::string &committed, std::string const &value ) noexcept
{
    if ( committed == value ) [[unlikely]]
        return;

    committed = value;

    History &history = Workspace::GetHistory ();
    history.Begin ();
    history.Append ( std::make_unique<SetStringPropertyAction> ( name, value ) );
    history.End ();
}

} // namespace editor
