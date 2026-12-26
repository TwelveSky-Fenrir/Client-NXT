#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#include "function.h"

#pragma region NPC030
//#ifdef USE_EXCHANGE_ITEM_V2
int mExchangeTribe = -1;
int mExchangeType = -1;
int mExchangeClickTribe = 0;
//#endif
void NPCUI::Init_030( void )
{
    int i;

    nWorkIdx = 30;
    for ( i = 0; i < 100; ++i )
        bIsClick[i] = 0;
    unkD76 = 0;
    mINVENUI->Set();
}

void NPCUI::LButtonDown_030( int mX, int mY )
{
    int v6;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    if ( unkD76 == 0 )
        uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1661]);
    else if (unkD76 == 1)
        uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4152]);

    if (mINVENUI->LBUTTONDOWN(mX, mY))
        return;

    v6 = GetExchangeIndex1(mX, mY);
    if (v6 == -1)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[0] = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[835], uX + 172, uY + 414, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[1] = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[474], uX + 56, uY + 10, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[2] = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[475], uX + 154, uY + 10, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[3] = 1;
        }
    }
    else if (v6)
    {
        if (v6 == 1)
        {
            GSOUND::PlayClick();
            mCHOICEUI->Set(9, nPage[1] + 100, nIndex[1], uInv[1][0], uInv[1][1], uInv[1][2], uInv[1][3], uInv[1][4], uInv[1][5], 0, 0, 0);
        }
    }
    else
    {
        GSOUND::PlayClick();
        mCHOICEUI->Set(8, nPage[0], nIndex[0], uInv[0][0], uInv[0][1], uInv[0][2], uInv[0][3], uInv[0][4], uInv[0][5], 0, 0, 0);
    }
    #ifdef USE_EXCHANGE_ITEM_V2
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[41], uX + 105, uY + 270, mX, mY))
    {
        mExchangeClickTribe = 1;
    }
    #endif
}

