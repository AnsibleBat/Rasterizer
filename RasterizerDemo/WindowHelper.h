#pragma once
#ifndef HeaderGuardForWindows
#define HeaderGuardForWindows

#include <Windows.h>

bool SetupWindow(HINSTANCE instance, UINT width, UINT height, int nCmdShow, HWND & window);

#endif