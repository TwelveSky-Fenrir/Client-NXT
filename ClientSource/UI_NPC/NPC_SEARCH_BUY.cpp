#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC033
//Search & Buy
void NPCUI::Init_033( void )
{
    int i;
    BOOL okSearch = FALSE;

    switch (mMYINFO->mPresentZoneNumber)
    {
    case 1:
        if (mMYINFO->mUseAvatar.aTribe == 0 || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(0))
            okSearch = TRUE;
        break;
    case 6:
        if (mMYINFO->mUseAvatar.aTribe == 1 || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(1))
            okSearch = TRUE;
        break;
    case 11:
        if (mMYINFO->mUseAvatar.aTribe == 2 || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(2))
            okSearch = TRUE;
        break;
    case 37:
        okSearch = TRUE;
        break;
    case 140:
        if (mMYINFO->mUseAvatar.aTribe == 3 || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(3))
            okSearch = TRUE;
        break;
    default:
        return;
    }

    if (!okSearch)
    {
        mBASICUI->Insert1(143);
        return;
    }

    #define FREE_SEARCH_BUY
    #ifdef FREE_SEARCH_BUY
    mMYINFO->mUseAvatar.aSearchAndBuyDate = 1;
    #endif
    if (mMYINFO->mUseAvatar.aSearchAndBuyDate >= 1)
    {
        nWorkIdx = 33;
        for (i = 0; i < 100; ++i)
            bIsClick[i] = 0;
        unkB_1 = 0;
        uSearchGrade = 0;
        uSearchType = 0;
        mCurChoosePage = 1;
        mCurChooseBuyItem = 0;
        mCurPage = -1;
        mCurCount = 0;
        mCycleTick = 0;
        mINVENUI->Set();
        mTRANSFER->T_PSHOP_ITEM_INFO_SEND(uSearchGrade, uSearchType);
    }
    else
    {
        mBASICUI->Insert1(1321);
    }

}

void NPCUI::LButtonDown_033( int mX, int mY )
{
    int k;
    int i;
    int j;
    int v9;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2429]);
    if (mINVENUI->LBUTTONDOWN(mX, mY))
        return;


    if (unkB_1 == 0)
    {
        for (k = 0; k < 10; ++k)
        {
            v9 = k + 10 * mCurChooseBuyItem;
            if (v9 <= mCurCount - 1 && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2432], uX + 288 * (k / 5) + 27, uY + ((k % 5) << 6) + 74, mX, mY))
            {
                GSOUND::PlayClick();
                mCurPage = v9;
                return;
            }
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3150], uX + 164, uY + 13, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[0] = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3152], uX + 341, uY + 13, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[1] = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2029], uX + 509, uY + 13, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[2] = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 252, uY + 411, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[3] = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 350, uY + 411, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[4] = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1338], uX + 500, uY + 412, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[5] = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2386], uX + 557, uY + 412, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[6] = 1;
        }
    }
    else if (unkB_1 == 1)
    {
        for (i = 0; i < 4; ++i)
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2458], uX + 64, uY + 18 * i + 33, mX, mY))
            {
                GSOUND::PlayClick();
                uSearchGrade = i;
                unkB_1 = 0;
                return;
            }
        }
    }
    else if (unkB_1 == 2)
    {
        for (j = 0; j < 20; ++j)
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2435], uX + 241, uY + 18 * j + 33, mX, mY))
            {
                GSOUND::PlayClick();
                uSearchType = j;
                unkB_1 = 0;
                return;
            }
        }
    }
}

