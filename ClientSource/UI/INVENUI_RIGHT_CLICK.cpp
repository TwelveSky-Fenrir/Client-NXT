#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#include "function.h"
#include "use_inventory.h"

#ifdef LNW33
#include "lnw33item.h"
#endif

#include "safestring.h"

extern int ReturnExchangeSet(int iIndex, int tFrom, int tTo);
extern BOOL IsAAW(int iIndex);
extern BOOL CheckPossibleExchangeItem(ITEM_INFO* a1);

void SPlaySoundAndShowMsgBox(int tPage, int tIndex, int boxMsgId, int boxIndex = 7)
{
	mMYINFO->mUseInventoryPage = tPage;
	mMYINFO->mUseInventoryIndex = tIndex;
	GSOUND::PlayClick();
	mCBOXUI->Set(boxIndex, boxMsgId, aEmptyChar);
}

void SUSE_2998(int tPage, int tIndex, ITEM_INFO* a1)
{
	char tString[1000] = { 0, };

	mMYINFO->mUseInventoryPage = tPage;
	mMYINFO->mUseInventoryIndex = tIndex;
	sprintf(tString, mMESSAGE->Return(2998), a1->iName);
	GSOUND::PlayClick();
	mCBOXUI->Set(7, tString, aEmptyChar);
}

void SAHS_5H(int tPage, int tIndex)
{
	SPlaySoundAndShowMsgBox(tPage, tIndex, 1864);
}

void SAHS_DAY(int tPage, int tIndex)
{
	SPlaySoundAndShowMsgBox(tPage, tIndex, 1870);
}

void SUSE_SOS_HOUR(int tPage, int tIndex)
{
	if (mMYINFO->mUseAvatar.aLevel1 < 100)
	{
		mBASICUI->Insert1(854);
		return;
	}
	SPlaySoundAndShowMsgBox(tPage, tIndex, 855);
}

void SUSE_HV(int tPage, int tIndex, ITEM_INFO* a1)
{
	SUSE_2998(tPage, tIndex, a1);
	//GSOUND::PlayClick();
	//mMYINFO->mUseInventoryPage = tPage;
	//mMYINFO->mUseInventoryIndex = tIndex;
	//if (iIndex == 807)
	//{
	//    sprintf(tString, mMESSAGE->Return(2998), a1->iName);
	//    mCBOXUI->Set(7, tString, aEmptyChar);
	//}
	//else if (iIndex == 1141)
	//    mCBOXUI->Set(7, 848, aEmptyChar);
	//else if (iIndex == 1141)
	//    mCBOXUI->Set(7, 997, aEmptyChar);
	//else
	//    mCBOXUI->Set(7, 645, aEmptyChar);
}

void SUSE_SV(int tPage, int tIndex, ITEM_INFO* a1)
{
	SUSE_2998(tPage, tIndex, a1);
	//GSOUND::PlayClick();
	//mMYINFO->mUseInventoryPage = tPage;
	//mMYINFO->mUseInventoryIndex = tIndex;
	//if (a1->iIndex == 1140)
	//    mCBOXUI->Set(7, 851, aEmptyChar);
	//else if (a1->iIndex == 1357)
	//    mCBOXUI->Set(7, 998, aEmptyChar);
	//else
	//    mCBOXUI->Set(7, 646, aEmptyChar);
}

void SAB_DAY(int tPage, int tIndex)
{
	SPlaySoundAndShowMsgBox(tPage, tIndex, 1649);
}

void SUSE_PC(int tPage, int tIndex, int msgID)
{
	SPlaySoundAndShowMsgBox(tPage, tIndex, msgID);
}

void SUSE_SOL(int tPage, int tIndex)
{
	SPlaySoundAndShowMsgBox(tPage, tIndex, 803);
}
void SUSE_SOB(int tPage, int tIndex)
{
	SPlaySoundAndShowMsgBox(tPage, tIndex, 802);
}

void SUSE_PROTECT_DIE(int tPage, int tIndex)
{
	SPlaySoundAndShowMsgBox(tPage, tIndex, 800);
}

void SUSE_GUILD_SCROLL(int tPage, int tIndex)
{
	if (!strcmp(mMYINFO->mUseAvatar.aGuildName, aEmptyChar))
	{
		mBASICUI->Insert1(1715);
		return;
	}
	SPlaySoundAndShowMsgBox(tPage, tIndex, 1713);

	//int iIndex = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0];
	//mCBOXUI->Set(7, a1->iIndex == 558 ? 2024 : 1713, aEmptyChar);
	//a1->iIndex == 558 ? 2024 : 1713
}

void SUSE_STAT_CLEAN_L(int tPage, int tIndex)
{
	if (mMYINFO->mUseAvatar.aLevel1 < 113 || mMYINFO->mUseAvatar.aLevel1 > 145)
	{
		mBASICUI->Insert1(672);
		return;
	}
	if (mMYINFO->mUseAvatar.aLevel2 <= 0)
	{
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mINVENUI->uType = 4;
		mINVENUI->mSelectStatusType = 0;
	}
	else
	{
		mBASICUI->Insert1(672);
	}
}

void SUSE_TITLE_REMOVE(int tPage, int tIndex, ITEM_INFO* a1)
{
	if (mMYINFO->mUseAvatar.aTitle >= 1)
	{
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, a1->iIndex == 1494 ? mMESSAGE->Return(1636) : mMESSAGE->Return(1638), aEmptyChar);
	}
	else
	{
		mBASICUI->Insert1(1640);
	}
}

#define LLABEL_914 mBASICUI->Insert1(914)
#define LLABEL_2394 mBASICUI->Insert1(908)

void SUSE_ANIMAL_TIME(int tPage, int tIndex)
{
	int k;
	for (k = 0; k < MAX_AVATAR_ANIMAL_NUM
		&& !mMYINFO->mUseAvatar.aAnimal[k];
		k++)
		;
	if (k == MAX_AVATAR_ANIMAL_NUM)
	{
		mBASICUI->Insert1(909);
	}
	else
	{
		SPlaySoundAndShowMsgBox(tPage, tIndex, 913);
	}
}

void SUSE_TIGER1(int tPage, int tIndex)
{
	int k;
	for (k = 0; k < MAX_AVATAR_ANIMAL_NUM
		&& mMYINFO->mUseAvatar.aAnimal[k] != ANIMAL_NUM_TIGER1
		&& mMYINFO->mUseAvatar.aAnimal[k] != 7011
#ifdef GIFT_EVENT
		&& mMYINFO->mUseAvatar.aAnimal[k] != 8301
#endif
		;
		k++
		)
		;
	if (k < MAX_AVATAR_ANIMAL_NUM)
	{
		LLABEL_2394;
		return;
	}
	for (k = 0; k < MAX_AVATAR_ANIMAL_NUM && mMYINFO->mUseAvatar.aAnimal[k]; k++)
		;
	if (k == MAX_AVATAR_ANIMAL_NUM)
	{
		LLABEL_914;
	}
	else
	{
		SPlaySoundAndShowMsgBox(tPage, tIndex, 910);
	}
}
void SUSE_TIGER2(int tPage, int tIndex)
{
	int k;
	for (k = 0; k < MAX_AVATAR_ANIMAL_NUM
		&& mMYINFO->mUseAvatar.aAnimal[k] != ANIMAL_NUM_TIGER2
		&& mMYINFO->mUseAvatar.aAnimal[k] != 559
		&& mMYINFO->mUseAvatar.aAnimal[k] != 17044
#ifdef GIFT_EVENT
		&& mMYINFO->mUseAvatar.aAnimal[k] != 8304
#endif
		;
		k++
		)
		;
	if (k < MAX_AVATAR_ANIMAL_NUM)
	{
		LLABEL_2394;
		return;
	}
	for (k = 0; k < MAX_AVATAR_ANIMAL_NUM && mMYINFO->mUseAvatar.aAnimal[k]; k++)
		;
	if (k == MAX_AVATAR_ANIMAL_NUM)
	{
		LLABEL_914;
	}
	else
	{
		SPlaySoundAndShowMsgBox(tPage, tIndex, 1229);
	}
}

void InvToCraft(int tMatIndex, int tPage, int tIndex)
{
	mNPCUI->nPage[tMatIndex] = tPage;
	mNPCUI->nIndex[tMatIndex] = tIndex;
	mNPCUI->uInv[tMatIndex][0] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0];
	mNPCUI->uInv[tMatIndex][1] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1];
	mNPCUI->uInv[tMatIndex][2] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2];
	mNPCUI->uInv[tMatIndex][3] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3];
	mNPCUI->uInv[tMatIndex][4] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4];
	mNPCUI->uInv[tMatIndex][5] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5];
	mNPCUI->uInv[tMatIndex][6] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0];
	mNPCUI->uInv[tMatIndex][7] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1];
	mNPCUI->uInv[tMatIndex][8] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2];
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

void CraftToInv(int tMatIndex, int tPage, int tIndex)
{
	mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] = mNPCUI->uInv[tMatIndex][0];
	mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1] = mNPCUI->uInv[tMatIndex][1];
	mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2] = mNPCUI->uInv[tMatIndex][2];
	mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3] = mNPCUI->uInv[tMatIndex][3];
	mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4] = mNPCUI->uInv[tMatIndex][4];
	mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5] = mNPCUI->uInv[tMatIndex][5];
	mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0] = mNPCUI->uInv[tMatIndex][6];
	mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1] = mNPCUI->uInv[tMatIndex][7];
	mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2] = mNPCUI->uInv[tMatIndex][8];
	mNPCUI->nPage[tMatIndex] = -1;
	mNPCUI->nIndex[tMatIndex] = 0;
	mNPCUI->uInv[tMatIndex][0] = 0;
	mNPCUI->uInv[tMatIndex][1] = 0;
	mNPCUI->uInv[tMatIndex][2] = 0;
	mNPCUI->uInv[tMatIndex][3] = 0;
	mNPCUI->uInv[tMatIndex][4] = 0;
	mNPCUI->uInv[tMatIndex][5] = 0;
	mNPCUI->uInv[tMatIndex][6] = 0;
	mNPCUI->uInv[tMatIndex][7] = 0;
	mNPCUI->uInv[tMatIndex][8] = 0;
}

BOOL CheckInventoryPageAndIndex(int tPage, int tIndex)
{
	if (tPage < 0 || tPage >= MAX_INVENTORY_PAGE_NUM || tIndex < 0 || tIndex >= MAX_INVENTORY_SLOT_NUM)
		return FALSE;
	return TRUE;
}

BOOL SetNpcUInv(int tPage, int tIndex, int tIndex2)
{
	mNPCUI->nPage[tIndex2] = tPage;
	mNPCUI->nIndex[tIndex2] = tIndex;
	mNPCUI->uInv[tIndex2][0] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0];
	mNPCUI->uInv[tIndex2][1] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1];
	mNPCUI->uInv[tIndex2][2] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2];
	mNPCUI->uInv[tIndex2][3] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3];
	mNPCUI->uInv[tIndex2][4] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4];
	mNPCUI->uInv[tIndex2][5] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5];
	mNPCUI->uInv[tIndex2][6] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0];
	mNPCUI->uInv[tIndex2][7] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1];
	mNPCUI->uInv[tIndex2][8] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2];
	mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] = 0;
	mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1] = 0;
	mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2] = 0;
	mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3] = 0;
	mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4] = 0;
	mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5] = 0;
	mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0] = 0;
	mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1] = 0;
	mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2] = 0;
	return 1;
}

bool IsValidRuneItem(int itemIndex)
{
	return (itemIndex >= 93514 && itemIndex <= 93517);
}

bool IsRuneSlotAvailable(int tRuneIndex)
{
	return mMYINFO->mUseAvatar.aRuneSystem[tRuneIndex] == 0;
}
void InvToRune(int tRuneIndex, int tPage, int tIndex)
{
	int itemIndex = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0];
	if (itemIndex <= 0 || !IsValidRuneItem(itemIndex) || !IsRuneSlotAvailable(tRuneIndex))
		return;

	mTRANSFER->T_RUNE_SYSTEM_SEND(0, tRuneIndex, itemIndex, tPage, tIndex);

	GSOUND::PlayClick();
}
void RuneToInv(int tRuneIndex)
{
	int itemIndex = mMYINFO->mUseAvatar.aRuneSystem[tRuneIndex];
	if (itemIndex <= 0)
		return;

	int tPage = -1;
	int tIndex = -1;
	mTRANSFER->T_RUNE_SYSTEM_SEND(1, tRuneIndex, itemIndex, tPage, tIndex);

	GSOUND::PlayClick();
}
BOOL bInvIsCostume = FALSE;
BOOL bInvIsStellar = FALSE;
BOOL INVENUI::AskUseItem(int mX, int mY)
{
	int vReturnValue;
	int tResult;
	int tMaterialRate;
	int tSocketVal[5] = { 0, };
	int tSocketNum;
	int i, j, k;
	ITEM_INFO* a1;
	int tX, tY;
	SKILL_INFO* v851;
	int tIndex, tIndex2;
	int tPage, tPage2;
	char tString[1000] = { 0, };
	char tString2[1000] = { 0, };
	int tMixISort;
	ITEM_INFO* v856;
	int index01;

	if (!mActive || uType != 1)
		return 0;

	memset(tString, 0, sizeof(tString));
	memset(tString2, 0, sizeof(tString2));
	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	GetInventory1(mX, mY, 0, 0, &tPage, &tIndex, &tX, &tY, -1);
	if (mIsOpenRune)
	{
		int tRuneIndex = mINVENUI->GetRuneIndex1(mX, mY, -1);
		if (tRuneIndex != -1)
		{
			if (mMYINFO->mUseAvatar.aRuneSystem[tRuneIndex] > 0)
			{
				RuneToInv(tRuneIndex);
				return 1;
			}
		}

		if (tPage != -1 && tIndex != -1)
		{
			int emptySlot = -1;
			for (int i = 0; i < 4; i++)
			{
				if (mMYINFO->mUseAvatar.aRuneSystem[i] == 0)
				{
					emptySlot = i;
					break;
				}
			}

			if (emptySlot != -1)
			{
				int slot = -1;
				int itemIndex = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0];
				if (itemIndex == 93514 && mMYINFO->mUseAvatar.aRuneSystem[0] == 0)
				{
					slot = 0;
				}
				else if (itemIndex == 93515 && mMYINFO->mUseAvatar.aRuneSystem[1] == 0)
				{
					slot = 1;
				}
				else if (itemIndex == 93516 && mMYINFO->mUseAvatar.aRuneSystem[2] == 0)
				{
					slot = 2;
				}
				else if (itemIndex == 93517 && mMYINFO->mUseAvatar.aRuneSystem[3] == 0)
				{
					slot = 3;
				}

				if (slot != -1)
				{
					InvToRune(slot, tPage, tIndex);
					return 1;
				}
			}
		}
	}
	switch (mNPCUI->nWorkIdx)
	{
	case 6:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (a1->iIndex == 837)
		{
			mBASICUI->Insert1(2294);
		}
		else if (mUTIL->FindEmptyStoreSlot(&tPage2, &tIndex2))
		{
			if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
			{
				mPLAY->PROCESS_DATA_SEND_250(tPage, tIndex, mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3], tPage2, tIndex2, 0, 0);
				mCHOICEUI->m01Active = 1;
				mMYINFO->mCheckSendItemPacket = 1;
				mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
			}
		}
		else
		{
			mBASICUI->Insert1(2309);
		}
		return 1;
	case 8://Inventory to Npc -> Sell
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!a1)
			return 1;
		if (a1->iCheckNPCSell == 1)
		{
			mBASICUI->Insert1(152);
			return 1;
		}
		if (a1->iSort == 2 || a1->iSort == 99)
		{
			if (mUTIL->CheckOverMaximum(mMYINFO->mUseAvatar.aMoney, mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3] * a1->iSellCost))
			{
				mBASICUI->Insert1(101);
				return 1;
			}
		}
		else if (mUTIL->CheckOverMaximum(mMYINFO->mUseAvatar.aMoney, a1->iSellCost))
		{
			mBASICUI->Insert1(101);
			return 1;
		}
		if (mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0] > 0)
		{
			mBASICUI->Insert1(152);
			return 1;
		}
		if (a1->iSort != 6)
		{
			switch (a1->iType)
			{
				//case 1:
				//case 2:
				//    if (a1->iSort < 7 || a1->iSort > 21 || !mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4])
				//        goto LABEL_54;
				//    break;
			case 3:
#ifdef USE_CUSTOME_CREATE
				if (a1->iIndex >= 74200 && a1->iIndex <= 74223)
					break;
#elif defined LNW33
				if (a1->iIndex >= 99703 && a1->iIndex <= 99756)
					break;
#endif

				if (a1->iSort >= 7 && a1->iSort <= 21 && mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4])
				{
					mBASICUI->Insert1(846);
					return 1;
				}
				break;
			case 4:
			case 5:
			case 6:
				break;
			default:
				//case 1:
				//case 2:
					//LABEL_54:
				if (a1->iType == 1 || a1->iType == 2)
				{
					if (a1->iSort >= 7 && a1->iSort <= 21 && mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4])
					{
						break;
					}
				}
				if (IsValidCostume(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]))
				{
					mBASICUI->Insert1(152);
					mCHOICEUI->m01Active = 0;
					mMYINFO->mCheckSendItemPacket = 0;
					return 1;
				}
				if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
				{
					return 1;
				}
				mPLAY->PROCESS_DATA_SEND_252(tPage, tIndex, mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3], 0, 0, 0, 0);
				mCHOICEUI->m01Active = 1;
				mMYINFO->mCheckSendItemPacket = 1;
				mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
				return 1;
			}
		}
		mSellToNPCInvPage = tPage;
		mSellToNPCInvIndex = tIndex;
		mCBOXUI->Set(79, 847, aEmptyChar);
		return 1;
	case 10:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(4);
		if (tIndex2 == -1)
			return 1;
		if (mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0] <= 0)
		{
			SetNpcUInv(tPage, tIndex, tIndex2);
		}
		else
		{
			mBASICUI->Insert1(1841);
		}
		return 1;
	case 12://inventory to save
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!a1)
			return 1;
		if (a1->iIndex >= 89501 && a1->iIndex <= 89563 || a1->iIndex >= 809 && a1->iIndex <= 821 || a1->iIndex >= 91371 && a1->iIndex <= 91382 || a1->iIndex >= 626 && a1->iIndex <= 628 || a1->iIndex == 17037 || a1->iIndex == 837
			|| a1->iIndex == 8290
			)
		{
			mBASICUI->Insert1(2289);
		}
		else if (mUTIL->FindEmptySaveSlot(&tIndex2))
		{
			if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
			{
			}
			else
			{
				mPLAY->PROCESS_DATA_SEND_251(tPage, tIndex, mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3], 0, tIndex2, 0, 0);
				mCHOICEUI->m01Active = 1;
				mMYINFO->mCheckSendItemPacket = 1;
				mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
			}
		}
		else
		{
			mBASICUI->Insert1(712);
		}
		return 1;
	case 13:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!a1)
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(2);
		if (tIndex2 == -1)
			return 1;
		if (tIndex2)
		{
			if (mNPCUI->nPage[0] == -1)
				goto LABEL_924;


#ifdef USE_SWAP_COSTUME_ENCHANT
			//printf( "bInvIsCostume: %d\r\nright:%d, v:%d\r\nleft:%d, v:%d\r\n", 
			//    bInvIsCostume, 
			//    mNPCUI->uInv[0][0], mUTIL->ReturnISValue( mNPCUI->uInv[0][4] ),
			//    a1->iIndex, mUTIL->ReturnISValue( mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4] )
			//);
			if (
				bInvIsCostume &&
				IsCostumeForSwap(
					mNPCUI->uInv[0][0], mUTIL->ReturnISValue(mNPCUI->uInv[0][4]),
					a1->iIndex, mUTIL->ReturnISValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4])
				)
				)
			{
				return SetNpcUInv(tPage, tIndex, tIndex2);
			}
#endif

