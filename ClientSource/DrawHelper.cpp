#include "H01_Platform.h"

#include "DrawHelper.h"

void TRIBE_GENDER_ST::Set( OBJECT_FOR_AVATAR* avt )
{
    aPreviousTribe = -1;
    aTribe = -1;
    aGender = -1;
    if( !avt ) return;
    if ( avt->aPreviousTribe >= 0 && avt->aPreviousTribe <= (MAX_PRE_TRIBE-1) ) {
        aPreviousTribe = avt->aPreviousTribe;
    }
    if ( avt->aTribe >= 0 && avt->aTribe <= (MAX_TRIBE) ) {
        aTribe = avt->aTribe;
    }
    if (avt->aGender >= 0 && avt->aGender <= (MAX_GSOBJECT_GENDER_SORT_NUM - 1)) {
        aGender = avt->aGender;
    }
}

BOOL TRIBE_GENDER_ST::IsValid()
{
    return aPreviousTribe != -1 && aTribe != -1 && aGender != -1;
}


void OGSOBJECT_DisplaySObject( GSOBJECT* This, int tDrawSort, float pFrame, float tL[3], float tYAngle, float tHeightForCulling, GMOTION * tMOTION, BOOL tLoadSort )
{
    if( This )
        GSOBJECT::DisplaySObject( This, tDrawSort, pFrame, tL, tYAngle, 20.0f, tMOTION, tLoadSort );
}

#define objDraw( o ) { \
    if( o ) { \
        GSOBJECT::DisplaySObject( o, tDrawSort, avt->aAction.aFrame, avt->aAction.aLocation, avt->aAction.aFront, 20.0f, tMOTION, tLoadSort ); \
    } \
}

DrawAvatarHelper::DrawAvatarHelper( void )
{
    mDATA = NULL;
    avt = NULL;
}

DrawAvatarHelper::DrawAvatarHelper( void* avatar_object )
{
	mDATA = avatar_object;
    if(mDATA)
        avt = &((AVATAR_OBJECT*)mDATA)->mDATA;
}


void DrawAvatarHelper::DrawHead( int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort )
{
    if( !mDATA || !avt || !tMOTION ) return;
    
    GSOBJECT* obj = NULL;
    GSOBJECT* hat = NULL;
    GSOBJECT* gmhat = NULL;

    if ( mGAMEOPTION[0].mWarMode == 0 ) {
        if (avt->aCostumeNumber > 0 && avt->aCostumeState == 0)
        {
        }
        else
        {
            if (tg.IsValid()) {
                obj = &mGDATA[0].mHAIR[avt->aPreviousTribe][avt->aGender][avt->aFaceType];
                if (avt->aTribe == 3) {
                    hat = &mGDATA[0].nHAT[avt->aPreviousTribe][avt->aGender][0];
                }
            }
        }
        if (tg.IsValid()) {
            if (avt->aSpecialState == 1)
                gmhat = &mGDATA[0].mGMHAT[avt->aPreviousTribe][avt->aGender][0];
        }
    }
    objDraw( obj );
    objDraw( hat );
    objDraw( gmhat );
}

void DrawAvatarHelper::DrawFace( int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort )
{
    if( !mDATA || !avt || !tMOTION ) return;

    GSOBJECT* obj = NULL;

    if (tg.IsValid()) {
        obj = &mGDATA[0].mFACE[avt->aPreviousTribe][avt->aGender][avt->aFaceType];
    }
    if ( obj ) {
        GSOBJECT::DisplaySObject( obj, tDrawSort, avt->aAction.aFrame, avt->aAction.aLocation, avt->aAction.aFront, 20.0f, tMOTION, tLoadSort );
    }
}

