#pragma once
class UI
{
public:
	int uX;
	int uY;

	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void OffAllSubUI( int tCheckAllSubUI );
	BOOL CheckActiveUIForItem( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( void );
	BOOL DrawForRollover( int mX, int mY );
};
extern UI* mUI;

class AUTOCHECKUI
{
public:
    IMAGE_FOR_GXD mDATA;
    BOOL mActive;
    float mLastUsedTime;
	
	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( DWORD nWriteSize, LPCVOID lpBuffer );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
};
extern AUTOCHECKUI* mAUTOCHECKUI;

class BOARDUI
{
public:
	int uX;
	int uY;
	BOOL bIsClick[13];
	char mString01[13][101];
	char mString02[101];
	float mUpdateForBoard[13];

	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( int tBoardType, int tBoardIndex, char *tString01, char *tString02 );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
};
extern BOARDUI* mBOARDUI;

class CHOICEUI
{
public:
	int uX;
	int uY;
	KEncrypt<BOOL> mActive;
	BOOL m01Active;
	int cType;
	int cPage;
	int cIndex;
	int cInv[6];
	int cInvSock[3];
	int cInvExpire;
	int cActive;
	int cX;
	int cY;
	int cTextCount;
	char cTextInput[12];
	int mCheck1;
	int mCheck2;
	float mCheckTime;
	int mPShopItemValue;
	int a25;
	int chInventoryRune[10];
	int cPageRune;
	int cIndexRune;
	int chInvenRune[10];
	int tTempPageRune, tTempIndexRune, tTempXRune, tTempYRune;

	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( int cType, int tPage, int tIndex, int iIndex, int iX, int iY, int tQuantity, int iValue, int iSerial, int tActive, int tOtherX, int tOtherY );
	void Off( void );
	void OffForDeath( void );
	void InitForPick( void );
	void InitForDown( void );
	void NetworkOK( void );
	void NetworkNO( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
};
extern CHOICEUI* mCHOICEUI;

class MBOXUI
{
public:
	int uX;
	int uY;
	BOOL mActive;
	int bIsClick[1];
	int mIndex;
	char mString01[101];
	char mString02[101];

	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( int tIndex, char *tString01, char *tString02 );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
};
extern MBOXUI* mMBOXUI;

class CBOXUI
{
public:
	int uX;
	int uY;
	BOOL mActive;
	int selectedSlot;
	BOOL bIsClick[2];
	float mLastUpdate;
	int mIndex;
	char mString01[101];
	char mString02[101];

	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( int tIndex, char *tString01, char *tString02 );
	void Set( int tIndex, int tMessageID, char *tString02 );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
};
extern CBOXUI* mCBOXUI;

class TRIBENOTICEUI
{
public:
    int uX;
    int uY;
    BOOL mActive;
    BOOL bIsClick[1];

	BOOL Init( void );
    void Free( void );
	void InitForEnterZone( void );
    void Set( void );
    void Off( void );
    BOOL LBUTTONDOWN( int mX, int mY );
    BOOL LBUTTONUP( int mX, int mY );
    BOOL RBUTTONDOWN( int mX, int mY );
    BOOL RBUTTONUP( int mX, int mY );
    BOOL KEYBOARD( void );
    void Draw( int mX, int mY );
    BOOL DrawForRollover( int mX, int mY );
    void ProcessForTribeNotice( void );
};
extern TRIBENOTICEUI* mTRIBENOTICEUI;

class AUTOUI
{
public:
    int uX;
    int uY;
    BOOL mActive;
    BOOL bIsClick[5];

