// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Internal */
#include "Globals.h"
#include "VoidCore/Globals.h"
#include "VoidColor/ColorEngine.h"

VOID_NAMESPACE_OPEN

namespace EngineGlobals {

ColorEngine* g_ColorEngine  = nullptr;
float g_Framerate           = 24.f;
bool g_AudioEnabled         = false;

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

void ToggleAudio(bool enable)
{
    g_AudioEnabled = enable;
}

} // EngineGlobals

VOID_NAMESPACE_CLOSE
