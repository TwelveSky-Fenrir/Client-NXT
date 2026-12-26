#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#include "function.h"

#pragma region ANIMALUI

#ifdef __GOD__
BOOL bClickUpgradeMount;
#endif
BOOL ANIMALUI::Init( void )
{
    #ifdef __GOD__
    bClickUpgradeMount = FALSE;
    #endif
    mActive = FALSE;
    bStatActive = TRUE;
    return 1;
}

void ANIMALUI::Free( void )
{
}

void ANIMALUI::InitForEnterZone( void )
{
    Init();
}

void ANIMALUI::Set( void )
{
    if (mUTIL->CheckInfiniteBattleZone())
    {
        mBASICUI->Insert1(1352);
    }
    else
    {
        mActive = TRUE;
        for ( int i = 0; i < 25; i++ )
            bIsClick[i] = 0;
        bStatActive = TRUE;
        #ifdef __GOD__
        bClickUpgradeMount = FALSE;
        #endif
    }
}

void ANIMALUI::Off( void )
{
    if ( mActive )
        mActive = 0;
}

#define UPMOUNTX 208
#define UPMOUNTY 10
BOOL ANIMALUI::LBUTTONDOWN( int mX, int mY )
{
    int i;

    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2735]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2735]);
    for ( i = 0; i < MAX_AVATAR_ANIMAL_NUM; i++ )
    {
        if ( mMYINFO->mUseAvatar.aAnimal[i] >= 1 && mX > uX + 55 * (i % 5) + 19 && mX < uX + 55 * (i % 5) + 74 && mY > uY + 55 * (i / 5) + 41 && mY < uY + 55 * (i / 5) + 96 )
        {
            if ( mMYINFO->mUseAvatar.aAnimalIndex < MAX_AVATAR_ANIMAL_NUM || mMYINFO->mUseAvatar.aAnimalIndex > MAX_AVATAR_ANIMAL_NUM2 )
            {
                GSOUND::PlayClick();
                if ( !mMYINFO->mMoveZoneState )
                    mTRANSFER->T_ANIMAL_STATE_SEND(1, i);
                return 1;
            }
            mBASICUI->Insert1(920);
            return 1;
        }
    }
    #ifdef __GOD__
    if( GIMAGE2D::CheckIn( &mGDATA->mUI_MAIN[3249], uX + UPMOUNTX, uY + UPMOUNTY, mX, mY ) )
    {
        GSOUND::Play( &mGDATA->mSOUND_05[2], 0, 100, 1 );
        bClickUpgradeMount = TRUE;
        return 1;
    }
    #endif
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2736], uX + 16, uY + 165, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
        return 1;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2739], uX + 87, uY + 165, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[1] = 1;
        return 1;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2742], uX + 158, uY + 165, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[2] = 1;
        return 1;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2789], uX + 229, uY + 165, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[3] = 1;
        return 1;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 259, uY + 10, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[4] = 1;
        return 1;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3626], uX + 16, uY + 189, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[5] = 1;
        return 1;
    }
    if ( GIMAGE2D::CheckIn( &mGDATA->mUI_MAIN[3628], uX + 158, uY + 189, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[6] = 1;
        return 1;
    }
    if ( mMYINFO->mUseAvatar.aAnimalAbsorbState )
    {
        if ( GIMAGE2D::CheckIn( &mGDATA->mUI_MAIN[3596], uX + 16, uY + 8, mX, mY ) )
        {
            GSOUND::PlayClick();
            bIsClick[24] = 1;
            return 1;
        }
    }
    else if ( GIMAGE2D::CheckIn( &mGDATA->mUI_MAIN[3593], uX + 16, uY + 8, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[24] = 1;
        return 1;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2735], uX, uY, mX, mY) )
        return 1;
    if ( !bStatActive )
        return 0;
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 54, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[7] = 1;
        return 1;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 74, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[8] = 1;
        return 1;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 94, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[9] = 1;
        return 1;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 114, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[10] = 1;
        return 1;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 134, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[11] = 1;
        return 1;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 154, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[12] = 1;
        return 1;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 174, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[13] = 1;
        return 1;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 194, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[14] = 1;
        return 1;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 54, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[16] = 1;
        return 1;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 74, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[17] = 1;
        return 1;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 94, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[18] = 1;
        return 1;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 114, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[19] = 1;
        return 1;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 134, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[20] = 1;
        return 1;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 154, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[21] = 1;
        return 1;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 174, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[22] = 1;
        return 1;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 194, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[23] = 1;
        return 1;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2735], uX + 310, uY, mX, mY) )
        return 1;
    return 0;
}

BOOL CheckInventory1225()
{
    //if ( !mINVENUI->CheckHaveInventory(8425) )
    {
        if ( !mINVENUI->CheckHaveInventory(1225) )
        {
            return FALSE;
        }
    }
    return TRUE;
}

