#ifndef ANDROID_VULKAN_GAMEPAD_HPP
#define ANDROID_VULKAN_GAMEPAD_HPP


#include <GXCommon/GXWarning.hpp>

GX_DISABLE_COMMON_WARNINGS

#include <mutex>
#include <unordered_map>

GX_RESTORE_WARNING_STATE


namespace android_vulkan {

enum class eGamepadKey : uint8_t
{
    A = UINT8_C ( 0 ),
    B = UINT8_C ( 1 ),
    X = UINT8_C ( 2 ),
    Y = UINT8_C ( 3 ),
    Down = UINT8_C ( 4 ),
    Left = UINT8_C ( 5 ),
    Right = UINT8_C ( 6 ),
    Up = UINT8_C ( 7 ),
    LeftStick = UINT8_C ( 8 ),
    RightStick = UINT8_C ( 9 ),
    LeftBumper = UINT8_C ( 10 ),
    RightBumper = UINT8_C ( 11 ),
    Home = UINT8_C ( 12 ),
    Menu = UINT8_C ( 13 ),
    View = UINT8_C ( 14 )
};

constexpr inline static auto TOTAL_GAMEPAD_KEYS = static_cast<size_t> ( eGamepadKey::View ) + 1UZ;

enum class eButtonState : uint8_t
{
    Down = UINT8_C ( 0 ),
    Up
};

constexpr inline static auto TOTAL_GAMEPAD_KEY_STATES = static_cast<size_t> ( eButtonState::Up ) + 1UZ;

typedef void ( *KeyHandler ) ( void *context ) noexcept;
typedef void ( *TriggerHandler ) ( void *context, float push ) noexcept;
typedef void ( *StickHandler ) ( void *context, float horizontal, float vertical ) noexcept;

class Gamepad final
{
    private:
        struct KeyBind final
        {
            void                                *_context;
            KeyHandler                          _handler;
        };

        struct Stick final
        {
            void                                *_context;
            StickHandler                        _handler;
        };

        struct Trigger final
        {
            void                                *_context;
            TriggerHandler                      _handler;
        };

    private:
        KeyBind                                 _downKeyBinds[ TOTAL_GAMEPAD_KEYS ] {};
        KeyBind                                 _upKeyBinds[ TOTAL_GAMEPAD_KEYS ] {};

        Stick                                   _leftStick {};
        Stick                                   _rightStick {};

        Trigger                                 _leftTrigger {};
        Trigger                                 _rightTrigger {};

        std::unordered_map<int32_t, size_t>     _mapper;
        std::mutex mutable                      _mutex {};

    public:
        [[nodiscard]] static Gamepad &GetInstance () noexcept;

        Gamepad ( Gamepad const & ) = delete;
        Gamepad &operator = ( Gamepad const & ) = delete;

        Gamepad ( Gamepad && ) = delete;
        Gamepad &operator = ( Gamepad && ) = delete;

        void BindKey ( void *context, KeyHandler handler, eGamepadKey key, eButtonState state ) noexcept;
        void UnbindKey ( eGamepadKey key, eButtonState state ) noexcept;

        void BindLeftStick ( void *context, StickHandler handler ) noexcept;
        void UnbindLeftStick () noexcept;

        void BindRightStick ( void *context, StickHandler handler ) noexcept;
        void UnbindRightStick () noexcept;

        [[maybe_unused]] void BindLeftTrigger ( void *context, TriggerHandler handler ) noexcept;
        [[maybe_unused]] void UnbindLeftTrigger () noexcept;

        void BindRightTrigger ( void *context, TriggerHandler handler ) noexcept;
        void UnbindRightTrigger () noexcept;

        [[nodiscard]] bool OnKeyDown ( int32_t key ) const noexcept;
        [[nodiscard]] bool OnKeyUp ( int32_t key ) const noexcept;

        void OnLeftStick ( float x, float y ) const noexcept;
        void OnRightStick ( float x, float y ) const noexcept;

        void OnLeftTrigger ( float value ) const noexcept;
        void OnRightTrigger ( float value ) const noexcept;

    private:
        Gamepad () noexcept;
        ~Gamepad () = default;
};

} // namespace android_vulkan


#endif // ANDROID_VULKAN_GAMEPAD_HPP
