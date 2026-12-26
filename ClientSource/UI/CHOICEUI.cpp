#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#include "function.h"
#include "WarPointSystem.h"

#pragma region CHOICEUI

BOOL CHOICEUI::Init(void)
{
	mActive = FALSE;
	m01Active = FALSE;
	return 1;
}

void CHOICEUI::Free(void)
{
}

void CHOICEUI::InitForEnterZone(void)
{
	Init();
}

void CHOICEUI::Set(int tType, int tPage, int tIndex, int iIndex, int iX, int iY, int tQuantity, int iValue, int iSerial, int tActive, int tOtherX, int tOtherY)
{
	if (mActive)
		return;

	mActive = TRUE;
	m01Active = FALSE;
	cType = tType;
	cPage = tPage;
	if (cType == 8 || cType == 9 || cType == 16 || cType == 17)
		cPage %= 100;
	cIndex = tIndex;
	cInv[0] = iIndex;
	cInv[1] = iX;
	cInv[2] = iY;
	cInv[3] = tQuantity;
	cInv[4] = iValue;
	cInv[5] = iSerial;
	cInvSock[0] = 0;
	cInvSock[1] = 0;
	cInvSock[2] = 0;
	cInvExpire = 0;
	switch (cType)
	{
	case 1:
		cInvSock[0] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0];
		cInvSock[1] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1];
		cInvSock[2] = mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2];
		if (IsRentItem(iIndex))
		{
			cInvExpire = mMYINFO->mUseAvatar.aInvenExpireDate[tPage][tIndex];
		}
		break;
	case 2:
		cInvSock[0] = mMYINFO->mUseAvatar.aEquipSocket[tIndex][0];
		cInvSock[1] = mMYINFO->mUseAvatar.aEquipSocket[tIndex][1];
		cInvSock[2] = mMYINFO->mUseAvatar.aEquipSocket[tIndex][2];
		if (IsRentItem(iIndex))
		{
			cInvExpire = mMYINFO->mUseAvatar.aEquipExpireDate[tIndex];
		}
		break;
	case 6:
		cInvSock[0] = mMYINFO->mUseAvatar.aTradeSocket[tIndex][0];
		cInvSock[1] = mMYINFO->mUseAvatar.aTradeSocket[tIndex][1];
		cInvSock[2] = mMYINFO->mUseAvatar.aTradeSocket[tIndex][2];
		if (IsRentItem(iIndex))
		{
			cInvExpire = mMYINFO->mUseAvatar.aTradeExpireDate[tIndex];
		}
		break;
	case 8:
	case 9:
		cInvSock[0] = mNPCUI->uInv[tPage / 100][6];
		cInvSock[1] = mNPCUI->uInv[tPage / 100][7];
		cInvSock[2] = mNPCUI->uInv[tPage / 100][8];
		break;
	case 12:
		cInvSock[0] = mMYINFO->mUseAvatar.aStoreSocket[tPage][tIndex][0];
		cInvSock[1] = mMYINFO->mUseAvatar.aStoreSocket[tPage][tIndex][1];
		cInvSock[2] = mMYINFO->mUseAvatar.aStoreSocket[tPage][tIndex][2];
		if (IsRentItem(iIndex))
		{
			cInvExpire = mMYINFO->mUseAvatar.aStoreExpireDate[tPage][tIndex];
		}
		break;
	case 14:
		cInvSock[0] = mMYINFO->mUseAvatar.uSaveSocket[tIndex][0];
		cInvSock[1] = mMYINFO->mUseAvatar.uSaveSocket[tIndex][1];
		cInvSock[2] = mMYINFO->mUseAvatar.uSaveSocket[tIndex][2];
		if (IsRentItem(iIndex))
		{
			cInvExpire = mMYINFO->mUseAvatar.uSaveExpireDate[tIndex];
		}
		break;
	case 16:
	case 17:
		cInvSock[0] = mNPCUI->uInv[tPage / 100][6];
		cInvSock[1] = mNPCUI->uInv[tPage / 100][7];
		cInvSock[2] = mNPCUI->uInv[tPage / 100][8];
		break;
	case 18:
	case 19:
		cInvSock[0] = mPSHOPUI->mPSHOP.mSocketInfo[tPage][tIndex][0];
		cInvSock[1] = mPSHOPUI->mPSHOP.mSocketInfo[tPage][tIndex][1];
		cInvSock[2] = mPSHOPUI->mPSHOP.mSocketInfo[tPage][tIndex][2];
		break;
	case 27:
	case 28:
		cInvSock[0] = mPSHOPUI->mPSHOP.mSocketInfo[tPage][tIndex][0];
		cInvSock[1] = mPSHOPUI->mPSHOP.mSocketInfo[tPage][tIndex][1];
		cInvSock[2] = mPSHOPUI->mPSHOP.mSocketInfo[tPage][tIndex][2];
		mPShopItemValue = mPSHOPUI->mPSHOP.mItemInfo[tPage][tIndex][4];
		break;
	case 30:
	case 31:
		cInvSock[0] = mNPCUI->uInv[tPage / 100][6];
		cInvSock[1] = mNPCUI->uInv[tPage / 100][7];
		cInvSock[2] = mNPCUI->uInv[tPage / 100][8];
		break;
	default:
		break;
	}
	if (tActive)
		mEDITBOX->Set(0);
	cActive = tActive;
	cX = tOtherX;
	cY = tOtherY;
	cTextCount = 0;
	cTextInput[cTextCount] = 0;
	mCheck1 = 0;
	InitForPick();
}

void CHOICEUI::Off()
{
	if (mActive)
	{
		mActive = FALSE;
		m01Active = FALSE;
	}
}

void CHOICEUI::OffForDeath()
{
	if (mActive && !m01Active)
	{
		InitForDown();
		Off();
	}
}

void CHOICEUI::InitForPick()
{
	int v1;

	if (mActive && !cActive)
	{
		switch (cType)
		{
		case 1:
			chInventoryRune[0] = mMYINFO->mUseAvatar.aInventory[cPage][cIndex][0];
			chInventoryRune[1] = mMYINFO->mUseAvatar.aInventory[cPage][cIndex][1];
			chInventoryRune[2] = mMYINFO->mUseAvatar.aInventory[cPage][cIndex][2];
			chInventoryRune[3] = mMYINFO->mUseAvatar.aInventory[cPage][cIndex][3];
			chInventoryRune[4] = mMYINFO->mUseAvatar.aInventory[cPage][cIndex][4];
			chInventoryRune[5] = mMYINFO->mUseAvatar.aInventory[cPage][cIndex][5];
			chInventoryRune[6] = mMYINFO->mUseAvatar.aInvenSocket[cPage][cIndex][0];
			chInventoryRune[7] = mMYINFO->mUseAvatar.aInvenSocket[cPage][cIndex][1];
			chInventoryRune[8] = mMYINFO->mUseAvatar.aInvenSocket[cPage][cIndex][2];
			chInventoryRune[9] = mMYINFO->mUseAvatar.aInvenExpireDate[cPage][cIndex];
			mMYINFO->mUseAvatar.aInventory[cPage][cIndex][3] -= cInv[3];
			if (mMYINFO->mUseAvatar.aInventory[cPage][cIndex][3] < 1)
			{
				mMYINFO->mUseAvatar.aInventory[cPage][cIndex][0] = 0;
				mMYINFO->mUseAvatar.aInventory[cPage][cIndex][1] = 0;
				mMYINFO->mUseAvatar.aInventory[cPage][cIndex][2] = 0;
				mMYINFO->mUseAvatar.aInventory[cPage][cIndex][3] = 0;
				mMYINFO->mUseAvatar.aInventory[cPage][cIndex][4] = 0;
				mMYINFO->mUseAvatar.aInventory[cPage][cIndex][5] = 0;
				mMYINFO->mUseAvatar.aInvenSocket[cPage][cIndex][0] = 0;
				mMYINFO->mUseAvatar.aInvenSocket[cPage][cIndex][1] = 0;
				mMYINFO->mUseAvatar.aInvenSocket[cPage][cIndex][2] = 0;
				mMYINFO->mUseAvatar.aInvenExpireDate[cPage][cIndex] = 0;
			}
			if (mMYINFO->mUseAvatar.aAutoState == 1)
				mCInnerAuto->bTakeItem = 0;
			break;
		case 2:
			mMYINFO->mUseAvatar.aEquip[cIndex][0] = 0;
			mMYINFO->mUseAvatar.aEquip[cIndex][1] = 0;
			mMYINFO->mUseAvatar.aEquip[cIndex][2] = 0;
			mMYINFO->mUseAvatar.aEquip[cIndex][3] = 0;
			mMYINFO->mUseAvatar.aEquipSocket[cIndex][0] = 0;
			mMYINFO->mUseAvatar.aEquipSocket[cIndex][1] = 0;
			mMYINFO->mUseAvatar.aEquipSocket[cIndex][2] = 0;
			mMYINFO->mUseAvatar.aEquipExpireDate[cIndex] = 0;
			if (mMYINFO->mUseAvatar.aAutoState == 1)
				mCInnerAuto->bTakeItem = 0;
			break;
		case 5:
			v1 = mMYINFO->mUseAvatar.aHotKey[cPage][cIndex][2];
			switch (v1)
			{
			case 1:
				mMYINFO->mUseAvatar.aHotKey[cPage][cIndex][0] = 0;
				mMYINFO->mUseAvatar.aHotKey[cPage][cIndex][1] = 0;
				mMYINFO->mUseAvatar.aHotKey[cPage][cIndex][2] = 0;
				break;
			case 2:
				mMYINFO->mUseAvatar.aHotKey[cPage][cIndex][0] = 0;
				mMYINFO->mUseAvatar.aHotKey[cPage][cIndex][1] = 0;
				mMYINFO->mUseAvatar.aHotKey[cPage][cIndex][2] = 0;
				break;
			case 3:
				mMYINFO->mUseAvatar.aHotKey[cPage][cIndex][1] -= cInv[1];
				if (mMYINFO->mUseAvatar.aHotKey[cPage][cIndex][1] < 1)
				{
					mMYINFO->mUseAvatar.aHotKey[cPage][cIndex][0] = 0;
					mMYINFO->mUseAvatar.aHotKey[cPage][cIndex][1] = 0;
					mMYINFO->mUseAvatar.aHotKey[cPage][cIndex][2] = 0;
				}
				break;
			}
			if (mMYINFO->mUseAvatar.aAutoState == 1)
				mCInnerAuto->bTakeItem = 0;
			break;
		case 6:
			mMYINFO->mUseAvatar.aTrade[cIndex][1] -= cInv[1];
			if (mMYINFO->mUseAvatar.aTrade[cIndex][1] < 1)
			{
				mMYINFO->mUseAvatar.aTrade[cIndex][0] = 0;
				mMYINFO->mUseAvatar.aTrade[cIndex][1] = 0;
				mMYINFO->mUseAvatar.aTrade[cIndex][2] = 0;
				mMYINFO->mUseAvatar.aTrade[cIndex][3] = 0;
				mMYINFO->mUseAvatar.aTradeSocket[cIndex][0] = 0;
				mMYINFO->mUseAvatar.aTradeSocket[cIndex][1] = 0;
				mMYINFO->mUseAvatar.aTradeSocket[cIndex][2] = 0;
			}
			if (mMYINFO->mUseAvatar.aAutoState == 1)
				mCInnerAuto->bTakeItem = 0;
			break;
		case 8:
			mNPCUI->nPage[0] = -1;
			break;
		case 9:
			mNPCUI->nPage[1] = -1;
			break;
		case 10:
			mMYINFO->mUseAvatar.aMoney -= cInv[0];
			if (mMYINFO->mUseAvatar.aAutoState == 1)
				mCInnerAuto->bTakeItem = 0;
			break;
		case 11:
			mMYINFO->mUseAvatar.aTradeMoney -= cInv[0];
			if (mMYINFO->mUseAvatar.aAutoState == 1)
				mCInnerAuto->bTakeItem = 0;
			break;
		case 12:
			mMYINFO->mUseAvatar.aStoreItem[cPage][cIndex][1] -= cInv[1];
			if (mMYINFO->mUseAvatar.aStoreItem[cPage][cIndex][1] < 1)
			{
				mMYINFO->mUseAvatar.aStoreItem[cPage][cIndex][0] = 0;
				mMYINFO->mUseAvatar.aStoreItem[cPage][cIndex][1] = 0;
				mMYINFO->mUseAvatar.aStoreItem[cPage][cIndex][2] = 0;
				mMYINFO->mUseAvatar.aStoreItem[cPage][cIndex][3] = 0;
				mMYINFO->mUseAvatar.aStoreSocket[cPage][cIndex][0] = 0;
				mMYINFO->mUseAvatar.aStoreSocket[cPage][cIndex][1] = 0;
				mMYINFO->mUseAvatar.aStoreSocket[cPage][cIndex][2] = 0;
				mMYINFO->mUseAvatar.aStoreExpireDate[cPage][cIndex] = 0;
			}
			break;
		case 13:
			mMYINFO->mUseAvatar.aStoreMoney -= cInv[0];
			break;
		case 14:
			mMYINFO->mUseAvatar.uSaveItem[cIndex][1] -= cInv[1];
			if (mMYINFO->mUseAvatar.uSaveItem[cIndex][1] < 1)
			{
				mMYINFO->mUseAvatar.uSaveItem[cIndex][0] = 0;
				mMYINFO->mUseAvatar.uSaveItem[cIndex][1] = 0;
				mMYINFO->mUseAvatar.uSaveItem[cIndex][2] = 0;
				mMYINFO->mUseAvatar.uSaveItem[cIndex][3] = 0;
				mMYINFO->mUseAvatar.uSaveSocket[cIndex][0] = 0;
				mMYINFO->mUseAvatar.uSaveSocket[cIndex][1] = 0;
				mMYINFO->mUseAvatar.uSaveSocket[cIndex][2] = 0;
				mMYINFO->mUseAvatar.uSaveExpireDate[cIndex] = 0;
			}
			break;
		case 15:
			mMYINFO->mUseAvatar.uSaveMoney -= cInv[0];
			break;
		case 16:
			mNPCUI->nPage[2] = -1;
			break;
		case 17:
			mNPCUI->nPage[3] = -1;
			break;
		case 18:
		case 19:
			mPSHOPUI->mPSHOP.mItemInfo[cPage][cIndex][0] = 0;
			mPSHOPUI->mPSHOP.mSocketInfo[cPage][cIndex][0] = 0;
			mPSHOPUI->mPSHOP.mSocketInfo[cPage][cIndex][1] = 0;
			mPSHOPUI->mPSHOP.mSocketInfo[cPage][cIndex][2] = 0;
			break;
		case 23:
			mMYINFO->mUseAvatar.aBigMoney -= cInv[0];
			if (mMYINFO->mUseAvatar.aAutoState == 1)
				mCInnerAuto->bTakeItem = 0;
			break;
		case 24:
			mMYINFO->mUseAvatar.aBigTradeMoney -= cInv[0];
			if (mMYINFO->mUseAvatar.aAutoState == 1)
				mCInnerAuto->bTakeItem = 0;
			break;
		case 25:
			mMYINFO->mUseAvatar.aBigStoreMoney -= cInv[0];
			break;
		case 26:
			mMYINFO->mUseAvatar.uBigSaveMoney -= cInv[0];
			break;
		case 27:
		case 28:
			mPSHOPUI->mPSHOP.mItemInfo[cPage][cIndex][0] = 0;
			mPSHOPUI->mPSHOP.mSocketInfo[cPage][cIndex][0] = 0;
			mPSHOPUI->mPSHOP.mSocketInfo[cPage][cIndex][1] = 0;
			mPSHOPUI->mPSHOP.mSocketInfo[cPage][cIndex][2] = 0;
			break;
		case 29:
			mMYINFO->mUseAvatar.aPetBag[cIndex] = 0;
			break;
		case 30:
			mNPCUI->nPage[4] = -1;
			break;
		case 31:
			mNPCUI->nPage[5] = -1;
			break;
		}
	}
}

