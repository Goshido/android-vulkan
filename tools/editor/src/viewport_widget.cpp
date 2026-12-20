#include <precompiled_headers.hpp>
#include <theme.hpp>
#include <trace.hpp>
#include <viewport_widget.hpp>
#include <workspace.hpp>


namespace editor {

namespace {

constexpr float FREE_FLY_ORIENTATION_SPEED = 4.0e-3F;
constexpr float FREE_FLY_MOVE_SPEED = 4.0F;
constexpr float FREE_FLY_SPRINT_SPEED = 10.0F;
constexpr float Z_NEAR = 0.1F;
constexpr float FOV_Y = GXDegToRad ( 60.0F );
constexpr float MOVE_SPEED_THRESHOLD = 1.0e-4F;

constexpr std::string_view CONFIG_KEY_SECTION = "viewport";
constexpr std::string_view CONFIG_KEY_TOOL_COORDINATES = "tool coordinates";
constexpr std::string_view CONFIG_KEY_ACTIVE_TOOL = "active tool";

enum class eTool : uint8_t
{
    Move = UINT8_C ( 0 ),
    Rotate = UINT8_C ( 1 ),
    Scale = UINT8_C ( 2 )
};

constexpr eTool DEFAULT_TOOL = eTool::Move;
constexpr ViewportWidget::eCoordinates DEFAULT_COORDINATES = ViewportWidget::eCoordinates::Local;

} // namespace

ViewportWidget::ViewportWidget ( SaveState::Container const &save ) noexcept:
    _div (
        {
            ._borderColor = theme::TRANSPARENT_COLOR,
            ._borderWidth = theme::ZERO_LENGTH,
            ._backgroundColor = theme::TRANSPARENT_COLOR,
            ._backgroundSize = theme::ZERO_LENGTH,
            ._bottom = theme::ZERO_LENGTH,
            ._left = theme::ZERO_LENGTH,
            ._right = theme::ZERO_LENGTH,
            ._top = theme::ZERO_LENGTH,
            ._color = theme::TRANSPARENT_COLOR,
            ._display = pbr::DisplayProperty::eValue::Block,
            ._fontFile { theme::NORMAL_FONT_FAMILY.data (), theme::NORMAL_FONT_FAMILY.size () },
            ._fontSize = theme::NORMAL_FONT_SIZE,
            ._lineHeight = theme::AUTO_LENGTH,
            ._marginBottom = theme::ZERO_LENGTH,
            ._marginLeft = theme::ZERO_LENGTH,
            ._marginRight = theme::ZERO_LENGTH,
            ._marginTop = theme::ZERO_LENGTH,
            ._paddingBottom = theme::ZERO_LENGTH,
            ._paddingLeft = theme::ZERO_LENGTH,
            ._paddingRight = theme::ZERO_LENGTH,
            ._paddingTop = theme::ZERO_LENGTH,
            ._borderStyle = pbr::BorderStyleProperty::eValue::None,
            ._position = pbr::PositionProperty::eValue::Static,
            ._textAlign = pbr::TextAlignProperty::eValue::Left,
            ._verticalAlign = pbr::VerticalAlignProperty::eValue::Top,
            ._width = theme::WHOLE_LENGTH,
            ._height = theme::WHOLE_LENGTH
        },

        "viewport"
    ),

    _selectionBody ( _div,

        {
            ._borderColor = theme::TRANSPARENT_COLOR,
            ._borderWidth = theme::ZERO_LENGTH,
            ._backgroundColor = theme::YELLOW_PAINT_TRANSPARENT_COLOR,
            ._backgroundSize = theme::ZERO_LENGTH,
            ._bottom = theme::AUTO_LENGTH,
            ._left = theme::HEADER_HEIGHT,
            ._right = theme::AUTO_LENGTH,
            ._top = theme::HEADER_HEIGHT,
            ._color = theme::TRANSPARENT_COLOR,
            ._display = pbr::DisplayProperty::eValue::Block,
            ._fontFile { theme::NORMAL_FONT_FAMILY.data (), theme::NORMAL_FONT_FAMILY.size () },
            ._fontSize = theme::NORMAL_FONT_SIZE,
            ._lineHeight = theme::AUTO_LENGTH,
            ._marginBottom = theme::ZERO_LENGTH,
            ._marginLeft = theme::ZERO_LENGTH,
            ._marginRight = theme::ZERO_LENGTH,
            ._marginTop = theme::ZERO_LENGTH,
            ._paddingBottom = theme::ZERO_LENGTH,
            ._paddingLeft = theme::ZERO_LENGTH,
            ._paddingRight = theme::ZERO_LENGTH,
            ._paddingTop = theme::ZERO_LENGTH,
            ._borderStyle = pbr::BorderStyleProperty::eValue::None,
            ._position = pbr::PositionProperty::eValue::Absolute,
            ._textAlign = pbr::TextAlignProperty::eValue::Left,
            ._verticalAlign = pbr::VerticalAlignProperty::eValue::Top,
            ._width = pbr::LengthValue ( pbr::LengthValue::eType::PX, 400.0F ),
            ._height = pbr::LengthValue ( pbr::LengthValue::eType::PX, 200.0F )
        },

        "Selection (body)"
    ),

