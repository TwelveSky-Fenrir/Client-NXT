#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#include "function.h"

#pragma region NPC013
//@params int type(0=equip,1=wing)
#define IMP_RATE_EQUIP  0
#define IMP_RATE_WINGS  1
#ifndef LNW33
#define SAFE_IMPROVE_VALUE  25
#else
#define SAFE_IMPROVE_VALUE  20
#endif
CHANCE_RATIO enchant;
void GetEnchantRate( int type, int tValue, int tEquip, int tMaterial, int tLuck, AVATAR_INFO* avt, int *impValue )
{
    int iValue = 0;
    int iValue2 = 0;
    int tProbability1 = 0;
    int tProbability2 = 0;
    int tNewImprove = 0;
    int tCurrentImprove = tValue;

    enchant.success = 0;
    enchant.failure = 0;
    enchant.destruction = 0;
    *impValue = 0;

    #ifdef USE_ENCHANT_COSTUME_V2

    if ( IsValidCostume(tEquip) )
    {
        GetHaloCostumeEnchantRate( tCurrentImprove, &enchant.success, &enchant.failure, &enchant.destruction );

        if ( tMaterial == 8102 || tCurrentImprove == 0 )// || avt->aProtectForCostume > 0 )
        {
            enchant.destruction = 0;
            enchant.failure = 30;
        }
        if (tMaterial == 724)// || avt->aProtectForCostume > 0 )
        {
            enchant.destruction = 0;
            enchant.failure = 0;
            enchant.success = 100;
        }

        *impValue = 1;
        return;
    }

    #endif


    if( 
        ( tValue == 40 ) && 
            (
                ( tMaterial == 1422 )
                #ifdef ONLINE_FOR_DS
                ||
                ( tMaterial == 99406 )
                #endif
            )
    )
    {
        enchant.success = 100;
        return;
    }

    
	switch ( tMaterial )
	{
	case 540:
		iValue = 30;
		break;
	case 538:
	case 551:
	case 565:
		iValue = 36;
		break;
	case 619:
		iValue = 40;
		break;
	case 633:
		iValue = 1;
		break;
	case 825:
		iValue = 50;
		break;
	case 826:
		iValue = 40;
		break;
	case 695:
    #ifdef LNW33
    case 8106:
    #endif
		iValue = 1;
		break;
	case 696:
		iValue = 2;
		break;
	case 698:
		iValue = 3;
		break;
	case 2397:
		iValue = 4;
		break;
	case 1019:
    #ifdef LNW33
    case 8101:
    #endif
		iValue = 1;
		break;
	case 1020:
		iValue = 2;
		break;
	case 1021:
		iValue = 3;
		break;
	case 1022:
		iValue = 4;
		break;
	case 1023:
		iValue = 5;
        iValue2 = 1;
		break;
    case 1243:
    case 1437:
    case 1457:
        iValue2 = 2;
        break;
	}

    if ( tCurrentImprove >= ( MAX_IMPROVE_ITEM_NUM + 1 ) )
    {
        if ( ( tCurrentImprove + iValue2 ) >= MAX_IMPROVE_ITEM_NUM2 )
        {
            iValue2 = MAX_IMPROVE_ITEM_NUM2 - tCurrentImprove;
        }
        *impValue = iValue2;

        tNewImprove = tCurrentImprove + iValue2;
        if( tNewImprove > ( MAX_IMPROVE_ITEM_NUM + 10 ) )
            tNewImprove = (MAX_IMPROVE_ITEM_NUM + 10);
		switch ( tNewImprove )
		{
		case ( MAX_IMPROVE_ITEM_NUM + 1 ):
		case ( MAX_IMPROVE_ITEM_NUM + 2 ):
		case ( MAX_IMPROVE_ITEM_NUM + 3 ):
			tProbability1 = 20;
			break;
		case ( MAX_IMPROVE_ITEM_NUM + 4 ):
		case ( MAX_IMPROVE_ITEM_NUM + 5 ):
		case ( MAX_IMPROVE_ITEM_NUM + 6 ):
			tProbability1 = 15;
			break;
		case ( MAX_IMPROVE_ITEM_NUM + 7 ):
		case ( MAX_IMPROVE_ITEM_NUM + 8 ):
		case ( MAX_IMPROVE_ITEM_NUM + 9 ):
			tProbability1 = 10;
			break;
		case ( MAX_IMPROVE_ITEM_NUM + 10 ):
			tProbability1 = 5;
			break;
		}

        if (!IsValidCostume(tEquip))
        {
            if (avt->aImproveItemValue > 0)
                tProbability1 += 5;
        }

        if ( IsEEnchantScroll( tMaterial ) ) {
            enchant.success = 100;
            enchant.failure = 0;
        }
        else {
            enchant.success = tProbability1;
            enchant.failure = 100 - tProbability1;
        }
        return;
    }

    if ( ( tCurrentImprove + iValue ) >= MAX_IMPROVE_ITEM_NUM )
    {
        iValue = MAX_IMPROVE_ITEM_NUM - tCurrentImprove;
    }

    *impValue = iValue;
    
    if ( 
        ( type == IMP_RATE_EQUIP && IsEEnchantScroll( tMaterial ) ) ||
        ( type == IMP_RATE_WINGS && IsWEnchantScroll( tMaterial ) )
        )
    {
        enchant.success = 100;
        return;
    }

    tNewImprove = tCurrentImprove + iValue;
	tProbability1 = 103 - (tNewImprove * 3) + int( (float) tLuck / 100.0f );
	if ( tProbability1 < 5 )
	{
		tProbability1 = 5;
	}
    if ( avt->aImproveItemValue > 0 )
	{
		tProbability1 += 5;
	}

    tProbability2 = -57 + (tNewImprove * 3) - int( (float)tLuck / 100.0f);

    #ifdef LNW33
    if ( tProbability2 <= 5 )
	{
		tProbability2 -= 5;
	}
    #endif

	if ( tProbability2 < 0 )
	{
		tProbability2 = 0;
	}

    enchant.success = tProbability1;
    
    if ( tNewImprove <= SAFE_IMPROVE_VALUE )
    {
        tProbability2 = 0;
    }
    #ifdef LNW33
    else if ( type == IMP_RATE_EQUIP && tMaterial == 8101 )
    {
        tProbability2 = 0;
    }
    else if ( type == IMP_RATE_WINGS && tMaterial == 8106 )
    {
        tProbability2 = 0;
    }
    #endif

    if( tProbability2 > 0 )
    {
        enchant.failure = 100 - tProbability1 - tProbability2;
        enchant.destruction = tProbability2;
    }
    else
    {
        enchant.failure = 100 - tProbability1;
    }

    if( enchant.success > 100 )
        enchant.success = 100;
    if( enchant.failure < 0 || enchant.success == 100 )
        enchant.failure = 0;
}

