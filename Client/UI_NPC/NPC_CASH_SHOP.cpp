#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#pragma region NPC021
//cash shop ui
void NPCUI::Init_021( int tType, int tCashSize )
{
    int index01, index02, tTribe;

    if ( mResetCashItemInfo )
    {
        mTRANSFER->T_GET_CASH_ITEM_INFO_SEND();
        mResetCashItemInfo = 0;
        mValidCashItemInfo = 0;
    }
    if ( mUTIL->CheckInfiniteBattleZone() )
    {
        mBASICUI->Insert1(1350);
    }
    else
    {
        if ( tType == 1 )
        {
            if ( !mActive )
            {
                mUI->OffAllSubUI(1);
                mActive = 1;
                nInfo = 0;
                nPage[0] = -1;
                nPage[1] = -1;
                nPage[2] = -1;
                nPage[3] = -1;
            }
            mTRANSFER->T_GET_CASH_SIZE_SEND(1);
        }
        nWorkIdx = 21;
        for ( index01 = 0; index01 < 100; index01++ )
            bIsClick[index01] = 0;
        mCashSize = tCashSize;
        mCashSellCount[2] = 1;
        tTribe = mMYINFO->mUseAvatar.aPreviousTribe;
        for ( index01 = 0; index01 < 10; index01++ )
        {
            for ( index02 = 0; index02 < 10; index02++ )
            {
                mCashItem[2][index01][index02][0] = -1;
                mCashItem[2][index01][index02][1] = -1;
                mCashItem[2][index01][index02][2] = -1;
                mCashItem[2][index01][index02][3] = -1;
                if ( mCashShow[tTribe][index01][index02][0] > 0 )
                {
                    mCashItem[2][index01][index02][0] = mCashShow[tTribe][index01][index02][0];
                    mCashItem[2][index01][index02][1] = mCashShow[tTribe][index01][index02][1];
                    mCashItem[2][index01][index02][2] = mCashShow[tTribe][index01][index02][2];
                    mCashItem[2][index01][index02][3] = mCashShow[tTribe][index01][index02][3];
                }
            }
            if ( mCashShow[tTribe][index01][0][1] > 0 )
                mCashSellCount[2] = index01 + 1;
        }
        mSelectCashType = 0;
        mSelectCashPage = 0;
        mSelectCashIndex = -1;
        mINVENUI->Set();
    }
}

void NPCUI::LButtonDown_021( int mX, int mY )
{
    int tCashIndex;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1164]);
    if (mINVENUI->LBUTTONDOWN(mX, mY))
        return;


    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1165], uX + 28, uY + 9, mX, mY))
    {
        if (mSelectCashType)
        {
            GSOUND::PlayClick();
            mSelectCashType = 0;
            mSelectCashPage = 0;
            mSelectCashIndex = -1;
        }
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1166], uX + 88, uY + 9, mX, mY))
    {
        if (mSelectCashType != 1)
        {
            GSOUND::PlayClick();
            mSelectCashType = 1;
            mSelectCashPage = 0;
            mSelectCashIndex = -1;
        }
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1167], uX + 148, uY + 9, mX, mY))
    {
        if (mSelectCashType != 2)
        {
            GSOUND::PlayClick();
            mSelectCashType = 2;
            mSelectCashPage = 0;
            mSelectCashIndex = -1;
        }
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1344], uX + 208, uY + 9, mX, mY))
    {
        if (mSelectCashType != 3)
        {
            GSOUND::PlayClick();
            mSelectCashType = 3;
            mSelectCashPage = 0;
            mSelectCashIndex = -1;
        }
    }
    else
    {
        tCashIndex = GetCashShopIndex1(mX, mY);
        if (tCashIndex == -1)
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 7, uY + 7, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[0] = 1;
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 152, uY + 411, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[1] = 1;
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 250, uY + 411, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[2] = 1;
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1338], uX + 361, uY + 411, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[3] = 1;
            }
        }
        else if (tCashIndex != mSelectCashIndex)
        {
            GSOUND::PlayClick();
            mSelectCashIndex = tCashIndex;
        }
    }
}

void NPCUI::LButtonUp_021( int mX, int mY )
{
    int tPage, tIndex;
    int tX, tY;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1164]);
    if (mINVENUI->LBUTTONUP(mX, mY))
        return;


    if (bIsClick[0])
    {
        bIsClick[0] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 7, uY + 7, mX, mY))
            OffForClickNPC();
    }
    else if (bIsClick[1])
    {
        bIsClick[1] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 152, uY + 411, mX, mY) && mSelectCashPage > 0)
        {
            --mSelectCashPage;
            mSelectCashIndex = -1;
        }
    }
    else if (bIsClick[2])
    {
        bIsClick[2] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 250, uY + 411, mX, mY) && mSelectCashPage < mCashSellCount[mSelectCashType] - 1)
        {
            ++mSelectCashPage;
            mSelectCashIndex = -1;
        }
    }
    else if (bIsClick[3])
    {
        bIsClick[3] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1338], uX + 361, uY + 411, mX, mY))
        {
            if (mSelectCashIndex == -1)
            {
                mBASICUI->Insert1(685);
            }
            else if (mCashSize >= mCashItem[mSelectCashType][mSelectCashPage][mSelectCashIndex][3])
            {
                mINVENUI->PutInventory1(-1, -1, mCashItem[mSelectCashType][mSelectCashPage][mSelectCashIndex][1], mCashItem[mSelectCashType][mSelectCashPage][mSelectCashIndex][2], &tPage, &tIndex, &tX, &tY, -1);
                if (tPage == -1)
                {
                    mBASICUI->Insert1(117);
                }
                else
                {
                    mCBOXUI->Set(28, mMESSAGE->Return(687), aEmptyChar);
                }
            }
            else
            {
                mBASICUI->Insert1(686);
            }
        }
    }
}

