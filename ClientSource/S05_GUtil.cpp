#include "H01_Platform.h"
#include "H07_GUI.h"

#include "function.h"
#include "mapcheck.h"
#include "safestring.h"

BOOL UTIL::Init(void)
{
	return TRUE;
}

void UTIL::Free(void)
{
}

void UTIL::WRITE_FOR_LOG(char* tString)
{
	DWORD v1;
	time_t _Time;
	tm* v3;
	DWORD nWriteBytes;
	char tFileName[256];
	HANDLE hFile;
	char tBuffer[1000];

	time(&_Time);
	v3 = localtime(&_Time);
	if (v3)
	{
		//strcpy(tFileName, "LOG\\LOG_");
		//_itoa(v3->tm_year + 1900, tBuffer, 10);
		//strcat(tFileName, tBuffer);
		//strcat(tFileName, "-");
		//if ( v3->tm_mon >= 9 )
		//{
		//    _itoa(v3->tm_mon + 1, tBuffer, 10);
		//}
		//else
		//{
		//    tBuffer[0] = '0';
		//    tBuffer[1] = v3->tm_mon + '1';
		//    tBuffer[2] = 0;
		//}
		//strcat(tFileName, tBuffer);
		//strcat(tFileName, "-");
		//if ( v3->tm_mday >= 10 )
		//{
		//    _itoa(v3->tm_mday, tBuffer, 10);
		//}
		//else
		//{
		//    tBuffer[0] = '0';
		//    tBuffer[1] = v3->tm_mday + '0';
		//    tBuffer[2] = 0;
		//}
		//strcat(tFileName, tBuffer);
		//strcat(tFileName, ".TXT");
		sprintf(tFileName, "LOG\\LOG_%04d_%02d_%02d.TXT", v3->tm_year + 1900, v3->tm_mon + 1, v3->tm_mday);
		sprintf(tBuffer, "[%02d:%02d:%02d] %s\r\n", v3->tm_hour, v3->tm_min, v3->tm_sec, tString);
		hFile = CreateFileA( tFileName, GENERIC_WRITE, FILE_SHARE_WRITE, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
		if (hFile != INVALID_HANDLE_VALUE)
		{
			if (SetFilePointer(hFile, 0, 0, 2u) != -1)
			{
				v1 = (DWORD)strlen(tBuffer);
				if (WriteFile(hFile, tBuffer, v1, &nWriteBytes, 0))
					strlen(tBuffer);
			}
			CloseHandle(hFile);
		}
	}
}

BOOL UTIL::GetCompressSize(DWORD tOriginalSize, BYTE* tOriginal, DWORD* tCompressSize)
{
	return mGXD->GetCompressSize(tOriginalSize, tOriginal, tCompressSize);
}

BOOL UTIL::Compress(DWORD tOriginalSize, BYTE* tOriginal, DWORD tCompressSize, BYTE* tCompress)
{
	return mGXD->Compress(tOriginalSize, tOriginal, tCompressSize, tCompress);
}

BOOL UTIL::Decompress(DWORD tCompressSize, BYTE* tCompress, DWORD tOriginalSize, BYTE* tOriginal)
{
	return mGXD->Decompress(tCompressSize, tCompress, tOriginalSize, tOriginal);
}

void UTIL::AdjustViewEnvironment1(void)
{
	mGXD->ChangeTextureFilter(D3DTEXF_ANISOTROPIC, mGXD->mGraphicSupportInfo.MaxAnisotropy, D3DTEXF_LINEAR);
	//mGXD->ChangeFilterTextureSize( 512, 512 );
}

void UTIL::AdjustViewEnvironment2(void)
{
	mGXD->ChangeTextureFilter(D3DTEXF_ANISOTROPIC, mGXD->mGraphicSupportInfo.MaxAnisotropy, D3DTEXF_LINEAR);
	//mGXD->ChangeFilterTextureSize( 512, 512 );
	//ZeroMemory( &mGXD->mLight, sizeof(mGXD->mLight) );
	//mGXD->mLight.Type = D3DLIGHT_DIRECTIONAL;
}

BOOL UTIL::CheckOverMaximum(int tValue1, int tValue2)
{
	return ::CheckOverMaximum(tValue1, tValue2);
}

BOOL UTIL::CheckOverBigMoneyMaximum(int tValue1, int tValue2)
{
	return ::CheckOverBigMoneyMaximum(tValue1, tValue2);
}

int UTIL::ReturnFixedLevel(int tLevel)
{
	return ::ReturnFixedLevel(tLevel);
}

float UTIL::ReturnLengthX_Z(float tLocation01[3], float tLocation02[3])
{
	return ::GetLengthX_Z(tLocation01, tLocation02);
}

float UTIL::ReturnLengthXYZ(float tLocation01[3], float tLocation02[3])
{
	return ::GetLengthXYZ(tLocation01, tLocation02);
}

float UTIL::GetYAngle(float x1, float z1, float x2, float z2)
{
	return ::GetYAngle(x1, z1, x2, z2);
}

int UTIL::ReturnStringLength(char* tString)
{
	return mGXD->GetStringLength(tString);
}

void UTIL::DrawFont2D(char* tString, int sX, int sY, int tColorNumber)
{;
	mGXD->DrawString(tString, sX, sY, mFONTCOLOR->Return(tColorNumber), 2);
}

void UTIL::DrawFont3D(char* tString, float* tCoord, int tColorNumber)
{
	int sX;
	int sY;

	if (mGXD->WorldCoordToScreenCoord(tCoord, &sX, &sY))
	{
		sX -= mGXD->GetStringLength(tString) / 2;
		mGXD->DrawString(tString, sX, sY, mFONTCOLOR->Return(tColorNumber), 2);
	}
}

BOOL UTIL::CheckNameString(char* tString)
{
	return ::CheckNameString(tString);
}

void UTIL::GetRealIPFromVirtualIP(char tVirtualIP[16], char tRealIP[16])
{
	//int index01;
	//int index02;
	//int tCommaNum;
	//char tIPPart[8] = {0,};
	//
	//tCommaNum = 0;
	//for (index01 = 0; index01 < (int)strlen(tVirtualIP); index01++)
	//{
	//	if (tVirtualIP[index01] == '.')
	//	{
	//		tCommaNum++;
	//		if (tCommaNum == 2)
	//		{
	//			index01++;
	//			break;
	//		}
	//	}
	//}
	//if (index01 == (int)strlen(tVirtualIP))
	//{
	//	strcpy(tRealIP, "0.0.0.0");
	//	return;
	//}
	//for (index02 = index01; index01 < (int)strlen(tVirtualIP); index01++)
	//{
	//	tIPPart[(index01 - index02)] = tVirtualIP[index01];
	//}
	//tIPPart[(index01 - index02)] = '\0';	
	//extern void GetIPPath(char tRealIP[16], char tIPPart[8]);
	//GetIPPath(tRealIP, tIPPart);
	strcpy(tRealIP, tVirtualIP);
}

float UTIL::ReturnViewLength(void)
{
	switch (mGAMEOPTION->mVisualArea)
	{
	case 1:
		return 1000.0f;
	case 2:
		return 2000.0f;
	case 3:
		return 3000.0f;
	}
	return 0.0f;
}

BOOL UTIL::CheckMonsterForMe(MONSTER_OBJECT* tMONSTER_OBJECT)
{
	BOOL result;

	switch (tMONSTER_OBJECT->mMONSTER_INFO->mType)
	{
	case 1:
		switch (tMONSTER_OBJECT->mMONSTER_INFO->mSpecialType)
		{
		case 11:
			result = mPLAY->mWorldInfo.mTribeSymbol[0] == mMYINFO->mUseAvatar.aTribe || mPLAY->mWorldInfo.mTribeSymbol[0] == mPLAY->ReturnAllianceTribe(mMYINFO->mUseAvatar.aTribe);
			break;
		case 12:
			result = mPLAY->mWorldInfo.mTribeSymbol[1] == mMYINFO->mUseAvatar.aTribe || mPLAY->mWorldInfo.mTribeSymbol[1] == mPLAY->ReturnAllianceTribe(mMYINFO->mUseAvatar.aTribe);
			break;
		case 13:
			result = mPLAY->mWorldInfo.mTribeSymbol[2] == mMYINFO->mUseAvatar.aTribe || mPLAY->mWorldInfo.mTribeSymbol[2] == mPLAY->ReturnAllianceTribe(mMYINFO->mUseAvatar.aTribe);
			break;
		case 15:
		case 18:
			result = 0;
			break;
		case 21:
			result = mMYINFO->mUseAvatar.aTribe == 0;
			break;
		case 22:
			result = mMYINFO->mUseAvatar.aTribe == 1;
			break;
		case 23:
			result = mMYINFO->mUseAvatar.aTribe == 2;
			break;
		case 28:
			result = mPLAY->mWorldInfo.mTribeSymbol[3] == mMYINFO->mUseAvatar.aTribe || mPLAY->mWorldInfo.mTribeSymbol[3] == mPLAY->ReturnAllianceTribe(mMYINFO->mUseAvatar.aTribe);
			break;
		case 29:
			result = mMYINFO->mUseAvatar.aTribe == 3;
			break;
		case 31:
		case 35:
			result = !mMYINFO->mUseAvatar.aTribe || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(0);
			break;
		case 32:
		case 36:
			result = mMYINFO->mUseAvatar.aTribe == 1 || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(1);
			break;
		case 33:
		case 37:
			result = mMYINFO->mUseAvatar.aTribe == 2 || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(2);
			break;
		case 34:
		case 38:
			result = mMYINFO->mUseAvatar.aTribe == 3 || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(3);
			break;
		case 47:
			result = mPLAY->mAVATAR_OBJECT[0].mDATA.aBattleTeam == 1;
			break;
		case 48:
			result = mPLAY->mAVATAR_OBJECT[0].mDATA.aBattleTeam == 2;
			break;
		default:
			goto LABEL_60;
		}
		break;
	case 6:
		result = !mMYINFO->mUseAvatar.aTribe || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(0);
		break;
	case 7:
		result = mMYINFO->mUseAvatar.aTribe == 1 || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(1);
		break;
	case 8:
		result = mMYINFO->mUseAvatar.aTribe == 2 || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(2);
		break;
	case 9:
		result = mMYINFO->mUseAvatar.aTribe == 3 || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(3);
		break;
	case 14:
		result = mPLAY->mAVATAR_OBJECT[0].mDATA.aBattleTeam == 1;
		break;
	case 15:
		result = mPLAY->mAVATAR_OBJECT[0].mDATA.aBattleTeam == 2;
		break;
	default:
	LABEL_60:
		result = 0;
		break;
	}
	return result;
}

int UTIL::ReturnNPCNameColor(int nIndex)
{
	return 10;
}

int UTIL::ReturnMonsterNameColor(MONSTER_OBJECT* tMONSTER_OBJECT)
{
	int result;

	switch (tMONSTER_OBJECT->mMONSTER_INFO->mType)
	{
	case 1:
		switch (tMONSTER_OBJECT->mMONSTER_INFO->mSpecialType)
		{
		case 11:
			if (mPLAY->mWorldInfo.mTribeSymbol[0] == mMYINFO->mUseAvatar.aTribe || mPLAY->mWorldInfo.mTribeSymbol[0] == mPLAY->ReturnAllianceTribe(mMYINFO->mUseAvatar.aTribe))
				result = 10;
			else
				result = 2;
			break;
		case 12:
			if (mPLAY->mWorldInfo.mTribeSymbol[1] == mMYINFO->mUseAvatar.aTribe || mPLAY->mWorldInfo.mTribeSymbol[1] == mPLAY->ReturnAllianceTribe(mMYINFO->mUseAvatar.aTribe))
				result = 10;
			else
				result = 2;
			break;
		case 13:
			if (mPLAY->mWorldInfo.mTribeSymbol[2] == mMYINFO->mUseAvatar.aTribe || mPLAY->mWorldInfo.mTribeSymbol[2] == mPLAY->ReturnAllianceTribe(mMYINFO->mUseAvatar.aTribe))
				result = 10;
			else
				result = 2;
			break;
		case 15:
		case 18:
			result = 2;
			break;
		case 21:
			if (mMYINFO->mUseAvatar.aTribe)
				result = 2;
			else
				result = 10;
			break;
		case 22:
			if (mMYINFO->mUseAvatar.aTribe == 1)
				result = 10;
			else
				result = 2;
			break;
		case 23:
			if (mMYINFO->mUseAvatar.aTribe == 2)
				result = 10;
			else
				result = 2;
			break;
		case 28:
			if (mPLAY->mWorldInfo.mTribeSymbol[3] == mMYINFO->mUseAvatar.aTribe || mPLAY->mWorldInfo.mTribeSymbol[3] == mPLAY->ReturnAllianceTribe(mMYINFO->mUseAvatar.aTribe))
				result = 10;
			else
				result = 2;
			break;
		case 29:
			if (mMYINFO->mUseAvatar.aTribe == 3)
				result = 10;
			else
				result = 2;
			break;
		case 31:
		case 35:
			if (mMYINFO->mUseAvatar.aTribe && mMYINFO->mUseAvatar.aTribe != mPLAY->ReturnAllianceTribe(0))
				result = 2;
			else
				result = 10;
			break;
		case 32:
		case 36:
			if (mMYINFO->mUseAvatar.aTribe == 1 || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(1))
				result = 10;
			else
				result = 2;
			break;
		case 33:
		case 37:
			if (mMYINFO->mUseAvatar.aTribe == 2 || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(2))
				result = 10;
			else
				result = 2;
			break;
		case 34:
		case 38:
			if (mMYINFO->mUseAvatar.aTribe == 3 || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(3))
				result = 10;
			else
				result = 2;
			break;
		case 47:
			if (mPLAY->mAVATAR_OBJECT[0].mDATA.aBattleTeam == 1)
				result = 10;
			else
				result = 2;
			break;
		case 48:
			if (mPLAY->mAVATAR_OBJECT[0].mDATA.aBattleTeam == 2)
				result = 10;
			else
				result = 2;
			break;
		default:
			goto LABEL_76;
		}
		break;
	case 6:
		if (mMYINFO->mUseAvatar.aTribe && mMYINFO->mUseAvatar.aTribe != mPLAY->ReturnAllianceTribe(0))
			result = 2;
		else
			result = 10;
		break;
	case 7:
		if (mMYINFO->mUseAvatar.aTribe == 1 || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(1))
			result = 10;
		else
			result = 2;
		break;
	case 8:
		if (mMYINFO->mUseAvatar.aTribe == 2 || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(2))
			result = 10;
		else
			result = 2;
		break;
	case 9:
		if (mMYINFO->mUseAvatar.aTribe == 3 || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(3))
			result = 10;
		else
			result = 2;
		break;
	case 14:
		if (mPLAY->mAVATAR_OBJECT[0].mDATA.aBattleTeam == 1)
			result = 10;
		else
			result = 2;
		break;
	case 15:
		if (mPLAY->mAVATAR_OBJECT[0].mDATA.aBattleTeam == 2)
			result = 10;
		else
			result = 2;
		break;
	default:
	LABEL_76:
		if (ReturnFixedLevel(mMYINFO->mUseAvatar.aLevel2 + mMYINFO->mUseAvatar.aLevel1) - tMONSTER_OBJECT->mMONSTER_INFO->mRealLevel < 10)
		{
			if (tMONSTER_OBJECT->mMONSTER_INFO->mRealLevel - ReturnFixedLevel(mMYINFO->mUseAvatar.aLevel2 + mMYINFO->mUseAvatar.aLevel1) > 10)
				result = 2;
			else
				result = 33;
		}
		else
		{
			result = 22;
		}
		break;
	}
	return result;
}

int UTIL::ReturnItemNameColor(ITEM_OBJECT* tITEM_OBJECT)
{
	int result;

	if (tITEM_OBJECT->mITEM_INFO->iSort == 4)
		return 32;
	switch (tITEM_OBJECT->mITEM_INFO->iType)
	{
	case 1:
		result = 5;
		break;
	case 2:
		result = 24;
		break;
	case 3:
		if (tITEM_OBJECT->mITEM_INFO->iCheckSetItem == 1)
			result = 3;
		else
			result = 40;
		break;
	case 4:
		if (tITEM_OBJECT->mITEM_INFO->iCheckSetItem == 1)
			result = 25;
		else
			result = 27;
		break;
	case 5:
		result = 2;
		break;
	case 6:
		result = 2;
		break;
	default:
		result = 1;
		break;
	}
	return result;
}

BOOL UTIL::CheckGeneralMovingZoneForLocation(float tCoord[3])
{
	return mGDATA->mZONE.mRANGE1.GetYCoord( tCoord[0], tCoord[2], &tCoord[1], TRUE, tCoord[1] + 20.0f, FALSE, TRUE);
}

BOOL UTIL::CheckJumpRunMovingZoneForLocation(float tCoord[3])
{
	BOOL result;
	float y1;
	float y2;

	if (!mGDATA->mZONE.mRANGE1.GetYCoord( tCoord[0], tCoord[2], &y1, TRUE, tCoord[1] + 20.0f, FALSE, TRUE))
		return 1;
	if (mGDATA->mZONE.mRANGE2.GetYCoord( tCoord[0], tCoord[2], &y2, TRUE, tCoord[1] + 20.0f, FALSE, TRUE))
		result = y1 < y2;
	else
		result = 0;
	return result;
}

BOOL UTIL::CheckPossibleMoveForMousePoint(int mX, int mY)
{
	float tLength;
	int sIndex, sPoint, sFactor, sBonus;
	float tCoord[3];
	int tTrisIndex;

	sFactor = 0;
	if (mMYINFO->mHotKeyIndex != -1 && mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][mMYINFO->mHotKeyIndex][2] == 1 && (mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][mMYINFO->mHotKeyIndex][0] == 3 || mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][mMYINFO->mHotKeyIndex][0] == 22 || mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][mMYINFO->mHotKeyIndex][0] == 41))
	{
		sFactor = 1;
		sIndex = mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][mMYINFO->mHotKeyIndex][0];
		sPoint = mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][mMYINFO->mHotKeyIndex][1];
		sBonus = mFACTOR->GetBonusSkillValue(sIndex);
	}
	if (!sFactor)
	{
		if (CheckJumpRunMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
			return 0;
		return mGDATA->mZONE.mRANGE1.ScreenCoordToWorldCoord( mX, mY, &tTrisIndex, tCoord, 0) != 0;
	}
	if (!mZONEMAININFO->CheckPossibleJumpRun())
		return 0;
	if (!mGDATA->mZONE.mRANGE2.ScreenCoordToWorldCoord( mX, mY, &tTrisIndex, tCoord, TRUE))
	{
		if (!mGDATA->mZONE.mRANGE1.ScreenCoordToWorldCoord( mX, mY, &tTrisIndex, tCoord, TRUE))
			return 0;
	}
	tLength = ReturnLengthXYZ(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation, tCoord);
	if (tLength >= 10.0f)
	{
		return mSKILL->ReturnSkillValue(sIndex, sBonus + sPoint, 6) >= tLength;
	}
	return FALSE;
}

BOOL UTIL::CheckPossibleDrawMeWithCamera(float tCoord[3], float tLength)
{
	return sqrtf(
		(mGXD->mCameraEye.z - tCoord[2]) *
		(mGXD->mCameraEye.z - tCoord[2]) +
		(mGXD->mCameraEye.y - (tLength * 0.5f + tCoord[1])) *
		(mGXD->mCameraEye.y - (tLength * 0.5f + tCoord[1])) +
		(mGXD->mCameraEye.x - tCoord[0]) *
		(mGXD->mCameraEye.x - tCoord[0])
	) >= 10.0f;
}

void UTIL::ExamineSelectAvatar(int mX, int mY, int* tSelectObjectIndex)
{
	float v3 = 0.0f;
	float v4 = 0.0f;
	int i;

	*tSelectObjectIndex = -1;
	for (i = 1; i < mPLAY->MAX_AVATAR_OBJECT; ++i)
	{
		if (mPLAY->mAVATAR_OBJECT[i].mCheckValidState && mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState && mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSort != 12 && CheckSelectAvatar(&mPLAY->mAVATAR_OBJECT[i], mX, mY))
		{
			v4 = ReturnLengthXYZ(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation, &mGXD->mCameraEye.x);
			if (*tSelectObjectIndex == -1)
			{
				*tSelectObjectIndex = i;
				v3 = v4;
			}
			else if (v3 > v4)
			{
				*tSelectObjectIndex = i;
				v3 = v4;
			}
		}
	}
}

void UTIL::ExamineSelectNPC(int mX, int mY, int* tSelectObjectIndex)
{
	float v3 = 0.0f;
	float v4 = 0.0f;
	int i;

	*tSelectObjectIndex = -1;
	for (i = 0; i < mPLAY->MAX_NPC_OBJECT; ++i)
	{
		if (mPLAY->mNPC_OBJECT[i].mCheckValidState && CheckSelectNPC(&mPLAY->mNPC_OBJECT[i], mX, mY))
		{
			v4 = ReturnLengthXYZ(mPLAY->mNPC_OBJECT[i].nAction.aLocation, &mGXD->mCameraEye.x);
			if (*tSelectObjectIndex == -1)
			{
				*tSelectObjectIndex = i;
				v3 = v4;
			}
			else if (v3 > v4)
			{
				*tSelectObjectIndex = i;
				v3 = v4;
			}
		}
	}
}

void UTIL::ExamineSelectMonster(int mX, int mY, int* tSelectObjectIndex)
{
	float v3 = 0.0f;
	float v4 = 0.0f;
	int i;

	*tSelectObjectIndex = -1;
	for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT; ++i)
	{
		if (mPLAY->mMONSTER_OBJECT[i].mCheckValidState && mPLAY->mMONSTER_OBJECT[i].mDATA.mLifeValue >= 1 && CheckSelectMonster(&mPLAY->mMONSTER_OBJECT[i], mX, mY))
		{
			v4 = ReturnLengthXYZ(mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation, &mGXD->mCameraEye.x);
			if (*tSelectObjectIndex == -1)
			{
				*tSelectObjectIndex = i;
				v3 = v4;
			}
			else if (v3 > v4)
			{
				*tSelectObjectIndex = i;
				v3 = v4;
			}
		}
	}
}

void UTIL::ExamineSelectItem(int mX, int mY, int* tSelectObjectIndex)
{
	float v3 = 0.0f;
	float v4 = 0.0f;
	int i;

	*tSelectObjectIndex = -1;
	for (i = 0; i < mPLAY->MAX_ITEM_OBJECT; ++i)
	{
		if (mPLAY->mITEM_OBJECT[i].mCheckValidState && CheckSelectItem(&mPLAY->mITEM_OBJECT[i], mX, mY))
		{
			v4 = ReturnLengthXYZ(mPLAY->mITEM_OBJECT[i].iLocation, &mGXD->mCameraEye.x);
			if (*tSelectObjectIndex == -1)
			{
				*tSelectObjectIndex = i;
				v3 = v4;
			}
			else if (v3 > v4)
			{
				*tSelectObjectIndex = i;
				v3 = v4;
			}
		}
	}
}

void UTIL::ExamineSelectDeputyPShop(int mX, int mY, int* tSelectObjectIndex)
{
	float v3 = 0.0f;
	float v4 = 0.0f;
	int i;

	*tSelectObjectIndex = -1;
	for (i = 0; i < mPLAY->MAX_DEPUTY_PSHOP; ++i)
	{
		if (mPLAY->mDEPUTY_PSHOP[i].mCheckValidState && CheckSelectDeputyPSHOP(&mPLAY->mDEPUTY_PSHOP[i], mX, mY))
		{
			v4 = ReturnLengthXYZ(mPLAY->mDEPUTY_PSHOP[i].mInfo.pLocation, &mGXD->mCameraEye.x);
			if (*tSelectObjectIndex == -1)
			{
				*tSelectObjectIndex = i;
				v3 = v4;
			}
			else if (v3 > v4)
			{
				*tSelectObjectIndex = i;
				v3 = v4;
			}
		}
	}
}

BOOL UTIL::CheckSelectAvatar(AVATAR_OBJECT* a1, int mX, int mY)
{
	float a4[3] = {0};
	float a5[3] = {0};

	a4[0] = a1->mDATA.aAction.aLocation[0] - 4.5f;
	a4[1] = a1->mDATA.aAction.aLocation[1];
	a4[2] = a1->mDATA.aAction.aLocation[2] - 4.5f;
	a5[0] = a1->mDATA.aAction.aLocation[0] + 4.5f;
	a5[1] = a1->mDATA.aAction.aLocation[1] + 20.0f;
	a5[2] = a1->mDATA.aAction.aLocation[2] + 4.5f;
	return mGXD->CheckCollisionForMouseBox(mX, mY, a4, a5);
}

