// version 1.18

#include <precompiled_headers.hpp>
#include <GXCommon/GXMath.hpp>


[[maybe_unused]] void GXVec2::Reverse () noexcept
{
    _data[ 0U ] = -_data[ 0U ];
    _data[ 1U ] = -_data[ 1U ];
}

[[maybe_unused]] void GXVec2::CalculateNormalFast ( GXVec2 const &a, GXVec2 const &b ) noexcept
{
    _data[ 0U ] = a._data[ 1U ] - b._data[ 1U ];
    _data[ 1U ] = b._data[ 0U ] - a._data[ 0U ];
}

[[maybe_unused]] float GXVec2::DotProduct ( GXVec2 const &other ) const noexcept
{
    return _data[ 0U ] * other._data[ 0U ] + _data[ 1U ] * other._data[ 1U ];
}

[[maybe_unused]] void GXVec2::Sum ( GXVec2 const &a, GXVec2 const &b ) noexcept
{
    _data[ 0U ] = a._data[ 0U ] + b._data[ 0U ];
    _data[ 1U ] = a._data[ 1U ] + b._data[ 1U ];
}

[[maybe_unused]] void GXVec2::Sum ( GXVec2 const &a, float bScale, GXVec2 const &b ) noexcept
{
    _data[ 0U ] = a._data[ 0U ] + bScale * b._data[ 0U ];
    _data[ 1U ] = a._data[ 1U ] + bScale * b._data[ 1U ];
}

[[maybe_unused]] void GXVec2::Subtract ( GXVec2 const &a, GXVec2 const &b ) noexcept
{
    _data[ 0U ] = a._data[ 0U ] - b._data[ 0U ];
    _data[ 1U ] = a._data[ 1U ] - b._data[ 1U ];
}

[[maybe_unused]] void GXVec2::Multiply ( GXVec2 const &a, GXVec2 const &b ) noexcept
{
    _data[ 0U ] = a._data[ 0U ] * b._data[ 0U ];
    _data[ 1U ] = a._data[ 1U ] * b._data[ 1U ];
}

[[maybe_unused]] void GXVec2::Multiply ( GXVec2 const &v, float scale ) noexcept
{
    _data[ 0U ] = v._data[ 0U ] * scale;
    _data[ 1U ] = v._data[ 1U ] * scale;
}

//----------------------------------------------------------------------------------------------------------------------

[[maybe_unused]] void GXVec3::Reverse () noexcept
{
    _data[ 0U ] = -_data[ 0U ];
    _data[ 1U ] = -_data[ 1U ];
    _data[ 2U ] = -_data[ 2U ];
}

[[maybe_unused]] void GXVec3::Sum ( GXVec3 const &a, GXVec3 const &b ) noexcept
{
    _data[ 0U ] = a._data[ 0U ] + b._data[ 0U ];
    _data[ 1U ] = a._data[ 1U ] + b._data[ 1U ];
    _data[ 2U ] = a._data[ 2U ] + b._data[ 2U ];
}

[[maybe_unused]] void GXVec3::Sum ( GXVec3 const &a, float bScale, GXVec3 const &b ) noexcept
{
    _data[ 0U ] = a._data[ 0U ] + bScale * b._data[ 0U ];
    _data[ 1U ] = a._data[ 1U ] + bScale * b._data[ 1U ];
    _data[ 2U ] = a._data[ 2U ] + bScale * b._data[ 2U ];
}

[[maybe_unused]] void GXVec3::Subtract ( GXVec3 const &a, GXVec3 const &b ) noexcept
{
    _data[ 0U ] = a._data[ 0U ] - b._data[ 0U ];
    _data[ 1U ] = a._data[ 1U ] - b._data[ 1U ];
    _data[ 2U ] = a._data[ 2U ] - b._data[ 2U ];
}

[[maybe_unused]] void GXVec3::Multiply ( GXVec3 const &a, float scale ) noexcept
{
    _data[ 0U ] = a._data[ 0U ] * scale;
    _data[ 1U ] = a._data[ 1U ] * scale;
    _data[ 2U ] = a._data[ 2U ] * scale;
}

[[maybe_unused]] void GXVec3::Multiply ( GXVec3 const &a, GXVec3 const &b ) noexcept
{
    _data[ 0U ] = a._data[ 0U ] * b._data[ 0U ];
    _data[ 1U ] = a._data[ 1U ] * b._data[ 1U ];
    _data[ 2U ] = a._data[ 2U ] * b._data[ 2U ];
}

[[maybe_unused]] float GXVec3::DotProduct ( GXVec3 const &other ) const noexcept
{
    return _data[ 0U ] * other._data[ 0U ] + _data[ 1U ] * other._data[ 1U ] + _data[ 2U ] * other._data[ 2U ];
}

[[maybe_unused]] void GXVec3::CrossProduct ( GXVec3 const &a, GXVec3 const &b ) noexcept
{
    _data[ 0U ] = a._data[ 1U ] * b._data[ 2U ] - a._data[ 2U ] * b._data[ 1U ];
    _data[ 1U ] = a._data[ 2U ] * b._data[ 0U ] - a._data[ 0U ] * b._data[ 2U ];
    _data[ 2U ] = a._data[ 0U ] * b._data[ 1U ] - a._data[ 1U ] * b._data[ 0U ];
}

[[maybe_unused]] void GXVec3::LinearInterpolation ( GXVec3 const &start,
    GXVec3 const &finish,
    float interpolationFactor
) noexcept
{
    GXVec3 difference {};
    difference.Subtract ( finish, start );
    Sum ( start, interpolationFactor, difference );
}

//----------------------------------------------------------------------------------------------------------------------

