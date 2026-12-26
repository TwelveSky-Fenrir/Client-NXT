#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC062
//daily mission
void NPCUI::Init_062( void )
{
    BOOL okNpc = FALSE;
    switch (mMYINFO->mPresentZoneNumber)
    {
    case 1:
        if (mMYINFO->mUseAvatar.aTribe == 0 || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(0))
            okNpc = TRUE;
        break;
    case 6:
        if (mMYINFO->mUseAvatar.aTribe == 1 || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(1))
            okNpc = TRUE;
        break;
    case 11:
        if (mMYINFO->mUseAvatar.aTribe == 2 || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(2))
            okNpc = TRUE;
        break;
    case 37:
        okNpc = TRUE;
        break;
    case 140:
        if (mMYINFO->mUseAvatar.aTribe == 3 || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(3))
            okNpc = TRUE;
        break;
    default:
        return;
    }
    if (!okNpc)
    {
        mBASICUI->Insert1(143);
        return;
    }
    if (mMYINFO->mUseAvatar.aLevel1 >= 113)
    {
        mTRANSFER->T_MISSION_COMPLETE_SEND(1);
    }
    else
    {
        mBASICUI->Insert1(879);
    }
}

void NPCUI::LButtonDown_062( int mX, int mY )
{
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3002]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3002]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3003], uX + 175, uY + 187, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 224, uY + 7, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[1] = 1;
    }
}

void NPCUI::LButtonUp_062( int mX, int mY )
{
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3002]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3002]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3003], uX + 175, uY + 187, mX, mY ) )
        {
            if ( mMYINFO->mUseAvatar.aMissionDate.aJoinWar < MAX_MISSION_JOIN_WAR_NUM)
            {
                mBASICUI->Insert1(2372);
                return;
            }
            if ( mMYINFO->mUseAvatar.aMissionDate.aKillOtherTribe < MAX_MISSION_KILL_OTHER_TRIBE_NUM)
            {
                mBASICUI->Insert1(2374);
                return;
            }
#ifdef USE_DAILY_UI_MONSTER_KILL
            if (mMYINFO->mUseAvatar.aMissionDate.aKillMonster < 1000)
            {
                mBASICUI->Insert1(2375);
                return;
            }
            if ( mMYINFO->mUseAvatar.aMissionDate.aPlayTime < 60 )
            {
                mBASICUI->Insert1(2376);
                return;
            }
#endif // USE_DAILY_UI_MONSTER_KILL
            mTRANSFER->T_MISSION_COMPLETE_SEND(2);
        }
    }
    else if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 224, uY + 7, mX, mY ) )
            OffForClickNPC();
    }
}

void NPCUI::Draw_062( int mX, int mY )
{
    char tString[1000];

    int aJoinWar = mMYINFO->mUseAvatar.aMissionDate.aJoinWar;// % 10000;
    int aKillOtherTribe = mMYINFO->mUseAvatar.aMissionDate.aKillOtherTribe;// % 10000;
    int aKillMonster = mMYINFO->mUseAvatar.aMissionDate.aKillMonster;// % 10000;
    int aPlayTime = mMYINFO->mUseAvatar.aMissionDate.aPlayTime;// % 10000;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3002]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3002]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3002], uX, uY);
    //if ( v21 > 3 )
    //    v21 = 3;
    //if ( v22 > 10 )
    //    v22 = 10;
    //if ( v18 > 1000 )
    //    v18 = 1000;
    //if ( v19 > 60 )
    //    v19 = 60;
    int tPosX = (uX + 191);
    sprintf(tString, "%d / %d", aJoinWar, 1);
    mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, uY + 58, 3);
    sprintf(tString, "%d / %d", aKillOtherTribe, 5);
    mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, uY + 86, 3);

#ifdef USE_DAILY_UI_MONSTER_KILL
    sprintf(tString, "%d / %d", aKillMonster, 1000);
    mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, uY + 114, 3);

    sprintf(tString, "%d / %d", aPlayTime, 60);
    mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, uY + 142, 3);
#endif // USE_DAILY_UI_MONSTER_KILL
    if ( bIsClick[0] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3004], uX + 175, uY + 187);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3003], uX + 175, uY + 187, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3003], uX + 175, uY + 187);
    }
    if ( bIsClick[1] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 224, uY + 7);
}

void NPCUI::DrawForRollover_062( int mX, int mY )
{
}

#pragma endregion NPC062