void NPCUI::LButtonUp_030( int mX, int mY )
{
    ITEM_INFO *a1a, *v18;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    if (unkD76 == 0)
        uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1661]);
    else if (unkD76 == 1)
        uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4152]);

    if (mINVENUI->LBUTTONUP(mX, mY))
        return;

    if (bIsClick[0])
    {
        bIsClick[0] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY))
            OffForClickNPC();
        return;
    }
    if (bIsClick[1])
    {
        bIsClick[1] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[835], uX + 172, uY + 414, mX, mY))
            return;
        if (unkD76)
        {
            if (unkD76 != 1)
                return;
            if (nPage[0] == -1 || nPage[1] == -1)
            {
                mBASICUI->Insert1(221);
                return;
            }
            a1a = mITEM->Search(uInv[0][0]);
            v18 = mITEM->Search(uInv[1][0]);
            if (a1a && v18)
            {
                if (mUTIL->ReturnItemSort2(a1a) != 2 || a1a->iEquipInfo[1] == 12)
                {
                    mBASICUI->Insert1(714);
                }
                else if (v18->iIndex == 984 || v18->iIndex == 2394)
                {
                    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
                    {
                        mCBOXUI->Set(91, 2696, aEmptyChar);
                    }
                }
                else
                {
                    mBASICUI->Insert1(2507);
                }
            }
        }
        else
        {
            if (nPage[0] == -1)
            {
                mBASICUI->Insert1(221);
                return;
            }
            a1a = mITEM->Search(uInv[0][0]);
            if (a1a)
            {
                if (mMYINFO->mUseAvatar.aMoney >= GetExchangeMoney(a1a, mExchangeTribe))
                {
                    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
                    {
                        mTRANSFER->T_EXCHANGE_ITEM_SEND(unkD76, nPage[0], nIndex[0], nPage[1], nIndex[1], mExchangeTribe);
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    }
                }
                else
                {
                    mBASICUI->Insert1(214);
                }
            }
        }
    }
    else if (bIsClick[2])
    {
        bIsClick[2] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 56, uY + 10, mX, mY))
        {
            if (--unkD76 < 0)
                unkD76 = 0;
            if (nPage[0] != -1)
            {
                mMYINFO->mUseAvatar.aInventory[nPage[0]][nIndex[0]][0] = uInv[0][0];
                mMYINFO->mUseAvatar.aInventory[nPage[0]][nIndex[0]][1] = uInv[0][1];
                mMYINFO->mUseAvatar.aInventory[nPage[0]][nIndex[0]][2] = uInv[0][2];
                mMYINFO->mUseAvatar.aInventory[nPage[0]][nIndex[0]][3] += uInv[0][3];
                mMYINFO->mUseAvatar.aInventory[nPage[0]][nIndex[0]][4] = uInv[0][4];
                mMYINFO->mUseAvatar.aInventory[nPage[0]][nIndex[0]][5] = uInv[0][5];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[0]][nIndex[0]][0] = uInv[0][6];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[0]][nIndex[0]][1] = uInv[0][7];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[0]][nIndex[0]][2] = uInv[0][8];
                nPage[0] = -1;
            }
            if (nPage[1] != -1)
            {
                mMYINFO->mUseAvatar.aInventory[nPage[1]][nIndex[1]][0] = uInv[1][0];
                mMYINFO->mUseAvatar.aInventory[nPage[1]][nIndex[1]][1] = uInv[1][1];
                mMYINFO->mUseAvatar.aInventory[nPage[1]][nIndex[1]][2] = uInv[1][2];
                mMYINFO->mUseAvatar.aInventory[nPage[1]][nIndex[1]][3] += uInv[1][3];
                mMYINFO->mUseAvatar.aInventory[nPage[1]][nIndex[1]][4] = uInv[1][4];
                mMYINFO->mUseAvatar.aInventory[nPage[1]][nIndex[1]][5] = uInv[1][5];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[1]][nIndex[1]][0] = uInv[1][6];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[1]][nIndex[1]][1] = uInv[1][7];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[1]][nIndex[1]][2] = uInv[1][8];
                nPage[1] = -1;
            }
        }
    }
    else if (bIsClick[3])
    {
        bIsClick[3] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 154, uY + 10, mX, mY))
        {
            if (++unkD76 > 1)
                unkD76 = 1;
            if (nPage[0] != -1)
            {
                mMYINFO->mUseAvatar.aInventory[nPage[0]][nIndex[0]][0] = uInv[0][0];
                mMYINFO->mUseAvatar.aInventory[nPage[0]][nIndex[0]][1] = uInv[0][1];
                mMYINFO->mUseAvatar.aInventory[nPage[0]][nIndex[0]][2] = uInv[0][2];
                mMYINFO->mUseAvatar.aInventory[nPage[0]][nIndex[0]][3] += uInv[0][3];
                mMYINFO->mUseAvatar.aInventory[nPage[0]][nIndex[0]][4] = uInv[0][4];
                mMYINFO->mUseAvatar.aInventory[nPage[0]][nIndex[0]][5] = uInv[0][5];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[0]][nIndex[0]][0] = uInv[0][6];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[0]][nIndex[0]][1] = uInv[0][7];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[0]][nIndex[0]][2] = uInv[0][8];
                nPage[0] = -1;
            }
            if (nPage[1] != -1)
            {
                mMYINFO->mUseAvatar.aInventory[nPage[1]][nIndex[1]][0] = uInv[1][0];
                mMYINFO->mUseAvatar.aInventory[nPage[1]][nIndex[1]][1] = uInv[1][1];
                mMYINFO->mUseAvatar.aInventory[nPage[1]][nIndex[1]][2] = uInv[1][2];
                mMYINFO->mUseAvatar.aInventory[nPage[1]][nIndex[1]][3] += uInv[1][3];
                mMYINFO->mUseAvatar.aInventory[nPage[1]][nIndex[1]][4] = uInv[1][4];
                mMYINFO->mUseAvatar.aInventory[nPage[1]][nIndex[1]][5] = uInv[1][5];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[1]][nIndex[1]][0] = uInv[1][6];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[1]][nIndex[1]][1] = uInv[1][7];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[1]][nIndex[1]][2] = uInv[1][8];
                nPage[1] = -1;
            }
        }
    }
    #ifdef USE_EXCHANGE_ITEM_V2
    if (mExchangeClickTribe == 1)
    {
        mExchangeClickTribe = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[41], uX + 105, uY + 270, mX, mY))
        {
            mExchangeClickTribe = 2;
        }
    }
    #endif
}

