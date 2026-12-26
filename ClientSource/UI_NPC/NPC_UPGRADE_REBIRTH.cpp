#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC039
//rebirth upgrade
void NPCUI::Init_039( void )
{
    int i;

    if ( mMYINFO->mUseAvatar.aLevel2 < MAX_LIMIT_HIGH_LEVEL_NUM )
    {
        mBASICUI->Insert1(1235);
        return;
    }
    if (mMYINFO->mUseAvatar.aExp2 < mLEVEL->ReturnHighExpValue(MAX_LIMIT_HIGH_LEVEL_NUM))
    {
        mBASICUI->Insert1(1236);
        return;
    }
    if (mMYINFO->mUseAvatar.aKillOtherTribe < 10000)
    {
        mBASICUI->Insert1(1237);
        return;
    }
    if (mMYINFO->mUseAvatar.aRebirthNum >= MAX_REBIRTH_LIMIT)
    {
        mBASICUI->Insert1(1238);
        return;
    }
    if ((nInfo->nTribe - 2) != mMYINFO->mUseAvatar.aTribe)
    {
        mBASICUI->Insert1(143);
        return;
    }
    nWorkIdx = 39;
    for (i = 0; i < ARRAYSIZE(bIsClick); ++i)
        bIsClick[i] = 0;
}

void NPCUI::LButtonDown_039( int mX, int mY )
{
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2997]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2997]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4172], uX + 89, uY + 208, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 252, uY + 24, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[1] = 1;
    }
}

void NPCUI::LButtonUp_039( int mX, int mY )
{
    BYTE tData[MAX_TRIBE_WORK_SIZE];

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2997]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2997]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4172], uX + 89, uY + 208, mX, mY) && !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
        {
            mTRANSFER->T_TRIBE_WORK_SEND(11, tData);
            OffForClickNPC();
        }
    }
    else if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 252, uY + 24, mX, mY ) )
            OffForClickNPC();
    }
}

void NPCUI::Draw_039( int mX, int mY )
{
    char tString[1000];

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2997]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2997]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2997], uX, uY);
    sprintf(tString, "%d", mMYINFO->mUseAvatar.aKillOtherTribe);
    mUTIL->DrawFont2D(tString, (uX + 176) - mUTIL->ReturnStringLength(tString) / 2, (uY + 58), 1);
    if ( bIsClick[0] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[4173], uX + 89, uY + 208);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4172], uX + 89, uY + 208, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[4172], uX + 89, uY + 208);
    }
    if ( bIsClick[1] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 252, uY + 24);
}

void NPCUI::DrawForRollover_039( int mX, int mY )
{
}

#pragma endregion NPC039
