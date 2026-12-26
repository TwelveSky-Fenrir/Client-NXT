#pragma once

typedef struct
{
	int Valid;
	float Frame;
} FRAME_INFO;

class AVATAR_OBJECT
{
public:
	friend class GDATA;

	BOOL mCheckValidState;
	DWORD mServerIndex;
	DWORD mUniqueNumber;
	float mUpdateTime;
	float mUpdateTimeForRageTime;
	float mUpdateTime3;
	OBJECT_FOR_AVATAR mDATA;
	BOOL mUsingSkill;
	int SGAttackState;
	int BAttackState;
	int RAttackState;
	int mIsAttack;
	ATTACK_FOR_PROTOCOL mAttackInfo;
	float mLocation[3];
	BOOL mCheckDeath;
	float mDeathFrame;
	int mDeathTick;
	BOOL munke;
	BOOL mCheckNormalChat;
	float mFrameNormalChat;
	char mContentNormalChat[MAX_CHAT_CONTENT_LENGTH];
	FRAME_INFO mEffect2[8];
	BOOL bSantaEffect;
	int bHitratePillEffect;
	float fHitratePillEffect;
	int bDodgePillEffect;
	float fDodgePillEffect;
	float mTargetFrame;
	#ifdef _USREXE
	BOOL bAvatarOnAnimal;
	#endif

	
	void DrawMobjectOnAnimal(int mobIdx, int tDrawSort, float tFrame, float* tCoord, float* tYAngle, BOOL tLoadSort);
	void DrawPet( ITEM_INFO* tITEM_INFO, int tDrawSort, int tObjIndex, BOOL tLoadSort );
	void DrawAnimal( int tDrawSort, BOOL tLoadSort );
	void DrawAvatarDeco( int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort, int tCostumeIdx, BOOL tDrawDeco1, int t28Deco1 );
	void DrawPartyBuffAction( int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort );
	void DrawSkillEffect( int tDrawSort, GMOTION *tMOTION, BOOL tLoadSort );
	void DrawItemSetEffect( int tDrawSort, GMOTION* tMOTION );
	void DrawRebirthEffect( int tDrawSort, GMOTION* tMOTION );
	void DrawHaloEffect( int tDrawSort, GMOTION* tMOTION );
	void DrawStellarEffect( int tDrawSort, GMOTION* tMOTION );
	void DrawAvatarEffect( int tDrawSort, int tObjIndex, GMOTION* tMOTION, BOOL tLoadSort );
	void DrawFlagSymbol( int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort, ITEM_INFO* tEquip[MAX_EQUIP_SLOT_NUM] );
	void DrawWarMode( int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort, ITEM_INFO* tEquip[MAX_EQUIP_SLOT_NUM] );


	void Init( void );
	void Free( void );
	void PlayActionSound( int tObjIndex );
	void Draw( int tDrawSort, int tObjIndex, float dTime );
	void DrawShadow( int tObjIndex, float dTime );
	void DrawLowShadow( int tObjIndex, float dTime );
	void DrawInfo( int tDrawSort, int tObjIndex, float dTime );

	void DestroyEffect( int tObjIndex );
	void CreateEffect( int tObjIndex, BOOL tCreateGLevel, BOOL tCreateAbsorb );
	void InitForCreate( int tObjIndex );
	void InitForAction( int tObjIndex );

	void Update( int tObjIndex, float dTime );
    void ProcessGAttackPacket( int tSkillIndex );
    void ProcessSAttackPacket( void );
	void ProcessRAttackPacket( void );
	void ProcessRAttackPacketForPartySkill( void );
	void ProcessBAttackPacket( void );
	void ProcessBAttackPacketForPartySkill( void );
    BOOL ProcessForJumpRun( float tLocation1[3], float tLocation2[3], int tJumpStep, float tLocation3[3], float dTime );
	
