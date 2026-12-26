#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC068
//ultimate upgrade
void NPCUI::Init_068( void )
{
    unk1E = 3;
    mMake113Sort = 0;
    NPCUI_INIT(68);
}

void NPCUI::LButtonDown_068( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4021]);
    uY = uY;
    if ( mINVENUI->LBUTTONDOWN( mX, mY ) )
        return;
    v5 = Get068Index1( mX, mY);
    if ( mMake113Sort )
    {
        if ( mMake113Sort == 1 )
        {
            if ( v5 != -1 )
            {
                GSOUND::PlayClick();
                switch ( v5 )
                {
                    case 0:
                        goto LABEL_5;
                    case 1:
                        mCHOICEUI->Set(9, nPage[1] + 100, nIndex[1], uInv[1][0], uInv[1][1], uInv[1][2], uInv[1][3], uInv[1][4], uInv[1][5], 0, 0, 0 );
                        break;
                    case 2:
                        mCHOICEUI->Set(16, nPage[2] + 200, nIndex[2], uInv[2][0], uInv[2][1], uInv[2][2], uInv[2][3], uInv[2][4], uInv[2][5], 0, 0, 0 );
                        break;
                    case 3:
                        mCHOICEUI->Set(17, nPage[3] + 300, nIndex[3], uInv[3][0], uInv[3][1], uInv[3][2], uInv[3][3], uInv[3][4], uInv[3][5], 0, 0, 0 );
                        break;
                }
                return;
            }
        }
        else if ( mMake113Sort == 2 && v5 != -1 )
        {
            GSOUND::PlayClick();
            if ( v5 )
            {
                switch ( v5 )
                {
                    case 1:
                        mCHOICEUI->Set(9, nPage[1] + 100, nIndex[1], uInv[1][0], uInv[1][1], uInv[1][2], uInv[1][3], uInv[1][4], uInv[1][5], 0, 0, 0 );
                        break;
                    case 2:
                        mCHOICEUI->Set(16, nPage[2] + 200, nIndex[2], uInv[2][0], uInv[2][1], uInv[2][2], uInv[2][3], uInv[2][4], uInv[2][5], 0, 0, 0 );
                        break;
                    case 3:
                        mCHOICEUI->Set(17, nPage[3] + 300, nIndex[3], uInv[3][0], uInv[3][1], uInv[3][2], uInv[3][3], uInv[3][4], uInv[3][5], 0, 0, 0 );
                        break;
                }
            }
            else
            {
                mCHOICEUI->Set(8, nPage[0], nIndex[0], uInv[0][0], uInv[0][1], uInv[0][2], uInv[0][3], uInv[0][4], uInv[0][5], 0, 0, 0 );
            }
            if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4131], uX + 68, uY + 80, mX, mY ) )
                return;
LABEL_30:
            GSOUND::PlayClick();
            bIsClick[4] = 1;
            return;
        }
LABEL_32:
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY ) )
        {
            GSOUND::PlayClick();
            bIsClick[0] = 1;
            return;
        }
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3249], uX + 172, uY + 414, mX, mY ) )
        {
            GSOUND::PlayClick();
            bIsClick[1] = 1;
            return;
        }
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 56, uY + 10, mX, mY ) )
        {
            GSOUND::PlayClick();
            bIsClick[2] = 1;
            return;
        }
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 154, uY + 10, mX, mY ) )
        {
            GSOUND::PlayClick();
            bIsClick[3] = 1;
            return;
        }
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4131], uX + 68, uY + 80, mX, mY ) )
        {
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX - 244, uY + 6, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[6] = 1;
            }
            return;
        }
        goto LABEL_30;
    }
    if ( v5 == -1 )
        goto LABEL_32;
    GSOUND::PlayClick();
    if ( !v5 )
    {
LABEL_5:
        mCHOICEUI->Set(8, nPage[0], nIndex[0], uInv[0][0], uInv[0][1], uInv[0][2], uInv[0][3], uInv[0][4], uInv[0][5], 0, 0, 0 );
        return;
    }
    mCHOICEUI->Set(9, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0 );
}

