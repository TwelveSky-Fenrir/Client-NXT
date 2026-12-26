#include "H01_Platform.h"
#include "H07_GUI.h"

/*class INVENTORY2
{
public:
	int uX;
	int uY;
	UOFFSET uEquipOffset[13];
    int equipPart[13];
	int teleport1[51];
	int teleport2[56];
	int aaaa;
	BOOL mActive;
	BOOL bIsClick[50];
	int uType;
	int uSubType;
	int uIndex;
	int unkA;
	int unkB;
	int unkC;
	int unkD;
	int unkE;
	int unkF;
	int unkG;
	int unkH;
	int unkI;
	int unkJ;
	int unkK;

	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( void );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL AskUseItem( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
	BOOL CheckPossibleEquipItem( ITEM_INFO* a2, int tEquipIndex );
	int GetEquipIndex1( int mX, int mY, int tEquipIndex );
	int GetEquipIndex2( int mX, int mY, int tEquipIndex );
	int GetTradeIndex1( int mX, int mY, int tTradeIndex );
	int GetTradeIndex2( int mX, int mY, int tTradeIndex );
	int PutTrade1( int mX, int mY, int iIndex, int iQuantity, int tTradeIndex );
	BOOL PutTradeMoney( int mX, int mY, int tMoney );
	BOOL PutChangeMoneyToBigMoney( int mX, int mY, int tMoney );
	BOOL PutChangeBigMoneyToMoney( int mX, int mY, int tBigMoney );
	BOOL PutBigTradeMoney( int mX, int mY, int tBigMoney );
	void GetInventory1( int mX, int mY, int iIndex, int iCount, int* tPage, int* tIndex, int* tX, int* tY, int tInvalidIndex );
	void GetInventory2( int mX, int mY, int iIndex, int iCount, int* tPage, int* tIndex, int* tX, int* tY, int tInvalidIndex );
	void PutInventory1( int mX, int mY, int iIndex, int iCount, int* tPage, int* tIndex, int* tX, int* tY, int tInvalidIndex );
	void PutInventory2( int iIndex, int *tPage, int *tIndex, int *tX, int *tY );
	BOOL PutInventoryMoney( int mX, int mY, int tMoney );
	BOOL PutBigInventoryMoney( int mX, int mY, int tBigMoney );
	int GetPatBagIndex1( int mX, int mY, int tPatBagIndex );
	int GetPatBagIndex2( int mX, int mY, int tPatBagIndex );
    int PutPatBag1( int a2, int a3, int iIndex, int a5 );
	BOOL CheckSpaceFor2X2( int tPage, int tX, int tY );
	void IsFindItem( int mX, int mY, int iIndex, int tActivityValue, int tValue, int tPremium, int tSocket1, int tSocket2, int tSocket3, int tIsBuySell );
	BOOL CheckIsInInventoryForLogin( int tSelectIndex, int iIndex, int *tPage, int *tIndex );
	int GetSocketMessage1( int a1, int a2, int* a3, int* a4 );
	int GetSocketMessage2( int a1, int a2, int* a3, int* a4 );
	int GetSocketMessage3( int a1, int a2 );
	BOOL CheckHaveInventory( int iIndex );
};

BOOL INVENTORY2::Init()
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
    teleport1[0] = 1;
    teleport1[1] = 2;
    teleport1[2] = 3;
    teleport1[3] = 4;
    teleport1[4] = 40;
    teleport1[5] = 43;
    teleport1[6] = 56;
    teleport1[7] = 38;
    teleport1[8] = 55;
    teleport1[9] = 89;
    teleport1[10] = 75;
    teleport1[11] = 90;
    teleport1[12] = 201;
    teleport1[13] = 6;
    teleport1[14] = 7;
    teleport1[15] = 8;
    teleport1[16] = 9;
    teleport1[17] = 41;
    teleport1[18] = 44;
    teleport1[19] = 57;
    teleport1[20] = 38;
    teleport1[21] = 55;
    teleport1[22] = 89;
    teleport1[23] = 75;
    teleport1[24] = 90;
    teleport1[25] = 201;
    teleport1[26] = 11;
    teleport1[27] = 12;
    teleport1[28] = 13;
    teleport1[29] = 14;
    teleport1[30] = 42;
    teleport1[31] = 45;
    teleport1[32] = 58;
    teleport1[33] = 38;
    teleport1[34] = 55;
    teleport1[35] = 89;
    teleport1[36] = 75;
    teleport1[37] = 90;
    teleport1[38] = 201;
    teleport1[39] = 140;
    teleport1[40] = 141;
    teleport1[41] = 142;
    teleport1[42] = 143;
    teleport1[43] = 0;
    teleport1[44] = 0;
    teleport1[45] = 0;
    teleport1[46] = 38;
    teleport1[47] = 55;
    teleport1[48] = 89;
    teleport1[49] = 75;
    teleport1[50] = 90;
    teleport2[0] = 201;
    teleport2[1] = 46;
    teleport2[2] = 16;
    teleport2[3] = 17;
    teleport2[4] = 18;
    teleport2[5] = 62;
    teleport2[6] = 63;
    teleport2[7] = 64;
    teleport2[8] = 59;
    teleport2[9] = 76;
    teleport2[10] = 80;
    teleport2[11] = 91;
    teleport2[12] = 95;
    teleport2[13] = 202;
    teleport2[14] = 206;
    teleport2[15] = 47;
    teleport2[16] = 22;
    teleport2[17] = 23;
    teleport2[18] = 24;
    teleport2[19] = 65;
    teleport2[20] = 66;
    teleport2[21] = 67;
    teleport2[22] = 60;
    teleport2[23] = 77;
    teleport2[24] = 81;
    teleport2[25] = 92;
    teleport2[26] = 96;
    teleport2[27] = 203;
    teleport2[28] = 207;
    teleport2[29] = 48;
    teleport2[30] = 28;
    teleport2[31] = 29;
    teleport2[32] = 30;
    teleport2[33] = 68;
    teleport2[34] = 69;
    teleport2[35] = 70;
    teleport2[36] = 61;
    teleport2[37] = 78;
    teleport2[38] = 82;
    teleport2[39] = 93;
    teleport2[40] = 97;
    teleport2[41] = 204;
    teleport2[42] = 208;
    teleport2[43] = 79;
    teleport2[44] = 83;
    teleport2[45] = 94;
    teleport2[46] = 98;
    teleport2[47] = 205;
    teleport2[48] = 209;
    teleport2[49] = 0;
    teleport2[50] = 0;
    teleport2[51] = 0;
    teleport2[52] = 0;
    teleport2[53] = 0;
    teleport2[54] = 0;
    teleport2[55] = 0;
    aaaa = 0;
    mActive = 0;
    return 1;
}

BOOL INVENTORY2::LBUTTONDOWN(int mX, int mY)
{
    BOOL result; // eax
    char* v4; // eax
    char* v5; // eax
    char* v6; // eax
    D3DCOLOR v7; // [esp-4h] [ebp-30h]
    D3DCOLOR v8; // [esp-4h] [ebp-30h]
    D3DCOLOR v9; // [esp-4h] [ebp-30h]
    ITEM_INFO* v11; // [esp+10h] [ebp-1Ch]
    ITEM_INFO* v12; // [esp+10h] [ebp-1Ch]
    int tIndex; // [esp+14h] [ebp-18h] BYREF
    int tY; // [esp+18h] [ebp-14h] BYREF
    int tPage; // [esp+1Ch] [ebp-10h] BYREF
    int i; // [esp+20h] [ebp-Ch]
    int v17; // [esp+24h] [ebp-8h]
    int v18; // [esp+28h] [ebp-4h] BYREF

    if (!mActive)
        return 0;
    switch (uType)
    {
    case 1:
        mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
        tIndex = GetEquipIndex1(mX, mY, -1);
        if (tIndex != -1)
        {
            if (tIndex == 8)
            {
                mINVENUI[0].unkI = 0;
                unkJ = 0;
            }
            if (mMYINFO[0].mUseAvatar.aAutoState == 1 && tIndex == 7)
                return 1;
            GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
            //CHOICEUI::Set(2, 0, tIndex, mMYINFO[0].mUseAvatar.aEquip[tIndex][0], mMYINFO[0].mUseAvatar.aEquip[tIndex][1], mMYINFO[0].mUseAvatar.aEquip[tIndex][2], mMYINFO[0].mUseAvatar.aEquip[tIndex][3], 0, 0, 0, 0, 0);
            return 1;
        }
        tIndex = INVENTORY2::GetTradeIndex1(mX, mY, -1);
        if (tIndex != -1)
        {
            GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
            v11 = mITEM->Search(mMYINFO[0].mUseAvatar.aTrade[tIndex][0]);
            if (!v11)
                return 1;
            if (v11->iSort == 2)
            {
                if (mMYINFO[0].mUseAvatar.aTrade[tIndex][1] <= 1)
                {
                    //CHOICEUI::Set(6, 0, tIndex, mMYINFO[0].mUseAvatar.aTrade[tIndex][0], 1, mMYINFO[0].mUseAvatar.aTrade[tIndex][2], mMYINFO[0].mUseAvatar.aTrade[tIndex][3], 0, 0, 0, 0, 0);
                    return 1;
                }
                if ((mGXD[0].mKeyboardImmediateData[42] & 0x80) != 0)
                {
                    //CHOICEUI::Set(6, 0, tIndex, mMYINFO[0].mUseAvatar.aTrade[tIndex][0], 0, mMYINFO[0].mUseAvatar.aTrade[tIndex][2], mMYINFO[0].mUseAvatar.aTrade[tIndex][3], 0, 0, 1, mX - 52, mY - 72);
                    return 1;
                }
            }
            //CHOICEUI::Set(6, 0, tIndex, mMYINFO[0].mUseAvatar.aTrade[tIndex][0], mMYINFO[0].mUseAvatar.aTrade[tIndex][1], mMYINFO[0].mUseAvatar.aTrade[tIndex][2], mMYINFO[0].mUseAvatar.aTrade[tIndex][3], 0, 0, 0, 0, 0);
            return 1;
        }
        GetInventory1(mX, mY, 0, 0, &tPage, &tIndex, &v18, &tY, -1);
        if (tPage != -1)
        {
            GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
            v12 = mITEM->Search(mMYINFO[0].mUseAvatar.aInventory[tPage][tIndex][0]);
            if (!v12)
                return 1;
            if (v12->iSort == 2)
            {
                if (mMYINFO[0].mUseAvatar.aInventory[tPage][tIndex][3] <= 1)
                {
                    //CHOICEUI::Set(1, tPage, tIndex, mMYINFO[0].mUseAvatar.aInventory[tPage][tIndex][0], mMYINFO[0].mUseAvatar.aInventory[tPage][tIndex][1], mMYINFO[0].mUseAvatar.aInventory[tPage][tIndex][2], 1, mMYINFO[0].mUseAvatar.aInventory[tPage][tIndex][4], mMYINFO[0].mUseAvatar.aInventory[tPage][tIndex][5], 0, 0, 0);
                    return 1;
                }
                if ((mGXD[0].mKeyboardImmediateData[42] & 0x80) != 0)
                {
                    //CHOICEUI::Set(1, tPage, tIndex, mMYINFO[0].mUseAvatar.aInventory[tPage][tIndex][0], mMYINFO[0].mUseAvatar.aInventory[tPage][tIndex][1], mMYINFO[0].mUseAvatar.aInventory[tPage][tIndex][2], 0, mMYINFO[0].mUseAvatar.aInventory[tPage][tIndex][4], mMYINFO[0].mUseAvatar.aInventory[tPage][tIndex][5], 1, mX - 52, mY - 72);
                    return 1;
                }
            }
            //CHOICEUI::Set(1, tPage, tIndex, mMYINFO[0].mUseAvatar.aInventory[tPage][tIndex][0], mMYINFO[0].mUseAvatar.aInventory[tPage][tIndex][1], mMYINFO[0].mUseAvatar.aInventory[tPage][tIndex][2], mMYINFO[0].mUseAvatar.aInventory[tPage][tIndex][3], mMYINFO[0].mUseAvatar.aInventory[tPage][tIndex][4], mMYINFO[0].mUseAvatar.aInventory[tPage][tIndex][5], 0, 0, 0);
            return 1;
        }
        if (strcmp(mMYINFO[0].mUseAvatar.aGuildName, aEmptyChar))
        {
            if (mMYINFO[0].mUseAvatar.aGuildMarkEffect)
            {
                if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[2594], uX + 50, uY + 412, mX, mY))
                {
                    GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                    mPLAY->DemandGuildMarkEffectOn();
                    return 1;
                }
            }
            else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[2592], uX + 30, uY + 412, mX, mY))
            {
                GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                mPLAY->DemandGuildMarkRegister();
                return 1;
            }
        }
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[2412], uX + 135, uY + 169, mX, mY))
        {
            if (uSubType != 1)
            {
                GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                uSubType = 1;
            }
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[2413], uX + 173, uY + 169, mX, mY))
        {
            if (uSubType != 2)
            {
                GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                uSubType = 2;
            }
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[2414], uX + 211, uY + 169, mX, mY))
        {
            if (uSubType != 3)
            {
                GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                uSubType = 3;
            }
            return 1;
        }
        if (uSubType == 1 && GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[3741], uX + 30, uY + 151, mX, mY))
        {
            if (mPSHOPUI[0].mActive || mNPCUI[0].mActive)
                return 1;
            if (mMYINFO[0].mUseAvatar.aEquip[8][0])
            {
                if (mMYINFO[0].mUseAvatar.aEquip[8][0] == 547 || mMYINFO[0].mUseAvatar.aEquip[8][0] == 548 || mMYINFO[0].mUseAvatar.aEquip[8][0] == 549 || mMYINFO[0].mUseAvatar.aEquip[8][0] == 550 || mMYINFO[0].mUseAvatar.aEquip[8][0] == 86819 || mMYINFO[0].mUseAvatar.aEquip[8][0] == 86820)
                {
                    v8 = mFONTCOLOR[0].mSystemColor[0];
                    v5 = mMESSAGE->Return(2371);
                    //BASICUI::Insert1(v5, v8);
                    result = 1;
                }
                else
                {
                    if (unkI)
                        unkI = 0;
                    else
                        unkI = 1;
                    unkJ = 0;
                    GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                    result = 1;
                }
            }
            else
            {
                v7 = mFONTCOLOR[0].mSystemColor[0];
                v4 = mMESSAGE->Return(2366);
                //BASICUI::Insert1(v4, v7);
                result = 1;
            }
            return result;
        }
        if (!unkI)
            goto LABEL_81;
        tIndex = GetPatBagIndex1(mX, mY, -1);
        if (tIndex == -1)
        {
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[298], uX - 278, uY + 6, mX, mY))
            {
                GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                bIsClick[3] = 1;
                return 1;
            }
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[995], uX - 189, uY + 167, mX, mY))
            {
                GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                bIsClick[4] = 1;
                return 1;
            }
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[996], uX - 91, uY + 167, mX, mY))
            {
                GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                bIsClick[5] = 1;
                return 1;
            }
        LABEL_81:
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[2402], uX + 30, uY + 173, mX, mY))
            {
                if (uIndex)
                {
                    GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                    uIndex = 0;
                }
                result = 1;
            }
            else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[2403], uX + 80, uY + 173, mX, mY))
            {
                if (uIndex == 1)
                {
                    result = 1;
                }
                else
                {
                    GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                    if (mMYINFO[0].mUseAvatar.aInventoryDate >= 1)
                    {
                        uIndex = 1;
                    }
                    else
                    {
                        v9 = mFONTCOLOR[0].mSystemColor[0];
                        v6 = mMESSAGE->Return(156);
                        //BASICUI::Insert1(v6, v9);
                    }
                    result = 1;
                }
            }
            else if (uSubType == 3 && (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[300], uX + 123, uY + 37, mX, mY) || GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[3473], uX + 67, uY + 37, mX, mY)))
            {
                GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                bIsClick[0] = 1;
                result = 1;
            }
            else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[300], uX + 123, uY + 410, mX, mY) || GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[3473], uX + 65, uY + 410, mX, mY))
            {
                GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                bIsClick[1] = 1;
                result = 1;
            }
            else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[298], uX + 229, uY + 6, mX, mY))
            {
                GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                bIsClick[2] = 1;
                result = 1;
            }
            else
            {
                if (!GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[299], uX, uY, mX, mY))
                    return 0;
                result = 1;
            }
        }
        else
        {
            GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
            if (mITEM->Search(mMYINFO[0].mUseAvatar.aPetBag[tIndex]))
                //CHOICEUI::Set(29, 0, tIndex, mMYINFO[0].mUseAvatar.aPetBag[tIndex], 0, 0, 0, 0, 0, 0, 0, 0);
            result = 1;
        }
        return result;
    case 2:
        mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
        uX -= 100;
        uY += 100;
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[318], uX + 13, uY + 18, mX, mY))
        {
            if (unkA)
            {
                GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                unkA = 0;
                unkB = -1;
            }
            result = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[319], uX + 111, uY + 18, mX, mY))
        {
            if (unkA != 1)
            {
                GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                unkA = 1;
                unkB = -1;
            }
            result = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[320], uX + 209, uY + 18, mX, mY))
        {
            if (unkA != 2)
            {
                GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                unkA = 2;
                unkB = -1;
            }
            result = 1;
        }
        else
        {
            if (unkA == 1 || unkA == 3)
            {
                if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[995], uX + 109, uY + 373, mX, mY))
                    goto LABEL_119;
                if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[996], uX + 207, uY + 373, mX, mY))
                    goto LABEL_121;
            }
            for (i = 10 * unkA; i < 10 * unkA + 10; ++i)
            {
                if (mMYINFO[0].mUseAvatar.aSkill[i][0] >= 1 && mMYINFO[0].mUseAvatar.aSkill[i][0] != 139 && mMYINFO[0].mUseAvatar.aSkill[i][0] != 140 && mMYINFO[0].mUseAvatar.aSkill[i][0] != 141 && mMYINFO[0].mUseAvatar.aSkill[i][0] != 142 && mMYINFO[0].mUseAvatar.aSkill[i][0] != 143 && mMYINFO[0].mUseAvatar.aSkill[i][0] != 144 && mMYINFO[0].mUseAvatar.aSkill[i][0] != 145 && mMYINFO[0].mUseAvatar.aSkill[i][0] != 146 && mMYINFO[0].mUseAvatar.aSkill[i][0] != 147 && mMYINFO[0].mUseAvatar.aSkill[i][0] != 148 && mMYINFO[0].mUseAvatar.aSkill[i][0] != 149 && mMYINFO[0].mUseAvatar.aSkill[i][0] != 150 && mX >= uX + 58 && mX <= uX + 304 && mY >= uY + 30 * (i - 10 * unkA) + 58 && mY <= uY + 30 * (i - 10 * unkA) + 81)
                {
                    if (i != unkB)
                    {
                        GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                        unkB = i;
                    }
                    return 1;
                }
            }
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[298], uX + 311, uY + 6, mX, mY))
                goto LABEL_148;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[2628], uX + 268, uY + 377, mX, mY))
                goto LABEL_224;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[749], uX, uY, mX, mY))
            {
                result = 1;
            }
            else
            {
                mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
                if (!GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[299], uX, uY, mX, mY))
                    return 0;
                result = 1;
            }
        }
        return result;
    case 3:
        mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
        uX -= 100;
        uY += 100;
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[318], uX + 13, uY + 18, mX, mY))
        {
            if (unkA)
            {
                GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                unkA = 0;
                unkB = -1;
            }
            result = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[319], uX + 111, uY + 18, mX, mY))
        {
            if (unkA != 1)
            {
                GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                unkA = 1;
                unkB = -1;
            }
            result = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[320], uX + 209, uY + 18, mX, mY))
        {
            if (unkA != 2)
            {
                GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                unkA = 2;
                unkB = -1;
            }
            result = 1;
        }
        else
        {
            if (unkA != 1 && unkA != 3)
                goto LABEL_171;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[995], uX + 109, uY + 373, mX, mY))
            {
            LABEL_119:
                bIsClick[20] = 1;
                GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                return 1;
            }
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[996], uX + 207, uY + 373, mX, mY))
            {
            LABEL_121:
                bIsClick[21] = 1;
                GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                result = 1;
            }
            else
            {
            LABEL_171:
                for (i = 10 * unkA; i < 10 * unkA + 10; ++i)
                {
                    if (mMYINFO[0].mUseAvatar.aSkill[i][0] >= 1 && mMYINFO[0].mUseAvatar.aSkill[i][0] != 139 && mMYINFO[0].mUseAvatar.aSkill[i][0] != 140 && mMYINFO[0].mUseAvatar.aSkill[i][0] != 141 && mMYINFO[0].mUseAvatar.aSkill[i][0] != 142 && mMYINFO[0].mUseAvatar.aSkill[i][0] != 143 && mMYINFO[0].mUseAvatar.aSkill[i][0] != 144 && mMYINFO[0].mUseAvatar.aSkill[i][0] != 145 && mMYINFO[0].mUseAvatar.aSkill[i][0] != 146 && mMYINFO[0].mUseAvatar.aSkill[i][0] != 147 && mMYINFO[0].mUseAvatar.aSkill[i][0] != 148 && mMYINFO[0].mUseAvatar.aSkill[i][0] != 149 && mMYINFO[0].mUseAvatar.aSkill[i][0] != 150 && mX >= uX + 58 && mX <= uX + 304 && mY >= uY + 30 * (i - 10 * unkA) + 58 && mY <= uY + 30 * (i - 10 * unkA) + 81)
                    {
                        if (i != unkB)
                        {
                            GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                            unkB = i;
                        }
                        return 1;
                    }
                }
                if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[298], uX + 311, uY + 6, mX, mY))
                    goto LABEL_148;
                if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[2629], uX + 268, uY + 377, mX, mY))
                    goto LABEL_224;
                if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[749], uX, uY, mX, mY))
                {
                    result = 1;
                }
                else
                {
                    mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
                    if (!GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[299], uX, uY, mX, mY))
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
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[1657], uX + 80, uY + 106, mX, mY))
        {
            if (unkC != 1)
            {
                GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                unkC = 1;
            }
            result = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[1657], uX + 188, uY + 106, mX, mY))
        {
            if (unkC != 2)
            {
                GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                unkC = 2;
            }
            result = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[1657], uX + 80, uY + 128, mX, mY))
        {
            if (unkC != 3)
            {
                GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                unkC = 3;
            }
            result = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[1657], uX + 188, uY + 128, mX, mY))
        {
            if (unkC != 4)
            {
                GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                unkC = 4;
            }
            result = 1;
        }
        else
        {
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[835], uX + 134, uY + 177, mX, mY))
                goto LABEL_148;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[837], uX + 191, uY + 177, mX, mY))
                goto LABEL_224;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[2624], uX, uY, mX, mY))
            {
                result = 1;
            }
            else
            {
                mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
                if (!GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[299], uX, uY, mX, mY))
                    return 0;
                result = 1;
            }
        }
        return result;
    case 5:
        mMYINFO->AdjustScreenCoord(299, 385, 59, &uX, &uY);
        uX = uX;
        uY = uY;
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[298], uX + 235, uY + 24, mX, mY))
            goto LABEL_148;
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[995], uX + 71, uY + 605, mX, mY))
            goto LABEL_232;
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[996], uX + 168, uY + 605, mX, mY))
            goto LABEL_234;
        for (i = 0; i < 13; ++i)
        {
            if (teleport1[13 * mMYINFO[0].mUseAvatar.aTribe + i] && mX > uX + 37 && mX < uX + 217 && mY > uY + 18 * i + 44 && mY < uY + 18 * i + 56)
                goto LABEL_243;
        }
        if (mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe) != -1)
        {
            for (i = 13; i < 17; ++i)
            {
                if (equipPart[13 * mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe) + i] && mX > uX + 37 && mX < uX + 217 && mY > uY + 18 * i + 44 && mY < uY + 18 * i + 56)
                    goto LABEL_243;
            }
        }
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[1190], uX, uY, mX, mY))
            return 1;
        mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
        return GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[299], uX, uY, mX, mY);
    case 6:
        mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
        uX -= 100;
        uY += 100;
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[995], uX + 86, uY + 152, mX, mY))
            goto LABEL_148;
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[996], uX + 184, uY + 152, mX, mY))
        {
        LABEL_224:
            GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
            bIsClick[11] = 1;
            result = 1;
        }
        else
        {
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[995], uX + 86, uY + 174, mX, mY))
                goto LABEL_289;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[996], uX + 184, uY + 174, mX, mY))
                goto LABEL_291;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[995], uX + 86, uY + 196, mX, mY))
                goto LABEL_293;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[996], uX + 184, uY + 196, mX, mY))
                goto LABEL_295;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[9], uX + 146, uY + 231, mX, mY))
                goto LABEL_297;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[12], uX + 213, uY + 231, mX, mY))
                goto LABEL_299;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[1192], uX, uY, mX, mY))
            {
                result = 1;
            }
            else
            {
                mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
                if (!GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[299], uX, uY, mX, mY))
                    return 0;
                result = 1;
            }
        }
        return result;
    case 7:
        mMYINFO->AdjustScreenCoord(299, 385, 59, &uX, &uY);
        uX = uX;
        uY = uY;
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[298], uX + 235, uY + 24, mX, mY))
            goto LABEL_148;
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[995], uX + 71, uY + 605, mX, mY))
            goto LABEL_232;
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[996], uX + 168, uY + 605, mX, mY))
            goto LABEL_234;
        switch (mMYINFO[0].mUseAvatar.aTribe)
        {
        case 0:
            v17 = mMYINFO[0].mPresentZoneNumber;
            mMYINFO[0].mPresentZoneNumber = 1;
            break;
        case 1:
            v17 = mMYINFO[0].mPresentZoneNumber;
            mMYINFO[0].mPresentZoneNumber = 6;
            break;
        case 2:
            v17 = mMYINFO[0].mPresentZoneNumber;
            mMYINFO[0].mPresentZoneNumber = 11;
            break;
        case 3:
            v17 = mMYINFO[0].mPresentZoneNumber;
            mMYINFO[0].mPresentZoneNumber = 140;
            break;
        default:
            break;
        }
        for (i = 0; i < mNPCUI->ReturnGuardMoveNum(); ++i)
        {
            if (mNPCUI->ReturnGuardMoveZoneNumber(i) && mX > uX + 37 && mX < uX + 217 && mY > uY + 18 * i + 21 && mY < uY + 18 * i + 33)
                goto LABEL_279;
        }
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[1190], uX, uY, mX, mY))
        {
            mMYINFO[0].mPresentZoneNumber = v17;
            result = 1;
        }
        else
        {
            mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
            if (!GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[299], uX, uY, mX, mY))
            {
                mMYINFO[0].mPresentZoneNumber = v17;
                return 0;
            }
            mMYINFO[0].mPresentZoneNumber = v17;
            result = 1;
        }
        return result;
    case 8:
        mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
        uX -= 100;
        uY += 100;
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[995], uX + 86, uY + 174, mX, mY))
        {
        LABEL_289:
            GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
            bIsClick[12] = 1;
            result = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[996], uX + 184, uY + 174, mX, mY))
        {
        LABEL_291:
            GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
            bIsClick[13] = 1;
            result = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[995], uX + 86, uY + 196, mX, mY))
        {
        LABEL_293:
            GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
            bIsClick[14] = 1;
            result = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[996], uX + 184, uY + 196, mX, mY))
        {
        LABEL_295:
            GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
            bIsClick[15] = 1;
            result = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[9], uX + 146, uY + 231, mX, mY))
        {
        LABEL_297:
            GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
            bIsClick[16] = 1;
            result = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[12], uX + 213, uY + 231, mX, mY))
        {
        LABEL_299:
            GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
            bIsClick[17] = 1;
            result = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[1192], uX, uY, mX, mY))
        {
            result = 1;
        }
        else
        {
            mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
            if (!GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[299], uX, uY, mX, mY))
                return 0;
            result = 1;
        }
        return result;
    case 9:
        mMYINFO->AdjustScreenCoord(299, 385, 59, &uX, &uY);
        uX = uX;
        uY = uY;
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[298], uX + 235, uY + 24, mX, mY))
            goto LABEL_148;
        for (i = 0; i < 14; ++i)
        {
            if (teleport2[14 * mMYINFO[0].mUseAvatar.aTribe + 1 + i] && mX > uX + 37 && mX < uX + 217 && mY > uY + 18 * i + 44 && mY < uY + 18 * i + 56)
            {
            LABEL_243:
                GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                bIsClick[i + 11] = 1;
                return 1;
            }
        }
        if (mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe) != -1)
        {
            for (i = 14; i < 28; ++i)
            {
                if (teleport1[14 * mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe) + 38 + i] && mX > uX + 37 && mX < uX + 217 && mY > uY + 18 * i + 44 && mY < uY + 18 * i + 56)
                    goto LABEL_243;
            }
        }
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[1190], uX, uY, mX, mY))
            return 1;
        mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
        return GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[299], uX, uY, mX, mY);
    case 10:
        mMYINFO->AdjustScreenCoord(299, 385, 59, &uX, &uY);
        uX = uX;
        uY = uY;
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[298], uX + 235, uY + 24, mX, mY))
        {
        LABEL_148:
            GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
            bIsClick[10] = 1;
            result = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[995], uX + 71, uY + 605, mX, mY))
        {
        LABEL_232:
            GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
            bIsClick[45] = 1;
            result = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[996], uX + 168, uY + 605, mX, mY))
        {
        LABEL_234:
            GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
            bIsClick[46] = 1;
            result = 1;
        }
        else
        {
            switch (mMYINFO[0].mUseAvatar.aTribe)
            {
            case 0:
                v17 = mMYINFO[0].mPresentZoneNumber;
                mMYINFO[0].mPresentZoneNumber = 1;
                break;
            case 1:
                v17 = mMYINFO[0].mPresentZoneNumber;
                mMYINFO[0].mPresentZoneNumber = 6;
                break;
            case 2:
                v17 = mMYINFO[0].mPresentZoneNumber;
                mMYINFO[0].mPresentZoneNumber = 11;
                break;
            case 3:
                v17 = mMYINFO[0].mPresentZoneNumber;
                mMYINFO[0].mPresentZoneNumber = 140;
                break;
            default:
                break;
            }
            for (i = 0; i < mNPCUI->ReturnGuardMoveNum2(); ++i)
            {
                if (mNPCUI->ReturnGuardMoveZoneNumber2(i) && mX > uX + 37 && mX < uX + 217 && mY > uY + 18 * i + 21 && mY < uY + 18 * i + 33)
                {
                LABEL_279:
                    GSOUND::Play(&mGDATA[0].mSOUND_05[2], 0, 100, 1);
                    bIsClick[i + 11] = 1;
                    mMYINFO[0].mPresentZoneNumber = v17;
                    return 1;
                }
            }
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[1190], uX, uY, mX, mY))
            {
                mMYINFO[0].mPresentZoneNumber = v17;
                result = 1;
            }
            else
            {
                mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
                if (!GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[299], uX, uY, mX, mY))
                {
                    mMYINFO[0].mPresentZoneNumber = v17;
                    return 0;
                }
                mMYINFO[0].mPresentZoneNumber = v17;
                result = 1;
            }
        }
        return result;
    default:
        return 0;
    }
}

BOOL __cdecl INVENTORY2::LBUTTONUP(int mX, int mY)
{
    INVENUI* v2; // ecx
    BOOL result; // eax
    char* v4; // eax
    char* v5; // eax
    char* v6; // eax
    char* v7; // eax
    int v8; // esi
    int v9; // esi
    int v10; // esi
    int v11; // eax
    int v12; // esi
    int v13; // eax
    int v14; // eax
    int v15; // eax
    int v16; // eax
    int v17; // eax
    int v18; // esi
    int v19; // esi
    char* v20; // eax
    char* v21; // eax
    char* v22; // eax
    char* v23; // eax
    char* v24; // eax
    char* v25; // eax
    char* v26; // eax
    char* v27; // eax
    char* v28; // eax
    char* v29; // eax
    char* v30; // eax
    char* v31; // eax
    char* v32; // eax
    char* v33; // eax
    char* v34; // eax
    char* v35; // eax
    int v36; // esi
    int v37; // esi
    char* v38; // eax
    int v39; // esi
    int v40; // eax
    int v41; // esi
    int v42; // eax
    char* v43; // eax
    int v44; // eax
    int v45; // eax
    int v46; // eax
    int v47; // eax
    int v48; // esi
    int v49; // esi
    char* v50; // eax
    char* v51; // eax
    D3DCOLOR v52; // [esp-4h] [ebp-54h]
    D3DCOLOR v53; // [esp-4h] [ebp-54h]
    D3DCOLOR v54; // [esp-4h] [ebp-54h]
    D3DCOLOR v55; // [esp-4h] [ebp-54h]
    D3DCOLOR v56; // [esp-4h] [ebp-54h]
    D3DCOLOR v57; // [esp-4h] [ebp-54h]
    D3DCOLOR v58; // [esp-4h] [ebp-54h]
    D3DCOLOR v59; // [esp-4h] [ebp-54h]
    D3DCOLOR v60; // [esp-4h] [ebp-54h]
    D3DCOLOR v61; // [esp-4h] [ebp-54h]
    D3DCOLOR v62; // [esp-4h] [ebp-54h]
    D3DCOLOR v63; // [esp-4h] [ebp-54h]
    D3DCOLOR v64; // [esp-4h] [ebp-54h]
    char* v65; // [esp-4h] [ebp-54h]
    D3DCOLOR v66; // [esp-4h] [ebp-54h]
    char* v67; // [esp-4h] [ebp-54h]
    D3DCOLOR v68; // [esp-4h] [ebp-54h]
    D3DCOLOR v69; // [esp-4h] [ebp-54h]
    D3DCOLOR v70; // [esp-4h] [ebp-54h]
    D3DCOLOR v71; // [esp-4h] [ebp-54h]
    D3DCOLOR v72; // [esp-4h] [ebp-54h]
    D3DCOLOR v73; // [esp-4h] [ebp-54h]
    D3DCOLOR v74; // [esp-4h] [ebp-54h]
    D3DCOLOR v75; // [esp-4h] [ebp-54h]
    INVENUI* tX; // [esp+34h] [ebp-1Ch]
    float tCoord[3]; // [esp+38h] [ebp-18h] BYREF
    int tZoneNumber; // [esp+44h] [ebp-Ch]
    int tIndex; // [esp+48h] [ebp-8h]
    int v80; // [esp+4Ch] [ebp-4h]

    tX = v2;
    if (!mActive)
        return 0;
    switch (uType)
    {
    case 1:
        mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
        if (tX->bIsClick[0])
        {
            tX->bIsClick[0] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[300], tX->uX + 123, tX->uY + 37, mX, mY))
            {
                if (mMYINFO[0].mUseAvatar.aTradeMoney >= 1)
                    //CHOICEUI::Set(11, 0, 0, 0, 0, 0, 0, 0, 0, 1, mX - 52, mY - 72);
                result = 1;
            }
            else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[3473], tX->uX + 67, tX->uY + 37, mX, mY))
            {
                if (mMYINFO[0].mUseAvatar.aBigTradeMoney >= 1)
                    //CHOICEUI::Set(24, 0, 0, 0, 0, 0, 0, 0, 0, 1, mX - 52, mY - 72);
                result = 1;
            }
            else
            {
                result = 1;
            }
        }
        else if (tX->bIsClick[1])
        {
            tX->bIsClick[1] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[300], tX->uX + 123, tX->uY + 410, mX, mY))
            {
                if (mMYINFO[0].mUseAvatar.aMoney >= 1)
                    //CHOICEUI::Set(10, 0, 0, 0, 0, 0, 0, 0, 0, 1, mX - 52, mY - 72);
                result = 1;
            }
            else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[3473], tX->uX + 65, tX->uY + 410, mX, mY))
            {
                if (mMYINFO[0].mUseAvatar.aBigMoney >= 1)
                    //CHOICEUI::Set(23, 0, 0, 0, 0, 0, 0, 0, 0, 1, mX - 52, mY - 72);
                result = 1;
            }
            else
            {
                result = 1;
            }
        }
        else if (tX->bIsClick[2])
        {
            tX->bIsClick[2] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[298], tX->uX + 229, tX->uY + 6, mX, mY))
            {
                //if (mTRADEUI[0].mActive)
                //    TRADEUI::Off(mTRADEUI, 1);
                //if (mPSHOPUI[0].mActive)
                //    PSHOPUI::Off();
                //if (mNPCUI[0].mActive)
                //    mNPCUI->OffForClickNPC();
                INVENTORY2::Off();
                result = 1;
            }
            else
            {
                result = 1;
            }
        }
        else
        {
            if (!tX->unkI)
                return 0;
            if (tX->bIsClick[3])
            {
                tX->bIsClick[3] = 0;
                if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[298], tX->uX - 278, tX->uY + 6, mX, mY))
                {
                    tX->unkI = 0;
                    tX->unkJ = 0;
                }
                result = 1;
            }
            else if (tX->bIsClick[4])
            {
                tX->bIsClick[4] = 0;
                if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[995], tX->uX - 189, tX->uY + 167, mX, mY))
                    tX->unkJ = 0;
                result = 1;
            }
            else
            {
                if (!tX->bIsClick[5])
                    return 0;
                tX->bIsClick[5] = 0;
                if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[996], tX->uX - 91, tX->uY + 167, mX, mY))
                {
                    if (mMYINFO[0].mUseAvatar.aPetBagDate)
                        tX->unkJ = 1;
                    result = 1;
                }
                else
                {
                    result = 1;
                }
            }
        }
        return result;
    case 2:
        mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
        tX->uX -= 100;
        tX->uY += 100;
        if (tX->bIsClick[20])
        {
            tX->bIsClick[20] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[995], tX->uX + 109, tX->uY + 373, mX, mY))
            {
                tX->unkA = 1;
                tX->unkB = -1;
            }
            result = 1;
        }
        else if (tX->bIsClick[21])
        {
            tX->bIsClick[21] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[996], tX->uX + 207, tX->uY + 373, mX, mY))
            {
                tX->unkA = 3;
                tX->unkB = -1;
            }
            result = 1;
        }
        else if (tX->bIsClick[10])
        {
            tX->bIsClick[10] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[298], tX->uX + 311, tX->uY + 6, mX, mY))
                tX->uType = 1;
            result = 1;
        }
        else
        {
            if (!tX->bIsClick[11])
                return 0;
            tX->bIsClick[11] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[2628], tX->uX + 268, tX->uY + 377, mX, mY))
            {
                if (tX->unkB == -1)
                {
                    v52 = mFONTCOLOR[0].mSystemColor[0];
                    v4 = mMESSAGE->Return(642);
                    //BASICUI::Insert1(v4, v52);
                    result = 1;
                }
                else if (mMYINFO[0].mMoveZoneState)
                {
                    result = 1;
                }
                else
                {
                    if (!mMYINFO[0].mCheckSendItemPacket)
                    {
                        mTRANSFER->T_USE_INVENTORY_ITEM_SEND(mMYINFO[0].mUseInventoryPage, mMYINFO[0].mUseInventoryIndex, tX->unkB);
                        mMYINFO[0].mCheckSendItemPacket = 1;
                        mMYINFO[0].mSendItemPacketPostTime = mApp[0].hPresentElapsedSeconds;
                        tX->uType = 1;
                    }
                    result = 1;
                }
            }
            else
            {
                result = 1;
            }
        }
        return result;
    case 3:
        mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
        tX->uX -= 100;
        tX->uY += 100;
        if (tX->bIsClick[20])
        {
            tX->bIsClick[20] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[995], tX->uX + 109, tX->uY + 373, mX, mY))
            {
                tX->unkA = 1;
                tX->unkB = -1;
            }
            result = 1;
        }
        else if (tX->bIsClick[21])
        {
            tX->bIsClick[21] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[996], tX->uX + 207, tX->uY + 373, mX, mY))
            {
                tX->unkA = 3;
                tX->unkB = -1;
            }
            result = 1;
        }
        else if (tX->bIsClick[10])
        {
            tX->bIsClick[10] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[298], tX->uX + 311, tX->uY + 6, mX, mY))
                tX->uType = 1;
            result = 1;
        }
        else
        {
            if (!tX->bIsClick[11])
                return 0;
            tX->bIsClick[11] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[2629], tX->uX + 268, tX->uY + 377, mX, mY))
            {
                if (tX->unkB == -1)
                {
                    v53 = mFONTCOLOR[0].mSystemColor[0];
                    v5 = mMESSAGE->Return(667);
                    //BASICUI::Insert1(v5, v53);
                    result = 1;
                }
                else if (mMYINFO[0].mMoveZoneState)
                {
                    result = 1;
                }
                else
                {
                    if (!mMYINFO[0].mCheckSendItemPacket)
                    {
                        mTRANSFER->T_USE_INVENTORY_ITEM_SEND(mMYINFO[0].mUseInventoryPage, mMYINFO[0].mUseInventoryIndex, tX->unkB);
                        mMYINFO[0].mCheckSendItemPacket = 1;
                        mMYINFO[0].mSendItemPacketPostTime = mApp[0].hPresentElapsedSeconds;
                        tX->uType = 1;
                    }
                    result = 1;
                }
            }
            else
            {
                result = 1;
            }
        }
        return result;
    case 4:
        mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
        tX->uX -= 100;
        tX->uY += 100;
        if (tX->bIsClick[10])
        {
            tX->bIsClick[10] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[835], tX->uX + 134, tX->uY + 177, mX, mY))
            {
                if (tX->unkC)
                {
                    switch (tX->unkC)
                    {
                    case 1:
                        if (mMYINFO[0].mUseAvatar.aStr > 1)
                            goto LABEL_115;
                        goto LABEL_114;
                    case 2:
                        if (mMYINFO[0].mUseAvatar.aDex > 1)
                            goto LABEL_115;
                        goto LABEL_114;
                    case 3:
                        if (mMYINFO[0].mUseAvatar.aVit > 1)
                            goto LABEL_115;
                        goto LABEL_114;
                    case 4:
                        if (mMYINFO[0].mUseAvatar.aInt > 1)
                            goto LABEL_115;
                    LABEL_114:
                        v55 = mFONTCOLOR[0].mSystemColor[0];
                        v7 = mMESSAGE->Return(1187);
                        //BASICUI::Insert1(v7, v55);
                        result = 1;
                        break;
                    default:
                    LABEL_115:
                        if (mMYINFO[0].mMoveZoneState)
                        {
                            result = 1;
                        }
                        else
                        {
                            if (!mMYINFO[0].mCheckSendItemPacket)
                            {
                                mTRANSFER->T_USE_INVENTORY_ITEM_SEND(mMYINFO[0].mUseInventoryPage, mMYINFO[0].mUseInventoryIndex, tX->unkC);
                                mMYINFO[0].mCheckSendItemPacket = 1;
                                mMYINFO[0].mSendItemPacketPostTime = mApp[0].hPresentElapsedSeconds;
                                tX->uType = 1;
                            }
                            result = 1;
                        }
                        break;
                    }
                }
                else
                {
                    v54 = mFONTCOLOR[0].mSystemColor[0];
                    v6 = mMESSAGE->Return(680);
                    //BASICUI::Insert1(v6, v54);
                    result = 1;
                }
            }
            else
            {
                result = 1;
            }
        }
        else
        {
            if (!tX->bIsClick[11])
                return 0;
            tX->bIsClick[11] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[837], tX->uX + 191, tX->uY + 177, mX, mY))
                tX->uType = 1;
            result = 1;
        }
        return result;
    case 5:
        mMYINFO->AdjustScreenCoord(299, 385, 59, &uX, &uY);
        tX->uX = tX->uX;
        tX->uY = tX->uY;
        if (tX->bIsClick[10])
        {
            tX->bIsClick[10] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[298], tX->uX + 235, tX->uY + 24, mX, mY))
                tX->uType = 1;
            result = 1;
        }
        else if (tX->bIsClick[45])
        {
            tX->bIsClick[45] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[995], tX->uX + 71, tX->uY + 605, mX, mY))
                tX->uType = 5;
            result = 1;
        }
        else if (tX->bIsClick[46])
        {
            tX->bIsClick[46] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[996], tX->uX + 168, tX->uY + 605, mX, mY))
                tX->uType = 7;
            result = 1;
        }
        else
        {
            for (tIndex = 0; tIndex < 13; ++tIndex)
            {
                if (tX->teleport1[13 * mMYINFO[0].mUseAvatar.aTribe + tIndex] && tX->bIsClick[tIndex + 11])
                {
                    tX->bIsClick[tIndex + 11] = 0;
                    if (mX <= tX->uX + 37 || mX >= tX->uX + 217 || mY <= tX->uY + 18 * tIndex + 44 || mY >= tX->uY + 18 * tIndex + 56)
                        return 1;
                    if (mMYINFO[0].mPresentZoneNumber == tX->teleport1[13 * mMYINFO[0].mUseAvatar.aTribe + tIndex])
                        goto LABEL_438;
                    v8 = mMYINFO[0].mUseAvatar.aLevel2 + mMYINFO[0].mUseAvatar.aLevel1;
                    if (v8 < mZONEMAININFO->ReturnMinZoneLevelInfo(tX->teleport1[13 * mMYINFO[0].mUseAvatar.aTribe + tIndex]))
                        goto LABEL_441;
                    v9 = mMYINFO[0].mUseAvatar.aLevel2 + mMYINFO[0].mUseAvatar.aLevel1;
                    if (v9 > mZONEMAININFO->ReturnMaxZoneLevelInfo(tX->teleport1[13 * mMYINFO[0].mUseAvatar.aTribe + tIndex]))
                        goto LABEL_441;
                    INVENTORY2::Off();
                    if (!mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO[0].mUseAvatar.aTribe, tX->teleport1[13 * mMYINFO[0].mUseAvatar.aTribe + tIndex], tCoord))
                        mZONEMOVEINFO->SetFirstCoord(tX->teleport1[13 * mMYINFO[0].mUseAvatar.aTribe + tIndex], tCoord);
                    if (mMYINFO[0].mMoveZoneState)
                        return 1;
                    if (!mMYINFO[0].mCheckSendItemPacket)
                    {
                        mMYINFO[0].mMoveZoneState = 1;
                        mMYINFO[0].mMoveZoneSort = 9;
                        mMYINFO[0].mMoveZoneValue = 0;
                        mMYINFO[0].mNextZoneNumber = tX->teleport1[13 * mMYINFO[0].mUseAvatar.aTribe + tIndex];
                        memset(&mMYINFO[0].mAction, 0, sizeof(mMYINFO[0].mAction));
                        mMYINFO[0].mAction.aType = 0;
                        mMYINFO[0].mAction.aSort = 1;
                        mMYINFO[0].mAction.aFrame = 0.0;
                        mMYINFO[0].mAction.aLocation[0] = tCoord[0];
                        mMYINFO[0].mAction.aLocation[1] = tCoord[1];
                        mMYINFO[0].mAction.aLocation[2] = tCoord[2];
                        mMYINFO[0].mAction.aFront = (rand() % 360);
                        mMYINFO[0].mAction.aTargetFront = mMYINFO[0].mAction.aFront;
                        mTRANSFER->T_DEMAND_ZONE_SERVER_INFO_2(mMYINFO[0].mMoveZoneSort, tX->teleport1[13 * mMYINFO[0].mUseAvatar.aTribe + tIndex]);
                    }
                    return 1;
                }
            }
            if (mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe) == -1)
                return 0;
            for (tIndex = 13; ; ++tIndex)
            {
                if (tIndex >= 17)
                    return 0;
                if (tX->equipPart[13 * mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe) + tIndex] && tX->bIsClick[tIndex + 11])
                    break;
            }
            tX->bIsClick[tIndex + 11] = 0;
            if (mX > tX->uX + 37 && mX < tX->uX + 217 && mY > tX->uY + 18 * tIndex + 44 && mY < tX->uY + 18 * tIndex + 56)
            {
                if (mMYINFO[0].mPresentZoneNumber == tX->equipPart[13 * mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe) + tIndex])
                    goto LABEL_438;
                v10 = mMYINFO[0].mUseAvatar.aLevel2 + mMYINFO[0].mUseAvatar.aLevel1;
                v11 = mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe);
                if (v10 < mZONEMAININFO->ReturnMinZoneLevelInfo(tX->equipPart[13 * v11 + tIndex]))
                    goto LABEL_441;
                v12 = mMYINFO[0].mUseAvatar.aLevel2 + mMYINFO[0].mUseAvatar.aLevel1;
                v13 = mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe);
                if (v12 > mZONEMAININFO->ReturnMaxZoneLevelInfo(tX->equipPart[13 * v13 + tIndex]))
                    goto LABEL_441;
                INVENTORY2::Off();
                v14 = mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe);
                if (!mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO[0].mUseAvatar.aTribe, tX->equipPart[13 * v14 + tIndex], tCoord))
                {
                    v15 = mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe);
                    mZONEMOVEINFO->SetFirstCoord(tX->equipPart[13 * v15 + tIndex], tCoord);
                }
                if (mMYINFO[0].mMoveZoneState)
                {
                    result = 1;
                }
                else
                {
                    if (!mMYINFO[0].mCheckSendItemPacket)
                    {
                        mMYINFO[0].mMoveZoneState = 1;
                        mMYINFO[0].mMoveZoneSort = 9;
                        mMYINFO[0].mMoveZoneValue = 0;
                        v16 = mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe);
                        mMYINFO[0].mNextZoneNumber = tX->equipPart[13 * v16 + tIndex];
                        memset(&mMYINFO[0].mAction, 0, sizeof(mMYINFO[0].mAction));
                        mMYINFO[0].mAction.aType = 0;
                        mMYINFO[0].mAction.aSort = 1;
                        mMYINFO[0].mAction.aFrame = 0.0;
                        mMYINFO[0].mAction.aLocation[0] = tCoord[0];
                        mMYINFO[0].mAction.aLocation[1] = tCoord[1];
                        mMYINFO[0].mAction.aLocation[2] = tCoord[2];
                        mMYINFO[0].mAction.aFront = (rand() % 360);
                        mMYINFO[0].mAction.aTargetFront = mMYINFO[0].mAction.aFront;
                        v17 = mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe);
                        mTRANSFER->T_DEMAND_ZONE_SERVER_INFO_2(mMYINFO[0].mMoveZoneSort, tX->equipPart[13 * v17 + tIndex]);
                    }
                    result = 1;
                }
            }
            else
            {
                result = 1;
            }
        }
        return result;
    case 6:
        mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
        tX->uX -= 100;
        tX->uY += 100;
        if (tX->bIsClick[10])
        {
            tX->bIsClick[10] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[995], tX->uX + 86, tX->uY + 152, mX, mY))
            {
                if (tX->unkD == 1)
                    tX->unkD = 0;
                result = 1;
            }
            else
            {
                result = 1;
            }
        }
        else if (tX->bIsClick[11])
        {
            tX->bIsClick[11] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[996], tX->uX + 184, tX->uY + 152, mX, mY))
            {
                if (!tX->unkD)
                    tX->unkD = 1;
                result = 1;
            }
            else
            {
                result = 1;
            }
        }
        else if (tX->bIsClick[12])
        {
            tX->bIsClick[12] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[995], tX->uX + 86, tX->uY + 174, mX, mY))
            {
                if (tX->unkE > 0)
                    --tX->unkE;
                result = 1;
            }
            else
            {
                result = 1;
            }
        }
        else if (tX->bIsClick[13])
        {
            tX->bIsClick[13] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[996], tX->uX + 184, tX->uY + 174, mX, mY))
            {
                if (tX->unkE < 6)
                    ++tX->unkE;
                result = 1;
            }
            else
            {
                result = 1;
            }
        }
        else if (tX->bIsClick[14])
        {
            tX->bIsClick[14] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[995], tX->uX + 86, tX->uY + 196, mX, mY))
            {
                if (tX->unkF > 0)
                    --tX->unkF;
                result = 1;
            }
            else
            {
                result = 1;
            }
        }
        else if (tX->bIsClick[15])
        {
            tX->bIsClick[15] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[996], tX->uX + 184, tX->uY + 196, mX, mY))
            {
                if (tX->unkF < 2)
                    ++tX->unkF;
                result = 1;
            }
            else
            {
                result = 1;
            }
        }
        else if (tX->bIsClick[16])
        {
            tX->bIsClick[16] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[9], tX->uX + 146, tX->uY + 231, mX, mY))
            {
                if (mMYINFO[0].mUseAvatar.aGender == tX->unkD && mMYINFO[0].mUseAvatar.aHeadType == tX->unkE && mMYINFO[0].mUseAvatar.aFaceType == tX->unkF)
                    goto LABEL_351;
                if (mMYINFO[0].mMoveZoneState)
                {
                    result = 1;
                }
                else
                {
                    if (!mMYINFO[0].mCheckSendItemPacket)
                    {
                        mTRANSFER->T_USE_INVENTORY_ITEM_SEND(mMYINFO[0].mUseInventoryPage, mMYINFO[0].mUseInventoryIndex, 100 * (tX->unkF + 1) + tX->unkD + 10 * (tX->unkE + 1) + 1);
                        mMYINFO[0].mCheckSendItemPacket = 1;
                        mMYINFO[0].mSendItemPacketPostTime = mApp[0].hPresentElapsedSeconds;
                        tX->uType = 1;
                    }
                    result = 1;
                }
            }
            else
            {
                result = 1;
            }
        }
        else
        {
            if (!tX->bIsClick[17])
                return 0;
            tX->bIsClick[17] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[12], tX->uX + 213, tX->uY + 231, mX, mY))
                tX->uType = 1;
            result = 1;
        }
        return result;
    case 7:
        mMYINFO->AdjustScreenCoord(299, 385, 59, &uX, &uY);
        tX->uX = tX->uX;
        tX->uY = tX->uY;
        if (tX->bIsClick[10])
        {
            tX->bIsClick[10] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[298], tX->uX + 235, tX->uY + 24, mX, mY))
                tX->uType = 1;
            result = 1;
        }
        else if (tX->bIsClick[45])
        {
            tX->bIsClick[45] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[995], tX->uX + 71, tX->uY + 605, mX, mY))
                tX->uType = 5;
            result = 1;
        }
        else if (tX->bIsClick[46])
        {
            tX->bIsClick[46] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[996], tX->uX + 168, tX->uY + 605, mX, mY))
                tX->uType = 10;
            result = 1;
        }
        else
        {
            switch (mMYINFO[0].mUseAvatar.aTribe)
            {
            case 0:
                v80 = mMYINFO[0].mPresentZoneNumber;
                mMYINFO[0].mPresentZoneNumber = 1;
                break;
            case 1:
                v80 = mMYINFO[0].mPresentZoneNumber;
                mMYINFO[0].mPresentZoneNumber = 6;
                break;
            case 2:
                v80 = mMYINFO[0].mPresentZoneNumber;
                mMYINFO[0].mPresentZoneNumber = 11;
                break;
            case 3:
                v80 = mMYINFO[0].mPresentZoneNumber;
                mMYINFO[0].mPresentZoneNumber = 140;
                break;
            default:
                break;
            }
            for (tIndex = 0; ; ++tIndex)
            {
                if (tIndex >= mNPCUI->ReturnGuardMoveNum())
                {
                    mMYINFO[0].mPresentZoneNumber = v80;
                    return 0;
                }
                if (tX->bIsClick[tIndex + 11])
                    break;
            }
            tX->bIsClick[tIndex + 11] = 0;
            if (mX > tX->uX + 37 && mX < tX->uX + 217 && mY > tX->uY + 18 * tIndex + 21 && mY < tX->uY + 18 * tIndex + 33)
            {
                tZoneNumber = mNPCUI->ReturnGuardMoveZoneNumber(tIndex);
                if (tZoneNumber)
                {
                    v18 = mMYINFO[0].mUseAvatar.aLevel2 + mMYINFO[0].mUseAvatar.aLevel1;
                    if (v18 < mZONEMAININFO->ReturnMinZoneLevelInfo(tZoneNumber))
                        goto LABEL_212;
                    v19 = mMYINFO[0].mUseAvatar.aLevel2 + mMYINFO[0].mUseAvatar.aLevel1;
                    if (v19 > mZONEMAININFO->ReturnMaxZoneLevelInfo(tZoneNumber))
                        goto LABEL_212;
                    switch (tIndex)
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
                        if (mPLAY[0].mWorldInfo.mTribeSymbolBattle != 1)
                            goto LABEL_301;
                        goto LABEL_232;
                    case 4:
                        if (mPLAY[0].mWorldInfo.mZone194State != 1)
                            goto LABEL_232;
                        goto LABEL_301;
                    case 7:
                        if (mMYINFO[0].mUseAvatar.aZone125Time >= 1)
                            goto LABEL_301;
                        v57 = mFONTCOLOR[0].mSystemColor[0];
                        v21 = mMESSAGE->Return(484);
                        //BASICUI::Insert1(v21, v57);
                        mMYINFO[0].mPresentZoneNumber = v80;
                        return 1;
                    case 8:
                        if (!mNPCUI->CheckPossibleMoveZone175TypeZone())
                            goto LABEL_232;
                        if (mMYINFO[0].mUseAvatar.aZone175Time >= 1)
                            goto LABEL_301;
                        v58 = mFONTCOLOR[0].mSystemColor[0];
                        v22 = mMESSAGE->Return(819);
                        //BASICUI::Insert1(v22, v58);
                        mMYINFO[0].mPresentZoneNumber = v80;
                        return 1;
                    case 9:
                        if (!mNPCUI->CheckPossibleMoveTotalLevelBattleZone())
                            goto LABEL_232;
                        goto LABEL_301;
                    case 10:
                        if (mMYINFO[0].mUseAvatar.aLevel2 < 12)
                        {
                            v60 = mFONTCOLOR[0].mSystemColor[0];
                            v24 = mMESSAGE->Return(1221);
                            //BASICUI::Insert1(v24, v60);
                            mMYINFO[0].mPresentZoneNumber = v80;
                            return 1;
                        }
                        if (mMYINFO[0].mUseAvatar.aZone234Time >= 1)
                            goto LABEL_301;
                        v61 = mFONTCOLOR[0].mSystemColor[0];
                        v25 = mMESSAGE->Return(1222);
                        //BASICUI::Insert1(v25, v61);
                        mMYINFO[0].mPresentZoneNumber = v80;
                        return 1;
                    case 11:
                        if (!mPLAY[0].mWorldInfo.mZone267TypeState[mMYINFO[0].mUseAvatar.aRebirthNum + 3])
                            goto LABEL_301;
                        if (mMYINFO[0].mUseAvatar.aRebirthNum == 6 && !mPLAY[0].mWorldInfo.mZone241TypeState[12])
                        {
                            tZoneNumber = 311;
                            goto LABEL_301;
                        }
                        if (mMYINFO[0].mUseAvatar.aRebirthNum != 12 || mPLAY[0].mWorldInfo.mZone241TypeState[13])
                            goto LABEL_232;
                        tZoneNumber = 312;
                        goto LABEL_301;
                    case 12:
                        if (mPLAY[0].mConnectedUser[84] < 100)
                            goto LABEL_301;
                        v62 = mFONTCOLOR[0].mSystemColor[0];
                        v26 = mMESSAGE->Return(1554);
                        //BASICUI::Insert1(v26, v62);
                        mMYINFO[0].mPresentZoneNumber = v80;
                        return 1;
                    case 13:
                        if (mMYINFO[0].mUseAvatar.aZone050Time >= 1)
                            goto LABEL_301;
                        v63 = mFONTCOLOR[0].mSystemColor[0];
                        v27 = mMESSAGE->Return(1899);
                        //BASICUI::Insert1(v27, v63);
                        mMYINFO[0].mPresentZoneNumber = v80;
                        return 1;
                    case 15:
                        if (mMYINFO[0].mUseAvatar.aKillOtherTribe >= 30)
                        {
                            v65 = mMESSAGE->Return(1943);
                            v29 = mMESSAGE->Return(1757);
                            CBOXUI::Set(53, v29, v65);
                        }
                        else
                        {
                            v64 = mFONTCOLOR[0].mSystemColor[0];
                            v28 = mMESSAGE->Return(965);
                            //BASICUI::Insert1(v28, v64);
                        }
                        mMYINFO[0].mPresentZoneNumber = v80;
                        return 1;
                    case 16:
                        if (mMYINFO[0].mUseAvatar.aKillOtherTribe >= 10)
                        {
                            v67 = mMESSAGE->Return(2063);
                            v31 = mMESSAGE->Return(2062);
                            CBOXUI::Set(55, v31, v67);
                        }
                        else
                        {
                            v66 = mFONTCOLOR[0].mSystemColor[0];
                            v30 = mMESSAGE->Return(1414);
                            //BASICUI::Insert1(v30, v66);
                        }
                        mMYINFO[0].mPresentZoneNumber = v80;
                        return 1;
                    case 17:
                        if (mMYINFO[0].mUseAvatar.aLevel2 >= 12)
                            goto LABEL_301;
                        mMYINFO[0].mPresentZoneNumber = v80;
                        return 1;
                    case 18:
                        if (mMYINFO[0].mUseAvatar.aLevel2 < 12 || mMYINFO[0].mUseAvatar.aRebirthNum < 12)
                        {
                            mMYINFO[0].mPresentZoneNumber = v80;
                            return 1;
                        }
                        if (mMYINFO[0].mUseAvatar.aBywonjiTime < 1)
                            goto LABEL_269;
                        mMYINFO[0].mPresentZoneNumber = v80;
                        goto LABEL_301;
                    case 19:
                        if (mMYINFO[0].mUseAvatar.aLevel2 < 12)
                        {
                            mMYINFO[0].mPresentZoneNumber = v80;
                            return 1;
                        }
                        if (mMYINFO[0].mUseAvatar.aBywonjiTime < 1)
                        {
                        LABEL_269:
                            v68 = mFONTCOLOR[0].mSystemColor[0];
                            v32 = mMESSAGE->Return(2394);
                            //BASICUI::Insert1(v32, v68);
                            mMYINFO[0].mPresentZoneNumber = v80;
                            return 1;
                        }
                        mMYINFO[0].mPresentZoneNumber = v80;
                        goto LABEL_301;
                    case 20:
                        if (mMYINFO[0].mUseAvatar.aChallengeNum <= 0)
                            goto LABEL_232;
                        if (mMYINFO[0].mUseAvatar.aRebirthNum != 12 || mPLAY[0].mWorldInfo.mZone325[0])
                        {
                            if (mMYINFO[0].mUseAvatar.aRebirthNum != 12 || mPLAY[0].mWorldInfo.mZone325[1])
                            {
                                if (mMYINFO[0].mUseAvatar.aRebirthNum != 12 || mPLAY[0].mWorldInfo.mZone325[2])
                                {
                                    if (mMYINFO[0].mUseAvatar.aRebirthNum != 12 || mPLAY[0].mWorldInfo.mZone325[3])
                                    {
                                        if (mMYINFO[0].mUseAvatar.aRebirthNum != 12 || mPLAY[0].mWorldInfo.mZone325[4])
                                        {
                                            if (mMYINFO[0].mUseAvatar.aRebirthNum != 12 || mPLAY[0].mWorldInfo.mZone325[5])
                                            {
                                            LABEL_232:
                                                v59 = mFONTCOLOR[0].mSystemColor[0];
                                                v23 = mMESSAGE->Return(229);
                                                //BASICUI::Insert1(v23, v59);
                                                mMYINFO[0].mPresentZoneNumber = v80;
                                                return 1;
                                            }
                                            tZoneNumber = 330;
                                        }
                                        else
                                        {
                                            tZoneNumber = 329;
                                        }
                                    }
                                    else
                                    {
                                        tZoneNumber = 328;
                                    }
                                }
                                else
                                {
                                    tZoneNumber = 327;
                                }
                            }
                            else
                            {
                                tZoneNumber = 326;
                            }
                        }
                        else
                        {
                            tZoneNumber = 325;
                        }
                        goto LABEL_301;
                    case 23:
                        if (mMYINFO[0].mUseAvatar.aLevel2 < 1)
                        {
                            mMYINFO[0].mPresentZoneNumber = v80;
                            return 1;
                        }
                        if (mMYINFO[0].mUseAvatar.aMammothRoad < 1)
                        {
                            v69 = mFONTCOLOR[0].mSystemColor[0];
                            v33 = mMESSAGE->Return(2750);
                            //BASICUI::Insert1(v33, v69);
                            mMYINFO[0].mPresentZoneNumber = v80;
                            return 1;
                        }
                        mMYINFO[0].mPresentZoneNumber = v80;
                    LABEL_301:
                        if (v80 == tZoneNumber)
                            goto LABEL_302;
                        if (!mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO[0].mUseAvatar.aTribe, tZoneNumber, tCoord))
                            mZONEMOVEINFO->SetFirstCoord(tZoneNumber, tCoord);
                        if (!mMYINFO[0].mMoveZoneState)
                        {
                            mMYINFO[0].mMoveZoneState = 1;
                            mMYINFO[0].mMoveZoneSort = 9;
                            mMYINFO[0].mMoveZoneValue = 0;
                            mMYINFO[0].mNextZoneNumber = tZoneNumber;
                            memset(&mMYINFO[0].mAction, 0, sizeof(mMYINFO[0].mAction));
                            mMYINFO[0].mAction.aType = 0;
                            mMYINFO[0].mAction.aSort = 1;
                            mMYINFO[0].mAction.aFrame = 0.0;
                            mMYINFO[0].mAction.aLocation[0] = tCoord[0];
                            mMYINFO[0].mAction.aLocation[1] = tCoord[1];
                            mMYINFO[0].mAction.aLocation[2] = tCoord[2];
                            mMYINFO[0].mAction.aFront = (rand() % 360);
                            mMYINFO[0].mAction.aTargetFront = mMYINFO[0].mAction.aFront;
                            mTRANSFER->T_DEMAND_ZONE_SERVER_INFO_2(mMYINFO[0].mMoveZoneSort, tZoneNumber);
                        }
                        break;
                    default:
                        goto LABEL_301;
                    }
                    goto LABEL_307;
                }
                mMYINFO[0].mPresentZoneNumber = v80;
                result = 1;
            }
            else
            {
                mMYINFO[0].mPresentZoneNumber = v80;
                result = 1;
            }
        }
        return result;
    case 8:
        mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
        tX->uX -= 100;
        tX->uY += 100;
        if (tX->bIsClick[12])
        {
            tX->bIsClick[12] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[995], tX->uX + 86, tX->uY + 174, mX, mY))
            {
                if (tX->unkE > 0)
                    --tX->unkE;
                result = 1;
            }
            else
            {
                result = 1;
            }
        }
        else if (tX->bIsClick[13])
        {
            tX->bIsClick[13] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[996], tX->uX + 184, tX->uY + 174, mX, mY))
            {
                if (tX->unkE < 6)
                    ++tX->unkE;
                result = 1;
            }
            else
            {
                result = 1;
            }
        }
        else if (tX->bIsClick[14])
        {
            tX->bIsClick[14] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[995], tX->uX + 86, tX->uY + 196, mX, mY))
            {
                if (tX->unkF > 0)
                    --tX->unkF;
                result = 1;
            }
            else
            {
                result = 1;
            }
        }
        else if (tX->bIsClick[15])
        {
            tX->bIsClick[15] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[996], tX->uX + 184, tX->uY + 196, mX, mY))
            {
                if (tX->unkF < 2)
                    ++tX->unkF;
                result = 1;
            }
            else
            {
                result = 1;
            }
        }
        else if (tX->bIsClick[16])
        {
            tX->bIsClick[16] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[9], tX->uX + 146, tX->uY + 231, mX, mY))
            {
                if (mMYINFO[0].mUseAvatar.aHeadType == tX->unkE && mMYINFO[0].mUseAvatar.aFaceType == tX->unkF)
                {
                LABEL_351:
                    v71 = mFONTCOLOR[0].mSystemColor[0];
                    v35 = mMESSAGE->Return(1457);
                    //BASICUI::Insert1(v35, v71);
                    result = 1;
                }
                else if (mMYINFO[0].mMoveZoneState)
                {
                    result = 1;
                }
                else
                {
                    if (!mMYINFO[0].mCheckSendItemPacket)
                    {
                        mTRANSFER->T_USE_INVENTORY_ITEM_SEND(mMYINFO[0].mUseInventoryPage, mMYINFO[0].mUseInventoryIndex, 100 * (tX->unkF + 1) + 10 * (tX->unkE + 1));
                        mMYINFO[0].mCheckSendItemPacket = 1;
                        mMYINFO[0].mSendItemPacketPostTime = mApp[0].hPresentElapsedSeconds;
                        tX->uType = 1;
                    }
                    result = 1;
                }
            }
            else
            {
                result = 1;
            }
        }
        else
        {
            if (!tX->bIsClick[17])
                return 0;
            tX->bIsClick[17] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[12], tX->uX + 213, tX->uY + 231, mX, mY))
                tX->uType = 1;
            result = 1;
        }
        return result;
    case 9:
        mMYINFO->AdjustScreenCoord(299, 385, 59, &uX, &uY);
        tX->uX = tX->uX;
        tX->uY = tX->uY;
        if (tX->bIsClick[10])
        {
            tX->bIsClick[10] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[298], tX->uX + 235, tX->uY + 24, mX, mY))
                tX->uType = 1;
            return 1;
        }
        tIndex = 0;
        break;
    case 10:
        mMYINFO->AdjustScreenCoord(299, 385, 59, &uX, &uY);
        tX->uX = tX->uX;
        tX->uY = tX->uY;
        if (tX->bIsClick[10])
        {
            tX->bIsClick[10] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[298], tX->uX + 235, tX->uY + 24, mX, mY))
                tX->uType = 1;
            result = 1;
        }
        else if (tX->bIsClick[45])
        {
            tX->bIsClick[45] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[995], tX->uX + 71, tX->uY + 605, mX, mY))
                tX->uType = 7;
            result = 1;
        }
        else if (tX->bIsClick[46])
        {
            tX->bIsClick[46] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[996], tX->uX + 168, tX->uY + 605, mX, mY))
                tX->uType = 10;
            result = 1;
        }
        else
        {
            switch (mMYINFO[0].mUseAvatar.aTribe)
            {
            case 0:
                v80 = mMYINFO[0].mPresentZoneNumber;
                mMYINFO[0].mPresentZoneNumber = 1;
                break;
            case 1:
                v80 = mMYINFO[0].mPresentZoneNumber;
                mMYINFO[0].mPresentZoneNumber = 6;
                break;
            case 2:
                v80 = mMYINFO[0].mPresentZoneNumber;
                mMYINFO[0].mPresentZoneNumber = 11;
                break;
            case 3:
                v80 = mMYINFO[0].mPresentZoneNumber;
                mMYINFO[0].mPresentZoneNumber = 140;
                break;
            default:
                break;
            }
            for (tIndex = 0; ; ++tIndex)
            {
                if (tIndex >= mNPCUI->ReturnGuardMoveNum2())
                {
                    mMYINFO[0].mPresentZoneNumber = v80;
                    return 0;
                }
                if (tX->bIsClick[tIndex + 11])
                    break;
            }
            tX->bIsClick[tIndex + 11] = 0;
            if (mX > tX->uX + 37 && mX < tX->uX + 217 && mY > tX->uY + 18 * tIndex + 21 && mY < tX->uY + 18 * tIndex + 33)
            {
                tZoneNumber = mNPCUI->ReturnGuardMoveZoneNumber2(tIndex);
                if (tZoneNumber)
                {
                    v48 = mMYINFO[0].mUseAvatar.aLevel2 + mMYINFO[0].mUseAvatar.aLevel1;
                    if (v48 >= mZONEMAININFO->ReturnMinZoneLevelInfo(tZoneNumber) && (v49 = mMYINFO[0].mUseAvatar.aLevel2 + mMYINFO[0].mUseAvatar.aLevel1, v49 <= mZONEMAININFO->ReturnMaxZoneLevelInfo(tZoneNumber)))
                    {
                        switch (tIndex)
                        {
                        case 1:
                            if (mMYINFO[0].mUseAvatar.aLevel2 <= 0 || mMYINFO[0].mUseAvatar.aZone101Time >= 1)
                                goto LABEL_519;
                            goto LABEL_512;
                        case 2:
                            if (mMYINFO[0].mUseAvatar.aLevel2 <= 0 || mMYINFO[0].mUseAvatar.aZone101Time >= 1)
                                goto LABEL_519;
                            goto LABEL_512;
                        case 3:
                            if (mMYINFO[0].mUseAvatar.aLevel2 <= 0 || mMYINFO[0].mUseAvatar.aZone101Time >= 1)
                                goto LABEL_519;
                            goto LABEL_512;
                        case 4:
                            if (mMYINFO[0].mUseAvatar.aLevel2 > 0 && mMYINFO[0].mUseAvatar.aZone101Time < 1)
                                goto LABEL_512;
                            goto LABEL_519;
                        case 5:
                            if (mMYINFO[0].mUseAvatar.aLevel2 <= 0 || mMYINFO[0].mUseAvatar.aZone101Time >= 1)
                                goto LABEL_519;
                            goto LABEL_512;
                        case 6:
                            if (mMYINFO[0].mUseAvatar.aLevel2 > 0 && mMYINFO[0].mUseAvatar.aZone101Time < 1)
                                goto LABEL_512;
                            goto LABEL_519;
                        case 7:
                            if (mMYINFO[0].mUseAvatar.aLevel2 <= 0 || mMYINFO[0].mUseAvatar.aZone101Time >= 1)
                                goto LABEL_519;
                            goto LABEL_512;
                        case 8:
                            if (mMYINFO[0].mUseAvatar.aLevel2 > 0 && mMYINFO[0].mUseAvatar.aZone101Time < 1)
                                goto LABEL_512;
                            goto LABEL_519;
                        case 9:
                            if (mMYINFO[0].mUseAvatar.aLevel2 <= 0 || mMYINFO[0].mUseAvatar.aZone101Time >= 1)
                                goto LABEL_519;
                        LABEL_512:
                            v74 = mFONTCOLOR[0].mSystemColor[0];
                            v50 = mMESSAGE->Return(483);
                            //BASICUI::Insert1(v50, v74);
                            mMYINFO[0].mPresentZoneNumber = v80;
                            return 1;
                        case 10:
                        case 11:
                        case 12:
                        case 13:
                            if (mMYINFO[0].mLoginPremium == 2 || mMYINFO[0].mUseAvatar.aPremium >= 1 || mMYINFO[0].mLoginPremium == 3 || mMYINFO[0].mUseAvatar.aZone126Time >= 1)
                                goto LABEL_519;
                            v75 = mFONTCOLOR[0].mSystemColor[0];
                            v51 = mMESSAGE->Return(814);
                            //BASICUI::Insert1(v51, v75);
                            mMYINFO[0].mPresentZoneNumber = v80;
                            return 1;
                        default:
                        LABEL_519:
                            if (v80 == tZoneNumber)
                            {
                            LABEL_302:
                                v70 = mFONTCOLOR[0].mSystemColor[0];
                                v34 = mMESSAGE->Return(901);
                                //BASICUI::Insert1(v34, v70);
                                mMYINFO[0].mPresentZoneNumber = v80;
                                return 1;
                            }
                            if (!mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO[0].mUseAvatar.aTribe, tZoneNumber, tCoord))
                                mZONEMOVEINFO->SetFirstCoord(tZoneNumber, tCoord);
                            if (!mMYINFO[0].mMoveZoneState)
                            {
                                mMYINFO[0].mMoveZoneState = 1;
                                mMYINFO[0].mMoveZoneSort = 9;
                                mMYINFO[0].mMoveZoneValue = 0;
                                mMYINFO[0].mNextZoneNumber = tZoneNumber;
                                memset(&mMYINFO[0].mAction, 0, sizeof(mMYINFO[0].mAction));
                                mMYINFO[0].mAction.aType = 0;
                                mMYINFO[0].mAction.aSort = 1;
                                mMYINFO[0].mAction.aFrame = 0.0;
                                mMYINFO[0].mAction.aLocation[0] = tCoord[0];
                                mMYINFO[0].mAction.aLocation[1] = tCoord[1];
                                mMYINFO[0].mAction.aLocation[2] = tCoord[2];
                                mMYINFO[0].mAction.aFront = (rand() % 360);
                                mMYINFO[0].mAction.aTargetFront = mMYINFO[0].mAction.aFront;
                                mTRANSFER->T_DEMAND_ZONE_SERVER_INFO_2(mMYINFO[0].mMoveZoneSort, tZoneNumber);
                            }
                            break;
                        }
                    LABEL_307:
                        INVENTORY2::Off();
                        mMYINFO[0].mPresentZoneNumber = v80;
                        result = 1;
                    }
                    else
                    {
                    LABEL_212:
                        v56 = mFONTCOLOR[0].mSystemColor[0];
                        v20 = mMESSAGE->Return(227);
                        //BASICUI::Insert1(v20, v56);
                        mMYINFO[0].mPresentZoneNumber = v80;
                        result = 1;
                    }
                }
                else
                {
                    mMYINFO[0].mPresentZoneNumber = v80;
                    result = 1;
                }
            }
            else
            {
                mMYINFO[0].mPresentZoneNumber = v80;
                result = 1;
            }
        }
        return result;
    default:
        return 0;
    }
    while (tIndex < 14)
    {
        if (tX->teleport2[14 * mMYINFO[0].mUseAvatar.aTribe + 1 + tIndex] && tX->bIsClick[tIndex + 11])
        {
            tX->bIsClick[tIndex + 11] = 0;
            if (mX <= tX->uX + 37 || mX >= tX->uX + 217 || mY <= tX->uY + 18 * tIndex + 44 || mY >= tX->uY + 18 * tIndex + 56)
                return 1;
            if (mMYINFO[0].mPresentZoneNumber != tX->teleport2[14 * mMYINFO[0].mUseAvatar.aTribe + 1 + tIndex])
            {
                v36 = mMYINFO[0].mUseAvatar.aLevel2 + mMYINFO[0].mUseAvatar.aLevel1;
                if (v36 < mZONEMAININFO->ReturnMinZoneLevelInfo(tX->teleport2[14 * mMYINFO[0].mUseAvatar.aTribe + 1 + tIndex]))
                    goto LABEL_441;
                v37 = mMYINFO[0].mUseAvatar.aLevel2 + mMYINFO[0].mUseAvatar.aLevel1;
                if (v37 > mZONEMAININFO->ReturnMaxZoneLevelInfo(tX->teleport2[14 * mMYINFO[0].mUseAvatar.aTribe + 1 + tIndex]))
                    goto LABEL_441;
                INVENTORY2::Off();
                if (!mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO[0].mUseAvatar.aTribe, tX->teleport2[14 * mMYINFO[0].mUseAvatar.aTribe + 1 + tIndex], tCoord))
                    mZONEMOVEINFO->SetFirstCoord(tX->teleport2[14 * mMYINFO[0].mUseAvatar.aTribe + 1 + tIndex], tCoord);
                if (mMYINFO[0].mMoveZoneState)
                    return 1;
                if (!mMYINFO[0].mCheckSendItemPacket)
                {
                    mMYINFO[0].mMoveZoneState = 1;
                    mMYINFO[0].mMoveZoneSort = 9;
                    mMYINFO[0].mMoveZoneValue = 0;
                    mMYINFO[0].mNextZoneNumber = tX->teleport2[14 * mMYINFO[0].mUseAvatar.aTribe + 1 + tIndex];
                    memset(&mMYINFO[0].mAction, 0, sizeof(mMYINFO[0].mAction));
                    mMYINFO[0].mAction.aType = 0;
                    mMYINFO[0].mAction.aSort = 1;
                    mMYINFO[0].mAction.aFrame = 0.0;
                    mMYINFO[0].mAction.aLocation[0] = tCoord[0];
                    mMYINFO[0].mAction.aLocation[1] = tCoord[1];
                    mMYINFO[0].mAction.aLocation[2] = tCoord[2];
                    mMYINFO[0].mAction.aFront = (rand() % 360);
                    mMYINFO[0].mAction.aTargetFront = mMYINFO[0].mAction.aFront;
                    mTRANSFER->T_DEMAND_ZONE_SERVER_INFO_2(mMYINFO[0].mMoveZoneSort, tX->teleport2[14 * mMYINFO[0].mUseAvatar.aTribe + 1 + tIndex]);
                }
                return 1;
            }
        LABEL_438:
            v72 = mFONTCOLOR[0].mSystemColor[0];
            v38 = mMESSAGE->Return(901);
            //BASICUI::Insert1(v38, v72);
            return 1;
        }
        ++tIndex;
    }
    if (mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe) == -1)
        return 0;
    for (tIndex = 14; ; ++tIndex)
    {
        if (tIndex >= 28)
            return 0;
        if (tX->teleport1[14 * mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe) + 38 + tIndex] && tX->bIsClick[tIndex + 11])
            break;
    }
    tX->bIsClick[tIndex + 11] = 0;
    if (mX <= tX->uX + 37 || mX >= tX->uX + 217 || mY <= tX->uY + 18 * tIndex + 44 || mY >= tX->uY + 18 * tIndex + 56)
        return 1;
    if (mMYINFO[0].mPresentZoneNumber == tX->teleport1[14 * mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe) + 39 + tIndex])
        goto LABEL_438;
    v39 = mMYINFO[0].mUseAvatar.aLevel2 + mMYINFO[0].mUseAvatar.aLevel1;
    v40 = mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe);
    if (v39 >= mZONEMAININFO->ReturnMinZoneLevelInfo(tX->teleport1[14 * v40 + 38 + tIndex]) && (v41 = mMYINFO[0].mUseAvatar.aLevel2 + mMYINFO[0].mUseAvatar.aLevel1, v42 = mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe), v41 <= mZONEMAININFO->ReturnMaxZoneLevelInfo(*(&tX->uEquipOffset[12].mY + 13 * v42 + tIndex))))
    {
        INVENTORY2::Off();
        v44 = mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe);
        if (!mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO[0].mUseAvatar.aTribe, tX->teleport1[14 * v44 + 38 + tIndex], tCoord))
        {
            v45 = mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe);
            mZONEMOVEINFO->SetFirstCoord(tX->teleport1[14 * v45 + 38 + tIndex], tCoord);
        }
        if (mMYINFO[0].mMoveZoneState)
        {
            result = 1;
        }
        else
        {
            if (!mMYINFO[0].mCheckSendItemPacket)
            {
                mMYINFO[0].mMoveZoneState = 1;
                mMYINFO[0].mMoveZoneSort = 9;
                mMYINFO[0].mMoveZoneValue = 0;
                v46 = mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe);
                mMYINFO[0].mNextZoneNumber = tX->teleport1[14 * v46 + 38 + tIndex];
                memset(&mMYINFO[0].mAction, 0, sizeof(mMYINFO[0].mAction));
                mMYINFO[0].mAction.aType = 0;
                mMYINFO[0].mAction.aSort = 1;
                mMYINFO[0].mAction.aFrame = 0.0;
                mMYINFO[0].mAction.aLocation[0] = tCoord[0];
                mMYINFO[0].mAction.aLocation[1] = tCoord[1];
                mMYINFO[0].mAction.aLocation[2] = tCoord[2];
                mMYINFO[0].mAction.aFront = (rand() % 360);
                mMYINFO[0].mAction.aTargetFront = mMYINFO[0].mAction.aFront;
                v47 = mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe);
                mTRANSFER->T_DEMAND_ZONE_SERVER_INFO_2(mMYINFO[0].mMoveZoneSort, tX->teleport1[14 * v47 + 38 + tIndex]);
            }
            result = 1;
        }
    }
    else
    {
    LABEL_441:
        v73 = mFONTCOLOR[0].mSystemColor[0];
        v43 = mMESSAGE->Return(900);
        //BASICUI::Insert1(v43, v73);
        result = 1;
    }
    return result;
}

void __thiscall INVENTORY2::Draw(, int mX, int mY)
{
    int v3; // esi
    unsigned __int16 v4; // ax
    int v5; // esi
    unsigned __int16 v6; // ax
    int v7; // esi
    unsigned __int16 v8; // ax
    int v9; // esi
    int v10; // esi
    int v11; // esi
    unsigned __int16 v12; // ax
    int v13; // esi
    unsigned __int16 v14; // ax
    int v15; // esi
    unsigned __int16 v16; // ax
    int v17; // esi
    unsigned __int16 v18; // ax
    unsigned __int16 v19; // ax
    int v20; // esi
    unsigned __int16 v21; // ax
    int v22; // esi
    unsigned __int16 v23; // ax
    int v24; // esi
    unsigned __int16 v25; // ax
    unsigned __int16 v26; // ax
    int v27; // esi
    unsigned __int16 v28; // ax
    char* v29; // eax
    int v30; // esi
    unsigned __int16 v31; // ax
    int v32; // eax
    int v33; // eax
    char* v34; // eax
    int v35; // esi
    unsigned __int16 v36; // ax
    int v37; // esi
    unsigned __int16 v38; // ax
    const char* v39; // eax
    int v40; // esi
    unsigned __int16 v41; // ax
    char* v42; // eax
    int v43; // esi
    unsigned __int16 v44; // ax
    char* v45; // eax
    int v46; // esi
    unsigned __int16 v47; // ax
    char* v48; // eax
    int v49; // esi
    unsigned __int16 v50; // ax
    int v51; // esi
    unsigned __int16 v52; // ax
    char* v53; // eax
    int v54; // esi
    unsigned __int16 v55; // ax
    char* v56; // eax
    int v57; // esi
    unsigned __int16 v58; // ax
    int v59; // eax
    int v60; // eax
    char* v61; // eax
    int v62; // esi
    unsigned __int16 v63; // ax
    int v64; // esi
    unsigned __int16 v65; // ax
    char* v66; // eax
    int v67; // esi
    unsigned __int16 v68; // ax
    int v69; // [esp-8h] [ebp-478h]
    int v70; // [esp-8h] [ebp-478h]
    int v71; // [esp-8h] [ebp-478h]
    int v72; // [esp-8h] [ebp-478h]
    int v73; // [esp-8h] [ebp-478h]
    int v74; // [esp-8h] [ebp-478h]
    int v75; // [esp-8h] [ebp-478h]
    int v76; // [esp-8h] [ebp-478h]
    int v77; // [esp-8h] [ebp-478h]
    int v78; // [esp-8h] [ebp-478h]
    int v79; // [esp-8h] [ebp-478h]
    int v80; // [esp-8h] [ebp-478h]
    int v81; // [esp-8h] [ebp-478h]
    int v82; // [esp-8h] [ebp-478h]
    int v83; // [esp-8h] [ebp-478h]
    int v84; // [esp-8h] [ebp-478h]
    int v85; // [esp-8h] [ebp-478h]
    int v86; // [esp-8h] [ebp-478h]
    int v87; // [esp-8h] [ebp-478h]
    int v88; // [esp-8h] [ebp-478h]
    int v89; // [esp-8h] [ebp-478h]
    int v90; // [esp-8h] [ebp-478h]
    int v91; // [esp-8h] [ebp-478h]
    int v92; // [esp-8h] [ebp-478h]
    int v93; // [esp-8h] [ebp-478h]
    int v94; // [esp-4h] [ebp-474h]
    int v95; // [esp-4h] [ebp-474h]
    int v96; // [esp-4h] [ebp-474h]
    int v97; // [esp-4h] [ebp-474h]
    int v98; // [esp-4h] [ebp-474h]
    int v99; // [esp-4h] [ebp-474h]
    char* v100; // [esp-4h] [ebp-474h]
    int v101; // [esp-4h] [ebp-474h]
    int v102; // [esp-4h] [ebp-474h]
    int v103; // [esp+18h] [ebp-458h]
    int v104; // [esp+1Ch] [ebp-454h]
    int v105; // [esp+20h] [ebp-450h]
    int v106; // [esp+3Ch] [ebp-434h]
    int v107; // [esp+44h] [ebp-42Ch]
    int v108; // [esp+4Ch] [ebp-424h]
    int v109; // [esp+50h] [ebp-420h]
    int v111; // [esp+58h] [ebp-418h]
    int v112; // [esp+5Ch] [ebp-414h]
    ITEM_INFO* a2; // [esp+60h] [ebp-410h]
    ITEM_INFO* a2a; // [esp+60h] [ebp-410h]
    ITEM_INFO* a2b; // [esp+60h] [ebp-410h]
    ITEM_INFO* a2c; // [esp+60h] [ebp-410h]
    ITEM_INFO* a2d; // [esp+60h] [ebp-410h]
    int v118; // [esp+64h] [ebp-40Ch]
    int v119; // [esp+64h] [ebp-40Ch]
    SKILL_INFO* v120; // [esp+68h] [ebp-408h]
    SKILL_INFO* v121; // [esp+68h] [ebp-408h]
    int tColorNumber; // [esp+6Ch] [ebp-404h] BYREF
    char tString[1004]; // [esp+70h] [ebp-400h] BYREF
    int v124; // [esp+460h] [ebp-10h]
    int tIndex; // [esp+464h] [ebp-Ch]
    int v126; // [esp+468h] [ebp-8h]
    int v127; // [esp+46Ch] [ebp-4h]

    if (!mActive)
        return;
    mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
    if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[299], uX, uY, mX, mY))
        POINTER::Set(0);
    GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[299], uX, uY);
    if (strcmp(mMYINFO[0].mUseAvatar.aGuildName, aEmptyChar))
    {
        if (mMYINFO[0].mUseAvatar.aGuildMarkEffect)
        {
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[2593], uX + 30, uY + 412);
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[2594], uX + 50, uY + 412);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[2592], uX + 30, uY + 412);
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[2595], uX + 50, uY + 412);
        }
    }
    v109 = uSubType;
    switch (v109)
    {
    case 1:
        GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[2412], uX + 135, uY + 169);
        for (tIndex = 0; tIndex < 9; ++tIndex)
        {
            if (mMYINFO[0].mUseAvatar.aEquip[tIndex][0] >= 1)
            {
                a2 = mITEM->Search(mMYINFO[0].mUseAvatar.aEquip[tIndex][0]);
                if (a2)
                {
                    v127 = a2->iDataNumber2D - 1;
                    GIMAGE2D::Display(&mGDATA[0].mUI_ITEM[v127], uEquipOffset[tIndex].uX, uEquipOffset[tIndex].uY);
                }
            }
        }
        break;
    case 2:
        GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[2413], uX + 173, uY + 169);
        GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[2409], uX + 28, uY + 56);
        for (tIndex = 9; tIndex < 13; ++tIndex)
        {
            if (mMYINFO[0].mUseAvatar.aEquip[tIndex][0] >= 1)
            {
                a2a = mITEM->Search(mMYINFO[0].mUseAvatar.aEquip[tIndex][0]);
                if (a2a)
                {
                    v127 = a2a->iDataNumber2D - 1;
                    GIMAGE2D::Display(&mGDATA[0].mUI_ITEM[v127], uEquipOffset[tIndex].uX, uEquipOffset[tIndex].uY);
                }
            }
        }
        break;
    case 3:
        GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[2414], uX + 211, uY + 169);
        GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[2410], uX + 28, uY + 56);
        GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[2411], uX + 70, uY + 38);
        for (tIndex = 0; tIndex < 8; ++tIndex)
        {
            if (mMYINFO[0].mUseAvatar.aTrade[tIndex][0] >= 1)
            {
                a2b = mITEM->Search(mMYINFO[0].mUseAvatar.aTrade[tIndex][0]);
                if (a2b)
                {
                    v127 = a2b->iDataNumber2D - 1;
                    v108 = a2b->iSort;
                    if (v108 == 2 || v108 == 7 || v108 == 11)
                        GIMAGE2D::Display(&mGDATA[0].mUI_ITEM[v127], uX + 54 * (tIndex % 4) + 44, uY + 55 * (tIndex / 4) + 73);
                    else
                        GIMAGE2D::Display(&mGDATA[0].mUI_ITEM[v127], uX + 54 * (tIndex % 4) + 31, uY + 55 * (tIndex / 4) + 60);
                    switch (a2b->iSort)
                    {
                    case 2:
                        if (mMYINFO[0].mUseAvatar.aTrade[tIndex][1] > 0)
                        {
                            sprintf(tString, "%d", mMYINFO[0].mUseAvatar.aTrade[tIndex][1]);
                            mUTIL->DrawFont2D(tString, uX + 54 * (tIndex % 4) + 58, uY + 55 * (tIndex / 4) + 87, 1);
                        }
                        break;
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
                        if (!INVENTORY2::CheckPossibleEquipItem(a2b, -1))
                            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[304], uX + 54 * (tIndex % 4) + 31, uY + 55 * (tIndex / 4) + 60);
                        break;
                    default:
                        continue;
                    }
                }
            }
        }
        mUTIL->ChangeMoneyToString(mMYINFO[0].mUseAvatar.aTradeMoney, tString, &tColorNumber);
        v94 = tColorNumber;
        v69 = uY + 44;
        v3 = uX + 236;
        v4 = mUTIL->ReturnStringLength(tString);
        mUTIL->DrawFont2D(tString, v3 - v4, v69, v94);
        mUTIL->ChangeMoneyToString(mMYINFO[0].mUseAvatar.aBigTradeMoney, tString, &tColorNumber);
        v95 = tColorNumber;
        v70 = uY + 44;
        v5 = uX + 115;
        v6 = mUTIL->ReturnStringLength(tString);
        mUTIL->DrawFont2D(tString, v5 - v6, v70, v95);
        if (bIsClick[0])
        {
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[301], uX + 123, uY + 37, mX, mY))
                GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[301], uX + 123, uY + 37);
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[3473], uX + 67, uY + 37, mX, mY))
                GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[3474], uX + 67, uY + 37);
        }
        else
        {
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[300], uX + 123, uY + 37, mX, mY))
                GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[300], uX + 123, uY + 37);
            if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[3473], uX + 67, uY + 37, mX, mY))
                GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[3473], uX + 67, uY + 37);
        }
        break;
    }
    if (unkI)
    {
        if (uSubType == 1)
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[3741], uX + 30, uY + 151);
        GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[3742], uX - 286, uY);
        for (tIndex = 0; tIndex < 10; ++tIndex)
        {
            if (mMYINFO[0].mUseAvatar.aPetBag[10 * unkJ + tIndex] >= 1)
            {
                a2c = mITEM->Search(mMYINFO[0].mUseAvatar.aPetBag[10 * unkJ + tIndex]);
                if (a2c)
                {
                    v127 = a2c->iDataNumber2D - 1;
                    GIMAGE2D::Display(&mGDATA[0].mUI_ITEM[v127], uX + 55 * (tIndex % 5) - 267, uY + 55 * (tIndex / 5) + 41);
                }
            }
        }
        if (bIsClick[3])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[298], uX - 278, uY + 6);
        v111 = 1;
        if (mMYINFO[0].mUseAvatar.aPetBagDate)
            v111 = 2;
        sprintf(tString, "%d / %d", unkJ + 1, v111);
        v71 = uY + 171;
        v7 = uX - 131;
        v8 = mUTIL->ReturnStringLength(tString);
        mUTIL->DrawFont2D(tString, v7 - v8 / 2, v71, 3);
        if (bIsClick[4])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[995], uX - 189, uY + 167);
        if (bIsClick[5])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[996], uX - 91, uY + 167);
    }
    v107 = uIndex;
    if (v107)
    {
        if (v107 == 1)
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[2403], uX + 80, uY + 173);
    }
    else
    {
        GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[2402], uX + 30, uY + 173);
    }
    for (tIndex = 0; tIndex < 64; ++tIndex)
    {
        if (mMYINFO[0].mUseAvatar.aInventory[uIndex][tIndex][0] >= 1)
        {
            a2d = mITEM->Search(mMYINFO[0].mUseAvatar.aInventory[uIndex][tIndex][0]);
            if (a2d)
            {
                v127 = a2d->iDataNumber2D - 1;
                GIMAGE2D::Display(&mGDATA[0].mUI_ITEM[v127], uX + 26 * mMYINFO[0].mUseAvatar.aInventory[uIndex][tIndex][1] + 34, uY + 26 * mMYINFO[0].mUseAvatar.aInventory[uIndex][tIndex][2] + 193);
                switch (a2d->iSort)
                {
                case 2:
                    if (mMYINFO[0].mUseAvatar.aInventory[uIndex][tIndex][3] > 0)
                    {
                        sprintf(tString, "%d", mMYINFO[0].mUseAvatar.aInventory[uIndex][tIndex][3]);
                        mUTIL->DrawFont2D(tString, uX + 26 * mMYINFO[0].mUseAvatar.aInventory[uIndex][tIndex][1] + 48, uY + 26 * mMYINFO[0].mUseAvatar.aInventory[uIndex][tIndex][2] + 207, 1);
                    }
                    break;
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
                    if (!INVENTORY2::CheckPossibleEquipItem(a2d, -1))
                        GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[304], uX + 26 * mMYINFO[0].mUseAvatar.aInventory[uIndex][tIndex][1] + 34, uY + 26 * mMYINFO[0].mUseAvatar.aInventory[uIndex][tIndex][2] + 193);
                    break;
                case 7:
                case 11:
                    if (!INVENTORY2::CheckPossibleEquipItem(a2d, -1))
                        GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[347], uX + 26 * mMYINFO[0].mUseAvatar.aInventory[uIndex][tIndex][1] + 34, uY + 26 * mMYINFO[0].mUseAvatar.aInventory[uIndex][tIndex][2] + 193);
                    break;
                default:
                    break;
                }
                v106 = a2d->iIndex;
                if (a2d->iIndex > 2148)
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
                if (!INVENTORY2::CheckPossibleEquipItem(a2d, -1))
                    GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[304], uX + 26 * mMYINFO[0].mUseAvatar.aInventory[uIndex][tIndex][1] + 34, uY + 26 * mMYINFO[0].mUseAvatar.aInventory[uIndex][tIndex][2] + 193);
            }
        }
    }
    mUTIL->ChangeMoneyToString(mMYINFO[0].mUseAvatar.aMoney, tString, &tColorNumber);
    v96 = tColorNumber;
    v72 = uY + 415;
    v9 = uX + 236;
    v10 = v9 - mUTIL->ReturnStringLength(tString);
    mUTIL->DrawFont2D(tString, v10, v72, v96);
    mUTIL->ChangeMoneyToString(mMYINFO[0].mUseAvatar.aBigMoney, tString, &tColorNumber);
    v97 = tColorNumber;
    v73 = uY + 415;
    v11 = uX + 115;
    v12 = mUTIL->ReturnStringLength(tString);
    mUTIL->DrawFont2D(tString, v11 - v12, v73, v97);
    if (bIsClick[1])
    {
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[301], uX + 123, uY + 410, mX, mY))
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[301], uX + 123, uY + 410);
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[3474], uX + 65, uY + 410, mX, mY))
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[3474], uX + 65, uY + 410);
    }
    else
    {
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[300], uX + 123, uY + 410, mX, mY))
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[300], uX + 123, uY + 410);
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[3473], uX + 65, uY + 410, mX, mY))
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[3473], uX + 65, uY + 410);
    }
    if (bIsClick[2])
        GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[298], uX + 229, uY + 6);
    switch (uType)
    {
    case 2:
        mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
        uX -= 100;
        uY += 100;
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[749], uX, uY, mX, mY))
            POINTER::Set(0);
        GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[749], uX, uY);
        switch (unkA)
        {
        case 0:
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[318], uX + 13, uY + 18);
            break;
        case 1:
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[319], uX + 111, uY + 18);
            sprintf(tString, "%d / %d", 1, 2);
            v74 = uY + 377;
            v13 = uX + 167;
            v14 = mUTIL->ReturnStringLength(tString);
            mUTIL->DrawFont2D(tString, v13 - v14 / 2, v74, 3);
            break;
        case 2:
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[320], uX + 209, uY + 18);
            break;
        case 3:
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[319], uX + 111, uY + 18);
            sprintf(tString, "%d / %d", 2, 2);
            v75 = uY + 377;
            v15 = uX + 167;
            v16 = mUTIL->ReturnStringLength(tString);
            mUTIL->DrawFont2D(tString, v15 - v16 / 2, v75, 3);
            break;
        default:
            break;
        }
        for (tIndex = 10 * unkA; tIndex < 10 * unkA + 10; ++tIndex)
        {
            if (mMYINFO[0].mUseAvatar.aSkill[tIndex][0] >= 1)
            {
                v120 = SKILL::Search(mMYINFO[0].mUseAvatar.aSkill[tIndex][0]);
                if (v120)
                {
                    if (tIndex == unkB)
                        v127 = v120->sDataNumber2D + 2;
                    else
                        v127 = v120->sDataNumber2D + 1;
                    GIMAGE2D::Display(&mGDATA[0].mUI_ICON[v127], uX + 28, uY + 30 * (tIndex - 10 * unkA) + 58);
                    strcpy(tString, v120->sName);
                    v76 = uY + 30 * (tIndex - 10 * unkA) + 63;
                    v17 = uX + 181;
                    if (tIndex == unkB)
                    {
                        v19 = mUTIL->ReturnStringLength(tString);
                        mUTIL->DrawFont2D(tString, v17 - v19 / 2, v76, 3);
                    }
                    else
                    {
                        v18 = mUTIL->ReturnStringLength(tString);
                        mUTIL->DrawFont2D(tString, v17 - v18 / 2, v76, 1);
                    }
                }
            }
        }
        if (bIsClick[10])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[298], uX + 311, uY + 6);
        if (bIsClick[11])
        {
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[751], uX + 268, uY + 377);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[2628], uX + 268, uY + 377, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[750], uX + 268, uY + 377);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[2628], uX + 268, uY + 377);
        }
        if (bIsClick[20])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[995], uX + 109, uY + 373);
        if (bIsClick[21])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[996], uX + 207, uY + 373);
        break;
    case 3:
        mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
        uX -= 100;
        uY += 100;
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[749], uX, uY, mX, mY))
            POINTER::Set(0);
        GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[749], uX, uY);
        switch (unkA)
        {
        case 0:
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[318], uX + 13, uY + 18);
            break;
        case 1:
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[319], uX + 111, uY + 18);
            sprintf(tString, "%d / %d", 1, 2);
            v77 = uY + 377;
            v20 = uX + 167;
            v21 = mUTIL->ReturnStringLength(tString);
            mUTIL->DrawFont2D(tString, v20 - v21 / 2, v77, 3);
            break;
        case 2:
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[320], uX + 209, uY + 18);
            break;
        case 3:
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[319], uX + 111, uY + 18);
            sprintf(tString, "%d / %d", 2, 2);
            v78 = uY + 377;
            v22 = uX + 167;
            v23 = mUTIL->ReturnStringLength(tString);
            mUTIL->DrawFont2D(tString, v22 - v23 / 2, v78, 3);
            break;
        default:
            break;
        }
        for (tIndex = 10 * unkA; tIndex < 10 * unkA + 10; ++tIndex)
        {
            if (mMYINFO[0].mUseAvatar.aSkill[tIndex][0] >= 1)
            {
                v121 = SKILL::Search(mMYINFO[0].mUseAvatar.aSkill[tIndex][0]);
                if (v121)
                {
                    if (tIndex == unkB)
                        v127 = v121->sDataNumber2D + 2;
                    else
                        v127 = v121->sDataNumber2D + 1;
                    GIMAGE2D::Display(&mGDATA[0].mUI_ICON[v127], uX + 28, uY + 30 * (tIndex - 10 * unkA) + 58);
                    strcpy(tString, v121->sName);
                    v79 = uY + 30 * (tIndex - 10 * unkA) + 63;
                    v24 = uX + 181;
                    if (tIndex == unkB)
                    {
                        v26 = mUTIL->ReturnStringLength(tString);
                        mUTIL->DrawFont2D(tString, v24 - v26 / 2, v79, 3);
                    }
                    else
                    {
                        v25 = mUTIL->ReturnStringLength(tString);
                        mUTIL->DrawFont2D(tString, v24 - v25 / 2, v79, 1);
                    }
                }
            }
        }
        if (bIsClick[10])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[298], uX + 311, uY + 6);
        if (bIsClick[11])
        {
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[2626], uX + 268, uY + 377);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[2629], uX + 268, uY + 377, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[2625], uX + 268, uY + 377);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[2629], uX + 268, uY + 377);
        }
        if (bIsClick[20])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[995], uX + 109, uY + 373);
        if (bIsClick[21])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[996], uX + 207, uY + 373);
        break;
    case 4:
        mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
        uX -= 100;
        uY += 100;
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[2624], uX, uY, mX, mY))
            POINTER::Set(0);
        GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[2624], uX, uY);
        switch (unkC)
        {
        case 1:
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[1657], uX + 80, uY + 106);
            break;
        case 2:
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[1657], uX + 188, uY + 106);
            break;
        case 3:
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[1657], uX + 80, uY + 128);
            break;
        case 4:
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[1657], uX + 188, uY + 128);
            break;
        default:
            break;
        }
        if (bIsClick[10])
        {
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[836], uX + 134, uY + 177);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[835], uX + 134, uY + 177, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[835], uX + 134, uY + 177);
        }
        if (bIsClick[11])
        {
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[838], uX + 191, uY + 177);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[837], uX + 191, uY + 177, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[837], uX + 191, uY + 177);
        }
        break;
    case 5:
        mMYINFO->AdjustScreenCoord(299, 385, 59, &uX, &uY);
        uX = uX;
        uY = uY;
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[1190], uX, uY, mX, mY))
            POINTER::Set(0);
        GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[1190], uX, uY);
        if (bIsClick[10])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[298], uX + 235, uY + 24);
        if (bIsClick[45])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[995], uX + 71, uY + 605);
        if (bIsClick[46])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[996], uX + 168, uY + 605);
        sprintf(tString, "%d / %d", 1, 3);
        v80 = uY + 608;
        v27 = uX + 128;
        v28 = mUTIL->ReturnStringLength(tString);
        mUTIL->DrawFont2D(tString, v27 - v28 / 2, v80, 3);
        for (tIndex = 0; tIndex < 13; ++tIndex)
        {
            if (teleport1[13 * mMYINFO[0].mUseAvatar.aTribe + tIndex])
            {
                if (bIsClick[tIndex + 11])
                {
                    tColorNumber = 2;
                }
                else if (mX <= uX + 37 || mX >= uX + 217 || mY <= uY + 18 * tIndex + 44 || mY >= uY + 18 * tIndex + 56)
                {
                    tColorNumber = 1;
                }
                else
                {
                    tColorNumber = 3;
                }
                v29 = ZONENAME::Return(teleport1[13 * mMYINFO[0].mUseAvatar.aTribe + tIndex]);
                strcpy(tString, v29);
                v98 = tColorNumber;
                v81 = uY + 18 * tIndex + 44;
                v30 = uX + 127;
                v31 = mUTIL->ReturnStringLength(tString);
                mUTIL->DrawFont2D(tString, v30 - v31 / 2, v81, v98);
            }
        }
        if (mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe) != -1)
        {
            for (tIndex = 13; tIndex < 17; ++tIndex)
            {
                v32 = mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe);
                if (equipPart[13 * v32 + tIndex])
                {
                    if (bIsClick[tIndex + 11])
                    {
                        tColorNumber = 2;
                    }
                    else if (mX <= uX + 37 || mX >= uX + 217 || mY <= uY + 18 * tIndex + 44 || mY >= uY + 18 * tIndex + 56)
                    {
                        tColorNumber = 1;
                    }
                    else
                    {
                        tColorNumber = 3;
                    }
                    v33 = mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe);
                    v34 = ZONENAME::Return(equipPart[13 * v33 + tIndex]);
                    strcpy(tString, v34);
                    v99 = tColorNumber;
                    v82 = uY + 18 * tIndex + 44;
                    v35 = uX + 127;
                    v36 = mUTIL->ReturnStringLength(tString);
                    mUTIL->DrawFont2D(tString, v35 - v36 / 2, v82, v99);
                }
            }
        }
        break;
    case 6:
        mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
        uX -= 100;
        uY += 100;
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[1192], uX, uY, mX, mY))
            POINTER::Set(0);
        GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[1192], uX, uY);
        if (mMYINFO[0].mUseAvatar.aPreviousTribe)
        {
            if (mMYINFO[0].mUseAvatar.aPreviousTribe == 1)
            {
                v104 = unkD;
                if (v104)
                {
                    if (v104 == 1)
                    {
                        v124 = unkF + 1261;
                        v112 = unkE + 1266;
                    }
                }
                else
                {
                    v124 = unkF + 1240;
                    v112 = unkE + 1248;
                }
            }
            else if (mMYINFO[0].mUseAvatar.aPreviousTribe == 2)
            {
                v103 = unkD;
                if (v103)
                {
                    if (v103 == 1)
                    {
                        v124 = unkF + 1307;
                        v112 = unkE + 1315;
                    }
                }
                else
                {
                    v124 = unkF + 1286;
                    v112 = unkE + 1299;
                }
            }
        }
        else
        {
            v105 = unkD;
            if (v105)
            {
                if (v105 == 1)
                {
                    v124 = unkF + 1215;
                    v112 = unkE + 1220;
                }
            }
            else
            {
                v124 = unkF + 1194;
                v112 = unkE + 1202;
            }
        }
        GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[v124], uX + 95, uY + 37);
        GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[v112], uX + 95, uY + 37);
        if (bIsClick[10])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[995], uX + 86, uY + 152);
        if (bIsClick[11])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[996], uX + 184, uY + 152);
        if (bIsClick[12])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[995], uX + 86, uY + 174);
        if (bIsClick[13])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[996], uX + 184, uY + 174);
        if (bIsClick[14])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[995], uX + 86, uY + 196);
        if (bIsClick[15])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[996], uX + 184, uY + 196);
        if (bIsClick[16])
        {
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[10], uX + 146, uY + 231);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[9], uX + 146, uY + 231, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[9], uX + 146, uY + 231);
        }
        if (bIsClick[17])
        {
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[13], uX + 213, uY + 231);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[12], uX + 213, uY + 231, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[12], uX + 213, uY + 231);
        }
        if (unkD)
            v42 = mMESSAGE->Return(27);
        else
            v42 = mMESSAGE->Return(26);
        strcpy(tString, v42);
        v85 = uY + 155;
        v43 = uX + 144;
        v44 = mUTIL->ReturnStringLength(tString);
        mUTIL->DrawFont2D(tString, v43 - v44 / 2, v85, 1);
        v45 = mMESSAGE->Return(28);
        sprintf(tString, "%c %s", unkE + 65, v45);
        v86 = uY + 177;
        v46 = uX + 144;
        v47 = mUTIL->ReturnStringLength(tString);
        mUTIL->DrawFont2D(tString, v46 - v47 / 2, v86, 1);
        v48 = mMESSAGE->Return(28);
        sprintf(tString, "%c %s", unkF + 65, v48);
        v87 = uY + 199;
        v49 = uX + 144;
        v50 = mUTIL->ReturnStringLength(tString);
        mUTIL->DrawFont2D(tString, v49 - v50 / 2, v87, 1);
        break;
    case 7:
        mMYINFO->AdjustScreenCoord(299, 385, 59, &uX, &uY);
        uX = uX;
        uY = uY;
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[1190], uX, uY, mX, mY))
            POINTER::Set(0);
        GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[1190], uX, uY);
        if (bIsClick[10])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[298], uX + 235, uY + 24);
        if (bIsClick[45])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[995], uX + 71, uY + 605);
        if (bIsClick[46])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[996], uX + 168, uY + 605);
        sprintf(tString, "%d / %d", 2, 3);
        v83 = uY + 608;
        v37 = uX + 128;
        v38 = mUTIL->ReturnStringLength(tString);
        mUTIL->DrawFont2D(tString, v37 - v38 / 2, v83, 3);
        switch (mMYINFO[0].mUseAvatar.aTribe)
        {
        case 0:
            v126 = mMYINFO[0].mPresentZoneNumber;
            mMYINFO[0].mPresentZoneNumber = 1;
            break;
        case 1:
            v126 = mMYINFO[0].mPresentZoneNumber;
            mMYINFO[0].mPresentZoneNumber = 6;
            break;
        case 2:
            v126 = mMYINFO[0].mPresentZoneNumber;
            mMYINFO[0].mPresentZoneNumber = 11;
            break;
        case 3:
            v126 = mMYINFO[0].mPresentZoneNumber;
            mMYINFO[0].mPresentZoneNumber = 140;
            break;
        default:
            break;
        }
        for (tIndex = 0; tIndex < mNPCUI->ReturnGuardMoveNum(); ++tIndex)
        {
            if (mNPCUI->ReturnGuardMoveZoneNumber(tIndex))
            {
                if (bIsClick[tIndex + 11])
                    v118 = 2;
                else
                    v118 = mX <= uX + 37 || mX >= uX + 217 || mY <= uY + 18 * tIndex + 21 || mY >= uY + 18 * tIndex + 33 ? 1 : 3;
                v39 = mNPCUI->ReturnGuardMoveContent(tIndex);
                strcpy(tString, v39);
                v84 = uY + 18 * tIndex + 21;
                v40 = uX + 127;
                v41 = mUTIL->ReturnStringLength(tString);
                mUTIL->DrawFont2D(tString, v40 - v41 / 2, v84, v118);
                if (mNPCUI->ReturnGuardMoveZoneNumber(tIndex) == 84 && GetTickCount() - mNPCUI[0].unkB00 > 3000)
                {
                    mNPCUI[0].unkB00 = GetTickCount();
                    mTRANSFER->T_GET_ZONE_CONNECT_USER_SEND(84);
                }
            }
        }
        mMYINFO[0].mPresentZoneNumber = v126;
        break;
    case 8:
        mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
        uX -= 100;
        uY += 100;
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[1192], uX, uY, mX, mY))
            POINTER::Set(0);
        GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[3414], uX, uY);
        if (mMYINFO[0].mUseAvatar.aPreviousTribe)
        {
            if (mMYINFO[0].mUseAvatar.aPreviousTribe == 1)
            {
                if (mMYINFO[0].mUseAvatar.aGender)
                {
                    if (mMYINFO[0].mUseAvatar.aGender == 1)
                    {
                        v124 = unkF + 1261;
                        v112 = unkE + 1266;
                    }
                }
                else
                {
                    v124 = unkF + 1240;
                    v112 = unkE + 1248;
                }
            }
            else if (mMYINFO[0].mUseAvatar.aPreviousTribe == 2)
            {
                if (mMYINFO[0].mUseAvatar.aGender)
                {
                    if (mMYINFO[0].mUseAvatar.aGender == 1)
                    {
                        v124 = unkF + 1307;
                        v112 = unkE + 1315;
                    }
                }
                else
                {
                    v124 = unkF + 1286;
                    v112 = unkE + 1299;
                }
            }
        }
        else if (mMYINFO[0].mUseAvatar.aGender)
        {
            if (mMYINFO[0].mUseAvatar.aGender == 1)
            {
                v124 = unkF + 1215;
                v112 = unkE + 1220;
            }
        }
        else
        {
            v124 = unkF + 1194;
            v112 = unkE + 1202;
        }
        GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[v124], uX + 95, uY + 37);
        GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[v112], uX + 95, uY + 37);
        if (bIsClick[10])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[995], uX + 86, uY + 152);
        if (bIsClick[11])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[996], uX + 184, uY + 152);
        if (bIsClick[12])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[995], uX + 86, uY + 174);
        if (bIsClick[13])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[996], uX + 184, uY + 174);
        if (bIsClick[14])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[995], uX + 86, uY + 196);
        if (bIsClick[15])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[996], uX + 184, uY + 196);
        if (bIsClick[16])
        {
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[10], uX + 146, uY + 231);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[9], uX + 146, uY + 231, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[9], uX + 146, uY + 231);
        }
        if (bIsClick[17])
        {
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[13], uX + 213, uY + 231);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[12], uX + 213, uY + 231, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[12], uX + 213, uY + 231);
        }
        v100 = mMESSAGE->Return(28);
        sprintf(tString, "%c %s", unkE + 65, v100);
        v88 = uY + 177;
        v51 = uX + 144;
        v52 = mUTIL->ReturnStringLength(tString);
        mUTIL->DrawFont2D(tString, v51 - v52 / 2, v88, 1);
        v53 = mMESSAGE->Return(28);
        sprintf(tString, "%c %s", unkF + 65, v53);
        v89 = uY + 199;
        v54 = uX + 144;
        v55 = mUTIL->ReturnStringLength(tString);
        mUTIL->DrawFont2D(tString, v54 - v55 / 2, v89, 1);
        break;
    case 9:
        mMYINFO->AdjustScreenCoord(299, 385, 59, &uX, &uY);
        uX = uX;
        uY = uY;
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[1190], uX, uY, mX, mY))
            POINTER::Set(0);
        GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[1190], uX, uY);
        if (bIsClick[10])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[298], uX + 235, uY + 24);
        for (tIndex = 0; tIndex < 14; ++tIndex)
        {
            if (teleport2[14 * mMYINFO[0].mUseAvatar.aTribe + 1 + tIndex])
            {
                if (bIsClick[tIndex + 11])
                {
                    tColorNumber = 2;
                }
                else if (mX <= uX + 37 || mX >= uX + 217 || mY <= uY + 18 * tIndex + 44 || mY >= uY + 18 * tIndex + 56)
                {
                    tColorNumber = 1;
                }
                else
                {
                    tColorNumber = 3;
                }
                v56 = ZONENAME::Return(teleport2[14 * mMYINFO[0].mUseAvatar.aTribe + 1 + tIndex]);
                strcpy(tString, v56);
                v101 = tColorNumber;
                v90 = uY + 18 * tIndex + 44;
                v57 = uX + 127;
                v58 = mUTIL->ReturnStringLength(tString);
                mUTIL->DrawFont2D(tString, v57 - v58 / 2, v90, v101);
            }
        }
        if (mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe) != -1)
        {
            for (tIndex = 14; tIndex < 28; ++tIndex)
            {
                v59 = mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe);
                if (teleport1[14 * v59 + 38 + tIndex])
                {
                    if (bIsClick[tIndex + 11])
                    {
                        tColorNumber = 2;
                    }
                    else if (mX <= uX + 37 || mX >= uX + 217 || mY <= uY + 18 * tIndex + 44 || mY >= uY + 18 * tIndex + 56)
                    {
                        tColorNumber = 1;
                    }
                    else
                    {
                        tColorNumber = 3;
                    }
                    v60 = mPLAY->ReturnAllianceTribe(mMYINFO[0].mUseAvatar.aTribe);
                    v61 = ZONENAME::Return(teleport1[14 * v60 + 38 + tIndex]);
                    strcpy(tString, v61);
                    v102 = tColorNumber;
                    v91 = uY + 18 * tIndex + 44;
                    v62 = uX + 127;
                    v63 = mUTIL->ReturnStringLength(tString);
                    mUTIL->DrawFont2D(tString, v62 - v63 / 2, v91, v102);
                }
            }
        }
        break;
    case 10:
        mMYINFO->AdjustScreenCoord(299, 385, 59, &uX, &uY);
        uX = uX;
        uY = uY;
        if (GIMAGE2D::CheckIn(&mGDATA[0].mUI_MAIN[1190], uX, uY, mX, mY))
            POINTER::Set(0);
        GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[1190], uX, uY);
        if (bIsClick[10])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[298], uX + 235, uY + 24);
        if (bIsClick[45])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[995], uX + 71, uY + 605);
        if (bIsClick[46])
            GIMAGE2D::Display(&mGDATA[0].mUI_MAIN[996], uX + 168, uY + 605);
        sprintf(tString, "%d / %d", 3, 3);
        v92 = uY + 608;
        v64 = uX + 128;
        v65 = mUTIL->ReturnStringLength(tString);
        mUTIL->DrawFont2D(tString, v64 - v65 / 2, v92, 3);
        switch (mMYINFO[0].mUseAvatar.aTribe)
        {
        case 0:
            v126 = mMYINFO[0].mPresentZoneNumber;
            mMYINFO[0].mPresentZoneNumber = 1;
            break;
        case 1:
            v126 = mMYINFO[0].mPresentZoneNumber;
            mMYINFO[0].mPresentZoneNumber = 6;
            break;
        case 2:
            v126 = mMYINFO[0].mPresentZoneNumber;
            mMYINFO[0].mPresentZoneNumber = 11;
            break;
        case 3:
            v126 = mMYINFO[0].mPresentZoneNumber;
            mMYINFO[0].mPresentZoneNumber = 140;
            break;
        default:
            break;
        }
        for (tIndex = 0; tIndex < mNPCUI->ReturnGuardMoveNum2(); ++tIndex)
        {
            if (mNPCUI->ReturnGuardMoveZoneNumber2(tIndex))
            {
                if (bIsClick[tIndex + 11])
                    v119 = 2;
                else
                    v119 = mX <= uX + 37 || mX >= uX + 217 || mY <= uY + 18 * tIndex + 21 || mY >= uY + 18 * tIndex + 33 ? 1 : 3;
                v66 = mNPCUI->ReturnGuardMoveContent2(tIndex);
                strcpy(tString, v66);
                v93 = uY + 18 * tIndex + 21;
                v67 = uX + 127;
                v68 = mUTIL->ReturnStringLength(tString);
                mUTIL->DrawFont2D(tString, v67 - v68 / 2, v93, v119);
                if (mNPCUI->ReturnGuardMoveZoneNumber2(tIndex) == 84 && GetTickCount() - mNPCUI[0].unkB00 > 3000)
                {
                    mNPCUI[0].unkB00 = GetTickCount();
                    mTRANSFER->T_GET_ZONE_CONNECT_USER_SEND(84);
                }
            }
        }
        mMYINFO[0].mPresentZoneNumber = v126;
        break;
    default:
        return;
    }
}

BOOL INVENTORY2::CheckPossibleEquipItem(ITEM_INFO* a2, int tEquipIndex)
{
    if (a2->iEquipInfo[0] != 1 && a2->iEquipInfo[0] - 2 != mMYINFO[0].mUseAvatar.aPreviousTribe)
        return 0;
    if (tEquipIndex >= 0 && tEquipIndex <= 12 && a2->iEquipInfo[1] != equipPart[tEquipIndex])
        return 0;
    if (a2->iMartialLevelLimit + a2->iLevelLimit > mMYINFO[0].mUseAvatar.aLevel2 + mMYINFO[0].mUseAvatar.aLevel1)
        return 0;
    if ((a2->iIndex == 13553 || a2->iIndex == 33553 || a2->iIndex == 53553) && mMYINFO[0].mUseAvatar.aRebirthNum < 6)
        return 0;
    if ((a2->iIndex == 13554 || a2->iIndex == 33554 || a2->iIndex == 53554) && mMYINFO[0].mUseAvatar.aRebirthNum < 12)
        return 0;
    if ((a2->iIndex >= 87206 && a2->iIndex <= 87213 || a2->iIndex >= 87228 && a2->iIndex <= 87235 || a2->iIndex >= 87250 && a2->iIndex <= 87257) && mMYINFO[0].mUseAvatar.aRebirthNum < 12)
        return 0;
    if ((a2->iIndex == 216 || a2->iIndex == 217 || a2->iIndex == 218) && mMYINFO[0].mUseAvatar.aRebirthNum < 7)
        return 0;
    if ((a2->iIndex == 86754 || a2->iIndex == 86756 || a2->iIndex == 86758) && mMYINFO[0].mUseAvatar.aRebirthNum < 6)
        return 0;
    if ((a2->iIndex == 86755 || a2->iIndex == 86757 || a2->iIndex == 86759) && mMYINFO[0].mUseAvatar.aRebirthNum < 12)
        return 0;
    if (a2->iCheckSetItem == 3 && mMYINFO[0].mUseAvatar.aRebirthNum < 12)
        return 0;
    if ((a2->iIndex == 2303 || a2->iIndex == 2304 || a2->iIndex == 2305) && mMYINFO[0].mUseAvatar.aRebirthNum < 7)
        return 0;
    if ((mUTIL->ReturnItemSort2(a2) == 1 || mUTIL->ReturnItemSort2(a2) == 4) && mMYINFO[0].mUseAvatar.aRebirthNum < 12)
        return 0;
    if (mUTIL->ReturnItemSort2(a2) == 2 && mMYINFO[0].mUseAvatar.aRebirthNum < 12)
        return 0;
    return mUTIL->ReturnItemSort2(a2) != 5 && mUTIL->ReturnItemSort2(a2) != 6 || mMYINFO[0].mUseAvatar.aRebirthNum >= 12;
}
*/