#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region COSTUMEUI
BOOL bShowHide;
BOOL COSTUMEUI::Init( void )
{
    mActive = FALSE;
    return TRUE;
}

void COSTUMEUI::Free( void )
{
}

void COSTUMEUI::InitForEnterZone( void )
{
    bShowHide = FALSE;
    Init();
}

void COSTUMEUI::Set( void )
{
    int i;

    if ( mUTIL->CheckInfiniteBattleZone() )
    {
        mBASICUI->Insert1(1352);
    }
    else
    {
        mActive = 1;
        for ( i = 0; i < ARRAYSIZE(bIsClick); i++ )
            bIsClick[i] = FALSE;
    }
}

void COSTUMEUI::Off( void )
{
    if ( mActive )
        mActive = FALSE;
}

BOOL COSTUMEUI::LBUTTONDOWN( int mX, int mY )
{
    int i;

    if ( !mActive )
        return 0;

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3209]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3209]);
    for ( i = 0; i < MAX_AVATAR_COSTUME_NUM; i++ )
    {
        if ( mMYINFO->mUseAvatar.aCostume[i] >= 1 && mX > uX + 55 * (i % 5) + 19 && mX < uX + 55 * (i % 5) + 74 && mY > uY + 55 * (i / 5) + 41 && mY < uY + 55 * (i / 5) + 96 )
            break;
    }

    if ( i == MAX_AVATAR_COSTUME_NUM )
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3210], uX + 16, uY + 165, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[0] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3212], uX + 87, uY + 165, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[1] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3214], uX + 158, uY + 165, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[2] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3216], uX + 229, uY + 165, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[3] = 1;
            return 1;
        }
        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aCostumeState)
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4155], uX + 16, uY + 7, mX, mY))
            {
                GSOUND::PlayClick();
                bShowHide = 1;
                return 1;
            }
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4153], uX + 16, uY + 7, mX, mY))
        {
            GSOUND::PlayClick();
            bShowHide = 1;
            return 1;
        }
        return GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3209], uX, uY, mX, mY);
    }

    if ( mMYINFO->mUseAvatar.aCostumeIndex < MAX_AVATAR_COSTUME_NUM || mMYINFO->mUseAvatar.aCostumeIndex > MAX_AVATAR_COSTUME_NUM2 )
    {
        GSOUND::PlayClick();
        if ( !mMYINFO->mMoveZoneState )
        {
            if ( mMYINFO->mUseAvatar.aCostumeIndex == i )
                mTRANSFER->T_COSTUME_STATE_SEND(2, i);
            else
                mTRANSFER->T_COSTUME_STATE_SEND(1, i);
        }
    }
    else
    {
        mBASICUI->Insert1(1523);
    }
    return 1;
}

BOOL COSTUMEUI::LBUTTONUP( int mX, int mY )
{
    BOOL result = 1;

    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3209]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3209]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3210], uX + 16, uY + 165, mX, mY) )
        {
            if ( mMYINFO->mUseAvatar.aCostumeIndex == -1 )
            {
                mBASICUI->Insert1(1518);
            }
            else if ( mMYINFO->mUseAvatar.aCostumeIndex < MAX_AVATAR_COSTUME_NUM || mMYINFO->mUseAvatar.aCostumeIndex > MAX_AVATAR_COSTUME_NUM2 )
            {
                if ( !mMYINFO->mMoveZoneState )
                {
                    #ifndef USE_ENCHANT_COSTUME
                    if ( mMYINFO->mUseAvatar.aCostumeDate[mMYINFO->mUseAvatar.aCostumeIndex] )
                    {
                        mBASICUI->Insert1(1866);
                    }
                    else
                    #endif
                    {
                        mTRANSFER->T_COSTUME_STATE_SEND(5, mMYINFO->mUseAvatar.aCostumeIndex);
                    }
                }
            }
            else
            {
                mBASICUI->Insert1(1523);
            }
        }
    }
    else if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3212], uX + 87, uY + 165, mX, mY) )
            Up(1);
    }
    else if ( bIsClick[2] )
    {
        bIsClick[2] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3214], uX + 158, uY + 165, mX, mY) )
            Down(1);
    }
    else if ( bIsClick[3] )
    {
        bIsClick[3] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3216], uX + 229, uY + 165, mX, mY) )
            Off();
    }
    else if ( bShowHide )
    {
        bShowHide = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4154], uX + 16, uY + 7, mX, mY) )
        {
            if ( mPLAY->mAVATAR_OBJECT[0].mDATA.aCostumeState )
            {
                mTRANSFER->T_COSTUME_STATE2_SEND(0);
            }
            else
            {
                mPLAY->mAVATAR_OBJECT[0].mDATA.aCostumeState = 1;
                mTRANSFER->T_COSTUME_STATE2_SEND(1);
            }
            mMYINFO->mCheckSendItemPacket = 1;
            mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        }
    }
    else
    {
        result = 0;
    }
    return result;
}

BOOL COSTUMEUI::RBUTTONDOWN( int mX, int mY )
{
    return 0;
}

