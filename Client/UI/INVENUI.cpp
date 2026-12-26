#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#pragma region INVENUI
BOOL INVENUI::Init(void)
{
	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	uEquipOffset[0].uX = uX + 57;
	uEquipOffset[0].uY = uY + 86;
	uEquipOffset[0].mX = uX + 81;
	uEquipOffset[0].mY = uY + 110;
	equipPart[0] = 2;
	uEquipOffset[1].uX = uX + 193;
	uEquipOffset[1].uY = uY + 60;
	uEquipOffset[1].mX = uX + 243;
	uEquipOffset[1].mY = uY + 110;
	equipPart[1] = 3;
	uEquipOffset[2].uX = uX + 139;
	uEquipOffset[2].uY = uY + 60;
	uEquipOffset[2].mX = uX + 189;
	uEquipOffset[2].mY = uY + 110;
	equipPart[2] = 4;
	uEquipOffset[3].uX = uX + 85;
	uEquipOffset[3].uY = uY + 115;
	uEquipOffset[3].mX = uX + 135;
	uEquipOffset[3].mY = uY + 165;
	equipPart[3] = 5;
	uEquipOffset[4].uX = uX + 57;
	uEquipOffset[4].uY = uY + 60;
	uEquipOffset[4].mX = uX + 81;
	uEquipOffset[4].mY = uY + 84;
	equipPart[4] = 6;
	uEquipOffset[5].uX = uX + 139;
	uEquipOffset[5].uY = uY + 115;
	uEquipOffset[5].mX = uX + 189;
	uEquipOffset[5].mY = uY + 165;
	equipPart[5] = 7;
	uEquipOffset[6].uX = 0;
	uEquipOffset[6].uY = 0;
	uEquipOffset[6].mX = 0;
	uEquipOffset[6].mY = 0;
	equipPart[6] = 99;
	uEquipOffset[7].uX = uX + 85;
	uEquipOffset[7].uY = uY + 60;
	uEquipOffset[7].mX = uX + 135;
	uEquipOffset[7].mY = uY + 110;
	equipPart[7] = 9;
	uEquipOffset[8].uX = uX + 193;
	uEquipOffset[8].uY = uY + 115;
	uEquipOffset[8].mX = uX + 243;
	uEquipOffset[8].mY = uY + 165;
	equipPart[8] = 10;
	uEquipOffset[9].uX = uX + 34;
	uEquipOffset[9].uY = uY + 87;
	uEquipOffset[9].mX = uX + 84;
	uEquipOffset[9].mY = uY + 137;
	equipPart[9] = 11;
	uEquipOffset[10].uX = uX + 86;
	uEquipOffset[10].uY = uY + 87;
	uEquipOffset[10].mX = uX + 136;
	uEquipOffset[10].mY = uY + 137;
	equipPart[10] = 12;
	uEquipOffset[11].uX = uX + 138;
	uEquipOffset[11].uY = uY + 87;
	uEquipOffset[11].mX = uX + 188;
	uEquipOffset[11].mY = uY + 137;
	equipPart[11] = 13;
	uEquipOffset[12].uX = uX + 190;
	uEquipOffset[12].uY = uY + 87;
	uEquipOffset[12].mX = uX + 240;
	uEquipOffset[12].mY = uY + 137;
	equipPart[12] = 14;
	/*mInvCfg[0] = 2;
	mInvCfg[1] = 3;
	mInvCfg[2] = 4;
	mInvCfg[3] = 5;
	mInvCfg[4] = 6;
	mInvCfg[5] = 7;
	mInvCfg[6] = 99;
	mInvCfg[7] = 9;
	mInvCfg[8] = 10;
	mInvCfg[9] = 11;
	mInvCfg[10] = 12;
	mInvCfg[11] = 13;
	mInvCfg[12] = 14;
	mInvCfg[13] = 1;
	mInvCfg[14] = 2;
	mInvCfg[15] = 3;
	mInvCfg[16] = 4;
	mInvCfg[17] = 40;
	mInvCfg[18] = 43;
	mInvCfg[19] = 56;
	mInvCfg[20] = 38;
	mInvCfg[21] = 55;
	mInvCfg[22] = 89;
	//mInvCfg[23] = 75;
	//mInvCfg[24] = 90;
	//mInvCfg[25] = 201;
	mInvCfg[23] = 0;
	mInvCfg[24] = 37;
	mInvCfg[25] = 124;
	mInvCfg[26] = 6;
	mInvCfg[27] = 7;
	mInvCfg[28] = 8;
	mInvCfg[29] = 9;
	mInvCfg[30] = 41;
	mInvCfg[31] = 44;
	mInvCfg[32] = 57;
	mInvCfg[33] = 38;
	mInvCfg[34] = 55;
	mInvCfg[35] = 89;
	//mInvCfg[36] = 75;
	//mInvCfg[37] = 90;
	//mInvCfg[38] = 201;
	mInvCfg[36] = 0;
	mInvCfg[37] = 37;
	mInvCfg[38] = 124;
	mInvCfg[39] = 11;
	mInvCfg[40] = 12;
	mInvCfg[41] = 13;
	mInvCfg[42] = 14;
	mInvCfg[43] = 42;
	mInvCfg[44] = 45;
	mInvCfg[45] = 58;
	mInvCfg[46] = 38;
	mInvCfg[47] = 55;
	mInvCfg[48] = 89;
	//mInvCfg[49] = 75;
	//mInvCfg[50] = 90;
	//mInvCfg[51] = 201;
	mInvCfg[49] = 0;
	mInvCfg[50] = 37;
	mInvCfg[51] = 124;
	mInvCfg[52] = 140;
	mInvCfg[53] = 141;
	mInvCfg[54] = 142;
	mInvCfg[55] = 143;
	mInvCfg[56] = 0;
	mInvCfg[57] = 0;
	mInvCfg[58] = 0;
	mInvCfg[59] = 38;
	mInvCfg[60] = 55;
	mInvCfg[61] = 89;
	//mInvCfg[62] = 75;
	//mInvCfg[63] = 90;
	//mInvCfg[64] = 201;
	mInvCfg[62] = 0;
	mInvCfg[63] = 37;
	mInvCfg[64] = 124;
	mInvCfg[65] = 46;
	mInvCfg[66] = 16;
	mInvCfg[67] = 17;
	mInvCfg[68] = 18;
	mInvCfg[69] = 62;
	mInvCfg[70] = 63;
	mInvCfg[71] = 64;
	mInvCfg[72] = 59;
	mInvCfg[73] = 76;
	mInvCfg[74] = 80;
	mInvCfg[75] = 91;
	mInvCfg[76] = 95;
	mInvCfg[77] = 202;
	mInvCfg[78] = 206;
	mInvCfg[79] = 47;
	mInvCfg[80] = 22;
	mInvCfg[81] = 23;
	mInvCfg[82] = 24;
	mInvCfg[83] = 65;
	mInvCfg[84] = 66;
	mInvCfg[85] = 67;
	mInvCfg[86] = 60;
	mInvCfg[87] = 77;
	mInvCfg[88] = 81;
	mInvCfg[89] = 92;
	mInvCfg[90] = 96;
	mInvCfg[91] = 203;
	mInvCfg[92] = 207;
	mInvCfg[93] = 48;
	mInvCfg[94] = 28;
	mInvCfg[95] = 29;
	mInvCfg[96] = 30;
	mInvCfg[97] = 68;
	mInvCfg[98] = 69;
	mInvCfg[99] = 70;
	mInvCfg[100] = 61;
	mInvCfg[101] = 78;
	mInvCfg[102] = 82;
	mInvCfg[103] = 93;
	mInvCfg[104] = 97;
	mInvCfg[105] = 204;
	mInvCfg[106] = 208;
	mInvCfg[107] = 79;
	mInvCfg[108] = 83;
	mInvCfg[109] = 94;
	mInvCfg[110] = 98;
	mInvCfg[111] = 205;
	mInvCfg[112] = 209;
	mInvCfg[113] = 0;
	mInvCfg[114] = 0;
	mInvCfg[115] = 0;
	mInvCfg[116] = 0;
	mInvCfg[117] = 0;
	mInvCfg[118] = 0;
	mInvCfg[119] = 0;
	mInvCfg[120] = 0;*/


	for (int i = 0; i < ARRAYSIZE(mTeleportScroll); i++)
		for (int j = 0; j < ARRAYSIZE(mTeleportScroll[0]); j++)
			mTeleportScroll[i][j] = 0;
	for (int i = 0; i < ARRAYSIZE(mDungeonScroll); i++)
		for (int j = 0; j < ARRAYSIZE(mDungeonScroll[0]); j++)
			mDungeonScroll[i][j] = 0;

	mTeleportScroll[0][0] = 1;
	mTeleportScroll[0][1] = 2;
	mTeleportScroll[0][2] = 3;
	mTeleportScroll[0][3] = 4;
	mTeleportScroll[0][4] = 40;
	mTeleportScroll[0][5] = 43;
	mTeleportScroll[0][6] = 56;
	mTeleportScroll[0][7] = 38;
	mTeleportScroll[0][8] = 55;
	mTeleportScroll[0][9] = 89;
	mTeleportScroll[0][10] = 344;
	mTeleportScroll[0][11] = 37;
	mTeleportScroll[0][12] = 124;
	//mTeleportScroll[0][13] = 52;

	mTeleportScroll[1][0] = 6;
	mTeleportScroll[1][1] = 7;
	mTeleportScroll[1][2] = 8;
	mTeleportScroll[1][3] = 9;
	mTeleportScroll[1][4] = 41;
	mTeleportScroll[1][5] = 44;
	mTeleportScroll[1][6] = 57;
	mTeleportScroll[1][7] = 38;
	mTeleportScroll[1][8] = 55;
	mTeleportScroll[1][9] = 89;
	mTeleportScroll[1][10] = 344;
	mTeleportScroll[1][11] = 37;
	mTeleportScroll[1][12] = 124;
	//mTeleportScroll[1][13] = 52;

	mTeleportScroll[2][0] = 11;
	mTeleportScroll[2][1] = 12;
	mTeleportScroll[2][2] = 13;
	mTeleportScroll[2][3] = 14;
	mTeleportScroll[2][4] = 42;
	mTeleportScroll[2][5] = 45;
	mTeleportScroll[2][6] = 58;
	mTeleportScroll[2][7] = 38;
	mTeleportScroll[2][8] = 55;
	mTeleportScroll[2][9] = 89;
	mTeleportScroll[2][10] = 344;
	mTeleportScroll[2][11] = 37;
	mTeleportScroll[2][12] = 124;
	//mTeleportScroll[2][13] = 52;

	mTeleportScroll[3][0] = 140;
	mTeleportScroll[3][1] = 141;
	mTeleportScroll[3][2] = 142;
	mTeleportScroll[3][3] = 143;
	mTeleportScroll[3][4] = 0;
	mTeleportScroll[3][5] = 0;
	mTeleportScroll[3][6] = 0;
	mTeleportScroll[3][7] = 38;
	mTeleportScroll[3][8] = 55;
	mTeleportScroll[3][9] = 89;
	mTeleportScroll[3][10] = 344;
	mTeleportScroll[3][11] = 37;
	mTeleportScroll[3][12] = 124;
	//mTeleportScroll[3][13] = 52;

	mDungeonScroll[0][0] = 46;
	mDungeonScroll[0][1] = 16;
	mDungeonScroll[0][2] = 17;
	mDungeonScroll[0][3] = 18;
	mDungeonScroll[0][4] = 62;
	mDungeonScroll[0][5] = 63;
	mDungeonScroll[0][6] = 64;
	mDungeonScroll[0][7] = 59;
#ifdef __GOD__
	mDungeonScroll[0][8] = 76;
	mDungeonScroll[0][9] = 80;
	mDungeonScroll[0][10] = 91;
	mDungeonScroll[0][11] = 95;
	mDungeonScroll[0][12] = 202;
	mDungeonScroll[0][13] = 206;
#endif

	mDungeonScroll[1][0] = 47;
	mDungeonScroll[1][1] = 22;
	mDungeonScroll[1][2] = 23;
	mDungeonScroll[1][3] = 24;
	mDungeonScroll[1][4] = 65;
	mDungeonScroll[1][5] = 66;
	mDungeonScroll[1][6] = 67;
	mDungeonScroll[1][7] = 60;
#ifdef __GOD__
	mDungeonScroll[1][8] = 77;
	mDungeonScroll[1][9] = 81;
	mDungeonScroll[1][10] = 92;
	mDungeonScroll[1][11] = 96;
	mDungeonScroll[1][12] = 203;
	mDungeonScroll[1][13] = 207;
#endif

	mDungeonScroll[2][0] = 48;
	mDungeonScroll[2][1] = 28;
	mDungeonScroll[2][2] = 29;
	mDungeonScroll[2][3] = 30;
	mDungeonScroll[2][4] = 68;
	mDungeonScroll[2][5] = 69;
	mDungeonScroll[2][6] = 70;
	mDungeonScroll[2][7] = 61;

#ifdef __GOD__
	mDungeonScroll[2][8] = 78;
	mDungeonScroll[2][9] = 82;
	mDungeonScroll[2][10] = 93;
	mDungeonScroll[2][11] = 97;
	mDungeonScroll[2][12] = 204;
	mDungeonScroll[2][13] = 208;
#endif

#ifdef __GOD__
	mDungeonScroll[3][0] = 79;
	mDungeonScroll[3][1] = 83;
	mDungeonScroll[3][2] = 94;
	mDungeonScroll[3][3] = 98;
	mDungeonScroll[3][4] = 205;
	mDungeonScroll[3][5] = 209;
#endif

	mActive = 0;
	return 1;
}

void INVENUI::Free(void)
{
}

void INVENUI::InitForEnterZone(void)
{
	mActive = 0;
}

void INVENUI::Set()
{
	int i;

	mActive = 1;
	for (i = 0; i < 50; i++)
		bIsClick[i] = 0;
	uType = 1;
	uSubType = 1;
	uIndex = 0;
	mIsOpenPetBag = 0;
	mIsOpenRune = 0;
	mPetBagPage = 0;
}

void INVENUI::Off()
{
	if (mActive)
		mActive = 0;
}

#if defined(USE_ITEM_LINK_V2)
int CheckInItemLink(char* tString, ITEM_INFO* tITEM_INFO, int sX, int sY, int mX, int mY)
{
	int editIdx = 0;
	if (tITEM_INFO)
	{
		if (Img2::CheckIn(tITEM_INFO->iDataNumber2D - 1, sX, sY, mX, mY))
		{
			//mEDITBOX->Set(0);
			if (mTRIBENOTICEUI->mActive)
			{
				//editIdx = 15;
				//mEDITBOX->Set(editIdx+1);
				//if ( GetWindowTextA( mEDITBOX->mDATA[0], tString, 1000 ) )
				//{
				//    goto LABEL_CITEM_LINK;
				//}
				return -1;
			}
			else if (mTRIBENOTIFYUI->mActive)
			{
				//editIdx = 20;
				//mEDITBOX->Set(editIdx+1);
				//if ( GetWindowTextA( mEDITBOX->mDATA[0], tString, 1000 ) )
				//{
				//    goto LABEL_CITEM_LINK;
				//}
				return -1;
			}
			else if (mGUILDUI->mActive)
			{
				//editIdx = 7;
				//mEDITBOX->Set(editIdx+1);
				//if ( GetWindowTextA( mEDITBOX->mDATA[0], tString, 1000 ) )
				//{
				//    goto LABEL_CITEM_LINK;
				//}
				return -1;
			}
			editIdx = 4;
			mEDITBOX->Set(editIdx + 1);
			if (GetWindowTextA(mEDITBOX->mDATA[0], tString, 1000))
			{
				if (mBASICUI->mChatType == 0)//Whisper Chat
				{
					goto LABEL_CITEM_LINK;
				}
				if (mBASICUI->mChatType == 1)//Normal Chat
				{
					goto LABEL_CITEM_LINK;
				}
				else if (mBASICUI->mChatType == 2)//Party Chat
				{
					goto LABEL_CITEM_LINK;
				}
				else if (mBASICUI->mChatType == 3)//Guild Chat
				{
					goto LABEL_CITEM_LINK;
				}
				else if (mBASICUI->mChatType == 4)//Clan Chat
				{
					goto LABEL_CITEM_LINK;
				}
				else if (mBASICUI->mChatType == 5)//Shout Chat
				{
					if (mUTIL->CheckInfiniteBattleZone() || mMYINFO->mPresentZoneNumber == 291)
					{
						mBASICUI->Insert1(1352);
						return -1;
					}
					if (mMYINFO->mPresentZoneNumber == 37 || mMYINFO->mPresentZoneNumber == 119 || mMYINFO->mPresentZoneNumber == 124 || mMYINFO->mPresentZoneNumber == 170 || mMYINFO->mPresentZoneNumber == 50 || mMYINFO->mPresentZoneNumber == 52)
					{
						int b4gMap[4] = { 138,139,165,166 };
						if (mMYINFO->mPresentZoneNumber != b4gMap[mMYINFO->mUseAvatar.aTribe])
						{
						LABEL_CITEM_LINK:
							//mBASICUI->mChatType = 5;
							strcpy(tString, "Link ");
							SetWindowTextA(mEDITBOX->mDATA[editIdx], tString);
							size_t len = strlen(tString);
							//SendMessageA( mEDITBOX->mDATA[0], EM_GETSEL, len, len );
							SendMessageA(mEDITBOX->mDATA[editIdx], EM_SETSEL, len, len);
							//mBASICUI->ProcessEnterForEditBox05();
						}
						return 1;
					}
					mBASICUI->Insert1(111);
					return -1;
				}
			}
		}
	}
	return 0;
}

BOOL CheckInEquipLink(char* tString, int idx, int mX, int mY)
{
	int res = CheckInItemLink(tString, mITEM->Search(mMYINFO->mUseAvatar.aEquip[idx][0]), mINVENUI->uEquipOffset[idx].uX, mINVENUI->uEquipOffset[idx].uY, mX, mY);

#if defined(USE_ITEM_LINK_V2)
	int* iIndex = &my.myItemLink.iIndex;
	int* iActivity = &my.myItemLink.iActivity;
	int* iValue = &my.myItemLink.iValue;
	int* iSocket = my.myItemLink.iSocket;
#endif

	if (res == 1)
	{
		*iIndex = mMYINFO->mUseAvatar.aEquip[idx][0];
		*iActivity = mMYINFO->mUseAvatar.aEquip[idx][1];
		*iValue = mMYINFO->mUseAvatar.aEquip[idx][2];
#if defined(USE_ITEM_LINK_V2)
		iSocket[0] = mMYINFO->mUseAvatar.aEquipSocket[idx][0];
		iSocket[1] = mMYINFO->mUseAvatar.aEquipSocket[idx][1];
		iSocket[2] = mMYINFO->mUseAvatar.aEquipSocket[idx][2];
#endif
	}
	return res == 1 || res == -1;
}

BOOL CheckInInventoryLink(char* tString, int idx, int mX, int mY)
{
	int uX = mINVENUI->uX, uY = mINVENUI->uY, uIndex = mINVENUI->uIndex;
	int res = CheckInItemLink(tString, mITEM->Search(mMYINFO->mUseAvatar.aInventory[uIndex][idx][0]),
		uX + 26 * mMYINFO->mUseAvatar.aInventory[uIndex][idx][1] + 34,
		uY + 26 * mMYINFO->mUseAvatar.aInventory[uIndex][idx][2] + 193, mX, mY
	);

#if defined(USE_ITEM_LINK_V2)
	int* iIndex = &my.myItemLink.iIndex;
	int* iActivity = &my.myItemLink.iActivity;
	int* iValue = &my.myItemLink.iValue;
	int* iSocket = my.myItemLink.iSocket;
#endif

	if (res == 1)
	{
		*iIndex = mMYINFO->mUseAvatar.aInventory[uIndex][idx][0];
		*iActivity = mMYINFO->mUseAvatar.aInventory[uIndex][idx][3];
		*iValue = mMYINFO->mUseAvatar.aInventory[uIndex][idx][4];
#if defined(USE_ITEM_LINK_V2)
		iSocket[0] = mMYINFO->mUseAvatar.aInvenSocket[uIndex][idx][0];
		iSocket[1] = mMYINFO->mUseAvatar.aInvenSocket[uIndex][idx][1];
		iSocket[2] = mMYINFO->mUseAvatar.aInvenSocket[uIndex][idx][2];
#endif
	}
	return res == 1 || res == -1;
}

