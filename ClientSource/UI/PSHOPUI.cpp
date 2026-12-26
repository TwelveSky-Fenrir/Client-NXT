#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#include "mapcheck.h"

#pragma region PSHOPUI


#define PShopToInv() { \
    mMYINFO->mUseAvatar.aInventory[mPSHOP.mItemInfo[index01][index02][5]][mPSHOP.mItemInfo[index01][index02][6]][0] = mPSHOP.mItemInfo[index01][index02][0]; \
    mMYINFO->mUseAvatar.aInventory[mPSHOP.mItemInfo[index01][index02][5]][mPSHOP.mItemInfo[index01][index02][6]][1] = mPSHOP.mItemInfo[index01][index02][7]; \
    mMYINFO->mUseAvatar.aInventory[mPSHOP.mItemInfo[index01][index02][5]][mPSHOP.mItemInfo[index01][index02][6]][2] = mPSHOP.mItemInfo[index01][index02][8]; \
    mMYINFO->mUseAvatar.aInventory[mPSHOP.mItemInfo[index01][index02][5]][mPSHOP.mItemInfo[index01][index02][6]][3] = mPSHOP.mItemInfo[index01][index02][1]; \
    mMYINFO->mUseAvatar.aInventory[mPSHOP.mItemInfo[index01][index02][5]][mPSHOP.mItemInfo[index01][index02][6]][4] = mPSHOP.mItemInfo[index01][index02][2]; \
    mMYINFO->mUseAvatar.aInventory[mPSHOP.mItemInfo[index01][index02][5]][mPSHOP.mItemInfo[index01][index02][6]][5] = mPSHOP.mItemInfo[index01][index02][3]; \
    mMYINFO->mUseAvatar.aInvenSocket[mPSHOP.mItemInfo[index01][index02][5]][mPSHOP.mItemInfo[index01][index02][6]][0] = mPSHOP.mSocketInfo[index01][index02][0]; \
    mMYINFO->mUseAvatar.aInvenSocket[mPSHOP.mItemInfo[index01][index02][5]][mPSHOP.mItemInfo[index01][index02][6]][1] = mPSHOP.mSocketInfo[index01][index02][1]; \
    mMYINFO->mUseAvatar.aInvenSocket[mPSHOP.mItemInfo[index01][index02][5]][mPSHOP.mItemInfo[index01][index02][6]][2] = mPSHOP.mSocketInfo[index01][index02][2]; \
}

#define PShopClear() { \
    mPSHOP.mItemInfo[index01][index02][0] = 0; \
    mPSHOP.mItemInfo[index01][index02][1] = 0; \
    mPSHOP.mItemInfo[index01][index02][2] = 0; \
    mPSHOP.mItemInfo[index01][index02][3] = 0; \
    mPSHOP.mItemInfo[index01][index02][4] = 0; \
    mPSHOP.mItemInfo[index01][index02][5] = -1; \
    mPSHOP.mItemInfo[index01][index02][6] = -1; \
    mPSHOP.mItemInfo[index01][index02][7] = -1; \
    mPSHOP.mItemInfo[index01][index02][8] = -1; \
    mPSHOP.mSocketInfo[index01][index02][0] = 0; \
    mPSHOP.mSocketInfo[index01][index02][1] = 0; \
    mPSHOP.mSocketInfo[index01][index02][2] = 0; \
}

BOOL PSHOPUI::Init( void )
{
    mActive = FALSE;
    mMainModel = emNormal;
    return TRUE;
}

void PSHOPUI::Free( void )
{
}

void PSHOPUI::InitForEnterZone( void )
{
    Init();
}

void PSHOPUI::Set( int tSort, char tAvatarName[MAX_AVATAR_NAME_LENGTH], int tUniqueNumber )
{
    int index01, index02;

    if ( mUTIL->CheckInfiniteBattleZone() )
    {
        mBASICUI->Insert1(1352);
        return;
    }
    if (mMainModel != emNormal)
        return;

    switch (tSort)
    {
    case 1:
        
        #ifndef PPSHOP_V2
        if ( CheckPossiblePShopRegion(mMYINFO->mUseAvatar.aTribe, mMYINFO->mPresentZoneNumber, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) )
        {
            mBASICUI->Insert1(582);
            return;
        }
        #else

        if ( mMYINFO->mPresentZoneNumber != 37 || !CheckPossiblePShopRegion(mMYINFO->mUseAvatar.aTribe, mMYINFO->mPresentZoneNumber, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) )
        {
            mBASICUI->Insert1(582);
            return;
        }
        #endif

        if (mMYINFO->mCheckSendActionPacket || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort != 1)
        {
            mBASICUI->Insert1(120);
            return;
        }
        mUI->OffAllSubUI(1);
        mActive = 1;
        for (index01 = 0; index01 < 7; index01++)
            bIsClick[index01] = 0;
        mStallType = 1;
        strcpy(mAvatarName, tAvatarName);
        strcpy(mPSHOP.mName, aEmptyChar);
        for (index01 = 0; index01 < MAX_PSHOP_PAGE_NUM; index01++)
        {
            for (index02 = 0; index02 < MAX_PSHOP_SLOT_NUM; index02++)
            {
                PShopClear();
            }
        }
        mCurPage = 0;
        mEDITBOX->SetStringAndFocusA(EDIT14_PSHOP_NAME, aEmptyChar);
        mINVENUI->Set();
        break;
    case 2:
        mUI->OffAllSubUI(1);
        mActive = 1;
        for (index01 = 0; index01 < 7; index01++)
            bIsClick[index01] = 0;
        mStallType = 3;
        strcpy(mAvatarName, tAvatarName);
        strcpy(mPSHOP.mName, aEmptyChar);
        for (index01 = 0; index01 < MAX_PSHOP_PAGE_NUM; index01++)
        {
            for (index02 = 0; index02 < MAX_PSHOP_SLOT_NUM; index02++)
            {
                PShopClear();
            }
        }
        mCurPage = 0;
        mINVENUI->Set();
        mTRANSFER->T_DEMAND_PSHOP_SEND(mAvatarName);
        break;
    case 3:
    case 4:
    case 5:
        if (tSort == 3)
        {
            if (mMYINFO->mUseAvatar.aProxyShopDate <= 0)
            {
                mBASICUI->Insert1(2015);
                return;
            }

            #ifndef PPSHOP_V2
            if ( !CheckPossibleDeputyPShopRegion(mMYINFO->mUseAvatar.aTribe, mMYINFO->mPresentZoneNumber, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) )
            {
                mBASICUI->Insert1(2089);
                return;
            }
            #else

            if ( mMYINFO->mPresentZoneNumber != 37 || !CheckPossiblePShopRegion(mMYINFO->mUseAvatar.aTribe, mMYINFO->mPresentZoneNumber, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) )
            {
                mBASICUI->Insert1(2089);
                return;
            }

            #endif

            if (mMYINFO->mCheckSendActionPacket || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort != 1)
            {
                mBASICUI->Insert1(120);
                return;
            }
        }
        mUI->OffAllSubUI(1);
        for (index01 = 0; index01 < 7; index01++)
            bIsClick[index01] = 0;
        strcpy(mAvatarName, tAvatarName);
        strcpy(mPSHOP.mName, aEmptyChar);
        for (index01 = 0; index01 < MAX_PSHOP_PAGE_NUM; index01++)
        {
            for (index02 = 0; index02 < MAX_PSHOP_SLOT_NUM; index02++)
            {
                PShopClear();
            }
        }
        mCurPage = 0;
        switch (tSort)
        {
        case 3:
            mTRANSFER->T_GET_DEPUTY_PSHOP_SEND(1, -1, mAvatarName);
            break;
        case 4:
            mTRANSFER->T_GET_DEPUTY_PSHOP_SEND(2, tUniqueNumber, mAvatarName);
            break;
        case 5:
            mTRANSFER->T_GET_DEPUTY_PSHOP_SEND(3, tUniqueNumber, mAvatarName);
            break;
        }
        break;
    }
}

