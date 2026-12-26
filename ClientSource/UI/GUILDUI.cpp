#include "H01_Platform.h"
#include "H07_GUI.h"

#pragma region GUILDUI

BOOL GUILDUI::Init()
{
    int i;

    mActive = 0;
    for ( i = 0; i < 1000; ++i )
        mGuildTexture[i].Init();
    return 1;
}

void GUILDUI::Free()
{
    int i;

    num = 0;
    for (i = 0; i < 1000; ++i)
        mGuildTexture[i].Free();
}

void GUILDUI::InitForEnterZone()
{
    int i;

    mActive = 0;
    if (!mMYINFO->mPreviousZoneNumber)
    {
        num = 0;
        for (i = 0; i < 1000; ++i)
            mGuildTexture[i].Free();
    }
}

void GUILDUI::Set()
{
    if ( mUTIL->CheckInfiniteBattleZone() )
    {
        mBASICUI->Insert1(1352);
    }
    else if ( !strcmp(mMYINFO->mUseAvatar.aGuildName, aEmptyChar) )
    {
        mBASICUI->Insert1(462);
    }
    else
    {
        mPLAY->DemandGuildInfo(1);
    }
}

void GUILDUI::SetWithGuildInfo()
{
    int i;
    int j;

    for ( i = 0; i < MAX_GUILD_AVATAR_NUM; ++i )
        mOnlineStatus[0][i] = -2;
    mActive = 1;
    for ( j = 0; j < 26; ++j )
        bIsClick[j] = 0;
    mType = 1;
    mCurrentPage = 0;
    mCurrentSelect = -1;
    mCurrentMaxMember = -1;
    CalculatePresentMemberNum();
    ProcessMemberConnectInfo();
}

void GUILDUI::Off( void )
{
    if (mActive)
    {
        mActive = 0;
#ifdef USE_GUILD_LOGO
        my.mClickGuildLogo = false;
        my.mOpenGuildLogo = false;
#endif
    }
}