void DrawAvatarHelper::DrawBody( int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort, ITEM_INFO* body )
{
    if( !mDATA || !avt || !tMOTION ) return;

    GSOBJECT* obj = NULL;

    if ( mGAMEOPTION[0].mWarMode > 0 ) {
        if (mGAMEOPTION[0].mWarMode <= 3 && tg.IsValid() ) {
            if ( tg.aTribe != MAX_TRIBE ) {
                obj = &mGDATA[0].mWARMODE[avt->aPreviousTribe][avt->aGender][mGAMEOPTION[0].mWarMode-1];
            }
            else {
                obj = &mGDATA[0].nWARMODE[avt->aPreviousTribe][avt->aGender][mGAMEOPTION[0].mWarMode-1];
            }
        }
    }
    else {
        if ( avt->aCostumeNumber == 0 || avt->aCostumeNumber > 0 && avt->aCostumeState == 1 )
        {
            if ( tg.IsValid() ) {
                if ( tg.aTribe != MAX_TRIBE ) {
                    if( body )
                        obj = &mGDATA[0].mBODY[avt->aPreviousTribe][avt->aGender][body->iDataNumber3D];
                    else
                        obj = &mGDATA[0].mBODY[avt->aPreviousTribe][avt->aGender][0];
                }
                else {
                    if( body )
                        obj = &mGDATA[0].nBODY[avt->aPreviousTribe][avt->aGender][body->iDataNumber3D];
                    else
                        obj = &mGDATA[0].nBODY[avt->aPreviousTribe][avt->aGender][0];
                }
            }
        }
    }
    objDraw( obj );
}

int DAGetCostumeIndex(int aCostumeNumber)
{
    int v48 = -1;
    switch (aCostumeNumber)
    {
    case 301:
    case 302:
    case 303:
    case 346:
    case 347:
    case 348:
    case 388:
    case 389:
    case 390:
        v48 = 0;
        break;
    case 304:
    case 305:
    case 306:
    case 349:
    case 350:
    case 351:
    case 391:
    case 392:
    case 393:
        v48 = 1;
        break;
    case 307:
    case 308:
    case 309:
        v48 = 2;
        break;
    case 310:
    case 311:
    case 312:
    case 352:
    case 353:
    case 354:
        v48 = 3;
        break;
    case 313:
    case 314:
    case 315:
        v48 = 4;
        break;
    case 316:
    case 317:
    case 318:
    case 355:
    case 356:
    case 357:
        v48 = 5;
        break;
    case 319:
    case 320:
    case 321:
    case 358:
    case 359:
    case 360:
        v48 = 6;
        break;
    case 322:
    case 323:
    case 324:
    case 361:
    case 362:
    case 363:
        v48 = 7;
        break;
    case 325:
    case 326:
    case 327:
        v48 = 8;
        break;
    case 328:
    case 329:
    case 330:
        v48 = 9;
        break;
    case 331:
    case 332:
    case 333:
        v48 = 10;
        break;
    case 334:
    case 335:
    case 336:
    case 364:
    case 365:
    case 366:
        v48 = 11;
        break;
    case 337:
    case 338:
    case 339:
    case 367:
    case 368:
    case 369:
    case 17701:
    case 17702:
    case 17703:
        v48 = 12;
        break;
    case 340:
    case 341:
    case 342:
    case 370:
    case 371:
    case 372:
        v48 = 13;
        break;
    case 343:
    case 344:
    case 345:
    case 373:
    case 374:
    case 375:
        v48 = 14;
        break;
    case 376:
    case 377:
    case 378:
    case 7003:
    case 7004:
    case 7005:
        v48 = 15;
        break;
    case 379:
    case 380:
    case 381:
        v48 = 16;
        break;
    case 382:
    case 383:
    case 384:
        v48 = 17;
        break;
    case 385:
    case 386:
    case 387:
        v48 = 18;
        break;
    case 394:
    case 395:
    case 396:
        v48 = 19;
        break;
    case 397:
    case 398:
    case 399:
        v48 = 20;
        break;
    case 2146:
    case 2147:
    case 2148:
        v48 = 21;
        break;
    case 1801:
    case 1802:
    case 1803:
        v48 = 22;
        break;
    case 1891:
    case 1892:
    case 1893:
        v48 = 23;
        break;
    case 18124:
    case 18125:
    case 18126:
        v48 = 24;
        break;
    case 18127:
    case 18128:
    case 18129:
        v48 = 25;
        break;
    case 18130:
    case 18131:
    case 18132:
        v48 = 26;
        break;
    }
    return v48;
}

