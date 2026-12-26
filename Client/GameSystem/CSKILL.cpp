#include "H01_Platform.h"

#include <Core/ZlibScope.h>
ZlibScope zSKILL;

#define self mSKILL

BOOL SKILL::CheckValidElement(int tArrayIndex)
{
	int i;
	int j;
	int l;
	int k;

	if (!mDATA[tArrayIndex].sIndex)
		return 1;
	if (mDATA[tArrayIndex].sIndex < 1 || mDATA[tArrayIndex].sIndex > 300)
		return 0;
	if (mDATA[tArrayIndex].sIndex != tArrayIndex + 1)
		return 0;
	for (i = 0; i < 25 && mDATA[tArrayIndex].sName[i]; ++i)
		;
	if (i == 25)
		return 0;
	for (j = 0; j < 10; ++j)
	{
		for (k = 0; k < 51 && mDATA[tArrayIndex].sDescription[j][k]; ++k)
			;
		if (k == 51)
			return 0;
	}
	if (mDATA[tArrayIndex].sType < 1 || mDATA[tArrayIndex].sType > 4)
		return 0;
	if (mDATA[tArrayIndex].sAttackType < 1 || mDATA[tArrayIndex].sAttackType > 5)
		return 0;
	if (mDATA[tArrayIndex].sDataNumber2D < 1 || mDATA[tArrayIndex].sDataNumber2D > 10000)
		return 0;
	if (mDATA[tArrayIndex].sTribeInfo[0] < 1 || mDATA[tArrayIndex].sTribeInfo[0] > 4)
		return 0;
	if (mDATA[tArrayIndex].sTribeInfo[1] < 1 || mDATA[tArrayIndex].sTribeInfo[1] > 10)
		return 0;
	if (mDATA[tArrayIndex].sLearnSkillPoint < 1 || mDATA[tArrayIndex].sLearnSkillPoint > 1000)
		return 0;
	if (mDATA[tArrayIndex].sMaxUpgradePoint < 1 || mDATA[tArrayIndex].sMaxUpgradePoint > 1000)
		return 0;
	if (mDATA[tArrayIndex].sTotalHitNumber < 0 || mDATA[tArrayIndex].sTotalHitNumber > 10)
		return 0;
	if (mDATA[tArrayIndex].sValidRadius < 0 || mDATA[tArrayIndex].sValidRadius > 1000)
		return 0;
	for (l = 0; l < 2; ++l)
	{
		if (mDATA[tArrayIndex].sGradeInfo[l].sManaUse < 0 || mDATA[tArrayIndex].sGradeInfo[l].sManaUse > 10000)
			return 0;
		if (mDATA[tArrayIndex].sGradeInfo[l].sRecoverInfo[0] < 0 || mDATA[tArrayIndex].sGradeInfo[l].sRecoverInfo[0] > 10000)
			return 0;
		if (mDATA[tArrayIndex].sGradeInfo[l].sRecoverInfo[1] < 0 || mDATA[tArrayIndex].sGradeInfo[l].sRecoverInfo[1] > 10000)
			return 0;
		if (mDATA[tArrayIndex].sGradeInfo[l].sStunAttack < 0 || mDATA[tArrayIndex].sGradeInfo[l].sStunAttack > 100)
			return 0;
		if (mDATA[tArrayIndex].sGradeInfo[l].sStunDefense < 0 || mDATA[tArrayIndex].sGradeInfo[l].sStunDefense > 100)
			return 0;
		if (mDATA[tArrayIndex].sGradeInfo[l].sFastRunSpeed < 0 || mDATA[tArrayIndex].sGradeInfo[l].sFastRunSpeed > 1000)
			return 0;
		if (mDATA[tArrayIndex].sGradeInfo[l].sAttackInfo[0] < 0 || mDATA[tArrayIndex].sGradeInfo[l].sAttackInfo[0] > 1000)
			return 0;
		if (mDATA[tArrayIndex].sGradeInfo[l].sAttackInfo[1] < 0 || mDATA[tArrayIndex].sGradeInfo[l].sAttackInfo[1] > 1000)
			return 0;
		if (mDATA[tArrayIndex].sGradeInfo[l].sAttackInfo[2] < 0 || mDATA[tArrayIndex].sGradeInfo[l].sAttackInfo[2] > 1000)
			return 0;
		if (mDATA[tArrayIndex].sGradeInfo[l].sRunTime < 0 || mDATA[tArrayIndex].sGradeInfo[l].sRunTime > 10000)
			return 0;
		if (mDATA[tArrayIndex].sGradeInfo[l].sChargingDamageUp < 0 || mDATA[tArrayIndex].sGradeInfo[l].sChargingDamageUp > 1000)
			return 0;
		if (mDATA[tArrayIndex].sGradeInfo[l].sAttackPowerUp < 0 || mDATA[tArrayIndex].sGradeInfo[l].sAttackPowerUp > 1000)
			return 0;
		if (mDATA[tArrayIndex].sGradeInfo[l].sDefensePowerUp < 0 || mDATA[tArrayIndex].sGradeInfo[l].sDefensePowerUp > 1000)
			return 0;
		if (mDATA[tArrayIndex].sGradeInfo[l].sAttackSuccessUp < 0 || mDATA[tArrayIndex].sGradeInfo[l].sAttackSuccessUp > 1000)
			return 0;
		if (mDATA[tArrayIndex].sGradeInfo[l].sAttackBlockUp < 0 || mDATA[tArrayIndex].sGradeInfo[l].sAttackBlockUp > 1000)
			return 0;
		if (mDATA[tArrayIndex].sGradeInfo[l].sElementAttackUp < 0 || mDATA[tArrayIndex].sGradeInfo[l].sElementAttackUp > 1000)
			return 0;
		if (mDATA[tArrayIndex].sGradeInfo[l].sElementDefenseUp < 0 || mDATA[tArrayIndex].sGradeInfo[l].sElementDefenseUp > 1000)
			return 0;
		if (mDATA[tArrayIndex].sGradeInfo[l].sAttackSpeedUp < 0 || mDATA[tArrayIndex].sGradeInfo[l].sAttackSpeedUp > 1000)
			return 0;
		if (mDATA[tArrayIndex].sGradeInfo[l].sRunSpeedUp < 0 || mDATA[tArrayIndex].sGradeInfo[l].sRunSpeedUp > 1000)
			return 0;
		if (mDATA[tArrayIndex].sGradeInfo[l].sShieldLifeUp < 0 || mDATA[tArrayIndex].sGradeInfo[l].sShieldLifeUp > 1000)
			return 0;
		if (mDATA[tArrayIndex].sGradeInfo[l].sLuckUp < 0 || mDATA[tArrayIndex].sGradeInfo[l].sLuckUp > 1000)
			return 0;
		if (mDATA[tArrayIndex].sGradeInfo[l].sCriticalUp < 0 || mDATA[tArrayIndex].sGradeInfo[l].sCriticalUp > 1000)
			return 0;
		if (mDATA[tArrayIndex].sGradeInfo[l].sReturnSuccessUp < 0 || mDATA[tArrayIndex].sGradeInfo[l].sReturnSuccessUp > 10000)
			return 0;
		if (mDATA[tArrayIndex].sGradeInfo[l].sStunDefenseUp < 0 || mDATA[tArrayIndex].sGradeInfo[l].sStunDefenseUp > 1000)
			return 0;
		if (mDATA[tArrayIndex].sGradeInfo[l].sDestroySuccessUp < 0 || mDATA[tArrayIndex].sGradeInfo[l].sDestroySuccessUp > 10000)
			return 0;
	}
	return 1;
}