void NPCUI::LButtonUp_033( int mX, int mY )
{
    int tValue[7];
    int tIndex;
    int tY;
    int tPage;
    int tX;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2429]);
    if (mINVENUI->LBUTTONUP(mX, mY) || unkB_1 )
        return;

    if (bIsClick[0])
    {
        bIsClick[0] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3150], uX + 164, uY + 13, mX, mY))
            unkB_1 = 1;
    }
    else if (bIsClick[1])
    {
        bIsClick[1] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3152], uX + 341, uY + 13, mX, mY))
            unkB_1 = 2;
    }
    else if (bIsClick[2])
    {
        bIsClick[2] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2029], uX + 509, uY + 13, mX, mY))
        {
            mCurChoosePage = 1;
            mCurChooseBuyItem = 0;
            mCurPage = -1;
            mCurCount = 0;
            mTRANSFER->T_PSHOP_ITEM_INFO_SEND(uSearchGrade, uSearchType);
        }
    }
    else if (bIsClick[3])
    {
        bIsClick[3] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 252, uY + 411, mX, mY) && mCurChooseBuyItem > 0)
        {
            --mCurChooseBuyItem;
            mCurPage = -1;
        }
    }
    else if (bIsClick[4])
    {
        bIsClick[4] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 350, uY + 411, mX, mY) && mCurChooseBuyItem < mCurChoosePage - 1)
        {
            ++mCurChooseBuyItem;
            mCurPage = -1;
        }
    }
    else if (bIsClick[5])
    {
        bIsClick[5] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1338], uX + 500, uY + 412, mX, mY))
            return;
        if (mCurPage == -1)
        {
            mBASICUI->Insert1(1324);
            return;
        }
        if (mMYINFO->mUseAvatar.aMoney < mItemInfo[mCurPage][4])
        {
            mBASICUI->Insert1(214);
            return;
        }
        mINVENUI->PutInventory1(-1, -1, mItemInfo[mCurPage][0], mItemInfo[mCurPage][1], &tPage, &tIndex, &tX, &tY, -1);
        if (tPage == -1)
        {
            mBASICUI->Insert1(117);
            return;
        }
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return;
        if (mItemInfo[mCurPage][5] != -1)
        {
            mTRANSFER->T_BUY_PSHOP_SEND(mSellUniqueNumber[mCurPage], mSellName[mCurPage], mSellPage[mCurPage], mSellIndex[mCurPage], 0, tPage, tIndex, tX, tY);
            mMYINFO->mCheckSendItemPacket = 1;
            mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
            return;
        }
        if (strcmp(mSellName[mCurPage], mMYINFO->mUseAvatar.aName) == 0)
        {
            mBASICUI->Insert1(2070);
            return;
        }
        tValue[0] = mItemInfo[mCurPage][1];
        tValue[1] = mItemInfo[mCurPage][2];
        tValue[2] = mItemInfo[mCurPage][3];
        tValue[3] = mItemInfo[mCurPage][4];
        tValue[4] = mNPCUI->mSocketInfo[mCurPage][0];
        tValue[5] = mNPCUI->mSocketInfo[mCurPage][1];
        tValue[6] = mNPCUI->mSocketInfo[mCurPage][2];
        mTRANSFER->T_SET_DEPUTY_PSHOP_SEND(2, mSellName[mCurPage], mSellPage[mCurPage], mSellIndex[mCurPage], mItemInfo[mCurPage][0], tPage, tIndex, tX, tY, tValue);
    }
    else if (bIsClick[6])
    {
        bIsClick[6] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2386], uX + 557, uY + 412, mX, mY))
            mNPCUI->OffForClickNPC();
    }
}

