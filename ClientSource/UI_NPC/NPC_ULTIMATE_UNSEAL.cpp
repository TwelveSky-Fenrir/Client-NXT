#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC070
void NPCUI::Init_070( void )
{
    uMinPage = 0;
    uMaxPage = 2;
    uSlot[0].Val[0] = 2341;
    uSlot[0].Val[1] = 1422;
    uSlot[0].Val[2] = 2340;
    uSlot[0].Val[3] = 0;
    uSlot[0].Val[4] = 2342;
    uSlot[0].Val[5] = 0;
    uSlot[1].Val[0] = 2341;
    uSlot[1].Val[1] = 1422;
    uSlot[1].Val[2] = 0;
    uSlot[1].Val[3] = 0;
    uSlot[1].Val[4] = 2342;
    uSlot[1].Val[5] = 0;
    NPCUI_INIT(70);
}

void NPCUI::LButtonDown_070( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4029]);
    if (mINVENUI->LBUTTONDOWN(mX, mY))
        return;

    v5 = Get070Index1(mX, mY);
    if (v5 != -1)
    {
        switch (v5)
        {
        case 0:
            GSOUND::PlayClick();
            mCHOICEUI->Set(8, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
            break;
        case 1:
            GSOUND::PlayClick();
            mCHOICEUI->Set(9, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
            break;
        case 2:
            GSOUND::PlayClick();
            mCHOICEUI->Set(16, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
            break;
        case 3:
            GSOUND::PlayClick();
            mCHOICEUI->Set(17, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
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
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3180], uX + 172, uY + 414, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[1] = 1;
        return;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 56, uY + 10, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[2] = 1;
        return;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 154, uY + 10, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[3] = 1;
        return;
    }
}

void NPCUI::LButtonUp_070( int mX, int mY )
{
    int j;
    int i;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4029]);
    if ( !mINVENUI->LBUTTONUP( mX, mY ) )
    {
        if ( bIsClick[0] )
        {
            bIsClick[0] = 0;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY ) )
                OffForClickNPC();
            return;
        }
        if ( !bIsClick[1] )
        {
            if ( bIsClick[2] )
            {
                bIsClick[2] = 0;
                if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 56, uY + 10, mX, mY ) )
                    return;
                if ( --uMinPage < 0 )
                {
                    uMinPage = 0;
                    return;
                }
            }
            else
            {
                if ( !bIsClick[3] )
                    return;
                bIsClick[3] = 0;
                if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 154, uY + 10, mX, mY ) )
                    return;
                if ( ++uMinPage > uMaxPage - 1 )
                {
                    uMinPage = uMaxPage - 1;
                    return;
                }
            }
            Set();
            Off();
            return;
        }
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3180], uX + 172, uY + 414, mX, mY) && !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
        {
            if ( uMinPage )
            {
                if ( uMinPage != 1 )
                    goto LABEL_54;
                if ( mMYINFO->mUseAvatar.aKillOtherTribe >= 8000 )
                {
                    for ( i = 0; i < 4; ++i )
                    {
                        if ( uSlot[uMinPage].Val[i] >= 1 )
                        {
                            if ( nPage[i] == -1 )
                                break;
                            if ( !i )
                            {
                                if ( mUTIL->ReturnItemSort(uInv[0][0]) != 1 && mUTIL->ReturnItemSort(uInv[0][0]) != 4 )
                                    goto LABEL_24;
                                if ( mUTIL->ReturnISValue(uInv[0][4]) < 100 )
                                    goto LABEL_26;
                            }
                            if ( i == 1 && uInv[1][0] != uSlot[uMinPage].Val[1] )
                                goto LABEL_53;
                        }
                        else if ( nPage[i] != -1 )
                        {
                            break;
                        }
                    }
                    if ( i < 4 )
                    {
                        LABEL_53:
                        mBASICUI->Insert1(2569);
                        return;
                    }
                    LABEL_54:
                    if ( uMinPage )
                    {
                        if ( uMinPage != 1 )
                            return;
                        if ( mMYINFO->mUseAvatar.aPreventForSmelt < 1 )
                        {
                            mCBOXUI->Set(85, mMESSAGE->Return(2575), mMESSAGE->Return(2656));
                            return;
                        }
                    }
                    else
                    {
                        if ( mUTIL->ReturnISValue(uInv[2][4]) > 0 )
                        {
                            mCBOXUI->Set(86, mMESSAGE->Return(2577), mMESSAGE->Return(2573));
                            return;
                        }
                        if ( mMYINFO->mUseAvatar.aPreventForSmelt < 1 )
                        {
                            mCBOXUI->Set(85, mMESSAGE->Return(2574), mMESSAGE->Return(2656));
                            return;
                        }
                    }
                   mTRANSFER->T_MAKE_ITEM135_SEND(uMinPage, nPage[0], nIndex[0], nPage[1], nIndex[1], nPage[2], nIndex[2], nPage[3], nIndex[3]);
                    mMYINFO->mCheckSendItemPacket = 1;
                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    return;
                }
            }
            else if ( mMYINFO->mUseAvatar.aKillOtherTribe >= 3000 )
            {
                for ( j = 0; j < 4; ++j )
                {
                    if ( uSlot[uMinPage].Val[j] >= 1 )
                    {
                        if ( nPage[j] == -1 )
                            break;
                        if ( !j )
                        {
                            if ( mUTIL->ReturnItemSort(uInv[0][0]) != 1 && mUTIL->ReturnItemSort(uInv[0][0]) != 4 )
                            {
                                LABEL_24:
                                mBASICUI->Insert1(2565);
                                return;
                            }
                            if ( mUTIL->ReturnISValue(uInv[0][4]) < 100 )
                            {
                                LABEL_26:
                                mBASICUI->Insert1(2561);
                                return;
                            }
                        }
                        if ( j == 1 && uInv[1][0] != uSlot[uMinPage].Val[1] || j == 2 && mUTIL->ReturnItemSort(uInv[2][0]) != 1 && mUTIL->ReturnItemSort(uInv[2][0]) != 4 )
                            goto LABEL_53;
                    }
                    else if ( nPage[j] != -1 )
                    {
                        break;
                    }
                }
                if ( j < 4 )
                    goto LABEL_53;
                goto LABEL_54;
            }
            mBASICUI->Insert1(871);
            return;
        }
    }
}

