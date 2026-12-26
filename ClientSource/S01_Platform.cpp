#include "H01_Platform.h"
#include "H02_GNetwork.h"
#include "H07_GUI.h"

#include "AntiEngine.h"

#ifdef LNW33
#include "webui/webui.h"
Awesomium::webui mWebUI;
#endif

#define PREVENT_SANDBOX


char* PLATFORM_NAME;
HMODULE hReshade3DDll = NULL;
HMODULE hReshade32Dll = NULL;
HMODULE hTS2D3D11Dll = NULL;
HMODULE hTS2D3DXVKDll = NULL;
HMODULE hTS2D3DXVKGIDll = NULL;

extern void ImGUIStart();
extern char GlobalFont[100];
extern const char* LanguageINI;
extern D3DXFONT_DESC clientFont;
extern BOOL bIsShowDamage;
HMODULE hDllModule = NULL;
BOOL hFullScreen = TRUE;

//#define USE_BT
#ifdef USE_BT
#pragma comment (lib, "../../Lib/BugTrap.lib")
#include "../../Lib/BugTrap/BugTrap.h"
static void InitBugTrap(const char* tAppName)
{
	BT_SetAppName(tAppName);
	BT_SetFlags(BTF_DETAILEDMODE);
	BT_InstallSehFilter();
}
#endif

static int atoi(const std::string& str)
{
	return atoi(str.c_str());
}

static int ShowError(const char* lpText, ...)
{
	char tBuffer[1000];
	va_list args;
	va_start(args, lpText);
	vsprintf(tBuffer, lpText, args);
	va_end(args);
	MessageBoxA(NULL, tBuffer, PLATFORM_NAME, MB_OK | MB_SYSTEMMODAL);
	return 0;
}

static int WriteLog(const char* lpText, ...)
{
	char tBuffer[1000];
	va_list args;
	va_start(args, lpText);
	vsprintf(tBuffer, lpText, args);
	va_end(args);
	mUTIL->WRITE_FOR_LOG(tBuffer);
	return 0;
}

BOOL WINAPI ConsoleHandler(DWORD cEvent)
{
	mApp->hAbortProgram = TRUE;
	return TRUE;
}

void MainAppExit()
{
	mApp->hAbortProgram = TRUE;
}

int CALLBACK WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
	STR_ENCRYPT_START
#ifdef PREVENT_SANDBOX
		if (GetModuleHandleA("sbiedll.dll"))
		{
			return 0;
		}
#endif

#ifdef _USREXE
	DllInit(0);
#endif

#ifdef LNW33
	//extern void LoadFromMemory();
	//extern void LoadFromFile();
	//LoadFromMemory();
	//LoadFromFile();
#endif

	extern void PtrHelper_Init();
	PtrHelper_Init();

	//DenyAccess();

#ifdef USE_BT
	InitBugTrap(PLATFORM_NAME);
#endif

	mMYINFO->mScreenXPosSize = 1024.0f;
	mMYINFO->mScreenYPosSize = 768.0f;
	mMYINFO->mScreenSort = 2;
	mMYINFO->mScreenXSize = 1024;
	mMYINFO->mScreenYSize = 768;
	mMYINFO->mServerType = 0;

