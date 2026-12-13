#ifndef EDITOR_MOUSE_MOVE_EVENT_HPP
#define EDITOR_MOUSE_MOVE_EVENT_HPP


#include <GXCommon/GXWarning.hpp>

GX_DISABLE_COMMON_WARNINGS

#include <cstdint>

GX_RESTORE_WARNING_STATE


namespace editor {

struct MouseMoveEvent final
{
    int32_t     _x = 0;
    int32_t     _y = 0;
    size_t      _eventID = 0U;

    // [2026/12/13] Re-dispatch the current mouse state as a mouse-move event. The UI stack propagates this event to
    // trigger widget-specific updates.
    bool        _repeat = false;
};

} // namespace editor


#endif // EDITOR_MOUSE_MOVE_EVENT_HPP