BOOL CheckInTradeLink(char* tString, int idx, int mX, int mY)
{
	int uX = mINVENUI->uX, uY = mINVENUI->uY;
	ITEM_INFO* tITEM_INFO = mITEM->Search(mMYINFO->mUseAvatar.aTrade[idx][0]);
	if (!tITEM_INFO)
		return TRUE;
	int v108 = tITEM_INFO->iSort;
	int res;
	if (v108 == 2 || v108 == 7 || v108 == 11)
		res = CheckInItemLink(tString, tITEM_INFO, uX + 54 * (idx % 4) + 44, uY + 55 * (idx / 4) + 73, mX, mY);
	else
		res = CheckInItemLink(tString, tITEM_INFO, uX + 54 * (idx % 4) + 31, uY + 55 * (idx / 4) + 60, mX, mY);

#if defined(USE_ITEM_LINK_V2)
	int* iIndex = &my.myItemLink.iIndex;
	int* iActivity = &my.myItemLink.iActivity;
	int* iValue = &my.myItemLink.iValue;
	int* iSocket = my.myItemLink.iSocket;
#endif

	if (res == 1)
	{
		*iIndex = mMYINFO->mUseAvatar.aTrade[idx][0];
		*iActivity = mMYINFO->mUseAvatar.aTrade[idx][1];
		*iValue = mMYINFO->mUseAvatar.aTrade[idx][2];
#if defined(USE_ITEM_LINK_V2)
		iSocket[0] = mMYINFO->mUseAvatar.aTradeSocket[idx][0];
		iSocket[1] = mMYINFO->mUseAvatar.aTradeSocket[idx][1];
		iSocket[2] = mMYINFO->mUseAvatar.aTradeSocket[idx][2];
#endif
	}
	return res == 1 || res == -1;
}
#endif

BOOL INVENUI::LBUTTONDOWN(int mX, int mY)
{
	BOOL result;
	ITEM_INFO* v11;
	int index01, index02, tPage, tIndex;
	int tX, tY;

	if (!mActive)
		return 0;

#if defined(USE_ITEM_LINK_V2)
	char tString[1000];
	if (uType == 1)
	{
		{
			if ((mGXD->mKeyboardImmediateData[DIK_LCONTROL] & 0x80) != 0)
			{
				ZeroMemory(&my.myItemLink, sizeof(my.myItemLink));
				if (uSubType == 1)//0-9equip
				{
					for (index02 = 0; index02 < 9; index02++)
					{
						if (mMYINFO->mUseAvatar.aEquip[index02][0] >= 1)
						{
							if (CheckInEquipLink(tString, index02, mX, mY))
							{
								return 1;
							}
						}
					}
				}
				else if (uSubType == 2) //deco1-4 10-12
				{
					for (index02 = 9; index02 < MAX_EQUIP_SLOT_NUM; index02++)
					{
						if (mMYINFO->mUseAvatar.aEquip[index02][0] >= 1)
						{
							if (CheckInEquipLink(tString, index02, mX, mY))
							{
								return 1;
							}
						}
					}
				}
				else if (uSubType == 3)//trade 0-8
				{
					for (index02 = 0; index02 < MAX_TRADE_SLOT_NUM; index02++)
					{
						if (mMYINFO->mUseAvatar.aTrade[index02][0] >= 1)
						{
							if (CheckInTradeLink(tString, index02, mX, mY))
							{
								return 1;
							}
						}
					}
				}
				for (index02 = 0; index02 < MAX_INVENTORY_SLOT_NUM; index02++)
				{
					if (mMYINFO->mUseAvatar.aInventory[uIndex][index02][0] >= 1)
					{
						if (CheckInInventoryLink(tString, index02, mX, mY))
						{
							return 1;
						}
					}
				}
			}
		}
	}
#endif

	int tAlliance = mPLAY->ReturnAllianceTribe(mMYINFO->mUseAvatar.aTribe);
	switch (uType)
	{
	case 1:
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		tIndex = GetEquipIndex1(mX, mY, -1);
		if (tIndex != -1)
		{
			if (tIndex == 8)
			{
				mIsOpenPetBag = 0;
				mPetBagPage = 0;
			}
			if (mMYINFO->mUseAvatar.aAutoState == 1 && tIndex == 7)
				return 1;
			GSOUND::PlayClick();
			mCHOICEUI->Set(2, 0, tIndex, mMYINFO->mUseAvatar.aEquip[tIndex][0], mMYINFO->mUseAvatar.aEquip[tIndex][1], mMYINFO->mUseAvatar.aEquip[tIndex][2], mMYINFO->mUseAvatar.aEquip[tIndex][3], 0, 0, 0, 0, 0);
			return 1;
		}
		tIndex = GetTradeIndex1(mX, mY, -1);
		if (tIndex != -1)
		{
			GSOUND::PlayClick();
			v11 = mITEM->Search(mMYINFO->mUseAvatar.aTrade[tIndex][0]);
			if (!v11)
				return 1;
			if (v11->iSort == 2
#ifdef USE_MATS_999
				|| v11->iSort == 99
#endif
				)
			{
				if (mMYINFO->mUseAvatar.aTrade[tIndex][1] <= 1)
				{
					mCHOICEUI->Set(6, 0, tIndex, mMYINFO->mUseAvatar.aTrade[tIndex][0], 1, mMYINFO->mUseAvatar.aTrade[tIndex][2], mMYINFO->mUseAvatar.aTrade[tIndex][3], 0, 0, 0, 0, 0);
					return 1;
				}
				if ((mGXD->mKeyboardImmediateData[DIK_LSHIFT] & 0x80) != 0)
				{
					mCHOICEUI->Set(6, 0, tIndex, mMYINFO->mUseAvatar.aTrade[tIndex][0], 0, mMYINFO->mUseAvatar.aTrade[tIndex][2], mMYINFO->mUseAvatar.aTrade[tIndex][3], 0, 0, 1, mX - 52, mY - 72);
					return 1;
				}
			}
			mCHOICEUI->Set(6, 0, tIndex, mMYINFO->mUseAvatar.aTrade[tIndex][0], mMYINFO->mUseAvatar.aTrade[tIndex][1], mMYINFO->mUseAvatar.aTrade[tIndex][2], mMYINFO->mUseAvatar.aTrade[tIndex][3], 0, 0, 0, 0, 0);
			return 1;
		}
		GetInventory1(mX, mY, 0, 0, &tPage, &tIndex, &tX, &tY, -1);
		if (tPage != -1)
		{
			GSOUND::PlayClick();
			v11 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]);
			if (!v11)
				return 1;
			if (v11->iSort == 2
#ifdef USE_MATS_999
				|| v11->iSort == 99
#endif
				)
			{
				if (mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3] <= 1)
				{
					mCHOICEUI->Set(1, tPage, tIndex, mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0], mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1], mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2], 1, mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4], mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5], 0, 0, 0);
					return 1;
				}
				if ((mGXD->mKeyboardImmediateData[DIK_LSHIFT] & 0x80) != 0)
				{
#ifdef USE_MATS_999
					if (mNPCUI->mActive && mNPCUI->nWorkIdx || mPSHOPUI->mActive)
					{
						mBASICUI->Insert1(598);
						return 1;
					}
#endif
					mCHOICEUI->Set(1, tPage, tIndex, mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0], mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1], mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2], 0, mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4], mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5], 1, mX - 52, mY - 72);
					return 1;
				}
			}
			mCHOICEUI->Set(1, tPage, tIndex, mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0], mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1], mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2], mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3], mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4], mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5], 0, 0, 0);
			return 1;
		}
		if (strcmp(mMYINFO->mUseAvatar.aGuildName, aEmptyChar))
		{
			if (mMYINFO->mUseAvatar.aGuildMarkEffect)
			{
				if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2594], uX + 50, uY + 412, mX, mY))
				{
					GSOUND::PlayClick();
					mPLAY->DemandGuildMarkEffectOff();
					return 1;
				}
			}
			else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2592], uX + 30, uY + 412, mX, mY))
			{
				GSOUND::PlayClick();
				mPLAY->DemandGuildMarkRegister();
				return 1;
			}
		}
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2412], uX + 135, uY + 169, mX, mY))
		{
			if (uSubType != 1)
			{
				GSOUND::PlayClick();
				uSubType = 1;
			}
			return 1;
		}
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2413], uX + 173, uY + 169, mX, mY))
		{
			if (uSubType != 2)
			{
				GSOUND::PlayClick();
				uSubType = 2;
			}
			return 1;
		}
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2414], uX + 211, uY + 169, mX, mY))
		{
			if (uSubType != 3)
			{
				GSOUND::PlayClick();
				uSubType = 3;
			}
			return 1;
		}
		if (uSubType == 1 && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3741], uX + 30, uY + 151, mX, mY))
		{
			if (mPSHOPUI->mActive || mNPCUI->mActive)
				return 1;
			if (mMYINFO->mUseAvatar.aEquip[8][0])
			{
				if (mMYINFO->mUseAvatar.aEquip[8][0] == 547 || mMYINFO->mUseAvatar.aEquip[8][0] == 548 || mMYINFO->mUseAvatar.aEquip[8][0] == 549 || mMYINFO->mUseAvatar.aEquip[8][0] == 550 || mMYINFO->mUseAvatar.aEquip[8][0] == 86819 || mMYINFO->mUseAvatar.aEquip[8][0] == 86820)
				{
					mBASICUI->Insert1(2371);
				}
				else
				{
					if (mIsOpenPetBag)
						mIsOpenPetBag = 0;
					else
						mIsOpenPetBag = 1;
					if (mIsOpenRune == 1)
						mIsOpenRune = 0;
					mPetBagPage = 0;
					GSOUND::PlayClick();
				}
			}
			else
			{
				mBASICUI->Insert1(2366);
			}
			return 1;
		}
		if (mIsOpenRune)
		{
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX - 6, uY + 6, mX, mY))
			{
				GSOUND::PlayClick();
				bIsClick[49] = 1;
				return 1;
			}
		}

		if (uSubType == 1
			&& GIMAGE2D::CheckIn(
				&mGDATA->mUI_MAIN[3743], uX + 30, uY + 151 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3741]), mX, mY))
		{
			if (mPSHOPUI->mActive || mNPCUI->mActive)
				return 1;

			if (mIsOpenPetBag == 1)
				mIsOpenPetBag = 0;

			mIsOpenRune = !mIsOpenRune;
			GSOUND::PlayClick();
			return 1;
		}
		if (!mIsOpenPetBag)
			goto LABEL_81;
		tIndex = GetPatBagIndex1(mX, mY, -1);
		if (tIndex == -1)
		{
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX - 278, uY + 6, mX, mY))
			{
				GSOUND::PlayClick();
				bIsClick[3] = 1;
				return 1;
			}
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX - 189, uY + 167, mX, mY))
			{
				GSOUND::PlayClick();
				bIsClick[4] = 1;
				return 1;
			}
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX - 91, uY + 167, mX, mY))
			{
				GSOUND::PlayClick();
				bIsClick[5] = 1;
				return 1;
			}
		LABEL_81:
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2402], uX + 30, uY + 173, mX, mY))
			{
				if (uIndex)
				{
					GSOUND::PlayClick();
					uIndex = 0;
				}
				result = 1;
			}
			else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2403], uX + 80, uY + 173, mX, mY))
			{
				if (uIndex == 1)
				{
					result = 1;
				}
				else
				{
					GSOUND::PlayClick();
					if (mMYINFO->mUseAvatar.aInventoryDate >= 1)
					{
						uIndex = 1;
					}
					else
					{
						mBASICUI->Insert1(156);
					}
					result = 1;
				}
			}
			else if (uSubType == 3 && (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[300], uX + 123, uY + 37, mX, mY) || GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3473], uX + 67, uY + 37, mX, mY)))
			{
				GSOUND::PlayClick();
				bIsClick[0] = 1;
				result = 1;
			}
			else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[300], uX + 123, uY + 410, mX, mY) || GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3473], uX + 65, uY + 410, mX, mY))
			{
				GSOUND::PlayClick();
				bIsClick[1] = 1;
				result = 1;
			}
			else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 229, uY + 6, mX, mY))
			{
				GSOUND::PlayClick();
				bIsClick[2] = 1;
				result = 1;
			}
			else
			{
				if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[299], uX, uY, mX, mY))
					return 0;
				result = 1;
			}
		}
		else
		{
			GSOUND::PlayClick();
			if (mITEM->Search(mMYINFO->mUseAvatar.aPetBag[tIndex]))
				mCHOICEUI->Set(29, 0, tIndex, mMYINFO->mUseAvatar.aPetBag[tIndex], 0, 0, 0, 0, 0, 0, 0, 0);
			result = 1;
		}
		return result;
	case 2:
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		uX -= 100;
		uY += 100;
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[318], uX + 13, uY + 18, mX, mY))
		{
			if (mSelectSkillType)
			{
				GSOUND::PlayClick();
				mSelectSkillType = 0;
				mSelectSkillSlot = -1;
			}
			result = 1;
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[319], uX + 111, uY + 18, mX, mY))
		{
			if (mSelectSkillType != 1)
			{
				GSOUND::PlayClick();
				mSelectSkillType = 1;
				mSelectSkillSlot = -1;
			}
			result = 1;
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[320], uX + 209, uY + 18, mX, mY))
		{
			if (mSelectSkillType != 2)
			{
				GSOUND::PlayClick();
				mSelectSkillType = 2;
				mSelectSkillSlot = -1;
			}
			result = 1;
		}
		else
		{
			if (mSelectSkillType == 1 || mSelectSkillType == 3)
			{
				if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 109, uY + 373, mX, mY))
					goto LABEL_119;
				if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 207, uY + 373, mX, mY))
					goto LABEL_121;
			}
			for (index01 = 10 * mSelectSkillType; index01 < 10 * mSelectSkillType + 10; ++index01)
			{
				if (mMYINFO->mUseAvatar.aSkill[index01][0] >= 1 && mMYINFO->mUseAvatar.aSkill[index01][0] != 139 && mMYINFO->mUseAvatar.aSkill[index01][0] != 140 && mMYINFO->mUseAvatar.aSkill[index01][0] != 141 && mMYINFO->mUseAvatar.aSkill[index01][0] != 142 && mMYINFO->mUseAvatar.aSkill[index01][0] != 143 && mMYINFO->mUseAvatar.aSkill[index01][0] != 144 && mMYINFO->mUseAvatar.aSkill[index01][0] != 145 && mMYINFO->mUseAvatar.aSkill[index01][0] != 146 && mMYINFO->mUseAvatar.aSkill[index01][0] != 147 && mMYINFO->mUseAvatar.aSkill[index01][0] != 148 && mMYINFO->mUseAvatar.aSkill[index01][0] != 149 && mMYINFO->mUseAvatar.aSkill[index01][0] != 150 && mX >= uX + 58 && mX <= uX + 304 && mY >= uY + 30 * (index01 - 10 * mSelectSkillType) + 58 && mY <= uY + 30 * (index01 - 10 * mSelectSkillType) + 81)
				{
					if (index01 != mSelectSkillSlot)
					{
						GSOUND::PlayClick();
						mSelectSkillSlot = index01;
					}
					return 1;
				}
			}
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 311, uY + 6, mX, mY))
				goto LABEL_148;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2628], uX + 268, uY + 377, mX, mY))
				goto LABEL_224;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[749], uX, uY, mX, mY))
			{
				result = 1;
			}
			else
			{
				mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
				if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[299], uX, uY, mX, mY))
					return 0;
				result = 1;
			}
		}
		return result;
	case 3:
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		uX -= 100;
		uY += 100;
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[318], uX + 13, uY + 18, mX, mY))
		{
			if (mSelectSkillType)
			{
				GSOUND::PlayClick();
				mSelectSkillType = 0;
				mSelectSkillSlot = -1;
			}
			result = 1;
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[319], uX + 111, uY + 18, mX, mY))
		{
			if (mSelectSkillType != 1)
			{
				GSOUND::PlayClick();
				mSelectSkillType = 1;
				mSelectSkillSlot = -1;
			}
			result = 1;
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[320], uX + 209, uY + 18, mX, mY))
		{
			if (mSelectSkillType != 2)
			{
				GSOUND::PlayClick();
				mSelectSkillType = 2;
				mSelectSkillSlot = -1;
			}
			result = 1;
		}
		else
		{
			if (mSelectSkillType != 1 && mSelectSkillType != 3)
				goto LABEL_171;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 109, uY + 373, mX, mY))
			{
			LABEL_119:
				bIsClick[20] = 1;
				GSOUND::PlayClick();
				return 1;
			}
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 207, uY + 373, mX, mY))
			{
			LABEL_121:
				bIsClick[21] = 1;
				GSOUND::PlayClick();
				result = 1;
			}
			else
			{
			LABEL_171:
				for (index01 = 10 * mSelectSkillType; index01 < 10 * mSelectSkillType + 10; ++index01)
				{
					if (mMYINFO->mUseAvatar.aSkill[index01][0] >= 1 && mMYINFO->mUseAvatar.aSkill[index01][0] != 139 && mMYINFO->mUseAvatar.aSkill[index01][0] != 140 && mMYINFO->mUseAvatar.aSkill[index01][0] != 141 && mMYINFO->mUseAvatar.aSkill[index01][0] != 142 && mMYINFO->mUseAvatar.aSkill[index01][0] != 143 && mMYINFO->mUseAvatar.aSkill[index01][0] != 144 && mMYINFO->mUseAvatar.aSkill[index01][0] != 145 && mMYINFO->mUseAvatar.aSkill[index01][0] != 146 && mMYINFO->mUseAvatar.aSkill[index01][0] != 147 && mMYINFO->mUseAvatar.aSkill[index01][0] != 148 && mMYINFO->mUseAvatar.aSkill[index01][0] != 149 && mMYINFO->mUseAvatar.aSkill[index01][0] != 150 && mX >= uX + 58 && mX <= uX + 304 && mY >= uY + 30 * (index01 - 10 * mSelectSkillType) + 58 && mY <= uY + 30 * (index01 - 10 * mSelectSkillType) + 81)
					{
						if (index01 != mSelectSkillSlot)
						{
							GSOUND::PlayClick();
							mSelectSkillSlot = index01;
						}
						return 1;
					}
				}
				if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 311, uY + 6, mX, mY))
					goto LABEL_148;
				if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2629], uX + 268, uY + 377, mX, mY))
					goto LABEL_224;
				if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[749], uX, uY, mX, mY))
				{
					result = 1;
				}
				else
				{
					mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
					if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[299], uX, uY, mX, mY))
						return 0;
					result = 1;
				}
			}
		}
		return result;
	case 4:
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		uX -= 100;
		uY += 100;
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1657], uX + 80, uY + 106, mX, mY))
		{
			if (mSelectStatusType != 1)
			{
				GSOUND::PlayClick();
				mSelectStatusType = 1;
			}
			result = 1;
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1657], uX + 188, uY + 106, mX, mY))
		{
			if (mSelectStatusType != 2)
			{
				GSOUND::PlayClick();
				mSelectStatusType = 2;
			}
			result = 1;
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1657], uX + 80, uY + 128, mX, mY))
		{
			if (mSelectStatusType != 3)
			{
				GSOUND::PlayClick();
				mSelectStatusType = 3;
			}
			result = 1;
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1657], uX + 188, uY + 128, mX, mY))
		{
			if (mSelectStatusType != 4)
			{
				GSOUND::PlayClick();
				mSelectStatusType = 4;
			}
			result = 1;
		}
		else
		{
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[835], uX + 134, uY + 177, mX, mY))
				goto LABEL_148;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[837], uX + 191, uY + 177, mX, mY))
				goto LABEL_224;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2624], uX, uY, mX, mY))
			{
				result = 1;
			}
			else
			{
				mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
				if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[299], uX, uY, mX, mY))
					return 0;
				result = 1;
			}
		}
		return result;
	case 5:
		//teleport scroll page2
		mMYINFO->AdjustScreenCoord(299, 385, 59, &uX, &uY);
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 235, uY + 24, mX, mY))
			goto LABEL_148;
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 71, uY + 605, mX, mY))
			goto LABEL_232;
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 168, uY + 605, mX, mY))
			goto LABEL_234;
		for (index01 = 0; index01 < 15; index01++)
		{
			//if ( mInvCfg[13 * mMYINFO->mUseAvatar.aTribe + 13 + index01] && mX > uX + 37 && mX < uX + 217 && mY > uY + 18 * index01 + 44 && mY < uY + 18 * index01 + 56 )
			if (mTeleportScroll[mMYINFO->mUseAvatar.aTribe][index01] && mX > uX + 37 && mX < uX + 217 && mY > uY + 18 * index01 + 44 && mY < uY + 18 * index01 + 56)
			{
				GSOUND::PlayClick();
				bIsClick[index01 + 11] = 1;
				return 1;
			}
		}
		if (tAlliance != -1)
		{
			for (index01 = 0; index01 < 4; ++index01)
			{
				index02 = 15 + index01;
				//if ( mInvCfg[13 * tAlliance + index01] && mX > uX + 37 && mX < uX + 217 && mY > uY + 18 * index02 + 44 && mY < uY + 18 * index02 + 56 )
				if (mTeleportScroll[tAlliance][index01] && mX > uX + 37 && mX < uX + 217 && mY > uY + 18 * index02 + 44 && mY < uY + 18 * index02 + 56)
				{
					GSOUND::PlayClick();
					bIsClick[index02 + 11] = 1;
					return 1;
				}
			}
		}
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1190], uX, uY, mX, mY))
			return 1;
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		return GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[299], uX, uY, mX, mY);
	case 6:
		result = 1;
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		uX -= 100;
		uY += 100;
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 86, uY + 152, mX, mY))
			goto LABEL_148;
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 184, uY + 152, mX, mY))
		{
		LABEL_224:
			GSOUND::PlayClick();
			bIsClick[11] = 1;
		}
		else
		{
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 86, uY + 174, mX, mY))
				goto LABEL_289;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 184, uY + 174, mX, mY))
				goto LABEL_291;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 86, uY + 196, mX, mY))
				goto LABEL_293;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 184, uY + 196, mX, mY))
				goto LABEL_295;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 146, uY + 231, mX, mY))
				goto LABEL_297;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 213, uY + 231, mX, mY))
				goto LABEL_299;
			if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1192], uX, uY, mX, mY))
			{
				mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
				if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[299], uX, uY, mX, mY))
					return 0;
			}
		}
		return result;
	case 7:
		//teleport scroll page1,page3
		result = 1;
		mMYINFO->AdjustScreenCoord(299, 385, 59, &uX, &uY);
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 235, uY + 24, mX, mY))
			goto LABEL_148;
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 71, uY + 605, mX, mY))
			goto LABEL_232;
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 168, uY + 605, mX, mY))
			goto LABEL_234;
		switch (mMYINFO->mUseAvatar.aTribe)
		{
		case 0:
			index02 = mMYINFO->mPresentZoneNumber;
			mMYINFO->mPresentZoneNumber = 1;
			break;
		case 1:
			index02 = mMYINFO->mPresentZoneNumber;
			mMYINFO->mPresentZoneNumber = 6;
			break;
		case 2:
			index02 = mMYINFO->mPresentZoneNumber;
			mMYINFO->mPresentZoneNumber = 11;
			break;
		case 3:
			index02 = mMYINFO->mPresentZoneNumber;
			mMYINFO->mPresentZoneNumber = 140;
			break;
		}
		for (index01 = 0; index01 < mNPCUI->ReturnGuardMoveNum(); index01++)
		{
			if (mNPCUI->ReturnGuardMoveZoneNumber(index01) && mX > uX + 37 && mX < uX + 217 && mY > uY + 18 * index01 + 21 && mY < uY + 18 * index01 + 33)
				goto LABEL_279;
		}
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1190], uX, uY, mX, mY))
		{
			mMYINFO->mPresentZoneNumber = index02;
		}
		else
		{
			mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
			if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[299], uX, uY, mX, mY))
			{
				//mMYINFO->mPresentZoneNumber = index02;
				return 0;
			}
			mMYINFO->mPresentZoneNumber = index02;
		}
		return result;
	case 8:
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		uX -= 100;
		uY += 100;
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 86, uY + 174, mX, mY))
		{
		LABEL_289:
			GSOUND::PlayClick();
			bIsClick[12] = 1;
			result = 1;
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 184, uY + 174, mX, mY))
		{
		LABEL_291:
			GSOUND::PlayClick();
			bIsClick[13] = 1;
			result = 1;
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 86, uY + 196, mX, mY))
		{
		LABEL_293:
			GSOUND::PlayClick();
			bIsClick[14] = 1;
			result = 1;
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 184, uY + 196, mX, mY))
		{
		LABEL_295:
			GSOUND::PlayClick();
			bIsClick[15] = 1;
			result = 1;
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 146, uY + 231, mX, mY))
		{
		LABEL_297:
			GSOUND::PlayClick();
			bIsClick[16] = 1;
			result = 1;
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 213, uY + 231, mX, mY))
		{
		LABEL_299:
			GSOUND::PlayClick();
			bIsClick[17] = 1;
			result = 1;
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1192], uX, uY, mX, mY))
		{
			result = 1;
		}
		else
		{
			mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
			if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[299], uX, uY, mX, mY))
				return 0;
			result = 1;
		}
		return result;
	case 9:
		//
		mMYINFO->AdjustScreenCoord(299, 385, 59, &uX, &uY);
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 235, uY + 24, mX, mY))
			goto LABEL_148;
		for (index01 = 0; index01 < ARRAYSIZE(mDungeonScroll[0]); ++index01)
		{
			if (mDungeonScroll[mMYINFO->mUseAvatar.aTribe][index01] && mX > uX + 37 && mX < uX + 217 && mY > uY + 18 * index01 + 44 && mY < uY + 18 * index01 + 56)
			{
				GSOUND::PlayClick();
				bIsClick[index01 + 11] = 1;
				return 1;
			}
		}
		if (tAlliance != -1)
		{
			for (index01 = 0; index01 < ARRAYSIZE(mDungeonScroll[0]); ++index01)
			{
				index02 = 14 + index01;
				//if ( mInvCfg[14 * mPLAY->ReturnAllianceTribe(mMYINFO->mUseAvatar.aTribe) + 51 + index01] && mX > uX + 37 && mX < uX + 217 && mY > uY + 18 * index01 + 44 && mY < uY + 18 * index01 + 56 )
				if (mDungeonScroll[tAlliance][index01] && mX > uX + 37 && mX < uX + 217 && mY > uY + 18 * index02 + 44 && mY < uY + 18 * index02 + 56)
				{
					GSOUND::PlayClick();
					bIsClick[index02 + 11] = 1;
					return 1;
				}
			}
		}
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1190], uX, uY, mX, mY))
			return 1;
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		return GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[299], uX, uY, mX, mY);
	case 10:
		mMYINFO->AdjustScreenCoord(299, 385, 59, &uX, &uY);
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 235, uY + 24, mX, mY))
		{
		LABEL_148:
			GSOUND::PlayClick();
			bIsClick[10] = 1;
			result = 1;
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 71, uY + 605, mX, mY))
		{
		LABEL_232:
			GSOUND::PlayClick();
			bIsClick[45] = 1;
			result = 1;
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 168, uY + 605, mX, mY))
		{
		LABEL_234:
			GSOUND::PlayClick();
			bIsClick[46] = 1;
			result = 1;
		}
		else
		{
			switch (mMYINFO->mUseAvatar.aTribe)
			{
			case 0:
				index02 = mMYINFO->mPresentZoneNumber;
				mMYINFO->mPresentZoneNumber = 1;
				break;
			case 1:
				index02 = mMYINFO->mPresentZoneNumber;
				mMYINFO->mPresentZoneNumber = 6;
				break;
			case 2:
				index02 = mMYINFO->mPresentZoneNumber;
				mMYINFO->mPresentZoneNumber = 11;
				break;
			case 3:
				index02 = mMYINFO->mPresentZoneNumber;
				mMYINFO->mPresentZoneNumber = 140;
				break;
			default:
				break;
			}
			for (index01 = 0; index01 < mNPCUI->ReturnGuardMoveNum2(); ++index01)
			{
				if (mNPCUI->ReturnGuardMoveZoneNumber2(index01) && mX > uX + 37 && mX < uX + 217 && mY > uY + 18 * index01 + 21 && mY < uY + 18 * index01 + 33)
				{
				LABEL_279:
					GSOUND::PlayClick();
					bIsClick[index01 + 11] = 1;
					mMYINFO->mPresentZoneNumber = index02;
					return 1;
				}
			}
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1190], uX, uY, mX, mY))
			{
				mMYINFO->mPresentZoneNumber = index02;
				result = 1;
			}
			else
			{
				mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
				if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[299], uX, uY, mX, mY))
				{
					mMYINFO->mPresentZoneNumber = index02;
					return 0;
				}
				mMYINFO->mPresentZoneNumber = index02;
				result = 1;
			}
		}
		return result;
	case 11: /*Faction Transfer*/
		result = 1;
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		uX -= 300;
		uY += 100;
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 86, uY + 40, mX, mY))
			goto LABEL_148;
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 184, uY + 40, mX, mY))
		{
			GSOUND::PlayClick();
			bIsClick[11] = 1;
		}
		else
		{
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 146, uY + 85, mX, mY))
				goto LABEL_297;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 213, uY + 85, mX, mY))
				goto LABEL_299;
			if (!GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::UI_FTRANSFER], uX, uY, mX, mY))
			{
				mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
				if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[299], uX, uY, mX, mY))
					return 0;
			}
		}
		return result;
	default:
		return 0;
	}
}

