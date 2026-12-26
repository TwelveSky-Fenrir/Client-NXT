#pragma once

#include <Awesomium/WebCore.h>
//#include <functional>
#include <map>


using namespace Awesomium;

typedef std::pair<unsigned int, WebString> ObjectMethodKey;
typedef void(*JSMethod)(WebView*, const JSArray&);
typedef JSValue (*RetJSMethod)(WebView*, const JSArray&);

typedef std::map<ObjectMethodKey, JSMethod> MethodMap;
typedef std::map<ObjectMethodKey, RetJSMethod> RetMethodMap;

class MethodDispatcher : public JSMethodHandler {
public:
    MethodDispatcher();

    void Bind(JSObject& object, const WebString& name, JSMethod callback);
    void Bind(JSObject& object, const WebString& name, RetJSMethod callback);

    // Inherited from JSMethodHandler
    void OnMethodCall(WebView* caller, unsigned int remote_object_id, const WebString& method_name, const JSArray& args);

    // Inherited from JSMethodHandler
    JSValue OnMethodCallWithReturnValue(WebView* caller, unsigned int remote_object_id, const WebString& method_name, const JSArray& args);

protected:
    MethodMap method_map;
    RetMethodMap ret_method_map;
};
extern MethodDispatcher method_dispatcher_;