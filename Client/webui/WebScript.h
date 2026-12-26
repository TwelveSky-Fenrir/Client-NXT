#pragma once
#include <Awesomium/WebCore.h>
#include <Awesomium/BitmapSurface.h>
#include <Awesomium/STLHelpers.h>
#include <Awesomium/WebKeyboardEvent.h>
#include "method_dispatcher.h"

class CWebScript
{
private:
	Awesomium::WebView* webView;
public:
	CWebScript(Awesomium::WebView* wb);
	~CWebScript();
	void  Bind();
};
