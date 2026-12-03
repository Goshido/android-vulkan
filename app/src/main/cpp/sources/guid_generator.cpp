#include <precompiled_headers.hpp>
#include <guid_generator.hpp>


namespace android_vulkan {

std::string GUID::GenerateAsString ( std::string_view prefix ) noexcept
{
    TimeUUID timeUUID = Unpack ( GenerateUUID () );
    timeUUID._clockSeq = ( timeUUID._clockSeq & UINT16_C ( 0x3FFF ) ) | UINT16_C ( 0x8000 );
    timeUUID._timeHiAndVersion = (timeUUID._timeHiAndVersion & UINT16_C ( 0x0FFF ) ) | UINT16_C ( 0x4000 );

    UUID const final = Pack ( timeUUID );

    // @xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx
    constexpr char const format[] = "@%02" PRIx8 "%02" PRIx8 "%02" PRIx8 "%02" PRIx8
        "-%02" PRIx8 "%02" PRIx8
        "-%02" PRIx8 "%02" PRIx8
        "-%02" PRIx8 "%02" PRIx8
        "-%02" PRIx8 "%02" PRIx8 "%02" PRIx8 "%02" PRIx8 "%02" PRIx8 "%02" PRIx8;

    constexpr size_t bufferSize = 38U;
    char buf[ bufferSize ];

    std::snprintf ( buf,
        bufferSize,
        format,
        final._data[ 0UZ ],
        final._data[ 1UZ ],
        final._data[ 2UZ ],
        final._data[ 3UZ ],
        final._data[ 4UZ ],
        final._data[ 5UZ ],
        final._data[ 6UZ ],
        final._data[ 7UZ ],
        final._data[ 8UZ ],
        final._data[ 9UZ ],
        final._data[ 10UZ ],
        final._data[ 11UZ ],
        final._data[ 12UZ ],
        final._data[ 13UZ ],
        final._data[ 14UZ ],
        final._data[ 15UZ ]
    );

    std::string result {};
    size_t const prefixSize = prefix.size ();
    size_t const actualSize = prefixSize + bufferSize;
    result.resize ( actualSize );

    char *dst = result.data ();
    std::memcpy ( dst, prefix.data (), prefixSize );
    std::memcpy ( dst + prefixSize, buf, bufferSize );
    result.resize ( actualSize - 1U );

    return result;
}

GUID::UUID GUID::GenerateUUID () noexcept
{
    timeval tv {};
    gettimeofday ( &tv, nullptr );

    uint32_t const seed = ( static_cast<uint32_t> ( getpid () ) << 16U ) ^ static_cast<uint32_t> ( getuid () ) ^
        static_cast<uint32_t> ( tv.tv_sec ) ^ static_cast<uint32_t> ( tv.tv_usec );

    std::srand ( seed );

    gettimeofday ( &tv, nullptr );
    auto const limit = static_cast<uint8_t> ( static_cast<uint32_t> ( tv.tv_sec ^ tv.tv_usec ) & 0x1FU );

    for ( uint8_t i = 0U; i < limit; ++i )
    {
        // NOLINTNEXTLINE - limited randomness, use C++ 11 instead. But the original algorithm requires it.
        std::rand ();
    }

    std::random_device random {};

    UUID result {};
    auto *dst = reinterpret_cast<std::random_device::result_type *> ( result._data );

    static_assert ( sizeof ( std::random_device::result_type ) == 4U );
    dst[ 0UZ ] = random ();
    dst[ 1UZ ] = random ();
    dst[ 2UZ ] = random ();
    dst[ 3UZ ] = random ();

    for ( auto &b : result._data )
    {
        // NOLINTNEXTLINE - limited randomness, use C++ 11 instead. But the original algorithm requires it.
        b ^= ( static_cast<uint32_t> ( std::rand () ) >> 7U );
    }

    return result;
}

GUID::UUID GUID::Pack ( TimeUUID const &timeUUID ) noexcept
{
    uint32_t tmp;

    UUID result {};
    uint8_t *out = result._data;

    tmp = timeUUID._timeLow;
    out[ 3UZ ] = static_cast<uint8_t> ( tmp );

    tmp >>= 8U;
    out[ 2UZ ] = static_cast<uint8_t> ( tmp );

    tmp >>= 8U;
    out[ 1UZ ] = static_cast<uint8_t> ( tmp );

    tmp >>= 8U;
    out[ 0UZ ] = static_cast<uint8_t> ( tmp );

    tmp = timeUUID._timeMid;
    out[ 5UZ ] = static_cast<uint8_t> ( tmp );

    tmp >>= 8U;
    out[ 4UZ ] = static_cast<uint8_t> ( tmp );

    tmp = timeUUID._timeHiAndVersion;
    out[ 7UZ ] = static_cast<uint8_t> ( tmp );

    tmp >>= 8U;
    out[ 6UZ ] = static_cast<uint8_t> ( tmp );

    tmp = timeUUID._clockSeq;
    out[ 9UZ ] = static_cast<uint8_t> ( tmp );

    tmp >>= 8U;
    out[ 8UZ ] = static_cast<uint8_t> ( tmp );

    std::memcpy ( out + 10UZ, timeUUID._node, sizeof ( timeUUID._node ) );
    return result;
}

GUID::TimeUUID GUID::Unpack ( UUID const &uuid ) noexcept
{
    TimeUUID result {};

    uint8_t const *ptr = uuid._data;
    uint32_t tmp;

    tmp = *ptr++;
    tmp = ( tmp << 8U ) | *ptr++;
    tmp = ( tmp << 8U ) | *ptr++;
    tmp = ( tmp << 8U ) | *ptr++;
    result._timeLow = tmp;

    tmp = *ptr++;
    tmp = ( tmp << 8U ) | *ptr++;
    result._timeMid = tmp;

    tmp = *ptr++;
    tmp = ( tmp << 8U ) | *ptr++;
    result._timeHiAndVersion = tmp;

    tmp = *ptr++;
    tmp = ( tmp << 8U ) | *ptr++;
    result._clockSeq = tmp;

    std::memcpy ( result._node, ptr, sizeof ( result._node ) );
    return result;
}

} // namespace android_vulkan
