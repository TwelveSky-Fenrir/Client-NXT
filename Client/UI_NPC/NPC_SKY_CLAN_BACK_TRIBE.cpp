#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"
#include "safestring.h"

#pragma region NPC047
//tribe4 back to original
void NPCUI::Init_047( void )
{
    int i;
    int j;

    if ( nInfo->nTribe - 2 != mMYINFO->mUseAvatar.aTribe )
    {
        mBASICUI->Insert1(143);
        return;
    }
    if ( mMYINFO->mUseAvatar.aTribe != 3 )
    {
        mBASICUI->Insert1(1434);
        return;
    }
    //if ( !mForceBackTribe4 && mPLAY->CheckPossibleReturnToTribe4(mMYINFO->mUseAvatar.aPreviousTribe) == 1 )
    //{
    //    mBASICUI->Insert1(1459);
    //    return;
    //}
    //if ( !mForceBackTribe4 && mPLAY->CheckPossibleReturnToTribe4(mMYINFO->mUseAvatar.aTribe) == 2 )
    //if ( !mForceBackTribe4 && mPLAY->CheckPossibleReturnToTribe4(mMYINFO->mUseAvatar.aTribe) != 1 )
    //{
    //    mBASICUI->Insert1(1460);
    //    return;
    //}

    if ( mPLAY->mWorldInfo.mTribePoint[mMYINFO->mUseAvatar.aPreviousTribe] > mPLAY->mWorldInfo.mTribePoint[3] )
    {
        mBASICUI->Insert1(1460);
        return;
    }

    if ( mMYINFO->mUseAvatar.aReturnTribeNum < 1 )
    {
        mBASICUI->Insert1(1441);
        return;
    }
    if ( mPLAY->ReturnTribeRole(mMYINFO->mUseAvatar.aName, mMYINFO->mUseAvatar.aTribe) )
    {
        mBASICUI->Insert1(265);
        return;
    }
    if ( mPLAY->mWorldInfo.mTribeVoteState[mMYINFO->mUseAvatar.aTribe] )
    {
        for ( i = 0; i < MAX_TRIBE_VOTE_AVATAR_NUM; i++ )
            if ( IsMatchString( mPLAY->mTribeInfo.mTribeVoteName[mMYINFO->mUseAvatar.aTribe][i], mMYINFO->mUseAvatar.aName ) )
                break;
        if ( i < MAX_TRIBE_VOTE_AVATAR_NUM )
        {
            mBASICUI->Insert1(844);
            return;
        }
    }
    if ( !IsEmptyString(mMYINFO->mUseAvatar.aGuildName ) )
    {
        mBASICUI->Insert1(266);
        return;
    }
    if ( !IsEmptyString( mMYINFO->mUseAvatar.aTeacher ) )
    {
        mBASICUI->Insert1(267);
        return;
    }
    if ( !IsEmptyString( mMYINFO->mUseAvatar.aStudent ) )
    {
        mBASICUI->Insert1(268);
        return;
    }
    for ( j = 0; j < MAX_FRIEND_NUM; j++ )
        if( !IsEmptyString( mMYINFO->mUseAvatar.aFriend[j] ) )
            break;
    if ( j < MAX_FRIEND_NUM )
    {
        mBASICUI->Insert1(269);
        return;
    }
    //if ( !mForceBackTribe4 && mPLAY->ReturnTribePoint(3) < mPLAY->ReturnTribePoint(mMYINFO->mUseAvatar.aPreviousTribe) )
    //{
    //    mBASICUI->Insert1(1459);
    //    return;
    //}
    OffForClickNPC();
    mCBOXUI->Set(40, mMESSAGE->Return(1442), aEmptyChar);
}

void NPCUI::LButtonDown_047( int mX, int mY )
{
}

void NPCUI::LButtonUp_047( int mX, int mY )
{
}

void NPCUI::Draw_047( int mX, int mY )
{
}

void NPCUI::DrawForRollover_047( int mX, int mY )
{
}

#pragma endregion NPC047
