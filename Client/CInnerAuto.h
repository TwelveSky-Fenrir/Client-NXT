#pragma once
typedef struct MONSTER_DISTANCE
{
	int mIndex;
	float fDistance;
	BOOL bSomeValid;
} MONSTER_DISTANCE;

#include <list>
#define MAX_NEAR_MONSTER	15
class CInnerAuto
{
public:
	BYTE bIsClick[12];
	int unk3;
	int unk4;
	BYTE mActive;
	int uY;
	int uX;
	USHORT mIsAutoState;
	MONSTER_DISTANCE mNearMonster[MAX_NEAR_MONSTER];
	USHORT mMaxNearMonster;
	int mTargetObjIndex;
	int mCurActionSort;
	DWORD dSearchTick;
	DWORD mCurActionSortTick;
	DWORD dActionTick;
	DWORD dSkillTick;
	DWORD dCurActionTick;
	DWORD dPotionTIck;
	float aActLocation[3];
	float aActTargetLocation[3];
	BOOL mWantToMove;
	BOOL bIsAction;
	BOOL mChangeZone;
	BOOL bTakeItem;
	USHORT mItemSetupTab;
	USHORT unk75;
	std::list<std::string> stdObtianItem;
	std::list<std::string> stdLoseItem;

	BOOL SearchWall( float tCoord[3] );
	BOOL SearchMonster( void );
	int GetTargetMonster( void );
	void SetTargetUnvalid0( void );
	void SwapMinDistenceMonster( int a2, float a3, int a4 );
	float GetDiatenceFromMonster( float tCoord[3] );
	void ClearMonster( void );
	BOOL GetIsTargetValid0( int a2 );
	BOOL GetNearMonster( void );
	void SetTargetUnvalid( int a2 );
	int GetItemIndex( void );
	void DrawSkillPosition( void );
	void DrawForBuff( int mX, int mY );
	void DrawForHunt( int mX, int mY );
	void DrawForItemList( int mX, int mY );
	BOOL LbuttonDownForBuff( int mX, int mY );
	BOOL LbuttonDownForHunt( int mX, int mY );
	BOOL LbuttonDownForItemList( int mX, int mY );
	BOOL LbuttonUpForBuff( int mX, int mY );
	BOOL LbuttonUpForHunt( int mX, int mY );
	BOOL LbuttonUpForItemList( int mX, int mY );
	BOOL IsAttackSkill( int tSort, int s );
	BOOL IsBuffSkill( int tSort, int s );
	BOOL GetWeponAttackKind( int tWeaponKind );
	BOOL GetWeponKind( int tWeaponKind );
	BOOL GetTribeKind( int tTribe );
	BOOL TakeItem( void );
	BOOL EatChunGongDan( void );
	BOOL EatChunWangDan( void );
	BOOL CheckPotion( void );
	BOOL SetAvatarTarget( void );
	BOOL MoveNoTarget( void );
	BOOL GetIsTargetValid( void );
	BOOL IsAbleKey( int a1, int a2 );
	BOOL Init( void );
	BOOL LoadObtainItemList( void );
	BOOL LoadLoseItemList( void );
	BOOL SaveObtainItemList( void );
	BOOL SaveLoseItemList( void );
	BOOL InitForMovezone( void );
	BOOL UseItem( void );
	BOOL CheckParty( void );
	BOOL CheckIsBegin( void );
	void Update( void );
	BOOL KeyBoard( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	void Draw( int mX, int mY );
	int IsOnSkillBox( int mX, int mY );
	BOOL IsItemListExist( char *iName );
	BOOL IsPriorityObtainItem( char *iName );
	BOOL IsPriorityLoseItem( char *iName );
	BOOL HotKeyAutoStart( void );
	BOOL HotKeyAutoStop( void );
	void HotKeyAutoPress( void );
	void SetBuffSkill( int sSlot, int sIndex, int sLevel );
	int GetIsBegin( void );
	void SetIsTakeItem( BOOL tTakeItem );
	void OnView( void );
};
