#pragma once

#define MAX_PRE_TRIBE                                               3
#define MAX_CLIENT_TRIBE                                            3
#define MAX_GIMAGE2D_UI_MAIN_NUM									4500
//#define MAX_GIMAGE2D_UI_ITEM_NUM									3300
#define MAX_GIMAGE2D_UI_ITEM_NUM									5000
#define MAX_GIMAGE2D_UI_ICON_NUM									760
#define MAX_GIMAGE2D_UI_SKILL_INFO_NUM								150
#define MAX_GIMAGE2D_UI_HELP_NUM								    999
#define MAX_GIMAGE2D_UI_BUFF_ICON_NUM								35
#define MAX_GIMAGE2D_UI_LOAD_NUM								    MAX_ZONE_NUMBER_NUM
#define MAX_PNG_UI_NUM          								    100
#define MAX_POPUP_ROW_ITEM         								    50

#define MAX_GSOBJECT_WEAPON_TYPE_NUM                                8
#define MAX_GMOTION_CHARACTER_MOTION_NUM                            150
#define MAX_GSOBJECT_NPC_SORT_NUM                                   66
#define MAX_GMOTION_NPC_MOTION_NUM                                  3
#define MAX_GSOBJECT_MONSTER_SORT_NUM                               300
#define MAX_GMOTION_MONSTER_MOTION_NUM                              21
#define MAX_GSOBJECT_PET_SORT_NUM                                   43
#define MAX_GSOBJECT_PET_GROWTH_NUM                                 6
#define MAX_GSOBJECT_PET_3D_NUM                                     1
#define MAX_GMOTION_PET_MOTION_NUM                                  2
#define MAX_PET_ADD_NUM                                             50
#define MAX_GSOBJECT_PET_ADD_SORT_NUM                               (MAX_GSOBJECT_PET_SORT_NUM+MAX_PET_ADD_NUM)

#define MAX_GSOBJECT_ANIMAL_SORT_NUM                                60
#define MAX_GMOTION_ANIMAL_MOTION_NUM                               3

#define MAX_GSOBJECT_GENDER_SORT_NUM                                2
#define MAX_GSOBJECT_ITEM_TYPE_NUM                                  6
#define MAX_GSOBJECT_ITEM_SORT_NUM                                  22
#define MAX_GSOBJECT_ENCHANT_NUM                                    9
#define MAX_GSOBJECT_HAIR_SORT_NUM                                  7
#define MAX_GSOBJECT_FACE_SORT_NUM                                  3
#define MAX_GSOBJECT_BODY_SORT_NUM                                  51
#define MAX_GSOBJECT_FOOT_SORT_NUM                                  51
#define MAX_GSOBJECT_WEAPON_SORT_NUM                                57
#define MAX_GSOBJECT_WARMODE_SORT_NUM                               6
#define MAX_GSOBJECT_COSTUME_SORT_NUM                               28
#define MAX_GSOBJECT_COSTUME2_SORT_NUM                              13
#define MAX_GSOBJECT_DECO1_SORT_NUM                                 20
#define MAX_GSOBJECT_DECO2_SORT_NUM                                 32
#define MAX_GSOBJECT_DECO3_SORT_NUM                                 19
#define MAX_GSOBJECT_DECO4_SORT_NUM                                 19
#define MAX_GSOBJECT_DECO_OLD_SORT_NUM                              20

#define MAX_GMOBJECT_CHARACTER_SORT_NUM                             508

#define MAX_CHAT_NUM                                                300
#ifdef USE_EMOTION
#define MAX_EMOTION_NUM                                             100
#define MAX_AVATAR_EMOTION_NUM                                      1000
#endif

#ifdef USE_GUILD_LOGO
#define MAX_GUILD_LOGO_FOLDER                                       17
#define MAX_GUILD_LOGO_PNG                                          200
#endif

