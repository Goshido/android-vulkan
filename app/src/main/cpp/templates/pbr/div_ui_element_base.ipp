#ifndef PBR_DIV_UI_ELEMENT_BASE_IPP
#define PBR_DIV_UI_ELEMENT_BASE_IPP


#include <av_assert.hpp>
#include <file.hpp>
#include <pbr/css_unit_to_device_pixel.hpp>


namespace pbr {

template<typename E, typename S0, typename S1, typename U>
DIVUIElementBase<E, S0, S1, U>::DIVUIElementBase ( E const *parent, CSSComputedValues &&css ) noexcept:
    E ( css._display != DisplayProperty::eValue::None, parent, std::move ( css ) )
{
    E::_css._fontFile = std::move ( android_vulkan::File ( std::move ( E::_css._fontFile ) ).GetPath () );
}

template<typename E, typename S0, typename S1, typename U>
DIVUIElementBase<E, S0, S1, U>::DIVUIElementBase ( E const *parent,
    CSSComputedValues &&css,
    std::string &&name
) noexcept:
    E ( css._display != DisplayProperty::eValue::None, parent, std::move ( css ), std::move ( name ) )
{
    E::_css._fontFile = std::move ( android_vulkan::File ( std::move ( E::_css._fontFile ) ).GetPath () );
}

template<typename E, typename S0, typename S1, typename U>
void DIVUIElementBase<E, S0, S1, U>::ApplyLayout ( E::ApplyInfo &info ) noexcept
{
    info._hasChanges |= std::exchange ( _hasChanges, false );

    if ( !E::_visible )
        return;

    // Method contains a lot of branchless optimizations.
    std::vector<float> &lineHeights = *info._lineHeights;
    _parentLine = lineHeights.size () - 1UZ;

    size_t const oldVertices = info._vertices;
    GXVec2 const &canvasSize = info._canvasSize;

    _marginTopLeft = GXVec2 ( E::ResolvePixelLength ( E::_css._marginLeft, canvasSize._data[ 0UZ ], false ),
        E::ResolvePixelLength ( E::_css._marginTop, canvasSize._data[ 1UZ ], true )
    );

    float const borderWidthCases[] =
    {
        0.0F,

        // [2026/12/23] Tech debt. In case of '%' units the implementation will use width of parent element.
        E::ResolvePixelLength ( E::_css._borderWidth, canvasSize._data[ 0UZ ], false )
    };

    auto const hasBorder = static_cast<uint32_t> ( E::_css._borderStyle != BorderStyleProperty::eValue::None );
    _borderWidth = borderWidthCases[ hasBorder ];

    GXVec2 const paddingTopLeft ( E::ResolvePixelLength ( E::_css._paddingLeft, canvasSize._data[ 0UZ ], false ),
        E::ResolvePixelLength ( E::_css._paddingTop, canvasSize._data[ 1UZ ], true )
    );

    GXVec2 marginBottomRight ( E::ResolvePixelLength ( E::_css._marginRight, canvasSize._data[ 0UZ ], false ),
        E::ResolvePixelLength ( E::_css._marginBottom, canvasSize._data[ 1UZ ], true )
    );

    GXVec2 const paddingBottomRight ( E::ResolvePixelLength ( E::_css._paddingRight, canvasSize._data[ 0UZ ], false ),
        E::ResolvePixelLength ( E::_css._paddingBottom, canvasSize._data[ 1UZ ], true )
    );

    _canvasTopLeftOffset.Sum ( _marginTopLeft, paddingTopLeft );

    GXVec2 const borderMetrics ( _borderWidth, _borderWidth );
    _canvasTopLeftOffset.Sum ( _canvasTopLeftOffset, borderMetrics );
    GXVec2 pen {};

    auto const newLine = [ & ] () noexcept {
        pen._data[ 0UZ ] = _canvasTopLeftOffset._data[ 0UZ ];
        pen._data[ 1UZ ] += _canvasTopLeftOffset._data[ 1UZ ] + lineHeights.back ();
        ++_parentLine;
    };

    GXVec2 &penOut = info._pen;
    bool const isInlineBlock = E::_css._display == DisplayProperty::eValue::InlineBlock;
    GXVec2 referenceSize = canvasSize;

    switch ( E::_css._position )
    {
        case PositionProperty::eValue::Absolute:
            pen = _canvasTopLeftOffset;
            _parentLine = std::numeric_limits<size_t>::max ();

            // Reference size should include parent padding for absolute positioned elements.
            // https://developer.mozilla.org/en-US/docs/Web/CSS/CSS_display/Containing_block#identifying_the_containing_block
            referenceSize.Sum ( referenceSize, info._parentPaddingExtent );
        break;

        case PositionProperty::eValue::Relative:
            [[fallthrough]];
        case PositionProperty::eValue::Static:
        {
            if ( penOut._data[ 0UZ ] == 0.0F )
            {
                pen.Sum ( penOut, _canvasTopLeftOffset );
                break;
            }

            if ( !isInlineBlock )
            {
                newLine ();
                break;
            }

            pen.Sum ( penOut, _canvasTopLeftOffset );
        }
        break;

        default:
            AV_ASSERT ( false )
        return;
    }

    float const &parentWidth = referenceSize._data[ 0UZ ];
    float const &paddingRight = paddingBottomRight._data[ 0UZ ];
    float const &marginRight = marginBottomRight._data[ 0UZ ];

    float const widthCases[] =
    {
        E::ResolvePixelLength ( E::_css._width, parentWidth, false ),
        parentWidth - ( pen._data[ 0UZ ] + paddingRight + marginRight )
    };

    bool const isAutoWidth = E::_css._width.GetType () == LengthValue::eType::Auto;
    auto selector = static_cast<uint32_t> ( isAutoWidth | ( E::_css._display == DisplayProperty::eValue::None ) );

    _canvasSize = GXVec2 ( widthCases[ selector ],
        E::ResolvePixelLength ( E::_css._height, referenceSize._data[ 1U ], true )
    );

    if ( _canvasSize._data[ 0UZ ] == 0.0F )
    {
        // Trying to resolve recursion with 'auto' width from parent and 'percentage' width from child.
        bool const isPercent = E::_css._width.GetType () == LengthValue::eType::Percent;
        float const cases[] = { 0.0F, 1.0e-2F * parentWidth * E::_css._width.GetValue () };
        _canvasSize._data[ 0UZ ] = cases[ static_cast<uint32_t> ( isPercent & !isInlineBlock ) ];
    }

    _lineHeights.clear ();
    _lineHeights.push_back ( 0.0F );

    GXVec2 parentPaddingExtent ( paddingTopLeft );
    parentPaddingExtent.Sum ( parentPaddingExtent, paddingBottomRight );

    typename E::ApplyInfo childInfo
    {
        ._canvasSize = _canvasSize,
        ._fontStorage = info._fontStorage,
        ._hasChanges = false,
        ._lineHeights = &_lineHeights,
        ._parentPaddingExtent = parentPaddingExtent,
        ._pen = GXVec2 ( 0.0F, 0.0F ),
        ._renderer = info._renderer,
        ._vertices = 0U
    };

    for ( auto *child : _children )
        child->ApplyLayout ( childInfo );

    bool const hasLines = !_lineHeights.empty ();

    if ( ( E::_css._height.GetType () == LengthValue::eType::Auto ) & hasLines )
        _canvasSize._data[ 1UZ ] = childInfo._pen._data[ 1UZ ] + _lineHeights.back ();

    float const finalWidth[] =
    {
        widthCases[ 0UZ ],
        widthCases[ 0UZ ],
        widthCases[ 1UZ ],
        widthCases[ 1UZ ],
        widthCases[ 0UZ ],
        widthCases[ 0UZ ],
        childInfo._pen._data[ 0UZ ],
        widthCases[ 1UZ ]
    };

    selector = ( static_cast<uint32_t> ( isInlineBlock ) << 2U ) |
        ( static_cast<uint32_t> ( isAutoWidth ) << 1U ) |
        static_cast<uint32_t> ( _lineHeights.size () > 1UZ );

    _canvasSize._data[ 0UZ ] = finalWidth[ selector ];

    GXVec2 padding {};
    padding.Sum ( paddingTopLeft, paddingBottomRight );

    _borderSize.Sum ( _canvasSize, padding );

    constexpr auto sizeCheck = [] ( GXVec2 const &size ) noexcept -> bool {
        return ( size._data[ 0UZ ] > 0.0F ) & ( size._data[ 1UZ ] > 0.0F );
    };

    // Opaque background requires rectangle (two triangles).

    constexpr size_t const vertices[] =
    {
        0UZ,
        U::GetVerticesPerBorder (),
        U::GetVerticesPerRectangle (),
        U::GetVerticesPerBorder () + U::GetVerticesPerRectangle ()
    };

    bool const hasBackgroundColor = E::_css._backgroundColor.GetSRGB()._data[ 3UZ ] != 0U;
    bool const hasBackgroundArea = sizeCheck ( _borderSize );
    _hasBackground = hasBackgroundColor & hasBackgroundArea;
    selector = hasBorder | ( static_cast<uint32_t> ( _hasBackground ) << 1U );
    info._vertices += childInfo._vertices + vertices[ selector ];

    GXVec2 beta {};
    beta.Sum ( _canvasSize, _canvasTopLeftOffset );

    GXVec2 gamma {};
    gamma.Sum ( marginBottomRight, paddingBottomRight );

    _blockSize.Sum ( beta, gamma );
    _blockSize.Sum ( _blockSize, borderMetrics );

    if ( E::_css._position == PositionProperty::eValue::Absolute )
    {
        info._hasChanges |= childInfo._hasChanges;
        return;
    }

    if ( !sizeCheck ( _blockSize ) )
        return;

    if ( E::_css._display == DisplayProperty::eValue::Block )
    {
        // Block starts from new line and consumes whole parent block line.
        float const currentLineHeight = lineHeights.back ();
        float const cases[] = { _blockSize._data[ 1UZ ], currentLineHeight };
        float const h = cases[ static_cast<size_t> ( currentLineHeight != 0.0F ) ];

        lineHeights.back () = h;
        lineHeights.push_back ( 0.0F );

        penOut._data[ 0UZ ] = 0.0F;
        penOut._data[ 1UZ ] += h;

        info._hasChanges |= childInfo._hasChanges;
        return;
    }

    // 'inline-block' territory.
    // Based on ideas from https://iamvdo.me/en/blog/css-font-metrics-line-height-and-vertical-align
    // The most significant feature - adding implicit spaces between blocks in horizontal and vertical direction.
    // [2025-01-06] It was discovered that Google Chrome v131.0.6778.205 is using actual space (U+0020) character
    // of current font family and current font size to get horizontal spacing value. The kerning is ignored.
    // For vertical spacing the following properties must be considered:
    //  - current font family
    //  - current font size
    //  - current line-height

    // FUCK needed to implement

    constexpr GXVec2 zero ( 0.0F, 0.0F );
    bool const firstBlock = penOut.IsEqual ( zero );
    float const rest = parentWidth - penOut._data[ 0UZ ];
    bool const blockCanFit = rest >= _blockSize._data[ 0UZ ] - 0.25F;

    if ( firstBlock | blockCanFit )
    {
        float const h = std::max ( lineHeights.back (), _blockSize._data[ 1UZ ] );
        lineHeights.back () = h;
        penOut._data[ 0UZ ] += _blockSize._data[ 0UZ ];
        info._hasChanges |= childInfo._hasChanges;
        return;
    }

    // Block goes to the new line of parent block and requires recalculation.
    penOut._data[ 0UZ ] = 0.0F;
    penOut._data[ 1UZ ] += lineHeights.back ();
    lineHeights.push_back ( 0.0F );
    info._vertices = oldVertices;

    ApplyLayout ( info );
}

template<typename E, typename S0, typename S1, typename U>
void DIVUIElementBase<E, S0, S1, U>::Submit ( E::SubmitInfo &info ) noexcept
{
    if ( !E::_visible )
        return;

    S0 *stream0 = _stream0;
    S1 *stream1 = _stream1;
    auto &streams = info._uiBufferStreams;
    auto &s0 = streams._stream0;
    auto &s1 = streams._stream1;

    if ( _hasBackground )
    {
        constexpr size_t vertices = U::GetVerticesPerRectangle ();
        constexpr size_t stream0Bytes = vertices * sizeof ( S0 );
        constexpr size_t stream1Bytes = vertices * sizeof ( S1 );

        std::memcpy ( s0.data (), std::exchange ( stream0, stream0 + vertices ), stream0Bytes );
        std::memcpy ( s1.data (), std::exchange ( stream1, stream1 + vertices ), stream1Bytes );

        s0 = s0.subspan ( vertices );
        s1 = s1.subspan ( vertices );

        info._uiPass->SubmitRectangle ();
    }

    if ( E::_css._borderStyle != BorderStyleProperty::eValue::None )
    {
        constexpr size_t vertices = U::GetVerticesPerBorder ();
        constexpr size_t stream0Bytes = vertices * sizeof ( S0 );
        constexpr size_t stream1Bytes = vertices * sizeof ( S1 );

        std::memcpy ( s0.data (), stream0, stream0Bytes );
        std::memcpy ( s1.data (), stream1, stream1Bytes );

        s0 = s0.subspan ( vertices );
        s1 = s1.subspan ( vertices );

        info._uiPass->SubmitBorder ();
    }

    for ( auto *child : _children )
    {
        child->Submit ( info );
    }
}

template<typename E, typename S0, typename S1, typename U>
bool DIVUIElementBase<E, S0, S1, U>::UpdateCache ( E::UpdateInfo &info ) noexcept
{
    bool needRefill = std::exchange ( E::_visibilityChanged, false );

    if ( !E::_visible )
        return needRefill;

    GXVec2 pen {};
    auto &outPen = info._pen._data;
    auto verticalAlign = &E::AlignToStart;
    float parentHeight = 0.0F;
    PositionProperty::eValue const position = E::_css._position;
    uint32_t staticOrRelative = 0U;

    if ( ( position == PositionProperty::eValue::Static ) | ( position == PositionProperty::eValue::Relative ) )
    {
        pen = GXVec2 ( outPen[ 0UZ ], outPen[ 1UZ ] );
        verticalAlign = E::ResolveVerticalAlignment ( *this );
        parentHeight = info._parentLineHeights[ _parentLine ];

        if ( info._line != _parentLine )
        {
            pen._data[ 0UZ ] = info._parentTopLeft._data[ 0UZ ];
            pen._data[ 1UZ ] += info._parentLineHeights[ info._line ];

            outPen[ 1U ] = pen._data[ 1UZ ];
            info._line = _parentLine;
        }

        outPen[ 0UZ ] += _blockSize._data[ 0UZ ];
        staticOrRelative = 1U;
    }
    else
    {
        // 'absolute' block territory.
        pen = info._parentTopLeft;

        for ( E const *p = E::_parent; p; p = p->E::_parent )
        {
            // According to CSS calculations should be done relative Nearest Positioned Ancestor.
            // Long story short: it's needed to work relative closest 'position: absolute or relative' element.
            if ( p->GetCSS ()._position == PositionProperty::eValue::Static )
                continue;

            // NOLINTNEXTLINE - downcast
            pen = static_cast<DIVUIElementBase<E, S0, S1, U> const *> ( p )->_absoluteRect._topLeft;
            break;
        }

        if ( E::_css._top.GetType () != LengthValue::eType::Auto )
            pen._data[ 1UZ ] += E::ResolvePixelLength ( E::_css._top, info._parentSize._data[ 1UZ ], true );

        if ( E::_css._bottom.GetType () != LengthValue::eType::Auto )
        {
            float const offset = E::ResolvePixelLength ( E::_css._bottom,
                info._parentSize._data[ 1UZ ],
                true
            );

            pen._data[ 1UZ ] += info._parentSize._data[ 1UZ ] - ( _blockSize._data[ 1UZ ] + offset );
        }

        if ( E::_css._left.GetType () != LengthValue::eType::Auto )
            pen._data[ 0UZ ] += E::ResolvePixelLength ( E::_css._left, info._parentSize._data[ 0UZ ], false );

        if ( E::_css._right.GetType () != LengthValue::eType::Auto )
        {
            float const offset = E::ResolvePixelLength ( E::_css._right,
                info._parentSize._data[ 0UZ ],
                false
            );

            pen._data[ 0UZ ] += info._parentSize._data[ 0UZ ] - ( _blockSize._data[ 0UZ ] + offset );
        }
    }

    pen._data[ 1UZ ] = verticalAlign ( pen._data[ 1UZ ], parentHeight, _blockSize._data[ 1UZ ] );

    GXVec2 topLeft ( _borderWidth, _borderWidth );
    topLeft.Sum ( topLeft, pen );
    topLeft.Sum ( topLeft, _marginTopLeft );

    // [2026/11/07] The goal is to maintain visual consistency of thin objects:
    // https://github.com/Goshido/android-vulkan/issues/113#issuecomment-6677138688

    CSSUnitToDevicePixel const &units = CSSUnitToDevicePixel::GetInstance ();
    auto const jndX = static_cast<uint32_t> ( _borderSize._data[ 0UZ ] < units._jndDevicePX );
    auto const jndY = static_cast<uint32_t> ( _borderSize._data[ 1UZ ] < units._jndDevicePX );

    float const casesX[] = { topLeft._data[ 0UZ ], std::floor ( topLeft._data[ 0UZ ] ) };
    float const casesY[] = { topLeft._data[ 1UZ ], std::floor ( topLeft._data[ 1UZ ] ) };

    GXVec2 &absoluteTopLeft = _absoluteRect._topLeft;
    GXVec2 &absoluteBottomRight = _absoluteRect._bottomRight;
    auto &tl = absoluteTopLeft._data;
    tl[ 0UZ ] = casesX[ jndX ];
    tl[ 1UZ ] = casesY[ jndY ];
    absoluteBottomRight.Sum ( absoluteTopLeft, _borderSize );
    S0 *s0 = _stream0;
    S1 *s1 = _stream1;

    if ( _hasBackground )
    {
        U::AppendRectangle ( std::exchange ( s0, s0 + U::GetVerticesPerRectangle () ),
            std::exchange ( s1, s1 + U::GetVerticesPerRectangle () ),
            E::_css._backgroundColor.GetSRGB (),
            absoluteTopLeft,
            absoluteBottomRight
        );
    }

    if ( E::_css._borderStyle != BorderStyleProperty::eValue::None )
        U::AppendBorder ( s0, s1, E::_css._borderColor.GetSRGB (), absoluteTopLeft, absoluteBottomRight, _borderWidth );

    float const casesPenX[] = { outPen[ 0UZ ], std::floor ( outPen[ 0UZ ] ) };
    float const casesPenY[] = { outPen[ 1UZ ], std::floor ( outPen[ 1UZ ] ) };
    outPen[ 0UZ ] = casesPenX[ jndX & staticOrRelative ];
    outPen[ 1UZ ] = casesPenY[ jndY & staticOrRelative ];

    auto fontProbe = info._fontStorage->GetFont ( E::ResolveFont (), static_cast<uint32_t> ( E::ResolveFontSize () ) );

    if ( !fontProbe ) [[unlikely]]
        return needRefill;

    topLeft.Sum ( pen, _canvasTopLeftOffset );

    float const casesOffsetX[] = { topLeft._data[ 0UZ ], std::floor ( topLeft._data[ 0UZ ] ) };
    float const casesOffsetY[] = { topLeft._data[ 1UZ ], std::floor ( topLeft._data[ 1UZ ] ) };
    topLeft._data[ 0UZ ] = casesOffsetX[ jndX ];
    topLeft._data[ 1UZ ] = casesOffsetY[ jndY ];

    typename E::UpdateInfo updateInfo
    {
        ._fontStorage = info._fontStorage,
        ._line = 0UZ,
        ._lineHeight = E::ResolveLineHeight ( fontProbe->_font ),
        ._parentLineHeights = _lineHeights.data (),
        ._parentSize = _canvasSize,
        ._parentTopLeft = topLeft,
        ._pen = topLeft
    };

    fontProbe = std::nullopt;

    for ( auto *child : _children )
        needRefill |= child->UpdateCache ( updateInfo );

    return needRefill;
}

template<typename E, typename S0, typename S1, typename U>
void DIVUIElementBase<E, S0, S1, U>::AppendChildElement ( E &element ) noexcept
{
    _children.emplace_back ( &element );
}

template<typename E, typename S0, typename S1, typename U>
void DIVUIElementBase<E, S0, S1, U>::PrependChildElement ( E &element ) noexcept
{
    _children.emplace_front ( &element );
}

template<typename E, typename S0, typename S1, typename U>
DIVUIElementBase<E, S0, S1, U>::Rect const &DIVUIElementBase<E, S0, S1, U>::GetAbsoluteRect () const noexcept
{
    return _absoluteRect;
}

template<typename E, typename S0, typename S1, typename U>
void DIVUIElementBase<E, S0, S1, U>::Update () noexcept
{
    _hasChanges = true;
}

} // namespace pbr


#endif // PBR_DIV_UI_ELEMENT_BASE_IPP