BOOL UTIL::CheckSelectNPC(NPC_OBJECT* a1, int mX, int mY)
{
	float a4[3] = {0};
	float a5[3] = {0};

	a4[0] = a1->nAction.aLocation[0] - a1->nInfo->nSize[0] * 0.5f;
	a4[1] = a1->nAction.aLocation[1];
	a4[2] = a1->nAction.aLocation[2] - a1->nInfo->nSize[2] * 0.5f;
	a5[0] = a1->nInfo->nSize[0] * 0.5f + a1->nAction.aLocation[0];
	a5[1] = a1->nInfo->nSize[1] + a1->nAction.aLocation[1];
	a5[2] = a1->nInfo->nSize[2] * 0.5f + a1->nAction.aLocation[2];
	return mGXD->CheckCollisionForMouseBox(mX, mY, a4, a5);
}

BOOL UTIL::CheckSelectNPC2(NPC_OBJECT* a1, float tCoord[3])
{
	return ReturnLengthXYZ(a1->nAction.aLocation, tCoord) < 10.0f;
}

BOOL UTIL::CheckSelectMonster(MONSTER_OBJECT* a1, int mX, int mY)
{
	float a4[3] = {0};
	float a5[3] = {0};

	a4[0] = a1->mDATA.mAction.aLocation[0] - a1->mMONSTER_INFO->mSize[0] * 0.5f;
	a4[1] = a1->mMONSTER_INFO->mSize[3] + a1->mDATA.mAction.aLocation[1];
	a4[2] = a1->mDATA.mAction.aLocation[2] - a1->mMONSTER_INFO->mSize[2] * 0.5f;
	a5[0] = a1->mMONSTER_INFO->mSize[0] * 0.5f + a1->mDATA.mAction.aLocation[0];
	a5[1] = a1->mMONSTER_INFO->mSize[1] + a1->mDATA.mAction.aLocation[1] + a1->mMONSTER_INFO->mSize[3];
	a5[2] = a1->mMONSTER_INFO->mSize[2] * 0.5f + a1->mDATA.mAction.aLocation[2];

	return mGXD->CheckCollisionForMouseBox(mX, mY, a4, a5);
}

BOOL UTIL::CheckSelectMonster2(MONSTER_OBJECT* a1, float tCoord[3])
{
	if ((mGXD->mKeyboardImmediateData[DIK_LCONTROL] & 0x80) != 0)
		return 1.0f > ReturnLengthXYZ(a1->mDATA.mAction.aLocation, tCoord);

	return a1->mRadiusForSize + 5.0f > ReturnLengthXYZ(a1->mDATA.mAction.aLocation, tCoord);
}

BOOL UTIL::CheckSelectItem(ITEM_OBJECT* a1, int mX, int mY)
{
	MESHSIZE_FOR_GXD tMI;

	if (mGDATA->mMOB_005[a1->iMObjectIdx].GetBoundingInfo( 0.0f, a1->iLocation, a1->iAngle, &tMI, 0))
		return mGXD->CheckCollisionForMouseMS(mX, mY, &tMI);
	return 0;
}

BOOL UTIL::CheckSelectDeputyPSHOP(DEPUTY_PSHOP_OBJECT* a1, int mX, int mY)
{
	float a4[3] = { 0 };
	float a5[3] = { 0 };

	a4[0] = a1->mInfo.pLocation[0] - 4.5f;
	a4[1] = a1->mInfo.pLocation[1];
	a4[2] = a1->mInfo.pLocation[2] - 4.5f;
	a5[0] = a1->mInfo.pLocation[0] + 4.5f;
	a5[1] = a1->mInfo.pLocation[1] + 11.0f;
	a5[2] = a1->mInfo.pLocation[2] + 4.5f;
	return mGXD->CheckCollisionForMouseBox(mX, mY, a4, a5);
}

BOOL UTIL::CheckSelectDeputyPSHOP2(DEPUTY_PSHOP_OBJECT* a1, float tCoord[3])
{
	return ReturnLengthXYZ(a1->mInfo.pLocation, tCoord) < 10.0f;
}

BOOL UTIL::Path(int fSort, float* fCoord, float fMoveSpeed, float* fResult)
{
	BOOL tCheckArrival;
	int i;
	float tCoord[3] = {0};
	float tECoord[3] = {0};

	if (fSort != 1)
		return 0;
	mGDATA->mZONE.mRANGE1.Path( mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation, fCoord, fMoveSpeed, 0.033f, fResult);
	if (ReturnLengthXYZ(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation, fResult) < 1.0f)
		return 0;
	tCoord[0] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0];
	tCoord[1] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1];
	tCoord[2] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2];
	for (i = 0; i < mPLAY->MAX_NPC_OBJECT; ++i)
	{
		if (mPLAY->mNPC_OBJECT[i].mCheckValidState)
			mPLAY->mNPC_OBJECT[i].unk2 = CheckSelectNPC2(&mPLAY->mNPC_OBJECT[i], tCoord);
	}
	for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT; ++i)
	{
		if (mPLAY->mMONSTER_OBJECT[i].mCheckValidState)
		{
			if (mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mCheckCollision == 1)
				mPLAY->mMONSTER_OBJECT[i].c01 = 1;
			else
				mPLAY->mMONSTER_OBJECT[i].c01 = CheckSelectMonster2(&mPLAY->mMONSTER_OBJECT[i], tCoord);
		}
	}
	tECoord[0] = fResult[0];
	tECoord[1] = fResult[1];
	tECoord[2] = fResult[2];
	tCheckArrival = FALSE;
	while (!tCheckArrival)
	{
		fResult[0] = tCoord[0];
		fResult[1] = tCoord[1];
		fResult[2] = tCoord[2];
		if (!mGDATA->mZONE.mRANGE1.Move( tCoord, tECoord, fMoveSpeed, 0.033f, &tCheckArrival))
			return 0;
		for (i = 0; i < mPLAY->MAX_NPC_OBJECT; ++i)
		{
			if (mPLAY->mNPC_OBJECT[i].mCheckValidState && !mPLAY->mNPC_OBJECT[i].unk2 && CheckSelectNPC2(&mPLAY->mNPC_OBJECT[i], tCoord))
				return ReturnLengthXYZ(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation, fResult) >= 1.0f;
		}
		for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT; ++i)
		{
			if (mPLAY->mMONSTER_OBJECT[i].mCheckValidState && !mPLAY->mMONSTER_OBJECT[i].c01 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mCheckCollision != 1 && CheckSelectMonster2(&mPLAY->mMONSTER_OBJECT[i], tCoord))
				return ReturnLengthXYZ(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation, fResult) >= 1.0f;
		}
		if (CollisionWithReservedRegion(mMYINFO->mPresentZoneNumber, tCoord))
			return ReturnLengthXYZ(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation, fResult) >= 1.0f;
	}
	fResult[0] = tCoord[0];
	fResult[1] = tCoord[1];
	fResult[2] = tCoord[2];
	return 1;
}

BOOL UTIL::Collision(float tCoord[3])
{
	int i;
	int j;
	int k;

	for (i = 0; i < mPLAY->MAX_NPC_OBJECT; ++i)
	{
		if (mPLAY->mNPC_OBJECT[i].mCheckValidState && CheckSelectNPC2(&mPLAY->mNPC_OBJECT[i], tCoord))
			return 1;
	}
	for (j = 0; j < mPLAY->MAX_MONSTER_OBJECT; ++j)
	{
		if (mPLAY->mMONSTER_OBJECT[j].mCheckValidState && mPLAY->mMONSTER_OBJECT[j].mMONSTER_INFO->mCheckCollision != 1 && CheckSelectMonster2(&mPLAY->mMONSTER_OBJECT[j], tCoord))
			return 1;
	}
	for (k = 0; k < mPLAY->MAX_DEPUTY_PSHOP; ++k)
	{
		if (mPLAY->mDEPUTY_PSHOP[k].mCheckValidState && CheckSelectDeputyPSHOP2(&mPLAY->mDEPUTY_PSHOP[k], tCoord))
			return 1;
	}
	return CollisionWithReservedRegion(mMYINFO->mPresentZoneNumber, tCoord);
}

BOOL UTIL::CollisionWithReservedRegion(int tZoneNumber, float tCoord[3])
{
	float v2;
	BOOL result;
	float v4;
	float v5;
	float v6;
	float v7;
	float v8;
	float v9;
	float v10;
	float v11;
	float v12;
	float v13;
	float v14;
	float v15;
	float v16;
	float v17;
	float v18;
	float v19;
	float v20;
	float v21;
	float v22;
	float v23;
	float v24;
	float v25;
	float v26;
	float v27;
	float v28;
	float v29;
	float v30;
	float v31;
	float v32;
	float v33;
	float v34;
	float v35;
	float v36;
	float v37;
	float v38;
	float tLocation[3] = {0};
	int v40;
	float v41;
	int a1a;

	v41 = 40.0f;
	if (tZoneNumber > 274)
	{
		if (tZoneNumber == 291)
		{
			tLocation[0] = 838.0f;
			tLocation[1] = 223.0f;
			tLocation[2] = 7384.0f;
			v34 = ReturnLengthXYZ(tLocation, tCoord);
			if (v41 > v34)
				return 1;
			tLocation[0] = -838.0f;
			tLocation[1] = 223.0f;
			tLocation[2] = 7384.0f;
			v35 = ReturnLengthXYZ(tLocation, tCoord);
			if (v41 > v35)
				return 1;
			tLocation[0] = -838.0f;
			tLocation[1] = 223.0f;
			tLocation[2] = 5717.0f;
			v36 = ReturnLengthXYZ(tLocation, tCoord);
			if (v41 > v36)
				return 1;
			tLocation[0] = 838.0f;
			tLocation[1] = 223.0f;
			tLocation[2] = 5717.0f;
			v37 = ReturnLengthXYZ(tLocation, tCoord);
			if (v41 > v37)
				return 1;
		}
		goto LABEL_92;
	}
	if (tZoneNumber >= 270)
	{
		tLocation[0] = 4.0f;
		tLocation[1] = 0.0f;
		tLocation[2] = -804.0f;
		v32 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 > v32)
			return 1;
		tLocation[0] = 2.0f;
		tLocation[1] = 0.0f;
		tLocation[2] = 4800.0f;
		v33 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 > v33)
			return 1;
	LABEL_92:
		a1a = mCHUGSOUNG_WAR_UI->ZoneIndex(mMYINFO->mPresentZoneNumber);
		v40 = mCHUGSOUNG_WAR_UI->mState1Tower[a1a] / 100;
		if (a1a == -1 || mCHUGSOUNG_WAR_UI->mState1Tower[a1a] <= 0)
			goto LABEL_100;
		ReturnChugSoungWarCastleInfo(a1a, tLocation);
		switch (v40)
		{
		case 0:
		case 9:
			v41 = 0.0f;
			break;
		case 1:
		case 2:
		case 3:
		case 4:
			v41 = 55.0f;
			break;
		case 5:
		case 6:
		case 7:
		case 8:
			v41 = 60.0f;
			break;
		}
		v38 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 <= v38)
			LABEL_100:
		result = 0;
		else
			result = 1;
		return result;
	}
	switch (tZoneNumber)
	{
	case 2:
		tLocation[0] = -1810.0f;
		tLocation[1] = -1.0f;
		tLocation[2] = 3155.0f;
		v2 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 <= v2)
			goto LABEL_92;
		return 1;
	case 3:
		tLocation[0] = -6760.0f;
		tLocation[1] = 0.0f;
		tLocation[2] = 1187.0f;
		v4 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 > v4)
			return 1;
		tLocation[0] = -7780.0f;
		tLocation[1] = 0.0f;
		tLocation[2] = 400.0f;
		v5 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 > v5)
			return 1;
		tLocation[0] = -6864.0f;
		tLocation[1] = 0.0f;
		tLocation[2] = 2761.0f;
		v6 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 <= v6)
			goto LABEL_92;
		return 1;
	case 4:
		tLocation[0] = 7839.0f;
		tLocation[1] = 461.0f;
		tLocation[2] = 6520.0f;
		v7 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 <= v7)
			goto LABEL_92;
		return 1;
	case 7:
		tLocation[0] = -831.0f;
		tLocation[1] = 10.0f;
		tLocation[2] = -3392.0f;
		v8 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 <= v8)
			goto LABEL_92;
		return 1;
	case 8:
		tLocation[0] = 4410.0f;
		tLocation[1] = 28.0f;
		tLocation[2] = 4666.0f;
		v9 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 > v9)
			return 1;
		tLocation[0] = 5493.0f;
		tLocation[1] = 38.0f;
		tLocation[2] = 4174.0f;
		v10 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 > v10)
			return 1;
		tLocation[0] = 5545.0f;
		tLocation[1] = 41.0f;
		tLocation[2] = 6452.0f;
		v11 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 <= v11)
			goto LABEL_92;
		return 1;
	case 9:
		tLocation[0] = -2438.0f;
		tLocation[1] = -590.0f;
		tLocation[2] = 6697.0f;
		v12 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 <= v12)
			goto LABEL_92;
		return 1;
	case 12:
		tLocation[0] = -4045.0f;
		tLocation[1] = 0.0f;
		tLocation[2] = 1648.0f;
		v13 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 <= v13)
			goto LABEL_92;
		return 1;
	case 13:
		tLocation[0] = -7610.0f;
		tLocation[1] = 0.0f;
		tLocation[2] = 5763.0f;
		v14 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 > v14)
			return 1;
		tLocation[0] = -6684.0f;
		tLocation[1] = 0.0f;
		tLocation[2] = 5319.0f;
		v15 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 > v15)
			return 1;
		tLocation[0] = -5397.0f;
		tLocation[1] = 0.0f;
		tLocation[2] = 5819.0f;
		v16 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 <= v16)
			goto LABEL_92;
		return 1;
	case 14:
		tLocation[0] = 7174.0f;
		tLocation[1] = 336.0f;
		tLocation[2] = 6191.0f;
		v17 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 <= v17)
			goto LABEL_92;
		return 1;
	case 74:
		tLocation[0] = -2.0f;
		tLocation[1] = 0.0f;
		tLocation[2] = 2626.0f;
		v31 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 <= v31)
			goto LABEL_92;
		return 1;
	case 88:
		tLocation[0] = 753.0f;
		tLocation[1] = -131.0f;
		tLocation[2] = 3333.0f;
		v18 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 > v18)
			return 1;
		tLocation[0] = 737.0f;
		tLocation[1] = -131.0f;
		tLocation[2] = 1793.0f;
		v19 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 > v19)
			return 1;
		tLocation[0] = -806.0f;
		tLocation[1] = -131.0f;
		tLocation[2] = 1831.0f;
		v20 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 > v20)
			return 1;
		tLocation[0] = -736.0f;
		tLocation[1] = -131.0f;
		tLocation[2] = 3304.0f;
		v21 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 <= v21)
			goto LABEL_92;
		return 1;
	case 138:
	case 139:
	case 165:
	case 166:
		tLocation[0] = -245.0f;
		tLocation[1] = 0.0f;
		tLocation[2] = -2932.0f;
		v22 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 > v22)
			return 1;
		tLocation[0] = -260.0f;
		tLocation[1] = 5.0f;
		tLocation[2] = -722.0f;
		v23 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 > v23)
			return 1;
		tLocation[0] = -264.0f;
		tLocation[1] = 10.0f;
		tLocation[2] = 1465.0f;
		v24 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 > v24)
			return 1;
		tLocation[0] = -255.0f;
		tLocation[1] = 15.0f;
		tLocation[2] = 3655.0f;
		v25 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 <= v25)
			goto LABEL_92;
		return 1;
	case 141:
		tLocation[0] = -1132.0f;
		tLocation[1] = 0.0f;
		tLocation[2] = 3486.0f;
		v26 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 <= v26)
			goto LABEL_92;
		return 1;
	case 142:
		tLocation[0] = -2505.0f;
		tLocation[1] = 0.0f;
		tLocation[2] = 7201.0f;
		v27 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 > v27)
			return 1;
		tLocation[0] = -2063.0f;
		tLocation[1] = 1.0f;
		tLocation[2] = 6846.0f;
		v28 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 > v28)
			return 1;
		tLocation[0] = -2948.0f;
		tLocation[1] = 8.0f;
		tLocation[2] = 6105.0f;
		v29 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 <= v29)
			goto LABEL_92;
		result = 1;
		break;
	case 143:
		tLocation[0] = -38.0f;
		tLocation[1] = 0.0f;
		tLocation[2] = 4432.0f;
		v30 = ReturnLengthXYZ(tLocation, tCoord);
		if (v41 <= v30)
			goto LABEL_92;
		return 1;
	default:
		goto LABEL_92;
	}
	return result;
}

void UTIL::DrawReservedRegion(int tDrawSort)
{
	float a1a[3] = {0};
	float a4[3] = {0};
	float a5[3] = {0,0,0};
	int v29;
	int i;
	int v31;

	if (mMYINFO->mPresentZoneNumber <= 291)
	{
		if (mMYINFO->mPresentZoneNumber == 291)
		{
			a1a[0] = 838.0f;
			a1a[1] = 223.0f;
			a1a[2] = 7384.0f;
			for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
				;
			if (i == mPLAY->MAX_MONSTER_OBJECT)
			{
				v29 = 218;
				v31 = GetTotalFrameNum5(v29, 0);
				if (v31 > 0)
				{
					a4[0] = a1a[0];
					a4[1] = a1a[1];
					a4[2] = a1a[2];
					DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
				}
			}
			a1a[0] = -838.0f;
			a1a[1] = 223.0f;
			a1a[2] = 7384.0f;
			for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
				;
			if (i == mPLAY->MAX_MONSTER_OBJECT)
			{
				v29 = 218;
				v31 = GetTotalFrameNum5(v29, 0);
				if (v31 > 0)
				{
					a4[0] = a1a[0];
					a4[1] = a1a[1];
					a4[2] = a1a[2];
					DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
				}
			}
			a1a[0] = -838.0f;
			a1a[1] = 223.0f;
			a1a[2] = 5717.0f;
			for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
				;
			if (i == mPLAY->MAX_MONSTER_OBJECT)
			{
				v29 = 218;
				v31 = GetTotalFrameNum5(v29, 0);
				if (v31 > 0)
				{
					a4[0] = a1a[0];
					a4[1] = a1a[1];
					a4[2] = a1a[2];
					DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
				}
			}
			a1a[0] = 838.0f;
			a1a[1] = 223.0f;
			a1a[2] = 5717.0f;
			for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
				;
			if (i == mPLAY->MAX_MONSTER_OBJECT)
			{
				v29 = 218;
				v31 = GetTotalFrameNum5(v29, 0);
				if (v31 > 0)
				{
					a4[0] = a1a[0];
					a4[1] = a1a[1];
					a4[2] = a1a[2];
					DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
				}
			}
		}
		else
		{
			switch (mMYINFO->mPresentZoneNumber)
			{
			case 2:
				a1a[0] = -1810.0f;
				a1a[1] = -1.0f;
				a1a[2] = 3155.0f;
				for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
					;
				if (i == mPLAY->MAX_MONSTER_OBJECT)
				{
					v29 = 218;
					v31 = GetTotalFrameNum5(v29, 0);
					if (v31 > 0)
					{
						a4[0] = a1a[0];
						a4[1] = a1a[1];
						a4[2] = a1a[2];
						DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
					}
				}
				break;
			case 3:
				a1a[0] = -6760.0f;
				a1a[1] = 0.0f;
				a1a[2] = 1187.0f;
				for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
					;
				if (i == mPLAY->MAX_MONSTER_OBJECT)
				{
					v29 = 218;
					v31 = GetTotalFrameNum5(v29, 0);
					if (v31 > 0)
					{
						a4[0] = a1a[0];
						a4[1] = a1a[1];
						a4[2] = a1a[2];
						DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
					}
				}
				a1a[0] = -7780.0f;
				a1a[1] = 0.0f;
				a1a[2] = 400.0f;
				for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
					;
				if (i == mPLAY->MAX_MONSTER_OBJECT)
				{
					v29 = 218;
					v31 = GetTotalFrameNum5(v29, 0);
					if (v31 > 0)
					{
						a4[0] = a1a[0];
						a4[1] = a1a[1];
						a4[2] = a1a[2];
						DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
					}
				}
				a1a[0] = -6864.0f;
				a1a[1] = 0.0f;
				a1a[2] = 2761.0f;
				for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
					;
				if (i == mPLAY->MAX_MONSTER_OBJECT)
				{
					v29 = 218;
					v31 = GetTotalFrameNum5(v29, 0);
					if (v31 > 0)
					{
						a4[0] = a1a[0];
						a4[1] = a1a[1];
						a4[2] = a1a[2];
						DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
					}
				}
				break;
			case 4:
				a1a[0] = 7839.0f;
				a1a[1] = 461.0f;
				a1a[2] = 6520.0f;
				for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
					;
				if (i == mPLAY->MAX_MONSTER_OBJECT)
				{
					v29 = 218;
					v31 = GetTotalFrameNum5(v29, 0);
					if (v31 > 0)
					{
						a4[0] = a1a[0];
						a4[1] = a1a[1];
						a4[2] = a1a[2];
						DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
					}
				}
				break;
			case 7:
				a1a[0] = -831.0f;
				a1a[1] = 10.0f;
				a1a[2] = -3392.0f;
				for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
					;
				if (i == mPLAY->MAX_MONSTER_OBJECT)
				{
					v29 = 218;
					v31 = GetTotalFrameNum5(v29, 0);
					if (v31 > 0)
					{
						a4[0] = a1a[0];
						a4[1] = a1a[1];
						a4[2] = a1a[2];
						DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
					}
				}
				break;
			case 8:
				a1a[0] = 4410.0f;
				a1a[1] = 28.0f;
				a1a[2] = 4666.0f;
				for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
					;
				if (i == mPLAY->MAX_MONSTER_OBJECT)
				{
					v29 = 218;
					v31 = GetTotalFrameNum5(v29, 0);
					if (v31 > 0)
					{
						a4[0] = a1a[0];
						a4[1] = a1a[1];
						a4[2] = a1a[2];
						DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
					}
				}
				a1a[0] = 5493.0f;
				a1a[1] = 38.0f;
				a1a[2] = 4174.0f;
				for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
					;
				if (i == mPLAY->MAX_MONSTER_OBJECT)
				{
					v29 = 218;
					v31 = GetTotalFrameNum5(v29, 0);
					if (v31 > 0)
					{
						a4[0] = a1a[0];
						a4[1] = a1a[1];
						a4[2] = a1a[2];
						DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
					}
				}
				a1a[0] = 5545.0f;
				a1a[1] = 41.0f;
				a1a[2] = 6452.0f;
				for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
					;
				if (i == mPLAY->MAX_MONSTER_OBJECT)
				{
					v29 = 218;
					v31 = GetTotalFrameNum5(v29, 0);
					if (v31 > 0)
					{
						a4[0] = a1a[0];
						a4[1] = a1a[1];
						a4[2] = a1a[2];
						DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
					}
				}
				break;
			case 9:
				a1a[0] = -2438.0f;
				a1a[1] = -590.0f;
				a1a[2] = 6697.0f;
				for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
					;
				if (i == mPLAY->MAX_MONSTER_OBJECT)
				{
					v29 = 218;
					v31 = GetTotalFrameNum5(v29, 0);
					if (v31 > 0)
					{
						a4[0] = a1a[0];
						a4[1] = a1a[1];
						a4[2] = a1a[2];
						DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
					}
				}
				break;
			case 12:
				a1a[0] = -4045.0f;
				a1a[1] = 0.0f;
				a1a[2] = 1648.0f;
				for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
					;
				if (i == mPLAY->MAX_MONSTER_OBJECT)
				{
					v29 = 218;
					v31 = GetTotalFrameNum5(v29, 0);
					if (v31 > 0)
					{
						a4[0] = a1a[0];
						a4[1] = a1a[1];
						a4[2] = a1a[2];
						DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
					}
				}
				break;
			case 13:
				a1a[0] = -7610.0f;
				a1a[1] = 0.0f;
				a1a[2] = 5763.0f;
				for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
					;
				if (i == mPLAY->MAX_MONSTER_OBJECT)
				{
					v29 = 218;
					v31 = GetTotalFrameNum5(v29, 0);
					if (v31 > 0)
					{
						a4[0] = a1a[0];
						a4[1] = a1a[1];
						a4[2] = a1a[2];
						DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
					}
				}
				a1a[0] = -6684.0f;
				a1a[1] = 0.0f;
				a1a[2] = 5319.0f;
				for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
					;
				if (i == mPLAY->MAX_MONSTER_OBJECT)
				{
					v29 = 218;
					v31 = GetTotalFrameNum5(v29, 0);
					if (v31 > 0)
					{
						a4[0] = a1a[0];
						a4[1] = a1a[1];
						a4[2] = a1a[2];
						DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
					}
				}
				a1a[0] = -5397.0f;
				a1a[1] = 0.0f;
				a1a[2] = 5819.0f;
				for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
					;
				if (i == mPLAY->MAX_MONSTER_OBJECT)
				{
					v29 = 218;
					v31 = GetTotalFrameNum5(v29, 0);
					if (v31 > 0)
					{
						a4[0] = a1a[0];
						a4[1] = a1a[1];
						a4[2] = a1a[2];
						DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
					}
				}
				break;
			case 14:
				a1a[0] = 7174.0f;
				a1a[1] = 336.0f;
				a1a[2] = 6191.0f;
				for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
					;
				if (i == mPLAY->MAX_MONSTER_OBJECT)
				{
					v29 = 218;
					v31 = GetTotalFrameNum5(v29, 0);
					if (v31 > 0)
					{
						a4[0] = a1a[0];
						a4[1] = a1a[1];
						a4[2] = a1a[2];
						DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
					}
				}
				break;
			case 74:
				a1a[0] = -2.0f;
				a1a[1] = 0.0f;
				a1a[2] = 2626.0f;
				for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
					;
				if (i == mPLAY->MAX_MONSTER_OBJECT)
				{
					v29 = 218;
					v31 = GetTotalFrameNum5(v29, 0);
					if (v31 > 0)
					{
						a4[0] = a1a[0];
						a4[1] = a1a[1];
						a4[2] = a1a[2];
						DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
					}
				}
				break;
			case 141:
				a1a[0] = -1132.0f;
				a1a[1] = 0.0f;
				a1a[2] = 3486.0f;
				for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
					;
				if (i == mPLAY->MAX_MONSTER_OBJECT)
				{
					v29 = 218;
					v31 = GetTotalFrameNum5(v29, 0);
					if (v31 > 0)
					{
						a4[0] = a1a[0];
						a4[1] = a1a[1];
						a4[2] = a1a[2];
						DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
					}
				}
				break;
			case 142:
				a1a[0] = -2505.0f;
				a1a[1] = 0.0f;
				a1a[2] = 7201.0f;
				for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
					;
				if (i == mPLAY->MAX_MONSTER_OBJECT)
				{
					v29 = 218;
					v31 = GetTotalFrameNum5(v29, 0);
					if (v31 > 0)
					{
						a4[0] = a1a[0];
						a4[1] = a1a[1];
						a4[2] = a1a[2];
						DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
					}
				}
				a1a[0] = -2063.0f;
				a1a[1] = 1.0f;
				a1a[2] = 6846.0f;
				for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
					;
				if (i == mPLAY->MAX_MONSTER_OBJECT)
				{
					v29 = 218;
					v31 = GetTotalFrameNum5(v29, 0);
					if (v31 > 0)
					{
						a4[0] = a1a[0];
						a4[1] = a1a[1];
						a4[2] = a1a[2];
						DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
					}
				}
				a1a[0] = -2948.0f;
				a1a[1] = 8.0f;
				a1a[2] = 6105.0f;
				for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
					;
				if (i == mPLAY->MAX_MONSTER_OBJECT)
				{
					v29 = 218;
					v31 = GetTotalFrameNum5(v29, 0);
					if (v31 > 0)
					{
						a4[0] = a1a[0];
						a4[1] = a1a[1];
						a4[2] = a1a[2];
						DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
					}
				}
				break;
			case 143:
				a1a[0] = -38.0f;
				a1a[1] = 0.0f;
				a1a[2] = 4432.0f;
				for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 11 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 12 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 13 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 14 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 15 && mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSpecialType != 28 || ReturnLengthXYZ(a1a, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation) >= 10.0f); ++i)
					;
				if (i == mPLAY->MAX_MONSTER_OBJECT)
				{
					v29 = 218;
					v31 = GetTotalFrameNum5(v29, 0);
					if (v31 > 0)
					{
						a4[0] = a1a[0];
						a4[1] = a1a[1];
						a4[2] = a1a[2];
						DisplayMObject5(v29, tDrawSort, my.GetNewFrame(v31), a4, a5, 0);
					}
				}
				break;
			default:
				return;
			}
		}
	}
}

