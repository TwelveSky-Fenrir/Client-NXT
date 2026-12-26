#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC019
void NPCUI::Init_019( void )
{
    NPCUI_INIT(19);
    unkD1 = 0;
}

void NPCUI::LButtonDown_019( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3334]);
    if ( !mINVENUI->LBUTTONDOWN( mX, mY ) )
    {
        v5 = GetSocketJewelDeleteIdx1( mX, mY);
        if ( v5 == -1 )
        {
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[0] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[908], uX + 171, uY + 414, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[1] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3339], uX + 19, uY + 364, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[2] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3339], uX + 60, uY + 364, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[3] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3339], uX + 101, uY + 364, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[4] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3339], uX + 142, uY + 364, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[5] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3339], uX + 183, uY + 364, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[6] = 1;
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

void NPCUI::LButtonUp_019( int mX, int mY )
{
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3334]);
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
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[908], uX + 171, uY + 414, mX, mY ) )
            {
                if ( nPage[0] == -1 || nPage[1] == -1 )
                {
                    mBASICUI->Insert1(221);
                }
                else
                {
                    int v9 = mUTIL->GetSocketNum(uInv[0][6]);
                    if ( unkD1 > 0 && unkD1 <= v9 )
                    {
                        if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                        {
                           mTRANSFER->T_SOCKET_SYSTEM_SEND(100 * unkD1 + 4, nPage[0] + 100 * nPage[1], nIndex[0] + 100 * nIndex[1]);
                            mMYINFO->mCheckSendItemPacket = 1;
                            mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                            unkD1 = 0;
                        }
                    }
                    else
                    {
                        mBASICUI->Insert1(1802);
                    }
                }
            }
        }
        else
        {
            int a4 = 0;
            int v11 = 0;
            int a6 = 0;
            int a7 = 0;
            int a8 = 0;
            mUTIL->GetSocketAbility(uInv[0][6], uInv[0][7], uInv[0][8], &a4, &v11, &a6, &a7, &a8);
            if ( bIsClick[2] )
            {
                bIsClick[2] = 0;
                if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3339], uX + 19, uY + 364, mX, mY) || a4 <= 0 )
                    return;
                unkD1 = 1;
            }
            if ( bIsClick[3] )
            {
                bIsClick[3] = 0;
                if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3339], uX + 60, uY + 364, mX, mY) || v11 <= 0 )
                    return;
                unkD1 = 2;
            }
            if ( bIsClick[4] )
            {
                bIsClick[4] = 0;
                if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3339], uX + 101, uY + 364, mX, mY) || a6 <= 0 )
                    return;
                unkD1 = 3;
            }
            if ( bIsClick[5] )
            {
                bIsClick[5] = 0;
                if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3339], uX + 142, uY + 364, mX, mY) || a7 <= 0 )
                    return;
                unkD1 = 4;
            }
            if ( bIsClick[6] )
            {
                bIsClick[6] = 0;
                if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3339], uX + 183, uY + 364, mX, mY ) || a8 <= 0 )
                    return;
                unkD1 = 5;
            }
        }
    }
}

void NPCUI::Draw_019( int mX, int mY )
{
    int i;
    int a4[5];
    ITEM_INFO *v10;
    int v12;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3334]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3334], uX, uY);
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
        }
    }
    if ( bIsClick[0] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
    if ( bIsClick[1] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[909], uX + 171, uY + 414);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[908], uX + 171, uY + 414, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[908], uX + 171, uY + 414);
    }
    if ( nPage[0] != -1 )
    {
        a4[0] = 0;
        a4[1] = 0;
        a4[2] = 0;
        a4[3] = 0;
        a4[4] = 0;
        mUTIL->GetSocketAbility(uInv[0][6], uInv[0][7], uInv[0][8], &a4[0], &a4[1], &a4[2], &a4[3], &a4[4]);
        for ( i = 0; i < 5; ++i )
        {
            if ( a4[i] > 0)
            {
                v12 = mUTIL->GetSocketImage(a4[i] / 1000, a4[i] % 1000);
                if ( bIsClick[i + 2] )
                {
                    if ( v12 > 0 )
                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[v12 + 37], uX + 41 * i + 19, uY + 364);
                    
                }
                else
                {
                    if ( v12 > 0 )
                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[v12], uX + 41 * i + 19, uY + 364);
                }
            }
        }
        if ( unkD1 > 0 && unkD1 <= 5 )
        {
            int z = unkD1-1;
            v12 = mUTIL->GetSocketImage(a4[z] / 1000, a4[z] % 1000);

            //old
            //if (v12 > 0)
            //    GIMAGE2D::Display(&mGDATA->mUI_MAIN[v12 + 14], uX + 41 * z + 19, uY + 364);

            if (v12 > 0)
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[v12 + 37], uX + 41 * z + 19, uY + 364);
        }
    }
}

void NPCUI::DrawForRollover_019( int mX, int mY )
{
    int i;
    int v16[5];
    int v17;
    int a1;
    char tString[1000];
    int a4;
    int a2a;
    int a3a;
    int hIndex;

    if ( !mINVENUI->DrawForRollover( mX, mY ) )
    {
        v17 = GetSocketJewelDeleteIdx1( mX, mY);
        if ( v17 != -1 )
            mINVENUI->IsFindItem( mX, mY, uInv[v17][0], 0, uInv[v17][4], 1, uInv[v17][6], uInv[v17][7], uInv[v17][8], 0 , 0, 0, 0, 0, 0);
        for ( i = 0; i < 5; ++i )
        {
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3339], uX + 41 * i + 19, uY + 364, mX, mY ) )
            {
                mUTIL->GetSocketAbility(uInv[0][6], uInv[0][7], uInv[0][8], v16, &v16[1], &v16[2], &v16[3], &v16[4]);
                a1 = v16[i] / 1000;
                a2a = v16[i] % 1000;
                if ( a1 == 1 )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[a2a + 3380], uX + 41 * i + 31, uY + 376);
                }
                else if ( a1 > 1 && a1 < 39 )
                {
                    hIndex = mINVENUI->GetSocketMessage1(a1, a2a, &a3a, &a4);
                    if ( hIndex > 0 )
                    {
                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[4106], uX + 41 * i + 31, uY + 376);
                        mUTIL->GetSocketType2(a1, a2a, &a3a, &a4);
                        if ( a4 )
                        {
                            if ( a3a > 0 )
                            {
                                sprintf(tString, mMESSAGE->Return(hIndex), a3a, a4);
                                mUTIL->DrawFont2D(tString, ((uX + 41 * i + 31) + 110) - mUTIL->ReturnStringLength(tString) / 2, (uY + 4 + 376), 3);
                            }
                        }
                        else
                        {
                            sprintf(tString, mMESSAGE->Return(hIndex), a3a);
                            mUTIL->DrawFont2D(tString, ((uX + 41 * i + 31) + 110) - mUTIL->ReturnStringLength(tString) / 2, (uY + 4 + 376), 3);
                        }
                    }
                }
                return;
            }
        }
    }
}

int NPCUI::GetSocketJewelDeleteIdx1( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 19 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3334]);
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

int NPCUI::GetSocketJewelDeleteIdx2( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 19 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3334]);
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

void NPCUI::RButtonDown_019( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3334]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3334], uX, uY, mX, mY ) )
    {
        v5 = GetSocketJewelDeleteIdx1( mX, mY);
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

#pragma endregion NPC019