[[maybe_unused]] void GXVec4::Sum ( GXVec4 const &a, GXVec4 const &b ) noexcept
{
    _data[ 0U ] = a._data[ 0U ] + b._data[ 0U ];
    _data[ 1U ] = a._data[ 1U ] + b._data[ 1U ];
    _data[ 2U ] = a._data[ 2U ] + b._data[ 2U ];
    _data[ 3U ] = a._data[ 3U ] + b._data[ 3U ];
}

[[maybe_unused]] void GXVec4::Sum ( GXVec4 const &a, float bScale, GXVec4 const &b ) noexcept
{
    _data[ 0U ] = a._data[ 0U ] + bScale * b._data[ 0U ];
    _data[ 1U ] = a._data[ 1U ] + bScale * b._data[ 1U ];
    _data[ 2U ] = a._data[ 2U ] + bScale * b._data[ 2U ];
    _data[ 3U ] = a._data[ 3U ] + bScale * b._data[ 3U ];
}

[[maybe_unused]] void GXVec4::Subtract ( GXVec4 const &a, GXVec4 const &b ) noexcept
{
    _data[ 0U ] = a._data[ 0U ] - b._data[ 0U ];
    _data[ 1U ] = a._data[ 1U ] - b._data[ 1U ];
    _data[ 2U ] = a._data[ 2U ] - b._data[ 2U ];
    _data[ 3U ] = a._data[ 3U ] - b._data[ 3U ];
}

[[maybe_unused]] void GXVec4::Multiply ( GXVec4 const &a, float scale ) noexcept
{
    _data[ 0U ] = a._data[ 0U ] * scale;
    _data[ 1U ] = a._data[ 1U ] * scale;
    _data[ 2U ] = a._data[ 2U ] * scale;
    _data[ 3U ] = a._data[ 3U ] * scale;
}

[[maybe_unused]] void GXVec4::Multiply ( GXVec4 const &a, GXVec4 const &b ) noexcept
{
    _data[ 0U ] = a._data[ 0U ] * b._data[ 0U ];
    _data[ 1U ] = a._data[ 1U ] * b._data[ 1U ];
    _data[ 2U ] = a._data[ 2U ] * b._data[ 2U ];
    _data[ 3U ] = a._data[ 3U ] * b._data[ 3U ];
}

[[maybe_unused]] float GXVec4::DotProduct ( GXVec4 const &other ) const noexcept
{
    return _data[ 0U ] * other._data[ 0U ] +
        _data[ 1U ] * other._data[ 1U ] +
        _data[ 2U ] * other._data[ 2U ] +
        _data[ 3U ] * other._data[ 3U ];
}

//----------------------------------------------------------------------------------------------------------------------

[[maybe_unused]] float GXVec6::DotProduct ( GXVec6 const &other ) const noexcept
{
    return _data[ 0U ] * other._data[ 0U ] +
        _data[ 1U ] * other._data[ 1U ] +
        _data[ 2U ] * other._data[ 2U ] +
        _data[ 3U ] * other._data[ 3U ] +
        _data[ 4U ] * other._data[ 4U ] +
        _data[ 5U ] * other._data[ 5U ];
}

[[maybe_unused]] void GXVec6::Sum ( GXVec6 const &a, GXVec6 const &b ) noexcept
{
    _data[ 0U ] = a._data[ 0U ] + b._data[ 0U ];
    _data[ 1U ] = a._data[ 1U ] + b._data[ 1U ];
    _data[ 2U ] = a._data[ 2U ] + b._data[ 2U ];
    _data[ 3U ] = a._data[ 3U ] + b._data[ 3U ];
    _data[ 4U ] = a._data[ 4U ] + b._data[ 4U ];
    _data[ 5U ] = a._data[ 5U ] + b._data[ 5U ];
}

[[maybe_unused]] void GXVec6::Sum ( GXVec6 const &a, float bScale, GXVec6 const &b ) noexcept
{
    _data[ 0U ] = a._data[ 0U ] + bScale * b._data[ 0U ];
    _data[ 1U ] = a._data[ 1U ] + bScale * b._data[ 1U ];
    _data[ 2U ] = a._data[ 2U ] + bScale * b._data[ 2U ];
    _data[ 3U ] = a._data[ 3U ] + bScale * b._data[ 3U ];
    _data[ 4U ] = a._data[ 4U ] + bScale * b._data[ 4U ];
    _data[ 5U ] = a._data[ 5U ] + bScale * b._data[ 5U ];
}

[[maybe_unused]] void GXVec6::Multiply ( GXVec6 const &a, float factor ) noexcept
{
    _data[ 0U ] = a._data[ 0U ] * factor;
    _data[ 1U ] = a._data[ 1U ] * factor;
    _data[ 2U ] = a._data[ 2U ] * factor;
    _data[ 3U ] = a._data[ 3U ] * factor;
    _data[ 4U ] = a._data[ 4U ] * factor;
    _data[ 5U ] = a._data[ 5U ] * factor;
}

//----------------------------------------------------------------------------------------------------------------------

[[maybe_unused]] GXColorRGB::GXColorRGB ( GXColorUNORM color ) noexcept:
    _data
    {
        static_cast<float> ( color._data[ 0U ] ) * GX_MATH_UNORM_FACTOR,
        static_cast<float> ( color._data[ 1U ] ) * GX_MATH_UNORM_FACTOR,
        static_cast<float> ( color._data[ 2U ] ) * GX_MATH_UNORM_FACTOR,
        static_cast<float> ( color._data[ 3U ] ) * GX_MATH_UNORM_FACTOR
    }
{
    // NOTHING
}

[[maybe_unused]] void GXColorRGB::From ( uint8_t red, uint8_t green, uint8_t blue, float alpha ) noexcept
{
    _data[ 0U ] = static_cast<float> ( red ) * GX_MATH_UNORM_FACTOR;
    _data[ 1U ] = static_cast<float> ( green ) * GX_MATH_UNORM_FACTOR;
    _data[ 2U ] = static_cast<float> ( blue ) * GX_MATH_UNORM_FACTOR;
    _data[ 3U ] = alpha;
}

