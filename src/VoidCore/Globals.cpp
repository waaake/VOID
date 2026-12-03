// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Internal */
#include "Globals.h"

VOID_NAMESPACE_OPEN

namespace CoreGlobals {

bool g_ColorManagementEnabled = true;

void ToggleColorManagement(bool enable)
{
    g_ColorManagementEnabled = enable;
}

bool ColorManagementEnabled()
{
    return g_ColorManagementEnabled;
}

} // CoreGlobals

VOID_NAMESPACE_CLOSE