void PSHOPUI::Off( void )
{
    int index01, index02;
    if ( !mActive )
        return;

    mActive = FALSE;
    mMainModel = emNormal;
    switch (mStallType)
    {
    case 1:
        for (index01 = 0; index01 < MAX_PSHOP_PAGE_NUM; index01++)
        {
            for (index02 = 0; index02 < MAX_PSHOP_SLOT_NUM; index02++)
            {
                if (mPSHOP.mItemInfo[index01][index02][0] >= 1)
                {
                    PShopToInv();
                }
            }
        }
        mEDITBOX->SetMatch(EDIT14_PSHOP_NAME, 0);
        break;
    case 2:
        for (index01 = 0; index01 < MAX_PSHOP_PAGE_NUM; index01++)
        {
            for (index02 = 0; index02 < MAX_PSHOP_SLOT_NUM; index02++)
            {
                if (mPSHOP.mItemInfo[index01][index02][0] >= 1)
                {
                    PShopToInv();
                }
            }
        }
        mTRANSFER->T_END_PSHOP_SEND(1);
        break;
    case 4:
        for (index01 = 0; index01 < MAX_PSHOP_PAGE_NUM; index01++)
        {
            for (index02 = 0; index02 < MAX_PSHOP_SLOT_NUM; index02++)
            {
                if (mPSHOP.mItemInfo[index01][index02][0] >= 1)
                {
                    PShopToInv();
                }
            }
        }
        mEDITBOX->SetMatch(EDIT14_PSHOP_NAME, 0);
        break;
    case 5:
        for (index01 = 0; index01 < MAX_PSHOP_PAGE_NUM; index01++)
        {
            for (index02 = 0; index02 < MAX_PSHOP_SLOT_NUM; index02++)
            {
                if (mPSHOP.mItemInfo[index01][index02][0] <= 0 || mPSHOP.mItemInfo[index01][index02][6] <= -1)
                {
                    PShopClear();
                }
                else
                {
                    PShopToInv();
                }
            }
        }
        mEDITBOX->SetMatch(EDIT14_PSHOP_NAME, 0);
        break;
    case 6:
    case 7:
        for (index01 = 0; index01 < MAX_PSHOP_PAGE_NUM; index01++)
        {
            for (index02 = 0; index02 < MAX_PSHOP_SLOT_NUM; index02++)
            {
                PShopClear();
            }
        }
        break;
    }
}

