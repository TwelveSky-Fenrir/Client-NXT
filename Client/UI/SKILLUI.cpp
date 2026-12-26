#include "H01_Platform.h"
#include "H07_GUI.h"


#pragma region SKILLUI

BOOL SKILLUI::Init( void )
{
    mActive = 0;
    return 1;
}

void SKILLUI::Free( void )
{
}

void SKILLUI::InitForEnterZone( void )
{
    Init();
}

void SKILLUI::Set( int tSkillPageType )
{
    int i;
    int j;

    mActive = 1;
    mActiveForAutoBuff = 1;
    for ( i = 0; i < 125; ++i )
        bIsClick[i] = 0;
    for ( j = 0; j < 40; ++j )
        sLevel[j] = mMYINFO->mUseAvatar.aSkill[j][1];
    mSkillPageType = tSkillPageType;
}

void SKILLUI::Off( void )
{
    if ( mActive )
    {
        if ( mMYINFO->mUseAvatar.aAutoBuffTime > 0 )
           mTRANSFER->T_CONTINUE_SKILL_STAT_SEND();
        mActive = 0;
        mActiveForAutoBuff = 0;
    }
}

BOOL SKILLUI::LBUTTONDOWN( int mX, int mY )
{
    BOOL result;
    int v4;
    int v6;
    int a6;
    int a4;
    int v9;
    int i;
    int v11;
    int v12;

    if ( !mActive )
        return 0;
    if ( mMYINFO->mUseAvatar.aAutoBuffTime > 0 && mActiveForAutoBuff == 1 )
    {
        mMYINFO->AdjustScreenCoord(3251, 375, 312, &uX, &uY);
        a4 = GetContinueSkillIndex( mX, mY );
        if ( a4 != -1 )
        {
            v6 = mMYINFO->mUseAvatar.aAutoBuffSkill[a4][0];
            a6 = mMYINFO->mUseAvatar.aAutoBuffSkill[a4][1];
            mMYINFO->mUseAvatar.aAutoBuffSkill[a4][0] = 0;
            mMYINFO->mUseAvatar.aAutoBuffSkill[a4][1] = 0;
            mCHOICEUI->Set( 20, 0, a4, v6, a6, 0, 0, 0, 0, 0, 0, 0 );
            return 1;
        }
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3252], uX + 37, uY + 279, mX, mY) )
        {
            bIsClick[121] = 1;
            return 1;
        }
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 7, uY + 6, mX, mY) )
        {
            bIsClick[122] = 1;
            return 1;
        }
    }
    mMYINFO->AdjustScreenCoord(317, 555, 182, &uX, &uY);
    v9 = GetSkillIndex1( mX, mY );
    if ( v9 == -1 )
    {
        if ( mX <= uX + 36 || mX >= uX + 130 || mY <= uY + 18 || mY >= uY + 39 )
        {
            if ( mX <= uX + 134 || mX >= uX + 228 || mY <= uY + 18 || mY >= uY + 39 )
            {
                if ( mX <= uX + 232 || mX >= uX + 326 || mY <= uY + 18 || mY >= uY + 39 )
                {
                    if ( mX <= uX + 330 || mX >= uX + 424 || mY <= uY + 18 || mY >= uY + 39 )
                    {
                        if ( mSkillPageType != 1 && mSkillPageType != 4 )
                            goto LABEL_83;
                        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 172, uY + 410, mX, mY) )
                        {
                            bIsClick[123] = 1;
                            GSOUND::PlayClick();
                            return 1;
                        }
                        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 270, uY + 410, mX, mY) )
                        {
                            bIsClick[124] = 1;
                            GSOUND::PlayClick();
                            result = 1;
                        }
                        else
                        {
LABEL_83:
                            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 438, uY + 6, mX, mY) )
                            {
                                GSOUND::PlayClick();
                                bIsClick[0] = 1;
                                result = 1;
                            }
                            else
                            {
                                v4 = mSkillPageType;
                                if ( v4 >= 0 )
                                {
                                    if ( v4 <= 2 )
                                    {
                                        for ( i = 10 * mSkillPageType; i < 10 * mSkillPageType + 10; ++i )
                                        {
                                            if ( mMYINFO->mUseAvatar.aSkill[i][0] >= 1 )
                                            {
                                                v11 = i - 10 * mSkillPageType;
                                                if ( mMYINFO->mUseAvatar.aSkillPoint > 0 && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[315], uX + 195 * (v11 / 5) + 219, uY + 69 * (v11 % 5) + 56, mX, mY) )
                                                {
LABEL_64:
                                                    GSOUND::PlayClick();
                                                    bIsClick[3 * i + 1] = 1;
                                                    return 1;
                                                }
                                                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[628], uX + 195 * (v11 / 5) + 219, uY + 69 * (v11 % 5) + 72, mX, mY) )
                                                {
LABEL_66:
                                                    GSOUND::PlayClick();
                                                    bIsClick[3 * i + 2] = 1;
                                                    return 1;
                                                }
                                                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[630], uX + 195 * (v11 / 5) + 219, uY + 69 * (v11 % 5) + 94, mX, mY) )
                                                {
LABEL_68:
                                                    GSOUND::PlayClick();
                                                    bIsClick[3 * i + 3] = 1;
                                                    return 1;
                                                }
                                            }
                                        }
                                    }
                                    else if ( v4 == 4 )
                                    {
                                        for ( i = 10 * (mSkillPageType - 1); i < 10 * (mSkillPageType - 1) + 10; ++i )
                                        {
                                            if ( mMYINFO->mUseAvatar.aSkill[i][0] >= 1 )
                                            {
                                                v12 = i - 10 * (mSkillPageType - 1);
                                                if ( mMYINFO->mUseAvatar.aSkillPoint > 0 && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[315], uX + 195 * (v12 / 5) + 219, uY + 69 * (v12 % 5) + 56, mX, mY) )
                                                    goto LABEL_64;
                                                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[628], uX + 195 * (v12 / 5) + 219, uY + 69 * (v12 % 5) + 72, mX, mY) )
                                                    goto LABEL_66;
                                                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[630], uX + 195 * (v12 / 5) + 219, uY + 69 * (v12 % 5) + 94, mX, mY) )
                                                    goto LABEL_68;
                                            }
                                        }
                                    }
                                }
                                result = GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[317], uX, uY, mX, mY);
                            }
                        }
                    }
                    else
                    {
                        if ( mSkillPageType != 3 )
                        {
                            GSOUND::PlayClick();
                            mSkillPageType = 3;
                        }
                        result = 1;
                    }
                }
                else
                {
                    if ( mSkillPageType != 2 )
                    {
                        GSOUND::PlayClick();
                        mSkillPageType = 2;
                    }
                    result = 1;
                }
            }
            else
            {
                if ( mSkillPageType != 1 )
                {
                    GSOUND::PlayClick();
                    mSkillPageType = 1;
                }
                result = 1;
            }
        }
        else
        {
            if ( mSkillPageType )
            {
                GSOUND::PlayClick();
                mSkillPageType = 0;
            }
            result = 1;
        }
    }
    else
    {
        GSOUND::PlayClick();
        if ( mSkillPageType == 3 )
        {
            mCHOICEUI->Set( 4, 0, 0, v9 + 1, 0, 0, 0, 0, 0, 0, 0, 0 );
        }
        else if ( mCInnerAuto->mActive )
        {
            mCHOICEUI->Set( 22, 0, v9, mMYINFO->mUseAvatar.aSkill[v9][0], sLevel[v9], 0, 0, 0, 0, 0, 0, 0 );
        }
        else
        {
            mCHOICEUI->Set( 3, 0, v9, mMYINFO->mUseAvatar.aSkill[v9][0], sLevel[v9], 0, 0, 0, 0, 0, 0, 0 );
        }
        result = 1;
    }
    return result;
}