int UTIL::ReturnISValue(int a2)
{
	return ::ReturnISValue(a2);
}

int UTIL::ReturnIUValue(int a2)
{
	return ::ReturnIUValue(a2);
}

int UTIL::ReturnIMValue(int a2)
{
	return ::ReturnIMValue(a2);
}

int UTIL::ReturnIZValue(int a2)
{
	return ::ReturnIZValue(a2);
}

int UTIL::ChangeISValue(int a1, int a2)
{
	return ::ChangeISValue(a1, a2);
}

int UTIL::ChangeIUValue(int a1, int a2)
{
	return ::ChangeIUValue(a1, a2);
}

int UTIL::ResetISValue(int a1)
{
	char v2[4] = {0};
	int v3;

	CopyMemory(v2, &a1, 4);
	v2[0] = 0;
	CopyMemory(&v3, v2, 4);
	return v3;
}

int UTIL::ResetIUValue(int a1)
{
	char v2[4] = {0};
	int v3;

	CopyMemory(v2, &a1, 4);
	v2[1] = 0;
	CopyMemory(&v3, v2, 4);
	return v3;
}

int UTIL::ResetIMValue(int a1)
{
	char v2[4] = {0};
	int v3;

	CopyMemory(v2, &a1, 4);
	v2[2] = 0;
	CopyMemory(&v3, v2, 4);
	return v3;
}

int UTIL::SetIMValue(int a1, int a2)
{
	char v3[4] = {0};
	int v4;

	CopyMemory(v3, &a1, 4);
	v3[2] = a2;
	CopyMemory(&v4, v3, 4);
	return v4;
}

int UTIL::ChangeIMValue(int a1, int a2)
{
	return ::ChangeIMValue(a1, a2);
}

int UTIL::SetISIUIMValue(int a1, int a2, int a3)
{
	return ::SetISIUIMValue(a1, a2, a3);
}

int UTIL::SetIZValue(int a1, int a2)
{
	return ::SetIZValue(a1, a2);
}

int UTIL::ResetIZValue(int a1)
{
	return ::ResetIZValue(a1);
}

void UTIL::ChangeMoneyToString(int tMoneyNumber, char* tMoneyString, int* tColorNumber)
{
	if (tMoneyNumber <= 999999999)
	{
		if (tMoneyNumber <= 99999999)
		{
			if (tMoneyNumber <= 9999999)
			{
				if (tMoneyNumber <= 999999)
				{
					if (tMoneyNumber <= 99999)
					{
						if (tMoneyNumber <= 9999)
						{
							if (tMoneyNumber <= 999)
							{
								if (tMoneyNumber <= 99)
								{
									if (tMoneyNumber <= 9)
									{
										if (tMoneyNumber <= -1)
										{
											strcpy(tMoneyString, "INVALID");
											*tColorNumber = 2;
										}
										else
										{
											sprintf(tMoneyString, "%d", tMoneyNumber % 10);
											*tColorNumber = 1;
										}
									}
									else
									{
										sprintf(tMoneyString, "%d%d", tMoneyNumber % 100 / 10, tMoneyNumber % 10);
										*tColorNumber = 1;
									}
								}
								else
								{
									sprintf(tMoneyString, "%d%d%d", tMoneyNumber % 1000 / 100, tMoneyNumber % 100 / 10, tMoneyNumber % 10);
									*tColorNumber = 1;
								}
							}
							else
							{
								sprintf(tMoneyString, "%d,%d%d%d", tMoneyNumber % 10000 / 1000, tMoneyNumber % 1000 / 100, tMoneyNumber % 100 / 10, tMoneyNumber % 10);
								*tColorNumber = 1;
							}
						}
						else
						{
							sprintf(tMoneyString, "%d%d,%d%d%d", tMoneyNumber % 100000 / 10000, tMoneyNumber % 10000 / 1000, tMoneyNumber % 1000 / 100, tMoneyNumber % 100 / 10, tMoneyNumber % 10);
							*tColorNumber = 1;
						}
					}
					else
					{
						sprintf(tMoneyString, "%d%d%d,%d%d%d", tMoneyNumber % 1000000 / 100000, tMoneyNumber % 100000 / 10000, tMoneyNumber % 10000 / 1000, tMoneyNumber % 1000 / 100, tMoneyNumber % 100 / 10, tMoneyNumber % 10);
						*tColorNumber = 1;
					}
				}
				else
				{
					sprintf(tMoneyString, "%d,%d%d%d,%d%d%d", tMoneyNumber % 10000000 / 1000000, tMoneyNumber % 1000000 / 100000, tMoneyNumber % 100000 / 10000, tMoneyNumber % 10000 / 1000, tMoneyNumber % 1000 / 100, tMoneyNumber % 100 / 10, tMoneyNumber % 10);
					*tColorNumber = 28;
				}
			}
			else
			{
				sprintf(tMoneyString, "%d%d,%d%d%d,%d%d%d", tMoneyNumber % 100000000 / 10000000, tMoneyNumber % 10000000 / 1000000, tMoneyNumber % 1000000 / 100000, tMoneyNumber % 100000 / 10000, tMoneyNumber % 10000 / 1000, tMoneyNumber % 1000 / 100, tMoneyNumber % 100 / 10, tMoneyNumber % 10);
				*tColorNumber = 24;
			}
		}
		else
		{
			sprintf(tMoneyString, "%d%d%d,%d%d%d,%d%d%d", tMoneyNumber % 1000000000 / 100000000, tMoneyNumber % 100000000 / 10000000, tMoneyNumber % 10000000 / 1000000, tMoneyNumber % 1000000 / 100000, tMoneyNumber % 100000 / 10000, tMoneyNumber % 10000 / 1000, tMoneyNumber % 1000 / 100, tMoneyNumber % 100 / 10, tMoneyNumber % 10);
			*tColorNumber = 3;
		}
	}
	else
	{
		sprintf(tMoneyString, "%d,%d%d%d,%d%d%d,%d%d%d", tMoneyNumber / 1000000000, tMoneyNumber % 1000000000 / 100000000, tMoneyNumber % 100000000 / 10000000, tMoneyNumber % 10000000 / 1000000, tMoneyNumber % 1000000 / 100000, tMoneyNumber % 100000 / 10000, tMoneyNumber % 10000 / 1000, tMoneyNumber % 1000 / 100, tMoneyNumber % 100 / 10, tMoneyNumber % 10);
		*tColorNumber = 25;
	}
}

int UTIL::ReturnMonsterCreateObject(int mDataSortNumber)
{
	int result = -1;

	switch (mDataSortNumber)
	{
	case 100:
		result = 135;
		break;
	case 101:
		result = 136;
		break;
	case 102:
		result = 137;
		break;
	case 103:
		result = 138;
		break;
	case 104:
		result = 139;
		break;
	}
	return result;
}

int UTIL::ReturnMonsterAttackObject(int mDataSortNumber)
{
	int result = -1;

	switch (mDataSortNumber)
	{
	case 2:
		result = 42;
		break;
	case 3:
		result = 43;
		break;
	case 4:
		result = 44;
		break;
	case 5:
		result = 45;
		break;
	case 6:
		result = 46;
		break;
	case 9:
		result = 47;
		break;
	case 10:
		result = 48;
		break;
	case 11:
		result = 49;
		break;
	case 12:
		result = 50;
		break;
	case 13:
		result = 51;
		break;
	case 14:
		result = 52;
		break;
	case 17:
		result = 53;
		break;
	case 19:
		result = 54;
		break;
	case 20:
		result = 55;
		break;
	case 21:
		result = 56;
		break;
	case 22:
		result = 57;
		break;
	case 23:
		result = 58;
		break;
	case 24:
		result = 59;
		break;
	case 26:
		result = 60;
		break;
	case 27:
		result = 61;
		break;
	case 28:
		result = 62;
		break;
	case 29:
		result = 17;
		break;
	case 30:
		result = 63;
		break;
	case 31:
		result = 64;
		break;
	case 33:
		result = 31;
		break;
	case 34:
		result = 65;
		break;
	case 35:
		result = 66;
		break;
	case 36:
		result = 67;
		break;
	case 37:
		result = 68;
		break;
	case 38:
		result = 69;
		break;
	case 39:
		result = 4;
		break;
	case 40:
		result = 70;
		break;
	case 41:
		result = 71;
		break;
	case 43:
		result = 72;
		break;
	case 44:
		result = 73;
		break;
	case 45:
		result = 74;
		break;
	case 46:
		result = 75;
		break;
	case 47:
		result = 76;
		break;
	case 49:
		result = 8;
		break;
	case 50:
		result = 77;
		break;
	case 51:
		result = 30;
		break;
	case 52:
		result = 34;
		break;
	case 54:
		result = 101;
		break;
	case 55:
		result = 107;
		break;
	case 56:
		result = 108;
		break;
	case 57:
		result = 78;
		break;
	case 58:
		result = 79;
		break;
	case 59:
		result = 80;
		break;
	case 62:
		result = 81;
		break;
	case 64:
		result = 82;
		break;
	case 65:
		result = 83;
		break;
	case 66:
		result = 84;
		break;
	case 67:
		result = 85;
		break;
	case 68:
		result = 174;
		break;
	case 69:
		result = 156;
		break;
	case 71:
		result = 102;
		break;
	case 72:
		result = 86;
		break;
	case 73:
		result = 87;
		break;
	case 74:
		result = 88;
		break;
	case 76:
		result = 89;
		break;
	case 77:
		result = 157;
		break;
	case 79:
		result = 103;
		break;
	case 80:
		result = 104;
		break;
	case 81:
		result = 105;
		break;
	case 82:
		result = 168;
		break;
	case 83:
		result = 35;
		break;
	case 84:
		result = 11;
		break;
	case 85:
		result = 14;
		break;
	case 86:
		result = 140;
		break;
	case 87:
		result = 106;
		break;
	case 88:
		result = 98;
		break;
	case 89:
		result = 20;
		break;
	case 90:
		result = 38;
		break;
	case 91:
		result = 39;
		break;
	case 92:
		result = 92;
		break;
	case 93:
		result = 95;
		break;
	case 94:
		result = 96;
		break;
	case 95:
		result = 94;
		break;
	case 96:
		result = 93;
		break;
	case 97:
		result = 144;
		break;
	case 98:
		result = 7;
		break;
	case 99:
		result = 23;
		break;
	case 100:
		result = 110;
		break;
	case 101:
		result = 115;
		break;
	case 102:
		result = 120;
		break;
	case 103:
		result = 125;
		break;
	case 104:
		result = 130;
		break;
	case 105:
		result = 171;
		break;
	case 113:
		result = 40;
		break;
	case 151:
		result = 109;
		break;
	case 152:
		result = 158;
		break;
	case 153:
		result = 159;
		break;
	case 154:
		result = 160;
		break;
	case 155:
		result = 161;
		break;
	case 156:
		result = 162;
		break;
	case 157:
		result = 163;
		break;
	case 158:
		result = 164;
		break;
	case 159:
		result = 165;
		break;
	case 160:
		result = 166;
		break;
	case 161:
		result = 167;
		break;
	case 162:
		result = 145;
		break;
	case 163:
		result = 146;
		break;
	case 164:
		result = 147;
		break;
	case 165:
		result = 148;
		break;
	case 166:
		result = 149;
		break;
	case 167:
		result = 150;
		break;
	case 168:
		result = 151;
		break;
	case 169:
		result = 152;
		break;
	case 170:
		result = 155;
		break;
	case 171:
		result = 175;
		break;
	case 172:
		result = 176;
		break;
	case 173:
		result = 177;
		break;
	case 174:
		result = 178;
		break;
	case 175:
		result = 179;
		break;
	case 176:
		result = 182;
		break;
	case 177:
		result = 183;
		break;
	case 178:
		result = 184;
		break;
	case 179:
		result = 185;
		break;
	case 180:
		result = 186;
		break;
	case 181:
		result = 187;
		break;
	case 182:
		result = 188;
		break;
	case 183:
		result = 190;
		break;
	case 184:
		result = 191;
		break;
	case 185:
		result = 194;
		break;
	case 186:
		result = 197;
		break;
	case 187:
		result = 200;
		break;
	case 188:
		result = 203;
		break;
	case 189:
		result = 208;
		break;
	case 190:
		result = 213;
		break;
	case 191:
		result = 218;
		break;
	case 192:
		result = 223;
		break;
	case 194:
		result = 224;
		break;
	case 195:
		result = 225;
		break;
	case 196:
		result = 226;
		break;
	case 197:
		result = 229;
		break;
	case 198:
		result = 230;
		break;
	case 199:
		result = 231;
		break;
	case 200:
		result = 232;
		break;
	case 201:
		result = 235;
		break;
	case 202:
		result = 236;
		break;
	case 203:
		result = 237;
		break;
	case 204:
		result = 238;
		break;
	case 205:
		result = 239;
		break;
	case 206:
		result = 240;
		break;
	case 207:
		result = 243;
		break;
	case 208:
		result = 244;
		break;
	case 209:
		result = 245;
		break;
	case 210:
		result = 246;
		break;
	case 211:
		result = 249;
		break;
	case 212:
		result = 250;
		break;
	case 213:
		result = 252;
		break;
	case 214:
		result = 253;
		break;
	case 215:
		result = 254;
		break;
	case 216:
		result = 255;
		break;
	case 217:
		result = 258;
		break;
	case 218:
		result = 259;
		break;
	case 219:
		result = 251;
		break;
	case 221:
		result = 260;
		break;
	case 222:
		result = 261;
		break;
	case 223:
		result = 262;
		break;
	case 224:
		result = 265;
		break;
	case 239:
		result = 266;
		break;
	case 241:
		result = 279;
		break;
	case 242:
		result = 281;
		break;
	case 252:
		result = 282;
		break;
	case 258:
		result = 286;
		break;
	case 260:
		result = 288;
		break;
	case 262:
		result = 290;
		break;
	case 266:
		result = 292;
		break;
	case 268:
		result = 294;
		break;
	case 270:
		result = 300;
		break;
	case 272:
		result = 306;
		break;
	case 276:
		result = 312;
		break;
	case 277:
		result = 313;
		break;
	case 278:
		result = 316;
		break;
	case 279:
		result = 315;
		break;
	case 280:
		result = 317;
		break;
	case 281:
		result = 317;
		break;
	}
	return result;
}

int UTIL::ReturnMonsterSkillObject(int mDataSortNumber)
{
	int result = -1;

	switch (mDataSortNumber)
	{
	case 100:
		result = 111;
		break;
	case 101:
		result = 116;
		break;
	case 102:
		result = 121;
		break;
	case 103:
		result = 126;
		break;
	case 104:
		result = 131;
		break;
	case 188:
		result = 204;
		break;
	case 189:
		result = 209;
		break;
	case 190:
		result = 214;
		break;
	}
	return result;
}

int UTIL::ReturnMonsterBulletObject(int mDataSortNumber)
{
	int result = -1;

	switch (mDataSortNumber)
	{
	case 8:
		result = 0;
		break;
	case 25:
		result = 2;
		break;
	case 29:
		result = 18;
		break;
	case 33:
		result = 32;
		break;
	case 39:
		result = 5;
		break;
	case 49:
		result = 9;
		break;
	case 82:
		result = 169;
		break;
	case 83:
		result = 36;
		break;
	case 84:
		result = 12;
		break;
	case 85:
		result = 15;
		break;
	case 86:
		result = 141;
		break;
	case 88:
		result = 99;
		break;
	case 89:
		result = 21;
		break;
	case 100:
		result = 112;
		break;
	case 101:
		result = 117;
		break;
	case 102:
		result = 122;
		break;
	case 103:
		result = 127;
		break;
	case 104:
		result = 132;
		break;
	case 105:
		result = 172;
		break;
	case 113:
		result = 41;
		break;
	case 115:
		result = 24;
		break;
	case 116:
		result = 26;
		break;
	case 117:
		result = 28;
		break;
	case 122:
		result = 90;
		break;
	case 131:
		result = 219;
		break;
	case 132:
		result = 221;
		break;
	case 169:
		result = 153;
		break;
	case 175:
		result = 180;
		break;
	case 184:
		result = 192;
		break;
	case 185:
		result = 195;
		break;
	case 186:
		result = 198;
		break;
	case 187:
		result = 201;
		break;
	case 188:
		result = 205;
		break;
	case 189:
		result = 210;
		break;
	case 190:
		result = 215;
		break;
	case 196:
		result = 227;
		break;
	case 200:
		result = 233;
		break;
	case 206:
		result = 241;
		break;
	case 210:
		result = 247;
		break;
	case 216:
		result = 256;
		break;
	case 223:
		result = 263;
		break;
	case 268:
		result = 295;
		break;
	case 270:
		result = 301;
		break;
	case 272:
		result = 307;
		break;
	}
	return result;
}

int UTIL::ReturnMonsterDamageObject( int tDataSortNumber )
{
	int result = -1;

	switch ( tDataSortNumber )
	{
	case 8:
		result = 1;
		break;
	case 25:
		result = 3;
		break;
	case 29:
		result = 19;
		break;
	case 33:
		result = 33;
		break;
	case 39:
		result = 6;
		break;
	case 49:
		result = 10;
		break;
	case 82:
		result = 170;
		break;
	case 83:
		result = 37;
		break;
	case 84:
		result = 13;
		break;
	case 85:
		result = 16;
		break;
	case 86:
		result = 142;
		break;
	case 88:
		result = 100;
		break;
	case 89:
		result = 22;
		break;
	case 100:
		result = 113;
		break;
	case 101:
		result = 118;
		break;
	case 102:
		result = 123;
		break;
	case 103:
		result = 128;
		break;
	case 104:
		result = 133;
		break;
	case 105:
		result = 173;
		break;
	case 113:
		result = 97;
		break;
	case 115:
		result = 25;
		break;
	case 116:
		result = 27;
		break;
	case 117:
		result = 29;
		break;
	case 122:
		result = 91;
		break;
	case 131:
		result = 220;
		break;
	case 132:
		result = 222;
		break;
	case 169:
		result = 154;
		break;
	case 175:
		result = 181;
		break;
	case 184:
		result = 193;
		break;
	case 185:
		result = 196;
		break;
	case 186:
		result = 199;
		break;
	case 187:
		result = 202;
		break;
	case 188:
		result = 206;
		break;
	case 189:
		result = 211;
		break;
	case 190:
		result = 216;
		break;
	case 196:
		result = 228;
		break;
	case 200:
		result = 234;
		break;
	case 206:
		result = 242;
		break;
	case 210:
		result = 248;
		break;
	case 216:
		result = 257;
		break;
	case 223:
		result = 264;
		break;
	case 266:
		result = 316;
		break;
	case 270:
		result = 302;
		break;
	case 272:
		result = 308;
		break;
	}

	return result;
}

