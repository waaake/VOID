// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Internal */
#include "GhostStrokeRenderLayer.h"

VOID_NAMESPACE_OPEN

void GhostStrokeRenderLayer::DrawStrokes()
{
    /// This is the least amount of opacity that'll be used
    /// if we're showing 10 annotations from the previous frames
    /// the least will be 0.1f, and the first of the 10 frames will have that as the opacity
    /// and this will increment as we progress further
    float delta = 1.f / m_Ghosts->previous.size();
    for (int i = 0; i < static_cast<int>(m_Ghosts->previous.size()); ++i)
    {
        const float opacity = std::max(delta * i, 0.09f);
        for (const Renderer::Stroke& stroke : m_Ghosts->previous[i]->strokes)
            DrawStroke(stroke, opacity, {1.f, 0.f, 0.f});
    }

    delta = 1.f / m_Ghosts->next.size();
    for (int i = 0; i < static_cast<int>(m_Ghosts->next.size()); ++i)
    {
        const float opacity = std::max(1 - (delta * i), 0.09f);
        for (const Renderer::Stroke& stroke : m_Ghosts->next[i]->strokes)
            DrawStroke(stroke, opacity, {0.f, 1.f, 0.f});
    }
}

VOID_NAMESPACE_CLOSE