BOOL PSHOPUI::LBUTTONDOWN( int mX, int mY )
{
    BOOL result = FALSE;
    int tIndex;

    if ( !mActive )
        return 0;

    mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
    uX = uX + 23 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[669]);

    switch ( mStallType )
    {
        case 1:
            if ( mINVENUI->LBUTTONDOWN( mX, mY ) )
                return TRUE;
            if ( mEDITBOX->IsIn( TRUE, EDIT14_PSHOP_NAME, mX, mY ) )
                return TRUE;
            tIndex = GetPShopIndex1( mX, mY, -1 );
            if ( tIndex == -1 )
            {
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY) )
                    goto LABEL_90;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2006], uX + 21, uY + 411, mX, mY) )
                    goto LABEL_92;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2007], uX + 119, uY + 411, mX, mY) )
                    goto LABEL_94;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[670], uX + 167, uY + 411, mX, mY) )
                {
                    GSOUND::PlayClick();
                    bIsClick[3] = 1;
                }
            }
            else
            {
                GSOUND::PlayClick();
                mCHOICEUI->Set( 18, mCurPage, tIndex, mPSHOP.mItemInfo[mCurPage][tIndex][0], mPSHOP.mItemInfo[mCurPage][tIndex][7], mPSHOP.mItemInfo[mCurPage][tIndex][8], mPSHOP.mItemInfo[mCurPage][tIndex][1], mPSHOP.mItemInfo[mCurPage][tIndex][2], mPSHOP.mItemInfo[mCurPage][tIndex][3], 0, mPSHOP.mItemInfo[mCurPage][tIndex][5], mPSHOP.mItemInfo[mCurPage][tIndex][6]);
            }
            return TRUE;
        case 2:
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY) )
                goto LABEL_90;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2006], uX + 21, uY + 411, mX, mY) )
                goto LABEL_92;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2007], uX + 119, uY + 411, mX, mY) )
                goto LABEL_94;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[673], uX + 167, uY + 411, mX, mY) )
            {
                GSOUND::PlayClick();
                bIsClick[3] = 1;
            }
            return TRUE;
        case 3:
            if ( mINVENUI->LBUTTONDOWN( mX, mY ) )
            {
                result = 1;
            }
            else
            {
                tIndex = GetPShopIndex1( mX, mY, -1 );
                if ( tIndex == -1 )
                {
                    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY) )
                        goto LABEL_90;
                    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2006], uX + 21, uY + 411, mX, mY) )
                        goto LABEL_92;
                    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2007], uX + 119, uY + 411, mX, mY) )
                    {
                        GSOUND::PlayClick();
                        bIsClick[2] = 1;
                    }
                    result = 1;
                }
                else
                {
                    GSOUND::PlayClick();
                    mCHOICEUI->Set( 19, mCurPage, tIndex, mPSHOP.mItemInfo[mCurPage][tIndex][0], mPSHOP.mItemInfo[mCurPage][tIndex][7], mPSHOP.mItemInfo[mCurPage][tIndex][8], mPSHOP.mItemInfo[mCurPage][tIndex][1], mPSHOP.mItemInfo[mCurPage][tIndex][2], mPSHOP.mItemInfo[mCurPage][tIndex][3], 0, mPSHOP.mItemInfo[mCurPage][tIndex][5], mPSHOP.mItemInfo[mCurPage][tIndex][6]);
                    result = 1;
                }
            }
            break;
        case 4:
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[28], uX + 107, uY + 69 * mCurIndex + 65, mX, mY) )
            {
                GSOUND::PlayClick();
                if ( atoi(mInputPriceStr) >= 1 )
                    mPSHOP.mItemInfo[mCurPage][mCurIndex][4] = atoi(mInputPriceStr);
                else
                    mPSHOP.mItemInfo[mCurPage][mCurIndex][4] = 1;
                if ( mMainModel )
                    mStallType = 5;
                else
                    mStallType = 1;
                result = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[306], uX + 149, uY + 69 * mCurIndex + 65, mX, mY) )
            {
                GSOUND::PlayClick();
                mPSHOP.mItemInfo[mCurPage][mCurIndex][4] = 1;
                if ( mMainModel )
                    mStallType = 5;
                else
                    mStallType = 1;
                result = 1;
            }
            else
            {
                result = 1;
            }
            break;
        case 5:
            if ( pMode == 2 )
            {
                if ( mINVENUI->LBUTTONDOWN( mX, mY ) )
                    return 1;
            }
            else if ( mINVENUI->mActive )
            {
                mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2402], uX + 30, uY + 173, mX, mY) && mINVENUI->uIndex == 1 )
                {
                    GSOUND::PlayClick();
                    mINVENUI->uIndex = 0;
                }
                if ( mMYINFO->mUseAvatar.aInventoryDate > 0 && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2403], uX + 80, uY + 173, mX, mY) && !mINVENUI->uIndex )
                {
                    GSOUND::PlayClick();
                    mINVENUI->uIndex = 1;
                }
            }
            if ( mEDITBOX->IsIn( TRUE, EDIT14_PSHOP_NAME, mX, mY ) )
            {
                result = 1;
            }
            else if ( pMode != 1 || (tIndex = GetPShopIndex1( mX, mY, -1 ), tIndex == -1) )
            {
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY) )
                    goto LABEL_90;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2006], uX + 9, uY + 411, mX, mY) )
                    goto LABEL_92;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2007], uX + 97, uY + 411, mX, mY) )
                    goto LABEL_94;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[670], uX + 175, uY + 411, mX, mY) )
                {
                    GSOUND::PlayClick();
                    bIsClick[3] = 1;
                    result = 1;
                }
                else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3491], uX + 119, uY + 411, mX, mY) )
                {
                    GSOUND::PlayClick();
                    bIsClick[4] = 1;
                    result = 1;
                }
                else if ( pMode == 1 && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3517], uX, uY - 17, mX, mY) )
                {
                    GSOUND::PlayClick();
                    bIsClick[5] = 1;
                    result = 1;
                }
                else if ( pMode == 2 && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3520], uX + 126, uY - 17, mX, mY) )
                {
                    GSOUND::PlayClick();
                    bIsClick[6] = 1;
                    result = 1;
                }
                else
                {
                    result = 1;
                }
            }
            else
            {
                GSOUND::PlayClick();
                mCHOICEUI->Set( 27, mCurPage, tIndex, mPSHOP.mItemInfo[mCurPage][tIndex][0], mPSHOP.mItemInfo[mCurPage][tIndex][7], mPSHOP.mItemInfo[mCurPage][tIndex][8], mPSHOP.mItemInfo[mCurPage][tIndex][1], mPSHOP.mItemInfo[mCurPage][tIndex][2], mPSHOP.mItemInfo[mCurPage][tIndex][3], 0, mPSHOP.mItemInfo[mCurPage][tIndex][5], mPSHOP.mItemInfo[mCurPage][tIndex][6]);
                result = 1;
            }
            break;
        case 6:
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY) )
                goto LABEL_90;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2006], uX + 9, uY + 411, mX, mY) )
                goto LABEL_92;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2007], uX + 97, uY + 411, mX, mY) )
            {
                LABEL_94:
                GSOUND::PlayClick();
                bIsClick[2] = 1;
                result = 1;
            }
            else
            {
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[673], uX + 175, uY + 411, mX, mY) )
                {
                    GSOUND::PlayClick();
                    bIsClick[3] = 1;
                }
                result = 1;
            }
            break;
        case 7:
            if ( mINVENUI->LBUTTONDOWN( mX, mY ) )
            {
                result = 1;
            }
            else
            {
                tIndex = GetPShopIndex1( mX, mY, -1 );
                if ( tIndex == -1 )
                {
                    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY) )
                    {
                        LABEL_90:
                        GSOUND::PlayClick();
                        bIsClick[0] = 1;
                        result = 1;
                    }
                    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2006], uX + 9, uY + 411, mX, mY) )
                    {
                        LABEL_92:
                        GSOUND::PlayClick();
                        bIsClick[1] = 1;
                        result = 1;
                    }
                    else
                    {
                        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2007], uX + 97, uY + 411, mX, mY) )
                        {
                            GSOUND::PlayClick();
                            bIsClick[2] = 1;
                        }
                        result = 1;
                    }
                }
                else
                {
                    GSOUND::PlayClick();
                    mCHOICEUI->Set( 28, mCurPage, tIndex, mPSHOP.mItemInfo[mCurPage][tIndex][0], mPSHOP.mItemInfo[mCurPage][tIndex][7], mPSHOP.mItemInfo[mCurPage][tIndex][8], mPSHOP.mItemInfo[mCurPage][tIndex][1], mPSHOP.mItemInfo[mCurPage][tIndex][2], mPSHOP.mItemInfo[mCurPage][tIndex][3], 0, mPSHOP.mItemInfo[mCurPage][tIndex][5], mPSHOP.mItemInfo[mCurPage][tIndex][6]);
                    result = 1;
                }
            }
            break;
        default:
            result = 1;
            break;
    }
    return result;
}