void CHOICEUI::InitForDown()
{
	if (mActive && !cActive)
	{
		switch (cType)
		{
		case 1:
			mMYINFO->mUseAvatar.aInventory[cPage][cIndex][0] = cInv[0];
			mMYINFO->mUseAvatar.aInventory[cPage][cIndex][1] = cInv[1];
			mMYINFO->mUseAvatar.aInventory[cPage][cIndex][2] = cInv[2];
			mMYINFO->mUseAvatar.aInventory[cPage][cIndex][3] += cInv[3];
			mMYINFO->mUseAvatar.aInventory[cPage][cIndex][4] = cInv[4];
			mMYINFO->mUseAvatar.aInventory[cPage][cIndex][5] = cInv[5];
			mMYINFO->mUseAvatar.aInvenSocket[cPage][cIndex][0] = cInvSock[0];
			mMYINFO->mUseAvatar.aInvenSocket[cPage][cIndex][1] = cInvSock[1];
			mMYINFO->mUseAvatar.aInvenSocket[cPage][cIndex][2] = cInvSock[2];
			mMYINFO->mUseAvatar.aInvenExpireDate[cPage][cIndex] = cInvExpire;
			if (mMYINFO->mUseAvatar.aAutoState == 1)
				mCInnerAuto->bTakeItem = 1;
			break;
		case 2:
			mMYINFO->mUseAvatar.aEquip[cIndex][0] = cInv[0];
			mMYINFO->mUseAvatar.aEquip[cIndex][1] = cInv[1];
			mMYINFO->mUseAvatar.aEquip[cIndex][2] = cInv[2];
			mMYINFO->mUseAvatar.aEquip[cIndex][3] = cInv[3];
			mMYINFO->mUseAvatar.aEquipSocket[cIndex][0] = cInvSock[0];
			mMYINFO->mUseAvatar.aEquipSocket[cIndex][1] = cInvSock[1];
			mMYINFO->mUseAvatar.aEquipSocket[cIndex][2] = cInvSock[2];
			mMYINFO->mUseAvatar.aEquipExpireDate[cIndex] = cInvExpire;
			if (mMYINFO->mUseAvatar.aAutoState == 1)
				mCInnerAuto->bTakeItem = 1;
			break;
		case 5:
			mMYINFO->mUseAvatar.aHotKey[cPage][cIndex][0] = cInv[0];
			mMYINFO->mUseAvatar.aHotKey[cPage][cIndex][1] += cInv[1];
			mMYINFO->mUseAvatar.aHotKey[cPage][cIndex][2] = cInv[2];
			if (mMYINFO->mUseAvatar.aAutoState == 1)
				mCInnerAuto->bTakeItem = 1;
			break;
		case 6:
			mMYINFO->mUseAvatar.aTrade[cIndex][0] = cInv[0];
			mMYINFO->mUseAvatar.aTrade[cIndex][1] += cInv[1];
			mMYINFO->mUseAvatar.aTrade[cIndex][2] = cInv[2];
			mMYINFO->mUseAvatar.aTrade[cIndex][3] = cInv[3];
			mMYINFO->mUseAvatar.aTradeSocket[cIndex][0] = cInvSock[0];
			mMYINFO->mUseAvatar.aTradeSocket[cIndex][1] = cInvSock[1];
			mMYINFO->mUseAvatar.aTradeSocket[cIndex][2] = cInvSock[2];
			mMYINFO->mUseAvatar.aTradeExpireDate[cIndex] = cInvExpire;
			if (mMYINFO->mUseAvatar.aAutoState == 1)
				mCInnerAuto->bTakeItem = 1;
			break;
		case 8:
			mNPCUI->nPage[0] = cPage;
			break;
		case 9:
			mNPCUI->nPage[1] = cPage;
			break;
		case 10:
			mMYINFO->mUseAvatar.aMoney += cInv[0];
			if (mMYINFO->mUseAvatar.aAutoState == 1)
				mCInnerAuto->bTakeItem = 1;
			break;
		case 11:
			mMYINFO->mUseAvatar.aTradeMoney += cInv[0];
			if (mMYINFO->mUseAvatar.aAutoState == 1)
				mCInnerAuto->bTakeItem = 1;
			break;
		case 12:
			mMYINFO->mUseAvatar.aStoreItem[cPage][cIndex][0] = cInv[0];
			mMYINFO->mUseAvatar.aStoreItem[cPage][cIndex][1] += cInv[1];
			mMYINFO->mUseAvatar.aStoreItem[cPage][cIndex][2] = cInv[2];
			mMYINFO->mUseAvatar.aStoreItem[cPage][cIndex][3] = cInv[3];
			mMYINFO->mUseAvatar.aStoreSocket[cPage][cIndex][0] = cInvSock[0];
			mMYINFO->mUseAvatar.aStoreSocket[cPage][cIndex][1] = cInvSock[1];
			mMYINFO->mUseAvatar.aStoreSocket[cPage][cIndex][2] = cInvSock[2];
			mMYINFO->mUseAvatar.aStoreExpireDate[cPage][cIndex] = cInvExpire;
			break;
		case 13:
			mMYINFO->mUseAvatar.aStoreMoney += cInv[0];
			break;
		case 14:
			mMYINFO->mUseAvatar.uSaveItem[cIndex][0] = cInv[0];
			mMYINFO->mUseAvatar.uSaveItem[cIndex][1] += cInv[1];
			mMYINFO->mUseAvatar.uSaveItem[cIndex][2] = cInv[2];
			mMYINFO->mUseAvatar.uSaveItem[cIndex][3] = cInv[3];
			mMYINFO->mUseAvatar.uSaveSocket[cIndex][0] = cInvSock[0];
			mMYINFO->mUseAvatar.uSaveSocket[cIndex][1] = cInvSock[1];
			mMYINFO->mUseAvatar.uSaveSocket[cIndex][2] = cInvSock[2];
			mMYINFO->mUseAvatar.uSaveExpireDate[cIndex] = cInvExpire;
			break;
		case 15:
			mMYINFO->mUseAvatar.uSaveMoney += cInv[0];
			break;
		case 16:
			mNPCUI->nPage[2] = cPage;
			break;
		case 17:
			mNPCUI->nPage[3] = cPage;
			break;
		case 18:
		case 19:
			mPSHOPUI->mPSHOP.mItemInfo[cPage][cIndex][0] = cInv[0];
			mPSHOPUI->mPSHOP.mSocketInfo[cPage][cIndex][0] = cInvSock[0];
			mPSHOPUI->mPSHOP.mSocketInfo[cPage][cIndex][1] = cInvSock[1];
			mPSHOPUI->mPSHOP.mSocketInfo[cPage][cIndex][2] = cInvSock[2];
			break;
		case 23:
			mMYINFO->mUseAvatar.aBigMoney += cInv[0];
			if (mMYINFO->mUseAvatar.aAutoState == 1)
				mCInnerAuto->bTakeItem = 1;
			break;
		case 24:
			mMYINFO->mUseAvatar.aBigTradeMoney += cInv[0];
			if (mMYINFO->mUseAvatar.aAutoState == 1)
				mCInnerAuto->bTakeItem = 1;
			break;
		case 25:
			mMYINFO->mUseAvatar.aBigStoreMoney += cInv[0];
			break;
		case 26:
			mMYINFO->mUseAvatar.uBigSaveMoney += cInv[0];
			break;
		case 27:
		case 28:
			mPSHOPUI->mPSHOP.mItemInfo[cPage][cIndex][0] = cInv[0];
			mPSHOPUI->mPSHOP.mSocketInfo[cPage][cIndex][0] = cInvSock[0];
			mPSHOPUI->mPSHOP.mSocketInfo[cPage][cIndex][1] = cInvSock[1];
			mPSHOPUI->mPSHOP.mSocketInfo[cPage][cIndex][2] = cInvSock[2];
			break;
		case 29:
			mMYINFO->mUseAvatar.aPetBag[cIndex] = cInv[0];
			break;
		case 30:
			mNPCUI->nPage[4] = cPage;
			break;
		case 31:
			mNPCUI->nPage[5] = cPage;
			break;
		}
	}
}

void CHOICEUI::NetworkOK()
{
	if (mActive)
	{
		m01Active = 0;
		Off();
	}
}

void CHOICEUI::NetworkNO()
{
	if (mActive)
	{
		m01Active = 0;
		InitForDown();
		Off();
	}
}

BOOL CHOICEUI::LBUTTONDOWN(int mX, int mY)
{
	BOOL result;
	int v5;
	int v6;
	int v7;
	int v8;
	int v9;
	int v10;
	int v11;
	int v12;
	int v13;
	int v14;
	int v15;
	int v16;
	int v17;
	int v18;
	int v19;

	if (!mActive)
		return 0;
	if (mCBOXUI->mActive && mCBOXUI->mIndex == 37)
		return 0;
	if (mCBOXUI->mActive && mCBOXUI->mIndex == 38)
		return 0;
	if (!cActive)
		return 1;
	if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[28], cX + 15, cY + 40, mX, mY))
	{
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[306], cX + 57, cY + 40, mX, mY))
		{
			GSOUND::PlayClick();
			Off();
		}
		return 1;
	}
	GSOUND::PlayClick();
	switch (cType)
	{
	case 1:
		if (cTextCount >= 1)
			v5 = atoi(cTextInput);
		else
			v5 = mMYINFO->mUseAvatar.aInventory[cPage][cIndex][3];
		if (v5 > mMYINFO->mUseAvatar.aInventory[cPage][cIndex][3])
			v5 = mMYINFO->mUseAvatar.aInventory[cPage][cIndex][3];
		if (v5 >= 1)
		{
			cInv[3] = v5;
			cActive = 0;
			InitForPick();
		}
		else
		{
			Off();
		}
		result = 1;
		break;
	case 5:
		if (cTextCount >= 1)
			v6 = atoi(cTextInput);
		else
			v6 = mMYINFO->mUseAvatar.aHotKey[cPage][cIndex][1];
		if (v6 > mMYINFO->mUseAvatar.aHotKey[cPage][cIndex][1])
			v6 = mMYINFO->mUseAvatar.aHotKey[cPage][cIndex][1];
		if (v6 >= 1)
		{
			cInv[1] = v6;
			cActive = 0;
			InitForPick();
		}
		else
		{
			Off();
		}
		result = 1;
		break;
	case 6:
		if (cTextCount >= 1)
			v7 = atoi(cTextInput);
		else
			v7 = mMYINFO->mUseAvatar.aTrade[cIndex][1];
		if (v7 > mMYINFO->mUseAvatar.aTrade[cIndex][1])
			v7 = mMYINFO->mUseAvatar.aTrade[cIndex][1];
		if (v7 >= 1)
		{
			cInv[1] = v7;
			cActive = 0;
			InitForPick();
		}
		else
		{
			Off();
		}
		result = 1;
		break;
	case 7:
		if (cTextCount >= 1)
			v8 = atoi(cTextInput);
		else
			v8 = MAX_ITEM_DUPLICATION_NUM;
		if (v8 > MAX_ITEM_DUPLICATION_NUM)
			v8 = MAX_ITEM_DUPLICATION_NUM;
		if (v8 >= 1)
		{
			cInv[1] = v8;
			cActive = 0;
			InitForPick();
		}
		else
		{
			Off();
		}
		result = 1;
		break;
	case 10:
		if (cTextCount >= 1)
			v9 = atoi(cTextInput);
		else
			v9 = mMYINFO->mUseAvatar.aMoney;
		if (v9 > mMYINFO->mUseAvatar.aMoney)
			v9 = mMYINFO->mUseAvatar.aMoney;
		if (v9 >= 1)
		{
			cInv[0] = v9;
			cActive = 0;
			InitForPick();
		}
		else
		{
			Off();
		}
		result = 1;
		break;
	case 11:
		if (cTextCount >= 1)
			v10 = atoi(cTextInput);
		else
			v10 = mMYINFO->mUseAvatar.aTradeMoney;
		if (v10 > mMYINFO->mUseAvatar.aTradeMoney)
			v10 = mMYINFO->mUseAvatar.aTradeMoney;
		if (v10 >= 1)
		{
			cInv[0] = v10;
			cActive = 0;
			InitForPick();
		}
		else
		{
			Off();
		}
		result = 1;
		break;
	case 12:
		if (cTextCount >= 1)
			v11 = atoi(cTextInput);
		else
			v11 = mMYINFO->mUseAvatar.aStoreItem[cPage][cIndex][1];
		if (v11 > mMYINFO->mUseAvatar.aStoreItem[cPage][cIndex][1])
			v11 = mMYINFO->mUseAvatar.aStoreItem[cPage][cIndex][1];
		if (v11 >= 1)
		{
			cInv[1] = v11;
			cActive = 0;
			InitForPick();
		}
		else
		{
			Off();
		}
		result = 1;
		break;
	case 13:
		if (cTextCount >= 1)
			v12 = atoi(cTextInput);
		else
			v12 = mMYINFO->mUseAvatar.aStoreMoney;
		if (v12 > mMYINFO->mUseAvatar.aStoreMoney)
			v12 = mMYINFO->mUseAvatar.aStoreMoney;
		if (v12 >= 1)
		{
			cInv[0] = v12;
			cActive = 0;
			InitForPick();
		}
		else
		{
			Off();
		}
		result = 1;
		break;
	case 14:
		if (cTextCount >= 1)
			v13 = atoi(cTextInput);
		else
			v13 = mMYINFO->mUseAvatar.uSaveItem[cIndex][1];
		if (v13 > mMYINFO->mUseAvatar.uSaveItem[cIndex][1])
			v13 = mMYINFO->mUseAvatar.uSaveItem[cIndex][1];
		if (v13 >= 1)
		{
			cInv[1] = v13;
			cActive = 0;
			InitForPick();
		}
		else
		{
			Off();
		}
		result = 1;
		break;
	case 15:
		if (cTextCount >= 1)
			v14 = atoi(cTextInput);
		else
			v14 = mMYINFO->mUseAvatar.uSaveMoney;
		if (v14 > mMYINFO->mUseAvatar.uSaveMoney)
			v14 = mMYINFO->mUseAvatar.uSaveMoney;
		if (v14 >= 1)
		{
			cInv[0] = v14;
			cActive = 0;
			InitForPick();
		}
		else
		{
			Off();
		}
		result = 1;
		break;
	case 21:
		if (cTextCount >= 1)
			v15 = atoi(cTextInput);
		else
			v15 = MAX_ITEM_DUPLICATION_NUM;
		if (v15 > MAX_ITEM_DUPLICATION_NUM)
			v15 = MAX_ITEM_DUPLICATION_NUM;
		if (v15 >= 1)
		{
			cInv[1] = v15;
			cActive = 0;
			InitForPick();
		}
		else
		{
			Off();
		}
		result = 1;
		break;
	case 23:
		if (cTextCount >= 1)
			v16 = atoi(cTextInput);
		else
			v16 = mMYINFO->mUseAvatar.aBigMoney;
		if (v16 > mMYINFO->mUseAvatar.aBigMoney)
			v16 = mMYINFO->mUseAvatar.aBigMoney;
		if (v16 >= 1)
		{
			cInv[0] = v16;
			cActive = 0;
			InitForPick();
		}
		else
		{
			Off();
		}
		result = 1;
		break;
	case 24:
		if (cTextCount >= 1)
			v17 = atoi(cTextInput);
		else
			v17 = mMYINFO->mUseAvatar.aBigTradeMoney;
		if (v17 > mMYINFO->mUseAvatar.aBigTradeMoney)
			v17 = mMYINFO->mUseAvatar.aBigTradeMoney;
		if (v17 >= 1)
		{
			cInv[0] = v17;
			cActive = 0;
			InitForPick();
		}
		else
		{
			Off();
		}
		result = 1;
		break;
	case 25:
		if (cTextCount >= 1)
			v18 = atoi(cTextInput);
		else
			v18 = mMYINFO->mUseAvatar.aBigStoreMoney;
		if (v18 > mMYINFO->mUseAvatar.aBigStoreMoney)
			v18 = mMYINFO->mUseAvatar.aBigStoreMoney;
		if (v18 >= 1)
		{
			cInv[0] = v18;
			cActive = 0;
			InitForPick();
		}
		else
		{
			Off();
		}
		result = 1;
		break;
	case 26:
		if (cTextCount >= 1)
			v19 = atoi(cTextInput);
		else
			v19 = mMYINFO->mUseAvatar.uBigSaveMoney;
		if (v19 > mMYINFO->mUseAvatar.uBigSaveMoney)
			v19 = mMYINFO->mUseAvatar.uBigSaveMoney;
		if (v19 >= 1)
		{
			cInv[0] = v19;
			cActive = 0;
			InitForPick();
		}
		else
		{
			Off();
		}
		result = 1;
		break;
	default:
		Off();
		result = 1;
		break;
	}
	return result;
}

