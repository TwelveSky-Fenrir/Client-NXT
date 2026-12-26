#include "H01_Platform.h"
#include "H07_GUI.h"
#include "Protocol/STRUCT.h"
#include "function.h"


#ifdef USE_WAR_POINT_SYSTEM
#include "WarPointSystem.h"
#endif

void Play_FreeObject(PLAY* self2)
{
    int i;

    for (i = 0; i < self2->MAX_AVATAR_OBJECT; ++i)
        self2->mAVATAR_OBJECT[i].Free();
    for (i = 0; i < self2->MAX_NPC_OBJECT; ++i)
        self2->mNPC_OBJECT[i].Free();
    for (i = 0; i < self2->MAX_MONSTER_OBJECT; ++i)
        self2->mMONSTER_OBJECT[i].Free();
    for (i = 0; i < self2->MAX_ITEM_OBJECT; ++i)
        self2->mITEM_OBJECT[i].Free();
    for (i = 0; i < self2->MAX_EFFECT_OBJECT; ++i)
        self2->mEFFECT_OBJECT[i].Free();
    for (i = 0; i < self2->MAX_DEPUTY_PSHOP; ++i)
        self2->mDEPUTY_PSHOP[i].Free();
}

void Play_PreInit(PLAY* self2)
{
    self2->mNorPlayFrame[0][0][0][0] = 14;
    self2->mNorPlayFrame[0][0][1][0] = 11;
    self2->mNorPlayFrame[0][0][1][1] = 36;
    self2->mNorPlayFrame[0][0][2][0] = 14;
    self2->mNorPlayFrame[0][0][2][1] = 36;
    self2->mNorPlayFrame[0][0][2][2] = 61;
    self2->mNorPlayFrame[0][1][0][0] = 11;
    self2->mNorPlayFrame[0][1][1][0] = 14;
    self2->mNorPlayFrame[0][1][1][1] = 29;
    self2->mNorPlayFrame[0][1][2][0] = 13;
    self2->mNorPlayFrame[0][1][2][1] = 38;
    self2->mNorPlayFrame[0][1][2][2] = 53;
    self2->mNorPlayFrame[0][2][0][0] = 9;
    self2->mNorPlayFrame[0][2][1][0] = 12;
    self2->mNorPlayFrame[0][2][1][1] = 30;
    self2->mNorPlayFrame[0][2][2][0] = 24;
    self2->mNorPlayFrame[0][2][2][1] = 37;
    self2->mNorPlayFrame[0][2][2][2] = 56;
    self2->mNorPlayFrame[0][3][0][0] = 13;
    self2->mNorPlayFrame[0][3][1][0] = 13;
    self2->mNorPlayFrame[0][3][1][1] = 37;
    self2->mNorPlayFrame[0][3][2][0] = 13;
    self2->mNorPlayFrame[0][3][2][1] = 37;
    self2->mNorPlayFrame[0][3][2][2] = 52;
    self2->mNorPlayFrame[1][0][0][0] = 11;
    self2->mNorPlayFrame[1][0][1][0] = 13;
    self2->mNorPlayFrame[1][0][1][1] = 30;
    self2->mNorPlayFrame[1][0][2][0] = 16;
    self2->mNorPlayFrame[1][0][2][1] = 35;
    self2->mNorPlayFrame[1][0][2][2] = 53;
    self2->mNorPlayFrame[1][1][0][0] = 17;
    self2->mNorPlayFrame[1][1][1][0] = 23;
    self2->mNorPlayFrame[1][1][1][1] = 38;
    self2->mNorPlayFrame[1][1][2][0] = 21;
    self2->mNorPlayFrame[1][1][2][1] = 29;
    self2->mNorPlayFrame[1][1][2][2] = 40;
    self2->mNorPlayFrame[1][2][0][0] = 12;
    self2->mNorPlayFrame[1][2][1][0] = 17;
    self2->mNorPlayFrame[1][2][1][1] = 28;
    self2->mNorPlayFrame[1][2][2][0] = 14;
    self2->mNorPlayFrame[1][2][2][1] = 27;
    self2->mNorPlayFrame[1][2][2][2] = 39;
    self2->mNorPlayFrame[1][3][0][0] = 10;
    self2->mNorPlayFrame[1][3][1][0] = 16;
    self2->mNorPlayFrame[1][3][1][1] = 26;
    self2->mNorPlayFrame[1][3][2][0] = 15;
    self2->mNorPlayFrame[1][3][2][1] = 24;
    self2->mNorPlayFrame[1][3][2][2] = 47;
    self2->mNorPlayFrame[2][0][0][0] = 9;
    self2->mNorPlayFrame[2][0][1][0] = 10;
    self2->mNorPlayFrame[2][0][1][1] = 33;
    self2->mNorPlayFrame[2][0][2][0] = 10;
    self2->mNorPlayFrame[2][0][2][1] = 33;
    self2->mNorPlayFrame[2][0][2][2] = 52;
    self2->mNorPlayFrame[2][1][0][0] = 17;
    self2->mNorPlayFrame[2][1][1][0] = 13;
    self2->mNorPlayFrame[2][1][1][1] = 24;
    self2->mNorPlayFrame[2][1][2][0] = 24;
    self2->mNorPlayFrame[2][1][2][1] = 38;
    self2->mNorPlayFrame[2][1][2][2] = 49;
    self2->mNorPlayFrame[2][2][0][0] = 14;
    self2->mNorPlayFrame[2][2][1][0] = 13;
    self2->mNorPlayFrame[2][2][1][1] = 33;
    self2->mNorPlayFrame[2][2][2][0] = 20;
    self2->mNorPlayFrame[2][2][2][1] = 37;
    self2->mNorPlayFrame[2][2][2][2] = 58;
    self2->mNorPlayFrame[2][3][0][0] = 13;
    self2->mNorPlayFrame[2][3][1][0] = 13;
    self2->mNorPlayFrame[2][3][1][1] = 30;
    self2->mNorPlayFrame[2][3][2][0] = 13;
    self2->mNorPlayFrame[2][3][2][1] = 31;
    self2->mNorPlayFrame[2][3][2][2] = 49;
    self2->mNorPlaySkill[0][0][0][0] = 1;
    self2->mNorPlaySkill[0][0][1][0] = 2;
    self2->mNorPlaySkill[0][0][1][1] = 3;
    self2->mNorPlaySkill[0][0][2][0] = 1;
    self2->mNorPlaySkill[0][0][2][1] = 2;
    self2->mNorPlaySkill[0][0][2][2] = 3;
    self2->mNorPlaySkill[0][1][0][0] = 2;
    self2->mNorPlaySkill[0][1][1][0] = 2;
    self2->mNorPlaySkill[0][1][1][1] = 3;
    self2->mNorPlaySkill[0][1][2][0] = 1;
    self2->mNorPlaySkill[0][1][2][1] = 2;
    self2->mNorPlaySkill[0][1][2][2] = 3;
    self2->mNorPlaySkill[0][2][0][0] = 3;
    self2->mNorPlaySkill[0][2][1][0] = 2;
    self2->mNorPlaySkill[0][2][1][1] = 3;
    self2->mNorPlaySkill[0][2][2][0] = 1;
    self2->mNorPlaySkill[0][2][2][1] = 2;
    self2->mNorPlaySkill[0][2][2][2] = 3;
    self2->mNorPlaySkill[0][3][0][0] = 1;
    self2->mNorPlaySkill[0][3][1][0] = 1;
    self2->mNorPlaySkill[0][3][1][1] = 2;
    self2->mNorPlaySkill[0][3][2][0] = 1;
    self2->mNorPlaySkill[0][3][2][1] = 2;
    self2->mNorPlaySkill[0][3][2][2] = 3;
    self2->mNorPlaySkill[1][0][0][0] = 1;
    self2->mNorPlaySkill[1][0][1][0] = 3;
    self2->mNorPlaySkill[1][0][1][1] = 2;
    self2->mNorPlaySkill[1][0][2][0] = 3;
    self2->mNorPlaySkill[1][0][2][1] = 1;
    self2->mNorPlaySkill[1][0][2][2] = 2;
    self2->mNorPlaySkill[1][1][0][0] = 1;
    self2->mNorPlaySkill[1][1][1][0] = 1;
    self2->mNorPlaySkill[1][1][1][1] = 2;
    self2->mNorPlaySkill[1][1][2][0] = 1;
    self2->mNorPlaySkill[1][1][2][1] = 2;
    self2->mNorPlaySkill[1][1][2][2] = 3;
    self2->mNorPlaySkill[1][2][0][0] = 1;
    self2->mNorPlaySkill[1][2][1][0] = 2;
    self2->mNorPlaySkill[1][2][1][1] = 3;
    self2->mNorPlaySkill[1][2][2][0] = 3;
    self2->mNorPlaySkill[1][2][2][1] = 2;
    self2->mNorPlaySkill[1][2][2][2] = 1;
    self2->mNorPlaySkill[1][3][0][0] = 1;
    self2->mNorPlaySkill[1][3][1][0] = 1;
    self2->mNorPlaySkill[1][3][1][1] = 3;
    self2->mNorPlaySkill[1][3][2][0] = 2;
    self2->mNorPlaySkill[1][3][2][1] = 3;
    self2->mNorPlaySkill[1][3][2][2] = 1;
    self2->mNorPlaySkill[2][0][0][0] = 1;
    self2->mNorPlaySkill[2][0][1][0] = 1;
    self2->mNorPlaySkill[2][0][1][1] = 2;
    self2->mNorPlaySkill[2][0][2][0] = 1;
    self2->mNorPlaySkill[2][0][2][1] = 2;
    self2->mNorPlaySkill[2][0][2][2] = 3;
    self2->mNorPlaySkill[2][1][0][0] = 2;
    self2->mNorPlaySkill[2][1][1][0] = 1;
    self2->mNorPlaySkill[2][1][1][1] = 2;
    self2->mNorPlaySkill[2][1][2][0] = 2;
    self2->mNorPlaySkill[2][1][2][1] = 1;
    self2->mNorPlaySkill[2][1][2][2] = 3;
    self2->mNorPlaySkill[2][2][0][0] = 3;
    self2->mNorPlaySkill[2][2][1][0] = 3;
    self2->mNorPlaySkill[2][2][1][1] = 1;
    self2->mNorPlaySkill[2][2][2][0] = 2;
    self2->mNorPlaySkill[2][2][2][1] = 3;
    self2->mNorPlaySkill[2][2][2][2] = 1;
    self2->mNorPlaySkill[2][3][0][0] = 2;
    self2->mNorPlaySkill[2][3][1][0] = 2;
    self2->mNorPlaySkill[2][3][1][1] = 1;
    self2->mNorPlaySkill[2][3][2][0] = 3;
    self2->mNorPlaySkill[2][3][2][1] = 2;
    self2->mNorPlaySkill[2][3][2][2] = 1;
    self2->mAniPlayFrame[0][0][0][0] = 16;
    self2->mAniPlayFrame[0][0][1][0] = 16;
    self2->mAniPlayFrame[0][0][1][1] = 41;
    self2->mAniPlayFrame[0][0][2][0] = 16;
    self2->mAniPlayFrame[0][0][2][1] = 41;
    self2->mAniPlayFrame[0][0][2][2] = 66;
    self2->mAniPlayFrame[0][1][0][0] = 13;
    self2->mAniPlayFrame[0][1][1][0] = 13;
    self2->mAniPlayFrame[0][1][1][1] = 38;
    self2->mAniPlayFrame[0][1][2][0] = 13;
    self2->mAniPlayFrame[0][1][2][1] = 38;
    self2->mAniPlayFrame[0][1][2][2] = 63;
    self2->mAniPlayFrame[0][2][0][0] = 15;
    self2->mAniPlayFrame[0][2][1][0] = 15;
    self2->mAniPlayFrame[0][2][1][1] = 42;
    self2->mAniPlayFrame[0][2][2][0] = 15;
    self2->mAniPlayFrame[0][2][2][1] = 42;
    self2->mAniPlayFrame[0][2][2][2] = 69;
    self2->mAniPlayFrame[0][3][0][0] = 13;
    self2->mAniPlayFrame[0][3][1][0] = 13;
    self2->mAniPlayFrame[0][3][1][1] = 36;
    self2->mAniPlayFrame[0][3][2][0] = 13;
    self2->mAniPlayFrame[0][3][2][1] = 36;
    self2->mAniPlayFrame[0][3][2][2] = 59;
    self2->mAniPlayFrame[1][0][0][0] = 13;
    self2->mAniPlayFrame[1][0][1][0] = 13;
    self2->mAniPlayFrame[1][0][1][1] = 37;
    self2->mAniPlayFrame[1][0][2][0] = 13;
    self2->mAniPlayFrame[1][0][2][1] = 37;
    self2->mAniPlayFrame[1][0][2][2] = 62;
    self2->mAniPlayFrame[1][1][0][0] = 14;
    self2->mAniPlayFrame[1][1][1][0] = 14;
    self2->mAniPlayFrame[1][1][1][1] = 40;
    self2->mAniPlayFrame[1][1][2][0] = 14;
    self2->mAniPlayFrame[1][1][2][1] = 40;
    self2->mAniPlayFrame[1][1][2][2] = 67;
    self2->mAniPlayFrame[1][2][0][0] = 13;
    self2->mAniPlayFrame[1][2][1][0] = 13;
    self2->mAniPlayFrame[1][2][1][1] = 37;
    self2->mAniPlayFrame[1][2][2][0] = 13;
    self2->mAniPlayFrame[1][2][2][1] = 37;
    self2->mAniPlayFrame[1][2][2][2] = 62;
    self2->mAniPlayFrame[1][3][0][0] = 12;
    self2->mAniPlayFrame[1][3][1][0] = 12;
    self2->mAniPlayFrame[1][3][1][1] = 34;
    self2->mAniPlayFrame[1][3][2][0] = 12;
    self2->mAniPlayFrame[1][3][2][1] = 34;
    self2->mAniPlayFrame[1][3][2][2] = 57;
    self2->mAniPlayFrame[2][0][0][0] = 14;
    self2->mAniPlayFrame[2][0][1][0] = 14;
    self2->mAniPlayFrame[2][0][1][1] = 38;
    self2->mAniPlayFrame[2][0][2][0] = 14;
    self2->mAniPlayFrame[2][0][2][1] = 38;
    self2->mAniPlayFrame[2][0][2][2] = 63;
    self2->mAniPlayFrame[2][1][0][0] = 17;
    self2->mAniPlayFrame[2][1][1][0] = 17;
    self2->mAniPlayFrame[2][1][1][1] = 41;
    self2->mAniPlayFrame[2][1][2][0] = 17;
    self2->mAniPlayFrame[2][1][2][1] = 41;
    self2->mAniPlayFrame[2][1][2][2] = 66;
    self2->mAniPlayFrame[2][2][0][0] = 20;
    self2->mAniPlayFrame[2][2][1][0] = 20;
    self2->mAniPlayFrame[2][2][1][1] = 46;
    self2->mAniPlayFrame[2][2][2][0] = 20;
    self2->mAniPlayFrame[2][2][2][1] = 46;
    self2->mAniPlayFrame[2][2][2][2] = 73;
    self2->mAniPlayFrame[2][3][0][0] = 15;
    self2->mAniPlayFrame[2][3][1][0] = 15;
    self2->mAniPlayFrame[2][3][1][1] = 37;
    self2->mAniPlayFrame[2][3][2][0] = 15;
    self2->mAniPlayFrame[2][3][2][1] = 37;
    self2->mAniPlayFrame[2][3][2][2] = 60;
    self2->mAniPlaySkill[0][0][0][0] = 2;
    self2->mAniPlaySkill[0][0][1][0] = 2;
    self2->mAniPlaySkill[0][0][1][1] = 2;
    self2->mAniPlaySkill[0][0][2][0] = 2;
    self2->mAniPlaySkill[0][0][2][1] = 2;
    self2->mAniPlaySkill[0][0][2][2] = 2;
    self2->mAniPlaySkill[0][1][0][0] = 2;
    self2->mAniPlaySkill[0][1][1][0] = 2;
    self2->mAniPlaySkill[0][1][1][1] = 2;
    self2->mAniPlaySkill[0][1][2][0] = 2;
    self2->mAniPlaySkill[0][1][2][1] = 2;
    self2->mAniPlaySkill[0][1][2][2] = 2;
    self2->mAniPlaySkill[0][2][0][0] = 2;
    self2->mAniPlaySkill[0][2][1][0] = 2;
    self2->mAniPlaySkill[0][2][1][1] = 2;
    self2->mAniPlaySkill[0][2][2][0] = 2;
    self2->mAniPlaySkill[0][2][2][1] = 2;
    self2->mAniPlaySkill[0][2][2][2] = 2;
    self2->mAniPlaySkill[0][3][0][0] = 2;
    self2->mAniPlaySkill[0][3][1][0] = 2;
    self2->mAniPlaySkill[0][3][1][1] = 2;
    self2->mAniPlaySkill[0][3][2][0] = 2;
    self2->mAniPlaySkill[0][3][2][1] = 2;
    self2->mAniPlaySkill[0][3][2][2] = 2;
    self2->mAniPlaySkill[1][0][0][0] = 2;
    self2->mAniPlaySkill[1][0][1][0] = 2;
    self2->mAniPlaySkill[1][0][1][1] = 2;
    self2->mAniPlaySkill[1][0][2][0] = 2;
    self2->mAniPlaySkill[1][0][2][1] = 2;
    self2->mAniPlaySkill[1][0][2][2] = 2;
    self2->mAniPlaySkill[1][1][0][0] = 2;
    self2->mAniPlaySkill[1][1][1][0] = 2;
    self2->mAniPlaySkill[1][1][1][1] = 2;
    self2->mAniPlaySkill[1][1][2][0] = 2;
    self2->mAniPlaySkill[1][1][2][1] = 2;
    self2->mAniPlaySkill[1][1][2][2] = 2;
    self2->mAniPlaySkill[1][2][0][0] = 2;
    self2->mAniPlaySkill[1][2][1][0] = 2;
    self2->mAniPlaySkill[1][2][1][1] = 2;
    self2->mAniPlaySkill[1][2][2][0] = 2;
    self2->mAniPlaySkill[1][2][2][1] = 2;
    self2->mAniPlaySkill[1][2][2][2] = 2;
    self2->mAniPlaySkill[1][3][0][0] = 2;
    self2->mAniPlaySkill[1][3][1][0] = 2;
    self2->mAniPlaySkill[1][3][1][1] = 2;
    self2->mAniPlaySkill[1][3][2][0] = 2;
    self2->mAniPlaySkill[1][3][2][1] = 2;
    self2->mAniPlaySkill[1][3][2][2] = 2;
    self2->mAniPlaySkill[2][0][0][0] = 2;
    self2->mAniPlaySkill[2][0][1][0] = 2;
    self2->mAniPlaySkill[2][0][1][1] = 2;
    self2->mAniPlaySkill[2][0][2][0] = 2;
    self2->mAniPlaySkill[2][0][2][1] = 2;
    self2->mAniPlaySkill[2][0][2][2] = 2;
    self2->mAniPlaySkill[2][1][0][0] = 2;
    self2->mAniPlaySkill[2][1][1][0] = 2;
    self2->mAniPlaySkill[2][1][1][1] = 2;
    self2->mAniPlaySkill[2][1][2][0] = 2;
    self2->mAniPlaySkill[2][1][2][1] = 2;
    self2->mAniPlaySkill[2][1][2][2] = 2;
    self2->mAniPlaySkill[2][2][0][0] = 2;
    self2->mAniPlaySkill[2][2][1][0] = 2;
    self2->mAniPlaySkill[2][2][1][1] = 2;
    self2->mAniPlaySkill[2][2][2][0] = 2;
    self2->mAniPlaySkill[2][2][2][1] = 2;
    self2->mAniPlaySkill[2][2][2][2] = 2;
    self2->mAniPlaySkill[2][3][0][0] = 2;
    self2->mAniPlaySkill[2][3][1][0] = 2;
    self2->mAniPlaySkill[2][3][1][1] = 2;
    self2->mAniPlaySkill[2][3][2][0] = 2;
    self2->mAniPlaySkill[2][3][2][1] = 2;
    self2->mAniPlaySkill[2][3][2][2] = 2;
    for (int n = 0; n < MAX_ZONE_NUMBER_NUM; n++)
        self2->mConnectedUser[n + 1] = 0;
}

PLAY::PLAY( void )
{
    InitializeCriticalSection( &mLock );
}

PLAY::~PLAY( void )
{
    DeleteCriticalSection( &mLock );
}