int UTIL::ReturnMonsterDamageSound( int tDataSortNumber )
{
	int result = -1;

	switch ( tDataSortNumber )
	{
	case 8:
		result = 265;
		break;
	case 25:
		result = 266;
		break;
	case 29:
		result = 271;
		break;
	case 33:
		result = 276;
		break;
	case 39:
		result = 267;
		break;
	case 49:
		result = 268;
		break;
	case 83:
		result = 277;
		break;
	case 84:
		result = 269;
		break;
	case 85:
		result = 270;
		break;
	case 88:
		result = 291;
		break;
	case 89:
		result = 272;
		break;
	case 100:
		result = 318;
		break;
	case 101:
		result = 319;
		break;
	case 102:
		result = 320;
		break;
	case 103:
		result = 321;
		break;
	case 104:
		result = 322;
		break;
	case 105:
		result = 342;
		break;
	case 113:
		result = 278;
		break;
	case 115:
		result = 273;
		break;
	case 116:
		result = 274;
		break;
	case 117:
		result = 275;
		break;
	case 122:
		result = 275;
		break;
	case 131:
		result = 369;
		break;
	case 132:
		result = 370;
		break;
	case 169:
		result = 340;
		break;
	case 175:
		result = 346;
		break;
	case 184:
		result = 357;
		break;
	case 185:
		result = 358;
		break;
	case 186:
		result = 359;
		break;
	case 187:
		result = 360;
		break;
	case 188:
		result = 365;
		break;
	case 189:
		result = 366;
		break;
	case 190:
		result = 367;
		break;
	case 196:
		result = 383;
		break;
	case 200:
		result = 384;
		break;
	case 206:
		result = 385;
		break;
	case 210:
		result = 386;
		break;
	case 216:
		result = 396;
		break;
	case 222:
		result = 397;
		break;
	case 252:
		result = 252;
		break;
	case 254:
		result = 252;
		break;
	case 258:
		result = 260;
		break;
	case 260:
		result = 260;
		break;
	case 262:
		result = 252;
		break;
	case 266:
		result = 260;
		break;
	case 268:
		result = 270;
		break;
	case 270:
		result = 270;
		break;
	case 272:
		result = 270;
		break;
	case 276:
		result = 276;
		break;
	case 277:
		result = 281;
		break;
	case 278:
		result = 276;
		break;
	case 279:
		result = 276;
		break;
	case 280:
		result = 281;
		break;
	case 281:
		result = 281;
		break;
	}
	return result;
}

int UTIL::ReturnMonsterDeathObject( int tDataSortNumber )
{
	int result;

	switch ( tDataSortNumber )
	{
	case 284:
		result = 318;
		break;
	case 285:
		result = 318;
		break;
	case 286:
		result = 318;
		break;
	case 287:
		result = 318;
		break;
	default:
		result = -1;
		break;
	}
	return result;
}

int UTIL::ReturnBattleTimeInfo()
{
	__time64_t Time;
	struct tm* v2;
	char v3[12];
	char v4[3];

	_time64(&Time);
	v2 = _localtime64(&Time);
	if (!v2)
		return 0;
	strcpy(v3, aEmptyChar);
	if (v2->tm_hour >= 10)
	{
		_itoa(v2->tm_hour, v4, 10);
	}
	else
	{
		v4[0] = '0';
		v4[1] = v2->tm_hour + '0';
		v4[2] = 0;
	}
	strcat(v3, v4);
	if (v2->tm_min >= 10)
	{
		_itoa(v2->tm_min, v4, 10);
	}
	else
	{
		v4[0] = '0';
		v4[1] = v2->tm_min + '0';
		v4[2] = 0;
	}
	strcat(v3, v4);
	return atoi(v3);
}

BOOL UTIL::CheckInfiniteBattleZone(void)
{
	return mMYINFO->mPresentZoneNumber >= 270 && mMYINFO->mPresentZoneNumber <= 274;
}

void UTIL::ProcessForScreenShot(void)
{
	WIN32_FIND_DATAA hFindFileData;
	HANDLE hFindFile;
	char tFileName[MAX_PATH];
	char tString[1000];
	int v6 = 1;

	while (1)
	{
		sprintf(tFileName, "G04_GSHOT\\S%d%d%d%d%d.JPG", v6 % 100000 / 10000, v6 % 10000 / 1000, v6 % 1000 / 100, v6 % 100 / 10, v6 % 10);
		hFindFile = FindFirstFileA(tFileName, &hFindFileData);
		FindClose(hFindFile);
		if (hFindFile == INVALID_HANDLE_VALUE)
			break;
		if (++v6 == 100000)
			return;
	}

	mGXD->SaveScreenToJPG(tFileName);
	mBASICUI->Insert1(154);
	sprintf(tString, "%s\\%s", mMESSAGE->Return(155), tFileName);
	mBASICUI->Insert1(tString, mFONTCOLOR[0].mSystemColor[0]);
}

char* ReturnTribeCallName(int tLevel, int msgID1_13, int msdID_L14)
{
	char* result = aEmptyChar;
	int level = tLevel % 100;
	if (level >= 1 && level <= 13)
	{
		result = mMESSAGE->Return(msgID1_13 + level);
	}
	else if (level == 14)
	{
		result = mMESSAGE->Return(msdID_L14);
	}
	return result;
}

char* UTIL::ReturnTribeCallName(int a1, int a2)
{
	char* result = aEmptyChar;

	switch (a1)
	{
	case 5:
		result = ::ReturnTribeCallName(a2, 1623 - 1, 2726);		
		break;
	case 4:
		result = ::ReturnTribeCallName(a2, 1610 - 1, 2725);
		break;
	case 3:
		result = ::ReturnTribeCallName(a2, 1584 - 1, 2723);
		break;
	case 2:
		result = ::ReturnTribeCallName(a2, 1597 - 1, 2724);
		break;
	case 1:
		result = ::ReturnTribeCallName(a2, 941 - 1, 2722);
		break;
	}
	return result;
}

BOOL UTIL::CheckPossibleEatPotionAttack(int tZoneNumber)
{
	switch (tZoneNumber)
	{
	case 1:
	case 2:
	case 3:
	case 4:
	case 6:
	case 7:
	case 8:
	case 9:
	case 11:
	case 12:
	case 13:
	case 14:
	case 38:
//	case 49:
//	case 51:
//	case 53:
	case 55:
	case 75:
	case 85:
	case 86:
	case 87:
	case 89:
	case 90:
	case 99:
	case 100:
//	case 120:
//	case 121:
//	case 122:
	case 125:
	case 140:
	case 141:
	case 142:
	case 143:
//	case 146:
//	case 147:
//	case 148:
//	case 149:
//	case 150:
//	case 151:
//	case 152:
//	case 153:
//	case 154:
//	case 155:
//	case 156:
//	case 157:
//	case 158:
//	case 159:
//	case 160:
//	case 161:
//	case 162:
//	case 163:
//	case 164:
	case 195:
	case 196:
	case 197:
	case 198:
	case 199:
	case 201:
//	case 250:
//	case 267:
//	case 268:
//	case 269:
	case 270:
	case 271:
	case 272:
	case 273:
	case 274:
//	case 295:
//	case 296:
		return 1;
	}
	return 0;
}

int UTIL::ReturnIUEffectValue(ITEM_INFO* tITEM_INFO, int tEffectSort)
{
	switch (tEffectSort)
	{
	case 1:
		switch (tITEM_INFO->iSort)
		{
		case  4:
		case 13:
		case 14:
		case 15:
		case 16:
		case 17:
		case 18:
		case 19:
		case 20:
		case 21:
			if (tITEM_INFO->iLevel < 100)
			{
				return (int)(14.34f + (0.00f + (float)(tITEM_INFO->iLevel - 45) * 0.10f) * 0.72f);
			}
			if (tITEM_INFO->iLevel < 113)
			{
				return (int)(14.34f + (6.00f + (float)(tITEM_INFO->iLevel - 100) * 0.20f) * 0.72f);
			}
			if (tITEM_INFO->iLevel < 146)
			{
				return (int)(14.34f + (8.00f + (float)(tITEM_INFO->iLevel - 113) * 0.50f) * 0.72f);
			}
			break;
		}
		break;
	case 2:
		switch (tITEM_INFO->iSort)
		{
		case  8:
			if (tITEM_INFO->iLevel < 100)
			{
				return (int)(2.00f + (0.00f + (float)(tITEM_INFO->iLevel - 45) * 0.10f) * 0.10f);
			}
			if (tITEM_INFO->iLevel < 113)
			{
				return (int)(2.00f + (6.00f + (float)(tITEM_INFO->iLevel - 100) * 0.20f) * 0.10f);
			}
			if (tITEM_INFO->iLevel < 146)
			{
				return (int)(2.00f + (8.00f + (float)(tITEM_INFO->iLevel - 113) * 0.50f) * 0.10f);
			}
			break;
		case  9:
			if (tITEM_INFO->iLevel < 100)
			{
				return (int)(6.36f + (0.00f + (float)(tITEM_INFO->iLevel - 45) * 0.10f) * 0.32f);
			}
			if (tITEM_INFO->iLevel < 113)
			{
				return (int)(6.36f + (6.00f + (float)(tITEM_INFO->iLevel - 100) * 0.20f) * 0.32f);
			}
			if (tITEM_INFO->iLevel < 146)
			{
				return (int)(6.36f + (8.00f + (float)(tITEM_INFO->iLevel - 113) * 0.50f) * 0.32f);
			}
			break;
		case 10:
			if (tITEM_INFO->iLevel < 100)
			{
				return (int)(1.82f + (0.00f + (float)(tITEM_INFO->iLevel - 45) * 0.10f) * 0.09f);
			}
			if (tITEM_INFO->iLevel < 113)
			{
				return (int)(1.82f + (6.00f + (float)(tITEM_INFO->iLevel - 100) * 0.20f) * 0.09f);
			}
			if (tITEM_INFO->iLevel < 146)
			{
				return (int)(1.82f + (8.00f + (float)(tITEM_INFO->iLevel - 113) * 0.50f) * 0.09f);
			}
			break;
		case 12:
			if (tITEM_INFO->iLevel < 100)
			{
				return (int)(0.91f + (0.00f + (float)(tITEM_INFO->iLevel - 45) * 0.10f) * 0.05f);
			}
			if (tITEM_INFO->iLevel < 113)
			{
				return (int)(0.91f + (6.00f + (float)(tITEM_INFO->iLevel - 100) * 0.20f) * 0.05f);
			}
			if (tITEM_INFO->iLevel < 146)
			{
				return (int)(0.91f + (8.00f + (float)(tITEM_INFO->iLevel - 113) * 0.50f) * 0.05f);
			}
			break;
		}
		break;
	case 3:
		switch (tITEM_INFO->iSort)
		{
		case 10:
			if (tITEM_INFO->iLevel < 100)
			{
				return (int)(13.36f + (0.00f + (float)(tITEM_INFO->iLevel - 45) * 0.10f) * 0.67f);
			}
			if (tITEM_INFO->iLevel < 113)
			{
				return (int)(13.36f + (6.00f + (float)(tITEM_INFO->iLevel - 100) * 0.20f) * 0.67f);
			}
			if (tITEM_INFO->iLevel < 146)
			{
				return (int)(13.36f + (8.00f + (float)(tITEM_INFO->iLevel - 113) * 0.50f) * 0.67f);
			}
			break;
		case 13:
		case 14:
		case 15:
		case 16:
		case 17:
		case 18:
		case 19:
		case 20:
		case 21:
			if (tITEM_INFO->iLevel < 100)
			{
				return (int)(5.73f + (0.00f + (float)(tITEM_INFO->iLevel - 45) * 0.10f) * 0.29f);
			}
			if (tITEM_INFO->iLevel < 113)
			{
				return (int)(5.73f + (6.00f + (float)(tITEM_INFO->iLevel - 100) * 0.20f) * 0.29f);
			}
			if (tITEM_INFO->iLevel < 146)
			{
				return (int)(5.73f + (8.00f + (float)(tITEM_INFO->iLevel - 113) * 0.50f) * 0.29f);
			}
			break;
		}
		break;
	case 4:
		switch (tITEM_INFO->iSort)
		{
		case  9:
			if (tITEM_INFO->iLevel < 100)
			{
				return (int)(0.95f + (0.00f + (float)(tITEM_INFO->iLevel - 45) * 0.10f) * 0.05f);
			}
			if (tITEM_INFO->iLevel < 113)
			{
				return (int)(0.95f + (6.00f + (float)(tITEM_INFO->iLevel - 100) * 0.20f) * 0.05f);
			}
			if (tITEM_INFO->iLevel < 146)
			{
				return (int)(0.95f + (8.00f + (float)(tITEM_INFO->iLevel - 113) * 0.50f) * 0.05f);
			}
			break;
		case 12:
			if (tITEM_INFO->iLevel < 100)
			{
				return (int)(2.23f + (0.00f + (float)(tITEM_INFO->iLevel - 45) * 0.10f) * 0.11f);
			}
			if (tITEM_INFO->iLevel < 113)
			{
				return (int)(2.23f + (6.00f + (float)(tITEM_INFO->iLevel - 100) * 0.20f) * 0.11f);
			}
			if (tITEM_INFO->iLevel < 146)
			{
				return (int)(2.23f + (8.00f + (float)(tITEM_INFO->iLevel - 113) * 0.50f) * 0.11f);
			}
			break;
		}
		break;
	case 5:
		switch (tITEM_INFO->iSort)
		{
		case 11:
			if (tITEM_INFO->iLevel < 100)
			{
				return (int)(2.00f + (0.00f + (float)(tITEM_INFO->iLevel - 45) * 0.10f) * 0.26f);
			}
			if (tITEM_INFO->iLevel < 113)
			{
				return (int)(2.00f + (6.00f + (float)(tITEM_INFO->iLevel - 100) * 0.20f) * 0.26f);
			}
			if (tITEM_INFO->iLevel < 146)
			{
				return (int)(2.00f + (8.00f + (float)(tITEM_INFO->iLevel - 113) * 0.50f) * 0.26f);
			}
			break;
		}
		break;
	case 6:
		switch (tITEM_INFO->iSort)
		{
		case  7:
			if (tITEM_INFO->iLevel < 100)
			{
				return (int)(1.00f + (0.00f + (float)(tITEM_INFO->iLevel - 45) * 0.10f) * 0.13f);
			}
			if (tITEM_INFO->iLevel < 113)
			{
				return (int)(1.00f + (6.00f + (float)(tITEM_INFO->iLevel - 100) * 0.20f) * 0.13f);
			}
			if (tITEM_INFO->iLevel < 146)
			{
				return (int)(1.00f + (8.00f + (float)(tITEM_INFO->iLevel - 113) * 0.50f) * 0.13f);
			}
			break;
		}
		break;
	}
	return 0;
}
int UTIL::ReturnUpgradeValueWithLevelLimit(int tLevel, int tUpgradeValue)
{
	(void)tLevel;
	return tUpgradeValue;
}
int UTIL::ReturnISValueWithLevelLimit(int a1, int a2)
{
	return a2;
}
int UTIL::ReturnIUValueWithLevelLimit(int a1, int a2)
{
	return a2;
}

int UTIL::GetSocketNum(int a1)
{
	char v2[4];

	CopyMemory(v2, &a1, 4);
	return v2[1];
}

int UTIL::GetSocketInfo(int tType, int tSock1, int tSock2, int tSock3)
{
	int v5;
	int i;
	int a2[5][2] = { {0} };
	int val;
	int tSocketNum;

	int tSock[3] = { tSock1, tSock2, tSock3 };
	SOCKET_GEM_V2 sg;
	CopyMemory(&sg, tSock, sizeof(sg));

	val = 0;
	tSocketNum = sg.num;
	if (!tSocketNum)
		return 0;
	a2[0][0] = sg.t1;
	a2[0][1] = sg.g1;
	a2[1][0] = sg.t2;
	a2[1][1] = sg.g2;
	a2[2][0] = sg.t3;
	a2[2][1] = sg.g3;
	a2[3][0] = sg.t4;
	a2[3][1] = sg.g4;
	a2[4][0] = sg.t5;
	a2[4][1] = sg.g5;
	for (i = 0; i < tSocketNum; i++)
	{
		if (a2[i][0])
		{
			v5 = GetSocketType(tType, a2[i][0], a2[i][1]);
			val += v5;
		}
	}
	return val;
}
int UTIL::GetSocketType(int a1, int a2, int a3)
{
	int result = 0;
	int v4;
	SOCKET_INFO* v5;

	v4 = 0;
	switch (a1)
	{
	case 1:
		if (a2 == 1)
		{
			if (a3 == 1 || a3 == 6 || a3 == 11)
				v4 = 1;
			break;
		}
		if (a2 == 2 || a2 == 3 || a2 == 4 || a2 == 5 || a2 == 6 || a2 == 7 || a2 == 8)
		{
			v4 = 1;
			break;
		}
		return 0;
	case 2:
		switch (a2)
		{
		case 1:
			if (a3 == 2 || a3 == 7 || a3 == 12)
				v4 = 1;
			break;
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
			v4 = 1;
			break;
		case 2:
			v4 = 2;
			break;
		default:
			return 0;
		}
		break;
	case 3:
		switch (a2)
		{
		case 1:
			if (a3 == 3 || a3 == 8 || a3 == 13)
				v4 = 1;
			break;
		case 15:
		case 16:
		case 17:
		case 18:
		case 19:
			v4 = 1;
			break;
		case 3:
		case 9:
			v4 = 2;
			break;
		default:
			return 0;
		}
		break;
	case 4:
		switch (a2)
		{
		case 1:
			if (a3 == 3 || a3 == 8 || a3 == 13)
				v4 = 2;
			break;
		case 20:
		case 21:
		case 22:
		case 23:
			v4 = 1;
			break;
		case 4:
		case 10:
		case 15:
			v4 = 2;
			break;
		default:
			return 0;
		}
		break;
	case 5:
		switch (a2)
		{
		case 1:
			if (a3 == 5 || a3 == 10 || a3 == 15)
				v4 = 1;
			break;
		case 24:
		case 25:
		case 26:
			v4 = 1;
			break;
		case 5:
		case 11:
		case 16:
		case 20:
			v4 = 2;
			break;
		default:
			return 0;
		}
		break;
	case 6:
		switch (a2)
		{
		case 1:
			if (a3 == 5 || a3 == 10 || a3 == 15)
				v4 = 2;
			break;
		case 27:
		case 28:
			v4 = 1;
			break;
		case 6:
		case 12:
		case 17:
		case 21:
		case 24:
			v4 = 2;
			break;
		default:
			return 0;
		}
		break;
	case 7:
		switch (a2)
		{
		case 1:
			if (a3 == 4 || a3 == 9 || a3 == 14)
				v4 = 1;
			break;
		case 29:
			v4 = 1;
			break;
		case 7:
		case 13:
		case 18:
		case 22:
		case 25:
		case 27:
			v4 = 2;
			break;
		default:
			return 0;
		}
		break;
	case 8:
		if (a2 == 1)
		{
			if (a3 == 4 || a3 == 9 || a3 == 14)
				v4 = 2;
			break;
		}
		if (a2 == 8 || a2 == 14 || a2 == 19 || a2 == 23 || a2 == 26 || a2 == 28 || a2 == 29)
		{
			v4 = 2;
			break;
		}
		return 0;
	case 11:
		if (a2 == 1)
		{
			if (a3 == 16 || a3 == 25)
				v4 = 1;
			break;
		}
		if (a2 == 30)
		{
			v4 = 1;
			break;
		}
		return 0;
	case 12:
		if (a2 == 1)
		{
			if (a3 == 17 || a3 == 26)
				v4 = 1;
			break;
		}
		if (a2 == 31)
		{
			v4 = 1;
			break;
		}
		return 0;
	case 13:
		if (a2 == 1)
		{
			if (a3 == 18 || a3 == 27)
				v4 = 1;
			break;
		}
		if (a2 == 32)
		{
			v4 = 1;
			break;
		}
		return 0;
	case 14:
		if (a2 == 1)
		{
			if (a3 == 19 || a3 == 28)
				v4 = 1;
			break;
		}
		if (a2 == 33)
		{
			v4 = 1;
			break;
		}
		return 0;
	case 15:
		if (a2 == 1)
		{
			if (a3 == 20 || a3 == 29)
				v4 = 1;
			break;
		}
		if (a2 == 34)
		{
			v4 = 1;
			break;
		}
		return 0;
	case 16:
		if (a2 == 1)
		{
			if (a3 == 21 || a3 == 30)
				v4 = 1;
			break;
		}
		if (a2 == 35)
		{
			v4 = 1;
			break;
		}
		return 0;
	case 17:
		if (a2 == 1)
		{
			if (a3 == 22 || a3 == 31)
				v4 = 1;
			break;
		}
		if (a2 == 36)
		{
			v4 = 1;
			break;
		}
		return 0;
	case 18:
		if (a2 == 1)
		{
			if (a3 == 23 || a3 == 32)
				v4 = 1;
			break;
		}
		if (a2 == 37)
		{
			v4 = 1;
			break;
		}
		return 0;
	case 19:
		if (a2 == 1)
		{
			if (a3 == 24 || a3 == 33)
				v4 = 1;
			break;
		}
		if (a2 == 38)
		{
			v4 = 1;
			break;
		}
		return 0;
	}
	v5 = mGSOCKET->Search(a2, a3);
	if ( v5 ) // && a2 )
	{
		if (v4 == 1)
		{
			result = v5->mValue03;
		}
		else if (v4 == 2)
		{
			result = v5->mValue04;
		}
	}
	return result;
}

char* UTIL::ReturnRankName(int a1)
{
	if (a1 < 100)
		return aEmptyChar;
	if (a1 < 300)
		return mMESSAGE->Return(2077);
	if (a1 < 600)
		return mMESSAGE->Return(2078);
	if (a1 < 1000)
		return mMESSAGE->Return(2079);
	if (a1 < 1500)
		return mMESSAGE->Return(2080);
	if (a1 < 2100)
		return mMESSAGE->Return(2081);
	if (a1 < 3000)
		return mMESSAGE->Return(2082);
	if (a1 == 3000)
		return mMESSAGE->Return(2083);
	return aEmptyChar;
}

BOOL UTIL::CheckFishingZoneForLocation(float tLocation[3])
{
	float tPostYCoord;
	float y;

	tPostYCoord = tLocation[1] + 20.0f;
	return mGDATA->mZONE.mRANGE3.GetYCoord( tLocation[0], tLocation[2], &y, 1, tPostYCoord, 0, 1);
}

void UTIL::GetAnimalExpActivity(int tActivityAndExp, int* tActivity, int* tExp)
{
	if (tActivityAndExp >= 0)
	{
		*tActivity = tActivityAndExp / 1000000;
		*tExp = tActivityAndExp % 1000000;
		if (*tActivity > 100)
			*tActivity = 0;
		if (*tExp > 100000)
			*tExp = 0;
	}
	else
	{
		*tActivity = 0;
		*tExp = 0;
	}
}

void UTIL::SetAnimalExpActivity(int tActivity, int tExp, int* tResult)
{
	if ( tActivity >= 0 && tActivity <= 100 && tExp >= 0 && tExp <= 100000 )
		*tResult = tExp + 1000000 * tActivity;
	else
		*tResult = 0;
}

void UTIL::GetAnimalPower(int tAnimalPower, BYTE* a2, BYTE* a3, BYTE* a4, BYTE* a5, BYTE* a6, BYTE* a7, BYTE* a8, BYTE* a9)
{
	int v9[8] = {0};
	int i;

	v9[0] = 0;
	v9[1] = 0;
	v9[2] = 0;
	v9[3] = 0;
	v9[4] = 0;
	v9[5] = 0;
	v9[6] = 0;
	v9[7] = 0;
	for (i = 0; i < 8; ++i)
	{
		v9[i] = tAnimalPower % 10;
		tAnimalPower /= 10;
	}
	*a9 = v9[0];
	*a8 = v9[1];
	*a7 = v9[2];
	*a6 = v9[3];
	*a5 = v9[4];
	*a4 = v9[5];
	*a3 = v9[6];
	*a2 = v9[7];
}

BOOL UTIL::SetAnimalPower(int tAnimalIndex, int tSort, int tValue)
{
	switch (tSort)
	{
	case 1:
		if (tValue > 130)
			return 0;
		mMYINFO->mUseAvatar.aAnimalExpActivity[tAnimalIndex] += 1000000 * tValue;
		break;
	case 2:
		mMYINFO->mUseAvatar.aAnimalExpActivity[tAnimalIndex] += 1000 * tValue;
		break;
	case 3:
		mMYINFO->mUseAvatar.aAnimalExpActivity[tAnimalIndex] = tValue + 1000 * (mMYINFO->mUseAvatar.aAnimalExpActivity[tAnimalIndex] / 1000);
		break;
	}
	return 1;
}