BOOL INVENUI::LBUTTONUP(int mX, int mY)
{
	BOOL result = FALSE;
	float tCoord[3];
	int a3;
	int index01, index02;
	int v80;

	if (!mActive)
		return 0;

	int tAllianceTribe = mPLAY->ReturnAllianceTribe(mMYINFO->mUseAvatar.aTribe);
	int tZoneNumber = 0;
	int level = mMYINFO->mUseAvatar.aLevel2 + mMYINFO->mUseAvatar.aLevel1;

	switch (uType)
	{
	case 1:
		result = 1;
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		if (bIsClick[0])
		{
			bIsClick[0] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[300], uX + 123, uY + 37, mX, mY))
			{
				if (mMYINFO->mUseAvatar.aTradeMoney >= 1)
					mCHOICEUI->Set(11, 0, 0, 0, 0, 0, 0, 0, 0, 1, mX - 52, mY - 72);
			}
			else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3473], uX + 67, uY + 37, mX, mY))
			{
				if (mMYINFO->mUseAvatar.aBigTradeMoney >= 1)
					mCHOICEUI->Set(24, 0, 0, 0, 0, 0, 0, 0, 0, 1, mX - 52, mY - 72);
			}
		}
		else if (bIsClick[1])
		{
			bIsClick[1] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[300], uX + 123, uY + 410, mX, mY))
			{
				if (mMYINFO->mUseAvatar.aMoney >= 1)
					mCHOICEUI->Set(10, 0, 0, 0, 0, 0, 0, 0, 0, 1, mX - 52, mY - 72);
			}
			else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3473], uX + 65, uY + 410, mX, mY))
			{
				if (mMYINFO->mUseAvatar.aBigMoney >= 1)
					mCHOICEUI->Set(23, 0, 0, 0, 0, 0, 0, 0, 0, 1, mX - 52, mY - 72);
			}
		}
		else if (bIsClick[2])
		{
			bIsClick[2] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 229, uY + 6, mX, mY))
			{
				if (mTRADEUI->mActive)
					mTRADEUI->Off(1);
				if (mPSHOPUI->mActive)
					mPSHOPUI->Off();
				if (mNPCUI->mActive)
					mNPCUI->OffForClickNPC();
				Off();
			}
		}
		else
		{
			if (!mIsOpenPetBag)
				return 0;
			if (bIsClick[3])
			{
				bIsClick[3] = 0;
				if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX - 278, uY + 6, mX, mY))
				{
					mIsOpenPetBag = 0;
					mPetBagPage = 0;
				}
			}
			else if (bIsClick[4])
			{
				bIsClick[4] = 0;
				if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX - 189, uY + 167, mX, mY))
					mPetBagPage = 0;
			}
			else
			{
				if (!bIsClick[5])
					return 0;
				bIsClick[5] = 0;
				if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX - 91, uY + 167, mX, mY))
				{
					if (mMYINFO->mUseAvatar.aPetBagDate)
						mPetBagPage = 1;
				}
			}
		}
		return result;
	case 2:
		result = 1;
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		uX -= 100;
		uY += 100;
		if (bIsClick[20])
		{
			bIsClick[20] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 109, uY + 373, mX, mY))
			{
				mSelectSkillType = 1;
				mSelectSkillSlot = -1;
			}
		}
		else if (bIsClick[21])
		{
			bIsClick[21] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 207, uY + 373, mX, mY))
			{
				mSelectSkillType = 3;
				mSelectSkillSlot = -1;
			}
		}
		else if (bIsClick[10])
		{
			bIsClick[10] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 311, uY + 6, mX, mY))
				uType = 1;
		}
		else
		{
			if (!bIsClick[11])
				return 0;
			bIsClick[11] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2628], uX + 268, uY + 377, mX, mY))
			{
				if (mSelectSkillSlot == -1)
				{
					mBASICUI->Insert1(642);
				}
				else if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
				{
					mTRANSFER->T_USE_INVENTORY_ITEM_SEND(mMYINFO->mUseInventoryPage, mMYINFO->mUseInventoryIndex, mSelectSkillSlot);
					mMYINFO->mCheckSendItemPacket = 1;
					mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
					uType = 1;
				}
			}
		}
		return result;
	case 3:
		result = 1;
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		uX -= 100;
		uY += 100;
		if (bIsClick[20])
		{
			bIsClick[20] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 109, uY + 373, mX, mY))
			{
				mSelectSkillType = 1;
				mSelectSkillSlot = -1;
			}
		}
		else if (bIsClick[21])
		{
			bIsClick[21] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 207, uY + 373, mX, mY))
			{
				mSelectSkillType = 3;
				mSelectSkillSlot = -1;
			}
		}
		else if (bIsClick[10])
		{
			bIsClick[10] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 311, uY + 6, mX, mY))
				uType = 1;
		}
		else
		{
			if (!bIsClick[11])
				return 0;
			bIsClick[11] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2629], uX + 268, uY + 377, mX, mY))
			{
				if (mSelectSkillSlot == -1)
				{
					mBASICUI->Insert1(667);
				}
				else if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
				{
					mTRANSFER->T_USE_INVENTORY_ITEM_SEND(mMYINFO->mUseInventoryPage, mMYINFO->mUseInventoryIndex, mSelectSkillSlot);
					mMYINFO->mCheckSendItemPacket = 1;
					mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
					uType = 1;
				}
			}
		}
		return result;
	case 4:
		result = 1;
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		uX -= 100;
		uY += 100;
		if (bIsClick[10])
		{
			bIsClick[10] = 0;
			if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[835], uX + 134, uY + 177, mX, mY))
				return result;

			if (mSelectStatusType < 1)
			{
				mBASICUI->Insert1(680);
				return result;
			}

			BOOL okUseReset = FALSE;
			switch (mSelectStatusType)
			{
			case 1:
				if (mMYINFO->mUseAvatar.aStr > 1)
					okUseReset = TRUE;
				break;
			case 2:
				if (mMYINFO->mUseAvatar.aDex > 1)
					okUseReset = TRUE;
				break;
			case 3:
				if (mMYINFO->mUseAvatar.aVit > 1)
					okUseReset = TRUE;
				break;
			case 4:
				if (mMYINFO->mUseAvatar.aInt > 1)
					okUseReset = TRUE;
				break;
			default:
				okUseReset = TRUE;
				break;
			}
			if (!okUseReset)
			{
				mBASICUI->Insert1(1187);
				return result;
			}
			if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
			{
				mTRANSFER->T_USE_INVENTORY_ITEM_SEND(mMYINFO->mUseInventoryPage, mMYINFO->mUseInventoryIndex, mSelectStatusType);
				mMYINFO->mCheckSendItemPacket = 1;
				mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
				uType = 1;
			}
		}
		else
		{
			if (!bIsClick[11])
				return 0;
			bIsClick[11] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[837], uX + 191, uY + 177, mX, mY))
				uType = 1;
		}
		return result;
	case 5:
		result = 1;
		mMYINFO->AdjustScreenCoord(299, 385, 59, &uX, &uY);
		if (bIsClick[10])
		{
			bIsClick[10] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 235, uY + 24, mX, mY))
				uType = 1;
			return 1;
		}
		else if (bIsClick[45])
		{
			bIsClick[45] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 71, uY + 605, mX, mY))
				uType = 5;
			return 1;
		}
		else if (bIsClick[46])
		{
			bIsClick[46] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 168, uY + 605, mX, mY))
				uType = 7;
			return 1;
		}
		//for (index01 = 0; index01 < 13; index01++)
		for (index01 = 0; index01 < 15; index01++)
		{
			//tZoneNumber = mInvCfg[13 * mMYINFO->mUseAvatar.aTribe + 13 + index01];
			tZoneNumber = mTeleportScroll[mMYINFO->mUseAvatar.aTribe][index01];
			if (tZoneNumber && bIsClick[index01 + 11])
			{
				bIsClick[index01 + 11] = 0;
				if (mX <= uX + 37 || mX >= uX + 217 || mY <= uY + 18 * index01 + 44 || mY >= uY + 18 * index01 + 56)
					return 1;
				if (mMYINFO->mPresentZoneNumber == tZoneNumber)
				{
					mBASICUI->Insert1(901);
					return 1;
				}
				if (level < mZONEMAININFO->ReturnMinZoneLevelInfo(tZoneNumber) || level > mZONEMAININFO->ReturnMaxZoneLevelInfo(tZoneNumber))
				{
					mBASICUI->Insert1(900);
					return 1;
				}
				Off();
				if (!mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, tZoneNumber, tCoord))
					mZONEMOVEINFO->SetFirstCoord(tZoneNumber, tCoord);
				if (mMYINFO->mMoveZoneState)
					return 1;
				if (!mMYINFO->mCheckSendItemPacket)
				{
					mMYINFO->Teleport(9, 0, tZoneNumber, tCoord);
				}
				return 1;
			}
		}
		if (tAllianceTribe != -1)
		{
			//for (index01 = 13; index01 < 17; index01++)
			for (index01 = 0; index01 < 4; index01++)
			{
				index02 = 15 + index01;
				//tZoneNumber = mInvCfg[13 * tAllianceTribe + index01];
				tZoneNumber = mTeleportScroll[tAllianceTribe][index01];
				if (tZoneNumber && bIsClick[index02 + 11])
				{
					bIsClick[index02 + 11] = 0;
					if (mX > uX + 37 && mX < uX + 217 && mY > uY + 18 * index02 + 44 && mY < uY + 18 * index02 + 56)
					{
						if (mMYINFO->mPresentZoneNumber == tZoneNumber)
						{
							mBASICUI->Insert1(901);
							return 1;
						}
						if (level < mZONEMAININFO->ReturnMinZoneLevelInfo(tZoneNumber) || level > mZONEMAININFO->ReturnMaxZoneLevelInfo(tZoneNumber))
						{
							mBASICUI->Insert1(900);
							return 1;
						}
						Off();
						if (!mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, tZoneNumber, tCoord))
						{
							mZONEMOVEINFO->SetFirstCoord(tZoneNumber, tCoord);
						}
						if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
						{
							mMYINFO->Teleport(9, 0, tZoneNumber, tCoord);
						}
					}
					break;
				}
			}
		}
		return 1;
	case 6:
		result = 1;
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		uX -= 100;
		uY += 100;
		if (bIsClick[10])
		{
			bIsClick[10] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 86, uY + 152, mX, mY))
			{
				if (mChangeGenderType)
					mChangeGenderType = FALSE;
			}
		}
		else if (bIsClick[11])
		{
			bIsClick[11] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 184, uY + 152, mX, mY))
			{
				if (!mChangeGenderType)
					mChangeGenderType = TRUE;
			}
		}
		else if (bIsClick[12])
		{
			bIsClick[12] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 86, uY + 174, mX, mY))
			{
				if (mChangeHeadType > 0)
					--mChangeHeadType;
			}
		}
		else if (bIsClick[13])
		{
			bIsClick[13] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 184, uY + 174, mX, mY))
			{
				if (mChangeHeadType < 6)
					++mChangeHeadType;
			}
		}
		else if (bIsClick[14])
		{
			bIsClick[14] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 86, uY + 196, mX, mY))
			{
				if (mChangeFaceType > 0)
					--mChangeFaceType;
			}
		}
		else if (bIsClick[15])
		{
			bIsClick[15] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 184, uY + 196, mX, mY))
			{
				if (mChangeFaceType < 2)
					++mChangeFaceType;
			}
		}
		else if (bIsClick[16])
		{
			bIsClick[16] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 146, uY + 231, mX, mY))
			{
				if (mMYINFO->mUseAvatar.aGender == mChangeGenderType && mMYINFO->mUseAvatar.aHeadType == mChangeHeadType && mMYINFO->mUseAvatar.aFaceType == mChangeFaceType)
					goto LABEL_351;
				if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
				{
					mTRANSFER->T_USE_INVENTORY_ITEM_SEND(mMYINFO->mUseInventoryPage, mMYINFO->mUseInventoryIndex, 100 * (mChangeFaceType + 1) + mChangeGenderType + 10 * (mChangeHeadType + 1) + 1);
					mMYINFO->mCheckSendItemPacket = 1;
					mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
					uType = 1;
				}
			}
		}
		else
		{
			if (!bIsClick[17])
				return 0;
			bIsClick[17] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 213, uY + 231, mX, mY))
				uType = 1;
		}
		return result;
	case 7:
		result = 1;
		mMYINFO->AdjustScreenCoord(299, 385, 59, &uX, &uY);
		if (bIsClick[10])
		{
			bIsClick[10] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 235, uY + 24, mX, mY))
				uType = 1;
		}
		else if (bIsClick[45])
		{
			bIsClick[45] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 71, uY + 605, mX, mY))
				uType = 5;
		}
		else if (bIsClick[46])
		{
			bIsClick[46] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 168, uY + 605, mX, mY))
				uType = 10;
		}
		else
		{
			switch (mMYINFO->mUseAvatar.aTribe)
			{
			case 0:
				v80 = mMYINFO->mPresentZoneNumber;
				mMYINFO->mPresentZoneNumber = 1;
				break;
			case 1:
				v80 = mMYINFO->mPresentZoneNumber;
				mMYINFO->mPresentZoneNumber = 6;
				break;
			case 2:
				v80 = mMYINFO->mPresentZoneNumber;
				mMYINFO->mPresentZoneNumber = 11;
				break;
			case 3:
				v80 = mMYINFO->mPresentZoneNumber;
				mMYINFO->mPresentZoneNumber = 140;
				break;
			}
			for (index01 = 0; ; ++index01)
			{
				if (index01 >= mNPCUI->ReturnGuardMoveNum())
				{
					mMYINFO->mPresentZoneNumber = v80;
					return 0;
				}
				if (bIsClick[index01 + 11])
					break;
			}
			bIsClick[index01 + 11] = 0;
			if (mX > uX + 37 && mX < uX + 217 && mY > uY + 18 * index01 + 21 && mY < uY + 18 * index01 + 33)
			{
				a3 = mNPCUI->ReturnGuardMoveZoneNumber(index01);
				if (a3)
				{
					if (level < mZONEMAININFO->ReturnMinZoneLevelInfo(a3) || level > mZONEMAININFO->ReturnMaxZoneLevelInfo(a3))
						goto LABEL_212;
					switch (index01)
					{
					case 1:
						if (mNPCUI->CheckPossibleMoveLevelBattleZone())
							goto LABEL_301;
						goto LABEL_232;
					case 2:
						if (mNPCUI->CheckPossibleMoveLevelBattleZone2())
							goto LABEL_301;
						goto LABEL_232;
					case 3:
						if (mPLAY->mWorldInfo.mTribeSymbolBattle != 1)
							goto LABEL_301;
						goto LABEL_232;
					case 4:
						if (mPLAY->mWorldInfo.mZone194TypeState != 1)
							goto LABEL_232;
						goto LABEL_301;
					case 7:
						if (mMYINFO->mUseAvatar.aZone125Time >= 1)
							goto LABEL_301;
						mBASICUI->Insert1(484);
						mMYINFO->mPresentZoneNumber = v80;
						return 1;
					case 8:
						if (!mNPCUI->CheckPossibleMoveZone175TypeZone())
							goto LABEL_232;
						if (mMYINFO->mUseAvatar.aZone175Time >= 1)
							goto LABEL_301;
						mBASICUI->Insert1(819);
						mMYINFO->mPresentZoneNumber = v80;
						return 1;
					case 9:
						if (!mNPCUI->CheckPossibleMoveTotalLevelBattleZone())
							goto LABEL_232;
						goto LABEL_301;
					case 10:
						if (mMYINFO->mUseAvatar.aLevel2 < 12)
						{
							mBASICUI->Insert1(1221);
							mMYINFO->mPresentZoneNumber = v80;
							return 1;
						}
						if (mMYINFO->mUseAvatar.aZone234Time >= 1)
							goto LABEL_301;
						mBASICUI->Insert1(1222);
						mMYINFO->mPresentZoneNumber = v80;
						return 1;
					case 11:
						if (!mPLAY->mWorldInfo.mZone267TypeState[mMYINFO->mUseAvatar.aRebirthNum + 3])
							goto LABEL_301;
						if (mMYINFO->mUseAvatar.aRebirthNum == 6 && !mPLAY->mWorldInfo.mZone241TypeState[12])
						{
							a3 = 311;
							goto LABEL_301;
						}
						if (mMYINFO->mUseAvatar.aRebirthNum != 12 || mPLAY->mWorldInfo.mZone241TypeState[13])
							goto LABEL_232;
						a3 = 312;
						goto LABEL_301;
					case 12:
						if (mPLAY->mConnectedUser[84] < 100)
							goto LABEL_301;
						mBASICUI->Insert1(1554);
						mMYINFO->mPresentZoneNumber = v80;
						return 1;
					case 13:
						if (mMYINFO->mUseAvatar.aZone050Time >= 1)
							goto LABEL_301;
						mBASICUI->Insert1(1899);
						mMYINFO->mPresentZoneNumber = v80;
						return 1;
					case 15:
						if (mMYINFO->mUseAvatar.aKillOtherTribe >= 30)
						{
							mCBOXUI->Set(53, mMESSAGE->Return(1757), mMESSAGE->Return(1943));
						}
						else
						{
							mBASICUI->Insert1(965);
						}
						mMYINFO->mPresentZoneNumber = v80;
						return 1;
					case 16:
						if (mMYINFO->mUseAvatar.aKillOtherTribe >= 10)
						{
							mCBOXUI->Set(55, mMESSAGE->Return(2062), mMESSAGE->Return(2063));
						}
						else
						{
							mBASICUI->Insert1(1414);
						}
						mMYINFO->mPresentZoneNumber = v80;
						return 1;
					case 17:
						if (mMYINFO->mUseAvatar.aLevel2 >= 12)
							goto LABEL_301;
						mMYINFO->mPresentZoneNumber = v80;
						return 1;
					case 18:
						if (mMYINFO->mUseAvatar.aLevel2 < 12 || mMYINFO->mUseAvatar.aRebirthNum < 12)
						{
							mMYINFO->mPresentZoneNumber = v80;
							return 1;
						}
						if (mMYINFO->mUseAvatar.aBywonjiTime < 1)
							goto LABEL_269;
						mMYINFO->mPresentZoneNumber = v80;
						goto LABEL_301;
					case 24:
						printf("mPLAY->mWorldInfo.mZone200TypeState %d\n", mPLAY->mWorldInfo.mZone200TypeState);
						if (mPLAY->mWorldInfo.mZone200TypeState != 2)
						{
							mBASICUI->Insert1(229);
							mMYINFO->mPresentZoneNumber = v80;
							return 1;
						}
						goto LABEL_301;
					case 25:
						if (mPLAY->mWorldInfo.mZoneFFATypeState != 1)
						{
							mBASICUI->Insert1(229);
							mMYINFO->mPresentZoneNumber = v80;
							return 1;
						}
						goto LABEL_301;
					case 19:
						if (mMYINFO->mUseAvatar.aLevel2 < 12)
						{
							mMYINFO->mPresentZoneNumber = v80;
							return 1;
						}
						if (mMYINFO->mUseAvatar.aBywonjiTime < 1)
						{
						LABEL_269:
							mBASICUI->Insert1(2394);
							mMYINFO->mPresentZoneNumber = v80;
							return 1;
						}
						mMYINFO->mPresentZoneNumber = v80;
						goto LABEL_301;
					case 20:
						if (mMYINFO->mUseAvatar.aChallengeNum <= 0)
							goto LABEL_232;
						if (mMYINFO->mUseAvatar.aRebirthNum != 12 || mPLAY->mWorldInfo.mZone241TypeState[14])
						{
							if (mMYINFO->mUseAvatar.aRebirthNum != 12 || mPLAY->mWorldInfo.mZone241TypeState[15])
							{
								if (mMYINFO->mUseAvatar.aRebirthNum != 12 || mPLAY->mWorldInfo.mZone241TypeState[16])
								{
									if (mMYINFO->mUseAvatar.aRebirthNum != 12 || mPLAY->mWorldInfo.mZone241TypeState[17])
									{
										if (mMYINFO->mUseAvatar.aRebirthNum != 12 || mPLAY->mWorldInfo.mZone241TypeState[18])
										{
											if (mMYINFO->mUseAvatar.aRebirthNum != 12 || mPLAY->mWorldInfo.mZone241TypeState[19])
											{
											LABEL_232:
												mBASICUI->Insert1(229);
												mMYINFO->mPresentZoneNumber = v80;
												return 1;
											}
											a3 = 330;
										}
										else
										{
											a3 = 329;
										}
									}
									else
									{
										a3 = 328;
									}
								}
								else
								{
									a3 = 327;
								}
							}
							else
							{
								a3 = 326;
							}
						}
						else
						{
							a3 = 325;
						}
						goto LABEL_301;
					case 23:
						if (mMYINFO->mUseAvatar.aLevel2 < 1)
						{
							mMYINFO->mPresentZoneNumber = v80;
							return 1;
						}
						if (mMYINFO->mUseAvatar.aMammothRoad < 1)
						{
							mBASICUI->Insert1(2750);
							mMYINFO->mPresentZoneNumber = v80;
							return 1;
						}
						mMYINFO->mPresentZoneNumber = v80;
					LABEL_301:
						if (v80 == a3)
							goto LABEL_302;
						if (!mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, a3, tCoord))
							mZONEMOVEINFO->SetFirstCoord(a3, tCoord);
						if (!mMYINFO->mMoveZoneState)
						{
							mMYINFO->Teleport(9, 0, a3, tCoord);
						}
						break;
					default:
						goto LABEL_301;
					}
					goto LABEL_307;
				}
				mMYINFO->mPresentZoneNumber = v80;
			}
			else
			{
				mMYINFO->mPresentZoneNumber = v80;
			}
		}
		return result;
	case 8:
		result = 1;
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		uX -= 100;
		uY += 100;
		if (bIsClick[12])
		{
			bIsClick[12] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 86, uY + 174, mX, mY))
			{
				if (mChangeHeadType > 0)
					--mChangeHeadType;
			}
		}
		else if (bIsClick[13])
		{
			bIsClick[13] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 184, uY + 174, mX, mY))
			{
				if (mChangeHeadType < 6)
					++mChangeHeadType;
			}
		}
		else if (bIsClick[14])
		{
			bIsClick[14] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 86, uY + 196, mX, mY))
			{
				if (mChangeFaceType > 0)
					--mChangeFaceType;
			}
		}
		else if (bIsClick[15])
		{
			bIsClick[15] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 184, uY + 196, mX, mY))
			{
				if (mChangeFaceType < 2)
					++mChangeFaceType;
			}
		}
		else if (bIsClick[16])
		{
			bIsClick[16] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 146, uY + 231, mX, mY))
			{
				if (mMYINFO->mUseAvatar.aHeadType == mChangeHeadType && mMYINFO->mUseAvatar.aFaceType == mChangeFaceType)
				{
				LABEL_351:
					mBASICUI->Insert1(1457);
				}
				else if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
				{
					mTRANSFER->T_USE_INVENTORY_ITEM_SEND(mMYINFO->mUseInventoryPage, mMYINFO->mUseInventoryIndex, 100 * (mChangeFaceType + 1) + 10 * (mChangeHeadType + 1));
					mMYINFO->mCheckSendItemPacket = 1;
					mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
					uType = 1;
				}
			}
		}
		else
		{
			if (!bIsClick[17])
				return 0;
			bIsClick[17] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 213, uY + 231, mX, mY))
				uType = 1;
		}
		return result;
	case 9:
		mMYINFO->AdjustScreenCoord(299, 385, 59, &uX, &uY);
		if (bIsClick[10])
		{
			bIsClick[10] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 235, uY + 24, mX, mY))
				uType = 1;
			return 1;
		}
		index01 = 0;
		for (index01 = 0; index01 < ARRAYSIZE(mDungeonScroll[0]); index01++)
		{
			//tZoneNumber = mInvCfg[14 * mMYINFO->mUseAvatar.aTribe + 65 + index01];
			tZoneNumber = mDungeonScroll[mMYINFO->mUseAvatar.aTribe][index01];
			if (tZoneNumber && bIsClick[index01 + 11])
			{
				bIsClick[index01 + 11] = 0;
				if (mX <= uX + 37 || mX >= uX + 217 || mY <= uY + 18 * index01 + 44 || mY >= uY + 18 * index01 + 56)
					return 1;
				if (mMYINFO->mPresentZoneNumber == tZoneNumber)
				{
					mBASICUI->Insert1(901);
					return 1;
				}
				if (level < mZONEMAININFO->ReturnMinZoneLevelInfo(tZoneNumber) || level > mZONEMAININFO->ReturnMaxZoneLevelInfo(tZoneNumber))
				{
					mBASICUI->Insert1(900);
					return 1;
				}
				Off();
				if (!mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, tZoneNumber, tCoord))
					mZONEMOVEINFO->SetFirstCoord(tZoneNumber, tCoord);
				if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
				{
					mMYINFO->Teleport(9, 0, tZoneNumber, tCoord);
				}
				return 1;
			}
		}
		if (tAllianceTribe != -1)
		{
			for (index01 = 0; index01 < ARRAYSIZE(mDungeonScroll[0]); index01++)
			{
				index02 = ARRAYSIZE(mDungeonScroll[0]) + index01;
				tZoneNumber = mDungeonScroll[tAllianceTribe][index01];
				if (tZoneNumber && bIsClick[index01 + 11])
				{
					bIsClick[index02 + 11] = 0;
					if (mX <= uX + 37 || mX >= uX + 217 || mY <= uY + 18 * index02 + 44 || mY >= uY + 18 * index02 + 56)
						return 1;
					if (mMYINFO->mPresentZoneNumber == tZoneNumber)
					{
						mBASICUI->Insert1(901);
						return 1;
					}
					if (level < mZONEMAININFO->ReturnMinZoneLevelInfo(tZoneNumber) || level > mZONEMAININFO->ReturnMaxZoneLevelInfo(tZoneNumber))
					{
						mBASICUI->Insert1(900);
						return 1;
					}
					Off();
					if (!mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, tZoneNumber, tCoord))
					{
						mZONEMOVEINFO->SetFirstCoord(tZoneNumber, tCoord);
					}
					if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
					{
						mMYINFO->Teleport(9, 0, tZoneNumber, tCoord);
					}
					return 1;
				}
			}
		}
		return result;
	case 10:
		result = 1;
		mMYINFO->AdjustScreenCoord(299, 385, 59, &uX, &uY);
		if (bIsClick[10])
		{
			bIsClick[10] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 235, uY + 24, mX, mY))
				uType = 1;
		}
		else if (bIsClick[45])
		{
			bIsClick[45] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 71, uY + 605, mX, mY))
				uType = 7;
		}
		else if (bIsClick[46])
		{
			bIsClick[46] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 168, uY + 605, mX, mY))
				uType = 10;
		}
		else
		{
			switch (mMYINFO->mUseAvatar.aTribe)
			{
			case 0:
				v80 = mMYINFO->mPresentZoneNumber;
				mMYINFO->mPresentZoneNumber = 1;
				break;
			case 1:
				v80 = mMYINFO->mPresentZoneNumber;
				mMYINFO->mPresentZoneNumber = 6;
				break;
			case 2:
				v80 = mMYINFO->mPresentZoneNumber;
				mMYINFO->mPresentZoneNumber = 11;
				break;
			case 3:
				v80 = mMYINFO->mPresentZoneNumber;
				mMYINFO->mPresentZoneNumber = 140;
				break;
			}
			for (index01 = 0; ; ++index01)
			{
				if (index01 >= mNPCUI->ReturnGuardMoveNum2())
				{
					mMYINFO->mPresentZoneNumber = v80;
					return 0;
				}
				if (bIsClick[index01 + 11])
					break;
			}
			bIsClick[index01 + 11] = 0;
			if (mX > uX + 37 && mX < uX + 217 && mY > uY + 18 * index01 + 21 && mY < uY + 18 * index01 + 33)
			{
				a3 = mNPCUI->ReturnGuardMoveZoneNumber2(index01);
				if (a3)
				{
					if (level >= mZONEMAININFO->ReturnMinZoneLevelInfo(a3) && level <= mZONEMAININFO->ReturnMaxZoneLevelInfo(a3))
					{
						switch (index01)
						{
#ifndef USE_FREE_ZONE101
						case 1:
							if (mMYINFO->mUseAvatar.aLevel2 <= 0 || mMYINFO->mUseAvatar.aZone101Time >= 1)
								goto LABEL_519;
							goto LABEL_512;
						case 2:
							if (mMYINFO->mUseAvatar.aLevel2 <= 0 || mMYINFO->mUseAvatar.aZone101Time >= 1)
								goto LABEL_519;
							goto LABEL_512;
						case 3:
							if (mMYINFO->mUseAvatar.aLevel2 <= 0 || mMYINFO->mUseAvatar.aZone101Time >= 1)
								goto LABEL_519;
							goto LABEL_512;
						case 4:
							if (mMYINFO->mUseAvatar.aLevel2 > 0 && mMYINFO->mUseAvatar.aZone101Time < 1)
								goto LABEL_512;
							goto LABEL_519;
						case 5:
							if (mMYINFO->mUseAvatar.aLevel2 <= 0 || mMYINFO->mUseAvatar.aZone101Time >= 1)
								goto LABEL_519;
							goto LABEL_512;
						case 6:
							if (mMYINFO->mUseAvatar.aLevel2 > 0 && mMYINFO->mUseAvatar.aZone101Time < 1)
								goto LABEL_512;
							goto LABEL_519;
						case 7:
							if (mMYINFO->mUseAvatar.aLevel2 <= 0 || mMYINFO->mUseAvatar.aZone101Time >= 1)
								goto LABEL_519;
							goto LABEL_512;
						case 8:
							if (mMYINFO->mUseAvatar.aLevel2 > 0 && mMYINFO->mUseAvatar.aZone101Time < 1)
								goto LABEL_512;
							goto LABEL_519;
						case 9:
							if (mMYINFO->mUseAvatar.aLevel2 <= 0 || mMYINFO->mUseAvatar.aZone101Time >= 1)
								goto LABEL_519;
						LABEL_512:
							v74 = mFONTCOLOR[0].mSystemColor[0];
							v50 = mMESSAGE->Return(483);
							mBASICUI->Insert1(v50, v74);
							mMYINFO->mPresentZoneNumber = v80;
							return 1;
#else
						case 1://Solemn Ground
						case 2://Odawa Cave 1st
						case 3://Odawa Cave 2nd
						case 4://Odawa Cave 3rd
						case 5://Odawa Cave 4th
						case 6://Odawa Cave 5th
						case 7://Odawa Cave 6th
						case 8://Odawa Cave 7th
						case 9://Odawa Cave 8th
							goto LABEL_519;
#endif
						case 10:
						case 11:
						case 12:
						case 13:
							if (mMYINFO->mLoginPremium == 2 || mMYINFO->mUseAvatar.aPremium >= 1 || mMYINFO->mLoginPremium == 3 || mMYINFO->mUseAvatar.aZone126Time >= 1)
								goto LABEL_519;
							mBASICUI->Insert1(814);
							mMYINFO->mPresentZoneNumber = v80;
							return 1;
						case 17:
							if (mMYINFO->mUseAvatar.aZone050Time2 >= 1)
								goto LABEL_519;
							mBASICUI->Insert1("[SYSTEM] No fishing time left.");
							mMYINFO->mPresentZoneNumber = v80;
							return 1;
						default:
						LABEL_519:
							if (v80 == a3)
							{
							LABEL_302:
								mBASICUI->Insert1(901);
								mMYINFO->mPresentZoneNumber = v80;
								return 1;
							}
							if (!mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, a3, tCoord))
								mZONEMOVEINFO->SetFirstCoord(a3, tCoord);
							if (!mMYINFO->mMoveZoneState)
							{
								mMYINFO->Teleport(9, 0, a3, tCoord);
							}
							break;
						}
					LABEL_307:
						Off();
						mMYINFO->mPresentZoneNumber = v80;
					}
					else
					{
					LABEL_212:
						mBASICUI->Insert1(227);
						mMYINFO->mPresentZoneNumber = v80;
					}
				}
				else
				{
					mMYINFO->mPresentZoneNumber = v80;
				}
			}
			else
			{
				mMYINFO->mPresentZoneNumber = v80;
			}
		}
		return result;
	case 11: /*Faction Transfer*/
		result = 1;
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		uX -= 300;
		uY += 100;
		if (bIsClick[10])
		{
			bIsClick[10] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 86, uY + 40, mX, mY))
			{
				if (mFTransferTribe > 0)
					--mFTransferTribe;
			}
		}
		else if (bIsClick[11])
		{
			bIsClick[11] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 184, uY + 40, mX, mY))
			{
				if (mFTransferTribe < 2)
					++mFTransferTribe;
			}
		}
		else if (bIsClick[16])
		{
			bIsClick[16] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 146, uY + 85, mX, mY))
			{
				if (mFTransferTribe < 0 && mFTransferTribe > 2)
				{
					mBASICUI->Insert1(1507);
				}
				if (mMYINFO->mUseAvatar.aPreviousTribe == mFTransferTribe)
					goto LABEL_351;
				if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
				{
					mTRANSFER->T_USE_INVENTORY_ITEM_SEND(mMYINFO->mUseInventoryPage, mMYINFO->mUseInventoryIndex, mFTransferTribe);
					mMYINFO->mCheckSendItemPacket = 1;
					mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
					uType = 1;
				}
			}
		}
		else
		{
			if (!bIsClick[17])
				return 0;
			bIsClick[17] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 213, uY + 85, mX, mY))
				uType = 1;
		}
		return result;
	default:
		return result;
	}
}

