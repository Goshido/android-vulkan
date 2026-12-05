// version 1.112

#include <precompiled_headers.hpp>
#include <GXCommon/GXMath.hpp>


namespace {

constexpr float HSVA_FACTOR = 1.66666667e-2F;
constexpr float HSVA_TO_RGBA_FLOAT = 1.0e-2F;
constexpr float RGBA_TO_UBYTE_FACTOR = 255.0F;

constexpr uint8_t SOLUTION_ALPHA = UINT8_C ( 0 );
constexpr uint8_t SOLUTION_BETTA = UINT8_C ( 1 );
constexpr uint8_t SOLUTION_GAMMA = UINT8_C ( 2 );
constexpr uint8_t SOLUTION_YOTTA = UINT8_C ( 3 );

} // end of anonymous namespace

//----------------------------------------------------------------------------------------------------------------------

GXVec2 const GXVec2::ZERO ( 0.0F, 0.0F );

[[maybe_unused]] void GXVec2::SetX ( float x ) noexcept
{
    _data[ 0UZ ] = x;
}

[[maybe_unused]] float GXVec2::GetX () const noexcept
{
    return _data[ 0UZ ];
}

[[maybe_unused]] void GXVec2::SetY ( float y ) noexcept
{
    _data[ 1UZ ] = y;
}

[[maybe_unused]] float GXVec2::GetY () const noexcept
{
    return _data[ 1UZ ];
}

[[maybe_unused]] void GXVec2::Init ( float x, float y ) noexcept
{
    auto &d = _data;
    d[ 0UZ ] = x;
    d[ 1UZ ] = y;
}

[[maybe_unused]] void GXVec2::Normalize () noexcept
{
    Multiply ( *this, 1.0F / Length () );
}

[[maybe_unused]] void GXVec2::CalculateNormal ( GXVec2 const &a, GXVec2 const &b ) noexcept
{
    CalculateNormalFast ( a, b );
    Normalize ();
}

[[maybe_unused]] float GXVec2::Length () const noexcept
{
    return std::sqrt ( SquaredLength () );
}

[[maybe_unused]] float GXVec2::SquaredLength () const noexcept
{
    return DotProduct ( *this );
}

[[maybe_unused]] bool GXVec2::IsEqual ( GXVec2 const &other ) const noexcept
{
    auto const &d = _data;
    auto const &otherData = other._data;
    return ( d[ 0UZ ] == otherData[ 0UZ ] ) & ( d[ 1UZ ] == otherData[ 1UZ ] );
}

//----------------------------------------------------------------------------------------------------------------------

[[maybe_unused]] eGXLineRelationship GXLineIntersection2D ( GXVec2 &intersectionPoint,
    const GXVec2 &a0,
    const GXVec2 &a1,
    const GXVec2 &b0,
    const GXVec2 &b1
) noexcept
{
    GXVec2 alpha {};
    alpha.Subtract ( a1, a0 );

    GXVec2 betta {};
    betta.Subtract ( b1, b0 );

    GXVec2 const yotta ( -alpha.GetY (), alpha.GetX () );
    float const omega = yotta.DotProduct ( betta );

    if ( omega == 0.0F )
    {
        GXVec2 const gamma ( a0.IsEqual ( b0 ) ? b1 : b0 );

        GXVec2 zetta {};
        zetta.Subtract ( gamma, a0 );
        zetta.Normalize ();

        alpha.Normalize ();

        float const eta = alpha.DotProduct ( zetta );

        if ( eta == 1.0F || eta == -1.0F )
        {
            intersectionPoint = a0;
            return eGXLineRelationship::Overlap;
        }

        intersectionPoint.Init ( std::numeric_limits<float>::max (), std::numeric_limits<float>::max () );
        return eGXLineRelationship::NoIntersection;
    }

    GXVec2 phi {};
    phi.Subtract ( a0, b0 );

    intersectionPoint.Sum ( b0, phi.DotProduct ( yotta ) / omega, betta );
    return eGXLineRelationship::Intersection;
}

//----------------------------------------------------------------------------------------------------------------------

GXVec3 const GXVec3::ONE ( 1.0F, 1.0F, 1.0F );
GXVec3 const GXVec3::ZERO ( 0.0F, 0.0F, 0.0F );
GXVec3 const GXVec3::RIGHT ( 1.0F, 0.0F, 0.0F );
GXVec3 const GXVec3::UP ( 0.0F, 1.0F, 0.0F );
GXVec3 const GXVec3::FORWARD ( 0.0F, 0.0F, 1.0F );

[[maybe_unused]] void GXVec3::SetX ( float x ) noexcept
{
    _data[ 0UZ ] = x;
}

[[maybe_unused]] float GXVec3::GetX () const noexcept
{
    return _data[ 0UZ ];
}

[[maybe_unused]] void GXVec3::SetY ( float y ) noexcept
{
    _data[ 1UZ ] = y;
}

[[maybe_unused]] float GXVec3::GetY () const noexcept
{
    return _data[ 1UZ ];
}

[[maybe_unused]] void GXVec3::SetZ ( float z ) noexcept
{
    _data[ 2UZ ] = z;
}

[[maybe_unused]] float GXVec3::GetZ () const noexcept
{
    return _data[ 2UZ ];
}

[[maybe_unused]] void GXVec3::Init ( float x, float y, float z ) noexcept
{
    auto &d = _data;
    d[ 0UZ ] = x;
    d[ 1UZ ] = y;
    d[ 2UZ ] = z;
}

[[maybe_unused]] void GXVec3::Normalize () noexcept
{
    Multiply ( *this, 1.0F / Length () );
}

[[maybe_unused]] float GXVec3::Length () const noexcept
{
    return std::sqrt ( DotProduct ( *this ) );
}

[[maybe_unused]] float GXVec3::SquaredLength () const noexcept
{
    return DotProduct ( *this );
}

[[maybe_unused]] float GXVec3::Distance ( GXVec3 const &other ) const noexcept
{
    GXVec3 difference {};
    difference.Subtract ( *this, other );
    return difference.Length ();
}

[[maybe_unused]] float GXVec3::SquaredDistance ( GXVec3 const &other ) const noexcept
{
    GXVec3 difference {};
    difference.Subtract ( *this, other );
    return difference.SquaredLength ();
}


[[maybe_unused]] void GXVec3::Project ( GXVec3 const &vector, GXVec3 const &axis ) noexcept
{
    GXVec3 normalVector ( vector );
    normalVector.Normalize ();
    Multiply ( axis, vector.Length () * axis.DotProduct ( normalVector ) );
}

[[maybe_unused]] bool GXVec3::IsEqual ( GXVec3 const &other ) noexcept
{
    auto const &d = _data;
    auto const &otherData = other._data;
    return ( d[ 0UZ ] == otherData[ 0UZ ] ) & ( d[ 1UZ ] == otherData[ 1UZ ] ) & ( d[ 2UZ ] == otherData[ 2UZ ] );
}

[[maybe_unused]] void GXVec3::MakeOrthonormalBasis ( GXVec3 &baseX, GXVec3 &adjustedY, GXVec3 &adjustedZ ) noexcept
{
    adjustedZ.CrossProduct ( baseX, adjustedY );

    if ( adjustedZ.SquaredLength () == 0.0F )
    {
        assert ( !"GXVec3::MakeOrthonormalBasis - Unexpected value." );
        return;
    }

    adjustedY.CrossProduct ( adjustedZ, baseX );

    baseX.Normalize ();
    adjustedY.Normalize ();
    adjustedZ.Normalize ();
}

//----------------------------------------------------------------------------------------------------------------------

[[maybe_unused]] bool GXRayTriangleIntersection3D ( float &outT,
    GXVec3 const &origin,
    GXVec3 const &direction,
    float length,
    GXVec3 const &a,
    GXVec3 const &b,
    GXVec3 const &c
) noexcept
{
    // Implementation https://graphics.stanford.edu/courses/cs348b-98/gg/intersect.html

    GXPlane plane {};
    plane.From ( a, b, c );
    GXVec3 const normal ( plane._a, plane._b, plane._c );

    float const t = ( plane._d + normal.DotProduct ( origin ) ) / ( -normal.DotProduct ( direction ) );

    if ( t < 0.0F )
        return false;

    if ( t > length )
        return false;

    GXVec3 const triangle[ 3UZ ] = { a, b, c };

    GXVec3 point {};
    point.Sum ( origin, t, direction );

    uint8_t selector;

    float gamma = std::abs ( plane._a );
    float const omega = std::abs ( plane._b );
    float const yotta = std::abs ( plane._c );

    if ( gamma > omega )
        selector = gamma > yotta ? UINT8_C ( 0 ) : UINT8_C ( 2 );
    else
        selector = omega > yotta ? UINT8_C ( 1 ) : UINT8_C ( 2 );

    uint8_t i1 = UINT8_C ( 0xFF );
    uint8_t i2 = UINT8_C ( 0xFF );

    switch ( selector )
    {
        case UINT8_C ( 0 ):
            i1 = UINT8_C ( 1 );
            i2 = UINT8_C ( 2 );
        break;

        case UINT8_C ( 1 ):
            i1 = UINT8_C ( 2 );
            i2 = UINT8_C ( 0 );
        break;

        case UINT8_C ( 2 ):
            i1 = UINT8_C ( 0 );
            i2 = UINT8_C ( 1 );
        break;

        default:
            // NOTHING
        break;
    }

    float const u0 = point._data[ i1 ] - triangle[ 0UZ ]._data[ i1 ];
    float const v0 = point._data[ i2 ] - triangle[ 0UZ ]._data[ i2 ];

    float const u1 = triangle[ 1UZ ]._data[ i1 ] - triangle[ 0UZ ]._data[ i1 ];
    float const v1 = triangle[ 1UZ ]._data[ i2 ] - triangle[ 0UZ ]._data[ i2 ];

    float const u2 = triangle[ 2UZ ]._data[ i1 ] - triangle[ 0UZ ]._data[ i1 ];
    float const v2 = triangle[ 2UZ ]._data[ i2 ] - triangle[ 0UZ ]._data[ i2 ];

    gamma = 1.0F / ( u1 * v2 - v1 * u2 );
    float const alpha = ( u0 * v2 - v0 * u2 ) * gamma;

    if ( alpha < 0.0F || alpha > 1.0F )
        return false;

    float const betta = ( u1 * v0 - v1 * u0 ) * gamma;

    if ( betta < 0.0F || betta > 1.0F || ( alpha + betta ) > 1.0F )
        return false;

    outT = t;
    return true;
}

//----------------------------------------------------------------------------------------------------------------------

[[maybe_unused]] void GXVec4::Init ( float x, float y, float z, float w ) noexcept
{
    auto &d = _data;
    d[ 0UZ ] = x;
    d[ 1UZ ] = y;
    d[ 2UZ ] = z;
    d[ 3UZ ] = w;
}

[[maybe_unused]] void GXVec4::SetX ( float x ) noexcept
{
    _data[ 0UZ ] = x;
}

[[maybe_unused]] float GXVec4::GetX () const noexcept
{
    return _data[ 0UZ ];
}

[[maybe_unused]] void GXVec4::SetY ( float y ) noexcept
{
    _data[ 1UZ ] = y;
}

[[maybe_unused]] float GXVec4::GetY () const noexcept
{
    return _data[ 1UZ ];
}

[[maybe_unused]] void GXVec4::SetZ ( float z ) noexcept
{
    _data[ 2UZ ] = z;
}

[[maybe_unused]] float GXVec4::GetZ () const noexcept
{
    return _data[ 2UZ ];
}

[[maybe_unused]] void GXVec4::SetW ( float w ) noexcept
{
    _data[ 3UZ ] = w;
}

[[maybe_unused]] float GXVec4::GetW () const noexcept
{
    return _data[ 3UZ ];
}

[[maybe_unused]] float GXVec4::Length () const noexcept
{
    return std::sqrt ( DotProduct ( *this ) );
}

[[maybe_unused]] float GXVec4::SquaredLength () const noexcept
{
    return DotProduct ( *this );
}

//----------------------------------------------------------------------------------------------------------------------

[[maybe_unused]] void GXVec6::Init ( float a1, float a2, float a3, float a4, float a5, float a6 ) noexcept
{
    auto &d = _data;
    d[ 0UZ ] = a1;
    d[ 1UZ ] = a2;
    d[ 2UZ ] = a3;
    d[ 3UZ ] = a4;
    d[ 4UZ ] = a5;
    d[ 5UZ ] = a6;
}

[[maybe_unused]] void GXVec6::From ( GXVec3 const &v1, GXVec3 const &v2 ) noexcept
{
    auto &d = _data;
    std::memcpy ( d, &v1, sizeof ( GXVec3 ) );
    std::memcpy ( d + 3UZ, &v2, sizeof ( GXVec3 ) );
}

//----------------------------------------------------------------------------------------------------------------------

// NOLINTNEXTLINE - does not initialize "_data"
[[maybe_unused]] GXColorRGB::GXColorRGB ( uint8_t red, uint8_t green, uint8_t blue, float alpha ) noexcept
{
    From ( red, green, blue, alpha );
}

// NOLINTNEXTLINE - does not initialize "_data"
[[maybe_unused]] GXColorRGB::GXColorRGB ( GXColorHSV const &color ) noexcept
{
    From ( color );
}

[[maybe_unused]] void GXColorRGB::Init ( float red, float green, float blue, float alpha ) noexcept
{
    auto &d = _data;
    d[ 0UZ ] = red;
    d[ 1UZ ] = green;
    d[ 2UZ ] = blue;
    d[ 3UZ ] = alpha;
}

[[maybe_unused]] void GXColorRGB::SetRed ( float red ) noexcept
{
    _data[ 0UZ ] = red;
}

[[maybe_unused]] float GXColorRGB::GetRed () const noexcept
{
    return _data[ 0UZ ];
}

[[maybe_unused]] void GXColorRGB::SetGreen ( float green ) noexcept
{
    _data[ 1UZ ] = green;
}

[[maybe_unused]] float GXColorRGB::GetGreen () const noexcept
{
    return _data[ 1UZ ];
}

[[maybe_unused]] void GXColorRGB::SetBlue ( float blue ) noexcept
{
    _data[ 2UZ ] = blue;
}

[[maybe_unused]] float GXColorRGB::GetBlue () const noexcept
{
    return _data[ 2UZ ];
}

[[maybe_unused]] void GXColorRGB::SetAlpha ( float alpha ) noexcept
{
    _data[ 3UZ ] = alpha;
}

[[maybe_unused]] float GXColorRGB::GetAlpha () const noexcept
{
    return _data[ 3UZ ];
}

