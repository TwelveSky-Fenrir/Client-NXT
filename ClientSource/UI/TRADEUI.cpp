#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#pragma region TRADEUI

BOOL TRADEUI::Init( void )
{
    mActive = FALSE;
    return TRUE;
}

void TRADEUI::Free( void )
{
}

void TRADEUI::InitForEnterZone( void )
{
    mTRADEUI->Init();
}

void TRADEUI::Set( int tMoney, int tTrade[MAX_TRADE_SLOT_NUM][MAX_TRADE_VALUE_NUM], int tTradeSocket[MAX_TRADE_SLOT_NUM][MAX_TRADE_GEM_NUM], int tBigMoney )
{
    int i;
    int j;

    if ( mUTIL->CheckInfiniteBattleZone() )
    {
        mBASICUI->Insert1(1352);
        return;
    }

    mUI->OffAllSubUI(1);
    mActive = 1;
    for (i = 0; i < 2; i++)
        bIsClick[i] = 0;
    mTradeMoney = tMoney;
    mTradeBigMoney = tBigMoney;
    for (j = 0; j < MAX_TRADE_SLOT_NUM; j++)
    {
        mTradeItem[j][0] = tTrade[j][0];
        mTradeItem[j][1] = tTrade[j][1];
        mTradeItem[j][2] = tTrade[j][2];
        mTradeItem[j][3] = tTrade[j][3];
        mTradeItemSocket[j][0] = tTradeSocket[j][0];
        mTradeItemSocket[j][1] = tTradeSocket[j][1];
        mTradeItemSocket[j][2] = tTradeSocket[j][2];
    }
    mTradeMenuState[0] = 0;
    mTradeMenuState[1] = 0;
    mINVENUI->Set();
    mINVENUI->uSubType = 3;
}

void TRADEUI::Off( int tCloseSort )
{
    if ( mActive )
    {
        mActive = 0;
        if ( tCloseSort == 1 )
           mTRANSFER->T_TRADE_END_SEND();
    }
}

BOOL TRADEUI::LBUTTONDOWN( int mX, int mY )
{
    if ( !mActive )
        return 0;

    mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
    uX = uX + 23 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[601]);
    if ( mINVENUI->LBUTTONDOWN( mX, mY ) )
        return 1;

    if ( !mTradeMenuState[0] )
    {
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[602], uX + 174, uY + 246, mX, mY) )
            goto LABEL_12;
        GSOUND::PlayClick();
        bIsClick[0] = 1;
        return 1;
    }
    if ( mTradeMenuState[0] == 1 && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[604], uX + 174, uY + 246, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
        return 1;
    }

LABEL_12:
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[1] = 1;
    }
    return 1;
}

BOOL TRADEUI::LBUTTONUP( int mX, int mY )
{
    if ( !mActive )
        return 0;

    mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
    uX = uX + 23 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[601]);
    if ( mINVENUI->LBUTTONUP( mX, mY ) )
        return 1;
    if ( mTradeMenuState[0] )
    {
        if ( mTradeMenuState[0] == 1 && bIsClick[0] )
        {
            bIsClick[0] = 0;
            if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[604], uX + 174, uY + 246, mX, mY) )
                return 1;
            if ( mTradeMenuState[1] )
            {
               mTRANSFER->T_TRADE_MENU_SEND();
            }
            else
            {
                mBASICUI->Insert1(643);
            }
            return 1;
        }
        goto LABEL_20;
    }
    if ( !bIsClick[0] )
    {
LABEL_20:
        if ( !bIsClick[1] )
            return 1;
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY) )
        {
            mINVENUI->Off();
            mTRADEUI->Off(1);
        }
        return 1;
    }
    bIsClick[0] = 0;
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[602], uX + 174, uY + 246, mX, mY) )
       mTRANSFER->T_TRADE_MENU_SEND();
    return 1;
}

BOOL TRADEUI::RBUTTONDOWN( int mX, int mY )
{
    return mActive;
}

BOOL TRADEUI::RBUTTONUP( int mX, int mY )
{
    return mActive;
}

BOOL TRADEUI::KEYBOARD( void )
{
    DWORD i;

    if ( !mActive )
        return 0;
    for ( i = 0; i < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[i].dwData & 0x80) == 0; ++i )
        ;
    if ( i == mGXD->mKeyboardBufferedDataNum )
        return 1;
    if ( mGXD->mKeyboardBufferedData[i].dwOfs == DIK_ESCAPE )
        mTRADEUI->Off(1);
    return 1;
}

