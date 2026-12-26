#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC067
/// <summary>
/// item add ability
/// </summary>
/// <param name=""></param>
void NPCUI::Init_067( void )
{
    NPCUI_INIT(67);
}

void NPCUI::LButtonDown_067( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3996]);
    if (mINVENUI->LBUTTONDOWN(mX, mY))
        return;

    v5 = Get067Index1(mX, mY);
    if (v5 != -1)
    {
        GSOUND::PlayClick();
        if (v5)
            mCHOICEUI->Set(9, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
        else
            mCHOICEUI->Set(8, nPage[0], nIndex[0], uInv[0][0], uInv[0][1], uInv[0][2], uInv[0][3], uInv[0][4], uInv[0][5], 0, 0, 0);
        return;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3997], uX + 8, uY + 6, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
        return;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[726], uX + 171, uY + 414, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[1] = 1;
        return;
    }
}

void NPCUI::LButtonUp_067( int mX, int mY )
{
    ITEM_INFO *v13;
    ITEM_INFO *v14;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3996]);
    if (mINVENUI->LBUTTONUP(mX, mY))
        return;

    if (bIsClick[0])
    {
        bIsClick[0] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY))
            OffForClickNPC();
        return;
    }
    if (bIsClick[1])
    {
        bIsClick[1] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3997], uX + 171, uY + 414, mX, mY))
            return;
        if (nPage[0] == -1 || nPage[1] == -1)
        {
            mBASICUI->Insert1(221);
            return;
        }
        if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
        {
            v14 = mITEM->Search(uInv[0][0]);
            v13 = mITEM->Search(uInv[1][0]);
            if (!v14 || !v13)
                goto LABEL_36;
            if (v14->iSort == 28)
            {
                if (v14->iIndex != 2253 && v14->iIndex != 2254 && v14->iIndex != 2261 && v14->iIndex != 2262 && v14->iIndex != 2300 && v14->iIndex != 2301 && (v13->iIndex == 2155 || v13->iIndex == 2156 || v13->iIndex == 2157 || v13->iIndex == 2190 || v13->iIndex == 2324 || v13->iIndex == 2325))
                    goto LABEL_44;
            }
            else if (v14->iSort == 29)
            {
                if (v13->iIndex == 2150 || v13->iIndex == 1878)
                {
                    if (mMYINFO->mUseAvatar.aKillOtherTribe < 100)
                    {
                        mBASICUI->Insert1(1414);
                        return;
                    }
                    if (mUTIL->ReturnIUValue(uInv[0][4]) > 0)
                        goto LABEL_36;
                LABEL_44:
                    mTRANSFER->T_ADD_ABILITY_SEND(nPage[0], nIndex[0], nPage[1], nIndex[1]);
                    mMYINFO->mCheckSendItemPacket = 1;
                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    return;
                }
                if (v13->iIndex == 2447)
                {
                    if (!mUTIL->ReturnIUValue(uInv[0][4]))
                    {
                        mBASICUI->Insert1(728);
                        return;
                    }
                    goto LABEL_44;
                }
            }
        LABEL_36:
            mBASICUI->Insert1(2519);
            return;
        }
    }
}

void NPCUI::Draw_067( int mX, int mY )
{
    ITEM_INFO *v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3996]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3996], uX, uY);
    if ( nPage[0] != -1 )
    {
        v5 = mITEM->Search(uInv[0][0]);
        if ( v5 )
            Img2::Display(v5->iDataNumber2D - 1, uX + 154, uY + 212);
    }
    if ( nPage[1] != -1 )
    {
        v5 = mITEM->Search(uInv[1][0]);
        if ( v5 )
            Img2::Display(v5->iDataNumber2D - 1, uX + 22, uY + 212);
    }
    if ( bIsClick[0] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
    if ( bIsClick[1] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3998], uX + 171, uY + 414);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3997], uX + 171, uY + 414, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3997], uX + 171, uY + 414);
    }
}

void NPCUI::DrawForRollover_067( int mX, int mY )
{
    int v4;

    if ( !mINVENUI->DrawForRollover( mX, mY ) )
    {
        v4 = Get067Index1( mX, mY);
        if ( v4 != -1 )
            mINVENUI->IsFindItem( mX, mY, uInv[v4][0], 0, uInv[v4][4], 1, uInv[v4][6], uInv[v4][7], uInv[v4][8], 0, 0, 0, 0, 0, 0);
    }
}

void NPCUI::RButtonDown_067( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3996]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3996], uX, uY, mX, mY ) )
    {
        v5 = Get067Index1( mX, mY);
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

int NPCUI::Get067Index1( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 67 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3996]);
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

int NPCUI::Get067Index2( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 67 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3996]);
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


#pragma endregion NPC067