[[maybe_unused]] void GXColorRGB::From ( GXColorHSV const &color ) noexcept
{
    float correctedHue = color.GetHue ();

    while ( correctedHue >= 360.0F )
        correctedHue -= 360.0F;

    while ( correctedHue < 0.0F )
        correctedHue += 360.0F;

    float const value = color.GetValue ();

    auto const selector = static_cast<uint8_t> ( ( static_cast<int32_t> ( correctedHue ) / 60 ) % 6 );
    float const minValue = ( ( 100.0F - color.GetSaturation () ) * value ) * 0.01F;

    float const delta = ( value - minValue ) *
        ( static_cast<float> ( static_cast<int32_t> ( correctedHue ) % 60 ) * HSVA_FACTOR );

    float const increment = minValue + delta;
    float const decrement = value - delta;

    auto &d = _data;
    d[ 3UZ ] = color.GetAlpha () * HSVA_TO_RGBA_FLOAT;

    switch ( selector )
    {
        case UINT8_C ( 0 ):
            d[ 0UZ ] = value * HSVA_TO_RGBA_FLOAT;
            d[ 1UZ ] = increment * HSVA_TO_RGBA_FLOAT;
            d[ 2UZ ] = minValue * HSVA_TO_RGBA_FLOAT;
        break;

        case UINT8_C ( 1 ):
            d[ 0UZ ] = decrement * HSVA_TO_RGBA_FLOAT;
            d[ 1UZ ] = value * HSVA_TO_RGBA_FLOAT;
            d[ 2UZ ] = minValue * HSVA_TO_RGBA_FLOAT;
        break;

        case UINT8_C ( 2 ):
            d[ 0UZ ] = minValue * HSVA_TO_RGBA_FLOAT;
            d[ 1UZ ] = value * HSVA_TO_RGBA_FLOAT;
            d[ 2UZ ] = increment * HSVA_TO_RGBA_FLOAT;
        break;

        case UINT8_C ( 3 ):
            d[ 0UZ ] = minValue * HSVA_TO_RGBA_FLOAT;
            d[ 1UZ ] = decrement * HSVA_TO_RGBA_FLOAT;
            d[ 2UZ ] = value * HSVA_TO_RGBA_FLOAT;
        break;

        case UINT8_C ( 4 ):
            d[ 0UZ ] = increment * HSVA_TO_RGBA_FLOAT;
            d[ 1UZ ] = minValue * HSVA_TO_RGBA_FLOAT;
            d[ 2UZ ] = value * HSVA_TO_RGBA_FLOAT;
        break;

        case UINT8_C ( 5 ):
            d[ 0UZ ] = value * HSVA_TO_RGBA_FLOAT;
            d[ 1UZ ] = minValue * HSVA_TO_RGBA_FLOAT;
            d[ 2UZ ] = decrement * HSVA_TO_RGBA_FLOAT;
        break;

        default:
            // IMPOSSIBLE
        break;
    }
}

[[maybe_unused]] GXColorRGB GXColorRGB::ToLinearSpace () const noexcept
{
    // See <repo>/docs/srgb.md#srgb-to-linear
    float const *c = _data;
    GXVec3 const &srgb = *reinterpret_cast<GXVec3 const *> ( this );

    GXVec3 lin {};
    lin.Multiply ( srgb, 7.74e-2F );

    constexpr float alpha = 5.213e-2F;
    constexpr GXVec3 beta ( alpha, alpha, alpha );
    GXVec3 omega {};
    omega.Sum ( beta, 9.479e-1F, srgb );

    float const r[] = { lin._data[ 0UZ ], std::pow ( omega._data[ 0UZ ], 2.4F ) };
    float const g[] = { lin._data[ 1UZ ], std::pow ( omega._data[ 1UZ ], 2.4F ) };

    constexpr float cutoff = 4.045e-2F;
    GXColorRGB result ( r[ static_cast<uint32_t> ( c[ 0UZ ] > cutoff ) ], 0.0F, 0.0F, c[ 3UZ ] );

    float const b[] = { lin._data[ 2UZ ], std::pow ( omega._data[ 2UZ ], 2.4F ) };
    result._data[ 1UZ ] = g[ static_cast<uint32_t> ( c[ 1UZ ] > cutoff ) ];
    result._data[ 2UZ ] = b[ static_cast<uint32_t> ( c[ 2UZ ] > cutoff ) ];

    return result;
}

[[maybe_unused]] GXColorRGB GXColorRGB::ToSRGB () const noexcept
{
    // See <repo>/docs/srgb.md#linear-to-srgb
    constexpr auto conv = []( float l ) noexcept -> float
    {
        if ( l < 3.1308e-3F )
            return 12.92F * l;

        return 1.055F * std::pow ( l, 4.1667e-1F ) - 5.5e-2F;
    };

    return { conv ( _data[ 0UZ ] ), conv ( _data[ 1UZ ] ), conv ( _data[ 2UZ ] ), _data[ 3UZ ] };
}

[[maybe_unused]] void GXColorRGB::ConvertToUByte ( uint8_t &red,
    uint8_t &green,
    uint8_t &blue,
    uint8_t &alpha
) const noexcept
{
    auto const &d = _data;
    red = static_cast<uint8_t> ( std::lround ( d[ 0UZ ] * RGBA_TO_UBYTE_FACTOR ) );
    green = static_cast<uint8_t> ( std::lround ( d[ 1UZ ] * RGBA_TO_UBYTE_FACTOR ) );
    blue = static_cast<uint8_t> ( std::lround ( d[ 2UZ ] * RGBA_TO_UBYTE_FACTOR ) );
    alpha = static_cast<uint8_t> ( std::lround ( d[ 3UZ ] * RGBA_TO_UBYTE_FACTOR ) );
}

//----------------------------------------------------------------------------------------------------------------------

// NOLINTNEXTLINE
[[maybe_unused]] GXColorHSV::GXColorHSV ( GXColorRGB const &color ) noexcept
{
    From ( color );
}

[[maybe_unused]] void GXColorHSV::SetHue ( float hue ) noexcept
{
    _data[ 0UZ ] = hue;
}

[[maybe_unused]] float GXColorHSV::GetHue () const noexcept
{
    return _data[ 0UZ ];
}

[[maybe_unused]] void GXColorHSV::SetSaturation ( float saturation ) noexcept
{
    _data[ 1UZ ] = saturation;
}

[[maybe_unused]] float GXColorHSV::GetSaturation () const noexcept
{
    return _data[ 1UZ ];
}

[[maybe_unused]] void GXColorHSV::SetValue ( float value ) noexcept
{
    _data[ 2UZ ] = value;
}

[[maybe_unused]] float GXColorHSV::GetValue () const noexcept
{
    return _data[ 2UZ ];
}

[[maybe_unused]] void GXColorHSV::SetAlpha ( float alpha ) noexcept
{
    _data[ 3UZ ] = alpha;
}

[[maybe_unused]] float GXColorHSV::GetAlpha () const noexcept
{
    return _data[ 3UZ ];
}

[[maybe_unused]] void GXColorHSV::From ( GXColorRGB const &color ) noexcept
{
    float const maxValue = std::max ( std::max ( color.GetRed (), color.GetGreen () ), color.GetBlue () );
    float const minValue = std::min ( std::min ( color.GetRed (), color.GetGreen () ), color.GetBlue () );
    auto &d = _data;

    if ( maxValue == minValue )
    {
        d[ 0UZ ] = 0.0F;
    }
    else if ( maxValue == color.GetRed () && color.GetGreen () >= color.GetBlue () )
    {
        d[ 0UZ ] = 60.0F * ( ( color.GetGreen () - color.GetBlue () ) / ( maxValue - minValue ) );
    }
    else if ( maxValue == color.GetRed () && color.GetGreen () < color.GetBlue () )
    {
        d[ 0UZ ] = 60.0F * ( ( color.GetGreen () - color.GetBlue () ) / ( maxValue - minValue ) ) + 360.0F;
    }
    else if ( maxValue == color.GetGreen () )
    {
        d[ 0UZ ] = 60.0F * ( ( color.GetBlue () - color.GetRed () ) / ( maxValue - minValue ) ) + 120.0F;
    }
    else if ( maxValue == color.GetBlue () )
    {
        d[ 0UZ ] = 60.0F * ( ( color.GetRed () - color.GetGreen () ) / ( maxValue - minValue ) ) + 240.0F;
    }
    else
    {
        assert ( !"GXColorHSV::From - Something wrong!" );
    }

    if ( maxValue == 0.0F )
        d[ 1UZ ] = 0.0F;
    else
        d[ 1UZ ] = 100.0F * ( 1.0F - minValue / maxValue );

    d[ 2UZ ] = 100.0F * maxValue;
    d[ 3UZ ] = 100.0F * color.GetAlpha ();
}

//----------------------------------------------------------------------------------------------------------------------

[[maybe_unused]] void GXPreciseComplex::Init ( double real, double imaginary ) noexcept
{
    _r = real;
    _i = imaginary;
}

[[maybe_unused]] double GXPreciseComplex::Length () const noexcept
{
    return sqrt ( SquaredLength () );
}

[[maybe_unused]] double GXPreciseComplex::SquaredLength () const noexcept
{
    return _r * _r + _i * _i;
}

[[maybe_unused]] bool GXPreciseComplex::Power ( uint32_t power ) noexcept
{
    if ( power == 1U )
        return true;

    if ( power > 1U )
    {
        GXPreciseComplex const alpha ( *this );

        while ( power > 0U )
        {
            *this = *this * alpha;
            --power;
        }

        return true;
    }

    if ( _r == 0.0 && _i == 0.0 )
    {
        assert ( !"GXPreciseComplex::Power - ( 0.0 + 0.0i ) ^ 0 is undefined!" );
        return false;
    }

    _r = 1.0;
    _i = 0.0;

    return false;
}

[[maybe_unused]] GXPreciseComplex GXPreciseComplex::operator + ( GXPreciseComplex const &other ) const noexcept
{
    return
    {
        _r + other._r,
        _i + other._i
    };
}

[[maybe_unused]] GXPreciseComplex GXPreciseComplex::operator - ( GXPreciseComplex const &other ) const noexcept
{
    return
    {
        _r - other._r,
        _i - other._i
    };
}

[[maybe_unused]] GXPreciseComplex GXPreciseComplex::operator * ( GXPreciseComplex const &other ) const noexcept
{
    return
    {
        _r * other._r - _i * other._i,
        _r * other._i + _i * other._r
    };
}

[[maybe_unused]] GXPreciseComplex GXPreciseComplex::operator * ( double a ) const noexcept
{
    return
    {
        _r * a,
        _i * a
    };
}

[[maybe_unused]] GXPreciseComplex GXPreciseComplex::operator / ( double a ) const noexcept
{
    double const invA = 1.0 / a;

    return
    {
        _r * invA,
        _i * invA
    };
}

//----------------------------------------------------------------------------------------------------------------------

GXQuat const GXQuat::IDENTITY ( 1.0F, 0.0F, 0.0F, 0.0F );

// NOLINTNEXTLINE - constructor does not initialize these fields: _data
[[maybe_unused]] GXQuat::GXQuat ( GXMat3 const &rotationMatrix ) noexcept
{
    From ( rotationMatrix );
}

// NOLINTNEXTLINE - constructor does not initialize these fields: _data
[[maybe_unused]] GXQuat::GXQuat ( GXMat4 const &rotationMatrix ) noexcept
{
    From ( rotationMatrix );
}

[[maybe_unused]] uint32_t GXQuat::ToTBN32 ( bool reflectBitangent ) const noexcept
{
    GXVec3 imaginary = *reinterpret_cast<GXVec3 const *> ( _data + 1UZ );

    // Shader code expects only positive real value for reconstruction.
    // Using quaternion duality property to satisfy that convention.
    if ( _data[ 0UZ ] < 0.0F )
        imaginary.Reverse ();

    constexpr uint32_t fixedPoint = 1U << 10U;
    constexpr uint32_t halfFixedPoint = fixedPoint >> 1U;
    constexpr auto snormScale = static_cast<float> ( halfFixedPoint - 1U );
    constexpr auto snormOffset = static_cast<float> ( halfFixedPoint );
    constexpr GXVec3 snormOffsetV3 ( snormOffset, snormOffset, snormOffset );
    imaginary.Sum ( snormOffsetV3, snormScale, imaginary );

    auto const aSnorm = static_cast<uint32_t> ( imaginary._data[ 0UZ ] );
    auto const bSnorm = static_cast<uint32_t> ( imaginary._data[ 1UZ ] );
    auto const cSnorm = static_cast<uint32_t> ( imaginary._data[ 2UZ ] );

    constexpr uint32_t const mirroring[] = { 0b11U << 30U, 0U };
    uint32_t const mirror = mirroring[ static_cast<size_t> ( reflectBitangent ) ];

    return mirror | ( aSnorm << 20U ) | ( bSnorm << 10U ) | cSnorm;
}

[[maybe_unused]] uint64_t GXQuat::ToTBN64 () const noexcept
{
    GXVec3 imaginaryABC = *reinterpret_cast<GXVec3 const *> ( _data + 1UZ );

    // Shader code expects only positive real value for reconstruction.
    // Using quaternion duality property to satisfy that convention.
    if ( _data[ 0UZ ] < 0.0F )
        imaginaryABC.Reverse ();

    constexpr auto conv = [] ( uint32_t bits ) consteval -> std::pair<float, GXVec2>
    {
        uint32_t const halfFixedPoint = 1U << ( bits - 1U );
        auto const offset = static_cast<float> ( halfFixedPoint );
        return std::make_pair ( static_cast<float> ( halfFixedPoint - 1U ), GXVec2 ( offset, offset ) );
    };

    auto const [scale21, offset21] = conv ( 21U );
    auto const [scale22, offset22] = conv ( 22U );

    auto &imaginaryAB = *reinterpret_cast<GXVec2 *> ( imaginaryABC._data );
    imaginaryAB.Sum ( offset21, scale21, imaginaryAB );

    auto const aSnorm = static_cast<uint64_t> ( imaginaryAB._data[ 0UZ ] );
    auto const bSnorm = static_cast<uint64_t> ( imaginaryAB._data[ 1UZ ] );
    auto const cSnorm = static_cast<uint64_t> ( imaginaryABC._data[ 2UZ ] * scale22 + offset22._data[ 0UZ ] );
    return ( cSnorm << 42U ) | ( bSnorm << 21U ) | aSnorm;
}

