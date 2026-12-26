#pragma once

#ifdef M33
#ifndef LNW33
#define LNW33
#endif
#endif

#ifdef LNW33

#ifndef SAFE_RELEASE
#define SAFE_RELEASE(p) { if(p) { p->Release(); p = NULL; } }
#endif

#ifndef SAFE_DELETE
#define SAFE_DELETE(p)  { if(p) { delete p; p = NULL; } }
#endif

#include <wchar.h>
#include <Shlwapi.h>
#include <string>
#include "FileWatcher.h"


#include <Awesomium/JSValue.h>

namespace Awesomium {

	class webui : public FileWatcher
	{

	public:
		BOOL mWebUIForceClose;
		BOOL mReady;
		BOOL isReset;

		webui();
		~webui();

		bool create(void* _cDev, int _width, int _height, HWND _cwnd, HINSTANCE _chinst, const std::wstring& _web_url, const std::wstring& localDirectory, bool useLocalFile = false, bool useFileWatcher = false);
		void release();
		bool proc(HWND hWnd, UINT nMss, WPARAM wPrm, LPARAM lPrm);
		void render();
		void onReset();

		bool reload();
		void checkReload();

		JSValue callJS(const std::string& txt);
		JSValue callJS(const std::wstring& txt);

		JSValue callJSFormat(const char* fmt, ...);
		JSValue callJSFormat(const wchar_t* fmt, ...);
	};

}
extern Awesomium::webui mWebUI;

#endif