typedef enum
{
	BTN_WCHAT_IDLE = 0,
	BTN_WCHAT_HOVER,
	BTN_WCHAT_CLICK,
	BTN_WCHAT_TEXT,
	BTN_TSTORE_IDLE,
	BTN_TSTORE_HOVER,
	BTN_TSTORE_CLICK,
	BTN_TSTORE_TEXT,
	UI_HALOMAX_ICON,
	UI_HALOMAX_TEXT,
	UI_PREMIUM_ICON,
	UI_PREMIUM_TEXT,
	UI_DTM_CRIT_ICON,
	UI_DTM_CRIT_TEXT,
	UI_DTM_DMG_ICON,
	UI_DTM_DMG_TEXT,
	UI_DTM_HP_ICON,
	UI_DTM_HP_TEXT,
	UI_POPUP_INFO,
	BTN_POPUP_IDLE,
	BTN_POPUP_HOVER,
	BTN_POPUP_CLICK,
	UI_CALENDER,
	BTN_CALENDER_IDLE,
	BTN_CALENDER_HOVER,
	BTN_CALENDER_CLICK,
	BTN_CALENDER_TEXT,
	BTN_STELLAR_IDLE,
	BTN_STELLAR_HOVER,
	BTN_STELLAR_CLICK,
	BTN_STELLAR_TEXT,
	UI_STELLAR,
	UI_FTRANSFER,
	BTN_DREWARD_IDLE,
	BTN_DREWARD_HOVER,
	BTN_DREWARD_CLICK,
	BTN_DREWARD_TEXT,
	UI_DREWARD,
	UI_CP_ADD_ICON,
	UI_CP_ADD_TEXT,
}
PNG_UI;

class FONTDATA
{
public:
	char mPath[MAX_PATH];
	int a;

	BOOL Init(void);
	void Free(void);
};


#define MAX_POINTER_NUM	9
class POINTER
{
public:
	int mDataIndex;
	HCURSOR mDATA[MAX_POINTER_NUM];
	int a;
	int bIsRenderSOjbect25;

	BOOL Init(void);
	void Free(void);
	void Set(int tDataIndex);
	void Set2(void);
};


#ifdef _USRDLL
#define THISS GIMAGE2D *This
#define THISC GIMAGE2D *This,
#endif
class GIMAGE2D
{
public:
	BOOL mCheckValidState;
	char mFileName[100];
	IMAGE_FOR_GXD mDATA;
	float mLastUsedTime;

	GIMAGE2D(void);
	~GIMAGE2D(void);

	capi void Init(THISC int tValue1, int tValue2, int tValue3);
	capi void Free(THISS);
	capi BOOL Load(THISS);

	capi void ProcessForMemory(THISC float tPresentTime, float tValidTimeLength);
	capi void Display(THISC int sX, int sY);
	capi void Display2(THISC int sX, int sY, float tScaleX, float tScaleY);
	capi BOOL CheckIn(THISC int sX, int sY, int mX, int mY);
	capi WORD GetXSize(THISS);
	capi WORD GetYSize(THISS);

	capi BOOL MyLoad(THISS);
	capi void DisplayPNG(THISC int sX, int sY);
	capi void DisplayPNG2(THISC int sX, int sY, float tScaleX, float tScaleY);
	capi BOOL MyCheckIn(THISC int sX, int sY, int mX, int mY);
	capi WORD GetMyXSize(THISS);
	capi WORD GetMyYSize(THISS);
	capi WORD GetPngXScreen(THISS);
	capi WORD GetPngYScreen(THISS);
	capi WORD GetXScreen(THISS);
	capi WORD GetYScreen(THISS);

};
#undef THISC
#undef THISS

class GMOBJECT
{
public:
	BOOL mCheckValidState;
	char mFileName[100];
	MOBJECT_FOR_GXD mDATA;
	float mLastUsedTime;
	CRITICAL_SECTION mLock;

	GMOBJECT(void);
	~GMOBJECT(void);