    void A001( int tObjIndex, float dTime );
    void A002( int tObjIndex, float dTime );
    void A003( int tObjIndex, float dTime );
    void A003_PET( int tObjIndex, float dTime );
    void A004( int tObjIndex, float dTime );
    void A005( int tObjIndex, float dTime );
    void A006( int tObjIndex, float dTime );
    void A007( int tObjIndex, float dTime );
    void A008( int tObjIndex, float dTime );
    void A010( int tObjIndex, float dTime );
    void A011( int tObjIndex, float dTime );
    void A012( int tObjIndex, float dTime );
    void A013( int tObjIndex, float dTime );
    void A014( int tObjIndex, float dTime );
    void A015( int tObjIndex, float dTime );
    void A016( int tObjIndex, float dTime );
    void A017( int tObjIndex, float dTime );
    void A018( int tObjIndex, float dTime );
    void A019( int tObjIndex, float dTime );
    void A020( int tObjIndex, float dTime );
    void A021( int tObjIndex, float dTime );
    void A022( int tObjIndex, float dTime );
    void A023( int tObjIndex, float dTime );
    void A024( int tObjIndex, float dTime );
    void A031( int tObjIndex, float dTime );
    void A032( int tObjIndex, float dTime );
    void A033( int tObjIndex, float dTime );
    void A033_PET( int tObjIndex, float dTime );
    void A034( int tObjIndex, float dTime );
    void A035( int tObjIndex, float dTime );
    void A036( int tObjIndex, float dTime );
    void A037( int tObjIndex, float dTime );
    void A038( int tObjIndex, float dTime );
    void A039( int tObjIndex, float dTime );
    void A040( int tObjIndex, float dTime );
    void A041( int tObjIndex, float dTime );
    void A042( int tObjIndex, float dTime );
    void A043( int tObjIndex, float dTime );
    void A044( int tObjIndex, float dTime );
    void A045( int tObjIndex, float dTime );
    void A046( int tObjIndex, float dTime );
    void A047( int tObjIndex, float dTime );
    void A049( int tObjIndex, float dTime );
    void A050( int tObjIndex, float dTime );
    void A051( int tObjIndex, float dTime );
    void A052( int tObjIndex, float dTime );
    void A053( int tObjIndex, float dTime );
    void A055( int tObjIndex, float dTime );
    void A056( int tObjIndex, float dTime );
    void A057( int tObjIndex, float dTime );
    void A058( int tObjIndex, float dTime );
    void A059( int tObjIndex, float dTime );
    void A061( int tObjIndex, float dTime );
    void A062( int tObjIndex, float dTime );
    void A063( int tObjIndex, float dTime );
    void A064( int tObjIndex, float dTime );
    void A065( int tObjIndex, float dTime );
    void A066( int tObjIndex, float dTime );
    void A067( int tObjIndex, float dTime );
    void A068( int tObjIndex, float dTime );
    void A069( int tObjIndex, float dTime );
    void A070( int tObjIndex, float dTime );
    void A071( int tObjIndex, float dTime );
    void A072( int tObjIndex, float dTime );
    void A073( int tObjIndex, float dTime );
    void A074( int tObjIndex, float dTime );
    void A075( int tObjIndex, float dTime );
    void A076( int tObjIndex, float dTime );
    void A077( int tObjIndex, float dTime );
    void A082( int tObjIndex, float dTime );
    void A083( int tObjIndex, float dTime );
    void A084( int tObjIndex, float dTime );
    void A086( int tObjIndex, float dTime );
    void A087( int tObjIndex, float dTime );
    void A088( int tObjIndex, float dTime );
    void A089( int tObjIndex, float dTime );
    void A090( int tObjIndex, float dTime );
    void A091( int tObjIndex, float dTime );
    void A092( int tObjIndex, float dTime );
    void A093( int tObjIndex, float dTime );
    void A094( int tObjIndex, float dTime );
    void A095( int tObjIndex, float dTime );
    void A096( int tObjIndex, float dTime );

