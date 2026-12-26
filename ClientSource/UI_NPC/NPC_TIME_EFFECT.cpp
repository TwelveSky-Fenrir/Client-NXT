#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#pragma region NPC052
//Time Effect
void NPCUI::Init_052( void )
{
    int i;

    nWorkIdx = 52;
    for ( i = 0; i < ARRAYSIZE(bIsClick); ++i )
        bIsClick[i] = 0;

    mMYINFO->mUseAvatar.aSelectTimeEffectType = mMYINFO->mUseAvatar.aStateTimeEffect / 60 - 1;
    if ( mMYINFO->mUseAvatar.aStateTimeEffect / 60 - 1 < 0 )
        mMYINFO->mUseAvatar.aSelectTimeEffectType = 0;

    switch (mMYINFO->mUseAvatar.aSelectTimeEffectType)
    {
    case 1:
        bIsClick[2] = 1;
        break;
    case 2:
        bIsClick[3] = 1;
        break;
    case 3:
        bIsClick[4] = 1;
        break;
    case 4:
        bIsClick[5] = 1;
        break;
    case 5:
        bIsClick[6] = 1;
        break;
    }
}

void NPCUI::LButtonDown_052( int mX, int mY )
{
    int i;
    int j;

    mMYINFO->AdjustScreenCoord( 299, 389, 267, &uX, &uY );
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 149, uY + 203, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
        return;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 47, uY + 203, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[1] = 1;
        return;
    }
    for (i = 0; i < 5; ++i)
    {
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[713], uX + 20, uY + 28 * i + 57, mX, mY))
            continue;

        for (j = 2; j < 7; ++j)
            bIsClick[j] = 0;
        GSOUND::PlayClick();
        bIsClick[i + 2] = 1;
        mMYINFO->mUseAvatar.aSelectTimeEffectType = i + 1;
        return;
    }
}

void NPCUI::LButtonUp_052( int mX, int mY )
{
    mMYINFO->AdjustScreenCoord( 299, 389, 267, &uX, &uY );
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 149, uY + 203, mX, mY ) )
            OffForClickNPC();
    }
    else if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 47, uY + 203, mX, mY ) )
        {
           mTRANSFER->T_TIME_EFFECT_SEND(mMYINFO->mUseAvatar.aSelectTimeEffectType);
            OffForClickNPC();
        }
    }
}

void NPCUI::Draw_052( int mX, int mY )
{
    int i;

    mMYINFO->AdjustScreenCoord( 299, 389, 267, &uX, &uY );
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3437], uX, uY);
    if ( bIsClick[0] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[13], uX + 149, uY + 203);
    if ( bIsClick[1] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[10], uX + 47, uY + 203);
    for ( i = 0; i < 5; ++i )
    {
        if ( bIsClick[i + 2] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[713], uX + 20, uY + 28 * i + 57);
    }
}

void NPCUI::DrawForRollover_052( int mX, int mY )
{
}

#pragma endregion NPC052