	BOOL Init( void );
    void Free( void );
	void InitForEnterZone( void );
    void Set( void );
    void Off( void );
    BOOL LBUTTONDOWN( int mX, int mY );
    BOOL LBUTTONUP( int mX, int mY );
    BOOL RBUTTONDOWN( int mX, int mY );
    BOOL RBUTTONUP( int mX, int mY );
    BOOL KEYBOARD( void );
    void Draw( int mX, int mY );
    BOOL DrawForRollover( int mX, int mY );
    void ProcessForAuto( void );
};
extern AUTOUI* mAUTOUI;

class ANIMALUI
{
public:
	int uX;
	int uY;
	BOOL mActive;
	BOOL bIsClick[25];
	BOOL bStatActive;

	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( void );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
    BOOL RBUTTONDOWN( int mX, int mY );
    BOOL RBUTTONUP( int mX, int mY );
    BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
	void Up( int a1 );
	void Down( int a1 );
	void Delete( int a1 );
};
extern ANIMALUI* mANIMALUI;

class BONUSUI
{
public:
	int uX;
	int uY;
	BOOL mActive;
	BOOL bIsClick[2];

	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( void );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
};
extern BONUSUI* mBONUSUI;

class TRIBESKILLUI
{
public:
	int uX;
	int uY;
	BOOL mActive;
	BOOL bIsClick[3];
	int mTribeSkillSort;

	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( void );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
};
extern TRIBESKILLUI* mTRIBESKILLUI;

class COSTUMEUI
{
public:
	int uX;
	int uY;
	BOOL mActive;
	BOOL bIsClick[4];

	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( void );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
	void Up( int a1 );
	void Down( int a1 );
};
extern COSTUMEUI* mCOSTUMEUI;

class STELLARUI
{
public:
	int uX;
	int uY;
	BOOL mActive;
	BOOL bIsClick[4];

	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( void );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
	void Up( int a1 );
	void Down( int a1 );
};
extern STELLARUI* mSTELLARUI;

class DREWARD_UI
{
public:
	int uX;
	int uY;
	BOOL mActive;
	BOOL bIsClick[4];
	int mRewardItem[7];
	int mRewardDay;

	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( void );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
};
extern DREWARD_UI* mDREWARD_UI;

class HOISUNDO_UI
{
public:
	int uX;
	int uY;
	int mEnterNum[4][3];
	BOOL mActive;
	BOOL bIsClick[3];

	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( void );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
};
extern HOISUNDO_UI* mHOISUNDO_UI;

class GUILD_RANKING_UI
{
public:
	int uX;
	int uY;
	char mGuildName[7][MAX_GUILD_NAME_LENGTH];
	BOOL mActive;
	BOOL bIsClick;

	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( void );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
	BOOL IsChallengeGuildName( int tChallengeIndex, char tGuildName[MAX_GUILD_NAME_LENGTH] );
	void SetChallengeGuildName( int tChallengeIndex, char tGuildName[MAX_GUILD_NAME_LENGTH] );
};
extern GUILD_RANKING_UI* mGUILD_RANKING_UI;

class RANK_BUFF_UI
{
public:
	int uX;
	int uY;
	int mRankBuffType;
	BOOL mActive;
	BOOL bIsClick[9];

	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( void );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
};
extern RANK_BUFF_UI* mRANK_BUFF_UI;

class TRIBENOTIFYUI
{
public:
    int uX;
    int uY;
    BOOL mActive;
    BOOL bIsClick[2];

	BOOL Init( void );
    void Free( void );
	void InitForEnterZone( void );
    void Set( void );
    void Off( void );
    BOOL LBUTTONDOWN( int mX, int mY );
    BOOL LBUTTONUP( int mX, int mY );
    BOOL RBUTTONDOWN( int mX, int mY );
    BOOL RBUTTONUP( int mX, int mY );
    BOOL KEYBOARD( void );
    void Draw( int mX, int mY );
    BOOL DrawForRollover( int mX, int mY );
    void ProcessForTribeNotify( void );
};
extern TRIBENOTIFYUI* mTRIBENOTIFYUI;

class WORLDCHATUI
{
public:
	int uX;
	int uY;
	BOOL mActive;
	BOOL bIsClick[2];