BOOL PSHOPUI::LBUTTONUP( int mX, int mY )
{
    BOOL result;
    int i;
    int k;
    int j;
    int l;

    if ( !mActive )
        return 0;

    mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
    uX = uX + 23 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[669]);

    switch ( mStallType )
    {
        case 1:
            if ( mINVENUI->LBUTTONUP( mX, mY ) )
                return 1;
            if ( bIsClick[0] )
            {
                bIsClick[0] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY) )
                {
                    mINVENUI->Off();
                    Off();
                }
                result = 1;
            }
            else if ( bIsClick[1] )
            {
                bIsClick[1] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2006], uX + 21, uY + 411, mX, mY) )
                {
                    if ( --mCurPage < 0 )
                        mCurPage = 0;
                    result = 1;
                }
                else
                {
                    result = 1;
                }
            }
            else if ( bIsClick[2] )
            {
                bIsClick[2] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2007], uX + 119, uY + 411, mX, mY) )
                {
                    if ( ++mCurPage > 4 )
                        mCurPage = 4;
                    result = 1;
                }
                else
                {
                    result = 1;
                }
            }
            else if ( bIsClick[3] )
            {
                bIsClick[3] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[670], uX + 167, uY + 411, mX, mY) )
                {
                    mEDITBOX->GetStringA( EDIT14_PSHOP_NAME, mPSHOP.mName, MAX_PSHOP_NAME_LENGTH );
                    if ( !strcmp(mPSHOP.mName, aEmptyChar) )
                        goto LABEL_26;
                    for ( i = 0; i < MAX_PSHOP_PAGE_NUM; ++i )
                    {
                        for ( j = 0; j < MAX_PSHOP_SLOT_NUM && mPSHOP.mItemInfo[i][j][0] <= 0; ++j )
                            ;
                        if ( j < MAX_PSHOP_SLOT_NUM )
                            break;
                    }
                    if ( i == MAX_PSHOP_PAGE_NUM )
                        goto LABEL_36;
                    if ( mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket )
                    {
                        result = 1;
                    }
                    else
                    {
                        mTRANSFER->T_START_PSHOP_SEND(1, &mPSHOP);
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                        result = 1;
                    }
                }
                else
                {
                    result = 1;
                }
            }
            else
            {
                result = 1;
            }
            return result;
        case 2:
            if ( bIsClick[0] )
            {
                bIsClick[0] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY) )
                    Off();
                result = 1;
            }
            else if ( bIsClick[1] )
            {
                bIsClick[1] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2006], uX + 21, uY + 411, mX, mY) )
                {
                    if ( --mCurPage < 0 )
                        mCurPage = 0;
                    result = 1;
                }
                else
                {
                    result = 1;
                }
            }
            else if ( bIsClick[2] )
            {
                bIsClick[2] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2007], uX + 119, uY + 411, mX, mY) )
                {
                    if ( ++mCurPage > 4 )
                        mCurPage = 4;
                    result = 1;
                }
                else
                {
                    result = 1;
                }
            }
            else if ( bIsClick[3] )
            {
                bIsClick[3] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[673], uX + 167, uY + 411, mX, mY) )
                   mTRANSFER->T_END_PSHOP_SEND(1);
                result = 1;
            }
            else
            {
                result = 1;
            }
            return result;
        case 3:
            if ( mINVENUI->LBUTTONUP( mX, mY ) )
                return 1;
            if ( bIsClick[0] )
            {
                bIsClick[0] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY) )
                {
                    mINVENUI->Off();
                    Off();
                }
                result = 1;
            }
            else if ( bIsClick[1] )
            {
                bIsClick[1] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2006], uX + 21, uY + 411, mX, mY) )
                {
                    if ( --mCurPage < 0 )
                        mCurPage = 0;
                    result = 1;
                }
                else
                {
                    result = 1;
                }
            }
            else if ( bIsClick[2] )
            {
                bIsClick[2] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2007], uX + 119, uY + 411, mX, mY) )
                {
                    if ( ++mCurPage > 4 )
                        mCurPage = 4;
                    result = 1;
                }
                else
                {
                    result = 1;
                }
            }
            else
            {
                result = 1;
            }
            return result;
        case 4:
            return 1;
        case 5:
            if ( mINVENUI->LBUTTONUP( mX, mY ) )
                return 1;
            if ( bIsClick[0] )
            {
                bIsClick[0] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY) )
                {
                    mINVENUI->Off();
                    Off();
                }
                result = 1;
            }
            else if ( bIsClick[1] )
            {
                bIsClick[1] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2006], uX + 9, uY + 411, mX, mY) )
                {
                    if ( --mCurPage < 0 )
                        mCurPage = 0;
                    result = 1;
                }
                else
                {
                    result = 1;
                }
            }
            else if ( bIsClick[2] )
            {
                bIsClick[2] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2007], uX + 97, uY + 411, mX, mY) )
                {
                    if ( ++mCurPage > 4 )
                        mCurPage = 4;
                    result = 1;
                }
                else
                {
                    result = 1;
                }
            }
            else if ( bIsClick[3] )
            {
                bIsClick[3] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[670], uX + 175, uY + 411, mX, mY) )
                {
                    mEDITBOX->GetStringA( EDIT14_PSHOP_NAME, mPSHOP.mName, MAX_PSHOP_NAME_LENGTH );
                    if ( !strcmp(mPSHOP.mName, aEmptyChar) )
                    {
                        LABEL_26:
                        mBASICUI->Insert1(591);
                        result = 1;
                    }
                    else
                    {
                        for ( k = 0; k < MAX_PSHOP_PAGE_NUM; ++k )
                        {
                            for ( l = 0; l < MAX_PSHOP_SLOT_NUM && mPSHOP.mItemInfo[k][l][0] <= 0; ++l )
                                ;
                            if ( l < MAX_PSHOP_SLOT_NUM )
                                break;
                        }
                        if ( k == MAX_PSHOP_PAGE_NUM )
                        {
                            LABEL_36:
                            mBASICUI->Insert1(592);
                            result = 1;
                        }
                        else if ( mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket )
                        {
                            result = 1;
                        }
                        else
                        {
                            mTRANSFER->T_START_PSHOP_SEND(2, &mPSHOP);
                            mMYINFO->mCheckSendItemPacket = 1;
                            mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                            result = 1;
                        }
                    }
                }
                else
                {
                    result = 1;
                }
            }
            else
            {
                if ( bIsClick[4] )
                {
                    bIsClick[4] = 0;
                    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3492], uX + 119, uY + 411, mX, mY) )
                        return 1;
                    if ( mMoney <= 0 && mBigMoney <= 0 )
                    {
                        mBASICUI->Insert1(2052);
                        return 1;
                    }
                   mTRANSFER->T_SET_DEPUTY_PSHOP_MONEY_SEND(mMoney, mBigMoney);
                    mMYINFO->mCheckSendItemPacket = 1;
                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                }
                if ( bIsClick[5] )
                {
                    bIsClick[5] = 0;
                    pMode = 2;
                    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3517], uX, uY - 17, mX, mY) )
                        return 1;
                    DeputyPShopSubReset();
                }
                if ( bIsClick[6] )
                {
                    bIsClick[6] = 0;
                    pMode = 1;
                    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3520], uX + 126, uY - 17, mX, mY) )
                        return 1;
                    DeputyPShopSubReset();
                }
                result = 1;
            }
            return result;
        case 6:
            if ( bIsClick[0] )
            {
                bIsClick[0] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY) )
                    Off();
                result = 1;
            }
            else if ( bIsClick[1] )
            {
                bIsClick[1] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2006], uX + 9, uY + 411, mX, mY) )
                {
                    if ( --mCurPage < 0 )
                        mCurPage = 0;
                    result = 1;
                }
                else
                {
                    result = 1;
                }
            }
            else if ( bIsClick[2] )
            {
                bIsClick[2] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2007], uX + 97, uY + 411, mX, mY) )
                {
                    if ( ++mCurPage > 4 )
                        mCurPage = 4;
                    result = 1;
                }
                else
                {
                    result = 1;
                }
            }
            else if ( bIsClick[3] )
            {
                bIsClick[3] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[673], uX + 175, uY + 411, mX, mY) )
                   mTRANSFER->T_END_PSHOP_SEND(2);
                result = 1;
            }
            else
            {
                result = 1;
            }
            return result;
        case 7:
            if ( mINVENUI->LBUTTONUP( mX, mY ) )
                return 1;
            if ( bIsClick[0] )
            {
                bIsClick[0] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY) )
                {
                    mINVENUI->Off();
                    Off();
                }
                result = 1;
            }
            else if ( bIsClick[1] )
            {
                bIsClick[1] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2006], uX + 9, uY + 411, mX, mY) )
                {
                    if ( --mCurPage < 0 )
                        mCurPage = 0;
                    result = 1;
                }
                else
                {
                    result = 1;
                }
            }
            else if ( bIsClick[2] )
            {
                bIsClick[2] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2007], uX + 97, uY + 411, mX, mY) )
                {
                    if ( ++mCurPage > 4 )
                        mCurPage = 4;
                    result = 1;
                }
                else
                {
                    result = 1;
                }
            }
            else
            {
                result = 1;
            }
            return result;
        default:
            return 1;
    }
}

