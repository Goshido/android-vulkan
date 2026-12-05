// version 1.13

#include <precompiled_headers.hpp>
#include <GXCommon/GXMath.hpp>


[[maybe_unused]] void GXMat4::Perspective ( float fieldOfViewYRadians, float aspectRatio, float zNear ) noexcept
{
    // Reverse Z from 0 to 1, infinite far plane projection matrix.
    // See https://github.com/Goshido/android-vulkan/issues/104
    float const halfFovy = fieldOfViewYRadians * 0.5F;
    float const cot = std::cos ( halfFovy ) / std::sin ( halfFovy );

    auto &m = _data;

    m[ 0UZ ][ 0UZ ] = cot / aspectRatio;
    m[ 1UZ ][ 1UZ ] = -cot;

    m[ 2UZ ][ 2UZ ] = 0.0F;
    m[ 2UZ ][ 3UZ ] = 1.0F;
    m[ 3UZ ][ 2UZ ] = zNear;
    m[ 3UZ ][ 3UZ ] = 0.0F;

    m[ 0UZ ][ 1UZ ] = 0.0F;
    m[ 0UZ ][ 2UZ ] = 0.0F;
    m[ 0UZ ][ 3UZ ] = 0.0F;

    m[ 1UZ ][ 0UZ ] = 0.0F;
    m[ 1UZ ][ 2UZ ] = 0.0F;
    m[ 1UZ ][ 3UZ ] = 0.0F;

    m[ 2UZ ][ 0UZ ] = 0.0F;
    m[ 2UZ ][ 1UZ ] = 0.0F;

    m[ 3UZ ][ 0UZ ] = 0.0F;
    m[ 3UZ ][ 1UZ ] = 0.0F;
}

[[maybe_unused]] void GXMat4::Ortho ( float width, float height, float zNear, float zFar ) noexcept
{
    float const invRange = 1.0f / ( zFar - zNear );
    auto &m = _data;

    m[ 0UZ ][ 0UZ ] = 2.0F / width;
    m[ 1UZ ][ 1UZ ] = -2.0F / height;
    m[ 2UZ ][ 2UZ ] = invRange;
    m[ 3UZ ][ 2UZ ] = -invRange * zNear;
    m[ 3UZ ][ 3UZ ] = 1.0F;

    m[ 0UZ ][ 1UZ ] = 0.0F;
    m[ 0UZ ][ 2UZ ] = 0.0F;
    m[ 0UZ ][ 3UZ ] = 0.0F;
    m[ 1UZ ][ 0UZ ] = 0.0F;
    m[ 1UZ ][ 2UZ ] = 0.0F;
    m[ 1UZ ][ 3UZ ] = 0.0F;
    m[ 2UZ ][ 0UZ ] = 0.0F;
    m[ 2UZ ][ 1UZ ] = 0.0F;
    m[ 2UZ ][ 3UZ ] = 0.0F;
    m[ 3UZ ][ 0UZ ] = 0.0F;
    m[ 3UZ ][ 1UZ ] = 0.0F;
}
