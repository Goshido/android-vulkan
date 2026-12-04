#include <precompiled_headers.hpp>
#include <logger.hpp>
#include <platform/android/pbr/scriptable_gxmat3.hpp>
#include <platform/android/pbr/scriptable_gxvec3.hpp>

GX_DISABLE_COMMON_WARNINGS

extern "C" {

#include <lua/lauxlib.h>

} // extern "C"

GX_RESTORE_WARNING_STATE


namespace pbr {

namespace {

// ~2 Mb of data at 64bit system
constexpr size_t INITIAL_CAPACITY = 40'329UZ;

} // end of anonymous namespace

//----------------------------------------------------------------------------------------------------------------------

ScriptableGXMat3::Item *ScriptableGXMat3::_free = nullptr;
ScriptableGXMat3::Item *ScriptableGXMat3::_used = nullptr;

void ScriptableGXMat3::Init ( lua_State &vm ) noexcept
{
    for ( size_t i = 0UZ; i < INITIAL_CAPACITY; ++i )
        Insert ( new Item {}, _free );

    constexpr luaL_Reg const extensions[] =
    {
        {
            .name = "av_GXMat3Create",
            .func = &ScriptableGXMat3::OnCreate
        },

        {
            .name = "av_GXMat3Destroy",
            .func = &ScriptableGXMat3::OnDestroy
        },

        {
            .name = "av_GXMat3GetX",
            .func = &ScriptableGXMat3::OnGetX
        },

        {
            .name = "av_GXMat3GetY",
            .func = &ScriptableGXMat3::OnGetY
        },

        {
            .name = "av_GXMat3GetZ",
            .func = &ScriptableGXMat3::OnGetZ
        },

        {
            .name = "av_GXMat3Identity",
            .func = &ScriptableGXMat3::OnIdentity
        },

        {
            .name = "av_GXMat3Inverse",
            .func = &ScriptableGXMat3::OnInverse
        },

        {
            .name = "av_GXMat3Multiply",
            .func = &ScriptableGXMat3::OnMultiply
        },

        {
            .name = "av_GXMat3MultiplyMatrixVector",
            .func = &ScriptableGXMat3::OnMultiplyMatrixVector
        },

        {
            .name = "av_GXMat3MultiplyVectorMatrix",
            .func = &ScriptableGXMat3::OnMultiplyVectorMatrix
        },

        {
            .name = "av_GXMat3SetX",
            .func = &ScriptableGXMat3::OnSetX
        },

        {
            .name = "av_GXMat3SetY",
            .func = &ScriptableGXMat3::OnSetY
        },

        {
            .name = "av_GXMat3SetZ",
            .func = &ScriptableGXMat3::OnSetZ
        },

        {
            .name = "av_GXMat3ToString",
            .func = &ScriptableGXMat3::OnToString
        },

        {
            .name = "av_GXMat3Transpose",
            .func = &ScriptableGXMat3::OnTranspose
        }
    };

    for ( auto const &extension : extensions )
    {
        lua_register ( &vm, extension.name, extension.func );
    }
}

void ScriptableGXMat3::Destroy () noexcept
{
    constexpr auto free = [] ( Item *&head ) noexcept {
        Item *item = head;

        while ( item )
        {
            Item *d = item;
            item = item->_next;
            delete d;
        }

        head = nullptr;
    };

    free ( _free );
    free ( _used );
}

void ScriptableGXMat3::Insert ( Item *item, Item *&list ) noexcept
{
    item->_previous = nullptr;
    item->_next = list;

    if ( list )
        list->_previous = item;

    list = item;
}

int ScriptableGXMat3::OnCreate ( lua_State *state )
{
    if ( !lua_checkstack ( state, 1 ) ) [[unlikely]]
    {
        android_vulkan::LogWarning ( "pbr::ScriptableGXMat3::OnCreate - Stack is too small." );
        return 0;
    }

    if ( !_free ) [[unlikely]]
    {
        Insert ( new Item {}, _used );
        lua_pushlightuserdata ( state, _used );
        return 1;
    }

    Item *item = _free;
    _free = _free->_next;

    if ( _free )
        _free->_previous = nullptr;

    Insert ( item, _used );
    lua_pushlightuserdata ( state, item );
    return 1;
}

int ScriptableGXMat3::OnDestroy ( lua_State *state )
{
    auto *item = static_cast<Item *> ( lua_touserdata ( state, 1 ) );

    Item *p = item->_previous;
    Item *n = item->_next;

    if ( p )
        p->_next = n;

    if ( n )
        n->_previous = p;

    // Branchless optimization.
    Item *cases[ 2UZ ] = { _used, n };
    _used = cases[ static_cast<size_t> ( item == _used ) ];

    Insert ( item, _free );
    return 0;
}

int ScriptableGXMat3::OnGetX ( lua_State *state )
{
    auto const &self = *static_cast<Item const *> ( lua_touserdata ( state, 1 ) );
    self._matrix.GetX ( ScriptableGXVec3::Extract ( state, 2 ) );
    return 0;
}

int ScriptableGXMat3::OnGetY ( lua_State *state )
{
    auto const &self = *static_cast<Item const *> ( lua_touserdata ( state, 1 ) );
    self._matrix.GetY ( ScriptableGXVec3::Extract ( state, 2 ) );
    return 0;
}

int ScriptableGXMat3::OnGetZ ( lua_State *state )
{
    auto const &self = *static_cast<Item const *> ( lua_touserdata ( state, 1 ) );
    self._matrix.GetZ ( ScriptableGXVec3::Extract ( state, 2 ) );
    return 0;
}

int ScriptableGXMat3::OnIdentity ( lua_State *state )
{
    auto &item = *static_cast<Item *> ( lua_touserdata ( state, 1 ) );
    item._matrix.Identity ();
    return 0;
}

int ScriptableGXMat3::OnInverse ( lua_State *state )
{
    auto &self = *static_cast<Item *> ( lua_touserdata ( state, 1 ) );
    auto const &sourceMatrix = *static_cast<Item const *> ( lua_touserdata ( state, 2 ) );
    self._matrix.Inverse ( sourceMatrix._matrix );

    return 0;
}

int ScriptableGXMat3::OnMultiply ( lua_State *state )
{
    auto &self = *static_cast<Item *> ( lua_touserdata ( state, 1 ) );
    auto const &b = *static_cast<Item const *> ( lua_touserdata ( state, 3 ) );
    auto const &a = *static_cast<Item const *> ( lua_touserdata ( state, 2 ) );
    self._matrix.Multiply ( a._matrix, b._matrix );

    return 0;
}

int ScriptableGXMat3::OnMultiplyMatrixVector ( lua_State *state )
{
    auto &self = *static_cast<Item *> ( lua_touserdata ( state, 1 ) );

    self._matrix.MultiplyMatrixVector ( ScriptableGXVec3::Extract ( state, 2 ),
        ScriptableGXVec3::Extract ( state, 3 )
    );

    return 0;
}

int ScriptableGXMat3::OnMultiplyVectorMatrix ( lua_State *state )
{
    auto &self = *static_cast<Item *> ( lua_touserdata ( state, 1 ) );

    self._matrix.MultiplyVectorMatrix ( ScriptableGXVec3::Extract ( state, 2 ),
        ScriptableGXVec3::Extract ( state, 3 )
    );

    return 0;
}

int ScriptableGXMat3::OnSetX ( lua_State *state )
{
    auto &self = *static_cast<Item *> ( lua_touserdata ( state, 1 ) );
    self._matrix.SetX ( ScriptableGXVec3::Extract ( state, 2 ) );
    return 0;
}

int ScriptableGXMat3::OnSetY ( lua_State *state )
{
    auto &self = *static_cast<Item *> ( lua_touserdata ( state, 1 ) );
    self._matrix.SetY ( ScriptableGXVec3::Extract ( state, 2 ) );
    return 0;
}

int ScriptableGXMat3::OnSetZ ( lua_State *state )
{
    auto &self = *static_cast<Item *> ( lua_touserdata ( state, 1 ) );
    self._matrix.SetZ ( ScriptableGXVec3::Extract ( state, 2 ) );
    return 0;
}

int ScriptableGXMat3::OnTranspose ( lua_State *state )
{
    auto &self = *static_cast<Item *> ( lua_touserdata ( state, 1 ) );
    auto const &sourceMatrix = *static_cast<Item const *> ( lua_touserdata ( state, 2 ) );
    self._matrix.Transpose ( sourceMatrix._matrix );

    return 0;
}

int ScriptableGXMat3::OnToString ( lua_State *state )
{
    auto const *item = static_cast<Item const *> ( lua_touserdata ( state, 1 ) );
    auto const &m = item->_matrix._data;

    constexpr char const format[] =
R"__(%14g %14g %14g
%14g %14g %14g
%14g %14g %14g)__";

    char result[ 512U ];

    int const len = std::snprintf ( result,
        std::size ( result ),
        format,
        m[ 0UZ ][ 0UZ ],
        m[ 0UZ ][ 1UZ ],
        m[ 0UZ ][ 2UZ ],
        m[ 1UZ ][ 0UZ ],
        m[ 1UZ ][ 1UZ ],
        m[ 1UZ ][ 2UZ ],
        m[ 2UZ ][ 0UZ ],
        m[ 2UZ ][ 1UZ ],
        m[ 2UZ ][ 2UZ ]
    );

    lua_pushlstring ( state, result, static_cast<size_t> ( len ) );
    return 1;
}

} // namespace pbr