    _selectionTop ( _selectionBody,

        {
            ._borderColor = theme::TRANSPARENT_COLOR,
            ._borderWidth = theme::ZERO_LENGTH,
            ._backgroundColor = theme::YELLOW_PAINT_COLOR,
            ._backgroundSize = theme::ZERO_LENGTH,
            ._bottom = theme::AUTO_LENGTH,
            ._left = theme::ZERO_LENGTH,
            ._right = theme::AUTO_LENGTH,
            ._top = theme::ZERO_LENGTH,
            ._color = theme::TRANSPARENT_COLOR,
            ._display = pbr::DisplayProperty::eValue::Block,
            ._fontFile { theme::NORMAL_FONT_FAMILY.data (), theme::NORMAL_FONT_FAMILY.size () },
            ._fontSize = theme::NORMAL_FONT_SIZE,
            ._lineHeight = theme::AUTO_LENGTH,
            ._marginBottom = theme::ZERO_LENGTH,
            ._marginLeft = theme::ZERO_LENGTH,
            ._marginRight = theme::ZERO_LENGTH,
            ._marginTop = theme::ZERO_LENGTH,
            ._paddingBottom = theme::ZERO_LENGTH,
            ._paddingLeft = theme::ZERO_LENGTH,
            ._paddingRight = theme::ZERO_LENGTH,
            ._paddingTop = theme::ZERO_LENGTH,
            ._borderStyle = pbr::BorderStyleProperty::eValue::None,
            ._position = pbr::PositionProperty::eValue::Absolute,
            ._textAlign = pbr::TextAlignProperty::eValue::Left,
            ._verticalAlign = pbr::VerticalAlignProperty::eValue::Top,
            ._width = theme::WHOLE_LENGTH,
            ._height = pbr::LengthValue ( pbr::LengthValue::eType::PX, 1.0F )
        },

        "Selection (top)"
    ),

    _selectionRight ( _selectionBody,

        {
            ._borderColor = theme::TRANSPARENT_COLOR,
            ._borderWidth = theme::ZERO_LENGTH,
            ._backgroundColor = theme::YELLOW_PAINT_COLOR,
            ._backgroundSize = theme::ZERO_LENGTH,
            ._bottom = theme::AUTO_LENGTH,
            ._left = theme::AUTO_LENGTH,
            ._right = theme::ZERO_LENGTH,
            ._top = theme::ZERO_LENGTH,
            ._color = theme::TRANSPARENT_COLOR,
            ._display = pbr::DisplayProperty::eValue::Block,
            ._fontFile { theme::NORMAL_FONT_FAMILY.data (), theme::NORMAL_FONT_FAMILY.size () },
            ._fontSize = theme::NORMAL_FONT_SIZE,
            ._lineHeight = theme::AUTO_LENGTH,
            ._marginBottom = theme::ZERO_LENGTH,
            ._marginLeft = theme::ZERO_LENGTH,
            ._marginRight = theme::ZERO_LENGTH,
            ._marginTop = theme::ZERO_LENGTH,
            ._paddingBottom = theme::ZERO_LENGTH,
            ._paddingLeft = theme::ZERO_LENGTH,
            ._paddingRight = theme::ZERO_LENGTH,
            ._paddingTop = theme::ZERO_LENGTH,
            ._borderStyle = pbr::BorderStyleProperty::eValue::None,
            ._position = pbr::PositionProperty::eValue::Absolute,
            ._textAlign = pbr::TextAlignProperty::eValue::Left,
            ._verticalAlign = pbr::VerticalAlignProperty::eValue::Top,
            ._width = pbr::LengthValue ( pbr::LengthValue::eType::PX, 1.0F ),
            ._height = theme::WHOLE_LENGTH
        },

        "Selection (right)"
    ),

    _selectionBottom ( _selectionBody,

        {
            ._borderColor = theme::TRANSPARENT_COLOR,
            ._borderWidth = theme::ZERO_LENGTH,
            ._backgroundColor = theme::YELLOW_PAINT_COLOR,
            ._backgroundSize = theme::ZERO_LENGTH,
            ._bottom = theme::ZERO_LENGTH,
            ._left = theme::ZERO_LENGTH,
            ._right = theme::AUTO_LENGTH,
            ._top = theme::AUTO_LENGTH,
            ._color = theme::TRANSPARENT_COLOR,
            ._display = pbr::DisplayProperty::eValue::Block,
            ._fontFile { theme::NORMAL_FONT_FAMILY.data (), theme::NORMAL_FONT_FAMILY.size () },
            ._fontSize = theme::NORMAL_FONT_SIZE,
            ._lineHeight = theme::AUTO_LENGTH,
            ._marginBottom = theme::ZERO_LENGTH,
            ._marginLeft = theme::ZERO_LENGTH,
            ._marginRight = theme::ZERO_LENGTH,
            ._marginTop = theme::ZERO_LENGTH,
            ._paddingBottom = theme::ZERO_LENGTH,
            ._paddingLeft = theme::ZERO_LENGTH,
            ._paddingRight = theme::ZERO_LENGTH,
            ._paddingTop = theme::ZERO_LENGTH,
            ._borderStyle = pbr::BorderStyleProperty::eValue::None,
            ._position = pbr::PositionProperty::eValue::Absolute,
            ._textAlign = pbr::TextAlignProperty::eValue::Left,
            ._verticalAlign = pbr::VerticalAlignProperty::eValue::Top,
            ._width = theme::WHOLE_LENGTH,
            ._height = pbr::LengthValue ( pbr::LengthValue::eType::PX, 1.0F )
        },

        "Selection (bottom)"
    ),