BOOL PLAY::Init(void)
{
    Play_PreInit(this);

    int index01;

    MAX_AVATAR_OBJECT = DEF_MAX_AVATAR_OBJECT;
    MAX_NPC_OBJECT = DEF_MAX_NPC_OBJECT;
    MAX_MONSTER_OBJECT = DEF_MAX_MONSTER_OBJECT;
    MAX_ITEM_OBJECT = DEF_MAX_ITEM_OBJECT;
    MAX_EFFECT_OBJECT = DEF_MAX_EFFECT_OBJECT;
    MAX_DEPUTY_PSHOP = DEF_MAX_DEPUTY_PSHOP;

    for (index01 = 0; index01 < MAX_AVATAR_OBJECT; index01++)
        mAVATAR_OBJECT[index01].Init();

    for (index01 = 0; index01 < MAX_NPC_OBJECT; index01++)
        mNPC_OBJECT[index01].Init();

    for (index01 = 0; index01 < MAX_MONSTER_OBJECT; index01++)
        mMONSTER_OBJECT[index01].Init();

    for (index01 = 0; index01 < MAX_ITEM_OBJECT; index01++)
        mITEM_OBJECT[index01].Init();

    for (index01 = 0; index01 < MAX_EFFECT_OBJECT; index01++)
        mEFFECT_OBJECT[index01].Init();

    for (index01 = 0; index01 < MAX_DEPUTY_PSHOP; index01++)
        mDEPUTY_PSHOP[index01].Init();

    return 1;
}

void PLAY::Free(void)
{
    int index01;

    for (index01 = 0; index01 < MAX_EFFECT_OBJECT; index01++)
        mEFFECT_OBJECT[index01].Free();

    for (index01 = 0; index01 < MAX_ITEM_OBJECT; index01++)
        mITEM_OBJECT[index01].Free();

    for (index01 = 0; index01 < MAX_MONSTER_OBJECT; index01++)
        mMONSTER_OBJECT[index01].Free();

    for (index01 = 0; index01 < MAX_NPC_OBJECT; index01++)
        mNPC_OBJECT[index01].Free();

    for (index01 = 0; index01 < MAX_AVATAR_OBJECT; index01++)
        mAVATAR_OBJECT[index01].Free();

    for (index01 = 0; index01 < MAX_DEPUTY_PSHOP; index01++)
        mDEPUTY_PSHOP[index01].Free();
}

void PLAY::InitForEnterZone(void)
{
    int i;

    for (i = 0; i < mZONENPCINFO[0].mDATA[mMYINFO->mPresentZoneNumber - 1].mTotalNPCNum; ++i)
    {
        mNPC_OBJECT[i].nInfo = mNPC->Search(mZONENPCINFO[0].mDATA[mMYINFO->mPresentZoneNumber - 1].mNPCNumber[i]);
        if (mNPC_OBJECT[i].nInfo)
        {
            mNPC_OBJECT[i].mCheckValidState = 1;
            mNPC_OBJECT[i].nAction.aSort = 0;
            mNPC_OBJECT[i].nAction.aFrame = 0.0f;
            mNPC_OBJECT[i].nAction.aLocation[0] = mZONENPCINFO[0].mDATA[mMYINFO->mPresentZoneNumber - 1].mNPCCoord[i][0];
            mNPC_OBJECT[i].nAction.aLocation[1] = mZONENPCINFO[0].mDATA[mMYINFO->mPresentZoneNumber - 1].mNPCCoord[i][1];
            mNPC_OBJECT[i].nAction.aLocation[2] = mZONENPCINFO[0].mDATA[mMYINFO->mPresentZoneNumber - 1].mNPCCoord[i][2];
            mNPC_OBJECT[i].nAction.aFront = mZONENPCINFO[0].mDATA[mMYINFO->mPresentZoneNumber - 1].mNPCAngle[i];
            mNPC_OBJECT[i].nFront = mNPC_OBJECT[i].nAction.aFront;
        }
    }
}

char* PLAY::ReturnTribeName(int tTribe)
{
    char* result;

    switch (tTribe)
    {
    case 0:
        result = mMESSAGE->Return(75);
        break;
    case 1:
        result = mMESSAGE->Return(76);
        break;
    case 2:
        result = mMESSAGE->Return(77);
        break;
    case 3:
        result = mMESSAGE->Return(78);
        break;
    default:
        result = aEmptyChar;
        break;
    }
    return result;
}

int PLAY::ReturnTribeRole(char tAvatarName[MAX_AVATAR_NAME_LENGTH], int tTribe)
{
    int i;

    if (!strcmp(tAvatarName, mTribeInfo.mTribeMaster[tTribe]))
        return 1;
    for (i = 0; i < MAX_TRIBE_SUBMASTER_NUM; ++i)
    {
        if (!strcmp(tAvatarName, mTribeInfo.mTribeSubMaster[tTribe][i]))
            return 2;
    }
    return 0;
}

int PLAY::ReturnTribeSubMasterNum(int tTribe)
{
    int index01;
    int index02;

    index02 = 0;
    for (index01 = 0; index01 < MAX_TRIBE_SUBMASTER_NUM; ++index01)
    {
        if (strcmp(mTribeInfo.mTribeSubMaster[tTribe][index01], aEmptyChar))
            ++index02;
    }
    return index02;
}

int PLAY::ReturnAllianceTribe (int tTribe )
{
    return ::ReturnAllianceTribe( &mWorldInfo, tTribe );
}

int PLAY::ReturnTribePoint( int tTribe )
{
    return ::ReturnTribePoint( &mWorldInfo, tTribe );
}

int PLAY::ReturnTribePointWithAlliance( int tTribe )
{
    return ::ReturnTribePointWithAlliance( &mWorldInfo, tTribe );
}

int PLAY::CheckPossibleChangeToTribe4( int tTribe )
{
    return ::CheckPossibleChangeToTribe4( &mWorldInfo, tTribe );
}

int PLAY::CheckPossibleReturnToTribe4( int tTribe )
{
    return ::CheckPossibleReturnToTribe4( &mWorldInfo, tTribe );
}

BOOL PLAY::CheckSmallTribeForAdvantage( int tTribe )
{
    return ::CheckSmallTribeForAdvantage( &mWorldInfo, tTribe );
}

int PLAY::ReturnBigTribe( void )
{
    return ::ReturnBigTribe( &mWorldInfo );
}

int PLAY::ReturnSmallTribe( void )
{
    return ::ReturnSmallTribe( &mWorldInfo );
}

int PLAY::ReturnSymbolNum( int tTribe )
{
    return ::ReturnSymbolNum( &mWorldInfo, tTribe );
}

int PLAY::ReturnSymbolNumNoMon( int tTribe )
{
    return ::ReturnSymbolNumNoMon( &mWorldInfo, tTribe );
}

int PLAY::ReturnSymbolDamageUp(int tTribe)
{
    int result;
    int v4;
    int v5;
    int v6;
    int v7;
    int v8;
    int v9;
    int v10;
    int v11;

    v4 = ReturnAllianceTribe(0);
    v8 = 0;
    if (!mWorldInfo.mTribeSymbol[0] || mWorldInfo.mTribeSymbol[0] == v4)
    {
        if (!mWorldInfo.mTribeSymbol[1] || mWorldInfo.mTribeSymbol[1] == v4)
            v8 = 500;
        if (!mWorldInfo.mTribeSymbol[2] || mWorldInfo.mTribeSymbol[2] == v4)
            v8 += 500;
        if (!mWorldInfo.mTribeSymbol[3] || mWorldInfo.mTribeSymbol[3] == v4)
            v8 += 500;
        if (mWorldInfo.mMonsterSymbol)
        {
            if (v4 != -1 && mWorldInfo.mMonsterSymbol == v4)
                v8 += 500;
        }
        else
        {
            v8 += 500;
        }
        if (!v8 && CheckSmallTribeForAdvantage(0))
            v8 = 500;
    }
    v5 = ReturnAllianceTribe(1);
    v9 = 0;
    if (mWorldInfo.mTribeSymbol[1] == 1 || mWorldInfo.mTribeSymbol[1] == v5)
    {
        if (mWorldInfo.mTribeSymbol[0] == 1 || mWorldInfo.mTribeSymbol[0] == v5)
            v9 = 500;
        if (mWorldInfo.mTribeSymbol[2] == 1 || mWorldInfo.mTribeSymbol[2] == v5)
            v9 += 500;
        if (mWorldInfo.mTribeSymbol[3] == 1 || mWorldInfo.mTribeSymbol[3] == v5)
            v9 += 500;
        if (mWorldInfo.mMonsterSymbol == 1)
        {
            v9 += 500;
        }
        else if (v5 != -1 && mWorldInfo.mMonsterSymbol == v5)
        {
            v9 += 500;
        }
        if (!v9 && CheckSmallTribeForAdvantage(1))
            v9 = 500;
    }
    v6 = ReturnAllianceTribe(2);
    v10 = 0;
    if (mWorldInfo.mTribeSymbol[2] == 2 || mWorldInfo.mTribeSymbol[2] == v6)
    {
        if (mWorldInfo.mTribeSymbol[0] == 2 || mWorldInfo.mTribeSymbol[0] == v6)
            v10 = 500;
        if (mWorldInfo.mTribeSymbol[1] == 2 || mWorldInfo.mTribeSymbol[1] == v6)
            v10 += 500;
        if (mWorldInfo.mTribeSymbol[3] == 2 || mWorldInfo.mTribeSymbol[3] == v6)
            v10 += 500;
        if (mWorldInfo.mMonsterSymbol == 2)
        {
            v10 += 500;
        }
        else if (v6 != -1 && mWorldInfo.mMonsterSymbol == v6)
        {
            v10 += 500;
        }
        if (!v10 && CheckSmallTribeForAdvantage(2))
            v10 = 500;
    }
    v7 = ReturnAllianceTribe(3);
    v11 = 0;
    if (mWorldInfo.mTribeSymbol[3] == 3 || mWorldInfo.mTribeSymbol[3] == v7)
    {
        if (mWorldInfo.mTribeSymbol[0] == 3 || mWorldInfo.mTribeSymbol[0] == v7)
            v11 = 500;
        if (mWorldInfo.mTribeSymbol[1] == 3 || mWorldInfo.mTribeSymbol[1] == v7)
            v11 += 500;
        if (mWorldInfo.mTribeSymbol[2] == 3 || mWorldInfo.mTribeSymbol[2] == v7)
            v11 += 500;
        if (mWorldInfo.mMonsterSymbol == 3)
        {
            v11 += 500;
        }
        else if (v7 != -1 && mWorldInfo.mMonsterSymbol == v7)
        {
            v11 += 500;
        }
        if (!v11 && CheckSmallTribeForAdvantage(3))
            v11 = 500;
    }
    switch (tTribe)
    {
    case 0:
        result = v8;
        break;
    case 1:
        result = v9;
        break;
    case 2:
        result = v10;
        break;
    case 3:
        result = v11;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

int PLAY::ReturnSymbolDamageDown(int tTribe)
{
    int result;
    int v4;
    int v5;
    int v6;
    int v7;
    int v8;
    int v9;
    int v10;
    int v11;

    v8 = ReturnAllianceTribe(0);
    v4 = 0;
    if (mWorldInfo.mTribeSymbol[0] && mWorldInfo.mTribeSymbol[0] != v8)
        v4 = -20;
    v9 = ReturnAllianceTribe(1);
    v5 = 0;
    if (mWorldInfo.mTribeSymbol[1] != 1 && mWorldInfo.mTribeSymbol[1] != v9)
        v5 = -20;
    v10 = ReturnAllianceTribe(2);
    v6 = 0;
    if (mWorldInfo.mTribeSymbol[2] != 2 && mWorldInfo.mTribeSymbol[2] != v10)
        v6 = -20;
    v11 = ReturnAllianceTribe(3);
    v7 = 0;
    if (mWorldInfo.mTribeSymbol[3] != 3 && mWorldInfo.mTribeSymbol[3] != v11)
        v7 = -20;
    switch (tTribe)
    {
    case 0:
        result = v4;
        break;
    case 1:
        result = v5;
        break;
    case 2:
        result = v6;
        break;
    case 3:
        result = v7;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

BOOL PLAY::CheckPossibleTribeAttack( int tTribe, int tBattleTeam, char tGuildName[MAX_GUILD_NAME_LENGTH] )
{
    int v5;

    v5 = mZONEMAININFO->ReturnZoneTribeInfo2(mMYINFO->mPresentZoneNumber);
    switch (v5)
    {
    case 0:
        return 0;
    case 1:
        switch (mMYINFO->mPresentZoneNumber)
        {
        case 291:
        case 138:
        case 139:
        case 165:
        case 166:
            if (!strcmp(mMYINFO->mUseAvatar.aGuildName, tGuildName))
                return 0;
            break;
        case 324:
            if (mAVATAR_OBJECT[0].mDATA.aBattleTeam == tBattleTeam)
                return 0;
            break;
        case 270:
        case 271:
        case 272:
        case 273:
        case 274:
            if (mAVATAR_OBJECT[0].mDATA.aBattleTeam == tBattleTeam)
                return 0;
            break;
        case 54:
            if (tTribe == mMYINFO->mUseAvatar.aTribe)
                return 0;
            break;
        case FFAMAPNUM:
        {
            if (mWorldInfo.mZoneFFATypeState != 3)
                return 0;
            else
                return 1;
        }
        break;
        case 344: return 0;

        default:
            if (tTribe == mMYINFO->mUseAvatar.aTribe || tTribe == ReturnAllianceTribe(mMYINFO->mUseAvatar.aTribe))
                return 0;
            break;
        }
        break;
    case 2:
        if (tTribe == mMYINFO->mUseAvatar.aTribe)
            return 0;
        break;
    default:
        return 0;
    }
    return 1;
}

BOOL PLAY::CheckPossibleChangeAction(void)
{
    switch (mAVATAR_OBJECT[0].mDATA.aAction.aSort)
    {
    case 1:
    case 2:
    case 5:
    case 6:
    case 7:
    case 14:
    case 15:
    case 31:
    case 32:
    case 40:
    case 64:
        return TRUE;
    }
    return FALSE;
}

BOOL PLAY::CheckPossibleAvatarTarget(int tSort)
{
    return tSort != 12;
}

BOOL PLAY::CheckPossibleMonsterTarget(int tSort)
{
    return tSort != 12 && tSort != 19;
}

BOOL PLAY::CheckGAttackFrame(int aPreviousTribe, int aType, int aSort, float aFrame, int* tSkillIndex, int aAnimalNumber)
{
    int v8; // [esp+1Ch] [ebp-8h]
    int v9; // [esp+1Ch] [ebp-8h]
    int j; // [esp+20h] [ebp-4h]
    int i; // [esp+20h] [ebp-4h]

    if (aAnimalNumber)
    {
        v9 = 0;
        if (aSort)
        {
            if (aSort == 1)
            {
                v9 = 2;
            }
            else if (aSort == 2)
            {
                v9 = 3;
            }
        }
        else
        {
            v9 = 1;
        }
        for (i = 0; i < v9; ++i)
        {
            if (aFrame >= (mAniPlayFrame[aPreviousTribe][aType][aSort][i] - 1) && aFrame <= (mAniPlayFrame[aPreviousTribe][aType][aSort][i] + 1))
            {
                *tSkillIndex = mAniPlaySkill[aPreviousTribe][aType][aSort][i];
                return 1;
            }
        }
    }
    else
    {
        v8 = 0;
        if (aSort)
        {
            if (aSort == 1)
            {
                v8 = 2;
            }
            else if (aSort == 2)
            {
                v8 = 3;
            }
        }
        else
        {
            v8 = 1;
        }
        for (j = 0; j < v8; ++j)
        {
            if (aFrame >= (mNorPlayFrame[aPreviousTribe][aType][aSort][j] - 1) && aFrame <= (mNorPlayFrame[aPreviousTribe][aType][aSort][j] + 1))
            {
                *tSkillIndex = mNorPlaySkill[aPreviousTribe][aType][aSort][j];
                return 1;
            }
        }
    }
    return 0;
}

BOOL PLAY::CheckSAttackFrame(int aSkillNumber, float aFrame, int aType)
{
    int v4;
    int i;
    int v6[3] = {0,0,0};

    v4 = 0;

    switch (aSkillNumber)
    {
    case 4:
        v4 = 1;
        v6[0] = 17;
        break;
    case 5:
        v4 = 1;
        v6[0] = 15;
        break;
    case 8:
        v4 = 1;
        v6[0] = 9;
        break;
    case 9:
        v4 = 3;
        v6[0] = 14;
        v6[1] = 21;
        v6[2] = 31;
        break;
    case 10:
        v4 = 1;
        v6[0] = 21;
        break;
    case 12:
        v4 = 1;
        v6[0] = 10;
        break;
    case 13:
        v4 = 3;
        v6[0] = 12;
        v6[1] = 20;
        v6[2] = 34;
        break;
    case 14:
        v4 = 1;
        v6[0] = 21;
        break;
    case 16:
        v4 = 1;
        v6[0] = 10;
        break;
    case 17:
        v4 = 3;
        v6[0] = 13;
        v6[1] = 17;
        v6[2] = 29;
        break;
    case 18:
        v4 = 1;
        v6[0] = 17;
        break;
    case 23:
        v4 = 1;
        v6[0] = 17;
        break;
    case 24:
        v4 = 1;
        v6[0] = 15;
        break;
    case 27:
        v4 = 1;
        v6[0] = 10;
        break;
    case 28:
        v4 = 3;
        v6[0] = 14;
        v6[1] = 24;
        v6[2] = 30;
        break;
    case 29:
        v4 = 1;
        v6[0] = 21;
        break;
    case 31:
        v4 = 1;
        v6[0] = 9;
        break;
    case 32:
        v4 = 3;
        v6[0] = 6;
        v6[1] = 13;
        v6[2] = 26;
        break;
    case 33:
        v4 = 1;
        v6[0] = 21;
        break;
    case 35:
        v4 = 1;
        v6[0] = 10;
        break;
    case 36:
        v4 = 3;
        v6[0] = 8;
        v6[1] = 18;
        v6[2] = 24;
        break;
    case 37:
        v4 = 1;
        v6[0] = 17;
        break;
    case 42:
        v4 = 1;
        v6[0] = 17;
        break;
    case 43:
        v4 = 1;
        v6[0] = 15;
        break;
    case 46:
        v4 = 1;
        v6[0] = 9;
        break;
    case 47:
        v4 = 3;
        v6[0] = 13;
        v6[1] = 19;
        v6[2] = 33;
        break;
    case 48:
        v4 = 1;
        v6[0] = 21;
        break;
    case 50:
        v4 = 1;
        v6[0] = 10;
        break;
    case 51:
        v4 = 3;
        v6[0] = 12;
        v6[1] = 22;
        v6[2] = 34;
        break;
    case 52:
        v4 = 1;
        v6[0] = 21;
        break;
    case 54:
        v4 = 1;
        v6[0] = 10;
        break;
    case 55:
        v4 = 3;
        v6[0] = 12;
        v6[1] = 19;
        v6[2] = 25;
        break;
    case 56:
        v4 = 1;
        v6[0] = 17;
        break;
    case 58:
        v4 = 1;
        v6[0] = 8;
        break;
    case 59:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 10;
            v6[1] = 22;
            v6[2] = 30;
        }
        else
        {
            v6[0] = 8;
            v6[1] = 19;
            v6[2] = 34;
        }
        break;
    case 60:
        v4 = 1;
        v6[0] = 10;
        break;
    case 61:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 13;
            v6[1] = 23;
            v6[2] = 30;
        }
        else
        {
            v6[0] = 11;
            v6[1] = 25;
            v6[2] = 41;
        }
        break;
    case 62:
        v4 = 1;
        v6[0] = 12;
        break;
    case 63:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 9;
            v6[1] = 18;
            v6[2] = 27;
        }
        else
        {
            v6[0] = 6;
            v6[1] = 14;
            v6[2] = 25;
        }
        break;
    case 64:
        v4 = 1;
        v6[0] = 10;
        break;
    case 65:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 17;
            v6[1] = 25;
            v6[2] = 31;
        }
        else
        {
            v6[0] = 13;
            v6[1] = 25;
            v6[2] = 43;
        }
        break;
    case 66:
        v4 = 1;
        v6[0] = 8;
        break;
    case 67:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 9;
            v6[1] = 17;
            v6[2] = 32;
        }
        else
        {
            v6[0] = 9;
            v6[1] = 21;
            v6[2] = 36;
        }
        break;
    case 68:
        v4 = 1;
        v6[0] = 12;
        break;
    case 69:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 3;
            v6[1] = 7;
            v6[2] = 29;
        }
        else
        {
            v6[0] = 7;
            v6[1] = 15;
            v6[2] = 31;
        }
        break;
    case 70:
        v4 = 1;
        v6[0] = 8;
        break;
    case 71:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 13;
            v6[1] = 22;
            v6[2] = 32;
        }
        else
        {
            v6[0] = 10;
            v6[1] = 22;
            v6[2] = 33;
        }
        break;
    case 72:
        v4 = 1;
        v6[0] = 10;
        break;
    case 73:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 15;
            v6[1] = 21;
            v6[2] = 36;
        }
        else
        {
            v6[0] = 11;
            v6[1] = 29;
            v6[2] = 43;
        }
        break;
    case 74:
        v4 = 1;
        v6[0] = 12;
        break;
    case 75:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 7;
            v6[1] = 17;
            v6[2] = 26;
        }
        else
        {
            v6[0] = 3;
            v6[1] = 21;
            v6[2] = 31;
        }
        break;
    case 85:
        v4 = 1;
        v6[0] = 14;
        break;
    case 86:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 7;
            v6[1] = 23;
            v6[2] = 47;
        }
        else
        {
            v6[0] = 10;
            v6[1] = 24;
            v6[2] = 40;
        }
        break;
    case 87:
        v4 = 1;
        v6[0] = 17;
        break;
    case 88:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 23;
            v6[1] = 30;
            v6[2] = 46;
        }
        else
        {
            v6[0] = 13;
            v6[1] = 29;
            v6[2] = 46;
        }
        break;
    case 89:
        v4 = 1;
        v6[0] = 17;
        break;
    case 90:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 12;
            v6[1] = 23;
            v6[2] = 41;
        }
        else
        {
            v6[0] = 10;
            v6[1] = 21;
            v6[2] = 43;
        }
        break;
    case 91:
        v4 = 1;
        v6[0] = 17;
        break;
    case 92:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 9;
            v6[1] = 23;
            v6[2] = 44;
        }
        else
        {
            v6[0] = 13;
            v6[1] = 34;
            v6[2] = 57;
        }
        break;
    case 93:
        v4 = 1;
        v6[0] = 14;
        break;
    case 94:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 10;
            v6[1] = 31;
            v6[2] = 42;
        }
        else
        {
            v6[0] = 13;
            v6[1] = 28;
            v6[2] = 46;
        }
        break;
    case 95:
        v4 = 1;
        v6[0] = 17;
        break;
    case 96:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 13;
            v6[1] = 27;
            v6[2] = 40;
        }
        else
        {
            v6[0] = 12;
            v6[1] = 20;
            v6[2] = 41;
        }
        break;
    case 97:
        v4 = 1;
        v6[0] = 14;
        break;
    case 98:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 13;
            v6[1] = 30;
            v6[2] = 42;
        }
        else
        {
            v6[0] = 18;
            v6[1] = 31;
            v6[2] = 47;
        }
        break;
    case 99:
        v4 = 1;
        v6[0] = 17;
        break;
    case 100:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 11;
            v6[1] = 22;
            v6[2] = 50;
        }
        else
        {
            v6[0] = 18;
            v6[1] = 32;
            v6[2] = 45;
        }
        break;
    case 101:
        v4 = 1;
        v6[0] = 17;
        break;
    case 102:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 14;
            v6[1] = 30;
            v6[2] = 42;
        }
        else
        {
            v6[0] = 20;
            v6[1] = 33;
            v6[2] = 43;
        }
        break;
    case 112:
        v4 = 1;
        v6[0] = 28;
        break;
    case 113:
        v4 = 1;
        v6[0] = 29;
        break;
    case 114:
        v4 = 1;
        v6[0] = 24;
        break;
    case 115:
        v4 = 1;
        v6[0] = 29;
        break;
    case 116:
        v4 = 1;
        v6[0] = 28;
        break;
    case 117:
        v4 = 1;
        v6[0] = 24;
        break;
    case 118:
        v4 = 1;
        v6[0] = 28;
        break;
    case 119:
        v4 = 1;
        v6[0] = 29;
        break;
    case 120:
        v4 = 1;
        v6[0] = 24;
        break;
    case 121:
        v4 = 1;
        v6[0] = 14;
        break;
    case 122:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 5;
            v6[1] = 24;
            v6[2] = 37;
        }
        else
        {
            v6[0] = 8;
            v6[1] = 20;
            v6[2] = 31;
        }
        break;
    case 123:
        v4 = 1;
        v6[0] = 15;
        break;
    case 124:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 20;
            v6[1] = 27;
            v6[2] = 38;
        }
        else
        {
            v6[0] = 8;
            v6[1] = 20;
            v6[2] = 34;
        }
        break;
    case 125:
        v4 = 1;
        v6[0] = 12;
        break;
    case 126:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 15;
            v6[1] = 23;
            v6[2] = 31;
        }
        else
        {
            v6[0] = 9;
            v6[1] = 18;
            v6[2] = 29;
        }
        break;
    case 127:
        v4 = 1;
        v6[0] = 15;
        break;
    case 128:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 8;
            v6[1] = 16;
            v6[2] = 39;
        }
        else
        {
            v6[0] = 12;
            v6[1] = 25;
            v6[2] = 41;
        }
        break;
    case 129:
        v4 = 1;
        v6[0] = 14;
        break;
    case 130:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 8;
            v6[1] = 17;
            v6[2] = 35;
        }
        else
        {
            v6[0] = 9;
            v6[1] = 26;
            v6[2] = 36;
        }
        break;
    case 131:
        v4 = 1;
        v6[0] = 12;
        break;
    case 132:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 17;
            v6[1] = 24;
            v6[2] = 30;
        }
        else
        {
            v6[0] = 6;
            v6[1] = 18;
            v6[2] = 31;
        }
        break;
    case 133:
        v4 = 1;
        v6[0] = 14;
        break;
    case 134:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 5;
            v6[1] = 19;
            v6[2] = 36;
        }
        else
        {
            v6[0] = 8;
            v6[1] = 20;
            v6[2] = 34;
        }
        break;
    case 135:
        v4 = 1;
        v6[0] = 15;
        break;
    case 136:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 6;
            v6[1] = 24;
            v6[2] = 41;
        }
        else
        {
            v6[0] = 12;
            v6[1] = 26;
            v6[2] = 40;
        }
        break;
    case 137:
        v4 = 1;
        v6[0] = 12;
        break;
    case 138:
        v4 = 3;
        if (mMYINFO->mUseAvatar.aAnimalIndex < 10 || mMYINFO->mUseAvatar.aAnimalIndex > 19 || mMYINFO->mUseAvatar.aAnimalAbsorbState)
        {
            v6[0] = 12;
            v6[1] = 19;
            v6[2] = 30;
        }
        else
        {
            v6[0] = 9;
            v6[1] = 20;
            v6[2] = 33;
        }
        break;
    case 140:
    case 144:
    case 148:
        switch (aType)
        {
        case 1:
            v4 = 1;
            v6[0] = 21;
            break;
        case 2:
            v4 = 1;
            v6[0] = 21;
            break;
        case 3:
            v4 = 1;
            v6[0] = 17;
            break;
        }
        break;
    case 141:
    case 145:
    case 149:
        switch (aType)
        {
        case 1:
            v4 = 1;
            v6[0] = 28;
            break;
        case 2:
            v4 = 1;
            v6[0] = 29;
            break;
        case 3:
            v4 = 1;
            v6[0] = 24;
            break;
        }
        break;
    default:
        break;
    }
    for (i = 0; i < v4; i++)
    {
        if (aFrame >= float(v6[i] - 1) && aFrame <= float(v6[i] + 1))
            return 1;
    }
    return 0;
}