#ifndef _USRUNITY
#pragma region init_params
	size_t npos;
	std::string str;
	std::vector<std::string> params;
	std::string delimiter;
	char* token;

	str = lpCmdLine;
	//str = "/0/1/2/1024/768";
	npos = str.find("/");//find first /
	if (npos != -1)
	{
		str = str.substr(npos, str.length() - npos);
	}

	if (str.length() < 1 || str.c_str()[0] != '/')//if first character is not /
	{
		return ShowError("[Error::PARAMETER]");
	}

	params.clear();
	delimiter = "/";
	token = strtok((char*)str.c_str(), delimiter.c_str());
	while (token != NULL)
	{
		params.push_back(token);
		token = strtok(NULL, delimiter.c_str());
	}
	for (int i = 0; i < (int)params.size(); i++)
	{
		printf("arg[%d] = %s\n", i, params.at(i).c_str());
	}

	if (params.size() < 5)
	{
		return ShowError("[Error::PARAMETER10]");
	}

	int param = 0;
	str = params.at(param).c_str();
	if (str.length() != 1)//0 or test mode
	{
		return ShowError("[Error::PARAMETER%d]", param + 1);
	}
	mMYINFO->mServerType = atoi(str);

	//param++;
	//str = params.at(param).c_str();
	//if (str.length() < 1 || str.length() > 3)//100
	//{
	//    return ShowError("[Error::PARAMETER%d]", param + 1);
	//}

	param++;
	str = params.at(param).c_str();
	if (str.length() != 1)//0 or 1 = full screen,  or 2 = window mode
	{
		return ShowError("[Error::PARAMETER%d]", param + 1);
	}
	mMYINFO->mScreenSort = atoi(str);

	param++;
	str = params.at(param).c_str();
	if (str.length() < 1 || str.length() > 4)//1024 = screen width
	{
		return ShowError("[Error::PARAMETER%d]", param + 1);
	}
	mMYINFO->mScreenXSize = atoi(str);

	param++;
	str = params.at(param).c_str();
	if (str.length() < 1 || str.length() > 4)//768 = screen height
	{
		return ShowError("[Error::PARAMETER%d]", param + 1);
	}
	mMYINFO->mScreenYSize = atoi(str);

	param++;
	str = params.at(param).c_str();

	std::vector<BYTE> bytes;
	if (str.length() % 2 != 0) {
		return ShowError("[Error::PARAMETER%d]", param + 1);
	}
	for (size_t i = 0; i < str.length(); i += 2)
	{
		std::string byteString = str.substr(i, 2);
		char* pEnd;
		BYTE byte = static_cast<BYTE>(strtol(byteString.c_str(), &pEnd, 16));
		if (*pEnd != 0) {
			return ShowError("Invalid hex digit found.");
		}
		bytes.push_back(byte ^ 0xA0);
	}
	DWORD tickValue = *(DWORD*)(&bytes[0]);
	if (*(DWORD*)(&bytes[0]) + 10000 < GetTickCount())
		return ShowError("Please launch the client using the official launcher!");

#if defined(MG5ORIGIN)
	//if (params.size() >= 5)
	//{
	//    param++;
	//    str = params.at(param).c_str();
	//    mMYINFO->mUseWebPassword = atoi(str);
	//}
	//if (params.size() >= 6)
	//{
	//    param++;
	//    str = params.at(param).c_str();
	//    if (str.length() < 1 || str.length() > 72)//web password
	//    {
	//        return ShowError("[Error::PARAMETER%d]", param + 1);
	//    }
	//}
#else
	//param++;
	//str = params.at(param).c_str();
	//if (str.length() < 1 || str.length() > 100)//uid ignore for hungame or login on web
	//{
	//    return ShowError("[Error::PARAMETER%d]", param + 1);
	//}
	//strcpy(mMYINFO->uID, str.c_str() );
	//
	//param++;
	//str = params.at(param).c_str();
	//if (str.length() < 1 || str.length() > 100)//upw ignore for hungame or login on web
	//{
	//    return ShowError("[Error::PARAMETER%d]", param + 1);
	//}
	//strcpy(mMYINFO->uID, str.c_str() );
#endif
#pragma endregion init_params
#endif

	lpCmdLine = 0;
	HWND hWnd;
	WNDCLASSEX wCls;
	RECT rc;
	MSG nMss = { 0 };
	int X = 0, Y = 0, Width = mMYINFO->mScreenXSize, Height = mMYINFO->mScreenYSize;
	DWORD dwExStyle = WS_EX_APPWINDOW;
	DWORD dwStyle = WS_POPUP;

	ZeroMemory(&wCls, sizeof(wCls));
	wCls.cbSize = sizeof(WNDCLASSEX);
	wCls.style = CS_HREDRAW | CS_VREDRAW;
	wCls.lpfnWndProc = WinMainProcedure;
	wCls.cbClsExtra = 0;
	wCls.cbWndExtra = 0;
	wCls.hInstance = hInstance;