[[maybe_unused]] uint64_t GXQuat::ToQuat64 () const noexcept
{
    GXVec4 q = *reinterpret_cast<GXVec4 const *> ( this );

    constexpr uint32_t fixedPoint = 1U << 16U;
    constexpr uint32_t halfFixedPoint = fixedPoint >> 1U;
    constexpr auto snormScale = static_cast<float> ( halfFixedPoint - 1U );
    constexpr auto snormOffset = static_cast<float> ( halfFixedPoint );
    constexpr GXVec4 snormOffsetV4 ( snormOffset, snormOffset, snormOffset, snormOffset );
    q.Sum ( snormOffsetV4, snormScale, q );

    auto const rSnorm = static_cast<uint64_t> ( q._data[ 0UZ ] );
    auto const aSnorm = static_cast<uint64_t> ( q._data[ 1UZ ] );
    auto const bSnorm = static_cast<uint64_t> ( q._data[ 2UZ ] );
    auto const cSnorm = static_cast<uint64_t> ( q._data[ 3UZ ] );

    return ( rSnorm << 48U ) | ( aSnorm << 32U ) | ( bSnorm << 16U ) | cSnorm;
}

[[maybe_unused]] void GXQuat::Init ( float r, float a, float b, float c ) noexcept
{
    auto &d = _data;
    d[ 0UZ ] = r;
    d[ 1UZ ] = a;
    d[ 2UZ ] = b;
    d[ 3UZ ] = c;
}

[[maybe_unused]] void GXQuat::SetR ( float r ) noexcept
{
    _data[ 0UZ ] = r;
}

[[maybe_unused]] float GXQuat::GetR () const noexcept
{
    return _data[ 0UZ ];
}

[[maybe_unused]] void GXQuat::SetA ( float a ) noexcept
{
    _data[ 1UZ ] = a;
}

[[maybe_unused]] float GXQuat::GetA () const noexcept
{
    return _data[ 1UZ ];
}

[[maybe_unused]] void GXQuat::SetB ( float b ) noexcept
{
    _data[ 2UZ ] = b;
}

[[maybe_unused]] float GXQuat::GetB () const noexcept
{
    return _data[ 2UZ ];
}

[[maybe_unused]] void GXQuat::SetC ( float c ) noexcept
{
    _data[ 3UZ ] = c;
}

[[maybe_unused]] float GXQuat::GetC () const noexcept
{
    return _data[ 3UZ ];
}

[[maybe_unused]] void GXQuat::Identity () noexcept
{
    auto &d = _data;
    d[ 0UZ ] = 1.0F;
    d[ 1UZ ] = 0.0F;
    d[ 2UZ ] = 0.0F;
    d[ 3UZ ] = 0.0F;
}

[[maybe_unused]] void GXQuat::FromAxisAngle ( const GXVec3 &axis, float angle ) noexcept
{
    FromAxisAngle ( axis._data[ 0UZ ], axis._data[ 1UZ ], axis._data[ 2UZ ], angle );
}

[[maybe_unused]] void GXQuat::InverseFast ( GXQuat const &unitQuaternion ) noexcept
{
    auto &d = _data;
    auto const &unitData = unitQuaternion._data;

    // See https://www.3dgep.com/understanding-quaternions/#Quaternion_Inverse
    d[ 0UZ ] = unitData[ 0UZ ];
    d[ 1UZ ] = -unitData[ 1UZ ];
    d[ 2UZ ] = -unitData[ 2UZ ];
    d[ 3UZ ] = -unitData[ 3UZ ];
}

[[maybe_unused]] void GXQuat::From ( GXMat3 const &rotationMatrix ) noexcept
{
    GXMat3 pureRotationMatrix {};
    pureRotationMatrix.ClearRotation ( rotationMatrix );
    FromFast ( pureRotationMatrix );
}

[[maybe_unused]] void GXQuat::From ( GXMat4 const &rotationMatrix ) noexcept
{
    GXMat4 pureRotationMatrix {};
    pureRotationMatrix.ClearRotation ( rotationMatrix );
    FromFast ( pureRotationMatrix );
}

[[maybe_unused]] void GXQuat::From ( GXVec3 const &forward, GXVec3 const &up ) noexcept
{
    GXMat3 m {};
    m.From ( forward, up );
    FromFast ( m );
}

[[maybe_unused]] void GXQuat::FromFast ( GXMat3 const &pureRotationMatrix ) noexcept
{
    // In ideal mathematics world all solutions are right.
    // But in practice more precise solution is the biggest "solutionFactorXXX" because of square root operation.

    auto const &m = pureRotationMatrix._data;

    float const solutionFactorAlpha = m[ 0UZ ][ 0UZ ] + m[ 1UZ ][ 1UZ ] + m[ 2UZ ][ 2UZ ] + 1.0F;
    float const solutionFactorBetta = m[ 0UZ ][ 0UZ ] - m[ 1UZ ][ 1UZ ] - m[ 2UZ ][ 2UZ ] + 1.0F;
    float const solutionFactorGamma = -m[ 0UZ ][ 0UZ ] + m[ 1UZ ][ 1UZ ] - m[ 2UZ ][ 2UZ ] + 1.0F;
    float const solutionFactorYotta = -m[ 0UZ ][ 0UZ ] - m[ 1UZ ][ 1UZ ] + m[ 2UZ ][ 2UZ ] + 1.0F;

    uint8_t solution;

    if ( solutionFactorAlpha > solutionFactorBetta )
    {
        if ( solutionFactorAlpha > solutionFactorGamma )
        {
            constexpr uint8_t const cases[] = { SOLUTION_YOTTA, SOLUTION_ALPHA };
            solution = cases[ static_cast<size_t> ( solutionFactorAlpha > solutionFactorYotta ) ];
        }
        else
        {
            constexpr uint8_t const cases[] = { SOLUTION_YOTTA, SOLUTION_GAMMA };
            solution = cases[ static_cast<size_t> ( solutionFactorGamma > solutionFactorYotta ) ];
        }
    }
    else if ( solutionFactorBetta > solutionFactorGamma )
    {
        constexpr uint8_t const cases[] = { SOLUTION_YOTTA, SOLUTION_BETTA };
        solution = cases[ static_cast<size_t> ( solutionFactorBetta > solutionFactorYotta ) ];
    }
    else
    {
        constexpr uint8_t const cases[] = { SOLUTION_YOTTA, SOLUTION_GAMMA };
        solution = cases[ static_cast<size_t> ( solutionFactorGamma > solutionFactorYotta ) ];
    }

    auto &d = _data;

    switch ( solution )
    {
        case SOLUTION_ALPHA:
        {
            float const phi = 0.5F * std::sqrt ( solutionFactorAlpha );
            float const omega = 0.25F / phi;

            d[ 0UZ ] = phi;
            d[ 1UZ ] = omega * ( m[ 1UZ ][ 2UZ ] - m[ 2UZ ][ 1UZ ] );
            d[ 2UZ ] = omega * ( m[ 2UZ ][ 0UZ ] - m[ 0UZ ][ 2UZ ] );
            d[ 3UZ ] = omega * ( m[ 0UZ ][ 1UZ ] - m[ 1UZ ][ 0UZ ] );
        }
        break;

        case SOLUTION_BETTA:
        {
            float const phi = 0.5F * std::sqrt ( solutionFactorBetta );
            float const omega = 0.25F / phi;

            d[ 0UZ ] = omega * ( m[ 1UZ ][ 2UZ ] - m[ 2UZ ][ 1UZ ] );
            d[ 1UZ ] = phi;
            d[ 2UZ ] = omega * ( m[ 0UZ ][ 1UZ ] + m[ 1UZ ][ 0UZ ] );
            d[ 3UZ ] = omega * ( m[ 0UZ ][ 2UZ ] + m[ 2UZ ][ 0UZ ] );
        }
        break;

        case SOLUTION_GAMMA:
        {
            float const phi = 0.5F * std::sqrt ( solutionFactorGamma );
            float const omega = 0.25F / phi;

            d[ 0UZ ] = omega * ( m[ 2UZ ][ 0UZ ] - m[ 0UZ ][ 2UZ ] );
            d[ 1UZ ] = omega * ( m[ 0UZ ][ 1UZ ] + m[ 1UZ ][ 0UZ ] );
            d[ 2UZ ] = phi;
            d[ 3UZ ] = omega * ( m[ 1UZ ][ 2UZ ] + m[ 2UZ ][ 1UZ ] );
        }
        break;

        case SOLUTION_YOTTA:
        {
            float const phi = 0.5F * std::sqrt ( solutionFactorYotta );
            float const omega = 0.25F / phi;

            d[ 0UZ ] = omega * ( m[ 0UZ ][ 1UZ ] - m[ 1UZ ][ 0UZ ] );
            d[ 1UZ ] = omega * ( m[ 0UZ ][ 2UZ ] + m[ 2UZ ][ 0UZ ] );
            d[ 2UZ ] = omega * ( m[ 1UZ ][ 2UZ ] + m[ 2UZ ][ 1UZ ] );
            d[ 3UZ ] = phi;
        }
        break;

        default:
            // NOTHING
        break;
    }
}

[[maybe_unused]] void GXQuat::FromFast ( GXMat4 const &pureRotationMatrix ) noexcept
{
    // In ideal mathematics world all solutions are right.
    // But in practice more precise solution is the biggest "solutionFactorXXX" because of square root operation.

    auto const &m = pureRotationMatrix._data;

    float const solutionFactorAlpha = m[ 0UZ ][ 0UZ ] + m[ 1UZ ][ 1UZ ] + m[ 2UZ ][ 2UZ ] + 1.0F;
    float const solutionFactorBetta = m[ 0UZ ][ 0UZ ] - m[ 1UZ ][ 1UZ ] - m[ 2UZ ][ 2UZ ] + 1.0F;
    float const solutionFactorGamma = -m[ 0UZ ][ 0UZ ] + m[ 1UZ ][ 1UZ ] - m[ 2UZ ][ 2UZ ] + 1.0F;
    float const solutionFactorYotta = -m[ 0UZ ][ 0UZ ] - m[ 1UZ ][ 1UZ ] + m[ 2UZ ][ 2UZ ] + 1.0F;

    uint8_t solution;

    if ( solutionFactorAlpha > solutionFactorBetta )
    {
        if ( solutionFactorAlpha > solutionFactorGamma )
        {
            constexpr uint8_t const cases[] = { SOLUTION_YOTTA, SOLUTION_ALPHA };
            solution = cases[ static_cast<size_t> ( solutionFactorAlpha > solutionFactorYotta ) ];
        }
        else
        {
            constexpr uint8_t const cases[] = { SOLUTION_YOTTA, SOLUTION_GAMMA };
            solution = cases[ static_cast<size_t> ( solutionFactorGamma > solutionFactorYotta ) ];
        }
    }
    else if ( solutionFactorBetta > solutionFactorGamma )
    {
        constexpr uint8_t const cases[] = { SOLUTION_YOTTA, SOLUTION_BETTA };
        solution = cases[ static_cast<size_t> ( solutionFactorBetta > solutionFactorYotta ) ];
    }
    else
    {
        constexpr uint8_t const cases[] = { SOLUTION_YOTTA, SOLUTION_GAMMA };
        solution = cases[ static_cast<size_t> ( solutionFactorGamma > solutionFactorYotta ) ];
    }

    auto &d = _data;

    switch ( solution )
    {
        case SOLUTION_ALPHA:
        {
            float const phi = 0.5F * std::sqrt ( solutionFactorAlpha );
            float const omega = 0.25F / phi;

            d[ 0UZ ] = phi;
            d[ 1UZ ] = omega * ( m[ 1UZ ][ 2UZ ] - m[ 2UZ ][ 1UZ ] );
            d[ 2UZ ] = omega * ( m[ 2UZ ][ 0UZ ] - m[ 0UZ ][ 2UZ ] );
            d[ 3UZ ] = omega * ( m[ 0UZ ][ 1UZ ] - m[ 1UZ ][ 0UZ ] );
        }
        break;

        case SOLUTION_BETTA:
        {
            float const phi = 0.5F * std::sqrt ( solutionFactorBetta );
            float const omega = 0.25F / phi;

            d[ 0UZ ] = omega * ( m[ 1UZ ][ 2UZ ] - m[ 2UZ ][ 1UZ ] );
            d[ 1UZ ] = phi;
            d[ 2UZ ] = omega * ( m[ 0UZ ][ 1UZ ] + m[ 1UZ ][ 0UZ ] );
            d[ 3UZ ] = omega * ( m[ 0UZ ][ 2UZ ] + m[ 2UZ ][ 0UZ ] );
        }
        break;

        case SOLUTION_GAMMA:
        {
            float const phi = 0.5F * std::sqrt ( solutionFactorGamma );
            float const omega = 0.25F / phi;

            d[ 0UZ ] = omega * ( m[ 2UZ ][ 0UZ ] - m[ 0UZ ][ 2UZ ] );
            d[ 1UZ ] = omega * ( m[ 0UZ ][ 1UZ ] + m[ 1UZ ][ 0UZ ] );
            d[ 2UZ ] = phi;
            d[ 3UZ ] = omega * ( m[ 1UZ ][ 2UZ ] + m[ 2UZ ][ 1UZ ] );
        }
        break;

        case SOLUTION_YOTTA:
        {
            float const phi = 0.5F * std::sqrt ( solutionFactorYotta );
            float const omega = 0.25F / phi;

            d[ 0UZ ] = omega * ( m[ 0UZ ][ 1UZ ] - m[ 1UZ ][ 0UZ ] );
            d[ 1UZ ] = omega * ( m[ 0UZ ][ 2UZ ] + m[ 2UZ ][ 0UZ ] );
            d[ 2UZ ] = omega * ( m[ 1UZ ][ 2UZ ] + m[ 2UZ ][ 1UZ ] );
            d[ 3UZ ] = phi;
        }
        break;

        default:
            // NOTHING
        break;
    }
}

[[maybe_unused]] void GXQuat::GetAxisAngle ( GXVec3 &axis, float &angle ) const noexcept
{
    GXQuat q ( *this );

    if ( std::abs ( q._data[ 0UZ ] ) > 1.0F )
        q.Normalize ();

    angle = 2.0F * std::acos ( q._data[ 0UZ ] );

    auto &axisData = axis._data;
    axisData[ 0UZ ] = q._data[ 1UZ ];
    axisData[ 1UZ ] = q._data[ 2UZ ];
    axisData[ 2UZ ] = q._data[ 3UZ ];

    float const s = std::sqrt ( 1.0F - q._data[ 0UZ ] * q._data[ 0UZ ] );

    if ( s < GX_MATH_FLOAT_EPSILON )
        return;

    axis.Multiply ( axis, 1.0F / s );
}