BOOL SKILLUI::LBUTTONUP( int mX, int mY )
{
    BOOL result;
    int v6;
    SKILL_INFO *v8;
    SKILL_INFO *v9;
    SKILL_INFO *v10;
    SKILL_INFO *v11;
    int i;
    int j;
    int v14;
    int v15;

    if ( !mActive )
        return 0;

    if ( mMYINFO->mUseAvatar.aAutoBuffTime > 0 && mActiveForAutoBuff == 1 )
    {
        mMYINFO->AdjustScreenCoord(3251, 375, 312, &uX, &uY);
        if ( bIsClick[121] )
        {
            bIsClick[121] = 0;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3252], uX + 37, uY + 279, mX, mY) )
            {
               mTRANSFER->T_CONTINUE_SKILL_STAT_SEND();
                Off();
                return 1;
            }
        }
        if ( bIsClick[122] )
        {
            bIsClick[122] = 0;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 7, uY + 6, mX, mY) )
            {
               mTRANSFER->T_CONTINUE_SKILL_STAT_SEND();
                mActiveForAutoBuff = 0;
                return 1;
            }
        }
    }

    mMYINFO->AdjustScreenCoord(317, 555, 182, &uX, &uY);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 438, uY + 6, mX, mY) )
            return 1;
        if ( mMYINFO->mUseAvatar.aAutoBuffTime > 0 && mActiveForAutoBuff == 1 )
           mTRANSFER->T_CONTINUE_SKILL_STAT_SEND();
        Off();
        return 1;
    }
    if ( mSkillPageType != 1 && mSkillPageType != 4 )
        goto LABEL_28;
    if ( bIsClick[123] )
    {
        bIsClick[123] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 172, uY + 410, mX, mY) )
            mSkillPageType = 1;
        return 1;
    }
    if ( bIsClick[124] )
    {
        bIsClick[124] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 270, uY + 410, mX, mY) )
            mSkillPageType = 4;
        result = 1;
    }
    else
    {
LABEL_28:
        v6 = mSkillPageType;
        if ( v6 >= 0 )
        {
            if ( v6 <= 2 )
            {
                for ( i = 10 * mSkillPageType; i < 10 * mSkillPageType + 10; ++i )
                {
                    if ( mMYINFO->mUseAvatar.aSkill[i][0] >= 1 )
                    {
                        v14 = i - 10 * mSkillPageType;
                        if ( mMYINFO->mUseAvatar.aSkillPoint > 0 && bIsClick[3 * i + 1] )
                        {
                            bIsClick[3 * i + 1] = 0;
                            if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[315], uX + 195 * (v14 / 5) + 219, uY + 69 * (v14 % 5) + 56, mX, mY) )
                                return 1;
                            v8 = mSKILL->Search(mMYINFO->mUseAvatar.aSkill[i][0]);
                            if ( !v8 )
                                return 1;
                            if ( mMYINFO->mUseAvatar.aSkill[i][1] < v8->sMaxUpgradePoint )
                            {
                                if ( !mMYINFO->mMoveZoneState )
                                {
                                    if ( !mMYINFO->mCheckSendItemPacket )
                                    {
                                        mPLAY->PROCESS_DATA_SEND_203(i);
                                        mMYINFO->mCheckSendItemPacket = 1;
                                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                                    }
                                }
                            }
                            else
                            {
                                mBASICUI->Insert1(66);
                            }
                            return 1;
                        }
                        if ( bIsClick[3 * i + 2] )
                        {
                            bIsClick[3 * i + 2] = 0;
                            if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[628], uX + 195 * (v14 / 5) + 219, uY + 69 * (v14 % 5) + 72, mX, mY) )
                                return 1;
                            if ( sLevel[i] == mMYINFO->mUseAvatar.aSkill[i][1] )
                                return 1;
                            v9 = mSKILL->Search(mMYINFO->mUseAvatar.aSkill[i][0]);
                            if ( !v9 )
                                return 1;
                            if ( v9->sLearnSkillPoint != v9->sMaxUpgradePoint )
                                ++sLevel[i];
                            return 1;
                        }
                        if ( bIsClick[3 * i + 3] )
                        {
                            bIsClick[3 * i + 3] = 0;
                            if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[630], uX + 195 * (v14 / 5) + 219, uY + 69 * (v14 % 5) + 94, mX, mY) )
                                return 1;
                            if ( sLevel[i] == 1 )
                                return 1;
                            v10 = mSKILL->Search(mMYINFO->mUseAvatar.aSkill[i][0]);
                            if ( !v10 )
                                return 1;
                            if ( v10->sLearnSkillPoint != v10->sMaxUpgradePoint )
                                --sLevel[i];
                            return 1;
                        }
                    }
                }
            }
            else if ( v6 == 4 )
            {
                for ( j = 10 * (mSkillPageType - 1); j < 10 * (mSkillPageType - 1) + 10; ++j )
                {
                    if ( mMYINFO->mUseAvatar.aSkill[j][0] >= 1 )
                    {
                        v15 = j - 10 * (mSkillPageType - 1);
                        if ( mMYINFO->mUseAvatar.aSkillPoint > 0 && bIsClick[3 * j + 1] )
                        {
                            bIsClick[3 * j + 1] = 0;
                            if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[315], uX + 195 * (v15 / 5) + 219, uY + 69 * (v15 % 5) + 56, mX, mY) )
                                return 1;
                            v11 = mSKILL->Search(mMYINFO->mUseAvatar.aSkill[j][0]);
                            if ( !v11 )
                                return 1;
                            if ( mMYINFO->mUseAvatar.aSkill[j][1] < v11->sMaxUpgradePoint )
                            {
                                if ( mMYINFO->mMoveZoneState )
                                    return 1;
                                if ( !mMYINFO->mCheckSendItemPacket )
                                {
                                    mPLAY->PROCESS_DATA_SEND_203(j);
                                    mMYINFO->mCheckSendItemPacket = 1;
                                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                                }
                            }
                            else mBASICUI->Insert1(66);
                            return 1;
                        }
                        if ( bIsClick[3 * j + 2] )
                        {
                            bIsClick[3 * j + 2] = 0;
                            if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[628], uX + 195 * (v15 / 5) + 219, uY + 69 * (v15 % 5) + 72, mX, mY) )
                                return 1;
                            if ( sLevel[j] != mMYINFO->mUseAvatar.aSkill[j][1] )
                                ++sLevel[j];
                            return 1;
                        }
                        if ( bIsClick[3 * j + 3] )
                        {
                            bIsClick[3 * j + 3] = 0;
                            if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[630], uX + 195 * (v15 / 5) + 219, uY + 69 * (v15 % 5) + 94, mX, mY) )
                                return 1;
                            if ( sLevel[j] != 1 )
                                --sLevel[j];
                            return 1;
                        }
                    }
                }
            }
        }
        result = 0;
    }
    return result;
}