BOOL PSHOPUI::RBUTTONDOWN( int mX, int mY )
{
    return mActive;
}

BOOL PSHOPUI::RBUTTONUP( int mX, int mY )
{
    return mActive;
}

BOOL PSHOPUI::KEYBOARD( void )
{
    BOOL result;
    DWORD i, j;
    char v6;

    if ( mActive )
    {
        if ( mStallType == 4 && mEDITBOX->mDataIndex == EDIT00_MAIN_HWND )
        {
            for ( i = 0; i < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[i].dwData & 0x80) == 0; ++i )
                ;
            if (i == mGXD->mKeyboardBufferedDataNum)
                return TRUE;

            switch (mGXD->mKeyboardBufferedData[i].dwOfs)
            {
            case DIK_1:
            case DIK_NUMPAD1:
                v6 = '1';
                break;
            case DIK_2:
            case DIK_NUMPAD2:
                v6 = '2';
                break;
            case DIK_3:
            case DIK_NUMPAD3:
                v6 = '3';
                break;
            case DIK_4:
            case DIK_NUMPAD4:
                v6 = '4';
                break;
            case DIK_5:
            case DIK_NUMPAD5:
                v6 = '5';
                break;
            case DIK_6:
            case DIK_NUMPAD6:
                v6 = '6';
                break;
            case DIK_7:
            case DIK_NUMPAD7:
                v6 = '7';
                break;
            case DIK_8:
            case DIK_NUMPAD8:
                v6 = '8';
                break;
            case DIK_9:
            case DIK_NUMPAD9:
                v6 = '9';
                break;
            case DIK_0:
            case DIK_NUMPAD0:
                if (!mInputPriceCount)
                    return TRUE;

                v6 = '0';
                break;
            case DIK_BACK:
                if (mInputPriceCount)
                    mInputPriceStr[--mInputPriceCount] = 0;
                return TRUE;;
            default:
                return TRUE;
            }
            if (mInputPriceCount != 9)
            {
                mInputPriceStr[mInputPriceCount++] = v6;
                mInputPriceStr[mInputPriceCount] = 0;
            }
        }
        return TRUE;
    }
    else if ( mMAIN->mMainMode == 6 && mMAIN->mSubMode == 4 )
    {
        for ( j = 0; j < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[j].dwData & 0x80) == 0; ++j )
            ;
        if ( j == mGXD->mKeyboardBufferedDataNum )
        {
            result = 0;
        }
        else if ( mGXD->mKeyboardBufferedData[j].dwOfs == DIK_T )
        {
            if ( mMAIN->mWorldIndex == 40 && mMYINFO->mUseAvatar.aLevel1 < 113 )
            {
                mBASICUI->Insert1(1921);
                result = 1;
            }
            else
            {
                Set(1, mMYINFO->mUseAvatar.aName, -1);
                result = 1;
            }
        }
        else
        {
            result = 0;
        }
    }
    else
    {
        result = 0;
    }
    return result;
}