[[maybe_unused]] void GXQuat::Transform ( GXVec3 &out, GXVec3 const &v ) const noexcept
{
    auto const &d = _data;

    float const rr = d[ 0UZ ] * d[ 0UZ ];
    float const ra2 = d[ 0UZ ] * d[ 1UZ ] * 2.0F;
    float const rb2 = d[ 0UZ ] * d[ 2UZ ] * 2.0F;
    float const rc2 = d[ 0UZ ] * d[ 3UZ ] * 2.0F;

    float const aa = d[ 1UZ ] * d[ 1UZ ];
    float const ab2 = d[ 1UZ ] * d[ 2UZ ] * 2.0F;
    float const ac2 = d[ 1UZ ] * d[ 3UZ ] * 2.0F;

    float const bb = d[ 2UZ ] * d[ 2UZ ];
    float const bc2 = d[ 2UZ ] * d[ 3UZ ] * 2.0F;

    float const cc = d[ 3UZ ] * d[ 3UZ ];

    float const inverseSquaredLength = 1.0F / ( rr + aa + bb + cc );

    auto const &vData = v._data;
    auto &result = out._data;

    result[ 0UZ ] = inverseSquaredLength *
        ( vData[ 0UZ ] * ( rr + aa - bb - cc ) + vData[ 1UZ ] * ( ab2 - rc2 ) + vData[ 2UZ ] * ( rb2 + ac2 ) );

    result[ 1UZ ] = inverseSquaredLength *
        ( vData[ 0UZ ] * ( rc2 + ab2 ) + vData[ 1UZ ] * ( rr - aa + bb - cc ) + vData[ 2UZ ] * ( bc2 - ra2 ) );

    result[ 2UZ ] = inverseSquaredLength *
        ( vData[ 0UZ ] * ( ac2 - rb2 ) + vData[ 1UZ ] * ( ra2 + bc2 ) + vData[ 2UZ ] * ( rr - aa - bb + cc ) );
}

[[maybe_unused]] void GXQuat::GetRight ( GXVec3 &out ) const noexcept
{
    auto const &qData = _data;

    float const rr = qData[ 0UZ ] * qData[ 0UZ ];
    float const rb2 = qData[ 0UZ ] * qData[ 2UZ ] * 2.0F;
    float const rc2 = qData[ 0UZ ] * qData[ 3UZ ] * 2.0F;

    float const aa = qData[ 1UZ ] * qData[ 1UZ ];
    float const ab2 = qData[ 1UZ ] * qData[ 2UZ ] * 2.0F;
    float const ac2 = qData[ 1UZ ] * qData[ 3UZ ] * 2.0F;

    float const bb = qData[ 2UZ ] * qData[ 2UZ ];
    float const cc = qData[ 3UZ ] * qData[ 3UZ ];

    auto &d = out._data;
    d[ 0UZ ] = rr + aa - bb - cc;
    d[ 1UZ ] = rc2 + ab2;
    d[ 2UZ ] = ac2 - rb2;
}

[[maybe_unused]] void GXQuat::GetUp ( GXVec3 &out ) const noexcept
{
    auto const &qData = _data;

    float const rr = qData[ 0UZ ] * qData[ 0UZ ];
    float const ra2 = qData[ 0UZ ] * qData[ 1UZ ] * 2.0F;
    float const rc2 = qData[ 0UZ ] * qData[ 3UZ ] * 2.0F;

    float const aa = qData[ 1UZ ] * qData[ 1UZ ];
    float const ab2 = qData[ 1UZ ] * qData[ 2UZ ] * 2.0F;

    float const bb = qData[ 2UZ ] * qData[ 2UZ ];
    float const bc2 = qData[ 2UZ ] * qData[ 3UZ ] * 2.0F;

    float const cc = qData[ 3UZ ] * qData[ 3UZ ];

    auto &d = out._data;
    d[ 0UZ ] = ab2 - rc2;
    d[ 1UZ ] = rr - aa + bb - cc;
    d[ 2UZ ] = ra2 + bc2;
}

[[maybe_unused]] void GXQuat::GetForward ( GXVec3 &out ) const noexcept
{
    auto const &qData = _data;

    float const rr = qData[ 0UZ ] * qData[ 0UZ ];
    float const ra2 = qData[ 0UZ ] * qData[ 1UZ ] * 2.0F;
    float const rb2 = qData[ 0UZ ] * qData[ 2UZ ] * 2.0F;

    float const aa = qData[ 1UZ ] * qData[ 1UZ ];
    float const ac2 = qData[ 1UZ ] * qData[ 3UZ ] * 2.0F;

    float const bb = qData[ 2UZ ] * qData[ 2UZ ];
    float const bc2 = qData[ 2UZ ] * qData[ 3UZ ] * 2.0F;

    float const cc = qData[ 3UZ ] * qData[ 3UZ ];

    auto &d = out._data;
    d[ 0UZ ] = rb2 + ac2;
    d[ 1UZ ] = bc2 - ra2;
    d[ 2UZ ] = rr - aa - bb + cc;
}

//----------------------------------------------------------------------------------------------------------------------

// NOLINTNEXTLINE
[[maybe_unused]] GXMat3::GXMat3 ( GXMat4 const &matrix ) noexcept
{
    From ( matrix );
}

[[maybe_unused]] void GXMat3::From ( GXQuat const &quaternion ) noexcept
{
    auto const &qData = quaternion._data;

    float const rr = qData[ 0UZ ] * qData[ 0UZ ];
    float const ra2 = qData[ 0UZ ] * qData[ 1UZ ] * 2.0F;
    float const rb2 = qData[ 0UZ ] * qData[ 2UZ ] * 2.0F;
    float const rc2 = qData[ 0UZ ] * qData[ 3UZ ] * 2.0F;

    float const aa = qData[ 1UZ ] * qData[ 1UZ ];
    float const ab2 = qData[ 1UZ ] * qData[ 2UZ ] * 2.0F;
    float const ac2 = qData[ 1UZ ] * qData[ 3UZ ] * 2.0F;

    float const bb = qData[ 2UZ ] * qData[ 2UZ ];
    float const bc2 = qData[ 2UZ ] * qData[ 3UZ ] * 2.0F;

    float const cc = qData[ 3UZ ] * qData[ 3UZ ];

    float const inverseSquaredLength = 1.0F / ( rr + aa + bb + cc );

    auto &d = _data;

    d[ 0UZ ][ 0UZ ] = inverseSquaredLength * ( rr + aa - bb - cc );
    d[ 0UZ ][ 1UZ ] = inverseSquaredLength * ( rc2 + ab2 );
    d[ 0UZ ][ 2UZ ] = inverseSquaredLength * ( ac2 - rb2 );

    d[ 1UZ ][ 0UZ ] = inverseSquaredLength * ( ab2 - rc2 );
    d[ 1UZ ][ 1UZ ] = inverseSquaredLength * ( rr - aa + bb - cc );
    d[ 1UZ ][ 2UZ ] = inverseSquaredLength * ( ra2 + bc2 );

    d[ 2UZ ][ 0UZ ] = inverseSquaredLength * ( rb2 + ac2 );
    d[ 2UZ ][ 1UZ ] = inverseSquaredLength * ( bc2 - ra2 );
    d[ 2UZ ][ 2UZ ] = inverseSquaredLength * ( rr - aa - bb + cc );
}

[[maybe_unused]] void GXMat3::From ( GXMat4 const &matrix ) noexcept
{
    constexpr size_t lineSize = 3UZ * sizeof ( float );
    auto &d = _data;
    auto const &m = matrix._data;

    std::memcpy ( d, m, lineSize );
    std::memcpy ( d + 1UZ, m + 1UZ, lineSize );
    std::memcpy ( d + 2UZ, m + 2UZ, lineSize );
}

[[maybe_unused]] void GXMat3::From ( const GXVec3 &zDirection ) noexcept
{
    GXVec3 xAxis {};
    GXVec3 yAxis {};

    if ( std::abs ( zDirection.DotProduct ( GXVec3::RIGHT ) ) < 0.5F )
    {
        GXVec3 tmp {};
        tmp.CrossProduct ( zDirection, GXVec3::RIGHT );
        xAxis.CrossProduct ( tmp, zDirection );
        xAxis.Normalize ();
        yAxis.CrossProduct ( zDirection, xAxis );
    }
    else
    {
        GXVec3 tmp {};
        tmp.CrossProduct ( zDirection, GXVec3::UP );
        yAxis.CrossProduct ( zDirection, tmp );
        yAxis.Normalize ();
        xAxis.CrossProduct ( yAxis, zDirection );
    }

    SetX ( xAxis );
    SetY ( yAxis );
    SetZ ( zDirection );
}

[[maybe_unused]] void GXMat3::From ( GXVec3 const &forward, GXVec3 const &up ) noexcept
{
    auto &z = *reinterpret_cast<GXVec3 *> ( _data[ 2UZ ] );
    auto &x = *reinterpret_cast<GXVec3 *> ( _data );

    z = forward;
    auto &y = *reinterpret_cast<GXVec3 *> ( _data[ 1UZ ] );

    x.CrossProduct ( up, forward );
    x.Normalize ();
    y.CrossProduct ( z, x );
}

[[maybe_unused]] void GXMat3::FromFast ( GXQuat const &quaternion ) noexcept
{
    auto const &qData = quaternion._data;

    float const rr = qData[ 0UZ ] * qData[ 0UZ ];
    float const ra2 = qData[ 0UZ ] * qData[ 1UZ ] * 2.0F;
    float const rb2 = qData[ 0UZ ] * qData[ 2UZ ] * 2.0F;
    float const rc2 = qData[ 0UZ ] * qData[ 3UZ ] * 2.0F;

    float const aa = qData[ 1UZ ] * qData[ 1UZ ];
    float const ab2 = qData[ 1UZ ] * qData[ 2UZ ] * 2.0F;
    float const ac2 = qData[ 1UZ ] * qData[ 3UZ ] * 2.0F;

    float const bb = qData[ 2UZ ] * qData[ 2UZ ];
    float const bc2 = qData[ 2UZ ] * qData[ 3UZ ] * 2.0F;

    float const cc = qData[ 3UZ ] * qData[ 3UZ ];

    auto &d = _data;

    d[ 0UZ ][ 0UZ ] = rr + aa - bb - cc;
    d[ 0UZ ][ 1UZ ] = rc2 + ab2;
    d[ 0UZ ][ 2UZ ] = ac2 - rb2;

    d[ 1UZ ][ 0UZ ] = ab2 - rc2;
    d[ 1UZ ][ 1UZ ] = rr - aa + bb - cc;
    d[ 1UZ ][ 2UZ ] = ra2 + bc2;

    d[ 2UZ ][ 0UZ ] = rb2 + ac2;
    d[ 2UZ ][ 1UZ ] = bc2 - ra2;
    d[ 2UZ ][ 2UZ ] = rr - aa - bb + cc;
}

[[maybe_unused]] void GXMat3::SetX ( GXVec3 const &x ) noexcept
{
    std::memcpy ( _data, &x, sizeof ( GXVec3 ) );
}

[[maybe_unused]] void GXMat3::GetX ( GXVec3 &x ) const noexcept
{
    std::memcpy ( &x, _data, sizeof ( GXVec3 ) );
}

[[maybe_unused]] void GXMat3::SetY ( GXVec3 const &y ) noexcept
{
    std::memcpy ( _data + 1U, &y, sizeof ( GXVec3 ) );
}

[[maybe_unused]] void GXMat3::GetY ( GXVec3 &y ) const noexcept
{
    std::memcpy ( &y, _data + 1U, sizeof ( GXVec3 ) );
}

[[maybe_unused]] void GXMat3::SetZ ( GXVec3 const &z ) noexcept
{
    std::memcpy ( _data + 2U, &z, sizeof ( GXVec3 ) );
}

[[maybe_unused]] void GXMat3::GetZ ( GXVec3 &z ) const noexcept
{
    std::memcpy ( &z, _data + 2U, sizeof ( GXVec3 ) );
}

[[maybe_unused]] GXVec3 const &GXMat3::Right () const noexcept
{
    return *reinterpret_cast<GXVec3 const *> ( _data );
}

[[maybe_unused]] GXVec3 &GXMat3::Right () noexcept
{
    return *reinterpret_cast<GXVec3 *> ( _data );
}

[[maybe_unused]] GXVec3 const &GXMat3::Up () const noexcept
{
    return *reinterpret_cast<GXVec3 const *> ( _data[ 1UZ ] );
}

[[maybe_unused]] GXVec3 &GXMat3::Up () noexcept
{
    return *reinterpret_cast<GXVec3 *> ( _data[ 1UZ ] );
}

[[maybe_unused]] GXVec3 const &GXMat3::Forward () const noexcept
{
    return *reinterpret_cast<GXVec3 const *> ( _data[ 2UZ ] );
}

[[maybe_unused]] GXVec3 &GXMat3::Forward () noexcept
{
    return *reinterpret_cast<GXVec3 *> ( _data[ 2UZ ] );
}

[[maybe_unused]] void GXMat3::Identity () noexcept
{
    auto &d = _data;

    d[ 0UZ ][ 0UZ ] = 1.0F;
    d[ 1UZ ][ 1UZ ] = 1.0F;
    d[ 2UZ ][ 2UZ ] = 1.0F;

    d[ 0UZ ][ 1UZ ] = 0.0F;
    d[ 0UZ ][ 2UZ ] = 0.0F;
    d[ 1UZ ][ 0UZ ] = 0.0F;
    d[ 1UZ ][ 2UZ ] = 0.0F;
    d[ 2UZ ][ 0UZ ] = 0.0F;
    d[ 2UZ ][ 1UZ ] = 0.0F;
}

[[maybe_unused]] void GXMat3::Zeros () noexcept
{
    std::memset ( _data, 0, sizeof ( _data ) );
}

