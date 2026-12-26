#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC049
//teleport to town
void NPCUI::Init_049( void )
{
    float tCoord[3];
    int tZoneNumber;

    tZoneNumber = 0;
    switch (mMYINFO->mUseAvatar.aTribe)
    {
    case 0:
        tZoneNumber = 1;
        break;
    case 1:
        tZoneNumber = 6;
        break;
    case 2:
        tZoneNumber = 11;
        break;
    case 3:
        tZoneNumber = 140;
        break;
    }
    if (!tZoneNumber)
        return;
    mZONEMOVEINFO->SetFirstCoord(tZoneNumber, tCoord);
    if (!mMYINFO->mMoveZoneState)
    {
        mMYINFO->Teleport(6, 0, tZoneNumber, tCoord);
    }
    OffForClickNPC();
}

void NPCUI::LButtonDown_049( int mX, int mY )
{
}

void NPCUI::LButtonUp_049( int mX, int mY )
{
}

void NPCUI::Draw_049( int mX, int mY )
{
}

void NPCUI::DrawForRollover_049( int mX, int mY )
{
}

#pragma endregion NPC049
