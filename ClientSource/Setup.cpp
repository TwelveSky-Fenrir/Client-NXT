#include "H01_Platform.h"

char GlobalFont[100] = { 0 };
char hLanguage[100] = {0, 'TH'};
const char* ConfigINI = "./Language.INI";
char hServerIP[16] = {0,};
//char hServerIPPre[16] = {0,};
BOOL bIsEnglish = FALSE;
BOOL bIsThai = FALSE;
BOOL bIsKorean = FALSE;
BOOL bIsCN = FALSE;
BOOL bIsTR = FALSE;
char mGlobalFont[101];
UINT auto_cpu_gpu;
UINT new_fps;
D3DXFONT_DESC clientFont;
UINT mOpenConsole;
UINT mReshade;
UINT mTS2D3D11;
UINT mTS2D3XVKDll;
BOOL bIsShowDamage = FALSE;
BOOL bWebUIFileWatcher = FALSE;

//#ifdef LNW33
//char* mCurLang = "\\";
//#else
char* mCurLang = NULL;
char* mEnLang = "\\";
char* mKRLang = "\\KR\\";
char* mTHLang = "\\TH\\";
char* mCNLang = "\\CN\\";
char* mTRLang = "\\TR\\";
//BOOL mCheckLang = FALSE;
//extern BOOL bIsEnglish;
//extern BOOL bIsThai;
//extern BOOL bIsKorean;
//#endif

BOOL IsWinXP() {
	DWORD version = GetVersion();
	DWORD major = (DWORD)(LOBYTE(LOWORD(version)));
	DWORD minor = (DWORD)(HIBYTE(LOWORD(version)));

	return major == 5;
}

BOOL IsWin7OrLater() {
	DWORD version = GetVersion();
	DWORD major = (DWORD)(LOBYTE(LOWORD(version)));
	DWORD minor = (DWORD)(HIBYTE(LOWORD(version)));

	return (major > 6) || ((major == 6) && (minor >= 1));
}

void SaveAutoCpu()
{
	//WritePrivateProfileStringA("SETTING", "auto_cpu_gpu", auto_cpu_gpu == 0 ? "0" : "1", "./Language.INI");
}

void LoadINIConfig()
{
	STR_ENCRYPT_START
	ZeroMemory( &clientFont, sizeof(D3DXFONT_DESC) );
	clientFont.Height = GetPrivateProfileIntA("FONT", "Height", 12, ConfigINI);
	clientFont.Width = GetPrivateProfileIntA("FONT", "Width", 6, ConfigINI);
	clientFont.Weight = GetPrivateProfileIntA("FONT", "Weight", FW_DONTCARE, ConfigINI);
	clientFont.MipLevels = GetPrivateProfileIntA("FONT", "MipLevels", 1, ConfigINI);
	clientFont.Italic = GetPrivateProfileIntA("FONT", "Italic", 0, ConfigINI);
	clientFont.CharSet = GetPrivateProfileIntA("FONT", "CharSet", DEFAULT_CHARSET, ConfigINI);
	clientFont.OutputPrecision = GetPrivateProfileIntA("FONT", "OutputPrecision", OUT_DEFAULT_PRECIS, ConfigINI);
	clientFont.Quality = GetPrivateProfileIntA("FONT", "Quality", CLEARTYPE_QUALITY, ConfigINI);
	clientFont.PitchAndFamily = GetPrivateProfileIntA("FONT", "PitchAndFamily", DEFAULT_PITCH, ConfigINI);
	GetPrivateProfileStringA("FONT", "fontname", "GIGASSOFT_12", GlobalFont, 100, ConfigINI);
	//clientFont.Weight = FW_SEMIBOLD;
	//MessageBoxA(NULL, GlobalFont, "", MB_ICONERROR);
	strcpy(clientFont.FaceName, GlobalFont);//"MS Sans Serif");
	SetCustomLanguage();

	new_fps = 0;// GetPrivateProfileIntA("SETTING", "new_fps", 0, ConfigINI);
	mOpenConsole = 0;
	bWebUIFileWatcher = 0;
	mReshade = 0;
	mTS2D3D11 = 0;
	mTS2D3XVKDll = 0;
	auto_cpu_gpu = 0;// GetPrivateProfileIntA("SETTING", "auto_cpu_gpu", 0, ConfigINI);
	bIsShowDamage = 1;

	//mOpenConsole = GetPrivateProfileIntA("SETTING", "OpenConsole", 0, ConfigINI);
	//bWebUIFileWatcher = GetPrivateProfileIntA("SETTING", "FileWatcher", 0, ConfigINI);
	//mReshade = GetPrivateProfileIntA("SETTING", "reshade", 0, ConfigINI);
	//mTS2D3D11 = GetPrivateProfileIntA("SETTING", "d3d11", 0, ConfigINI);
	//mTS2D3XVKDll = GetPrivateProfileIntA("SETTING", "dxvk", 0, ConfigINI);
	//auto_cpu_gpu = 0;// GetPrivateProfileIntA("SETTING", "auto_cpu_gpu", 0, ConfigINI);
	//bIsShowDamage = GetPrivateProfileIntA("SETTING", "show_damage", 0, ConfigINI);

	STR_ENCRYPT_END
}

