#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#include "function.h"

#ifdef USE_WAR_POINT_SYSTEM
#include "WarPointSystem.h"
WAR_POINT_ITEM_INFO mWarPointItem[MAX_NPC_SELL_PAGE_NUM][MAX_NPC_SELL_SLOT_NUM];
void LoadWPItem()
{
    NPC_INFO* nData = NULL;

    #if !defined(_USRDLL) && !defined(_USREXE)
        //server
        nData = mNPC.shmNPC->mDATA;
    #else
        //client
        nData = mNPC->mDATA;
    #endif

    ClearNPCSellWPItem(nData);
    CreateWarPointItem(nData, mWarPointItem);
}

void WarPoint_GetPrice( int iIndex, int tQuantity, int *wp, int *cp )
{
    int tPage = 0, tIndex = 0;
    *wp = -1;
    *cp = -1;

    if (CheckWarPointItem(&tPage, &tIndex, iIndex, mWarPointItem))
    {
        *wp = mWarPointItem[tPage][tIndex].iBuyWP;
        if (tQuantity > 0)
            *wp *= tQuantity;

        *cp = mWarPointItem[tPage][tIndex].iBuyCP;
        if (tQuantity > 0)
            *cp *= tQuantity;
    }
}

BOOL BuyWarPointItem(int iIndex, int tPage1, int tIndex1, int tQuantity, int tPage2, int tIndex2, int tX, int tY)
{
    //War Point
    int wpPrice = 0, cpPrice = 0;
    WarPoint_GetPrice(iIndex, tQuantity, &wpPrice, &cpPrice);

    if (mMYINFO->mUseAvatar.aWarPoint < wpPrice)
    {
        mBASICUI->Insert1("[SYSTEM] You required more WP.");
        return FALSE;
    }
    if (mMYINFO->mUseAvatar.aKillOtherTribe < cpPrice)
    {
        mBASICUI->Insert1(1414);
        return FALSE;
    }
    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
    {
        mPLAY->PROCESS_DATA_SEND_215(tPage1, tIndex1, tQuantity, tPage2, tIndex2, tX, tY);
        mCHOICEUI->m01Active = 1;
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
    }
    return TRUE;
}

#endif  //USE_WAR_POINT_SYSTEM


#pragma region NPC008
//npcshopui
void NPCUI::Init_008( void )
{
    int i;

    if ( nInfo->nType == 13 && mMYINFO->mUseAvatar.aLevel1 < LV_M1 )
    {
        mBASICUI->Insert1(1461);
        return;
    }

    nWorkIdx = 8;
    for (i = 0; i < ARRAYSIZE(bIsClick); ++i)
        bIsClick[i] = 0;
    nData3 = 3;
    nData4 = 0;
    mINVENUI->Set();
    
	#ifdef USE_WAR_POINT_SYSTEM
	if ( WarPoint_NPC( nInfo->nIndex ) )
	{
        LoadWPItem();
	}
	#endif
}

void NPCUI::LButtonDown_008(int mX, int mY)
{
    ITEM_INFO* v5;
    int tNpcShopIndex;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[471]);
    if (!mINVENUI->LBUTTONDOWN( mX, mY ) )
    {
        tNpcShopIndex = GetNPCShopIndex1( mX, mY);
        if (tNpcShopIndex == -1)
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[0] = 1;
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[474], uX + 56, uY + 10, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[1] = 1;
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[475], uX + 154, uY + 10, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[2] = 1;
            }
        }
        else
        {
            GSOUND::PlayClick();
            v5 = mITEM->Search(nInfo->nShopInfo[nData4][tNpcShopIndex]);
            if (v5)
            {
                if (v5->iSort == 2 || v5->iSort == 99)
                {
                    if ((mGXD->mKeyboardImmediateData[DIK_LSHIFT] & 0x80) != 0)
                        mCHOICEUI->Set(7, 0, nInfo->nIndex, nInfo->nShopInfo[nData4][tNpcShopIndex], 0, 0, 0, 0, 0, 1, mX - 52, mY - 72);
                    else
                        mCHOICEUI->Set(7, 0, nInfo->nIndex, nInfo->nShopInfo[nData4][tNpcShopIndex], MAX_ITEM_DUPLICATION_NUM, 0, 0, 0, 0, 0, 0, 0 );
                }
                else
                {
                    mCHOICEUI->Set(7, 0, nInfo->nIndex, nInfo->nShopInfo[nData4][tNpcShopIndex], 0, 0, 0, 0, 0, 0, 0, 0 );
                }
            }
        }
    }
}

void NPCUI::LButtonUp_008( int mX, int mY )
{
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[471]);
    if ( !mINVENUI->LBUTTONUP( mX, mY ) )
    {
        if ( bIsClick[0] )
        {
            bIsClick[0] = 0;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY ) )
                OffForClickNPC();
        }
        else if ( bIsClick[1] )
        {
            bIsClick[1] = 0;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[474], uX + 56, uY + 10, mX, mY) && nData4 >= 1 )
                --nData4;
        }
        else if ( bIsClick[2] )
        {
            bIsClick[2] = 0;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[475], uX + 154, uY + 10, mX, mY ) )
            {
                if ( nData4 < nData3 - 1 )
                    ++nData4;
            }
        }
    }
}