#include "Resource/resource.h"
	wCls.hIcon = LoadIconA(hInstance, (LPCSTR)IDI_TWELVESKY2);
	wCls.hCursor = LoadCursorA(0, IDC_ARROW);
	wCls.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
	wCls.lpszMenuName = NULL;
	wCls.lpszClassName = PLATFORM_NAME;
	wCls.hIconSm = NULL;
	if (!RegisterClassExA(&wCls))
	{
		return ShowError("[Error::RegisterClassEx()]");
	}
	if (mMYINFO->mScreenSort == 2)
	{
		hFullScreen = FALSE;
		dwExStyle = 0;
		dwStyle = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_VISIBLE;
		if (!SetRect(&rc, 0, 0, mMYINFO->mScreenXSize, mMYINFO->mScreenYSize))
		{
			return ShowError("[Error::SetRect()]");
		}
		if (!AdjustWindowRect(&rc, dwStyle, 0))
		{
			return ShowError("[Error::AdjustWindowRect()]");
		}
		Width = rc.right - rc.left;
		Height = rc.bottom - rc.top;
		X = GetSystemMetrics(SM_CXSCREEN) / 2 - (rc.right - rc.left) / 2;
		Y = GetSystemMetrics(SM_CYSCREEN) / 2 - (rc.bottom - rc.top) / 2;
	}
	hWnd = CreateWindowExA(dwExStyle, PLATFORM_NAME, PLATFORM_NAME, dwStyle, X, Y, Width, Height, 0, 0, hInstance, 0);
	if (!hWnd)
	{
		return ShowError("[Error::CreateWindowEx()]");
	}

	char tWinTitle[100];


#ifdef LNW33
#ifdef LNW33EU
#define TITLE_EXE_TEXT "ProjectDEV"
#else
#define TITLE_EXE_TEXT "Lnw33.12sky2.online"
#endif
#else
#define TITLE_EXE_TEXT "elw.12sky2.online"
#endif

#ifdef _USREXE
#define TITLE_BUILD_TYPE    "EXE"
#else
#define TITLE_BUILD_TYPE    "DLL"
#endif

	sprintf(tWinTitle, "%s | Build %s [%s %s] ", TITLE_EXE_TEXT, TITLE_BUILD_TYPE, __DATE__, __TIME__);
	SetWindowTextA(hWnd, tWinTitle);

	ShowWindow(hWnd, SW_SHOW);
	UpdateWindow(hWnd);

#ifndef USE_BT
	//LoadLibraryA( "AntiHack.dll" );
	//if (CAntiCheat::IsCheating() )
	//{
	//    DllExit();
	//    return FALSE;
	//}
	if (CAntiCheat::IsCosmos())
	{
		MessageBoxA(NULL, "Detected : Cosmos", "Anti Cheat", (MB_OK | MB_SYSTEMMODAL));
		DllExit();
		return FALSE;
	}
	STR_ENCRYPT_END
		if (!CAntiCheat::Init())
		{
			DllExit();
			return FALSE;
		}
	//if ( !CAntiMultiClient::Init(2))
	//{
	//    DllExit();
	//    return FALSE;
	//}
#endif

	mGXD->InitForSound();
	if (!ApplicationInit(hInstance, hWnd))
	{
		ShowError("[Error::ApplicationInit()]");

#ifdef _USRDLL
#ifndef _USRUNITY
		DllExit();
#else
		free(PLATFORM_NAME);
#endif
#endif

		ApplicationFree();
		return 0;
	}
	SendMessageA(ImmGetDefaultIMEWnd(hWnd), WM_IME_CONTROL, (WPARAM)IMC_CLOSESTATUSWINDOW, (LPARAM)0);

#ifndef _USRUNITY
	while (TRUE)
	{
		if (PeekMessageA(&nMss, NULL, 0, 0, PM_REMOVE))
		{
			TranslateMessage(&nMss);
			DispatchMessageA(&nMss);
			if (nMss.message == WM_QUIT)
				break;
		}
		else
		{

			mPOINTER->Set2();

			ApplicationMain();

			if (mApp->hAbortProgram)
				break;

#ifndef LNW33
			if (auto_cpu_gpu && !mApp->hActiveProgram)
			{
				Sleep(1);
			}
#endif
		}
	}
