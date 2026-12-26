#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC009
//join nangin
void NPCUI::Init_009( void )
{
    int i;
    int j;

    if ( nInfo->nTribe - 2 != mMYINFO->mUseAvatar.aTribe )
    {
        mBASICUI->Insert1(143);
        return;
    }
    if (mMYINFO->mUseAvatar.aTribe == 3)
    {
        mBASICUI->Insert1(261);
        return;
    }
    if (mMYINFO->mUseAvatar.aLevel1 < 113)
    {
        mBASICUI->Insert1(262);
        return;
    }
    if (mPLAY->ReturnTribePoint(mMYINFO->mUseAvatar.aTribe) < 100)
    {
        mBASICUI->Insert1(263);
        return;
    }

    if (mPLAY->CheckPossibleChangeToTribe4(mMYINFO->mUseAvatar.aTribe) == 1 && !mForceChangeTribe4)
    {
        mBASICUI->Insert1(264);
        return;
    }
    if (mPLAY->CheckPossibleChangeToTribe4(mMYINFO->mUseAvatar.aTribe) == 2 && !mForceChangeTribe4)
    {
        mBASICUI->Insert1(811);
        return;
    }
    if (mPLAY->ReturnTribeRole(mMYINFO->mUseAvatar.aName, mMYINFO->mUseAvatar.aTribe))
    {
        mBASICUI->Insert1(265);
        return;
    }

    if (mPLAY->mWorldInfo.mTribeVoteState[mMYINFO->mUseAvatar.aTribe])
    {
        for (i = 0; i < 10 && strcmp(mPLAY->mTribeInfo.mTribeVoteName[mMYINFO->mUseAvatar.aTribe][i], mMYINFO->mUseAvatar.aName); ++i)
            ;
        if (i < 10)
        {
            mBASICUI->Insert1(844);
            return;
        }
    }
    if (strcmp(mMYINFO->mUseAvatar.aGuildName, aEmptyChar) != 0)
    {
        mBASICUI->Insert1(266);
        return;
    }
    if (strcmp(mMYINFO->mUseAvatar.aTeacher, aEmptyChar) != 0)
    {
        mBASICUI->Insert1(267);
        return;
    }
    if (strcmp(mMYINFO->mUseAvatar.aStudent, aEmptyChar) != 0)
    {
        mBASICUI->Insert1(268);
        return;
    }
    for (j = 0; j < MAX_FRIEND_NUM && strcmp(mMYINFO->mUseAvatar.aFriend[j], aEmptyChar)==0; ++j)
        ;
    if (j < MAX_FRIEND_NUM)
    {
        mBASICUI->Insert1(268);
        return;
    }

    if ( mPLAY->ReturnBigTribe() == mMYINFO->mUseAvatar.aTribe || mForceChangeTribe4 )
    {
        OffForClickNPC();
        mCBOXUI->Set(5, mMESSAGE->Return(270), aEmptyChar);
    }
    else
    {
        mBASICUI->Insert1(1134);
    }
}

void NPCUI::LButtonDown_009( int mX, int mY )
{
}

void NPCUI::LButtonUp_009( int mX, int mY )
{
}

void NPCUI::Draw_009( int mX, int mY )
{
}

void NPCUI::DrawForRollover_009( int mX, int mY )
{
}

#pragma endregion NPC009
