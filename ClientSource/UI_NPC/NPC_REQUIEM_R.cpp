#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC072
//requiem P_R
void NPCUI::Init_072( void )
{
    NPCUI_INIT(72);
}

void NPCUI::LButtonDown_072( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 2) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4129]);
    if ( !mINVENUI->LBUTTONDOWN( mX, mY ) )
    {
        v5 = Get072Index1( mX, mY);
        if ( v5 == -1 )
        {
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[0] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[610], uX + 171, uY + 414, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[1] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4131], uX + 68, uY + 80, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[2] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX - 244, uY + 6, mX, mY ) )
            {
                GSOUND::Play(&mGDATA->mSOUND_05[4], 0, 100, 1);
                bIsClick[4] = 1;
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

void NPCUI::LButtonUp_072( int mX, int mY )
{
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4129]);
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
            if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[610], uX + 171, uY + 414, mX, mY ) )
                return;
            if ( nPage[0] == -1 || nPage[1] == -1 )
            {
                mBASICUI->Insert1(221);
                return;
            }
            if ( mMYINFO->mUseAvatar.aKillOtherTribe < 50 )
            {
                mBASICUI->Insert1(871);
                return;
            }
            if ( uInv[1][0] == 2476 || uInv[1][0] == 2482 )
            {
                if ( mUTIL->ReturnIUValue(uInv[0][4]) >= 5 )
                {
                    mBASICUI->Insert1(1932);
                    return;
                }
            }
            else
            {
                if ( uInv[1][0] != 2477 )
                {
                    mBASICUI->Insert1(1916);
                    return;
                }
                if ( !mUTIL->ReturnIMValue(uInv[0][4]) )
                {
                    mBASICUI->Insert1(2679);
                    return;
                }
            }
            if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
            {
               mTRANSFER->T_MAKE_ITEM137_SEND(nPage[0], nIndex[0], nPage[1], nIndex[1]);
                mMYINFO->mCheckSendItemPacket = 1;
                mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
            }
        }
        else
        {
            if ( bIsClick[2] )
            {
                bIsClick[2] = 0;
                if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4131], uX + 68, uY + 80, mX, mY ) )
                    return;
                bIsClick[3] = !bIsClick[3];
            }
            if ( bIsClick[4] )
            {
                bIsClick[4] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX - 244, uY + 6, mX, mY ) )
                    bIsClick[3] = 0;
            }
        }
    }
}

void NPCUI::Draw_072( int mX, int mY )
{
    ITEM_INFO *v8;
    char tString[1000];

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3456]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[4129], uX, uY);
    if ( nPage[0] != -1 )
    {
        v8 = mITEM->Search(uInv[0][0]);
        if ( v8 )
        {
            if ( v8->iSort == 7 || v8->iSort == 11 )
                Img2::Display(v8->iDataNumber2D - 1, uX + 167, uY + 225);
            else
                Img2::Display(v8->iDataNumber2D - 1, uX + 154, uY + 212);
        }
    }
    if ( nPage[1] != -1 )
    {
        v8 = mITEM->Search(uInv[1][0]);
        if ( v8 )
        {
            Img2::Display(v8->iDataNumber2D - 1, uX + 22, uY + 212);
        }
    }
    if ( nPage[1] != -1 && mITEM->Search(uInv[1][0]) )
    {
        sprintf(tString, "%s : %d %s", mMESSAGE->Return(215), 50, mMESSAGE->Return(1415));
        mUTIL->DrawFont2D(tString, uX + 15, uY + 415, 21);
    }
    if ( bIsClick[0] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
    if ( bIsClick[1] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[611], uX + 171, uY + 414);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[610], uX + 171, uY + 414, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[610], uX + 171, uY + 414);
    }
    if ( bIsClick[2] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[4132], uX + 68, uY + 80);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4131], uX + 68, uY + 80, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[4131], uX + 68, uY + 80);
    }
    if ( bIsClick[3] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[4133], uX - 252, uY);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX - 244, uY + 6);
    }
}

void NPCUI::DrawForRollover_072( int mX, int mY )
{
    int v4;

    if ( !mINVENUI->DrawForRollover( mX, mY ) )
    {
        v4 = Get072Index1( mX, mY);
        if ( v4 != -1 )
            mINVENUI->IsFindItem( mX, mY, uInv[v4][0], 0, uInv[v4][4], 1, uInv[v4][6], uInv[v4][7], uInv[v4][8], 0 , 0, 0, 0, 0, 0);
    }
}

int NPCUI::Get072Index1( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 72 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4129]);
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

int NPCUI::Get072Index2( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 72 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4129]);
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

void NPCUI::RButtonDown_072( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4129]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4129], uX, uY, mX, mY ) )
    {
        v5 = Get072Index1( mX, mY);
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

#pragma endregion NPC072
