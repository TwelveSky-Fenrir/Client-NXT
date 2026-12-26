#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#pragma region NPC004
void NPCUI::Init_004( void )
{
    float tCoord[3];
    int tZoneNumber;

    if (nInfo->nTribe - 2 != mMYINFO->mUseAvatar.aTribe)
    {
        mBASICUI->Insert1(143);
        return;
    }
    tZoneNumber = 71 + mMYINFO->mUseAvatar.aTribe;
    if (!mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, tZoneNumber, tCoord))
        mZONEMOVEINFO->SetFirstCoord(tZoneNumber, tCoord);
    if (!mMYINFO->mMoveZoneState)
    {
        mMYINFO->Teleport(10, 0, tZoneNumber, tCoord);
    }
    OffForClickNPC();
}

void NPCUI::LButtonDown_004( int mX, int mY )
{
}

void NPCUI::LButtonUp_004( int mX, int mY )
{
}

void NPCUI::Draw_004( int mX, int mY )
{
}

void NPCUI::DrawForRollover_004( int mX, int mY )
{
}

#pragma endregion NPC004
