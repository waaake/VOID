// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _VOID_GHOST_STROKE_RENDER_LAYER_H
#define _VOID_GHOST_STROKE_RENDER_LAYER_H

/* Internal */
#include "StrokeRenderLayer.h"

VOID_NAMESPACE_OPEN

class VOID_API GhostStrokeRenderLayer : public StrokeRenderLayer
{
public:
    using StrokeRenderLayer::StrokeRenderLayer;

    inline void Set(const Renderer::SharedAnnotationGhosts& ghosts) { m_Ghosts = ghosts; }
    void Clear() { m_Ghosts.reset(); }

    bool HasGhosts() const { return m_Ghosts && m_Ghosts->Valid(); }

protected:
    void DrawStrokes() override;

private:
    Renderer::SharedAnnotationGhosts m_Ghosts;
};

VOID_NAMESPACE_CLOSE

#endif // _VOID_GHOST_STROKE_RENDER_LAYER_H