BOOL SKILL::Init()
{
	BOOL result = FALSE;
	int tArrayIndex;

	char* img = ImgHelper(5, 3);

	if (!zSKILL.Unpack005(img, &mDataNum, 300, 0x10B6, 84, &mDATA))
		goto RET;

	for (tArrayIndex = 0; tArrayIndex < mDataNum; tArrayIndex++)
	{
		if (!SKILL::CheckValidElement(tArrayIndex))
			goto RET;
	}

	result = TRUE;

RET:

	free(img);

	return result;
}

void SKILL::Free()
{
    mDataNum = 0;
	//GlobalFree(mDATA);
	zSKILL.Free();
}

SKILL_INFO* SKILL::Search( int sIndex )
{
	if (sIndex < 1 || sIndex > mDataNum )
		return 0;
	if ( mDATA[sIndex - 1].sIndex )
		return &mDATA[sIndex - 1];
	return 0;
}

float SKILL::ReturnSkillValue( int sIndex, int sPoint, int sFactor )
{
	SKILL_INFO *tSKILL_INFO;
	int tMinValue;
	int tMaxValue;
	float tValue;

	tSKILL_INFO = Search( sIndex );
	if( tSKILL_INFO == NULL )
	{
		return 0.0f;
	}
	if( sPoint < 1 )
	{
		return 0.0f;
	}
	switch( sFactor )
	{
	case  1 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sManaUse;
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sManaUse;
		break;
	case  2 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sRecoverInfo[0];
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sRecoverInfo[0];
		break;
	case  3 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sRecoverInfo[1];
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sRecoverInfo[1];
		break;
	case  4 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sStunAttack;
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sStunAttack;
		break;
	case  5 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sStunDefense;
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sStunDefense;
		break;
	case  6 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sFastRunSpeed;
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sFastRunSpeed;
		break;
	case  7 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sAttackInfo[0];
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sAttackInfo[0];
		if ((sIndex == 112 || sIndex == 113 || sIndex == 114 || sIndex == 115 || sIndex == 116 || sIndex == 117 || sIndex == 118 || sIndex == 119 || sIndex == 120) && mMAIN[0].mWorldIndex != 3 )
		{
			tMinValue = int( (float)tMinValue * 0.70f );
			tMaxValue = int( (float)tMaxValue * 0.70f );
		}
		break;
	case  8 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sAttackInfo[1];
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sAttackInfo[1];
		break;
	case  9 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sAttackInfo[2];
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sAttackInfo[2];
		break;
	case 10 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sRunTime;
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sRunTime;
		break;
	case 11 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sChargingDamageUp;
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sChargingDamageUp;
		break;
	case 12 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sAttackPowerUp;
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sAttackPowerUp;
		break;
	case 13 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sDefensePowerUp;
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sDefensePowerUp;
		break;
	case 14 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sAttackSuccessUp;
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sAttackSuccessUp;
		break;
	case 15 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sAttackBlockUp;
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sAttackBlockUp;
		break;
	case 16 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sElementAttackUp;
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sElementAttackUp;
		break;
	case 17 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sElementDefenseUp;
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sElementDefenseUp;
		break;
	case 18 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sAttackSpeedUp;
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sAttackSpeedUp;
		break;
	case 19 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sRunSpeedUp;
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sRunSpeedUp;
		break;
	case 20 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sShieldLifeUp;
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sShieldLifeUp;
		break;
	case 21 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sLuckUp;
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sLuckUp;
		break;
	case 22 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sCriticalUp;
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sCriticalUp;
		break;
	case 23 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sReturnSuccessUp;
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sReturnSuccessUp;
		break;
	case 24 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sStunDefenseUp;
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sStunDefenseUp;
		break;
	case 25 :
		tMinValue = tSKILL_INFO->sGradeInfo[0].sDestroySuccessUp;
		tMaxValue = tSKILL_INFO->sGradeInfo[1].sDestroySuccessUp;
		break;
	default :
		return 0.0f;
	}
	tValue = (float) tMinValue + (float) ( ( tMaxValue - tMinValue ) * sPoint ) / (float) tSKILL_INFO->sMaxUpgradePoint;
	if( tValue <= 0.0f )
	{
		return 0.0f;
	}
	if( tValue < 1.0f )
	{
		return 1.0f;
	}
	return tValue;
}