void NPCUI::LButtonUp_068( int mX, int mY )
{
    int i;
    int v17 = 0, v19 = 0, v20 = 0;
    ITEM_INFO *v18, *v22;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4021]);
    if ( mINVENUI->LBUTTONUP( mX, mY ) )
        return;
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
        if ( mMake113Sort < 0 || unk1E <= mMake113Sort || mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3249], uX + 172, uY + 414, mX, mY ) )
            return;
        if ( nPage[0] != -1 && nPage[1] != -1 )
        {
            if ( !mITEM->Search(uInv[0][0]) || !mITEM->Search(uInv[1][0]) )
                return;
            switch ( mMake113Sort )
            {
                case 0:
                    if ( mMYINFO->mUseAvatar.aKillOtherTribe < 1000 )
                        goto LABEL_55;
                    goto LABEL_61;
                case 1:
                    if ( mMYINFO->mUseAvatar.aKillOtherTribe < 100 )
                        goto LABEL_55;
                    for ( i = 0; i < 4; ++i )
                    {
                        if ( nPage[i] != -1 )
                        {
                            ++v20;
                            if ( uInv[i][0] == 1851 )
                                ++v19;
                            if ( mUTIL->ReturnItemSort(uInv[i][0]) == 7 )
                                ++v17;
                        }
                    }
                    if ( v19 > 1 || v20 < 2 )
                        goto LABEL_51;
                    if ( v20 == 3 )
                    {
                        if ( nPage[2] != -1 )
                        {
                            if ( v17 != 2 )
                            {
LABEL_37:
                                mBASICUI->Insert1(2387);
                                return;
                            }
                            v18 = mITEM->Search(uInv[2][0]);
                            if ( !v18 )
                                return;
                            if ( v18->iIndex == 984 || v18->iIndex == 2394 )
                            {
LABEL_61:
                                if ( mMake113Sort )
                                {
                                    if ( mMake113Sort == 1 )
                                    {
                                        mCBOXUI->Set(92, mMESSAGE->Return(2707), mMESSAGE->Return(2573));
                                    }
                                    else if ( mMake113Sort == 2 )
                                    {
                                        mCBOXUI->Set(92, mMESSAGE->Return(2709), mMESSAGE->Return(2573));
                                    }
                                }
                                else
                                {
                                   mTRANSFER->T_MAKE_ITEM133_SEND(mMake113Sort, nPage[0], nIndex[0], nPage[1], nIndex[1], nPage[2], nIndex[2], nPage[3], nIndex[3]);
                                    mMYINFO->mCheckSendItemPacket = 1;
                                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                                }
                                return;
                            }
LABEL_51:
                            mBASICUI->Insert1(728);
                            return;
                        }
                    }
                    else
                    {
                        if ( v20 != 4 )
                            goto LABEL_61;
                        if ( nPage[2] != -1 )
                        {
                            if ( v17 != 3 )
                                goto LABEL_37;
                            if ( !mITEM->Search(uInv[2][0]) )
                                return;
                            if ( nPage[3] != -1 )
                            {
                                v22 = mITEM->Search(uInv[3][0]);
                                if ( !v22 )
                                    return;
                                if ( v22->iIndex == 984 || v22->iIndex == 2394 )
                                    goto LABEL_61;
                                goto LABEL_51;
                            }
                        }
                    }
                    break;
                case 2:
                    if ( mMYINFO->mUseAvatar.aKillOtherTribe < 500 )
                    {
LABEL_55:
                        mBASICUI->Insert1(871);
                        return;
                    }
                    if ( nPage[0] != -1 && nPage[1] != -1 )
                    {
                        if ( !mITEM->Search(uInv[0][0]) || !mITEM->Search(uInv[1][0]) )
                            return;
                        goto LABEL_61;
                    }
                    break;
                default:
                    goto LABEL_61;
            }
        }
        mBASICUI->Insert1(221);
        return;
    }
    if ( bIsClick[2] )
    {
        bIsClick[2] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 56, uY + 10, mX, mY ) )
            return;
        if ( bIsClick[5] )
            bIsClick[5] = 0;
        if ( --mMake113Sort < 0 )
        {
            mMake113Sort = 0;
            return;
        }
        goto LABEL_74;
    }
    if ( bIsClick[3] )
    {
        bIsClick[3] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 154, uY + 10, mX, mY ) )
            return;
        if ( bIsClick[5] )
            bIsClick[5] = 0;
        if ( ++mMake113Sort >= unk1E - 1 )
        {
            mMake113Sort = unk1E - 1;
            return;
        }