#ifdef USE_ENCHANT_COSTUME_V2
			if (bInvIsCostume)
			{
				if (a1->iIndex != 8102 && a1->iIndex != 724 && a1->iIndex != 1023)
					goto LB_NOT_MATERIAL;
				return SetNpcUInv(tPage, tIndex, tIndex2);
			}
#endif

#ifdef USE_STELLAR_CORE
			if (bInvIsStellar)
			{
				if (a1->iIndex != mNPCUI->uInv[0][0])
					goto LB_NOT_MATERIAL;
				return SetNpcUInv(tPage, tIndex, tIndex2);
			}
#endif // USE_STELLAR_CORE

			if (a1->iIndex == 540 || a1->iIndex == 538 || a1->iIndex == 551 || a1->iIndex == 565 || a1->iIndex == 619 || a1->iIndex == 633 || a1->iIndex == 825)
				return SetNpcUInv(tPage, tIndex, tIndex2);

			if (mUTIL->ReturnISValue(mNPCUI->uInv[0][4]) < 40)
			{
				if (
					a1->iIndex == 1019 ||
					a1->iIndex == 1020 ||
					a1->iIndex == 1021 ||
					a1->iIndex == 1022 ||
					a1->iIndex == 1023 ||
					a1->iIndex == 7014
#ifdef LNW33
					|| a1->iIndex == 8101
#endif
					)
					return SetNpcUInv(tPage, tIndex, tIndex2);
				goto LB_NOT_MATERIAL;
			}
			if (
				(a1->iIndex != 1023) &&
				(a1->iIndex != 1437) &&
				(a1->iIndex != 1457) &&
				(a1->iIndex != 2459) &&
				(a1->iIndex != 7014) &&
				(a1->iIndex != 7015) &&
				(a1->iIndex != 1243)
#ifdef ONLINE_FOR_DS
				&& (a1->iIndex != 99407)
#endif
				)
				goto LB_NOT_MATERIAL;
			return SetNpcUInv(tPage, tIndex, tIndex2);
		}

#ifdef USE_ENCHANT_COSTUME
		bInvIsCostume = IsValidCostume(a1->iIndex);
		if (bInvIsCostume)
		{
#ifdef USE_ENCHANT_COSTUME_V2
			if (mUTIL->ReturnISValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) < 96)
				return SetNpcUInv(tPage, tIndex, tIndex2);
			mBASICUI->Insert1(220);
			return 1;
#endif

			goto LB_ENHANT_COSTUME;
		}
#endif

#ifdef USE_STELLAR_CORE
		bInvIsStellar = IsValidStellarCore(a1->iIndex);
		if (bInvIsStellar)
		{
			return SetNpcUInv(tPage, tIndex, tIndex2);
		}
#endif // USE_STELLAR_CORE

		if (a1->iSort != 7 && a1->iSort != 8 && a1->iSort != 9 && a1->iSort != 10 && a1->iSort != 11 && a1->iSort != 12 && a1->iSort != 13 && a1->iSort != 14 && a1->iSort != 15 && a1->iSort != 16 && a1->iSort != 17 && a1->iSort != 18 && a1->iSort != 19 && a1->iSort != 20 && a1->iSort != 21 && a1->iSort != 29)
			goto LB_NOT_EQUIP;
		if (mUTIL->ReturnItemSort2(a1) == 1 || mUTIL->ReturnItemSort2(a1) == 4)
		{
			mBASICUI->Insert1(2564);
		}
		else
		{
			if (a1->iCheckImprove != 2)
				goto LB_NOT_EQUIP;
			if (a1->iCheckSetItem != 3)
			{
#ifdef USE_ENCHANT_COSTUME
				LB_ENHANT_COSTUME :
#endif
				if (mUTIL->ReturnISValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) != 40 && mUTIL->ReturnISValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) < 50)
					return SetNpcUInv(tPage, tIndex, tIndex2);
				goto LABEL_878;
			}
			mBASICUI->Insert1(2451);
		}
		return 1;
	case 14:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!a1)
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(2);
		if (tIndex2 == -1)
			return 1;
		v856 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!v856)
			return 1;
		if (tIndex2)
		{
			if (tIndex2 != 1 || mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] == 1212)
				return SetNpcUInv(tPage, tIndex, tIndex2);
			mBASICUI->Insert1(1777);
		}
		else
		{
			if (mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0] <= 0)
				goto LABEL_176;
			mUTIL->GetSocketAbility(mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0], mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1], mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2], &tSocketVal[0], &tSocketVal[1], &tSocketVal[2], &tSocketVal[3], &tSocketVal[4]);
			if (tSocketVal[0] <= 0 && tSocketVal[1] <= 0 && tSocketVal[2] <= 0 && tSocketVal[3] <= 0 && tSocketVal[4] <= 0)
				return SetNpcUInv(tPage, tIndex, tIndex2);
			mBASICUI->Insert1(1800);
		}
		return 1;
	case 17:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(4);
		if (tIndex2 == -1)
			return 1;
		if (mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0] <= 0)
		{
			mNPCUI->nPage[tIndex2] = tPage;
			mNPCUI->nIndex[tIndex2] = tIndex;
			mNPCUI->uInv[tIndex2][0] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0];
			mNPCUI->uInv[tIndex2][1] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1];
			mNPCUI->uInv[tIndex2][2] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2];
			mNPCUI->uInv[tIndex2][3] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3];
			mNPCUI->uInv[tIndex2][4] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4];
			mNPCUI->uInv[tIndex2][5] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5];
			mNPCUI->uInv[tIndex2][6] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0];
			mNPCUI->uInv[tIndex2][7] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1];
			mNPCUI->uInv[tIndex2][8] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2];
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
		else
		{
			mBASICUI->Insert1(1841);
		}
		return 1;
	case 18:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!a1)
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(2);
		if (tIndex2 == -1)
			return 1;
		if (tIndex2)
		{
			if (a1->iIndex != 1024 && a1->iIndex != 1025
#ifdef USE_ULTIMATE_UPGRADE_STONE
				&& a1->iIndex != 984
#endif
				)
				goto LABEL_239;
		}
		else
		{
			if (a1->iType != 3 && a1->iType != 4)
			{
				mBASICUI->Insert1(717);
				return 1;
			}
			if (a1->iSort != 7 && a1->iSort != 8 && a1->iSort != 9 && a1->iSort != 10 && a1->iSort != 11 && a1->iSort != 12 && a1->iSort != 13 && a1->iSort != 14 && a1->iSort != 15 && a1->iSort != 16 && a1->iSort != 17 && a1->iSort != 18 && a1->iSort != 19 && a1->iSort != 20 && a1->iSort != 21 || a1->iCheckHighItem != 2)
			{
				mBASICUI->Insert1(718);
				return 1;
			}
			if (mUTIL->ReturnISValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) < 4 || mUTIL->ReturnIUValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) < 1)
			{
				mBASICUI->Insert1(719);
				return 1;
			}
			if (a1->iMartialLevel >= 12)
			{
				mBASICUI->Insert1(720);
				return 1;
			}
		}
		if (mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0] <= 0)
		{
			mNPCUI->nPage[tIndex2] = tPage;
			mNPCUI->nIndex[tIndex2] = tIndex;
			mNPCUI->uInv[tIndex2][0] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0];
			mNPCUI->uInv[tIndex2][1] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1];
			mNPCUI->uInv[tIndex2][2] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2];
			mNPCUI->uInv[tIndex2][3] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3];
			mNPCUI->uInv[tIndex2][4] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4];
			mNPCUI->uInv[tIndex2][5] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5];
			mNPCUI->uInv[tIndex2][6] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0];
			mNPCUI->uInv[tIndex2][7] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1];
			mNPCUI->uInv[tIndex2][8] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2];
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
		else
		{
			mBASICUI->Insert1(1841);
		}
		return 1;
	case 19:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!a1)
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(2);
		if (tIndex2 == -1)
			return 1;
		if (tIndex2)
		{
			if (tIndex2 != 1 || mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] == 1213)
				return SetNpcUInv(tPage, tIndex, tIndex2);
			mBASICUI->Insert1(1782);
		}
		else
		{
			mUTIL->GetSocketAbility(mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0], mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1], mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2], &tSocketVal[0], &tSocketVal[1], &tSocketVal[2], &tSocketVal[3], &tSocketVal[4]);
			if (tSocketVal[0] > 0 || tSocketVal[1] > 0 || tSocketVal[2] > 0 || tSocketVal[3] > 0 || tSocketVal[4] > 0)
				return SetNpcUInv(tPage, tIndex, tIndex2);
			mBASICUI->Insert1(1783);
		}
		return 1;
	case 22:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!a1)
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(1);
		if (tIndex2 == -1)
			return 1;
		v856 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!v856)
			return 1;

		if (IsValidRune(a1->iIndex))
		{
			goto goRune;
		}
		if ((v856->iType == 3 || v856->iType == 4 || v856->iType == 5 || v856->iType == 6) && (v856->iSort == 29 || v856->iSort >= 7 && v856->iSort <= 21))
		{
			if (mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0] <= 0)
			{
			goRune:
				mNPCUI->nPage[tIndex2] = tPage;
				mNPCUI->nIndex[tIndex2] = tIndex;
				mNPCUI->uInv[tIndex2][0] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0];
				mNPCUI->uInv[tIndex2][1] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1];
				mNPCUI->uInv[tIndex2][2] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2];
				mNPCUI->uInv[tIndex2][3] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3];
				mNPCUI->uInv[tIndex2][4] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4];
				mNPCUI->uInv[tIndex2][5] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5];
				mNPCUI->uInv[tIndex2][6] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0];
				mNPCUI->uInv[tIndex2][7] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1];
				mNPCUI->uInv[tIndex2][8] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2];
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
			else
			{
				mBASICUI->Insert1(1771);
			}
		}
		else
		{
			mBASICUI->Insert1(1771);
		}
		return 1;
	case 23:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!a1)
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(2);
		if (tIndex2 == -1)
			return 1;
		if (tIndex2)
		{
			if (tIndex2 != 1 || mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] == 531 || mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] == 1244 || mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] == 2134 || mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] == 2385 || mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] == 2386 || mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] == 2449)
				return SetNpcUInv(tPage, tIndex, tIndex2);
			mBASICUI->Insert1(1780);
		}
		else if (mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0] <= 0)
		{
		LABEL_176:
			mBASICUI->Insert1(1778);
		}
		else
		{
			tSocketNum = mUTIL->GetSocketAbility(mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0], mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1], mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2], &tSocketVal[0], &tSocketVal[1], &tSocketVal[2], &tSocketVal[3], &tSocketVal[4]);
			for (i = 0; i < tSocketNum && tSocketVal[i] > 0; i++)
				;
			if (i < tSocketNum)
				return SetNpcUInv(tPage, tIndex, tIndex2);
			mBASICUI->Insert1(1799);
		}
		return 1;
	case 25:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!a1)
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(2);
		if (tIndex2 == -1)
			return 1;
		if (tIndex2)
		{
			if (a1->iIndex != 1024 && a1->iIndex != 1025
#ifdef USE_ULTIMATE_UPGRADE_STONE
				&& a1->iIndex != 984
#endif
				)
			{
				mBASICUI->Insert1(725);
				return 1;
			}
			goto LABEL_361;
		}
		if (a1->iType != 3 && a1->iType != 4)
		{
			mBASICUI->Insert1(722);
			return 1;
		}
		if (a1->iSort != 7 && a1->iSort != 8 && a1->iSort != 9 && a1->iSort != 10 && a1->iSort != 11 && a1->iSort != 12 && a1->iSort != 13 && a1->iSort != 14 && a1->iSort != 15 && a1->iSort != 16 && a1->iSort != 17 && a1->iSort != 18 && a1->iSort != 19 && a1->iSort != 20 && a1->iSort != 21 || a1->iCheckLowItem != 2)
		{
			mBASICUI->Insert1(723);
			return 1;
		}
		if (a1->iType == 3)
		{
			if (a1->iLevel > 45)
				goto LABEL_361;
		}
		else if (a1->iType != 4 || a1->iLevel > 100)
		{
		LABEL_361:
			if (mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0] <= 0)
			{
				mNPCUI->nPage[tIndex2] = tPage;
				mNPCUI->nIndex[tIndex2] = tIndex;
				mNPCUI->uInv[tIndex2][0] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0];
				mNPCUI->uInv[tIndex2][1] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1];
				mNPCUI->uInv[tIndex2][2] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2];
				mNPCUI->uInv[tIndex2][3] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3];
				mNPCUI->uInv[tIndex2][4] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4];
				mNPCUI->uInv[tIndex2][5] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5];
				mNPCUI->uInv[tIndex2][6] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0];
				mNPCUI->uInv[tIndex2][7] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1];
				mNPCUI->uInv[tIndex2][8] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2];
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
			else
			{
				mBASICUI->Insert1(1841);
			}
			return 1;
		}
		mBASICUI->Insert1(724);
		return 1;
	case 26:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!a1)
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(2);
		if (tIndex2 == -1)
			return 1;
		if (!tIndex2)
		{
			if (a1->iType == 3 || a1->iType == 4)
			{
				if (CheckPossibleCombineItem(a1))
				{
					if (mUTIL->ReturnIUValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) < 12)
					{
						if (a1->iCheckSetItem != 2 || mUTIL->ReturnISValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) >= 44)
							return SetNpcUInv(tPage, tIndex, tIndex2);
						mBASICUI->Insert1(2356);
					}
					else
					{
						mBASICUI->Insert1(696);
					}
				}
				else
				{
					mBASICUI->Insert1(695);
				}
				//switch ( a1->iSort )
				//{
				//case 7:
				//case 8:
				//case 9:
				//case 10:
				//case 11:
				//case 12:
				//case 13:
				//case 14:
				//case 15:
				//case 16:
				//case 17:
				//case 18:
				//case 19:
				//case 20:
				//case 21:
				//case 29:
				//    if ( a1->iCheckHighImprove != 2 )
				//    {
				//        goto CANT_COMBINE;
				//    }
				//    if (mUTIL->ReturnIUValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) < 12)
				//    {
				//        if (a1->iCheckSetItem != 2 || mUTIL->ReturnISValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) >= 44)
				//            return SetNpcUInv(tPage, tIndex, tIndex2);
				//        mBASICUI->Insert1(2356);
				//    }
				//    else
				//    {
				//        mBASICUI->Insert1(696);
				//    }
				//default:
				//CANT_COMBINE:
				//    mBASICUI->Insert1(695);
				//    break;
				//}
				//if ((a1->iSort == 7 || a1->iSort == 8 || a1->iSort == 9 || a1->iSort == 10 || a1->iSort == 11 || a1->iSort == 12 || a1->iSort == 13 || a1->iSort == 14 || a1->iSort == 15 || a1->iSort == 16 || a1->iSort == 17 || a1->iSort == 18 || a1->iSort == 19 || a1->iSort == 20 || a1->iSort == 21) && a1->iCheckHighImprove == 2)
				//{
				//    if (mUTIL->ReturnIUValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) < 12)
				//    {
				//        if (a1->iCheckSetItem != 2 || mUTIL->ReturnISValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) >= 44)
				//            return SetNpcUInv(tPage, tIndex, tIndex2);
				//        mBASICUI->Insert1(2356);
				//    }
				//    else
				//    {
				//        mBASICUI->Insert1(696);
				//    }
				//}
				//else
				//{
				//    mBASICUI->Insert1(695);
				//}
			}
			else
			{
				mBASICUI->Insert1(694);
			}
			return 1;
		}
		tMaterialRate = mUTIL->ReturnIUMaterialRate(a1->iIndex);
		if (tMaterialRate > 0)
			return SetNpcUInv(tPage, tIndex, tIndex2);
		if (a1->iType != 3 && a1->iCheckSetItem != 2 || a1->iSort != 7 && a1->iSort != 8 && a1->iSort != 9 && a1->iSort != 10 && a1->iSort != 11 && a1->iSort != 12 && a1->iSort != 13 && a1->iSort != 14 && a1->iSort != 15 && a1->iSort != 16 && a1->iSort != 17 && a1->iSort != 18 && a1->iSort != 19 && a1->iSort != 20 && a1->iSort != 21)
			goto LABEL_428;
		if (a1->iCheckSetItem == 2)
		{
			if (a1->iIndex >= 88001 && a1->iIndex <= 88048)
			{
			LABEL_428:
				mBASICUI->Insert1(698);
				return 1;
			}
			if (mUTIL->ReturnIUValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) > 0)
			{
				mBASICUI->Insert1(2359);
				return 1;
			}
		}
		else if (mUTIL->ReturnISValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) > 0 || mUTIL->ReturnIUValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) > 0)
		{
			mBASICUI->Insert1(699);
			return 1;
		}
		if (mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0] <= 0)
			return SetNpcUInv(tPage, tIndex, tIndex2);
		goto LABEL_528;
	case 30:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!a1)
			return 1;
		if (mNPCUI->unkD76)
		{
			if (mNPCUI->unkD76 == 1)
			{
				tIndex2 = mUTIL->GetRButtonEmptySlotIndex(2);
				if (tIndex2 == -1)
					return 1;
				if (tIndex2)
				{
					if (a1->iIndex != 984 && a1->iIndex != 2394)
					{
						mBASICUI->Insert1(2507);
						return 1;
					}
				}
				else if (mUTIL->ReturnItemSort2(a1) != 2 || a1->iEquipInfo[1] == 12)
				{
					goto LABEL_838;
				}
			}
			goto LABEL_478;
		}
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(1);
		if (tIndex2 == -1)
			return 1;
#ifdef USE_EXCHANGE_ITEM_V2
		if (IsAAW(a1->iIndex))
			goto LABEL_478;
#endif
		if (a1->iType != 3 && a1->iType != 4)
		{
			mBASICUI->Insert1(713);
			return 1;
		}
		if (CheckPossibleExchangeItem(a1))
		{
			if (mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0] > 0)
				goto LABEL_528;
		LABEL_478:
			mNPCUI->nPage[tIndex2] = tPage;
			mNPCUI->nIndex[tIndex2] = tIndex;
			mNPCUI->uInv[tIndex2][0] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0];
			mNPCUI->uInv[tIndex2][1] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1];
			mNPCUI->uInv[tIndex2][2] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2];
			mNPCUI->uInv[tIndex2][3] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3];
			mNPCUI->uInv[tIndex2][4] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4];
			mNPCUI->uInv[tIndex2][5] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5];
			mNPCUI->uInv[tIndex2][6] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0];
			mNPCUI->uInv[tIndex2][7] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1];
			mNPCUI->uInv[tIndex2][8] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2];
			mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] = 0;
			mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1] = 0;
			mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2] = 0;
			mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3] = 0;
			mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4] = 0;
			mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1] = 0;
			mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2] = 0;
			if (!CheckSpaceFor2X2(tPage, mNPCUI->uInv[tIndex2][1], mNPCUI->uInv[tIndex2][2]))
			{
				mBASICUI->Insert1(734);
				mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] = mNPCUI->uInv[tIndex2][0];
				mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1] = mNPCUI->uInv[tIndex2][1];
				mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2] = mNPCUI->uInv[tIndex2][2];
				mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3] = mNPCUI->uInv[tIndex2][3];
				mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4] = mNPCUI->uInv[tIndex2][4];
				mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5] = mNPCUI->uInv[tIndex2][5];
				mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0] = mNPCUI->uInv[tIndex2][6];
				mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1] = mNPCUI->uInv[tIndex2][7];
				mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2] = mNPCUI->uInv[tIndex2][8];
				mNPCUI->nPage[tIndex2] = -1;
				mNPCUI->nIndex[tIndex2] = 0;
				mNPCUI->uInv[tIndex2][0] = 0;
				mNPCUI->uInv[tIndex2][1] = 0;
				mNPCUI->uInv[tIndex2][2] = 0;
				mNPCUI->uInv[tIndex2][3] = 0;
				mNPCUI->uInv[tIndex2][4] = 0;
				mNPCUI->uInv[tIndex2][5] = 0;
				mNPCUI->uInv[tIndex2][6] = 0;
				mNPCUI->uInv[tIndex2][7] = 0;
				mNPCUI->uInv[tIndex2][8] = 0;
			}
			return 1;
		}
		goto LABEL_838;
	case 41:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!a1)
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(4);
		if (tIndex2 == -1)
			return 1;
		if (mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0] <= 0)
		{
			mNPCUI->nPage[tIndex2] = tPage;
			mNPCUI->nIndex[tIndex2] = tIndex;
			mNPCUI->uInv[tIndex2][0] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0];
			mNPCUI->uInv[tIndex2][1] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1];
			mNPCUI->uInv[tIndex2][2] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2];
			mNPCUI->uInv[tIndex2][3] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3];
			mNPCUI->uInv[tIndex2][4] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4];
			mNPCUI->uInv[tIndex2][5] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5];
			mNPCUI->uInv[tIndex2][6] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0];
			mNPCUI->uInv[tIndex2][7] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1];
			mNPCUI->uInv[tIndex2][8] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2];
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
		else
		{
			mBASICUI->Insert1(1841);
		}
		return 1;
	case 42:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!a1)
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(1);
		if (tIndex2 == -1)
			return 1;
