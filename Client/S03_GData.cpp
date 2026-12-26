#include "H01_Platform.h"
#include "H090_Img.h"
#include "H099_LoaderThread.h"
#include <Core/Memory.h>

#include "H03_GData.h"

#include "../Server/Header/Protocol/MyAnimal.h"

#undef USE_EMOTION

#define MAX_GENDER_FOR_MOTION 3

#define USE_ITEM_ADD_IN
#ifdef USE_ITEM_ADD_IN
GIMAGE2D gimage_item[500];
#endif

//#define USE_WING_ANIMATE
#ifdef USE_WING_ANIMATE
GMOBJECT mWing;
#endif

//#define USE_28_ENCHANT
#ifdef USE_28_ENCHANT
#define MAX_GSOBJECT_ENCHANT_NUM2 5
GSOBJECT_OLD mmENCHANT[MAX_PRE_TRIBE][MAX_GSOBJECT_GENDER_SORT_NUM][MAX_GSOBJECT_ITEM_TYPE_NUM][MAX_GSOBJECT_ITEM_SORT_NUM][MAX_GSOBJECT_ENCHANT_NUM2];
#endif

#define USE_28_CAPE
#ifdef USE_28_CAPE
#define MAX_28_CAPE_SORT_NUM    1
GSOBJECT m28Cape[MAX_PRE_TRIBE][MAX_GSOBJECT_GENDER_SORT_NUM][MAX_28_CAPE_SORT_NUM];
#endif

#define USE_28_COSTUME
#ifdef USE_28_COSTUME
#define MAX_28_COSTUME_SORT_NUM 30
GSOBJECT m28Costume[MAX_PRE_TRIBE][MAX_GSOBJECT_GENDER_SORT_NUM][MAX_28_COSTUME_SORT_NUM];
GSOBJECT n28Costume[MAX_PRE_TRIBE][MAX_GSOBJECT_GENDER_SORT_NUM][MAX_28_COSTUME_SORT_NUM];
#endif

#define USE_28_MOBJECT
#ifdef USE_28_MOBJECT
#define MAX_28_MOBJECT_ADD_MIN  249
#define MAX_28_MOBJECT_ADD_MAX  280
#define MAX_28_MOBJECT_ADD  (MAX_28_MOBJECT_ADD_MAX-MAX_28_MOBJECT_ADD_MIN)
GMOBJECT mMOB_005_ADD[MAX_28_MOBJECT_ADD];
#endif

#define USE_28_DECO1
#ifdef USE_28_DECO1
#define MAX_28_DECO1_SORT_NUM 4
#define DECO1_28_START_ID 16
#define DECO1_28_END_ID (DECO1_28_START_ID+MAX_28_DECO1_SORT_NUM-1)
GSOBJECT m28DECO1[MAX_PRE_TRIBE][MAX_GSOBJECT_GENDER_SORT_NUM][MAX_28_DECO1_SORT_NUM];
GSOBJECT n28DECO1[MAX_PRE_TRIBE][MAX_GSOBJECT_GENDER_SORT_NUM][MAX_28_DECO1_SORT_NUM];
#endif

//#define USE_28_PET
#ifdef USE_28_PET
#define MAX_28_PET_SORT_NUM 1
GSOBJECT m28PET_S[MAX_28_PET_SORT_NUM][MAX_GSOBJECT_PET_GROWTH_NUM][1];
GMOTION m28PET_M[MAX_28_PET_SORT_NUM][MAX_GSOBJECT_PET_GROWTH_NUM][MAX_GMOTION_PET_MOTION_NUM];
#endif

//#define USE_28_NPC
#ifdef USE_28_NPC
#define MIN_START_NPC MAX_GSOBJECT_NPC_SORT_NUM
#define MAX_END_NPC 85
#define MAX_ADD_NPC (MAX_END_NPC-MIN_START_NPC)
GSOBJECT m28NPC[MAX_ADD_NPC][1];
GMOTION m28NPC_MOTION[MAX_ADD_NPC][MAX_GMOTION_NPC_MOTION_NUM];
#endif

#define USE_NPC_HEAD_IMG
#ifdef USE_NPC_HEAD_IMG
struct NPCHEAD_IMG {
    int imgId;
    GIMAGE2D ptr;
};
std::set<NPCHEAD_IMG*> mNPCHeadImg;
NPCHEAD_IMG tmpHeadImg[20];
#endif

void GDATA_INIT_IMAGE()
{
    int index01, index02;

    //GIMAGE
    for (index01 = 0; index01 < MAX_GIMAGE2D_UI_MAIN_NUM; index01++)
        GIMAGE2D::Init(&mGDATA->mUI_MAIN[index01], 1, index01, 0);
    for (index01 = 0; index01 < MAX_GIMAGE2D_UI_ITEM_NUM; index01++)
        Img2::InitItem(index01, 2, index01, 0);

    for (index01 = 0; index01 < MAX_GIMAGE2D_UI_ICON_NUM; index01++)
        GIMAGE2D::Init(&mGDATA->mUI_ICON[index01], 3, index01, 0);
    for (index01 = 0; index01 < MAX_GIMAGE2D_UI_SKILL_INFO_NUM; index01++)
        GIMAGE2D::Init(&mGDATA->mUI_SKILLINFO[index01], 4, index01, 0);
    for (index01 = 0; index01 < MAX_GIMAGE2D_UI_HELP_NUM; index01++)
        GIMAGE2D::Init(&mGDATA->mUI_HELP[index01], 5, index01, 0);
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_AVATAR_EFFECT_SORT_NUM; index02++)
            GIMAGE2D::Init(&mGDATA->mUI_BUFFICON[index01][index02], 6, index01, index02);
    }
    for (index01 = 0; index01 < MAX_VALID_ZONE_NUMBER; index01++)
        GIMAGE2D::Init(&mGDATA->mUI_LOAD[index01], 7, index01, 0);



#ifdef USE_ITEM_ADD_IN
    Img2::InitItemAddIn();
#endif

#ifdef USE_NPC_HEAD_IMG
    int ti = 0;

    tmpHeadImg[ti].imgId = 4317;
    mNPCHeadImg.insert(&tmpHeadImg[ti]);
    ti++;

    tmpHeadImg[ti].imgId = 4318;
    mNPCHeadImg.insert(&tmpHeadImg[ti]);
    ti++;

    tmpHeadImg[ti].imgId = 4319;
    mNPCHeadImg.insert(&tmpHeadImg[ti]);
    ti++;

    tmpHeadImg[ti].imgId = 4320;
    mNPCHeadImg.insert(&tmpHeadImg[ti]);
    ti++;

    tmpHeadImg[ti].imgId = 4321;
    mNPCHeadImg.insert(&tmpHeadImg[ti]);
    ti++;

    tmpHeadImg[ti].imgId = 4322;
    mNPCHeadImg.insert(&tmpHeadImg[ti]);
    ti++;

    tmpHeadImg[ti].imgId = 4323;
    mNPCHeadImg.insert(&tmpHeadImg[ti]);
    ti++;

    tmpHeadImg[ti].imgId = 4324;
    mNPCHeadImg.insert(&tmpHeadImg[ti]);
    ti++;

    tmpHeadImg[ti].imgId = 4325;
    mNPCHeadImg.insert(&tmpHeadImg[ti]);
    ti++;

    tmpHeadImg[ti].imgId = 4326;
    mNPCHeadImg.insert(&tmpHeadImg[ti]);
    ti++;

    tmpHeadImg[ti].imgId = 4327;
    mNPCHeadImg.insert(&tmpHeadImg[ti]);
    ti++;

    tmpHeadImg[ti].imgId = 4575;
    mNPCHeadImg.insert(&tmpHeadImg[ti]);
    ti++;

    tmpHeadImg[ti].imgId = 4576;
    mNPCHeadImg.insert(&tmpHeadImg[ti]);
    ti++;

    tmpHeadImg[ti].imgId = 4577;
    mNPCHeadImg.insert(&tmpHeadImg[ti]);
    ti++;

    std::set<NPCHEAD_IMG*>::iterator it;
    for (it = mNPCHeadImg.begin(); it != mNPCHeadImg.end(); ++it)
    {
        GIMAGE2D::Init(&(*it)->ptr, 11, (*it)->imgId, 0);
    }
#endif



#ifdef USE_EMOTION
    my.mEmotionFrameNum[0] = 25;
    my.mEmotionFrameNum[1] = 3;
    my.mEmotionFrameNum[2] = 23;
    my.mEmotionFrameNum[3] = 6;
    my.mEmotionFrameNum[4] = 14;

    my.mEmotionFrameDuration[0] = 2.6f;
    my.mEmotionFrameDuration[1] = 0.9f;
    my.mEmotionFrameDuration[2] = 1.3f;
    my.mEmotionFrameDuration[3] = 3.3f;
    my.mEmotionFrameDuration[4] = 3.0f;

    my.mEmotionPos[0] = 0;
    my.mEmotionPos[1] = 25;
    my.mEmotionPos[2] = 25 + 3;
    my.mEmotionPos[3] = 25 + 3 + 23;
    my.mEmotionPos[4] = 25 + 3 + 23 + 6;
    my.mEmotionPos[5] = 25 + 3 + 23 + 6 + 14;
    int emoCount = 0;
    for (index01 = 0; index01 < 25; index01++)
    {
        GIMAGE2D::Init(&my.mGIF[emoCount + index01], 9, 0, index01);
    }
    emoCount += index01;
    for (index01 = 0; index01 < 3; index01++)
    {
        GIMAGE2D::Init(&my.mGIF[emoCount + index01], 9, 1, index01);
    }
    emoCount += index01;
    for (index01 = 0; index01 < 23; index01++)
    {
        GIMAGE2D::Init(&my.mGIF[emoCount + index01], 9, 2, index01);
    }
    emoCount += index01;
    for (index01 = 0; index01 < 6; index01++)
    {
        GIMAGE2D::Init(&my.mGIF[emoCount + index01], 9, 3, index01);
    }
    emoCount += index01;
    for (index01 = 0; index01 < 14; index01++)
    {
        GIMAGE2D::Init(&my.mGIF[emoCount + index01], 9, 4, index01);
    }
    emoCount += index01;
#endif

#ifdef USE_GUILD_LOGO    
    for (index01 = 0; index01 < MAX_GUILD_LOGO_FOLDER; index01++)
        for (index02 = 0; index02 < MAX_GUILD_LOGO_PNG; index02++)
        {
            sprintf(my.mGuildLogo[index01][index02].mFileName, "G05_GMARK\\%03d\\%03d.png", index01 + 1, index02 + 1);
        }
#endif

#ifdef TOURNAMENT_REGISTER
    for (index01 = 0; index01 < 3; index01++)
    {
        GIMAGE2D::Init(&my.mTournament[index01], 9, 11, index01);
    }
#endif

    for (index01 = 0; index01 < MAX_PNG_UI_NUM; index01++)
    {
        GIMAGE2D::Init(&my.mPNG_UI[index01], 10, 0, index01);
    }

    for (index01 = 0; index01 < MAX_POPUP_ROW_ITEM; index01++)
    {
        GIMAGE2D::Init(&my.mPOPUI_ROW_1[index01], 12, 1, index01);
    }

    for (index01 = 0; index01 < MAX_POPUP_ROW_ITEM; index01++)
    {
        GIMAGE2D::Init(&my.mPOPUI_ROW_2[index01], 12, 2, index01);
    }

    for (index01 = 0; index01 < MAX_POPUP_ROW_ITEM; index01++)
    {
        GIMAGE2D::Init(&my.mPOPUI_ROW_3[index01], 12, 3, index01);
    }

}

void GDATA_INIT_MOBJECT()
{
    int index01, index02, index03;
    //GMOBJECT
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < MAX_GMOBJECT_CHARACTER_SORT_NUM; index03++)
                mGDATA->mMOB_001[index01][index02][index03].Init( 1, index01, index02, index03 );
        }
    }
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < 1000; index03++)
                mGDATA->mMOB_WING[index01][index02][index03].Init(6, index01, index02, index03);
        }
    }
    for (index01 = 0; index01 < 3; index01++)
    {
        for (index02 = 0; index02 < 2; index02++)
        {
            for (index03 = 0; index03 < 35; index03++)
                mGDATA->mMOB_003[index01][index02][index03].Init( 2, index01, index02, index03 );
        }
    }
    for (index01 = 0; index01 < 320; index01++)
        mGDATA->mMOB_004[index01].Init( 3, index01, 0, 0 );
    for (index01 = 0; index01 < 249; index01++)
        mGDATA->mMOB_005[index01].Init( 4, index01, 0, 0 );
    for (index01 = 0; index01 < 15; index01++)
        mGDATA->mMOB_STELLAR[index01].Init( 7, index01, 0, 0 );
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < MAX_GMOBJECT_CHARACTER_SORT_NUM; index03++)
                mGDATA->mMOB_002[index01][index02][index03].Init( 5, index01, index02, index03 );
        }
    }

#ifdef USE_28_MOBJECT
    for (index01 = 0; index01 < MAX_28_MOBJECT_ADD; index01++)
        mMOB_005_ADD[index01].Init( 428, index01 + MAX_28_MOBJECT_ADD_MIN, 0, 0);
#endif

#ifdef USE_WING_ANIMATE
    sprintf(mWing.mFileName, "G03_GDATA\\D02_GMOBJECT\\001_28\\C%03d%03d.MOBJECT", 1, 740);
#endif

}

void GDATA_INIT_MOTION()
{
    int index01, index02, index03, index04;
    //GMOTION
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GENDER_FOR_MOTION; index02++)
        {
            for (index03 = 0; index03 < MAX_GSOBJECT_WEAPON_TYPE_NUM; index03++)
            {
                for (index04 = 0; index04 < MAX_GMOTION_CHARACTER_MOTION_NUM; index04++)
                    mGDATA->mCHARACTER_MOTION[index01][index02][index03][index04].Init(1, index01, index02, index03, index04);
            }
        }
    }
    for (index01 = 0; index01 < MAX_GSOBJECT_NPC_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < MAX_GMOTION_NPC_MOTION_NUM; index02++)
            mGDATA->mNPC_MOTION[index01][index02].Init(2, index01, index02, 0, 0);
    }