LABEL_74:
        Set();
        Off();
        return;
    }
    if ( bIsClick[4] )
    {
        bIsClick[4] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4131], uX + 68, uY + 80, mX, mY ) )
            return;
        bIsClick[5] = !bIsClick[5];
    }
    if ( bIsClick[6] )
    {
        bIsClick[6] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX - 244, uY + 6, mX, mY ) )
            bIsClick[5] = 0;
    }
}

void NPCUI::Draw_068( int mX, int mY )
{
    ITEM_INFO *v5;
    char tString[1000];
    int i;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4021]);
    if ( mMake113Sort )
    {
        if ( mMake113Sort == 1 )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[4156], uX, uY);
            for ( i = 0; i < 4; ++i )
            {
                v5 = NULL;
                if ( i )
                {
                    if ( i == 1 )
                    {
                        v5 = mITEM->Search(1875);
                    }
                    else if ( i == 2 )
                    {
                        v5 = mITEM->Search(1876);
                    }
                    else if ( i == 3 )
                    {
                        v5 = mITEM->Search(2394);
                    }
                }
                else
                {
                    v5 = mITEM->Search(1874);
                }
                if ( v5 )
                {
                    if ( v5->iSort == 7 || v5->iSort == 11 )
                        Img2::Display(v5->iDataNumber2D - 1, uX + 52 * i + 24, uY + 153);
                    else
                        Img2::Display(v5->iDataNumber2D - 1, uX + 52 * i + 11, uY + 140);
                }
            }
            for ( i = 0; i < 4; ++i )
            {
                if ( nPage[i] != -1 )
                {
                    v5 = mITEM->Search(uInv[i][0]);
                    if ( v5 )
                    {
                        if ( v5->iSort == 7 || v5->iSort == 11 )
                            Img2::Display(v5->iDataNumber2D - 1, uX + 52 * i + 24, uY + 340);
                        else
                            Img2::Display(v5->iDataNumber2D - 1, uX + 52 * i + 11, uY + 327);
                    }
                }
            }
            sprintf(tString, "%s : 100 %s", mMESSAGE->Return(215), mMESSAGE->Return(239));
            mUTIL->DrawFont2D(tString, uX + 15, uY + 415, 21);
        }
        else if ( mMake113Sort == 2 )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[4157], uX, uY);
            for ( i = 0; i < 2; ++i )
            {
                v5 = NULL;
                if ( i )
                {
                    if ( i == 1 )
                        v5 = mITEM->Search(2394);
                }
                else
                {
                    v5 = mITEM->Search(1877);
                }
                if ( v5 )
                {
                    if ( v5->iSort == 7 || v5->iSort == 11 )
                        Img2::Display(v5->iDataNumber2D - 1, uX + 52 * i + 24, uY + 153);
                    else
                        Img2::Display(v5->iDataNumber2D - 1, uX + 52 * i + 11, uY + 140);
                }
            }
            for ( i = 0; i < 4; ++i )
            {
                if ( nPage[i] != -1 )
                {
                    v5 = mITEM->Search(uInv[i][0]);
                    if ( v5 )
                    {
                        if ( v5->iSort == 7 || v5->iSort == 11 )
                            Img2::Display(v5->iDataNumber2D - 1, uX + 52 * i + 24, uY + 340);
                        else
                            Img2::Display(v5->iDataNumber2D - 1, uX + 52 * i + 11, uY + 327);
                    }
                }
            }
            sprintf(tString, "%s : 500 %s", mMESSAGE->Return(215), mMESSAGE->Return(239));
            mUTIL->DrawFont2D(tString, uX + 15, uY + 415, 21);
        }
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[4021], uX, uY);
        if ( nPage[0] != -1 )
        {
            v5 = mITEM->Search(uInv[0][0]);
            if ( v5 )
            {
                if ( v5->iSort == 7 || v5->iSort == 11 )
                    Img2::Display(v5->iDataNumber2D - 1, uX + 167, uY + 225);
                else
                    Img2::Display(v5->iDataNumber2D - 1, uX + 154, uY + 212);
            }
        }
        if ( nPage[1] != -1 )
        {
            v5 = mITEM->Search(uInv[1][0]);
            if ( v5 )
            {
                Img2::Display(v5->iDataNumber2D - 1, uX + 22, uY + 212);
            }
        }
        sprintf(tString, "%s : 1000 %s", mMESSAGE->Return(215), mMESSAGE->Return(239));
        mUTIL->DrawFont2D(tString, uX + 15, uY + 415, 21);
    }
    sprintf(tString, "%d / %d", mMake113Sort + 1, 3);
    mUTIL->DrawFont2D(tString, (uX + 114) - mUTIL->ReturnStringLength(tString) / 2, (uY + 13), 3);
    if ( bIsClick[0] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
    if ( mMake113Sort && mMake113Sort != 1 )
    {
        if ( mMake113Sort == 2 )
        {
            if ( bIsClick[1] )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2644], uX + 172, uY + 414);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2643], uX + 172, uY + 414, mX, mY ) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2643], uX + 172, uY + 414);
            }
        }
    }
    else if ( bIsClick[1] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3250], uX + 172, uY + 414);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3249], uX + 172, uY + 414, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3249], uX + 172, uY + 414);
    }
    if ( bIsClick[2] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 56, uY + 10);
    if ( bIsClick[3] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 154, uY + 10);
    if ( mMake113Sort == 1 || mMake113Sort == 2 )
    {
        if ( bIsClick[4] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[4132], uX + 68, uY + 80);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4131], uX + 68, uY + 80, mX, mY ) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[4131], uX + 68, uY + 80);
        }
    }
    if ( bIsClick[5] )
    {
        if ( mMake113Sort == 1 )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[4161], uX - 252, uY);
        }
        else if ( mMake113Sort == 2 )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[4162], uX - 252, uY);
        }
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX - 244, uY + 6);
    }
}