//params char* tString
//params int type(0=equip,1=wing)
void DrawImproveRate( char *tString, int type )
{
    int impValue;
    int tIsValue = mUTIL->ReturnISValue( mNPCUI->uInv[0][4] );

    ITEM_INFO* iEquip = mITEM->Search( mNPCUI->uInv[0][0] );
    ITEM_INFO* iMat = mITEM->Search( mNPCUI-> uInv[1][0] );
    if ( iEquip == NULL || iMat == NULL )
        return;
    
    GetEnchantRate( type, tIsValue, iEquip->iIndex, iMat->iIndex, mFACTOR->GetLuck(), &mMYINFO->mUseAvatar, &impValue );

    #ifdef USE_SWAP_COSTUME_ENCHANT
    bool isSwapCustom = IsCostumeForSwap(iEquip->iIndex, tIsValue, iMat->iIndex, mUTIL->ReturnISValue( mNPCUI->uInv[1][4] ) );
    if ( isSwapCustom )
    {
        enchant.success = 100;
        enchant.failure = 0;
        enchant.destruction = 0;
    }
    #endif

    int uX = mNPCUI->uX + 15;
    int uY = mNPCUI->uY;
    sprintf( tString, "Success Rate : %d%s", enchant.success, ccPercent );
    mUTIL->DrawFont2D( tString, uX, uY + 355, 5 );
    
    #ifdef USE_SWAP_COSTUME_ENCHANT
    if ( isSwapCustom )
    {
        sprintf(tString, "Left : %d", tIsValue);
        mUTIL->DrawFont2D(tString, uX, uY + 370, 2);
        
        int tIsValue2 = mUTIL->ReturnISValue( mNPCUI->uInv[1][4] );
        sprintf(tString, "Right : %d", tIsValue2 );
        mUTIL->DrawFont2D(tString, uX, uY + 385, 3);
        return;
    }
    #endif

    #ifdef USE_ENCHANT_COSTUME_V2
    if ( IsValidCostume(iEquip->iIndex) )
    {
        if ( enchant.failure )
        {
            sprintf(tString, "Failure Rate : %d%s", enchant.failure, ccPercent);
            mUTIL->DrawFont2D(tString, uX, uY + 370, 3);
        }

        if ( enchant.destruction )
        {
            sprintf(tString, "Decreasing rate : %d%s", enchant.destruction, ccPercent);
            mUTIL->DrawFont2D(tString, uX, uY + 385, 2);
        }

        return;
    }
    #endif

    sprintf(tString, "Failure Rate : %d%s", enchant.failure, ccPercent);
    mUTIL->DrawFont2D(tString, uX, uY + 370, 3);
    
    if ((tIsValue + impValue <= MAX_IMPROVE_ITEM_NUM && enchant.destruction > 0))
    {
        sprintf(tString, "Destruction Rate : %d%s", enchant.destruction, ccPercent);
        mUTIL->DrawFont2D(tString, uX, uY + 385, 2);
    }
}