#else
	HACCEL hAccelTable = LoadAcceleratorsA(NULL, "");
	while (GetMessage(&nMss, NULL, 0, 0))
	{
		if (!TranslateAccelerator(nMss.hwnd, hAccelTable, &nMss))
		{
			TranslateMessage(&nMss);
			DispatchMessage(&nMss);
		}
	}
#endif

	ApplicationFree();

#ifdef USE_BT
	DestroyWindow(hWnd);
	printf("closing...\n");
	Sleep(1000);
#endif

	return EXIT_SUCCESS;
}

#ifndef IMGUI_IMPL_API
#define IMGUI_IMPL_API
#endif
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT nMss, WPARAM wPrm, LPARAM lPrm);

LRESULT CALLBACK WinMainProcedure(HWND hWnd, UINT nMss, WPARAM wPrm, LPARAM lPrm)
{
#ifndef _USRUNITY
	if (ImGui_ImplWin32_WndProcHandler(hWnd, nMss, wPrm, lPrm))
		return 1;

#ifdef LNW33
	if (nMss == WM_DESTROY)
	{
		mWebUI.release();
	}
	extern BOOL mConnectFirewall;
	if (mWebUI.proc(hWnd, nMss, wPrm, lPrm))
	{
		if (!mConnectFirewall)
		{
			if ((nMss == WM_LBUTTONDOWN || nMss == WM_LBUTTONUP))
			{
				Awesomium::JSValue cf = mWebUI.callJS("getCustomFocus()");
				if (cf.IsBoolean() && cf.ToBoolean())
				{
					return 0;
				}
			}
			//return 1;
		}
	}
#endif

	switch (nMss)
	{
	case WM_DESTROY:
		if (mApp)
			mApp->hAbortProgram = TRUE;
		PostQuitMessage(0);
		return 0;

#ifndef CLICK_X_TO_CLOSE_WINDOW
	case WM_CLOSE:
		return 0;
#endif
	case WM_QUIT:
		return 0;
	case WM_ACTIVATEAPP:
		if (mApp)
			mApp->hActiveProgram = (BOOL)wPrm;
		mCHOICEUI->m01Active = 0;
		mCHOICEUI->OffForDeath();
		return 0;
	case WM_KEYDOWN:
		if (wPrm == VK_RETURN)
		{
			mBASICUI->ProcessEnterForEditBox00();
			return 0;
		}
		break;
	case WM_LBUTTONDOWN:
		SetCapture(mApp->hMainWindow);
		mTS_INPUT->LBUTTONDOWN(LOWORD(lPrm), HIWORD(lPrm));
		return 0;
	case WM_LBUTTONUP:
		ReleaseCapture();
		mTS_INPUT->LBUTTONUP(LOWORD(lPrm), HIWORD(lPrm));
		return 0;
	case WM_RBUTTONDOWN:
		SetCapture(mApp->hMainWindow);
		mTS_INPUT->RBUTTONDOWN(LOWORD(lPrm), HIWORD(lPrm));
		return 0;
	case WM_RBUTTONUP:
		ReleaseCapture();
		mTS_INPUT->RBUTTONUP(LOWORD(lPrm), HIWORD(lPrm));
		return 0;
	case WM_MBUTTONDOWN:
		mTS_INPUT->MBUTTONDOWN(LOWORD(lPrm), HIWORD(lPrm));
		return 0;
	case WM_MOUSEMOVE:
		mTS_INPUT->MOUSEMOVE(LOWORD(lPrm), HIWORD(lPrm), wPrm);
		return 0;
	case WM_MOUSEWHEEL:
		mTS_INPUT->MOUSEWHEEL((short)HIWORD(wPrm));
		return 0;
	case WM_NETWORK_MESSAGE_1:
		mNETWORK->PROCESS_FOR_NETWORK(wPrm, lPrm);
		return 0;
	case WM_SYSCOMMAND:
		if (mMYINFO->mScreenSort == 2)
		{
			switch ((wPrm & 0xFFF0))
			{
			case SC_MOVE:
			case SC_MINIMIZE:
			case SC_MAXIMIZE:
			case SC_RESTORE:
#ifdef CLICK_X_TO_CLOSE_WINDOW
			case SC_CLOSE:
#endif
				break;
			default:
				return 0;
			}
			break;
		}
		return 0;

		//#ifdef LNW33
		//case WM_TIMER:
		//    mWebUI.checkReload();
		//    break;
		//#endif

	case WM_TIMER:
		switch (wPrm)
		{
		case 5://SetAbortTimeOut
			mApp->hAbortProgram = TRUE;
			return 0;
		}
		break;
	}
#endif

	return DefWindowProcA(hWnd, nMss, wPrm, lPrm);
}


