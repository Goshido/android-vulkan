#ifndef EDITOR_FLOAT_INFO_HPP
#define EDITOR_FLOAT_INFO_HPP


#include "float_property.hpp"
#include "ui_edit_box.hpp"


namespace editor {

class FloatInfo final
{
    public:
        std::unique_ptr<UIEditBox>      _editBox {};

    private:
        FloatProperty                   *_property = nullptr;
        Property::Connection            _connection = 42U;
        std::unique_ptr<float>          _committed {};

    public:
        FloatInfo () = delete;

        FloatInfo ( FloatInfo const & ) = delete;
        FloatInfo &operator = ( FloatInfo const & ) = delete;

        FloatInfo ( FloatInfo &&other ) noexcept;
        FloatInfo &operator = ( FloatInfo &&other ) noexcept;

        explicit FloatInfo ( DIVUIElement &root, std::string_view caption, FloatProperty &property ) noexcept;

        ~FloatInfo () noexcept;

        void Disconnect () noexcept;
        void DumpLayout ( pbr::SVGWriter &writer ) const noexcept;

    private:
        static void Commit ( FloatProperty &property, float &committed, std::string const &value ) noexcept;
        [[nodiscard]] static std::string_view ToString ( float value ) noexcept;
};

} // namespace editor


#endif // EDITOR_FLOAT_INFO_HPP
