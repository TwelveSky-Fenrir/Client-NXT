#include "H01_Platform.h"
#include "H02_GNetwork.h"
#include "H07_GUI.h"

#include "Protocol/ZONE.h"
#include "function.h"
#include "safestring.h"
#include "itemsort99.h"

#ifdef LNW33
#include "webui/webui.h"
#endif

extern int mAttack175BossDmg;

extern void Play_FreeObject(PLAY* self2);

#define NORMAL_WORK(id) W_FUNCTION[ZCP_##id].PROC = W_##id; mWORKER->mPacketSize[ZCP_##id] = sizeof( ZC_##id );

#define ZCRECV( name ) ZC_##name *r = (ZC_##name *)&mNETWORK->mBuffer[0]

#undef wInventory

#define wSetInv( tPage, tIndex, V1, V2, V3, V4, V5, V6 ) \
mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] = V1; \
mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1] = V2; \
mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2] = V3; \
mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3] = V4; \
mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4] = V5; \
mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5] = V6;
#define wSetInvSock( tPage, tIndex, V1, V2, V3 ) \
mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0] = V1; \
mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1] = V2; \
mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2] = V3;

#define wSetInvTValue( tPage, tIndex, tValue ) wSetInv( tPage, tIndex, tValue[0], tValue[1], tValue[2], tValue[3], tValue[4], tValue[5] )
#define wSetInvSockNInv( tSlot ) wSetInvSock( mNPCUI->nPage[tSlot], mNPCUI->nIndex[tSlot], mNPCUI->uInv[tSlot][6], mNPCUI->uInv[tSlot][7], mNPCUI->uInv[tSlot][8] )
#define wInventory mMYINFO->mUseAvatar.aInventory

#define wClearInv( tPage, tIndex ) wSetInv( tPage, tIndex, 0, 0, 0, 0, 0, 0 ); wSetInvSock( tPage, tIndex, 0, 0, 0 )

void SetBuffInfo(int idx, int buffValue, int buffDuration)
{
	if (idx >= 0 && idx < MAX_AVATAR_EFFECT_SORT_NUM)
	{
		BUFF_VALUE* v = (BUFF_VALUE*)&mMYINFO->mBuffInfo.aBuff[idx][0];
		v->Value = 0;
		v->Time = 0;
	}
}

void SubBuffInfo(int idx, int buffValue)
{
	if (idx >= 0 && idx < MAX_AVATAR_EFFECT_SORT_NUM)
	{
		BUFF_VALUE* v = (BUFF_VALUE*)&mMYINFO->mBuffInfo.aBuff[idx][0];
		v->Value -= buffValue;
		if (v->Value < 1)
		{
			v->Value = 0;
			v->Time = 0;
		}
	}
}

void RemoveBuffView(int index02, int idx)
{
	if (index02 == 0)
	{
		mMYINFO->mBuffInfo.aBuff[idx][0] = 0;
		mMYINFO->mBuffInfo.aBuff[idx][1] = 0;
		mMYINFO->mElementValue[idx] = 0.0f;
	}
	mPLAY->mAVATAR_OBJECT[index02].mDATA.aEffectValueForView[idx] = 0;
}
void DecreateBuffView(int index02, int idx, int value)
{
	mPLAY->mAVATAR_OBJECT[index02].mDATA.aEffectValueForView[idx] -= value;
	if (mPLAY->mAVATAR_OBJECT[index02].mDATA.aEffectValueForView[idx] < 1)
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aEffectValueForView[idx] = 0;
}

#define USE_FIX_DEATH_DISPLAY_BUG
#ifdef USE_FIX_DEATH_DISPLAY_BUG
extern float mPLAY_mAVATAR_OBJECT_mUpdateDeathTime[1000];
#endif

#include "zlibpacket.h"
void W_REGISTER_AVATAR_RECV()
{
#ifndef USE_ZPACKET
	ZCRECV(REGISTER_AVATAR_RECV);
#else
	ZC_REGISTER_AVATAR_RECV* r = (ZC_REGISTER_AVATAR_RECV*)&tmpZUnCompress[0];
#endif

	CopyMemory(&mMYINFO->mUseAvatar, &r->tAvatarInfo, sizeof(r->tAvatarInfo));
	CopyMemory(&mMYINFO->mBuffInfo, &r->tBuffInfo, sizeof(r->tBuffInfo));

#ifdef TOURNAMENT_REGISTER
	mMYINFO_TournamentFlag = r->tTournamentFlag;
#endif

#ifdef USE_SERVER_ZONE_MOVE
	CopyMemory(&mZONEMOVEINFO->mDATA[mMYINFO->mPresentZoneNumber - 1], &r->tZoneMoveInfo, sizeof(r->tZoneMoveInfo));
#endif


	Play_FreeObject(mPLAY);

	mMAIN->mMainMode = 6;
	mMAIN->mSubMode = 0;
	mMAIN->mTicks = 0;

	if (mMYINFO->mUseAvatar.aTitle < 1)
		mMYINFO->iTribeCallType = 0;
	else if (mMYINFO->mUseAvatar.aTitle < 100)
		mMYINFO->iTribeCallType = 1;
	else if (mMYINFO->mUseAvatar.aTitle < 200)
		mMYINFO->iTribeCallType = 2;
	else if (mMYINFO->mUseAvatar.aTitle < 300)
		mMYINFO->iTribeCallType = 3;
	else if (mMYINFO->mUseAvatar.aTitle < 400)
		mMYINFO->iTribeCallType = 4;
	else
		mMYINFO->iTribeCallType = 5;
	mMYINFO->mMixSkillWaitingTime[0] = 0;
	mMYINFO->mMixSkillWaitingTime[1] = 0;
	mMYINFO->mBottleIndex = mMYINFO->mUseAvatar.aBottleIndex;
	if (mMYINFO->mMoveZoneSort == 5)
	{
		if ((mMYINFO->mNextZoneNumber == 84 || mMYINFO->mLoginPremium != 2 && mMYINFO->mUseAvatar.aPremium <= 0 && mMYINFO->mLoginPremium != 3) && !mMYINFO->mCheckSendItemPacket)
		{
			mPLAY->PROCESS_DATA_SEND_207(mMYINFO->mMoveZoneValue);
			mMYINFO->mCheckSendItemPacket = 1;
			mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
		}
	}
	else if (mMYINFO->mMoveZoneSort == 8 || mMYINFO->mMoveZoneSort == 9)
	{
		if (!mMYINFO->mCheckSendItemPacket)
		{
			mTRANSFER->T_USE_INVENTORY_ITEM_SEND(mMYINFO->mUseInventoryPage, mMYINFO->mUseInventoryIndex, mMYINFO->mMoveZoneSort);
			mMYINFO->mCheckSendItemPacket = 1;
			mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
		}
	}
	mMYINFO->CheckPlayOnlineTime();
	mMYINFO->mWarningDisplayState = 1;
}

void W_BROADCAST_WORLD_INFO()
{
#ifndef USE_ZPACKET
	ZCRECV(BROADCAST_WORLD_INFO);
#else
	ZC_BROADCAST_WORLD_INFO* r = (ZC_BROADCAST_WORLD_INFO*)&tmpZUnCompress[0];
#endif

	CopyMemory(&mPLAY->mWorldInfo, &r->tWorldInfo, sizeof(r->tWorldInfo));
	CopyMemory(&mPLAY->mTribeInfo, &r->tTribeInfo, sizeof(r->tTribeInfo));

	switch (mMYINFO->mPresentZoneNumber)
	{
	case 270:
		if (mPLAY->mWorldInfo.mZone270TypeState[0] == 1)
			mGDATA->mZONE.ChangePresentMovingZone(2);
		break;
	case 271:
		if (mPLAY->mWorldInfo.mZone270TypeState[1] == 1)
			mGDATA->mZONE.ChangePresentMovingZone(2);
		break;
	case 272:
		if (mPLAY->mWorldInfo.mZone270TypeState[2] == 1)
			mGDATA->mZONE.ChangePresentMovingZone(2);
		break;
	case 273:
		if (mPLAY->mWorldInfo.mZone270TypeState[3] == 1)
			mGDATA->mZONE.ChangePresentMovingZone(2);
		break;
	case 274:
		if (mPLAY->mWorldInfo.mZone270TypeState[4] == 1)
			mGDATA->mZONE.ChangePresentMovingZone(2);
		break;
	}
}

#pragma pack(push, 1)
typedef struct {
	BYTE tProtocol;
	int nWriteSize;
	char tBuffer[1000];
} ZC_AUTO_CHECK_ASK_SEND;
#pragma pack(pop)
#define ZCP_AUTO_CHECK_ASK_SEND 14
#define ZCS_AUTO_CHECK_ASK_SEND sizeof(ZC_AUTO_CHECK_ASK_SEND)

void W_AUTO_CHECK_ASK_SEND()
{
	ZCRECV(AUTO_CHECK_ASK_SEND);
	mAUTOCHECKUI->Set(r->nWriteSize, r->tBuffer);
}

int GetUserIdx(int tServerIndex, DWORD tUniqueNumber)
{
	int index01, index02;
	index02 = -1;
	for (index01 = 0; index01 < mPLAY->MAX_AVATAR_OBJECT; index01++)
	{
		if (mPLAY->mAVATAR_OBJECT[index01].mCheckValidState &&
			mPLAY->mAVATAR_OBJECT[index01].mServerIndex == tServerIndex &&
			mPLAY->mAVATAR_OBJECT[index01].mUniqueNumber == tUniqueNumber)
		{
			index02 = index01;
			break;
		}
	}
	return index02;
}

void W_AVATAR_ACTION_RECV()
{
	int index01;
	int index02;
	ACTION_INFO tAction;

	//#ifndef USE_ZPACKET
	ZCRECV(AVATAR_ACTION_RECV);
	//#else
	//ZC_AVATAR_ACTION_RECV* r = (ZC_AVATAR_ACTION_RECV*)&tmpZUnCompress[0];
	//#endif

	index02 = GetUserIdx(r->tServerIndex, r->tUniqueNumber);
	if (index02 == -1)
	{
		for (index01 = 0; index01 < mPLAY->MAX_AVATAR_OBJECT && mPLAY->mAVATAR_OBJECT[index01].mCheckValidState; index01++)
			;
		if (index01 != mPLAY->MAX_AVATAR_OBJECT)
		{
			mPLAY->mAVATAR_OBJECT[index01].mCheckValidState = 1;
			mPLAY->mAVATAR_OBJECT[index01].mServerIndex = r->tServerIndex;
			mPLAY->mAVATAR_OBJECT[index01].mUniqueNumber = r->tUniqueNumber;
			mPLAY->mAVATAR_OBJECT[index01].mUpdateTime = mApp->hPresentElapsedSeconds;
			CopyMemory(&mPLAY->mAVATAR_OBJECT[index01].mDATA, &r->tDATA, sizeof(OBJECT_FOR_AVATAR));
			mPLAY->mAVATAR_OBJECT[index01].InitForCreate(index01);
			mPLAY->mAVATAR_OBJECT[index01].InitForAction(index01);
			if (!index01)
			{
				mMYINFO->InitForEnterZone();
				mPLAY->InitForEnterZone();
				mMAIN->mSubMode = 3;
				mMAIN->mTicks = 0;
			}
		}
	}
	else
	{
#ifdef USE_FIX_DEATH_DISPLAY_BUG
		if (r->tDATA.aAction.aSort == 12)
		{
			mPLAY_mAVATAR_OBJECT_mUpdateDeathTime[index02] = mApp->hPresentElapsedSeconds;
		}
#endif

		if (!index02 && !mCInnerAuto->bIsAction && mMYINFO->mUseAvatar.aAutoState)
		{
			mCInnerAuto->bIsAction = 1;
			mCInnerAuto->dActionTick = GetTickCount();
		}
		mPLAY->mAVATAR_OBJECT[index02].mUpdateTime = mApp->hPresentElapsedSeconds;


		CopyMemory(&tAction, &mPLAY->mAVATAR_OBJECT[index02].mDATA.aAction, sizeof(ACTION_INFO));
		CopyMemory(&mPLAY->mAVATAR_OBJECT[index02].mDATA, &r->tDATA, sizeof(OBJECT_FOR_AVATAR));
		CopyMemory(&mPLAY->mAVATAR_OBJECT[index02].mDATA.aAction, &tAction, sizeof(ACTION_INFO));
		if (r->tCheckChangeActionState == 1)
		{
			if (mPLAY->mAVATAR_OBJECT[index02].mDATA.aAction.aSort == 11)
			{
				if (r->tDATA.aAction.aSort != 1 && r->tDATA.aAction.aSort != 12)
					return;
			}
			else if (mPLAY->mAVATAR_OBJECT[index02].mDATA.aAction.aSort == 12 && r->tDATA.aAction.aSort)
			{
				return;
			}
			CopyMemory(&mPLAY->mAVATAR_OBJECT[index02].mDATA.aAction, &r->tDATA.aAction, sizeof(ACTION_INFO));
			if (r->tDATA.aAction.aSort == 2)
			{
				if (index02)
				{
					if (r->tDATA.aAction.aType == tAction.aType && r->tDATA.aAction.aSort == tAction.aSort)
						mPLAY->mAVATAR_OBJECT[index02].mDATA.aAction.aFrame = tAction.aFrame;
				}
				else
				{
					CopyMemory(&mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, &tAction, sizeof(ACTION_INFO));
				}
			}

			mPLAY->mAVATAR_OBJECT[index02].InitForAction(index02);
			if ((r->tDATA.aAction.aSkillNumber < 139 || r->tDATA.aAction.aSkillNumber > 145) && (r->tDATA.aAction.aSkillNumber < 147 || r->tDATA.aAction.aSkillNumber > 149))
			{
				if (r->tDATA.aAction.aSkillNumber == 146)
				{
					mPLAY->mAVATAR_OBJECT[index02].mDATA.aUniqueSkillBuffTime = 60;
					if (!index02)
						mMYINFO->mUseAvatar.aUniqueSkillBuffTime = 60;
				}
				else if (r->tDATA.aAction.aSkillNumber == 150)
				{
					mPLAY->mAVATAR_OBJECT[index02].mDATA.aUniqueSkillBuffTime = 30;
					if (!index02)
						mMYINFO->mUseAvatar.aUniqueSkillBuffTime = 30;
				}
			}
			else
			{
				mPLAY->mAVATAR_OBJECT[index02].mDATA.aUniqueSkillBuffTime = 90;
				if (!index02)
					mMYINFO->mUseAvatar.aUniqueSkillBuffTime = 90;
			}
#ifdef LNW33
			if (r->tDATA.aAction.aSort == 32 && !index02)
			{
				CopyMemory(&mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation, &tAction.aLocation, sizeof(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation));
				mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = tAction.aFrame;
			}
#endif

			//#ifdef LNW33
			//if ( r->tDATA.aAction.aSort == 32 && !index02 )
			//{
			//    extern float dTime6;
			//    mPLAY->mAVATAR_OBJECT[0].Update(0, dTime6);
			//    mMAIN->ProcessForCamera();
			//}
			//#endif
		}
		else if (r->tCheckChangeActionState != 2 && r->tCheckChangeActionState == 3 && !index02)
		{
			mMYINFO->mCheckSendActionPacket = 0;
		}
	}
}

void W_AVATAR_EFFECT_VALUE_INFO()
{
	int index01, index02 = -1;

	//#ifndef USE_ZPACKET
	ZCRECV(AVATAR_EFFECT_VALUE_INFO);
	//#else
	//ZC_AVATAR_EFFECT_VALUE_INFO* r = (ZC_AVATAR_EFFECT_VALUE_INFO*)&tmpZUnCompress[0];
	//#endif

	index02 = GetUserIdx(r->tServerIndex, r->tUniqueNumber);
	if (index02 != -1)
	{
		for (index01 = 0; index01 < MAX_AVATAR_EFFECT_SORT_NUM; index01++)
		{
			if (r->tEffectValueState[index01] == 1)
			{
				if (index02 == 0)
				{
					mMYINFO->mBuffInfo.aBuff[index01][0] = r->tEffectValue[index01][0];
					mMYINFO->mBuffInfo.aBuff[index01][1] = r->tEffectValue[index01][1];
					mMYINFO->mElementValue[index01] = mApp->hPresentElapsedSeconds;
				}
				mPLAY->mAVATAR_OBJECT[index02].mDATA.aEffectValueForView[index01] = r->tEffectValue[index01][0];

				switch (index01)
				{
				case 15:
					GSOUND::Play(&mGDATA->mSOUND_05[351], 0, 100, 0);
					mPLAY->mAVATAR_OBJECT[index02].mEffect2[6].Valid = 1;
					mPLAY->mAVATAR_OBJECT[index02].mEffect2[6].Frame = 0.0f;
					break;
				case 16:
					GSOUND::Play(&mGDATA->mSOUND_05[352], 0, 100, 0);
					break;
				case 17:
					GSOUND::Play(&mGDATA->mSOUND_05[392], 0, 100, 0);
					mPLAY->mAVATAR_OBJECT[index02].bHitratePillEffect = 1;
					mPLAY->mAVATAR_OBJECT[index02].fHitratePillEffect = 0.0f;
					break;
				case 18:
					GSOUND::Play(&mGDATA->mSOUND_05[393], 0, 100, 0);
					mPLAY->mAVATAR_OBJECT[index02].bDodgePillEffect = 1;
					mPLAY->mAVATAR_OBJECT[index02].fDodgePillEffect = 0.0f;
					break;
				case 9:
					RemoveBuffView(index02, 29);
					RemoveBuffView(index02, 30);
					RemoveBuffView(index02, 31);
					RemoveBuffView(index02, 32);
					RemoveBuffView(index02, 33);
					RemoveBuffView(index02, 34);
					break;
				case 29:
					RemoveBuffView(index02, 9);
					RemoveBuffView(index02, 30);
					RemoveBuffView(index02, 31);
					RemoveBuffView(index02, 32);
					RemoveBuffView(index02, 33);
					RemoveBuffView(index02, 34);
					break;
				case 30:
					RemoveBuffView(index02, 9);
					RemoveBuffView(index02, 29);
					RemoveBuffView(index02, 31);
					RemoveBuffView(index02, 32);
					RemoveBuffView(index02, 33);
					RemoveBuffView(index02, 34);
					break;
				case 31:
					RemoveBuffView(index02, 9);
					RemoveBuffView(index02, 29);
					RemoveBuffView(index02, 30);
					RemoveBuffView(index02, 32);
					RemoveBuffView(index02, 33);
					RemoveBuffView(index02, 34);
					break;
				case 32:
					RemoveBuffView(index02, 9);
					RemoveBuffView(index02, 29);
					RemoveBuffView(index02, 30);
					RemoveBuffView(index02, 31);
					RemoveBuffView(index02, 33);
					RemoveBuffView(index02, 34);
					break;
				case 33:
					RemoveBuffView(index02, 9);
					RemoveBuffView(index02, 29);
					RemoveBuffView(index02, 30);
					RemoveBuffView(index02, 31);
					RemoveBuffView(index02, 32);
					RemoveBuffView(index02, 34);
					break;
				case 34:
					RemoveBuffView(index02, 9);
					RemoveBuffView(index02, 29);
					RemoveBuffView(index02, 30);
					RemoveBuffView(index02, 31);
					RemoveBuffView(index02, 32);
					RemoveBuffView(index02, 33);
					break;
				}
			}
			else if (r->tEffectValueState[index01] == 2)
			{
				RemoveBuffView(index02, index01);
			}
		}
	}
}

void W_AVATAR_CHANGE_INFO_1()
{
	int i, j;
	int index01, index02;
	int sIndex;
	SKILL_INFO* sInfo;
	char tString[1000];

	ZCRECV(AVATAR_CHANGE_INFO_1);

	index02 = GetUserIdx(r->tServerIndex, r->tUniqueNumber);
	if (index02 == -1)
	{
		return;
	}

#ifdef USE_GUILD_LOGO
	switch (r->tSort)
	{
	case 1001:
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aGuildMarkEffect = r->tValue01;
		for (index01 = 0; index01 < mPLAY->MAX_AVATAR_OBJECT; index01++)
		{
			if (index01 == index02) continue;
			//check guild member + set guild logo
			if (mPLAY->mAVATAR_OBJECT[index01].mCheckValidState &&
				IsMatchString(mPLAY->mAVATAR_OBJECT[index01].mDATA.aGuildName, mPLAY->mAVATAR_OBJECT[index02].mDATA.aGuildName))
			{
				mPLAY->mAVATAR_OBJECT[index01].mDATA.aGuildMarkEffect = r->tValue01;
			}
		}
		return;
#endif
	case 1:
	{
		int newLevel = r->tValue01;
		int oldLevel = mMYINFO->mUseAvatar.aLevel1;

		if (newLevel <= oldLevel)
		{
			return;
		}

		mPLAY->mAVATAR_OBJECT[index02].mDATA.aLevel1 = newLevel;
		mPLAY->mAVATAR_OBJECT[index02].mEffect2[0].Valid = 1;
		mPLAY->mAVATAR_OBJECT[index02].mEffect2[0].Frame = 0.0f;

		if (index02)
		{
			GSOUND::Play3(&mGDATA->mSOUND_05[27], mPLAY->mAVATAR_OBJECT[index02].mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
			return;
		}

#ifndef LNW33
		for (index01 = oldLevel + 1; index01 <= newLevel; ++index01)
		{
			if (index01 - 1 >= 99)
			{
				if (index01 - 1 >= 112)
					mMYINFO->mUseAvatar.aStatPoint += 30;
				else
					mMYINFO->mUseAvatar.aStatPoint += 15;
			}
			else
			{
				mMYINFO->mUseAvatar.aStatPoint += 5;
			}
			mMYINFO->mUseAvatar.aSkillPoint += mLEVEL->ReturnLevelFactor3(index01);
		}
#else
		mMYINFO->mUseAvatar.aStatPoint = r->tValue02;
		mMYINFO->mUseAvatar.aSkillPoint = r->tValue03;
#endif

		mMYINFO->mUseAvatar.aLevel1 = newLevel;
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aLifeValue = mFACTOR->GetMaxLife();
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aManaValue = mFACTOR->GetMaxMana();
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
		GSOUND::Play(&mGDATA->mSOUND_05[27], 0, 100, 1);
		mSTATUSUI->Set();
		mMYINFO->mHelpConditionEffectIndex = mHELP->ReturnHelpConditionEffectForLevelUp(mMYINFO->mUseAvatar.aPreviousTribe, mMYINFO->mUseAvatar.aLevel1);

		if (mMYINFO->mHelpConditionEffectIndex <= 0)
		{
			mMYINFO->mCheckHelpConditionEffect = 0;
		}
		else
		{
			mMYINFO->mCheckHelpConditionEffect = 1;
			GSOUND::Play(&mGDATA->mSOUND_05[207], 0, 100, 1);
		}

		mMYINFO->mCheckQuestCall = 0;
		mMYINFO->mQuestCallPostTime = mApp->hPresentElapsedSeconds - 590.0f;
		return;
	}
	case 2:
		if (!index02)
			SetBuffInfo(8, 0, 0);
		RemoveBuffView(index02, 8);
		return;
	case 3:
		if (!index02)
		{
			SetBuffInfo(9, 0, 0);
			SetBuffInfo(29, 0, 0);
			SetBuffInfo(30, 0, 0);
			SetBuffInfo(31, 0, 0);
			SetBuffInfo(32, 0, 0);
			SetBuffInfo(33, 0, 0);
			SetBuffInfo(34, 0, 0);
		}
		RemoveBuffView(index02, 29);
		RemoveBuffView(index02, 30);
		RemoveBuffView(index02, 31);
		RemoveBuffView(index02, 32);
		RemoveBuffView(index02, 33);
		RemoveBuffView(index02, 34);
		mPLAY->mAVATAR_OBJECT[index02].mEffect2[3].Valid = 1;
		mPLAY->mAVATAR_OBJECT[index02].mEffect2[3].Frame = 0.0f;
		return;
	case 4:
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aLifeValue -= r->tValue01;
		if (mPLAY->mAVATAR_OBJECT[index02].mDATA.aLifeValue < 1)
			mPLAY->mAVATAR_OBJECT[index02].mDATA.aLifeValue = 0;
		mPLAY->mAVATAR_OBJECT[index02].mEffect2[2].Valid = 1;
		mPLAY->mAVATAR_OBJECT[index02].mEffect2[2].Frame = 0.0f;
		return;
	case 5:
		if (!index02)
			SubBuffInfo(9, r->tValue01);
		DecreateBuffView(index02, 9, r->tValue01);
		return;
	case 6:
		if (!index02)
			SubBuffInfo(9, r->tValue01);
		DecreateBuffView(index02, 9, r->tValue01);
		return;
	case 7:
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aDuelState[0] = r->tValue01;
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aDuelState[1] = r->tValue02;
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aDuelState[2] = r->tValue03;
		return;
	case 8:
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aLifeValue += r->tValue01;
		mPLAY->mAVATAR_OBJECT[index02].mEffect2[4].Valid = 1;
		mPLAY->mAVATAR_OBJECT[index02].mEffect2[4].Frame = 0.0f;
		return;
	case 9:
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aManaValue += r->tValue01;
		mPLAY->mAVATAR_OBJECT[index02].mEffect2[5].Valid = 1;
		mPLAY->mAVATAR_OBJECT[index02].mEffect2[5].Frame = 0.0f;
		return;
	case 10:
		mPLAY->mAVATAR_OBJECT[index02].mEffect2[7].Valid = 1;
		mPLAY->mAVATAR_OBJECT[index02].mEffect2[7].Frame = 0.0f;
		return;
	case 11:
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aRebirthNum = 0;
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aLevel2 = r->tValue01;
		mPLAY->mAVATAR_OBJECT[index02].mEffect2[0].Valid = 1;
		mPLAY->mAVATAR_OBJECT[index02].mEffect2[0].Frame = 0.0f;
		if (index02)
		{
			GSOUND::Play3(&mGDATA->mSOUND_05[27], mPLAY->mAVATAR_OBJECT[index02].mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
		}
		else
		{
			mMYINFO->mUseAvatar.aRebirthNum = 0;
			mMYINFO->mUseAvatar.aSkillPoint = r->tValue02;
			mMYINFO->mUseAvatar.aExp2 = 0;
			mMYINFO->mUseAvatar.aLevel2 = r->tValue01;
			mPLAY->mAVATAR_OBJECT[index02].mDATA.aLifeValue = mFACTOR->GetMaxLife();
			mPLAY->mAVATAR_OBJECT[index02].mDATA.aManaValue = mFACTOR->GetMaxMana();
			GSOUND::Play(&mGDATA->mSOUND_05[27], 0, 100, 1);
			if (mMYINFO->mPresentZoneNumber == 85)
			{
				if (mMYINFO->mUseAvatar.aLevel2 > 11)
					mPLAY->ReturnToBonSung(0);
			}
			else if (mMYINFO->mPresentZoneNumber == 196 && mMYINFO->mUseAvatar.aLevel2 > 0)
			{
				mPLAY->ReturnToBonSung(0);
			}
		}
		return;
	case 12:
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aAnimalNumber = r->tValue01;
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aAction.aFrame = 0.0f;
		if (!index02)
		{
			mPLAY->mAVATAR_OBJECT[index02].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
			if (mPLAY->mAVATAR_OBJECT[index02].mDATA.aLifeValue > mFACTOR->GetMaxLife())
				mPLAY->mAVATAR_OBJECT[index02].mDATA.aLifeValue = mFACTOR->GetMaxLife();
			mPLAY->mAVATAR_OBJECT[index02].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
			if (mPLAY->mAVATAR_OBJECT[index02].mDATA.aManaValue > mFACTOR->GetMaxMana())
				mPLAY->mAVATAR_OBJECT[index02].mDATA.aManaValue = mFACTOR->GetMaxMana();
		}
		return;
	case 13:
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aAnimalNumber = 0;
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aAction.aFrame = 0.0f;
		if (!index02)
		{
			mPLAY->mAVATAR_OBJECT[index02].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
			if (mPLAY->mAVATAR_OBJECT[index02].mDATA.aLifeValue > mFACTOR->GetMaxLife())
				mPLAY->mAVATAR_OBJECT[index02].mDATA.aLifeValue = mFACTOR->GetMaxLife();
			mPLAY->mAVATAR_OBJECT[index02].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
			if (mPLAY->mAVATAR_OBJECT[index02].mDATA.aManaValue > mFACTOR->GetMaxMana())
				mPLAY->mAVATAR_OBJECT[index02].mDATA.aManaValue = mFACTOR->GetMaxMana();
		}
		return;
	case 14:
		if (index02)
		{
			mPLAY->mAVATAR_OBJECT[index02].mDATA.aKillOtherTribe = r->tValue01;
			mPLAY->mAVATAR_OBJECT[index02].mDATA.aRebirthNum = r->tValue02;
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[1].Valid = 1;
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[1].Frame = 0.0f;
			GSOUND::Play3(&mGDATA->mSOUND_05[361], mPLAY->mAVATAR_OBJECT[index02].mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
			return;
		}
		mMYINFO->mUseAvatar.aExp2 = 0;
		mMYINFO->mUseAvatar.aKillOtherTribe = r->tValue01;
		mMYINFO->mUseAvatar.aRebirthNum = r->tValue02;
		mMYINFO->mUseAvatar.aZone241Time = r->tValue03;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe = r->tValue01;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aRebirthNum = r->tValue02;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = mFACTOR->GetMaxLife();
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aManaValue = mFACTOR->GetMaxMana();
		mPLAY->mAVATAR_OBJECT[index02].mEffect2[1].Valid = 1;
		mPLAY->mAVATAR_OBJECT[index02].mEffect2[1].Frame = 0.0f;
		GSOUND::Play(&mGDATA->mSOUND_05[361], 0, 100, 1);
		if (mMYINFO->mUseAvatar.aRebirthNum == 12)
		{
			sprintf(tString, "%s %s", mMYINFO->mUseAvatar.aName, mMESSAGE->Return(1583));
			mTRANSFER->T_GENERAL_NOTICE_SEND(tString);
		}
		return;
	case 16:
	case 17:
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aCostumeNumber = r->tValue01;
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
		if (mPLAY->mAVATAR_OBJECT[index02].mDATA.aLifeValue > mFACTOR->GetMaxLife())
			mPLAY->mAVATAR_OBJECT[index02].mDATA.aLifeValue = mFACTOR->GetMaxLife();
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
		if (mPLAY->mAVATAR_OBJECT[index02].mDATA.aManaValue > mFACTOR->GetMaxMana())
			mPLAY->mAVATAR_OBJECT[index02].mDATA.aManaValue = mFACTOR->GetMaxMana();
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aAction.aFrame = 0.0f;
		return;
	case 18:
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aTitle = r->tValue01;
		return;
	case 22:
		if (index02 == 0)
		{
			switch (r->tValue01)
			{
			case 0:
				SetBuffInfo(8, 0, 0);
				break;
			case 1:
				SetBuffInfo(4, 0, 0);
				SetBuffInfo(6, 0, 0);
				break;
			case 2:
				SetBuffInfo(1, 0, 0);
				break;
			case 3:
				SetBuffInfo(0, 0, 0);
				break;
			case 4:
				SetBuffInfo(3, 0, 0);
				SetBuffInfo(7, 0, 0);
				break;
			case 5:
				SetBuffInfo(9, 0, 0);
				SetBuffInfo(29, 0, 0);
				SetBuffInfo(30, 0, 0);
				SetBuffInfo(31, 0, 0);
				SetBuffInfo(32, 0, 0);
				SetBuffInfo(33, 0, 0);
				SetBuffInfo(34, 0, 0);
				break;
			case 6:
				SetBuffInfo(10, 0, 0);
				break;
			case 7:
				SetBuffInfo(11, 0, 0);
				break;
			case 8:
				SetBuffInfo(12, 0, 0);
				break;
			case 9:
				SetBuffInfo(13, 0, 0);
				break;
			case 10:
				SetBuffInfo(14, 0, 0);
				break;
			default:
				return;
			}
		}
		switch (r->tValue01)
		{
		case 0:
			mPLAY->mAVATAR_OBJECT[index02].mDATA.aEffectValueForView[8] = 0;
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[3].Valid = 1;
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[3].Frame = 0.0f;
			break;
		case 1:
			mPLAY->mAVATAR_OBJECT[index02].mDATA.aEffectValueForView[4] = 0;
			mPLAY->mAVATAR_OBJECT[index02].mDATA.aEffectValueForView[6] = 0;
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[3].Valid = 1;
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[3].Frame = 0.0f;
			break;
		case 2:
			mPLAY->mAVATAR_OBJECT[index02].mDATA.aEffectValueForView[1] = 0;
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[3].Valid = 1;
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[3].Frame = 0.0f;
			break;
		case 3:
			mPLAY->mAVATAR_OBJECT[index02].mDATA.aEffectValueForView[0] = 0;
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[3].Valid = 1;
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[3].Frame = 0.0f;
			break;
		case 4:
			mPLAY->mAVATAR_OBJECT[index02].mDATA.aEffectValueForView[3] = 0;
			mPLAY->mAVATAR_OBJECT[index02].mDATA.aEffectValueForView[7] = 0;
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[3].Valid = 1;
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[3].Frame = 0.0f;
			break;
		case 5:
			RemoveBuffView(index02, 9);
			RemoveBuffView(index02, 29);
			RemoveBuffView(index02, 30);
			RemoveBuffView(index02, 31);
			RemoveBuffView(index02, 32);
			RemoveBuffView(index02, 33);
			RemoveBuffView(index02, 34);
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[3].Valid = 1;
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[3].Frame = 0.0f;
			break;
		case 6:
			RemoveBuffView(index02, 10);
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[3].Valid = 1;
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[3].Frame = 0.0f;
			break;
		case 7:
			RemoveBuffView(index02, 11);
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[3].Valid = 1;
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[3].Frame = 0.0f;
			break;
		case 8:
			RemoveBuffView(index02, 12);
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[3].Valid = 1;
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[3].Frame = 0.0f;
			break;
		case 9:
			RemoveBuffView(index02, 13);
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[3].Valid = 1;
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[3].Frame = 0.0f;
			break;
		case 10:
			RemoveBuffView(index02, 14);
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[3].Valid = 1;
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[3].Frame = 0.0f;
			break;
		default:
			return;
		}
		return;
	case 23:
		if (!index02)
			mMYINFO->mUseAvatar.aLogoutInfo[5] = 0;
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aManaValue = 0;
		return;
	case 24:
		if (!index02)
			mMYINFO->mUseAvatar.aLogoutInfo[4] = r->tValue01;
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aLifeValue = r->tValue01;
		return;
	case 25:
		if (!index02)
			mMYINFO->mUseAvatar.aLogoutInfo[5] = r->tValue01;
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aManaValue = r->tValue01;
		return;
	case 26:
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aAnimalAbsorbState = r->tValue01;
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aAction.aFrame = 0.0f;
		if (!index02)
		{
			mPLAY->mAVATAR_OBJECT[index02].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
			mPLAY->mAVATAR_OBJECT[index02].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
			if (mPLAY->mAVATAR_OBJECT[index02].mDATA.aLifeValue > mFACTOR->GetMaxLife())
				mPLAY->mAVATAR_OBJECT[index02].mDATA.aLifeValue = mFACTOR->GetMaxLife();
			mPLAY->mAVATAR_OBJECT[index02].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
			if (mPLAY->mAVATAR_OBJECT[index02].mDATA.aManaValue > mFACTOR->GetMaxMana())
				mPLAY->mAVATAR_OBJECT[index02].mDATA.aManaValue = mFACTOR->GetMaxMana();
		}
		return;
	case 27:
		if (index02)
		{
			mPLAY->mAVATAR_OBJECT[index02].mDATA.aRebirthNum = r->tValue01;
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[1].Valid = 1;
			mPLAY->mAVATAR_OBJECT[index02].mEffect2[1].Frame = 0.0f;
			GSOUND::Play3(&mGDATA->mSOUND_05[361], mPLAY->mAVATAR_OBJECT[index02].mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
			return;
		}
		mMYINFO->mUseAvatar.aRebirthNum = r->tValue01;
		mMYINFO->mUseAvatar.aZone241Time = r->tValue02;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aRebirthNum = r->tValue01;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = mFACTOR->GetMaxLife();
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aManaValue = mFACTOR->GetMaxMana();
		mPLAY->mAVATAR_OBJECT[index02].mEffect2[1].Valid = 1;
		mPLAY->mAVATAR_OBJECT[index02].mEffect2[1].Frame = 0.0f;
		GSOUND::Play(&mGDATA->mSOUND_05[361], 0, 100, 1);
		if (mMYINFO->mUseAvatar.aRebirthNum == 12)
		{
			sprintf(tString, "%s %s", mMYINFO->mUseAvatar.aName, mMESSAGE->Return(1583));
			mTRANSFER->T_GENERAL_NOTICE_SEND(tString);
		}
		return;
	case 28:
		mPLAY->mAVATAR_OBJECT[index02].mDATA.unk_624 = r->tValue01;
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aAction.aFrame = 0.0f;
		return;
	case 29:
		mPLAY->mAVATAR_OBJECT[index02].mDATA.unk_625 = r->tValue01;
		return;
	case 30:
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aUniqueSkillNumber = r->tValue01;
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aUniqueSkillBuffTime = r->tValue02;
		if (index02)
			return;
		if (r->tValue01)
		{
			if (r->tValue03 > -1)
			{
				sIndex = r->tValue01 - 91254;
				sInfo = mSKILL->Search(sIndex);
				if (!sInfo)
					return;
				mMYINFO->mUseAvatar.aSkill[r->tValue03][0] = sIndex;
				mMYINFO->mUseAvatar.aSkill[r->tValue03][1] = sInfo->sLearnSkillPoint;
				mBASICUI->Insert1(mMESSAGE->Return(2429));
			}
		}
		else if (r->tValue03 > -1)
		{
			for (i = 0; i < MAX_HOT_KEY_PAGE; i++)
			{
				for (j = 0; j < MAX_HOT_KEY_NUM; j++)
				{
					if (mMYINFO->mUseAvatar.aSkill[r->tValue03][0] == mMYINFO->mUseAvatar.aHotKey[i][j][0])
					{
						mMYINFO->mUseAvatar.aHotKey[i][j][0] = 0;
						mMYINFO->mUseAvatar.aHotKey[i][j][1] = 0;
						mMYINFO->mUseAvatar.aHotKey[i][j][2] = 0;
						break;
					}
				}
			}
			mMYINFO->mUseAvatar.aSkill[r->tValue03][0] = 0;
			mMYINFO->mUseAvatar.aSkill[r->tValue03][1] = 0;
			mBASICUI->Insert1(mMESSAGE->Return(2428));
		}
		mMYINFO->mUseAvatar.aUniqueSkill = r->tValue01;
		mMYINFO->mUseAvatar.aUniqueSkillBuffTime = r->tValue02;
		break;
	case 31:
		if (!index02)
		{
			SubBuffInfo(29, r->tValue01);
		}
		DecreateBuffView(index02, 29, r->tValue01);
		return;
	case 32:
		if (!index02)
		{
			SubBuffInfo(30, r->tValue01);
		}
		DecreateBuffView(index02, 30, r->tValue01);
		return;
	case 33:
		if (!index02)
		{
			SubBuffInfo(31, r->tValue01);
		}
		DecreateBuffView(index02, 31, r->tValue01);
		return;
	case 34:
		if (!index02)
		{
			SubBuffInfo(32, r->tValue01);
		}
		DecreateBuffView(index02, 32, r->tValue01);
		return;
	case 35:
		if (!index02)
		{
			SubBuffInfo(33, r->tValue01);
		}
		DecreateBuffView(index02, 33, r->tValue01);
		return;
	case 36:
		if (!index02)
		{
			SubBuffInfo(34, r->tValue01);
		}
		DecreateBuffView(index02, 34, r->tValue01);
		return;
	case 37:
	case 38:
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aStellarCoreNumber = r->tValue01;
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
		if (mPLAY->mAVATAR_OBJECT[index02].mDATA.aLifeValue > mFACTOR->GetMaxLife())
			mPLAY->mAVATAR_OBJECT[index02].mDATA.aLifeValue = mFACTOR->GetMaxLife();
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
		if (mPLAY->mAVATAR_OBJECT[index02].mDATA.aManaValue > mFACTOR->GetMaxMana())
			mPLAY->mAVATAR_OBJECT[index02].mDATA.aManaValue = mFACTOR->GetMaxMana();
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aAction.aFrame = 0.0f;
		return;
	}
}

void W_MONSTER_ACTION_RECV()
{
	MONSTER_INFO* tMONSTER_INFO;
	int index01;
	int index02;
	ACTION_INFO tAction;

	//#ifndef USE_ZPACKET
	ZCRECV(MONSTER_ACTION_RECV);
	//#else
	//ZC_MONSTER_ACTION_RECV* r = (ZC_MONSTER_ACTION_RECV*)&tmpZUnCompress[0];
	//#endif

	index02 = -1;
	for (index01 = 0; index01 < mPLAY->MAX_MONSTER_OBJECT; ++index01)
	{
		if (mPLAY->mMONSTER_OBJECT[index01].mCheckValidState && mPLAY->mMONSTER_OBJECT[index01].mIndex == r->tServerIndex && mPLAY->mMONSTER_OBJECT[index01].mUniqueNumber == r->tUniqueNumber)
		{
			index02 = index01;
			break;
		}
	}
	if (index02 == -1)
	{
		for (index01 = 0; index01 < mPLAY->MAX_MONSTER_OBJECT && mPLAY->mMONSTER_OBJECT[index01].mCheckValidState; ++index01)
			;
		if (index01 != mPLAY->MAX_MONSTER_OBJECT)
		{
			tMONSTER_INFO = mMONSTER->Search(r->tDATA.mIndex);
			if (tMONSTER_INFO)
			{
				mPLAY->mMONSTER_OBJECT[index01].mCheckValidState = 1;
				mPLAY->mMONSTER_OBJECT[index01].mIndex = r->tServerIndex;
				mPLAY->mMONSTER_OBJECT[index01].mUniqueNumber = r->tUniqueNumber;
				mPLAY->mMONSTER_OBJECT[index01].mUpdateTime = mApp->hPresentElapsedSeconds;
				CopyMemory(&mPLAY->mMONSTER_OBJECT[index01].mDATA, &r->tDATA, sizeof(r->tDATA));
				mPLAY->mMONSTER_OBJECT[index01].mMONSTER_INFO = tMONSTER_INFO;
				mPLAY->mMONSTER_OBJECT[index01].mRadiusForSize = sqrtf((float)(tMONSTER_INFO->mSize[0] * tMONSTER_INFO->mSize[0] + tMONSTER_INFO->mSize[2] * tMONSTER_INFO->mSize[2])) * 0.5f;
				mPLAY->mMONSTER_OBJECT[index01].InitForCreate(index01);
				mPLAY->mMONSTER_OBJECT[index01].InitForAction(index01);
			}
		}
	}
	else
	{
		mPLAY->mMONSTER_OBJECT[index02].mUpdateTime = mApp->hPresentElapsedSeconds;
		CopyMemory(&tAction, &mPLAY->mMONSTER_OBJECT[index02].mDATA.mAction, sizeof(tAction));
		CopyMemory(&mPLAY->mMONSTER_OBJECT[index02].mDATA, &r->tDATA, sizeof(r->tDATA));
		CopyMemory(&mPLAY->mMONSTER_OBJECT[index02].mDATA.mAction, &tAction, sizeof(tAction));
		if (r->tCheckChangeActionState == 1)
		{
			CopyMemory(&mPLAY->mMONSTER_OBJECT[index02].mDATA.mAction, &r->tDATA.mAction, sizeof(tAction));
			mPLAY->mMONSTER_OBJECT[index02].InitForAction(index02);
		}
	}
}

void W_ITEM_ACTION_RECV()
{
	ITEM_INFO* tITEM_INFO;
	int index01;
	int index02;

	//#ifndef USE_ZPACKET
	ZCRECV(ITEM_ACTION_RECV);
	//#else
	//ZC_ITEM_ACTION_RECV* r = (ZC_ITEM_ACTION_RECV*)&tmpZUnCompress[0];
	//#endif

	index02 = -1;
	for (index01 = 0; index01 < mPLAY->MAX_ITEM_OBJECT; ++index01)
	{
		if (mPLAY->mITEM_OBJECT[index01].mCheckValidState && mPLAY->mITEM_OBJECT[index01].mServerIndex == r->tServerIndex && mPLAY->mITEM_OBJECT[index01].mUniqueNumber == r->tUniqueNumber)
		{
			index02 = index01;
			break;
		}
	}
	if (index02 == -1)
	{
		for (index01 = 0; index01 < mPLAY->MAX_ITEM_OBJECT && mPLAY->mITEM_OBJECT[index01].mCheckValidState; ++index01)
			;
		if (index01 != mPLAY->MAX_ITEM_OBJECT && r->tCheckChangeActionState != 3)
		{
			tITEM_INFO = mITEM->Search(r->tDATA.iIndex);
			if (tITEM_INFO)
			{
				mPLAY->mITEM_OBJECT[index01].mCheckValidState = 1;
				mPLAY->mITEM_OBJECT[index01].mServerIndex = r->tServerIndex;
				mPLAY->mITEM_OBJECT[index01].mUniqueNumber = r->tUniqueNumber;
				mPLAY->mITEM_OBJECT[index01].mUpdateTime = mApp->hPresentElapsedSeconds;
				CopyMemory(&mPLAY->mITEM_OBJECT[index01].mDATA, &r->tDATA, sizeof(r->tDATA));
				mPLAY->mITEM_OBJECT[index01].mITEM_INFO = tITEM_INFO;
				mPLAY->mITEM_OBJECT[index01].InitForCreate(index01);
			}
		}
	}
	else if (r->tCheckChangeActionState == 3)
	{
		mPLAY->mITEM_OBJECT[index02].Free();
	}
	else
	{
		mPLAY->mITEM_OBJECT[index02].mUpdateTime = mApp->hPresentElapsedSeconds;
		CopyMemory(&mPLAY->mITEM_OBJECT[index02].mDATA, &r->tDATA, sizeof(r->tDATA));
	}
}

void W_DEPUTY_PSHOP_ACTION_RECV()
{
	int index01, index02 = -1;

	ZCRECV(DEPUTY_PSHOP_ACTION_RECV);

	for (index01 = 0; index01 < mPLAY->MAX_DEPUTY_PSHOP; ++index01)
	{
		if (mPLAY->mDEPUTY_PSHOP[index01].mCheckValidState && mPLAY->mDEPUTY_PSHOP[index01].mServerIndex == r->tServerIndex && mPLAY->mDEPUTY_PSHOP[index01].mUniqueNumber == r->tUniqueNumber)
		{
			index02 = index01;
			break;
		}
	}
	if (index02 == -1)
	{
		for (index01 = 0; index01 < mPLAY->MAX_DEPUTY_PSHOP && mPLAY->mDEPUTY_PSHOP[index01].mCheckValidState; ++index01)
			;
		if (index01 != mPLAY->MAX_DEPUTY_PSHOP && r->tCheckChangeActionState == 2)
		{
			mPLAY->mDEPUTY_PSHOP[index01].mCheckValidState = 1;
			mPLAY->mDEPUTY_PSHOP[index01].mServerIndex = r->tServerIndex;
			mPLAY->mDEPUTY_PSHOP[index01].mUniqueNumber = r->tUniqueNumber;
			mPLAY->mDEPUTY_PSHOP[index01].mLastUpdate = mApp->hPresentElapsedSeconds;
			CopyMemory(&mPLAY->mDEPUTY_PSHOP[index01].mInfo, &r->tProxyObject, sizeof(r->tProxyObject));
		}
	}
	else if (r->tCheckChangeActionState == 2)
	{
		mPLAY->mDEPUTY_PSHOP[index02].mLastUpdate = mApp->hPresentElapsedSeconds;
		CopyMemory(&mPLAY->mDEPUTY_PSHOP[index02].mInfo, &r->tProxyObject, sizeof(r->tProxyObject));
	}
	else if (r->tCheckChangeActionState == 3)
	{
		mPLAY->mDEPUTY_PSHOP[index02].Free();
		if (mMYINFO->mSelectObjSort == 7 && mMYINFO->mSelectObjIndex == index02)
		{
			mMYINFO->mSelectObjSort = 0;
			if (mPSHOPUI->mActive && mINVENUI->mActive)
			{
				mPSHOPUI->Off();
				mINVENUI->Off();
				//mBASICUI->Insert1(2054);
			}
		}
	}
}

void bprintf(char* txt) { mBASICUI->Insert1(txt); }
#define bsprintf( fmt, ... ) sprintf( tString, fmt, __VA_ARGS__ ); mBASICUI->Insert1( tString )
#define bcsprintf( color, fmt, ... ) sprintf( tString, fmt, __VA_ARGS__ ); mBASICUI->Insert1( tString, color )

void W_GENERAL_NOTICE_RECV()
{
	ZCRECV(GENERAL_NOTICE_RECV);
	mBOARDUI->Set(0, 0, r->tContent, aEmptyChar);
	bprintf(r->tContent);
}

void W_PROCESS_ATTACK_RECV()
{
	ZCRECV(PROCESS_ATTACK_RECV);
	mPLAY->ProcessForAttackResult(&r->tAttackInfo);
}

void W_AVATAR_CHANGE_INFO_2()
{
	char tString[1000] = { 0, };
	int tAnimalIndex;
	ZCRECV(AVATAR_CHANGE_INFO_2);

	//printf("%d: r->tValue = %d\n", r->tSort, r->tValue);

	switch (r->tSort)
	{
	case S901PET_EXP_EVENT_MESSAGE:
		mMYINFO_PetExp = r->tValue;
		return;
	case S902MOUNT_EXP_EVENT_MESSAGE:
		mMYINFO_MountExp = r->tValue;
		return;
	case S903LOGIN_FROM_ANOTHER:
		mMBOXUI->Set(110, "", "You have logged in from another location.");
		return;
	case S904UPDATE_HERO_POINT:
		mMYINFO_HeroPoint = r->tValue;
		return;
	case S905UPDATE_WAR_POINT:
		mMYINFO->mUseAvatar.aWarPoint = r->tValue;
		return;
	case 300:
		mMYINFO->mUseAvatar.aBloodCoin = r->tValue;
		return;
#ifdef LNW33
	case 400:
		mWebUI.callJS("ShowSkullAnimation()");
		return;
#endif
	case 401:
		mMYINFO->mUseAvatar.aPopUpKillAvt = r->tValue;
		mMYINFO->mUseAvatar.aPopUpKillMonster = r->tValue2;
		return;
	case 402:
		mMYINFO->mUseAvatar.aPopUpKillAvtWar = r->tValue;
		return;
	case 403:
		//mMYINFO->mUseAvatar.aPopUpKillAvtWar = r->tValue;
		return;
	case S001CHARACTER_EXP:
		mBASICUI->Insert1(219);
		break;
	case S002STATE_BONUS_POINT:
		mMYINFO->mUseAvatar.aStatPoint = r->tValue;
		break;
	case S003CONTRIBUTION_POINT:
		mMYINFO->mUseAvatar.aKillOtherTribe = r->tValue;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe = r->tValue;
		break;
	case S004DOUBLE_PVP_CP:
		mMYINFO->mUseAvatar.aDoubleKillNumTime = r->tValue;
		break;
	case S005DOUBLE_PVP_EXP:
		mMYINFO->mUseAvatar.aDoubleKillExpTime = r->tValue;
		break;
	case S006TEACH_POINT:
		mMYINFO->mUseAvatar.aTeacherPoint = r->tValue;
		break;
	case S007CHARACTER_EXP1_DECREASE:
		mMYINFO->mUseAvatar.aExp1 = r->tValue;
		break;
	case S008PROTECT_DEATH:
		mMYINFO->mUseAvatar.aProtectForDeath = r->tValue;
		mBASICUI->Insert1(691);
		break;
	case S009VISIBLES_TATE:
		mMYINFO->mUseAvatar.aVisibleState = r->tValue;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aVisibleState = r->tValue;
		break;
	case S010CHARACTER_HP:
		mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = r->tValue;
		break;
	case S011CHARACTER_MP:
		mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue = r->tValue;
		break;
	case S012PET_ACTIVITY:
		mMYINFO->mUseAvatar.aEquip[EPET][1] = r->tValue;
		break;
	case S013CHARACTER_EXP1_2:
		mMYINFO->mUseAvatar.aExp1 = r->tValue;
		break;
	case S014PET_EXP:
		mMYINFO->mUseAvatar.aEquip[EPET][2] = r->tValue;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aEquipForView[EPET][1] = r->tValue;
		break;
	case S015PROTECT_ITEM:
		mMYINFO->mUseAvatar.aProtectForDestroy = r->tValue;
		GSOUND::Play(&mGDATA->mSOUND_05[189], 0, 100, 1);
		mBASICUI->Insert1(654);
		break;
	case S016PLAYTIME2:
		++mMYINFO->mUseAvatar.aPlayTime1;
		mMYINFO->mUseAvatar.aPlayTime2 = r->tValue;
		++mMYINFO->mUseAvatar.aPlayTimeEvent;
		break;
	case S017DOUBLE_EXP_TIME:
		mMYINFO->mUseAvatar.aDoubleExpTime1 = r->tValue;
		break;
	case S018ZONE_101_TIME:
		mMYINFO->mUseAvatar.aZone101Time = r->tValue;
		if (!r->tValue)
			mPLAY->ReturnToBonSung(0);
		break;
	case S019MONEY:
		mMYINFO->mUseAvatar.aMoney = r->tValue;
		break;
	case S020DOUBLE_EXP_TIME1_112:
		mMYINFO->mUseAvatar.aFightingGodForDestroy = r->tValue;
		break;
	case S021ZONE_125_TIME:
		mMYINFO->mUseAvatar.aZone125Time = r->tValue;
		if (!r->tValue)
			mPLAY->ReturnToBonSung(0);
		break;
	case S022ZONE_126_TIME:
		mMYINFO->mUseAvatar.aZone126Time = r->tValue;
		if (!r->tValue && mMYINFO->mUseAvatar.aPremium <= 0)
			mPLAY->ReturnToBonSung(0);
		break;
	case S023MONEY:
	case S045MONEY_SHOW_MESSAGE2:
		mMYINFO->mUseAvatar.aMoney += r->tValue;
		bsprintf("(%d)%s", r->tValue, mMESSAGE->Return(634));
		break;
	case S024CHARACTER_EXP2:
		mMYINFO->mUseAvatar.aExp2 = r->tValue;
		break;
	case S025MONEY_FROM_MONEY_BAG:
		mMYINFO->mUseAvatar.aMoney += r->tValue;
		bsprintf("(%d)%s", r->tValue, mMESSAGE->Return(891));
		break;
	case S026ANIMAL_RIDE_TIME:
		mMYINFO->mUseAvatar.aAnimalTime = r->tValue;
		if (!r->tValue && mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber)
			mANIMALUI->Down(0);
		break;
	case S027LUCKY_DROP:
		mMYINFO->mUseAvatar.aDropItemTime = r->tValue;
		break;
	case S028LUCKY_COMBINE:
		mMYINFO->mUseAvatar.aAddItemValue = r->tValue;
		mBASICUI->Insert1(988);
		break;
	case S029LUCKY_UPGRADE:
		mMYINFO->mUseAvatar.aHighItemValue = r->tValue;
		mBASICUI->Insert1(989);
		break;
	case S030EXTINCTION_SCROLL:
		mMYINFO->mUseAvatar.aDoubleKillNumTime2 = r->tValue;
		break;
	case S031PROTECT_HALO:
		mMYINFO->mUseAvatar.aProtectForHalo = r->tValue;
		GSOUND::Play(&mGDATA->mSOUND_05[189], 0, 100, 1);
		mBASICUI->Insert1(1185);
		break;
	case S032SILVER_PLATE_SCROLL:
		mMYINFO->mUseAvatar.aSilverTime = r->tValue;
		if (!r->tValue)
		{
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
			if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue > mFACTOR->GetMaxLife())
				mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = mFACTOR->GetMaxLife();
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
			if (mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue > mFACTOR->GetMaxMana())
				mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue = mFACTOR->GetMaxMana();
		}
		break;
	case 33:
		mMYINFO->mUseAvatar.aZone234Time = r->tValue;
		if (!r->tValue)
			mPLAY->ReturnToBonSung(0);
		break;
	case 34:
		mMYINFO->mUseAvatar.aZone235Time = r->tValue;
		if (!r->tValue)
			mPLAY->ReturnToBonSung(0);
		break;
	case 35:
		mMYINFO->mUseAvatar.aZone236Time = r->tValue;
		if (!r->tValue)
			mPLAY->ReturnToBonSung(0);
		break;
	case 36:
		mMYINFO->mUseAvatar.aZone237Time = r->tValue;
		if (!r->tValue)
			mPLAY->ReturnToBonSung(0);
		break;
	case 37:
		mMYINFO->mUseAvatar.aZone238Time = r->tValue;
		if (!r->tValue)
			mPLAY->ReturnToBonSung(0);
		break;
	case 38:
		mMYINFO->mUseAvatar.aZone239Time = r->tValue;
		if (!r->tValue)
			mPLAY->ReturnToBonSung(0);
		break;
	case 39:
		mMYINFO->mUseAvatar.aZone240Time = r->tValue;
		if (!r->tValue)
			mPLAY->ReturnToBonSung(0);
		break;
	case 40:
		mMYINFO->mUseAvatar.aGoldTime = r->tValue;
		if (!r->tValue)
		{
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
			if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue > mFACTOR->GetMaxLife())
				mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = mFACTOR->GetMaxLife();
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
			if (mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue > mFACTOR->GetMaxMana())
				mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue = mFACTOR->GetMaxMana();
		}
		break;
	case 41:
		mMYINFO->mUseAvatar.aPlayTime3 = r->tValue;
		break;
	case 42:
		mMYINFO->mUseAvatar.aBuffX2Time = r->tValue;
		break;
	case 43:
		mMYINFO->mUseAvatar.aDoubleExpTime2 = r->tValue;
		break;
	case 44:
		mMYINFO->mUseAvatar.aPetExpX2Time = r->tValue;
		break;
	case 46:
		mMYINFO->mUseAvatar.aDmgBoost = r->tValue;
		break;
	case 47:
		mMYINFO->mUseAvatar.aHPBoost = r->tValue;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
		if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue > mFACTOR->GetMaxLife())
			mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = mFACTOR->GetMaxLife();
		break;
	case 48:
		mMYINFO->mUseAvatar.aCriBoost = r->tValue;
		break;
	case 49:
		mMYINFO->mMaWhangGungTime = r->tValue;
		sprintf(tString, "%s (%d)%s", mZONENAME->Return(84), mMYINFO->mMaWhangGungTime, mMESSAGE->Return(1479));
		mBOARDUI->Set(1, 0, tString, aEmptyChar);
		mBASICUI->Insert1(tString);
		if (r->tValue <= 0)
			mPLAY->ReturnToBonSung(0);
		break;
	case 50:
		mBASICUI->Insert1("(mosterKill: %d)", r->tValue);
		break;
	case 54:
		mMYINFO->mUseAvatar.aTimeEffectTime = r->tValue;
		if (mMYINFO->mUserSort > 0)
		{
			mBASICUI->Insert1("TimeEffectTime:%d", mMYINFO->mUseAvatar.aTimeEffectTime);
		}
		break;
	case 55:
		if (r->tValue == -1)
		{
			switch (mMYINFO->mUseAvatar.aSelectTimeEffectType)
			{
			case 0:
				mBASICUI->Insert1(1888);
				break;
			case 1:
				mBASICUI->Insert1(1707);
				break;
			case 2:
				mBASICUI->Insert1(1708);
				break;
			case 3:
				mBASICUI->Insert1(1709);
				break;
			case 4:
				mBASICUI->Insert1(1710);
				break;
			case 5:
				mBASICUI->Insert1(2228);
				break;
			default:
				return;
			}
		}
		else
		{
			mMYINFO->mUseAvatar.aStateTimeEffect = r->tValue;
			mBASICUI->Insert1(1706);
		}
		break;
	case 56:
		mMYINFO->mGeneralExperienceUpRatio = r->tValue;
		break;
	case 57:
		mMYINFO->mItemDropUpRatio = r->tValue;
		break;
	case 58:
		mMYINFO->mKillOtherTribeAddValue = r->tValue;
		break;
	case 59:
		mPLAY->mAVATAR_OBJECT[0].mDATA.aBufEffectTimeState = r->tValue > 0;
		break;
	case 60:
		mMYINFO->mUseAvatar.aCostume[r->tValue / 100000000 + 9] = r->tValue % 100000000;
		break;
	case 61:
		mMYINFO->mUseAvatar.aAutoTime = r->tValue;
		if (mMYINFO->mUseAvatar.aAutoState == 1 && mMYINFO->mUseAvatar.aAutoTime < 1 && mMYINFO->mUseAvatar.aAutoTime2 < 1)
			mPLAY->ReturnToBonSungAuto(0);
		break;
	case S062AUTO_HUNT_HOUR:
		mMYINFO->mUseAvatar.aAutoTime2 = r->tValue;
		if (mMYINFO->mUseAvatar.aAutoState == 1 && mMYINFO->mUseAvatar.aAutoTime < 1 && mMYINFO->mUseAvatar.aAutoTime2 < 1)
			mPLAY->ReturnToBonSungAuto(0);
		break;
	case 63:
		mMYINFO->mUseAvatar.aProtectForRefine = r->tValue;
		mBASICUI->Insert1(1931);
		break;
	case 64:
		mMYINFO->mUseAvatar.aZone050Time = r->tValue;
		if (r->tValue <= 0)
			mPLAY->ReturnToBonSung(0);
		break;
	case 65:
		mMYINFO->mUseAvatar.aZone050Time2 = r->tValue;
		if (r->tValue <= 0)
			mPLAY->ReturnToBonSung(0);
		break;
	case S066RANK_POINT:
		mMYINFO->mUseAvatar.aRankPoint = r->tValue;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aRankPoint = r->tValue;
		break;
	case S067RESET_RANK_POINT:
		mMYINFO->mUseAvatar.aRankPointDate = r->tValue;
		break;
	case S068RANK_BUFF:
		if (r->tValue)
		{
			mMYINFO->mUseAvatar.aRankBuffType = r->tValue;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
			mBASICUI->Insert1(2086);
		}
		else
		{
			mMYINFO->mUseAvatar.aRankPoint = 0;
			mMYINFO->mUseAvatar.aRankBuffType = 0;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aRankPoint = 0;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
		}
		break;
	case S069FACTION_NOTICE_SCROLL:
		mMYINFO->mUseAvatar.aTribeNotifyNum = r->tValue;
		break;
	case S070AUTO_HUNT_DAY2:
		mMYINFO->mUseAvatar.aAutoTime = r->tValue;
		if (mMYINFO->mUseAvatar.aAutoState == 1 && !mMYINFO->mUseAvatar.aAutoTime)
			mPLAY->ReturnToBonSungAuto(0);
		break;
	case S071MOUNT_ACTIVITY_EXP:
		tAnimalIndex = mMYINFO->mUseAvatar.aAnimalIndex - 10;
		if (tAnimalIndex >= 0 && tAnimalIndex < 10)
		{
			mMYINFO->mUseAvatar.aAnimalExpActivity[tAnimalIndex] = r->tValue;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
			if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue > mFACTOR->GetMaxLife())
				mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = mFACTOR->GetMaxLife();
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
			if (mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue > mFACTOR->GetMaxMana())
				mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue = mFACTOR->GetMaxMana();
		}
		break;
	case S072PROXY_SHOP:
		mMYINFO->mUseAvatar.aProxyShopDate = r->tValue;
		break;
	case S073AUTO_BUFF_SCROLL:
		mMYINFO->mUseAvatar.aAutoBuffTime = r->tValue;
		break;
	case S074ITEM_SEARCH:
		mMYINFO->mUseAvatar.aSearchAndBuyDate = r->tValue;
		break;
	case S075DOUBLE_MOUNT_EXP:
		mMYINFO->mUseAvatar.aAnimalDoubleExp = r->tValue;
		break;
	case 76:
		mMYINFO->mUseAvatar.aEventValue1 = r->tValue;
		break;
	case 77:
		mMYINFO->mUseAvatar.aEventValue2 = r->tValue;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
		if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue > mFACTOR->GetMaxLife())
			mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = mFACTOR->GetMaxLife();
		break;
	case 78:
		mMYINFO->mUseAvatar.aAnimalAbsorbTime = r->tValue;
		break;
	case 79:
		mMYINFO->mUseAvatar.aAnimalAbsorbState = r->tValue;
		if (r->tValue)
			mBASICUI->Insert1(2153);
		else
			mBASICUI->Insert1(2152);
#ifdef FIX_ABSORB_COLOR
		for (int i = 0; i < mPLAY->MAX_AVATAR_OBJECT; i++)
		{
			if (mPLAY->mAVATAR_OBJECT[i].mCheckValidState && IsMatchString(mPLAY->mAVATAR_OBJECT[i].mDATA.aName, mMYINFO->mUseAvatar.aName))
			{
				mPLAY->mAVATAR_OBJECT[i].DestroyEffect(i);
				mPLAY->mAVATAR_OBJECT[i].CreateEffect(i, r->tValue == 0, r->tValue == 1);
				break;
			}
		}
#endif
		break;
	case 80:
		mMYINFO->mUseAvatar.aRageGauge = r->tValue;
		break;
	case 81:
		mMYINFO->mUseAvatar.aRageBuffState = r->tValue;
		if (r->tValue == 1)
		{
			mBASICUI->Insert1(2265);
		}
		break;
	case 82:
		mMYINFO->mUseAvatar.aRageBuffTime = r->tValue;
		mPLAY->mAVATAR_OBJECT[0].mUpdateTimeForRageTime = (float)r->tValue;
		break;
	case 83:
		mMYINFO->mUseAvatar.aRageDoubleEffect = r->tValue;
		break;
	case 84:
		mMYINFO->mUseAvatar.aRageBuffPotion = r->tValue;
		break;
	case 85:
		mMYINFO->mUseAvatar.aEventValue3 = r->tValue;
		break;
	case 86:
		mMYINFO->mUseAvatar.aEventValue4 = r->tValue;
		break;
	case S087WARRIOR_SCROLL:
		mMYINFO->mUseAvatar.aWarriorScroll = r->tValue;
		break;
	case S088EXPAND_INVENTORY:
		mMYINFO->mUseAvatar.aInventoryDate = r->tValue;
		break;
	case S089EXPAND_STORAGE:
		mMYINFO->mUseAvatar.aStoreDate = r->tValue;
		break;
	case S090AUTO_HUNT_DAY3:
		mMYINFO->mUseAvatar.aAutoTime = r->tValue;
		break;
	case S091WARRIOR_ELIXIR:
		mMYINFO->mUseAvatar.aWarriorPill = r->tValue;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
		if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue > mFACTOR->GetMaxLife())
			mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = mFACTOR->GetMaxLife();
		break;
	case S093PVP_DAMAGE_EVENT_MESSAGE:
		mMYINFO->mPvPDamageUpRatio = r->tValue;
		break;
	case S094PVM_DAMAGE_EVENT_MESSAGE:
		mMYINFO->mPvMDamageUpRatio = r->tValue;
		break;
	case S095ELIXIR_EVENT_MESSAGE:
		mMYINFO->mMaxPotionEventNum = r->tValue;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
		mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
		break;
	case S097RETURNING_TO_HOME:
		mPLAY->ReturnToBonSung(0);
		mBASICUI->Insert1(237);
		break;
	case S098NOW_TIME_GM_MESSAGE:
		mMYINFO->mClientTickNew = r->tValue;
		if (r->tValue > 0)
		{
			mMYINFO->mServerMon = mMYINFO->mClientTickNew / 10000000 + 1;
			mMYINFO->mServerDay = mMYINFO->mClientTickNew % 10000000 / 100000;
			mMYINFO->mServerHour = mMYINFO->mClientTickNew % 100000 / 1000;
			mMYINFO->mServerMin = mMYINFO->mClientTickNew % 1000 / 10;
			switch (mMYINFO->mClientTickNew % 10)
			{
			case 0:
				strcpy(mMYINFO->mServerWDay, "Sunday");
				break;
			case 1:
				strcpy(mMYINFO->mServerWDay, "Monday");
				break;
			case 2:
				strcpy(mMYINFO->mServerWDay, "Tuesday");
				break;
			case 3:
				strcpy(mMYINFO->mServerWDay, "Wednesday");
				break;
			case 4:
				strcpy(mMYINFO->mServerWDay, "Thursday");
				break;
			case 5:
				strcpy(mMYINFO->mServerWDay, "Friday");
				break;
			case 6:
				strcpy(mMYINFO->mServerWDay, "Saturday");
				break;
			default:
				strcpy(mMYINFO->mServerWDay, "Unknown");
				break;
			}
		}
		break;
	case S099PROTECT_WING:
		mMYINFO->mUseAvatar.aProtectForWing = r->tValue;
		GSOUND::Play(&mGDATA->mSOUND_05[189], 0, 100, 1);
		mBASICUI->Insert1(2321);
		break;
	case S100EVENT_PVP_DAMAGE_CLAN:
		mMYINFO->mPvPDamageUpTribe = r->tValue;
		break;
	case S101EVENT_PVM_DAMAGE_CLAN:
		mMYINFO->mPvMDamageUpTribe = r->tValue;
		break;
	case S102EVENT_POTION_CLAN:
		mMYINFO->mMaxPotionEventTribe = r->tValue;
		break;
	case 104:
		mMYINFO->mUseAvatar.aProtectForDestroy2 = r->tValue;
		GSOUND::Play(&mGDATA->mSOUND_05[189], 0, 100, 1);
		mBASICUI->Insert1(2354);
		break;
	case 105:
		mMYINFO->mUseAvatar.aCriticalSpeedTime = r->tValue;
		break;
	case 106:
		mMYINFO->mUseAvatar.aZone038Ticket = r->tValue;
		if (mMYINFO->mPresentZoneNumber == 310 && mMYINFO->mUseAvatar.aTribe != mPLAY->mWorldInfo.mZone038WinTribe && !mMYINFO->mUseAvatar.aZone038Ticket)
			mPLAY->ReturnToBonSung(0);
		break;
	case 107:
		mMYINFO->mUseAvatar.aBonusItemValue = r->tValue;
		mMYINFO->mUseAvatar.aBonusItemLevel = r->tValue2;
		if (mBONUSUI[0].mActive || mMYINFO->mUseAvatar.aBonusItemValue != 1)
			mBONUSUI->Off();
		else
			mBONUSUI->Set();
		break;
	case 108:
		mMYINFO->mUseAvatar.aBywonjiTime = r->tValue;
		if (r->tValue <= 0)
			mPLAY->ReturnToBonSung(0);
		break;
	case S109USE_SKILL_COMBINE_TIME:
		if (mMYINFO->mUseAvatar.aMixSkillBuffTime < 1 && r->tValue > 0)
		{
			mBASICUI->Insert1(2295);
		}
		mMYINFO->mUseAvatar.aMixSkillBuffTime = r->tValue;
		break;
	case S110USE_SKILL_COMBINE_USE:
		switch (r->tValue)
		{
		case 0:
			mMYINFO->mMixSkillWaitingTime[0] = 0;
			break;
		case 1:
			mMYINFO->mMixSkillWaitingTime[1] = 0;
			break;
		case 2:
			mMYINFO->mMixSkillWaitingTime[0] = 15;
			break;
		case 3:
			mMYINFO->mMixSkillWaitingTime[1] = 15;
			break;
		}
		break;
	case S111USE_USKILL_BUFF_TIME:
		mMYINFO->mUseAvatar.aUniqueSkillBuffTime = r->tValue;
		break;
	case S112USE_BOTTLE:
		mMYINFO->mUseAvatar.aBottleTime = r->tValue;
		if (mMYINFO->mUseAvatar.aBottle[mMYINFO->mUseAvatar.aBottleIndex] == 878)
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
		if (r->tValue < 1)
		{
			//mMYINFO->mUseAvatar.aBottleCount[mMYINFO->mUseAvatar.aBottleIndex]--;
			if (mMYINFO->mUseAvatar.aBottleCount[mMYINFO->mUseAvatar.aBottleIndex] < 1)
				mMYINFO->mUseAvatar.aBottle[mMYINFO->mUseAvatar.aBottleIndex] = 0;
		}
		break;
	case 113:
		mMYINFO->mUseAvatar.aBywonjiTime = r->tValue;
		if (r->tValue <= 0)
			mPLAY->ReturnToBonSung(0);
		break;
	case 114:
		mMYINFO->mUseAvatar.aKillOtherTribe += r->tValue;
		bcsprintf(1, mMESSAGE->Return(1845), r->tValue);
		break;
	case 115:
		mMYINFO->mUseAvatar.aProtectForCombine = r->tValue;
		GSOUND::Play(&mGDATA->mSOUND_05[189], 0, 100, 1);
		mBASICUI->Insert1(2528);
		break;
	case S116ITEM_PREMIUM:
#ifndef USE_PREMIUM_LONGTIME
		mMYINFO->mUseAvatar.aPremium = r->tValue;
#else
		{
			int tv[2] = { r->tValue, r->tValue2 };
			CopyMemory(&mMYINFO->mUseAvatar.aPremium, tv, 8);
		}
#endif
		break;
	case S117ITEM_GDLAKE:
		mMYINFO->mUseAvatar.aGoldenLakeTime = r->tValue;
		if (r->tValue <= 0)
			mPLAY->ReturnToBonSung(0);
		break;
	case 118:
		mMYINFO->mUseAvatar.aPlayOnlineTime = r->tValue;
		mMYINFO->CheckPlayOnlineTime();
		break;
	case 119:
		mMYINFO->mUseAvatar.aPlayOnlineTime2 = r->tValue;
		mMYINFO->CheckPlayOnlineTime();
		break;
	case S120PROTECT_REFINE:
		mMYINFO->mUseAvatar.aPreventForSmelt = r->tValue;
		GSOUND::Play(&mGDATA->mSOUND_05[189], 0, 100, 1);
		mBASICUI->Insert1(2654);
		break;
	case S121BLOOD_COIN:
		mMYINFO->mUseAvatar.aBloodCoin = r->tValue;
		mBASICUI->Insert1(2684);
		break;
	case 122:
		mMYINFO->unk_CD8C[0] = r->tValue;
		break;
	case 123:
		mMYINFO->unk_CD8C[1] = r->tValue;
		break;
	case 124:
		mMYINFO->unk_CD8C[2] = r->tValue;
		break;
	case 125:
		mMYINFO->unk_CD8C[3] = r->tValue;
		break;
	case 126:
		bsprintf("%s %s", mMESSAGE->Return(r->tValue + 2685), mMESSAGE->Return(2667));
		break;
	case S127HEAVENLY_TICKET:
		mMYINFO->mUseAvatar.aHeavenlyTicket = r->tValue;
		bsprintf(mMESSAGE->Return(2999), mITEM->Search(1833)->iName);
		break;
	case 128:
		mMYINFO->mUseAvatar.aTevushi = r->tValue;
		break;
	case 129:
		mMYINFO->mUseAvatar.aMammothRoad = r->tValue;
		if (r->tValue <= 0)
			mPLAY->ReturnToBonSung(0);
		break;
	case 146:
		mMYINFO->mUseAvatar.aImproveItemValue = r->tValue;
		mBASICUI->Insert1(2981);
		break;
	case 147:
		mMYINFO->mUseAvatar.aDungeonEvent = r->tValue;
		bsprintf(mMESSAGE->Return(2999), mITEM->Search(1894)->iName);
		break;
	case S200_ZONE241:
		mMYINFO->mUseAvatar.aZone241Time = r->tValue;
		break;
	case S201_SKILL_POINT:
		mMYINFO->mUseAvatar.aSkillPoint = r->tValue;
		break;
	case S202_PROTECT_COSTUME:
		mMYINFO->mUseAvatar.aProtectForCostume = r->tValue;
		GSOUND::Play(&mGDATA->mSOUND_05[189], 0, 100, 1);
		mBASICUI->Insert1(2983);
		break;
	case 203:
		mMYINFO->mTribeAddCP = r->tValue;
		break;
	}
}

void W_PROCESS_DATA_RECV()
{
	ZCRECV(PROCESS_DATA_RECV);
#ifdef FIX_ABSORB_COLOR
	if (r->tSort == 7997)
	{
		for (int i = 0; i < mPLAY->MAX_AVATAR_OBJECT; i++)
		{
			if (mPLAY->mAVATAR_OBJECT[i].mCheckValidState && IsMatchString(mPLAY->mAVATAR_OBJECT[i].mDATA.aName, (char*)r->tData))
			{
				mPLAY->mAVATAR_OBJECT[i].DestroyEffect(i);
				mPLAY->mAVATAR_OBJECT[i].CreateEffect(i, r->tResult == 0, r->tResult == 1);
				break;
			}
		}
		return;
	}
#endif
	mPLAY->ProcessForData(r->tResult, r->tSort, r->tData, r->tRuneValue);
}

void W_DEMAND_ZONE_SERVER_INFO_2_RESULT()
{
	char tIP[16];
	int tConnectResult;

	ZCRECV(DEMAND_ZONE_SERVER_INFO_2_RESULT);

	switch (r->tResult)
	{
	case 0:
		mUTIL->GetRealIPFromVirtualIP(r->tIp, tIP);
		mNETWORK->CONNECT_2(tIP, r->tPort, &tConnectResult);
		switch (tConnectResult)
		{
		case 0:
			mMAIN->mMainMode = 5;
			mMAIN->mSubMode = 0;
			mMAIN->mTicks = 0;
			break;
		case 1:
			mMBOXUI->Set(2, mMESSAGE->Return(102), aEmptyChar);
			break;
		case 2:
			mMBOXUI->Set(2, mMESSAGE->Return(103), aEmptyChar);
			break;
		case 3:
			mBASICUI->Insert1(104);
			if (!mTRANSFER->T_FAIL_MOVE_ZONE_2_SEND())
				mMBOXUI->Set(2, mMESSAGE->Return(20), aEmptyChar);
			break;
		case 4:
			mBASICUI->Insert1(105);
			if (!mTRANSFER->T_FAIL_MOVE_ZONE_2_SEND())
				mMBOXUI->Set(2, mMESSAGE->Return(20), aEmptyChar);
			break;
		case 5:
			mBASICUI->Insert1(106);
			if (!mTRANSFER->T_FAIL_MOVE_ZONE_2_SEND())
				mMBOXUI->Set(2, mMESSAGE->Return(20), aEmptyChar);
			break;
		case 6:
			mMBOXUI->Set(2, mMESSAGE->Return(107), aEmptyChar);
			break;
		case 7:
			mMBOXUI->Set(2, mMESSAGE->Return(108), aEmptyChar);
			break;
		default:
			return;
		}
		break;
	case 1:
		mBASICUI->Insert1(100);
		break;
	case 2:
		mBASICUI->Insert1(1221);
		break;
	case 3:
		mBASICUI->Insert1(1347);
		break;
	case 4:
		mBASICUI->Insert1(1928);
		break;
	case 5:
		mBASICUI->Insert1(1554);
		break;
	case 6:
		mBASICUI->Insert1(1951);
		break;
	case 7:
		mBASICUI->Insert1(2293);
		break;
	case 8:
		mBASICUI->Insert1(1213);
		break;
	case 9:
		mBASICUI->Insert1(2308);
		break;
	case 10:
		mBASICUI->Insert1(2689);
		break;
	default:
		return;
	}
	mMYINFO->mMoveZoneState = 0;
}

void W_USE_HOTKEY_ITEM_RECV()
{
	ZCRECV(USE_HOTKEY_ITEM_RECV);
	mMYINFO->mCheckSendItemPacket = 0;
	if (!r->tResult)
	{
		GSOUND::Play(&mGDATA->mSOUND_05[28], 0, 100, 1);
		if (--mMYINFO->mUseAvatar.aHotKey[r->tPage][r->tIndex][1] < 1)
		{
			mMYINFO->mUseAvatar.aHotKey[r->tPage][r->tIndex][0] = 0;
			mMYINFO->mUseAvatar.aHotKey[r->tPage][r->tIndex][1] = 0;
			mMYINFO->mUseAvatar.aHotKey[r->tPage][r->tIndex][2] = 0;
		}
	}
}

void W_USE_INVENTORY_ITEM_RECV();
void W_RUNE_SYSTEM_RECV()
{
	ZCRECV(RUNE_SYSTEM_RECV);
	mMYINFO->mCheckSendItemPacket = 0;
	GSOUND::Play(&mGDATA->mSOUND_05[28], 0, 100, 1);
	switch (r->tResult)
	{
	case 0: /*Use*/
	{
		mMYINFO->mUseAvatar.aRuneSystem[r->tRuneIndex] = r->tItemIndex;
		mMYINFO->mUseAvatar.aRuneSystemStat[r->tRuneIndex] = mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][4];

		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][0] = 0;
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][1] = 0;
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][2] = 0;
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
		mBASICUI->Insert1("[SYSTEM] Rune has been equipped.");
	}
	return;
	case 1: /*Un use*/
	{
		mMYINFO->mUseAvatar.aRuneSystem[r->tRuneIndex] = 0;
		mMYINFO->mUseAvatar.aRuneSystemStat[r->tRuneIndex] = 0;
		mBASICUI->Insert1("[SYSTEM] Rune has been unequipped.");
	}
	return;
	case 2: /*full*/ mBASICUI->Insert1(117); return;
	}
}
void NpcInvToCharInv(int nSlot)
{
	if (nSlot < 0 || nSlot >= 6)
		return;

	int tPage = mNPCUI->nPage[nSlot];
	int tIndex = mNPCUI->nIndex[nSlot];
	mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] = mNPCUI->uInv[nSlot][0];
	mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1] = mNPCUI->uInv[nSlot][1];
	mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2] = mNPCUI->uInv[nSlot][2];
	mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3] += mNPCUI->uInv[nSlot][3];
	mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4] = mNPCUI->uInv[nSlot][4];
	mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5] = mNPCUI->uInv[nSlot][5];
	mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0] = mNPCUI->uInv[nSlot][6];
	mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1] = mNPCUI->uInv[nSlot][7];
	mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2] = mNPCUI->uInv[nSlot][8];
}

void NpcInvToCharInvDelete(int nSlot)
{
	if (nSlot < 0 || nSlot >= 6)
		return;
	int tPage = mNPCUI->nPage[nSlot];
	int tIndex = mNPCUI->nIndex[nSlot];
	mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] = 0;
	mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1] = 0;
	mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2] = 0;
	mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3] = 0;
	mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4] = 0;
	mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5] = 0;
	mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0] = 0;
	mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1] = 0;
	mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2] = 0;
}

void NpcInvToCharInvDecrease(int nSlot)
{
	if (nSlot < 0 || nSlot >= 6)
		return;
	if (mNPCUI->nPage[nSlot] == -1)
		return;

	mNPCUI->uInv[nSlot][3]--;
	if (mNPCUI->uInv[nSlot][3] < 1)
	{
		NpcInvToCharInvDelete(nSlot);
		return;
	}
	NpcInvToCharInv(nSlot);
}

int ItemImproveSort(ITEM_INFO* v18)
{
	if (v18)
	{
		switch (v18->iSort)
		{
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
			return 0;
		case 13:
		case 14:
		case 15:
		case 16:
		case 17:
		case 18:
		case 19:
		case 20:
		case 21:
		case 29://add
			return 1;
		}

#ifdef USE_ENCHANT_COSTUME_V2
		if (IsValidCostume(v18->iIndex))
		{
			return 0;
		}
#endif
	}

	return -1;
}

void ResetNPCInvSlotPageIndex()
{
	for (int i = 0; i < ARRAYSIZE(mNPCUI->nPage); i++)
	{
		mNPCUI->nPage[i] = -1;
		mNPCUI->nIndex[i] = -1;
	}
}

#define NPC_ITEM0   0
#define NPC_MAT1    1
#define NPC_MAT2    2
#define NPC_MAT3    3
#define NPC_MAT4    4
#define NPC_MAT5    5
typedef struct {
	int iIndex;
	int iXPos;
	int iYPos;
	int iQuantity;
	int iImprove;
	int iSerial;
} ITEM_FACTOR_FOR_CLIENT;
void W_IMPROVE_ITEM_RECV()
{
	ITEM_INFO* v19;
	int impSort;

	ZCRECV(IMPROVE_ITEM_RECV);

	int msgId = 0;
	int soundId = 0;
	int npcMat1 = mNPCUI->uInv[NPC_MAT1][0];
	ITEM_FACTOR_FOR_CLIENT* npcEquip0 = (ITEM_FACTOR_FOR_CLIENT*)&mNPCUI->uInv[NPC_ITEM0][0];
	BOOL destroyEquip = FALSE;

	mMYINFO->mCheckSendItemPacket = 0;
	v19 = mITEM->Search(mNPCUI->uInv[NPC_ITEM0][0]);
	if (!v19)
		return;
	impSort = ItemImproveSort(v19);

	switch (r->tResult)
	{
	case 0://Success
		if (npcMat1 == 540 || npcMat1 == 538 || npcMat1 == 551 || npcMat1 == 565 || npcMat1 == 619 || npcMat1 == 633 || npcMat1 == 825)
		{
			soundId = 375;
			npcEquip0->iImprove = r->iValue;
			msgId = 222;
		}
		else if (npcMat1 == 1422)
		{
			soundId = 375;
			mMYINFO->mUseAvatar.aMoney -= r->tCost;
			npcEquip0->iImprove = mUTIL->ChangeISValue(npcEquip0->iImprove, r->iValue);
			msgId = 1399;
		}
		else
		{
			if (impSort == 0)
			{
				if (mUTIL->ReturnISValue(npcEquip0->iImprove) >= 40)
					soundId = 379;
				else
					soundId = 84;
			}
			else if (impSort == 1)
			{
				if (mUTIL->ReturnISValue(npcEquip0->iImprove) >= 40)
					soundId = 376;
				else
					soundId = 81;
			}
			mMYINFO->mUseAvatar.aMoney -= r->tCost;
			if (v19->iSort == 6 && npcMat1 != 826)
				mMYINFO->mUseAvatar.aKillOtherTribe -= 50;
			npcEquip0->iImprove = mUTIL->ChangeISValue(npcEquip0->iImprove, r->iValue);
			msgId = 222;
		}
#ifdef LNW33
		mWebUI.callJS("UIItemEffect('Success')");
#endif
		break;
	case 1://Failed,Decrease
		msgId = 223;
		if (impSort == 0)
		{
			if (mUTIL->ReturnISValue(npcEquip0->iImprove) >= 40)
				soundId = 380;
			else
				soundId = 85;
		}
		else if (impSort == 1)
		{
			if (mUTIL->ReturnISValue(npcEquip0->iImprove) >= 40)
				soundId = 377;
			else
				soundId = 382;
		}

		mMYINFO->mUseAvatar.aMoney -= r->tCost;
		if (v19->iSort == 6)
			mMYINFO->mUseAvatar.aKillOtherTribe -= 50;

		if (mUTIL->ReturnISValue(npcEquip0->iImprove) > 0) {
			npcEquip0->iImprove = mUTIL->ChangeISValue(npcEquip0->iImprove, -1);
#ifdef USE_ENCHANT_COSTUME_V2
			if (IsValidCostume(v19->iIndex))
				msgId = 2985;
#endif
		}
#ifdef LNW33
		mWebUI.callJS("UIItemEffect('Fail2')");
#endif
		break;
	case 2://Destroy
		if (impSort == 0)
		{
			soundId = 86;
		}
		else if (impSort == 1)
		{
			soundId = 83;
		}
		mMYINFO->mUseAvatar.aMoney -= r->tCost;
		if (v19->iSort == 6)
			mMYINFO->mUseAvatar.aKillOtherTribe -= 50;
		msgId = 224;
		destroyEquip = TRUE;
#ifdef LNW33
		mWebUI.callJS("UIItemEffect('Fail')");
#endif
		break;
	case 3://Decrease2
		if (impSort == 0)
		{
			soundId = 381;
		}
		else if (impSort == 1)
		{
			soundId = 378;
		}
		mMYINFO->mUseAvatar.aMoney -= r->tCost;
		if (v19->iSort == 6)
			mMYINFO->mUseAvatar.aKillOtherTribe -= 50;
		npcEquip0->iImprove = mUTIL->ChangeISValue(npcEquip0->iImprove, 40 - mUTIL->ReturnISValue(npcEquip0->iImprove));
		msgId = 1401;
#ifdef LNW33
		mWebUI.callJS("UIItemEffect('Fail2')");
#endif
		break;
	case 4://Fail - Protect2
		if (impSort == 0)
		{
			if (mUTIL->ReturnISValue(npcEquip0->iImprove) >= 40)
				soundId = 379;
			else
				soundId = 84;
		}
		else if (impSort == 1)
		{
			if (mUTIL->ReturnISValue(npcEquip0->iImprove) >= 40)
				soundId = 376;
			else
				soundId = 81;
		}
		mMYINFO->mUseAvatar.aMoney -= r->tCost;
		if (v19->iSort == 6 && npcMat1 != 826)
			mMYINFO->mUseAvatar.aKillOtherTribe -= 50;
		msgId = 223;
#ifdef LNW33
		mWebUI.callJS("UIItemEffect('Fail2')");
#endif
		break;
	case 5:
		if (impSort == 0)
		{
			if (mUTIL->ReturnISValue(npcEquip0->iImprove) >= 40)
				soundId = 379;
			else
				soundId = 84;
		}
		else if (impSort == 1)
		{
			if (mUTIL->ReturnISValue(npcEquip0->iImprove) >= 40)
				soundId = 376;
			else
				soundId = 81;
		}
		mMYINFO->mUseAvatar.aMoney -= r->tCost;
		if (v19->iSort == 6 && npcMat1 != 826)
			mMYINFO->mUseAvatar.aKillOtherTribe -= 50;
		npcEquip0->iImprove = mUTIL->ChangeISValue(npcEquip0->iImprove, r->iValue);
		msgId = 223;
		break;
	case 6:
		if (impSort == 0)
		{
			soundId = 381;
		}
		else if (impSort == 1)
		{
			soundId = 378;
		}
		mMYINFO->mUseAvatar.aMoney -= r->tCost;
		if (v19->iSort == 6)
			mMYINFO->mUseAvatar.aKillOtherTribe -= 50;
		npcEquip0->iImprove = mUTIL->ChangeISValue(npcEquip0->iImprove, 50 - mUTIL->ReturnISValue(npcEquip0->iImprove));
		msgId = 1401;
		break;
	case 7:
		if (impSort == 0)
		{
			if (mUTIL->ReturnISValue(npcEquip0->iImprove) >= 40)
				soundId = 379;
			else
				soundId = 384;
		}
		else if (impSort == 1)
		{
			if (mUTIL->ReturnISValue(npcEquip0->iImprove) >= 40)
				soundId = 376;
			else
				soundId = 81;
		}
		mMYINFO->mUseAvatar.aMoney -= r->tCost;
		if (v19->iSort == 6 && npcMat1 != 826)
			mMYINFO->mUseAvatar.aKillOtherTribe -= 50;
		msgId = 223;
		break;
	case 8://Fail - 8101, ProtectCostume
		if (impSort == 0)
		{
			if (mUTIL->ReturnISValue(npcEquip0->iImprove) >= 40)
				soundId = 379;
			else
				soundId = 84;
		}
		else if (impSort == 1)
		{
			if (mUTIL->ReturnISValue(npcEquip0->iImprove) >= 40)
				soundId = 376;
			else
				soundId = 81;
		}
		mMYINFO->mUseAvatar.aMoney -= r->tCost;
		msgId = 223;
#ifdef LNW33
		mWebUI.callJS("UIItemEffect('Fail2')");
#endif
		break;

	case 9://Fail - 8106, ProtectCostume
		mMYINFO->mUseAvatar.aKillOtherTribe -= 50;
		soundId = 84;
		msgId = 223;
#ifdef LNW33
		mWebUI.callJS("UIItemEffect('Fail2')");
#endif
		break;

#define COSTUME_SWAP_ENCHANT
#ifdef COSTUME_SWAP_ENCHANT
	case 999:
	{
		int tIsValue1 = mNPCUI->uInv[NPC_ITEM0][4];
		int tIsValue2 = mNPCUI->uInv[NPC_MAT1][4];
		mNPCUI->uInv[NPC_ITEM0][4] = tIsValue2;
		mNPCUI->uInv[NPC_MAT1][4] = tIsValue1;

		soundId = 84;
		msgId = 222;
		mMYINFO->mUseAvatar.aMoney -= r->tCost;

		NpcInvToCharInv(NPC_ITEM0);
		NpcInvToCharInv(NPC_MAT1);
		GSOUND::Play(&mGDATA->mSOUND_05[soundId], 0, 100, 1);
		ResetNPCInvSlotPageIndex();
		mBASICUI->Insert1(msgId);

#ifdef LNW33
		mWebUI.callJS("UIItemEffect('Success')");
#endif

		return;
	}
#endif

#ifdef USE_STELLAR_CORE
	case 20:
		mNPCUI->uInv[NPC_ITEM0][0] = r->iValue;

		soundId = 84;
		msgId = 222;
		mMYINFO->mUseAvatar.aMoney -= r->tCost;

		NpcInvToCharInv(NPC_ITEM0);
		NpcInvToCharInvDelete(NPC_MAT1);
		GSOUND::Play(&mGDATA->mSOUND_05[soundId], 0, 100, 1);
		ResetNPCInvSlotPageIndex();
		mBASICUI->Insert1(msgId);

#ifdef LNW33
		mWebUI.callJS("UIItemEffect('Success')");
#endif
		return;
#endif // USE_STELLAR_CORE

	default:
		return;
	}
	
	if (destroyEquip)
	{
		NpcInvToCharInvDelete(NPC_ITEM0);
	}
	else
	{
		NpcInvToCharInv(NPC_ITEM0);
	}
	NpcInvToCharInvDecrease(NPC_MAT1);
	GSOUND::Play(&mGDATA->mSOUND_05[soundId], 0, 100, 1);
	ResetNPCInvSlotPageIndex();
	mBASICUI->Insert1(msgId);
}

void W_ADD_ITEM_RECV()
{
	ITEM_INFO* v8;

	ZCRECV(ADD_ITEM_RECV);

	if (r->tResult < 0 || r->tResult > 3)
	{
		return;
	}

	mMYINFO->mCheckSendItemPacket = 0;

	int npcMat1 = mNPCUI->uInv[NPC_MAT1][0];
	ITEM_FACTOR_FOR_CLIENT* npcEquip0 = (ITEM_FACTOR_FOR_CLIENT*)&mNPCUI->uInv[NPC_ITEM0][0];

	v8 = mITEM->Search(npcEquip0->iIndex);
	if (!v8)
		return;

	switch (r->tResult)
	{
	case 0:
		switch (v8->iSort)
		{
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
			GSOUND::Play(&mGDATA->mSOUND_05[309], 0, 100, 1);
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
			GSOUND::Play(&mGDATA->mSOUND_05[308], 0, 100, 1);
			break;
		}
		mMYINFO->mUseAvatar.aMoney -= r->tCost;
		npcEquip0->iImprove = mUTIL->ChangeIUValue(npcEquip0->iImprove, 1);
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		mBASICUI->Insert1(222);
#ifdef LNW33
		mWebUI.callJS("UIItemEffect('CombineSuccess')");
#endif
		break;
	case 1:
		switch (v8->iSort)
		{
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
			GSOUND::Play(&mGDATA->mSOUND_05[311], 0, 100, 1);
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
			GSOUND::Play(&mGDATA->mSOUND_05[310], 0, 100, 1);
			break;
		}
		mMYINFO->mUseAvatar.aMoney -= r->tCost;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = mNPCUI->uInv[1][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = mNPCUI->uInv[1][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = mNPCUI->uInv[1][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][3] += mNPCUI->uInv[1][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][4] = mNPCUI->uInv[1][4];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][5] = mNPCUI->uInv[1][5];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = mNPCUI->uInv[1][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = mNPCUI->uInv[1][7];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = mNPCUI->uInv[1][8];
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		mBASICUI->Insert1(223);
#ifdef LNW33
		mWebUI.callJS("UIItemEffect('CombineFail')");
#endif
		break;
	case 2:
		switch (v8->iSort)
		{
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
			GSOUND::Play(&mGDATA->mSOUND_05[311], 0, 100, 1);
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
			GSOUND::Play(&mGDATA->mSOUND_05[310], 0, 100, 1);
			break;
		}
		mMYINFO->mUseAvatar.aMoney -= r->tCost;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		mBASICUI->Insert1(224);
		break;
	case 3:
		switch (v8->iSort)
		{
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
			GSOUND::Play(&mGDATA->mSOUND_05[311], 0, 100, 1);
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
			GSOUND::Play(&mGDATA->mSOUND_05[310], 0, 100, 1);
			break;
		}
		mMYINFO->mUseAvatar.aMoney -= r->tCost;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		mBASICUI->Insert1(223);
#ifdef LNW33
		mWebUI.callJS("UIItemEffect('CombineFail')");
#endif
		break;
	}
}

void W_EXCHANGE_ITEM_RECV()
{
	ITEM_INFO* v6;

	ZCRECV(EXCHANGE_ITEM_RECV);

	if (r->tResult != 0 && r->tResult != 1 && r->tResult != 10)
	{
		return;
	}

	mMYINFO->mCheckSendItemPacket = 0;

	int msgId = 0;
	int soundId = -1;
	int npcMat1 = mNPCUI->uInv[NPC_MAT1][0];
	ITEM_FACTOR_FOR_CLIENT* npcEquip0 = (ITEM_FACTOR_FOR_CLIENT*)&mNPCUI->uInv[NPC_ITEM0][0];

	if (r->tResult != 1)
	{
		v6 = mITEM->Search(r->tValue[0]);
		if (!v6)
			return;
		switch (v6->iSort)
		{
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
			soundId = 313;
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
			soundId = 312;
			break;
		}
	}

	if (r->tResult == 0)
	{
		mMYINFO->mUseAvatar.aMoney -= r->tCost;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = r->tValue[0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = r->tValue[1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = r->tValue[2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] = r->tValue[3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = r->tValue[4];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = r->tValue[5];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
		msgId = 716;
	}
	else if (r->tResult == 1)
	{
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
		msgId = 715;
	}
	else if (r->tResult == 10)
	{
		mMYINFO->mUseAvatar.aMoney -= r->tCost;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = r->tValue[0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = r->tValue[1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = r->tValue[2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] = r->tValue[3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = r->tValue[4];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = r->tValue[5];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
		msgId = 2697;
	}

	ResetNPCInvSlotPageIndex();
	if (soundId != -1)
		GSOUND::Play(&mGDATA->mSOUND_05[soundId], 0, 100, 1);
	mBASICUI->Insert1(msgId);
}

void W_HIGH_ITEM_RECV()
{
	ITEM_INFO* v6;

	ZCRECV(HIGH_ITEM_RECV);

	int npcMat1 = mNPCUI->uInv[NPC_MAT1][0];
	ITEM_FACTOR_FOR_CLIENT* npcEquip0 = (ITEM_FACTOR_FOR_CLIENT*)&mNPCUI->uInv[NPC_ITEM0][0];

	mMYINFO->mCheckSendItemPacket = 0;
	if (r->tResult == 0 || r->tResult == 1)
	{
		v6 = mITEM->Search(mNPCUI->uInv[0][0]);
		if (!v6)
			return;
		int soundId = 0;
		switch (v6->iSort)
		{
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
			soundId = 303;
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
			soundId = 302;
			break;
		}
		if (soundId)
			GSOUND::Play(&mGDATA->mSOUND_05[soundId + (r->tResult * 2)], 0, 100, 1);//303-302, 305-304
	}

	switch (r->tResult)
	{
	case 0:
		mMYINFO->mUseAvatar.aMoney -= r->tCost;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = r->tValue[0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = r->tValue[1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = r->tValue[2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] = r->tValue[3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = r->tValue[4];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = r->tValue[5];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
		NpcInvToCharInvDecrease(NPC_MAT1);
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		mBASICUI->Insert1(222);
#ifdef LNW33
		mWebUI.callJS("UIItemEffect('Success')");
#endif
		break;
	case 1:
		mMYINFO->mUseAvatar.aMoney -= r->tCost;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
		NpcInvToCharInvDecrease(NPC_MAT1);
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		mBASICUI->Insert1(223);
#ifdef LNW33
		mWebUI.callJS("UIItemEffect('Fail2')");
#endif
		break;
	case 2:
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = mNPCUI->uInv[1][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = mNPCUI->uInv[1][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = mNPCUI->uInv[1][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][3] += mNPCUI->uInv[1][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][4] = mNPCUI->uInv[1][4];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][5] = mNPCUI->uInv[1][5];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = mNPCUI->uInv[1][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = mNPCUI->uInv[1][7];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = mNPCUI->uInv[1][8];
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		mBASICUI->Insert1(726);
		break;
	}
}

void W_LOW_ITEM_RECV()
{
	ITEM_INFO* v6;

	ZCRECV(LOW_ITEM_RECV);

	int npcMat1 = mNPCUI->uInv[NPC_MAT1][0];
	ITEM_FACTOR_FOR_CLIENT* npcEquip0 = (ITEM_FACTOR_FOR_CLIENT*)&mNPCUI->uInv[NPC_ITEM0][0];

	mMYINFO->mCheckSendItemPacket = 0;
	if (r->tResult == 0 || r->tResult == 1)
	{
		v6 = mITEM->Search(mNPCUI->uInv[0][0]);
		if (!v6)
			return;
		int soundId = 0;
		switch (v6->iSort)
		{
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
			soundId = 307;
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
			soundId = 306;
			break;
		}
		if (soundId)
			GSOUND::Play(&mGDATA->mSOUND_05[soundId - (r->tResult * 2)], 0, 100, 1);//307-306, 305-304
	}

	switch (r->tResult)
	{
	case 0:
		mMYINFO->mUseAvatar.aMoney -= r->tCost;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = r->tValue[0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = r->tValue[1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = r->tValue[2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] = r->tValue[3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = r->tValue[4];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = r->tValue[5];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
		NpcInvToCharInvDecrease(NPC_MAT1);
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		mBASICUI->Insert1(222);
#ifdef LNW33
		mWebUI.callJS("UIItemEffect('Success')");
#endif
		break;
	case 1:
		mMYINFO->mUseAvatar.aMoney -= r->tCost;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
		NpcInvToCharInvDecrease(NPC_MAT1);
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		mBASICUI->Insert1(223);
#ifdef LNW33
		mWebUI.callJS("UIItemEffect('Fail2')");
#endif
		break;
	case 2:
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = mNPCUI->uInv[1][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = mNPCUI->uInv[1][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = mNPCUI->uInv[1][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][3] += mNPCUI->uInv[1][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][4] = mNPCUI->uInv[1][4];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][5] = mNPCUI->uInv[1][5];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = mNPCUI->uInv[1][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = mNPCUI->uInv[1][7];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = mNPCUI->uInv[1][8];
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		mBASICUI->Insert1(727);
		break;
	}
}

void NpcInvToCharInv_Reset(int msgId, int soundId)
{
	mMYINFO->mCheckSendItemPacket = 0;
	mBASICUI->Insert1(msgId);
	if (soundId >= 0 && soundId < ARRAYSIZE(mGDATA->mSOUND_05))
		GSOUND::Play(&mGDATA->mSOUND_05[soundId], 0, 100, 1);
	for (int i = 0; i < ARRAYSIZE(mNPCUI->nPage); i++)
	{
		mNPCUI->nPage[i] = -1;
		mNPCUI->nIndex[i] = -1;
	}
}
void NpcInvToCharInv_Result(int nSlot, int tValue[6], int msgId, BOOL showMsgAndPlaySound = FALSE, int soundId = 303)
{
	if (nSlot >= 0 && nSlot < ARRAYSIZE(mNPCUI->nPage))
	{
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[nSlot]][mNPCUI->nIndex[nSlot]][0] = tValue[0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[nSlot]][mNPCUI->nIndex[nSlot]][1] = tValue[1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[nSlot]][mNPCUI->nIndex[nSlot]][2] = tValue[2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[nSlot]][mNPCUI->nIndex[nSlot]][3] = tValue[3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[nSlot]][mNPCUI->nIndex[nSlot]][4] = tValue[4];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[nSlot]][mNPCUI->nIndex[nSlot]][5] = tValue[5];
	}
	if (showMsgAndPlaySound)
		NpcInvToCharInv_Reset(msgId, soundId);
}
void NpcInvToCharInv_Restore(int nSlot, int msgId, BOOL showMsgAndPlaySound = FALSE, int soundId = 303)
{
	if (nSlot >= 0 && nSlot < ARRAYSIZE(mNPCUI->nPage))
	{
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[nSlot]][mNPCUI->nIndex[nSlot]][0] = mNPCUI->uInv[nSlot][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[nSlot]][mNPCUI->nIndex[nSlot]][1] = mNPCUI->uInv[nSlot][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[nSlot]][mNPCUI->nIndex[nSlot]][2] = mNPCUI->uInv[nSlot][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[nSlot]][mNPCUI->nIndex[nSlot]][3] = mNPCUI->uInv[nSlot][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[nSlot]][mNPCUI->nIndex[nSlot]][4] = mNPCUI->uInv[nSlot][4];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[nSlot]][mNPCUI->nIndex[nSlot]][5] = mNPCUI->uInv[nSlot][5];
	}
	if (showMsgAndPlaySound)
		NpcInvToCharInv_Reset(msgId, soundId);
}
void W_MAKE_ITEM_RECV()
{
	ZCRECV(MAKE_ITEM_RECV);
	printf("r->tResult %d\n", r->tResult);
	switch (r->tResult)
	{
	case -1:
		NpcInvToCharInv_Result(0, r->tValue, 2310, TRUE);
		return;
	case 0:
		NpcInvToCharInv_Result(0, r->tValue, 730, TRUE);
		return;
	case 1:
		mMYINFO->mUseAvatar.aKillOtherTribe -= 50;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= 50;
		NpcInvToCharInv_Result(0, r->tValue, 730, TRUE);
		return;
	case 2:
		mMYINFO->mUseAvatar.aKillOtherTribe -= 50;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= 50;
		NpcInvToCharInv_Restore(1, 2310, FALSE);
		NpcInvToCharInv_Restore(2, 2310, FALSE);
		NpcInvToCharInv_Restore(3, 2310, TRUE);
		return;
	case 4:
		mMYINFO->mUseAvatar.aKillOtherTribe -= 100;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= 100;
		NpcInvToCharInv_Result(0, r->tValue, 830, TRUE);
		return;
	case 5:
		mMYINFO->mUseAvatar.aKillOtherTribe -= 100;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= 100;
		NpcInvToCharInv_Reset(2310, 303);
		return;
	case 6:
	case 7:
		mMYINFO->mUseAvatar.aKillOtherTribe -= 300;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= 300;
		if (r->tResult == 6)
			NpcInvToCharInv_Result(0, r->tValue, 730, TRUE);
		else
			NpcInvToCharInv_Result(0, r->tValue, 2310, TRUE);
		return;
	case 60:
	case 61:
		mMYINFO->mUseAvatar.aKillOtherTribe -= 1000;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= 1000;
		if (r->tResult == 60)
			NpcInvToCharInv_Result(0, r->tValue, 730, TRUE);
		else
			NpcInvToCharInv_Result(0, r->tValue, 2310, TRUE);
		return;
	case 62:
	case 63:
		mMYINFO->mUseAvatar.aKillOtherTribe -= 500;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= 500;
		mMYINFO->mUseAvatar.aKillOtherTribe -= 500;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= 500;
		if (r->tResult == 62)
			NpcInvToCharInv_Result(0, r->tValue, 730, TRUE);
		else
			NpcInvToCharInv_Result(0, r->tValue, 2310, TRUE);
		return;
	case 71:
		mMYINFO->mUseAvatar.aKillOtherTribe -= 10;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= 10;
		NpcInvToCharInv_Result(0, r->tValue, 730, TRUE);
		return;
	case 72:
		mMYINFO->mUseAvatar.aKillOtherTribe -= 10;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= 10;
		NpcInvToCharInv_Result(0, r->tValue, 2310, TRUE);
		return;
	case 81:
		mMYINFO->mUseAvatar.aMoney -= 1000000;
		NpcInvToCharInv_Result(0, r->tValue, 730, TRUE);
		return;
	case 82:
		mMYINFO->mUseAvatar.aMoney -= 2000000;
		NpcInvToCharInv_Result(0, r->tValue, 730, TRUE);
		return;
	case 91:
		mMYINFO->mUseAvatar.aKillOtherTribe -= 1000;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= 1000;
		if (r->tValue[0])
		{
			NpcInvToCharInv_Result(0, r->tValue, 730, TRUE);
			mBASICUI->Insert1(730);
		}
		else
		{
			NpcInvToCharInv_Result(0, r->tValue, 2517, TRUE);
		}
		return;
#ifdef LNW33
	case 1000://CRAFT MOUNT Failed-Destroy
		NpcInvToCharInv_Result(-1, r->tValue, 224, TRUE, 83);
		mWebUI.callJS("UIItemEffect('Fail')");
		return;
	case 10000://CRAFT MOUNT Success
		NpcInvToCharInv_Result(0, r->tValue, 730, TRUE);
		mWebUI.callJS("UIItemEffect('Success')");
		return;

	case 1001://CRAFT Item Fail
		NpcInvToCharInv_Result(-1, r->tValue, 224, TRUE, 83);
		mWebUI.callJS("UIItemEffect('Fail')");
		return;
	case 10001://CRAFT Item Success
		NpcInvToCharInv_Result(0, r->tValue, 730, TRUE);
		mWebUI.callJS("UIItemEffect('Success')");
		return;

	case 1002://CRAFT WING P1 Failed
		mMYINFO->mUseAvatar.aKillOtherTribe -= 50;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= 50;
		NpcInvToCharInv_Restore(1, 2310, FALSE);
		NpcInvToCharInv_Restore(2, 2310, FALSE);
		NpcInvToCharInv_Restore(3, 2310, TRUE);
		mWebUI.callJS("UIItemEffect('Fail2')");
		return;
	case 10002://CRAFT WING P1 Success
		mMYINFO->mUseAvatar.aKillOtherTribe -= 50;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= 50;
		NpcInvToCharInv_Result(0, r->tValue, 730, TRUE);
		mWebUI.callJS("UIItemEffect('Success')");
		return;

	case 1003://CRAFT WING P3 Destroy
	{
		int i = 3;
		if (mNPCUI->uInv[i][3] > 1)
		{
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[i]][mNPCUI->nIndex[i]][0] = mNPCUI->uInv[i][0];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[i]][mNPCUI->nIndex[i]][1] = mNPCUI->uInv[i][1];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[i]][mNPCUI->nIndex[i]][2] = mNPCUI->uInv[i][2];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[i]][mNPCUI->nIndex[i]][3] = mNPCUI->uInv[i][3] - 1;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[i]][mNPCUI->nIndex[i]][4] = mNPCUI->uInv[i][4];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[i]][mNPCUI->nIndex[i]][5] = mNPCUI->uInv[i][5];
		}
		else
		{
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[i]][mNPCUI->nIndex[i]][0] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[i]][mNPCUI->nIndex[i]][1] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[i]][mNPCUI->nIndex[i]][2] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[i]][mNPCUI->nIndex[i]][3] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[i]][mNPCUI->nIndex[i]][4] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[i]][mNPCUI->nIndex[i]][5] = 0;
		}
	}

		NpcInvToCharInv_Result(-1, r->tValue, 224, TRUE, 83);
	

		mWebUI.callJS("UIItemEffect('Fail')");
		return;
	case 10003://CRAFT WING P3 Success
	{
		int i = 3;
		if (mNPCUI->uInv[i][3] > 1)
		{
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[i]][mNPCUI->nIndex[i]][0] = mNPCUI->uInv[i][0];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[i]][mNPCUI->nIndex[i]][1] = mNPCUI->uInv[i][1];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[i]][mNPCUI->nIndex[i]][2] = mNPCUI->uInv[i][2];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[i]][mNPCUI->nIndex[i]][3] = mNPCUI->uInv[i][3] - 1;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[i]][mNPCUI->nIndex[i]][4] = mNPCUI->uInv[i][4];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[i]][mNPCUI->nIndex[i]][5] = mNPCUI->uInv[i][5];
		}
		else
		{
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[i]][mNPCUI->nIndex[i]][0] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[i]][mNPCUI->nIndex[i]][1] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[i]][mNPCUI->nIndex[i]][2] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[i]][mNPCUI->nIndex[i]][3] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[i]][mNPCUI->nIndex[i]][4] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[i]][mNPCUI->nIndex[i]][5] = 0;
		}
	}
		NpcInvToCharInv_Result(0, r->tValue, 730, TRUE);
		
		

		mWebUI.callJS("UIItemEffect('Success')");
		return;

#endif
	case 100000://HALLOWEEN
		NpcInvToCharInv_Result(0, r->tValue, 730, TRUE);
		mMYINFO->mUseAvatar.aMoney -= MONEY_100M;
		return;
	case 100001://LOYK_RATHONG
		NpcInvToCharInv_Result(0, r->tValue, 730, TRUE);
		mMYINFO->mUseAvatar.aMoney -= MONEY_500M;
		return;
	}
}

void W_MAKE_SKILL_RECV()
{
	ZCRECV(MAKE_SKILL_RECV);
	if (r->tResult == 0)
	{
		mMYINFO->mCheckSendItemPacket = 0;
		GSOUND::Play(&mGDATA->mSOUND_05[305], 0, 100, 1);
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = r->tValue[0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = r->tValue[1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = r->tValue[2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] = r->tValue[3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = r->tValue[4];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = r->tValue[5];
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		mNPCUI->nPage[2] = -1;
		mNPCUI->nPage[3] = -1;
		mBASICUI->Insert1(731);
	}
}

void W_START_PSHOP_RECV()
{
	ZCRECV(START_PSHOP_RECV);
	mMYINFO->mCheckSendItemPacket = 0;
	switch (r->tResult)
	{
	case 0:
		mPLAY->mAVATAR_OBJECT[0].mDATA.aPShopState = 1;
		strcpy(mPLAY->mAVATAR_OBJECT[0].mDATA.aPShopName, r->tPShopInfo.mName);
		CopyMemory(&mPSHOPUI->mPSHOP, &r->tPShopInfo, sizeof(PSHOP_INFO));
		mINVENUI->Off();
		if (mEDITBOX->mDataIndex == 14)
			mEDITBOX->Set(0);
		mPSHOPUI->mStallType = 2;
		break;
	case 100:
		CopyMemory(&mPSHOPUI->mPSHOP, &r->tPShopInfo, sizeof(PSHOP_INFO));
		mPSHOPUI->Off();
		mINVENUI->Off();
		mBASICUI->Insert1(2031);
		break;
	case 101:
		mBASICUI->Insert1(2035);
		break;
	case 102:
		mBASICUI->Insert1(2034);
		break;
	case 103:
		mBASICUI->Insert1(2032);
		break;
	case 104:
		mBASICUI->Insert1(2015);
		break;
	case 105:
		mBASICUI->Insert1(2033);
		break;
	}
}

void W_END_PSHOP_RECV()
{
	ZCRECV(END_PSHOP_RECV);
	if (r->tResult == 1)
	{
		mPLAY->mAVATAR_OBJECT[0].mDATA.aPShopState = 0;
		if (mPSHOPUI->mActive)
		{
			mPSHOPUI->mStallType = 1;
			mEDITBOX->Set(14);
			mINVENUI->Set();
		}
	}
	else if (r->tResult == 2)
	{
		mPSHOPUI->Off();
		mBASICUI->Insert1(2110);
		mPSHOPUI->Set(3, mPLAY->mAVATAR_OBJECT[0].mDATA.aName, -1);
	}
}

void W_DEMAND_PSHOP_RECV()
{
	ZCRECV(DEMAND_PSHOP_RECV);
	switch (r->tResult)
	{
	case 0:
	case 3:
		CopyMemory(&mPSHOPUI->mPSHOP, &r->tPShopInfo, sizeof(PSHOP_INFO));
		break;
	case 1:
		mBASICUI->Insert1(583);
		break;
	case 2:
		mBASICUI->Insert1(584);
		break;
	}
}

void W_PSHOP_ITEM_INFO_RECV()
{
	ZCRECV(PSHOP_ITEM_INFO_RECV);
	if (mNPCUI->mCycleTick != r->tCycleTick)
	{
		mNPCUI->mCurChoosePage = 1;
		mNPCUI->mCurChooseBuyItem = 0;
		mNPCUI->mCurPage = -1;
		mNPCUI->mCurCount = 0;
		mNPCUI->mCycleTick = r->tCycleTick;
	}
	if (mNPCUI->mCurCount < 1000)
	{
		mNPCUI->mSellUniqueNumber[mNPCUI->mCurCount] = r->tUniqueNumber;
		strcpy(mNPCUI->mSellName[mNPCUI->mCurCount], r->tAvatarName);
		mNPCUI->mSellPage[mNPCUI->mCurCount] = r->tPage;
		mNPCUI->mSellIndex[mNPCUI->mCurCount] = r->tIndex;
		CopyMemory(mNPCUI->mItemInfo[mNPCUI->mCurCount], r->tPShopItemInfo, 4 * 9);
		CopyMemory(mNPCUI->mSocketInfo[mNPCUI->mCurCount], r->tSocketInfo, 4 * 3);
		mNPCUI->mCurChoosePage = mNPCUI->mCurCount++ / 10 + 1;
	}
}

void W_BUY_PSHOP_RECV()
{
	ZCRECV(BUY_PSHOP_RECV);

	if (r->tResult < 0 || r->tResult > 8)
	{
	}
	mMYINFO->mCheckSendItemPacket = 0;
	if (!mNPCUI->mActive || mNPCUI->nWorkIdx != 33)
		mCHOICEUI->NetworkOK();
	if (mNPCUI->mActive && mNPCUI->nWorkIdx == 33)
	{
		mNPCUI->mCurChoosePage = 1;
		mNPCUI->mCurChooseBuyItem = 0;
		mNPCUI->mCurPage = -1;
		mNPCUI->mCurCount = 0;
		mTRANSFER->T_PSHOP_ITEM_INFO_SEND(mNPCUI->uSearchGrade, mNPCUI->uSearchType);
	}

	switch (r->tResult)
	{
	case 0:
		mMYINFO->mUseAvatar.aMoney -= r->tCost;
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue[0];
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][1] = r->tValue[1];
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][2] = r->tValue[2];
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][3] = r->tValue[3];
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][4] = r->tValue[4];
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][5] = r->tValue[5];
		mMYINFO->mUseAvatar.aInvenSocket[r->tPage][r->tIndex][0] = r->tSocket[0];
		mMYINFO->mUseAvatar.aInvenSocket[r->tPage][r->tIndex][1] = r->tSocket[1];
		mMYINFO->mUseAvatar.aInvenSocket[r->tPage][r->tIndex][2] = r->tSocket[2];
		mBASICUI->Insert1(594);
		break;
	case 1:
		mBASICUI->Insert1(583);
		break;
	case 2:
		mBASICUI->Insert1(584);
		break;
	case 3:
		mBASICUI->Insert1(595);
		break;
	case 4:
		mBASICUI->Insert1(596);
		break;
	case 5:
		mBASICUI->Insert1(597);
		break;
	case 6:
		mMYINFO->mUseAvatar.aMoney += r->tCost;
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][0] = 0;
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][1] = 0;
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][2] = 0;
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
		mMYINFO->mUseAvatar.aInvenSocket[r->tPage][r->tIndex][0] = 0;
		mMYINFO->mUseAvatar.aInvenSocket[r->tPage][r->tIndex][1] = 0;
		mMYINFO->mUseAvatar.aInvenSocket[r->tPage][r->tIndex][2] = 0;
		mBASICUI->Insert1(593);
		break;
	case 7:
		mBASICUI->Insert1(732);
		break;
	case 8:
		mBASICUI->Insert1(2237);
		mPSHOPUI->Off();
		break;
	}
}

void W_GET_DEPUTY_PSHOP_RECV()
{
	int index01, index02;

	ZCRECV(GET_DEPUTY_PSHOP_RECV);

	switch (r->tSort)
	{
	case 0:
		//sprintf(mPSHOPUI->mPSHOP.mName, "%s %s", r->tProxyUser.tAvatarName, mMESSAGE->Return(2053));
		sprintf(mPSHOPUI->mPSHOP.mName, "%s", r->tProxyUser.tAvatarName);
		mPSHOPUI->mPSHOP.mUniqueNumber = 0;
		mPSHOPUI->mMoney = r->tProxyUser.tMoney;
		mPSHOPUI->mBigMoney = r->tProxyUser.tBigMoney;
		for (index01 = 0; index01 < MAX_PSHOP_PAGE_NUM; index01++)
		{
			for (index02 = 0; index02 < MAX_PSHOP_SLOT_NUM; index02++)
			{
				mPSHOPUI->mPSHOP.mItemInfo[index01][index02][0] = r->tProxyUser.tItem[index01][index02].ID;
				mPSHOPUI->mPSHOP.mItemInfo[index01][index02][1] = r->tProxyUser.tItem[index01][index02].Quantity;
				mPSHOPUI->mPSHOP.mItemInfo[index01][index02][2] = r->tProxyUser.tItem[index01][index02].Value;
				mPSHOPUI->mPSHOP.mItemInfo[index01][index02][3] = r->tProxyUser.tItem[index01][index02].Serial;
				mPSHOPUI->mPSHOP.mItemInfo[index01][index02][4] = r->tProxyUser.tItem[index01][index02].Price;
				mPSHOPUI->mPSHOP.mItemInfo[index01][index02][5] = -1;
				mPSHOPUI->mPSHOP.mItemInfo[index01][index02][6] = -1;
				mPSHOPUI->mPSHOP.mItemInfo[index01][index02][7] = -1;
				mPSHOPUI->mPSHOP.mItemInfo[index01][index02][8] = -1;
				mPSHOPUI->mPSHOP.mSocketInfo[index01][index02][0] = r->tProxyUser.tSocket[index01][index02][0];
				mPSHOPUI->mPSHOP.mSocketInfo[index01][index02][1] = r->tProxyUser.tSocket[index01][index02][1];
				mPSHOPUI->mPSHOP.mSocketInfo[index01][index02][2] = r->tProxyUser.tSocket[index01][index02][2];
			}
		}
		mPSHOPUI->mActive = 1;
		mPSHOPUI->mMainModel = emOnLine;
		mINVENUI->Set();
		break;
	case 1:
		mCBOXUI->Set(54, aEmptyChar, mMESSAGE->Return(2088));
		return;
	case 100:
	case 102:
	case 103:
		mBASICUI->Insert1(2032);
		return;
	case 101:
		mBASICUI->Insert1(2054);
		return;
	}
	switch (r->tResult)
	{
	case 1:
		mEDITBOX->Set(14);
		SetWindowTextA(mEDITBOX->mDATA[13], aEmptyChar);
		mPSHOPUI->mStallType = 5;
		mPSHOPUI->pMode = 2;
		break;
	case 2:
		mPSHOPUI->mStallType = 6;
		break;
	case 3:
		mPSHOPUI->mStallType = 7;
		break;
	}
}

void W_SET_DEPUTY_PSHOP_RECV()
{
	int index01, index02;
	ZCRECV(SET_DEPUTY_PSHOP_RECV);

	mMYINFO->mCheckSendItemPacket = 0;
	switch (r->tResult)
	{
	case 1:
	case 2:
	case 3:
	case 4:
		mPSHOPUI->Off();
		mINVENUI->Off();
		mCHOICEUI->NetworkNO();
		mBASICUI->Insert1(2032);
		break;
	case 5:
		mPSHOPUI->Off();
		mINVENUI->Off();
		mCHOICEUI->NetworkNO();
		mBASICUI->Insert1(2066);
		break;
	case 100:
		mPSHOPUI->Off();
		mINVENUI->Off();
		mCHOICEUI->NetworkNO();
		mBASICUI->Insert1(2054);
		break;
	case 101:
		mPSHOPUI->Off();
		mINVENUI->Off();
		mCHOICEUI->NetworkNO();
		mBASICUI->Insert1(2055);
		break;
	case 102:
		mPSHOPUI->Off();
		mINVENUI->Off();
		mCHOICEUI->NetworkNO();
		mBASICUI->Insert1(2056);
		break;
	case 103:
		mPSHOPUI->Off();
		mINVENUI->Off();
		mCHOICEUI->NetworkNO();
		mBASICUI->Insert1(2057);
		break;
	case 104:
		mPSHOPUI->Off();
		mINVENUI->Off();
		mCHOICEUI->NetworkNO();
		mBASICUI->Insert1(2058);
		break;
	case 105:
		mPSHOPUI->Off();
		mINVENUI->Off();
		mCHOICEUI->NetworkNO();
		mBASICUI->Insert1(2237);
		break;
	case 0:
	case 1000:
		//sprintf(mPSHOPUI->mPSHOP.mName, "%s %s", r->tProxyUser.tAvatarName, mMESSAGE->Return(2053));
		sprintf(mPSHOPUI->mPSHOP.mName, "%s", r->tProxyUser.tAvatarName);
		for (index01 = 0; index01 < MAX_PSHOP_PAGE_NUM; index01++)
		{
			for (index02 = 0; index02 < MAX_PSHOP_SLOT_NUM; index02++)
			{
				mPSHOPUI->mPSHOP.mItemInfo[index01][index02][0] = r->tProxyUser.tItem[index01][index02].ID;
				mPSHOPUI->mPSHOP.mItemInfo[index01][index02][1] = r->tProxyUser.tItem[index01][index02].Quantity;
				mPSHOPUI->mPSHOP.mItemInfo[index01][index02][2] = r->tProxyUser.tItem[index01][index02].Value;
				mPSHOPUI->mPSHOP.mItemInfo[index01][index02][3] = r->tProxyUser.tItem[index01][index02].Serial;
				mPSHOPUI->mPSHOP.mItemInfo[index01][index02][4] = r->tProxyUser.tItem[index01][index02].Price;
				mPSHOPUI->mPSHOP.mItemInfo[index01][index02][5] = -1;
				mPSHOPUI->mPSHOP.mItemInfo[index01][index02][6] = -1;
				mPSHOPUI->mPSHOP.mItemInfo[index01][index02][7] = -1;
				mPSHOPUI->mPSHOP.mItemInfo[index01][index02][8] = -1;
				mPSHOPUI->mPSHOP.mSocketInfo[index01][index02][0] = r->tProxyUser.tSocket[index01][index02][0];
				mPSHOPUI->mPSHOP.mSocketInfo[index01][index02][1] = r->tProxyUser.tSocket[index01][index02][1];
				mPSHOPUI->mPSHOP.mSocketInfo[index01][index02][2] = r->tProxyUser.tSocket[index01][index02][2];
			}
		}
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue1[0];
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][1] = r->tValue1[1];
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][2] = r->tValue1[2];
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][3] = r->tValue1[3];
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][4] = r->tValue1[4];
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][5] = r->tValue1[5];
		mMYINFO->mUseAvatar.aInvenSocket[r->tPage][r->tIndex][0] = r->tValue1[6];
		mMYINFO->mUseAvatar.aInvenSocket[r->tPage][r->tIndex][1] = r->tValue1[7];
		mMYINFO->mUseAvatar.aInvenSocket[r->tPage][r->tIndex][2] = r->tValue1[8];
		mMYINFO->mUseAvatar.aMoney -= r->tMoney;
		mCHOICEUI->NetworkOK();
		if (mNPCUI->mActive && mNPCUI->nWorkIdx == 33 && r->tResult == 1000)
		{
			mNPCUI->mCurChoosePage = 1;
			mNPCUI->mCurChooseBuyItem = 0;
			mNPCUI->mCurPage = -1;
			mNPCUI->mCurCount = 0;
			mTRANSFER->T_PSHOP_ITEM_INFO_SEND(mNPCUI->uSearchGrade, mNPCUI->uSearchType);
		}
		mBASICUI->Insert1(r->tResult == 1000 ? 2112 : 2113);
		break;
	}
}

void W_SET_DEPUTY_PSHOP_MONEY_RECV()
{
	ZCRECV(SET_DEPUTY_PSHOP_MONEY_RECV);
	mMYINFO->mCheckSendItemPacket = 0;
	switch (r->tResult)
	{
	case 0:
		mPSHOPUI->mMoney = 0;
		mPSHOPUI->mBigMoney = 0;
		mMYINFO->mUseAvatar.aMoney += r->tMoney;
		mMYINFO->mUseAvatar.aBigMoney += r->tBigMoney;
		mBASICUI->Insert1(2051);
		break;
	case 1:
		mBASICUI->Insert1(101);
		break;
	case 2:
		mBASICUI->Insert1(2050);
		break;
	case 3:
		mBASICUI->Insert1(2032);
		break;
	case 4:
		mBASICUI->Insert1(2052);
		break;
	}
}

void W_PROCESS_QUEST_RECV()
{
	int index01;
	ZCRECV(PROCESS_QUEST_RECV);

	mMYINFO->mCheckSendItemPacket = 0;
	switch (r->tSort)
	{
	case 1:
		if (r->tPage != -1)
		{
			mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][0] = mNPCUI->nQUEST->qSolution[0];
			mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][1] = r->tXPost;
			mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][2] = r->tYPost;
			mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
			mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
			mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
		}
		++mMYINFO->mUseAvatar.aQuestInfo[0];
		mMYINFO->mUseAvatar.aQuestInfo[1] = 1;
		mMYINFO->mUseAvatar.aQuestInfo[2] = mNPCUI->nQUEST->qSort;
		if (mNPCUI->nQUEST->qSort == 6)
			mMYINFO->mUseAvatar.aQuestInfo[3] = 1;
		else
			mMYINFO->mUseAvatar.aQuestInfo[3] = mNPCUI->nQUEST->qSolution[0];
		if (mNPCUI->nQUEST->qSort == 6)
			mMYINFO->mUseAvatar.aQuestInfo[4] = mNPCUI->nQUEST->qSolution[0];
		else
			mMYINFO->mUseAvatar.aQuestInfo[4] = 0;
		GSOUND::Play(&mGDATA->mSOUND_05[297], 0, 100, 1);
		mBASICUI->Insert1(109);
		mQUESTUI->Set(1);
		break;
	case 2:
		GSOUND::Play(&mGDATA->mSOUND_05[298], 0, 100, 1);
		mBASICUI->Insert1(432);
		if (r->tPage != -1)
		{
			mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][0] = mMYINFO->ReturnItemNumberForQuestReward();
			mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][1] = r->tXPost;
			mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][2] = r->tYPost;
			mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][3] = mMYINFO->ReturnItemQuantityForQuestReward();
			mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
			mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
			mINVENUI->Set();
			mINVENUI[0].uIndex = r->tPage;
		}
		for (index01 = 0; index01 < 3; index01++)
		{
			switch (mNPCUI->nQUEST->qReward[index01][0])
			{
			case 2:
				if (!mUTIL->CheckOverMaximum(mMYINFO->mUseAvatar.aMoney, mNPCUI->nQUEST->qReward[index01][1]))
				{
					mMYINFO->mUseAvatar.aMoney += mNPCUI->nQUEST->qReward[index01][1];
					mBASICUI->Insert1(428);
				}
				break;
			case 3:
				mMYINFO->mUseAvatar.aKillOtherTribe += mNPCUI->nQUEST->qReward[index01][1];
				mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe += mNPCUI->nQUEST->qReward[index01][1];
				mBASICUI->Insert1(429);
				break;
			case 4:
				mBASICUI->Insert1(430);
				break;
			case 5:
				mMYINFO->mUseAvatar.aTeacherPoint += mNPCUI->nQUEST->qReward[index01][1];
				mBASICUI->Insert1(431);
				break;
			case 6:
				mBASICUI->Insert1(427);
				break;
			}
		}
		switch (mMYINFO->mUseAvatar.aQuestInfo[2])
		{
		case 2:
		case 3:
		case 4:
			mMYINFO->DeleteQuestItem(mNPCUI->nQUEST->qSolution[0]);
			break;
		case 6:
			mMYINFO->DeleteQuestItem(mNPCUI->nQUEST->qSolution[1]);
			break;
		}
		mMYINFO->mUseAvatar.aQuestInfo[1] = 0;
		mMYINFO->mUseAvatar.aQuestInfo[2] = 0;
		mMYINFO->mUseAvatar.aQuestInfo[3] = 0;
		mMYINFO->mUseAvatar.aQuestInfo[4] = 0;
		mMYINFO->mCheckQuestCall = 0;
		mMYINFO->mQuestCallPostTime = mApp->hPresentElapsedSeconds - 590.0f;
		break;
	case 3:
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][0] = mNPCUI->nQUEST->qSolution[0];
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][1] = r->tXPost;
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][2] = r->tYPost;
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
		mINVENUI->Set();
		mINVENUI[0].uIndex = r->tPage;
		GSOUND::Play(&mGDATA->mSOUND_05[300], 0, 100, 1);
		mBASICUI->Insert1(433);
		break;
	case 4:
		r->tPage = mMYINFO->ChangeQuestItem(mNPCUI->nQUEST->qSolution[0], mNPCUI->nQUEST->qSolution[1]);
		if (!r->tPage || r->tPage == 1 && mMYINFO->mUseAvatar.aInventoryDate > 0)
		{
			mINVENUI->Set();
			mINVENUI[0].uIndex = r->tPage;
		}
		mMYINFO->mUseAvatar.aQuestInfo[3] = 2;
		mMYINFO->mUseAvatar.aQuestInfo[4] = mNPCUI->nQUEST->qSolution[1];
		GSOUND::Play(&mGDATA->mSOUND_05[300], 0, 100, 1);
		mBASICUI->Insert1(434);
		break;
	case 5:
		GSOUND::Play(&mGDATA->mSOUND_05[299], 0, 100, 1);
		mBASICUI->Insert1(435);
		mQUESTUI->Set(2);
		mMYINFO->mUseAvatar.aQuestInfo[1] = 0;
		mMYINFO->mUseAvatar.aQuestInfo[2] = 0;
		mMYINFO->mUseAvatar.aQuestInfo[3] = 0;
		mMYINFO->mUseAvatar.aQuestInfo[4] = 0;
		mMYINFO->mCheckQuestCall = 0;
		mMYINFO->mQuestCallPostTime = mApp->hPresentElapsedSeconds - 590.0f;
		break;
	case 6:
		++mMYINFO->mUseAvatar.aQuestInfo[4];
		GSOUND::Play(&mGDATA->mSOUND_05[300], 0, 100, 1);
		mBASICUI->Insert1(436);
		break;
	case 7:
		GSOUND::Play(&mGDATA->mSOUND_05[300], 0, 100, 1);
		mBASICUI->Insert1(438);
		break;
	case 8:
		++mMYINFO->mUseAvatar.aQuestInfo[4];
		GSOUND::Play(&mGDATA->mSOUND_05[300], 0, 100, 1);
		mBASICUI->Insert1(437);
		break;
	case 9:
		++mMYINFO->mUseAvatar.aQuestInfo[4];
		GSOUND::Play(&mGDATA->mSOUND_05[300], 0, 100, 1);
		mBASICUI->Insert1(439);
		break;
	}
}

void W_CHANGE_TO_TRIBE4_RECV()
{
	ZCRECV(CHANGE_TO_TRIBE4_RECV);

	mMYINFO->mCheckSendItemPacket = 0;
	if (r->tResult)
	{
		if (r->tResult == 1)
		{
			mBASICUI->Insert1(966);
		}
	}
	else
	{
		if (mMYINFO->mUseAvatar.aTribe == 3)
		{
			--mMYINFO->mUseAvatar.aReturnTribeNum;
			mMYINFO->mUseAvatar.aTribe = mMYINFO->mUseAvatar.aPreviousTribe;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aTribe = mMYINFO->mUseAvatar.aPreviousTribe;
			mMYINFO->mUseAvatar.aQuestInfo[0] = mQUEST->ReturnMaxStep(mMYINFO->mUseAvatar.aPreviousTribe);
			mMYINFO->mUseAvatar.aQuestInfo[1] = 0;
			mMYINFO->mUseAvatar.aQuestInfo[2] = 0;
			mMYINFO->mUseAvatar.aQuestInfo[3] = 0;
			mMYINFO->mUseAvatar.aQuestInfo[4] = 0;
			mBASICUI->Insert1(1443);
		}
		else
		{
			mMYINFO->mUseAvatar.aTribe = 3;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aTribe = 3;
			mMYINFO->mUseAvatar.aQuestInfo[0] = 0;
			mMYINFO->mUseAvatar.aQuestInfo[1] = 0;
			mMYINFO->mUseAvatar.aQuestInfo[2] = 0;
			mMYINFO->mUseAvatar.aQuestInfo[3] = 0;
			mMYINFO->mUseAvatar.aQuestInfo[4] = 0;
			mBASICUI->Insert1(260);
		}
		mPLAY->ReturnToBonSung(0);
	}
}

#undef USE_EMOTION
#ifdef USE_EMOTION
int SwapEmotion()
{
	int i;
	int cnum = mBASICUI->mChatViewLast;
	if (cnum == MAX_CHAT_NUM)
	{
		for (i = 0; i < cnum - 1; i++)
		{
			my.mEmotionCode[i] = my.mEmotionCode[i + 1];
		}
		cnum = i;
	}
	return cnum;
}
int CreateEmotion(char* tContent)
{
	int result = 0;
	std::string str(tContent);
	std::size_t foundgg = str.find("/gg");
	std::size_t foundlv = str.find("/lv");
	std::size_t foundheh = str.find("/heh");
	std::size_t foundDollar = str.find("/$");
	std::size_t foundQue = str.find("/?");
	//printf( "mBASICUI->mChatViewLast=%d\r\n", mBASICUI->mChatViewLast );
	int cnum = SwapEmotion();
	if (foundgg != std::string::npos)
	{
		my.mEmotionCode[cnum] = 1;
		if (foundgg > 0 && foundgg <= 57)
			sprintf(&tContent[foundgg], "%s", &str.c_str()[foundgg + 3]);
		else
			sprintf(tContent, "%s", &str.c_str()[3]);
	}
	else if (foundlv != std::string::npos)
	{
		my.mEmotionCode[cnum] = 2;
		if (foundlv > 0 && foundlv <= 57)
			sprintf(&tContent[foundlv], "%s", &str.c_str()[foundlv + 3]);
		else
			sprintf(tContent, "%s", &str.c_str()[3]);
	}
	else if (foundheh != std::string::npos)
	{
		my.mEmotionCode[cnum] = 3;
		if (foundheh > 0 && foundheh <= 56)
			sprintf(&tContent[foundheh], "%s", &str.c_str()[foundheh + 4]);
		else
			sprintf(tContent, "%s", &str.c_str()[4]);
	}
	else if (foundDollar != std::string::npos)
	{
		my.mEmotionCode[cnum] = 4;
		if (foundDollar > 0 && foundDollar <= 58)
			sprintf(&tContent[foundDollar], "%s", &str.c_str()[foundDollar + 2]);
		else
			sprintf(tContent, "%s", &str.c_str()[2]);
	}
	else if (foundQue != std::string::npos)
	{
		my.mEmotionCode[cnum] = 5;
		if (foundQue > 0 && foundQue <= 58)
			sprintf(&tContent[foundQue], "%s", &str.c_str()[foundQue + 2]);
		else
			sprintf(tContent, "%s", &str.c_str()[2]);
	}
	else
	{
		my.mEmotionCode[cnum] = 0;
	}
	result = my.mEmotionCode[cnum];
	return result;
}
void CreateEmoHead(int i, int emoCode, char* tAvatarName)
{
	if (i >= 0 && i <= 999)
	{
		my.mAvatarEmo[mPLAY->mAVATAR_OBJECT[i].mServerIndex] = emoCode;
		return;
	}

	for (i = 0; i < mPLAY->MAX_AVATAR_OBJECT; ++i)
	{
		if (mPLAY->mAVATAR_OBJECT[i].mCheckValidState && !strcmp(mPLAY->mAVATAR_OBJECT[i].mDATA.aName, tAvatarName))
		{
			mPLAY->mAVATAR_OBJECT[i].mCheckNormalChat = 1;
			mPLAY->mAVATAR_OBJECT[i].mFrameNormalChat = mApp->hPresentElapsedSeconds;

			my.mAvatarEmo[mPLAY->mAVATAR_OBJECT[i].mServerIndex] = emoCode;
			return;
		}
	}
}
#endif

#if defined(USE_ITEM_LINK_V2)
typedef enum ECHAT_TYPE {
	NORMAL = 0,
	SECRET1,
	SECRET2,
	PARTY,
	GNOTICE,
	GCHAT,
	CLAN,
	SHOUT,
	TRIBE_NOTICE1,
	TRIBE_NOTICE2,
	TRIBE_NOTIFY,
	WORLD_CHAT,
} ECHAT_TYPE;

int  SwapChatLink()
{
	int i;
	int cnum = mBASICUI->mChatViewLast;
	if (cnum == MAX_CHAT_NUM)
	{
		for (i = 0; i < cnum - 1; i++)
		{
			memcpy(my.cItemLinkOwner[i], my.cItemLinkOwner[i + 1], MAX_AVATAR_NAME_LENGTH);
			my.cItemLink[i].iIndex = my.cItemLink[i + 1].iIndex;
		}
		cnum = i;
	}
	return cnum;
}

BOOL CreateChatLink(char* tString, char* tAvatarName, char* tContent, ECHAT_TYPE tChatType, ITEM_LINK_INFO r)
{
	int cnum = SwapChatLink();

	ITEM_INFO* tITEM_INFO;
	BOOL isItemLink = FALSE;
	size_t len = strlen(tContent);

	if (r.iIndex)
	{
		isItemLink = r.iIndex;
		my.cItemLink[cnum].iIndex = r.iIndex;
		my.cItemLink[cnum].iActivity = r.iActivity;
		my.cItemLink[cnum].iValue = r.iValue;
		my.cItemLink[cnum].iSocket[0] = r.iSocket[0];
		my.cItemLink[cnum].iSocket[1] = r.iSocket[1];
		my.cItemLink[cnum].iSocket[2] = r.iSocket[2];
		memcpy(my.cItemLinkOwner[cnum], tAvatarName, MAX_AVATAR_NAME_LENGTH);
	}
	else
	{
		my.cItemLink[cnum].iIndex = 0;
		memset(my.cItemLinkOwner[cnum], 0, MAX_AVATAR_NAME_LENGTH);
	}

	tITEM_INFO = mITEM->Search(my.cItemLink[cnum].iIndex);
	char* iName = aEmptyChar;
	if (tITEM_INFO)
		iName = tITEM_INFO->iName;
	if (tChatType == NORMAL)
	{
		if (isItemLink)
		{
			sprintf(tString, "[%s] [@%s] %s", tAvatarName, iName, tContent);
		}
		else
		{
			sprintf(tString, "[%s] %s", tAvatarName, tContent);
		}
	}
	else if (tChatType == SECRET1)
	{
		if (isItemLink)
		{
			sprintf(tString, "%s [@%s] %s", mMESSAGE->Return(302), iName, tContent);
		}
		else
		{
			sprintf(tString, "%s %s", mMESSAGE->Return(302), tContent);
		}
	}
	else if (tChatType == SECRET2)
	{
		if (isItemLink)
		{
			sprintf(tString, "%s [%s] [@%s] %s", mMESSAGE->Return(302), tAvatarName, iName, tContent);
		}
		else
		{
			sprintf(tString, "%s [%s] %s", mMESSAGE->Return(302), tAvatarName, tContent);
		}
	}
	else if (tChatType == PARTY || tChatType == GNOTICE || tChatType == GCHAT || tChatType == CLAN || tChatType == TRIBE_NOTICE1 || tChatType == TRIBE_NOTICE2 || tChatType == SHOUT)
	{
		int messageID = 0;
		switch (tChatType)
		{
		case PARTY:         messageID = 350; break;
		case GNOTICE:       messageID = 543; isItemLink = FALSE; break;
		case GCHAT:         messageID = 416; break;
		case CLAN:          messageID = 113; break;
		case TRIBE_NOTICE1: messageID = 840; isItemLink = FALSE; break;
		case TRIBE_NOTICE2: messageID = 841; isItemLink = FALSE; break;
		case SHOUT:         messageID = 114; break;
		}
		if (isItemLink)
		{
			sprintf(tString, "%s [%s] [@%s] %s", mMESSAGE->Return(messageID), tAvatarName, iName, tContent);
		}
		else
		{
			sprintf(tString, "%s [%s] %s", mMESSAGE->Return(messageID), tAvatarName, tContent);
		}
	}
	else if (tChatType == TRIBE_NOTIFY)
	{
		isItemLink = FALSE;

#ifndef LNW33

		if (isItemLink)
		{
			sprintf(tString, "(World) [%s] is announcing: [@%s] %s", tAvatarName, iName, tContent);
		}
		else
		{
			sprintf(tString, "(World) [%s] is announcing: %s", tAvatarName, tContent);
		}
#else

		sprintf(tString, "[%s] %s", tAvatarName, tContent);

#endif
	}
	else if (tChatType == WORLD_CHAT)
	{
		isItemLink = FALSE;

		if (isItemLink)
		{
			sprintf(tString, "(World) [%s] is announcing: [@%s] %s", tAvatarName, iName, tContent);
		}
		else
		{
			sprintf(tString, "(World) [%s] is announcing: %s", tAvatarName, tContent);
		}
	}
	return isItemLink;
}
#endif

void W_GENERAL_CHAT_RECV()
{
	char tString[1000];
	int i;

	ZCRECV(GENERAL_CHAT_RECV);

#ifdef USE_EMOTION
	int cEmo = CreateEmotion(r->tContent);
#endif

	if (mBASICUI->mNormalChatCheck == 1)
	{
#if defined(USE_ITEM_LINK_V2)
		CreateChatLink(tString, r->tAvatarName, r->tContent, NORMAL, r->tLink);
#else
		sprintf(tString, "[%s] %s", r->tAvatarName, r->tContent);
#endif

		mBASICUI->Insert2(tString, mFONTCOLOR->mSystemColor[1], r->tAvatarName);
	}
	for (i = 0; i < mPLAY->MAX_AVATAR_OBJECT; ++i)
	{
		if (mPLAY->mAVATAR_OBJECT[i].mCheckValidState && !strcmp(mPLAY->mAVATAR_OBJECT[i].mDATA.aName, r->tAvatarName))
		{
			mPLAY->mAVATAR_OBJECT[i].mCheckNormalChat = 1;
			mPLAY->mAVATAR_OBJECT[i].mFrameNormalChat = mApp->hPresentElapsedSeconds;

#ifdef USE_EMOTION
			CreateEmoHead(i, cEmo, r->tAvatarName);
#endif

			strcpy(mPLAY->mAVATAR_OBJECT[i].mContentNormalChat, r->tContent);

			return;
		}
	}
}

void W_SECRET_CHAT_RECV()
{
	char tString[1000];

	ZCRECV(SECRET_CHAT_RECV);

#ifdef USE_EMOTION
	int cEmo = CreateEmotion(r->tContent);
#endif

	switch (r->tResult)
	{
	case 0:
		bsprintf("[%s]%s", r->tAvatarName, mMESSAGE->Return(299));

#if defined(USE_ITEM_LINK_V2)
		CreateChatLink(tString, r->tAvatarName, r->tContent, SECRET1, r->tLink);
#else
		sprintf(tString, "%s %s", mMESSAGE->Return(302), r->tContent);
#endif

		mBASICUI->Insert2(tString, mFONTCOLOR->mSystemColor[2], aEmptyChar);
		break;
	case 1:
		bsprintf("[%s]%s", r->tAvatarName, mMESSAGE->Return(300));
		break;
	case 2:
		bsprintf("[%s]%s", r->tAvatarName, mMESSAGE->Return(301));
		break;
	case 3:
		if (r->tAuthType >= 1 || mGAMEOPTION->mWhisperAccept)
		{
			GSOUND::Play(&mGDATA->mSOUND_05[190], 0, 100, 1);

#if defined(USE_ITEM_LINK_V2)
			CreateChatLink(tString, r->tAvatarName, r->tContent, SECRET2, r->tLink);
#else
			sprintf(tString, "%s [%s] %s", mMESSAGE->Return(302), r->tAvatarName, r->tContent);
#endif

			mBASICUI->Insert2(tString, mFONTCOLOR->mSystemColor[2], r->tAvatarName);
		}
		else
		{
			mBASICUI->Insert1(370);
		}
		break;
	}
}

void W_GENERAL_SHOUT_RECV()
{
	char tString[1000];

	ZCRECV(GENERAL_SHOUT_RECV);

#ifdef USE_EMOTION
	int cEmo = CreateEmotion(r->tContent);
#endif

	if (mBASICUI->mShoutChatCheck == 1)
	{
#if defined(USE_ITEM_LINK_V2)
		CreateChatLink(tString, r->tAvatarName, r->tContent, SHOUT, r->tLink);
#else
		sprintf(tString, "%s [%s] %s", mMESSAGE->Return(114), r->tAvatarName, r->tContent);
#endif

		mBASICUI->Insert2(tString, mFONTCOLOR->mSystemColor[3], r->tAvatarName);
	}
}

void W_GET_CASH_SIZE_RECV()
{
	ZCRECV(GET_CASH_SIZE_RECV);

	if (r->tSort == 1)
		mNPCUI->Init_021(2, r->tCashSize);
}

void W_BUY_CASH_ITEM_RECV()
{
	int tCashSize2;
	char tString[1000];
	ZCRECV(BUY_CASH_ITEM_RECV);

	mMYINFO->mCheckSendItemPacket = 0;

	switch (r->tResult)
	{
	case 0:
		tCashSize2 = mNPCUI->mCashSize - r->tCashSize;
		mMYINFO->mUseAvatar.aCapsuleCashPoint += 2 * ((mNPCUI->mCashSize - r->tCashSize) / 10);
		mNPCUI->mCashSize = r->tCashSize;
		CopyMemory(wInventory[r->tPage][r->tIndex], r->tValue, _int * 6);
		mBASICUI->Insert1(681);
		break;
	case 1:
		mBASICUI->Insert1(682);
		break;
	case 2:
	case 4:
		mBASICUI->Insert1(683);
		break;
	case 3:
		mNPCUI->OffForClickNPC();
		mBASICUI->Insert1(683);
		mNPCUI->mResetCashItemInfo = 1;
		mNPCUI->mValidCashItemInfo = 0;
		break;
	case 5:
		mBASICUI->Insert1(2241);
		break;
	case 6:
		mBASICUI->Insert1(2242);
		break;
	case 7:
		mBASICUI->Insert1(2267);
		break;
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
	case 16:
	case 17:
	case 18:
	case 19:
	case 20:
	case 21:
	case 22:
	case 23:
	case 24:
	case 25:
	case 26:
	case 27:
	case 28:
		sprintf(tString, mMESSAGE->Return(2958), r->tResult);
		mBASICUI->Insert1(tString);
		break;

	default:

		switch (r->tResult)
		{
		case 50700:
			mBASICUI->Insert1(2951);
			break;
		case 50701:
			mBASICUI->Insert1(2952);
			break;
		case 50702:
			mBASICUI->Insert1(2953);
			break;
		case 50703:
			mBASICUI->Insert1(2954);
			break;
		case 50704:
			mBASICUI->Insert1(2955);
			break;
		case 50705:
			mBASICUI->Insert1(2956);
			break;
		case 50900:
			mBASICUI->Insert1(2957);
			break;

		case 60704:
			mBASICUI->Insert1("[SYSTEM] The purchase request quantity is wrong");
			break;
		}

		return;
	}
}

void W_DUEL_ASK_RECV()
{
	char tString[1000];
	ZCRECV(DUEL_ASK_RECV);

	if (mGAMEOPTION->mDuelAccept)
	{
		sprintf(tString, "[%s]%s", r->tAvatarName, r->tSort == 1 ? mMESSAGE->Return(305) : mMESSAGE->Return(426));
		mCBOXUI->Set(8, tString, mMESSAGE->Return(306));
	}
	else
	{
		mTRANSFER->T_DUEL_ANSWER_SEND(2);
		mBASICUI->Insert1(304);
	}
}

void W_DUEL_CANCEL_RECV()
{
	if (mCBOXUI->mActive && mCBOXUI->mIndex == 8)
		mCBOXUI->Off();
	mBASICUI->Insert1(307);
}

void W_DUEL_ANSWER_RECV()
{
	ZCRECV(DUEL_ANSWER_RECV);

	if (mMBOXUI->mActive && mMBOXUI->mIndex == 4)
		mMBOXUI->Off();
	switch (r->tAnswer)
	{
	case 0:
	case 1:
	case 2:
	case 3:
	case 4:
	case 5:
		mBASICUI->Insert1(308 + r->tAnswer);
		if (r->tAnswer == 0)
		{
			mTRANSFER->T_DUEL_START_SEND();
		}
		break;
	}
}

void W_DUEL_START_RECV()
{
	char tString[1000];
	ZCRECV(DUEL_START_RECV);
	GSOUND::Play(&mGDATA->mSOUND_05[79], 0, 100, 1);
	mMYINFO->mSelectObjSort = 0;
	mPLAY->mAVATAR_OBJECT[0].mDATA.aDuelState[0] = r->tDuelState[0];
	mPLAY->mAVATAR_OBJECT[0].mDATA.aDuelState[1] = r->tDuelState[1];
	mPLAY->mAVATAR_OBJECT[0].mDATA.aDuelState[2] = r->tDuelState[2];
	mMYINFO->mEatDrugStateForAuto = r->tEatDrugState;
	sprintf(tString, "%s [%d]%s", mMESSAGE->Return(314), r->tRemainTime, mMESSAGE->Return(315));
	mBASICUI->Insert1(tString, 1);
}

void W_DUEL_TIME_INFO()
{
	char tString[1000];
	ZCRECV(DUEL_TIME_INFO);
	sprintf(tString, "%s [%d]%s", mMESSAGE->Return(314), r->tRemainTime, mMESSAGE->Return(316));
	mBASICUI->Insert1(tString, 1);
}

void W_DUEL_END_RECV()
{
	ZCRECV(DUEL_END_RECV);
	switch (r->tResult)
	{
	case 0:
		mBASICUI->Insert1(317);
		break;
	case 1:
	case 2:
		mBASICUI->Insert1(mPLAY->mAVATAR_OBJECT[0].mDATA.aDuelState[2] == r->tResult ? mMESSAGE->Return(318) : mMESSAGE->Return(319));
		break;
	case 3:
		mBASICUI->Insert1(320);
		break;
	}
	mMYINFO->mSelectObjSort = 0;
	mPLAY->mAVATAR_OBJECT[0].mDATA.aDuelState[0] = 0;
	mPLAY->mAVATAR_OBJECT[0].mDATA.aDuelState[1] = 0;
	mPLAY->mAVATAR_OBJECT[0].mDATA.aDuelState[2] = 0;
	mMYINFO->mEatDrugStateForAuto = 1;
}

void W_TRADE_ASK_RECV()
{
	char tString[1000];

	ZCRECV(TRADE_ASK_RECV);

	if (mGAMEOPTION->mTradeAccept)
	{
		strcpy(mTRADEUI->mTradeName, r->tAvatarName);
		mTRADEUI->mTradeLevel = r->tLevel;
		sprintf(tString, "[%s]%s", r->tAvatarName, mMESSAGE->Return(325));
		mCBOXUI->Set(9, tString, mMESSAGE->Return(326));
	}
	else
	{
		mTRANSFER->T_TRADE_ANSWER_SEND(2);
		mBASICUI->Insert1(324);
	}
}

void W_TRADE_CANCEL_RECV()
{
	if (mCBOXUI->mActive && mCBOXUI->mIndex == 9)
		mCBOXUI->Off();
	mBASICUI->Insert1(327);
}

void W_TRADE_ANSWER_RECV()
{
	ZCRECV(TRADE_ANSWER_RECV);

	if (mMBOXUI->mActive && mMBOXUI->mIndex == 5)
		mMBOXUI->Off();
	switch (r->tAnswer)
	{
	case 0:
		mBASICUI->Insert1(328);
		strcpy(mTRADEUI->mTradeName, mAVATARUI[0].mAvatarname);
		mTRADEUI->mTradeLevel = mAVATARUI[0].mLevel2 + mAVATARUI[0].mLevel1;
		mTRANSFER->T_TRADE_START_SEND();
		break;
	case 1:
		mBASICUI->Insert1(329);
		break;
	case 2:
		mBASICUI->Insert1(330);
		break;
	case 3:
		mBASICUI->Insert1(331);
		break;
	case 4:
		mBASICUI->Insert1(332);
		break;
	case 5:
		mBASICUI->Insert1(333);
		break;
	case 6:
		mBASICUI->Insert1(2237);
		break;
#ifdef TOURNAMENT_REGISTER
	case 7:
		mBASICUI->Insert1("You cannot trade with a registered tournament account.");
		break;
#endif
	}
}

void W_TRADE_START_RECV()
{
	ZCRECV(TRADE_START_RECV);

	mTRADEUI->Set(r->tTradeMoney, r->tTrade, r->tTradeSocket, r->tBigTradeMoney);
	mBASICUI->Insert1(334);
}

void W_TRADE_STATE_RECV()
{
	ZCRECV(TRADE_STATE_RECV);

	mTRADEUI->mTradeMoney = r->tTradeMoney;
	CopyMemory(mTRADEUI->mTradeItem, r->tTrade, sizeof(r->tTrade));
	CopyMemory(mTRADEUI->mTradeItemSocket, r->tTradeSocket, sizeof(r->tTradeSocket));
	mTRADEUI->mTradeBigMoney = r->tBigTradeMoney;
}

void W_TRADE_MENU_RECV()
{
	ZCRECV(TRADE_MENU_RECV);
	switch (r->tCheckMe)
	{
	case 0:
		++mTRADEUI->mTradeMenuState[0];
		break;
	case 1:
		++mTRADEUI->mTradeMenuState[1];
		break;
	case 2:
		mBASICUI->Insert1(2237);
		break;
	}
}

void W_TRADE_END_RECV()
{
	int i;
	ZCRECV(TRADE_END_RECV);

	if (r->tResult)
	{
		if (r->tResult == 1)
		{
			mINVENUI->Off();
			mTRADEUI->Off(0);
			mBASICUI->Insert1(327);
		}
	}
	else
	{
		mMYINFO->mUseAvatar.aTradeMoney = mTRADEUI->mTradeMoney;
		mMYINFO->mUseAvatar.aBigTradeMoney = mTRADEUI->mTradeBigMoney;
		for (i = 0; i < MAX_TRADE_SLOT_NUM; ++i)
		{
			mMYINFO->mUseAvatar.aTrade[i][0] = mTRADEUI->mTradeItem[i][0];
			mMYINFO->mUseAvatar.aTrade[i][1] = mTRADEUI->mTradeItem[i][1];
			mMYINFO->mUseAvatar.aTrade[i][2] = mTRADEUI->mTradeItem[i][2];
			mMYINFO->mUseAvatar.aTrade[i][3] = mTRADEUI->mTradeItem[i][3];
			mMYINFO->mUseAvatar.aTradeSocket[i][0] = mTRADEUI->mTradeItemSocket[i][0];
			mMYINFO->mUseAvatar.aTradeSocket[i][1] = mTRADEUI->mTradeItemSocket[i][1];
			mMYINFO->mUseAvatar.aTradeSocket[i][2] = mTRADEUI->mTradeItemSocket[i][2];
		}
		mINVENUI[0].uSubType = 3;
		mTRADEUI->Off(0);
		mBASICUI->Insert1(335);
	}
}

void W_FRIEND_ASK_RECV()
{
	char tString[1000];
	ZCRECV(FRIEND_ASK_RECV);

	if (mGAMEOPTION->mFriendAccept)
	{
		sprintf(tString, "[%s]%s", r->tAvatarName, mMESSAGE->Return(499));
		mCBOXUI->Set(19, tString, mMESSAGE->Return(500));
	}
	else
	{
		mTRANSFER->T_FRIEND_ANSWER_SEND(2);
		mBASICUI->Insert1(498);
	}
}

void W_FRIEND_CANCEL_RECV()
{
	if (mCBOXUI->mActive && mCBOXUI->mIndex == 19)
		mCBOXUI->Off();
	mBASICUI->Insert1(501);
}

void W_FRIEND_ANSWER_RECV()
{
	int i;
	ZCRECV(FRIEND_ANSWER_RECV);

	if (mMBOXUI->mActive && mMBOXUI->mIndex == 6)
		mMBOXUI->Off();
	switch (r->tAnswer)
	{
	case 0:
		mBASICUI->Insert1(492);
		for (i = 0; i < 10 && strcmp(mMYINFO->mUseAvatar.aFriend[i], aEmptyChar); ++i)
			;
		if (i != 10)
			mTRANSFER->T_FRIEND_MAKE_SEND(i);
		break;
	case 1:
		mBASICUI->Insert1(493);
		break;
	case 2:
		mBASICUI->Insert1(494);
		break;
	case 3:
		mBASICUI->Insert1(495);
		break;
	case 4:
		mBASICUI->Insert1(496);
		break;
	case 5:
		mBASICUI->Insert1(497);
		break;
	default:
		return;
	}
}

void W_FRIEND_MAKE_RECV()
{
	ZCRECV(FRIEND_MAKE_RECV);
	strcpy(mMYINFO->mUseAvatar.aFriend[r->tIndex], r->tAvatarName);
	mFRIENDUI->Set();
}

void W_FRIEND_FIND_RECV()
{
	int i;
	ZCRECV(FRIEND_FIND_RECV);

	if (mFRIENDUI->mActive)
	{
		mFRIENDUI->mOnlineZoneNumber[r->tIndex] = r->tZoneNumber;
		for (i = r->tIndex + 1; i < 10; ++i)
		{
			if (strcmp(mMYINFO->mUseAvatar.aFriend[i], aEmptyChar))
			{
				mTRANSFER->T_FRIEND_FIND_SEND(i);
				return;
			}
		}
	}
}

void W_FRIEND_DELETE_RECV()
{
	ZCRECV(FRIEND_DELETE_RECV);
	strcpy(mMYINFO->mUseAvatar.aFriend[r->tIndex], aEmptyChar);
}

void W_TEACHER_ASK_RECV()
{
	char tString[1000];
	ZCRECV(TEACHER_ASK_RECV);

	if (mGAMEOPTION->mTSAccept)
	{
		sprintf(tString, "[%s]%s", r->tAvatarName, mMESSAGE->Return(508));
		mCBOXUI->Set(20, tString, mMESSAGE->Return(509));
	}
	else
	{
		mTRANSFER->T_TEACHER_ANSWER_SEND(2);
		mBASICUI->Insert1(507);
	}
}

void W_TEACHER_CANCEL_RECV()
{
	if (mCBOXUI->mActive && mCBOXUI->mIndex == 20)
		mCBOXUI->Off();
	mBASICUI->Insert1(510);
}

void W_TEACHER_ANSWER_RECV()
{
	ZCRECV(TEACHER_ANSWER_RECV);
	if (mMBOXUI->mActive && mMBOXUI->mIndex == 9)
		mMBOXUI->Off();
	switch (r->tAnswer)
	{
	case 0:
		mBASICUI->Insert1(511);
		mTRANSFER->T_TEACHER_START_SEND();
		break;
	case 1:
		mBASICUI->Insert1(512);
		break;
	case 2:
		mBASICUI->Insert1(513);
		break;
	case 3:
		mBASICUI->Insert1(514);
		break;
	case 4:
		mBASICUI->Insert1(515);
		break;
	case 5:
		mBASICUI->Insert1(516);
		break;
	case 6:
		mBASICUI->Insert1(517);
		break;
	case 7:
		mBASICUI->Insert1(518);
		break;
	}
}

void W_TEACHER_START_RECV()
{
	ZCRECV(TEACHER_START_RECV);

	if (r->tSort == 1)
	{
		strcpy(mMYINFO->mUseAvatar.aStudent, r->tAvatarName);
		mMYINFO->mTeacherStudentState = 1;
	}
	else if (r->tSort == 2)
	{
		strcpy(mMYINFO->mUseAvatar.aTeacher, r->tAvatarName);
		mMYINFO->mTeacherStudentState = 1;
	}
}

void W_TEACHER_END_RECV()
{
	strcpy(mMYINFO->mUseAvatar.aTeacher, aEmptyChar);
	strcpy(mMYINFO->mUseAvatar.aStudent, aEmptyChar);
	mMYINFO->mTeacherStudentState = 0;
	mBASICUI->Insert1(534);
}

void W_TEACHER_STATE_RECV()
{
	ZCRECV(TEACHER_STATE_RECV);
	if (r->tResult == 0 || r->tResult == 1)
		mMYINFO->mTeacherStudentState = r->tResult + 1;
}

void W_PARTY_ASK_RECV()
{
	char tString[1000];
	ZCRECV(PARTY_ASK_RECV);

	if (mGAMEOPTION->mPartyAccpet)
	{
		sprintf(tString, "[%s]%s", r->tAvatarName, mMESSAGE->Return(337));
		mCBOXUI->Set(10, tString, mMESSAGE->Return(338));
		if ((mMYINFO->mUseAvatar.aAutoTime > 0 || mMYINFO->mUseAvatar.aAutoTime2 > 0) && mMYINFO->mUseAvatar.aAutoState == 1)
		{
			mCBOXUI->bIsClick[0] = 1;
			mCBOXUI->LBUTTONUP(GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[7]) + 170, GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[7]) + 95);
		}
	}
	else
	{
		mTRANSFER->T_PARTY_ANSWER_SEND(2);
		mBASICUI->Insert1(336);
	}
}

void W_PARTY_CANCEL_RECV()
{
	if (mCBOXUI->mActive && mCBOXUI->mIndex == 10)
		mCBOXUI->Off();
	mBASICUI->Insert1(339);
}

void W_PARTY_ANSWER_RECV()
{
	ZCRECV(PARTY_ANSWER_RECV);

	if (mMBOXUI->mActive && mMBOXUI->mIndex == 7)
		mMBOXUI->Off();
	switch (r->tAnswer)
	{
	case 0:
		mBASICUI->Insert1(340);
		break;
	case 1:
		mBASICUI->Insert1(341);
		break;
	case 2:
		mBASICUI->Insert1(342);
		break;
	case 3:
		mBASICUI->Insert1(343);
		break;
	case 4:
		mBASICUI->Insert1(344);
		break;
	case 5:
		mBASICUI->Insert1(345);
		break;
	default:
		return;
	}
}

void W_PARTY_MAKE_INFO()
{
	ZCRECV(PARTY_MAKE_INFO);

	strcpy(mMYINFO->mUseAvatar.aPartyName[0], r->tAvatarName01);
	strcpy(mMYINFO->mUseAvatar.aPartyName[1], r->tAvatarName02);
	strcpy(mMYINFO->mUseAvatar.aPartyName[2], r->tAvatarName03);
	strcpy(mMYINFO->mUseAvatar.aPartyName[3], r->tAvatarName04);
	strcpy(mMYINFO->mUseAvatar.aPartyName[4], r->tAvatarName05);
	strcpy(mPLAY->mAVATAR_OBJECT[0].mDATA.aPartyName, mMYINFO->mUseAvatar.aPartyName[0]);
	if (r->tSort == 1)
	{
		mBASICUI->Insert1(349);
	}
	else if (r->tSort == 2)
	{
		mBASICUI->Insert1(881);
	}
}

void W_PARTY_JOIN_INFO()
{
	int index01;
	char tString[1000];

	ZCRECV(PARTY_JOIN_INFO);

	for (index01 = 1; index01 < MAX_PARTY_AVATAR_NUM && strcmp(mMYINFO->mUseAvatar.aPartyName[index01], aEmptyChar); index01++)
		;
	if (index01 != MAX_PARTY_AVATAR_NUM)
	{
		strcpy(mMYINFO->mUseAvatar.aPartyName[index01], r->tAvatarName);
		bsprintf("%s [%s]%s", mMESSAGE->Return(350), r->tAvatarName, mMESSAGE->Return(351));
	}
}

void W_PARTY_CHAT_RECV()
{
	char tString[1000];

	ZCRECV(PARTY_CHAT_RECV);

#ifdef USE_EMOTION
	int cEmo = CreateEmotion(r->tContent);
#endif

	if (mBASICUI->mPartyChatCheck == 1)
	{
#if defined(USE_ITEM_LINK_V2)
		CreateChatLink(tString, r->tAvatarName, r->tContent, PARTY, r->tLink);
#else
		sprintf(tString, "%s [%s] %s", mMESSAGE->Return(350), r->tAvatarName, r->tContent);
#endif

		mBASICUI->Insert2(tString, mFONTCOLOR->mSystemColor[4], r->tAvatarName);
	}
}

void W_PARTY_LEAVE_RECV()
{
	int index01, index02;
	char tString[1000];

	ZCRECV(PARTY_LEAVE_RECV);

	if (!strcmp(mMYINFO->mUseAvatar.aName, r->tAvatarName))
	{
		ZeroMemory(mMYINFO->mUseAvatar.aPartyName, MAX_PARTY_AVATAR_NUM * MAX_AVATAR_NAME_LENGTH);
		strcpy(mPLAY->mAVATAR_OBJECT[0].mDATA.aPartyName, aEmptyChar);
		mBASICUI->Insert1(882);
	}
	else
	{
		for (index01 = 0; index01 < MAX_PARTY_AVATAR_NUM && strcmp(mMYINFO->mUseAvatar.aPartyName[index01], r->tAvatarName); ++index01)
			;
		if (index01 != MAX_PARTY_AVATAR_NUM)
		{
			strcpy(mMYINFO->mUseAvatar.aPartyName[index01], aEmptyChar);
			for (index02 = index01 + 1; index02 < MAX_PARTY_AVATAR_NUM; ++index02)
			{
				strcpy(mMYINFO->mUseAvatar.aPartyName[index02 - 1], mMYINFO->mUseAvatar.aPartyName[index02]);
				strcpy(mMYINFO->mUseAvatar.aPartyName[index02], aEmptyChar);
			}
			bsprintf("%s [%s]%s", mMESSAGE->Return(350), r->tAvatarName, mMESSAGE->Return(352));
		}
	}
}

void W_PARTY_EXILE_RECV()
{
	int index01, index02;
	char tString[1000];

	ZCRECV(PARTY_EXILE_RECV);

	if (!strcmp(mMYINFO->mUseAvatar.aName, r->tAvatarName))
	{
		ZeroMemory(mMYINFO->mUseAvatar.aPartyName, MAX_PARTY_AVATAR_NUM * MAX_AVATAR_NAME_LENGTH);
		strcpy(mPLAY->mAVATAR_OBJECT[0].mDATA.aPartyName, aEmptyChar);
		mBASICUI->Insert1(883);
	}
	else
	{
		for (index01 = 0; index01 < MAX_PARTY_AVATAR_NUM && strcmp(mMYINFO->mUseAvatar.aPartyName[index01], r->tAvatarName); ++index01)
			;
		if (index01 != MAX_PARTY_AVATAR_NUM)
		{
			strcpy(mMYINFO->mUseAvatar.aPartyName[index01], aEmptyChar);
			for (index02 = index01 + 1; index02 < MAX_PARTY_AVATAR_NUM; ++index02)
			{
				strcpy(mMYINFO->mUseAvatar.aPartyName[index02 - 1], mMYINFO->mUseAvatar.aPartyName[index02]);
				strcpy(mMYINFO->mUseAvatar.aPartyName[index02], aEmptyChar);
			}
			bsprintf("%s [%s]%s", mMESSAGE->Return(350), r->tAvatarName, mMESSAGE->Return(353));
		}
	}
}

void W_PARTY_BREAK_RECV()
{
	int index01;
	char tString[1000];

	ZCRECV(PARTY_BREAK_RECV);

	switch (r->tSort)
	{
	case 1:
		break;
	case 2:
		bsprintf("%s %s", mMESSAGE->Return(350), mMESSAGE->Return(884));
		return;
	case 3:
		if (strcmp(mMYINFO->mUseAvatar.aPartyName[0], mMYINFO->mUseAvatar.aName))
		{
			strcpy(mMYINFO->mUseAvatar.aPartyName[0], r->tAvatarName);
			strcpy(mPLAY->mAVATAR_OBJECT[0].mDATA.aPartyName, r->tAvatarName);
			for (index01 = 1; index01 < MAX_PARTY_AVATAR_NUM; ++index01)
			{
				strcpy(mMYINFO->mUseAvatar.aPartyName[index01 - 1], mMYINFO->mUseAvatar.aPartyName[index01]);
				strcpy(mMYINFO->mUseAvatar.aPartyName[index01], aEmptyChar);
			}
			bsprintf("%s %s", mMESSAGE->Return(350), mMESSAGE->Return(700));
			return;
		}
		break;
	default:
		return;
	}

	ZeroMemory(mMYINFO->mUseAvatar.aPartyName, MAX_PARTY_AVATAR_NUM * MAX_AVATAR_NAME_LENGTH);
	strcpy(mPLAY->mAVATAR_OBJECT[0].mDATA.aPartyName, aEmptyChar);
	bsprintf("%s %s", mMESSAGE->Return(350), mMESSAGE->Return(354));
}

void W_GUILD_ASK_RECV()
{
	char tString[1000];

	ZCRECV(GUILD_ASK_RECV);

	if (mGAMEOPTION->mGuildAccept)
	{
		sprintf(tString, "[%s]%s", r->tAvatarName, mMESSAGE->Return(408));
		mCBOXUI->Set(14, tString, mMESSAGE->Return(409));
	}
	else
	{
		mTRANSFER->T_GUILD_ANSWER_SEND(2);
		mBASICUI->Insert1(407);
	}
}

void W_GUILD_CANCEL_RECV()
{
	if (mCBOXUI->mActive && mCBOXUI->mIndex == 14)
		mCBOXUI->Off();
	mBASICUI->Insert1(410);
}

void W_GUILD_ANSWER_RECV()
{
	ZCRECV(GUILD_ANSWER_RECV);

	if (mMBOXUI->mActive && mMBOXUI->mIndex == 8)
		mMBOXUI->Off();
	switch (r->tAnswer)
	{
	case 0:
		mBASICUI->Insert1(399);
		mPLAY->DemandGuildEnter();
		break;
	case 1:
		mBASICUI->Insert1(400);
		break;
	case 2:
		mBASICUI->Insert1(401);
		break;
	case 3:
		mBASICUI->Insert1(402);
		break;
	case 4:
		mBASICUI->Insert1(403);
		break;
	case 5:
		mBASICUI->Insert1(404);
		break;
	}
}

void W_GUILD_WORK_RECV()
{
	int i;

	ZCRECV(GUILD_WORK_RECV);

	mMYINFO->mCheckSendItemPacket = 0;
	switch (r->tSort)
	{
#ifdef USE_GUILD_LOGO
	case 1001:
		if (r->tResult == 0)
		{
			my.mOpenGuildLogo = false;
			my.mChooseGuildLogo[0] = -1;
			mBASICUI->Insert1("[SYSTEM] Guild Logo Applied.");
		}
		else
		{
			mBASICUI->Insert1("[SYSTEM] Guild Logo Error.");
		}
		return;
#endif
	case 1:

		if (r->tResult < 0 || r->tResult > 2)
			return;

		if (r->tResult == 0)
		{
			strcpy(mMYINFO->mUseAvatar.aGuildName, r->tGuildInfo.gName);
			mMYINFO->mUseAvatar.aGuildRole = 0;
			strcpy(mMYINFO->mUseAvatar.aCallName, aEmptyChar);
			strcpy(mPLAY->mAVATAR_OBJECT[0].mDATA.aGuildName, r->tGuildInfo.gName);
			mPLAY->mAVATAR_OBJECT[0].mDATA.aGuildRole = 0;
			strcpy(mPLAY->mAVATAR_OBJECT[0].mDATA.aCallName, aEmptyChar);
			mPLAY->mAVATAR_OBJECT[0].mDATA.aGuildMarkEffect = mMYINFO->mUseAvatar.aGuildMarkEffect = 0;
			mGUILDUI->Set();
		}
		mBASICUI->Insert1(392 + r->tResult);
		return;
	case 2:
		if (r->tResult == 0)
		{
			switch (mMYINFO->mDemandGuildInfoSort)
			{
			case 1:
				CopyMemory(&mGUILDUI->mGuildInfo, &r->tGuildInfo, sizeof(r->tGuildInfo));
				mGUILDUI->SetWithGuildInfo();
				break;
			case 2:
				CopyMemory(&mGUILDUI->mGuildInfo, &r->tGuildInfo, sizeof(r->tGuildInfo));
				mGUILDUI->CalculatePresentMemberNum();
				if (mGUILDUI->mPresentMember >= 10 * mGUILDUI->mGuildInfo.gGrade)
				{
					int ggGradeLv[5] = { 0, 50, 70, 90, 113 };
					int ggGradeSilver[5] = { 0, 20000000, 30000000, 40000000, 50000000 };
					int ggGradeMsg0[5] = { 0, 581, 573, 575, 577 };
					int ggGradeMsg1[5] = { 0, 570, 572, 574, 576 };
					if (mGUILDUI->mGuildInfo.gGrade >= 1 && mGUILDUI->mGuildInfo.gGrade <= 4)
					{
						if (mMYINFO->mUseAvatar.aLevel1 >= ggGradeLv[mGUILDUI->mGuildInfo.gGrade])
						{
							if (mMYINFO->mUseAvatar.aMoney >= ggGradeSilver[mGUILDUI->mGuildInfo.gGrade])
								mPLAY->DemandGuildExpand();
							else
								mBASICUI->Insert1(ggGradeMsg0[mGUILDUI->mGuildInfo.gGrade]);
						}
						else
							mBASICUI->Insert1(ggGradeMsg1[mGUILDUI->mGuildInfo.gGrade]);
					}
					else
					{
						mBASICUI->Insert1(569);
					}
				}
				else
				{
					mBASICUI->Insert1(568);
				}
				break;
			case 3:
				CopyMemory(&mGUILDUI->mGuildInfo, &r->tGuildInfo, sizeof(r->tGuildInfo));
				break;
			}
		}
		else if (r->tResult == 1)
		{
			mBASICUI->Insert1(391);
		}
		return;
	case 3:
		switch (r->tResult)
		{
		case 0:
			mBASICUI->Insert1(412);
			break;
		case 1:
			mBASICUI->Insert1(413);
			break;
		case 2:
			mBASICUI->Insert1(414);
			break;
		case 3:
			mBASICUI->Insert1(204);
			break;
		}
		return;
	case 4:
		if (r->tResult == 0)
		{
			strcpy(mMYINFO->mUseAvatar.aGuildName, aEmptyChar);
			mMYINFO->mUseAvatar.aGuildRole = 0;
			strcpy(mMYINFO->mUseAvatar.aCallName, aEmptyChar);
			strcpy(mPLAY->mAVATAR_OBJECT[0].mDATA.aGuildName, aEmptyChar);
			mPLAY->mAVATAR_OBJECT[0].mDATA.aGuildRole = 0;
			strcpy(mPLAY->mAVATAR_OBJECT[0].mDATA.aCallName, aEmptyChar);
			mPLAY->mAVATAR_OBJECT[0].mDATA.aBufSort = 0;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aBufEffectTimeState = 0;
			mMYINFO->mUseAvatar.aB4GMPElixir = 0;
			mMYINFO->mUseAvatar.aB4GHPElixir = 0;
			mMYINFO->mUseAvatar.aB4GStrElixir = 0;
			mMYINFO->mUseAvatar.aB4GDexElixir = 0;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
			mPLAY->DeleteFourGuildCostume();
			mBASICUI->Insert1(479);
		}
		else if (r->tResult == 1)
		{
			mBASICUI->Insert1(479);
		}
		else if (r->tResult == 2)
		{
			mBASICUI->Insert1(2046);
		}
		return;
	case 5:
		if (r->tResult == 0)
		{
			strcpy(mGUILDUI->mGuildInfo.gNotice[0], mGUILDUI->mGuildNotice[0]);
			strcpy(mGUILDUI->mGuildInfo.gNotice[1], mGUILDUI->mGuildNotice[1]);
			strcpy(mGUILDUI->mGuildInfo.gNotice[2], mGUILDUI->mGuildNotice[2]);
			strcpy(mGUILDUI->mGuildInfo.gNotice[3], mGUILDUI->mGuildNotice[3]);
			mBASICUI->Insert1(544);
		}
		else if (r->tResult == 1)
		{
			mBASICUI->Insert1(545);
		}
		return;
	case 6:
		switch (r->tResult)
		{
		case 0:
			strcpy(mMYINFO->mUseAvatar.aGuildName, aEmptyChar);
			mMYINFO->mUseAvatar.aGuildRole = 0;
			strcpy(mMYINFO->mUseAvatar.aCallName, aEmptyChar);
			strcpy(mPLAY->mAVATAR_OBJECT[0].mDATA.aGuildName, aEmptyChar);
			mPLAY->mAVATAR_OBJECT[0].mDATA.aGuildRole = 0;
			strcpy(mPLAY->mAVATAR_OBJECT[0].mDATA.aCallName, aEmptyChar);
			mPLAY->mAVATAR_OBJECT[0].mDATA.aBufSort = 0;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aBufEffectTimeState = 0;
			mMYINFO->mUseAvatar.aB4GMPElixir = 0;
			mMYINFO->mUseAvatar.aB4GHPElixir = 0;
			mMYINFO->mUseAvatar.aB4GStrElixir = 0;
			mMYINFO->mUseAvatar.aB4GDexElixir = 0;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
			mPLAY->DeleteFourGuildCostume();
			mBASICUI->Insert1(470);
			break;
		case 1:
			mBASICUI->Insert1(471);
			break;
		case 2:
			mBASICUI->Insert1(468);
			break;
		case 3:
			mBASICUI->Insert1(2047);
			break;
		}
		return;
	case 7:
		if (r->tResult == 0)
		{
			mBASICUI->Insert1(578);
			mGUILDUI->Set();
		}
		else if (r->tResult == 1)
		{
			mBASICUI->Insert1(579);
		}
		return;
	case 8:
		if (r->tResult == 0)
		{
			if (!strcmp(mGUILDUI->mGuildInfo.gSubMaster01, mGUILDUI->mSelectName))
				strcpy(mGUILDUI->mGuildInfo.gSubMaster01, aEmptyChar);
			if (!strcmp(mGUILDUI->mGuildInfo.gSubMaster02, mGUILDUI->mSelectName))
				strcpy(mGUILDUI->mGuildInfo.gSubMaster02, aEmptyChar);
			strcpy(&mGUILDUI->mGuildInfo.gMemberName[10 * mGUILDUI->mCurrentPage][13 * mGUILDUI->mCurrentSelect], aEmptyChar);
			mGUILDUI->mGuildInfo.gMemberRole[10 * mGUILDUI->mCurrentPage + mGUILDUI->mCurrentSelect] = 0;
			strcpy(&mGUILDUI->mGuildInfo.gMemberCall[10 * mGUILDUI->mCurrentPage][5 * mGUILDUI->mCurrentSelect], aEmptyChar);
			mGUILDUI->CalculatePresentMemberNum();
			mBASICUI->Insert1(475);
		}
		else if (r->tResult == 1)
		{
			mBASICUI->Insert1(476);
		}
		return;
	case 9:
		if (r->tResult == 1)
		{
			if (mGUILDUI->mSelectState == 1)
			{
				mBASICUI->Insert1(552);
			}
			else if (mGUILDUI->mSelectState == 2)
			{
				mBASICUI->Insert1(553);
			}
		}
		else if (mGUILDUI->mSelectState == 1)
		{
			mGUILDUI->mGuildInfo.gMemberRole[10 * mGUILDUI->mCurrentPage + mGUILDUI->mCurrentSelect] = 1;
			mBASICUI->Insert1(550);
		}
		else if (mGUILDUI->mSelectState == 2)
		{
			mGUILDUI->mGuildInfo.gMemberRole[10 * mGUILDUI->mCurrentPage + mGUILDUI->mCurrentSelect] = 2;
			mBASICUI->Insert1(551);
		}
		return;
	case 10:
		if (r->tResult == 0)
		{
			strcpy(&mGUILDUI->mGuildInfo.gMemberCall[10 * mGUILDUI->mCurrentPage][5 * mGUILDUI->mCurrentSelect], mGUILDUI->mGuildCall);
			if (!strcmp(mGUILDUI->mGuildCall, aEmptyChar))
			{
				mBASICUI->Insert1(558);
			}
			else
			{
				mBASICUI->Insert1(557);
			}
		}
		else if (r->tResult == 1)
		{
			if (!strcmp(mGUILDUI->mGuildCall, aEmptyChar))
			{
				mBASICUI->Insert1(560);
			}
			else
			{
				mBASICUI->Insert1(559);
			}
		}
		return;
	case 12:
		if (r->tResult == 0)
		{
			mMYINFO->mUseAvatar.aGuildMarkEffect = 1;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aGuildMarkEffect = 1;
		}
		return;
	case 13:
		if (r->tResult == 0)
		{
			mMYINFO->mUseAvatar.aGuildMarkEffect = 0;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aGuildMarkEffect = 0;
		}
		return;
	case 14:
		switch (r->tResult)
		{
		case 1:
		case 5:
			mBASICUI->Insert1(223);//0223."[SYSTEM] Failure!"
			break;
		case 2:
			mBASICUI->Insert1(1717);//1717."[SYSTEM] You have no time remaining on Guild Scroll."
			break;
		case 4:
			mBASICUI->Insert1(1718);//1718."[SYSTEM] Guild Maser or Assistance Guild Master can use it."
			break;
		}
		return;
	case 17:
		if (r->tResult == 0)
		{
			strcpy(mGUILDUI->mGuildInfo.gMaster01, mGUILDUI->mSelectName);
			if (!strcmp(mGUILDUI->mGuildInfo.gSubMaster01, mGUILDUI->mSelectName))
				strcpy(mGUILDUI->mGuildInfo.gSubMaster01, aEmptyChar);
			if (!strcmp(mGUILDUI->mGuildInfo.gSubMaster02, mGUILDUI->mSelectName))
				strcpy(mGUILDUI->mGuildInfo.gSubMaster02, aEmptyChar);
			mGUILDUI->mGuildInfo.gMemberRole[10 * mGUILDUI->mCurrentPage + mGUILDUI->mCurrentSelect] = 0;
			strcpy(&mGUILDUI->mGuildInfo.gMemberCall[10 * mGUILDUI->mCurrentPage][5 * mGUILDUI->mCurrentSelect], aEmptyChar);
			for (i = 0; i < 50 && strcmp(mGUILDUI->mGuildInfo.gMemberName[i], mMYINFO->mUseAvatar.aName); ++i)
				;
			mGUILDUI->mGuildInfo.gMemberRole[i] = 2;
			mMYINFO->mUseAvatar.aGuildRole = 2;
			mBASICUI->Insert1(2108);
		}
		else if (r->tResult == 1)
		{
			mBASICUI->Insert1(2127);
		}
		else if (r->tResult == 2)
		{
			mBASICUI->Insert1(2109);
		}
		return;
	}
}

void W_GUILD_NOTICE_RECV()
{
	char tString[1000];
	ZCRECV(GUILD_NOTICE_RECV);

#ifdef USE_EMOTION
	int cEmo = CreateEmotion(r->tContent);
#endif

#if defined(USE_ITEM_LINK_V2)
	ITEM_LINK_INFO tLink = { 0, };
	CreateChatLink(tString, r->tAvatarName, r->tContent, GNOTICE, tLink);
#else
	sprintf(tString, "%s [%s] %s", mMESSAGE->Return(543), r->tAvatarName, r->tContent);
#endif

	mBASICUI->Insert2(tString, mFONTCOLOR->mSystemColor[5], r->tAvatarName);
}

void W_GUILD_CHAT_RECV()
{
	char tString[1000];
	ZCRECV(GUILD_CHAT_RECV);

#ifdef USE_EMOTION
	int cEmo = CreateEmotion(r->tContent);
#endif

	if (mBASICUI->mGuildChatCheck == 1)
	{
#if defined(USE_ITEM_LINK_V2)
		CreateChatLink(tString, r->tAvatarName, r->tContent, GCHAT, r->tLink);
#else
		sprintf(tString, "%s [%s] %s", mMESSAGE->Return(416), r->tAvatarName, r->tContent);
#endif

		mBASICUI->Insert2(tString, mFONTCOLOR->mSystemColor[5], r->tAvatarName);
	}

#ifdef USE_EMOTION
	//CreateEmoHead( -1, cEmo, r->tAvatarName );
#endif
}

void W_GUILD_FIND_RECV()
{
	ZCRECV(GUILD_FIND_RECV);

	mGUILDUI->mOnlineStatus[0][mGUILDUI->mCurrentMaxMember] = r->tResult;
	mGUILDUI->ProcessMemberConnectInfo();
}

void W_GUILD_LOGIN_INFO()
{
	char tString[1000];
	ZCRECV(GUILD_LOGIN_INFO);

	if (!IsMatchString(mMYINFO->mUseAvatar.aName, r->tAvatarName))
	{
#if defined USE_EMOTION || defined USE_ITEM_LINK_V2
		int cnum = mBASICUI->mChatViewLast;
		if (cnum == MAX_CHAT_NUM)
			cnum--;
#endif
#ifdef USE_EMOTION
		my.mEmotionCode[cnum] = 0;
#endif

#if defined USE_ITEM_LINK_V2
		my.cItemLink[cnum].iIndex = 0;
#endif

		sprintf(tString, "%s [%s]%s", mMESSAGE->Return(416), r->tAvatarName, mMESSAGE->Return(417));
		mBASICUI->Insert2(tString, mFONTCOLOR->mSystemColor[5], r->tAvatarName);
	}
}

void W_TRIBE_WORK_RECV()
{
	int v61, v64;

	ZCRECV(TRIBE_WORK_RECV);

	mMYINFO->mCheckSendItemPacket = 0;
	switch (r->tSort)
	{
	case 1:
		if (!r->tResult)
		{
			mMYINFO->mUseAvatar.aStatPoint = mMYINFO->mUseAvatar.aStatPoint + mMYINFO->mUseAvatar.aDex + mMYINFO->mUseAvatar.aInt + mMYINFO->mUseAvatar.aStr + mMYINFO->mUseAvatar.aVit - 4;
			mMYINFO->mUseAvatar.aVit = 1;
			mMYINFO->mUseAvatar.aStr = 1;
			mMYINFO->mUseAvatar.aInt = 1;
			mMYINFO->mUseAvatar.aDex = 1;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = 1;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue = 0;
			mBASICUI->Insert1(601);
			mSTATUSUI->Set();
		}
		return;
	case 2:
		switch (r->tResult)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			mBASICUI->Insert1(775 + r->tResult);
			break;
		}
		return;
	case 3:
		if (!r->tResult)
		{
			mBASICUI->Insert1(775);
		}
		return;
	case 4:
		if (r->tResult == 0)
		{
			mMYINFO->mUseAvatar.aMoney -= mTribeWeaponMoneyCost;
			//mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= 500;
			mBASICUI->Insert1(783);
		}
		else if (r->tResult == 1)
		{
			mBASICUI->Insert1(784);
		}
		return;
	case 5:
		return;
	case 6:
		if (!r->tResult)
		{
			switch (mMYINFO->mUseAvatar.aTitle % 100)
			{
			case 0:
				v61 = 800;
				break;
			case 1:
				v61 = 1700;
				break;
			case 2:
				v61 = 2500;
				break;
			case 3:
				v61 = 3400;
				break;
			case 4:
				v61 = 4200;
				break;
			case 5:
				v61 = 5100;
				break;
			case 6:
				v61 = 5900;
				break;
			case 7:
				v61 = 6800;
				break;
			case 8:
				v61 = 7600;
				break;
			case 9:
				v61 = 8500;
				break;
			case 10:
				v61 = 9300;
				break;
			case 11:
				v61 = 10000;
				break;
			default:
				return;
			}
			CopyMemory(&v64, r->tData, 4);
			mMYINFO->mUseAvatar.aKillOtherTribe -= v61;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= v61;
			if (mMYINFO->mUseAvatar.aTitle || v64 <= 1)
				++mMYINFO->mUseAvatar.aTitle;
			else
				mMYINFO->mUseAvatar.aTitle = 100 * (v64 - 1) + 1;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aTitle = mMYINFO->mUseAvatar.aTitle;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
			mBASICUI->Insert1(939);
		}
		return;
	case 7:
		if (r->tResult)
		{
			if (r->tResult == 1)
			{
				mMYINFO->mUseAvatar.aKillOtherTribe -= 100;
				mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= 100;
				mMYINFO->mUseAvatar.aMoney -= 1000000;//3000000;
				mBASICUI->Insert1(1144);
				GSOUND::Play(&mGDATA->mSOUND_05[348], 0, 100, 1);
#ifdef LNW33
				mWebUI.callJS("UIItemEffect('Fail2')");
#endif
			}
			else if (r->tResult == 2)
			{
				mMYINFO->mUseAvatar.aKillOtherTribe -= 100;
				mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= 100;
				mMYINFO->mUseAvatar.aMoney -= 1000000;//3000000;
				--mMYINFO->mUseAvatar.aHalo;
				--mPLAY->mAVATAR_OBJECT[0].mDATA.aHalo;
				mBASICUI->Insert1(1144);
				mBASICUI->Insert1(1145);
				GSOUND::Play(&mGDATA->mSOUND_05[349], 0, 100, 1);
#ifdef LNW33
				mWebUI.callJS("UIItemEffect('Fail')");
#endif
			}
		}
		else
		{
			mMYINFO->mUseAvatar.aKillOtherTribe -= 100;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= 100;
			mMYINFO->mUseAvatar.aMoney -= 1000000;//3000000;
			++mMYINFO->mUseAvatar.aHalo;
			++mPLAY->mAVATAR_OBJECT[0].mDATA.aHalo;
			mBASICUI->Insert1(1143);
			GSOUND::Play(&mGDATA->mSOUND_05[347], 0, 100, 1);
#ifdef LNW33
			mWebUI.callJS("UIItemEffect('Success')");
#endif
		}
		return;
	case 8:
		if (r->tResult)
		{
			if (r->tResult == 2)
			{
				mBASICUI->Insert1(117);
			}
		}
		else
		{
			mMYINFO->mUseAvatar.aBonusItemValue = 0;
		}
		return;
	case 9:
		if (!r->tResult)
		{
			mMYINFO->mUseAvatar.aUseOrnament = 1;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
			if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue > mFACTOR->GetMaxLife())
				mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = mFACTOR->GetMaxLife();
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
			if (mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue > mFACTOR->GetMaxMana())
				mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue = mFACTOR->GetMaxMana();
		}
		return;
	case 10:
		if (!r->tResult)
		{
			mMYINFO->mUseAvatar.aUseOrnament = 0;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
			if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue > mFACTOR->GetMaxLife())
				mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = mFACTOR->GetMaxLife();
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
			if (mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue > mFACTOR->GetMaxMana())
				mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue = mFACTOR->GetMaxMana();
		}
		return;
	case 11:
		return;
	case 12:
		switch (r->tResult)
		{
		case 0:
			CopyMemory(&v64, r->tData, 4);
			--mMYINFO->mUseAvatar.aBattleEnterNum;
			mMYINFO->mUseAvatar.aBattleEnterDate = v64;
			mBASICUI->Insert1(1341);
			break;
		case 1:
		case 2:
		case 3:
		case 4:
			mBASICUI->Insert1(1341 + r->tResult);
			break;
		}
		return;
	case 13:
		if (r->tResult)
		{
			if (r->tResult == 1)
			{
				mBASICUI->Insert1(1340);
			}
		}
		else
		{
			mMYINFO->mUseAvatar.aBattleEnterDate = 0;
			mBASICUI->Insert1(1339);
		}
		return;
	case 14:
		if (r->tResult)
		{
			if (r->tResult == 1)
			{
				mBASICUI->Insert1(1494);
			}
			else if (r->tResult == 2)
			{
				mBASICUI->Insert1(1495);
			}
		}
		else
		{
			mBASICUI->Insert1(1493);
		}
		return;
	case 15:
		switch (r->tResult)
		{
		case 0:
			mBASICUI->Insert1(1768);
			if (mMYINFO->mUseAvatar.aLevel1 < 100 || mMYINFO->mUseAvatar.aLevel1 > 112)
			{
				if (mMYINFO->mUseAvatar.aLevel1 < 113 || mMYINFO->mUseAvatar.aLevel1 > 145 || mMYINFO->mUseAvatar.aLevel2)
				{
					if (mMYINFO->mUseAvatar.aLevel2 > 0)
						mMYINFO->mUseAvatar.aKillOtherTribe -= 100;
				}
				else
				{
					mMYINFO->mUseAvatar.aKillOtherTribe -= 50;
				}
			}
			else
			{
				mMYINFO->mUseAvatar.aKillOtherTribe -= 20;
			}
			break;
		case 1:
			mBASICUI->Insert1(1342);
			break;
		case 2:
			mBASICUI->Insert1(1803);
			break;
		case 3:
			mBASICUI->Insert1(1868);
			break;
		}
		return;
	case 16:
		if (r->tResult)
		{
			if (r->tResult == 1)
			{
				mBASICUI->Insert1(784);
			}
		}
		else
		{
			--mMYINFO->mUseAvatar.aKillOtherTribe;
			--mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe;
			mBASICUI->Insert1(783);
		}
		return;
	case 17:
		if (r->tResult)
		{
			if (r->tResult == 1)
			{
				mBASICUI->Insert1(784);
			}
		}
		else
		{
			mMYINFO->mUseAvatar.aKillOtherTribe -= 10;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= 10;
			mBASICUI->Insert1(783);
		}
		return;
	case 18:
		if (r->tResult)
		{
			if (r->tResult == 1)
			{
				mBASICUI->Insert1(784);
			}
		}
		else
		{
			mMYINFO->mUseAvatar.aMoney -= 500000000;
			mBASICUI->Insert1(783);
		}
		return;
	}
}

void W_TRIBE_NOTICE_RECV()
{
	char tString[1000];

	ZCRECV(TRIBE_NOTICE_RECV);

	if (r->tTribeRole == 1)
	{
		sprintf(tString, "[%s] %s", r->tAvatarName, r->tContent);
		mBOARDUI->Set(1, 0, tString, aEmptyChar);

#ifdef USE_EMOTION
		CreateEmotion(r->tContent);
#endif

#if defined(USE_ITEM_LINK_V2)
		ITEM_LINK_INFO tLink = { 0, };
		CreateChatLink(tString, r->tAvatarName, r->tContent, TRIBE_NOTICE1, tLink);
#else
		sprintf(tString, "%s [%s] %s", mMESSAGE->Return(840), r->tAvatarName, r->tContent);
#endif

		mBASICUI->Insert2(tString, 12, r->tAvatarName);
	}
	else if (r->tTribeRole == 2)
	{
#ifdef USE_EMOTION
		CreateEmotion(r->tContent);
#endif

#if defined(USE_ITEM_LINK_V2)
		ITEM_LINK_INFO tLink = { 0, };
		CreateChatLink(tString, r->tAvatarName, r->tContent, TRIBE_NOTICE2, tLink);
#else
		sprintf(tString, "%s [%s] %s", mMESSAGE->Return(841), r->tAvatarName, r->tContent);
#endif

		mBASICUI->Insert2(tString, 27, r->tAvatarName);
	}
}

void W_TRIBE_CHAT_RECV()
{
	char tString[1000];

	ZCRECV(TRIBE_CHAT_RECV);

#ifdef USE_EMOTION
	int cEmo = CreateEmotion(r->tContent);
#endif

	if (mBASICUI->mClanChatCheck == 1)
	{
#if defined(USE_ITEM_LINK_V2)
		CreateChatLink(tString, r->tAvatarName, r->tContent, CLAN, r->tLink);
#else
		sprintf(tString, "%s [%s] %s", mMESSAGE->Return(113), r->tAvatarName, r->tContent);
#endif

		mBASICUI->Insert2(tString, mFONTCOLOR->mSystemColor[6], r->tAvatarName);
	}
}

void W_TRIBE_BANK_RECV()
{
	ZCRECV(TRIBE_BANK_RECV);

	int i;

	mMYINFO->mCheckSendItemPacket = 0;
	if (r->tSort == 1)
	{
		if (!r->tResult)
		{
			for (i = 0; i < MAX_TRIBE_BANK_SLOT_NUM; ++i)
				mTRIBEBANKUI->mMoney[i] = r->tTribeBankInfo[i];
		}
	}
	else if (r->tSort == 2)
	{
		if (!r->tResult)
		{
			mMYINFO->mUseAvatar.aMoney = r->tMoney;
			mBASICUI->Insert1(640);
		}
	}
}

void W_TRIBE_VOTE_RECV()
{
	ZCRECV(TRIBE_VOTE_RECV);

	switch (r->tSort)
	{
	case 1:
		if (!r->tResult)
		{
			mBASICUI->Insert1(758);
		}
		break;
	case 2:
		if (!r->tResult)
		{
			mBASICUI->Insert1(759);
		}
		break;
	case 3:
		if (r->tResult)
		{
			if (r->tResult == 1)
			{
				mBASICUI->Insert1(761);
			}
		}
		else
		{
			mBASICUI->Insert1(760);
		}
		break;
	}
}

void W_TRIBE_ALLIANCE_INFO()
{
	char tString[1000];
	ZCRECV(TRIBE_ALLIANCE_INFO);

	switch (r->tSort)
	{
	case 1:
		mBASICUI->Insert1(372);
		break;
	case 2:
		bcsprintf(3, "[%d]%s", r->tValue, mMESSAGE->Return(373));
		break;
	case 3:
		mBASICUI->Insert1(374);
		break;
	case 4:
		bcsprintf(2, "[%d]%s", r->tValue, mMESSAGE->Return(375));
		break;
	case 5:
		mBASICUI->Insert1(376);
		break;
	}
}

bool replace(std::string& str, const std::string& from, const std::string& to) {
	size_t start_pos = str.find(from);
	if (start_pos == std::string::npos)
		return false;
	str.replace(start_pos, from.length(), to);
	return true;
}

void W_BROADCAST_INFO_RECV()
{
#pragma region VAR
	int v608;
	int v609;
	int tDataNumber;
	int v611;
	int v612;
	int v613;
	int v614;
	int v615;
	int l;
	int k;
	int v618;
	int v619;
	int v620;
	int v621;
	int tWinTribeForSymbol;
	char tCallName[MAX_CALL_NAME_LENGTH];
	int mIndex;
	int v626;
	int v627;
	int tZoneIndex;
	int v629;
	int v630;
	int v631;
	int tTypeIndex;
	int v634;
	MONSTER_INFO* tMONSTER_INFO;
	int v636;
	int v638;
	int v639;
	int hIndex;
	int hTribe;
	int v642;
	int v643;
	int v644;
	int v645;
	int v646[4] = { 0 };
	int tDTMValue = 0;
	char tAvatarName[MAX_AVATAR_NAME_LENGTH] = { 0, };
	char tGuildName[MAX_GUILD_NAME_LENGTH] = { 0, };
	char tGuildName2[MAX_GUILD_NAME_LENGTH] = { 0, };
	int tTribeSymbolIndex;
	int v649;
	int tTribeGuardIndex1 = 0, tTribeGuardIndex2 = 0;
	int v655;
	int tIndex;
	int v658;
	int v659;
	int b4gZone[4] = { 138,139,165,166 };
	int fullMoonZone[4] = { 5,10,15,123 };
	int v662;
	int v663;
	int i;
	int v666;
	int v667;
	int v668;
	int v669;
	int tTribe;
	int v672;
	int v673;
	int v674;
	int j;
	int v677;
	int v680;
	BYTE tData[MAX_BROADCAST_DATA_SIZE] = { 0 };
	int v683;
	int v684;
	int v685;
	int tAllianceStoneIndex;
	int v688;
	int v689;
	int v690;
	char tGuildName3[MAX_GUILD_NAME_LENGTH];
	int v692;
	int v693;
	int v696;
	int v697;
	int v698;
	int v699;
	int tSort;
	int tZoneNumber;
	int v704;
	int v706;

	char tString01[1000] = { 0 }, tString02[1000] = { 0 };
	int tAllianceIndex;
	int tAllianceTribe1;
	int tAllianceTribe2;
	int tPossibleAllianceDate01;
	int tPossibleAllianceDate02;
	int v1;
	int v2;
	int v3;
	int v4;

	ZCRECV(BROADCAST_INFO_RECV);

#pragma region CUSTOM_BC
	//char* tPercent = "%";
	char tType[128] = { 0 };
	ITEM_INFO* tITEM_INFO;
	ITEM_INFO* tITEM_INFO2;
	switch (r->tSort)
	{

	case 1501:
	{
		int level = mMYINFO->mUseAvatar.aLevel1 + mMYINFO->mUseAvatar.aLevel2;
		if (level >= mZONEMAININFO->ReturnMinZoneLevelInfo(FFAMAPNUM)
			&& level <= mZONEMAININFO->ReturnMaxZoneLevelInfo(FFAMAPNUM))
		{
			CopyMemory(&v636, r->tData, 4);
			GSOUND::Play(&mGDATA->mSOUND_05[334], 0, 100, 1);
			sprintf(tString02, "%s [%d]%s", mZONENAME->Return(FFAMAPNUM), v636, mMESSAGE->Return(231));
			mBASICUI->Insert1(tString02, 1u);
		}
	}
	return;
	case 1502: 
	{
		mPLAY->mWorldInfo.mZoneFFATypeState = 1;
		int level = mMYINFO->mUseAvatar.aLevel1 + mMYINFO->mUseAvatar.aLevel2;
		if (level >= mZONEMAININFO->ReturnMinZoneLevelInfo(FFAMAPNUM)
			&& level <= mZONEMAININFO->ReturnMaxZoneLevelInfo(FFAMAPNUM))
		{
			GSOUND::Play(&mGDATA->mSOUND_05[335], 0, 100, 1);
			sprintf(tString02, "%s %s", mZONENAME->Return(FFAMAPNUM), mMESSAGE->Return(232));
			mBASICUI->Insert1(tString02, 1u);

			int n_movezone = FFAMAPNUM;
			if (n_movezone == mMYINFO->mPresentZoneNumber)
			{
				return;
			}
			if (mGAMEOPTION->mWarAccept == 1)
			{
				mMYINFO->mLevelBattleZoneNumberForMove = n_movezone;
				sprintf(tString02, "%s %s", mZONENAME->Return(n_movezone), mMESSAGE->Return(242));
				mCBOXUI->Set(999, tString02, aEmptyChar);
			}
		}
	}
	return;
	case 1503:
	{
		mPLAY->mWorldInfo.mZoneFFATypeState = 2;
		{
			int level = mMYINFO->mUseAvatar.aLevel1 + mMYINFO->mUseAvatar.aLevel2;
			if (level >= mZONEMAININFO->ReturnMinZoneLevelInfo(FFAMAPNUM)
				&& level <= mZONEMAININFO->ReturnMaxZoneLevelInfo(FFAMAPNUM))
			{
				GSOUND::Play(&mGDATA->mSOUND_05[336], 0, 100, 1);
				sprintf(tString02, "%s %s", mZONENAME->Return(FFAMAPNUM), mMESSAGE->Return(233));
				mBASICUI->Insert1(tString02, 1u);
			}
		}
	}
	return;
	case 1504:
	{
		mPLAY->mWorldInfo.mZoneFFATypeState = 3;
		hIndex = FFAMAPNUM;
		if (mMYINFO->mPresentZoneNumber == hIndex)
		{
			CopyMemory(&v636, r->tData, 4);
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(234));
			mBASICUI->Insert1(tString02, 1u);
			GSOUND::Play(&mGDATA->mSOUND_05[338], 0, 100, 1);
			mMYINFO->mZone335BattleRemainTime = v636 / 2; // 600;
			sprintf(
				tString02,
				"%s [%d]%s",
				mZONENAME->Return(hIndex),
				mMYINFO->mZone335BattleRemainTime,
				mMESSAGE->Return(843));
			mBASICUI->Insert1(tString02, 1u);

			mMYINFO->mSelectObjSort = 0;
		}
	}
	return;

	case 1505:
		mPLAY->mWorldInfo.mZoneFFATypeState = 4;
		hIndex = FFAMAPNUM;
		GSOUND::Play(&mGDATA->mSOUND_05[339], 0, 100, 1);
		sprintf(tString02, "%s has ended.",
			mZONENAME->Return(hIndex));
		mBASICUI->Insert1(tString02, 1u);
		return;

	case 1506: 
	{
		mPLAY->mWorldInfo.mZoneFFATypeState = 5;
		hIndex = FFAMAPNUM;
		if (mMYINFO->mPresentZoneNumber == FFAMAPNUM)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(237));
			mBASICUI->Insert1(tString02, 1u);
			mPLAY->ReturnToBonSungFromZone194();
		}
	}
	return;
	case 1507:
	{
		mPLAY->mWorldInfo.mZoneFFATypeState = 0;
	}
	return;
	case 1510:
	{
		CopyMemory(&tTribe, &r->tData[0], 4);
		CopyMemory(&tDTMValue, &r->tData[4], 4);
		mPLAY->mWorldInfo.mZone038_DTMValue[tTribe] = tDTMValue;
	}
	return;
	case 1511:
	{
		CopyMemory(&v1, &r->tData[0], 4);	//State
		CopyMemory(&v2, &r->tData[4], 4);	//Type
		CopyMemory(&v3, &r->tData[8], 4);	//PVP
		CopyMemory(&v4, &r->tData[12], 4);	//PVM

		mPLAY->mWorldInfo.mPopUpTypeState[v2] = v1;
		mPLAY->mWorldInfo.mPopUpKillAvt[v2] = v3;
		mPLAY->mWorldInfo.mPopUpKillMonster[v2] = v4;
	}
	return;
	case 1512:
	{
		CopyMemory(&v1, &r->tData[0], 4);	//Type
		CopyMemory(&v2, &r->tData[4], 4);	//RemainTime

		switch (v1)
		{
		case POPUP_TYPE::YANGGOK_PVP:
			if (v2 == 0)
			{
				sprintf(tString02, "Ghost-Valley Pop-up event has Begun!!");
			}
			else
			{
				sprintf(tString02, "[%d] Minutes left for Ghost-Valley Pop-up event", v2);
			}
			break;
		case POPUP_TYPE::MONSTER_PVE:
			if (v2 == 0)
			{
				sprintf(tString02, "PvE Pop-up event has Begun!!");
			}
			else
			{
				sprintf(tString02, "[%d] Minutes left for PvE Pop-up event!", v2);
			}
			break;
		case POPUP_TYPE::INVASION_PVP:
			if (v2 == 0)
			{
				sprintf(tString02, "Invasion Pop-up event has Begun!!");
			}
			else
			{
				sprintf(tString02, "[%d] Minutes left for Invasion Pop-up event!", v2);
			}
			break;
		default:
			return;
		}
		mBOARDUI->Set(3, 1, tString02, aEmptyChar);
		bprintf(tString02);
	}
	return;
	case 1513:
	{
		CopyMemory(&v1, &r->tData[0], 4);	//Type

		switch (v1)
		{
		case POPUP_TYPE::YANGGOK_PVP:
			sprintf(tString02, "Ghost-Valley Pop-up event has Ended!!");
			break;
		case POPUP_TYPE::MONSTER_PVE:
			sprintf(tString02, "PvE Pop-up event has Ended!!");
			break;
		case POPUP_TYPE::INVASION_PVP:
			sprintf(tString02, "Invasion Pop-up event has Ended!!");
			break;
		default:
			return;
		}
		mBOARDUI->Set(3, 1, tString02, aEmptyChar);
		bprintf(tString02);
	}
	return;
	case 2000:
	{
		ELITE_NOTICE* re = (ELITE_NOTICE*)r->tData;
		tITEM_INFO = mITEM->Search(re->tValue);
		switch (re->tType)
		{
		case 55:  sprintf(tType, "[%s]", "TC"); break;
		case 56:  sprintf(tType, "[%s]", "Labyrinth"); break;
		case 57:  sprintf(tType, "[%s]", "Pop-Up"); break;
		case 0:   sprintf(tType, "[%s]", "Drop"); break;
		case 1:   sprintf(tType, "[%s]", "Exchange"); break;
		case 2:   sprintf(tType, "[%s]", "PvP"); break;
		case 3:   sprintf(tType, "[%s]", "Make1"); break;
		case 4:   sprintf(tType, "[%s]", "Make2"); break;
		case 5:   sprintf(tType, "[%s]", "Upgrade"); break;
		case 6:   sprintf(tType, "[%s]", "Destroy"); break;
		case 7:   sprintf(tType, "[%s]", "Make3"); break;
		case 8:   sprintf(tType, "[%s]", "WingCraft2"); break;
		case 9:
		{
			//random box
			tITEM_INFO2 = mITEM->Search(re->tBox);
			sprintf(tType, "[%s]", tITEM_INFO2 == NULL ? "null" : tITEM_INFO2->iName);
			break;
		}
		case 10:   sprintf(tType, "[%s]", "ALGMake"); break;
		case 11:   sprintf(tType, "[%s]", "LGMake"); break;
		case 12:   sprintf(tType, "[%s]", "Guardian Make"); break;
		case 13:   sprintf(tType, "[%s]", "Lucky"); break;
		case 112:  sprintf(tType, "[%s]", "TITLE"); break;
		default:   sprintf(tType, "[%s]", "Unknow"); break;
		}

		if (re->tType != 112)
			sprintf(tString01, "%s %s %s [%s].", tType, mMESSAGE->Return(1672 + re->tTribe), re->tAvatarName, tITEM_INFO == NULL ? "null" : tITEM_INFO->iName);
		else
			sprintf(tString01, "%s %s (%s).", tType, mMESSAGE->Return(1672 + re->tTribe), re->tAvatarName, mUTIL->ReturnTribeCallName(int((float)re->tValue * 0.01f) + 1, re->tValue));

		mBOARDUI->Set(0, 0, tString01, aEmptyChar);
		bprintf(tString01);
	}
	return;
	case 2001:
	{
		ENCHANT_NOTICE* re = (ENCHANT_NOTICE*)r->tData;
		//sprintf( tString01, "%s %s Have made %d%s upgrade on an equipment.", mMESSAGE->Return(1672 + re->tTribe), re->tAvatarName, re->tValue * 3, tPercent);

		std::string str = mMESSAGE->Return(1671);//"Have made 150% upgrade on an equipment.", "เสริมพลัง 150% สำเร็จแล้ว", "成功強化150%。", " 님이 150% 강화에 성공하셨습니다."

		replace(str, "150%", "%dxxx");
		sprintf(tString02, str.c_str(), re->tValue * 3);

		str = tString02;
		replace(str, "xxx", "%");
		strcpy(tString02, str.c_str());

		sprintf(tString01, "%s [%s] %s", mMESSAGE->Return(1672 + re->tTribe), re->tAvatarName, tString02);

		mBOARDUI->Set(0, 0, tString01, aEmptyChar);
		bprintf(tString01);
	}
	return;
	case 2101:
	{
		ENCHANT_NOTICE* re = (ENCHANT_NOTICE*)r->tData;
		sprintf(tString01, "%s [%s] Costume+96", mMESSAGE->Return(1672 + re->tTribe), re->tAvatarName, tString02);

		mBOARDUI->Set(0, 0, tString01, aEmptyChar);
		bprintf(tString01);
	}
	return;
	case 2002:
	{
		TOURNAMENT_NOTICE* re = (TOURNAMENT_NOTICE*)r->tData;
		sprintf(tString01, "%s %s have successfully registered for the tournament.", mMESSAGE->Return(1672 + re->tTribe), re->tAvatarName);
		mBOARDUI->Set(0, 0, tString01, aEmptyChar);
		bprintf(tString01);
	}
	return;
	case 2003:
	{
		ENCHANT_NOTICE* re = (ENCHANT_NOTICE*)r->tData;
		sprintf(tString01, "%s [%s] Has Killed NXT Boss", mMESSAGE->Return(1672 + re->tTribe), re->tAvatarName);

		mBOARDUI->Set(0, 0, tString01, aEmptyChar);
		bprintf(tString01);
	}
	return;

	case 1611:
		CopyMemory(&tZoneNumber, r->tData, 4);
		CopyMemory(&v636, &r->tData[4], 4);
		CopyMemory(tAvatarName, &r->tData[8], MAX_AVATAR_NAME_LENGTH);
		GSOUND::Play(&mGDATA->mSOUND_05[362], 0, 100, 1);
		hIndex = mZONEMAININFO->Return241TypeZoneNumber(tZoneNumber);
		sprintf(tString02, "%s [%s] %s", mZONENAME->Return(hIndex), tAvatarName, mMESSAGE->Return(1244));
		mBASICUI->Insert1(tString02, 1u);
		return;
	case 1612:
	case 1613:
		CopyMemory(&tZoneNumber, r->tData, 4);
		CopyMemory(tAvatarName, &r->tData[4], MAX_AVATAR_NAME_LENGTH);
		GSOUND::Play(&mGDATA->mSOUND_05[364], 0, 100, 1);
		hIndex = mZONEMAININFO->Return241TypeZoneNumber(tZoneNumber);
		sprintf(tString02, "%s [%s] %s", mZONENAME->Return(hIndex), tAvatarName, mMESSAGE->Return(1245));
		mBASICUI->Insert1(tString02, 1u);
		return;
	case 1614:
		CopyMemory(&tZoneNumber, r->tData, 4);
		CopyMemory(tAvatarName, &r->tData[4], MAX_AVATAR_NAME_LENGTH);
		GSOUND::Play(&mGDATA->mSOUND_05[363], 0, 100, 1);
		hIndex = mZONEMAININFO->Return241TypeZoneNumber(tZoneNumber);
		sprintf(tString02, "%s [%s] %s", mZONENAME->Return(hIndex), tAvatarName, mMESSAGE->Return(1246));
		mBASICUI->Insert1(tString02, 1u);
		return;
	case 1615:
	{
		int tServerIndex;
		DWORD tUniqueNumber;
		CopyMemory(&tZoneNumber, r->tData, 4);
		CopyMemory(&tServerIndex, &r->tData[4], 4);
		CopyMemory(&tUniqueNumber, &r->tData[8], 4);
		hIndex = mZONEMAININFO->Return241TypeZoneNumber(tZoneNumber);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			if (tServerIndex < mPLAY->MAX_AVATAR_OBJECT && mPLAY->mAVATAR_OBJECT[0].mServerIndex == tServerIndex && mPLAY->mAVATAR_OBJECT[0].mUniqueNumber == tUniqueNumber)
			{
				sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(237));
				mBASICUI->Insert1(tString02, 1u);
				mPLAY->ReturnToBonSung(0);
			}
		}
	}
	return;

#ifdef LNW33
	case 3000:
	{
#define MAX_TOPKILL_NUM	3
#pragma pack(push,1)
		typedef struct _RW_TOPKILL_INFO
		{
			char aName[MAX_AVATAR_NAME_LENGTH];
			int aTribe;
			int aKill;
			BOOL valid;
			int tUserIndex;
		} RW_TOPKILL_INFO;
		typedef struct {
			char tAttackerName[MAX_AVATAR_NAME_LENGTH];
			char tDefenserName[MAX_AVATAR_NAME_LENGTH];
			int tAttackerClan;
			int tDefenserClan;
			RW_TOPKILL_INFO top[MAX_TOPKILL_NUM];
		} KILL_INFO;
#pragma pack(pop)
		KILL_INFO* ki = (KILL_INFO*)r->tData;
		mWebUI.callJSFormat("addDamageText('%s','%s',%d,%d)", ki->tAttackerName, ki->tDefenserName, ki->tAttackerClan, ki->tDefenserClan);

		switch (mMYINFO->mPresentZoneNumber)
		{
		case  49:
		case 146:
		case 149:
		case 154:
		case 157:
		case 160:
		case 120:
		case 121:
		case 122:
		case 295:
		case 296:

		case 267:
		case 268:
		case 269:
		case 250:
		case FFAMAPNUM://ffa top kill

			mWebUI.callJSFormat("createUITopKill("
				"{name: '%s', point: %d, clan: %d},"
				"{name: '%s', point: %d, clan: %d},"
				"{name: '%s', point: %d, clan: %d})"
				, ki->top[0].aName, ki->top[0].aKill, ki->top[0].aTribe
				, ki->top[1].aName, ki->top[1].aKill, ki->top[1].aTribe
				, ki->top[2].aName, ki->top[2].aKill, ki->top[2].aTribe
			);
			break;
		}

	}
	return;
#endif

	}
#pragma endregion CUSTOM_BC

#pragma endregion VAR

	tSort = r->tSort;
	CopyMemory(tData, r->tData, MAX_BROADCAST_DATA_SIZE);
	v672 = -1;
	v704 = 0;
	v667 = 0;
	v673 = -1;
	v655 = 0;
	v659 = 0;
	v677 = -1;
	v629 = 0;
	v643 = -1;
	v692 = 0;
	v674 = 0;
	v630 = 0;
	v698 = 54;
	v668 = -1;
	v669 = -1;
	v644 = -1;
	v680 = 0;
	v645 = 0;
	v646[0] = 0;
	v646[1] = 0;
	v646[2] = 0;
	v646[3] = 0;
	v699 = 0;
	v663 = 0;

	int tZone049TypeZoneIndex = 0;
	int tZone051TypeZoneIndex = 0;
	int tZone053TypeZoneIndex = 0;
	switch (tSort)
	{
	case 1:
		CopyMemory(&tZone049TypeZoneIndex, tData, 4);
		CopyMemory(&v636, &tData[4], 4);
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(1, tZone049TypeZoneIndex);
		if (mZONEMAININFO->CheckLevelBattleZoneNumber(hIndex))
		{
			GSOUND::Play(&mGDATA->mSOUND_05[226], 0, 100, 1);
			sprintf(tString02, "%s [%d]%s", mZONENAME->Return(hIndex), v636, mMESSAGE->Return(231));
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 2:
		CopyMemory(&tZone049TypeZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone049TypeState[tZone049TypeZoneIndex] = 1;
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(1, tZone049TypeZoneIndex);
		if (mZONEMAININFO->CheckLevelBattleZoneNumber(hIndex))
		{
			GSOUND::Play(&mGDATA->mSOUND_05[259], 0, 100, 1);
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(232));
			mBASICUI->Insert1(tString02, 1u);
			if (hIndex == mMYINFO->mPresentZoneNumber)
			{
				return;
			}
			if (mGAMEOPTION->mWarAccept == 1)
			{
				mMYINFO->mLevelBattleZoneNumberForMove = hIndex;
				sprintf(tString02, "%s%s", mZONENAME->Return(hIndex), mMESSAGE->Return(242));
				mCBOXUI->Set(4, tString02, aEmptyChar);
			}
		}
		return;
	case 3:
		CopyMemory(&tZone049TypeZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone049TypeState[tZone049TypeZoneIndex] = 2;
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(1, tZone049TypeZoneIndex);
		if (mZONEMAININFO->CheckLevelBattleZoneNumber(hIndex))
		{
			GSOUND::Play(&mGDATA->mSOUND_05[259], 0, 100, 1);
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(233));
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 4:
		CopyMemory(&tZone049TypeZoneIndex, tData, 4);
		CopyMemory(&v636, &tData[4], 4);
		mPLAY->mWorldInfo.mZone049TypeState[tZone049TypeZoneIndex] = 3;
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(1, tZone049TypeZoneIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			GSOUND::Play(&mGDATA->mSOUND_05[227], 0, 100, 1);
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(234));
			mBASICUI->Insert1(tString02, 1u);
			mMYINFO->mCheckLevelBattle49TypeOpenEffect = 1;
			mMYINFO->mLevelBattle49TypeOpenEffectImageIndex = 0;
			GSOUND::Play(&mGDATA->mSOUND_05[210], 0, 100, 1);
			mMYINFO->mCheckLevelBattleOpenGateEffect = 1;
			mMYINFO->mLevelBattleOpenGateEffectFrame = 0.0f;
			mMYINFO->mLevelBattle49TypeRemainTime = v636 / 2;
			sprintf(tString02, "[%d]%s", mMYINFO->mLevelBattle49TypeRemainTime, mMESSAGE->Return(843));
			mBASICUI->Insert1(tString02, 1u);
			mMYINFO->mCheckLevelBattle49TypeInfo = 1;
			mMYINFO->mLevelBattle49TypeInfo[0] = 0;
			mMYINFO->mLevelBattle49TypeInfo[1] = 0;
			mMYINFO->mLevelBattle49TypeInfo[2] = 0;
			mMYINFO->mLevelBattle49TypeInfo[3] = 0;
#ifdef LNW33
			mWebUI.callJSFormat("setUITimer(%d)", mMYINFO->mLevelBattle49TypeRemainTime);
#endif
		}
		return;
	case 5:
		CopyMemory(&tZone049TypeZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone049TypeState[tZone049TypeZoneIndex] = 5;
		mPLAY->mWorldInfo.mZone049TypeStateTime[tZone049TypeZoneIndex] = mUTIL->ReturnBattleTimeInfo();
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(1, tZone049TypeZoneIndex);
		mZONEMAININFO->CheckLevelBattleZoneNumber(hIndex);
		return;
	case 6:
		CopyMemory(&tZone049TypeZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone049TypeState[tZone049TypeZoneIndex] = 5;
		mPLAY->mWorldInfo.mZone049TypeStateTime[tZone049TypeZoneIndex] = mUTIL->ReturnBattleTimeInfo();
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(1, tZone049TypeZoneIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(860));
			mBASICUI->Insert1(tString02, 1u);
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 7:
		CopyMemory(&tZone049TypeZoneIndex, tData, 4);
		CopyMemory(&tTribe, &tData[4], 4);
		mPLAY->mWorldInfo.mZone049TypeState[tZone049TypeZoneIndex] = 4;
		mPLAY->mWorldInfo.mZone049TypeStateTime[tZone049TypeZoneIndex] = mUTIL->ReturnBattleTimeInfo();
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(1, tZone049TypeZoneIndex);
		if (mZONEMAININFO->CheckLevelBattleZoneNumber(hIndex))
		{
			GSOUND::Play(&mGDATA->mSOUND_05[228], 0, 100, 1);
			tAllianceTribe1 = mPLAY->ReturnAllianceTribe(tTribe);
			if (tAllianceTribe1 == -1)
			{
				sprintf(tString02, "%s [%s] %s", mZONENAME->Return(hIndex), mPLAY->ReturnTribeName(tTribe), mMESSAGE->Return(236));
			}
			else
			{
				sprintf(tString02, "%s [%s],[%s] %s", mZONENAME->Return(hIndex), mPLAY->ReturnTribeName(tTribe), mPLAY->ReturnTribeName(tAllianceTribe1), mMESSAGE->Return(236));
			}
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 8:
		CopyMemory(&tZone049TypeZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone049TypeState[tZone049TypeZoneIndex] = 5;
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(1, tZone049TypeZoneIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(237));
			mBASICUI->Insert1(tString02, 1u);
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 9:
		CopyMemory(&tZone049TypeZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone049TypeState[tZone049TypeZoneIndex] = 0;
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(1, tZone049TypeZoneIndex);
		mZONEMAININFO->CheckLevelBattleZoneNumber(hIndex);
		return;
	case 10:
		CopyMemory(&tZone051TypeZoneIndex, tData, 4);
		CopyMemory(&v636, &tData[4], 4);
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(2, tZone051TypeZoneIndex);
		if (mZONEMAININFO->CheckLevelBattleZoneNumber(hIndex))
		{
			GSOUND::Play(&mGDATA->mSOUND_05[226], 0, 100, 1);
			sprintf(tString02, "%s [%d]%s", mZONENAME->Return(hIndex), v636, mMESSAGE->Return(231));
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 11:
		CopyMemory(&tZone051TypeZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone051TypeState[tZone051TypeZoneIndex] = 1;
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(2, tZone051TypeZoneIndex);
		if (mZONEMAININFO->CheckLevelBattleZoneNumber(hIndex))
		{
			GSOUND::Play(&mGDATA->mSOUND_05[259], 0, 100, 1);
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(232));
			mBASICUI->Insert1(tString02, 1u);
			if (hIndex == mMYINFO->mPresentZoneNumber)
			{
				return;
			}
			if (mGAMEOPTION->mWarAccept == 1)
			{
				mMYINFO->mLevelBattleZoneNumberForMove = hIndex;
				sprintf(tString02, "%s%s", mZONENAME->Return(hIndex), mMESSAGE->Return(242));
				mCBOXUI->Set(4, tString02, aEmptyChar);
			}
		}
		return;
	case 12:
		CopyMemory(&tZone051TypeZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone051TypeState[tZone051TypeZoneIndex] = 2;
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(2, tZone051TypeZoneIndex);
		if (mZONEMAININFO->CheckLevelBattleZoneNumber(hIndex))
		{
			GSOUND::Play(&mGDATA->mSOUND_05[259], 0, 100, 1);
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(233));
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 13:
		CopyMemory(&tZone051TypeZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone051TypeState[tZone051TypeZoneIndex] = 3;
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(2, tZone051TypeZoneIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			GSOUND::Play(&mGDATA->mSOUND_05[227], 0, 100, 1);
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(234));
			mBASICUI->Insert1(tString02, 1u);
			mMYINFO->mCheckLevelBattle51TypeOpenEffect = 1;
			mMYINFO->mLevelBattle51TypeOpenEffectImageIndex = 0;
			GSOUND::Play(&mGDATA->mSOUND_05[210], 0, 100, 1);
			mMYINFO->mCheckLevelBattleOpenGateEffect = 1;
			mMYINFO->mLevelBattleOpenGateEffectFrame = 0.0f;
		}
		return;
	case 14:
		CopyMemory(&tZone051TypeZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone051TypeState[tZone051TypeZoneIndex] = 5;
		mPLAY->mWorldInfo.mZone051TypeStateTime[tZone051TypeZoneIndex] = mUTIL->ReturnBattleTimeInfo();
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(2, tZone051TypeZoneIndex);
		mZONEMAININFO->CheckLevelBattleZoneNumber(hIndex);
		return;
	case 15:
		CopyMemory(&tZone051TypeZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone051TypeState[tZone051TypeZoneIndex] = 5;
		mPLAY->mWorldInfo.mZone051TypeStateTime[tZone051TypeZoneIndex] = mUTIL->ReturnBattleTimeInfo();
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(2, tZone051TypeZoneIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(235));
			mBASICUI->Insert1(tString02, 1u);
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 16:
		CopyMemory(&tZone051TypeZoneIndex, tData, 4);
		CopyMemory(&tTribe, &tData[4], 4);
		mPLAY->mWorldInfo.mZone051TypeState[tZone051TypeZoneIndex] = 4;
		mPLAY->mWorldInfo.mZone051TypeStateTime[tZone051TypeZoneIndex] = mUTIL->ReturnBattleTimeInfo();
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(2, tZone051TypeZoneIndex);
		if (mZONEMAININFO->CheckLevelBattleZoneNumber(hIndex))
		{
			GSOUND::Play(&mGDATA->mSOUND_05[228], 0, 100, 1);
			tAllianceTribe1 = mPLAY->ReturnAllianceTribe(tTribe);
			if (tAllianceTribe1 == -1)
			{
				sprintf(tString02, "%s [%s] %s", mZONENAME->Return(hIndex), mPLAY->ReturnTribeName(tTribe), mMESSAGE->Return(236));
			}
			else
			{
				sprintf(tString02, "%s [%s],[%s] %s", mZONENAME->Return(hIndex), mPLAY->ReturnTribeName(tTribe), mPLAY->ReturnTribeName(tAllianceTribe1), mMESSAGE->Return(236));
			}
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 17:
		CopyMemory(&tZone051TypeZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone051TypeState[tZone051TypeZoneIndex] = 5;
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(2, tZone051TypeZoneIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(237));
			mBASICUI->Insert1(tString02, 1u);
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 18:
		CopyMemory(&tZone051TypeZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone051TypeState[tZone051TypeZoneIndex] = 0;
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(2, tZone051TypeZoneIndex);
		mZONEMAININFO->CheckLevelBattleZoneNumber(hIndex);
		return;
	case 19:
		CopyMemory(&tZone053TypeZoneIndex, tData, 4);
		CopyMemory(&v636, &tData[4], 4);
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(3, tZone053TypeZoneIndex);
		if (mZONEMAININFO->CheckLevelBattleZoneNumber(hIndex))
		{
			GSOUND::Play(&mGDATA->mSOUND_05[226], 0, 100, 1);
			sprintf(tString02, "%s [%d]%s", mZONENAME->Return(hIndex), v636, mMESSAGE->Return(231));
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 20:
		CopyMemory(&tZone053TypeZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone053TypeState[tZone053TypeZoneIndex] = 1;
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(3, tZone053TypeZoneIndex);
		if (mZONEMAININFO->CheckLevelBattleZoneNumber(hIndex))
		{
			GSOUND::Play(&mGDATA->mSOUND_05[259], 0, 100, 1);
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(232));
			mBASICUI->Insert1(tString02, 1u);
			if (hIndex == mMYINFO->mPresentZoneNumber)
			{
				return;
			}
			if (mGAMEOPTION->mWarAccept == 1)
			{
				mMYINFO->mLevelBattleZoneNumberForMove = hIndex;
				sprintf(tString02, "%s%s", mZONENAME->Return(hIndex), mMESSAGE->Return(242));
				mCBOXUI->Set(4, tString02, aEmptyChar);
			}
		}
		return;
	case 21:
		CopyMemory(&tZone053TypeZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone053TypeState[tZone053TypeZoneIndex] = 2;
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(3, tZone053TypeZoneIndex);
		if (mZONEMAININFO->CheckLevelBattleZoneNumber(hIndex))
		{
			GSOUND::Play(&mGDATA->mSOUND_05[259], 0, 100, 1);
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(233));
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 22:
		CopyMemory(&tZone053TypeZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone053TypeState[tZone053TypeZoneIndex] = 3;
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(3, tZone053TypeZoneIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			GSOUND::Play(&mGDATA->mSOUND_05[227], 0, 100, 1);
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(234));
			mBASICUI->Insert1(tString02, 1u);
			mMYINFO->mCheckLevelBattle53TypeOpenEffect = 1;
			mMYINFO->mLevelBattle53TypeOpenEffectImageIndex = 0;
			GSOUND::Play(&mGDATA->mSOUND_05[210], 0, 100, 1);
			mMYINFO->mCheckLevelBattleOpenGateEffect = 1;
			mMYINFO->mLevelBattleOpenGateEffectFrame = 0.0f;
		}
		return;
	case 23:
		CopyMemory(&tZone053TypeZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone053TypeState[tZone053TypeZoneIndex] = 5;
		mPLAY->mWorldInfo.mZone053TypeStateTime[tZone053TypeZoneIndex] = mUTIL->ReturnBattleTimeInfo();
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(3, tZone053TypeZoneIndex);
		mZONEMAININFO->CheckLevelBattleZoneNumber(hIndex);
		return;
	case 24:
		CopyMemory(&tZone053TypeZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone053TypeState[tZone053TypeZoneIndex] = 5;
		mPLAY->mWorldInfo.mZone053TypeStateTime[tZone053TypeZoneIndex] = mUTIL->ReturnBattleTimeInfo();
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(3, tZone053TypeZoneIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(235));
			mBASICUI->Insert1(tString02, 1u);
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 25:
		CopyMemory(&tZone053TypeZoneIndex, tData, 4);
		CopyMemory(&tTribe, &tData[4], 4);
		CopyMemory(tAvatarName, &tData[8], MAX_AVATAR_NAME_LENGTH);
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(3, tZone053TypeZoneIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			GSOUND::Play(&mGDATA->mSOUND_05[259], 0, 100, 1);
			switch (tTribe)
			{
			case 0:
			case 1:
			case 2:
			case 3:
				sprintf(tString02, "%s [%s] [%s] %s", mZONENAME->Return(hIndex), mMESSAGE->Return(75 + tTribe), tAvatarName, mMESSAGE->Return(243));
				break;
			}
			mBASICUI->Insert1(tString02, 1u);
			mMYINFO->mCheckLevelBattle53TypeEffect1 = 1;
			mMYINFO->mLevelBattle53TypeEffectFrame1 = 0.0f;
		}
		return;
	case 26:
		CopyMemory(&tZone053TypeZoneIndex, tData, 4);
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(3, tZone053TypeZoneIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			GSOUND::Play(&mGDATA->mSOUND_05[259], 0, 100, 1);
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(244));
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 27:
		CopyMemory(&tZone053TypeZoneIndex, tData, 4);
		CopyMemory(&v636, &tData[4], 4);
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(3, tZone053TypeZoneIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			GSOUND::Play(&mGDATA->mSOUND_05[259], 0, 100, 1);
			sprintf(tString02, "%s [%d]%s", mZONENAME->Return(hIndex), v636, mMESSAGE->Return(245));
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 28:
		CopyMemory(&tZone053TypeZoneIndex, tData, 4);
		CopyMemory(&tTribe, &tData[4], 4);
		CopyMemory(tAvatarName, &tData[8], MAX_AVATAR_NAME_LENGTH);
		mPLAY->mWorldInfo.mZone053TypeState[tZone053TypeZoneIndex] = 4;
		mPLAY->mWorldInfo.mZone053TypeStateTime[tZone053TypeZoneIndex] = mUTIL->ReturnBattleTimeInfo();
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(3, tZone053TypeZoneIndex);
		if (mZONEMAININFO->CheckLevelBattleZoneNumber(hIndex))
		{
			GSOUND::Play(&mGDATA->mSOUND_05[228], 0, 100, 1);
			tAllianceTribe1 = mPLAY->ReturnAllianceTribe(tTribe);
			if (tAllianceTribe1 == -1)
			{
				sprintf(tString02, "%s [%s-%s] %s", mZONENAME->Return(hIndex), mPLAY->ReturnTribeName(tTribe), tAvatarName, mMESSAGE->Return(246));
			}
			else
			{
				sprintf(tString02, "%s [%s-%s],[%s] %s", mZONENAME->Return(hIndex), mPLAY->ReturnTribeName(tTribe), tAvatarName, mPLAY->ReturnTribeName(tAllianceTribe1), mMESSAGE->Return(246));
			}
			mBASICUI->Insert1(tString02, 1u);
			mMYINFO->mCheckLevelBattle53TypeEffect2 = 1;
			mMYINFO->mLevelBattle53TypeEffectFrame2 = 0.0f;
		}
		return;
	case 29:
		CopyMemory(&tZone053TypeZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone053TypeState[tZone053TypeZoneIndex] = 5;
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(3, tZone053TypeZoneIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(237));
			mBASICUI->Insert1(tString02, 1u);
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 30:
		CopyMemory(&tZone053TypeZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone053TypeState[tZone053TypeZoneIndex] = 0;
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(3, tZone053TypeZoneIndex);
		mZONEMAININFO->CheckLevelBattleZoneNumber(hIndex);
		return;
	case 31:
		CopyMemory(&tTribeGuardIndex1, tData, 4);
		CopyMemory(&tTribeGuardIndex2, &tData[4], 4);
		mPLAY->mWorldInfo.mTribeGuardState[tTribeGuardIndex1][tTribeGuardIndex2] = 0;
		sprintf(tString01, "[%s]%s", mMESSAGE->Return(75 + tTribeGuardIndex1), mMESSAGE->Return(251 + tTribeGuardIndex2));
		mBOARDUI->Set(3, 4, tString01, aEmptyChar);
		return;
	case 32:
		CopyMemory(&tTribeGuardIndex1, tData, 4);
		CopyMemory(&tTribeGuardIndex2, &tData[4], 4);
		mPLAY->mWorldInfo.mTribeGuardState[tTribeGuardIndex1][tTribeGuardIndex2] = 1;
		sprintf(tString01, "[%s]%s", mMESSAGE->Return(75 + tTribeGuardIndex1), mMESSAGE->Return(255 + tTribeGuardIndex2));
		mBOARDUI->Set(3, 4, tString01, aEmptyChar);
		return;
	case 33:
		CopyMemory(&v636, tData, 4);
		sprintf(tString02, "[%d]%s", v636, mMESSAGE->Return(271));
		mBOARDUI->Set(2, 1, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 34:
		sprintf(tString02, "%s", mMESSAGE->Return(272));
		mBOARDUI->Set(2, 2, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 35:
		CopyMemory(&tTribe, tData, 4);
		CopyMemory(tAvatarName, &tData[4], 13);
		sprintf(tString02, "[%s] [%s] %s", mMESSAGE->Return(75 + tTribe), tAvatarName, mMESSAGE->Return(273));
		mBOARDUI->Set(2, 4, tString02, aEmptyChar);
		bprintf(tString02);
		if (mMYINFO->mPresentZoneNumber == 38)
		{
			mMYINFO->mCheckZone038Effect1 = 1;
			mMYINFO->mZone038EffectFrame1 = 0.0f;
		}
		return;
	case 36:
		sprintf(tString02, "%s", mMESSAGE->Return(274));
		mBOARDUI->Set(2, 4, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 37:
		CopyMemory(&v636, tData, 4);
		sprintf(tString02, "[%d]%s", v636, mMESSAGE->Return(275));
		mBOARDUI->Set(2, 4, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 38:
		CopyMemory(&tTribe, tData, 4);
		CopyMemory(tAvatarName, &tData[4], 13);
		mPLAY->mWorldInfo.mZone038WinTribe = tTribe;
		mPLAY->mWorldInfo.mZone038WinTribeTime = mUTIL->ReturnBattleTimeInfo();
		switch (tTribe)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			sprintf(tString02, "[%s] [%s] %s", mMESSAGE->Return(75 + tTribe), tAvatarName, mMESSAGE->Return(276));
			break;
		}
		mBOARDUI->Set(2, 3, tString02, aEmptyChar);
		bprintf(tString02);
		if (mMYINFO->mPresentZoneNumber <= 74)
		{
			if (mMYINFO->mPresentZoneNumber != 74)
			{
				if (mMYINFO->mPresentZoneNumber == 38)
				{
					mMYINFO->mCheckZone038Effect2 = 1;
					mMYINFO->mZone038EffectFrame2 = 0.0f;
					return;
				}
				if (mMYINFO->mPresentZoneNumber != 39)
					return;
			}
			mPLAY->ReturnToBonSung(0);
			return;
		}

		if (mMYINFO->mPresentZoneNumber < 144)
			return;

		switch (mMYINFO->mPresentZoneNumber)
		{
		case 39:
		case 144:
		case 145:
		case 313:
		case 314:
		case 315:
		case 316:
			mPLAY->ReturnToBonSung(0);
			return;
		}

		if (mMYINFO->mPresentZoneNumber == 310 && mMYINFO->mUseAvatar.aTribe != mPLAY->mWorldInfo.mZone038WinTribe && !mMYINFO->mUseAvatar.aZone038Ticket)
			mPLAY->ReturnToBonSung(0);
		return;
	case 39:
		CopyMemory(&v636, tData, 4);
		sprintf(tString02, "[%d]%s", v636, mMESSAGE->Return(277));
		mBOARDUI->Set(3, 1, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 40:
		mPLAY->mWorldInfo.mTribeSymbolBattle = 1;
		mPLAY->mWorldInfo.mTribeSymbol[0] = 0;
		mPLAY->mWorldInfo.mTribeSymbol[1] = 1;
		mPLAY->mWorldInfo.mTribeSymbol[2] = 2;
		mPLAY->mWorldInfo.mTribeSymbol[3] = 3;
		sprintf(tString02, "%s", mMESSAGE->Return(278));
		mBOARDUI->Set(3, 2, tString02, aEmptyChar);
		bprintf(tString02);
		switch (mMYINFO->mPresentZoneNumber)
		{
		case 50:
		case 52:
		case 85:
		case 99:
		case 100:
		case 170:
		case 196:
			mPLAY->ReturnToBonSung(0);
			break;
		default:
			break;
		}
		mMYINFO->mUseAvatar.aRankBuffType = 0;
		mMYINFO->mUseAvatar.aRankPoint = 0;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aRankPoint = 0;
		return;
	case 41:
		CopyMemory(&tTribeSymbolIndex, tData, 4);
		CopyMemory(&tTribe, &tData[4], 4);
		CopyMemory(tAvatarName, &tData[8], MAX_AVATAR_NAME_LENGTH);
		strcpy(tString02, aEmptyChar);
		switch (tTribeSymbolIndex)
		{
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
			sprintf(tString01, "%s", mMESSAGE->Return(279 + tTribeSymbolIndex));
			break;
		}
		strcat(tString02, tString01);
		switch (tTribe)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			sprintf(tString01, " [%s] [%s] %s", mMESSAGE->Return(75 + tTribe), tAvatarName, mMESSAGE->Return(284));
			break;
		}
		strcat(tString02, tString01);
		mBOARDUI->Set(3, 3, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 42:
		CopyMemory(&tTribeSymbolIndex, tData, 4);
		CopyMemory(&tWinTribeForSymbol, &tData[4], 4);
		switch (tTribeSymbolIndex)
		{
		case 0:
			mPLAY->mWorldInfo.mTribeSymbol[0] = tWinTribeForSymbol;
			break;
		case 1:
			mPLAY->mWorldInfo.mTribeSymbol[1] = tWinTribeForSymbol;
			break;
		case 2:
			mPLAY->mWorldInfo.mTribeSymbol[2] = tWinTribeForSymbol;
			break;
		case 3:
			mPLAY->mWorldInfo.mTribeSymbol[3] = tWinTribeForSymbol;
			break;
		case 4:
			mPLAY->mWorldInfo.mMonsterSymbol = tWinTribeForSymbol;
			mPLAY->mWorldInfo.mMonsterSymbolEndTime = mUTIL->ReturnBattleTimeInfo();
			break;
		}
		strcpy(tString02, aEmptyChar);
		switch (tTribeSymbolIndex)
		{
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
			sprintf(tString01, "%s", mMESSAGE->Return(279 + tTribeSymbolIndex));
			break;
		}
		strcat(tString02, tString01);
		switch (tWinTribeForSymbol)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			sprintf(tString01, " [%s] %s", mMESSAGE->Return(75 + tWinTribeForSymbol), mMESSAGE->Return(285));
			break;
		}
		strcat(tString02, tString01);
		mBOARDUI->Set(3, 4, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 43:
		CopyMemory(&tTribeSymbolIndex, tData, 4);
		switch (tTribeSymbolIndex)
		{
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
			sprintf(tString02, "%s %s", mMESSAGE->Return(279 + tTribeSymbolIndex), mMESSAGE->Return(286));
			break;
		}
		mBOARDUI->Set(3, 5, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 44:
		CopyMemory(&v636, tData, 4);
		sprintf(tString02, "[%d]%s", v636, mMESSAGE->Return(287));
		mBOARDUI->Set(3, 6, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 45:
		mPLAY->mWorldInfo.mTribeSymbolBattle = 0;
		mPLAY->mWorldInfo.mTribeMasterCallAbility[0] = 0;
		mPLAY->mWorldInfo.mTribeMasterCallAbility[1] = 0;
		mPLAY->mWorldInfo.mTribeMasterCallAbility[2] = 0;
		mPLAY->mWorldInfo.mTribeMasterCallAbility[3] = 0;
		sprintf(tString02, "%s", mMESSAGE->Return(288));
		mBOARDUI->Set(3, 7, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 46:
		CopyMemory(&tAllianceTribe1, tData, 4);
		CopyMemory(&tAllianceTribe2, &tData[4], 4);
		if ((mPLAY->mWorldInfo.mAllianceState[0][0] == -1) && (mPLAY->mWorldInfo.mAllianceState[0][1] == -1))
		{
			tAllianceIndex = 0;
		}
		else
		{
			tAllianceIndex = 1;
		}
		mPLAY->mWorldInfo.mPossibleAllianceInfo[tAllianceTribe1][0] = 0;
		mPLAY->mWorldInfo.mPossibleAllianceInfo[tAllianceTribe1][1] = 0;
		mPLAY->mWorldInfo.mPossibleAllianceInfo[tAllianceTribe2][0] = 0;
		mPLAY->mWorldInfo.mPossibleAllianceInfo[tAllianceTribe2][1] = 0;
		mPLAY->mWorldInfo.mAllianceState[tAllianceIndex][0] = tAllianceTribe1;
		mPLAY->mWorldInfo.mAllianceState[tAllianceIndex][1] = tAllianceTribe2;
		strcpy(tString02, aEmptyChar);
		switch (tAllianceTribe1)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			sprintf(tString01, "[%s]%s", mMESSAGE->Return(75 + tAllianceTribe1), mMESSAGE->Return(377));
			break;
		}
		strcat(tString02, tString01);
		switch (tAllianceTribe2)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			sprintf(tString01, " [%s]%s", mMESSAGE->Return(75 + tAllianceTribe2), mMESSAGE->Return(378));
			break;
		}
		strcat(tString02, tString01);
		mBOARDUI->Set(10, 1, tString02, aEmptyChar);
		if (mMYINFO->mPresentZoneNumber == 37)
		{
			mMYINFO->mCheckZone037Effect1 = 1;
			mMYINFO->mZone037EffectFrame1 = 0.0f;
		}
		return;
	case 47:
		CopyMemory(&tAllianceTribe1, tData, 4);
		CopyMemory(&tAllianceTribe2, &tData[4], 4);
		CopyMemory(&tPossibleAllianceDate01, &tData[8], 4);
		CopyMemory(&tPossibleAllianceDate02, &tData[12], 4);
		if (((mPLAY->mWorldInfo.mAllianceState[0][0] == tAllianceTribe1) && (mPLAY->mWorldInfo.mAllianceState[0][1] == tAllianceTribe2)) ||
			((mPLAY->mWorldInfo.mAllianceState[0][1] == tAllianceTribe1) && (mPLAY->mWorldInfo.mAllianceState[0][0] == tAllianceTribe2)))
		{
			tAllianceIndex = 0;
		}
		else
		{
			tAllianceIndex = 1;
		}
		mPLAY->mWorldInfo.mPossibleAllianceInfo[tAllianceTribe1][0] = tPossibleAllianceDate01;
		mPLAY->mWorldInfo.mPossibleAllianceInfo[tAllianceTribe1][1] = 1;
		mPLAY->mWorldInfo.mPossibleAllianceInfo[tAllianceTribe2][0] = tPossibleAllianceDate02;
		mPLAY->mWorldInfo.mPossibleAllianceInfo[tAllianceTribe2][1] = 1;
		mPLAY->mWorldInfo.mAllianceState[tAllianceIndex][0] = -1;
		mPLAY->mWorldInfo.mAllianceState[tAllianceIndex][1] = -1;
		strcpy(tString02, aEmptyChar);
		switch (tAllianceTribe1)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			sprintf(tString01, "[%s]%s", mMESSAGE->Return(75 + tAllianceTribe1), mMESSAGE->Return(377));
			break;
		}
		strcat(tString02, tString01);
		switch (tAllianceTribe2)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			sprintf(tString01, " [%s]%s", mMESSAGE->Return(75 + tAllianceTribe2), mMESSAGE->Return(379));
			break;
		}
		strcat(tString02, tString01);
		mBOARDUI->Set(10, 2, tString02, aEmptyChar);
		if (mMYINFO->mPresentZoneNumber == 37)
		{
			mMYINFO->mCheckZone037Effect2 = 1;
			mMYINFO->mZone037EffectFrame2 = 0.0f;
		}
		return;
	case 48:
		CopyMemory(&tAllianceStoneIndex, tData, 4);
		CopyMemory(&tTribe, &tData[4], 4);
		CopyMemory(tAvatarName, &tData[8], MAX_AVATAR_NAME_LENGTH);
		strcpy(tString02, aEmptyChar);
		switch (tAllianceStoneIndex)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			sprintf(tString01, "%s", mMESSAGE->Return(380 + tAllianceStoneIndex));
			break;
		}
		strcat(tString02, tString01);
		switch (tTribe)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			sprintf(tString01, " [%s] [%s] %s", mMESSAGE->Return(75 + tTribe), tAvatarName, mMESSAGE->Return(284));
			break;
		}
		strcat(tString02, tString01);
		mBOARDUI->Set(10, 3, tString02, aEmptyChar);
		return;
	case 49:
		CopyMemory(&tAllianceTribe1, tData, 4);
		CopyMemory(&tAllianceTribe2, &tData[4], 4);
		CopyMemory(&tPossibleAllianceDate01, &tData[8], 4);
		CopyMemory(&tPossibleAllianceDate02, &tData[12], 4);
		if (((mPLAY->mWorldInfo.mAllianceState[0][0] == tAllianceTribe1) && (mPLAY->mWorldInfo.mAllianceState[0][1] == tAllianceTribe2)) ||
			((mPLAY->mWorldInfo.mAllianceState[0][1] == tAllianceTribe1) && (mPLAY->mWorldInfo.mAllianceState[0][0] == tAllianceTribe2)))
		{
			tAllianceIndex = 0;
		}
		else
		{
			tAllianceIndex = 1;
		}

		CopyMemory(&tAllianceStoneIndex, &tData[16], 4);
		CopyMemory(&tTribe, &tData[20], 4);
		CopyMemory(tAvatarName, &tData[24], MAX_AVATAR_NAME_LENGTH);
		mPLAY->mWorldInfo.mPossibleAllianceInfo[tAllianceTribe1][0] = tPossibleAllianceDate01;
		mPLAY->mWorldInfo.mPossibleAllianceInfo[tAllianceTribe1][1] = 1;
		mPLAY->mWorldInfo.mPossibleAllianceInfo[tAllianceTribe2][0] = tPossibleAllianceDate02;
		mPLAY->mWorldInfo.mPossibleAllianceInfo[tAllianceTribe2][1] = 1;
		mPLAY->mWorldInfo.mAllianceState[tAllianceIndex][0] = -1;
		mPLAY->mWorldInfo.mAllianceState[tAllianceIndex][1] = -1;
		strcpy(tString02, aEmptyChar);
		switch (tAllianceStoneIndex)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			sprintf(tString01, "%s", mMESSAGE->Return(380 + tAllianceStoneIndex));
			break;
		}
		strcat(tString02, tString01);
		switch (tTribe)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			sprintf(tString01, " [%s] [%s] %s", mMESSAGE->Return(75 + tTribe), tAvatarName, mMESSAGE->Return(285));
			break;
		}
		strcat(tString02, tString01);
		mBOARDUI->Set(10, 4, tString02, aEmptyChar);
		return;
	case 50:
		CopyMemory(&tAllianceStoneIndex, tData, 4);
		switch (tAllianceStoneIndex)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			sprintf(tString02, "%s %s", mMESSAGE->Return(380 + tAllianceStoneIndex), mMESSAGE->Return(286));
			break;
		}
		mBOARDUI->Set(10, 5, tString02, aEmptyChar);
		return;
	case 51:
		CopyMemory(&tTribe, tData, 4);
		CopyMemory(tAvatarName, &tData[4], 13);
		strcpy(tString02, aEmptyChar);
		switch (tTribe)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			sprintf(tString01, "[%s]", mMESSAGE->Return(75 + tTribe));
			break;
		}
		strcat(tString02, tString01);
		sprintf(tString01, " [%s]%s", tAvatarName, mMESSAGE->Return(259));
		strcat(tString02, tString01);
		bprintf(tString02);
		return;
	case 52:
		mPLAY->mWorldInfo.mTribeVoteState[0] = 1;
		mPLAY->mWorldInfo.mTribeVoteState[1] = 1;
		mPLAY->mWorldInfo.mTribeVoteState[2] = 1;
		mPLAY->mWorldInfo.mTribeVoteState[3] = 1;
		for (i = 0; i < MAX_TRIBE_NUM; i++)
		{
			for (j = 0; j < MAX_TRIBE_VOTE_AVATAR_NUM; j++)
			{
				strcpy(mPLAY->mTribeInfo.mTribeVoteName[i][j], aEmptyChar);
				mPLAY->mTribeInfo.mTribeVoteLevel[i][j] = 0;
				mPLAY->mTribeInfo.mTribeVoteKillOtherTribe[i][j] = 0;
				mPLAY->mTribeInfo.mTribeVotePoint[i][j] = 0;
			}
		}
		strcpy(tString02, mMESSAGE->Return(762));
		mBOARDUI->Set(11, 1, tString02, aEmptyChar);
		return;
	case 53:
		mPLAY->mWorldInfo.mTribeVoteState[0] = 2;
		mPLAY->mWorldInfo.mTribeVoteState[1] = 2;
		mPLAY->mWorldInfo.mTribeVoteState[2] = 2;
		mPLAY->mWorldInfo.mTribeVoteState[3] = 2;
		strcpy(tString02, mMESSAGE->Return(763));
		mBOARDUI->Set(11, 2, tString02, aEmptyChar);
		return;
	case 54:
		mPLAY->mWorldInfo.mTribeVoteState[0] = 3;
		mPLAY->mWorldInfo.mTribeVoteState[1] = 3;
		mPLAY->mWorldInfo.mTribeVoteState[2] = 3;
		mPLAY->mWorldInfo.mTribeVoteState[3] = 3;
		strcpy(tString02, mMESSAGE->Return(764));
		mBOARDUI->Set(11, 3, tString02, aEmptyChar);
		return;
	case 55:
		mPLAY->mWorldInfo.mTribeVoteState[0] = 4;
		mPLAY->mWorldInfo.mTribeVoteState[1] = 4;
		mPLAY->mWorldInfo.mTribeVoteState[2] = 4;
		mPLAY->mWorldInfo.mTribeVoteState[3] = 4;
		for (i = 0; i < MAX_TRIBE_NUM; i++)
		{
			v693 = -1;
			for (j = 0; j < MAX_TRIBE_VOTE_AVATAR_NUM; j++)
			{
				if (strcmp(mPLAY->mTribeInfo.mTribeVoteName[i][j], aEmptyChar) && mPLAY->mTribeInfo.mTribeVotePoint[i][j] >= 1)
				{
					if (v693 == -1)
					{
						v693 = j;
					}
					else if (mPLAY->mTribeInfo.mTribeVotePoint[i][j] > mPLAY->mTribeInfo.mTribeVotePoint[i][v693])
					{
						v693 = j;
					}
				}
			}
			if (v693 == -1)
				strcpy(mPLAY->mTribeInfo.mTribeMaster[i], aEmptyChar);
			else
				strcpy(mPLAY->mTribeInfo.mTribeMaster[i], mPLAY->mTribeInfo.mTribeVoteName[i][v693]);
			for (j = 0; j < 12; ++j)
				strcpy(mPLAY->mTribeInfo.mTribeSubMaster[i][j], aEmptyChar);
		}
		strcpy(tString02, mMESSAGE->Return(765));
		mBOARDUI->Set(11, 4, tString02, aEmptyChar);
		return;
	case 56:
		mPLAY->mWorldInfo.mTribeVoteState[0] = 0;
		mPLAY->mWorldInfo.mTribeVoteState[1] = 0;
		mPLAY->mWorldInfo.mTribeVoteState[2] = 0;
		mPLAY->mWorldInfo.mTribeVoteState[3] = 0;
		return;
	case 57:
		CopyMemory(&v627, tData, 4);
		CopyMemory(&v688, &tData[4], 4);
		CopyMemory(tAvatarName, &tData[8], MAX_AVATAR_NAME_LENGTH);
		CopyMemory(&v696, &tData[21], 4);
		CopyMemory(&v697, &tData[25], 4);
		strcpy(tString02, aEmptyChar);
		switch (v627)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			sprintf(tString01, "[%s]", mMESSAGE->Return(75 + v627));
			break;
		}
		strcat(tString02, tString01);
		sprintf(tString01, " [%s]%s", tAvatarName, mMESSAGE->Return(766));
		strcat(tString02, tString01);
		bprintf(tString02);
		strcpy(mPLAY->mTribeInfo.mTribeVoteName[v627][v688], tAvatarName);
		mPLAY->mTribeInfo.mTribeVoteLevel[v627][v688] = v696;
		mPLAY->mTribeInfo.mTribeVoteKillOtherTribe[v627][v688] = v697;
		mPLAY->mTribeInfo.mTribeVotePoint[v627][v688] = 0;
		return;
	case 58:
		CopyMemory(&v627, tData, 4);
		CopyMemory(&v688, &tData[4], 4);
		strcpy(tString02, aEmptyChar);
		switch (v627)
		{
		case 0:
			sprintf(tString01, "[%s]", mMESSAGE->Return(75 + v627));
			break;
		}
		strcat(tString02, tString01);
		sprintf(tString01, " [%s]%s", mPLAY->mTribeInfo.mTribeVoteName[v627][v688], mMESSAGE->Return(767));
		strcat(tString02, tString01);
		bprintf(tString02);
		strcpy(mPLAY->mTribeInfo.mTribeVoteName[v627][v688], aEmptyChar);
		mPLAY->mTribeInfo.mTribeVoteLevel[v627][v688] = 0;
		mPLAY->mTribeInfo.mTribeVoteKillOtherTribe[v627][v688] = 0;
		mPLAY->mTribeInfo.mTribeVotePoint[v627][v688] = 0;
		return;
	case 59:
		CopyMemory(&v627, tData, 4);
		CopyMemory(&v688, &tData[4], 4);
		CopyMemory(&v683, &tData[8], 4);
		mPLAY->mTribeInfo.mTribeVotePoint[v627][v688] += v683;
		return;
	case 60:
		CopyMemory(&tTribe, tData, 4);
		CopyMemory(&v684, &tData[4], 4);
		CopyMemory(tAvatarName, &tData[8], MAX_AVATAR_NAME_LENGTH);
		strcpy(tString02, aEmptyChar);
		switch (tTribe)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			sprintf(tString01, "[%s]", mMESSAGE->Return(75 + tTribe));
			break;
		}
		strcat(tString02, tString01);
		sprintf(tString01, " [%s]%s", tAvatarName, mMESSAGE->Return(773));
		strcat(tString02, tString01);
		bprintf(tString02);
		strcpy(mPLAY->mTribeInfo.mTribeSubMaster[tTribe][v684], tAvatarName);
		return;
	case 61:
		CopyMemory(&tTribe, tData, 4);
		CopyMemory(&v684, &tData[4], 4);
		CopyMemory(tAvatarName, &tData[8], MAX_AVATAR_NAME_LENGTH);
		strcpy(tString02, aEmptyChar);
		switch (tTribe)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			sprintf(tString01, "[%s]", mMESSAGE->Return(75 + tTribe));
			break;
		}
		strcat(tString02, tString01);
		sprintf(tString01, " [%s]%s", tAvatarName, mMESSAGE->Return(774));
		strcat(tString02, tString01);
		bprintf(tString02);
		strcpy(mPLAY->mTribeInfo.mTribeSubMaster[tTribe][v684], aEmptyChar);
		return;
	case 62:
		CopyMemory(&tTribe, tData, 4);
		CopyMemory(&v685, &tData[4], 4);
		if (mMYINFO->mUseAvatar.aTribe == tTribe)
		{
			sprintf(tString02, "%s(%d)", mMESSAGE->Return(812), v685);
			bprintf(tString02);
		}
		return;
	case 63:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		CopyMemory(&v636, &tData[8], 4);
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (mZONEMAININFO->CheckZone175TypeZoneNumber(hIndex) && mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] <= 0)
		{
			sprintf(tString02, "%s [%d]%s", mZONENAME->Return(hIndex), v636, mMESSAGE->Return(231));
			mBOARDUI->Set(5, 1, tString02, aEmptyChar);
			bprintf(tString02);
		}
		return;
	case 64:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 1;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (mZONEMAININFO->CheckZone175TypeZoneNumber(hIndex))
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(232));
			mBOARDUI->Set(5, 2, tString02, aEmptyChar);
			bprintf(tString02);
		}
		return;
	case 65:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 2;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (mZONEMAININFO->CheckZone175TypeZoneNumber(hIndex))
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(233));
			mBOARDUI->Set(5, 3, tString02, aEmptyChar);
			bprintf(tString02);
		}
		return;
	case 66:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 3;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			GSOUND::Play(&mGDATA->mSOUND_05[323], 0, 100, 1);
			mMYINFO->mCheckZone175TypeGateEffect1[0] = 1;
			mMYINFO->mCheckZone175TypeGateEffect1[1] = 1;
		}
		return;
	case 67:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 4;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			GSOUND::Play(&mGDATA->mSOUND_05[323], 0, 100, 1);
			mMYINFO->mCheckZone175TypeGateEffect2[0] = 1;
			mMYINFO->mCheckZone175TypeGateEffect2[1] = 1;
		}
		return;
	case 68:
		mAttack175BossDmg = 0;
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 5;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
			GSOUND::Play(&mGDATA->mSOUND_05[329], 0, 100, 1);
		return;
	case 69:
	case 76:
	case 83:
	case 90:
	case 97:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 23;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		mZONEMAININFO->CheckZone175TypeZoneNumber(hIndex);
		return;
	case 70:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 23;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(235));
			mBASICUI->Insert1(tString02, 1u);
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 71:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 6;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
			GSOUND::Play(&mGDATA->mSOUND_05[328], 0, 100, 1);
		return;
	case 72:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 23;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(237));
			mBASICUI->Insert1(tString02, 1u);
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 73:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 7;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			GSOUND::Play(&mGDATA->mSOUND_05[324], 0, 100, 1);
			mMYINFO->mCheckZone175TypeGateEffect1[2] = 1;
			mMYINFO->mCheckZone175TypeGateEffect1[3] = 1;
		}
		return;
	case 74:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 8;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			GSOUND::Play(&mGDATA->mSOUND_05[324], 0, 100, 1);
			mMYINFO->mCheckZone175TypeGateEffect2[2] = 1;
			mMYINFO->mCheckZone175TypeGateEffect2[3] = 1;
		}
		return;
	case 75:
		mAttack175BossDmg = 0;
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 9;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
			GSOUND::Play(&mGDATA->mSOUND_05[330], 0, 100, 1);
		return;
	case 77:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 23;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(235));
			mBASICUI->Insert1(tString02, 1u);
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 78:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 10;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
			GSOUND::Play(&mGDATA->mSOUND_05[328], 0, 100, 1);
		return;
	case 79:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 23;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(237));
			mBASICUI->Insert1(tString02, 1u);
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 80:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 11;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			GSOUND::Play(&mGDATA->mSOUND_05[325], 0, 100, 1);
			mMYINFO->mCheckZone175TypeGateEffect1[4] = 1;
			mMYINFO->mCheckZone175TypeGateEffect1[5] = 1;
		}
		return;
	case 81:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 12;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			GSOUND::Play(&mGDATA->mSOUND_05[325], 0, 100, 1);
			mMYINFO->mCheckZone175TypeGateEffect2[4] = 1;
			mMYINFO->mCheckZone175TypeGateEffect2[5] = 1;
		}
		return;
	case 82:
		mAttack175BossDmg = 0;
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 13;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
			GSOUND::Play(&mGDATA->mSOUND_05[331], 0, 100, 1);
		return;
	case 84:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 23;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(235));
			mBASICUI->Insert1(tString02, 1u);
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 85:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 14;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
			GSOUND::Play(&mGDATA->mSOUND_05[328], 0, 100, 1);
		return;
	case 86:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 23;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(237));
			mBASICUI->Insert1(tString02, 1u);
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 87:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 15;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			GSOUND::Play(&mGDATA->mSOUND_05[326], 0, 100, 1);
			mMYINFO->mCheckZone175TypeGateEffect1[6] = 1;
			mMYINFO->mCheckZone175TypeGateEffect1[7] = 1;
		}
		return;
	case 88:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 16;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			GSOUND::Play(&mGDATA->mSOUND_05[326], 0, 100, 1);
			mMYINFO->mCheckZone175TypeGateEffect2[6] = 1;
			mMYINFO->mCheckZone175TypeGateEffect2[7] = 1;
		}
		return;
	case 89:
		mAttack175BossDmg = 0;
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 17;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
			GSOUND::Play(&mGDATA->mSOUND_05[332], 0, 100, 1);
		return;
	case 91:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 23;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(235));
			mBASICUI->Insert1(tString02, 1u);
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 92:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 18;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
			GSOUND::Play(&mGDATA->mSOUND_05[328], 0, 100, 1);
		return;
	case 93:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 23;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(237));
			mBASICUI->Insert1(tString02, 1u);
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 94:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 19;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			GSOUND::Play(&mGDATA->mSOUND_05[327], 0, 100, 1);
			mMYINFO->mCheckZone175TypeGateEffect1[8] = 1;
			mMYINFO->mCheckZone175TypeGateEffect1[9] = 1;
		}
		return;
	case 95:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 20;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			GSOUND::Play(&mGDATA->mSOUND_05[327], 0, 100, 1);
			mMYINFO->mCheckZone175TypeGateEffect2[8] = 1;
			mMYINFO->mCheckZone175TypeGateEffect2[9] = 1;
		}
		return;
	case 96:
		mAttack175BossDmg = 0;
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 21;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
			GSOUND::Play(&mGDATA->mSOUND_05[333], 0, 100, 1);
		return;
	case 98:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 23;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(235));
			mBASICUI->Insert1(tString02, 1u);
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 99:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 22;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
			GSOUND::Play(&mGDATA->mSOUND_05[328], 0, 100, 1);

		if (hIndex)
		{
			sprintf(tString02, mMESSAGE->Return(2199), mMESSAGE->Return(1672 + hTribe), mZONENAME->Return(hIndex));
			mBOARDUI->Set(5, 1, tString02, aEmptyChar);
			bprintf(tString02);
		}

		return;
	case 100:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 23;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(237));
			mBASICUI->Insert1(tString02, 1u);
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 101:
		CopyMemory(tAvatarName, tData, MAX_AVATAR_NAME_LENGTH);
		CopyMemory(tGuildName, &tData[13], MAX_GUILD_NAME_LENGTH);
		sprintf(tString02, "[%s]%s [%s]%s", tAvatarName, mMESSAGE->Return(395), tGuildName, mMESSAGE->Return(396));
		bprintf(tString02);
		return;
	case 102:
		CopyMemory(tAvatarName, tData, MAX_AVATAR_NAME_LENGTH);
		CopyMemory(tGuildName, &tData[MAX_AVATAR_NAME_LENGTH], MAX_GUILD_NAME_LENGTH);
		CopyMemory(&v658, &tData[26], 4);
		CopyMemory(&v639, &tData[30], 4);
		if (IsMatchString(mMYINFO->mUseAvatar.aName, tAvatarName))
		{
			strcpy(mMYINFO->mUseAvatar.aGuildName, tGuildName);
			mMYINFO->mUseAvatar.aGuildRole = 2;
			strcpy(mMYINFO->mUseAvatar.aCallName, aEmptyChar);
			strcpy(mPLAY->mAVATAR_OBJECT[0].mDATA.aGuildName, tGuildName);
			mPLAY->mAVATAR_OBJECT[0].mDATA.aGuildRole = 2;
			strcpy(mPLAY->mAVATAR_OBJECT[0].mDATA.aCallName, aEmptyChar);
			mPLAY->mAVATAR_OBJECT[0].mDATA.aBufSort = v658;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aBufEffectTimeState = v639;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
		}
		sprintf(tString02, "[%s]%s [%s]%s", tAvatarName, mMESSAGE->Return(395), tGuildName, mMESSAGE->Return(415));
		bprintf(tString02);
		return;
	case 103:
		CopyMemory(tAvatarName, tData, MAX_AVATAR_NAME_LENGTH);
		CopyMemory(tGuildName, &tData[13], MAX_GUILD_NAME_LENGTH);
		sprintf(tString02, "[%s]%s [%s]%s", tAvatarName, mMESSAGE->Return(395), tGuildName, mMESSAGE->Return(482));
		bprintf(tString02);
		return;
	case 104:
		CopyMemory(tGuildName, tData, MAX_GUILD_NAME_LENGTH);
		sprintf(tString02, "[%s]%s", tGuildName, mMESSAGE->Return(563));
		bprintf(tString02);
		return;
	case 105:
		CopyMemory(tGuildName, tData, MAX_GUILD_NAME_LENGTH);
		sprintf(tString02, "[%s]%s", tGuildName, mMESSAGE->Return(480));
		bprintf(tString02);
		return;
	case 106:
		CopyMemory(tGuildName, tData, MAX_GUILD_NAME_LENGTH);
		sprintf(tString02, "[%s]%s", tGuildName, mMESSAGE->Return(564));
		bprintf(tString02);
		return;
	case 107:
		CopyMemory(tAvatarName, tData, MAX_AVATAR_NAME_LENGTH);
		CopyMemory(tGuildName, &tData[13], MAX_GUILD_NAME_LENGTH);
		if (!strcmp(mMYINFO->mUseAvatar.aName, tAvatarName))
		{
			strcpy(mMYINFO->mUseAvatar.aGuildName, aEmptyChar);
			mMYINFO->mUseAvatar.aGuildRole = 0;
			strcpy(mMYINFO->mUseAvatar.aCallName, aEmptyChar);
			strcpy(mPLAY->mAVATAR_OBJECT[0].mDATA.aGuildName, aEmptyChar);
			mPLAY->mAVATAR_OBJECT[0].mDATA.aGuildRole = 0;
			strcpy(mPLAY->mAVATAR_OBJECT[0].mDATA.aCallName, aEmptyChar);
			mPLAY->mAVATAR_OBJECT[0].mDATA.aBufSort = 0;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aBufEffectTimeState = 0;
		}
		sprintf(tString02, "[%s]%s [%s]%s", tAvatarName, mMESSAGE->Return(395), tGuildName, mMESSAGE->Return(481));
		bprintf(tString02);
		return;
	case 108:
		CopyMemory(tAvatarName, tData, MAX_AVATAR_NAME_LENGTH);
		CopyMemory(tGuildName, &tData[MAX_AVATAR_NAME_LENGTH], MAX_GUILD_NAME_LENGTH);
		CopyMemory(&v638, &tData[MAX_AVATAR_NAME_LENGTH + MAX_GUILD_NAME_LENGTH], 4);
		if (!strcmp(mMYINFO->mUseAvatar.aName, tAvatarName))
		{
			mMYINFO->mUseAvatar.aGuildRole = v638;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aGuildRole = v638;
		}
		sprintf(tString02, "[%s]%s [%s]%s", tAvatarName, mMESSAGE->Return(395), tGuildName, v638 == 1 ? mMESSAGE->Return(554) : mMESSAGE->Return(555));
		bprintf(tString02);
		return;
	case 109:
		CopyMemory(tAvatarName, tData, MAX_AVATAR_NAME_LENGTH);
		CopyMemory(tGuildName, &tData[MAX_AVATAR_NAME_LENGTH], MAX_GUILD_NAME_LENGTH);
		CopyMemory(tCallName, &tData[MAX_AVATAR_NAME_LENGTH + MAX_GUILD_NAME_LENGTH], 5);
		if (!strcmp(mMYINFO->mUseAvatar.aName, tAvatarName))
		{
			strcpy(mMYINFO->mUseAvatar.aCallName, tCallName);
			strcpy(mPLAY->mAVATAR_OBJECT[0].mDATA.aCallName, tCallName);
		}
		sprintf(tString02, "[%s]%s [%s]%s", tAvatarName, mMESSAGE->Return(395), tGuildName, strcmp(tCallName, aEmptyChar) == 0 ? mMESSAGE->Return(562) : mMESSAGE->Return(561));
		bprintf(tString02);
		return;
	case 110:
		CopyMemory(&hTribe, tData, 4);
		CopyMemory(&tTypeIndex, &tData[4], 4);
		mPLAY->mWorldInfo.mZone175TypeState[hTribe][tTypeIndex] = 0;
		hIndex = mZONEMAININFO->ReturnZone175TypeZoneNumber(hTribe, tTypeIndex);
		mZONEMAININFO->CheckZone175TypeZoneNumber(hIndex);
		return;
	case 111:
		CopyMemory(&tTribe, tData, 4);
		CopyMemory(tAvatarName, &tData[4], MAX_AVATAR_NAME_LENGTH);
		switch (tTribe)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			sprintf(tString01, "[%s]", mMESSAGE->Return(1672 + tTribe));
			break;
		}
		sprintf(tString02, "%s %s %s", tString01, tAvatarName, mMESSAGE->Return(1671));
		mBOARDUI->Set(0, 0, tString02, aEmptyChar);
		bprintf(tString02);
		return;
#ifdef USE_GUILD_BUFF
	case 112:
		CopyMemory(tGuildName, tData, MAX_GUILD_NAME_LENGTH);
		CopyMemory(&v614, &tData[MAX_GUILD_NAME_LENGTH], 4);
		mPLAY->mAVATAR_OBJECT[0].mDATA.aBufSort = v614;
		mBASICUI->Insert1(1719 + v614);
		return;
	case 113:
		CopyMemory(tGuildName, &tData[0], MAX_GUILD_NAME_LENGTH);
		CopyMemory(&v613, &tData[MAX_GUILD_NAME_LENGTH], 4);
		if (IsMatchString(mMYINFO->mUseAvatar.aGuildName, tGuildName))
		{
			mPLAY->mAVATAR_OBJECT[0].mDATA.aBufEffectTimeState = 1;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aBufSort = v613;
		}
		return;
	case 1133:
		CopyMemory(tAvatarName, &tData[0], MAX_AVATAR_NAME_LENGTH);
		CopyMemory(tGuildName, &tData[MAX_AVATAR_NAME_LENGTH], MAX_GUILD_NAME_LENGTH);
		CopyMemory(&v613, &tData[MAX_AVATAR_NAME_LENGTH + MAX_GUILD_NAME_LENGTH], 4);
		CopyMemory(&v614, &tData[MAX_AVATAR_NAME_LENGTH + MAX_GUILD_NAME_LENGTH + 4], 4);
		if (IsMatchString(mMYINFO->mUseAvatar.aGuildName, tGuildName))
		{
			mPLAY->mAVATAR_OBJECT[0].mDATA.aBufSort = v613;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aBufEffectTimeState = v614;

			if (r->tSort == 1133)
			{
				sprintf(tString01, "%s : had supported the guild by using the Guild Scroll.", tAvatarName);
				mBASICUI->Insert1(tString01);
			}
		}
		return;
	case 1234:
		CopyMemory(mPLAY->mWorldInfo.mTribePoint, tData, 16);
		mBOARDUI->Set(0, 0, "Clan Point has been updated!!!", aEmptyChar);
		return;
#endif
	case 114:
		CopyMemory(tAvatarName, tData, MAX_AVATAR_NAME_LENGTH);
		CopyMemory(tGuildName, &tData[MAX_AVATAR_NAME_LENGTH], MAX_GUILD_NAME_LENGTH);
		CopyMemory(tGuildName2, &tData[MAX_AVATAR_NAME_LENGTH + MAX_GUILD_NAME_LENGTH], MAX_GUILD_NAME_LENGTH);
		CopyMemory(&v634, &tData[39], 4);
		if (IsMatchString(mMYINFO->mUseAvatar.aName, tAvatarName))
		{
			mMYINFO->mUseAvatar.aGuildRole = 0;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aGuildRole = 0;
			strcpy(mMYINFO->mUseAvatar.aCallName, aEmptyChar);
			strcpy(mPLAY->mAVATAR_OBJECT[0].mDATA.aCallName, aEmptyChar);
			mMYINFO->mUseAvatar.aGuildMoneyTime = v634;
		}
		if (IsMatchString(mMYINFO->mUseAvatar.aName, tGuildName2))
		{
			mMYINFO->mUseAvatar.aGuildRole = 2;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aGuildRole = 2;
		}
		return;
	case 115:
		CopyMemory(&tTribe, tData, 4);
		CopyMemory(tAvatarName, &tData[4], MAX_AVATAR_NAME_LENGTH);
		switch (tTribe)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			sprintf(tString01, "[%s]", mMESSAGE->Return(1672 + tTribe));
			break;
		}
		sprintf(tString02, "%s %s %s", tString01, tAvatarName, mMESSAGE->Return(2322));
		mBOARDUI->Set(0, 0, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 201:
	{
		int level = mMYINFO->mUseAvatar.aLevel1 + mMYINFO->mUseAvatar.aLevel2;
		if (level >= mZONEMAININFO->ReturnMinZoneLevelInfo(194) && level <= mZONEMAININFO->ReturnMaxZoneLevelInfo(194))
		{
			CopyMemory(&v636, tData, 4);
			GSOUND::Play(&mGDATA->mSOUND_05[334], 0, 100, 1);
			sprintf(tString02, "%s [%d]%s", mZONENAME->Return(194), v636, mMESSAGE->Return(231));
			mBASICUI->Insert1(tString02, 1u);
		}
	}
	return;
	case 202:
		mPLAY->mWorldInfo.mZone194TypeState = 1;
		{
			int level = mMYINFO->mUseAvatar.aLevel1 + mMYINFO->mUseAvatar.aLevel2;
			if (level >= mZONEMAININFO->ReturnMinZoneLevelInfo(194) && level <= mZONEMAININFO->ReturnMaxZoneLevelInfo(194))
			{
				GSOUND::Play(&mGDATA->mSOUND_05[335], 0, 100, 1);
				sprintf(tString02, "%s %s", mZONENAME->Return(194), mMESSAGE->Return(232));
				mBASICUI->Insert1(tString02, 1u);
			}
		}
		return;
	case 203:
		mPLAY->mWorldInfo.mZone194TypeState = 2;
		{
			int level = mMYINFO->mUseAvatar.aLevel1 + mMYINFO->mUseAvatar.aLevel2;
			if (level >= mZONEMAININFO->ReturnMinZoneLevelInfo(194) && level <= mZONEMAININFO->ReturnMaxZoneLevelInfo(194))
			{
				GSOUND::Play(&mGDATA->mSOUND_05[336], 0, 100, 1);
				sprintf(tString02, "%s %s", mZONENAME->Return(194), mMESSAGE->Return(233));
				mBASICUI->Insert1(tString02, 1u);
			}
		}
		return;
	case 204:
		mPLAY->mWorldInfo.mZone194TypeState = 3;
		hIndex = 194;
		CopyMemory(&v666, tData, 4);
		if (mMYINFO->mPresentZoneNumber == 194)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(234));
			mBASICUI->Insert1(tString02, 1u);
			GSOUND::Play(&mGDATA->mSOUND_05[338], 0, 100, 1);
			mMYINFO->mCheckZone194BattleOpenGateEffect = 1;
			mMYINFO->mZone194BattleOpenGateEffectFrame = 0.0f;
			mMYINFO->mZone194BattleRemainTime = v666 / 2;// 600;
			sprintf(tString02, "%s [%d]%s", mZONENAME->Return(hIndex), mMYINFO->mZone194BattleRemainTime, mMESSAGE->Return(843));
			mBASICUI->Insert1(tString02, 1u);
			mMYINFO->mZone194BattleInfo[0] = 0;
			mMYINFO->mZone194BattleInfo[1] = 0;
			mMYINFO->mZone194BattleInfo[2] = 0;
			mMYINFO->mZone194BattleInfo[3] = 0;
#ifdef LNW33
			mWebUI.callJSFormat("setUITimer(%d)", mMYINFO->mZone194BattleRemainTime);
#endif
		}
		return;
	case 205:
		mPLAY->mWorldInfo.mZone194TypeState = 5;
		hIndex = 194;
		return;
	case 206:
		CopyMemory(&tTribe, tData, 4);
		mPLAY->mWorldInfo.mZone194TypeState = 4;
		hIndex = 194;
		GSOUND::Play(&mGDATA->mSOUND_05[339], 0, 100, 1);
		if (tTribe == -1)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(845));
		}
		else
		{
			tAllianceTribe1 = mPLAY->ReturnAllianceTribe(tTribe);
			if (tAllianceTribe1 == -1)
			{
				sprintf(tString02, "%s [%s] %s", mZONENAME->Return(hIndex), mPLAY->ReturnTribeName(tTribe), mMESSAGE->Return(236));
			}
			else
			{
				sprintf(tString02, "%s [%s],[%s] %s", mZONENAME->Return(hIndex), mPLAY->ReturnTribeName(tTribe), mPLAY->ReturnTribeName(tAllianceTribe1), mMESSAGE->Return(236));
			}
		}
		mBASICUI->Insert1(tString02, 1u);
		if (hIndex == mMYINFO->mPresentZoneNumber && mMYINFO->mUseAvatar.aTribe != tTribe && mMYINFO->mUseAvatar.aTribe != tAllianceTribe1 && mMYINFO->mUseAvatar.aVisibleState)
			mPLAY->ReturnToBonSungFromZone194();
		return;
	case 207:
		mPLAY->mWorldInfo.mZone194TypeState = 5;
		hIndex = 194;
		if (mMYINFO->mPresentZoneNumber == 194)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(237));
			mBASICUI->Insert1(tString02, 1u);
			//if (mMYINFO->mUseAvatar.aVisibleState)
			mPLAY->ReturnToBonSungFromZone194();
		}
		return;
	case 208:
		mPLAY->mWorldInfo.mZone194TypeState = 0;
		hIndex = 194;
		return;
	case 3001:
		for (i = 0; i < MAX_TRIBE_NUM; i++)
		{
			mPLAY->mWorldInfo.mTribeGeneralExperienceUpRatioInfo[i] = 0.0f;
			mPLAY->mWorldInfo.mTribeItemDropUpRatioInfo[i] = 0.0f;
			mPLAY->mWorldInfo.mTribeItemDropUpRatioForMyoungInfo[i] = 0.0f;
			mPLAY->mWorldInfo.mTribeKillOtherTribeAddValueInfo[i] = 0;
		}
		return;

	case 301:
		CopyMemory(&v666, tData, 4);
		CopyMemory(&mIndex, &tData[4], 4);
		switch (v666)
		{
		case 21:
		case 22:
		case 23:
		case 24:
			mPLAY->mWorldInfo.mTribeGeneralExperienceUpRatioInfo[v666 - 21] = mIndex * 0.1f;
			break;
		case 31:
		case 32:
		case 33:
		case 34:
			mPLAY->mWorldInfo.mTribeItemDropUpRatioInfo[v666 - 31] = mIndex * 0.1f;
			break;
		case 41:
		case 42:
		case 43:
		case 44:
			mPLAY->mWorldInfo.mTribeItemDropUpRatioForMyoungInfo[v666 - 41] = mIndex * 0.1f;
			break;
		case 51:
		case 52:
		case 53:
		case 54:
			mPLAY->mWorldInfo.mTribeKillOtherTribeAddValueInfo[v666 - 51] = mIndex;
			break;
		}
		return;
	case 302:
		CopyMemory(&tTribe, tData, 4);
		CopyMemory(&v642, &tData[4], 4);
		mPLAY->mWorldInfo.mTribeMasterCallAbility[tTribe] = v642;
		strcpy(tString02, aEmptyChar);
		switch (tTribe)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			sprintf(tString01, "[%s]", mMESSAGE->Return(75 + tTribe));
			break;
		}
		strcat(tString02, tString01);
		switch (v642)
		{
		case 0:
			sprintf(tString01, "%s", mMESSAGE->Return(934));
			break;
		case 1:
			sprintf(tString01, "%s", mMESSAGE->Return(930));
			break;
		case 2:
			sprintf(tString01, "%s", mMESSAGE->Return(931));
			break;
		case 3:
			sprintf(tString01, "%s", mMESSAGE->Return(932));
			break;
		case 4:
			sprintf(tString01, "%s", mMESSAGE->Return(933));
			break;
		}
		strcat(tString02, tString01);
		bprintf(tString02);
		return;
	case 401:
		sprintf(tString02, "%s", mMESSAGE->Return(1139));
		mBOARDUI->Set(2, 2, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 402:
		CopyMemory(&tIndex, tData, 4);
		CopyMemory(&v636, &tData[4], 4);
		hIndex = mZONEMAININFO->Return267TypeZoneNumber(tIndex);
		if (mZONEMAININFO->Check267TypeZoneNumber(hIndex))
		{
			GSOUND::Play(&mGDATA->mSOUND_05[226], 0, 100, 1);
			sprintf(tString02, "%s [%d]%s", mZONENAME->Return(hIndex), v636, mMESSAGE->Return(231));
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 403:
		CopyMemory(&tIndex, tData, 4);
		mPLAY->mWorldInfo.mZone267TypeState[tIndex] = 1;
		hIndex = mZONEMAININFO->Return267TypeZoneNumber(tIndex);
		if (mZONEMAININFO->Check267TypeZoneNumber(hIndex))
		{
			GSOUND::Play(&mGDATA->mSOUND_05[259], 0, 100, 1);
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(232));
			mBASICUI->Insert1(tString02, 1u);
			if (mGAMEOPTION->mWarAccept == 1)
			{
				mMYINFO->mLevelBattleZoneNumberForMove = hIndex;
				sprintf(tString02, "%s%s", mZONENAME->Return(hIndex), mMESSAGE->Return(242));
				mCBOXUI->Set(4, tString02, aEmptyChar);
			}
		}
		return;
	case 404:
		CopyMemory(&tIndex, tData, 4);
		mPLAY->mWorldInfo.mZone267TypeState[tIndex] = 2;
		hIndex = mZONEMAININFO->Return267TypeZoneNumber(tIndex);
		if (mZONEMAININFO->Check267TypeZoneNumber(hIndex))
		{
			GSOUND::Play(&mGDATA->mSOUND_05[259], 0, 100, 1);
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(233));
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 405:
		CopyMemory(&tIndex, tData, 4);
		CopyMemory(&v636, &tData[4], 4);
		mPLAY->mWorldInfo.mZone267TypeState[tIndex] = 3;
		hIndex = mZONEMAININFO->Return267TypeZoneNumber(tIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			GSOUND::Play(&mGDATA->mSOUND_05[227], 0, 100, 1);
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(234));
			mBASICUI->Insert1(tString02, 1u);
			mMYINFO->mCheck267TypeOpenGateEffect = 1;
			mMYINFO->m267TypeOpenGateEffectFrame = 0.0f;
			mMYINFO->m267TypeRemainTime = v636 / 2;
			sprintf(tString02, "[%d]%s", mMYINFO->m267TypeRemainTime, mMESSAGE->Return(843));
			mBASICUI->Insert1(tString02, 1u);
			mMYINFO->mCheck267TypeInfo = 1;
			mMYINFO->m267TypeInfo[0] = 0;
			mMYINFO->m267TypeInfo[1] = 0;
			mMYINFO->m267TypeInfo[2] = 0;
			mMYINFO->m267TypeInfo[3] = 0;
#ifdef LNW33
			mWebUI.callJSFormat("setUITimer(%d)", mMYINFO->m267TypeRemainTime);
#endif
		}
		return;
	case 406:
		CopyMemory(&tIndex, tData, 4);
		mPLAY->mWorldInfo.mZone267TypeState[tIndex] = 5;
		hIndex = mZONEMAININFO->Return267TypeZoneNumber(tIndex);
		mZONEMAININFO->Check267TypeZoneNumber(hIndex);
		return;
	case 407:
		CopyMemory(&tIndex, tData, 4);
		mPLAY->mWorldInfo.mZone267TypeState[tIndex] = 5;
		hIndex = mZONEMAININFO->Return267TypeZoneNumber(tIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(860));
			mBASICUI->Insert1(tString02, 1u);
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 408:
		CopyMemory(&tIndex, tData, 4);
		CopyMemory(&tTribe, &tData[4], 4);
		mPLAY->mWorldInfo.mZone267TypeState[tIndex] = 4;
		hIndex = mZONEMAININFO->Return267TypeZoneNumber(tIndex);
		if (mZONEMAININFO->Check267TypeZoneNumber(hIndex))
		{
			GSOUND::Play(&mGDATA->mSOUND_05[228], 0, 100, 1);
			tAllianceTribe1 = mPLAY->ReturnAllianceTribe(tTribe);
			if (tAllianceTribe1 == -1)
			{
				sprintf(tString02, "%s [%s] %s", mZONENAME->Return(hIndex), mPLAY->ReturnTribeName(tTribe), mMESSAGE->Return(236));
			}
			else
			{
				sprintf(tString02, "%s [%s],[%s] %s", mZONENAME->Return(hIndex), mPLAY->ReturnTribeName(tTribe), mPLAY->ReturnTribeName(tAllianceTribe1), mMESSAGE->Return(236));
			}
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 409:
		CopyMemory(&tIndex, tData, 4);
		mPLAY->mWorldInfo.mZone267TypeState[tIndex] = 5;
		hIndex = mZONEMAININFO->Return267TypeZoneNumber(tIndex);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(237));
			mBASICUI->Insert1(tString02, 1u);
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 410:
		CopyMemory(&tIndex, tData, 4);
		mPLAY->mWorldInfo.mZone267TypeState[tIndex] = 0;
		hIndex = mZONEMAININFO->Return267TypeZoneNumber(tIndex);
		mZONEMAININFO->Check267TypeZoneNumber(hIndex);
		return;
	case 411:
		CopyMemory(&tZoneNumber, tData, 4);
		CopyMemory(&v636, &tData[4], 4);
		CopyMemory(tAvatarName, &tData[8], MAX_AVATAR_NAME_LENGTH);
		mPLAY->mWorldInfo.mZone241TypeState[tZoneNumber] = 1;
		GSOUND::Play(&mGDATA->mSOUND_05[362], 0, 100, 1);
		hIndex = mZONEMAININFO->Return241TypeZoneNumber(tZoneNumber);
		sprintf(tString02, "%s [%s] %s", mZONENAME->Return(hIndex), tAvatarName, mMESSAGE->Return(1244));
		mBASICUI->Insert1(tString02, 1u);
		return;
	case 412:
	case 413:
		CopyMemory(&tZoneNumber, tData, 4);
		CopyMemory(tAvatarName, &tData[4], 13);
		mPLAY->mWorldInfo.mZone241TypeState[tZoneNumber] = 2;
		GSOUND::Play(&mGDATA->mSOUND_05[364], 0, 100, 1);
		hIndex = mZONEMAININFO->Return241TypeZoneNumber(tZoneNumber);
		sprintf(tString02, "%s [%s] %s", mZONENAME->Return(hIndex), tAvatarName, mMESSAGE->Return(1245));
		mBASICUI->Insert1(tString02, 1u);
		return;
	case 414:
		CopyMemory(&tZoneNumber, tData, 4);
		CopyMemory(tAvatarName, &tData[4], 13);
		mPLAY->mWorldInfo.mZone241TypeState[tZoneNumber] = 2;
		GSOUND::Play(&mGDATA->mSOUND_05[363], 0, 100, 1);
		hIndex = mZONEMAININFO->Return241TypeZoneNumber(tZoneNumber);
		sprintf(tString02, "%s [%s] %s", mZONENAME->Return(hIndex), tAvatarName, mMESSAGE->Return(1246));
		mBASICUI->Insert1(tString02, 1u);
		return;
	case 415:
		CopyMemory(&tZoneNumber, tData, 4);
		mPLAY->mWorldInfo.mZone241TypeState[tZoneNumber] = 0;
		hIndex = mZONEMAININFO->Return241TypeZoneNumber(tZoneNumber);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(237));
			mBASICUI->Insert1(tString02, 1u);
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 416:
		CopyMemory(&v689, tData, 4);
		mPLAY->mWorldInfo.mZone270TypeState[v689] = 1;
		return;
	case 417:
		CopyMemory(&v689, tData, 4);
		mPLAY->mWorldInfo.mZone270TypeState[v689] = 0;
		return;
	case 418:
		CopyMemory(&v636, tData, 4);
		if (v636 <= 0)
		{
			GSOUND::Play(&mGDATA->mSOUND_05[373], 0, 100, 1);
			sprintf(tString02, "%s", mMESSAGE->Return(1403));
		}
		else
		{
			GSOUND::Play(&mGDATA->mSOUND_05[372], 0, 100, 1);
			sprintf(tString02, "[%d]%s", v636, mMESSAGE->Return(1402));
		}
		mBASICUI->Insert1(tString02, 1u);
		return;
	case 419:
		CopyMemory(&tTribe, tData, 4);
		CopyMemory(tAvatarName, &tData[4], 13);
		strcpy(tString02, aEmptyChar);
		switch (tTribe)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			sprintf(tString01, "[%s]", mMESSAGE->Return(75 + tTribe));
			break;
		}
		strcat(tString02, tString01);
		sprintf(tString01, " [%s] %s", tAvatarName, mMESSAGE->Return(1444));
		strcat(tString02, tString01);
		bprintf(tString02);
		return;
	case 420:
		CopyMemory(&v636, tData, 4);
		sprintf(tString02, "[%d] %s", v636, mMESSAGE->Return(1475));
		mBOARDUI->Set(3, 1, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 421:
		mPLAY->mWorldInfo.mGuildBattle = 1;
		sprintf(tString02, "%s", mMESSAGE->Return(1476));
		mBOARDUI->Set(3, 2, tString02, aEmptyChar);
		bprintf(tString02);
		if (mMYINFO->mPresentZoneNumber == 291)
		{
			GSOUND::Play(&mGDATA->mSOUND_05[387], 0, 100, 1);
			mMYINFO->mCheckZone291Effect = 1;
			mMYINFO->mZone291EffectFrame = 0.0f;
			mBASICUI->Insert1(1477);
		}
		return;
	case 422:
		mPLAY->mWorldInfo.mGuildBattle = 0;
		strcpy(mPLAY->mWorldInfo.mGuildName1, mPLAY->mWorldInfo.mGuildName2);
		strcpy(mPLAY->mWorldInfo.mGuildName2, aEmptyChar);
		sprintf(tString02, "[%s] %s", mPLAY->mWorldInfo.mGuildName1, mMESSAGE->Return(1478));
		mBOARDUI->Set(3, 4, tString02, aEmptyChar);
		bprintf(tString02);
		if (mMYINFO->mPresentZoneNumber == 291 && strcmp(mPLAY->mWorldInfo.mGuildName1, mMYINFO->mUseAvatar.aGuildName))
			mPLAY->ReturnToBonSung(0);
		return;
	case 423:
		CopyMemory(&v636, tData, 4);
		if (mMYINFO->mPresentZoneNumber == 291)
			goto LABEL_136;
		return;
	case 424:
		mPLAY->mWorldInfo.mGuildBattle = 0;
		strcpy(mPLAY->mWorldInfo.mGuildName2, aEmptyChar);
		sprintf(tString02, "[%s] %s", mPLAY->mWorldInfo.mGuildName1, mMESSAGE->Return(1480));
		mBOARDUI->Set(3, 4, tString02, aEmptyChar);
		bprintf(tString02);
		if (mMYINFO->mPresentZoneNumber == 291 && strcmp(mPLAY->mWorldInfo.mGuildName1, mMYINFO->mUseAvatar.aGuildName))
			mPLAY->ReturnToBonSung(0);
		return;
	case 425:
		CopyMemory(&v636, tData, 4);
		if (!strcmp(mPLAY->mWorldInfo.mGuildName1, mMYINFO->mUseAvatar.aGuildName))
		{
			sprintf(tString02, "[%d]%s", v636, mMESSAGE->Return(1498));
			mBOARDUI->Set(3, 1, tString02, aEmptyChar);
			bprintf(tString02);
		}
		return;
	case 426:
		if (!strcmp(mPLAY->mWorldInfo.mGuildName1, mMYINFO->mUseAvatar.aGuildName))
		{
			sprintf(tString02, "%s", mMESSAGE->Return(1499));
			mBOARDUI->Set(3, 2, tString02, aEmptyChar);
			bprintf(tString02);
			if (mMYINFO->mPresentZoneNumber == 291)
			{
				GSOUND::Play(&mGDATA->mSOUND_05[389], 0, 100, 1);
				mBASICUI->Insert1(1477);
			}
		}
		return;
	case 427:
		if (!strcmp(mPLAY->mWorldInfo.mGuildName1, mMYINFO->mUseAvatar.aGuildName))
		{
			sprintf(tString02, "[%s] %s", mPLAY->mWorldInfo.mGuildName1, mMESSAGE->Return(1500));
			mBOARDUI->Set(3, 4, tString02, aEmptyChar);
			bprintf(tString02);
		}
		return;
	case 428:
		if (!strcmp(mPLAY->mWorldInfo.mGuildName1, mMYINFO->mUseAvatar.aGuildName))
		{
			sprintf(tString02, "[%s] %s", mPLAY->mWorldInfo.mGuildName1, mMESSAGE->Return(1501));
			mBOARDUI->Set(3, 4, tString02, aEmptyChar);
			bprintf(tString02);
		}
		return;
	case 429:
		CopyMemory(&v636, tData, 4);
		if (mMYINFO->mPresentZoneNumber == 291)
		{
		LABEL_136:
			sprintf(tString02, "[%d]%s", v636, mMESSAGE->Return(1479));
			bprintf(tString02);
		}
		return;
	case 500:
		CopyMemory(&v618, tData, 4);
		CopyMemory(&v619, &tData[4], 4);
		CopyMemory(&v620, &tData[8], 4);
		CopyMemory(&v621, &tData[12], 4);
		for (k = 0; k < 4; ++k)
		{
			mPLAY->mWorldInfo.mPossibleAllianceInfo[k][0] = v618;
			mPLAY->mWorldInfo.mPossibleAllianceInfo[k][1] = 1;
		}
		for (k = 0; k < 2; ++k)
		{
			for (l = 0; l < 2; ++l)
			{
				if (mPLAY->mWorldInfo.mAllianceState[k][l] == mMYINFO->mUseAvatar.aTribe)
				{
					if (l)
						v615 = mPLAY->mWorldInfo.mAllianceState[k][0];
					else
						v615 = mPLAY->mWorldInfo.mAllianceState[k][1];
				}
			}
		}
		mPLAY->mWorldInfo.mAllianceState[0][0] = -1;
		mPLAY->mWorldInfo.mAllianceState[0][1] = -1;
		mPLAY->mWorldInfo.mAllianceState[1][0] = -1;
		mPLAY->mWorldInfo.mAllianceState[1][1] = -1;
		strcpy(tString02, aEmptyChar);
		sprintf(tString02, "%s", mMESSAGE->Return(1670));
		mBASICUI->Insert1(1670);
		mBOARDUI->Set(10, 2, tString02, aEmptyChar);
		if (mMYINFO->mPresentZoneNumber == 37)
		{
			mMYINFO->mCheckZone037Effect2 = 1;
			mMYINFO->mZone037EffectFrame2 = 0.0f;
		}
		switch (v615)
		{
		case 0:
			switch (mMYINFO->mPresentZoneNumber)
			{
			case 1:
			case 2:
			case 3:
			case 4:
			case 16:
			case 17:
			case 18:
			case 40:
			case 43:
			case 46:
			case 56:
			case 59:
			case 62:
			case 63:
			case 64:
			case 76:
			case 80:
			case 91:
			case 95:
			case 202:
			case 206:
				goto LABEL_247;
			}
			break;
		case 1:
			switch (mMYINFO->mPresentZoneNumber)
			{
			case 6:
			case 7:
			case 8:
			case 9:
			case 22:
			case 23:
			case 24:
			case 41:
			case 44:
			case 47:
			case 57:
			case 60:
			case 65:
			case 66:
			case 67:
			case 77:
			case 81:
			case 92:
			case 96:
			case 203:
			case 207:
				goto LABEL_247;
			}
			break;
		case 2:
			switch (mMYINFO->mPresentZoneNumber)
			{
			case 11:
			case 12:
			case 13:
			case 14:
			case 28:
			case 29:
			case 30:
			case 42:
			case 45:
			case 48:
			case 58:
			case 61:
			case 68:
			case 69:
			case 70:
			case 78:
			case 83:
			case 93:
			case 97:
			case 204:
			case 208:
				goto LABEL_247;
			}
			break;
		case 3:
			switch (mMYINFO->mPresentZoneNumber)
			{
			case 79:
			case 83:
			case 94:
			case 98:
			case 140:
			case 141:
			case 142:
			case 143:
			case 205:
			case 209:
			LABEL_247:
				mPLAY->ReturnToBonSung(0);
				break;
			}
			break;
		}
		if (mMYINFO->mPresentZoneNumber > 145)
		{
			if (mMYINFO->mPresentZoneNumber != 310)
				return;
		}
		else if (mMYINFO->mPresentZoneNumber < 144 && mMYINFO->mPresentZoneNumber != 39 && mMYINFO->mPresentZoneNumber != 74)
		{
			return;
		}
		mPLAY->ReturnToBonSung(0);
		return;
	case 600:
		CopyMemory(&v690, tData, 4);
		CopyMemory(&v649, &tData[4], 4);
		CopyMemory(&v626, &tData[8], 4);
		CopyMemory(tGuildName3, &tData[12], MAX_GUILD_NAME_LENGTH);
		if (v626 < 100 || v626 > 112)
		{
			if (v626 < 113 || v626 > 145)
			{
				if (v626 >= 146 && v626 <= 157)
					strcpy(mPLAY->mTribeInfo.mHoisundoName3[v690][v649], tGuildName3);
			}
			else
			{
				strcpy(mPLAY->mTribeInfo.mHoisundoName2[v690][v649], tGuildName3);
			}
		}
		else
		{
			strcpy(mPLAY->mTribeInfo.mHoisundoName1[v690][v649], tGuildName3);
		}
		return;
	case 601:
		CopyMemory(&tZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone297TypeState[tZoneIndex] = 0;
		mPLAY->mWorldInfo.mZone297TypeBegin[tZoneIndex] = 1;
		GSOUND::Play(&mGDATA->mSOUND_05[259], 0, 100, 1);
		if (tZoneIndex)
		{
			if (tZoneIndex == 1)
			{
				if (mMYINFO->mUseAvatar.aLevel1 < 113 || mMYINFO->mUseAvatar.aLevel1 > 145 || mMYINFO->mUseAvatar.aLevel2)
					return;
			}
			else if (tZoneIndex != 2 || mMYINFO->mUseAvatar.aLevel2 <= 0)
			{
				return;
			}
		}
		else if (mMYINFO->mUseAvatar.aLevel1 < 100 || mMYINFO->mUseAvatar.aLevel1 > 112)
		{
			return;
		}
		mMYINFO->mHoisundoZoneNumberForMove = tZoneIndex + 297;
		sprintf(tString02, "%s %s", mZONENAME->Return(mMYINFO->mHoisundoZoneNumberForMove), mMESSAGE->Return(232));
		mBASICUI->Insert1(tString02, 1u);
		if (mGAMEOPTION->mWarAccept == 1 && !mZONEMAININFO->CheckPossibleEnterHoisundoName(mMYINFO->mHoisundoZoneNumberForMove))
		{
			sprintf(tString02, "%s", mMESSAGE->Return(1757));
			mCBOXUI->Set(47, tString02, aEmptyChar);
		}
		return;
	case 602:
		CopyMemory(&tZoneIndex, tData, 4);
		CopyMemory(&v667, &tData[4], 4);
		mPLAY->mWorldInfo.mZone297TypeState[tZoneIndex] = 1;
		mPLAY->mWorldInfo.mZone297TypeBegin[tZoneIndex] = 0;
		if (tZoneIndex)
		{
			if (tZoneIndex == 1)
			{
				if (mMYINFO->mUseAvatar.aLevel1 < 113 || mMYINFO->mUseAvatar.aLevel1 > 145 || mMYINFO->mUseAvatar.aLevel2)
					return;
			}
			else if (tZoneIndex != 2 || mMYINFO->mUseAvatar.aLevel2 <= 0)
			{
				return;
			}
		}
		else if (mMYINFO->mUseAvatar.aLevel1 < 100 || mMYINFO->mUseAvatar.aLevel1 > 112)
		{
			return;
		}
		sprintf(tString02, "%s", mMESSAGE->Return(1838));
		mBASICUI->Insert1(tString02, 1u);
		if (mMYINFO->mPresentZoneNumber == tZoneIndex + 297)
		{
			sprintf(tString02, "[%d]%s", v667, mMESSAGE->Return(1839));
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 603:
		CopyMemory(&tZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone297TypeState[tZoneIndex] = 2;
		if (mMYINFO->mPresentZoneNumber == tZoneIndex + 297)
		{
			sprintf(tString02, "%s", mMESSAGE->Return(1764));
			mBASICUI->Insert1(tString02, 1u);
			GSOUND::Play(&mGDATA->mSOUND_05[323], 0, 100, 1);
			mMYINFO->mCheckZone297TypeGateEffect1[0] = 1;
			mMYINFO->mCheckZone297TypeGateEffect1[1] = 1;
			mMYINFO->mCheckZone297TypeGateEffect1[2] = 1;
			mMYINFO->mCheckZone297TypeGateEffect1[3] = 1;
			mMYINFO->mCheck297TypeInfo = 1;
			mMYINFO->mZone297TypeMonsterInfo[0] = 0;
			mMYINFO->mZone297TypeMonsterInfo[1] = 0;
			mMYINFO->mZone297TypeMonsterInfo[2] = 0;
			mMYINFO->mZone297TypeMonsterInfo[3] = 0;
		}
		return;
	case 604:
		CopyMemory(&tZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone297TypeState[tZoneIndex] = 5;
		mPLAY->ClearHoisundoName(tZoneIndex);
		if (mMYINFO->mPresentZoneNumber == tZoneIndex + 297)
		{
			mMYINFO->mCheckZone297TypeGateEffect1[0] = 0;
			mMYINFO->mCheckZone297TypeGateEffect1[1] = 0;
			mMYINFO->mCheckZone297TypeGateEffect1[2] = 0;
			mMYINFO->mCheckZone297TypeGateEffect1[3] = 0;
			mMYINFO->mCheckZone297TypeGateEffect2[0] = 0;
			mMYINFO->mCheckZone297TypeGateEffect2[1] = 0;
			mMYINFO->mCheckZone297TypeGateEffect2[2] = 0;
			mMYINFO->mCheckZone297TypeGateEffect2[3] = 0;
		}
		return;
	case 605:
		CopyMemory(&tZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone297TypeState[tZoneIndex] = 5;
		mPLAY->ClearHoisundoName(tZoneIndex);
		if (mMYINFO->mPresentZoneNumber == tZoneIndex + 297)
		{
			sprintf(tString02, "%s", mMESSAGE->Return(235));
			mBASICUI->Insert1(tString02, 1u);
			mPLAY->ReturnToBonSung(0);
			mMYINFO->mCheckZone297TypeGateEffect1[0] = 0;
			mMYINFO->mCheckZone297TypeGateEffect1[1] = 0;
			mMYINFO->mCheckZone297TypeGateEffect1[2] = 0;
			mMYINFO->mCheckZone297TypeGateEffect1[3] = 0;
			mMYINFO->mCheckZone297TypeGateEffect2[0] = 0;
			mMYINFO->mCheckZone297TypeGateEffect2[1] = 0;
			mMYINFO->mCheckZone297TypeGateEffect2[2] = 0;
			mMYINFO->mCheckZone297TypeGateEffect2[3] = 0;
		}
		return;
	case 606:
		CopyMemory(&tZoneIndex, tData, 4);
		CopyMemory(&v672, &tData[4], 4);
		mPLAY->mWorldInfo.mZone297TypeState[tZoneIndex] = 3;
		if (mMYINFO->mPresentZoneNumber == tZoneIndex + 297)
		{
			switch (v672)
			{
			case 0:
			case 1:
			case 2:
			case 3:
				sprintf(tString02, "%s", mMESSAGE->Return(1758 + v672));
				break;
			}
			mBASICUI->Insert1(tString02, 1u);
			if (mMYINFO->mUseAvatar.aTribe == v672)
				mMYINFO->mCheckZone297TypeGateEffect2[v672] = 1;
			else
				mPLAY->ReturnToBonSung(0);
			mMYINFO->mZone297TypeMonsterInfo[0] = 0;
			mMYINFO->mZone297TypeMonsterInfo[1] = 0;
			mMYINFO->mZone297TypeMonsterInfo[2] = 0;
			mMYINFO->mZone297TypeMonsterInfo[3] = 0;
		}
		return;
	case 607:
		CopyMemory(&tZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone297TypeState[tZoneIndex] = 4;
		if (mMYINFO->mPresentZoneNumber == tZoneIndex + 297)
			mMYINFO->mCheck297TypeInfo = 0;
		return;
	case 608:
		CopyMemory(&tZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone297TypeState[tZoneIndex] = 5;
		mPLAY->ClearHoisundoName(tZoneIndex);
		if (mMYINFO->mPresentZoneNumber == tZoneIndex + 297)
		{
			sprintf(tString02, "%s", mMESSAGE->Return(1844));
			mBASICUI->Insert1(tString02, 1u);
			sprintf(tString02, mMESSAGE->Return(1845), mPLAY->ReturnHoisundoReward(tZoneIndex));
			mBASICUI->Insert1(tString02, 1u);
			mMYINFO->mCheckZone297TypeGateEffect1[0] = 0;
			mMYINFO->mCheckZone297TypeGateEffect1[1] = 0;
			mMYINFO->mCheckZone297TypeGateEffect1[2] = 0;
			mMYINFO->mCheckZone297TypeGateEffect1[3] = 0;
			mMYINFO->mCheckZone297TypeGateEffect2[0] = 0;
			mMYINFO->mCheckZone297TypeGateEffect2[1] = 0;
			mMYINFO->mCheckZone297TypeGateEffect2[2] = 0;
			mMYINFO->mCheckZone297TypeGateEffect2[3] = 0;
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 609:
		CopyMemory(&tZoneIndex, tData, 4);
		mPLAY->mWorldInfo.mZone297TypeState[tZoneIndex] = 0;
		if (tZoneIndex)
		{
			if (tZoneIndex == 1)
			{
				if (mMYINFO->mUseAvatar.aLevel1 >= 113 && mMYINFO->mUseAvatar.aLevel1 <= 145 && !mMYINFO->mUseAvatar.aLevel2)
				{
					sprintf(tString02, "%s", mMESSAGE->Return(1846));
					mBASICUI->Insert1(tString02, 1u);
					mBOARDUI->Set(0, 0, tString02, aEmptyChar);
				}
			}
			else
			{
				if (tZoneIndex != 2)
					return;
				if (mMYINFO->mUseAvatar.aLevel2 > 0)
				{
					sprintf(tString02, "%s", mMESSAGE->Return(1847));
					mBASICUI->Insert1(tString02, 1u);
					mBOARDUI->Set(0, 0, tString02, aEmptyChar);
				}
			}
		}
		else if (mMYINFO->mUseAvatar.aLevel1 >= 100 && mMYINFO->mUseAvatar.aLevel1 <= 112)
		{
			sprintf(tString02, "%s", mMESSAGE->Return(1762));
			mBASICUI->Insert1(tString02, 1u);
			mBOARDUI->Set(0, 0, tString02, aEmptyChar);
		}
		if (mMYINFO->mPresentZoneNumber == tZoneIndex + 297)
		{
			mMYINFO->mCheckZone297TypeGateEffect1[0] = 0;
			mMYINFO->mCheckZone297TypeGateEffect1[1] = 0;
			mMYINFO->mCheckZone297TypeGateEffect1[2] = 0;
			mMYINFO->mCheckZone297TypeGateEffect1[3] = 0;
			mMYINFO->mCheckZone297TypeGateEffect2[0] = 0;
			mMYINFO->mCheckZone297TypeGateEffect2[1] = 0;
			mMYINFO->mCheckZone297TypeGateEffect2[2] = 0;
			mMYINFO->mCheckZone297TypeGateEffect2[3] = 0;
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 610:
		CopyMemory(&tZoneIndex, tData, 4);
		CopyMemory(&v704, &tData[4], 4);
		if (tZoneIndex)
		{
			if (tZoneIndex == 1)
			{
				if (mMYINFO->mUseAvatar.aLevel1 >= 113 && mMYINFO->mUseAvatar.aLevel1 <= 145 && !mMYINFO->mUseAvatar.aLevel2)
					goto LABEL_642;
			}
			else if (tZoneIndex == 2 && mMYINFO->mUseAvatar.aLevel2 > 0)
			{
			LABEL_642:
				sprintf(tString02, mMESSAGE->Return(1843), v704);//"[SYSTEM] gate of Valley of Deceased will be closed in %d."
				mBASICUI->Insert1(tString02, 1u);
				return;
			}
		}
		else if (mMYINFO->mUseAvatar.aLevel1 >= 100 && mMYINFO->mUseAvatar.aLevel1 <= 112)
		{
			goto LABEL_642;
		}
		return;
	case 611:
		CopyMemory(&v677, tData, 4);
		CopyMemory(&v629, &tData[4], 4);
		if (mMYINFO->mUseAvatar.aTribe == v677)
		{
			sprintf(tString02, "%d %s", v629, mMESSAGE->Return(1859));//"min left, Monster Siege Start."
			mBOARDUI->Set(0, 0, tString02, aEmptyChar);
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 612:
		CopyMemory(&v677, tData, 4);
		if (mMYINFO->mUseAvatar.aTribe == v677)
		{
			sprintf(tString02, mMESSAGE->Return(1860));//"Monster siege has begun."
			mBOARDUI->Set(0, 0, tString02, aEmptyChar);
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 613:
		CopyMemory(&v677, tData, 4);
		if (mMYINFO->mUseAvatar.aTribe == v677)
		{
			sprintf(tString02, mMESSAGE->Return(1862));//"You have lost the Monster siege."
			mBOARDUI->Set(0, 0, tString02, aEmptyChar);
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 614:
		CopyMemory(&v677, tData, 4);
		if (mMYINFO->mUseAvatar.aTribe == v677)
		{
			sprintf(tString02, mMESSAGE->Return(1861));//"You have won the Monster siege."
			mBOARDUI->Set(0, 0, tString02, aEmptyChar);
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 615:
		CopyMemory(&v677, tData, 4);
		CopyMemory(&v629, &tData[4], 4);
		if (mMYINFO->mUseAvatar.aTribe == v677)
		{
			sprintf(tString02, "%d %s", v629, mMESSAGE->Return(1944));//"min remaining, Monster siege"
			mBOARDUI->Set(0, 0, tString02, aEmptyChar);
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 620:
		CopyMemory(&v636, tData, 4);
		sprintf(tString02, "%d%s", v636, mMESSAGE->Return(1937));//"min later, the entrance of Valley Tears will open."
		mBASICUI->Insert1(tString02, 1u);
		return;
	case 621:
		mBASICUI->Insert1(mMESSAGE->Return(1938), 1u);//"The entrance of Valley Tears is now open."
		return;
	case 622:
		mBASICUI->Insert1(mMESSAGE->Return(1936), 1u);//"[SYSTEM] The Valley Tears battle has begun."
		mMYINFO->mZone88OpenGateState[0] = 0;
		mMYINFO->mZone88OpenGateState[1] = 0;
		mMYINFO->mZone88OpenGateState[2] = 0;
		mMYINFO->mZone88OpenGateState[3] = 0;
		mGDATA->mZONE.ChangePresentMovingZone(6);
		return;
	case 624:
		CopyMemory(&tTribe, tData, 4);
		sprintf(tString02, "%s%s", mMESSAGE->Return(tTribe + 75), mMESSAGE->Return(1929));//"Clan has won the battle of the Valley Tears."
		mBASICUI->Insert1(tString02, 1u);
		mPLAY->mWorldInfo.mZone088WinTribe = tTribe;
		return;
	case 625:
		CopyMemory(&v636, tData, 4);
		sprintf(tString02, "%d%s", v636, mMESSAGE->Return(1935));//"min later, the Valley Tears battle will begin."
		mBASICUI->Insert1(tString02, 1u);
		return;
	case 626:
		mPLAY->mWorldInfo.mZone088WinTribe = -1;
		if (mMYINFO->mPresentZoneNumber == 88)
		{
			mBASICUI->Insert1(mMESSAGE->Return(235), 1u);
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 628:
		CopyMemory(&hIndex, &tData[4], 4);
		CopyMemory(&tTribe, &tData[8], 4);
		sprintf(tString02, "%s%s", mZONENAME->Return(hIndex), mMESSAGE->Return(tTribe + 2019));
		mBOARDUI->Set(2, 1, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 629:
		CopyMemory(&v643, tData, 4);
		CopyMemory(tGuildName, &tData[4], MAX_GUILD_NAME_LENGTH);
		if (v643 >= 0 && v643 <= 3)
		{
			strcpy(mPLAY->mWorldInfo.mDecide_Challenge_FourGuildName[v643], tGuildName);
			if (mMYINFO->mUseAvatar.aTribe == v643)
			{
				sprintf(tString02, "%s%s", tGuildName, mMESSAGE->Return(1986));
				mBASICUI->Insert1(tString02, 1u);
			}
		}
		return;
	case 630:
		CopyMemory(&v643, tData, 4);
		CopyMemory(&v692, &tData[4], 4);
		if (v643 >= 0 && v643 <= 3)
		{
			mPLAY->mWorldInfo.mFourGuildState[v643] = 1;
			if (mMYINFO->mUseAvatar.aTribe == v643)
			{
				sprintf(tString02, "%d%s", v692, mMESSAGE->Return(1984));
				mBOARDUI->Set(1, 0, tString02, aEmptyChar);
				mBASICUI->Insert1(tString02, 1u);
			}
			if (mMYINFO->mPresentZoneNumber == b4gZone[v643])
				mPLAY->ReturnToBonSung(0);
		}
		return;
	case 631:
		CopyMemory(&v643, tData, 4);
		CopyMemory(&v692, &tData[4], 4);
		if (v643 >= 0 && v643 <= 3)
		{
			mPLAY->mWorldInfo.mFourGuildState[v643] = 2;
			if (mMYINFO->mUseAvatar.aTribe == v643)
			{
				sprintf(tString02, "%s", mMESSAGE->Return(1985));
				mBASICUI->Insert1(tString02, 1u);
				sprintf(tString02, "%d%s", v692, mMESSAGE->Return(1988));
				mBOARDUI->Set(1, 0, tString02, aEmptyChar);
				mBASICUI->Insert1(tString02, 1u);
				sprintf(tString02, "%s%s", mPLAY->mWorldInfo.mFourGuildName[v643][3], mMESSAGE->Return(2037));
				mBOARDUI->Set(1, 0, tString02, aEmptyChar);
				mBASICUI->Insert1(tString02, 1u);
			}
		}
		return;
	case 632:
		CopyMemory(&v643, tData, 4);
		CopyMemory(&v692, &tData[4], 4);
		if (v643 >= 0 && v643 <= 3)
		{
			mPLAY->mWorldInfo.mFourGuildState[v643] = 2;
			if (mMYINFO->mUseAvatar.aTribe == v643)
			{
				sprintf(tString02, "%d%s", v692, mMESSAGE->Return(1988));
				mBOARDUI->Set(1, 0, tString02, aEmptyChar);
				mBASICUI->Insert1(tString02, 1u);
				sprintf(tString02, "%s%s", mPLAY->mWorldInfo.mFourGuildName[v643][3], mMESSAGE->Return(2037));
				mBOARDUI->Set(1, 0, tString02, aEmptyChar);
				mBASICUI->Insert1(tString02, 1u);
			}
		}
		return;
	case 633:
		CopyMemory(&v643, tData, 4);
		if (v643 >= 0 && v643 <= 3)
		{
			mPLAY->mWorldInfo.mFourGuildState[v643] = 3;
			if (mMYINFO->mUseAvatar.aTribe == v643)
			{
				sprintf(tString02, "%s", mMESSAGE->Return(1987));
				mBASICUI->Insert1(tString02, 1u);
			}
		}
		return;
	case 634:
		CopyMemory(&v643, tData, 4);
		if (v643 >= 0 && v643 <= 3)
		{
			mPLAY->mWorldInfo.mFourGuildState[v643] = 4;
			if (mMYINFO->mUseAvatar.aTribe == v643)
			{
				sprintf(tString02, "%s", mMESSAGE->Return(1989));
				mBOARDUI->Set(1, 0, tString02, aEmptyChar);
				mBASICUI->Insert1(tString02, 1u);
				if (mMYINFO->mPresentZoneNumber == b4gZone[v643])
					mMYINFO->mCheckFourGuildTypeGateEffect[0] = 1;
			}
		}
		return;
	case 635:
		CopyMemory(&v643, tData, 4);
		CopyMemory(tGuildName, &tData[4], MAX_GUILD_NAME_LENGTH);
		CopyMemory(tGuildName2, &tData[17], MAX_GUILD_NAME_LENGTH);
		if (v643 >= 0 && v643 <= 3)
		{
			strcpy(mPLAY->mWorldInfo.mFourGuildName[v643][3], tGuildName);
			strcpy(mPLAY->mWorldInfo.mDecide_Challenge_FourGuildName[v643], tGuildName2);
			mPLAY->mWorldInfo.mFourGuildState[v643] = 5;
			if (!strcmp(tGuildName2, mPLAY->mAVATAR_OBJECT[0].mDATA.aGuildName))
			{
				mMYINFO->mUseAvatar.aB4GMPElixir = 0;
				mMYINFO->mUseAvatar.aB4GDexElixir = 0;
				mMYINFO->mUseAvatar.aB4GHPElixir = 0;
				mMYINFO->mUseAvatar.aB4GStrElixir = 0;
				mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
				if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue > mFACTOR->GetMaxLife())
					mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = mFACTOR->GetMaxLife();
				mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
				if (mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue > mFACTOR->GetMaxMana())
					mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue = mFACTOR->GetMaxMana();
			}
		}
		return;
	case 636:
		CopyMemory(&v643, tData, 4);
		if (v643 >= 0 && v643 <= 3)
			mPLAY->mWorldInfo.mFourGuildState[v643] = 5;
		return;
	case 637:
	case 638:
		CopyMemory(&v643, tData, 4);
		CopyMemory(&v692, &tData[4], 4);
		if (v643 >= 0 && v643 <= 3)
		{
			mPLAY->mWorldInfo.mFourGuildState[v643] = 6;
			if (mMYINFO->mUseAvatar.aTribe == v643)
			{
				sprintf(tString02, "%d%s", v692, mMESSAGE->Return(1990));
				mBOARDUI->Set(1, 0, tString02, aEmptyChar);
				mBASICUI->Insert1(tString02, 1u);
				sprintf(tString02, "%s%s", mPLAY->mWorldInfo.mFourGuildName[v643][2], mMESSAGE->Return(2036));
				mBOARDUI->Set(1, 0, tString02, aEmptyChar);
				mBASICUI->Insert1(tString02, 1u);
			}
			if (mMYINFO->mPresentZoneNumber == b4gZone[v643] && !strcmp(mPLAY->mWorldInfo.mDecide_Challenge_FourGuildName[v643], mMYINFO->mUseAvatar.aGuildName))
				mPLAY->ReturnToBonSung(0);
		}
		return;
	case 639:
		CopyMemory(&v643, tData, 4);
		if (v643 >= 0 && v643 <= 3)
		{
			mPLAY->mWorldInfo.mFourGuildState[v643] = 7;
			if (mMYINFO->mUseAvatar.aTribe == v643)
			{
				sprintf(tString02, "%s", mMESSAGE->Return(1991));
				mBOARDUI->Set(1, 0, tString02, aEmptyChar);
				mBASICUI->Insert1(tString02, 1u);
				if (mMYINFO->mPresentZoneNumber == b4gZone[v643])
					mMYINFO->mCheckFourGuildTypeGateEffect[1] = 1;
			}
		}
		return;
	case 640:
		CopyMemory(&v643, tData, 4);
		CopyMemory(tGuildName, &tData[4], MAX_GUILD_NAME_LENGTH);
		CopyMemory(tGuildName2, &tData[17], MAX_GUILD_NAME_LENGTH);
		if (v643 >= 0 && v643 <= 3)
		{
			strcpy(mPLAY->mWorldInfo.mFourGuildName[v643][2], tGuildName);
			strcpy(mPLAY->mWorldInfo.mFourGuildName[v643][3], tGuildName2);
			mPLAY->mWorldInfo.mFourGuildState[v643] = 8;
			if (!strcmp(tGuildName2, mPLAY->mAVATAR_OBJECT[0].mDATA.aGuildName))
			{
				mMYINFO->mUseAvatar.aB4GDexElixir = 0;
				mMYINFO->mUseAvatar.aB4GHPElixir = 0;
				mMYINFO->mUseAvatar.aB4GStrElixir = 0;
				mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
				if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue > mFACTOR->GetMaxLife())
					mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = mFACTOR->GetMaxLife();
			}
		}
		return;
	case 641:
		CopyMemory(&v643, tData, 4);
		if (v643 >= 0 && v643 <= 3)
			mPLAY->mWorldInfo.mFourGuildState[v643] = 8;
		return;
	case 642:
	case 643:
		CopyMemory(&v643, tData, 4);
		CopyMemory(&v692, &tData[4], 4);
		if (v643 >= 0 && v643 <= 3)
		{
			mPLAY->mWorldInfo.mFourGuildState[v643] = 9;
			if (mMYINFO->mUseAvatar.aTribe == v643)
			{
				sprintf(tString02, "%d%s", v692, mMESSAGE->Return(1992));
				mBOARDUI->Set(1, 0, tString02, aEmptyChar);
				mBASICUI->Insert1(tString02, 1u);
				sprintf(tString02, "%s%s", mPLAY->mWorldInfo.mFourGuildName[v643][1], mMESSAGE->Return(2036));
				mBOARDUI->Set(1, 0, tString02, aEmptyChar);
				mBASICUI->Insert1(tString02, 1u);
			}
			if (mMYINFO->mPresentZoneNumber == b4gZone[v643] && !strcmp(mPLAY->mWorldInfo.mFourGuildName[v643][3], mMYINFO->mUseAvatar.aGuildName))
				mPLAY->ReturnToBonSung(0);
		}
		return;
	case 644:
		CopyMemory(&v643, tData, 4);
		if (v643 >= 0 && v643 <= 3)
		{
			mPLAY->mWorldInfo.mFourGuildState[v643] = 10;
			if (mMYINFO->mUseAvatar.aTribe == v643)
			{
				sprintf(tString02, "%s", mMESSAGE->Return(1993));
				mBOARDUI->Set(1, 0, tString02, aEmptyChar);
				mBASICUI->Insert1(tString02, 1u);
				if (mMYINFO->mPresentZoneNumber == b4gZone[v643])
					mMYINFO->mCheckFourGuildTypeGateEffect[2] = 1;
			}
		}
		return;
	case 645:
		CopyMemory(&v643, tData, 4);
		CopyMemory(tGuildName, &tData[4], MAX_GUILD_NAME_LENGTH);
		CopyMemory(tGuildName2, &tData[17], MAX_GUILD_NAME_LENGTH);
		if (v643 >= 0 && v643 <= 3)
		{
			strcpy(mPLAY->mWorldInfo.mFourGuildName[v643][1], tGuildName);
			strcpy(mPLAY->mWorldInfo.mFourGuildName[v643][2], tGuildName2);
			mPLAY->mWorldInfo.mFourGuildState[v643] = 11;
			if (!strcmp(tGuildName2, mPLAY->mAVATAR_OBJECT[0].mDATA.aGuildName))
			{
				mMYINFO->mUseAvatar.aB4GHPElixir = 0;
				mMYINFO->mUseAvatar.aB4GStrElixir = 0;
				mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
				if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue > mFACTOR->GetMaxLife())
					mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = mFACTOR->GetMaxLife();
			}
		}
		return;
	case 646:
		CopyMemory(&v643, tData, 4);
		if (v643 >= 0 && v643 <= 3)
			mPLAY->mWorldInfo.mFourGuildState[v643] = 11;
		return;
	case 647:
	case 648:
		CopyMemory(&v643, tData, 4);
		CopyMemory(&v692, &tData[4], 4);
		if (v643 >= 0 && v643 <= 3)
		{
			mPLAY->mWorldInfo.mFourGuildState[v643] = 12;
			if (mMYINFO->mUseAvatar.aTribe == v643)
			{
				sprintf(tString02, "%d%s", v692, mMESSAGE->Return(1994));
				mBOARDUI->Set(1, 0, tString02, aEmptyChar);
				mBASICUI->Insert1(tString02, 1u);
				sprintf(tString02, "%s%s", mPLAY->mWorldInfo.mFourGuildName[v643], mMESSAGE->Return(2036));
				mBOARDUI->Set(1, 0, tString02, aEmptyChar);
				mBASICUI->Insert1(tString02, 1u);
			}
			if (mMYINFO->mPresentZoneNumber == b4gZone[v643] && !strcmp(mPLAY->mWorldInfo.mFourGuildName[v643][2], mMYINFO->mUseAvatar.aGuildName))
				mPLAY->ReturnToBonSung(0);
		}
		return;
	case 649:
		CopyMemory(&v643, tData, 4);
		if (v643 >= 0 && v643 <= 3)
		{
			mPLAY->mWorldInfo.mFourGuildState[v643] = 13;
			if (mMYINFO->mUseAvatar.aTribe == v643)
			{
				sprintf(tString02, "%s", mMESSAGE->Return(1995));
				mBOARDUI->Set(1, 0, tString02, aEmptyChar);
				mBASICUI->Insert1(tString02, 1u);
				if (mMYINFO->mPresentZoneNumber == b4gZone[v643])
					mMYINFO->mCheckFourGuildTypeGateEffect[3] = 1;
			}
		}
		return;
	case 650:
		CopyMemory(&v643, tData, 4);
		CopyMemory(tGuildName, &tData[4], MAX_GUILD_NAME_LENGTH);
		CopyMemory(tGuildName2, &tData[17], MAX_GUILD_NAME_LENGTH);
		if (v643 >= 0 && v643 <= 3)
		{
			strcpy(mPLAY->mWorldInfo.mFourGuildName[v643][0], tGuildName);
			strcpy(mPLAY->mWorldInfo.mFourGuildName[v643][1], tGuildName2);
			mPLAY->mWorldInfo.mFourGuildState[v643] = 14;
			if (!strcmp(tGuildName2, mPLAY->mAVATAR_OBJECT[0].mDATA.aGuildName))
			{
				mMYINFO->mUseAvatar.aB4GStrElixir = 0;
				mPLAY->DeleteFourGuildCostume();
			}
		}
		return;
	case 651:
		CopyMemory(&v643, tData, 4);
		if (v643 >= 0 && v643 <= 3)
			mPLAY->mWorldInfo.mFourGuildState[v643] = 14;
		return;
	case 652:
		CopyMemory(&v643, tData, 4);
		if (v643 >= 0 && v643 <= 3)
		{
			if (mMYINFO->mPresentZoneNumber == b4gZone[v643])
			{
				mGDATA->mZONE.ChangePresentMovingZone(1);
				mMYINFO->mZoneFourGuildTypeGateFrame[0] = 0.0f;
				mMYINFO->mZoneFourGuildTypeGateFrame[1] = 0.0f;
				mMYINFO->mZoneFourGuildTypeGateFrame[2] = 0.0f;
				mMYINFO->mZoneFourGuildTypeGateFrame[3] = 0.0f;
				mPLAY->ReturnToBonSung(0);
			}
			mPLAY->mWorldInfo.mFourGuildState[v643] = 0;
			strcpy(mPLAY->mWorldInfo.mDecide_Challenge_FourGuildName[v643], aEmptyChar);
		}
		return;
	case 659:
		CopyMemory(&v655, tData, 4);
		mPLAY->mWorldInfo.mZone200TypeState = 1;
		sprintf(tString02, "%d%s", v655, mMESSAGE->Return(1939));
		mBASICUI->Insert1(tString02, 1u);
		return;
	case 660:
		mPLAY->mWorldInfo.mZone200TypeState = 2;
		sprintf(tString02, "%s", mMESSAGE->Return(1940));
		mBASICUI->Insert1(tString02, 1u);
		if (mMYINFO->mUseAvatar.aLevel2 == 12 && mGAMEOPTION->mWarAccept == 1)
		{
			mCBOXUI->Set(53, mMESSAGE->Return(2060), mMESSAGE->Return(2061));
		}
		return;
	case 661:
		CopyMemory(&v655, tData, 4);
		mPLAY->mWorldInfo.mZone200TypeState = 2;
		sprintf(tString02, mMESSAGE->Return(1941), v655);
		mBASICUI->Insert1(tString02, 1u);
		return;
	case 662:
		CopyMemory(&v659, tData, 4);
		mPLAY->mWorldInfo.mZone200TypeState = 3;
		sprintf(tString02, "%s", mMESSAGE->Return(1942));
		mBASICUI->Insert1(tString02, 1u);
		return;
	case 663:
		mPLAY->mWorldInfo.mZone200TypeState = 4;
		if (mMYINFO->mPresentZoneNumber == 200)
		{
			sprintf(tString02, "%s", mMESSAGE->Return(1764));
			mBASICUI->Insert1(tString02, 1u);
			mMYINFO->mCheckZone200TypeGateEffect1[0] = 1;
			mMYINFO->mCheckZone200TypeGateEffect1[1] = 1;
			mMYINFO->mCheckZone200TypeGateEffect1[2] = 1;
			mMYINFO->mCheckZone200TypeGateEffect1[3] = 1;
			mMYINFO->mCheck200TypeInfo = 1;
			mMYINFO->mZone200TypeMonsterInfo[0] = 0;
			mMYINFO->mZone200TypeMonsterInfo[1] = 0;
			mMYINFO->mZone200TypeMonsterInfo[2] = 0;
			mMYINFO->mZone200TypeMonsterInfo[3] = 0;
		}
		return;
	case 664:
		mPLAY->mWorldInfo.mZone200TypeState = 7;
		if (mMYINFO->mPresentZoneNumber == 200)
		{
			mMYINFO->mCheckZone200TypeGateEffect1[0] = 0;
			mMYINFO->mCheckZone200TypeGateEffect1[1] = 0;
			mMYINFO->mCheckZone200TypeGateEffect1[2] = 0;
			mMYINFO->mCheckZone200TypeGateEffect1[3] = 0;
			mMYINFO->mCheckZone200TypeGateEffect2[0] = 0;
			mMYINFO->mCheckZone200TypeGateEffect2[1] = 0;
			mMYINFO->mCheckZone200TypeGateEffect2[2] = 0;
			mMYINFO->mCheckZone200TypeGateEffect2[3] = 0;
		}
		return;
	case 665:
		mPLAY->mWorldInfo.mZone200TypeState = 7;
		if (mMYINFO->mPresentZoneNumber == 200)
		{
			mMYINFO->mCheckZone200TypeGateEffect1[0] = 0;
			mMYINFO->mCheckZone200TypeGateEffect1[1] = 0;
			mMYINFO->mCheckZone200TypeGateEffect1[2] = 0;
			mMYINFO->mCheckZone200TypeGateEffect1[3] = 0;
			mMYINFO->mCheckZone200TypeGateEffect2[0] = 0;
			mMYINFO->mCheckZone200TypeGateEffect2[1] = 0;
			mMYINFO->mCheckZone200TypeGateEffect2[2] = 0;
			mMYINFO->mCheckZone200TypeGateEffect2[3] = 0;
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 666:
		CopyMemory(&v673, tData, 4);
		mPLAY->mWorldInfo.mZone200TypeState = 5;
		if (mMYINFO->mPresentZoneNumber == 200)
		{
			switch (v673)
			{
			case 0:
			case 1:
			case 2:
			case 3:
				sprintf(tString02, "%s", mMESSAGE->Return(1758 + v673));
				mBASICUI->Insert1(tString02, 1u);
				if (mMYINFO->mUseAvatar.aTribe == v673)
					mMYINFO->mCheckZone200TypeGateEffect2[v673] = 1;
				else
					mPLAY->ReturnToBonSung(0);
				mMYINFO->mZone200TypeMonsterInfo[0] = 0;
				mMYINFO->mZone200TypeMonsterInfo[1] = 0;
				mMYINFO->mZone200TypeMonsterInfo[2] = 0;
				mMYINFO->mZone200TypeMonsterInfo[3] = 0;
				break;
			}
		}
		return;
	case 667:
		mPLAY->mWorldInfo.mZone200TypeState = 6;
		if (mMYINFO->mPresentZoneNumber == 200)
			mMYINFO->mCheck200TypeInfo = 0;
		return;
	case 668:
		mPLAY->mWorldInfo.mZone200TypeState = 7;
		if (mMYINFO->mPresentZoneNumber == 200)
		{
			sprintf(tString02, "%s", mMESSAGE->Return(1844));
			mBASICUI->Insert1(tString02, 1u);
			sprintf(tString02, mMESSAGE->Return(1845), 100);
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 669:
		mPLAY->mWorldInfo.mZone200TypeState = 0;
		if (mMYINFO->mPresentZoneNumber == 200)
		{
			mMYINFO->mCheckZone200TypeGateEffect1[0] = 0;
			mMYINFO->mCheckZone200TypeGateEffect1[1] = 0;
			mMYINFO->mCheckZone200TypeGateEffect1[2] = 0;
			mMYINFO->mCheckZone200TypeGateEffect1[3] = 0;
			mMYINFO->mCheckZone200TypeGateEffect2[0] = 0;
			mMYINFO->mCheckZone200TypeGateEffect2[1] = 0;
			mMYINFO->mCheckZone200TypeGateEffect2[2] = 0;
			mMYINFO->mCheckZone200TypeGateEffect2[3] = 0;
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 671:
		CopyMemory(&tTribe, tData, 4);
		CopyMemory(tAvatarName, &tData[4], 13);
		sprintf(tString02, "%s %s %s", mMESSAGE->Return(tTribe + 75), tAvatarName, mMESSAGE->Return(2084));
		mBOARDUI->Set(2, 1, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 672:
		CopyMemory(&tTribe, tData, 4);
		CopyMemory(tAvatarName, &tData[4], 13);
		sprintf(tString02, "[(%s)] %s %s", mMESSAGE->Return(tTribe + 75), tAvatarName, mMESSAGE->Return(2208));
		mBOARDUI->Set(2, 1, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 673:
		CopyMemory(&tTribe, tData, 4);
		CopyMemory(&v680, &tData[4], 4);
		CopyMemory(tAvatarName, &tData[8], MAX_AVATAR_NAME_LENGTH);
		switch (v680)
		{
		case 21:
			sprintf(tString02, "[(%s)] %s %s", mMESSAGE->Return(tTribe + 75), tAvatarName, mMESSAGE->Return(2210));
			break;
		case 22:
			sprintf(tString02, "[(%s)] %s %s", mMESSAGE->Return(tTribe + 75), tAvatarName, mMESSAGE->Return(2211));
			break;
		case 23:
			sprintf(tString02, "[(%s)] %s %s", mMESSAGE->Return(tTribe + 75), tAvatarName, mMESSAGE->Return(2216));
			break;
		case 24:
			sprintf(tString02, "[(%s)] %s %s", mMESSAGE->Return(tTribe + 75), tAvatarName, mMESSAGE->Return(2217));
			break;
		case 25:
			sprintf(tString02, "[(%s)] %s %s", mMESSAGE->Return(tTribe + 75), tAvatarName, mMESSAGE->Return(2218));
			break;
		}
		mBOARDUI->Set(2, 1, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 674:
		CopyMemory(&tTribe, tData, 4);
		CopyMemory(tAvatarName, &tData[4], 13);
		sprintf(tString02, "[(%s)] %s %s", mMESSAGE->Return(tTribe + 75), tAvatarName, mMESSAGE->Return(2219));
		mBOARDUI->Set(2, 1, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 675:
		CopyMemory(&tTribe, tData, 4);
		CopyMemory(tAvatarName, &tData[4], 13);
		sprintf(tString02, "[(%s)] %s %s", mMESSAGE->Return(tTribe + 75), tAvatarName, mMESSAGE->Return(2220));
		mBOARDUI->Set(2, 1, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 676:
		CopyMemory(&tTribe, tData, 4);
		CopyMemory(&v645, &tData[4], 4);
		CopyMemory(tAvatarName, &tData[8], MAX_AVATAR_NAME_LENGTH);
		if (v645 == 4)
		{
			sprintf(tString02, "[(%s)] %s %s", mMESSAGE->Return(tTribe + 75), tAvatarName, mMESSAGE->Return(2221));
		}
		else if (v645 == 5)
		{
			sprintf(tString02, "[(%s)] %s %s", mMESSAGE->Return(tTribe + 75), tAvatarName, mMESSAGE->Return(2222));
		}
		mBOARDUI->Set(2, 1, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 677:
		CopyMemory(&tTribe, tData, 4);
		CopyMemory(tAvatarName, &tData[4], 13);
		sprintf(tString02, "[(%s)] %s %s", mMESSAGE->Return(tTribe + 75), tAvatarName, mMESSAGE->Return(2230));
		mBOARDUI->Set(2, 1, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 700:
		CopyMemory(&v706, tData, 4);
		CopyMemory(&v662, &tData[4], 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 0;
			if (mMYINFO->mUseAvatar.aTribe == v706)
			{
				sprintf(tString02, "%d%s", v662, mMESSAGE->Return(2064));
				mBOARDUI->Set(1, 0, tString02, aEmptyChar);
				mBASICUI->Insert1(tString02, 1u);
			}
		}
		return;
	case 701:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 1;
			if (mMYINFO->mUseAvatar.aTribe == v706)
			{
				sprintf(tString02, "%s", mMESSAGE->Return(2065));
				mBOARDUI->Set(1, 0, tString02, aEmptyChar);
				mBASICUI->Insert1(tString02, 1u);
			}
		}
		return;
	case 702:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 2;
			if (mMYINFO->mUseAvatar.aTribe == v706)
			{
				sprintf(tString02, "%s", mMESSAGE->Return(2071));
				mBOARDUI->Set(1, 0, tString02, aEmptyChar);
				mBASICUI->Insert1(tString02, 1u);
			}
		}
		return;
	case 703:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 3;
			if (mMYINFO->mPresentZoneNumber == fullMoonZone[v706])
			{
				mMYINFO->mCheckZone5TypeGateEffect1[0] = 1;
				mMYINFO->mCheckZone5TypeGateEffect1[1] = 1;
			}
		}
		return;
	case 704:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 4;
			if (mMYINFO->mPresentZoneNumber == fullMoonZone[v706])
			{
				mMYINFO->mCheckZone5TypeGateEffect2[0] = 1;
				mMYINFO->mCheckZone5TypeGateEffect2[1] = 1;
			}
		}
		return;
	case 705:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 5;
			if (mMYINFO->mPresentZoneNumber == fullMoonZone[v706])
			{
				sprintf(tString02, mMESSAGE->Return(2134));
				mBOARDUI->Set(12, 0, tString02, mMESSAGE->Return(2146));
				mBASICUI->Insert1(tString02, 1u);
				mBASICUI->Insert1(mMESSAGE->Return(2146), 1u);
			}
		}
		return;
	case 706:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 30;
		return;
	case 707:
		CopyMemory(&v706, tData, 4);
		CopyMemory(&v674, &tData[4], 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 26;
			if (mMYINFO->mPresentZoneNumber == fullMoonZone[v706])
			{
				sprintf(tString02, "%d%s", v674, mMESSAGE->Return(2076));
				mBOARDUI->Set(1, 0, tString02, aEmptyChar);
				mBASICUI->Insert1(tString02, 1u);
			}
		}
		return;
	case 708:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 6;
		return;
	case 709:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 7;
			if (mMYINFO->mPresentZoneNumber == fullMoonZone[v706])
			{
				sprintf(tString02, "%d%s", 1, mMESSAGE->Return(2075));
				mBOARDUI->Set(12, 0, tString02, mMESSAGE->Return(2139));
			}
		}
		return;
	case 710:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 8;
			if (mMYINFO->mPresentZoneNumber == fullMoonZone[v706])
			{
				mMYINFO->mCheckZone5TypeGateEffect1[2] = 1;
				mMYINFO->mCheckZone5TypeGateEffect1[3] = 1;
			}
		}
		return;
	case 711:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 9;
			if (mMYINFO->mPresentZoneNumber == fullMoonZone[v706])
			{
				mMYINFO->mCheckZone5TypeGateEffect2[2] = 1;
				mMYINFO->mCheckZone5TypeGateEffect2[3] = 1;
			}
		}
		return;
	case 712:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 11;
			if (mMYINFO->mPresentZoneNumber == fullMoonZone[v706])
			{
				sprintf(tString02, mMESSAGE->Return(2135));
				mBOARDUI->Set(12, 0, tString02, mMESSAGE->Return(2147));
				mBASICUI->Insert1(tString02, 1u);
				mBASICUI->Insert1(mMESSAGE->Return(2147), 1u);
			}
		}
		return;
	case 713:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 12;
			if (mMYINFO->mPresentZoneNumber == fullMoonZone[v706])
			{
				sprintf(tString02, "%d%s", 2, mMESSAGE->Return(2075));
				mBOARDUI->Set(12, 0, tString02, mMESSAGE->Return(2140));
			}
		}
		return;
	case 714:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 13;
			if (mMYINFO->mPresentZoneNumber == fullMoonZone[v706])
			{
				mMYINFO->mCheckZone5TypeGateEffect1[4] = 1;
				mMYINFO->mCheckZone5TypeGateEffect1[5] = 1;
			}
		}
		return;
	case 715:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 14;
			if (mMYINFO->mPresentZoneNumber == fullMoonZone[v706])
			{
				mMYINFO->mCheckZone5TypeGateEffect2[4] = 1;
				mMYINFO->mCheckZone5TypeGateEffect2[5] = 1;
			}
		}
		return;
	case 716:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 15;
			if (mMYINFO->mPresentZoneNumber == fullMoonZone[v706])
			{
				sprintf(tString02, mMESSAGE->Return(2136));
				mBOARDUI->Set(12, 0, tString02, mMESSAGE->Return(2148));
				mBASICUI->Insert1(tString02, 1u);
				mBASICUI->Insert1(mMESSAGE->Return(2148), 1u);
			}
		}
		return;
	case 717:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 16;
			if (mMYINFO->mPresentZoneNumber == fullMoonZone[v706])
			{
				sprintf(tString02, "%d%s", 3, mMESSAGE->Return(2075));
				mBOARDUI->Set(12, 0, tString02, mMESSAGE->Return(2141));
			}
		}
		return;
	case 718:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 17;
			if (mMYINFO->mPresentZoneNumber == fullMoonZone[v706])
			{
				mMYINFO->mCheckZone5TypeGateEffect1[6] = 1;
				mMYINFO->mCheckZone5TypeGateEffect1[7] = 1;
			}
		}
		return;
	case 719:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 18;
			if (mMYINFO->mPresentZoneNumber == fullMoonZone[v706])
			{
				mMYINFO->mCheckZone5TypeGateEffect2[6] = 1;
				mMYINFO->mCheckZone5TypeGateEffect2[7] = 1;
			}
		}
		return;
	case 720:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 19;
			if (mMYINFO->mPresentZoneNumber == fullMoonZone[v706])
			{
				sprintf(tString02, mMESSAGE->Return(2137));
				mBOARDUI->Set(12, 0, tString02, mMESSAGE->Return(2149));
				mBASICUI->Insert1(tString02, 1u);
				mBASICUI->Insert1(mMESSAGE->Return(2149), 1u);
			}
		}
		return;
	case 721:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 20;
		return;
	case 722:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 19;
		return;
	case 723:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 21;
			if (mMYINFO->mPresentZoneNumber == fullMoonZone[v706])
			{
				sprintf(tString02, "%d%s", 4, mMESSAGE->Return(2075));
				mBOARDUI->Set(12, 0, tString02, mMESSAGE->Return(2142));
			}
		}
		return;
	case 724:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 22;
			if (mMYINFO->mPresentZoneNumber == fullMoonZone[v706])
			{
				mMYINFO->mCheckZone5TypeGateEffect1[8] = 1;
				mMYINFO->mCheckZone5TypeGateEffect1[9] = 1;
			}
		}
		return;
	case 725:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 23;
			if (mMYINFO->mPresentZoneNumber == fullMoonZone[v706])
			{
				mMYINFO->mCheckZone5TypeGateEffect2[8] = 1;
				mMYINFO->mCheckZone5TypeGateEffect2[9] = 1;
			}
		}
		return;
	case 726:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 24;
			if (mMYINFO->mPresentZoneNumber == fullMoonZone[v706])
			{
				sprintf(tString02, mMESSAGE->Return(2138));
				mBOARDUI->Set(12, 0, tString02, mMESSAGE->Return(2150));
				mBASICUI->Insert1(tString02, 1u);
				mBASICUI->Insert1(mMESSAGE->Return(2150), 1u);
			}
		}
		return;
	case 727:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 25;
		return;
	case 728:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 30;
			if (mMYINFO->mPresentZoneNumber == fullMoonZone[v706])
			{
				sprintf(tString02, "%d%s", 5, mMESSAGE->Return(2075));
				mBOARDUI->Set(12, 0, tString02, mMESSAGE->Return(2143));
			}
		}
		return;
	case 729:
		CopyMemory(&v706, tData, 4);
		if (v706 >= 0 && v706 <= 3)
		{
			mPLAY->mWorldInfo.mZone5TypeState[v706] = 0;
			if (mMYINFO->mPresentZoneNumber == fullMoonZone[v706])
				mPLAY->ReturnToBonSung(0);
		}
		return;
	case 740:
		CopyMemory(&v630, tData, 4);
		mPLAY->mWorldInfo.mZone54TypeState = 0;
		if (mMYINFO->mUseAvatar.aLevel2 == 12)
		{
			sprintf(tString02, "%d%s", v630, mMESSAGE->Return(2192));
			mBOARDUI->Set(1, 0, tString02, aEmptyChar);
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 741:
		mPLAY->mWorldInfo.mZone54TypeState = 1;
		if (mMYINFO->mUseAvatar.aLevel2 == 12)
		{
			sprintf(tString02, "%s", mMESSAGE->Return(2193));
			mBOARDUI->Set(1, 0, tString02, aEmptyChar);
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 742:
		mPLAY->mWorldInfo.mZone54TypeState = 2;
		if (mMYINFO->mUseAvatar.aLevel2 == 12)
		{
			sprintf(tString02, "%s", mMESSAGE->Return(2194));
			mBOARDUI->Set(1, 0, tString02, aEmptyChar);
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 743:
		CopyMemory(&v630, tData, 4);
		mPLAY->mWorldInfo.mZone54TypeState = 3;
		if (mMYINFO->mPresentZoneNumber == v698)
		{
			sprintf(tString02, "%d%s", v630, mMESSAGE->Return(2074));
			mBOARDUI->Set(1, 0, tString02, aEmptyChar);
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 744:
		mPLAY->mWorldInfo.mZone54TypeState = 6;
		return;
	case 745:
		CopyMemory(&v668, tData, 4);
		CopyMemory(&v669, &tData[4], 4);
		CopyMemory(&v630, &tData[8], 4);
		mPLAY->mWorldInfo.mZone54TypeState = 6;
		if (mMYINFO->mPresentZoneNumber == v698)
		{
			if (v668 >= 0)
			{
				sprintf(tString02, "%s%s", mMESSAGE->Return(v668 + 75), mMESSAGE->Return(2197));
				mBOARDUI->Set(1, 0, tString02, aEmptyChar);
				mBASICUI->Insert1(tString02, 1u);
			}
			if (v669 >= 0)
			{
				sprintf(tString02, "%s%s", mMESSAGE->Return(v669 + 75), mMESSAGE->Return(2197));
				mBOARDUI->Set(0, 0, tString02, aEmptyChar);
				mBASICUI->Insert1(tString02, 1u);
			}
			sprintf(tString02, "%d%s", v630, mMESSAGE->Return(2201));
			mBOARDUI->Set(3, 0, tString02, aEmptyChar);
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 746:
		CopyMemory(&v630, tData, 4);
		mPLAY->mWorldInfo.mZone54TypeState = 5;
		if (mMYINFO->mPresentZoneNumber == v698)
		{
			sprintf(tString02, "%d%s", v630, mMESSAGE->Return(2074));
			mBOARDUI->Set(1, 0, tString02, aEmptyChar);
			mBASICUI->Insert1(tString02, 1u);
			mMYINFO->mCheckZone54TypeGateEffect[0] = 1;
			mMYINFO->mCheckZone54TypeGateEffect[1] = 1;
			mMYINFO->mCheckZone54TypeGateEffect[2] = 1;
			mMYINFO->mCheckZone54TypeGateEffect[3] = 1;
		}
		return;
	case 747:
		mPLAY->mWorldInfo.mZone54TypeState = 7;
		if (mMYINFO->mPresentZoneNumber == v698)
		{
			sprintf(tString02, "%s", mMESSAGE->Return(1702));
			mBOARDUI->Set(1, 0, tString02, aEmptyChar);
			mBASICUI->Insert1(tString02, 1u);
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 748:
		CopyMemory(&v644, tData, 4);
		mPLAY->mWorldInfo.mZone54TypeState = 6;
		if (mMYINFO->mPresentZoneNumber == v698 && v644 >= 0)
		{
			sprintf(tString02, "%s%s", mMESSAGE->Return(v644 + 75), mMESSAGE->Return(2202));
			mBOARDUI->Set(1, 0, tString02, aEmptyChar);
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 749:
		mPLAY->mWorldInfo.mZone54TypeState = 0;
		if (mMYINFO->mPresentZoneNumber == v698)
			mPLAY->ReturnToBonSung(0);
		return;
	case 751:
		CopyMemory(&tTribe, &tData[4], 4);
		CopyMemory(&hIndex, &tData[8], 4);
		CopyMemory(mPLAY->mWorldInfo.mTribeNokSanStone, &tData[12], sizeof(mPLAY->mWorldInfo.mTribeNokSanStone));
		CopyMemory(mPLAY->mWorldInfo.mNokSanStoneState, &tData[28], sizeof(mPLAY->mWorldInfo.mNokSanStoneState));
		sprintf(tString02, mMESSAGE->Return(2199), mMESSAGE->Return(tTribe + 1672), mZONENAME->Return(hIndex));
		mBOARDUI->Set(2, 1, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 752:
		v611 = -1;
		v612 = 0;
		CopyMemory(&v611, tData, 4);
		CopyMemory(&v612, &tData[4], 4);
		if (v611 >= 0 && v611 < 12)
			mCHUGSOUNG_WAR_UI->mState1Tower[v611] = v612;
		v613 = mCHUGSOUNG_WAR_UI->mState1Tower[v611] / 100;
		if (v613 == 9 || v613 == 1)
		{
			tDataNumber = 0;
			switch (v611)
			{
			case 0:
				tDataNumber = 2;
				break;
			case 1:
				tDataNumber = 3;
				break;
			case 2:
				tDataNumber = 4;
				break;
			case 3:
				tDataNumber = 7;
				break;
			case 4:
				tDataNumber = 8;
				break;
			case 5:
				tDataNumber = 9;
				break;
			case 6:
				tDataNumber = 12;
				break;
			case 7:
				tDataNumber = 13;
				break;
			case 8:
				tDataNumber = 14;
				break;
			case 9:
				tDataNumber = 141;
				break;
			case 10:
				tDataNumber = 142;
				break;
			case 11:
				tDataNumber = 143;
				break;
			}
			if (v613 == 9)
			{
				sprintf(tString02, "%s %s %s", mZONENAME->Return(tDataNumber), mMESSAGE->Return(mCHUGSOUNG_WAR_UI->mState1Tower[v611] % 100 + 2249), mMESSAGE->Return(2301));
			}
			else
			{
				sprintf(tString02, "%s %s %s", mZONENAME->Return(tDataNumber), mMESSAGE->Return(mCHUGSOUNG_WAR_UI->mState1Tower[v611] % 100 + 2249), mMESSAGE->Return(2300));
			}
			mBOARDUI->Set(0, 0, tString02, aEmptyChar);
			bprintf(tString02);
		}
		return;
	case 753:
		v609 = -1;
		v608 = 0;
		CopyMemory(&v609, tData, 4);
		CopyMemory(&v608, &tData[4], 4);
		mCHUGSOUNG_WAR_UI->mState2Tower[v609] = v608;
		return;
	case 754:
		CopyMemory(&tTribeSymbolIndex, tData, 4);
		CopyMemory(&tTribe, &tData[4], 4);
		CopyMemory(&hIndex, &tData[8], 4);
		CopyMemory(tAvatarName, &tData[12], MAX_AVATAR_NAME_LENGTH);
		strcpy(tString02, aEmptyChar);
		sprintf(tString01, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(2250 + tTribeSymbolIndex));
		strcat(tString02, tString01);
		switch (tTribe)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			sprintf(tString01, " [%s] [%s] %s", mMESSAGE->Return(75 + tTribe), tAvatarName, mMESSAGE->Return(284));
			break;
		}
		strcat(tString02, tString01);
		mBOARDUI->Set(0, 0, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 755:
		CopyMemory(&v631, tData, 4);
		CopyMemory(&v636, &tData[4], 4);
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(4, v631);
		if (mZONEMAININFO->CheckLevelBattleZoneNumber(hIndex))
		{
			GSOUND::Play(&mGDATA->mSOUND_05[226], 0, 100, 1);
			sprintf(tString02, "%s [%d]%s", mZONENAME->Return(hIndex), v636, mMESSAGE->Return(231));
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 756:
		CopyMemory(&v631, tData, 4);
		mPLAY->mWorldInfo.mZone319TypeState[v631] = 1;
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(4, v631);
		if (mZONEMAININFO->CheckLevelBattleZoneNumber(hIndex))
		{
			GSOUND::Play(&mGDATA->mSOUND_05[259], 0, 100, 1);
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(232));
			mBASICUI->Insert1(tString02, 1u);
			if (mGAMEOPTION->mWarAccept == 1)
			{
				mMYINFO->mLevelBattleZoneNumberForMove = hIndex;
				sprintf(tString02, "%s%s", mZONENAME->Return(hIndex), mMESSAGE->Return(242));
				mCBOXUI->Set(4, tString02, aEmptyChar);
			}
		}
		return;
	case 757:
		CopyMemory(&v631, tData, 4);
		mPLAY->mWorldInfo.mZone319TypeState[v631] = 2;
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(4, v631);
		if (mZONEMAININFO->CheckLevelBattleZoneNumber(hIndex))
		{
			GSOUND::Play(&mGDATA->mSOUND_05[259], 0, 100, 1);
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(233));
			mBASICUI->Insert1(tString02, 1u);
		}
		return;
	case 758:
		CopyMemory(&v631, tData, 4);
		CopyMemory(&v636, &tData[4], 4);
		mPLAY->mWorldInfo.mZone319TypeState[v631] = 3;
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(4, v631);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			GSOUND::Play(&mGDATA->mSOUND_05[227], 0, 100, 1);
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(234));
			mBASICUI->Insert1(tString02, 1u);
			mMYINFO->mCheckLevelBattle319TypeOpenEffect = 1;
			mMYINFO->mLevelBattle319TypeOpenEffectImageIndex = 0;
			mMYINFO->mCheckLevelBattleOpenGateEffect = 1;
			mMYINFO->mLevelBattleOpenGateEffectFrame = 0.0f;
			GSOUND::Play(&mGDATA->mSOUND_05[210], 0, 100, 1);
			mMYINFO->mLevelBattle319TypeRemainTime = v636 / 2;
			sprintf(tString02, "[%d]%s", mMYINFO->mLevelBattle319TypeRemainTime, mMESSAGE->Return(843));
			mBASICUI->Insert1(tString02, 1u);
			mMYINFO->mCheckLevelBattle319TypeInfo = 1;
			mMYINFO->mLevelBattle319TypeInfo[0] = 0;
			mMYINFO->mLevelBattle319TypeInfo[1] = 0;
			mMYINFO->mLevelBattle319TypeInfo[2] = 0;
			mMYINFO->mLevelBattle319TypeInfo[3] = 0;
		}
		return;
	case 759:
		CopyMemory(&v631, tData, 4);
		mPLAY->mWorldInfo.mZone319TypeState[v631] = 5;
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(4, v631);
		mZONEMAININFO->CheckLevelBattleZoneNumber(hIndex);
		return;
	case 760:
		CopyMemory(&v631, tData, 4);
		mPLAY->mWorldInfo.mZone319TypeState[v631] = 5;
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(4, v631);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(860));
			mBASICUI->Insert1(tString02, 1u);
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 761:
		CopyMemory(&v631, tData, 4);
		CopyMemory(&tTribe, &tData[4], 4);
		CopyMemory(mMYINFO->mZone319TypeLineUpRank, &tData[8], 80);
		CopyMemory(&v693, &tData[88], 4);
		mPLAY->mWorldInfo.mZone319TypeState[v631] = 4;
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(4, v631);
		if (mZONEMAININFO->CheckLevelBattleZoneNumber(hIndex))
		{
			GSOUND::Play(&mGDATA->mSOUND_05[228], 0, 100, 1);
			v646[0] = v693 / 1000 - 1;
			v646[1] = v693 / 100 % 10 - 1;
			v646[2] = v693 % 100 / 10 - 1;
			v646[3] = v693 % 10 - 1;
			for (i = 0; i < 4; ++i)
			{
				if (v646[i] >= 0)
				{
					sprintf(tString02, "%s [%s] %s", mZONENAME->Return(hIndex), mPLAY->ReturnTribeName(v646[i]), mMESSAGE->Return(236));
					mBASICUI->Insert1(tString02, 1u);
				}
			}
			mMYINFO->mCheck319TypeTop20RankState = 1;
		}
		return;
	case 762:
		CopyMemory(&v631, tData, 4);
		mPLAY->mWorldInfo.mZone319TypeState[v631] = 5;
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(4, v631);
		if (hIndex == mMYINFO->mPresentZoneNumber)
		{
			sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(237));
			mBASICUI->Insert1(tString02, 1u);
			mPLAY->ReturnToBonSung(0);
		}
		return;
	case 763:
		CopyMemory(&v631, tData, 4);
		mPLAY->mWorldInfo.mZone319TypeState[v631] = 0;
		hIndex = mZONEMAININFO->ReturnLevelBattlerZoneNumber(4, v631);
		mZONEMAININFO->CheckLevelBattleZoneNumber(hIndex);
		return;
	case 771:
		CopyMemory(&tTribe, tData, 4);
		CopyMemory(&hIndex, &tData[4], 4);
		CopyMemory(tAvatarName, &tData[8], MAX_AVATAR_NAME_LENGTH);
		switch (tTribe)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			sprintf(tString02, "[%s] [%s] %s %s", mMESSAGE->Return(75 + tTribe), tAvatarName, mZONENAME->Return(hIndex), mMESSAGE->Return(2430));
			break;
		}
		mBOARDUI->Set(2, 4, tString02, aEmptyChar);
		bprintf(tString02);
		switch (mMYINFO->mPresentZoneNumber)
		{
		case 85:
		case 99:
		case 100:
		case 196:
			mMYINFO->mCheckZone196Effect1 = 1;
			mMYINFO->mZone196EffectFrame1 = 0.0f;
			break;
		default:
			return;
		}
		return;
	case 772:
		CopyMemory(&hIndex, tData, 4);
		sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(2431));
		mBOARDUI->Set(2, 4, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 773:
		CopyMemory(&v636, tData, 4);
		CopyMemory(&hIndex, &tData[4], 4);
		sprintf(tString02, "%s %s %d%s", mZONENAME->Return(hIndex), mMESSAGE->Return(2432), v636, mMESSAGE->Return(79));
		mBOARDUI->Set(2, 4, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 774:
		CopyMemory(&tTribe, tData, 4);
		CopyMemory(&hIndex, &tData[4], 4);
		CopyMemory(tAvatarName, &tData[8], MAX_AVATAR_NAME_LENGTH);
		switch (tTribe)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			sprintf(tString02, "[%s] [%s] %s %s", mMESSAGE->Return(75 + tTribe), tAvatarName, mZONENAME->Return(hIndex), mMESSAGE->Return(2433));
			break;
		}
		mBOARDUI->Set(2, 3, tString02, aEmptyChar);
		bprintf(tString02);
		switch (mMYINFO->mPresentZoneNumber)
		{
		case 85:
		case 99:
		case 100:
		case 196:
			mMYINFO->mCheckZone196Effect2 = 1;
			mMYINFO->mZone196EffectFrame2 = 0.0f;
			break;
		default:
			return;
		}
		return;
	case 780:
		CopyMemory(&v636, tData, 4);
		CopyMemory(&j, &tData[4], 4);
		mPLAY->mWorldInfo.mWaterRainHeavenStart = j;
		mGDATA->mZONE.ChangePresentMovingZone(1);
		sprintf(tString02, "%d %s", v636, mMESSAGE->Return(2439));
		mBOARDUI->Set(2, 4, tString02, aEmptyChar);
		bprintf(tString02);
		mBASICUI->Insert1(2440);
		return;
	case 781:
		CopyMemory(&j, tData, 4);
		mPLAY->mWorldInfo.mWaterRainHeavenStart = j;
		mGDATA->mZONE.ChangePresentMovingZone(2);
		mPLAY->mWorldInfo.mWaterRainHeavenState = -1;
		mBOARDUI->Set(2, 4, mMESSAGE->Return(2441), aEmptyChar);
		mBASICUI->Insert1(2441);
		return;
	case 782:
		CopyMemory(&tTribe, tData, 4);
		CopyMemory(&j, &tData[4], 4);
		mPLAY->mWorldInfo.mWaterRainHeavenState = tTribe;
		mPLAY->mWorldInfo.mWaterRainHeavenStart = j;
		if (tTribe == -1)
		{
			sprintf(tString02, "%s", mMESSAGE->Return(2447));
		}
		else
		{
			sprintf(tString02, "[ %s ] %s", mMESSAGE->Return(mPLAY->mWorldInfo.mWaterRainHeavenState + 2685), mMESSAGE->Return(2442));
		}
		mBOARDUI->Set(2, 4, tString02, aEmptyChar);
		bprintf(tString02);
		if (mMYINFO->mPresentZoneNumber == 324)
		{
			if (mMYINFO->mUseAvatar.aTribe == mPLAY->mWorldInfo.mWaterRainHeavenState || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(mPLAY->mWorldInfo.mWaterRainHeavenState))
			{
				mBASICUI->Insert1(2446);
			}
			else
			{
				mBASICUI->Insert1(2446);
			}
		}
		return;
	case 784:
		CopyMemory(&j, tData, 4);
		mPLAY->mWorldInfo.mWaterRainHeavenStart = j;
		mBOARDUI->Set(2, 4, mMESSAGE->Return(2445), aEmptyChar);
		mBASICUI->Insert1(2445);
		if (mMYINFO->mPresentZoneNumber == 324)
		{
			mBASICUI->Insert1(2446);
		}
		return;
	case 785:
		CopyMemory(&j, tData, 4);
		mPLAY->mWorldInfo.mWaterRainHeavenStart = j;
		if (mMYINFO->mPresentZoneNumber == 324)
		{
			mPLAY->ReturnToBonSung(0);
			mGDATA->mZONE.ChangePresentMovingZone(1);
		}
		return;
	case 786:
		CopyMemory(&j, &tData[4], 4);
		mPLAY->mWorldInfo.mWaterRainHeavenState = -1;
		mPLAY->mWorldInfo.mWaterRainHeavenStart = j;
		return;
	case 788:
		CopyMemory(&hIndex, tData, 4);
		sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(2462));
		bprintf(tString02);
		return;
	case 789:
		CopyMemory(&hIndex, tData, 4);
		sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(2502));
		bprintf(tString02);
		return;
	case 790:
		CopyMemory(&hIndex, tData, 4);
		sprintf(tString02, "%s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(2463));
		bprintf(tString02);
		return;
	case 791:
		CopyMemory(&hIndex, tData, 4);
		CopyMemory(&tTribe, &tData[4], 4);
		CopyMemory(tAvatarName, &tData[8], MAX_AVATAR_NAME_LENGTH);
		sprintf(tString02, "%s %s %s %s %s %s", mZONENAME->Return(hIndex), mMESSAGE->Return(2459), mMESSAGE->Return(tTribe + 75), mMESSAGE->Return(2460), tAvatarName, mMESSAGE->Return(2461));
		mBOARDUI->Set(2, 1, tString02, aEmptyChar);
		bprintf(tString02);
		return;
	case 792:
		CopyMemory(&hIndex, tData, 4);
		CopyMemory(&mIndex, &tData[4], 4);
		tMONSTER_INFO = mMONSTER->Search(mIndex);
		if (tMONSTER_INFO)
		{
			sprintf(tString02, mMESSAGE->Return(2714), tMONSTER_INFO->mName);
			sprintf(tString01, "%s %s", mZONENAME->Return(hIndex), tString02);
			mBASICUI->Insert1(tString01);
		}
		return;
	case 793:
		CopyMemory(&hIndex, tData, 4);
		CopyMemory(&mIndex, &tData[4], 4);
		tMONSTER_INFO = mMONSTER->Search(mIndex);
		if (tMONSTER_INFO)
		{
			sprintf(tString02, mMESSAGE->Return(2715), tMONSTER_INFO->mName);
			sprintf(tString01, "%s %s", mZONENAME->Return(hIndex), tString02);
			mBASICUI->Insert1(tString01);
		}
		return;
	case 794:
		CopyMemory(&hIndex, tData, 4);
		CopyMemory(&mIndex, &tData[4], 4);
		tMONSTER_INFO = mMONSTER->Search(mIndex);
		if (tMONSTER_INFO)
		{
			sprintf(tString02, mMESSAGE->Return(2716), tMONSTER_INFO->mName);
			sprintf(tString01, "%s %s", mZONENAME->Return(hIndex), tString02);
			mBASICUI->Insert1(tString01);
		}
		return;
	case 795:
		CopyMemory(&tTribe, tData, 4);
		CopyMemory(tAvatarName, &tData[4], MAX_AVATAR_NAME_LENGTH);
		CopyMemory(&v663, &tData[4 + MAX_AVATAR_NAME_LENGTH], 4);
		sprintf(tString02, mMESSAGE->Return(2576), v663);
		sprintf(tString01, "%s %s%s", mMESSAGE->Return(tTribe + 1672), tAvatarName, tString02);
		mBASICUI->Insert1(tString01);
		return;
	}
}

void W_049_TYPE_BATTLE_INFO()
{
	char tString[1000];
	ZCRECV(049_TYPE_BATTLE_INFO);

	mMYINFO->mLevelBattle49TypeRemainTime = r->tRemainTime / 2;
	bcsprintf(1, "[%d] %s", mMYINFO->mLevelBattle49TypeRemainTime, mMESSAGE->Return(843));
	mMYINFO->mLevelBattle49TypeInfo[0] = r->tTribeUserNum[0];
	mMYINFO->mLevelBattle49TypeInfo[1] = r->tTribeUserNum[1];
	mMYINFO->mLevelBattle49TypeInfo[2] = r->tTribeUserNum[2];
	mMYINFO->mLevelBattle49TypeInfo[3] = r->tTribeUserNum[3];
#ifdef LNW33
	mWebUI.callJSFormat("setUITimer(%d)", mMYINFO->mLevelBattle49TypeRemainTime);
#endif
}

void W_051_TYPE_BATTLE_INFO()
{
	char tString01[500];
	char tString02[500];
	ZCRECV(051_TYPE_BATTLE_INFO);

	strcpy(tString01, aEmptyChar);
	sprintf(tString02, "[%s] %s ", mMESSAGE->Return(75), r->tExistStone[0] == 1 ? mMESSAGE->Return(240) : mMESSAGE->Return(241));
	strcat(tString01, tString02);
	sprintf(tString02, "[%s] %s ", mMESSAGE->Return(76), r->tExistStone[1] == 1 ? mMESSAGE->Return(240) : mMESSAGE->Return(241));
	strcat(tString01, tString02);
	sprintf(tString02, "[%s] %s ", mMESSAGE->Return(77), r->tExistStone[2] == 1 ? mMESSAGE->Return(240) : mMESSAGE->Return(241));
	strcat(tString01, tString02);
	if (mMYINFO->mPresentZoneNumber > 153)
	{
		sprintf(tString02, "[%s] %s ", mMESSAGE->Return(78), r->tExistStone[3] == 1 ? mMESSAGE->Return(240) : mMESSAGE->Return(241));
		strcat(tString01, tString02);
	}
	mBASICUI->Insert1(tString01, 1);
	if (!r->tExistStone[mMYINFO->mUseAvatar.aTribe])
		mPLAY->ReturnToBonSung(0);
}

void W_GM_COMMAND_INFO()
{
	ZCRECV(GM_COMMAND_INFO);
	if (r->tSort == 1)
	{
		int tZoneNumber;
		CopyMemory(&tZoneNumber, r->tGMData, 4);
		mBASICUI->Insert1(mZONENAME->Return(tZoneNumber));
	}
	else if (r->tSort == 2)
	{
		CopyMemory(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation, r->tGMData, 12);
	}
}

void W_RETURN_TO_AUTO_ZONE()
{
	mPLAY->ReturnToZone037();
}

typedef struct {

} ZC_CHECK_N_PROTECT_1;
#define ZCP_CHECK_N_PROTECT_1   99
#define ZCS_CHECK_N_PROTECT_1   521
void W_CHECK_N_PROTECT_1()
{
	//int v0; // [esp+0h] [ebp-60Ch]
	//int v1; // [esp+4h] [ebp-608h]
	//DWORD v2; // [esp+Ch] [ebp-600h]
	//char v3[4]; // [esp+10h] [ebp-5FCh] BYREF
	//char tString[1004]; // [esp+14h] [ebp-5F8h] BYREF
	//int v5; // [esp+400h] [ebp-20Ch] BYREF
	//_DWORD v6[129]; // [esp+404h] [ebp-208h] BYREF
	//
	//v5 = 512;
	//CopyMemory(&v5, &mNETWORK->mBuffer[1], 4);
	//CopyMemory(v6, &mNETWORK->mBuffer[5], 512);
	//CopyMemory(v3, &mNETWORK->mBuffer[517], 4);
	//v1 = v5;
	//if (dword_7CA078 || XingCodeX3(&dword_7CA078, 6))
	//{
	//    if (dword_7CA078)
	//    {
	//        v0 = dword_7CA078(v6, v1, NPGameMonCallback, 0);
	//    }
	//    else
	//    {
	//        SetLastError(3759735069u);
	//        v0 = 0;
	//    }
	//}
	//else
	//{
	//    v0 = 0;
	//}
	//if (!v0)
	//{
	//    v2 = GetLastError();
	//    sprintf(tString, "XIGN_Error : (%08X)]", v2);
	//    mUTIL->WRITE_FOR_LOG(tString);
	//    mApp->hAbortProgram = 1;
	//}
}

void W_194_TYPE_BATTLE_INFO()
{
	char tString[1000];
	ZCRECV(194_TYPE_BATTLE_INFO);

	//--mMYINFO->mZone194BattleRemainTime;

	mMYINFO->mZone194BattleRemainTime = r->tRemainTime / 2;

	sprintf(tString, "%s [%d]%s", mZONENAME->Return(194), mMYINFO->mZone194BattleRemainTime, mMESSAGE->Return(843));
	mBASICUI->Insert1(tString, 1);
	mMYINFO->mZone194BattleInfo[0] = r->tBattleInfo[0];
	mMYINFO->mZone194BattleInfo[1] = r->tBattleInfo[1];
	mMYINFO->mZone194BattleInfo[2] = r->tBattleInfo[2];
	mMYINFO->mZone194BattleInfo[3] = r->tBattleInfo[3];

#ifdef LNW33
	mWebUI.callJSFormat("setUITimer(%d)", mMYINFO->mZone194BattleRemainTime);
#endif
}

void W_FFA_TYPE_BATTLE_INFO()
{
	char tString[1000];
	ZCRECV(FFA_TYPE_BATTLE_INFO);

	mMYINFO->mZone335BattleRemainTime = r->tRemainTime / 2;

	if (mMYINFO->mZone335BattleRemainTime > 0)
	{
		sprintf(tString, "%s [%d]%s", mZONENAME->Return(FFAMAPNUM), mMYINFO->mZone335BattleRemainTime, mMESSAGE->Return(843));
		mBASICUI->Insert1(tString, 1);

		mWebUI.callJSFormat("setUITimer(%d)", mMYINFO->mZone335BattleRemainTime);
	}
}

void W_194_TYPE_BATTLE_COUNTDOWN()
{
	ZCRECV(194_TYPE_BATTLE_COUNTDOWN);
	char tString[1000];

	sprintf(tString, "%s [%d]%s", mZONENAME->Return(194), r->tRemainTime, mMESSAGE->Return(857));
	mBASICUI->Insert1(tString, 3);
}

void W_335_TYPE_BATTLE_COUNTDOWN()
{
	ZCRECV(335_TYPE_BATTLE_COUNTDOWN);
	char tString[1000];

	sprintf(tString, "%s [%d]%s", mZONENAME->Return(335), r->tRemainTime, mMESSAGE->Return(857));
	mBASICUI->Insert1(tString, 3);
}

void W_ANIMAL_STATE_RECV()
{
	ZCRECV(ANIMAL_STATE_RECV);

	int idx = 0;
	int tActivity, tExp;

	switch (r->tSort)
	{
	case 1:
		mMYINFO->mUseAvatar.aAnimalIndex = r->tValue;
		return;
	case 2:
		mMYINFO->mUseAvatar.aAnimalIndex = -1;
		return;
	case 3:
		mMYINFO->mUseAvatar.aAnimalIndex += 10;
		return;
	case 4:
		mMYINFO->mUseAvatar.aAnimalIndex -= 10;
		return;
	case 5:
		if (r->tValue != 0)
		{
			mMYINFO->mUseAvatar.aAnimal[mMYINFO->mUseAvatar.aAnimalIndex] = 0;
			mMYINFO->mUseAvatar.aAnimalExpActivity[mMYINFO->mUseAvatar.aAnimalIndex] = 0;
			mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex] = 0;
			mMYINFO->mUseAvatar.aAnimalIndex = -1;

			mMYINFO->mUseAvatar.aKillOtherTribe += 250;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe += 250;
			mBASICUI->Insert1(1511);
		}
		else
		{
			mBASICUI->Insert1(117);
		}
		return;
	case 6://Convert Mount Attribute
		if (!r->tValue)
		{
			mBASICUI->Insert1(2166);
			return;
		}
		if (mMYINFO->mUseAvatar.aAnimalIndex < 0 || mMYINFO->mUseAvatar.aAnimalIndex > MAX_AVATAR_ANIMAL_NUM2)
		{
			return;
		}
		mBASICUI->Insert1(2165);

		idx = mMYINFO->mUseAvatar.aAnimalIndex % MAX_AVATAR_ANIMAL_NUM;
		mUTIL->GetAnimalExpActivity(mMYINFO->mUseAvatar.aAnimalExpActivity[idx], &tActivity, &tExp);
		mUTIL->SetAnimalExpActivity(tActivity, 0, &mMYINFO->mUseAvatar.aAnimalExpActivity[idx]);

		break;
	case 7: //Delete Mount Attribute
		if (mMYINFO->mUseAvatar.aAnimalIndex < 0 || mMYINFO->mUseAvatar.aAnimalIndex > MAX_AVATAR_ANIMAL_NUM2)
			return;
		mBASICUI->Insert1(2213);

		idx = mMYINFO->mUseAvatar.aAnimalIndex % MAX_AVATAR_ANIMAL_NUM;
		break;

	case 8:
		if (mMYINFO->mUseAvatar.aAnimalIndex < 0 || mMYINFO->mUseAvatar.aAnimalIndex > MAX_AVATAR_ANIMAL_NUM2)
			return;

		mBASICUI->Insert1(2181);

		idx = mMYINFO->mUseAvatar.aAnimalIndex % MAX_AVATAR_ANIMAL_NUM;
		break;

#ifndef LNW33
	case 120:

		mMYINFO->mUseAvatar.aKillOtherTribe -= 500;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= 500;
		if (r->tValue > 0)
		{
			float tCoord[3] = { 0 }, tYAngle[3] = { 0 };
			mPLAY->mAVATAR_OBJECT[0].mEffect2[1].Valid = TRUE;
			mPLAY->mAVATAR_OBJECT[0].mEffect2[1].Frame = 0.0f;
			tCoord[0] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0];
			tCoord[1] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1];
			tCoord[2] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2];
			tYAngle[0] = 0.0f;
			tYAngle[1] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFront;
			tYAngle[2] = 0.0f;
			DisplayMObject5(207, 1, 1.0f, tCoord, tYAngle, 0);
			GSOUND::Play3(&mGDATA->mSOUND_05[361], mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
			mMYINFO->mUseAvatar.aAnimal[mMYINFO->mUseAvatar.aAnimalIndex % 10] = r->tValue;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber = r->tValue;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
			if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue > mFACTOR->GetMaxLife())
				mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = mFACTOR->GetMaxLife();
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
			if (mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue > mFACTOR->GetMaxMana())
				mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue = mFACTOR->GetMaxMana();
			mBASICUI->Insert1("[SYSTEM] Mount Rank UP succeeded!!!");
		}
		else
		{
			mBASICUI->Insert1("[SYSTEM] Mount Rank UP failed!!!");
		}

		return;

#endif
	default: return;
	}


	mMYINFO->mUseAvatar.aAnimalPower[idx] = r->tValue;

	mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
	if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue > mFACTOR->GetMaxLife())
		mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = mFACTOR->GetMaxLife();
	mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
	if (mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue > mFACTOR->GetMaxMana())
		mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue = mFACTOR->GetMaxMana();
	}

void W_267_TYPE_BATTLE_INFO()
{
	char tString[1000] = { 0 };
	ZCRECV(267_TYPE_BATTLE_INFO);

	mMYINFO->m267TypeRemainTime = r->tRemainTime / 2;
	if (mMYINFO->m267TypeRemainTime > 0) {
		sprintf(tString, "[%d]%s", mMYINFO->m267TypeRemainTime, mMESSAGE->Return(843));
		mBASICUI->Insert1(tString, 1);
	}
	mMYINFO->m267TypeInfo[0] = r->tBattleInfo[0];
	mMYINFO->m267TypeInfo[1] = r->tBattleInfo[1];
	mMYINFO->m267TypeInfo[2] = r->tBattleInfo[2];
	mMYINFO->m267TypeInfo[3] = r->tBattleInfo[3];
#ifdef LNW33
	mWebUI.callJSFormat("setUITimer(%d)", mMYINFO->m267TypeRemainTime);
#endif
}

void W_241_TYPE_BATTLE_INFO()
{
	char tString[1000] = { 0 };
	ZCRECV(241_TYPE_BATTLE_INFO);

	sprintf(tString, "[%d]%s", r->tRemainTime / 2, mMESSAGE->Return(843));
	mBASICUI->Insert1(tString, 1);
}

void W_MAKE_PET_RECV()
{
	ZCRECV(MAKE_PET_RECV);

	if (!r->tResult)
	{
		GSOUND::Play(&mGDATA->mSOUND_05[303], 0, 100, 1);
		wSetInvTValue(mNPCUI->nPage[0], mNPCUI->nIndex[0], r->tValue);
		mBASICUI->Insert1(1304);
#ifdef LNW33
		mWebUI.callJS("UIItemEffect('Success')");
#endif
	}
#ifdef USE_MATS_999
	else if (r->tResult == 10)
	{
		GSOUND::Play(&mGDATA->mSOUND_05[303], 0, 100, 1);
		wSetInvTValue(mNPCUI->nPage[0], mNPCUI->nIndex[0], r->tValue);
		mBASICUI->Insert1(1304);
		NpcInvToCharInvDecrease(3);
	}
#endif
#ifdef LNW33
	else if (r->tResult == 1000)//CRAFT PET Failed-Destroy
	{
		GSOUND::Play(&mGDATA->mSOUND_05[83], 0, 100, 1);
		mBASICUI->Insert1(224);
		NpcInvToCharInvDecrease(3);
		mWebUI.callJS("UIItemEffect('Fail')");
	}
	else if (r->tResult == 10000)//CRAFT PET Success
	{
		GSOUND::Play(&mGDATA->mSOUND_05[303], 0, 100, 1);
		wSetInvTValue(mNPCUI->nPage[0], mNPCUI->nIndex[0], r->tValue);
		mBASICUI->Insert1(1304);
		NpcInvToCharInvDecrease(3);
		mWebUI.callJS("UIItemEffect('Success')");
	}
#endif
	mMYINFO->mCheckSendItemPacket = 0;
	mNPCUI->nPage[0] = -1;
	mNPCUI->nPage[1] = -1;
	mNPCUI->nPage[2] = -1;
	mNPCUI->nPage[3] = -1;
}

void W_DESTROY_ITEM_RECV()
{
	ZCRECV(DESTROY_ITEM_RECV);

	if (r->tResult)
	{
		if (r->tResult == 1)
		{
			mBASICUI->Insert1(1912);
		}
	}
	else
	{
		mMYINFO->mCheckSendItemPacket = 0;
		GSOUND::Play(&mGDATA->mSOUND_05[368], 0, 100, 1);
		mMYINFO->mUseAvatar.aMoney += r->tMoney;
		CopyMemory(wInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]], r->tValue, sizeof(r->tValue));
		mNPCUI->nPage[0] = -1;
		mBASICUI->Insert1(1305);
	}
}

void W_270_TYPE_BATTLE_INFO()
{
	char tString[1000];
	ZCRECV(270_TYPE_BATTLE_INFO);

	switch (r->tSort)
	{
	case 1:
		bcsprintf(2, "[%d]%s", r->tRemainTime, mMESSAGE->Return(1351));
		GSOUND::Play(&mGDATA->mSOUND_05[372], 0, 100, 1);
		break;
	case 2:
		if (r->tRemainTime <= 0)
		{
			mNETWORK->CLOSE();
			mMAIN->mMainMode = 2;
			mMAIN->mSubMode = 0;
			mMAIN->mTicks = 0;
		}
		else
		{
			bcsprintf(2, "[%d]%s", r->tRemainTime, mMESSAGE->Return(1350));
			GSOUND::Play(&mGDATA->mSOUND_05[372], 0, 100, 1);
		}
		break;
	case 3:
		bcsprintf(2, "[%d]%s", r->tRemainTime, mMESSAGE->Return(1394));
		break;
	}
}

void W_COSTUME_STATE_RECV()
{
	int i;
	ZCRECV(COSTUME_STATE_RECV);
	switch (r->tValue01)
	{
	case 1:
		if (!r->tValue00)
			mMYINFO->mUseAvatar.aCostumeIndex = r->tValue02;
		break;
	case 2:
		if (!r->tValue00)
			mMYINFO->mUseAvatar.aCostumeIndex = -1;
		break;
	case 3:
		if (!r->tValue00)
			mMYINFO->mUseAvatar.aCostumeIndex += 10;
		break;
	case 4:
		if (!r->tValue00)
			mMYINFO->mUseAvatar.aCostumeIndex -= 10;
		break;
	case 5:
		if (r->tValue00)
		{
			if (r->tValue00 == 1)
			{
				GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 1);
				mBASICUI->Insert1(15158);
			}
			else if (r->tValue00 == 2)
			{
				GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 1);
				mBASICUI->Insert1(117);
			}
		}
		else
		{
			if (IsRentItem(mMYINFO->mUseAvatar.aCostume[r->tValue02]))
			{
				mMYINFO->mUseAvatar.aInvenExpireDate[r->tValue03][r->tValue04] = mMYINFO->mUseAvatar.aCostumeExpireDate[r->tValue02];
			} 
			mMYINFO->mUseAvatar.aCostume[r->tValue02] = 0;
			mMYINFO->mUseAvatar.aCostumeDate[r->tValue02] = 0;
			mMYINFO->mUseAvatar.aCostumeExpireDate[r->tValue02] = 0;
			mMYINFO->mUseAvatar.aCostumeIndex = -1;
			for (i = r->tValue02; i < 9; ++i)
			{
				mMYINFO->mUseAvatar.aCostume[i] = mMYINFO->mUseAvatar.aCostume[i + 1];
				mMYINFO->mUseAvatar.aCostumeDate[i] = mMYINFO->mUseAvatar.aCostumeDate[i + 1];
				mMYINFO->mUseAvatar.aCostumeExpireDate[i] = mMYINFO->mUseAvatar.aCostumeExpireDate[i + 1];
			}
			mMYINFO->mUseAvatar.aCostume[9] = 0;
			mMYINFO->mUseAvatar.aCostumeDate[9] = 0;
			mMYINFO->mUseAvatar.aCostumeExpireDate[9] = 0;
			mMYINFO->mUseAvatar.aInventory[r->tValue03][r->tValue04][0] = r->tValue06;
			mMYINFO->mUseAvatar.aInventory[r->tValue03][r->tValue04][1] = r->tValue05 % 8;
			mMYINFO->mUseAvatar.aInventory[r->tValue03][r->tValue04][2] = r->tValue05 / 8;
			mMYINFO->mUseAvatar.aInventory[r->tValue03][r->tValue04][3] = 0;
#ifndef USE_ENCHANT_COSTUME
			mMYINFO->mUseAvatar.aInventory[r->tValue03][r->tValue04][4] = 0;
#else
			mMYINFO->mUseAvatar.aInventory[r->tValue03][r->tValue04][4] = r->tValue07;
#endif
			mMYINFO->mUseAvatar.aInventory[r->tValue03][r->tValue04][5] = 0;
			GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 1);
			mBASICUI->Insert1(1519);
		}
		break;
	}
}

void W_GET_CASH_ITEM_INFO_RECV()
{
	int m;
	int l;
	int k;
	int j;
	int i;
	int v5[3] = { 0 };
	int v6;
	int v8[4] = { 0 };
	ITEM_INFO* v9;
	int v10[10] = { 0 };

	v8[3] = -1;
	ZCRECV(GET_CASH_ITEM_INFO_RECV);
	mNPCUI->mCashVersion = r->tVersion;
	CopyMemory(mNPCUI->mCashItem, r->tCashItemInfo, sizeof(r->tCashItemInfo));
	if (r->tResult)
	{
		mNPCUI->mResetCashItemInfo = 1;
	}
	else
	{
		memset(mNPCUI->mCashShow, -1, sizeof(mNPCUI->mCashShow));
		v8[0] = 0;
		v8[1] = 0;
		v8[2] = 0;
		v5[0] = 0;
		v5[1] = 0;
		v5[2] = 0;
		v6 = 0;
		v10[0] = 9;//9;
		v10[1] = 9;//9;
		v10[2] = 9;//7;
		v10[3] = 9;//7;
		v10[4] = 9;//9;
		v10[5] = 9;//7;
		v10[6] = 9;//7;
		v10[7] = 9;//7;
		v10[8] = 9;//7;
		v10[9] = 9;//7;

		for (i = 0; i < MAX_PRE_TRIBE; i++)
		{
			for (j = 0; j < MAX_CASH_PAGE; j++)
			{
				for (k = 0; k < MAX_CASH_ITEM_PER_PAGE; k++)
				{
					v9 = mITEM->Search(mNPCUI->mCashItem[2][j][k][1]);
					if (v9)
					{
						v6 = v9->iEquipInfo[0];
						if (v6 == 1 || v6 == i + 2)
						{
							mNPCUI->mCashShow[i][v8[i]][v5[i]][0] = mNPCUI->mCashItem[2][j][k][0];
							mNPCUI->mCashShow[i][v8[i]][v5[i]][1] = mNPCUI->mCashItem[2][j][k][1];
							mNPCUI->mCashShow[i][v8[i]][v5[i]][2] = mNPCUI->mCashItem[2][j][k][2];
							mNPCUI->mCashShow[i][v8[i]][v5[i]][3] = mNPCUI->mCashItem[2][j][k][3];
							v5[i]++;
							if (v5[i] > v10[v8[i]])
							{
								v5[i] = 0;
								v8[i]++;
							}
						}
					}
				}
			}
		}
		for (l = 0; l < 4; l++)
		{
			mNPCUI->mCashSellCount[l] = 1;
			if (l != 2)
			{
				for (m = 0; m < 10; m++)
				{
					if (mNPCUI->mCashItem[l][m][0][0] > 0)
						mNPCUI->mCashSellCount[l] = m + 1;
				}
			}
		}
		mNPCUI->mValidCashItemInfo = 1;
	}
}

void W_UPDATE_CASH_ITEM_INFO()
{
	mNPCUI->mResetCashItemInfo = 1;
	mNPCUI->mValidCashItemInfo = 0;
	if (mNPCUI->mActive && mNPCUI->nWorkIdx == 21)
	{
		mTRANSFER->T_GET_CASH_ITEM_INFO_SEND();
		mNPCUI->mResetCashItemInfo = 0;
		mNPCUI->OffForClickNPC();
		if (mCBOXUI->mActive && mCBOXUI->mIndex == 28)
			mCBOXUI->Off();
	}
}

void W_GET_ZONE_CONNECT_USER_RECV()
{
	ZCRECV(GET_ZONE_CONNECT_USER_RECV);
	if (r->tZoneNumber >= 1 && r->tZoneNumber <= 351)
		mPLAY->mConnectedUser[r->tZoneNumber] = r->tConnectedUser;
}

void W_SKY_UP_ITEM_RECV()
{
	ITEM_INFO* v6;
	ZCRECV(SKY_UP_ITEM_RECV);

	if (r->tResult < 0 || r->tResult > 2)
		return;

	int npcMat1 = mNPCUI->uInv[NPC_MAT1][0];
	ITEM_FACTOR_FOR_CLIENT* npcEquip0 = (ITEM_FACTOR_FOR_CLIENT*)&mNPCUI->uInv[NPC_ITEM0][0];

	mMYINFO->mCheckSendItemPacket = 0;

	if (r->tResult == 0 || r->tResult == 1)
	{
		v6 = mITEM->Search(mNPCUI->uInv[0][0]);
		if (!v6)
			return;
		switch (v6->iSort)
		{
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
			GSOUND::Play(&mGDATA->mSOUND_05[303 + (r->tResult * 2)], 0, 100, 1);//303, 305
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
			GSOUND::Play(&mGDATA->mSOUND_05[302 + (r->tResult * 2)], 0, 100, 1);//302, 304
			break;
		}
	}

	switch (r->tResult)
	{
	case 0:
		mMYINFO->mUseAvatar.aMoney -= r->tCost;
		wSetInvTValue(mNPCUI->nPage[0], mNPCUI->nIndex[0], r->tValue);
		wSetInvSockNInv(0);
		NpcInvToCharInvDecrease(1);
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		mBASICUI->Insert1(222);
		break;
	case 1:
		mMYINFO->mUseAvatar.aMoney -= r->tCost;
		wSetInvTValue(mNPCUI->nPage[0], mNPCUI->nIndex[0], r->tValue);
		wSetInvSockNInv(0);
		NpcInvToCharInvDecrease(1);
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		mBASICUI->Insert1(1645);
		break;
	case 2:
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = mNPCUI->uInv[1][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = mNPCUI->uInv[1][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = mNPCUI->uInv[1][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][3] += mNPCUI->uInv[1][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][4] = mNPCUI->uInv[1][4];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][5] = mNPCUI->uInv[1][5];
		wSetInvSockNInv(0);
		wSetInvSockNInv(1);
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		mBASICUI->Insert1(1645);
		break;
	}
}

void W_CONTINUE_SKILL_STAT_RECV()
{
	//char v0[4];
	//CopyMemory(v0, &mNETWORK->mBuffer[1], 4);
}

void W_CONTINUE_SKILL_USE_RECV()
{
	ZCRECV(CONTINUE_SKILL_USE_RECV);
	if (!r->tValue)
	{
		mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue = 0;
		mMYINFO->bIsUseContinueSkill = 1;
	}
}

void W_DICE_BATTLE_RECV()
{
	ZCRECV(DICE_BATTLE_RECV);

	mNPCUI->mDiceBetValue = r->tValue00;
	mNPCUI->unkC7 = r->tValue01;
	mNPCUI->unkC8 = r->tValue02;
	mNPCUI->mDiceState = 4;
	mNPCUI->unkC9 = timeGetTime();
	if (mNPCUI->mDiceBetValue == -1)
	{
		GSOUND::Play(&mGDATA->mSOUND_05[150], 0, 100, 1);
	}
	else if (mNPCUI->mDiceBetValue == 1)
	{
		GSOUND::Play(&mGDATA->mSOUND_05[151], 0, 100, 1);
	}
}

void W_297_TYPE_REMAIN_INFO()
{
	char tString[1000];

	ZCRECV(297_TYPE_REMAIN_INFO);
	if (r->tValue00)
	{
		if (r->tValue00 == 1)
		{
			if (r->tValue01 <= 1)
			{
				bcsprintf(1, "[%d]%s", r->tValue02, mMESSAGE->Return(316));
			}
			else
			{
				bcsprintf(1, "[%d]%s", r->tValue01, mMESSAGE->Return(1479));
			}
		}
	}
	else if (r->tValue02 > 0)
	{
		bcsprintf(1, "[%d]%s", r->tValue02, mMESSAGE->Return(1839));
	}
}

void W_297_TYPE_REMAIN_MONSTER_INFO()
{
	ZCRECV(297_TYPE_REMAIN_MONSTER_INFO);
	mMYINFO->mZone297TypeMonsterInfo[0] = r->tMonsterNum[0];
	mMYINFO->mZone297TypeMonsterInfo[1] = r->tMonsterNum[1];
	mMYINFO->mZone297TypeMonsterInfo[2] = r->tMonsterNum[2];
	mMYINFO->mZone297TypeMonsterInfo[3] = r->tMonsterNum[3];
}

void W_SOCKET_ITEM_RECV()
{
	ZCRECV(SOCKET_ITEM_RECV);

	int v27 = r->tSort / 100;
	int npcMat1 = mNPCUI->uInv[NPC_MAT1][0];
	ITEM_FACTOR_FOR_CLIENT* npcEquip0 = (ITEM_FACTOR_FOR_CLIENT*)&mNPCUI->uInv[NPC_ITEM0][0];

	mMYINFO->mCheckSendItemPacket = 0;
	switch (r->tSort % 100)
	{
	case 1:
		switch (r->tResult)
		{
		case 1:
		case 2:
			mBASICUI->Insert1(mMESSAGE->Return(1771));
			break;
		case 3:
			mBASICUI->Insert1(mMESSAGE->Return(214));
			break;
		case 0:
			mMYINFO->mUseAvatar.aMoney -= 100000000;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] = mNPCUI->uInv[0][3];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = r->tValue[0];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = r->tValue[1];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = r->tValue[2];
			mNPCUI->nPage[0] = -1;
			mNPCUI->nPage[1] = -1;
			mBASICUI->Insert1(mMESSAGE->Return(v27 + 1771));
			break;
		}
		break;
	case 2:
		if (r->tResult == 1)
			goto LABEL_11;
		if (r->tResult != 2)
		{
			if (r->tResult)
				goto LABEL_34;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] = mNPCUI->uInv[0][3];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = r->tValue[0];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = r->tValue[1];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = r->tValue[2];
			mNPCUI->nPage[0] = -1;
			mNPCUI->nPage[1] = -1;
			mBASICUI->Insert1(mMESSAGE->Return(1779));
			break;
		}
		mBASICUI->Insert1(mMESSAGE->Return(1777));
		break;
	case 3:
		switch (r->tResult)
		{
		case 1:
		LABEL_11:
			mBASICUI->Insert1(mMESSAGE->Return(1778));
			break;
		case 2:
			mBASICUI->Insert1(mMESSAGE->Return(1780));
			break;
		case 3:
			mBASICUI->Insert1(mMESSAGE->Return(1799));
			break;
		default:
			if (r->tResult)
				goto LABEL_34;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] = mNPCUI->uInv[0][3];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = r->tValue[0];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = r->tValue[1];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = r->tValue[2];
			mNPCUI->nPage[0] = -1;
			mNPCUI->nPage[1] = -1;
			mBASICUI->Insert1(mMESSAGE->Return(1781));
		}
		break;
	case 4:
		switch (r->tResult)
		{
		case 1:
			mBASICUI->Insert1(mMESSAGE->Return(1782));
			break;
		case 2:
			mBASICUI->Insert1(mMESSAGE->Return(1783));
			break;
		case 3:
			mBASICUI->Insert1(mMESSAGE->Return(1802));
			break;
		default:
			if (r->tResult)
			{
			LABEL_34:
				mBASICUI->Insert1(mMESSAGE->Return(223));
			}
			else
			{
				mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
				mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
				mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
				mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] = mNPCUI->uInv[0][3];
				mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
				mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
				mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = r->tValue[0];
				mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = r->tValue[1];
				mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = r->tValue[2];
				mNPCUI->nPage[0] = -1;
				mNPCUI->nPage[1] = -1;
				mBASICUI->Insert1(mMESSAGE->Return(1784));
			}
			break;
		}
		break;
	}
}

void W_MULTI_ITEM_CREATE_RECV();

void W_PCROOM_PET_RECV()
{
	ZCRECV(PCROOM_PET_RECV);
	if (r->tResult)
	{
		if (r->tResult == 1)
		{
			mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][0] = r->iIndex;
			mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][1] = r->tXY % 8;
			mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][2] = r->tXY / 8;
			mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
			mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][4] = r->tValue;
			mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
			mBASICUI->Insert1(1911);
		}
		else if (r->tResult == 2)
		{
			mBASICUI->Insert1(117);
		}
	}
}

void W_ONLINE_EVENT_RECV()
{
	int tDay;
	int tDataIndex;
	char tString[1000];
	ZCRECV(ONLINE_EVENT_RECV);
	switch (r->tResult)
	{
	case -1:
		mMYINFO->mUseAvatar.aPlayOnlineTime = r->tPlayOnlineTime;
		mMYINFO->mUseAvatar.aPlayOnlineTime2 = r->tPlayOnlineTime2;
		mMYINFO->CheckPlayOnlineTime();
		mBASICUI->Insert1(2659);
		break;
	case 1:
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][0] = r->iIndex;
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][1] = r->tXY % 8;
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][2] = r->tXY / 8;
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
		mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
		mMYINFO->mUseAvatar.aPlayOnlineTime = r->tPlayOnlineTime;
		mMYINFO->mUseAvatar.aPlayOnlineTime2 = r->tPlayOnlineTime2;
		mMYINFO->CheckPlayOnlineTime();
		mBASICUI->Insert1(2901);
		break;
	case 2:
		mBASICUI->Insert1(598);
		break;
	case 3:
		mMYINFO->mUseAvatar.aPlayOnlineTime = r->tPlayOnlineTime;
		mMYINFO->mUseAvatar.aPlayOnlineTime2 = r->tPlayOnlineTime2;
		mMYINFO->CheckPlayOnlineTime();
		tDay = (r->iIndex % 100);
		tDataIndex = 0;
		switch (tDay / 100)
		{
		case 0:
			tDataIndex = 2647;
			break;
		case 1:
			tDataIndex = 2646;
			break;
		case 2:
			tDataIndex = 2645;
			break;
		case 3:
			tDataIndex = 2644;
			break;
		default:
			break;
		}
		sprintf(tString, "%s%s %d%s", mMESSAGE->Return(2532), mMESSAGE->Return(tDataIndex), -tDay, mMESSAGE->Return(2648));
		mBASICUI->Insert1(tString);
		break;
	case 4:
		mBASICUI->Insert1(1257);
		break;
	default:
		return;
	}
}

void W_SET_HOTKEY_INVENTORY_RECV()
{
	ZCRECV(SET_HOTKEY_INVENTORY_RECV);
	mMYINFO->mUseAvatar.aHotKey[r->tPage2][r->tIndex2][0] = r->tValue0;
	mMYINFO->mUseAvatar.aHotKey[r->tPage2][r->tIndex2][1] = r->tValue1;
	mMYINFO->mUseAvatar.aHotKey[r->tPage2][r->tIndex2][2] = r->tValue2;
	mMYINFO->mUseAvatar.aInventory[r->tPage1][r->tIndex1][0] = 0;
	mMYINFO->mUseAvatar.aInventory[r->tPage1][r->tIndex1][1] = 0;
	mMYINFO->mUseAvatar.aInventory[r->tPage1][r->tIndex1][2] = 0;
	mMYINFO->mUseAvatar.aInventory[r->tPage1][r->tIndex1][3] = 0;
	mMYINFO->mUseAvatar.aInventory[r->tPage1][r->tIndex1][4] = 0;
	mMYINFO->mUseAvatar.aInventory[r->tPage1][r->tIndex1][5] = 0;
}

void W_CANCEL_HOISUNDO_OK_RECV()
{
	int index01, index02;
	ZCRECV(CANCEL_HOISUNDO_OK_RECV);
	switch (r->tZoneNumber)
	{
	case 297:
		for (index01 = 0; index01 < 3; ++index01)
		{
			for (index02 = 0; index02 < 5; ++index02)
			{
				if (!strcmp(mPLAY->mTribeInfo.mHoisundoName1[index01][index02], r->tHoisundoName) && index01 == r->tHoisundoIndex)
					strcpy(mPLAY->mTribeInfo.mHoisundoName1[index01][index02], aEmptyChar);
			}
		}
		break;
	case 298:
		for (index01 = 0; index01 < 4; ++index01)
		{
			for (index02 = 0; index02 < 5; ++index02)
			{
				if (!strcmp(mPLAY->mTribeInfo.mHoisundoName2[index01][index02], r->tHoisundoName) && index01 == r->tHoisundoIndex)
					strcpy(mPLAY->mTribeInfo.mHoisundoName2[index01][index02], aEmptyChar);
			}
		}
		break;
	case 299:
		for (index01 = 0; index01 < 4; ++index01)
		{
			for (index02 = 0; index02 < 5; ++index02)
			{
				if (!strcmp(mPLAY->mTribeInfo.mHoisundoName3[index01][index02], r->tHoisundoName) && index01 == r->tHoisundoIndex)
					strcpy(mPLAY->mTribeInfo.mHoisundoName3[index01][index02], aEmptyChar);
			}
		}
		break;
	default:
		return;
	}
	if (IsMatchString(mMYINFO->mUseAvatar.aName, r->tHoisundoName))
	{
		mBASICUI->Insert1(1906);
	}
}

void W_AUTO_CONFIG_RECV()
{
	int index02;
	ZCRECV(AUTO_CONFIG_RECV);
	index02 = GetUserIdx(r->tServerIndex, r->tUniqueNumber);
	if (index02 != -1)
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aAutoState = r->tAutoState;
}

void W_REFINE_ITEM_RECV()
{
	ITEM_INFO* v6;

	ZCRECV(REFINE_ITEM_RECV);
	int npcMat1 = mNPCUI->uInv[NPC_MAT1][0];
	ITEM_FACTOR_FOR_CLIENT* npcEquip0 = (ITEM_FACTOR_FOR_CLIENT*)&mNPCUI->uInv[NPC_ITEM0][0];

	if (r->tResult < 0 || r->tResult > 2)
		return;

	mMYINFO->mCheckSendItemPacket = 0;
	v6 = mITEM->Search(mNPCUI->uInv[0][0]);
	if (!v6)
		return;

	int soundId = 0;
	switch (v6->iSort)
	{
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
		soundId = 84 + r->tResult;//84 85 86
		GSOUND::Play(&mGDATA->mSOUND_05[soundId], 0, 100, 1);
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
		soundId = 81 + r->tResult;//81 82 83
		GSOUND::Play(&mGDATA->mSOUND_05[soundId], 0, 100, 1);
		break;
	}
	mBASICUI->Insert1(222 + r->tResult);

	switch (r->tResult)
	{
	case 0:
		mMYINFO->mUseAvatar.aKillOtherTribe -= r->tCost;
		npcEquip0->iImprove = mUTIL->ChangeIMValue(npcEquip0->iImprove, r->tValue);
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
		break;
	case 1:
		mMYINFO->mUseAvatar.aKillOtherTribe -= r->tCost;
		if (mUTIL->ReturnIMValue(npcEquip0->iImprove) > 0)
			npcEquip0->iImprove = mUTIL->ChangeIMValue(npcEquip0->iImprove, r->tValue);
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
		break;
	case 2:
		mMYINFO->mUseAvatar.aKillOtherTribe -= r->tCost;
		break;
	}
	NpcInvToCharInvDecrease(1);
	mNPCUI->nPage[0] = -1;
	mNPCUI->nPage[1] = -1;
}

void W_88_TYPE_INFO()
{
	char tString[1000];
	ZCRECV(88_TYPE_INFO);
	switch (r->tSort)
	{
	case 0:
		mMYINFO->mZone88OpenGateState[0] = r->tValue / 1000000;
		mMYINFO->mZone88OpenGateState[1] = r->tValue % 1000000 / 10000;
		mMYINFO->mZone88OpenGateState[2] = r->tValue % 10000 / 100;
		mMYINFO->mZone88OpenGateState[3] = r->tValue % 100;
		if (mMYINFO->mZone88OpenGateState[mMYINFO->mUseAvatar.aTribe] == 1)
		{
			mGDATA->mZONE.ChangePresentMovingZone(mMYINFO->mUseAvatar.aTribe + 1);
			mMYINFO->mZone88TypeGateFrame[mMYINFO->mUseAvatar.aTribe] = float(GetTotalFrameNum5(225, 0) - 1);
		}
		else if (!mMYINFO->mZone88OpenGateState[mMYINFO->mUseAvatar.aTribe])
		{
			mGDATA->mZONE.ChangePresentMovingZone(6);
			mMYINFO->mCheckZone88TypeGateEffect[mMYINFO->mUseAvatar.aTribe] = 0;
			mMYINFO->mZone88TypeGateFrame[mMYINFO->mUseAvatar.aTribe] = 0.0f;
		}
		break;
	case 2:
		if (r->tValue >= 0 && r->tValue <= 4)
		{
			mMYINFO->mCheckZone88TypeGateEffect[r->tValue] = 1;
			mMYINFO->mZone88TypeGateFrame[r->tValue] = 0.0f;
			mMYINFO->mZone88OpenGateState[r->tValue] = 1;
		}
		break;
	case 5:
		sprintf(tString, "[%d]%s", r->tValue, mMESSAGE->Return(245));
		mBASICUI->Insert1(tString, 1);
		mBOARDUI->Set(0, 0, tString, aEmptyChar);
		break;
	case 6:
		mMYINFO->mZone88TypeCenterEffect[1] = 1;
		mMYINFO->mZone88TypeCenterFrame[1] = 0.0f;
		mBOARDUI->Set(0, 0, mMESSAGE->Return(246), aEmptyChar);
		mBASICUI->Insert1(246);
		break;
	case 7:
	case 9:
		mBASICUI->Insert1(237, 1);
		mPLAY->ReturnToBonSung(0);
		break;
	case 8:
		if (r->tValue == mMYINFO->mUseAvatar.aTribe)
		{
			mBASICUI->Insert1(1919, 1);
			mPLAY->ReturnToBonSung(0);
		}
		break;
	default:
		return;
	}
}

void W_SAMGUNDO_CENTER_INFO()
{
	char tString[1000];
	ZCRECV(SAMGUNDO_CENTER_INFO);
	if (r->tResult == 1)
	{
		mMYINFO->mZone88TypeCenterEffect[0] = 1;
		mMYINFO->mZone88TypeCenterFrame[0] = 0.0f;
		sprintf(tString, "%s[%s]%s", mMESSAGE->Return(r->tTribe + 75), r->tAvatarName, mMESSAGE->Return(243));
		mBASICUI->Insert1(tString, 1);
		mBOARDUI->Set(0, 0, tString, aEmptyChar);
		sprintf(tString, "[5]%s", mMESSAGE->Return(245));
		mBASICUI->Insert1(tString, 1);
	}
	else if (r->tResult == 2)
	{
		sprintf(tString, "%s[%s]%s", mMESSAGE->Return(r->tTribe + 75), r->tAvatarName, mMESSAGE->Return(244));
		mBASICUI->Insert1(tString, 1);
		mBOARDUI->Set(0, 0, tString, aEmptyChar);
	}
}

void W_FISHING_STATE_RECV()
{
	ZCRECV(FISHING_STATE_RECV);
	int index02 = GetUserIdx(r->tServerIndex, r->tUniqueNumber);
	if (index02 != -1)
	{
		if (r->tResult == 1)
		{
			if (index02)
			{
				mPLAY->mAVATAR_OBJECT[index02].mDATA.mFishingState = r->tFishingState;
				mPLAY->mAVATAR_OBJECT[index02].mDATA.mFishingStep = r->tFishingStep;
			}
			else
			{
				mPLAY->mAVATAR_OBJECT[0].mDATA.mFishingState = r->tFishingState;
				mPLAY->mAVATAR_OBJECT[0].mDATA.mFishingStep = r->tFishingStep;
				mBASICUI->Insert1(2012);
				mMYINFO->A091();
			}
		}
		else if (r->tResult == 2)
		{
			if (index02)
			{
				mPLAY->mAVATAR_OBJECT[index02].mDATA.mFishingState = r->tFishingState;
				mPLAY->mAVATAR_OBJECT[index02].mDATA.mFishingStep = r->tFishingStep;
			}
			else
			{
				mPLAY->mAVATAR_OBJECT[0].mDATA.mFishingState = r->tFishingState;
				mPLAY->mAVATAR_OBJECT[0].mDATA.mFishingStep = r->tFishingStep;
				mBASICUI->Insert1(2013);
			}
		}
	}
}

void W_FISHING_RESULT_RECV()
{
	ZCRECV(FISHING_RESULT_RECV);
	int index02 = GetUserIdx(r->tServerIndex, r->tUniqueNumber);
	if (index02 != -1)
	{
		switch (r->tResult)
		{
		case 1:
			mPLAY->mAVATAR_OBJECT[index02].mDATA.mFishingState = r->tFishingState;
			mPLAY->mAVATAR_OBJECT[index02].mDATA.mFishingStep = r->tFishingStep;
			break;
		case 2:
			mPLAY->mAVATAR_OBJECT[index02].mDATA.mFishingState = r->tFishingState;
			mPLAY->mAVATAR_OBJECT[index02].mDATA.mFishingStep = r->tFishingStep;
			break;
		case 3:
			mPLAY->mAVATAR_OBJECT[index02].mDATA.mFishingState = r->tFishingState;
			mPLAY->mAVATAR_OBJECT[index02].mDATA.mFishingStep = r->tFishingStep;
			break;
		case 4:
			if (!index02)
			{
				mPLAY->mAVATAR_OBJECT[0].mDATA.mFishingState = 0;
				mPLAY->mAVATAR_OBJECT[0].mDATA.mFishingStep = 0;
				mBASICUI->Insert1(117);
				mPLAY->ReturnToBonSung(0);
			}
			break;
		default:
			return;
		}
	}
}

void W_FISHING_REWARD_RECV()
{
	ZCRECV(FISHING_REWARD_RECV);
	if (r->tResult)
	{
		if (r->tResult == 1)
		{
			mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][0] = r->tItemIndex;
			mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][1] = r->tXY % 8;
			mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][2] = r->tXY / 8;
			mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
			mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
			mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
			mBASICUI->Insert1(1977);
		}
		else if (r->tResult == 2)
		{
			mBASICUI->Insert1(117);
			mPLAY->mAVATAR_OBJECT[0].mDATA.mFishingState = 0;
			mPLAY->mAVATAR_OBJECT[0].mDATA.mFishingStep = 0;
			mPLAY->ReturnToBonSung(0);
		}
	}
}

void W_DECIDE_CHALLENGE_FOURGUILD_RECV()
{
	ZCRECV(DECIDE_CHALLENGE_FOURGUILD_RECV);

	for (int i = 0; i < 7; i++)
		mGUILD_RANKING_UI->SetChallengeGuildName(i, r->f.tGuildChallenge[mMYINFO->mUseAvatar.aTribe][i]);
}

#pragma pack(push, 1)
typedef struct {
	BYTE tProtocol;
	int v2;
	int v0;
} ZC_FOUR_GUILD_REMAIN_INFO;
#pragma pack(pop)
#define ZCP_FOUR_GUILD_REMAIN_INFO 132
#define ZCS_FOUR_GUILD_REMAIN_INFO sizeof(ZC_FOUR_GUILD_REMAIN_INFO)
void W_FOUR_GUILD_REMAIN_INFO()
{
	ZCRECV(FOUR_GUILD_REMAIN_INFO);

	float tCoord[3] = { -14.0f, 0.0f, -4242.0f };

	if (r->v0 >= 0 && r->v0 <= 3 && !r->v2)
		mNPCUI->FourGuildMoveZone(r->v0, tCoord);
}

void W_TRAP_POSITION_RECV()
{
	char tString[1000];
	ZCRECV(TRAP_POSITION_RECV);
	switch (r->tResult)
	{
	case 0:
		bcsprintf(1, "[%d]%s", r->tValue, mMESSAGE->Return(1479));
		return;
	case 1:
		bcsprintf(1, "[%d]%s", r->tValue, mMESSAGE->Return(843));
		return;
	case 2:
		switch (r->tValue)
		{
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
		case 7:
			sprintf(tString, "%s", mMESSAGE->Return(1996 + r->tValue));
			mBOARDUI->Set(1, 0, tString, aEmptyChar);
			mBASICUI->Insert1(tString, 1);
			break;
		}
		break;
	}
}

#pragma pack(push, 1)
typedef struct {
	BYTE tProtocol;
	float tTribePosition[5][3];
} ZC_FOUR_GUILD_CHALLENGE_RECV;
#pragma pack(pop)
#define ZCP_FOUR_GUILD_CHALLENGE_RECV 130
#define ZCS_FOUR_GUILD_CHALLENGE_RECV sizeof(ZC_FOUR_GUILD_CHALLENGE_RECV)
void W_FOUR_GUILD_CHALLENGE_RECV()
{
	CopyMemory(mMYINFO->mTrapPosition, &mNETWORK->mBuffer[1], 60);
}

#pragma pack(push, 1)
typedef struct {
	BYTE tProtocol;
	int v2;
	int v4;
} ZC_5_TYPE_REMAIN_INFO;
#pragma pack(pop)
#define ZCP_5_TYPE_REMAIN_INFO 140
#define ZCS_5_TYPE_REMAIN_INFO sizeof(ZC_5_TYPE_REMAIN_INFO)
void W_5_TYPE_REMAIN_INFO()
{
	char tString[1000];

	ZCRECV(5_TYPE_REMAIN_INFO);
	if (!r->v2)
	{
		sprintf(tString, "%d%s", r->v4, mMESSAGE->Return(2074));
		mBOARDUI->Set(1, 0, tString, aEmptyChar);
		mBASICUI->Insert1(tString, 1u);
		return;
	}
	if (r->v2 == 1)
	{
		sprintf(tString, "%d%s", r->v4, mMESSAGE->Return(1351));
		mBOARDUI->Set(1, 0, tString, aEmptyChar);
		mBASICUI->Insert1(tString, 1u);
		return;
	}
}

void W_ADD_USER_INVENTORY_ITEM_RECV()
{
	ZCRECV(ADD_USER_INVENTORY_ITEM_RECV);
	if (!r->tResult)
	{
		wSetInv(r->tPage, r->tIndex, r->tItemIndex, r->tXY % 8, r->tXY / 8, r->tQuantity, r->tValue, r->tSerial);
		wSetInvSock(r->tPage, r->tIndex, r->tSocket[0], r->tSocket[1], r->tSocket[2]);
		mMYINFO->mUseAvatar.aInvenExpireDate[r->tPage][r->tIndex] = r->tExpire;
	}
}

void W_TRIBE_NOTIFY_RECV()
{
	char tString[1000];

	ZCRECV(TRIBE_NOTIFY_RECV);

#ifdef USE_EMOTION
	CreateEmotion(r->tContent);
#endif

#if defined(USE_ITEM_LINK_V2)
	ITEM_LINK_INFO tLink = { 0, };
	CreateChatLink(tString, r->tAvatarName, r->tContent, TRIBE_NOTIFY, tLink);
#else
	sprintf(tString, "(World) [%s] is announcing: %s", r->tAvatarName, r->tContent);
#endif

	int tColor = 2;
#ifdef LNW33
	tColor = 24;
#endif
	mBASICUI->Insert2(tString, tColor, r->tAvatarName);
}


#pragma pack(push, 1)
typedef struct {
	BYTE tProtocol;
	int v4;
	int v5;
} ZC_54_TYPE_REMAIN_INFO;
#pragma pack(pop)
#define ZCP_54_TYPE_REMAIN_INFO 142
#define ZCS_54_TYPE_REMAIN_INFO sizeof(ZC_5_TYPE_REMAIN_INFO)
void W_54_TYPE_REMAIN_INFO()
{
	char tString[1000];

	ZCRECV(54_TYPE_REMAIN_INFO);

	switch (r->v4)
	{
	case 0:
		sprintf(tString, "%d%s", r->v5, mMESSAGE->Return(2074));
		mBOARDUI->Set(1, 0, tString, aEmptyChar);
		mBASICUI->Insert1(tString, 1u);
		return;
	case 1:
		sprintf(tString, "%d%s", r->v5, mMESSAGE->Return(1351));
		mBOARDUI->Set(1, 0, tString, aEmptyChar);
		mBASICUI->Insert1(tString, 1u);
		return;
	case 2:
		if (r->v5 - 1 > 0)
		{
			sprintf(tString, "%d%s", r->v5 - 1, mMESSAGE->Return(2195));
			mBOARDUI->Set(1, 0, tString, aEmptyChar);
			mBASICUI->Insert1(tString, 1u);
		}
		if (r->v5 > 0)
		{
			sprintf(tString, "%d%s", r->v5, mMESSAGE->Return(2196));
			mBOARDUI->Set(1, 0, tString, aEmptyChar);
			mBASICUI->Insert1(tString, 1u);
		}
		break;
	}
}

#pragma pack(push, 1)
typedef struct {
	BYTE tProtocol;
} ZC_54_TYPE_FAILED;
#pragma pack(pop)
#define ZCP_54_TYPE_FAILED 143
#define ZCS_54_TYPE_FAILED sizeof(ZC_54_TYPE_FAILED)
void W_54_TYPE_FAILED()
{
	mPLAY->ReturnToBonSung(0);
}

#pragma pack(push, 1)
typedef struct {
	BYTE tProtocol;
	int tSort;
	int tTribe;
	char tAvatarName[MAX_AVATAR_NAME_LENGTH];
} ZC_54_TYPE_OCCUPATION;
#pragma pack(pop)
#define ZCP_54_TYPE_OCCUPATION 144
#define ZCS_54_TYPE_OCCUPATION sizeof(ZC_54_TYPE_OCCUPATION)
void W_54_TYPE_OCCUPATION()
{
	char tString[1000];

	ZCRECV(54_TYPE_OCCUPATION);

	switch (r->tSort)
	{
	case 0:
		sprintf(tString, "[%s] [%s] %s", mPLAY->ReturnTribeName(r->tTribe), r->tAvatarName, mMESSAGE->Return(243));
		break;
	case 1:
		sprintf(tString, "%s", mMESSAGE->Return(244));
		break;
	case 2:
		sprintf(tString, "%d%s", r->tTribe, mMESSAGE->Return(245));
		break;
	case 3:
		sprintf(tString, "[%s-%s] %s", mPLAY->ReturnTribeName(r->tTribe), r->tAvatarName, mMESSAGE->Return(246));
		break;
	default:
		return;
	}
	mBOARDUI->Set(1, 0, tString, aEmptyChar);
	mBASICUI->Insert1(tString, 1u);
}

#pragma pack(push, 1)
typedef struct {
	BYTE tProtocol;
	int v42;
	int v53;
	int v41;
	int v52;
	int v51;
	int v45;
	int v40;
	int v47;
	int v46[8];
} ZC_CAPSULE_ITEM_BUY_RECV;
#pragma pack(pop)
#define ZCP_CAPSULE_ITEM_BUY_RECV 141
#define ZCS_CAPSULE_ITEM_BUY_RECV sizeof(ZC_CAPSULE_ITEM_BUY_RECV)
void W_CAPSULE_ITEM_BUY_RECV()
{
	int i;
	int v40;
	int v41;
	int v42;
	int v43;
	int v44;
	int v45;
	int v46[8] = { 0 };
	int v47;
	int v48[8] = { 0 };
	int v49;
	int v50;
	int v51;
	int v52;
	int v53;
	int v54[8] = { 0 };
	int msg_id;

	v40 = 0;
	v47 = 0;
	v49 = 0;
	v42 = 0;
	v53 = 0;
	v41 = 0;
	v52 = 0;
	v51 = 0;
	v45 = 0;
	v46[0] = 0;
	v46[1] = 0;
	v46[2] = 0;
	v46[3] = 0;
	v46[4] = 0;
	v46[5] = 0;
	v46[6] = 0;
	v46[7] = 0;
	v50 = 0;
	v43 = 0;
	v44 = 0;
	v48[0] = 1;
	v48[1] = 10;
	v48[2] = 100;
	v48[3] = 1000;
	v48[4] = 10000;
	v48[5] = 100000;
	v48[6] = 1000000;
	v48[7] = 10000000;
	v54[0] = 1;
	v54[1] = 100;
	v54[2] = 10000;
	v54[3] = 1000000;
	v54[4] = 1;
	v54[5] = 100;
	v54[6] = 10000;
	v54[7] = 1000000;
	CopyMemory(&v42, &mNETWORK->mBuffer[1], 4);
	CopyMemory(&v53, &mNETWORK->mBuffer[5], 4);
	CopyMemory(&v41, &mNETWORK->mBuffer[9], 4);
	CopyMemory(&v52, &mNETWORK->mBuffer[13], 4);
	CopyMemory(&v51, &mNETWORK->mBuffer[17], 4);
	CopyMemory(&v45, &mNETWORK->mBuffer[21], 4);
	CopyMemory(&v40, &mNETWORK->mBuffer[25], 4);
	CopyMemory(&v47, &mNETWORK->mBuffer[29], 4);
	CopyMemory(v46, &mNETWORK->mBuffer[33], 32);
	mMYINFO->mCheckSendItemPacket = 0;
	v49 = v42 % 1000;
	v42 /= 1000;
	if (v49)
	{
		switch (v49)
		{
		case 1:
			msg_id = 2190;
			break;
		case 2:
			msg_id = 214;
			break;
		case 3:
			break;
		case 4:
			msg_id = 2171;
			break;
		case 5:
			msg_id = 686;
			break;
		case 6:
			msg_id = 2227;
			break;
		case 7:
			msg_id = 2223;
			break;
		case 8:
			msg_id = 117;
			break;
		case 9:
			msg_id = 2224;
			break;
		case 10:
			msg_id = 2225;
			break;
		case 11:
			msg_id = 2226;
			break;
		case 12:
			msg_id = 2237;
			break;
		default:
			goto LABEL_15;
		}
		mBASICUI->Insert1(871);
		mCAPSULE_SHOPUI->SetCashSize(mMESSAGE->Return(871));
	}
	else
	{
	LABEL_15:
		if (v40 == 1)
		{
			mMYINFO->mUseAvatar.aCapsuleCashPoint -= v42 * v47;
		}
		else
		{
			if (v40 != 2)
				return;
			mMYINFO->mUseAvatar.aPlayTimeEvent -= v42 * v47;
		}
		for (i = 0; i < v42; ++i)
		{
			v50 = v53 % (10 * v48[i]) / v48[i];
			if (i >= 4)
			{
				if (i < 8)
				{
					v43 = v52 % (100 * v54[i]) / v54[i];
					v44 = v45 % (100 * v54[i]) / v54[i];
				}
			}
			else
			{
				v43 = v41 % (100 * v54[i]) / v54[i];
				v44 = v51 % (100 * v54[i]) / v54[i];
			}
			mMYINFO->mUseAvatar.aInventory[v50][v43][0] = v46[i];
			mMYINFO->mUseAvatar.aInventory[v50][v43][1] = v44 % 8;
			mMYINFO->mUseAvatar.aInventory[v50][v43][2] = v44 / 8;
			mMYINFO->mUseAvatar.aInventory[v50][v43][3] = 0;
			mMYINFO->mUseAvatar.aInventory[v50][v43][4] = 0;
			mMYINFO->mUseAvatar.aInventory[v50][v43][5] = 0;
		}
		mBASICUI->Insert1(681);
		mCAPSULE_SHOPUI->SetCashSize(mMESSAGE->Return(681));
	}
}

#pragma pack(push, 1)
typedef struct {
	BYTE tProtocol;
	int v2;
	int v3;
	int v4;
	int v0;
	float v1[3];
} ZC_PAT_ACTION_RECV;
#pragma pack(pop)
#define ZCP_PAT_ACTION_RECV 145
#define ZCS_PAT_ACTION_RECV sizeof(ZC_PAT_ACTION_RECV)
void W_PAT_ACTION_RECV()
{
	int v0;
	float v1[3];
	int v2;
	int v3;
	int v4;
	//int index01;
	int index02;

	CopyMemory(&v2, &mNETWORK->mBuffer[1], 4);
	CopyMemory(&v3, &mNETWORK->mBuffer[5], 4);
	CopyMemory(&v4, &mNETWORK->mBuffer[9], 4);
	CopyMemory(&v0, &mNETWORK->mBuffer[13], 4);
	CopyMemory(v1, &mNETWORK->mBuffer[17], 12);
	index02 = GetUserIdx(v2, v3);
	if (index02 != -1)
	{
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aPetValid = v4;
		mPLAY->mAVATAR_OBJECT[index02].mDATA.unk_1 = v0;
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aPetLocation[0] = v1[0];
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aPetLocation[1] = v1[1];
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aPetLocation[2] = v1[2];
		mPLAY->mAVATAR_OBJECT[index02].mDATA.aPetFrame = 0.0f;
	}
}

#pragma pack(push, 1)
typedef struct {
	BYTE tProtocol;
	int v10;
	int v8;
	int v7;
	int v9;
	int v6;
} ZC_SERVICE_MOVE_RECV;
#pragma pack(pop)
#define ZCP_SERVICE_MOVE_RECV 146
#define ZCS_SERVICE_MOVE_RECV sizeof(ZC_SERVICE_MOVE_RECV)
void W_SERVICE_MOVE_RECV()
{
	int v6;
	int v7;
	int v8;
	int v9;
	int v10;

	v10 = 0;
	v8 = 0;
	v7 = 0;
	v9 = 0;
	v6 = 0;
	CopyMemory(&v10, &mNETWORK->mBuffer[1], 4);
	CopyMemory(&v8, &mNETWORK->mBuffer[5], 4);
	CopyMemory(&v7, &mNETWORK->mBuffer[9], 4);
	CopyMemory(&v9, &mNETWORK->mBuffer[13], 4);
	CopyMemory(&v6, &mNETWORK->mBuffer[17], 4);
	if (v10)
	{
		if (v10 == 1)
		{
			mBASICUI->Insert1(223);
		}
		else if (v10 == 2)
		{
			mBASICUI->Insert1(117);
		}
	}
	else
	{
		mMYINFO->mUseAvatar.aInventory[v7][v9][0] = v8;
		mMYINFO->mUseAvatar.aInventory[v7][v9][1] = v6 % 8;
		mMYINFO->mUseAvatar.aInventory[v7][v9][2] = v6 / 8;
		mMYINFO->mUseAvatar.aInventory[v7][v9][3] = 0;
		mMYINFO->mUseAvatar.aInventory[v7][v9][4] = 0;
		mMYINFO->mUseAvatar.aInventory[v7][v9][5] = 0;
		mBASICUI->Insert1(119);
	}
}

void W_HERORANK_INFO_RECV()
{
	ZCRECV(HERORANK_INFO_RECV);
	if (!r->tResult)
		CopyMemory(&mPLAY->mHeroPre, &r->mHeRoInfo, sizeof(r->mHeRoInfo));
}

void W_HEROREWARD_RECV()
{
	int tNum;
	int tPage1;
	int tIndex1, tIndex2;
	int tXY1, tXY2;
	int iIndex[8] = { 0 };
	int i;
	int v15[8] = { 0 };
	int tSort;
	int v21[8] = { 0 };
	int tPage;
	int tIndex;
	int tXY;

	v15[0] = 1;
	v15[1] = 10;
	v15[2] = 100;
	v15[3] = 1000;
	v15[4] = 10000;
	v15[5] = 100000;
	v15[6] = 1000000;
	v15[7] = 10000000;
	v21[0] = 1;
	v21[1] = 100;
	v21[2] = 10000;
	v21[3] = 1000000;
	v21[4] = 1;
	v21[5] = 100;
	v21[6] = 10000;
	v21[7] = 1000000;


	ZCRECV(HEROREWARD_RECV);
	tNum = r->tResult;
	tPage1 = r->tPage;
	tIndex1 = r->tIndex1;
	tIndex2 = r->tIndex2;
	tXY1 = r->tXY1;
	tXY2 = r->tXY2;
	CopyMemory(iIndex, r->iIndex, sizeof(iIndex));
	tSort = tNum % 1000;
	tNum /= 1000;
	switch (tSort)
	{
	case 0:
		for (i = 0; i < tNum; ++i)
		{
			tPage = tPage1 % (10 * v15[i]) / v15[i];
			if (i >= 4)
			{
				if (i < 8)
				{
					tIndex = tIndex2 % (100 * v21[i]) / v21[i];
					tXY = tXY2 % (100 * v21[i]) / v21[i];
				}
			}
			else
			{
				tIndex = tIndex1 % (100 * v21[i]) / v21[i];
				tXY = tXY1 % (100 * v21[i]) / v21[i];
			}
			mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] = iIndex[i];
			mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1] = tXY % 8;
			mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2] = tXY / 8;
			mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3] = 0;
			mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4] = 0;
			mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5] = 0;
		}
		mBASICUI->Insert1(2170);
		break;
	case 1:
		mBASICUI->Insert1(2169);
		break;
	case 2:
		mBASICUI->Insert1(117);
		break;
	case 3:
		mBASICUI->Insert1(2249);
		break;
	}
}

void W_LASTHERORANK_INFO_RECV()
{
	ZCRECV(LASTHERORANK_INFO_RECV);
	if (!r->tResult)
		CopyMemory(&mPLAY->mHeroCur, &r->mHeRoInfo, sizeof(r->mHeRoInfo));
}

void W_CHUGSOUNG_WAR_UP_RECV()
{
	int i;

	int pPage[5] = { 0 }, pIndex[5] = { 0 };

	ZCRECV(CHUGSOUNG_WAR_UP_RECV);

	mMYINFO->mCheckSendItemPacket = 0;
	if (r->tResult)
	{
		if (r->tResult == 1)
		{
			mBASICUI->Insert1(mMESSAGE->Return(2246));
		}
		else if (r->tResult == 2)
		{
			mBASICUI->Insert1(mMESSAGE->Return(2247));
		}
	}
	else
	{
		pPage[0] = r->tPage[0] % 100;
		pPage[1] = r->tPage[0] % 10000 / 100;
		pPage[2] = r->tPage[0] % 1000000 / 10000;
		pPage[3] = r->tPage[0] % 100000000 / 1000000;
		pPage[4] = r->tPage[1] % 100;
		pIndex[0] = r->tIndex[0] % 100;
		pIndex[1] = r->tIndex[0] % 10000 / 100;
		pIndex[2] = r->tIndex[0] % 1000000 / 10000;
		pIndex[3] = r->tIndex[0] % 100000000 / 1000000;
		pIndex[4] = r->tIndex[1] % 100;
		for (i = 0; i < r->tCount + 1; i++)
		{
			mMYINFO->mUseAvatar.aInventory[pPage[i]][pIndex[i]][3]--;
			if (mMYINFO->mUseAvatar.aInventory[pPage[i]][pIndex[i]][3] < 1)
			{
				wSetInv(pPage[i], pIndex[i], 0, 0, 0, 0, 0, 0);
				wSetInvSock(pPage[i], pIndex[i], 0, 0, 0);
			}
		}
		mBASICUI->Insert1(mMESSAGE->Return(2259));
	}
}

void W_BROADCAST_CHUGSOUNG_INFO()
{
	ZCRECV(BROADCAST_CHUGSOUNG_INFO);
	CopyMemory(mCHUGSOUNG_WAR_UI->mState1Tower, r->tState1Tower, sizeof(r->tState1Tower));
	CopyMemory(mCHUGSOUNG_WAR_UI->mState2Tower, r->tState2Tower, sizeof(r->tState2Tower));
}

void W_BROADCAST_CHUGSOUNG_REPAIR_INFO()
{
	char tString01[1000] = { 0 };
	int v4;

	ZCRECV(BROADCAST_CHUGSOUNG_REPAIR_INFO);
	v4 = mCHUGSOUNG_WAR_UI->ZoneIndex(mMYINFO->mPresentZoneNumber);
	if (v4 != -1)
	{
		sprintf(tString01, "%s %s %s", mMESSAGE->Return(mCHUGSOUNG_WAR_UI->mState1Tower[v4] % 100 + 2249), r->tAvatarName, mMESSAGE->Return(2305));
		mBOARDUI->Set(0, 0, tString01, aEmptyChar);
		mBASICUI->Insert1(tString01);
	}
}

void W_LIMIT_MONSTER_SUMMON_LIMIT_RECV()
{
	MONSTER_INFO* v2;
	char tString01[1000];

	ZCRECV(LIMIT_MONSTER_SUMMON_LIMIT_RECV);

	v2 = mMONSTER->Search(r->tResult);
	if (v2 && (v2->mIndex == 783 || v2->mIndex == 784 || v2->mIndex == 785 || v2->mIndex == 786 || v2->mIndex == 787 || v2->mIndex == 788 || v2->mIndex == 789))
	{
		sprintf(tString01, "%s %s", mZONENAME->Return(r->tResult2), mMESSAGE->Return(2198));
		mBOARDUI->Set(2, 1, tString01, aEmptyChar);
		mBASICUI->Insert1(tString01);
	}
}

void W_SOCKET_SLOT_INSERT_RECV()
{
	int tSort;
	char tString01[1000];

	ZCRECV(SOCKET_SLOT_INSERT_RECV);

	tSort = r->tResult / 100;
	r->tResult %= 100;
	mMYINFO->mCheckSendItemPacket = 0;

	int npcMat1 = mNPCUI->uInv[NPC_MAT1][0];
	ITEM_FACTOR_FOR_CLIENT* npcEquip0 = (ITEM_FACTOR_FOR_CLIENT*)&mNPCUI->uInv[NPC_ITEM0][0];
	if (r->tResult)
	{
		if (r->tResult == 1)
		{
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] = mNPCUI->uInv[0][3];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][3] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][4] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][5] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = 0;
			mNPCUI->nPage[0] = -1;
			mNPCUI->nPage[1] = -1;
			mBASICUI->Insert1(mMESSAGE->Return(2068));
		}
	}
	else if (mITEM->Search(mNPCUI->uInv[1][0]) && mITEM->Search(mNPCUI->uInv[0][0]))
	{
		mNPCUI->uInv[0][6] = r->tValue[0];
		mNPCUI->uInv[0][7] = r->tValue[1];
		mNPCUI->uInv[0][8] = r->tValue[2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] = mNPCUI->uInv[0][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][3] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][4] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][5] = 0;
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = 0;
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = 0;
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = 0;
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		sprintf(tString01, "%s", mMESSAGE->Return(tSort + 1771));
		mBASICUI->Insert1(tString01);
	}
}

void W_319_TYPE_BATTLE_TIME()
{
	int tValue;
	char tString01[1000];

	ZCRECV(319_TYPE_BATTLE_TIME);

	CopyMemory(&tValue, &mNETWORK->mBuffer[1], 4);
	mMYINFO->mLevelBattle319TypeRemainTime = tValue / 2;
	sprintf(tString01, "[%d]%s", mMYINFO->mLevelBattle319TypeRemainTime, mMESSAGE->Return(843));
	mBASICUI->Insert1(tString01, 1);
	if (mMYINFO->mLevelBattle319TypeRemainTime <= 30)
	{
		if (mMYINFO->mLevelBattle319TypeRemainTime)
			mBOARDUI->Set(2, 1, tString01, aEmptyChar);
	}
}

void W_319_TYPE_BATTLE_INFO()
{
	ZCRECV(319_TYPE_BATTLE_INFO);

	CopyMemory(&mMYINFO->mZone319TopRank, &r->tRankInfo, sizeof(TOP_RANK_319_INFO));
	mMYINFO->mLevelBattle319TypeInfo[0] = r->tResult[0];
	mMYINFO->mLevelBattle319TypeInfo[1] = r->tResult[1];
	mMYINFO->mLevelBattle319TypeInfo[2] = r->tResult[2];
	mMYINFO->mLevelBattle319TypeInfo[3] = r->tResult[3];
}

void W_319_TYPE_BATTLE_STATE()
{
	char tString01[1000];

	ZCRECV(319_TYPE_BATTLE_STATE);

	switch (r->tResult)
	{
	case 0:
		sprintf(tString01, "%s %s", mZONENAME->Return(r->tZoneNumber), mMESSAGE->Return(2340));
		mBASICUI->Insert1(tString01, 1u);
		mBOARDUI->Set(2, 1, tString01, aEmptyChar);
		sprintf(tString01, "%s", mMESSAGE->Return(2341));
		mBASICUI->Insert1(tString01, 1u);
		break;
	case 1:
		sprintf(tString01, "%s %s", mZONENAME->Return(r->tZoneNumber), mMESSAGE->Return(2342));
		mBASICUI->Insert1(tString01, 1u);
		mBOARDUI->Set(2, 1, tString01, aEmptyChar);
		break;
	case 2:
		sprintf(tString01, "%s %s", mZONENAME->Return(r->tZoneNumber), mMESSAGE->Return(2343));
		mBASICUI->Insert1(tString01, 1u);
		mBOARDUI->Set(2, 1, tString01, aEmptyChar);
		sprintf(tString01, "%s", mMESSAGE->Return(2341));
		mBASICUI->Insert1(tString01, 1u);
		break;
	case 3:
		sprintf(tString01, "%s %s", mZONENAME->Return(r->tZoneNumber), mMESSAGE->Return(2344));
		mBASICUI->Insert1(tString01, 1u);
		mBOARDUI->Set(2, 1, tString01, aEmptyChar);
		break;
	case 4:
		sprintf(tString01, "%s %s", mZONENAME->Return(r->tZoneNumber), mMESSAGE->Return(2345));
		mBASICUI->Insert1(tString01, 1u);
		mBOARDUI->Set(2, 1, tString01, aEmptyChar);
		break;
	case 5:
		sprintf(tString01, "%s %s", mZONENAME->Return(r->tZoneNumber), mMESSAGE->Return(2346));
		mBASICUI->Insert1(tString01, 1u);
		mBOARDUI->Set(2, 1, tString01, aEmptyChar);
		break;
	}
}

void W_MISSION_COMPLETE_RECV()
{
	int i;

	ZCRECV(MISSION_COMPLETE_RECV);
	if (r->tSort == 1)
	{
		if (r->tResult)
		{
			if (r->tResult == 1)
			{
				mMYINFO->mUseAvatar.aMissionDate.aJoinWar = r->tMission.aJoinWar;
				mMYINFO->mUseAvatar.aMissionDate.aKillOtherTribe = r->tMission.aKillOtherTribe;
				mMYINFO->mUseAvatar.aMissionDate.aKillMonster = r->tMission.aKillMonster;
				mMYINFO->mUseAvatar.aMissionDate.aPlayTime = r->tMission.aPlayTime;
				mBASICUI->Insert1(mMESSAGE->Return(2373));
			}
		}
		else
		{
			mMYINFO->mUseAvatar.aMissionDate.aJoinWar = r->tMission.aJoinWar;
			mMYINFO->mUseAvatar.aMissionDate.aKillOtherTribe = r->tMission.aKillOtherTribe;
			mMYINFO->mUseAvatar.aMissionDate.aKillMonster = r->tMission.aKillMonster;
			mMYINFO->mUseAvatar.aMissionDate.aPlayTime = r->tMission.aPlayTime;
			mNPCUI->nWorkIdx = 62;
			for (i = 0; i < 100; ++i)
				mNPCUI->bIsClick[i] = 0;
		}
	}
	else if (r->tSort == 2)
	{
		switch (r->tResult)
		{
		case 0:
			mMYINFO->mUseAvatar.aMissionDate.aJoinWar = r->tMission.aJoinWar;
			mMYINFO->mUseAvatar.aMissionDate.aKillOtherTribe = r->tMission.aKillOtherTribe;
			mMYINFO->mUseAvatar.aMissionDate.aKillMonster = r->tMission.aKillMonster;
			mMYINFO->mUseAvatar.aMissionDate.aPlayTime = r->tMission.aPlayTime;
			mNPCUI->OffForClickNPC();
			mBASICUI->Insert1(mMESSAGE->Return(2377));
			break;
		case 1:
		case 2:
			mBASICUI->Insert1(mMESSAGE->Return(223));
			break;
		case 3:
			mBASICUI->Insert1(mMESSAGE->Return(117));
			break;
		}
	}
}

void W_UP_LEVEL_ITEM_RECV()
{
	ZCRECV(UP_LEVEL_ITEM_RECV);

	if (r->tResult < 0 || r->tResult > 1)
		return;

	mMYINFO->mCheckSendItemPacket = 0;
	mMYINFO->mUseAvatar.aMoney -= GetDiscountForPremium(UPLV_COST, mMYINFO->mLoginPremium, &mMYINFO->mUseAvatar);

	if (mITEM->Search(mNPCUI->uInv[0][0]))
	{
		int npcMat1 = mNPCUI->uInv[NPC_MAT1][0];
		ITEM_FACTOR_FOR_CLIENT* npcEquip0 = (ITEM_FACTOR_FOR_CLIENT*)&mNPCUI->uInv[NPC_ITEM0][0];
		if (r->tResult == 1)
		{
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
		}
		else
		{
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = r->tValue[0];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = r->tValue[1];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = r->tValue[2];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] = r->tValue[3];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = r->tValue[4];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = r->tValue[5];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
		}
		NpcInvToCharInvDecrease(NPC_MAT1);
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		mBASICUI->Insert1(2388 + r->tResult);
		GSOUND::Play(&mGDATA->mSOUND_05[303 + (r->tResult * 2)], 0, 100, 1);//303,305
	}
}

void W_DRUNK_INFO_RECV()
{
	ZCRECV(DRUNK_INFO_RECV);

	mMYINFO->mCheckSendItemPacket = 0;

	if (r->tSort == 0 && r->tResult == 0)
	{
		if (mMYINFO->mUseAvatar.aBottleIndex != r->tBottleIndex && mMYINFO->mUseAvatar.aBottleTime >= 0)
		{
			if (mMYINFO->mUseAvatar.aBottle[mMYINFO->mUseAvatar.aBottleIndex] == 878)
				mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
			if (mMYINFO->mUseAvatar.aBottleCount[mMYINFO->mUseAvatar.aBottleIndex] < 1)
				mMYINFO->mUseAvatar.aBottle[mMYINFO->mUseAvatar.aBottleIndex] = 0;
		}
		mMYINFO->mUseAvatar.aBottleIndex = r->tBottleIndex;
		--mMYINFO->mUseAvatar.aBottleCount[r->tBottleIndex];
		mMYINFO->mUseAvatar.aBottleTime = 60;
		if (mMYINFO->mUseAvatar.aBottle[mMYINFO->mUseAvatar.aBottleIndex] == 878)
		{
			mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
			if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue > mFACTOR->GetMaxLife())
				mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = mFACTOR->GetMaxLife();
		}
		//add
		mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
	}
	else if (r->tSort == 1 && r->tResult == 0)
	{
		mMYINFO->mUseAvatar.aBottleCount[r->tBottleIndex] = 10;
		mMYINFO->mUseAvatar.aKillOtherTribe -= 10;
	}
}

void W_324_TYPE_BATTLE_STATE()
{
	ZCRECV(324_TYPE_BATTLE_STATE);
	if (r->tSort == 0)
	{
		switch (r->tResult)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			mBASICUI->Insert1(mMESSAGE->Return(2673 + r->tResult));
			break;
		}
	}
	else if (r->tSort == 1)
	{
		switch (r->tResult)
		{
		case 0:
		case 1:
		case 2:
		case 3:
			mBASICUI->Insert1(mMESSAGE->Return(2669 + r->tResult));
			break;
		}
	}
}

void W_MAKE_ITEM2_RECV()
{
	ZCRECV(MAKE_ITEM2_RECV);

	mMYINFO->mCheckSendItemPacket = 0;
	int npcMat1 = mNPCUI->uInv[NPC_MAT1][0];
	ITEM_FACTOR_FOR_CLIENT* npcEquip0 = (ITEM_FACTOR_FOR_CLIENT*)&mNPCUI->uInv[NPC_ITEM0][0];
	switch (r->tResult)
	{
	case -1:
		GSOUND::Play(&mGDATA->mSOUND_05[303], 0, 100, 1);
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = r->tValue[0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = r->tValue[1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = r->tValue[2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] = r->tValue[3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = r->tValue[4];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = r->tValue[5];
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		mNPCUI->nPage[2] = -1;
		mNPCUI->nPage[3] = -1;
		mBASICUI->Insert1(2310);
		break;
	case 0:
		GSOUND::Play(&mGDATA->mSOUND_05[303], 0, 100, 1);
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = r->tValue[0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = r->tValue[1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = r->tValue[2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] = r->tValue[3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = r->tValue[4];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = r->tValue[5];
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		mNPCUI->nPage[2] = -1;
		mNPCUI->nPage[3] = -1;
		mMYINFO->mUseAvatar.aKillOtherTribe -= my.mCraft[mNPCUI->uMinPage].cp;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= my.mCraft[mNPCUI->uMinPage].cp;
		mBASICUI->Insert1(730);
		break;
	case 1:
		GSOUND::Play(&mGDATA->mSOUND_05[303], 0, 100, 1);
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = r->tValue[0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = r->tValue[1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = r->tValue[2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] = r->tValue[3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = r->tValue[4];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = r->tValue[5];
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		mNPCUI->nPage[2] = -1;
		mNPCUI->nPage[3] = -1;
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = 0;
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = 0;
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = 0;
		mMYINFO->mUseAvatar.aKillOtherTribe -= my.mCraft[mNPCUI->uMinPage].cp;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= my.mCraft[mNPCUI->uMinPage].cp;
		mBASICUI->Insert1(730);
		break;
	case 11:
		GSOUND::Play(&mGDATA->mSOUND_05[303], 0, 100, 1);
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] = mNPCUI->uInv[0][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = mNPCUI->uInv[1][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = mNPCUI->uInv[1][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = mNPCUI->uInv[1][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][3] = mNPCUI->uInv[1][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][4] = mNPCUI->uInv[1][4];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][5] = mNPCUI->uInv[1][5];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][0] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][1] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][2] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][3] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][4] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][5] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[3]][mNPCUI->nIndex[3]][0] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[3]][mNPCUI->nIndex[3]][1] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[3]][mNPCUI->nIndex[3]][2] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[3]][mNPCUI->nIndex[3]][3] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[3]][mNPCUI->nIndex[3]][4] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[3]][mNPCUI->nIndex[3]][5] = 0;
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		mNPCUI->nPage[2] = -1;
		mNPCUI->nPage[3] = -1;
		mMYINFO->mUseAvatar.aKillOtherTribe -= my.mCraft[mNPCUI->uMinPage].cp;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= my.mCraft[mNPCUI->uMinPage].cp;
		mBASICUI->Insert1(2310);
		break;
	case 12:
		GSOUND::Play(&mGDATA->mSOUND_05[303], 0, 100, 1);
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] = mNPCUI->uInv[0][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][3] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][4] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][5] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][0] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][1] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][2] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][3] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][4] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][5] = 0;
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		mNPCUI->nPage[2] = -1;
		mMYINFO->mUseAvatar.aKillOtherTribe -= my.mCraft[mNPCUI->uMinPage].cp;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= my.mCraft[mNPCUI->uMinPage].cp;
		mBASICUI->Insert1(2310);
		break;

#ifdef USE_MATS_999
	case 20:
	case 21:
		GSOUND::Play(&mGDATA->mSOUND_05[303], 0, 100, 1);
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = r->tValue[0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = r->tValue[1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = r->tValue[2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] = r->tValue[3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = r->tValue[4];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = r->tValue[5];
		if (r->tResult == 21)
			NpcInvToCharInvDecrease(1);
		NpcInvToCharInvDecrease(2);
		NpcInvToCharInvDecrease(3);
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		mNPCUI->nPage[2] = -1;
		mNPCUI->nPage[3] = -1;
		mMYINFO->mUseAvatar.aKillOtherTribe -= my.mCraft[mNPCUI->uMinPage].cp;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= my.mCraft[mNPCUI->uMinPage].cp;
		mBASICUI->Insert1(730);
		break;
#endif

	}
}

#pragma pack(push, 1)
typedef struct {
	BYTE tProtocol;
	int v17;
	int v18;
	int a2;
	int v13;
	int v15;
} ZC_sub_4AD120;
#define ZCP_sub_4AD120  169
#define ZCS_sub_4AD120  sizeof(ZC_sub_4AD120)
#pragma pack(pop)
void W_sub_4AD120()
{
	int v17;
	int v18;
	int a2;
	int v13;
	int v15;

	CopyMemory(&v17, &mNETWORK->mBuffer[1], 4);
	CopyMemory(&v18, &mNETWORK->mBuffer[5], 4);
	CopyMemory(&a2, &mNETWORK->mBuffer[9], 4);
	CopyMemory(&v13, &mNETWORK->mBuffer[13], 4);
	CopyMemory(&v15, &mNETWORK->mBuffer[17], 4);
	mMYINFO->mCheckSendItemPacket = 0;
	if (!mITEM->Search(mNPCUI->uInv[0][0]))
		return;
	if (!mITEM->Search(mNPCUI->uInv[1][0]))
		return;

	int npcMat1 = mNPCUI->uInv[NPC_MAT1][0];
	ITEM_FACTOR_FOR_CLIENT* npcEquip0 = (ITEM_FACTOR_FOR_CLIENT*)&mNPCUI->uInv[NPC_ITEM0][0];
	if (!v17)
	{
		if (v18 == 1)
		{
			GSOUND::Play(&mGDATA->mSOUND_05[84], 0, 100, 1);
			npcEquip0->iImprove = mUTIL->ChangeISValue(npcEquip0->iImprove, a2);
		}
		else
		{
			if (v18 != 2)
			{
				switch (v18)
				{
				case 3:
					npcEquip0->iImprove = mUTIL->ResetISValue(npcEquip0->iImprove);
					npcEquip0->iImprove = mUTIL->ResetIUValue(npcEquip0->iImprove);
					goto LABEL_21;
				case 4:
					npcEquip0->iImprove = mUTIL->SetIMValue(npcEquip0->iImprove, v15);
					goto LABEL_21;
				case 5:
					npcEquip0->iImprove = mUTIL->ResetISValue(npcEquip0->iImprove);
					goto LABEL_21;
				case 6:
					npcEquip0->iImprove = mUTIL->ResetIUValue(npcEquip0->iImprove);
					goto LABEL_21;
				}
				if (v18 != 11)
				{
					if (v18 == 12)
					{
						GSOUND::Play(&mGDATA->mSOUND_05[84], 0, 100, 1);
						npcEquip0->iImprove = mUTIL->ResetIUValue(npcEquip0->iImprove);
					}
					goto LABEL_21;
				}
			}
			GSOUND::Play(&mGDATA->mSOUND_05[84], 0, 100, 1);
			npcEquip0->iImprove = mUTIL->ChangeIUValue(npcEquip0->iImprove, v13);
		}
	LABEL_21:
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][3] = mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][4] = 0;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][5] = 0;
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = 0;
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = 0;
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = 0;
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		mBASICUI->Insert1(222);
		return;
	}
	if (v17 == 1)
	{
		GSOUND::Play(&mGDATA->mSOUND_05[85], 0, 100, 1);
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = mNPCUI->uInv[1][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = mNPCUI->uInv[1][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = mNPCUI->uInv[1][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][3] += mNPCUI->uInv[1][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][4] = mNPCUI->uInv[1][4];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][5] = mNPCUI->uInv[1][5];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = mNPCUI->uInv[1][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = mNPCUI->uInv[1][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = mNPCUI->uInv[1][6];
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		switch (v18)
		{
		case 1:
			mBASICUI->Insert1(2508);
			break;
		case 2:
			mBASICUI->Insert1(2509);
			break;
		case 3:
			mBASICUI->Insert1(2510);
			break;
		case 5:
			mBASICUI->Insert1(2551);
			break;
		case 6:
			mBASICUI->Insert1(2552);
			break;
		}
	}
}

#pragma pack(push, 1)
typedef struct {
	BYTE tProtocol;
	int v23;
	int v24;
	int v19;
	int v22[6];
} ZC_sub_4AD980;
#define ZCP_sub_4AD980  171
#define ZCS_sub_4AD980  sizeof(ZC_sub_4AD980)
#pragma pack(pop)
void W_sub_4AD980()
{
	int a4;
	int a5;
	int a6;
	int a7;
	int a8;
	ITEM_INFO* v20;
	int v21;
	int v23;
	int v24;
	int v19;
	int v22[6];
	int v25;

	CopyMemory(&v23, &mNETWORK->mBuffer[1], 4);
	CopyMemory(&v24, &mNETWORK->mBuffer[5], 4);
	CopyMemory(&v19, &mNETWORK->mBuffer[9], 4);
	CopyMemory(v22, &mNETWORK->mBuffer[13], 24);
	v25 = 0;
	a4 = 0;
	a5 = 0;
	a6 = 0;
	a7 = 0;
	a8 = 0;
	v21 = 0;
	switch (v23)
	{
	case 0:
		mMYINFO->mCheckSendItemPacket = 0;
		v20 = mITEM->Search(mNPCUI->uInv[0][0]);
		if (v20)
		{
			switch (v20->iSort)
			{
			case 6:
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
				GSOUND::Play(&mGDATA->mSOUND_05[303], 0, 100, 1);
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
				GSOUND::Play(&mGDATA->mSOUND_05[302], 0, 100, 1);
				break;
			default:
				break;
			}
			mMYINFO->mUseAvatar.aKillOtherTribe -= v19;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = v22[0];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = v22[1];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = v22[2];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] = v22[3];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = v22[4];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = v22[5];
			if (v24 == 1)
			{
				v21 = mUTIL->GetSocketAbility(mNPCUI->uInv[0][6], mNPCUI->uInv[0][7], mNPCUI->uInv[0][8], &a4, &a5, &a6, &a7, &a8);
				mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = 0;
				mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mUTIL->SetSocketInfo(1, v21, mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0]);
				mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = 0;
				mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = 0;
			}
			mNPCUI->nPage[0] = -1;
			mNPCUI->nPage[1] = -1;
			if (v24 == 12)
			{
				mNPCUI->nPage[2] = -1;
			}
			else if (v24 == 13)
			{
				mNPCUI->nPage[2] = -1;
				mNPCUI->nPage[3] = -1;
			}
			switch (v24)
			{
			case 1:
			case 2:
			case 3:
			case 4:
				mBASICUI->Insert1(222);
				break;
			case 11:
			case 12:
			case 13:
				mBASICUI->Insert1(2708);
				break;
			case 21:
				mBASICUI->Insert1(2710);
				break;
			}
		}
		break;
	case 1:
		mMYINFO->mCheckSendItemPacket = 0;
		v20 = mITEM->Search(mNPCUI->uInv[0][0]);
		if (v20)
		{
			switch (v20->iSort)
			{
			case 6:
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
				GSOUND::Play(&mGDATA->mSOUND_05[305], 0, 100, 1);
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
				GSOUND::Play(&mGDATA->mSOUND_05[304], 0, 100, 1);
				break;
			}
			int npcMat1 = mNPCUI->uInv[NPC_MAT1][0];
			ITEM_FACTOR_FOR_CLIENT* npcEquip0 = (ITEM_FACTOR_FOR_CLIENT*)&mNPCUI->uInv[NPC_ITEM0][0];
			mMYINFO->mUseAvatar.aKillOtherTribe -= v19;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= v19;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][3] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][4] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][5] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = 0;
			mNPCUI->nPage[0] = -1;
			mNPCUI->nPage[1] = -1;
			mBASICUI->Insert1(2622);
		}
		break;
	case 2:
		mMYINFO->mCheckSendItemPacket = 0;
		v20 = mITEM->Search(mNPCUI->uInv[0][0]);
		if (v20)
		{
			switch (v20->iSort)
			{
			case 6:
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
				GSOUND::Play(&mGDATA->mSOUND_05[305], 0, 100, 1);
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
				GSOUND::Play(&mGDATA->mSOUND_05[304], 0, 100, 1);
				break;
			default:
				break;
			}
			mMYINFO->mUseAvatar.aKillOtherTribe -= v19;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= v19;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][3] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][4] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][5] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = 0;
			mNPCUI->nPage[0] = -1;
			mNPCUI->nPage[1] = -1;
			mBASICUI->Insert1(2622);
		}
		break;
	case 3:
		mMYINFO->mCheckSendItemPacket = 0;
		v20 = mITEM->Search(mNPCUI->uInv[0][0]);
		if (v20)
		{
			mMYINFO->mUseAvatar.aKillOtherTribe -= v19;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= v19;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][3] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][4] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][5] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][0] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][1] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][2] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][3] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][4] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][5] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][0] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][1] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][2] = 0;
			mNPCUI->nPage[0] = -1;
			mNPCUI->nPage[1] = -1;
			mNPCUI->nPage[2] = -1;
			mBASICUI->Insert1(2622);
		}
		break;
	case 4:
		mMYINFO->mCheckSendItemPacket = 0;
		v20 = mITEM->Search(mNPCUI->uInv[0][0]);
		if (v20)
		{
			mMYINFO->mUseAvatar.aKillOtherTribe -= v19;
			mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= v19;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][3] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][4] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][5] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][0] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][1] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][2] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][3] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][4] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][5] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][0] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][1] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[2]][mNPCUI->nIndex[2]][2] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[3]][mNPCUI->nIndex[3]][0] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[3]][mNPCUI->nIndex[3]][1] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[3]][mNPCUI->nIndex[3]][2] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[3]][mNPCUI->nIndex[3]][3] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[3]][mNPCUI->nIndex[3]][4] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[3]][mNPCUI->nIndex[3]][5] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[3]][mNPCUI->nIndex[3]][0] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[3]][mNPCUI->nIndex[3]][1] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[3]][mNPCUI->nIndex[3]][2] = 0;
			mNPCUI->nPage[0] = -1;
			mNPCUI->nPage[1] = -1;
			mNPCUI->nPage[2] = -1;
			mNPCUI->nPage[3] = -1;
			mBASICUI->Insert1(2622);
		}
		break;
	}
}

#pragma pack(push, 1)
typedef struct {
	BYTE tProtocol;
	int v40;
	int v36;
	int v38;
	int v39;
} ZC_sub_4AEC70;
#define ZCP_sub_4AEC70  172
#define ZCS_sub_4AEC70  sizeof(ZC_sub_4AEC70)
#pragma pack(pop)
void W_sub_4AEC70()
{
	int v14;
	int v19;
	int v20;
	int v21;
	int v24;
	ITEM_INFO* v28;
	ITEM_INFO* v29;
	ITEM_INFO* v30;
	ITEM_INFO* v31;
	ITEM_INFO* v32;
	ITEM_INFO* v33;
	ITEM_INFO* v34;
	ITEM_INFO* v35;
	int v36;
	char tDrawString[1000];
	int v38;
	int v39;
	int v40;

	CopyMemory(&v40, &mNETWORK->mBuffer[1], 4);
	CopyMemory(&v36, &mNETWORK->mBuffer[5], 4);
	CopyMemory(&v38, &mNETWORK->mBuffer[9], 4);
	CopyMemory(&v39, &mNETWORK->mBuffer[13], 4);

	int npcMat1 = mNPCUI->uInv[NPC_MAT1][0];
	ITEM_FACTOR_FOR_CLIENT* npcEquip0 = (ITEM_FACTOR_FOR_CLIENT*)&mNPCUI->uInv[NPC_ITEM0][0];

	switch (v40)
	{
	case 0:
		mMYINFO->mCheckSendItemPacket = 0;
		v28 = mITEM->Search(mNPCUI->uInv[0][0]);
		if (v28)
		{
			switch (v28->iSort)
			{
			case 6:
				GSOUND::Play(&mGDATA->mSOUND_05[379], 0, 100, 1);
				v14 = v39;
				sprintf(tDrawString, mMESSAGE->Return(2624), v14);
				mBASICUI->Insert1(tDrawString);
				break;
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
				if (mUTIL->ReturnISValue(npcEquip0->iImprove) < 12)
					goto LABEL_6;
				goto LABEL_7;
			case 13:
			case 14:
			case 15:
			case 16:
			case 17:
			case 18:
			case 19:
			case 20:
			case 21:
				if (mUTIL->ReturnISValue(npcEquip0->iImprove) < 12)
					goto LABEL_9;
				goto LABEL_10;
			default:
				goto LABEL_11;
			}
			goto LABEL_11;
		}
		break;
	case 1:
		mMYINFO->mCheckSendItemPacket = 0;
		v29 = mITEM->Search(mNPCUI->uInv[0][0]);
		if (v29)
		{
			switch (v29->iSort)
			{
			case 6:
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
				if (mUTIL->ReturnISValue(npcEquip0->iImprove) >= 12)
					GSOUND::Play(&mGDATA->mSOUND_05[380], 0, 100, 1);
				else
					GSOUND::Play(&mGDATA->mSOUND_05[85], 0, 100, 1);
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
				if (mUTIL->ReturnISValue(npcEquip0->iImprove) >= 12)
					GSOUND::Play(&mGDATA->mSOUND_05[377], 0, 100, 1);
				else
					GSOUND::Play(&mGDATA->mSOUND_05[82], 0, 100, 1);
				break;
			default:
				goto LABEL_34;
			}
			goto LABEL_34;
		}
		break;
	case 2:
	case 3:
		mMYINFO->mCheckSendItemPacket = 0;
		v30 = mITEM->Search(mNPCUI->uInv[0][0]);
		if (v30)
		{
			switch (v30->iSort)
			{
			case 6:
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
				GSOUND::Play(&mGDATA->mSOUND_05[86], 0, 100, 1);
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
				GSOUND::Play(&mGDATA->mSOUND_05[83], 0, 100, 1);
				break;
			default:
				break;
			}
			mMYINFO->mUseAvatar.aMoney -= v36;
			npcEquip0->iImprove = v38;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
			mNPCUI->nPage[0] = -1;
			mNPCUI->nPage[1] = -1;
			mBASICUI->Insert1(2570);
		}
		break;
	case 5:
		mMYINFO->mCheckSendItemPacket = 0;
		v31 = mITEM->Search(mNPCUI->uInv[0][0]);
		if (v31)
		{
			switch (v31->iSort)
			{
			case 6:
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
				GSOUND::Play(&mGDATA->mSOUND_05[86], 0, 100, 1);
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
				GSOUND::Play(&mGDATA->mSOUND_05[83], 0, 100, 1);
				break;
			default:
				break;
			}
			mMYINFO->mUseAvatar.aMoney -= v36;
			npcEquip0->iImprove = v38;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
			mNPCUI->nPage[0] = -1;
			mNPCUI->nPage[1] = -1;
			mBASICUI->Insert1(2571);
		}
		break;
	case 6:
		mMYINFO->mCheckSendItemPacket = 0;
		v32 = mITEM->Search(mNPCUI->uInv[0][0]);
		if (v32)
		{
			switch (v32->iSort)
			{
			case 6:
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
				GSOUND::Play(&mGDATA->mSOUND_05[86], 0, 100, 1);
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
				GSOUND::Play(&mGDATA->mSOUND_05[83], 0, 100, 1);
				break;
			default:
				break;
			}
		LABEL_34:
			mMYINFO->mUseAvatar.aMoney -= v36;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
			mNPCUI->nPage[0] = -1;
			mNPCUI->nPage[1] = -1;
			mBASICUI->Insert1(223);
		}
		break;
	case 11:
	case 12:
	case 13:
		mMYINFO->mCheckSendItemPacket = 0;
		v33 = mITEM->Search(mNPCUI->uInv[0][0]);
		if (v33)
		{
			switch (v33->iSort)
			{
			case 6:
				GSOUND::Play(&mGDATA->mSOUND_05[379], 0, 100, 1);
				switch (v40)
				{
				case 11:
					v19 = v39;
					sprintf(tDrawString, mMESSAGE->Return(2624), v19);
					mBASICUI->Insert1(tDrawString);
					break;
				case 12:
					v20 = v39;
					sprintf(tDrawString, mMESSAGE->Return(2626), v20);
					mBASICUI->Insert1(tDrawString);
					break;
				case 13:
					v21 = v39;
					sprintf(tDrawString, mMESSAGE->Return(2627), v21);
					mBASICUI->Insert1(tDrawString);
					break;
				}
				break;
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
				if (mUTIL->ReturnISValue(npcEquip0->iImprove) < 12)
					LABEL_6 :
					GSOUND::Play(&mGDATA->mSOUND_05[84], 0, 100, 1);
				else
					LABEL_7 :
					GSOUND::Play(&mGDATA->mSOUND_05[379], 0, 100, 1);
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
				if (mUTIL->ReturnISValue(npcEquip0->iImprove) < 12)
					LABEL_9 :
					GSOUND::Play(&mGDATA->mSOUND_05[81], 0, 100, 1);
				else
					LABEL_10 :
					GSOUND::Play(&mGDATA->mSOUND_05[376], 0, 100, 1);
				break;
			default:
				break;
			}
		LABEL_11:
			mMYINFO->mUseAvatar.aMoney -= v36;
			npcEquip0->iImprove = v38;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
			mNPCUI->nPage[0] = -1;
			mNPCUI->nPage[1] = -1;
			mBASICUI->Insert1(222);
		}
		break;
	case 21:
	case 22:
		mMYINFO->mCheckSendItemPacket = 0;
		mMYINFO->mUseAvatar.aMoney -= v36;
		npcEquip0->iImprove = v38;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		if (v40 == 21)
		{
			mBASICUI->Insert1(2683);
		}
		else if (v40 == 22)
		{
			mBASICUI->Insert1(2680);
		}
		break;
	case 31:
	case 33:
		mMYINFO->mCheckSendItemPacket = 0;
		v34 = mITEM->Search(mNPCUI->uInv[0][0]);
		if (v34)
		{
			switch (v34->iSort)
			{
			case 6:
				GSOUND::Play(&mGDATA->mSOUND_05[379], 0, 100, 1);
				v24 = v39;
				sprintf(tDrawString, mMESSAGE->Return(2624), v24);
				mBASICUI->Insert1(tDrawString);
				break;
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
				if (mUTIL->ReturnISValue(npcEquip0->iImprove) >= 12)
					GSOUND::Play(&mGDATA->mSOUND_05[379], 0, 100, 1);
				else
					GSOUND::Play(&mGDATA->mSOUND_05[84], 0, 100, 1);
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
				if (mUTIL->ReturnISValue(npcEquip0->iImprove) >= 12)
					GSOUND::Play(&mGDATA->mSOUND_05[376], 0, 100, 1);
				else
					GSOUND::Play(&mGDATA->mSOUND_05[81], 0, 100, 1);
				break;
			default:
				break;
			}
			mMYINFO->mUseAvatar.aMoney -= v36;
			npcEquip0->iImprove = v38;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
			mNPCUI->nPage[0] = -1;
			mNPCUI->nPage[1] = -1;
			if (v40 == 31)
			{
				mBASICUI->Insert1(222);
			}
			else if (v40 == 33)
			{
				mBASICUI->Insert1(2680);
			}
		}
		break;
	case 32:
		mMYINFO->mCheckSendItemPacket = 0;
		v35 = mITEM->Search(mNPCUI->uInv[0][0]);
		if (v35)
		{
			switch (v35->iSort)
			{
			case 6:
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
				if (mUTIL->ReturnISValue(npcEquip0->iImprove) >= 12)
					GSOUND::Play(&mGDATA->mSOUND_05[380], 0, 100, 1);
				else
					GSOUND::Play(&mGDATA->mSOUND_05[85], 0, 100, 1);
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
				if (mUTIL->ReturnISValue(npcEquip0->iImprove) >= 12)
					GSOUND::Play(&mGDATA->mSOUND_05[377], 0, 100, 1);
				else
					GSOUND::Play(&mGDATA->mSOUND_05[82], 0, 100, 1);
				break;
			default:
				break;
			}
			mMYINFO->mUseAvatar.aMoney -= v36;
			npcEquip0->iImprove = v38;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
			mNPCUI->nPage[0] = -1;
			mNPCUI->nPage[1] = -1;
			mBASICUI->Insert1(2257);
		}
		break;
	}
}

#pragma pack(push, 1)
typedef struct {
	BYTE tProtocol;
	int v8;
	int v6;
	int v7[6];
} ZC_sub_4B0460;
#define ZCP_sub_4B0460  173
#define ZCS_sub_4B0460  sizeof(ZC_sub_4B0460)
#pragma pack(pop)
void W_sub_4B0460()
{
	int v8;
	int v6;
	int v7[6];

	CopyMemory(&v8, &mNETWORK->mBuffer[1], 4);
	CopyMemory(&v6, &mNETWORK->mBuffer[5], 4);
	CopyMemory(v7, &mNETWORK->mBuffer[9], 24);
	switch (v8)
	{
	case 0:
	case 10:
		mMYINFO->mCheckSendItemPacket = 0;
		GSOUND::Play(&mGDATA->mSOUND_05[303], 0, 100, 1);
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = v7[0];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = v7[1];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = v7[2];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] = v7[3];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = v7[4];
		mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = v7[5];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
		mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
		mNPCUI->nPage[0] = -1;
		mNPCUI->nPage[1] = -1;
		mNPCUI->nPage[2] = -1;
		mNPCUI->nPage[3] = -1;
		mMYINFO->mUseAvatar.aKillOtherTribe -= v6;
		mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= v6;
		mBASICUI->Insert1(2563);
		break;
	case 1:
		mBASICUI->Insert1(2569);
		break;
	case 2:
		mBASICUI->Insert1(2561);
		break;
	}
}

#pragma pack(push, 1)
typedef struct {
	BYTE tProtocol;
	int v11;
	int v10;
	int a2;
} ZC_sub_4B0860;
#define ZCP_sub_4B0860  175
#define ZCS_sub_4B0860  sizeof(ZC_sub_4B0860)
#pragma pack(pop)
void W_sub_4B0860()
{
	ITEM_INFO* v6;
	ITEM_INFO* v7;
	ITEM_INFO* v8;
	int v11;
	int v10;
	int a2;

	v11 = -1;
	v10 = 0;
	a2 = 0;
	CopyMemory(&v11, &mNETWORK->mBuffer[1], 4);
	CopyMemory(&v10, &mNETWORK->mBuffer[5], 4);
	CopyMemory(&a2, &mNETWORK->mBuffer[9], 4);


	int npcMat1 = mNPCUI->uInv[NPC_MAT1][0];
	ITEM_FACTOR_FOR_CLIENT* npcEquip0 = (ITEM_FACTOR_FOR_CLIENT*)&mNPCUI->uInv[NPC_ITEM0][0];
	switch (v11)
	{
	case 1:
		mMYINFO->mCheckSendItemPacket = 0;
		v6 = mITEM->Search(mNPCUI->uInv[0][0]);
		if (v6)
		{
			switch (v6->iSort)
			{
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
				GSOUND::Play(&mGDATA->mSOUND_05[84], 0, 100, 1);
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
				GSOUND::Play(&mGDATA->mSOUND_05[81], 0, 100, 1);
				break;
			default:
				break;
			}
			mMYINFO->mUseAvatar.aKillOtherTribe -= v10;
			npcEquip0->iImprove = mUTIL->SetIMValue(npcEquip0->iImprove, a2);
			npcEquip0->iImprove = mUTIL->ChangeIUValue(npcEquip0->iImprove, 1);
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
			mNPCUI->nPage[0] = -1;
			mNPCUI->nPage[1] = -1;
			mBASICUI->Insert1(222);
		}
		break;
	case 2:
		mMYINFO->mCheckSendItemPacket = 0;
		v7 = mITEM->Search(mNPCUI->uInv[0][0]);
		if (v7)
		{
			switch (v7->iSort)
			{
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
				GSOUND::Play(&mGDATA->mSOUND_05[85], 0, 100, 1);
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
				GSOUND::Play(&mGDATA->mSOUND_05[82], 0, 100, 1);
				break;
			default:
				break;
			}
			mMYINFO->mUseAvatar.aKillOtherTribe -= v10;
			npcEquip0->iImprove = mUTIL->ResetIUValue(npcEquip0->iImprove);
			npcEquip0->iImprove = mUTIL->ResetIMValue(npcEquip0->iImprove);
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
			mNPCUI->nPage[0] = -1;
			mNPCUI->nPage[1] = -1;
			mBASICUI->Insert1(2680);
		}
		break;
	case 3:
		mMYINFO->mCheckSendItemPacket = 0;
		v8 = mITEM->Search(mNPCUI->uInv[0][0]);
		if (v8)
		{
			switch (v8->iSort)
			{
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
				GSOUND::Play(&mGDATA->mSOUND_05[85], 0, 100, 1);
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
				GSOUND::Play(&mGDATA->mSOUND_05[82], 0, 100, 1);
				break;
			}
			mMYINFO->mUseAvatar.aKillOtherTribe -= v10;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
			mNPCUI->nPage[0] = -1;
			mNPCUI->nPage[1] = -1;
			mBASICUI->Insert1(223);
		}
		break;
	}
}

#pragma pack(push, 1)
typedef struct {
	BYTE tProtocol;
	int v6;
	int a1;
	int a2;
	int a3;
	int v7;
} ZC_sub_4B0F90;
#define ZCP_sub_4B0F90  176
#define ZCS_sub_4B0F90  sizeof(ZC_sub_4B0F90)
#pragma pack(pop)
void W_sub_4B0F90()
{
	ITEM_INFO* v2;

	int v6;
	int a1;
	int a2;
	int a3;
	int v7;

	v6 = -1;
	a1 = 0;
	a2 = 0;
	a3 = 0;
	v7 = 0;
	CopyMemory(&v6, &mNETWORK->mBuffer[1], 4);
	CopyMemory(&a1, &mNETWORK->mBuffer[5], 4);
	CopyMemory(&a2, &mNETWORK->mBuffer[9], 4);
	CopyMemory(&a3, &mNETWORK->mBuffer[13], 4);
	CopyMemory(&v7, &mNETWORK->mBuffer[17], 4);
	if (v6 == 1)
	{
		int npcMat1 = mNPCUI->uInv[NPC_MAT1][0];
		ITEM_FACTOR_FOR_CLIENT* npcEquip0 = (ITEM_FACTOR_FOR_CLIENT*)&mNPCUI->uInv[NPC_ITEM0][0];

		mMYINFO->mCheckSendItemPacket = 0;
		v2 = mITEM->Search(mNPCUI->uInv[0][0]);
		if (v2)
		{
			switch (v2->iSort)
			{
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
				GSOUND::Play(&mGDATA->mSOUND_05[84], 0, 100, 1);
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
				GSOUND::Play(&mGDATA->mSOUND_05[81], 0, 100, 1);
				break;
			default:
				break;
			}
			npcEquip0->iImprove = mUTIL->SetISIUIMValue(a1, a2, a3);
			npcEquip0->iImprove = mUTIL->SetIZValue(npcEquip0->iImprove, v7);
			mNPCUI->uInv[1][4] = 0;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][0];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][1];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][2];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][3] += mNPCUI->uInv[0][3];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][4] = npcEquip0->iImprove;
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][5] = mNPCUI->uInv[0][5];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = mNPCUI->uInv[1][0];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = mNPCUI->uInv[1][1];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = mNPCUI->uInv[1][2];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][3] += mNPCUI->uInv[1][3];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][4] = mNPCUI->uInv[1][4];
			mMYINFO->mUseAvatar.aInventory[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][5] = mNPCUI->uInv[1][5];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][0] = mNPCUI->uInv[0][6];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][1] = mNPCUI->uInv[0][7];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[0]][mNPCUI->nIndex[0]][2] = mNPCUI->uInv[0][8];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][0] = mNPCUI->uInv[1][6];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][1] = mNPCUI->uInv[1][7];
			mMYINFO->mUseAvatar.aInvenSocket[mNPCUI->nPage[1]][mNPCUI->nIndex[1]][2] = mNPCUI->uInv[1][8];
			mNPCUI->nPage[0] = -1;
			mNPCUI->nPage[1] = -1;
			mNPCUI->nPage[2] = -1;
			mNPCUI->nPage[3] = -1;
			mNPCUI->nPage[4] = -1;
			mNPCUI->nPage[5] = -1;
			mBASICUI->Insert1(2694);
		}
	}
}

void W_COSTUME_STATE2_RECV()
{
	int v0;

	CopyMemory(&v0, &mNETWORK->mBuffer[1], 4);
	mMYINFO->mCheckSendItemPacket = 0;
	mPLAY->mAVATAR_OBJECT[0].mDATA.aCostumeState = v0;
}

#pragma pack(push, 1)
typedef struct {
	BYTE tProtocol;
	BLOOD_SHOP tData;
} ZC_DEMAND_BLOOD_SHOP_RECV;
#define ZCP_DEMAND_BLOOD_SHOP_RECV  178
#define ZCS_DEMAND_BLOOD_SHOP_RECV  sizeof(ZC_DEMAND_BLOOD_SHOP_RECV)
#pragma pack(pop)
void W_DEMAND_BLOOD_SHOP_RECV()
{
	CopyMemory(&mNPCUI->unk1A, &mNETWORK->mBuffer[1], 4);
	CopyMemory(mNPCUI->mBloodShopData, &mNETWORK->mBuffer[5], sizeof(BLOOD_ITEM[50]));
	mNPCUI->mMaxPageBloodIndex = mNPCUI->unk1A / 10;
	mMYINFO->mCheckSendItemPacket = 0;
}

#pragma pack(push, 1)
typedef struct {
	BYTE tProtocol;
	int v5;
	int v6;
	int v3;
	int v2;
	int v4[6];
} ZC_BUY_BLOOD_SHOP_RECV;
#define ZCP_BUY_BLOOD_SHOP_RECV  179
#define ZCS_BUY_BLOOD_SHOP_RECV  sizeof(ZC_BUY_BLOOD_SHOP_RECV)
#pragma pack(pop)
void W_BUY_BLOOD_SHOP_RECV()
{
	int v5;
	int v6;
	int v3;
	int v2;
	int v4[6];

	CopyMemory(&v5, &mNETWORK->mBuffer[1], 4);
	CopyMemory(&v6, &mNETWORK->mBuffer[5], 4);
	CopyMemory(&v3, &mNETWORK->mBuffer[9], 4);
	CopyMemory(&v2, &mNETWORK->mBuffer[13], 4);
	CopyMemory(v4, &mNETWORK->mBuffer[17], 24);
	mMYINFO->mCheckSendItemPacket = 0;
	if (!v5)
	{
		mMYINFO->mUseAvatar.aBloodCoin = v6;
		mMYINFO->mUseAvatar.aInventory[v3][v2][0] = v4[0];
		mMYINFO->mUseAvatar.aInventory[v3][v2][1] = v4[1];
		mMYINFO->mUseAvatar.aInventory[v3][v2][2] = v4[2];
		mMYINFO->mUseAvatar.aInventory[v3][v2][3] = v4[3];
		mMYINFO->mUseAvatar.aInventory[v3][v2][4] = v4[4];
		mMYINFO->mUseAvatar.aInventory[v3][v2][5] = v4[5];
		mBASICUI->Insert1(681);
	}
}

void W_REGISTER_TOURNAMENT_RECV()
{
	ZCRECV(REGISTER_TOURNAMENT_RECV);
	if (!r->tResult)
	{
#ifdef TOURNAMENT_REGISTER
		mMYINFO_TournamentFlag = 1;
#endif
		mMBOXUI->Set(130, "You have successfully registered for the tournament.", aEmptyChar);
	}
	else
	{
		mMBOXUI->Set(130, "You failed to register for the tournament.", aEmptyChar);
}
}

void W_MESSAGE_ID_RECV()
{
	ZCRECV(MESSAGE_ID_RECV);
	if (r->tMessageId >= 1 && r->tMessageId <= 3000)
	{
		mBASICUI->Insert1(r->tMessageId - 1);
	}
}

void W_WORLD_CHAT_RECV()
{
	char tString[1000];

	ZCRECV(WORLD_CHAT_RECV);

#ifdef USE_EMOTION
	CreateEmotion(r->tContent);
#endif

#if defined(USE_ITEM_LINK_V2)
	ITEM_LINK_INFO tLink = { 0, };
	CreateChatLink(tString, r->tAvatarName, r->tContent, WORLD_CHAT, tLink);
#else
	sprintf(tString, "(World) [%s] is announcing: %s", r->tAvatarName, r->tContent);
#endif
	int tcl[4] = { 14, 33, 24, 44 };
	int tColor = tcl[r->tTribeRole];
	mBASICUI->Insert2(tString, tColor, r->tAvatarName);
}

void W_STELLAR_STATE_RECV()
{
	int i;
	ZCRECV(STELLAR_STATE_RECV);
	switch (r->tValue01)
	{
	case 1:
		if (!r->tValue00)
			mMYINFO->mUseAvatar.aStellarCoreIndex = r->tValue02;
		break;
	case 2:
		if (!r->tValue00)
			mMYINFO->mUseAvatar.aStellarCoreIndex = -1;
		break;
	case 3:
		if (!r->tValue00)
			mMYINFO->mUseAvatar.aStellarCoreIndex += 10;
		break;
	case 4:
		if (!r->tValue00)
			mMYINFO->mUseAvatar.aStellarCoreIndex -= 10;
		break;
	case 5:
		if (r->tValue00)
		{
			if (r->tValue00 == 1)
			{
				GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 1);
				mBASICUI->Insert1(15158);
			}
			else if (r->tValue00 == 2)
			{
				GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 1);
				mBASICUI->Insert1(117);
			}
		}
		else
		{
			if (IsRentItem(mMYINFO->mUseAvatar.aStellarCore[r->tValue02]))
			{
				mMYINFO->mUseAvatar.aInvenExpireDate[r->tValue03][r->tValue04] = mMYINFO->mUseAvatar.aStellarCoreExpireDate[r->tValue02];
			}
			mMYINFO->mUseAvatar.aStellarCore[r->tValue02] = 0;
			mMYINFO->mUseAvatar.aStellarCoreIndex = -1;
			for (i = r->tValue02; i < 9; ++i)
			{
				mMYINFO->mUseAvatar.aStellarCore[i] = mMYINFO->mUseAvatar.aStellarCore[i + 1];
				mMYINFO->mUseAvatar.aStellarCoreExpireDate[i] = mMYINFO->mUseAvatar.aStellarCoreExpireDate[i + 1];
			}
			mMYINFO->mUseAvatar.aStellarCore[9] = 0;
			mMYINFO->mUseAvatar.aStellarCoreExpireDate[9] = 0;
			mMYINFO->mUseAvatar.aInventory[r->tValue03][r->tValue04][0] = r->tValue06;
			mMYINFO->mUseAvatar.aInventory[r->tValue03][r->tValue04][1] = r->tValue05 % 8;
			mMYINFO->mUseAvatar.aInventory[r->tValue03][r->tValue04][2] = r->tValue05 / 8;
			mMYINFO->mUseAvatar.aInventory[r->tValue03][r->tValue04][3] = 0;
			mMYINFO->mUseAvatar.aInventory[r->tValue03][r->tValue04][4] = 0;
			mMYINFO->mUseAvatar.aInventory[r->tValue03][r->tValue04][5] = 0;
			GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 1);
			mBASICUI->Insert1(1519);
		}
		break;
	}
}

void W_SET_INVENTORY_ITEM_RECV()
{
	ZCRECV(SET_INVENTORY_ITEM_RECV);

	mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue[0];
	mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][1] = r->tValue[1];
	mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][2] = r->tValue[2];
	mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][3] = r->tValue[3];
	mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][4] = r->tValue[4];
	mMYINFO->mUseAvatar.aInventory[r->tPage][r->tIndex][5] = r->tValue[5];
	mMYINFO->mUseAvatar.aInvenSocket[r->tPage][r->tIndex][0] = 0;
	mMYINFO->mUseAvatar.aInvenSocket[r->tPage][r->tIndex][1] = 0;
	mMYINFO->mUseAvatar.aInvenSocket[r->tPage][r->tIndex][2] = 0;
	mMYINFO->mUseAvatar.aInvenExpireDate[r->tPage][r->tIndex] = 0;
}

void W_GET_REWARD_ITEM_RECV()
{
	ZCRECV(GET_REWARD_ITEM_RECV);
	CopyMemory(mDREWARD_UI->mRewardItem, r->tRewardItem, 4*7);
	mDREWARD_UI->mRewardDay = r->tRewardDay;
}

void W_CLAIM_REWARD_ITEM_RECV()
{
	ZCRECV(CLAIM_REWARD_ITEM_RECV);
	switch (r->tResult)
	{
	case 0:
		mMYINFO->mUseAvatar.aInventory[r->tInvenPage][r->tInvenX][0] = r->tValue[0];
		mMYINFO->mUseAvatar.aInventory[r->tInvenPage][r->tInvenX][1] = r->tInvenY % 8;
		mMYINFO->mUseAvatar.aInventory[r->tInvenPage][r->tInvenX][2] = r->tInvenY / 8;
		mMYINFO->mUseAvatar.aInventory[r->tInvenPage][r->tInvenX][3] = r->tValue[3];
#ifndef USE_ENCHANT_COSTUME
		mMYINFO->mUseAvatar.aInventory[r->tValue03][r->tValue04][4] = 0;
#else
		mMYINFO->mUseAvatar.aInventory[r->tInvenPage][r->tInvenX][4] = r->tValue[4];
#endif
		mMYINFO->mUseAvatar.aInventory[r->tInvenPage][r->tInvenX][5] = 0;

		mDREWARD_UI->mRewardDay++;
		if (mDREWARD_UI->mRewardDay > 7)
			mDREWARD_UI->mRewardDay = 7;

		mBASICUI->Insert1("Claimed Success!");
		return;
	case 1:
		mBASICUI->Insert1("Failed, You already claimed this day.");
		return;
	case 2:
		mBASICUI->Insert1("Failed, Inventory Full");
		return;
	default:
		mBASICUI->Insert1("Claimed Failed!");
		return;
	}
}

void W_PET_MOVE_RECV(void)
{
	ZCRECV(PET_MOVE_RECV);
}

void WORKER::Free(void)
{
}


BOOL WORKER::Init(void)
{
	for (int i = 0; i < MAX_WORKER_FUNCTION; i++)
	{
		mWORKER->mPacketSize[i] = 0;
		W_FUNCTION[i].PROC = NULL;
	}
	NORMAL_WORK(REGISTER_AVATAR_RECV);
	NORMAL_WORK(BROADCAST_WORLD_INFO);
	NORMAL_WORK(AUTO_CHECK_ASK_SEND);
	NORMAL_WORK(AVATAR_ACTION_RECV);
	NORMAL_WORK(AVATAR_EFFECT_VALUE_INFO);
	NORMAL_WORK(AVATAR_CHANGE_INFO_1);
	NORMAL_WORK(MONSTER_ACTION_RECV);
	NORMAL_WORK(ITEM_ACTION_RECV);
	NORMAL_WORK(DEPUTY_PSHOP_ACTION_RECV);
	NORMAL_WORK(GENERAL_NOTICE_RECV);
	NORMAL_WORK(PROCESS_ATTACK_RECV);
	NORMAL_WORK(AVATAR_CHANGE_INFO_2);
	NORMAL_WORK(PROCESS_DATA_RECV);
	NORMAL_WORK(DEMAND_ZONE_SERVER_INFO_2_RESULT);
	NORMAL_WORK(USE_HOTKEY_ITEM_RECV);
	NORMAL_WORK(USE_INVENTORY_ITEM_RECV);
	NORMAL_WORK(RUNE_SYSTEM_RECV);
	NORMAL_WORK(IMPROVE_ITEM_RECV);
	NORMAL_WORK(ADD_ITEM_RECV);
	NORMAL_WORK(EXCHANGE_ITEM_RECV);
	NORMAL_WORK(HIGH_ITEM_RECV);
	NORMAL_WORK(LOW_ITEM_RECV);
	NORMAL_WORK(MAKE_ITEM_RECV);
	NORMAL_WORK(MAKE_SKILL_RECV);
	NORMAL_WORK(START_PSHOP_RECV);
	NORMAL_WORK(END_PSHOP_RECV);
	NORMAL_WORK(DEMAND_PSHOP_RECV);
	NORMAL_WORK(PSHOP_ITEM_INFO_RECV);
	NORMAL_WORK(BUY_PSHOP_RECV);
	NORMAL_WORK(GET_DEPUTY_PSHOP_RECV);
	NORMAL_WORK(SET_DEPUTY_PSHOP_RECV);
	NORMAL_WORK(SET_DEPUTY_PSHOP_MONEY_RECV);
	NORMAL_WORK(PROCESS_QUEST_RECV);
	NORMAL_WORK(CHANGE_TO_TRIBE4_RECV);
	NORMAL_WORK(GENERAL_CHAT_RECV);
	NORMAL_WORK(SECRET_CHAT_RECV);
	NORMAL_WORK(GENERAL_SHOUT_RECV);
	NORMAL_WORK(GET_CASH_SIZE_RECV);
	NORMAL_WORK(BUY_CASH_ITEM_RECV);
	NORMAL_WORK(DUEL_ASK_RECV);
	NORMAL_WORK(DUEL_CANCEL_RECV);
	NORMAL_WORK(DUEL_ANSWER_RECV);
	NORMAL_WORK(DUEL_START_RECV);
	NORMAL_WORK(DUEL_TIME_INFO);
	NORMAL_WORK(DUEL_END_RECV);
	NORMAL_WORK(TRADE_ASK_RECV);
	NORMAL_WORK(TRADE_CANCEL_RECV);
	NORMAL_WORK(TRADE_ANSWER_RECV);
	NORMAL_WORK(TRADE_START_RECV);
	NORMAL_WORK(TRADE_STATE_RECV);
	NORMAL_WORK(TRADE_MENU_RECV);
	NORMAL_WORK(TRADE_END_RECV);
	NORMAL_WORK(FRIEND_ASK_RECV);
	NORMAL_WORK(FRIEND_CANCEL_RECV);
	NORMAL_WORK(FRIEND_ANSWER_RECV);
	NORMAL_WORK(FRIEND_MAKE_RECV);
	NORMAL_WORK(FRIEND_FIND_RECV);
	NORMAL_WORK(FRIEND_DELETE_RECV);
	NORMAL_WORK(TEACHER_ASK_RECV);
	NORMAL_WORK(TEACHER_CANCEL_RECV);
	NORMAL_WORK(TEACHER_ANSWER_RECV);
	NORMAL_WORK(TEACHER_START_RECV);
	NORMAL_WORK(TEACHER_END_RECV);
	NORMAL_WORK(TEACHER_STATE_RECV);
	NORMAL_WORK(PARTY_ASK_RECV);
	NORMAL_WORK(PARTY_CANCEL_RECV);
	NORMAL_WORK(PARTY_ANSWER_RECV);
	NORMAL_WORK(PARTY_MAKE_INFO);
	NORMAL_WORK(PARTY_JOIN_INFO);
	NORMAL_WORK(PARTY_CHAT_RECV);
	NORMAL_WORK(PARTY_LEAVE_RECV);
	NORMAL_WORK(PARTY_EXILE_RECV);
	NORMAL_WORK(PARTY_BREAK_RECV);
	NORMAL_WORK(GUILD_ASK_RECV);
	NORMAL_WORK(GUILD_CANCEL_RECV);
	NORMAL_WORK(GUILD_ANSWER_RECV);
	NORMAL_WORK(GUILD_WORK_RECV);
	NORMAL_WORK(GUILD_NOTICE_RECV);
	NORMAL_WORK(GUILD_CHAT_RECV);
	NORMAL_WORK(GUILD_FIND_RECV);
	NORMAL_WORK(GUILD_LOGIN_INFO);
	NORMAL_WORK(TRIBE_WORK_RECV);
	NORMAL_WORK(TRIBE_NOTICE_RECV);
	NORMAL_WORK(TRIBE_CHAT_RECV);
	NORMAL_WORK(TRIBE_BANK_RECV);
	NORMAL_WORK(TRIBE_VOTE_RECV);
	NORMAL_WORK(TRIBE_ALLIANCE_INFO);
	NORMAL_WORK(BROADCAST_INFO_RECV);
	NORMAL_WORK(049_TYPE_BATTLE_INFO);
	NORMAL_WORK(051_TYPE_BATTLE_INFO);
	NORMAL_WORK(GM_COMMAND_INFO);
	NORMAL_WORK(RETURN_TO_AUTO_ZONE);
	NORMAL_WORK(CHECK_N_PROTECT_1);
	NORMAL_WORK(194_TYPE_BATTLE_INFO);
	NORMAL_WORK(FFA_TYPE_BATTLE_INFO);
	NORMAL_WORK(194_TYPE_BATTLE_COUNTDOWN);
	NORMAL_WORK(335_TYPE_BATTLE_COUNTDOWN);
	NORMAL_WORK(ANIMAL_STATE_RECV);
	NORMAL_WORK(267_TYPE_BATTLE_INFO);
	NORMAL_WORK(241_TYPE_BATTLE_INFO);
	NORMAL_WORK(MAKE_PET_RECV);
	NORMAL_WORK(DESTROY_ITEM_RECV);
	NORMAL_WORK(270_TYPE_BATTLE_INFO);
	NORMAL_WORK(COSTUME_STATE_RECV);
	NORMAL_WORK(GET_CASH_ITEM_INFO_RECV);
	NORMAL_WORK(UPDATE_CASH_ITEM_INFO);
	NORMAL_WORK(GET_ZONE_CONNECT_USER_RECV);
	NORMAL_WORK(SKY_UP_ITEM_RECV);
	NORMAL_WORK(CONTINUE_SKILL_STAT_RECV);
	NORMAL_WORK(CONTINUE_SKILL_USE_RECV);
	NORMAL_WORK(DICE_BATTLE_RECV);
	NORMAL_WORK(297_TYPE_REMAIN_INFO);
	NORMAL_WORK(297_TYPE_REMAIN_MONSTER_INFO);
	NORMAL_WORK(SOCKET_ITEM_RECV);
	NORMAL_WORK(MULTI_ITEM_CREATE_RECV);
	NORMAL_WORK(PCROOM_PET_RECV);
	NORMAL_WORK(ONLINE_EVENT_RECV);
	NORMAL_WORK(SET_HOTKEY_INVENTORY_RECV);
	NORMAL_WORK(CANCEL_HOISUNDO_OK_RECV);
	NORMAL_WORK(AUTO_CONFIG_RECV);
	NORMAL_WORK(REFINE_ITEM_RECV);
	NORMAL_WORK(88_TYPE_INFO);
	NORMAL_WORK(SAMGUNDO_CENTER_INFO);
	NORMAL_WORK(FISHING_STATE_RECV);
	NORMAL_WORK(FISHING_RESULT_RECV);
	NORMAL_WORK(FISHING_REWARD_RECV);
	NORMAL_WORK(DECIDE_CHALLENGE_FOURGUILD_RECV);
	NORMAL_WORK(FOUR_GUILD_REMAIN_INFO);
	NORMAL_WORK(TRAP_POSITION_RECV);
	NORMAL_WORK(FOUR_GUILD_CHALLENGE_RECV);
	NORMAL_WORK(5_TYPE_REMAIN_INFO);
	NORMAL_WORK(ADD_USER_INVENTORY_ITEM_RECV);
	NORMAL_WORK(TRIBE_NOTIFY_RECV);
	NORMAL_WORK(54_TYPE_REMAIN_INFO);
	NORMAL_WORK(54_TYPE_FAILED);
	NORMAL_WORK(54_TYPE_OCCUPATION);
	NORMAL_WORK(CAPSULE_ITEM_BUY_RECV);
	NORMAL_WORK(PAT_ACTION_RECV);
	NORMAL_WORK(SERVICE_MOVE_RECV);
	NORMAL_WORK(HERORANK_INFO_RECV);
	NORMAL_WORK(HEROREWARD_RECV);
	NORMAL_WORK(LASTHERORANK_INFO_RECV);
	NORMAL_WORK(CHUGSOUNG_WAR_UP_RECV);
	NORMAL_WORK(BROADCAST_CHUGSOUNG_INFO);
	NORMAL_WORK(BROADCAST_CHUGSOUNG_REPAIR_INFO);
	NORMAL_WORK(LIMIT_MONSTER_SUMMON_LIMIT_RECV);
	NORMAL_WORK(SOCKET_SLOT_INSERT_RECV);
	NORMAL_WORK(319_TYPE_BATTLE_TIME);
	NORMAL_WORK(319_TYPE_BATTLE_INFO);
	NORMAL_WORK(319_TYPE_BATTLE_STATE);
	NORMAL_WORK(MISSION_COMPLETE_RECV);
	NORMAL_WORK(UP_LEVEL_ITEM_RECV);
	NORMAL_WORK(DRUNK_INFO_RECV);
	NORMAL_WORK(324_TYPE_BATTLE_STATE);
	NORMAL_WORK(MAKE_ITEM2_RECV);
	NORMAL_WORK(sub_4AD120);
	NORMAL_WORK(sub_4AD980);
	NORMAL_WORK(sub_4AEC70);
	NORMAL_WORK(sub_4B0460);
	NORMAL_WORK(sub_4B0860);
	NORMAL_WORK(sub_4B0F90);
	NORMAL_WORK(COSTUME_STATE2_RECV);
	NORMAL_WORK(DEMAND_BLOOD_SHOP_RECV);
	NORMAL_WORK(BUY_BLOOD_SHOP_RECV);
	NORMAL_WORK(REGISTER_TOURNAMENT_RECV);
	NORMAL_WORK(MESSAGE_ID_RECV);
	NORMAL_WORK(WORLD_CHAT_RECV);
	NORMAL_WORK(STELLAR_STATE_RECV);
	NORMAL_WORK(SET_INVENTORY_ITEM_RECV);
	NORMAL_WORK(GET_REWARD_ITEM_RECV);
	NORMAL_WORK(CLAIM_REWARD_ITEM_RECV);
	NORMAL_WORK(PET_MOVE_RECV);

	return TRUE;
}