[[maybe_unused]] void GXColorRGB::From ( uint32_t red, uint32_t green, uint32_t blue, float alpha ) noexcept
{
    _data[ 0U ] = static_cast<float> ( red ) * GX_MATH_UNORM_FACTOR;
    _data[ 1U ] = static_cast<float> ( green ) * GX_MATH_UNORM_FACTOR;
    _data[ 2U ] = static_cast<float> ( blue ) * GX_MATH_UNORM_FACTOR;
    _data[ 3U ] = alpha;
}

[[maybe_unused]] GXColorUNORM GXColorRGB::ToColorUNORM () const noexcept
{
    constexpr auto convertFactor = static_cast<float> ( std::numeric_limits<uint8_t>::max () );

    // [2026/03/22] Math round works much closer to original color picker than simple floor.
    return
    {
        static_cast<uint8_t> ( _data[ 0U ] * convertFactor + 0.5F ),
        static_cast<uint8_t> ( _data[ 1U ] * convertFactor + 0.5F ),
        static_cast<uint8_t> ( _data[ 2U ] * convertFactor + 0.5F ),
        static_cast<uint8_t> ( _data[ 3U ] * convertFactor + 0.5F )
    };
}

//----------------------------------------------------------------------------------------------------------------------

[[maybe_unused]] void GXQuat::Normalize () noexcept
{
    float const squaredLength = _data[ 0U ] * _data[ 0U ] +
        _data[ 1U ] * _data[ 1U ] +
        _data[ 2U ] * _data[ 2U ] +
        _data[ 3U ] * _data[ 3U ];

    assert ( squaredLength > GX_MATH_FLOAT_EPSILON );

    Multiply ( *this, 1.0F / std::sqrt ( squaredLength ) );
}

[[maybe_unused]] void GXQuat::Inverse ( GXQuat const &q ) noexcept
{
    float const squaredLength = q._data[ 0U ] * q._data[ 0U ] +
        q._data[ 1U ] * q._data[ 1U ] +
        q._data[ 2U ] * q._data[ 2U ] +
        q._data[ 3U ] * q._data[ 3U ];

    assert ( squaredLength > GX_MATH_FLOAT_EPSILON );

    float const inverseSquaredLength = 1.0F / squaredLength;

    _data[ 0U ] = q._data[ 0U ] * inverseSquaredLength;
    _data[ 1U ] = -q._data[ 1U ] * inverseSquaredLength;
    _data[ 2U ] = -q._data[ 2U ] * inverseSquaredLength;
    _data[ 3U ] = -q._data[ 3U ] * inverseSquaredLength;
}

[[maybe_unused]] void GXQuat::FromAxisAngle ( float x, float y, float z, float angle ) noexcept
{
    float const halfAngle = 0.5F * angle;
    float const sinom = std::sin ( halfAngle );

    _data[ 0U ] = std::cos ( halfAngle );
    _data[ 1U ] = x * sinom;
    _data[ 2U ] = y * sinom;
    _data[ 3U ] = z * sinom;
}

[[maybe_unused]] void GXQuat::Multiply ( GXQuat const &a, GXQuat const &b ) noexcept
{
    _data[ 0U ] = a._data[ 0U ] * b._data[ 0U ] -
        a._data[ 1U ] * b._data[ 1U ] -
        a._data[ 2U ] * b._data[ 2U ] -
        a._data[ 3U ] * b._data[ 3U ];

    _data[ 1U ] = a._data[ 0U ] * b._data[ 1U ] +
        a._data[ 1U ] * b._data[ 0U ] +
        a._data[ 2U ] * b._data[ 3U ] -
        a._data[ 3U ] * b._data[ 2U ];

    _data[ 2U ] = a._data[ 0U ] * b._data[ 2U ] -
        a._data[ 1U ] * b._data[ 3U ] +
        a._data[ 2U ] * b._data[ 0U ] +
        a._data[ 3U ] * b._data[ 1U ];

    _data[ 3U ] = a._data[ 0U ] * b._data[ 3U ] +
        a._data[ 1U ] * b._data[ 2U ] -
        a._data[ 2U ] * b._data[ 1U ] +
        a._data[ 3U ] * b._data[ 0U ];
}

[[maybe_unused]] void GXQuat::Multiply ( GXQuat const &q, float scale ) noexcept
{
    _data[ 0U ] = q._data[ 0U ] * scale;
    _data[ 1U ] = q._data[ 1U ] * scale;
    _data[ 2U ] = q._data[ 2U ] * scale;
    _data[ 3U ] = q._data[ 3U ] * scale;
}

[[maybe_unused]] void GXQuat::Sum ( GXQuat const &a, GXQuat const &b ) noexcept
{
    _data[ 0U ] = a._data[ 0U ] + b._data[ 0U ];
    _data[ 1U ] = a._data[ 1U ] + b._data[ 1U ];
    _data[ 2U ] = a._data[ 2U ] + b._data[ 2U ];
    _data[ 3U ] = a._data[ 3U ] + b._data[ 3U ];
}

[[maybe_unused]] void GXQuat::Subtract ( GXQuat const &a, GXQuat const &b ) noexcept
{
    _data[ 0U ] = a._data[ 0U ] - b._data[ 0U ];
    _data[ 1U ] = a._data[ 1U ] - b._data[ 1U ];
    _data[ 2U ] = a._data[ 2U ] - b._data[ 2U ];
    _data[ 3U ] = a._data[ 3U ] - b._data[ 3U ];
}