BOOL CHOICEUI::LBUTTONUP(int mX, int mY)
{
	BOOL result;
	int v188;
	int v189;
	int v190;
	int v192;
	int v194[7] = { 0 };
	int tValue[7] = { 0 };
	unsigned __int16 v196;
	unsigned __int16 ii;
	unsigned __int16 l;
	unsigned __int16 k;
	int v202;
	int v203;
	int v204;
	int v205;
	int v206;
	int v207;
	int v208;
	int v209;
	int v210;
	int v211;
	int v212;
	int v213;
	int v214;
	int v215;
	int v216;
	int v217;
	int v218;
	int j;
	int a4;
	int a5;
	int a6;
	int a7;
	int a8;
	int i;
	int v226;
	ITEM_INFO* a2;
	ITEM_INFO* runeItem;
	int tIndex;
	int tCost;
	int tCostCP;
	//float tFee = mMYINFO->mPresentZoneNumber == 291 ? 0.9f : 1.0f;
	int tX, tY;
	int tPage;
	int sX, sY;
	int jj;
	ITEM_INFO* v235;
	extern BOOL bInvIsCostume;
	extern BOOL bInvIsStellar;

	if (!mActive)
		return 0;
	if (mCBOXUI->mActive && mCBOXUI->mIndex == 37)
		return 0;
	if (mCBOXUI->mActive && mCBOXUI->mIndex == 38)
		return 0;
	if (m01Active)
		return 1;
	if (cActive)
		return 1;
	sX = 0;
	sY = 0;
	v235 = 0;
	switch (cType)
	{
	case 1:
		a2 = mITEM->Search(cInv[0]);
		if (!a2)
			goto LABEL_1248;
		mINVENUI->PutInventory1(mX, mY, cInv[0], cInv[3], &tPage, &tIndex, &tX, &tY, cIndex);
		if (cInv[0] == 92296 || cInv[0] == 92297 || cInv[0] == 92298)
		{
			int tempPage = -1;
			int tempIndex = -1;
			int tempX = -1;
			int tempY = -1;

			mINVENUI->GetInventory1(mX, mY, 0, 0, &tempPage, &tempIndex, &tempX, &tempY, -1);

			if (tempPage != -1 && tempIndex != -1 && IsValidRune(mMYINFO->mUseAvatar.aInventory[tempPage][tempIndex][0]))
			{
				runeItem = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tempPage][tempIndex][0]);
				if (!runeItem)
					goto LABEL_1248;

				if (cInv[0] == 92298)
				{
					tTempPageRune = tempPage;
					tTempIndexRune = tempIndex;
					tTempXRune = tempX;
					tTempYRune = tempY;
					cPageRune = cPage;
					cIndexRune = cIndex;

					chInvenRune[0] = cInv[0];
					chInvenRune[1] = mMYINFO->mUseAvatar.aInventory[cPage][cIndex][1];
					chInvenRune[2] = mMYINFO->mUseAvatar.aInventory[cPage][cIndex][2];
					chInvenRune[3] = mMYINFO->mUseAvatar.aInventory[cPage][cIndex][3];
					chInvenRune[4] = mMYINFO->mUseAvatar.aInventory[cPage][cIndex][4];
					chInvenRune[5] = mMYINFO->mUseAvatar.aInventory[cPage][cIndex][5];
					chInvenRune[6] = mMYINFO->mUseAvatar.aInvenSocket[cPage][cIndex][0];
					chInvenRune[7] = mMYINFO->mUseAvatar.aInvenSocket[cPage][cIndex][1];
					chInvenRune[8] = mMYINFO->mUseAvatar.aInvenSocket[cPage][cIndex][2];
					chInvenRune[9] = mMYINFO->mUseAvatar.aInvenExpireDate[cPage][cIndex];


					mCHOICEUI->InitForDown();
					mCHOICEUI->Off();
					char aaa[256];
					mCBOXUI->Set(3000, "Please select the slot you want to change.", aaa);
					return 1;
				}
				mPLAY->PROCESS_DATA_SEND_RUNE(cPage, cIndex, cInv[3], tempPage, tempIndex, tempX, tempY);
				m01Active = 1;
				mMYINFO->mCheckSendItemPacket = 1;
				mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
				return 1;
			}
		}
		if (tPage != -1)
		{
			if (mPSHOPUI->mActive || mNPCUI->mActive)
				goto LABEL_963;
			if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
				goto LABEL_1255;
			mPLAY->PROCESS_DATA_SEND_208(cPage, cIndex, cInv[3], tPage, tIndex, tX, tY);
			m01Active = 1;
			mMYINFO->mCheckSendItemPacket = 1;
			mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
			if (mMYINFO->mUseAvatar.aAutoState == 1)
				mCInnerAuto->bTakeItem = 1;
			return 1;
		}
		tIndex = mINVENUI->GetEquipIndex2(mX, mY, -1);
		if (tIndex != -1)
		{
			if (mMYINFO->mCheckSendActionPacket || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort != 1)
				goto LABEL_28;
			if (!mINVENUI->CheckPossibleEquipItem(a2, tIndex) || mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
				goto LABEL_1255;
			if (mMYINFO->mUseAvatar.aAutoState == 1)
				mCInnerAuto->bTakeItem = 1;
			if (mMYINFO->mStatBalance > 0 && mUTIL->ReturnBalanceZone(mMYINFO->mPresentZoneNumber) == 1)
				goto LABEL_1255;
			if (mUTIL->ReturnItemSort(cInv[0]) != 1 && mUTIL->ReturnItemSort(cInv[0]) != 4 || mUTIL->ReturnISValue(cInv[4]) < 100)
			{
				mPLAY->PROCESS_DATA_SEND_210(cPage, cIndex, cInv[3], 0, tIndex, 0, 0);
				m01Active = 1;
				mMYINFO->mCheckSendItemPacket = 1;
				mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
				return 1;
			}
		LABEL_41:
			mBASICUI->Insert1(2562);
			InitForDown();
			Off();
			return 1;
		}
		tIndex = mINVENUI->PutTrade1(mX, mY, cInv[0], cInv[3], -1);
		if (tIndex != -1)
		{
			if (mTRADEUI->mActive && (mTRADEUI->mTradeMenuState[0] || mTRADEUI->mTradeMenuState[1]))
			{
				mBASICUI->Insert1(735);
				InitForDown();
				Off();
				result = 1;
			}
			else if (a2->iCheckAvatarTrade == 1)
			{
				mBASICUI->Insert1(321);
				InitForDown();
				Off();
				result = 1;
			}
			else
			{
				if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
					goto LABEL_1255;
				if (mMYINFO->mUseAvatar.aAutoState == 1)
					mCInnerAuto->bTakeItem = 1;
				mPLAY->PROCESS_DATA_SEND_218(cPage, cIndex, cInv[3], 0, tIndex, 0, 0);
				m01Active = 1;
				mMYINFO->mCheckSendItemPacket = 1;
				mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
				result = 1;
			}
			return result;
		}
		tIndex = mBASICUI->PutHotKey1(mX, mY, cInv[0], cInv[3], -1);
		if (tIndex != -1)
		{
			if (a2->iSort != 2 || a2->iPotionType[0] == 7 || a2->iPotionType[0] == 8 || mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
				goto LABEL_1255;
			if (mMYINFO->mUseAvatar.aAutoState == 1)
				mCInnerAuto->bTakeItem = 1;
			mPLAY->PROCESS_DATA_SEND_211(cPage, cIndex, cInv[3], mMYINFO->mHotKeyPage, tIndex, 0, 0);
			m01Active = 1;
			mMYINFO->mCheckSendItemPacket = 1;
			mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
			return 1;
		}
		tIndex = mNPCUI->PutStoreItem1(mX, mY, cInv[0], cInv[3], -1);
		if (tIndex != -1)
		{
			if (a2->iIndex == 837)
			{
				mBASICUI->Insert1(2294);
				InitForDown();
				Off();
				result = 1;
			}
			else
			{
				if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
					goto LABEL_1255;
				mPLAY->PROCESS_DATA_SEND_223(cPage, cIndex, cInv[3], mNPCUI->nData2, tIndex, 0, 0);
				m01Active = 1;
				mMYINFO->mCheckSendItemPacket = 1;
				mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
				result = 1;
			}
			return result;
		}
		tIndex = mNPCUI->PutSaveItem1(mX, mY, cInv[0], cInv[3], -1);
		if (tIndex != -1)
		{
			result = 1;
			if (a2->iIndex >= 89501 && a2->iIndex <= 89563 || a2->iIndex >= 809 && a2->iIndex <= 821 || a2->iIndex >= 91371 && a2->iIndex <= 91382 || a2->iIndex >= 626 && a2->iIndex <= 628 || a2->iIndex == 17037 || a2->iIndex == 837
				||
				a2->iIndex == 8290
				)
			{
				mBASICUI->Insert1(2289);
				InitForDown();
				Off();
			}
			else
			{
				if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
					goto LABEL_1255;
				mPLAY->PROCESS_DATA_SEND_228(cPage, cIndex, cInv[3], 0, tIndex, 0, 0);
				m01Active = 1;
				mMYINFO->mCheckSendItemPacket = 1;
				mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
			}
			return result;
		}
		tIndex = mNPCUI->PutNPCShop1(mX, mY);
		if (tIndex == -1)
		{
			//Enchant
			tIndex = mNPCUI->GetImproveIndex2(mX, mY);
			if (tIndex != -1)
			{
				if (!tIndex)
				{
					bInvIsCostume = FALSE;
#ifdef USE_ENCHANT_COSTUME
					bInvIsCostume = IsValidCostume(a2->iIndex);
					if (bInvIsCostume)
						goto LB_ENCHANT_COSTUME;
#endif

					bInvIsStellar = FALSE;
#ifdef USE_STELLAR_CORE
					bInvIsStellar = IsValidStellarCore(a2->iIndex);
					if (bInvIsStellar)
						goto LB_READY_INV;
#endif // USE_STELLAR_CORE

					if (a2->iSort != 7 && a2->iSort != 8 && a2->iSort != 9 && a2->iSort != 10 && a2->iSort != 11 && a2->iSort != 12 && a2->iSort != 13 && a2->iSort != 14 && a2->iSort != 15 && a2->iSort != 16 && a2->iSort != 17 && a2->iSort != 18 && a2->iSort != 19 && a2->iSort != 20 && a2->iSort != 21 && a2->iSort != 29)
						goto LABEL_804;
					if (mUTIL->ReturnItemSort2(a2) == 1 || mUTIL->ReturnItemSort2(a2) == 4)
					{
					LABEL_450:
						mBASICUI->Insert1(2564);
						InitForDown();
						Off();
						return 1;
					}
					if (a2->iCheckImprove != 2)
					{
					LABEL_804:
						mBASICUI->Insert1(217);
						InitForDown();
						Off();
						return 1;
					}
					if (a2->iCheckSetItem == 3)
					{
						mBASICUI->Insert1(2451);
						InitForDown();
						Off();
						return 1;
					}

#ifdef USE_ENCHANT_COSTUME
					LB_ENCHANT_COSTUME :

#ifdef USE_ENCHANT_COSTUME_V2
					if (bInvIsCostume)
					{
						if (mUTIL->ReturnISValue(cInv[4]) >= 96)
							goto LB_CANT_IMPROVE_ANY_MORE;
						goto LB_READY_INV;
					}
#endif

#endif

					if (mUTIL->ReturnISValue(cInv[4]) == 40 || mUTIL->ReturnISValue(cInv[4]) >= 50)
					{
					LB_CANT_IMPROVE_ANY_MORE:
						mBASICUI->Insert1(220);
						InitForDown();
						Off();
						return 1;
					}
					goto LB_READY_INV;
				}
				if (mNPCUI->nPage[0] == -1)
				{
				LABEL_814:
					mBASICUI->Insert1(1400);
					InitForDown();
					Off();
					return 1;
				}

#ifdef USE_SWAP_COSTUME_ENCHANT
				//printf( "bInvIsCostume: %d\r\nright:%d, v:%d\r\nleft:%d, v:%d\r\n", 
				//    bInvIsCostume,
				//    mNPCUI->uInv[0][0], mUTIL->ReturnISValue( mNPCUI->uInv[0][4] ),
				//    a2->iIndex, mUTIL->ReturnISValue( cInv[4])
				//);
				if (
					bInvIsCostume &&
					IsCostumeForSwap(
						mNPCUI->uInv[0][0], mUTIL->ReturnISValue(mNPCUI->uInv[0][4]),
						a2->iIndex, mUTIL->ReturnISValue(cInv[4])
					)
					)
				{
					goto LB_READY_INV;
				}
#endif

#ifdef USE_ENCHANT_COSTUME_V2
				if (bInvIsCostume)
				{
					if (a2->iIndex != 8102 && a2->iIndex != 724)
						goto LB_NOT_MATERIAL824;
					goto LB_READY_INV;
				}
#endif

#ifdef USE_STELLAR_CORE
				if (bInvIsStellar)
				{
					if (a2->iIndex != mNPCUI->uInv[0][0])
						goto LB_NOT_MATERIAL824;
					goto LB_READY_INV;
				}
#endif // USE_STELLAR_CORE

				if (a2->iIndex == 540 || a2->iIndex == 538 || a2->iIndex == 551 || a2->iIndex == 565 || a2->iIndex == 619 || a2->iIndex == 633 || a2->iIndex == 825)
					goto LB_READY_INV;
				if (mUTIL->ReturnISValue(mNPCUI->uInv[0][4]) >= 40)
				{
					if (a2->iIndex == 1023 || a2->iIndex == 1437 || a2->iIndex == 1457 || a2->iIndex == 2459 || a2->iIndex == 7014 || a2->iIndex == 7015 || a2->iIndex == 1243)
						goto LB_READY_INV;
				}
				else if (a2->iIndex == 1019 || a2->iIndex == 1020 || a2->iIndex == 1021 || a2->iIndex == 1022 || a2->iIndex == 1023 || a2->iIndex == 7014)
				{
					goto LB_READY_INV;
				}
				else if (a2->iIndex == 8101)
				{
					goto LB_READY_INV;
				}
			LB_NOT_MATERIAL824:
				mBASICUI->Insert1(218);
				InitForDown();
				Off();
				return 1;
			}

			//Unseal
			tIndex = mNPCUI->GetImprove2Index2(mX, mY);
			if (tIndex != -1)
			{
				if (tIndex)
				{
					if (a2->iIndex != 1422)
					{
						mBASICUI->Insert1(1398);
						InitForDown();
						Off();
						return 1;
					}
				}
				else
				{
#ifdef USE_ENCHANT_COSTUME
					if (IsValidCostume(a2->iIndex))
					{
#ifdef USE_ENCHANT_COSTUME_V2
						goto LB_CANT_UNSEAL_COSTUME_V2;
#endif

						goto LB_UNSEAL_COSTUME;
					}
#endif
					if (a2->iSort != 7 && a2->iSort != 8 && a2->iSort != 9 && a2->iSort != 10 && a2->iSort != 11 && a2->iSort != 12 && a2->iSort != 13 && a2->iSort != 14 && a2->iSort != 15 && a2->iSort != 16 && a2->iSort != 17 && a2->iSort != 18 && a2->iSort != 19 && a2->iSort != 20 && a2->iSort != 21 && a2->iSort != 29)
					{
#ifdef USE_ENCHANT_COSTUME_V2
						LB_CANT_UNSEAL_COSTUME_V2 :
#endif
						mBASICUI->Insert1(1395);
						InitForDown();
						Off();
						return 1;
					}
					if (a2->iType != 3 && a2->iType != 4)
					{
						mBASICUI->Insert1(1396);
						InitForDown();
						Off();
						return 1;
					}
#ifdef USE_ENCHANT_COSTUME
					LB_UNSEAL_COSTUME :
#endif
					if (mUTIL->ReturnISValue(cInv[4]) != 40)
					{
						mBASICUI->Insert1(1397);
						InitForDown();
						Off();
						return 1;
					}
				}
				goto LB_READY_INV;
			}

			//Wing Enchant
			tIndex = mNPCUI->GetImprove3Index2(mX, mY);
			if (tIndex != -1)
			{
				if (!tIndex)
				{
					if (a2->iSort != 6 || a2->iCheckImprove != 2)
						goto LABEL_804;
					if (mUTIL->ReturnISValue(cInv[4]) == 40)
						goto LB_CANT_IMPROVE_ANY_MORE;
					goto LB_READY_INV;
				}
				if (mNPCUI->nPage[0] == -1)
					goto LABEL_814;
				if (CheckWingEnchantMaterial(a2->iIndex))
					goto LB_READY_INV;
				goto LB_NOT_MATERIAL824;
			}

			tIndex = mNPCUI->GetAddIndex2(mX, mY);
			if (tIndex != -1)
			{
				if (!tIndex)
				{
					if (a2->iType != 3 && a2->iType != 4)
					{
						mBASICUI->Insert1(694);
						InitForDown();
						Off();
						return 1;
					}
					if (!CheckPossibleCombineItem(a2))
					{
						mBASICUI->Insert1(695);
						InitForDown();
						Off();
						return 1;
					}
					//if ( a2->iSort != 7 && a2->iSort != 8 && a2->iSort != 9 && a2->iSort != 10 && a2->iSort != 11 && a2->iSort != 12 && a2->iSort != 13 && a2->iSort != 14 && a2->iSort != 15 && a2->iSort != 16 && a2->iSort != 17 && a2->iSort != 18 && a2->iSort != 19 && a2->iSort != 20 && a2->iSort != 21 || a2->iCheckHighImprove != 2 )
					//{
					//    mBASICUI->Insert1(695);
					//    InitForDown();
					//    Off();
					//    return 1;
					//}
					if (mUTIL->ReturnIUValue(cInv[4]) >= 12)
					{
						mBASICUI->Insert1(696);
						InitForDown();
						Off();
						return 1;
					}
					if (a2->iCheckSetItem == 2 && mUTIL->ReturnISValue(cInv[4]) < 44)
					{
						mBASICUI->Insert1(2356);
						InitForDown();
						Off();
						return 1;
					}
					goto LB_READY_INV;
				}
				v226 = mUTIL->ReturnIUMaterialRate(a2->iIndex);
				if (v226 <= 0)
				{
					if ((a2->iType == 3 || a2->iCheckSetItem == 2) && (a2->iSort == 7 || a2->iSort == 8 || a2->iSort == 9 || a2->iSort == 10 || a2->iSort == 11 || a2->iSort == 12 || a2->iSort == 13 || a2->iSort == 14 || a2->iSort == 15 || a2->iSort == 16 || a2->iSort == 17 || a2->iSort == 18 || a2->iSort == 19 || a2->iSort == 20 || a2->iSort == 21))
					{
						if (a2->iCheckSetItem != 2)
						{
							if (mUTIL->ReturnISValue(cInv[4]) > 0 || mUTIL->ReturnIUValue(cInv[4]) > 0)
							{
								mBASICUI->Insert1(699);
								InitForDown();
								Off();
								return 1;
							}
							goto LABEL_280;
						}
						if (a2->iIndex < 88001 || a2->iIndex > 88048)
						{
							if (mUTIL->ReturnIUValue(cInv[4]) > 0)
							{
								mBASICUI->Insert1(2359);
								InitForDown();
								Off();
								return 1;
							}
						LABEL_280:
							if (cInvSock[0] <= 0)
								goto LB_READY_INV;
						LABEL_281:
							mBASICUI->Insert1(1841);
							InitForDown();
							Off();
							return 1;
						}
					}
					mBASICUI->Insert1(698);
					InitForDown();
					Off();
					return 1;
				}
			LB_READY_INV:
				mNPCUI->nPage[tIndex] = cPage;
				mNPCUI->nIndex[tIndex] = cIndex;
				mNPCUI->uInv[tIndex][0] = cInv[0];
				mNPCUI->uInv[tIndex][1] = cInv[1];
				mNPCUI->uInv[tIndex][2] = cInv[2];
				mNPCUI->uInv[tIndex][3] = cInv[3];
				mNPCUI->uInv[tIndex][4] = cInv[4];
				mNPCUI->uInv[tIndex][5] = cInv[5];
				mNPCUI->uInv[tIndex][6] = cInvSock[0];
				mNPCUI->uInv[tIndex][7] = cInvSock[1];
				mNPCUI->uInv[tIndex][8] = cInvSock[2];
				Off();
				return 1;
			}
			tIndex = mNPCUI->GetSmeltIndex2(mX, mY);
			if (tIndex != -1)
			{
				if (!tIndex)
				{
					if ((a2->iSort == 7 || a2->iSort == 8 || a2->iSort == 9 || a2->iSort == 10 || a2->iSort == 11 || a2->iSort == 12 || a2->iSort == 13 || a2->iSort == 14 || a2->iSort == 15 || a2->iSort == 16 || a2->iSort == 17 || a2->iSort == 18 || a2->iSort == 19 || a2->iSort == 20 || a2->iSort == 21 || a2->iSort == 29) && (a2->iType == 3 || a2->iType == 4 || a2->iType == 5) && a2->iCheckImprove == 2 && a2->iCheckSetItem != 3)
					{
						if (mUTIL->ReturnIMValue(cInv[4]) >= 25)
						{
							mBASICUI->Insert1(1932);
							InitForDown();
							Off();
							return 1;
						}
						goto LB_READY_INV;
					}
					goto LABEL_363;
				}
				if (a2->iIndex == 576 || a2->iIndex == 824 || a2->iIndex == 699 || a2->iIndex == 2390 || a2->iIndex == 2395)
					goto LB_READY_INV;
				goto LABEL_316;
			}
			tIndex = mNPCUI->Get073Index2(mX, mY);
			if (tIndex != -1)
			{
				if (tIndex)
				{
					switch (tIndex)
					{
					case 1:
						if (mUTIL->ReturnItemSort2(a2) == 2)
							goto LB_READY_INV;
						break;
					case 2:
						if (a2->iIndex == 2373 || a2->iIndex == 2400)
							goto LB_READY_INV;
						break;
					case 3:
						if (a2->iIndex == 2373 || a2->iIndex == 2400)
							goto LB_READY_INV;
						break;
					case 4:
						if (a2->iIndex == 2373 || a2->iIndex == 2400)
							goto LB_READY_INV;
						break;
					default:
						if (tIndex != 5 || a2->iIndex == 2373 || a2->iIndex == 2400)
							goto LB_READY_INV;
						break;
					}
				}
				else if (mUTIL->ReturnItemSort2(a2) == 2)
				{
					goto LB_READY_INV;
				}
			LABEL_406:
				mBASICUI->Insert1(2507);
				InitForDown();
				Off();
				return 1;
			}
			tIndex = mNPCUI->Get072Index2(mX, mY);
			if (tIndex != -1)
			{
				if (!tIndex)
				{
					if ((a2->iSort == 7 || a2->iSort == 8 || a2->iSort == 9 || a2->iSort == 10 || a2->iSort == 11 || a2->iSort == 12 || a2->iSort == 13 || a2->iSort == 14 || a2->iSort == 15 || a2->iSort == 16 || a2->iSort == 17 || a2->iSort == 18 || a2->iSort == 19 || a2->iSort == 20 || a2->iSort == 21 || a2->iSort == 29) && a2->iType == 6)
						goto LB_READY_INV;
				LABEL_363:
					mBASICUI->Insert1(1930);
					InitForDown();
					Off();
					return 1;
				}
				if (a2->iIndex == 2476 || a2->iIndex == 2482 || a2->iIndex == 2477)
					goto LB_READY_INV;
			LABEL_316:
				mBASICUI->Insert1(1916);
				InitForDown();
				Off();
				return 1;
			}
			tIndex = mNPCUI->GetExchangeIndex2(mX, mY);
			if (tIndex != -1)
			{
				if (mNPCUI->unkD76)
				{
					if (mNPCUI->unkD76 != 1)
						goto LB_READY_INV;
					if (tIndex)
					{
						if (a2->iIndex == 984 || a2->iIndex == 2394)
							goto LB_READY_INV;
						goto LABEL_406;
					}
					if (mUTIL->ReturnItemSort2(a2) == 2 && a2->iEquipInfo[1] != 12)
						goto LB_READY_INV;
				}
				else
				{
					if (mUTIL->ReturnItemSort2(a2) == 1 || mUTIL->ReturnItemSort2(a2) == 4)
						goto LABEL_450;
#ifdef USE_EXCHANGE_ITEM_V2
					if (IsAAW(a2->iIndex))
						goto LB_READY_INV;
#endif
					if (a2->iType != 3 && a2->iType != 4)
					{
						mBASICUI->Insert1(713);
						InitForDown();
						Off();
						return 1;
					}
					//if ( (a2->iSort == 7 || a2->iSort == 8 || a2->iSort == 9 || a2->iSort == 10 || a2->iSort == 11 || a2->iSort == 12 || a2->iSort == 13 || a2->iSort == 14 || a2->iSort == 15 || a2->iSort == 16 || a2->iSort == 17 || a2->iSort == 18 || a2->iSort == 19 || a2->iSort == 20 || a2->iSort == 21) && a2->iCheckExchange == 2 )
					if (CheckPossibleExchangeItem(a2))
					{
						if (mINVENUI->CheckSpaceFor2X2(cPage, cInv[1], cInv[2]))
						{
							if (cInvSock[0] <= 0)
								goto LB_READY_INV;
							goto LABEL_281;
						}
					LABEL_395:
						mBASICUI->Insert1(734);
						InitForDown();
						Off();
						return 1;
					}
				}
			LABEL_497:
				mBASICUI->Insert1(714);
				InitForDown();
				Off();
				return 1;
			}
			tIndex = mNPCUI->GetHighIndex2(mX, mY);
			if (tIndex != -1)
			{
				if (!tIndex)
				{
					if (mUTIL->ReturnItemSort2(a2) == 1 || mUTIL->ReturnItemSort2(a2) == 4)
						goto LABEL_450;
					if (a2->iType != 3 && a2->iType != 4)
					{
						mBASICUI->Insert1(717);
						InitForDown();
						Off();
						return 1;
					}
					if (a2->iSort != 7 && a2->iSort != 8 && a2->iSort != 9 && a2->iSort != 10 && a2->iSort != 11 && a2->iSort != 12 && a2->iSort != 13 && a2->iSort != 14 && a2->iSort != 15 && a2->iSort != 16 && a2->iSort != 17 && a2->iSort != 18 && a2->iSort != 19 && a2->iSort != 20 && a2->iSort != 21 || a2->iCheckHighItem != 2)
					{
						mBASICUI->Insert1(718);
						InitForDown();
						Off();
						return 1;
					}
					if (mUTIL->ReturnISValue(cInv[4]) < 4 || mUTIL->ReturnIUValue(cInv[4]) < 1)
					{
						mBASICUI->Insert1(719);
						InitForDown();
						Off();
						return 1;
					}
					if (a2->iMartialLevel >= 12)
					{
						mBASICUI->Insert1(720);
						InitForDown();
						Off();
						return 1;
					}
				LABEL_443:
					if (cInvSock[0] > 0)
						goto LABEL_639;
					goto LABEL_707;
				}
				if (a2->iIndex == 1024 || a2->iIndex == 1025
#ifdef USE_ULTIMATE_UPGRADE_STONE
					|| a2->iIndex == 984
#endif
					)
					goto LABEL_443;
			LABEL_442:
				mBASICUI->Insert1(721);
				InitForDown();
				Off();
				return 1;
			}
			tIndex = mNPCUI->Get068Index2(mX, mY);
			if (tIndex != -1)
			{
				if (!mNPCUI->mMake113Sort)
				{
					if (tIndex)
					{
						if (a2->iIndex == 984 || a2->iIndex == 2394)
							goto LB_READY_INV;
						goto LABEL_442;
					}
					if (a2->iType == 5)
						goto LABEL_450;
					if (mUTIL->IsNextImprove(a2->iIndex))
					{
						if (mUTIL->ReturnISValue(cInv[4]) < 50 || mUTIL->ReturnIUValue(cInv[4]) < 12)
						{
							mBASICUI->Insert1(2566);
							InitForDown();
							Off();
							return 1;
						}
						goto LB_READY_INV;
					}
					if (a2->iIndex == 2453 || a2->iIndex == 1844 || a2->iIndex == 1896)
						goto LB_READY_INV;
					if (mUTIL->ReturnItemSort2(a2) == 3)
					{
						if (mUTIL->ReturnISValue(cInv[4]) < 40)
						{
							mBASICUI->Insert1(2623);
							InitForDown();
							Off();
							return 1;
						}
						goto LB_READY_INV;
					}
					if (a2->iSort == 6 && a2->iEquipInfo[1] != 12)
						goto LB_READY_INV;
				LABEL_474:
					mBASICUI->Insert1(2568);
					InitForDown();
					Off();
					return 1;
				}
				if (mNPCUI->mMake113Sort != 1)
				{
					if (mNPCUI->mMake113Sort != 2)
						goto LB_READY_INV;
					if (tIndex)
					{
						if (tIndex == 1 && (a2->iIndex == 984 || a2->iIndex == 2394))
							goto LB_READY_INV;
					}
					else if (mUTIL->ReturnItemSort2(a2) == 5)
					{
						goto LB_READY_INV;
					}
					goto LABEL_497;
				}
				if (!tIndex)
				{
					if (mUTIL->ReturnItemSort2(a2) == 7)
						goto LB_READY_INV;
					goto LABEL_474;
				}
				if (tIndex != 1 && tIndex != 2 && tIndex != 3)
					goto LB_READY_INV;
				if (mUTIL->ReturnItemSort2(a2) == 7 || a2->iIndex == 984 || a2->iIndex == 2394)
				{
					if (a2->iIndex == 1851)
					{
						for (i = 0; i < tIndex; ++i)
						{
							if (mNPCUI->uInv[i][0] == 1851)
							{
								mBASICUI->Insert1(728);
								InitForDown();
								Off();
								return 1;
							}
						}
					}
					goto LB_READY_INV;
				}
			LABEL_482:
				mBASICUI->Insert1(2386);
				InitForDown();
				Off();
				return 1;
			}
			tIndex = mNPCUI->Get069Index2(mX, mY);
			if (tIndex != -1)
			{
				if (tIndex)
				{
					if (mNPCUI->nPage[0] == -1)
						goto LABEL_814;
					if (a2->iIndex == 2332 || a2->iIndex == 2383 || a2->iIndex == 2373 || a2->iIndex == 2374 || a2->iIndex == 2375 || a2->iIndex == 2400 || a2->iIndex == 2150 || a2->iIndex == 1878 || a2->iIndex == 2477 || a2->iIndex == 1831 || a2->iIndex == 1832)
						goto LB_READY_INV;
					goto LB_NOT_MATERIAL824;
				}
				if (a2->iSort != 6 && a2->iSort != 7 && a2->iSort != 8 && a2->iSort != 9 && a2->iSort != 10 && a2->iSort != 11 && a2->iSort != 12 && a2->iSort != 13 && a2->iSort != 14 && a2->iSort != 15 && a2->iSort != 16 && a2->iSort != 17 && a2->iSort != 18 && a2->iSort != 19 && a2->iSort != 20 && a2->iSort != 21 && a2->iSort != 31 && a2->iSort != 32)
					goto LABEL_804;
				if (mUTIL->ReturnItemSort2(a2) == 1 || mUTIL->ReturnItemSort2(a2) == 4)
				{
					if (mUTIL->ReturnISValue(cInv[4]) >= 100)
						goto LABEL_41;
					if (mUTIL->ReturnISValue(cInv[4]) >= 15)
						goto LB_CANT_IMPROVE_ANY_MORE;
					goto LB_READY_INV;
				}
				if (mUTIL->ReturnItemSort2(a2) == 2 || mUTIL->ReturnItemSort2(a2) == 5 || mUTIL->ReturnItemSort2(a2) == 6)
					goto LB_READY_INV;
			LABEL_551:
				mBASICUI->Insert1(2565);
				InitForDown();
				Off();
				return 1;
			}
			tIndex = mNPCUI->Get070Index2(mX, mY);
			if (tIndex != -1)
			{
				if (!tIndex)
				{
					if (mUTIL->ReturnItemSort2(a2) != 1 && mUTIL->ReturnItemSort2(a2) != 4)
						goto LABEL_551;
					if (mUTIL->ReturnISValue(cInv[4]) < 100)
					{
						mBASICUI->Insert1(2561);
						InitForDown();
						Off();
						return 1;
					}
				}
				if (tIndex == 1 && cInv[0] != 1422 || !mNPCUI->uMinPage && tIndex == 2 && mUTIL->ReturnItemSort2(a2) != 1 && mUTIL->ReturnItemSort2(a2) != 4)
				{
					mBASICUI->Insert1(2569);
					InitForDown();
					Off();
					return 1;
				}
				goto LB_READY_INV;
			}
			tIndex = mNPCUI->GetLowIndex2(mX, mY);
			if (tIndex != -1)
			{
				if (!tIndex)
				{
					if (a2->iType != 3 && a2->iType != 4)
					{
						mBASICUI->Insert1(722);
						InitForDown();
						Off();
						return 1;
					}
					if (a2->iSort != 7 && a2->iSort != 8 && a2->iSort != 9 && a2->iSort != 10 && a2->iSort != 11 && a2->iSort != 12 && a2->iSort != 13 && a2->iSort != 14 && a2->iSort != 15 && a2->iSort != 16 && a2->iSort != 17 && a2->iSort != 18 && a2->iSort != 19 && a2->iSort != 20 && a2->iSort != 21 || a2->iCheckLowItem != 2)
					{
						mBASICUI->Insert1(723);
						InitForDown();
						Off();
						return 1;
					}
					v190 = a2->iType;
					if (v190 == 3)
					{
						if (a2->iLevel > 45)
							goto LABEL_595;
					}
					else if (v190 != 4 || a2->iLevel > 100)
					{
						goto LABEL_595;
					}
					mBASICUI->Insert1(724);
					InitForDown();
					Off();
					return 1;
				}
				if (a2->iIndex != 1024 && a2->iIndex != 1025
#ifdef USE_ULTIMATE_UPGRADE_STONE
					&& a2->iIndex != 984
#endif
					)
				{
					mBASICUI->Insert1(725);
					InitForDown();
					Off();
					return 1;
				}
			LABEL_595:
				if (cInvSock[0] > 0)
					goto LABEL_639;
				goto LABEL_707;
			}
			tIndex = mNPCUI->GetMakeItemIndex2(mX, mY);
			if (tIndex != -1)
			{
				if (cInvSock[0] > 0)
					goto LABEL_639;
				goto LABEL_707;
			}
			tIndex = mNPCUI->GetMakeSkillIndex2(mX, mY);
			if (tIndex != -1)
			{
				if (cInvSock[0] > 0)
					goto LABEL_639;
				goto LABEL_707;
			}
			tIndex = mPSHOPUI->PutPShop1(mX, mY, cInv[0], cInv[3], -1);
			if (tIndex != -1)
			{
				if (a2->iCheckAvatarShop == 1)
				{
					mBASICUI->Insert1(590);
					InitForDown();
					Off();
					result = 1;
				}
				else if (mPSHOPUI->mMainModel == emNormal || mPSHOPUI->pMode == 2)
				{
					mPSHOPUI->mPSHOP.mItemInfo[mPSHOPUI->mCurPage][tIndex][0] = cInv[0];
					mPSHOPUI->mPSHOP.mItemInfo[mPSHOPUI->mCurPage][tIndex][1] = cInv[3];
					mPSHOPUI->mPSHOP.mItemInfo[mPSHOPUI->mCurPage][tIndex][2] = cInv[4];
					mPSHOPUI->mPSHOP.mItemInfo[mPSHOPUI->mCurPage][tIndex][3] = cInv[5];
					mPSHOPUI->mPSHOP.mItemInfo[mPSHOPUI->mCurPage][tIndex][4] = 0;
					mPSHOPUI->mPSHOP.mItemInfo[mPSHOPUI->mCurPage][tIndex][5] = cPage;
					mPSHOPUI->mPSHOP.mItemInfo[mPSHOPUI->mCurPage][tIndex][6] = cIndex;
					mPSHOPUI->mPSHOP.mItemInfo[mPSHOPUI->mCurPage][tIndex][7] = cInv[1];
					mPSHOPUI->mPSHOP.mItemInfo[mPSHOPUI->mCurPage][tIndex][8] = cInv[2];
					mPSHOPUI->mPSHOP.mSocketInfo[mPSHOPUI->mCurPage][tIndex][0] = cInvSock[0];
					mPSHOPUI->mPSHOP.mSocketInfo[mPSHOPUI->mCurPage][tIndex][1] = cInvSock[1];
					mPSHOPUI->mPSHOP.mSocketInfo[mPSHOPUI->mCurPage][tIndex][2] = cInvSock[2];
					mPSHOPUI->InitForInputPrice(tIndex);
					/*Dupe Fix*/
					cInv[0] = 0;
					cInv[1] = 0;
					cInv[2] = 0;
					cInv[3] = 0;
					cInv[4] = 0;
					cInv[5] = 0;
					cInvSock[0] = 0;
					cInvSock[1] = 0;
					cInvSock[2] = 0;
					Off();
					result = 1;
				}
				else
				{
					result = 1;
				}
				return result;
			}
			tIndex = mNPCUI->GetMakeBirdIndex2(mX, mY);
			if (tIndex != -1)
			{
				if (cInvSock[0] > 0)
				{
				LABEL_639:
					mBASICUI->Insert1(1841);
					InitForDown();
				LABEL_706:
					Off();
					return 1;
				}
			LABEL_707:
				mNPCUI->nPage[tIndex] = cPage;
				mNPCUI->nIndex[tIndex] = cIndex;
				mNPCUI->uInv[tIndex][0] = cInv[0];
				mNPCUI->uInv[tIndex][1] = cInv[1];
				mNPCUI->uInv[tIndex][2] = cInv[2];
				mNPCUI->uInv[tIndex][3] = cInv[3];
				mNPCUI->uInv[tIndex][4] = cInv[4];
				mNPCUI->uInv[tIndex][5] = cInv[5];
				mNPCUI->uInv[tIndex][6] = cInvSock[0];
				mNPCUI->uInv[tIndex][7] = cInvSock[1];
				mNPCUI->uInv[tIndex][8] = cInvSock[2];
				goto LABEL_706;
			}
			tIndex = mNPCUI->GetDestroyIndex2(mX, mY);
			if (tIndex != -1)
			{
#ifdef ENCHANT_EVENT
				if (a2a->iIndex == 99200)
				{
					if (mUTIL->ReturnISValue(cInv[4]) != 40)
					{
						goto LB_DESTROY_NO;
					}
					goto LB_DESTROY_OK;
				}
#endif

				if (
					//mMAIN->mWorldIndex == 40 && 
					!mUTIL->CheckPossibleDestroyItem(a2->iIndex)
					)
				{
					mBASICUI->Insert1(1306);
					return 1;
				}
				if (a2->iType < 3 || a2->iSort != 7 && a2->iSort != 8 && a2->iSort != 9 && a2->iSort != 10 && a2->iSort != 11 && a2->iSort != 12 && a2->iSort != 13 && a2->iSort != 14 && a2->iSort != 15 && a2->iSort != 16 && a2->iSort != 17 && a2->iSort != 18 && a2->iSort != 19 && a2->iSort != 20 && a2->iSort != 21 || mUTIL->ReturnISValue(cInv[4]) < 1)
				{
#ifdef ENCHANT_EVENT
					LB_DESTROY_NO :
#endif
					mBASICUI->Insert1(1306);
					InitForDown();
					Off();
					return 1;
				}
#ifdef ENCHANT_EVENT
				LB_DESTROY_OK :
#endif
				if (!mINVENUI->CheckSpaceFor2X2(cPage, cInv[1], cInv[2]))
					goto LABEL_395;
				if (cInvSock[0] > 0)
					goto LABEL_639;
				goto LABEL_707;
			}
			tIndex = mNPCUI->GetSkyImproveIndex2(mX, mY);
			if (tIndex != -1)
			{
				if (tIndex == 1)
				{
					if (a2->iIndex == 501 || a2->iIndex == 502 || a2->iIndex == 503 || a2->iIndex == 504 || a2->iIndex == 505 || a2->iIndex == 2401 || a2->iIndex == 2402 || a2->iIndex == 2403 || a2->iIndex == 2404 || a2->iIndex == 2405)
						goto LB_READY_INV;
				LABEL_653:
					mBASICUI->Insert1(1643);
					InitForDown();
					Off();
					return 1;
				}
				if ((a2->iIndex >= 87000 && a2->iIndex <= 87128 || a2->iIndex >= 87500 && a2->iIndex <= 87562) && a2->iIndex >= 87500 && a2->iIndex <= 87562)
				{
					if (a2->iType != 3 && a2->iType != 4)
						goto LABEL_653;
					if ((a2->iSort == 7 || a2->iSort == 8 || a2->iSort == 9 || a2->iSort == 10 || a2->iSort == 11 || a2->iSort == 12 || a2->iSort == 13 || a2->iSort == 14 || a2->iSort == 15 || a2->iSort == 16 || a2->iSort == 17 || a2->iSort == 18 || a2->iSort == 19 || a2->iSort == 20 || a2->iSort == 21) && mUTIL->ReturnISValue(cInv[4]) >= 30)
					{
						if ((a2->iIndex >= 87077 && a2->iIndex <= 87084 || a2->iIndex >= 87099 && a2->iIndex <= 87106 || a2->iIndex >= 87121 && a2->iIndex <= 87128) && mMYINFO->mUseAvatar.aRebirthNum < 12)
						{
							mBASICUI->Insert1(1647);
							InitForDown();
							Off();
							return 1;
						}
						if (!mINVENUI->CheckSpaceFor2X2(cPage, cInv[1], cInv[2]))
						{
							mBASICUI->Insert1(734);
							InitForDown();
							goto LABEL_706;
						}
						goto LABEL_707;
					}
				}
				mBASICUI->Insert1(1644);
				InitForDown();
				Off();
				return 1;
			}
			tIndex = mNPCUI->GetSocketExchange2(mX, mY);
			if (tIndex != -1)
			{
				v235 = mITEM->Search(cInv[0]);
				if (!v235)
					return 1;
				if ((v235->iType == 3 || v235->iType == 4 || v235->iType == 5 || v235->iType == 6) && (v235->iSort == 29 || v235->iSort >= 7 && v235->iSort <= 21))
				{
					if (cInvSock[0] > 0)
					{
						mBASICUI->Insert1(1771);
						InitForDown();
						goto LABEL_706;
					}
					goto LABEL_707;
				}
			LABEL_720:
				mBASICUI->Insert1(1771);
				InitForDown();
				Off();
				return 1;
			}
			tIndex = mNPCUI->GetSocketInitIndex2(mX, mY);
			if (tIndex != -1)
			{
				v235 = mITEM->Search(cInv[0]);
				if (!v235)
					return 1;
				if (tIndex)
				{
					if (tIndex == 1 && cInv[0] != 1212)
					{
						mBASICUI->Insert1(1777);
						InitForDown();
						Off();
						return 1;
					}
				}
				else
				{
					if (v235->iType != 3 && v235->iType != 4 && v235->iType != 5 && v235->iType != 6 || v235->iSort != 29 && (v235->iSort < 7 || v235->iSort > 21))
						goto LABEL_720;
					if (cInvSock[0] <= 0)
					{
					LABEL_722:
						mBASICUI->Insert1(1778);
						InitForDown();
						Off();
						return 1;
					}
					a4 = 0;
					a5 = 0;
					a6 = 0;
					a7 = 0;
					a8 = 0;
					mUTIL->GetSocketAbility(cInvSock[0], cInvSock[1], cInvSock[2], &a4, &a5, &a6, &a7, &a8);
					if (a4 > 0 || a5 > 0 || a6 > 0 || a7 > 0 || a8 > 0)
					{
						mBASICUI->Insert1(1800);
						InitForDown();
						Off();
						return 1;
					}
				}
				mNPCUI->nPage[tIndex] = cPage;
				mNPCUI->nIndex[tIndex] = cIndex;
				mNPCUI->uInv[tIndex][0] = cInv[0];
				mNPCUI->uInv[tIndex][1] = cInv[1];
				mNPCUI->uInv[tIndex][2] = cInv[2];
				mNPCUI->uInv[tIndex][3] = cInv[3];
				mNPCUI->uInv[tIndex][4] = cInv[4];
				mNPCUI->uInv[tIndex][5] = cInv[5];
				mNPCUI->uInv[tIndex][6] = cInvSock[0];
				mNPCUI->uInv[tIndex][7] = cInvSock[1];
				mNPCUI->uInv[tIndex][8] = cInvSock[2];
				Off();
				return 1;
			}
			tIndex = mNPCUI->GetScoketJewelUpIdx2(mX, mY);
			if (tIndex == -1)
			{
				tIndex = mNPCUI->GetSocketJewelDeleteIdx2(mX, mY);
				if (tIndex != -1)
				{
					if (tIndex)
					{
						if (tIndex == 1 && cInv[0] != 1213)
						{
							mBASICUI->Insert1(1782);
							InitForDown();
							Off();
							return 1;
						}
					}
					else
					{
						v208 = 0;
						v209 = 0;
						v210 = 0;
						v211 = 0;
						v212 = 0;
						mUTIL->GetSocketAbility(cInvSock[0], cInvSock[1], cInvSock[2], &v208, &v209, &v210, &v211, &v212);
						if (v208 <= 0 && v209 <= 0 && v210 <= 0 && v211 <= 0 && v212 <= 0)
						{
							mBASICUI->Insert1(1783);
							InitForDown();
							Off();
							return 1;
						}
					}
					mNPCUI->nPage[tIndex] = cPage;
					mNPCUI->nIndex[tIndex] = cIndex;
					mNPCUI->uInv[tIndex][0] = cInv[0];
					mNPCUI->uInv[tIndex][1] = cInv[1];
					mNPCUI->uInv[tIndex][2] = cInv[2];
					mNPCUI->uInv[tIndex][3] = cInv[3];
					mNPCUI->uInv[tIndex][4] = cInv[4];
					mNPCUI->uInv[tIndex][5] = cInv[5];
					mNPCUI->uInv[tIndex][6] = cInvSock[0];
					mNPCUI->uInv[tIndex][7] = cInvSock[1];
					mNPCUI->uInv[tIndex][8] = cInvSock[2];
					Off();
					return 1;
				}
				tIndex = mNPCUI->GetSlotInsertIndex2(mX, mY);
				if (tIndex != -1)
				{
					if (tIndex)
					{
						if (tIndex == 1 && cInv[0] != 690 && cInv[0] != 823)
						{
							mBASICUI->Insert1(2069);
							InitForDown();
							Off();
							return 1;
						}
					}
					else
					{
						if (cInvSock[0] <= 0)
						{
							mBASICUI->Insert1(2067);
							InitForDown();
							Off();
							return 1;
						}
						v202 = 0;
						v203 = 0;
						v204 = 0;
						v205 = 0;
						v206 = 0;
						v207 = mUTIL->GetSocketAbility(cInvSock[0], cInvSock[1], cInvSock[2], &v202, &v203, &v204, &v205, &v206);
						if (v207 < 1 || v207 > 4)
						{
							mBASICUI->Insert1(2067);
							InitForDown();
							Off();
							return 1;
						}
					}
					mNPCUI->nPage[tIndex] = cPage;
					mNPCUI->nIndex[tIndex] = cIndex;
					mNPCUI->uInv[tIndex][0] = cInv[0];
					mNPCUI->uInv[tIndex][1] = cInv[1];
					mNPCUI->uInv[tIndex][2] = cInv[2];
					mNPCUI->uInv[tIndex][3] = cInv[3];
					mNPCUI->uInv[tIndex][4] = cInv[4];
					mNPCUI->uInv[tIndex][5] = cInv[5];
					mNPCUI->uInv[tIndex][6] = cInvSock[0];
					mNPCUI->uInv[tIndex][7] = cInvSock[1];
					mNPCUI->uInv[tIndex][8] = cInvSock[2];
					Off();
					return 1;
				}
				tIndex = mNPCUI->GetClockUpgradeIndex2(mX, mY);
				if (tIndex == -1)
				{
					mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
					sX = uX - 284;
					sY = uY;
					if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3742], sX, sY, mX, mY))
					{
						tIndex = mINVENUI->PutPatBag1(mX, mY, cInv[0], -1);
						if (tIndex == -1)
							goto LABEL_1255;
						if (a2->iSort == 3)
						{
							if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
								goto LABEL_1255;
							if (mMYINFO->mUseAvatar.aAutoState == 1)
								mCInnerAuto->bTakeItem = 1;
							mPLAY->PROCESS_DATA_SEND_254(cPage, cIndex, 0, tIndex, 0, 0);
							m01Active = 1;
							mMYINFO->mCheckSendItemPacket = 1;
							mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
							result = 1;
						}
						else
						{
							mBASICUI->Insert1(2368);
							InitForDown();
							Off();
							result = 1;
						}
						return result;
					}
					tIndex = mNPCUI->GetMake2Index2(mX, mY);
					if (tIndex != -1)
						goto LB_READY_INV;
					tIndex = mNPCUI->Get067Index2(mX, mY);
					if (tIndex == -1)
					{
						mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
						if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[299], uX, uY, mX, mY) || mTRADEUI->mActive || mPSHOPUI->mActive || mNPCUI->mActive)
							goto LABEL_1255;
						if (a2->iCheckAvatarDrop == 1)
						{
							mBASICUI->Insert1(140);
							InitForDown();
							Off();
							result = 1;
						}
						else if (a2->iType == 3 && (v189 = a2->iSort, v189 >= 7) && v189 <= 21 && cInv[4])
						{
							mCBOXUI->Set(38, 894, aEmptyChar);
							result = 1;
						}
						else
						{
							if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
								goto LABEL_1255;
							if (mMYINFO->mUseAvatar.aAutoState == 1)
								mCInnerAuto->bTakeItem = 1;
							mPLAY->PROCESS_DATA_SEND_209(cPage, cIndex, cInv[3], 0, 0, 0, 0);
							m01Active = 1;
							mMYINFO->mCheckSendItemPacket = 1;
							mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
							result = 1;
						}
						return result;
					}
					if (!tIndex)
					{
						if (a2->iSort != 28 && a2->iSort != 29 || a2->iIndex == 2253 || a2->iIndex == 2254 || a2->iIndex == 2261 || a2->iIndex == 2262 || a2->iIndex == 2300 || a2->iIndex == 2301)
							goto LABEL_804;
						goto LB_READY_INV;
					}
					if (mNPCUI->nPage[0] == -1)
						goto LABEL_814;
					if (a2->iIndex == 2155 || a2->iIndex == 2156 || a2->iIndex == 2157 || a2->iIndex == 2190 || a2->iIndex == 2150 || a2->iIndex == 1878 || a2->iIndex == 2324 || a2->iIndex == 2325 || a2->iIndex == 2447)
						goto LB_READY_INV;
					goto LB_NOT_MATERIAL824;
				}
				if (!tIndex)
				{
					if (!mNPCUI->CheckPossibleClockUpgrade(a2->iIndex))
					{
						mBASICUI->Insert1(2387);
						InitForDown();
						Off();
						return 1;
					}
					goto LB_READY_INV;
				}
				if (a2->iIndex == 984 || a2->iIndex == 2394)
					goto LB_READY_INV;
				goto LABEL_482;
			}
			if (tIndex)
			{
				if (tIndex == 1 && cInv[0] != 531 && cInv[0] != 1244 && cInv[0] != 2134 && cInv[0] != 2385 && cInv[0] != 2386 && cInv[0] != 2449)
				{
					mBASICUI->Insert1(1780);
					InitForDown();
					Off();
					return 1;
				}
			}
			else
			{
				if (cInvSock[0] <= 0)
					goto LABEL_722;
				v213 = 0;
				v214 = 0;
				v215 = 0;
				v216 = 0;
				v217 = 0;
				v218 = mUTIL->GetSocketAbility(cInvSock[0], cInvSock[1], cInvSock[2], &v213, &v214, &v215, &v216, &v217);
				for (j = 0; j < v218 && *(&v213 + j) > 0; ++j)
					;
				if (j >= v218)
				{
					mBASICUI->Insert1(1799);
					InitForDown();
					Off();
					return 1;
				}
			}
			mNPCUI->nPage[tIndex] = cPage;
			mNPCUI->nIndex[tIndex] = cIndex;
			mNPCUI->uInv[tIndex][0] = cInv[0];
			mNPCUI->uInv[tIndex][1] = cInv[1];
			mNPCUI->uInv[tIndex][2] = cInv[2];
			mNPCUI->uInv[tIndex][3] = cInv[3];
			mNPCUI->uInv[tIndex][4] = cInv[4];
			mNPCUI->uInv[tIndex][5] = cInv[5];
			mNPCUI->uInv[tIndex][6] = cInvSock[0];
			mNPCUI->uInv[tIndex][7] = cInvSock[1];
			mNPCUI->uInv[tIndex][8] = cInvSock[2];
			Off();
			return 1;
		}
		if (a2->iCheckNPCSell == 1)
		{
		LABEL_94:
			mBASICUI->Insert1(152);
			InitForDown();
			Off();
			return 1;
		}
		if (a2->iSort == 2 || a2->iSort == 99)
		{
			if (mUTIL->CheckOverMaximum(mMYINFO->mUseAvatar.aMoney, cInv[3] * a2->iSellCost))
			{
			LABEL_97:
				mBASICUI->Insert1(101);
				InitForDown();
				Off();
				return 1;
			}
		}
		else if (mUTIL->CheckOverMaximum(mMYINFO->mUseAvatar.aMoney, a2->iSellCost))
		{
			goto LABEL_97;
		}
		if (cInvSock[0] > 0)
			goto LABEL_94;
		if (a2->iSort == 6)
		{
		LABEL_102:
			mCBOXUI->Set(37, 847, aEmptyChar);
			return 1;
		}
		switch (a2->iType)
		{
		case 1:
		case 2:
			v192 = a2->iSort;
			if (v192 >= 7 && v192 <= 21 && cInv[4])
				goto LABEL_102;
			break;
		case 3:
#ifdef USE_CUSTOME_CREATE
			if (a2->iIndex >= 74200 && a2->iIndex <= 74223)
			{
				goto LABEL_102;
			}
#elif defined LNW33
			if (a2->iIndex >= 99703 && a2->iIndex <= 99756)
			{
				goto LABEL_102;
			}
#endif

			if (a2->iSort >= 7 && a2->iSort <= 21 && cInv[4])
			{
				mBASICUI->Insert1(846);
				InitForDown();
				Off();
				return 1;
			}
			goto LABEL_102;
		case 4:
		case 5:
		case 6:
			goto LABEL_102;
		}
		if (IsValidCostume(a2->iIndex))
		{
			mBASICUI->Insert1(152);
			InitForDown();
			Off();
			return 1;
		}
		if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
			goto LABEL_1255;
		mPLAY->PROCESS_DATA_SEND_212(cPage, cIndex, cInv[3], 0, 0, 0, 0);
		m01Active = 1;
		mMYINFO->mCheckSendItemPacket = 1;
		mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
		return 1;
	case 2:
		a2 = mITEM->Search(cInv[0]);
		if (!a2)
			goto LABEL_1248;
		mINVENUI->GetInventory2(mX, mY, cInv[0], cInv[1], &tPage, &tIndex, &tX, &tY, -1);
		if (tPage == -1)
			goto LABEL_1255;
		if (mMYINFO->mPresentZoneNumber == 270 || mMYINFO->mPresentZoneNumber == 271 || mMYINFO->mPresentZoneNumber == 272 || mMYINFO->mPresentZoneNumber == 273 || mMYINFO->mPresentZoneNumber == 274)
		{
			mBASICUI->Insert1(1352);
			InitForDown();
			Off();
			result = 1;
		}
		else
		{
			if (mPSHOPUI->mActive || mNPCUI->mActive)
				goto LABEL_963;
			if (!mMYINFO->mCheckSendActionPacket && mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 1)
			{
				if (mMYINFO->mMoveZoneState)
					goto LABEL_1255;
				if (mMYINFO->mCheckSendItemPacket)
					goto LABEL_1255;
				if (mMYINFO->mUseAvatar.aAutoState == 1)
					goto LABEL_1255;
				for (k = 0; k < MAX_AUTO_HUNT_ATK_SKILL_NUM; k++)
				{
					for (l = 0; l < MAX_AUTO_HUNT_ATK_SKILL_VAL; l++)
						mMYINFO->mUseAvatar.aAutoHunt.attack_type[k][l] = 0;
				}
				for (k = 0; k < MAX_AUTO_HUNT_BUFF_SKILL_NUM; k++)
				{
					for (l = 0; l < MAX_AUTO_HUNT_BUFF_SKILL_VAL; l++)
						mMYINFO->mUseAvatar.aAutoHunt.buff_store[k][l] = 0;
				}
				if (mMYINFO->mStatBalance > 0 && mUTIL->ReturnBalanceZone(mMYINFO->mPresentZoneNumber) == 1)
					goto LABEL_1255;
				mPLAY->PROCESS_DATA_SEND_213(0, cIndex, cInv[1], tPage, tIndex, tX, tY);
				m01Active = 1;
				mMYINFO->mCheckSendItemPacket = 1;
				mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
				if (mMYINFO->mUseAvatar.aAutoState == 1)
					mCInnerAuto->bTakeItem = 1;
				result = 1;
			}
			else
			{
			LABEL_28:
				mBASICUI->Insert1(120);
				InitForDown();
				Off();
				result = 1;
			}
		}
		return result;
	case 3:
		tIndex = mBASICUI->GetHotKeyIndex2(mX, mY, -1);
		if (tIndex == -1)
		{
			tIndex = mSKILLUI->GetContinueSkillIndex(mX, mY);
			if (tIndex != -1 && !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
			{
				if (!mSKILLUI->CheckAbleContinueSkill(cInv[0], cInv[1]))
					goto LABEL_892;
				for (ii = 0; ii < 8; ++ii)
				{
					if (mMYINFO->mUseAvatar.aAutoBuffSkill[ii][0] == cInv[0])
						goto LABEL_896;
				}
				mMYINFO->mUseAvatar.aAutoBuffSkill[tIndex][0] = cInv[0];
				mMYINFO->mUseAvatar.aAutoBuffSkill[tIndex][1] = cInv[1];
			}
			goto LABEL_1248;
		}
		if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
			goto LABEL_1248;
		mPLAY->PROCESS_DATA_SEND_204(1, cIndex, cInv[1], mMYINFO->mHotKeyPage, tIndex);
		m01Active = 1;
		mMYINFO->mCheckSendItemPacket = 1;
		mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
		return 1;
	case 4:
		tIndex = mBASICUI->GetHotKeyIndex2(mX, mY, -1);
		if (tIndex == -1 || mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
			goto LABEL_1248;
		mPLAY->PROCESS_DATA_SEND_204(2, cInv[0], 0, mMYINFO->mHotKeyPage, tIndex);
		m01Active = 1;
		mMYINFO->mCheckSendItemPacket = 1;
		mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
		return 1;
	case 5:
		v188 = cInv[2];
		if (v188 <= 0)
			goto LABEL_1255;
		if (v188 <= 2)
		{
			tIndex = mBASICUI->GetHotKeyIndex2(mX, mY, cIndex);
			if (tIndex == -1)
			{
				if (mY >= mMYINFO->mScreenYSize - 40)
					goto LABEL_1255;
				if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
					goto LABEL_1248;
				mPLAY->PROCESS_DATA_SEND_205(cPage, cIndex);
				m01Active = 1;
				mMYINFO->mCheckSendItemPacket = 1;
				mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
				if (mMYINFO->mUseAvatar.aAutoState == 1)
					mCInnerAuto->bTakeItem = 1;
				result = 1;
			}
			else
			{
				if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
					goto LABEL_1248;
				mPLAY->PROCESS_DATA_SEND_216(cPage, cIndex, cInv[1], mMYINFO->mHotKeyPage, tIndex, 0, 0);
				m01Active = 1;
				mMYINFO->mCheckSendItemPacket = 1;
				mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
				if (mMYINFO->mUseAvatar.aAutoState == 1)
					mCInnerAuto->bTakeItem = 1;
				result = 1;
			}
		}
		else
		{
			if (v188 != 3)
				goto LABEL_1255;
			a2 = mITEM->Search(cInv[0]);
			if (!a2)
				goto LABEL_1248;
			tIndex = mBASICUI->PutHotKey1(mX, mY, cInv[0], cInv[1], cIndex);
			if (tIndex == -1)
			{
				mINVENUI->PutInventory1(mX, mY, cInv[0], cInv[1], &tPage, &tIndex, &tX, &tY, -1);
				if (tPage == -1)
					goto LABEL_1255;
				if (mPSHOPUI->mActive || mNPCUI->mActive)
					goto LABEL_963;
				if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
					goto LABEL_1255;
				mPLAY->PROCESS_DATA_SEND_214(cPage, cIndex, cInv[1], tPage, tIndex, tX, tY);
				m01Active = 1;
				mMYINFO->mCheckSendItemPacket = 1;
				mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
				if (mMYINFO->mUseAvatar.aAutoState == 1)
					mCInnerAuto->bTakeItem = 1;
				result = 1;
			}
			else
			{
				if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
					goto LABEL_1248;
				mPLAY->PROCESS_DATA_SEND_216(cPage, cIndex, cInv[1], mMYINFO->mHotKeyPage, tIndex, 0, 0);
				m01Active = 1;
				mMYINFO->mCheckSendItemPacket = 1;
				mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
				if (mMYINFO->mUseAvatar.aAutoState == 1)
					mCInnerAuto->bTakeItem = 1;
				result = 1;
			}
		}
		return result;
	case 6:
		a2 = mITEM->Search(cInv[0]);
		if (!a2)
			goto LABEL_1248;
		tIndex = mINVENUI->PutTrade1(mX, mY, cInv[0], cInv[1], cIndex);
		if (tIndex == -1)
		{
			mINVENUI->PutInventory1(mX, mY, cInv[0], cInv[1], &tPage, &tIndex, &tX, &tY, -1);
			if (tPage == -1)
				goto LABEL_1255;
			if (mTRADEUI->mActive && (mTRADEUI->mTradeMenuState[0] || mTRADEUI->mTradeMenuState[1]) || mPSHOPUI->mActive || mNPCUI->mActive)
			{
			LABEL_963:
				mBASICUI->Insert1(598);
				InitForDown();
				Off();
				result = 1;
			}
			else
			{
				if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
					goto LABEL_1255;
				mPLAY->PROCESS_DATA_SEND_219(0, cIndex, cInv[1], tPage, tIndex, tX, tY);
				m01Active = 1;
				mMYINFO->mCheckSendItemPacket = 1;
				mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
				if (mMYINFO->mUseAvatar.aAutoState == 1)
					mCInnerAuto->bTakeItem = 1;
				result = 1;
			}
		}
		else if (mTRADEUI->mActive && (mTRADEUI->mTradeMenuState[0] || mTRADEUI->mTradeMenuState[1]))
		{
			mBASICUI->Insert1(735);
			InitForDown();
			Off();
			result = 1;
		}
		else
		{
			if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
				goto LABEL_1248;
			mPLAY->PROCESS_DATA_SEND_220(0, cIndex, cInv[1], 0, tIndex, 0, 0);
			m01Active = 1;
			mMYINFO->mCheckSendItemPacket = 1;
			mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
			if (mMYINFO->mUseAvatar.aAutoState == 1)
				mCInnerAuto->bTakeItem = 1;
			result = 1;
		}
		return result;
	case 7:
		a2 = mITEM->Search(cInv[0]);
		if (!a2)
			goto LABEL_1248;
		mINVENUI->PutInventory1(mX, mY, cInv[0], cInv[1], &tPage, &tIndex, &tX, &tY, -1);
		if (tPage == -1)
			goto LABEL_1255;
#ifdef USE_WAR_POINT_SYSTEM
		if (WarPoint_NPC(mNPCUI->nInfo->nIndex))
		{
			extern BOOL BuyWarPointItem(int iIndex, int tPage1, int tIndex1, int tQuantity, int tPage2, int tIndex2, int tX, int tY);
			if (!BuyWarPointItem(a2->iIndex, cIndex, cInv[0], cInv[1], tPage, tIndex, tX, tY))
			{
				InitForDown();
				Off();
			}
			return 1;
		}
#endif
		switch (a2->iIndex)
		{
		case 1098:
			if (mMYINFO->mUseAvatar.aLevel1 < 113)
				goto LABEL_982;
			break;
		case 1097:
			if (mMYINFO->mUseAvatar.aLevel1 < 113)
				goto LABEL_982;
			break;
		case 1047:
			if (mMYINFO->mUseAvatar.aLevel1 < 113)
			{
			LABEL_982:
				mBASICUI->Insert1(606);
				InitForDown();
				Off();
				return 1;
			}
			break;
		case 1434:
			if (mMYINFO->mUseAvatar.aRebirthNum < 1)
			{
				mBASICUI->Insert1(1416);
				InitForDown();
				Off();
				return 1;
			}
			break;
		case 537:
			if (mMYINFO->mUseAvatar.aRebirthNum < 7)
			{
				mBASICUI->Insert1(1909);
				InitForDown();
				Off();
				return 1;
			}
			break;
		case 667:
			if (mMYINFO->mUseAvatar.aLevel1 < 145)
			{
				mBASICUI->Insert1(2307);
				InitForDown();
				Off();
				return 1;
			}
			break;
		case 979:
			if (mMAIN->mWorldIndex == 50)
			{
				mBASICUI->Insert1(2385);
				InitForDown();
				Off();
				return 1;
			}
			break;
		default:
			if ((mPLAY->mWorldInfo.mTribeVoteState[0] || mPLAY->mWorldInfo.mTribeVoteState[1] || mPLAY->mWorldInfo.mTribeVoteState[2] || mPLAY->mWorldInfo.mTribeVoteState[3]) && (a2->iIndex == 1447 || a2->iIndex == 1448 || a2->iIndex == 1449))
			{
				for (jj = 0; jj < MAX_TRIBE_VOTE_AVATAR_NUM && strcmp(mPLAY->mTribeInfo.mTribeVoteName[mMYINFO->mUseAvatar.aTribe][jj], mMYINFO->mUseAvatar.aName); ++jj)
					;
				if (jj < MAX_TRIBE_VOTE_AVATAR_NUM)
				{
					mBASICUI->Insert1(1506);
					InitForDown();
					Off();
					return 1;
				}
			}
			break;
		}
		//if ( a2->iSort == 2 || a2->iSort == 99 )
		//{
		//    tCost = cInv[1] * int( (float)a2->iBuyCost * tFree );
		//    tCostCP = cInv[1] * a2->iBuyCost2;
		//}
		//else
		//{
		//    tCost = int( (float)a2->iBuyCost * tFree );
		//    tCostCP = a2->iBuyCost2;
		//}
		if (!CheckBuyCostFree(mMYINFO->mPresentZoneNumber, a2, cInv[1], &tCost, &tCostCP))
			goto LABEL_1236;

		//
		if (tCost < 0 || tCost > MAX_NUMBER_SIZE)
			goto LABEL_1236;
		if (tCostCP < 0 || tCostCP > MAX_NUMBER_SIZE)
			goto LABEL_1023;
		//

		if (mMYINFO->mUseAvatar.aMoney < tCost)
			goto LABEL_1236;
		if (mMYINFO->mUseAvatar.aKillOtherTribe < tCostCP)
			goto LABEL_1023;
		if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
			goto LABEL_1255;
		if (a2->iIndex == 2141 && mMAIN->mWorldIndex != 40 || a2->iIndex == 574 && mMAIN->mWorldIndex == 40)
			goto LABEL_1034;
		if (a2->iIndex == 2314)
		{
			if (mMAIN->mWorldIndex != 40)
			{
			LABEL_1034:
				mBASICUI->Insert1(2055);
				InitForDown();
				Off();
				return 1;
			}
			if (mMYINFO->unk_CE10 >= 1)
			{
				mBASICUI->Insert1(2547);
				InitForDown();
				Off();
				return 1;
			}
		}
		mPLAY->PROCESS_DATA_SEND_215(cIndex, cInv[0], cInv[1], tPage, tIndex, tX, tY);
		m01Active = 1;
		mMYINFO->mCheckSendItemPacket = 1;
		mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
		return 1;
	case 8:
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[299], uX, uY, mX, mY))
			goto LABEL_1233;
		goto LABEL_1124;
	case 9:
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[299], uX, uY, mX, mY))
			goto LABEL_1233;
		goto LABEL_1124;
	case 10:
		if (mINVENUI->PutChangeMoneyToBigMoney(mX, mY, cInv[0]))
		{
			if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
				goto LABEL_1248;
			mPLAY->PROCESS_DATA_SEND_246(0, 0, cInv[0], 0, 0, 0, 0);
			m01Active = 1;
			mMYINFO->mCheckSendItemPacket = 1;
			mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
			if (mMYINFO->mUseAvatar.aAutoState == 1)
				mCInnerAuto->bTakeItem = 1;
			result = 1;
		}
		else
		{
			if (!mINVENUI->PutTradeMoney(mX, mY, cInv[0]))
			{
				if (mNPCUI->PutStoreMoney(mX, mY, cInv[0]))
				{
					if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
					{
						mPLAY->PROCESS_DATA_SEND_226(0, 0, cInv[0], 0, 0, 0, 0);
						m01Active = 1;
						mMYINFO->mCheckSendItemPacket = 1;
						mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
						return 1;
					}
				}
				else if (mNPCUI->PutSaveMoney(mX, mY, cInv[0]) && !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
				{
					mPLAY->PROCESS_DATA_SEND_231(0, 0, cInv[0], 0, 0, 0, 0);
					m01Active = 1;
					mMYINFO->mCheckSendItemPacket = 1;
					mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
					return 1;
				}
				goto LABEL_1248;
			}
			if (mTRADEUI->mActive && (mTRADEUI->mTradeMenuState[0] || mTRADEUI->mTradeMenuState[1]))
				goto LABEL_1055;
			if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
				goto LABEL_1248;
			mPLAY->PROCESS_DATA_SEND_221(0, 0, cInv[0], 0, 0, 0, 0);
			m01Active = 1;
			mMYINFO->mCheckSendItemPacket = 1;
			mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
			if (mMYINFO->mUseAvatar.aAutoState == 1)
				mCInnerAuto->bTakeItem = 1;
			result = 1;
		}
		return result;
	case 11:
		if (!mINVENUI->PutInventoryMoney(mX, mY, cInv[0]))
			goto LABEL_1248;
		if (mTRADEUI->mActive && (mTRADEUI->mTradeMenuState[0] || mTRADEUI->mTradeMenuState[1]))
			goto LABEL_1077;
		if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
			goto LABEL_1248;
		mPLAY->PROCESS_DATA_SEND_222(0, 0, cInv[0], 0, 0, 0, 0);
		m01Active = 1;
		mMYINFO->mCheckSendItemPacket = 1;
		mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
		if (mMYINFO->mUseAvatar.aAutoState == 1)
			mCInnerAuto->bTakeItem = 1;
		return 1;
	case 12:
		a2 = mITEM->Search(cInv[0]);
		if (!a2)
			goto LABEL_1248;
		tIndex = mNPCUI->PutStoreItem1(mX, mY, cInv[0], cInv[1], cIndex);
		if (tIndex != -1)
		{
			if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
			{
				mPLAY->PROCESS_DATA_SEND_225(cPage, cIndex, cInv[1], mNPCUI->nData2, tIndex, 0, 0);
				m01Active = 1;
				mMYINFO->mCheckSendItemPacket = 1;
				mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
				return 1;
			}
			goto LABEL_1248;
		}
		mINVENUI->PutInventory1(mX, mY, cInv[0], cInv[1], &tPage, &tIndex, &tX, &tY, -1);
		if (tPage != -1 && !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
		{
			mPLAY->PROCESS_DATA_SEND_224(cPage, cIndex, cInv[1], tPage, tIndex, tX, tY);
			m01Active = 1;
			mMYINFO->mCheckSendItemPacket = 1;
			mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
			return 1;
		}
		goto LABEL_1255;
	case 13:
		if (!mINVENUI->PutInventoryMoney(mX, mY, cInv[0]) || mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
			goto LABEL_1248;
		mPLAY->PROCESS_DATA_SEND_227(0, 0, cInv[0], 0, 0, 0, 0);
		m01Active = 1;
		mMYINFO->mCheckSendItemPacket = 1;
		mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
		return 1;
	case 14:
		a2 = mITEM->Search(cInv[0]);
		if (!a2)
			goto LABEL_1248;
		tIndex = mNPCUI->PutSaveItem1(mX, mY, cInv[0], cInv[1], cIndex);
		if (tIndex != -1)
		{
			if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
			{
				mPLAY->PROCESS_DATA_SEND_230(0, cIndex, cInv[1], 0, tIndex, 0, 0);
				m01Active = 1;
				mMYINFO->mCheckSendItemPacket = 1;
				mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
				return 1;
			}
			goto LABEL_1248;
		}
		mINVENUI->PutInventory1(mX, mY, cInv[0], cInv[1], &tPage, &tIndex, &tX, &tY, -1);
		if (tPage != -1 && !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
		{
			mPLAY->PROCESS_DATA_SEND_229(0, cIndex, cInv[1], tPage, tIndex, tX, tY);
			m01Active = 1;
			mMYINFO->mCheckSendItemPacket = 1;
			mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
			return 1;
		}
		goto LABEL_1255;
	case 15:
		if (!mINVENUI->PutInventoryMoney(mX, mY, cInv[0]) || mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
			goto LABEL_1248;
		mPLAY->PROCESS_DATA_SEND_232(0, 0, cInv[0], 0, 0, 0, 0);
		m01Active = 1;
		mMYINFO->mCheckSendItemPacket = 1;
		mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
		return 1;
	case 16:
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[299], uX, uY, mX, mY))
			goto LABEL_1233;
		goto LABEL_1124;
	case 17:
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[299], uX, uY, mX, mY))
			goto LABEL_1233;
	LABEL_1124:
		mMYINFO->mUseAvatar.aInventory[cPage][cIndex][0] = cInv[0];
		mMYINFO->mUseAvatar.aInventory[cPage][cIndex][1] = cInv[1];
		mMYINFO->mUseAvatar.aInventory[cPage][cIndex][2] = cInv[2];
		mMYINFO->mUseAvatar.aInventory[cPage][cIndex][3] += cInv[3];
		mMYINFO->mUseAvatar.aInventory[cPage][cIndex][4] = cInv[4];
		mMYINFO->mUseAvatar.aInventory[cPage][cIndex][5] = cInv[5];
		mMYINFO->mUseAvatar.aInvenSocket[cPage][cIndex][0] = cInvSock[0];
		mMYINFO->mUseAvatar.aInvenSocket[cPage][cIndex][1] = cInvSock[1];
		mMYINFO->mUseAvatar.aInvenSocket[cPage][cIndex][2] = cInvSock[2];
		goto LABEL_1232;
	case 18:
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[299], uX, uY, mX, mY))
			goto LABEL_1233;
		goto LABEL_1231;
	case 19:
		mINVENUI->PutInventory1(mX, mY, cInv[0], cInv[3], &tPage, &tIndex, &tX, &tY, -1);
		if (tPage == -1)
			goto LABEL_1255;
		if (mMYINFO->mUseAvatar.aMoney < mPSHOPUI->mPSHOP.mItemInfo[cPage][cIndex][4])
			goto LABEL_1236;
		if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
			goto LABEL_1255;
		mTRANSFER->T_BUY_PSHOP_SEND(mPSHOPUI->mPSHOP.mUniqueNumber, mPSHOPUI->mAvatarName, cPage, cIndex, cInv[3], tPage, tIndex, tX, tY);
		m01Active = 1;
		mMYINFO->mCheckSendItemPacket = 1;
		mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
		return 1;
	case 20:
		tIndex = mSKILLUI->GetContinueSkillIndex(mX, mY);
		if (tIndex == -1 || mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
			goto LABEL_1248;
		if (!mSKILLUI->CheckAbleContinueSkill(cInv[0], cInv[1]))
		{
		LABEL_892:
			mBASICUI->Insert1(1652);
			InitForDown();
			Off();
			return 1;
		}
		v196 = 0;
		while (TRUE)
		{
			if (v196 >= MAX_AUTO_BUFF_SKILL_NUM)
			{
				mMYINFO->mUseAvatar.aAutoBuffSkill[tIndex][0] = cInv[0];
				mMYINFO->mUseAvatar.aAutoBuffSkill[tIndex][1] = cInv[1];
				goto LABEL_1248;
			}
			if (mMYINFO->mUseAvatar.aAutoBuffSkill[v196][0] != cInv[0])
			{
				++v196;
				continue;
			}
			break;
		}
	LABEL_896:
		mBASICUI->Insert1(1655);
		InitForDown();
		Off();
		return 1;
	case 21:
		a2 = mITEM->Search(cInv[0]);
		if (!a2)
			goto LABEL_1248;
		mINVENUI->PutInventory1(mX, mY, cInv[0], cInv[1], &tPage, &tIndex, &tX, &tY, -1);
		if (tPage == -1)
			goto LABEL_1255;
		//if ( a2->iSort == 2 || a2->iSort == 99 )
		//{
		//    tCost = cInv[1] * a2->iBuyCost;
		//    tCostCP = cInv[1] * a2->iBuyCost2;
		//}
		//else
		//{
		//    tCost = a2->iBuyCost;
		//    tCostCP = a2->iBuyCost2;
		//}
		if (!CheckBuyCost(a2, cInv[1], &tCost, &tCostCP))
			goto LABEL_1236;

		//
		if (tCost < 0 || tCost > MAX_NUMBER_SIZE)
			goto LABEL_1236;
		if (tCostCP < 0 || tCostCP > MAX_NUMBER_SIZE)
			goto LABEL_1023;
		//
		if (mMYINFO->mUseAvatar.aMoney < tCost)
			goto LABEL_1236;
		if (mMYINFO->mUseAvatar.aKillOtherTribe < tCostCP)
		{
		LABEL_1023:
			mBASICUI->Insert1(1414);
			InitForDown();
			Off();
			return 1;
		}
		if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
			goto LABEL_1255;
		mPLAY->PROCESS_DATA_SEND_239(cIndex, cInv[0], cInv[1], tPage, tIndex, tX, tY);
		m01Active = 1;
		mMYINFO->mCheckSendItemPacket = 1;
		mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
		return 1;
	case 22:
		tIndex = mCInnerAuto->IsOnSkillBox(mX, mY);
		if (tIndex < 0)
			goto LABEL_1232;
		if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket || tIndex > 1 && mMYINFO->mUseAvatar.aAutoBuffTime <= 0)
			goto LABEL_1248;
		mCInnerAuto->SetBuffSkill(tIndex, cInv[0], cInv[1]);
		Off();
		return 1;
	case 23:
		if (mINVENUI->PutChangeBigMoneyToMoney(mX, mY, cInv[0]))
		{
			if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
				goto LABEL_1248;
			mPLAY->PROCESS_DATA_SEND_247(0, 0, cInv[0], 0, 0, 0, 0);
			m01Active = 1;
			mMYINFO->mCheckSendItemPacket = 1;
			mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
			if (mMYINFO->mUseAvatar.aAutoState == 1)
				mCInnerAuto->bTakeItem = 1;
			return 1;
		}
		if (mINVENUI->PutBigTradeMoney(mX, mY, cInv[0]))
		{
			if (mTRADEUI->mActive && (mTRADEUI->mTradeMenuState[0] || mTRADEUI->mTradeMenuState[1]))
			{
			LABEL_1055:
				mBASICUI->Insert1(736);
				InitForDown();
				Off();
				return 1;
			}
			if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
			{
				mPLAY->PROCESS_DATA_SEND_240(0, 0, cInv[0], 0, 0, 0, 0);
				m01Active = 1;
				mMYINFO->mCheckSendItemPacket = 1;
				mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
				if (mMYINFO->mUseAvatar.aAutoState == 1)
					mCInnerAuto->bTakeItem = 1;
				return 1;
			}
		}
		else if (mNPCUI->PutBigStoreMoney(mX, mY, cInv[0]))
		{
			if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
			{
				mPLAY->PROCESS_DATA_SEND_241(0, 0, cInv[0], 0, 0, 0, 0);
				m01Active = 1;
				mMYINFO->mCheckSendItemPacket = 1;
				mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
				return 1;
			}
		}
		else if (mNPCUI->PutBigSaveMoney(mX, mY, cInv[0]) && !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
		{
			mPLAY->PROCESS_DATA_SEND_242(0, 0, cInv[0], 0, 0, 0, 0);
			m01Active = 1;
			mMYINFO->mCheckSendItemPacket = 1;
			mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
			return 1;
		}
		goto LABEL_1248;
	case 24:
		if (!mINVENUI->PutBigInventoryMoney(mX, mY, cInv[0]))
			goto LABEL_1248;
		if (mTRADEUI->mActive && (mTRADEUI->mTradeMenuState[0] || mTRADEUI->mTradeMenuState[1]))
		{
		LABEL_1077:
			mBASICUI->Insert1(737);
			InitForDown();
			Off();
			return 1;
		}
		if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
			goto LABEL_1248;
		mPLAY->PROCESS_DATA_SEND_243(0, 0, cInv[0], 0, 0, 0, 0);
		m01Active = 1;
		mMYINFO->mCheckSendItemPacket = 1;
		mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
		if (mMYINFO->mUseAvatar.aAutoState == 1)
			mCInnerAuto->bTakeItem = 1;
		return 1;
	case 25:
		if (!mINVENUI->PutBigInventoryMoney(mX, mY, cInv[0]) || mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
			goto LABEL_1248;
		mPLAY->PROCESS_DATA_SEND_244(0, 0, cInv[0], 0, 0, 0, 0);
		m01Active = 1;
		mMYINFO->mCheckSendItemPacket = 1;
		mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
		return 1;
	case 26:
		if (!mINVENUI->PutBigInventoryMoney(mX, mY, cInv[0]) || mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
			goto LABEL_1248;
		mPLAY->PROCESS_DATA_SEND_245(0, 0, cInv[0], 0, 0, 0, 0);
		m01Active = 1;
		mMYINFO->mCheckSendItemPacket = 1;
		mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
		return 1;
	case 27:
		if (cInv[1] > -1)
		{
			mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[299], uX, uY, mX, mY))
				goto LABEL_1231;
			goto LABEL_1233;
		}
		mINVENUI->PutInventory1(mX, mY, cInv[0], cInv[3], &tPage, &tIndex, &tX, &tY, -1);
		if (tPage != -1 && !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
		{
			tValue[0] = cInv[3];
			tValue[1] = cInv[4];
			tValue[2] = cInv[5];
			tValue[3] = mPShopItemValue;
			tValue[4] = cInvSock[0];
			tValue[5] = cInvSock[1];
			tValue[6] = cInvSock[2];
			mTRANSFER->T_SET_DEPUTY_PSHOP_SEND(1, mPSHOPUI->mAvatarName, cPage, cIndex, cInv[0], tPage, tIndex, tX, tY, tValue);
			m01Active = 1;
			mMYINFO->mCheckSendItemPacket = 1;
			mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
			return 1;
		}
		goto LABEL_1255;
	case 28:
		if (cInv[1] > -1)
		{
			mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[299], uX, uY, mX, mY))
			{
			LABEL_1231:
				mMYINFO->mUseAvatar.aInventory[cX][cY][0] = cInv[0];
				mMYINFO->mUseAvatar.aInventory[cX][cY][1] = cInv[1];
				mMYINFO->mUseAvatar.aInventory[cX][cY][2] = cInv[2];
				mMYINFO->mUseAvatar.aInventory[cX][cY][3] = cInv[3];
				mMYINFO->mUseAvatar.aInventory[cX][cY][4] = cInv[4];
				mMYINFO->mUseAvatar.aInventory[cX][cY][5] = cInv[5];
				mMYINFO->mUseAvatar.aInvenSocket[cX][cY][0] = cInvSock[0];
				mMYINFO->mUseAvatar.aInvenSocket[cX][cY][1] = cInvSock[1];
				mMYINFO->mUseAvatar.aInvenSocket[cX][cY][2] = cInvSock[2];
			}
			else
			{
			LABEL_1233:
				InitForDown();
			}
		LABEL_1232:
			Off();
			return 1;
		}
		mINVENUI->PutInventory1(mX, mY, cInv[0], cInv[3], &tPage, &tIndex, &tX, &tY, -1);
		if (tPage == -1)
			goto LABEL_1255;
		if (mMYINFO->mUseAvatar.aMoney < mPSHOPUI->mPSHOP.mItemInfo[cPage][cIndex][4])
		{
		LABEL_1236:
			mBASICUI->Insert1(214);
			InitForDown();
			Off();
			return 1;
		}
		if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
		{
			v194[0] = cInv[3];
			v194[1] = cInv[4];
			v194[2] = cInv[5];
			v194[3] = mPShopItemValue;
			v194[4] = cInvSock[0];
			v194[5] = cInvSock[1];
			v194[6] = cInvSock[2];
			mTRANSFER->T_SET_DEPUTY_PSHOP_SEND(2, mPSHOPUI->mAvatarName, cPage, cIndex, cInv[0], tPage, tIndex, tX, tY, v194);
			m01Active = 1;
			mMYINFO->mCheckSendItemPacket = 1;
			mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
			return 1;
		}
		goto LABEL_1255;
	case 29:
		a2 = mITEM->Search(cInv[0]);
		if (!a2)
			goto LABEL_1248;
		tIndex = mINVENUI->PutPatBag1(mX, mY, cInv[0], cIndex);
		if (tIndex == -1)
		{
			mINVENUI->PutInventory1(mX, mY, cInv[0], 0, &tPage, &tIndex, &tX, &tY, -1);
			if (tPage == -1 || mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
			{
			LABEL_1255:
				InitForDown();
				Off();
				result = 1;
			}
			else
			{
				mPLAY->PROCESS_DATA_SEND_255(0, cIndex, tPage, tIndex, tX, tY);
				m01Active = 1;
				mMYINFO->mCheckSendItemPacket = 1;
				mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
				if (mMYINFO->mUseAvatar.aAutoState == 1)
					mCInnerAuto->bTakeItem = 1;
				result = 1;
			}
		}
		else if (mMYINFO->mUseAvatar.aPetBag[tIndex] > 0 || mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
		{
		LABEL_1248:
			InitForDown();
			Off();
			result = 1;
		}
		else
		{
			mPLAY->PROCESS_DATA_SEND_256(0, cIndex, 0, tIndex, 0, 0);
			m01Active = 1;
			mMYINFO->mCheckSendItemPacket = 1;
			mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
			if (mMYINFO->mUseAvatar.aAutoState == 1)
				mCInnerAuto->bTakeItem = 1;
			result = 1;
		}
		return result;
	default:
		return 1;
	}
}