	void Init(int tValue01, int tValue02, int tValue03, int tValue04);
	void Free(void);
	BOOL Load(BOOL tLoadSort);

	void ProcessForMemory(float tPresentTime, float tValidTimeLength);
	MESHSIZE_FOR_GXD* GetMI(int tMeshIndex, float pFrame, BOOL tLoadSort);
	int GetTotalFrameNum(BOOL tLoadSort);
	BOOL GetBoundingInfo(float pFrame, float tL[3], float tA[3], MESHSIZE_FOR_GXD tMI[1], BOOL tLoadSort, float* tScale = NULL);
	void DisplayMObject(int tDrawSort, float pFrame, float tL[3], float tA[3], BOOL tLoadSort, float* tScale = NULL);
	void SetUsedTime(float tPresentTime);
};

class GMOTION
{
public:
	BOOL mCheckFrameNum;
	char mFileName[100];
	int mFrameNum;
	float mLastUsedTime;
	CRITICAL_SECTION mLock;
	TW2AddIn::MOTION2_FOR_GXD mDATA;
	BOOL mCheckValidState;
	BOOL mFastLoad;

	GMOTION(void);
	~GMOTION(void);

	void Init(int tValue01, int tValue02, int tValue03, int tValue04, int tValue05);
	void Free(void);
	BOOL Load(BOOL tLoadSort);

	void ProcessForMemory(float tPresentTime, float tValidTimeLength);
	int GetTotalFrameNum(BOOL tLoadSort);
	BOOL UseForSObject(BOOL tLoadSort);
	TW2AddIn::MOTION2_FOR_GXD* GetMotionPointer(BOOL tLoadSort);
	void SetUsedTime(float tPresentTime);
	BOOL IsFastLoadFile(void);
};

class GSOBJECT
{
public:
	BOOL mCheckValidState;
	char mFileName[100];
	TW2AddIn::SOBJECT2_FOR_GXD mDATA;
	float mLastUsedTime;
	CRITICAL_SECTION mLock;

	GSOBJECT(void);
	~GSOBJECT(void);
	void Init(int tValue01, int tValue02, int tValue03, int tValue04, int tValue05, int tValue06);
	void Free(void);
	BOOL Load(BOOL tLoadSort);
	void ProcessForMemory(float tPresentTime, float tValidTimeLength);
	void GetSObjectCoord(int tSkinIndex, float tCoord[3], float pFrame, float tL[3], float tYAngle, GMOTION* tMOTION, BOOL tLoadSort, float* tScale = NULL);
	void DisplaySObjectShadow(float pFrame, float tL[3], float tYAngle, float tHeightForCulling, void* tWorld, GMOTION* tMOTION, BOOL tLoadSort);
	void DisplaySObjectLowShadow(float pFrame, float tL[3], float tYAngle, float tHeightForCulling, void* tWorld, GMOTION* tMOTION, BOOL tLoadSort);
	void DisplaySObject(int tDrawSort, float pFrame, float tL[3], float tYAngle, float tHeightForCulling, GMOTION* tMOTION, BOOL tLoadSort, float* tScale = NULL);
	void DisplaySObjectForEffect(int tDrawSort, TW2AddIn::TEXTURE_FOR_GXD* tTEXTURE, float pFrame, float tL[3], float tYAngle, float tHeightForCulling, GMOTION* tMOTION, BOOL tLoadSort, float* tScale = NULL);
	void SetUsedTime(float tPresentTime);
};

class GSOBJECT_OLD
{
public:
	BOOL mCheckValidState;
	char mFileName[100];
	SOBJECT_FOR_GXD mDATA;
	float mLastUsedTime;
	CRITICAL_SECTION mLock;

	GSOBJECT_OLD(void);
	~GSOBJECT_OLD(void);

	void Init(int tValue01, int tValue02, int tValue03, int tValue04, int tValue05, int tValue06);
	void Free(void);
	BOOL Load(BOOL tLoadSort);

