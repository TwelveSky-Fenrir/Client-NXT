#include "H01_Platform.h"
#include "H02_GNetwork.h"
#include "H07_GUI.h"

#include "Protocol/ZONE.h"
#include "function.h"
#include "use_inventory.h"

#undef wAvatar

#define ZCRECV( name ) ZC_##name *r = (ZC_##name *)&mNETWORK->mBuffer[0]

#define wAvatar mMYINFO->mUseAvatar
#define mInventory wAvatar.aInventory
#define wInvenSocket wAvatar.aInvenSocket

#define SetInv( tPage, tIndex, v0, v1, v2, v3, v4, v5 ) \
{ \
    mInventory[tPage][tIndex][0] = v0; \
    mInventory[tPage][tIndex][1] = v1; \
    mInventory[tPage][tIndex][2] = v2; \
    mInventory[tPage][tIndex][3] = v3; \
    mInventory[tPage][tIndex][4] = v4; \
    mInventory[tPage][tIndex][5] = v5; \
}
#define SetInvSock( tPage, tIndex, v0, v1, v2 )  \
{ \
    wInvenSocket[tPage][tIndex][0] = v0; \
    wInvenSocket[tPage][tIndex][1] = v1; \
    wInvenSocket[tPage][tIndex][2] = v2; \
}
#define ClearInv( tPage, tIndex )  \
{ \
    SetInv( tPage, tIndex, 0, 0, 0, 0, 0, 0 ); \
    SetInvSock( tPage, tIndex, 0, 0, 0 ); \
    wAvatar.aInvenExpireDate[tPage][tIndex] = 0;\
}
#define wClearInv() SetInv( r->tPage, r->tIndex, 0, 0, 0, 0, 0, 0 )
#define wClearInvenSocket() SetInvSock( r->tPage, r->tIndex, 0, 0, 0 )

void PrintBasic(int msgId)
{
    mBASICUI->Insert1(msgId, mFONTCOLOR->mSystemColor[0]);
}
void PrintBasic(char* msg)
{
    mBASICUI->Insert1(msg, mFONTCOLOR->mSystemColor[0]);
}
void PrintBasic(int msgId, DWORD color)
{
    mBASICUI->Insert1(msgId, color);
}
void PrintBasic(char* msg, DWORD color)
{
    mBASICUI->Insert1(msg, color);
}
void PrintBasic2999(int iIndex, char* tString)
{
    ITEM_INFO* i = mITEM->Search(iIndex);
    if (i && (i->iSort == 2 || i->iSort == 99))
    {
        sprintf(tString, mMESSAGE->Return(2999), i->iName);
    }
    else
    {
        sprintf(tString, "??? %s", "you have used the item");
    }
    mBASICUI->Insert1(tString, mFONTCOLOR->mSystemColor[0]);
}

void SetPlaySound(int idx)
{
    GSOUND::Play(&mGDATA->mSOUND_05[idx], 0, 100, 1);
}

#define bsprintf( fmt, ... ) sprintf( tString, fmt, __VA_ARGS__ ); PrintBasic( tString, mFONTCOLOR->mSystemColor[0] )
#define PRINT_INUM( num ) { sprintf( tString, mMESSAGE->Return(num), ttItem->iName ); PrintBasic( tString, mFONTCOLOR->mSystemColor[0] ); }
#define P2999 PRINT_INUM(2999)
#define P3000 PRINT_INUM(3000)

void DecreaseQuantity(int iIndex, int tPage, int tIndex, int msgId, int soundId = 296)
{
    ITEM_INFO* i = mITEM->Search(iIndex);
    if (i && (i->iSort == 2 || i->iSort == 99))
    {
        wAvatar.aInventory[tPage][tIndex][3]--;
    }
    else
    {
        wAvatar.aInventory[tPage][tIndex][3] = 0;
    }

    if (wAvatar.aInventory[tPage][tIndex][3] < 1)
    {
        ClearInv(tPage, tIndex);
    }

    PrintBasic(msgId);
    SetPlaySound(soundId);
}

void DecreaseQuantity2999(int iIndex, int tPage, int tIndex, char *tString, int soundId = 296)
{
    ITEM_INFO* i = mITEM->Search(iIndex);
    if (i)
    {
        if((i->iSort == 2 || i->iSort == 99))
            wAvatar.aInventory[tPage][tIndex][3]--;
        else
            wAvatar.aInventory[tPage][tIndex][3] = 0;
        sprintf(tString, mMESSAGE->Return(2999), i->iName);
    }
    else
    {
        wAvatar.aInventory[tPage][tIndex][3] = 0;
        sprintf(tString, "??? %s", "you have used the item");
    }
    if (wAvatar.aInventory[tPage][tIndex][3] < 1)
    {
        ClearInv(tPage, tIndex);
    }
    PrintBasic(tString, mFONTCOLOR->mSystemColor[0]);
    SetPlaySound(soundId);
}
void DecreaseQuantity2999UseCount(ITEM_INFO* i, int tPage, int tIndex, char *tString, int tQuantity, int soundId = 296)
{
    char tString2[1000] = {0,};
    if (!i || i->iSort != 99)
    {
        return;
    }

    sprintf(tString2, "%dx ", tQuantity);
    sprintf(tString, mMESSAGE->Return(2999), i->iName);
    strcat(tString2, tString);

    wAvatar.aInventory[tPage][tIndex][3] -= tQuantity;
    if (wAvatar.aInventory[tPage][tIndex][3] < 1)
    {
        ClearInv(tPage, tIndex);
    }
    PrintBasic(tString2, mFONTCOLOR->mSystemColor[0]);
    SetPlaySound(soundId);
}

//void BoxChangeItem(int iIndex, int tPage, int tIndex, int msgId, int quantity = 1, int soundId = 296)
//{
//    ITEM_INFO* i = mITEM->Search(iIndex);
//    if (i && (i->iSort == 2 || i->iSort == 99))
//    {
//        wAvatar.aInventory[tPage][tIndex][3] = quantity;
//    }
//    else
//    {
//        wAvatar.aInventory[tPage][tIndex][3] = 0;
//    }
//    PrintBasic(msgId);
//    SetPlaySound(soundId);
//}
//void BoxChangeItem2999(int iIndex, int tPage, int tIndex, char *tString, int soundId = 296)
//{
//    ITEM_INFO* i = mITEM->Search(iIndex);
//
//    wAvatar.aInventory[tPage][tIndex][3] = 0;
//    if (i)
//    {
//        if ((i->iSort == 2 || i->iSort == 99))
//            wAvatar.aInventory[tPage][tIndex][3] = 1;
//        else
//            sprintf(tString, mMESSAGE->Return(2999), i->iName);
//    }
//    else
//    {
//        sprintf(tString, "%s", "you have used the item");
//    }
//    wAvatar.aInventory[tPage][tIndex][4] = 0;
//    PrintBasic(tString, mFONTCOLOR->mSystemColor[0]);
//    SetPlaySound(soundId);
//}

void RemoveItem(int iIndex, int tPage, int tIndex, int msgId, int soundId = 296)
{
    ClearInv(tPage, tIndex);

    PrintBasic(msgId);
    SetPlaySound(soundId);
}

void RemoveItem2999(int iIndex, int tPage, int tIndex, char* tString, int soundId = 296)
{
    ClearInv(tPage, tIndex);

    ITEM_INFO* i = mITEM->Search(iIndex);
    if (i)
    {
        sprintf(tString, mMESSAGE->Return(2999), i->iName );
        PrintBasic(tString, mFONTCOLOR->mSystemColor[0]);
    }
    SetPlaySound(soundId);
}

