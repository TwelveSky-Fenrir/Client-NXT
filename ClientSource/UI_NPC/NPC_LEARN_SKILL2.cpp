#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC034
void NPCUI::Init_034( void )
{
    int i;

    if ( nInfo->nTribe - 2 != mMYINFO->mUseAvatar.aTribe )
    {
        mBASICUI->Insert1(143);
        return;
    }
    nWorkIdx = 34;
    for (i = 0; i < ARRAYSIZE(bIsClick); ++i)
        bIsClick[i] = 0;
    unk7 = 0;
    nData1 = 0;
}

void NPCUI::LButtonDown_034( int mX, int mY )
{
    SKILL_INFO *v13;
    char tString[1000];
    int v15;
    int i;
    int j;

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2645]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2645]);
    v15 = 0;

    for ( v15 = 0; v15 < 3 ; v15++ )
    {
        for ( i = 0; i < 8 ; i++ )
        {
            if ( nInfo->nSkillInfo2[mMYINFO->mUseAvatar.aPreviousTribe][unk7][v15][i] >= 1 && mX > uX + 76 * v15 + 35 && mX < uX + 76 * v15 + 85 && mY > uY + 54 * i + 71 && mY < uY + 54 * i + 121 )            
            {
                GSOUND::PlayClick();
                v13 = mSKILL->Search(nInfo->nSkillInfo2[mMYINFO->mUseAvatar.aPreviousTribe][unk7][v15][i]);
                if ( v13 )
                {
                    if ( mMYINFO->mUseAvatar.aSkillPoint >= v13->sLearnSkillPoint )
                    {
                        for ( j = 0; j < 40 && (mMYINFO->mUseAvatar.aSkill[j][0] < 1 || mMYINFO->mUseAvatar.aSkill[j][0] != v13->sIndex); ++j )
                            ;
                        if ( j >= 40 )
                        {
                            switch ( v13->sType )
                            {
                                case 1:
                                    for ( j = 0; j < 10 && mMYINFO->mUseAvatar.aSkill[j][0] >= 1; ++j )
                                        ;
                                    if ( j != 10 )
                                        goto LABEL_58;
                                    goto LABEL_57;
                                case 2:
                                    for ( j = 20; j < 30 && mMYINFO->mUseAvatar.aSkill[j][0] >= 1; ++j )
                                        ;
                                    if ( j != 30 )
                                        goto LABEL_58;
                                    goto LABEL_57;
                                case 3:
                                    for ( j = 10; j < 20 && mMYINFO->mUseAvatar.aSkill[j][0] >= 1; ++j )
                                        ;
                                    if ( j != 20 )
                                        goto LABEL_58;
                                    for ( j = 30; j < 40 && mMYINFO->mUseAvatar.aSkill[j][0] >= 1; ++j )
                                        ;
                                    if ( j != 40 )
                                        goto LABEL_58;
                                    goto LABEL_57;
                                case 4:
                                    for ( j = 10; j < 20 && mMYINFO->mUseAvatar.aSkill[j][0] >= 1; ++j )
                                        ;
                                    if ( j != 20 )
                                        goto LABEL_58;
                                    for ( j = 30; j < 40 && mMYINFO->mUseAvatar.aSkill[j][0] >= 1; ++j )
                                        ;
                                    if ( j == 40 )
                                    {
        LABEL_57:
                                        mBASICUI->Insert1(137);
                                    }
                                    else
                                    {
        LABEL_58:
                                        nData1 = nInfo->nSkillInfo2[mMYINFO->mUseAvatar.aPreviousTribe][unk7][v15][i];
                                        sprintf(tString, "[%s]%s", v13->sName, mMESSAGE->Return(144));
                                        mCBOXUI->Set(29, tString, aEmptyChar);
                                    }
                                    break;
                            }
                        }
                        else
                        {
                            mBASICUI->Insert1(136);
                        }
                    }
                    else
                    {
                        mBASICUI->Insert1(135);
                    }
                }
                break;
            }
        }
    }
    
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 173, uY + 357, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 232, uY + 357, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[1] = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 252, uY + 25, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[2] = 1;
    }
}

void NPCUI::LButtonUp_034( int mX, int mY )
{
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2645]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2645]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 173, uY + 357, mX, mY ) )
        {
            if ( --unk7 < 0 )
                unk7 = 0;
        }
    }
    else if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 232, uY + 357, mX, mY ) )
        {
            if ( ++unk7 > 2 )
                unk7 = 2;
        }
    }
    else if ( bIsClick[2] )
    {
        bIsClick[2] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 252, uY + 25, mX, mY ) )
            OffForClickNPC();
    }
}

void NPCUI::Draw_034( int mX, int mY )
{
    SKILL_INFO *v14;
    char tString[1000];
    int i;
    int j;
    int v18;

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2645]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2645]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2645], uX, uY);
    for ( i = 0; i < 3; ++i )
    {
        for ( j = 0; j < 8; ++j )
        {
            if ( nInfo->nSkillInfo2[mMYINFO->mUseAvatar.aPreviousTribe][unk7][i][j] >= 1 )
            {
                v14 = mSKILL->Search(nInfo->nSkillInfo2[mMYINFO->mUseAvatar.aPreviousTribe][unk7][i][j]);
                if ( v14 )
                {
                    v18 = v14->sDataNumber2D - 1;
                    if ( nData1 == v14->sIndex )
                        ++v18;
                    GIMAGE2D::Display(&mGDATA->mUI_ICON[v18], uX + 76 * i + 35, uY + 54 * j + 71);
                }
            }
        }
    }
    sprintf(tString, "%s : %d", mMESSAGE->Return(133), mMYINFO->mUseAvatar.aSkillPoint);
    mUTIL->DrawFont2D(tString, (uX + 74) - mUTIL->ReturnStringLength(tString) / 2, (uY + 361), 3);

    sprintf(tString, "%d / 3", unk7 + 1);
    mUTIL->DrawFont2D(tString, (uX + 212) - mUTIL->ReturnStringLength(tString) / 2, (uY + 361), 1);

    if ( bIsClick[0] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 173, uY + 357);
    if ( bIsClick[1] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 232, uY + 357);
    if ( bIsClick[2] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 252, uY + 25);
}

void NPCUI::DrawForRollover_034( int mX, int mY )
{
    SKILL_INFO *v6;
    int i, j;

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2645]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2645]);
    for ( i = 0; i < 3; i++ )
    {
        for ( j = 0; j < 8; j++ )
        {
            if ( nInfo->nSkillInfo2[mMYINFO->mUseAvatar.aPreviousTribe][unk7][i][j] >= 1 && mX > uX + 76 * i + 35 && mX < uX + 76 * i + 85 && mY > uY + 54 * j + 71 && mY < uY + 54 * j + 121 )
            {
                v6 = mSKILL->Search(nInfo->nSkillInfo2[mMYINFO->mUseAvatar.aPreviousTribe][unk7][i][j]);
                if ( v6 )
                    mSKILLUI->DrawSkillInfo( mX, mY, v6->sIndex, v6->sLearnSkillPoint);
                return;
            }
        }
    }
}

#pragma endregion NPC034