[[maybe_unused]] void GXQuat::SphericalLinearInterpolation ( GXQuat const &start,
    GXQuat const &finish,
    float interpolationFactor
) noexcept
{
    float cosom = start._data[ 0UZ ] * finish._data[ 0UZ ] +
        start._data[ 1UZ ] * finish._data[ 1UZ ] +
        start._data[ 2UZ ] * finish._data[ 2UZ ] +
        start._data[ 3UZ ] * finish._data[ 3UZ ];

    float const *d = finish._data;
    GXQuat const casesQuat[] = { finish, GXQuat ( -d[ 0UZ ], -d[ 1UZ ], -d[ 2UZ ], -d[ 3UZ ] ) };
    float const casesCosom[] = { cosom, -cosom };

    auto const idx = static_cast<size_t> ( cosom < 0.0F );
    GXQuat const temp ( casesQuat[ idx ] );
    cosom = casesCosom[ idx ];

    float scale0 = 1.0F - interpolationFactor;
    float scale1 = interpolationFactor;

    if ( 1.0F - cosom > GX_MATH_FLOAT_EPSILON ) [[likely]]
    {
        float const omega = std::acos ( cosom );
        float const sinom = 1.0F / std::sin ( omega );
        scale0 = sinom * std::sin ( omega * scale0 );
        scale1 = sinom * std::sin ( omega * interpolationFactor );
    }

    _data[ 0UZ ] = start._data[ 0UZ ] * scale0 + temp._data[ 0UZ ] * scale1;
    _data[ 1UZ ] = start._data[ 1UZ ] * scale0 + temp._data[ 1UZ ] * scale1;
    _data[ 2UZ ] = start._data[ 2UZ ] * scale0 + temp._data[ 2UZ ] * scale1;
    _data[ 3UZ ] = start._data[ 3UZ ] * scale0 + temp._data[ 3UZ ] * scale1;
}

[[maybe_unused]] void GXQuat::TransformFast ( GXVec3 &out, GXVec3 const &v ) const noexcept
{
    float const rr = _data[ 0U ] * _data[ 0U ];
    float const ra2 = _data[ 0U ] * _data[ 1U ] * 2.0F;
    float const rb2 = _data[ 0U ] * _data[ 2U ] * 2.0F;
    float const rc2 = _data[ 0U ] * _data[ 3U ] * 2.0F;

    float const aa = _data[ 1U ] * _data[ 1U ];
    float const ab2 = _data[ 1U ] * _data[ 2U ] * 2.0F;
    float const ac2 = _data[ 1U ] * _data[ 3U ] * 2.0F;

    float const bb = _data[ 2U ] * _data[ 2U ];
    float const bc2 = _data[ 2U ] * _data[ 3U ] * 2.0F;

    float const cc = _data[ 3U ] * _data[ 3U ];

    out._data[ 0U ] = v._data[ 0U ] * ( rr + aa - bb - cc ) +
        v._data[ 1U ] * ( ab2 - rc2 ) +
        v._data[ 2U ] * ( rb2 + ac2 );

    out._data[ 1U ] = v._data[ 0U ] * ( rc2 + ab2 ) +
        v._data[ 1U ] * ( rr - aa + bb - cc ) +
        v._data[ 2U ] * ( bc2 - ra2 );

    out._data[ 2U ] = v._data[ 0U ] * ( ac2 - rb2 ) +
        v._data[ 1U ] * ( ra2 + bc2 ) +
        v._data[ 2U ] * ( rr - aa - bb + cc );
}

//----------------------------------------------------------------------------------------------------------------------

[[maybe_unused]] void GXMat3::Multiply ( GXMat3 const &a, GXMat3 const &b ) noexcept
{
    auto const &aData = a._data;
    auto const &bData = b._data;
    auto &result = _data;

    result[ 0U ][ 0U ] = aData[ 0U ][ 0U ] * bData[ 0U ][ 0U ] +
        aData[ 0U ][ 1U ] * bData[ 1U ][ 0U ] +
        aData[ 0U ][ 2U ] * bData[ 2U ][ 0U ];

    result[ 0U ][ 1U ] = aData[ 0U ][ 0U ] * bData[ 0U ][ 1U ] +
        aData[ 0U ][ 1U ] * bData[ 1U ][ 1U ] +
        aData[ 0U ][ 2U ] * bData[ 2U ][ 1U ];

    result[ 0U ][ 2U ] = aData[ 0U ][ 0U ] * bData[ 0U ][ 2U ] +
        aData[ 0U ][ 1U ] * bData[ 1U ][ 2U ] +
        aData[ 0U ][ 2U ] * bData[ 2U ][ 2U ];

    result[ 1U ][ 0U ] = aData[ 1U ][ 0U ] * bData[ 0U ][ 0U ] +
        aData[ 1U ][ 1U ] * bData[ 1U ][ 0U ] +
        aData[ 1U ][ 2U ] * bData[ 2U ][ 0U ];

    result[ 1U ][ 1U ] = aData[ 1U ][ 0U ] * bData[ 0U ][ 1U ] +
        aData[ 1U ][ 1U ] * bData[ 1U ][ 1U ] +
        aData[ 1U ][ 2U ] * bData[ 2U ][ 1U ];

    result[ 1U ][ 2U ] = aData[ 1U ][ 0U ] * bData[ 0U ][ 2U ] +
        aData[ 1U ][ 1U ] * bData[ 1U ][ 2U ] +
        aData[ 1U ][ 2U ] * bData[ 2U ][ 2U ];

    result[ 2U ][ 0U ] = aData[ 2U ][ 0U ] * bData[ 0U ][ 0U ] +
        aData[ 2U ][ 1U ] * bData[ 1U ][ 0U ] +
        aData[ 2U ][ 2U ] * bData[ 2U ][ 0U ];

    result[ 2U ][ 1U ] = aData[ 2U ][ 0U ] * bData[ 0U ][ 1U ] +
        aData[ 2U ][ 1U ] * bData[ 1U ][ 1U ] +
        aData[ 2U ][ 2U ] * bData[ 2U ][ 1U ];

    result[ 2U ][ 2U ] = aData[ 2U ][ 0U ] * bData[ 0U ][ 2U ] +
        aData[ 2U ][ 1U ] * bData[ 1U ][ 2U ] +
        aData[ 2U ][ 2U ] * bData[ 2U ][ 2U ];
}