BOOL COSTUMEUI::RBUTTONUP( int mX, int mY )
{
    return 0;
}

BOOL COSTUMEUI::KEYBOARD( void )
{
    return 0;
}

void COSTUMEUI::Draw( int mX, int mY )
{
    ITEM_INFO *v6;
    int i;
    int sX, sY;

    if ( mActive )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3209]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3209]);
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3209], uX, uY, mX, mY) )
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3209], uX, uY);
        for ( i = 0; i < MAX_AVATAR_COSTUME_NUM; i++ )
        {
            if ( mMYINFO->mUseAvatar.aCostume[i] >= 1 )
            {
                sX = uX + 55 * (i % 5) + 19;
                sY = uY + 55 * (i / 5) + 41;
                v6 = mITEM->Search(mMYINFO->mUseAvatar.aCostume[i]);
                if ( v6 )
                {
                    Img2::Display(v6->iDataNumber2D - 1, sX, sY);
                    if ( mMYINFO->mUseAvatar.aCostumeIndex == i || mMYINFO->mUseAvatar.aCostumeIndex == i + MAX_AVATAR_COSTUME_NUM )
                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2792], sX, sY);
                }
            }
        }
        if ( bIsClick[0] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3211], uX + 16, uY + 165);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3210], uX + 16, uY + 165, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3210], uX + 16, uY + 165);
        }
        if ( bIsClick[1] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3213], uX + 87, uY + 165);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3212], uX + 87, uY + 165, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3212], uX + 87, uY + 165);
        }
        if ( bIsClick[2] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3215], uX + 158, uY + 165);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3214], uX + 158, uY + 165, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3214], uX + 158, uY + 165);
        }
        if ( bIsClick[3] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3217], uX + 229, uY + 165);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3216], uX + 229, uY + 165, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3216], uX + 229, uY + 165);
        }
        if ( mPLAY->mAVATAR_OBJECT[0].mDATA.aCostumeState )
        {
            if ( !bShowHide )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[4155], uX + 16, uY + 7);
                return;
            }
        }
        else if ( !bShowHide )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[4153], uX + 16, uY + 7);
            return;
        }
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[4154], uX + 16, uY + 7);
    }
}

BOOL COSTUMEUI::DrawForRollover( int mX, int mY )
{
    int i, tValue = 0;

    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3209]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3209]);
    for ( i = 0; i < MAX_AVATAR_COSTUME_NUM; i++ )
    {
        if ( mMYINFO->mUseAvatar.aCostume[i] >= 1 && mX > uX + 55 * (i % 5) + 19 && mX < uX + 55 * (i % 5) + 74 && mY > uY + 55 * (i / 5) + 41 && mY < uY + 55 * (i / 5) + 96 )
        {
            #ifdef USE_ENCHANT_COSTUME
            tValue = mMYINFO->mUseAvatar.aCostumeDate[i];
            #endif
            mINVENUI->IsFindItem(mX, mY, mMYINFO->mUseAvatar.aCostume[i], 0, tValue, 0, 0, 0, 0, 0, mMYINFO->mUseAvatar.aCostumeExpireDate[i], 0, 0, 0, 0);
            return 1;
        }
    }
    return 0;
}

void COSTUMEUI::Up(int a1)
{
    if ( mUTIL->CheckInfiniteBattleZone() )
    {
        mBASICUI->Insert1(1352);
    }
    else if ( mMYINFO->mUseAvatar.aCostumeIndex == -1 )
    {
        if ( a1 )
        {
            mBASICUI->Insert1(1518);
        }
    }
    else if ( mMYINFO->mUseAvatar.aCostumeIndex >= 0 && mMYINFO->mUseAvatar.aCostumeIndex <= (MAX_AVATAR_COSTUME_NUM-1) )
    {
        if ( mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 1 )
        {
            if ( !mMYINFO->mMoveZoneState )
                mTRANSFER->T_COSTUME_STATE_SEND(3, 0);
        }
        else if ( a1 )
        {
            mBASICUI->Insert1(925);
        }
    }
    else if ( a1 )
    {
        mBASICUI->Insert1(1520);
    }
}

void COSTUMEUI::Down(int a1)
{
    if ( mUTIL->CheckInfiniteBattleZone() )
    {
        mBASICUI->Insert1(1352);
    }
    else if ( mMYINFO->mUseAvatar.aCostumeIndex == -1 )
    {
        if ( a1 )
        {
            mBASICUI->Insert1(1518);
        }
    }
    else if ( mMYINFO->mUseAvatar.aCostumeIndex >= MAX_AVATAR_COSTUME_NUM && mMYINFO->mUseAvatar.aCostumeIndex <= MAX_AVATAR_COSTUME_NUM2 )
    {
        if ( !mMYINFO->mMoveZoneState )
            mTRANSFER->T_COSTUME_STATE_SEND(4, 0);
    }
    else if ( a1 )
    {
        mBASICUI->Insert1(1526);
    }
}

#pragma endregion COSTUMEUI