#ifdef USE_28_NPC
    for (index01 = 0; index01 < MAX_ADD_NPC; index01++)
    {
        for (index02 = 0; index02 < MAX_GMOTION_NPC_MOTION_NUM; index02++)
            m28NPC_MOTION[index01][index02].Init(28, index01 + MAX_GSOBJECT_NPC_SORT_NUM, index02, 0, 0);
    }
#endif
    for (index01 = 0; index01 < MAX_GSOBJECT_MONSTER_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < MAX_GMOTION_MONSTER_MOTION_NUM; index02++)
            mGDATA->mMONSTER_MOTION[index01][index02].Init(3, index01, index02, 0, 0);
    }
    for (index01 = 0; index01 < MAX_GSOBJECT_PET_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_PET_GROWTH_NUM; index02++)
        {
            for (index03 = 0; index03 < MAX_GMOTION_PET_MOTION_NUM; index03++)
                mGDATA->mPET_MOTION[index01][index02][index03].Init(4, index01, index02, index03, 0);
        }
    }
    for (index01 = 0; index01 < 3; index01++)
    {
        for (index02 = 0; index02 < 2; index02++)
        {
            mGDATA->mSYMBOL_MOTION[index01][index02].Init(1, index02, index02, 1, 10);
            mGDATA->nSYMBOL_MOTION[index01][index02].Init(1, index02, index02, 1, 120);
        }
    }
    for (index01 = 0; index01 < MAX_GSOBJECT_ANIMAL_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < MAX_GMOTION_ANIMAL_MOTION_NUM; index02++)
            mGDATA->mANIMAL_MOTION[index01][index02].Init(5, index01, index02, 0, 0);
    }
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_CLIENT_TRIBE; index02++)
        {
            for (index03 = 0; index03 < MAX_GSOBJECT_WEAPON_TYPE_NUM; index03++)
            {
                for (index04 = 0; index04 < MAX_GMOTION_CHARACTER_MOTION_NUM; index04++)
                    mGDATA->mCHARACTER2_MOTION[index01][index02][index03][index04].Init(6, index01, index02, index03, index04);
            }
        }
    }

#ifdef USE_28_PET
    for (index01 = 0; index01 < MAX_28_PET_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_PET_GROWTH_NUM; index02++)
        {
            for (index03 = 0; index03 < 1; index03++)
                m28PET_S[index01][index02][index03].Init(4028, index01 + 18, index02, index03, 0, 0);
            for (index03 = 0; index03 < MAX_GMOTION_PET_MOTION_NUM; index03++)
                m28PET_M[index01][index02][index03].Init(4028, index01 + 18, index02, index03, 0);
        }
    }
#endif

#ifdef USE_ADD_PET
    for (index01 = 0; index01 < MAX_PET_ADD_NUM; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_PET_GROWTH_NUM; index02++)
        {
            for (index03 = 0; index03 < MAX_GSOBJECT_PET_3D_NUM; index03++)
            {
                my.mPET[index01][index02][index03].Init(4, MAX_GSOBJECT_PET_SORT_NUM + index01, index02, index03, 0, 0);
            }
            for (index03 = 0; index03 < MAX_GMOTION_PET_MOTION_NUM; index03++)
            {
                my.mPET_MOTION[index01][index02][index03].Init(4, MAX_GSOBJECT_PET_SORT_NUM + index01, index02, index03, 0);
            }
        }
    }
#endif

}

void GDATA_INIT_SOBJECT()
{
    int index01, index02, index03, index04, index05;
    //GSOBJECT
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < MAX_GSOBJECT_HAIR_SORT_NUM; index03++)
                mGDATA->mHAIR[index01][index02][index03].Init(1, index01, index02, 0, index03, 0);

            for (index03 = 0; index03 < MAX_GSOBJECT_FACE_SORT_NUM; index03++)
                mGDATA->mFACE[index01][index02][index03].Init(1, index01, index02, 1, index03, 0);

            for (index03 = 0; index03 < MAX_GSOBJECT_BODY_SORT_NUM; index03++)
                mGDATA->mBODY[index01][index02][index03].Init(1, index01, index02, 2, index03 - 1, 0);

            for (index03 = 0; index03 < MAX_GSOBJECT_BODY_SORT_NUM; index03++)
                mGDATA->mBODY_GXCW[index01][index02][index03].Init(14, index01, index02, 2, index03 - 1, 0);

            for (index03 = 0; index03 < MAX_GSOBJECT_FOOT_SORT_NUM; index03++)
                mGDATA->mFOOT[index01][index02][index03].Init(1, index01, index02, 3, index03 - 1, 0);

            for (index03 = 0; index03 < MAX_GSOBJECT_FOOT_SORT_NUM; index03++)
                mGDATA->mFOOT_GXCW[index01][index02][index03].Init(14, index01, index02, 3, index03 - 1, 0);

            for (index03 = 0; index03 < MAX_GSOBJECT_WEAPON_SORT_NUM; index03++)
                mGDATA->mWEAPON1[index01][index02][index03].Init(1, index01, index02, 4, index03, 0);

            for (index03 = 0; index03 < MAX_GSOBJECT_WEAPON_SORT_NUM; index03++)
                mGDATA->mWEAPON2[index01][index02][index03].Init(1, index01, index02, 5, index03, 0);

            for (index03 = 0; index03 < MAX_GSOBJECT_WEAPON_SORT_NUM; index03++)
                mGDATA->mWEAPON3[index01][index02][index03].Init(1, index01, index02, 6, index03, 0);

            for (index03 = 0; index03 < MAX_GSOBJECT_WEAPON_SORT_NUM; index03++)
                mGDATA->mWEAPON1_GXCW[index01][index02][index03].Init(14, index01, index02, 4, index03, 0);

            for (index03 = 0; index03 < MAX_GSOBJECT_WEAPON_SORT_NUM; index03++)
                mGDATA->mWEAPON2_GXCW[index01][index02][index03].Init(14, index01, index02, 5, index03, 0);

            for (index03 = 0; index03 < MAX_GSOBJECT_WEAPON_SORT_NUM; index03++)
                mGDATA->mWEAPON3_GXCW[index01][index02][index03].Init(14, index01, index02, 6, index03, 0);

            for (index03 = 0; index03 < 2; index03++)
                mGDATA->mSYMBOL1[index01][index02][index03].Init(1, index01, index02, 7, index03, 0);

            for (index03 = 0; index03 < 1; index03++)
                mGDATA->mOBJCOORD[index01][index02][index03].Init(1, index01, index02, 8, index03, 0);

            for (index03 = 0; index03 < 15; index03++)
                mGDATA->mCAPE[index01][index02][index03].Init(1, index01, index02, 9, index03, 0);

            for (index03 = 0; index03 < 1; index03++)
                mGDATA->mGMHAT[index01][index02][index03].Init(1, index01, index02, 10, index03, 0);

            for (index03 = 0; index03 < 8; index03++)
                mGDATA->mFLAG[index01][index02][index03].Init(1, index01, index02, 11, index03, 0);

            for (index03 = 0; index03 < 2; index03++)
                mGDATA->mSYMBOL2[index01][index02][index03].Init(1, index01, index02, 12, index03, 0);

            for (index03 = 0; index03 < MAX_GSOBJECT_WARMODE_SORT_NUM; index03++)
                mGDATA->mWARMODE[index01][index02][index03].Init(1, index01, index02, 13, index03, 0);

            for (index03 = 0; index03 < MAX_GSOBJECT_BODY_SORT_NUM; index03++)
                mGDATA->nBODY[index01][index02][index03].Init(1, index01, index02, 14, index03 - 1, 0);

            for (index03 = 0; index03 < MAX_GSOBJECT_FOOT_SORT_NUM; index03++)
                mGDATA->nFOOT[index01][index02][index03].Init(1, index01, index02, 15, index03 - 1, 0);

            for (index03 = 0; index03 < MAX_GSOBJECT_WARMODE_SORT_NUM; index03++)
                mGDATA->nWARMODE[index01][index02][index03].Init(1, index01, index02, 16, index03, 0);

            for (index03 = 0; index03 < 8; index03++)
                mGDATA->nFLAG[index01][index02][index03].Init(1, index01, index02, 17, index03, 0);

            for (index03 = 0; index03 < 2; index03++)
                mGDATA->nSYMBOL2[index01][index02][index03].Init(1, index01, index02, 18, index03, 0);

            for (index03 = 0; index03 < 2; index03++)
                mGDATA->nSYMBOL1[index01][index02][index03].Init(1, index01, index02, 19, index03, 0);

            for (index03 = 0; index03 < 4; index03++)
                mGDATA->mNEWCAPE[index01][index02][index03].Init(1, index01, index02, 20, index03, 0);

            for (index03 = 0; index03 < 1; index03++)
                mGDATA->nNEWSYMBOL[index01][index02][index03].Init(1, index01, index02, 21, index03, 0);

            for (index03 = 0; index03 < MAX_GSOBJECT_COSTUME_SORT_NUM; index03++)
                mGDATA->mCOSTUME[index01][index02][index03].Init(11, index01, index02, index03, 0, 0);

            for (index03 = 0; index03 < 13; index03++)
                mGDATA->mCOSTUME_F[index01][index02][index03].Init(12, index01, index02, index03, 0, 0);

            for (index03 = 0; index03 < MAX_GSOBJECT_COSTUME_SORT_NUM; index03++)
                mGDATA->nCOSTUME[index01][index02][index03].Init(13, index01, index02, index03, 0, 0);

            for (index03 = 0; index03 < 13; index03++)
                mGDATA->nCOSTUME_F[index01][index02][index03].Init(14, index01, index02, index03, 0, 0);

            for (index03 = 0; index03 < 10; index03++)
            {
                mGDATA->nGXCW_COSTUME[index01][index02][index03].Init(2, index01, index02, index03, 0, 0);
            }

#ifdef USE_28_CAPE
            for (index03 = 0; index03 < MAX_28_CAPE_SORT_NUM; index03++)
                m28Cape[index01][index02][index03].Init(928, index01, index02, 9, index03, 0);            
#endif
#ifdef USE_28_COSTUME
            for (index03 = 0; index03 < MAX_28_COSTUME_SORT_NUM; index03++) {
                m28Costume[index01][index02][index03].Init(1027, index01, index02, index03 + 21, 0, 0);
                n28Costume[index01][index02][index03].Init(1028, index01, index02, index03 + 21, 0, 0);
            }
#endif
        }
    }
    for (index01 = 0; index01 < MAX_GSOBJECT_NPC_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < 1; index02++)
            mGDATA->mNPC[index01][index02].Init(2, index01, index02, 0, 0, 0);
    }
#ifdef USE_28_NPC
    for (index01 = 0; index01 < MAX_ADD_NPC; index01++)
    {
        for (index02 = 0; index02 < 1; index02++)
            m28NPC[index01][index02].Init(28, index01 + MAX_GSOBJECT_NPC_SORT_NUM, index02, 0, 0, 0);
    }
#endif
    for (index01 = 0; index01 < MAX_GSOBJECT_MONSTER_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < 1; index02++)
            mGDATA->mMONSTER_HEAD[index01][index02].Init(3, index01, 0, index02, 0, 0);
        for (index02 = 0; index02 < 4; index02++)
            mGDATA->mMONSTER_BODY[index01][index02].Init(3, index01, 1, index02, 0, 0);
        for (index02 = 0; index02 < 1; index02++)
            mGDATA->mMONSTER_WEAPON[index01][index02].Init(3, index01, 2, index02, 0, 0);
    }
    for (index01 = 0; index01 < MAX_GSOBJECT_PET_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_PET_GROWTH_NUM; index02++)
        {
            for (index03 = 0; index03 < 1; index03++)
                mGDATA->mPET[index01][index02][index03].Init(4, index01, index02, index03, 0, 0);
        }
    }
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < MAX_GSOBJECT_DECO1_SORT_NUM; index03++)
                mGDATA->mDECO1[index01][index02][index03].Init(5, index01, index02, 0, index03, 0);
            for (index03 = 0; index03 < MAX_GSOBJECT_DECO2_SORT_NUM; index03++)
                mGDATA->mDECO2[index01][index02][index03].Init(5, index01, index02, 1, index03, 0);
            for (index03 = 0; index03 < MAX_GSOBJECT_DECO3_SORT_NUM; index03++)
                mGDATA->mDECO3[index01][index02][index03].Init(5, index01, index02, 2, index03, 0);
            for (index03 = 0; index03 < MAX_GSOBJECT_DECO4_SORT_NUM; index03++)
                mGDATA->mDECO4[index01][index02][index03].Init(5, index01, index02, 3, index03, 0);
#ifdef USE_28_DECO1
            for (index03 = 0; index03 < MAX_28_DECO1_SORT_NUM; index03++)
                m28DECO1[index01][index02][index03].Init(2027, index01, index02, 0, index03 + (DECO1_28_START_ID - 1), 0);