BOOL GUILDUI::LBUTTONDOWN( int mX, int mY )
{
    BOOL result = 1;
    int j;
    int i;

    if ( !mActive )
        return 0;
    switch ( mType )
    {
        case 1:
            uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[761]);
            uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[761]);

            #ifdef USE_GUILD_LOGO    
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[773], uX + 101, uY + 49, mX, mY))
            {
                my.mClickGuildLogo = true;
                return 1;
            }
            if ( my.mOpenGuildLogo )
            {
                int X = uX - 190;
                int Y = uY;
                int sX = X, sY = Y;
                if (mX >= sX && mX < (260 + sX) && mY >= sY && mY < (330 + sY))
                {
                    return 1;
                }
            }
            #endif

            for ( i = 0; i < 10; ++i )
            {
                if ( strcmp(&mGuildInfo.gMemberName[10 * mCurrentPage][13 * i], aEmptyChar) && i != mCurrentSelect && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[712], uX + 17, uY + 20 * i + 190, mX, mY) )
                {
                    GSOUND::PlayClick();
                    mCurrentSelect = i;
                    return 1;
                }
            }
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 398, uY + 25, mX, mY) )
            {
                GSOUND::PlayClick();
                bIsClick[0] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[782], uX + 165, uY + 403, mX, mY) )
            {
                GSOUND::PlayClick();
                bIsClick[1] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[788], uX + 244, uY + 403, mX, mY) )
            {
                GSOUND::PlayClick();
                bIsClick[2] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[762], uX + 157, uY + 49, mX, mY) )
            {
                GSOUND::PlayClick();
                bIsClick[4] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[764], uX + 213, uY + 49, mX, mY) )
            {
                GSOUND::PlayClick();
                bIsClick[5] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[766], uX + 269, uY + 49, mX, mY) )
            {
                GSOUND::PlayClick();
                bIsClick[6] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[778], uX + 101, uY + 69, mX, mY) )
            {
                GSOUND::PlayClick();
                bIsClick[7] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[768], uX + 157, uY + 69, mX, mY) )
            {
                GSOUND::PlayClick();
                bIsClick[8] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[770], uX + 213, uY + 69, mX, mY) )
            {
                GSOUND::PlayClick();
                bIsClick[9] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[780], uX + 269, uY + 69, mX, mY) )
            {
                GSOUND::PlayClick();
                bIsClick[10] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3294], uX + 45, uY + 49, mX, mY) )
            {
                GSOUND::PlayClick();
                bIsClick[17] = 1;
            }
            else
            {
                if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3585], uX + 325, uY + 49, mX, mY) )
                    goto LABEL_97;
                GSOUND::PlayClick();
                bIsClick[25] = 1;
            }
            break;
        case 2:
            uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[834]);
            uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[834]);
            if ( mX <= mEDITBOX->mEditBoxInfo[7][0] || mX >= mEDITBOX->mEditBoxInfo[7][2] || mY <= mEDITBOX->mEditBoxInfo[7][1] || mY >= mEDITBOX->mEditBoxInfo[7][3] )
            {
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[835], uX + 272, uY + 71, mX, mY) )
                {
                    GSOUND::PlayClick();
                    bIsClick[11] = 1;
                }
                else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[837], uX + 331, uY + 71, mX, mY) )
                {
                    GSOUND::PlayClick();
                    bIsClick[12] = 1;
                }
                else
                {
                    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[834], uX, uY, mX, mY) )
                        goto LABEL_97;
                }
            }
            else
            {
                mEDITBOX->Set(8);
            }
            break;
        case 3:
            uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[840]);
            uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[840]);
            if ( mX <= mEDITBOX->mEditBoxInfo[8][0] || mX >= mEDITBOX->mEditBoxInfo[8][2] || mY <= mEDITBOX->mEditBoxInfo[8][1] || mY >= mEDITBOX->mEditBoxInfo[8][3] )
            {
                if ( mX <= mEDITBOX->mEditBoxInfo[9][0] || mX >= mEDITBOX->mEditBoxInfo[9][2] || mY <= mEDITBOX->mEditBoxInfo[9][1] || mY >= mEDITBOX->mEditBoxInfo[9][3] )
                {
                    if ( mX <= mEDITBOX->mEditBoxInfo[10][0] || mX >= mEDITBOX->mEditBoxInfo[10][2] || mY <= mEDITBOX->mEditBoxInfo[10][1] || mY >= mEDITBOX->mEditBoxInfo[10][3] )
                    {
                        if ( mX <= mEDITBOX->mEditBoxInfo[11][0] || mX >= mEDITBOX->mEditBoxInfo[11][2] || mY <= mEDITBOX->mEditBoxInfo[11][1] || mY >= mEDITBOX->mEditBoxInfo[11][3] )
                        {
                            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[841], uX + 205, uY + 147, mX, mY) )
                            {
                                GSOUND::PlayClick();
                                bIsClick[13] = 1;
                            }
                            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[837], uX + 264, uY + 147, mX, mY) )
                            {
                                GSOUND::PlayClick();
                                bIsClick[14] = 1;
                            }
                            else
                            {
                                if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[840], uX, uY, mX, mY) )
                                    goto LABEL_97;
                            }
                        }
                        else
                        {
                            mEDITBOX->Set(12);
                        }
                    }
                    else
                    {
                        mEDITBOX->Set(11);
                    }
                }
                else
                {
                    mEDITBOX->Set(10);
                }
            }
            else
            {
                mEDITBOX->Set(9);
            }
            break;
        case 4:
            uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[956]);
            uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[956]);
            if ( mX <= mEDITBOX->mEditBoxInfo[12][0] || mX >= mEDITBOX->mEditBoxInfo[12][2] || mY <= mEDITBOX->mEditBoxInfo[12][1] || mY >= mEDITBOX->mEditBoxInfo[12][3] )
            {
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[721], uX + 71, uY + 39, mX, mY) )
                {
                    GSOUND::PlayClick();
                    bIsClick[15] = 1;
                }
                else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[723], uX + 108, uY + 39, mX, mY) )
                {
                    GSOUND::PlayClick();
                    bIsClick[16] = 1;
                }
                else
                {
                    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[956], uX, uY, mX, mY) )
                        goto LABEL_97;
                }
            }
            else
            {
                mEDITBOX->Set(13);
            }
            break;
        case 5:
            uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3306]);
            uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3306]);
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2711], uX + 129, uY + 241, mX, mY) )
            {
                GSOUND::PlayClick();
                bIsClick[18] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1779], uX + 185, uY + 241, mX, mY) )
            {
                GSOUND::PlayClick();
                bIsClick[19] = 1;
            }
            else
            {
                for ( j = 0; ; ++j )
                {
                    if ( j >= 5 )
                        goto LABEL_97;
                    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[713], uX + 183, uY + 28 * j + 87, mX, mY) )
                        break;
                }
                GSOUND::PlayClick();
                bIsClick[j + 20] = 1;
            }
            break;
        default:
LABEL_97:
            uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[761]);
            uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[761]);
            if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2596], uX + 48, uY - 141, mX, mY) )
                result = GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[761], uX, uY, mX, mY);
            break;
    }
    return result;
}

