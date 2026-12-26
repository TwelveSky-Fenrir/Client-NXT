#include "H01_Platform.h"
#include "function.h"
#include "itemsort99.h"

#include <Core/ZlibScope.h>
ZlibScope zITEM;

//#define MAX_ITEM_TYPE_NUM_CHK	6
//#define MAX_ITEM_SORT_NUM_CHK	33
#define MAX_ITEM_TYPE_NUM_CHK	8
#define MAX_ITEM_SORT_NUM_CHK	99

BOOL ITEM::CheckValidElement( int tArrayIndex )
{
    int i;
    int j;
    int l;
    int k;

    if ( !mDATA[tArrayIndex].iIndex )
        return 1;
    if ( mDATA[tArrayIndex].iIndex < 1 || mDATA[tArrayIndex].iIndex > 99999 )
        return 0;
    if ( mDATA[tArrayIndex].iIndex != tArrayIndex + 1 )
        return 0;
    for ( i = 0; i < MAX_ITEM_NAME_LENGTH && mDATA[tArrayIndex].iName[i]; i++ )
        ;
    if ( i == MAX_ITEM_NAME_LENGTH )
        return 0;
    for ( j = 0; j < MAX_ITEM_DESCRIPTION_NUM; j++ )
    {
        for ( k = 0; k < MAX_ITEM_DESCRIPTION_LENGTH && mDATA[tArrayIndex].iDescription[j][k]; k++ )
            ;
        if ( k == MAX_ITEM_DESCRIPTION_LENGTH )
            return 0;
    }
    if ( mDATA[tArrayIndex].iType < 1 || mDATA[tArrayIndex].iType > MAX_ITEM_TYPE_NUM_CHK )
        return 0;
    if ( mDATA[tArrayIndex].iSort < 1 || mDATA[tArrayIndex].iSort > MAX_ITEM_SORT_NUM_CHK )
        return 0;
    if ( mDATA[tArrayIndex].iDataNumber2D < 1 || mDATA[tArrayIndex].iDataNumber2D > 10000 )
        return 0;
    if ( mDATA[tArrayIndex].iDataNumber3D < 0 || mDATA[tArrayIndex].iDataNumber3D > 10000 )
        return 0;
    if ( mDATA[tArrayIndex].iAddDataNumber3D < 0 || mDATA[tArrayIndex].iAddDataNumber3D > 10000 )
        return 0;
    if ( mDATA[tArrayIndex].iLevel < 1 || mDATA[tArrayIndex].iLevel > MAX_LIMIT_LEVEL_NUM )
        return 0;
    if ( mDATA[tArrayIndex].iMartialLevel < 0 || mDATA[tArrayIndex].iMartialLevel > MAX_LIMIT_HIGH_LEVEL_NUM )
        return 0;
    if ( mDATA[tArrayIndex].iEquipInfo[0] < 1 || mDATA[tArrayIndex].iEquipInfo[0] > 4 )
        return 0;
    if ( mDATA[tArrayIndex].iEquipInfo[1] < 1 || mDATA[tArrayIndex].iEquipInfo[1] > 14 )
        return 0;
    if ( mDATA[tArrayIndex].iBuyCost < 1 || mDATA[tArrayIndex].iBuyCost > MAX_NUMBER_SIZE )
        return 0;
    if ( mDATA[tArrayIndex].iSellCost < 0 || mDATA[tArrayIndex].iSellCost > MAX_NUMBER_SIZE )
        return 0;
    if ( mDATA[tArrayIndex].iBuyCost2 < 0 || mDATA[tArrayIndex].iBuyCost2 > MAX_NUMBER_SIZE )
        return 0;
    if ( mDATA[tArrayIndex].iLevelLimit < 1 || mDATA[tArrayIndex].iLevelLimit > MAX_LIMIT_LEVEL_NUM )
        return 0;
    if ( mDATA[tArrayIndex].iMartialLevelLimit < 0 || mDATA[tArrayIndex].iMartialLevelLimit > MAX_LIMIT_HIGH_LEVEL_NUM )
        return 0;
    if ( mDATA[tArrayIndex].iCheckMonsterDrop < 1 || mDATA[tArrayIndex].iCheckMonsterDrop > 2 )
        return 0;
    if ( mDATA[tArrayIndex].iCheckNPCSell < 1 || mDATA[tArrayIndex].iCheckNPCSell > 2 )
        return 0;
    if ( mDATA[tArrayIndex].iCheckNPCShop < 1 || mDATA[tArrayIndex].iCheckNPCShop > 2 )
        return 0;
    if ( mDATA[tArrayIndex].iCheckAvatarDrop < 1 || mDATA[tArrayIndex].iCheckAvatarDrop > 2 )
        return 0;
    if ( mDATA[tArrayIndex].iCheckAvatarTrade < 1 || mDATA[tArrayIndex].iCheckAvatarTrade > 2 )
        return 0;
    if ( mDATA[tArrayIndex].iCheckAvatarShop < 1 || mDATA[tArrayIndex].iCheckAvatarShop > 2 )
        return 0;
    if ( mDATA[tArrayIndex].iCheckImprove < 1 || mDATA[tArrayIndex].iCheckImprove > 2 )
        return 0;
    if ( mDATA[tArrayIndex].iCheckHighImprove < 1 || mDATA[tArrayIndex].iCheckHighImprove > 2 )
        return 0;
    if ( mDATA[tArrayIndex].iCheckHighItem < 1 || mDATA[tArrayIndex].iCheckHighItem > 2 )
        return 0;
    if ( mDATA[tArrayIndex].iCheckLowItem < 1 || mDATA[tArrayIndex].iCheckLowItem > 2 )
        return 0;
    if ( mDATA[tArrayIndex].iCheckExchange < 1 || mDATA[tArrayIndex].iCheckExchange > 2 )
        return 0;
    if ( mDATA[tArrayIndex].iCheckSetItem < 1 || mDATA[tArrayIndex].iCheckSetItem > 3 )
        return 0;
    if ( mDATA[tArrayIndex].iCheckDateItem < 0 || mDATA[tArrayIndex].iCheckDateItem > 365 )
        return 0;
    if ( mDATA[tArrayIndex].iStrength < 0 || mDATA[tArrayIndex].iStrength > 10000 )
        return 0;
    if ( mDATA[tArrayIndex].iDexterity < 0 || mDATA[tArrayIndex].iDexterity > 10000 )
        return 0;
    if ( mDATA[tArrayIndex].iVitality < 0 || mDATA[tArrayIndex].iVitality > 10000 )
        return 0;
    if ( mDATA[tArrayIndex].iIntelligent < 0 || mDATA[tArrayIndex].iIntelligent > 10000 )
        return 0;
    if ( mDATA[tArrayIndex].iLuck < 0 || mDATA[tArrayIndex].iLuck > 10000 )
        return 0;
    if ( mDATA[tArrayIndex].iAttackPower < 0 || mDATA[tArrayIndex].iAttackPower > 20000 )
        return 0;
    if ( mDATA[tArrayIndex].iDefensePower < 0 || mDATA[tArrayIndex].iDefensePower > 10000 )
        return 0;
    if ( mDATA[tArrayIndex].iAttackSucess < 0 || mDATA[tArrayIndex].iAttackSucess > 20000 )
        return 0;
    if ( mDATA[tArrayIndex].iAttackBlock < 0 || mDATA[tArrayIndex].iAttackBlock > 10000 )
        return 0;
    if ( mDATA[tArrayIndex].iElementAttackPower < 0 || mDATA[tArrayIndex].iElementAttackPower > 10000 )
        return 0;
    if ( mDATA[tArrayIndex].iElementDefensePower < 0 || mDATA[tArrayIndex].iElementDefensePower > 10000 )
        return 0;
    if ( mDATA[tArrayIndex].iCritical < 0 || mDATA[tArrayIndex].iCritical > 100 )
        return 0;
    if ( mDATA[tArrayIndex].iPotionType[0] < 0 || mDATA[tArrayIndex].iPotionType[0] > 16 )
        return 0;
    if ( mDATA[tArrayIndex].iPotionType[1] < 0 || mDATA[tArrayIndex].iPotionType[1] > 10000 )
        return 0;
    if ( mDATA[tArrayIndex].iPotionType[0] == 9 && (mDATA[tArrayIndex].iPotionType[1] < 1 || mDATA[tArrayIndex].iPotionType[1] > 3) )
        return 0;
    if ( mDATA[tArrayIndex].iGainSkillNumber < 0 || mDATA[tArrayIndex].iGainSkillNumber > 300 )
        return 0;
    if ( mDATA[tArrayIndex].iLastAttackBonusInfo[0] < 0 || mDATA[tArrayIndex].iLastAttackBonusInfo[0] > 100 )
        return 0;
    if ( mDATA[tArrayIndex].iLastAttackBonusInfo[1] < 0 || mDATA[tArrayIndex].iLastAttackBonusInfo[1] > 1000 )
        return 0;
    if ( mDATA[tArrayIndex].iCapeInfo[0] < 0 || mDATA[tArrayIndex].iCapeInfo[0] > 100 )
        return 0;
    if ( mDATA[tArrayIndex].iCapeInfo[1] < 0 || mDATA[tArrayIndex].iCapeInfo[1] > 100 )
        return 0;
    if ( mDATA[tArrayIndex].iCapeInfo[2] < 0 || mDATA[tArrayIndex].iCapeInfo[2] > 100 )
        return 0;
    for ( l = 0; l < MAX_ITEM_BONUS_SKILL_NUM; l++ )
    {
        if ( mDATA[tArrayIndex].iBonusSkillInfo[l][0] < 0 || mDATA[tArrayIndex].iBonusSkillInfo[l][0] > 300 )
            return 0;
        if ( mDATA[tArrayIndex].iBonusSkillInfo[l][1] < 0 || mDATA[tArrayIndex].iBonusSkillInfo[l][1] > 100 )
            return 0;
    }
    return 1;
}

