#include "webui.h"

#ifdef LNW33
#include "method_dispatcher.h"

MethodDispatcher method_dispatcher_;
MethodDispatcher::MethodDispatcher()
{
}

template<typename MAP_TYPE, typename RET_TYPE>
bool MethodDispatcher_BindFn(MAP_TYPE& method_map, JSObject& object, const WebString& name, bool has_return_value, RET_TYPE callback)
{
    // We can't bind methods to local JSObjects
    if (object.type() == kJSObjectType_Local)
        return false;

    ObjectMethodKey key(object.remote_id(), name);
    
    MAP_TYPE::const_iterator it = method_map.find(key);
    if (it == method_map.end())
    {
        object.SetCustomMethod(name, has_return_value);
        method_map[key] = callback;
    }

    return true;
}

void MethodDispatcher::Bind(JSObject& object, const WebString& name, JSMethod callback) {
    if (MethodDispatcher_BindFn(method_map, object, name, false, callback))
    {
        wprintf(L"Bind void Function for JS -> %ld:%s\n", object.remote_id(), (LPWSTR)name.data());
    }
}

void MethodDispatcher::Bind(JSObject& object, const WebString& name, RetJSMethod callback) {
    if (MethodDispatcher_BindFn(ret_method_map, object, name, true, callback))
    {
        wprintf(L"Bind Return Function for JS -> %ld:%s\n", object.remote_id(), (LPWSTR)name.data());
    }
}

#define ANY_REMOTE TRUE
template<typename MAP_TYPE>
void AnyRemoteMethodCall(
    BOOL use_any_remote_id,
    WebView* caller,
    unsigned int remote_object_id,
    const WebString& method_name,
    const JSArray& args,
    const MAP_TYPE& method_map
)
{
    //wprintf(L"AnyRemoteMethodCall -> %ld:%s\n", remote_object_id, (LPWSTR)method_name.data());
    //if exist
    if ( use_any_remote_id )
    {
        // Find the method that matches the object id + method name
        MAP_TYPE::const_iterator it = method_map.find( ObjectMethodKey(remote_object_id, method_name) );
    
        // Call the method
        if (it != method_map.end())
        {
            it->second(caller, args);
            return;
        }
        //return default_ret;
    }
    for (MAP_TYPE::const_iterator it = method_map.begin(); it != method_map.end(); ++it) {
        if (lstrcmpW((LPCWSTR)(*it).first.second.data(), (LPCWSTR)method_name.data()) == 0)
        {
            if (it != method_map.end())
            {
                it->second(caller, args);
                return;
            }
        }
    }
}
template<typename MAP_TYPE, typename DEFAULT_RET>
DEFAULT_RET AnyRemoteMethodCallRet(
    BOOL use_any_remote_id,
    WebView* caller,
    unsigned int remote_object_id,
    const WebString& method_name,
    const JSArray& args,
    const MAP_TYPE& method_map,
    const DEFAULT_RET& default_ret
)
{
    //wprintf(L"AnyRemoteMethodCallRet -> %ld:%s\n", remote_object_id, (LPWSTR)method_name.data());
    //if exist
    if ( use_any_remote_id )
    {
        // Find the method that matches the object id + method name
        MAP_TYPE::const_iterator it = method_map.find(ObjectMethodKey(remote_object_id, method_name));
    
        // Call the method
        if (it != method_map.end())
        {
            return it->second(caller, args);
        }
        //return default_ret;
    }
    for (MAP_TYPE::const_iterator it = method_map.begin(); it != method_map.end(); ++it) {
        if (lstrcmpW((LPCWSTR)(*it).first.second.data(), (LPCWSTR)method_name.data()) == 0)
        {
            if (it != method_map.end())
                return it->second(caller, args);
        }
    }

    return default_ret;
}

void MethodDispatcher::OnMethodCall( WebView* caller, unsigned int remote_object_id, const WebString& method_name, const JSArray& args )
{
    AnyRemoteMethodCall( ANY_REMOTE, caller, remote_object_id, method_name, args, method_map );
}

JSValue MethodDispatcher::OnMethodCallWithReturnValue( WebView* caller, unsigned int remote_object_id, const WebString& method_name, const JSArray& args ) {    
    return AnyRemoteMethodCallRet( ANY_REMOTE, caller, remote_object_id, method_name, args, ret_method_map, JSValue::Undefined() );
}

#endif
