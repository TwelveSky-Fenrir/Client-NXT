#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#include "function.h"
#include "../Server/Header/Protocol/MyFactor.h"

MyFactor* fct;
void INVENUI::IsFindItem( int mX, int mY, int iIndex, int tActivityValue, int tValue, int tPremium, int tSocket1, int tSocket2, int tSocket3, int tIsBuySell, int tExtraValue01, int tExtraValue02, int tExtraValue03, int tExtraValue04, int tExtraValue05 )
{
    int tTextCount;
    int tTextColor[100] = {0};
    char tTextArray[100][101] = { {0} };
    int tscreenX;
    int tscreenY;
    int strLen;
    int v247;
    int tAmuletHP = 0,tAmuletMP = 0, tAmuletATK = 0, tAmuletDEF = 0;
    int tAmuletHP2 = 0, tAmuletMP2 = 0;
    int tStellarStatCRTDEF = 0;
    int tStellarStatDMG = 0;
    int tStellarStatDEF = 0;
    int tStellarStatEDMG = 0;
    int tStellarStatEDEF = 0;
    int tPetLife;
    int tPetMana;
    int tPetAtk;
    int tPetDef;
    int tPetAtk2;
    int tSocketImg;
    int tSocketMsgID;
    int v496;
    int v497[2] = {0};
    int v498;
    int tIULife[3] = {0};
    int v501;
    int v502[2] = {0};
    int tIZValue;
    int tNewMountAbEleDef;
    int v505;
    int tNewMountAbEleCri;
    int v507;
    int tAnimalAttrX;
    int v510;
    int tNewMountAbAtkDefRate;
    int tAnimalAttrY;
    int tNewMountAbHP;
    int tNewMountAbEleAtk;
    int tIUSort;
    int tDataIndex;
    int amuletIS;
    int amuletIU;
    int amuletIMID;
    int amuletSIndex;
    int amuletMID;
    int amuletIM;
    float tWingEleDefVal;
    float tWingEleAtkVal;
    float tWingDefVal;
    float tWingAtkVal;
    int tSocketValue[5] = {0};
    ITEM_INFO* a1;
    int tEmptyLine;
    int tSocketNum;
    SKILL_INFO* amuletSK;
    int tIUEffVal;
    int sX, sY;
    int checkTextCount;
    char tString[1000] = {0};
    int tIUValue;
    int tISort2;
    int i,j,k,l;
    BOOL bIsMaxRefine;
    int tStrLen;
    int tSetIUValue;
    int tIMValue;
    int tISValue;
    int fixX, curX, curY;

    a1 = mITEM->Search( iIndex );
    if ( !a1 )
        return;
    for ( tTextCount = 0; tTextCount < 101; tTextCount++ )
    {
        tTextArray[tTextCount][0] = '\0';
    }
    tISValue = mUTIL->ReturnISValue(tValue);
    tIUValue = mUTIL->ReturnIUValue(tValue);
    tSetIUValue = 0;
    tIMValue = mUTIL->ReturnIMValue(tValue);
    bIsMaxRefine = tIMValue == MAX_REFINE_ITEM_NUM;
    tISort2 = mUTIL->ReturnItemSort2(a1);
    tTextCount = 0;

    BOOL bIsCostume = FALSE;
    BOOL commonType = FALSE;
    BOOL uniqueType = FALSE;
    BOOL rareType = FALSE;
    BOOL eliteType = FALSE;
    BOOL legendType = FALSE;
    BOOL guardianType = FALSE;
    BOOL bIsRune = FALSE;



    //printf("%d : %d,%d, %s\n", a1a->iIndex, a1a->iType, a1a->iSort, a1a->iName);

    #ifndef ITEM_SORT_DETIAL
    switch ( a1->iSort )
    {
    case 1:
        sprintf(tTextArray[tTextCount], "%s", a1->iName);
        tTextColor[tTextCount++] = 1;
        break;
    case 2:
        //if( mMAIN->mMainMode != 6 )
        //    sprintf(tTextArray[tTextCount], "%s (%d)", a1->iName, tActivityValue);
        //else
            sprintf(tTextArray[tTextCount], "%s", a1->iName);
        tTextColor[tTextCount++] = 1;
        break;
    case 3:

    #ifdef USE_MATS_999
    case 99:
    #endif

        #ifdef USE_ENCHANT_COSTUME
        if ( a1->iSort == 3 && IsValidCostume(a1->iIndex) )
        {
            bIsCostume = TRUE;
            goto LB_ENCHANT_COSTUME;
        }
        #endif

        if (IsValidRune(a1->iIndex))
        {
            bIsRune = TRUE;
            goto LB_ENCHANT_COSTUME;
        }
        switch ( a1->iType )
        {
        case 1:
            commonType = TRUE;
            break;
        case 2:
            uniqueType = TRUE;
            break;
        case 3:
            rareType = TRUE;
            break;
        case 4:
            eliteType = TRUE;
            break;
        case 5:
        case 6:
            legendType = TRUE;
            break;
        }

        break;
    case 4:
        sprintf(tTextArray[tTextCount], "%s", a1->iName);
        tTextColor[tTextCount++] = 32;
        break;
    case 5:

        switch (a1->iType)
        {
        case 1:
            commonType = TRUE;
            break;
        case 2:
            uniqueType = TRUE;
            break;
        case 3:
            rareType = TRUE;
            break;
        case 4:
            eliteType = TRUE;
            break;
        case 5:
        case 6:
            legendType = TRUE;
            break;
        }

        break;
    case 6:
        if (a1->iType == 5 || a1->iType == 6)
        {
            sprintf(tTextArray[tTextCount], "%s%s", a1->iName, mMESSAGE->Return(2560));
            tTextColor[tTextCount] = 2;
        }
        else if (a1->iIndex == 126 || a1->iIndex == 129 || a1->iIndex == 132 || a1->iIndex == 135 || a1->iIndex == 138 || a1->iIndex == 141 || a1->iIndex == 144 || a1->iIndex == 147 || a1->iIndex == 150 || tISValue <= 0)
        {
            sprintf(tTextArray[tTextCount], "%s", a1->iName);
            tTextColor[tTextCount] = 1;
        }
        else
        {
            sprintf(tTextArray[tTextCount], "%s(%d%%)", a1->iName, 3 * tISValue);
            tTextColor[tTextCount] = 1;
        }
        ++tTextCount;
        break;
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

        #ifdef USE_ENCHANT_COSTUME
        LB_ENCHANT_COSTUME:
        #endif

        if (tISValue <= 0)
        {
            switch (a1->iType)
            {
            case 1:
                sprintf(tTextArray[tTextCount], "%s%s", a1->iName, mMESSAGE->Return(1001));
                tTextColor[tTextCount++] = 1;
                break;
            case 2:
                sprintf(tTextArray[tTextCount], "%s%s", a1->iName, mMESSAGE->Return(1002));
                tTextColor[tTextCount++] = 24;
                break;
            case 3:
                sprintf(tTextArray[tTextCount], "%s%s", a1->iName, mMESSAGE->Return(1003));
                if (a1->iCheckSetItem == 1)
                    tTextColor[tTextCount++] = 3;
                else
                    tTextColor[tTextCount++] = 40;
                break;
            case 4:
                sprintf(tTextArray[tTextCount], "%s%s", a1->iName, mMESSAGE->Return(1004));
                if (a1->iCheckSetItem == 2)
                    tTextColor[tTextCount++] = 27;
                else
                    tTextColor[tTextCount++] = 25;
                break;
            case 5:
            case 6:
                sprintf(tTextArray[tTextCount], "%s%s", a1->iName, mMESSAGE->Return(2560));
                tTextColor[tTextCount++] = 2;
                break;
            }
        }
        else
        {
            switch (a1->iType)
            {
            case 1:
                sprintf(tTextArray[tTextCount], "%s%s %s(%d%%)", a1->iName, mMESSAGE->Return(1001), mMESSAGE->Return(1006), 3 * tISValue);
                tTextColor[tTextCount++] = 1;
                break;
            case 2:
                #if defined(USE_ENCHANT_COSTUME) && defined(USE_ENCHANT_COSTUME_V2)
                if(bIsCostume)
                {
                    sprintf(tTextArray[tTextCount], "%s%s %s(+%d)", a1->iName, mMESSAGE->Return(1002), mMESSAGE->Return(1006), tISValue);
                    tTextColor[tTextCount++] = 24;
                    break;
                }
                #endif
                if (bIsRune)
                {
                    sprintf(tTextArray[tTextCount], "%s%s", a1->iName, mMESSAGE->Return(1002));
                    tTextColor[tTextCount++] = 24;
                    break;
                }
                sprintf(tTextArray[tTextCount], "%s%s %s(%d%%)", a1->iName, mMESSAGE->Return(1002), mMESSAGE->Return(1006), 3 * tISValue);
                tTextColor[tTextCount++] = 24;
                break;
            case 3:
                sprintf(tTextArray[tTextCount], "%s%s %s(%d%%)", a1->iName, mMESSAGE->Return(1003), mMESSAGE->Return(1006), 3 * tISValue);
                if (a1->iCheckSetItem == 1)
                    tTextColor[tTextCount++] = 3;
                else
                    tTextColor[tTextCount++] = 40;
                break;
            case 4:
                if (a1->iCheckSetItem == 3)
                    sprintf(tTextArray[tTextCount], "%s%s %d %s", a1->iName, mMESSAGE->Return(1004), tISValue, mMESSAGE->Return(2452));
                else
                    sprintf(tTextArray[tTextCount], "%s%s %s(%d%%)", a1->iName, mMESSAGE->Return(1004), mMESSAGE->Return(1006), 3 * tISValue);
                if (a1->iCheckSetItem == 2)
                    tTextColor[tTextCount++] = 27;
                else
                    tTextColor[tTextCount++] = 25;
                break;
            case 5:
                if (tISValue < 100)
                {
                    sprintf(tTextArray[tTextCount], "%s%s %s(%d%s)", a1->iName, mMESSAGE->Return(2560), mMESSAGE->Return(1006), tISValue, mMESSAGE->Return(2452));
                }
                else
                {
                    tISValue -= 100;
                    sprintf(tTextArray[tTextCount], "%s%s %s(%d%s%s)", a1->iName, mMESSAGE->Return(2560), mMESSAGE->Return(1006), tISValue, mMESSAGE->Return(2452), mMESSAGE->Return(2567));
                }
                tTextColor[tTextCount++] = 2;
                break;
            case 6:
                if (tISValue < 100)
                {
                    sprintf(tTextArray[tTextCount], "%s%s %s(%d%s)", a1->iName, mMESSAGE->Return(2560), mMESSAGE->Return(1006), tISValue, mMESSAGE->Return(2452));
                }
                else
                {
                    tISValue -= 100;
                    sprintf(tTextArray[tTextCount], "%s%s %s(%d%s%s)", a1->iName, mMESSAGE->Return(2560), mMESSAGE->Return(1006), tISValue, mMESSAGE->Return(2452), mMESSAGE->Return(2567));
                }
                tTextColor[tTextCount++] = 2;
                break;
            }
        }
        if (tIUValue > 0 && tISort2 != 1 && tISort2 != 4 && !bIsRune)
        {
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1007), tIUValue);
            tTextColor[tTextCount++] = 31;
        }
        break;
    case 22:
        if (a1->iType == 3)
        {
            sprintf(tTextArray[tTextCount], "%s%s %s(%.3f%%)", a1->iName, mMESSAGE->Return(1003), mMESSAGE->Return(1005), mPET->ReturnGrowPercent(a1->iIndex, tValue));
            tTextColor[tTextCount++] = 3;
        }
        else if (a1->iType == 4)
        {
            sprintf(tTextArray[tTextCount], "%s%s %s(%.3f%%)", a1->iName, mMESSAGE->Return(1004), mMESSAGE->Return(1005), mPET->ReturnGrowPercent(a1->iIndex, tValue));
            tTextColor[tTextCount++] = 25;
        }
        break;
    case 23:
    case 24:
        eliteType = TRUE;
        break;
    case 26:
        uniqueType = TRUE;
        break;
    case 28:
        if (a1->iType == 3)
            rareType = TRUE;
        else if (a1->iType == 4)
            eliteType = TRUE;
        break;
    case 29:
        if (tISValue <= 0)
        {
            switch (a1->iType)
            {
            case 1:
                commonType = TRUE;
                break;
            case 2:
                uniqueType = TRUE;
                break;
            case 3:
                sprintf(tTextArray[tTextCount], "%s%s", a1->iName, mMESSAGE->Return(1003));
                if (a1->iCheckSetItem == 1)
                    tTextColor[tTextCount++] = 3;
                else
                    tTextColor[tTextCount++] = 40;
                break;
            case 4:
                sprintf(tTextArray[tTextCount], "%s%s", a1->iName, mMESSAGE->Return(1004));
                if (a1->iCheckSetItem == 2)
                    tTextColor[tTextCount++] = 27;
                else
                    tTextColor[tTextCount++] = 25;
                break;
            }
        }
        else
        {
            switch (a1->iType)
            {
            case 1:
                sprintf(tTextArray[tTextCount], "%s%s %s(%d%%)", a1->iName, mMESSAGE->Return(1001), mMESSAGE->Return(1006), 3 * tISValue);
                tTextColor[tTextCount++] = 1;
                break;
            case 2:
                sprintf(tTextArray[tTextCount], "%s%s %s(%d%%)", a1->iName, mMESSAGE->Return(1002), mMESSAGE->Return(1006), 3 * tISValue);
                tTextColor[tTextCount++] = 24;
                break;
            case 3:
                sprintf(tTextArray[tTextCount], "%s%s %s(%d%%)", a1->iName, mMESSAGE->Return(1003), mMESSAGE->Return(1006), 3 * tISValue);
                if (a1->iCheckSetItem == 1)
                    tTextColor[tTextCount++] = 3;
                else
                    tTextColor[tTextCount++] = 40;
                break;
            case 4:
                if (a1->iCheckSetItem == 3)
                {
                    sprintf(tTextArray[tTextCount], "%s%s %d %s", a1->iName, mMESSAGE->Return(1004), tISValue, mMESSAGE->Return(2452));
                }
                else
                {
                    sprintf(tTextArray[tTextCount], "%s%s %s(%d%%)", a1->iName, mMESSAGE->Return(1004), mMESSAGE->Return(1006), 3 * tISValue);
                }
                if (a1->iCheckSetItem == 2)
                    tTextColor[tTextCount++] = 27;
                else
                    tTextColor[tTextCount++] = 25;
                break;
            }
        }
        if ( (rareType || eliteType ) && tIUValue > 0 )
        {
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1007), tIUValue);
            tTextColor[tTextCount++] = 31;
        }
        break;
    case 30:
        switch (a1->iType)
        {
        case 1:
            commonType = TRUE;
            break;
        case 2:
            rareType = TRUE;
            break;
            rareType = TRUE;
            break;
        case 4:
            eliteType = TRUE;
            break;
        }
        break;
    case 31:
    case 32:
        legendType = TRUE;
        break;
    case 33:
        guardianType = TRUE;
        break;
    }

    //#define SET_NAME(type) \
    //if (mMAIN->mMainMode != 6) \
    //    sprintf(tTextArray[tTextCount], "%s%s (%d)", a1->iName, type, tActivityValue); \
    //else \
    //    sprintf(tTextArray[tTextCount], "%s%s", a1->iName, type); \

    #define SET_NAME(type) sprintf(tTextArray[tTextCount], "%s%s", a1->iName, type);

    if (commonType)
    {
        SET_NAME(mMESSAGE->Return(1001));
        tTextColor[tTextCount++] = 1;
    }
    if (uniqueType)
    {
        SET_NAME(mMESSAGE->Return(1002));
        tTextColor[tTextCount++] = 24;
    }
    if (rareType)
    {
        SET_NAME(mMESSAGE->Return(1003));
        tTextColor[tTextCount++] = 3;
    }
    if (eliteType)
    {
        SET_NAME(mMESSAGE->Return(1004));
        tTextColor[tTextCount++] = 25;
    }
    if (legendType)
    {
        SET_NAME(mMESSAGE->Return(2560));
        tTextColor[tTextCount++] = 2;
    }
    if (guardianType)
    {
        SET_NAME(mMESSAGE->Return(2771));
        tTextColor[tTextCount++] = 2;
    }
    tEmptyLine = 0;
    #undef SET_NAME
    #endif

    if (a1->iIndex >= 8202 && a1->iIndex <= 8499)
    {
        strcat(tTextArray[tTextCount - 1], "(Event)");
    }
    
    #ifdef ENCHANT_EVENT
    if ( a1a->iIndex == 99200 )
    {
        strcpy(tTextArray[tTextCount], "Event");
        tTextColor[tTextCount++] = 1;
        strcpy(tTextArray[tTextCount], aEmptyChar);
        tTextColor[tTextCount++] = 1;
        strcpy(tTextArray[tTextCount], aEmptyChar);
        tTextColor[tTextCount++] = 1;
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1030));
        tTextColor[tTextCount++] = 1;
        v530 = 1;
        goto LB_ENCHANT_ITEM;
    }
    #endif

    #ifndef ITEM_SORT_DETIAL2
    switch (a1->iSort)
    {
    case 1:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1008));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 2:
    case 3:

        if (a1->iSort == 2)
        {
            if (a1->iPotionType[0] >= 1 && a1->iPotionType[0] <= 6)
            {
                strcpy(tTextArray[tTextCount], mMESSAGE->Return(1009));
                tTextColor[tTextCount++] = 1;
                tEmptyLine = 1;
            }
        }
        else
        {
            #ifdef USE_ENCHANT_COSTUME
            if (bIsCostume)
            {
                strcpy(tTextArray[tTextCount], "Costume");
                tTextColor[tTextCount++] = 1;
                tEmptyLine = 1;
                break;
            }
            #endif

            strcpy(tTextArray[tTextCount], mMESSAGE->Return(1010));
            tTextColor[tTextCount++] = 1;
            tEmptyLine = 1;
        }

        break;
    case 4:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1011));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 5:
    case 23:
    case 24:
    case 25:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1012));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 6:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1013));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 7:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1014));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 8:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1015));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 9:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1016));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 10:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1017));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 11:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1018));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 12:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1019));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 13:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1020));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 14:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1021));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 15:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1022));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 16:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1023));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 17:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1024));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 18:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1025));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 19:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1026));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 20:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1027));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 21:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1028));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 22:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1029));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 26:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(2426));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 28:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(2505));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 29:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(2523));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 30:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(2534));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 31:
    case 32:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(2721));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 33:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(2771));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    }
    if (tEmptyLine)
        strcpy(tTextArray[tTextCount++], aEmptyChar);
    tEmptyLine = 0;
    #endif

    #ifndef ITEM_DESC_DETIAL
    for (i = 0; i < 3; i++)
    {
        if (strcmp(a1->iDescription[i], aEmptyChar))
        {
            strcpy(tTextArray[tTextCount], a1->iDescription[i]);
            tTextColor[tTextCount++] = 1;
            tEmptyLine = 1;
        }
    }
    #endif

    #ifndef ITEM_CANT_TRADE
    if (a1->iCheckAvatarTrade == 1)
    {
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(810));
        tTextColor[tTextCount++] = 2;
        tEmptyLine = 1;
    }
    if (tEmptyLine)
        strcpy(tTextArray[tTextCount++], aEmptyChar);
    tEmptyLine = 0;
    #endif

    #ifndef ITEM_TRANSFER_CLAN
    //
    if (a1->iIndex == 99014 || a1->iIndex == 99015 || a1->iIndex == 99016)
    {
        strcpy(tTextArray[tTextCount], "Expired (yyyy/mm/dd h:m:s): ");
        tTextColor[tTextCount++] = 2;
        tEmptyLine = 1;
    }
    if (tEmptyLine)
        strcpy(tTextArray[tTextCount++], aEmptyChar);
    tEmptyLine = 0;
    if (a1->iIndex == 99014 || a1->iIndex == 99015 || a1->iIndex == 99016)
    {
        strcpy(tTextArray[tTextCount], ": 2022/07/26 13:59:59 GMT+7");
        tTextColor[tTextCount++] = 2;
        tEmptyLine = 1;
    }
    if (tEmptyLine)
        strcpy(tTextArray[tTextCount++], aEmptyChar);
    tEmptyLine = 0;
    //
    #endif

    /*Rented Item*/
    if (tExtraValue01)
    {
        int exp_day = 0, exp_month = 0, exp_year = 0;
        exp_day = tExtraValue01 % 100;
        tExtraValue01 /= 100;
        exp_month = tExtraValue01 % 100;
        tExtraValue01 /= 100;
        exp_year = tExtraValue01;

        sprintf(tTextArray[tTextCount], "Expired : %02d/%02d/%04d", exp_day, exp_month, exp_year);
        tTextColor[tTextCount++] = 2;
        tEmptyLine = 1;
        if (tEmptyLine)
            strcpy(tTextArray[tTextCount++], aEmptyChar);
        tEmptyLine = 0;
    }

    #ifndef ITEM_EQUIP_DETIAL
    switch (a1->iEquipInfo[0])
    {
    case 1:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1030));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 2:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1031));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 3:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1032));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    case 4:
        strcpy(tTextArray[tTextCount], mMESSAGE->Return(1033));
        tTextColor[tTextCount++] = 1;
        tEmptyLine = 1;
        break;
    }
    if (tEmptyLine)
        strcpy(tTextArray[tTextCount++], aEmptyChar);
    tEmptyLine = 0;
    #endif

    #ifndef ITEM_LEVEL_DETIAL
    if (a1->iSort <= 0 || a1->iSort > 4 && a1->iSort != 6 && a1->iSort != 99)
    {
        if (a1->iMartialLevelLimit >= 1)
        {
            sprintf(tTextArray[tTextCount], "%s : %d %s", mMESSAGE->Return(1116), a1->iMartialLevelLimit, mMESSAGE->Return(1036));
            tTextColor[tTextCount++] = 28;
            tEmptyLine = 1;
        }
        else
        {
            if (a1->iLevelLimit >= 113)
            {
                sprintf(tTextArray[tTextCount], "%s : %d %s", mMESSAGE->Return(1035), a1->iLevelLimit - 112, mMESSAGE->Return(1036));
            }
            else
            {
                sprintf(tTextArray[tTextCount], "%s : %d %s", mMESSAGE->Return(1034), a1->iLevelLimit, mMESSAGE->Return(1036));
            }
            tTextColor[tTextCount++] = 28;
            tEmptyLine = 1;
        }
    }
    if (tEmptyLine)
        strcpy(tTextArray[tTextCount++], aEmptyChar);
    tEmptyLine = 0;
    #endif

    #ifndef ITEM_STAT_DETIAL
    if (a1->iStrength > 0)
    {
        sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1037), a1->iStrength);
        tTextColor[tTextCount++] = 5;
        tEmptyLine = 1;
    }
    if (a1->iDexterity > 0)
    {
        sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1038), a1->iDexterity);
        tTextColor[tTextCount++] = 5;
        tEmptyLine = 1;
    }
    if (a1->iVitality > 0)
    {
        sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1039), a1->iVitality);
        tTextColor[tTextCount++] = 5;
        tEmptyLine = 1;
    }
    if (a1->iIntelligent > 0)
    {
        sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1040), a1->iIntelligent);
        tTextColor[tTextCount++] = 5;
        tEmptyLine = 1;
    }
    if (a1->iSort == 28)
    {
        tAmuletHP = (int)mPET->ReturnAmuletLifeValue(a1->iIndex);
        if ( tAmuletHP > 0 )
        {
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1123), tAmuletHP);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
        tAmuletMP = (int)mPET->ReturnAmuletManaValue(a1->iIndex);
        if ( tAmuletMP > 0)
        {
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1124), tAmuletMP);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
        #ifdef GIFT_EVENT
        tAmuletATK = (int)mPET->ReturnAmuletAttackValue(a1->iIndex);
        if ( tAmuletATK > 0 )
        {
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1041), tAmuletATK);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
        tAmuletDEF = (int)mPET->ReturnAmuletDefenseValue(a1->iIndex);
        if ( tAmuletDEF > 0 )
        {
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1042), tAmuletDEF);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
        #endif
    }
    if (a1->iSort == 31 || a1->iSort == 32 || a1->iSort == 33 )
    {
        tAmuletHP2 = (int)mPET->ReturnAmuletLifeValue2(a1->iIndex);
        if ( tAmuletHP2 > 0 )
        {
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1123), tAmuletHP2);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
        tAmuletMP2 = (int)mPET->ReturnAmuletManaValue2(a1->iIndex);
        if ( tAmuletMP2 > 0 )
        {
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1124), tAmuletMP2);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
    }

    if (tEmptyLine)
        strcpy(tTextArray[tTextCount++], aEmptyChar);
    tEmptyLine = 0;

