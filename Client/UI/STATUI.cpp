#include "H01_Platform.h"
#include "H07_GUI.h"

#pragma region STATUI

BOOL STATUSUI::Init( void )
{
    mActive = 0;
    return 1;
}

void STATUSUI::Free( void )
{
}

void STATUSUI::InitForEnterZone( void )
{
    mActive = 0;
}

void STATUSUI::Set( void )
{
    int i;

    mActive = 1;
    for ( i = 0; i < 9; ++i )
        bIsClick[i] = 0;
}
void STATUSUI::Off( void )
{
    if ( mActive )
        mActive = 0;
}

BOOL STATUSUI::LBUTTONDOWN( int mX, int mY )
{
    if ( !mActive )
        return 0;
    mMYINFO->AdjustScreenCoord(297, 115, 105, &uX, &uY);
    if ( mMYINFO->mUseAvatar.aStatPoint > 0 )
    {
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[315], uX + 52, uY + 109, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[0] = 1;
            return 1;
        }
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[315], uX + 148, uY + 109, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[1] = 1;
            return 1;
        }
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[315], uX + 52, uY + 131, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[2] = 1;
            return 1;
        }
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[315], uX + 148, uY + 131, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[3] = 1;
            return 1;
        }
    }
    if ( mMYINFO->mUseAvatar.aStatPoint >= 5 )
    {
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2420], uX + 67, uY + 109, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[4] = 1;
            return 1;
        }
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2420], uX + 163, uY + 109, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[5] = 1;
            return 1;
        }
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2420], uX + 67, uY + 131, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[6] = 1;
            return 1;
        }
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2420], uX + 163, uY + 131, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[7] = 1;
            return 1;
        }
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[8] = 1;
        return 1;
    }

    return GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[297], uX, uY, mX, mY);
}

BOOL STATUSUI::LBUTTONUP( int mX, int mY )
{
    BOOL result = FALSE;

    if ( !mActive )
        return 0;

    mMYINFO->AdjustScreenCoord(297, 115, 105, &uX, &uY);
    if ( bIsClick[0] )
    {
        result = TRUE;
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[315], uX + 52, uY + 109, mX, mY) )
        {
            if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
            {
                mPLAY->PROCESS_DATA_SEND_206(1);
                mMYINFO->mCheckSendItemPacket = 1;
                mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                --mMYINFO->mUseAvatar.aStatPoint;
            }
        }
    }
    else if ( bIsClick[1] )
    {
        result = TRUE;
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[315], uX + 148, uY + 109, mX, mY) )
        {
            if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
            {
                mPLAY->PROCESS_DATA_SEND_206(2);
                mMYINFO->mCheckSendItemPacket = 1;
                mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                --mMYINFO->mUseAvatar.aStatPoint;
            }            
        }
    }
    else if ( bIsClick[2] )
    {
        result = TRUE;
        bIsClick[2] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[315], uX + 52, uY + 131, mX, mY) )
        {
            if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
            {
                mPLAY->PROCESS_DATA_SEND_206(3);
                mMYINFO->mCheckSendItemPacket = 1;
                mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                --mMYINFO->mUseAvatar.aStatPoint;
            }
        }
    }
    else if ( bIsClick[3] )
    {
        result = TRUE;
        bIsClick[3] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[315], uX + 148, uY + 131, mX, mY) )
        {
            if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
            {
                mPLAY->PROCESS_DATA_SEND_206(4);
                mMYINFO->mCheckSendItemPacket = 1;
                mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                --mMYINFO->mUseAvatar.aStatPoint;
            }
        }
    }
    else if ( bIsClick[4] )
    {
        result = TRUE;
        bIsClick[4] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2420], uX + 67, uY + 109, mX, mY) )
        {
            if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
            {
                mPLAY->PROCESS_DATA_SEND_206(5);
                mMYINFO->mCheckSendItemPacket = 1;
                mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                mMYINFO->mUseAvatar.aStatPoint -= 5;
            }
        }
    }
    else if ( bIsClick[5] )
    {
        result = TRUE;
        bIsClick[5] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2420], uX + 163, uY + 109, mX, mY) )
        {
            if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
            {
                mPLAY->PROCESS_DATA_SEND_206(6);
                mMYINFO->mCheckSendItemPacket = 1;
                mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                mMYINFO->mUseAvatar.aStatPoint -= 5;
            }
        }
    }
    else if ( bIsClick[6] )
    {
        result = TRUE;
        bIsClick[6] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2420], uX + 67, uY + 131, mX, mY) )
        {
            if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
            {
                mPLAY->PROCESS_DATA_SEND_206(7);
                mMYINFO->mCheckSendItemPacket = 1;
                mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                mMYINFO->mUseAvatar.aStatPoint -= 5;
            }
        }
    }
    else if ( bIsClick[7] )
    {
        result = TRUE;
        bIsClick[7] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2420], uX + 163, uY + 131, mX, mY) )
        {
            if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
            {
                mPLAY->PROCESS_DATA_SEND_206(8);
                mMYINFO->mCheckSendItemPacket = 1;
                mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                mMYINFO->mUseAvatar.aStatPoint -= 5;
            }
        }
    }
    else if ( bIsClick[8] )
    {
        result = TRUE;
        bIsClick[8] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY) )
            Off();
    }
    return result;
}