BOOL PLAY::CheckRAttackRange(int sNumber, float* tLocation1, float* tLocation2, float tLength)
{
    return mFACTOR->GetAttackRadius(sNumber) + tLength > mUTIL->ReturnLengthXYZ(tLocation1, tLocation2);
}

BOOL PLAY::CheckMAttackFrame(MONSTER_INFO* tMONSTER_OBJECT, float tFrame)
{
    int i;

    for (i = 0; i < tMONSTER_OBJECT->mTotalHitNum; i++)
    {
        if (tFrame >= float(tMONSTER_OBJECT->mHitFrame[i] - 1) && tFrame <= float(tMONSTER_OBJECT->mHitFrame[i] + 1))
            return 1;
    }
    return 0;
}

BOOL PLAY::CheckMSkillFrame(MONSTER_INFO* tMONSTER_OBJECT, float tFrame)
{
    int i;

    for (i = 0; i < tMONSTER_OBJECT->mTotalSkillHitNum; i++)
    {
        if (tFrame >= float(tMONSTER_OBJECT->mSkillHitFrame[i] - 1) && tFrame <= float(tMONSTER_OBJECT->mSkillHitFrame[i] + 1))
            return 1;
    }
    return 0;
}

#define USE_MYPT_SK_LO
BOOL PLAY::GetPartySkillLocation(float tFront, float* tCoord, int tSkillNumber, int tIndex, float* tReturnCoord)
{
#ifndef USE_MYPT_SK_LO
    CRET_ARG5_AUTO_MEMBER(BOOL, PLAY, GetPartySkillLocation, addr_play_getpartyskilllocation, float, tFront, float*, tCoord, int, tSkillNumber, int, tIndex, float*, tReturnCoord);
    return result;
#else
    float v11;
    D3DXMATRIX pOut;
    D3DXMATRIX pM1;

    switch (tSkillNumber)
    {
    case 76:
    case 77:
    case 78:
    case 79:
    case 80:
    case 81:
        switch (tIndex)
        {
        case 0:
            v11 = tFront + 0.0f;
            break;
        case 1:
            v11 = tFront + 90.0f;
            break;
        case 2:
            v11 = tFront + 180.0f;
            break;
        case 3:
            v11 = tFront + 270.0f;
            break;
        default:
            return 0;
        }
        if (v11 > 360.0f)
            v11 = v11 - 360.0f;
        D3DXMatrixTranslation(&pOut, tCoord[0], 0.0f, tCoord[2]);
        D3DXMatrixRotationY(&pM1, (v11 * D3DXToRadian(1.0f)));
        D3DXMatrixMultiply(&pM1, &pM1, &pOut);
        tReturnCoord[0] = 0.0f;
        tReturnCoord[1] = 0.0f;
        tReturnCoord[2] = (float)mFACTOR->GetAttackRadius(tSkillNumber);
        D3DXVec3TransformCoord((D3DXVECTOR3*)tReturnCoord, (D3DXVECTOR3*)tReturnCoord, &pM1);
        return mGDATA->mZONE.mRANGE1.GetYCoord(tReturnCoord[0], tReturnCoord[2], &tReturnCoord[1], FALSE, 0.0f, FALSE, TRUE);
    }
    return 0;
#endif
}

