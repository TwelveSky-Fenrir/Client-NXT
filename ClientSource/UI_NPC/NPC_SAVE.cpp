#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#pragma region NPC012
//save ui
void NPCUI::Init_012( void )
{
    int i;

    nWorkIdx = 12;
    for ( i = 0; i < 100; ++i )
        bIsClick[i] = 0;
    mINVENUI->Set();
}

void NPCUI::LButtonDown_012( int mX, int mY )
{
    ITEM_INFO* v5;
    int a4;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[688]);
    if (!mINVENUI->LBUTTONDOWN( mX, mY ) )
    {
        a4 = GetSaveItemIndex1( mX, mY, -1 );
        if (a4 == -1)
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[0] = 1;
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[300], uX + 95, uY + 409, mX, mY) || GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3473], uX + 38, uY + 409, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[1] = 1;
            }
        }
        else
        {
            GSOUND::PlayClick();
            v5 = mITEM->Search(mMYINFO->mUseAvatar.uSaveItem[a4][0]);
            if (!v5)
                return;
            if (v5->iSort == 2 
                #ifdef USE_MATS_999
                || v5->iSort == 99
                #endif
                )
            {
                if (mMYINFO->mUseAvatar.uSaveItem[a4][1] <= 1)
                {
                    mCHOICEUI->Set(14, 0, a4, mMYINFO->mUseAvatar.uSaveItem[a4][0], 1, mMYINFO->mUseAvatar.uSaveItem[a4][2], mMYINFO->mUseAvatar.uSaveItem[a4][3], 0, 0, 0, 0, 0 );
                    return;
                }
                if ((mGXD->mKeyboardImmediateData[DIK_LSHIFT] & 0x80) != 0)
                {
                    mCHOICEUI->Set(14, 0, a4, mMYINFO->mUseAvatar.uSaveItem[a4][0], 0, mMYINFO->mUseAvatar.uSaveItem[a4][2], mMYINFO->mUseAvatar.uSaveItem[a4][3], 0, 0, 1, mX - 52, mY - 72);
                    return;
                }
            }
            mCHOICEUI->Set(14, 0, a4, mMYINFO->mUseAvatar.uSaveItem[a4][0], mMYINFO->mUseAvatar.uSaveItem[a4][1], mMYINFO->mUseAvatar.uSaveItem[a4][2], mMYINFO->mUseAvatar.uSaveItem[a4][3], 0, 0, 0, 0, 0 );
        }
    }
}

void NPCUI::LButtonUp_012( int mX, int mY )
{
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[688]);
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
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[300], uX + 95, uY + 409, mX, mY ) )
            {
                if ( mMYINFO->mUseAvatar.uSaveMoney >= 1 )
                    mCHOICEUI->Set(15, 0, 0, 0, 0, 0, 0, 0, 0, 1, mX - 52, mY - 72);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3473], uX + 38, uY + 409, mX, mY) && mMYINFO->mUseAvatar.uBigSaveMoney >= 1 )
            {
                mCHOICEUI->Set(26, 0, 0, 0, 0, 0, 0, 0, 0, 1, mX - 52, mY - 72);
            }
        }
    }
}

