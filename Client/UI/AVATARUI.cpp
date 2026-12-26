#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region AVATARUI

BOOL AVATARUI::Init( void )
{
    mActive = FALSE;
    return TRUE;
}

void AVATARUI::Free( void )
{
}

void AVATARUI::InitForEnterZone( void )
{
    Init();
}

void AVATARUI::Set( char tAvatarName[MAX_AVATAR_NAME_LENGTH], int tLevel1, int tLevel2, int tTribe )
{
    int i;

    if ( mUTIL->CheckInfiniteBattleZone() )
    {
        mBASICUI->Insert1(1352);
    }
    else
    {
        mUI->OffAllSubUI(1);
        mActive = 1;
        for ( i = 0; i < 9; ++i )
            bIsClick[i] = 0;
        mDuelAskSort = 1;
        strcpy(mAvatarname, tAvatarName);
        mLevel1 = tLevel1;
        mLevel2 = tLevel2;
        mTribe = tTribe;
    }
}

void AVATARUI::Off( void )
{
    if ( mActive )
        mActive = 0;
}

BOOL AVATARUI::LBUTTONDOWN( int mX, int mY )
{
    BOOL result;

    if ( !mActive )
        return 0;
    if ( mDuelAskSort == 1 )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[406]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[406]);
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[453], uX + 12, uY + 28, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[0] = 1;
            result = 1;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[517], uX + 12, uY + 54, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[1] = 1;
            result = 1;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1911], uX + 12, uY + 80, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[2] = 1;
            result = 1;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1628], uX + 12, uY + 106, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[3] = 1;
            result = 1;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[441], uX + 12, uY + 132, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[4] = 1;
            result = 1;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[444], uX + 12, uY + 158, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[5] = 1;
            result = 1;
        }
        else
        {
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[423], uX + 12, uY + 184, mX, mY) )
            {
                GSOUND::PlayClick();
                bIsClick[6] = 1;
            }
            result = 1;
        }
    }
    else if ( mDuelAskSort == 2 )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2462]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2462]);
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2463], uX + 165, uY + 90, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[7] = 1;
            result = 1;
        }
        else
        {
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2465], uX + 241, uY + 90, mX, mY) )
            {
                GSOUND::PlayClick();
                bIsClick[8] = 1;
            }
            result = 1;
        }
    }
    else
    {
        result = 1;
    }
    return result;
}

BOOL AVATARUI::LBUTTONUP( int mX, int mY )
{
    BOOL result;
    int i;
    int j;
    int k;

    if ( !mActive )
        return 0;
    if ( mDuelAskSort == 1 )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[406]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[406]);
        if ( bIsClick[0] )
        {
            bIsClick[0] = 0;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[453], uX + 12, uY + 28, mX, mY) )
                mDuelAskSort = 2;
            return 1;
        }
        if ( bIsClick[1] )
        {
            bIsClick[1] = 0;
            if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[517], uX + 12, uY + 54, mX, mY) )
                return 1;
            Off();
            if ( !AVATARUI::CheckProcessAvatarExist() )
                goto LABEL_130;
            if ( mMYINFO->mPresentZoneNumber == 37 || mMYINFO->mPresentZoneNumber == 119 || mMYINFO->mPresentZoneNumber == 124 || mMYINFO->mUseAvatar.aTribe == mTribe || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(mTribe) )
            {
                if ( mMYINFO->mUseAvatar.aLevel1 >= 10 )
                {
                   mTRANSFER->T_TRADE_ASK_SEND(mAvatarname);
                    mMBOXUI->Set(5, mMESSAGE->Return(357), aEmptyChar);
                }
                else
                {
                    mBASICUI->Insert1(1135);
                }
                return 1;
            }