	BOOL Init(void);
	void Free(void);
	void InitForEnterZone(void);
	void Set(void);
	void Off(void);
	BOOL LBUTTONDOWN(int mX, int mY);
	BOOL LBUTTONUP(int mX, int mY);
	BOOL RBUTTONDOWN(int mX, int mY);
	BOOL RBUTTONUP(int mX, int mY);
	BOOL KEYBOARD(void);
	void Draw(int mX, int mY);
	BOOL DrawForRollover(int mX, int mY);
	void ProcessForWorldChat(void);
};
extern WORLDCHATUI* mWORLDCHATUI;

class TRADEUI
{
public:
	int uX;
	int uY;
	char mTradeName[13];
	int mTradeLevel;
	BOOL mActive;
	BOOL bIsClick[2];
	int mTradeMoney;
	int mTradeItem[8][4];
	int mTradeItemSocket[8][3];
	int mTradeItemExpireDate[8];
	int mTradeMenuState[2];
	int mTradeBigMoney;
	
	BOOL Init( void );
    void Free( void );
	void InitForEnterZone( void );
	void Set( int tMoney, int tTrade[MAX_TRADE_SLOT_NUM][MAX_TRADE_VALUE_NUM], int tTradeSocket[MAX_TRADE_SLOT_NUM][MAX_TRADE_GEM_NUM], int tBigMoney );
	void Off( int tCloseSort );
    BOOL LBUTTONDOWN( int mX, int mY );
    BOOL LBUTTONUP( int mX, int mY );
    BOOL RBUTTONDOWN( int mX, int mY );
    BOOL RBUTTONUP( int mX, int mY );
    BOOL KEYBOARD( void );
    void Draw( int mX, int mY );
    BOOL DrawForRollover( int mX, int mY );
	int GetTradeIndex0( int mX, int mY, int tTradeIndex );
};
extern TRADEUI* mTRADEUI;
#include "KAntiCheat.h"

enum emSellModel
{
	emNormal = 0,
	emOnLine = 1,
	emOffLine = 2,
};
enum emStallType
{
	emst_Normal = 0,
	emst_Open = 1,
	emst_Main = 2,
	emst_Buy = 3,
};

class PSHOPUI
{
public:

	int uX;
	int uY;
	KEncrypt<BOOL> mActive;
	KEncrypt<BOOL> bIsClick[7];
	KEncrypt<int> mStallType;
	char mAvatarName[13];
	PSHOP_INFO mPSHOP;
	KEncrypt<int> mCurPage;
	KEncrypt<int> mCurIndex;
	int mInputPriceCount;
	char mInputPriceStr[12];
	KEncrypt<int> mMoney;
	KEncrypt<int> mBigMoney;
	emSellModel mMainModel;
	int pMode;
	int d;
	
	BOOL Init( void );
    void Free( void );
	void InitForEnterZone( void );
	void Set( int tSort, char tAvatarName[MAX_AVATAR_NAME_LENGTH], int tUniqueNumber );
	void Off( void );
    BOOL LBUTTONDOWN( int mX, int mY );
    BOOL LBUTTONUP( int mX, int mY );
    BOOL RBUTTONDOWN( int mX, int mY );
    BOOL RBUTTONUP( int mX, int mY );
    BOOL KEYBOARD( void );
    void Draw( int mX, int mY );
    BOOL DrawForRollover( int mX, int mY );
	BOOL CheckPossiblePShopRegion( int tTribe, int tZoneNumber, float tCoord[3] );
	BOOL CheckPossibleDeputyPShopRegion( int tTribe, int tZoneNumber, float tCoord[3] );
	void InitForInputPrice( int tInputIndex );
	int GetPShopIndex1( int mX, int mY, int pSellIndex );
	int GetPShopIndex2( int mX, int mY, int pSellIndex );
	int PutPShop1( int mX, int mY, int iIndex, int tQuantity, int pSellIndex );
	void DeputyPShopSubReset( void );
};
extern PSHOPUI* mPSHOPUI;

class AVATARUI
{
public:
	int uX;
	int uY;
	BOOL mActive;
	BOOL bIsClick[9];
	int mDuelAskSort;
	char mAvatarname[13];
	int mLevel1;
	int mLevel2;
	int mTribe;