BOOL CheckInventory1226()
{
    if ( !mINVENUI->CheckHaveInventory(8425) )
    {
        if ( !mINVENUI->CheckHaveInventory(1226) )
        {
            return FALSE;
        }
    }
    return TRUE;
}

BOOL ANIMALUI::LBUTTONUP( int mX, int mY )
{
    BOOL result;
    char tString[1000];

    BYTE a2a = 0, a3a = 0, a4 = 0, a5 = 0, a6 = 0, a7 = 0, a8 = 0, a9 = 0;
    int v68 = 0, v71 = 0, v73 = 0;
    int animalSort = mUTIL->ReturnAnimalSort(mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber);

    if ( mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 )
    {
        if ( animalSort == 30 )
            v71 = 1;
    }
    else if ( animalSort == 30 )
    {
        v71 = 1;
    }
    if ( !mActive )
        return 0;

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2735]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2735]);
    #ifdef __GOD__
    if( bClickUpgradeMount )
    {
        bClickUpgradeMount = FALSE;
        if( !GIMAGE2D::CheckIn( &mGDATA->mUI_MAIN[3249], uX + UPMOUNTX, uY + UPMOUNTY, mX, mY ) )
            return 0;
        if ( mMYINFO->mUseAvatar.aAnimalIndex >= 0 && mMYINFO->mUseAvatar.aAnimalIndex <= 9 )
        {
            mBASICUI->Insert1("[SYSTEM] You have not summoned a mount to rankup", mFONTCOLOR[0].mSystemColor[0]);
        }
        else if (  mMYINFO->mUseAvatar.aAnimalIndex >= 10 && mMYINFO->mUseAvatar.aAnimalIndex <= 19 )
        {
            switch ( mMYINFO->mUseAvatar.aAnimal[mMYINFO->mUseAvatar.aAnimalIndex % 10] )
            {
            case ANIMAL_NUM_TIGER2:
            case ANIMAL_NUM_BEAR2:
            case ANIMAL_NUM_PIG2:
            case ANIMAL_NUM_BULL2:
            case ANIMAL_NUM_CAT2:
            case ANIMAL_NUM_WOLF2:
            case ANIMAL_NUM_DEER2:
            case ANIMAL_NUM_LION2:
                if ( ReturnAnimalStat( mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex % 10] ) < 25 )
                {
                    mBASICUI->Insert1("[SYSTEM] This mount is not maximum stats covert", mFONTCOLOR[0].mSystemColor[0]);
                }
                else if ( mMYINFO->mUseAvatar.aKillOtherTribe < 500 )
                {
                    mBASICUI->Insert1(1414);
                }
                else
                {
                    mCBOXUI->Set(120, "Are you sure you want to up level the mount?", "500 CPs will be used");
                }
                break;
            default:
                mBASICUI->Insert1("[SYSTEM] This mount can not be up level", mFONTCOLOR[0].mSystemColor[0]);
                break;
            }
        }
        else
        {
            mBASICUI->Insert1("[SYSTEM] You have not selected a mount to rankup", mFONTCOLOR[0].mSystemColor[0]);
        }
        return TRUE;
    }
    #endif

    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2736], uX + 16, uY + 165, mX, mY) )
            return 1;
        if ( mMYINFO->mUseAvatar.aAnimalIndex == -1 )
        {
            mBASICUI->Insert1(921);
            result = 1;
        }
        else if ( mMYINFO->mUseAvatar.aAnimalIndex < MAX_AVATAR_ANIMAL_NUM || mMYINFO->mUseAvatar.aAnimalIndex > MAX_AVATAR_ANIMAL_NUM2 )
        {
            if ( !mMYINFO->mMoveZoneState )
                mTRANSFER->T_ANIMAL_STATE_SEND(2, 0);
            result = 1;
        }
        else
        {
            mBASICUI->Insert1(922);
            result = 1;
        }
        return result;
    }
    if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2739], uX + 87, uY + 165, mX, mY) )
            Up(1);
        return 1;
    }
    if ( bIsClick[2] )
    {
        bIsClick[2] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2742], uX + 158, uY + 165, mX, mY) )
            Down(1);
        return 1;
    }
    if ( bIsClick[3] )
    {
        bIsClick[3] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2789], uX + 229, uY + 165, mX, mY) )
            Off();
        return 1;
    }
    if ( bIsClick[4] )
    {
        bIsClick[4] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 259, uY + 10, mX, mY) )
            return 1;
        if ( v71 == 1 )
        {
            //sprintf(tString, "%s %s", mMESSAGE->Return(2535), mMESSAGE->Return(2536));
            sprintf(tString, "%s", mMESSAGE->Return(2535));
        }
        else
        {
            //sprintf(tString, "%s %s", mMESSAGE->Return(1509), mMESSAGE->Return(1525));
            sprintf(tString, "%s", mMESSAGE->Return(1509));
        }
        mCBOXUI->Set(42, tString, mMESSAGE->Return(1510));
        return 1;
    }
    if ( bIsClick[5] )
    {
        bIsClick[5] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3626], uX + 16, uY + 189, mX, mY) )
            return 1;
        if ( v71 == 1 )
            return 1;
        if ( mMYINFO->mUseAvatar.aAnimalIndex < 0 )
            return 1;
        //if ( mMYINFO->mUseAvatar.aAnimalIndex >= MAX_AVATAR_ANIMAL_NUM )
        //{
        //    mUTIL->GetAnimalExpActivity(mMYINFO->mUseAvatar.aAnimalExpActivity[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &v68, &v73);
        //    if ( v73 < 100000 )
        //        goto LABEL_49;
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( a9 + a8 + a7 + a6 + a5 + a4 + a3a + a2a >= 25 )
        //        goto LABEL_51;
        //}
        //else
        //{
        //    mUTIL->GetAnimalExpActivity(mMYINFO->mUseAvatar.aAnimalExpActivity[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &v68, &v73);
        //    if ( v73 < 100000 )
        //    {
        //        LABEL_49:
        //        mBASICUI->Insert1(2205);
        //        return 1;
        //    }
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( a9 + a8 + a7 + a6 + a5 + a4 + a3a + a2a >= 25 )
        //    {
        //        LABEL_51:
        //        mBASICUI->Insert1(2167);
        //        return 1;
        //    }
        //}
        mUTIL->GetAnimalExpActivity(mMYINFO->mUseAvatar.aAnimalExpActivity[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &v68, &v73);
        if ( v73 < 100000 )
        {
            mBASICUI->Insert1(2205);
            return 1;
        }
        mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        if ( ( a9 + a8 + a7 + a6 + a5 + a4 + a3a + a2a ) >= 25 )
        {
            mBASICUI->Insert1(2167);
            return 1;
        }
        mTRANSFER->T_ANIMAL_STATE_SEND(6, 0);
        return 1;
    }
    if ( bIsClick[6] )
    {
        bIsClick[6] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3628], uX + 158, uY + 189, mX, mY) )
            bStatActive = !bStatActive;
        return 1;
    }
    if ( bIsClick[7] )
    {
        bIsClick[7] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 54, mX, mY) )
            return 1;
        if ( !CheckInventory1225() )
        {
LABEL_151:
            mBASICUI->Insert1(2215);
            return 1;
        }
        if ( mMYINFO->mUseAvatar.aAnimalIndex < 0 )
            return 1;
        //if ( mMYINFO->mUseAvatar.aAnimalIndex >= 10 )
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a2a )
        //        goto LABEL_158;
        //}
        //else
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a2a )
        //        goto LABEL_158;
        //}
        mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        if ( !a2a )
            goto LABEL_158;
        mCBOXUI->Set(57, mMESSAGE->Return(2212), mMESSAGE->Return(2207));
        return 1;
    }
    if ( bIsClick[8] )
    {
        bIsClick[8] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 74, mX, mY) )
            return 1;
        if ( !CheckInventory1225() )
            goto LABEL_151;
        if ( mMYINFO->mUseAvatar.aAnimalIndex < 0 )
            return 1;
        //if ( mMYINFO->mUseAvatar.aAnimalIndex >= MAX_AVATAR_ANIMAL_NUM )
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a3a )
        //        goto LABEL_158;
        //}
        //else
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a3a )
        //        goto LABEL_158;
        //}
        mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        if ( !a3a )
            goto LABEL_158;
        mCBOXUI->Set(58, mMESSAGE->Return(2212), mMESSAGE->Return(2207));
        return 1;
    }
    if ( bIsClick[9] )
    {
        bIsClick[9] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 94, mX, mY) )
            return 1;
        if ( !CheckInventory1225() )
            goto LABEL_151;
        if ( mMYINFO->mUseAvatar.aAnimalIndex < 0 )
            return 1;
        //if ( mMYINFO->mUseAvatar.aAnimalIndex >= MAX_AVATAR_ANIMAL_NUM )
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a4 )
        //        goto LABEL_158;
        //}
        //else
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a4 )
        //        goto LABEL_158;
        //}
        mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        if ( !a4 )
            goto LABEL_158;
        mCBOXUI->Set(59, mMESSAGE->Return(2212), mMESSAGE->Return(2207));
        return 1;
    }
    if ( bIsClick[10] )
    {
        bIsClick[10] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 114, mX, mY) )
            return 1;
        if ( !CheckInventory1225() )
            goto LABEL_151;
        if ( mMYINFO->mUseAvatar.aAnimalIndex < 0 )
            return 1;
        //if ( mMYINFO->mUseAvatar.aAnimalIndex >= MAX_AVATAR_ANIMAL_NUM )
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a5 )
        //        goto LABEL_158;
        //}
        //else
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a5 )
        //        goto LABEL_158;
        //}
        mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        if ( !a5 )
            goto LABEL_158;
        mCBOXUI->Set(60, mMESSAGE->Return(2212), mMESSAGE->Return(2207));
        return 1;
    }
    if ( bIsClick[11] )
    {
        bIsClick[11] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 134, mX, mY) )
            return 1;
        if ( !CheckInventory1225() )
            goto LABEL_151;
        if ( mMYINFO->mUseAvatar.aAnimalIndex < 0 )
            return 1;
        //if ( mMYINFO->mUseAvatar.aAnimalIndex >= MAX_AVATAR_ANIMAL_NUM )
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a6 )
        //        goto LABEL_158;
        //}
        //else
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a6 )
        //        goto LABEL_158;
        //}
        mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        if ( !a6 )
            goto LABEL_158;
        mCBOXUI->Set(61, mMESSAGE->Return(2212), mMESSAGE->Return(2207));
        return 1;
    }
    if ( bIsClick[12] )
    {
        bIsClick[12] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 154, mX, mY) )
            return 1;
        if ( !CheckInventory1225() )
            goto LABEL_151;
        if ( mMYINFO->mUseAvatar.aAnimalIndex < 0 )
            return 1;
        //if ( mMYINFO->mUseAvatar.aAnimalIndex >= MAX_AVATAR_ANIMAL_NUM )
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a7 )
        //        goto LABEL_158;
        //}
        //else
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a7 )
        //        goto LABEL_158;
        //}
        mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        if ( !a7 )
            goto LABEL_158;
        mCBOXUI->Set(62, mMESSAGE->Return(2212), mMESSAGE->Return(2207));
        return 1;
    }
    if ( bIsClick[13] )
    {
        bIsClick[13] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 174, mX, mY) )
            return 1;
        if ( !CheckInventory1225() )
            goto LABEL_151;
        if ( mMYINFO->mUseAvatar.aAnimalIndex < 0 )
            return 1;
        //if ( mMYINFO->mUseAvatar.aAnimalIndex >= 10 )
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a8 )
        //        goto LABEL_158;
        //}
        //else
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a8 )
        //        goto LABEL_158;
        //}
        mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        if ( !a8 )
            goto LABEL_158;
        mCBOXUI->Set(63, mMESSAGE->Return(2212), mMESSAGE->Return(2207));
        return 1;
    }
    if ( bIsClick[14] )
    {
        bIsClick[14] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 194, mX, mY) )
            return 1;
        if ( !CheckInventory1225() )
            goto LABEL_151;
        if ( mMYINFO->mUseAvatar.aAnimalIndex < 0 )
            return 1;
        //if ( mMYINFO->mUseAvatar.aAnimalIndex >= 10 )
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( a9 )
        //    {
        //        LABEL_159:
        //        mCBOXUI->Set(64, mMESSAGE->Return(2212), mMESSAGE->Return(2207));
        //        return 1;
        //    }
        //}
        //else
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( a9 )
        //        goto LABEL_159;
        //}
        
        mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        if ( a9 )
        {
            mCBOXUI->Set(64, mMESSAGE->Return(2212), mMESSAGE->Return(2207));
            return 1;
        }