#define USE_HIT_EFFECT
#ifdef USE_HIT_EFFECT
extern void AddTextDamagePlayer(BOOL cri, int dmg, int objIndex);
extern void AddTextDamageMonster(BOOL cri, int dmg, int objIndex);
#endif
void PLAY::ProcessForAttackResult(ATTACK_FOR_PROTOCOL* tAttackInfo)
{
    ITEM_INFO* item;
    char tDrawString[1000];
    char v41[1000];
    int dmg;
    int i, j;
    int v31, v32, v34, v35, v39, v42;
    int v33, v37;
    BOOL localPlayer = FALSE;

    switch (tAttackInfo->mCase)
    {
    case 1:
    case 2:
        if (!tAttackInfo->mAttackResultValue)
        {
            if (mAVATAR_OBJECT[0].mServerIndex == tAttackInfo->mServerIndex1 && mAVATAR_OBJECT[0].mUniqueNumber == tAttackInfo->mUniqueNumber1)
            {
                mBASICUI->Insert1(197, 17u);
            }
            if (mAVATAR_OBJECT[0].mServerIndex == tAttackInfo->mServerIndex2 && mAVATAR_OBJECT[0].mUniqueNumber == tAttackInfo->mUniqueNumber2)
            {
                mBASICUI->Insert1(202, 21u);
                if (mAVATAR_OBJECT[0].mDATA.aAction.aSort == 1 || mAVATAR_OBJECT[0].mDATA.aAction.aSort == 5 || mAVATAR_OBJECT[0].mDATA.aAction.aSort == 6 || mAVATAR_OBJECT[0].mDATA.aAction.aSort == 7)
                    mMYINFO->A009();
            }
            return;
        }
        if (mAVATAR_OBJECT[0].mServerIndex == tAttackInfo->mServerIndex1 && mAVATAR_OBJECT[0].mUniqueNumber == tAttackInfo->mUniqueNumber1)
        {
            strcpy(tDrawString, mMESSAGE->Return(198));
            dmg = tAttackInfo->mAttackViewDamageValue - tAttackInfo->mAttackElementDamage;
            if (dmg < 0)
                dmg = 0;
            sprintf(v41, "%s(+%d)", tAttackInfo->mAttackCriticalExist ? mMESSAGE->Return(200) : mMESSAGE->Return(199), dmg);
            strcat(tDrawString, v41);
            if (tAttackInfo->mAttackElementDamage > 0)
            {
                sprintf(v41, " %s(+%d)", mMESSAGE->Return(201), tAttackInfo->mAttackElementDamage);
                strcat(tDrawString, v41);
            }
            mBASICUI->Insert1(tDrawString, 3u);
            #ifdef USE_HIT_EFFECT
            localPlayer = TRUE;
            #endif
        }
        if (mAVATAR_OBJECT[0].mServerIndex == tAttackInfo->mServerIndex2 && mAVATAR_OBJECT[0].mUniqueNumber == tAttackInfo->mUniqueNumber2)
        {
            strcpy(tDrawString, mMESSAGE->Return(203));
            dmg = tAttackInfo->mAttackViewDamageValue - tAttackInfo->mAttackElementDamage;
            sprintf(v41, "%s(-%d)", tAttackInfo->mAttackCriticalExist ? mMESSAGE->Return(200) : mMESSAGE->Return(199), dmg);
            strcat(tDrawString, v41);
            if (tAttackInfo->mAttackElementDamage > 0)
            {
                sprintf(v41, " %s(-%d)", mMESSAGE->Return(201), tAttackInfo->mAttackElementDamage);
                strcat(tDrawString, v41);
            }
            mBASICUI->Insert1(tDrawString, 2u);
            if (mAVATAR_OBJECT[0].mDATA.aLifeValue - tAttackInfo->mAttackRealDamageValue < 1)
                mMYINFO->mbIsPVPDie = 1;
            if (mAVATAR_OBJECT[0].mDATA.aAction.aSort == 1 || mAVATAR_OBJECT[0].mDATA.aAction.aSort == 5 || mAVATAR_OBJECT[0].mDATA.aAction.aSort == 6 || mAVATAR_OBJECT[0].mDATA.aAction.aSort == 7)
                mMYINFO->A010();
        }
        for (i = 0; i < MAX_AVATAR_OBJECT && (!mAVATAR_OBJECT[i].mCheckValidState || mAVATAR_OBJECT[i].mServerIndex != tAttackInfo->mServerIndex2 || mAVATAR_OBJECT[i].mUniqueNumber != tAttackInfo->mUniqueNumber2); ++i)
            ;
        if (i < MAX_AVATAR_OBJECT)
        {
            if (tAttackInfo->mAttackCriticalExist == 1)
            {
                for (j = 0; j < MAX_EFFECT_OBJECT && mEFFECT_OBJECT[j].mCheckValidState; ++j)
                    ;
                if (j < MAX_EFFECT_OBJECT)
                    mEFFECT_OBJECT[j].SetCriticalEffectForAvatar( 1, &mAVATAR_OBJECT[i], i == 0);
            }
            mAVATAR_OBJECT[i].mDATA.aLifeValue -= tAttackInfo->mAttackRealDamageValue;
            CopyMemory(&mAVATAR_OBJECT[i].mAttackInfo, tAttackInfo, sizeof(ATTACK_FOR_PROTOCOL));
            for (j = 0; j < MAX_EFFECT_OBJECT && mEFFECT_OBJECT[j].mCheckValidState; ++j)
                ;
            if (j < MAX_EFFECT_OBJECT)
                mEFFECT_OBJECT[j].SetBloodForAvatar(&mAVATAR_OBJECT[i], 1);
            #ifdef USE_HIT_EFFECT
            dmg = tAttackInfo->mAttackViewDamageValue - tAttackInfo->mAttackElementDamage;
            if (tAttackInfo->mAttackElementDamage > 0)
                dmg += tAttackInfo->mAttackElementDamage;
            if (localPlayer)
                AddTextDamagePlayer(tAttackInfo->mAttackCriticalExist == 1, dmg, i);
            #endif
        }
        for (i = 0; i < MAX_AVATAR_OBJECT && (!mAVATAR_OBJECT[i].mCheckValidState || mAVATAR_OBJECT[i].mServerIndex != tAttackInfo->mServerIndex1 || mAVATAR_OBJECT[i].mUniqueNumber != tAttackInfo->mUniqueNumber1); ++i)
            ;
        if (i < MAX_AVATAR_OBJECT)
        {
            v39 = mAVATAR_OBJECT[i].mDATA.aPreviousTribe;
            v31 = mAVATAR_OBJECT[i].mDATA.aGender;
            item = mITEM->Search(tAttackInfo->mAttackResultValue - 1);
            v34 = 3;
            v42 = 0;
            if (item)
            {
                switch (item->iSort)
                {
                case 13:
                    v34 = 0;
                    break;
                case 14:
                    v34 = 1;
                    break;
                case 15:
                    v34 = 2;
                    break;
                case 16:
                    v34 = 0;
                    break;
                case 17:
                    v34 = 1;
                    break;
                case 18:
                    v34 = 2;
                    break;
                case 19:
                    v34 = 0;
                    break;
                case 20:
                    v34 = 1;
                    break;
                case 21:
                    v34 = 2;
                    break;
                }
            }
            if (tAttackInfo->mAttackActionValue1 == 2)
            {
                if (tAttackInfo->mAttackActionValue2 == 78)
                    return;
                v42 = ReturnAttackSkillLevel(tAttackInfo->mAttackActionValue2);
            }
            GSOUND::Play3(&mGDATA->mSOUND_06[v39][v31][v34][v42], mAVATAR_OBJECT[i].mDATA.aAction.aLocation, mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
            if (tAttackInfo->mAttackCriticalExist == 1)
                GSOUND::Play3(&mGDATA->mSOUND_06[v39][v31][v34][9], mAVATAR_OBJECT[i].mDATA.aAction.aLocation, mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
        }
        return;
    case 3:
        if (!tAttackInfo->mAttackResultValue)
        {
            if (mAVATAR_OBJECT[0].mServerIndex == tAttackInfo->mServerIndex1 && mAVATAR_OBJECT[0].mUniqueNumber == tAttackInfo->mUniqueNumber1)
            {
                mBASICUI->Insert1(197, 17u);
            }
            return;
        }
        if (mAVATAR_OBJECT[0].mServerIndex == tAttackInfo->mServerIndex1 && mAVATAR_OBJECT[0].mUniqueNumber == tAttackInfo->mUniqueNumber1)
        {
            strcpy(tDrawString, mMESSAGE->Return(198));
            dmg = tAttackInfo->mAttackViewDamageValue - tAttackInfo->mAttackElementDamage;
            if (dmg < 0)
                dmg = 0;
            sprintf(v41, "%s(+%d)", tAttackInfo->mAttackCriticalExist ? mMESSAGE->Return(200) : mMESSAGE->Return(199), dmg);
            strcat(tDrawString, v41);
            if (tAttackInfo->mAttackElementDamage > 0)
            {
                sprintf(v41, " %s(+%d)", mMESSAGE->Return(201), tAttackInfo->mAttackElementDamage);
                strcat(tDrawString, v41);
            }
            mBASICUI->Insert1(tDrawString, 3u);
            #ifdef USE_HIT_EFFECT
            localPlayer = TRUE;
            #endif
        }
        for (i = 0; i < MAX_MONSTER_OBJECT && (!mMONSTER_OBJECT[i].mCheckValidState || mMONSTER_OBJECT[i].mIndex != tAttackInfo->mServerIndex2 || mMONSTER_OBJECT[i].mUniqueNumber != tAttackInfo->mUniqueNumber2); ++i)
            ;
        if (i < MAX_MONSTER_OBJECT)
        {
            if (tAttackInfo->mAttackCriticalExist == 1)
            {
                for (j = 0; j < MAX_EFFECT_OBJECT && mEFFECT_OBJECT[j].mCheckValidState; ++j)
                    ;
                if (j < MAX_EFFECT_OBJECT)
                    mEFFECT_OBJECT[j].SetCriticalEffectForMonster(&mMONSTER_OBJECT[i]);
            }
            if (mMONSTER_OBJECT[i].mMONSTER_INFO->mType == 2 && mGAMEOPTION->mMetureMode == 1)
            {
                v33 = 3 - (int((float)mMONSTER_OBJECT[i].mDATA.mLifeValue * 100.0f) / mMONSTER_OBJECT[i].mMONSTER_INFO->mLife) / 30;
                v37 = 3 - (int((float)(mMONSTER_OBJECT[i].mDATA.mLifeValue - tAttackInfo->mAttackRealDamageValue) * 100.0f) / mMONSTER_OBJECT[i].mMONSTER_INFO->mLife) / 30;
                if (v33 < v37)
                {
                    for (j = 0; j < MAX_EFFECT_OBJECT && mEFFECT_OBJECT[j].mCheckValidState; ++j)
                        ;
                    if (j < MAX_EFFECT_OBJECT)
                        mEFFECT_OBJECT[j].SetStripForMonster(&mMONSTER_OBJECT[i]);
                }
            }
            #ifdef USE_HIT_EFFECT
            dmg = tAttackInfo->mAttackViewDamageValue - tAttackInfo->mAttackElementDamage;
            if (tAttackInfo->mAttackElementDamage > 0)
                dmg += tAttackInfo->mAttackElementDamage;
            if (dmg && localPlayer)
                AddTextDamageMonster(tAttackInfo->mAttackCriticalExist == 1, dmg, i);
            #endif
            mMONSTER_OBJECT[i].mDATA.mLifeValue -= tAttackInfo->mAttackRealDamageValue;
            CopyMemory(&mMONSTER_OBJECT[i].c06, tAttackInfo, sizeof(ATTACK_FOR_PROTOCOL));
            if (mMONSTER_OBJECT[i].mDATA.mLifeValue > 0 || mMONSTER_OBJECT[i].mMONSTER_INFO->mDamageType == 2)
            {
                for (j = 0; j < MAX_EFFECT_OBJECT && mEFFECT_OBJECT[j].mCheckValidState; ++j)
                    ;
                if (j < MAX_EFFECT_OBJECT)
                {
                    if (tAttackInfo->mAttackActionValue1 == 1)
                    {
                        switch (tAttackInfo->mAttackActionValue2)
                        {
                        case 1:
                        case 2:
                        case 3:
                            mEFFECT_OBJECT[j].SetBloodForMonster( &mMONSTER_OBJECT[i], tAttackInfo->mAttackActionValue2 );
                            break;
                        }
                    }
                    else if (tAttackInfo->mAttackActionValue1 == 2)
                    {
                        mEFFECT_OBJECT[j].SetBloodForMonster( &mMONSTER_OBJECT[i], 2 );
                    }
                }
            }
            //
            #ifdef LNW33
            if ( localPlayer && tAttackInfo->mAttackActionValue4 )
            {
                extern int mAttack175BossDmg;
                mAttack175BossDmg = tAttackInfo->mAttackActionValue4;
            }
            #endif
            //
        }
        for (i = 0; i < MAX_AVATAR_OBJECT && (!mAVATAR_OBJECT[i].mCheckValidState || mAVATAR_OBJECT[i].mServerIndex != tAttackInfo->mServerIndex1 || mAVATAR_OBJECT[i].mUniqueNumber != tAttackInfo->mUniqueNumber1); ++i)
            ;
        if (i < MAX_AVATAR_OBJECT)
        {
            v39 = mAVATAR_OBJECT[i].mDATA.aPreviousTribe;
            v32 = mAVATAR_OBJECT[i].mDATA.aGender;
            item = mITEM->Search(tAttackInfo->mAttackResultValue - 1);
            v35 = 3;
            v42 = 0;
            if (item)
            {
                switch (item->iSort)
                {
                case 13:
                    v35 = 0;
                    break;
                case 14:
                    v35 = 1;
                    break;
                case 15:
                    v35 = 2;
                    break;
                case 16:
                    v35 = 0;
                    break;
                case 17:
                    v35 = 1;
                    break;
                case 18:
                    v35 = 2;
                    break;
                case 19:
                    v35 = 0;
                    break;
                case 20:
                    v35 = 1;
                    break;
                case 21:
                    v35 = 2;
                    break;
                }
            }
            if (tAttackInfo->mAttackActionValue1 == 2)
            {
                if (tAttackInfo->mAttackActionValue2 == 78)
                    return;
                v42 = ReturnAttackSkillLevel(tAttackInfo->mAttackActionValue2);
            }
            GSOUND::Play3(&mGDATA->mSOUND_06[v39][v32][v35][v42], mAVATAR_OBJECT[i].mDATA.aAction.aLocation, mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
            if (tAttackInfo->mAttackCriticalExist == 1)
                GSOUND::Play3(&mGDATA->mSOUND_06[v39][v32][v35][9], mAVATAR_OBJECT[i].mDATA.aAction.aLocation, mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
        }
        return;
    case 4:
        if (tAttackInfo->mAttackResultValue)
        {
            if (mAVATAR_OBJECT[0].mServerIndex == tAttackInfo->mServerIndex2 && mAVATAR_OBJECT[0].mUniqueNumber == tAttackInfo->mUniqueNumber2)
            {
                strcpy(tDrawString, mMESSAGE->Return(203));
                dmg = tAttackInfo->mAttackViewDamageValue - tAttackInfo->mAttackElementDamage;
                sprintf(v41, "%s(-%d)", tAttackInfo->mAttackCriticalExist ? mMESSAGE->Return(200) : mMESSAGE->Return(199), dmg);
                strcat(tDrawString, v41);
                if (tAttackInfo->mAttackElementDamage > 0)
                {
                    sprintf(v41, " %s(-%d)", mMESSAGE->Return(201), tAttackInfo->mAttackElementDamage);
                    strcat(tDrawString, v41);
                }
                mBASICUI->Insert1(tDrawString, 2u);
                if (mAVATAR_OBJECT[0].mDATA.aAction.aSort == 1 || mAVATAR_OBJECT[0].mDATA.aAction.aSort == 5 || mAVATAR_OBJECT[0].mDATA.aAction.aSort == 6 || mAVATAR_OBJECT[0].mDATA.aAction.aSort == 7)
                    mMYINFO->A010();
            }
            for (i = 0; i < MAX_AVATAR_OBJECT && (!mAVATAR_OBJECT[i].mCheckValidState || mAVATAR_OBJECT[i].mServerIndex != tAttackInfo->mServerIndex2 || mAVATAR_OBJECT[i].mUniqueNumber != tAttackInfo->mUniqueNumber2); ++i)
                ;
            if (i < MAX_AVATAR_OBJECT)
            {
                if (tAttackInfo->mAttackCriticalExist)
                    GSOUND::Play3(&mGDATA->mSOUND_05[203], mAVATAR_OBJECT[i].mDATA.aAction.aLocation, mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
                else
                    GSOUND::Play3(&mGDATA->mSOUND_05[29], mAVATAR_OBJECT[i].mDATA.aAction.aLocation, mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
                if (tAttackInfo->mAttackCriticalExist == 1)
                {
                    for (j = 0; j < MAX_EFFECT_OBJECT && mEFFECT_OBJECT[j].mCheckValidState; ++j)
                        ;
                    if (j < MAX_EFFECT_OBJECT)
                        mEFFECT_OBJECT[j].SetCriticalEffectForAvatar( 2, &mAVATAR_OBJECT[i], i == 0);
                }
                mAVATAR_OBJECT[i].mDATA.aLifeValue -= tAttackInfo->mAttackRealDamageValue;
                CopyMemory(&mAVATAR_OBJECT[i].mAttackInfo, tAttackInfo, sizeof(ATTACK_FOR_PROTOCOL));
                for (j = 0; j < MAX_EFFECT_OBJECT && mEFFECT_OBJECT[j].mCheckValidState; ++j)
                    ;
                if (j < MAX_EFFECT_OBJECT)
                    mEFFECT_OBJECT[j].SetBloodForAvatar( &mAVATAR_OBJECT[i], 1 );
            }
        }
        else if (mAVATAR_OBJECT[0].mServerIndex == tAttackInfo->mServerIndex2 && mAVATAR_OBJECT[0].mUniqueNumber == tAttackInfo->mUniqueNumber2)
        {
            mBASICUI->Insert1(202, 21u);
            if (mAVATAR_OBJECT[0].mDATA.aAction.aSort == 1 || mAVATAR_OBJECT[0].mDATA.aAction.aSort == 5 || mAVATAR_OBJECT[0].mDATA.aAction.aSort == 6 || mAVATAR_OBJECT[0].mDATA.aAction.aSort == 7)
                mMYINFO->A009();
        }
        return;
    }
}


int PLAY::ReturnAttackSkillLevel(int aSkillNumber)
{
    int result;

    switch (aSkillNumber)
    {
    case 8:
        result = 1;
        break;
    case 9:
        result = 2;
        break;
    case 10:
        result = 3;
        break;
    case 12:
        result = 1;
        break;
    case 13:
        result = 2;
        break;
    case 14:
        result = 3;
        break;
    case 16:
        result = 1;
        break;
    case 17:
        result = 2;
        break;
    case 18:
        result = 3;
        break;
    case 27:
        result = 1;
        break;
    case 28:
        result = 2;
        break;
    case 29:
        result = 3;
        break;
    case 31:
        result = 1;
        break;
    case 32:
        result = 2;
        break;
    case 33:
        result = 3;
        break;
    case 35:
        result = 1;
        break;
    case 36:
        result = 2;
        break;
    case 37:
        result = 3;
        break;
    case 46:
        result = 1;
        break;
    case 47:
        result = 2;
        break;
    case 48:
        result = 3;
        break;
    case 50:
        result = 1;
        break;
    case 51:
        result = 2;
        break;
    case 52:
        result = 3;
        break;
    case 54:
        result = 1;
        break;
    case 55:
        result = 2;
        break;
    case 56:
        result = 3;
        break;
    case 58:
        result = 4;
        break;
    case 59:
        result = 5;
        break;
    case 60:
        result = 4;
        break;
    case 61:
        result = 5;
        break;
    case 62:
        result = 4;
        break;
    case 63:
        result = 5;
        break;
    case 64:
        result = 4;
        break;
    case 65:
        result = 5;
        break;
    case 66:
        result = 4;
        break;
    case 67:
        result = 5;
        break;
    case 68:
        result = 4;
        break;
    case 69:
        result = 5;
        break;
    case 70:
        result = 4;
        break;
    case 71:
        result = 5;
        break;
    case 72:
        result = 4;
        break;
    case 73:
        result = 5;
        break;
    case 74:
        result = 4;
        break;
    case 75:
        result = 5;
        break;
    case 85:
        result = 6;
        break;
    case 86:
        result = 7;
        break;
    case 87:
        result = 6;
        break;
    case 88:
        result = 7;
        break;
    case 89:
        result = 6;
        break;
    case 90:
        result = 7;
        break;
    case 91:
        result = 6;
        break;
    case 92:
        result = 7;
        break;
    case 93:
        result = 6;
        break;
    case 94:
        result = 7;
        break;
    case 95:
        result = 6;
        break;
    case 96:
        result = 7;
        break;
    case 97:
        result = 6;
        break;
    case 98:
        result = 7;
        break;
    case 99:
        result = 6;
        break;
    case 100:
        result = 7;
        break;
    case 101:
        result = 6;
        break;
    case 102:
        result = 7;
        break;
    case 112:
        result = 8;
        break;
    case 113:
        result = 8;
        break;
    case 114:
        result = 8;
        break;
    case 115:
        result = 8;
        break;
    case 116:
        result = 8;
        break;
    case 117:
        result = 8;
        break;
    case 118:
        result = 8;
        break;
    case 119:
        result = 8;
        break;
    case 120:
        result = 8;
        break;
    case 121:
        result = 10;
        break;
    case 122:
        result = 11;
        break;
    case 123:
        result = 10;
        break;
    case 124:
        result = 11;
        break;
    case 125:
        result = 10;
        break;
    case 126:
        result = 11;
        break;
    case 127:
        result = 10;
        break;
    case 128:
        result = 11;
        break;
    case 129:
        result = 10;
        break;
    case 130:
        result = 11;
        break;
    case 131:
        result = 10;
        break;
    case 132:
        result = 11;
        break;
    case 133:
        result = 10;
        break;
    case 134:
        result = 11;
        break;
    case 135:
        result = 10;
        break;
    case 136:
        result = 11;
        break;
    case 137:
        result = 10;
        break;
    case 138:
        result = 11;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

void PLAY::ReturnToBonSung(int tSort)
{
    float tCoord[3] = {0,0,0};
    int tZoneNumber = 0;

    //if ( mAVATAR_OBJECT[0].mDATA.aAction.aSort != 12 || tSort )
    //if ( tSort )
    {
        switch (mMYINFO->mUseAvatar.aTribe)
        {
        case 0:
            tZoneNumber = 1;
            break;
        case 1:
            tZoneNumber = 6;
            break;
        case 2:
            tZoneNumber = 11;
            break;
        case 3:
            tZoneNumber = 140;
            break;
        }
        if (tZoneNumber && tZoneNumber != mMYINFO->mPresentZoneNumber)
        {
            if (!mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, tZoneNumber, tCoord))
                mZONEMOVEINFO->SetFirstCoord(tZoneNumber, tCoord);
            if (!mMYINFO->mMoveZoneState)
            {
                int sort = 3;
                if (!tSort)
                {
                    sort = 7;
                }
                mMYINFO->Teleport(sort, 0, tZoneNumber, tCoord);
            }
        }
    }

}

void PLAY::ReturnToBonSungFromZone194(void)
{
    float tCoord[3] = {0,0,0};
    int tZoneNumber = 0;

    switch (mMYINFO->mUseAvatar.aTribe)
    {
    case 0:
        tZoneNumber = 1;
        break;
    case 1:
        tZoneNumber = 6;
        break;
    case 2:
        tZoneNumber = 11;
        break;
    case 3:
        tZoneNumber = 140;
        break;
    }
    if (tZoneNumber && tZoneNumber != mMYINFO->mPresentZoneNumber)
    {
        if (!mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, tZoneNumber, tCoord))
            mZONEMOVEINFO->SetFirstCoord(tZoneNumber, tCoord);
        if (!mMYINFO->mMoveZoneState)
        {
            mMYINFO->Teleport(7, 0, tZoneNumber, tCoord);
        }
    }
}

void PLAY::ReturnToZone037(void)
{
    if (
        //mAVATAR_OBJECT[0].mDATA.aAction.aSort != 12 && 
        mMYINFO->mPresentZoneNumber != 37 && !mMYINFO->mMoveZoneState
        )
    {
        float tCoord[3] = {6, 97, -3259};
        mMYINFO->Teleport(11, 0, 37, tCoord);
    }
}

void PLAY::ReturnToBonSungAuto(int tSort)
{
    float tCoord[3];
    int tZoneNumber;

    tZoneNumber = 0;
    if (tSort)
    {
        if (tSort == 1 && mAVATAR_OBJECT[0].mDATA.aAction.aSort != 12)
            return;
    }
    else if (mAVATAR_OBJECT[0].mDATA.aAction.aSort == 12)
    {
        return;
    }
    switch (mMYINFO->mUseAvatar.aTribe)
    {
    case 0:
        tZoneNumber = 1;
        break;
    case 1:
        tZoneNumber = 6;
        break;
    case 2:
        tZoneNumber = 11;
        break;
    case 3:
        tZoneNumber = 140;
        break;
    default:
        break;
    }
    if (tZoneNumber)
    {
        if (!mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, tZoneNumber, tCoord))
            mZONEMOVEINFO->SetFirstCoord(tZoneNumber, tCoord);
        if (tZoneNumber == mMYINFO->mPresentZoneNumber)
        {
            if (tSort)
            {
                if (tSort == 1)
                {
                    mMYINFO->A000(tCoord, 0, -1, 0, 0, 0, 0);
                    mMYINFO->mUseAvatar.aAutoState = 0;
                    mTRANSFER->T_AUTO_CONFIG_SEND(0);
                }
            }
            else
            {
                mMYINFO->A001_2(tCoord, 0, -1, 0, 0, 0, 0);
                mMYINFO->mUseAvatar.aAutoState = 0;
                mTRANSFER->T_AUTO_CONFIG_SEND(0);
            }
        }
        else if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket && !mMYINFO->mMoveZoneState)
        {
            mMYINFO->mUseAvatar.aAutoState = 0;
            mTRANSFER->T_AUTO_CONFIG_SEND(0);
            mMYINFO->Teleport(7, 0, tZoneNumber, tCoord);
        }
    }
}

BOOL PLAY::CheckTrap(int tTribe)
{
    BOOL result = FALSE;
    int tAlliance = ReturnAllianceTribe(tTribe);
    switch (tTribe)
    {
    case 0:
        switch (tAlliance)
        {
        case -1:
        case 0:
            result = mMYINFO->mPresentZoneNumber == 6 || mMYINFO->mPresentZoneNumber == 7 || mMYINFO->mPresentZoneNumber == 8 || mMYINFO->mPresentZoneNumber == 9 || mMYINFO->mPresentZoneNumber == 11 || mMYINFO->mPresentZoneNumber == 12 || mMYINFO->mPresentZoneNumber == 13 || mMYINFO->mPresentZoneNumber == 14 || mMYINFO->mPresentZoneNumber == 140 || mMYINFO->mPresentZoneNumber == 141 || mMYINFO->mPresentZoneNumber == 142 || mMYINFO->mPresentZoneNumber == 143;
            break;
        case 1:
            result = mMYINFO->mPresentZoneNumber == 11 || mMYINFO->mPresentZoneNumber == 12 || mMYINFO->mPresentZoneNumber == 13 || mMYINFO->mPresentZoneNumber == 14 || mMYINFO->mPresentZoneNumber == 140 || mMYINFO->mPresentZoneNumber == 141 || mMYINFO->mPresentZoneNumber == 142 || mMYINFO->mPresentZoneNumber == 143;
            break;
        case 2:
            result = mMYINFO->mPresentZoneNumber == 6 || mMYINFO->mPresentZoneNumber == 7 || mMYINFO->mPresentZoneNumber == 8 || mMYINFO->mPresentZoneNumber == 9 || mMYINFO->mPresentZoneNumber == 140 || mMYINFO->mPresentZoneNumber == 141 || mMYINFO->mPresentZoneNumber == 142 || mMYINFO->mPresentZoneNumber == 143;
            break;
        case 3:
            result = mMYINFO->mPresentZoneNumber == 6 || mMYINFO->mPresentZoneNumber == 7 || mMYINFO->mPresentZoneNumber == 8 || mMYINFO->mPresentZoneNumber == 9 || mMYINFO->mPresentZoneNumber == 11 || mMYINFO->mPresentZoneNumber == 12 || mMYINFO->mPresentZoneNumber == 13 || mMYINFO->mPresentZoneNumber == 14;
            break;
        }
        break;
    case 1:
        switch (tAlliance)
        {
        case -1:
        case 1:
            result = mMYINFO->mPresentZoneNumber == 1 || mMYINFO->mPresentZoneNumber == 2 || mMYINFO->mPresentZoneNumber == 3 || mMYINFO->mPresentZoneNumber == 4 || mMYINFO->mPresentZoneNumber == 11 || mMYINFO->mPresentZoneNumber == 12 || mMYINFO->mPresentZoneNumber == 13 || mMYINFO->mPresentZoneNumber == 14 || mMYINFO->mPresentZoneNumber == 140 || mMYINFO->mPresentZoneNumber == 141 || mMYINFO->mPresentZoneNumber == 142 || mMYINFO->mPresentZoneNumber == 143;
            break;
        case 0:
            result = mMYINFO->mPresentZoneNumber == 11 || mMYINFO->mPresentZoneNumber == 12 || mMYINFO->mPresentZoneNumber == 13 || mMYINFO->mPresentZoneNumber == 14 || mMYINFO->mPresentZoneNumber == 140 || mMYINFO->mPresentZoneNumber == 141 || mMYINFO->mPresentZoneNumber == 142 || mMYINFO->mPresentZoneNumber == 143;
            break;
        case 2:
            result = mMYINFO->mPresentZoneNumber == 1 || mMYINFO->mPresentZoneNumber == 2 || mMYINFO->mPresentZoneNumber == 3 || mMYINFO->mPresentZoneNumber == 4 || mMYINFO->mPresentZoneNumber == 140 || mMYINFO->mPresentZoneNumber == 141 || mMYINFO->mPresentZoneNumber == 142 || mMYINFO->mPresentZoneNumber == 143;
            break;
        case 3:
            result = mMYINFO->mPresentZoneNumber == 1 || mMYINFO->mPresentZoneNumber == 2 || mMYINFO->mPresentZoneNumber == 3 || mMYINFO->mPresentZoneNumber == 4 || mMYINFO->mPresentZoneNumber == 11 || mMYINFO->mPresentZoneNumber == 12 || mMYINFO->mPresentZoneNumber == 13 || mMYINFO->mPresentZoneNumber == 14;
            break;
        }
        break;
    case 2:
        switch (tAlliance)
        {
        case -1:
        case 2:
            result = mMYINFO->mPresentZoneNumber == 1 || mMYINFO->mPresentZoneNumber == 2 || mMYINFO->mPresentZoneNumber == 3 || mMYINFO->mPresentZoneNumber == 4 || mMYINFO->mPresentZoneNumber == 6 || mMYINFO->mPresentZoneNumber == 7 || mMYINFO->mPresentZoneNumber == 8 || mMYINFO->mPresentZoneNumber == 9 || mMYINFO->mPresentZoneNumber == 140 || mMYINFO->mPresentZoneNumber == 141 || mMYINFO->mPresentZoneNumber == 142 || mMYINFO->mPresentZoneNumber == 143;
            break;
        case 0:
            result = mMYINFO->mPresentZoneNumber == 6 || mMYINFO->mPresentZoneNumber == 7 || mMYINFO->mPresentZoneNumber == 8 || mMYINFO->mPresentZoneNumber == 9 || mMYINFO->mPresentZoneNumber == 140 || mMYINFO->mPresentZoneNumber == 141 || mMYINFO->mPresentZoneNumber == 142 || mMYINFO->mPresentZoneNumber == 143;
            break;
        case 1:
            result = mMYINFO->mPresentZoneNumber == 1 || mMYINFO->mPresentZoneNumber == 2 || mMYINFO->mPresentZoneNumber == 3 || mMYINFO->mPresentZoneNumber == 4 || mMYINFO->mPresentZoneNumber == 140 || mMYINFO->mPresentZoneNumber == 141 || mMYINFO->mPresentZoneNumber == 142 || mMYINFO->mPresentZoneNumber == 143;
            break;
        case 3:
            result = mMYINFO->mPresentZoneNumber == 1 || mMYINFO->mPresentZoneNumber == 2 || mMYINFO->mPresentZoneNumber == 3 || mMYINFO->mPresentZoneNumber == 4 || mMYINFO->mPresentZoneNumber == 6 || mMYINFO->mPresentZoneNumber == 7 || mMYINFO->mPresentZoneNumber == 8 || mMYINFO->mPresentZoneNumber == 9;
            break;
        }
        break;
    case 3:
        switch (tAlliance)
        {
        case -1:
        case 3:
            result = mMYINFO->mPresentZoneNumber == 1 || mMYINFO->mPresentZoneNumber == 2 || mMYINFO->mPresentZoneNumber == 3 || mMYINFO->mPresentZoneNumber == 4 || mMYINFO->mPresentZoneNumber == 6 || mMYINFO->mPresentZoneNumber == 7 || mMYINFO->mPresentZoneNumber == 8 || mMYINFO->mPresentZoneNumber == 9 || mMYINFO->mPresentZoneNumber == 11 || mMYINFO->mPresentZoneNumber == 12 || mMYINFO->mPresentZoneNumber == 13 || mMYINFO->mPresentZoneNumber == 14;
            break;
        case 0:
            result = mMYINFO->mPresentZoneNumber == 6 || mMYINFO->mPresentZoneNumber == 7 || mMYINFO->mPresentZoneNumber == 8 || mMYINFO->mPresentZoneNumber == 9 || mMYINFO->mPresentZoneNumber == 11 || mMYINFO->mPresentZoneNumber == 12 || mMYINFO->mPresentZoneNumber == 13 || mMYINFO->mPresentZoneNumber == 14;
            break;
        case 1:
            result = mMYINFO->mPresentZoneNumber == 1 || mMYINFO->mPresentZoneNumber == 2 || mMYINFO->mPresentZoneNumber == 3 || mMYINFO->mPresentZoneNumber == 4 || mMYINFO->mPresentZoneNumber == 11 || mMYINFO->mPresentZoneNumber == 12 || mMYINFO->mPresentZoneNumber == 13 || mMYINFO->mPresentZoneNumber == 14;
            break;
        case 2:
            result = mMYINFO->mPresentZoneNumber == 1 || mMYINFO->mPresentZoneNumber == 2 || mMYINFO->mPresentZoneNumber == 3 || mMYINFO->mPresentZoneNumber == 4 || mMYINFO->mPresentZoneNumber == 6 || mMYINFO->mPresentZoneNumber == 7 || mMYINFO->mPresentZoneNumber == 8 || mMYINFO->mPresentZoneNumber == 9;
            break;
        }
        break;
    }
    return result;
}

BOOL PLAY::CheckTrapView(int tTribe)
{
    BOOL result = FALSE;

    switch (tTribe)
    {
    case 0:
        result = (mMYINFO->mPresentZoneNumber == 1 || mMYINFO->mPresentZoneNumber == 2 || mMYINFO->mPresentZoneNumber == 3 || mMYINFO->mPresentZoneNumber == 4) && ReturnTribeRole(mMYINFO->mUseAvatar.aName, tTribe);
        break;
    case 1:
        result = (mMYINFO->mPresentZoneNumber == 6 || mMYINFO->mPresentZoneNumber == 7 || mMYINFO->mPresentZoneNumber == 8 || mMYINFO->mPresentZoneNumber == 9) && ReturnTribeRole(mMYINFO->mUseAvatar.aName, tTribe);
        break;
    case 2:
        result = (mMYINFO->mPresentZoneNumber == 11 || mMYINFO->mPresentZoneNumber == 12 || mMYINFO->mPresentZoneNumber == 13 || mMYINFO->mPresentZoneNumber == 14) && ReturnTribeRole(mMYINFO->mUseAvatar.aName, tTribe);
        break;
    case 3:
        result = (mMYINFO->mPresentZoneNumber == 140 || mMYINFO->mPresentZoneNumber == 141 || mMYINFO->mPresentZoneNumber == 142 || mMYINFO->mPresentZoneNumber == 143) && ReturnTribeRole(mMYINFO->mUseAvatar.aName, tTribe);
        break;
    }
    return result;
}

void PLAY::CheckFourGuildName(int tTribe, char tGuildName[MAX_GUILD_NAME_LENGTH], int* tResult)
{
    if (tTribe <= 3)
    {
        for (int i = 0; i < 4; ++i)
        {
            if (!strcmp(mWorldInfo.mFourGuildName[tTribe][i], tGuildName))
            {
                *tResult = i;
                return;
            }
        }
        *tResult = -1;
    }
    else
    {
        *tResult = -1;
    }
}

void PLAY::DeleteFourGuildCostume(void)
{
    int i;
    int j;
    int v2[3] = {376,377,378};

    for (i = 0; i < MAX_AVATAR_COSTUME_NUM; i++)
    {
        if (mMYINFO->mUseAvatar.aCostume[i] == v2[mMYINFO->mUseAvatar.aPreviousTribe])
        {
            mMYINFO->mUseAvatar.aCostume[i] = 0;
            mMYINFO->mUseAvatar.aCostumeDate[i] = 0;
            mMYINFO->mUseAvatar.aCostumeIndex = -1;
            mAVATAR_OBJECT[0].mDATA.aCostumeNumber = 0;
            for (j = i; j < 9; ++j)
            {
                mMYINFO->mUseAvatar.aCostume[j] = mMYINFO->mUseAvatar.aCostume[j + 1];
                mMYINFO->mUseAvatar.aCostumeDate[j] = mMYINFO->mUseAvatar.aCostumeDate[j + 1];
            }
            return;
        }
    }
}

void PLAY::DeleteSection(void)
{
}

void SetPlayInventory(int tPage, int tIndex, int rtXPos, int rtYPos, int iIndex, int iQuantity, int tValue, int tSerial, int tSocket1, int tSocket2, int tSocket3)
{
    mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] = iIndex;
    mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1] = rtXPos;
    mMYINFO->mUseAvatar.aInventory[tPage][tIndex][2] = rtYPos;
    mMYINFO->mUseAvatar.aInventory[tPage][tIndex][3] = iQuantity;
    mMYINFO->mUseAvatar.aInventory[tPage][tIndex][4] = tValue;
    mMYINFO->mUseAvatar.aInventory[tPage][tIndex][5] = tSerial;
    mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][0] = tSocket1;
    mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][1] = tSocket2;
    mMYINFO->mUseAvatar.aInvenSocket[tPage][tIndex][2] = tSocket3;
}