	BOOL Init( void );
    void Free( void );
	void InitForEnterZone( void );
	void Set( char tAvatarName[MAX_AVATAR_NAME_LENGTH], int tLevel1, int tLevel2, int tTribe );
	void Off( void );
    BOOL LBUTTONDOWN( int mX, int mY );
    BOOL LBUTTONUP( int mX, int mY );
    BOOL RBUTTONDOWN( int mX, int mY );
    BOOL RBUTTONUP( int mX, int mY );
    BOOL KEYBOARD( void );
    void Draw( int mX, int mY );
    BOOL DrawForRollover( int mX, int mY );
	BOOL CheckProcessAvatarExist( void );
	BOOL CheckProcessAvatarParty( void );
	BOOL CheckProcessAvatarGuild( void );
};
extern AVATARUI* mAVATARUI;

class STATUSUI
{
public:
	int uX;
	int uY;
	BOOL mActive;
	BOOL bIsClick[9];

	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( void );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
};
extern STATUSUI* mSTATUSUI;


struct UOFFSET
{
	int uX;
	int uY;
	int mX;
	int mY;
};
class INVENUI
{
public:
	int uX;
	int uY;
	UOFFSET uEquipOffset[13];
	//int mInvCfg[121];
	int equipPart[13];
	int mTeleportScroll[4][15];
	int mDungeonScroll[4][14];
	BOOL mActive;
	BOOL bIsClick[50];
	KEncrypt<int> uType;
	KEncrypt<int> uSubType;
	int uIndex;
	KEncrypt<int> mSelectSkillType;
	KEncrypt<int> mSelectSkillSlot;
	KEncrypt<int> mSelectStatusType;
	KEncrypt<int> mChangeGenderType;
	KEncrypt<int> mChangeHeadType;
	KEncrypt<int> mChangeFaceType;
	KEncrypt<int> mSellToNPCInvPage;
	KEncrypt<int> mSellToNPCInvIndex;
	KEncrypt<int> mIsOpenPetBag;
	KEncrypt<int> mIsOpenRune;
	KEncrypt<int> mPetBagPage;
	KEncrypt<int> mFTransferTribe;
	int unkK;

	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( void );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL AskUseItem( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
	BOOL CheckPossibleEquipItem( ITEM_INFO* a2, int tEquipIndex );
	int GetEquipIndex1( int mX, int mY, int tEquipIndex );
	int GetEquipIndex2( int mX, int mY, int tEquipIndex );
	int GetTradeIndex1( int mX, int mY, int tTradeIndex );
	int GetTradeIndex2( int mX, int mY, int tTradeIndex );
	int PutTrade1( int mX, int mY, int iIndex, int iQuantity, int tTradeIndex );
	BOOL PutTradeMoney( int mX, int mY, int tMoney );
	BOOL PutChangeMoneyToBigMoney( int mX, int mY, int tMoney );
	BOOL PutChangeBigMoneyToMoney( int mX, int mY, int tBigMoney );
	BOOL PutBigTradeMoney( int mX, int mY, int tBigMoney );
	void GetInventory1( int mX, int mY, int iIndex, int iCount, int* tPage, int* tIndex, int* tX, int* tY, int tInvalidIndex );
	void GetInventory2( int mX, int mY, int iIndex, int iCount, int* tPage, int* tIndex, int* tX, int* tY, int tInvalidIndex );
	void PutInventory1( int mX, int mY, int iIndex, int iCount, int* tPage, int* tIndex, int* tX, int* tY, int tInvalidIndex );
	void PutInventory2( int iIndex, int *tPage, int *tIndex, int *tX, int *tY );
	BOOL PutInventoryMoney( int mX, int mY, int tMoney );
	BOOL PutBigInventoryMoney( int mX, int mY, int tBigMoney );
	int GetPatBagIndex1( int mX, int mY, int tPatBagIndex );
	int GetPatBagIndex2( int mX, int mY, int tPatBagIndex );
    int PutPatBag1( int a2, int a3, int iIndex, int a5 );
	int GetRuneIndex1(int mX, int mY, int tRuneIndex);
	BOOL CheckSpaceFor2X2( int tPage, int tX, int tY );
	void IsFindItem( int mX, int mY, int iIndex, int tActivityValue, int tValue, int tPremium, int tSocket1, int tSocket2, int tSocket3, int tIsBuySell, int tExtraValue01, int tExtraValue02, int tExtraValue03, int tExtraValue04, int tExtraValue05 );
	BOOL CheckIsInInventoryForLogin( int tSelectIndex, int iIndex, int *tPage, int *tIndex );
	int GetSocketMessage1( int a1, int a2, int* a3, int* a4 );
	int GetSocketMessage2( int a1, int a2, int* a3, int* a4 );
	int GetSocketMessage3( int a1, int a2 );
	BOOL CheckHaveInventory( int iIndex );
};
extern INVENUI* mINVENUI;

class SKILLUI
{
public:
	int uX;//uIMG pos X
	int uY;//uIMG pos Y
	BOOL mActive;//active for skill ui window
	int mActiveForAutoBuff;//active for Auto Buff Scroll ui window
	BOOL bIsClick[125];//button click
	int sLevel[40];//skill level
	int mSkillPageType;//0=All, 1=Support page 1, 2=Attack, 3=Action, 4=Support page 2
	
	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( int tSkillPageType );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
	BOOL CheckPossibleActionSkill( int a2, int a3 );
	int ReturnEmoticonImageIndex( int a1 );
	int GetSkillIndex1( int mX, int mY );
	int GetContinueSkillIndex( int mX, int mY );
	BOOL CheckAbleContinueSkill( int sIndex, int sLevel );
	void DrawSkillInfo( int mX, int mY, int sIndex, int sLevel );
};
extern SKILLUI* mSKILLUI;

class QUESTUI
{
public:
	int uX;
	int uY;
	QUEST_INFO* mQUEST_INFO;
	BOOL mActive;
	BOOL bIsClick[3];
	int mQuestSort;
	
	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( int tQuestSort );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
};
extern QUESTUI* mQUESTUI;

class PARTYUI
{
public:
	int uX;
	int uY;
	BOOL mActive;
	BOOL bIsClick[3];
	
	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( void );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
};
extern PARTYUI* mPARTYUI;

class FRIENDUI
{
public:
	int uX;
	int uY;
	BOOL mActive;
	BOOL bIsClick[2];
	int mSelectIndex;
	int mOnlineZoneNumber[10];
	
	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( void );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
};
extern FRIENDUI* mFRIENDUI;

class GUILDUI
{
public:
	int uX;
	int uY;
	GUILD_INFO mGuildInfo;
	int mOnlineStatus[5][10];
	BOOL mActive;
	BOOL bIsClick[26];
	int mType;
	int mCurrentPage;
	int mCurrentSelect;
	int mPresentMember;
	int mCurrentMaxMember;
	char mGuildNotice[4][MAX_GUILD_NOTICE_LENGTH];
	int mSelectState;
	char mSelectName[MAX_GUILD_NAME_LENGTH];
	char mGuildCall[MAX_CALL_NAME_LENGTH];
	int num;
	int someState[1000];
	char mGuildNameForMask[1000][MAX_GUILD_NAME_LENGTH];
	TW2AddIn::TEXTURE_FOR_GXD mGuildTexture[1000];
	int mBufSort;

	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( void );
	void SetWithGuildInfo( void );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
	void CalculatePresentMemberNum( void );
	void ProcessMemberConnectInfo( void );
	void ProcessForGuildNotice( void );
	void FindMark( char* tGuildName );
	TW2AddIn::TEXTURE_FOR_GXD* LoadMark( char* tGuildName );
};
extern GUILDUI* mGUILDUI;

class OPTIONUI
{
public:
	int uX;
	int uY;
	BOOL mActive;
	BOOL bIsClick[80];

	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( void );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
};
extern OPTIONUI* mOPTIONUI;

class HELPUI
{
public:
	int uX;
	int uY;
	BOOL mActive;
	BOOL mSActive;
	float f1;
	int a2;
	float f3;
	BOOL bIsClick[6];
	int mHelpIndex;
	int a11;
	
	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( void );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
	void ProcessForSearchHelp( void );
};
extern HELPUI* mHELPUI;

class HERORANKUI
{
public:
	int uX;
	int uY;
	BOOL mActive;
	BOOL bIsClick[2];
	
	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( void );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
};
extern HERORANKUI* mHERORANKUI;

class TRIBEUI
{
public:
	int uX;
	int uY;
	BOOL mActive;
	BOOL bIsClick[1];
	
	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( void );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
};
extern TRIBEUI* mTRIBEUI;

class TRIBEBANKUI
{
public:
    int uX;
    int uY;
    BOOL mActive;
    BOOL bIsClick[51];
    int mMoney[50];
	