LABEL_158:
        mBASICUI->Insert1(2214);
        return 1;
    }
    if ( bIsClick[16] )
    {
        bIsClick[16] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 54, mX, mY) )
            return 1;
        if ( !CheckInventory1226() )
        {
        LABEL_251:
            mBASICUI->Insert1(2183);
            return 1;
        }
        if ( mMYINFO->mUseAvatar.aAnimalIndex < 0 )
            return 1;
        //if ( mMYINFO->mUseAvatar.aAnimalIndex >= 10 )
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a2a )
        //        goto LABEL_258;
        //}
        //else
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a2a )
        //        goto LABEL_258;
        //}
        mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        if ( !a2a )
            goto LABEL_258;
        mCBOXUI->Set(65, mMESSAGE->Return(2182), mMESSAGE->Return(2184));
        return 1;
    }
    if ( bIsClick[17] )
    {
        bIsClick[17] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 74, mX, mY) )
            return 1;
        if ( !CheckInventory1226() )
            goto LABEL_251;
        if ( mMYINFO->mUseAvatar.aAnimalIndex < 0 )
            return 1;
        //if ( mMYINFO->mUseAvatar.aAnimalIndex >= 10 )
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a3a )
        //        goto LABEL_258;
        //}
        //else
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a3a )
        //        goto LABEL_258;
        //}        
        mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        if ( !a3a )
            goto LABEL_258;
        mCBOXUI->Set(66, mMESSAGE->Return(2182), mMESSAGE->Return(2184));
        return 1;
    }
    if ( bIsClick[18] )
    {
        bIsClick[18] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 94, mX, mY) )
            return 1;
        if ( !CheckInventory1226() )
            goto LABEL_251;
        if ( mMYINFO->mUseAvatar.aAnimalIndex < 0 )
            return 1;
        //if ( mMYINFO->mUseAvatar.aAnimalIndex >= MAX_AVATAR_ANIMAL_NUM )
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a4 )
        //        goto LABEL_258;
        //}
        //else
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a4 )
        //        goto LABEL_258;
        //}
        mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        if ( !a4 )
            goto LABEL_258;
        mCBOXUI->Set(67, mMESSAGE->Return(2182), mMESSAGE->Return(2184));
        return 1;
    }
    if ( bIsClick[19] )
    {
        bIsClick[19] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 114, mX, mY) )
            return 1;
        if ( !CheckInventory1226() )
            goto LABEL_251;
        if ( mMYINFO->mUseAvatar.aAnimalIndex < 0 )
            return 1;
        //if ( mMYINFO->mUseAvatar.aAnimalIndex >= MAX_AVATAR_ANIMAL_NUM )
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a5 )
        //        goto LABEL_258;
        //}
        //else
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a5 )
        //        goto LABEL_258;
        //}
        mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        if ( !a5 )
            goto LABEL_258;
        mCBOXUI->Set(68, mMESSAGE->Return(2182), mMESSAGE->Return(2184));
        return 1;
    }
    if ( bIsClick[20] )
    {
        bIsClick[20] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 134, mX, mY) )
            return 1;
        if ( !CheckInventory1226() )
            goto LABEL_251;
        if ( mMYINFO->mUseAvatar.aAnimalIndex < 0 )
            return 1;
        //if ( mMYINFO->mUseAvatar.aAnimalIndex >= 10 )
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a6 )
        //        goto LABEL_258;
        //}
        //else
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a6 )
        //        goto LABEL_258;
        //}
        mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        if ( !a6 )
            goto LABEL_258;
        mCBOXUI->Set(69, mMESSAGE->Return(2182), mMESSAGE->Return(2184));
        return 1;
    }
    if ( bIsClick[21] )
    {
        bIsClick[21] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 154, mX, mY) )
            return 1;
        if ( !CheckInventory1226() )
            goto LABEL_251;
        if ( mMYINFO->mUseAvatar.aAnimalIndex < 0 )
            return 1;
        //if ( mMYINFO->mUseAvatar.aAnimalIndex >= 10 )
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a7 )
        //        goto LABEL_258;
        //}
        //else
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a7 )
        //        goto LABEL_258;
        //}
        mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        if ( !a7 )
            goto LABEL_258;
        mCBOXUI->Set(70, mMESSAGE->Return(2182), mMESSAGE->Return(2184));
        return 1;
    }
    if ( bIsClick[22] )
    {
        bIsClick[22] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 174, mX, mY) )
            return 1;
        if ( !CheckInventory1226() )
            goto LABEL_251;
        if ( mMYINFO->mUseAvatar.aAnimalIndex < 0 )
            return 1;
        //if ( mMYINFO->mUseAvatar.aAnimalIndex >= 10 )
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a8 )
        //        goto LABEL_258;
        //}
        //else
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( !a8 )
        //        goto LABEL_258;
        //}
        mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        if ( !a8 )
            goto LABEL_258;
        mCBOXUI->Set(71, mMESSAGE->Return(2182), mMESSAGE->Return(2184));
        return 1;
    }
    if ( bIsClick[23] )
    {
        bIsClick[23] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 194, mX, mY) )
            return 1;
        if ( !CheckInventory1226() )
            goto LABEL_251;
        if ( mMYINFO->mUseAvatar.aAnimalIndex < 0 )
            return 1;
        //if ( mMYINFO->mUseAvatar.aAnimalIndex >= MAX_AVATAR_ANIMAL_NUM )
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( a9 )
        //    {
        //        LABEL_259:
        //        mCBOXUI->Set(72, mMESSAGE->Return(2182), mMESSAGE->Return(2184));
        //        return 1;
        //    }
        //}
        //else
        //{
        //    mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        //    if ( a9 )
        //        goto LABEL_259;
        //}
        mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[mMYINFO->mUseAvatar.aAnimalIndex%MAX_AVATAR_ANIMAL_NUM], &a2a, &a3a, &a4, &a5, &a6, &a7, &a8, &a9);
        if ( a9 )
        {
            mCBOXUI->Set(72, mMESSAGE->Return(2182), mMESSAGE->Return(2184));
            return 1;
        }