[[maybe_unused]] void GXMat3::Inverse ( GXMat3 const &sourceMatrix ) noexcept
{
    auto const &m = sourceMatrix._data;

    float determinant = m[ 0UZ ][ 0UZ ] * ( m[ 1UZ ][ 1UZ ] * m[ 2UZ ][ 2UZ ] - m[ 2UZ ][ 1UZ ] * m[ 1UZ ][ 2UZ ] );
    determinant -= m[ 0UZ ][ 1UZ ] * ( m[ 1UZ ][ 0UZ ] * m[ 2UZ ][ 2UZ ] - m[ 2UZ ][ 0UZ ] * m[ 1UZ ][ 2UZ ] );
    determinant += m[ 0UZ ][ 2UZ ] * ( m[ 1UZ ][ 0UZ ] * m[ 2UZ ][ 1UZ ] - m[ 2UZ ][ 0UZ ] * m[ 1UZ ][ 1UZ ] );

    float const invDeterminant = 1.0F / determinant;
    auto &d = _data;

    d[ 0UZ ][ 0UZ ] = invDeterminant * ( m[ 1UZ ][ 1UZ ] * m[ 2UZ ][ 2UZ ] - m[ 2UZ ][ 1UZ ] * m[ 1UZ ][ 2UZ ] );
    d[ 0UZ ][ 1UZ ] = invDeterminant * ( m[ 0UZ ][ 2UZ ] * m[ 2UZ ][ 1UZ ] - m[ 2UZ ][ 2UZ ] * m[ 0UZ ][ 1UZ ] );
    d[ 0UZ ][ 2UZ ] = invDeterminant * ( m[ 0UZ ][ 1UZ ] * m[ 1UZ ][ 2UZ ] - m[ 1UZ ][ 1UZ ] * m[ 0UZ ][ 2UZ ] );

    d[ 1UZ ][ 0UZ ] = invDeterminant * ( m[ 1UZ ][ 2UZ ] * m[ 2UZ ][ 0UZ ] - m[ 2UZ ][ 2UZ ] * m[ 1UZ ][ 0UZ ] );
    d[ 1UZ ][ 1UZ ] = invDeterminant * ( m[ 0UZ ][ 0UZ ] * m[ 2UZ ][ 2UZ ] - m[ 2UZ ][ 0UZ ] * m[ 0UZ ][ 2UZ ] );
    d[ 1UZ ][ 2UZ ] = invDeterminant * ( m[ 0UZ ][ 2UZ ] * m[ 1UZ ][ 0UZ ] - m[ 1UZ ][ 2UZ ] * m[ 0UZ ][ 0UZ ] );

    d[ 2UZ ][ 0UZ ] = invDeterminant * ( m[ 1UZ ][ 0UZ ] * m[ 2UZ ][ 1UZ ] - m[ 2UZ ][ 0UZ ] * m[ 1UZ ][ 1UZ ] );
    d[ 2UZ ][ 1UZ ] = invDeterminant * ( m[ 0UZ ][ 1UZ ] * m[ 2UZ ][ 0UZ ] - m[ 2UZ ][ 1UZ ] * m[ 0UZ ][ 0UZ ] );
    d[ 2UZ ][ 2UZ ] = invDeterminant * ( m[ 0UZ ][ 0UZ ] * m[ 1UZ ][ 1UZ ] - m[ 1UZ ][ 0UZ ] * m[ 0UZ ][ 1UZ ] );
}

[[maybe_unused]] void GXMat3::Transpose ( GXMat3 const &sourceMatrix ) noexcept
{
    auto const &m = sourceMatrix._data;
    auto &d = _data;

    d[ 0UZ ][ 0UZ ] = m[ 0UZ ][ 0UZ ];
    d[ 0UZ ][ 1UZ ] = m[ 1UZ ][ 0UZ ];
    d[ 0UZ ][ 2UZ ] = m[ 2UZ ][ 0UZ ];

    d[ 1UZ ][ 0UZ ] = m[ 0UZ ][ 1UZ ];
    d[ 1UZ ][ 1UZ ] = m[ 1UZ ][ 1UZ ];
    d[ 1UZ ][ 2UZ ] = m[ 2UZ ][ 1UZ ];

    d[ 2UZ ][ 0UZ ] = m[ 0UZ ][ 2UZ ];
    d[ 2UZ ][ 1UZ ] = m[ 1UZ ][ 2UZ ];
    d[ 2UZ ][ 2UZ ] = m[ 2UZ ][ 2UZ ];
}

[[maybe_unused]] void GXMat3::ClearRotation ( GXMat3 const &sourceMatrix ) noexcept
{
    GXVec3 modelX {};
    GXVec3 modelY {};
    GXVec3 modelZ {};

    sourceMatrix.GetX ( modelX );
    sourceMatrix.GetY ( modelY );
    sourceMatrix.GetZ ( modelZ );

    GXVec3 tmp {};
    tmp.Multiply ( modelX, 1.0F / modelX.Length () );
    SetX ( tmp );

    tmp.Multiply ( modelY, 1.0F / modelY.Length () );
    SetY ( tmp );

    tmp.Multiply ( modelZ, 1.0F / modelZ.Length () );
    SetZ ( tmp );
}

[[maybe_unused]] void GXMat3::ClearRotation ( GXMat4 const &sourceMatrix ) noexcept
{
    GXVec3 modelX {};
    GXVec3 modelY {};
    GXVec3 modelZ {};

    sourceMatrix.GetX ( modelX );
    sourceMatrix.GetY ( modelY );
    sourceMatrix.GetZ ( modelZ );

    GXVec3 tmp {};
    tmp.Multiply ( modelX, 1.0F / modelX.Length () );
    SetX ( tmp );

    tmp.Multiply ( modelY, 1.0F / modelY.Length () );
    SetY ( tmp );

    tmp.Multiply ( modelZ, 1.0F / modelZ.Length () );
    SetZ ( tmp );
}

[[maybe_unused]] void GXMat3::SkewSymmetric ( GXVec3 const &base ) noexcept
{
    auto const &bData = base._data;
    auto &d = _data;

    d[ 0UZ ][ 0UZ ] = 0.0F;
    d[ 1UZ ][ 1UZ ] = 0.0F;
    d[ 2UZ ][ 2UZ ] = 0.0F;

    d[ 0UZ ][ 1UZ ] = -bData[ 2UZ ];
    d[ 0UZ ][ 2UZ ] = bData[ 1UZ ];

    d[ 1UZ ][ 0UZ ] = bData[ 2UZ ];
    d[ 1UZ ][ 2UZ ] = -bData[ 0UZ ];

    d[ 2UZ ][ 0UZ ] = -bData[ 1UZ ];
    d[ 2UZ ][ 1UZ ] = bData[ 0UZ ];
}

[[maybe_unused]] void GXMat3::Sum ( GXMat3 const &a, GXMat3 const &b ) noexcept
{
    auto const &aData = a._data;
    auto const &bData = b._data;
    auto &d = _data;

    d[ 0UZ ][ 0UZ ] = aData[ 0UZ ][ 0UZ ] + bData[ 0UZ ][ 0UZ ];
    d[ 0UZ ][ 1UZ ] = aData[ 0UZ ][ 1UZ ] + bData[ 0UZ ][ 1UZ ];
    d[ 0UZ ][ 2UZ ] = aData[ 0UZ ][ 2UZ ] + bData[ 0UZ ][ 2UZ ];

    d[ 1UZ ][ 0UZ ] = aData[ 1UZ ][ 0UZ ] + bData[ 1UZ ][ 0UZ ];
    d[ 1UZ ][ 1UZ ] = aData[ 1UZ ][ 1UZ ] + bData[ 1UZ ][ 1UZ ];
    d[ 1UZ ][ 2UZ ] = aData[ 1UZ ][ 2UZ ] + bData[ 1UZ ][ 2UZ ];

    d[ 2UZ ][ 0UZ ] = aData[ 2UZ ][ 0UZ ] + bData[ 2UZ ][ 0UZ ];
    d[ 2UZ ][ 1UZ ] = aData[ 2UZ ][ 1UZ ] + bData[ 2UZ ][ 1UZ ];
    d[ 2UZ ][ 2UZ ] = aData[ 2UZ ][ 2UZ ] + bData[ 2UZ ][ 2UZ ];
}

[[maybe_unused]] void GXMat3::Subtract ( GXMat3 const &a, GXMat3 const &b ) noexcept
{
    auto const &aData = a._data;
    auto const &bData = b._data;
    auto &d = _data;

    d[ 0UZ ][ 0UZ ] = aData[ 0UZ ][ 0UZ ] - bData[ 0UZ ][ 0UZ ];
    d[ 0UZ ][ 1UZ ] = aData[ 0UZ ][ 1UZ ] - bData[ 0UZ ][ 1UZ ];
    d[ 0UZ ][ 2UZ ] = aData[ 0UZ ][ 2UZ ] - bData[ 0UZ ][ 2UZ ];

    d[ 1UZ ][ 0UZ ] = aData[ 1UZ ][ 0UZ ] - bData[ 1UZ ][ 0UZ ];
    d[ 1UZ ][ 1UZ ] = aData[ 1UZ ][ 1UZ ] - bData[ 1UZ ][ 1UZ ];
    d[ 1UZ ][ 2UZ ] = aData[ 1UZ ][ 2UZ ] - bData[ 1UZ ][ 2UZ ];

    d[ 2UZ ][ 0UZ ] = aData[ 2UZ ][ 0UZ ] - bData[ 2UZ ][ 0UZ ];
    d[ 2UZ ][ 1UZ ] = aData[ 2UZ ][ 1UZ ] - bData[ 2UZ ][ 1UZ ];
    d[ 2UZ ][ 2UZ ] = aData[ 2UZ ][ 2UZ ] - bData[ 2UZ ][ 2UZ ];
}

[[maybe_unused]] void GXMat3::Multiply ( GXMat3 const &a, float factor ) noexcept
{
    auto const &aData = a._data;
    auto &d = _data;

    d[ 0UZ ][ 0UZ ] = aData[ 0UZ ][ 0UZ ] * factor;
    d[ 0UZ ][ 1UZ ] = aData[ 0UZ ][ 1UZ ] * factor;
    d[ 0UZ ][ 2UZ ] = aData[ 0UZ ][ 2UZ ] * factor;

    d[ 1UZ ][ 0UZ ] = aData[ 1UZ ][ 0UZ ] * factor;
    d[ 1UZ ][ 1UZ ] = aData[ 1UZ ][ 1UZ ] * factor;
    d[ 1UZ ][ 2UZ ] = aData[ 1UZ ][ 2UZ ] * factor;

    d[ 2UZ ][ 0UZ ] = aData[ 2UZ ][ 0UZ ] * factor;
    d[ 2UZ ][ 1UZ ] = aData[ 2UZ ][ 1UZ ] * factor;
    d[ 2UZ ][ 2UZ ] = aData[ 2UZ ][ 2UZ ] * factor;
}

//----------------------------------------------------------------------------------------------------------------------

constexpr GXMat4 GXMat4::IDENTITY = GXMat4 (
    1.0F, 0.0F, 0.0F, 0.0F,
    0.0F, 1.0F, 0.0F, 0.0F,
    0.0F, 0.0F, 1.0F, 0.0F,
    0.0F, 0.0F, 0.0F, 1.0F
);

[[maybe_unused]] void GXMat4::SetRotation ( GXQuat const &quaternion ) noexcept
{
    auto const &qData = quaternion._data;

    float const rr = qData[ 0UZ ] * qData[ 0UZ ];
    float const ra2 = qData[ 0UZ ] * qData[ 1UZ ] * 2.0F;
    float const rb2 = qData[ 0UZ ] * qData[ 2UZ ] * 2.0F;
    float const rc2 = qData[ 0UZ ] * qData[ 3UZ ] * 2.0F;

    float const aa = qData[ 1UZ ] * qData[ 1UZ ];
    float const ab2 = qData[ 1UZ ] * qData[ 2UZ ] * 2.0F;
    float const ac2 = qData[ 1UZ ] * qData[ 3UZ ] * 2.0F;

    float const bb = qData[ 2UZ ] * qData[ 2UZ ];
    float const bc2 = qData[ 2UZ ] * qData[ 3UZ ] * 2.0F;

    float const cc = qData[ 3UZ ] * qData[ 3UZ ];

    float const inverseSquaredLength = 1.0F / ( rr + aa + bb + cc );
    auto &d = _data;

    d[ 0UZ ][ 0UZ ] = inverseSquaredLength * ( rr + aa - bb - cc );
    d[ 0UZ ][ 1UZ ] = inverseSquaredLength * ( rc2 + ab2 );
    d[ 0UZ ][ 2UZ ] = inverseSquaredLength * ( ac2 - rb2 );

    d[ 1UZ ][ 0UZ ] = inverseSquaredLength * ( ab2 - rc2 );
    d[ 1UZ ][ 1UZ ] = inverseSquaredLength * ( rr - aa + bb - cc );
    d[ 1UZ ][ 2UZ ] = inverseSquaredLength * ( ra2 + bc2 );

    d[ 2UZ ][ 0UZ ] = inverseSquaredLength * ( rb2 + ac2 );
    d[ 2UZ ][ 1UZ ] = inverseSquaredLength * ( bc2 - ra2 );
    d[ 2UZ ][ 2UZ ] = inverseSquaredLength * ( rr - aa - bb + cc );
}

[[maybe_unused]] void GXMat4::SetRotationFast ( GXQuat const &quaternion ) noexcept
{
    auto const &qData = quaternion._data;

    float const rr = qData[ 0UZ ] * qData[ 0UZ ];
    float const ra2 = qData[ 0UZ ] * qData[ 1UZ ] * 2.0F;
    float const rb2 = qData[ 0UZ ] * qData[ 2UZ ] * 2.0F;
    float const rc2 = qData[ 0UZ ] * qData[ 3UZ ] * 2.0F;

    float const aa = qData[ 1UZ ] * qData[ 1UZ ];
    float const ab2 = qData[ 1UZ ] * qData[ 2UZ ] * 2.0F;
    float const ac2 = qData[ 1UZ ] * qData[ 3UZ ] * 2.0F;

    float const bb = qData[ 2UZ ] * qData[ 2UZ ];
    float const bc2 = qData[ 2UZ ] * qData[ 3UZ ] * 2.0F;

    float const cc = qData[ 3UZ ] * qData[ 3UZ ];

    auto &d = _data;

    d[ 0UZ ][ 0UZ ] = rr + aa - bb - cc;
    d[ 0UZ ][ 1UZ ] = rc2 + ab2;
    d[ 0UZ ][ 2UZ ] = ac2 - rb2;

    d[ 1UZ ][ 0UZ ] = ab2 - rc2;
    d[ 1UZ ][ 1UZ ] = rr - aa + bb - cc;
    d[ 1UZ ][ 2UZ ] = ra2 + bc2;

    d[ 2UZ ][ 0UZ ] = rb2 + ac2;
    d[ 2UZ ][ 1UZ ] = bc2 - ra2;
    d[ 2UZ ][ 2UZ ] = rr - aa - bb + cc;
}

[[maybe_unused]] void GXMat4::SetOrigin ( GXVec3 const &origin ) noexcept
{
    SetW ( origin );
}

[[maybe_unused]] void GXMat4::From ( GXQuat const &quaternion, GXVec3 const &origin ) noexcept
{
    SetRotation ( quaternion );
    SetOrigin ( origin );

    auto &d = _data;

    d[ 0UZ ][ 3UZ ] = 0.0F;
    d[ 1UZ ][ 3UZ ] = 0.0F;
    d[ 2UZ ][ 3UZ ] = 0.0F;
    d[ 3UZ ][ 3UZ ] = 1.0F;
}