	float MiniAttackSpeed( int tEffect[MAX_AVATAR_EFFECT_SORT_NUM] );
	float MaxAttackSpeed( int tEffect[MAX_AVATAR_EFFECT_SORT_NUM] );
	float MiniRunSpeed( int tEffect[MAX_AVATAR_EFFECT_SORT_NUM] );
	float MaxRunSpeed( int tEffect[MAX_AVATAR_EFFECT_SORT_NUM] );
	float MiniFastRunSpeed( int tEffect[MAX_AVATAR_EFFECT_SORT_NUM] );
	float MaxFastRunSpeed( int tEffect[MAX_AVATAR_EFFECT_SORT_NUM] );
	float GetAttackFrame();
};

class NPC_OBJECT
{
public:
	NPC_INFO* nInfo;
	BOOL mCheckValidState;
	ACTION_INFO nAction;
	float nFront;
	int unk2;

	void Init( void );
	void Free( void );
	void PlayActionSound( void );
	void Draw( int tDrawSort, int tObjIndex, float dTime );
	void DrawShadow( int tObjIndex, float dTime );
	void DrawLowShadow( int tObjIndex, float dTime );
	void DrawInfo( int tDrawSort, int tObjIndex, float dTime );
	void Update( int tObjIndex, float dTime );
	void A001( int tObjIndex, float dTime );
	void A002( int tObjIndex, float dTime );
};

class MONSTER_OBJECT
{
public:
	int mCheckValidState;
	DWORD mIndex;
	DWORD mUniqueNumber;
	float mUpdateTime;
	OBJECT_FOR_MONSTER mDATA;
	MONSTER_INFO* mMONSTER_INFO;
	float mRadiusForSize;
	int c01;
	int c02;
	int c03;
	int c04;
	int c05;
	int c06;
	int c07;
	int c08;
	int c09;
	int c10;
	int c11;
	int c12;
	int c13;
	int c14Sort;
	int c15Sort;
	int c16;
	int c17;
	int c18;
	int c19;
	int c20;
	int c21;
	int c22;
	int c23;
	float mDeathSpeedFrame;
	float mLastDeathUpdate;
	int c26;
	float c27Location[3];
	int c30;
	int c31;
	float c32;
	float c33Location[3];
	float cFront;
	BOOL c36Active;
	float c37Frame;
	BOOL c38Active;
	float c39Frame;
	BOOL c40Active;
	float c41Frame;
	
	void Init( void );
	void Free( void );
	void PlayActionSound( int tObjIndex );
	void Draw( int tDrawSort, int tObjIndex, float dTime );
	void DrawShadow( int tObjIndex, float dTime );
	void DrawLowShadow( int tObjIndex, float dTime );
	void DrawInfo( int tObjIndex, float dTime );
	void InitForCreate( int tObjIndex );
	void InitForAction( int tObjIndex );
	void Update( int tObjIndex, float dTime );
	void ProcessGAttackPacket( void );
	void ProcessRAttackPacket( void );
	void ProcessBAttackPacket( void );
	void ProcessSAttackPacket( void );
	void A001( int tObjIndex, float dTime );
	void A002( int tObjIndex, float dTime );
	void A004( int tObjIndex, float dTime );
	void A005( int tObjIndex, float dTime );
	void A006( int tObjIndex, float dTime );
	void A008( int tObjIndex, float dTime );
	void A009( int tObjIndex, float dTime );
	void A013( int tObjIndex, float dTime );
	void A020( int tObjIndex, float dTime );
};

class ITEM_OBJECT
{
public:
	BOOL mCheckValidState;
	DWORD mServerIndex;
	DWORD mUniqueNumber;
	float mUpdateTime;
	OBJECT_FOR_ITEM mDATA;
	ITEM_INFO* mITEM_INFO;
	int mMObjectIdx;
	int iMObjectIdx;
	float iOldLocation[3];
	float fYFrame;
	float iLocation[3];
	float iAngle[3];

	void Init( void );
	void Free( void );
	void PlayActionSound( int tObjIndex );
	void Draw( int tDrawSort, int tObjIndex, float dTime );
	void DrawInfo( int tObjIndex, float dTime );
	void InitForCreate( int tObjIndex );
	void Update( int tObjIndex, float dTime );
	BOOL CheckPossibleGetItem( void );
};