LABEL_258:
        mBASICUI->Insert1(2180);
        return 1;
    }
    if ( !mMYINFO->mUseAvatar.aAnimalAbsorbState )
    {
        if ( bIsClick[24] )
        {
            bIsClick[24] = 0;
            if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3594], uX + 16, uY + 8, mX, mY) )
                return 1;
            if ( mMYINFO->mUseAvatar.aAnimalAbsorbTime > 0 )
            {
                if ( mMYINFO->mUseAvatar.aAnimalIndex >= 10 && mMYINFO->mUseAvatar.aAnimalIndex <= 19 )
                {
                   mTRANSFER->T_ANIMAL_ABSORB_SEND(1);
                    result = 1;
                }
                else
                {
                    mBASICUI->Insert1(926);
                    result = 1;
                }
            }
            else
            {
                mBASICUI->Insert1(2154);
                result = 1;
            }
            return result;
        }
        return 0;
    }
    if ( !bIsClick[24] )
        return 0;
    bIsClick[24] = 0;
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3597], uX + 16, uY + 8, mX, mY) )
       mTRANSFER->T_ANIMAL_ABSORB_SEND(2);
    return 1;
}

BOOL ANIMALUI::RBUTTONDOWN( int mX, int mY )
{
    return 0;
}

BOOL ANIMALUI::RBUTTONUP( int mX, int mY )
{
    return 0;
}