void NPCUI::Draw_033( int mX, int mY )
{
    ITEM_INFO* v17;
    int tColorNumber;
    char tString[1000];
    int i;
    int v21;
    int tPosX, tPosY;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2429]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2429], uX, uY);
    switch (uSearchGrade)
    {
    case 0:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2434], uX + 64, uY + 13);
        break;
    case 1:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2458], uX + 64, uY + 13);
        break;
    case 2:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2459], uX + 64, uY + 13);
        break;
    case 3:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2460], uX + 64, uY + 13);
        break;
    }
    switch (uSearchType)
    {
    case 0:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2434], uX + 241, uY + 13);
        break;
    case 1:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2435], uX + 241, uY + 13);
        break;
    case 2:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2436], uX + 241, uY + 13);
        break;
    case 3:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2437], uX + 241, uY + 13);
        break;
    case 4:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2438], uX + 241, uY + 13);
        break;
    case 5:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2439], uX + 241, uY + 13);
        break;
    case 6:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2440], uX + 241, uY + 13);
        break;
    case 7:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2441], uX + 241, uY + 13);
        break;
    case 8:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3507], uX + 241, uY + 13);
        break;
    case 9:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3508], uX + 241, uY + 13);
        break;
    case 10:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3509], uX + 241, uY + 13);
        break;
    case 11:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3510], uX + 241, uY + 13);
        break;
    case 12:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3511], uX + 241, uY + 13);
        break;
    case 13:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3512], uX + 241, uY + 13);
        break;
    case 14:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2452], uX + 241, uY + 13);
        break;
    case 15:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2453], uX + 241, uY + 13);
        break;
    case 16:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2454], uX + 241, uY + 13);
        break;
    case 17:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3082], uX + 241, uY + 13);
        break;
    case 18:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3083], uX + 241, uY + 13);
        break;
    case 19:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3523], uX + 241, uY + 13);
        break;
    }
    for ( i = 0; i < 10; ++i )
    {
        v21 = i + 10 * mCurChooseBuyItem;
        if ( v21 <= mCurCount - 1 )
        {
            if ( mCurPage == v21 )
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2432], uX + 288 * (i / 5) + 27, uY + ((i % 5) << 6) + 74);
            tPosY = uY + ((i % 5) << 6) + 99;
            tPosX = uX + 288 * (i / 5) + 101;
            tPosX = tPosX - mUTIL->ReturnStringLength(mSellName[v21]) / 2;
            mUTIL->DrawFont2D(mSellName[v21], tPosX, tPosY, 1);
            v17 = mITEM->Search(mItemInfo[v21][0]);
            if ( v17 )
            {
                if ( v17->iSort == 7 || v17->iSort == 11 )
                    Img2::Display(v17->iDataNumber2D - 1, uX + 288 * (i / 5) + 169, uY + ((i % 5) << 6) + 92);
                else
                    Img2::Display(v17->iDataNumber2D - 1, uX + 288 * (i / 5) + 156, uY + ((i % 5) << 6) + 79);

                #ifdef USE_MATS_999
                if ( v17->iSort == 99 && mItemInfo[v21][1] > 0 )
                {
                    sprintf(tString, "%d", mItemInfo[v21][1]);
                    mUTIL->DrawFont2D(tString, uX + 288 * (i / 5) + 156 + 20, uY + ((i % 5) << 6) + 79 + 36, 1);
                }
                #endif
            }
            mUTIL->ChangeMoneyToString(mItemInfo[v21][4], tString, &tColorNumber);
            tPosY = uY + ((i % 5) << 6) + 100;
            tPosX = uX + 288 * (i / 5) + 296;
            tPosX = tPosX - mUTIL->ReturnStringLength(tString);
            mUTIL->DrawFont2D(tString, tPosX, tPosY, tColorNumber);
        }
    }
    sprintf(tString, "%d / %d", mCurChooseBuyItem + 1, mCurChoosePage);
    tPosY = uY + 415;
    tPosX = uX + 310;
    tPosX = tPosX - mUTIL->ReturnStringLength(tString) / 2;
    mUTIL->DrawFont2D(tString, tPosX, tPosY, 3);
    if ( unkB_1 == 1 )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2456], uX + 64, uY + 33);
        for (i = 0; i < 4; ++i)
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2458], uX + 64, uY + 18 * i + 33, mX, mY))
            {
                switch (i)
                {
                case 0:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2434], uX + 64, uY + 18 * i + 33);
                    break;
                case 1:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2458], uX + 64, uY + 18 * i + 33);
                    break;
                case 2:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2459], uX + 64, uY + 18 * i + 33);
                    break;
                case 3:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2460], uX + 64, uY + 18 * i + 33);
                    break;
                default:
                    goto LABEL_77;
                }
                break;
            }
        }
    }
    else if ( unkB_1 == 2 )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2433], uX + 241, uY + 33);
        for (i = 0; i < 20; ++i)
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2435], uX + 241, uY + 18 * i + 33, mX, mY))
            {
                switch (i)
                {
                case 0:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2434], uX + 241, uY + 18 * i + 33);
                    break;
                case 1:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2435], uX + 241, uY + 18 * i + 33);
                    break;
                case 2:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2436], uX + 241, uY + 18 * i + 33);
                    break;
                case 3:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2437], uX + 241, uY + 18 * i + 33);
                    break;
                case 4:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2438], uX + 241, uY + 18 * i + 33);
                    break;
                case 5:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2439], uX + 241, uY + 18 * i + 33);
                    break;
                case 6:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2440], uX + 241, uY + 18 * i + 33);
                    break;
                case 7:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2441], uX + 241, uY + 18 * i + 33);
                    break;
                case 8:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3507], uX + 241, uY + 18 * i + 33);
                    break;
                case 9:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3508], uX + 241, uY + 18 * i + 33);
                    break;
                case 10:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3509], uX + 241, uY + 18 * i + 33);
                    break;
                case 11:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3510], uX + 241, uY + 18 * i + 33);
                    break;
                case 12:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3511], uX + 241, uY + 18 * i + 33);
                    break;
                case 13:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3512], uX + 241, uY + 18 * i + 33);
                    break;
                case 14:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2452], uX + 241, uY + 18 * i + 33);
                    break;
                case 15:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2453], uX + 241, uY + 18 * i + 33);
                    break;
                case 16:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2454], uX + 241, uY + 18 * i + 33);
                    break;
                case 17:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3082], uX + 241, uY + 18 * i + 33);
                    break;
                case 18:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3083], uX + 241, uY + 18 * i + 33);
                    break;
                case 19:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3523], uX + 241, uY + 18 * i + 33);
                    break;
                default:
                    goto LABEL_77;
                }
                break;
            }
        }
    }