void SetAbortTimeOut()
{
	SetTimer(mApp->hMainWindow, 5, 5000, NULL);
}

#define PCALL_INIT( name ) { if ( !##name() ) { SetAbortTimeOut(); return ShowError( "[Error:: " #name "()]" ); } }

DWORD LoadInit1Thread(void*)
{
	ELP_BEGIN();
	PCALL_INIT(mFONTDATA->Init);
	PCALL_INIT(mNETWORK->Init);
	PCALL_INIT(mWORKER->Init);
	PCALL_INIT(mTRANSFER->Init);
	PCALL_INIT(mPOINTER->Init);
	ELP_END("Application.Init1()");

	return 0;
}

DWORD LoadGameConfigThread(void*)
{
	ELP_BEGIN();
	//PCALL_INIT(BADWORD->Init);
	//PCALL_INIT(BADCHAT->Init);
	PCALL_INIT(mGAMENOTICE->Init);
	PCALL_INIT(mZONENAME->Init);
	PCALL_INIT(mMESSAGE->Init);
	PCALL_INIT(mFONTCOLOR->Init);
	PCALL_INIT(mGAMEOPTION->Init);
	ELP_END("Application.Init2()");

	return 0;
}

DWORD LoadGameSystemThread(void*)
{
	ELP_BEGIN();
	PCALL_INIT(mLEVEL->Init);
	PCALL_INIT(mITEM->Init);
	PCALL_INIT(mSKILL->Init);
	PCALL_INIT(mMONSTER->Init);
	PCALL_INIT(mNPC->Init);
	PCALL_INIT(mQUEST->Init);
	PCALL_INIT(mHELP->Init);
	PCALL_INIT(mPET->Init);
	PCALL_INIT(mGSOCKET->Init);
	PCALL_INIT(mCInnerAuto->Init);
	ELP_END("Application.Init3()");

	return 0;
}

DWORD LoadZoneInfoThread(void*)
{
	ELP_BEGIN();
	PCALL_INIT(mZONEMAININFO->Init);
	PCALL_INIT(mZONENPCINFO->Init);
	PCALL_INIT(mZONEMOVEINFO->Init);
	ELP_END("Application.Init3()");

	return 0;
}