BOOL ANIMALUI::KEYBOARD( void )
{
    return 0;
}

void ANIMALUI::Draw( int mX, int mY )
{
    BYTE a2 = 0, a3 = 0, a4 = 0, a5 = 0, a6 = 0, a7 = 0, a8 = 0, a9 = 0;
    ITEM_INFO *v31;
    int v33;
    int i;
    int v40;
    char tString[1000] = {0};
    int sX, sY;
    int tColorNumber[2] = {0};
    int v48;

    if ( mActive )
    {
        tColorNumber[0] = 3;
        tColorNumber[1] = 25;
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2735]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2735]);
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2735], uX, uY, mX, mY) )
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2735], uX, uY);
        for ( i = 0; i < MAX_AVATAR_ANIMAL_NUM; i++ )
        {
            if ( mMYINFO->mUseAvatar.aAnimal[i] >= 1 )
            {
                sX = uX + 55 * (i % 5) + 19;
                sY = uY + 55 * (i / 5) + 41;
                v31 = mITEM->Search(mMYINFO->mUseAvatar.aAnimal[i]);
                if ( v31 )
                {
                    Img2::Display(v31->iDataNumber2D - 1, sX, sY);
                    if ( mMYINFO->mUseAvatar.aAnimalIndex == i || mMYINFO->mUseAvatar.aAnimalIndex == i + 10 )
                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2792], sX, sY);
                    if ( mUTIL->ReturnAnimalSort( mMYINFO->mUseAvatar.aAnimal[i] ) == 3 )
                    {
                        sprintf( tString, "Lv.%d", ReturnAnimalStat( mMYINFO->mUseAvatar.aAnimalPower[i] ) );
                        mUTIL->DrawFont2D( tString, sX + 5, sY + 35, tColorNumber[0] );
                    }
                }
            }
        }
        #ifdef __GOD__
        if( bClickUpgradeMount )
        {
            GIMAGE2D::Display( &mGDATA->mUI_MAIN[3250], uX + UPMOUNTX, uY + UPMOUNTY );
        }
        else if( GIMAGE2D::CheckIn( &mGDATA->mUI_MAIN[3249], uX + UPMOUNTX, uY + UPMOUNTY, mX, mY ) )
        {
            GIMAGE2D::Display( &mGDATA->mUI_MAIN[3249], uX + UPMOUNTX, uY + UPMOUNTY );
        }
        else
        {
            GIMAGE2D::Display( &mGDATA->mUI_MAIN[3248], uX + UPMOUNTX, uY + UPMOUNTY );
        }
        #endif
        if ( bIsClick[0] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2737], uX + 16, uY + 165);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2736], uX + 16, uY + 165, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2736], uX + 16, uY + 165);
        }
        if ( bIsClick[1] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2740], uX + 87, uY + 165);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2739], uX + 87, uY + 165, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2739], uX + 87, uY + 165);
        }
        if ( bIsClick[2] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2743], uX + 158, uY + 165);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2742], uX + 158, uY + 165, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2742], uX + 158, uY + 165);
        }
        if ( bIsClick[3] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2790], uX + 229, uY + 165);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2789], uX + 229, uY + 165, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2789], uX + 229, uY + 165);
        }
        if ( bIsClick[4] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2741], uX + 259, uY + 10);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 259, uY + 10, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2738], uX + 259, uY + 10);
        }
        if ( bIsClick[5] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3627], uX + 16, uY + 189);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3626], uX + 16, uY + 189, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3626], uX + 16, uY + 189);
        }
        if ( bIsClick[6] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3629], uX + 158, uY + 189);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3628], uX + 158, uY + 189, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3628], uX + 158, uY + 189);
        }
        if ( bStatActive )
        {
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3630], uX + 310, uY, mX, mY) )
                mPOINTER->Set(0);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3630], uX + 310, uY);
            if ( bIsClick[7] )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2741], uX + 444, uY + 54);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 54, mX, mY) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 54);
            }
            if ( bIsClick[8] )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2741], uX + 444, uY + 74);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 74, mX, mY) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 74);
            }
            if ( bIsClick[9] )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2741], uX + 444, uY + 94);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 94, mX, mY) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 94);
            }
            if ( bIsClick[10] )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2741], uX + 444, uY + 114);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 114, mX, mY) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 114);
            }
            if ( bIsClick[11] )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2741], uX + 444, uY + 134);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 134, mX, mY) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 134);
            }
            if ( bIsClick[12] )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2741], uX + 444, uY + 154);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 154, mX, mY) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 154);
            }
            if ( bIsClick[13] )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2741], uX + 444, uY + 174);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 174, mX, mY) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 174);
            }
            if ( bIsClick[14] )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2741], uX + 444, uY + 194);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 194, mX, mY) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2738], uX + 444, uY + 194);
            }
            if ( bIsClick[16] )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3633], uX + 482, uY + 54);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 54, mX, mY) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 54);
            }
            if ( bIsClick[17] )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3633], uX + 482, uY + 74);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 74, mX, mY) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 74);
            }
            if ( bIsClick[18] )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3633], uX + 482, uY + 94);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 94, mX, mY) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 94);
            }
            if ( bIsClick[19] )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3633], uX + 482, uY + 114);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 114, mX, mY) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 114);
            }
            if ( bIsClick[20] )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3633], uX + 482, uY + 134);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 134, mX, mY) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 134);
            }
            if ( bIsClick[21] )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3633], uX + 482, uY + 154);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 154, mX, mY) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 154);
            }
            if ( bIsClick[22] )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3633], uX + 482, uY + 174);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 174, mX, mY) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 174);
            }
            if ( bIsClick[23] )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3633], uX + 482, uY + 194);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 194, mX, mY) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3632], uX + 482, uY + 194);
            }
            int aIdx = mMYINFO->mUseAvatar.aAnimalIndex;
            if (aIdx >= 0 && aIdx <= MAX_AVATAR_ANIMAL_NUM2 )
            {
                aIdx %= MAX_AVATAR_ANIMAL_NUM;
                mUTIL->GetAnimalPower(mMYINFO->mUseAvatar.aAnimalPower[aIdx], &a2, &a3, &a4, &a5, &a6, &a7, &a8, &a9);

                v40 = uX + 428;
                v48 = uY + 57;
                v33 = a2 / 9;
                sprintf(tString, "%d", 50 * a2);
                mUTIL->DrawFont2D(tString, v40 - mUTIL->ReturnStringLength(tString), v48, tColorNumber[v33]);
                v48 += 20;
                v33 = a3 / 9;
                sprintf(tString, "%d", 100 * a3);
                mUTIL->DrawFont2D(tString, v40 - mUTIL->ReturnStringLength(tString), v48, tColorNumber[v33]);
                v48 += 20;
                v33 = a4 / 9;
                sprintf(tString, "%d", 100 * a4);
                mUTIL->DrawFont2D(tString, v40 - mUTIL->ReturnStringLength(tString), v48, tColorNumber[v33]);
                v48 += 20;
                v33 = a5 / 9;
                sprintf(tString, "%d", 200 * a5);
                mUTIL->DrawFont2D(tString, v40 - mUTIL->ReturnStringLength(tString), v48, tColorNumber[v33]);
                v48 += 20;
                v33 = a6 / 9;
                sprintf(tString, "%d", 100 * a6);
                mUTIL->DrawFont2D(tString, v40 - mUTIL->ReturnStringLength(tString), v48, tColorNumber[v33]);
                v48 += 20;
                v33 = a7 / 9;
                sprintf(tString, "%d", 100 * a7);
                mUTIL->DrawFont2D(tString, v40 - mUTIL->ReturnStringLength(tString), v48, tColorNumber[v33]);
                v48 += 20;
                v33 = a8 / 9;
                sprintf(tString, "%d", 50 * a8);
                mUTIL->DrawFont2D(tString, v40 - mUTIL->ReturnStringLength(tString), v48, tColorNumber[v33]);
                v48 += 20;
                v33 = a9 / 9;
                sprintf(tString, "%d", 50 * a9);
                mUTIL->DrawFont2D(tString, v40 - mUTIL->ReturnStringLength(tString), v48, tColorNumber[v33]);
                v48 += 20;
            }
        }
        if ( mMYINFO->mUseAvatar.aAnimalAbsorbState )
        {
            if ( bIsClick[24] )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3597], uX + 16, uY + 8);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3596], uX + 16, uY + 8, mX, mY) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3596], uX + 16, uY + 8);
            }
            else
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3595], uX + 16, uY + 8);
            }
        }
        else if ( bIsClick[24] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3594], uX + 16, uY + 8);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3593], uX + 16, uY + 8, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3593], uX + 16, uY + 8);
        }
    }
}