void DrawAvatarHelper::DrawCostume( int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort )
{
    if( !mDATA || !avt || !tMOTION ) return;
    
    if( mGAMEOPTION[0].mWarMode != 0 || avt->aCostumeState ) return;

    if ( avt->aCostumeNumber > 0 ) {
        int tCostumeIndex = DAGetCostumeIndex( avt->aCostumeNumber );
        if ( tg.IsValid() ) {
            GDATA::DrawCostume( mDATA, tCostumeIndex, tDrawSort, 20.0f, tMOTION, tLoadSort );
        }
    }
}

void DrawAvatarHelper::DrawFoot( int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort, ITEM_INFO* foot )
{
    if( !mDATA || !avt || !tMOTION ) return;

    if( mGAMEOPTION[0].mWarMode > 0 || avt->aCostumeNumber > 0 && avt->aCostumeState == 0 ) return;

    GSOBJECT* obj = NULL;
    
    if ( tg.IsValid() ) {
        if ( tg.aTribe != MAX_TRIBE ) {
            if( foot )
                obj = &mGDATA[0].mFOOT[avt->aPreviousTribe][avt->aGender][foot->iDataNumber3D];
            else
                obj = &mGDATA[0].mFOOT[avt->aPreviousTribe][avt->aGender][0];
        }
        else {
            if( foot )
                obj = &mGDATA[0].nFOOT[avt->aPreviousTribe][avt->aGender][foot->iDataNumber3D];
            else
                obj = &mGDATA[0].nFOOT[avt->aPreviousTribe][avt->aGender][0];
        }
    }
    objDraw( obj );
}

void DrawAvatarHelper::DrawWeapon( int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort, ITEM_INFO* weapon )
{
    if( !mDATA || !avt || !tMOTION ) return;

    GSOBJECT* obj = NULL;
    GSOBJECT* objArr0 = NULL;
    GSOBJECT* objArr1 = NULL;
    GSOBJECT* objArr2 = NULL;
    GSOBJECT* objArr3 = NULL;
    
    if ( mGAMEOPTION[0].mWarMode > 0 ) {
        if ( mGAMEOPTION[0].mWarMode <= 3 && tg.IsValid() ) {
            objArr0 = mGDATA[0].mWARMODE[avt->aPreviousTribe][avt->aGender];
        }
    }
    else {
        if ( tg.IsValid() ) {
            objArr1 = mGDATA[0].mWEAPON1[avt->aPreviousTribe][avt->aGender];
            objArr2 = mGDATA[0].mWEAPON2[avt->aPreviousTribe][avt->aGender];
            objArr3 = mGDATA[0].mWEAPON3[avt->aPreviousTribe][avt->aGender];
        }
    }
    if ( objArr0 || objArr1 || objArr2 || objArr3 ) {

        if ( weapon )
        {
            switch ( weapon->iSort )
            {
            case 13:
            case 16:
            case 19:
                if ( objArr1 )
                    obj = &objArr1[weapon->iIndex-1];
                else
                    obj = &objArr0[3];
                break;
            case 14:
            case 17:
            case 20:
                if ( objArr2 )
                    obj = &objArr2[weapon->iIndex-1];
                else
                    obj = &objArr0[4];
                break;
            case 15:
            case 18:
            case 21:
                if ( objArr3 )
                    obj = &objArr3[weapon->iIndex-1];
                else
                    obj = &objArr0[5];
                break;
            }
        }
    }
    objDraw( obj );
}

void DrawAvatarHelper::DrawPet( int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort )
{
    if( !mDATA || !avt || !tMOTION ) return;

}

void DrawAvatarHelper::DrawMount( int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort )
{
    if( !mDATA || !avt || !tMOTION ) return;

}

void DrawAvatarHelper::DrawHalo( int tDrawSort, BOOL tLoadSort )
{
}

