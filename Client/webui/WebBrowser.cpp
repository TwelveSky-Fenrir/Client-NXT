#include "webui.h"

#ifdef LNW33
#include "WebBrowser.h"

#pragma warning( disable: 4482 )


#pragma region MyViewListenner
#include <Awesomium/WebViewListener.h>
#include <iostream>
class MyViewListenner : public WebViewListener::View {

	/// This event occurs when the page title has changed.
	void OnChangeTitle(WebView* caller, const WebString& title) override {
		//WebViewListener::View::OnChangeTitle( caller, title );
	};

	/// This event occurs when the page URL has changed.
	void OnChangeAddressBar(WebView* caller, const WebURL& url) override {
		//WebViewListener::View::OnChangeAddressBar( caller, url );
	};

	/// This event occurs when the tooltip text has changed. You
	/// should hide the tooltip when the text is empty.
	void OnChangeTooltip(WebView* caller, const WebString& tooltip) override {
		//WebViewListener::View::OnChangeTooltip( caller, tooltip );
	};

	/// This event occurs when the target URL has changed. This
	/// is usually the result of hovering over a link on a page.
	void OnChangeTargetURL(WebView* caller, const WebURL& url)  override {
		//WebViewListener::View::OnChangeTargetURL( caller, url );
	};

	/// This event occurs when the cursor has changed. This is
	/// is usually the result of hovering over different content.
	void OnChangeCursor(WebView* caller, Cursor cursor) override {
		//WebViewListener::View::OnChangeCursor( caller, cursor );
	};

	/// This event occurs when the focused element changes on the page.
	/// This is usually the result of textbox being focused or some other
	/// user-interaction event.
	void OnChangeFocus(WebView* caller, FocusedElementType focused_type) override {
		//WebViewListener::View::OnChangeFocus( caller, focused_type );
	};

	/// This event occurs when a message is added to the console on the page.
	/// This is usually the result of a JavaScript error being encountered
	/// on a page.
	void OnAddConsoleMessage(WebView* caller, const WebString& message, int line_number, const WebString& source) override {
		std::cout << "Console: " << std::endl;
		std::cout << " File: " << source << std::endl;
		std::cout << " Line: " << line_number << std::endl;
		std::cout << " Message: " << message << std::endl;
	};

	/// This event occurs when a WebView creates a new child WebView
	/// (usually the result of window.open or an external link). It
	/// is your responsibility to display this child WebView in your
	/// application. You should call Resize on the child WebView
	/// immediately after this event to make it match your container
	/// size.
	///
	/// If this is a child of a Windowed WebView, you should call
	/// WebView::set_parent_window on the new view immediately within
	/// this event.
	///
	void OnShowCreatedWebView(WebView* caller, WebView* new_view, const WebURL& opener_url, const WebURL& target_url, const Rect& initial_pos, bool is_popup) override {
		//WebViewListener::View::OnShowCreatedWebView( caller, new_view, opener_url, target_url, initial_pos, is_popup );
	};
};
#pragma endregion MyViewListenner

MyViewListenner* view_listener = 0;
CWebBrowser::CWebBrowser()
{
	script = NULL;
	webCore = NULL;
	webView = NULL;
	tWebPNG = NULL;
	sWebPNG = NULL;
	surface = NULL;
	w_width = 0;
	w_height = 0;
}

CWebBrowser::~CWebBrowser()
{
	if (view_listener)
		delete view_listener;
	view_listener = NULL;

	TerminateTexture();
	TerminateWeb();
}