    BOOL Init( void );
    void Free( void );
    void InitForEnterZone( void );
    void Set( void );
    void Off( void );
    BOOL LBUTTONDOWN( int mX, int mY );
    BOOL LBUTTONUP( int mX, int mY );
    BOOL RBUTTONDOWN( int mX, int mY );
    BOOL RBUTTONUP( int mX, int mY );
    BOOL KEYBOARD();
    void Draw( int mX, int mY );
    BOOL DrawForRollover( int mX, int mY );
};
extern TRIBEBANKUI* mTRIBEBANKUI;

class TRIBEVOTEUI
{
public:
	int uX;
	int uY;
	BOOL mActive;
	BOOL bIsClick[31];
	int mSelectIndex;
	int unkF;

    BOOL Init( void );
    void Free( void );
    void InitForEnterZone( void );
    void Set( void );
    void Off( void );
    BOOL LBUTTONDOWN( int mX, int mY );
    BOOL LBUTTONUP( int mX, int mY );
    BOOL RBUTTONDOWN( int mX, int mY );
    BOOL RBUTTONUP( int mX, int mY );
    BOOL KEYBOARD();
    void Draw( int mX, int mY );
    BOOL DrawForRollover( int mX, int mY );
};
extern TRIBEVOTEUI* mTRIBEVOTEUI;

class BASICUI
{
public:
	int uX;
	int uY;
	BOOL bIsClick[150];
	int mKickPartyNum;
	int mShowMiniMap;
	int mMiniMapType;
	int mNormalChatCheck;
	int mPartyChatCheck;
	int mGuildChatCheck;
	int mClanChatCheck;
	int mShoutChatCheck;
	int mSystemChatCheck;
	int mChatType;
	char mChatTypeString[13];
	int mSystemChatViewFirst;
	int mSystemChatViewLast;
	char mSystemChatStr[MAX_CHAT_NUM][122];
	int mSystemChatColor[MAX_CHAT_NUM];
	int mSystemChatDownLast;
	float mSystemChatDownLastFrame;
	int mChatViewFirst;
	int mChatViewLast;
	char mChatStr[MAX_CHAT_NUM][122];
	int mChatColor[MAX_CHAT_NUM];
	char mAvatarNameForChat[MAX_CHAT_NUM][13];
	BOOL mIsLastChatAction;
	float mIsLastFrameAction;
	int mShowDescInfo;
	int dwordA001;
	int dwordA002;
	int dwordA003;
	int dwordB001;
	int dwordB002;
	int dwordB003;
	int dwordB004;
	int dwordB005;
	int dwordB006;
	int dwordB007;
	int dwordB008;
	int dwordB009;
	int dwordB010;
	int dwordC001;
	int dwordC002;
	int dwordC003;
	int dwordC004;
	int dwordC005;
	int dwordC006;
	int dwordC007;
	int dwordC008;
	int dwordC009;
	int dwordC010;
	int dwordD001;
	int dwordD002;
	int dwordD003;
	int dwordD004;
	int dwordD005;
	int dwordD006;
	int dwordD007;
	int dwordD008;
	int dwordD009;
	int dwordD010;
	int dword_z[58650];

	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
	void ProcessEnterForEditBox00( void );
	void ProcessEnterForEditBox04( void );
	void ProcessEnterForEditBox05( void );
	BOOL ProcessForGMCommand( char* tGMCommand );
	void Insert1( char *tDrawString, D3DCOLOR tDrawColor );
	void Insert1( char *tDrawString );
	void Insert2( char *tChatContent, int tColorNumber, char tAvatarName[MAX_AVATAR_NAME_LENGTH] );
	void Insert1( int tMessageID, D3DCOLOR tDrawColor = -1 );
	//void Insert1( D3DCOLOR tDrawColor, char* fmt, ... );
	//void Insert1( char *fmt );

