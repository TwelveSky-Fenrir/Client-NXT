#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC044
//lock unlimited war
void NPCUI::Init_044( void )
{
    int i;

    if ( nInfo->nTribe - 2 != mMYINFO->mUseAvatar.aTribe )
    {
        mBASICUI->Insert1(143);
        return;
    }

    nWorkIdx = 44;
    for (i = 0; i < ARRAYSIZE(bIsClick); ++i)
        bIsClick[i] = 0;
}

void NPCUI::LButtonDown_044( int mX, int mY )
{
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3165]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3165]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 165, uY + 176, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 240, uY + 176, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[1] = 1;
    }
}

void NPCUI::LButtonUp_044( int mX, int mY )
{
    BYTE tData[MAX_TRIBE_WORK_SIZE];

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3165]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3165]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 165, uY + 176, mX, mY ) )
            return;

        OffForClickNPC();
        if ( mMYINFO->mUseAvatar.aLevel1 < 145 )
        {
            mBASICUI->Insert1(1337);
            return;
        }
        if ( mMYINFO->mUseAvatar.aBattleEnterDate < 1 )
        {
            mBASICUI->Insert1(1338);
            return;
        }
        if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
        {
            mTRANSFER->T_TRIBE_WORK_SEND(13, tData);
        }
        return;
    }
    if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 240, uY + 176, mX, mY ) )
            return;
        OffForClickNPC();
        return;
    }
}

void NPCUI::Draw_044( int mX, int mY )
{
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3165]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3165]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3165], uX, uY);
    if ( bIsClick[0] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[10], uX + 165, uY + 176);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 165, uY + 176, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[9], uX + 165, uY + 176);
    }
    if ( bIsClick[1] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[13], uX + 240, uY + 176);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 240, uY + 176, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[12], uX + 240, uY + 176);
    }
}

void NPCUI::DrawForRollover_044( int mX, int mY )
{
}

#pragma endregion NPC044