BOOL GUILDUI::LBUTTONUP( int mX, int mY )
{
    BOOL result = 1;
    int i;
    int tNoticeLen;

    if ( !mActive )
        return 0;
    switch ( mType )
    {
        case 1:
            uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[761]);
            uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[761]);
            
            #ifdef USE_GUILD_LOGO
            if ( my.mClickGuildLogo )
            {
                my.mClickGuildLogo = false;
                if( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[773], uX + 101, uY + 49, mX, mY) )
                    my.mOpenGuildLogo = true;
                return 1;
            }
            if ( my.mOpenGuildLogo )
            {
                int X = uX - 190;
                int Y = uY;
                int sX = X, sY = Y;
                if ((mX >= sX && mX < (260 + sX) && mY >= sY && mY < (330 + sY)))
                {
                    return 1;
                }
            }
            #endif

            if ( bIsClick[0] )
            {
                bIsClick[0] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 398, uY + 25, mX, mY) )
                    Off();
                return 1;
            }
            if ( bIsClick[1] )
            {
                bIsClick[1] = 0;
                if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[782], uX + 165, uY + 403, mX, mY) )
                    return 1;
                if ( mCurrentPage )
                {
                    --mCurrentPage;
                    mCurrentSelect = -1;
                }
                return 1;
            }
            if ( bIsClick[2] )
            {
                bIsClick[2] = 0;
                if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[788], uX + 244, uY + 403, mX, mY) )
                    return 1;
                if ( mCurrentPage != 4 )
                {
                    ++mCurrentPage;
                    mCurrentSelect = -1;
                }
                return 1;
            }
            if ( bIsClick[4] )
            {
                bIsClick[4] = 0;
                if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[762], uX + 157, uY + 49, mX, mY) )
                    return 1;
                if ( !strcmp(mGuildInfo.gMaster01, mMYINFO->mUseAvatar.aName) )
                {
                    mType = 2;
                    mEDITBOX->Set(8);
                    SetWindowTextA(mEDITBOX->mDATA[7], aEmptyChar);
                    //#if defined(USE_ITEM_LINK_V2)
                    //mINVENUI->Set();
                    //#endif
                }
                else
                {
                    mBASICUI->Insert1(467);
                }
                return 1;
            }
            if ( bIsClick[5] )
            {
                bIsClick[5] = 0;
                if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[764], uX + 213, uY + 49, mX, mY) )
                    return 1;
                if ( !strcmp(mGuildInfo.gMaster01, mMYINFO->mUseAvatar.aName) )
                {
                    mType = 3;
                    mEDITBOX->Set(9);
                    SetWindowTextA(mEDITBOX->mDATA[8], aEmptyChar);
                    SetWindowTextA(mEDITBOX->mDATA[9], aEmptyChar);
                    SetWindowTextA(mEDITBOX->mDATA[10], aEmptyChar);
                    SetWindowTextA(mEDITBOX->mDATA[11], aEmptyChar);
                    SetWindowTextA(mEDITBOX->mDATA[8], mGuildInfo.gNotice[0]);
                    tNoticeLen = strlen(mGuildInfo.gNotice[0]);
                    SendMessageA( mEDITBOX->mDATA[8], EM_SETSEL, tNoticeLen, tNoticeLen );
                    SetWindowTextA(mEDITBOX->mDATA[9], mGuildInfo.gNotice[1]);
                    tNoticeLen = strlen(mGuildInfo.gNotice[1]);
                    SendMessageA(mEDITBOX->mDATA[9], EM_SETSEL, tNoticeLen, tNoticeLen);
                    SetWindowTextA(mEDITBOX->mDATA[10], mGuildInfo.gNotice[2]);
                    tNoticeLen = strlen(mGuildInfo.gNotice[2]);
                    SendMessageA(mEDITBOX->mDATA[10], EM_SETSEL, tNoticeLen, tNoticeLen);
                    SetWindowTextA(mEDITBOX->mDATA[11], mGuildInfo.gNotice[3]);
                    tNoticeLen = strlen(mGuildInfo.gNotice[3]);
                    SendMessageA(mEDITBOX->mDATA[11], EM_SETSEL, tNoticeLen, tNoticeLen);
                }
                else
                {
                    mBASICUI->Insert1(467);
                }
                return 1;
            }
            if ( bIsClick[6] )
            {
                bIsClick[6] = 0;
                if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[766], uX + 269, uY + 49, mX, mY) )
                    return 1;
                if ( strcmp(mGuildInfo.gMaster01, mMYINFO->mUseAvatar.aName) )
                {
LABEL_70:
                    mBASICUI->Insert1(467);
                    return 1;
                }
                if ( mCurrentSelect == -1 )
                {
LABEL_93:
                    mBASICUI->Insert1(472);
                    return 1;
                }
                if ( !strcmp(&mGuildInfo.gMemberName[10 * mCurrentPage][13 * mCurrentSelect], mMYINFO->mUseAvatar.aName) )
                {
                    mBASICUI->Insert1(546);
                    return 1;
                }
                if ( mGuildInfo.gMemberRole[10 * mCurrentPage + mCurrentSelect] == 2 )
                {
                    if ( strcmp(mGuildInfo.gSubMaster01, aEmptyChar) && strcmp(mGuildInfo.gSubMaster02, aEmptyChar) )
                    {
                        mBASICUI->Insert1(547);
                        return 1;
                    }
                    mSelectState = 1;
                    strcpy(mSelectName, &mGuildInfo.gMemberName[10 * mCurrentPage][13 * mCurrentSelect]);
                    mCBOXUI->Set(24, mMESSAGE->Return(548), aEmptyChar);
                }
                else
                {
                    mSelectState = 2;
                    strcpy(mSelectName, &mGuildInfo.gMemberName[10 * mCurrentPage][13 * mCurrentSelect]);
                    mCBOXUI->Set(25, mMESSAGE->Return(549), aEmptyChar);
                }
            }
            else
            {
                if ( bIsClick[7] )
                {
                    bIsClick[7] = 0;
                    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[778], uX + 101, uY + 69, mX, mY) )
                        return 1;
                    if ( !strcmp(mGuildInfo.gMaster01, mMYINFO->mUseAvatar.aName) )
                    {
                        mBASICUI->Insert1(466);
                    }
                    else
                    {
                        mCBOXUI->Set(18, mMESSAGE->Return(477), aEmptyChar);
                        Off();
                    }
                    return 1;
                }
                if ( bIsClick[8] )
                {
                    bIsClick[8] = 0;
                    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[768], uX + 157, uY + 69, mX, mY) )
                        return 1;
                    if ( strcmp(mGuildInfo.gMaster01, mMYINFO->mUseAvatar.aName) )
                        goto LABEL_70;
                    if ( mCurrentSelect != -1 )
                    {
                        if ( !strcmp(&mGuildInfo.gMemberName[10 * mCurrentPage][13 * mCurrentSelect], mMYINFO->mUseAvatar.aName) )
                        {
                            mBASICUI->Insert1(556);
                        }
                        else
                        {
                            mType = 4;
                            mEDITBOX->Set(13);
                            SetWindowTextA(mEDITBOX->mDATA[12], aEmptyChar);
                        }
                        return 1;
                    }
                    goto LABEL_93;
                }
                if ( bIsClick[9] )
                {
                    bIsClick[9] = 0;
                    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[770], uX + 213, uY + 69, mX, mY) )
                        return 1;
                    if ( strcmp(mGuildInfo.gMaster01, mMYINFO->mUseAvatar.aName) )
                        goto LABEL_70;
                    if ( mCurrentSelect != -1 )
                    {
                        if ( !strcmp(&mGuildInfo.gMemberName[10 * mCurrentPage][13 * mCurrentSelect], mMYINFO->mUseAvatar.aName) )
                        {
                            mBASICUI->Insert1(474);
                        }
                        else
                        {
                            strcpy(mSelectName, &mGuildInfo.gMemberName[10 * mCurrentPage][13 * mCurrentSelect]);
                            mCBOXUI->Set(17, mMESSAGE->Return(473), aEmptyChar);
                        }
                        return 1;
                    }
                    goto LABEL_93;
                }
                if ( bIsClick[10] )
                {
                    bIsClick[10] = 0;
                    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[780], uX + 269, uY + 69, mX, mY) )
                        return 1;
                    if ( !strcmp(mGuildInfo.gMaster01, mMYINFO->mUseAvatar.aName) )
                    {
                        mCBOXUI->Set(16, mMESSAGE->Return(469), aEmptyChar);
                        Off();
                    }
                    else
                    {
                        mBASICUI->Insert1(467);
                    }
                    return 1;
                }
                if ( !bIsClick[17] )
                {
                    if ( !bIsClick[25] )
                        return 0;
                    bIsClick[25] = 0;
                    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3585], uX + 325, uY + 49, mX, mY) )
                        return 1;
                    if ( strcmp(mGuildInfo.gMaster01, mMYINFO->mUseAvatar.aName) )
                    {
                        mBASICUI->Insert1(566);
                        return 1;
                    }
                    if ( mCurrentSelect != -1 )
                    {
                        strcpy(mSelectName, &mGuildInfo.gMemberName[10 * mCurrentPage][13 * mCurrentSelect]);
                        if ( !strcmp(mSelectName, mMYINFO->mUseAvatar.aName) )
                        {
                            mBASICUI->Insert1(2133);
                        }
                        else
                        {
                            mCBOXUI->Set(56, mMESSAGE->Return(2107), aEmptyChar);
                        }
                        return 1;
                    }
                    goto LABEL_93;
                }
                bIsClick[17] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3294], uX + 45, uY + 49, mX, mY) )
                {
                    mPLAY->DemandGuildInfo(3);
                    mType = 5;
                    mBufSort = mPLAY->mAVATAR_OBJECT[0].mDATA.aBufSort;
                }
            }
            return 1;
        case 2:
            uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[834]);
            uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[834]);
            if ( bIsClick[11] )
            {
                bIsClick[11] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[835], uX + 272, uY + 71, mX, mY) )
                    ProcessForGuildNotice();
            }
            else
            {
                if ( !bIsClick[12] )
                    return 0;
                bIsClick[12] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[837], uX + 331, uY + 71, mX, mY) )
                {
                    mType = 1;
                    if ( mEDITBOX->mDataIndex == 8 )
                        mEDITBOX->Set(0);
                }
            }
            return 1;
        case 3:
            uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[840]);
            uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[840]);
            if ( bIsClick[13] )
            {
                bIsClick[13] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[841], uX + 205, uY + 147, mX, mY) )
                {
                    GetWindowTextA(mEDITBOX->mDATA[8], mGuildNotice[0], 51);
                    GetWindowTextA(mEDITBOX->mDATA[9], mGuildNotice[1], 51);
                    GetWindowTextA(mEDITBOX->mDATA[10], mGuildNotice[2], 51);
                    GetWindowTextA(mEDITBOX->mDATA[11], mGuildNotice[3], 51);
                    if ( mBADCHAT->Compare( mGuildNotice[0] ) || mBADCHAT->Compare( mGuildNotice[1] ) || mBADCHAT->Compare( mGuildNotice[2] ) || mBADCHAT->Compare( mGuildNotice[3] ) )
                    {
                        mBASICUI->Insert1(112);
                    }
                    else
                    {
                        mPLAY->DemandGuildNotice(mGuildNotice);
                        mType = 1;
                        if ( mEDITBOX->mDataIndex == 9 || mEDITBOX->mDataIndex == 10 || mEDITBOX->mDataIndex == 11 || mEDITBOX->mDataIndex == 12 )
                            mEDITBOX->Set(0);
                    }
                }
            }
            else
            {
                if ( !bIsClick[14] )
                    return 0;
                bIsClick[14] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[837], uX + 264, uY + 147, mX, mY) )
                {
                    mType = 1;
                    if ( mEDITBOX->mDataIndex == 9 || mEDITBOX->mDataIndex == 10 || mEDITBOX->mDataIndex == 11 || mEDITBOX->mDataIndex == 12 )
                        mEDITBOX->Set(0);
                }
            }
            return 1;
        case 4:
            uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[956]);
            uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[956]);
            if ( bIsClick[15] )
            {
                bIsClick[15] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[721], uX + 71, uY + 39, mX, mY) )
                {
                    GetWindowTextA( mEDITBOX->mDATA[12], mGuildCall, 5 );
                    mPLAY->DemandGuildCallName( &mGuildInfo.gMemberName[10 * mCurrentPage][13 * mCurrentSelect], mGuildCall );
                    mType = 1;
                    if ( mEDITBOX->mDataIndex == 13 )
                        mEDITBOX->Set(0);
                }
            }
            else
            {
                if ( !bIsClick[16] )
                    return 0;
                bIsClick[16] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[723], uX + 108, uY + 39, mX, mY) )
                {
                    mType = 1;
                    if ( mEDITBOX->mDataIndex == 13 )
                        mEDITBOX->Set(0);
                }
            }
            return 1;
        case 5:
            uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3306]);
            uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3306]);
            if ( bIsClick[18] )
            {
                bIsClick[18] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2711], uX + 129, uY + 241, mX, mY) )
                {
                    if ( mMYINFO->mUseAvatar.aGuildRole && mMYINFO->mUseAvatar.aGuildRole != 1 )
                    {
                        mBASICUI->Insert1(1718);
                    }
                    else
                    {
                        mPLAY->DemandGuildBuff( mBufSort );
                    }
                }
            }
            else if ( bIsClick[19] )
            {
                bIsClick[19] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1779], uX + 185, uY + 241, mX, mY) )
                    mType = 1;
            }
            else
            {
                for ( i = 0; ; ++i )
                {
                    if ( i >= 5 )
                        return 0;
                    if ( bIsClick[i + 20] )
                        break;
                }
                bIsClick[i + 20] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[713], uX + 183, uY + 28 * i + 87, mX, mY) )
                {
                    if ( mMYINFO->mUseAvatar.aGuildRole && mMYINFO->mUseAvatar.aGuildRole != 1 )
                    {
                        mBASICUI->Insert1(1718);
                    }
                    else
                    {
                        mBufSort = i;
                    }
                }
            }
            return 1;
    }
    return 0;
}

