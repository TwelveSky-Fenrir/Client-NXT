#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#include "function.h"


#pragma region CBOXUI
BOOL CBOXUI::Init( void )
{
    mActive = FALSE;
    selectedSlot = 0;
    return TRUE;
}

void CBOXUI::Free( void )
{
}

void CBOXUI::InitForEnterZone( void )
{
    Init();
}

void CBOXUI::Set( int tIndex, char *tString01, char *tString02 )
{
    int i;
    
    mPOINTER->Set(0);
    mEDITBOX->Set(0);
    mLastUpdate = mApp->hPresentElapsedSeconds;
    mActive = 1;
    for ( i = 0; i < 2; ++i )
        bIsClick[i] = 0;
    mIndex = tIndex;
    strcpy( mString01, tString01 );
    strcpy( mString02, tString02 );
    selectedSlot = 0;
}

void CBOXUI::Set( int tIndex, int tMessageID, char *tString02 )
{
    Set( tIndex, mMESSAGE->Return(tMessageID), tString02 );
}

void CBOXUI::Off( void )
{
	if (mActive)
		mActive = FALSE;
}

BOOL CBOXUI::LBUTTONDOWN( int mX, int mY )
{
    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[7]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[7]);
    if (mIndex == 3000)
    {
        int buttonY = uY + 50;
        int spacing = 55;
        int totalWidth = spacing * 3;
        int startX = uX + 234 - (totalWidth / 2) - 25;
        for (int i = 0; i < 4; i++)
        {
            int buttonX = startX + i * spacing;
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[332], buttonX, buttonY, mX, mY))
            {
                selectedSlot = i + 1;
                GSOUND::PlayClick();
                return 1;
            }
        }
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[8], uX + 165, uY + 90, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[11], uX + 241, uY + 90, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[1] = 1;
    }
    return 1;
}