BOOL IsLocalClient()
{
	return strcmp(hServerIP, "127.0.0.1") == 0;
}
void GetIP(char* tIP)
{
	STR_ENCRYPT_START
#ifndef DEV_SERVER
#ifndef SEA_SERVER
		sprintf(hServerIP, "145.239.194.114");
#else
		sprintf(hServerIP, "15.235.214.193");
#endif // !SEA_SERVER
#else
		GetPrivateProfileStringA("Server", "ip", "127.0.0.1", hServerIP, sizeof(hServerIP), ConfigINI);
#endif // !DEV_SERVER
	//IP SERVER
	sprintf(tIP, "%s", hServerIP);
	STR_ENCRYPT_END
}

void GetIPPath(char tRealIP[16], char tIPPart[8])
{
	//sprintf(tRealIP, hServerIPPre, tIPPart);
}

void GetIPPath2(char tRealIP[16])
{
	strcpy(tRealIP, hServerIP);
}

int GetLoginPort()
{
	return 29998;
}

BOOL IsShowDamage()
{
	return bIsShowDamage;
}

void SetShowDamage(BOOL value)
{
	STR_ENCRYPT_START
	bIsShowDamage = value;
	//WritePrivateProfileStringA("SETTING", "show_damage", bIsShowDamage ? "1" : "0", ConfigINI);
	STR_ENCRYPT_END
}

char* DatHelper(int tNumber)
{
	STR_ENCRYPT_START
	char tBuffer[1000];
	if (!bIsEnglish)
	{
		sprintf(tBuffer, "G01_GFONT\\%s\\%03d.DAT", hLanguage, tNumber);
	}
	else
	{
		sprintf(tBuffer, "G01_GFONT\\%03d.DAT", tNumber);
	}
	STR_ENCRYPT_END
//	printf("%s\n", tBuffer);
	return strdup(tBuffer);
}

char* ImgHelper(int tNumber1, int tNumber2)
{
	char tBuffer[1000];
	if (!bIsEnglish)
	{
		if (tNumber2 == 0)
		{
			sprintf(tBuffer, "G03_GDATA\\D01_GIMAGE2D\\%03d\\%s\\%03d", tNumber1, hLanguage, tNumber1);
			strcat(tBuffer, "_%05d.IMG");
		}
		else
		{
			sprintf(tBuffer, "G03_GDATA\\D01_GIMAGE2D\\%03d\\%03d_%05d.IMG", tNumber1, tNumber1, tNumber2);
			//sprintf(tBuffer, "G03_GDATA\\D01_GIMAGE2D\\%03d\\%s\\%03d_%05d.IMG", tNumber1, hLanguage, tNumber1, tNumber2);
		}
	}
	else
	{
		if (tNumber2 == 0)
		{
			sprintf(tBuffer, "G03_GDATA\\D01_GIMAGE2D\\%03d\\%03d", tNumber1, tNumber1);
			strcat(tBuffer, "_%05d.IMG");
		}
		else
		{
			sprintf(tBuffer, "G03_GDATA\\D01_GIMAGE2D\\%03d\\%03d_%05d.IMG", tNumber1, tNumber1, tNumber2);
		}
	}
	//printf("TESTTT::%s\n", tBuffer);
	return strdup(tBuffer);
}