	int GetHotKeyIndex1( int mX, int mY, int hIndex );
	int GetHotKeyIndex2( int mX, int mY, int hIndex );
	int PutHotKey1( int mX, int mY, int iIndex, int iCount, int hIndex );
};
extern BASICUI* mBASICUI;

class SPECIAL_SHOPUI
{
public:
	int uX;
	int uY;
	BOOL mActive;
	BOOL bIsClick;
	int mSellItem[28];

    BOOL Init( void );
    void Free( void );
    void InitForEnterZone( void );
    void Set( void );
    void Off( void );
    BOOL LBUTTONDOWN( int mX, int mY );
    BOOL LBUTTONUP( int mX, int mY );
    BOOL RBUTTONDOWN( int mX, int mY );
    BOOL RBUTTONUP( int mX, int mY );
    BOOL KEYBOARD( void );
    void Draw( int mX, int mY );
    BOOL DrawForRollover( int mX, int mY );
    int GetSpecialShopIndex1( int mX, int mY );
};
extern SPECIAL_SHOPUI* mSPECIAL_SHOPUI;

class CAPSULE_SHOPUI
{
public:
	int uX;
	int uY;
	BOOL mActive;
	BOOL mCapsuleActive;
	BOOL bIsClick[11];
	int mCapSuleStdSet[8];
	int mCapSuleNum;
	int mBetType;
	int mBetValue;
	int bUnkC;
	char mString1[61];
	char mString2[61];

	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( void );
	void SetCashSize( char *tString );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
};
extern CAPSULE_SHOPUI* mCAPSULE_SHOPUI;

class CHUGSOUNG_WAR_UI
{
public:
    int uX;
    int uY;
    BOOL mActive;
    BOOL bIsClick[13];
    int mTypeIndex;
    int mWarIndex;
    int mState1Tower[12];
    int mState2Tower[12];