bool CWebBrowser::CreateInstance(int width, int height, const std::wstring& web_url)
{
	WebString wstr;
	wstr.Clear();

	ZeroMemory(szUrl, sizeof(szUrl));
	
	wstr.Append( WebString( (const wchar16*)web_url.c_str() ) );
	if (wstr.length() * 2 < sizeof(szUrl))
	{
		memcpy(szUrl, wstr.data(), wstr.length() * 2);
	}

	wprintf( L"CWebBrowser::CreateInstance() -> using %s\n", szUrl);

	if (width == 0 || height == 0) {
		printf("CWebBrowser::CreateInstance()\n");
		return false;
	}
	w_width = width;
	w_height = height;

	if (webCore == NULL) {
		WebConfig webconfig;
		webconfig.remote_debugging_host = WebString( WSLit("127.0.0.1") );
		webconfig.remote_debugging_port = 9999;
		webCore = WebCore::Initialize(webconfig);
	}
	if (webCore == NULL) {
		MessageBoxA(0, "WebCore == NULL", "Awesomium", MB_ICONERROR);
		return false;
	}
	if (webView == NULL) {
		webView = webCore->CreateWebView(width, height);
	}
	if (webView == NULL) {
		MessageBoxA(0, "WebView == NULL", "Awesomium", MB_ICONERROR);
		return false;
	}
	
	if (script)
		operator delete (script);
	if (view_listener)
		operator delete (view_listener);
	//if (script == NULL)
	{
		view_listener = new MyViewListenner();
		webView->set_view_listener( view_listener );

		//resource_intercepter = new MyResourceInterceptor();
		//webCore->set_resource_interceptor( resource_intercepter );

		script = new CWebScript(webView);
		script->Bind();
	}

	webView->set_js_method_handler(&method_dispatcher_);
	webView->SetTransparent(true);
	webView->LoadURL((const WebURL)WebString((const wchar16*)szUrl));
	//auto err = webView->last_error();
	//if (err != 0)
	//{
	//	switch (err)
	//	{
	//	case kError_BadParameters:   ///< Bad parameters were supplied.
	//		MessageBoxA(0, "Bad parameters were supplied.", "Awesomium", MB_ICONERROR);
	//		break;
	//	case  kError_ObjectGone:      ///< The object no longer exists.
	//		MessageBoxA(0, "The object no longer exists.", "Awesomium", MB_ICONERROR);
	//		break;
	//	case  kError_ConnectionGone:  ///< The IPC connection no longest exists.
	//		MessageBoxA(0, "The IPC connection no longest exists.", "Awesomium", MB_ICONERROR);
	//		break;
	//	case  kError_TimedOut:        ///< The operation timed out.
	//		MessageBoxA(0, "The operation timed out.", "Awesomium", MB_ICONERROR);
	//		break;
	//	case  kError_WebViewGone:     ///< The WebView no longer exists.
	//		MessageBoxA(0, "The WebView no longer exists.", "Awesomium", MB_ICONERROR);
	//		break;
	//	case  kError_Generic:         ///< A generic error was encountered.
	//		MessageBoxA(0, "A generic error was encountered.", "Awesomium", MB_ICONERROR);
	//		break;
	//	}
	//}

	webCore->Update();
	return true;
}

void CWebBrowser::TextureInit(IDirect3DDevice9* g_D3DDev)
{
	if (!webView)
		return;

	TerminateTexture();
	D3DXCreateTexture(g_D3DDev, w_width, w_height, 1, D3DUSAGE_DYNAMIC, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &tWebPNG);
	D3DXCreateSprite(g_D3DDev, &sWebPNG);
	surface = (BitmapSurface*)webView->surface();	
}

void CWebBrowser::TerminateTexture()
{
	SAFE_RELEASE(tWebPNG);
	SAFE_RELEASE(sWebPNG);
}

void CWebBrowser::TerminateWeb()
{
	if (webView != NULL) webView->Stop();
	if (webView != NULL) webView->Destroy();
	if (webCore != NULL) webCore->Shutdown();
	webView = NULL;
	webCore = NULL;
}

void CWebBrowser::Reload()
{
	if(webView) webView->Reload(false);
}

void CWebBrowser::OnReset()
{
	TerminateTexture();
}

