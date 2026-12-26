#ifndef EDITOR_EDIT_BOX_INFO_HPP
#define EDITOR_EDIT_BOX_INFO_HPP


#include "string_property.hpp"
#include "ui_edit_box.hpp"


namespace editor {

class EditBoxInfo final
{
    public:
        std::unique_ptr<UIEditBox>      _editBox {};

    private:
        StringProperty                  *_property = nullptr;
        Property::Connection            _connection = 42U;
        std::unique_ptr<std::string>    _committed {};

    public:
        EditBoxInfo () = delete;

        EditBoxInfo ( EditBoxInfo const & ) = delete;
        EditBoxInfo &operator = ( EditBoxInfo const & ) = delete;

        EditBoxInfo ( EditBoxInfo &&other ) noexcept;
        EditBoxInfo &operator = ( EditBoxInfo &&other ) noexcept;

        explicit EditBoxInfo ( DIVUIElement &root, std::string_view caption, StringProperty &property ) noexcept;

        ~EditBoxInfo () noexcept;

        void Disconnect () noexcept;
        void DumpLayout ( pbr::SVGWriter &writer ) const noexcept;

    private:
        static void Commit ( StringProperty &property, std::string &committed, std::string const &value ) noexcept;
};

} // namespace editor


#endif // EDITOR_EDIT_BOX_INFO_HPP