BOOL SKILLUI::RBUTTONDOWN( int mX, int mY )
{
    return 0;
}

BOOL SKILLUI::RBUTTONUP( int mX, int mY )
{
    return 0;
}

BOOL SKILLUI::KEYBOARD( void )
{
    BOOL result;
    DWORD i, j;

    if ( mActive )
    {
        for ( i = 0; i < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[i].dwData & 0x80) == 0; ++i )
            ;
        if ( i == mGXD->mKeyboardBufferedDataNum )
        {
            result = 0;
        }
        else if ( mGXD->mKeyboardBufferedData[i].dwOfs == DIK_S )
        {
            Off();
            result = 1;
        }
        else
        {
            result = 0;
        }
    }
    else if ( mMAIN->mMainMode == 6 && mMAIN->mSubMode == 4 )
    {
        for ( j = 0; j < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[j].dwData & 0x80) == 0; ++j )
            ;
        if ( j == mGXD->mKeyboardBufferedDataNum )
        {
            result = 0;
        }
        else if ( mGXD->mKeyboardBufferedData[j].dwOfs == DIK_S )
        {
            mUI->OffAllSubUI(1);
            Set(0);
            result = 1;
        }
        else
        {
            result = 0;
        }
    }
    else
    {
        result = 0;
    }
    return result;
}