BOOL GUILDUI::RBUTTONDOWN( int mX, int mY )
{
    return 0;
}

BOOL GUILDUI::RBUTTONUP( int mX, int mY )
{
    return 0;
}

BOOL GUILDUI::KEYBOARD( void )
{
    BOOL result = FALSE;
    DWORD i;

    if ( mActive )
    {
        for ( i = 0; i < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[i].dwData & 0x80) == 0; ++i )
            ;
        if ( i != mGXD->mKeyboardBufferedDataNum && mGXD->mKeyboardBufferedData[i].dwOfs == DIK_G )
        {
            Off();
            result = TRUE;
        }
    }
    else if ( mMAIN->mMainMode == 6 && mMAIN->mSubMode == 4 )
    {
        for ( i = 0; i < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[i].dwData & 0x80) == 0; ++i )
            ;
        if ( i != mGXD->mKeyboardBufferedDataNum && mGXD->mKeyboardBufferedData[i].dwOfs == DIK_G )
        {
            mUI->OffAllSubUI(1);
            Set();
            result = TRUE;
        }
    }
    return result;
}

void GUILDUI::Draw( int mX, int mY )
{
    int tGuildRole;
    int tColorNumber;
    char tString[1000];
    int i;
    int tPosX, tPosY;

    if ( mActive )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[761]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[761]);

        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2596], uX + 48, uY - 141, mX, mY) )
            mPOINTER->Set(0);
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[761], uX, uY, mX, mY) )
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2596], uX + 48, uY - 141);
        mUTIL->DrawFont2D(mGuildInfo.gNotice[0], uX + 59, uY - 87, 34);
        mUTIL->DrawFont2D(mGuildInfo.gNotice[1], uX + 59, uY - 69, 34);
        mUTIL->DrawFont2D(mGuildInfo.gNotice[2], uX + 59, uY - 51, 34);
        mUTIL->DrawFont2D(mGuildInfo.gNotice[3], uX + 59, uY - 33, 34);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[761], uX, uY);
        strcpy(tString, mGuildInfo.gName);
        mUTIL->DrawFont2D(tString, uX + 125, uY + 100, 1);
        strcpy(tString, mGuildInfo.gMaster01);
        mUTIL->DrawFont2D(tString, uX + 125, uY + 117, 1);
        sprintf(tString, "%d / %d", mPresentMember, 10 * mGuildInfo.gGrade);
        mUTIL->DrawFont2D(tString, uX + 125, uY + 134, 1);
        sprintf(tString, "%d", mGuildInfo.gPoint);
        mUTIL->DrawFont2D(tString, uX + 249, uY + 134, 1);
        for ( i = 0; i < 10; ++i )
        {
            if ( strcmp(&mGuildInfo.gMemberName[10 * mCurrentPage][13 * i], aEmptyChar) )
            {
                tPosY = uY + 20 * i + 192;
                tPosX = uX + 110;

                if ( i == mCurrentSelect )
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[713], uX + 17, uY + 20 * i + 190);
                else
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[712], uX + 17, uY + 20 * i + 190);
                strcpy(tString, &mGuildInfo.gMemberName[10 * mCurrentPage][13 * i]);
                mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);
                tGuildRole = mGuildInfo.gMemberRole[10 * mCurrentPage + i];
                if ( tGuildRole )
                {
                    if ( tGuildRole == 1 )
                    {
                        strcpy(tString, mMESSAGE->Return(464));
                    }
                    else if ( tGuildRole == 2 )
                    {
                        if ( !strcmp(&mGuildInfo.gMemberCall[10 * mCurrentPage][5 * i], aEmptyChar) )
                        {
                            strcpy(tString, mMESSAGE->Return(465));
                        }
                        else
                        {
                            strcpy(tString, &mGuildInfo.gMemberCall[10 * mCurrentPage][5 * i]);
                        }
                    }
                }
                else
                {
                    strcpy(tString, mMESSAGE->Return(463));
                }
                tPosX = uX + 220;
                mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);
                int v49 = mOnlineStatus[mCurrentPage][i];
                if ( v49 == -2 )
                {
                    strcpy(tString, mMESSAGE->Return(815));
                    tColorNumber = 3;
                }
                else if ( v49 > -2 && v49 <= 0 )
                {
                    strcpy(tString, mMESSAGE->Return(816));
                    tColorNumber = 2;
                }
                else
                {
                    strcpy(tString, mZONENAME->Return(mOnlineStatus[mCurrentPage][i]));
                    tColorNumber = 1;
                }
                tPosX = uX + 340;
                mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, tColorNumber);
            }
        }
        switch ( mCurrentPage )
        {
            case 0:
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[783], uX + 181, uY + 404);
                break;
            case 1:
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[784], uX + 194, uY + 404);
                break;
            case 2:
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[785], uX + 206, uY + 404);
                break;
            case 3:
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[786], uX + 219, uY + 404);
                break;
            case 4:
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[787], uX + 231, uY + 404);
                break;
            default:
                break;
        }
        if ( bIsClick[0] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 398, uY + 25);
        if ( bIsClick[1] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[782], uX + 165, uY + 403);
        if ( bIsClick[2] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[788], uX + 244, uY + 403);
        if ( bIsClick[4] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[763], uX + 157, uY + 49);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[762], uX + 157, uY + 49, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[762], uX + 157, uY + 49);
        }
        if ( bIsClick[5] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[765], uX + 213, uY + 49);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[764], uX + 213, uY + 49, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[764], uX + 213, uY + 49);
        }
        if ( bIsClick[6] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[767], uX + 269, uY + 49);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[766], uX + 269, uY + 49, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[766], uX + 269, uY + 49);
        }
        if ( bIsClick[7] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[779], uX + 101, uY + 69);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[778], uX + 101, uY + 69, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[778], uX + 101, uY + 69);
        }
        if ( bIsClick[8] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[769], uX + 157, uY + 69);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[768], uX + 157, uY + 69, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[768], uX + 157, uY + 69);
        }
        if ( bIsClick[9] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[771], uX + 213, uY + 69);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[770], uX + 213, uY + 69, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[770], uX + 213, uY + 69);
        }
        if ( bIsClick[10] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[781], uX + 269, uY + 69);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[780], uX + 269, uY + 69, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[780], uX + 269, uY + 69);
        }
        if ( bIsClick[17] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3295], uX + 45, uY + 49);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3294], uX + 45, uY + 49, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3294], uX + 45, uY + 49);
        }
        if ( bIsClick[25] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3586], uX + 325, uY + 49);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3585], uX + 325, uY + 49, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3585], uX + 325, uY + 49);
        }
        switch ( mType )
        {
            #ifdef USE_GUILD_LOGO
            case 1:
                if( mMYINFO->mUseAvatar.aGuildRole == 0 )
                {
                    if ( my.mOpenGuildLogo )
                    {
                        if ( my.mChooseGuildLogo[0] != -1 )
                        {
                            sprintf( my.mPreviewGuildLogo.mFileName, "G05_GMARK\\%s\\%03d.png", mGuildFolder[my.mChooseGuildLogo[1]], my.mChooseGuildLogo[0]+1 );
                            if ( strcmp( my.mOldGuildLogoName, my.mPreviewGuildLogo.mFileName ) != 0 )
                            {
                                strcpy( my.mOldGuildLogoName, my.mPreviewGuildLogo.mFileName );
                                GIMAGE2D::Free( &my.mPreviewGuildLogo );
                            }
                            GIMAGE2D::DisplayPNG( &my.mPreviewGuildLogo, uX-20, uY+20 );
                        }
                    }
                    else if ( my.mClickGuildLogo )
                    {
                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[773], uX + 101, uY + 49);
                    }
                    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[772], uX + 101, uY + 49, mX, mY))
                    {
                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[772], uX + 101, uY + 49);
                    }
                }
            break;
            #endif
            case 2:
                uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[834]);
                uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[834]);
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[834], uX, uY, mX, mY) )
                    mPOINTER->Set(0);
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[834], uX, uY);
                GetWindowTextA(mEDITBOX->mDATA[7], tString, 1000);
                mUTIL->DrawFont2D(tString, uX + 16, uY + 43, 1);
                if ( mEDITBOX->mDataIndex == 8 )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], uX + mUTIL->ReturnStringLength(tString) + 17, (uY + 43));
                }
                if ( bIsClick[11] )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[836], uX + 272, uY + 71);
                }
                else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[835], uX + 272, uY + 71, mX, mY) )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[835], uX + 272, uY + 71);
                }
                if ( bIsClick[12] )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[838], uX + 331, uY + 71);
                }
                else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[837], uX + 331, uY + 71, mX, mY) )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[837], uX + 331, uY + 71);
                }
                break;
            case 3:
                uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[840]);
                uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[840]);
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[840], uX, uY, mX, mY) )
                    mPOINTER->Set(0);
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[840], uX, uY);
                GetWindowTextA(mEDITBOX->mDATA[8], tString, 1000);
                mUTIL->DrawFont2D(tString, uX + 11, uY + 43, 1);
                if ( mEDITBOX->mDataIndex == 9 )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], uX + mUTIL->ReturnStringLength(tString) + 12, (uY + 43));
                }
                GetWindowTextA(mEDITBOX->mDATA[9], tString, 1000);
                mUTIL->DrawFont2D(tString, uX + 11, uY + 68, 1);
                if ( mEDITBOX->mDataIndex == 10 )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], uX + mUTIL->ReturnStringLength(tString) + 12, (uY + 68));
                }
                GetWindowTextA(mEDITBOX->mDATA[10], tString, 1000);
                mUTIL->DrawFont2D(tString, uX + 11, uY + 93, 1);
                if ( mEDITBOX->mDataIndex == 11 )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], uX + mUTIL->ReturnStringLength(tString) + 12, (uY + 93));
                }
                GetWindowTextA(mEDITBOX->mDATA[11], tString, 1000);
                mUTIL->DrawFont2D(tString, uX + 11, uY + 118, 1);
                if ( mEDITBOX->mDataIndex == 12 )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], uX + mUTIL->ReturnStringLength(tString) + 12, (uY + 118));
                }
                if ( bIsClick[13] )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[842], uX + 205, uY + 147);
                }
                else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[841], uX + 205, uY + 147, mX, mY) )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[841], uX + 205, uY + 147);
                }
                if ( bIsClick[14] )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[838], uX + 264, uY + 147);
                }
                else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[837], uX + 264, uY + 147, mX, mY) )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[837], uX + 264, uY + 147);
                }
                break;
            case 4:
                uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[956]);
                uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[956]);
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[956], uX, uY, mX, mY) )
                    mPOINTER->Set(0);
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[956], uX, uY);
                GetWindowTextA(mEDITBOX->mDATA[12], tString, 1000);
                mUTIL->DrawFont2D(tString, uX + 112, uY + 18, 1);
                if ( mEDITBOX->mDataIndex == 13 )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], uX + mUTIL->ReturnStringLength(tString) + 113, (uY + 18));
                }
                if ( bIsClick[15] )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[722], uX + 71, uY + 39);
                }
                else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[721], uX + 71, uY + 39, mX, mY) )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[721], uX + 71, uY + 39);
                }
                if ( bIsClick[16] )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[724], uX + 108, uY + 39);
                }
                else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[723], uX + 108, uY + 39, mX, mY) )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[723], uX + 108, uY + 39);
                }
                break;
            case 5:
                uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3306]);
                uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3306]);
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3306], uX, uY);
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[713], uX + 183, uY + 28 * mBufSort + 87);
                sprintf(tString, "%d", mGuildInfo.gBuffTime);
                mUTIL->DrawFont2D(tString, (uX + 100) - mUTIL->ReturnStringLength(tString), (uY + 246), 3);
                if ( bIsClick[18] )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2712], uX + 129, uY + 241);
                }
                else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2711], uX + 129, uY + 241, mX, mY) )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2711], uX + 129, uY + 241);
                }
                if ( bIsClick[19] )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[1780], uX + 185, uY + 241);
                }
                else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1779], uX + 185, uY + 241, mX, mY) )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[1779], uX + 185, uY + 241);
                }
                break;
        }
    }
}