void NPCUI::Draw_070( int mX, int mY )
{
    ITEM_INFO *v16;
    char tString[1000];
    int i;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4029]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[4029], uX, uY);
    sprintf(tString, "%d / %d", uMinPage + 1, uMaxPage);
    mUTIL->DrawFont2D(tString, (uX + 114) - mUTIL->ReturnStringLength(tString) / 2, (uY + 13), 3);
    if ( uMinPage )
    {
        if ( uMinPage == 1 )
        {
            sprintf(tString, "%s : %d (%s)", mMESSAGE->Return(215), 8000, mMESSAGE->Return(239));
            mUTIL->DrawFont2D(tString, uX + 15, uY + 415, 21);
        }
    }
    else
    {
        sprintf(tString, "%s : %d (%s)", mMESSAGE->Return(215), 3000, mMESSAGE->Return(239));
        mUTIL->DrawFont2D(tString, uX + 15, uY + 415, 21);
    }
    for ( i = 0; i < 4; ++i )
    {
        if ( uSlot[uMinPage].Val[i] >= 1 )
        {
            v16 = mITEM->Search(uSlot[uMinPage].Val[i]);
            if ( v16 )
            {
                if ( v16->iSort == 7 || v16->iSort == 11 )
                    Img2::Display(v16->iDataNumber2D - 1, uX + 52 * i + 24, uY + 87);
                else
                    Img2::Display(v16->iDataNumber2D - 1, uX + 52 * i + 11, uY + 74);
            }
        }
    }
    if ( uSlot[uMinPage].Val[4] > 0 )
    {
        v16 = mITEM->Search(uSlot[uMinPage].Val[4]);
        if ( v16 )
        {
            if ( v16->iSort == 7 || v16->iSort == 11 )
                Img2::Display(v16->iDataNumber2D - 1, uX + 102, uY + 193);
            else
                Img2::Display(v16->iDataNumber2D - 1, uX + 89, uY + 180);
        }
    }
    for ( i = 0; i < 4; ++i )
    {
        if ( nPage[i] != -1 )
        {
            v16 = mITEM->Search(uInv[i][0]);
            if ( v16 )
            {
                if ( v16->iSort == 7 || v16->iSort == 11 )
                    Img2::Display(v16->iDataNumber2D - 1, uX + 52 * i + 24, uY + 340);
                else
                    Img2::Display(v16->iDataNumber2D - 1, uX + 52 * i + 11, uY + 327);
            }
        }
    }
    if ( bIsClick[0] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
    if ( bIsClick[1] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3181], uX + 172, uY + 414);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3180], uX + 172, uY + 414, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3180], uX + 172, uY + 414);
    }
    if ( bIsClick[2] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 56, uY + 10);
    if ( bIsClick[3] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 154, uY + 10);
}