void SKILLUI::Draw( int mX, int mY )
{
    float v64;
    float v65;
    float v66;
    SKILL_INFO *v67;
    SKILL_INFO *v68;
    SKILL_INFO *v69;
    char tString[1000];
    int i, j;
    int v70, v71, v74, v75;

    if ( mActive )
    {
        if ( mMYINFO->mUseAvatar.aAutoBuffTime > 0 && mActiveForAutoBuff == 1 )
        {
            mMYINFO->AdjustScreenCoord(3251, 375, 312, &uX, &uY);
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3251], uX, uY, mX, mY) )
                mPOINTER->Set(0);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3251], uX, uY);
            for ( i = 0; i < 8; ++i )
            {
                if ( mMYINFO->mUseAvatar.aAutoBuffSkill[i][0] > 0 )
                {
                    v67 = mSKILL->Search(mMYINFO->mUseAvatar.aAutoBuffSkill[i][0]);
                    if (v67)
                    {
                        GIMAGE2D::Display(&mGDATA->mUI_ICON[v67->sDataNumber2D - 1], uX + 76 * (i / 4) + 27, uY + 54 * (i & 0x80000003) + 44);
                        v64 = mMYINFO->mUseAvatar.aAutoBuffSkill[i][1] * 11.0f / v67->sMaxUpgradePoint;
                    }
                    else
                    {
                        v64 = 0.0f;
                    }
                    v75 = (int)v64 + 616;
                    if ( v75 > 627 )
                        v75 = 627;
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[v75], uX + 76 * (i / 4) + 50, uY + 54 * (i & 0x80000003) + 68);
                }
            }
            if ( bIsClick[121] )
            {
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3252], uX + 37, uY + 279, mX, mY) )
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3254], uX + 37, uY + 279);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3252], uX + 37, uY + 279, mX, mY) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3253], uX + 37, uY + 279);
            }
            else
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3252], uX + 37, uY + 279);
            }
            if ( bIsClick[122] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 7, uY + 6, mX, mY) )
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 7, uY + 6);
        }
        mMYINFO->AdjustScreenCoord(317, 555, 182, &uX, &uY);
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[317], uX, uY, mX, mY) )
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[317], uX, uY);
        switch ( mSkillPageType )
        {
            case 0:
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[318], uX + 36, uY + 18);
                break;
            case 1:
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[319], uX + 134, uY + 18);
                sprintf(tString, "%d / %d", 1, 2);
                mUTIL->DrawFont2D(tString, (uX + 230) - mUTIL->ReturnStringLength(tString) / 2, (uY + 414), 3);
                break;
            case 2:
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[320], uX + 232, uY + 18);
                break;
            case 3:
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[657], uX, uY);
                break;
            case 4:
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[319], uX + 134, uY + 18);
                sprintf(tString, "%d / %d", 2, 2);
                mUTIL->DrawFont2D(tString, (uX + 230) - mUTIL->ReturnStringLength(tString) / 2, (uY + 414), 3);
                break;
            default:
                break;
        }
        switch ( mSkillPageType )
        {
            case 0:
            case 1:
            case 2:
                for ( j = 10 * mSkillPageType; j < 10 * mSkillPageType + 10; ++j )
                {
                    if ( mMYINFO->mUseAvatar.aSkill[j][0] >= 1 )
                    {
                        v74 = j - 10 * mSkillPageType;
                        v68 = mSKILL->Search(mMYINFO->mUseAvatar.aSkill[j][0]);
                        if ( v68 )
                        {
                            v75 = v68->sDataNumber2D - 1;
                            if ( mCHOICEUI->mActive && mCHOICEUI->cType == 3 && mMYINFO->mUseAvatar.aSkill[j][0] == mCHOICEUI->cInv[0] )
                                ++v75;
                            GIMAGE2D::Display(&mGDATA->mUI_ICON[v75], uX + 195 * (v74 / 5) + 54, uY + 69 * (v74 % 5) + 60);
                            v65 = sLevel[j] * 11.0f / v68->sMaxUpgradePoint;
                            v75 = (int)v65 + 616;
                            if ( v75 > 627 )
                                v75 = 627;
                            if ( v68->sLearnSkillPoint != v68->sMaxUpgradePoint )
                                GIMAGE2D::Display(&mGDATA->mUI_MAIN[v75], uX + 195 * (v74 / 5) + 78, uY + 69 * (v74 % 5) + 84);
                            strcpy(tString, aEmptyChar);
                            switch ( v68->sTribeInfo[1] )
                            {
                                case 2:
                                case 3:
                                case 4:
                                case 5:
                                case 6:
                                case 7:
                                case 8:
                                case 9:
                                case 10:
                                    strcpy(tString, mMESSAGE->Return(121 + v68->sTribeInfo[1]));
                                    break;
                                default:
                                    break;
                            }
                            mUTIL->DrawFont2D(tString, (uX + 195 * (v74 / 5) + 163) - mUTIL->ReturnStringLength(tString) / 2, (uY + 69 * (v74 % 5) + 61), 1);
                            strcpy(tString, v68->sName);
                            mUTIL->DrawFont2D(tString, (uX + 195 * (v74 / 5) + 163) - mUTIL->ReturnStringLength(tString) / 2, (uY + 69 * (v74 % 5) + 80), 1);
                            v70 = mFACTOR->GetBonusSkillValue(v68->sIndex);
                            if ( v70 <= 0 )
                            {
                                sprintf(tString, "%s : %d/%d", mMESSAGE->Return(132), sLevel[j], mMYINFO->mUseAvatar.aSkill[j][1]);
                            }
                            else
                            {
                                sprintf(tString, "%s : %d/%d(+%d)", mMESSAGE->Return(132), sLevel[j], mMYINFO->mUseAvatar.aSkill[j][1], v70);
                            }
                            mUTIL->DrawFont2D(tString, (uX + 195 * (v74 / 5) + 163) - mUTIL->ReturnStringLength(tString) / 2, (uY + 69 * (v74 % 5) + 99), 8);
                            if ( mMYINFO->mUseAvatar.aSkillPoint > 0 )
                            {
                                if ( bIsClick[3 * j + 1] )
                                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[316], uX + 195 * (v74 / 5) + 219, uY + 69 * (v74 % 5) + 56);
                                else
                                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[315], uX + 195 * (v74 / 5) + 219, uY + 69 * (v74 % 5) + 56);
                            }
                            if ( bIsClick[3 * j + 2] )
                                GIMAGE2D::Display(&mGDATA->mUI_MAIN[629], uX + 195 * (v74 / 5) + 219, uY + 69 * (v74 % 5) + 72);
                            else
                                GIMAGE2D::Display(&mGDATA->mUI_MAIN[628], uX + 195 * (v74 / 5) + 219, uY + 69 * (v74 % 5) + 72);
                            if ( bIsClick[3 * j + 3] )
                                GIMAGE2D::Display(&mGDATA->mUI_MAIN[631], uX + 195 * (v74 / 5) + 219, uY + 69 * (v74 % 5) + 94);
                            else
                                GIMAGE2D::Display(&mGDATA->mUI_MAIN[630], uX + 195 * (v74 / 5) + 219, uY + 69 * (v74 % 5) + 94);
                        }
                    }
                }
                break;
            case 3:
                for ( j = 0; j < 9; ++j )
                {
                    v75 = ReturnEmoticonImageIndex(j + 1);
                    if ( mCHOICEUI->mActive && mCHOICEUI->cType == 4 && j + 1 == mCHOICEUI->cInv[0] )
                        GIMAGE2D::Display(&mGDATA->mUI_ICON[++v75], uX + 195 * (j / 5) + 54, uY + 69 * (j % 5) + 60);
                }
                break;
            case 4:
                for ( j = 10 * (mSkillPageType - 1); j < 10 * (mSkillPageType - 1) + 10; ++j )
                {
                    if ( mMYINFO->mUseAvatar.aSkill[j][0] >= 1 )
                    {
                        v74 = j - 10 * (mSkillPageType - 1);
                        v69 = mSKILL->Search(mMYINFO->mUseAvatar.aSkill[j][0]);
                        if ( v69 )
                        {
                            v75 = v69->sDataNumber2D - 1;
                            if ( mCHOICEUI->mActive && mCHOICEUI->cType == 3 && mMYINFO->mUseAvatar.aSkill[j][0] == mCHOICEUI->cInv[0] )
                                ++v75;
                            GIMAGE2D::Display(&mGDATA->mUI_ICON[v75], uX + 195 * (v74 / 5) + 54, uY + 69 * (v74 % 5) + 60);
                            v66 = sLevel[j] * 11.0f / v69->sMaxUpgradePoint;
                            v75 = (int)v66 + 616;
                            if ( v75 > 627 )
                                v75 = 627;
                            GIMAGE2D::Display(&mGDATA->mUI_MAIN[v75], uX + 195 * (v74 / 5) + 78, uY + 69 * (v74 % 5) + 84);
                            strcpy(tString, aEmptyChar);
                            switch ( v69->sTribeInfo[1] )
                            {
                                case 2:
                                case 3:
                                case 4:
                                case 5:
                                case 6:
                                case 7:
                                case 8:
                                case 9:
                                case 10:
                                    strcpy(tString, mMESSAGE->Return(121 + v69->sTribeInfo[1]));
                                    break;
                                default:
                                    break;
                            }
                            mUTIL->DrawFont2D(tString, (uX + 195 * (v74 / 5) + 163) - mUTIL->ReturnStringLength(tString) / 2, (uY + 69 * (v74 % 5) + 61), 1);
                            strcpy(tString, v69->sName);
                            mUTIL->DrawFont2D(tString, (uX + 195 * (v74 / 5) + 163) - mUTIL->ReturnStringLength(tString) / 2, (uY + 69 * (v74 % 5) + 80), 1);
                            v71 = mFACTOR->GetBonusSkillValue(v69->sIndex);
                            if ( v71 <= 0 )
                            {
                                sprintf(tString, "%s : %d/%d", mMESSAGE->Return(132), sLevel[j], mMYINFO->mUseAvatar.aSkill[j][1]);
                            }
                            else
                            {
                                sprintf(tString, "%s : %d/%d(+%d)", mMESSAGE->Return(132), sLevel[j], mMYINFO->mUseAvatar.aSkill[j][1], v71);
                            }
                            mUTIL->DrawFont2D(tString, (uX + 195 * (v74 / 5) + 163) - mUTIL->ReturnStringLength(tString) / 2, (uY + 69 * (v74 % 5) + 99), 8);
                            if ( mMYINFO->mUseAvatar.aSkillPoint > 0 )
                            {
                                if ( bIsClick[3 * j + 1] )
                                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[316], uX + 195 * (v74 / 5) + 219, uY + 69 * (v74 % 5) + 56);
                                else
                                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[315], uX + 195 * (v74 / 5) + 219, uY + 69 * (v74 % 5) + 56);
                            }
                            if ( bIsClick[3 * j + 2] )
                                GIMAGE2D::Display(&mGDATA->mUI_MAIN[629], uX + 195 * (v74 / 5) + 219, uY + 69 * (v74 % 5) + 72);
                            else
                                GIMAGE2D::Display(&mGDATA->mUI_MAIN[628], uX + 195 * (v74 / 5) + 219, uY + 69 * (v74 % 5) + 72);
                            if ( bIsClick[3 * j + 3] )
                                GIMAGE2D::Display(&mGDATA->mUI_MAIN[631], uX + 195 * (v74 / 5) + 219, uY + 69 * (v74 % 5) + 94);
                            else
                                GIMAGE2D::Display(&mGDATA->mUI_MAIN[630], uX + 195 * (v74 / 5) + 219, uY + 69 * (v74 % 5) + 94);
                        }
                    }
                }
                break;
            default:
                break;
        }
        sprintf(tString, "%s : %d", mMESSAGE->Return(133), mMYINFO->mUseAvatar.aSkillPoint);
        mUTIL->DrawFont2D(tString, (uX + 89) - mUTIL->ReturnStringLength(tString) / 2, (uY + 413), 3);
        if ( bIsClick[0] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 438, uY + 6);
        if ( bIsClick[123] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 172, uY + 410);
        if ( bIsClick[124] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 270, uY + 410);
    }
}

