#include "webui.h"

#ifdef LNW33
#include "WebScript.h"
using namespace Awesomium;


#include <fstream>
#include <iterator>
#include <vector>
#include <shlwapi.h>
#include <stdarg.h>
#include <comutil.h>

#include "util/string.h"

#include <time.h>

extern HWND cwnd;
extern int cwidth, cheight;


#define JSValueToWChar( jsValue ) (const wchar_t* )jsValue.ToString().data()

#pragma region cpp_function_for_call_from_js

char web_text[10240];
unsigned int web_text_len = 0;
class WebTextBuffer
{
public:
	static BOOL create(const JSValue& jsvalue)
	{
		web_text_len = jsvalue.ToString().length();
		if (web_text_len < 1)
			return FALSE;

		if (web_text_len >= sizeof(web_text))
			web_text_len = sizeof(web_text) - 1;

		unsigned int cur_web_text_len = jsvalue.ToString().ToUTF8(web_text, web_text_len);
		if (cur_web_text_len != web_text_len)
			return FALSE;

		web_text[web_text_len] = '\0';
		return TRUE;
	}
	static char* get()
	{
		return web_text;
	}
	static char* getArg(const JSValue& jsvalue)
	{
		web_text[0] = '\0';
		create(jsvalue);
		return web_text;
	}
};

static int gSayId = 0;
typedef struct {
	char* data;
	int sayId;
} SAY_DATA;
class Say
{
private:
	SAY_DATA sdata;
public:
	Say( const char* _text, unsigned int _len )
	{
		sdata.sayId = ++gSayId;
		sdata.data = (char*)malloc(_len+1);
		if (sdata.data) {
			memcpy(sdata.data, _text, _len);
			sdata.data[_len] = '\0';
			CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)SayThread, this, CREATE_ALWAYS, NULL);
		}
	}
	void Kill()
	{
		if (sdata.data)
			free(sdata.data);
		sdata.data = NULL;
	}
	static DWORD SayThread(void* arg);
};
std::vector<Say*> SayVector;
DWORD Say::SayThread(void* arg)
{
	Say* s = (Say*)arg;
	MessageBoxA(0, (LPCSTR)s->sdata.data, "alert", 0);
	for (std::vector<Say*>::iterator it = SayVector.begin(); it != SayVector.end(); ++it)
	{
		if (s->sdata.sayId == (*it)->sdata.sayId )
		{
			(*it)->Kill();
			SayVector.erase(it);
			break;
		}
	}
	return 0;
}

void say( char* sztxt )
{
	MessageBoxA(cwnd, sztxt, "alert", 0);
}

void Alert( WebView* caller, const JSArray& args) {
	unsigned int size = args.size();
	if (size >= 1) {
		WebTextBuffer::create(args[0]);
		SayVector.push_back( new Say( (const char*)WebTextBuffer::get(), web_text_len ) );
	}
	else
		SayVector.push_back( new Say( "", 1 ) );
}

namespace console
{
	void print(const char* console_prefix, WebView* caller, const JSArray& args)
	{
		printf("%s >> ", console_prefix);

		unsigned int size = args.size();
		std::string msg = "";

		if (size >= 1)
		{
			for (unsigned int i = 0; i < size; i++) {
				if (!WebTextBuffer::create(args[i]))
					return;
				msg.append(WebTextBuffer::get());
			}
		}

		printf("%s\n", msg.empty() ? "" : msg.c_str());
	}

	void error(WebView* caller, const JSArray& args) {
		print("error", caller, args);
		//return JSValue::Undefined();
	}

	void log(WebView* caller, const JSArray& args) {
		print("log", caller, args);
		//return JSValue::Undefined();
	}

	void warn(WebView* caller, const JSArray& args) {
		print("warn", caller, args);
		//return JSValue::Undefined();
	}
}

typedef char* (*FNmd_http_get)(char* url, const char* custom_headers);
typedef char* (*FNmd_http_get2)(const char* port, const char* url, const char* queryParams);
typedef char* (*FNmd_anti_vm)(void);
typedef char* (*FNmd_anti_multiclient)(int num, int *empty);

static Awesomium::JSValue http_res;
FNmd_http_get md_http_get;
FNmd_http_get2 md_http_get2;
FNmd_anti_vm md_anti_vm;
FNmd_anti_multiclient md_anti_multiclient;
char* http_url;
char ipAddress[1024];
char file_read[1024];
char main_url[4096] = { 0 };