BOOL GUILDUI::DrawForRollover( int mX, int mY )
{
    return 0;
}

void GUILDUI::CalculatePresentMemberNum()
{
    int i;

    mPresentMember = 0;
    for ( i = 0; i < MAX_GUILD_AVATAR_NUM; ++i )
    {
        if ( strcmp(mGuildInfo.gMemberName[i], aEmptyChar) )
            ++mPresentMember;
    }
}

void GUILDUI::ProcessMemberConnectInfo()
{
    int i;

    if ( mActive )
    {
        for ( i = mCurrentMaxMember + 1; i < MAX_GUILD_AVATAR_NUM && !strcmp(mGuildInfo.gMemberName[i], aEmptyChar); ++i )
            ;
        if ( i == MAX_GUILD_AVATAR_NUM )
        {
            mCurrentMaxMember = MAX_GUILD_AVATAR_NUM-1;
        }
        else
        {
            mCurrentMaxMember = i;
           mTRANSFER->T_GUILD_FIND_SEND(mGuildInfo.gMemberName[mCurrentMaxMember]);
        }
    }
}

void GUILDUI::ProcessForGuildNotice()
{
    char tString[1000];

    if ( GetWindowTextA(mEDITBOX->mDATA[7], tString, sizeof(tString)) )
    {
        SetWindowTextA(mEDITBOX->mDATA[7], aEmptyChar);
        if ( mBADCHAT->Compare( tString ) )
        {
            mBASICUI->Insert1(112);
        }
        else
        {
           mTRANSFER->T_GUILD_NOTICE_SEND(tString);
        }
    }
}