BOOL CHOICEUI::RBUTTONDOWN(int mX, int mY)
{
	return mActive;
}

BOOL CHOICEUI::RBUTTONUP(int mX, int mY)
{
	return mActive;
}

BOOL CHOICEUI::KEYBOARD(void)
{
	BOOL result;
	DWORD i;
	int j;
	char v4;

	if (!mActive)
		return 0;
	if (!cActive)
		return 1;
	if (mEDITBOX->mDataIndex)
		return 1;
	for (i = 0; i < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[i].dwData & 0x80) == 0; ++i)
		;
	if (i == mGXD->mKeyboardBufferedDataNum)
		return 1;
	switch (mGXD->mKeyboardBufferedData[i].dwOfs)
	{
	case DIK_1:
	case DIK_NUMPAD1:
		v4 = '1';
		goto LABEL_29;
	case DIK_2:
	case DIK_NUMPAD2:
		v4 = '2';
		goto LABEL_29;
	case DIK_3:
	case DIK_NUMPAD3:
		v4 = '3';
		goto LABEL_29;
	case DIK_4:
	case DIK_NUMPAD4:
		v4 = '4';
		goto LABEL_29;
	case DIK_5:
	case DIK_NUMPAD5:
		v4 = '5';
		goto LABEL_29;
	case DIK_6:
	case DIK_NUMPAD6:
		v4 = '6';
		goto LABEL_29;
	case DIK_7:
	case DIK_NUMPAD7:
		v4 = '7';
		goto LABEL_29;
	case DIK_8:
	case DIK_NUMPAD8:
		v4 = '8';
		goto LABEL_29;
	case DIK_9:
	case DIK_NUMPAD9:
		v4 = '9';
		goto LABEL_29;
	case DIK_0:
	case DIK_NUMPAD0:
		if (cTextCount)
		{
			v4 = '0';
		LABEL_29:
			if (cTextCount == 9)
			{
				cTextInput[0] = '1';
				for (j = 1; j < 10; ++j)
					cTextInput[j] = '0';
				cTextInput[++cTextCount] = 0;
			}
			if (cTextCount != 10)
			{
				cTextInput[cTextCount++] = v4;
				cTextInput[cTextCount] = 0;
			}
			result = 1;
		}
		else
		{
			result = 1;
		}
		break;
	case DIK_BACK:
		if (cTextCount)
			cTextInput[--cTextCount] = 0;
		return 1;
	default:
		return 1;
	}
	return result;
}