#ifdef ENCHANT_EVENT
		if (a1->iIndex == 99200)
		{
			if (mUTIL->ReturnISValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) != 40)
			{
				goto LB_DESTROY_NO;
			}
			goto LB_DESTROY_OK;
		}
#endif
#ifndef USE_CUSTOME_CREATE
		if (
			mMAIN->mWorldIndex == 40 &&
			!mUTIL->CheckPossibleDestroyItem(a1->iIndex)
			)
#else
		if (!mUTIL->CheckPossibleDestroyItem(a1->iIndex))
#endif
		{
			mBASICUI->Insert1(1306);
			return 1;
		}
		if (a1->iType < 3 || a1->iSort != 7 && a1->iSort != 8 && a1->iSort != 9 && a1->iSort != 10 && a1->iSort != 11 && a1->iSort != 12 && a1->iSort != 13 && a1->iSort != 14 && a1->iSort != 15 && a1->iSort != 16 && a1->iSort != 17 && a1->iSort != 18 && a1->iSort != 19 && a1->iSort != 20 && a1->iSort != 21
			|| mUTIL->ReturnISValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) < 1)
		{
#ifdef ENCHANT_EVENT
			LB_DESTROY_NO :
#endif
			mBASICUI->Insert1(1306);
			return 1;
		}
#ifdef ENCHANT_EVENT
		LB_DESTROY_OK :
#endif
		if (mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0] <= 0)
		{
			InvToCraft(tIndex2, tPage, tIndex);
			if (!CheckSpaceFor2X2(tPage, mNPCUI->uInv[tIndex2][1], mNPCUI->uInv[tIndex2][2]))
			{
				mBASICUI->Insert1(734);
				CraftToInv(tIndex2, tPage, tIndex);
			}
		}
		else
		{
		LABEL_528:
			mBASICUI->Insert1(1841);
		}
		return 1;
	case 46:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!a1)
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(2);
		if (tIndex2 == -1)
			return 1;
		if (!tIndex2)
		{
#ifdef USE_ENCHANT_COSTUME
			if (IsValidCostume(a1->iIndex))
			{
#ifdef USE_ENCHANT_COSTUME_V2
				goto LB_UNSEAL_COSTUME_V2;
#endif

				goto LB_UNSEAL_COSTUME;
			}
#endif
			if (a1->iSort != 7 && a1->iSort != 8 && a1->iSort != 9 && a1->iSort != 10 && a1->iSort != 11 && a1->iSort != 12 && a1->iSort != 13 && a1->iSort != 14 && a1->iSort != 15 && a1->iSort != 16 && a1->iSort != 17 && a1->iSort != 18 && a1->iSort != 19 && a1->iSort != 20 && a1->iSort != 21 && a1->iSort != 29)
			{
#ifdef USE_ENCHANT_COSTUME_V2
				LB_UNSEAL_COSTUME_V2 :
#endif
				mBASICUI->Insert1(1395);
				return 1;
			}
			if (a1->iType != 3 && a1->iType != 4)
			{
				mBASICUI->Insert1(1396);
				return 1;
			}
#ifdef USE_ENCHANT_COSTUME
			LB_UNSEAL_COSTUME :
#endif
			if (mUTIL->ReturnISValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) != 40)
			{
				mBASICUI->Insert1(1397);
				return 1;
			}
			return SetNpcUInv(tPage, tIndex, tIndex2);
		}
		if (
			(a1->iIndex == 1422)
#ifdef ONLINE_FOR_DS
			||
			(a1->iIndex == 99406)
#endif
			)
			return SetNpcUInv(tPage, tIndex, tIndex2);
		mBASICUI->Insert1(1398);
		return 1;
	case 51:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!a1)
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(2);
		if (tIndex2 == -1)
			return 1;
		if (tIndex2 != 1)
		{
			if (a1->iIndex >= 87000 && a1->iIndex <= 87128 || a1->iIndex >= 87500 && a1->iIndex <= 87562)
			{
				if (a1->iType != 3 && a1->iType != 4)
					goto LABEL_591;
				if ((a1->iSort == 7 || a1->iSort == 8 || a1->iSort == 9 || a1->iSort == 10 || a1->iSort == 11 || a1->iSort == 12 || a1->iSort == 13 || a1->iSort == 14 || a1->iSort == 15 || a1->iSort == 16 || a1->iSort == 17 || a1->iSort == 18 || a1->iSort == 19 || a1->iSort == 20 || a1->iSort == 21) && mUTIL->ReturnISValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) >= 30)
				{
					if (
						(a1->iIndex < 87077 || a1->iIndex > 87084) &&
						(a1->iIndex < 87099 || a1->iIndex > 87106) &&
						(a1->iIndex < 87121 || a1->iIndex > 87128) || mMYINFO->mUseAvatar.aRebirthNum >= 12
						)
					{
						mNPCUI->nPage[tIndex2] = tPage;
						mNPCUI->nIndex[tIndex2] = tIndex;
						mNPCUI->uInv[tIndex2][0] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0];
						mNPCUI->uInv[tIndex2][1] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1];
						mNPCUI->uInv[tIndex2][2] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2];
						mNPCUI->uInv[tIndex2][3] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3];
						mNPCUI->uInv[tIndex2][4] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4];
						mNPCUI->uInv[tIndex2][5] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5];
						mNPCUI->uInv[tIndex2][6] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0];
						mNPCUI->uInv[tIndex2][7] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1];
						mNPCUI->uInv[tIndex2][8] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2];
						mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] = 0;
						mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1] = 0;
						mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2] = 0;
						mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3] = 0;
						mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4] = 0;
						mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5] = 0;
						mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0] = 0;
						mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1] = 0;
						mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2] = 0;
						if (!CheckSpaceFor2X2(tPage, mNPCUI->uInv[tIndex2][1], mNPCUI->uInv[tIndex2][2]))
						{
							mBASICUI->Insert1(734);
							mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] = mNPCUI->uInv[tIndex2][0];
							mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1] = mNPCUI->uInv[tIndex2][1];
							mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2] = mNPCUI->uInv[tIndex2][2];
							mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3] = mNPCUI->uInv[tIndex2][3];
							mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4] = mNPCUI->uInv[tIndex2][4];
							mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5] = mNPCUI->uInv[tIndex2][5];
							mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0] = mNPCUI->uInv[tIndex2][6];
							mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1] = mNPCUI->uInv[tIndex2][7];
							mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2] = mNPCUI->uInv[tIndex2][8];
							mNPCUI->nPage[tIndex2] = -1;
							mNPCUI->nIndex[tIndex2] = 0;
							mNPCUI->uInv[tIndex2][0] = 0;
							mNPCUI->uInv[tIndex2][1] = 0;
							mNPCUI->uInv[tIndex2][2] = 0;
							mNPCUI->uInv[tIndex2][3] = 0;
							mNPCUI->uInv[tIndex2][4] = 0;
							mNPCUI->uInv[tIndex2][5] = 0;
							mNPCUI->uInv[tIndex2][6] = 0;
							mNPCUI->uInv[tIndex2][7] = 0;
							mNPCUI->uInv[tIndex2][8] = 0;
						}
					}
					else
					{
						mBASICUI->Insert1(1647);
					}
					return 1;
				}
			}
			mBASICUI->Insert1(1644);
			return 1;
		}
		if (a1->iIndex != 501 && a1->iIndex != 502 && a1->iIndex != 503 && a1->iIndex != 504 && a1->iIndex != 505 && a1->iIndex != 2401 && a1->iIndex != 2402 && a1->iIndex != 2403 && a1->iIndex != 2404 && a1->iIndex != 2405)
		{
		LABEL_591:
			mBASICUI->Insert1(1643);
			return 1;
		}
		return SetNpcUInv(tPage, tIndex, tIndex2);
	case 54:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!a1)
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(2);
		if (tIndex2 == -1)
			return 1;
		if (tIndex2)
		{
			if (
				(a1->iIndex != 576) &&
				(a1->iIndex != 699) &&
				(a1->iIndex != 824) &&
				(a1->iIndex != 2930) &&
				(a1->iIndex != 2395)
#ifdef ONLINE_FOR_DS
				&&
				(a1->iIndex != 99408)
#endif
				)
			{
				mBASICUI->Insert1(1916);
				return 1;
			}
			return SetNpcUInv(tPage, tIndex, tIndex2);
		}
		if (a1->iSort != 7 && a1->iSort != 8 && a1->iSort != 9 && a1->iSort != 10 && a1->iSort != 11 && a1->iSort != 12 && a1->iSort != 13 && a1->iSort != 14 && a1->iSort != 15 && a1->iSort != 16 && a1->iSort != 17 && a1->iSort != 18 && a1->iSort != 19 && a1->iSort != 20 && a1->iSort != 21 && a1->iSort != 29 || a1->iType != 3 && a1->iType != 4 && a1->iType != 5 || a1->iCheckImprove != 2 || a1->iCheckSetItem == 3)
			goto LABEL_921;
		if (mUTIL->ReturnIMValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) < MAX_REFINE_ITEM_NUM)
			return SetNpcUInv(tPage, tIndex, tIndex2);
		mBASICUI->Insert1(1932);
		return 1;
	case 56:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!a1)
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(2);
		if (tIndex2 == -1)
			return 1;
		if (tIndex2)
		{
			if (tIndex2 == 1 && mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] != 690 && mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] != 823)
			{
				mBASICUI->Insert1(2069);
				return 1;
			}
		}
		else
		{
			if (mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0] <= 0)
			{
				mBASICUI->Insert1(2067);
				return 1;
			}
			tSocketNum = mUTIL->GetSocketAbility(mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0], mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0], mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0], &tSocketVal[0], &tSocketVal[1], &tSocketVal[2], &tSocketVal[3], &tSocketVal[4]);
			if (tSocketNum < 1 || tSocketNum > 4)
			{
				mBASICUI->Insert1(2067);
				return 1;
			}
		}
		return SetNpcUInv(tPage, tIndex, tIndex2);
	case 58:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!a1)
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(2);
		if (tIndex2 == -1)
			return 1;
		if (tIndex2)
		{
			if (mNPCUI->nPage[0] == -1)
				goto LABEL_924;
			if (!CheckWingEnchantMaterial(a1->iIndex))
				goto LB_NOT_MATERIAL;
		}
		else
		{
			if (a1->iSort != 6 || a1->iCheckImprove != 2)
				goto LB_NOT_EQUIP;
			if (mUTIL->ReturnISValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) == 40)
				goto LABEL_878;
		}
		return SetNpcUInv(tPage, tIndex, tIndex2);
	case 63:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!a1)
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(2);
		if (tIndex2 == -1)
			return 1;
		if (!tIndex2)
		{
			if (mNPCUI->CheckPossibleClockUpgrade(a1->iIndex))
				return SetNpcUInv(tPage, tIndex, tIndex2);
			mBASICUI->Insert1(2387);
			return 1;
		}
		if (a1->iIndex == 984 || a1->iIndex == 2394)
			return SetNpcUInv(tPage, tIndex, tIndex2);
		goto LABEL_736;
	case 66:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(4);
		if (tIndex2 != -1)
		{
			mNPCUI->nPage[tIndex2] = tPage;
			mNPCUI->nIndex[tIndex2] = tIndex;
			mNPCUI->uInv[tIndex2][0] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0];
			mNPCUI->uInv[tIndex2][1] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1];
			mNPCUI->uInv[tIndex2][2] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2];
			mNPCUI->uInv[tIndex2][3] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3];
			mNPCUI->uInv[tIndex2][4] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4];
			mNPCUI->uInv[tIndex2][5] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5];
			mNPCUI->uInv[tIndex2][6] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0];
			mNPCUI->uInv[tIndex2][7] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1];
			mNPCUI->uInv[tIndex2][8] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2];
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
		return 1;
	case 67:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(2);
		if (tIndex2 == -1)
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!a1)
			return 1;
		if (tIndex2)
		{
			if (tIndex2 == 1 && a1->iIndex != 2155 && a1->iIndex != 2156 && a1->iIndex != 2157 && a1->iIndex != 2190 && a1->iIndex != 2150 && a1->iIndex != 1878 && a1->iIndex != 2324 && a1->iIndex != 2325 && a1->iIndex != 2447)
			{
				mBASICUI->Insert1(2507);
				return 1;
			}
			return SetNpcUInv(tPage, tIndex, tIndex2);
		}
		if ((a1->iSort == 28 || a1->iSort == 29) && a1->iIndex != 2253 && a1->iIndex != 2254 && a1->iIndex != 2261 && a1->iIndex != 2300 && a1->iIndex != 2301)
			return SetNpcUInv(tPage, tIndex, tIndex2);
		mBASICUI->Insert1(2507);
		return 1;
	case 68:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!a1)
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(4);
		if (mNPCUI->mMake113Sort)
		{
			if (mNPCUI->mMake113Sort != 1)
			{
				if (mNPCUI->mMake113Sort != 2)
					return SetNpcUInv(tPage, tIndex, tIndex2);
				if (tIndex2)
				{
					if (tIndex2 != 1)
						return 1;
					if (a1->iIndex == 984 || a1->iIndex == 2394)
						return SetNpcUInv(tPage, tIndex, tIndex2);
				}
				else if (mUTIL->ReturnItemSort2(a1) == 5)
				{
					return SetNpcUInv(tPage, tIndex, tIndex2);
				}
			LABEL_838:
				mBASICUI->Insert1(714);
				return 1;
			}
			if (tIndex2)
			{
				if (tIndex2 != 1 && tIndex2 != 2 && tIndex2 != 3)
					return 1;
				if (a1->iSort != 28 && a1->iIndex != 984 && a1->iIndex != 2394)
				{
				LABEL_736:
					mBASICUI->Insert1(2386);
					return 1;
				}
				if (a1->iIndex == 1851)
				{
					for (i = 0; i < tIndex2; i++)
					{
						if (mNPCUI->uInv[i][0] == 1851)
						{
							mBASICUI->Insert1(728);
							return 1;
						}
					}
				}
			}
			else if (a1->iSort != 28)
			{
				goto LABEL_804;
			}
		}
		else if (tIndex2)
		{
			if (tIndex2 != 1)
				return 1;
			if (a1->iIndex != 984 && a1->iIndex != 2394)
			{
			LABEL_239:
				mBASICUI->Insert1(721);
				return 1;
			}
		}
		else
		{
			if (a1->iType == 5)
				return 1;
			if (mUTIL->IsNextImprove(a1->iIndex))
			{
				if (mUTIL->ReturnISValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) < 50 || mUTIL->ReturnIUValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) < 12)
				{
					mBASICUI->Insert1(2566);
					return 1;
				}
				return SetNpcUInv(tPage, tIndex, tIndex2);
			}
			if (a1->iIndex != 2453 && a1->iIndex != 1844 && a1->iIndex != 1896)
			{
				if (mUTIL->ReturnItemSort2(a1) == 3)
				{
					if (mUTIL->ReturnISValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) >= 40)
						return SetNpcUInv(tPage, tIndex, tIndex2);
					mBASICUI->Insert1(2623);
					return 1;
				}
				if (a1->iSort != 6)
					return 1;
				if (a1->iEquipInfo[1] != 12)
					return SetNpcUInv(tPage, tIndex, tIndex2);
			LABEL_804:
				mBASICUI->Insert1(2568);
				return 1;
			}
		}
		return SetNpcUInv(tPage, tIndex, tIndex2);
	case 69:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!a1)
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(2);
		if (tIndex2 == -1)
			return 1;
		if (!tIndex2)
		{
			if (
				a1->iSort != 6 &&
				a1->iSort != 7 &&
				a1->iSort != 8 &&
				a1->iSort != 9 &&
				a1->iSort != 10 &&
				a1->iSort != 11 &&
				a1->iSort != 12 &&
				a1->iSort != 13 &&
				a1->iSort != 14 &&
				a1->iSort != 15 &&
				a1->iSort != 16 &&
				a1->iSort != 17 &&
				a1->iSort != 18 &&
				a1->iSort != 19 &&
				a1->iSort != 20 &&
				a1->iSort != 21 &&
				a1->iSort != 29 &&
				a1->iSort != 31 &&
				a1->iSort != 32 &&
				a1->iSort != 33
				)
			{
			LB_NOT_EQUIP:
				mBASICUI->Insert1(217);
				return 1;
			}
			if (mUTIL->ReturnItemSort2(a1) == 1 || mUTIL->ReturnItemSort2(a1) == 4)
			{
				if (mUTIL->ReturnISValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) >= 100)
				{
				LABEL_876:
					mBASICUI->Insert1(2562);
					return 1;
				}
				if (mUTIL->ReturnISValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) >= 15)
				{
				LABEL_878:
					mBASICUI->Insert1(220);
					return 1;
				}
			}
			else if (mUTIL->ReturnItemSort2(a1) != 2 && mUTIL->ReturnItemSort2(a1) != 5 && mUTIL->ReturnItemSort2(a1) != 6)
			{
				mBASICUI->Insert1(2565);
				return 1;
			}
			return SetNpcUInv(tPage, tIndex, tIndex2);
		}
		if (mNPCUI->nPage[0] == -1)
			goto LABEL_924;
		if (a1->iIndex != 2332 && a1->iIndex != 2383 && a1->iIndex != 2373 && a1->iIndex != 2374 && a1->iIndex != 2375 && a1->iIndex != 2400 && a1->iIndex != 2150 && a1->iIndex != 1878 && a1->iIndex != 2477 && a1->iIndex != 1831 && a1->iIndex != 1832)
			goto LB_NOT_MATERIAL;
		return SetNpcUInv(tPage, tIndex, tIndex2);
	case 70:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(4);
		if (tIndex2 != -1)
		{
			mNPCUI->nPage[tIndex2] = tPage;
			mNPCUI->nIndex[tIndex2] = tIndex;
			mNPCUI->uInv[tIndex2][0] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0];
			mNPCUI->uInv[tIndex2][1] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1];
			mNPCUI->uInv[tIndex2][2] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2];
			mNPCUI->uInv[tIndex2][3] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3];
			mNPCUI->uInv[tIndex2][4] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4];
			mNPCUI->uInv[tIndex2][5] = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5];
			mNPCUI->uInv[tIndex2][6] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0];
			mNPCUI->uInv[tIndex2][7] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1];
			mNPCUI->uInv[tIndex2][8] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2];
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
		return 1;
	case 72:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!a1)
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(2);
		if (tIndex2 == -1)
			return 1;
		if (!tIndex2)
		{
			if (mUTIL->ReturnItemSort2(a1) == 4)
				return SetNpcUInv(tPage, tIndex, tIndex2);
		LABEL_921:
			mBASICUI->Insert1(1930);
			return 1;
		}
		if (mNPCUI->nPage[0] == -1)
		{
		LABEL_924:
			mBASICUI->Insert1(1400);
			return 1;
		}
		if (a1->iIndex != 2476 && a1->iIndex != 2482 && a1->iIndex != 2477)
		{
		LB_NOT_MATERIAL:
			mBASICUI->Insert1(218);
			return 1;
		}
		return SetNpcUInv(tPage, tIndex, tIndex2);
	case 73:
		if (!mNPCUI->mActive)
			break;
		if (!CheckInventoryPageAndIndex(tPage, tIndex))
			return 1;
		a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
		if (!a1)
			return 1;
		tIndex2 = mUTIL->GetRButtonEmptySlotIndex(6);
		if (tIndex2 == -1)
			return 1;
		if (tIndex2 && tIndex2 != 1)
		{
			if (mNPCUI->nPage[0] == -1 || mNPCUI->nPage[1] == -1)
			{
				mBASICUI->Insert1(221);
				return 1;
			}
			if (a1->iIndex == 2373 || a1->iIndex == 2400)
				return SetNpcUInv(tPage, tIndex, tIndex2);
		}
		else if (mUTIL->ReturnItemSort2(a1) == 2)
		{
			return SetNpcUInv(tPage, tIndex, tIndex2);
		}
		mBASICUI->Insert1(2507);
		return 1;
	}
	if (tPage == -1)
		return 0;
	a1 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
	if (!a1)
		return 1;

	switch (a1->iSort)
	{
	case 2:
		if (a1->iSort != 2 || a1->iPotionType[0] == 7 || a1->iPotionType[0] == 8 || mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
			break;
		if (mCInnerAuto->GetIsBegin() == 1)
			mCInnerAuto->SetIsTakeItem(1);
		if (mUTIL->FindEmptyHotKeySlot(&tPage2, &tIndex2))
		{
			mPLAY->PROCESS_DATA_SEND_253(tPage, tIndex, mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3], tPage2, tIndex2, 0, 0);
			mCHOICEUI->m01Active = 1;
			mMYINFO->mCheckSendItemPacket = 1;
			mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
		}
		else
		{
			mBASICUI->Insert1(2316);
		}
		return 1;
	case 5:
		if (a1->iEquipInfo[0] == 1 || mMYINFO->mUseAvatar.aPreviousTribe == a1->iEquipInfo[0] - 2)
		{
			if (mMYINFO->mUseAvatar.aLevel2 + mMYINFO->mUseAvatar.aLevel1 < a1->iMartialLevelLimit + a1->iLevelLimit)
				goto LABEL_1074;
			for (k = 0; k < 40 && mMYINFO->mUseAvatar.aSkill[k][0] != a1->iGainSkillNumber; ++k)
				;
			if (k >= 40)
			{
				v851 = mSKILL->Search(a1->iGainSkillNumber);
				if (v851)
				{
					if (mMYINFO->mUseAvatar.aSkillPoint >= v851->sLearnSkillPoint)
					{
						switch (v851->sType)
						{
						case 1:
							for (k = 0; k < 10 && mMYINFO->mUseAvatar.aSkill[k][0] >= 1; ++k)
								;
							if (k != 10)
								goto LABEL_1022;
							goto LABEL_1019;
						case 2:
							for (k = 20; k < 30 && mMYINFO->mUseAvatar.aSkill[k][0] >= 1; ++k)
								;
							if (k != 30)
								goto LABEL_1022;
							goto LABEL_1019;
						case 3:
							for (k = 10; k < 20 && mMYINFO->mUseAvatar.aSkill[k][0] >= 1; ++k)
								;
							if (k != 20)
								goto LABEL_1022;
							for (k = 30; k < 40 && mMYINFO->mUseAvatar.aSkill[k][0] >= 1; ++k)
								;
							if (k != 40)
								goto LABEL_1022;
							goto LABEL_1019;
						case 4:
							for (k = 10; k < 20 && mMYINFO->mUseAvatar.aSkill[k][0] >= 1; ++k)
								;
							if (k != 20)
								goto LABEL_1022;
							for (k = 30; k < 40 && mMYINFO->mUseAvatar.aSkill[k][0] >= 1; ++k)
								;
							if (k == 40)
							{
							LABEL_1019:
								mBASICUI->Insert1(424);
							}
							else
							{
							LABEL_1022:
								GSOUND::PlayClick();
								mMYINFO->mUseInventoryPage = tPage;
								mMYINFO->mUseInventoryIndex = tIndex;
								mCBOXUI->Set(7, 419, aEmptyChar);
								Off();
							}
							break;
						}
					}
					else
					{
						mBASICUI->Insert1(423);
					}
				}
				else
				{
				}
			}
			else
			{
				mBASICUI->Insert1(422);
			}
		}
		else
		{
			mBASICUI->Insert1(420);
		}
		return 1;
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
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
	case 28:
	case 29:
	case 31:
	case 32:
	case 33:
		if (!mMYINFO->mCheckSendActionPacket && mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 1)
		{
			if (a1->iSort == 22 || a1->iSort == 28 || a1->iSort == 31 || a1->iSort == 32 || a1->iSort == 33)
			{
				mIsOpenPetBag = 0;
				mPetBagPage = 0;
			}
			if (mCInnerAuto->GetIsBegin() == 1)
			{
			}
			else
			{
				memset(mMYINFO->mUseAvatar.aAutoHunt.attack_type, 0, MAX_AUTO_HUNT_ATK_SKILL_NUM * MAX_AUTO_HUNT_ATK_SKILL_VAL * sizeof(int));
				memset(mMYINFO->mUseAvatar.aAutoHunt.buff_store, 0, MAX_AUTO_HUNT_BUFF_SKILL_NUM * MAX_AUTO_HUNT_BUFF_SKILL_VAL * sizeof(int));
				if (CheckPossibleEquipItem(a1, -1))
				{
					if ((mUTIL->ReturnItemSort(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]) == 1 || mUTIL->ReturnItemSort(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]) == 4) && mUTIL->ReturnISValue(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4]) >= 100)
						goto LABEL_876;
					if (mMYINFO->mStatBalance > 0 && mUTIL->ReturnBalanceZone(mMYINFO->mPresentZoneNumber) == 1)
					{
					}
					else if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
					{
						mTRANSFER->T_USE_INVENTORY_ITEM_SEND(tPage, tIndex, 0);
						mMYINFO->mCheckSendItemPacket = 1;
						mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
					}
				}
				else
				{
					mBASICUI->Insert1(418);
				}
			}
		}
		else
		{
			mBASICUI->Insert1(120);
		}
		return 1;
	case 23:
	case 24:
		if (mMYINFO->mUseAvatar.aLevel2 + mMYINFO->mUseAvatar.aLevel1 < a1->iMartialLevelLimit + a1->iLevelLimit)
			goto LABEL_1074;
		tMixISort = a1->iSort - 23;
		for (k = 0; k < 14; ++k)
		{
			if (mMYINFO->mUseAvatar.aMixSkill[tMixISort][k] == a1->iIndex)
			{
				mBASICUI->Insert1(136);
				return 1;
			}
		}
		for (k = 0; k < 14 && mMYINFO->mUseAvatar.aMixSkill[tMixISort][k] >= 1; ++k)
			;
		if (k == 14)
		{
			mBASICUI->Insert1(2392);
		}
		else
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			sprintf(tString, mMESSAGE->Return(2998), a1->iName);
			mCBOXUI->Set(7, tString, aEmptyChar);
			Off();
		}
		return 1;
	case 25:
		return 1;
	case 26:
		if (mMYINFO->mUseAvatar.aLevel2 + mMYINFO->mUseAvatar.aLevel1 < a1->iMartialLevelLimit + a1->iLevelLimit)
		{
		LABEL_1074:
			mBASICUI->Insert1(421);
			return 1;
		}
		for (k = 0; k < 10; k++)
		{
			if (mMYINFO->mUseAvatar.aBottle[k] == a1->iIndex)
			{
				break;
			}
		}
		if (k < 10)
		{
			mBASICUI->Insert1(1947);
			return 1;
		}
		for (k = 0; k < 10; k++)
		{
			if (mMYINFO->mUseAvatar.aBottle[k] == 0)
			{
				break;
			}
		}
		if (k != 10)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			sprintf(tString, mMESSAGE->Return(2998), a1->iName);
			mCBOXUI->Set(7, tString, aEmptyChar);
			Off();
		}
		return 1;
	}


	int matCraft = 0;
	int matCCount = 2;

	switch (a1->iIndex)
	{
#ifdef USE_MATS_999
	case 1019:
	case 1024:

#ifdef LNW33
	case 695:
#endif
	{
		switch (a1->iIndex)
		{
		case 1019:
		case 695:
			matCCount = 4;
			break;
		}
		if (mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3] < matCCount)
			return 1;

		matCraft = mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3] / matCCount;
		if (matCraft > 10)
			matCraft = 10;

		sprintf(tString2, "%dx ", matCraft * matCCount);
		sprintf(tString, mMESSAGE->Return(2998), a1->iName);//%s do you want to use the item?
		strcat(tString2, tString);

		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, tString2, aEmptyChar);
		return 1;
	}
