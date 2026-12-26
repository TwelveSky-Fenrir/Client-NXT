#include "H01_Platform.h"

#include <Core/ZlibScope.h>

ZlibScope zLEVEL;

BOOL LEVEL::CheckValidElement( int tArrayIndex )
{
    if ( mDATA[tArrayIndex].lIndex < 1 || mDATA[tArrayIndex].lIndex > 145 )
        return 0;
    if ( mDATA[tArrayIndex].lIndex != tArrayIndex + 1 )
        return 0;
    if ( mDATA[tArrayIndex].lRangeInfo[0] < 0 || mDATA[tArrayIndex].lRangeInfo[0] > MAX_NUMBER_SIZE )
        return 0;
    if ( mDATA[tArrayIndex].lRangeInfo[1] < 1 || mDATA[tArrayIndex].lRangeInfo[1] > MAX_NUMBER_SIZE )
        return 0;
    if ( mDATA[tArrayIndex].lRangeInfo[0] >= mDATA[tArrayIndex].lRangeInfo[1] )
        return 0;
    if ( tArrayIndex < 144 && mDATA[tArrayIndex].lRangeInfo[1] != mDATA[tArrayIndex + 1].lRangeInfo[0] - 1 )
        return 0;
    if ( mDATA[tArrayIndex].lRangeInfo[2] < 0 || mDATA[tArrayIndex].lRangeInfo[2] > 100 )
        return 0;
    if ( mDATA[tArrayIndex].lAttackPower < 0 || mDATA[tArrayIndex].lAttackPower > 10000 )
        return 0;
    if ( mDATA[tArrayIndex].lDefensePower < 0 || mDATA[tArrayIndex].lDefensePower > 10000 )
        return 0;
    if ( mDATA[tArrayIndex].lAttackSuccess < 0 || mDATA[tArrayIndex].lAttackSuccess > 10000 )
        return 0;
    if ( mDATA[tArrayIndex].lAttackBlock < 0 || mDATA[tArrayIndex].lAttackBlock > 10000 )
        return 0;
    if ( mDATA[tArrayIndex].lElementAttack < 0 || mDATA[tArrayIndex].lElementAttack > 10000 )
        return 0;
    if ( mDATA[tArrayIndex].lLife < 0 || mDATA[tArrayIndex].lLife > 10000 )
        return 0;
    return mDATA[tArrayIndex].lMana >= 0 && mDATA[tArrayIndex].lMana <= 10000;
}

BOOL LEVEL::Init( void )
{
	BOOL result = FALSE;
	int tArrayIndex;
	LEVEL_INFO* l = NULL;
	INT mDataNum;

	if (!zLEVEL.Unpack005("G03_GDATA\\D01_GIMAGE2D\\005\\005_00001.IMG", &mDataNum, MAX_LIMIT_LEVEL_NUM, 0x217B, 14, &l))
		goto RET;

	CopyMemory( &mDATA[0], l, sizeof(mDATA) );

	for (tArrayIndex = 0; tArrayIndex < mDataNum; tArrayIndex++)
	{
		if (!CheckValidElement(tArrayIndex))
			goto RET;
	}

	result = TRUE;

RET:
	zLEVEL.Free();

	mRangeForHigh[0] = 962105896;
    mRangeForHigh[1] = 1000590131;
    mRangeForHigh[2] = 1040613736;
    mRangeForHigh[3] = 1082238285;
    mRangeForHigh[4] = 1125527816;
    mRangeForHigh[5] = 1170548928;
    mRangeForHigh[6] = 1217370885;
    mRangeForHigh[7] = 1266065720;
    mRangeForHigh[8] = 1316708348;
    mRangeForHigh[9] = 1369376681;
    mRangeForHigh[10] = 1424151748;
    mRangeForHigh[11] = 1481117817;

	return result;
}

void LEVEL::Free( void )
{
	zLEVEL.Free();
}

int LEVEL::ReturnLevel( int tGeneralExperience )
{
	int index01;

	if( tGeneralExperience < mDATA[0].lRangeInfo[0] )
	{
		return 1;
	}
	for( index01 = 0 ; index01 < ( MAX_LIMIT_LEVEL_NUM - 1 ) ; index01++ )
	{
		if( ( tGeneralExperience >= mDATA[index01].lRangeInfo[0] ) && ( tGeneralExperience <= mDATA[index01].lRangeInfo[1] ) )
		{
			return ( index01 + 1 );
		}
	}
	return MAX_LIMIT_LEVEL_NUM;
}

int LEVEL::ReturnLevelFactor1( int tLevel )
{
	if( ( tLevel < 1 ) || ( tLevel > MAX_LIMIT_LEVEL_NUM ) )
	{
		return 0;
	}
	return mDATA[( tLevel - 1 )].lRangeInfo[0];
}