void NPCUI::Draw_030( int mX, int mY )
{
    ITEM_INFO *v10;
    char tString[1000];
    char tMoneyString[128];
    int tMoneyColor;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    if ( unkD76 )
    {
        if ( unkD76 == 1 )
        {
            uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4152]);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[4152], uX, uY);
            if ( nPage[0] != -1 )
            {
                v10 = mITEM->Search(uInv[0][0]);
                if ( v10 )
                {
                    if ( v10->iSort == 7 || v10->iSort == 11 )
                        Img2::Display(v10->iDataNumber2D - 1, uX + 167, uY + 225);
                    else
                        Img2::Display(v10->iDataNumber2D - 1, uX + 154, uY + 212);
                }
            }
            if ( nPage[1] != -1 )
            {
                v10 = mITEM->Search(uInv[1][0]);
                if ( v10 )
                {
                    Img2::Display(v10->iDataNumber2D - 1, uX + 22, uY + 212);
                }
            }
        }
    }
    else
    {
        uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1661]);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1661], uX, uY);
        if ( nPage[0] != -1 )
        {
            v10 = mITEM->Search(uInv[0][0]);
            if ( v10 )
            {
                if ( v10->iSort == 7 || v10->iSort == 11 )
                    Img2::Display(v10->iDataNumber2D - 1, uX + 101, uY + 307);
                else
                    Img2::Display(v10->iDataNumber2D - 1, uX + 88, uY + 294);
                mUTIL->ChangeMoneyToString( GetExchangeMoney(v10, mExchangeTribe), tMoneyString, &tMoneyColor );
                sprintf(tString, "%s : %s %s", mMESSAGE->Return(215), tMoneyString, mMESSAGE->Return(216) );
                /*if (v10->iType == 3)
                {
                    switch ( v10->iLevel )
                    {
                        case 45:
                            v54 = mMESSAGE->Return(216);
                            v4 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 1,000,000 %s", v4, v54);
                            break;
                        case 55:
                            v55 = mMESSAGE->Return(216);
                            v5 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 1,200,000 %s", v5, v55);
                            break;
                        case 65:
                            v56 = mMESSAGE->Return(216);
                            v6 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 1,400,000 %s", v6, v56);
                            break;
                        case 75:
                            v57 = mMESSAGE->Return(216);
                            v7 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 1,600,000 %s", v7, v57);
                            break;
                        case 85:
                            v58 = mMESSAGE->Return(216);
                            v8 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 1,800,000 %s", v8, v58);
                            break;
                        case 95:
                            v59 = mMESSAGE->Return(216);
                            v9 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 2,000,000 %s", v9, v59);
                            break;
                        case 105:
                            v60 = mMESSAGE->Return(216);
                            v10 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 2,200,000 %s", v10, v60);
                            break;
                        case 114:
                            v61 = mMESSAGE->Return(216);
                            v11 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 2,400,000 %s", v11, v61);
                            break;
                        case 117:
                            v62 = mMESSAGE->Return(216);
                            v12 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 2,600,000 %s", v12, v62);
                            break;
                        case 120:
                            v63 = mMESSAGE->Return(216);
                            v13 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 2,800,000 %s", v13, v63);
                            break;
                        case 123:
                            v64 = mMESSAGE->Return(216);
                            v14 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 3,000,000 %s", v14, v64);
                            break;
                        case 126:
                            v65 = mMESSAGE->Return(216);
                            v15 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 3,200,000 %s", v15, v65);
                            break;
                        case 129:
                            v66 = mMESSAGE->Return(216);
                            v16 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 3,400,000 %s", v16, v66);
                            break;
                        case 132:
                            v67 = mMESSAGE->Return(216);
                            v17 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 3,600,000 %s", v17, v67);
                            break;
                        case 135:
                            v68 = mMESSAGE->Return(216);
                            v18 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 3,800,000 %s", v18, v68);
                            break;
                        case 138:
                            goto LABEL_35;
                        case 141:
                            v69 = mMESSAGE->Return(216);
                            v19 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 4,200,000 %s", v19, v69);
                            break;
                        case 144:
                            goto LABEL_36;
                        case 145:
                            switch ( v106->iMartialLevel )
                            {
                                case 0:
                                    v70 = mMESSAGE->Return(216);
                                    v20 = mMESSAGE->Return(215);
                                    sprintf(tString, "%s : 4,600,000 %s", v20, v70);
                                    break;
                                case 1:
                                    goto LABEL_37;
                                case 2:
                                    v71 = mMESSAGE->Return(216);
                                    v21 = mMESSAGE->Return(215);
                                    sprintf(tString, "%s : 5,000,000 %s", v21, v71);
                                    break;
                                case 3:
                                    goto LABEL_38;
                                case 4:
                                    v72 = mMESSAGE->Return(216);
                                    v22 = mMESSAGE->Return(215);
                                    sprintf(tString, "%s : 5,400,000 %s", v22, v72);
                                    break;
                                case 5:
                                    goto LABEL_39;
                                case 6:
                                    v73 = mMESSAGE->Return(216);
                                    v23 = mMESSAGE->Return(215);
                                    sprintf(tString, "%s : 5,800,000 %s", v23, v73);
                                    break;
                                case 7:
                                    goto LABEL_40;
                                case 8:
                                    v74 = mMESSAGE->Return(216);
                                    v24 = mMESSAGE->Return(215);
                                    sprintf(tString, "%s : 6,200,000 %s", v24, v74);
                                    break;
                                case 9:
                                    goto LABEL_41;
                                case 10:
                                    v75 = mMESSAGE->Return(216);
                                    v25 = mMESSAGE->Return(215);
                                    sprintf(tString, "%s : 6,600,000 %s", v25, v75);
                                    break;
                                case 11:
                                    goto LABEL_42;
                                case 12:
                                    v76 = mMESSAGE->Return(216);
                                    v26 = mMESSAGE->Return(215);
                                    sprintf(tString, "%s : 7,000,000 %s", v26, v76);
                                    break;
                                default:
                                    goto LABEL_62;
                            }
                            break;
                        default:
                            break;
                    }
                }
                else
                {
                    switch ( v106->iLevel )
                    {
                        case 100:
LABEL_35:
                            v77 = mMESSAGE->Return(216);
                            v27 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 4,000,000 %s", v27, v77);
                            break;
                        case 110:
LABEL_36:
                            v78 = mMESSAGE->Return(216);
                            v28 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 4,400,000 %s", v28, v78);
                            break;
                        case 113:
LABEL_37:
                            v79 = mMESSAGE->Return(216);
                            v29 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 4,800,000 %s", v29, v79);
                            break;
                        case 115:
LABEL_38:
                            v80 = mMESSAGE->Return(216);
                            v30 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 5,200,000 %s", v30, v80);
                            break;
                        case 118:
LABEL_39:
                            v81 = mMESSAGE->Return(216);
                            v31 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 5,600,000 %s", v31, v81);
                            break;
                        case 121:
LABEL_40:
                            v82 = mMESSAGE->Return(216);
                            v32 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 6,000,000 %s", v32, v82);
                            break;
                        case 124:
LABEL_41:
                            v83 = mMESSAGE->Return(216);
                            v33 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 6,400,000 %s", v33, v83);
                            break;
                        case 127:
LABEL_42:
                            v84 = mMESSAGE->Return(216);
                            v34 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 6,800,000 %s", v34, v84);
                            break;
                        case 130:
                            v85 = mMESSAGE->Return(216);
                            v35 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 7,200,000 %s", v35, v85);
                            break;
                        case 133:
                            v86 = mMESSAGE->Return(216);
                            v36 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 7,600,000 %s", v36, v86);
                            break;
                        case 136:
                            v87 = mMESSAGE->Return(216);
                            v37 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 8,000,000 %s", v37, v87);
                            break;
                        case 139:
                            v88 = mMESSAGE->Return(216);
                            v38 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 8,400,000 %s", v38, v88);
                            break;
                        case 142:
                            v89 = mMESSAGE->Return(216);
                            v39 = mMESSAGE->Return(215);
                            sprintf(tString, "%s : 8,800,000 %s", v39, v89);
                            break;
                        case 145:
                            switch ( v106->iMartialLevel )
                            {
                                case 0:
                                    v90 = mMESSAGE->Return(216);
                                    v40 = mMESSAGE->Return(215);
                                    sprintf(tString, "%s : 9,200,000 %s", v40, v90);
                                    break;
                                case 1:
                                    v91 = mMESSAGE->Return(216);
                                    v41 = mMESSAGE->Return(215);
                                    sprintf(tString, "%s : 9,600,000 %s", v41, v91);
                                    break;
                                case 2:
                                    v92 = mMESSAGE->Return(216);
                                    v42 = mMESSAGE->Return(215);
                                    sprintf(tString, "%s : 10,000,000 %s", v42, v92);
                                    break;
                                case 3:
                                    v93 = mMESSAGE->Return(216);
                                    v43 = mMESSAGE->Return(215);
                                    sprintf(tString, "%s : 10,400,000 %s", v43, v93);
                                    break;
                                case 4:
                                    v94 = mMESSAGE->Return(216);
                                    v44 = mMESSAGE->Return(215);
                                    sprintf(tString, "%s : 10,800,000 %s", v44, v94);
                                    break;
                                case 5:
                                    v95 = mMESSAGE->Return(216);
                                    v45 = mMESSAGE->Return(215);
                                    sprintf(tString, "%s : 11,200,000 %s", v45, v95);
                                    break;
                                case 6:
                                    v96 = mMESSAGE->Return(216);
                                    v46 = mMESSAGE->Return(215);
                                    sprintf(tString, "%s : 11,600,000 %s", v46, v96);
                                    break;
                                case 7:
                                    v97 = mMESSAGE->Return(216);
                                    v47 = mMESSAGE->Return(215);
                                    sprintf(tString, "%s : 12,000,000 %s", v47, v97);
                                    break;
                                case 8:
                                    v98 = mMESSAGE->Return(216);
                                    v48 = mMESSAGE->Return(215);
                                    sprintf(tString, "%s : 12,400,000 %s", v48, v98);
                                    break;
                                case 9:
                                    v99 = mMESSAGE->Return(216);
                                    v49 = mMESSAGE->Return(215);
                                    sprintf(tString, "%s : 12,800,000 %s", v49, v99);
                                    break;
                                case 10:
                                    v100 = mMESSAGE->Return(216);
                                    v50 = mMESSAGE->Return(215);
                                    sprintf(tString, "%s : 13,200,000 %s", v50, v100);
                                    break;
                                case 11:
                                    v101 = mMESSAGE->Return(216);
                                    v51 = mMESSAGE->Return(215);
                                    sprintf(tString, "%s : 13,600,000 %s", v51, v101);
                                    break;
                                case 12:
                                    v102 = mMESSAGE->Return(216);
                                    v52 = mMESSAGE->Return(215);
                                    sprintf(tString, "%s : 14,000,000 %s", v52, v102);
                                    break;
                                default:
                                    goto LABEL_62;
                            }
                            break;
                        default:
                            break;
                    }
                }*/
                mUTIL->DrawFont2D(tString, uX + 15, uY + 415, 21);

                #ifdef USE_EXCHANGE_ITEM_V2
                int tFrom = v10->iEquipInfo[0] - 2;
                if ( tFrom >= 0 && tFrom <= 2 )
                {
                    if ( mExchangeTribe == -1 )
                    {
                        if (ReturnExchangeSet(v10->iIndex, tFrom, 0))
                        {
                            if (tFrom == 0) {
                                mExchangeTribe = 1;
                                mExchangeType = 0;
                            }
                            else if (tFrom == 1) {
                                mExchangeTribe = 2;
                                mExchangeType = 1;
                            }
                            else if (tFrom == 2) {
                                mExchangeTribe = 0;
                                mExchangeType = 2;
                            }
                        }
                    }
                    if ( mExchangeType != -1 )
                    {
                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[41], uX + 105, uY + 270);
                        if ( mExchangeClickTribe == 2 )
                        {
                            mExchangeClickTribe = 0;
                            if ( mExchangeType == 0 ) {
                                mExchangeTribe--;
                                if ( mExchangeTribe <= 0 ) {
                                    mExchangeTribe = 2;
                                }
                            }
                            else if ( mExchangeType == 1 ) {
                                mExchangeTribe--;
                                if( mExchangeTribe == 1 ) {
                                    mExchangeTribe = 0;
                                }
                                if ( mExchangeTribe < 0 ) {
                                    mExchangeTribe = 2;
                                }
                            }
                            else if ( mExchangeType == 2 ) {
                                mExchangeTribe--;
                                if ( mExchangeTribe < 0 ) {
                                    mExchangeTribe = 1;
                                }
                            }
                        }
                        sprintf( tString, "To : %s", mMESSAGE->Return(23 + mExchangeTribe) );
                        mUTIL->DrawFont2D(tString, uX + 85, uY + 235, 21);
                        ITEM_INFO* vv = mITEM->Search(ReturnExchangeSet(v10->iIndex, tFrom, mExchangeTribe));
                        if (vv)
                        {
                            sprintf(tString, "To : %s", vv->iName);
                            mUTIL->DrawFont2D(tString, uX + 85, uY + 255, 21);
                        }
                    }
                }
                #endif
            }
        }
        else
        {
            mExchangeClickTribe = 0;
            mExchangeTribe = -1;
            mExchangeType = -1;
        }
    }
    if ( bIsClick[0] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
    if ( bIsClick[1] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[836], uX + 172, uY + 414);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[835], uX + 172, uY + 414, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[835], uX + 172, uY + 414);
    }
    if ( bIsClick[2] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 56, uY + 10);
    if ( bIsClick[3] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 154, uY + 10);
}