	void ProcessForMemory(float tPresentTime, float tValidTimeLength);
	void GetSObjectCoord(int tSkinIndex, float tReturnCoord[3], float pFrame, float tL[3], float tYAngle, GMOTION* tMOTION, BOOL tLoadSort, float* tScale = NULL);
	void DisplaySObjectShadow(float pFrame, float tCoord[3], float tYAngle, float tHeightForCulling, void* tWorld, GMOTION* tMOTION, BOOL tLoadSort);
	void DisplaySObject(int tDrawSort, float pFrame, float tCoord[3], float tYAngle, float tHeightForCulling, GMOTION* tMOTION, BOOL tLoadSort, float* tScale = NULL, int tEffectSort = 1);
	void DisplaySObjectForEffect(int tDrawSort, TEXTURE_FOR_GXD* tTEXTURE, float pFrame, float tL[3], float tYAngle, float tHeightForCulling, GMOTION* tMOTION, BOOL tLoadSort);
	void SetUsedTime(float tPresentTime);
};

class GSOBJECT3
{
public:
	BOOL mCheckValidState;
	char mFileName[100];
	SOBJECT3_FOR_GXD mDATA;
	float mLastUsedTime;
	char unk[12];
	CRITICAL_SECTION mLock;

	GSOBJECT3(void);
	~GSOBJECT3(void);
	void Init(int tValue01, int tValue02, int tValue03, int tValue04, int tValue05, int tValue06);
	void Free(void);
	BOOL Load(int tLoadSort);
	void ProcessForMemory(float tPresentTime, float tValidTimeLength);
	void DisplaySObject(int tDrawSort, float pFrame, float tCoord[3], float tYAngle, float tHeightForCulling, GMOTION* tMOTION, BOOL tLoadSort, float* tScale = NULL);
	//void DisplaySObject(int tDrawSort, float pFrame, float tL[3], float tYAngle, float tHeightForCulling, GMOTION* tMOTION, BOOL tLoadSort, float* tScale = NULL);
	void SetUsedTime(float tPresentTime);
};

class GPARTICLE
{
public:
	BOOL mCheckValidState;
	char mFileName[100];
	PSYSTEM_FOR_GXD mDATA;

	GPARTICLE(void);
	~GPARTICLE(void);

	void Init(int tValue01);
	void Free(void);
	BOOL Load(void);
	void InitParticles(POBJECT_FOR_GXD* tObj);
	void UpdateParticles(POBJECT_FOR_GXD* tObj, float dTime, float tCoord[3], float tCoord2[3]);
	void DisplayParticles(POBJECT_FOR_GXD* tObj);
	void FreeParticles(POBJECT_FOR_GXD* tObj);
};

#ifdef _USRDLL
#define THISS GSOUND *This
#define THISC GSOUND *This,
#endif
class GSOUND
{
public:
	BOOL mCheckValidState;
	char mFileName[100];
	SOUNDDATA_FOR_GXD mDATA;
	float mLastUsedTime;
	CRITICAL_SECTION mLock;

	GSOUND(void);
	~GSOUND(void);

	void Init(int tValue01, int tValue02, int tValue03, int tValue04, int tValue05);
	void Free();
	BOOL Load(BOOL tLoadSort);
	void ProcessForMemory(float tPresentTime, float tValidTimeLength);
	capi void Play(THISC BOOL tCheckLoop, int tVolumeSize, int tPan);
	void Play2();
	capi void Play3(THISC float tSourceLocation[3], float tPostCoord[3]);
	void Stop();
	void SetUsedTime(float tPresentTime);
	capi void PlayClick();
};
#undef THISC
#undef THISS

//STRUCTURE-[SOUNDINFO_FOR_GXD]
typedef struct
{
	int mIndex;
	//int m_iType;        // 0 - Circle, 1 - Rect.
	//int m_iVolume;      // 0 ~ 100.
	//float m_fInterval;
	//float m_fStartTime;
	float mCenter[3];
	float mRadius;
	//float m_fHalfWidth;
	//float m_fHalfDepth;
}
SOUNDINFO_FOR_GXD;

