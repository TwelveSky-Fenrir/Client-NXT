#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#pragma region NPC006
//storage ui
void NPCUI::Init_006( void )
{
    int i;

    if ( nInfo->nTribe - 2 == mMYINFO->mUseAvatar.aTribe )
    {
        nWorkIdx = 6;
        for ( i = 0; i < 100; ++i )
            bIsClick[i] = 0;
        nData2 = 0;
        mINVENUI->Set();
    }
    else
    {
        mBASICUI->Insert1(143);
    }
}

void NPCUI::LButtonDown_006( int mX, int mY )
{
    ITEM_INFO* v5;
    int a4;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[515]);
    if (!mINVENUI->LBUTTONDOWN( mX, mY ) )
    {
        a4 = GetStoreItemIndex1( mX, mY, -1 );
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
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[474], uX + 56, uY + 10, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[2] = 1;
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[475], uX + 154, uY + 10, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[3] = 1;
            }
        }
        else
        {
            GSOUND::PlayClick();
            v5 = mITEM->Search(mMYINFO->mUseAvatar.aStoreItem[nData2][a4][0]);
            if (!v5)
                return;

            if (v5->iSort == 2 
                #ifdef USE_MATS_999
                || v5->iSort == 99
                #endif
                )
            {
                if (mMYINFO->mUseAvatar.aStoreItem[nData2][a4][1] <= 1)
                {
                    mCHOICEUI->Set(12, nData2, a4, mMYINFO->mUseAvatar.aStoreItem[nData2][a4][0], 1, mMYINFO->mUseAvatar.aStoreItem[nData2][a4][2], mMYINFO->mUseAvatar.aStoreItem[nData2][a4][3], 0, 0, 0, 0, 0 );
                    return;
                }
                if ((mGXD->mKeyboardImmediateData[DIK_LSHIFT] & 0x80) != 0)
                {
                    mCHOICEUI->Set(12, nData2, a4, mMYINFO->mUseAvatar.aStoreItem[nData2][a4][0], 0, mMYINFO->mUseAvatar.aStoreItem[nData2][a4][2], mMYINFO->mUseAvatar.aStoreItem[nData2][a4][3], 0, 0, 1, mX - 52, mY - 72);
                    return;
                }
            }
            mCHOICEUI->Set(12, nData2, a4, mMYINFO->mUseAvatar.aStoreItem[nData2][a4][0], mMYINFO->mUseAvatar.aStoreItem[nData2][a4][1], mMYINFO->mUseAvatar.aStoreItem[nData2][a4][2], mMYINFO->mUseAvatar.aStoreItem[nData2][a4][3], 0, 0, 0, 0, 0 );
        }
    }
}

void NPCUI::LButtonUp_006( int mX, int mY )
{

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[515]);
    uY = uY;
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
                if ( mMYINFO->mUseAvatar.aStoreMoney >= 1 )
                    mCHOICEUI->Set( 13, 0, 0, 0, 0, 0, 0, 0, 0, 1, mX - 52, mY - 72 );
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3473], uX + 38, uY + 409, mX, mY) && mMYINFO->mUseAvatar.aBigStoreMoney >= 1 )
            {
                mCHOICEUI->Set( 25, 0, 0, 0, 0, 0, 0, 0, 0, 1, mX - 52, mY - 72 );
            }
        }
        else if ( bIsClick[2] )
        {
            bIsClick[2] = 0;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[474], uX + 56, uY + 10, mX, mY) && nData2 > 0 )
                --nData2;
        }
        else if ( bIsClick[3] )
        {
            bIsClick[3] = 0;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[475], uX + 154, uY + 10, mX, mY ) )
            {
                if ( nData2 < 1 && mMYINFO->mUseAvatar.aStoreDate > 0 )
                    ++nData2;
            }
        }
    }
}

