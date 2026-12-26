#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC048
//Fortress Lost Soul
void NPCUI::Init_048( void )
{
    float tCoord[3];
    int tZoneNumber;

    if ( nInfo->nTribe - 2 != mMYINFO->mUseAvatar.aTribe )
    {
        mBASICUI->Insert1(143);
        return;
    }
    if ( strcmp(mMYINFO->mUseAvatar.aGuildName, aEmptyChar) == 0 )
    {
        mBASICUI->Insert1(1474);
        return;
    }
    if ( strcmp(mPLAY->mWorldInfo.mGuildName1, mMYINFO->mUseAvatar.aGuildName) == 0 || strcmp(mPLAY->mWorldInfo.mGuildName2, mMYINFO->mUseAvatar.aGuildName) == 0 )
    {
        tZoneNumber = 291;
        if (!mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, 291, tCoord))
            mZONEMOVEINFO->SetFirstCoord(tZoneNumber, tCoord);
        if (!mMYINFO->mMoveZoneState)
        {
            mMYINFO->Teleport(6, 0, tZoneNumber, tCoord);
        }
        OffForClickNPC();
    }
}

void NPCUI::LButtonDown_048( int mX, int mY )
{
}

void NPCUI::LButtonUp_048( int mX, int mY )
{
}

void NPCUI::Draw_048( int mX, int mY )
{
}

void NPCUI::DrawForRollover_048( int mX, int mY )
{
}

#pragma endregion NPC048
