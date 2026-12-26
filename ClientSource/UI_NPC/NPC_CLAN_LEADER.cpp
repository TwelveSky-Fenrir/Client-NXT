#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC028
void NPCUI::Init_028( void )
{
    int i;

    if ( mMAIN->mWorldIndex == 40 )
    {
        mBASICUI->Insert1(110);
        return;
    }
    if ( nInfo->nTribe - 2 != mMYINFO->mUseAvatar.aTribe )
    {
        mBASICUI->Insert1(143);
        return;
    }
    if (mPLAY->ReturnTribeRole(mMYINFO->mUseAvatar.aName, mMYINFO->mUseAvatar.aTribe) != 1)
    {
        mBASICUI->Insert1(519);
        return;
    }

    nWorkIdx = 28;
    for (i = 0; i < 100; ++i)
        bIsClick[i] = 0;
    mEDITBOX->Set(17);
    SetWindowTextA(mEDITBOX->mDATA[16], aEmptyChar);
}

void NPCUI::LButtonDown_028( int mX, int mY )
{
    int i;

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[1593]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[1593]);
    if ( mX <= mEDITBOX->mEditBoxInfo[16][0] || mX >= mEDITBOX->mEditBoxInfo[16][2] || mY <= mEDITBOX->mEditBoxInfo[16][1] || mY >= mEDITBOX->mEditBoxInfo[16][3] )
    {
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1594], uX + 188, uY + 93, mX, mY ) )
        {
            GSOUND::PlayClick();
            bIsClick[0] = 1;
        }
        else
        {
            for ( i = 0; i < 12; ++i )
            {
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2647], uX + 188, uY + 24 * i + 169, mX, mY ) )
                {
                    GSOUND::PlayClick();
                    bIsClick[i + 1] = 1;
                    return;
                }
            }
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2600], uX + 213, uY + 464, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[13] = 1;
            }
        }
    }
    else
    {
        mEDITBOX->Set(17);
    }
}

void NPCUI::LButtonUp_028( int mX, int mY )
{
    int i;
    int j;
    int k;

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[1593]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[1593]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1594], uX + 188, uY + 93, mX, mY ) )
        {
            if ( GetWindowTextA(mEDITBOX->mDATA[16], mSubTribeMasterInput, 13) )
            {
                for ( i = 0; i < 12 && strcmp(mPLAY->mTribeInfo.mTribeSubMaster[mMYINFO->mUseAvatar.aTribe][i], aEmptyChar); ++i )
                    ;
                if ( i == 12 )
                {
                    mBASICUI->Insert1(772);
                }
                else
                {
                    for ( j = 0; j < 12 && strcmp(mPLAY->mTribeInfo.mTribeSubMaster[mMYINFO->mUseAvatar.aTribe][j], mSubTribeMasterInput); ++j )
                        ;
                    if ( j >= 12 )
                    {
                        mCBOXUI->Set(33, 768, aEmptyChar);
                    }
                    else
                    {
                        mBASICUI->Insert1(1148);
                    }
                }
            }
            else
            {
                mBASICUI->Insert1(771);
            }
        }
    }
    else
    {
        for ( k = 0; k < 12; ++k )
        {
            if ( bIsClick[k + 1] )
            {
                bIsClick[k + 1] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2647], uX + 188, uY + 24 * k + 169, mX, mY ) )
                {
                    if ( !strcmp(mPLAY->mTribeInfo.mTribeSubMaster[mMYINFO->mUseAvatar.aTribe][k], aEmptyChar) )
                    {
                        mBASICUI->Insert1(769);
                    }
                    else
                    {
                        strcpy(mSubTribeMasterInput, mPLAY->mTribeInfo.mTribeSubMaster[mMYINFO->mUseAvatar.aTribe][k]);
                        mCBOXUI->Set(34, 770, aEmptyChar);
                    }
                }
                return;
            }
        }
        if ( bIsClick[13] )
        {
            bIsClick[13] = 0;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2600], uX + 213, uY + 464, mX, mY ) )
                OffForClickNPC();
        }
    }
}

void NPCUI::Draw_028( int mX, int mY )
{
    char tString[1000];
    int i;
    
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[1593]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[1593]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[1593], uX, uY);
    GetWindowTextA(mEDITBOX->mDATA[16], tString, 1000);
    mUTIL->DrawFont2D(tString, uX + 79, uY + 96, 1);
    if ( mEDITBOX->mDataIndex == 17 )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], uX + mUTIL->ReturnStringLength(tString) + 80, (uY + 96) );
    }
    for ( i = 0; i < 12; ++i )
    {
        if ( strcmp(mPLAY->mTribeInfo.mTribeSubMaster[mMYINFO->mUseAvatar.aTribe][i], aEmptyChar) )
        {
            strcpy(tString, mPLAY->mTribeInfo.mTribeSubMaster[mMYINFO->mUseAvatar.aTribe][i]);
            mUTIL->DrawFont2D(tString, (uX + 117) - mUTIL->ReturnStringLength(tString) / 2, (uY + 24 * i + 172), 1);
        }
    }
    if ( bIsClick[0] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1595], uX + 188, uY + 93);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1594], uX + 188, uY + 93, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1594], uX + 188, uY + 93);
    }
    for ( i = 0; i < 12; ++i )
    {
        if ( bIsClick[i + 1] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2648], uX + 188, uY + 24 * i + 169);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2647], uX + 188, uY + 24 * i + 169, mX, mY ) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2647], uX + 188, uY + 24 * i + 169);
        }
    }
    if ( bIsClick[13] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2601], uX + 213, uY + 464);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2600], uX + 213, uY + 464, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2600], uX + 213, uY + 464);
    }
}

void NPCUI::DrawForRollover_028( int mX, int mY )
{
}

void NPCUI::ProcessForTribeSubMaster( int tTribeSort )
{
    if ( tTribeSort == 1 )
    {
        SetWindowTextA(mEDITBOX->mDATA[16], aEmptyChar);
        mPLAY->DemandInsertTribeSubMaster(mSubTribeMasterInput);
    }
    else if ( tTribeSort == 2 )
    {
        mPLAY->DemandDeleteTribeSubMaster(mSubTribeMasterInput);
    }
}

#pragma endregion NPC028
