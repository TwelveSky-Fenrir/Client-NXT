#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC007
void NPCUI::Init_007( void )
{
    if ( nInfo->nTribe - 2 != mMYINFO->mUseAvatar.aTribe )
    {
        mBASICUI->Insert1(143);
        return;
    }
    if (strcmp(mMYINFO->mUseAvatar.aGuildName, aEmptyChar) != 0)
    {
        mBASICUI->Insert1(385);
        return;
    }
    if (mMYINFO->mUseAvatar.aLevel1 < 30)
    {
        mBASICUI->Insert1(386);
        return;
    }
    if (mMYINFO->mUseAvatar.aMoney < 10000000)
    {
        mBASICUI->Insert1(387);
        return;
    }
    nWorkIdx = 7;
    for (int i = 0; i < ARRAYSIZE(bIsClick); ++i)
        bIsClick[i] = 0;
    mEDITBOX->Set(7);
    SetWindowTextA(mEDITBOX->mDATA[6], aEmptyChar);
}

void NPCUI::LButtonDown_007( int mX, int mY )
{
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[760]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[760]);
    if ( mX <= mEDITBOX->mEditBoxInfo[6][0] || mX >= mEDITBOX->mEditBoxInfo[6][2] || mY <= mEDITBOX->mEditBoxInfo[6][1] || mY >= mEDITBOX->mEditBoxInfo[6][3] )
    {
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[309], uX + 165, uY + 72, mX, mY ) )
        {
            GSOUND::PlayClick();
            bIsClick[0] = 1;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[307], uX + 202, uY + 72, mX, mY ) )
        {
            GSOUND::PlayClick();
            bIsClick[1] = 1;
        }
    }
    else
    {
        mEDITBOX->Set(7);
    }
}

void NPCUI::LButtonUp_007( int mX, int mY )
{
    char tString[1000];

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[760]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[760]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[309], uX + 165, uY + 72, mX, mY ) )
            return;
        if (!GetWindowTextA(mEDITBOX->mDATA[6], tString, 1000))
        {
            mBASICUI->Insert1(388);
            return;
        }
        if (!mUTIL->CheckNameString(tString))
        {
            mBASICUI->Insert1(389);
            return;
        }
        if (mBADWORD->Compare(tString) || strlen(tString) >= MAX_GUILD_NAME_LENGTH)
        {
            mBASICUI->Insert1(390);
            return;
        }
        mPLAY->DemandGuildCreate(tString);
        OffForClickNPC();
    }
    else if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[307], uX + 202, uY + 72, mX, mY ) )
            OffForClickNPC();
    }
}

void NPCUI::Draw_007( int mX, int mY )
{
    char tString[1000];

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[760]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[760]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[760], uX, uY);
    GetWindowTextA(mEDITBOX->mDATA[6], tString, 1000);
    mUTIL->DrawFont2D(tString, uX + 75, uY + 74, 1);
    if ( mEDITBOX->mDataIndex == 7 )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], uX + mUTIL->ReturnStringLength(tString) + 76, (uY + 74));
    }
    if ( bIsClick[0] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[309], uX + 165, uY + 72);
    if ( bIsClick[1] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[307], uX + 202, uY + 72);
}

void NPCUI::DrawForRollover_007( int mX, int mY )
{
}

#pragma endregion NPC007