BOOL ApplicationInit(HINSTANCE hThis, HWND hWnd)
{
	srand((unsigned int)time(NULL));
	mApp->hMainInstance = hThis;
	mApp->hMainWindow = hWnd;

#ifndef _USRUNITY
	int tResult;
	ELP_BEGIN();
	if (!mGXD->Init(hFullScreen, mApp->hMainInstance, mApp->hMainWindow, mMYINFO->mScreenXSize, mMYINFO->mScreenYSize, 1.0f, 1000000.0f, FALSE, &clientFont, &tResult))
		return ShowError("[Error::mGXD.Init(%d)]", tResult);
	ELP_END("mGXD.Init()");

	ELP_BEGIN();
	if (!TW2AddIn::mGXD->InitForAddIn(mMYINFO->mScreenXSize, mMYINFO->mScreenYSize, 1.0f, 1000000.0f, mGXD->mDirect3D, mGXD->mGraphicDevice, &tResult))
		return ShowError("[Error::TW2AddIn::mGXD.Init(%d)]", tResult);
	ELP_END("TW2AddIn::mGXD.Init()");

	ImGUIStart();

	//ELP_BEGIN();
	//PCALL_INIT( mFONTDATA->Init );
	//PCALL_INIT( mNETWORK->Init );
	//PCALL_INIT( mWORKER->Init );
	//PCALL_INIT( mTRANSFER->Init );
	//PCALL_INIT( mPOINTER->Init );
	//ELP_END( "Application.Init1()" );
	//CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)LoadInit1Thread, NULL, CREATE_ALWAYS, NULL);
	LoadInit1Thread(0);

	//ELP_BEGIN(); 
	//PCALL_INIT( CBADWORD );
	//PCALL_INIT( CBADCHAT );
	//PCALL_INIT( GAMENOTICE::Init );
	//PCALL_INIT( mZONENAME->Init );
	//PCALL_INIT( mMESSAGE->Init );
	//PCALL_INIT( mFONTCOLOR->Init );
	//PCALL_INIT( mGAMEOPTION->Init );
	//ELP_END( "Application.Init2()" );
	CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)LoadGameConfigThread, NULL, CREATE_ALWAYS, NULL);

	//ELP_BEGIN();
	//PCALL_INIT( mLEVEL->Init );
	//PCALL_INIT( mITEM->Init );
	//PCALL_INIT( mSKILL->Init );
	//PCALL_INIT( mMONSTER->Init );
	//PCALL_INIT( mNPC->Init );
	//PCALL_INIT( mQUEST->Init );
	//PCALL_INIT( mHELP->Init );
	//PCALL_INIT( mPET->Init );
	//PCALL_INIT( mGSOCKET->Init );
	//ELP_END( "Application.Init3()" );
	CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)LoadGameSystemThread, NULL, CREATE_ALWAYS, NULL);


	ELP_BEGIN();
	PCALL_INIT(mGDATA->Init);
	ELP_END("mGDATA.Init()");

	//ELP_BEGIN();
	//PCALL_INIT( mZONEMAININFO->Init );
	//PCALL_INIT( mZONENPCINFO->Init );
	//PCALL_INIT( mZONEMOVEINFO->Init );
	//ELP_END("Application.Init4()");
	CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)LoadZoneInfoThread, NULL, CREATE_ALWAYS, NULL);

	ELP_BEGIN();
	mFACTOR->Init();
	PCALL_INIT(mMYINFO->Init);
	PCALL_INIT(mMAIN->Init);
	PCALL_INIT(mUTIL->Init);
	PCALL_INIT(mTS_INPUT->Init);
	PCALL_INIT(mEDITBOX->Init);
	PCALL_INIT(mUI->Init);
	PCALL_INIT(mPLAY->Init);
	ELP_END("Application.Init5()");

#ifndef SEA_SERVER
	mApp->hFrameStage = 2;
#else
	mApp->hFrameStage = 2;
#endif // SEA_SERVER
	mApp->hPresentElapsedSeconds = mGXD->GetTotalElapsedSeconds();
	mApp->hPostSecondsForLogic = mApp->hPresentElapsedSeconds;
	mApp->hPostSecondsForMemory = mApp->hPresentElapsedSeconds;
	mApp->hPostSecondsForFrame = 0.033f / mApp->hFrameStage;
	//mApp->hPresentFrameForLogic = 60.0f;
	////mXTrapTickCount = GetTickCount();
	mMAIN->Start();

	ELP_END("Application.Done");

	//FunctionWrapper::Instance()->Call();

#ifdef LNW33
	extern void InitAnimalAtlasAll();
	InitAnimalAtlasAll();

	extern void InitWLightningEffectAll();
	InitWLightningEffectAll();

	extern void InitPetFollow();
	InitPetFollow();

	extern BOOL bWebUIFileWatcher;
	mWebUI.create(mGXD->mGraphicDevice, mMYINFO->mScreenXSize, mMYINFO->mScreenYSize, mApp->hMainWindow, mApp->hMainInstance, L"index.html", L"G06_GWEBUI", true, bWebUIFileWatcher ? true : false);