class EFFECT_OBJECT
{
public:
	BOOL mCheckValidState;
	int mObjType;
	int mObjSort;
	int mServerIndex;
	int mUniqueNumber;
	int mDataSortNumber;
	int mEffectTargetSort;
	int mTargetObjIndex;
	int mTargetUniqueIndex;
	int mActivebb08;
	int mActivebb09;
	float mFramebb10;
	int mActivebb11;
	int mEffectPTribe;
	int mEffectGender;
	int mMObjectIdx;
	float mFrame;
	float mDstLocation[3];
	float mAngle[3];
	float mLocation[3];
	float mTargetLocation[3];
	float mEffectBulletTime;
	GSOBJECT *mObjCoord;
	int mSkinIndex;
	int mParticleNum;
	POBJECT_FOR_GXD mPObject;
	ATTACK_FOR_PROTOCOL mAttackInfo;

	void Init( void );
	void Free( void );
	void PlayActionSound( void );
	void SetBloodForAvatar( AVATAR_OBJECT *tAVATAR_OBJECT, int tBloodSort );
	void SetBloodForMonster( MONSTER_OBJECT *tMONSTER_OBJECT, int tBloodSort );
	void SetFastRunForAvatar( AVATAR_OBJECT *tAVATAR_OBJECT );
	void SetJumpRunForAvatar( AVATAR_OBJECT *tAVATAR_OBJECT );
	void SetStripForMonster( MONSTER_OBJECT *tMONSTER_OBJECT );
	void SetCriticalEffectForAvatar( int tDrawSort, AVATAR_OBJECT *tAVATAR_OBJECT, BOOL tLoadSort );
	void SetCriticalEffectForMonster( MONSTER_OBJECT *tMONSTER_OBJECT );
	void SetLevelEffectForLeftEye( AVATAR_OBJECT *tAVATAR_OBJECT );
	void SetLevelEffectForRightEye( AVATAR_OBJECT *tAVATAR_OBJECT );
	void SetLevelEffectForLeftHand( AVATAR_OBJECT* tAVATAR_OBJECT );
	void SetLevelEffectForRightHand( AVATAR_OBJECT* tAVATAR_OBJECT );
	void SetHighLevelEffect_1( AVATAR_OBJECT *tAVATAR_OBJECT );
	void SetHighLevelEffect_2( AVATAR_OBJECT *tAVATAR_OBJECT );
	void SetHighLevelEffect_3( AVATAR_OBJECT *tAVATAR_OBJECT );
	void SetHighLevelEffect_4( AVATAR_OBJECT *tAVATAR_OBJECT );
	void SetHighLevelEffect_5( AVATAR_OBJECT *tAVATAR_OBJECT );
	void SetHighLevelEffect_6( AVATAR_OBJECT *tAVATAR_OBJECT );
	void SetZone175TypeMonsterEffect( int tEffectSort, MONSTER_OBJECT *tMONSTER_OBJECT );
	void Draw( int tDrawSort, int tObjIndex, float dTime );
	void Update( int tObjIndex, float dTime );
	BOOL MoveCurve( float fStart[3], float fEnd[3], float fElapsed, float fSpeed, float fPos[3] );
	void SetAnimalAbsorbEffect_1( AVATAR_OBJECT *tAVATAR_OBJECT );
	void SetAnimalAbsorbEffect_2( AVATAR_OBJECT *tAVATAR_OBJECT );
	void SetAnimalAbsorbEffect_3( AVATAR_OBJECT *tAVATAR_OBJECT );
	void SetAnimalAbsorbEffect_4( AVATAR_OBJECT *tAVATAR_OBJECT );
	void SetAnimalAbsorbEffect_5( AVATAR_OBJECT *tAVATAR_OBJECT );
	void SetAnimalAbsorbEffect_6( AVATAR_OBJECT *tAVATAR_OBJECT );
	void SetSantaEffect( AVATAR_OBJECT *tAVATAR_OBJECT );
};

