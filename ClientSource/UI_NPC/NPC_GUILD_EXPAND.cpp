#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC016
//guild expand
void NPCUI::Init_016( void )
{
    if ( nInfo->nTribe - 2 != mMYINFO->mUseAvatar.aTribe )
    {
        mBASICUI->Insert1(143);
        return;
    }
    if (strcmp(mMYINFO->mUseAvatar.aGuildName, aEmptyChar) == 0)
    {
        mBASICUI->Insert1(565);
        return;
    }
    if (mMYINFO->mUseAvatar.aGuildRole)
    {
        mBASICUI->Insert1(566);
        return;
    }
    mCBOXUI->Set(26, 567, aEmptyChar);
    OffForClickNPC();
}

void NPCUI::LButtonDown_016( int mX, int mY )
{
}

void NPCUI::LButtonUp_016( int mX, int mY )
{
}

void NPCUI::Draw_016( int mX, int mY )
{
}

void NPCUI::DrawForRollover_016( int mX, int mY )
{
}

#pragma endregion NPC016
