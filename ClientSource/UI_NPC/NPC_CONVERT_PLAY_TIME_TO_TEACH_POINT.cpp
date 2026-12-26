#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC040
//convert playtime to teach point
void NPCUI::Init_040( void )
{
    int i;

    if ( nInfo->nTribe - 2 != mMYINFO->mUseAvatar.aTribe )
    {
        mBASICUI->Insert1(143);
        return;
    }
    nWorkIdx = 40;
    for (i = 0; i < ARRAYSIZE(bIsClick); ++i)
        bIsClick[i] = 0;
}

void NPCUI::LButtonDown_040( int mX, int mY )
{
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[1818]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[1818]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1819], uX + 17, uY + 134, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2600], uX + 214, uY + 177, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[1] = 1;
    }
}

void NPCUI::LButtonUp_040( int mX, int mY )
{
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[1818]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[1818]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1819], uX + 17, uY + 134, mX, mY ) )
        {
            if ( mMYINFO->mUseAvatar.aPlayTimeEvent >= 1 )
            {
                if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                {
                    mPLAY->PROCESS_DATA_SEND_237();
                    mMYINFO->mCheckSendItemPacket = 1;
                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    OffForClickNPC();
                }
            }
            else
            {
                mBASICUI->Insert1(1280);
            }
        }
    }
    else if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2600], uX + 214, uY + 177, mX, mY ) )
            OffForClickNPC();
    }
}

void NPCUI::Draw_040( int mX, int mY )
{
    char tString[1000];

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[1818]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[1818]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[1818], uX, uY);
    sprintf(tString, "%d", mMYINFO->mUseAvatar.aPlayTimeEvent);
    mUTIL->DrawFont2D(tString, (uX + 175) - mUTIL->ReturnStringLength(tString) / 2, (uY + 40), 1);
    if ( bIsClick[0] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1820], uX + 17, uY + 134);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1819], uX + 17, uY + 134, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1819], uX + 17, uY + 134);
    }
    if ( bIsClick[1] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2601], uX + 214, uY + 177);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2600], uX + 214, uY + 177, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2600], uX + 214, uY + 177);
    }
}

void NPCUI::DrawForRollover_040( int mX, int mY )
{
}

#pragma endregion NPC040