#endif
        }
    }
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < MAX_GSOBJECT_ITEM_TYPE_NUM; index03++)
            {
                for (index04 = 0; index04 < MAX_GSOBJECT_ITEM_SORT_NUM; index04++)
                {
                    for (index05 = 0; index05 < MAX_GSOBJECT_ENCHANT_NUM; index05++)
                        mGDATA->mENCHANT[index01][index02][index03][index04][index05].Init( 6, index01, index02, index03, index04, index05);
#ifdef USE_28_ENCHANT
                    for (index05 = 0; index05 < MAX_GSOBJECT_ENCHANT_NUM2; index05++)
                        mmENCHANT[index01][index02][index03][index04][index05].Init(628, index01, index02, index03, index04, index05 + 13);
#endif
                }
            }
        }
    }
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < 1; index03++)
                mGDATA->nHAT[index01][index02][index03].Init(7, index01, index02, 0, index03, 0);
        }
    }
    for (index01 = 0; index01 < MAX_GSOBJECT_ANIMAL_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < 1; index02++)
            mGDATA->mANIMAL[index01][index02].Init(9, index01, index02, 0, 0, 0);
    }
    mGDATA->mANIMAL_OLD.Init(9, index01, index02, 0, 0, 0);
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < MAX_GSOBJECT_DECO1_SORT_NUM; index03++)
                mGDATA->nDECO1[index01][index02][index03].Init(10, index01, index02, 0, index03, 0);

            for (index03 = 0; index03 < MAX_GSOBJECT_DECO2_SORT_NUM; index03++)
                mGDATA->nDECO2[index01][index02][index03].Init(10, index01, index02, 1, index03, 0);

            for (index03 = 0; index03 < MAX_GSOBJECT_DECO3_SORT_NUM; index03++)
                mGDATA->nDECO3[index01][index02][index03].Init(10, index01, index02, 2, index03, 0);

            for (index03 = 0; index03 < MAX_GSOBJECT_DECO4_SORT_NUM; index03++)
                mGDATA->nDECO4[index01][index02][index03].Init(10, index01, index02, 3, index03, 0);

            for (index03 = 0; index03 < MAX_GSOBJECT_DECO_OLD_SORT_NUM; index03++)
                mGDATA->mDECO_OLD1[index01][index02][index03].Init(10, index01, index02, 0, index03, 0);

#ifdef USE_28_DECO1
            for (index03 = 0; index03 < MAX_28_DECO1_SORT_NUM; index03++)
                n28DECO1[index01][index02][index03].Init(2028, index01, index02, 0, index03 + (DECO1_28_START_ID - 1), 0);
#endif
        }
    }


}

void GDATA_INIT_PARTICLE()
{
    int index01;
    //GPARTICLE
    for (index01 = 0; index01 < ARRAYSIZE(mGDATA->mPARTICLE); index01++)
        mGDATA->mPARTICLE[index01].Init(index01);
}

void GDATA_INIT_SOUND()
{
    int index01, index02, index03, index04;

    //GSOUND
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < 8; index03++)
            {
                for (index04 = 0; index04 < 116; index04++)
                    mGDATA->mSOUND_01[index01][index02][index03][index04].Init( 1, index01, index02, index03, index04 );
            }
        }
    }
    for (index01 = 0; index01 < 66; index01++)
    {
        for (index02 = 0; index02 < 3; index02++)
            mGDATA->mSOUND_03[index01][index02].Init( 2, index01, index02, 0, 0 );
    }
    for (index01 = 0; index01 < 291; index01++)
    {
        for (index02 = 0; index02 < 21; index02++)
            mGDATA->mSOUND_04[index01][index02].Init( 3, index01, index02, 0, 0 );
    }
    for (index01 = 0; index01 < 410; index01++)
        mGDATA->mSOUND_05[index01].Init( 4, index01, 0, 0, 0 );
    for (index01 = 0; index01 < 3; index01++)
    {
        for (index02 = 0; index02 < 2; index02++)
        {
            for (index03 = 0; index03 < 4; index03++)
            {
                for (index04 = 0; index04 < 12; index04++)
                    mGDATA->mSOUND_06[index01][index02][index03][index04].Init( 5, index01, index02, index03, index04 );
            }
        }
    }
    for (index01 = 0; index01 < 3; index01++)
    {
        for (index02 = 0; index02 < 2; index02++)
        {
            for (index03 = 0; index03 < 8; index03++)
            {
                for (index04 = 0; index04 < 116; index04++)
                    mGDATA->mSOUND_02[index01][index02][index03][index04].Init( 6, index01, index02, index03, index04 );
            }
        }
    }
}

BOOL GDATA::Init(void)
{
    mBlankMotion2.Init();
    
    GDATA_INIT_IMAGE();
    GDATA_INIT_MOBJECT();
    GDATA_INIT_MOTION();
    GDATA_INIT_SOBJECT();
    GDATA_INIT_PARTICLE();
    GDATA_INIT_SOUND();

    mZONE.Init();

    CMobjectLoaderThread__Start(0, 1);
    CSoundLoaderThread__Start(0, 1);
    CMotionLoaderThread__Start(0, 1);
    CSobjectLoaderThread__Start(0, 1);
    CSobjectOldLoaderThread__Start(0, 1);
    CSobject3LoaderThread__Start(0, 1);

    return TRUE;
}

void GDATA::Free()
{
    int index01, index02, index03, index04, index05;

#ifdef USE_NPC_HEAD_IMG
    std::set<NPCHEAD_IMG*>::iterator it = mNPCHeadImg.begin();
    while (it != mNPCHeadImg.end())
    {
        GIMAGE2D::Free(&(*it)->ptr);
        ++it;
    }
    mNPCHeadImg.clear();
#endif

#ifdef USE_EMOTION
    for (index01 = 0; index01 < MAX_EMOTION_NUM; index01++)
    {
        GIMAGE2D::Free(&my.mGIF[index01]);
    }
#endif

#ifdef USE_GUILD_LOGO
    for (index01 = 0; index01 < MAX_GUILD_LOGO_FOLDER; index01++)
        for (index02 = 0; index02 < MAX_GUILD_LOGO_PNG; index02++)
        {
            GIMAGE2D::Free(&my.mGuildLogo[index01][index02]);
        }
#endif

#ifdef TOURNAMENT_REGISTER
    for (index01 = 0; index01 < 3; index01++)
        GIMAGE2D::Free(&my.mTournament[index01]);
#endif
    for (index01 = 0; index01 < MAX_PNG_UI_NUM; index01++)
    {
        GIMAGE2D::Free(&my.mPNG_UI[index01]);
    }
    for (index01 = 0; index01 < MAX_POPUP_ROW_ITEM; index01++)
    {
        GIMAGE2D::Free(&my.mPOPUI_ROW_1[index01]);
    }
    for (index01 = 0; index01 < MAX_POPUP_ROW_ITEM; index01++)
    {
        GIMAGE2D::Free(&my.mPOPUI_ROW_2[index01]);
    }
    for (index01 = 0; index01 < MAX_POPUP_ROW_ITEM; index01++)
    {
        GIMAGE2D::Free(&my.mPOPUI_ROW_3[index01]);
    }

#ifdef USE_WING_ANIMATE
    mWing.Free();
#endif

#ifdef USE_ADD_PET
    for (index01 = 0; index01 < MAX_PET_ADD_NUM; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_PET_GROWTH_NUM; index02++)
        {
            for (index03 = 0; index03 < MAX_GSOBJECT_PET_3D_NUM; index03++)
            {
                my.mPET[index01][index02][index03].Free();
            }
            for (index03 = 0; index03 < MAX_GMOTION_PET_MOTION_NUM; index03++)
            {
                my.mPET_MOTION[index01][index02][index03].Free();
            }
        }
    }
#endif





    mBlankMotion2.Free();

    //GIMAGE
    for (index01 = 0; index01 < MAX_GIMAGE2D_UI_MAIN_NUM; index01++)
        GIMAGE2D::Free(&mUI_MAIN[index01]);
    for (index01 = 0; index01 < MAX_GIMAGE2D_UI_ITEM_NUM; index01++)
        Img2::FreeItem(index01);
    for (index01 = 0; index01 < MAX_GIMAGE2D_UI_ICON_NUM; index01++)
        GIMAGE2D::Free(&mUI_ICON[index01]);
    for (index01 = 0; index01 < MAX_GIMAGE2D_UI_SKILL_INFO_NUM; index01++)
        GIMAGE2D::Free(&mUI_SKILLINFO[index01]);
    for (index01 = 0; index01 < MAX_GIMAGE2D_UI_HELP_NUM; index01++)
        GIMAGE2D::Free(&mUI_HELP[index01]);
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_AVATAR_EFFECT_SORT_NUM; index02++)
            GIMAGE2D::Free(&mUI_BUFFICON[index01][index02]);
    }
    for (index01 = 0; index01 < MAX_VALID_ZONE_NUMBER; index01++)
        GIMAGE2D::Free(&mUI_LOAD[index01]);

#ifdef USE_ITEM_ADD_IN
    Img2::FreeItemAddIn();
#endif

    //GMOBJECT
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < MAX_GMOBJECT_CHARACTER_SORT_NUM; index03++)
                mMOB_001[index01][index02][index03].Free();
        }
    }
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < 1000; index03++)
                mMOB_WING[index01][index02][index03].Free();
        }
    }
    for (index01 = 0; index01 < 3; index01++)
    {
        for (index02 = 0; index02 < 2; index02++)
        {
            for (index03 = 0; index03 < 35; index03++)
                mMOB_003[index01][index02][index03].Free();
        }
    }
    for (index01 = 0; index01 < 320; index01++)
        mMOB_004[index01].Free();
    for (index01 = 0; index01 < 249; index01++)
        mMOB_005[index01].Free();
    for (index01 = 0; index01 < 15; index01++)
        mMOB_STELLAR[index01].Free();
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < MAX_GMOBJECT_CHARACTER_SORT_NUM; index03++)
                mMOB_002[index01][index02][index03].Free();
        }
    }
#ifdef USE_28_MOBJECT
    for (index01 = 0; index01 < MAX_28_MOBJECT_ADD; index01++)
        mMOB_005_ADD[index01].Free();
#endif

    //GMOTION
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GENDER_FOR_MOTION; index02++)
        {
            for (index03 = 0; index03 < MAX_GSOBJECT_WEAPON_TYPE_NUM; index03++)
            {
                for (index04 = 0; index04 < MAX_GMOTION_CHARACTER_MOTION_NUM; index04++)
                    mCHARACTER_MOTION[index01][index02][index03][index04].Free();
            }
        }
    }
    for (index01 = 0; index01 < MAX_GSOBJECT_NPC_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < MAX_GMOTION_NPC_MOTION_NUM; index02++)
            mNPC_MOTION[index01][index02].Free();
    }
#ifdef USE_28_NPC
    for (index01 = 0; index01 < MAX_ADD_NPC; index01++)
    {
        for (index02 = 0; index02 < MAX_GMOTION_NPC_MOTION_NUM; index02++)
            m28NPC_MOTION[index01][index02].Free();
    }
#endif
    for (index01 = 0; index01 < MAX_GSOBJECT_MONSTER_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < MAX_GMOTION_MONSTER_MOTION_NUM; index02++)
            mMONSTER_MOTION[index01][index02].Free();
    }
    for (index01 = 0; index01 < MAX_GSOBJECT_PET_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_PET_GROWTH_NUM; index02++)
        {
            for (index03 = 0; index03 < MAX_GMOTION_PET_MOTION_NUM; index03++)
                mPET_MOTION[index01][index02][index03].Free();
        }
    }
    for (index01 = 0; index01 < 3; index01++)
    {
        for (index02 = 0; index02 < 2; index02++)
        {
            mSYMBOL_MOTION[index01][index02].Free();
            nSYMBOL_MOTION[index01][index02].Free();
        }
    }
    for (index01 = 0; index01 < MAX_GSOBJECT_ANIMAL_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < MAX_GMOTION_ANIMAL_MOTION_NUM; index02++)
            mANIMAL_MOTION[index01][index02].Free();
    }
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_CLIENT_TRIBE; index02++)
        {
            for (index03 = 0; index03 < MAX_GSOBJECT_WEAPON_TYPE_NUM; index03++)
            {
                for (index04 = 0; index04 < MAX_GMOTION_CHARACTER_MOTION_NUM; index04++)
                    mCHARACTER2_MOTION[index01][index02][index03][index04].Free();
            }
        }
    }

    //GSOBJECT
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < MAX_GSOBJECT_HAIR_SORT_NUM; index03++)
                mHAIR[index01][index02][index03].Free();

            for (index03 = 0; index03 < MAX_GSOBJECT_FACE_SORT_NUM; index03++)
                mFACE[index01][index02][index03].Free();

            for (index03 = 0; index03 < MAX_GSOBJECT_BODY_SORT_NUM; index03++)
                mBODY[index01][index02][index03].Free();

            for (index03 = 0; index03 < MAX_GSOBJECT_BODY_SORT_NUM; index03++)
                mBODY_GXCW[index01][index02][index03].Free();

            for (index03 = 0; index03 < MAX_GSOBJECT_FOOT_SORT_NUM; index03++)
                mFOOT[index01][index02][index03].Free();

            for (index03 = 0; index03 < MAX_GSOBJECT_FOOT_SORT_NUM; index03++)
                mFOOT_GXCW[index01][index02][index03].Free();

            for (index03 = 0; index03 < MAX_GSOBJECT_WEAPON_SORT_NUM; index03++)
                mWEAPON1[index01][index02][index03].Free();

            for (index03 = 0; index03 < MAX_GSOBJECT_WEAPON_SORT_NUM; index03++)
                mWEAPON2[index01][index02][index03].Free();

            for (index03 = 0; index03 < MAX_GSOBJECT_WEAPON_SORT_NUM; index03++)
                mWEAPON3[index01][index02][index03].Free();

            for (index03 = 0; index03 < MAX_GSOBJECT_WEAPON_SORT_NUM; index03++)
                mWEAPON1_GXCW[index01][index02][index03].Free();

            for (index03 = 0; index03 < MAX_GSOBJECT_WEAPON_SORT_NUM; index03++)
                mWEAPON2_GXCW[index01][index02][index03].Free();

            for (index03 = 0; index03 < MAX_GSOBJECT_WEAPON_SORT_NUM; index03++)
                mWEAPON3_GXCW[index01][index02][index03].Free();

            for (index03 = 0; index03 < 2; index03++)
                mSYMBOL1[index01][index02][index03].Free();

            for (index03 = 0; index03 < 1; index03++)
                mOBJCOORD[index01][index02][index03].Free();

            for (index03 = 0; index03 < 15; index03++)
                mCAPE[index01][index02][index03].Free();

            for (index03 = 0; index03 < 1; index03++)
                mGMHAT[index01][index02][index03].Free();

            for (index03 = 0; index03 < 8; index03++)
                mFLAG[index01][index02][index03].Free();

            for (index03 = 0; index03 < 2; index03++)
                mSYMBOL2[index01][index02][index03].Free();

            for (index03 = 0; index03 < MAX_GSOBJECT_WARMODE_SORT_NUM; index03++)
                mWARMODE[index01][index02][index03].Free();

            for (index03 = 0; index03 < MAX_GSOBJECT_BODY_SORT_NUM; index03++)
                nBODY[index01][index02][index03].Free();

            for (index03 = 0; index03 < MAX_GSOBJECT_FOOT_SORT_NUM; index03++)
                nFOOT[index01][index02][index03].Free();

            for (index03 = 0; index03 < MAX_GSOBJECT_WARMODE_SORT_NUM; index03++)
                nWARMODE[index01][index02][index03].Free();

            for (index03 = 0; index03 < 8; index03++)
                nFLAG[index01][index02][index03].Free();

            for (index03 = 0; index03 < 2; index03++)
                nSYMBOL2[index01][index02][index03].Free();

            for (index03 = 0; index03 < 2; index03++)
                nSYMBOL1[index01][index02][index03].Free();

            for (index03 = 0; index03 < 4; index03++)
                mNEWCAPE[index01][index02][index03].Free();

            for (index03 = 0; index03 < 1; index03++)
                nNEWSYMBOL[index01][index02][index03].Free();

            for (index03 = 0; index03 < MAX_GSOBJECT_COSTUME_SORT_NUM; index03++)
                mCOSTUME[index01][index02][index03].Free();

            for (index03 = 0; index03 < 13; index03++)
                mCOSTUME_F[index01][index02][index03].Free();

            for (index03 = 0; index03 < MAX_GSOBJECT_COSTUME_SORT_NUM; index03++)
                nCOSTUME[index01][index02][index03].Free();

            for (index03 = 0; index03 < 13; index03++)
                nCOSTUME_F[index01][index02][index03].Free();

            for (index03 = 0; index03 < 10; index03++)
            {
                mGDATA->nGXCW_COSTUME[index01][index02][index03].Free();
            }