BOOL INVENUI::RBUTTONUP(int mX, int mY)
{
	return 0;
}

BOOL INVENUI::KEYBOARD(void)
{
	BOOL result;
	DWORD j;
	DWORD i;

	if (mActive)
	{
		for (i = 0; i < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[i].dwData & 0x80) == 0; ++i)
			;
		if (i == mGXD->mKeyboardBufferedDataNum)
		{
			result = 0;
		}
		else if (mGXD->mKeyboardBufferedData[i].dwOfs == DIK_I)
		{
			Off();
			result = 1;
		}
		else
		{
			result = 0;
		}
	}
	else if (mMAIN->mMainMode == 6 && mMAIN->mSubMode == 4)
	{
		for (j = 0; j < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[j].dwData & 0x80) == 0; ++j)
			;
		if (j == mGXD->mKeyboardBufferedDataNum)
		{
			result = 0;
		}
		else if (mGXD->mKeyboardBufferedData[j].dwOfs == DIK_I)
		{
			mUI->OffAllSubUI(0);
			Set();
			result = 1;
		}
		else
		{
			result = 0;
		}
	}
	else
	{
		result = 0;
	}
	return result;
}

void INVENUI::Draw(int mX, int mY)
{
	int v106;
	int v107;
	int v108;
	int v111;
	int v112;
	ITEM_INFO* v113;
	ITEM_INFO* v114;
	ITEM_INFO* v115;
	ITEM_INFO* v116;
	ITEM_INFO* v117;
	int tColorNumber;
	SKILL_INFO* v120;
	SKILL_INFO* v121;
	char tString[1000];
	int v124;
	int index01, index02;
	int v126;
	int v127;
	int tAlliance;
	int tZoneNumber;

	if (!mActive)
		return;
	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[299], uX, uY, mX, mY))
		mPOINTER->Set(0);
	GIMAGE2D::Display(&mGDATA->mUI_MAIN[299], uX, uY);