BOOL SKILLUI::DrawForRollover( int mX, int mY )
{
    int v4;
    int v5;
    int v6;
    int v7;
    int v9;
    int v10;
    int v11;
    float v12;
    float v13;
    SKILL_INFO *v14;
    SKILL_INFO *v15;
    int v16;
    int v17;

    if ( !mActive )
        return 0;
    if ( mMYINFO->mUseAvatar.aAutoBuffTime > 0 && mActiveForAutoBuff == 1 )
    {
        mMYINFO->AdjustScreenCoord(3251, 375, 312, &uX, &uY);
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3251], uX, uY, mX, mY) )
            mPOINTER->Set(0);
        v9 = GetContinueSkillIndex( mX, mY );
        if ( v9 >= 0 )
        {
            v4 = mMYINFO->mUseAvatar.aAutoBuffSkill[v9][1] + mFACTOR->GetBonusSkillValue(mMYINFO->mUseAvatar.aAutoBuffSkill[v9][0]);
            DrawSkillInfo(mX, mY, mMYINFO->mUseAvatar.aAutoBuffSkill[v9][0], v4);
            return 1;
        }
    }
    mMYINFO->AdjustScreenCoord(317, 555, 182, &uX, &uY);
    v7 = mSkillPageType;
    if ( v7 < 0 )
        return 0;
    if ( v7 > 2 )
    {
        if ( v7 == 4 )
        {
            v11 = GetSkillIndex1( mX, mY );
            if ( v11 != -1 )
            {
                v15 = mSKILL->Search(mMYINFO->mUseAvatar.aSkill[v11][0]);
                if ( v15 )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_ICON[v15->sDataNumber2D], uX + 195 * ((v11 - 10 * (mSkillPageType - 1)) / 5) + 54, uY + 69 * ((v11 - 10 * (mSkillPageType - 1)) % 5) + 60);
                    v13 = sLevel[v11] * 11.0f / v15->sMaxUpgradePoint;
                    v17 = (int)v13 + 616;
                    if ( v17 > 627 )
                        v17 = 627;
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[v17], uX + 195 * ((v11 - 10 * (mSkillPageType - 1)) / 5) + 78, uY + 69 * ((v11 - 10 * (mSkillPageType - 1)) % 5) + 84);
                    v6 = sLevel[v11] + mFACTOR->GetBonusSkillValue(mMYINFO->mUseAvatar.aSkill[v11][0]);
                    DrawSkillInfo(mX, mY, mMYINFO->mUseAvatar.aSkill[v11][0], v6);
                    return 1;
                }
            }
        }
        return 0;
    }
    v10 = GetSkillIndex1( mX, mY );
    if ( v10 == -1 )
        return 0;
    v14 = mSKILL->Search(mMYINFO->mUseAvatar.aSkill[v10][0]);
    if ( !v14 )
        return 0;
    GIMAGE2D::Display(&mGDATA->mUI_ICON[v14->sDataNumber2D], uX + 195 * ((v10 - 10 * mSkillPageType) / 5) + 54, uY + 69 * ((v10 - 10 * mSkillPageType) % 5) + 60);
    v12 = sLevel[v10] * 11.0f / v14->sMaxUpgradePoint;
    v16 = (int)v12 + 616;
    if ( v16 > 627 )
        v16 = 627;
    if ( v14->sLearnSkillPoint != v14->sMaxUpgradePoint )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[v16], uX + 195 * ((v10 - 10 * mSkillPageType) / 5) + 78, uY + 69 * ((v10 - 10 * mSkillPageType) % 5) + 84);
    v5 = sLevel[v10] + mFACTOR->GetBonusSkillValue(mMYINFO->mUseAvatar.aSkill[v10][0]);
    DrawSkillInfo(mX, mY, mMYINFO->mUseAvatar.aSkill[v10][0], v5);
    return 1;
}

BOOL SKILLUI::CheckPossibleActionSkill( int a2, int a3 )
{
    float v3;
    ITEM_INFO *v4;
    SKILL_INFO *v5;
    int i, j;

    for ( i = 0; i < 40 && (mMYINFO->mUseAvatar.aSkill[i][0] < 1 || mMYINFO->mUseAvatar.aSkill[i][0] != a2 || mMYINFO->mUseAvatar.aSkill[i][1] < a3); ++i )
        ;
    if ( i == 40 )
        return 0;
    for ( j = 0; j < 14 && (mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][j][2] != 1 || mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][j][1] != a3 && 
        mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][j][0] != a2 ); ++j 
        )
        ;
    if ( j == 14 )
        return 0;
    v5 = mSKILL->Search(a2);
    if ( !v5 )
        return 0;
    if ( v5->sTribeInfo[0] != 1 && v5->sTribeInfo[0] - 2 != mMYINFO->mUseAvatar.aPreviousTribe )
        return 0;
    if ( v5->sTribeInfo[1] == 1 )
        goto LABEL_27;
    v4 = mITEM->Search(mMYINFO->mUseAvatar.aEquip[7][0]);
    if ( !v4 )
        return 0;
    if ( v5->sTribeInfo[1] != v4->iSort - 11 )
        return 0;
