// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _FRAME_GUIDE_H
#define _FRAME_GUIDE_H

/* Internal */
#include "Definition.h"

VOID_NAMESPACE_OPEN

struct GuideAspect
{
    float num;
    float den;

    constexpr GuideAspect() : GuideAspect(1, 1) {}
    constexpr GuideAspect(float n, float d) : num(n), den(d) {}

    constexpr float Ratio() const { return num / den; }
    constexpr bool Square() const { return num == den; }
    constexpr bool Horizontal() const { return num > den; }
    constexpr bool Vertical() const { return num < den; }

    bool operator==(const GuideAspect& other) const
    {
        return den == other.den && num == other.num;
    }
};

struct FrameGuide
{
    GuideAspect aspect;
    float titlesafe     = 0.9f;
    float actionsafe    = 0.8f;

    constexpr FrameGuide() {}
    constexpr FrameGuide(const GuideAspect& aspect) : aspect(aspect) {}
    constexpr FrameGuide(const GuideAspect& aspect, float title, float action)
        : aspect(aspect), titlesafe(title), actionsafe(action) {}

    bool operator==(const FrameGuide& other) const
    {
        return other.aspect == aspect && other.titlesafe == titlesafe && other.actionsafe == actionsafe;
    }
};

VOID_NAMESPACE_CLOSE

#endif // _FRAME_GUIDE_H