struct SOUNDINFO_FOR_PLAY {
	BOOL    m_bCheckPlaySound;
	float   m_fCurrentVolume;
	int     m_iType;
};

class WSOUND_FOR_GXD
{
public:
	int mSoundNum;
	SOUNDDATA_FOR_GXD* mSound;
	char* mSoundFileName;
	BOOL* mCheckPlaySound;
	int mSoundInfoNum;
	SOUNDINFO_FOR_GXD* mSoundInfo;

	WSOUND_FOR_GXD(void);
	~WSOUND_FOR_GXD(void);

	void Init(void);
	void Free(void);
	BOOL Load(char* tFileName);
	void Play(float tPostCoord[3], int tVolumeRatio);
};

struct CGSThread
{
	void* vftable;
	DWORD mID;
	bool bIsStart;
	HANDLE mHandle;
	DWORD* d;
};
struct GSThread
{
	void* vftable;
	DWORD mID;
	bool bIsStart;
	HANDLE mHandle;
	CGSThread gThread;
	char unk[8];
	int workNum;
	char sset[32];
	CRITICAL_SECTION mLock;
	bool mRunning;
	bool a;
	bool b;
	bool c;
};

class GWORLD
{
public:
	WORLD_FOR_GXD mWORLD;
	WORLD_FOR_GXD mRANGE1;
	WORLD_FOR_GXD mRANGE2;
	WORLD_FOR_GXD mRANGE3;
	SKY_FOR_GXD mSKY;
	IMAGE_FOR_GXD mMINIMAP[3];
	WSOUND_FOR_GXD mWSOUND;
	SOUNDDATA_FOR_GXD mBGM;

	GWORLD(void);
	~GWORLD(void);

	void Init(void);
	void Free(void);
	int GetRealDataNumberForWORLD(int tZoneNumber);
	int GetRealDataNumberForSky(int tZoneNumber);
	void Load(int tZoneNumber, int tStep);
	void ChangePresentMovingZone(int tMovingZoneSort);
};