#endif

#endif

	return TRUE;
}
#undef PCALL_INIT

void ApplicationFree()
{
#define PFREE0( p ) if( p ) { p->Free(); }
#define PFREE1( p ) if( p ) { p = NULL; }
#define PFREE( p ) if( p ) { p->Free(); p = NULL; }
	PFREE0(mPLAY);
	PFREE(mUI);
	PFREE(mEDITBOX);
	PFREE(mTS_INPUT);
	PFREE(mUTIL);
	PFREE(mFACTOR);
	PFREE(mMYINFO);
	PFREE(mZONEMOVEINFO);
	PFREE(mZONENPCINFO);
	PFREE(mZONEMAININFO);
	PFREE(mGDATA);
	PFREE(mPET);
	PFREE(mHELP);
	PFREE(mQUEST);
	PFREE(mNPC);
	PFREE(mMONSTER);
	PFREE(mSKILL);
	PFREE(mITEM);
	PFREE(mLEVEL);
	PFREE(mGSOCKET);
	PFREE(mGAMEOPTION);
	PFREE(mFONTCOLOR);
	PFREE(mMESSAGE);
	PFREE(mZONENAME);
	PFREE(mGAMENOTICE);
	PFREE(mBADWORD);
	PFREE(mBADCHAT);
	PFREE(mPOINTER);
	PFREE(mTRANSFER);
	PFREE(mWORKER);
	PFREE(mNETWORK);
	mPLAY->DeleteSection();
	PFREE1(mPLAY);
	//XingCodeFree();
	PFREE(mFONTDATA);

	extern void ImGUIFree();
	ImGUIFree();

#ifdef LNW33
	mWebUI.release();
#endif

	TW2AddIn::mGXD->FreeForAddIn();
	mGXD->Free();

	extern void PtrHelper_Free();
	PtrHelper_Free();

#undef PFREE0
#undef PFREE1
#undef PFREE
}

//#define __OLDMAIN
#ifdef __OLDMAIN
void ApplicationMain()
{
	float tFrameSeconds;
	mApp->hPresentElapsedSeconds = mGXD->GetTotalElapsedSeconds();

	if ((mApp->hPresentElapsedSeconds - mApp->hPostSecondsForLogic) < mApp->hPostSecondsForFrame)
	{
		return;
	}

	mGXD->UpdateForInputSystem(mApp->hActiveProgram);
	mTS_INPUT->KEYBOARD();
	tFrameSeconds = 0.0f;

	while (TRUE)
	{
		mMAIN->Logic(mApp->hPostSecondsForFrame);
		tFrameSeconds = tFrameSeconds + mApp->hPostSecondsForFrame;
		mApp->hPostSecondsForLogic = mApp->hPostSecondsForLogic + mApp->hPostSecondsForFrame;
		if ((mApp->hPresentElapsedSeconds - mApp->hPostSecondsForLogic) < mApp->hPostSecondsForFrame)
		{
			break;
		}
	}
	if (mApp->hActiveProgram || !auto_cpu_gpu)
	{
		mMAIN->Draw(tFrameSeconds);
	}
	if (mApp->hPresentElapsedSeconds - mApp->hPostSecondsForMemory >= 60.0f)
	{
		mApp->hPostSecondsForMemory = mApp->hPresentElapsedSeconds;
		mGDATA->ProcessForMemory(mApp->hPresentElapsedSeconds, 300.0f);
	}
}
#else

