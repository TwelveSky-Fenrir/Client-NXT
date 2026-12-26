#include "H01_Platform.h"
#include "H02_GNetwork.h"
#include "H07_GUI.h"

#pragma region OPTIONUI
extern UINT auto_cpu_gpu;
int degisken = 21;
extern void SaveAutoCpu();


BOOL OPTIONUI::Init( void )
{
    mActive = 0;
    return 1;
}

void OPTIONUI::Free( void )
{
}

void OPTIONUI::InitForEnterZone( void )
{
    Init();
}

void OPTIONUI::Set( void )
{
    int i;

    mActive = 1;
    for ( i = 0; i < 80; ++i )
        bIsClick[i] = 0;
}

void OPTIONUI::Off( void )
{
    if ( mActive )
        mActive = 0;
}

BOOL OPTIONUI::LBUTTONDOWN( int mX, int mY )
{
    BOOL result;

    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[325]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[325]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 250, uY + 6, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[334], uX + 202, uY + 596, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[1] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[680], uX + 148, uY + 596, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[2] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 42, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[3] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 42, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[4] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 63, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[5] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 63, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[6] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 84, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[7] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 84, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[8] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 105, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[9] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 105, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[10] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 126, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[11] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 126, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[12] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 147, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[13] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 147, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[14] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 168, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[15] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 168, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[16] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 189, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[17] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 189, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[18] = 1;
        result = 1;
    }


    /*Show Damage*/
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 366, uY + 41, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[48] = 1;
        result = 1;
        }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 464, uY + 41, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[49] = 1;
        result = 1;
        }

        /*Stellar Effect*/
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 366, uY + 41 + (degisken * 1), mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[50] = 1;
        result = 1;
        }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 464, uY + 41 + (degisken * 1), mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[51] = 1;
        result = 1;
        }

        /*Guild Logo*/
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 366, uY + 41 + (degisken * 2), mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[52] = 1;
        result = 1;
        }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 464, uY + 41 + (degisken * 2), mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[53] = 1;
        result = 1;
        }

		//enchant effect
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 366, uY + 41 + (degisken * 3), mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[54] = 1;
        result = 1;
        }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 464, uY + 41 + (degisken * 3), mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[55] = 1;
        result = 1;
        }

    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1606], uX + int( (float)mGAMEOPTION[0].mSoundOption[0] * 94.0f / 100.0f ) + 128, uY + 275, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[23] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1606], uX + int( (float)mGAMEOPTION[0].mSoundOption[1] * 94.0f / 100.0f ) + 128, uY + 298, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[24] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 322, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[25] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 322, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[26] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 378, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[27] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 378, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[28] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 399, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[29] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 399, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[30] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 420, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[31] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 420, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[32] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 441, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[33] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 441, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[34] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 462, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[35] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 462, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[36] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 483, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[37] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 483, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[38] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 504, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[39] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 504, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[40] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 525, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[41] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 525, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[42] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 546, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[43] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 546, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[44] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 567, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[45] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 567, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[46] = 1;
        result = 1;
    }
    else
    {
        result = GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[325], uX, uY, mX, mY);
    }
    return result;
}