typedef struct
{
	float pLocation[3];
	char pName[13];
	char pPShopName[25];
} PROXY_SHOP_INFO;

class DEPUTY_PSHOP_OBJECT
{
public:
	BOOL mCheckValidState;
	int mServerIndex;
	DWORD mUniqueNumber;
	float mLastUpdate;
	int b;
	float dstYAngle;
	PROXY_SHOP_INFO mInfo;

	void Init( void );
	void Free( void );
	void Draw( int tDrawSort, float dTime );
	void DrawInfo( float dTime );
	void Update( float dTime );
};


#define DEF_MAX_AVATAR_OBJECT		1000
#define DEF_MAX_NPC_OBJECT			100
#define DEF_MAX_MONSTER_OBJECT		1000
#define DEF_MAX_ITEM_OBJECT			1000
#define DEF_MAX_EFFECT_OBJECT		1000
#define DEF_MAX_DEPUTY_PSHOP		500
#define _CLIENT
class PLAY
{
public:
	int mNorPlayFrame[3][4][3][3];
	int mNorPlaySkill[3][4][3][3];
	int mAniPlayFrame[3][4][3][3];
	int mAniPlaySkill[3][4][3][3];
	WORLD_INFO mWorldInfo;
	TRIBE_INFO mTribeInfo;
	HERO_RANK mHeroPre;
	HERO_RANK mHeroCur;
	int MAX_AVATAR_OBJECT;
	int MAX_NPC_OBJECT;
	int MAX_MONSTER_OBJECT;
	int MAX_ITEM_OBJECT;
	int MAX_EFFECT_OBJECT;
	int MAX_DEPUTY_PSHOP;
	AVATAR_OBJECT mAVATAR_OBJECT[DEF_MAX_AVATAR_OBJECT];
	NPC_OBJECT mNPC_OBJECT[DEF_MAX_NPC_OBJECT];
	MONSTER_OBJECT mMONSTER_OBJECT[DEF_MAX_MONSTER_OBJECT];
	ITEM_OBJECT mITEM_OBJECT[DEF_MAX_ITEM_OBJECT];
	EFFECT_OBJECT mEFFECT_OBJECT[DEF_MAX_EFFECT_OBJECT];
	DEPUTY_PSHOP_OBJECT mDEPUTY_PSHOP[DEF_MAX_DEPUTY_PSHOP];
	int c[9499];
	int mConnectedUser[MAX_ZONE_NUMBER_NUM+1];
	CRITICAL_SECTION mLock;


	PLAY( void );
	~PLAY( void );

	BOOL Init( void );
	void Free( void );
	void InitForEnterZone( void );
	char* ReturnTribeName( int tTribe );
	int ReturnTribeRole( char tAvatarName[MAX_AVATAR_NAME_LENGTH], int tTribe );
	int ReturnTribeSubMasterNum( int tTribe );
	int ReturnAllianceTribe( int tTribe );
	int ReturnTribePoint( int tTribe );
	int ReturnTribePointWithAlliance( int tTribe );
	int CheckPossibleChangeToTribe4( int tTribe );
	int CheckPossibleReturnToTribe4( int tTribe );
	int CheckSmallTribeForAdvantage( int tTribe );
	int ReturnBigTribe( void );
	int ReturnSmallTribe( void );
	int ReturnSymbolNum( int tTribe );
	int ReturnSymbolNumNoMon( int tTribe );
	int ReturnSymbolDamageUp( int tTribe );
	int ReturnSymbolDamageDown( int tTribe );
	BOOL CheckPossibleTribeAttack( int tTribe, int tBattleTeam, char tGuildName[MAX_GUILD_NAME_LENGTH] );
	BOOL CheckPossibleChangeAction( void );
	BOOL CheckPossibleAvatarTarget( int tSort );
	BOOL CheckPossibleMonsterTarget( int tSort );
	BOOL CheckGAttackFrame( int aPreviousTribe, int aType, int aSort, float aFrame, int *tSkillIndex, int aAnimalNumber );
	BOOL CheckSAttackFrame( int aSkillNumber, float aFrame, int aType );
	BOOL CheckRAttackRange( int sNumber, float *tLocation1, float *tLocation2, float tLength );
	BOOL CheckMAttackFrame( MONSTER_INFO *tMONSTER_OBJECT, float tFrame );
	BOOL CheckMSkillFrame( MONSTER_INFO *tMONSTER_OBJECT, float tFrame );
	BOOL GetPartySkillLocation( float tFront, float *tCoord, int tSkillNumber, int tIndex, float *tReturnCoord );
	void ProcessForAttackResult( ATTACK_FOR_PROTOCOL *tAttackInfo );
	int ReturnAttackSkillLevel( int aSkillNumber );
	void ReturnToBonSung( int tSort );
	void ReturnToBonSungFromZone194( void );
	void ReturnToZone037( void );
	void ReturnToBonSungAuto( int tSort );