[[maybe_unused]] void GXMat3::MultiplyVectorMatrix ( GXVec3 &out, GXVec3 const &v ) const noexcept
{
    auto const &m = _data;
    auto const &vData = v._data;
    out._data[ 0U ] = vData[ 0U ] * m[ 0U ][ 0U ] + vData[ 1U ] * m[ 1U ][ 0U ] + vData[ 2U ] * m[ 2U ][ 0U ];
    out._data[ 1U ] = vData[ 0U ] * m[ 0U ][ 1U ] + vData[ 1U ] * m[ 1U ][ 1U ] + vData[ 2U ] * m[ 2U ][ 1U ];
    out._data[ 2U ] = vData[ 0U ] * m[ 0U ][ 2U ] + vData[ 1U ] * m[ 1U ][ 2U ] + vData[ 2U ] * m[ 2U ][ 2U ];
}

[[maybe_unused]] void GXMat3::MultiplyMatrixVector ( GXVec3 &out, GXVec3 const &v ) const noexcept
{
    auto const &m = _data;
    auto const &vData = v._data;
    out._data[ 0U ] = m[ 0U ][ 0U ] * vData[ 0U ] + m[ 0U ][ 1U ] * vData[ 1U ] + m[ 0U ][ 2U ] * vData[ 2U ];
    out._data[ 1U ] = m[ 1U ][ 0U ] * vData[ 0U ] + m[ 1U ][ 1U ] * vData[ 1U ] + m[ 1U ][ 2U ] * vData[ 2U ];
    out._data[ 2U ] = m[ 2U ][ 0U ] * vData[ 0U ] + m[ 2U ][ 1U ] * vData[ 1U ] + m[ 2U ][ 2U ] * vData[ 2U ];
}

//----------------------------------------------------------------------------------------------------------------------

