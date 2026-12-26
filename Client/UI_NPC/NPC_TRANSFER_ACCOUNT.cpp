#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#pragma region NPC073
//transfer account
void NPCUI::Init_073( void )
{
    NPCUI_INIT(73);
}

void NPCUI::LButtonDown_073( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4145]);
    if (mINVENUI->LBUTTONDOWN(mX, mY))
        return;

    v5 = Get073Index1(mX, mY);
    if (v5 != -1)
    {
        GSOUND::PlayClick();
        switch (v5)
        {
        case 0:
            mCHOICEUI->Set(8, nPage[0], nIndex[0], uInv[0][0], uInv[0][1], uInv[0][2], uInv[0][3], uInv[0][4], uInv[0][5], 0, 0, 0);
            break;
        case 1:
            mCHOICEUI->Set(9, nPage[1] + 100, nIndex[1], uInv[1][0], uInv[1][1], uInv[1][2], uInv[1][3], uInv[1][4], uInv[1][5], 0, 0, 0);
            break;
        case 2:
            mCHOICEUI->Set(16, nPage[2] + 200, nIndex[2], uInv[2][0], uInv[2][1], uInv[2][2], uInv[2][3], uInv[2][4], uInv[2][5], 0, 0, 0);
            break;
        case 3:
            mCHOICEUI->Set(17, nPage[3] + 300, nIndex[3], uInv[3][0], uInv[3][1], uInv[3][2], uInv[3][3], uInv[3][4], uInv[3][5], 0, 0, 0);
            break;
        case 4:
            mCHOICEUI->Set(30, nPage[4] + 400, nIndex[4], uInv[4][0], uInv[4][1], uInv[4][2], uInv[4][3], uInv[4][4], uInv[4][5], 0, 0, 0);
            break;
        case 5:
            mCHOICEUI->Set(31, nPage[5] + 500, nIndex[5], uInv[5][0], uInv[5][1], uInv[5][2], uInv[5][3], uInv[5][4], uInv[5][5], 0, 0, 0);
            break;
        }
        return;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
        return;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4146], uX + 171, uY + 414, mX, mY))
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

void NPCUI::LButtonUp_073( int mX, int mY )
{
    int i;
    int v16;
    int v17;
    int v18;
    int a2;
    int v20;
    int v21;
    int v22;
    int v23;
    int v24;
    int v25;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4145]);
    if ( !mINVENUI->LBUTTONUP( mX, mY ) )
    {
        if ( bIsClick[0] )
        {
            bIsClick[0] = 0;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY ) )
                OffForClickNPC();
            return;
        }
        if ( bIsClick[1] )
        {
            bIsClick[1] = 0;
            if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4146], uX + 171, uY + 414, mX, mY ) )
                return;
            if ( nPage[0] == -1 || nPage[1] == -1 || nPage[2] == -1 )
            {
                mBASICUI->Insert1(221);
                return;
            }
            a2 = 0;
            for ( i = 2; i < 6; ++i )
            {
                if ( nPage[i] != -1 )
                {
                    ++a2;
                    if ( uInv[i][0] != 2373 && uInv[i][0] != 2400 )
                    {
                        mBASICUI->Insert1(2507);
                        return;
                    }
                }
            }
            v25 = mUTIL->ReturnISValue(uInv[0][4]);
            v20 = mUTIL->ReturnIUValue(uInv[0][4]);
            v18 = mUTIL->ReturnIMValue(uInv[0][4]);
            v16 = mUTIL->ReturnIZValue(uInv[0][4]);
            v23 = mUTIL->ReturnISValue(uInv[1][4]);
            v17 = mUTIL->ReturnIUValue(uInv[1][4]);
            v21 = mUTIL->ReturnIMValue(uInv[1][4]);
            v22 = mUTIL->ReturnIZValue(uInv[1][4]);
            v24 = v23 > 0;
            if ( v17 > 0 )
                ++v24;
            if ( v21 > 0 )
                ++v24;
            if ( v22 > 0 )
                ++v24;
            switch ( a2 )
            {
                case 1:
                    if ( !v23 )
                    {
LABEL_47:
                        mBASICUI->Insert1(153);
                        return;
                    }
                    if ( v24 < 1 )
                    {
LABEL_49:
                        mBASICUI->Insert1(2704);
                        return;
                    }
                    break;
                case 2:
                    if ( !v23 && !v17 )
                        goto LABEL_47;
                    if ( v24 < 2 )
                        goto LABEL_49;
                    break;
                case 3:
                    if ( !v23 && !v17 && !v21 )
                        goto LABEL_47;
                    if ( v24 < 3 )
                        goto LABEL_49;
                    break;
                case 4:
                    if ( !v23 && !v17 && !v21 && !v22 )
                        goto LABEL_47;
                    if ( v24 < 4 )
                        goto LABEL_49;
                    break;
            }
            if ( v25 || v20 || v18 || v16 )
            {
                mCBOXUI->Set(89, mMESSAGE->Return(2691), mMESSAGE->Return(2692));
            }
            else if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
            {
                mTRANSFER->T_MAKE_ITEM138_SEND(a2, nPage[0], nIndex[0], nPage[1], nIndex[1], nPage[2], nIndex[2], nPage[3], nIndex[3], nPage[4], nIndex[4], nPage[5], nIndex[5]);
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

void NPCUI::Draw_073( int mX, int mY )
{
    ITEM_INFO *v7;
    int i;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4145]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[4145], uX, uY);
    if ( nPage[0] != -1 )
    {
        v7 = mITEM->Search(uInv[0][0]);
        if ( v7 )
        {
            if ( v7->iSort == 7 || v7->iSort == 11 )
                Img2::Display(v7->iDataNumber2D - 1, uX + 167, uY + 225);
            else
                Img2::Display(v7->iDataNumber2D - 1, uX + 154, uY + 212);
        }
    }
    if ( nPage[1] != -1 )
    {
        v7 = mITEM->Search(uInv[1][0]);
        if ( v7 )
            Img2::Display(v7->iDataNumber2D - 1, uX + 22, uY + 212);
    }
    for ( i = 2; i < 6; ++i )
    {
        if ( nPage[i] != -1 )
        {
            v7 = mITEM->Search(uInv[i][0]);
            if ( v7 )
            {
                if ( v7->iSort == 7 || v7->iSort == 11 )
                    Img2::Display(v7->iDataNumber2D - 1, uX + 52 * (i - 2) + 24, uY + 340);
                else
                    Img2::Display(v7->iDataNumber2D - 1, uX + 52 * (i - 2) + 11, uY + 327);
            }
        }
    }
    if ( bIsClick[0] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
    if ( bIsClick[1] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[4147], uX + 171, uY + 414);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4146], uX + 171, uY + 414, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[4146], uX + 171, uY + 414);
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
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[4151], uX - 252, uY);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX - 244, uY + 6);
    }
}