#define OPTIONUI_CHOICE_MIN( opClick, opImg, opX, opY, opValue, opMin ) { \
    if ( bIsClick[opClick] ) \
    { \
        bIsClick[opClick] = 0; \
        if ( !GIMAGE2D::CheckIn( &mGDATA->mUI_MAIN[opImg], opX, opY, mX, mY ) ) \
            return 1; \
        if ( --opValue < opMin ) \
            opValue = opMin; \
        mGAMEOPTION->Save(); \
        return 1; \
    } \
}
#define OPTIONUI_CHOICE_MAX( opClick, opImg, opX, opY, opValue, opMax ) { \
    if ( bIsClick[opClick] ) \
    { \
        bIsClick[opClick] = 0; \
        if ( !GIMAGE2D::CheckIn( &mGDATA->mUI_MAIN[opImg], opX, opY, mX, mY ) ) \
            return 1; \
        if ( ++opValue > opMax ) \
            opValue = opMax; \
        mGAMEOPTION->Save(); \
        return 1; \
    } \
}
BOOL OPTIONUI::LBUTTONUP( int mX, int mY )
{
    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[325]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[325]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 250, uY + 6, mX, mY) )
            Off();
        return 1;
    }
    if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[334], uX + 202, uY + 596, mX, mY) )
        {
            mApp->hAbortProgram = 1;
            Off();
        }
        return 1;
    }
    if ( bIsClick[2] )
    {
        bIsClick[2] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[680], uX + 148, uY + 596, mX, mY) )
        {
            mNETWORK->CLOSE();
            mMAIN->mMainMode = 2;
            mMAIN->mSubMode = 0;
            mMAIN->mTicks = 0;
            Off();
        }
        return 1;
    }
    OPTIONUI_CHOICE_MIN( 3, 995, uX + 127, uY + 42, mGAMEOPTION[0].mParticleEffect, 0 );
    OPTIONUI_CHOICE_MAX( 4, 996, uX + 225, uY + 42, mGAMEOPTION[0].mParticleEffect, 1 );
    OPTIONUI_CHOICE_MIN( 5, 995, uX + 127, uY + 63, mGAMEOPTION[0].mVisualArea, 1 );
    OPTIONUI_CHOICE_MAX( 6, 996, uX + 225, uY + 63, mGAMEOPTION[0].mVisualArea, 3 );
    OPTIONUI_CHOICE_MIN( 7, 995, uX + 127, uY + 84, mGAMEOPTION[0].mShadow, 0 );
    OPTIONUI_CHOICE_MAX( 8, 996, uX + 225, uY + 84, mGAMEOPTION[0].mShadow, 1 );
    OPTIONUI_CHOICE_MIN( 9, 995, uX + 127, uY + 105, mGAMEOPTION[0].mDisplayName, 0 );
    OPTIONUI_CHOICE_MAX(10, 996, uX + 225, uY + 105, mGAMEOPTION[0].mDisplayName, 1 );
    OPTIONUI_CHOICE_MIN(11, 995, uX + 127, uY + 126, mGAMEOPTION[0].mDisplayStat, 0 );
    OPTIONUI_CHOICE_MAX(12, 996, uX + 225, uY + 126, mGAMEOPTION[0].mDisplayStat, 1 );
    OPTIONUI_CHOICE_MIN(13, 995, uX + 127, uY + 147, mGAMEOPTION[0].mSkillEffect, 0 );
    OPTIONUI_CHOICE_MAX(14, 996, uX + 225, uY + 147, mGAMEOPTION[0].mSkillEffect, 1 );
    OPTIONUI_CHOICE_MIN(15, 995, uX + 127, uY + 168, mGAMEOPTION[0].mWarMode, 0 );
    OPTIONUI_CHOICE_MAX(16, 996, uX + 225, uY + 168, mGAMEOPTION[0].mWarMode, 3 );
    OPTIONUI_CHOICE_MIN(17, 995, uX + 127, uY + 189, mGAMEOPTION[0].mBrightness, 1 );
    OPTIONUI_CHOICE_MAX(18, 996, uX + 225, uY + 189, mGAMEOPTION[0].mBrightness, 9 );
    //if ( bIsClick[3] )
    //{
    //    bIsClick[3] = 0;
    //    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 42, mX, mY) )
    //        return 1;
    //    if ( --mGAMEOPTION[0].mParticleEffect < 0 )
    //        mGAMEOPTION[0].mParticleEffect = 0;
    //    goto LABEL_270;
    //}
    //if ( bIsClick[4] )
    //{
    //    bIsClick[4] = 0;
    //    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 42, mX, mY) )
    //        return 1;
    //    if ( ++mGAMEOPTION[0].mParticleEffect > 1 )
    //        mGAMEOPTION[0].mParticleEffect = 1;
    //    goto LABEL_270;
    //}
    //if ( bIsClick[5] )
    //{
    //    bIsClick[5] = 0;
    //    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 63, mX, mY) )
    //        return 1;
    //    if ( --mGAMEOPTION[0].mVisualArea < 1 )
    //        mGAMEOPTION[0].mVisualArea = 1;
    //    goto LABEL_270;
    //}
    //if ( bIsClick[6] )
    //{
    //    bIsClick[6] = 0;
    //    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 63, mX, mY) )
    //        return 1;
    //    if ( ++mGAMEOPTION[0].mVisualArea > 3 )
    //        mGAMEOPTION[0].mVisualArea = 3;
    //    goto LABEL_270;
    //}
    //if ( bIsClick[7] )
    //{
    //    bIsClick[7] = 0;
    //    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 84, mX, mY) )
    //        return 1;
    //    if ( --mGAMEOPTION[0].mShadow < 0 )
    //        mGAMEOPTION[0].mShadow = 0;
    //    goto LABEL_270;
    //}
    //if ( bIsClick[8] )
    //{
    //    bIsClick[8] = 0;
    //    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 84, mX, mY) )
    //        return 1;
    //    if ( ++mGAMEOPTION[0].mShadow > 1 )
    //        mGAMEOPTION[0].mShadow = 1;
    //    goto LABEL_270;
    //}
    //if ( bIsClick[9] )
    //{
    //    bIsClick[9] = 0;
    //    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 105, mX, mY) )
    //        return 1;
    //    if ( --mGAMEOPTION[0].mDisplayName < 0 )
    //        mGAMEOPTION[0].mDisplayName = 0;
    //    goto LABEL_270;
    //}
    //if ( bIsClick[10] )
    //{
    //    bIsClick[10] = 0;
    //    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 105, mX, mY) )
    //        return 1;
    //    if ( ++mGAMEOPTION[0].mDisplayName > 1 )
    //        mGAMEOPTION[0].mDisplayName = 1;
    //    goto LABEL_270;
    //}
    //if ( bIsClick[11] )
    //{
    //    bIsClick[11] = 0;
    //    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 126, mX, mY) )
    //        return 1;
    //    if ( --mGAMEOPTION[0].mDisplayStat < 0 )
    //        mGAMEOPTION[0].mDisplayStat = 0;
    //    goto LABEL_270;
    //}
    //if ( bIsClick[12] )
    //{
    //    bIsClick[12] = 0;
    //    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 126, mX, mY) )
    //        return 1;
    //    if ( ++mGAMEOPTION[0].mDisplayStat > 1 )
    //        mGAMEOPTION[0].mDisplayStat = 1;
    //    goto LABEL_270;
    //}
    //if ( bIsClick[13] )
    //{
    //    bIsClick[13] = 0;
    //    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 147, mX, mY) )
    //        return 1;
    //    if ( --mGAMEOPTION[0].mSkillEffect < 0 )
    //        mGAMEOPTION[0].mSkillEffect = 0;
    //    goto LABEL_270;
    //}
    //if ( bIsClick[14] )
    //{
    //    bIsClick[14] = 0;
    //    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 147, mX, mY) )
    //        return 1;
    //    if ( ++mGAMEOPTION[0].mSkillEffect > 1 )
    //        mGAMEOPTION[0].mSkillEffect = 1;
    //    goto LABEL_270;
    //}
    //if ( bIsClick[15] )
    //{
    //    bIsClick[15] = 0;
    //    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 168, mX, mY) )
    //        return 1;
    //    if ( --mGAMEOPTION[0].mWarMode < 0 )
    //        mGAMEOPTION[0].mWarMode = 0;
    //    goto LABEL_270;
    //}
    //if ( bIsClick[16] )
    //{
    //    bIsClick[16] = 0;
    //    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 168, mX, mY) )
    //        return 1;
    //    if ( ++mGAMEOPTION[0].mWarMode > 3 )
    //        mGAMEOPTION[0].mWarMode = 3;
    //    goto LABEL_270;
    //}
    //if ( bIsClick[17] )
    //{
    //    bIsClick[17] = 0;
    //    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 189, mX, mY) )
    //        return 1;
    //    if ( --mGAMEOPTION[0].mBrightness < 1 )
    //        mGAMEOPTION[0].mBrightness = 1;
    //    goto LABEL_270;
    //}
    //if ( bIsClick[18] )
    //{
    //    bIsClick[18] = 0;
    //    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 189, mX, mY) )
    //        return 1;
    //    if ( ++mGAMEOPTION[0].mBrightness > 9 )
    //        mGAMEOPTION[0].mBrightness = 9;
    //    goto LABEL_270;
    //}