typedef struct
{
    int tPage1;
    int tIndex1;
    int tPage2;
    int tIndex2;
    int tXPost2;
    int tYPost2;
} DEFAULT_PDATA_RECV0;

void PLAY::ProcessForData(int tResult, int tSort, BYTE tData[MAX_BROADCAST_DATA_SIZE], int tRuneValue)
{
    int i, tValue;
    char tString[1000];
    char tString01[1000] = { 0 };

    mMYINFO->mCheckSendItemPacket = 0;

    switch (tSort)
    {

        //[WORLD]->[INVENTORY]
#ifndef P201
    case 201:
    {
        ITEM_INFO* v47;
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            if (tResult == 2)
            {
                mBASICUI->Insert1(mMESSAGE->Return(2427));
            }
        }
        else
        {
            for (i = 0; i < MAX_ITEM_OBJECT && (!mITEM_OBJECT[i].mCheckValidState || mITEM_OBJECT[i].mServerIndex != r.tPage1 || mITEM_OBJECT[i].mUniqueNumber != r.tIndex1); ++i)
                ;
            if (i != MAX_ITEM_OBJECT)
            {
                v47 = mITEM->Search(mITEM_OBJECT[i].mDATA.iIndex);
                if (v47)
                {
                    if (v47->iSort == 1)
                    {
                        mMYINFO->mUseAvatar.aMoney += mITEM_OBJECT[i].mDATA.iQuantity;
                        mBASICUI->Insert1(118);
                    }
                    else if ( v47->iSort == 2 || v47->iSort == 99 )
                    {
                        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][0] = mITEM_OBJECT[i].mDATA.iIndex;
                        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][1] = r.tXPost2;
                        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][2] = r.tYPost2;
                        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][3] += mITEM_OBJECT[i].mDATA.iQuantity;
                        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][4] = 0;
                        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][5] = 0;
                        mBASICUI->Insert1(119);
                    }
                    else
                    {
                        if (v47->iSort == 25)
                        {
                            mBASICUI->Insert1(2396);
                        }
                        else
                        {
                            mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][0] = mITEM_OBJECT[i].mDATA.iIndex;
                            mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][1] = r.tXPost2;
                            mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][2] = r.tYPost2;
                            mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][3] = mITEM_OBJECT[i].mDATA.iQuantity;
                            mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][4] = mITEM_OBJECT[i].mDATA.iValue;
                            mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][5] = mITEM_OBJECT[i].mDATA.iSerialNumber;
                            mMYINFO->mUseAvatar.aInvenSocket[r.tPage2][r.tIndex2][0] = mITEM_OBJECT[i].mDATA.iSocketGem[0];
                            mMYINFO->mUseAvatar.aInvenSocket[r.tPage2][r.tIndex2][1] = mITEM_OBJECT[i].mDATA.iSocketGem[1];
                            mMYINFO->mUseAvatar.aInvenSocket[r.tPage2][r.tIndex2][2] = mITEM_OBJECT[i].mDATA.iSocketGem[2];
                            mBASICUI->Insert1(119);
                        }
                    }
                    mMYINFO->A013(mITEM_OBJECT[i].iLocation, 0, -1, 0, 0, 0, 0);
                    mITEM_OBJECT[i].Free();
                }
            }
        }
    }
    return;
#endif

    //[NPC]->[SKILL]
    //[TRIBE_4_NPC]->[SKILL]
#ifndef P202
    case 202:
    case 233:
    {
        SKILL_INFO* v54;
        NPC_SKILL_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (!tResult)
        {
            v54 = mSKILL->Search(r.sIndex);
            if (v54)
            {
                switch (v54->sType)
                {
                case 1:
                    for (i = 0; i < 10 && mMYINFO->mUseAvatar.aSkill[i][0] >= 1; ++i)
                        ;
                    if (i == 10)
                        return;
                    break;
                case 2:
                    for (i = 20; i < 30 && mMYINFO->mUseAvatar.aSkill[i][0] >= 1; ++i)
                        ;
                    if (i == 30)
                        return;
                    switch (v54->sAttackType)
                    {
                    case 2:
                        GSOUND::Play(&mGDATA->mSOUND_05[282], 0, 100, 1);
                        break;
                    case 3:
                        GSOUND::Play(&mGDATA->mSOUND_05[283], 0, 100, 1);
                        break;
                    case 4:
                        GSOUND::Play(&mGDATA->mSOUND_05[284], 0, 100, 1);
                        break;
                    case 5:
                        GSOUND::Play(&mGDATA->mSOUND_05[285], 0, 100, 1);
                        break;
                    }
                    break;
                case 3:
                    for (i = 10; i < 20 && mMYINFO->mUseAvatar.aSkill[i][0] >= 1; ++i)
                        ;
                    if (i != 20)
                    {
                        GSOUND::Play(&mGDATA->mSOUND_05[281], 0, 100, 1);
                        break;
                    }
                    for (i = 30; i < 40 && mMYINFO->mUseAvatar.aSkill[i][0] >= 1; ++i)
                        ;
                    if (i == 40)
                        return;
                    GSOUND::Play(&mGDATA->mSOUND_05[281], 0, 100, 1);
                    break;
                case 4:
                    for (i = 10; i < 20 && mMYINFO->mUseAvatar.aSkill[i][0] >= 1; ++i)
                        ;
                    if (i != 20)
                    {
                        GSOUND::Play(&mGDATA->mSOUND_05[281], 0, 100, 1);
                        break;
                    }
                    for (i = 30; i < 40 && mMYINFO->mUseAvatar.aSkill[i][0] >= 1; ++i)
                        ;
                    if (i == 40)
                        return;
                    GSOUND::Play(&mGDATA->mSOUND_05[281], 0, 100, 1);
                    break;
                }
                mMYINFO->mUseAvatar.aSkillPoint -= v54->sLearnSkillPoint;
                mMYINFO->mUseAvatar.aSkill[i][0] = v54->sIndex;
                mMYINFO->mUseAvatar.aSkill[i][1] = v54->sLearnSkillPoint;
                mBASICUI->Insert1(mMESSAGE->Return(134));
            }
        }
    }
    return;
#endif

    //[SKILL]->[UP]
#ifndef P203
    case 203:
    {
        SKILL_UP_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (!tResult)
        {
            GSOUND::Play(&mGDATA->mSOUND_05[288], 0, 100, 1);
            --mMYINFO->mUseAvatar.aSkillPoint;
            mSKILLUI[0].sLevel[r.tSkillIndex] = ++mMYINFO->mUseAvatar.aSkill[r.tSkillIndex][1];
        }
    }
    return;
#endif

    //[SKILL]->[UP]
#ifndef P204
    case 204:
    {
        SKILL_EMO_HOTKEY_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        if (r.tSkillSort == 1)
        {
            mCHOICEUI->NetworkOK();
            mMYINFO->mUseAvatar.aHotKey[r.tHotKeyPage][r.tHotKeyIndex][0] = mMYINFO->mUseAvatar.aSkill[r.tSkillIndex][0];
            mMYINFO->mUseAvatar.aHotKey[r.tHotKeyPage][r.tHotKeyIndex][1] = r.tSkillGrade;
            mMYINFO->mUseAvatar.aHotKey[r.tHotKeyPage][r.tHotKeyIndex][2] = 1;
            GSOUND::Play(&mGDATA->mSOUND_05[286], 0, 100, 1);
        }
        else if (r.tSkillSort == 2)
        {
            mCHOICEUI->NetworkOK();
            mMYINFO->mUseAvatar.aHotKey[r.tHotKeyPage][r.tHotKeyIndex][0] = r.tSkillIndex;
            mMYINFO->mUseAvatar.aHotKey[r.tHotKeyPage][r.tHotKeyIndex][1] = 0;
            mMYINFO->mUseAvatar.aHotKey[r.tHotKeyPage][r.tHotKeyIndex][2] = 2;
            GSOUND::Play(&mGDATA->mSOUND_05[286], 0, 100, 1);
        }
    }
    return;
#endif

    //[HOTKEY(SKILL,EMOTICON)]->[NO]
#ifndef P205
    case 205:
    {
        HOTKEY_SKILL_EMO_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aHotKey[r.tHotKeyPage][r.tHotKeyIndex][0] = 0;
        mMYINFO->mUseAvatar.aHotKey[r.tHotKeyPage][r.tHotKeyIndex][1] = 0;
        mMYINFO->mUseAvatar.aHotKey[r.tHotKeyPage][r.tHotKeyIndex][2] = 0;
        if (mMYINFO->mHotKeyPage == r.tHotKeyPage && mMYINFO->mHotKeyIndex == r.tHotKeyIndex)
            mMYINFO->mHotKeyIndex = -1;
        GSOUND::Play(&mGDATA->mSOUND_05[287], 0, 100, 1);
    }
    return;
#endif

    //[STAT+]
#ifndef P206
    case 206:
    {
        STAT_PLUS_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (!tResult)
        {
            switch (r.tStatSort)
            {
            case 1:
                ++mMYINFO->mUseAvatar.aStr;
                break;
            case 2:
                ++mMYINFO->mUseAvatar.aDex;
                break;
            case 3:
                ++mMYINFO->mUseAvatar.aVit;
                break;
            case 4:
                ++mMYINFO->mUseAvatar.aInt;
                break;
            case 5:
                mMYINFO->mUseAvatar.aStr += 5;
                break;
            case 6:
                mMYINFO->mUseAvatar.aDex += 5;
                break;
            case 7:
                mMYINFO->mUseAvatar.aVit += 5;
                break;
            case 8:
                mMYINFO->mUseAvatar.aInt += 5;
                break;
#ifdef USE_STAT_COMMAND
            case 9:
                mMYINFO->mUseAvatar.aStr += r.tAddValue;
                break;
            case 10:
                mMYINFO->mUseAvatar.aDex += r.tAddValue;
                break;
            case 11:
                mMYINFO->mUseAvatar.aVit += r.tAddValue;
                break;
            case 12:
                mMYINFO->mUseAvatar.aInt += r.tAddValue;
                break;
#endif
            }
#ifdef USE_STAT_COMMAND
            if (r.tStatSort >= 9 && r.tStatSort <= 12)
            {
                mMYINFO->mUseAvatar.aStatPoint -= r.tAddValue;
            }
#endif
            mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
            mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
        }
    }
    return;
#endif

    //[MONEY]->[NO] //NPC->TELEPORT
#ifndef P207
    case 207:
    {
        MONEY_NO_TELEPORT_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        mMYINFO->mUseAvatar.aMoney -= r.tMoney;
    }
    return;
#endif

    //[INVENTORY]->[INVENTORY]
#ifndef P208
    case 208:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][0] = mCHOICEUI->cInv[0];
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][1] = r.tXPost2;
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][2] = r.tYPost2;
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][3] += mCHOICEUI->cInv[3];
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][4] = mCHOICEUI->cInv[4];
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][5] = mCHOICEUI->cInv[5];
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage2][r.tIndex2][0] = mCHOICEUI->cInvSock[0];
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage2][r.tIndex2][1] = mCHOICEUI->cInvSock[1];
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage2][r.tIndex2][2] = mCHOICEUI->cInvSock[2];
        mMYINFO->mUseAvatar.aInvenExpireDate[r.tPage2][r.tIndex2] = mCHOICEUI->cInvExpire;
    }
    return;
