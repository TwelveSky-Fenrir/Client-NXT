#include "H01_Platform.h"
#include "H099_LoaderThread.h"

GSOBJECT3::GSOBJECT3(void)
{
	mCheckValidState = FALSE;
	mDATA.Init();
	InitializeCriticalSection(&mLock);
}

GSOBJECT3::~GSOBJECT3(void)
{
	DeleteCriticalSection(&mLock);
}

void GSOBJECT3::Init(int tValue01, int tValue02, int tValue03, int tValue04, int tValue05, int tValue06)
{
	switch (tValue01)
	{
	case 1:
		sprintf(mFileName, "G03_GDATA\\D04_GSOBJECT\\012\\C%03d%03d%03d001.SOBJECT", tValue02 + 1, tValue03 + 1, tValue04 + 1);
		break;
	case 2:
		sprintf(mFileName, "G03_GDATA\\D04_GSOBJECT\\012\\C%03d001%03d002.SOBJECT", tValue03 + 2 * tValue02 + 1, tValue04 + 1);
		break;
	case 3:
		sprintf(mFileName, "G03_GDATA\\D04_GSOBJECT\\012\\C%03d001%03d004.SOBJECT", tValue03 + 2 * tValue02 + 1, tValue04 + 1);
		break;
	case 4:
		sprintf(mFileName, "G03_GDATA\\D04_GSOBJECT\\012\\C%03d%03d%03d008.SOBJECT", tValue02 + 1, tValue03 + 1, tValue04 + 1);
		break;
	case 5:
		sprintf(mFileName, "G03_GDATA\\D04_GSOBJECT\\012\\C%03d%03d001006.SOBJECT", tValue02 + 1, tValue03 + 1);
		break;
	case 6:
		sprintf(mFileName, "G03_GDATA\\D04_GSOBJECT\\012\\C%03d%03d%03d011.SOBJECT", tValue03 + 2 * tValue02 + 2, tValue03 + 2 * tValue02 + 2, tValue05 + 1);
		break;
	default:
		sprintf(mFileName, "");
		break;
	}
}

void GSOBJECT3::Free(void)
{
	EnterCriticalSection(&mLock);
	mCheckValidState = FALSE;
	mDATA.Free();
	LeaveCriticalSection(&mLock);
}

BOOL GSOBJECT3::Load(int tLoadSort)
{
#ifdef USE_GSOBJECT3_THREAD
	if (!tLoadSort)
		return CSobject3LoaderThread__PushJob(this);
#endif

	EnterCriticalSection(&mLock);
	if (mCheckValidState)
	{
		mLastUsedTime = mApp->hPostSecondsForLogic;
		LeaveCriticalSection(&mLock);
		return TRUE;
	}
	else if (mDATA.Load(mFileName, 1, 1))
	{
		mCheckValidState = 1;
		mLastUsedTime = mApp->hPostSecondsForLogic;
		LeaveCriticalSection(&mLock);
		return TRUE;
	}
	else
	{
		LeaveCriticalSection(&mLock);
		return FALSE;
	}
}

void GSOBJECT3::ProcessForMemory(float tPresentTime, float tValidTimeLength)
{
	if (!mCheckValidState)
		return;
	if (tValidTimeLength < (tPresentTime - mLastUsedTime))
		Free();
}

void GSOBJECT3::DisplaySObject(int tDrawSort, float pFrame, float tCoord[3], float tYAngle, float tHeightForCulling, GMOTION* tMOTION, BOOL tLoadSort, float* tScale)
{
	float tAngle[3] = { 0,0,0 }, fScale[3] = { 1,1,1 };

	if (!mCheckValidState && !Load(tLoadSort))
		return;

	if (!tMOTION->UseForSObject(tLoadSort))
		return;

	if (!tMOTION->GetMotionPointer(tLoadSort))
		return;

	if (mPOINTER->bIsRenderSOjbect25 == 1)
	{
		mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
		mGXD->mGraphicDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
		mGXD->mGraphicDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
		if (TW2AddIn::mGXD->mPresentShaderProgramNumber)
		{
			TW2AddIn::mGXD->mPresentShaderProgramNumber = 0;
			TW2AddIn::mGXD->mGraphicDevice->SetVertexShader(0);
			TW2AddIn::mGXD->mGraphicDevice->SetPixelShader(0);
		}
		mPOINTER->bIsRenderSOjbect25 = 0;
	}

	tAngle[0] = 0.0f;
	tAngle[1] = tYAngle;
	tAngle[2] = 0.0f;
	if (tScale)
	{
		memcpy(fScale, tScale, sizeof(fScale));
	}

	mLastUsedTime = mApp->hPresentElapsedSeconds;

	tMOTION->mDATA.GetMotion1VoidPtr(&mGDATA->mBlankMotion1);
	mDATA.Draw(tDrawSort, pFrame, tCoord, tAngle, mLastUsedTime, NULL, TRUE, &mGDATA->mBlankMotion1, tHeightForCulling, FALSE, NULL, TRUE, fScale, 2);
}

void GSOBJECT3::SetUsedTime(float dTime)
{
	mCheckValidState = TRUE;
	mLastUsedTime = dTime;
}