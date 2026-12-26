#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region AUTOUI

BOOL AUTOUI::Init( void )
{
	mActive = FALSE;
	return TRUE;
}

void AUTOUI::Free( void )
{
}

void AUTOUI::InitForEnterZone( void )
{
    Init();
}

void AUTOUI::Set( void )
{
	mActive = TRUE;
	for ( int i = 0; i < 5; i++ )
		bIsClick[i] = 0;
}

void AUTOUI::Off( void )
{
    if ( mActive )
		mActive = FALSE;
}

BOOL AUTOUI::LBUTTONDOWN( int mX, int mY )
{
    BOOL result;

    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2709]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2709]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[474], uX + 64, uY + 71, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[475], uX + 273, uY + 71, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[1] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[474], uX + 64, uY + 98, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[2] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[475], uX + 273, uY + 98, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[3] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2600], uX + 259, uY + 134, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[4] = 1;
        result = 1;
    }
    else
    {
        result = GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2709], uX, uY, mX, mY);
    }
    return result;
}

BOOL AUTOUI::LBUTTONUP( int mX, int mY )
{
    BOOL result;

    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2709]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2709]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[474], uX + 64, uY + 71, mX, mY) )
        {
            if ( mMYINFO->mMoveZoneState )
            {
                result = 1;
            }
            else
            {
                if ( mMYINFO->mUseAvatar.aAutoLifeRatio >= 1 )
                   mTRANSFER->T_CHANGE_AUTO_INFO(--mMYINFO->mUseAvatar.aAutoLifeRatio, mMYINFO->mUseAvatar.aAutoManaRatio);
                result = 1;
            }
        }
        else
        {
            result = 1;
        }
    }
    else if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[475], uX + 273, uY + 71, mX, mY) )
        {
            if ( mMYINFO->mMoveZoneState )
            {
                result = 1;
            }
            else
            {
                if ( mMYINFO->mUseAvatar.aAutoLifeRatio <= 4 )
                   mTRANSFER->T_CHANGE_AUTO_INFO(++mMYINFO->mUseAvatar.aAutoLifeRatio, mMYINFO->mUseAvatar.aAutoManaRatio);
                result = 1;
            }
        }
        else
        {
            result = 1;
        }
    }
    else if ( bIsClick[2] )
    {
        bIsClick[2] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[474], uX + 64, uY + 98, mX, mY) )
        {
            if ( mMYINFO->mMoveZoneState )
            {
                result = 1;
            }
            else
            {
                if ( mMYINFO->mUseAvatar.aAutoManaRatio >= 1 )
                   mTRANSFER->T_CHANGE_AUTO_INFO(mMYINFO->mUseAvatar.aAutoLifeRatio, --mMYINFO->mUseAvatar.aAutoManaRatio);
                result = 1;
            }
        }
        else
        {
            result = 1;
        }
    }
    else if ( bIsClick[3] )
    {
        bIsClick[3] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[475], uX + 273, uY + 98, mX, mY) )
        {
            if ( mMYINFO->mMoveZoneState )
            {
                result = 1;
            }
            else
            {
                if ( mMYINFO->mUseAvatar.aAutoManaRatio <= 4 )
                   mTRANSFER->T_CHANGE_AUTO_INFO(mMYINFO->mUseAvatar.aAutoLifeRatio, ++mMYINFO->mUseAvatar.aAutoManaRatio);
                result = 1;
            }
        }
        else
        {
            result = 1;
        }
    }
    else if ( bIsClick[4] )
    {
        bIsClick[4] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2600], uX + 259, uY + 134, mX, mY) )
            Off();
        result = 1;
    }
    else
    {
        result = 0;
    }
    return result;
}

BOOL AUTOUI::RBUTTONDOWN( int mX, int mY )
{
    return 0;
}

BOOL AUTOUI::RBUTTONUP( int mX, int mY )
{
    return 0;
}

BOOL AUTOUI::KEYBOARD( void )
{
    return 0;
}

void AUTOUI::Draw( int mX, int mY )
{
    if ( !mActive )
        return;

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2709]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2709]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2709], uX, uY, mX, mY) )
        mPOINTER->Set(0);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2709], uX, uY);
    switch ( mMYINFO->mUseAvatar.aAutoLifeRatio )
    {
        case 0:
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2713], uX + 88, uY + 75);
            break;
        case 1:
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2714], uX + 88, uY + 75);
            break;
        case 2:
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2715], uX + 88, uY + 75);
            break;
        case 3:
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2716], uX + 88, uY + 75);
            break;
        case 4:
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2717], uX + 88, uY + 75);
            break;
        case 5:
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2718], uX + 88, uY + 75);
            break;
    }
    switch ( mMYINFO->mUseAvatar.aAutoManaRatio )
    {
        case 0:
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2713], uX + 88, uY + 102);
            break;
        case 1:
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2719], uX + 88, uY + 102);
            break;
        case 2:
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2720], uX + 88, uY + 102);
            break;
        case 3:
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2721], uX + 88, uY + 102);
            break;
        case 4:
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2722], uX + 88, uY + 102);
            break;
        case 5:
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2723], uX + 88, uY + 102);
            break;
    }
    if ( bIsClick[0] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[474], uX + 64, uY + 71);
    if ( bIsClick[1] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[475], uX + 273, uY + 71);
    if ( bIsClick[2] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[474], uX + 64, uY + 98);
    if ( bIsClick[3] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[475], uX + 273, uY + 98);
    if ( bIsClick[4] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2601], uX + 259, uY + 134);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2600], uX + 259, uY + 134, mX, mY) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2600], uX + 259, uY + 134);
    }
}

