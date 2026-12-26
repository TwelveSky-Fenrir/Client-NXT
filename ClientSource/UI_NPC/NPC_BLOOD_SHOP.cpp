#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#pragma region NPC074
//blood shop
#define NEW_BLOOD_SHOP
void NPCUI::Init_074( void )
{
    if ( !mNeedBloodShopInfo )
    {
        mTRANSFER->T_DEMAND_BLOOD_MARK_SEND();
        #ifndef NEW_BLOOD_SHOP
        mNeedBloodShopInfo = 1;
        #endif
    }
    mUI->OffAllSubUI(1);
    mActive = 1;
    nPage[0] = -1;
    nPage[1] = -1;
    nPage[2] = -1;
    nPage[3] = -1;
    nPage[5] = -1;
    nIndex[0] = -1;
    mCurPageBloodIndex = 0;
    mSelectBloodIndex = -1;
    NPCUI_INIT(74);
}

void NPCUI::LButtonDown_074( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4141]);
    if ( !mINVENUI->LBUTTONDOWN( mX, mY ) )
    {
        v5 = mNPCUI->GetBloodMarkIndex( mX, mY);
        if ( v5 == -1 )
        {
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 7, uY + 7, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[0] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 152, uY + 411, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[1] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 250, uY + 411, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[2] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1338], uX + 361, uY + 411, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[3] = 1;
            }
        }
        else if ( v5 != mSelectBloodIndex )
        {
            GSOUND::PlayClick();
            mSelectBloodIndex = v5;
        }
    }
}

void NPCUI::LButtonUp_074( int mX, int mY )
{
    int tIndex;
    int tY;
    int tPage;
    int tX;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4141]);
    if (mINVENUI->LBUTTONUP(mX, mY))
        return;

    if (bIsClick[0])
    {
        bIsClick[0] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 7, uY + 7, mX, mY))
            mNPCUI->OffForClickNPC();
    }
    else if (bIsClick[1])
    {
        bIsClick[1] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 152, uY + 411, mX, mY) && mCurPageBloodIndex > 0)
        {
            --mCurPageBloodIndex;
            mSelectBloodIndex = -1;
        }
    }
    else if (bIsClick[2])
    {
        bIsClick[2] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 250, uY + 411, mX, mY) && mCurPageBloodIndex < mMaxPageBloodIndex && mCurPageBloodIndex <= 3)
        {
            ++mCurPageBloodIndex;
            mSelectBloodIndex = -1;
        }
    }
    else if (bIsClick[3])
    {
        bIsClick[3] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1338], uX + 361, uY + 411, mX, mY))
        {
            if (mSelectBloodIndex == -1 || mSelectBloodIndex < 0 || unk1A < mSelectBloodIndex)
            {
                mBASICUI->Insert1(1324);
            }
            else if (mMYINFO->mUseAvatar.aBloodCoin >= mBloodShopData[mSelectBloodIndex].aPrice)
            {
                mINVENUI->PutInventory1(-1, -1, mBloodShopData[mSelectBloodIndex].aItemID, mBloodShopData[mSelectBloodIndex].aQuantity, &tPage, &tIndex, &tX, &tY, -1);
                if (tPage == -1)
                {
                    mBASICUI->Insert1(117);
                }
                else
                {
                    mCBOXUI->Set(90, 687, aEmptyChar);
                }
            }
            else
            {
                mBASICUI->Insert1(2705);
            }
        }
    }
}