BOOL ANIMALUI::DrawForRollover( int mX, int mY )
{
    int i;

    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2735]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2735]);
    for ( i = 0; i < MAX_AVATAR_ANIMAL_NUM; i++ )
    {
        if ( mMYINFO->mUseAvatar.aAnimal[i] >= 1 && mX > uX + 55 * (i % 5) + 19 && mX < uX + 55 * (i % 5) + 74 && mY > uY + 55 * (i / 5) + 41 && mY < uY + 55 * (i / 5) + 96 )
        {
            mINVENUI->IsFindItem(mX, mY, mMYINFO->mUseAvatar.aAnimal[i], 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            return 1;
        }
    }
    return 0;
}

void ANIMALUI::Up(int a1)
{
    if ( mUTIL->CheckInfiniteBattleZone() )
    {
        mBASICUI->Insert1(1352);
    }
    else if ( mMYINFO->mUseAvatar.aAnimalIndex == -1 )
    {
        if (a1)
        {
            mBASICUI->Insert1(921);
        }
    }
    else if ( mMYINFO->mUseAvatar.aAnimalIndex >= 0 && mMYINFO->mUseAvatar.aAnimalIndex <= 9 )
    {
        if (mMYINFO->mUseAvatar.aAnimalTime >= 1)
        {
            if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 1)
            {
                if ( !mMYINFO->mMoveZoneState )
                    mTRANSFER->T_ANIMAL_STATE_SEND(3, 0);
            }
            else if (a1)
            {
                mBASICUI->Insert1(925);
            }
        }
        else if (a1)
        {
            mBASICUI->Insert1(924);
        }
    }
    else if (a1)
    {
        mBASICUI->Insert1(923);
    }
}

