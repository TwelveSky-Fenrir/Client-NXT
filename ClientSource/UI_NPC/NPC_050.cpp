#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC050
void NPCUI::Init_050( void )
{
    BYTE tData[MAX_TRIBE_WORK_SIZE];

    if ( strcmp(mPLAY->mWorldInfo.mGuildName1, mMYINFO->mUseAvatar.aGuildName) != 0 )
    {
        mBASICUI->Insert1(1492);
        return;
    }
    if (mMYINFO->mUseAvatar.aGuildRole)
    {
        mBASICUI->Insert1(1497);
        return;
    }
    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
    {
        mTRANSFER->T_TRIBE_WORK_SEND(14, tData);
        OffForClickNPC();
    }
}

void NPCUI::LButtonDown_050( int mX, int mY )
{
}

void NPCUI::LButtonUp_050( int mX, int mY )
{
}

void NPCUI::Draw_050( int mX, int mY )
{
}

void NPCUI::DrawForRollover_050( int mX, int mY )
{
}

#pragma endregion NPC050