BOOL ITEM::Init( void )
{
	BOOL result = FALSE;
	int tArrayIndex;

	char* img = ImgHelper(5, 2);

	if (!zITEM.Unpack005(img, &mDataNum, 99999, 0x1A80, 40, &mDATA))
		goto RET;

	for (tArrayIndex = 0; tArrayIndex < mDataNum; tArrayIndex++)
	{
		if (!CheckValidElement(tArrayIndex))
			goto RET;
	}

	result = TRUE;

RET:

	if (result)
	{
		ChangeItemSort(mDATA);
	}

	free(img);

	return result;

}

void ITEM::Free( void )
{
    mDataNum = 0;
	//GlobalFree( mDATA );
	zITEM.Free();
}

ITEM_INFO* ITEM::Search( int iIndex )
{
	if ( iIndex < 1 || iIndex > mDataNum )
        return NULL;
    if ( mDATA[iIndex - 1].iIndex )
        return &mDATA[iIndex - 1];
    return NULL;
}

BOOL ITEM::IsItemExist( char *iName )
{
    int i;

    for ( i = 0; i < mDataNum; ++i )
    {
        if ( !strcmp(mDATA[i].iName, iName) )
            return 1;
    }
    return 0;
}

int ITEM::ReturnNewStat( int iSort, int tValue )
{
	if (!tValue)
		return 0;

	int tISValue = ReturnNewValue(1, iSort, ReturnISValue(tValue));
	int tIUValue = ReturnNewValue(1, iSort, ReturnIUValue(tValue));
	int tIMValue = ReturnNewValue(1, iSort, ReturnIMValue(tValue));
	int tIZValue = ReturnNewValue(2, iSort, ReturnIZValue(tValue));
	return tISValue + tIUValue + tIMValue + tIZValue;
}

