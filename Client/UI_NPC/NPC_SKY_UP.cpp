#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#include "function.h"


#pragma region NPC051
//set v1 to v2
void NPCUI::Init_051( void )
{
    NPCUI_INIT(51);
}

void NPCUI::LButtonDown_051( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3247]);
    if (mINVENUI->LBUTTONDOWN(mX, mY))
        return;
    v5 = mNPCUI->GetSkyImproveIndex1(mX, mY);
    if (v5 == -1)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[0] = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3248], uX + 171, uY + 414, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[1] = 1;
        }
    }
    else
    {
        GSOUND::PlayClick();
        if (v5)
            mCHOICEUI->Set(9, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
        else
            mCHOICEUI->Set(8, nPage[0], nIndex[0], uInv[0][0], uInv[0][1], uInv[0][2], uInv[0][3], uInv[0][4], uInv[0][5], 0, 0, 0);
    }
}

static int m50M = 50000000;
void NPCUI::LButtonUp_051( int mX, int mY )
{
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[725]);
    if ( mINVENUI->LBUTTONUP( mX, mY ) )
        return;
    if (bIsClick[0])
    {
        bIsClick[0] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY))
            mNPCUI->OffForClickNPC();
    }
    else if (bIsClick[1])
    {
        bIsClick[1] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3248], uX + 171, uY + 414, mX, mY))
        {
            if (nPage[0] == -1 || nPage[1] == -1)
            {
                mBASICUI->Insert1(221);
                return;
            }
            if (mMYINFO->mUseAvatar.aMoney < GetDiscountForPremium(m50M, mMYINFO->mLoginPremium, &mMYINFO->mUseAvatar))
            {
                mBASICUI->Insert1(214);
                return;
            }
            if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
            {
                mTRANSFER->T_SKY_UP_ITEM_SEND(nPage[0], nIndex[0], nPage[1], nIndex[1]);
                mMYINFO->mCheckSendItemPacket = 1;
                mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
            }
        }
    }
}

void NPCUI::Draw_051( int mX, int mY )
{
    ITEM_INFO *v8;
    char tString[1000];

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3247]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3247], uX, uY);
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

            #ifdef USE_MATS_999
            if (v8->iSort == 99)
            {
                sprintf(tString, "%d", uInv[1][3]);
                mUTIL->DrawFont2D(tString, uX + 22 + 27, uY + 212 + 35, 1);
            }
            #endif

            sprintf(tString, "%s : %d %s", mMESSAGE->Return(215), GetDiscountForPremium( m50M, mMYINFO->mLoginPremium, &mMYINFO->mUseAvatar ), mMESSAGE->Return(216));
            mUTIL->DrawFont2D(tString, uX + 15, uY + 415, 21);
        }
    }
    if ( bIsClick[0] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
    if ( bIsClick[1] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3250], uX + 171, uY + 414);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3248], uX + 171, uY + 414, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3249], uX + 171, uY + 414);
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3248], uX + 171, uY + 414);
    }
}

void NPCUI::DrawForRollover_051( int mX, int mY )
{
    int v4;

    if ( !mINVENUI->DrawForRollover( mX, mY ) )
    {
        v4 = mNPCUI->GetSkyImproveIndex1( mX, mY);
        if ( v4 != -1 )
            mINVENUI->IsFindItem( mX, mY, uInv[v4][0], 0, uInv[v4][4], 1, uInv[v4][6], uInv[v4][7], uInv[v4][8], 0 , 0, 0, 0, 0, 0);
    }
}

int NPCUI::GetSkyImproveIndex1( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 51 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3247]);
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

int NPCUI::GetSkyImproveIndex2( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 51 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3247]);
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

void NPCUI::RButtonDown_051( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3247]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3247], uX, uY, mX, mY ) )
    {
        v5 = mNPCUI->GetSkyImproveIndex1( mX, mY);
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

#pragma endregion NPC051