LABEL_77:
    if ( bIsClick[0] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3151], uX + 164, uY + 13);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3150], uX + 164, uY + 13, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3150], uX + 164, uY + 13);
    }
    if ( bIsClick[1] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3153], uX + 341, uY + 13);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3152], uX + 341, uY + 13, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3152], uX + 341, uY + 13);
    }
    if ( bIsClick[2] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2030], uX + 509, uY + 13);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2029], uX + 509, uY + 13, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2029], uX + 509, uY + 13);
    }
    if ( bIsClick[3] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 252, uY + 411);
    if ( bIsClick[4] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 350, uY + 411);
    if ( bIsClick[5] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1339], uX + 500, uY + 412);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1338], uX + 500, uY + 412, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1338], uX + 500, uY + 412);
    }
    if ( bIsClick[6] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1604], uX + 557, uY + 412);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2386], uX + 557, uY + 412, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2386], uX + 557, uY + 412);
    }
}

void NPCUI::DrawForRollover_033( int mX, int mY )
{
    int v4;

    if (mINVENUI->DrawForRollover(mX, mY))
        return;

    v4 = mNPCUI->GetSearchAndBuyIndex1(mX, mY);
    if (v4 != -1)
        mINVENUI->IsFindItem(mX, mY, mItemInfo[v4][0], mItemInfo[v4][1], mItemInfo[v4][2], 1, mSocketInfo[v4][0], mSocketInfo[v4][1], mSocketInfo[v4][2], 0, 0, 0, 0, 0, 0);
}

int NPCUI::GetSearchAndBuyIndex1( int mX, int mY )
{
    int i;

    if ( !mActive || nWorkIdx != 33 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2429]);
    for ( i = 0; i < 10; ++i )
    {
        if ( i + 10 * mCurChooseBuyItem <= mCurCount - 1 && mX > uX + 288 * (i / 5) + 156 && mX < uX + 288 * (i / 5) + 216 && mY > uY + ((i % 5) << 6) + 79 && mY < uY + ((i % 5) << 6) + 129 )
            return i + 10 * mCurChooseBuyItem;
    }
    return -1;
}

int NPCUI::GetSearchAndBuyIndex2( int mX, int mY )
{
    return -1;
}

#pragma endregion NPC033