#endif

    case 3000:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        switch (tResult)
        {
        case 10:
            mBASICUI->Insert1("[SYSTEM] There are no remaining stats to fill.");
            mCHOICEUI->NetworkNO();
            return;
        case 11:
            mBASICUI->Insert1("[SYSTEM] No stat should be empty.");
            mCHOICEUI->NetworkNO();
            return;
        case 13:
            mBASICUI->Insert1("[SYSTEM] Please select the slot you want to change..");
            mCHOICEUI->NetworkNO();
            return;
        case 14:
            mBASICUI->Insert1("[SYSTEM] The selected slot stat must not be empty.");
            mCHOICEUI->NetworkNO();
            return;
        }
        if (tResult == 12)
        {
            mCHOICEUI->NetworkOK();
            mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][4] = tRuneValue;

            if (mCHOICEUI->chInvenRune[3] - 1 > 0)
            {
                mMYINFO->mUseAvatar.aInventory[mCHOICEUI->cPageRune][mCHOICEUI->cIndexRune][0] = mCHOICEUI->chInvenRune[0];
                mMYINFO->mUseAvatar.aInventory[mCHOICEUI->cPageRune][mCHOICEUI->cIndexRune][1] = mCHOICEUI->chInvenRune[1];
                mMYINFO->mUseAvatar.aInventory[mCHOICEUI->cPageRune][mCHOICEUI->cIndexRune][2] = mCHOICEUI->chInvenRune[2];
                mMYINFO->mUseAvatar.aInventory[mCHOICEUI->cPageRune][mCHOICEUI->cIndexRune][3] = mCHOICEUI->chInvenRune[3] - 1;
                mMYINFO->mUseAvatar.aInventory[mCHOICEUI->cPageRune][mCHOICEUI->cIndexRune][4] = mCHOICEUI->chInvenRune[4];
                mMYINFO->mUseAvatar.aInventory[mCHOICEUI->cPageRune][mCHOICEUI->cIndexRune][5] = mCHOICEUI->chInvenRune[5];
                mMYINFO->mUseAvatar.aInvenSocket[mCHOICEUI->cPageRune][mCHOICEUI->cIndexRune][0] = mCHOICEUI->chInvenRune[6];
                mMYINFO->mUseAvatar.aInvenSocket[mCHOICEUI->cPageRune][mCHOICEUI->cIndexRune][1] = mCHOICEUI->chInvenRune[7];
                mMYINFO->mUseAvatar.aInvenSocket[mCHOICEUI->cPageRune][mCHOICEUI->cIndexRune][2] = mCHOICEUI->chInvenRune[8];
                mMYINFO->mUseAvatar.aInvenExpireDate[mCHOICEUI->cPageRune][mCHOICEUI->cIndexRune] = mCHOICEUI->chInvenRune[9];
            }
            else
            {
                mMYINFO->mUseAvatar.aInventory[mCHOICEUI->cPageRune][mCHOICEUI->cIndexRune][0] = 0;
                mMYINFO->mUseAvatar.aInventory[mCHOICEUI->cPageRune][mCHOICEUI->cIndexRune][1] = 0;
                mMYINFO->mUseAvatar.aInventory[mCHOICEUI->cPageRune][mCHOICEUI->cIndexRune][2] = 0;
                mMYINFO->mUseAvatar.aInventory[mCHOICEUI->cPageRune][mCHOICEUI->cIndexRune][3] = 0;
                mMYINFO->mUseAvatar.aInventory[mCHOICEUI->cPageRune][mCHOICEUI->cIndexRune][4] = 0;
                mMYINFO->mUseAvatar.aInventory[mCHOICEUI->cPageRune][mCHOICEUI->cIndexRune][5] = 0;
                mMYINFO->mUseAvatar.aInvenSocket[mCHOICEUI->cPageRune][mCHOICEUI->cIndexRune][0] = 0;
                mMYINFO->mUseAvatar.aInvenSocket[mCHOICEUI->cPageRune][mCHOICEUI->cIndexRune][1] = 0;
                mMYINFO->mUseAvatar.aInvenSocket[mCHOICEUI->cPageRune][mCHOICEUI->cIndexRune][2] = 0;
                mMYINFO->mUseAvatar.aInvenExpireDate[mCHOICEUI->cPageRune][mCHOICEUI->cIndexRune] = 0;
            }
            sprintf(tString01, "[SYSTEM] [%d] slot stat successfully changed.", mCBOXUI->selectedSlot);
            mBASICUI->Insert1(tString01);
            return;
        }
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();

        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][4] = tRuneValue;

        if (mCHOICEUI->chInventoryRune[3] - 1 > 0)
        {
            mMYINFO->mUseAvatar.aInventory[mCHOICEUI->cPage][mCHOICEUI->cIndex][0] = mCHOICEUI->chInventoryRune[0];
            mMYINFO->mUseAvatar.aInventory[mCHOICEUI->cPage][mCHOICEUI->cIndex][1] = mCHOICEUI->chInventoryRune[1];
            mMYINFO->mUseAvatar.aInventory[mCHOICEUI->cPage][mCHOICEUI->cIndex][2] = mCHOICEUI->chInventoryRune[2];
            mMYINFO->mUseAvatar.aInventory[mCHOICEUI->cPage][mCHOICEUI->cIndex][3] = mCHOICEUI->chInventoryRune[3] - 1;
            mMYINFO->mUseAvatar.aInventory[mCHOICEUI->cPage][mCHOICEUI->cIndex][4] = mCHOICEUI->chInventoryRune[4];
            mMYINFO->mUseAvatar.aInventory[mCHOICEUI->cPage][mCHOICEUI->cIndex][5] = mCHOICEUI->chInventoryRune[5];
            mMYINFO->mUseAvatar.aInvenSocket[mCHOICEUI->cPage][mCHOICEUI->cIndex][0] = mCHOICEUI->chInventoryRune[6];
            mMYINFO->mUseAvatar.aInvenSocket[mCHOICEUI->cPage][mCHOICEUI->cIndex][1] = mCHOICEUI->chInventoryRune[7];
            mMYINFO->mUseAvatar.aInvenSocket[mCHOICEUI->cPage][mCHOICEUI->cIndex][2] = mCHOICEUI->chInventoryRune[8];
            mMYINFO->mUseAvatar.aInvenExpireDate[mCHOICEUI->cPage][mCHOICEUI->cIndex] = mCHOICEUI->chInventoryRune[9];
        }
        mBASICUI->Insert1("[SYSTEM] Stat successfully added to Rune.");
    }
    return;

    //[INVENTORY]->[WORLD]
#ifndef P209
    case 209:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mBASICUI->Insert1(mMESSAGE->Return(122));
    }
    return;
#endif

    //[INVENTORY]->[EQUIP]
#ifndef P210
    case 210:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aEquip[r.tIndex2][0] = mCHOICEUI->cInv[0];
        mMYINFO->mUseAvatar.aEquip[r.tIndex2][1] = mCHOICEUI->cInv[3];
        mMYINFO->mUseAvatar.aEquip[r.tIndex2][2] = mCHOICEUI->cInv[4];
        mMYINFO->mUseAvatar.aEquip[r.tIndex2][3] = mCHOICEUI->cInv[5];
        mMYINFO->mUseAvatar.aEquipSocket[r.tIndex2][0] = mCHOICEUI->cInvSock[0];
        mMYINFO->mUseAvatar.aEquipSocket[r.tIndex2][1] = mCHOICEUI->cInvSock[1];
        mMYINFO->mUseAvatar.aEquipSocket[r.tIndex2][2] = mCHOICEUI->cInvSock[2];
        mMYINFO->mUseAvatar.aEquipExpireDate[r.tIndex2] = mCHOICEUI->cInvExpire;
        mAVATAR_OBJECT[0].mDATA.aEquipForView[r.tIndex2][0] = mMYINFO->mUseAvatar.aEquip[r.tIndex2][0];
        mAVATAR_OBJECT[0].mDATA.aEquipForView[r.tIndex2][1] = mMYINFO->mUseAvatar.aEquip[r.tIndex2][2];
        mAVATAR_OBJECT[0].mDATA.aAction.aType = 2 * mFACTOR->GetWeaponClass3();
        mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
        mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
        mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
    }
    return;
#endif

    //[INVENTORY]->[HOTKEY]
#ifndef P211
    case 211:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aHotKey[r.tPage2][r.tIndex2][0] = mCHOICEUI->cInv[0];
        mMYINFO->mUseAvatar.aHotKey[r.tPage2][r.tIndex2][1] += mCHOICEUI->cInv[3];
        mMYINFO->mUseAvatar.aHotKey[r.tPage2][r.tIndex2][2] = 3;
        GSOUND::Play(&mGDATA->mSOUND_05[286], 0, 100, 1);
    }
    return;
#endif

    //[INVENTORY]->[NPC-SHOP]
#ifndef P212
    case 212:
    {
        ITEM_INFO* v47;
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        v47 = mITEM->Search(mCHOICEUI->cInv[0]);
        if (v47)
        {
            if (v47->iSort == 2 || v47->iSort == 99)
                mMYINFO->mUseAvatar.aMoney += mCHOICEUI->cInv[3] * v47->iSellCost;
            else
                mMYINFO->mUseAvatar.aMoney += v47->iSellCost;
        }
    }
    return;
#endif

    //[EQUIP]->[INVENTORY]
#ifndef P213
    case 213:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][0] = mCHOICEUI->cInv[0];
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][1] = r.tXPost2;
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][2] = r.tYPost2;
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][3] = mCHOICEUI->cInv[1];
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][4] = mCHOICEUI->cInv[2];
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][5] = mCHOICEUI->cInv[3];
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage2][r.tIndex2][0] = mCHOICEUI->cInvSock[0];
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage2][r.tIndex2][1] = mCHOICEUI->cInvSock[1];
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage2][r.tIndex2][2] = mCHOICEUI->cInvSock[2];
        mMYINFO->mUseAvatar.aInvenExpireDate[r.tPage2][r.tIndex2] = mCHOICEUI->cInvExpire;
        mAVATAR_OBJECT[0].mDATA.aEquipForView[r.tIndex1][0] = 0;
        mAVATAR_OBJECT[0].mDATA.aEquipForView[r.tIndex1][1] = 0;
        mAVATAR_OBJECT[0].mDATA.aAction.aType = 2 * mFACTOR->GetWeaponClass3();
        mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
        mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
        if (mAVATAR_OBJECT[0].mDATA.aLifeValue > mFACTOR->GetMaxLife())
            mAVATAR_OBJECT[0].mDATA.aLifeValue = mFACTOR->GetMaxLife();
        mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
        if (mAVATAR_OBJECT[0].mDATA.aManaValue > mFACTOR->GetMaxMana())
            mAVATAR_OBJECT[0].mDATA.aManaValue = mFACTOR->GetMaxMana();
    }
    return;
#endif

    //[HOTKEY]->[INVENTORY]
#ifndef P214
    case 214:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][0] = mCHOICEUI->cInv[0];
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][1] = r.tXPost2;
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][2] = r.tYPost2;
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][3] += mCHOICEUI->cInv[1];
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][4] = 0;
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][5] = 0;
    }
    return;
#endif

    //[NPC-SHOP]->[INVENTORY] && RIGHT CLICK
#ifndef P215
    case 215:
    {
        ITEM_INFO* v47;
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        v47 = mITEM->Search(r.tIndex1);
        if (v47)
        {
            int tCost, tCostCP;

            #ifdef USE_WAR_POINT_SYSTEM
		    if ( WarPoint_NPC( mNPCUI->nInfo->nIndex ) )
		    {
                extern void WarPoint_GetPrice(int iIndex, int tQuantity, int* wp, int* cp);
                WarPoint_GetPrice(r.tIndex1, r.tQuantity1, &tCost, &tCostCP);
                mMYINFO->mUseAvatar.aWarPoint -= tCost;
                mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][0] = r.tIndex1;
                mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][1] = r.tXPost2;
                mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][2] = r.tYPost2;
                mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][3] += r.tQuantity1;

                if (r.tIndex1 >= 86700 && r.tIndex1 <= 86725)
                {
                    mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][4] = SetISIUIMValue(40, 12, 0);
                }
                else
                {
                    mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][4] = 0;
                }
                mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][5] = 0;
                mMYINFO->mUseAvatar.aKillOtherTribe -= tCostCP;
                mAVATAR_OBJECT[0].mDATA.aKillOtherTribe = mMYINFO->mUseAvatar.aKillOtherTribe;
                mBASICUI->Insert1( "[SYSTEM] The WP item was purchased." );
                return;
            }
            #endif

            if ( !CheckBuyCostFree( mMYINFO->mPresentZoneNumber, v47, r.tQuantity1, &tCost, &tCostCP ) )
            {
                return;
            }
            mMYINFO->mUseAvatar.aMoney -= tCost;
            mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][0] = r.tIndex1;
            mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][1] = r.tXPost2;
            mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][2] = r.tYPost2;
            mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][3] += r.tQuantity1;
            mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][4] = 0;
            mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][5] = 0;
            mMYINFO->mUseAvatar.aKillOtherTribe -= tCostCP;
            mAVATAR_OBJECT[0].mDATA.aKillOtherTribe = mMYINFO->mUseAvatar.aKillOtherTribe;
            mBASICUI->Insert1(142);
            if (r.tIndex1 == 2314)
                ++mMYINFO->unk_CE10;
        }
    }
    return;
#endif

    //[HOTKEY]->[HOTKEY]
#ifndef P216
    case 216:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aHotKey[r.tPage2][r.tIndex2][0] = mCHOICEUI->cInv[0];
        mMYINFO->mUseAvatar.aHotKey[r.tPage2][r.tIndex2][1] += mCHOICEUI->cInv[1];
        mMYINFO->mUseAvatar.aHotKey[r.tPage2][r.tIndex2][2] = mCHOICEUI->cInv[2];
    }
    return;
#endif

    //Drop money to world? "[SYSTEM] Silver Jeon has dropped."
#ifndef P217
    case 217:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mBASICUI->Insert1(238);
    }
    return;
#endif

    //[INVENTORY]->[TRADE]
#ifndef P218
    case 218:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aTrade[r.tIndex2][0] = mCHOICEUI->cInv[0];
        mMYINFO->mUseAvatar.aTrade[r.tIndex2][1] += mCHOICEUI->cInv[3];
        mMYINFO->mUseAvatar.aTrade[r.tIndex2][2] = mCHOICEUI->cInv[4];
        mMYINFO->mUseAvatar.aTrade[r.tIndex2][3] = mCHOICEUI->cInv[5];
        mMYINFO->mUseAvatar.aTradeSocket[r.tIndex2][0] = mCHOICEUI->cInvSock[0];
        mMYINFO->mUseAvatar.aTradeSocket[r.tIndex2][1] = mCHOICEUI->cInvSock[1];
        mMYINFO->mUseAvatar.aTradeSocket[r.tIndex2][2] = mCHOICEUI->cInvSock[2];
    }
    return;
#endif

    //[TRADE]->[INVENTORY]
#ifndef P219
    case 219:
        //[STORE]->[INVENTORY]
#ifndef P224
    case 224:
        //[SAVE]->[INVENTORY]
#ifndef P229
    case 229:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][0] = mCHOICEUI->cInv[0];
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][1] = r.tXPost2;
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][2] = r.tYPost2;
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][3] += mCHOICEUI->cInv[1];
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][4] = mCHOICEUI->cInv[2];
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][5] = mCHOICEUI->cInv[3];
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage2][r.tIndex2][0] = mCHOICEUI->cInvSock[0];
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage2][r.tIndex2][1] = mCHOICEUI->cInvSock[1];
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage2][r.tIndex2][2] = mCHOICEUI->cInvSock[2];
        mMYINFO->mUseAvatar.aInvenExpireDate[r.tPage2][r.tIndex2] = mCHOICEUI->cInvExpire;
    }
    return;
#endif
#endif
#endif

    //[TRADE]->[TRADE]
#ifndef P220
    case 220:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aTrade[r.tIndex2][0] = mCHOICEUI->cInv[0];
        mMYINFO->mUseAvatar.aTrade[r.tIndex2][1] += mCHOICEUI->cInv[1];
        mMYINFO->mUseAvatar.aTrade[r.tIndex2][2] = mCHOICEUI->cInv[2];
        mMYINFO->mUseAvatar.aTrade[r.tIndex2][3] = mCHOICEUI->cInv[3];
        mMYINFO->mUseAvatar.aTradeSocket[r.tIndex2][0] = mCHOICEUI->cInvSock[0];
        mMYINFO->mUseAvatar.aTradeSocket[r.tIndex2][1] = mCHOICEUI->cInvSock[1];
        mMYINFO->mUseAvatar.aTradeSocket[r.tIndex2][2] = mCHOICEUI->cInvSock[2];
    }
    return;
#endif

    //[INVENTORY_MONEY]->[TRADE_MONEY]
#ifndef P221
    case 221:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aTradeMoney += r.tQuantity1;
    }
    return;
#endif

    //[TRADE_MONEY]->[INVENTORY_MONEY]
#ifndef P222
    case 222:
        //[STORE_MONEY]->[INVENTORY_MONEY]
#ifndef P227
    case 227:
        //[SAVE_MONEY]->[INVENTORY_MONEY]
#ifndef P232
    case 232:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aMoney += r.tQuantity1;
    }
    return;
#endif
#endif
#endif

    //[INVENTORY]->[STORE]
#ifndef P223
    case 223:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aStoreItem[r.tPage2][r.tIndex2][0] = mCHOICEUI->cInv[0];
        mMYINFO->mUseAvatar.aStoreItem[r.tPage2][r.tIndex2][1] += mCHOICEUI->cInv[3];
        mMYINFO->mUseAvatar.aStoreItem[r.tPage2][r.tIndex2][2] = mCHOICEUI->cInv[4];
        mMYINFO->mUseAvatar.aStoreItem[r.tPage2][r.tIndex2][3] = mCHOICEUI->cInv[5];
        mMYINFO->mUseAvatar.aStoreSocket[r.tPage2][r.tIndex2][0] = mCHOICEUI->cInvSock[0];
        mMYINFO->mUseAvatar.aStoreSocket[r.tPage2][r.tIndex2][1] = mCHOICEUI->cInvSock[1];
        mMYINFO->mUseAvatar.aStoreSocket[r.tPage2][r.tIndex2][2] = mCHOICEUI->cInvSock[2];
        mMYINFO->mUseAvatar.aStoreExpireDate[r.tPage2][r.tIndex2] = mCHOICEUI->cInvExpire;
    }
    return;
#endif

    //[STORE]->[STORE]
#ifndef P225
    case 225:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aStoreItem[r.tPage2][r.tIndex2][0] = mCHOICEUI->cInv[0];
        mMYINFO->mUseAvatar.aStoreItem[r.tPage2][r.tIndex2][1] += mCHOICEUI->cInv[1];
        mMYINFO->mUseAvatar.aStoreItem[r.tPage2][r.tIndex2][2] = mCHOICEUI->cInv[2];
        mMYINFO->mUseAvatar.aStoreItem[r.tPage2][r.tIndex2][3] = mCHOICEUI->cInv[3];
        mMYINFO->mUseAvatar.aStoreSocket[r.tPage2][r.tIndex2][0] = mCHOICEUI->cInvSock[0];
        mMYINFO->mUseAvatar.aStoreSocket[r.tPage2][r.tIndex2][1] = mCHOICEUI->cInvSock[1];
        mMYINFO->mUseAvatar.aStoreSocket[r.tPage2][r.tIndex2][2] = mCHOICEUI->cInvSock[2];
        mMYINFO->mUseAvatar.aStoreExpireDate[r.tPage2][r.tIndex2] = mCHOICEUI->cInvExpire;
    }
    return;
#endif

    //[INVENTORY_MONEY]->[STORE_MONEY]
#ifndef P226
    case 226:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aStoreMoney += r.tQuantity1;
    }
    return;
#endif

    //[INVENTORY]->[SAVE]
#ifndef P228
    case 228:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.uSaveItem[r.tIndex2][0] = mCHOICEUI->cInv[0];
        mMYINFO->mUseAvatar.uSaveItem[r.tIndex2][1] += mCHOICEUI->cInv[3];
        mMYINFO->mUseAvatar.uSaveItem[r.tIndex2][2] = mCHOICEUI->cInv[4];
        mMYINFO->mUseAvatar.uSaveItem[r.tIndex2][3] = mCHOICEUI->cInv[5];
        mMYINFO->mUseAvatar.uSaveSocket[r.tIndex2][0] = mCHOICEUI->cInvSock[0];
        mMYINFO->mUseAvatar.uSaveSocket[r.tIndex2][1] = mCHOICEUI->cInvSock[1];
        mMYINFO->mUseAvatar.uSaveSocket[r.tIndex2][2] = mCHOICEUI->cInvSock[2];
        mMYINFO->mUseAvatar.uSaveExpireDate[r.tIndex2] = mCHOICEUI->cInvExpire;
    }
    return;
#endif

    //[SAVE]->[SAVE]
#ifndef P230
    case 230:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.uSaveItem[r.tIndex2][0] = mCHOICEUI->cInv[0];
        mMYINFO->mUseAvatar.uSaveItem[r.tIndex2][1] += mCHOICEUI->cInv[1];
        mMYINFO->mUseAvatar.uSaveItem[r.tIndex2][2] = mCHOICEUI->cInv[2];
        mMYINFO->mUseAvatar.uSaveItem[r.tIndex2][3] = mCHOICEUI->cInv[3];
        mMYINFO->mUseAvatar.uSaveSocket[r.tIndex2][0] = mCHOICEUI->cInvSock[0];
        mMYINFO->mUseAvatar.uSaveSocket[r.tIndex2][1] = mCHOICEUI->cInvSock[1];
        mMYINFO->mUseAvatar.uSaveSocket[r.tIndex2][2] = mCHOICEUI->cInvSock[2];
        mMYINFO->mUseAvatar.uSaveExpireDate[r.tIndex2] = mCHOICEUI->cInvExpire;
    }
    return;
#endif

    //[INVENTORY_MONEY]->[SAVE_MONEY]
#ifndef P231
    case 231:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.uSaveMoney += r.tQuantity1;
    }
    return;
#endif

    //Life Convert
#ifndef P234
    case 234:
    {
        MERIT_CP_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (!tResult)
        {
            switch (r.tValue)
            {
            case 1:
                --mMYINFO->mUseAvatar.aLifePotionConvertNum;
                break;
            case 2:
                --mMYINFO->mUseAvatar.aLifePotionConvertNum;
                break;
            case 3:
                --mMYINFO->mUseAvatar.aManaPotionConvertNum;
                break;
            }
        }
    }
    return;
#endif

    //[Merit]->[CP]
#ifndef P235
    case 235:
    {
        MERIT_CP_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            if (tResult == 1)
            {
                mBASICUI->Insert1(2290);
            }
        }
        else
        {
            mMYINFO->mUseAvatar.aKillOtherTribe += r.tValue;
            mAVATAR_OBJECT[0].mDATA.aKillOtherTribe += r.tValue;
            mMYINFO->mUseAvatar.aTeacherPoint -= 100000 * r.tValue;
            mBASICUI->Insert1(832);
        }
    }
    return;
#endif

    //[CP]->[EXCHANGE]