[[maybe_unused]] void GXMat4::From ( GXMat3 const &rotation, GXVec3 const &origin ) noexcept
{
    GXVec3 tmp {};
    rotation.GetX ( tmp );
    SetX ( tmp );

    rotation.GetY ( tmp );
    SetY ( tmp );

    rotation.GetZ ( tmp );
    SetZ ( tmp );

    SetW ( origin );

    auto &d = _data;

    d[ 0UZ ][ 3UZ ] = 0.0F;
    d[ 1UZ ][ 3UZ ] = 0.0F;
    d[ 2UZ ][ 3UZ ] = 0.0F;
    d[ 3UZ ][ 3UZ ] = 1.0F;
}

[[maybe_unused]] void GXMat4::From ( GXVec3 const &zDirection, GXVec3 const &origin ) noexcept
{
    GXVec3 xAxis {};
    GXVec3 yAxis {};

    if ( std::abs ( zDirection.DotProduct ( GXVec3::RIGHT ) ) < 0.5F )
    {
        GXVec3 tmp {};
        tmp.CrossProduct ( zDirection, GXVec3::RIGHT );
        xAxis.CrossProduct ( tmp, zDirection );
        xAxis.Normalize ();
        yAxis.CrossProduct ( zDirection, xAxis );
    }
    else
    {
        GXVec3 tmp {};
        tmp.CrossProduct ( zDirection, GXVec3::UP );
        yAxis.CrossProduct ( zDirection, tmp );
        yAxis.Normalize ();
        xAxis.CrossProduct ( yAxis, zDirection );
    }

    SetX ( xAxis );
    SetY ( yAxis );
    SetZ ( zDirection );
    SetW ( origin );

    auto &d = _data;

    d[ 0UZ ][ 3UZ ] = 0.0F;
    d[ 1UZ ][ 3UZ ] = 0.0F;
    d[ 2UZ ][ 3UZ ] = 0.0F;
    d[ 3UZ ][ 3UZ ] = 1.0F;
}

[[maybe_unused]] void GXMat4::FromFast ( GXQuat const &quaternion, GXVec3 const &origin ) noexcept
{
    SetRotationFast ( quaternion );
    SetOrigin ( origin );

    auto &d = _data;

    d[ 0UZ ][ 3UZ ] = 0.0F;
    d[ 1UZ ][ 3UZ ] = 0.0F;
    d[ 2UZ ][ 3UZ ] = 0.0F;
    d[ 3UZ ][ 3UZ ] = 1.0F;
}

[[maybe_unused]] void GXMat4::SetX ( GXVec3 const &x ) noexcept
{
    std::memcpy ( _data, &x, sizeof ( GXVec3 ) );
}

[[maybe_unused]] void GXMat4::GetX ( GXVec3 &x ) const noexcept
{
    std::memcpy ( &x, _data, sizeof ( GXVec3 ) );
}

[[maybe_unused]] void GXMat4::SetY ( GXVec3 const &y ) noexcept
{
    std::memcpy ( _data + 1UZ, &y, sizeof ( GXVec3 ) );
}

[[maybe_unused]] void GXMat4::GetY ( GXVec3 &y ) const noexcept
{
    std::memcpy ( &y, _data + 1UZ, sizeof ( GXVec3 ) );
}

[[maybe_unused]] void GXMat4::SetZ ( GXVec3 const &z ) noexcept
{
    std::memcpy ( _data + 2UZ, &z, sizeof ( GXVec3 ) );
}

[[maybe_unused]] void GXMat4::GetZ ( GXVec3 &z ) const noexcept
{
    std::memcpy ( &z, _data + 2UZ, sizeof ( GXVec3 ) );
}

[[maybe_unused]] void GXMat4::SetW ( GXVec3 const &w ) noexcept
{
    std::memcpy ( _data + 3UZ, &w, sizeof ( GXVec3 ) );
}

[[maybe_unused]] void GXMat4::GetW ( GXVec3 &w ) const noexcept
{
    std::memcpy ( &w, _data + 3UZ, sizeof ( GXVec3 ) );
}

[[maybe_unused]] GXVec3 const &GXMat4::Right () const noexcept
{
    return *reinterpret_cast<GXVec3 const *> ( _data );
}

[[maybe_unused]] GXVec3 &GXMat4::Right () noexcept
{
    return *reinterpret_cast<GXVec3 *> ( _data );
}

[[maybe_unused]] GXVec3 const &GXMat4::Up () const noexcept
{
    return *reinterpret_cast<GXVec3 const *> ( _data[ 1UZ ] );
}

[[maybe_unused]] GXVec3 &GXMat4::Up () noexcept
{
    return *reinterpret_cast<GXVec3 *> ( _data[ 1UZ ] );
}

[[maybe_unused]] GXVec3 const &GXMat4::Forward () const noexcept
{
    return *reinterpret_cast<GXVec3 const *> ( _data[ 2UZ ] );
}

[[maybe_unused]] GXVec3 &GXMat4::Forward () noexcept
{
    return *reinterpret_cast<GXVec3 *> ( _data[ 2UZ ] );
}

[[maybe_unused]] GXVec3 const &GXMat4::Location () const noexcept
{
    return *reinterpret_cast<GXVec3 const *> ( _data[ 3UZ ] );
}

[[maybe_unused]] GXVec3 &GXMat4::Location () noexcept
{
    return *reinterpret_cast<GXVec3 *> ( _data[ 3UZ ] );
}

[[maybe_unused]] void GXMat4::Identity () noexcept
{
    auto &d = _data;

    d[ 0UZ ][ 1UZ ] = 0.0F;
    d[ 0UZ ][ 2UZ ] = 0.0F;
    d[ 0UZ ][ 3UZ ] = 0.0F;
    d[ 1UZ ][ 0UZ ] = 0.0F;
    d[ 1UZ ][ 2UZ ] = 0.0F;
    d[ 1UZ ][ 3UZ ] = 0.0F;
    d[ 2UZ ][ 0UZ ] = 0.0F;
    d[ 2UZ ][ 1UZ ] = 0.0F;
    d[ 2UZ ][ 3UZ ] = 0.0F;
    d[ 3UZ ][ 0UZ ] = 0.0F;
    d[ 3UZ ][ 1UZ ] = 0.0F;
    d[ 3UZ ][ 2UZ ] = 0.0F;

    d[ 0UZ ][ 0UZ ] = 1.0F;
    d[ 1UZ ][ 1UZ ] = 1.0F;
    d[ 2UZ ][ 2UZ ] = 1.0F;
    d[ 3UZ ][ 3UZ ] = 1.0F;
}

[[maybe_unused]] void GXMat4::Translation ( float x, float y, float z ) noexcept
{
    auto &d = _data;

    d[ 0UZ ][ 1UZ ] = 0.0F;
    d[ 0UZ ][ 2UZ ] = 0.0F;
    d[ 0UZ ][ 3UZ ] = 0.0F;
    d[ 1UZ ][ 0UZ ] = 0.0F;
    d[ 1UZ ][ 2UZ ] = 0.0F;
    d[ 1UZ ][ 3UZ ] = 0.0F;
    d[ 2UZ ][ 0UZ ] = 0.0F;
    d[ 2UZ ][ 1UZ ] = 0.0F;
    d[ 2UZ ][ 3UZ ] = 0.0F;

    d[ 0UZ ][ 0UZ ] = 1.0F;
    d[ 1UZ ][ 1UZ ] = 1.0F;
    d[ 2UZ ][ 2UZ ] = 1.0F;
    d[ 3UZ ][ 3UZ ] = 1.0F;

    d[ 3UZ ][ 0UZ ] = x;
    d[ 3UZ ][ 1UZ ] = y;
    d[ 3UZ ][ 2UZ ] = z;
}

[[maybe_unused]] void GXMat4::Translation ( GXVec3 const &location ) noexcept
{
    auto &d = _data;

    d[ 0UZ ][ 1UZ ] = 0.0F;
    d[ 0UZ ][ 2UZ ] = 0.0F;
    d[ 0UZ ][ 3UZ ] = 0.0F;
    d[ 1UZ ][ 0UZ ] = 0.0F;
    d[ 1UZ ][ 2UZ ] = 0.0F;
    d[ 1UZ ][ 3UZ ] = 0.0F;
    d[ 2UZ ][ 0UZ ] = 0.0F;
    d[ 2UZ ][ 1UZ ] = 0.0F;
    d[ 2UZ ][ 3UZ ] = 0.0F;

    d[ 0UZ ][ 0UZ ] = 1.0F;
    d[ 1UZ ][ 1UZ ] = 1.0F;
    d[ 2UZ ][ 2UZ ] = 1.0F;
    d[ 3UZ ][ 3UZ ] = 1.0F;

    std::memcpy ( d[ 3UZ ], location._data, sizeof ( location ) );
}

[[maybe_unused]] void GXMat4::TranslateTo ( float x, float y, float z ) noexcept
{
    GXVec3 origin ( x, y, z );
    SetW ( origin );
}

[[maybe_unused]] void GXMat4::TranslateTo ( GXVec3 const &location ) noexcept
{
    SetW ( location );
}

[[maybe_unused]] void GXMat4::RotationX ( float angle ) noexcept
{
    auto &d = _data;

    d[ 0UZ ][ 1UZ ] = 0.0F;
    d[ 0UZ ][ 2UZ ] = 0.0F;
    d[ 1UZ ][ 0UZ ] = 0.0F;
    d[ 2UZ ][ 0UZ ] = 0.0F;

    float const c = std::cos ( angle );
    float const s = std::sin ( angle );

    d[ 1UZ ][ 1UZ ] = c;
    d[ 1UZ ][ 2UZ ] = s;
    d[ 2UZ ][ 1UZ ] = -s;
    d[ 2UZ ][ 2UZ ] = c;

    d[ 0UZ ][ 0UZ ] = 1.0F;

    d[ 3UZ ][ 3UZ ] = 1.0F;
    d[ 3UZ ][ 0UZ ] = 0.0F;
    d[ 3UZ ][ 1UZ ] = 0.0F;
    d[ 3UZ ][ 2UZ ] = 0.0F;
    d[ 0UZ ][ 3UZ ] = 0.0F;
    d[ 1UZ ][ 3UZ ] = 0.0F;
    d[ 2UZ ][ 3UZ ] = 0.0F;
}

[[maybe_unused]] void GXMat4::RotationY ( float angle ) noexcept
{
    auto &d = _data;

    d[ 0UZ ][ 1UZ ] = 0.0F;
    d[ 1UZ ][ 0UZ ] = 0.0F;
    d[ 1UZ ][ 2UZ ] = 0.0F;
    d[ 2UZ ][ 1UZ ] = 0.0F;

    float const c = std::cos ( angle );
    float const s = std::sin ( angle );

    d[ 0UZ ][ 0UZ ] = c;
    d[ 0UZ ][ 2UZ ] = -s;
    d[ 2UZ ][ 0UZ ] = s;
    d[ 2UZ ][ 2UZ ] = c;

    d[ 1UZ ][ 1UZ ] = 1.0F;

    d[ 3UZ ][ 3UZ ] = 1.0F;
    d[ 3UZ ][ 0UZ ] = 0.0F;
    d[ 3UZ ][ 1UZ ] = 0.0F;
    d[ 3UZ ][ 2UZ ] = 0.0F;
    d[ 0UZ ][ 3UZ ] = 0.0F;
    d[ 1UZ ][ 3UZ ] = 0.0F;
    d[ 2UZ ][ 3UZ ] = 0.0F;
}

[[maybe_unused]] void GXMat4::RotationZ ( float angle ) noexcept
{
    auto &d = _data;

    d[ 0UZ ][ 2UZ ] = 0.0F;
    d[ 1UZ ][ 2UZ ] = 0.0F;
    d[ 2UZ ][ 0UZ ] = 0.0F;
    d[ 2UZ ][ 1UZ ] = 0.0F;

    float const c = std::cos ( angle );
    float const s = std::sin ( angle );

    d[ 0UZ ][ 0UZ ] = c;
    d[ 0UZ ][ 1UZ ] = s;
    d[ 1UZ ][ 0UZ ] = -s;
    d[ 1UZ ][ 1UZ ] = c;

    d[ 2UZ ][ 2UZ ] = 1.0F;

    d[ 3UZ ][ 3UZ ] = 1.0F;
    d[ 3UZ ][ 0UZ ] = 0.0F;
    d[ 3UZ ][ 1UZ ] = 0.0F;
    d[ 3UZ ][ 2UZ ] = 0.0F;
    d[ 0UZ ][ 3UZ ] = 0.0F;
    d[ 1UZ ][ 3UZ ] = 0.0F;
    d[ 2UZ ][ 3UZ ] = 0.0F;
}

[[maybe_unused]] void GXMat4::RotationXY ( float pitchRadians, float yawRadians ) noexcept
{
    GXMat4 x {};
    x.RotationX ( pitchRadians );

    GXMat4 y {};
    y.RotationY ( yawRadians );

    Multiply ( x, y );
}

[[maybe_unused]] void GXMat4::RotationXYZ ( float pitchRadians, float yawRadians, float rollRadians ) noexcept
{
    GXMat4 x {};
    x.RotationX ( pitchRadians );

    GXMat4 y {};
    y.RotationY ( yawRadians );

    GXMat4 z {};
    z.RotationZ ( rollRadians );

    GXMat4 temp {};
    temp.Multiply ( x, y );

    Multiply ( temp, z );
}

[[maybe_unused]] void GXMat4::ClearRotation ( GXMat3 const &sourceMatrix ) noexcept
{
    GXVec3 modelX {};
    GXVec3 modelY {};
    GXVec3 modelZ {};

    sourceMatrix.GetX ( modelX );
    sourceMatrix.GetY ( modelY );
    sourceMatrix.GetZ ( modelZ );

    GXVec3 tmp {};
    tmp.Multiply ( modelX, 1.0F / modelX.Length () );
    SetX ( tmp );

    tmp.Multiply ( modelY, 1.0F / modelY.Length () );
    SetY ( tmp );

    tmp.Multiply ( modelZ, 1.0F / modelZ.Length () );
    SetZ ( tmp );

    auto &d = _data;

    d[ 0UZ ][ 3UZ ] = 0.0F;
    d[ 1UZ ][ 3UZ ] = 0.0F;
    d[ 2UZ ][ 3UZ ] = 0.0F;
    d[ 3UZ ][ 0UZ ] = 0.0F;
    d[ 3UZ ][ 1UZ ] = 0.0F;
    d[ 3UZ ][ 2UZ ] = 0.0F;

    d[ 3UZ ][ 3UZ ] = 1.0F;
}