class GDATA
{
public:
	MOTION_FOR_GXD mBlankMotion1;
	TW2AddIn::MOTION2_FOR_GXD mBlankMotion2;
	GIMAGE2D mUI_MAIN[MAX_GIMAGE2D_UI_MAIN_NUM];
	GIMAGE2D mUI_ITEM[MAX_GIMAGE2D_UI_ITEM_NUM];
	GIMAGE2D mUI_ICON[MAX_GIMAGE2D_UI_ICON_NUM];
	GIMAGE2D mUI_SKILLINFO[MAX_GIMAGE2D_UI_SKILL_INFO_NUM];
	GIMAGE2D mUI_HELP[MAX_GIMAGE2D_UI_HELP_NUM];
	GIMAGE2D mUI_BUFFICON[MAX_PRE_TRIBE][MAX_GIMAGE2D_UI_BUFF_ICON_NUM];
	GIMAGE2D mUI_LOAD[MAX_GIMAGE2D_UI_LOAD_NUM];
	GMOBJECT mMOB_001[3][2][508];
	GMOBJECT mMOB_002[3][2][508];
	GMOBJECT mMOB_003[3][2][35];
	GMOBJECT mMOB_004[320];
	GMOBJECT mMOB_005[249];
	GMOBJECT mMOB_WING[3][2][1000];
	GMOBJECT mMOB_STELLAR[15];
	GMOTION mCHARACTER_MOTION[3][3][MAX_GSOBJECT_WEAPON_TYPE_NUM][MAX_GMOTION_CHARACTER_MOTION_NUM];//1 >> [aPreviousTribe][aGender][aAction.aType][aAction.aSort]
	GMOTION mCHARACTER2_MOTION[3][3][MAX_GSOBJECT_WEAPON_TYPE_NUM][MAX_GMOTION_CHARACTER_MOTION_NUM];//2
	GMOTION mNPC_MOTION[66][3];//3
	GMOTION mMONSTER_MOTION[300][21];//4
	GMOTION mPET_MOTION[43][6][2];//5
	GMOTION mSYMBOL_MOTION[3][2];
	GMOTION nSYMBOL_MOTION[3][2];
	GMOTION mANIMAL_MOTION[MAX_GSOBJECT_ANIMAL_SORT_NUM][3];
	GSOBJECT mHAIR[3][2][7];//1
	GSOBJECT mFACE[3][2][3];//2
	GSOBJECT mBODY[3][2][51];//3
	GSOBJECT nBODY[3][2][51];//4
	GSOBJECT mBODY_GXCW[3][2][51];//3
	GSOBJECT nBODY_GXCW[3][2][51];//4
	GSOBJECT mFOOT[3][2][51];//5
	GSOBJECT nFOOT[3][2][51];//6
	GSOBJECT mFOOT_GXCW[3][2][51];//5
	GSOBJECT nFOOT_GXCW[3][2][51];//6
	GSOBJECT mWEAPON1[3][2][57];//7
	GSOBJECT mWEAPON2[3][2][57];//8
	GSOBJECT mWEAPON3[3][2][57];//9
	GSOBJECT mWEAPON1_GXCW[3][2][57];//7
	GSOBJECT mWEAPON2_GXCW[3][2][57];//8
	GSOBJECT mWEAPON3_GXCW[3][2][57];//9
	GSOBJECT mSYMBOL1[3][2][2];//10
	GSOBJECT nSYMBOL1[3][2][2];//11
	GSOBJECT mOBJCOORD[3][2][1];//12
	GSOBJECT mCAPE[3][2][15];//13
	GSOBJECT mGMHAT[3][2][1];//14
	GSOBJECT mFLAG[3][2][8];//15
	GSOBJECT nFLAG[3][2][8];//16
	GSOBJECT mSYMBOL2[3][2][2];//17
	GSOBJECT nSYMBOL2[3][2][2];//18
	GSOBJECT mWARMODE[3][2][6];//19
	GSOBJECT nWARMODE[3][2][6];//20
	GSOBJECT mNEWCAPE[3][2][4];//21
	GSOBJECT nNEWSYMBOL[3][2][1];//22
	GSOBJECT mNPC[66][1];//23
	GSOBJECT mMONSTER_HEAD[300][1];//24
	GSOBJECT mMONSTER_BODY[300][4];//25
	GSOBJECT mMONSTER_WEAPON[300][1];//26
	GSOBJECT mPET[43][6][1];//27
	GSOBJECT mDECO1[3][2][20];//28
	GSOBJECT mDECO2[3][2][65];//29
	GSOBJECT mDECO3[3][2][19];//30
	GSOBJECT mDECO4[3][2][19];//31
	GSOBJECT nDECO1[3][2][20];//32
	GSOBJECT nDECO2[3][2][65];//33
	GSOBJECT nDECO3[3][2][19];//34
	GSOBJECT nDECO4[3][2][19];//35
	GSOBJECT_OLD mDECO_OLD1[3][2][MAX_GSOBJECT_DECO_OLD_SORT_NUM];//35
	GSOBJECT_OLD mENCHANT[3][2][6][22][9];//36
	GSOBJECT nHAT[3][2][1];//37
	GSOBJECT mANIMAL[MAX_GSOBJECT_ANIMAL_SORT_NUM][1];//38
	GSOBJECT_OLD mANIMAL_OLD;//38
	GSOBJECT mCOSTUME[3][2][MAX_GSOBJECT_COSTUME_SORT_NUM];//39
	GSOBJECT mCOSTUME_F[3][2][MAX_GSOBJECT_COSTUME2_SORT_NUM];//40
	GSOBJECT nCOSTUME[3][2][MAX_GSOBJECT_COSTUME_SORT_NUM];//41
	GSOBJECT nCOSTUME_F[3][2][MAX_GSOBJECT_COSTUME2_SORT_NUM];//42
	GSOBJECT3 nGXCW_COSTUME[3][2][10];
	GPARTICLE mPARTICLE[52];
	GSOUND mSOUND_01[3][2][8][116];
	GSOUND mSOUND_02[3][2][8][116];
	GSOUND mSOUND_03[66][3];
	GSOUND mSOUND_04[291][21];
	GSOUND mSOUND_05[410];
	GSOUND mSOUND_06[3][2][4][12];
	GWORLD mZONE;
	GSThread mMobjectLoaderThread;
	GSThread mSoundLoaderThread;
	GSThread mMotionLoaderThread;
	GSThread mSobjectLoaderThread;
	GSThread mSobjectOldLoaderThread;
	DWORD unk_last;