#ifndef P236
    case 236:
    {
        if (tResult)
        {
            if (tResult == 1)
            {
                mBASICUI->Insert1(880);
            }
        }
        else
        {
            mMYINFO->mUseAvatar.aKillOtherTribe -= 30;
            mAVATAR_OBJECT[0].mDATA.aKillOtherTribe -= 30;
            mBASICUI->Insert1(872);
        }
    }
    return;
#endif

    //[PLAYTIME]->[TEACHPOINT]
#ifndef P237
    case 237:
    {
        if (!tResult)
        {
            mMYINFO->mUseAvatar.aTeacherPoint += 694 * mMYINFO->mUseAvatar.aPlayTimeEvent;
            mMYINFO->mUseAvatar.aPlayTimeEvent = 0;
            mBASICUI->Insert1(1281);
        }
    }
    return;
#endif

    //[PLAYTIME3]->[TEACHPOINT]
#ifndef P238
    case 238:
    {
        if (!tResult)
        {
            mMYINFO->mUseAvatar.aTeacherPoint += 1388 * mMYINFO->mUseAvatar.aPlayTime3;
            mMYINFO->mUseAvatar.aPlayTime3 = 0;
            mBASICUI->Insert1(1371);
        }
    }
    return;
#endif

    //Buy? "[SYSTEM] An item purchased."
#ifndef P239
    case 239:
    {
        ITEM_INFO* v47;
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        v47 = mITEM->Search(r.tIndex1);
        if (v47)
        {
            if (v47->iSort == 2 || v47->iSort == 99)
                mMYINFO->mUseAvatar.aMoney -= r.tQuantity1 * v47->iBuyCost;
            else
                mMYINFO->mUseAvatar.aMoney -= v47->iBuyCost;
            mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][0] = r.tIndex1;
            mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][1] = r.tXPost2;
            mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][2] = r.tYPost2;
            mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][3] += r.tQuantity1;
            mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][4] = 0;
            mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][5] = 0;
            mMYINFO->mUseAvatar.aKillOtherTribe -= v47->iBuyCost2;
            mAVATAR_OBJECT[0].mDATA.aKillOtherTribe = mMYINFO->mUseAvatar.aKillOtherTribe;
            mBASICUI->Insert1(142);
        }
    }
    return;
#endif

    //[1B_INVENTORY_MONEY]->[1B_TRADE_MONEY]
#ifndef P240
    case 240:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aBigTradeMoney += r.tQuantity1;
    }
    return;
#endif

    //[1B_INVENTORY_MONEY]->[1B_STORE_MONEY]
#ifndef P241
    case 241:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aBigStoreMoney += r.tQuantity1;
    }
    return;
#endif

    //[1B_INVENTORY]->[1B_SAVE_MONEY]
#ifndef P242
    case 242:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.uBigSaveMoney += r.tQuantity1;
    }
    return;
#endif

    //[1B_TRADE_MONEY]->[1B_INVENTORY_MONEY]
#ifndef P243
    case 243:
        //[1B_STORE_MONEY]->[1B_INVENTORY_MONEY]
#ifndef P244
    case 244:
        //[1B_SAVE_MONEY]->[1B_INVENTORY_MONEY]
#ifndef P245
    case 245:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aBigMoney += r.tQuantity1;
    }
    return;
#endif
#endif
#endif

    //[INVENTORY_MONEY]->[1B_INVENTORY_MONEY]
#ifndef P246
    case 246:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aBigMoney += r.tQuantity1 / 1000000000;
    }
    return;
#endif

    //[1B_INVENTORY_MONEY]->[INVENTORY_MONEY]
#ifndef P247
    case 247:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aMoney += 1000000000 * r.tQuantity1;
    }
    return;
#endif

    //[STORE]->[INVENTORY] RIGHT CLICK
#ifndef P248
    case 248:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][0] = mMYINFO->mUseAvatar.aStoreItem[r.tPage1][r.tIndex1][0];
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][1] = r.tXPost2;
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][2] = r.tYPost2;
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][3] += mMYINFO->mUseAvatar.aStoreItem[r.tPage1][r.tIndex1][1];
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][4] = mMYINFO->mUseAvatar.aStoreItem[r.tPage1][r.tIndex1][2];
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][5] = mMYINFO->mUseAvatar.aStoreItem[r.tPage1][r.tIndex1][3];
        mMYINFO->mUseAvatar.aStoreItem[r.tPage1][r.tIndex1][0] = 0;
        mMYINFO->mUseAvatar.aStoreItem[r.tPage1][r.tIndex1][1] = 0;
        mMYINFO->mUseAvatar.aStoreItem[r.tPage1][r.tIndex1][2] = 0;
        mMYINFO->mUseAvatar.aStoreItem[r.tPage1][r.tIndex1][3] = 0;
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage2][r.tIndex2][0] = mMYINFO->mUseAvatar.aStoreSocket[r.tPage1][r.tIndex1][0];
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage2][r.tIndex2][1] = mMYINFO->mUseAvatar.aStoreSocket[r.tPage1][r.tIndex1][1];
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage2][r.tIndex2][2] = mMYINFO->mUseAvatar.aStoreSocket[r.tPage1][r.tIndex1][2];
        mMYINFO->mUseAvatar.aStoreSocket[r.tPage1][r.tIndex1][0] = 0;
        mMYINFO->mUseAvatar.aStoreSocket[r.tPage1][r.tIndex1][1] = 0;
        mMYINFO->mUseAvatar.aStoreSocket[r.tPage1][r.tIndex1][2] = 0;
        mMYINFO->mUseAvatar.aInvenExpireDate[r.tPage2][r.tIndex2] = mMYINFO->mUseAvatar.aStoreExpireDate[r.tPage1][r.tIndex1];
        mMYINFO->mUseAvatar.aStoreExpireDate[r.tPage1][r.tIndex1] = 0;
    }
    return;
#endif

    //[SAVE]->[INVENTORY] RIGHT CLICK
#ifndef P249
    case 249:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][0] = mMYINFO->mUseAvatar.uSaveItem[r.tIndex1][0];
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][1] = r.tXPost2;
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][2] = r.tYPost2;
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][3] += mMYINFO->mUseAvatar.uSaveItem[r.tIndex1][1];
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][4] = mMYINFO->mUseAvatar.uSaveItem[r.tIndex1][2];
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][5] = mMYINFO->mUseAvatar.uSaveItem[r.tIndex1][3];
        mMYINFO->mUseAvatar.uSaveItem[r.tIndex1][0] = 0;
        mMYINFO->mUseAvatar.uSaveItem[r.tIndex1][1] = 0;
        mMYINFO->mUseAvatar.uSaveItem[r.tIndex1][2] = 0;
        mMYINFO->mUseAvatar.uSaveItem[r.tIndex1][3] = 0;
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage2][r.tIndex2][0] = mMYINFO->mUseAvatar.uSaveSocket[r.tIndex1][0];
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage2][r.tIndex2][1] = mMYINFO->mUseAvatar.uSaveSocket[r.tIndex1][1];
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage2][r.tIndex2][2] = mMYINFO->mUseAvatar.uSaveSocket[r.tIndex1][2];
        mMYINFO->mUseAvatar.uSaveSocket[r.tIndex1][0] = 0;
        mMYINFO->mUseAvatar.uSaveSocket[r.tIndex1][1] = 0;
        mMYINFO->mUseAvatar.uSaveSocket[r.tIndex1][2] = 0;
        mMYINFO->mUseAvatar.aInvenExpireDate[r.tPage2][r.tIndex2] = mMYINFO->mUseAvatar.uSaveExpireDate[r.tIndex1];
        mMYINFO->mUseAvatar.uSaveExpireDate[r.tIndex1] = 0;
    }
    return;
#endif

    //[INVENTORY]->[STORE] RIGHT CLICK
#ifndef P250
    case 250:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aStoreItem[r.tPage2][r.tIndex2][0] = mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][0];
        mMYINFO->mUseAvatar.aStoreItem[r.tPage2][r.tIndex2][1] += mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][3];
        mMYINFO->mUseAvatar.aStoreItem[r.tPage2][r.tIndex2][2] = mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][4];
        mMYINFO->mUseAvatar.aStoreItem[r.tPage2][r.tIndex2][3] = mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][5];
        mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][0] = 0;
        mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][1] = 0;
        mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][2] = 0;
        mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][3] = 0;
        mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][4] = 0;
        mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][5] = 0;
        mMYINFO->mUseAvatar.aStoreSocket[r.tPage2][r.tIndex2][0] = mMYINFO->mUseAvatar.aInvenSocket[r.tPage1][r.tIndex1][0];
        mMYINFO->mUseAvatar.aStoreSocket[r.tPage2][r.tIndex2][1] = mMYINFO->mUseAvatar.aInvenSocket[r.tPage1][r.tIndex1][1];
        mMYINFO->mUseAvatar.aStoreSocket[r.tPage2][r.tIndex2][2] = mMYINFO->mUseAvatar.aInvenSocket[r.tPage1][r.tIndex1][2];
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage1][r.tIndex1][0] = 0;
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage1][r.tIndex1][1] = 0;
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage1][r.tIndex1][2] = 0;
        mMYINFO->mUseAvatar.aStoreExpireDate[r.tPage2][r.tIndex2] = mMYINFO->mUseAvatar.aInvenExpireDate[r.tPage1][r.tIndex1];
        mMYINFO->mUseAvatar.aInvenExpireDate[r.tPage1][r.tIndex1] = 0;
    }
    return;
#endif

    //[INVENTORY]->[STORE] RIGHT CLICK
#ifndef P251
    case 251:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.uSaveItem[r.tIndex2][0] = mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][0];
        mMYINFO->mUseAvatar.uSaveItem[r.tIndex2][1] += mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][3];
        mMYINFO->mUseAvatar.uSaveItem[r.tIndex2][2] = mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][4];
        mMYINFO->mUseAvatar.uSaveItem[r.tIndex2][3] = mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][5];
        mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][0] = 0;
        mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][1] = 0;
        mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][2] = 0;
        mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][3] = 0;
        mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][4] = 0;
        mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][5] = 0;
        mMYINFO->mUseAvatar.uSaveSocket[r.tIndex2][0] = mMYINFO->mUseAvatar.aInvenSocket[r.tPage1][r.tIndex1][0];
        mMYINFO->mUseAvatar.uSaveSocket[r.tIndex2][1] = mMYINFO->mUseAvatar.aInvenSocket[r.tPage1][r.tIndex1][1];
        mMYINFO->mUseAvatar.uSaveSocket[r.tIndex2][2] = mMYINFO->mUseAvatar.aInvenSocket[r.tPage1][r.tIndex1][2];
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage1][r.tIndex1][0] = 0;
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage1][r.tIndex1][1] = 0;
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage1][r.tIndex1][2] = 0;
        mMYINFO->mUseAvatar.uSaveExpireDate[r.tIndex2] = mMYINFO->mUseAvatar.aInvenExpireDate[r.tPage1][r.tIndex1];
        mMYINFO->mUseAvatar.aInvenExpireDate[r.tPage1][r.tIndex1] = 0;
    }
    return;
#endif

    //[INVENTORY]->[NPC-SHOP] RIGHT CLICK
#ifndef P252
    case 252:
    {
        ITEM_INFO* v47;
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        v47 = mITEM->Search(mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][0]);
        if (v47)
        {
            if (v47->iSort == 2 || v47->iSort == 99)
                mMYINFO->mUseAvatar.aMoney += mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][3] * v47->iSellCost;
            else
                mMYINFO->mUseAvatar.aMoney += v47->iSellCost;
            mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][0] = 0;
            mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][1] = 0;
            mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][2] = 0;
            mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][3] = 0;
            mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][4] = 0;
            mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][5] = 0;
            mBASICUI->Insert1(141);
        }
    }
    return;
#endif

    //[INVENTORY]->[HOTKEY] RIGHT CLICK
#ifndef P253
    case 253:
    {
        DEFAULT_PDATA_RECV r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aHotKey[r.tPage2][r.tIndex2][0] = mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][0];
        mMYINFO->mUseAvatar.aHotKey[r.tPage2][r.tIndex2][1] += mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][3];
        mMYINFO->mUseAvatar.aHotKey[r.tPage2][r.tIndex2][2] = 3;
        mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][0] = 0;
        mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][1] = 0;
        mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][2] = 0;
        mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][3] = 0;
        mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][4] = 0;
        mMYINFO->mUseAvatar.aInventory[r.tPage1][r.tIndex1][5] = 0;
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage1][r.tIndex1][0] = 0;
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage1][r.tIndex1][1] = 0;
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage1][r.tIndex1][2] = 0;
        GSOUND::Play(&mGDATA->mSOUND_05[286], 0, 100, 1);
    }
    return;
#endif

    //[INVENTORY]->[PET INVENTORY]
#ifndef P254
    case 254:
    {
        DEFAULT_PDATA_RECV0 r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aPetBag[r.tIndex2] = mCHOICEUI->cInv[0];
    }
    return;
#endif

    //[PET INVENTORY]->[INVENTORY]
#ifndef P255
    case 255:
    {
        DEFAULT_PDATA_RECV0 r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][0] = mCHOICEUI->cInv[0];
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][1] = r.tXPost2;
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][2] = r.tYPost2;
        #ifdef USE_MATS_999
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][3] += 1;
        #else
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][3] = 0;
        #endif
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][4] = 0;
        mMYINFO->mUseAvatar.aInventory[r.tPage2][r.tIndex2][5] = 0;
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage2][r.tIndex2][0] = 0;
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage2][r.tIndex2][1] = 0;
        mMYINFO->mUseAvatar.aInvenSocket[r.tPage2][r.tIndex2][2] = 0;
    }
    return;
#endif

    //[PET INVENTORY]->[PET INVENTORY]
#ifndef P256
    case 256:
    {
        DEFAULT_PDATA_RECV0 r;
        CopyMemory(&r, tData, sizeof(r));
        if (tResult)
        {
            mCHOICEUI->NetworkNO();
            return;
        }
        mCHOICEUI->NetworkOK();
        mMYINFO->mUseAvatar.aPetBag[r.tIndex2] = mCHOICEUI->cInv[0];
    }
    return;
#endif

    case 501://[GM]-HIDE
        return;
    case 502://[GM]-SHOW
        return;
    case 503://[GM]-EXP
        return;
    case 504://[GM]-MONEY
        return;
    case 505://[GM]-ITEM
    case 523://[GM]-ITEM
        return;
    case 506://[GM]-MONCALL
        return;
        //case 507://[GM]-MOVE
        //    return;
    case 508://[GM]-DIE
        return;
    case 509://[GM]-MAX
        return;
    case 510://[GM]-TRIBE
        return;
    case 511://[GM]-EQUIP
        mMYINFO->mUseAvatar.aSpecialState = 1;
        mAVATAR_OBJECT[0].mDATA.aSpecialState = 1;
        return;
    case 512://[GM]-UNEQUIP
        mMYINFO->mUseAvatar.aSpecialState = 0;
        mAVATAR_OBJECT[0].mDATA.aSpecialState = 0;
        return;
    case 513://[GM]-FIND
        return;
    case 514://[GM]-CALL
        return;
    case 515://[GM]-MOVE
        return;
    case 516://[GM]-NCHAT
        return;
    case 517://[GM]-YCHAT
        return;
    case 518://[GM]-KICK
        return;
    case 519://[GM]-BLOCK
        return;
    case 520://[GM]-TRIBEBANK
    {
        if (tResult == 0)
        {
            mBASICUI->Insert1("TribeBank additional Money will be saved in 10 min", 2u);
        }
        else if (tResult == 1)
        {
            mBASICUI->Insert1("Tribe Number Error 1~4(Server)", 2u);
        }
        else if (tResult == 2)
        {
            mBASICUI->Insert1("Invalid Money 1~1000000000(Server)", 2u);
        }
    }
    return;
    case 521://[GM]-LEVEL
    {
        if (tResult)
        {
            mBASICUI->Insert1("GM Command Error");
            return;
        }
        GM_LEVEL_RECV* r = (GM_LEVEL_RECV*)tData;
        if (r->tLevel <= MAX_LIMIT_LEVEL_NUM)
        {
            mMYINFO->mUseAvatar.aLevel1 = r->tLevel;
            mMYINFO->mUseAvatar.aLevel2 = 0;
            mMYINFO->mUseAvatar.aRebirthNum = 0;
            mMYINFO->mUseAvatar.aExp1 = mLEVEL->ReturnLevelFactor1(r->tLevel);
            mMYINFO->mUseAvatar.aExp2 = 0;
        }
        else if (r->tLevel <= (MAX_LIMIT_LEVEL_NUM + MAX_LIMIT_HIGH_LEVEL_NUM))
        {
            mMYINFO->mUseAvatar.aLevel1 = MAX_LIMIT_LEVEL_NUM;
            mMYINFO->mUseAvatar.aLevel2 = r->tLevel - MAX_LIMIT_LEVEL_NUM;
            mMYINFO->mUseAvatar.aRebirthNum = 0;
            mMYINFO->mUseAvatar.aExp1 = MAX_NUMBER_SIZE;
            mMYINFO->mUseAvatar.aExp2 = mLEVEL->ReturnHighExpValue(mMYINFO->mUseAvatar.aLevel2);
        }
        else if (r->tLevel <= (MAX_LIMIT_LEVEL_NUM + MAX_LIMIT_HIGH_LEVEL_NUM + MAX_LIMIT_HIGH_LEVEL_NUM))
        {
            mMYINFO->mUseAvatar.aLevel1 = MAX_LIMIT_LEVEL_NUM;
            mMYINFO->mUseAvatar.aLevel2 = MAX_LIMIT_HIGH_LEVEL_NUM;
            mMYINFO->mUseAvatar.aRebirthNum = r->tLevel - (MAX_LIMIT_LEVEL_NUM + MAX_LIMIT_HIGH_LEVEL_NUM);
            mMYINFO->mUseAvatar.aExp1 = MAX_NUMBER_SIZE;
            mMYINFO->mUseAvatar.aExp2 = mLEVEL->ReturnHighExpValue(mMYINFO->mUseAvatar.aLevel2);
        }
        else
        {
            return;
        }
        mAVATAR_OBJECT[0].mDATA.aLevel1 = mMYINFO->mUseAvatar.aLevel1;
        mAVATAR_OBJECT[0].mDATA.aLevel2 = mMYINFO->mUseAvatar.aLevel2;
        mAVATAR_OBJECT[0].mDATA.aRebirthNum = mMYINFO->mUseAvatar.aRebirthNum;
        mAVATAR_OBJECT[0].mDATA.aLifeValue = mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
        mAVATAR_OBJECT[0].mDATA.aManaValue = mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
    }
    return;
    case 522://[GM]-EDIT STR-DEX-VIT-INT
    {
        int v50, tValue;
        CopyMemory(&v50, tData, 4);
        CopyMemory(&tValue, tData + 4, 4);
        if (!tResult)
        {
            switch (v50)
            {
            case 1:
                mMYINFO->mUseAvatar.aStr = tValue;
                break;
            case 2:
                mMYINFO->mUseAvatar.aDex = tValue;
                break;
            case 3:
                mMYINFO->mUseAvatar.aVit = tValue;
                break;
            case 4:
                mMYINFO->mUseAvatar.aInt = tValue;
                break;
            }
            mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
            mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
        }
    }
    return;
    case 524://[GM]-G12
    {
        if (tResult)
        {
            mBASICUI->Insert1("GM Command Error");
            return;
        }
        mMYINFO->mUseAvatar.aLevel1 = 145;
        mMYINFO->mUseAvatar.aLevel2 = 12;
        mMYINFO->mUseAvatar.aExp1 = 2000000000;
        mMYINFO->mUseAvatar.aExp2 = 0;
        mAVATAR_OBJECT[0].mDATA.aLevel1 = 145;
        mAVATAR_OBJECT[0].mDATA.aLevel2 = 12;
    }
    return;
    case 525: //[GM]-USE ITEM
    {
        int j, v42, tPage1;
        int tIndex[MAX_INVENTORY_SLOT_NUM];
        if (tResult)
        {
            mBASICUI->Insert1("GM Command Error");
        }
        else
        {
            v42 = 0;
            memset(tIndex, 0, sizeof(tIndex));
            CopyMemory(&tValue, tData, 4);
            CopyMemory(&tPage1, tData + 4, 4);
            if (mITEM->Search(tValue) && tPage1 >= 1 && tPage1 <= 2)
            {
                for (i = 0; i < tPage1; ++i)
                {
                    for (j = 0; j < MAX_INVENTORY_SLOT_NUM; ++j)
                    {
                        if (mMYINFO->mUseAvatar.aInventory[i][j][0] == tValue)
                        {
                            tIndex[2 * v42] = i;
                            tIndex[2 * v42++ + 1] = j;
                        }
                    }
                }
                for (i = 0; i < v42; i++)
                    mTRANSFER->T_USE_INVENTORY_ITEM_SEND(tIndex[2 * i], tIndex[2 * i + 1], tValue);
            }
            else
            {
                mBASICUI->Insert1("GM Command Error", mFONTCOLOR[0].mSystemColor[0]);
            }
        }
    }
    return;
    case 526://[GM]-DEL ITEM
    {
        int k, tPage1;
        if (tResult)
        {
            mBASICUI->Insert1("GM Command Error. Empty Inventory!");
        }
        else
        {
            CopyMemory(&tPage1, tData, 4);
            if (tPage1 >= 1 && tPage1 <= 2)
            {
                for (i = 0; i < tPage1; ++i)
                {
                    for (k = 0; k < MAX_INVENTORY_SLOT_NUM; ++k)
                    {
                        if (mMYINFO->mUseAvatar.aInventory[i][k][0])
                        {
                            mMYINFO->mUseAvatar.aInventory[i][k][0] = 0;
                            mMYINFO->mUseAvatar.aInventory[i][k][1] = 0;
                            mMYINFO->mUseAvatar.aInventory[i][k][2] = 0;
                            mMYINFO->mUseAvatar.aInventory[i][k][3] = 0;
                            mMYINFO->mUseAvatar.aInventory[i][k][4] = 0;
                            mMYINFO->mUseAvatar.aInventory[i][k][5] = 0;
                            mMYINFO->mUseAvatar.aInvenSocket[i][k][0] = 0;
                            mMYINFO->mUseAvatar.aInvenSocket[i][k][1] = 0;
                            mMYINFO->mUseAvatar.aInvenSocket[i][k][2] = 0;
                        }
                    }
                }
            }
            else
            {
                mBASICUI->Insert1("GM Command Error");
            }
        }
    }
    return;
    case 527://[GM]-MON KILL
    {
        CopyMemory(&tValue, tData, 4);
        if (tValue)
        {
            sprintf(tString, "%d Kill Monster", tValue);
            mBASICUI->Insert1(tString);
        }
        else
        {
            mBASICUI->Insert1("No Monster!");
        }
    }
    return;
    case 528://[GM]??
        return;
    case 529://[GM]??
    {
        if (tResult)
            mBASICUI->Insert1("Commend Error!!");
        CopyMemory(&tValue, tData, 4);
        sprintf(tString, "%d Kill User", tValue);
        mBASICUI->Insert1(tString);
    }
    return;
    case 530://[GM]??
        return;