//enchant item
void NPCUI::Init_013( void )
{
    NPCUI_INIT(13);
}

void NPCUI::LButtonDown_013( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[725]);
    if ( !mINVENUI->LBUTTONDOWN( mX, mY ) )
    {
        v5 = GetImproveIndex1( mX, mY);
        if ( v5 == -1 )
        {
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[0] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[726], uX + 171, uY + 414, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[1] = 1;
            }
        }
        else
        {
            GSOUND::PlayClick();
            if ( v5 )
                mCHOICEUI->Set(9, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0 );
            else
                mCHOICEUI->Set(8, nPage[0], nIndex[0], uInv[0][0], uInv[0][1], uInv[0][2], uInv[0][3], uInv[0][4], uInv[0][5], 0, 0, 0 );
        }
    }
}

void NPCUI::LButtonUp_013( int mX, int mY )
{
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[725]);
    if ( mINVENUI->LBUTTONUP( mX, mY ) )
        return;
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY ) )
            OffForClickNPC();
        return;
    }
    if ( !bIsClick[1] )
        return;
    bIsClick[1] = 0;
    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[726], uX + 171, uY + 414, mX, mY ) )
        return;

    if ( nPage[0] == -1 || nPage[1] == -1 )
    {
        mBASICUI->Insert1(221);
        return;
    }
    int tCurrentImprove = mUTIL->ReturnISValue(uInv[0][4]);
    //int tWarnImp = 20;
    //int tWarnImp = 26;
    ITEM_INFO* iEquip = mITEM->Search(uInv[0][0]);
    ITEM_INFO* iMat = mITEM->Search(uInv[1][0]);
    if ( !iEquip || !iMat )
    {
        mBASICUI->Insert1(221);
        return;
    }

    #ifdef USE_SWAP_COSTUME_ENCHANT
    extern BOOL bInvIsCostume;
    //printf("bIsCostume: %d\r\nright:%d, v:%d\r\nleft:%d, v:%d\r\n",
    //    bInvIsCostume,
    //    mNPCUI->uInv[0][0], mUTIL->ReturnISValue(mNPCUI->uInv[0][4]),
    //    iMat->iIndex, mUTIL->ReturnISValue(uInv[1][4])
    //);
    if (
        bInvIsCostume &&
        IsCostumeForSwap(
            mNPCUI->uInv[0][0], mUTIL->ReturnISValue(mNPCUI->uInv[0][4]),
            iMat->iIndex, mUTIL->ReturnISValue(uInv[1][4])
        )
        )
    {
        if ( mMYINFO->mUseAvatar.aMoney < MAX_SWAP_MONEY_COST )
        {
            mBASICUI->Insert1(214);
            return;
        }
        goto CAN_IMPROVE;
    }
    #endif

    if ( !IsEEnchantScroll( iMat->iIndex ) )
    {
        //if ( tCurrentImprove > tWarnImp && mMYINFO->mUseAvatar.aProtectForDestroy < 1 )
        //{
        //    mCBOXUI->Set(36, mMESSAGE->Return(808), mMESSAGE->Return(809));
        //    return;
        //}

        #ifdef LNW33
        if ( IsValidCostume(iEquip->iIndex) )
        {
            if( iMat->iIndex != 8102 && iMat->iIndex != 1023 && iMat->iIndex != 724)
            {
                mBASICUI->Insert1(218);
                return;
            }
            
            if ( mMYINFO->mUseAvatar.aMoney < GetImproveCostumeMoney( iMat, mMYINFO->mLoginPremium, &mMYINFO->mUseAvatar ) )
            {
                mBASICUI->Insert1(214);
                return;
            }
            if (mMYINFO->mUseAvatar.aKillOtherTribe < 25)
            {
                mBASICUI->Insert1(965);
                return;
            }
            goto CAN_IMPROVE;
        }
        #endif
        
        if ( mMYINFO->mUseAvatar.aMoney < GetImproveMoney( iMat, mMYINFO->mLoginPremium, &mMYINFO->mUseAvatar ) )
        {
            mBASICUI->Insert1(214);
            return;
        }
        
        #ifdef LNW33
        if ( iMat->iIndex == 8101 )
            goto CAN_IMPROVE;     
        #endif

        int impValue;
        GetEnchantRate( IMP_RATE_EQUIP, tCurrentImprove, iEquip->iIndex, iMat->iIndex, mFACTOR->GetLuck(), &mMYINFO->mUseAvatar, &impValue );
        if ( tCurrentImprove+impValue <= MAX_IMPROVE_ITEM_NUM )
        {
            if ( enchant.destruction > 0 && mMYINFO->mUseAvatar.aProtectForDestroy < 1 )
            {
                goto WARN_IMP;
            }
        }
        else if ( mMYINFO->mUseAvatar.aProtectForDestroy < 1 && mMYINFO->mUseAvatar.aProtectForDestroy2 < 1 )
        {
            WARN_IMP:
            mCBOXUI->Set(36, mMESSAGE->Return(808), mMESSAGE->Return(809));
            return;
        }

        goto CAN_IMPROVE;
    }

    switch ( iMat->iIndex )
    {
    case 538://Upgrade Ticket108%(E)
        if ( iEquip->iIndex < 89064 || iEquip->iIndex > 89297 )
        {
            mBASICUI->Insert1(217);
            return;
        }
        if ( tCurrentImprove >= 36 )
        {
            mBASICUI->Insert1(2145);
            return;
        }
        break;
    case 540: //Upgrade Ticket 90%(R)
        //if (mMAIN->mWorldIndex != 40)
        //    return;
        if ( iEquip->iType != IRARE )
        {
            mBASICUI->Insert1(1855);
            return;
        }
        if ( tCurrentImprove >= 30 )
        {
            mBASICUI->Insert1(1903);
            return;
        }
        break;
    case 551: //Upgrade Ticket 108%(R)
    case 565: //Upgrade Ticket 108%(R)
        if ( iEquip->iType != IRARE )
        {
            mBASICUI->Insert1(1855);
            return;
        }
        if ( tCurrentImprove >= 36 )
        {
            mBASICUI->Insert1(2145);
            return;
        }
        break;
    case 619: //Upgrade Ticket (120%)
        if ( iEquip->iType != IRARE && iEquip->iType != IELITE )
        {
            mBASICUI->Insert1(1855);
            return;
        }
        if ( tCurrentImprove >= MAX_IMPROVE_ITEM_NUM )
        {
            mBASICUI->Insert1(2162);
            return;
        }
        break;
    case 633: //Perfect Upgd. Stone(3%)
        if ( tCurrentImprove >= MAX_IMPROVE_ITEM_NUM2 )
        {
            mBASICUI->Insert1(2178);
            return;
        }
        break;
    }