LABEL_27:
    v3 = mSKILL->ReturnSkillValue(a2, a3, 1);
    return mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue >= int(float(100 - mFACTOR->GetReduceManaRatio()) * v3 * 0.01f);
}

int SKILLUI::ReturnEmoticonImageIndex(int a1)
{
    int result;

    switch ( a1 )
    {
        case 1:
            result = 600;
            break;
        case 2:
            result = 605;
            break;
        case 3:
            result = 610;
            break;
        case 4:
            result = 615;
            break;
        case 5:
            result = 620;
            break;
        case 6:
            result = 625;
            break;
        case 7:
            result = 630;
            break;
        case 8:
            result = 635;
            break;
        case 9:
            result = 640;
            break;
        default:
            result = -1;
            break;
    }
    return result;
}

int SKILLUI::GetSkillIndex1( int mX, int mY )
{
    int result;
    int i;

    if ( !mActive )
        return -1;
    mMYINFO->AdjustScreenCoord(317, 555, 182, &uX, &uY);
    for ( i = 0; i < 10 && (mX < uX + 195 * (i / 5) + 54 || mX > uX + 195 * (i / 5) + 94 || mY < uY + 69 * (i % 5) + 60 || mY > uY + 69 * (i % 5) + 110); ++i )
        ;
    if ( i == 10 )
        return -1;
    switch ( mSkillPageType )
    {
        case 0:
        case 1:
        case 2:
            if ( mMYINFO->mUseAvatar.aSkill[10 * mSkillPageType][2 * i] <= 0 )
                goto LABEL_21;
            result = i + 10 * mSkillPageType;
            break;
        case 3:
            if ( i >= 9 )
                goto LABEL_21;
            result = i;
            break;
        case 4:
            if ( mMYINFO->mUseAvatar.aStoreItem[1][5 * mSkillPageType + 23][2 * i] <= 0 )
                goto LABEL_21;
            result = i + 10 * (mSkillPageType - 1);
            break;
        default:
LABEL_21:
            result = -1;
            break;
    }
    return result;
}

int SKILLUI::GetContinueSkillIndex( int mX, int mY )
{
    int i, j;

    if ( !mActive )
        return -1;
    mMYINFO->AdjustScreenCoord(3251, 375, 312, &uX, &uY);
    for ( i = 0; i < 2; ++i )
    {
        for ( j = 0; j < 4; ++j )
        {
            if ( mX >= uX + 76 * i + 27 && mX <= uX + 76 * i + 103 && mY >= uY + 54 * j + 44 && mY <= uY + 54 * j + 98 )
                return j + 4 * i;
        }
    }
    return -1;
}

BOOL SKILLUI::CheckAbleContinueSkill( int sIndex, int sLevel )
{
    int i;

    if ( !mActive )
        return 0;
    for ( i = 0; i < 40 && (mMYINFO->mUseAvatar.aSkill[i][0] < 1 || mMYINFO->mUseAvatar.aSkill[i][0] != sIndex || mMYINFO->mUseAvatar.aSkill[i][1] < sLevel); ++i )
        ;
    if ( i == 40 )
        return 0;
    return sIndex == 7 || sIndex == 11 || sIndex == 15 || sIndex == 19 || sIndex == 26 || sIndex == 30 || sIndex == 34 || sIndex == 38 || sIndex == 45 || sIndex == 49 || sIndex == 53 || sIndex == 57 || sIndex == 83 || sIndex == 103 || sIndex == 104 || sIndex == 105 || sIndex == 84 || sIndex == 82;
}