void NPCUI::DrawForRollover_068( int mX, int mY )
{
    int v4;

    if ( !mINVENUI->DrawForRollover( mX, mY ) )
    {
        v4 = Get068Index1( mX, mY);
        switch ( mMake113Sort )
        {
            case 0:
                if ( v4 != -1 )
                    mINVENUI->IsFindItem( mX, mY, uInv[v4][0], 0, uInv[v4][4], 1, uInv[v4][6], uInv[v4][7], uInv[v4][8], 0 , 0, 0, 0, 0, 0);
                return;
            case 1:
                switch ( v4 )
                {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
LABEL_26:
                        mINVENUI->IsFindItem( mX, mY, uInv[v4][0], 0, uInv[v4][4], 1, uInv[v4][6], uInv[v4][7], uInv[v4][8], 0 , 0, 0, 0, 0, 0);
                        return;
                    case 4:
                        mINVENUI->IsFindItem( mX, mY, 1874, 0, uInv[4][4], 1, uInv[4][6], uInv[4][7], uInv[4][8], 0 , 0, 0, 0, 0, 0);
                        break;
                    case 5:
                        mINVENUI->IsFindItem( mX, mY, 1875, 0, uInv[5][4], 1, uInv[5][6], uInv[5][7], uInv[5][8], 0 , 0, 0, 0, 0, 0);
                        break;
                    case 6:
                        mINVENUI->IsFindItem( mX, mY, 1876, 0, bIsClick[4], 1, bIsClick[6], bIsClick[7], bIsClick[8], 0 , 0, 0, 0, 0, 0);
                        break;
                    case 7:
                        mINVENUI->IsFindItem( mX, mY, 2394, 0, bIsClick[13], 1, bIsClick[15], bIsClick[16], bIsClick[17], 0 , 0, 0, 0, 0, 0);
                        break;
                }
                break;
            case 2:
                switch ( v4 )
                {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                        goto LABEL_26;
                    case 4:
                        mINVENUI->IsFindItem( mX, mY, 1877, 0, uInv[4][4], 1, uInv[4][6], uInv[4][7], uInv[4][8], 0 , 0, 0, 0, 0, 0);
                        break;
                    case 5:
                        mINVENUI->IsFindItem( mX, mY, 2394, 0, uInv[5][4], 1, uInv[5][6], uInv[5][7], uInv[5][8], 0 , 0, 0, 0, 0, 0);
                        break;
                }
                break;
            default:
                return;
        }
    }
}

