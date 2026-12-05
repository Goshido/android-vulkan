#ifndef EDITOR_SAVE_STATE_HPP
#define EDITOR_SAVE_STATE_HPP


#include <GXCommon/GXMath.hpp>

GX_DISABLE_COMMON_WARNINGS

#include <string>
#include <string_view>
#include <unordered_map>
#include <variant>
#include <vector>

GX_RESTORE_WARNING_STATE


namespace editor {

class SaveState final
{
    public:
        class Container final
        {
            friend class SaveState;

            public:
                enum class eType : uint8_t
                {
                    Null = UINT8_C ( 0 ),
                    Container = UINT8_C ( 1 ),
                    Array = UINT8_C ( 2 ),
                    Int8 = UINT8_C ( 3 ),
                    UInt8 = UINT8_C ( 4 ),
                    Int16 = UINT8_C ( 5 ),
                    UInt16 = UINT8_C ( 6 ),
                    Int32 = UINT8_C ( 7 ),
                    UInt32 = UINT8_C ( 8 ),
                    Int64 = UINT8_C ( 9 ),
                    UInt64 = UINT8_C ( 10 ),
                    String = UINT8_C ( 11 ),
                    Float = UINT8_C ( 12 ),
                    Double = UINT8_C ( 13 ),
                    Bool = UINT8_C ( 14 )
                };

            private:
                using Data = std::variant
                <
                    int8_t,
                    uint8_t,
                    int16_t,
                    uint16_t,
                    int32_t,
                    uint32_t,
                    int64_t,
                    uint64_t,
                    float,
                    double,
                    bool
                >;

            private:
                std::vector<Container>                          _arrayData {};
                std::unordered_map<std::string, Container>      _containerData {};
                Data                                            _data {};
                mutable size_t                                  _idx = 0U;
                std::string                                     _string {};
                eType                                           _type = eType::Null;

            public:
                explicit Container () = default;

                Container ( Container const & ) = delete;
                Container &operator = ( Container const & ) = delete;

                Container ( Container && ) = default;
                Container &operator = ( Container && ) = default;

                ~Container () = default;

                [[nodiscard]] eType GetType () const noexcept;
                [[nodiscard]] size_t GetArraySize () const noexcept;

                [[nodiscard]] Container &WriteArray ( std::string_view key ) noexcept;

                [[nodiscard]] Container &WriteContainer () noexcept;
                [[nodiscard]] Container &WriteContainer ( std::string_view key ) noexcept;

                void Write ( int8_t value ) noexcept;
                void Write ( uint8_t value ) noexcept;
                void Write ( int16_t value ) noexcept;
                void Write ( uint16_t value ) noexcept;
                void Write ( int32_t value ) noexcept;
                void Write ( uint32_t value ) noexcept;
                void Write ( int64_t value ) noexcept;
                void Write ( uint64_t value ) noexcept;
                void Write ( float value ) noexcept;
                void Write ( double value ) noexcept;
                void Write ( bool value ) noexcept;
                void Write ( std::string_view value ) noexcept;

                void Write ( std::string_view key, int8_t value ) noexcept;
                void Write ( std::string_view key, uint8_t value ) noexcept;
                void Write ( std::string_view key, int16_t value ) noexcept;
                void Write ( std::string_view key, uint16_t value ) noexcept;
                void Write ( std::string_view key, int32_t value ) noexcept;
                void Write ( std::string_view key, uint32_t value ) noexcept;
                void Write ( std::string_view key, int64_t value ) noexcept;
                void Write ( std::string_view key, uint64_t value ) noexcept;
                void Write ( std::string_view key, float value ) noexcept;
                void Write ( std::string_view key, double value ) noexcept;
                void Write ( std::string_view key, bool value ) noexcept;
                void Write ( std::string_view key, std::string_view value ) noexcept;
                void Write ( std::string_view key, GXMat4 const &value ) noexcept;
                void Write ( std::string_view key, GXVec3 const &value ) noexcept;
                void Write ( std::string_view key, GXQuat const &value ) noexcept;