	BOOL Init(void);
	void Free(void);
	void ProcessForMemory(float tPresentTime, float tValidTimeLength);
	BOOL CheckValidCharacterMotion(int tType, int tSort);
	GMOTION* ReturnCharacterMotion(int aPreviousTribe, int aGender, int aType, int aSort, int aLevel1, int aLevel2, int aAnimalNumber, int aAnimalAbsorb);
	GMOTION* ReturnNPCMotion(int tType, int tSort);
	GMOTION* ReturnMonsterMotion(int tType, int tSort);
	int ReturnCharacterMotionFrameNum(int aPreviousTribe, int aGender, int aType, int aSort, int aLevel1, int aLevel2, int aAnimalNumber, BOOL tLoadSort, int aAnimalAbsorb);
	int ReturnNPCMotionFrameNum(int tType, int tSort);
	int ReturnMonsterMotionFrameNum(int tType, int tSort);
	GSOUND* ReturnCharacterSound(int aPreviousTribe, int aGender, int aType, int aSort, int aLevel1, int aLevel2, int aAnimalNumber);
	GSOUND* ReturnNPCSound(int tType, int tSort);
	GSOUND* ReturnMonsterSound(int tType, int tSort);

	void DrawCostume(void* tAvatarObject, int tCostumeIndex, int tDrawSort, float tHeightForCulling, GMOTION* tMOTION, BOOL tLoadSort);
	void DrawPet(int tPet3DIndex, int tPetGrowthIndex, int tPetMotionNum, int tDrawSort, float pFrame, float tS[3], float tL[3], float tA, float tHeightForCulling, GMOTION* tMOTION, BOOL tLoadSort);
	GMOTION* GetPetMotion(int tPet3DIndex, int tPetGrowthIndex, int tPetMotionNum);

	void DrawAnimal(int tMount3DIndex, int tMountMotionNum, int tDrawSort, float pFrame, float tL[3], float tA, float tHeightForCulling, GMOTION* tMOTION, BOOL tLoadSort);
	GMOTION* GetAnimalMotion(int tMount3DIndex, int tMountMotionNum);
};

extern GDATA* mGDATA;


typedef struct {
	int cp;
	int money;
} CRAFT_REQ;

class MyCustom
{
public:

#ifdef USE_EMOTION
	GIMAGE2D mGIF[MAX_EMOTION_NUM];
	int mEmotionCode[MAX_CHAT_NUM];
	int mAvatarEmo[MAX_AVATAR_EMOTION_NUM];
	int mEmotionFrameNum[MAX_EMOTION_NUM];
	float mEmotionFrameDuration[MAX_EMOTION_NUM];
	int mEmotionPos[MAX_EMOTION_NUM];
	int GetEmotionFrame(int tTotalFrame, float tDuration);
#endif

#if defined(USE_ITEM_LINK_V2)
	ITEM_LINK_INFO myItemLink;
	ITEM_LINK_INFO cItemLink[MAX_CHAT_NUM];
	char cItemLinkOwner[MAX_CHAT_NUM][MAX_AVATAR_NAME_LENGTH];
	char invOwner[101];
#endif

#ifdef USE_GUILD_LOGO
	std::vector<std::string> mGuildPng;
	bool mClickGuildLogo;
	bool mOpenGuildLogo;
	int mChooseGuildLogo[3];//0=filename.png, 1=folder, 2=check folder
	GIMAGE2D mGuildLogo[MAX_GUILD_LOGO_FOLDER][MAX_GUILD_LOGO_PNG];
	GIMAGE2D mPreviewGuildLogo;
	char mOldGuildLogoName[100];
#endif