int ITEM::ReturnNewValue( int tSort, int iSort, int tValue )
{
	int result = 0;

	if (tSort == 1)
	{
		switch (iSort)
		{
		case 1:
			if (tValue < 41 || tValue > 60)
				return 0;
			result = 100 * (tValue - 40);
			break;
		case 2:
			if (tValue < 61 || tValue > 80)
				return 0;
			result = 125 * (tValue - 60);
			break;
		case 4:
			if (tValue < 1 || tValue > 20)
				return 0;
			result = 50 * tValue;
			break;
		case 6:
			if (tValue < 21 || tValue > 40)
				return 0;
			result = 20 * (tValue - 20);
			break;
		case 8:
			if (tValue < 81 || tValue > 100)
				return 0;
			result = 50 * (tValue - 80);
			break;
		default:
			result = 0;
			break;
		}
	}
	else if (tSort == 2)
	{
		switch (iSort)
		{
		case 1:
			if ((tValue < 1 || tValue > 5) && (tValue < 26 || tValue > 30))
			{
				if ((tValue < 6 || tValue > 10) && (tValue < 31 || tValue > 35))
				{
					if ((tValue < 11 || tValue > 15) && (tValue < 36 || tValue > 40))
					{
						if ((tValue < 16 || tValue > 20) && (tValue < 41 || tValue > 45))
						{
							if ((tValue < 21 || tValue > 25) && (tValue < 46 || tValue > 50))
								return 0;
							result = 2000;
						}
						else
						{
							result = 1600;
						}
					}
					else
					{
						result = 1200;
					}
				}
				else
				{
					result = 800;
				}
			}
			else
			{
				result = 400;
			}
			break;
		case 2:
			result = 0;
			break;
		case 4:
			if (tValue < 1 || tValue > 25)
				return 0;
			switch (tValue % 5)
			{
			case 1:
				result = 200;
				break;
			case 2:
				result = 400;
				break;
			case 3:
				result = 600;
				break;
			case 4:
				result = 800;
				break;
			default:
				if (tValue % 5)
					return 0;
				result = 1000;
				break;
			}
			break;
		case 6:
			result = 0;
			break;
		case 8:
			if (tValue < 26 || tValue > 50)
				return 0;
			switch (tValue % 5)
			{
			case 1:
				result = 200;
				break;
			case 2:
				result = 400;
				break;
			case 3:
				result = 600;
				break;
			case 4:
				result = 800;
				break;
			default:
				if (tValue % 5)
					return 0;
				result = 1000;
				break;
			}
			break;
		default:
			result = 0;
			break;
		}
	}
	return result;
}

int ITEM::IsHeroSet( int iCombinePage, int iIndex )
{
    if ( iCombinePage == 60 )
    {
        if ( iIndex >= 87192 && iIndex <= 87257 )
            return 1;
    }
    else if ( iCombinePage == 61 && iIndex >= 88125 && iIndex <= 88148 )
    {
        return 1;
    }
    return 0;
}
