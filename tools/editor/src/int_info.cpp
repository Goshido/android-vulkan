#include <precompiled_headers.hpp>
#include <int_info.hpp>
#include <theme.hpp>
#include <workspace.hpp>


namespace editor {

namespace {

class SetIntPropertyAction final : public Action
{
    private:
        IntProperty     *_property = nullptr;
        int32_t         _before = 0;
        int32_t         _after = 0;

    public:
        SetIntPropertyAction () = delete;

        SetIntPropertyAction ( SetIntPropertyAction const & ) = delete;
        SetIntPropertyAction &operator = ( SetIntPropertyAction const & ) = delete;

        SetIntPropertyAction ( SetIntPropertyAction && ) = default;
        SetIntPropertyAction &operator = ( SetIntPropertyAction && ) = default;

        explicit SetIntPropertyAction ( IntProperty &property, int32_t before, int32_t after ) noexcept;

        ~SetIntPropertyAction () override = default;

    private:
        void Redo () noexcept override;
        void Undo () noexcept override;
};

SetIntPropertyAction::SetIntPropertyAction ( IntProperty &property, int32_t before, int32_t after ) noexcept:
    _property ( &property ),
    _before ( before ),
    _after ( after )
{
    // NOTHING
}

void SetIntPropertyAction::Redo () noexcept
{
    *_property = _after;
}

void SetIntPropertyAction::Undo () noexcept
{
    *_property = _before;
}

} // end of anonymous namespace

//----------------------------------------------------------------------------------------------------------------------

IntInfo::IntInfo ( IntInfo &&other ) noexcept:
    _editBox ( std::move ( other._editBox ) ),
    _property ( std::exchange ( other._property, nullptr ) ),
    _connection ( std::exchange ( other._connection, 42U ) ),
    _committed ( std::move ( other._committed ) )
{
    // NOTHING
}

IntInfo &IntInfo::operator = ( IntInfo &&other ) noexcept
{
    if ( this == &other ) [[unlikely]]
        return *this;

    _editBox = std::move ( other._editBox );
    _property = std::exchange ( other._property, nullptr );
    _connection = std::exchange ( other._connection, 42U );
    _committed = std::move ( other._committed );
    return *this;
}

IntInfo::IntInfo ( DIVUIElement &root, std::string_view caption, IntProperty &property ) noexcept:
    _editBox (
        std::make_unique<UIEditBox> ( root,
            theme::PROPERTY_FIRST_COLUMN_WIDTH,
            caption,
            ToString ( property ),
            "property " + std::string ( caption )
        )
    ),

    _property ( &property ),
    _committed ( std::make_unique<int32_t> ( property ) )
{
    UIEditBox &editBox = *_editBox;
    int32_t &committed = *_committed.get ();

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
            if ( UIEditBox::Int const v = UIEditBox::ToInt ( value ); v ) [[likely]]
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

IntInfo::~IntInfo () noexcept
{
    if ( _property )
    {
        _property->Disconnect ( _connection );
    }
}

void IntInfo::Disconnect () noexcept
{
    std::exchange ( _property, nullptr )->Disconnect ( _connection );
}

void IntInfo::DumpLayout ( pbr::SVGWriter &writer ) const noexcept
{
    _editBox->DumpLayout ( writer );
}

void IntInfo::Commit ( IntProperty &property, int32_t &committed, std::string const &value ) noexcept
{
    UIEditBox::Int const v = UIEditBox::ToInt ( value );

    if ( !v ) [[unlikely]]
    {
        property = committed;
        return;
    }

    int32_t const newValue = *v;

    if ( committed == newValue ) [[unlikely]]
        return;

    History &history = Workspace::GetHistory ();
    history.Begin ();

    history.Append (
        std::make_unique<SetIntPropertyAction> ( property, std::exchange ( committed, newValue ), newValue )
    );

    history.End ();
}

std::string_view IntInfo::ToString ( int32_t value ) noexcept
{
    // Static buffer is safe unless all calls are originated from UI thread. This is true in 2026/12/14.
    static char buffer[ 16UZ ];
    return { buffer, static_cast<size_t> ( std::snprintf ( buffer, std::size ( buffer ), "%i", value ) ) };
}

} // namespace editor
