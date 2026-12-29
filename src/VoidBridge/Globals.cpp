// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Internal */
#include "Globals.h"
#include "VoidCore/Globals.h"
#include "VoidColor/ColorEngine.h"

VOID_NAMESPACE_OPEN

namespace EngineGlobals {

ColorEngine* g_ColorEngine                  = nullptr;
ViewerGuideRegistry* g_ViewerGuideRegistry  = nullptr;
float g_Framerate                           = 24.f;
bool g_AudioEnabled                         = false;

ColorEngine* ColorController()
{
    return g_ColorEngine;
}

ViewerGuideRegistry* GetViewerGuideRegistry()
{
    return g_ViewerGuideRegistry;
}

void SetViewerGuideRegistry(ViewerGuideRegistry* reg)
{
    g_ViewerGuideRegistry = reg;
}

void InitColorEngine(bool enable)
{
    g_ColorEngine = new ColorEngine;
    
    if (enable && g_ColorEngine->Init()) return;

    /// If we're not able to successfully load the config, disabling the color management for VOID
    /// The user has a way to adjust this and choose a different setting again
    g_ColorEngine->Disable();
}

void SetFramerate(float rate)
{
    g_Framerate = rate;
}

float Framerate()
{
    return g_Framerate;
}

void ToggleAudio(bool enable)
{
    g_AudioEnabled = enable;
}

bool AudioEnabled()
{
    return g_AudioEnabled;
}

} // EngineGlobals

VOID_NAMESPACE_CLOSE
