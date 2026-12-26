#ifndef EDITOR_SLIDER_INFO_HPP
#define EDITOR_SLIDER_INFO_HPP


#include "float_property.hpp"
#include "ui_slider.hpp"


namespace editor {

class SliderInfo final
{
    public:
        std::unique_ptr<UISlider>       _slider {};

    private:
        FloatProperty                   *_property = nullptr;
        Property::Connection            _connection = 42U;

    public:
        SliderInfo () = delete;

        SliderInfo ( SliderInfo const & ) = delete;
        SliderInfo &operator = ( SliderInfo const & ) = delete;

        SliderInfo ( SliderInfo &&other ) noexcept;
        SliderInfo &operator = ( SliderInfo &&other ) noexcept;

        explicit SliderInfo ( DIVUIElement &root,
            std::string_view caption,
            FloatProperty &property,
            float minimum,
            float maximum,
            float defaultValue
        ) noexcept;

        ~SliderInfo () noexcept;

        void Disconnect () noexcept;
        void DumpLayout ( pbr::SVGWriter &writer ) const noexcept;
};

} // namespace editor


#endif // EDITOR_SLIDER_INFO_HPP