BOOL AUTOUI::DrawForRollover( int mX, int mY )
{
    return 0;
}

void AUTOUI::ProcessForAuto()
{
    /*float v0;
    float v1;
    ITEM_INFO* v2;
    ITEM_INFO* v3;
    ITEM_INFO* v4;
    ITEM_INFO* v5;
    int i;
    int j;

    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue < 1
        || mMYINFO->mMoveZoneState
        || !mMYINFO->mEatDrugStateForAuto
        || mMYINFO->mCheckSendItemPacket
        || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 11
        || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 12
        || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 38)
    {
        return;
    }

    if (mMYINFO->mUseAvatar.aAutoLifeRatio >= 1 || mMYINFO->mUseAvatar.aAutoLifeRatio <= 5)
    {
        if (mMYINFO->mUseAvatar.aAutoLifeRatio == 5)
        {
            if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue < (int)((float)mFACTOR->GetMaxLife() * 0.99f))
            {
                for (i = 0; i < 3; ++i)
                {
                    for (j = 0; j < 14; ++j)
                    {
                        if (mMYINFO->mUseAvatar.aHotKey[i][j][2] == 3)
                        {
                            v2 = mITEM->Search(mMYINFO->mUseAvatar.aHotKey[i][j][0]);
                            if (v2)
                            {
                                if (v2->iPotionType[0] == 1 || v2->iPotionType[0] == 2 || v2->iPotionType[0] == 5)
                                {
                                    mTRANSFER->T_USE_HOTKEY_ITEM_SEND(i, j);
                                    mMYINFO->mCheckSendItemPacket = 1;
                                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                                    return;
                                }
                            }
                        }
                    }
                }
            }
        }
        else
        {
            if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue < mMYINFO->mUseAvatar.aAutoLifeRatio * mFACTOR->GetMaxLife() / 5)
            {
                for (i = 0; i < 3; ++i)
                {
                    for (j = 0; j < 14; ++j)
                    {
                        if (mMYINFO->mUseAvatar.aHotKey[i][j][2] == 3)
                        {
                            v2 = mITEM->Search(mMYINFO->mUseAvatar.aHotKey[i][j][0]);
                            if (v2)
                            {
                                if (v2->iPotionType[0] == 1 || v2->iPotionType[0] == 2 || v2->iPotionType[0] == 5)
                                {
                                    mTRANSFER->T_USE_HOTKEY_ITEM_SEND(i, j);
                                    mMYINFO->mCheckSendItemPacket = 1;
                                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                                    return;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (mMYINFO->mUseAvatar.aAutoManaRatio >= 1 && mMYINFO->mUseAvatar.aAutoManaRatio <= 5)
    {
        if (mMYINFO->mUseAvatar.aAutoManaRatio == 5)
        {
            if (mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue < (int)((float)mFACTOR->GetMaxMana() * 0.99f))
            {
                for (i = 0; i < 3; ++i)
                {
                    for (j = 0; j < 14; ++j)
                    {
                        if (mMYINFO->mUseAvatar.aHotKey[i][j][2] == 3)
                        {
                            v5 = mITEM->Search(mMYINFO->mUseAvatar.aHotKey[i][j][0]);
                            if (v5)
                            {
                                if (v5->iPotionType[0] == 3 || v5->iPotionType[0] == 4 || v5->iPotionType[0] == 5)
                                {
                                    mTRANSFER->T_USE_HOTKEY_ITEM_SEND(i, j);
                                    mMYINFO->mCheckSendItemPacket = 1;
                                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                                    return;
                                }
                            }
                        }
                    }
                }
            }
        }
        else
        {
            if (mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue < mMYINFO->mUseAvatar.aAutoManaRatio * mFACTOR->GetMaxMana() / 5)
            {
                for (i = 0; i < 3; ++i)
                {
                    for (j = 0; j < 14; ++j)
                    {
                        if (mMYINFO->mUseAvatar.aHotKey[i][j][2] == 3)
                        {
                            v5 = mITEM->Search(mMYINFO->mUseAvatar.aHotKey[i][j][0]);
                            if (v5)
                            {
                                if (v5->iPotionType[0] == 3 || v5->iPotionType[0] == 4 || v5->iPotionType[0] == 5)
                                {
                                    mTRANSFER->T_USE_HOTKEY_ITEM_SEND(i, j);
                                    mMYINFO->mCheckSendItemPacket = 1;
                                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                                    return;
                                }
                            }
                        }
                    }
                }
            }
        }
    }*/
    ITEM_INFO *v2;
    int index01;
    int index02;
    BOOL tFoundHK = FALSE;

    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue < 1 || mMYINFO->mMoveZoneState || !mMYINFO->mEatDrugStateForAuto || mMYINFO->mCheckSendItemPacket || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 11 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 12 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 38)
    {
        return;
    }

    if (mMYINFO->mUseAvatar.aAutoLifeRatio >= 1 && mMYINFO->mUseAvatar.aAutoLifeRatio <= 5)
    {
        if (mMYINFO->mUseAvatar.aAutoLifeRatio != 5)
        {
            if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue < mMYINFO->mUseAvatar.aAutoLifeRatio * mFACTOR->GetMaxLife() / 5)
            {
                for (index01 = 0; index01 < MAX_HOT_KEY_PAGE; index01++)
                {
                    for (index02 = 0; index02 < MAX_HOT_KEY_NUM; index02++)
                    {
                        if (mMYINFO->mUseAvatar.aHotKey[index01][index02][2] == 3)
                        {
                            v2 = mITEM->Search(mMYINFO->mUseAvatar.aHotKey[index01][index02][0]);
                            if (v2)
                            {
                                if (v2->iPotionType[0] == 1 || v2->iPotionType[0] == 2 || v2->iPotionType[0] == 5)
                                {
                                    mTRANSFER->T_USE_HOTKEY_ITEM_SEND(index01, index02);
                                    mMYINFO->mCheckSendItemPacket = 1;
                                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                                    return;
                                }
                            }
                        }
                    }
                }
            }
        }
        else
        {
            if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue < int((float)mFACTOR->GetMaxLife() * 0.99f))
            {
                for (index01 = 0; index01 < MAX_HOT_KEY_PAGE; index01++)
                {
                    for (index02 = 0; index02 < MAX_HOT_KEY_NUM; index02++)
                    {
                        if (mMYINFO->mUseAvatar.aHotKey[index01][index02][2] == 3)
                        {
                            v2 = mITEM->Search(mMYINFO->mUseAvatar.aHotKey[index01][index02][0]);
                            if (v2)
                            {
                                if (v2->iPotionType[0] == 1 || v2->iPotionType[0] == 2 || v2->iPotionType[0] == 5)
                                {
                                    mTRANSFER->T_USE_HOTKEY_ITEM_SEND(index01, index02);
                                    mMYINFO->mCheckSendItemPacket = 1;
                                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                                    return;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (mMYINFO->mUseAvatar.aAutoManaRatio >= 1 && mMYINFO->mUseAvatar.aAutoManaRatio <= 5)
    {
        if (mMYINFO->mUseAvatar.aAutoManaRatio != 5)
        {
            if (mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue < mMYINFO->mUseAvatar.aAutoManaRatio * mFACTOR->GetMaxMana() / 5)
            {
                for (index01 = 0; index01 < MAX_HOT_KEY_PAGE; index01++)
                {
                    for (index02 = 0; index02 < MAX_HOT_KEY_NUM; index02++)
                    {
                        if (mMYINFO->mUseAvatar.aHotKey[index01][index02][2] == 3)
                        {
                            v2 = mITEM->Search(mMYINFO->mUseAvatar.aHotKey[index01][index02][0]);
                            if (v2)
                            {
                                if (v2->iPotionType[0] == 3 || v2->iPotionType[0] == 4 || v2->iPotionType[0] == 5)
                                {
                                    mTRANSFER->T_USE_HOTKEY_ITEM_SEND(index01, index02);
                                    mMYINFO->mCheckSendItemPacket = 1;
                                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                                    return;
                                }
                            }
                        }
                    }
                }
            }
        }
        else
        {
            if (mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue < int((float)mFACTOR->GetMaxMana() * 0.99f))
            {
                for (index01 = 0; index01 < MAX_HOT_KEY_PAGE; index01++)
                {
                    for (index02 = 0; index02 < MAX_HOT_KEY_NUM; index02++)
                    {
                        if (mMYINFO->mUseAvatar.aHotKey[index01][index02][2] == 3)
                        {
                            v2 = mITEM->Search(mMYINFO->mUseAvatar.aHotKey[index01][index02][0]);
                            if (v2)
                            {
                                if (v2->iPotionType[0] == 3 || v2->iPotionType[0] == 4 || v2->iPotionType[0] == 5)
                                {
                                    mTRANSFER->T_USE_HOTKEY_ITEM_SEND(index01, index02);
                                    mMYINFO->mCheckSendItemPacket = 1;
                                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                                    return;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

//LABEL_70:
//
//    if (tFoundHK)
//    {
//        mTRANSFER->T_USE_HOTKEY_ITEM_SEND(index01, index02);
//        mMYINFO->mCheckSendItemPacket = 1;
//        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
//    }
}

#pragma endregion AUTOUI