#ifdef USE_28_CAPE
            for (index03 = 0; index03 < MAX_28_CAPE_SORT_NUM; index03++)
                m28Cape[index01][index02][index03].Free();
#endif
#ifdef USE_28_COSTUME
            for (index03 = 0; index03 < MAX_28_COSTUME_SORT_NUM; index03++) {
                m28Costume[index01][index02][index03].Free();
                n28Costume[index01][index02][index03].Free();
            }
#endif
#ifdef USE_28_DECO1
            for (index03 = 0; index03 < MAX_28_DECO1_SORT_NUM; index03++) {
                m28DECO1[index01][index02][index03].Free();
                n28DECO1[index01][index02][index03].Free();
            }
#endif
        }
    }
    for (index01 = 0; index01 < MAX_GSOBJECT_NPC_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < 1; index02++)
            mNPC[index01][index02].Free();
    }
#ifdef USE_28_NPC
    for (index01 = 0; index01 < MAX_ADD_NPC; index01++)
    {
        for (index02 = 0; index02 < 1; index02++)
            m28NPC[index01][index02].Free();
    }
#endif
    for (index01 = 0; index01 < MAX_GSOBJECT_MONSTER_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < 1; index02++)
            mMONSTER_HEAD[index01][index02].Free();
        for (index02 = 0; index02 < 4; index02++)
            mMONSTER_BODY[index01][index02].Free();
        for (index02 = 0; index02 < 1; index02++)
            mMONSTER_WEAPON[index01][index02].Free();
    }
    for (index01 = 0; index01 < MAX_GSOBJECT_PET_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_PET_GROWTH_NUM; index02++)
        {
            for (index03 = 0; index03 < 1; index03++)
                mPET[index01][index02][index03].Free();
        }
    }
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < MAX_GSOBJECT_DECO1_SORT_NUM; index03++)
                mDECO1[index01][index02][index03].Free();
            for (index03 = 0; index03 < MAX_GSOBJECT_DECO2_SORT_NUM; index03++)
                mDECO2[index01][index02][index03].Free();
            for (index03 = 0; index03 < MAX_GSOBJECT_DECO3_SORT_NUM; index03++)
                mDECO3[index01][index02][index03].Free();
            for (index03 = 0; index03 < MAX_GSOBJECT_DECO4_SORT_NUM; index03++)
                mDECO4[index01][index02][index03].Free();
        }
    }
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < MAX_GSOBJECT_ITEM_TYPE_NUM; index03++)
            {
                for (index04 = 0; index04 < MAX_GSOBJECT_ITEM_SORT_NUM; index04++)
                {
                    for (index05 = 0; index05 < MAX_GSOBJECT_ENCHANT_NUM; index05++)
                        mENCHANT[index01][index02][index03][index04][index05].Free();
#ifdef USE_28_ENCHANT
                    for (index05 = 0; index05 < MAX_GSOBJECT_ENCHANT_NUM2; index05++)
                        mmENCHANT[index01][index02][index03][index04][index05].Free();
#endif
                }
            }
        }
    }

    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < 1; index03++)
                nHAT[index01][index02][index03].Free();
        }
    }
    for (index01 = 0; index01 < MAX_GSOBJECT_ANIMAL_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < 1; index02++)
            mANIMAL[index01][index02].Free();
    }
    mANIMAL_OLD.Free();
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < MAX_GSOBJECT_DECO1_SORT_NUM; index03++)
                nDECO1[index01][index02][index03].Free();
            for (index03 = 0; index03 < MAX_GSOBJECT_DECO2_SORT_NUM; index03++)
                nDECO2[index01][index02][index03].Free();
            for (index03 = 0; index03 < MAX_GSOBJECT_DECO3_SORT_NUM; index03++)
                nDECO3[index01][index02][index03].Free();
            for (index03 = 0; index03 < MAX_GSOBJECT_DECO4_SORT_NUM; index03++)
                nDECO4[index01][index02][index03].Free();
            for (index03 = 0; index03 < MAX_GSOBJECT_DECO_OLD_SORT_NUM; index03++)
                mDECO_OLD1[index01][index02][index03].Free();
        }
    }

#ifdef USE_28_PET
    for (index01 = 0; index01 < MAX_28_PET_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_PET_GROWTH_NUM; index02++)
        {
            for (index03 = 0; index03 < 1; index03++)
                m28PET_S[index01][index02][index03].Free();
            for (index03 = 0; index03 < MAX_GMOTION_PET_MOTION_NUM; index03++)
                m28PET_M[index01][index02][index03].Free();
        }
    }
#endif

    //GPARTICLE
    for (index01 = 0; index01 < ARRAYSIZE(mPARTICLE); index01++)
        mPARTICLE[index01].Free();

    //GSOUND
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < 8; index03++)
            {
                for (index04 = 0; index04 < 116; index04++)
                    mSOUND_01[index01][index02][index03][index04].Free();
            }
        }
    }
    for (index01 = 0; index01 < 66; index01++)
    {
        for (index02 = 0; index02 < 3; index02++)
            mSOUND_03[index01][index02].Free();
    }
    for (index01 = 0; index01 < 291; index01++)
    {
        for (index02 = 0; index02 < 21; index02++)
            mSOUND_04[index01][index02].Free();
    }
    for (index01 = 0; index01 < 410; index01++)
        mSOUND_05[index01].Free();
    for (index01 = 0; index01 < 3; index01++)
    {
        for (index02 = 0; index02 < 2; index02++)
        {
            for (index03 = 0; index03 < 4; index03++)
            {
                for (index04 = 0; index04 < 12; index04++)
                    mSOUND_06[index01][index02][index03][index04].Free();
            }
        }
    }
    for (index01 = 0; index01 < 3; index01++)
    {
        for (index02 = 0; index02 < 2; index02++)
        {
            for (index03 = 0; index03 < 8; index03++)
            {
                for (index04 = 0; index04 < 116; index04++)
                    mSOUND_02[index01][index02][index03][index04].Free();
            }
        }
    }

    mZONE.Free();
    mBlankMotion1.mKeyMatrix = 0;

    CMobjectLoaderThread__TerminateThread();
    CSoundLoaderThread__TerminateThread();
    CMotionLoaderThread__TerminateThread();
    CSobjectLoaderThread__TerminateThread();
    CSobjectOldLoaderThread__TerminateThread();
    CSobject3LoaderThread__TerminateThread();

    CMobjectLoaderThread__Wait(INFINITE);
    CSoundLoaderThread__Wait(INFINITE);
    CMotionLoaderThread__Wait(INFINITE);
    CSobjectLoaderThread__Wait(INFINITE);
    CSobjectOldLoaderThread__Wait(INFINITE);
    CSobject3LoaderThread__Wait(INFINITE);

}

void GDATA::ProcessForMemory(float tPresentTime, float tValidTimeLength)
{
    int index01, index02, index03, index04, index05;

    //GIMAGE
    for (index01 = 0; index01 < MAX_GIMAGE2D_UI_MAIN_NUM; index01++)
        GIMAGE2D::ProcessForMemory(&mUI_MAIN[index01], tPresentTime, tValidTimeLength);
    for (index01 = 0; index01 < MAX_GIMAGE2D_UI_ITEM_NUM; index01++)
        Img2::ProcessForMemoryItem(index01, tPresentTime, tValidTimeLength);
    for (index01 = 0; index01 < MAX_GIMAGE2D_UI_ICON_NUM; index01++)
        GIMAGE2D::ProcessForMemory(&mUI_ICON[index01], tPresentTime, tValidTimeLength);
    for (index01 = 0; index01 < MAX_GIMAGE2D_UI_SKILL_INFO_NUM; index01++)
        GIMAGE2D::ProcessForMemory(&mUI_SKILLINFO[index01], tPresentTime, tValidTimeLength);
    for (index01 = 0; index01 < MAX_GIMAGE2D_UI_HELP_NUM; index01++)
        GIMAGE2D::ProcessForMemory(&mUI_HELP[index01], tPresentTime, tValidTimeLength);
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_AVATAR_EFFECT_SORT_NUM; index02++)
            GIMAGE2D::ProcessForMemory(&mUI_BUFFICON[index01][index02], tPresentTime, tValidTimeLength);
    }
    for (index01 = 0; index01 < MAX_VALID_ZONE_NUMBER; index01++)
        GIMAGE2D::ProcessForMemory(&mUI_LOAD[index01], tPresentTime, tValidTimeLength);

#ifdef USE_ITEM_ADD_IN
    Img2::ProcessForMemoryItemAddIn(tPresentTime, tValidTimeLength);
#endif

    //GMOBJECT
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < MAX_GMOBJECT_CHARACTER_SORT_NUM; index03++)
                mMOB_001[index01][index02][index03].ProcessForMemory( tPresentTime, tValidTimeLength );
        }
    }
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < 1000; index03++)
                mMOB_WING[index01][index02][index03].ProcessForMemory( tPresentTime, tValidTimeLength );
        }
    }
    for (index01 = 0; index01 < 3; index01++)
    {
        for (index02 = 0; index02 < 2; index02++)
        {
            for (index03 = 0; index03 < 35; index03++)
                mMOB_003[index01][index02][index03].ProcessForMemory( tPresentTime, tValidTimeLength );
        }
    }
    for (index01 = 0; index01 < 320; index01++)
        mMOB_004[index01].ProcessForMemory( tPresentTime, tValidTimeLength );
    for (index01 = 0; index01 < 249; index01++)
        mMOB_005[index01].ProcessForMemory( tPresentTime, tValidTimeLength );
    for (index01 = 0; index01 < 15; index01++)
        mMOB_STELLAR[index01].ProcessForMemory( tPresentTime, tValidTimeLength );
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < MAX_GMOBJECT_CHARACTER_SORT_NUM; index03++)
                mMOB_002[index01][index02][index03].ProcessForMemory( tPresentTime, tValidTimeLength );
        }
    }
#ifdef USE_28_MOBJECT
    for (index01 = 0; index01 < MAX_28_MOBJECT_ADD; index01++)
        mMOB_005_ADD[index01].ProcessForMemory( tPresentTime, tValidTimeLength );
#endif

    //GMOTION
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GENDER_FOR_MOTION; index02++)
        {
            for (index03 = 0; index03 < MAX_GSOBJECT_WEAPON_TYPE_NUM; index03++)
            {
                for (index04 = 0; index04 < MAX_GMOTION_CHARACTER_MOTION_NUM; index04++)
                {
                    mCHARACTER_MOTION[index01][index02][index03][index04].ProcessForMemory( tPresentTime, tValidTimeLength);
                }
            }
        }
    }
    for (index01 = 0; index01 < MAX_GSOBJECT_NPC_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < MAX_GMOTION_NPC_MOTION_NUM; index02++)
            mNPC_MOTION[index01][index02].ProcessForMemory( tPresentTime, tValidTimeLength);
    }
#ifdef USE_28_NPC
    for (index01 = 0; index01 < MAX_ADD_NPC; index01++)
    {
        for (index02 = 0; index02 < MAX_GMOTION_NPC_MOTION_NUM; index02++)
            m28NPC_MOTION[index01][index02].ProcessForMemory( tPresentTime, tValidTimeLength);
    }