float UTIL::ReturnNewAnimalAbsorbBuff(int a1, int a2)
{
	float result;

	switch (a1)
	{
	case 1:
		if (a2 < 2266 || a2 > 2275)
		{
			if (a2 < 2422 || a2 > 2431)
				result = 0.0f;
			else
				result = (float)(a2 - 2411);
		}
		else
		{
			result = (float)(a2 - 2255);
		}
		break;
	case 2:
		if (a2 < 2276 || a2 > 2285)
		{
			if (a2 < 2432 || a2 > 2441)
				result = 0.0f;
			else
				result = (float)(a2 - 2421);
		}
		else
		{
			result = (float)(a2 - 2265);
		}
		break;
	case 3:
		if (a2 == 2316)
			result = 15.0f;
		else
			result = 0.0f;
		break;
	case 4:
		if (a2 == 2317)
			result = 15.0f;
		else
			result = 0.0f;
		break;
	case 5:
		if (a2 < 1917 || a2 > 1926)
		{
			if (a2 < 1927 || a2 > 1936)
				result = 0.0f;
			else
				result = (float)(a2 - 1916);
		}
		else
		{
			result = (float)(a2 - 1906);
		}
		break;
	default:
		result = 0.0f;
		break;
	}
	return result;
}

float UTIL::ReturnNewPower(int a1, int a2, int a3)
{
	float result;
	int v4;
	int v5;
	int v6;
	int v7;
	int v8;
	int v9;

	switch (a1)
	{
	case 1:
		v7 = a3 / 1000000 % 10;
		v4 = a3 / 1000000 - v7;
		switch (a2)
		{
		case 10:
			if (v4 != 10)
				goto LABEL_48;
			result = (float)(v7 + 11);
			break;
		case 20:
			if (v4 != 20)
				goto LABEL_48;
			result = (float)(v7 + 11);
			break;
		case 70:
			if (v4 != 70)
				goto LABEL_48;
			result = (float)(v7 + 11);
			break;
		case 80:
			if (v4 != 80)
				goto LABEL_48;
			result = (float)(v7 + 11);
			break;
		default:
			result = 0.0f;
			break;
		}
		break;
	case 2:
		v8 = a3 % 1000000 / 1000 % 10;
		v5 = a3 % 1000000 / 1000 - v8;
		if (a2 == 30)
		{
			if (v5 == 30)
				return (float)(v8 + 11);
		}
		else
		{
			if (a2 != 130)
				return 0.0f;
			if (v5 == 130)
				return (float)(v8 + 11);
		}
	LABEL_48:
		result = 0.0f;
		break;
	case 3:
		v9 = a3 % 1000 % 10;
		v6 = a3 % 1000 - v9;
		switch (a2)
		{
		case 10:
			if (v6 != 10)
				goto LABEL_48;
			result = (float)(30 * (v9 + 1));
			break;
		case 20:
			if (v6 != 20)
				goto LABEL_48;
			result = (float)(20 * (v9 + 1));
			break;
		case 30:
			if (v6 != 30)
				goto LABEL_48;
			result = (float)(100 * (v9 + 1));
			break;
		case 40:
			if (v6 != 40)
				goto LABEL_48;
			result = (float)(200 * (v9 + 1));
			break;
		case 50:
			if (v6 != 50)
				goto LABEL_48;
			result = (float)(200 * (v9 + 1));
			break;
		case 60:
			if (v6 != 60)
				goto LABEL_48;
			result = (float)(100 * (v9 + 1));
			break;
		default:
			result = 0.0f;
			break;
		}
		break;
	default:
		result = 0.0f;
		break;
	}
	return result;
}

int UTIL::ReturnAnimalSort(int iIndex)
{
	ITEM_INFO* v2;

	v2 = mITEM->Search(iIndex);
	if (!v2)
		return 0;
	if (v2->iSort == 30)
		return 30;
	return 3;
}

int UTIL::ReturnAnimalAbsorbBuff(int a1)
{
	int result; // eax

	if (a1 <= 1303)
	{
		if (a1 < 1301)
		{
			if (a1 == 559)
				return 20;
			if (a1 <= 813 || a1 > 821)
				return 0;
			return 10;
		}
		return 30;
	}
	if (a1 > 1936)
	{
		if (a1 <= 7011)
		{
			if (a1 != 7011)
			{
				switch (a1)
				{
				case 2266:
				case 2267:
				case 2268:
				case 2269:
				case 2270:
				case 2271:
				case 2272:
				case 2273:
				case 2274:
				case 2275:
				case 2276:
				case 2277:
				case 2278:
				case 2279:
				case 2280:
				case 2281:
				case 2282:
				case 2283:
				case 2284:
				case 2285:
				case 2316:
				case 2317:
				case 2422:
				case 2423:
				case 2424:
				case 2425:
				case 2426:
				case 2427:
				case 2428:
				case 2429:
				case 2430:
				case 2431:
				case 2432:
				case 2433:
				case 2434:
				case 2435:
				case 2436:
				case 2437:
				case 2438:
				case 2439:
				case 2440:
				case 2441:
					return 10;
				default:
					return 0;
				}
			}
			return 30;
		}
		switch (a1)
		{
		case 17044:
		case 17045:
		case 17046:
		case 17047:
		case 17048:
		case 17049:
		case 17050:
		case 17051:
			return 20;
		case 17058:
			return 10;
		case 17059:
		case 17060:
		case 17061:
			result = 15;
			break;
		default:
			return 0;
		}
	}
	else
	{
		if (a1 >= 1917)
			return 10;
		switch (a1)
		{
		case 1304:
		case 1305:
		case 1306:
		case 1314:
		case 1318:
		case 1321:
		case 1324:
		case 1327:
			return 20;
		case 1307:
		case 1308:
		case 1309:
		case 1315:
		case 1319:
		case 1322:
		case 1325:
		case 1328:
			return 10;
		case 1313:
		case 1317:
		case 1320:
		case 1323:
		case 1326:
			return 30;
		case 1329:
		case 1330:
		case 1331:
			result = 15;
			break;
		default:
			return 0;
		}
	}
	return result;
}

float UTIL::ReturnRageBuffRate(int a1)
{
	float result;

	switch (a1)
	{
	case 1:
		result = 1.05f;
		break;
	case 2:
		result = 1.07f;
		break;
	case 3:
		result = 1.09f;
		break;
	case 4:
		result = 1.11f;
		break;
	case 5:
		result = 1.14f;
		break;
	case 6:
		result = 1.17f;
		break;
	case 7:
		result = 1.20f;
		break;
	case 8:
		result = 1.25f;
		break;
	case 9:
		result = 1.3f;
		break;
	case 10:
		result = 1.4f;
		break;
	default:
		result = 1.0f;
		break;
	}
	return result;
}

int UTIL::ReturnChugSoungWarObject(int a1, int a2)
{
	int result;

	switch (a1)
	{
	case 1:
		switch (a2)
		{
		case 1:
			result = 267;
			break;
		case 2:
			result = 226;
			break;
		case 3:
			result = 268;
			break;
		case 4:
			result = 227;
			break;
		case 5:
			result = 269;
			break;
		case 6:
			result = 228;
			break;
		case 7:
			result = 270;
			break;
		case 8:
			result = 229;
			break;
		default:
			result = -1;
			break;
		}
		break;
	case 2:
		switch (a2)
		{
		case 1:
			result = 271;
			break;
		case 2:
			result = 230;
			break;
		case 3:
			result = 272;
			break;
		case 4:
			result = 231;
			break;
		case 5:
			result = 273;
			break;
		case 6:
			result = 232;
			break;
		case 7:
			result = 274;
			break;
		case 8:
			result = 233;
			break;
		default:
			result = -1;
			break;
		}
		break;
	case 3:
		switch (a2)
		{
		case 1:
			result = 275;
			break;
		case 2:
			result = 234;
			break;
		case 3:
			result = 276;
			break;
		case 4:
			result = 235;
			break;
		case 5:
			result = 277;
			break;
		case 6:
			result = 236;
			break;
		case 7:
			result = 278;
			break;
		case 8:
			result = 237;
			break;
		default:
			result = -1;
			break;
		}
		break;
	default:
		result = -1;
		break;
	}
	return result;
}

void UTIL::ReturnChugSoungWarCastleInfo(int a1, float tLocation[3])
{
	float v2[12][3] = { {0} };

	v2[0][0] = -1276.0f;
	v2[0][1] = -5.0f;
	v2[0][2] = 1826.0f;
	v2[1][0] = -8086.0f;
	v2[1][1] = 0.0f;
	v2[1][2] = 6225.0f;
	v2[2][0] = 3770.0f;
	v2[2][1] = 95.0f;
	v2[2][2] = 3173.0f;
	v2[3][0] = -1879.0f;
	v2[3][1] = 2.0f;
	v2[3][2] = -1105.0f;
	v2[4][0] = 7326.0f;
	v2[4][1] = 40.0f;
	v2[4][2] = 4224.0f;
	v2[5][0] = -3703.0f;
	v2[5][1] = -593.0f;
	v2[5][2] = 6223.0f;
	v2[6][0] = -1306.0f;
	v2[6][1] = -2.0f;
	v2[6][2] = -380.0f;
	v2[7][0] = -7897.0f;
	v2[7][1] = 9.0f;
	v2[7][2] = 1899.0f;
	v2[8][0] = 6290.0f;
	v2[8][1] = 340.0f;
	v2[8][2] = 4775.0f;
	v2[9][0] = 4289.0f;
	v2[9][1] = 0.0f;
	v2[9][2] = 3645.0f;
	v2[10][0] = 32.0f;
	v2[10][1] = 0.0f;
	v2[10][2] = 2663.0f;
	v2[11][0] = -67.0f;
	v2[11][1] = -12.0f;
	v2[11][2] = 3046.0f;
	if (3 * a1 >= 0 && 3 * a1 <= 36)
	{
		tLocation[0] = v2[a1][0];
		tLocation[1] = v2[a1][1];
		tLocation[2] = v2[a1][2];
	}
}

BOOL UTIL::FindEmptyInvenForItem(ITEM_INFO* pItem, int* iPage, int* iIndex)
{
	int n;
	int m;
	int k;
	int j;
	int i;
	int iRange;
	BOOL bResult;
	BOOL bInvenSlots[64];
	int iOccupyRange;
	int iMaxPage;

	iMaxPage = 1;
	iRange = 8;
	iOccupyRange = 1;
	if (mMYINFO->mUseAvatar.aInventoryDate >= 1)
		iMaxPage = MAX_INVENTORY_PAGE_NUM;
	if (pItem->iSort != 2 && pItem->iSort != 7 && pItem->iSort != 11)
	{
		iRange = 7;
		iOccupyRange = 2;
	}
	for (i = 0; i < iMaxPage; ++i)
	{
		SetInvenSlotHumanReadable(i, bInvenSlots);
		for (j = 0; j < iRange; ++j)
		{
			for (k = 0; k < iRange; ++k)
			{
				if (!bInvenSlots[8 * j + k])
				{
					bResult = 1;
					for (m = 0; m < iOccupyRange; ++m)
					{
						for (n = 0; n < iOccupyRange; ++n)
						{
							if (bInvenSlots[8 * j + 8 * m + n + k])
							{
								bResult = 0;
								break;
							}
						}
						if (!bResult)
							break;
					}
					if (bResult == 1)
					{
						*iPage = i;
						*iIndex = k + 8 * j;
						return 1;
					}
				}
			}
		}
	}
	return 0;
}

int UTIL::SetInvenSlotHumanReadable(int iPage, BOOL* bInvenSlots)
{
	int iX;
	int iY;
	ITEM_INFO* pItem;
	int k;
	int j;
	int i;

	for (i = 0; i < MAX_INVENTORY_SLOT_NUM; ++i)
		bInvenSlots[i] = 0;
	for (j = 0; j < 8; ++j)
	{
		for (k = 0; k < 8; ++k)
		{
			if (mMYINFO->mUseAvatar.aInventory[iPage][8 * j][6 * k] > 0)
			{
				pItem = mITEM->Search(mMYINFO->mUseAvatar.aInventory[iPage][8 * j][6 * k]);
				if (pItem)
				{
					iX = mMYINFO->mUseAvatar.aInventory[iPage][8 * j][6 * k + 1];
					iY = mMYINFO->mUseAvatar.aInventory[iPage][8 * j][6 * k + 2];
					bInvenSlots[8 * iY + iX] = 1;
					if (pItem->iSort != 2 && pItem->iSort != 7 && pItem->iSort != 11)
					{
						if (iX < 7)
							bInvenSlots[8 * iY + 1 + iX] = 1;
						if (iY < 7)
						{
							bInvenSlots[8 * iY + 8 + iX] = 1;
							if (iX < 7)
								bInvenSlots[8 * iY + 9 + iX] = 1;
						}
					}
				}
			}
		}
	}
	return 1;
}

int UTIL::GetEmptyInvenSlotIndex(int tPage)
{
	int i;
	for (i = 0; i < MAX_INVENTORY_SLOT_NUM; i++)
	{
		if (mMYINFO->mUseAvatar.aInventory[tPage][i][0] < 1)
			return i;
	}
	return -1;
}

BOOL UTIL::FindEmptyStoreSlot(int* tPage, int* tIndex)
{
	int i;
	int j;
	int v5;

	v5 = 1;
	if (mMYINFO->mUseAvatar.aStoreDate > 0)
		v5 = MAX_STORE_ITEM_PAGE_NUM;
	for (i = 0; i < v5; ++i)
	{
		for (j = 0; j < MAX_STORE_ITEM_SLOT_NUM; ++j)
		{
			if (!mMYINFO->mUseAvatar.aStoreItem[i][j][0])
			{
				*tPage = i;
				*tIndex = j;
				return 1;
			}
		}
	}
	return 0;
}

BOOL UTIL::FindEmptySaveSlot(int* tIndex)
{
	int i; // [esp+4h] [ebp-4h]

	for (i = 0; i < MAX_SAVE_ITEM_SLOT_NUM; ++i)
	{
		if (!mMYINFO->mUseAvatar.uSaveItem[i][0])
		{
			*tIndex = i;
			return 1;
		}
	}
	return 0;
}

BOOL UTIL::FindEmptyHotKeySlot(int* tPage, int* tIndex)
{
	int i; // [esp+4h] [ebp-8h]
	int j; // [esp+8h] [ebp-4h]

	for (i = 0; i < MAX_HOT_KEY_PAGE; ++i)
	{
		for (j = 0; j < MAX_HOT_KEY_NUM; ++j)
		{
			if (!mMYINFO->mUseAvatar.aHotKey[i][j][0])
			{
				*tPage = i;
				*tIndex = j;
				return 1;
			}
		}
	}
	return 0;
}

int UTIL::GetRButtonEmptySlotIndex(int a1)
{
	int i;
	if (!mNPCUI->mActive)
		return -1;
	for (i = 0; i < a1; ++i)
	{
		if (mNPCUI->nPage[i] == -1)
			return i;
	}
	return -1;
}

#define MY_HP
int UTIL::ReturnSetItemIUValue_LifeUp(ITEM_INFO** a1, AVATAR_INFO* a2)
{
	int v3;
	int i;
	int v5;
	int v6;
	int v7;

	v6 = 0;
	v5 = 0;
	v7 = 0;
	for (i = 0; i < 8; i++)
	{
		if (i != 1 && i != 6 && a1[i] && a1[i]->iMartialLevelLimit == 12 && ReturnItemSort2(a1[i]) != 1 && ReturnItemSort2(a1[i]) != 4)
		{
			v3 = ReturnIUValue(a2->aEquip[i][2]);
			if (v3 >= 6)
				++v5;
			if (v3 >= 12)
				++v7;
		}
	}
#ifndef MY_HP
	if (v5 >= 6)
		v6 = 5000;
	if (v7 >= 6)
		v6 += 15000;
#else	
	if (v5 >= 4)
		v6 = 5000;
	if (v7 >= 4)
		v6 += 15000;
#endif
	return v6;
}

int UTIL::ReturnSetItemIUValue_DefensePower(int a1, int a2, int a3)
{
	int result;

	switch (a1)
	{
	case 1:
		switch (a2)
		{
		case 1:
			result = 40;
			break;
		case 2:
			result = 80;
			break;
		case 3:
			result = 120;
			break;
		case 4:
			result = 160;
			break;
		case 5:
			result = 200;
			break;
		case 6:
			result = 240;
			break;
		case 7:
			result = 280;
			break;
		case 8:
			result = 320;
			break;
		case 9:
			result = 360;
			break;
		case 10:
			result = 400;
			break;
		case 11:
			result = 440;
			break;
		case 12:
			result = 520;
			break;
		default:
			result = 0;
			break;
		}
		break;
	case 2:
		switch (a2)
		{
		case 1:
			result = 300;
			break;
		case 2:
			result = 600;
			break;
		case 3:
			result = 900;
			break;
		case 4:
			result = 1200;
			break;
		case 5:
			result = 1500;
			break;
		case 6:
			result = 1800;
			break;
		case 7:
			result = 2100;
			break;
		case 8:
			result = 2400;
			break;
		case 9:
			result = 2700;
			break;
		case 10:
			result = 3000;
			break;
		case 11:
			result = 3300;
			break;
		case 12:
			result = 3600;
			break;
		default:
			result = 0;
			break;
		}
		break;
	case 3:
		switch (a2)
		{
		case 1:
			result = 50;
			break;
		case 2:
			result = 100;
			break;
		case 3:
			result = 150;
			break;
		case 4:
			result = 200;
			break;
		case 5:
			result = 250;
			break;
		case 6:
			result = 300;
			break;
		case 7:
			result = 350;
			break;
		case 8:
			result = 400;
			break;
		case 9:
			result = 450;
			break;
		case 10:
			result = 500;
			break;
		case 11:
			result = 550;
			break;
		case 12:
			result = 600;
			break;
		default:
			result = 0;
			break;
		}
		break;
	case 5:
		switch (a2)
		{
		case 1:
			result = 30;
			break;
		case 2:
			result = 60;
			break;
		case 3:
			result = 90;
			break;
		case 4:
			result = 120;
			break;
		case 5:
			result = 150;
			break;
		case 6:
			result = 180;
			break;
		case 7:
			result = 210;
			break;
		case 8:
			result = 240;
			break;
		case 9:
			result = 270;
			break;
		case 10:
			result = 300;
			break;
		case 11:
			result = 330;
			break;
		case 12:
			result = 360;
			break;
		default:
			result = 0;
			break;
		}
		break;
	default:
		result = 0;
		break;
	}
	return result;
}

int UTIL::ReturnSetItemIUValue_AttackPower(int a1, int a2, int a3)
{
	int result; // eax

	if (a1 != 7)
		return 0;
	switch (a2)
	{
	case 1:
		result = 400;
		break;
	case 2:
		result = 800;
		break;
	case 3:
		result = 1200;
		break;
	case 4:
		result = 1600;
		break;
	case 5:
		result = 2000;
		break;
	case 6:
		result = 2400;
		break;
	case 7:
		result = 2800;
		break;
	case 8:
		result = 3200;
		break;
	case 9:
		result = 3600;
		break;
	case 10:
		result = 4000;
		break;
	case 11:
		result = 4400;
		break;
	case 12:
		result = 4800;
		break;
	default:
		result = 0;
		break;
	}
	return result;
}

int UTIL::ReturnSetItemIUValue_AttackSuccess(int a1, int a2, int a3)
{
	int result; // eax

	if (a1 == 3)
	{
		switch (a2)
		{
		case 1:
			result = 200;
			break;
		case 2:
			result = 400;
			break;
		case 3:
			result = 600;
			break;
		case 4:
			result = 800;
			break;
		case 5:
			result = 1000;
			break;
		case 6:
			result = 1200;
			break;
		case 7:
			result = 1400;
			break;
		case 8:
			result = 1600;
			break;
		case 9:
			result = 1800;
			break;
		case 10:
			result = 2000;
			break;
		case 11:
			result = 2200;
			break;
		case 12:
			result = 2400;
			break;
		default:
			result = 0;
			break;
		}
	}
	else if (a1 == 7)
	{
		switch (a2)
		{
		case 1:
			result = 60;
			break;
		case 2:
			result = 120;
			break;
		case 3:
			result = 180;
			break;
		case 4:
			result = 240;
			break;
		case 5:
			result = 300;
			break;
		case 6:
			result = 360;
			break;
		case 7:
			result = 420;
			break;
		case 8:
			result = 480;
			break;
		case 9:
			result = 540;
			break;
		case 10:
			result = 600;
			break;
		case 11:
			result = 660;
			break;
		case 12:
			result = 720;
			break;
		default:
			result = 0;
			break;
		}
	}
	else
	{
		result = 0;
	}
	return result;
}

int UTIL::ReturnSetItemIUValue_AttackBlock(int a1, int a2, int a3)
{
	int result; // eax

	if (a1 == 2)
	{
		switch (a2)
		{
		case 1:
			result = 20;
			break;
		case 2:
			result = 40;
			break;
		case 3:
			result = 60;
			break;
		case 4:
			result = 80;
			break;
		case 5:
			result = 100;
			break;
		case 6:
			result = 120;
			break;
		case 7:
			result = 140;
			break;
		case 8:
			result = 160;
			break;
		case 9:
			result = 180;
			break;
		case 10:
			result = 200;
			break;
		case 11:
			result = 220;
			break;
		case 12:
			result = 240;
			break;
		default:
			result = 0;
			break;
		}
	}
	else if (a1 == 5)
	{
		switch (a2)
		{
		case 1:
			result = 80;
			break;
		case 2:
			result = 160;
			break;
		case 3:
			result = 240;
			break;
		case 4:
			result = 320;
			break;
		case 5:
			result = 400;
			break;
		case 6:
			result = 480;
			break;
		case 7:
			result = 560;
			break;
		case 8:
			result = 640;
			break;
		case 9:
			result = 720;
			break;
		case 10:
			result = 800;
			break;
		case 11:
			result = 880;
			break;
		case 12:
			result = 960;
			break;
		default:
			result = 0;
			break;
		}
	}
	else
	{
		result = 0;
	}
	return result;
}

int UTIL::ReturnSetItemIUValue_ElementAttackPower(int a1, int a2, int a3)
{
	int result; // eax

	if (a1 != 4)
		return 0;
	switch (a2)
	{
	case 1:
		result = 40;
		break;
	case 2:
		result = 80;
		break;
	case 3:
		result = 120;
		break;
	case 4:
		result = 160;
		break;
	case 5:
		result = 200;
		break;
	case 6:
		result = 240;
		break;
	case 7:
		result = 280;
		break;
	case 8:
		result = 320;
		break;
	case 9:
		result = 360;
		break;
	case 10:
		result = 400;
		break;
	case 11:
		result = 440;
		break;
	case 12:
		result = 480;
		break;
	default:
		result = 0;
		break;
	}
	return result;
}

int UTIL::ReturnSetItemIUValue_ElementDefensePower(int a1, int a2, int a3)
{
	int result; // eax

	if (a1)
		return 0;
	switch (a2)
	{
	case 1:
		result = 40;
		break;
	case 2:
		result = 80;
		break;
	case 3:
		result = 120;
		break;
	case 4:
		result = 160;
		break;
	case 5:
		result = 200;
		break;
	case 6:
		result = 240;
		break;
	case 7:
		result = 280;
		break;
	case 8:
		result = 320;
		break;
	case 9:
		result = 360;
		break;
	case 10:
		result = 400;
		break;
	case 11:
		result = 440;
		break;
	case 12:
		result = 480;
		break;
	default:
		result = 0;
		break;
	}
	return result;
}

int UTIL::ReturnBalanceZone(int tZoneNumber)
{
	switch (tZoneNumber)
	{
	case 19:
	case 20:
	case 21:
	case 34:
	case 49:
	case 120:
	case 154:
	case 175:
	case 176:
	case 177:
	case 190:
	case 191:
	case 192:
	case 193:
		return 1;
	default:
		return 0;
	}
}

int UTIL::ReturnBalanceLevel(int tLevel)
{
	if (tLevel <= 112)
		return 112;
	if (tLevel <= 145)
		return 145;
	if (tLevel > 156)
		return tLevel;
	return 156;
}

int UTIL::ReturnBalanceVit(int tLevel)
{
	if (tLevel <= 112)
		return 336;
	if (tLevel <= 145)
		return 842;
	if (tLevel > 156)
		return 1;
	return 1420;
}

int UTIL::ReturnBalanceStr(int tLevel)
{
	if (tLevel <= 112)
		return 351;
	if (tLevel <= 145)
		return 886;
	if (tLevel > 156)
		return 1;
	return 1411;
}

int UTIL::ReturnBalanceInt(int tLevel)
{
	return 1;
}

int UTIL::ReturnBalanceDex(int tLevel)
{
	return 1;
}

int UTIL::IsMixSkill(int tPage, int tIndex)
{
	//	CRET_ARG2_AUTO_MEMBER(int, UTIL, IsMixSkill, 0x0054AA70, int, tPage, int, tIndex);
	int i;

	if (tPage == 1 && mPLAY->mAVATAR_OBJECT[0].mDATA.unk_625 != 1)
		return 0;
	for (i = 0; i < 14; ++i)
	{
		if (mMYINFO->mUseAvatar.aMixSkill[tPage][i] == tIndex)
			return 1;
	}
	return 0;
}

