#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC042
//destroy item
void NPCUI::Init_042( void )
{
    NPCUI_INIT(42);
}

void NPCUI::LButtonDown_042( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3142]);
    if (mINVENUI->LBUTTONDOWN(mX, mY))
        return;

    v5 = GetDestroyIndex1(mX, mY);
    if (v5 != -1)
    {
        GSOUND::PlayClick();
        mCHOICEUI->Set(8, nPage[0] + 100 * v5, nIndex[0], uInv[0][0], uInv[0][1], uInv[0][2], uInv[0][3], uInv[0][4], uInv[0][5], 0, 0, 0);
        return;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[908], uX + 172, uY + 414, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[1] = 1;
    }
}

void NPCUI::LButtonUp_042( int mX, int mY )
{
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3142]);
    if (mINVENUI->LBUTTONUP(mX, mY))
        return;

    if (bIsClick[0])
    {
        bIsClick[0] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY))
            OffForClickNPC();
    }
    else if (bIsClick[1])
    {
        bIsClick[1] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[908], uX + 172, uY + 414, mX, mY))
        {
            if (nPage[0] == -1)
            {
                mBASICUI->Insert1(221);
                return;
            }
            if (mMYINFO->mUseAvatar.aMoney > 1990000000)
            {
                mBASICUI->Insert1(101);
                return;
            }
            if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
            {
                mTRANSFER->T_DESTROY_ITEM_SEND(nPage[0], nIndex[0]);
                mMYINFO->mCheckSendItemPacket = 1;
                mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
            }
        }
    }
}

void NPCUI::Draw_042( int mX, int mY )
{
    ITEM_INFO *v6;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3142]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3142], uX, uY);
    if ( nPage[0] != -1 )
    {
        v6 = mITEM->Search(uInv[0][0]);
        if ( v6 )
        {
            if ( v6->iSort == 7 || v6->iSort == 11 )
                Img2::Display(v6->iDataNumber2D - 1, uX + 101, uY + 307);
            else
                Img2::Display(v6->iDataNumber2D - 1, uX + 88, uY + 294);
        }
    }
    if ( bIsClick[0] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
    if ( bIsClick[1] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[910], uX + 172, uY + 414);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[908], uX + 172, uY + 414, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[909], uX + 172, uY + 414);
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[908], uX + 172, uY + 414);
    }
}

void NPCUI::DrawForRollover_042( int mX, int mY )
{
    if ( !mINVENUI->DrawForRollover( mX, mY) && NPCUI::GetDestroyIndex1( mX, mY) != -1 )
        mINVENUI->IsFindItem( mX, mY, uInv[0][0], 0, uInv[0][4], 1, uInv[0][6], uInv[0][7], uInv[0][8], 0 , 0, 0, 0, 0, 0);
}

int NPCUI::GetDestroyIndex1( int mX, int mY )
{
    if ( !mActive || nWorkIdx != 42 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3142]);
    if ( mX <= uX + 88 || mX >= uX + 138 || mY <= uY + 294 || mY >= uY + 344 )
        return -1;
    if ( nPage[0] == -1 )
        return -1;
    return 0;
}

int NPCUI::GetDestroyIndex2( int mX, int mY )
{
    if (!mActive || nWorkIdx != 42)
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3142]);
    if (mX <= uX + 88 || mX >= uX + 138 || mY <= uY + 294 || mY >= uY + 344)
        return -1;
    if (nPage[0] == -1)
        return 0;
    return -1;
}

void NPCUI::RButtonDown_042( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3142]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3142], uX, uY, mX, mY ) )
    {
        v5 = GetDestroyIndex1( mX, mY);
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

#pragma endregion NPC042