                [[nodiscard]] Container const &ReadArray ( std::string_view key ) const noexcept;

                [[nodiscard]] Container const &ReadContainer () const noexcept;
                [[nodiscard]] Container const &ReadContainer ( std::string_view key ) const noexcept;

                // [2026/10/08] Attention do not use inplace array reading in function calls.
                // Function parameter evaluation order is not defined in C++.
                [[nodiscard]] int8_t Read ( int8_t defaultValue ) const noexcept;
                [[nodiscard]] uint8_t Read ( uint8_t defaultValue ) const noexcept;
                [[nodiscard]] int16_t Read ( int16_t defaultValue ) const noexcept;
                [[nodiscard]] uint16_t Read ( uint16_t defaultValue ) const noexcept;
                [[nodiscard]] int32_t Read ( int32_t defaultValue ) const noexcept;
                [[nodiscard]] uint32_t Read ( uint32_t defaultValue ) const noexcept;
                [[nodiscard]] int64_t Read ( int64_t defaultValue ) const noexcept;
                [[nodiscard]] uint64_t Read ( uint64_t defaultValue ) const noexcept;
                [[nodiscard]] float Read ( float defaultValue ) const noexcept;
                [[nodiscard]] double Read ( double defaultValue ) const noexcept;
                [[nodiscard]] bool Read ( bool defaultValue ) const noexcept;
                [[nodiscard]] std::string_view Read ( std::string_view defaultValue ) const noexcept;

                [[nodiscard]] int8_t Read ( std::string_view key, int8_t defaultValue ) const noexcept;
                [[nodiscard]] uint8_t Read ( std::string_view key, uint8_t defaultValue ) const noexcept;
                [[nodiscard]] int16_t Read ( std::string_view key, int16_t defaultValue ) const noexcept;
                [[nodiscard]] uint16_t Read ( std::string_view key, uint16_t defaultValue ) const noexcept;
                [[nodiscard]] int32_t Read ( std::string_view key, int32_t defaultValue ) const noexcept;
                [[nodiscard]] uint32_t Read ( std::string_view key, uint32_t defaultValue ) const noexcept;
                [[nodiscard]] int64_t Read ( std::string_view key, int64_t defaultValue ) const noexcept;
                [[nodiscard]] uint64_t Read ( std::string_view key, uint64_t defaultValue ) const noexcept;
                [[nodiscard]] float Read ( std::string_view key, float defaultValue ) const noexcept;
                [[nodiscard]] double Read ( std::string_view key, double defaultValue ) const noexcept;
                [[nodiscard]] bool Read ( std::string_view key, bool defaultValue ) const noexcept;

                [[nodiscard]] std::string_view Read ( std::string_view key,
                    std::string_view defaultValue
                ) const noexcept;

                [[nodiscard]] GXMat4 Read ( std::string_view key, GXMat4 const &defaultValue ) const noexcept;
                [[nodiscard]] GXVec3 Read ( std::string_view key, GXVec3 const &defaultValue ) const noexcept;
                [[nodiscard]] GXQuat Read ( std::string_view key, GXQuat const &defaultValue ) const noexcept;

            private:
                explicit Container ( eType type ) noexcept;
                explicit Container ( int8_t value ) noexcept;
                explicit Container ( uint8_t value ) noexcept;
                explicit Container ( int16_t value ) noexcept;
                explicit Container ( uint16_t value ) noexcept;
                explicit Container ( int32_t value ) noexcept;
                explicit Container ( uint32_t value ) noexcept;
                explicit Container ( int64_t value ) noexcept;
                explicit Container ( uint64_t value ) noexcept;
                explicit Container ( float value ) noexcept;
                explicit Container ( double value ) noexcept;
                explicit Container ( bool value ) noexcept;
                explicit Container ( std::string_view value ) noexcept;
        };

    private:
        using Binary = std::vector<uint8_t>;

    private:
        Container                                               _container { Container::eType::Container };

    public:
        SaveState () = default;