char pshopName[200] = {0,};
void PSHOPUI::Draw( int mX, int mY )
{
    ITEM_INFO *v46;
    int v47;
    int tMoneyColor;
    char tString[1000];
    int i;
    char tMoneyString[256];
    int a1;
    int tPosX, tPosY;

    if (!mActive)
        return;


    if (mMainModel)
    {
        if (mStallType == 5)
            v47 = 3490;
        else
            v47 = 3505;
    }
    else
    {
        v47 = 669;
    }
    mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
    uX = uX + 23 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[669]);
    mPOINTER->Set(0);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[v47], uX, uY);

    switch ( mStallType )
    {
    case 1:
        mEDITBOX->GetStringA( EDIT14_PSHOP_NAME, mPSHOP.mName, MAX_PSHOP_NAME_LENGTH );
        mUTIL->DrawFont2D(mPSHOP.mName, uX + 45, uY + 12, 1);

        if ( mEDITBOX->mDataIndex == EDIT14_PSHOP_NAME )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], uX + mUTIL->ReturnStringLength(mPSHOP.mName) + 46, (uY + 12));

        break;

    case 2://pshop self
    case 3://pshop other
        mUTIL->DrawFont2D(mPSHOP.mName, uX + 45, uY + 12, 1);
        break;

    case 6://proxy shop self
    case 7://proxy shop other
        sprintf(pshopName, "%s %s", mPSHOP.mName, mMESSAGE->Return(2053));
        mUTIL->DrawFont2D(pshopName, uX + 45, uY + 12, 1);
        break;

    case 4://input price
        mEDITBOX->GetStringA( EDIT14_PSHOP_NAME, mPSHOP.mName, MAX_PSHOP_NAME_LENGTH );
        mUTIL->DrawFont2D(mPSHOP.mName, uX + 45, uY + 12, 1);

        if ( mEDITBOX->mDataIndex == EDIT14_PSHOP_NAME )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], uX + mUTIL->ReturnStringLength(mPSHOP.mName) + 46, (uY + 12));

        break;

    case 5://set proxy shop name
        GetWindowTextA(mEDITBOX->mDATA[13], mPSHOP.mName, MAX_PSHOP_NAME_LENGTH);
        mUTIL->DrawFont2D(mPSHOP.mName, uX + 45, uY + 12, 1);

        if ( mEDITBOX->mDataIndex == EDIT14_PSHOP_NAME )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], uX + mUTIL->ReturnStringLength(mPSHOP.mName) + 46, (uY + 12));

        mUTIL->ChangeMoneyToString( mBigMoney, tString, &tMoneyColor );
        mUTIL->DrawFont2D( tString, uX + 93, uY + 439, tMoneyColor);
        mUTIL->ChangeMoneyToString(mMoney, tString, &tMoneyColor);
        mUTIL->DrawFont2D( tString, uX + 149, uY + 439, tMoneyColor );
        break;

    }

    for (i = 0; i < MAX_PSHOP_SLOT_NUM; i++)
    {
        if (mPSHOP.mItemInfo[mCurPage][i][0] >= 1)
        {
            v46 = mITEM->Search(mPSHOP.mItemInfo[mCurPage][i][0]);
            if (!v46)
                continue;

            if (v46->iSort == 2 || v46->iSort == 7 || v46->iSort == 11)
                Img2::Display(v46->iDataNumber2D - 1, uX + 41, uY + 69 * i + 67);
            else
                Img2::Display(v46->iDataNumber2D - 1, uX + 28, uY + 69 * i + 54);

            switch (v46->iSort)
            {
            case 2:
                if (mPSHOP.mItemInfo[mCurPage][i][1] > 0)
                {
                    sprintf(tString, "%d", mPSHOP.mItemInfo[mCurPage][i][1]);
                    mUTIL->DrawFont2D(tString, uX + 55, uY + 69 * i + 81, 1);
                }
                break;
            #ifdef USE_MATS_999
            case 99:
                if (mPSHOP.mItemInfo[mCurPage][i][1] > 0)
                {
                    sprintf(tString, "%d", mPSHOP.mItemInfo[mCurPage][i][1]);
                    mUTIL->DrawFont2D(tString, uX + 44, uY + 69 * i + 81 + 6, 1);
                }
                break;
            #endif
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 21:
            case 22:
            case 28:
            case 29:
            case 31:
            case 32:
                if (!mINVENUI->CheckPossibleEquipItem(v46, -1))
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[304], uX + 28, uY + 69 * i + 54);
                break;
            }

            switch (v46->iEquipInfo[0])
            {
            case 1:
            case 2:
            case 3:
            case 4:
                strcpy(tString, mMESSAGE->Return(584 + v46->iEquipInfo[0]));
                break;
            }
            tPosX = uX + 144;
            tPosY = uY + 69 * i + 73;
            mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, (uY + 69 * i + 57), 1);
            strcpy(tString, v46->iName);
            switch (v46->iType)
            {
            case 1:
                mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);
                break;
            case 2:
                mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 24);
                break;
            case 3:
                mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 3);
                break;
            case 4:
                mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 25);
                break;
            }
            mUTIL->ChangeMoneyToString(mPSHOP.mItemInfo[mCurPage][i][4], tMoneyString, &tMoneyColor);
            sprintf(tString, "%s%s", tMoneyString, mMESSAGE->Return(589));
            mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, (uY + 69 * i + 89), tMoneyColor);
        }
    }

    if (mMainModel)
    {
        sprintf(tString, "%d / %d", mCurPage + 1, 5);
        tPosY = uY + 414;
        tPosX = uX + 60;
    }
    else
    {
        sprintf(tString, "%d / %d", mCurPage + 1, 5);
        tPosY = uY + 414;
        tPosX = uX + 79;
    }
    mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);

    switch (mStallType)
    {
    case 1:
        if (bIsClick[0])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
        if (bIsClick[1])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2006], uX + 21, uY + 411);
        if (bIsClick[2])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2007], uX + 119, uY + 411);
        if (bIsClick[3])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[672], uX + 167, uY + 411);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[670], uX + 167, uY + 411, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[671], uX + 167, uY + 411);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[670], uX + 167, uY + 411);
        }
        break;
    case 2:
        if (bIsClick[0])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
        if (bIsClick[1])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2006], uX + 21, uY + 411);
        if (bIsClick[2])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2007], uX + 119, uY + 411);
        if (bIsClick[3])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[675], uX + 167, uY + 411);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[673], uX + 167, uY + 411, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[674], uX + 167, uY + 411);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[673], uX + 167, uY + 411);
        }
        break;
    case 3:
        if (bIsClick[0])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
        if (bIsClick[1])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2006], uX + 21, uY + 411);
        if (bIsClick[2])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2007], uX + 119, uY + 411);
        break;
    case 4:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[305], uX + 92, uY + 69 * mCurIndex + 25);
        if (mInputPriceCount > 0)
        {
            a1 = atoi(mInputPriceStr);
            mUTIL->ChangeMoneyToString(a1, tString, &tMoneyColor);
            mUTIL->DrawFont2D(tString, uX + 175 - mUTIL->ReturnStringLength(tString), (uY + 69 * mCurIndex + 35), tMoneyColor);
        }
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], uX + 176, uY + 69 * mCurIndex + 35);
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[28], uX + 107, uY + 69 * mCurIndex + 65, mX, mY))
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[28], uX + 107, uY + 69 * mCurIndex + 65);
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[306], uX + 149, uY + 69 * mCurIndex + 65, mX, mY))
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[306], uX + 149, uY + 69 * mCurIndex + 65);
        break;
    case 5:
        if (bIsClick[0])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
        if (bIsClick[1])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2006], uX + 9, uY + 411);
        if (bIsClick[2])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2007], uX + 97, uY + 411);
        if (bIsClick[3])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[672], uX + 175, uY + 411);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[670], uX + 175, uY + 411, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[671], uX + 175, uY + 411);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[670], uX + 175, uY + 411);
        }
        if (bIsClick[4])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3493], uX + 119, uY + 411);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3491], uX + 119, uY + 411, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3492], uX + 119, uY + 411);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3491], uX + 119, uY + 411);
        }
        if (pMode != 2 || bIsClick[5])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3519], uX, uY - 17);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3517], uX, uY - 17, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3518], uX, uY - 17);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3517], uX, uY - 17);
        }
        if (pMode != 1 || bIsClick[6])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3522], uX + 126, uY - 17);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3520], uX + 126, uY - 17, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3521], uX + 126, uY - 17);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3520], uX + 126, uY - 17);
        }
        break;
    case 6:
        if (bIsClick[0])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
        if (bIsClick[1])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2006], uX + 9, uY + 411);
        if (bIsClick[2])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2007], uX + 97, uY + 411);
        if (bIsClick[3])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[675], uX + 175, uY + 411);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[673], uX + 175, uY + 411, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[674], uX + 175, uY + 411);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[673], uX + 175, uY + 411);
        }
        break;
    case 7:
        if (bIsClick[0])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
        if (bIsClick[1])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2006], uX + 9, uY + 411);
        if (bIsClick[2])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2007], uX + 97, uY + 411);
        break;
    }
}