void NPCUI::DrawForRollover_030( int mX, int mY )
{
    int v4;

    if (mINVENUI->DrawForRollover(mX, mY))
        return;

    v4 = GetExchangeIndex1(mX, mY);
    if (v4 != -1)
        mINVENUI->IsFindItem(mX, mY, uInv[0][0], 0, uInv[0][4], 1, uInv[v4][6], uInv[v4][7], uInv[v4][8], 0, 0, 0, 0, 0, 0);
}

int NPCUI::GetExchangeIndex1( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 30 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    if ( !unkD76 )
    {
        uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1661]);
        if ( mX > uX + 88 && mX < uX + 138 && mY > uY + 294 && mY < uY + 344 )
        {
            if ( nPage[0] == -1 )
                result = -1;
            else
                result = 0;
            return result;
        }
        return -1;
    }
    if ( unkD76 != 1 )
        return -1;
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4152]);
    if ( mX <= uX + 154 || mX >= uX + 204 || mY <= uY + 212 || mY >= uY + 262 )
    {
        if ( mX <= uX + 22 || mX >= uX + 72 || mY <= uY + 212 || mY >= uY + 262 )
            return -1;
        if ( nPage[1] == -1 )
            result = -1;
        else
            result = 1;
    }
    else if ( nPage[0] == -1 )
    {
        result = -1;
    }
    else
    {
        result = 0;
    }
    return result;
}