LABEL_137:
            mBASICUI->Insert1(366);
            return 1;
        }
        if ( bIsClick[2] )
        {
            bIsClick[2] = 0;
            if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1911], uX + 12, uY + 80, mX, mY) )
                return 1;
            Off();
            if ( AVATARUI::CheckProcessAvatarExist() )
            {
                for ( i = 0; i < 10 && strcmp(mMYINFO->mUseAvatar.aFriend[i], aEmptyChar); ++i )
                    ;
                if ( i == 10 )
                {
                    mBASICUI->Insert1(490);
                    result = 1;
                }
                else
                {
                    for ( j = 0; j < 10 && strcmp(mMYINFO->mUseAvatar.aFriend[j], mAvatarname); ++j )
                        ;
                    if ( j >= 10 )
                    {
                        if ( mMYINFO->mUseAvatar.aTribe == mTribe )
                        {
                            mTRANSFER->T_FRIEND_ASK_SEND(mAvatarname);
                            mMBOXUI->Set(6, mMESSAGE->Return(491), aEmptyChar);
                        }
                        else
                        {
                            mBASICUI->Insert1(366);
                        }
                        result = 1;
                    }
                    else
                    {
                        mBASICUI->Insert1(531);
                        result = 1;
                    }
                }
                return result;
            }
            goto LABEL_130;
        }
        if ( bIsClick[3] )
        {
            bIsClick[3] = 0;
            if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1628], uX + 12, uY + 106, mX, mY) )
                return 1;
            Off();
            if ( mMAIN->mWorldIndex == 40 )
            {
                mBASICUI->Insert1(110);
                return 1;
            }
            if ( !AVATARUI::CheckProcessAvatarExist() )
                goto LABEL_130;
            if ( mMYINFO->mUseAvatar.aLevel1 < 113 )
            {
                mBASICUI->Insert1(502);
                return 1;
            }
            if ( strcmp(mMYINFO->mUseAvatar.aTeacher, aEmptyChar) )
            {
                mBASICUI->Insert1(503);
                return 1;
            }
            if ( strcmp(mMYINFO->mUseAvatar.aStudent, aEmptyChar) )
            {
                mBASICUI->Insert1(504);
                return 1;
            }
            if ( mMYINFO->mUseAvatar.aTribe == mTribe )
            {
                if ( mMYINFO->mUseAvatar.aLevel2 >= 1 )
                {
                    if ( mLevel2 >= mMYINFO->mUseAvatar.aLevel2 )
                    {
                        mBASICUI->Insert1(1432);
                        return 1;
                    }
                }
                else if ( mLevel1 >= mMYINFO->mUseAvatar.aLevel1 )
                {
                    mBASICUI->Insert1(1433);
                    return 1;
                }
                mTRANSFER->T_TEACHER_ASK_SEND(mAvatarname);
                mMBOXUI->Set(9, mMESSAGE->Return(506), aEmptyChar);
                return 1;
            }
            goto LABEL_137;
        }
        if ( !bIsClick[4] )
        {
            if ( !bIsClick[5] )
            {
                if ( !bIsClick[6] )
                    return 1;
                bIsClick[6] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[423], uX + 12, uY + 184, mX, mY) )
                    Off();
                return 1;
            }
            bIsClick[5] = 0;
            if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[444], uX + 12, uY + 158, mX, mY) )
                return 1;
            Off();
            if ( !AVATARUI::CheckProcessAvatarExist() )
            {
LABEL_130:
                mBASICUI->Insert1(361);
                return 1;
            }
            if ( strcmp(mMYINFO->mUseAvatar.aGuildName, aEmptyChar) && (!mMYINFO->mUseAvatar.aGuildRole || mMYINFO->mUseAvatar.aGuildRole == 1) )
            {
                if ( AVATARUI::CheckProcessAvatarGuild() )
                {
                    mBASICUI->Insert1(405);
                    result = 1;
                }
                else
                {
                    if ( mMYINFO->mUseAvatar.aTribe == mTribe )
                    {
                        mTRANSFER->T_GUILD_ASK_SEND(mAvatarname);
                        mMBOXUI->Set(8, mMESSAGE->Return(397), aEmptyChar);
                    }
                    else
                    {
                        mBASICUI->Insert1(406);
                    }
                    result = 1;
                }
                return result;
            }