CAN_IMPROVE:
    if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
    {
        mTRANSFER->T_IMPROVE_ITEM_SEND(nPage[0], nIndex[0], nPage[1], nIndex[1]);
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
    }
}

void NPCUI::Draw_013( int mX, int mY )
{
    ITEM_INFO *iEquip, *iMat;
    char tString[1000];
    char tMoneyString[128];
    int tMoneyColor;
    int tMoneyNumber;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[725]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[725], uX, uY);
    if ( nPage[0] != -1 )
    {
        iEquip = mITEM->Search(uInv[0][0]);
        if ( iEquip )
        {
            if ( iEquip->iSort == 7 || iEquip->iSort == 11 )
                Img2::Display(iEquip->iDataNumber2D - 1, uX + 167, uY + 225);
            else
                Img2::Display(iEquip->iDataNumber2D - 1, uX + 154, uY + 212);
        }
    }
    if ( nPage[1] != -1 )
    {
        iMat = mITEM->Search(uInv[1][0]);
        if ( iMat )
        {
            Img2::Display(iMat->iDataNumber2D - 1, uX + 22, uY + 212);

            #ifdef USE_MATS_999
            if ( uInv[1][3] > 0 && iMat->iSort == 99 )
            {
                sprintf(tString, "%d", uInv[1][3]);
                mUTIL->DrawFont2D(tString, uX + 22 + 27, uY + 212 + 35, 1);
            }
            #endif
            
            #ifndef USE_ENCHANT_COSTUME_V2

            tMoneyNumber = GetImproveMoney( iMat, mMYINFO->mLoginPremium, &mMYINFO->mUseAvatar );

            #else            
            if ( iEquip && IsValidCostume(iEquip->iIndex) )
                tMoneyNumber = GetImproveCostumeMoney( iMat, mMYINFO->mLoginPremium, &mMYINFO->mUseAvatar );
            else
                tMoneyNumber = GetImproveMoney( iMat, mMYINFO->mLoginPremium, &mMYINFO->mUseAvatar );

            #endif

            #ifdef USE_SWAP_COSTUME_ENCHANT
            if( iEquip && IsCostumeForSwap( uInv[0][0], ReturnISValue(uInv[0][4]), uInv[1][0], ReturnISValue(uInv[1][4] ) ) )
                tMoneyNumber = MAX_SWAP_MONEY_COST;
            #endif
            
            mUTIL->ChangeMoneyToString( tMoneyNumber, tMoneyString, &tMoneyColor );
            if (iEquip && IsValidCostume(iEquip->iIndex))
                sprintf( tString, "%s : 5m + 25cp", mMESSAGE->Return(215));
            else
                sprintf(tString, "%s : %s %s", mMESSAGE->Return(215), tMoneyString, mMESSAGE->Return(216));

            mUTIL->DrawFont2D(tString, uX + 15, uY + 415, 21);
        }
        DrawImproveRate( tString, IMP_RATE_EQUIP );
    }

    if ( bIsClick[0] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
    if ( bIsClick[1] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[727], uX + 171, uY + 414);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[726], uX + 171, uY + 414, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[726], uX + 171, uY + 414);
    }
}