void ApplicationMain()
{
	float tFrameSeconds;

	mApp->hPresentElapsedSeconds = mGXD->GetTotalElapsedSeconds() /*+ 16365.0f*/;

	if ((mApp->hPresentElapsedSeconds - mApp->hPostSecondsForLogic) < mApp->hPostSecondsForFrame)
	{
		return;
	}

	mGXD->UpdateForInputSystem(mApp->hActiveProgram);
	mTS_INPUT->KEYBOARD();
	tFrameSeconds = 0.0f;

	while (TRUE)
	{
		/*Decrease Time Logic for 5 hour*/
		if (mApp->hPresentElapsedSeconds >= 16385.0f)
		{
			mMAIN->Logic(mApp->hPostSecondsForFrame - 0.000800f);
		}
		else
		{
			/*Default time logic less than 5 hour*/
			mMAIN->Logic(mApp->hPostSecondsForFrame);
		}
		tFrameSeconds = tFrameSeconds + mApp->hPostSecondsForFrame;
		mApp->hPostSecondsForLogic = mApp->hPostSecondsForLogic + mApp->hPostSecondsForFrame;
		if ((mApp->hPresentElapsedSeconds - mApp->hPostSecondsForLogic) < mApp->hPostSecondsForFrame)
		{
			break;
		}
	}
	if (mApp->hActiveProgram || !auto_cpu_gpu)
	{
		mMAIN->Draw(tFrameSeconds);
	}
	if (mApp->hPresentElapsedSeconds - mApp->hPostSecondsForMemory >= 60.0f)
	{
		mApp->hPostSecondsForMemory = mApp->hPresentElapsedSeconds;
		mGDATA->ProcessForMemory(mApp->hPresentElapsedSeconds, 300.0f);
	}
}

#endif // __DDDASD

int DllInit(HMODULE hModule)
{
	STR_ENCRYPT_START
		if (hDllModule)
		{
			return TRUE;
		}
	hDllModule = hModule;

	PLATFORM_NAME = (char*)malloc(1024);
	sprintf(PLATFORM_NAME, "12SKY2");

#ifndef _USRUNITY
	extern void LoadINIConfig();
	extern UINT mOpenConsole;
	extern UINT mReshade;
	extern UINT mTS2D3D11;
	extern UINT mTS2D3XVKDll;
	LoadINIConfig();

#ifdef DEV_SERVER
	////CMD
	//if (!mOpenConsole)
	//{
	//	if (!SetConsoleCtrlHandler(ConsoleHandler, TRUE))
	//	{
	//		MessageBoxA(NULL, "!SetConsoleCtrlHandler()", "ERROR", (MB_OK | MB_ICONERROR));
	//		exit(0);
	//	}
	//	AllocConsole();
	//	(void)freopen("CONOUT$", "w", stdout);
	//}
#endif // DEV_SERVER

	LoadLibraryA("D3DCompiler_43.dll");
	//WCHAR x64folder[1024];
	//if (GetSystemWow64DirectoryW(x64folder, 1023))
	//{
	//    LoadLibraryA("d3d9on12ex64.dll");
	//    //LoadLibraryA("d3dx9_43.dll");
	//    LoadLibraryA("D3DCompiler_47ex64.dll");
	//}
	//else
	//{
	//    LoadLibraryA("d3d9on12ex.dll");
	//    //LoadLibraryA("d3dx9_43.dll");
	//    LoadLibraryA("D3DCompiler_47ex.dll");
	//}

	if (mReshade)
	{
		hReshade3DDll = LoadLibraryA("reshade3d9.dll");
		hReshade32Dll = LoadLibraryA("reshade32.dll");
	}

#else
	auto StartWinMain = [](void*) -> DWORD {
		WinMain(NULL, NULL, "", SW_SHOW);
		return 0;
		};
	CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)StartWinMain, 0, CREATE_ALWAYS, 0);

#endif
	STR_ENCRYPT_END
		return 1;
}

void DllExit()
{
	mAntiChectRunning = FALSE;

#define FreeLibrary(h) { if(h){ ::FreeLibrary(h); h = NULL; } }
	FreeLibrary(hReshade32Dll);
	FreeLibrary(hReshade3DDll);
	FreeLibrary(hTS2D3D11Dll);
	FreeLibrary(hTS2D3DXVKDll);
	FreeLibrary(hTS2D3DXVKGIDll);
#undef FreeLibrary

	free(PLATFORM_NAME);

#ifndef _USRUNITY
	exit(0);
#endif
}