LABEL_74:
            mBASICUI->Insert1(384);
            return 1;
        }
        bIsClick[4] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[441], uX + 12, uY + 132, mX, mY) )
            return 1;
        Off();
        if ( !AVATARUI::CheckProcessAvatarExist() )
            goto LABEL_130;
        if ( mMYINFO->mPresentZoneNumber == 324 )
        {
            mBASICUI->Insert1(372);
            return 1;
        }
        if ( strcmp(mMYINFO->mUseAvatar.aPartyName[0], aEmptyChar))
        {
            if ( strcmp(mMYINFO->mUseAvatar.aPartyName[0], mMYINFO->mUseAvatar.aName))
                goto LABEL_74;
            for ( k = 1; k < 5 && strcmp(mMYINFO->mUseAvatar.aPartyName[k], aEmptyChar); ++k )
                ;
            if ( k == 5 )
            {
                mBASICUI->Insert1(367);
                return 1;
            }
        }
        if ( AVATARUI::CheckProcessAvatarParty() )
        {
            mBASICUI->Insert1(347);
            return 1;
        }
        if ( mMYINFO->mUseAvatar.aTribe != mTribe && mMYINFO->mUseAvatar.aTribe != mPLAY->ReturnAllianceTribe(mTribe) )
            goto LABEL_137;
        if ( mLevel2 >= 1 )
        {
            if ( mMYINFO->mUseAvatar.aLevel2 >= 1 )
            {
            LABEL_92:
                mTRANSFER->T_PARTY_ASK_SEND(mAvatarname);
                mMBOXUI->Set(7, mMESSAGE->Return(359), aEmptyChar);
                return 1;
            }
        }
        else if ( mMYINFO->mUseAvatar.aLevel2 <= 0 && abs(mMYINFO->mUseAvatar.aLevel1 - mLevel1) <= 9 )
        {
            goto LABEL_92;
        }
        mBASICUI->Insert1(348);
        return 1;
    }
    if ( mDuelAskSort != 2 )
        return 1;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2462]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2462]);
    if ( bIsClick[7] )
    {
        bIsClick[7] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2463], uX + 165, uY + 90, mX, mY) )
            return 1;
        Off();
        if ( !AVATARUI::CheckProcessAvatarExist() )
            goto LABEL_130;
        if ( mPLAY->mAVATAR_OBJECT[0].mDATA.aDuelState[0] )
        {
LABEL_118:
            mBASICUI->Insert1(489);
            return 1;
        }
        if ( mMYINFO->mPresentZoneNumber == 37 || mMYINFO->mPresentZoneNumber == 119 || mMYINFO->mPresentZoneNumber == 124 || mMYINFO->mUseAvatar.aTribe == mTribe || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(mTribe) )
        {
            mTRANSFER->T_DUEL_ASK_SEND(mAvatarname, 2);
            mMBOXUI->Set(4, mMESSAGE->Return(356), aEmptyChar);
            return 1;
        }
        goto LABEL_137;
    }
    if ( !bIsClick[8] )
        return 1;
    bIsClick[8] = 0;
    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2465], uX + 241, uY + 90, mX, mY) )
        return 1;
    Off();
    if ( !AVATARUI::CheckProcessAvatarExist() )
        goto LABEL_130;
    if ( mPLAY->mAVATAR_OBJECT[0].mDATA.aDuelState[0] )
        goto LABEL_118;
    if ( mMYINFO->mPresentZoneNumber != 37 && mMYINFO->mPresentZoneNumber != 119 && mMYINFO->mPresentZoneNumber != 124 && mMYINFO->mUseAvatar.aTribe != mTribe && mMYINFO->mUseAvatar.aTribe != mPLAY->ReturnAllianceTribe(mTribe) )
        goto LABEL_137;
    mTRANSFER->T_DUEL_ASK_SEND(mAvatarname, 1);
    mMBOXUI->Set(4, mMESSAGE->Return(356), aEmptyChar);
    return 1;
}

BOOL AVATARUI::RBUTTONDOWN( int mX, int mY )
{
    return mActive;
}

BOOL AVATARUI::RBUTTONUP( int mX, int mY )
{
    return mActive;
}