#endif

#pragma region CUSTOM
	case 1126:
	case 2376:
	case 99101:
	case 99102:
	case 99103:
	case 99104:
	case 99105:
	case 99106:
	case 99107:
	case 99108:
	case 99201:
#ifdef ONLINE_FOR_DS
	case 99404:
#endif
		sprintf(tString, mMESSAGE->Return(2998), a1->iName);//%s do you want to use the item?
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, tString, aEmptyChar);
		return 1;

		//New costume 2.5
	case 18124:
	case 18125:
	case 18126:
	case 18127:
	case 18128:
	case 18129:
	case 18130:
	case 18131:
	case 18132:

		//New costume 2.8
	case 93301:
	case 93302:
	case 93303:
	case 93304:
	case 93305:
	case 93306:
	case 93307:
	case 93308:
	case 93309:
	case 93310:
	case 93311:
	case 93312:
	case 93313:
	case 93314:
	case 93315:
		//case 93316:
		//case 93317:
	case 93318:
	case 93319:
	case 93320:
	case 93321:
	case 93322:
	case 93323:
	case 93324:
	case 93325:
	case 93326:
	case 93327:
	case 93328:
	case 93329:
	case 93330:
		//case 93331:
		//case 93332:
		//case 93332:
	case 93334:
	case 93335:
	case 93336:
	case 93337:
	case 93338:
	case 93339:
	case 93340:
	case 93341:
	case 93342:
	case 93343:
	case 93344:
	case 93345:
	case 93376:
	case 93377:
	case 93378:
	case 93379:
	case 93380:
	case 93381:
	case 93388:
	case 93389:
	case 93390:
	case 93391:
	case 93392:
	case 93393:
	case 93394:
	case 93395:
	case 93396:
	case 93397:
	case 93398:
	case 93399:
	case 93400:
	case 93401:
	case 93402:
	case 93403:
	case 93404:
	case 93405:
	case 93385:
	case 93386:
	case 93387:
	case 93316:
	case 93317:
		//case 93382:
		//case 93383:
		//case 93384:
#pragma endregion CUSTOM

	case 301:
	case 302:
	case 303:
	case 304:
	case 305:
	case 306:
	case 307:
	case 308:
	case 309:
	case 310:
	case 311:
	case 312:
	case 313:
	case 314:
	case 315:
	case 316:
	case 317:
	case 318:
	case 319:
	case 320:
	case 321:
	case 322:
	case 323:
	case 324:
	case 325:
	case 326:
	case 327:
	case 328:
	case 329:
	case 330:
	case 331:
	case 332:
	case 333:
	case 334:
	case 335:
	case 336:
	case 337:
	case 338:
	case 339:
	case 340:
	case 341:
	case 342:
	case 343:
	case 344:
	case 345:
	case 346:
	case 347:
	case 348:
	case 349:
	case 350:
	case 351:
	case 352:
	case 353:
	case 354:
	case 355:
	case 356:
	case 357:
	case 358:
	case 359:
	case 360:
	case 361:
	case 362:
	case 363:
	case 364:
	case 365:
	case 366:
	case 367:
	case 368:
	case 369:
	case 370:
	case 371:
	case 372:
	case 373:
	case 374:
	case 375:
	case 376:
	case 377:
	case 378:
	case 379:
	case 380:
	case 381:
	case 382:
	case 383:
	case 384:
	case 385:
	case 386:
	case 387:
	case 394:
	case 395:
	case 396:
	case 397:
	case 398:
	case 399:
	case 400:
	case 401:
	case 402:
		goto LABEL_1813;
	case 506:
		goto LABEL_1118;
	case 507:
		goto LABEL_1122;
	case 508:
		goto LABEL_1130;
	case 509:
		goto LABEL_1126;
	case 512:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1676, aEmptyChar);
		return 1;
	case 530:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1765, aEmptyChar);
		return 1;
	case 536:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1848, aEmptyChar);
		return 1;
	case 8110:
	case 8111:
	case 8112:
	case 8113:
	case 8114:
	case 8115:
	case 8150:
	case 8151:
	case 8152:
	case 76542:
	case 76543:
	case 76544:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, a1->iName, aEmptyChar);
		return 1;
	case 537:
		if (mMYINFO->mUseAvatar.aRebirthNum >= 7)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1850, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1858);
		}
		return 1;
	case 553:
		goto LABEL_1938;
	case 554:
		vReturnValue = -1;
		mPLAY->CheckFourGuildName(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aGuildName, &vReturnValue);
		if (vReturnValue)
		{
			mBASICUI->Insert1(2027);
		}
		else if (mMYINFO->mUseAvatar.aB4GStrElixir == 1)
		{
			mBASICUI->Insert1(2039);
		}
		else
		{
			if (mMYINFO->mUseAvatar.aLevel1 >= 145)
			{
				GSOUND::PlayClick();
				mMYINFO->mUseInventoryPage = tPage;
				mMYINFO->mUseInventoryIndex = tIndex;
				mCBOXUI->Set(7, 2004, aEmptyChar);
			}
			else
			{
				mBASICUI->Insert1(665);
			}
		}
		return 1;
	case 555:
		vReturnValue = -1;
		mPLAY->CheckFourGuildName(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aGuildName, &vReturnValue);
		if (!vReturnValue || vReturnValue == 1)
		{
			if (mMYINFO->mUseAvatar.aB4GHPElixir == 1)
			{
				mBASICUI->Insert1(2039);
			}
			else
			{
				if (mMYINFO->mUseAvatar.aLevel1 >= 145)
				{
					GSOUND::PlayClick();
					mMYINFO->mUseInventoryPage = tPage;
					mMYINFO->mUseInventoryIndex = tIndex;
					mCBOXUI->Set(7, 2005, aEmptyChar);
				}
				else
				{
					mBASICUI->Insert1(665);
				}
			}
		}
		else
		{
			mBASICUI->Insert1(2028);
		}
		return 1;
	case 556:
		vReturnValue = -1;
		mPLAY->CheckFourGuildName(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aGuildName, &vReturnValue);
		if (!vReturnValue || vReturnValue == 1 || vReturnValue == 2)
		{
			if (mMYINFO->mUseAvatar.aB4GDexElixir == 1)
			{
				mBASICUI->Insert1(2039);
			}
			else
			{
				if (mMYINFO->mUseAvatar.aLevel1 >= 145)
				{
					GSOUND::PlayClick();
					mMYINFO->mUseInventoryPage = tPage;
					mMYINFO->mUseInventoryIndex = tIndex;
					mCBOXUI->Set(7, 2006, aEmptyChar);
				}
				else
				{
					mBASICUI->Insert1(665);
				}
			}
		}
		else
		{
			mBASICUI->Insert1(2029);
		}
		return 1;
	case 557:
		vReturnValue = -1;
		mPLAY->CheckFourGuildName(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aGuildName, &vReturnValue);
		if (!vReturnValue || vReturnValue == 1 || vReturnValue == 2 || vReturnValue == 3)
		{
			if (mMYINFO->mUseAvatar.aB4GMPElixir == 1)
			{
				mBASICUI->Insert1(2039);
			}
			else
			{
				if (mMYINFO->mUseAvatar.aLevel1 >= 145)
				{
					GSOUND::PlayClick();
					mMYINFO->mUseInventoryPage = tPage;
					mMYINFO->mUseInventoryIndex = tIndex;
					mCBOXUI->Set(7, 2007, aEmptyChar);
				}
				else
				{
					mBASICUI->Insert1(665);
				}
			}
		}
		else
		{
			mBASICUI->Insert1(2030);
		}
		return 1;
	case 566:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 2114, aEmptyChar);
		return 1;
	case 567:
	case 592:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1892, aEmptyChar);
		return 1;
	case 574:
	case 2314:
		SAHS_5H(tPage, tIndex);
		return 1;
	case 577:
		goto LABEL_1918;
	case 578:
		if (mMYINFO->mUseAvatar.aEatElePotion / 1000 < 200)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1922, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1926);
		}
		return 1;
	case 579:
		if (mMYINFO->mUseAvatar.aEatElePotion % 1000 < 200)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1924, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1927);
		}
		return 1;
	case 580:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1960, aEmptyChar);
		return 1;
	case 581:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1962, aEmptyChar);
		return 1;
	case 582:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1964, aEmptyChar);
		return 1;
	case 583:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1966, aEmptyChar);
		return 1;
	case 584:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1968, aEmptyChar);
		return 1;
	case 585:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1970, aEmptyChar);
		return 1;
	case 586:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1972, aEmptyChar);
		return 1;
	case 587:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1974, aEmptyChar);
		return 1;
	case 590:
		if (!mPLAY->ReturnTribeRole(mMYINFO->mUseAvatar.aName, mMYINFO->mUseAvatar.aTribe))
		{
			mBASICUI->Insert1(842);
			return 1;
		}
		switch (mMYINFO->mUseAvatar.aTribe)
		{
		case 0:
			if (mMYINFO->mPresentZoneNumber != 1 && mMYINFO->mPresentZoneNumber != 2 && mMYINFO->mPresentZoneNumber != 3 && mMYINFO->mPresentZoneNumber != 4)
				goto LABEL_MSG_791;
			break;
		case 1:
			if (mMYINFO->mPresentZoneNumber != 6 && mMYINFO->mPresentZoneNumber != 7 && mMYINFO->mPresentZoneNumber != 8 && mMYINFO->mPresentZoneNumber != 9)
				goto LABEL_MSG_791;
			break;
		case 2:
			if (mMYINFO->mPresentZoneNumber != 11 && mMYINFO->mPresentZoneNumber != 12 && mMYINFO->mPresentZoneNumber != 13 && mMYINFO->mPresentZoneNumber != 14)
				goto LABEL_MSG_791;
			break;
		case 3:
			if (mMYINFO->mPresentZoneNumber != 140 && mMYINFO->mPresentZoneNumber != 141 && mMYINFO->mPresentZoneNumber != 142 && mMYINFO->mPresentZoneNumber != 143)
				goto LABEL_MSG_791;
			break;
		}
		if (mUTIL->CheckGeneralMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 2017, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(824);
		}
		return 1;
	case 591:
		if (mPLAY->ReturnTribeRole(mMYINFO->mUseAvatar.aName, mMYINFO->mUseAvatar.aTribe) != 1)
		{
			mBASICUI->Insert1(519);
			return 1;
		}
		if (mZONEMAININFO->ReturnZoneTribeInfo1(mMYINFO->mPresentZoneNumber) == -1 || !mZONEMAININFO->ReturnZoneTribeInfo1(mMYINFO->mPresentZoneNumber) || mZONEMAININFO->ReturnZoneTribeInfo1(mMYINFO->mPresentZoneNumber) == 1 || mZONEMAININFO->ReturnZoneTribeInfo1(mMYINFO->mPresentZoneNumber) == 2 || mZONEMAININFO->ReturnZoneTribeInfo1(mMYINFO->mPresentZoneNumber) == 3)
			goto LABEL_1149;
		goto LABEL_2061;
	case 593:
		goto LABEL_1922;
	case 601:
	case 723:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 2123, aEmptyChar);
		return 1;
	case 602:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 2125, aEmptyChar);
		return 1;
	case 603:
	case 604:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1581, aEmptyChar);
		return 1;
	case 8006:
		sprintf(tString, mMESSAGE->Return(2998), a1->iName);
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, tString, aEmptyChar);
		return 1;
	case 611:
	case 612:
	case 652:
	case 17040:
	case 17041:
		if (mMYINFO->mUseAvatar.aAnimalIndex < MAX_AVATAR_ANIMAL_NUM || mMYINFO->mUseAvatar.aAnimalIndex > MAX_AVATAR_ANIMAL_NUM2)
		{
			mBASICUI->Insert1(2186);
			return 1;
		}
		if (mUTIL->ReturnAnimalSort(mMYINFO->mUseAvatar.aAnimal[mMYINFO->mUseAvatar.aAnimalIndex % MAX_AVATAR_ANIMAL_NUM]) == 30)
		{
			mBASICUI->Insert1(2555);
			return 1;
		}
		sprintf(tString, mMESSAGE->Return(2998), a1->iName);
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, tString, aEmptyChar);
		return 1;
	case 632:
		goto LABEL_2063;
	case 636:
		goto LABEL_2069;
	case 637:
		goto LABEL_2073;
	case 638:
		goto LABEL_2077;
	case 639:
		goto LABEL_2081;
	case 640:
		if (mMYINFO->mUseAvatar.aEatElePotion / 1000 <= 190)
		{
			sprintf(tString, mMESSAGE->Return(2998), a1->iName);
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, tString, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1926);
		}
		return 1;
	case 641:
		if (mMYINFO->mUseAvatar.aEatElePotion % 1000 <= 190)
		{
			sprintf(tString, mMESSAGE->Return(2998), a1->iName);
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, tString, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1927);
		}
		return 1;
	case 649:
	case 650:
#ifdef LNW33
		//if (mMYINFO->mUseAvatar.aLevel1 < 113)
		//{
		//    mBASICUI->Insert1(524);
		//    return 1;
		//}
		//if (mMYINFO->mUseAvatar.aLevel2 != 12 || mLEVEL->ReturnHighExpValue(mMYINFO->mUseAvatar.aLevel2) != mMYINFO->mUseAvatar.aExp2)
		//    goto LABEL_MSG_2998;
		//goto LABEL_MSG_1576;
		if (mMYINFO->mUseAvatar.aLevel1 == LV_M33 && mMYINFO->mUseAvatar.aExp1 == MAX_NUMBER_SIZE)
			goto LABEL_MSG_1576;
#else
		if (mMYINFO->mUseAvatar.aLevel2 < 1)
		{
			mBASICUI->Insert1(524);
			return 1;
		}
		if (mMYINFO->mUseAvatar.aLevel2 == 12 && mLEVEL->ReturnHighExpValue(mMYINFO->mUseAvatar.aLevel2) == mMYINFO->mUseAvatar.aExp2)
			goto LABEL_MSG_1576;
		//if ( mMYINFO->mUseAvatar.aLevel1 == MAX_LIMIT_LEVEL_NUM && mMYINFO->mUseAvatar.aExp1 == MAX_NUMBER_SIZE && mMYINFO->mUseAvatar.aLevel2 == 0 )
		//    goto LABEL_MSG_1576;
		if (mMYINFO->mUseAvatar.aExp2 >= mLEVEL->ReturnHighExpValue(mMYINFO->mUseAvatar.aLevel2))
			goto LABEL_MSG_1576;
#endif
		goto LABEL_MSG_2998;
	case 651:
		if (mMYINFO->mUseAvatar.aEatStrPotion < 200 || mMYINFO->mUseAvatar.aEatDexPotion < 200 || mMYINFO->mUseAvatar.aEatManaPotion < 200 || mMYINFO->mUseAvatar.aEatLifePotion < 200)
			goto LABEL_MSG_2998;
		mBASICUI->Insert1(2203);
		return 1;
	case 665:
		sprintf(tString, mMESSAGE->Return(2998), a1->iName);
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCHUGSOUNG_WAR_UI->Set(1);
		return 1;
	case 667:
		if (mMYINFO->mUseAvatar.aLevel1 >= 145)
		{
			if (mCHUGSOUNG_WAR_UI->ZoneIndex(mMYINFO->mPresentZoneNumber) == -1)
			{
				mBASICUI->Insert1(2302);
			}
			else
			{
				sprintf(tString, mMESSAGE->Return(2998), a1->iName);
				GSOUND::Play(&mGDATA->mSOUND_05[2], 0, 100, 0);
				mMYINFO->mUseInventoryPage = tPage;
				mMYINFO->mUseInventoryIndex = tIndex;
				mCBOXUI->Set(7, tString, aEmptyChar);
			}
		}
		else
		{
			mBASICUI->Insert1(665);
		}
		return 1;
	case 707:
		if (mMYINFO->mUseAvatar.aDefenceUpNum < 12)
		{
			if (mMYINFO->mUseAvatar.aDefenceUpNum < mMYINFO->mUseAvatar.aRebirthNum)
			{
				sprintf(tString, mMESSAGE->Return(2998), a1->iName);
				GSOUND::PlayClick();
				mMYINFO->mUseInventoryPage = tPage;
				mMYINFO->mUseInventoryIndex = tIndex;
				mCBOXUI->Set(7, tString, aEmptyChar);
			}
			else
			{
				mBASICUI->Insert1(2308);
			}
		}
		else
		{
			mBASICUI->Insert1(2380);
		}
		return 1;
	case 712:
	case 713:
		if (mMYINFO->mUseAvatar.aLevel2 >= 12)
		{
			sprintf(tString, mMESSAGE->Return(2998), a1->iName);
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, tString, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1213);
		}
		return 1;
	case 801:
		if (mMYINFO->mUseAvatar.aLevel1 != LV_M33)
			goto LABEL_2184;
		if (mMYINFO->mUseAvatar.aEatLifePotion >= 200)
		{
			if (mMYINFO->mUseAvatar.aEatLifePotion < MAX_ELIXIRS_G12)
			{
				sprintf(tString, mMESSAGE->Return(2998), a1->iName);
				GSOUND::Play(&mGDATA->mSOUND_05[2], 0, 100, 0);
				mMYINFO->mUseInventoryPage = tPage;
				mMYINFO->mUseInventoryIndex = tIndex;
				mCBOXUI->Set(7, tString, aEmptyChar);
			}
			else
			{
				mBASICUI->Insert1(2324);
			}
		}
		else
		{
			mBASICUI->Insert1(2280);
		}
		return 1;
	case 802:
		if (mMYINFO->mUseAvatar.aLevel1 != LV_M33)
			goto LABEL_2184;
		if (mMYINFO->mUseAvatar.aEatManaPotion >= 200)
		{
			if (mMYINFO->mUseAvatar.aEatManaPotion < MAX_ELIXIRS_G12)
			{
				sprintf(tString, mMESSAGE->Return(2998), a1->iName);
				GSOUND::Play(&mGDATA->mSOUND_05[2], 0, 100, 0);
				mMYINFO->mUseInventoryPage = tPage;
				mMYINFO->mUseInventoryIndex = tIndex;
				mCBOXUI->Set(7, tString, aEmptyChar);
			}
			else
			{
				mBASICUI->Insert1(2325);
			}
		}
		else
		{
			mBASICUI->Insert1(2281);
		}
		return 1;
	case 803:
		if (mMYINFO->mUseAvatar.aLevel1 != LV_M33)
			goto LABEL_2184;
		if (mMYINFO->mUseAvatar.aEatStrPotion >= 200)
		{
			if (mMYINFO->mUseAvatar.aEatStrPotion < MAX_ELIXIRS_G12)
			{
				sprintf(tString, mMESSAGE->Return(2998), a1->iName);
				GSOUND::Play(&mGDATA->mSOUND_05[2], 0, 100, 0);
				mMYINFO->mUseInventoryPage = tPage;
				mMYINFO->mUseInventoryIndex = tIndex;
				mCBOXUI->Set(7, tString, aEmptyChar);
			}
			else
			{
				mBASICUI->Insert1(2326);
			}
		}
		else
		{
			mBASICUI->Insert1(2282);
		}
		return 1;
	case 804:
		if (mMYINFO->mUseAvatar.aLevel1 != LV_M33)
			goto LABEL_2184;
		if (mMYINFO->mUseAvatar.aEatDexPotion >= 200)
		{
			if (mMYINFO->mUseAvatar.aEatDexPotion < MAX_ELIXIRS_G12)
			{
				sprintf(tString, mMESSAGE->Return(2998), a1->iName);
				GSOUND::Play(&mGDATA->mSOUND_05[2], 0, 100, 0);
				mMYINFO->mUseInventoryPage = tPage;
				mMYINFO->mUseInventoryIndex = tIndex;
				mCBOXUI->Set(7, tString, aEmptyChar);
			}
			else
			{
				mBASICUI->Insert1(2327);
			}
		}
		else
		{
			mBASICUI->Insert1(2283);
		}
		return 1;
	case 805:
		if (mMYINFO->mUseAvatar.aLevel1 != LV_M33)
			goto LABEL_2184;
		if (mMYINFO->mUseAvatar.aEatElePotion / 1000 >= 200)
		{
			if (mMYINFO->mUseAvatar.aEatElePotion / 1000 < MAX_ELIXIRS_G12)
			{
				sprintf(tString, mMESSAGE->Return(2998), a1->iName);
				GSOUND::Play(&mGDATA->mSOUND_05[2], 0, 100, 0);
				mMYINFO->mUseInventoryPage = tPage;
				mMYINFO->mUseInventoryIndex = tIndex;
				mCBOXUI->Set(7, tString, aEmptyChar);
			}
			else
			{
				mBASICUI->Insert1(2328);
			}
		}
		else
		{
			mBASICUI->Insert1(2284);
		}
		return 1;
	case 806:
		if (mMYINFO->mUseAvatar.aLevel1 != LV_M33)
		{
			if (mMYINFO->mUseAvatar.aEatElePotion % 1000 >= 200)
			{
				if (mMYINFO->mUseAvatar.aEatElePotion % 1000 < MAX_ELIXIRS_G12)
				{
					sprintf(tString, mMESSAGE->Return(2998), a1->iName);
					GSOUND::Play(&mGDATA->mSOUND_05[2], 0, 100, 0);
					mMYINFO->mUseInventoryPage = tPage;
					mMYINFO->mUseInventoryIndex = tIndex;
					mCBOXUI->Set(7, tString, aEmptyChar);
				}
				else
				{
					mBASICUI->Insert1(2329);
				}
			}
			else
			{
				mBASICUI->Insert1(2285);
			}
		}
		else
		{
		LABEL_2184:
			mBASICUI->Insert1("[SYSTEM]Must be level M33 to use this.");
		}
		return 1;
	case 814:
	case 815:
	case 816:
	case 817:
	case 818:
	case 819:
	case 820:
	case 821:
		for (k = 0; k < 10 && (a1->iIndex != 814 || mMYINFO->mUseAvatar.aAnimal[k] != 1307) && (a1->iIndex != 815 || mMYINFO->mUseAvatar.aAnimal[k] != 1325) && (a1->iIndex != 816 || mMYINFO->mUseAvatar.aAnimal[k] != 1328) && (a1->iIndex != 817 || mMYINFO->mUseAvatar.aAnimal[k] != 1309) && (a1->iIndex != 818 || mMYINFO->mUseAvatar.aAnimal[k] != 1319) && (a1->iIndex != 819 || mMYINFO->mUseAvatar.aAnimal[k] != 1308) && (a1->iIndex != 820 || mMYINFO->mUseAvatar.aAnimal[k] != 1315) && (a1->iIndex != 821 || mMYINFO->mUseAvatar.aAnimal[k] != 1322) && (a1->iIndex != 821 || mMYINFO->mUseAvatar.aAnimal[k] != 17058) && mMYINFO->mUseAvatar.aAnimal[k] != a1->iIndex; ++k)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; ++k)
			;
		if (k == 10)
			goto LABEL_2249;
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		switch (a1->iIndex)
		{
		case 814:
			mCBOXUI->Set(7, 1232, aEmptyChar);
			break;
		case 815:
			mCBOXUI->Set(7, 1729, aEmptyChar);
			break;
		case 816:
			mCBOXUI->Set(7, 1732, aEmptyChar);
			break;
		case 817:
			mCBOXUI->Set(7, 1234, aEmptyChar);
			break;
		case 818:
			mCBOXUI->Set(7, 1557, aEmptyChar);
			break;
		case 819:
			mCBOXUI->Set(7, 1233, aEmptyChar);
			break;
		case 820:
			mCBOXUI->Set(7, 1363, aEmptyChar);
			break;
		case 821:
			mCBOXUI->Set(7, 1560, aEmptyChar);
			break;
		}
		return 1;
	case 865:
		if (mUTIL->CheckOverMaximum(mMYINFO->mUseAvatar.aMoney, 500000000))
		{
			mBASICUI->Insert1(116);
		}
		else
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			sprintf(tString, mMESSAGE->Return(2998), a1->iName);
			mCBOXUI->Set(7, tString, aEmptyChar);
		}
		return 1;
	case 867:
		goto LABEL_2272;
	case 886:
		if (mMYINFO->mUseAvatar.aLevel2 < 1)//!= 11)
			goto LABEL_2213;
		for (index01 = 0; index01 < MAX_EQUIP_SLOT_NUM; index01++)
		{
			if (mMYINFO->mUseAvatar.aEquip[index01][0] != 0)
			{
				mBASICUI->Insert1("[SYSTEM] You need to unequip your equipment to use it.");
				return 1;
			}
		}
		if (mMYINFO->mUseAvatar.aSkillPoint < (100 * mMYINFO->mUseAvatar.aLevel2))
		{
			sprintf(tString, "[SYSTEM] You need to have %d skill points to use it.", (100 * mMYINFO->mUseAvatar.aLevel2));
			mBASICUI->Insert1(tString);
			return 1;
		}
		//if (mMYINFO->mUseAvatar.aExp2 >= mLEVEL->ReturnHighExpValue(11))
		//{
		sprintf(tString, mMESSAGE->Return(2998), a1->iName);
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, tString, aEmptyChar);
		//}
		//else
		//{
		//    mBASICUI->Insert1(2308);
		//}
		return 1;
	case 891:
		if (mMYINFO->mUseAvatar.aKillOtherTribe >= 10000)
		{
			if (mMYINFO->mUseAvatar.aTitle % 100 >= 12)
			{
				if (mMYINFO->mUseAvatar.aTitle % 100 < 14)
				{
					GSOUND::PlayClick();
					mMYINFO->mUseInventoryPage = tPage;
					mMYINFO->mUseInventoryIndex = tIndex;
					sprintf(tString, mMESSAGE->Return(2998), a1->iName);
					mCBOXUI->Set(7, tString, aEmptyChar);
				}
				else
				{
					mBASICUI->Insert1(940);
				}
			}
			else
			{
				mBASICUI->Insert1(2511);
			}
		}
		else
		{
			mBASICUI->Insert1(871);
		}
		return 1;
	case 979:
	case 980:
	case 981:
		if (a1->iIndex == 979)
		{
			if (mMYINFO->mUseAvatar.aLevel2 > 11 || mMYINFO->mUseAvatar.aLevel2 < 1)
				goto LABEL_2213;
		}
		else if (a1->iIndex == 980)
		{
			if (mMYINFO->mUseAvatar.aLevel2 > 0 || mMYINFO->mUseAvatar.aLevel1 < 113)
				goto LABEL_2213;
		}
		else if (a1->iIndex == 981 && (mMYINFO->mUseAvatar.aLevel1 > 112 || mMYINFO->mUseAvatar.aLevel1 < 10))
		{
			goto LABEL_2213;
		}
		if (!mUTIL->ReturnBalanceZone(mMYINFO->mPresentZoneNumber))
			goto LABEL_MSG_791;
		switch (mMYINFO->mPresentZoneNumber)
		{
		case 85:
		case 99:
		case 100:
		case 196:
			if (mMYINFO->mStatBalance <= 0)
			{
				sprintf(tString, mMESSAGE->Return(2998), a1->iName);
				GSOUND::Play(&mGDATA->mSOUND_05[2], 0, 100, 0);
				mMYINFO->mUseInventoryPage = tPage;
				mMYINFO->mUseInventoryIndex = tIndex;
				mCBOXUI->Set(7, tString, aEmptyChar);
			}
			else
			{
				mBASICUI->Insert1(1959);
			}
			break;
		default:
			goto LABEL_MSG_791;
		}
		return 1;
	case 982:
		if (mUTIL->CheckOverMaximum(mMYINFO->mUseAvatar.aMoney, 500000000))
		{
			mBASICUI->Insert1(116);
		}
		else
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			sprintf(tString, mMESSAGE->Return(2998), a1->iName);
			mCBOXUI->Set(7, tString, aEmptyChar);
		}
		return 1;
	case 1017:
		goto LABEL_1118;
	case 1018:
		goto LABEL_1122;
	case 1026:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(6, 289, aEmptyChar);
		Off();
		return 1;
	case 1027:
		if (mCInnerAuto->GetIsBegin() != 1)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, mMESSAGE->Return(293), mMESSAGE->Return(631));
		}
		return 1;
	case 1028:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 291, aEmptyChar);
		return 1;
	case 1035:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 609, aEmptyChar);
		return 1;
	case 1036:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 610, aEmptyChar);
		return 1;
	case 1037:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 611, aEmptyChar);
		return 1;
	case 539:
	case 1041:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 295, aEmptyChar);
		return 1;
	case 1043:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 834, aEmptyChar);
		return 1;
	case 1045:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 486, aEmptyChar);
		return 1;
	case 1047:
		if (mMYINFO->mUseAvatar.aLevel1 >= 113)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 297, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(524);
		}
		return 1;
	case 1048:
		if (mMYINFO->mUseAvatar.aLevel1 >= 100)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 664, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(818);
		}
		return 1;
	case 1049:
		if (mMYINFO->mUseAvatar.aLevel1 >= 145)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 666, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(665);
		}
		return 1;
	case 1066:
		if (mCInnerAuto->GetIsBegin() != 1)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			uType = 2;
			mSelectSkillType = 0;
			mSelectSkillSlot = -1;
		}
		return 1;
	case 1075:
		if (!mPLAY->ReturnTribeRole(mMYINFO->mUseAvatar.aName, mMYINFO->mUseAvatar.aTribe) || mMYINFO->mUseAvatar.aTribe)
			goto LABEL_1303;
		if (mMYINFO->mPresentZoneNumber != 2 && mMYINFO->mPresentZoneNumber != 3 && mMYINFO->mPresentZoneNumber != 4 && mMYINFO->mPresentZoneNumber != 7 && mMYINFO->mPresentZoneNumber != 8 && mMYINFO->mPresentZoneNumber != 9 && mMYINFO->mPresentZoneNumber != 12 && mMYINFO->mPresentZoneNumber != 13 && mMYINFO->mPresentZoneNumber != 14 && mMYINFO->mPresentZoneNumber != 141 && mMYINFO->mPresentZoneNumber != 142 && mMYINFO->mPresentZoneNumber != 143)
			goto LABEL_MSG_791;
		if (mUTIL->CheckGeneralMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 787, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(824);
		}
		return 1;
	case 1076:
		if (!mPLAY->ReturnTribeRole(mMYINFO->mUseAvatar.aName, mMYINFO->mUseAvatar.aTribe) || mMYINFO->mUseAvatar.aTribe != 1)
			goto LABEL_1303;
		if (mMYINFO->mPresentZoneNumber != 2 && mMYINFO->mPresentZoneNumber != 3 && mMYINFO->mPresentZoneNumber != 4 && mMYINFO->mPresentZoneNumber != 7 && mMYINFO->mPresentZoneNumber != 8 && mMYINFO->mPresentZoneNumber != 9 && mMYINFO->mPresentZoneNumber != 12 && mMYINFO->mPresentZoneNumber != 13 && mMYINFO->mPresentZoneNumber != 14 && mMYINFO->mPresentZoneNumber != 141 && mMYINFO->mPresentZoneNumber != 142 && mMYINFO->mPresentZoneNumber != 143)
			goto LABEL_MSG_791;
		if (mUTIL->CheckGeneralMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 788, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(824);
		}
		return 1;
	case 1077:
		if (!mPLAY->ReturnTribeRole(mMYINFO->mUseAvatar.aName, mMYINFO->mUseAvatar.aTribe) || mMYINFO->mUseAvatar.aTribe != 2)
			goto LABEL_1303;
		if (mMYINFO->mPresentZoneNumber != 2 && mMYINFO->mPresentZoneNumber != 3 && mMYINFO->mPresentZoneNumber != 4 && mMYINFO->mPresentZoneNumber != 7 && mMYINFO->mPresentZoneNumber != 8 && mMYINFO->mPresentZoneNumber != 9 && mMYINFO->mPresentZoneNumber != 12 && mMYINFO->mPresentZoneNumber != 13 && mMYINFO->mPresentZoneNumber != 14 && mMYINFO->mPresentZoneNumber != 141 && mMYINFO->mPresentZoneNumber != 142 && mMYINFO->mPresentZoneNumber != 143)
			goto LABEL_MSG_791;
		if (mUTIL->CheckGeneralMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 789, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(824);
		}
		return 1;
	case 1078:
		if (mPLAY->ReturnTribeRole(mMYINFO->mUseAvatar.aName, mMYINFO->mUseAvatar.aTribe) && mMYINFO->mUseAvatar.aTribe == 3)
		{
			if (mMYINFO->mPresentZoneNumber == 2 || mMYINFO->mPresentZoneNumber == 3 || mMYINFO->mPresentZoneNumber == 4 || mMYINFO->mPresentZoneNumber == 7 || mMYINFO->mPresentZoneNumber == 8 || mMYINFO->mPresentZoneNumber == 9 || mMYINFO->mPresentZoneNumber == 12 || mMYINFO->mPresentZoneNumber == 13 || mMYINFO->mPresentZoneNumber == 14 || mMYINFO->mPresentZoneNumber == 141 || mMYINFO->mPresentZoneNumber == 142 || mMYINFO->mPresentZoneNumber == 143)
			{
				if (mUTIL->CheckGeneralMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
				{
					GSOUND::PlayClick();
					mMYINFO->mUseInventoryPage = tPage;
					mMYINFO->mUseInventoryIndex = tIndex;
					mCBOXUI->Set(7, 790, aEmptyChar);
				}
				else
				{
					mBASICUI->Insert1(824);
				}
			}
			else
			{
			LABEL_MSG_791:
				mBASICUI->Insert1(791);
			}
		}
		else
		{
		LABEL_1303:
			mBASICUI->Insert1(786);
		}
		return 1;
	case 1092:
	LABEL_1126:
		if (mMYINFO->mUseAvatar.aEatStrPotion < 200)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 875, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(873);
		}
		return 1;
	case 1093:
	LABEL_1130:
		if (mMYINFO->mUseAvatar.aEatDexPotion < 200)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 876, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(874);
		}
		return 1;
	case 1094:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		sprintf(tString, mMESSAGE->Return(2998), a1->iName);
		mCBOXUI->Set(7, tString, aEmptyChar);
		return 1;
	case 1095:
	case 1124:
	case 1187:
	case 7016:
		SUSE_SOS_HOUR(tPage, tIndex);
		return 1;
	case 1097:
		if (mMYINFO->mUseAvatar.aLevel1 >= 113)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 993, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(524);
		}
		return 1;
	case 1098:
		if (mMYINFO->mUseAvatar.aLevel1 >= 113)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 992, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(524);
		}
		return 1;
	case 1104:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 647, aEmptyChar);
		return 1;
	case 1105:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		uType = 3;
		mSelectSkillType = 0;
		mSelectSkillSlot = -1;
		return 1;
	case 1109:
