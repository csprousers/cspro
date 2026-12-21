#pragma once


namespace MarginProperties
{
    constexpr int LineNumberMargin  = 0;
    constexpr int MarkerMargin      = LineNumberMargin + 1;
    constexpr int CodeFoldingMargin = MarkerMargin + 1;
    constexpr int MarginsUsed       = CodeFoldingMargin + 1;

    constexpr int MarkerWidth       = 16;
    constexpr int CodeFoldingWidth  = 16;
}