int LEVEL::ReturnLevelFactor2( int tLevel )
{
	if( ( tLevel < 1 ) || ( tLevel > MAX_LIMIT_LEVEL_NUM ) )
	{
		return 0;
	}
	return mDATA[( tLevel - 1 )].lRangeInfo[1];
}

int LEVEL::ReturnLevelFactor3( int tLevel )
{
	if( ( tLevel < 1 ) || ( tLevel > MAX_LIMIT_LEVEL_NUM ) )
	{
		return 0;
	}
	return mDATA[( tLevel - 1 )].lRangeInfo[2];
}

int LEVEL::ReturnLevelFactorAttackPower( int tLevel )
{
	if( ( tLevel < 1 ) || ( tLevel > ( MAX_LIMIT_LEVEL_NUM + MAX_LIMIT_HIGH_LEVEL_NUM ) ) )
	{
		return 0;
	}
	if( tLevel > MAX_LIMIT_LEVEL_NUM )
		tLevel = MAX_LIMIT_LEVEL_NUM;
	return mDATA[( tLevel - 1 )].lAttackPower;
}

int LEVEL::ReturnLevelFactorDefensePower( int tLevel )
{
	if( ( tLevel < 1 ) || ( tLevel > ( MAX_LIMIT_LEVEL_NUM + MAX_LIMIT_HIGH_LEVEL_NUM ) ) )
	{
		return 0;
	}
	if( tLevel > MAX_LIMIT_LEVEL_NUM )
	{
		tLevel = MAX_LIMIT_LEVEL_NUM;
	}
	return mDATA[( tLevel - 1 )].lDefensePower;
}

int LEVEL::ReturnLevelFactorAttackSuccess( int tLevel )
{
	if( ( tLevel < 1 ) || ( tLevel > ( MAX_LIMIT_LEVEL_NUM + MAX_LIMIT_HIGH_LEVEL_NUM ) ) )
	{
		return 0;
	}
	if( tLevel > MAX_LIMIT_LEVEL_NUM )
	{
		tLevel = MAX_LIMIT_LEVEL_NUM;
	}
	return mDATA[( tLevel - 1 )].lAttackSuccess;
}

int LEVEL::ReturnLevelFactorAttackBlock( int tLevel )
{
	if( ( tLevel < 1 ) || ( tLevel > ( MAX_LIMIT_LEVEL_NUM + MAX_LIMIT_HIGH_LEVEL_NUM ) ) )
	{
		return 0;
	}
	if( tLevel > MAX_LIMIT_LEVEL_NUM )
	{
		tLevel = MAX_LIMIT_LEVEL_NUM;
	}
	return mDATA[( tLevel - 1 )].lAttackBlock;
}

int LEVEL::ReturnLevelFactorElementAttack( int tLevel )
{
	if( ( tLevel < 1 ) || ( tLevel > ( MAX_LIMIT_LEVEL_NUM + MAX_LIMIT_HIGH_LEVEL_NUM ) ) )
	{
		return 0;
	}
	if( tLevel > MAX_LIMIT_LEVEL_NUM )
	{
		tLevel = MAX_LIMIT_LEVEL_NUM;
	}
	return mDATA[( tLevel - 1 )].lElementAttack;
}

int LEVEL::ReturnLevelFactorLife( int tLevel )
{
	if( ( tLevel < 1 ) || ( tLevel > ( MAX_LIMIT_LEVEL_NUM + MAX_LIMIT_HIGH_LEVEL_NUM ) ) )
	{
		return 0;
	}
	if( tLevel > MAX_LIMIT_LEVEL_NUM )
	{
		tLevel = MAX_LIMIT_LEVEL_NUM;
	}
	return mDATA[( tLevel - 1 )].lLife;
}

int LEVEL::ReturnLevelFactorMana( int tLevel )
{
	if( ( tLevel < 1 ) || ( tLevel > ( MAX_LIMIT_LEVEL_NUM + MAX_LIMIT_HIGH_LEVEL_NUM ) ) )
	{
		return 0;
	}
	if( tLevel > MAX_LIMIT_LEVEL_NUM )
	{
		tLevel = MAX_LIMIT_LEVEL_NUM;
	}
	return mDATA[( tLevel - 1 )].lMana;
}

int LEVEL::ReturnHighExpValue( int tLevel )
{
	if( ( tLevel < 1 ) || ( tLevel > MAX_LIMIT_HIGH_LEVEL_NUM ) )
	{
		return 0;
	}
	return mRangeForHigh[( tLevel - 1 )];
}