void W_USE_INVENTORY_ITEM_RECV()
{
    int l;
    int m;
    ITEM_INFO *ttItem;
    int v682;
    SKILL_INFO *tSKILL_INFO;
    int index01;
    int v687;
    int i;
    int tEquipIndex;
    int v698;
    char tString[1000];

    ZCRECV(USE_INVENTORY_ITEM_RECV);

    int tEquip[4] = {0,0,0,0};
    int tEquipSocketGem[3] = {0,0,0};
    int tEquipExpire = 0;
    mMYINFO->mCheckSendItemPacket = 0;


    ttItem = mITEM->Search(wAvatar.aInventory[r->tPage % 100][r->tIndex % 100][0]);
    if ( !ttItem )
        return;

    int tSoundId = 0;

    switch (ttItem->iSort)
    {
    #ifdef WUSE_ITEM_SKILL_SCROLL
    case 5:
        if (r->tResult != 0)
            return;
        tSKILL_INFO = mSKILL->Search(ttItem->iGainSkillNumber);
        if (!tSKILL_INFO)
            return;

        tSoundId = 281;
        switch (tSKILL_INFO->sType)
        {
        case 1:
            for (index01 = 0; index01 < 10 && wAvatar.aSkill[index01][0] >= 1; ++index01)
                ;
            if (index01 == 10)
                return;
            break;
        case 2:
            for (index01 = 20; index01 < 30 && wAvatar.aSkill[index01][0] >= 1; ++index01)
                ;
            if (index01 == 30)
            {
                return;
            }
            switch (tSKILL_INFO->sAttackType)
            {
            case 2:
            case 3:
            case 4:
            case 5:
                tSoundId = 280 + tSKILL_INFO->sAttackType;
                break;
            default:
                return;
            }
            break;
        case 3:
            for (index01 = 10; index01 < 20 && wAvatar.aSkill[index01][0] >= 1; ++index01)
                ;
            if (index01 != 20)
                break;
            for (index01 = 30; index01 < 40 && wAvatar.aSkill[index01][0] >= 1; ++index01)
                ;
            if (index01 != 40)
                break;
            return;
        case 4:
            for (index01 = 10; index01 < 20 && wAvatar.aSkill[index01][0] >= 1; ++index01)
                ;
            if (index01 != 20)
                break;
            for (index01 = 30; index01 < 40 && wAvatar.aSkill[index01][0] >= 1; ++index01)
                ;
            if (index01 != 40)
                break;
            return;
        default:
            return;
        }

        wAvatar.aSkillPoint -= tSKILL_INFO->sLearnSkillPoint;
        wAvatar.aSkill[index01][0] = tSKILL_INFO->sIndex;
        wAvatar.aSkill[index01][1] = tSKILL_INFO->sLearnSkillPoint;
        RemoveItem(ttItem->iIndex, r->tPage, r->tIndex, 425, tSoundId);
        if (index01 >= 10)
        {
            if (index01 >= 20)
            {
                if (index01 < 30)
                    mSKILLUI->Set(2);
            }
            else
            {
                mSKILLUI->Set(1);
            }
        }
        else
        {
            mSKILLUI->Set(0);
        }
        return;
    #endif

    #ifdef WUSE_ITEM_EQUIP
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
    #ifdef MG5ORIGIN
    case 28:
    case 29:
    case 31:
    case 32:
    case 33:
    #endif
        if (r->tResult)
            return;
        tEquipIndex = ttItem->iEquipInfo[1] - 2;
        if (tEquipIndex >= 0 && tEquipIndex <= 12)
        {
            CopyMemory(tEquip, wAvatar.aEquip[tEquipIndex], sizeof(tEquip));
            CopyMemory(tEquipSocketGem, wAvatar.aEquipSocket[tEquipIndex], sizeof(tEquipSocketGem));
            tEquipExpire = wAvatar.aEquipExpireDate[tEquipIndex];


            wAvatar.aEquip[tEquipIndex][0] = wAvatar.aInventory[r->tPage][r->tIndex][0];
            wAvatar.aEquip[tEquipIndex][1] = wAvatar.aInventory[r->tPage][r->tIndex][3];
            wAvatar.aEquip[tEquipIndex][2] = wAvatar.aInventory[r->tPage][r->tIndex][4];
            wAvatar.aEquip[tEquipIndex][3] = wAvatar.aInventory[r->tPage][r->tIndex][5];
            CopyMemory(wAvatar.aEquipSocket[tEquipIndex], wAvatar.aInvenSocket[r->tPage][r->tIndex], sizeof(tEquipSocketGem));
            wAvatar.aEquipExpireDate[tEquipIndex] = wAvatar.aInvenExpireDate[r->tPage][r->tIndex];


            mPLAY->mAVATAR_OBJECT[0].mDATA.aEquipForView[tEquipIndex][0] = wAvatar.aEquip[tEquipIndex][0];
            mPLAY->mAVATAR_OBJECT[0].mDATA.aEquipForView[tEquipIndex][1] = wAvatar.aEquip[tEquipIndex][2];
            wAvatar.aInventory[r->tPage][r->tIndex][0] = tEquip[0];
            wAvatar.aInventory[r->tPage][r->tIndex][3] = tEquip[1];
            wAvatar.aInventory[r->tPage][r->tIndex][4] = tEquip[2];
            wAvatar.aInventory[r->tPage][r->tIndex][5] = tEquip[3];
            wAvatar.aInvenSocket[r->tPage][r->tIndex][0] = tEquipSocketGem[0];
            wAvatar.aInvenSocket[r->tPage][r->tIndex][1] = tEquipSocketGem[1];
            wAvatar.aInvenSocket[r->tPage][r->tIndex][2] = tEquipSocketGem[2];
            wAvatar.aInvenExpireDate[r->tPage][r->tIndex] = tEquipExpire;

            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aType = 2 * mFACTOR->GetWeaponClass3();
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
            mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
            if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue > mFACTOR->GetMaxLife())
                mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = mFACTOR->GetMaxLife();
            mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
            if (mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue > mFACTOR->GetMaxMana())
                mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue = mFACTOR->GetMaxMana();
            //if (ttItem->iIndex >= 2410 && ttItem->iIndex <= 2421)
            //{
            //    PrintBasic(2643);
            //}
        }

        return;
    case 23://Mix Skill
    case 24:
        if (r->tResult)
        {
            P3000;
            return;
        }
        i = ttItem->iSort - 23;
        wAvatar.aMixSkill[i][r->tValue] = ttItem->iIndex;
        mMIXSKILLUI->Set(i);
        RemoveItem2999(ttItem->iIndex, r->tPage, r->tIndex, tString );
        return;
    case 26://Bottle
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aBottle[r->tValue] = ttItem->iIndex;
        wAvatar.aBottleCount[r->tValue] = 30;
        mDRUNKUI->Set();
        RemoveItem2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;
    #endif
    }
    
    int msgId = 0, msgId2 = 0, tAddTime, tAddTime2;
    #ifdef WUSE_ITEM_FASHION
    if (IsValidCostume(ttItem->iIndex))
    {
        if (r->tResult)
        {
            PrintBasic(1869);
            return;
        }

        wAvatar.aCostume[r->tValue] = ttItem->iIndex;
        #ifdef USE_ENCHANT_COSTUME
        wAvatar.aCostumeDate[r->tValue] = wAvatar.aInventory[r->tPage][r->tIndex][4];
        #endif
        wAvatar.aCostumeExpireDate[r->tValue] = wAvatar.aInvenExpireDate[r->tPage][r->tIndex];
        RemoveItem(ttItem->iIndex, r->tPage, r->tIndex, 1517);
        return;
    }
    #endif
    if (IsValidStellarCore(ttItem->iIndex))
    {
        if (r->tResult)
        {
            PrintBasic("[SYSTEM] You have failed to register your Core.");
            return;
        }

        wAvatar.aStellarCore[r->tValue] = ttItem->iIndex;
        wAvatar.aStellarCoreExpireDate[r->tValue] = wAvatar.aInvenExpireDate[r->tPage][r->tIndex];
        RemoveItem(ttItem->iIndex, r->tPage, r->tIndex, 1517);
        return;
    }

    switch ( ttItem->iIndex )
    {

    #ifdef WUSE_ITEM_1109
    case 1026:        
        #ifndef MG5ORIGIN
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 290, 296);
        #else
        SetPlaySound(296);
        PrintBasic(290);
        #endif
        return;
    case 1109:
        #ifndef MG5ORIGIN
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 902);
        #else
        SetPlaySound(341);
        PrintBasic(902);
        #endif
        return;
    case 1224:
        #ifndef MG5ORIGIN
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString, 341);
        #else
        SetPlaySound(341);
        PrintBasic2999(ttItem->iIndex, tString);
        #endif
        return;
    #endif

    #ifdef WUSE_ITEM_566        
    case 566://[Faction Notice Scroll]
        if (r->tResult)
            return;
        wAvatar.aTribeNotifyNum += 5;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 2115);
        return;
    #endif

	#ifdef WUSE_ITEM_567
    case 567://Proxy Shop(1d)
    case 592://Proxy Shop(7d)
    case 8422://Proxy Shop(1d)
    case 8423://Proxy Shop(7d)
        if (r->tResult)
            return;
        wAvatar.aProxyShopDate = r->tValue;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 1893);
        return;
    #endif
        
    #ifdef WUSE_ITEM_593
    case 593://Preserve Charm
    case 1218:
        if (r->tResult)
            return;
        ++wAvatar.aProtectForRefine;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 1901);
        return;
    #endif

    #ifdef WUSE_ITEM_611
    case 611: //Rejuvenation Elixir(3%)
    case 612: //Rejuvenation Elixir(1%)
    case 652: //Rejuvenation Elixir(5%)
    case 8426://Rejuvenation Elixir(1%)
    case 8427://Rejuvenation Elixir(3%)
    case 8428://Rejuvenation Elixir(5%)
    case 17040: //Rejuvenation Elixir(100%)
    case 17041: //Rejuvenation Elixir(100%)
        switch (r->tResult)
        {
        case 0:
            if (wAvatar.aAnimalIndex < MAX_AVATAR_ANIMAL_NUM)
            {
                PrintBasic(2186);
                return;
            }
            wAvatar.aAnimalExpActivity[wAvatar.aAnimalIndex % MAX_AVATAR_ANIMAL_NUM] = r->tValue;
            DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
            break;
        case 1:
            PrintBasic(2555);
            break;
        case 2:
            PrintBasic(2164);
            break;
        }
        return;
    #endif

    #ifdef WUSE_ITEM_886
    case 886: //M33 reset scroll //g11 reset scroll
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aVit = 1;
        wAvatar.aStr = 1;
        wAvatar.aInt = 1;
        wAvatar.aDex = 1;
        wAvatar.aStatPoint = 1775;
        wAvatar.aExp2 = 0;
        wAvatar.aLevel2 = 0;
        wAvatar.aRebirthNum = 0;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aLevel2 = 0;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aRebirthNum = 0;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue = 0;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue > mFACTOR->GetMaxLife())
            mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = mFACTOR->GetMaxLife();
        mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue > mFACTOR->GetMaxMana())
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue = mFACTOR->GetMaxMana();
        RemoveItem2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;
    #endif
        
    //#ifdef WUSE_ITEM_800
    //case 800:
    //    wInventory[r->tPage][r->tIndex][0] = r->tValue;
    //    wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
    //    BoxChangeItem2999(r->tValue, r->tPage, r->tIndex, tString);
    //    return;
    //#endif

    #ifdef WUSE_ITEM_506
    case 506://vit potion 1x
    case 17038:
    case 1017:
    case 636://vit potion 10x
    case 17026:
    case 801://vit potion 1x g12
        if (r->tResult)
        {
            P3000;
            return;
        }
        tAddTime = 1;
        switch (ttItem->iIndex)
        {
        case 636:
        case 17026:
            tAddTime = 10;
            break;
        }

        wAvatar.aEatLifePotion += tAddTime;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;

    case 507://mana potion 1x
    case 1018:
    case 17039:
    case 637://mana potion 10x
    case 17027:
    case 802://mana potion 1x g12
        if (r->tResult)
        {
            P3000;
            return;
        }
        tAddTime = 1;
        switch (ttItem->iIndex)
        {
        case 637:
        case 17027:
            tAddTime = 10;
            break;
        }
        wAvatar.aEatManaPotion += tAddTime;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxMana();
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;

    case 508://dex potion 1x
    case 1093:
    case 639://dex potion 10x
    case 17029:
    case 804://dex potion 1x g12
        if (r->tResult)
        {
            P3000;
            return;
        }
        tAddTime = 1;
        switch (ttItem->iIndex)
        {
        case 639:
        case 17029:
            tAddTime = 10;
            break;
        }
        wAvatar.aEatDexPotion += tAddTime;
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;

    case 509://str potion 1x
    case 1092:
    case 638://str potion 10x
    case 17028:
    case 803://str potion 1x g12
        if (r->tResult)
        {
            P3000;
            return;
        }
        tAddTime = 1;
        switch (ttItem->iIndex)
        {
        case 638:
        case 17028:
            tAddTime = 10;
            break;
        }
        wAvatar.aEatStrPotion += tAddTime;
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;

    case 578://E.Damage Elixir 1x
    case 579://E.Defense Elixir 1x
    case 640://E.Damage potion 10x
    case 641://E.Defense potion 10x
    case 805://E.Damage Elixir 1x g12
    case 806://E.Defense Elixir 1x g12
        if (r->tResult)
        {
            P3000;
            return;
        }
        tAddTime = 1;
        switch (ttItem->iIndex)
        {
        case 640:
            tAddTime = 10000;
            break;
        case 641:
            tAddTime = 10;
            break;
        case 578:
        case 805:
            tAddTime = 1000;
            break;
        case 579:
        case 806:
            tAddTime = 1;
            break;
        }
        wAvatar.aEatElePotion += tAddTime;
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;

    #ifdef USE_ELIXIR_EXTRA
    case 651:
        if (!r->tResult)
        {
            wAvatar.aEatStrPotion = 200;
            wAvatar.aEatDexPotion = 200;
            wAvatar.aEatManaPotion = 200;
            wAvatar.aEatLifePotion = 200;
            mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
            mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
            ClearInv(r->tPage, r->tIndex);
            GSOUND::Play(&mGDATA->mSOUND_05[341], 0, 100, 1);
            P2999;
        }
        return;
    case 1116:
        if (!r->tResult)
        {
            --wAvatar.aEatLifePotion;
            wAvatar.aInventory[r->tPage][r->tIndex][0] = 1017;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
            if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue > mFACTOR->GetMaxLife())
                mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = mFACTOR->GetMaxLife();
            mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
            if (mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue > mFACTOR->GetMaxMana())
                mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue = mFACTOR->GetMaxMana();
            SetPlaySound(296);
            PrintBasic(1387);
        }
        return;
    case 1117:
        if (!r->tResult)
        {
            --wAvatar.aEatManaPotion;
            wAvatar.aInventory[r->tPage][r->tIndex][0] = 1018;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
            if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue > mFACTOR->GetMaxLife())
                mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = mFACTOR->GetMaxLife();
            mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
            if (mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue > mFACTOR->GetMaxMana())
                mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue = mFACTOR->GetMaxMana();
            SetPlaySound(296);
            PrintBasic(1388);
        }
        return;
    case 1182:
        if (!r->tResult)
        {
            --wAvatar.aEatDexPotion;
            wAvatar.aInventory[r->tPage][r->tIndex][0] = 1093;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            PrintBasic(1389);
        }
        return;
    case 1183:
        if (!r->tResult)
        {
            --wAvatar.aEatStrPotion;
            wAvatar.aInventory[r->tPage][r->tIndex][0] = 1092;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            PrintBasic(1390);
        }
        return;
    #endif

    #endif

    #ifdef WUSE_ITEM_1027
    case 1027: //Book of Amnesia,Skill Reset Scroll,Delete all skills
        if (r->tResult)
            return;

        for (index01 = 0; index01 < MAX_SKILL_SLOT_NUM; ++index01)
        {
            if (wAvatar.aSkill[index01][0] >= 1 && wAvatar.aSkill[index01][0] != 139 && wAvatar.aSkill[index01][0] != 140 && wAvatar.aSkill[index01][0] != 141 && wAvatar.aSkill[index01][0] != 142 && wAvatar.aSkill[index01][0] != 143 && wAvatar.aSkill[index01][0] != 144 && wAvatar.aSkill[index01][0] != 145 && wAvatar.aSkill[index01][0] != 146 && wAvatar.aSkill[index01][0] != 147 && wAvatar.aSkill[index01][0] != 148 && wAvatar.aSkill[index01][0] != 149 && wAvatar.aSkill[index01][0] != 150)
            {
                wAvatar.aSkillPoint += wAvatar.aSkill[index01][1];
                wAvatar.aSkill[index01][0] = 0;
                wAvatar.aSkill[index01][1] = 0;
            }
        }
        for (index01 = 0; index01 < MAX_HOT_KEY_PAGE; ++index01)
        {
            for (i = 0; i < MAX_HOT_KEY_NUM; ++i)
            {
                if (wAvatar.aHotKey[index01][i][2] == 1 && wAvatar.aHotKey[index01][i][0] != 139 && wAvatar.aHotKey[index01][i][0] != 140 && wAvatar.aHotKey[index01][i][0] != 141 && wAvatar.aHotKey[index01][i][0] != 142 && wAvatar.aHotKey[index01][i][0] != 143 && wAvatar.aHotKey[index01][i][0] != 144 && wAvatar.aHotKey[index01][i][0] != 145 && wAvatar.aHotKey[index01][i][0] != 146 && wAvatar.aHotKey[index01][i][0] != 147 && wAvatar.aHotKey[index01][i][0] != 148 && wAvatar.aHotKey[index01][i][0] != 149 && wAvatar.aHotKey[index01][i][0] != 150)
                {
                    wAvatar.aHotKey[index01][i][0] = 0;
                    wAvatar.aHotKey[index01][i][1] = 0;
                    wAvatar.aHotKey[index01][i][2] = 0;
                }
            }
        }
        for (m = 0; m < MAX_AUTO_BUFF_SKILL_NUM; ++m)
        {
            wAvatar.aAutoBuffSkill[m][0] = 0;
            wAvatar.aAutoBuffSkill[m][1] = 0;
        }
        for (index01 = 0; index01 < MAX_AUTO_HUNT_ATK_SKILL_NUM; ++index01)
        {
            for (i = 0; i < MAX_AUTO_HUNT_ATK_SKILL_VAL; ++i)
                wAvatar.aAutoHunt.attack_type[index01][i] = 0;
        }
        for (index01 = 0; index01 < MAX_AUTO_HUNT_BUFF_SKILL_NUM; ++index01)
        {
            for (i = 0; i < MAX_AUTO_HUNT_BUFF_SKILL_VAL; ++i)
                wAvatar.aAutoHunt.buff_store[index01][i] = 0;
        }
        mMYINFO->mHotKeyIndex = -1;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 294);
        return;
    //case 1028:
    //    if (!r->tResult)
    //    {
    //        wAvatar.aStatPoint = wAvatar.aStatPoint + wAvatar.aDex + wAvatar.aInt + wAvatar.aStr + wAvatar.aVit - 4;
    //        wAvatar.aVit = 1;
    //        wAvatar.aStr = 1;
    //        wAvatar.aInt = 1;
    //        wAvatar.aDex = 1;
    //        mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = 1;
    //        mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue = 0;
    //        ClearInv(r->tPage, r->tIndex);
    //        SetPlaySound(296);
    //        PrintBasic(292);
    //        mSTATUSUI->Set();
    //    }
    //    return;
    #endif

    #ifdef WUSE_ITEM_1066
    case 1066:
        if (r->tResult)
            return;
        for (index01 = 0; index01 < MAX_HOT_KEY_PAGE; ++index01)
        {
            for (i = 0; i < MAX_HOT_KEY_NUM; ++i)
            {
                if (wAvatar.aHotKey[index01][i][2] == 1 && wAvatar.aHotKey[index01][i][0] == wAvatar.aSkill[r->tValue][0])
                {
                    wAvatar.aHotKey[index01][i][0] = 0;
                    wAvatar.aHotKey[index01][i][1] = 0;
                    wAvatar.aHotKey[index01][i][2] = 0;
                }
            }
        }
        for (l = 0; l < MAX_AUTO_BUFF_SKILL_NUM; ++l)
        {
            if (wAvatar.aSkill[r->tValue][0] == wAvatar.aAutoBuffSkill[l][0])
            {
                wAvatar.aAutoBuffSkill[l][0] = 0;
                wAvatar.aAutoBuffSkill[l][1] = 0;
            }
        }
        for (index01 = 0; index01 < MAX_AUTO_HUNT_ATK_SKILL_NUM; ++index01)
        {
            for (i = 0; i < MAX_AUTO_HUNT_ATK_SKILL_VAL; ++i)
                wAvatar.aAutoHunt.attack_type[index01][i] = 0;
        }
        for (index01 = 0; index01 < MAX_AUTO_HUNT_BUFF_SKILL_NUM; ++index01)
        {
            for (i = 0; i < MAX_AUTO_HUNT_BUFF_SKILL_NUM; ++i)
                wAvatar.aAutoHunt.buff_store[index01][i] = 0;
        }
        wAvatar.aSkillPoint += wAvatar.aSkill[r->tValue][1];
        wAvatar.aSkill[r->tValue][0] = 0;
        wAvatar.aSkill[r->tValue][1] = 0;
        mMYINFO->mHotKeyIndex = -1;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 641);
        return;
    #endif

    //#ifdef WUSE_ITEM_1035
    //case 1035: //Lucky Ticket
    //case 1036: //Big Lucky Ticket
    //case 1037: //God Lucky Ticket
    //case 17124: //
    //    if (r->tResult)
    //    {
    //        PrintBasic(612);
    //        return;
    //    }
    //    wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
    //    wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
    //    wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
    //    wAvatar.aInventory[r->tPage][r->tIndex][5] = 100000001 + (ttItem->iIndex - 1035);
    //    BoxChangeItem(r->tValue, r->tPage, r->tIndex, 613 + (ttItem->iIndex - 1035));
    //    return;
    //#endif

    #ifdef WUSE_ITEM_1075
    case 1075:
    case 1076:
    case 1077:
    case 1078:
        tAddTime = ttItem->iIndex - 1075 + 792;
        tAddTime2 = ttItem->iIndex - 1075 + 796;
        if (r->tResult)
        {
            PrintBasic(tAddTime);
            return;
        }
        RemoveItem(ttItem->iIndex, r->tPage, r->tIndex, tAddTime2);
        return;
    #endif
        
    #ifdef WUSE_ITEM_1041
    case 539://[Superior Pill]
    case 1041:
    case 1421:
    case 1359://[Superior Pill] x30hrs.
        if (r->tResult)
            return;
        tAddTime = 180;
        if (ttItem->iIndex == 1359)
            tAddTime *= 10;

        wAvatar.aDoubleExpTime1 += tAddTime;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 296);
        return;
    #endif
        
	#ifdef WUSE_ITEM_1436
	case 1436: //EXP Pill(L) 
	#ifdef ONLINE_FOR_DS
	case 99401:
	#endif
	case 1458: //EXP Pill(L) cant trade
	case 1438: //EXP Pill(M)
	case 1439: //EXP Pill(S)
	case 7001: //EXP Pill(L)
	case 7012: //EXP Pill(S)
    case 8414: //EXP Pill(L)
        if (r->tResult)
            return;

        tAddTime = 180;
		switch ( ttItem->iIndex )
		{
		case 1438: tAddTime = 108; break;
		case 1439:
        case 7012:
            tAddTime =  36; break;
		}
        wAvatar.aDoubleExpTime2 += tAddTime;
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;
    #endif
        
	#ifdef WUSE_ITEM_1045
    case 1045: //Fortune Pouch
        if (r->tResult)
        {
            PrintBasic(487);
            return;
        }
        sprintf(tString, mMESSAGE->Return(2997), r->tValue - wAvatar.aMoney);
        wAvatar.aMoney = r->tValue;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 488);// 193);
        PrintBasic(tString);
        return;
    #endif
        
	#ifdef WUSE_ITEM_1047
    case 1047: //Heavenly Charm(L)//Elite Dungeon Ticket(L)
    case 1097: //Heavenly Charm(M)//Elite Dungeon Ticket(M)
    case 1098: //Heavenly Charm(S)//Elite Dungeon Ticket(S)
        if (r->tResult)
            return;
        switch (ttItem->iIndex)
        {
        case 1047: tAddTime = 180; msgId = 298; break;
        case 1097: tAddTime = 120; msgId = 991; break;
        case 1098: tAddTime = 60; msgId = 990; break;
        }
        wAvatar.aZone101Time += tAddTime;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 298);
        return;
    #endif

    #ifdef WUSE_ITEM_1048
    case 1048:
        if (r->tResult)
            return;
        ++wAvatar.aZone175Time;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 662);        
        return;
    #endif
        
    #ifdef WUSE_ITEM_1049
    case 1049: //Taiyan Key//Maya Cliff//Edge Taiyan Entry Key
        if (r->tResult)
            return;
        wAvatar.aZone125Time += 180;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 663);        
        return;
    #endif

    #ifdef WUSE_ITEM_1103
	case 1103://[Protection Charm] x1
	case 1455:
	case 1358://[Protection Charm] x5
    case 8418://[Protection Charm] x1
        if (r->tResult)
            return;
        tAddTime = 1;
        msgId = 648;
        switch ( ttItem->iIndex )
        {
        case 1358:
            tAddTime = 5;
            msgId = 1130;
            break;
        }
        wAvatar.aProtectForDestroy += tAddTime;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, msgId);
        return;
    #endif
        
	#ifdef USE_ENCHANT_COSTUME_V2
	case 8103://[Guardian Charm] x1
	case 8436:
        if (r->tResult)
        {
            P3000;
            return;
        }
        tAddTime = 1;
        msgId = 2983;
        wAvatar.aProtectForCostume += tAddTime;
        //DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, msgId);
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
		return;
	#endif
        
    #ifdef WUSE_ITEM_1126
    case 1126://[Lucky Enchant Scroll] x1
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aImproveItemValue++;
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;
    #endif

    #ifdef WUSE_ITEM_828
    case 828://Absolute Craft Ticket-Advanced Protec Scroll
    case 837://Absolute Craft Ticket-Advanced Protec Scroll
        if (r->tResult)
            return;
        ++wAvatar.aProtectForDestroy2;
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;
    #endif
        
    #ifdef WUSE_ITEM_1124
	case 1124: //Scroll of Seekers
	case 1187: //Scroll of Seekers(L)
	case 7016:
	case 8409: //Scroll of Seekers
	case 8410: //Scroll of Seekers(L)
        if (r->tResult)
            return;
        tAddTime = 180;
        //msgId = 856;
        switch (ttItem->iIndex)
        {
        case 1187:
        case 7016:
        case 8410:
            tAddTime = 900;
            //msgId = 1409;
            break;
        }
        wAvatar.aZone126Time += tAddTime;
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;
    #endif
        
    #ifdef WUSE_ITEM_2292
    case 2138: //Premium Service(30d)
    case 2292: //Premium Service(1d)
    case 8420: //Premium Service(1d)
    case 8421: //Premium Service(7d)
    case 8001: //Premium Service(1d)
    case 8002: //Premium Service(3d)
    case 8003: //Premium Service(7d)
        if (r->tResult)
        {
            P3000;
            return;
        }
        
        #ifndef USE_PREMIUM_LONGTIME
        mMYINFO->mUseAvatar.aPremium = r->tValue;
        #else
        {
            int tv[2] = { r->tValue, r->tValue2 };
            CopyMemory(&mMYINFO->mUseAvatar.aPremium, tv, sizeof(tv));
        }
        #endif

        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;
    #endif

    #ifdef WUSE_ITEM_1101
	case 1101: //Storage vault[30d] can not use
    case 1130: //Storage vault[30d]
    case 1140: //Storage vault[60d]
    case 2020: //Storage Vault [30d]
    case 1357: //Storage Vault [180d]
    case 8407: //Storage Vault [7d]
        switch (ttItem->iIndex)
        {
        case 2020:
        case 1101:
        case 1130:
        case 8407: 
            msgId = 652; msgId2 = 651; break;
        case 1140: msgId = 853; msgId2 = 852; break;
        case 1357: msgId = 1133; msgId2 = 1129; break;
        }
        if (r->tResult)
        {
            PrintBasic(msgId);
            return;
        }
        wAvatar.aStoreDate = r->tValue;
        if(ttItem->iIndex == 8407)
            DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        else
            DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, msgId2);
        return;

    case  807: //Hermits Vault[7d]
    case 1102: //Hermits vault[30d]
	case 1129: //Hermits vault[30d] can not use
    case 1141: //Hermits vault[60d]
    case 2019: //Hermits Vault [30d]
    case 1356: //Hermits Vault [180d]
    case 8408: //Hermits Vault [7d]

        switch (ttItem->iIndex)
        {
        case 1102:
        case 1129:
        case 2019: 
        case 8408: 
            msgId = 650; msgId2 = 649; break;
        case 1141: msgId = 850; msgId2 = 849; break;
        case 1356: msgId = 1132; msgId2 = 1128; break;
        }
        if (r->tResult)
        {
            PrintBasic(msgId);
            return;
        }
        wAvatar.aInventoryDate = r->tValue;
        if(ttItem->iIndex==807 || ttItem->iIndex == 8408 )
            DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        else
            DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, msgId2);
        return;

    case  829: //Pet Inventory 30d
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aPetBagDate = r->tValue;
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;
    #endif
    
    #ifdef WUSE_ITEM_1146
    case 1231://Harmony Scroll - Lucky Combine(L)
    case 1146://Lucky Combine(L)
    case 1147://Lucky Combine(M)
    case 1148://Lucky Combine(S)
        if (r->tResult)
            return;
		switch ( ttItem->iIndex )
		{
        case 1231:
		case 1146: tAddTime = 3; msgId = 984; break;
		case 1147: tAddTime = 2; msgId = 983; break;
		case 1148: tAddTime = 1; msgId = 982; break;
		}
        wAvatar.aAddItemValue += tAddTime;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, msgId);
        return;
    #endif
    
	#ifdef WUSE_ITEM_1149
    case 1232://Upgrade Scroll - Lucky Upgrade(L)
	case 1149://Lucky Upgrade(L)
	case 1150://Lucky Upgrade(M)
	case 1151://Lucky Upgrade(S)
        if (r->tResult)
            return;
        switch (ttItem->iIndex)
        {
        case 1232:
        case 1149: tAddTime = 3; msgId = 981; break;
        case 1150: tAddTime = 2; msgId = 980; break;
        case 1151: tAddTime = 1; msgId = 979; break;
        }
        wAvatar.aHighItemValue += tAddTime;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, msgId);
        return;
    #endif

	#ifdef WUSE_ITEM_1152
    case 1233://Acquisition Scroll - Lucky Upgrade(L)
	case 1152://Lucky Upgrade(L)
    //case 7006:
	case 1153://Lucky Upgrade(M)
	case 1154://Lucky Upgrade(S)
    //case 7013:
        if (r->tResult)
            return;
        wAvatar.aDropItemTime = r->tValue;        
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;
    #endif

    #ifdef WUSE_ITEM_1134
    case 1134://Stats Clear(S) 1-99
    case 1135://Stats Clear(M) 100-112
    case 1136://Stats Clear(L) 113-145
    case 1142://Stats Clear(XL) 146-157
    case 1459://Stats Reset (Special)
        if (r->tResult)
            return;

        switch (ttItem->iIndex)
        {
        case 1134: msgId = 656; break;
        case 1135: msgId = 657; break;
        case 1136: msgId = 658; break;
        case 1142:
        case 1459:
            msgId = 887;
            break;
        }
        wAvatar.aStatPoint = wAvatar.aStatPoint + wAvatar.aDex + wAvatar.aInt + wAvatar.aStr + wAvatar.aVit - 4;
        wAvatar.aVit = 1;
        wAvatar.aStr = 1;
        wAvatar.aInt = 1;
        wAvatar.aDex = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue = 0;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, msgId);
        mSTATUSUI->Set();
        return;
    #endif

	#ifdef WUSE_ITEM_1137
	case 1137://Stat Cleanse(S) 1-99
	case 1138://Stat Cleanse(M) 100-112
	case 1139://Stat Cleanse(L) 113-145
	case 1143://Stat Cleanse(XL)
    case 2022://Stats Reset Scroll(R)
    case 8417://Stat Cleanse(L) 113-145
        if (r->tResult)
            return;

        switch (ttItem->iIndex)
        {
        case 1137: msgId = 658; break;
        case 1138: msgId = 659; break;
        case 1139: 
        case 8417: 
            msgId = 660; break;
        case 1143:
        case 2022:
            msgId = 888;
            break;
        }

        switch (r->tValue)
        {
        case 1:
            wAvatar.aStatPoint = wAvatar.aStatPoint + wAvatar.aStr - 1;
            wAvatar.aStr = 1;
            break;
        case 2:
            wAvatar.aStatPoint = wAvatar.aStatPoint + wAvatar.aDex - 1;
            wAvatar.aDex = 1;
            break;
        case 3:
            wAvatar.aStatPoint = wAvatar.aStatPoint + wAvatar.aVit - 1;
            wAvatar.aVit = 1;
            break;
        case 4:
            wAvatar.aStatPoint = wAvatar.aStatPoint + wAvatar.aInt - 1;
            wAvatar.aInt = 1;
            break;
        }
        mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue = 0;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, msgId);
        mSTATUSUI->Set();        
        return;
    #endif
    
	#ifdef WUSE_ITEM_1108
    case 1108: //Protection Scroll // protect die
    case 7002:
    case 8416:
        if (r->tResult)
            return;
        wAvatar.aProtectForDeath += 20;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 804);
        return;
    #endif

	#ifdef WUSE_ITEM_1118        
    case 1118: //Scroll of Loyalty // kill cp++
    case 1454:
    case 8401:
        if (r->tResult)
            return;
        wAvatar.aDoubleKillNumTime += 30;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 807);
        return;
    #endif

	#ifdef WUSE_ITEM_1119
    case 1119: //Scroll of Battle // kill exp++
    case 1456:
    case 8402:
        if (r->tResult)
            return;
        wAvatar.aDoubleKillExpTime += 30;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 806);
        return;
    #endif

	#ifdef WUSE_ITEM_1120
    case 1120: //Scroll of the Gods // kill cp&exp++
    case 1163: //30
    case 1186: //50
    case 1228: //90
    //case 2345: //10
        if (r->tResult)
            return;
        tAddTime = 30;
        msgId = 805;
        switch (ttItem->iIndex)
        {
        case 1163: tAddTime = 30; msgId = 1173; break;
        case 1186: tAddTime = 50; msgId = 1392; break;
        case 1228: tAddTime = 90; break;
        //case 2345: tAddTime = 10; break;
        }
        wAvatar.aDoubleKillNumTime += tAddTime;
        wAvatar.aDoubleKillExpTime += tAddTime;
        if(ttItem->iIndex==1228||ttItem->iIndex==2345)
            DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        else
            DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, msgId);
        return;
    #endif

    #ifdef WUSE_ITEM_1132
    case 1132: //Buff Duration Pill
        if (r->tResult)
            return;
        wAvatar.aBuffX2Time += 60;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 1386);
        return;
    #endif

    #ifdef WUSE_ITEM_1155
    case 1155: //Crushed Demon Scroll
    case 8438:
        if (r->tResult)
            return;
        wAvatar.aDoubleKillNumTime2 += 50;
        //DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 1183);
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;
    #endif
    
	#ifdef WUSE_ITEM_1200
	case 1200: //Title Remove Scroll(L) 100%
	case 1494: //Title Remove Scroll(m) 70%
    case 8419: //Title Remove Scroll(L) 100%
        if (r->tResult == 3)
        {
            PrintBasic(117);
            return;
        }
        if (r->tResult)
            return;

        //unused
        //if (wAvatar.aTitle % 100 == 13 || wAvatar.aTitle % 100 == 14)
        //{
        //    wAvatar.aInventory[r->tPage][r->tIndex][0] = 891;
        //    wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
        //    wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
        //    wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
        //}
        wAvatar.aKillOtherTribe = r->tValue;
        wAvatar.aTitle = 0;
        mMYINFO->iTribeCallType = 0;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
        mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
        mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe = r->tValue;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aTitle = 0;
        //DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, ttItem->iIndex == 1494 ? 1637 : 1639);
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;
    #endif

	#ifdef WUSE_ITEM_1201
    case 1201: //Auto Buff scroll [7d]
    case 1215: //Auto Buff scroll [30d]
    case 1216: //Auto Buff scroll [1d]
    case 2021: //Auto Buff scroll [7d]
    case 8405: //Auto Buff scroll [1d]
    case 8406: //Auto Buff scroll [7d]
        if (r->tResult)
            return;
        wAvatar.aAutoBuffTime = r->tValue;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 1650);
        return;
    #endif
    
	#ifdef WUSE_ITEM_1171
    case 1214:
        if (r->tResult)
            return;
        v698 = r->tValue % 100 / 10 - 1;
        v687 = r->tValue % 1000 / 100 - 1;
        wAvatar.aHeadType = v698;
        wAvatar.aFaceType = v687;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aHeadType = v698;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aFaceType = v687;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 1867);
        return;
	case 1171: //[Gender Scroll]
        if (r->tResult)
            return;
        v682 = r->tValue % 10 - 1;
        v698 = r->tValue % 100 / 10 - 1;
        v687 = r->tValue % 1000 / 100 - 1;
        wAvatar.aGender = v682;
        wAvatar.aHeadType = v698;
        wAvatar.aFaceType = v687;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aGender = v682;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aHeadType = v698;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aFaceType = v687;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 1458);
        return;
    #endif
    case 8153: /*Faction Transfer */
    case 8154: /*Faction Transfer */
        if (r->tResult)
        {
            mBASICUI->Insert1(2032);
            return;
        }
        wAvatar.aPreviousTribe = r->tValue;
        wAvatar.aTribe = r->tValue;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aPreviousTribe = r->tValue;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aTribe = r->tValue;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 1458);
        return;
    
	#ifdef WUSE_ITEM_613
	case 613:  //[Mount Absorb(S)]
	case 1222: //[Mount Absorb(L)]
    //case 7010:
        if (r->tResult)
            return;
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;
    #endif

	#ifdef WUSE_ITEM_1221
	case 1221: //[Double Mount EXP]
    case 17034:
    case 8412:
        if (r->tResult)
            return;
        wAvatar.aAnimalDoubleExp += 180;
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;
    #endif
    
	#ifdef WUSE_ITEM_1166
	case 1166://[CP Prot Charm] x1
	case 1188://[CP Prot Charm] x3		
    case 8435:
    case 17033:
	#ifdef ONLINE_FOR_DS
	case 99405:
	#endif
        if (r->tResult)
            return;
        wAvatar.aProtectForHalo += (ttItem->iIndex == 1188 ? 3 : 1);
        //DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, ttItem->iIndex == 1188 ? 1411 : 1184);
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;
    #endif

	//#ifdef WUSE_ITEM_1236
	//case 1236: // [Heavenly Jade Chest]
    //
    //    if (r->tResult==0)
    //    {
    //        wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
    //        BoxChangeItem2999(r->tValue, r->tPage, r->tIndex, tString);
    //        return;
    //    }
    //    //unused
    //    //if (r->tResult != 1)
    //    //{
    //    //    P3000;
    //    //    return;
    //    //}
    //    //ClearInv(r->tPage, r->tIndex);
    //    //switch (r->tValue)
    //    //{
    //    //case 1:
    //    //    wAvatar.aAnimalAbsorbTime += 600;
    //    //    PrintBasic(mMESSAGE->Return(2318), 600);
    //    //    break;
    //    //case 2:
    //    //    wAvatar.aRageDoubleEffect += 100;
    //    //    PrintBasic(mMESSAGE->Return(2319), 100);
    //    //    break;
    //    //case 3:
    //    //    wAvatar.aBuffX2Time += 600;
    //    //    PrintBasic(mMESSAGE->Return(2317), 600);
    //    //    break;
    //    //default:
    //    //    P2999;
    //    //    return;
    //    //}
    //    return;
    //#endif

	#ifdef WUSE_ITEM_1237
	case 1237: // [Wing Protect]
	case 8437:
        if (r->tResult)
        {
            P3000;
            return;
        }
        ++wAvatar.aProtectForWing;
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;
    #endif
    
	#ifdef WUSE_ITEM_1145
	case ANIMAL_BAB1:
	case ANIMAL_BAB2:
    case 7009:
	#ifdef ONLINE_FOR_DS
	case 99403:
	#endif
    case 8411:
        if (r->tResult)
            return;
        wAvatar.aAnimalTime = r->tValue;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 918);
        return;
    #endif
    
    #ifdef WUSE_ITEM_1211
    case 558:
    case 1211:
    case 8415:
        switch (r->tResult)
        {
        case 0:
            DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 1714);
            //DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 2025);
            return;
        case 1:
        case 3:
            PrintBasic(223);
            break;
        case 2:
            PrintBasic(1716);
            break;
        case 4:
            PrintBasic(1715);
            break;
        case 5:
            PrintBasic(2026);
            break;
        }
        return;
    #endif

    #ifdef WUSE_ITEM_1301
    #ifdef GIFT_EVENT
    case 8301:
    case 8304:
    #endif
    case ANIMAL_NUM_TIGER1:
    case ANIMAL_NUM_TIGER2:
    case ANIMAL_NUM_TIGER3:
    case ANIMAL_NUM_PIG1:
    case ANIMAL_NUM_PIG2:
    case ANIMAL_NUM_PIG3:
    case ANIMAL_NUM_DEER1:
    case ANIMAL_NUM_DEER2:
    case ANIMAL_NUM_DEER3:
    case ANIMAL_NUM_BEAR1:
    case ANIMAL_NUM_BEAR2:
    case ANIMAL_NUM_BEAR3:
    case ANIMAL_NUM_CAT1:
    case ANIMAL_NUM_CAT2:
    case ANIMAL_NUM_CAT3:
    case ANIMAL_NUM_BULL1:
    case ANIMAL_NUM_BULL2:
    case ANIMAL_NUM_BULL3:
    case ANIMAL_NUM_WOLF1:
    case ANIMAL_NUM_WOLF2:
    case ANIMAL_NUM_WOLF3:
    case ANIMAL_NUM_LION1:
    case ANIMAL_NUM_LION2:
    case ANIMAL_NUM_LION3:
    case ANIMAL_NUM_PUMA1:
    case ANIMAL_NUM_PUMA2:
    case ANIMAL_NUM_PUMA3:
    case ANIMAL_NUM_CRISTMAS:
    case 1332:
    case 1333:
    case 1334:
    case 1335:
    case 1336:
    case 1337:
    case 1338:
    case 1339:
    case 1340:
    case 1341:
    //case 559:
    //case 510://Rudolph(1)
    //case 511://Rudolph(2)
        if ( !r->tResult )
        {
            wAvatar.aAnimal[r->tValue] = ttItem->iIndex;
            #ifdef USE_ANIMAL_POWER_INV
            wAvatar.aAnimalPower[r->tValue] = wAvatar.aInventory[r->tPage][r->tIndex][4];
            #endif
            RemoveItem2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
            switch ( ttItem->iIndex )
            {
            case 8301:
            case ANIMAL_NUM_TIGER1: PrintBasic(915); break;
            
            case 8304:
            case ANIMAL_NUM_TIGER2: PrintBasic(1223); break;

            case ANIMAL_NUM_TIGER3: PrintBasic(1226); break;
            case ANIMAL_NUM_PIG1:   PrintBasic(916); break;
            case ANIMAL_NUM_PIG2:   PrintBasic(1224); break;
            case ANIMAL_NUM_PIG3:   PrintBasic(1227); break;
            case ANIMAL_NUM_DEER1:  PrintBasic(917); break;
            case ANIMAL_NUM_DEER2:  PrintBasic(1225); break;
            case ANIMAL_NUM_DEER3:  PrintBasic(1227); break;
            case ANIMAL_NUM_BEAR1:  PrintBasic(1358); break;
            case ANIMAL_NUM_BEAR2:  PrintBasic(1359); break;
            case ANIMAL_NUM_BEAR3:  PrintBasic(1360); break;
            case ANIMAL_NUM_CAT1:   PrintBasic(1561); break;
            case ANIMAL_NUM_CAT2:   PrintBasic(1562); break;
            case ANIMAL_NUM_CAT3:   PrintBasic(1563); break;
            case ANIMAL_NUM_BULL1:  PrintBasic(1564); break;
            case ANIMAL_NUM_BULL2:  PrintBasic(1565); break;
            case ANIMAL_NUM_BULL3:  PrintBasic(1566); break;
            case ANIMAL_NUM_WOLF1:  PrintBasic(1733); break;
            case ANIMAL_NUM_WOLF2:  PrintBasic(1734); break;
            case ANIMAL_NUM_WOLF3:  PrintBasic(1735); break;
            case ANIMAL_NUM_LION1:  PrintBasic(1736); break;
            case ANIMAL_NUM_LION2:  PrintBasic(1737); break;
            case ANIMAL_NUM_LION3:  PrintBasic(1738); break;
            case ANIMAL_NUM_PUMA1:  PrintBasic(2336); break;
            case ANIMAL_NUM_PUMA2:  PrintBasic(2337); break;
            case ANIMAL_NUM_PUMA3:  PrintBasic(2338); break;
            case ANIMAL_NUM_CRISTMAS:  PrintBasic(1407); break;
            case 1332:  PrintBasic(ttItem->iName); break;
            case 1333:  PrintBasic(ttItem->iName); break;
            case 1334:  PrintBasic(ttItem->iName); break;
            case 1335:  PrintBasic(ttItem->iName); break;
            case 1336:  PrintBasic(ttItem->iName); break;
            case 1337:  PrintBasic(ttItem->iName); break;
            case 1338:  PrintBasic(ttItem->iName); break;
            case 1339:  PrintBasic(ttItem->iName); break;
            case 1340:  PrintBasic(ttItem->iName); break;
            case 1341:  PrintBasic(ttItem->iName); break;
            //case 559:                  PrintBasic(1223); break;
            //case 510://Rudolph(1)
            //case 511://Rudolph(2)
            }
        }
        return;
    #endif
    
	#ifdef WUSE_ITEM_1370
	case 1370://[Silver Scroll]
        if (r->tResult)
            return;
        wAvatar.aSilverTime += 180;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 1195);

        mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue > mFACTOR->GetMaxLife())
            mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = mFACTOR->GetMaxLife();
        mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue > mFACTOR->GetMaxMana())
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue = mFACTOR->GetMaxMana();
        return;
    #endif
    
	#ifdef WUSE_ITEM_1167
	case 1167: // [Gold Scroll]
    //case 17036:
        if (r->tResult)
            return;
        wAvatar.aGoldTime += 240;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 1285);

        mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue > mFACTOR->GetMaxLife())
            mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = mFACTOR->GetMaxLife();
        mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue > mFACTOR->GetMaxMana())
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue = mFACTOR->GetMaxMana();
        return;
    #endif
    
	#ifdef WUSE_ITEM_691
	case  691://CP Gift Card (5)
	case  692://CP Gift Card (10)
	case  693://CP Gift Card (15)
	case  694://CP Gift Card (20)
	case 1444: //[CP Chest]
	case 1447: //[CP Ticket (L)]
	case 1448: //[CP Ticket (M)]
	case 1449: //[CP Ticket (S)]
	case 1499: //[CP Ticket (XL)]
    case 8431: //100
    case 8432: //500
    case 8433: //1000
    case 8434: //5000
        if (r->tResult)
            return;
		switch ( ttItem->iIndex )
		{
//		case  691:	tAddTime =   50000;		break;//Super CP Charm (S)
//		case  692:	tAddTime =   50000;		break;//Super CP Charm (M)
//		case  693:	tAddTime =	100000;		break;//Super CP Charm (L)
//		case  694:	tAddTime =	500000;		break;//Super CP Charm (XL)
		case  691:	tAddTime =		 5;		break;
		case  692:	tAddTime =		10;		break;
		case  693:	tAddTime =		15;		break;
		case  694:	tAddTime =		20;		break;
		case 1444:
            tAddTime = 500;
            msgId = 1451;
            break;
		case 1447:
		case 8433:
            tAddTime = 1000;
            msgId = 1454;
            break;
		case 1448:
		case 8432:
            tAddTime = 500;
            msgId = 1455;
            break;
		case 1449:
		case 8431:
            tAddTime = 100;
            msgId = 1456;
            break;
		case 1499:
		case 8434:
            tAddTime = 5000;
            msgId = 1657;
            break;
		}
        //if(ttItem->iIndex >= 691 && ttItem->iIndex <= 694)
        //else
       //     DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, msgId);
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);

        wAvatar.aKillOtherTribe += tAddTime;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe += tAddTime;
        return;
    #endif
    
	#ifdef WUSE_ITEM_574
	case 574://auto hunt 5hr
    case 2314:
    case 722:
    case 8403:
        if (r->tResult)
            return;
        mMYINFO->mUseAvatar.aAutoTime2 = r->tValue;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 1865);
        return;
    case 610://Auto Hunt Scroll(7d)
    case 658:
    case 686:
    case 687:
    case 1217:
    case 8105:
    case 8404:
        if (r->tResult)
            return;
        mMYINFO->mUseAvatar.aAutoTime = r->tValue;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 1871);
        return;
    #endif
    
	#ifdef WUSE_ITEM_1190
	case 1190://Pet EXP boost pill		
    case 17035:
	#ifdef ONLINE_FOR_DS
	case 99402:
	#endif
    case 8413:
        if (r->tResult)
            return;
        wAvatar.aPetExpX2Time += 180;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 1438);
        return;
    #endif

	#ifdef WUSE_ITEM_632
	case 632://Rebirth Pill
	case 1241://Rebirth Pill
	case 2462://Rebirth Pill
        if (r->tResult)
        {
            P3000;
            return;
        }
        //if (r->tValue)
        //{
        //    wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
        //    wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
        //    wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
        //    wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
        //}
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString, 341);
        return;
    #endif

	//#ifdef WUSE_ITEM_1378
	//case 1378: //[Sky Box][Heaven Chest]
    ////case 17116:
	//case 1379: //[Earth Box][Earth Chest]
    ////case 2337:
    //    if (r->tResult)
    //        return;
    //
    //    switch (ttItem->iIndex)
    //    {
    //    case 1378:
    //    //case 17116:
    //        msgId = 1243;
    //        break;
    //    case 1379:
    //    //case 2337:
    //        msgId = 1242;
    //        break;
    //    }
    //
    //    wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
    //    wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
    //    BoxChangeItem(r->tValue, r->tPage, r->tIndex, msgId);
    //    return;
    //#endif
    
	#ifdef WUSE_ITEM_1434
	case 1434: //[Life or Death Ticket], [Rebirth Key]
        if (r->tResult)
            return;
        ++wAvatar.aZone241Time;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 1419);
        return;
    #endif
    
	#ifdef WUSE_ITEM_1189
	case 1189: //[Sky Rollback] faction return scroll
        if (r->tResult)
            return;
        ++wAvatar.aReturnTribeNum;
        RemoveItem(ttItem->iIndex, r->tPage, r->tIndex, 1437);
        return;
    #endif
    
	#ifdef WUSE_ITEM_649
	case  649: //Instant EXP Pill(5%)
	case  650: //Instant EXP Pill(10%)
	#endif
	#ifdef WUSE_ITEM_1489
	case 1489: //Inst EXP Pill(3%)
	case 1490: //Inst EXP Pill(1%)
        if (r->tResult)
            return;
        //if (ttItem->iIndex >= 649 && ttItem->iIndex <= 650)
        //else
        //    DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 1571+(ttItem->iIndex-1489));
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;
    #endif

	#ifdef WUSE_ITEM_1491
	case 1491: //Pet EXP(3%)
	case 1492: //Pet EXP(1%)
	case 8429: //Pet EXP(1%)
	case 8430: //Pet EXP(3%)
	case 17042: //Pet EXP(40%)
	case 17043: //Pet EXP(40%)
        if (r->tResult)
            return;
        //if (ttItem->iIndex >= 17042 && ttItem->iIndex <= 17043)
        //else
        //    DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, ttItem->iIndex==1491?1573:1574);
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;
    #endif

    
	//#ifdef WUSE_ITEM_601
	//case 601: // Mount Box
    //    if (r->tResult)
    //        return;
    //    wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
    //    BoxChangeItem(r->tValue, r->tPage, r->tIndex, 2124);
    //    return;
    //#endif
    
	//#ifdef WUSE_ITEM_602
	//case 602: // Pet Box
    //    if (r->tResult)
    //        return;
    //    wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
    //    BoxChangeItem(r->tValue, r->tPage, r->tIndex, 2126);
    //    return;
    //#endif
 
	//#ifdef WUSE_ITEM_2249
	//case 2249://Cloak Box
    ////case 2149:
    ////case 2169:
    ////case 2171:
    ////case 2252:
    ////case 2295:
    //    //if (r->tResult)
    //    //{
    //    //    P3000;
    //    //    return;
    //    //}
    //    wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
    //    BoxChangeItem2999(r->tValue, r->tPage, r->tIndex, tString);
    //    return;
    //#endif

	//#ifdef WUSE_ITEM_1240
	//case 1240: // Pill Lucky Bag
    //    wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
    //    BoxChangeItem2999(r->tValue, r->tPage, r->tIndex, tString);
    //    return;
    //#endif

	#ifdef WUSE_ITEM_1191
	case 1191://Damage Boost Scroll(L)
	case 1192://Damage Boost Scroll(M)
	case 1193://Damage Boost Scroll(S)
	case 1194://HP Boost Scroll(L)
	case 1195://HP Boost Scroll(M)
	case 1196://HP Boost Scroll(S)
	case 1197://Critical Boost (L)
	case 1198://Critical Boost (M)
	case 1199://Critical Boost (S)
        if (r->tResult)
        {
            P3000;
            return;
        }
        switch (ttItem->iIndex)
        {
        case 1191:
            wAvatar.aDmgBoost += 180;
            break;
        case 1192:
            wAvatar.aDmgBoost += 90;
            break;
        case 1193:
            wAvatar.aDmgBoost += 30;
            break;
        case 1194:
            wAvatar.aHPBoost += 180;
            break;
        case 1195:
            wAvatar.aHPBoost += 90;
            break;
        case 1196:
            wAvatar.aHPBoost += 30;
            break;
        case 1197:
            wAvatar.aCriBoost += 180;
            break;
        case 1198:
            wAvatar.aCriBoost += 90;
            break;
        case 1199:
            wAvatar.aCriBoost += 30;
            break;
        }
        mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, ttItem->iIndex % 1191 + 1539);
        return;
    case 626://Warrior Elixir(L)
    case 627://Warrior Elixir(M)
    case 628://Warrior Elixir(S)
    case 17037://Warrior Elixir(L)
        if (r->tResult)
        {
            P3000;
            return;
        }
        switch (ttItem->iIndex)
        {
        case 626:
        case 17037:
            wAvatar.aWarriorPill += 180;
            break;
        case 627:
            wAvatar.aWarriorPill += 90;
            break;
        case 628:
            wAvatar.aWarriorPill += 30;
            break;
        }
        mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;
    #endif
    
	#ifdef WUSE_ITEM_553
	case 553://Ivy Hall Ticket(S)
    //case 17013:
	case 1219://Ivy Hall Ticket(L)
    //case 17014:
        if (r->tResult)
            return;
		switch ( ttItem->iIndex )
		{
		case 553:
        //case 17013:
			tAddTime = 180;
            msgId = 1953;
			break;
		case 1219:
        //case 17014:
			tAddTime = 360;
            msgId = 1955;
			break;
		}
        wAvatar.aZone050Time2 += tAddTime;
        DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, msgId);
        return;
    #endif
    
	//#ifdef WUSE_ITEM_580
    //case EFISH_ELIXIRS:
	//case EFISH_MOUNTS:
	//case EFISH_PETS:
    //case EFISH_MONEYS:
    //case EFISH_TICKETS:
    //case EFISH_ETC:
    //    if (r->tResult)
    //        return;
    //    switch (ttItem->iIndex)
    //    {
    //    case EFISH_ELIXIRS:     msgId = 1965; break;
    //    case EFISH_MOUNTS:      msgId = 1967; break;
    //    case EFISH_PETS:        msgId = 1969; break;
    //    case EFISH_MONEYS:      msgId = 1971; break;
    //    case EFISH_TICKETS:     msgId = 1973; break;
    //    case EFISH_ETC:         msgId = 1975; break;
    //    }
    //    wInventory[r->tPage][r->tIndex][0] = r->tValue;
    //    BoxChangeItem(r->tValue, r->tPage, r->tIndex, msgId);
    //    return;
    //#endif

    #ifdef WUSE_ITEM_2158
    //case 2158:
    //case 2376:
    #endif

    //#ifdef WUSE_ITEM_2159
	//case 2159://Christmas Box
    //    if (r->tResult)
    //    {
    //        P3000;
    //        return;
    //    }
    //    //if (r->tResult != 1)
    //    //{
    //    //    P3000;
    //    //    return;
    //    //}
    //    //ClearInv(r->tPage, r->tIndex);
    //    //if (r->tValue == 1)
    //    //{
    //    //    wAvatar.aAnimalAbsorbTime += 600;
    //    //}
    //    //else if (r->tValue == 2)
    //    //{
    //    //    wAvatar.aAnimalTime += 900;
    //    //}
    //    //else if (r->tValue < 0)
    //    //{
    //    //    wAvatar.aAutoBuffTime = -r->tValue;
    //    //}
    //    wInventory[r->tPage][r->tIndex][0] = r->tValue;
    //    BoxChangeItem2999(r->tValue, r->tPage, r->tIndex, tString);
    //    return;
    //#endif

	#ifdef WUSE_ITEM_2193
	case 2193: //Reinforcement +1 Ticket //Palace Rank + 1 Ticket
    case 867:
        if (r->tResult)
            return;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aHalo = wAvatar.aHalo = r->tValue;
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;
    #endif
    
	//#ifdef WUSE_ITEM_2376
	//case 2376://Chinese New Year Box
    //    if (r->tResult)
    //    {
    //        P3000;
    //        return;
    //    }
    //    wInventory[r->tPage][r->tIndex][0] = r->tValue;
    //    BoxChangeItem2999(r->tValue, r->tPage, r->tIndex, tString);
    //    return;
    //#endif
    
	#ifdef WUSE_ITEM_99101
	case 99101:// CP Random Bag / ถุงสุ่มคุณธรรม		
	#ifdef ONLINE_FOR_DS
	case 99404:
        if (r->tResult)
        {
            P3000;
            return;
        }
        switch (r->tValue)
        {
        case 1:
            wAvatar.aDoubleKillNumTime += 15;
            break;
        case 2:
            wAvatar.aDoubleKillNumTime += 30;
            break;
        case 3:
            wAvatar.aDoubleKillExpTime += 15;
            wAvatar.aDoubleKillNumTime += 15;
            break;
        case 4:
            wAvatar.aDoubleKillExpTime += 30;
            wAvatar.aDoubleKillNumTime += 30;
            break;
        case 5:
            wAvatar.aKillOtherTribe += 500;
            break;
        case 6:
            wAvatar.aKillOtherTribe += 1000;
            break;
        case 7:
            wAvatar.aKillOtherTribe += 3000;
            break;
        case 8:
            wAvatar.aKillOtherTribe += 5000;
            break;
        case 9:
            wAvatar.aKillOtherTribe += 10000;
            break;
        }
        mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe = wAvatar.aKillOtherTribe;
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        mBASICUI->Insert1(2968 + r->tValue);
        return;
	#endif
    #endif

    #ifdef WUSE_ITEM_1121
    case 1121:
        if (!r->tResult)
        {
            wAvatar.aFightingGodForDestroy += 60;
            //DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 897);
            DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        }
        return;
    case 1122:
        if (!r->tResult)
        {
            wAvatar.aFightingGodForDestroy += 120;
            //DecreaseQuantity(ttItem->iIndex, r->tPage, r->tIndex, 898);
            DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        }
        return;
    case 1123:
    case 1234:
        if (!r->tResult)
        {
            wAvatar.aFightingGodForDestroy += 180;
            DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        }
        return;
    #endif
    
	#ifdef WUSE_ITEM_2311
    case 2311:
    #endif
    #ifdef WUSE_BEGINNER_PACK
    case 99698:
    case 99699:
    case 99700:
    case 99701:
    case 99702:
    #endif
    #ifdef WUSE_ITEM_835
    case 835:
    case 845:
    case 846:
    case 847:
    case 848:
    case 850:
    case 99102:
    case 99103:
    case 99104:
    case 99105:
    case 99106:
    case 99107:
    case 99108:
    case 99201:
    case 8006:
    case 76541:
        if (r->tResult == 1 || r->tResult == 2)//[SYSTEM] Failure!
        {
            PrintBasic(223);
        }
        else if (r->tResult == 3)//[SYSTEM] Your backpack is full!
        {
            PrintBasic(117);
        }

        return;
    #else
        return;
    #endif
        /*Clan Transfer Book*/
    case 8150:
    case 8151:
    case 8152:
        if (r->tResult == 1 || r->tResult == 2)//[SYSTEM] Failure!
        {
            PrintBasic(223);
        }
        else if (r->tResult == 3)//[SYSTEM] Your backpack is full!
        {
            PrintBasic(117);
        }

        return;


    case 1225:
    case 1226:
        if (!r->tResult)
        {
            ClearInv(r->tPage, r->tIndex);
        }
        return;

    //case 8000:
    //    if (r->tResult)
    //    {
    //        P3000;
    //        return;
    //    }
    //    wInventory[r->tPage][r->tIndex][0] = r->tValue;
    //    BoxChangeItem2999(r->tValue, r->tPage, r->tIndex, tString);
    //    return;

    case 8100:
        if (r->tResult)
        {
            P3000;
            return;
        }

        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);

        mMYINFO->mUseAvatar.aTribe = 3;
        mPLAY->ReturnToBonSung(1);
        return;

    case 665:
        if (r->tResult)
        {
            P3000;
            return;
        }
        mCHUGSOUNG_WAR_UI->Off();
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
        return;
    case 667:
        switch (r->tResult)
        {
        case 0:
            DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);
            return;
        case 1:
            PrintBasic(1496);
            break;
        case 2:
            PrintBasic(360);
            break;
        case 4:
            PrintBasic(2300);
            break;
        default:
            P3000;
            return;
        }
        return;

    #ifdef USE_MATS_999
    case 1019:
    case 1024:

    #ifdef LNW33
    case 695:
    #endif
    {
        if (r->tResult)
        {
            P3000;
            return;
        }
        DecreaseQuantity2999UseCount(ttItem, r->tPage, r->tIndex, tString, r->tValue);
        return;
    }
    #endif
    
    #ifdef WUSE_ITEM_1227
    case 1227://Warrior Scroll
    case 8439:
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aWarriorScroll += r->tValue;
        DecreaseQuantity2999( ttItem->iIndex, r->tPage, r->tIndex, tString );
        return;
    #endif
    
    #pragma region BoxChange
    #ifdef WUSE_ITEM_1035
    case 1035: //Lucky Ticket
    case 1036: //Big Lucky Ticket
    case 1037: //God Lucky Ticket
    #ifndef LNW33
    case 17124: //
    #endif
	#endif
	
	#ifdef WUSE_ITEM_601
	case 601: // Mount Box
	#endif
    case 723:
	
	#ifdef WUSE_ITEM_602
	case 602: // Pet Box
    #endif

	#ifdef WUSE_ITEM_864
    case 864: //[Skill Box]
    #endif

	#ifdef WUSE_ITEM_2249
	case 2249://Cloak Box
    #endif

	
    #ifdef WUSE_ITEM_800
    case 800:
	#endif
    case 720:
	#ifdef WUSE_ITEM_1236
	case 1236: // [Heavenly Jade Chest]
	#endif
	
	#ifdef WUSE_ITEM_1378
	case 1378: //[Sky Box][Heaven Chest]
    //case 17116:
	case 1379: //[Earth Box][Earth Chest]
    //case 2337:
	#endif
	
	//case 1043://(New)Upgrade Ticket
	//case 864: //[Skill Box]
	//case 889:	
	//case 635: // 15% Mount Box
	//case 512:
	//case 664:
	//case 2101: //[WLC Chest]
	
	#ifdef WUSE_ITEM_1240
	case 1240: // Pill Lucky Bag
    #endif
	
	#ifdef WUSE_ITEM_580
    case EFISH_ELIXIRS:
	case EFISH_MOUNTS:
	case EFISH_PETS:
    case EFISH_MONEYS:
    case EFISH_TICKETS:
    case EFISH_ETC:
	#endif
	
    #ifdef WUSE_ITEM_2159
	case 2159://Christmas Box
	#endif
	
	#ifdef WUSE_ITEM_2376
	case 2376://Chinese New Year Box
	#endif

    case 7105:
    case 7106:

	case 8000:
	case 8004:
	case 8005://Wing Lucky Box

	case 8104:
	case 8107:
	case 8108:


    #ifdef WUSE_ITEM_2336
    case 2336://SS2023 Lucky Bag
    case 2337://SS2023 Lucky Box
    #endif
    case 2345://Sunglasses Lucky Box
    case 536: //Gift Box
    case 8110:
    case 8111:
    case 8112:
    case 8113:
    case 8114:
    case 8115:
    case 76542:
    case 76543:
    case 76544:

        if (r->tResult)
        {
            if(r->tResult==1)//[SYSTEM] You don't have a suitable item.
                PrintBasic(612);
            else if (r->tResult == 2)//[SYSTEM] Failure!
                PrintBasic(223);
            else if (r->tResult == 3)//[SYSTEM] Your backpack is full!
                PrintBasic(117);
            return;
        }
        DecreaseQuantity2999(ttItem->iIndex, r->tPage, r->tIndex, tString);	
	return;
    #pragma endregion BoxChange
	

    }
}