BOOL PSHOPUI::DrawForRollover( int mX, int mY )
{
    BOOL result;
    int tIndex;

    if ( !mActive )
        return 0;
    switch ( mStallType )
    {
        case 1:
        case 5:
            if ( mINVENUI->DrawForRollover( mX, mY ) )
            {
                result = 1;
            }
            else
            {
                tIndex = GetPShopIndex1( mX, mY, -1 );
                if ( tIndex != -1 )
                    mINVENUI->IsFindItem( mX, mY, mPSHOP.mItemInfo[mCurPage][tIndex][0], mPSHOP.mItemInfo[mCurPage][tIndex][1], mPSHOP.mItemInfo[mCurPage][tIndex][2], 1, mPSHOP.mSocketInfo[mCurPage][tIndex][0], mPSHOP.mSocketInfo[mCurPage][tIndex][1], mPSHOP.mSocketInfo[mCurPage][tIndex][2], 0, 0, 0, 0, 0, 0);
                result = 1;
            }
            break;
        case 2:
        case 6:
            tIndex = GetPShopIndex1( mX, mY, -1 );
            if ( tIndex != -1 )
                mINVENUI->IsFindItem( mX, mY, mPSHOP.mItemInfo[mCurPage][tIndex][0], mPSHOP.mItemInfo[mCurPage][tIndex][1], mPSHOP.mItemInfo[mCurPage][tIndex][2], 1, mPSHOP.mSocketInfo[mCurPage][tIndex][0], mPSHOP.mSocketInfo[mCurPage][tIndex][1], mPSHOP.mSocketInfo[mCurPage][tIndex][2], 0, 0, 0, 0, 0, 0);
            result = 1;
            break;
        case 3:
        case 7:
            if ( mINVENUI->DrawForRollover( mX, mY ) )
            {
                result = 1;
            }
            else
            {
                tIndex = GetPShopIndex1( mX, mY, -1 );
                if ( tIndex != -1 )
                    mINVENUI->IsFindItem( mX, mY, mPSHOP.mItemInfo[mCurPage][tIndex][0], mPSHOP.mItemInfo[mCurPage][tIndex][1], mPSHOP.mItemInfo[mCurPage][tIndex][2], 1, mPSHOP.mSocketInfo[mCurPage][tIndex][0], mPSHOP.mSocketInfo[mCurPage][tIndex][1], mPSHOP.mSocketInfo[mCurPage][tIndex][2], 0, 0, 0, 0, 0, 0);
                result = 1;
            }
            break;
        case 4:
            result = 1;
            break;
        default:
            result = 1;
            break;
    }
    return result;
}

