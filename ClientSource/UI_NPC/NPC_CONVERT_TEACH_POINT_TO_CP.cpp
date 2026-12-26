#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC029
//convert teach point to cp
void NPCUI::Init_029( void )
{
    int i;

    if ( nInfo->nTribe - 2 != mMYINFO->mUseAvatar.aTribe )
    {
        mBASICUI->Insert1(143);
        return;
    }
    nWorkIdx = 29;
    for (i = 0; i < 100; ++i)
        bIsClick[i] = 0;
}

void NPCUI::LButtonDown_029( int mX, int mY )
{
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[1641]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[1641]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1646], uX + 213, uY + 187, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1642], uX + 17, uY + 146, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[1] = 1;
    }
}

void NPCUI::LButtonUp_029( int mX, int mY )
{
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[1641]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[1641]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1646], uX + 213, uY + 187, mX, mY ) )
            OffForClickNPC();
    }
    else if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1642], uX + 17, uY + 146, mX, mY ) )
        {
            if ( mMYINFO->mUseAvatar.aTeacherPoint >= 100000 )
            {
                if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                {
                    if ( mMYINFO->mUseAvatar.aTeacherPoint >= 10000000 )
                        mPLAY->PROCESS_DATA_SEND_235(100);
                    else
                        mPLAY->PROCESS_DATA_SEND_235(mMYINFO->mUseAvatar.aTeacherPoint / 100000);
                    mMYINFO->mCheckSendItemPacket = 1;
                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                }
            }
            else
            {
                mBASICUI->Insert1(831);
            }
        }
    }
}

void NPCUI::Draw_029( int mX, int mY )
{
    char tString[1000];

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[1641]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[1641]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[1641], uX, uY);
    sprintf(tString, "%d", mMYINFO->mUseAvatar.aTeacherPoint);
    mUTIL->DrawFont2D(tString, (uX + 174) - mUTIL->ReturnStringLength(tString) / 2, (uY + 54), 1);
    if ( bIsClick[0] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1646], uX + 213, uY + 187);
    if ( bIsClick[1] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1643], uX + 17, uY + 146);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1642], uX + 17, uY + 146, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1642], uX + 17, uY + 146);
    }   
}

void NPCUI::DrawForRollover_029( int mX, int mY )
{
}

#pragma endregion NPC029
