#include <precompiled_headers.hpp>
#include <set_float_property_action.hpp>
#include <slider_info.hpp>
#include <workspace.hpp>


namespace editor {

SliderInfo::SliderInfo ( SliderInfo &&other ) noexcept:
    _slider ( std::move ( other._slider ) ),
    _property ( std::exchange ( other._property, nullptr ) ),
    _connection ( std::exchange ( other._connection, 42U ) )
{
    // NOTHING
}

SliderInfo &SliderInfo::operator = ( SliderInfo &&other ) noexcept
{
    if ( this == &other ) [[unlikely]]
        return *this;

    _slider = std::move ( other._slider );
    _property = std::exchange ( other._property, nullptr );
    _connection = std::exchange ( other._connection, 42U );
    return *this;
}

SliderInfo::SliderInfo ( DIVUIElement &root,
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
                std::make_unique<SetFloatPropertyAction> ( property, std::exchange ( committed, value ), value )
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

SliderInfo::~SliderInfo () noexcept
{
    if ( _property )
    {
        _property->Disconnect ( _connection );
    }
}

void SliderInfo::Disconnect () noexcept
{
    std::exchange ( _property, nullptr )->Disconnect ( _connection );
}

void SliderInfo::DumpLayout ( pbr::SVGWriter &writer ) const noexcept
{
    _slider->DumpLayout ( writer );
}

} // namespace editor