#ifndef USE_GUILD_LOGO
	if (strcmp(mMYINFO->mUseAvatar.aGuildName, aEmptyChar))
	{
		if (mMYINFO->mUseAvatar.aGuildMarkEffect)
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[2593], uX + 30, uY + 412);
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[2594], uX + 50, uY + 412);
		}
		else
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[2592], uX + 30, uY + 412);
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[2595], uX + 50, uY + 412);
		}
	}
#endif
	switch (uSubType)
	{
	case 1:
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[2412], uX + 135, uY + 169);
		for (index01 = 0; index01 < 9; ++index01)
		{
			if (mMYINFO->mUseAvatar.aEquip[index01][0] >= 1)
			{
				v113 = mITEM->Search(mMYINFO->mUseAvatar.aEquip[index01][0]);
				if (v113)
				{
					v127 = v113->iDataNumber2D - 1;
					Img2::Display(v127, uEquipOffset[index01].uX, uEquipOffset[index01].uY);
				}
			}
		}
		break;
	case 2:
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[2413], uX + 173, uY + 169);
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[2409], uX + 28, uY + 56);
		for (index01 = 9; index01 < 13; ++index01)
		{
			if (mMYINFO->mUseAvatar.aEquip[index01][0] >= 1)
			{
				v114 = mITEM->Search(mMYINFO->mUseAvatar.aEquip[index01][0]);
				if (v114)
				{
					v127 = v114->iDataNumber2D - 1;
					Img2::Display(v127, uEquipOffset[index01].uX, uEquipOffset[index01].uY);
				}
			}
		}
		break;
	case 3:
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[2414], uX + 211, uY + 169);
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[2410], uX + 28, uY + 56);
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[2411], uX + 70, uY + 38);
		for (index01 = 0; index01 < MAX_TRADE_SLOT_NUM; ++index01)
		{
			if (mMYINFO->mUseAvatar.aTrade[index01][0] >= 1)
			{
				v115 = mITEM->Search(mMYINFO->mUseAvatar.aTrade[index01][0]);
				if (v115)
				{
					v127 = v115->iDataNumber2D - 1;
					v108 = v115->iSort;
					if (v108 == 2 || v108 == 7 || v108 == 11)
						Img2::Display(v127, uX + 54 * (index01 % 4) + 44, uY + 55 * (index01 / 4) + 73);
					else
						Img2::Display(v127, uX + 54 * (index01 % 4) + 31, uY + 55 * (index01 / 4) + 60);
					switch (v115->iSort)
					{
					case 2:
						if (mMYINFO->mUseAvatar.aTrade[index01][1] > 0)
						{
							sprintf(tString, "%d", mMYINFO->mUseAvatar.aTrade[index01][1]);
							mUTIL->DrawFont2D(tString, uX + 54 * (index01 % 4) + 58, uY + 55 * (index01 / 4) + 87, 1);
						}
						break;
#ifdef USE_MATS_999                               
					case 99:
						if (mMYINFO->mUseAvatar.aTrade[index01][1] > 0)
						{
							sprintf(tString, "%d", mMYINFO->mUseAvatar.aTrade[index01][1]);
							mUTIL->DrawFont2D(tString, uX + 54 * (index01 % 4) + 44, uY + 55 * (index01 / 4) + 93, 1);
						}
						break;
#endif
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
						if (!CheckPossibleEquipItem(v115, -1))
							GIMAGE2D::Display(&mGDATA->mUI_MAIN[304], uX + 54 * (index01 % 4) + 31, uY + 55 * (index01 / 4) + 60);
						break;
					default:
						continue;
					}
				}
			}
		}
		mUTIL->ChangeMoneyToString(mMYINFO->mUseAvatar.aTradeMoney, tString, &tColorNumber);
		mUTIL->DrawFont2D(tString, (uX + 236) - mUTIL->ReturnStringLength(tString), (uY + 44), tColorNumber);
		mUTIL->ChangeMoneyToString(mMYINFO->mUseAvatar.aBigTradeMoney, tString, &tColorNumber);
		mUTIL->DrawFont2D(tString, (uX + 115) - mUTIL->ReturnStringLength(tString), (uY + 44), tColorNumber);
		if (bIsClick[0])
		{
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[301], uX + 123, uY + 37, mX, mY))
				GIMAGE2D::Display(&mGDATA->mUI_MAIN[301], uX + 123, uY + 37);
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3473], uX + 67, uY + 37, mX, mY))
				GIMAGE2D::Display(&mGDATA->mUI_MAIN[3474], uX + 67, uY + 37);
		}
		else
		{
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[300], uX + 123, uY + 37, mX, mY))
				GIMAGE2D::Display(&mGDATA->mUI_MAIN[300], uX + 123, uY + 37);
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3473], uX + 67, uY + 37, mX, mY))
				GIMAGE2D::Display(&mGDATA->mUI_MAIN[3473], uX + 67, uY + 37);
		}
		break;
	}
	if (mIsOpenPetBag)
	{
		if (uSubType == 1)
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[3741], uX + 30, uY + 151);
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[3742], uX - 286, uY);
		for (index01 = 0; index01 < 10; ++index01)
		{
			if (mMYINFO->mUseAvatar.aPetBag[10 * mPetBagPage + index01] >= 1)
			{
				v116 = mITEM->Search(mMYINFO->mUseAvatar.aPetBag[10 * mPetBagPage + index01]);
				if (v116)
				{
					v127 = v116->iDataNumber2D - 1;
					Img2::Display(v127, uX + 55 * (index01 % 5) - 267, uY + 55 * (index01 / 5) + 41);
#ifdef USE_MATS_999  
					if (v116->iSort == 99)
					{
						sprintf(tString, "%d", 1);
						mUTIL->DrawFont2D(tString, uX + 55 * (index01 % 5) - 267 + 20, uY + 55 * (index01 / 5) + 41 + 37, 1);
						continue;
					}
#endif
				}
			}
		}
		if (bIsClick[3])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX - 278, uY + 6);
		v111 = 1;
		if (mMYINFO->mUseAvatar.aPetBagDate)
			v111 = 2;
		sprintf(tString, "%d / %d", mPetBagPage + 1, v111);
		mUTIL->DrawFont2D(tString, (uX - 131) - mUTIL->ReturnStringLength(tString) / 2, (uY + 171), 3);
		if (bIsClick[4])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX - 189, uY + 167);
		if (bIsClick[5])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX - 91, uY + 167);
	}
	v107 = uIndex;
	if (v107)
	{
		if (v107 == 1)
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[2403], uX + 80, uY + 173);
	}
	else
	{
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[2402], uX + 30, uY + 173);
	}
	for (index01 = 0; index01 < MAX_INVENTORY_SLOT_NUM; ++index01)
	{
		if (mMYINFO->mUseAvatar.aInventory[uIndex][index01][0] >= 1)
		{
			v117 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[uIndex][index01][0]);
			if (v117)
			{
				v127 = v117->iDataNumber2D - 1;
				Img2::Display(v127, uX + 26 * mMYINFO->mUseAvatar.aInventory[uIndex][index01][1] + 34, uY + 26 * mMYINFO->mUseAvatar.aInventory[uIndex][index01][2] + 193);

#ifdef USE_DRAW_ENCHANT
				BOOL tDrawEnchant = FALSE;
				int tISValue = mUTIL->ReturnISValue(mMYINFO->mUseAvatar.aInventory[uIndex][index01][4]);
#endif

				switch (v117->iSort)
				{
				case 2:
					if (mMYINFO->mUseAvatar.aInventory[uIndex][index01][3] > 0)
					{
						sprintf(tString, "%d", mMYINFO->mUseAvatar.aInventory[uIndex][index01][3]);
						mUTIL->DrawFont2D(tString, uX + 26 * mMYINFO->mUseAvatar.aInventory[uIndex][index01][1] + 48, uY + 26 * mMYINFO->mUseAvatar.aInventory[uIndex][index01][2] + 207, 1);
					}
					break;
#ifdef USE_MATS_999
				case 99:
					if (mMYINFO->mUseAvatar.aInventory[uIndex][index01][3] > 0)
					{
						sprintf(tString, "%d", mMYINFO->mUseAvatar.aInventory[uIndex][index01][3]);
						mUTIL->DrawFont2D(tString, uX + 26 * mMYINFO->mUseAvatar.aInventory[uIndex][index01][1] + 48, uY + 26 * mMYINFO->mUseAvatar.aInventory[uIndex][index01][2] + 207 + 20, 1);
					}
					break;
#endif
				case 6:
				case 8:
				case 9:
				case 10:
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
					if (!CheckPossibleEquipItem(v117, -1))
						GIMAGE2D::Display(&mGDATA->mUI_MAIN[304], uX + 26 * mMYINFO->mUseAvatar.aInventory[uIndex][index01][1] + 34, uY + 26 * mMYINFO->mUseAvatar.aInventory[uIndex][index01][2] + 193);
#ifdef USE_DRAW_ENCHANT
					if (v117->iSort != 22 && tISValue > 0)
					{
						tDrawEnchant = TRUE;
						sprintf(tString, "+%d", tISValue * 3);
						mUTIL->DrawFont2D(tString, uX + 26 * mMYINFO->mUseAvatar.aInventory[uIndex][index01][1] + 34, uY + 26 * mMYINFO->mUseAvatar.aInventory[uIndex][index01][2] + 193, 1);
					}
#endif
					break;
				case 7:
				case 11:
					if (!CheckPossibleEquipItem(v117, -1))
						GIMAGE2D::Display(&mGDATA->mUI_MAIN[347], uX + 26 * mMYINFO->mUseAvatar.aInventory[uIndex][index01][1] + 34, uY + 26 * mMYINFO->mUseAvatar.aInventory[uIndex][index01][2] + 193);
#ifdef USE_DRAW_ENCHANT
					if (v117->iSort != 22 && tISValue > 0)
					{
						tDrawEnchant = TRUE;
						sprintf(tString, "+%d", tISValue * 3);
						mUTIL->DrawFont2D(tString, uX + 26 * mMYINFO->mUseAvatar.aInventory[uIndex][index01][1] + 34, uY + 26 * mMYINFO->mUseAvatar.aInventory[uIndex][index01][2] + 193, 1);
					}
#endif
					break;
				}
				v106 = v117->iIndex;
				if ((v106 >= 18124 && v106 <= 18132) || (v106 >= 93301 && v106 <= 93399))
				{
				}
				else if (v117->iIndex > 2148)
				{
					if (v106 > 17703 || v106 < 17701 && (v106 < 7003 || v106 > 7005))
						continue;
				}
				else if (v106 < 2146)
				{
					if (v106 > 1803)
					{
						if (v106 < 1891 || v106 > 1893)
							continue;
					}
					else if (v106 < 1801 && (v106 < 301 || v106 > 399))
					{
						continue;
					}
				}
				if (!CheckPossibleEquipItem(v117, -1))
					GIMAGE2D::Display(&mGDATA->mUI_MAIN[304], uX + 26 * mMYINFO->mUseAvatar.aInventory[uIndex][index01][1] + 34, uY + 26 * mMYINFO->mUseAvatar.aInventory[uIndex][index01][2] + 193);
#ifdef USE_DRAW_ENCHANT
				if (!tDrawEnchant && v117->iSort != 22 && tISValue > 0)
				{
					tDrawEnchant = TRUE;
					sprintf(tString, "+%d", tISValue * 3);
					mUTIL->DrawFont2D(tString, uX + 26 * mMYINFO->mUseAvatar.aInventory[uIndex][index01][1] + 34, uY + 26 * mMYINFO->mUseAvatar.aInventory[uIndex][index01][2] + 193, 1);
				}
#endif
			}
		}
	}
	mUTIL->ChangeMoneyToString(mMYINFO->mUseAvatar.aMoney, tString, &tColorNumber);
	mUTIL->DrawFont2D(tString, (uX + 236) - mUTIL->ReturnStringLength(tString), (uY + 415), tColorNumber);

	mUTIL->ChangeMoneyToString(mMYINFO->mUseAvatar.aBigMoney, tString, &tColorNumber);
	mUTIL->DrawFont2D(tString, (uX + 115) - mUTIL->ReturnStringLength(tString), (uY + 415), tColorNumber);

	if (bIsClick[1])
	{
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[301], uX + 123, uY + 410, mX, mY))
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[301], uX + 123, uY + 410);
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3474], uX + 65, uY + 410, mX, mY))
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[3474], uX + 65, uY + 410);
	}
	else
	{
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[300], uX + 123, uY + 410, mX, mY))
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[300], uX + 123, uY + 410);
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3473], uX + 65, uY + 410, mX, mY))
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[3473], uX + 65, uY + 410);
	}
	if (bIsClick[2])
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 229, uY + 6);
	switch (uType)
	{
	case 2:
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		uX -= 100;
		uY += 100;
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[749], uX, uY, mX, mY))
			mPOINTER->Set(0);
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[749], uX, uY);
		switch (mSelectSkillType)
		{
		case 0:
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[318], uX + 13, uY + 18);
			break;
		case 1:
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[319], uX + 111, uY + 18);
			sprintf(tString, "%d / %d", 1, 2);
			mUTIL->DrawFont2D(tString, (uX + 167) - mUTIL->ReturnStringLength(tString) / 2, (uY + 377), 3);
			break;
		case 2:
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[320], uX + 209, uY + 18);
			break;
		case 3:
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[319], uX + 111, uY + 18);
			sprintf(tString, "%d / %d", 2, 2);
			mUTIL->DrawFont2D(tString, (uX + 167) - mUTIL->ReturnStringLength(tString) / 2, (uY + 377), 3);
			break;
		default:
			break;
		}
		for (index01 = 10 * mSelectSkillType; index01 < 10 * mSelectSkillType + 10; ++index01)
		{
			if (mMYINFO->mUseAvatar.aSkill[index01][0] >= 1)
			{
				v120 = mSKILL->Search(mMYINFO->mUseAvatar.aSkill[index01][0]);
				if (v120)
				{
					if (index01 == mSelectSkillSlot)
						v127 = v120->sDataNumber2D + 2;
					else
						v127 = v120->sDataNumber2D + 1;
					GIMAGE2D::Display(&mGDATA->mUI_ICON[v127], uX + 28, uY + 30 * (index01 - 10 * mSelectSkillType) + 58);
					strcpy(tString, v120->sName);
					if (index01 == mSelectSkillSlot)
					{
						tColorNumber = 3;
					}
					else
					{
						tColorNumber = 1;
					}
					mUTIL->DrawFont2D(tString, (uX + 181) - mUTIL->ReturnStringLength(tString) / 2, (uY + 30 * (index01 - 10 * mSelectSkillType) + 63), tColorNumber);
				}
			}
		}
		if (bIsClick[10])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 311, uY + 6);
		if (bIsClick[11])
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[751], uX + 268, uY + 377);
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2628], uX + 268, uY + 377, mX, mY))
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[750], uX + 268, uY + 377);
		}
		else
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[2628], uX + 268, uY + 377);
		}
		if (bIsClick[20])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 109, uY + 373);
		if (bIsClick[21])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 207, uY + 373);
		break;
	case 3:
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		uX -= 100;
		uY += 100;
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[749], uX, uY, mX, mY))
			mPOINTER->Set(0);
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[749], uX, uY);
		switch (mSelectSkillType)
		{
		case 0:
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[318], uX + 13, uY + 18);
			break;
		case 1:
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[319], uX + 111, uY + 18);
			sprintf(tString, "%d / %d", 1, 2);
			mUTIL->DrawFont2D(tString, (uX + 167) - mUTIL->ReturnStringLength(tString) / 2, (uY + 377), 3);
			break;
		case 2:
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[320], uX + 209, uY + 18);
			break;
		case 3:
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[319], uX + 111, uY + 18);
			sprintf(tString, "%d / %d", 2, 2);
			mUTIL->DrawFont2D(tString, (uX + 167) - mUTIL->ReturnStringLength(tString) / 2, (uY + 377), 3);
			break;
		default:
			break;
		}
		for (index01 = 10 * mSelectSkillType; index01 < 10 * mSelectSkillType + 10; ++index01)
		{
			if (mMYINFO->mUseAvatar.aSkill[index01][0] >= 1)
			{
				v121 = mSKILL->Search(mMYINFO->mUseAvatar.aSkill[index01][0]);
				if (v121)
				{
					if (index01 == mSelectSkillSlot)
						v127 = v121->sDataNumber2D + 2;
					else
						v127 = v121->sDataNumber2D + 1;
					GIMAGE2D::Display(&mGDATA->mUI_ICON[v127], uX + 28, uY + 30 * (index01 - 10 * mSelectSkillType) + 58);
					strcpy(tString, v121->sName);
					mUTIL->DrawFont2D(tString, (uX + 181) - mUTIL->ReturnStringLength(tString) / 2, (uY + 30 * (index01 - 10 * mSelectSkillType) + 63), tColorNumber);
				}
			}
		}
		if (bIsClick[10])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 311, uY + 6);
		if (bIsClick[11])
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[2626], uX + 268, uY + 377);
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2629], uX + 268, uY + 377, mX, mY))
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[2625], uX + 268, uY + 377);
		}
		else
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[2629], uX + 268, uY + 377);
		}
		if (bIsClick[20])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 109, uY + 373);
		if (bIsClick[21])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 207, uY + 373);
		break;
	case 4:
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		uX -= 100;
		uY += 100;
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2624], uX, uY, mX, mY))
			mPOINTER->Set(0);
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[2624], uX, uY);
		switch (mSelectStatusType)
		{
		case 1:
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[1657], uX + 80, uY + 106);
			break;
		case 2:
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[1657], uX + 188, uY + 106);
			break;
		case 3:
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[1657], uX + 80, uY + 128);
			break;
		case 4:
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[1657], uX + 188, uY + 128);
			break;
		default:
			break;
		}
		if (bIsClick[10])
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[836], uX + 134, uY + 177);
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[835], uX + 134, uY + 177, mX, mY))
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[835], uX + 134, uY + 177);
		}
		if (bIsClick[11])
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[838], uX + 191, uY + 177);
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[837], uX + 191, uY + 177, mX, mY))
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[837], uX + 191, uY + 177);
		}
		break;
	case 5:
		mMYINFO->AdjustScreenCoord(299, 385, 59, &uX, &uY);
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1190], uX, uY, mX, mY))
			mPOINTER->Set(0);
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[1190], uX, uY);
		if (bIsClick[10])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 235, uY + 24);
		if (bIsClick[45])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 71, uY + 605);
		if (bIsClick[46])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 168, uY + 605);
		sprintf(tString, "%d / %d", 1, 3);
		mUTIL->DrawFont2D(tString, (uX + 128) - mUTIL->ReturnStringLength(tString) / 2, (uY + 608), 3);
		for (index01 = 0; index01 < 15; ++index01)
		{
			tZoneNumber = mTeleportScroll[mMYINFO->mUseAvatar.aTribe][index01];
			//if ( mInvCfg[13 * mMYINFO->mUseAvatar.aTribe + 13 + index01] )
			if (tZoneNumber)
			{
				if (bIsClick[index01 + 11])
				{
					tColorNumber = 2;
				}
				else if (mX <= uX + 37 || mX >= uX + 217 || mY <= uY + 18 * index01 + 44 || mY >= uY + 18 * index01 + 56)
				{
					tColorNumber = 1;
				}
				else
				{
					tColorNumber = 3;
				}
				//strcpy(tString, mZONENAME->Return(mInvCfg[13 * mMYINFO->mUseAvatar.aTribe + 13 + index01]));
				strcpy(tString, mZONENAME->Return(tZoneNumber));
				mUTIL->DrawFont2D(tString, (uX + 127) - mUTIL->ReturnStringLength(tString) / 2, (uY + 18 * index01 + 44), tColorNumber);
			}
		}
		tAlliance = mPLAY->ReturnAllianceTribe(mMYINFO->mUseAvatar.aTribe);
		if (tAlliance != -1)
		{
			//for ( index01 = 13; index01 < 17; ++index01 )
			for (index01 = 0; index01 < 4; ++index01)
			{
				index02 = 15 + index01;
				tZoneNumber = mTeleportScroll[tAlliance][index01];
				//if ( mInvCfg[13 * tAlliance + index01] )
				if (tZoneNumber)
				{
					if (bIsClick[index01 + 11])
					{
						tColorNumber = 2;
					}
					else if (mX <= uX + 37 || mX >= uX + 217 || mY <= uY + 18 * index02 + 44 || mY >= uY + 18 * index02 + 56)
					{
						tColorNumber = 1;
					}
					else
					{
						tColorNumber = 3;
					}
					//strcpy(tString, mZONENAME->Return(mInvCfg[13 * tAlliance + index01]));
					strcpy(tString, mZONENAME->Return(tZoneNumber));
					mUTIL->DrawFont2D(tString, (uX + 127) - mUTIL->ReturnStringLength(tString) / 2, (uY + 18 * index02 + 44), tColorNumber);
				}
			}
		}
		break;
	case 6:
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		uX -= 100;
		uY += 100;
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1192], uX, uY, mX, mY))
			mPOINTER->Set(0);
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[1192], uX, uY);
		if (mMYINFO->mUseAvatar.aPreviousTribe)
		{
			if (mMYINFO->mUseAvatar.aPreviousTribe == 1)
			{
				if (mChangeGenderType)
				{
					v124 = mChangeFaceType + 1261;
					v112 = mChangeHeadType + 1266;
				}
				else
				{
					v124 = mChangeFaceType + 1240;
					v112 = mChangeHeadType + 1248;
				}
			}
			else if (mMYINFO->mUseAvatar.aPreviousTribe == 2)
			{
				if (mChangeGenderType)
				{
					v124 = mChangeFaceType + 1307;
					v112 = mChangeHeadType + 1315;
				}
				else
				{
					v124 = mChangeFaceType + 1286;
					v112 = mChangeHeadType + 1299;
				}
			}
		}
		else
		{
			if (mChangeGenderType)
			{
				v124 = mChangeFaceType + 1215;
				v112 = mChangeHeadType + 1220;
			}
			else
			{
				v124 = mChangeFaceType + 1194;
				v112 = mChangeHeadType + 1202;
			}
		}
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[v124], uX + 95, uY + 37);
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[v112], uX + 95, uY + 37);
		if (bIsClick[10])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 86, uY + 152);
		if (bIsClick[11])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 184, uY + 152);
		if (bIsClick[12])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 86, uY + 174);
		if (bIsClick[13])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 184, uY + 174);
		if (bIsClick[14])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 86, uY + 196);
		if (bIsClick[15])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 184, uY + 196);
		if (bIsClick[16])
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[10], uX + 146, uY + 231);
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 146, uY + 231, mX, mY))
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[9], uX + 146, uY + 231);
		}
		if (bIsClick[17])
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[13], uX + 213, uY + 231);
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 213, uY + 231, mX, mY))
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[12], uX + 213, uY + 231);
		}
		strcpy(tString, mChangeGenderType ? mMESSAGE->Return(27) : mMESSAGE->Return(26));
		mUTIL->DrawFont2D(tString, (uX + 144) - mUTIL->ReturnStringLength(tString) / 2, (uY + 155), 1);

		sprintf(tString, "%c %s", mChangeHeadType + 65, mMESSAGE->Return(28));
		mUTIL->DrawFont2D(tString, (uX + 144) - mUTIL->ReturnStringLength(tString) / 2, (uY + 177), 1);

		sprintf(tString, "%c %s", mChangeFaceType + 65, mMESSAGE->Return(28));
		mUTIL->DrawFont2D(tString, (uX + 144) - mUTIL->ReturnStringLength(tString) / 2, (uY + 199), 1);

		break;
	case 7:
		mMYINFO->AdjustScreenCoord(299, 385, 59, &uX, &uY);
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1190], uX, uY, mX, mY))
			mPOINTER->Set(0);
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[1190], uX, uY);
		if (bIsClick[10])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 235, uY + 24);
		if (bIsClick[45])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 71, uY + 605);
		if (bIsClick[46])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 168, uY + 605);
		sprintf(tString, "%d / %d", 2, 3);
		mUTIL->DrawFont2D(tString, (uX + 128) - mUTIL->ReturnStringLength(tString) / 2, (uY + 608), 3);
		switch (mMYINFO->mUseAvatar.aTribe)
		{
		case 0:
			v126 = mMYINFO->mPresentZoneNumber;
			mMYINFO->mPresentZoneNumber = 1;
			break;
		case 1:
			v126 = mMYINFO->mPresentZoneNumber;
			mMYINFO->mPresentZoneNumber = 6;
			break;
		case 2:
			v126 = mMYINFO->mPresentZoneNumber;
			mMYINFO->mPresentZoneNumber = 11;
			break;
		case 3:
			v126 = mMYINFO->mPresentZoneNumber;
			mMYINFO->mPresentZoneNumber = 140;
			break;
		}
		for (index01 = 0; index01 < mNPCUI->ReturnGuardMoveNum(); ++index01)
		{
			if (mNPCUI->ReturnGuardMoveZoneNumber(index01))
			{
				if (bIsClick[index01 + 11])
					tColorNumber = 2;
				else
					tColorNumber = mX <= uX + 37 || mX >= uX + 217 || mY <= uY + 18 * index01 + 21 || mY >= uY + 18 * index01 + 33 ? 1 : 3;
				strcpy(tString, mNPCUI->ReturnGuardMoveContent(index01));
				mUTIL->DrawFont2D(tString, (uX + 127) - mUTIL->ReturnStringLength(tString) / 2, (uY + 18 * index01 + 21), tColorNumber);
				if (mNPCUI->ReturnGuardMoveZoneNumber(index01) == 84 && GetTickCount() - mNPCUI->unkB00 > 3000)
				{
					mNPCUI->unkB00 = GetTickCount();
					mTRANSFER->T_GET_ZONE_CONNECT_USER_SEND(84);
				}
			}
		}
		mMYINFO->mPresentZoneNumber = v126;
		break;
	case 8:
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		uX -= 100;
		uY += 100;
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1192], uX, uY, mX, mY))
			mPOINTER->Set(0);
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[3414], uX, uY);
		if (mMYINFO->mUseAvatar.aPreviousTribe)
		{
			if (mMYINFO->mUseAvatar.aPreviousTribe == 1)
			{
				if (mMYINFO->mUseAvatar.aGender)
				{
					if (mMYINFO->mUseAvatar.aGender == 1)
					{
						v124 = mChangeFaceType + 1261;
						v112 = mChangeHeadType + 1266;
					}
				}
				else
				{
					v124 = mChangeFaceType + 1240;
					v112 = mChangeHeadType + 1248;
				}
			}
			else if (mMYINFO->mUseAvatar.aPreviousTribe == 2)
			{
				if (mMYINFO->mUseAvatar.aGender)
				{
					if (mMYINFO->mUseAvatar.aGender == 1)
					{
						v124 = mChangeFaceType + 1307;
						v112 = mChangeHeadType + 1315;
					}
				}
				else
				{
					v124 = mChangeFaceType + 1286;
					v112 = mChangeHeadType + 1299;
				}
			}
		}
		else if (mMYINFO->mUseAvatar.aGender)
		{
			if (mMYINFO->mUseAvatar.aGender == 1)
			{
				v124 = mChangeFaceType + 1215;
				v112 = mChangeHeadType + 1220;
			}
		}
		else
		{
			v124 = mChangeFaceType + 1194;
			v112 = mChangeHeadType + 1202;
		}
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[v124], uX + 95, uY + 37);
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[v112], uX + 95, uY + 37);
		if (bIsClick[10])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 86, uY + 152);
		if (bIsClick[11])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 184, uY + 152);
		if (bIsClick[12])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 86, uY + 174);
		if (bIsClick[13])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 184, uY + 174);
		if (bIsClick[14])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 86, uY + 196);
		if (bIsClick[15])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 184, uY + 196);
		if (bIsClick[16])
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[10], uX + 146, uY + 231);
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 146, uY + 231, mX, mY))
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[9], uX + 146, uY + 231);
		}
		if (bIsClick[17])
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[13], uX + 213, uY + 231);
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 213, uY + 231, mX, mY))
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[12], uX + 213, uY + 231);
		}
		sprintf(tString, "%c %s", mChangeHeadType + 65, mMESSAGE->Return(28));
		mUTIL->DrawFont2D(tString, (uX + 144) - mUTIL->ReturnStringLength(tString) / 2, (uY + 177), 1);

		sprintf(tString, "%c %s", mChangeFaceType + 65, mMESSAGE->Return(28));
		mUTIL->DrawFont2D(tString, (uX + 144) - mUTIL->ReturnStringLength(tString) / 2, (uY + 199), 1);

		break;
	case 9:
		mMYINFO->AdjustScreenCoord(299, 385, 59, &uX, &uY);
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1190], uX, uY, mX, mY))
			mPOINTER->Set(0);
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[1190], uX, uY);
		if (bIsClick[10])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 235, uY + 24);
		for (index01 = 0; index01 < ARRAYSIZE(mDungeonScroll[0]); ++index01)
		{
			tZoneNumber = mDungeonScroll[mMYINFO->mUseAvatar.aTribe][index01];
			//if ( mInvCfg[14 * mMYINFO->mUseAvatar.aTribe + 65 + index01] )
			if (tZoneNumber)
			{
				if (bIsClick[index01 + 11])
				{
					tColorNumber = 2;
				}
				else if (mX <= uX + 37 || mX >= uX + 217 || mY <= uY + 18 * index01 + 44 || mY >= uY + 18 * index01 + 56)
				{
					tColorNumber = 1;
				}
				else
				{
					tColorNumber = 3;
				}
				//strcpy(tString, mZONENAME->Return(mInvCfg[14 * mMYINFO->mUseAvatar.aTribe + 65 + index01]));
				strcpy(tString, mZONENAME->Return(tZoneNumber));
				mUTIL->DrawFont2D(tString, (uX + 127) - mUTIL->ReturnStringLength(tString) / 2, (uY + 18 * index01 + 44), tColorNumber);
			}
		}
		tAlliance = mPLAY->ReturnAllianceTribe(mMYINFO->mUseAvatar.aTribe);
		if (tAlliance != -1)
		{
			//for ( index01 = 14; index01 < 28; ++index01 )
			for (index01 = 0; index01 < ARRAYSIZE(mDungeonScroll[0]); ++index01)
			{
				index02 = ARRAYSIZE(mDungeonScroll[0]) + index01;
				tZoneNumber = mDungeonScroll[tAlliance][index01];
				//if ( mInvCfg[14 * tAlliance + 51 + index01] )
				if (tZoneNumber)
				{
					if (bIsClick[index02 + 11])
					{
						tColorNumber = 2;
					}
					else if (mX <= uX + 37 || mX >= uX + 217 || mY <= uY + 18 * index02 + 44 || mY >= uY + 18 * index02 + 56)
					{
						tColorNumber = 1;
					}
					else
					{
						tColorNumber = 3;
					}
					//strcpy(tString, mZONENAME->Return(mInvCfg[14 * tAlliance + 51 + index01]));
					strcpy(tString, mZONENAME->Return(tZoneNumber));
					mUTIL->DrawFont2D(tString, (uX + 127) - mUTIL->ReturnStringLength(tString) / 2, (uY + 18 * index02 + 44), tColorNumber);
				}
			}
		}
		break;
	case 10:
		mMYINFO->AdjustScreenCoord(299, 385, 59, &uX, &uY);
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1190], uX, uY, mX, mY))
			mPOINTER->Set(0);
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[1190], uX, uY);
		if (bIsClick[10])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 235, uY + 24);
		if (bIsClick[45])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 71, uY + 605);
		if (bIsClick[46])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 168, uY + 605);
		sprintf(tString, "%d / %d", 3, 3);
		mUTIL->DrawFont2D(tString, (uX + 128) - mUTIL->ReturnStringLength(tString) / 2, (uY + 608), 3);

		switch (mMYINFO->mUseAvatar.aTribe)
		{
		case 0:
			v126 = mMYINFO->mPresentZoneNumber;
			mMYINFO->mPresentZoneNumber = 1;
			break;
		case 1:
			v126 = mMYINFO->mPresentZoneNumber;
			mMYINFO->mPresentZoneNumber = 6;
			break;
		case 2:
			v126 = mMYINFO->mPresentZoneNumber;
			mMYINFO->mPresentZoneNumber = 11;
			break;
		case 3:
			v126 = mMYINFO->mPresentZoneNumber;
			mMYINFO->mPresentZoneNumber = 140;
			break;
		}
		for (index01 = 0; index01 < mNPCUI->ReturnGuardMoveNum2(); ++index01)
		{
			if (mNPCUI->ReturnGuardMoveZoneNumber2(index01))
			{
				if (bIsClick[index01 + 11])
					tColorNumber = 2;
				else
					tColorNumber = mX <= uX + 37 || mX >= uX + 217 || mY <= uY + 18 * index01 + 21 || mY >= uY + 18 * index01 + 33 ? 1 : 3;
				strcpy(tString, mNPCUI->ReturnGuardMoveContent2(index01));
				mUTIL->DrawFont2D(tString, (uX + 127) - mUTIL->ReturnStringLength(tString) / 2, (uY + 18 * index01 + 21), tColorNumber);
				if (mNPCUI->ReturnGuardMoveZoneNumber2(index01) == 84 && GetTickCount() - mNPCUI->unkB00 > 3000)
				{
					mNPCUI->unkB00 = GetTickCount();
					mTRANSFER->T_GET_ZONE_CONNECT_USER_SEND(84);
				}
			}
		}
		mMYINFO->mPresentZoneNumber = v126;
		break;
	case 11: /*Faction Transfer*/
		mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
		uX -= 300;
		uY += 100;
		if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::UI_FTRANSFER], uX, uY, mX, mY))
			mPOINTER->Set(0);
		GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::UI_FTRANSFER], uX, uY);

		if (bIsClick[16])
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[10], uX + 146, uY + 85);
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 146, uY + 85, mX, mY))
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[9], uX + 146, uY + 85);
		}
		if (bIsClick[17])
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[13], uX + 213, uY + 85);
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 213, uY + 85, mX, mY))
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[12], uX + 213, uY + 85);
		}

		strcpy(tString, mMESSAGE->Return(1672 + mFTransferTribe));
		mUTIL->DrawFont2D(tString, (uX + 144) - mUTIL->ReturnStringLength(tString) / 2, (uY + 40), 1);
		/*if (mMYINFO->mUseAvatar.aPreviousTribe)
		{
			if (mMYINFO->mUseAvatar.aPreviousTribe == 1)
			{
				if (mChangeGenderType)
				{
					v124 = mChangeFaceType + 1261;
					v112 = mChangeHeadType + 1266;
				}
				else
				{
					v124 = mChangeFaceType + 1240;
					v112 = mChangeHeadType + 1248;
				}
			}
			else if (mMYINFO->mUseAvatar.aPreviousTribe == 2)
			{
				if (mChangeGenderType)
				{
					v124 = mChangeFaceType + 1307;
					v112 = mChangeHeadType + 1315;
				}
				else
				{
					v124 = mChangeFaceType + 1286;
					v112 = mChangeHeadType + 1299;
				}
			}
		}
		else
		{
			if (mChangeGenderType)
			{
				v124 = mChangeFaceType + 1215;
				v112 = mChangeHeadType + 1220;
			}
			else
			{
				v124 = mChangeFaceType + 1194;
				v112 = mChangeHeadType + 1202;
			}
		}
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[v124], uX + 95, uY + 37);
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[v112], uX + 95, uY + 37);
		if (bIsClick[10])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 86, uY + 152);
		if (bIsClick[11])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 184, uY + 152);
		if (bIsClick[12])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 86, uY + 174);
		if (bIsClick[13])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 184, uY + 174);
		if (bIsClick[14])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 86, uY + 196);
		if (bIsClick[15])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 184, uY + 196);
		if (bIsClick[16])
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[10], uX + 146, uY + 231);
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 146, uY + 231, mX, mY))
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[9], uX + 146, uY + 231);
		}
		if (bIsClick[17])
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[13], uX + 213, uY + 231);
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 213, uY + 231, mX, mY))
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[12], uX + 213, uY + 231);
		}
		strcpy(tString, mChangeGenderType ? mMESSAGE->Return(27) : mMESSAGE->Return(26));
		mUTIL->DrawFont2D(tString, (uX + 144) - mUTIL->ReturnStringLength(tString) / 2, (uY + 155), 1);

		sprintf(tString, "%c %s", mChangeHeadType + 65, mMESSAGE->Return(28));
		mUTIL->DrawFont2D(tString, (uX + 144) - mUTIL->ReturnStringLength(tString) / 2, (uY + 177), 1);

		sprintf(tString, "%c %s", mChangeFaceType + 65, mMESSAGE->Return(28));
		mUTIL->DrawFont2D(tString, (uX + 144) - mUTIL->ReturnStringLength(tString) / 2, (uY + 199), 1);*/
		break;
	}
	if (mIsOpenRune)
	{
		if (uSubType == 1)
		{
			GIMAGE2D::DisplayPNG(&my.mPNG_UI[40], uX - (GIMAGE2D::GetMyXSize(&my.mPNG_UI[40]) / 2) - 102, uY);

			GIMAGE2D::Display(&mGDATA->mUI_MAIN[3743], uX + 30, uY + 151 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3741]));

			int panelX, panelY;
			mMYINFO->AdjustScreenCoord(299, 764, 182, &panelX, &panelY);

			int slotCoords[4][2] = {
				{panelX - 131, panelY + 61},
				{panelX - 131, panelY + 141},
				{panelX - 131, panelY + 59 + (81 * 2)},
				{panelX - 46, panelY + 59 + (81 * 2)} };

			for (int i = 0; i < 4; i++)
			{
				v113 = mITEM->Search(mMYINFO->mUseAvatar.aRuneSystem[i]);
				if (v113)
				{
					v127 = v113->iDataNumber2D - 1;
					Img2::Display(v127, slotCoords[i][0], slotCoords[i][1]);
				}
			}
		}
		else
		{
			mIsOpenRune = !mIsOpenRune;
		}

		if (bIsClick[49])
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX - 4, uY + 6);
	}
}

