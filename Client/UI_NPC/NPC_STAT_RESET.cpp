#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC015
void NPCUI::Init_015( void )
{
    if ( nInfo->nTribe - 2 != mMYINFO->mUseAvatar.aTribe )
    {
        mBASICUI->Insert1(143);
        return;
    }
    if (mMYINFO->mUseAvatar.aLevel1 > 39)
    {
        mBASICUI->Insert1(599);
        return;
    }
    mCBOXUI->Set(27, 660, aEmptyChar);
    OffForClickNPC();
}

void NPCUI::LButtonDown_015( int mX, int mY )
{
}

void NPCUI::LButtonUp_015( int mX, int mY )
{
}

void NPCUI::Draw_015( int mX, int mY )
{
}

void NPCUI::DrawForRollover_015( int mX, int mY )
{
}

#pragma endregion NPC015
