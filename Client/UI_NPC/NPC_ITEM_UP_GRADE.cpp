#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#include "function.h"



#pragma region NPC018
//high upgrade
void NPCUI::Init_018( void )
{
    NPCUI_INIT(18);
}

void NPCUI::LButtonDown_018( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[972]);
    if ( !mINVENUI->LBUTTONDOWN( mX, mY ) )
    {
        v5 = mNPCUI->GetHighIndex1( mX, mY);
        if ( v5 == -1 )
        {
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[0] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[973], uX + 172, uY + 414, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[1] = 1;
            }
        }
        else
        {
            GSOUND::PlayClick();
            if ( v5 )
                mCHOICEUI->Set(9, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0 );
            else
                mCHOICEUI->Set(8, nPage[0], nIndex[0], uInv[0][0], uInv[0][1], uInv[0][2], uInv[0][3], uInv[0][4], uInv[0][5], 0, 0, 0 );
        }
    }
}

void NPCUI::LButtonUp_018( int mX, int mY )
{
    ITEM_INFO *v10;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[972]);
    if ( !mINVENUI->LBUTTONUP( mX, mY ) )
    {
        if ( bIsClick[0] )
        {
            bIsClick[0] = 0;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY ) )
                mNPCUI->OffForClickNPC();
        }
        else if ( bIsClick[1] )
        {
            bIsClick[1] = 0;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[973], uX + 172, uY + 414, mX, mY ) )
            {
                if ( nPage[0] == -1 || nPage[1] == -1 )
                {
                    mBASICUI->Insert1(221);
                }
                else
                {
                    v10 = mITEM->Search(uInv[0][0]);
                    if ( v10 )
                    {
                        if ( mMYINFO->mUseAvatar.aMoney >= GetHighMoney( v10, mMYINFO->mLoginPremium, &mMYINFO->mUseAvatar) )
                        {
                            if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                            {
                               mTRANSFER->T_HIGH_ITEM_SEND(nPage[0], nIndex[0], nPage[1], nIndex[1]);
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
        }
    }
}

CHANCE_RATIO GetHighRate( int tLuck, int tHighItemValue )
{
    CHANCE_RATIO val;
    ITEM_INFO *tITEM_INFO1 = mITEM->Search( mNPCUI->uInv[0][0] );
    ITEM_INFO *tITEM_INFO2 = mITEM->Search( mNPCUI->uInv[1][0] );
    int tItemLevel = 0;

    val.success = 0;
    val.failure = 0;
    if ( !tITEM_INFO1 || !tITEM_INFO2 )
        return val;

    val.success = GetHighLowItemProbability( 0, tITEM_INFO1, tITEM_INFO2, tHighItemValue, tLuck, &tItemLevel );    
    if( val.success > 1000 )
        val.success = 1000;
    val.failure = 1000 - val.success;
    if( val.failure < 0 )
        val.failure = 0;
    return val;
}

void DrawHighRate( char *tString )
{
    CHANCE_RATIO val = GetHighRate( mFACTOR->GetLuck(), mMYINFO->mUseAvatar.aHighItemValue );

    if ( val.success == 0 && val.failure == 0 )
        return;

    sprintf( tString, "Success Rate : %.2f%s", float(val.success) * 0.1f, ccPercent );
    mUTIL->DrawFont2D( tString, mNPCUI->uX + 15, mNPCUI->uY + 355, 5 );
    
    sprintf( tString, "Failure Rate : %.2f%s", float(val.failure) * 0.1f, ccPercent );
    mUTIL->DrawFont2D( tString, mNPCUI->uX + 15, mNPCUI->uY + 385, 3 );
}

void NPCUI::Draw_018( int mX, int mY )
{
    ITEM_INFO *v10;
    char tString[1000];

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[972]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[972], uX, uY);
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

            #ifdef USE_MATS_999
            if (uInv[1][3] > 0 && v10->iSort == 99)
            {
                sprintf(tString, "%d", uInv[1][3]);
                mUTIL->DrawFont2D(tString, uX + 22 + 27, uY + 212 + 35, 1);
            }
            #endif
        }
    }
    if ( nPage[0] != -1 )
    {
        v10 = mITEM->Search( uInv[0][0] );
        if ( v10 )
        {
            char tMoneyString[128];
            int tMoneyColor;
            mUTIL->ChangeMoneyToString( GetHighMoney( v10, mMYINFO->mLoginPremium, &mMYINFO->mUseAvatar ), tMoneyString, &tMoneyColor );
            sprintf( tString, "%s : %s %s", mMESSAGE->Return(215), tMoneyString, mMESSAGE->Return(216) );
            //sprintf( tString, "%s : %d %s", mMESSAGE->Return(215), GetHighMoney( v10, mMYINFO->mLoginPremium, &mMYINFO->mUseAvatar ), mMESSAGE->Return(216) );
            mUTIL->DrawFont2D( tString, uX + 15, uY + 415, 21);
        }
        if ( nPage[1] != -1 )
            DrawHighRate( tString );
    }
    if ( bIsClick[0] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
    if ( bIsClick[1] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[974], uX + 172, uY + 414);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[973], uX + 172, uY + 414, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[973], uX + 172, uY + 414);
    }
}

void NPCUI::DrawForRollover_018( int mX, int mY )
{
    int v4;

    if ( !mINVENUI->DrawForRollover( mX, mY ) )
    {
        v4 = mNPCUI->GetHighIndex1( mX, mY);
        if ( v4 != -1 )
            mINVENUI->IsFindItem( mX, mY, uInv[v4][0], 0, uInv[v4][4], 1, uInv[v4][6], uInv[v4][7], uInv[v4][8], 0 , 0, 0, 0, 0, 0);
    }
}

int NPCUI::GetHighIndex1( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 18 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[972]);
    if ( mX <= uX + 154 || mX >= uX + 204 || mY <= uY + 212 || mY >= uY + 262 )
    {
        if ( mX <= uX + 22 || mX >= uX + 72 || mY <= uY + 212 || mY >= uY + 262 )
        {
            result = -1;
        }
        else if ( nPage[1] == -1 )
        {
            result = -1;
        }
        else
        {
            result = 1;
        }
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

int NPCUI::GetHighIndex2( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 18 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[972]);
    if ( mX <= uX + 154 || mX >= uX + 204 || mY <= uY + 212 || mY >= uY + 262 )
    {
        if ( mX <= uX + 22 || mX >= uX + 72 || mY <= uY + 212 || mY >= uY + 262 )
        {
            result = -1;
        }
        else if ( nPage[1] == -1 )
        {
            result = 1;
        }
        else
        {
            result = -1;
        }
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

void NPCUI::RButtonDown_018( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[972]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[972], uX, uY, mX, mY ) )
    {
        v5 = mNPCUI->GetHighIndex1( mX, mY);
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

#pragma endregion NPC018