	GIMAGE2D mPNG_UI[MAX_PNG_UI_NUM];
	GIMAGE2D mPOPUI_ROW_1[MAX_POPUP_ROW_ITEM];
	GIMAGE2D mPOPUI_ROW_2[MAX_POPUP_ROW_ITEM];
	GIMAGE2D mPOPUI_ROW_3[MAX_POPUP_ROW_ITEM];

#ifdef USE_ADD_PET
	GSOBJECT mPET[MAX_PET_ADD_NUM][MAX_GSOBJECT_PET_GROWTH_NUM][MAX_GSOBJECT_PET_3D_NUM];
	GMOTION mPET_MOTION[MAX_PET_ADD_NUM][MAX_GSOBJECT_PET_GROWTH_NUM][MAX_GMOTION_PET_MOTION_NUM];
#endif


	BOOL mBasicActive;

#ifdef TOURNAMENT_REGISTER
	BOOL mTournamentBtn;
	GIMAGE2D mTournament[3];
#endif

	BOOL mSpecialShopBtn;

	CRAFT_REQ mCraft[100];

	MyCustom()
	{
#ifdef USE_GUILD_LOGO
		mClickGuildLogo = false;
		mOpenGuildLogo = false;
		mChooseGuildLogo[0] = -1;
		mChooseGuildLogo[1] = -1;
		mChooseGuildLogo[2] = -2;
		mOldGuildLogoName[0] = '\0';
#endif
		mBasicActive = TRUE;
	}


	float GetNewFrame(int tTotalFrame);

};
extern MyCustom my;
static const char* mGuildFolder[] = {
	"001", "002", "003", "004", "005", "006", "007", "008", "009", "010",
	"011", "012", "013", "014", "015", "016", "017"
};

static const char* gmCommandList[] = {
	"/notice",
	"/movezone",
	"/hide",
	"/show",
	"/exp",
	"/money",
	"/item",
	"/moncall",
	"/die",
	"/max",
	"/tribe",
	"/equip",
	"/unequip",
	"/find",
	"/call",
	"/move",
	"/nchat",
	"/ychat",
	"/kick",
	"/block",
	"/tribebank",
	"/level",
	"/message",
	"/editstr",
	"/editdex",
	"/editvit",
	"/editint",
	"/level2",
	"/useitem",
	"/delitem",
	"/monkill",
	"/movezonepos",
	"/movepos",
	"/pvpkill",
	"/319Battle",
	"/clear",
	"/str +",
	"/dex +",
	"/vit +",
	"/int +",
	"/hideui",
	"/showui",
	"/setpoint"
	"/ucall"
	"/ready",
	"/start",
	"/end",
	"/out",
	"/ffastart",
};
static const int gmCommandSize = ARRAYSIZE(gmCommandList);



extern int GetTotalFrameNum4(int mobID, BOOL tLoadSort);
extern void DisplayMObject4(int mobID, int tDrawSort, float pFrame, float tL[3], float tA[3], BOOL tLoadSort, float* fScale = NULL);
extern int GetTotalFrameNum5(int mobID, BOOL tLoadSort);
extern void DisplayMObject5(int mobID, int tDrawSort, float pFrame, float tL[3], float tA[3], BOOL tLoadSort, float* fScale = NULL);

