#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC043
//ultimate war register
void NPCUI::Init_043( void )
{
    int i;

    if ( nInfo->nTribe - 2 != mMYINFO->mUseAvatar.aTribe )
    {
        mBASICUI->Insert1(143);
        return;
    }
    nWorkIdx = 43;
    for (i = 0; i < ARRAYSIZE(bIsClick); ++i)
        bIsClick[i] = 0;
}

void NPCUI::LButtonDown_043( int mX, int mY )
{
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3164]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3164]);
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

void NPCUI::LButtonUp_043( int mX, int mY )
{
    BYTE tData[MAX_TRIBE_WORK_SIZE] = {0,};

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3164]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3164]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 165, uY + 176, mX, mY ) )
            return;
        if ( mMYINFO->mUseAvatar.aLevel2 < 12 )
        {
            mBASICUI->Insert1(1335);
            OffForClickNPC();
            return;
        }
        if ( mMYINFO->mUseAvatar.aBattleEnterNum < 1 )
        {
            mBASICUI->Insert1(1336);
            OffForClickNPC();
            return;
        }
        if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
        {
            mTRANSFER->T_TRIBE_WORK_SEND(12, tData);
            OffForClickNPC();
            return;
        }
        OffForClickNPC();
        return;
    }
    if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 240, uY + 176, mX, mY ) )
        {
            OffForClickNPC();
            return;
        }
    }
}

void NPCUI::Draw_043( int mX, int mY )
{
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3164]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3164]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3164], uX, uY);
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

void NPCUI::DrawForRollover_043( int mX, int mY )
{
}

#pragma endregion NPC043