BOOL UTIL::ReturnMixSkillState(int a1, int a2, int a3, int a4, int a5, int a6)
{
	//CRET_ARG6_AUTO_MEMBER(BOOL, UTIL, ReturnMixSkillState, 0x0054AAE0, int, a1, int, a2, int, a3, int, a4, int, a5, int, a6);
	BOOL result;
	int v7;
	int i;

	if (!IsMixSkill(a1, a2))
		return 0;

	BUFF_INFO* buff = &mMYINFO->mBuffInfo;

	if (a1)
	{
		if (a1 == 1)
		{
			switch (a2)
			{
			case 91388:
				if (buff->aBuff[9][0] <= 0 && buff->aBuff[29][0] <= 0 && buff->aBuff[30][0] <= 0 && buff->aBuff[31][0] <= 0 && buff->aBuff[32][0] <= 0 && buff->aBuff[33][0] <= 0 && buff->aBuff[34][0] <= 0)
					goto LABEL_48;
				result = 1;
				break;
			case 91389:
				result = 1;
				break;
			case 91390:
				result = 1;
				break;
			case 91391:
				result = 1;
				break;
			case 91392:
				if (buff->aBuff[12][0] <= 0)
					goto LABEL_48;
				result = 1;
				break;
			default:
				goto LABEL_48;
			}
		}
		else
		{
		LABEL_48:
			result = 0;
		}
	}
	else
	{
		switch (a2)
		{
		case 91383:
			switch (a3)
			{
			case 10:
			case 14:
			case 18:
			case 29:
			case 33:
			case 37:
			case 48:
			case 52:
			case 56:
				if (mMYINFO->mUseAvatar.aRageBuffState != 1)
					goto LABEL_48;
				result = 1;
				break;
			default:
				goto LABEL_48;
			}
			break;
		case 91384:
			switch (a3)
			{
			case 86:
			case 88:
			case 90:
			case 92:
			case 94:
			case 96:
			case 98:
			case 100:
			case 102:
				if (a4 != 5)
					goto LABEL_48;
				for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || !mPLAY->CheckPossibleMonsterTarget(mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aSort) || mPLAY->mMONSTER_OBJECT[i].mIndex != a5 || mPLAY->mMONSTER_OBJECT[i].mUniqueNumber != a6); ++i)
					;
				if (i == mPLAY->MAX_MONSTER_OBJECT)
					goto LABEL_48;
				v7 = mPLAY->mMONSTER_OBJECT[i].mDATA.mIndex;
				if (v7 < 601 || v7 > 605)
					goto LABEL_48;
				result = 1;
				break;
			default:
				goto LABEL_48;
			}
			break;
		case 91385:
			switch (a3)
			{
			case 122:
			case 124:
			case 126:
			case 128:
			case 130:
			case 132:
			case 134:
			case 136:
			case 138:
				result = 1;
				break;
			default:
				goto LABEL_48;
			}
			break;
		case 91386:
			if (a3 != 84)
				goto LABEL_48;
			result = 1;
			break;
		case 91387:
			if (a3 != 104)
				goto LABEL_48;
			result = 1;
			break;
		default:
			goto LABEL_48;
		}
	}
	return result;
}

BOOL UTIL::GetDrukValue(AVATAR_INFO* avt, int tDrunkIndex)
{
	return avt->aBottleTime > 0 && tDrunkIndex == avt->aBottle[avt->aBottleIndex];
}

int UTIL::ReturnIUMaterialRate(int iIndex)
{
	switch (iIndex)
	{
	case 2001:
		return 50;
	case 2002:
		return 80;
	case 2003:
		return 100;
	}
	return 0;
}

int UTIL::ReturnIUBonus(int a1)
{
	int result; // eax

	switch (a1)
	{
	case 0:
		result = 0;
		break;
	case 1:
		result = 3500;
		break;
	case 2:
		result = 4500;
		break;
	case 3:
		result = 5500;
		break;
	case 4:
		result = 6500;
		break;
	case 5:
		result = 7500;
		break;
	case 6:
		result = 8000;
		break;
	case 7:
		result = 8500;
		break;
	case 8:
		result = 9000;
		break;
	case 9:
		result = 9500;
		break;
	case 10:
		result = 10000;
		break;
	case 11:
		result = 10500;
		break;
	case 12:
		result = 11000;
		break;
	default:
		result = 0;
		break;
	}
	return result;
}

int UTIL::ReturnWeaponIUSet3Bonus(int a1)
{
	int result;

	switch (a1)
	{
	case 0:
		result = 0;
		break;
	case 1:
		result = 3500;
		break;
	case 2:
		result = 4500;
		break;
	case 3:
		result = 5500;
		break;
	case 4:
		result = 6500;
		break;
	case 5:
		result = 7500;
		break;
	case 6:
		result = 8000;
		break;
	case 7:
		result = 8500;
		break;
	case 8:
		result = 9000;
		break;
	case 9:
		result = 9500;
		break;
	case 10:
		result = 10000;
		break;
	case 11:
		result = 10500;
		break;
	case 12:
		result = 11000;
		break;
	default:
		result = 0;
		break;
	}
	return result;
}

float UTIL::ReturnCapeIUValue(int iIndex, int iValue, int iSort)
{
	float result; // st7
	float v4; // [esp+0h] [ebp-54h]
	float v5; // [esp+8h] [ebp-4Ch]
	float v6; // [esp+10h] [ebp-44h]
	float v7; // [esp+18h] [ebp-3Ch]
	float v8; // [esp+20h] [ebp-34h]
	float v9; // [esp+28h] [ebp-2Ch]
	float v10; // [esp+30h] [ebp-24h]
	float v11; // [esp+38h] [ebp-1Ch]
	ITEM_INFO* v12; // [esp+48h] [ebp-Ch]
	int v13; // [esp+4Ch] [ebp-8h]
	int v14; // [esp+50h] [ebp-4h]

	if (iIndex == -1 || !iIndex)
		return 0.0f;
	if (!iValue)
		return 0.0f;
	v12 = mITEM->Search(iIndex);
	if (!v12)
		return 0.0f;
	if (v12->iSort != 29)
		return 0.0f;
	v13 = ReturnIUValue(iValue);
	if (v13 < 10)
		return 0.0f;
	v14 = v13 % 10;
	if (v13 / 10 != iSort)
		return 0.0f;
	switch (iSort)
	{
	case 1:
		v11 = (float)(v14 + 1) * 50.0f;
		result = v11;
		break;
	case 2:
		v10 = (float)(v14 + 1) * 50.0f;
		result = v10;
		break;
	case 3:
		v9 = (float)(v14 + 1) * 200.0f;
		result = v9;
		break;
	case 4:
		v8 = (float)(v14 + 1) * 250.0f;
		result = v8;
		break;
	case 5:
		v7 = (float)(v14 + 1) * 100.0f;
		result = v7;
		break;
	case 6:
		v6 = (float)(v14 + 1) * 100.0f;
		result = v6;
		break;
	case 7:
		v5 = (float)(v14 + 1) * 0.5f;
		result = v5;
		break;
	case 8:
		v4 = (float)(v14 + 1) * 0.5f;
		result = v4;
		break;
	default:
		result = 0.0f;
		break;
	}
	return result;
}

int UTIL::CheckPossibleDestroyItem(int iIndex)
{
	#ifdef LNW33
	ITEM_INFO* item = mITEM->Search(iIndex);
	if (item == NULL || item->iType != IRARE || item->iCheckImprove != 2)
	{
		return FALSE;
	}
	return TRUE;
	#endif

	#ifndef LNW33
	if (iIndex >= 15001 && iIndex <= 15290)//Elite
		return 1;
	if (iIndex >= 35001 && iIndex <= 35290)//Elite
		return 1;
	if (iIndex >= 55001 && iIndex <= 55290)//Elite
		return 1;
	#endif

	if (iIndex <= 13306)
	{
		if (iIndex != 13306)
		{
			switch (iIndex)
			{
			case 13048:
			case 13057:
			case 13063:
			case 13072:
			case 13078:
			case 13087:
			case 13093:
			case 13102:
			case 13108:
			case 13117:
			case 13252:
			case 13279:
				break;
			default:
				return 0;
			}
		}
		return 1;
	}
	if (iIndex <= 33048)
	{
		if (iIndex != 33048)
		{
			switch (iIndex)
			{
			case 13333:
			case 13360:
			case 13479:
			case 13482:
			case 13491:
			case 13500:
			case 13509:
			case 13518:
			case 13521:
			case 13524:
			case 13527:
			case 13530:
			case 13533:
			case 13536:
			case 13539:
			case 13542:
			case 13545:
			case 13548:
			case 13551:
				break;
			default:
				return 0;
			}
		}
		return 1;
	}
	if (iIndex <= 33333)
	{
		if (iIndex != 33333)
		{
			switch (iIndex)
			{
			case 33057:
			case 33063:
			case 33072:
			case 33078:
			case 33087:
			case 33093:
			case 33102:
			case 33108:
			case 33117:
			case 33252:
			case 33279:
			case 33306:
				break;
			default:
				return 0;
			}
		}
		return 1;
	}
	if (iIndex <= 53048)
	{
		if (iIndex != 53048)
		{
			switch (iIndex)
			{
			case 33360:
			case 33479:
			case 33482:
			case 33491:
			case 33500:
			case 33509:
			case 33518:
			case 33521:
			case 33524:
			case 33527:
			case 33530:
			case 33533:
			case 33536:
			case 33539:
			case 33542:
			case 33545:
			case 33548:
			case 33551:
				break;
			default:
				return 0;
			}
		}
		return 1;
	}
	if (iIndex <= 53333)
	{
		if (iIndex != 53333)
		{
			switch (iIndex)
			{
			case 53057:
			case 53063:
			case 53072:
			case 53078:
			case 53087:
			case 53093:
			case 53102:
			case 53108:
			case 53117:
			case 53252:
			case 53279:
			case 53306:
				break;
			default:
				return 0;
			}
		}
		return 1;
	}
	if (iIndex <= 61012)
	{
		if (iIndex != 61012)
		{
			switch (iIndex)
			{
			case 53360:
			case 53479:
			case 53482:
			case 53491:
			case 53500:
			case 53509:
			case 53518:
			case 53521:
			case 53524:
			case 53527:
			case 53530:
			case 53533:
			case 53536:
			case 53539:
			case 53542:
			case 53545:
			case 53548:
			case 53551:
				break;
			default:
				return 0;
			}
		}
		return 1;
	}
	if (iIndex <= 71012)
	{
		if (iIndex != 71012)
		{
			switch (iIndex)
			{
			case 61015:
			case 61018:
			case 61021:
			case 61024:
			case 61084:
			case 61087:
			case 61090:
			case 61093:
			case 61096:
			case 61156:
			case 61159:
			case 61162:
			case 61165:
			case 61168:
			case 61228:
			case 61231:
			case 61234:
			case 61237:
			case 61240:
				break;
			default:
				return 0;
			}
		}
		return 1;
	}
	if (iIndex <= 81012)
	{
		if (iIndex != 81012)
		{
			switch (iIndex)
			{
			case 71015:
			case 71018:
			case 71021:
			case 71024:
			case 71084:
			case 71087:
			case 71090:
			case 71093:
			case 71096:
			case 71156:
			case 71159:
			case 71162:
			case 71165:
			case 71168:
			case 71228:
			case 71231:
			case 71234:
			case 71237:
			case 71240:
				break;
			default:
				return 0;
			}
		}
		return 1;
	}
	if (iIndex <= 84204)
	{
		if (iIndex != 84204)
		{
			switch (iIndex)
			{
			case 81015:
			case 81018:
			case 81021:
			case 81024:
			case 81084:
			case 81087:
			case 81090:
			case 81093:
			case 81096:
			case 81156:
			case 81159:
			case 81162:
			case 81165:
			case 81168:
			case 81228:
			case 81231:
			case 81234:
			case 81237:
			case 81240:
				return 1;
			default:
				return 0;
			}
		}
		return 1;
	}
	if (iIndex <= 85204)
	{
		if (iIndex != 85204)
		{
			switch (iIndex)
			{
			case 84207:
			case 84210:
			case 84213:
			case 84216:
			case 84228:
			case 84231:
			case 84234:
			case 84237:
			case 84240:
			case 84252:
			case 84255:
			case 84258:
			case 84261:
			case 84264:
			case 84276:
			case 84279:
			case 84282:
			case 84285:
			case 84288:
			case 84300:
			case 84303:
			case 84306:
			case 84309:
			case 84312:
			case 84324:
			case 84327:
			case 84330:
			case 84333:
			case 84336:
			case 84348:
			case 84351:
			case 84354:
			case 84357:
			case 84360:
			case 84372:
			case 84375:
			case 84378:
			case 84381:
			case 84384:
			case 84396:
			case 84399:
			case 84402:
			case 84405:
			case 84408:
			case 84420:
			case 84423:
			case 84426:
			case 84429:
			case 84432:
			case 84444:
			case 84447:
			case 84450:
			case 84453:
			case 84456:
				return 1;
			default:
				return 0;
			}
		}
		return 1;
	}
	if (iIndex <= 86204)
	{
		if (iIndex != 86204)
		{
			switch (iIndex)
			{
			case 85207:
			case 85210:
			case 85213:
			case 85216:
			case 85228:
			case 85231:
			case 85234:
			case 85237:
			case 85240:
			case 85252:
			case 85255:
			case 85258:
			case 85261:
			case 85264:
			case 85276:
			case 85279:
			case 85282:
			case 85285:
			case 85288:
			case 85300:
			case 85303:
			case 85306:
			case 85309:
			case 85312:
			case 85324:
			case 85327:
			case 85330:
			case 85333:
			case 85336:
			case 85348:
			case 85351:
			case 85354:
			case 85357:
			case 85360:
			case 85372:
			case 85375:
			case 85378:
			case 85381:
			case 85384:
			case 85396:
			case 85399:
			case 85402:
			case 85405:
			case 85408:
			case 85420:
			case 85423:
			case 85426:
			case 85429:
			case 85432:
			case 85444:
			case 85447:
			case 85450:
			case 85453:
			case 85456:
				return 1;
			default:
				return 0;
			}
		}
		return 1;
	}
	if (iIndex <= 86818)
	{
		if (iIndex < 86762)
		{
			switch (iIndex)
			{
			case 86207:
			case 86210:
			case 86213:
			case 86216:
			case 86228:
			case 86231:
			case 86234:
			case 86237:
			case 86240:
			case 86252:
			case 86255:
			case 86258:
			case 86261:
			case 86264:
			case 86276:
			case 86279:
			case 86282:
			case 86285:
			case 86288:
			case 86300:
			case 86303:
			case 86306:
			case 86309:
			case 86312:
			case 86324:
			case 86327:
			case 86330:
			case 86333:
			case 86336:
			case 86348:
			case 86351:
			case 86354:
			case 86357:
			case 86360:
			case 86372:
			case 86375:
			case 86378:
			case 86381:
			case 86384:
			case 86396:
			case 86399:
			case 86402:
			case 86405:
			case 86408:
			case 86420:
			case 86423:
			case 86426:
			case 86429:
			case 86432:
			case 86444:
			case 86447:
			case 86450:
			case 86453:
			case 86456:
				return 1;
			default:
				return 0;
			}
		}
		return 1;
	}
	switch (iIndex)
	{
	case 87016:
	case 87017:
	case 87018:
	case 87019:
	case 87020:
	case 87037:
	case 87038:
	case 87039:
	case 87040:
	case 87041:
	case 87058:
	case 87059:
	case 87060:
	case 87061:
	case 87062:
		return 1;
	}
	return 0;
}

BOOL UTIL::IsNextImprove(int iIndex)
{
	if (!mITEM->Search(iIndex))
		return 0;
	if (iIndex >= 87206 && iIndex <= 87213)
		return 1;
	if (iIndex >= 87228 && iIndex <= 87235)
		return 1;
	return iIndex >= 87250 && iIndex <= 87257;
}

int UTIL::ReturnItemSort(int iIndex)
{
	ITEM_INFO* v;

	if (!iIndex)
		return -1;
	v = mITEM->Search(iIndex);
	return ReturnItemSort2(v);
}


int UTIL::ReturnItemSort(ITEM_INFO* a1)
{
	return ReturnItemSort2(a1);
}

int UTIL::ReturnItemSort2(ITEM_INFO* a1)
{
	if (!a1)
		return -1;
	if (a1->iType == 5)
	{
		if (a1->iEquipInfo[1] == 2 || a1->iEquipInfo[1] == 4 || a1->iEquipInfo[1] == 5 || a1->iEquipInfo[1] == 6 || a1->iEquipInfo[1] == 7 || a1->iEquipInfo[1] == 9)
			return 1;
		if (a1->iEquipInfo[1] == 11 || a1->iEquipInfo[1] == 12 || a1->iEquipInfo[1] == 13 || a1->iEquipInfo[1] == 14)
			return 2;
		switch (a1->iSort)
		{
		case 31: return 5;
		case 32: return 6;
		case 33: return 10;
		case 8:  return 8;
		case 29: return 9;
		}
	}
	else
	{
		if (a1->iType == 6)
			return 4;
		if (a1->iIndex >= 201 && a1->iIndex <= 218 || a1->iIndex >= 2303 && a1->iIndex <= 2305)
			return 3;
		if (a1->iSort == 28)
			return 7;
	}
	return 0;
}

BOOL UTIL::IsIUForLife(int tSort, int* tValue1, int* tValue2)
{
	int v4;

	switch (tSort)
	{
	case 11:
		v4 = 1;
		*tValue1 = 1000;
		*tValue2 = 2;
		break;
	case 12:
		v4 = 1;
		*tValue1 = 1000;
		*tValue2 = 4;
		break;
	case 13:
		v4 = 1;
		*tValue1 = 1000;
		*tValue2 = 6;
		break;
	case 14:
		v4 = 1;
		*tValue1 = 1000;
		*tValue2 = 8;
		break;
	case 15:
		v4 = 1;
		*tValue1 = 1000;
		*tValue2 = 10;
		break;
	case 21:
		v4 = 1;
		*tValue1 = 2000;
		*tValue2 = 2;
		break;
	case 22:
		v4 = 1;
		*tValue1 = 2000;
		*tValue2 = 4;
		break;
	case 23:
		v4 = 1;
		*tValue1 = 2000;
		*tValue2 = 6;
		break;
	case 24:
		v4 = 1;
		*tValue1 = 2000;
		*tValue2 = 8;
		break;
	case 25:
		v4 = 1;
		*tValue1 = 2000;
		*tValue2 = 10;
		break;
	case 31:
		v4 = 1;
		*tValue1 = 3000;
		*tValue2 = 2;
		break;
	case 32:
		v4 = 1;
		*tValue1 = 3000;
		*tValue2 = 4;
		break;
	case 33:
		v4 = 1;
		*tValue1 = 3000;
		*tValue2 = 6;
		break;
	case 34:
		v4 = 1;
		*tValue1 = 3000;
		*tValue2 = 8;
		break;
	case 35:
		v4 = 1;
		*tValue1 = 3000;
		*tValue2 = 10;
		break;
	case 41:
		v4 = 1;
		*tValue1 = 4000;
		*tValue2 = 2;
		break;
	case 42:
		v4 = 1;
		*tValue1 = 4000;
		*tValue2 = 4;
		break;
	case 43:
		v4 = 1;
		*tValue1 = 4000;
		*tValue2 = 6;
		break;
	case 44:
		v4 = 1;
		*tValue1 = 4000;
		*tValue2 = 8;
		break;
	case 45:
		v4 = 1;
		*tValue1 = 4000;
		*tValue2 = 10;
		break;
	case 51:
		v4 = 1;
		*tValue1 = 5000;
		*tValue2 = 2;
		break;
	case 52:
		v4 = 1;
		*tValue1 = 5000;
		*tValue2 = 4;
		break;
	case 53:
		v4 = 1;
		*tValue1 = 5000;
		*tValue2 = 6;
		break;
	case 54:
		v4 = 1;
		*tValue1 = 5000;
		*tValue2 = 8;
		break;
	case 55:
		v4 = 1;
		*tValue1 = 5000;
		*tValue2 = 10;
		break;
	default:
		v4 = 0;
		*tValue1 = 0;
		*tValue2 = 0;
		break;
	}
	return v4;
}

void UTIL::GetSocketType2(int a1, int a2, int* a3, int* a4)
{
	*a3 = 0;
	*a4 = 0;

	SOCKET_INFO* v4 = mGSOCKET->Search(a1, a2);
	if (v4)
	{
		*a3 = v4->mValue03;
		*a4 = v4->mValue04;
	}
}

int UTIL::SetSocketInfo(int a1, int a2, int a3)
{
	int v4;
	char v5[4];

	CopyMemory(v5, &a3, 4);
	v5[a1] = (char)a2;
	CopyMemory(&v4, v5, 4);
	return v4;
}

int UTIL::GetSocketAbility(int tSock1, int tSock2, int tSock3, int* a4, int* a5, int* a6, int* a7, int* a8)
{
	int tSocketNum;

	*a4 = *a5 = *a6 = *a7 = *a8 = 0;

	//	int v[12];
	//	char sg0[4];
	//	char sg1[4];
	//	char sg2[4];
	//
	//	ZeroMemory(v, 12 * 4);
	//	CopyMemory(sg0, &tSock1, 4);
	//	CopyMemory(sg1, &tSock2, 4);
	//	CopyMemory(sg2, &tSock3, 4);
	//
	//	tSocketNum = sg0[1];
	//	if (!tSocketNum)
	//		return 0;
	//	v[3] = sg1[0];
	//	v[4] = sg1[1];
	//	v[5] = sg1[2];
	//	v[6] = sg1[3];
	//	v[7] = sg2[0];
	//	v[8] = sg2[1];
	//	v[9] = sg2[2];
	//	v[10] = sg2[3];
	//	*a4 = sg0[3] + 1000 * sg0[2];
	//	*a5 = v[4] + 1000 * v[3];
	//	*a6 = v[6] + 1000 * v[5];
	//	*a7 = v[8] + 1000 * v[7];
	//	*a8 = v[10] + 1000 * v[9];

	SOCKET_GEM_V2 sg;

	int tSock[3] = { tSock1, tSock2, tSock3 };
	GetIGInfo(tSock, &sg);
	tSocketNum = sg.num;
	if (!tSocketNum)
		return 0;

	/*
	t|0|g|? |0
	1|0|1|25|0
	1|0|2|50|0
	1|0|3|100|100
	1|0|4|100|100
	1|0|5|62|62
	1|0|6|50|0
	1|0|7|100|0
	1|0|8|200|200
	1|0|9|200|200
	*/
	* a4 = sg.g1 + 1000 * sg.t1;
	*a5 = sg.g2 + 1000 * sg.t2;
	*a6 = sg.g3 + 1000 * sg.t3;
	*a7 = sg.g4 + 1000 * sg.t4;
	*a8 = sg.g5 + 1000 * sg.t5;

	return tSocketNum;
}