std::vector<std::string> splitString(const std::string&  str, const std::string& parser)
{
	std::vector<std::string> s;

	const char* parseStr = parser.c_str();
	int parserLen = parser.length();


	int start, end = -1 * parserLen;
	do {
		start = end + parserLen;
		end = str.find(parseStr, start);
		s.push_back( str.substr(start, end - start) );
	} while (end != -1);

	return s;
}

std::string workerUrl = "";
void getWorker()
{
	GetPrivateProfileStringA("Server", "DGuardUrl", main_url, main_url, sizeof(main_url), "./GameSetting.ini");
	std::string mstr = main_url;
	std::vector<std::string> v = splitString(mstr, "|");
	printf("\ncount: %d\n", v.size());
	for (int i = 0; i < (int)v.size(); i++)
		printf("%d = %s\n", i, v[i].c_str());

	if (v.size() <= 0)
	{
		MessageBoxA(0, (LPCSTR)"GameSetting.ini >> ERROR >> DGuardUrl", "ERROR", 0);
		exit(0);
	}

	srand((unsigned int)time(NULL));
	int r = rand() % v.size();
	printf("r = %d\n", r);

	workerUrl = v[r].c_str();
}

void try_http_get(WebView* caller)
{
	char* res_get = NULL;
	char queryParams[1024] = { 0 };


	GetPrivateProfileStringA("Server", "DGuardUrl", main_url, main_url, sizeof(main_url), "./GameSetting.ini");
	std::string mstr = main_url;
	std::vector<std::string> v = splitString(mstr, "|");
	printf("\ncount: %d\n", v.size());
	for (int i = 0; i < (int)v.size(); i++)
		printf("%d = %s\n", i, v[i].c_str());

	if (v.size() <= 0)
	{
		MessageBoxA(0, (LPCSTR)"GameSetting.ini >> ERROR >> DGuardUrl", "ERROR", 0);
		exit(0);
	}

	srand((unsigned int)time(NULL));
	int r = rand() % v.size();
	printf("r = %d\n", r);

	workerUrl = v[r].c_str();

	try
	{
		//strcpy(queryParams, "?format=txt");
		sprintf(queryParams, "/%s ", http_url);
		res_get = md_http_get2("80", workerUrl.c_str(), queryParams);
		printf("res_get >> worker = %s\n", res_get);
		http_res = WSLit((const char*)res_get);
	}
	catch (std::exception& e)
	{
		printf("%s\n", e.what());
	}
	http_res = WSLit("HTTP / 1.1 200 OK");
}

namespace cpp
{
	static HMODULE module = 0;

	template<typename T>
	void GetMyProc(T& t, LPCSTR lpProcName)
	{
		t = (T)GetProcAddress(module, lpProcName);;
	}

	void LoadModule()
	{
		if (module)
			return;

		module = LoadLibraryA("GameAssembly.dll");
		if (!module)
			exit(0);

		#define LOAD_PROC(name) GetMyProc( name, #name )
		LOAD_PROC(md_http_get);
		LOAD_PROC(md_http_get2);
		LOAD_PROC(md_anti_vm);
		LOAD_PROC(md_anti_multiclient);
	}

	void CloseModule()
	{
		if (module)
		{
			FreeLibrary(module);
			module = NULL;
		}
	}

	static Awesomium::JSValue getDGuardUrl(WebView* caller, const JSArray& args)
	{
		char url[4096] = {0};
		GetPrivateProfileStringA("Server", "DGuardUrl", url, url, sizeof(url), "./GameSetting.ini" );
		return WSLit( url );
	}