int NPCUI::Get068Index1( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 68 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4021]);
    switch ( mMake113Sort )
    {
        case 0:
            if ( mX > uX + 154 && mX < uX + 204 && mY > uY + 212 && mY < uY + 262 )
            {
                if ( nPage[0] == -1 )
                    result = -1;
                else
                    result = 0;
                return result;
            }
            if ( mX > uX + 22 && mX < uX + 72 && mY > uY + 212 && mY < uY + 262 )
            {
                if ( nPage[1] == -1 )
                    result = -1;
                else
                    result = 1;
                return result;
            }
            return -1;
        case 1:
            if ( mX <= uX + 11 || mX >= uX + 61 || mY <= uY + 327 || mY >= uY + 377 )
            {
                if ( mX <= uX + 63 || mX >= uX + 113 || mY <= uY + 327 || mY >= uY + 377 )
                {
                    if ( mX <= uX + 115 || mX >= uX + 165 || mY <= uY + 327 || mY >= uY + 377 )
                    {
                        if ( mX <= uX + 167 || mX >= uX + 217 || mY <= uY + 327 || mY >= uY + 377 )
                        {
                            if ( mX > uX + 11 && mX < uX + 61 && mY > uY + 140 && mY < uY + 190 )
                                return 4;
                            if ( mX > uX + 63 && mX < uX + 113 && mY > uY + 140 && mY < uY + 190 )
                                return 5;
                            if ( mX > uX + 115 && mX < uX + 165 && mY > uY + 140 && mY < uY + 190 )
                                return 6;
                            if ( mX > uX + 167 && mX < uX + 217 && mY > uY + 140 && mY < uY + 190 )
                                return 7;
                            if ( mX > uX + 89 && mX < uX + 139 && mY > uY + 180 && mY < uY + 230 )
                                return 8;
                            return -1;
                        }
                        if ( nPage[3] == -1 )
                            result = -1;
                        else
                            result = 3;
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
            break;
        case 2:
            if ( mX <= uX + 11 || mX >= uX + 61 || mY <= uY + 327 || mY >= uY + 377 )
            {
                if ( mX <= uX + 63 || mX >= uX + 113 || mY <= uY + 327 || mY >= uY + 377 )
                {
                    if ( mX <= uX + 115 || mX >= uX + 165 || mY <= uY + 327 || mY >= uY + 377 )
                    {
                        if ( mX <= uX + 167 || mX >= uX + 217 || mY <= uY + 327 || mY >= uY + 377 )
                        {
                            if ( mX > uX + 11 && mX < uX + 61 && mY > uY + 140 && mY < uY + 190 )
                                return 4;
                            if ( mX > uX + 63 && mX < uX + 113 && mY > uY + 140 && mY < uY + 190 )
                                return 5;
                            if ( mX > uX + 89 && mX < uX + 139 && mY > uY + 180 && mY < uY + 230 )
                                return 8;
                            return -1;
                        }
                        if ( nPage[3] == -1 )
                            result = -1;
                        else
                            result = 3;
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
            break;
        default:
            return -1;
    }
    return result;
}

int NPCUI::Get068Index2( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 68 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4021]);
    if ( !mMake113Sort )
    {
        if ( mX > uX + 154 && mX < uX + 204 && mY > uY + 212 && mY < uY + 262 )
        {
            if ( nPage[0] == -1 )
                result = 0;
            else
                result = -1;
            return result;
        }
        if ( mX > uX + 22 && mX < uX + 72 && mY > uY + 212 && mY < uY + 262 )
        {
            if ( nPage[1] == -1 )
                result = 1;
            else
                result = -1;
            return result;
        }
        return -1;
    }
    if ( mMake113Sort != 1 && mMake113Sort != 2 )
        return -1;
    if ( mX <= uX + 11 || mX >= uX + 61 || mY <= uY + 327 || mY >= uY + 377 )
    {
        if ( mX <= uX + 63 || mX >= uX + 113 || mY <= uY + 327 || mY >= uY + 377 )
        {
            if ( mX <= uX + 115 || mX >= uX + 165 || mY <= uY + 327 || mY >= uY + 377 )
            {
                if ( mX <= uX + 167 || mX >= uX + 217 || mY <= uY + 327 || mY >= uY + 377 )
                    return -1;
                if ( nPage[3] == -1 )
                    result = 3;
                else
                    result = -1;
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

void NPCUI::RButtonDown_068( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4021]);
    if ( mMake113Sort )
    {
        if ( mMake113Sort == 1 )
        {
            if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4156], uX, uY, mX, mY ) )
                return;
        }
        else if ( mMake113Sort == 2 && !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4157], uX, uY, mX, mY ) )
        {
            return;
        }
    }
    else if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4021], uX, uY, mX, mY ) )
    {
        return;
    }
    v5 = Get068Index1( mX, mY);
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

#pragma endregion NPC068