void NPCUI::DrawForRollover_073( int mX, int mY )
{
    int v4;

    if ( !mINVENUI->DrawForRollover( mX, mY ) )
    {
        v4 = Get073Index1( mX, mY);
        if ( v4 != -1 )
            mINVENUI->IsFindItem( mX, mY, uInv[v4][0], 0, uInv[v4][4], 1, uInv[v4][6], uInv[v4][7], uInv[v4][8], 0 , 0, 0, 0, 0, 0);
    }
}

void NPCUI::RButtonDown_073( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4145]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4145], uX, uY, mX, mY ) )
    {
        v5 = Get073Index1( mX, mY);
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

int NPCUI::Get073Index1( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 73 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4145]);
    if ( mX <= uX + 154 || mX >= uX + 204 || mY <= uY + 212 || mY >= uY + 262 )
    {
        if ( mX <= uX + 22 || mX >= uX + 72 || mY <= uY + 212 || mY >= uY + 262 )
        {
            if ( mX <= uX + 11 || mX >= uX + 61 || mY <= uY + 327 || mY >= uY + 377 )
            {
                if ( mX <= uX + 63 || mX >= uX + 113 || mY <= uY + 327 || mY >= uY + 377 )
                {
                    if ( mX <= uX + 115 || mX >= uX + 165 || mY <= uY + 327 || mY >= uY + 377 )
                    {
                        if ( mX <= uX + 167 || mX >= uX + 217 || mY <= uY + 327 || mY >= uY + 377 )
                        {
                            result = -1;
                        }
                        else if ( nPage[5] == -1 )
                        {
                            result = -1;
                        }
                        else
                        {
                            result = 5;
                        }
                    }
                    else if ( nPage[4] == -1 )
                    {
                        result = -1;
                    }
                    else
                    {
                        result = 4;
                    }
                }
                else if ( nPage[3] == -1 )
                {
                    result = -1;
                }
                else
                {
                    result = 3;
                }
            }
            else if ( nPage[2] == -1 )
            {
                result = -1;
            }
            else
            {
                result = 2;
            }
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

int NPCUI::Get073Index2( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 73 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4145]);
    if ( mX <= uX + 154 || mX >= uX + 204 || mY <= uY + 212 || mY >= uY + 262 )
    {
        if ( mX <= uX + 22 || mX >= uX + 72 || mY <= uY + 212 || mY >= uY + 262 )
        {
            if ( mX <= uX + 11 || mX >= uX + 61 || mY <= uY + 327 || mY >= uY + 377 )
            {
                if ( mX <= uX + 63 || mX >= uX + 113 || mY <= uY + 327 || mY >= uY + 377 )
                {
                    if ( mX <= uX + 115 || mX >= uX + 165 || mY <= uY + 327 || mY >= uY + 377 )
                    {
                        if ( mX <= uX + 167 || mX >= uX + 217 || mY <= uY + 327 || mY >= uY + 377 )
                        {
                            result = -1;
                        }
                        else if ( nPage[5] == -1 )
                        {
                            result = 5;
                        }
                        else
                        {
                            result = -1;
                        }
                    }
                    else if ( nPage[4] == -1 )
                    {
                        result = 4;
                    }
                    else
                    {
                        result = -1;
                    }
                }
                else if ( nPage[3] == -1 )
                {
                    result = 3;
                }
                else
                {
                    result = -1;
                }
            }
            else if ( nPage[2] == -1 )
            {
                result = 2;
            }
            else
            {
                result = -1;
            }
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

#pragma endregion NPC073
