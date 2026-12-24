#include <precompiled_headers.hpp>
#include <av_assert.hpp>
#include <font_storage.hpp>
#include <hotkey.hpp>
#include <keyboard_key_event.hpp>
#include <logger.hpp>
#include <os_utils.hpp>
#include <scope_quard.hpp>
#include <trace.hpp>
#include <ui_manager.hpp>


namespace editor {

namespace {

constexpr char const SNAPSHOT_DIRECTORY[] = R"__(%APPDATA%\Goshido Inc\Editor\Layout)__";

} // end of anonymous namespace

//----------------------------------------------------------------------------------------------------------------------

void UIManager::Init () noexcept
{
    AV_TRACE ( "UI: init" )

    _thread = std::thread (
        [ this ]() noexcept {
            AV_THREAD_NAME ( "UI" )

            _triggerLayoutDumping = Hotkey ( eKey::KeyU,
                true,
                true,
                true,

                [ this ] () noexcept {
                    std::lock_guard const lock ( _mutex );
                    _dumpLayoutRequested = true;
                }
            );

            EventLoop ();
        }
    );
}

void UIManager::Destroy () noexcept
{
    AV_TRACE ( "UI: destroy" )

    if ( _thread.joinable () ) [[likely]]
        _thread.join ();

    _triggerLayoutDumping = {};
}

bool UIManager::Submit ( android_vulkan::Renderer &renderer, pbr::UIPass &uiPass, VkCommandBuffer commandBuffer ) noexcept
{
    AV_TRACE ( "UI submit" )

    _neededUIVertices = 0UZ;
    pbr::FontStorage &fontStorage = FontStorage::Instance ();
    std::shared_lock const lock ( _mutex );

    _dumpLayout = std::exchange ( _dumpLayoutRequested, false );
    _needRefill |= _dumpLayout;

    for ( auto &widget : _widgets )
    {
        Widget::LayoutStatus const status = widget->ApplyLayout ( renderer, fontStorage );
        _needRefill |= status._hasChanges;
        _neededUIVertices += status._neededUIVertices;
    }

    if ( _neededUIVertices == 0UZ )
        uiPass.RequestEmptyUI ();

    if ( !uiPass.UploadGPUFontData ( renderer, commandBuffer ) ) [[unlikely]]
    {
        AV_ASSERT ( false )
        return false;
    }

    android_vulkan::ScopeGuard const dumpReset (
        [ this, &renderer, &uiPass, commandBuffer ] () noexcept {
            _dumpLayout = false;
            uiPass.UploadGPUGeometryData ( renderer, commandBuffer );
        }
    );

    if ( _neededUIVertices == 0UZ )
        return true;

    VkExtent2D const &viewport = renderer.GetViewportResolution ();

    auto const end = _widgets.rend ();
    auto begin = _widgets.rbegin ();

    for ( auto it = begin; it != end; ++it )
        _needRefill |= ( *it )->UpdateCache ( fontStorage, viewport );

    if ( !_needRefill )
        return true;

    pbr::UIPass::UIBufferResponse response = uiPass.RequestUIBuffer ( _neededUIVertices );

    if ( !response ) [[unlikely]]
        return false;

    pbr::UIElement::SubmitInfo info
    {
        ._uiPass = &uiPass,
        ._uiBufferStreams = *response
    };

    for ( auto it = begin; it != end; ++it )
        ( *it )->Submit ( info );

    if ( _dumpLayout ) [[unlikely]]
    {
        std::filesystem::path const directory = editor::OSUtils::ResolvePath ( SNAPSHOT_DIRECTORY );
        std::filesystem::create_directories ( directory );
        pbr::SVGWriter writer ( directory.string ().c_str (), viewport.width, viewport.height );

        for ( auto it = begin; it != end; ++it )
        {
            ( *it )->DumpLayout ( writer );
        }
    }

    _needRefill = false;
    return true;
}

void UIManager::EventLoop () noexcept
{
    MessageQueue &messageQueue = MessageQueue::Instance ();
    messageQueue.EnqueueBack ( Message ( eMessageType::ModuleStarted ) );
    std::optional<Message::SerialNumber> lastRefund {};

    for ( ; ; )
    {
        AV_TRACE ( "Event loop" )
        Message message = messageQueue.DequeueBegin ( lastRefund );

        GX_DISABLE_WARNING ( 4061 )

        switch ( message._type )
        {
            case eMessageType::DoubleClick:
                OnDoubleClick ( messageQueue, std::move ( message ) );
            break;

            case eMessageType::InvokeUI:
                OnInvokeUI ( messageQueue, std::move ( message ) );
            break;

            case eMessageType::KeyboardKeyDown:
                OnKeyboardKeyDown ( messageQueue, std::move ( message ) );
            break;

            case eMessageType::KeyboardKeyUp:
                OnKeyboardKeyUp ( messageQueue, std::move ( message ) );
            break;

            case eMessageType::KillFocus:
                OnKillFocus ( messageQueue );
            break;

            case eMessageType::MouseHover:
                OnMouseHover ( messageQueue, std::move ( message ) );
            break;

            case eMessageType::MouseButtonDown:
                OnMouseButtonDown ( messageQueue, std::move ( message ) );
            break;

            case eMessageType::MouseButtonUp:
                OnMouseButtonUp ( messageQueue, std::move ( message ) );
            break;

            case eMessageType::MouseMove:
                OnMouseMove ( messageQueue, std::move ( message ) );
            break;

            case eMessageType::ReadClipboardResponse:
                OnReadClipboardResponse ( messageQueue, std::move ( message ) );
            break;

            case eMessageType::RepeatMouseMove:
                OnRepeatMouseMove ( messageQueue, std::move ( message ) );
            break;

            case eMessageType::SetFocus:
                OnSetFocus ( messageQueue, std::move ( message ) );
            break;

            case eMessageType::Shutdown:
                OnShutdown ( messageQueue, std::move ( message ) );
            return;

            case eMessageType::StartWidgetCaptureMouse:
                OnStartWidgetCaptureMouse ( messageQueue, std::move ( message ) );
            break;

            case eMessageType::StopWidgetCaptureMouse:
                OnStopWidgetCaptureMouse ( messageQueue );
            break;

            case eMessageType::Typing:
                OnTyping ( messageQueue, std::move ( message ) );
            break;

            case eMessageType::UIAppendWidget:
                OnUIAppendWidget ( messageQueue, std::move ( message ) );
            break;

            case eMessageType::UIPrependWidget:
                OnUIPrependWidget ( messageQueue, std::move ( message ) );
            break;

            case eMessageType::UIRemoveWidget:
                OnUIRemoveWidget ( messageQueue, std::move ( message ) );
            break;

            case eMessageType::UIReplaceWidget:
                OnUIReplaceWidget ( messageQueue, std::move ( message ) );
            break;

            default:
                lastRefund = message._serialNumber;
                messageQueue.DequeueEnd ( std::move ( message ), MessageQueue::eRefundLocation::Front );
            break;
        }

        GX_ENABLE_WARNING ( 4061 )
    }
}

void UIManager::OnDoubleClick ( MessageQueue &messageQueue, Message &&message ) noexcept
{
    AV_TRACE ( "Double click" )
    messageQueue.DequeueEnd ();

    auto const &event = *static_cast<MouseButtonEvent const *> ( message._action () );

    if ( _typingCapture ) [[unlikely]]
    {
        _typingCapture->OnDoubleClick ( event );
        return;
    }

    if ( _mouseCapture ) [[unlikely]]
    {
        _mouseCapture->OnDoubleClick ( event );
        return;
    }

    int32_t const x = event._x;
    int32_t const y = event._y;

    {
        std::shared_lock const lock ( _mutex );

        for ( auto &widget : _widgets )
        {
            if ( Widget &w = *widget; w.IsOverlapped ( x, y ) )
            {
                w.OnDoubleClick ( event );
                break;
            }
        }
    }
}

void UIManager::OnInvokeUI ( MessageQueue &messageQueue, Message &&message ) noexcept
{
    AV_TRACE ( "Invoke" )
    messageQueue.DequeueEnd ();
    std::ignore = message._action ();
}

void UIManager::OnKeyboardKeyDown ( MessageQueue &messageQueue, Message &&message ) noexcept
{
    AV_TRACE ( "Keyboard key down" )
    messageQueue.DequeueEnd ();

    KeyboardKeyEvent const event ( message );

    if ( _typingCapture )
    {
        _typingCapture->OnKeyboardKeyDown ( event._key, event._modifier );
        return;
    }

    {
        std::shared_lock const lock ( _mutex );

        for ( auto &widget : _widgets )
        {
            if ( Widget &w = *widget; w.IsOverlapped ( _lastMouseX, _lastMouseY ) )
            {
                w.OnKeyboardKeyDown ( event._key, event._modifier );
                break;
            }
        }
    }

    Hotkey::Process ( event._key, event._modifier );
}

void UIManager::OnKeyboardKeyUp ( MessageQueue &messageQueue, Message &&message ) noexcept
{
    AV_TRACE ( "Keyboard key up" )
    messageQueue.DequeueEnd ();

    KeyboardKeyEvent const event ( message );

    if ( _typingCapture )
    {
        _typingCapture->OnKeyboardKeyUp ( event._key, event._modifier );
        return;
    }

    std::shared_lock const lock ( _mutex );

    for ( auto &widget : _widgets )
    {
        if ( Widget &w = *widget; w.IsOverlapped ( _lastMouseX, _lastMouseY ) )
        {
            w.OnKeyboardKeyUp ( event._key, event._modifier );
            break;
        }
    }
}

void UIManager::OnKillFocus ( MessageQueue &messageQueue ) noexcept
{
    AV_TRACE ( "Kill focus" )
    messageQueue.DequeueEnd ();
    _typingCapture = nullptr;
}

void UIManager::OnSetFocus ( MessageQueue &messageQueue, Message &&message ) noexcept
{
    AV_TRACE ( "Set focus" )
    messageQueue.DequeueEnd ();
    _typingCapture = static_cast<Widget *> ( message._action () );
}

void UIManager::OnMouseHover ( MessageQueue &messageQueue, Message &&message ) noexcept
{
    AV_TRACE ( "Mouse hover" )
    messageQueue.DequeueEnd ();

    auto *widget = static_cast<Widget *> ( message._action () );

    if ( ( _hoverWidget != nullptr ) & ( _hoverWidget != widget ) ) [[likely]]
        _hoverWidget->OnMouseLeave ();

    _hoverWidget = widget;
}

void UIManager::OnMouseButtonDown ( MessageQueue &messageQueue, Message &&message ) noexcept
{
    AV_TRACE ( "Mouse button down" )
    messageQueue.DequeueEnd ();

    auto const &event = *static_cast<MouseButtonEvent const *> ( message._action () );

    if ( _typingCapture ) [[unlikely]]
    {
        _typingCapture->OnMouseButtonDown ( event );
        return;
    }

    if ( _mouseCapture ) [[unlikely]]
    {
        _mouseCapture->OnMouseButtonDown ( event );
        return;
    }

    int32_t const x = event._x;
    int32_t const y = event._y;

    {
        std::shared_lock const lock ( _mutex );

        for ( auto &widget : _widgets )
        {
            if ( Widget &w = *widget; w.IsOverlapped ( x, y ) )
            {
                w.OnMouseButtonDown ( event );
                break;
            }
        }
    }
}

void UIManager::OnMouseButtonUp ( MessageQueue &messageQueue, Message &&message ) noexcept
{
    AV_TRACE ( "Mouse button up" )
    messageQueue.DequeueEnd ();

    auto const &event = *static_cast<MouseButtonEvent const *> ( message._action () );

    if ( _typingCapture ) [[unlikely]]
    {
        _typingCapture->OnMouseButtonUp ( event );
        return;
    }

    if ( _mouseCapture ) [[unlikely]]
    {
        _mouseCapture->OnMouseButtonUp ( event );
        return;
    }

    int32_t const x = event._x;
    int32_t const y = event._y;

    {
        std::shared_lock const lock ( _mutex );

        for ( auto &widget : _widgets )
        {
            Widget &w = *widget;

            if ( w.IsOverlapped ( x, y ) )
            {
                w.OnMouseButtonUp ( event );
                break;
            }
        }
    }
}

void UIManager::OnMouseMove ( MessageQueue &messageQueue, Message &&message ) noexcept
{
    AV_TRACE ( "Mouse move" )
    messageQueue.DequeueEnd ();
    HandleMouseMove ( messageQueue, *static_cast<MouseMoveEvent const *> ( message._action () ) );
}

void UIManager::OnReadClipboardResponse ( MessageQueue &messageQueue, Message &&message ) noexcept
{
    AV_TRACE ( "Read clipboard response" )
    messageQueue.DequeueEnd ();

    if ( _typingCapture ) [[likely]]
    {
        _typingCapture->ApplyClipboard ( *static_cast<std::u32string const *> ( message._action () ) );
    }
}

void UIManager::OnRepeatMouseMove ( MessageQueue &messageQueue, Message &&message ) noexcept
{
    AV_TRACE ( "Repeat mouse move" )
    messageQueue.DequeueEnd ();

    HandleMouseMove ( messageQueue,
        {
            ._x = _lastMouseX,
            ._y = _lastMouseY,
            ._eventID = std::bit_cast<size_t> ( message._action () ),
            ._repeat = true
        }
    );
}

void UIManager::OnShutdown ( MessageQueue &messageQueue, Message &&refund ) noexcept
{
    AV_TRACE ( "Shutdown" )
    messageQueue.DequeueEnd ( std::move ( refund ), MessageQueue::eRefundLocation::Front );

    {
        std::lock_guard const lock ( _mutex );
        _widgets.clear ();
    }

    messageQueue.EnqueueFront ( Message ( eMessageType::ModuleStopped ) );
}

void UIManager::OnStartWidgetCaptureMouse ( MessageQueue &messageQueue, Message &&message ) noexcept
{
    AV_TRACE ( "Start widget capture input" )
    messageQueue.DequeueEnd ();
    _mouseCapture = static_cast<Widget *> ( message._action () );
}

void UIManager::OnStopWidgetCaptureMouse ( MessageQueue &messageQueue ) noexcept
{
    AV_TRACE ( "Stop widget capture input" )
    messageQueue.DequeueEnd ();
    _mouseCapture = nullptr;
}

void UIManager::OnTyping ( MessageQueue &messageQueue, Message &&message ) noexcept
{
    AV_TRACE ( "Typing" )
    messageQueue.DequeueEnd ();

    if ( _typingCapture ) [[likely]]
    {
        _typingCapture->OnTyping ( static_cast<char32_t> ( std::bit_cast<size_t> ( message._action () ) ) );
    }
}

void UIManager::OnUIAppendWidget ( MessageQueue &messageQueue, Message &&message ) noexcept
{
    AV_TRACE ( "Append widget" )
    messageQueue.DequeueEnd ();

    std::lock_guard const lock ( _mutex );
    _widgets.emplace_back ( static_cast<Widget *> ( message._action () ) );
}

void UIManager::OnUIPrependWidget ( MessageQueue &messageQueue, Message &&message ) noexcept
{
    AV_TRACE ( "Prepend widget" )
    messageQueue.DequeueEnd ();

    std::lock_guard const lock ( _mutex );
    _widgets.emplace_front ( static_cast<Widget *> ( message._action () ) );
}

void UIManager::OnUIRemoveWidget ( MessageQueue &messageQueue, Message &&message ) noexcept
{
    AV_TRACE ( "Remove widget" )
    messageQueue.DequeueEnd ();
    auto const *widget = static_cast<Widget const *> ( message._action () );
    std::unique_ptr<Widget> toRemove {};

    {
        std::lock_guard const lock ( _mutex );
        auto const end = _widgets.end ();

        auto const findResult = std::find_if ( _widgets.begin (),
            end,

            [ widget ]( std::unique_ptr<Widget> const &w ) noexcept -> bool
            {
                return w.get () == widget;
            }
        );

        if ( findResult == end ) [[likely]]
        {
            android_vulkan::LogWarning ( "UIManager::OnUIRemoveWidget - Can't find widget!" );
            AV_ASSERT ( false );
            return;
        }

        Widget *const cases[] = { _hoverWidget, nullptr };
        _hoverWidget = cases[ static_cast<uint32_t> ( _hoverWidget && widget->HasChild ( *_hoverWidget ) ) ];
        toRemove = std::move ( *findResult );
        _widgets.erase ( findResult );
        _needRefill = true;
    }
}

void UIManager::OnUIReplaceWidget ( MessageQueue &messageQueue, Message &&message ) noexcept
{
    AV_TRACE ( "Replace widget" )
    messageQueue.DequeueEnd ();

    auto const &replaceInfo = *static_cast<ReplaceInfo const *> ( message._action () );
    std::unique_ptr<Widget> toRemove {};

    {
        std::lock_guard const lock ( _mutex );
        auto const end = _widgets.end ();

        auto const findResult = std::find_if ( _widgets.begin (),
            end,

            [ target = replaceInfo._old ]( std::unique_ptr<Widget> &w ) noexcept -> bool
            {
                return w.get () == target;
            }
        );

        if ( findResult == end ) [[unlikely]]
        {
            android_vulkan::LogWarning ( "UIManager::OnUIReplaceWidget - Can't find widget!" );
            AV_ASSERT ( false );
            return;
        }

        Widget *const cases[] = { _hoverWidget, nullptr };
        _hoverWidget = cases[ static_cast<uint32_t> ( _hoverWidget && replaceInfo._old->HasChild ( *_hoverWidget ) ) ];
        toRemove = std::move ( *findResult );

        findResult->reset ( replaceInfo._new );
        _needRefill = true;
    }
}

void UIManager::HandleMouseMove ( MessageQueue &messageQueue, MouseMoveEvent const &event ) noexcept
{
    int32_t const x = event._x;
    int32_t const y = event._y;
    _lastMouseX = x;
    _lastMouseY = y;

    if ( _mouseCapture ) [[unlikely]]
    {
        _mouseCapture->OnMouseMove ( event );
        return;
    }

    {
        std::shared_lock const lock ( _mutex );

        for ( auto &widget : _widgets )
        {
            Widget &w = *widget;

            if ( w.IsOverlapped ( x, y ) )
            {
                w.OnMouseMove ( event );
                return;
            }
        }
    }

    size_t const eventID = event._eventID;

    if ( eventID - std::exchange ( _eventID, eventID ) <= 1U ) [[likely]]
        return;

    messageQueue.EnqueueBack (
        Message ( eMessageType::ChangeCursor,
            [ value = std::bit_cast<void *> ( eCursor::Arrow ) ] () noexcept {
                return value;
            }
        )
    );
}

} // namespace editor