int UTIL::GetSocketImage(int a1, int a2)
{
	int result = 0;

	if (a1 == 1)
	{
		switch (a2)
		{
		case 1:
		case 6:
		case 11:
			result = 3339;
			break;
		case 2:
		case 7:
		case 12:
			result = 3340;
			break;
		case 3:
		case 8:
		case 13:
			result = 3341;
			break;
		case 4:
		case 9:
		case 14:
			result = 3342;
			break;
		case 5:
		case 10:
		case 15:
			result = 3343;
			break;
		case 16:
		case 25:
			result = 3344;
			break;
		case 17:
		case 26:
			result = 3345;
			break;
		case 18:
		case 27:
			result = 3346;
			break;
		case 19:
		case 28:
			result = 3347;
			break;
		case 20:
		case 29:
			result = 3348;
			break;
		case 21:
		case 30:
			result = 3349;
			break;
		case 22:
		case 31:
			result = 3350;
			break;
		case 23:
		case 32:
			result = 3351;
			break;
		case 24:
		case 33:
			result = 3352;
			break;
		}
	}
	else
	{
		switch (a1)
		{
		case 2:
			result = 4032;
			break;
		case 3:
			result = 4033;
			break;
		case 4:
			result = 4034;
			break;
		case 5:
			result = 4035;
			break;
		case 6:
			result = 4036;
			break;
		case 7:
			result = 4037;
			break;
		case 8:
			result = 4038;
			break;
		case 9:
			result = 4039;
			break;
		case 10:
			result = 4040;
			break;
		case 11:
			result = 4041;
			break;
		case 12:
			result = 4042;
			break;
		case 13:
			result = 4043;
			break;
		case 14:
			result = 4044;
			break;
		case 15:
			result = 4045;
			break;
		case 16:
			result = 4046;
			break;
		case 17:
			result = 4047;
			break;
		case 18:
			result = 4048;
			break;
		case 19:
			result = 4049;
			break;
		case 20:
			result = 4050;
			break;
		case 21:
			result = 4051;
			break;
		case 22:
			result = 4052;
			break;
		case 23:
			result = 4053;
			break;
		case 24:
			result = 4054;
			break;
		case 25:
			result = 4055;
			break;
		case 26:
			result = 4056;
			break;
		case 27:
			result = 4057;
			break;
		case 28:
			result = 4058;
			break;
		case 29:
			result = 4059;
			break;
		case 30:
			result = 4060;
			break;
		case 31:
			result = 4061;
			break;
		case 32:
			result = 4062;
			break;
		case 33:
			result = 4063;
			break;
		case 34:
			result = 4064;
			break;
		case 35:
			result = 4065;
			break;
		case 36:
			result = 4066;
			break;
		case 37:
			result = 4067;
			break;
		case 38:
			result = 4068;
			break;
		}
	}
	return result;
}

int UTIL::AutoPatSort(int iIndex)
{
	ITEM_INFO* v2;

	v2 = mITEM->Search(iIndex);
	if (!v2)
		return 0;
	if (v2->iSort == 28)
		return 2;
	if (v2->iSort == 31 || v2->iSort == 32 || v2->iSort == 33)
		return 2;
	if (iIndex > 560)
	{
		if (iIndex < 1002 || iIndex > 1005)
			return 2;
		if(iIndex == 2140)
			return 2;
		return 1;
	}
	if (iIndex == 560 || iIndex >= 541 && (iIndex <= 542 || iIndex == 547))
		return 1;
	return 2;
}

float UTIL::ReturnCriticalUp(AVATAR_INFO* avt)
{
	return ((float)ReturnIMValue(avt->aEquip[7][2]) * 0.01f);
}
int UTIL::ReturnLifeUp(AVATAR_INFO* avt)
{
	return 400 * ReturnIMValue(avt->aEquip[2][2]);
}
float UTIL::ReturnAttackSpeedUp(int tValue)
{
	return ReturnIMValue(tValue) * 0.005f;
}
float UTIL::ReturnMoveUp(int tValue)
{
	return ReturnIMValue(tValue) * 0.005f;
}
int UTIL::ReturnKiUp(AVATAR_INFO* avt)
{
	int v1;
	int v2;

	int v3 = ReturnIMValue(avt->aEquip[7][2]);
	int v4 = ReturnIMValue(avt->aEquip[2][2]);

	v1 = 5 * v3;
	if (v3 == 25)
		v1 += 5;
	v2 = v1 + 5 * v4;
	if (v4 == 25)
		v2 += 5;
	return v2;
}
float UTIL::ReturnCriticalDefenceUp(AVATAR_INFO* avt)
{
	return ((float)ReturnIMValue(avt->aEquip[1][2]) * 0.016f);
}
int UTIL::ReturnWisdomUp(AVATAR_INFO* avt)
{
	int v1;
	int v2;
	int v3;

	int v4 = ReturnIMValue(avt->aEquip[3][2]);
	int v5 = ReturnIMValue(avt->aEquip[5][2]);
	int v6 = ReturnIMValue(avt->aEquip[1][2]);

	v1 = 5 * v4;
	if (v4 == 25)
		v1 += 5;
	v2 = v1 + 5 * v5;
	if (v5 == 25)
		v2 += 5;
	v3 = v2 + 5 * v6;
	if (v6 == 25)
		v3 += 5;
	return v3;
}
int UTIL::ReturnVitalityUp(AVATAR_INFO* avt)
{
	int v1;
	int v2;
	v2 = ReturnIMValue(avt->aEquip[4][2]);
	v1 = 5 * v2;
	if (v2 == 25)
		v1 += 5;
	return v1;
}
int UTIL::ReturnStrengthUp(AVATAR_INFO* avt)
{
	int v1;
	int v2 = ReturnIMValue(avt->aEquip[0][2]);

	v1 = 5 * v2;
	if (v2 == 25)
		v1 += 5;
	return v1;
}