        SaveState ( SaveState const & ) = delete;
        SaveState &operator = ( SaveState const & ) = delete;

        SaveState ( SaveState && ) = delete;
        SaveState &operator = ( SaveState && ) = delete;

        ~SaveState () = default;

        [[nodiscard]] bool Load ( std::string_view file, bool silent ) noexcept;
        [[nodiscard]] bool Save ( std::string_view file ) noexcept;

        [[nodiscard]] Container &GetContainer () noexcept;
        [[nodiscard]] Container const &GetContainer () const noexcept;

    private:
        static void EncodeArray ( Binary &aData, Binary &bData, Container const &container ) noexcept;

        static void EncodeContainer ( Binary &aData,
            Binary &bData,
            Container const &container,
            bool writeType
        ) noexcept;

        static void EncodeInt8 ( Binary &aData, Container const &container, bool writeType ) noexcept;
        static void EncodeUInt8 ( Binary &aData, Container const &container, bool writeType ) noexcept;
        static void EncodeInt16 ( Binary &aData, Container const &container, bool writeType ) noexcept;
        static void EncodeUInt16 ( Binary &aData, Container const &container, bool writeType ) noexcept;
        static void EncodeInt32 ( Binary &aData, Container const &container, bool writeType ) noexcept;
        static void EncodeUInt32 ( Binary &aData, Container const &container, bool writeType ) noexcept;
        static void EncodeInt64 ( Binary &aData, Container const &container, bool writeType ) noexcept;
        static void EncodeUInt64 ( Binary &aData, Container const &container, bool writeType ) noexcept;
        static void EncodeString ( Binary &aData, Binary &bData, Container const &container, bool writeType ) noexcept;
        static void EncodeFloat ( Binary &aData, Container const &container, bool writeType ) noexcept;
        static void EncodeDouble ( Binary &aData, Container const &container, bool writeType ) noexcept;
        static void EncodeBool ( Binary &aData, Container const &container, bool writeType ) noexcept;
        [[nodiscard]] static size_t EncodeType ( Binary &aData, size_t offset, Container::eType type ) noexcept;
        static void EncodeKey ( Binary &aData, Binary &bData, std::string const &key ) noexcept;

        static void DecodeArray ( Container &root, uint8_t const *&aData, uint8_t const *bData ) noexcept;
        static void DecodeContainer ( Container &root, uint8_t const *&aData, uint8_t const *bData ) noexcept;
        [[nodiscard]] static int8_t DecodeInt8 ( uint8_t const *&aData ) noexcept;
        [[nodiscard]] static uint8_t DecodeUInt8 ( uint8_t const *&aData ) noexcept;
        [[nodiscard]] static int16_t DecodeInt16 ( uint8_t const *&aData ) noexcept;
        [[nodiscard]] static uint16_t  DecodeUInt16 ( uint8_t const *&aData ) noexcept;
        [[nodiscard]] static int32_t DecodeInt32 ( uint8_t const *&aData ) noexcept;
        [[nodiscard]] static uint32_t  DecodeUInt32 ( uint8_t const *&aData ) noexcept;
        [[nodiscard]] static int64_t DecodeInt64 ( uint8_t const *&aData ) noexcept;
        [[nodiscard]] static uint64_t  DecodeUInt64 ( uint8_t const *&aData ) noexcept;
        [[nodiscard]] static std::string_view DecodeString ( uint8_t const *&aData, uint8_t const *bData ) noexcept;
        [[nodiscard]] static float DecodeFloat ( uint8_t const *&aData ) noexcept;
        [[nodiscard]] static double DecodeDouble ( uint8_t const *&aData ) noexcept;
        [[nodiscard]] static bool DecodeBool ( uint8_t const *&aData ) noexcept;
        [[nodiscard]] static Container::eType DecodeType ( uint8_t const *&aData ) noexcept;
        [[nodiscard]] static std::string_view DecodeKey ( uint8_t const *&aData, uint8_t const *bData ) noexcept;
};

} // namespace editor


#endif // EDITOR_SAVE_STATE_HPP