if (bIsClick[48])
{
    bIsClick[48] = 0;
    if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 366, uY + 41, mX, mY))
        return 1;

    SetShowDamage(FALSE);

    return 1;
}
if (bIsClick[49])
{
    bIsClick[49] = 0;
    if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 464, uY + 41, mX, mY))
        return 1;

    SetShowDamage(TRUE);

    return 1;
}

OPTIONUI_CHOICE_MIN(50, 995, uX + 366, uY + 41 + (degisken * 1), mGAMEOPTION->mStellarEffect, 0);
OPTIONUI_CHOICE_MAX(51, 996, uX + 464, uY + 41 + (degisken * 1), mGAMEOPTION->mStellarEffect, 1);

OPTIONUI_CHOICE_MIN(52, 995, uX + 366, uY + 41 + (degisken * 2), mGAMEOPTION->mGuildLogoUI, 0);
OPTIONUI_CHOICE_MAX(53, 996, uX + 464, uY + 41 + (degisken * 2), mGAMEOPTION->mGuildLogoUI, 1);

OPTIONUI_CHOICE_MIN(54, 995, uX + 366, uY + 41 + (degisken * 3), mGAMEOPTION->mEnchantEffect, 0);
OPTIONUI_CHOICE_MAX(55, 996, uX + 464, uY + 41 + (degisken * 3), mGAMEOPTION->mEnchantEffect, 1);
    
    #ifndef LNW33
    if ( bIsClick[19] )
    {
        bIsClick[19] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 210, mX, mY) )
            return 1;
        //mUTIL->AdjustViewEnvironment2();
        //mGAMEOPTION->Save();

        if (--auto_cpu_gpu < 1)
            auto_cpu_gpu = 0;
        SaveAutoCpu();

        return 1;
    }
    if (bIsClick[20])
    {
        bIsClick[20] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 210, mX, mY))
            return 1;
        //mUTIL->AdjustViewEnvironment2();
        //mGAMEOPTION->Save();

        if (++auto_cpu_gpu > 1)
            auto_cpu_gpu = 1;
        SaveAutoCpu();

        return 1;
    }
    #endif
    
    //if (bIsClick[21])
    //{
    //    bIsClick[21] = 0;
    //    if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 231, mX, mY))
    //        return 1;
    //    //if (--mGAMEOPTION[0].mBrightness < 1)
    //    //    mGAMEOPTION[0].mBrightness = 1;
    //    //mGAMEOPTION->Save();
    //
    //    return 1;
    //}
    //else if (bIsClick[22])
    //{
    //    bIsClick[22] = 0;
    //    if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 231, mX, mY))
    //        return 1;
    //    //if (++mGAMEOPTION[0].mBrightness > 9)
    //    //    mGAMEOPTION[0].mBrightness = 9;
    //    //mGAMEOPTION->Save();
    //
    //    return 1;
    //}

    if ( bIsClick[23] )
    {
        bIsClick[23] = 0;
        mGAMEOPTION->Save();
        return 1;
    }
    if ( bIsClick[24] )
    {
        bIsClick[24] = 0;
        mGAMEOPTION->Save();
        return 1;
    }
    if ( bIsClick[25] )
    {
        bIsClick[25] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 322, mX, mY) )
            return 1;
        if ( mGAMEOPTION[0].mSoundOption[2] == 1 )
        {
            mMYINFO->mBGMPlayPostTime = mApp->hPresentElapsedSeconds;
            mGDATA->mZONE.mBGM.Stop();
        }
        if ( --mGAMEOPTION[0].mSoundOption[2] < 0 )
            mGAMEOPTION[0].mSoundOption[2] = 0;
    }
    else if ( bIsClick[26] )
    {
        bIsClick[26] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 322, mX, mY) )
            return 1;
        if ( !mGAMEOPTION[0].mSoundOption[2] )
        {
            mMYINFO->mBGMPlayPostTime = mApp->hPresentElapsedSeconds;
            mGDATA->mZONE.mBGM.Play( 0, 100, 0);
        }
        if ( ++mGAMEOPTION[0].mSoundOption[2] > 1 )
            mGAMEOPTION[0].mSoundOption[2] = 1;
    }
    else if ( bIsClick[27] )
    {
        bIsClick[27] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 378, mX, mY) )
            return 1;
        if ( --mGAMEOPTION[0].mQSlotStyle < 1 )
            mGAMEOPTION[0].mQSlotStyle = 1;
    }
    else if ( bIsClick[28] )
    {
        bIsClick[28] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 378, mX, mY) )
            return 1;
        if ( ++mGAMEOPTION[0].mQSlotStyle > 2 )
            mGAMEOPTION[0].mQSlotStyle = 2;
    }
    else if ( bIsClick[29] )
    {
        bIsClick[29] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 399, mX, mY) )
            return 1;
        if ( --mGAMEOPTION[0].mMetureMode < 0 )
            mGAMEOPTION[0].mMetureMode = 0;
    }
    else if ( bIsClick[30] )
    {
        bIsClick[30] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 399, mX, mY) )
            return 1;
        if ( ++mGAMEOPTION[0].mMetureMode > 1 )
            mGAMEOPTION[0].mMetureMode = 1;
    }
    else if ( bIsClick[31] )
    {
        bIsClick[31] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 420, mX, mY) )
            return 1;
        if ( --mGAMEOPTION[0].mWhisperAccept < 0 )
            mGAMEOPTION[0].mWhisperAccept = 0;
    }
    else if ( bIsClick[32] )
    {
        bIsClick[32] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 420, mX, mY) )
            return 1;
        if ( ++mGAMEOPTION[0].mWhisperAccept > 1 )
            mGAMEOPTION[0].mWhisperAccept = 1;
    }
    else if ( bIsClick[33] )
    {
        bIsClick[33] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 441, mX, mY) )
            return 1;
        if ( --mGAMEOPTION[0].mDuelAccept < 0 )
            mGAMEOPTION[0].mDuelAccept = 0;
    }
    else if ( bIsClick[34] )
    {
        bIsClick[34] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 441, mX, mY) )
            return 1;
        if ( ++mGAMEOPTION[0].mDuelAccept > 1 )
            mGAMEOPTION[0].mDuelAccept = 1;
    }
    else if ( bIsClick[35] )
    {
        bIsClick[35] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 462, mX, mY) )
            return 1;
        if ( --mGAMEOPTION[0].mTradeAccept < 0 )
            mGAMEOPTION[0].mTradeAccept = 0;
    }
    else if ( bIsClick[36] )
    {
        bIsClick[36] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 462, mX, mY) )
            return 1;
        if ( ++mGAMEOPTION[0].mTradeAccept > 1 )
            mGAMEOPTION[0].mTradeAccept = 1;
    }
    else if ( bIsClick[37] )
    {
        bIsClick[37] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 483, mX, mY) )
            return 1;
        if ( --mGAMEOPTION[0].mFriendAccept < 0 )
            mGAMEOPTION[0].mFriendAccept = 0;
    }
    else if ( bIsClick[38] )
    {
        bIsClick[38] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 483, mX, mY) )
            return 1;
        if ( ++mGAMEOPTION[0].mFriendAccept > 1 )
            mGAMEOPTION[0].mFriendAccept = 1;
    }
    else if ( bIsClick[39] )
    {
        bIsClick[39] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 504, mX, mY) )
            return 1;
        if ( --mGAMEOPTION[0].mTSAccept < 0 )
            mGAMEOPTION[0].mTSAccept = 0;
    }
    else if ( bIsClick[40] )
    {
        bIsClick[40] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 504, mX, mY) )
            return 1;
        if ( ++mGAMEOPTION[0].mTSAccept > 1 )
            mGAMEOPTION[0].mTSAccept = 1;
    }
    else if ( bIsClick[41] )
    {
        bIsClick[41] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 525, mX, mY) )
            return 1;
        if ( --mGAMEOPTION[0].mPartyAccpet < 0 )
            mGAMEOPTION[0].mPartyAccpet = 0;
    }
    else if ( bIsClick[42] )
    {
        bIsClick[42] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 525, mX, mY) )
            return 1;
        if ( ++mGAMEOPTION[0].mPartyAccpet > 1 )
            mGAMEOPTION[0].mPartyAccpet = 1;
    }
    else if ( bIsClick[43] )
    {
        bIsClick[43] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 546, mX, mY) )
            return 1;
        if ( --mGAMEOPTION[0].mGuildAccept < 0 )
            mGAMEOPTION[0].mGuildAccept = 0;
    }
    else if ( bIsClick[44] )
    {
        bIsClick[44] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 546, mX, mY) )
            return 1;
        if ( ++mGAMEOPTION[0].mGuildAccept > 1 )
            mGAMEOPTION[0].mGuildAccept = 1;
    }
    else if ( bIsClick[45] )
    {
        bIsClick[45] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 127, uY + 567, mX, mY) )
            return 1;
        if ( --mGAMEOPTION[0].mWarAccept < 0 )
            mGAMEOPTION[0].mWarAccept = 0;
    }
    else
    {
        if ( !bIsClick[46] )
            return 0;
        bIsClick[46] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 225, uY + 567, mX, mY) )
            return 1;
        if ( ++mGAMEOPTION[0].mWarAccept > 1 )
            mGAMEOPTION[0].mWarAccept = 1;
    }
    mGAMEOPTION->Save();
    return 1;
}
#undef OPTIONUI_CHOICE_MIN
#undef OPTIONUI_CHOICE_MAX

