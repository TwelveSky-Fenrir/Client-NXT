#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#include "function.h"

#pragma region NPC069
//ultimate refine
void NPCUI::Init_069( void )
{
    NPCUI_INIT(69);
}

void NPCUI::LButtonDown_069( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4025]);
    if (mINVENUI->LBUTTONDOWN(mX, mY))
        return;

    v5 = Get069Index1(mX, mY);
    if (v5 != -1)
    {
        GSOUND::PlayClick();
        if (v5)
            mCHOICEUI->Set(9, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
        else
            mCHOICEUI->Set(8, nPage[0], nIndex[0], uInv[0][0], uInv[0][1], uInv[0][2], uInv[0][3], uInv[0][4], uInv[0][5], 0, 0, 0);
        return;
    }

    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY))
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
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4131], uX + 68, uY + 80, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[2] = 1;
        return;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX - 244, uY + 6, mX, mY))
    {
        GSOUND::Play(&mGDATA->mSOUND_05[4], 0, 100, 1);
        bIsClick[4] = 1;
        return;
    }
}

int m1M = 1000000;
void NPCUI::LButtonUp_069( int mX, int mY )
{
    ITEM_INFO *v28;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4025]);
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
        if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[726], uX + 171, uY + 414, mX, mY))
        {
            if (nPage[0] == -1 || nPage[1] == -1)
            {
                mBASICUI->Insert1(221);
                return;
            }
            if (mMYINFO->mUseAvatar.aMoney < GetDiscountForPremium(m1M, mMYINFO->mLoginPremium, &mMYINFO->mUseAvatar))
            {
                mBASICUI->Insert1(214);
                return;
            }
            v28 = mITEM->Search(uInv[0][0]);
            if (!v28)
            {
                mBASICUI->Insert1(2565);
                return;
            }
            if (mUTIL->ReturnItemSort(uInv[0][0]) == 1)
            {
                switch (uInv[1][0])
                {
                case 2332:
                case 2383:
                case 1831:
                case 1832:
                    if (mUTIL->ReturnISValue(uInv[0][4]) >= 16)
                    {
                        mBASICUI->Insert1(220);
                        return;
                    }
                LABEL_57:
                    mCBOXUI->Set(88, 808, aEmptyChar);
                    return;
                case 2150:
                case 1878:
                    if (mUTIL->ReturnIUValue(uInv[0][4]) > 0)
                    {
                        mBASICUI->Insert1(2668);
                        return;
                    }
                    goto LABEL_71;
                case 2477:
                    if (mUTIL->ReturnIUValue(uInv[0][4]))
                    {
                    LABEL_71:
                        mTRANSFER->T_MAKE_ITEM134_SEND(nPage[0], nIndex[0], nPage[1], nIndex[1]);
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                        return;
                    }
                    mBASICUI->Insert1(2679);
                    return;
                }
            }
            else if (v28->iSort == 6 && v28->iType == 5)
            {
                if (uInv[1][0] == 2373 || uInv[1][0] == 2400)
                {
                    if (mUTIL->ReturnIZValue(uInv[0][4]) > 0)
                    {
                        mBASICUI->Insert1(2625);
                        return;
                    }
                    goto LABEL_71;
                }
                if (uInv[1][0] == 2374 || uInv[1][0] == 2375)
                {
                    if (!uInv[0][4])
                    {
                        mBASICUI->Insert1(2635);
                        return;
                    }
                    goto LABEL_71;
                }
            }
            else if (mUTIL->ReturnItemSort(uInv[0][0]) == 4)
            {
                if (uInv[1][0] == 2332 || uInv[1][0] == 2383 || uInv[1][0] == 1831 || uInv[1][0] == 1832)
                {
                    if (mUTIL->ReturnISValue(uInv[0][4]) >= 16)
                    {
                        mBASICUI->Insert1(220);
                        return;
                    }
                    goto LABEL_57;
                }
            }
            else
            {
                if (mUTIL->ReturnItemSort(uInv[0][0]) != 5 && mUTIL->ReturnItemSort(uInv[0][0]) != 6)
                {
                    mBASICUI->Insert1(2565);
                    return;
                }
                if (uInv[1][0] == 2150 || uInv[1][0] == 1878)
                {
                    if (mUTIL->ReturnIZValue(uInv[0][4]) > 0)
                    {
                        mBASICUI->Insert1(2255);
                        return;
                    }
                    goto LABEL_71;
                }
                if (uInv[1][0] == 2477)
                {
                    if (mUTIL->ReturnISValue(uInv[0][4]))
                    {
                        mCBOXUI->Set(88, mMESSAGE->Return(2207), mMESSAGE->Return(2573));
                        return;
                    }
                    mBASICUI->Insert1(2679);
                    return;
                }
            }
            mBASICUI->Insert1(2507);
            return;
        }
        return;
    }
    if (bIsClick[2])
    {
        bIsClick[2] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4131], uX + 68, uY + 80, mX, mY))
            return;
        bIsClick[3] = !bIsClick[3];
    }
    if (bIsClick[4])
    {
        bIsClick[4] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX - 244, uY + 6, mX, mY))
            bIsClick[3] = 0;
    }
}

void NPCUI::Draw_069( int mX, int mY )
{
    ITEM_INFO *v8;
    char tString[1000];

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4025]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[4025], uX, uY);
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
        sprintf(tString, "%s : %d %s", mMESSAGE->Return(215), GetDiscountForPremium( m1M, mMYINFO->mLoginPremium, &mMYINFO->mUseAvatar ), mMESSAGE->Return(216));
        mUTIL->DrawFont2D(tString, uX + 15, uY + 415, 21);
    }
    if ( bIsClick[0] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
    if ( bIsClick[1] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[727], uX + 171, uY + 414);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[726], uX + 171, uY + 414, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[726], uX + 171, uY + 414);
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
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[4134], uX - 252, uY);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX - 244, uY + 6);
    }
}

void NPCUI::DrawForRollover_069( int mX, int mY )
{
    int v4;

    if ( !mINVENUI->DrawForRollover( mX, mY ) )
    {
        v4 = Get069Index1( mX, mY);
        if ( v4 != -1 )
            mINVENUI->IsFindItem( mX, mY, uInv[v4][0], 0, uInv[v4][4], 1, uInv[v4][6], uInv[v4][7], uInv[v4][8], 0 , 0, 0, 0, 0, 0);
    }
}

void NPCUI::RButtonDown_069( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4025]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4025], uX, uY, mX, mY ) )
    {
        v5 = Get069Index1( mX, mY);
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

int NPCUI::Get069Index1( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 69 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4025]);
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

int NPCUI::Get069Index2( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 69 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4025]);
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

#pragma endregion NPC069
