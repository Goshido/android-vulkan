#ifndef EDITOR_RIGID_BODY_COMPONENT_HPP
#define EDITOR_RIGID_BODY_COMPONENT_HPP


#include "component.hpp"


namespace editor {

class RigidBodyComponent final : public Component
{
    public:
        constexpr static std::string_view       TYPE = "RigidBody";

    public:
        explicit RigidBodyComponent () noexcept;

        RigidBodyComponent ( RigidBodyComponent const & ) = delete;
        RigidBodyComponent &operator = ( RigidBodyComponent const & ) = delete;

        RigidBodyComponent ( RigidBodyComponent && ) = delete;
        RigidBodyComponent &operator = ( RigidBodyComponent && ) = delete;

        explicit RigidBodyComponent ( SaveState::Container const &info ) noexcept;

        ~RigidBodyComponent () = default;

    private:
        [[nodiscard]] ComponentRef Duplicate ( Actor &owner ) const noexcept override;
        void ShowProperties ( PropertyTool &propertyTool ) noexcept override;
        void Register ( Actor &actor ) noexcept override;
        void Unregister () noexcept override;
        void Save ( SaveState::Container &root ) const noexcept override;
};

} // namespace editor


#endif // EDITOR_RIGID_BODY_COMPONENT_HPP
