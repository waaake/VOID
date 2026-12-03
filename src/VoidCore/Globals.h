// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _VOID_CORE_GLOBALS_H
#define _VOID_CORE_GLOBALS_H

/* Internal */
#include "Definition.h"

VOID_NAMESPACE_OPEN

namespace CoreGlobals {

extern VOID_API bool g_ColorManagementEnabled;

VOID_API void ToggleColorManagement(bool enable);
VOID_API bool ColorManagementEnabled();

} // namespace CoreGlobals

VOID_NAMESPACE_CLOSE

#endif // _VOID_CORE_GLOBALS_H