#define MY_PLAY_DATA
#ifdef MY_PLAY_DATA
    case 598:
    {
        if (tResult)
            return;
        GM_SETPVPPOINT* r = (GM_SETPVPPOINT*)tData;
        if (r->tDuleNo == 1)
        {
            mMYINFO_Pvp_Point1 = r->tPoint;
        }
        else if (r->tDuleNo == 2)
        {
            mMYINFO_Pvp_Point2 = r->tPoint;
        }
    }
    return;
    case 599:
    {
        if (tResult)
            return;
        GM_CALLPVP* r = (GM_CALLPVP*)tData;
        if (r->tDuleNo == 1)
        {
            strcpy(mMYINFO_Pvp_Name1, r->tAvatarName);
        }
        else if (r->tDuleNo == 2)
        {
            strcpy(mMYINFO_Pvp_Name2, r->tAvatarName);
        }
    }
    return;
    case 600:
    case 601:
    case 602:
    case 603:
    case 604:
    {
        if (tResult)
        {
            if (mMYINFO->mUserSort >= 1)
                mBASICUI->Insert1("GM Command Error!!!", 2);
        }
        else if (mMYINFO->mUserSort >= 1)
        {
            mBASICUI->Insert1("GM Command OK!!!", 2);
        }
    }
    return;
    case 700:
    {
        GM_PETEXP* r = (GM_PETEXP*)tData;
        ITEM_INFO* tITEM_INFO = mITEM->Search(r->tPetID);
        if (tITEM_INFO && tITEM_INFO->iSort == 22)
        {
            mMYINFO->mUseAvatar.aEquip[EPET][2] = r->tPetExp;
            mAVATAR_OBJECT[0].mDATA.aEquipForView[EPET][1] = r->tPetExp;
        }
    }
    return;
    case 701:
    {
        GM_CLEAR_INVENTORY* r = (GM_CLEAR_INVENTORY*)tData;
        int tClearPage1 = 0;
        int tClearPage2 = 0;
        tClearPage1 = r->tPage;
        tClearPage2 = r->tPage + 1;
        if (tClearPage1 < 0 || tClearPage1 >= 2)
        {
            tClearPage1 = 0;
            tClearPage2 = 2;
        }
        for (int index01 = tClearPage1; index01 < tClearPage2; index01++)
        {
            for (int index02 = 0; index02 < MAX_INVENTORY_SLOT_NUM; index02++)
            {
                ZeroMemory(&mMYINFO->mUseAvatar.aInventory[index01][index02][0], sizeof(int) * 6);
                ZeroMemory(&mMYINFO->mUseAvatar.aInvenSocket[index01][index02][0], sizeof(int) * 3);
            }
        }
    }
    return;
#endif

    }
}

#define dfwrite( value ) s->value = value
void ProcessDefault(BYTE tData[MAX_BROADCAST_DATA_SIZE], int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    DEFAULT_PDATA_RECV* s = (DEFAULT_PDATA_RECV*)tData;
    dfwrite(tPage1);
    dfwrite(tIndex1);
    dfwrite(tQuantity1);
    dfwrite(tPage2);
    dfwrite(tIndex2);
    dfwrite(tXPost2);
    dfwrite(tYPost2);
}

BOOL PLAY::PROCESS_DATA_SEND_201(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(201, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_202(int nIndex, int sIndex)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(&tData[0], &nIndex, 4);
    CopyMemory(&tData[4], &sIndex, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(202, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_203(int tSkillIndex)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(&tData[0], &tSkillIndex, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(203, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_204(int tSkillSort, int tSkillIndex, int tSkillGrade, int tHotKeyPage, int tHotKeyIndex)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};

    CopyMemory(&tData[0], &tSkillSort, 4);
    CopyMemory(&tData[4], &tSkillIndex, 4);
    CopyMemory(&tData[8], &tSkillGrade, 4);
    CopyMemory(&tData[12], &tHotKeyPage, 4);
    CopyMemory(&tData[16], &tHotKeyIndex, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(204, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_205(int tHotKeyPage, int tHotKeyIndex)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};

    CopyMemory(&tData[0], &tHotKeyPage, 4);
    CopyMemory(&tData[4], &tHotKeyIndex, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(205, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_206(int tStatSort)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(tData, &tStatSort, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(206, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_207(int tMoney)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(tData, &tMoney, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(207, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_208(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(208, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_RUNE(
    int tPage1,
    int tIndex1,
    int tQuantity1,
    int tPage2,
    int tIndex2,
    int tXPost2,
    int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = { 0 };
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(3000, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_209(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(209, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_210(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(210, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_211(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(211, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_212(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    //if (IsValidCostume(mMYINFO->mUseAvatar.aInventory[tPage1][tIndex1][0])) {
    //    mCHOICEUI->m01Active = 0;
    //    mMYINFO->mCheckSendItemPacket = 0;
    //    mBASICUI->Insert1(152);
    //    return 1;
    //}
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(212, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_213(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(213, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_214(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(214, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_215(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(215, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_216(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(216, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_217(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(217, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_218(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(218, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_219(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(219, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_220(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(220, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_221(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(221, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_222(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(222, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_223(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(223, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_224(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(224, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_225(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(225, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_226(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(226, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_227(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(227, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_228(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(228, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_229(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(229, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_230(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(230, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_231(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(231, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_232(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(232, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_233(int nIndex, int sIndex)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(&tData[0], &nIndex, 4);
    CopyMemory(&tData[4], &sIndex, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(233, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_234(int tValue)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(tData, &tValue, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(234, tData);
}


BOOL PLAY::PROCESS_DATA_SEND_235(int tValue)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(tData, &tValue, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(235, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_236(void)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    return mTRANSFER->T_PROCESS_DATA_SEND(236, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_237(void)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    return mTRANSFER->T_PROCESS_DATA_SEND(237, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_238(void)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    return mTRANSFER->T_PROCESS_DATA_SEND(238, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_239(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(239, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_240(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(240, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_241(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(241, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_242(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(242, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_243(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(243, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_244(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(244, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_245(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(245, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_246(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(246, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_247(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(247, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_248(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(248, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_249(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(249, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_250(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(250, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_251(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(251, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_252(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    //if (IsValidCostume(mMYINFO->mUseAvatar.aInventory[tPage1][tIndex1][0])) {
    //    mCHOICEUI->m01Active = 0;
    //    mMYINFO->mCheckSendItemPacket = 0;
    //    mBASICUI->Insert1(152);
    //    return 1;
    //}
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(252, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_253(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, tYPost2);
    return mTRANSFER->T_PROCESS_DATA_SEND(253, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_254(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, 0);
    return mTRANSFER->T_PROCESS_DATA_SEND(254, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_255(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, 0);
    return mTRANSFER->T_PROCESS_DATA_SEND(255, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_256(int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    ProcessDefault(tData, tPage1, tIndex1, tQuantity1, tPage2, tIndex2, tXPost2, 0);
    return mTRANSFER->T_PROCESS_DATA_SEND(256, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_501(void)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    return mTRANSFER->T_PROCESS_DATA_SEND(501, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_502(void)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    return mTRANSFER->T_PROCESS_DATA_SEND(502, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_503(int a1, int a2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(&tData[0], &a1, 4);
    CopyMemory(&tData[4], &a2, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(503, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_504(int a1)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(&tData[0], &a1, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(504, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_333(int a1)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = { 0 };
    CopyMemory(&tData[0], &a1, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(333, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_505(int a1)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(&tData[0], &a1, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(505, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_506(int a1)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(&tData[0], &a1, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(506, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_507(float tLocation[3])
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(tData, tLocation, 12);
    return mTRANSFER->T_PROCESS_DATA_SEND(507, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_508(int a1)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(&tData[0], &a1, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(508, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_509(void)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    return mTRANSFER->T_PROCESS_DATA_SEND(509, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_510(int a1)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(&tData[0], &a1, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(510, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_511(void)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    return mTRANSFER->T_PROCESS_DATA_SEND(511, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_512(void)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    return mTRANSFER->T_PROCESS_DATA_SEND(512, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_513(char tAvatarName[MAX_AVATAR_NAME_LENGTH])
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(tData, tAvatarName, MAX_AVATAR_NAME_LENGTH);
    return mTRANSFER->T_PROCESS_DATA_SEND(513, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_514(char tAvatarName[MAX_AVATAR_NAME_LENGTH])
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(tData, tAvatarName, MAX_AVATAR_NAME_LENGTH);
    return mTRANSFER->T_PROCESS_DATA_SEND(514, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_515(char tAvatarName[MAX_AVATAR_NAME_LENGTH])
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(tData, tAvatarName, MAX_AVATAR_NAME_LENGTH);
    return mTRANSFER->T_PROCESS_DATA_SEND(515, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_516(char tAvatarName[MAX_AVATAR_NAME_LENGTH])
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(tData, tAvatarName, MAX_AVATAR_NAME_LENGTH);
    return mTRANSFER->T_PROCESS_DATA_SEND(516, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_517(char tAvatarName[MAX_AVATAR_NAME_LENGTH])
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(tData, tAvatarName, MAX_AVATAR_NAME_LENGTH);
    return mTRANSFER->T_PROCESS_DATA_SEND(517, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_518(char tAvatarName[MAX_AVATAR_NAME_LENGTH])
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(tData, tAvatarName, MAX_AVATAR_NAME_LENGTH);
    return mTRANSFER->T_PROCESS_DATA_SEND(518, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_519(char tAvatarName[MAX_AVATAR_NAME_LENGTH])
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(tData, tAvatarName, MAX_AVATAR_NAME_LENGTH);
    return mTRANSFER->T_PROCESS_DATA_SEND(519, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_520(int a1, int a2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(&tData[0], &a1, 4);
    CopyMemory(&tData[4], &a2, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(520, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_521(int a1)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(&tData[0], &a1, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(521, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_522(int a1, int a2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(&tData[0], &a1, 4);
    CopyMemory(&tData[4], &a2, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(522, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_523(int a1, int a2)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(&tData[0], &a1, 4);
    CopyMemory(&tData[4], &a2, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(523, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_524(int a1)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(&tData[0], &a1, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(524, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_525(int a1)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(&tData[0], &a1, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(525, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_526(void)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    return mTRANSFER->T_PROCESS_DATA_SEND(526, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_527(int a1)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(&tData[0], &a1, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(527, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_528(float tLocation[3])
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(&tData[0], tLocation, 12);
    return mTRANSFER->T_PROCESS_DATA_SEND(528, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_529(int a1)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(&tData[0], &a1, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(529, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_530(int a1)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(&tData[0], &a1, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(530, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_599(int tDuelNo, char tAvatarName[MAX_AVATAR_NAME_LENGTH])
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(&tData[0], &tDuelNo, 4);
    CopyMemory(&tData[4], tAvatarName, MAX_AVATAR_NAME_LENGTH);
    return mTRANSFER->T_PROCESS_DATA_SEND(599, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_600(void)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    return mTRANSFER->T_PROCESS_DATA_SEND(600, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_601(void)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    return mTRANSFER->T_PROCESS_DATA_SEND(601, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_602(void)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    return mTRANSFER->T_PROCESS_DATA_SEND(602, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_603(void)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    return mTRANSFER->T_PROCESS_DATA_SEND(603, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_700(void)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    return mTRANSFER->T_PROCESS_DATA_SEND(700, tData);
}

BOOL PLAY::PROCESS_DATA_SEND_701(int tPage)
{
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    CopyMemory(&tData[0], &tPage, 4);
    return mTRANSFER->T_PROCESS_DATA_SEND(701, tData);
}


void PLAY::DemandGuildCreate(char tGuildName[MAX_GUILD_NAME_LENGTH])
{
    BYTE tData[MAX_GUILD_WORK_SIZE] = {0};
    CopyMemory(tData, tGuildName, MAX_GUILD_NAME_LENGTH);
    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
    {
        mTRANSFER->T_GUILD_WORK_SEND(1, tData);
    }
}

void PLAY::DemandGuildInfo(int tGuildInfoSort)
{
    BYTE tData[MAX_GUILD_WORK_SIZE] = {0};
    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
    {
        mTRANSFER->T_GUILD_WORK_SEND(2, tData);
        mMYINFO->mDemandGuildInfoSort = tGuildInfoSort;
    }
}

void PLAY::DemandGuildEnter(void)
{
    BYTE tData[MAX_GUILD_WORK_SIZE] = {0};
    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
    {
        mTRANSFER->T_GUILD_WORK_SEND(3, tData);
    }
}

void PLAY::DemandGuildLeave(void)
{
    BYTE tData[MAX_GUILD_WORK_SIZE] = {0};
    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
    {
        mTRANSFER->T_GUILD_WORK_SEND(4, tData);
    }
}

void PLAY::DemandGuildNotice(char tGuildNotice[4][MAX_GUILD_NOTICE_LENGTH])
{
    BYTE tData[MAX_GUILD_WORK_SIZE] = {0};
    CopyMemory(tData, tGuildNotice, (4 * MAX_GUILD_NOTICE_LENGTH));
    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
    {
        mTRANSFER->T_GUILD_WORK_SEND(5, tData);
    }
}

void PLAY::DemandGuildBreak(void)
{
    BYTE tData[MAX_GUILD_WORK_SIZE] = {0};
    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
    {
        mTRANSFER->T_GUILD_WORK_SEND(6, tData);
    }
}

void PLAY::DemandGuildExpand(void)
{
    BYTE tData[MAX_GUILD_WORK_SIZE] = {0};
    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
    {
        mTRANSFER->T_GUILD_WORK_SEND(7, tData);
    }
}

void PLAY::DemandGuildOut(char tAvatarName[MAX_AVATAR_NAME_LENGTH])
{
    BYTE tData[MAX_GUILD_WORK_SIZE] = {0};
    CopyMemory(tData, tAvatarName, MAX_AVATAR_NAME_LENGTH);
    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
    {
        mTRANSFER->T_GUILD_WORK_SEND(8, tData);
    }
}

void PLAY::DemandGuildRole(char tAvatarName[MAX_AVATAR_NAME_LENGTH], int tGuildRole)
{
    BYTE tData[MAX_GUILD_WORK_SIZE] = {0};
    CopyMemory(&tData[0], tAvatarName, MAX_AVATAR_NAME_LENGTH);
    CopyMemory(&tData[13], &tGuildRole, 4);
    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
    {
        mTRANSFER->T_GUILD_WORK_SEND(9, tData);
    }
}

void PLAY::DemandGuildCallName(char tAvatarName[MAX_AVATAR_NAME_LENGTH], char tCallName[MAX_CALL_NAME_LENGTH])
{
    BYTE tData[MAX_GUILD_WORK_SIZE] = {0};
    CopyMemory(&tData[0], tAvatarName, MAX_AVATAR_NAME_LENGTH);
    CopyMemory(&tData[13], tCallName, MAX_CALL_NAME_LENGTH);
    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
    {
        mTRANSFER->T_GUILD_WORK_SEND(10, tData);
    }
}

void PLAY::DemandGuildMarkRegister(void)
{
    BYTE tData[MAX_GUILD_WORK_SIZE] = {0};
    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
    {
        mTRANSFER->T_GUILD_WORK_SEND(12, tData);
    }
}

void PLAY::DemandGuildMarkEffectOff(void)
{
    BYTE tData[MAX_GUILD_WORK_SIZE] = {0};
    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
    {
        mTRANSFER->T_GUILD_WORK_SEND(13, tData);
    }
}

void PLAY::DemandGuildBuff(int tGuildBuffType)
{
    BYTE tData[MAX_GUILD_WORK_SIZE] = {0};
    CopyMemory(tData, &tGuildBuffType, 4);
    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
    {
        mTRANSFER->T_GUILD_WORK_SEND(14, tData);
    }
}

void PLAY::DemandGuildEntrust(void* a1, void* a2, int a3)
{
    BYTE tData[MAX_GUILD_WORK_SIZE] = {0};
    CopyMemory(&tData[0], a1, 13);
    CopyMemory(&tData[13], a2, 13);
    CopyMemory(&tData[26], &a3, 4);
    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
    {
        mTRANSFER->T_GUILD_WORK_SEND(17, tData);
    }
}

void PLAY::DemandTribeStatInit(void)
{
    BYTE tData[MAX_TRIBE_WORK_SIZE] = {0};
    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
    {
        mTRANSFER->T_TRIBE_WORK_SEND(1, tData);
    }
}

void PLAY::DemandInsertTribeSubMaster(char tAvatarName[MAX_AVATAR_NAME_LENGTH])
{
    BYTE tData[MAX_TRIBE_WORK_SIZE] = {0};
    CopyMemory(tData, tAvatarName, MAX_AVATAR_NAME_LENGTH);
    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
    {
        mTRANSFER->T_TRIBE_WORK_SEND(2, tData);
    }
}

void PLAY::DemandDeleteTribeSubMaster(char tAvatarName[MAX_AVATAR_NAME_LENGTH])
{
    BYTE tData[MAX_TRIBE_WORK_SIZE] = {0};
    CopyMemory(tData, tAvatarName, MAX_AVATAR_NAME_LENGTH);
    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
    {
        mTRANSFER->T_TRIBE_WORK_SEND(3, tData);
    }
}

void PLAY::DemandMakeTribeWeapon(int tTribeWeaponSort)
{
    BYTE tData[MAX_TRIBE_WORK_SIZE] = {0};
    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
    {
        mTRANSFER->T_TRIBE_WORK_SEND(tTribeWeaponSort, tData);
    }
}

void PLAY::ClearHoisundoName(int tZoneIndex)
{
    int i, j;

    if (tZoneIndex)
    {
        if (tZoneIndex == 1)
        {
            for (i = 0; i < MAX_TRIBE_NUM; i++)
            {
                for (j = 0; j < MAX_HOISUNDO_AVATAR_NUM; j++)
                    strcpy(mTribeInfo.mHoisundoName2[i][j], aEmptyChar);
            }
        }
        else if (tZoneIndex == 2)
        {
            for (i = 0; i < MAX_TRIBE_NUM; i++)
            {
                for (j = 0; j < MAX_HOISUNDO_AVATAR_NUM; j++)
                    strcpy(mTribeInfo.mHoisundoName3[i][j], aEmptyChar);
            }
        }
    }
    else
    {
        for (i = 0; i < MAX_TRIBE_NUM; i++)
        {
            for (j = 0; j < MAX_HOISUNDO_AVATAR_NUM; j++)
                strcpy(mTribeInfo.mHoisundoName1[i][j], aEmptyChar);
        }
    }
}

int PLAY::ReturnHoisundoReward(int tZoneIndex)
{
    switch (tZoneIndex)
    {
    case 0:
        return 50;
    case 1:
        return 150;
    case 2:
        return 300;
    }
    return 0;
}