void NPCUI::DrawForRollover_013( int mX, int mY )
{
    int v4;

    if ( !mINVENUI->DrawForRollover( mX, mY ) )
    {
        v4 = GetImproveIndex1( mX, mY);
        if ( v4 != -1 )
            mINVENUI->IsFindItem( mX, mY, uInv[v4][0], 0, uInv[v4][4], 1, uInv[v4][6], uInv[v4][7], uInv[v4][8], 0 , 0, 0, 0, 0, 0);
    }
}

int NPCUI::GetImproveIndex1( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 13 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[725]);
    if ( mX <= uX + 154 || mX >= uX + 204 || mY <= uY + 212 || mY >= uY + 262 )
    {
        if ( mX <= uX + 22 || mX >= uX + 72 || mY <= uY + 212 || mY >= uY + 262 )
        {
            result = -1;
        }
        else if ( nPage[1] == -1 )
        {
            result = -1;
        }
        else
        {
            result = 1;
        }
    }
    else if ( nPage[0] == -1 )
    {
        result = -1;
    }
    else
    {
        result = 0;
    }
    return result;
}

int NPCUI::GetImproveIndex2( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 13 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[725]);
    if ( mX <= uX + 154 || mX >= uX + 204 || mY <= uY + 212 || mY >= uY + 262 )
    {
        if ( mX <= uX + 22 || mX >= uX + 72 || mY <= uY + 212 || mY >= uY + 262 )
        {
            result = -1;
        }
        else if ( nPage[1] == -1 )
        {
            result = 1;
        }
        else
        {
            result = -1;
        }
    }
    else if ( nPage[0] == -1 )
    {
        result = 0;
    }
    else
    {
        result = -1;
    }
    return result;
}