void NPCUI::Draw_006( int mX, int mY )
{
    ITEM_INFO* v17;
    int tMoneyColor;
    char tString[1000];
    int i;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[515]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[515], uX, uY);

    sprintf(tString, "%d / %d", nData2 + 1, mMYINFO->mUseAvatar.aStoreDate >= 1 ? 2 : 1 );
    mUTIL->DrawFont2D(tString, (uX + 114) - mUTIL->ReturnStringLength(tString) / 2, (uY + 12), 1);
    for ( i = 0; i < MAX_STORE_ITEM_SLOT_NUM; i++ )
    {
        if ( mMYINFO->mUseAvatar.aStoreItem[nData2][i][0] >= 1 )
        {
            v17 = mITEM->Search(mMYINFO->mUseAvatar.aStoreItem[nData2][i][0]);
            if ( v17 )
            {
                if (v17->iSort == 2 || v17->iSort == 7 || v17->iSort == 11)
                    Img2::Display(v17->iDataNumber2D - 1, uX + 52 * (i % 4) + 24, uY + 52 * (i / 4) + 50);
                else
                    Img2::Display(v17->iDataNumber2D - 1, uX + 52 * (i % 4) + 11, uY + 52 * (i / 4) + 37);
                switch (v17->iSort)
                {
                case 2:
                    if (mMYINFO->mUseAvatar.aStoreItem[nData2][i][1] > 0)
                    {
                        sprintf(tString, "%d", mMYINFO->mUseAvatar.aStoreItem[nData2][i][1]);
                        mUTIL->DrawFont2D(tString, uX + 52 * (i % 4) + 38, uY + 52 * (i / 4) + 64, 1);
                    }
                    break;
                #ifdef USE_MATS_999
                case 99:
                    if (mMYINFO->mUseAvatar.aStoreItem[nData2][i][1] > 0)
                    {
                        sprintf(tString, "%d", mMYINFO->mUseAvatar.aStoreItem[nData2][i][1]);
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
                    if (!mINVENUI->CheckPossibleEquipItem(v17, -1))
                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[304], uX + 52 * (i % 4) + 11, uY + 52 * (i / 4) + 37);
                    break;
                default:
                    continue;
                }
            }
        }
    }
    mUTIL->ChangeMoneyToString(mMYINFO->mUseAvatar.aStoreMoney, tString, &tMoneyColor);
    mUTIL->DrawFont2D(tString, (uX + 208) - mUTIL->ReturnStringLength(tString), (uY + 414), tMoneyColor);
    mUTIL->ChangeMoneyToString(mMYINFO->mUseAvatar.aBigStoreMoney, tString, &tMoneyColor);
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
    if (bIsClick[2])
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[474], uX + 56, uY + 10);
    if (bIsClick[3])
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[475], uX + 154, uY + 10);
}

void NPCUI::DrawForRollover_006( int mX, int mY )
{
    int v4;

    if ( !mINVENUI->DrawForRollover( mX, mY ) )
    {
        v4 = GetStoreItemIndex1( mX, mY, -1 );
        if ( v4 != -1 )
            mINVENUI->IsFindItem( mX, mY, mMYINFO->mUseAvatar.aStoreItem[nData2][v4][0], mMYINFO->mUseAvatar.aStoreItem[nData2][v4][1], mMYINFO->mUseAvatar.aStoreItem[nData2][v4][2], 1, mMYINFO->mUseAvatar.aStoreSocket[nData2][v4][0], mMYINFO->mUseAvatar.aStoreSocket[nData2][v4][1], mMYINFO->mUseAvatar.aStoreSocket[nData2][v4][2], 0 , mMYINFO->mUseAvatar.aStoreExpireDate[nData2][v4], 0, 0, 0, 0);
    }
}

int NPCUI::GetStoreItemIndex1( int mX, int mY, int tStorageIndex )
{
    int i;

    if ( !mActive || nWorkIdx != 6 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[515]);
    for ( i = 0; i < 28 && (i == tStorageIndex || mX < uX + 52 * (i % 4) + 11 || mX > uX + 52 * (i % 4) + 61 || mY < uY + 52 * (i / 4) + 37 || mY > uY + 52 * (i / 4) + 87); ++i )
        ;
    if ( i == 28 )
        return -1;
    if ( mMYINFO->mUseAvatar.aStoreItem[nData2][i][0] <= 0 )
        return -1;
    return i;
}

