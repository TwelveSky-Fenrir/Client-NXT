#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC036
//convert cp to item
void NPCUI::Init_036( void )
{
    int i;

    if ( mMYINFO->mUseAvatar.aLevel1 < 113 )
    {
        mBASICUI->Insert1(879);
        return;
    }
    if (nInfo->nTribe - 2 != mMYINFO->mUseAvatar.aTribe)
    {
        mBASICUI->Insert1(143);
        return;
    }
    nWorkIdx = 36;
    for (i = 0; i < ARRAYSIZE(bIsClick); ++i)
        bIsClick[i] = 0;
}

void NPCUI::LButtonDown_036( int mX, int mY )
{
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2726]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2726]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 299, uY + 233, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 381, uY + 233, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[1] = 1;
    }
}

void NPCUI::LButtonUp_036( int mX, int mY )
{
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2726]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2726]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 299, uY + 233, mX, mY ) )
        {
            if ( mMYINFO->mUseAvatar.aKillOtherTribe >= 30 )
            {
                if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                {
                    mPLAY->PROCESS_DATA_SEND_236();
                    mMYINFO->mCheckSendItemPacket = 1;
                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    OffForClickNPC();
                }
            }
            else
            {
                mBASICUI->Insert1(871);
            }
        }
    }
    else if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 381, uY + 233, mX, mY ) )
            OffForClickNPC();
    }
}

void NPCUI::Draw_036( int mX, int mY )
{
    char tString[1000];
    int tPosX, tPosY;

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2726]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2726]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2726], uX, uY);
    sprintf(tString, "%d", mMYINFO->mUseAvatar.aKillOtherTribe);
    tPosY = uY + 66;
    tPosX = uX + 277;
    tPosX = tPosX - mUTIL->ReturnStringLength(tString) / 2;
    mUTIL->DrawFont2D(tString, tPosX, tPosY, 1);
    if ( bIsClick[0] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[10], uX + 299, uY + 233);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 299, uY + 233, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[9], uX + 299, uY + 233);
    }
    if ( bIsClick[1] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[13], uX + 381, uY + 233);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 381, uY + 233, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[12], uX + 381, uY + 233);
    }
}

void NPCUI::DrawForRollover_036( int mX, int mY )
{
}

#pragma endregion NPC036
