#ifndef EDITOR_UI_CHECK_BOX_HPP
#define EDITOR_UI_CHECK_BOX_HPP


#include "text_ui_element.hpp"
#include "widget.hpp"

GX_DISABLE_COMMON_WARNINGS

#include <functional>

GX_RESTORE_WARNING_STATE


namespace editor {

class UICheckBox final : public Widget
{
    public:
        enum class eState : uint8_t
        {
            Check,
            Uncheck,
            Multi
        };

        using Callback = std::move_only_function<void ( eState state )>;

    private:
        DIVUIElement        _lineDIV;

        DIVUIElement        _captionDIV;
        TextUIElement       _captionText;

        DIVUIElement        _stateDIV;
        TextUIElement       _stateIcon;

        Callback            _callback {};
        size_t              _eventID = 0U;

        eState              _state = eState::Check;

    public:
        UICheckBox () = delete;

        UICheckBox ( UICheckBox const & ) = delete;
        UICheckBox &operator = ( UICheckBox const & ) = delete;

        UICheckBox ( UICheckBox && ) = delete;
        UICheckBox &operator = ( UICheckBox && ) = delete;

        explicit UICheckBox ( DIVUIElement &parent,
            std::string_view caption,
            eState state,
            std::string &&name
        ) noexcept;

        ~UICheckBox () override = default;

        void OnMouseButtonDown ( MouseButtonEvent const &event ) noexcept override;
        void OnMouseButtonUp ( MouseButtonEvent const &event ) noexcept override;
        void OnMouseMove ( MouseMoveEvent const &event ) noexcept override;
        void UpdatedRect () noexcept override;

        void DumpLayout ( pbr::SVGWriter &writer ) const noexcept override;

        void Connect ( Callback &&callback ) noexcept;
        void SetValue ( eState state ) noexcept;

    private:
        void OnMouseLeave () noexcept override;
};

} // namespace editor


#endif // EDITOR_UI_CHECK_BOX_HPP