    BOOL Init( void );
    void Free( void );
    void InitForEnterZone( void );
    void Set( int tIndex );
    void Off( void );    
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
    BOOL IsMakeChugSoungWar( int tIndex );
    BOOL IsUpChugSoungWar( int tZoneNumber );
    int ZoneIndex( int tZoneNumber );
    BOOL IsMyTribeZone( int tZoneNumber, int tTribe );
};
extern CHUGSOUNG_WAR_UI* mCHUGSOUNG_WAR_UI;


#include "NPCUI.h"
extern NPCUI* mNPCUI;






class MIXSKILLUI
{
public:
	int uX;
	int uY;
	int mMixStdSet[8];
	BOOL mActive;
	int mIndex;
	BOOL bIsClick[4];

	int GetX(int imgId);
	int GetY(int imgId);
	void InitMap( int imgId, int tXPos, int tYPos );
	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( int tIndex );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
	void Use(int a1);
};
extern MIXSKILLUI* mMIXSKILLUI;

class DRUNKUI
{
public:
	int uX;
	int uY;
	int mDrunkStdSet[8];
	BOOL mActive;
	BOOL bIsClick[4];

    void InitMap( int tBottleId, int tXPos, int tYPos );
    int GetX( int tBottleId );
    int GetY( int tBottleId );
	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( void );
	void Off( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );
	void Use(int a1, int tSkillNumber);
};
extern DRUNKUI* mDRUNKUI;