void W_MULTI_ITEM_CREATE_RECV()
{
    ITEM_INFO* v7;
    int i;
    int tSort;
    int tIndex = 0;
    int tXY = 0;
    int tPagePack[8] = {0};
    int tNum;
    int tPage = 0;
    int tIndex1 = 0, tIndex2 = 0;
    int tXY1 = 0, tXY2 = 0;
    int iIndex[8] = {0};
    int tValue;
    int tCombine;
    int tIndexPack[8] = {0};
    int tPetGrowIndex;
    char tString[1000] = {0};

    tPagePack[0] = 1;
    tPagePack[1] = 10;
    tPagePack[2] = 100;
    tPagePack[3] = 1000;
    tPagePack[4] = 10000;
    tPagePack[5] = 100000;
    tPagePack[6] = 1000000;
    tPagePack[7] = 10000000;
    tIndexPack[0] = 1;
    tIndexPack[1] = 100;
    tIndexPack[2] = 10000;
    tIndexPack[3] = 1000000;
    tIndexPack[4] = 1;
    tIndexPack[5] = 100;
    tIndexPack[6] = 10000;
    tIndexPack[7] = 1000000;

    ZCRECV(MULTI_ITEM_CREATE_RECV);

    mMYINFO->mCheckSendItemPacket = 0;
    tNum = r->tNum;
    tIndex1 = r->tIndex1;
    tIndex2 = r->tIndex2;
    tXY1 = r->tXY1;
    tXY2 = r->tXY2;
    CopyMemory(iIndex, r->iIndex, sizeof(iIndex));
    tValue = r->tValue[0];
    tCombine = r->tValue[1];

    tSort = tNum / 1000;
    tNum %= 1000;
    switch (tSort)
    {
    case 0:
        mBASICUI->Insert1(1849);
        goto LABEL_9;
    case 1:
        mBASICUI->Insert1(1788);
        mMYINFO->mUseAvatar.aBonusItemValue = 0;
        goto LABEL_9;
    case 2:
    case 3:
    case 4:
    case 5:
        v7 = mITEM->Search(tSort + 807);
        if (v7)
            goto LABEL_5;
        return;
    case 6:
        v7 = mITEM->Search(835);
        if (!v7)
            return;
    LABEL_5:
        SetPlaySound(296);
        PrintBasic2999(v7->iIndex, tString);
    LABEL_9:
        for (i = 0; i < tNum; ++i)
        {
            tPage = r->tPage % (10 * tPagePack[i]) / tPagePack[i];
            if (i >= 4)
            {
                if (i < 8)
                {
                    tIndex = tIndex2 % (100 * tIndexPack[i]) / tIndexPack[i];
                    tXY = tXY2 % (100 * tIndexPack[i]) / tIndexPack[i];
                }
            }
            else
            {
                tIndex = tIndex1 % (100 * tIndexPack[i]) / tIndexPack[i];
                tXY = tXY1 % (100 * tIndexPack[i]) / tIndexPack[i];
            }
            v7 = mITEM->Search(iIndex[i]);
            if (v7)
            {
                mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] = iIndex[i];
                mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1] = tXY % 8;
                mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2] = tXY / 8;
                if (v7->iSort == 2)
                {
                    if (v7->iIndex == 1109 || v7->iIndex == 1224)
                        mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3] = 12;
                    else
                        mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3] = 99;
                }
                else if (v7->iSort == 99)
                {
                    mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3] = 1;
                }
                else
                {
                    mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3] = 0;
                }
                switch (v7->iSort)
                {
                case 3:
                    mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4] = 0;
                    break;
                case 22:
                    if (tSort == 14)
                    {
                        mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4] = 0;
                    }
                    else
                    {
                        mPET->CheckPetGrowItem(iIndex[i], 1, 1.0f, &tPetGrowIndex);
                        mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4] = (int)(mPET[0].mMaxRangeValue[tPetGrowIndex] * 1.0f);
                    }
                    break;
                case 28:
                    mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4] = 0;
                    break;
                case 31:
                case 32:
                case 33:
                    mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4] = 0;
                    break;
                default:
                    mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4] = mUTIL->SetISIUIMValue(tValue, tCombine, 0);
                    break;
                }
                mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5] = 0;
                mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0] = 0;
                mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1] = 0;
                mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2] = 0;
                if (IsRentItem(mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0]))
                {
                    mMYINFO->mUseAvatar.aInvenExpireDate[tPage][tIndex] = r->tValue[2];
                }
            }
        }
        return;
    case 7:
        GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 0);
        goto LABEL_9;
    case 8://Upgrade Stone Bag(2) - Upgrade Stone Bag(8)

        if (mMYINFO->mUseAvatar.aInventory[mMYINFO->mUseInventoryPage][mMYINFO->mUseInventoryIndex][0] == 99201)
        {
            v7 = mITEM->Search(99201);
            if (v7)
                goto LABEL_5;
        }
        if (mMYINFO->mUseAvatar.aInventory[mMYINFO->mUseInventoryPage][mMYINFO->mUseInventoryIndex][0] == 2311)
        {
            v7 = mITEM->Search(2311);
            if (v7)
                goto LABEL_5;
        }

        v7 = mITEM->Search(99100 + tNum);
        if (!v7)
            return;
        goto LABEL_5;
    /*
    //case 10:
    item = 670
    item = 671
    item = 672
    */
    default:
        goto LABEL_9;
    }
}