void NPCUI::Draw_008( int mX, int mY )
{
    ITEM_INFO *v9;
    char tString[1000];
    int i;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[471]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[471], uX, uY);
    sprintf(tString, "%d / %d", nData4 + 1, nData3);
    mUTIL->DrawFont2D(tString, (uX + 114) - mUTIL->ReturnStringLength(tString) / 2, (uY + 12), 1);
    for ( i = 0; i < 28; ++i )
    {
        if ( nInfo->nShopInfo[nData4][i] >= 1 )
        {
            v9 = mITEM->Search(nInfo->nShopInfo[nData4][i]);
            if ( v9 )
            {
                if ( v9->iSort == 2 || v9->iSort == 7 || v9->iSort == 11 )
                    Img2::Display(v9->iDataNumber2D - 1, uX + 52 * (i % 4) + 24, uY + 52 * (i / 4) + 50);
                else
                    Img2::Display(v9->iDataNumber2D - 1, uX + 52 * (i % 4) + 11, uY + 52 * (i / 4) + 37);
            }
        }
    }
    if ( bIsClick[0] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
    if ( bIsClick[1] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[474], uX + 56, uY + 10);
    if ( bIsClick[2] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[475], uX + 154, uY + 10);

    #ifdef USE_WAR_POINT_SYSTEM
    if( WarPoint_NPC( nInfo->nIndex ) )
    {
        int tMoneyColor;
        mUTIL->ChangeMoneyToString (mMYINFO->mUseAvatar.aWarPoint, tString, &tMoneyColor );
        strcat(tString, " WP");
        tMoneyColor = 2;
        mUTIL->DrawFont2D( tString, (uX + 208) - mUTIL->ReturnStringLength(tString), (uY + 414), tMoneyColor );
    }
    #endif
}

void NPCUI::DrawForRollover_008( int mX, int mY )
{
    int v4;

    if ( !mINVENUI->DrawForRollover( mX, mY ) )
    {
        v4 = GetNPCShopIndex1( mX, mY);
        if (v4 != -1)
        {
            int tIsBuySell = 0;
            #ifdef USE_WAR_POINT_SYSTEM
	        if ( WarPoint_NPC( nInfo->nIndex ) )
	        {
                tIsBuySell = 333;
	        }
	        #endif

            mINVENUI->IsFindItem( mX, mY, nInfo->nShopInfo[nData4][v4], 0, 0, 2, 0, 0, 0, tIsBuySell , 0, 0, 0, 0, 0);
        }
    }
}

int NPCUI::GetNPCShopIndex1( int mX, int mY )
{
    int i;

    if ( !mActive || nWorkIdx != 8 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[471]);
    for ( i = 0; i < 28 && (mX < uX + 52 * (i % 4) + 11 || mX > uX + 52 * (i % 4) + 61 || mY < uY + 52 * (i / 4) + 37 || mY > uY + 52 * (i / 4) + 87); ++i )
        ;
    if ( i == 28 )
        return -1;
    if ( nInfo->nShopInfo[nData4][i] <= 0 )
        return -1;
    return i;
}

int NPCUI::GetNPCShopIndex2( int mX, int mY )
{
    int i;

    if ( !mActive || nWorkIdx != 8 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[471]);
    for ( i = 0; i < 28 && (mX < uX + 52 * (i % 4) + 11 || mX > uX + 52 * (i % 4) + 61 || mY < uY + 52 * (i / 4) + 37 || mY > uY + 52 * (i / 4) + 87); ++i )
        ;
    if ( i == 28 )
        return -1;
    if ( nInfo->nShopInfo[nData4][i] >= 1 )
        return -1;
    return i;
}

int NPCUI::PutNPCShop1( int mX, int mY )
{
    int result;

    if (!mActive || nWorkIdx != 8)
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[471]);
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[471], uX, uY, mX, mY ) )
        result = 0;
    else
        result = -1;
    return result;
}