void NPCUI::RButtonDown_013( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[725]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[725], uX, uY, mX, mY ) )
    {
        v5 = GetImproveIndex1( mX, mY);
        if ( v5 != -1 )
        {
            if ( mITEM->Search(uInv[v5][0]) )
            {
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][0] = uInv[v5][0];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][1] = uInv[v5][1];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][2] = uInv[v5][2];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][3] = uInv[v5][3];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][4] = uInv[v5][4];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][5] = uInv[v5][5];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[v5]][nIndex[v5]][0] = uInv[v5][6];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[v5]][nIndex[v5]][1] = uInv[v5][7];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[v5]][nIndex[v5]][2] = uInv[v5][8];
                nPage[v5] = -1;
                nIndex[v5] = 0;
                uInv[v5][0] = 0;
                uInv[v5][1] = 0;
                uInv[v5][2] = 0;
                uInv[v5][3] = 0;
                uInv[v5][4] = 0;
                uInv[v5][5] = 0;
                uInv[v5][6] = 0;
                uInv[v5][7] = 0;
                uInv[v5][8] = 0;
            }
        }
    }
}

#pragma endregion NPC013


#pragma region NPC058
void NPCUI::Init_058( void )
{
    NPCUI_INIT(58);
}

void NPCUI::LButtonDown_058( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3786]);
    if ( !mINVENUI->LBUTTONDOWN(mX, mY) )
    {
        v5 = GetImprove3Index1(mX, mY);
        if ( v5 == -1 )
        {
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY) )
            {
                GSOUND::PlayClick();
                bIsClick[0] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3788], uX + 171, uY + 414, mX, mY) )
            {
                GSOUND::PlayClick();
                bIsClick[1] = 1;
            }
        }
        else
        {
            GSOUND::PlayClick();
            if ( v5 )
                mCHOICEUI->Set(9, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
            else
                mCHOICEUI->Set(8, nPage[0], nIndex[0], uInv[0][0], uInv[0][1], uInv[0][2], uInv[0][3], uInv[0][4], uInv[0][5], 0, 0, 0);
        }
    }
}

void NPCUI::LButtonUp_058( int mX, int mY )
{
    ITEM_INFO* iMat = NULL;
    mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3786]);
    if ( !mINVENUI->LBUTTONUP(mX, mY) )
    {
        if ( bIsClick[0] )
        {
            bIsClick[0] = 0;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY) )
                OffForClickNPC();
        }
        else if ( bIsClick[1] )
        {
            bIsClick[1] = 0;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3788], uX + 171, uY + 414, mX, mY) )
            {
                if ( nPage[0] == -1 || nPage[1] == -1 )
                {
                    mBASICUI->Insert1(221);
                }
                else if ( mMYINFO->mUseAvatar.aKillOtherTribe >= 50 )
                {
                    iMat = mITEM->Search( mNPCUI-> uInv[1][0] );
                    if ( mMYINFO->mUseAvatar.aProtectForWing >= 1
                        #ifdef LNW33
                        || ( iMat && iMat->iIndex == 8106 )
                        #endif
                        )
                    {
                        if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                        {
                            mTRANSFER->T_IMPROVE_ITEM_SEND(nPage[0], nIndex[0], nPage[1], nIndex[1]);
                            mMYINFO->mCheckSendItemPacket = 1;
                            mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                        }
                    }
                    else
                    {
                        mCBOXUI->Set(36, mMESSAGE->Return(808), mMESSAGE->Return(2320));
                    }
                }
                else
                {
                    mBASICUI->Insert1(871);
                }
            }
        }
    }
}