int NPCUI::GetExchangeIndex2( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 30 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    if ( !unkD76 )
    {
        uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1661]);
        if ( mX > uX + 88 && mX < uX + 138 && mY > uY + 294 && mY < uY + 344 )
        {
            if ( nPage[0] == -1 )
                result = 0;
            else
                result = -1;
            return result;
        }
        return -1;
    }
    if ( unkD76 != 1 )
        return -1;
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4152]);
    if ( mX <= uX + 154 || mX >= uX + 204 || mY <= uY + 212 || mY >= uY + 262 )
    {
        if ( mX <= uX + 22 || mX >= uX + 72 || mY <= uY + 212 || mY >= uY + 262 )
            return -1;
        if ( nPage[1] == -1 )
            result = 1;
        else
            result = -1;
    }
    else if ( nPage[0] == -1 )
    {
        result = 0;
    }
    else
    {
        result = -1;
    }
    return result;
}

void NPCUI::RButtonDown_030( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1661]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1661], uX, uY, mX, mY ) )
    {
        v5 = GetExchangeIndex1( mX, mY);
        if ( v5 != -1 )
        {
            if ( mITEM->Search(uInv[v5][0]) )
            {
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][0] = uInv[v5][0];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][1] = uInv[v5][1];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][2] = uInv[v5][2];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][3] = uInv[v5][3];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][4] = uInv[v5][4];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][5] = uInv[v5][5];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[v5]][nIndex[v5]][0] = uInv[v5][6];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[v5]][nIndex[v5]][1] = uInv[v5][7];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[v5]][nIndex[v5]][2] = uInv[v5][8];
                nPage[v5] = -1;
                nIndex[v5] = 0;
                uInv[v5][0] = 0;
                uInv[v5][1] = 0;
                uInv[v5][2] = 0;
                uInv[v5][3] = 0;
                uInv[v5][4] = 0;
                uInv[v5][5] = 0;
                uInv[v5][6] = 0;
                uInv[v5][7] = 0;
                uInv[v5][8] = 0;
            }
        }
    }
}

#pragma endregion NPC030