#endif
    for (index01 = 0; index01 < MAX_GSOBJECT_MONSTER_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < MAX_GMOTION_MONSTER_MOTION_NUM; index02++)
            mMONSTER_MOTION[index01][index02].ProcessForMemory( tPresentTime, tValidTimeLength);
    }
    for (index01 = 0; index01 < MAX_GSOBJECT_PET_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_PET_GROWTH_NUM; index02++)
        {
            for (index03 = 0; index03 < MAX_GMOTION_PET_MOTION_NUM; index03++)
                mPET_MOTION[index01][index02][index03].ProcessForMemory( tPresentTime, tValidTimeLength);
        }
    }
    for (index01 = 0; index01 < 3; index01++)
    {
        for (index02 = 0; index02 < 2; index02++)
        {
            mSYMBOL_MOTION[index01][index02].ProcessForMemory(tPresentTime, tValidTimeLength);
            nSYMBOL_MOTION[index01][index02].ProcessForMemory(tPresentTime, tValidTimeLength);
        }
    }
    for (index01 = 0; index01 < MAX_GSOBJECT_ANIMAL_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < MAX_GMOTION_ANIMAL_MOTION_NUM; index02++)
            mANIMAL_MOTION[index01][index02].ProcessForMemory( tPresentTime, tValidTimeLength);
    }
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_CLIENT_TRIBE; index02++)
        {
            for (index03 = 0; index03 < MAX_GSOBJECT_WEAPON_TYPE_NUM; index03++)
            {
                for (index04 = 0; index04 < MAX_GMOTION_CHARACTER_MOTION_NUM; index04++)
                    mCHARACTER2_MOTION[index01][index02][index03][index04].ProcessForMemory(tPresentTime, tValidTimeLength);
            }
        }
    }

    //GSOBJECT
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < MAX_GSOBJECT_HAIR_SORT_NUM; index03++)
                mHAIR[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < MAX_GSOBJECT_FACE_SORT_NUM; index03++)
                mFACE[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < MAX_GSOBJECT_BODY_SORT_NUM; index03++)
                mBODY[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);
            
            for (index03 = 0; index03 < MAX_GSOBJECT_BODY_SORT_NUM; index03++)
                mBODY_GXCW[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < MAX_GSOBJECT_FOOT_SORT_NUM; index03++)
                mFOOT[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < MAX_GSOBJECT_FOOT_SORT_NUM; index03++)
                mFOOT_GXCW[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < MAX_GSOBJECT_WEAPON_SORT_NUM; index03++)
                mWEAPON1[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < MAX_GSOBJECT_WEAPON_SORT_NUM; index03++)
                mWEAPON2[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < MAX_GSOBJECT_WEAPON_SORT_NUM; index03++)
                mWEAPON3[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < MAX_GSOBJECT_WEAPON_SORT_NUM; index03++)
                mWEAPON1_GXCW[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < MAX_GSOBJECT_WEAPON_SORT_NUM; index03++)
                mWEAPON2_GXCW[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < MAX_GSOBJECT_WEAPON_SORT_NUM; index03++)
                mWEAPON3_GXCW[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < 2; index03++)
                mSYMBOL1[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < 1; index03++)
                mOBJCOORD[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < 15; index03++)
                mCAPE[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < 1; index03++)
                mGMHAT[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < 8; index03++)
                mFLAG[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < 2; index03++)
                mSYMBOL2[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < MAX_GSOBJECT_WARMODE_SORT_NUM; index03++)
                mWARMODE[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < MAX_GSOBJECT_BODY_SORT_NUM; index03++)
                nBODY[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < MAX_GSOBJECT_FOOT_SORT_NUM; index03++)
                nFOOT[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < MAX_GSOBJECT_WARMODE_SORT_NUM; index03++)
                nWARMODE[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < 8; index03++)
                nFLAG[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < 2; index03++)
                nSYMBOL2[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < 2; index03++)
                nSYMBOL1[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < 4; index03++)
                mNEWCAPE[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < 1; index03++)
                nNEWSYMBOL[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < MAX_GSOBJECT_COSTUME_SORT_NUM; index03++)
                mCOSTUME[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < 13; index03++)
                mCOSTUME_F[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < MAX_GSOBJECT_COSTUME_SORT_NUM; index03++)
                nCOSTUME[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < 13; index03++)
                nCOSTUME_F[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < 10; index03++)
            {
                nGXCW_COSTUME[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);
            }
#ifdef USE_28_CAPE
            for (index03 = 0; index03 < MAX_28_CAPE_SORT_NUM; index03++)
                m28Cape[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);            
#endif
#ifdef USE_28_COSTUME
            for (index03 = 0; index03 < MAX_28_COSTUME_SORT_NUM; index03++) {
                m28Costume[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);
                n28Costume[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);
            }
#endif
#ifdef USE_28_DECO1
            for (index03 = 0; index03 < MAX_28_DECO1_SORT_NUM; index03++) {
                m28DECO1[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);
                n28DECO1[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);
            }
#endif
        }
    }
    for (index01 = 0; index01 < MAX_GSOBJECT_NPC_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < 1; index02++)
            mNPC[index01][index02].ProcessForMemory(tPresentTime, tValidTimeLength);
    }
#ifdef USE_28_NPC
    for (index01 = 0; index01 < MAX_ADD_NPC; index01++)
    {
        for (index02 = 0; index02 < 1; index02++)
            m28NPC[index01][index02].ProcessForMemory(tPresentTime, tValidTimeLength);
    }
#endif
    for (index01 = 0; index01 < MAX_GSOBJECT_MONSTER_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < 1; index02++)
            mMONSTER_HEAD[index01][index02].ProcessForMemory(tPresentTime, tValidTimeLength);

        for (index02 = 0; index02 < 4; index02++)
            mMONSTER_BODY[index01][index02].ProcessForMemory(tPresentTime, tValidTimeLength);

        for (index02 = 0; index02 < 1; index02++)
            mMONSTER_WEAPON[index01][index02].ProcessForMemory(tPresentTime, tValidTimeLength);
    }
    for (index01 = 0; index01 < MAX_GSOBJECT_PET_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_PET_GROWTH_NUM; index02++)
        {
            for (index03 = 0; index03 < 1; index03++)
                mPET[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);
        }
    }
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < MAX_GSOBJECT_DECO1_SORT_NUM; index03++)
                mDECO1[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < MAX_GSOBJECT_DECO2_SORT_NUM; index03++)
                mDECO2[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < MAX_GSOBJECT_DECO3_SORT_NUM; index03++)
                mDECO3[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < MAX_GSOBJECT_DECO4_SORT_NUM; index03++)
                mDECO4[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);
        }
    }
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < MAX_GSOBJECT_ITEM_TYPE_NUM; index03++)
            {
                for (index04 = 0; index04 < MAX_GSOBJECT_ITEM_SORT_NUM; index04++)
                {
                    for (index05 = 0; index05 < MAX_GSOBJECT_ENCHANT_NUM; index05++)
                        mENCHANT[index01][index02][index03][index04][index05].ProcessForMemory(tPresentTime, tValidTimeLength);
#ifdef USE_28_ENCHANT
                    for (index05 = 0; index05 < MAX_GSOBJECT_ENCHANT_NUM2; index05++)
                        mmENCHANT[index01][index02][index03][index04][index05].ProcessForMemory(tPresentTime, tValidTimeLength);
#endif
                }
            }
        }
    }
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < 1; index03++)
                nHAT[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);
        }
    }
    for (index01 = 0; index01 < MAX_GSOBJECT_ANIMAL_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < 1; index02++)
            mANIMAL[index01][index02].ProcessForMemory(tPresentTime, tValidTimeLength);
    }
    mANIMAL_OLD.ProcessForMemory(tPresentTime, tValidTimeLength);
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < MAX_GSOBJECT_DECO1_SORT_NUM; index03++)
                nDECO1[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < MAX_GSOBJECT_DECO2_SORT_NUM; index03++)
                nDECO2[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < MAX_GSOBJECT_DECO3_SORT_NUM; index03++)
                nDECO3[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < MAX_GSOBJECT_DECO4_SORT_NUM; index03++)
                nDECO4[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);

            for (index03 = 0; index03 < MAX_GSOBJECT_DECO_OLD_SORT_NUM; index03++)
                mDECO_OLD1[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);
        }
    }

#ifdef USE_28_PET
    for (index01 = 0; index01 < MAX_28_PET_SORT_NUM; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_PET_GROWTH_NUM; index02++)
        {
            for (index03 = 0; index03 < 1; index03++)
                m28PET_S[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);
            for (index03 = 0; index03 < MAX_GMOTION_PET_MOTION_NUM; index03++)
                m28PET_M[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);
        }
    }
#endif

    //GSOUND
    for (index01 = 0; index01 < MAX_PRE_TRIBE; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_GENDER_SORT_NUM; index02++)
        {
            for (index03 = 0; index03 < 8; index03++)
            {
                for (index04 = 0; index04 < 116; index04++)
                    mSOUND_01[index01][index02][index03][index04].ProcessForMemory( tPresentTime, tValidTimeLength );
            }
        }
    }
    for (index01 = 0; index01 < 66; index01++)
    {
        for (index02 = 0; index02 < 3; index02++)
            mSOUND_03[index01][index02].ProcessForMemory( tPresentTime, tValidTimeLength );
    }
    for (index01 = 0; index01 < 291; index01++)
    {
        for (index02 = 0; index02 < 21; index02++)
            mSOUND_04[index01][index02].ProcessForMemory( tPresentTime, tValidTimeLength );
    }
    for (index01 = 0; index01 < 410; index01++)
        mSOUND_05[index01].ProcessForMemory( tPresentTime, tValidTimeLength );
    for (index01 = 0; index01 < 3; index01++)
    {
        for (index02 = 0; index02 < 2; index02++)
        {
            for (index03 = 0; index03 < 4; index03++)
            {
                for (index04 = 0; index04 < 12; index04++)
                    mSOUND_06[index01][index02][index03][index04].ProcessForMemory( tPresentTime, tValidTimeLength );
            }
        }
    }
    for (index01 = 0; index01 < 3; index01++)
    {
        for (index02 = 0; index02 < 2; index02++)
        {
            for (index03 = 0; index03 < 8; index03++)
            {
                for (index04 = 0; index04 < 116; index04++)
                    mSOUND_02[index01][index02][index03][index04].ProcessForMemory( tPresentTime, tValidTimeLength );
            }
        }
    }

#ifdef USE_EMOTION
    for (index01 = 0; index01 < MAX_EMOTION_NUM; index01++)
    {
        my.mGIF[index01].ProcessForMemory( tPresentTime, tValidTimeLength );
    }
#endif

#ifdef USE_GUILD_LOGO
    for (index01 = 0; index01 < MAX_GUILD_LOGO_FOLDER; index01++)
        for (index02 = 0; index02 < MAX_GUILD_LOGO_PNG; index02++)
        {
            GIMAGE2D::ProcessForMemory(&my.mGuildLogo[index01][index02], tPresentTime, tValidTimeLength);
        }
#endif

#ifdef TOURNAMENT_REGISTER
    for (index01 = 0; index01 < 3; index01++)
        GIMAGE2D::ProcessForMemory(&my.mTournament[index01], tPresentTime, tValidTimeLength);
#endif
    for (index01 = 0; index01 < MAX_PNG_UI_NUM; index01++)
    {
        GIMAGE2D::ProcessForMemory(&my.mPNG_UI[index01], tPresentTime, tValidTimeLength);
    }
    for (index01 = 0; index01 < MAX_POPUP_ROW_ITEM; index01++)
    {
        GIMAGE2D::ProcessForMemory(&my.mPOPUI_ROW_1[index01], tPresentTime, tValidTimeLength);
    }
    for (index01 = 0; index01 < MAX_POPUP_ROW_ITEM; index01++)
    {
        GIMAGE2D::ProcessForMemory(&my.mPOPUI_ROW_2[index01], tPresentTime, tValidTimeLength);
    }
    for (index01 = 0; index01 < MAX_POPUP_ROW_ITEM; index01++)
    {
        GIMAGE2D::ProcessForMemory(&my.mPOPUI_ROW_3[index01], tPresentTime, tValidTimeLength);
    }

#ifdef USE_WING_ANIMATE
    GMOBJECT::ProcessForMemory(&mWing, tPresentTime, tValidTimeLength);
#endif

#ifdef USE_ADD_PET
    for (index01 = 0; index01 < MAX_PET_ADD_NUM; index01++)
    {
        for (index02 = 0; index02 < MAX_GSOBJECT_PET_GROWTH_NUM; index02++)
        {
            for (index03 = 0; index03 < MAX_GSOBJECT_PET_3D_NUM; index03++)
            {
                my.mPET[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);
            }
            for (index03 = 0; index03 < MAX_GMOTION_PET_MOTION_NUM; index03++)
            {
                my.mPET_MOTION[index01][index02][index03].ProcessForMemory(tPresentTime, tValidTimeLength);
            }
        }
    }
#endif

}