BOOL CBOXUI::LBUTTONUP(int mX, int mY)
{
    char tString[1000] = {0,};
    int i;
    int v19;
    int v20;
    int tIndex;
    int tSort;
    float tTargetLocation[3] = {0,0,0};
    int tZoneTribeNumber[4] = {5,10,15,123};
    int tPage;
    int tZoneNumber;
    int tValue[6] = {0,0,0,0,0,0};
    BYTE tData[MAX_TRIBE_WORK_SIZE] = {0,};
    int tX, tY;

    if ( !mActive )
        return 0;
    tSort = 0;
    memset(tData, 0, sizeof(tData));
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[7]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[7]);
    if (mIndex == 3000)
    {
        if (bIsClick[0] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[8], uX + 165, uY + 90, mX, mY))
        {
            bIsClick[0] = 0;
            if (selectedSlot >= 1 && selectedSlot <= 4)
            {
                GSOUND::PlayClick();
                Off();
                if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
                {
                    mCHOICEUI->InitForDown();
                    mCHOICEUI->Off();
                    return 1;
                }
                int secilen = selectedSlot * 100;
                mPLAY->PROCESS_DATA_SEND_RUNE(
                    mCHOICEUI->cPage,
                    mCHOICEUI->cIndex,
                    mCHOICEUI->cInv[3],
                    mCHOICEUI->tTempPageRune,
                    mCHOICEUI->tTempIndexRune,
                    secilen,
                    mCHOICEUI->tTempYRune);
                mCHOICEUI->m01Active = 1;
                mMYINFO->mCheckSendItemPacket = 1;
                mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                return 1;
            }
            else
            {
                mBASICUI->Insert1("[SYSTEM] No slot has been selected.");
            }
            return 1;
        }
        else if (bIsClick[1] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[11], uX + 241, uY + 90, mX, mY))
        {
            goto butCancel;
        }
    }
    if ( bIsClick[0] )//OK
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[8], uX + 165, uY + 90, mX, mY) )
        {
            Off();
            switch ( mIndex )
            {
                case 1:
                    mApp->hAbortProgram = 1;
                    return 1;
                case 2:
                    mMAIN->ProcessForDeleteAvatar();
                    return 1;
                case 3:
                    if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                    {
                        mPLAY->PROCESS_DATA_SEND_202(mNPCUI->nInfo->nIndex, mNPCUI->nData1);
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                        mNPCUI->nData1 = 0;
                    }
                    return 1;
                case 4:
                    if ( !mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, mMYINFO->mLevelBattleZoneNumberForMove, tTargetLocation) )
                        mZONEMOVEINFO->SetFirstCoord(mMYINFO->mLevelBattleZoneNumberForMove, tTargetLocation);
                    if ( !mMYINFO->mMoveZoneState )
                    {
                       mMYINFO->Teleport(6, 0, mMYINFO->mLevelBattleZoneNumberForMove, tTargetLocation);
                    }
                    return 1;
                case 5:
                    if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                    {
                        mTRANSFER->T_CHANGE_TO_TRIBE4_SEND();
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    }
                    return 1;
                case 6:
                    if ( mMYINFO->mCheckSendActionPacket || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort != 1 )
                    {
                        mBASICUI->Insert1(120);
                        return 1;
                    }
                    tZoneNumber = 0;
                    switch ( mMYINFO->mUseAvatar.aTribe )
                    {
                        case 0:
                            tZoneNumber = 1;
                            break;
                        case 1:
                            tZoneNumber = 6;
                            break;
                        case 2:
                            tZoneNumber = 11;
                            break;
                        case 3:
                            tZoneNumber = 140;
                            break;
                    }
                    if ( !tZoneNumber )
                        return 1;
                    if ( !mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, tZoneNumber, tTargetLocation) )
                        mZONEMOVEINFO->SetFirstCoord(tZoneNumber, tTargetLocation);
                    if ( mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket )
                        return 1;
                    if ( tZoneNumber == mMYINFO->mPresentZoneNumber )
                    {
                        mMYINFO->A001_2( tTargetLocation, 0, -1, 0, 0, 0, 0 );
                        mTRANSFER->T_USE_INVENTORY_ITEM_SEND(mMYINFO->mUseInventoryPage, mMYINFO->mUseInventoryIndex, 8);
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    }
                    else
                    {
                       mMYINFO->Teleport(8, 0, tZoneNumber, tTargetLocation);
                    }
                    return 1;
                case 7:
                    if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                    {
                        mTRANSFER->T_USE_INVENTORY_ITEM_SEND(mMYINFO->mUseInventoryPage, mMYINFO->mUseInventoryIndex, 0);
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    }
                    return 1;
                case 8:
                    mTRANSFER->T_DUEL_ANSWER_SEND(0);
                    return 1;
                case 9:
                    mTRANSFER->T_TRADE_ANSWER_SEND(0);
                    return 1;
                case 10:
                    mTRANSFER->T_PARTY_ANSWER_SEND(0);
                    return 1;
                case 11:
                    mTRANSFER->T_PARTY_LEAVE_SEND();
                    return 1;
                case 12:
                    mTRANSFER->T_PARTY_BREAK_SEND();
                    return 1;
                case 13:
                    mTRANSFER->T_PARTY_EXILE_SEND(mMYINFO->mUseAvatar.aPartyName[mBASICUI->mKickPartyNum]);
                    return 1;
                case 14:
                    mTRANSFER->T_GUILD_ANSWER_SEND(0);
                    return 1;
                case 15:
                    if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                    {
                        mTRANSFER->T_PROCESS_QUEST_SEND(5, 0, 0, 0, 0);
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    }
                    return 1;
                case 16:
                    mPLAY->DemandGuildBreak();
                    return 1;
                case 17:
                    mPLAY->DemandGuildOut(mGUILDUI->mSelectName);
                    return 1;
                case 18:
                    mPLAY->DemandGuildLeave();
                    return 1;
                case 19:
                    mTRANSFER->T_FRIEND_ANSWER_SEND(0);
                    return 1;
                case 20:
                    mTRANSFER->T_TEACHER_ANSWER_SEND(0);
                    return 1;
                case 21:
                    mTRANSFER->T_FRIEND_DELETE_SEND(mFRIENDUI->mSelectIndex);
                    mFRIENDUI->mSelectIndex = -1;
                    return 1;
                case 22:
                    mTRANSFER->T_TEACHER_END_SEND();
                    return 1;
                case 24:
                    mPLAY->DemandGuildRole( mGUILDUI->mSelectName, 1);
                    return 1;
                case 25:
                    mPLAY->DemandGuildRole( mGUILDUI->mSelectName, 2);
                    return 1;
                case 26:
                    mPLAY->DemandGuildInfo(2);
                    return 1;
                case 27:
                    mPLAY->DemandTribeStatInit();
                    return 1;
                case 28:
                    mINVENUI->PutInventory1(-1, -1, mNPCUI->mCashItem[mNPCUI->mSelectCashType][mNPCUI->mSelectCashPage][mNPCUI->mSelectCashIndex][1], mNPCUI->mCashItem[mNPCUI->mSelectCashType][mNPCUI->mSelectCashPage][mNPCUI->mSelectCashIndex][2], &tPage, &tIndex, &tX, &tY, -1);
                    if ( tPage == -1 )
                    {
                        mBASICUI->Insert1(117);
                        return 1;
                    }
                    tValue[0] = mNPCUI->mCashItem[mNPCUI->mSelectCashType][mNPCUI->mSelectCashPage][mNPCUI->mSelectCashIndex][1];
                    tValue[1] = tX;
                    tValue[2] = tY;
                    tValue[3] = mNPCUI->mCashItem[mNPCUI->mSelectCashType][mNPCUI->mSelectCashPage][mNPCUI->mSelectCashIndex][2];
                    tValue[4] = 0;
                    tValue[5] = 0;
                    if ( mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket )
                        return 1;
                    if ( mNPCUI->mValidCashItemInfo == 1 )
                    {
                        mTRANSFER->T_BUY_CASH_ITEM_SEND(mNPCUI->mCashItem[mNPCUI->mSelectCashType][mNPCUI->mSelectCashPage][mNPCUI->mSelectCashIndex][0], tPage, tIndex, tValue, mNPCUI->mCashVersion);
                    }
                    else if ( mNPCUI->mActive || mNPCUI->nWorkIdx == 21 )
                    {
                        mNPCUI->OffForClickNPC();
                    }
                    mMYINFO->mCheckSendItemPacket = 1;
                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    mNPCUI->mSelectCashIndex = -1;
                    return 1;
                case 29:
                    if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                    {
                        mPLAY->PROCESS_DATA_SEND_233(mNPCUI->nInfo->nIndex, mNPCUI->nData1);
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                        mNPCUI->nData1 = 0;
                    }
                    return 1;
                case 30:
                    mTRANSFER->T_TRIBE_VOTE_SEND(1, mTRIBEVOTEUI->mSelectIndex);
                    return 1;
                case 32:
                    mTRANSFER->T_TRIBE_VOTE_SEND(3, mTRIBEVOTEUI->mSelectIndex);
                    return 1;
                case 33:
                    mNPCUI->ProcessForTribeSubMaster(1);
                    return 1;
                case 34:
                    mNPCUI->ProcessForTribeSubMaster(2);
                    return 1;
                case 35:
                    mPLAY->DemandMakeTribeWeapon(4);
                    return 1;
                case 36:
                    if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                    {
                        mTRANSFER->T_IMPROVE_ITEM_SEND(mNPCUI->nPage[0], mNPCUI->nIndex[0], mNPCUI->nPage[1], mNPCUI->nIndex[1]);
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    }
                    return 1;
                case 37:
                    if (IsValidCostume(mMYINFO->mUseAvatar.aInventory[mCHOICEUI->cPage][mCHOICEUI->cIndex][0])) {
                        mBASICUI->Insert1(152);
                        mCHOICEUI->m01Active = 0;
                        mMYINFO->mCheckSendItemPacket = 0;
                        return 1;
                    }
                    if ( mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket )
                    {
                        mCHOICEUI->InitForDown();
                        mCHOICEUI->Off();
                        return 1;
                    }
                    mPLAY->PROCESS_DATA_SEND_212(mCHOICEUI->cPage, mCHOICEUI->cIndex, mCHOICEUI->cInv[3], 0, 0, 0, 0);
                    mCHOICEUI->m01Active = 1;
                    mMYINFO->mCheckSendItemPacket = 1;
                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    return 1;
                case 38:
                    if ( mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket )
                    {
                        mCHOICEUI->InitForDown();
                        mCHOICEUI->Off();
                        return 1;
                    }
                    if ( mMYINFO->mUseAvatar.aAutoState == 1 )
                        mCInnerAuto->bTakeItem = 1;
                    mPLAY->PROCESS_DATA_SEND_209(mCHOICEUI->cPage, mCHOICEUI->cIndex, mCHOICEUI->cInv[3], 0, 0, 0, 0);
                    mCHOICEUI->m01Active = 1;
                    mMYINFO->mCheckSendItemPacket = 1;
                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    return 1;
                case 39:
                    mMAIN->ProcessForMoveAvatar();
                    return 1;
                case 40:
                    if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                    {
                        mTRANSFER->T_CHANGE_TO_TRIBE4_SEND();
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    }
                    return 1;
                case 41:
                    mMAIN->ProcessForChangeMaster();
                    return 1;
                case 42:
                    mANIMALUI->Delete(1);
                    return 1;
                case 43:
                    tZoneNumber = 84;
                    if ( !mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, tZoneNumber, tTargetLocation) )
                        mZONEMOVEINFO->SetFirstCoord(tZoneNumber, tTargetLocation);
                    if ( !mMYINFO->mMoveZoneState )
                    {
                       mMYINFO->Teleport(5, 1000000, tZoneNumber, tTargetLocation);
                    }
                    return 1;
                case 44:
                    if ( mBONUSUI->mActive )
                        mBONUSUI->Off();
                    else
                        mBONUSUI->Set();
                    return 1;
                case 46:
                    mTRANSFER->T_TRIBE_WORK_SEND(15, tData);
                    return 1;
                case 47:
                    if ( mZONEMAININFO->CheckPossibleEnterHoisundoZoneNumber(mMYINFO->mHoisundoZoneNumberForMove) )
                    {
                        if ( !mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, mMYINFO->mHoisundoZoneNumberForMove, tTargetLocation) )
                            mZONEMOVEINFO->SetFirstCoord(mMYINFO->mHoisundoZoneNumberForMove, tTargetLocation);
                        if ( !mMYINFO->mMoveZoneState )
                        {
                           mMYINFO->Teleport(6, 0, mMYINFO->mHoisundoZoneNumberForMove, tTargetLocation);
                        }
                    }
                    else
                    {
                        mBASICUI->Insert1(229);
                    }
                    return 1;
                case 48:
                    mPLAY->DemandMakeTribeWeapon(16);
                    return 1;
                case 49:
                    if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                    {
                        mTRANSFER->T_SMELT_ITEM_SEND(mNPCUI->nPage[0], mNPCUI->nIndex[0], mNPCUI->nPage[1], mNPCUI->nIndex[1]);
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    }
                    return 1;
                case 50:
                    if ( !mMYINFO->mCheckSendActionPacket && mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 1 )
                    {
                        mTRANSFER->T_FISHING_STATE_SEND(1, mPLAY->mAVATAR_OBJECT[0].mDATA.mFishingPoint[0], mPLAY->mAVATAR_OBJECT[0].mDATA.mFishingPoint[2]);
                    }
                    else
                    {
                        mBASICUI->Insert1(120);
                    }
                    return 1;
                case 51:
                    mTRANSFER->T_FISHING_STATE_SEND(2, 0.0f, 0.0f);
                    return 1;
                case 52:
                    mPLAY->DemandMakeTribeWeapon(17);
                    return 1;
                case 53:
                    tZoneNumber = 200;
                    if ( !mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, tZoneNumber, tTargetLocation) )
                        mZONEMOVEINFO->SetFirstCoord(tZoneNumber, tTargetLocation);
                    if ( !mMYINFO->mMoveZoneState )
                    {
                       mMYINFO->Teleport(6, 0, tZoneNumber, tTargetLocation);
                    }
                    return 1;
                case 54:
                    mTRANSFER->T_END_PSHOP_SEND(2);
                    return 1;
                case 55:
                    tZoneNumber = tZoneTribeNumber[mMYINFO->mUseAvatar.aTribe];
                    if ( !mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, tZoneNumber, tTargetLocation) )
                        mZONEMOVEINFO->SetFirstCoord(tZoneNumber, tTargetLocation);
                    if ( !mMYINFO->mMoveZoneState )
                    {
                       mMYINFO->Teleport(6, 0, tZoneNumber, tTargetLocation);
                    }
                    return 1;
                case 56:
                    mPLAY->DemandGuildEntrust(mGUILDUI->mSelectName, mMYINFO->mUseAvatar.aName, mGUILDUI->mGuildInfo.gChangeLeader);
                    return 1;
                case 57:
                    mTRANSFER->T_ANIMAL_STATE_SEND(7, 1);
                    return 1;
                case 58:
                    mTRANSFER->T_ANIMAL_STATE_SEND(7, 2);
                    return 1;
                case 59:
                    mTRANSFER->T_ANIMAL_STATE_SEND(7, 3);
                    return 1;
                case 60:
                    mTRANSFER->T_ANIMAL_STATE_SEND(7, 4);
                    return 1;
                case 61:
                    mTRANSFER->T_ANIMAL_STATE_SEND(7, 5);
                    return 1;
                case 62:
                    mTRANSFER->T_ANIMAL_STATE_SEND(7, 6);
                    return 1;
                case 63:
                    mTRANSFER->T_ANIMAL_STATE_SEND(7, 7);
                    return 1;
                case 64:
                    mTRANSFER->T_ANIMAL_STATE_SEND(7, 8);
                    return 1;
                case 65:
                    mTRANSFER->T_ANIMAL_STATE_SEND(8, 1);
                    return 1;
                case 66:
                    mTRANSFER->T_ANIMAL_STATE_SEND(8, 2);
                    return 1;
                case 67:
                    mTRANSFER->T_ANIMAL_STATE_SEND(8, 3);
                    return 1;
                case 68:
                    mTRANSFER->T_ANIMAL_STATE_SEND(8, 4);
                    return 1;
                case 69:
                    mTRANSFER->T_ANIMAL_STATE_SEND(8, 5);
                    return 1;
                case 70:
                    mTRANSFER->T_ANIMAL_STATE_SEND(8, 6);
                    return 1;
                case 71:
                    mTRANSFER->T_ANIMAL_STATE_SEND(8, 7);
                    return 1;
                case 72:
                    mTRANSFER->T_ANIMAL_STATE_SEND(8, 8);
                    return 1;
                case 73:
                    mMYINFO->mCheckSendItemPacket = 1;
                    mTRANSFER->T_CAPSULE_ITEM_BUY_SEND(0, mCAPSULE_SHOPUI->mBetType, mCAPSULE_SHOPUI->mBetValue);
                    return 1;
                case 74:
                    if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                    {
                        mTRANSFER->T_USE_INVENTORY_ITEM_SEND(mMYINFO->mUseInventoryPage, mMYINFO->mUseInventoryIndex, 1);
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    }
                    return 1;
                case 75:
                    if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                    {
                        mTRANSFER->T_USE_INVENTORY_ITEM_SEND(mMYINFO->mUseInventoryPage, mMYINFO->mUseInventoryIndex, 2);
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    }
                    return 1;
                case 76:
                    if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                    {
                        mTRANSFER->T_USE_INVENTORY_ITEM_SEND(mMYINFO->mUseInventoryPage, mMYINFO->mUseInventoryIndex, 3);
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    }
                    return 1;
                case 77:
                    if ( mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket )
                        return 1;
                    v20 = mCHUGSOUNG_WAR_UI->ZoneIndex(mCHUGSOUNG_WAR_UI->mWarIndex);
                    if ( v20 != -1 )
                    {
                        mTRANSFER->T_CHUGSOUNG_WAR_UP_SEND(mCHUGSOUNG_WAR_UI->mWarIndex, mCHUGSOUNG_WAR_UI->mState1Tower[v20] % 100, mCHUGSOUNG_WAR_UI->mState1Tower[v20] / 100);
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    }
                    return 1;
                case 78:
                    mPLAY->DemandMakeTribeWeapon(18);
                    return 1;
                case 79:
                    if (IsValidCostume(mMYINFO->mUseAvatar.aInventory[mINVENUI->mSellToNPCInvPage][mINVENUI->mSellToNPCInvIndex][0])) {
                        mBASICUI->Insert1(152);
                        mCHOICEUI->m01Active = 0;
                        mMYINFO->mCheckSendItemPacket = 0;
                        return 1;
                    }
                    if ( mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket )
                        return 1;
                    mPLAY->PROCESS_DATA_SEND_252(mINVENUI->mSellToNPCInvPage, mINVENUI->mSellToNPCInvIndex, mMYINFO->mUseAvatar.aInventory[mINVENUI->mSellToNPCInvPage][mINVENUI->mSellToNPCInvIndex][3], 0, 0, 0, 0);
                    mCHOICEUI->m01Active = 1;
                    mMYINFO->mCheckSendItemPacket = 1;
                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    return 1;
                case 82:
                    if ( mNPCUI->nWorkIdx != 26 || !mNPCUI->mActive )
                        return 1;
                    if ( mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket )
                        return 1;
                    mTRANSFER->T_ADD_ITEM_SEND(mNPCUI->nPage[0], mNPCUI->nIndex[0], mNPCUI->nPage[1], mNPCUI->nIndex[1]);
                    mMYINFO->mCheckSendItemPacket = 1;
                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    return 1;
                case 85:
                    goto LABEL_209;
                case 86:
                    if ( mMYINFO->mUseAvatar.aPreventForSmelt >= 1 )
                    {
                        LABEL_209:
                        mTRANSFER->T_MAKE_ITEM135_SEND(mNPCUI->uMinPage, mNPCUI->nPage[0], mNPCUI->nIndex[0], mNPCUI->nPage[1], mNPCUI->nIndex[1], mNPCUI->nPage[2], mNPCUI->nIndex[2], mNPCUI->nPage[3], mNPCUI->nIndex[3]);
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    }
                    else
                    {
                        Set(85, mMESSAGE->Return(2574), mMESSAGE->Return(2656));
                    }
                    return 1;
                case 87:
                    mTRANSFER->T_PCROOM_PET_SEND();
                    return 1;
                case 88:
                    if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                    {
                        mTRANSFER->T_MAKE_ITEM134_SEND(mNPCUI->nPage[0], mNPCUI->nIndex[0], mNPCUI->nPage[1], mNPCUI->nIndex[1]);
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    }
                    return 1;
                case 89:
                    if ( mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket )
                        return 1;
                    v19 = 0;
                    for ( i = 2; i < 6; ++i )
                    {
                        if ( mNPCUI->nPage[i] != -1 )
                            ++v19;
                    }
                    mTRANSFER->T_MAKE_ITEM138_SEND(v19, mNPCUI->nPage[0], mNPCUI->nIndex[0], mNPCUI->nPage[1], mNPCUI->nIndex[1], mNPCUI->nPage[2], mNPCUI->nIndex[2], mNPCUI->nPage[3], mNPCUI->nIndex[3], mNPCUI->nPage[4], mNPCUI->nIndex[4], mNPCUI->nPage[5], mNPCUI->nIndex[5]);
                    mMYINFO->mCheckSendItemPacket = 1;
                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    return 1;
                case 90:
                    mINVENUI->PutInventory1(-1, -1, mNPCUI->mBloodShopData[mNPCUI->mSelectBloodIndex].aItemID, mNPCUI->mBloodShopData[mNPCUI->mSelectBloodIndex].aQuantity, &tPage, &tIndex, &tX, &tY, -1);
                    if ( tPage == -1 )
                    {
                        mBASICUI->Insert1(117);
                    }
                    else
                    {
                        tValue[0] = mNPCUI->mBloodShopData[mNPCUI->mSelectBloodIndex].aItemID;
                        tValue[1] = tX;
                        tValue[2] = tY;
                        tValue[3] = mNPCUI->mBloodShopData[mNPCUI->mSelectBloodIndex].aQuantity;
                        tValue[4] = 0;
                        tValue[5] = 0;
                        if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
                        {
                            mTRANSFER->T_BUY_BLOOD_MARK_SEND(mNPCUI->mSelectBloodIndex, tPage, tIndex, tValue);
                            mMYINFO->mCheckSendItemPacket = 1;
                            mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                            mNPCUI->mSelectBloodIndex = -1;
                        }
                    }
                    return 1;
                case 91:
                    if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                    {
                        mTRANSFER->T_EXCHANGE_ITEM_SEND(mNPCUI->unkD76, mNPCUI->nPage[0], mNPCUI->nIndex[0], mNPCUI->nPage[1], mNPCUI->nIndex[1]);
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    }
                    return 1;
                case 92:
                    if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                    {
                        mTRANSFER->T_MAKE_ITEM133_SEND(mNPCUI->mMake113Sort, mNPCUI->nPage[0], mNPCUI->nIndex[0], mNPCUI->nPage[1], mNPCUI->nIndex[1], mNPCUI->nPage[2], mNPCUI->nIndex[2], mNPCUI->nPage[3], mNPCUI->nIndex[3]);
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    }
                    return 1;
                case 93:
                    tZoneNumber = 340;
                    if ( !mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, tZoneNumber, tTargetLocation) )
                        mZONEMOVEINFO->SetFirstCoord(tZoneNumber, tTargetLocation);
                    if ( !mMYINFO->mMoveZoneState )
                    {
                        sprintf(tString, mMESSAGE->Return(2713), mITEM->Search(1894)->iName);
                        mBASICUI->Insert1(tString);
                        mMYINFO->Teleport(6, 0, tZoneNumber, tTargetLocation);
                    }
                    return 1;
			case 120:
				if (!mMYINFO->mMoveZoneState)
					mTRANSFER->T_ANIMAL_STATE_SEND(120, 0);
				return 1;
            case 130:
                if (!mMYINFO->mMoveZoneState)
                   mTRANSFER->T_REGISTER_TOURNAMENT_SEND();
                return 1;
            case 1000:
                if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                {
                    #ifdef LNW33
                    mTRANSFER->T_MAKE_ITEM_SEND(mNPCUI->uMinPage, mNPCUI->nPage[0], mNPCUI->nIndex[0], mNPCUI->nPage[1], mNPCUI->nIndex[1], mNPCUI->nPage[2], mNPCUI->nIndex[2], mNPCUI->nPage[3], mNPCUI->nIndex[3]);
                    mMYINFO->mCheckSendItemPacket = 1;
                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    #endif
                }
                return 1;
            case 1001:
                if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                {
                    #ifdef LNW33
                    mTRANSFER->T_MAKE_BIRD_SEND(mNPCUI->uMinPage, mNPCUI->nPage[0], mNPCUI->nIndex[0], mNPCUI->nPage[1], mNPCUI->nIndex[1], mNPCUI->nPage[2], mNPCUI->nIndex[2], mNPCUI->nPage[3], mNPCUI->nIndex[3]);
                    mMYINFO->mCheckSendItemPacket = 1;
                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    #endif
                }
                return 1;
            case 1002:
                if (!mMYINFO->mMoveZoneState)
                    mTRANSFER->T_CLAIM_REWARD_ITEM_SEND();
                return 1;
            }
        }
    }
    else if ( bIsClick[1] )//Cancle
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[11], uX + 241, uY + 90, mX, mY) )
        {
        butCancel:
            Off();
            switch ( mIndex )
            {
                case 3:
                    mNPCUI->nData1 = 0;
                    return 1;
                case 8:
                    mTRANSFER->T_DUEL_ANSWER_SEND(1);
                    return 1;
                case 9:
                    mTRANSFER->T_TRADE_ANSWER_SEND(1);
                    return 1;
                case 10:
                    mTRANSFER->T_PARTY_ANSWER_SEND(1);
                    return 1;
                case 14:
                    mTRANSFER->T_GUILD_ANSWER_SEND(1);
                    return 1;
                case 19:
                    mTRANSFER->T_FRIEND_ANSWER_SEND(1);
                    return 1;
                case 20:
                    mTRANSFER->T_TEACHER_ANSWER_SEND(1);
                    return 1;
                case 37:
                case 38:
                    mCHOICEUI->InitForDown();
                    mCHOICEUI->Off();
                    return 1;
            }
        }
    }
    return 1;
}