void TRADEUI::Draw( int mX, int mY )
{
    ITEM_INFO *a2;
    int tMoneyColor;
    char tString[1000];
    int i;

    if (!mActive)
        return;

    mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
    uX = uX + 23 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[601]);
    mPOINTER->Set(0);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[601], uX, uY);
    sprintf(tString, "%s", mTradeName);
    mUTIL->DrawFont2D(tString, (uX + 52) - mUTIL->ReturnStringLength(tString) / 2, (uY + 33), 40);
    if (mTradeLevel >= 113)
    {
        if (mTradeLevel > 145)
        {
            sprintf(tString, "(%d%s)", mTradeLevel - 145, mMESSAGE->Return(889));
        }
        else
        {
            sprintf(tString, "(%d%s)", mTradeLevel - 112, mMESSAGE->Return(323));
        }
    }
    else
    {
        sprintf(tString, "(%d%s)", mTradeLevel, mMESSAGE->Return(322));
    }
    mUTIL->DrawFont2D(tString, uX + 107, uY + 35, 3);
    for (i = 0; i < MAX_TRADE_SLOT_NUM; i++)
    {
        if (mTradeItem[i][0] >= 1)
        {
            a2 = mITEM->Search(mTradeItem[i][0]);
            if (a2)
            {
                if (a2->iSort == 2 || a2->iSort == 7 || a2->iSort == 11)
                    Img2::Display(a2->iDataNumber2D - 1, uX + 52 * (i % 4) + 24, uY + 52 * (i / 4) + 70);
                else
                    Img2::Display(a2->iDataNumber2D - 1, uX + 52 * (i % 4) + 11, uY + 52 * (i / 4) + 57);
                switch (a2->iSort)
                {
                case 2:
                    if (mTradeItem[i][1] > 0)
                    {
                        sprintf(tString, "%d", mTradeItem[i][1]);
                        mUTIL->DrawFont2D(tString, uX + 52 * (i % 4) + 38, uY + 52 * (i / 4) + 84, 1);
                    }
                    break;
                #ifdef USE_MATS_999
                case 99:
                    if (mTradeItem[i][1] > 0)
                    {
                        sprintf(tString, "%d", mTradeItem[i][1]);
                        mUTIL->DrawFont2D(tString, uX + 52 * (i % 4) + 38, uY + 52 * (i / 4) + 84+6, 1);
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
                    if (!mINVENUI->CheckPossibleEquipItem(a2, -1))
                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[304], uX + 52 * (i % 4) + 11, uY + 52 * (i / 4) + 57);
                    break;
                default:
                    continue;
                }
            }
        }
    }
    mUTIL->ChangeMoneyToString(mTradeMoney, tString, &tMoneyColor);
    mUTIL->DrawFont2D(tString, (uX + 211) - mUTIL->ReturnStringLength(tString), (uY + 182), tMoneyColor);

    mUTIL->ChangeMoneyToString(mTradeBigMoney, tString, &tMoneyColor);
    mUTIL->DrawFont2D(tString, (uX + 91) - mUTIL->ReturnStringLength(tString), (uY + 182), tMoneyColor);
    if (mTradeMenuState[1] == 1)
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[607], uX + 174, uY + 27);
    }
    else if (mTradeMenuState[1] == 2)
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[608], uX + 174, uY + 27);
    }
    if (mTradeMenuState[0])
    {
        if (mTradeMenuState[0] == 1)
        {
            if (bIsClick[0])
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[606], uX + 174, uY + 246);
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[604], uX + 174, uY + 246, mX, mY))
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[605], uX + 174, uY + 246);
            }
            else
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[604], uX + 174, uY + 246);
            }
        }
        else if (mTradeMenuState[0] == 2)
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[608], uX + 174, uY + 246);
        }
    }
    else if (bIsClick[0])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[603], uX + 174, uY + 246);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[602], uX + 174, uY + 246, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[602], uX + 174, uY + 246);
    }
    if (bIsClick[1])
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);

}

BOOL TRADEUI::DrawForRollover( int mX, int mY )
{
    int v5;

    if ( !mActive )
        return 0;
    if ( mINVENUI->DrawForRollover(mX, mY) )
        return 1;
    v5 = TRADEUI::GetTradeIndex0(mX, mY, -1);
    if ( v5 != -1 )
        mINVENUI->IsFindItem(mX, mY, mTradeItem[v5][0], mTradeItem[v5][1], mTradeItem[v5][2], 1, mTradeItemSocket[v5][0], mTradeItemSocket[v5][1], mTradeItemSocket[v5][2], 0, mTradeItemExpireDate[v5], 0, 0, 0, 0);
    return 1;
}

int TRADEUI::GetTradeIndex0( int mX, int mY, int tTradeIndex )
{
    int i;

    if ( !mActive )
        return -1;

    mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
    uX = uX + 23 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[601]);
    for ( i = 0; i < MAX_TRADE_SLOT_NUM && (i == tTradeIndex || mX < uX + 52 * (i % 4) + 11 || mX > uX + 52 * (i % 4) + 61 || mY < uY + 52 * (i / 4) + 57 || mY > uY + 52 * (i / 4) + 107); ++i )
        ;
    if ( i == MAX_TRADE_SLOT_NUM )
        return -1;
    if ( mTradeItem[i][0] <= 0 )
        return -1;

    return i;
}

#pragma endregion TRADEUI