#ifndef MG5ORIGIN
		if (mZONEMAININFO->ReturnZoneTribeInfo1(mMYINFO->mPresentZoneNumber) != -1 && mZONEMAININFO->ReturnZoneTribeInfo1(mMYINFO->mPresentZoneNumber) && mZONEMAININFO->ReturnZoneTribeInfo1(mMYINFO->mPresentZoneNumber) != 1 && mZONEMAININFO->ReturnZoneTribeInfo1(mMYINFO->mPresentZoneNumber) != 2 && mZONEMAININFO->ReturnZoneTribeInfo1(mMYINFO->mPresentZoneNumber) != 3)
			goto LABEL_2061;
#endif
	LABEL_1149:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		uType = 5;
		return 1;
	case 1116:
		if (mMYINFO->mUseAvatar.aEatLifePotion >= 1)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1376, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1382);
		}
		return 1;
	case 1117:
		if (mMYINFO->mUseAvatar.aEatManaPotion >= 1)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1377, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1383);
		}
		return 1;
	case 1120:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 801, aEmptyChar);
		return 1;
	case 1121:
		if (mMYINFO->mUseAvatar.aLevel1 < 1 || mMYINFO->mUseAvatar.aLevel1 > 112)
			goto LABEL_1343;
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 895, aEmptyChar);
		return 1;
	case 1122:
		if (mMYINFO->mUseAvatar.aLevel1 < 1 || mMYINFO->mUseAvatar.aLevel1 > 112)
			goto LABEL_1343;
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 896, aEmptyChar);
		return 1;
	case 1123:
	case 1234:
		if (mMYINFO->mUseAvatar.aLevel1 < 1 || mMYINFO->mUseAvatar.aLevel1 > 112)
			goto LABEL_1343;
		goto LABEL_MSG_2998;
	case 1125:
		if (mMYINFO->mUseAvatar.aLevel1 >= 40)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			sprintf(tString, mMESSAGE->Return(2998), a1->iName);
			mCBOXUI->Set(7, tString, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(2200);
		}
		return 1;

	case 1101: //Storage vault[30d] can not use
	case 1130: //Storage vault[30d]
	case 1140: //Storage vault[60d]
	case 2020: //Storage Vault [30d]
	case 1357: //Storage Vault [180d]
		SUSE_SV(tPage, tIndex, a1);
		return 1;

	case 1132:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1375, aEmptyChar);
		return 1;
	case 1134:
		if (mMYINFO->mUseAvatar.aLevel1 < 1 || mMYINFO->mUseAvatar.aLevel1 > 99)
			goto LABEL_1192;
		if (mMYINFO->mUseAvatar.aLevel2 <= 0)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 669, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(668);
		}
		return 1;
	case 1135:
		if (mMYINFO->mUseAvatar.aLevel1 < 100 || mMYINFO->mUseAvatar.aLevel1 > 112)
			goto LABEL_1199;
		if (mMYINFO->mUseAvatar.aLevel2 <= 0)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 671, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(670);
		}
		return 1;
	case 1136:
		if (mMYINFO->mUseAvatar.aLevel1 < 113 || mMYINFO->mUseAvatar.aLevel1 > 145)
			goto LABEL_1206;
		if (mMYINFO->mUseAvatar.aLevel2 <= 0)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 673, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(672);
		}
		return 1;
	case 1137:
		if (mMYINFO->mUseAvatar.aLevel1 >= 1 && mMYINFO->mUseAvatar.aLevel1 <= 99)
		{
			if (mMYINFO->mUseAvatar.aLevel2 <= 0)
			{
				GSOUND::PlayClick();
				mMYINFO->mUseInventoryPage = tPage;
				mMYINFO->mUseInventoryIndex = tIndex;
				uType = 4;
				mSelectStatusType = 0;
			}
			else
			{
				mBASICUI->Insert1(668);
			}
		}
		else
		{
		LABEL_1192:
			mBASICUI->Insert1(668);
		}
		return 1;
	case 1138:
		if (mMYINFO->mUseAvatar.aLevel1 >= 100 && mMYINFO->mUseAvatar.aLevel1 <= 112)
		{
			if (mMYINFO->mUseAvatar.aLevel2 <= 0)
			{
				GSOUND::PlayClick();
				mMYINFO->mUseInventoryPage = tPage;
				mMYINFO->mUseInventoryIndex = tIndex;
				uType = 4;
				mSelectStatusType = 0;
			}
			else
			{
				mBASICUI->Insert1(670);
			}
		}
		else
		{
		LABEL_1199:
			mBASICUI->Insert1(670);
		}
		return 1;
	case 1139:
		SUSE_STAT_CLEAN_L(tPage, tIndex);
		return 1;
	case 1142:
		goto LABEL_1211;
	case 1144:
	case 1239:
		goto LABEL_1350;


	case 1147:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 974, aEmptyChar);
		return 1;
	case 1148:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 973, aEmptyChar);
		return 1;
	case 1150:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 971, aEmptyChar);
		return 1;
	case 1151:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 970, aEmptyChar);
		return 1;
	case 1152:
		goto LABEL_1685;
	case 1154:
		goto LABEL_1684;
	case 1155:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1137, aEmptyChar);
		return 1;
	case 1157:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1151, aEmptyChar);
		return 1;
	case 1158:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1152, aEmptyChar);
		return 1;
	case 1159:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1153, aEmptyChar);
		return 1;
	case 1160:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1154, aEmptyChar);
		return 1;
	case 1161:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1155, aEmptyChar);
		return 1;
	case 1162:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1156, aEmptyChar);
		return 1;
	case 1163:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1157, aEmptyChar);
		return 1;
	case 1164:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1158, aEmptyChar);
		return 1;
	case 1165:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1159, aEmptyChar);
		return 1;
	case 1166:
#ifdef ONLINE_FOR_DS
	case 99405:
#endif
		goto LABEL_1706;
	case 1167:
		goto LABEL_1711;
	case 1168:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1312, aEmptyChar);
		return 1;
	case 1169:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1313, aEmptyChar);
		return 1;
	case 1170:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1314, aEmptyChar);
		return 1;
	case 1171:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		uType = 6;
		mChangeGenderType = mMYINFO->mUseAvatar.aGender;
		mChangeHeadType = mMYINFO->mUseAvatar.aHeadType;
		mChangeFaceType = mMYINFO->mUseAvatar.aFaceType;
		return 1;
	case 8153: /*Faction Transfer*/
	case 8154: /*Faction Transfer*/
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mFTransferTribe = mMYINFO->mUseAvatar.aPreviousTribe;
		uType = 11;
		return 1;
	case 1173:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1252, aEmptyChar);
		return 1;
	case 1174:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1253, aEmptyChar);
		return 1;
	case 1175:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1254, aEmptyChar);
		return 1;
	case 1176:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1255, aEmptyChar);
		return 1;
	case 1177:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1256, aEmptyChar);
		return 1;
	case 1180:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1288, aEmptyChar);
		return 1;
	case 1181:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1289, aEmptyChar);
		return 1;
	case 1182:
		if (mMYINFO->mUseAvatar.aEatDexPotion >= 1)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1378, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1384);
		}
		return 1;
	case 1183:
		if (mMYINFO->mUseAvatar.aEatStrPotion >= 1)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1379, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1385);
		}
		return 1;
	case 1185:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1380, aEmptyChar);
		return 1;
	case 1186:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1381, aEmptyChar);
		return 1;
	case 1188:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1410, aEmptyChar);
		return 1;
	case 1189:
		if (mMYINFO->mUseAvatar.aTribe == 3)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1435, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1434);
		}
		return 1;
	case 1190:
#ifdef ONLINE_FOR_DS
	case 99402:
#endif
		goto LABEL_1800;
	case 1191:
	case 1192:
	case 1193:
	case 1194:
	case 1195:
	case 1196:
	case 1197:
	case 1198:
	case 1199:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, (a1->iIndex % 1191 + 1530), aEmptyChar);
		return 1;
	case 1202:
	case 1203:
	case 1204:
	case 1205:
	case 1206:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, (a1->iIndex + 476), aEmptyChar);
		return 1;
	case 1207:
	case 1208:
	case 1209:
	case 1210:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		switch (a1->iIndex)
		{
		case 1207:
			mCBOXUI->Set(7, 1739, aEmptyChar);
			break;
		case 1208:
			mCBOXUI->Set(7, 1741, aEmptyChar);
			break;
		case 1209:
			mCBOXUI->Set(7, 1743, aEmptyChar);
			break;
		case 1210:
			mCBOXUI->Set(7, 1745, aEmptyChar);
			break;
		}
		return 1;

	case 558:
	case 1211:
		SUSE_GUILD_SCROLL(tPage, tIndex);
		return 1;
	case 1214:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		uType = 8;
		mChangeHeadType = mMYINFO->mUseAvatar.aHeadType;
		mChangeFaceType = mMYINFO->mUseAvatar.aFaceType;
		return 1;

	case 610:
	case 658:
	case 686:
	case 687:
	case 1217:
	case 8105:
		SAHS_DAY(tPage, tIndex);
		return 1;

	case 1218:
	LABEL_1922:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1900, aEmptyChar);
		return 1;
	case 1219:
		goto LABEL_1942;
	case 1220:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 2121, aEmptyChar);
		return 1;
	case 1223:
	case 1238:
		if (mMYINFO->mUseAvatar.aMoney <= 1500000000)
		{
			sprintf(tString, mMESSAGE->Return(2998), a1->iName);
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, tString, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1303);
		}
		return 1;
	case 1224:
#ifndef MG5ORIGIN
		if (mZONEMAININFO->ReturnZoneTribeInfo1(mMYINFO->mPresentZoneNumber) == -1 || !mZONEMAININFO->ReturnZoneTribeInfo1(mMYINFO->mPresentZoneNumber) || mZONEMAININFO->ReturnZoneTribeInfo1(mMYINFO->mPresentZoneNumber) == 1 || mZONEMAININFO->ReturnZoneTribeInfo1(mMYINFO->mPresentZoneNumber) == 2 || mZONEMAININFO->ReturnZoneTribeInfo1(mMYINFO->mPresentZoneNumber) == 3)
#endif
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			uType = 9;

#ifdef LNW33

			mDungeonScroll[0][13] = mDungeonScroll[1][13] = mDungeonScroll[2][13] = mDungeonScroll[3][13] = 0;
			int tTribe = mMYINFO->mUseAvatar.aTribe;
			int tAlliance = mPLAY->ReturnAllianceTribe(tTribe);
			int tLevel = mMYINFO->mUseAvatar.aLevel1;
			if (tTribe == mPLAY->mWorldInfo.mZone038WinTribe || tAlliance == mPLAY->mWorldInfo.mZone038WinTribe)
			{
				if (tLevel >= mZONEMAININFO->ReturnMinZoneLevelInfo(39) && tLevel <= mZONEMAININFO->ReturnMaxZoneLevelInfo(39)) {
					mDungeonScroll[tTribe][13] = 39;
				}
				else if (tLevel >= mZONEMAININFO->ReturnMinZoneLevelInfo(144) && tLevel <= mZONEMAININFO->ReturnMaxZoneLevelInfo(144)) {
					mDungeonScroll[tTribe][13] = 144;
				}
				else if (tLevel >= mZONEMAININFO->ReturnMinZoneLevelInfo(313) && tLevel <= mZONEMAININFO->ReturnMaxZoneLevelInfo(313)) {
					mDungeonScroll[tTribe][13] = 313;
				}
				else if (tLevel >= mZONEMAININFO->ReturnMinZoneLevelInfo(145) && tLevel <= mZONEMAININFO->ReturnMaxZoneLevelInfo(145)) {
					mDungeonScroll[tTribe][13] = 145;
				}
			}

#endif

			return 1;
		}
#ifndef MG5ORIGIN
		else
#endif
		{
		LABEL_2061:
			mBASICUI->Insert1(899);
		}
		return 1;
	case 1241:
		goto LABEL_2063;
	case 1242:
	LABEL_1918:
		if (mMYINFO->mUseAvatar.aRebirthNum >= 12)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1896, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1934);
		}
		return 1;
	case 1302:
		for (k = 0; k < MAX_AVATAR_ANIMAL_NUM
			&& mMYINFO->mUseAvatar.aAnimal[k] != ANIMAL_NUM_PIG1
			;
			k++
			)
			;
		if (k < MAX_AVATAR_ANIMAL_NUM)
			goto LABEL_2394;
		for (k = 0; k < MAX_AVATAR_ANIMAL_NUM && mMYINFO->mUseAvatar.aAnimal[k]; k++)
			;
		if (k == MAX_AVATAR_ANIMAL_NUM)
		{
			mBASICUI->Insert1(914);
		}
		else
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 911, aEmptyChar);
		}
		return 1;
	case 1303:
		for (k = 0; k < MAX_AVATAR_ANIMAL_NUM
			&& mMYINFO->mUseAvatar.aAnimal[k] != ANIMAL_NUM_DEER1
			;
			k++
			)
			;
		if (k < MAX_AVATAR_ANIMAL_NUM)
			goto LABEL_2394;
		for (k = 0; k < MAX_AVATAR_ANIMAL_NUM && mMYINFO->mUseAvatar.aAnimal[k]; k++)
			;
		if (k == MAX_AVATAR_ANIMAL_NUM)
		{
			mBASICUI->Insert1(914);
		}
		else
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 912, aEmptyChar);
		}
		return 1;
	case 1305:
		goto LABEL_1428;
	case 1306:
		goto LABEL_1443;
	case 1307:
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k] != 1307 && mMYINFO->mUseAvatar.aAnimal[k] != 814; ++k)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; ++k)
			;
		if (k == 10)
		{
			mBASICUI->Insert1(914);
		}
		else
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1232, aEmptyChar);
		}
		return 1;
	case 1308:
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k] != 1308 && mMYINFO->mUseAvatar.aAnimal[k] != 819; ++k)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; ++k)
			;
		if (k == 10)
		{
			mBASICUI->Insert1(914);
		}
		else
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1233, aEmptyChar);
		}
		return 1;
	case 1309:
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k] != 1309 && mMYINFO->mUseAvatar.aAnimal[k] != 817; ++k)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; ++k)
			;
		if (k == 10)
		{
			mBASICUI->Insert1(914);
		}
		else
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1234, aEmptyChar);
		}
		return 1;
	case 1313:
		goto LABEL_1501;
	case 1314:
		goto LABEL_1514;
	case 1315:
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k] != 1315 && mMYINFO->mUseAvatar.aAnimal[k] != 820; k++)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; k++)
			;
		if (k == 10)
		{
			mBASICUI->Insert1(914);
		}
		else
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1363, aEmptyChar);
		}
		return 1;
	case 1316:
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k] != 1316; k++)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; k++)
			;
		if (k == 10)
			goto LABEL_2249;
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1406, aEmptyChar);
		return 1;
	case 1317:
	case 1318:
	case 1319:
	case 1320:
	case 1321:
	case 1322:
		goto LABEL_1558;
	case 1323:
	case 1324:
	case 1325:
	case 1326:
	case 1327:
	case 1328:
		goto LABEL_1602;
	case ANIMAL_NUM_PUMA1:
	case ANIMAL_NUM_PUMA2:
	case ANIMAL_NUM_PUMA3:

		//switch (a1->iIndex)
		//{
		//case ANIMAL_NUM_PUMA1:
		//case ANIMAL_NUM_PUMA2:
		//case ANIMAL_NUM_PUMA3:
		//    if (mMYINFO->mUseAvatar.aLevel1 < 145)
		//    {
		//        return;
		//    }
		//    break;
		//}

		for (k = 0;
			k < MAX_AVATAR_ANIMAL_NUM &&
			mMYINFO->mUseAvatar.aAnimal[k] != a1->iIndex &&
			(a1->iIndex != 1329 || mMYINFO->mUseAvatar.aAnimal[k] != 17059) &&
			(a1->iIndex != 1330 || mMYINFO->mUseAvatar.aAnimal[k] != 17060) &&
			(a1->iIndex != 1331 || mMYINFO->mUseAvatar.aAnimal[k] != 17061); ++k)
			;
		if (k < MAX_AVATAR_ANIMAL_NUM)
		{
		LABEL_2394:
			mBASICUI->Insert1(908);
		}
		else
		{
			for (k = 0; k < MAX_AVATAR_ANIMAL_NUM && mMYINFO->mUseAvatar.aAnimal[k]; ++k)
				;
			if (k == MAX_AVATAR_ANIMAL_NUM)
			{
			LABEL_2249:
				mBASICUI->Insert1(914);
			}
			else
			{
				GSOUND::PlayClick();
				mMYINFO->mUseInventoryPage = tPage;
				mMYINFO->mUseInventoryIndex = tIndex;
				mCBOXUI->Set(7, a1->iIndex + 4, aEmptyChar);
			}
		}
		return 1;
	case 1332:
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k] != 1332; k++)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; k++)
			;
		if (k == 10)
			goto LABEL_2249;
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, a1->iName, aEmptyChar);
		return 1;
	case 1333:
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k] != 1333; k++)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; k++)
			;
		if (k == 10)
			goto LABEL_2249;
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, a1->iName, aEmptyChar);
		return 1;
	case 1334:
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k] != 1334; k++)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; k++)
			;
		if (k == 10)
			goto LABEL_2249;
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, a1->iName, aEmptyChar);
		return 1;
	case 1335:
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k] != 1335; k++)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; k++)
			;
		if (k == 10)
			goto LABEL_2249;
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, a1->iName, aEmptyChar);
		return 1;
	case 1336:
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k] != 1336; k++)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; k++)
			;
		if (k == 10)
			goto LABEL_2249;
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, a1->iName, aEmptyChar);
		return 1;
	case 1337:
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k] != 1337; k++)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; k++)
			;
		if (k == 10)
			goto LABEL_2249;
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, a1->iName, aEmptyChar);
		return 1;
	case 1338:
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k] != 1338; k++)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; k++)
			;
		if (k == 10)
			goto LABEL_2249;
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, a1->iName, aEmptyChar);
		return 1;
	case 1339:
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k] != 1339; k++)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; k++)
			;
		if (k == 10)
			goto LABEL_2249;
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, a1->iName, aEmptyChar);
		return 1;
	case 1340:
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k] != 1340; k++)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; k++)
			;
		if (k == 10)
			goto LABEL_2249;
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, a1->iName, aEmptyChar);
		return 1;
	case 1341:
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k] != 1341; k++)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; k++)
			;
		if (k == 10)
			goto LABEL_2249;
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, a1->iName, aEmptyChar);
		return 1;

	case 1355:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 996, aEmptyChar);
		return 1;
	case 1358:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 999, aEmptyChar);
		return 1;
	case 1359:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1000, aEmptyChar);
		return 1;
	case 1367:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1179, aEmptyChar);
		return 1;
	case 1370:
		if (mMYINFO->mUseAvatar.aLevel1 >= 113)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1194, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1196);
		}
		return 1;
	case 1371:
	case 1372:
	case 1373:
	case 1374:
	case 1375:
	case 1376:
	case 1377:
		if (mMYINFO->mUseAvatar.aLevel2 >= 12)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1214 + (a1->iIndex - 1371), aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1213);
		}
		return 1;
	case 1378:
	case 17116:
		if (mMYINFO->mUseAvatar.aLevel2 >= 12)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1241, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1213);
		}
		return 1;
	case 1379:
		if (mMYINFO->mUseAvatar.aLevel2 >= 12)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1240, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1213);
		}
		return 1;
	case 1419:
		if (mMYINFO->mUseAvatar.aLevel1 < 1 || mMYINFO->mUseAvatar.aLevel1 > 112)
			goto LABEL_1343;
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1367, aEmptyChar);
		return 1;
	case 1420:
		if (mMYINFO->mUseAvatar.aLevel1 >= 1 && mMYINFO->mUseAvatar.aLevel1 <= 112)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1368, aEmptyChar);
		}
		else
		{
		LABEL_1343:
			mBASICUI->Insert1(835);
		}
		return 1;
	case 1421:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1369, aEmptyChar);
		return 1;
	case 1434:
		if (mMYINFO->mUseAvatar.aRebirthNum >= 1)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1418, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1417);
		}
		return 1;
	case 1436:
	case 1458:
