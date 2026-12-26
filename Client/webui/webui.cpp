#include "webui.h"
#include "webui.h"
#include "webui.h"

#ifdef LNW33

#include "WebBrowser.h"


#include <Awesomium/JSValue.h>

CWebBrowser* cweb = 0;
HINSTANCE chinst = 0;
LPDIRECT3DDEVICE9 cDev;
HWND cwnd = 0;
int cwidth = 0, cheight = 0;
BOOL creload = FALSE;
std::wstring web_url;
std::wstring localDirectory = L"";
bool useLocalFile = false;
bool useFileWatcher = false;

#define WM_RELOAD_WEBUI (WM_USER + 5)
#define TICK_RELOAD_WEBUI	200

namespace Awesomium {

	BOOL checkProtocol(const char* cweb_url)
	{
		return strstr(cweb_url, "http::") ? TRUE :
			strstr(cweb_url, "https::") ? TRUE : FALSE
			;
	}

	BOOL checkProtocol(const wchar_t* cweb_url)
	{
		return StrStrW(cweb_url, L"http::") ? TRUE :
			StrStrW(cweb_url, L"https::") ? TRUE : FALSE
			;
	}

	void createLocalFileUrl()
	{
		std::wstring cweb_url = web_url;

		wchar_t cCurrentPath[1024];
		if (!checkProtocol(cweb_url.c_str()))
		{
			GetCurrentDirectoryW(sizeof(cCurrentPath), cCurrentPath);

			web_url = L"";
			web_url.append( L"file:///" );
			web_url.append( cCurrentPath );
			web_url.append( L"\\" );
			if (localDirectory.length())
			{
				web_url.append( localDirectory );
				web_url.append( L"\\" );
			}
			web_url.append( cweb_url );
		}
	}

	webui::webui()
	{
		mWebUIForceClose = FALSE;
		mReady = FALSE;
	}

	webui::~webui()
	{
		mWebUIForceClose = TRUE;
		mReady = FALSE;
	}

	bool webui::create(void* _cDev, int _width, int _height, HWND _cwnd, HINSTANCE _chinst, const std::wstring& _web_url, const std::wstring& _localDirectory, bool _useLocalFile, bool _useFileWatcher)
	{
		useLocalFile = _useLocalFile;
		localDirectory = _localDirectory;
		useFileWatcher = _useFileWatcher;

		cDev = (LPDIRECT3DDEVICE9)_cDev;
		cwnd = _cwnd;
		chinst = _chinst;
		cwidth = _width;
		cheight = _height;

		web_url = _web_url;
		if (_useLocalFile)
			createLocalFileUrl();

		if (!reload())
			return false;

		if(useLocalFile && useFileWatcher)
			SetTimer( cwnd, WM_RELOAD_WEBUI, TICK_RELOAD_WEBUI, NULL );

		return true;
	}

	void webui::release()
	{
		mWebUIForceClose = TRUE;
		mReady = FALSE;

		if (useLocalFile && useFileWatcher)
		{
			KillTimer(cwnd, WM_RELOAD_WEBUI);
			UnWatchDirectory();
		}

		if (cweb == NULL)
			return;
		cweb->TerminateTexture();
		cweb->TerminateWeb();
		operator delete (cweb);
		cweb = NULL;
	}

	bool webui::proc(HWND hWnd, UINT nMss, WPARAM wPrm, LPARAM lPrm)
	{
		//mConsole->log_format("webui::proc(%p,%d,%p,%p)", hWnd, nMss, wPrm, lPrm);

		if (!mReady || mWebUIForceClose)
			return false;

		if (!cweb)
			return false;
		if (useLocalFile && useFileWatcher && nMss == WM_TIMER && wPrm == WM_RELOAD_WEBUI)
		{
			checkReload();
			return true;
		}
		
		//return false;

		return cweb->ProcessControl(hWnd, nMss, wPrm, lPrm);
	}

	void webui::checkReload()
	{
		if (creload) {
			reload();
		}
	}

	void webui::render(void)
	{
		if (isReset)
		{
			isReset = FALSE;
			if(cweb)
				cweb->TextureInit(cDev);
		}
		if (cweb)
			cweb->Render();
	}

	void webui::onReset()
	{
		isReset = TRUE;
		//release();
		if (cweb)
			cweb->TerminateTexture();
	}

	bool webui::reload()
	{
		if (useLocalFile && useFileWatcher)
		{
			UnWatchDirectory();
			WatchDirectory(localDirectory.c_str());
		}
		if (!cweb)
			cweb = new CWebBrowser();

		if (creload)
		{
			cweb->Reload();
			creload = FALSE;
			return true;
		}

		if (!cweb->CreateInstance(cwidth, cheight, web_url))
		{
			printf("CWebBrowser::CreateInstance\n");
			return false;
		}
		cweb->TextureInit(cDev);
		creload = FALSE;
		mReady = TRUE;

		return true;

	}

	JSValue webui::callJS(const std::string& txt)
	{
		if (!cweb)
			return JSValue(NULL);

		return cweb->ExecuteScript(txt.c_str());
	}

	JSValue webui::callJS(const std::wstring& txt)
	{
		if (!cweb)
			return JSValue(NULL);

		return cweb->ExecuteScript(txt.c_str());
	}

	static char callJsBuffer[10240];
	static wchar_t callJsBufferW[10240];
	JSValue webui::callJSFormat(const char* fmt, ...)
	{
		if (!cweb)
			return JSValue(NULL);
		va_list args;
		va_start(args, fmt);
		vsprintf_s(callJsBuffer, sizeof(callJsBuffer), fmt, args);
		va_end(args);

		return cweb->ExecuteScript(callJsBuffer);
	}

	JSValue webui::callJSFormat(const wchar_t* fmt, ...)
	{
		if (!cweb)
			return JSValue(NULL);

		va_list args;
		va_start(args, fmt);
		vswprintf_s(callJsBufferW, sizeof(callJsBufferW), fmt, args );
		va_end(args);

		return cweb->ExecuteScript(callJsBufferW);
	}
}

#endif