BOOL PSHOPUI::CheckPossiblePShopRegion( int tTribe, int tZoneNumber, float tCoord[3] )
{
    return ::CheckPossiblePShopRegion( tTribe, tZoneNumber, tCoord );
}

BOOL PSHOPUI::CheckPossibleDeputyPShopRegion( int tTribe, int tZoneNumber, float tCoord[3] )
{
    return ::CheckPossibleDeputyPShopRegion( tTribe, tZoneNumber, tCoord );
}

void PSHOPUI::InitForInputPrice( int tInputIndex )
{
    mEDITBOX->Set(EDIT00_MAIN_HWND);
    mStallType = 4;
    mCurIndex = tInputIndex;
    mInputPriceCount = 0;
    mInputPriceStr[mInputPriceCount] = 0;
}

int PSHOPUI::GetPShopIndex1( int mX, int mY, int pSellIndex )
{
    int i;

    if ( !mActive )
        return -1;
    mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
    uX = uX + 23 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[669]);
    for ( i = 0; i < MAX_PSHOP_SLOT_NUM && (i == pSellIndex || mX < uX + 28 || mX > uX + 78 || mY < uY + 69 * i + 54 || mY > uY + 69 * i + 104); ++i )
        ;
    if ( i == MAX_PSHOP_SLOT_NUM )
        return -1;
    if ( mPSHOP.mItemInfo[mCurPage][i][0] <= 0 )
        return -1;
    return i;
}

int PSHOPUI::GetPShopIndex2( int mX, int mY, int pSellIndex )
{
    int i;

    if ( !mActive )
        return -1;
    mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
    uX = uX + 23 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[669]);
    for ( i = 0; i < MAX_PSHOP_SLOT_NUM  && (i == pSellIndex || mX < uX + 28 || mX > uX + 78 || mY < uY + 69 * i + 54 || mY > uY + 69 * i + 104); ++i )
        ;
    if ( i == MAX_PSHOP_SLOT_NUM )
        return -1;
    if ( mPSHOP.mItemInfo[mCurPage][i][0] >= 1 )
        return -1;
    return i;
}

int PSHOPUI::PutPShop1( int mX, int mY, int iIndex, int tQuantity, int pSellIndex )
{
    if ( !mActive )
        return -1;
    if ( mStallType != 1 && mStallType != 5 )
        return -1;
    if ( GetPShopIndex1( mX, mY, pSellIndex ) == -1 )
        return GetPShopIndex2( mX, mY, pSellIndex );
    return -1;
}

void PSHOPUI::DeputyPShopSubReset( void )
{
    int index01;
    int index02;

    AVATAR_INFO* avt = &mMYINFO->mUseAvatar;
    for ( index01 = 0; index01 < MAX_PSHOP_PAGE_NUM; index01++ )
    {
        for ( index02 = 0; index02 < MAX_PSHOP_SLOT_NUM; index02++ )
        {
            int* pItemInfo = (int*)mPSHOP.mItemInfo[index01][index02];
            if ( pItemInfo[0] > 0 && pItemInfo[6] > -1 )
            {
                int* pSockInfo = (int*)mPSHOP.mSocketInfo[index01][index02];
                avt->aInventory[pItemInfo[5]] [pItemInfo[6]] [0] = pItemInfo[0];
                avt->aInventory[pItemInfo[5]] [pItemInfo[6]] [1] = pItemInfo[7];
                avt->aInventory[pItemInfo[5]] [pItemInfo[6]] [2] = pItemInfo[8];
                avt->aInventory[pItemInfo[5]] [pItemInfo[6]] [3] = pItemInfo[1];
                avt->aInventory[pItemInfo[5]] [pItemInfo[6]] [4] = pItemInfo[2];
                avt->aInventory[pItemInfo[5]] [pItemInfo[6]] [5] = pItemInfo[3];
                avt->aInvenSocket[pItemInfo[5]] [pItemInfo[6]][0] = pSockInfo[0];
                avt->aInvenSocket[pItemInfo[5]] [pItemInfo[6]][1] = pSockInfo[1];
                avt->aInvenSocket[pItemInfo[5]] [pItemInfo[6]][2] = pSockInfo[2];
                pItemInfo[0] = 0;
                pItemInfo[1] = 0;
                pItemInfo[2] = 0;
                pItemInfo[3] = 0;
                pItemInfo[4] = 0;
                pItemInfo[5] = -1;
                pItemInfo[6] = -1;
                pItemInfo[7] = -1;
                pItemInfo[8] = -1;
            }
        }
    }
}

#undef self
#pragma endregion PSHOPUI