//void SetGIMG(const char* g1, const char* g4, const char* g6)
//{
//	BYTE tHex[4] = { 0, 0, 0, 0 };
//	DWORD addr;
//
//	addr = (DWORD)g1;
//	CopyMemory(&tHex[0], &addr, 4);
//	Patchs(0x004D2CE4, tHex, 4);
//
//	addr = (DWORD)g4;
//	CopyMemory(&tHex[0], &addr, 4);
//	Patchs(0x004D2D44, tHex, 4);
//
//	addr = (DWORD)g6;
//	CopyMemory(&tHex[0], &addr, 4);
//	Patchs(0x004D2D61, tHex, 4);
//}
//
//void SetGIMG5(const char* g5_2, const char* g5_3, const char* g5_4, const char* g5_5, const char* g5_6)
//{
//	BYTE tHex[4] = { 0, 0, 0, 0 };
//	DWORD addr;
//
//	addr = (DWORD)g5_2;
//	CopyMemory(&tHex[0], &addr, 4);
//	Patchs(0x004C0C4C, tHex, 4);
//
//	addr = (DWORD)g5_3;
//	CopyMemory(&tHex[0], &addr, 4);
//	Patchs(0x004C1EBC, tHex, 4);
//
//	addr = (DWORD)g5_4;
//	CopyMemory(&tHex[0], &addr, 4);
//	Patchs(0x004C348C, tHex, 4);
//
//	addr = (DWORD)g5_5;
//	CopyMemory(&tHex[0], &addr, 4);
//	Patchs(0x004C3D9C, tHex, 4);
//
//	addr = (DWORD)g5_6;
//	CopyMemory(&tHex[0], &addr, 4);
//	Patchs(0x004C4F1C, tHex, 4);
//}
//
//void SetGDAT(const char* f2, const char* f3, const char* f5)
//{
//	BYTE tHex[4] = { 0, 0, 0, 0 };
//	DWORD addr;
//
//	addr = (DWORD)f2;
//	CopyMemory(&tHex[0], &addr, 4);
//	Patchs(0x004BE9BC, tHex, 4);
//
//	addr = (DWORD)f3;
//	CopyMemory(&tHex[0], &addr, 4);
//	Patchs(0x004BEC4C, tHex, 4);
//
//	addr = (DWORD)f5;
//	CopyMemory(&tHex[0], &addr, 4);
//	Patchs(0x004BEE6C, tHex, 4);
//}