void NPCUI::Draw_012( int mX, int mY )
{
    ITEM_INFO* v14;
    int tMoneyColor;
    char tString[1000];
    int i;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[688]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[688], uX, uY);
    for ( i = 0; i < MAX_SAVE_ITEM_SLOT_NUM; i++ )
    {
        if (mMYINFO->mUseAvatar.uSaveItem[i][0] >= 1)
        {
            v14 = mITEM->Search(mMYINFO->mUseAvatar.uSaveItem[i][0]);
            if (v14)
            {
                if (v14->iSort == 2 || v14->iSort == 7 || v14->iSort == 11)
                    Img2::Display(v14->iDataNumber2D - 1, uX + 52 * (i % 4) + 24, uY + 52 * (i / 4) + 50);
                else
                    Img2::Display(v14->iDataNumber2D - 1, uX + 52 * (i % 4) + 11, uY + 52 * (i / 4) + 37);
                switch (v14->iSort)
                {
                case 2:
                    if (mMYINFO->mUseAvatar.uSaveItem[i][1] > 0)
                    {
                        sprintf(tString, "%d", mMYINFO->mUseAvatar.uSaveItem[i][1]);
                        mUTIL->DrawFont2D(tString, uX + 52 * (i % 4) + 38, uY + 52 * (i / 4) + 64, 1);
                    }
                    break;
                #ifdef USE_MATS_999
                case 99:
                    if (mMYINFO->mUseAvatar.uSaveItem[i][1] > 0)
                    {
                        sprintf(tString, "%d", mMYINFO->mUseAvatar.uSaveItem[i][1]);
                        mUTIL->DrawFont2D(tString, uX + 52 * (i % 4) + 38, uY + 52 * (i / 4) + 64+6, 1);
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
                    if (!mINVENUI->CheckPossibleEquipItem(v14, -1))
                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[304], uX + 52 * (i % 4) + 11, uY + 52 * (i / 4) + 37);
                    break;
                default:
                    continue;
                }
            }
        }
    }
    mUTIL->ChangeMoneyToString(mMYINFO->mUseAvatar.uSaveMoney, tString, &tMoneyColor);
    mUTIL->DrawFont2D(tString, (uX + 208) - mUTIL->ReturnStringLength(tString), (uY + 414), tMoneyColor);

    mUTIL->ChangeMoneyToString(mMYINFO->mUseAvatar.uBigSaveMoney, tString, &tMoneyColor);
    mUTIL->DrawFont2D(tString, (uX + 88) - mUTIL->ReturnStringLength(tString), (uY + 414), tMoneyColor);
    if (bIsClick[0])
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
    if (bIsClick[1])
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[301], uX + 95, uY + 409, mX, mY ) )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[301], uX + 95, uY + 409);
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3474], uX + 38, uY + 409, mX, mY ) )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3474], uX + 38, uY + 409);
    }
    else
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[300], uX + 95, uY + 409, mX, mY ) )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[300], uX + 95, uY + 409);
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3473], uX + 38, uY + 409, mX, mY ) )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3473], uX + 38, uY + 409);
    }
}

void NPCUI::DrawForRollover_012( int mX, int mY )
{
    int v3;

    if ( !mINVENUI->DrawForRollover( mX, mY ) )
    {
        v3 = GetSaveItemIndex1( mX, mY, -1 );
        if ( v3 != -1 )
            mINVENUI->IsFindItem( mX, mY, mMYINFO->mUseAvatar.uSaveItem[v3][0], mMYINFO->mUseAvatar.uSaveItem[v3][1], mMYINFO->mUseAvatar.uSaveItem[v3][2], 1, mMYINFO->mUseAvatar.uSaveSocket[v3][0], mMYINFO->mUseAvatar.uSaveSocket[v3][1], mMYINFO->mUseAvatar.uSaveSocket[v3][2], 0 , mMYINFO->mUseAvatar.uSaveExpireDate[v3], 0, 0, 0, 0);
    }
}

int NPCUI::GetSaveItemIndex1( int mX, int mY, int tSaveIndex )
{
    int i;

    if ( !mActive || nWorkIdx != 12 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[688]);
    for ( i = 0; i < MAX_SAVE_ITEM_SLOT_NUM && (i == tSaveIndex || mX < uX + 52 * (i % 4) + 11 || mX > uX + 52 * (i % 4) + 61 || mY < uY + 52 * (i / 4) + 37 || mY > uY + 52 * (i / 4) + 87); ++i )
        ;
    if ( i == MAX_SAVE_ITEM_SLOT_NUM )
        return -1;
    if ( mMYINFO->mUseAvatar.uSaveItem[i][0] <= 0 )
        return -1;
    return i;
}