void DrawAvatarHelper::DrawRebirth( int tDrawSort, BOOL tLoadSort )
{
    float tCoord[3], tAngle[3];
    int pFrame;
    GMOBJECT* obj;
    OBJECT_FOR_AVATAR* avt = &((AVATAR_OBJECT*)mDATA)->mDATA;
    if ( avt->aRebirthNum > 0 )
    {
        obj = 0;
        switch ( avt->aRebirthNum )
        {
        case 1:
            obj = &mGDATA[0].mMOB_005[208];
            break;
        case 2:
            obj = &mGDATA[0].mMOB_005[209];
            break;
        case 3:
            obj = &mGDATA[0].mMOB_005[210];
            break;
        case 4:
            obj = &mGDATA[0].mMOB_005[211];
            break;
        case 5:
            obj = &mGDATA[0].mMOB_005[212];
            break;
        case 6:
            obj = &mGDATA[0].mMOB_005[213];
            break;
        case 7:
            obj = &mGDATA[0].mMOB_005[214];
            break;
        case 8:
            obj = &mGDATA[0].mMOB_005[215];
            break;
        case 9:
            obj = &mGDATA[0].mMOB_005[216];
            break;
        case 10:
            obj = &mGDATA[0].mMOB_005[220];
            break;
        case 11:
            obj = &mGDATA[0].mMOB_005[221];
            break;
        case 12:
            obj = &mGDATA[0].mMOB_005[222];
            break;
        }
        if ( obj )
        {
            pFrame = GMOBJECT::GetTotalFrameNum( obj, 0 );
            if ( pFrame > 0 )
            {
                tCoord[0] = avt->aAction.aLocation[0];
                tCoord[1] = avt->aAction.aLocation[1];
                if ( mMAIN[0].mMainMode == 6 )
                {
                    if ( avt->aAnimalNumber && !avt->aAnimalAbsorbState )
                        tCoord[1] += 7.0f;
                }
                tCoord[2] = avt->aAction.aLocation[2];
                tAngle[0] = 0.0f;
                tAngle[1] = avt->aAction.aFront;
                tAngle[2] = 0.0f;
                GMOBJECT::DisplayMObject( obj, tDrawSort, my.GetNewFrame(pFrame), tCoord, tAngle, mMAIN[0].mMainMode == 4 ? 1 : tLoadSort );
            }
        }
    }
}

void DrawAvatarHelper::DrawItemSetEffect( int tDrawSort, BOOL tLoadSort )
{
}

void DrawAvatarHelper::DrawAll( int tDrawSort, BOOL tLoadSort )
{
    if( !mDATA || !avt ) return;

    ITEM_INFO* tCape;
    ITEM_INFO* tArmor = ITEM::Search( avt->aEquipForView[EARMOR][0] );
    ITEM_INFO* tFoot = ITEM::Search( avt->aEquipForView[EBOOTS][0] );
    ITEM_INFO* tWeapon = ITEM::Search( avt->aEquipForView[EWEAPON][0] );
    ITEM_INFO* tPet;
    ITEM_INFO* tDeco1;
    ITEM_INFO* tDeco2;
    ITEM_INFO* tDeco3;
    ITEM_INFO* tDeco4;
    GMOTION* tMOTION;
    

    tg.Set( avt );
    
    tMOTION = GDATA::ReturnCharacterMotion( avt->aPreviousTribe, avt->aGender, avt->aAction.aType, avt->aAction.aSort, avt->aLevel1, avt->aLevel2, avt->aAnimalNumber, avt->aAnimalAbsorbState );

    DrawMount( tDrawSort, tMOTION, tLoadSort );

    if ( mGAMEOPTION[0].mWarMode > 0 ) {
        DrawHead( tDrawSort, tMOTION, tLoadSort );
        DrawFace( tDrawSort, tMOTION, tLoadSort );
        DrawBody( tDrawSort, tMOTION, tLoadSort, tArmor );
        DrawWeapon( tDrawSort, tMOTION, tLoadSort, tWeapon );
    }
    else {
        DrawHead( tDrawSort, tMOTION, tLoadSort );
        DrawFace( tDrawSort, tMOTION, tLoadSort );
        DrawBody( tDrawSort, tMOTION, tLoadSort, tArmor );
        DrawCostume( tDrawSort, tMOTION, tLoadSort );
        DrawFoot( tDrawSort, tMOTION, tLoadSort, tFoot );
        DrawWeapon( tDrawSort, tMOTION, tLoadSort, tWeapon );
        DrawPet( tDrawSort, tMOTION, tLoadSort );
        DrawHalo( tDrawSort, tLoadSort );
        DrawRebirth( tDrawSort, tLoadSort );
        DrawItemSetEffect( tDrawSort, tLoadSort );
    }
}