[[maybe_unused]] void GXMat4::Inverse ( GXMat4 const &sourceMatrix ) noexcept
{
    auto const &m = sourceMatrix._data;

    // 2x2 sub-determinants required to calculate 4x4 determinant
    float const det2_01_01 = m[ 0U ][ 0U ] * m[ 1U ][ 1U ] - m[ 1U ][ 0U ] * m[ 0U ][ 1U ];
    float const det2_01_02 = m[ 0U ][ 0U ] * m[ 2U ][ 1U ] - m[ 2U ][ 0U ] * m[ 0U ][ 1U ];
    float const det2_01_03 = m[ 0U ][ 0U ] * m[ 3U ][ 1U ] - m[ 3U ][ 0U ] * m[ 0U ][ 1U ];
    float const det2_01_12 = m[ 1U ][ 0U ] * m[ 2U ][ 1U ] - m[ 2U ][ 0U ] * m[ 1U ][ 1U ];
    float const det2_01_13 = m[ 1U ][ 0U ] * m[ 3U ][ 1U ] - m[ 3U ][ 0U ] * m[ 1U ][ 1U ];
    float const det2_01_23 = m[ 2U ][ 0U ] * m[ 3U ][ 1U ] - m[ 3U ][ 0U ] * m[ 2U ][ 1U ];

    // 3x3 sub-determinants required to calculate 4x4 determinant
    float const det3_201_012 = m[ 0U ][ 2U ] * det2_01_12 - m[ 1U ][ 2U ] * det2_01_02 + m[ 2U ][ 2U ] * det2_01_01;
    float const det3_201_013 = m[ 0U ][ 2U ] * det2_01_13 - m[ 1U ][ 2U ] * det2_01_03 + m[ 3U ][ 2U ] * det2_01_01;
    float const det3_201_023 = m[ 0U ][ 2U ] * det2_01_23 - m[ 2U ][ 2U ] * det2_01_03 + m[ 3U ][ 2U ] * det2_01_02;
    float const det3_201_123 = m[ 1U ][ 2U ] * det2_01_23 - m[ 2U ][ 2U ] * det2_01_13 + m[ 3U ][ 2U ] * det2_01_12;

    float const inverseDeterminant = 1.0F / (
        -det3_201_123 * m[ 0U ][ 3U ] +
        det3_201_023 * m[ 1U ][ 3U ] -
        det3_201_013 * m[ 2U ][ 3U ] +
        det3_201_012 * m[ 3U ][ 3U ]
    );

    // remaining 2x2 sub-determinants
    float const det2_03_01 = m[ 0U ][ 0U ] * m[ 1U ][ 3U ] - m[ 1U ][ 0U ] * m[ 0U ][ 3U ];
    float const det2_03_02 = m[ 0U ][ 0U ] * m[ 2U ][ 3U ] - m[ 2U ][ 0U ] * m[ 0U ][ 3U ];
    float const det2_03_03 = m[ 0U ][ 0U ] * m[ 3U ][ 3U ] - m[ 3U ][ 0U ] * m[ 0U ][ 3U ];
    float const det2_03_12 = m[ 1U ][ 0U ] * m[ 2U ][ 3U ] - m[ 2U ][ 0U ] * m[ 1U ][ 3U ];
    float const det2_03_13 = m[ 1U ][ 0U ] * m[ 3U ][ 3U ] - m[ 3U ][ 0U ] * m[ 1U ][ 3U ];
    float const det2_03_23 = m[ 2U ][ 0U ] * m[ 3U ][ 3U ] - m[ 3U ][ 0U ] * m[ 2U ][ 3U ];

    float const det2_13_01 = m[ 0U ][ 1U ] * m[ 1U ][ 3U ] - m[ 1U ][ 1U ] * m[ 0U ][ 3U ];
    float const det2_13_02 = m[ 0U ][ 1U ] * m[ 2U ][ 3U ] - m[ 2U ][ 1U ] * m[ 0U ][ 3U ];
    float const det2_13_03 = m[ 0U ][ 1U ] * m[ 3U ][ 3U ] - m[ 3U ][ 1U ] * m[ 0U ][ 3U ];
    float const det2_13_12 = m[ 1U ][ 1U ] * m[ 2U ][ 3U ] - m[ 2U ][ 1U ] * m[ 1U ][ 3U ];
    float const det2_13_13 = m[ 1U ][ 1U ] * m[ 3U ][ 3U ] - m[ 3U ][ 1U ] * m[ 1U ][ 3U ];
    float const det2_13_23 = m[ 2U ][ 1U ] * m[ 3U ][ 3U ] - m[ 3U ][ 1U ] * m[ 2U ][ 3U ];

    // remaining 3x3 sub-determinants
    float const det3_203_012 = m[ 0U ][ 2U ] * det2_03_12 - m[ 1U ][ 2U ] * det2_03_02 + m[ 2U ][ 2U ] * det2_03_01;
    float const det3_203_013 = m[ 0U ][ 2U ] * det2_03_13 - m[ 1U ][ 2U ] * det2_03_03 + m[ 3U ][ 2U ] * det2_03_01;
    float const det3_203_023 = m[ 0U ][ 2U ] * det2_03_23 - m[ 2U ][ 2U ] * det2_03_03 + m[ 3U ][ 2U ] * det2_03_02;
    float const det3_203_123 = m[ 1U ][ 2U ] * det2_03_23 - m[ 2U ][ 2U ] * det2_03_13 + m[ 3U ][ 2U ] * det2_03_12;

    float const det3_213_012 = m[ 0U ][ 2U ] * det2_13_12 - m[ 1U ][ 2U ] * det2_13_02 + m[ 2U ][ 2U ] * det2_13_01;
    float const det3_213_013 = m[ 0U ][ 2U ] * det2_13_13 - m[ 1U ][ 2U ] * det2_13_03 + m[ 3U ][ 2U ] * det2_13_01;
    float const det3_213_023 = m[ 0U ][ 2U ] * det2_13_23 - m[ 2U ][ 2U ] * det2_13_03 + m[ 3U ][ 2U ] * det2_13_02;
    float const det3_213_123 = m[ 1U ][ 2U ] * det2_13_23 - m[ 2U ][ 2U ] * det2_13_13 + m[ 3U ][ 2U ] * det2_13_12;

    float const det3_301_012 = m[ 0U ][ 3U ] * det2_01_12 - m[ 1U ][ 3U ] * det2_01_02 + m[ 2U ][ 3U ] * det2_01_01;
    float const det3_301_013 = m[ 0U ][ 3U ] * det2_01_13 - m[ 1U ][ 3U ] * det2_01_03 + m[ 3U ][ 3U ] * det2_01_01;
    float const det3_301_023 = m[ 0U ][ 3U ] * det2_01_23 - m[ 2U ][ 3U ] * det2_01_03 + m[ 3U ][ 3U ] * det2_01_02;
    float const det3_301_123 = m[ 1U ][ 3U ] * det2_01_23 - m[ 2U ][ 3U ] * det2_01_13 + m[ 3U ][ 3U ] * det2_01_12;

    auto &result = _data;
    result[ 0U ][ 0U ] = -det3_213_123 * inverseDeterminant;
    result[ 0U ][ 1U ] = det3_213_023 * inverseDeterminant;
    result[ 0U ][ 2U ] = -det3_213_013 * inverseDeterminant;
    result[ 0U ][ 3U ] = det3_213_012 * inverseDeterminant;

    result[ 1U ][ 0U ] = det3_203_123 * inverseDeterminant;
    result[ 1U ][ 1U ] = -det3_203_023 * inverseDeterminant;
    result[ 1U ][ 2U ] = det3_203_013 * inverseDeterminant;
    result[ 1U ][ 3U ] = -det3_203_012 * inverseDeterminant;

    result[ 2U ][ 0U ] = det3_301_123 * inverseDeterminant;
    result[ 2U ][ 1U ] = -det3_301_023 * inverseDeterminant;
    result[ 2U ][ 2U ] = det3_301_013 * inverseDeterminant;
    result[ 2U ][ 3U ] = -det3_301_012 * inverseDeterminant;

    result[ 3U ][ 0U ] = -det3_201_123 * inverseDeterminant;
    result[ 3U ][ 1U ] = det3_201_023 * inverseDeterminant;
    result[ 3U ][ 2U ] = -det3_201_013 * inverseDeterminant;
    result[ 3U ][ 3U ] = det3_201_012 * inverseDeterminant;
}