BOOL AVATARUI::KEYBOARD( void )
{
    DWORD i;

    if ( !mActive )
        return 0;
    for ( i = 0; i < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[i].dwData & 0x80) == 0; ++i )
        ;
    if ( i == mGXD->mKeyboardBufferedDataNum )
        return 1;
    if ( mGXD->mKeyboardBufferedData[i].dwOfs == DIK_ESCAPE )
        Off();
    return 1;
}

void AVATARUI::Draw( int mX, int mY )
{
    if ( mActive )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[406]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[406]);
        mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[406], uX, uY);
        if ( bIsClick[0] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[455], uX + 12, uY + 28);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[453], uX + 12, uY + 28, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[454], uX + 12, uY + 28);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[453], uX + 12, uY + 28);
        }
        if ( bIsClick[1] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[519], uX + 12, uY + 54);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[517], uX + 12, uY + 54, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[518], uX + 12, uY + 54);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[517], uX + 12, uY + 54);
        }
        if ( bIsClick[2] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1913], uX + 12, uY + 80);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1911], uX + 12, uY + 80, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1912], uX + 12, uY + 80);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1911], uX + 12, uY + 80);
        }
        if ( bIsClick[3] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1630], uX + 12, uY + 106);
        }
        else if ( mMAIN->mWorldIndex != 40 )
        {
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1628], uX + 12, uY + 106, mX, mY) )
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1629], uX + 12, uY + 106);
            else
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1628], uX + 12, uY + 106);
        }
        if ( bIsClick[4] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[443], uX + 12, uY + 132);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[441], uX + 12, uY + 132, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[442], uX + 12, uY + 132);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[441], uX + 12, uY + 132);
        }
        if ( bIsClick[5] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[446], uX + 12, uY + 158);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[444], uX + 12, uY + 158, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[445], uX + 12, uY + 158);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[444], uX + 12, uY + 158);
        }
        if ( bIsClick[6] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[425], uX + 12, uY + 184);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[423], uX + 12, uY + 184, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[424], uX + 12, uY + 184);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[423], uX + 12, uY + 184);
        }
        if ( mDuelAskSort == 2 )
        {
            uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2462]);
            uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2462]);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2462], uX, uY);
            if ( bIsClick[7] )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2464], uX + 165, uY + 90);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2463], uX + 165, uY + 90, mX, mY) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2463], uX + 165, uY + 90);
            }
            if ( bIsClick[8] )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2466], uX + 241, uY + 90);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2465], uX + 241, uY + 90, mX, mY) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2465], uX + 241, uY + 90);
            }
        }
    }
}

BOOL AVATARUI::DrawForRollover( int mX, int mY )
{
    return mActive;
}

BOOL AVATARUI::CheckProcessAvatarExist( void )
{
    int i;

    for ( i = 0; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || !mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState || strcmp(mPLAY->mAVATAR_OBJECT[i].mDATA.aName, mAvatarname)); ++i )
        ;
    return i < mPLAY->MAX_AVATAR_OBJECT;
}

BOOL AVATARUI::CheckProcessAvatarParty( void )
{
    BOOL result;
    int i;

    for ( i = 0; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || !mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState || strcmp(mPLAY->mAVATAR_OBJECT[i].mDATA.aName, mAvatarname)); ++i )
        ;
    if ( i >= mPLAY->MAX_AVATAR_OBJECT )
        result = 0;
    else
        result = strcmp(mPLAY->mAVATAR_OBJECT[i].mDATA.aPartyName, aEmptyChar) != 0;
    return result;
}

BOOL AVATARUI::CheckProcessAvatarGuild( void )
{
    BOOL result;
    int i;

    for ( i = 0; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || !mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState || strcmp(mPLAY->mAVATAR_OBJECT[i].mDATA.aName, mAvatarname)); ++i )
        ;
    if ( i >= mPLAY->MAX_AVATAR_OBJECT )
        result = 0;
    else
        result = strcmp(mPLAY->mAVATAR_OBJECT[i].mDATA.aGuildName, aEmptyChar) != 0;
    return result;
}

#pragma endregion AVATARUI