BOOL GDATA::CheckValidCharacterMotion(int aType, int aSort)
{
    BOOL result;

    switch (aSort)
    {
    case 0:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 1:
        if (aType < 0 || aType > 7)
            goto LABEL_231;
        result = 1;
        break;
    case 2:
        if (aType < 0 || aType > 7)
            goto LABEL_231;
        result = 1;
        break;
    case 3:
        switch (aType)
        {
        case 0:
        case 2:
        case 4:
        case 6:
            result = 1;
            break;
        default:
            goto LABEL_231;
        }
        break;
    case 4:
        switch (aType)
        {
        case 1:
        case 3:
        case 5:
        case 7:
            result = 1;
            break;
        default:
            goto LABEL_231;
        }
        break;
    case 5:
        switch (aType)
        {
        case 1:
        case 3:
        case 5:
        case 7:
            result = 1;
            break;
        default:
            goto LABEL_231;
        }
        break;
    case 6:
        switch (aType)
        {
        case 1:
        case 3:
        case 5:
        case 7:
            result = 1;
            break;
        default:
            goto LABEL_231;
        }
        break;
    case 7:
        switch (aType)
        {
        case 1:
        case 3:
        case 5:
        case 7:
            result = 1;
            break;
        default:
            goto LABEL_231;
        }
        break;
    case 9:
        switch (aType)
        {
        case 1:
        case 3:
        case 5:
        case 7:
            result = 1;
            break;
        default:
            goto LABEL_231;
        }
        break;
    case 10:
        if (aType < 0 || aType > 7)
            goto LABEL_231;
        result = 1;
        break;
    case 11:
        if (aType < 0 || aType > 7)
            goto LABEL_231;
        result = 1;
        break;
    case 12:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 13:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 14:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 15:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 16:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 17:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 18:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 19:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 20:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 21:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 22:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 23:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 30:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 31:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 32:
        if (aType < 0 || aType > 7)
            goto LABEL_231;
        result = 1;
        break;
    case 33:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 34:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 35:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 36:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 37:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 38:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 39:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 40:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 41:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 42:
        if (aType != 3)
            goto LABEL_231;
        result = 1;
        break;
    case 43:
        if (aType != 3)
            goto LABEL_231;
        result = 1;
        break;
    case 44:
        if (aType != 3)
            goto LABEL_231;
        result = 1;
        break;
    case 45:
        if (aType != 3)
            goto LABEL_231;
        result = 1;
        break;
    case 46:
        if (aType != 3)
            goto LABEL_231;
        result = 1;
        break;
    case 48:
        if (aType != 5)
            goto LABEL_231;
        result = 1;
        break;
    case 49:
        if (aType != 5)
            goto LABEL_231;
        result = 1;
        break;
    case 50:
        if (aType != 5)
            goto LABEL_231;
        result = 1;
        break;
    case 51:
        if (aType != 5)
            goto LABEL_231;
        result = 1;
        break;
    case 52:
        if (aType != 5)
            goto LABEL_231;
        result = 1;
        break;
    case 54:
        if (aType != 7)
            goto LABEL_231;
        result = 1;
        break;
    case 55:
        if (aType != 7)
            goto LABEL_231;
        result = 1;
        break;
    case 56:
        if (aType != 7)
            goto LABEL_231;
        result = 1;
        break;
    case 57:
        if (aType != 7)
            goto LABEL_231;
        result = 1;
        break;
    case 58:
        if (aType != 7)
            goto LABEL_231;
        result = 1;
        break;
    case 60:
        if (aType != 3)
            goto LABEL_231;
        result = 1;
        break;
    case 61:
        if (aType != 5)
            goto LABEL_231;
        result = 1;
        break;
    case 62:
        if (aType != 7)
            goto LABEL_231;
        result = 1;
        break;
    case 63:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 64:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 65:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 66:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 67:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 68:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 69:
        if (aType != 3)
            goto LABEL_231;
        result = 1;
        break;
    case 70:
        if (aType != 3)
            goto LABEL_231;
        result = 1;
        break;
    case 71:
        if (aType != 5)
            goto LABEL_231;
        result = 1;
        break;
    case 72:
        if (aType != 5)
            goto LABEL_231;
        result = 1;
        break;
    case 73:
        if (aType != 7)
            goto LABEL_231;
        result = 1;
        break;
    case 74:
        if (aType != 7)
            goto LABEL_231;
        result = 1;
        break;
    case 75:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 76:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    case 81:
        if (aType != 3)
            goto LABEL_231;
        result = 1;
        break;
    case 82:
        if (aType != 5)
            goto LABEL_231;
        result = 1;
        break;
    case 83:
        if (aType != 7)
            goto LABEL_231;
        result = 1;
        break;
    case 85:
        if (aType != 3)
            goto LABEL_231;
        result = 1;
        break;
    case 86:
        if (aType != 3)
            goto LABEL_231;
        result = 1;
        break;
    case 87:
        if (aType != 5)
            goto LABEL_231;
        result = 1;
        break;
    case 88:
        if (aType != 5)
            goto LABEL_231;
        result = 1;
        break;
    case 89:
        if (aType != 7)
            goto LABEL_231;
        result = 1;
        break;
    case 90:
        if (aType != 7)
            goto LABEL_231;
        result = 1;
        break;
    case 91:
    case 92:
    case 93:
    case 94:
    case 95:
        if (aType)
            goto LABEL_231;
        result = 1;
        break;
    default:
    LABEL_231:
        result = 0;
        break;
    }
    return result;
}

GMOTION* GDATA::ReturnCharacterMotion(int aPreviousTribe, int aGender, int aType, int aSort, int aLevel1, int aLevel2, int tAnimalNumber, int tAnimalAbsorb)
{
    if (aPreviousTribe < 0 || aPreviousTribe > 2 || aGender < 0 || aGender > 1 || !CheckValidCharacterMotion(aType, aSort))
        return &mCHARACTER_MOTION[0][0][0][125];
    
    int mIdx = 0;
    int aAnimalNumber = tAnimalNumber;
    if ( tAnimalAbsorb )
    {
        aAnimalNumber = 0;
    }

    if( aAnimalNumber > 0 )
    {
        switch ( mANIMAL_SYSTEM.GetAnimalIdx( aAnimalNumber ) )
        {
        case 0://tiger
        case 3:
        case 6:
        case 40://Black Tiger(1)
        case 41://Black Tiger(2)
            mIdx = 100;
            break;
        case 1://boar
        case 4:
        case 7:
            mIdx = 102;
            break;
        case 2://deer,stag
        case 5:
        case 8:
        case 12://christmas deer,stag
        case 32://Green Deer
        case 33://Dragon Deer
            mIdx = 104;
            break;
        case  9://bear
        case 10:
        case 11:
        case 55:
            mIdx = 106;
            break;
        case 13://ferret
        case 14:
        case 15:
            mIdx = 108;
            break;
        case 16://bull
        case 17:
        case 18:
        case 49://New
        case 50://New
        case 51://New
        case 52://Blue bambi
        case 56://Pink Lion
            mIdx = 110;
            break;
        case 19://wolf
        case 20:
        case 21:
            mIdx = 112;
            break;
        case 22://lion
        case 23:
        case 24:
        case 57://Golden Lion
            mIdx = 114;
            break;
        case 25://puma
        case 26:
        case 27:
        case 48:
            mIdx = 116;
            break;
        case 28://Red Nine Tailed Fox
            mIdx = 118;
            break;
        case 29://Blue Nine Tailed Fox
            mIdx = 120;
            break;
        case 30://Purple Kirin
            mIdx = 122;
            break;
        case 31://Purple Kirin
            mIdx = 124;
            break;
        case 53://RedSnake
        case 54://BlackSnake
            mIdx = 132;
            break;

    //??
    //    case 34://War Green Devil
    //    case 35://War Pink Devil
    //        mIdx = 126;
    //        break;
    //    case 36://Green Giant Tortoise
    //    case 37://Black Giant Tortoise
    //        mIdx = 128;
    //         break;
    //    case 38://White Dragon Horse
    //    case 39://Black Dragon Horse
    //        break;
        }
    }

    if ( mIdx == 0 )
    {
        //printf("aType=%d\taSort=%d\taLevel1=%d\n", aType, aSort, aLevel1);

        if ( aType == 1 && aSort == 10 )
            return &mCHARACTER_MOTION[aPreviousTribe][aGender][aType][9];

        if ( aType % 2 || aSort != 1 || aLevel1 <= 112 )
            return &mCHARACTER_MOTION[aPreviousTribe][aGender][aType][aSort];
        if ( aLevel2 >= 1 )
            return &mCHARACTER_MOTION[aPreviousTribe][aGender][0][84];
        return &mCHARACTER_MOTION[aPreviousTribe][aGender][0][77];
    }
    else
    {
        switch ( aSort )
        {
        case 1:
            return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][mIdx];
        case 2:
        case 32:
            return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][mIdx+1];
        }
        return &mCHARACTER2_MOTION[aPreviousTribe][aGender][aType][aSort];
    }

    //if (aAnimalNumber <= 1301)
    //{
    //    if (aAnimalNumber != 1301)
    //    {
    //        if (aAnimalNumber > 814)
    //        {
    //            switch (aAnimalNumber)
    //            {
    //            case 815:
    //                goto WOLF;
    //            case 816:
    //                goto LION;
    //            case 817:
    //                goto LABEL_43;
    //            case 818:
    //                goto LABEL_57;
    //            case 819:
    //                goto BOAR;
    //            case 820:
    //                goto LABEL_50;
    //            case 821:
    //                goto LABEL_64;
    //            default:
    //                goto LABEL_141;
    //            }
    //        }
    //        if (aAnimalNumber != 814)
    //        {
    //            if (aAnimalNumber < 510)
    //                goto LABEL_141;
    //            if (aAnimalNumber <= 511)
    //            {
    //            LABEL_43:
    //                switch (aSort)
    //                {
    //                case 1:
    //                    return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][104];
    //                case 2:
    //                case 32:
    //                    return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][105];
    //                }
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][aType][aSort];
    //            }
    //            if (aAnimalNumber != 559)
    //            {
    //            LABEL_141:
    //                if (aType % 2 || aSort != 1 || aLevel1 <= 112)
    //                    return &mCHARACTER_MOTION[aPreviousTribe][aGender][aType][aSort];
    //                if (aLevel2 >= 1)
    //                    return &mCHARACTER_MOTION[aPreviousTribe][aGender][0][84];
    //                return &mCHARACTER_MOTION[aPreviousTribe][aGender][0][77];
    //            }
    //        }
    //    }
    //TIGER:
    //    switch (aSort)
    //    {
    //    case 1:
    //        return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][100];
    //    case 2:
    //    case 32:
    //        return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][101];
    //    }
    //    return &mCHARACTER2_MOTION[aPreviousTribe][aGender][aType][aSort];
    //}
    //if (aAnimalNumber > 1936)
    //{
    //    if (aAnimalNumber > 17044)
    //    {
    //        switch (aAnimalNumber)
    //        {
    //        case 17045:
    //        BOAR:
    //            switch (aSort)
    //            {
    //            case 1:
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][102];
    //            case 2:
    //            case 32:
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][103];
    //            default:
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][aType][aSort];
    //            }
    //            break;
    //        case 17046:
    //            goto LABEL_43;
    //        case 17047:
    //        LABEL_50:
    //            switch (aSort)
    //            {
    //            case 1:
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][106];
    //            case 2:
    //            case 32:
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][107];
    //            default:
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][aType][aSort];
    //            }
    //            break;
    //        case 17048:
    //        LABEL_57:
    //            switch (aSort)
    //            {
    //            case 1:
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][108];
    //            case 2:
    //            case 32:
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][109];
    //            default:
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][aType][aSort];
    //            }
    //            break;
    //        case 17049:
    //        case 17058:
    //        LABEL_64:
    //            switch (aSort)
    //            {
    //            case 1:
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][110];
    //            case 2:
    //            case 32:
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][111];
    //            default:
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][aType][aSort];
    //            }
    //            break;
    //        case 17050:
    //        WOLF:
    //            switch (aSort)
    //            {
    //            case 1:
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][112];
    //            case 2:
    //            case 32:
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][113];
    //            default:
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][aType][aSort];
    //            }
    //            break;
    //        case 17051:
    //        LION:
    //            switch (aSort)
    //            {
    //            case 1:
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][114];
    //            case 2:
    //            case 32:
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][115];
    //            default:
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][aType][aSort];
    //            }
    //            break;
    //        case 17059:
    //        case 17060:
    //        case 17061:
    //            switch (aSort)
    //            {
    //            case 1:
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][116];
    //            case 2:
    //            case 32:
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][117];
    //            default:
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][aType][aSort];
    //            }
    //            break;
    //        default:
    //            goto LABEL_141;
    //        }
    //    }
    //    else
    //    {
    //        if (aAnimalNumber == 17044)
    //            goto TIGER;
    //        if (aAnimalNumber > 2317)
    //        {
    //            if (aAnimalNumber < 2422)
    //                goto LABEL_141;
    //            if (aAnimalNumber <= 2441)
    //            {
    //                switch (aSort)
    //                {
    //                case 1:
    //                    return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][116];
    //                case 2:
    //                case 32:
    //                    return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][117];
    //                }
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][aType][aSort];
    //            }
    //            if (aAnimalNumber != 7011)
    //                goto LABEL_141;
    //            goto TIGER;
    //        }
    //        if (aAnimalNumber == 2317)
    //        {
    //            switch (aSort)
    //            {
    //            case 1:
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][124];
    //            case 2:
    //            case 32:
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][125];
    //            default:
    //                return &mCHARACTER2_MOTION[aPreviousTribe][aGender][aType][aSort];
    //            }
    //        }
    //        else
    //        {
    //            switch (aAnimalNumber)
    //            {
    //            case 2266:
    //            case 2267:
    //            case 2268:
    //            case 2269:
    //            case 2270:
    //            case 2271:
    //            case 2272:
    //            case 2273:
    //            case 2274:
    //            case 2275:
    //                switch (aSort)
    //                {
    //                case 1:
    //                    return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][118];
    //                case 2:
    //                case 32:
    //                    return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][119];
    //                default:
    //                    return &mCHARACTER2_MOTION[aPreviousTribe][aGender][aType][aSort];
    //                    break;
    //                }
    //                break;
    //            case 2276:
    //            case 2277:
    //            case 2278:
    //            case 2279:
    //            case 2280:
    //            case 2281:
    //            case 2282:
    //            case 2283:
    //            case 2284:
    //            case 2285:
    //                switch (aSort)
    //                {
    //                case 1:
    //                    return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][120];
    //                case 2:
    //                case 32:
    //                    return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][121];
    //                default:
    //                    return &mCHARACTER2_MOTION[aPreviousTribe][aGender][aType][aSort];
    //                }
    //                break;
    //            case 2316:
    //                switch (aSort)
    //                {
    //                case 1:
    //                    return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][122];
    //                case 2:
    //                case 32:
    //                    return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][123];
    //                default:
    //                    return &mCHARACTER2_MOTION[aPreviousTribe][aGender][aType][aSort];
    //                }
    //                break;
    //            default:
    //                goto LABEL_141;
    //            }
    //        }
    //    }
    //}
    //else if (aAnimalNumber >= 1917)
    //{
    //    switch (aSort)
    //    {
    //    case 1:
    //        return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][104];
    //    case 2:
    //    case 32:
    //        return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][105];
    //    default:
    //        return &mCHARACTER2_MOTION[aPreviousTribe][aGender][aType][aSort];
    //    }
    //}
    //else
    //{
    //    switch (aAnimalNumber)
    //    {
    //    case 1302:
    //    case 1305:
    //    case 1308:
    //        goto BOAR;
    //    case 1303:
    //    case 1306:
    //    case 1309:
    //    case 1316:
    //        goto LABEL_43;
    //    case 1304:
    //    case 1307:
    //        goto TIGER;
    //    case 1313:
    //    case 1314:
    //    case 1315:
    //        goto LABEL_50;
    //    case 1317:
    //    case 1318:
    //    case 1319:
    //        goto LABEL_57;
    //    case 1320:
    //    case 1321:
    //    case 1322:
    //        goto LABEL_64;
    //    case 1323:
    //    case 1324:
    //    case 1325:
    //        goto WOLF;
    //    case 1326:
    //    case 1327:
    //    case 1328:
    //        goto LION;
    //    case 1329:
    //    case 1330:
    //    case 1331:
    //        switch (aSort)
    //        {
    //        case 1:
    //            return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][116];
    //        case 2:
    //            return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][117];
    //        case 32:
    //            return &mCHARACTER2_MOTION[aPreviousTribe][aGender][0][117];
    //        default:
    //            return &mCHARACTER2_MOTION[aPreviousTribe][aGender][aType][aSort];
    //        }
    //        break;
    //    default:
    //        goto LABEL_141;
    //    }
    //}
    //return NULL;
}