BOOL INVENUI::DrawForRollover(int mX, int mY)
{
	int tPage, tIndex;
	int tX, tY;

	if (!mActive)
		return 0;
	if (uType != 1)
		return 0;
	if (mIsOpenRune)
	{
		int tRuneIndex = GetRuneIndex1(mX, mY, -1);
		if (tRuneIndex != -1)
		{
			int itemIndex = mMYINFO->mUseAvatar.aRuneSystem[tRuneIndex];
			if (itemIndex > 0)
			{
				ITEM_INFO* tItemInfo = mITEM->Search(itemIndex);
				if (tItemInfo)
				{
					IsFindItem(
						mX,
						mY,
						tItemInfo->iIndex,
						0,
						mMYINFO->mUseAvatar.aRuneSystemStat[tRuneIndex],
						0,
						0,
						0,
						0,
						0,
						0,
						0,
						0,
						0,
						0);
					return 1;
				}
			}
		}
	}
	tIndex = GetEquipIndex1(mX, mY, -1);
	if (tIndex != -1)
	{
		IsFindItem(mX, mY, mMYINFO->mUseAvatar.aEquip[tIndex][0], mMYINFO->mUseAvatar.aEquip[tIndex][1], mMYINFO->mUseAvatar.aEquip[tIndex][2], 1, mMYINFO->mUseAvatar.aEquipSocket[tIndex][0], mMYINFO->mUseAvatar.aEquipSocket[tIndex][1], mMYINFO->mUseAvatar.aEquipSocket[tIndex][2], 0, mMYINFO->mUseAvatar.aEquipExpireDate[tIndex], 0, 0, 0, 0);
		return 1;
	}
	tIndex = GetTradeIndex1(mX, mY, -1);
	if (tIndex != -1)
	{
		IsFindItem(mX, mY, mMYINFO->mUseAvatar.aTrade[tIndex][0], mMYINFO->mUseAvatar.aTrade[tIndex][1], mMYINFO->mUseAvatar.aTrade[tIndex][2], 1, mMYINFO->mUseAvatar.aTradeSocket[tIndex][0], mMYINFO->mUseAvatar.aTradeSocket[tIndex][1], mMYINFO->mUseAvatar.aTradeSocket[tIndex][2], 0, mMYINFO->mUseAvatar.aTradeExpireDate[tIndex], 0, 0, 0, 0);
		return 1;
	}
	tIndex = GetPatBagIndex1(mX, mY, -1);
	if (tIndex != -1)
	{
		IsFindItem(mX, mY, mMYINFO->mUseAvatar.aPetBag[tIndex], 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
		return 1;
	}
	GetInventory1(mX, mY, 0, 0, &tPage, &tIndex, &tX, &tY, -1);
	if (tPage == -1)
		return 0;
	IsFindItem(mX, mY, mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0], mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3], mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4], 1, mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0], mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1], mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2], 0, mMYINFO->mUseAvatar.aInvenExpireDate[tPage][tIndex], 0, 0, 0, 0);
	return 1;
}

