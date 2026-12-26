#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC045
void NPCUI::Init_045( void )
{
    int i;

    nWorkIdx = 45;
    for ( i = 0; i < ARRAYSIZE(bIsClick); ++i )
        bIsClick[i] = 0;
}

void NPCUI::LButtonDown_045( int mX, int mY )
{
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3175]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3175]);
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

void NPCUI::LButtonUp_045( int mX, int mY )
{
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3175]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3175]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1819], uX + 17, uY + 134, mX, mY ) )
        {
            if ( mMYINFO->mUseAvatar.aPlayTime3 < 1 )
            {
                mBASICUI->Insert1(1370);
                return;
            }
            if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
            {
                mPLAY->PROCESS_DATA_SEND_238();
                mMYINFO->mCheckSendItemPacket = 1;
                mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                OffForClickNPC();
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

void NPCUI::Draw_045( int mX, int mY )
{
    char tString[1000];

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3175]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3175]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3175], uX, uY);
    sprintf(tString, "%d", mMYINFO->mUseAvatar.aPlayTime3);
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

void NPCUI::DrawForRollover_045( int mX, int mY )
{
}

#pragma endregion NPC045