void CHOICEUI::Draw(int mX, int mY)
{
	ITEM_INFO* v66 = NULL;
	SKILL_INFO* v84 = NULL;
	int tColorNumber;
	char tString[1000];
	int tDataNumber2D;
	int tMoneyNumber;
	BOOL tDrawSilver = FALSE;
	BOOL tDrawActivity = FALSE;
	BOOL tDrawQuantity = FALSE;

	if (!mActive)
		return;

	mPOINTER->Set(0);
	if (cActive)
	{
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[305], cX, cY);
		if (cTextCount > 0)
		{
			tMoneyNumber = atoi(cTextInput);
			mUTIL->ChangeMoneyToString(tMoneyNumber, tString, &tColorNumber);
			mUTIL->DrawFont2D(tString, (cX + 86) - mUTIL->ReturnStringLength(tString), (cY + 10), tColorNumber);
		}
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], cX + 87, cY + 10);
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[28], cX + 15, cY + 40, mX, mY))
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[28], cX + 15, cY + 40);
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[1832], cX - 54, cY - 38);
		}
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[306], cX + 57, cY + 40, mX, mY))
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[306], cX + 57, cY + 40);
		return;
	}

	if (mINVENUI->mActive)
	{
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2402], uX + 30, uY + 173, mX, mY))
		{
			if (mCheck1)
			{
				if (!mCheck2 && mApp->hPresentElapsedSeconds - mCheckTime > 1.0f)
				{
					mCheck1 = 0;
					if (mINVENUI->uIndex == 1)
					{
						GSOUND::Play(&mGDATA->mSOUND_05[290], 0, 100, 1);
						mINVENUI->uIndex = 0;
					}
				}
			}
			else if (mINVENUI->uIndex == 1)
			{
				mCheck1 = 1;
				mCheck2 = 0;
				mCheckTime = mApp->hPresentElapsedSeconds;
			}
		}
		else if (mCheck1 && !mCheck2)
		{
			mCheck1 = 0;
		}
		if (mMYINFO->mUseAvatar.aInventoryDate > 0)
		{
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2403], uX + 80, uY + 173, mX, mY))
			{
				if (mCheck1)
				{
					if (mCheck2 == 1 && mApp->hPresentElapsedSeconds - mCheckTime > 1.0f)
					{
						mCheck1 = 0;
						if (!mINVENUI->uIndex)
						{
							GSOUND::Play(&mGDATA->mSOUND_05[290], 0, 100, 1);
							mINVENUI->uIndex = 1;
						}
					}
				}
				else if (!mINVENUI->uIndex)
				{
					mCheck1 = 1;
					mCheck2 = 1;
					mCheckTime = mApp->hPresentElapsedSeconds;
				}
			}
			else if (mCheck1 && mCheck2 == 1)
			{
				mCheck1 = 0;
			}
		}
	}
	switch (cType)
	{
	case 1:
		v66 = mITEM->Search(cInv[0]);
		tDrawQuantity = TRUE;
		break;
	case 2:
		v66 = mITEM->Search(cInv[0]);
		break;
	case 3:
	case 20:
	case 22:
		v84 = mSKILL->Search(cInv[0]);
		if (v84)
			goto LABEL_48;
		return;
	case 4:
		goto LABEL_49;
	case 5:
		switch (cInv[2])
		{
		case 1:
			v84 = mSKILL->Search(cInv[0]);
			if (v84)
			{
			LABEL_48:
				tDataNumber2D = v84->sDataNumber2D + 1;
				GIMAGE2D::Display(&mGDATA->mUI_ICON[tDataNumber2D], mX - GIMAGE2D::GetXSize(&mGDATA->mUI_ICON[tDataNumber2D]) / 2, mY - GIMAGE2D::GetYSize(&mGDATA->mUI_ICON[tDataNumber2D]) / 2);
			}
			return;
		case 2:
		LABEL_49:
			tDataNumber2D = mSKILLUI->ReturnEmoticonImageIndex(cInv[0]) + 2;
			GIMAGE2D::Display(&mGDATA->mUI_ICON[tDataNumber2D], mX - GIMAGE2D::GetXSize(&mGDATA->mUI_ICON[tDataNumber2D]) / 2, mY - GIMAGE2D::GetYSize(&mGDATA->mUI_ICON[tDataNumber2D]) / 2);
			return;
		case 3:
			v66 = mITEM->Search(cInv[0]);
			tDrawActivity = TRUE;
			break;
		default: return;
		}
		break;
	case 6:
		v66 = mITEM->Search(cInv[0]);
		tDrawActivity = TRUE;
		break;
	case 7:
	case 21:
		v66 = mITEM->Search(cInv[0]);
		tDrawActivity = TRUE;
		break;
	case 8:
		v66 = mITEM->Search(cInv[0]);
		tDrawQuantity = TRUE;
		break;
	case 9:
		v66 = mITEM->Search(cInv[0]);
		tDrawQuantity = TRUE;
		break;
	case 10:
		v66 = mITEM->Search(1);
		tDrawSilver = TRUE;
		break;
	case 11:
	case 13:
	case 15:
		v66 = mITEM->Search(1);
		tDrawSilver = TRUE;
		break;
	case 12:
		v66 = mITEM->Search(cInv[0]);
		tDrawActivity = TRUE;
		break;
	case 14:
		v66 = mITEM->Search(cInv[0]);
		tDrawActivity = TRUE;
		break;
	case 16:
		v66 = mITEM->Search(cInv[0]);
		tDrawQuantity = TRUE;
		break;
	case 17:
		v66 = mITEM->Search(cInv[0]);
		tDrawQuantity = TRUE;
		break;
	case 18:
		v66 = mITEM->Search(cInv[0]);
		tDrawQuantity = TRUE;
		break;
	case 19:
		v66 = mITEM->Search(cInv[0]);
		tDrawQuantity = TRUE;
		break;
	case 23:
	case 24:
	case 25:
	case 26:
		tDataNumber2D = 3473;
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[tDataNumber2D], mX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[tDataNumber2D]) / 2, mY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[tDataNumber2D]) / 2);
		sprintf(tString, "%d", cInv[0]);
		mUTIL->DrawFont2D(tString, mX - mUTIL->ReturnStringLength(tString) / 2, mY - 20, 1);
		return;
	case 27:
	case 28:
		v66 = mITEM->Search(cInv[0]);
		tDrawQuantity = TRUE;
		break;
	case 29:
		v66 = mITEM->Search(cInv[0]);
		break;
	case 30:
		v66 = mITEM->Search(cInv[0]);
		tDrawQuantity = TRUE;
		break;
	case 31:
		tDrawQuantity = TRUE;
		break;
	}

	if (v66)
	{
		tDataNumber2D = v66->iDataNumber2D - 1;
		Img2::Display(tDataNumber2D, mX - Img2::GetXSize(tDataNumber2D) / 2, mY - Img2::GetYSize(tDataNumber2D) / 2);

		if (tDrawActivity)
		{
			if ((v66->iSort == 1 || v66->iSort == 2
#ifdef USE_MATS_999
				|| v66->iSort == 99
#endif
				) && cInv[1] > 0)
			{
				sprintf(tString, "%d", cInv[1]);
				mUTIL->DrawFont2D(tString, mX - mUTIL->ReturnStringLength(tString) / 2, mY - 20, 1);
			}
		}
		if (tDrawQuantity)
		{
			if ((v66->iSort == 1 || v66->iSort == 2
#ifdef USE_MATS_999
				|| v66->iSort == 99
#endif
				) && cInv[3] > 0)
			{
				sprintf(tString, "%d", cInv[3]);
				mUTIL->DrawFont2D(tString, mX - mUTIL->ReturnStringLength(tString) / 2, mY - 20, 1);
			}
		}
		if (tDrawSilver)
		{
			sprintf(tString, "%d", cInv[0]);
			mUTIL->DrawFont2D(tString, mX - mUTIL->ReturnStringLength(tString) / 2, mY - 20, 1);
		}
	}
}

BOOL CHOICEUI::DrawForRollover(int mX, int mY)
{
	return mActive;
}

#pragma endregion CHOICEUI
