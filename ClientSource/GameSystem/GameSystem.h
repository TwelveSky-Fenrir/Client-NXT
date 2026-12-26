#pragma once
class LEVEL
{
public:
	LEVEL_INFO mDATA[145];
	int mRangeForHigh[12];

	BOOL CheckValidElement( int tArrayIndex );
	BOOL Init( void );
	void Free( void );
	int ReturnLevel( int tGeneralExperience );
	int ReturnLevelFactor1( int tLevel );
	int ReturnLevelFactor2( int tLevel );
	int ReturnLevelFactor3( int tLevel );
	int ReturnLevelFactorAttackPower( int tLevel );
	int ReturnLevelFactorDefensePower( int tLevel );
	int ReturnLevelFactorAttackSuccess( int tLevel );
	int ReturnLevelFactorAttackBlock( int tLevel );
	int ReturnLevelFactorElementAttack( int tLevel );
	int ReturnLevelFactorLife( int tLevel );
	int ReturnLevelFactorMana( int tLevel );
	int ReturnHighExpValue( int tLevel );
};
extern LEVEL* mLEVEL;

class ITEM
{
public:
	int mDataNum;
	ITEM_INFO* mDATA;

	BOOL CheckValidElement( int tArrayIndex );
	BOOL Init( void );
	void Free( void );
	ITEM_INFO* Search( int iIndex );
	BOOL IsItemExist( char *iName );
	int ReturnNewStat( int iSort, int tValue );
	int ReturnNewValue( int tSort, int iSort, int tValue );
	int IsHeroSet( int iCombinePage, int iIndex );
};
extern ITEM* mITEM;

class SKILL
{
public:
	int mDataNum;
	SKILL_INFO* mDATA;

	BOOL CheckValidElement( int tArrayIndex );
	BOOL Init();
	void Free();
	SKILL_INFO* Search( int sIndex );
	float ReturnSkillValue( int sIndex, int sPoint, int sFactor );
};
extern SKILL* mSKILL;


class MONSTER
{
public:
	int mDataNum;
	MONSTER_INFO* mDATA;
	int a;

	BOOL CheckValidElement(int tArrayIndex);
	BOOL Init( void );
	void Free( void );
	MONSTER_INFO* Search( int mIndex );
};
extern MONSTER* mMONSTER;

class NPC
{
public:
	int mDataNum;
	NPC_INFO* mDATA;
	int a;

	BOOL CheckValidElement( int tArrayIndex );
	BOOL Init( void );
	void Free( void );
	NPC_INFO* Search( int nIndex );
};
extern NPC* mNPC;

class QUEST
{
public:
	int mDataNum;
	QUEST_INFO* mDATA;

	BOOL CheckValidElement( int tArrayIndex );
	BOOL Init( void );
	void Free( void );
	QUEST_INFO* Search( int qTribe, int qStep );
	int ReturnMaxStep( int qTribe );
};
extern QUEST* mQUEST;


class HELP
{
public:
	int mDataNum;
	HELP_INFO* mDATA;
	int a;

	BOOL CheckValidElement( int tArrayIndex );
	BOOL Init( void );
	void Free( void );
	HELP_INFO* Search( int hIndex );
	HELP_INFO* Search2( int hTribe, char *hKeyword );
	int ReturnHelpConditionEffectForEnterZone(int a2, int a3, int a4);
	int ReturnHelpConditionEffectForLevelUp(int a2, int a3);
	int ReturnMaxHelpNum(int a2);
	int ReturnPresentHelpNum(int a2, int a3);
	int ReturnFirstHelpIndex(int a2);
	int ReturnPreviousHelpIndex(int a2, int a3);
	int ReturnNextHelpIndex(int a2, int a3);
};
extern HELP* mHELP;


class PET
{
public:
	int mMaxRangeValue[8];

	PET( void );
	BOOL Init( void );
	void Free( void );

	float ReturnGrowStep( int pIndex, int pGrowUpValue );
	float ReturnGrowPercent( int pIndex, int pGrowUpValue );
	float ReturnAttackPower( int pIndex, int pGrowUpValue, int pActivityValue );
	float ReturnDefensePower( int pIndex, int pGrowUpValue, int pActivityValue );
	float ReturnAmuletLifeValue( int pIndex );
	float ReturnAmuletManaValue( int pIndex );
	float ReturnAmuletAttackValue( int pIndex );
	float ReturnAmuletDefenseValue( int pIndex );
	float ReturnAmuletLifeValue2( int pIndex );
	float ReturnAmuletManaValue2( int pIndex );
	float ReturnAmuletGrowthValue( int pType, int pSort, int pIndex, int pValue );
	int ReturnAmuletISValue( int pIndex, int pValue, int pType );
	int ReturnAmuletIUValue( int pIndex, int pValue, int pType );
	float ReturnAmuletIMValue( int pIndex, int pValue, int pType );
	float ReturnLifeValue( int pIndex, int pGrowUpValue );
	float ReturnManaValue( int pIndex, int pGrowUpValue );
	int ReturnAttackPower2( int pIndex, int pGrowUpValue, int pActivityValue );
	BOOL CheckPetGrow( int pIndex, int pGrowUpValue );
	BOOL CheckPetGrowItem( int pIndex, int pExp, float pGrowthRate, int* tPetGrowIndex );
};
extern PET *mPET;

class GSOCKET
{
public:
	int mDataNum;
	SOCKET_INFO* mDATA;
	int a;

	BOOL CheckValidElement( int tArrayIndex );
	BOOL Init( void );
	void Free( void );
	SOCKET_INFO* Search( int tType, int tValue );
};
extern GSOCKET* mGSOCKET;