typedef struct {
    int no;
    int id;
    int quantity;
    int price;
} CASH_ITEM_SELL;

void NPCUI::Draw_021( int mX, int mY )
{
    ITEM_INFO *item;
    char tString[1000] = {0,};
    int i;
    char tMoneyString[128] = {0,};
    int tMoneyColor;
    int tPosX, tPosY;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1164]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[1164], uX, uY);

    switch ( mSelectCashType )
    {
    case 0:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1165], uX + 28, uY + 9);
        break;
    case 1:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1166], uX + 88, uY + 9);
        break;
    case 2:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1167], uX + 148, uY + 9);
        break;
    case 3:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1344], uX + 208, uY + 9);
        break;
    }

    mUTIL->ChangeMoneyToString(mCashSize, tString, &tMoneyColor);
    mUTIL->DrawFont2D(tString, (uX + 394) - mUTIL->ReturnStringLength(tString), (uY + 14), 3);
    for ( i = 0; i < MAX_CASH_ITEM_PER_PAGE; i++ )
    {
        CASH_ITEM_SELL* it = (CASH_ITEM_SELL*)mCashItem[mSelectCashType][mSelectCashPage][i];
        if ( it->no < 0 || it->no > 1000 )
            continue;

        item = mITEM->Search( it->id );
        if ( !item )
            continue;

        tPosX = uX + 195 * (i / 5) + 28;
        tPosY = uY + 69 * (i % 5) + 54;
        if ( item->iSort == 2 || item->iSort == 7 || item->iSort == 11 )
            Img2::Display(item->iDataNumber2D - 1, uX + 195 * (i / 5) + 41, uY + 69 * (i % 5) + 67);
        else
            Img2::Display(item->iDataNumber2D - 1, tPosX, tPosY);
        if ( ( item->iSort == 2 || item->iSort == 99 ) && it->quantity > 0 )
        {
            sprintf( tString, "%d", it->quantity );
            mUTIL->DrawFont2D(tString, uX + 195 * (i / 5) + 55, uY + 69 * (i % 5) + 81, 1);
        }
        if (i == mSelectCashIndex)
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2627], tPosX, tPosY);
        switch ( item->iEquipInfo[0] )
        {
        case 1:
        case 2:
        case 3:
        case 4:
            strcpy(tString, mMESSAGE->Return(584 + item->iEquipInfo[0]));//585-588
            break;
        }
        tPosY = uY + 69 * (i % 5) + 57;
        tPosX = uX + 195 * (i / 5) + 144;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);
        strcpy(tString, item->iName);
        tPosY = uY + 69 * (i % 5) + 73;
        tPosX = uX + 195 * (i / 5) + 144;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);
        mUTIL->ChangeMoneyToString( it->price, tMoneyString, &tMoneyColor );
        sprintf(tString, "%s%s", tMoneyString, mMESSAGE->Return(684));
        tPosY = uY + 69 * (i % 5) + 89;
        tPosX = uX + 195 * (i / 5) + 144;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 3);
    }
    sprintf(tString, "%d / %d", mSelectCashPage + 1, mCashSellCount[mSelectCashType]);
    mUTIL->DrawFont2D(tString, (uX + 210) - mUTIL->ReturnStringLength(tString) / 2, (uY + 414), 1);
    if ( bIsClick[0] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 7, uY + 7);
    if ( bIsClick[1] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 152, uY + 411);
    if ( bIsClick[2] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 250, uY + 411);
    if ( bIsClick[3] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1339], uX + 361, uY + 411);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1338], uX + 361, uY + 411, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1338], uX + 361, uY + 411);
    }
}

void NPCUI::DrawForRollover_021( int mX, int mY )
{
    int v4;

    if ( !mINVENUI->DrawForRollover( mX, mY ) )
    {
        v4 = mNPCUI->GetCashShopIndex1( mX, mY );
        if ( v4 != -1 )
            mINVENUI->IsFindItem( mX, mY, mCashItem[mSelectCashType][mSelectCashPage][v4][1], mCashItem[mSelectCashType][mSelectCashPage][v4][2], 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    }
}

int NPCUI::GetCashShopIndex1( int mX, int mY )
{
    int i;

    if ( !mActive || nWorkIdx != 21 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1164]);
    uY = uY;
    for ( i = 0; i < MAX_CASH_ITEM_PER_PAGE && (mX < uX + 195 * (i / 5) + 28 || mX > uX + 195 * (i / 5) + 78 || mY < uY + 69 * (i % 5) + 54 || mY > uY + 69 * (i % 5) + 104); ++i )
        ;
    if ( i == MAX_CASH_ITEM_PER_PAGE )
        return -1;
    if ( mCashItem[mSelectCashType][mSelectCashPage][i][0] <= -1 )
        return -1;
    return i;
}

#pragma endregion NPC021
