#include "H01_Platform.h"

#pragma region FONTDATA

extern char GlobalFont[100];

BOOL FONTDATA::Init()
{
	char tPath[MAX_PATH] = { 0, };
	BOOL tAddFont = FALSE;

	//if (strcmp(GlobalFont, "GIGASSOFT_12") == 0)
	//{
	//	strcpy(tPath, "G01_GFONT\\TS2.FONT");
	//	tAddFont = TRUE;
	//}
	//else if (strcmp(GlobalFont, "DFBiaoKaiShu-B5") == 0)
	//{
	//	strcpy(tPath, "G01_GFONT\\TS2_TW_01.TTF");
	//	tAddFont = TRUE;
	//} 
	//else if (strcmp(GlobalFont, "Arial") == 0 && !PathFileExists("C:\\Windows\\Fonts\\Arial.TTF"))
	//{
	//    strcpy( tPath, "G01_GFONT\\Arial.TTF" );
	//    tAddFont = TRUE;
	//}
	//else if (strcmp(GlobalFont, "MS Sans Serif") == 0 && !PathFileExists("C:\\Windows\\Fonts\\MS Sans Serif.TTF"))
	//{
	//    strcpy(tPath, "G01_GFONT\\MSSanSerif.TTF");
	//    tAddFont = TRUE;
	//}
	strcpy(tPath, "G01_GFONT\\TS2.FONT");
	tAddFont = TRUE;

	if (tAddFont)
	{
		if (!PathFileExistsA(tPath))
		{
			return FALSE;
		}
		if (AddFontResourceA(tPath) == 0)
		{
			return FALSE;
		}
	}
	strcpy(mPath, tPath);
	return TRUE;
}

void FONTDATA::Free( void )
{
	if (strcmp(mPath, "") == 0)
	{
		return;
	}
	RemoveFontResourceA(mPath);
	mPath[0] = '\0';
}

#pragma endregion FONTDATA

#pragma region POINTER
#include "Resource/resource.h"
BOOL POINTER::Init()
{
	int index01;

	mDataIndex = 0;
	mDATA[0] = LoadCursor(mApp->hMainInstance, MAKEINTRESOURCE(IDC_CURSOR01));
	mDATA[1] = LoadCursor(mApp->hMainInstance, MAKEINTRESOURCE(IDC_CURSOR02));
	mDATA[2] = LoadCursor(mApp->hMainInstance, MAKEINTRESOURCE(IDC_CURSOR03));
	mDATA[3] = LoadCursor(mApp->hMainInstance, MAKEINTRESOURCE(IDC_CURSOR04));
	mDATA[4] = LoadCursor(mApp->hMainInstance, MAKEINTRESOURCE(IDC_CURSOR05));
	mDATA[5] = LoadCursor(mApp->hMainInstance, MAKEINTRESOURCE(IDC_CURSOR06));
	mDATA[6] = LoadCursor(mApp->hMainInstance, MAKEINTRESOURCE(IDC_CURSOR07));
	mDATA[7] = LoadCursor(mApp->hMainInstance, MAKEINTRESOURCE(IDC_CURSOR08));
	mDATA[8] = LoadCursor(mApp->hMainInstance, MAKEINTRESOURCE(IDC_CURSOR09));
	for (index01 = 0; index01 < MAX_POINTER_NUM; index01++)
	{
		if (mDATA[index01] == NULL)
		{
			return FALSE;
		}
	}
	return TRUE;
}

void POINTER::Free()
{
	int index01;

	mDataIndex = 0;
	for (index01 = 0; index01 < MAX_POINTER_NUM; index01++)
	{
		if (mDATA[index01])
		{
			DestroyCursor(mDATA[index01]);
			mDATA[index01] = NULL;
		}
	}
}

void POINTER::Set(int tDataIndex)
{
	if ((tDataIndex < 0) || (tDataIndex > (MAX_POINTER_NUM - 1)))
	{
		return;
	}
	mDataIndex = tDataIndex;
}

void POINTER::Set2()
{
	SetCursor(mDATA[mDataIndex]);
}

#pragma endregion POINTER