BOOL CBOXUI::RBUTTONDOWN( int mX, int mY )
{
    return mActive;
}

BOOL CBOXUI::RBUTTONUP( int mX, int mY )
{
    return mActive;
}

BOOL CBOXUI::KEYBOARD( void )
{
    return mActive;
}

void CBOXUI::Draw( int mX, int mY )
{
    if ( mActive )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[7]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[7]);
        mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[7], uX, uY);
        if (mIndex == 3000)
        {
            mUTIL->DrawFont2D(mString01, (uX + 234) - mUTIL->ReturnStringLength(mString01) / 2, (uY + 25), 1);

            if (strcmp(mString02, aEmptyChar) != 0)
            {
                mUTIL->DrawFont2D(mString02, (uX + 234) - mUTIL->ReturnStringLength(mString02) / 2, (uY + 40), 1);
            }
            int iIndex = mMYINFO->mUseAvatar.aInventory[mCHOICEUI->tTempPageRune][mCHOICEUI->tTempIndexRune][0];
            int iActivity = 0;
            int iValue = mMYINFO->mUseAvatar.aInventory[mCHOICEUI->tTempPageRune][mCHOICEUI->tTempIndexRune][4];

            mINVENUI->IsFindItem(uX, uY + 60, iIndex, iActivity, iValue, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);

            int buttonY = uY + 55;
            int spacing = 55;
            int totalWidth = spacing * 3;
            int startX = uX + 234 - (totalWidth / 2) - 25;

            for (int i = 0; i < 4; i++)
            {
                int buttonX = startX + i * spacing;

                if (selectedSlot == (i + 1))
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[331], buttonX, buttonY);

                    char numText[10];
                    sprintf(numText, "%d", i + 1);
                    mUTIL->DrawFont2D(numText, buttonX + 10, buttonY + 5, 2);

                    // char slotText[20];
                    // sprintf(slotText, "Slot %d chosen", i + 1);
                    // mUTIL->DrawFont2D(slotText, buttonX, buttonY - 15, 2);
                }
                else
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[332], buttonX, buttonY);

                    char numText[10];
                    sprintf(numText, "%d", i + 1);
                    mUTIL->DrawFont2D(numText, buttonX + 10, buttonY + 5, 1);

                    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[332], buttonX, buttonY, mX, mY))
                    {
                        char hoverText[20];
                        sprintf(hoverText, "Slot %d", i + 1);
                        mUTIL->DrawFont2D(hoverText, buttonX, buttonY - 15, 2);
                    }
                }
            }

            if (bIsClick[0])
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[10], uX + 165, uY + 90);
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[8], uX + 165, uY + 90, mX, mY))
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[9], uX + 165, uY + 90);
            }
            else
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[8], uX + 165, uY + 90);
            }

            if (bIsClick[1])
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[13], uX + 241, uY + 90);
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[11], uX + 241, uY + 90, mX, mY))
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[12], uX + 241, uY + 90);
            }
            else
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[11], uX + 241, uY + 90);
            }
        }
        else
        {
        if ( !strcmp(mString02, aEmptyChar) )
        {
            mUTIL->DrawFont2D(mString01, (uX + 234) - mUTIL->ReturnStringLength(mString01) / 2, (uY + 42), 1);
        }
        else
        {
            mUTIL->DrawFont2D(mString01, (uX + 234) - mUTIL->ReturnStringLength(mString01) / 2, (uY + 34), 1);
            switch ( mIndex )
            {
            case 7:
            case 36:
            case 42:
            case 43:
            case 46:
            case 49:
            case 53:
            case 55:
            case 57:
            case 58:
            case 59:
            case 60:
            case 61:
            case 62:
            case 63:
            case 64:
            case 65:
            case 66:
            case 67:
            case 68:
            case 69:
            case 70:
            case 71:
            case 72:
            case 82:
            case 120://
                mUTIL->DrawFont2D(mString02, (uX + 234) - mUTIL->ReturnStringLength(mString02) / 2, (uY + 50), 2);
                break;
            default:
                mUTIL->DrawFont2D(mString02, (uX + 234) - mUTIL->ReturnStringLength(mString02) / 2, (uY + 50), 1);
                break;
            }
        }
        if ( bIsClick[0] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[10], uX + 165, uY + 90);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[8], uX + 165, uY + 90, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[9], uX + 165, uY + 90);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[8], uX + 165, uY + 90);
        }
        if ( bIsClick[1] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[13], uX + 241, uY + 90);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[11], uX + 241, uY + 90, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[12], uX + 241, uY + 90);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[11], uX + 241, uY + 90);
        }
    }
        if ( mIndex == 4 )
        {
            if ( mApp->hPresentElapsedSeconds - mLastUpdate > 60.0f )
                Off();
        }
        else if ( mIndex == 53 && mPLAY->mWorldInfo.mZone200TypeState == 3 )
        {
            Off();
        }
    }
}

BOOL CBOXUI::DrawForRollover( int mX, int mY )
{
    return mActive;
}

#pragma endregion CBOXUI