BOOL INVENUI::CheckPossibleEquipItem(ITEM_INFO* index01, int tEquipIndex)
{
	int tRebirth = mMYINFO->mUseAvatar.aRebirthNum;
	if (index01 == NULL)
		return 0;
#ifdef ENCHANT_EVENT
	if (index01->iIndex == 99200)
		return FALSE;
#endif
	if (index01->iEquipInfo[0] != 1 && index01->iEquipInfo[0] - 2 != mMYINFO->mUseAvatar.aPreviousTribe)
		return 0;
	//if (tEquipIndex >= 0 && tEquipIndex <= 12 && index01->iEquipInfo[1] != mInvCfg[tEquipIndex])
	//	return 0;
	if (tEquipIndex >= 0 && tEquipIndex <= 12 && index01->iEquipInfo[1] != equipPart[tEquipIndex])
		return 0;
	if (index01->iMartialLevelLimit + index01->iLevelLimit > mMYINFO->mUseAvatar.aLevel2 + mMYINFO->mUseAvatar.aLevel1)
		return 0;
	if ((index01->iIndex == 13553 || index01->iIndex == 33553 || index01->iIndex == 53553) && tRebirth < 6)
		return 0;
	if ((index01->iIndex == 13554 || index01->iIndex == 33554 || index01->iIndex == 53554) && tRebirth < 12)
		return 0;
	if ((index01->iIndex >= 87206 && index01->iIndex <= 87213 || index01->iIndex >= 87228 && index01->iIndex <= 87235 || index01->iIndex >= 87250 && index01->iIndex <= 87257) && tRebirth < 12)
		return 0;
	//if ((index01->iIndex == 216 || index01->iIndex == 217 || index01->iIndex == 218) && tRebirth < 7 )
	//	return 0;
	if ((index01->iIndex == 86754 || index01->iIndex == 86756 || index01->iIndex == 86758) && tRebirth < 6)
		return 0;
	if ((index01->iIndex == 86755 || index01->iIndex == 86757 || index01->iIndex == 86759) && tRebirth < 12)
		return 0;
	if (index01->iCheckSetItem == 3 && tRebirth < 12)
		return 0;
	//if ((index01->iIndex == 2303 || index01->iIndex == 2304 || index01->iIndex == 2305) && tRebirth < 7 )
	//	return 0;
	int res_sort = mUTIL->ReturnItemSort2(index01);
	if ((res_sort == 1 || res_sort == 4) && tRebirth < 12)
		return 0;
	if (res_sort == 2 && tRebirth < 12)//Decor
		return 0;
	//if ( ( res_sort == 5 || res_sort == 6 || res_sort == 10 ) && tRebirth < 12 )
	//	return 0;
	if (res_sort == 8 && tRebirth < 12)
		return 0;
	if (res_sort == 29 && tRebirth < 12)
		return 0;
	return 1;
}

int INVENUI::GetEquipIndex1(int mX, int mY, int tEquipIndex)
{
	int result;
	int v5;
	int i;

	if (!mActive)
		return -1;
	if (uType != 1)
		return -1;
	if (uSubType == 3)
		return -1;
	v5 = uSubType;
	if (v5 == 1)
	{
		for (i = 0; i < 9 && (i == tEquipIndex || mX < uEquipOffset[i].uX || mX > uEquipOffset[i].mX || mY < uEquipOffset[i].uY || mY > uEquipOffset[i].mY); ++i)
			;
		if (i == 9)
			return -1;
	}
	else if (v5 == 2)
	{
		for (i = 9; i < 13 && (i == tEquipIndex || mX < uEquipOffset[i].uX || mX > uEquipOffset[i].mX || mY < uEquipOffset[i].uY || mY > uEquipOffset[i].mY); ++i)
			;
		if (i == 13)
			return -1;
	}
	if (mMYINFO->mUseAvatar.aEquip[i][0] <= 0)
		result = -1;
	else
		result = i;
	return result;
}

int INVENUI::GetEquipIndex2(int mX, int mY, int tEquipIndex)
{
	int result;
	int v5;
	int i;

	if (!mActive)
		return -1;
	if (uType != 1)
		return -1;
	if (uSubType == 3)
		return -1;
	v5 = uSubType;
	if (v5 == 1)
	{
		for (i = 0; i < 9 && (i == tEquipIndex || mX < uEquipOffset[i].uX || mX > uEquipOffset[i].mX || mY < uEquipOffset[i].uY || mY > uEquipOffset[i].mY); ++i)
			;
		if (i == 9)
			return -1;
	}
	else if (v5 == 2)
	{
		for (i = 9; i < 13 && (i == tEquipIndex || mX < uEquipOffset[i].uX || mX > uEquipOffset[i].mX || mY < uEquipOffset[i].uY || mY > uEquipOffset[i].mY); ++i)
			;
		if (i == 13)
			return -1;
	}
	if (mMYINFO->mUseAvatar.aEquip[i][0] >= 1)
		result = -1;
	else
		result = i;
	return result;
}

int INVENUI::GetTradeIndex1(int mX, int mY, int tTradeIndex)
{
	int i;

	if (!mActive)
		return -1;
	if (uType != 1)
		return -1;
	if (uSubType != 3)
		return -1;
	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	for (i = 0; i < MAX_TRADE_SLOT_NUM && (i == tTradeIndex || mX < uX + 54 * (i % 4) + 31 || mX > uX + 54 * (i % 4) + 81 || mY < uY + 55 * (i / 4) + 60 || mY > uY + 55 * (i / 4) + 110); ++i)
		;
	if (i == MAX_TRADE_SLOT_NUM)
		return -1;
	if (mMYINFO->mUseAvatar.aTrade[i][0] <= 0)
		return -1;
	return i;
}

int INVENUI::GetTradeIndex2(int mX, int mY, int tTradeIndex)
{
	int i;

	if (!mActive)
		return -1;
	if (uType != 1)
		return -1;
	if (uSubType != 3)
		return -1;
	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	for (i = 0; i < MAX_TRADE_SLOT_NUM && (i == tTradeIndex || mX < uX + 54 * (i % 4) + 31 || mX > uX + 54 * (i % 4) + 81 || mY < uY + 55 * (i / 4) + 60 || mY > uY + 55 * (i / 4) + 110); ++i)
		;
	if (i == MAX_TRADE_SLOT_NUM)
		return -1;
	if (mMYINFO->mUseAvatar.aTrade[i][0] >= 1)
		return -1;
	return i;
}

int INVENUI::PutTrade1(int mX, int mY, int iIndex, int iQuantity, int tTradeIndex)
{
	int v6;
	ITEM_INFO* v7;

	v6 = GetTradeIndex1(mX, mY, tTradeIndex);
	if (v6 == -1)
		return GetTradeIndex2(mX, mY, tTradeIndex);
	v7 = mITEM->Search(iIndex);
	if (!v7)
		return -1;
	switch (v7->iSort)
	{
	case 2:
#ifdef USE_MATS_999
	case 99:
#endif
		if (mMYINFO->mUseAvatar.aTrade[v6][0] == iIndex && iQuantity + mMYINFO->mUseAvatar.aTrade[v6][1] <= MAX_ITEM_DUPLICATION_NUM)
			return v6;
		break;
	}
	return -1;
}

BOOL INVENUI::PutTradeMoney(int mX, int mY, int tMoney)
{
	BOOL result;

	if (!mActive)
		return 0;
	if (uType != 1)
		return -1;
	if (uSubType != 3)
		return 0;
	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	if (mX <= uX + 30 || mX >= uX + 245 || mY <= uY + 42 || mY >= uY + 166)
		result = 0;
	else
		result = !mUTIL->CheckOverMaximum(mMYINFO->mUseAvatar.aTradeMoney, tMoney);
	return result;
}

BOOL INVENUI::PutChangeMoneyToBigMoney(int mX, int mY, int tMoney)
{
	BOOL result;

	if (!mActive)
		return 0;
	if (uType != 1)
		return -1;
	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	if (mX <= uX + 65 || mX >= uX + 120 || mY <= uY + 410 || mY >= uY + 426)
		return 0;
	if (tMoney == 1000000000)
	{
		if (mUTIL->CheckOverBigMoneyMaximum(mMYINFO->mUseAvatar.aBigMoney, 1))
		{
			mBASICUI->Insert1(1918);
			result = 0;
		}
		else
		{
			result = 1;
		}
	}
	else
	{
		mBASICUI->Insert1(1917);
		result = 0;
	}
	return result;
}

BOOL INVENUI::PutChangeBigMoneyToMoney(int mX, int mY, int tBigMoney)
{
	BOOL result;

	if (!mActive)
		return 0;
	if (uType != 1)
		return -1;
	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	if (mX <= uX + 123 || mX >= uX + 241 || mY <= uY + 410 || mY >= uY + 426)
		return 0;
	if (tBigMoney == 1)
	{
		if (mUTIL->CheckOverMaximum(mMYINFO->mUseAvatar.aMoney, 1000000000))
		{
			mBASICUI->Insert1(101);
			result = 0;
		}
		else
		{
			result = 1;
		}
	}
	else
	{
		mBASICUI->Insert1(1917);
		result = 0;
	}
	return result;
}

BOOL INVENUI::PutBigTradeMoney(int mX, int mY, int tBigMoney)
{
	if (!mActive)
		return 0;
	if (uType != 1)
		return -1;
	if (uSubType != 3)
		return 0;
	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	if (mX <= uX + 30 || mX >= uX + 245 || mY <= uY + 42 || mY >= uY + 166)
		return 0;
	if (!mUTIL->CheckOverBigMoneyMaximum(mMYINFO->mUseAvatar.aBigTradeMoney, tBigMoney))
		return 1;
	mBASICUI->Insert1(1918);
	return 0;
}

void INVENUI::GetInventory1(int mX, int mY, int iIndex, int iCount, int* tPage, int* tIndex, int* tX, int* tY, int tInvalidIndex)
{
	int v11;
	int v12;
	ITEM_INFO* v13;
	int i;
	int k;
	int j;

	if (mActive)
	{
		if (uType == 1)
		{
			mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
			for (i = 0; i < 8; ++i)
			{
				for (j = 0; j < 8 && (mX < uX + 26 * i + 34 || mX > uX + 26 * i + 59 || mY < uY + 26 * j + 193 || mY > uY + 26 * j + 218); ++j)
					;
				if (j < 8)
					break;
			}
			if (i == 8)
			{
				*tPage = -1;
			}
			else
			{
				*tX = i;
				*tY = j;
				for (k = 0; k < MAX_INVENTORY_SLOT_NUM; ++k)
				{
					if (mMYINFO->mUseAvatar.aInventory[uIndex][k][0] >= 1 && k != tInvalidIndex)
					{
						v13 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[uIndex][k][0]);
						if (v13)
						{
							if (v13->iSort == 2 || v13->iSort == 7 || v13->iSort == 11)
							{
								v11 = 1;
								v12 = 1;
							}
							else
							{
								v11 = 2;
								v12 = 2;
							}
							if (*tX >= mMYINFO->mUseAvatar.aInventory[uIndex][k][1] && *tX < v11 + mMYINFO->mUseAvatar.aInventory[uIndex][k][1] && *tY >= mMYINFO->mUseAvatar.aInventory[uIndex][k][2] && *tY < v12 + mMYINFO->mUseAvatar.aInventory[uIndex][k][2])
							{
								*tPage = uIndex;
								*tIndex = k;
								return;
							}
						}
					}
				}
				*tPage = -1;
			}
		}
		else
		{
			*tPage = -1;
		}
	}
	else
	{
		*tPage = -1;
	}
}

void INVENUI::GetInventory2(int mX, int mY, int iIndex, int iCount, int* tPage, int* tIndex, int* tX, int* tY, int tInvalidIndex)
{
	int v11;
	int v12;
	int v13;
	int v14;
	BOOL v15[8][8] = { {}, };
	ITEM_INFO* v16;
	int v17;
	int i;
	int j;
	int v20;
	int k;

	v17 = 8;
	v20 = 8;
	if (!mActive)
	{
		*tPage = -1;
		return;
	}
	if (uType != 1)
	{
		*tPage = -1;
		return;
	}
	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	v16 = mITEM->Search(iIndex);
	if (!v16)
	{
		*tPage = -1;
		return;
	}
	if (v16->iSort == 2 || v16->iSort == 7 || v16->iSort == 11)
	{
		for (i = 0; i < 8; ++i)
		{
			for (j = 0; j < 8 && (mX < uX + 26 * i + 34 || mX > uX + 26 * i + 59 || mY < uY + 26 * j + 193 || mY > uY + 26 * j + 218); ++j)
				;
			if (j < 8)
				break;
		}
		if (i == 8)
		{
			*tPage = -1;
			return;
		}
	}
	else
	{
		for (i = 0; i < 7; ++i)
		{
			for (j = 0; j < 7 && (mX - 10 < uX + 26 * i + 34 || mX - 10 > uX + 26 * i + 84 || mY - 10 < uY + 26 * j + 193 || mY - 10 > uY + 26 * j + 243 || mX + 10 < uX + 26 * i + 34 || mX + 10 > uX + 26 * i + 84 || mY + 10 < uY + 26 * j + 193 || mY + 10 > uY + 26 * j + 243); ++j)
				;
			if (j < 7)
				break;
		}
		if (i == 7)
		{
			*tPage = -1;
			return;
		}
	}
	*tX = i;
	*tY = j;
	for (i = 0; i < 8; ++i)
	{
		for (j = 0; j < 8; ++j)
			v15[i][j] = 0;
	}
	for (i = 0; i < MAX_INVENTORY_SLOT_NUM; ++i)
	{
		if (mMYINFO->mUseAvatar.aInventory[uIndex][i][0] >= 1)
		{
			v16 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[uIndex][i][0]);
			if (v16)
			{
				if (v16->iSort == 2 || v16->iSort == 7 || v16->iSort == 11)
				{
					v11 = 1;
					v13 = 1;
					if (mMYINFO->mUseAvatar.aInventory[uIndex][i][1] < 0 || mMYINFO->mUseAvatar.aInventory[uIndex][i][1] > 7 || mMYINFO->mUseAvatar.aInventory[uIndex][i][2] < 0 || mMYINFO->mUseAvatar.aInventory[uIndex][i][2] > 7)
					{
						*tPage = -1;
						return;
					}
				}
				else
				{
					v11 = 2;
					v13 = 2;
					if (mMYINFO->mUseAvatar.aInventory[uIndex][i][1] < 0 || mMYINFO->mUseAvatar.aInventory[uIndex][i][1] > 6 || mMYINFO->mUseAvatar.aInventory[uIndex][i][2] < 0 || mMYINFO->mUseAvatar.aInventory[uIndex][i][2] > 6)
					{
						*tPage = -1;
						return;
					}
				}
				for (j = mMYINFO->mUseAvatar.aInventory[uIndex][i][1]; j < v11 + mMYINFO->mUseAvatar.aInventory[uIndex][i][1]; ++j)
				{
					for (k = mMYINFO->mUseAvatar.aInventory[uIndex][i][2]; k < v13 + mMYINFO->mUseAvatar.aInventory[uIndex][i][2]; ++k)
						v15[j][k] = 1;
				}
			}
		}
	}
	v16 = mITEM->Search(iIndex);
	if (!v16)
	{
		*tPage = -1;
		return;
	}
	if (v16->iSort == 2 || v16->iSort == 7 || v16->iSort == 11)
	{
		v12 = 1;
		v14 = 1;
		if (*tX < 0 || *tX > 7 || *tY < 0 || *tY > 7)
		{
			*tPage = -1;
			return;
		}
	}
	else
	{
		v12 = 2;
		v14 = 2;
		if (*tX < 0 || *tX > 6 || *tY < 0 || *tY > 6)
		{
			*tPage = -1;
			return;
		}
	}
	for (i = *tX; i < v12 + *tX; ++i)
	{
		for (j = *tY; j < v14 + *tY; ++j)
		{
			if (v15[i][j])
			{
				*tPage = -1;
				return;
			}
		}
	}
	for (i = 0; i < 64 && (mMYINFO->mUseAvatar.aInventory[uIndex][i][0] > 0 || i == tInvalidIndex); ++i)
		;
	if (i == 64)
	{
		*tPage = -1;
	}
	else
	{
		*tPage = uIndex;
		*tIndex = i;
	}
}

void INVENUI::PutInventory1(int mX, int mY, int iIndex, int iCount, int* tPage, int* tIndex, int* tX, int* tY, int tInvalidIndex)
{
	int v11;
	int v12;
	int v13;
	int v14;
	int v15;
	int v16;
	int v17;
	int v18;
	int l;
	int m;
	BOOL v21[8][8] = { {}, };
	ITEM_INFO* v22;
	ITEM_INFO* v23;
	int v24;
	int i;
	int j;
	int v27;
	int k;

	v24 = 8;
	v27 = 8;
	v23 = mITEM->Search(iIndex);
	if (v23)
	{
		if (mX <= -1)
		{
			if (v23->iSort == 2)
			{
				for (i = 0; i < MAX_INVENTORY_SLOT_NUM; ++i)
				{
					if (mMYINFO->mUseAvatar.aInventory[0][i][0] == iIndex && iCount + mMYINFO->mUseAvatar.aInventory[0][i][3] <= MAX_ITEM_DUPLICATION_NUM)
					{
						*tPage = 0;
						*tIndex = i;
						*tX = mMYINFO->mUseAvatar.aInventory[0][i][1];
						*tY = mMYINFO->mUseAvatar.aInventory[0][i][2];
						return;
					}
				}
				if (mMYINFO->mUseAvatar.aInventoryDate > 0)
				{
					for (i = 0; i < MAX_INVENTORY_SLOT_NUM; ++i)
					{
						if (mMYINFO->mUseAvatar.aInventory[1][i][0] == iIndex && iCount + mMYINFO->mUseAvatar.aInventory[1][i][3] <= MAX_ITEM_DUPLICATION_NUM)
						{
							*tPage = 1;
							*tIndex = i;
							*tX = mMYINFO->mUseAvatar.aInventory[1][i][1];
							*tY = mMYINFO->mUseAvatar.aInventory[1][i][2];
							return;
						}
					}
				}
			}
#ifdef USE_MATS_999
			if (v23->iSort == 99 && tInvalidIndex != -2)
			{
				for (i = 0; i < MAX_INVENTORY_SLOT_NUM; ++i)
				{
					if (mMYINFO->mUseAvatar.aInventory[0][i][0] == iIndex && iCount + mMYINFO->mUseAvatar.aInventory[0][i][3] <= MAX_ITEM_DUPLICATION_NUM)
					{
						*tPage = 0;
						*tIndex = i;
						*tX = mMYINFO->mUseAvatar.aInventory[0][i][1];
						*tY = mMYINFO->mUseAvatar.aInventory[0][i][2];
						return;
					}
				}
				if (mMYINFO->mUseAvatar.aInventoryDate > 0)
				{
					for (i = 0; i < MAX_INVENTORY_SLOT_NUM; ++i)
					{
						if (mMYINFO->mUseAvatar.aInventory[1][i][0] == iIndex && iCount + mMYINFO->mUseAvatar.aInventory[1][i][3] <= MAX_ITEM_DUPLICATION_NUM)
						{
							*tPage = 1;
							*tIndex = i;
							*tX = mMYINFO->mUseAvatar.aInventory[1][i][1];
							*tY = mMYINFO->mUseAvatar.aInventory[1][i][2];
							return;
						}
					}
				}
			}
#endif
			for (i = 0; i < MAX_INVENTORY_SLOT_NUM && mMYINFO->mUseAvatar.aInventory[0][i][0] >= 1; ++i)
				;
			if (i < MAX_INVENTORY_SLOT_NUM)
			{
				*tPage = 0;
				*tIndex = i;
				for (i = 0; i < 8; ++i)
				{
					for (j = 0; j < 8; ++j)
						v21[i][j] = 0;
				}
				for (i = 0; i < MAX_INVENTORY_SLOT_NUM; ++i)
				{
					if (mMYINFO->mUseAvatar.aInventory[*tPage][i][0] >= 1)
					{
						v22 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[*tPage][i][0]);
						if (v22)
						{
							if (v22->iSort == 2 || v22->iSort == 7 || v22->iSort == 11)
							{
								v11 = 1;
								v15 = 1;
								if (mMYINFO->mUseAvatar.aInventory[*tPage][i][1] < 0 || mMYINFO->mUseAvatar.aInventory[*tPage][i][1] > 7 || mMYINFO->mUseAvatar.aInventory[*tPage][i][2] < 0 || mMYINFO->mUseAvatar.aInventory[*tPage][i][2] > 7)
								{
									*tPage = -1;
									return;
								}
							}
							else
							{
								v11 = 2;
								v15 = 2;
								if (mMYINFO->mUseAvatar.aInventory[*tPage][i][1] < 0 || mMYINFO->mUseAvatar.aInventory[*tPage][i][1] > 6 || mMYINFO->mUseAvatar.aInventory[*tPage][i][2] < 0 || mMYINFO->mUseAvatar.aInventory[*tPage][i][2] > 6)
								{
									*tPage = -1;
									return;
								}
							}
							for (j = mMYINFO->mUseAvatar.aInventory[*tPage][i][1]; j < v11 + mMYINFO->mUseAvatar.aInventory[*tPage][i][1]; ++j)
							{
								for (k = mMYINFO->mUseAvatar.aInventory[*tPage][i][2]; k < v15 + mMYINFO->mUseAvatar.aInventory[*tPage][i][2]; ++k)
									v21[j][k] = 1;
							}
						}
					}
				}
				if (v23->iSort == 2 || v23->iSort == 7 || v23->iSort == 11)
				{
					v12 = 1;
					v16 = 1;
				}
				else
				{
					v12 = 2;
					v16 = 2;
				}
				for (i = 0; i < 8; ++i)
				{
					for (j = 0; j < 8; ++j)
					{
						if (!v21[i][j])
						{
							for (k = i; k < v12 + i && k != 8; ++k)
							{
								for (l = j; l < v16 + j && l != 8 && !v21[k][l]; ++l)
									;
								if (l < v16 + j)
									break;
							}
							if (k == v12 + i)
							{
								*tX = i;
								*tY = j;
								return;
							}
						}
					}
				}
			}
			if (mMYINFO->mUseAvatar.aInventoryDate >= 1)
			{
				for (i = 0; i < MAX_INVENTORY_SLOT_NUM && mMYINFO->mUseAvatar.aInventory[1][i][0] >= 1; ++i)
					;
				if (i == MAX_INVENTORY_SLOT_NUM)
				{
					*tPage = -1;
				}
				else
				{
					*tPage = 1;
					*tIndex = i;
					for (i = 0; i < 8; ++i)
					{
						for (j = 0; j < 8; ++j)
							v21[i][j] = 0;
					}
					for (i = 0; i < MAX_INVENTORY_SLOT_NUM; ++i)
					{
						if (mMYINFO->mUseAvatar.aInventory[*tPage][i][0] >= 1)
						{
							v22 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[*tPage][i][0]);
							if (v22)
							{
								if (v22->iSort == 2 || v22->iSort == 7 || v22->iSort == 11)
								{
									v13 = 1;
									v17 = 1;
									if (mMYINFO->mUseAvatar.aInventory[*tPage][i][1] < 0 || mMYINFO->mUseAvatar.aInventory[*tPage][i][1] > 7 || mMYINFO->mUseAvatar.aInventory[*tPage][i][2] < 0 || mMYINFO->mUseAvatar.aInventory[*tPage][i][2] > 7)
									{
										*tPage = -1;
										return;
									}
								}
								else
								{
									v13 = 2;
									v17 = 2;
									if (mMYINFO->mUseAvatar.aInventory[*tPage][i][1] < 0 || mMYINFO->mUseAvatar.aInventory[*tPage][i][1] > 6 || mMYINFO->mUseAvatar.aInventory[*tPage][i][2] < 0 || mMYINFO->mUseAvatar.aInventory[*tPage][i][2] > 6)
									{
										*tPage = -1;
										return;
									}
								}
								for (j = mMYINFO->mUseAvatar.aInventory[*tPage][i][1]; j < v13 + mMYINFO->mUseAvatar.aInventory[*tPage][i][1]; ++j)
								{
									for (k = mMYINFO->mUseAvatar.aInventory[*tPage][i][2]; k < v17 + mMYINFO->mUseAvatar.aInventory[*tPage][i][2]; ++k)
										v21[j][k] = 1;
								}
							}
						}
					}
					if (v23->iSort == 2 || v23->iSort == 7 || v23->iSort == 11)
					{
						v14 = 1;
						v18 = 1;
					}
					else
					{
						v14 = 2;
						v18 = 2;
					}
					for (i = 0; i < 8; ++i)
					{
						for (j = 0; j < 8; ++j)
						{
							if (!v21[i][j])
							{
								for (k = i; k < v14 + i && k != 8; ++k)
								{
									for (m = j; m < v18 + j && m != 8 && !v21[k][m]; ++m)
										;
									if (m < v18 + j)
										break;
								}
								if (k == v14 + i)
								{
									*tX = i;
									*tY = j;
									return;
								}
							}
						}
					}
					*tPage = -1;
				}
			}
			else
			{
				*tPage = -1;
			}
		}
		else if (mActive)
		{
			if (uType == 1)
			{
				GetInventory1(mX, mY, iIndex, iCount, tPage, tIndex, tX, tY, tInvalidIndex);
				if (*tPage == -1)
				{
					GetInventory2(mX, mY, iIndex, iCount, tPage, tIndex, tX, tY, tInvalidIndex);
				}
				else if (v23->iSort != 2 || mMYINFO->mUseAvatar.aInventory[*tPage][*tIndex][0] != iIndex || iCount + mMYINFO->mUseAvatar.aInventory[*tPage][*tIndex][3] > MAX_ITEM_DUPLICATION_NUM)
				{
#ifdef USE_MATS_999
					if ((v23->iSort == 99 && mMYINFO->mUseAvatar.aInventory[*tPage][*tIndex][0] == iIndex && iCount + mMYINFO->mUseAvatar.aInventory[*tPage][*tIndex][3] <= MAX_ITEM_DUPLICATION_NUM))
					{
						if (tInvalidIndex == -2)
						{
							*tPage = -1;
						}
						else
						{
							*tX = mMYINFO->mUseAvatar.aInventory[*tPage][*tIndex][1];
							*tY = mMYINFO->mUseAvatar.aInventory[*tPage][*tIndex][2];
						}
					}
					else
#endif
					{
						*tPage = -1;
					}
				}
			}
			else
			{
				*tPage = -1;
			}
		}
		else
		{
			*tPage = -1;
		}
	}
	else
	{
		*tPage = -1;
	}
}

