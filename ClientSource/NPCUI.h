#pragma once
struct NPCUI_MATERIAL
{
	int Val[6];
	int Count[6];
};
struct NPCUI_UINVENTORY
{
	int iIndex;
	int iX;
	int iY;
	int iQuantity;
	int iValue;
	int iSerialNumber;
	int iSocket1;
	int iSocket2;
	int iSocket3;
};

class NPCUI
{
public:
	int uX;
	int uY;
	NPC_INFO* nInfo;
	BOOL mActive;
	int nPage[6];
	int nIndex[6];
	int uInv[6][9];
	BOOL bIsClick[100];
	int mMenuBtn[10];
	int nWorkIdx;
	int nSpeechNum[5];
	int nSpeechIndex;
	QUEST_INFO* nQUEST;
	int nQuestSort;
	int nQuestInvPage;
	int nQuestInvIndex;
	int nQuestInvX;
	int nQuestInvY;
	int unk7;
	int nData1;
	int nData2;
	int nData3;
	int nData4;
	int uMaxPage;
	NPCUI_MATERIAL uSlot[100];
	int uMinPage;
	DWORD dwElixirIconTime;
	int nElixirIconIndex;
	int uType;
	int mCashSize;
	int mCashSellCount[4];
	int mCashItem[CASH_INFO_SIZE];
	int mSelectCashType;
	int mSelectCashPage;
	int mSelectCashIndex;
	int mNeedBloodShopInfo;
	BLOOD_ITEM mBloodShopData[50];
	int unk1A;
	int mCurPageBloodIndex;
	int mMaxPageBloodIndex;
	int mSelectBloodIndex;
	int mMake113Sort;
	int unk1E;
	char mSubTribeMasterInput[MAX_AVATAR_NAME_LENGTH];
	int mTribeWeaponItem[10];
	int mReqCP;
	int unkB_1;
	int uSearchGrade;
	int uSearchType;
	int mCurChoosePage;
	int mCurChooseBuyItem;
	int mCurPage;
	int mCurCount;
	DWORD mCycleTick;
	int mSellUniqueNumber[1000];
	char mSellName[1000][MAX_AVATAR_NAME_LENGTH];
	int mSellPage[1000];
	int mSellIndex[1000];
	int mItemInfo[1000][9];
	int mSocketInfo[1000][3];
	int mResetCashItemInfo;
	int mValidCashItemInfo;
	int mCashVersion;
	int mCashShow[3][10][10][4];
	DWORD unkB00;
	int mDiceState;
	int mDiceResult;
	int mDiceValue01;
	int mDiceValue02;
	int unkC4;
	int unkC5;
	int mDiceBetValue;
	int unkC7;
	int unkC8;
	DWORD unkC9;
	int unkD1;
	int unkD2;
	int unkD3;
	int unkD4;
	int unkD5;
	int unkD6;
	int unkD7;
	int unkD8;
	int unkD9;
	int unkD10;
	int unkD11;
	int unkD12;
	int unkD13;
	int unkD14;
	int unkD15;
	int unkD16;
	int unkD17;
	int unkD18;
	int unkD19;
	int unkD20;
	int unkD21;
	int unkD22;
	int unkD23;
	int unkD24;
	int unkD25;
	int unkD26;
	int unkD27;
	int unkD28;
	int unkD29;
	int unkD30;
	int unkD31;
	int unkD32;
	int unkD33;
	int unkD34;
	int unkD35;
	int unkD36;
	int unkD37;
	int unkD38;
	int unkD39;
	int unkD40;
	int unkD41;
	int unkD42;
	int unkD43;
	int unkD44;
	int unkD45;
	int unkD46;
	int unkD47;
	int unkD48;
	int unkD49;
	int unkD50;
	int unkD51;
	int unkD52;
	int unkD53;
	int unkD54;
	int unkD55;
	int unkD56;
	int unkD57;
	int unkD58;
	int unkD59;
	int unkD60;
	int unkD61;
	int unkD62;
	int unkD63;
	int unkD64;
	int unkD65;
	int unkD66;
	int unkD67;
	int unkD68;
	int unkD69;
	int unkD70;
	int unkD71;
	int unkD72;
	int unkD73;
	int unkD74;
	int unkD75;
	int unkD76;
	int unkD77;

	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	void Set( void );
	void Off( void );
	void InitForClickNPC( NPC_OBJECT *a2 );
	void OffForClickNPC( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	BOOL KEYBOARD( void );
	void Draw( int mX, int mY );
	BOOL DrawForRollover( int mX, int mY );


	int Init_000( int tMenuIndex );
	void LButtonDown_000( int mX, int mY );
	void LButtonUp_000( int mX, int mY );
	void Draw_000( int mX, int mY );
	void DrawForRollover_000( int mX, int mY );
	
	void Init_001( void );
	void LButtonDown_001( int mX, int mY );
	void LButtonUp_001( int mX, int mY );
	void Draw_001( int mX, int mY );
	void DrawForRollover_001( int mX, int mY );
	
	void Init_002( void );
	void LButtonDown_002( int mX, int mY );
	void LButtonUp_002( int mX, int mY );
	void Draw_002( int mX, int mY );
	void DrawForRollover_002( int mX, int mY );
	
	void Init_003( void );
	void LButtonDown_003( int mX, int mY );
	void LButtonUp_003( int mX, int mY );
	void Draw_003( int mX, int mY );
	void DrawForRollover_003( int mX, int mY );
	
	void Init_004( void );
	void LButtonDown_004( int mX, int mY );
	void LButtonUp_004( int mX, int mY );
	void Draw_004( int mX, int mY );
	void DrawForRollover_004( int mX, int mY );

	void Init_005( void );
	void LButtonDown_005( int mX, int mY );
	void LButtonUp_005( int mX, int mY );
	void Draw_005( int mX, int mY );
	void DrawForRollover_005( int mX, int mY );

	void Init_006( void );
	void LButtonDown_006( int mX, int mY );
	void LButtonUp_006( int mX, int mY );
	void Draw_006( int mX, int mY );
	void DrawForRollover_006( int mX, int mY );
	int GetStoreItemIndex1( int mX, int mY, int tStorageIndex );
	int GetStoreItemIndex2( int mX, int mY, int tStorageIndex );
	int PutStoreItem1( int mX, int mY, int iIndex, int iCount, int tStoragIndex );
	BOOL PutStoreMoney( int mX, int mY, int tMoney );
	int PutBigStoreMoney( int mX, int mY, int tBigMoney );
	void RButtonDown_006( int mX, int mY );
	
	void Init_007( void );
	void LButtonDown_007( int mX, int mY );
	void LButtonUp_007( int mX, int mY );
	void Draw_007( int mX, int mY );
	void DrawForRollover_007( int mX, int mY );
	
	void Init_008( void );
	void LButtonDown_008( int mX, int mY );
	void LButtonUp_008( int mX, int mY );
	void Draw_008( int mX, int mY );
	void DrawForRollover_008( int mX, int mY );
	int GetNPCShopIndex1( int mX, int mY );
	int GetNPCShopIndex2( int mX, int mY );
	int PutNPCShop1( int mX, int mY );
	void RButtonDown_008( int mX, int mY );
	
	void Init_009( void );
	void LButtonDown_009( int mX, int mY );
	void LButtonUp_009( int mX, int mY );
	void Draw_009( int mX, int mY );
	void DrawForRollover_009( int mX, int mY );

	void Init_010( void );
	void LButtonDown_010( int mX, int mY );
	void LButtonUp_010( int mX, int mY );
	void Draw_010( int mX, int mY );
	void DrawForRollover_010( int mX, int mY );
	int GetMakeItemIndex1( int mX, int mY );
	int GetMakeItemIndex2( int mX, int mY );
	void RButtonDown_010( int mX, int mY );
	
	void Init_011( void );
	void LButtonDown_011( int mX, int mY );
	void LButtonUp_011( int mX, int mY );
	void Draw_011( int mX, int mY );
	void DrawForRollover_011( int mX, int mY );
	int ReturnMoneyMoveNum( void );
	char* ReturnMoneyMoveContent( int tMoveIndex );
	int ReturnMoneyMoveZoneNumber( int tMoveIndex );
	
	void Init_012( void );
	void LButtonDown_012( int mX, int mY );
	void LButtonUp_012( int mX, int mY );
	void Draw_012( int mX, int mY );
	void DrawForRollover_012( int mX, int mY );
	int GetSaveItemIndex1( int mX, int mY, int tSaveIndex );
	int GetSaveItemIndex2( int mX, int mY, int tSaveIndex );
	int PutSaveItem1( int mX, int mY, int iIndex, int iCount, int tSaveIndex );
	BOOL PutSaveMoney( int mX, int mY, int tBigMoney );
	BOOL PutBigSaveMoney( int mX, int mY, int tBigSaveMoney );
	void RButtonDown_012( int mX, int mY );
	
	void Init_013( void );
	void LButtonDown_013( int mX, int mY );
	void LButtonUp_013( int mX, int mY );
	void Draw_013( int mX, int mY );
	void DrawForRollover_013( int mX, int mY );
	int GetImproveIndex1( int mX, int mY );
	int GetImproveIndex2( int mX, int mY );
	void RButtonDown_013( int mX, int mY );
	
	void Init_014( void );
	void LButtonDown_014( int mX, int mY );
	void LButtonUp_014( int mX, int mY );
	void Draw_014( int mX, int mY );
	void DrawForRollover_014( int mX, int mY );
	int GetSocketInitIndex1( int mX, int mY );
	int GetSocketInitIndex2( int mX, int mY );
	void RButtonDown_014( int mX, int mY );
	
	void Init_015( void );
	void LButtonDown_015( int mX, int mY );
	void LButtonUp_015( int mX, int mY );
	void Draw_015( int mX, int mY );
	void DrawForRollover_015( int mX, int mY );

	void Init_016( void );
	void LButtonDown_016( int mX, int mY );
	void LButtonUp_016( int mX, int mY );
	void Draw_016( int mX, int mY );
	void DrawForRollover_016( int mX, int mY );

	void Init_017( void );
	void LButtonDown_017( int mX, int mY );
	void LButtonUp_017( int mX, int mY );
	void Draw_017( int mX, int mY );
	void DrawForRollover_017( int mX, int mY );
	int GetMakeSkillIndex1( int mX, int mY );
	int GetMakeSkillIndex2( int mX, int mY );
	void RButtonDown_017( int mX, int mY );

	void Init_018( void );
	void LButtonDown_018( int mX, int mY );
	void LButtonUp_018( int mX, int mY );
	void Draw_018( int mX, int mY );
	void DrawForRollover_018( int mX, int mY );
	int GetHighIndex1( int mX, int mY );
	int GetHighIndex2( int mX, int mY );
	void RButtonDown_018( int mX, int mY );
	
	void Init_019( void );
	void LButtonDown_019( int mX, int mY );
	void LButtonUp_019( int mX, int mY );
	void Draw_019( int mX, int mY );
	void DrawForRollover_019( int mX, int mY );
	int GetSocketJewelDeleteIdx1( int mX, int mY );
	int GetSocketJewelDeleteIdx2( int mX, int mY );
	void RButtonDown_019( int mX, int mY );

	void Init_020( void );
	void LButtonDown_020( int mX, int mY );
	void LButtonUp_020( int mX, int mY );
	void Draw_020( int mX, int mY );
	void DrawForRollover_020( int mX, int mY );
	int ReturnGuardMoveNum( void );
	char* ReturnGuardMoveContent( int tIndex );
	int ReturnGuardMoveZoneNumber( int tIndex );
	int ReturnLevelBattleZoneNumber( void );
	int CheckPossibleMoveLevelBattleZone( void );
	int CheckPossibleMoveLevelBattleZone2( void );
	int ReturnZone175TypeZoneNumber( void );
	BOOL CheckPossibleMoveZone175TypeZone( void );
	int ReturnZone195TypeZoneNumber( void );
	BOOL CheckPossibleMoveTotalLevelBattleZone( void );
	int ReturnZone241TypeZoneNumber( void );
	int ReturnZone275TypeZoneNumber( void );
	int ReturnZone267TypeZoneNumber( void );
	int ReturnLevelBattleZoneNumber2( void );
	
	void Init_021( int tType, int tValid );
	void LButtonDown_021( int mX, int mY );
	void LButtonUp_021( int mX, int mY );
	void Draw_021( int mX, int mY );
	void DrawForRollover_021( int mX, int mY );
	int GetCashShopIndex1( int mX, int mY );
	
	void Init_022( void );
	int GetSocketExchange1( int mX, int mY );
	int GetSocketExchange2( int mX, int mY );
	void LButtonDown_022( int mX, int mY );
	void LButtonUp_022( int mX, int mY );
	void Draw_022( int mX, int mY );
	void DrawForRollover_022( int mX, int mY );
	void RButtonDown_022( int mX, int mY );
	
	void Init_023( void );
	void LButtonDown_023( int mX, int mY );
	void LButtonUp_023( int mX, int mY );
	void Draw_023( int mX, int mY );
	void DrawForRollover_023( int mX, int mY );
	int GetScoketJewelUpIdx1( int mX, int mY );
	int GetScoketJewelUpIdx2( int mX, int mY );
	void RButtonDown_023( int mX, int mY );
	
	void Init_024( void );
	void LButtonDown_024( int mX, int mY );
	void LButtonUp_024( int mX, int mY );
	void Draw_024( int mX, int mY );
	void DrawForRollover_024( int mX, int mY );
	BOOL CheckPermit( int tFoudGuildIndex );
	BOOL FourGuildZoneCoord( int tTribe, char tGuildName[MAX_AVATAR_NAME_LENGTH], float tCoord[3] );
	void FourGuildMoveZone( int tTribe, float tCoord[3] );

	void Init_025( void );
	void LButtonDown_025( int mX, int mY );
	void LButtonUp_025( int mX, int mY );
	void Draw_025( int mX, int mY );
	void DrawForRollover_025( int mX, int mY );
	int GetLowIndex1( int mX, int mY );
	int GetLowIndex2( int mX, int mY );
	void RButtonDown_025( int mX, int mY );
	
	void Init_026( void );
	void LButtonDown_026( int mX, int mY );
	void LButtonUp_026( int mX, int mY );
	void Draw_026( int mX, int mY );
	void DrawForRollover_026( int mX, int mY );
	int GetAddIndex1( int mX, int mY );
	int GetAddIndex2( int mX, int mY );
	void RButtonDown_026( int mX, int mY );
	
	void Init_027( void );
	void LButtonDown_027( int mX, int mY );
	void LButtonUp_027( int mX, int mY );
	void Draw_027( int mX, int mY );
	void DrawForRollover_027( int mX, int mY );

	void Init_028( void );
	void LButtonDown_028( int mX, int mY );
	void LButtonUp_028( int mX, int mY );
	void Draw_028( int mX, int mY );
	void DrawForRollover_028( int mX, int mY );
	void ProcessForTribeSubMaster( int tTribeSort );
	
	void Init_029( void );
	void LButtonDown_029( int mX, int mY );
	void LButtonUp_029( int mX, int mY );
	void Draw_029( int mX, int mY );
	void DrawForRollover_029( int mX, int mY );

	void Init_030( void );
	void LButtonDown_030( int mX, int mY );
	void LButtonUp_030( int mX, int mY );
	void Draw_030( int mX, int mY );
	void DrawForRollover_030( int mX, int mY );
	int GetExchangeIndex1( int mX, int mY );
	int GetExchangeIndex2( int mX, int mY );
	void RButtonDown_030( int mX, int mY );
	
	void Init_033( void );
	void LButtonDown_033( int mX, int mY );
	void LButtonUp_033( int mX, int mY );
	void Draw_033( int mX, int mY );
	void DrawForRollover_033( int mX, int mY );
	int GetSearchAndBuyIndex1( int mX, int mY );
	int GetSearchAndBuyIndex2( int mX, int mY );
	
	void Init_034( void );
	void LButtonDown_034( int mX, int mY );
	void LButtonUp_034( int mX, int mY );
	void Draw_034( int mX, int mY );
	void DrawForRollover_034( int mX, int mY );
	
	void Init_035( void );
	void LButtonDown_035( int mX, int mY );
	void LButtonUp_035( int mX, int mY );
	void Draw_035( int mX, int mY );
	void DrawForRollover_035( int mX, int mY );
	
	void Init_036( void );
	void LButtonDown_036( int mX, int mY );
	void LButtonUp_036( int mX, int mY );
	void Draw_036( int mX, int mY );
	void DrawForRollover_036( int mX, int mY );

	void Init_037( void );
	void LButtonDown_037( int mX, int mY );
	void LButtonUp_037( int mX, int mY );
	void Draw_037( int mX, int mY );
	void DrawForRollover_037( int mX, int mY );

	void Init_038( void );
	void LButtonDown_038( int mX, int mY );
	void LButtonUp_038( int mX, int mY );
	void Draw_038( int mX, int mY );
	void DrawForRollover_038( int mX, int mY );

	void Init_039( void );
	void LButtonDown_039( int mX, int mY );
	void LButtonUp_039( int mX, int mY );
	void Draw_039( int mX, int mY );
	void DrawForRollover_039( int mX, int mY );

	void Init_040( void );
	void LButtonDown_040( int mX, int mY );
	void LButtonUp_040( int mX, int mY );
	void Draw_040( int mX, int mY );
	void DrawForRollover_040( int mX, int mY );

	void Init_041( void );
	void LButtonDown_041( int mX, int mY );
	void LButtonUp_041( int mX, int mY );
	void Draw_041( int mX, int mY );
	void DrawForRollover_041( int mX, int mY );
	int GetMakeBirdIndex0( int mX, int mY );
	int GetMakeBirdIndex1( int mX, int mY );
	int GetMakeBirdIndex2( int mX, int mY );
	void RButtonDown_041( int mX, int mY );

	void Init_042( void );
	void LButtonDown_042( int mX, int mY );
	void LButtonUp_042( int mX, int mY );
	void Draw_042( int mX, int mY );
	void DrawForRollover_042( int mX, int mY );
	int GetDestroyIndex1( int mX, int mY );
	int GetDestroyIndex2( int mX, int mY );
	void RButtonDown_042( int mX, int mY );
	
	void Init_043( void );
	void LButtonDown_043( int mX, int mY );
	void LButtonUp_043( int mX, int mY );
	void Draw_043( int mX, int mY );
	void DrawForRollover_043( int mX, int mY );

	void Init_044( void );
	void LButtonDown_044( int mX, int mY );
	void LButtonUp_044( int mX, int mY );
	void Draw_044( int mX, int mY );
	void DrawForRollover_044( int mX, int mY );

	void Init_045( void );
	void LButtonDown_045( int mX, int mY );
	void LButtonUp_045( int mX, int mY );
	void Draw_045( int mX, int mY );
	void DrawForRollover_045( int mX, int mY );

	void Init_046( void );
	void LButtonDown_046( int mX, int mY );
	void LButtonUp_046( int mX, int mY );
	void Draw_046( int mX, int mY );
	void DrawForRollover_046( int mX, int mY );
	int GetImprove2Index1( int mX, int mY );
	int GetImprove2Index2( int mX, int mY );
	void RButtonDown_046(int mX, int mY);
	
	void Init_047( void );
	void LButtonDown_047( int mX, int mY );
	void LButtonUp_047( int mX, int mY );
	void Draw_047( int mX, int mY );
	void DrawForRollover_047( int mX, int mY );

	void Init_048( void );
	void LButtonDown_048( int mX, int mY );
	void LButtonUp_048( int mX, int mY );
	void Draw_048( int mX, int mY );
	void DrawForRollover_048( int mX, int mY );

	void Init_049( void );
	void LButtonDown_049( int mX, int mY );
	void LButtonUp_049( int mX, int mY );
	void Draw_049( int mX, int mY );
	void DrawForRollover_049( int mX, int mY );

	void Init_050( void );
	void LButtonDown_050( int mX, int mY );
	void LButtonUp_050( int mX, int mY );
	void Draw_050( int mX, int mY );
	void DrawForRollover_050( int mX, int mY );
	
	void Init_051( void );
	void LButtonDown_051( int mX, int mY );
	void LButtonUp_051( int mX, int mY );
	void Draw_051( int mX, int mY );
	void DrawForRollover_051( int mX, int mY );
	int GetSkyImproveIndex1( int mX, int mY );
	int GetSkyImproveIndex2( int mX, int mY );
	void RButtonDown_051( int mX, int mY );
	
	void Init_052( void );
	void LButtonDown_052( int mX, int mY );
	void LButtonUp_052( int mX, int mY );
	void Draw_052( int mX, int mY );
	void DrawForRollover_052( int mX, int mY );

	void Init_053( void );
	void LButtonDown_053( int mX, int mY );
	void LButtonUp_053( int mX, int mY );
	void Draw_053( int mX, int mY );
	void DrawForRollover_053( int mX, int mY );

	void Init_054( void );
	void LButtonDown_054( int mX, int mY );
	void LButtonUp_054( int mX, int mY );
	void Draw_054( int mX, int mY );
	void DrawForRollover_054( int mX, int mY );
	int GetSmeltIndex1( int mX, int mY );
	int GetSmeltIndex2( int mX, int mY );
	void RButtonDown_054( int mX, int mY );
	
	void Init_055( void );
	void LButtonDown_055( int mX, int mY );
	void LButtonUp_055( int mX, int mY );
	void Draw_055( int mX, int mY );
	void DrawForRollover_055( int mX, int mY );

	void Init_056( void );
	void LButtonDown_056( int mX, int mY );
	void LButtonUp_056( int mX, int mY );
	void Draw_056( int mX, int mY );
	void DrawForRollover_056( int mX, int mY );
	int GetSlotInsertIndex1( int mX, int mY );
	int GetSlotInsertIndex2( int mX, int mY );
	void RButtonDown_056( int mX, int mY );
	
	void Init_058( void );
	void LButtonDown_058( int mX, int mY );
	void LButtonUp_058( int mX, int mY );
	void Draw_058( int mX, int mY );
	void DrawForRollover_058( int mX, int mY );
	int GetImprove3Index1( int mX, int mY );
	int GetImprove3Index2( int mX, int mY );
	void RButtonDown_058( int mX, int mY );
	
	void Init_061( void );
	void LButtonDown_061( int mX, int mY );
	void LButtonUp_061( int mX, int mY );
	void Draw_061( int mX, int mY );
	void DrawForRollover_061( int mX, int mY );

	void Init_062( void );
	void LButtonDown_062( int mX, int mY );
	void LButtonUp_062( int mX, int mY );
	void Draw_062( int mX, int mY );
	void DrawForRollover_062( int mX, int mY );
	int ReturnGuardMoveNum2( void );
	char* ReturnGuardMoveContent2( int tIndex );
	int ReturnGuardMoveZoneNumber2( int tIndex );
	
	void Init_063( void );
	void LButtonDown_063( int mX, int mY );
	void LButtonUp_063( int mX, int mY );
	void Draw_063( int mX, int mY );
	void DrawForRollover_063( int mX, int mY );
	void RButtonDown_063( int mX, int mY );
	int GetClockUpgradeIndex1( int mX, int mY );
	int GetClockUpgradeIndex2( int mX, int mY );
	BOOL CheckPossibleClockUpgrade( int iIndex );
		
	void Init_064( void );
	void LButtonDown_064( int mX, int mY );
	void LButtonUp_064( int mX, int mY );
	void Draw_064( int mX, int mY );
	void DrawForRollover_064( int mX, int mY );

	void Init_066( void );
	void LButtonDown_066( int mX, int mY );
	void LButtonUp_066( int mX, int mY );
	void Draw_066( int mX, int mY );
	void DrawForRollover_066( int mX, int mY );
	void RButtonDown_066( int mX, int mY );
	int GetMake2Index1( int mX, int mY );
	int GetMake2Index2( int mX, int mY );
	
	void Init_067( void );
	void LButtonDown_067( int mX, int mY );
	void LButtonUp_067( int mX, int mY );
	void Draw_067( int mX, int mY );
	void DrawForRollover_067( int mX, int mY );
	void RButtonDown_067( int mX, int mY );
	int Get067Index1( int mX, int mY );
	int Get067Index2( int mX, int mY );

	void Init_068( void );
	void LButtonDown_068( int mX, int mY );
	void LButtonUp_068( int mX, int mY );
	void Draw_068( int mX, int mY );
	void DrawForRollover_068( int mX, int mY );
	int Get068Index1( int mX, int mY );
	int Get068Index2( int mX, int mY );
	void RButtonDown_068( int mX, int mY );
	
	void Init_069( void );
	void LButtonDown_069( int mX, int mY );
	void LButtonUp_069( int mX, int mY );
	void Draw_069( int mX, int mY );
	void DrawForRollover_069( int mX, int mY );
	void RButtonDown_069( int mX, int mY );
	int Get069Index1( int mX, int mY );
	int Get069Index2( int mX, int mY );
	
	void Init_070( void );
	void LButtonDown_070( int mX, int mY );
	void LButtonUp_070( int mX, int mY );
	void Draw_070( int mX, int mY );
	void DrawForRollover_070( int mX, int mY );
	void RButtonDown_070( int mX, int mY );
	int Get070Index1( int mX, int mY );
	int Get070Index2( int mX, int mY );

	void Init_072( void );
	void LButtonDown_072( int mX, int mY );
	void LButtonUp_072( int mX, int mY );
	void Draw_072( int mX, int mY );
	void DrawForRollover_072( int mX, int mY );
	int Get072Index1( int mX, int mY );
	int Get072Index2( int mX, int mY );
	void RButtonDown_072( int mX, int mY );

	void Init_073( void );
	void LButtonDown_073( int mX, int mY );
	void LButtonUp_073( int mX, int mY );
	void Draw_073( int mX, int mY );
	void DrawForRollover_073( int mX, int mY );
	void RButtonDown_073( int mX, int mY );
	int Get073Index1( int mX, int mY );
	int Get073Index2( int mX, int mY );

	void Init_074( void );
	void LButtonDown_074( int mX, int mY );
	void LButtonUp_074( int mX, int mY );
	void Draw_074( int mX, int mY );
	void DrawForRollover_074( int mX, int mY );
	int GetBloodMarkIndex( int mX, int mY );
};
