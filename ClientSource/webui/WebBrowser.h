#pragma once


#include <Awesomium/WebCore.h>
#include <Awesomium/BitmapSurface.h>
#include <Awesomium/STLHelpers.h>
#include <Awesomium/WebKeyboardEvent.h>
#include <d3d9.h>
#include <d3dx9.h>
#include "WebScript.h"
#include "method_dispatcher.h"

using namespace Awesomium;

class CWebBrowser
{
private:

	WebCore* webCore;
	WebView* webView;
	IDirect3DTexture9* tWebPNG;
	ID3DXSprite* sWebPNG;
	int							w_width, w_height;
	wchar_t						szUrl[1024];
	CWebScript* script;
	BitmapSurface* surface;

public:

	CWebBrowser();
	~CWebBrowser();
	bool CreateInstance(int width, int height, const std::wstring& web_url);
	void TextureInit(IDirect3DDevice9* g_D3DDev);
	void TerminateTexture();
	void TerminateWeb();
	void Reload();
	void OnReset();
	void Render();
	bool ProcessControl(HWND hWnd, UINT nMss, WPARAM wPrm, LPARAM lPrm);
	JSValue ExecuteScript( const char* scr );
	JSValue ExecuteScript( const wchar_t* scr );
	
	void JSRecvMessageA( const char* message_object );

	wchar_t* hostUrl() { return szUrl; }
};