#ifdef USE_STELLAR_CORE
    if (IsValidStellarCore(iIndex))
    {
        tStellarStatCRTDEF = fct->GetStellarCRTDEF(iIndex);
        tStellarStatDMG = fct->GetStellarDMG(iIndex);
        tStellarStatDEF = fct->GetStellarDEF(iIndex);
        tStellarStatEDMG = fct->GetStellarEDMG(iIndex);
        tStellarStatEDEF = fct->GetStellarEDEF(iIndex);

        if (tStellarStatCRTDEF > 0)
        {
            sprintf(tTextArray[tTextCount], "Crit Def : %d", tStellarStatCRTDEF);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
        if (tStellarStatDMG > 0)
        {
            sprintf(tTextArray[tTextCount], "Demage : %d", tStellarStatDMG);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
        if (tStellarStatDEF > 0)
        {
            sprintf(tTextArray[tTextCount], "Defense : %d", tStellarStatDEF);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
        if (tStellarStatEDMG > 0)
        {
            sprintf(tTextArray[tTextCount], "Attr. Demage : %d", tStellarStatEDMG);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
        if (tStellarStatEDEF > 0)
        {
            sprintf(tTextArray[tTextCount], "Attr. Defense : %d", tStellarStatEDEF);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
        if (tEmptyLine)
            strcpy(tTextArray[tTextCount++], aEmptyChar);
        tEmptyLine = 0;
    }
#endif // USE_STELLAR_CORE


    #ifdef USE_ANIMAL_POWER_INV
    if (CheckMount(iIndex) && tValue)
    {

        int tColorNumber[2];
        tColorNumber[0] = 3;
        tColorNumber[1] = 25;
        MOUNT_POWER tMountPower;
        //int iMountStatColor = 27;
        GetAnimalPower2(tValue, &tMountPower);
        if (tMountPower.aHP)
        {
            sprintf(tTextArray[tTextCount], "%s : +%d", mMESSAGE->Return(1039), 100 * tMountPower.aHP);
            tTextColor[tTextCount++] = tColorNumber[tMountPower.aHP / 9];
        }

        if (tMountPower.aMP)
        {
            sprintf(tTextArray[tTextCount], "%s : +%d", mMESSAGE->Return(1040), 200 * tMountPower.aMP);
            tTextColor[tTextCount++] = tColorNumber[tMountPower.aMP / 9];
        }

        if (tMountPower.aDmg)
        {
            sprintf(tTextArray[tTextCount], "%s : +%d", mMESSAGE->Return(1041), 50 * tMountPower.aDmg);
            tTextColor[tTextCount++] = tColorNumber[tMountPower.aDmg / 9];
        }

        if (tMountPower.aDef)
        {
            sprintf(tTextArray[tTextCount], "%s : +%d", mMESSAGE->Return(1042), 100 * tMountPower.aDef);
            tTextColor[tTextCount++] = tColorNumber[tMountPower.aDef / 9];
        }

        if (tMountPower.aHit)
        {
            sprintf(tTextArray[tTextCount], "%s : +%d", mMESSAGE->Return(1043), 100 * tMountPower.aHit);
            tTextColor[tTextCount++] = tColorNumber[tMountPower.aHit / 9];
        }

        if (tMountPower.aDodge)
        {
            sprintf(tTextArray[tTextCount], "%s : +%d", mMESSAGE->Return(1044), 100 * tMountPower.aDodge);
            tTextColor[tTextCount++] = tColorNumber[tMountPower.aDodge / 9];
        }

        if (tMountPower.aEleDmg)
        {
            sprintf(tTextArray[tTextCount], "%s : +%d", mMESSAGE->Return(1047), 50 * tMountPower.aEleDmg);
            tTextColor[tTextCount++] = tColorNumber[tMountPower.aEleDmg / 9];
        }

        if (tMountPower.aEleDef)
        {
            sprintf(tTextArray[tTextCount], "%s : +%d", mMESSAGE->Return(1048), 50 * tMountPower.aEleDef);
            tTextColor[tTextCount++] = tColorNumber[tMountPower.aEleDef / 9];
        }
    }
    #endif
    
    #if defined(USE_ENCHANT_COSTUME) && !defined(USE_ENCHANT_COSTUME_V2)
    if (bIsCostume && tISValue)
    {
        COSTUME_ENCHANT_POWER costumePower;
        GetEnchantCostumeValue0(tISValue, &costumePower);

        //tColorNumber = 3;//yellow
        //tColorNumber = 5;//green
        //tColorNumber = 25;//pink

        int tColorNumber = 26;//pink

        sprintf(tTextArray[tTextCount], "%s : +%d", mMESSAGE->Return(1041), costumePower.dmg);
        tTextColor[tTextCount++] = tColorNumber;

        sprintf(tTextArray[tTextCount], "%s : +%d", mMESSAGE->Return(1042), costumePower.def);
        tTextColor[tTextCount++] = tColorNumber;

        sprintf(tTextArray[tTextCount], "%s : +%d", mMESSAGE->Return(1039), costumePower.hp);
        tTextColor[tTextCount++] = tColorNumber;

        sprintf(tTextArray[tTextCount], "%s : +%d", mMESSAGE->Return(1040), costumePower.mp);
        tTextColor[tTextCount++] = tColorNumber;

        strcpy(tTextArray[tTextCount++], aEmptyChar);

    }
	#endif

    #endif
    
    if ( a1->iAttackPower > 0 )
    {
        BOOL defaultAtk = FALSE;
        BOOL defaultAtk2 = FALSE;
        switch (a1->iSort)
        {
        case 6:
            if (tISort2 == 2 || tISValue <= 0)
            {
                defaultAtk = TRUE;
                break;
            }
            if (a1->iIndex == 213 || a1->iIndex == 214 || a1->iIndex == 215 || a1->iIndex == 216 || a1->iIndex == 217 || a1->iIndex == 218 || a1->iIndex == 2303 || a1->iIndex == 2304 || a1->iIndex == 2305)
                tWingAtkVal = 23.4f;
            else
                tWingAtkVal = 11.7f;
            sprintf(tTextArray[tTextCount], "%s : %d(+%d)", mMESSAGE->Return(1041), a1->iAttackPower, int((float)tISValue* tWingAtkVal));
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
            break;
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:

            if (tISort2 == 1 || tISort2 == 4)
            {
                if (tISValue <= 0)
                {
                    defaultAtk = TRUE;
                    break;
                }
                if (tISValue >= 100)
                    tISValue -= 100;
                defaultAtk2 = TRUE;
                break;
            }

            if (tIUValue <= 0)
            {
                if (a1->iCheckSetItem == 3)
                {
                    if (tISValue <= 0)
                    {
                        sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1041), a1->iAttackPower);
                    }
                    else
                    {
                        sprintf(tTextArray[tTextCount], "%s : %d(+%d)", mMESSAGE->Return(1041), a1->iAttackPower, mUTIL->ReturnIUBonus(tISValue));
                    }
                    tTextColor[tTextCount++] = 27;
                    tEmptyLine = 1;
                }
                else
                {
                    if (tISValue <= 0)
                    {
                        sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1041), a1->iAttackPower);
                    }
                    else
                    {
                        sprintf(tTextArray[tTextCount], "%s : %d(+%d)", mMESSAGE->Return(1041), a1->iAttackPower, int((float)a1->iAttackPower * (float)tISValue * 0.03f));
                    }
                    tTextColor[tTextCount++] = 27;
                    tEmptyLine = 1;
                }
            }
            else
            {
                if (a1->iCheckSetItem == 2)
                {
                    tSetIUValue = mUTIL->ReturnSetItemIUValue_AttackPower(7, tIUValue, 0);
                    if (tISValue <= 0)
                    {
                        sprintf(tTextArray[tTextCount], "%s : (%d+%d)", mMESSAGE->Return(1041), a1->iAttackPower, tSetIUValue);
                    }
                    else
                    {
                        sprintf(tTextArray[tTextCount], "%s : (%d+%d)(+%d)", mMESSAGE->Return(1041), a1->iAttackPower, tSetIUValue, int((float)a1->iAttackPower * (float)tISValue * 0.03f));
                    }
                    tTextColor[tTextCount++] = 27;
                    tEmptyLine = 1;
                }
                else
                {
                    tIUEffVal = mUTIL->ReturnIUEffectValue(a1, 1);
                    if (tISValue <= 0)
                    {
                        sprintf(tTextArray[tTextCount], "%s : (%d+%d)", mMESSAGE->Return(1041), a1->iAttackPower, tIUEffVal * tIUValue);
                    }
                    else
                    {
                        sprintf(tTextArray[tTextCount], "%s : (%d+%d)(+%d)", mMESSAGE->Return(1041), a1->iAttackPower, tIUEffVal * tIUValue, int((float)(tIUEffVal * tIUValue + a1->iAttackPower) * (float)tISValue * 0.03f));
                    }
                    tTextColor[tTextCount++] = 27;
                    tEmptyLine = 1;
                }
            }
            break;
        case 28:
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1125), a1->iAttackPower);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
            break;
        case 29:
            if (tISValue <= 0)
            {
                sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1041), a1->iAttackPower);
            }
            else
            {
                sprintf(tTextArray[tTextCount], "%s : %d(+%d)", mMESSAGE->Return(1041), a1->iAttackPower, 6 * tISValue);
            }
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
            break;
        default:
            defaultAtk = TRUE;
            break;
        }
        if (defaultAtk)
        {
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1041), a1->iAttackPower);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
        if (defaultAtk2)
        {
            sprintf(tTextArray[tTextCount], "%s : %d(+%d)", mMESSAGE->Return(1041), a1->iAttackPower, 1200 * tISValue);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
    }
    
    if (a1->iDefensePower > 0)
    {
        BOOL defaultDef = FALSE;
        BOOL defaultDef2 = FALSE;
        switch (a1->iSort)
        {
        case 6:
            if (tISort2 == 2 || tISValue <= 0)
            {
                defaultDef = TRUE;
                break;
            }
            if (a1->iIndex == 204 || a1->iIndex == 205 || a1->iIndex == 206 || a1->iIndex == 216 || a1->iIndex == 217 || a1->iIndex == 218 || a1->iIndex == 2303 || a1->iIndex == 2304 || a1->iIndex == 2305)
                tWingDefVal = 48.75f;
            else
                tWingDefVal = 24.35f;
            sprintf(tTextArray[tTextCount], "%s : %d(+%d)", mMESSAGE->Return(1042), a1->iDefensePower, int((float)tISValue * tWingDefVal));
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
            break;
        case 8:
            if (tIUValue <= 0)
            {
                if (tISValue <= 0)
                {
                    sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1042), a1->iDefensePower);
                }
                else
                {
                    sprintf(tTextArray[tTextCount], "%s : %d(+%d)", mMESSAGE->Return(1042), a1->iDefensePower, 6 * tISValue);
                }
                tTextColor[tTextCount++] = 27;
                tEmptyLine = 1;
            }
            else if (a1->iCheckSetItem == 2)
            {
                tSetIUValue = mUTIL->ReturnSetItemIUValue_DefensePower(1, tIUValue, 0);
                if (tISValue <= 0)
                {
                    sprintf(tTextArray[tTextCount], "%s : (%d+%d)", mMESSAGE->Return(1042), a1->iDefensePower, tSetIUValue);
                }
                else
                {
                    sprintf(tTextArray[tTextCount], "%s : (%d+%d)(+%d)", mMESSAGE->Return(1042), a1->iDefensePower, tSetIUValue, 6 * tISValue);
                }
                tTextColor[tTextCount++] = 27;
                tEmptyLine = 1;
            }
            else
            {
                tIUEffVal = mUTIL->ReturnIUEffectValue(a1, 2);
                if (tISValue <= 0)
                {
                    sprintf(tTextArray[tTextCount], "%s : (%d+%d)", mMESSAGE->Return(1042), a1->iDefensePower, tIUEffVal * tIUValue);
                }
                else
                {
                    sprintf(tTextArray[tTextCount], "%s : (%d+%d)(+%d)", mMESSAGE->Return(1042), a1->iDefensePower, tIUEffVal * tIUValue, 6 * tISValue);
                }
                tTextColor[tTextCount++] = 27;
                tEmptyLine = 1;
            }
            break;
        case 9:

            if (tISort2 == 1 || tISort2 == 4)
            {
                if (tISValue <= 0)
                {
                    defaultDef = TRUE;
                    break;
                }
                if (tISValue >= 100)
                    tISValue -= 100;
                defaultDef2 = TRUE;
                break;
            }

            if (tIUValue <= 0)
            {
                if (tISValue <= 0)
                {
                    sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1042), a1->iDefensePower);
                }
                else
                {
                    sprintf(tTextArray[tTextCount], "%s : %d(+%d)", mMESSAGE->Return(1042), a1->iDefensePower, int((float)a1->iDefensePower * (float)tISValue * 0.03f));
                }
                tTextColor[tTextCount++] = 27;
                tEmptyLine = 1;
            }
            else
            {
                if (a1->iCheckSetItem == 2)
                {
                    tSetIUValue = mUTIL->ReturnSetItemIUValue_DefensePower(2, tIUValue, 0);
                    if (tISValue <= 0)
                    {
                        sprintf(tTextArray[tTextCount], "%s : (%d+%d)", mMESSAGE->Return(1042), a1->iDefensePower, tSetIUValue);
                    }
                    else
                    {
                        sprintf(tTextArray[tTextCount], "%s : (%d+%d)(+%d)", mMESSAGE->Return(1042), a1->iDefensePower, tSetIUValue, int((float)a1->iDefensePower * (float)tISValue * 0.03f));
                    }
                    tTextColor[tTextCount++] = 27;
                    tEmptyLine = 1;
                }
                else
                {
                    tIUEffVal = mUTIL->ReturnIUEffectValue(a1, 2);
                    if (tISValue <= 0)
                    {
                        sprintf(tTextArray[tTextCount], "%s : (%d+%d)", mMESSAGE->Return(1042), a1->iDefensePower, tIUEffVal * tIUValue);
                    }
                    else
                    {
                        sprintf(tTextArray[tTextCount], "%s : (%d+%d)(+%d)", mMESSAGE->Return(1042), a1->iDefensePower, tIUEffVal * tIUValue, int(float(tIUEffVal * tIUValue + a1->iDefensePower) * (float)tISValue * 0.03f));
                    }
                    tTextColor[tTextCount++] = 27;
                    tEmptyLine = 1;
                }
            }
            break;

        case 10:
            if (tIUValue <= 0 || tISort2 == 1 || tISort2 == 4)
            {
                defaultDef = TRUE;
                break;
            }
            if (a1->iCheckSetItem == 2)
            {
                sprintf(tTextArray[tTextCount], "%s : (%d+%d)", mMESSAGE->Return(1042), a1->iDefensePower, mUTIL->ReturnSetItemIUValue_DefensePower(3, tIUValue, 0));
            }
            else
            {
                sprintf(tTextArray[tTextCount], "%s : (%d+%d)", mMESSAGE->Return(1042), a1->iDefensePower, mUTIL->ReturnIUEffectValue(a1, 2) * tIUValue);
            }
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
            break;

        case 12:
            if (tIUValue <= 0)
            {
                defaultDef = TRUE;
                break;
            }
            if (a1->iCheckSetItem == 2)
            {
                tSetIUValue = mUTIL->ReturnSetItemIUValue_DefensePower(5, tIUValue, 0);
                sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1042), a1->iDefensePower);
            }
            else
            {
                tIUEffVal = mUTIL->ReturnIUEffectValue(a1, 2);
                sprintf(tTextArray[tTextCount], "%s : (%d+%d)", mMESSAGE->Return(1042), a1->iDefensePower, mUTIL->ReturnIUEffectValue(a1, 2) * tIUValue);
            }
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
            break;

        case 28:
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1126), a1->iDefensePower);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
            break;

        case 29:
            if (tISValue <= 0)
            {
                sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1042), a1->iDefensePower);
            }
            else
            {
                sprintf(tTextArray[tTextCount], "%s : %d(+%d)", mMESSAGE->Return(1042), a1->iDefensePower, 6 * tISValue);
            }
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
            break;
        default:
            defaultDef = TRUE;
            break;
        }
        if (defaultDef)
        {
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1042), a1->iDefensePower);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
        if (defaultDef2)
        {
            sprintf(tTextArray[tTextCount], "%s : %d(+%d)", mMESSAGE->Return(1042), a1->iDefensePower, 1000 * tISValue);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
    }

    if (a1->iAttackSucess > 0)
    {
        BOOL defaultHit = FALSE;
        BOOL defaultHit2 = FALSE;
        switch (a1->iSort)
        {
        case 10:

            if (tISort2 == 1 || tISort2 == 4)
            {
                if (tISValue <= 0)
                {
                    defaultHit = TRUE;
                    break;
                }
                if (tISValue >= 100)
                    tISValue -= 100;
                defaultHit2 = TRUE;
                break;
            }

            if (tIUValue <= 0)
            {
                if (tISValue <= 0)
                {
                    sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1043), a1->iAttackSucess);
                }
                else
                {
                    sprintf(tTextArray[tTextCount], "%s : %d(+%d)", mMESSAGE->Return(1043), a1->iAttackSucess, int((float)a1->iAttackSucess * (float)tISValue * 0.03f));
                }
                tTextColor[tTextCount++] = 27;
                tEmptyLine = 1;
            }
            else
            {
                if (a1->iCheckSetItem == 2)
                {
                    tSetIUValue = mUTIL->ReturnSetItemIUValue_AttackSuccess(3, tIUValue, 0);
                    if (tISValue <= 0)
                    {
                        sprintf(tTextArray[tTextCount], "%s : (%d+%d)", mMESSAGE->Return(1043), a1->iAttackSucess, tSetIUValue);
                    }
                    else
                    {
                        sprintf(tTextArray[tTextCount], "%s : (%d+%d)(+%d)", mMESSAGE->Return(1043), a1->iAttackSucess, tSetIUValue, int((float)a1->iAttackSucess * (float)tISValue * 0.03f));
                    }
                    tTextColor[tTextCount++] = 27;
                    tEmptyLine = 1;
                }
                else
                {
                    tIUEffVal = mUTIL->ReturnIUEffectValue(a1, 3);
                    if (tISValue <= 0)
                    {
                        sprintf(tTextArray[tTextCount], "%s : (%d+%d)", mMESSAGE->Return(1043), a1->iAttackSucess, tIUEffVal * tIUValue);
                    }
                    else
                    {
                        sprintf(tTextArray[tTextCount], "%s : (%d+%d)(+%d)", mMESSAGE->Return(1043), a1->iAttackSucess, tIUEffVal * tIUValue, int(float(tIUEffVal * tIUValue + a1->iAttackSucess) * (float)tISValue * 0.03f));
                    }
                    tTextColor[tTextCount++] = 27;
                    tEmptyLine = 1;
                }
            }
            break;

        default:
            if (a1->iSort <= 12 || a1->iSort > 21 || tIUValue <= 0 || tISort2 == 1 || tISort2 == 4)
            {
                defaultHit = TRUE;
                break;
            }

            if (a1->iCheckSetItem == 2)
            {
                sprintf(tTextArray[tTextCount], "%s : (%d+%d)", mMESSAGE->Return(1043), a1->iAttackSucess, mUTIL->ReturnSetItemIUValue_AttackSuccess(7, tIUValue, 0));
            }
            else
            {
                sprintf(tTextArray[tTextCount], "%s : (%d+%d)", mMESSAGE->Return(1043), a1->iAttackSucess, mUTIL->ReturnIUEffectValue(a1, 3) * tIUValue);
            }
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;

            break;
        }
        if (defaultHit)
        {
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1043), a1->iAttackSucess);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
        if (defaultHit2)
        {
            sprintf(tTextArray[tTextCount], "%s : %d(+%d)", mMESSAGE->Return(1043), a1->iAttackSucess, 1500 * tISValue);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
    }

    if (a1->iAttackBlock > 0)
    {
        BOOL defaultDodge = FALSE;
        BOOL defaultDodge2 = FALSE;
        switch (a1->iSort)
        {
        case 9:
            if (tIUValue <= 0 || tISort2 == 1 || tISort2 == 4)
            {
                defaultDodge = TRUE;
                break;
            }
            if (a1->iCheckSetItem == 2)
            {
                sprintf(tTextArray[tTextCount], "%s : (%d+%d)", mMESSAGE->Return(1044), a1->iAttackBlock, mUTIL->ReturnSetItemIUValue_AttackBlock(2, tIUValue, 0));
            }
            else
            {
                sprintf(tTextArray[tTextCount], "%s : (%d+%d)", mMESSAGE->Return(1044), a1->iAttackBlock, mUTIL->ReturnIUEffectValue(a1, 4) * tIUValue);
            }
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
            break;

        default:

            if (a1->iSort != 12)
            {
                defaultDodge = TRUE;
                break;
            }

            //13+
            if (tISort2 == 1 || tISort2 == 4)
            {
                if (tISValue <= 0)
                {
                    defaultDodge = TRUE;
                    break;
                }
                if (tISValue >= 100)
                    tISValue -= 100;
                defaultDodge2 = TRUE;
                break;
            }


            if (tIUValue <= 0)
            {
                if (tISValue <= 0)
                {
                    sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1044), a1->iAttackBlock);
                }
                else
                {
                    sprintf(tTextArray[tTextCount], "%s : %d(+%d)", mMESSAGE->Return(1044), a1->iAttackBlock, int((float)a1->iAttackBlock * (float)tISValue * 0.03f));
                }
                tTextColor[tTextCount++] = 27;
                tEmptyLine = 1;
            }
            else
            {
                if (a1->iCheckSetItem == 2)
                {
                    tSetIUValue = mUTIL->ReturnSetItemIUValue_AttackBlock(5, tIUValue, 0);
                    if (tISValue <= 0)
                    {
                        sprintf(tTextArray[tTextCount], "%s : (%d+%d)", mMESSAGE->Return(1044), a1->iAttackBlock, tSetIUValue);
                    }
                    else
                    {
                        sprintf(tTextArray[tTextCount], "%s : (%d+%d)(+%d)", mMESSAGE->Return(1044), a1->iAttackBlock, tSetIUValue, int((float)a1->iAttackBlock * (float)tISValue * 0.03f));
                    }
                    tTextColor[tTextCount++] = 27;
                    tEmptyLine = 1;
                }
                else
                {
                    tIUEffVal = mUTIL->ReturnIUEffectValue(a1, 4);
                    if (tISValue <= 0)
                    {
                        sprintf(tTextArray[tTextCount], "%s : (%d+%d)", mMESSAGE->Return(1044), a1->iAttackBlock, tIUEffVal * tIUValue);
                    }
                    else
                    {
                        sprintf(tTextArray[tTextCount], "%s : (%d+%d)(+%d)", mMESSAGE->Return(1044), a1->iAttackBlock, tIUEffVal * tIUValue, int(float(tIUEffVal * tIUValue + a1->iAttackBlock) * (float)tISValue * 0.03f));
                    }
                    tTextColor[tTextCount++] = 27;
                    tEmptyLine = 1;
                }
            }

            break;
        }
        if (defaultDodge)
        {
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1044), a1->iAttackBlock);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
        if (defaultDodge2)
        {
            sprintf(tTextArray[tTextCount], "%s : %d(+%d)", mMESSAGE->Return(1044), a1->iAttackBlock, 300 * tISValue);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
    }

    if (a1->iElementAttackPower > 0)
    {
        BOOL defaultEAtk = FALSE;
        BOOL defaultEAtk2 = FALSE;
        switch (a1->iSort)
        {
        case 6:

            if (tISort2 == 2 || tISValue <= 0)
            {
                defaultEAtk = TRUE;
                break;
            }

            if (a1->iIndex == 210 || a1->iIndex == 211 || a1->iIndex == 212 || a1->iIndex == 216 || a1->iIndex == 217 || a1->iIndex == 218 || a1->iIndex == 2303 || a1->iIndex == 2304 || a1->iIndex == 2305)
                tWingEleAtkVal = 7.8f;
            else
                tWingEleAtkVal = 3.9f;
            sprintf(tTextArray[tTextCount], "%s : %d(+%d)", mMESSAGE->Return(1047), a1->iElementAttackPower, int((float)tISValue * tWingEleAtkVal));
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
            break;

        default:

            if (a1->iSort != 11)
            {
                defaultEAtk = TRUE;
                break;
            }

            if (tIUValue <= 0)
            {
                if (tISort2 != 1 && tISort2 != 4 || tISValue <= 0)
                {
                    defaultEAtk = TRUE;
                    break;
                }
                if (tISValue >= 100)
                    tISValue -= 100;
                defaultEAtk2 = TRUE;
                break;
            }
            if (tISort2 == 1 || tISort2 == 4)
            {
                if (tISValue <= 0)
                {
                    defaultEAtk = TRUE;
                    break;
                }
                if (tISValue >= 100)
                    tISValue -= 100;
                defaultEAtk2 = TRUE;
                break;
            }
            if (a1->iCheckSetItem == 2)
            {
                sprintf(tTextArray[tTextCount], "%s : (%d+%d)", mMESSAGE->Return(1047), a1->iElementAttackPower, mUTIL->ReturnSetItemIUValue_ElementAttackPower(4, tIUValue, 0));
            }
            else
            {
                sprintf(tTextArray[tTextCount], "%s : (%d+%d)", mMESSAGE->Return(1047), a1->iElementAttackPower, mUTIL->ReturnIUEffectValue(a1, 5) * tIUValue);
            }
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;

            break;
        }
        if (defaultEAtk)
        {
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1047), a1->iElementAttackPower);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
        if (defaultEAtk2)
        {
            sprintf(tTextArray[tTextCount], "%s : %d(+%d)", mMESSAGE->Return(1047), a1->iElementAttackPower, 200 * tISValue);
            tTextColor[tTextCount++] = 27;
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1048), 200 * tISValue);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
    }
    
    if (a1->iElementDefensePower > 0)
    {
        BOOL defaultEDef = FALSE;
        BOOL defaultEDef2 = FALSE;
        switch (a1->iSort)
        {
        case 6:
            if (tISort2 != 2 && tISValue > 0)
            {
                if (a1->iIndex == 207 || a1->iIndex == 208 || a1->iIndex == 209 || a1->iIndex == 216 || a1->iIndex == 217 || a1->iIndex == 218 || a1->iIndex == 2303 || a1->iIndex == 2304 || a1->iIndex == 2305)
                    tWingEleDefVal = 7.8f;
                else
                    tWingEleDefVal = 3.9f;
                sprintf(tTextArray[tTextCount], "%s : %d(+%d)", mMESSAGE->Return(1048), a1->iElementDefensePower, int((float)tISValue * tWingEleDefVal));
                tTextColor[tTextCount++] = 27;
                tEmptyLine = 1;
                break;
            }
            defaultEDef = TRUE;
            break;

        default:

            if (a1->iSort != 7)
            {
                defaultEDef = TRUE;
                break;
            }
            if (tIUValue <= 0)
            {
                if (tISort2 != 1 && tISort2 != 4 || tISValue <= 0)
                {
                    defaultEDef = TRUE;
                    break;
                }
                if (tISValue >= 100)
                    tISValue -= 100;
                defaultEDef2 = TRUE;
            }
            else
            {
                if (tISort2 != 1 && tISort2 != 4)
                {
                    if (a1->iCheckSetItem == 2)
                    {
                        sprintf(tTextArray[tTextCount], "%s : (%d+%d)", mMESSAGE->Return(1048), a1->iElementDefensePower, mUTIL->ReturnSetItemIUValue_ElementDefensePower(0, tIUValue, 0));
                    }
                    else
                    {
                        sprintf(tTextArray[tTextCount], "%s : (%d+%d)", mMESSAGE->Return(1048), a1->iElementDefensePower, mUTIL->ReturnIUEffectValue(a1, 6) * tIUValue);
                    }
                    tTextColor[tTextCount++] = 27;
                    tEmptyLine = 1;
                    break;
                }
                if (tISValue <= 0)
                {
                    defaultEDef = TRUE;
                    break;
                }
                if (tISValue >= 100)
                    tISValue -= 100;
                defaultEDef2 = TRUE;
            }

            break;
        }
        if (defaultEDef)
        {
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1048), a1->iElementDefensePower);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
        if (defaultEDef2)
        {
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1048), a1->iElementDefensePower);
            tTextColor[tTextCount++] = 27;
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1123), 500 * tISValue);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
    }

    if (a1->iCritical > 0)
    {
        if (a1->iSort != 11 || tISort2 == 1 || tISort2 == 4 || tISValue <= 0)
        {
            sprintf(tTextArray[tTextCount], "%s : %d(%%)", mMESSAGE->Return(1045), a1->iCritical);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
        else
        {
            sprintf(tTextArray[tTextCount], "%s : %d(+%d)(%%)", mMESSAGE->Return(1045), a1->iCritical, tISValue / 4);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
    }

    if (a1->iSort == 7)
    {
        if (tISort2 == 1 || tISort2 == 4 || tISValue <= 0)
        {
            if (a1->iLuck > 0)
            {
                sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1046), a1->iLuck);
                tTextColor[tTextCount++] = 27;
                tEmptyLine = 1;
            }
        }
        else
        {
            sprintf(tTextArray[tTextCount], "%s : %d(+%d)", mMESSAGE->Return(1046), a1->iLuck, 12 * tISValue);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
    }
    else if (a1->iLuck > 0)
    {
        sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1046), a1->iLuck);
        tTextColor[tTextCount++] = 27;
        tEmptyLine = 1;
    }
    if (tEmptyLine)
        strcpy(tTextArray[tTextCount++], aEmptyChar);
    tEmptyLine = 0;

    for (i = 0; i < 8; ++i)
    {
        if (a1->iBonusSkillInfo[i][0] >= 1)
        {
            amuletSK = mSKILL->Search( a1->iBonusSkillInfo[i][0] );
            if (amuletSK)
            {
                sprintf(tTextArray[tTextCount], "%s (+%d)", amuletSK->sName, a1->iBonusSkillInfo[i][1]);
                tTextColor[tTextCount++] = 7;
                tEmptyLine = 1;
            }
        }
    }
    if (tEmptyLine)
        strcpy(tTextArray[tTextCount++], aEmptyChar);
    tEmptyLine = 0;
    
    #if defined(USE_ENCHANT_COSTUME) && defined(USE_ENCHANT_COSTUME_V2)
    if (bIsCostume && tISValue)
    {
        COSTUME_ENCHANT_POWER costumePower;
        GetEnchantCostumeValue0(tISValue, &costumePower);

        int tColorNumber = 26;
        sprintf(tTextArray[tTextCount], "%s : +%d", mMESSAGE->Return(1037), tISValue);
        tTextColor[tTextCount++] = tColorNumber;

        sprintf(tTextArray[tTextCount], "%s : +%d", mMESSAGE->Return(1038), tISValue);
        tTextColor[tTextCount++] = tColorNumber;

        sprintf(tTextArray[tTextCount], "%s : +%d", mMESSAGE->Return(1039), tISValue);
        tTextColor[tTextCount++] = tColorNumber;

        sprintf(tTextArray[tTextCount], "%s : +%d", mMESSAGE->Return(1040), tISValue);
        tTextColor[tTextCount++] = tColorNumber;

        sprintf(tTextArray[tTextCount], "%s : +%d", mMESSAGE->Return(1046), tISValue * 2);
        tTextColor[tTextCount++] = tColorNumber;

        if (tISValue >= 10)
        {
            if (tISValue == 96)
                sprintf(tTextArray[tTextCount], "%s : +10%%", mMESSAGE->Return(1045), tISValue);
            else
                sprintf(tTextArray[tTextCount], "%s : +%d%%", mMESSAGE->Return(1045), tISValue / 10);
            tTextColor[tTextCount++] = tColorNumber;
        }

        strcpy(tTextArray[tTextCount++], aEmptyChar);
    }
    #endif
    if (bIsRune && tISValue)
    {
        int tColorNumber = 26;
        if (ReturnISValue(tValue) > 0)
        {
            sprintf(tTextArray[tTextCount], "STR : +%d", ReturnISValue(tValue));
            tTextColor[tTextCount++] = tColorNumber;
        }
        if (ReturnIUValue(tValue) > 0)
        {
            sprintf(tTextArray[tTextCount], "DEX : +%d", ReturnIUValue(tValue));
            tTextColor[tTextCount++] = tColorNumber;
        }
        if (ReturnIMValue(tValue) > 0)
        {
            sprintf(tTextArray[tTextCount], "VIT : +%d", ReturnIMValue(tValue));
            tTextColor[tTextCount++] = tColorNumber;
        }
        if (ReturnIZValue(tValue) > 0)
        {
            sprintf(tTextArray[tTextCount], "INT : +%d", ReturnIZValue(tValue));
            tTextColor[tTextCount++] = tColorNumber;
        }

        strcpy(tTextArray[tTextCount++], aEmptyChar);
    }

    switch (a1->iSort)
    {
    case 2:
        switch (a1->iPotionType[0])
        {
        case 1:
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1049), a1->iPotionType[1]);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
            break;
        case 2:
            sprintf(tTextArray[tTextCount], "%s : %d(%%)", mMESSAGE->Return(1050), a1->iPotionType[1]);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
            break;
        case 3:
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1051), a1->iPotionType[1]);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
            break;
        case 4:
            sprintf(tTextArray[tTextCount], "%s : %d(%%)", mMESSAGE->Return(1052), a1->iPotionType[1]);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
            break;
        case 5:
            sprintf(tTextArray[tTextCount], "%s : %d(%%)", mMESSAGE->Return(1050), a1->iPotionType[1]);
            tTextColor[tTextCount++] = 3;
            sprintf(tTextArray[tTextCount], "%s : %d(%%)", mMESSAGE->Return(1052), a1->iPotionType[1]);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
            break;
        case 6:
        case 16:
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1053), a1->iPotionType[1]);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
            break;
        }
        break;
    case 5:
        amuletSK = mSKILL->Search(a1->iGainSkillNumber);
        if (amuletSK)
        {
            sprintf(tTextArray[tTextCount], "%s : %s", mMESSAGE->Return(1122), amuletSK->sName);
            tTextColor[tTextCount++] = 3;
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1121), amuletSK->sLearnSkillPoint);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
        }
        break;
    case 7:
        if (a1->iLastAttackBonusInfo[0] > 0)
        {
            sprintf(tTextArray[tTextCount], "%s : %d(%%)", mMESSAGE->Return(1055), a1->iLastAttackBonusInfo[0]);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
        }
        if (a1->iLastAttackBonusInfo[1] > 0)
        {
            sprintf(tTextArray[tTextCount], "%s : %d(%%)", mMESSAGE->Return(1056), a1->iLastAttackBonusInfo[1]);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
        }
        if (a1->iCapeInfo[2] > 0)
        {
            sprintf(tTextArray[tTextCount], "%s : +%d", mMESSAGE->Return(1059), a1->iCapeInfo[2]);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
        }
        break;
    case 8:
        if (a1->iCapeInfo[0] > 0)
        {
            sprintf(tTextArray[tTextCount], "%s : %d(%%)", mMESSAGE->Return(1057), a1->iCapeInfo[0]);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
        }
        if (a1->iCapeInfo[1] > 0)
        {
            sprintf(tTextArray[tTextCount], "%s : %d(%%)", mMESSAGE->Return(1058), a1->iCapeInfo[1]);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
        }
        if (a1->iCapeInfo[2] > 0)
        {
            sprintf(tTextArray[tTextCount], "%s : +%d", mMESSAGE->Return(1059), a1->iCapeInfo[2]);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
        }
        break;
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
        if (a1->iCapeInfo[2] > 0)
        {
            sprintf(tTextArray[tTextCount], "%s : +%d", mMESSAGE->Return(1059), a1->iCapeInfo[2]);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
        }
        break;
    case 22:
        sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1054), tActivityValue);
        tTextColor[tTextCount++] = 3;
        tPetLife = (int)mPET->ReturnLifeValue(a1->iIndex, tValue);
        if (tPetLife > 0)
        {
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1123), tPetLife);
            tTextColor[tTextCount++] = 3;
        }
        tPetMana = (int)mPET->ReturnManaValue(a1->iIndex, tValue);
        if (tPetMana > 0)
        {
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1124), tPetMana);
            tTextColor[tTextCount++] = 3;
        }
        tPetAtk = (int)mPET->ReturnAttackPower(a1->iIndex, tValue, tActivityValue);
        if (tPetAtk > 0)
        {
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1125), tPetAtk);
            tTextColor[tTextCount++] = 3;
        }
        tPetDef = (int)mPET->ReturnDefensePower(a1->iIndex, tValue, tActivityValue);
        if (tPetDef > 0)
        {
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1126), tPetDef);
            tTextColor[tTextCount++] = 3;
        }
        tPetAtk2 = mPET->ReturnAttackPower2(a1->iIndex, tValue, tActivityValue);
        if (tPetAtk2 > 0)
        {
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1098), tPetAtk2);
            tTextColor[tTextCount++] = 34;
        }
        tEmptyLine = 1;
        break;
    case 28:
        if (tValue > 0)
        {
            amuletIU = 0;
            amuletIM = 0;
            amuletMID = 0;
            amuletSIndex = 0;
            amuletIMID = 0;
            amuletIS = mUTIL->ReturnISValue(tValue) / 10;
            switch (amuletIS)
            {
            case 1:
                amuletMID = 1125;
                break;
            case 2:
                amuletMID = 1123;
                break;
            case 3:
                amuletMID = 2506;
                break;
            case 4:
                amuletMID = 1124;
                break;
            case 5:
                amuletMID = 1104;
                break;
            case 6:
                amuletMID = 1105;
                break;
            }
            if (amuletMID > 0)
            {
                sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(amuletMID), mPET->ReturnAmuletISValue(a1->iIndex, tValue, amuletIS));
                tTextColor[tTextCount++] = 3;
            }
            amuletIU = mUTIL->ReturnIUValue(tValue) / 10;
            switch (amuletIU)
            {
            case 1:
                amuletSIndex = 103;
                break;
            case 2:
                amuletSIndex = 82;
                break;
            case 3:
                amuletSIndex = 83;
                break;
            case 4:
                amuletSIndex = 105;
                break;
            case 5:
                amuletSIndex = 104;
                break;
            case 6:
                amuletSIndex = 84;
                break;
            }
            amuletSK = mSKILL->Search(amuletSIndex);
            if (!amuletSK)
                amuletSIndex = 0;
            if (amuletSIndex > 0)
            {
                sprintf(tTextArray[tTextCount], "%s : %d", amuletSK->sName, mPET->ReturnAmuletIUValue(a1->iIndex, tValue, amuletIU));
                tTextColor[tTextCount++] = 3;
            }
            amuletIM = mUTIL->ReturnIMValue(tValue) / 10;
            switch (amuletIM)
            {
            case 1:
                amuletIMID = 1125;
                break;
            case 2:
                amuletIMID = 1123;
                break;
            case 3:
                amuletIMID = 1104;
                break;
            case 4:
                amuletIMID = 1105;
                break;
            case 5:
                amuletIMID = 1107;
                break;
            }
            if (amuletIMID > 0)
            {
                sprintf(tTextArray[tTextCount], "%s : %.1f", mMESSAGE->Return(amuletIMID), mPET->ReturnAmuletIMValue(a1->iIndex, tValue, amuletIM));
                tTextColor[tTextCount++] = 3;
            }
        }
        break;
    case 29:
        if (a1->iCapeInfo[0] > 0)
        {
            sprintf(tTextArray[tTextCount], "%s : %d(%%)", mMESSAGE->Return(1057), a1->iCapeInfo[0]);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
        }
        if (a1->iCapeInfo[1] > 0)
        {
            sprintf(tTextArray[tTextCount], "%s : %d(%%)", mMESSAGE->Return(1058), a1->iCapeInfo[1]);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
        }
        if (a1->iCapeInfo[2] > 0)
        {
            sprintf(tTextArray[tTextCount], "%s : +%d", mMESSAGE->Return(1059), a1->iCapeInfo[2]);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
        }
        if (tValue > 0)
        {
            tDataIndex = 0;
            tIUSort = mUTIL->ReturnIUValue(tValue) / 10;
            switch (tIUSort)
            {
            case 1:
                tDataIndex = 1041;
                break;
            case 2:
                tDataIndex = 1042;
                break;
            case 3:
                tDataIndex = 1123;
                break;
            case 4:
                tDataIndex = 1124;
                break;
            case 5:
                tDataIndex = 1047;
                break;
            case 6:
                tDataIndex = 1048;
                break;
            case 7:
                tDataIndex = 1045;
                break;
            case 8:
                tDataIndex = 1058;
                break;
            }
            if (tDataIndex > 0)
            {
                if (tIUSort == 7 || tIUSort == 8)
                {
                    sprintf(tTextArray[tTextCount], "%s : %.1f", mMESSAGE->Return(tDataIndex), mUTIL->ReturnCapeIUValue(a1->iIndex, tValue, tIUSort));
                    tTextColor[tTextCount++] = 3;
                }
                else
                {
                    sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(tDataIndex), (int)mUTIL->ReturnCapeIUValue(a1->iIndex, tValue, tIUSort));
                    tTextColor[tTextCount++] = 3;
                }
            }
        }
        break;
    case 30:
        tNewMountAbEleAtk = (int)mUTIL->ReturnNewAnimalAbsorbBuff(1, a1->iIndex);
        tNewMountAbEleDef = (int)mUTIL->ReturnNewAnimalAbsorbBuff(2, a1->iIndex);
        tNewMountAbEleCri = (int)mUTIL->ReturnNewAnimalAbsorbBuff(3, a1->iIndex);
        tNewMountAbAtkDefRate = (int)mUTIL->ReturnNewAnimalAbsorbBuff(4, a1->iIndex);
        tNewMountAbHP = (int)mUTIL->ReturnNewAnimalAbsorbBuff(5, a1->iIndex);
        if (tNewMountAbEleAtk > 0)
        {
            sprintf(tTextArray[tTextCount], "%s : %d%%", mMESSAGE->Return(1047), tNewMountAbEleAtk);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
        if (tNewMountAbEleDef > 0)
        {
            sprintf(tTextArray[tTextCount], "%s : %d%%", mMESSAGE->Return(1048), tNewMountAbEleDef);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
        if (tNewMountAbEleCri > 0)
        {
            sprintf(tTextArray[tTextCount], "%s : %d%%", mMESSAGE->Return(1045), tNewMountAbEleCri);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
        if (tNewMountAbAtkDefRate > 0)
        {
            sprintf(tTextArray[tTextCount], "%s : %d%%", mMESSAGE->Return(1058), tNewMountAbAtkDefRate);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
        if (tNewMountAbHP > 0)
        {
            sprintf(tTextArray[tTextCount], "%s : %d%%", mMESSAGE->Return(1123), tNewMountAbHP);
            tTextColor[tTextCount++] = 27;
            tEmptyLine = 1;
        }
        tscreenX = mMYINFO[0].mScreenXSize / 2 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2735]) / 2;
        tscreenY = mMYINFO[0].mScreenYSize / 2 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2735]) / 2;
        for (i = 0; i < 10; i++)
        {
            tAnimalAttrX = tscreenX + 55 * (i % 5) + 19;
            tAnimalAttrY = tscreenY + 55 * (i / 5) + 41;
            if (mX > tAnimalAttrX && mX < tAnimalAttrX + 55 && mY > tAnimalAttrY && mY < tAnimalAttrY + 55)
            {
                v505 = 10 * (mMYINFO[0].mUseAvatar.aAnimalExpActivity[i] / 10000000);
                v507 = 10 * (mMYINFO[0].mUseAvatar.aAnimalExpActivity[i] % 1000000 / 10000);
                v510 = 10 * (mMYINFO[0].mUseAvatar.aAnimalExpActivity[i] % 1000 / 10);
                switch (v505)
                {
                case 10:
                    sprintf(tTextArray[tTextCount], "%s : %d%%", mMESSAGE->Return(1041), (int)mUTIL->ReturnNewPower(1, 10, mMYINFO[0].mUseAvatar.aAnimalExpActivity[i]));
                    tTextColor[tTextCount++] = 27;
                    tEmptyLine = 1;
                    break;
                case 20:
                    sprintf(tTextArray[tTextCount], "%s : %d%%", mMESSAGE->Return(1042), (int)mUTIL->ReturnNewPower(1, 20, mMYINFO[0].mUseAvatar.aAnimalExpActivity[i]));
                    tTextColor[tTextCount++] = 27;
                    tEmptyLine = 1;
                    break;
                case 70:
                    sprintf(tTextArray[tTextCount], "%s : %d%%", mMESSAGE->Return(1047), (int)mUTIL->ReturnNewPower(1, 70, mMYINFO[0].mUseAvatar.aAnimalExpActivity[i]));
                    tTextColor[tTextCount++] = 27;
                    tEmptyLine = 1;
                    break;
                case 80:
                    sprintf(tTextArray[tTextCount], "%s : %d%%", mMESSAGE->Return(1048), (int)mUTIL->ReturnNewPower(1, 80, mMYINFO[0].mUseAvatar.aAnimalExpActivity[i]));
                    tTextColor[tTextCount++] = 27;
                    tEmptyLine = 1;
                    break;
                }
                if (v507 == 30)
                {
                    sprintf(tTextArray[tTextCount], "%s : %d%%", mMESSAGE->Return(1123), (int)mUTIL->ReturnNewPower(2, 30, mMYINFO[0].mUseAvatar.aAnimalExpActivity[i]));
                    tTextColor[tTextCount++] = 27;
                    tEmptyLine = 1;
                }
                else if (v507 == 130)
                {
                    sprintf(tTextArray[tTextCount], "%s : %d%%", mMESSAGE->Return(1045), (int)mUTIL->ReturnNewPower(2, 130, mMYINFO[0].mUseAvatar.aAnimalExpActivity[i]));
                    tTextColor[tTextCount++] = 27;
                    tEmptyLine = 1;
                }
                switch (v510)
                {
                case 10:
                    sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1098), (int)mUTIL->ReturnNewPower(3, 10, mMYINFO[0].mUseAvatar.aAnimalExpActivity[i]));
                    tTextColor[tTextCount++] = 3;
                    tEmptyLine = 1;
                    break;
                case 20:
                    sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(2506), (int)mUTIL->ReturnNewPower(3, 20, mMYINFO[0].mUseAvatar.aAnimalExpActivity[i]));
                    tTextColor[tTextCount++] = 3;
                    tEmptyLine = 1;
                    break;
                case 30:
                    sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1104), (int)mUTIL->ReturnNewPower(3, 30, mMYINFO[0].mUseAvatar.aAnimalExpActivity[i]));
                    tTextColor[tTextCount++] = 3;
                    tEmptyLine = 1;
                    break;
                case 40:
                    sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1123), (int)mUTIL->ReturnNewPower(3, 40, mMYINFO[0].mUseAvatar.aAnimalExpActivity[i]));
                    tTextColor[tTextCount++] = 3;
                    tEmptyLine = 1;
                    break;
                case 50:
                    sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1126), (int)mUTIL->ReturnNewPower(3, 50, mMYINFO[0].mUseAvatar.aAnimalExpActivity[i]));
                    tTextColor[tTextCount++] = 3;
                    tEmptyLine = 1;
                    break;
                case 60:
                    sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1105), (int)mUTIL->ReturnNewPower(3, 60, mMYINFO[0].mUseAvatar.aAnimalExpActivity[i]));
                    tTextColor[tTextCount++] = 3;
                    tEmptyLine = 1;
                    break;
                }
            }
        }
        break;
    case 31:
    case 32:
    case 33:
        if (a1->iCapeInfo[2] > 0)
        {
            sprintf(tTextArray[tTextCount], "%s : +%d", mMESSAGE->Return(1059), a1->iCapeInfo[2]);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
        }
        break;
    }
    if (tEmptyLine)
        strcpy(tTextArray[tTextCount++], aEmptyChar);

    if ((a1->iType == 3 || a1->iType == 4 || a1->iType == 5 || a1->iType == 6) && tIMValue > 0)
    {
        switch (a1->iSort)
        {
        case 7:
            sprintf(tTextArray[tTextCount], mMESSAGE->Return(1933), tIMValue);
            tTextColor[tTextCount++] = 3;
            sprintf(tTextArray[tTextCount], "%s : %d%%", mMESSAGE->Return(1795), tIMValue);
            tTextColor[tTextCount++] = 3;
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1037), 5 * bIsMaxRefine + 5 * tIMValue);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
            break;
        case 8:
        case 29:
            sprintf(tTextArray[tTextCount], mMESSAGE->Return(1933), tIMValue);
            tTextColor[tTextCount++] = 3;
            sprintf(tTextArray[tTextCount], "%s : %.1f%%", mMESSAGE->Return(1796), float(tIMValue * 1.6f));
            tTextColor[tTextCount++] = 3;
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1038), 5 * bIsMaxRefine + 5 * tIMValue);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
            break;
        case 9:
            sprintf(tTextArray[tTextCount], mMESSAGE->Return(1933), tIMValue);
            tTextColor[tTextCount++] = 3;
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1123), 400 * tIMValue);
            tTextColor[tTextCount++] = 3;
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1040), 5 * bIsMaxRefine + 5 * tIMValue);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
            break;
        case 10:
            sprintf(tTextArray[tTextCount], mMESSAGE->Return(1933), tIMValue);
            tTextColor[tTextCount++] = 3;
            sprintf(tTextArray[tTextCount], "%s : %.1f%%", mMESSAGE->Return(1103), float(tIMValue * 0.5f));
            tTextColor[tTextCount++] = 3;
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1038), 5 * bIsMaxRefine + 5 * tIMValue);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
            break;
        case 11:
            sprintf(tTextArray[tTextCount], mMESSAGE->Return(1933), tIMValue);
            tTextColor[tTextCount++] = 3;
            sprintf(tTextArray[tTextCount], "%s : %.1f%%", mMESSAGE->Return(1794), float(tIMValue * 0.1f));
            tTextColor[tTextCount++] = 3;
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1039), 5 * bIsMaxRefine + 5 * tIMValue);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
            break;
        case 12:
            sprintf(tTextArray[tTextCount], mMESSAGE->Return(1933), tIMValue);
            tTextColor[tTextCount++] = 3;
            sprintf(tTextArray[tTextCount], "%s : %.1f%%", mMESSAGE->Return(1102), float(tIMValue * 0.5f));
            tTextColor[tTextCount++] = 3;
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1038), 5 * bIsMaxRefine + 5 * tIMValue);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
            break;
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
            sprintf(tTextArray[tTextCount], mMESSAGE->Return(1933), tIMValue);
            tTextColor[tTextCount++] = 3;
            sprintf(tTextArray[tTextCount], "%s : %d%%", mMESSAGE->Return(1107), tIMValue);
            tTextColor[tTextCount++] = 3;
            sprintf(tTextArray[tTextCount], "%s : %d", mMESSAGE->Return(1040), 5 * bIsMaxRefine + 5 * tIMValue);
            tTextColor[tTextCount++] = 3;
            tEmptyLine = 1;
            break;
        }
        if (tEmptyLine)
            strcpy(tTextArray[tTextCount++], aEmptyChar);
    }
    
    switch (tISort2)
    {
    case 2:
        v502[0] = 0;
        v502[1] = 0;
        v501 = 0;
        if (tISValue > 0)
        {
            v502[0] = mINVENUI->GetSocketMessage2(1, tISValue, &v502[1], &v501);
            sprintf(tString, mMESSAGE->Return(v502[0]), v502[1]);
            strcpy(tTextArray[tTextCount], tString);
            tTextColor[tTextCount++] = 3;
        }
        if (tIUValue > 0)
        {
            v502[0] = mINVENUI->GetSocketMessage2(1, tIUValue, &v502[1], &v501);
            sprintf(tString, mMESSAGE->Return(v502[0]), v502[1]);
            strcpy(tTextArray[tTextCount], tString);
            tTextColor[tTextCount++] = 3;
        }
        if (tIMValue > 0)
        {
            v502[0] = mINVENUI->GetSocketMessage2(1, tIMValue, &v502[1], &v501);
            sprintf(tString, mMESSAGE->Return(v502[0]), v502[1]);
            strcpy(tTextArray[tTextCount], tString);
            tTextColor[tTextCount++] = 3;
        }
        tIZValue = mUTIL->ReturnIZValue(tValue);
        if (tIZValue > 0)
        {
            v502[0] = mINVENUI->GetSocketMessage2(2, tIZValue, &v502[1], &v501);
            sprintf(tString, mMESSAGE->Return(v502[0]), v502[1], v501);
            strcpy(tTextArray[tTextCount], tString);
            tTextColor[tTextCount++] = 3;
        }
        break;
    case 1:
        if (tIUValue > 0)
        {
            tIULife[1] = 0;
            tIULife[2] = 0;
            tIULife[0] = mUTIL->IsIUForLife(tIUValue, &tIULife[1], &tIULife[2]) + 2681;
            if (tIULife[0] > 0)
            {
                sprintf(tTextArray[tTextCount], mMESSAGE->Return(tIULife[0]), tIULife[1], tIULife[2]);
                tTextColor[tTextCount++] = 3;
            }
        }
        break;
    case 4:
        sprintf(tTextArray[tTextCount], mMESSAGE->Return(2681), 5 - tIUValue);
        tTextColor[tTextCount++] = 3;
        break;
    case 5:
    case 6:
        if (tISValue > 0)
        {
            sprintf(tString, "%s : %d%%", mMESSAGE->Return(mINVENUI->GetSocketMessage3(1, tISValue)), (tISValue % 10));
            strcpy(tTextArray[tTextCount], tString);
            tTextColor[tTextCount++] = 3;
        }
        if (tIUValue > 0)
        {
            sprintf(tString, "%s : + %d", mMESSAGE->Return(mINVENUI->GetSocketMessage3(2, tIUValue)), (tIUValue % 10));
            strcpy(tTextArray[tTextCount], tString);
            tTextColor[tTextCount++] = 3;
        }
        if (tIMValue > 0)
        {
            sprintf(tString, "%s : %d%%", mMESSAGE->Return(mINVENUI->GetSocketMessage3(3, tIMValue)), (tIMValue % 10));
            strcpy(tTextArray[tTextCount], tString);
            tTextColor[tTextCount++] = 3;
        }
        tIZValue = mUTIL->ReturnIZValue(tValue);
        if (tIZValue > 0)
        {
            sprintf(tString, "%s : %d%%", mMESSAGE->Return(mINVENUI->GetSocketMessage3(4, tIZValue)), 2 * (tIZValue % 10));
            strcpy(tTextArray[tTextCount], tString);
            tTextColor[tTextCount++] = 3;
        }
        break;
    }
    checkTextCount = 0;
    tSocketNum = 0;
    tSocketValue[0] = 0;
    tSocketValue[1] = 0;
    tSocketValue[2] = 0;
    tSocketValue[3] = 0;
    tSocketValue[4] = 0;
    if ((a1->iType == 3 || a1->iType == 4 || a1->iType == 5 || a1->iType == 6) && (a1->iSort >= 7 && a1->iSort <= 21 || a1->iSort == 29))
    {
        tSocketNum = mUTIL->GetSocketAbility(tSocket1, tSocket2, tSocket3, &tSocketValue[0], &tSocketValue[1], &tSocketValue[2], &tSocketValue[3], &tSocketValue[4]);
        checkTextCount = tTextCount;
        strcpy(tTextArray[tTextCount++], aEmptyChar);
        strcpy(tTextArray[tTextCount++], aEmptyChar);
        strcpy(tTextArray[tTextCount++], aEmptyChar);
        for (j = 0; j < 5; ++j)
        {
            if (tSocketValue[j] > 0)
            {
                v496 = tSocketValue[j] / 1000;
                v498 = tSocketValue[j] % 1000;
                if (v496 == 1)
                {
                    tSocketMsgID = mINVENUI->GetSocketMessage1(1, v498, v497, &v497[1]);
                    strcpy(tTextArray[tTextCount], mMESSAGE->Return(tSocketMsgID));
                    tTextColor[tTextCount++] = 3;
                }
                else if (v496 >= 2 && v496 <= 29)
                {
                    tSocketMsgID = mINVENUI->GetSocketMessage1(v496, v498, v497, &v497[1]);
                    sprintf(tString, mMESSAGE->Return(tSocketMsgID), v497[0], v497[1]);
                    strcpy(tTextArray[tTextCount], tString);
                    tTextColor[tTextCount++] = 3;
                }
                else if (v496 >= 30 && v496 <= 38)
                {
                    tSocketMsgID = mINVENUI->GetSocketMessage1(v496, v498, v497, &v497[1]);
                    sprintf(tString, mMESSAGE->Return(tSocketMsgID), v497[0]);
                    strcpy(tTextArray[tTextCount], tString);
                    tTextColor[tTextCount++] = 3;
                }

            }
        }
        strcpy(tTextArray[tTextCount++], aEmptyChar);
    }
    #ifdef ENCHANT_EVENT
    LB_ENCHANT_ITEM :
    #endif
    
    #ifdef USE_WAR_POINT_SYSTEM
    if (tIsBuySell == 333)
    {
        //War Point
        int wpPrice = 0, cpPrice = 0, qty = 1;

        extern void WarPoint_GetPrice(int iIndex, int tQuantity, int* wp, int* cp);
        WarPoint_GetPrice(a1->iIndex, qty, &wpPrice, &cpPrice);

        mUTIL->ChangeMoneyToString( wpPrice, tString, &tTextColor[tTextCount] );
        sprintf( tTextArray[tTextCount], "%s : %s WP", mMESSAGE->Return(1060), tString );
        //sprintf( tTextArray[tTextCount], "%s : %d WP", mMESSAGE->Return(1060), wpPrice );
        tTextColor[tTextCount] = 2;
        tTextCount++;

        mUTIL->ChangeMoneyToString( cpPrice, tString, &tTextColor[tTextCount] );
        sprintf( tTextArray[tTextCount], "%s : %s CP", mMESSAGE->Return(1060), tString );
        //sprintf( tTextArray[tTextCount], "%s : %d CP", mMESSAGE->Return(1060), cpPrice );
        tTextColor[tTextCount] = 2;
        tTextCount++;
    }
    else
    #endif
    {
        if (tIsBuySell != 1)
        {
            if (mMYINFO[0].mPresentZoneNumber == 291 && tPremium == 2)
                mUTIL->ChangeMoneyToString(int((float)a1->iBuyCost * 0.9f), tString, &tTextColor[tTextCount]);
            else
                mUTIL->ChangeMoneyToString(a1->iBuyCost, tString, &tTextColor[tTextCount]);
            if (a1->iBuyCost2 >= 1)
            {
                sprintf(tTextArray[tTextCount], "%s : %s %s[%s(%d)]", mMESSAGE->Return(1060), tString, mMESSAGE->Return(589), mMESSAGE->Return(1415), a1->iBuyCost2);
            }
            else
            {
                sprintf(tTextArray[tTextCount], "%s : %s %s", mMESSAGE->Return(1060), tString, mMESSAGE->Return(589));
            }
            mUTIL->ChangeMoneyToString(a1->iSellCost, tString, &tTextColor[++tTextCount]);
            sprintf(tTextArray[tTextCount++], "%s : %s %s", mMESSAGE->Return(1061), tString, mMESSAGE->Return(589));
        }
    }

        if (mMYINFO->mUserSort >= 100)
        {
            sprintf(tTextArray[tTextCount], "Item ID: %d", a1->iIndex);
            tTextColor[tTextCount++] = 2;
        }
    

    tStrLen = 0;
    for (i = 0; i < tTextCount; i++)
    {
        strLen = strlen(tTextArray[i]);
        if (strLen > tStrLen)
            tStrLen = strLen;
    }
    if ((a1->iType == 3 || a1->iType == 4 || a1->iType == 5 || a1->iType == 6) && (a1->iSort >= 7 && a1->iSort <= 21 || a1->iSort == 29) && tStrLen < 33)
        tStrLen = 33;
    
    #if defined(USE_ITEM_LINK_V2)
    if (strlen(my.invOwner))
    {
        if (a1->iSort != 2 && a1->iSort != 7 && a1->iSort != 11)
        {
            tTextCount += 2;
        }
    }
    #endif

    fixX = 13;
    curX = mX - fixX * ((tStrLen - 1) / 2 + 1);
    curY = mY - 15 * (tTextCount + 2) / 2;


    for (i = 0; i < tTextCount + 2; i++)
    {
        for (k = 0; k < (tStrLen - 1) / 2 + 1; ++k)
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2424], curX + fixX * k, curY + 15 * i);
    }
    sX = curX + fixX * ((tStrLen - 1) / 2 + 1) / 2;
    sY = curY + 16;

    #if defined(USE_ITEM_LINK_V2)
    if (strlen(my.invOwner))
    {
        sX = curX + fixX * ((tStrLen - 1) / 2 + 1) / 2;
        Img2::Display(a1->iDataNumber2D - 1, curX, curY + 6);
        v247 = mUTIL->ReturnStringLength(my.invOwner);
        mUTIL->DrawFont2D(my.invOwner, sX - v247 / 2, curY + 6, 12);
        if (a1->iSort == 2 || a1->iSort == 7 || a1->iSort == 11)
        {
            sY += 6;
        }
        else
        {
            sY += 38;
        }
    }
    #endif

    for (i = 0; i < tTextCount; i++)
    {
        v247 = mUTIL->ReturnStringLength(tTextArray[i]);
        mUTIL->DrawFont2D(tTextArray[i], sX - v247 / 2, sY, tTextColor[i]);
        if ((a1->iType == 3 || a1->iType == 4 || a1->iType == 5 || a1->iType == 6) && (a1->iSort >= 7 && a1->iSort <= 21 || a1->iSort == 29) && checkTextCount == i)
        {
            for (l = 0; l < 5; l++)
            {
                if (tSocketValue[l] > 0)
                {
                    tSocketImg = mUTIL->GetSocketImage(tSocketValue[l] / 1000, tSocketValue[l] % 1000);
                    if (tSocketImg > 0)
                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[tSocketImg], sX + 40 * l - 93, sY);
                }
                else if (tSocketNum <= l)
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2 * l + 3317], sX + 40 * l - 93, sY);
                }
                else
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2 * l + 3318], sX + 40 * l - 93, sY);
                }
            }
        }
        sY += 15;
    }
}