void CWebBrowser::Render()
{
	if (!webCore || !webView)
		return;

	webCore->Update();
	if (!surface)
		return;

	if (surface->is_dirty() && tWebPNG) {
		D3DLOCKED_RECT lockedRect;
		HRESULT lock = tWebPNG->LockRect(0, &lockedRect, NULL, D3DLOCK_DISCARD | D3DLOCK_DONOTWAIT);
		if (SUCCEEDED(lock))
		{
			Rect rect;
			unsigned char* destBuffer = static_cast<unsigned char*>(lockedRect.pBits);
			surface->CopyTo(destBuffer, lockedRect.Pitch, (int)4, false, false);
			tWebPNG->UnlockRect(0);
		}
	}
	D3DXMATRIX		mat2;
	D3DXVECTOR2 axisWeb = D3DXVECTOR2(0.0f, 0.0f);
	if (sWebPNG && tWebPNG)
	{
		D3DXMatrixTransformation2D(&mat2, NULL, 0.0f, NULL, NULL, 0.0f, &axisWeb);
		sWebPNG->Begin(D3DXSPRITE_ALPHABLEND);
		sWebPNG->SetTransform(&mat2);
		sWebPNG->Draw(tWebPNG, NULL, NULL, NULL, 0xFFFFFFFF);
		sWebPNG->End();
	}
}

bool CWebBrowser::ProcessControl(HWND wnd, UINT umsg, WPARAM wparam, LPARAM lparam)
{
	if (!webView)
		return false;

	//WebKeyboardEvent wke(umsg, wparam, lparam);
	//webView->InjectKeyboardEvent(wke);

	switch (umsg)
	{
	case WM_LBUTTONDOWN:
	case WM_LBUTTONUP:
	{
		if (umsg == WM_LBUTTONDOWN)
			webView->InjectMouseDown(MouseButton::kMouseButton_Left);
		else
			webView->InjectMouseUp(MouseButton::kMouseButton_Left);
	}
	break;

	case WM_RBUTTONDOWN:
	case WM_RBUTTONUP:
	{
		if (umsg == WM_RBUTTONDOWN)
			webView->InjectMouseDown(MouseButton::kMouseButton_Right);
		else
			webView->InjectMouseUp(MouseButton::kMouseButton_Right);
	}
	break;

	case WM_MBUTTONDOWN:
	case WM_MBUTTONUP:
	{
		if (umsg == WM_MBUTTONDOWN)
			webView->InjectMouseDown(MouseButton::kMouseButton_Middle);
		else
			webView->InjectMouseUp(MouseButton::kMouseButton_Middle);
	}
	break;

	case WM_MOUSEWHEEL:
	{
		int zDelta = GET_WHEEL_DELTA_WPARAM(wparam);
		webView->InjectMouseWheel(zDelta, 0);
	}
	break;

	case WM_MOUSEMOVE:
	{
		POINT cursor_pos;
		GetCursorPos(&cursor_pos);
		ScreenToClient(wnd, &cursor_pos);
		webView->InjectMouseMove(cursor_pos.x, cursor_pos.y);
	}
	break;

	default: return false;

	}

	return true;
}

JSValue CWebBrowser::ExecuteScript(const char* scr)
{
	if (!webView) return JSValue(NULL);
	
	return webView->ExecuteJavascriptWithResult( WSLit(scr), WSLit("") );
}

JSValue CWebBrowser::ExecuteScript(const wchar_t* scr)
{
	if (!webView) return JSValue(NULL);
	
	WebString wstr;
	wstr.Clear();
	wstr.Append( WebString( (const wchar16*)scr ) );

	return webView->ExecuteJavascriptWithResult( wstr, WSLit("") );
}

void CWebBrowser::JSRecvMessageA( const char* message_object )
{
	if (!webView)
		return;

	const char* sc = std::string("RecvMessageA(")
		.append("'")
		.append(message_object)
		.append("'")
		.append(");")
		.c_str()
		;
	webView->ExecuteJavascript( WSLit(sc), WSLit("") );

}
#endif