#ifdef ONLINE_FOR_DS
	case 99401:
#endif
		goto LABEL_1795;
	case 1438:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1429, aEmptyChar);
		return 1;
	case 1439:
		goto LABEL_1793;
	case 1444:
	case 1445:
	case 1446:
	case 1447:
	case 1448:
	case 1449:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, a1->iIndex + 1, aEmptyChar);
		return 1;
	case 1450:
	LABEL_1350:
		if (mMYINFO->mUseAvatar.aMoney <= 1900000000)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 890, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1303);
		}
		return 1;
	case 1451:
	LABEL_1501:
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k] != 1313; ++k)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; ++k)
			;
		if (k == 10)
		{
			mBASICUI->Insert1(914);
		}
		else
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1361, aEmptyChar);
		}
		return 1;
	case 1118:
	case 1454:
		SUSE_SOL(tPage, tIndex);
		return 1;
	case 1103:
	case 1455:
		SUSE_PC(tPage, tIndex, 644);
		return 1;
	case 8103:
		SUSE_PC(tPage, tIndex, 2984);
		return 1;
	case 1119:
	case 1456:
		SUSE_SOB(tPage, tIndex);
		return 1;
	case 1459:
	LABEL_1211:
		if (mMYINFO->mUseAvatar.aLevel1 < 145)
			goto LABEL_1846;
		if (mMYINFO->mUseAvatar.aLevel2 >= 1)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 885, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(886);
		}
		return 1;
	case 1477:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1548, aEmptyChar);
		return 1;
	case 1489:
		if (mMYINFO->mUseAvatar.aLevel1 >= 113 && mMYINFO->mUseAvatar.aLevel1 <= 145 && mMYINFO->mUseAvatar.aLevel2 <= 0)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1567, aEmptyChar);
		}
		else
		{
		LABEL_1206:
			mBASICUI->Insert1(672);
		}
		return 1;
	case 1490:
		if (mMYINFO->mUseAvatar.aLevel2 < 1)
			goto LABEL_1846;
		if (mMYINFO->mUseAvatar.aLevel2 == 12 && mLEVEL->ReturnHighExpValue(mMYINFO->mUseAvatar.aLevel2) == mMYINFO->mUseAvatar.aExp2)
		{
		LABEL_MSG_1576:
			mBASICUI->Insert1(1576);
		}
		else
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1568, aEmptyChar);
		}
		return 1;
	case 1491:
		v856 = mITEM->Search(mMYINFO->mUseAvatar.aEquip[EPET][0]);
		if (!v856)
			goto LABEL_1874;
		//if ( v856->iSort == 28 || v856->iSort == 31 || v856->iSort == 32 /*KR Guardian*/ || v856->iSort == 33 )
		if (v856->iSort != IPET)
			goto LABEL_1878;
		if (mMYINFO->mUseAvatar.aEquip[EPET][1] < 1)
			goto LABEL_1880;
		vReturnValue = 0;
		if (mPET->CheckPetGrowItem(mMYINFO->mUseAvatar.aEquip[EPET][0], mMYINFO->mUseAvatar.aEquip[EPET][2], 3.0f, &vReturnValue))
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1569, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1578);
		}
		return 1;
	case 1492:
		v856 = mITEM->Search(mMYINFO->mUseAvatar.aEquip[EPET][0]);
		if (!v856)
			goto LABEL_1874;
		//if ( v856->iSort == 28 || v856->iSort == 31 || v856->iSort == 32 /*KR Guardian*/ || v856->iSort == 33 )
		if (v856->iSort != IPET)
			goto LABEL_1878;
		if (mMYINFO->mUseAvatar.aEquip[EPET][1] < 1)
			goto LABEL_1880;
		vReturnValue = 0;
		if (mPET->CheckPetGrowItem(mMYINFO->mUseAvatar.aEquip[EPET][0], mMYINFO->mUseAvatar.aEquip[EPET][2], 1.0f, &vReturnValue))
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1570, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1577);
		}
		return 1;
	case 1200:
	case 1494:
		SUSE_TITLE_REMOVE(tPage, tIndex, a1);
		return 1;
	case 1499:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1656, aEmptyChar);
		return 1;
	case 1801:
	case 1802:
	case 1803:
	LABEL_1813:
		if (a1->iIndex % 3 != (mMYINFO->mUseAvatar.aPreviousTribe + 1) % 3)
		{
			mBASICUI->Insert1(1521);
			return 1;
		}
		if (a1->iCheckDateItem)
		{
			for (k = 0; k < MAX_AVATAR_COSTUME_NUM && a1->iIndex != mMYINFO->mUseAvatar.aCostume[k] && mMYINFO->mUseAvatar.aCostume[k]; ++k)
				;
			if (k == MAX_AVATAR_COSTUME_NUM)
			{
				mBASICUI->Insert1(1516);
				return 1;
			}
		}
		else
		{
			if (a1->iIndex == 376 || a1->iIndex == 377 || a1->iIndex == 378)
			{
				tResult = -1;
				mPLAY->CheckFourGuildName(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aGuildName, &tResult);
				if (tResult)
				{
					mBASICUI->Insert1(2038);
					return 0;
				}
			}
			for (k = 0; k < MAX_AVATAR_COSTUME_NUM; ++k)
			{
				if (a1->iIndex == mMYINFO->mUseAvatar.aCostume[k])
				{
					mBASICUI->Insert1(1514);
					return 1;
				}
				if (!mMYINFO->mUseAvatar.aCostume[k])
					break;
			}
			if (k == MAX_AVATAR_COSTUME_NUM)
			{
				mBASICUI->Insert1(1516);
				return 1;
			}
		}
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1522, aEmptyChar);
		return 1;
	case 1833:
	case 1834:
		if (mMYINFO->mUseAvatar.aRebirthNum >= 12)
		{
			sprintf(tString, mMESSAGE->Return(2998), a1->iName);
			GSOUND::Play(&mGDATA->mSOUND_05[2], 0, 100, 0);
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, tString, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(2323);
		}
		return 1;
	case 1891:
	case 1892:
	case 1893:
		goto LABEL_1813;
	case 1938:
		goto LABEL_2373;
	case 1939:
		goto LABEL_2388;

	case 1102: //Hermits vault[30d]
	case 1129: //Hermits vault[30d] can not use
	case 1141: //Hermits vault[60d]
	case  807: //Hermits Vault[7d]
	case 2019: //Hermits Vault [30d]
	case 1356: //Hermits Vault [180d]
		SUSE_HV(tPage, tIndex, a1);
		return 1;

	case 1201: //Auto Buff scroll [7d]
	case 1215: //Auto Buff scroll [30d]
	case 1216: //Auto Buff scroll [1d]
	case 2021: //Auto Buff scroll [7d]
		SAB_DAY(tPage, tIndex);
		return 1;

	case 1143://Stats Reset (Selected)
	case 2022://Stats Reset Scroll(R)
		if (mMYINFO->mUseAvatar.aLevel1 < 145)
		{
		LABEL_1846:
			mBASICUI->Insert1(886);
		}
		else
		{
			if (mMYINFO->mUseAvatar.aLevel2 >= 1)
			{
				GSOUND::PlayClick();
				mMYINFO->mUseInventoryPage = tPage;
				mMYINFO->mUseInventoryIndex = tIndex;
				uType = 4;
				mSelectStatusType = 0;
			}
			else
			{
				mBASICUI->Insert1(886);
			}
		}
		return 1;



	case 588:
	case 589:
	case 605:
	case 606:
	case 607:
	case 608:
	case 609:
	case 613:
	case 620:
	case 621:
	case 622:
	case 623:
	case 624:
	case 625:
	case 626:
	case 627:
	case 628:
	case 629:
	case 635:
	case 720:
	case 642:
	case 664:
	case 691:
	case 692:
	case 693:
	case 694:
	case 701:
	case 702:
	case 703:
	case 704:
	case 705:
	case 706:
	case 2025:
	case 2137:
	case 2138:
	case 2142:
	case 2143:
	case 2149:
	case 2170:
	case 2171:
	case 2194:
	case 2249:
	case 2250:
	case 2251:
	case 2252:
	case 2255:
	case 2263:
	case 2264:
	case 2292:
	case 2294:
	case 2295:
	case 2306:
	case 2310:
	case 2311:
	case 2323:
	case 2336:
	case 2339:
	case 2344:
	case 2345:
	case 2377:
	case 2378:
	case 2382:
	case 2139:
	case 2159:
	case 2169:
	case 2265:

	case 1837:
	case 1850:
	case 1873:
	case 1885:
	case 1894:
	case 1897:
	case 1898:
	case 1942:
	case 2018:
	case 2068:
	case 2069:
	case 2070:
	case 2071:
	case 2072:
	case 2073:
	case 2074:
	case 2076:
	case 800:
	case 670:
	case 671:
	case 672:
	case 809:
	case 810:
	case 811:
	case 812:
	case 813:
	case 828:
	case 829:
	case 835:
	case 836:
	case 837:
	case 838:
	case 839:
	case 840:
	case 841:
	case 842:
	case 843:
	case 844:
	case 845:
	case 846:
	case 847:
	case 848:
	case 849:
	case 850:
	case 851:
	case 852:
	case 853:
	case 854:
	case 855:
	case 856:
	case 857:
	case 858:
	case 859:
	case 860:
	case 861:
	case 862:
	case 863:
	case 864:
	case 869:
	case 883:

	case 885:
	case 887:
	case 889:
	case 890:
	case 989:
	case 998:
	case 999:

	case 1069:
	case 1070:
	case 1071:

	case 2389:
	case 2396:
	case 2399:
	case 2408:
	case 2409:
	case 2446:
	case 2448:
	case 2454:
	case 2456:
	case 2457:
	case 2458:
	case 2460:
	case 2461:
	case 2463:
	case 2464:
	case 2465:
	case 2466:
	case 2467:
	case 2474:
	case 2480:
	case 2481:
	case 7010:
	case 7017:
	case 7018:
	case 7019:
	case 7020:
	case 7021:
	case 7022:
	case 7023:
	case 7024:
	case 7025:
	case 7026:
	case 7027:
	case 17008:
	case 17009:
	case 17010:
	case 17011:
	case 17012:
	case 17020:
	case 17021:
	case 17022:
	case 17023:
	case 17024:
	case 17025:
	case 17062:
	case 17067:
	case 17068:
	case 17069:
	case 17070:
	case 17071:
	case 17072:
	case 17073:
	case 17074:
	case 17075:
	case 17076:
	case 17077:
	case 17081:
	case 17082:
	case 17083:
	case 17084:
	case 17085:
	case 17094:
	case 17095:
	case 17096:
	case 17097:
	case 17098:
	case 17099:
	case 17100:
	case 17101:
	case 17105:
	case 17109:
	case 17112:
	case 17113:
	case 17114:
	case 17115:
	case 17117:
	case 17118:
	case 17119:
	case 17120:
	case 17121:
	case 17122:
	case 17123:
	case 17124:
	case 17125:
	case 17126:
	case 17127:
	case 17034:
	case 17037:
	case 17054:
	case 1146:
	case 1149:
	case 1153:
	case 1221:
	case 1222:
	case 1227:
	case 1228:
	case 1229:
	case 1230:
	case 1231:
	case 1232:
	case 1233:
	case 1236:
	case 1237:
	case 1240:

	case 7105:
	case 7106:
	case 8107:
	case 8108:

	LABEL_MSG_2998:
		SUSE_2998(tPage, tIndex, a1);
		return 1;

	case 2141:
		if (mMYINFO->mUseAvatar.aAutoTime <= 0)
		{
			if (mMAIN->mWorldIndex == 2)
			{
				sprintf(tString, mMESSAGE->Return(2998), a1->iName);
				GSOUND::Play(&mGDATA->mSOUND_05[2], 0, 100, 0);
				mMYINFO->mUseInventoryPage = tPage;
				mMYINFO->mUseInventoryIndex = tIndex;
				mCBOXUI->Set(7, tString, aEmptyChar);
			}
			else
			{
				mBASICUI->Insert1(110);
			}
		}
		else
		{
			mBASICUI->Insert1(1876);
		}
		return 1;
	case 2146:
	case 2147:
	case 2148:
		goto LABEL_1813;
	case 76524:
	case 76525:
	case 76526:
		if (a1->iIndex % 3 != (mMYINFO->mUseAvatar.aPreviousTribe) % 3)
		{
			mBASICUI->Insert1(1521);
			return 1;
		}
		if (a1->iCheckDateItem)
		{
			for (k = 0; k < MAX_AVATAR_COSTUME_NUM && a1->iIndex != mMYINFO->mUseAvatar.aCostume[k] && mMYINFO->mUseAvatar.aCostume[k]; ++k)
				;
			if (k == MAX_AVATAR_COSTUME_NUM)
			{
				mBASICUI->Insert1(1516);
				return 1;
			}
		}
		else
		{
			if (a1->iIndex == 376 || a1->iIndex == 377 || a1->iIndex == 378)
			{
				tResult = -1;
				mPLAY->CheckFourGuildName(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aGuildName, &tResult);
				if (tResult)
				{
					mBASICUI->Insert1(2038);
					return 0;
				}
			}
			for (k = 0; k < MAX_AVATAR_COSTUME_NUM; ++k)
			{
				if (a1->iIndex == mMYINFO->mUseAvatar.aCostume[k])
				{
					mBASICUI->Insert1(1514);
					return 1;
				}
				if (!mMYINFO->mUseAvatar.aCostume[k])
					break;
			}
			if (k == MAX_AVATAR_COSTUME_NUM)
			{
				mBASICUI->Insert1(1516);
				return 1;
			}
		}
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1522, aEmptyChar);
		return 1;
	case 2193:
	LABEL_2272:
		if (mMYINFO->mUseAvatar.aHalo < 96)
		{
			sprintf(tString, mMESSAGE->Return(2998), a1->iName);
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, tString, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1140);
		}
		return 1;
	case 2258:
	case 2259:
	case 2260:
		if (mUTIL->CheckOverMaximum(mMYINFO->mUseAvatar.aMoney, 800000))
		{
			mBASICUI->Insert1(2526);
		}
		else
		{
			sprintf(tString, mMESSAGE->Return(2998), a1->iName);
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, tString, aEmptyChar);
		}
		return 1;
	case 2298:
		for (k = 0; k < 10 && (mMYINFO->mUseAvatar.aAnimal[k] < 2266 || mMYINFO->mUseAvatar.aAnimal[k] > 2275); ++k)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; ++k)
			;
		if (k == 10)
		{
			mBASICUI->Insert1(914);
		}
		else
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, mMESSAGE->Return(2530), mMESSAGE->Return(2529));
		}
		return 1;
	case 2299:
		for (k = 0; k < 10 && (mMYINFO->mUseAvatar.aAnimal[k] < 2276 || mMYINFO->mUseAvatar.aAnimal[k] > 2285); ++k)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; ++k)
			;
		if (k == 10)
		{
			mBASICUI->Insert1(914);
		}
		else
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, mMESSAGE->Return(2531), mMESSAGE->Return(2529));
		}
		return 1;
	case 2315:
	case 2384:
		if (mMYINFO->mUseAvatar.aAnimalIndex >= 10)
		{
			if (mUTIL->ReturnAnimalSort(mMYINFO->mUseAvatar.aAnimal[mMYINFO->mUseAvatar.aAnimalIndex % 10]) == 30)
			{
				GSOUND::PlayClick();
				mMYINFO->mUseInventoryPage = tPage;
				mMYINFO->mUseInventoryIndex = tIndex;
				sprintf(tString, mMESSAGE->Return(2998), a1->iName);
				mCBOXUI->Set(7, tString, aEmptyChar);
			}
			else
			{
				mBASICUI->Insert1(2548);
			}
		}
		else
		{
			mBASICUI->Insert1(926);
		}
		return 1;
	case 2327:
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k] != 2316; ++k)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; ++k)
			;
		if (k == 10)
		{
			mBASICUI->Insert1(914);
		}
		else
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, mMESSAGE->Return(2549), mMESSAGE->Return(2529));
		}
		return 1;
	case 2328:
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k] != 2317; ++k)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; ++k)
			;
		if (k == 10)
		{
			mBASICUI->Insert1(914);
		}
		else
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, mMESSAGE->Return(2550), mMESSAGE->Return(2529));
		}
		return 1;
	case 2334:
		goto LABEL_1789;
	case 2337:
		//if (mMYINFO->mUseAvatar.aLevel2 >= 12)
		//{
		//    GSOUND::Play(&mGDATA->mSOUND_05[2], 0, 100, 0);
		//    mMYINFO->mUseInventoryPage = tPage;
		//    mMYINFO->mUseInventoryIndex = tIndex;
		//    sprintf(tString, mMESSAGE->Return(2998), a1->iName);
		//    mCBOXUI->Set(7, tString, aEmptyChar);
		//}
		//else
		//{
		//    mBASICUI->Insert1(1213);
		//}
		//return 1;
		goto LABEL_MSG_2998;

	case 2343:
		goto LABEL_2413;

	case 552:
	case 2391:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1945, aEmptyChar);
		return 1;
	case 2393:
	LABEL_1789:
		if (mMYINFO->mUseAvatar.aRebirthNum >= 12)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 2556, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(2323);
		}
		return 1;
	case 2398:
	LABEL_2413:
		if (mMYINFO->mUseAvatar.aRebirthNum >= 12)
		{
			sprintf(tString, mMESSAGE->Return(2998), a1->iName);
			GSOUND::Play(&mGDATA->mSOUND_05[2], 0, 100, 0);
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, tString, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(2323);
		}
		return 1;
	case 2443:
		for (k = 0; k < 10 && (mMYINFO->mUseAvatar.aAnimal[k] < 2422 || mMYINFO->mUseAvatar.aAnimal[k] > 2431); ++k)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; ++k)
			;
		if (k == 10)
		{
			mBASICUI->Insert1(914);
		}
		else
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, mMESSAGE->Return(2639), mMESSAGE->Return(2529));
		}
		return 1;
	case 2444:
		for (k = 0; k < MAX_AVATAR_ANIMAL_NUM && (mMYINFO->mUseAvatar.aAnimal[k] < 2432 || mMYINFO->mUseAvatar.aAnimal[k] > 2441); ++k)
			;
		if (k < MAX_AVATAR_ANIMAL_NUM)
			goto LABEL_2394;
		for (k = 0; k < MAX_AVATAR_ANIMAL_NUM && mMYINFO->mUseAvatar.aAnimal[k]; ++k)
			;
		if (k == MAX_AVATAR_ANIMAL_NUM)
		{
			mBASICUI->Insert1(914);
		}
		else
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, mMESSAGE->Return(2640), mMESSAGE->Return(2529));
		}
		return 1;
	case 2462:
	LABEL_2063:
		if (mMYINFO->mUseAvatar.aLevel2 >= 12)
		{
			if (mMYINFO->mUseAvatar.aRebirthNum < MAX_REBIRTH_LIMIT)
			{
				if (mMYINFO->mUseAvatar.aExp2 < mLEVEL->ReturnHighExpValue(mMYINFO->mUseAvatar.aLevel2))
				{
					mBASICUI->Insert1(1236);
					return 1;
				}
				sprintf(tString, mMESSAGE->Return(2998), a1->iName);
				GSOUND::PlayClick();
				mMYINFO->mUseInventoryPage = tPage;
				mMYINFO->mUseInventoryIndex = tIndex;
				mCBOXUI->Set(7, tString, aEmptyChar);
			}
			else
			{
				mBASICUI->Insert1(1238);
			}
		}
		else
		{
			mBASICUI->Insert1(1235);
		}
		return 1;
	case 2486:
	LABEL_2373:
		for (k = 0; k < 10 && (mMYINFO->mUseAvatar.aAnimal[k] < 1917 || mMYINFO->mUseAvatar.aAnimal[k] > 1926); ++k)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; ++k)
			;
		if (k == 10)
		{
			mBASICUI->Insert1(914);
		}
		else
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, mMESSAGE->Return(2729), mMESSAGE->Return(2529));
		}
		return 1;
	case 2487:
	LABEL_2388:
		for (k = 0; k < 10 && (mMYINFO->mUseAvatar.aAnimal[k] < 1927 || mMYINFO->mUseAvatar.aAnimal[k] > 1936); ++k)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; ++k)
			;
		if (k == 10)
		{
			mBASICUI->Insert1(914);
		}
		else
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, mMESSAGE->Return(2730), mMESSAGE->Return(2529));
		}
		return 1;
	case 7001:
	LABEL_1795:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1423, aEmptyChar);
		return 1;
	case 1108:
	case 7002:
		SUSE_PROTECT_DIE(tPage, tIndex);
		return 1;
	case 7003:
	case 7004:
	case 7005:
		goto LABEL_1813;
	case 7006:
	LABEL_1685:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 969, aEmptyChar);
		return 1;
	case 1145:
#ifdef ONLINE_FOR_DS
	case 99403:
#endif
	case 1453:
	case 7009:
		SUSE_ANIMAL_TIME(tPage, tIndex);
		return 1;

	case ANIMAL_NUM_TIGER1:
	case 7011:
		SUSE_TIGER1(tPage, tIndex);
		return 1;
	case 7012:
	LABEL_1793:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1428, aEmptyChar);
		return 1;
	case 7013:
	LABEL_1684:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 967, aEmptyChar);
		return 1;

	case 17013:
	LABEL_1938:
		if (mMYINFO->mUseAvatar.aZone050Time2 + 180 <= 1576800)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1952, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1959);
		}
		return 1;
	case 17014:
	LABEL_1942:
		if (mMYINFO->mUseAvatar.aZone050Time2 + 360 <= 1576800)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1954, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1959);
		}
		return 1;
	case 17026:
	LABEL_2069:
		if (mMYINFO->mUseAvatar.aEatLifePotion <= 190)
		{
			sprintf(tString, mMESSAGE->Return(2998), a1->iName);
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, tString, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(604);
		}
		return 1;
	case 17027:
	LABEL_2073:
		if (mMYINFO->mUseAvatar.aEatManaPotion <= 190)
		{
			sprintf(tString, mMESSAGE->Return(2998), a1->iName);
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, tString, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(605);
		}
		return 1;
	case 17028:
	LABEL_2077:
		if (mMYINFO->mUseAvatar.aEatStrPotion <= 190)
		{
			sprintf(tString, mMESSAGE->Return(2998), a1->iName);
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, tString, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(873);
		}
		return 1;
	case 17029:
	LABEL_2081:
		if (mMYINFO->mUseAvatar.aEatDexPotion <= 190)
		{
			sprintf(tString, mMESSAGE->Return(2998), a1->iName);
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, tString, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(874);
		}
		return 1;
	case 17030:
		if (mMYINFO->mUseAvatar.aLevel1 < 112)
		{
			sprintf(tString, mMESSAGE->Return(2998), a1->iName);
			GSOUND::Play(&mGDATA->mSOUND_05[2], 0, 100, 0);
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, tString, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(2308);
		}
		return 1;
	case 17031:
		if (mMYINFO->mUseAvatar.aLevel1 >= 112 && mMYINFO->mUseAvatar.aLevel1 < 145)
			goto LABEL_MSG_2998;
		goto LABEL_2213;
	case 17032:
		if (mMYINFO->mUseAvatar.aLevel1 >= 145 && mMYINFO->mUseAvatar.aLevel2 < 12)
			goto LABEL_MSG_2998;
	LABEL_2213:
		mBASICUI->Insert1(2308);
		return 1;
	case 17033:
	LABEL_1706:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1183, aEmptyChar);
		return 1;

	case 17035:
	LABEL_1800:
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 1436, aEmptyChar);
		return 1;
	case 17036:
	LABEL_1711:
		if (mMYINFO->mUseAvatar.aLevel1 >= 113)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1286, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(1196);
		}
		return 1;
	case 17038:
	LABEL_1118:
		if (mMYINFO->mUseAvatar.aEatLifePotion < 200)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 602, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(604);
		}
		return 1;
	case 17039:
	LABEL_1122:
		if (mMYINFO->mUseAvatar.aEatManaPotion < 200)
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 603, aEmptyChar);
		}
		else
		{
			mBASICUI->Insert1(605);;
		}
		return 1;
	case 17042:
	case 17043:
		v856 = mITEM->Search(mMYINFO->mUseAvatar.aEquip[EPET][0]);
		if (v856)
		{
			//if ( v856->iSort == 28 || v856->iSort == 31 || v856->iSort == 32 /*KR Guardian*/ || v856->iSort == 33 )
			if (v856->iSort != IPET)
			{
			LABEL_1878:
				mBASICUI->Insert1(2504);
			}
			else if (mMYINFO->mUseAvatar.aEquip[EPET][1] >= 1)
			{
				vReturnValue = 0;
				if (mPET->CheckPetGrowItem(mMYINFO->mUseAvatar.aEquip[8][0], mMYINFO->mUseAvatar.aEquip[8][2], 1.0f, &vReturnValue))
				{
					GSOUND::PlayClick();
					mMYINFO->mUseInventoryPage = tPage;
					mMYINFO->mUseInventoryIndex = tIndex;
					sprintf(tString, mMESSAGE->Return(2998), a1->iName);
					mCBOXUI->Set(7, tString, aEmptyChar);
				}
				else
				{
					mBASICUI->Insert1(2747);
				}
			}
			else
			{
			LABEL_1880:
				mBASICUI->Insert1(1579);
			}
		}
		else
		{
		LABEL_1874:
			mBASICUI->Insert1(1575);
		}
		return 1;

	case 559:
	case ANIMAL_NUM_TIGER2:
	case 17044:
		SUSE_TIGER2(tPage, tIndex);
		return 1;
	case 17045:
	LABEL_1428:
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k] != 1305 && mMYINFO->mUseAvatar.aAnimal[k] != 17045; ++k)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; ++k)
			;
		if (k == 10)
		{
			mBASICUI->Insert1(914);
		}
		else
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1230, aEmptyChar);
		}
		return 1;
	case 17046:
	LABEL_1443:
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k] != 1306 && mMYINFO->mUseAvatar.aAnimal[k] != 17046; ++k)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; ++k)
			;
		if (k == 10)
		{
			mBASICUI->Insert1(914);
		}
		else
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1231, aEmptyChar);
		}
		return 1;
	case 17047:
	LABEL_1514:
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k] != 1314 && mMYINFO->mUseAvatar.aAnimal[k] != 17047; ++k)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; ++k)
			;
		if (k == 10)
		{
			mBASICUI->Insert1(914);
		}
		else
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, 1362, aEmptyChar);
		}
		return 1;
	case 17048:
	case 17049:
	case 17058:
	LABEL_1558:
		for (k = 0; k < 10 && (a1->iIndex != 1319 || mMYINFO->mUseAvatar.aAnimal[k] != 818) && (a1->iIndex != 1322 || mMYINFO->mUseAvatar.aAnimal[k] != 821) && (a1->iIndex != 17058 || mMYINFO->mUseAvatar.aAnimal[k] != 821) && (a1->iIndex != 1318 || mMYINFO->mUseAvatar.aAnimal[k] != 17048) && (a1->iIndex != 1321 || mMYINFO->mUseAvatar.aAnimal[k] != 17049) && (a1->iIndex != 1322 || mMYINFO->mUseAvatar.aAnimal[k] != 17058) && (a1->iIndex != 17048 || mMYINFO->mUseAvatar.aAnimal[k] != 1318) && (a1->iIndex != 17049 || mMYINFO->mUseAvatar.aAnimal[k] != 1321) && (a1->iIndex != 17058 || mMYINFO->mUseAvatar.aAnimal[k] != 1322) && mMYINFO->mUseAvatar.aAnimal[k] != a1->iIndex; ++k)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; ++k)
			;
		if (k == 10)
			goto LABEL_2249;
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		switch (a1->iIndex)
		{
		case 1317:
			mCBOXUI->Set(7, 1555, aEmptyChar);
			break;
		case 1318:
		case 17048:
			mCBOXUI->Set(7, 1556, aEmptyChar);
			break;
		case 1319:
			mCBOXUI->Set(7, 1557, aEmptyChar);
			break;
		case 1320:
			mCBOXUI->Set(7, 1558, aEmptyChar);
			break;
		case 1321:
		case 17049:
			mCBOXUI->Set(7, 1559, aEmptyChar);
			break;
		case 1322:
		case 17058:
			mCBOXUI->Set(7, 1560, aEmptyChar);
			break;
		}
		return 1;
	case 17050:
	case 17051:
	LABEL_1602:
		for (k = 0; k < 10 && (a1->iIndex != 1325 || mMYINFO->mUseAvatar.aAnimal[k] != 815) && (a1->iIndex != 1328 || mMYINFO->mUseAvatar.aAnimal[k] != 816) && mMYINFO->mUseAvatar.aAnimal[k] != a1->iIndex && (a1->iIndex != 1324 || mMYINFO->mUseAvatar.aAnimal[k] != 17050) && (a1->iIndex != 1327 || mMYINFO->mUseAvatar.aAnimal[k] != 17051) && (a1->iIndex != 17050 || mMYINFO->mUseAvatar.aAnimal[k] != 1324) && (a1->iIndex != 17051 || mMYINFO->mUseAvatar.aAnimal[k] != 1327); ++k)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; ++k)
			;
		if (k == 10)
		{
			mBASICUI->Insert1(914);
		}
		else
		{
			GSOUND::PlayClick();
			mMYINFO->mUseInventoryPage = tPage;
			mMYINFO->mUseInventoryIndex = tIndex;
			mCBOXUI->Set(7, (a1->iIndex % 1323 + 1727), aEmptyChar);
		}
		return 1;
	case 17059:
	case 17060:
	case 17061:
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k] != a1->iIndex && (a1->iIndex != 17059 || mMYINFO->mUseAvatar.aAnimal[k] != 1329) && (a1->iIndex != 17060 || mMYINFO->mUseAvatar.aAnimal[k] != 1330) && (a1->iIndex != 17061 || mMYINFO->mUseAvatar.aAnimal[k] != 1331); ++k)
			;
		if (k < 10)
			goto LABEL_2394;
		for (k = 0; k < 10 && mMYINFO->mUseAvatar.aAnimal[k]; ++k)
			;
		if (k == 10)
			goto LABEL_2249;
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, 2333 + (a1->iIndex - 17059), aEmptyChar);
		return 1;
	case 17701:
	case 17702:
	case 17703:
		goto LABEL_1813;
#ifdef WUSE_BEGINNER_PACK
	case 99698:
	case 99699:
	case 99700:
	case 99701:
	case 99702:
	case 76541:
	{
		int reqLevel = 0;
		if (a1->iIndex == 99700)
			reqLevel = 45;
		else if (a1->iIndex == 99701)
			reqLevel = 65;
		else if (a1->iIndex == 99702)
			reqLevel = 85;
		else if (a1->iIndex == 847)
			reqLevel = LV_M2;
		else if (a1->iIndex == 99699)
			reqLevel = LV_M26;
		else if (a1->iIndex == 99698)
			reqLevel = LV_M32;
		if (mMYINFO->mUseAvatar.aLevel1 < reqLevel)
		{
			mBASICUI->Insert1(227);
			return 1;
		}
	}
	goto LABEL_MSG_2998;
#endif


	case 8000://Sunglass Random Box
	case 8001://Premium Service(1d)
	case 8002://Premium Service(3d)
	case 8003://Premium Service(7d)
	case 8004://GXCW Costume Box
	case 8005://Wing Lucky Box
	case 8104:
		goto LABEL_MSG_2998;

	case 8100:
		if (mMYINFO->mUseAvatar.aLevel1 < LV_M1)
		{
			mBASICUI->Insert1(524);
			return 1;
		}
		if (mMYINFO->mUseAvatar.aTribe == 3)
		{
			mBASICUI->Insert1("[SYSTEM] Nangins can not use it.");
			return 1;
		}
		if (mPLAY->ReturnTribeRole(mMYINFO->mUseAvatar.aName, mMYINFO->mUseAvatar.aTribe))
		{
			mBASICUI->Insert1(265);
			return 1;
		}
		if (mPLAY->mWorldInfo.mTribeVoteState[mMYINFO->mUseAvatar.aTribe])
		{
			for (i = 0; i < MAX_TRIBE_VOTE_AVATAR_NUM; i++)
				if (IsMatchString(mPLAY->mTribeInfo.mTribeVoteName[mMYINFO->mUseAvatar.aTribe][i], mMYINFO->mUseAvatar.aName))
					break;
			if (i < MAX_TRIBE_VOTE_AVATAR_NUM)
			{
				mBASICUI->Insert1(844);
				return 1;
			}
		}
		if (!IsEmptyString(mMYINFO->mUseAvatar.aGuildName))
		{
			mBASICUI->Insert1(266);
			return 1;
		}
		if (!IsEmptyString(mMYINFO->mUseAvatar.aTeacher))
		{
			mBASICUI->Insert1(267);
			return 1;
		}
		if (!IsEmptyString(mMYINFO->mUseAvatar.aStudent))
		{
			mBASICUI->Insert1(268);
			return 1;
		}
		for (j = 0; j < MAX_FRIEND_NUM; j++)
			if (!IsEmptyString(mMYINFO->mUseAvatar.aFriend[j]))
				break;
		if (j < MAX_FRIEND_NUM)
		{
			mBASICUI->Insert1(269);
			return 1;
		}

		goto LABEL_MSG_2998;

#ifdef GIFT_EVENT
	case 8301:
		SUSE_TIGER1(tPage, tIndex);
		return 1;
	case 8304:
		SUSE_TIGER2(tPage, tIndex);
		return 1;

	case 8401:
		SUSE_SOL(tPage, tIndex);
		return 1;
	case 8402:
		SUSE_SOB(tPage, tIndex);
		return 1;
	case 8403:
		SAHS_5H(tPage, tIndex);
		return 1;
	case 8404:
		SAHS_DAY(tPage, tIndex);
		return 1;
	case 8405:
	case 8406:
		SAB_DAY(tPage, tIndex);
		return 1;
	case 8407:
		SUSE_HV(tPage, tIndex, a1);
		return 1;
	case 8408:
		SUSE_SV(tPage, tIndex, a1);
		return 1;
	case 8409:
	case 8410:
		SUSE_SOS_HOUR(tPage, tIndex);
		return 1;
	case 8411:
		SUSE_ANIMAL_TIME(tPage, tIndex);
		return 1;
	case 8412:
	case 8413:
	case 8414:
	case 8416:
		goto LABEL_MSG_2998;
	case 8415:
		SUSE_GUILD_SCROLL(tPage, tIndex);
		return 1;
	case 8417:
		SUSE_STAT_CLEAN_L(tPage, tIndex);
		return 1;
	case 8418:
		SUSE_PC(tPage, tIndex, 644);
		return 1;
	case 8419:
		SUSE_TITLE_REMOVE(tPage, tIndex, a1);
		return 1;
	case 8420:
	case 8421:
	case 8422:
	case 8423:
	case 8426:
	case 8427:
	case 8428:
	case 8429:
	case 8430:
	case 8431:
	case 8432:
	case 8433:
	case 8434:
	case 8435:
	case 8436:
	case 8437:
	case 8438:
	case 8439:
		goto LABEL_MSG_2998;
#endif
		/*Stellar Core*/
	case 76527:
	case 76528:
	case 76529:
	case 76530:
	case 76531:
	case 76532:
	case 76533:
	case 76534:
	case 76535:
	case 76536:
	case 76537:
	case 76538:
	case 76539:
	case 76540:
		//
	case 93500:
	case 93501:
	case 93502:
	case 93503:
	case 93504:
	case 93505:
	case 93506:
	case 93507:
	case 93508:
	case 93509:
	case 93510:
	case 93511:
	case 93512:
	case 93513:
		for (k = 0; k < MAX_AVATAR_STELLAR_NUM; ++k)
		{
			if (a1->iIndex == mMYINFO->mUseAvatar.aStellarCore[k])
			{
				mBASICUI->Insert1("The Core is already registered");
				return 1;
			}
			if (!mMYINFO->mUseAvatar.aStellarCore[k])
				break;
		}
		if (k == MAX_AVATAR_STELLAR_NUM)
		{
			mBASICUI->Insert1("Cannot Register Core anymore");
			return 1;
		}
		GSOUND::PlayClick();
		mMYINFO->mUseInventoryPage = tPage;
		mMYINFO->mUseInventoryIndex = tIndex;
		mCBOXUI->Set(7, "Register the Core ?", aEmptyChar);
		return 1;

	default:
		return 0;
	}
}