[[maybe_unused]] void GXMat4::ClearRotation ( GXMat4 const &sourceMatrix ) noexcept
{
    GXVec3 modelX {};
    GXVec3 modelY {};
    GXVec3 modelZ {};

    sourceMatrix.GetX ( modelX );
    sourceMatrix.GetY ( modelY );
    sourceMatrix.GetZ ( modelZ );

    GXVec3 tmp {};
    tmp.Multiply ( modelX, 1.0F / modelX.Length () );
    SetX ( tmp );

    tmp.Multiply ( modelY, 1.0F / modelY.Length () );
    SetY ( tmp );

    tmp.Multiply ( modelZ, 1.0F / modelZ.Length () );
    SetZ ( tmp );

    auto &d = _data;

    d[ 0UZ ][ 3UZ ] = 0.0F;
    d[ 1UZ ][ 3UZ ] = 0.0F;
    d[ 2UZ ][ 3UZ ] = 0.0F;
    d[ 3UZ ][ 0UZ ] = 0.0F;
    d[ 3UZ ][ 1UZ ] = 0.0F;
    d[ 3UZ ][ 2UZ ] = 0.0F;

    d[ 3UZ ][ 3UZ ] = 1.0F;
}

[[maybe_unused]] void GXMat4::Scale ( float x, float y, float z ) noexcept
{
    auto &d = _data;

    d[ 0UZ ][ 0UZ ] = x;
    d[ 1UZ ][ 1UZ ] = y;
    d[ 2UZ ][ 2UZ ] = z;

    d[ 3UZ ][ 3UZ ] = 1.0F;

    d[ 0UZ ][ 1UZ ] = 0.0F;
    d[ 0UZ ][ 2UZ ] = 0.0F;
    d[ 1UZ ][ 0UZ ] = 0.0F;
    d[ 1UZ ][ 2UZ ] = 0.0F;
    d[ 2UZ ][ 0UZ ] = 0.0F;
    d[ 2UZ ][ 1UZ ] = 0.0F;
    d[ 3UZ ][ 0UZ ] = 0.0F;
    d[ 3UZ ][ 1UZ ] = 0.0F;
    d[ 3UZ ][ 2UZ ] = 0.0F;
    d[ 0UZ ][ 3UZ ] = 0.0F;
    d[ 1UZ ][ 3UZ ] = 0.0F;
    d[ 2UZ ][ 3UZ ] = 0.0F;
}

[[maybe_unused]] void GXMat4::ClearScale ( GXVec3 &scale ) const noexcept
{
    GXVec3 alpha {};

    GetX ( alpha );
    scale._data[ 0UZ ] = alpha.Length ();

    GetY ( alpha );
    scale._data[ 1UZ ] = alpha.Length ();

    GetZ ( alpha );
    scale._data[ 2UZ ] = alpha.Length ();
}

//----------------------------------------------------------------------------------------------------------------------

[[maybe_unused]] void GXAABB::Empty () noexcept
{
    _vertices = 0u;

    _min = GXVec3 ( FLT_MAX, FLT_MAX, FLT_MAX );
    _max = GXVec3 ( -FLT_MAX, -FLT_MAX, -FLT_MAX );
}

[[maybe_unused]] void GXAABB::Transform ( GXAABB &bounds, GXMat4 const &transform ) const noexcept
{
    auto const &minData = _min._data;
    auto const &maxData = _max._data;

    GXVec3 const verticesLocal[] =
    {
        GXVec3 ( minData[ 0UZ ], minData[ 1UZ ], minData[ 2UZ ] ),
        GXVec3 ( maxData[ 0UZ ], minData[ 1UZ ], minData[ 2UZ ] ),
        GXVec3 ( maxData[ 0UZ ], minData[ 1UZ ], maxData[ 2UZ ] ),
        GXVec3 ( minData[ 0UZ ], minData[ 1UZ ], maxData[ 2UZ ] ),
        GXVec3 ( minData[ 0UZ ], maxData[ 1UZ ], minData[ 2UZ ] ),
        GXVec3 ( maxData[ 0UZ ], maxData[ 1UZ ], minData[ 2UZ ] ),
        GXVec3 ( maxData[ 0UZ ], maxData[ 1UZ ], maxData[ 2UZ ] ),
        GXVec3 ( minData[ 0UZ ], maxData[ 1UZ ], maxData[ 2UZ ] )
    };

    bounds.Empty ();

    for ( auto const &v : verticesLocal )
    {
        GXVec3 vertex {};
        transform.MultiplyAsPoint ( vertex, v );
        bounds.AddVertex ( vertex );
    }
}

[[maybe_unused]] void GXAABB::AddVertex ( GXVec3 const &vertex ) noexcept
{
    auto const &vData = vertex._data;
    AddVertex ( vData[ 0UZ ], vData[ 1UZ ], vData[ 2UZ ] );
}

[[maybe_unused]] void GXAABB::AddVertex ( float x, float y, float z ) noexcept
{
    auto &minData = _min._data;
    auto &maxData = _max._data;

    if ( _vertices > UINT8_C ( 1 ) )
    {
        if ( minData[ 0UZ ] > x )
            minData[ 0UZ ] = x;
        else if ( maxData[ 0UZ ] < x )
            maxData[ 0UZ ] = x;

        if ( minData[ 1UZ ] > y )
            minData[ 1UZ ] = y;
        else if ( maxData[ 1UZ ] < y )
            maxData[ 1UZ ] = y;

        if ( minData[ 2UZ ] > z )
            minData[ 2UZ ] = z;
        else if ( maxData[ 2UZ ] < z )
            maxData[ 2UZ ] = z;

        return;
    }

    if ( _vertices == UINT8_C ( 0 ) )
    {
        _vertices = UINT8_C ( 1 );
        _min.Init ( x, y, z );
        return;
    }

    _vertices += static_cast<uint8_t> ( _vertices < std::numeric_limits<uint8_t>::max () );

    if ( minData[ 0UZ ] > x )
    {
        maxData[ 0UZ ] = minData[ 0UZ ];
        minData[ 0UZ ] = x;
    }
    else
    {
        maxData[ 0UZ ] = x;
    }

    if ( minData[ 1UZ ] > y )
    {
        maxData[ 1UZ ] = minData[ 1UZ ];
        minData[ 1UZ ] = y;
    }
    else
    {
        maxData[ 1UZ ] = y;
    }

    if ( minData[ 2UZ ] <= z )
    {
        maxData[ 2UZ ] = z;
        return;
    }

    maxData[ 2UZ ] = minData[ 2UZ ];
    minData[ 2UZ ] = z;
}

[[maybe_unused]] void GXAABB::GetCenter ( GXVec3 &center ) const noexcept
{
    GXVec3 cases[] = { GXVec3::ZERO, _min };
    GXVec3 &c = cases[ 0UZ ];
    c.Sum ( _min, _max );
    c.Multiply ( c, 0.5F );
    center = cases[ static_cast<uint32_t> ( _vertices == UINT8_C ( 1 ) ) ];
}

[[maybe_unused]] float GXAABB::GetWidth () const noexcept
{
    if ( _vertices < UINT8_C ( 2 ) )
        return -1.0F;

    return _max._data[ 0UZ ] - _min._data[ 0UZ ];
}

[[maybe_unused]] float GXAABB::GetHeight () const noexcept
{
    if ( _vertices < UINT8_C ( 2 ) )
        return -1.0F;

    return _max._data[ 1UZ ] - _min._data[ 1UZ ];
}

[[maybe_unused]] float GXAABB::GetDepth () const noexcept
{
    if ( _vertices < UINT8_C ( 2 ) )
        return -1.0F;

    return _max._data[ 2UZ ] - _min._data[ 2UZ ];
}

[[maybe_unused]] float GXAABB::GetSphereRadius () const noexcept
{
    GXVec3 center {};
    GetCenter ( center );
    return center.Distance ( _min );
}

//----------------------------------------------------------------------------------------------------------------------

[[maybe_unused]] void GXPlane::From ( GXVec3 const &pointA, GXVec3 const &pointB, GXVec3 const &pointC ) noexcept
{
    GXVec3 ab {};
    ab.Subtract ( pointB, pointA );

    GXVec3 ac {};
    ac.Subtract ( pointC, pointA );

    GXVec3 normal {};
    normal.CrossProduct ( ab, ac );
    normal.Normalize ();

    _a = normal._data[ 0UZ ];
    _b = normal._data[ 1UZ ];
    _c = normal._data[ 2UZ ];
    _d = -normal.DotProduct ( pointA );
}

[[maybe_unused]] void GXPlane::FromLineToPoint ( GXVec3 const &lineStart,
    GXVec3 const &lineEnd,
    GXVec3 const &point
) noexcept
{
    GXVec3 startToPoint {};
    startToPoint.Subtract ( point, lineStart );

    GXVec3 startToEnd {};
    startToEnd.Subtract ( lineEnd, lineStart );

    GXVec3 tempCross {};
    tempCross.CrossProduct ( startToEnd, startToPoint );

    GXVec3 normal {};
    normal.CrossProduct ( tempCross, startToEnd );

    _a = normal._data[ 0UZ ];
    _b = normal._data[ 1UZ ];
    _c = normal._data[ 2UZ ];
    _d = -_a * lineStart._data[ 0UZ ] - _b * lineStart._data[ 1UZ ] - _c * lineStart._data[ 2UZ ];

    if ( ClassifyVertex ( point ) == eGXPlaneClassifyVertex::Behind )
    {
        Flip ();
    }
}

[[maybe_unused]] void GXPlane::Normalize () noexcept
{
    float const inverseLength = 1.0F / std::sqrt ( _a * _a + _b * _b + _c * _c );

    _a *= inverseLength;
    _b *= inverseLength;
    _c *= inverseLength;
    _d *= inverseLength;
}

[[maybe_unused]] void GXPlane::Flip () noexcept
{
    _a = -_a;
    _b = -_b;
    _c = -_c;
    _d = -_d;
}

[[maybe_unused]] eGXPlaneClassifyVertex GXPlane::ClassifyVertex ( GXVec3 const &vertex ) const noexcept
{
    return ClassifyVertex ( vertex._data[ 0UZ ], vertex._data[ 1UZ ], vertex._data[ 2UZ ] );
}

[[maybe_unused]] eGXPlaneClassifyVertex GXPlane::ClassifyVertex ( float x, float y, float z ) const noexcept
{
    float const test = _a * x + _b * y + _c * z + _d;

    if ( test < 0.0F )
        return eGXPlaneClassifyVertex::Behind;

    return test > 0.0F ? eGXPlaneClassifyVertex::InFront : eGXPlaneClassifyVertex::On;
}

//----------------------------------------------------------------------------------------------------------------------

// NOLINTNEXTLINE
[[maybe_unused]] GXProjectionClipPlanes::GXProjectionClipPlanes ( GXMat4 const &src ) noexcept
{
    From ( src );
}

[[maybe_unused]] void GXProjectionClipPlanes::From ( GXMat4 const &src ) noexcept
{
    auto const &m = src._data;
    auto &planes = _planes;

    // Left clipping plane
    GXPlane &p0 = planes[ 0UZ ];
    p0._a = m[ 0UZ ][ 3UZ ] + m[ 0UZ ][ 0UZ ];
    p0._b = m[ 1UZ ][ 3UZ ] + m[ 1UZ ][ 0UZ ];
    p0._c = m[ 2UZ ][ 3UZ ] + m[ 2UZ ][ 0UZ ];
    p0._d = m[ 3UZ ][ 3UZ ] + m[ 3UZ ][ 0UZ ];

    // Right clipping plane
    GXPlane &p1 = planes[ 1UZ ];
    p1._a = m[ 0UZ ][ 3UZ ] - m[ 0UZ ][ 0UZ ];
    p1._b = m[ 1UZ ][ 3UZ ] - m[ 1UZ ][ 0UZ ];
    p1._c = m[ 2UZ ][ 3UZ ] - m[ 2UZ ][ 0UZ ];
    p1._d = m[ 3UZ ][ 3UZ ] - m[ 3UZ ][ 0UZ ];

    // Top clipping plane
    GXPlane &p2 = planes[ 2UZ ];
    p2._a = m[ 0UZ ][ 3UZ ] - m[ 0UZ ][ 1UZ ];
    p2._b = m[ 1UZ ][ 3UZ ] - m[ 1UZ ][ 1UZ ];
    p2._c = m[ 2UZ ][ 3UZ ] - m[ 2UZ ][ 1UZ ];
    p2._d = m[ 3UZ ][ 3UZ ] - m[ 3UZ ][ 1UZ ];

    // Bottom clipping plane
    GXPlane &p3 = planes[ 3UZ ];
    p3._a = m[ 0UZ ][ 3UZ ] + m[ 0UZ ][ 1UZ ];
    p3._b = m[ 1UZ ][ 3UZ ] + m[ 1UZ ][ 1UZ ];
    p3._c = m[ 2UZ ][ 3UZ ] + m[ 2UZ ][ 1UZ ];
    p3._d = m[ 3UZ ][ 3UZ ] + m[ 3UZ ][ 1UZ ];

    // Near clipping plane
    GXPlane &p4 = planes[ 4UZ ];
    p4._a = m[ 0UZ ][ 3UZ ] + m[ 0UZ ][ 2UZ ];
    p4._b = m[ 1UZ ][ 3UZ ] + m[ 1UZ ][ 2UZ ];
    p4._c = m[ 2UZ ][ 3UZ ] + m[ 2UZ ][ 2UZ ];
    p4._d = m[ 3UZ ][ 3UZ ] + m[ 3UZ ][ 2UZ ];

    // Far clipping plane
    GXPlane &p5 = planes[ 5UZ ];
    p5._a = m[ 0UZ ][ 3UZ ] - m[ 0UZ ][ 2UZ ];
    p5._b = m[ 1UZ ][ 3UZ ] - m[ 1UZ ][ 2UZ ];
    p5._c = m[ 2UZ ][ 3UZ ] - m[ 2UZ ][ 2UZ ];
    p5._d = m[ 3UZ ][ 3UZ ] - m[ 3UZ ][ 2UZ ];
}

[[maybe_unused]] bool GXProjectionClipPlanes::IsVisible ( GXAABB const &bounds ) const noexcept
{
    auto const &minData = bounds._min._data;
    auto const &maxData = bounds._max._data;

    uint8_t flags = PlaneTest ( minData[ 0UZ ], minData[ 1UZ ], minData[ 2UZ ] );
    flags &= PlaneTest ( minData[ 0UZ ], maxData[ 1UZ ], minData[ 2UZ ] );
    flags &= PlaneTest ( maxData[ 0UZ ], maxData[ 1UZ ], minData[ 2UZ ] );
    flags &= PlaneTest ( maxData[ 0UZ ], minData[ 1UZ ], minData[ 2UZ ] );

    flags &= PlaneTest ( minData[ 0UZ ], minData[ 1UZ ], maxData[ 2UZ ] );
    flags &= PlaneTest ( minData[ 0UZ ], maxData[ 1UZ ], maxData[ 2UZ ] );
    flags &= PlaneTest ( maxData[ 0UZ ], maxData[ 1UZ ], maxData[ 2UZ ] );
    flags &= PlaneTest ( maxData[ 0UZ ], minData[ 1UZ ], maxData[ 2UZ ] );

    return flags == 0U;
}

