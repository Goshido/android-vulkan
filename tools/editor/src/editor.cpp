#include <precompiled_headers.hpp>
#include <av_assert.hpp>
#include <component.hpp>
#include <editor.hpp>
#include <logger.hpp>
#include <save_state.hpp>
#include <trace.hpp>
#include <pbr/css_unit_to_device_pixel.hpp>


namespace editor {

namespace {

constexpr std::string_view CONFIG_PATH = R"__(%APPDATA%\Goshido Inc\Editor\editor.cfg)__";

constexpr std::string_view CONFIG_KEY_GPU = "user GPU";
constexpr std::string_view CONFIG_KEY_UI_ZOOM = "UI zoom";
constexpr std::string_view CONFIG_KEY_VSYNC = "vSync";

constexpr std::string_view CLI_USER_GPU = "--gpu";
constexpr std::string_view CLI_VULKAN_INIT_LOGS = "--vulkan-init-logs";

// It prevents busy loop.
// [2024/09/22] It's impossible to sleep less than 1 ms on Windows.
constexpr std::chrono::milliseconds IDLE ( 1U );

constexpr float COMFORTABLE_VIEW_DISTANCE_METERS = 8.0e-1F;

} // end of anonymous namespace

//----------------------------------------------------------------------------------------------------------------------

Editor::Editor ( CommandLine &&commandLine ) noexcept:
    _commandLine ( std::move ( commandLine ) )
{
    // NOTHING
}

bool Editor::Run () noexcept
{
    AV_THREAD_NAME ( "Main" )
    std::filesystem::current_path ( "../../assets" );

    if ( !InitModules () ) [[unlikely]]
        return false;

    Component::InitSpawners ();
    EventLoop ();
    DestroyModules ();
    return true;
}

bool Editor::InitModules () noexcept
{
    AV_TRACE ( "Init modules" )
    Config const config = LoadConfig ();
    _uiZoom = config._uiZoom;
    android_vulkan::Renderer &renderer = NativeRenderer::Instance ();

    std::thread (
        [ this, &renderer, &config ] () noexcept
        {
            AV_THREAD_NAME ( "Init Vulkan" )

            auto *value = reinterpret_cast<void *> (
                static_cast<uintptr_t> ( renderer.OnCreateDevice ( config._gpu, IsProvideVulkanInitLogs () ) )
            );

            _messageQueue.EnqueueBack (
                Message ( eMessageType::VulkanInitReport,
                    [ value ] () noexcept {
                        return value;
                    }
                )
            );
        }
    ).detach ();

    bool result = _mainWindow.MakeWindow ( _messageQueue );
    std::optional<uint32_t> knownSerialNumber {};

    for ( bool waiting = true; waiting; )
    {
        AV_TRACE ( "Editor: async init loop" )
        Message message = _messageQueue.DequeueBegin ( knownSerialNumber );

        GX_DISABLE_WARNING ( 4061 )

        switch ( message._type )
        {
            case eMessageType::VulkanInitReport:
                _messageQueue.DequeueEnd ();
                result &= static_cast<bool> ( reinterpret_cast<uintptr_t> ( message._action () ) );
                waiting = false;
            break;

            case eMessageType::WindowVisibilityChanged:
                _messageQueue.DequeueEnd ();
                _stopRendering = static_cast<bool> ( std::bit_cast<uintptr_t> ( message._action () ) );
            break;

            default:
                knownSerialNumber = message._serialNumber;
                _messageQueue.DequeueEnd ( std::move ( message ), MessageQueue::eRefundLocation::Front );
            break;
        }

        GX_ENABLE_WARNING ( 4061 )
    }

    if ( !result ) [[unlikely]]
    {
        DestroyModules ();
        return false;
    }

    float const dpi = _uiZoom * _mainWindow.GetDPI ();
    renderer.OnSetDPI ( dpi );
    pbr::CSSUnitToDevicePixel::Init ( dpi, COMFORTABLE_VIEW_DISTANCE_METERS );

    android_vulkan::Renderer::eSwapchainResult const status = renderer.OnCreateSwapchain ( false,
        reinterpret_cast<android_vulkan::WindowHandle> ( _mainWindow.GetNativeWindow () ),
        config._vSync
    );

    if ( status != android_vulkan::Renderer::eSwapchainResult::Success ) [[unlikely]]
        return false;

    _io.Init ();
    _uiManager.Init ();
    _timerManager.Init ();
    _renderSession.Init ();

    return true;
}

void Editor::DestroyModules () noexcept
{
    AV_TRACE ( "Destroying modules" )
    std::optional<uint32_t> knownSerialNumber {};

    while ( _runningModules )
    {
        Message message = _messageQueue.DequeueBegin ( knownSerialNumber );

        GX_DISABLE_WARNING ( 4061 )

        switch ( message._type )
        {
            case eMessageType::FrameComplete:
                _messageQueue.DequeueEnd ();
            break;

            case eMessageType::ModuleStopped:
                OnModuleStopped ();
            break;

            default:
                knownSerialNumber = message._serialNumber;
                _messageQueue.DequeueEnd ( std::move ( message ), MessageQueue::eRefundLocation::Front );
            break;
        }

        GX_ENABLE_WARNING ( 4061 )
    }

    if ( !_mainWindow.Destroy () ) [[unlikely]]
        android_vulkan::LogError ( "Editor: Can't destroy main window" );

    _timerManager.Destroy ();
    _renderSession.Destroy ();
    _uiManager.Destroy ();
    _io.Destroy ();

    android_vulkan::Renderer &renderer = NativeRenderer::Instance ();
    renderer.OnDestroySwapchain ( false );
    renderer.OnDestroyDevice ();
}

void Editor::ShutdownWorkspace ( std::optional<Message::SerialNumber> &lastRefund ) noexcept
{
    while ( !_frameComplete )
    {
        std::this_thread::sleep_for ( IDLE );
        Message message = _messageQueue.DequeueBegin ( lastRefund );

        GX_DISABLE_WARNING ( 4061 )

        switch ( message._type )
        {
            case eMessageType::FrameComplete:
                OnFrameComplete ();
            break;

            case eMessageType::RunEventLoop:
                [[fallthrough]];
            case eMessageType::StartTimer:
                [[fallthrough]];
            case eMessageType::StopTimer:
                _messageQueue.DequeueEnd ();
            break;

            default:
                lastRefund = message._serialNumber;
                _messageQueue.DequeueEnd ( std::move ( message ), MessageQueue::eRefundLocation::Front );
            break;
        }

        GX_ENABLE_WARNING ( 4061 )
    }

    SaveState config {};
    SaveState::Container &root = config.GetContainer ();
    android_vulkan::Renderer &renderer = NativeRenderer::Instance ();
    root.Write ( CONFIG_KEY_GPU, renderer.GetDeviceName () );
    root.Write ( CONFIG_KEY_UI_ZOOM, _uiZoom );
    root.Write ( CONFIG_KEY_VSYNC, renderer.GetVSync () );

    _workspace.Destroy ( root );

    if ( !config.Save ( CONFIG_PATH ) ) [[unlikely]]
    {
        android_vulkan::LogError ( "Editor: Can't save config %s", CONFIG_PATH.data () );
    }
}

void Editor::ShutdownAllExceptIO ( std::optional<Message::SerialNumber> &lastRefund ) noexcept
{
    _messageQueue.EnqueueBack ( Message ( eMessageType::Shutdown ) );

    while ( _runningModules > 1U )
    {
        std::this_thread::sleep_for ( IDLE );
        Message message = _messageQueue.DequeueBegin ( lastRefund );

        GX_DISABLE_WARNING ( 4061 )

        switch ( message._type )
        {
            case eMessageType::Shutdown:
                _messageQueue.DequeueEnd ();
                _messageQueue.EnqueueBack ( Message ( eMessageType::Shutdown ) );
            break;

            case eMessageType::ModuleStopped:
                OnModuleStopped ();
            break;

            case eMessageType::RunEventLoop:
                [[fallthrough]];
            case eMessageType::StartTimer:
                [[fallthrough]];
            case eMessageType::StopTimer:
                _messageQueue.DequeueEnd ();
            break;

            default:
                lastRefund = message._serialNumber;
                _messageQueue.DequeueEnd ( std::move ( message ), MessageQueue::eRefundLocation::Front );
            break;
        }

        GX_ENABLE_WARNING ( 4061 )
    }
}

void Editor::ShutdownIO ( std::optional<Message::SerialNumber> &lastRefund ) noexcept
{
    _messageQueue.EnqueueBack ( Message ( eMessageType::StopIO ) );

    while ( _runningModules > UINT16_C ( 0 ) )
    {
        std::this_thread::sleep_for ( IDLE );
        Message message = _messageQueue.DequeueBegin ( lastRefund );

        GX_DISABLE_WARNING ( 4061 )

        switch ( message._type )
        {
            case eMessageType::RunEventLoop:
                [[fallthrough]];
            case eMessageType::Shutdown:
                _messageQueue.DequeueEnd ();
            break;

            case eMessageType::ModuleStopped:
                OnModuleStopped ();
            break;

            default:
                lastRefund = message._serialNumber;
                _messageQueue.DequeueEnd ( std::move ( message ), MessageQueue::eRefundLocation::Front );
            break;
        }

        GX_ENABLE_WARNING ( 4061 )
    }
}

void Editor::EventLoop () noexcept
{
    ScheduleEventLoop ();
    std::optional<Message::SerialNumber> lastRefund {};

    for ( ; ; )
    {
        AV_TRACE ( "Event loop" )
        std::this_thread::sleep_for ( IDLE );
        Message message = _messageQueue.DequeueBegin ( lastRefund );

        GX_DISABLE_WARNING ( 4061 )

        switch ( message._type )
        {
            case eMessageType::ChangeCursor:
                OnChangeCursor ( std::move ( message ) );
            break;

            case eMessageType::CaptureKeyboard:
                OnCaptureKeyboard ();
            break;

            case eMessageType::CaptureMouse:
                OnCaptureMouse ();
            break;

            case eMessageType::CloseEditor:
                OnShutdown ();
            return;

            case eMessageType::DPIChanged:
                OnDPIChanged ( std::move ( message ) );
            break;

            case eMessageType::FrameComplete:
                OnFrameComplete ();
            break;

            case eMessageType::ModuleStarted:
                OnModuleStarted ();
            break;

            case eMessageType::ModuleStopped:
                OnModuleStopped ();
            break;

            case eMessageType::ReadClipboardRequest:
                OnReadClipboardRequest ();
            break;

            case eMessageType::RecreateSwapchain:
                OnRecreateSwapchain ();
            break;

            case eMessageType::ReleaseKeyboard:
                OnReleaseKeyboard ();
            break;

            case eMessageType::ReleaseMouse:
                OnReleaseMouse ();
            break;

            case eMessageType::RunEventLoop:
                OnRunEvent ();
            break;

            case eMessageType::TriggerMouseMove:
                OnTriggerMouseMove ();
            break;

            case eMessageType::WindowVisibilityChanged:
                OnWindowVisibilityChanged ( std::move ( message ) );
            break;

            case eMessageType::WriteClipboard:
                OnWriteClipboard ( std::move ( message ) );
            break;

            default:
                lastRefund = message._serialNumber;
                _messageQueue.DequeueEnd ( std::move ( message ), MessageQueue::eRefundLocation::Front );
            break;
        }

        GX_ENABLE_WARNING ( 4061 )
    }
}

void Editor::OnCaptureKeyboard () noexcept
{
    AV_TRACE ( "Capture keyboard" )
    _messageQueue.DequeueEnd ();
    _mainWindow.CaptureKeyboard ();
}

void Editor::OnReleaseKeyboard () noexcept
{
    AV_TRACE ( "Release keyboard" )
    _messageQueue.DequeueEnd ();
    _mainWindow.ReleaseKeyboard ();
}

void Editor::OnCaptureMouse () noexcept
{
    AV_TRACE ( "Capture input" )
    _messageQueue.DequeueEnd ();
    _mainWindow.CaptureMouse ();
}

void Editor::OnReleaseMouse () noexcept
{
    AV_TRACE ( "Release input" )
    _messageQueue.DequeueEnd ();
    _mainWindow.ReleaseMouse ();
}

void Editor::OnChangeCursor ( Message &&message ) noexcept
{
    AV_TRACE ( "Change cursor" )
    _messageQueue.DequeueEnd ();
    _mainWindow.ChangeCursor ( std::bit_cast<eCursor> ( message._action () ) );
}

void Editor::OnDPIChanged ( Message &&message ) noexcept
{
    AV_TRACE ( "DPI changed" )
    _messageQueue.DequeueEnd ();

    NativeRenderer::Instance ().OnSetDPI (
        _uiZoom * static_cast<float> ( reinterpret_cast<uintptr_t> ( message._action () ) )
    );
    // FUCK
}

void Editor::OnFrameComplete () noexcept
{
    _messageQueue.DequeueEnd ();
    _frameComplete = true;
}

void Editor::OnModuleStarted () noexcept
{
    AV_TRACE ( "Module started" )
    _messageQueue.DequeueEnd ();
    ++_runningModules;

    if ( _runningModules == 4U ) [[unlikely]]
    {
        _workspace.Init ( _save->GetContainer () );
        _save.reset ();
    }
}

void Editor::OnModuleStopped () noexcept
{
    AV_TRACE ( "Module stopped" )
    _messageQueue.DequeueEnd ();
    --_runningModules;
}

void Editor::OnReadClipboardRequest () noexcept
{
    AV_TRACE ( "Read clipboard request" )
    _messageQueue.DequeueEnd ();
    _mainWindow.ReadClipboard ();
}

void Editor::OnRecreateSwapchain () noexcept
{
    AV_TRACE ( "Recreate swapchain" )
    _messageQueue.DequeueEnd ();
    android_vulkan::Renderer &renderer = NativeRenderer::Instance ();

    bool const waitResult = android_vulkan::Renderer::CheckVkResult ( vkQueueWaitIdle ( renderer.GetQueue () ),
        "editor::Editor::OnRecreateSwapchain",
        "Can't wait queue idle"
    );

    if ( !waitResult ) [[unlikely]]
    {
        AV_ASSERT ( false )
        return;
    }

    renderer.OnDestroySwapchain ( true );

    android_vulkan::Renderer::eSwapchainResult const swapchainResult = renderer.OnCreateSwapchain ( true,
        reinterpret_cast<android_vulkan::WindowHandle> ( _mainWindow.GetNativeWindow () ),
        renderer.GetVSync ()
    );

    switch ( swapchainResult )
    {
        case android_vulkan::Renderer::eSwapchainResult::Success:
            _messageQueue.EnqueueBack ( Message ( eMessageType::SwapchainCreated ) );
        break;

        case android_vulkan::Renderer::eSwapchainResult::ZeroExtend:
            [[fallthrough]];
        case android_vulkan::Renderer::eSwapchainResult::Fail:
            [[fallthrough]];
        default:
            AV_ASSERT ( false )
        break;
    }
}

void Editor::OnRunEvent () noexcept
{
    _messageQueue.DequeueEnd ();
    _mainWindow.Execute ();

    if ( !_stopRendering & _frameComplete ) [[likely]]
    {
        _messageQueue.EnqueueBack ( Message ( eMessageType::RenderFrame ) );
        _frameComplete = false;
    }

    ScheduleEventLoop ();
}

void Editor::OnShutdown () noexcept
{
    AV_TRACE ( "Shutdown" )
    _messageQueue.DequeueEnd ();

    std::optional<Message::SerialNumber> lastRefund {};
    ShutdownWorkspace ( lastRefund );
    ShutdownAllExceptIO ( lastRefund );
    ShutdownIO ( lastRefund );
}

void Editor::OnTriggerMouseMove () noexcept
{
    AV_TRACE ( "Trigger mouse move" )
    _messageQueue.DequeueEnd ();
    _mainWindow.TriggerMouseMove ();
}

void Editor::OnWindowVisibilityChanged ( Message &&message ) noexcept
{
    AV_TRACE ( "Main window visibility changed" )
    _messageQueue.DequeueEnd ();

    bool const old = std::exchange ( _stopRendering,
        static_cast<bool> ( std::bit_cast<uintptr_t> ( message._action () ) )
    );

    android_vulkan::Renderer &renderer = NativeRenderer::Instance ();

    if ( ( ( old == _stopRendering ) | _stopRendering ) || renderer.GetSwapchain () != VK_NULL_HANDLE )
        return;

    android_vulkan::Renderer::eSwapchainResult const result = renderer.OnCreateSwapchain ( true,
        reinterpret_cast<android_vulkan::WindowHandle> ( _mainWindow.GetNativeWindow () ),
        renderer.GetVSync ()
    );

    if ( result != android_vulkan::Renderer::eSwapchainResult::Success ) [[unlikely]]
    {
        android_vulkan::LogError ( "Editor: Can't create swapchain!" );
        AV_ASSERT ( false )
        return;
    }

    _messageQueue.EnqueueBack ( Message ( eMessageType::SwapchainCreated ) );
}

void Editor::OnWriteClipboard ( Message &&message ) noexcept
{
    AV_TRACE ( "Write clipboard" )
    _messageQueue.DequeueEnd ();
    _mainWindow.WriteClipboard ( *static_cast<std::u32string const *> ( message._action () ) );
}

void Editor::ScheduleEventLoop () noexcept
{
    _messageQueue.EnqueueBack ( Message ( eMessageType::RunEventLoop ) );
}

std::string_view Editor::GetUserGPU () const noexcept
{
    size_t const count = _commandLine.size ();

    for ( size_t i = 0UZ; i < count; ++i )
    {
        if ( _commandLine[ i ] == CLI_USER_GPU )
        {
            return { _commandLine[ i + 1UZ ] };
        }
    }

    return {};
}

bool Editor::IsProvideVulkanInitLogs () const noexcept
{
    for ( char const *arg : _commandLine )
    {
        if ( arg == CLI_VULKAN_INIT_LOGS ) [[unlikely]]
        {
            return true;
        }
    }

    return false;
}

Editor::Config Editor::LoadConfig () noexcept
{
    AV_TRACE ( "Editor: load config" )
    _save = std::make_unique<SaveState> ();

    if ( !_save->Load ( CONFIG_PATH, true ) ) [[unlikely]]
    {
        android_vulkan::LogWarning ( "Editor: Can't load config %s", CONFIG_PATH.data () );
        _save.reset ();
        return {};
    }

    SaveState::Container const &root = _save->GetContainer ();
    Config result {};

    if ( std::string_view const gpu = GetUserGPU (); !gpu.empty () ) [[unlikely]]
        result._gpu = gpu;
    else
        result._gpu = root.Read ( CONFIG_KEY_GPU, DEFAULT_GPU );

    result._vSync = root.Read ( CONFIG_KEY_VSYNC, DEFAULT_VSYNC );
    result._uiZoom = root.Read ( CONFIG_KEY_UI_ZOOM, DEFAULT_UI_ZOOM );
    return result;
}

} // namespace editor