void NPCUI::Draw_058( int mX, int mY )
{
    ITEM_INFO *v8;
    char tString[1000];

    mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3786]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3786], uX, uY);
    if ( nPage[0] != -1 )
    {
        v8 = mITEM->Search(uInv[0][0]);
        if ( v8 )
        {
            if ( v8->iSort == 7 || v8->iSort == 11 )
                Img2::Display(v8->iDataNumber2D - 1, uX + 167, uY + 225);
            else
                Img2::Display(v8->iDataNumber2D - 1, uX + 154, uY + 212);
        }
    }
    if ( nPage[1] != -1 )
    {
        v8 = mITEM->Search(uInv[1][0]);
        if ( v8 )
        {
            Img2::Display(v8->iDataNumber2D - 1, uX + 22, uY + 212);
        }
        sprintf( tString, "%s : %d (%s)", mMESSAGE->Return(215), 50, mMESSAGE->Return(239) );
        mUTIL->DrawFont2D( tString, uX + 15, uY + 415, 21 );

        DrawImproveRate( tString, IMP_RATE_WINGS );
    }

    if ( bIsClick[0] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
    if ( bIsClick[1] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3789], uX + 171, uY + 414);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3788], uX + 171, uY + 414, mX, mY) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3788], uX + 171, uY + 414);
    }
}

void NPCUI::DrawForRollover_058( int mX, int mY )
{
    int v4;

    if ( !mINVENUI->DrawForRollover(mX, mY) )
    {
        v4 = GetImprove3Index1(mX, mY);
        if ( v4 != -1 )
            mINVENUI->IsFindItem(mX, mY, uInv[v4][0], 0, uInv[v4][4], 1, uInv[v4][6], uInv[v4][7], uInv[v4][8], 0, 0, 0, 0, 0, 0);
    }
}

int NPCUI::GetImprove3Index1( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 58 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3786]);
    if ( mX <= uX + 154 || mX >= uX + 204 || mY <= uY + 212 || mY >= uY + 262 )
    {
        if ( mX <= uX + 22 || mX >= uX + 72 || mY <= uY + 212 || mY >= uY + 262 )
        {
            result = -1;
        }
        else if ( nPage[1] == -1 )
        {
            result = -1;
        }
        else
        {
            result = 1;
        }
    }
    else if ( nPage[0] == -1 )
    {
        result = -1;
    }
    else
    {
        result = 0;
    }
    return result;
}

int NPCUI::GetImprove3Index2( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 58 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3786]);
    if ( mX <= uX + 154 || mX >= uX + 204 || mY <= uY + 212 || mY >= uY + 262 )
    {
        if ( mX <= uX + 22 || mX >= uX + 72 || mY <= uY + 212 || mY >= uY + 262 )
        {
            result = -1;
        }
        else if ( nPage[1] == -1 )
        {
            result = 1;
        }
        else
        {
            result = -1;
        }
    }
    else if ( nPage[0] == -1 )
    {
        result = 0;
    }
    else
    {
        result = -1;
    }
    return result;
}

void NPCUI::RButtonDown_058( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3786]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3786], uX, uY, mX, mY ) )
    {
        v5 = GetImprove3Index1( mX, mY);
        if ( v5 != -1 )
        {
            if ( mITEM->Search(uInv[v5][0]) )
            {
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][0] = uInv[v5][0];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][1] = uInv[v5][1];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][2] = uInv[v5][2];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][3] = uInv[v5][3];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][4] = uInv[v5][4];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][5] = uInv[v5][5];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[v5]][nIndex[v5]][0] = uInv[v5][6];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[v5]][nIndex[v5]][1] = uInv[v5][7];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[v5]][nIndex[v5]][2] = uInv[v5][8];
                nPage[v5] = -1;
                nIndex[v5] = 0;
                uInv[v5][0] = 0;
                uInv[v5][1] = 0;
                uInv[v5][2] = 0;
                uInv[v5][3] = 0;
                uInv[v5][4] = 0;
                uInv[v5][5] = 0;
                uInv[v5][6] = 0;
                uInv[v5][7] = 0;
                uInv[v5][8] = 0;
            }
        }
    }
}

#pragma endregion NPC058