int NPCUI::GetStoreItemIndex2( int mX, int mY, int tStorageIndex )
{
    int i;

    if ( !mActive || nWorkIdx != 6 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[515]);
    for ( i = 0; i < 28 && (i == tStorageIndex || mX < uX + 52 * (i % 4) + 11 || mX > uX + 52 * (i % 4) + 61 || mY < uY + 52 * (i / 4) + 37 || mY > uY + 52 * (i / 4) + 87); ++i )
        ;
    if ( i == 28 )
        return -1;
    if ( mMYINFO->mUseAvatar.aStoreItem[nData2][i][0] >= 1 )
        return -1;
    return i;
}

int NPCUI::PutStoreItem1( int mX, int mY, int iIndex, int iCount, int tStoragIndex )
{
    int v8;
    ITEM_INFO* v9;

    v8 = GetStoreItemIndex1( mX, mY, tStoragIndex);
    if (v8 == -1)
        return NPCUI::GetStoreItemIndex2( mX, mY, tStoragIndex);
    v9 = mITEM->Search(iIndex);
    if (!v9)
        return -1;
    if (v9->iSort != 2 && v9->iSort != 99)
        return -1;
    if (mMYINFO->mUseAvatar.aStoreItem[nData2][v8][0] == iIndex && iCount + mMYINFO->mUseAvatar.aStoreItem[nData2][v8][1] <= MAX_ITEM_DUPLICATION_NUM)
        return v8;
    return -1;
}

BOOL NPCUI::PutStoreMoney( int mX, int mY, int tMoney )
{
    //BOOL result;

    if ( !mActive || nWorkIdx != 6 )
        return 0;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize( &mGDATA->mUI_MAIN[515] );
    if ( !GIMAGE2D::CheckIn( &mGDATA->mUI_MAIN[515], uX, uY, mX, mY ) )
        return FALSE;
    if( !mUTIL->CheckOverMaximum( mMYINFO->mUseAvatar.aStoreMoney, tMoney ) )
        return TRUE;
    return FALSE;
}

int NPCUI::PutBigStoreMoney( int mX, int mY, int tBigMoney )
{
    if ( !mActive || nWorkIdx != 6 )
        return 0;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[515]);
    if ( !GIMAGE2D::CheckIn( &mGDATA->mUI_MAIN[515], uX, uY, mX, mY ) )
        return 0;
    if ( !mUTIL->CheckOverBigMoneyMaximum(mMYINFO->mUseAvatar.aBigStoreMoney, tBigMoney) )
        return 1;
    mBASICUI->Insert1(1918);
    return 0;
}

void NPCUI::RButtonDown_006( int mX, int mY )
{
    ITEM_INFO *pItem;
    int pIndex;
    int tYPost2;
    int tPage2;
    int tQuantity1;
    int tIndex2;
    int tPage1;
    int tXPost2;
    int tIndex1;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[515]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[515], uX, uY, mX, mY ) )
    {
        tIndex1 = GetStoreItemIndex1( mX, mY, -1 );
        if ( tIndex1 != -1 )
        {
            pItem = mITEM->Search(mMYINFO->mUseAvatar.aStoreItem[nData2][tIndex1][0]);
            if ( pItem )
            {
                GSOUND::PlayClick();
                tQuantity1 = mMYINFO->mUseAvatar.aStoreItem[nData2][tIndex1][1];
                tPage1 = nData2;
                if ( pItem->iSort == 8 || pItem->iSort == 9 || pItem->iSort == 16 || pItem->iSort == 17 )
                    tPage1 %= 100;
                if ( mUTIL->FindEmptyInvenForItem(pItem, &tPage2, &pIndex) )
                {
                    tIndex2 = mUTIL->GetEmptyInvenSlotIndex(tPage2);
                    if ( tIndex2 != -1 && !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                    {
                        tXPost2 = pIndex % 8;
                        tYPost2 = pIndex / 8;
                        mPLAY->PROCESS_DATA_SEND_248(tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
                        mCHOICEUI->m01Active = 1;
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    }
                }
                else
                {
                    mBASICUI->Insert1(114);
                }
            }
        }
    }
}

#pragma endregion NPC006