GMOTION* GDATA::ReturnNPCMotion(int aType, int aSort)
{
#ifdef USE_28_NPC
    if (aType >= MAX_GSOBJECT_NPC_SORT_NUM && aType < MAX_END_NPC && aSort >= 0 && aSort <= 1)
        return &m28NPC_MOTION[aType - MAX_GSOBJECT_NPC_SORT_NUM][aSort];
#endif

    if (aType >= 0 && aType < MAX_GSOBJECT_NPC_SORT_NUM && aSort >= 0 && aSort <= 1)
        return &mNPC_MOTION[aType][aSort];

    return &mNPC_MOTION[0][2];
}

GMOTION* GDATA::ReturnMonsterMotion(int aType, int aSort)
{
    //GMOTION *result = NULL;
    //if ( aType < 0 || aType > 299 || aSort < 0 || aSort > 19 )
    //    return &mMONSTER_MOTION[0][20];
    //switch ( aSort )
    //{
    //    case 0:
    //    case 1:
    //    case 3:
    //    case 4:
    //    case 5:
    //    case 7:
    //    case 8:
    //    case 12:
    //    case 19:
    //        result = &mMONSTER_MOTION[aType][aSort];
    //        break;
    //    default:
    //        result = &mMONSTER_MOTION[0][20];
    //        break;
    //}

    if (aType >= 0 && aType <= 299 && aSort >= 0 && aSort <= 20)
    {
        switch (aSort)
        {
        case 0:
        case 1:
        case 3:
        case 4:
        case 5:
        case 7:
        case 8:
        case 12:
        case 19:
            return &mMONSTER_MOTION[aType][aSort];
        }
    }
    return &mMONSTER_MOTION[0][20];
}

int GDATA::ReturnCharacterMotionFrameNum(int aPreviousTribe, int aGender, int aType, int aSort, int aLevel1, int aLevel2, int aAnimalNumber, BOOL tLoadSort, int aAnimalAbsorb)
{
    GMOTION* result = ReturnCharacterMotion(aPreviousTribe, aGender, aType, aSort, aLevel1, aLevel2, aAnimalNumber, aAnimalAbsorb);
    return result->GetTotalFrameNum(tLoadSort);
}

int GDATA::ReturnNPCMotionFrameNum(int tType, int tSort)
{
    GMOTION* result = ReturnNPCMotion(tType, tSort);
    return result->GetTotalFrameNum(0);
}

int GDATA::ReturnMonsterMotionFrameNum(int tType, int tSort)
{
    GMOTION* result = ReturnMonsterMotion(tType, tSort);
    return result->GetTotalFrameNum(1);
}

GSOUND* GDATA::ReturnCharacterSound(int aPreviousTribe, int aGender, int aType, int aSort, int aLevel1, int aLevel2, int aAnimalNumber)
{
    if (aPreviousTribe < 0 || aPreviousTribe > 2 || aGender < 0 || aGender > 1 || !CheckValidCharacterMotion(aType, aSort))
        return &mSOUND_01[0][0][0][115];
    if (aAnimalNumber <= 1301)
    {
        if (aAnimalNumber == 1301)
            goto LABEL_27;
        if (aAnimalNumber > 814)
        {
            switch (aAnimalNumber)
            {
            case 815:
                goto LABEL_57;
            case 816:
                goto LABEL_62;
            case 817:
                goto LABEL_37;
            case 818:
                goto LABEL_47;
            case 819:
                goto LABEL_32;
            case 820:
                goto LABEL_42;
            case 821:
                goto LABEL_52;
            default:
                goto LABEL_67;
            }
        }
        if (aAnimalNumber == 814)
            goto LABEL_27;
        if (aAnimalNumber < 510)
        {
        LABEL_67:
            if (aType % 2 || aSort != 1 || aLevel1 <= 112)
                return &mSOUND_01[aPreviousTribe][aGender][aType][aSort];
            if (aLevel2 >= 1)
                return &mSOUND_01[aPreviousTribe][aGender][0][84];
            return &mSOUND_01[aPreviousTribe][aGender][0][77];
        }
        if (aAnimalNumber > 511)
        {
            if (aAnimalNumber != 559)
                goto LABEL_67;
        LABEL_27:
            if (aSort == 1)
                return &mSOUND_02[aPreviousTribe][aGender][0][100];
            if (aSort == 2)
                return &mSOUND_02[aPreviousTribe][aGender][0][101];
            return &mSOUND_02[aPreviousTribe][aGender][aType][aSort];
        }
    LABEL_37:
        if (aSort == 1)
            return &mSOUND_02[aPreviousTribe][aGender][0][104];
        if (aSort == 2)
            return &mSOUND_02[aPreviousTribe][aGender][0][105];
        return &mSOUND_02[aPreviousTribe][aGender][aType][aSort];
    }
    if (aAnimalNumber <= 1936)
    {
        if (aAnimalNumber < 1917)
        {
            switch (aAnimalNumber)
            {
            case 1302:
            case 1305:
            case 1308:
                goto LABEL_32;
            case 1303:
            case 1306:
            case 1309:
            case 1316:
                goto LABEL_37;
            case 1304:
            case 1307:
                goto LABEL_27;
            case 1313:
            case 1314:
            case 1315:
                goto LABEL_42;
            case 1317:
            case 1318:
            case 1319:
                goto LABEL_47;
            case 1320:
            case 1321:
            case 1322:
                goto LABEL_52;
            case 1323:
            case 1324:
            case 1325:
            case 1339:
            case 1340:
            case 1341:
                goto LABEL_57;
            case 1326:
            case 1327:
            case 1328:
            case 1329:
            case 1330:
            case 1331:
            case 1332:
            case 1333:
            case 1334:
            case 1335:
            case 1336:
            case 1337:
            case 1338:
                goto LABEL_62;
            default:
                goto LABEL_67;
            }
        }
        goto LABEL_37;
    }
    if (aAnimalNumber > 17044)
    {
        switch (aAnimalNumber)
        {
        case 17045:
        LABEL_32:
            if (aSort == 1)
            {
                return &mSOUND_02[aPreviousTribe][aGender][0][102];
            }
            else if (aSort == 2)
            {
                return &mSOUND_02[aPreviousTribe][aGender][0][103];
            }
            else
            {
                return &mSOUND_02[aPreviousTribe][aGender][aType][aSort];
            }
            break;
        case 17046:
            goto LABEL_37;
        case 17047:
        LABEL_42:
            if (aSort == 1)
            {
                return &mSOUND_02[aPreviousTribe][aGender][0][106];
            }
            else if (aSort == 2)
            {
                return &mSOUND_02[aPreviousTribe][aGender][0][107];
            }
            else
            {
                return &mSOUND_02[aPreviousTribe][aGender][aType][aSort];
            }
            break;
        case 17048:
        LABEL_47:
            if (aSort == 1)
            {
                return &mSOUND_02[aPreviousTribe][aGender][0][108];
            }
            else if (aSort == 2)
            {
                return &mSOUND_02[aPreviousTribe][aGender][0][109];
            }
            else
            {
                return &mSOUND_02[aPreviousTribe][aGender][aType][aSort];
            }
            break;
        case 17049:
        case 17058:
        LABEL_52:
            if (aSort == 1)
            {
                return &mSOUND_02[aPreviousTribe][aGender][0][110];
            }
            else if (aSort == 2)
            {
                return &mSOUND_02[aPreviousTribe][aGender][0][111];
            }
            else
            {
                return &mSOUND_02[aPreviousTribe][aGender][aType][aSort];
            }
            break;
        case 17050:
        LABEL_57:
            if (aSort == 1)
            {
                return &mSOUND_02[aPreviousTribe][aGender][0][112];
            }
            else if (aSort == 2)
            {
                return &mSOUND_02[aPreviousTribe][aGender][0][113];
            }
            else
            {
                return &mSOUND_02[aPreviousTribe][aGender][aType][aSort];
            }
            break;
        case 17051:
        case 17059:
        case 17060:
        case 17061:
            goto LABEL_62;
        default:
            goto LABEL_67;
        }
    }
    else
    {
        if (aAnimalNumber == 17044)
            goto LABEL_27;
        if (aAnimalNumber > 2441)
        {
            if (aAnimalNumber != 7011)
                goto LABEL_67;
            goto LABEL_27;
        }
        if (aAnimalNumber < 2422)
        {
            switch (aAnimalNumber)
            {
            case 2266:
            case 2267:
            case 2268:
            case 2269:
            case 2270:
            case 2271:
            case 2272:
            case 2273:
            case 2274:
            case 2275:
            case 2276:
            case 2277:
            case 2278:
            case 2279:
            case 2280:
            case 2281:
            case 2282:
            case 2283:
            case 2284:
            case 2285:
            case 2316:
            case 2317:
                goto LABEL_27;
            default:
                goto LABEL_67;
            }
        }
    LABEL_62:
        if (aSort == 1)
        {
            return &mSOUND_02[aPreviousTribe][aGender][0][114];
        }
        else if (aSort == 2)
        {
            return &mSOUND_02[aPreviousTribe][aGender][0][115];
        }
        else
        {
            return &mSOUND_02[aPreviousTribe][aGender][aType][aSort];
        }
    }
}

GSOUND* GDATA::ReturnNPCSound(int tType, int tSort)
{
    if (tType < 0 || tType > 65 || tSort < 0 || tSort > 2)
        return &mSOUND_03[0][2];
    return &mSOUND_03[tType][tSort];
}

GSOUND* GDATA::ReturnMonsterSound(int tType, int tSort)
{
    if (tType >= 0 && tType <= 290)
    {
        switch (tSort)
        {
        case 0:
        case 1:
        case 3:
        case 4:
        case 5:
        case 7:
        case 8:
        case 12:
        case 19:
            return &mSOUND_04[tType][tSort];
        }
    }
    return &mSOUND_04[0][20];
}

BOOL IsValidSobjectCostume(int tCostumeIndex)
{
    if (tCostumeIndex >= 118 && tCostumeIndex <= 130)
    {
        return TRUE;
    }
    if (tCostumeIndex >= 100 && tCostumeIndex <= 117)
    {
        return TRUE;
    }
    if (tCostumeIndex >= 0 && tCostumeIndex < MAX_GSOBJECT_COSTUME_SORT_NUM)
    {
        return TRUE;
    }
    return FALSE;
}

void GDATA::DrawCostume(void* tAvatarObject, int tCostumeIndex, int tDrawSort, float tHeightForCulling, GMOTION* tMOTION, BOOL tLoadSort)
{
    AVATAR_OBJECT* This = (AVATAR_OBJECT*)tAvatarObject;
    GSOBJECT* tCostumeSobject = NULL;
    BOOL isGXCW = FALSE;
    GSOBJECT3* tGXCWCostumeSobject = NULL;
    int num = 0;

    if (IsValidSobjectCostume(tCostumeIndex))
    {
        if (tCostumeIndex >= 118 && tCostumeIndex <= 130)
        {
            if (tCostumeIndex == 123)
            {
                num = 106;
                tCostumeSobject = This->mDATA.aTribe == 3 ? &m28Costume[This->mDATA.aPreviousTribe][This->mDATA.aGender][0] : &m28Costume[This->mDATA.aPreviousTribe][This->mDATA.aGender][0];
            }
            else
            {
                num = 118;
                tGXCWCostumeSobject = This->mDATA.aTribe == 3 ? &nGXCW_COSTUME[This->mDATA.aPreviousTribe][This->mDATA.aGender][0] : &nGXCW_COSTUME[This->mDATA.aPreviousTribe][This->mDATA.aGender][0];
            }
        }
        else if (tCostumeIndex >= 100 && tCostumeIndex <= 117)
        {
            num = 100;
            tCostumeSobject = This->mDATA.aTribe == 3 ? &n28Costume[This->mDATA.aPreviousTribe][This->mDATA.aGender][0] : &m28Costume[This->mDATA.aPreviousTribe][This->mDATA.aGender][0];
            //if (This->mDATA.aTribe == 3)
            //    tCostumeSobject = &n28Costume[This->mDATA.aPreviousTribe][This->mDATA.aGender][tCostumeIndex - 100];
            //else
            //    tCostumeSobject = &m28Costume[This->mDATA.aPreviousTribe][This->mDATA.aGender][tCostumeIndex - 100];
        }
        else if (tCostumeIndex >= 0 && tCostumeIndex < MAX_GSOBJECT_COSTUME_SORT_NUM)
        {
            if (tCostumeIndex < MAX_GSOBJECT_COSTUME_SORT_NUM)
            {
                tCostumeSobject = This->mDATA.aTribe == 3 ? &mGDATA->nCOSTUME[This->mDATA.aPreviousTribe][This->mDATA.aGender][0] : &mGDATA->mCOSTUME[This->mDATA.aPreviousTribe][This->mDATA.aGender][0];
                //if (This->mDATA.aTribe == 3)
                //    tCostumeSobject = &mGDATA->nCOSTUME[This->mDATA.aPreviousTribe][This->mDATA.aGender][tCostumeIndex];
                //else
                //    tCostumeSobject = &mGDATA->mCOSTUME[This->mDATA.aPreviousTribe][This->mDATA.aGender][tCostumeIndex];
            }
        }
        if(tCostumeSobject)
            tCostumeSobject = &tCostumeSobject[tCostumeIndex-num];
        if (tCostumeSobject)
        {
            tCostumeSobject->DisplaySObject(tDrawSort, This->mDATA.aAction.aFrame, This->mDATA.aAction.aLocation, This->mDATA.aAction.aFront, tHeightForCulling, tMOTION, tLoadSort);
        }
        if(tGXCWCostumeSobject)
            tGXCWCostumeSobject = &tGXCWCostumeSobject[tCostumeIndex - num];
        if (tGXCWCostumeSobject)
        {
            tGXCWCostumeSobject->DisplaySObject(tDrawSort, This->mDATA.aAction.aFrame, This->mDATA.aAction.aLocation, This->mDATA.aAction.aFront, tHeightForCulling, tMOTION, tLoadSort);
        }
    }
}