int NPCUI::GetSaveItemIndex2( int mX, int mY, int tSaveIndex )
{
    int i;

    if ( !mActive || nWorkIdx != 12 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[688]);
    for ( i = 0; i < MAX_SAVE_ITEM_SLOT_NUM && (i == tSaveIndex || mX < uX + 52 * (i % 4) + 11 || mX > uX + 52 * (i % 4) + 61 || mY < uY + 52 * (i / 4) + 37 || mY > uY + 52 * (i / 4) + 87); ++i )
        ;
    if ( i == MAX_SAVE_ITEM_SLOT_NUM )
        return -1;
    if ( mMYINFO->mUseAvatar.uSaveItem[i][0] >= 1 )
        return -1;
    return i;
}

int NPCUI::PutSaveItem1( int mX, int mY, int iIndex, int iCount, int tSaveIndex )
{
    int v6;
    ITEM_INFO* v7;

    v6 = GetSaveItemIndex1( mX, mY, tSaveIndex );
    if (v6 == -1)
        return NPCUI::GetSaveItemIndex2( mX, mY, tSaveIndex );
    v7 = mITEM->Search(iIndex);
    if (!v7)
        return -1;
    if (v7->iSort != 2 && v7->iSort != 99)
        return -1;
    if (mMYINFO->mUseAvatar.uSaveItem[v6][0] == iIndex && iCount + mMYINFO->mUseAvatar.uSaveItem[v6][1] <= MAX_ITEM_DUPLICATION_NUM)
        return v6;
    return -1;
}

BOOL NPCUI::PutSaveMoney( int mX, int mY, int tMoney )
{
    if ( !mActive || nWorkIdx != 12 )
        return 0;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[688]);
    /*if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[688], uX, uY, mX, mY))
        return !mUTIL->CheckOverMaximum(mMYINFO->mUseAvatar.uSaveMoney, tMoney);*/
    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[688], uX, uY, mX, mY ) )
        return 0;
    if( !mUTIL->CheckOverMaximum( mMYINFO->mUseAvatar.uSaveMoney, tMoney ) )
        return 1;
    return 0;
}

BOOL NPCUI::PutBigSaveMoney( int mX, int mY, int tBigSaveMoney )
{
    if ( !mActive || nWorkIdx != 12 )
        return 0;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize( &mGDATA->mUI_MAIN[688] );
    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[688], uX, uY, mX, mY ) )
        return 0;
    if ( !mUTIL->CheckOverBigMoneyMaximum( mMYINFO->mUseAvatar.uBigSaveMoney, tBigSaveMoney ) )
        return 1;
    mBASICUI->Insert1(1918);
    return 0;
}

void NPCUI::RButtonDown_012( int mX, int mY )
{
    ITEM_INFO *pItem;
    int iIndex;
    int iPage;
    int tQuantity1;
    int tIndex2;
    int tIndex1;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize( &mGDATA->mUI_MAIN[688] );
    if ( GIMAGE2D::CheckIn( &mGDATA->mUI_MAIN[688], uX, uY, mX, mY ) )
    {
        tIndex1 = GetSaveItemIndex1( mX, mY, -1 );
        if ( tIndex1 != -1 )
        {
            pItem = mITEM->Search( mMYINFO->mUseAvatar.uSaveItem[tIndex1][0] );
            if ( pItem )
            {
                GSOUND::Play( &mGDATA->mSOUND_05[2], 0, 100, 1 );
                tQuantity1 = mMYINFO->mUseAvatar.uSaveItem[tIndex1][1];
                if ( mUTIL->FindEmptyInvenForItem(pItem, &iPage, &iIndex) )
                {
                    tIndex2 = mUTIL->GetEmptyInvenSlotIndex(iPage);
                    if ( tIndex2 != -1 && !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                    {
                        mPLAY->PROCESS_DATA_SEND_249(0, tIndex1, tQuantity1, iPage, tIndex2, iIndex % 8, iIndex / 8);
                        mCHOICEUI->m01Active = 1;
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    }
                }
                else
                {
                    mBASICUI->Insert1(117);
                }
            }
        }
    }
}

#pragma endregion NPC012