void SKILLUI::DrawSkillInfo( int mX, int mY, int sIndex, int sLevel )
{
    char *v4; // eax
    char *v5; // eax
    char *v6; // eax
    char *v7; // eax
    char *v8; // eax
    char *v9; // eax
    char *v10; // eax
    char *v11; // eax
    char *v12; // eax
    char *v13; // eax
    char *v14; // eax
    char *v15; // eax
    char *v16; // eax
    char *v17; // eax
    char *v18; // eax
    char *v19; // eax
    char *v20; // eax
    char *v21; // eax
    char *v22; // eax
    char *v23; // eax
    char *v24; // eax
    char *v25; // eax
    double v26; // st7
    char *v27; // eax
    char *v28; // eax
    char *v29; // eax
    char *v30; // eax
    char *v31; // eax
    char *v32; // eax
    char *v33; // eax
    char *v34; // eax
    char *v35; // eax
    char *v36; // eax
    char *v37; // eax
    char *v38; // eax
    char *v39; // eax
    char *v40; // eax
    char *v41; // eax
    char *v42; // eax
    char *v43; // eax
    char *v44; // eax
    char *v45; // eax
    char *v46; // eax
    char *v47; // eax
    char *v48; // eax
    char *v49; // eax
    char *v50; // eax
    signed int v51; // eax
    int v52; // ax
    float v53; // [esp+0h] [ebp-2954h]
    float v54; // [esp+0h] [ebp-2954h]
    float v55; // [esp+0h] [ebp-2954h]
    float v56; // [esp+4h] [ebp-2950h]
    float v57; // [esp+4h] [ebp-2950h]
    float v58; // [esp+4h] [ebp-2950h]
    float v59; // [esp+4h] [ebp-2950h]
    float v60; // [esp+4h] [ebp-2950h]
    float v61; // [esp+4h] [ebp-2950h]
    float v62; // [esp+4h] [ebp-2950h]
    float v63; // [esp+4h] [ebp-2950h]
    float v64; // [esp+4h] [ebp-2950h]
    float v65; // [esp+4h] [ebp-2950h]
    float v66; // [esp+4h] [ebp-2950h]
    float v67; // [esp+4h] [ebp-2950h]
    float v68; // [esp+4h] [ebp-2950h]
    float v69; // [esp+4h] [ebp-2950h]
    float v70; // [esp+4h] [ebp-2950h]
    float v71; // [esp+4h] [ebp-2950h]
    float v72; // [esp+4h] [ebp-2950h]
    float v73; // [esp+4h] [ebp-2950h]
    float v74; // [esp+4h] [ebp-2950h]
    float v75; // [esp+4h] [ebp-2950h]
    float v76; // [esp+4h] [ebp-2950h]
    float v77; // [esp+4h] [ebp-2950h]
    float v78; // [esp+4h] [ebp-2950h]
    float v79; // [esp+4h] [ebp-2950h]
    int v80; // [esp+8h] [ebp-294Ch]
    int v81; // [esp+8h] [ebp-294Ch]
    char *v82; // [esp+8h] [ebp-294Ch]
    char *v83; // [esp+8h] [ebp-294Ch]
    int v84; // [esp+8h] [ebp-294Ch]
    char *v85; // [esp+8h] [ebp-294Ch]
    int v86; // [esp+8h] [ebp-294Ch]
    int v87; // [esp+24h] [ebp-2930h]
    int v88; // [esp+24h] [ebp-2930h]
    SKILL_INFO *v89; // [esp+28h] [ebp-292Ch]
    int tColorNumber; // [esp+2Ch] [ebp-2928h]
    int v91; // [esp+30h] [ebp-2924h]
    int v92; // [esp+30h] [ebp-2924h]
    int v93; // [esp+30h] [ebp-2924h]
    int v94; // [esp+30h] [ebp-2924h]
    int v95; // [esp+30h] [ebp-2924h]
    char v96[100][101]; // [esp+34h] [ebp-2920h] BYREF
    int v97[100]; // [esp+27B4h] [ebp-1A0h]
    int i; // [esp+2944h] [ebp-10h]
    int v99; // [esp+2948h] [ebp-Ch]
    int v100; // [esp+294Ch] [ebp-8h]
    int j; // [esp+2950h] [ebp-4h]
    int a1a; // [esp+295Ch] [ebp+8h]
    int arg4a; // [esp+2960h] [ebp+Ch]

    v89 = mSKILL->Search(sIndex);
    if ( v89 )
    {
        strcpy(v96[0], v89->sName);
        v97[0] = 3;
        strcpy(v96[1], aEmptyChar);
        v91 = 2;
        v87 = 0;
        for ( i = 0; i < 10; ++i )
        {
            if ( strcmp(v89->sDescription[i], aEmptyChar) )
            {
                strcpy(v96[v91], v89->sDescription[i]);
                v97[v91++] = 1;
                v87 = 1;
            }
        }
        if ( v87 )
            strcpy(v96[v91++], aEmptyChar);
        switch ( v89->sTribeInfo[0] )
        {
            case 1:
                v4 = mMESSAGE->Return(1062);
                strcpy(v96[v91], v4);
                v97[v91++] = 1;
                break;
            case 2:
                v5 = mMESSAGE->Return(1063);
                strcpy(v96[v91], v5);
                v97[v91++] = 1;
                break;
            case 3:
                v6 = mMESSAGE->Return(1064);
                strcpy(v96[v91], v6);
                v97[v91++] = 1;
                break;
            case 4:
                v7 = mMESSAGE->Return(1065);
                strcpy(v96[v91], v7);
                v97[v91++] = 1;
                break;
        }
        v88 = 0;
        switch ( v89->sTribeInfo[1] )
        {
            case 1:
                v88 = 1;
                break;
            case 2:
                v8 = mMESSAGE->Return(1066);
                strcpy(v96[v91], v8);
                v97[v91++] = 5;
                v88 = 1;
                break;
            case 3:
                v9 = mMESSAGE->Return(1067);
                strcpy(v96[v91], v9);
                v97[v91++] = 5;
                v88 = 1;
                break;
            case 4:
                v10 = mMESSAGE->Return(1068);
                strcpy(v96[v91], v10);
                v97[v91++] = 5;
                v88 = 1;
                break;
            case 5:
                v11 = mMESSAGE->Return(1069);
                strcpy(v96[v91], v11);
                v97[v91++] = 5;
                v88 = 1;
                break;
            case 6:
                v12 = mMESSAGE->Return(1070);
                strcpy(v96[v91], v12);
                v97[v91++] = 5;
                v88 = 1;
                break;
            case 7:
                v13 = mMESSAGE->Return(1071);
                strcpy(v96[v91], v13);
                v97[v91++] = 5;
                v88 = 1;
                break;
            case 8:
                v14 = mMESSAGE->Return(1072);
                strcpy(v96[v91], v14);
                v97[v91++] = 5;
                v88 = 1;
                break;
            case 9:
                v15 = mMESSAGE->Return(1073);
                strcpy(v96[v91], v15);
                v97[v91++] = 5;
                v88 = 1;
                break;
            case 10:
                v16 = mMESSAGE->Return(1074);
                strcpy(v96[v91], v16);
                v97[v91++] = 5;
                v88 = 1;
                break;
        }
        if ( v88 )
            strcpy(v96[v91++], aEmptyChar);
        v80 = v89->sLearnSkillPoint;
        v17 = mMESSAGE->Return(1075);
        sprintf(v96[v91], "%s : %d", v17, v80);
        v97[v91] = 1;
        v92 = v91 + 1;
        v81 = v89->sMaxUpgradePoint;
        v18 = mMESSAGE->Return(1076);
        sprintf(v96[v92], "%s : %d", v18, v81);
        v97[v92] = 1;
        v93 = v92 + 1;
        if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 1) > 0.0f )
        {
            v56 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 1);
            v19 = mMESSAGE->Return(1077);
            sprintf(v96[v93], "%s : %.2f", v19, v56);
            v97[v93++] = 1;
        }
        strcpy(v96[v93], aEmptyChar);
        v94 = v93 + 1;
        switch ( v89->sIndex )
        {
            case 1:
            case 20:
            case 39:
                if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 2) > 0.0f )
                {
                    v82 = mMESSAGE->Return(1080);
                    v53 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 2);
                    v20 = mMESSAGE->Return(1078);
                    sprintf(v96[v94], "%s : %.2f%s", v20, v53, v82);
                    v97[v94++] = 28;
                }
                if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 3) > 0.0f )
                {
                    v83 = mMESSAGE->Return(1080);
                    v54 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 3);
                    v21 = mMESSAGE->Return(1079);
                    sprintf(v96[v94], "%s : %.2f%s", v21, v54, v83);
                    v97[v94++] = 28;
                }
                break;
            case 106:
            case 108:
            case 110:
                if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 2) > 0.0f )
                {
                    v57 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 2);
                    v22 = mMESSAGE->Return(1109);
                    sprintf(v96[v94], "%s : %.2f", v22, v57);
                    v97[v94++] = 28;
                }
                break;
            case 107:
            case 109:
            case 111:
                if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 3) > 0.0f )
                {
                    v58 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 3);
                    v23 = mMESSAGE->Return(1110);
                    sprintf(v96[v94], "%s : %.2f", v23, v58);
                    v97[v94++] = 28;
                }
                break;
        }
        if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 4) > 0.0f )
        {
            v59 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 4);
            v24 = mMESSAGE->Return(1081);
            sprintf(v96[v94], "%s : %.2f(%%)", v24, v59);
            v97[v94++] = 28;
        }
        if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 5) > 0.0f )
        {
            v60 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 5);
            v25 = mMESSAGE->Return(1082);
            sprintf(v96[v94], "%s : %.2f(%%)", v25, v60);
            v97[v94] = 28;
            v95 = v94 + 1;
            v26 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 5);
            v27 = mMESSAGE->Return(1083);
            sprintf(v96[v95], "%s : %.2f(%%)", v27, v26 + v26);
            v97[v95] = 28;
            v94 = v95 + 1;
        }
        if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 6) > 0.0f )
        {
            v61 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 6) * 0.1000000014901161f;
            v28 = mMESSAGE->Return(1084);
            sprintf(v96[v94], "%s : %.2f(m)", v28, v61);
            v97[v94++] = 28;
        }
        switch ( v89->sAttackType )
        {
            case 2:
                v29 = mMESSAGE->Return(1087);
                sprintf(v96[v94], "%s", v29);
                v97[v94++] = 38;
                break;
            case 3:
                v84 = v89->sTotalHitNumber;
                v30 = mMESSAGE->Return(1088);
                sprintf(v96[v94], "%s(%d)", v30, v84);
                v97[v94++] = 38;
                break;
            case 4:
            case 5:
                v31 = mMESSAGE->Return(1089);
                sprintf(v96[v94], "%s", v31);
                v97[v94++] = 38;
                break;
        }
        if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 7) > 0.0f )
        {
            v62 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 7);
            v32 = mMESSAGE->Return(1090);
            sprintf(v96[v94], "%s : %.2f(%%)", v32, v62);
            v97[v94++] = 38;
        }
        if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 8) > 0.0f )
        {
            v63 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 8);
            v33 = mMESSAGE->Return(1091);
            sprintf(v96[v94], "%s : %.2f(%%)", v33, v63);
            v97[v94++] = 38;
        }
        if ( v89->sValidRadius > 1 )
        {
            v64 = v89->sValidRadius * 0.1000000014901161f;
            v34 = mMESSAGE->Return(1111);
            sprintf(v96[v94], "%s : %.2f(m)", v34, v64);
            v97[v94++] = 39;
        }
        if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 10) > 0.0f )
        {
            v85 = mMESSAGE->Return(1080);
            v55 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 10);
            v35 = mMESSAGE->Return(1097);
            sprintf(v96[v94], "%s : %.2f%s", v35, v55, v85);
            v97[v94++] = 40;
        }
        if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 11) > 0.0f )
        {
            v65 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 11);
            v36 = mMESSAGE->Return(1086);
            sprintf(v96[v94], "%s %.2f(%%)", v36, v65);
            v97[v94++] = 27;
        }
        if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 12) > 0.0f )
        {
            v66 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 12);
            v37 = mMESSAGE->Return(1098);
            sprintf(v96[v94], "%s : %.2f(%%)", v37, v66);
            v97[v94++] = 27;
        }
        if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 13) > 0.0f )
        {
            v67 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 13);
            v38 = mMESSAGE->Return(1099);
            sprintf(v96[v94], "%s : %.2f(%%)", v38, v67);
            v97[v94++] = 27;
        }
        if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 14) > 0.0f )
        {
            v68 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 14);
            v39 = mMESSAGE->Return(1100);
            sprintf(v96[v94], "%s : %.2f(%%)", v39, v68);
            v97[v94++] = 27;
        }
        if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 15) > 0.0f )
        {
            v69 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 15);
            v40 = mMESSAGE->Return(1101);
            sprintf(v96[v94], "%s : %.2f(%%)", v40, v69);
            v97[v94++] = 27;
        }
        if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 16) > 0.0f )
        {
            v70 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 16);
            v41 = mMESSAGE->Return(1104);
            sprintf(v96[v94], "%s : %.2f(%%)", v41, v70);
            v97[v94++] = 27;
        }
        if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 17) > 0.0f )
        {
            v71 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 17);
            v42 = mMESSAGE->Return(1105);
            sprintf(v96[v94], "%s : %.2f(%%)", v42, v71);
            v97[v94++] = 27;
        }
        if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 18) > 0.0f )
        {
            v72 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 18);
            v43 = mMESSAGE->Return(1103);
            sprintf(v96[v94], "%s : %.2f(%%)", v43, v72);
            v97[v94++] = 27;
        }
        if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 19) > 0.0f )
        {
            v73 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 19);
            v44 = mMESSAGE->Return(1102);
            sprintf(v96[v94], "%s : %.2f(%%)", v44, v73);
            v97[v94++] = 27;
        }
        if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 20) > 0.0f )
        {
            v74 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 20);
            v45 = mMESSAGE->Return(1106);
            sprintf(v96[v94], "%s : %.2f(%%)", v45, v74);
            v97[v94++] = 27;
        }
        if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 21) > 0.0f )
        {
            v75 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 21);
            v46 = mMESSAGE->Return(1108);
            sprintf(v96[v94], "%s : %.2f(%%)", v46, v75);
            v97[v94++] = 27;
        }
        if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 22) > 0.0f )
        {
            v76 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 22);
            v47 = mMESSAGE->Return(1107);
            sprintf(v96[v94], "%s : %.2f(%%)", v47, v76);
            v97[v94++] = 27;
        }
        if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 23) > 0.0f )
        {
            v77 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 23) * 0.1000000014901161f;
            v48 = mMESSAGE->Return(1092);
            sprintf(v96[v94], "%s : %.2f(%%)", v48, v77);
            v97[v94++] = 2;
        }
        if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 24) > 0.0f )
        {
            v78 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 24);
            v49 = mMESSAGE->Return(1093);
            sprintf(v96[v94], "%s : %.2f(%%)", v49, v78);
            v97[v94++] = 2;
        }
        if ( mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 25) > 0.0f )
        {
            v79 = mSKILL->ReturnSkillValue(v89->sIndex, sLevel, 25) * 0.1000000014901161f;
            v50 = mMESSAGE->Return(1094);
            sprintf(v96[v94], "%s : %.2f(%%)", v50, v79);
            v97[v94++] = 2;
        }
        v99 = 0;
        for ( i = 0; i < v94; ++i )
        {
            v51 = strlen(v96[i]);
            if ( v51 > v99 )
                v99 = strlen(v96[i]);
        }
        a1a = mX - 13 * ((v99 - 1) / 2 + 1);
        arg4a = mY - 15 * (v94 + 2) / 2;
        for ( i = 0; i < v94 + 2; ++i )
        {
            for ( j = 0; j < (v99 - 1) / 2 + 1; ++j )
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2424], a1a + 13 * j, arg4a + 15 * i);
        }
        v100 = a1a + 13 * ((v99 - 1) / 2 + 1) / 2;
        tColorNumber = arg4a + 16;
        for ( i = 0; i < v94; ++i )
        {
            v86 = v97[i];
            v52 = mUTIL->ReturnStringLength(v96[i]);
            mUTIL->DrawFont2D(v96[i], v100 - v52 / 2, tColorNumber, v86);
            tColorNumber += 15;
        }
    }
}

#pragma endregion SKILLUI