[[maybe_unused]] void GXMat4::Multiply ( GXMat4 const &a, GXMat4 const &b ) noexcept
{
    auto const &aData = a._data;
    auto const &bData = b._data;
    auto &result = _data;

    result[ 0U ][ 0U ] = aData[ 0U ][ 0U ] * bData[ 0U ][ 0U ] +
        aData[ 0U ][ 1U ] * bData[ 1U ][ 0U ] +
        aData[ 0U ][ 2U ] * bData[ 2U ][ 0U ] +
        aData[ 0U ][ 3U ] * bData[ 3U ][ 0U ];

    result[ 0U ][ 1U ] = aData[ 0U ][ 0U ] * bData[ 0U ][ 1U ] +
        aData[ 0U ][ 1U ] * bData[ 1U ][ 1U ] +
        aData[ 0U ][ 2U ] * bData[ 2U ][ 1U ] +
        aData[ 0U ][ 3U ] * bData[ 3U ][ 1U ];

    result[ 0U ][ 2U ] = aData[ 0U ][ 0U ] * bData[ 0U ][ 2U ] +
        aData[ 0U ][ 1U ] * bData[ 1U ][ 2U ] +
        aData[ 0U ][ 2U ] * bData[ 2U ][ 2U ] +
        aData[ 0U ][ 3U ] * bData[ 3U ][ 2U ];

    result[ 0U ][ 3U ] = aData[ 0U ][ 0U ] * bData[ 0U ][ 3U ] +
        aData[ 0U ][ 1U ] * bData[ 1U ][ 3U ] +
        aData[ 0U ][ 2U ] * bData[ 2U ][ 3U ] +
        aData[ 0U ][ 3U ] * bData[ 3U ][ 3U ];

    result[ 1U ][ 0U ] = aData[ 1U ][ 0U ] * bData[ 0U ][ 0U ] +
        aData[ 1U ][ 1U ] * bData[ 1U ][ 0U ] +
        aData[ 1U ][ 2U ] * bData[ 2U ][ 0U ] +
        aData[ 1U ][ 3U ] * bData[ 3U ][ 0U ];

    result[ 1U ][ 1U ] = aData[ 1U ][ 0U ] * bData[ 0U ][ 1U ] +
        aData[ 1U ][ 1U ] * bData[ 1U ][ 1U ] +
        aData[ 1U ][ 2U ] * bData[ 2U ][ 1U ] +
        aData[ 1U ][ 3U ] * bData[ 3U ][ 1U ];

    result[ 1U ][ 2U ] = aData[ 1U ][ 0U ] * bData[ 0U ][ 2U ] +
        aData[ 1U ][ 1U ] * bData[ 1U ][ 2U ] +
        aData[ 1U ][ 2U ] * bData[ 2U ][ 2U ] +
        aData[ 1U ][ 3U ] * bData[ 3U ][ 2U ];

    result[ 1U ][ 3U ] = aData[ 1U ][ 0U ] * bData[ 0U ][ 3U ] +
        aData[ 1U ][ 1U ] * bData[ 1U ][ 3U ] +
        aData[ 1U ][ 2U ] * bData[ 2U ][ 3U ] +
        aData[ 1U ][ 3U ] * bData[ 3U ][ 3U ];

    result[ 2U ][ 0U ] = aData[ 2U ][ 0U ] * bData[ 0U ][ 0U ] +
        aData[ 2U ][ 1U ] * bData[ 1U ][ 0U ] +
        aData[ 2U ][ 2U ] * bData[ 2U ][ 0U ] +
        aData[ 2U ][ 3U ] * bData[ 3U ][ 0U ];

    result[ 2U ][ 1U ] = aData[ 2U ][ 0U ] * bData[ 0U ][ 1U ] +
        aData[ 2U ][ 1U ] * bData[ 1U ][ 1U ] +
        aData[ 2U ][ 2U ] * bData[ 2U ][ 1U ] +
        aData[ 2U ][ 3U ] * bData[ 3U ][ 1U ];

    result[ 2U ][ 2U ] = aData[ 2U ][ 0U ] * bData[ 0U ][ 2U ] +
        aData[ 2U ][ 1U ] * bData[ 1U ][ 2U ] +
        aData[ 2U ][ 2U ] * bData[ 2U ][ 2U ] +
        aData[ 2U ][ 3U ] * bData[ 3U ][ 2U ];

    result[ 2U ][ 3U ] = aData[ 2U ][ 0U ] * bData[ 0U ][ 3U ] +
        aData[ 2U ][ 1U ] * bData[ 1U ][ 3U ] +
        aData[ 2U ][ 2U ] * bData[ 2U ][ 3U ] +
        aData[ 2U ][ 3U ] * bData[ 3U ][ 3U ];

    result[ 3U ][ 0U ] = aData[ 3U ][ 0U ] * bData[ 0U ][ 0U ] +
        aData[ 3U ][ 1U ] * bData[ 1U ][ 0U ] +
        aData[ 3U ][ 2U ] * bData[ 2U ][ 0U ] +
        aData[ 3U ][ 3U ] * bData[ 3U ][ 0U ];

    result[ 3U ][ 1U ] = aData[ 3U ][ 0U ] * bData[ 0U ][ 1U ] +
        aData[ 3U ][ 1U ] * bData[ 1U ][ 1U ] +
        aData[ 3U ][ 2U ] * bData[ 2U ][ 1U ] +
        aData[ 3U ][ 3U ] * bData[ 3U ][ 1U ];

    result[ 3U ][ 2U ] = aData[ 3U ][ 0U ] * bData[ 0U ][ 2U ] +
        aData[ 3U ][ 1U ] * bData[ 1U ][ 2U ] +
        aData[ 3U ][ 2U ] * bData[ 2U ][ 2U ] +
        aData[ 3U ][ 3U ] * bData[ 3U ][ 2U ];

    result[ 3U ][ 3U ] = aData[ 3U ][ 0U ] * bData[ 0U ][ 3U ] +
        aData[ 3U ][ 1U ] * bData[ 1U ][ 3U ] +
        aData[ 3U ][ 2U ] * bData[ 2U ][ 3U ] +
        aData[ 3U ][ 3U ] * bData[ 3U ][ 3U ];
}

[[maybe_unused]] void GXMat4::MultiplyVectorMatrix ( GXVec4 &out, GXVec4 const &v ) const noexcept
{
    auto const &m = _data;
    auto const &vData = v._data;

    out._data[ 0U ] = vData[ 0U ] * m[ 0U ][ 0U ] +
        vData[ 1U ] * m[ 1U ][ 0U ] +
        vData[ 2U ] * m[ 2U ][ 0U ] +
        vData[ 3U ] * m[ 3U ][ 0U ];

    out._data[ 1U ] = vData[ 0U ] * m[ 0U ][ 1U ] +
        vData[ 1U ] * m[ 1U ][ 1U ] +
        vData[ 2U ] * m[ 2U ][ 1U ] +
        vData[ 3U ] * m[ 3U ][ 1U ];

    out._data[ 2U ] = vData[ 0U ] * m[ 0U ][ 2U ] +
        vData[ 1U ] * m[ 1U ][ 2U ] +
        vData[ 2U ] * m[ 2U ][ 2U ] +
        vData[ 3U ] * m[ 3U ][ 2U ];

    out._data[ 3U ] = vData[ 0U ] * m[ 0U ][ 3U ] +
        vData[ 1U ] * m[ 1U ][ 3U ] +
        vData[ 2U ] * m[ 2U ][ 3U ] +
        vData[ 3U ] * m[ 3U ][ 3U ];
}

