#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC024
//b4g enter
void NPCUI::Init_024( void )
{
    CheckPermit(mPLAY->mWorldInfo.mFourGuildState[mMYINFO->mUseAvatar.aTribe]);
}

void NPCUI::LButtonDown_024( int mX, int mY )
{
}

void NPCUI::LButtonUp_024( int mX, int mY )
{
}

void NPCUI::Draw_024( int mX, int mY )
{
}

void NPCUI::DrawForRollover_024( int mX, int mY )
{
}

BOOL NPCUI::CheckPermit( int tFoudGuildIndex )
{
    BOOL result;
    float tCoord[3];

    tCoord[0] = 0.0f;
    tCoord[1] = 0.0f;
    tCoord[2] = 0.0f;
    switch ( tFoudGuildIndex )
    {
        case 0:
            if ( !strcmp(mPLAY->mWorldInfo.mFourGuildName[mMYINFO->mUseAvatar.aTribe][3], mMYINFO->mUseAvatar.aGuildName) )
            {
                if ( FourGuildZoneCoord(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aGuildName, tCoord) )
                    goto LABEL_59;
                result = 0;
            }
            else if ( !strcmp(mPLAY->mWorldInfo.mFourGuildName[mMYINFO->mUseAvatar.aTribe][2], mMYINFO->mUseAvatar.aGuildName) )
            {
                if ( FourGuildZoneCoord(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aGuildName, tCoord) )
                    goto LABEL_59;
                result = 0;
            }
            else if ( !strcmp(mPLAY->mWorldInfo.mFourGuildName[mMYINFO->mUseAvatar.aTribe][1], mMYINFO->mUseAvatar.aGuildName) )
            {
                if ( FourGuildZoneCoord(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aGuildName, tCoord) )
                    goto LABEL_59;
                result = 0;
            }
            else
            {
                if ( strcmp(mPLAY->mWorldInfo.mFourGuildName[mMYINFO->mUseAvatar.aTribe][0], mMYINFO->mUseAvatar.aGuildName))
                    goto LABEL_25;
                if ( FourGuildZoneCoord(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aGuildName, tCoord) )
                    goto LABEL_59;
                result = 0;
            }
            break;
        case 2:
            if ( !strcmp(mPLAY->mWorldInfo.mFourGuildName[mMYINFO->mUseAvatar.aTribe][3], mMYINFO->mUseAvatar.aGuildName) )
            {
                if ( FourGuildZoneCoord(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aGuildName, tCoord) )
                    goto LABEL_59;
                result = 0;
            }
            else if ( !strcmp(mPLAY->mWorldInfo.mDecide_Challenge_FourGuildName[mMYINFO->mUseAvatar.aTribe], aEmptyChar) )
            {
                if ( mMYINFO->mUseAvatar.aGuildRole )
                    goto LABEL_25;
                if ( mGUILD_RANKING_UI->IsChallengeGuildName(5, mMYINFO->mUseAvatar.aGuildName) )
                {
                   mTRANSFER->T_DECIDE_CHALLENGE_FOURGUILD_SEND(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aGuildName);
                    result = 1;
                }
                else
                {
                    mBASICUI->Insert1(2045);
                    result = 0;
                }
            }
            else if ( !strcmp(mPLAY->mWorldInfo.mDecide_Challenge_FourGuildName[mMYINFO->mUseAvatar.aTribe], mMYINFO->mUseAvatar.aGuildName) )
            {
                if ( FourGuildZoneCoord(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aGuildName, tCoord) )
                    goto LABEL_59;
                result = 0;
            }
            else
            {
                mBASICUI->Insert1(1983);
                result = 0;
            }
            break;
        case 6:
            if ( !strcmp(mPLAY->mWorldInfo.mFourGuildName[mMYINFO->mUseAvatar.aTribe][2], mMYINFO->mUseAvatar.aGuildName) )
            {
                if ( FourGuildZoneCoord(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aGuildName, tCoord) )
                    goto LABEL_59;
                result = 0;
            }
            else
            {
                if ( strcmp(mPLAY->mWorldInfo.mFourGuildName[mMYINFO->mUseAvatar.aTribe][3], mMYINFO->mUseAvatar.aGuildName) )
                    goto LABEL_25;
                if ( FourGuildZoneCoord(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aGuildName, tCoord) )
                    goto LABEL_59;
                result = 0;
            }
            break;
        case 9:
            if ( !strcmp(mPLAY->mWorldInfo.mFourGuildName[mMYINFO->mUseAvatar.aTribe][1], mMYINFO->mUseAvatar.aGuildName) )
            {
                if ( FourGuildZoneCoord(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aGuildName, tCoord) )
                    goto LABEL_59;
                result = 0;
            }
            else
            {
                if ( strcmp(mPLAY->mWorldInfo.mFourGuildName[mMYINFO->mUseAvatar.aTribe][2], mMYINFO->mUseAvatar.aGuildName) )
                    goto LABEL_25;
                if ( FourGuildZoneCoord(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aGuildName, tCoord) )
                    goto LABEL_59;
                result = 0;
            }
            break;
        case 12:
            if ( !strcmp(mPLAY->mWorldInfo.mFourGuildName[mMYINFO->mUseAvatar.aTribe][0], mMYINFO->mUseAvatar.aGuildName))
            {
                if ( !FourGuildZoneCoord(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aGuildName, tCoord) )
                    return 0;
            }
            else
            {
                if ( strcmp(mPLAY->mWorldInfo.mFourGuildName[mMYINFO->mUseAvatar.aTribe][1], mMYINFO->mUseAvatar.aGuildName) )
                {
                    LABEL_25:
                    mBASICUI->Insert1(1982);
                    return 0;
                }
                if ( !FourGuildZoneCoord(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aGuildName, tCoord) )
                    return 0;
            }
            LABEL_59:
            FourGuildMoveZone(mMYINFO->mUseAvatar.aTribe, tCoord);
            result = 1;
            break;
        default:
            result = 0;
            break;
    }
    return result;
}

BOOL NPCUI::FourGuildZoneCoord( int tTribe, char tGuildName[MAX_AVATAR_NAME_LENGTH], float tCoord[3] )
{
    int i;
    float v5[4][3] = {
        {-6.0f, 20.0f, 4584.0f},
        {-13.0f, 15.0f, 2386.0f},
        {-3.0f, 10.0f, 182.0f},
        {0.0f, 5.0f, -2011.0f},
    };

    tCoord[0] = 0.0f;
    tCoord[1] = 0.0f;
    tCoord[2] = 0.0f;
    if ( tTribe < 0 || tTribe > 3 )
        return 0;
    for ( i = 0; i < MAX_TRIBE_NUM; ++i )
    {
        if ( strcmp(mPLAY->mWorldInfo.mFourGuildName[tTribe][i], tGuildName) == 0 )
        {
            tCoord[0] = v5[i][0];
            tCoord[1] = v5[i][1];
            tCoord[2] = v5[i][2];
            return 1;
        }
    }
    if ( strcmp(mPLAY->mWorldInfo.mDecide_Challenge_FourGuildName[tTribe], tGuildName) )
        return 0;
    tCoord[0] = -14.0f;
    tCoord[1] = 0.0f;
    tCoord[2] = -4242.0f;
    return 1;
}

void NPCUI::FourGuildMoveZone( int tTribe, float tCoord[3] )
{
    int tZoneNumber[4] = {138, 139, 165, 166};

    if ( tTribe < 0 || tTribe > 3 || mMYINFO->mMoveZoneState )
        return;

    mMYINFO->Teleport(6, 0, tZoneNumber[tTribe], tCoord);
}

#pragma endregion NPC024
