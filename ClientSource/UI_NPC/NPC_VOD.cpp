#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC053
//vod
void NPCUI::Init_053( void )
{
    if (mMYINFO->mUseAvatar.aLevel1 <= 112)
    {
        if (mMYINFO->mUseAvatar.aLevel1 < 100)
        {
            mBASICUI->Insert1(1801);
            return;
        }
        if (mMYINFO->mUseAvatar.aKillOtherTribe < 20)
        {
            mBASICUI->Insert1(965);
            return;
        }
        mCBOXUI->Set(46, mMESSAGE->Return(1753), mMESSAGE->Return(1756));
        OffForClickNPC();
        return;
    }
    if ( mMYINFO->mUseAvatar.aLevel2 <= 0 )
    {
        if (mMYINFO->mUseAvatar.aKillOtherTribe < 50)
        {
            mBASICUI->Insert1(965);
            return;
        }
        mCBOXUI->Set(46, mMESSAGE->Return(1753), mMESSAGE->Return(1755));
        OffForClickNPC();
        return;
    }
    if (mMYINFO->mUseAvatar.aKillOtherTribe < 100)
    {
        mBASICUI->Insert1(965);
        return;
    }
    mCBOXUI->Set(46, mMESSAGE->Return(1753), mMESSAGE->Return(1754));
    OffForClickNPC();
}

void NPCUI::LButtonDown_053( int mX, int mY )
{
}

void NPCUI::LButtonUp_053( int mX, int mY )
{
}

void NPCUI::Draw_053( int mX, int mY )
{
}

void NPCUI::DrawForRollover_053( int mX, int mY )
{
}

#pragma endregion NPC053
