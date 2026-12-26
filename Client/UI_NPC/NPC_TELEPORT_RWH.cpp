#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#pragma region NPC064
//enter Rain Water Heaven
void NPCUI::Init_064( void )
{
    float tCoord[3];
    int tZoneNumber;

    if ( mMYINFO->mUseAvatar.aLevel2 < MAX_LIMIT_HIGH_LEVEL_NUM )
    {
        mBASICUI->Insert1(2449);
        return;
    }
    if (mMYINFO->mUseAvatar.aRebirthNum < MAX_REBIRTH_LIMIT)
    {
        mBASICUI->Insert1(2330);
        return;
    }
    if (strcmp(mMYINFO->mUseAvatar.aPartyName[0], aEmptyChar) != 0)
    {
        mBASICUI->Insert1(2689);
        return;
    }
    if (mPLAY->mWorldInfo.mWaterRainHeavenStart != 1)
    {
        mBASICUI->Insert1(1347);
        return;
    }
    tZoneNumber = 324;
    if (!mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, 324, tCoord))
        mZONEMOVEINFO->SetFirstCoord(tZoneNumber, tCoord);
    if (mMYINFO->mUseAvatar.aHeavenlyTicket < 1)
    {
        mBASICUI->Insert1(2701);
        return;
    }
    if (!mMYINFO->mMoveZoneState)
    {
        mMYINFO->Teleport(6, 0, tZoneNumber, tCoord);
    }
    OffForClickNPC();
}

void NPCUI::LButtonDown_064( int mX, int mY )
{
}

void NPCUI::LButtonUp_064( int mX, int mY )
{
}

void NPCUI::Draw_064( int mX, int mY )
{
}

void NPCUI::DrawForRollover_064( int mX, int mY )
{
}

#pragma endregion NPC064