void NPCUI::Draw_074( int mX, int mY )
{
    ITEM_INFO *v26;
    char tString[1000];
    int i;
    int tMoneyColor;
    char tMoneyString[128];
    int tPosX, tPosY;
    int curIndex;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4141]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[4141], uX, uY);
    mUTIL->ChangeMoneyToString(mMYINFO->mUseAvatar.aBloodCoin, tString, &tMoneyColor);
    tPosY = uY + 14;
    tPosX = uX + 394;
    tPosX = tPosX - mUTIL->ReturnStringLength(tString);
    mUTIL->DrawFont2D(tString, tPosX, tPosY, 3);
    for ( i = 0; i < 10; ++i )
    {
        curIndex = i + (10 * mCurPageBloodIndex);
        if ( mBloodShopData[curIndex].aItemID > 0 )
        {
            v26 = mITEM->Search( mBloodShopData[curIndex].aItemID );
            if ( v26 )
            {
                if ( v26->iSort == 2 || v26->iSort == 7 || v26->iSort == 11 )
                    Img2::Display(v26->iDataNumber2D - 1, uX + 195 * (i / 5) + 41, uY + 69 * (i % 5) + 67);
                else
                    Img2::Display(v26->iDataNumber2D - 1, uX + 195 * (i / 5) + 28, uY + 69 * (i % 5) + 54);
                if ( v26->iSort == 2 || v26->iSort == 99 && mBloodShopData[curIndex].aQuantity > 0 )
                {
                    sprintf(tString, "%d", mBloodShopData[curIndex].aQuantity);
                    mUTIL->DrawFont2D(tString, uX + 195 * (i / 5) + 55, uY + 69 * (i % 5) + 81, 1);
                }
                if ( i + 10 * mCurPageBloodIndex == mSelectBloodIndex )
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2627], uX + 195 * (i / 5) + 28, uY + 69 * (i % 5) + 54);

                switch (v26->iEquipInfo[0])
                {
                case 1:
                case 2:
                case 3:
                case 4:
                    strcpy(tString, mMESSAGE->Return(584 + v26->iEquipInfo[0]));
                    break;
                }

                tPosY = uY + 69 * (i % 5) + 57;
                tPosX = uX + 195 * (i / 5) + 144;
                tPosX = tPosX - mUTIL->ReturnStringLength(tString) / 2;
                mUTIL->DrawFont2D(tString, tPosX, tPosY, 1);
                strcpy(tString, v26->iName);
                tPosY = uY + 69 * (i % 5) + 73;
                tPosX = uX + 195 * (i / 5) + 144;
                tPosX = tPosX - mUTIL->ReturnStringLength(tString) / 2;
                mUTIL->DrawFont2D(tString, tPosX, tPosY, 1);
                mUTIL->ChangeMoneyToString(mBloodShopData[curIndex].aPrice, tMoneyString, &tMoneyColor);
                sprintf(tString, "%s %s", tMoneyString, mMESSAGE->Return(2706));
                tPosY = uY + 69 * (i % 5) + 89;
                tPosX = uX + 195 * (i / 5) + 144;
                tPosX = tPosX - mUTIL->ReturnStringLength(tString) / 2;
                mUTIL->DrawFont2D(tString, tPosX, tPosY, 3);
            }
        }
    }
    sprintf( tString, "%d / %d", mCurPageBloodIndex + 1, mMaxPageBloodIndex );// + 1);
    tPosY = uY + 414;
    tPosX = (uX + 210) - mUTIL->ReturnStringLength(tString) / 2;
    mUTIL->DrawFont2D(tString, tPosX, tPosY, 1);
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

void NPCUI::DrawForRollover_074( int mX, int mY )
{
    int v4;

    if ( !mINVENUI->DrawForRollover( mX, mY ) )
    {
        v4 = mNPCUI->GetBloodMarkIndex( mX, mY );
        if ( v4 != -1 )
            mINVENUI->IsFindItem( mX, mY, mBloodShopData[v4].aItemID, mBloodShopData[v4].aQuantity, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    }
}

int NPCUI::GetBloodMarkIndex( int mX, int mY )
{
    int i;
    int v7;

    if ( !mActive || nWorkIdx != 74 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4141]);
    for ( i = 0; i < 10 && (mX < uX + 195 * (i / 5) + 28 || mX > uX + 195 * (i / 5) + 78 || mY < uY + 69 * (i % 5) + 54 || mY > uY + 69 * (i % 5) + 104); ++i )
        ;
    v7 = i + 10 * mCurPageBloodIndex;
    if ( v7 >= 10 * (mCurPageBloodIndex + 1) )
        return -1;
    if ( mBloodShopData[v7].aItemID <= 0 )
        return -1;
    return v7;
}

#pragma endregion NPC074