void INVENUI::PutInventory2(int iIndex, int* tPage, int* tIndex, int* tX, int* tY)
{
	int v6;
	int v7;
	int v8;
	int v9;
	int v10;
	int v11;
	int v12;
	int v13;
	int l;
	int m;
	BOOL v16[8][8] = { {}, };
	ITEM_INFO* v17;
	ITEM_INFO* v18;
	int v19;
	int i;
	int j;
	int v22;
	int k;

	v19 = 8;
	v22 = 8;
	v18 = mITEM->Search(iIndex);
	if (v18)
	{
		for (i = 0; i < 64 && mMYINFO->mUseAvatar.aInventory[0][i][0] >= 1; ++i)
			;
		if (i < 64)
		{
			*tPage = 0;
			*tIndex = i;
			for (i = 0; i < 8; ++i)
			{
				for (j = 0; j < 8; ++j)
					v16[i][j] = 0;
			}
			for (i = 0; i < 64; ++i)
			{
				if (mMYINFO->mUseAvatar.aInventory[*tPage][i][0] >= 1)
				{
					v17 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[*tPage][i][0]);
					if (v17)
					{
						if (v17->iSort == 2 || v17->iSort == 7 || v17->iSort == 11)
						{
							v6 = 1;
							v10 = 1;
							if (mMYINFO->mUseAvatar.aInventory[*tPage][i][1] < 0 || mMYINFO->mUseAvatar.aInventory[*tPage][i][1] > 7 || mMYINFO->mUseAvatar.aInventory[*tPage][i][2] < 0 || mMYINFO->mUseAvatar.aInventory[*tPage][i][2] > 7)
							{
								*tPage = -1;
								return;
							}
						}
						else
						{
							v6 = 2;
							v10 = 2;
							if (mMYINFO->mUseAvatar.aInventory[*tPage][i][1] < 0 || mMYINFO->mUseAvatar.aInventory[*tPage][i][1] > 6 || mMYINFO->mUseAvatar.aInventory[*tPage][i][2] < 0 || mMYINFO->mUseAvatar.aInventory[*tPage][i][2] > 6)
							{
								*tPage = -1;
								return;
							}
						}
						for (j = mMYINFO->mUseAvatar.aInventory[*tPage][i][1]; j < v6 + mMYINFO->mUseAvatar.aInventory[*tPage][i][1]; ++j)
						{
							for (k = mMYINFO->mUseAvatar.aInventory[*tPage][i][2]; k < v10 + mMYINFO->mUseAvatar.aInventory[*tPage][i][2]; ++k)
								v16[j][k] = 1;
						}
					}
				}
			}
			if (v18->iSort == 2 || v18->iSort == 7 || v18->iSort == 11)
			{
				v7 = 1;
				v11 = 1;
			}
			else
			{
				v7 = 2;
				v11 = 2;
			}
			for (i = 0; i < 8; ++i)
			{
				for (j = 0; j < 8; ++j)
				{
					if (!v16[i][j])
					{
						for (k = i; k < v7 + i && k != 8; ++k)
						{
							for (l = j; l < v11 + j && l != 8 && !v16[k][l]; ++l)
								;
							if (l < v11 + j)
								break;
						}
						if (k == v7 + i)
						{
							*tX = i;
							*tY = j;
							return;
						}
					}
				}
			}
		}
		if (mMYINFO->mUseAvatar.aInventoryDate >= 1)
		{
			for (i = 0; i < 64 && mMYINFO->mUseAvatar.aInventory[1][i][0] >= 1; ++i)
				;
			if (i == 64)
			{
				*tPage = -1;
			}
			else
			{
				*tPage = 1;
				*tIndex = i;
				for (i = 0; i < 8; ++i)
				{
					for (j = 0; j < 8; ++j)
						v16[i][j] = 0;
				}
				for (i = 0; i < 64; ++i)
				{
					if (mMYINFO->mUseAvatar.aInventory[*tPage][i][0] >= 1)
					{
						v17 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[*tPage][i][0]);
						if (v17)
						{
							if (v17->iSort == 2 || v17->iSort == 7 || v17->iSort == 11)
							{
								v8 = 1;
								v12 = 1;
								if (mMYINFO->mUseAvatar.aInventory[*tPage][i][1] < 0 || mMYINFO->mUseAvatar.aInventory[*tPage][i][1] > 7 || mMYINFO->mUseAvatar.aInventory[*tPage][i][2] < 0 || mMYINFO->mUseAvatar.aInventory[*tPage][i][2] > 7)
								{
									*tPage = -1;
									return;
								}
							}
							else
							{
								v8 = 2;
								v12 = 2;
								if (mMYINFO->mUseAvatar.aInventory[*tPage][i][1] < 0 || mMYINFO->mUseAvatar.aInventory[*tPage][i][1] > 6 || mMYINFO->mUseAvatar.aInventory[*tPage][i][2] < 0 || mMYINFO->mUseAvatar.aInventory[*tPage][i][2] > 6)
								{
									*tPage = -1;
									return;
								}
							}
							for (j = mMYINFO->mUseAvatar.aInventory[*tPage][i][1]; j < v8 + mMYINFO->mUseAvatar.aInventory[*tPage][i][1]; ++j)
							{
								for (k = mMYINFO->mUseAvatar.aInventory[*tPage][i][2]; k < v12 + mMYINFO->mUseAvatar.aInventory[*tPage][i][2]; ++k)
									v16[j][k] = 1;
							}
						}
					}
				}
				if (v18->iSort == 2 || v18->iSort == 7 || v18->iSort == 11)
				{
					v9 = 1;
					v13 = 1;
				}
				else
				{
					v9 = 2;
					v13 = 2;
				}
				for (i = 0; i < 8; ++i)
				{
					for (j = 0; j < 8; ++j)
					{
						if (!v16[i][j])
						{
							for (k = i; k < v9 + i && k != 8; ++k)
							{
								for (m = j; m < v13 + j && m != 8 && !v16[k][m]; ++m)
									;
								if (m < v13 + j)
									break;
							}
							if (k == v9 + i)
							{
								*tX = i;
								*tY = j;
								return;
							}
						}
					}
				}
				*tPage = -1;
			}
		}
		else
		{
			*tPage = -1;
		}
	}
	else
	{
		*tPage = -1;
	}
}

BOOL INVENUI::PutInventoryMoney(int mX, int mY, int tMoney)
{
	BOOL result;

	if (!mActive)
		return 0;
	if (uType != 1)
		return 0;
	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	if (mX <= uX + 30 || mX >= uX + 245 || mY <= uY + 192 || mY >= uY + 436)
		result = 0;
	else
		result = !mUTIL->CheckOverMaximum(mMYINFO->mUseAvatar.aMoney, tMoney);
	return result;
}

BOOL INVENUI::PutBigInventoryMoney(int mX, int mY, int tBigMoney)
{
	if (!mActive)
		return 0;
	if (uType != 1)
		return 0;
	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	if (mX <= uX + 30 || mX >= uX + 245 || mY <= uY + 192 || mY >= uY + 436)
		return 0;
	if (!mUTIL->CheckOverBigMoneyMaximum(mMYINFO->mUseAvatar.aBigMoney, tBigMoney))
		return 1;
	mBASICUI->Insert1(1918);
	return 0;
}

int INVENUI::GetPatBagIndex1(int mX, int mY, int tPatBagIndex)
{
	int v6;
	int i;
	int v8;
	int v9;

	if (!mActive)
		return -1;
	if (!mIsOpenPetBag)
		return -1;
	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	v6 = uX - 284;
	v9 = uY;
	for (i = 0; i < 10 && (i + 10 * mPetBagPage == tPatBagIndex || mX < v6 + 55 * (i % 5) + 19 || mX > v6 + 55 * (i % 5) + 74 || mY < v9 + 55 * (i / 5) + 41 || mY > v9 + 55 * (i / 5) + 96); ++i)
		;
	v8 = i + 10 * mPetBagPage;
	if (v8 == 20 / (2 - mPetBagPage))
		return -1;
	if (mMYINFO->mUseAvatar.aPetBag[v8] <= 0)
		return -1;
	return v8;
}

int INVENUI::GetPatBagIndex2(int mX, int mY, int tPatBagIndex)
{
	int v6;
	int i;
	int v8;
	int v9;

	if (!mActive)
		return -1;
	if (!mIsOpenPetBag)
		return -1;
	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	v6 = uX - 284;
	v9 = uY;
	for (i = 0; i < 10 && (i == tPatBagIndex || mX < v6 + 55 * (i % 5) + 19 || mX > v6 + 55 * (i % 5) + 74 || mY < v9 + 55 * (i / 5) + 41 || mY > v9 + 55 * (i / 5) + 96); ++i)
		;
	v8 = i + 10 * mPetBagPage;
	if (v8 == 20 / (2 - mPetBagPage))
		return -1;
	if (mMYINFO->mUseAvatar.aPetBag[v8] >= 1)
		return -1;
	return v8;
}
int INVENUI::GetRuneIndex1(int mX, int mY, int tRuneIndex)
{
	if (!mActive || !mIsOpenRune)
		return -1;
	int panelX, panelY;
	mMYINFO->AdjustScreenCoord(299, 764, 182, &panelX, &panelY);
	int slotCoords[4][4] = {
		{panelX - 131, panelY + 61, 40, 40},
		{panelX - 131, panelY + 141, 40, 40},
		{panelX - 131, panelY + 59 + (81 * 2), 40, 40},
		{panelX - 46, panelY + 59 + (81 * 2), 40, 40} };
	for (int i = 0; i < 4; i++)
	{
		if (i == tRuneIndex)
			continue;
		int slotX = slotCoords[i][0];
		int slotY = slotCoords[i][1];
		int slotWidth = slotCoords[i][2];
		int slotHeight = slotCoords[i][3];
		if (mX >= slotX && mX <= slotX + slotWidth && mY >= slotY && mY <= slotY + slotHeight)
		{
			return i;
		}
	}
	return -1;
}
int INVENUI::PutPatBag1(int index01, int a3, int iIndex, int a5)
{
	int v7;

	v7 = GetPatBagIndex1(index01, a3, a5);
	if (v7 == -1)
		return GetPatBagIndex2(index01, a3, a5);
	if (!mITEM->Search(iIndex))
		return -1;
	if (mMYINFO->mUseAvatar.aPetBag[v7] == iIndex)
		return v7;
	return -1;
}

BOOL INVENUI::CheckSpaceFor2X2(int tPage, int tX, int tY)
{
	ITEM_INFO* v5;
	int v6;
	int v7;
	BOOL v8[8][8] = { {}, };
	int v9;
	int i;
	int j;
	int v12;
	int k;

	v9 = 8;
	v12 = 8;
	if (tX < 0 || tX > 6 || tY < 0 || tY > 6)
		return 0;
	for (i = 0; i < 8; ++i)
	{
		for (j = 0; j < 8; ++j)
			v8[i][j] = 0;
	}
	for (i = 0; i < 64; ++i)
	{
		if (mMYINFO->mUseAvatar.aInventory[tPage][i][0] >= 1)
		{
			v5 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[tPage][i][0]);
			if (v5)
			{
				if (v5->iSort == 2 || v5->iSort == 7 || v5->iSort == 11)
				{
					v6 = 1;
					v7 = 1;
				}
				else
				{
					v6 = 2;
					v7 = 2;
				}
				for (j = mMYINFO->mUseAvatar.aInventory[tPage][i][1]; j < v6 + mMYINFO->mUseAvatar.aInventory[tPage][i][1]; ++j)
				{
					for (k = mMYINFO->mUseAvatar.aInventory[tPage][i][2]; k < v7 + mMYINFO->mUseAvatar.aInventory[tPage][i][2]; ++k)
						v8[j][k] = 1;
				}
			}
		}
	}
	return !v8[tX][tY] && !v8[tX][tY + 1] && !v8[tX + 1][tY] && !v8[tX + 1][tY + 1];
}

BOOL INVENUI::CheckIsInInventoryForLogin(int tSelectIndex, int iIndex, int* tPage, int* tIndex)
{
	int j;
	int i;

	for (i = 0; i < MAX_INVENTORY_PAGE_NUM; ++i)
	{
		for (j = 0; j < MAX_INVENTORY_SLOT_NUM; ++j)
		{
			if (mMYINFO->mSelectAvt[tSelectIndex].aInventory[i][j][0] == iIndex)
			{
				*tPage = i;
				*tIndex = j;
				return 1;
			}
		}
	}
	return 0;
}

int INVENUI::GetSocketMessage1(int a1, int index01, int* a3, int* a4)
{
	if (a1 == 1)
		return index01 + 1803;
	mUTIL->GetSocketType2(a1, index01, a3, a4);
	return a1 + 2583;
}

int INVENUI::GetSocketMessage2(int a1, int index01, int* a3, int* a4)
{
	if (a1 == 1)
	{
		if (index01 >= 1 && index01 <= 20)
		{
			*a3 = 50 * index01;
			return 2629;
		}
		if (index01 >= 21 && index01 <= 40)
		{
			*a3 = 20 * (index01 - 20);
			return 2630;
		}
		if (index01 >= 41 && index01 <= 60)
		{
			*a3 = 100 * (index01 - 40);
			return 2631;
		}
		if (index01 >= 61 && index01 <= 80)
		{
			*a3 = 125 * (index01 - 60);
			return 2632;
		}
		if (index01 >= 81 && index01 <= 100)
		{
			*a3 = 50 * (index01 - 80);
			return 2633;
		}
	}
	else
	{
		if (index01 >= 1 && index01 <= 5)
		{
			*a3 = 400;
			*a4 = 200 * index01;
			return 2634;
		}
		if (index01 >= 6 && index01 <= 10)
		{
			*a3 = 800;
			*a4 = 200 * (index01 - 5);
			return 2634;
		}
		if (index01 >= 11 && index01 <= 15)
		{
			*a3 = 1200;
			*a4 = 200 * (index01 - 10);
			return 2634;
		}
		if (index01 >= 16 && index01 <= 20)
		{
			*a3 = 1600;
			*a4 = 200 * (index01 - 15);
			return 2634;
		}
		if (index01 >= 21 && index01 <= 25)
		{
			*a3 = 2000;
			*a4 = 200 * (index01 - 20);
			return 2634;
		}
		if (index01 >= 26 && index01 <= 30)
		{
			*a3 = 400;
			*a4 = 200 * (index01 - 25);
			return 2602;
		}
		if (index01 >= 31 && index01 <= 35)
		{
			*a3 = 800;
			*a4 = 200 * (index01 - 30);
			return 2602;
		}
		if (index01 >= 36 && index01 <= 40)
		{
			*a3 = 1200;
			*a4 = 200 * (index01 - 35);
			return 2602;
		}
		if (index01 >= 41 && index01 <= 45)
		{
			*a3 = 1600;
			*a4 = 200 * (index01 - 40);
			return 2602;
		}
		if (index01 >= 46 && index01 <= 50)
		{
			*a3 = 2000;
			*a4 = 200 * (index01 - 45);
			return 2602;
		}
	}
	return 0;
}

int INVENUI::GetSocketMessage3(int a1, int index01)
{
	int result;

	switch (a1)
	{
	case 1:
		switch (index01)
		{
		case 1:
			result = 1098;
			break;
		case 2:
			result = 1098;
			break;
		case 3:
			result = 1098;
			break;
		default:
			result = 0;
			break;
		}
		break;
	case 2:
		switch (index01)
		{
		case 11:
			result = 1059;
			break;
		case 12:
			result = 1059;
			break;
		case 13:
			result = 1059;
			break;
		default:
			result = 0;
			break;
		}
		break;
	case 3:
		switch (index01)
		{
		case 21:
			result = 2727;
			break;
		case 22:
			result = 2727;
			break;
		case 23:
			result = 2727;
			break;
		default:
			result = 0;
			break;
		}
		break;
	case 4:
		switch (index01)
		{
		case 31:
			result = 2727;
			break;
		case 32:
			result = 2727;
			break;
		case 33:
			result = 2727;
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

BOOL INVENUI::CheckHaveInventory(int iIndex)
{
	int v2;
	int i;
	int j;

	v2 = 1;
	if (mMYINFO->mUseAvatar.aInventoryDate > 0)
		v2 = MAX_INVENTORY_PAGE_NUM;
	for (i = 0; i < v2; ++i)
	{
		for (j = 0; j < MAX_INVENTORY_SLOT_NUM; ++j)
		{
			if (mMYINFO->mUseAvatar.aInventory[i][j][0] == iIndex)
				return 1;
		}
	}
	return 0;
}

#pragma endregion INVENUI