BOOL OPTIONUI::RBUTTONDOWN( int mX, int mY )
{
    return 0;
}

BOOL OPTIONUI::RBUTTONUP( int mX, int mY )
{
    return 0;
}

BOOL OPTIONUI::KEYBOARD( void )
{
    BOOL result = FALSE;
    DWORD j;
    DWORD i;

    if ( mActive )
    {
        for ( i = 0; i < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[i].dwData & 0x80) == 0; ++i )
            ;
        if ( i != mGXD->mKeyboardBufferedDataNum && mGXD->mKeyboardBufferedData[i].dwOfs == DIK_ESCAPE )
        {
            Off();
            result = TRUE;
        }
    }
    else if ( mMAIN->mMainMode == 6 && mMAIN->mSubMode == 4 )
    {
        for ( j = 0; j < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[j].dwData & 0x80) == 0; ++j )
            ;
        if ( j != mGXD->mKeyboardBufferedDataNum && mGXD->mKeyboardBufferedData[j].dwOfs == DIK_ESCAPE )
        {
            if ( mSTATUSUI->mActive || mINVENUI->mActive || mSKILLUI->mActive || 
                mQUESTUI->mActive || mPARTYUI->mActive || mFRIENDUI->mActive || 
                mGUILDUI->mActive || mHELPUI->mActive || mTRIBEUI->mActive || 
                mTRIBEBANKUI->mActive || mTRIBEVOTEUI->mActive || mAUTOUI->mActive || 
                mANIMALUI->mActive || mBONUSUI->mActive || mTRIBESKILLUI->mActive || 
                mHOISUNDO_UI->mActive || mGUILD_RANKING_UI->mActive || 
                mRANK_BUFF_UI->mActive || mCAPSULE_SHOPUI->mActive || 
                mHERORANKUI->mActive || mCHUGSOUNG_WAR_UI->mActive || 
                mMYINFO->mCheck319TypeTop20RankState || mCOSTUMEUI->mActive || mSTELLARUI->mActive || mDREWARD_UI->mActive ||
                mDRUNKUI->mActive || mMIXSKILLUI->mActive )
            {
                mUI->OffAllSubUI(1);
            }
            else
            {
                Set();
            }
            result = TRUE;
        }
    }
    return result;
}