void ANIMALUI::Down(int a1)
{
    if (mUTIL->CheckInfiniteBattleZone())
    {
        mBASICUI->Insert1(1352);
    }
    else if (mMYINFO->mUseAvatar.aAnimalIndex == -1)
    {
        if (a1)
        {
            mBASICUI->Insert1(921);
        }
    }
    else if (mMYINFO->mUseAvatar.aAnimalIndex >= MAX_AVATAR_ANIMAL_NUM && mMYINFO->mUseAvatar.aAnimalIndex <= MAX_AVATAR_ANIMAL_NUM2 )
    {
        if ( !mMYINFO->mMoveZoneState )
            mTRANSFER->T_ANIMAL_STATE_SEND(4, 0);
    }
    else if (a1)
    {
        mBASICUI->Insert1(926);
    }
}

void ANIMALUI::Delete( int a1 )
{
    if ( mUTIL->CheckInfiniteBattleZone() )
    {
        mBASICUI->Insert1(1352);
    }
    else if ( mMYINFO->mUseAvatar.aAnimalIndex == -1 )
    {
        if ( a1 )
        {
            mBASICUI->Insert1(1512);
        }
    }
    else if ( mMYINFO->mUseAvatar.aAnimalIndex >= 0 && mMYINFO->mUseAvatar.aAnimalIndex <= 9 )
    {
        if ( mMYINFO->mUseAvatar.aAnimal[mMYINFO->mUseAvatar.aAnimalIndex] == ANIMAL_NUM_CRISTMAS )
        {
            goto ASK_DELETE;
        }
        //if ( mMYINFO->mUseAvatar.aMoney >= 100000000 )
        {
            ASK_DELETE:
            if ( !mMYINFO->mMoveZoneState )
                mTRANSFER->T_ANIMAL_STATE_SEND( 5, mMYINFO->mUseAvatar.aAnimal[mMYINFO->mUseAvatar.aAnimalIndex] );
        }/*
        else if ( a1 )
        {
            mBASICUI->Insert1(214);
        }*/
    }
    else if ( a1 )
    {
        mBASICUI->Insert1(1513);
    }
}

#pragma endregion ANIMALUI