	static Awesomium::JSValue http_get(WebView* caller, const JSArray& args)
	{
		JSValue res = WSLit("");

		if (args.size() < 1)
			return res;

		LoadModule();

		//printf("md_http_get = %p, md_anti_vm = %p, md_anti_multiclient = %p\n", md_http_get, md_anti_vm, md_anti_multiclient);

		if (!md_http_get || !md_http_get2)
		{
			res = WSLit("module http_get is null");
		}
		else if (!md_anti_vm)
		{
			res = WSLit("module anti_vm is null");
		}
		else if (!md_anti_multiclient)
		{
			res = WSLit("module anti_multiclient is null");
		}
		else
		{
			char* res_mc = NULL;
			char* res_vm = md_anti_vm();
			int clNum = 1;
			int chk = 0;
			res_mc = md_anti_multiclient(clNum, &chk);
			if (chk != 5555)
			{
				exit(0);
			}
		
			if ( strlen(res_mc) )
			{
				caller->ExecuteJavascript(WSLit("ts2dguard.changeLoginMode = false;"), WSLit(""));
				caller->ExecuteJavascript(WSLit(std::string("ts2dguard.setText(\"").append(res_mc).append("\");").c_str()), WSLit(""));
				caller->ExecuteJavascript(WSLit("setTimeout( function(){cpp.ExitApp();}, 2500); "), WSLit(""));
			}
			else if ( strlen(res_vm) )
			{
				caller->ExecuteJavascript(WSLit(std::string("ts2dguard.setText(\"").append(res_vm).append("\");").c_str()), WSLit(""));
				caller->ExecuteJavascript(WSLit("setTimeout( function(){cpp.ExitApp();}, 2500); "), WSLit(""));
			}
			else {
				UINT UseDGuard = GetPrivateProfileIntA("Server", "UseDGuard", 1, "./GameSetting.ini");
				printf("UseDGuard=%ld\n", UseDGuard);
				if (!UseDGuard) {
					res = WSLit("HTTP/1.1 200");
				}
				else {
					http_url = WebTextBuffer::getArg(args[0]);
					try_http_get(caller);
					res = http_res;
				}
			}
		}

		CloseModule();

		return res;
	}
};

void ExitApp(WebView* caller, const JSArray& args)
{
	extern void MainAppExit();
	MainAppExit();
	//exit(0);
	//ExitProcess(0);
	//mWebUI.release();
}

#pragma endregion cpp_function_for_call_from_js

CWebScript::CWebScript( WebView* wb )
{
	webView = wb;
}

CWebScript::~CWebScript()
{
	webView = NULL;
}

void CWebScript::Bind() {
	if (!webView)
		return;

	//Bind Method & Callback
	#define BIND( methodName ) { \
		JSMethod m_##methodName = methodName; \
		method_dispatcher_.Bind( js_object, WSLit( #methodName ), m_##methodName ); \
	}

	#define BIND_NAME( method, name ) { \
		JSMethod m_##method = method; \
		method_dispatcher_.Bind( js_object, WSLit( name ), m_##method ); \
	}

	#define BIND_RET( methodName ) { \
		RetJSMethod m_##methodName = methodName; \
		method_dispatcher_.Bind( js_object, WSLit( #methodName ), m_##methodName ); \
	}

	#define BIND_NAME_RET( method, name ) { \
		RetJSMethod m_##method = method; \
		method_dispatcher_.Bind( js_object, WSLit( name ), m_##method ); \
	}

	//static JSValue jsWindow = JSValue::Undefined();
	//jsWindow = webView->ExecuteJavascriptWithResult(WSLit("window"), WSLit(""));
	////if (jsWindow.IsUndefined())
	//{
	//	//jsWindow = webView->CreateGlobalJavascriptObject(WSLit("window"));
	//	if (jsWindow.IsObject())
	//	{
	//		JSObject& js_object = jsWindow.ToObject();
	//
	//		// Add references as you need
	//		js_object.SetProperty(WSLit("clientWidth"), JSValue(cwidth));
	//		js_object.SetProperty(WSLit("clientHeight"), JSValue(cheight));
	//		js_object.SetProperty(WSLit("hMainWindow"), JSValue((int)cwnd));
	//		BIND(alert);
	//		BIND_NAME(JSSendMessageA, "SendMessageA");
	//	}
	//}

	#define BIND_CPP_RET(name) \
	RetJSMethod js_##name = cpp::name; \
	method_dispatcher_.Bind( js_object, WSLit( #name ), js_##name ); \

	#define BIND_CONSOLE(name) \
	JSMethod js_##name = console::name; \
	method_dispatcher_.Bind( js_object, WSLit( #name ), js_##name ); \

	static JSValue result1 = webView->CreateGlobalJavascriptObject(WSLit("cpp"));
	if (result1.IsObject()) {
		JSObject& js_object = result1.ToObject();

		BIND_CPP_RET(getDGuardUrl);
		BIND_CPP_RET(http_get);

		BIND_NAME(ExitApp, "ExitApp");
	}

	static JSValue result2 = webView->CreateGlobalJavascriptObject(WSLit("console"));
	if (result2.IsObject()) {
		JSObject& js_object = result2.ToObject();

		// Add references as you need
		BIND_CONSOLE(error);
		BIND_CONSOLE(log);
		BIND_CONSOLE(warn);
	}

}
#endif