BOOL STATUSUI::RBUTTONDOWN( int mX, int mY )
{
    return 0;
}

BOOL STATUSUI::RBUTTONUP( int mX, int mY )
{
    return 0;
}

BOOL InputGetKeyPress( DWORD dwOfs )
{
    DWORD i;
    for ( i = 0; i < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[i].dwData & 0x80) == 0; i++ )
        ;
    if ( i != mGXD->mKeyboardBufferedDataNum && mGXD->mKeyboardBufferedData[i].dwOfs == dwOfs )
        return TRUE;
    return FALSE;
}

BOOL STATUSUI::KEYBOARD( void )
{
    BOOL result = FALSE;

    if ( mMAIN->mMainMode != 6 || mMAIN->mSubMode != 4 )
        return FALSE;

    if ( mActive )
    {
        if ( InputGetKeyPress( DIK_C ) )
        {
            Off();
            result = TRUE;
        }
    }
    else
    {
        if ( InputGetKeyPress( DIK_C ) )
        {
            mUI->OffAllSubUI(0);
            Set();
            result = TRUE;
        }
    }
    return result;
}

void STATUSUI::Draw( int mX, int mY )
{
    char tString[1000];

    if (!mActive)
        return;

    mMYINFO->AdjustScreenCoord(297, 115, 105, &uX, &uY);
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[297], uX, uY, mX, mY))
        mPOINTER->Set(0);
    if (mMYINFO->mUseAvatar.aLevel2 >= 1)
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2728], uX, uY);
    }
    else if (mMYINFO->mUseAvatar.aLevel1 >= 113)
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1045], uX, uY);
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[297], uX, uY);
    }
    if (mMYINFO->mUseAvatar.aTitle >= 1)
    {
        sprintf(tString, "%s(%s)", mMYINFO->mUseAvatar.aName, mUTIL->ReturnTribeCallName(mMYINFO->iTribeCallType, mMYINFO->mUseAvatar.aTitle));
    }
    else
    {
        strcpy(tString, mMYINFO->mUseAvatar.aName);
    }
    mUTIL->DrawFont2D(tString, (uX + 154) - mUTIL->ReturnStringLength(tString) / 2, (uY + 43), 1);
    if (mMYINFO->mUseAvatar.aLevel2 >= 1)
    {
        sprintf(tString, "%d(+%d)", mMYINFO->mUseAvatar.aLevel2, mMYINFO->mUseAvatar.aHalo);
    }
    else if (mMYINFO->mUseAvatar.aLevel1 >= 113)
    {
        sprintf(tString, "%d(+%d)", mMYINFO->mUseAvatar.aLevel1 - 112, mMYINFO->mUseAvatar.aHalo);
    }
    else
    {
        sprintf(tString, "%d(+%d)", mMYINFO->mUseAvatar.aLevel1, mMYINFO->mUseAvatar.aHalo);
    }
    mUTIL->DrawFont2D(tString, (uX + 154) - mUTIL->ReturnStringLength(tString) / 2, (uY + 65), 1);

    sprintf(tString, "%d", mMYINFO->mUseAvatar.aKillOtherTribe);
    mUTIL->DrawFont2D(tString, (uX + 154) - mUTIL->ReturnStringLength(tString) / 2, (uY + 87), 1);

    sprintf(tString, "%d", mFACTOR->GetStrength());
    mUTIL->DrawFont2D(tString, (uX + 107) - mUTIL->ReturnStringLength(tString), (uY + 110), 1);

    sprintf(tString, "%d", mFACTOR->GetWisdom());
    mUTIL->DrawFont2D(tString, (uX + 203) - mUTIL->ReturnStringLength(tString), (uY + 110), 1);

    sprintf(tString, "%d", mFACTOR->GetVitality());
    mUTIL->DrawFont2D(tString, (uX + 107) - mUTIL->ReturnStringLength(tString), (uY + 132), 1);

    sprintf(tString, "%d", mFACTOR->GetKi());
    mUTIL->DrawFont2D(tString, (uX + 203) - mUTIL->ReturnStringLength(tString), (uY + 132), 1);

    sprintf(tString, "%d", mMYINFO->mUseAvatar.aStatPoint);
    mUTIL->DrawFont2D(tString, (uX + 203) - mUTIL->ReturnStringLength(tString), (uY + 155), 1);

    sprintf(tString, "%d", mFACTOR->GetMaxLife());
    mUTIL->DrawFont2D(tString, (uX + 107) - mUTIL->ReturnStringLength(tString), (uY + 177), 1);

    sprintf(tString, "%d", mFACTOR->GetMaxMana());
    mUTIL->DrawFont2D(tString, (uX + 203) - mUTIL->ReturnStringLength(tString), (uY + 177), 1);

    sprintf(tString, "%d", mFACTOR->GetAttackPower());
    mUTIL->DrawFont2D(tString, (uX + 107) - mUTIL->ReturnStringLength(tString), (uY + 199), 1);

    sprintf(tString, "%d", mFACTOR->GetDefensePower());
    mUTIL->DrawFont2D(tString, (uX + 203) - mUTIL->ReturnStringLength(tString), (uY + 199), 1);

    sprintf(tString, "%d", mFACTOR->GetAttackSuccess());
    mUTIL->DrawFont2D(tString, (uX + 107) - mUTIL->ReturnStringLength(tString), (uY + 221), 1);

    sprintf(tString, "%d", mFACTOR->GetAttackBlock());
    mUTIL->DrawFont2D(tString, (uX + 203) - mUTIL->ReturnStringLength(tString), (uY + 221), 1);

    sprintf(tString, "%d", mFACTOR->GetCritical());
    mUTIL->DrawFont2D(tString, (uX + 107) - mUTIL->ReturnStringLength(tString), (uY + 243), 1);

    sprintf(tString, "%d", mFACTOR->GetLuck());
    mUTIL->DrawFont2D(tString, (uX + 203) - mUTIL->ReturnStringLength(tString), (uY + 243), 1);

    sprintf(tString, "%d", mFACTOR->GetElementAttackPower());
    mUTIL->DrawFont2D(tString, (uX + 203) - mUTIL->ReturnStringLength(tString), (uY + 298), 1);

    sprintf(tString, "%d", mFACTOR->GetElementDefensePower());
    mUTIL->DrawFont2D(tString, (uX + 203) - mUTIL->ReturnStringLength(tString), (uY + 320), 1);

    if (mMYINFO->mUseAvatar.aStatPoint > 0)
    {
        if (bIsClick[0])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[316], uX + 52, uY + 109);
        else
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[315], uX + 52, uY + 109);
        if (bIsClick[1])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[316], uX + 148, uY + 109);
        else
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[315], uX + 148, uY + 109);
        if (bIsClick[2])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[316], uX + 52, uY + 131);
        else
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[315], uX + 52, uY + 131);
        if (bIsClick[3])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[316], uX + 148, uY + 131);
        else
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[315], uX + 148, uY + 131);
    }
    if (mMYINFO->mUseAvatar.aStatPoint >= 5)
    {
        if (bIsClick[4])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2421], uX + 67, uY + 109);
        else
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2420], uX + 67, uY + 109);
        if (bIsClick[5])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2421], uX + 163, uY + 109);
        else
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2420], uX + 163, uY + 109);
        if (bIsClick[6])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2421], uX + 67, uY + 131);
        else
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2420], uX + 67, uY + 131);
        if (bIsClick[7])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2421], uX + 163, uY + 131);
        else
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2420], uX + 163, uY + 131);
    }
    if (bIsClick[8])
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
}

BOOL STATUSUI::DrawForRollover( int mX, int mY )
{
    return 0;
}

#pragma endregion STATUI