void NPCUI::RButtonDown_008( int mX, int mY )
{
    ITEM_INFO* pItem;
    int tBuyCost, tBuyCostCP;
    int tPage2;
    int i;
    int tQuantity;
    int tIndex2;
    int pIndex;
    int tNpcShopIndex;
    int tXPost2;
    int tYPost2;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[471]);
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[471], uX, uY, mX, mY ) )
    {
        tNpcShopIndex = GetNPCShopIndex1( mX, mY);
        if (tNpcShopIndex != -1)
        {
            GSOUND::PlayClick();
            pItem = mITEM->Search(nInfo->nShopInfo[nData4][tNpcShopIndex]);
            if (pItem)
            {
                   //#ifndef LNW33
                   //#else
                   //tQuantity = 99;
                   //#endif

                if (pItem->iSort == 2)
                    tQuantity = MAX_ITEM_DUPLICATION_NUM;
                else if (pItem->iSort == 99)
                    tQuantity = 1;
                else
                    tQuantity = 0;
                if (!mUTIL->FindEmptyInvenForItem(pItem, &tPage2, &pIndex))
                {
                    mBASICUI->Insert1(117);
                    return;
                }
                tIndex2 = mUTIL->GetEmptyInvenSlotIndex(tPage2);
                if (tIndex2 != -1)
                {
                    tXPost2 = pIndex % 8;
                    tYPost2 = pIndex / 8;
                    switch (pItem->iIndex)
                    {
                    case 1098:
                        if (mMYINFO->mUseAvatar.aLevel1 < 113)
                            goto LABEL_18;
                        break;
                    case 1097:
                        if (mMYINFO->mUseAvatar.aLevel1 < 113)
                            goto LABEL_18;
                        break;
                    case 1047:
                        if (mMYINFO->mUseAvatar.aLevel1 < 113)
                        {
                        LABEL_18:
                            mBASICUI->Insert1(606);
                            return;
                        }
                        break;
                    case 1434:
                        if (mMYINFO->mUseAvatar.aRebirthNum < 1)
                        {
                            mBASICUI->Insert1(1416);
                            return;
                        }
                        break;
                    case 537:
                        if (mMYINFO->mUseAvatar.aRebirthNum < 7)
                        {
                            mBASICUI->Insert1(1909);
                            return;
                        }
                        break;
                    case 667:
                        if (mMYINFO->mUseAvatar.aLevel1 < 145)
                        {
                            mBASICUI->Insert1(2307);
                            return;
                        }
                        break;
                    case 979:
                        if (mMAIN->mWorldIndex == 50)
                        {
                            mBASICUI->Insert1(2385);
                            return;
                        }
                        break;
                    default:
                        if ((mPLAY->mWorldInfo.mTribeVoteState[0] || mPLAY->mWorldInfo.mTribeVoteState[1] || mPLAY->mWorldInfo.mTribeVoteState[2] || mPLAY->mWorldInfo.mTribeVoteState[3]) && (pItem->iIndex == 1447 || pItem->iIndex == 1448 || pItem->iIndex == 1449))
                        {
                            for (i = 0; i < 10 && strcmp(mPLAY->mTribeInfo.mTribeVoteName[mMYINFO->mUseAvatar.aTribe][i], mMYINFO->mUseAvatar.aName); ++i)
                                ;
                            if (i < 10)
                            {
                                mBASICUI->Insert1(1506);
                                return;
                            }
                        }
                        break;
                    }
                    //if (pItem->iSort == 2 || pItem->iSort == 99)
                    //{
                    //    if (mMYINFO->mPresentZoneNumber == 291)
                    //        tBuyCost = tQuantity * (int)((float)pItem->iBuyCost * 0.9f);
                    //    else
                    //        tBuyCost = tQuantity * pItem->iBuyCost;
                    //}
                    //else if (mMYINFO->mPresentZoneNumber == 291)
                    //{
                    //    tBuyCost = (int)((float)pItem->iBuyCost * 0.9f);
                    //}
                    //else
                    //{
                    //    tBuyCost = pItem->iBuyCost;
                    //}
                    
                    #ifdef USE_WAR_POINT_SYSTEM
                    if ( WarPoint_NPC( nInfo->nIndex ) )
                    {
                        BuyWarPointItem(pItem->iIndex, nInfo->nIndex, nInfo->nShopInfo[nData4][tNpcShopIndex], tQuantity, tPage2, tIndex2, tXPost2, tYPost2);
                        return;
                    }
                    #endif
                    
                    if ( !CheckBuyCostFree(mMYINFO->mPresentZoneNumber, pItem, tQuantity, &tBuyCost, &tBuyCostCP) )
                    {
                        mBASICUI->Insert1(214);
                        if (pItem->iBuyCost2 > 0) {
                            mBASICUI->Insert1(1414);
                        }
                        return;
                    }
                    if ( mMYINFO->mUseAvatar.aMoney < tBuyCost )
                    {
                        mBASICUI->Insert1(214);
                        return;
                    }
                    if ( mMYINFO->mUseAvatar.aKillOtherTribe < pItem->iBuyCost2 )
                    {
                        mBASICUI->Insert1(1414);
                        return;
                    }
                    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
                    {
                        if (pItem->iIndex == 2141 && mMAIN->mWorldIndex != 2 || pItem->iIndex == 574 && mMAIN->mWorldIndex == 40)
                            goto LABEL_70;
                        if (pItem->iIndex == 2314)
                        {
                            if (mMAIN->mWorldIndex != 40)
                            {
                            LABEL_70:
                                mBASICUI->Insert1(2055);
                                return;
                            }
                            if (mMYINFO->unk_CE10 >= 1)
                            {
                                mBASICUI->Insert1(2547);
                                return;
                            }
                        }
                        mPLAY->PROCESS_DATA_SEND_215(nInfo->nIndex, nInfo->nShopInfo[nData4][tNpcShopIndex], tQuantity, tPage2, tIndex2, tXPost2, tYPost2);
                        mCHOICEUI->m01Active = 1;
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                        return;
                    }
                }
            }
        }
    }
}

#pragma endregion NPC008