[[maybe_unused]] void GXMat4::MultiplyMatrixVector ( GXVec4 &out, GXVec4 const &v ) const noexcept
{
    auto const &m = _data;
    auto const &vData = v._data;

    out._data[ 0U ] = m[ 0U ][ 0U ] * vData[ 0U ] +
        m[ 0U ][ 1U ] * vData[ 1U ] +
        m[ 0U ][ 2U ] * vData[ 2U ] +
        m[ 0U ][ 3U ] * vData[ 3U ];

    out._data[ 1U ] = m[ 1U ][ 0U ] * vData[ 0U ] +
        m[ 1U ][ 1U ] * vData[ 1U ] +
        m[ 1U ][ 2U ] * vData[ 2U ] +
        m[ 1U ][ 3U ] * vData[ 3U ];

    out._data[ 2U ] = m[ 2U ][ 0U ] * vData[ 0U ] +
        m[ 2U ][ 1U ] * vData[ 1U ] +
        m[ 2U ][ 2U ] * vData[ 2U ] +
        m[ 2U ][ 3U ] * vData[ 3U ];

    out._data[ 3U ] = m[ 3U ][ 0U ] * vData[ 0U ] +
        m[ 3U ][ 1U ] * vData[ 1U ] +
        m[ 3U ][ 2U ] * vData[ 2U ] +
        m[ 3U ][ 3U ] * vData[ 3U ];
}

[[maybe_unused]] void GXMat4::MultiplyAsNormal ( GXVec3 &out, GXVec3 const &v ) const noexcept
{
    auto const &m = _data;
    auto const &vData = v._data;
    out._data[ 0U ] = vData[ 0U ] * m[ 0U ][ 0U ] + vData[ 1U ] * m[ 1U ][ 0U ] + vData[ 2U ] * m[ 2U ][ 0U ];
    out._data[ 1U ] = vData[ 0U ] * m[ 0U ][ 1U ] + vData[ 1U ] * m[ 1U ][ 1U ] + vData[ 2U ] * m[ 2U ][ 1U ];
    out._data[ 2U ] = vData[ 0U ] * m[ 0U ][ 2U ] + vData[ 1U ] * m[ 1U ][ 2U ] + vData[ 2U ] * m[ 2U ][ 2U ];
}

[[maybe_unused]] void GXMat4::MultiplyAsPoint ( GXVec3 &out, GXVec3 const &v ) const noexcept
{
    auto const &m = _data;
    auto const &vData = v._data;

    out._data[ 0UZ ] = vData[ 0UZ ] * m[ 0UZ ][ 0UZ ] +
        vData[ 1UZ ] * m[ 1UZ ][ 0UZ ] +
        vData[ 2UZ ] * m[ 2UZ ][ 0UZ ] +
        m[ 3UZ ][ 0UZ ];

    out._data[ 1UZ ] = vData[ 0UZ ] * m[ 0UZ ][ 1UZ ] +
        vData[ 1UZ ] * m[ 1UZ ][ 1UZ ] +
        vData[ 2UZ ] * m[ 2UZ ][ 1UZ ] +
        m[ 3UZ ][ 1UZ ];

    out._data[ 2UZ ] = vData[ 0UZ ] * m[ 0UZ ][ 2UZ ] +
        vData[ 1UZ ] * m[ 1UZ ][ 2UZ ] +
        vData[ 2UZ ] * m[ 2UZ ][ 2UZ ] +
        m[ 3UZ ][ 2UZ ];
}

//----------------------------------------------------------------------------------------------------------------------

[[maybe_unused]] bool GXAABB::IsOverlapped ( GXAABB const &other ) const noexcept
{
    float const *minBounds = _min._data;
    float const *maxBounds = _max._data;

    float const *otherMinBounds = other._min._data;
    float const *otherMaxBounds = other._max._data;

    // Branchless optimization.
    return ( minBounds[ 0UZ ] <= otherMaxBounds[ 0UZ ] ) &
        ( minBounds[ 1UZ ] <= otherMaxBounds[ 1UZ ] ) &
        ( minBounds[ 2UZ ] <= otherMaxBounds[ 2UZ ] ) &
        ( otherMinBounds[ 0UZ ] <= maxBounds[ 0UZ ] ) &
        ( otherMinBounds[ 1UZ ] <= maxBounds[ 1UZ ] ) &
        ( otherMinBounds[ 2UZ ] <= maxBounds[ 2UZ ] );
}

[[maybe_unused]] bool GXAABB::IsOverlapped ( GXVec3 const &point ) const noexcept
{
    return IsOverlapped ( point._data[ 0UZ ], point._data[ 1UZ ], point._data[ 2UZ ] );
}

[[maybe_unused]] bool GXAABB::IsOverlapped ( float x, float y, float z ) const noexcept
{
    float const *minBounds = _min._data;
    float const *maxBounds = _max._data;

    // Branchless optimization.
    return ( minBounds[ 0UZ ] <= x ) &
        ( minBounds[ 1UZ ] <= y ) &
        ( minBounds[ 2UZ ] <= z ) &
        ( x <= maxBounds[ 0UZ ] ) &
        ( y <= maxBounds[ 1UZ ] ) &
        ( z <= maxBounds[ 2UZ ] );
}