    _selectionLeft ( _selectionBody,

        {
            ._borderColor = theme::TRANSPARENT_COLOR,
            ._borderWidth = theme::ZERO_LENGTH,
            ._backgroundColor = theme::YELLOW_PAINT_COLOR,
            ._backgroundSize = theme::ZERO_LENGTH,
            ._bottom = theme::AUTO_LENGTH,
            ._left = theme::ZERO_LENGTH,
            ._right = theme::AUTO_LENGTH,
            ._top = theme::ZERO_LENGTH,
            ._color = theme::TRANSPARENT_COLOR,
            ._display = pbr::DisplayProperty::eValue::Block,
            ._fontFile { theme::NORMAL_FONT_FAMILY.data (), theme::NORMAL_FONT_FAMILY.size () },
            ._fontSize = theme::NORMAL_FONT_SIZE,
            ._lineHeight = theme::AUTO_LENGTH,
            ._marginBottom = theme::ZERO_LENGTH,
            ._marginLeft = theme::ZERO_LENGTH,
            ._marginRight = theme::ZERO_LENGTH,
            ._marginTop = theme::ZERO_LENGTH,
            ._paddingBottom = theme::ZERO_LENGTH,
            ._paddingLeft = theme::ZERO_LENGTH,
            ._paddingRight = theme::ZERO_LENGTH,
            ._paddingTop = theme::ZERO_LENGTH,
            ._borderStyle = pbr::BorderStyleProperty::eValue::None,
            ._position = pbr::PositionProperty::eValue::Absolute,
            ._textAlign = pbr::TextAlignProperty::eValue::Left,
            ._verticalAlign = pbr::VerticalAlignProperty::eValue::Top,
            ._width = pbr::LengthValue ( pbr::LengthValue::eType::PX, 1.0F ),
            ._height = theme::WHOLE_LENGTH
        },

        "Selection (left)"
    )
{
    SaveState::Container const &root = save.ReadContainer ( CONFIG_KEY_SECTION );

    _coordinates = static_cast<eCoordinates> (
        root.Read ( CONFIG_KEY_TOOL_COORDINATES, static_cast<uint8_t> ( DEFAULT_COORDINATES ) )
    );

    switch ( static_cast<eTool> ( root.Read ( CONFIG_KEY_ACTIVE_TOOL, static_cast<uint8_t> ( DEFAULT_TOOL ) ) ) )
    {
        case eTool::Move:
            _activeTool = &_moveTool;
            _toolMouseMove = &ViewportWidget::OnMoveToolMouseMove;
        break;

        case eTool::Rotate:
            _activeTool = &_rotateTool;
            _toolMouseMove = &ViewportWidget::OnRotateToolMouseMove;
        break;

        case eTool::Scale:
            _activeTool = &_scaleTool;
            _toolMouseMove = &ViewportWidget::OnScaleToolMouseMove;
        break;

        default:
            // IMPOSSIBLE
        break;
    }

    _selectionBody.AppendChildElement ( _selectionTop );
    _selectionBody.AppendChildElement ( _selectionRight );
    _selectionBody.AppendChildElement ( _selectionBottom );
    _selectionBody.AppendChildElement ( _selectionLeft );

    _div.AppendChildElement ( _selectionBody );
    _selectionBody.Hide ();
}

void ViewportWidget::Init () noexcept
{
    _useMoveTool = Hotkey ( eKey::KeyW,
        false,
        false,
        false,

        [ this ] () noexcept {
            SwitchTool ( _moveTool );
            _toolMouseMove = &ViewportWidget::OnMoveToolMouseMove;
        }
    );

    _useRotateTool = Hotkey ( eKey::KeyE,
        false,
        false,
        false,

        [ this ] () noexcept {
            SwitchTool ( _rotateTool );
            _toolMouseMove = &ViewportWidget::OnRotateToolMouseMove;
        }
    );

    _useScaleTool = Hotkey ( eKey::KeyR,
        false,
        false,
        false,

        [ this ] () noexcept {
            SwitchTool ( _scaleTool );
            _toolMouseMove = &ViewportWidget::OnScaleToolMouseMove;
        }
    );

    _toggleCoordinates = Hotkey ( eKey::KeyX,
        false,
        false,
        false,

        [ this ] () noexcept {
            _coordinates = static_cast<eCoordinates> ( UINT8_C ( 1 ) - static_cast<uint8_t> ( _coordinates ) );
            OnSelectionChanged ( Workspace::GetSelection ().GetActors () );
        }
    );
}

void ViewportWidget::Destroy ( SaveState::Container &save ) noexcept
{
    _useMoveTool = {};
    _useRotateTool = {};
    _useScaleTool = {};

    SaveState::Container &root = save.WriteContainer ( CONFIG_KEY_SECTION );
    root.Write ( CONFIG_KEY_TOOL_COORDINATES, static_cast<uint8_t> ( _coordinates ) );

    if ( _activeTool == &_moveTool )
    {
        root.Write ( CONFIG_KEY_ACTIVE_TOOL, static_cast<uint8_t> ( eTool::Move ) );
        return;
    }

    if ( _activeTool == &_rotateTool )
    {
        root.Write ( CONFIG_KEY_ACTIVE_TOOL, static_cast<uint8_t> ( eTool::Rotate ) );
        return;
    }

    root.Write ( CONFIG_KEY_ACTIVE_TOOL, static_cast<uint8_t> ( eTool::Scale ) );
}

void ViewportWidget::Update ( float deltaTime, float dpi ) noexcept
{
    if ( _stateHandlers._keyUp == &ViewportWidget::OnFreeFlyKeyUp )
    {
        DoFreeFly ( deltaTime, dpi );
    }
}

GXMat4 const &ViewportWidget::GetLocal () const noexcept
{
    return _local;
}

void ViewportWidget::SetLocal ( float yaw, float pitch, GXVec3 const &location ) noexcept
{
    _eulerAngles = GXVec2 ( yaw, pitch );
    _location = location;

    UpdateRotation ();
    UpdateViewProjection ();
}

uint64_t ViewportWidget::GetToView () const noexcept
{
    return _toView;
}

GXMat4 const &ViewportWidget::GetViewProjection () const noexcept
{
    return _viewProjection;
}

GXVec3 ViewportWidget::GetVI () const noexcept
{
    float const t = std::tan ( 0.5F * FOV_Y );
    GXVec3 forward {};
    _rotation.GetForward ( forward );

    GXVec3 result {};
    result.Multiply ( forward, ( t + t ) * _invHeight );
    return result;
}

void ViewportWidget::OnContentCommitted ( Selection::Actors const &actors ) noexcept
{
    if ( actors.empty () )
        return;

    AV_TRACE ( "Viewport: content committed" )
    _activeTool->Begin ( actors, ResolveToolRotation ( actors ) );
}

void ViewportWidget::OnContentUpdated ( Selection::Actors const &actors ) noexcept
{
    AV_TRACE ( "Viewport: content updated" )
    _activeTool->OnContentUpdated ( actors, ResolveToolRotation ( actors ) );
}

void ViewportWidget::OnSelectionChanged ( Selection::Actors &actors ) noexcept
{
    AV_TRACE ( "Viewport: selection change" )

    if ( actors.empty () )
    {
        _activeTool->Deactivate ();
        _toolVisible = false;
        _state._toolHit = UINT8_C ( 0 );
        return;
    }

    _activeTool->Begin ( actors, ResolveToolRotation ( actors ) );
    _activeTool->Activate ();
    _toolVisible = true;
}

void ViewportWidget::OnKeyboardKeyDown ( eKey key, KeyModifier modifier ) noexcept
{
    AV_TRACE ( "Viewport: key down" )
    UpdateKeyboardState ( key, modifier, UINT8_C ( 1 ) );
    ( this->*_stateHandlers._keyDown ) ();
}

void ViewportWidget::OnKeyboardKeyUp ( eKey key, KeyModifier modifier ) noexcept
{
    AV_TRACE ( "Viewport: key up" )
    UpdateKeyboardState ( key, modifier, UINT8_C ( 0 ) );
    ( this->*_stateHandlers._keyUp ) ();
}

void ViewportWidget::OnMouseButtonDown ( MouseButtonEvent const &event ) noexcept
{
    AV_TRACE ( "Viewport: mouse key down" )
    UpdateMouseState ( event, UINT8_C ( 1 ) );
    ( this->*_stateHandlers._keyDown ) ();
}

void ViewportWidget::OnMouseButtonUp ( MouseButtonEvent const &event ) noexcept
{
    AV_TRACE ( "Viewport: mouse key up" )
    UpdateMouseState ( event, UINT8_C ( 0 ) );
    ( this->*_stateHandlers._keyUp ) ();
}

void ViewportWidget::OnMouseMove ( MouseMoveEvent const &event ) noexcept
{
    AV_TRACE ( "Viewport: mouse move" )
    Widget::OnMouseMove ( event );

    if ( event._repeat ) [[unlikely]]
        return;

    ChangeCursor ( eCursor::Arrow );

    _mouseNow =
    {
        .x = event._x,
        .y = event._y
    };

    ( this->*_stateHandlers._mouseMove ) ();
}

Widget::LayoutStatus ViewportWidget::ApplyLayout ( android_vulkan::Renderer &renderer,
    pbr::FontStorage &fontStorage
) noexcept
{
    AV_TRACE ( "Viewport: apply layout" )
    VkExtent2D const &viewport = renderer.GetViewportResolution ();
    GXVec2 const size ( static_cast<float> ( viewport.width ), static_cast<float> ( viewport.height ) );

    if ( ( viewport.width != _resolution.width ) | ( viewport.height != _resolution.height ) ) [[unlikely]]
    {
        _invHeight = 1.0F / size._data[ 1UZ ];
        _projection.Perspective ( FOV_Y, size._data[ 0UZ ] * _invHeight, Z_NEAR );
        UpdateViewProjection ();
        _resolution = viewport;
    }

    _lineHeights.clear ();
    _lineHeights.push_back ( 0.0F );

    pbr::UIElement::ApplyInfo applyInfo
    {
        ._canvasSize = size,
        ._fontStorage = &fontStorage,
        ._hasChanges = false,
        ._lineHeights = &_lineHeights,
        ._parentPaddingExtent = GXVec2::ZERO,
        ._pen = GXVec2::ZERO,
        ._renderer = &renderer,
        ._vertices = 0UZ
    };

    _div.ApplyLayout ( applyInfo );

    return
    {
        ._hasChanges = applyInfo._hasChanges,
        ._neededUIVertices = applyInfo._vertices
    };
}

void ViewportWidget::DumpLayout ( pbr::SVGWriter &writer ) const noexcept
{
    _div.DumpLayout ( writer );
    _selectionBody.DumpLayout ( writer );
    _selectionTop.DumpLayout ( writer );
    _selectionRight.DumpLayout ( writer );
    _selectionBottom.DumpLayout ( writer );
    _selectionLeft.DumpLayout ( writer );
}

void ViewportWidget::Submit ( pbr::UIElement::SubmitInfo &info ) noexcept
{
    AV_TRACE ( "Viewport: submit UI" )
    _div.Submit ( info );
    _rect.From ( _div.GetAbsoluteRect () );
}

bool ViewportWidget::UpdateCache ( pbr::FontStorage &fontStorage, VkExtent2D const &viewport ) noexcept
{
    AV_TRACE ( "Viewport: update UI cache" )

    pbr::UIElement::UpdateInfo info
    {
        ._fontStorage = &fontStorage,
        ._line = 0UZ,
        ._parentLineHeights = _lineHeights.data (),
        ._parentSize = GXVec2 ( static_cast<float> ( viewport.width ), static_cast<float> ( viewport.height ) ),
        ._parentTopLeft = GXVec2::ZERO,
        ._pen = GXVec2::ZERO
    };

    return _div.UpdateCache ( info );
}

GXVec3 ViewportWidget::ComputeRayDirection ( GXMat3 const &basis ) const noexcept
{
    // See <repo>/docs/gizmo-rendering.md#pixel-coverage
    float const t = std::tan ( 0.5F * FOV_Y );
    GXVec3 vi {};
    GXVec3 const &forward = basis.Forward ();
    vi.Multiply ( forward, ( t + t ) * _invHeight );

    GXVec2 alpha ( _div.GetAbsoluteRect ()._bottomRight );
    alpha.Multiply ( alpha, GXVec2 ( -0.5F, 0.5F ) );
    GXVec2 beta ( static_cast<float> ( _mouseNow.x ), static_cast<float> ( -_mouseNow.y ) );
    alpha.Sum ( alpha, beta );
    alpha.Sum ( alpha, GXVec2 ( 0.5F, -0.5F ) );
    alpha.Multiply ( alpha, vi.DotProduct ( forward ) );

    GXVec3 result {};
    basis.MultiplyVectorMatrix ( result, GXVec3 ( alpha._data[ 0UZ ], alpha._data[ 1UZ ], 1.0F ) );
    result.Normalize ();
    return result;
}

GXQuat ViewportWidget::ResolveToolRotation ( Selection::Actors const &actors ) const noexcept
{
    GXQuat const rCases[] = { GXQuat::IDENTITY, ( *actors.cbegin () )->GetRotation () };
    eCoordinates const cCases[] = { _coordinates, eCoordinates::Local };

    return rCases[
        static_cast<uint32_t> (
            ( actors.size () == 1UZ ) &
            ( cCases[ static_cast<uint32_t> ( _activeTool == &_scaleTool ) ] == eCoordinates::Local )
        )
    ];
}

void ViewportWidget::UpdateKeyboardState ( eKey key, KeyModifier modifier, uint8_t matchValue ) noexcept
{
    GX_DISABLE_WARNING ( 4061 )

    switch ( key )
    {
        case eKey::KeyW:
            _state._forward = matchValue;
        break;

        case eKey::KeyA:
            _state._left = matchValue;
        break;

        case eKey::KeyS:
            _state._backward = matchValue;
        break;

        case eKey::KeyD:
            _state._right = matchValue;
        break;

        case eKey::KeyEsc:
            _state._esc = matchValue;
        break;

        default:
            // NOTHING
        break;
    }

    GX_ENABLE_WARNING ( 4061 )

    _state._ctrl = static_cast<uint8_t> ( modifier.AnyCtrlPressed () );
    _state._shift = static_cast<uint8_t> ( modifier.AnyShiftPressed () );
    _state._alt = static_cast<uint8_t> ( modifier.AnyAltPressed () );
}

void ViewportWidget::UpdateMouseState ( MouseButtonEvent const &event, uint8_t matchValue ) noexcept
{
    GX_DISABLE_WARNING ( 4061 )

    switch ( event._key )
    {
        case eKey::LeftMouseButton:
            _state._lmb = matchValue;
        break;

        case eKey::MiddleMouseButton:
            _state._mmb = matchValue;
        break;

        case eKey::RightMouseButton:
            _state._rmb = matchValue;
        break;

        default:
            // NOTHING
        break;
    }

    GX_ENABLE_WARNING ( 4061 )

    KeyModifier const &modifier = event._modifier;
    _state._ctrl = static_cast<uint8_t> ( modifier.AnyCtrlPressed () );
    _state._shift = static_cast<uint8_t> ( modifier.AnyShiftPressed () );
    _state._alt = static_cast<uint8_t> ( modifier.AnyAltPressed () );

    _mouseNow =
    {
        .x = event._x,
        .y = event._y
    };
}

void ViewportWidget::UpdateRotation () noexcept
{
    GXQuat pitchFactor {};
    pitchFactor.FromAxisAngle ( GXVec3::RIGHT, _eulerAngles._data[ 0UZ ] );

    GXQuat yawFactor {};
    yawFactor.FromAxisAngle ( GXVec3::UP, _eulerAngles._data[ 1UZ ] );

    _rotation.Multiply ( yawFactor, pitchFactor );
}

void ViewportWidget::UpdateSelection ( int32_t left, int32_t top, int32_t width, int32_t height ) noexcept
{
    float const scale = pbr::CSSUnitToDevicePixel::GetInstance ()._devicePXtoCSSPX;

    MessageQueue::Instance ().EnqueueBack (
        Message ( eMessageType::InvokeRenderSession,
            [
                this,
                left = pbr::LengthValue ( pbr::LengthValue::eType::PX, scale * static_cast<float> ( left ) ),
                top = pbr::LengthValue ( pbr::LengthValue::eType::PX, scale * static_cast<float> ( top ) ),
                width = pbr::LengthValue ( pbr::LengthValue::eType::PX, scale * static_cast<float> ( width ) ),
                height = pbr::LengthValue ( pbr::LengthValue::eType::PX, scale * static_cast<float> ( height ) )
            ] () noexcept -> void * {
                pbr::CSSComputedValues &css = _selectionBody.GetCSS ();
                css._left = left;
                css._top = top;
                css._width = width;
                css._height = height;

                // NOLINTNEXTLINE - downcast
                static_cast<pbr::DIVUIElement &> ( _selectionBody.GetNativeElement () ).Update ();
                return nullptr;
            }
        )
    );
}

void ViewportWidget::UpdateSelectionMode () noexcept
{
    constexpr Selection::eMode const cases[] =
    {
        Selection::eMode::New,
        Selection::eMode::Toggle,
        Selection::eMode::Toggle,
        Selection::eMode::Toggle,
        Selection::eMode::New,
        Selection::eMode::Add,
        Selection::eMode::Remove,
        Selection::eMode::Add
    };

    _selectionMode = cases[
        ( static_cast<uint8_t> ( _selectionDrag ) << 2U ) |
        ( _state._ctrl << 1U ) |
        _state._shift
    ];
}

void ViewportWidget::UpdateViewProjection () noexcept
{
    _local.FromFast ( _rotation, _location );

    GXMat4 view {};
    view.Inverse ( _local );

    GXQuat toView {};
    toView.FromFast ( view );
    _toView = toView.ToTBN64 ();

    _viewProjection.Multiply ( view, _projection );
}

void ViewportWidget::OnFreeFlyKeyUp () noexcept
{
    if ( _state._mmb ) [[unlikely]]
        return;

    ReleaseMouse ();
    KillFocus ();

    _stateHandlers =
    {
        ._keyDown = &ViewportWidget::OnIdleKeyDown,
        ._keyUp = &ViewportWidget::OnNothing,
        ._mouseMove = &ViewportWidget::OnIdleMouseMove,
        ._stateEnter = &ViewportWidget::OnIdleStateEnter
    };
}

void ViewportWidget::OnFreeFlyStateEnter () noexcept
{
    _mouseCommit = _mouseNow;
    CaptureMouse ();
    SetFocus ();
}

void ViewportWidget::OnIdleKeyDown () noexcept
{
    constexpr StateHandlers const cases[] =
    {
        {
            ._keyDown = &ViewportWidget::OnIdleKeyDown,
            ._keyUp = &ViewportWidget::OnNothing,
            ._mouseMove = &ViewportWidget::OnIdleMouseMove,
            ._stateEnter = &ViewportWidget::OnIdleStateEnter
        },
        {
            ._keyDown = &ViewportWidget::OnIdleKeyDown,
            ._keyUp = &ViewportWidget::OnNothing,
            ._mouseMove = &ViewportWidget::OnIdleMouseMove,
            ._stateEnter = &ViewportWidget::OnIdleStateEnter
        },
        {
            ._keyDown = &ViewportWidget::OnSelectionKeyDown,
            ._keyUp = &ViewportWidget::OnSelectionKeyUp,
            ._mouseMove = &ViewportWidget::OnSelectionMouseMove,
            ._stateEnter = &ViewportWidget::OnSelectionStateEnter
        },
        {
            ._keyDown = &ViewportWidget::OnToolKeyDown,
            ._keyUp = &ViewportWidget::OnToolKeyUp,
            ._mouseMove = &ViewportWidget::OnToolMouseMove,
            ._stateEnter = &ViewportWidget::OnToolStateEnter
        },
        {
            ._keyDown = &ViewportWidget::OnNothing,
            ._keyUp = &ViewportWidget::OnFreeFlyKeyUp,
            ._mouseMove = &ViewportWidget::OnNothing,
            ._stateEnter = &ViewportWidget::OnFreeFlyStateEnter
        },
        {
            ._keyDown = &ViewportWidget::OnNothing,
            ._keyUp = &ViewportWidget::OnFreeFlyKeyUp,
            ._mouseMove = &ViewportWidget::OnNothing,
            ._stateEnter = &ViewportWidget::OnFreeFlyStateEnter
        },
        {
            ._keyDown = &ViewportWidget::OnNothing,
            ._keyUp = &ViewportWidget::OnFreeFlyKeyUp,
            ._mouseMove = &ViewportWidget::OnNothing,
            ._stateEnter = &ViewportWidget::OnFreeFlyStateEnter
        },
        {
            ._keyDown = &ViewportWidget::OnNothing,
            ._keyUp = &ViewportWidget::OnFreeFlyKeyUp,
            ._mouseMove = &ViewportWidget::OnNothing,
            ._stateEnter = &ViewportWidget::OnFreeFlyStateEnter
        }
    };

    _stateHandlers = cases[ ( _state._mmb << 2U ) | ( _state._lmb << 1U ) | _state._toolHit ];
    ( this->*_stateHandlers._stateEnter ) ();
}

void ViewportWidget::OnIdleMouseMove () noexcept
{
    if ( _toolVisible )
    {
        ( this->*_toolMouseMove ) ();
    }
}

void ViewportWidget::OnIdleStateEnter () noexcept
{
    if ( _toolVisible ) [[likely]]
    {
        Selection::Actors &actors = Workspace::GetSelection ().GetActors ();
        _activeTool->Begin ( actors, ResolveToolRotation ( actors ) );
    }
}

void ViewportWidget::OnSelectionKeyDown () noexcept
{
    AV_TRACE ( "Viewport: selection key down" )

    if ( _state._rmb | _state._esc ) [[likely]]
    {
        StopSelection ( true );
        return;
    }

    if ( _selectionMode == Selection::eMode::Standby )
        return;

    // [2026/07/21] Windows 11 Pro 25H2 26200.8894: OS triggers this handler many times when
    // any keyboard key is pressed. The behaviour is similar to autorepeat using long press during typing.
    // It's needed to filter such repeat events.
    Selection::eMode const old = _selectionMode;
    UpdateSelectionMode ();

    if ( _selectionMode != old )
    {
        std::ignore = Workspace::GetSelection ().Update ( _mouseNow, _selectionMode );
    }
}

void ViewportWidget::OnSelectionKeyUp () noexcept
{
    AV_TRACE ( "Viewport: selection key up" )

    if ( !_state._lmb ) [[likely]]
    {
        StopSelection ( false );
        return;
    }

    if ( _selectionMode != Selection::eMode::Standby )
    {
        UpdateSelectionMode ();
        std::ignore = Workspace::GetSelection ().Update ( _mouseNow, _selectionMode );
    }
}

void ViewportWidget::OnSelectionMouseMove () noexcept
{
    AV_TRACE ( "Viewport: selection mouse move" )

    if ( _selectionMode == Selection::eMode::Standby )
        return;

    // [2026/07/21] Selection rectangle frame pacing degrades because keyboard input accelerates OS mouse-move
    // events. To prevent CPU spin-locking, the OS message pump utilizes minimal sleep intervals. The combination
    // of these two factors causes actual mouse coordinates to arrive at irregular intervals.
    auto const rect = Workspace::GetSelection ().Update ( _mouseNow, _selectionMode );

    UpdateSelection ( rect->_left, rect->_top, rect->GetWidth (), rect->GetHeight () );
    _selectionDrag = true;
}

void ViewportWidget::OnSelectionStateEnter () noexcept
{
    constexpr Selection::eMode const cases[] = { Selection::eMode::New, Selection::eMode::Toggle };
    _selectionMode = cases[ _state._ctrl | _state._shift ];
    Workspace::GetSelection ().Begin ( _mouseNow, _selectionMode );

    _selectionBody.Show ();
    UpdateSelection ( _mouseNow.x, _mouseNow.y, 0, 0 );
    CaptureMouse ();
    SetFocus ();
}

void ViewportWidget::StopSelection ( bool cancel ) noexcept
{
    if ( std::exchange ( _selectionMode, Selection::eMode::Standby ) != Selection::eMode::Standby )
    {
        UpdateSelectionMode ();
        Workspace::GetSelection ().End ( cancel );
    }

    _stateHandlers =
    {
        ._keyDown = &ViewportWidget::OnIdleKeyDown,
        ._keyUp = &ViewportWidget::OnNothing,
        ._mouseMove = &ViewportWidget::OnIdleMouseMove,
        ._stateEnter = &ViewportWidget::OnIdleStateEnter
    };

    ReleaseMouse ();
    KillFocus ();
    _selectionBody.Hide ();
    _selectionDrag = false;
}

void ViewportWidget::OnToolKeyDown () noexcept
{
    if ( _state._rmb | _state._esc ) [[likely]]
    {
        _activeTool->Cancel ();
        StopTool ();
    }
}

void ViewportWidget::OnToolKeyUp () noexcept
{
    if ( !_state._lmb ) [[likely]]
    {
        _activeTool->End ();
        StopTool ();
    }
}

void ViewportWidget::OnToolMouseMove () noexcept
{
    ( this->*_toolMouseMove ) ();
}

void ViewportWidget::OnToolStateEnter () noexcept
{
    CaptureMouse ();
    SetFocus ();

    Selection::Actors &actors = Workspace::GetSelection ().GetActors ();
    _activeTool->Begin ( actors, ResolveToolRotation ( actors ) );
}

void ViewportWidget::StopTool () noexcept
{
    ReleaseMouse ();
    KillFocus ();

    _stateHandlers =
    {
        ._keyDown = &ViewportWidget::OnIdleKeyDown,
        ._keyUp = &ViewportWidget::OnNothing,
        ._mouseMove = &ViewportWidget::OnIdleMouseMove,
        ._stateEnter = &ViewportWidget::OnIdleStateEnter
    };

    _state._lmb = UINT8_C ( 0 );
    Selection::Actors &actors = Workspace::GetSelection ().GetActors ();

    if ( ( _activeTool == &_rotateTool ) & ( _coordinates == eCoordinates::Global ) & ( actors.size () == 1UZ ) )
        _rotateTool.Begin ( actors, GXQuat::IDENTITY );

    ( this->*_stateHandlers._stateEnter ) ();
}

void ViewportWidget::OnMoveToolMouseMove () noexcept
{
    GXMat3 basis {};
    basis.FromFast ( _rotation );

    _state._toolHit = static_cast<uint8_t> (
        _moveTool.Update ( ComputeRayDirection ( basis ), _location, GetVI (), _state._lmb == UINT8_C ( 1 ) )
    );
}

void ViewportWidget::OnRotateToolMouseMove () noexcept
{
    GXMat3 basis {};
    basis.FromFast ( _rotation );

    _state._toolHit = static_cast<uint8_t> (
        _rotateTool.Update ( ComputeRayDirection ( basis ),
            _location,
            basis,
            GetVI (),
            _mouseNow,
            _state._lmb == UINT8_C ( 1 )
        )
    );
}

void ViewportWidget::OnScaleToolMouseMove () noexcept
{
    GXMat3 basis {};
    basis.FromFast ( _rotation );

    _state._toolHit = static_cast<uint8_t> (
        _scaleTool.Update ( ComputeRayDirection ( basis ),
            _location,
            basis,
            _viewProjection,
            _resolution,
            GetVI (),
            _mouseNow,
            _state._lmb == UINT8_C ( 1 )
        )
    );
}

void ViewportWidget::OnNothing () noexcept
{
    // NOTHING
}

void ViewportWidget::DoFreeFly ( float deltaTime, float dpi ) noexcept
{
    _eulerAngles.Sum ( _eulerAngles,
        FREE_FLY_ORIENTATION_SPEED / dpi,

        GXVec2 ( static_cast<float> ( _mouseNow.y - _mouseCommit.y ),
            static_cast<float> ( _mouseNow.x - _mouseCommit.x )
        )
    );

    _mouseCommit = _mouseNow;

    _eulerAngles._data[ 0UZ ] = GXClampf ( _eulerAngles._data[ 0UZ ], -GX_MATH_HALF_PI, GX_MATH_HALF_PI );

    float yaw = _eulerAngles._data[ 1U ];
    constexpr float mirrorCases[] = { 1.0F, -1.0F };
    float const mirroring = mirrorCases[ static_cast<size_t> ( yaw < 0.0F ) ];
    yaw *= mirroring;

    while ( yaw > GX_MATH_DOUBLE_PI )
        yaw -= GX_MATH_DOUBLE_PI;

    _eulerAngles._data[ 1UZ ] = yaw * mirroring;
    UpdateRotation ();

    if ( !( _state._right | _state._left | _state._forward | _state._backward ) )
    {
        UpdateViewProjection ();
        return;
    }

    constexpr float directionCases[] = { 0.0F, 1.0F };
    GXVec3 displacementLocal = GXVec3::ZERO;
    displacementLocal._data[ 0UZ ] = directionCases[ static_cast<size_t> ( _state._right ) ];
    displacementLocal._data[ 0UZ ] += -directionCases[ static_cast<size_t> ( _state._left ) ];
    displacementLocal._data[ 2UZ ] = directionCases[ static_cast<size_t> ( _state._forward ) ];
    displacementLocal._data[ 2UZ ] += -directionCases[ static_cast<size_t> ( _state._backward ) ];

    float const l = displacementLocal.SquaredLength ();

    // For example the user is pressing A+D or W+S.
    if ( l < MOVE_SPEED_THRESHOLD ) [[unlikely]]
        return;

    constexpr float speedCases[] = { FREE_FLY_MOVE_SPEED, FREE_FLY_SPRINT_SPEED };

    displacementLocal.Multiply ( displacementLocal,
        deltaTime * speedCases[ static_cast<size_t> ( _state._shift ) ] / std::sqrt ( l )
    );

    GXVec3 displacementWorld {};
    _rotation.TransformFast ( displacementWorld, displacementLocal );
    _location.Sum ( _location, displacementWorld );
    UpdateViewProjection ();
}

void ViewportWidget::SwitchTool ( Tool &tool ) noexcept
{
    Tool *old = std::exchange ( _activeTool, &tool );

    if ( old == &tool ) [[unlikely]]
        return;

    if ( old ) [[likely]]
        old->Deactivate ();

    if ( !_toolVisible )
        return;

    Selection::Actors &actors = Workspace::GetSelection ().GetActors ();
    _activeTool->Begin ( actors, ResolveToolRotation ( actors ) );
    _activeTool->Activate ();
}

} // namespace editor
