#include "H01_Platform.h"

#include "safestring.h"

void ITEM_OBJECT::Init( void )
{
    mCheckValidState = FALSE;
}

void ITEM_OBJECT::Free( void )
{
    mCheckValidState = FALSE;
}

void ITEM_OBJECT::PlayActionSound( int tObjIndex )
{
    if ( mCheckValidState )
    {
        if ( mMObjectIdx != -1 )
            GSOUND::Play3(&mGDATA->mSOUND_05[mMObjectIdx], mDATA.iLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
    }
}

void ITEM_OBJECT::Draw( int tDrawSort, int tObjIndex, float dTime )
{
    if ( mCheckValidState && tDrawSort >= 1 && tDrawSort <= 2 && iMObjectIdx != -1 )
        DisplayMObject5( iMObjectIdx, tDrawSort, 0.0f, iLocation, iAngle, 0 );
}

void ITEM_OBJECT::DrawInfo( int tObjIndex, float dTime )
{
    char tString[1000] = {0,};
    float tCoord[3] = {0,0,0};
    int lv;
    int tColorNumber;

    if ( mCheckValidState && mUTIL->ReturnLengthXYZ(iLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 300.0f )
    {
        switch (mITEM_INFO->iSort)
        {
        case 1:
            mUTIL->ChangeMoneyToString(mDATA.iQuantity, tString, &tColorNumber);
            strcat(tString, " ");
            strcat(tString, mITEM_INFO->iName);
            //sprintf(tString, "%s %d", mITEM_INFO->iName, mDATA.iQuantity);
            break;
        case 2:
        #ifdef USE_MATS_999
        case 99:
        #endif
            sprintf(tString, "%s - %d ea", mITEM_INFO->iName, mDATA.iQuantity);
            break;
        case IDECO:
	    case IAMULET:
	    case ICAPE:
	    case IARMOR:
	    case IGLOVE:
	    case IRING:
	    case IBOOTS:
	    case ISWORD:
	    case IBLADE:
	    case IMARBLE:
	    case IKATANA:
	    case IDBLADE:
	    case ILUTE:
	    case ILBLADE:
	    case ISPEAR:
	    case ISCEPTER:
	    //case IPET:
	    //case INEW_PET:
	    case INEW_CAPE:
	    //case INEW_MOUNT:
            lv = mITEM_INFO->iLevel + mITEM_INFO->iMartialLevel;
            if(lv < 113)
                sprintf(tString, "%s - L %d", mITEM_INFO->iName, mITEM_INFO->iLevel);
            else if (lv < 146)
                sprintf(tString, "%s - M %d", mITEM_INFO->iName, mITEM_INFO->iLevel-112);
            else
                sprintf(tString, "%s - G %d", mITEM_INFO->iName, mITEM_INFO->iMartialLevel);
            break;
        default:
            sprintf(tString, "%s", mITEM_INFO->iName);
            break;
        }
        tColorNumber = mUTIL->ReturnItemNameColor(this);
        if (mITEM_INFO->iSort == 1)
            tColorNumber = 3;
        tCoord[0] = iLocation[0];
        tCoord[1] = iLocation[1] + 2.5f;
        tCoord[2] = iLocation[2];
        mUTIL->DrawFont3D(tString, tCoord, tColorNumber);
    }
}

void ITEM_OBJECT::InitForCreate( int tObjIndex )
{
    float tPostYCoord;
    int v3;
    int v4;

    if ( !mCheckValidState )
        return;
    mMObjectIdx = -1;
    if ( mMObjectIdx == -1 )
    {
        v4 = mITEM_INFO->iIndex;
        if ( v4 > 1017 )
        {
            if ( v4 <= 7014 )
            {
                if ( v4 == 7014 )
                {
                    LABEL_20:
                    mMObjectIdx = 253;
                }
                else
                {
                    switch ( v4 )
                    {
                        case 1018:
                            goto LABEL_15;
                        case 1019:
                            mMObjectIdx = 247;
                            break;
                        case 1020:
                            mMObjectIdx = 248;
                            break;
                        case 1021:
                            mMObjectIdx = 249;
                            break;
                        case 1022:
                            mMObjectIdx = 250;
                            break;
                        case 1023:
                            goto LABEL_20;
                        case 1024:
                            mMObjectIdx = 251;
                            break;
                        case 1025:
                            mMObjectIdx = 252;
                            break;
                        default:
                            goto LABEL_23;
                    }
                }
                goto LABEL_23;
            }
            if ( v4 != 17038 )
            {
                if ( v4 != 17039 )
                    goto LABEL_23;
                LABEL_15:
                mMObjectIdx = 246;
                goto LABEL_23;
            }
        }
        else if ( v4 != 1017 && v4 != 506 )
        {
            if ( v4 != 507 )
                goto LABEL_23;
            goto LABEL_15;
        }
        mMObjectIdx = 245;
    }
    LABEL_23:
    if ( mMObjectIdx == -1 )
    {
        switch ( mITEM_INFO->iSort )
        {
        case 1:
            mMObjectIdx = 235;
            break;
        case 2:
            mMObjectIdx = 236;
            break;
        case 3:
            mMObjectIdx = 237;
            break;
        case 4:
            mMObjectIdx = 238;
            break;
        case 5:
            mMObjectIdx = 239;
            break;
        case 22:
            mMObjectIdx = 240;
            break;
        }
    }
    if ( mMObjectIdx == -1 )
    {
        switch ( mITEM_INFO->iType )
        {
        case 1:
            mMObjectIdx = 241;
            break;
        case 2:
            mMObjectIdx = 242;
            break;
        case 3:
            mMObjectIdx = 243;
            break;
        case 4:
            mMObjectIdx = 244;
            break;
        case 5:
            mMObjectIdx = 244;
            break;
        case 6:
            mMObjectIdx = 244;
            break;
        }
    }
    iMObjectIdx = -1;
    if ( iMObjectIdx == -1 )
    {
        v3 = mITEM_INFO->iIndex;
        if ( v3 <= 7014 )
        {
            if ( v3 == 7014 )
            {
                LABEL_50:
                iMObjectIdx = 24;
            }
            else
            {
                switch ( v3 )
                {
                    case 1017:
                        iMObjectIdx = 16;
                        break;
                    case 1018:
                        iMObjectIdx = 17;
                        break;
                    case 1019:
                        iMObjectIdx = 18;
                        break;
                    case 1020:
                        iMObjectIdx = 19;
                        break;
                    case 1021:
                        iMObjectIdx = 20;
                        break;
                    case 1022:
                        iMObjectIdx = 21;
                        break;
                    case 1023:
                        goto LABEL_50;
                    case 1024:
                        iMObjectIdx = 22;
                        break;
                    case 1025:
                        iMObjectIdx = 23;
                        break;
                }
            }
        }
    }
    if ( iMObjectIdx == -1 )
    {
        switch ( mITEM_INFO->iSort )
        {
        case 1:
            iMObjectIdx = 6;
            break;
        case 2:
            iMObjectIdx = 7;
            break;
        case 3:
            iMObjectIdx = 8;
            break;
        case 4:
            iMObjectIdx = 9;
            break;
        case 5:
            iMObjectIdx = 10;
            break;
        case 22:
            iMObjectIdx = 11;
            break;
        }
    }
    if ( iMObjectIdx == -1 )
    {
        switch ( mITEM_INFO->iType )
        {
        case 1:
            iMObjectIdx = 12;
            break;
        case 2:
            iMObjectIdx = 13;
            break;
        case 3:
            iMObjectIdx = 14;
            break;
        case 4:
            iMObjectIdx = 15;
            break;
        case 5:
            iMObjectIdx = 15;
            break;
        case 6:
            iMObjectIdx = 15;
            break;
        }
    }
    if ( mDATA.iCreateState )
    {
        PlayActionSound(tObjIndex);
        if ( rand() % 2 )
            iOldLocation[0] = (rand() % 10) * -1.0f;
        else
            iOldLocation[0] = (rand() % 10) * 1.0f;
        iOldLocation[1] = (rand() % 51) + 50.0f;
        if ( rand() % 2 )
            iOldLocation[2] = (rand() % 10) * -1.0f;
        else
            iOldLocation[2] = (rand() % 10) * 1.0f;
        fYFrame = float(rand() % 721 + 720);
        iLocation[0] = mDATA.iLocation[0];
        iLocation[1] = mDATA.iLocation[1] + 20.0f;
        iLocation[2] = mDATA.iLocation[2];
        iAngle[0] = 0.0f;
        iAngle[1] = float(rand() % 360);
        iAngle[2] = 0.0f;
    }
    else
    {
        if ( rand() % 2 )
            iLocation[0] = mDATA.iLocation[0] - (rand() % 10);
        else
            iLocation[0] = (rand() % 10) + mDATA.iLocation[0];
        iLocation[1] = mDATA.iLocation[1];
        if ( rand() % 2 )
            iLocation[2] = mDATA.iLocation[2] - (rand() % 10);
        else
            iLocation[2] = (rand() % 10) + mDATA.iLocation[2];
        tPostYCoord = mDATA.iLocation[1] + 20.0f;
        if ( !mGDATA->mZONE.mWORLD.GetYCoord(iLocation[0], iLocation[2], &iLocation[1], TRUE, tPostYCoord, FALSE, FALSE ) )
            CopyMemory(iLocation, mDATA.iLocation, 12);
        iAngle[0] = 0.0f;
        iAngle[1] = float(rand() % 360);
        iAngle[2] = 0.0f;
    }
}

void ITEM_OBJECT::Update( int tObjIndex, float dTime )
{
    float tPostYCoord;
    float tmp_loc[3];
    float opos[3];

    if ( !mCheckValidState )
        return;
    if ( !mDATA.iCreateState )
        return;
    CopyMemory(tmp_loc, iLocation, sizeof(tmp_loc));
    iOldLocation[1] = dTime * -300.0f + iOldLocation[1];
    iLocation[0] = iOldLocation[0] * dTime + iLocation[0];
    iLocation[1] = iOldLocation[1] * dTime + iLocation[1];
    iLocation[2] = iOldLocation[2] * dTime + iLocation[2];
    iAngle[1] = fYFrame * dTime + iAngle[1];
    CopyMemory(opos, iLocation, sizeof(opos));
    tPostYCoord = tmp_loc[1] + 20.0f;
    if ( mGDATA->mZONE.mWORLD.GetYCoord( opos[0], opos[2], &opos[1], 1, tPostYCoord, 0, 0))
    {
        if ( opos[1] >= iLocation[1] )
        {
            mDATA.iCreateState = FALSE;
            iLocation[1] = opos[1];
        }
    }
}

BOOL ITEM_OBJECT::CheckPossibleGetItem( void )
{
    if ( !mCheckValidState )
    {
        return 0;
    }
    if ( mDATA.iDropSort == 1 )
    {
        if ( mDATA.iPresentTime - mDATA.iCreateTime > 10000 && IsEmptyString( mMYINFO->mUseAvatar.aPartyName[0] ) && IsMatchString( mDATA.iPartyName, mMYINFO->mUseAvatar.aPartyName[0] ) )
            return 1;
    }
    else if ( mDATA.iDropSort == 2 )
    {
        if( !IsEmptyString( mMYINFO->mUseAvatar.aPartyName[0] ) && IsMatchString( mDATA.iMaster, mMYINFO->mUseAvatar.aPartyName[0] ) )
            return 1;
    }
    if ( IsMatchString( mDATA.iMaster, mMYINFO->mUseAvatar.aName ) )
        return 1;
    if ( mDATA.iPresentTime - mDATA.iCreateTime <= 30000 )
    {
        return IsMatchString( mDATA.iMaster, aEmptyChar );
    }
    return 1;
}
