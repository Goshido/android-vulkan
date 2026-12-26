#include <precompiled_headers.hpp>
#include <float_info.hpp>
#include <set_float_property_action.hpp>
#include <theme.hpp>
#include <workspace.hpp>


namespace editor {

FloatInfo::FloatInfo ( FloatInfo &&other ) noexcept:
    _editBox ( std::move ( other._editBox ) ),
    _property ( std::exchange ( other._property, nullptr ) ),
    _connection ( std::exchange ( other._connection, 42U ) ),
    _committed ( std::move ( other._committed ) )
{
    // NOTHING
}

FloatInfo &FloatInfo::operator = ( FloatInfo &&other ) noexcept
{
    if ( this == &other ) [[unlikely]]
        return *this;

    _editBox = std::move ( other._editBox );
    _property = std::exchange ( other._property, nullptr );
    _connection = std::exchange ( other._connection, 42U );
    _committed = std::move ( other._committed );
    return *this;
}

FloatInfo::FloatInfo ( DIVUIElement &root, std::string_view caption, FloatProperty &property ) noexcept:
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
        [ &committed, &property ] () noexcept {
            if ( property != committed ) [[likely]]
            {
                property = committed;
            }
        }
    );

    editBox.ConnectOnChange (
        [ &property ] ( std::string const &value ) mutable noexcept {
            if ( !value.empty () && value.ends_with ( '.' ) ) [[unlikely]]
                return;

            if ( UIEditBox::Float const v = UIEditBox::ToFloat ( value ); v ) [[likely]]
            {
                property = *v;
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

FloatInfo::~FloatInfo () noexcept
{
    if ( _property )
    {
        _property->Disconnect ( _connection );
    }
}

void FloatInfo::Disconnect () noexcept
{
    std::exchange ( _property, nullptr )->Disconnect ( _connection );
}

void FloatInfo::DumpLayout ( pbr::SVGWriter &writer ) const noexcept
{
    _editBox->DumpLayout ( writer );
}

void FloatInfo::Commit ( FloatProperty &property, float &committed, std::string const &value ) noexcept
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

    history.Append (
        std::make_unique<SetFloatPropertyAction> ( property, std::exchange ( committed, newValue ), newValue )
    );

    history.End ();
}

std::string_view FloatInfo::ToString ( float value ) noexcept
{
    // Static buffer is safe unless all calls are originated from UI thread. This is true in 2026/12/11.
    static char buffer[ 128UZ ];
    return { buffer, static_cast<size_t> ( std::snprintf ( buffer, std::size ( buffer ), "%g", value ) ) };
}

} // namespace editor
