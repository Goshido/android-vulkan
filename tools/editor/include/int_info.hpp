#ifndef EDITOR_INT_INFO_HPP
#define EDITOR_INT_INFO_HPP


#include "int_property.hpp"
#include "ui_edit_box.hpp"


namespace editor {

class IntInfo final
{
    public:
        std::unique_ptr<UIEditBox>      _editBox {};

    private:
        IntProperty                     *_property = nullptr;
        Property::Connection            _connection = 42U;
        std::unique_ptr<int32_t>        _committed {};

    public:
        IntInfo () = delete;

        IntInfo ( IntInfo const & ) = delete;
        IntInfo &operator = ( IntInfo const & ) = delete;

        IntInfo ( IntInfo &&other ) noexcept;
        IntInfo &operator = ( IntInfo &&other ) noexcept;

        explicit IntInfo ( DIVUIElement &root, std::string_view caption, IntProperty &property ) noexcept;

        ~IntInfo () noexcept;

        void Disconnect () noexcept;
        void DumpLayout ( pbr::SVGWriter &writer ) const noexcept;

    private:
        static void Commit ( IntProperty &property, int32_t &committed, std::string const &value ) noexcept;
        [[nodiscard]] static std::string_view ToString ( int32_t value ) noexcept;
};


} // namespace editor


#endif // EDITOR_INT_INFO_HPP