	BOOL CheckTrap( int tTribe );
	BOOL CheckTrapView( int tTribe );

	void CheckFourGuildName( int tTribe, char tGuildName[MAX_GUILD_NAME_LENGTH], int *tResult );
	void DeleteFourGuildCostume( void );
	void DeleteSection( void );





	void ProcessForData(int tResult, int tSort, BYTE tData[MAX_BROADCAST_DATA_SIZE], int tRuneValue = 0);
	BOOL PROCESS_DATA_SEND_201( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_202( int nIndex, int sIndex );
	BOOL PROCESS_DATA_SEND_203( int tSkillIndex );
	BOOL PROCESS_DATA_SEND_204( int tSkillSort, int tSkillIndex, int tSkillGrade, int tHotKeyPage, int tHotKeyIndex );
	BOOL PROCESS_DATA_SEND_205( int tHotKeyPage, int tHotKeyIndex );
	BOOL PROCESS_DATA_SEND_206( int tStatSort );
	BOOL PROCESS_DATA_SEND_207( int tMoney );
	BOOL PROCESS_DATA_SEND_208( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_RUNE(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2);
	BOOL PROCESS_DATA_SEND_209( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_210( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_211( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_212( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_213( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_214( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_215( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_216( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_217( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_218( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_219( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_220( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_221( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_222( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_223( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_224( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_225( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_226( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_227( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_228( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_229( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_230( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_231( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_232( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_233( int nIndex, int sIndex );
	BOOL PROCESS_DATA_SEND_234( int tValue );
	BOOL PROCESS_DATA_SEND_235( int tValue );
	BOOL PROCESS_DATA_SEND_236( void );
	BOOL PROCESS_DATA_SEND_237( void );
	BOOL PROCESS_DATA_SEND_238( void );
	BOOL PROCESS_DATA_SEND_239( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_240( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_241( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_242( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_243( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_244( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_245( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_246( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_247( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_248( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_249( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_250( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_251( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_252( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_253( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2 );
	BOOL PROCESS_DATA_SEND_254( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2 );
	BOOL PROCESS_DATA_SEND_255( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2 );
	BOOL PROCESS_DATA_SEND_256( int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2 );
	BOOL PROCESS_DATA_SEND_501( void );
	BOOL PROCESS_DATA_SEND_502( void );
	BOOL PROCESS_DATA_SEND_503( int a1, int a2 );
	BOOL PROCESS_DATA_SEND_504( int a1 );
	BOOL PROCESS_DATA_SEND_505( int a1 );
	BOOL PROCESS_DATA_SEND_333( int a1 );
	BOOL PROCESS_DATA_SEND_506( int a1 );
	BOOL PROCESS_DATA_SEND_507( float tLocation[3] );
	BOOL PROCESS_DATA_SEND_508( int a1 );
	BOOL PROCESS_DATA_SEND_509( void );
	BOOL PROCESS_DATA_SEND_510( int a1 );
	BOOL PROCESS_DATA_SEND_511( void );
	BOOL PROCESS_DATA_SEND_512( void );
	BOOL PROCESS_DATA_SEND_513( char tAvatarName[MAX_AVATAR_NAME_LENGTH] );
	BOOL PROCESS_DATA_SEND_514( char tAvatarName[MAX_AVATAR_NAME_LENGTH] );
	BOOL PROCESS_DATA_SEND_515( char tAvatarName[MAX_AVATAR_NAME_LENGTH] );
	BOOL PROCESS_DATA_SEND_516( char tAvatarName[MAX_AVATAR_NAME_LENGTH] );
	BOOL PROCESS_DATA_SEND_517( char tAvatarName[MAX_AVATAR_NAME_LENGTH] );
	BOOL PROCESS_DATA_SEND_518( char tAvatarName[MAX_AVATAR_NAME_LENGTH] );
	BOOL PROCESS_DATA_SEND_519( char tAvatarName[MAX_AVATAR_NAME_LENGTH] );
	BOOL PROCESS_DATA_SEND_520( int a1, int a2 );
	BOOL PROCESS_DATA_SEND_521( int a1 );
	BOOL PROCESS_DATA_SEND_522( int a1, int a2 );
	BOOL PROCESS_DATA_SEND_523( int a1, int a2 );
	BOOL PROCESS_DATA_SEND_524( int a1 );
	BOOL PROCESS_DATA_SEND_525( int a1 );
	BOOL PROCESS_DATA_SEND_526( void );
	BOOL PROCESS_DATA_SEND_527( int a1 );
	BOOL PROCESS_DATA_SEND_528( float tLocation[3] );
	BOOL PROCESS_DATA_SEND_529( int a1 );
	BOOL PROCESS_DATA_SEND_530( int a1 );
	BOOL PROCESS_DATA_SEND_599( int tDuelNo, char tAvatarName[MAX_AVATAR_NAME_LENGTH] );
	BOOL PROCESS_DATA_SEND_600( void );
	BOOL PROCESS_DATA_SEND_601( void );
	BOOL PROCESS_DATA_SEND_602( void );
	BOOL PROCESS_DATA_SEND_603( void );
	BOOL PROCESS_DATA_SEND_700( void );
	BOOL PROCESS_DATA_SEND_701( int tPage );

	void DemandGuildCreate( char tGuildName[MAX_GUILD_NAME_LENGTH] );
	void DemandGuildInfo( int tGuildInfoSort );
	void DemandGuildEnter( void );
	void DemandGuildNotice( char tGuildNotice[4][MAX_GUILD_NOTICE_LENGTH] );
	void DemandGuildLeave( void );
	void DemandGuildBreak( void );
	void DemandGuildExpand( void );
	void DemandGuildOut( char tAvatarName[MAX_AVATAR_NAME_LENGTH] );
	void DemandGuildRole( char tAvatarName[MAX_AVATAR_NAME_LENGTH], int tGuildRole );
	void DemandGuildCallName( char tAvatarName[MAX_AVATAR_NAME_LENGTH], char tCallName[MAX_CALL_NAME_LENGTH] );
	void DemandGuildMarkRegister( void );
	//void DemandGuildMarkEffectOn( void );
	void DemandGuildMarkEffectOff( void );
	void DemandGuildBuff( int tOnOff );
	void DemandGuildEntrust( void* a1, void* a2, int a3 );
	void DemandTribeStatInit( void );
	void DemandInsertTribeSubMaster( char tAvatarName[MAX_AVATAR_NAME_LENGTH] );
	void DemandDeleteTribeSubMaster( char tAvatarName[MAX_AVATAR_NAME_LENGTH] );
	void DemandMakeTribeWeapon( int tTribeWeaponSort );
	int ReturnCharacterFrameNum( char *tFileName );
	int ReturnMonsterFrameNum( char *tFileName );
	void ClearHoisundoName( int tZoneIndex );
	int ReturnHoisundoReward( int tZoneIndex );
};
extern PLAY* mPLAY;
