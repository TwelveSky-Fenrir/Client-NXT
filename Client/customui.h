#pragma once

#define USE_CUSTOM_UI
#ifdef USE_CUSTOM_UI
#include <Windows.h>
#include <d3d9.h>
#include <d3dx9.h>

typedef BOOL(*cfnInitUI)(HINSTANCE hIns, HWND hWnd, IDirect3DDevice9* g_D3DDev);
typedef BOOL(*cfnProcUI)(HWND hWnd, UINT nMss, WPARAM wPrm, LPARAM lPrm);
typedef void(*cfnRenderUI)(void);
typedef void(*cfnExitUI)(void);
typedef void(*cfnSendMessageFromCppToJS)(const char* message_object);
typedef BOOL(*cfnHasType)(void);

extern HMODULE hUIModule;
extern cfnInitUI fnInitUI;
extern cfnProcUI fnProcUI;
extern cfnRenderUI fnRenderUI;
extern cfnExitUI fnExitUI;
extern cfnSendMessageFromCppToJS fnSendMessageFromCppToJS;
extern cfnHasType fnHasType;
extern BOOL bReadyUI;

#define CUSTOM_UI_DLL "TwelveSky2UIAwesomium.dll"
#define CUSTOM_UI_DLL_FOLDER L"ui\\awesomium"

#endif