void OPTIONUI::Draw( int mX, int mY )
{
    char tString[1000];
    int tPosX, tPosY;

    if ( mActive )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[325]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[325]);
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[325], uX, uY, mX, mY) )
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[325], uX, uY);
        if ( mGAMEOPTION[0].mParticleEffect )
        {
            if ( mGAMEOPTION[0].mParticleEffect == 1 )
            {
                strcpy(tString, mMESSAGE->Return(159));
            }
        }
        else
        {
            strcpy(tString, mMESSAGE->Return(158));
        }
        tPosX = uX + 185;
        tPosY = uY + 46;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);

        switch ( mGAMEOPTION[0].mVisualArea )
        {
        case 1:
        case 2:
        case 3:
            strcpy(tString, mMESSAGE->Return(159 + mGAMEOPTION[0].mVisualArea));
            break;
        }
        tPosY = uY + 67;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);

        if ( mGAMEOPTION[0].mShadow )
        {
            if ( mGAMEOPTION[0].mShadow == 1 )
            {
                strcpy(tString, mMESSAGE->Return(169));
            }
        }
        else
        {
            strcpy(tString, mMESSAGE->Return(168));
        }
        tPosY = uY + 88;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);

        if ( mGAMEOPTION[0].mDisplayName )
        {
            if ( mGAMEOPTION[0].mDisplayName == 1 )
            {
                strcpy(tString, mMESSAGE->Return(171));
            }
        }
        else
        {
            strcpy(tString, mMESSAGE->Return(170));
        }
        tPosY = uY + 109;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);

        if ( mGAMEOPTION[0].mDisplayStat )
        {
            if ( mGAMEOPTION[0].mDisplayStat == 1 )
            {
                strcpy(tString, mMESSAGE->Return(173));
            }
        }
        else
        {
            strcpy(tString, mMESSAGE->Return(172));
        }
        tPosY = uY + 130;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);

        if ( mGAMEOPTION[0].mSkillEffect )
        {
            if ( mGAMEOPTION[0].mSkillEffect == 1 )
            {
                strcpy(tString, mMESSAGE->Return(175));
            }
        }
        else
        {
            strcpy(tString, mMESSAGE->Return(174));
        }
        tPosY = uY + 151;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);

        switch ( mGAMEOPTION[0].mWarMode )
        {
            case 0:
            case 1:
            case 2:
            case 3:
                strcpy(tString, mMESSAGE->Return(176+mGAMEOPTION[0].mWarMode));
                break;
        }
        tPosY = uY + 172;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);

        switch ( mGAMEOPTION[0].mBrightness )
        {
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
                strcpy(tString, mMESSAGE->Return(181+mGAMEOPTION[0].mBrightness));
                break;
        }
        tPosY = uY + 193;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);

        //
        #ifndef LNW33
        int ssX = uX + 70;
        tPosY = uY + 210;
        sprintf(tString, "Auto CPU");
        mUTIL->DrawFont2D(tString, ssX  - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);
        sprintf(tString, "%s", auto_cpu_gpu ? "TRUE" : "FALSE" );
        tPosY = uY + 210;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);
        #endif

        //
        //tPosY = uY + 231;
        //sprintf(tString, "Fast Load");
        //mUTIL->DrawFont2D(tString, ssX  - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);
        //sprintf(tString, "%s", "ff");
        //tPosY = uY + 231;
        //mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);


        int ssX = uX + 80;

        int x = 270;
        sprintf(tString, "Show Damage");
        mUTIL->DrawFont2D(tString, ssX + 227 - 36, uY + 45, 1);
        sprintf(tString, "%s", IsShowDamage() ? "Enabled" : "Disabled");
        mUTIL->DrawFont2D(tString, tPosX + 238 - mUTIL->ReturnStringLength(tString) / 2, uY + 45, 1);
    
        sprintf(tString, "Stellar Effect");
        mUTIL->DrawFont2D(tString, ssX + 227 - 36, uY + 45 + (degisken * 1), 1);
        sprintf(tString, "%s", mGAMEOPTION->mStellarEffect ? "Enabled" : "Disabled");
        mUTIL->DrawFont2D(tString, tPosX + 238 - mUTIL->ReturnStringLength(tString) / 2, uY + 45 + (degisken * 1), 1);
       
        sprintf(tString, "Guild Logo UI");
        mUTIL->DrawFont2D(tString, ssX + 227 - 36, uY + 45 + (degisken * 2), 1);
        sprintf(tString, "%s", mGAMEOPTION->mGuildLogoUI ? "Enabled" : "Disabled");
        mUTIL->DrawFont2D(tString, tPosX + 238 - mUTIL->ReturnStringLength(tString) / 2, uY + 45 + (degisken * 2), 1);
      
        sprintf(tString, "Enchat Effect");
        mUTIL->DrawFont2D(tString, ssX + 227 - 36, uY + 45 + (degisken * 3), 1);
        sprintf(tString, "%s", mGAMEOPTION->mEnchantEffect ? "Enabled" : "Disabled");
        mUTIL->DrawFont2D(tString, tPosX + 238 - mUTIL->ReturnStringLength(tString) / 2, uY + 45 + (degisken * 3), 1);


        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1606], uX + int( (float)mGAMEOPTION[0].mSoundOption[0] * 94.0f / 100.0f ) + 128, uY + 275);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1606], uX + int( (float)mGAMEOPTION[0].mSoundOption[1] * 94.0f / 100.0f ) + 128, uY + 298);

        if ( mGAMEOPTION[0].mSoundOption[2] )
        {
            if ( mGAMEOPTION[0].mSoundOption[2] == 1 )
            {
                strcpy(tString, mMESSAGE->Return(192));
            }
        }
        else
        {
            strcpy(tString, mMESSAGE->Return(191));
        }
        tPosY = uY + 326;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);
        if ( mGAMEOPTION[0].mQSlotStyle == 1 )
        {
            strcpy(tString, mMESSAGE->Return(460));
        }
        else if ( mGAMEOPTION[0].mQSlotStyle == 2 )
        {
            strcpy(tString, mMESSAGE->Return(461));
        }
        tPosY = uY + 382;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);
        if ( mGAMEOPTION[0].mMetureMode )
        {
            if ( mGAMEOPTION[0].mMetureMode == 1 )
            {
                strcpy(tString, mMESSAGE->Return(194));
            }
        }
        else
        {
            strcpy(tString, mMESSAGE->Return(193));
        }
        tPosY = uY + 403;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);
        if ( mGAMEOPTION[0].mWhisperAccept )
        {
            if ( mGAMEOPTION[0].mWhisperAccept == 1 )
            {
                strcpy(tString, mMESSAGE->Return(194));
            }
        }
        else
        {
            strcpy(tString, mMESSAGE->Return(193));
        }
        tPosY = uY + 424;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);
        if ( mGAMEOPTION[0].mDuelAccept )
        {
            if ( mGAMEOPTION[0].mDuelAccept == 1 )
            {
                strcpy(tString, mMESSAGE->Return(194));
            }
        }
        else
        {
            strcpy(tString, mMESSAGE->Return(193));
        }
        tPosY = uY + 445;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);
        if ( mGAMEOPTION[0].mTradeAccept )
        {
            if ( mGAMEOPTION[0].mTradeAccept == 1 )
            {
                strcpy(tString, mMESSAGE->Return(194));
            }
        }
        else
        {
            strcpy(tString, mMESSAGE->Return(193));
        }
        tPosY = uY + 466;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);
        if ( mGAMEOPTION[0].mFriendAccept )
        {
            if ( mGAMEOPTION[0].mFriendAccept == 1 )
            {
                strcpy(tString, mMESSAGE->Return(194));
            }
        }
        else
        {
            strcpy(tString, mMESSAGE->Return(193));
        }
        tPosY = uY + 487;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);
        if ( mGAMEOPTION[0].mTSAccept )
        {
            if ( mGAMEOPTION[0].mTSAccept == 1 )
            {
                strcpy(tString, mMESSAGE->Return(194));
            }
        }
        else
        {
            strcpy(tString, mMESSAGE->Return(193));
        }
        tPosY = uY + 508;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);
        if ( mGAMEOPTION[0].mPartyAccpet )
        {
            if ( mGAMEOPTION[0].mPartyAccpet == 1 )
            {
                strcpy(tString, mMESSAGE->Return(194));
            }
        }
        else
        {
            strcpy(tString, mMESSAGE->Return(193));
        }
        tPosY = uY + 529;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);
        if ( mGAMEOPTION[0].mGuildAccept )
        {
            if ( mGAMEOPTION[0].mGuildAccept == 1 )
            {
                strcpy(tString, mMESSAGE->Return(194));
            }
        }
        else
        {
            strcpy(tString, mMESSAGE->Return(193));
        }
        tPosY = uY + 550;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);
        if ( mGAMEOPTION[0].mWarAccept )
        {
            if ( mGAMEOPTION[0].mWarAccept == 1 )
            {
                strcpy(tString, mMESSAGE->Return(194));
            }
        }
        else
        {
            strcpy(tString, mMESSAGE->Return(193));
        }
        tPosY = uY + 571;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);
        if ( bIsClick[0] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 250, uY + 6);
        if ( bIsClick[1] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[334], uX + 202, uY + 596);
        if ( bIsClick[2] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[680], uX + 148, uY + 596);
        if ( bIsClick[3] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 127, uY + 42);
        if ( bIsClick[4] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 225, uY + 42);
        if ( bIsClick[5] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 127, uY + 63);
        if ( bIsClick[6] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 225, uY + 63);
        if ( bIsClick[7] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 127, uY + 84);
        if ( bIsClick[8] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 225, uY + 84);
        if ( bIsClick[9] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 127, uY + 105);
        if ( bIsClick[10] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 225, uY + 105);
        if ( bIsClick[11] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 127, uY + 126);
        if ( bIsClick[12] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 225, uY + 126);
        if ( bIsClick[13] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 127, uY + 147);
        if ( bIsClick[14] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 225, uY + 147);
        if ( bIsClick[15] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 127, uY + 168);
        if ( bIsClick[16] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 225, uY + 168);
        if ( bIsClick[17] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 127, uY + 189);

        //
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 127, uY + 210);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 225, uY + 210);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 127, uY + 231);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 225, uY + 231);
        //

        if (bIsClick[48])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 366, uY + 41);
        if (bIsClick[49])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 464, uY + 41);

        if (bIsClick[50])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 366, uY + 41 + (degisken * 1));
        if (bIsClick[51])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 464, uY + 41 + (degisken * 1));

        if (bIsClick[52])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 366, uY + 41 + (degisken * 2));
        if (bIsClick[53])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 464, uY + 41 + (degisken * 2));

        if (bIsClick[54])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 366, uY + 41 + (degisken * 3));
        if (bIsClick[55])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 464, uY + 41 + (degisken * 3));
        

        if ( bIsClick[23] )
        {
            if ( mX < uX + 128 )
                mX = uX + 128;
            if ( mX > uX + 222 )
                mX = uX + 222;
            mGAMEOPTION[0].mSoundOption[0] = int( ( float(mX - uX - 128) * 100.0f ) / 94.0f);
        }
        if ( bIsClick[24] )
        {
            if ( mX < uX + 128 )
                mX = uX + 128;
            if ( mX > uX + 222 )
                mX = uX + 222;
            mGAMEOPTION[0].mSoundOption[1] = int( ( float(mX - uX - 128) * 100.0f ) / 94.0f);
        }
        if ( bIsClick[25] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 127, uY + 322);
        if ( bIsClick[26] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 225, uY + 322);
        if ( bIsClick[27] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 127, uY + 378);
        if ( bIsClick[28] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 225, uY + 378);
        if ( bIsClick[29] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 127, uY + 399);
        if ( bIsClick[30] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 225, uY + 399);
        if ( bIsClick[31] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 127, uY + 420);
        if ( bIsClick[32] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 225, uY + 420);
        if ( bIsClick[33] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 127, uY + 441);
        if ( bIsClick[34] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 225, uY + 441);
        if ( bIsClick[35] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 127, uY + 462);
        if ( bIsClick[36] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 225, uY + 462);
        if ( bIsClick[37] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 127, uY + 483);
        if ( bIsClick[38] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 225, uY + 483);
        if ( bIsClick[39] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 127, uY + 504);
        if ( bIsClick[40] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 225, uY + 504);
        if ( bIsClick[41] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 127, uY + 525);
        if ( bIsClick[42] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 225, uY + 525);
        if ( bIsClick[43] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 127, uY + 546);
        if ( bIsClick[44] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 225, uY + 546);
        if ( bIsClick[45] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 127, uY + 567);
        if ( bIsClick[46] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 225, uY + 567);
    }
}

BOOL OPTIONUI::DrawForRollover( int mX, int mY )
{
    return 0;
}

#pragma endregion OPTIONUI