int UTIL::ReturnSetItemValue(int aEquip[MAX_EQUIP_SLOT_NUM][MAX_EQUIP_VALUE_NUM])
{
	int result;
	int j;
	int i;
	EQUIP_INFO4* a1 = (EQUIP_INFO4*)aEquip;
	EQUIP_INFO4 a2;
	int v5;
	int v6;

	int nxtSetBonus = CheckSetItemNumberNXT(
		a1->aEquipValue[4][0],
		a1->aEquipValue[0][0],
		a1->aEquipValue[7][0],
		a1->aEquipValue[2][0],
		a1->aEquipValue[3][0],
		a1->aEquipValue[5][0]);

	if (nxtSetBonus == 3)
		return 103;
	if (nxtSetBonus == 2)
		return 102;
	if (nxtSetBonus == 1)
		return 101;

	if (CheckSetItemNumber01(a1->aEquipValue[4][0], a1->aEquipValue[0][0]))
		return 1;
	if (CheckSetItemNumber02(a1->aEquipValue[7][0], a1->aEquipValue[2][0]))
		return 2;
	if (CheckSetItemNumber03(a1->aEquipValue[3][0], a1->aEquipValue[5][0], a1->aEquipValue[2][0]))
		return 3;
	if (CheckSetItemNumber04(a1->aEquipValue[7][0], a1->aEquipValue[5][0]))
		return 4;
	if (CheckSetItemNumber05(a1->aEquipValue[4][0], a1->aEquipValue[0][0], a1->aEquipValue[7][0], a1->aEquipValue[2][0], a1->aEquipValue[3][0], a1->aEquipValue[5][0]))
		return 5;
	if (CheckSetItemNumber06(a1->aEquipValue[4][0], a1->aEquipValue[0][0]))
		return 6;
	if (CheckSetItemNumber07(a1->aEquipValue[7][0], a1->aEquipValue[2][0]))
		return 7;
	if (CheckSetItemNumber08(a1->aEquipValue[3][0], a1->aEquipValue[5][0]))
		return 8;
	if (CheckSetItemNumber09(a1->aEquipValue[7][0], a1->aEquipValue[2][0], a1->aEquipValue[3][0], a1->aEquipValue[5][0]))
	{
		if (a1->aEquipValue[4][0] == 88007 || a1->aEquipValue[4][0] == 88015 || a1->aEquipValue[4][0] == 88023 || a1->aEquipValue[4][0] == 88031 || a1->aEquipValue[4][0] == 88039 || a1->aEquipValue[4][0] == 88047 || a1->aEquipValue[0][0] == 88008 || a1->aEquipValue[0][0] == 88016 || a1->aEquipValue[0][0] == 88024 || a1->aEquipValue[0][0] == 88032 || a1->aEquipValue[0][0] == 88040 || a1->aEquipValue[0][0] == 88048)
			result = 0;
		else
			result = 9;
	}
	else if (CheckSetItemNumber12(a1->aEquipValue[4][0], a1->aEquipValue[0][0], a1->aEquipValue[7][0], a1->aEquipValue[2][0], a1->aEquipValue[3][0], a1->aEquipValue[5][0]))
	{
		result = 10;
	}
	else if (CheckSetItemNumber13(a1->aEquipValue[4][0], a1->aEquipValue[0][0], a1->aEquipValue[7][0], a1->aEquipValue[2][0], a1->aEquipValue[3][0], a1->aEquipValue[5][0]))
	{
		result = 21;
	}
	else if (CheckSetItemNumber14(a1->aEquipValue[4][0], a1->aEquipValue[0][0], a1->aEquipValue[7][0], a1->aEquipValue[2][0], a1->aEquipValue[3][0], a1->aEquipValue[5][0]))
	{
		result = 22;
	}
	else if (CheckSetItemNumber15(a1->aEquipValue[4][0], a1->aEquipValue[0][0], a1->aEquipValue[7][0], a1->aEquipValue[2][0], a1->aEquipValue[3][0], a1->aEquipValue[5][0]))
	{
		result = 15;
	}
	else
	{
		CopyMemory(&a2, a1, sizeof(a2));
		for (i = 0; i < MAX_EQUIP_SLOT_NUM; ++i)
			a2.aEquipValue[i][0] -= 129;
		if (CheckSetItemNumber01(a2.aEquipValue[4][0], a2.aEquipValue[0][0]))
		{
			result = 11;
		}
		else if (CheckSetItemNumber02(a2.aEquipValue[7][0], a2.aEquipValue[2][0]))
		{
			result = 12;
		}
		else if (CheckSetItemNumber03(a2.aEquipValue[3][0], a2.aEquipValue[5][0], a2.aEquipValue[2][0]))
		{
			result = 13;
		}
		else if (CheckSetItemNumber04(a2.aEquipValue[7][0], a2.aEquipValue[5][0]))
		{
			result = 14;
		}
		else if (CheckSetItemNumber05(a2.aEquipValue[4][0], a2.aEquipValue[0][0], a2.aEquipValue[7][0], a2.aEquipValue[2][0], a2.aEquipValue[3][0], a2.aEquipValue[5][0]))
		{
			result = 15;
		}
		else if (CheckSetItemNumber06(a2.aEquipValue[4][0], a2.aEquipValue[0][0]))
		{
			result = 16;
		}
		else if (CheckSetItemNumber07(a2.aEquipValue[7][0], a2.aEquipValue[2][0]))
		{
			result = 17;
		}
		else if (CheckSetItemNumber08(a2.aEquipValue[3][0], a2.aEquipValue[5][0]))
		{
			result = 18;
		}
		else if (CheckSetItemNumber10(a1->aEquipValue[7][0], a1->aEquipValue[2][0], a1->aEquipValue[3][0], a1->aEquipValue[5][0]))
		{
			if (a1->aEquipValue[4][0] == 88007 || a1->aEquipValue[4][0] == 88015 || a1->aEquipValue[4][0] == 88023 || a1->aEquipValue[4][0] == 88031 || a1->aEquipValue[4][0] == 88039 || a1->aEquipValue[4][0] == 88047 || a1->aEquipValue[0][0] == 88008 || a1->aEquipValue[0][0] == 88016 || a1->aEquipValue[0][0] == 88024 || a1->aEquipValue[0][0] == 88032 || a1->aEquipValue[0][0] == 88040 || a1->aEquipValue[0][0] == 88048)
				result = 0;
			else
				result = 19;
		}
		else
		{
			v6 = 0;
			v5 = 0;
			for (j = 0; j < 13; ++j)
			{
				if (a1->aEquipValue[j] && (!j || j == 2 || j == 3 || j == 4 || j == 5 || j == 7))
				{
					if (CheckSetItemNumber11(a1->aEquipValue[j][0]))
						++v6;
					if (ReturnItemSort(a1->aEquipValue[j][0]) == 1 || ReturnItemSort(a1->aEquipValue[j][0]) == 4)
						++v5;
				}
			}
			if (v5 == 6)
			{
				result = 50;
			}
			else if (v6 == 6)
			{
				result = 20;
			}
			else if (v6 + v5 == 6)
			{
				result = 30;
			}
			else
			{
				result = 0;
			}
		}
	}
	return result;
}
int UTIL::ReturnSetItemValue2(int aEquip[MAX_EQUIP_SLOT_NUM][2])
{
	int result;
	int j;
	int i;
	int a3[MAX_EQUIP_SLOT_NUM][2];
	int v5;
	int v6;

	ITEM_INFO* a1[MAX_EQUIP_SLOT_NUM] = {0};
	EQUIP_INFO2* a2 = (EQUIP_INFO2*)aEquip;
	a1[ECAPE] = mITEM->Search(a2->aEquipValue[ECAPE][0]);
	a1[EWEAPON] = mITEM->Search(a2->aEquipValue[EWEAPON][0]);
	a1[EARMOR] = mITEM->Search(a2->aEquipValue[EARMOR][0]);
	a1[EGLOVES] = mITEM->Search(a2->aEquipValue[EGLOVES][0]);
	a1[EBOOTS] = mITEM->Search(a2->aEquipValue[EBOOTS][0]);
	a1[ERING] = mITEM->Search(a2->aEquipValue[ERING][0]);
	a1[EAMULET] = mITEM->Search(a2->aEquipValue[EAMULET][0]);

	//if (
	//	a1[EWEAPON] && a1[EARMOR] && a1[EGLOVES] && a1[EBOOTS] && a1[ERING] && a1[EAMULET] && a1[EWEAPON]->iLevelLimit == 145 && a1[EWEAPON]->iMartialLevelLimit == 0
	//	)
	//{
	//	if (a1[EWEAPON]->iType == IRARE && a1[EARMOR]->iType == IRARE && a1[EGLOVES]->iType == IRARE && a1[EBOOTS]->iType == IRARE && a1[ERING]->iType == IRARE && a1[EAMULET]->iType == IRARE)
	//	{
	//		return 4;
	//	}
	//	else if (a1[EWEAPON]->iType == IELITE && a1[EARMOR]->iType == IELITE && a1[EGLOVES]->iType == IELITE && a1[EBOOTS]->iType == IELITE && a1[ERING]->iType == IELITE && a1[EAMULET]->iType == IELITE)
	//	{
	//		return 5;
	//	}
	//}

	int nxtSetBonus = CheckSetItemNumberNXT(
		a2->aEquipValue[4][0],
		a2->aEquipValue[0][0],
		a2->aEquipValue[7][0],
		a2->aEquipValue[2][0],
		a2->aEquipValue[3][0],
		a2->aEquipValue[5][0]);

	if (nxtSetBonus == 3)
		return 103;
	if (nxtSetBonus == 2)
		return 102;
	if (nxtSetBonus == 1)
		return 101;

	if (CheckSetItemNumber01(a2->aEquipValue[4][0], a2->aEquipValue[0][0]))
		return 1;
	if (CheckSetItemNumber02(a2->aEquipValue[7][0], a2->aEquipValue[2][0]))
		return 2;
	if (CheckSetItemNumber03(a2->aEquipValue[3][0], a2->aEquipValue[5][0], a2->aEquipValue[2][0]))
		return 3;
	if (CheckSetItemNumber04(a2->aEquipValue[7][0], a2->aEquipValue[5][0]))
		return 4;
	if (CheckSetItemNumber05(a2->aEquipValue[4][0], a2->aEquipValue[0][0], a2->aEquipValue[7][0], a2->aEquipValue[2][0], a2->aEquipValue[3][0], a2->aEquipValue[5][0]))
		return 5;
	if (CheckSetItemNumber06(a2->aEquipValue[4][0], a2->aEquipValue[0][0]))
		return 6;
	if (CheckSetItemNumber07(a2->aEquipValue[7][0], a2->aEquipValue[2][0]))
		return 7;
	if (CheckSetItemNumber08(a2->aEquipValue[3][0], a2->aEquipValue[5][0]))
		return 8;
	if (CheckSetItemNumber09(a2->aEquipValue[7][0], a2->aEquipValue[2][0], a2->aEquipValue[3][0], a2->aEquipValue[5][0]))
	{
		if (a2->aEquipValue[4][0] == 88007 || a2->aEquipValue[4][0] == 88015 || a2->aEquipValue[4][0] == 88023 || a2->aEquipValue[4][0] == 88031 || a2->aEquipValue[4][0] == 88039 || a2->aEquipValue[4][0] == 88047 || a2->aEquipValue[0][0] == 88008 || a2->aEquipValue[0][0] == 88016 || a2->aEquipValue[0][0] == 88024 || a2->aEquipValue[0][0] == 88032 || a2->aEquipValue[0][0] == 88040 || a2->aEquipValue[0][0] == 88048)
			result = 0;
		else
			result = 9;
	}
	else if (CheckSetItemNumber12(a2->aEquipValue[4][0], a2->aEquipValue[0][0], a2->aEquipValue[7][0], a2->aEquipValue[2][0], a2->aEquipValue[3][0], a2->aEquipValue[5][0]))
	{
		result = 10;
	}
	else if (CheckSetItemNumber13(a2->aEquipValue[4][0], a2->aEquipValue[0][0], a2->aEquipValue[7][0], a2->aEquipValue[2][0], a2->aEquipValue[3][0], a2->aEquipValue[5][0]))
	{
		result = 11;
	}
	else if (CheckSetItemNumber14(a2->aEquipValue[4][0], a2->aEquipValue[0][0], a2->aEquipValue[7][0], a2->aEquipValue[2][0], a2->aEquipValue[3][0], a2->aEquipValue[5][0]))
	{
		result = 12;
	}
	else if (CheckSetItemNumber15(a2->aEquipValue[4][0], a2->aEquipValue[0][0], a2->aEquipValue[7][0], a2->aEquipValue[2][0], a2->aEquipValue[3][0], a2->aEquipValue[5][0]))
	{
		result = 15;
	}
	else
	{
		CopyMemory(a3, a2, sizeof(a3));
		for (i = 0; i < 13; ++i)
			a3[i][0] -= 129;
		if (CheckSetItemNumber01(a3[4][0], a3[0][0]))
		{
			result = 11;
		}
		else if (CheckSetItemNumber02(a3[7][0], a3[2][0]))
		{
			result = 12;
		}
		else if (CheckSetItemNumber03(a3[3][0], a3[5][0], a3[2][0]))
		{
			result = 13;
		}
		else if (CheckSetItemNumber04(a3[7][0], a3[5][0]))
		{
			result = 14;
		}
		else if (CheckSetItemNumber05(a3[4][0], a3[0][0], a3[7][0], a3[2][0], a3[3][0], a3[5][0]))
		{
			result = 15;
		}
		else if (CheckSetItemNumber06(a3[4][0], a3[0][0]))
		{
			result = 16;
		}
		else if (CheckSetItemNumber07(a3[7][0], a3[2][0]))
		{
			result = 17;
		}
		else if (CheckSetItemNumber08(a3[3][0], a3[5][0]))
		{
			result = 18;
		}
		else if (CheckSetItemNumber10(a2->aEquipValue[7][0], a2->aEquipValue[2][0], a2->aEquipValue[3][0], a2->aEquipValue[5][0]))
		{
			if (a2->aEquipValue[4][0] == 88007 || a2->aEquipValue[4][0] == 88015 || a2->aEquipValue[4][0] == 88023 || a2->aEquipValue[4][0] == 88031 || a2->aEquipValue[4][0] == 88039 || a2->aEquipValue[4][0] == 88047 || a2->aEquipValue[0][0] == 88008 || a2->aEquipValue[0][0] == 88016 || a2->aEquipValue[0][0] == 88024 || a2->aEquipValue[0][0] == 88032 || a2->aEquipValue[0][0] == 88040 || a2->aEquipValue[0][0] == 88048)
				result = 0;
			else
				result = 19;
		}
		else
		{
			v6 = 0;
			v5 = 0;
			for (j = 0; j < 13; ++j)
			{
				if (a2->aEquipValue[j] && (!j || j == 2 || j == 3 || j == 4 || j == 5 || j == 7))
				{
					if (CheckSetItemNumber11(a2->aEquipValue[j][0]))
						++v6;
					if (ReturnItemSort(a2->aEquipValue[j][0]) == 1 || ReturnItemSort(a2->aEquipValue[j][0]) == 4)
						++v5;
				}
			}
			if (v5 == 6)
			{
				result = 50;
			}
			else if (v6 == 6)
			{
				result = 20;
			}
			else if (v6 + v5 == 6)
			{
				result = 30;
			}
			else
			{
				result = 0;
			}
		}
	}
	return result;
}
BOOL UTIL::CheckSetItemNumber01(int a1, int a2)
{
	int v3[2] = {0};
	int i;
	int v5;
	int j;

	v3[0] = a1;
	v3[1] = a2;
	for (i = 0; i < 2; ++i)
	{
		for (j = i + 1; j < 2; ++j)
		{
			if (v3[i] != v3[j] && v3[i] > v3[j])
			{
				v5 = v3[i];
				v3[i] = v3[j];
				v3[j] = v5;
			}
		}
	}
	if (v3[0] == 87000 && v3[1] == 87001)
		return 1;
	if (v3[0] == 87021 && v3[1] == 87022)
		return 1;
	if (v3[0] == 87042 && v3[1] == 87043)
		return 1;
	if (v3[0] == 87500 && v3[1] == 87501)
		return 1;
	if (v3[0] == 87521 && v3[1] == 87522)
		return 1;
	return v3[0] == 87542 && v3[1] == 87543;
}
BOOL UTIL::CheckSetItemNumber02(int a1, int a2)
{
	int v3[2] = {0};
	int i;
	int v5;
	int j;

	v3[0] = a1;
	v3[1] = a2;
	for (i = 0; i < 2; ++i)
	{
		for (j = i + 1; j < 2; ++j)
		{
			if (v3[i] != v3[j] && v3[i] > v3[j])
			{
				v5 = v3[i];
				v3[i] = v3[j];
				v3[j] = v5;
			}
		}
	}
	if (v3[0] == 87002 && v3[1] == 87005)
		return 1;
	if (v3[0] == 87003 && v3[1] == 87005)
		return 1;
	if (v3[0] == 87004 && v3[1] == 87005)
		return 1;
	if (v3[0] == 87023 && v3[1] == 87026)
		return 1;
	if (v3[0] == 87024 && v3[1] == 87026)
		return 1;
	if (v3[0] == 87025 && v3[1] == 87026)
		return 1;
	if (v3[0] == 87044 && v3[1] == 87047)
		return 1;
	if (v3[0] == 87045 && v3[1] == 87047)
		return 1;
	if (v3[0] == 87046 && v3[1] == 87047)
		return 1;
	if (v3[0] == 87502 && v3[1] == 87505)
		return 1;
	if (v3[0] == 87503 && v3[1] == 87505)
		return 1;
	if (v3[0] == 87504 && v3[1] == 87505)
		return 1;
	if (v3[0] == 87523 && v3[1] == 87526)
		return 1;
	if (v3[0] == 87524 && v3[1] == 87526)
		return 1;
	if (v3[0] == 87525 && v3[1] == 87526)
		return 1;
	if (v3[0] == 87544 && v3[1] == 87547)
		return 1;
	if (v3[0] == 87545 && v3[1] == 87547)
		return 1;
	return v3[0] == 87546 && v3[1] == 87547;
}
BOOL UTIL::CheckSetItemNumber03(int a1, int a2, int a3)
{
	int v4[3] = {0};
	int i;
	int v6;
	int j;

	v4[0] = a1;
	v4[1] = a2;
	v4[2] = a3;
	for (i = 0; i < 3; ++i)
	{
		for (j = i + 1; j < 3; ++j)
		{
			if (v4[i] != v4[j] && v4[i] > v4[j])
			{
				v6 = v4[i];
				v4[i] = v4[j];
				v4[j] = v6;
			}
		}
	}
	if (v4[0] == 87006 && v4[1] == 87007 && v4[2] == 87008)
		return 1;
	if (v4[0] == 87027 && v4[1] == 87028 && v4[2] == 87029)
		return 1;
	if (v4[0] == 87048 && v4[1] == 87049 && v4[2] == 87050)
		return 1;
	if (v4[0] == 87506 && v4[1] == 87507 && v4[2] == 87508)
		return 1;
	if (v4[0] == 87527 && v4[1] == 87528 && v4[2] == 87529)
		return 1;
	return v4[0] == 87548 && v4[1] == 87549 && v4[2] == 87550;
}
BOOL UTIL::CheckSetItemNumber04(int a1, int a2)
{
	int v3[2] = { 0 };
	int i;
	int v5;
	int j;

	v3[0] = a1;
	v3[1] = a2;
	for (i = 0; i < 2; ++i)
	{
		for (j = i + 1; j < 2; ++j)
		{
			if (v3[i] != v3[j] && v3[i] > v3[j])
			{
				v5 = v3[i];
				v3[i] = v3[j];
				v3[j] = v5;
			}
		}
	}
	if (v3[0] == 87009 && v3[1] == 87012)
		return 1;
	if (v3[0] == 87010 && v3[1] == 87012)
		return 1;
	if (v3[0] == 87011 && v3[1] == 87012)
		return 1;
	if (v3[0] == 87030 && v3[1] == 87033)
		return 1;
	if (v3[0] == 87031 && v3[1] == 87033)
		return 1;
	if (v3[0] == 87032 && v3[1] == 87033)
		return 1;
	if (v3[0] == 87051 && v3[1] == 87054)
		return 1;
	if (v3[0] == 87052 && v3[1] == 87054)
		return 1;
	if (v3[0] == 87053 && v3[1] == 87054)
		return 1;
	if (v3[0] == 87509 && v3[1] == 87512)
		return 1;
	if (v3[0] == 87510 && v3[1] == 87512)
		return 1;
	if (v3[0] == 87511 && v3[1] == 87512)
		return 1;
	if (v3[0] == 87530 && v3[1] == 87533)
		return 1;
	if (v3[0] == 87531 && v3[1] == 87533)
		return 1;
	if (v3[0] == 87532 && v3[1] == 87533)
		return 1;
	if (v3[0] == 87551 && v3[1] == 87554)
		return 1;
	if (v3[0] == 87552 && v3[1] == 87554)
		return 1;
	return v3[0] == 87553 && v3[1] == 87554;
}
BOOL UTIL::CheckSetItemNumber05(int a1, int a2, int a3, int a4, int a5, int a6)
{
	int v7[6] = {0};
	int i;
	int v9;
	int j;

	v7[0] = a1;
	v7[1] = a2;
	v7[2] = a3;
	v7[3] = a4;
	v7[4] = a5;
	v7[5] = a6;
	for (i = 0; i < 6; ++i)
	{
		for (j = i + 1; j < 6; ++j)
		{
			if (v7[i] != v7[j] && v7[i] > v7[j])
			{
				v9 = v7[i];
				v7[i] = v7[j];
				v7[j] = v9;
			}
		}
	}
	if (v7[0] == 87013 && v7[1] == 87016 && v7[2] == 87017 && v7[3] == 87018 && v7[4] == 87019 && v7[5] == 87020)
		return 1;
	if (v7[0] == 87014 && v7[1] == 87016 && v7[2] == 87017 && v7[3] == 87018 && v7[4] == 87019 && v7[5] == 87020)
		return 1;
	if (v7[0] == 87015 && v7[1] == 87016 && v7[2] == 87017 && v7[3] == 87018 && v7[4] == 87019 && v7[5] == 87020)
		return 1;
	if (v7[0] == 86816 && v7[1] == 87016 && v7[2] == 87017 && v7[3] == 87018 && v7[4] == 87019 && v7[5] == 87020)
		return 1;
	if (v7[0] == 87034 && v7[1] == 87037 && v7[2] == 87038 && v7[3] == 87039 && v7[4] == 87040 && v7[5] == 87041)
		return 1;
	if (v7[0] == 87035 && v7[1] == 87037 && v7[2] == 87038 && v7[3] == 87039 && v7[4] == 87040 && v7[5] == 87041)
		return 1;
	if (v7[0] == 87036 && v7[1] == 87037 && v7[2] == 87038 && v7[3] == 87039 && v7[4] == 87040 && v7[5] == 87041)
		return 1;
	if (v7[0] == 86817 && v7[1] == 87037 && v7[2] == 87038 && v7[3] == 87039 && v7[4] == 87040 && v7[5] == 87041)
		return 1;
	if (v7[0] == 87055 && v7[1] == 87058 && v7[2] == 87059 && v7[3] == 87060 && v7[4] == 87061 && v7[5] == 87062)
		return 1;
	if (v7[0] == 87056 && v7[1] == 87058 && v7[2] == 87059 && v7[3] == 87060 && v7[4] == 87061 && v7[5] == 87062)
		return 1;
	if (v7[0] == 87057 && v7[1] == 87058 && v7[2] == 87059 && v7[3] == 87060 && v7[4] == 87061 && v7[5] == 87062)
		return 1;
	if (v7[0] == 86818 && v7[1] == 87058 && v7[2] == 87059 && v7[3] == 87060 && v7[4] == 87061 && v7[5] == 87062)
		return 1;
	if (v7[0] == 87013 && v7[1] == 87516 && v7[2] == 87517 && v7[3] == 87518 && v7[4] == 87519 && v7[5] == 87520)
		return 1;
	if (v7[0] == 87014 && v7[1] == 87516 && v7[2] == 87517 && v7[3] == 87518 && v7[4] == 87519 && v7[5] == 87520)
		return 1;
	if (v7[0] == 87015 && v7[1] == 87516 && v7[2] == 87517 && v7[3] == 87518 && v7[4] == 87519 && v7[5] == 87520)
		return 1;
	if (v7[0] == 86816 && v7[1] == 87516 && v7[2] == 87517 && v7[3] == 87518 && v7[4] == 87519 && v7[5] == 87520)
		return 1;
	if (v7[0] == 87534 && v7[1] == 87537 && v7[2] == 87538 && v7[3] == 87539 && v7[4] == 87540 && v7[5] == 87541)
		return 1;
	if (v7[0] == 87535 && v7[1] == 87537 && v7[2] == 87538 && v7[3] == 87539 && v7[4] == 87540 && v7[5] == 87541)
		return 1;
	if (v7[0] == 87536 && v7[1] == 87537 && v7[2] == 87538 && v7[3] == 87539 && v7[4] == 87540 && v7[5] == 87541)
		return 1;
	if (v7[0] == 86817 && v7[1] == 87537 && v7[2] == 87538 && v7[3] == 87539 && v7[4] == 87540 && v7[5] == 87541)
		return 1;
	if (v7[0] == 87555 && v7[1] == 87558 && v7[2] == 87559 && v7[3] == 87560 && v7[4] == 87561 && v7[5] == 87562)
		return 1;
	if (v7[0] == 87556 && v7[1] == 87558 && v7[2] == 87559 && v7[3] == 87560 && v7[4] == 87561 && v7[5] == 87562)
		return 1;
	if (v7[0] == 87557 && v7[1] == 87558 && v7[2] == 87559 && v7[3] == 87560 && v7[4] == 87561 && v7[5] == 87562)
		return 1;
	return v7[0] == 86818 && v7[1] == 87558 && v7[2] == 87559 && v7[3] == 87560 && v7[4] == 87561 && v7[5] == 87562;
}
BOOL UTIL::CheckSetItemNumber06(int a1, int a2)
{
	int v3[2] = {0};
	int i;
	int v5;
	int j;

	v3[0] = a1;
	v3[1] = a2;
	for (i = 0; i < 2; ++i)
	{
		for (j = i + 1; j < 2; ++j)
		{
			if (v3[i] != v3[j] && v3[i] > v3[j])
			{
				v5 = v3[i];
				v3[i] = v3[j];
				v3[j] = v5;
			}
		}
	}
	if (v3[0] == 87063 && v3[1] == 87064)
		return 1;
	if (v3[0] == 87085 && v3[1] == 87086)
		return 1;
	return v3[0] == 87107 && v3[1] == 87108;
}
BOOL UTIL::CheckSetItemNumber07(int a1, int a2)
{
	int v3[2] = { 0 };
	int i;
	int v5;
	int j;

	v3[0] = a1;
	v3[1] = a2;
	for (i = 0; i < 2; ++i)
	{
		for (j = i + 1; j < 2; ++j)
		{
			if (v3[i] != v3[j] && v3[i] > v3[j])
			{
				v5 = v3[i];
				v3[i] = v3[j];
				v3[j] = v5;
			}
		}
	}
	if (v3[0] == 87065 && v3[1] == 87068)
		return 1;
	if (v3[0] == 87066 && v3[1] == 87068)
		return 1;
	if (v3[0] == 87067 && v3[1] == 87068)
		return 1;
	if (v3[0] == 87087 && v3[1] == 87090)
		return 1;
	if (v3[0] == 87088 && v3[1] == 87090)
		return 1;
	if (v3[0] == 87089 && v3[1] == 87090)
		return 1;
	if (v3[0] == 87109 && v3[1] == 87112)
		return 1;
	if (v3[0] == 87110 && v3[1] == 87112)
		return 1;
	return v3[0] == 87111 && v3[1] == 87112;
}
BOOL UTIL::CheckSetItemNumber08(int a1, int a2)
{
	int v3[2] = { 0 };
	int i;
	int v5;
	int j;

	v3[0] = a1;
	v3[1] = a2;
	for (i = 0; i < 2; ++i)
	{
		for (j = i + 1; j < 2; ++j)
		{
			if (v3[i] != v3[j] && v3[i] > v3[j])
			{
				v5 = v3[i];
				v3[i] = v3[j];
				v3[j] = v5;
			}
		}
	}
	if (v3[0] == 87069 && v3[1] == 87070)
		return 1;
	if (v3[0] == 87091 && v3[1] == 87092)
		return 1;
	return v3[0] == 87113 && v3[1] == 87114;
}
BOOL UTIL::CheckSetItemNumber09(int a1, int a2, int a3, int a4)
{
	int v5[4] = {0};
	int i;
	int v7;
	int j;

	v5[0] = a1;
	v5[1] = a2;
	v5[2] = a3;
	v5[3] = a4;
	for (i = 0; i < 4; ++i)
	{
		for (j = i + 1; j < 4; ++j)
		{
			if (v5[i] != v5[j] && v5[i] > v5[j])
			{
				v7 = v5[i];
				v5[i] = v5[j];
				v5[j] = v7;
			}
		}
	}
	if (v5[0] == 87071 && v5[1] == 87074 && v5[2] == 87075 && v5[3] == 87076)
		return 1;
	if (v5[0] == 87072 && v5[1] == 87074 && v5[2] == 87075 && v5[3] == 87076)
		return 1;
	if (v5[0] == 87073 && v5[1] == 87074 && v5[2] == 87075 && v5[3] == 87076)
		return 1;
	if (v5[0] == 87093 && v5[1] == 87096 && v5[2] == 87097 && v5[3] == 87098)
		return 1;
	if (v5[0] == 87094 && v5[1] == 87096 && v5[2] == 87097 && v5[3] == 87098)
		return 1;
	if (v5[0] == 87095 && v5[1] == 87096 && v5[2] == 87097 && v5[3] == 87098)
		return 1;
	if (v5[0] == 87115 && v5[1] == 87118 && v5[2] == 87119 && v5[3] == 87120)
		return 1;
	if (v5[0] == 87116 && v5[1] == 87118 && v5[2] == 87119 && v5[3] == 87120)
		return 1;
	return v5[0] == 87117 && v5[1] == 87118 && v5[2] == 87119 && v5[3] == 87120;
}
BOOL UTIL::CheckSetItemNumber10(int a1, int a2, int a3, int a4)
{
	int v5[4] = { 0 };
	int i;
	int v7;
	int j;

	v5[0] = a1;
	v5[1] = a2;
	v5[2] = a3;
	v5[3] = a4;
	for (i = 0; i < 4; ++i)
	{
		for (j = i + 1; j < 4; ++j)
		{
			if (v5[i] != v5[j] && v5[i] > v5[j])
			{
				v7 = v5[i];
				v5[i] = v5[j];
				v5[j] = v7;
			}
		}
	}
	if (v5[0] == 87200 && v5[1] == 87203 && v5[2] == 87204 && v5[3] == 87205)
		return 1;
	if (v5[0] == 87201 && v5[1] == 87203 && v5[2] == 87204 && v5[3] == 87205)
		return 1;
	if (v5[0] == 87202 && v5[1] == 87203 && v5[2] == 87204 && v5[3] == 87205)
		return 1;
	if (v5[0] == 87222 && v5[1] == 87225 && v5[2] == 87226 && v5[3] == 87227)
		return 1;
	if (v5[0] == 87223 && v5[1] == 87225 && v5[2] == 87226 && v5[3] == 87227)
		return 1;
	if (v5[0] == 87224 && v5[1] == 87225 && v5[2] == 87226 && v5[3] == 87227)
		return 1;
	if (v5[0] == 87244 && v5[1] == 87247 && v5[2] == 87248 && v5[3] == 87249)
		return 1;
	if (v5[0] == 87245 && v5[1] == 87247 && v5[2] == 87248 && v5[3] == 87249)
		return 1;
	return v5[0] == 87246 && v5[1] == 87247 && v5[2] == 87248 && v5[3] == 87249;
}
BOOL UTIL::CheckSetItemNumber11(int a1)
{
	if (a1 >= 87206 && a1 <= 87213)
		return 1;
	if (a1 >= 87228 && a1 <= 87235)
		return 1;
	return a1 >= 87250 && a1 <= 87257;
}
BOOL UTIL::CheckSetItemNumber12(int a1, int a2, int a3, int a4, int a5, int a6)
{
	int v7[6] = {0};
	int i;
	int v9;
	int j;

	v7[0] = a1;
	v7[1] = a2;
	v7[2] = a3;
	v7[3] = a4;
	v7[4] = a5;
	v7[5] = a6;
	for (i = 0; i < 6; ++i)
	{
		for (j = i + 1; j < 6; ++j)
		{
			if (v7[i] != v7[j] && v7[i] > v7[j])
			{
				v9 = v7[i];
				v7[i] = v7[j];
				v7[j] = v9;
			}
		}
	}
	if (v7[0] == 87077 && v7[1] == 87080 && v7[2] == 87081 && v7[3] == 87082 && v7[4] == 87083 && v7[5] == 87084)
		return 1;
	if (v7[0] == 87078 && v7[1] == 87080 && v7[2] == 87081 && v7[3] == 87082 && v7[4] == 87083 && v7[5] == 87084)
		return 1;
	if (v7[0] == 87079 && v7[1] == 87080 && v7[2] == 87081 && v7[3] == 87082 && v7[4] == 87083 && v7[5] == 87084)
		return 1;
	if (v7[0] == 87099 && v7[1] == 87102 && v7[2] == 87103 && v7[3] == 87104 && v7[4] == 87105 && v7[5] == 87106)
		return 1;
	if (v7[0] == 87100 && v7[1] == 87102 && v7[2] == 87103 && v7[3] == 87104 && v7[4] == 87105 && v7[5] == 87106)
		return 1;
	if (v7[0] == 87101 && v7[1] == 87102 && v7[2] == 87103 && v7[3] == 87104 && v7[4] == 87105 && v7[5] == 87106)
		return 1;
	if (v7[0] == 87121 && v7[1] == 87124 && v7[2] == 87125 && v7[3] == 87126 && v7[4] == 87127 && v7[5] == 87128)
		return 1;
	if (v7[0] == 87122 && v7[1] == 87124 && v7[2] == 87125 && v7[3] == 87126 && v7[4] == 87127 && v7[5] == 87128)
		return 1;
	return v7[0] == 87123 && v7[1] == 87124 && v7[2] == 87125 && v7[3] == 87126 && v7[4] == 87127 && v7[5] == 87128;
}
BOOL UTIL::CheckSetItemNumber13(int a1, int a2, int a3, int a4, int a5, int a6)
{
	int v7[6] = {0};
	int i;
	int v9;
	int j;

	v7[0] = a1;
	v7[1] = a2;
	v7[2] = a3;
	v7[3] = a4;
	v7[4] = a5;
	v7[5] = a6;
	for (i = 0; i < 6; ++i)
	{
		for (j = i + 1; j < 6; ++j)
		{
			if (v7[i] != v7[j] && v7[i] > v7[j])
			{
				v9 = v7[i];
				v7[i] = v7[j];
				v7[j] = v9;
			}
		}
	}
	if (v7[0] == 88001 && v7[1] == 88004 && v7[2] == 88005 && v7[3] == 88006 && v7[4] == 88007 && v7[5] == 88008)
		return 1;
	if (v7[0] == 88002 && v7[1] == 88004 && v7[2] == 88005 && v7[3] == 88006 && v7[4] == 88007 && v7[5] == 88008)
		return 1;
	if (v7[0] == 88003 && v7[1] == 88004 && v7[2] == 88005 && v7[3] == 88006 && v7[4] == 88007 && v7[5] == 88008)
		return 1;
	if (v7[0] == 88009 && v7[1] == 88012 && v7[2] == 88013 && v7[3] == 88014 && v7[4] == 88015 && v7[5] == 88016)
		return 1;
	if (v7[0] == 88010 && v7[1] == 88012 && v7[2] == 88013 && v7[3] == 88014 && v7[4] == 88015 && v7[5] == 88016)
		return 1;
	if (v7[0] == 88011 && v7[1] == 88012 && v7[2] == 88013 && v7[3] == 88014 && v7[4] == 88015 && v7[5] == 88016)
		return 1;
	if (v7[0] == 88017 && v7[1] == 88020 && v7[2] == 88021 && v7[3] == 88022 && v7[4] == 88023 && v7[5] == 88024)
		return 1;
	if (v7[0] == 88018 && v7[1] == 88020 && v7[2] == 88021 && v7[3] == 88022 && v7[4] == 88023 && v7[5] == 88024)
		return 1;
	return v7[0] == 88019 && v7[1] == 88020 && v7[2] == 88021 && v7[3] == 88022 && v7[4] == 88023 && v7[5] == 88024;
}
BOOL UTIL::CheckSetItemNumber14(int a1, int a2, int a3, int a4, int a5, int a6)
{
	int v7[6] = { 0 };
	int i;
	int v9;
	int j;

	v7[0] = a1;
	v7[1] = a2;
	v7[2] = a3;
	v7[3] = a4;
	v7[4] = a5;
	v7[5] = a6;
	for (i = 0; i < 6; ++i)
	{
		for (j = i + 1; j < 6; ++j)
		{
			if (v7[i] != v7[j] && v7[i] > v7[j])
			{
				v9 = v7[i];
				v7[i] = v7[j];
				v7[j] = v9;
			}
		}
	}
	if (v7[0] == 88025 && v7[1] == 88028 && v7[2] == 88029 && v7[3] == 88030 && v7[4] == 88031 && v7[5] == 88032)
		return 1;
	if (v7[0] == 88026 && v7[1] == 88028 && v7[2] == 88029 && v7[3] == 88030 && v7[4] == 88031 && v7[5] == 88032)
		return 1;
	if (v7[0] == 88027 && v7[1] == 88028 && v7[2] == 88029 && v7[3] == 88030 && v7[4] == 88031 && v7[5] == 88032)
		return 1;
	if (v7[0] == 88033 && v7[1] == 88036 && v7[2] == 88037 && v7[3] == 88038 && v7[4] == 88039 && v7[5] == 88040)
		return 1;
	if (v7[0] == 88034 && v7[1] == 88036 && v7[2] == 88037 && v7[3] == 88038 && v7[4] == 88039 && v7[5] == 88040)
		return 1;
	if (v7[0] == 88035 && v7[1] == 88036 && v7[2] == 88037 && v7[3] == 88038 && v7[4] == 88039 && v7[5] == 88040)
		return 1;
	if (v7[0] == 88041 && v7[1] == 88044 && v7[2] == 88045 && v7[3] == 88046 && v7[4] == 88047 && v7[5] == 88048)
		return 1;
	if (v7[0] == 88042 && v7[1] == 88044 && v7[2] == 88045 && v7[3] == 88046 && v7[4] == 88047 && v7[5] == 88048)
		return 1;
	return v7[0] == 88043 && v7[1] == 88044 && v7[2] == 88045 && v7[3] == 88046 && v7[4] == 88047 && v7[5] == 88048;
}
BOOL UTIL::CheckSetItemNumber15(int a1, int a2, int a3, int a4, int a5, int a6)
{
	int v7[6] = {0};
	int i;
	int v9;
	int j;

	v7[0] = a1;
	v7[1] = a2;
	v7[2] = a3;
	v7[3] = a4;
	v7[4] = a5;
	v7[5] = a6;
	for (i = 0; i < 6; ++i)
	{
		for (j = i + 1; j < 6; ++j)
		{
			if (v7[i] != v7[j] && v7[i] > v7[j])
			{
				v9 = v7[i];
				v7[i] = v7[j];
				v7[j] = v9;
			}
		}
	}
	if (v7[0] == 89515 && v7[1] == 89516 && v7[2] == 89517 && v7[3] == 89518 && v7[4] == 89519 && v7[5] == 89520)
		return 1;
	if (v7[0] == 89536 && v7[1] == 89537 && v7[2] == 89538 && v7[3] == 89539 && v7[4] == 89540 && v7[5] == 89541)
		return 1;
	return v7[0] == 89557 && v7[1] == 89558 && v7[2] == 89559 && v7[3] == 89560 && v7[4] == 89561 && v7[5] == 89562;
}

BOOL UTIL::CheckSetItemNumberNXT2(int a1, int a2, int a3, int a4, int a5, int a6)
{
	int v7[6] = { 0 };
	int i;
	int v9;
	int j;

	v7[0] = a1;
	v7[1] = a2;
	v7[2] = a3;
	v7[3] = a4;
	v7[4] = a5;
	v7[5] = a6;
	for (i = 0; i < 6; ++i)
	{
		for (j = i + 1; j < 6; ++j)
		{
			if (v7[i] != v7[j] && v7[i] > v7[j])
			{
				v9 = v7[i];
				v7[i] = v7[j];
				v7[j] = v9;
			}
		}
	}
	switch (mMYINFO->mUseAvatar.aPreviousTribe)
	{
	case 0:
		if (v7[0] == 77000 && v7[1] == 77003 && v7[2] == 77004 && v7[3] == 77005 && v7[4] == 77006 && v7[5] == 77007)
			return 1;
		if (v7[0] == 77001 && v7[1] == 77003 && v7[2] == 77004 && v7[3] == 77005 && v7[4] == 77006 && v7[5] == 77007)
			return 1;
		if (v7[0] == 77002 && v7[1] == 77003 && v7[2] == 77004 && v7[3] == 77005 && v7[4] == 77006 && v7[5] == 77007)
			return 1;
		break;
	case 1:
		if (v7[0] == 77008 && v7[1] == 77011 && v7[2] == 77012 && v7[3] == 77013 && v7[4] == 77014 && v7[5] == 77015)
			return 1;
		if (v7[0] == 77009 && v7[1] == 77011 && v7[2] == 77012 && v7[3] == 77013 && v7[4] == 77014 && v7[5] == 77015)
			return 1;
		if (v7[0] == 77010 && v7[1] == 77011 && v7[2] == 77012 && v7[3] == 77013 && v7[4] == 77014 && v7[5] == 77015)
			return 1;
		break;
	case 2:
		if (v7[0] == 77016 && v7[1] == 77019 && v7[2] == 77020 && v7[3] == 77021 && v7[4] == 77022 && v7[5] == 77023)
			return 1;
		if (v7[0] == 77017 && v7[1] == 77019 && v7[2] == 77020 && v7[3] == 77021 && v7[4] == 77022 && v7[5] == 77023)
			return 1;
		if (v7[0] == 77018 && v7[1] == 77019 && v7[2] == 77020 && v7[3] == 77021 && v7[4] == 77022 && v7[5] == 77023)
			return 1;
		break;
	}
	return 0;
}

int UTIL::CheckSetItemNumberNXT(int a1, int a2, int a3, int a4, int a5, int a6)
{
	int items[6] = { a1, a2, a3, a4, a5, a6 };
	bool matched[6] = { false, false, false, false, false, false };
	int matchCount = 0;

	const int tribes[3][6] = {
		{77000, 77003, 77004, 77005, 77006, 77007},
		{77008, 77011, 77012, 77013, 77014, 77015},
		{77016, 77019, 77020, 77021, 77022, 77023} };

	const int weapons[3][3] = { {77000, 77001, 77002}, {77008, 77009, 77010}, {77016, 77017, 77018} };
	
	int tribeIndex = mMYINFO->mUseAvatar.aPreviousTribe;

	const int* currentTribe = tribes[tribeIndex];
	const int* currentWeapons = weapons[tribeIndex];

	for (int i = 0; i < 6; ++i)
	{
		for (int j = 0; j < 6; ++j)
		{
			if (items[i] == currentTribe[j] && !matched[i])
			{
				++matchCount;
				matched[i] = true;
				break;
			}
		}
	}

	for (int i = 0; i < 6; ++i)
	{
		for (int j = 0; j < 3; ++j)
		{
			if (items[i] == currentWeapons[j] && !matched[i])
			{
				++matchCount;
				matched[i] = true;
				break;
			}
		}
	}

	if (CheckSetItemNumberNXT2(a1, a2, a3, a4, a5, a6))
		matchCount = 6;

	if (matchCount >= 6)
		return 3;
	if (matchCount >= 4)
		return 2;
	if (matchCount >= 2)
		return 1;

	return 0;
}