void GUILDUI::FindMark( char* tGuildName)
{
    char tFileName[1000];
    HANDLE hFile;
    int i;

    if (strcmp(tGuildName, aEmptyChar) && num != 1000)
    {
        for (i = 0; i < num && strcmp(mGuildNameForMask[i], tGuildName); ++i)
            ;
        if (i >= num)
        {
            strcpy(mGuildNameForMask[num], tGuildName);
            someState[num] = 1;
            //sprintf(tFileName, "G05_GMARK\\%03d\\%s.tga", (mMAIN->mWorldIndex + 1) % 1000, v2->mGuildNameForMask[v2->num]);
            sprintf(tFileName, "G05_GMARK\\%s.tga", mGuildNameForMask[num]);
            hFile = CreateFileA( tFileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );
            if (hFile != INVALID_HANDLE_VALUE)
            {
                if (CloseHandle(hFile))
                    someState[num] = 2;
            }
            ++num;
        }
    }
}

TW2AddIn::TEXTURE_FOR_GXD* GUILDUI::LoadMark(char* tGuildName)
{
    #ifndef USE_GUILD_LOGO
    char tFileName[1000];
    int i;

    if (IsEmptyString(tGuildName))
        return 0;
    for (i = 0; i < num && strcmp(mGuildNameForMask[i], tGuildName); ++i)
        ;
    if (i == num)
        return 0;
    if (someState[i] == 1)
        return 0;
    if (mGuildTexture[i].mCheckValidState)
        return &mGuildTexture[i];
    //sprintf(tFileName, "G05_GMARK\\%03d\\%s.tga", (mMAIN->mWorldIndex + 1) % 1000, tGuildName);
    sprintf(tFileName, "G05_GMARK\\%s.tga", tGuildName);
    if ( TW2AddIn::TEXTURE_FOR_GXD::LoadFromTGA(&mGuildTexture[i], tFileName, 1, 1, 1))
        return &mGuildTexture[i];
    someState[i] = 1;
    #endif
    return 0;
}

#pragma endregion GUILDUI