BOOL IsValidSobjectPet(int tPet3DIndex, int tPetGrowthIndex, int tPetMotionNum)
{
    BOOL result = FALSE;
    if (tPet3DIndex < 0 || tPet3DIndex >= MAX_GSOBJECT_PET_ADD_SORT_NUM)
    {
    }
    else if (tPetGrowthIndex < 0 || tPetGrowthIndex >= 6)
    {
    }
    else if (tPetMotionNum < 0 || tPetMotionNum >= 2)
    {
    }
    else
    {
        result = TRUE;
    }
    return result;
}

void GDATA::DrawPet(int tPet3DIndex, int tPetGrowthIndex, int tPetMotionNum, int tDrawSort, float pFrame, float tS[3], float tL[3], float tA, float tHeightForCulling, GMOTION* tMOTION, BOOL tLoadSort)
{
    GSOBJECT* tSOBJECT = NULL;
    if (IsValidSobjectPet(tPet3DIndex, tPetGrowthIndex, tPetMotionNum))
    {
        if (tPet3DIndex >= 0 && tPet3DIndex < MAX_GSOBJECT_PET_SORT_NUM)
        {
            tSOBJECT = &mGDATA->mPET[tPet3DIndex][tPetGrowthIndex][tPetMotionNum];
        }
        #ifdef USE_ADD_PET
        else if (tPet3DIndex >= MAX_GSOBJECT_PET_SORT_NUM && tPet3DIndex < MAX_GSOBJECT_PET_ADD_SORT_NUM)
        {
            tSOBJECT = &my.mPET[tPet3DIndex - MAX_GSOBJECT_PET_SORT_NUM][tPetGrowthIndex][tPetMotionNum];
        }
        #endif
        if (tSOBJECT)
        {
            tSOBJECT->DisplaySObject(tDrawSort, pFrame, tL, tA, tHeightForCulling, tMOTION, tLoadSort, tS);
        }
    }
}

GMOTION* GDATA::GetPetMotion(int tPet3DIndex, int tPetGrowthIndex, int tPetMotionNum)
{
    GMOTION* tMotion = NULL;
    if (IsValidSobjectPet(tPet3DIndex, tPetGrowthIndex, tPetMotionNum))
    {
        if (tPet3DIndex >= 0 && tPet3DIndex < MAX_GSOBJECT_PET_SORT_NUM)
        {
            tMotion = &mGDATA->mPET_MOTION[tPet3DIndex][tPetGrowthIndex][tPetMotionNum];
        }
        #ifdef USE_ADD_PET
        else if (tPet3DIndex >= MAX_GSOBJECT_PET_SORT_NUM && tPet3DIndex < MAX_GSOBJECT_PET_ADD_SORT_NUM)
        {
            tMotion = &my.mPET_MOTION[tPet3DIndex - MAX_GSOBJECT_PET_SORT_NUM][tPetGrowthIndex][tPetMotionNum];
        }
        #endif
    }
    return tMotion;
}

BOOL IsValidSobjectMount(int tMount3DIndex, int tMountMotionNum)
{
    BOOL result = FALSE;
    if (tMount3DIndex < 0 || tMount3DIndex >= MAX_GSOBJECT_ANIMAL_SORT_NUM)
    {
    }
    else if (tMountMotionNum < 0 || tMountMotionNum >= 3)
    {
    }
    else
    {
        result = TRUE;
    }
    return result;
}

void GDATA::DrawAnimal(int tMount3DIndex, int tMountMotionNum, int tDrawSort, float pFrame, float tL[3], float tA, float tHeightForCulling, GMOTION* tMOTION, BOOL tLoadSort)
{
    GSOBJECT* tSOBJECT = NULL;
    GSOBJECT_OLD* tSOBJECT_OLD = NULL;
    if (IsValidSobjectMount(tMount3DIndex, tMountMotionNum))
    {
        if (tMount3DIndex >= 0 && tMount3DIndex < MAX_GSOBJECT_ANIMAL_SORT_NUM)
        {
            if (tMount3DIndex == 48)
            {
                tSOBJECT_OLD = &mGDATA->mANIMAL_OLD;
                tSOBJECT = NULL;
            }
            else
            {
                tSOBJECT = &mGDATA->mANIMAL[tMount3DIndex][0];
                tSOBJECT_OLD = NULL;
            }
        }
        if (tSOBJECT)
        {
            tSOBJECT->DisplaySObject(tDrawSort, pFrame, tL, tA, tHeightForCulling, tMOTION, tLoadSort);
        }
        if (tSOBJECT_OLD)
        {
            tSOBJECT_OLD->DisplaySObject(tDrawSort, pFrame, tL, tA, tHeightForCulling, tMOTION, tLoadSort);
        }
    }
}

GMOTION* GDATA::GetAnimalMotion(int tMount3DIndex, int tMountMotionNum)
{
    GMOTION* tMotion = NULL;
    if (IsValidSobjectMount(tMount3DIndex, tMountMotionNum))
    {
        if (tMount3DIndex >= 0 && tMount3DIndex < MAX_GSOBJECT_ANIMAL_SORT_NUM)
        {
            tMotion = &mGDATA->mANIMAL_MOTION[tMount3DIndex][tMountMotionNum];
        }
    }
    return tMotion;
}

float MyCustom::GetNewFrame(int tTotalFrame)
{
    return (float)((int)((mApp->hPresentElapsedSeconds) * 30.0f) % tTotalFrame);
}

void DrawNewEnchant(int aPreviousTribe, int aGender, ITEM_INFO* iITEM, int tReinforcement, int tDrawSort, float pFrame, float tCoord[3], float tYAngle, float tHeightForCulling, GMOTION* tMOTION, BOOL tLoadSort)
{
#ifdef USE_28_ENCHANT
    if (iITEM && (tReinforcement >= 0 && tReinforcement <= 3))
    {
        GSOBJECT_OLD* s0 = &mGDATA->mENCHANT[aPreviousTribe][aGender][iITEM->iType - 1][iITEM->iSort - 1][5 + tReinforcement];
        GSOBJECT_OLD* s1 = &mmENCHANT[aPreviousTribe][aGender][iITEM->iType - 1][iITEM->iSort - 1][3];

        if (!s1->mCheckValidState)
        {
            s1->mCheckValidState = TEA_LOAD_SOBJECT_FN(s1);
        }

        //GSOBJECT_OLD::DisplaySObject(s1, tDrawSort, pFrame, tCoord, tYAngle, tHeightForCulling, tMOTION, tLoadSort);
        //if(tReinforcement==3)
        GSOBJECT_OLD::DisplaySObject(s0, tDrawSort, pFrame, tCoord, tYAngle, tHeightForCulling, tMOTION, tLoadSort);
        GSOBJECT_OLD::DisplaySObject(s1, tDrawSort, pFrame, tCoord, tYAngle, tHeightForCulling, tMOTION, tLoadSort);
        GSOBJECT_OLD::DisplaySObject(s1, tDrawSort, pFrame, tCoord, tYAngle - 0.5f, tHeightForCulling, tMOTION, tLoadSort);
        GSOBJECT_OLD::DisplaySObject(s1, tDrawSort, pFrame, tCoord, tYAngle + 0.5f, tHeightForCulling, tMOTION, tLoadSort);
    }
#endif
}

BOOL Draw28Cape(int aPreviousTribe, int aGender, ITEM_INFO* iITEM, int tDrawSort, float pFrame, float tCoord[3], float tYAngle, float tHeightForCulling, GMOTION* tMOTION, BOOL tLoadSort)
{
    if (!iITEM)
        return FALSE;
    if (iITEM->iIndex != 94100)
        return FALSE;

    BOOL result = FALSE;
#ifdef USE_28_CAPE

    result = TRUE;
    m28Cape[aPreviousTribe][aGender][0].DisplaySObject(tDrawSort, pFrame, tCoord, tYAngle, tHeightForCulling, tMOTION, tLoadSort);

#endif

    return result;
}

int GetM28(int mobID)
{
    return mobID - MAX_28_MOBJECT_ADD_MIN - 1;
}

GMOBJECT* GetMobject28(int mobID)
{
#ifdef USE_28_MOBJECT
    if (mobID > MAX_28_MOBJECT_ADD_MIN && mobID <= MAX_28_MOBJECT_ADD_MAX)
    {
        return &mMOB_005_ADD[GetM28(mobID)];
    }
#endif
    return NULL;
}

//============================================================================================================
int GetTotalFrameNum4( int mobID, BOOL tLoadSort )
{
    if ( mobID >= 0 && mobID < ARRAYSIZE(mGDATA->mMOB_004) )
    {
        return mGDATA->mMOB_004[mobID].GetTotalFrameNum( tLoadSort );
    }
    return 0;
}

void DisplayMObject4( int mobID, int tDrawSort, float pFrame, float tL[3], float tA[3], BOOL tLoadSort, float* fScale )
{
    if ( mobID >= 0 && mobID < ARRAYSIZE(mGDATA->mMOB_004) )
    {
        mGDATA->mMOB_004[mobID].DisplayMObject( tDrawSort, pFrame, tL, tA, tLoadSort, fScale );
    }
}
//============================================================================================================

//============================================================================================================
int GetTotalFrameNum5( int mobID, BOOL tLoadSort )
{
    if (mobID >= 0 && mobID < MAX_28_MOBJECT_ADD_MIN)
    {
        return mGDATA->mMOB_005[mobID].GetTotalFrameNum( tLoadSort );
    }
#ifdef USE_28_MOBJECT
    else if (mobID > MAX_28_MOBJECT_ADD_MIN && mobID <= MAX_28_MOBJECT_ADD_MAX)
    {
        return mMOB_005_ADD[GetM28(mobID)].GetTotalFrameNum( tLoadSort );
    }
#endif
    return 0;
}

void DisplayMObject5( int mobID, int tDrawSort, float pFrame, float tL[3], float tA[3], BOOL tLoadSort, float* fScale )
{
    if (mobID >= 0 && mobID < MAX_28_MOBJECT_ADD_MIN)
    {
        mGDATA->mMOB_005[mobID].DisplayMObject( tDrawSort, pFrame, tL, tA, tLoadSort, fScale );
    }
#ifdef USE_28_MOBJECT
    else if (mobID > MAX_28_MOBJECT_ADD_MIN && mobID <= MAX_28_MOBJECT_ADD_MAX)
    {
        mMOB_005_ADD[GetM28(mobID)].DisplayMObject( tDrawSort, pFrame, tL, tA, tLoadSort, fScale );
    }
#endif
}
//============================================================================================================

void Draw28Deco1(int sobject_id, int aTribe, int aPreviousTribe, int aGender, int tDrawSort, float pFrame, float tCoord[3], float tYAngle, float tHeightForCulling, GMOTION* tMOTION, BOOL tLoadSort)
{
    GSOBJECT* s = NULL;
    if (sobject_id >= DECO1_28_START_ID && sobject_id <= DECO1_28_END_ID)
    {
        if (sobject_id >= DECO1_28_START_ID)
        {
            s = &m28DECO1[aPreviousTribe][aGender][sobject_id - DECO1_28_START_ID];
        }
        //else
        //{
        //    if (aTribe == 3)
        //        s = &n28DECO1[aPreviousTribe][aGender][sobject_id - DECO1_28_START_ID];
        //    else
        //        s = &m28DECO1[aPreviousTribe][aGender][sobject_id - DECO1_28_START_ID];
        //}
    }

    if (s)
        s->DisplaySObject(tDrawSort, pFrame, tCoord, tYAngle, tHeightForCulling, tMOTION, tLoadSort);
}

void Draw28Pet(int growth_id, int tDrawSort, float tCoord[3], float tYAngle, float tHeightForCulling, BOOL tLoadSort)
{
#ifdef USE_28_PET
    GSOBJECT* s = NULL;
    GMOTION* t = NULL;
    if (growth_id >= 0 && growth_id <= 5)
    {
        s = &m28PET_S[0][growth_id][0];
        t = &m28PET_M[0][growth_id][0];
        int tFrameNum = t->GetTotalFrameNum( tLoadSort );
        if (tFrameNum > 0)
        {
            s->DisplaySObject(tDrawSort, my.GetNewFrame(tFrameNum), tCoord, tYAngle, tHeightForCulling, t, tLoadSort);
        }
    }
#endif
}

void DrawNPC(NPC_OBJECT* This, int tDrawSort, float tLength, GMOTION* tMOTION)
{
    GSOBJECT* s = NULL;
    int id = This->nInfo->nDataSortNumber3D - 1;

    if (id >= 0 && id < MAX_GSOBJECT_NPC_SORT_NUM)
        s = &mGDATA->mNPC[id][0];
    #ifdef USE_28_NPC
    else if (id >= MAX_GSOBJECT_NPC_SORT_NUM && id < MAX_END_NPC)
        s = &m28NPC[id - MAX_GSOBJECT_NPC_SORT_NUM][0];
    #endif

    if (s)
        s->DisplaySObject(tDrawSort, This->nAction.aFrame, This->nAction.aLocation, This->nAction.aFront, tLength, tMOTION, 0);    
}