[[maybe_unused]] uint8_t GXProjectionClipPlanes::PlaneTest ( float x, float y, float z ) const noexcept
{
    constexpr uint8_t const masks[] =
    {
        UINT8_C ( 0b0000'0001 ),
        UINT8_C ( 0b0000'0010 ),
        UINT8_C ( 0b0000'0100 ),
        UINT8_C ( 0b0000'1000 ),
        UINT8_C ( 0b0001'0000 ),
        UINT8_C ( 0b0010'0000 )
    };

    uint8_t result = UINT8_C ( 0 );
    auto const &planes = _planes;
    constexpr size_t count = std::size ( masks );

    for ( size_t i = 0UZ; i < count; ++i )
    {
        if ( planes[ i ].ClassifyVertex ( x, y, z ) == eGXPlaneClassifyVertex::Behind )
        {
            result |= masks[ i ];
        }
    }

    return result;
}

//----------------------------------------------------------------------------------------------------------------------

// NOLINTNEXTLINE
[[maybe_unused]] GXProjectionInfiniteFarClipPlanes::GXProjectionInfiniteFarClipPlanes ( GXMat4 const &src ) noexcept
{
    From ( src );
}

[[maybe_unused]] void GXProjectionInfiniteFarClipPlanes::From ( GXMat4 const &src ) noexcept
{
    auto const &m = src._data;
    auto &planes = _planes;

    // Left clipping plane
    GXPlane &p0 = planes[ 0UZ ];
    p0._a = m[ 0UZ ][ 3UZ ] + m[ 0UZ ][ 0UZ ];
    p0._b = m[ 1UZ ][ 3UZ ] + m[ 1UZ ][ 0UZ ];
    p0._c = m[ 2UZ ][ 3UZ ] + m[ 2UZ ][ 0UZ ];
    p0._d = m[ 3UZ ][ 3UZ ] + m[ 3UZ ][ 0UZ ];

    // Right clipping plane
    GXPlane &p1 = planes[ 1UZ ];
    p1._a = m[ 0UZ ][ 3UZ ] - m[ 0UZ ][ 0UZ ];
    p1._b = m[ 1UZ ][ 3UZ ] - m[ 1UZ ][ 0UZ ];
    p1._c = m[ 2UZ ][ 3UZ ] - m[ 2UZ ][ 0UZ ];
    p1._d = m[ 3UZ ][ 3UZ ] - m[ 3UZ ][ 0UZ ];

    // Top clipping plane
    GXPlane &p2 = planes[ 2UZ ];
    p2._a = m[ 0UZ ][ 3UZ ] - m[ 0UZ ][ 1UZ ];
    p2._b = m[ 1UZ ][ 3UZ ] - m[ 1UZ ][ 1UZ ];
    p2._c = m[ 2UZ ][ 3UZ ] - m[ 2UZ ][ 1UZ ];
    p2._d = m[ 3UZ ][ 3UZ ] - m[ 3UZ ][ 1UZ ];

    // Bottom clipping plane
    GXPlane &p3 = planes[ 3UZ ];
    p3._a = m[ 0UZ ][ 3UZ ] + m[ 0UZ ][ 1UZ ];
    p3._b = m[ 1UZ ][ 3UZ ] + m[ 1UZ ][ 1UZ ];
    p3._c = m[ 2UZ ][ 3UZ ] + m[ 2UZ ][ 1UZ ];
    p3._d = m[ 3UZ ][ 3UZ ] + m[ 3UZ ][ 1UZ ];

    // Near clipping plane
    GXPlane &p4 = planes[ 4UZ ];
    p4._a = m[ 0UZ ][ 3UZ ] + m[ 0UZ ][ 2UZ ];
    p4._b = m[ 1UZ ][ 3UZ ] + m[ 1UZ ][ 2UZ ];
    p4._c = m[ 2UZ ][ 3UZ ] + m[ 2UZ ][ 2UZ ];
    p4._d = m[ 3UZ ][ 3UZ ] + m[ 3UZ ][ 2UZ ];
}

[[maybe_unused]] bool GXProjectionInfiniteFarClipPlanes::IsVisible ( GXAABB const &bounds ) const noexcept
{
    auto const &minData = bounds._min._data;
    auto const &maxData = bounds._max._data;

    uint8_t flags = PlaneTest ( minData[ 0UZ ], minData[ 1UZ ], minData[ 2UZ ] );
    flags &= PlaneTest ( minData[ 0UZ ], maxData[ 1UZ ], minData[ 2UZ ] );
    flags &= PlaneTest ( maxData[ 0UZ ], maxData[ 1UZ ], minData[ 2UZ ] );
    flags &= PlaneTest ( maxData[ 0UZ ], minData[ 1UZ ], minData[ 2UZ ] );

    flags &= PlaneTest ( minData[ 0UZ ], minData[ 1UZ ], maxData[ 2UZ ] );
    flags &= PlaneTest ( minData[ 0UZ ], maxData[ 1UZ ], maxData[ 2UZ ] );
    flags &= PlaneTest ( maxData[ 0UZ ], maxData[ 1UZ ], maxData[ 2UZ ] );
    flags &= PlaneTest ( maxData[ 0UZ ], minData[ 1UZ ], maxData[ 2UZ ] );

    return flags == 0U;
}

[[maybe_unused]] uint8_t GXProjectionInfiniteFarClipPlanes::PlaneTest ( float x, float y, float z ) const noexcept
{
    constexpr uint8_t const masks[] =
    {
        UINT8_C ( 0b0000'0001 ),
        UINT8_C ( 0b0000'0010 ),
        UINT8_C ( 0b0000'0100 ),
        UINT8_C ( 0b0000'1000 ),
        UINT8_C ( 0b0001'0000 )
    };

    uint8_t result = UINT8_C ( 0 );
    auto const &planes = _planes;
    constexpr size_t count = std::size ( masks );

    for ( size_t i = 0UZ; i < count; ++i )
    {
        if ( planes[ i ].ClassifyVertex ( x, y, z ) != eGXPlaneClassifyVertex::Behind )
            continue;

        result |= masks[ i ];
    }

    return result;
}

//----------------------------------------------------------------------------------------------------------------------

[[maybe_unused]] void GXRandomize () noexcept
{
    // NOLINTNEXTLINE - do not use std::srand
    std::srand ( static_cast<uint32_t> ( time ( nullptr ) ) );
}

[[maybe_unused]] float GXRandomNormalize () noexcept
{
    // NOLINTNEXTLINE - do not use std::rand
    constexpr float INVERSE_RAND_MAX = 1.0F / static_cast<float> ( RAND_MAX );
    return static_cast<float> ( std::rand () ) * INVERSE_RAND_MAX;
}

[[maybe_unused]] float GXRandomBetween ( float from, float to ) noexcept
{
    float const delta = to - from;
    return from + delta * GXRandomNormalize ();
}

[[maybe_unused]] void GXRandomBetween ( GXVec3 &out, GXVec3 const &from, GXVec3 const &to ) noexcept
{
    auto const &fData = from._data;
    auto const &tData = to._data;
    auto &result = out._data;

    result[ 0UZ ] = GXRandomBetween ( fData[ 0UZ ], tData[ 0UZ ] );
    result[ 1UZ ] = GXRandomBetween ( fData[ 1UZ ], tData[ 1UZ ] );
    result[ 2UZ ] = GXRandomBetween ( fData[ 2UZ ], tData[ 2UZ ] );
}

[[maybe_unused]] void GXGetTangentBitangent ( GXVec3 &outTangent,
    GXVec3 &outBitangent,
    uint8_t vertexID,
    uint8_t const *vertices,
    size_t vertexStride,
    uint8_t const *uvs,
    size_t uvStride
) noexcept
{
    GXVec3 const *v0;
    GXVec3 const *v1;
    GXVec3 const *v2;

    GXVec2 const *uv0;
    GXVec2 const *uv1;
    GXVec2 const *uv2;

    switch ( vertexID )
    {
        case UINT8_C ( 0 ):
        {
            v0 = reinterpret_cast<GXVec3 const *> ( vertices );
            v1 = reinterpret_cast<GXVec3 const *> ( vertices + vertexStride );
            v2 = reinterpret_cast<GXVec3 const *> ( vertices + 2UZ * vertexStride );

            uv0 = reinterpret_cast<GXVec2 const *> ( uvs );
            uv1 = reinterpret_cast<GXVec2 const *> ( uvs + uvStride );
            uv2 = reinterpret_cast<GXVec2 const *> ( uvs + 2UZ * uvStride );
        }
        break;

        case UINT8_C ( 1 ):
        {
            v0 = reinterpret_cast<GXVec3 const *> ( vertices + vertexStride );
            v1 = reinterpret_cast<GXVec3 const *> ( vertices + 2UZ * vertexStride );
            v2 = reinterpret_cast<GXVec3 const *> ( vertices );

            uv0 = reinterpret_cast<GXVec2 const *> ( uvs + uvStride );
            uv1 = reinterpret_cast<GXVec2 const *> ( uvs + 2UZ * uvStride );
            uv2 = reinterpret_cast<GXVec2 const *> ( uvs );
        }
        break;

        case UINT8_C ( 2 ):
        default:
        {
            v0 = reinterpret_cast<GXVec3 const *> ( vertices + 2UZ * vertexStride );
            v1 = reinterpret_cast<GXVec3 const *> ( vertices );
            v2 = reinterpret_cast<GXVec3 const *> ( vertices + vertexStride );

            uv0 = reinterpret_cast<GXVec2 const *> ( uvs + 2UZ * uvStride );
            uv1 = reinterpret_cast<GXVec2 const *> ( uvs );
            uv2 = reinterpret_cast<GXVec2 const *> ( uvs + uvStride );
        }
        break;
    }

    GXVec3 a {};
    GXVec3 b {};
    a.Subtract ( *v1, *v0 );
    b.Subtract ( *v2, *v0 );

    GXVec2 dUVa {};
    GXVec2 dUVb {};
    dUVa.Subtract ( *uv1, *uv0 );
    dUVb.Subtract ( *uv2, *uv0 );

    float const factor = 1.0F / ( dUVa._data[ 0UZ ] * dUVb._data[ 1UZ ] - dUVb._data[ 0UZ ] * dUVa._data[ 1UZ ] );

    auto &tData = outTangent._data;
    tData[ 0UZ ] = factor * ( dUVb._data[ 1UZ ] * a._data[ 0UZ ] - dUVa._data[ 1UZ ] * b._data[ 0UZ ] );
    tData[ 1UZ ] = factor * ( dUVb._data[ 1UZ ] * a._data[ 1UZ ] - dUVa._data[ 1UZ ] * b._data[ 1UZ ] );
    tData[ 2UZ ] = factor * ( dUVb._data[ 1UZ ] * a._data[ 2UZ ] - dUVa._data[ 1UZ ] * b._data[ 2UZ ] );
    outTangent.Normalize ();

    auto &bData = outBitangent._data;
    bData[ 0UZ ] = factor * ( -dUVb._data[ 0UZ ] * a._data[ 0UZ ] + dUVa._data[ 0UZ ] * b._data[ 0UZ ] );
    bData[ 1UZ ] = factor * ( -dUVb._data[ 0UZ ] * a._data[ 1UZ ] + dUVa._data[ 0UZ ] * b._data[ 1UZ ] );
    bData[ 2UZ ] = factor * ( -dUVb._data[ 0UZ ] * a._data[ 2UZ ] + dUVa._data[ 0UZ ] * b._data[ 2UZ ] );
    outBitangent.Normalize ();
}

[[maybe_unused]] float GXClampf ( float value, float minValue, float maxValue ) noexcept
{
    return ( value < minValue ) ? minValue : ( value > maxValue ) ? maxValue : value;
}

[[maybe_unused]] int32_t GXClampi ( int32_t value, int32_t minValue, int32_t maxValue ) noexcept
{
    return ( value < minValue ) ? minValue : ( value > maxValue ) ? maxValue : value;
}

[[maybe_unused]] void GXGetBarycentricCoords ( GXVec3 &out,
    GXVec3 const &point,
    GXVec3 const &aPivot,
    GXVec3 const &bPivot,
    GXVec3 const &cPivot
) noexcept
{
    GXVec3 v0 {};
    GXVec3 v1 {};
    GXVec3 v2 {};

    v0.Subtract ( bPivot, aPivot );
    v1.Subtract ( cPivot, aPivot );
    v2.Subtract ( point, aPivot );

    float const d00 = v0.DotProduct ( v0 );
    float const d01 = v0.DotProduct ( v1 );
    float const d11 = v1.DotProduct ( v1 );
    float const d20 = v2.DotProduct ( v0 );
    float const d21 = v2.DotProduct ( v1 );

    float const denom = 1.0F / ( d00 * d11 - d01 * d01 );

    auto &result = out._data;

    result[ 1UZ ] = ( d11 * d20 - d01 * d21 ) * denom;
    result[ 2UZ ] = ( d00 * d21 - d01 * d20 ) * denom;
    result[ 0UZ ] = 1.0F - result[ 1UZ ] - result[ 2UZ ];
}

[[maybe_unused]] void GXGetRayFromViewer ( GXVec3 &origin,
    GXVec3 &direction,
    uint16_t x,
    uint16_t y,
    uint16_t viewportWidth,
    uint16_t viewportHeight,
    GXVec3 const &viewerLocation,
    GXMat4 const &viewProjectionMatrix
) noexcept
{
    float const halfWidth = static_cast<float> ( viewportWidth ) * 0.5F;
    float const halfHeight = static_cast<float> ( viewportHeight ) * 0.5F;

    GXVec4 const pointCVV
    {
        ( static_cast<float> ( x ) - halfWidth ) / halfWidth,
        ( static_cast<float> ( y ) - halfHeight ) / halfHeight,
        1.0F,
        1.0F
    };

    GXMat4 inverseViewProjectionMatrix {};
    inverseViewProjectionMatrix.Inverse ( viewProjectionMatrix );

    GXVec4 pointWorld {};
    inverseViewProjectionMatrix.MultiplyVectorMatrix ( pointWorld, pointCVV );
    float alpha = 1.0F / pointWorld._data[ 3UZ ];

    pointWorld._data[ 0UZ ] *= alpha;
    pointWorld._data[ 1UZ ] *= alpha;
    pointWorld._data[ 2UZ ] *= alpha;

    direction.Subtract ( GXVec3 ( pointWorld._data[ 0UZ ], pointWorld._data[ 1UZ ], pointWorld._data[ 2UZ ] ),
        viewerLocation
    );

    direction.Normalize ();
    origin = viewerLocation;
}