void SetCustomFont()
{
//	UINT Height = GetPrivateProfileIntA("FONT", "Height", 12, LanguageINI);
//	Patchs(0x00461340, (BYTE*)&Height, sizeof(UINT));
//
//	UINT Width = GetPrivateProfileIntA("FONT", "Width", 6, LanguageINI);
//	Patchs(0x0046134A, (BYTE*)&Width, sizeof(UINT));
//
//	UINT Weight = GetPrivateProfileIntA("FONT", "Weight", FW_DONTCARE, LanguageINI);
//	Patchs(0x00461354, (BYTE*)&Weight, sizeof(UINT));
//
//	UINT MipLevels = GetPrivateProfileIntA("FONT", "MipLevels", 1, LanguageINI);
//	Patchs(0x0046135E, (BYTE*)&MipLevels, sizeof(UINT));
//
//	UINT Italic = GetPrivateProfileIntA("FONT", "Italic", 0, LanguageINI);
//	Patchs(0x00461368, (BYTE*)&Italic, sizeof(UINT));
//
//	BYTE CharSet = (BYTE)GetPrivateProfileIntA("FONT", "CharSet", DEFAULT_CHARSET, LanguageINI);
//	Patchs(0x00461372, (BYTE*)&CharSet, sizeof(BYTE));
//
//	BYTE OutputPrecision = (BYTE)GetPrivateProfileIntA("FONT", "OutputPrecision", OUT_DEFAULT_PRECIS, LanguageINI);
//	Patchs(0x00461379, (BYTE*)&OutputPrecision, sizeof(BYTE));
//
//	BYTE Quality = (BYTE)GetPrivateProfileIntA("FONT", "Quality", CLEARTYPE_QUALITY, LanguageINI);
//	Patchs(0x00461380, (BYTE*)&Quality, sizeof(BYTE));
//
//	BYTE PitchAndFamily = (BYTE)GetPrivateProfileIntA("FONT", "PitchAndFamily", DEFAULT_PITCH, LanguageINI);
//	Patchs(0x00461387, (BYTE*)&PitchAndFamily, sizeof(BYTE));
//
//	GetPrivateProfileStringA("FONT", "FontName", "", mGlobalFont, 100, LanguageINI);
//	//if ( bIsEnglish || bIsThai )
//	{
//		//const char* MSSansSerif = "MS Sans Serif";
//		BYTE tHex[4] = { 0, 0, 0, 0 };
//		DWORD addr = (DWORD)&mGlobalFont[0];//MSSansSerif;
//		CopyMemory(&tHex[0], &addr, 4);
//		Patchs(0x461389, tHex, sizeof(tHex));
//	}
//
//	auto_cpu_gpu = GetPrivateProfileIntA("SETTING", "auto_cpu_gpu", 1, LanguageINI);
//	new_fps = GetPrivateProfileIntA("SETTING", "new_fps", 0, LanguageINI);
}

void SetCustomLanguage()
{
	STR_ENCRYPT_START
	GetPrivateProfileStringA("LANGUAGE", "code", hLanguage, hLanguage, 100, ConfigINI);
	//#ifdef LNW33
	//bIsEnglish = TRUE;
	//#else
	bIsEnglish = strcmp(hLanguage, "EN") == 0;
	bIsThai = strcmp(hLanguage, "TH") == 0;
	bIsKorean = strcmp(hLanguage, "KR") == 0;
	bIsCN = strcmp(hLanguage, "CN") == 0;
	bIsTR = strcmp(hLanguage, "TR") == 0;
	//#endif
	STR_ENCRYPT_END

	if (bIsTR)
		mCurLang = mTRLang;
	else if (bIsCN)
		mCurLang = mCNLang;
	else if (bIsKorean)
		mCurLang = mKRLang;
	else if (bIsThai)
		mCurLang = mTHLang;
	else
		mCurLang = mEnLang;
}

BOOL FileExists(LPCTSTR szPath)
{
	DWORD dwAttrib = GetFileAttributesA(szPath);

	return (dwAttrib != INVALID_FILE_ATTRIBUTES && !(dwAttrib & FILE_ATTRIBUTE_DIRECTORY));
}
BOOL FileExists(LPCWSTR szPath)
{
	DWORD dwAttrib = GetFileAttributesW(szPath);

	return (dwAttrib != INVALID_FILE_ATTRIBUTES && !(dwAttrib & FILE_ATTRIBUTE_DIRECTORY));
}

#include <sddl.h>
BOOL DenyAccess()
{
	HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, GetCurrentProcessId());
	SECURITY_ATTRIBUTES sa = {0,};
	TCHAR* szSD = TEXT("D:P");
	TEXT("(D;OICI;GA;;;BG)");     // Deny access to 
	// built-in guests
	TEXT("(D;OICI;GA;;;AN)");   // Deny access to 
	// anonymous logon
	sa.nLength = sizeof(SECURITY_ATTRIBUTES);
	sa.bInheritHandle = FALSE;

	if (!ConvertStringSecurityDescriptorToSecurityDescriptor(szSD, SDDL_REVISION_1, &(sa.lpSecurityDescriptor), NULL))
		return FALSE;

	if (!SetKernelObjectSecurity(hProcess, DACL_SECURITY_INFORMATION, sa.lpSecurityDescriptor))
		return FALSE;

	return TRUE;
}
