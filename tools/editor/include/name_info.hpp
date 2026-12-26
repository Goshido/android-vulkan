#ifndef EDITOR_NAME_INFO_HPP
#define EDITOR_NAME_INFO_HPP


#include "ui_component_header.hpp"
#include "ui_edit_box.hpp"


namespace editor {

class NameInfo final
{
    public:
        std::unique_ptr<UIComponentHeader>      _header {};
        std::unique_ptr<UIEditBox>              _editBox {};

    private:
        StringProperty                          *_property = nullptr;
        Property::Connection                    _connection = 42U;
        std::unique_ptr<std::string>            _committed {};

    public:
        NameInfo () = delete;

        NameInfo ( NameInfo const & ) = delete;
        NameInfo &operator = ( NameInfo const & ) = delete;

        NameInfo ( NameInfo &&other ) noexcept;
        NameInfo &operator = ( NameInfo &&other ) noexcept;

        explicit NameInfo ( DIVUIElement &root,
            StringProperty &name,
            bool &collapse,
            bool &edit,
            std::string_view glyph
        ) noexcept;

        ~NameInfo () noexcept;

        void Disconnect () noexcept;
        void DumpLayout ( pbr::SVGWriter &writer ) const noexcept;
        [[nodiscard]] bool HasChild ( Widget const &child ) const noexcept;
        void UpdateRect () const noexcept;

        [[nodiscard]] bool OnMouseButtonDown ( MouseButtonEvent const &event ) const noexcept;
        [[nodiscard]] bool OnMouseButtonUp ( MouseButtonEvent const &event ) const noexcept;
        [[nodiscard]] bool OnMouseMove ( MouseMoveEvent const &event ) const noexcept;

    private:
        static void Commit ( StringProperty &name, std::string &committed, std::string const &value ) noexcept;
};

} // namespace editor


#endif // EDITOR_NAME_INFO_HPP