void NPCUI::DrawForRollover_070( int mX, int mY )
{
    int v4;

    if ( !mINVENUI->DrawForRollover( mX, mY ) )
    {
        v4 = Get070Index1( mX, mY);
        if ( v4 != -1 )
        {
            switch ( v4 )
            {
            case 0:
            case 1:
            case 2:
            case 3:
                mINVENUI->IsFindItem(mX, mY, uInv[v4][0], 0, uInv[v4][4], 1, uInv[v4][6], uInv[v4][7], uInv[v4][8], 0, 0, 0, 0, 0, 0);
                break;
            case 4:
                mINVENUI->IsFindItem(mX, mY, uSlot[uMinPage].Val[0], 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                break;
            case 5:
                mINVENUI->IsFindItem(mX, mY, uSlot[uMinPage].Val[1], 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                break;
            case 6:
                mINVENUI->IsFindItem(mX, mY, uSlot[uMinPage].Val[2], 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                break;
            case 7:
                mINVENUI->IsFindItem(mX, mY, uSlot[uMinPage].Val[3], 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                break;
            case 8:
                mINVENUI->IsFindItem(mX, mY, uSlot[uMinPage].Val[4], 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                break;
            default:
                return;
            }
        }
    }
}

void NPCUI::RButtonDown_070( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4029]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4029], uX, uY, mX, mY ) )
    {
        v5 = Get070Index1( mX, mY);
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

int NPCUI::Get070Index1( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 70 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4029]);
    if ( mX <= uX + 11 || mX >= uX + 61 || mY <= uY + 327 || mY >= uY + 377 )
    {
        if ( mX <= uX + 63 || mX >= uX + 113 || mY <= uY + 327 || mY >= uY + 377 )
        {
            if ( mX <= uX + 115 || mX >= uX + 165 || mY <= uY + 327 || mY >= uY + 377 )
            {
                if ( mX <= uX + 167 || mX >= uX + 217 || mY <= uY + 327 || mY >= uY + 377 )
                {
                    if ( mX <= uX + 11 || mX >= uX + 61 || mY <= uY + 74 || mY >= uY + 124 )
                    {
                        if ( mX <= uX + 63 || mX >= uX + 113 || mY <= uY + 74 || mY >= uY + 124 )
                        {
                            if ( mX <= uX + 115 || mX >= uX + 165 || mY <= uY + 74 || mY >= uY + 124 )
                            {
                                if ( mX <= uX + 167 || mX >= uX + 217 || mY <= uY + 74 || mY >= uY + 124 )
                                {
                                    if ( mX <= uX + 89 || mX >= uX + 139 || mY <= uY + 180 || mY >= uY + 230 )
                                    {
                                        result = -1;
                                    }
                                    else if ( uSlot[uMinPage].Val[4] <= 0 )
                                    {
                                        result = -1;
                                    }
                                    else
                                    {
                                        result = 8;
                                    }
                                }
                                else if ( uSlot[uMinPage].Val[3] <= 0 )
                                {
                                    result = -1;
                                }
                                else
                                {
                                    result = 7;
                                }
                            }
                            else if ( uSlot[uMinPage].Val[2] <= 0 )
                            {
                                result = -1;
                            }
                            else
                            {
                                result = 6;
                            }
                        }
                        else if ( uSlot[uMinPage].Val[1] <= 0 )
                        {
                            result = -1;
                        }
                        else
                        {
                            result = 5;
                        }
                    }
                    else if ( uSlot[uMinPage].Val[0] <= 0 )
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

int NPCUI::Get070Index2( int mX, int mY)
{
    int result;

    if ( !mActive || nWorkIdx != 70 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4029]);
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

#pragma endregion NPC070
