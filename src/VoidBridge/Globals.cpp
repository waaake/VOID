// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Internal */
#include "Globals.h"
#include "VoidColor/ColorEngine.h"

VOID_NAMESPACE_OPEN

namespace EngineGlobals {

ColorEngine* g_ColorEngine = nullptr;
float g_Framerate = 24.f;
bool g_AudioEnabled = false;

void InitColorEngine()
{
    g_ColorEngine = new ColorEngine;
    g_ColorEngine->Init();
}

void SetFramerate(float rate)
{
    g_Framerate = rate;
}

void ToggleAudio(bool enable)
{
    g_AudioEnabled = enable;
}

} // 

VOID_NAMESPACE_CLOSE
