#include "H01_Platform.h"
#include "H07_GUI.h"

BOOL NPCUI::Init( void )
{
    dwElixirIconTime = 0;
    nElixirIconIndex = 0;
    mActive = 0;
    nPage[0] = -1;
    nPage[1] = -1;
    nPage[2] = -1;
    nPage[3] = -1;
    nPage[4] = -1;
    nPage[5] = -1;
    mNeedBloodShopInfo = 0;
    ZeroMemory( &mBloodShopData, sizeof( mBloodShopData ) );
    return 1;
}

void NPCUI::Free( void )
{
}

void NPCUI::InitForEnterZone( void )
{
    Init();
}

#define NPCSET(index) { \
    if (nPage[index] != -1) \
    { \
        mMYINFO->mUseAvatar.aInventory[nPage[index]][nIndex[index]][0] = uInv[index][0]; \
        mMYINFO->mUseAvatar.aInventory[nPage[index]][nIndex[index]][1] = uInv[index][1]; \
        mMYINFO->mUseAvatar.aInventory[nPage[index]][nIndex[index]][2] = uInv[index][2]; \
        mMYINFO->mUseAvatar.aInventory[nPage[index]][nIndex[index]][3] += uInv[index][3]; \
        mMYINFO->mUseAvatar.aInventory[nPage[index]][nIndex[index]][4] = uInv[index][4]; \
        mMYINFO->mUseAvatar.aInventory[nPage[index]][nIndex[index]][5] = uInv[index][5]; \
        mMYINFO->mUseAvatar.aInvenSocket[nPage[index]][nIndex[index]][0] = uInv[index][6]; \
        mMYINFO->mUseAvatar.aInvenSocket[nPage[index]][nIndex[index]][1] = uInv[index][7]; \
        mMYINFO->mUseAvatar.aInvenSocket[nPage[index]][nIndex[index]][2] = uInv[index][8]; \
        nPage[index] = -1; \
    } \
}

void NPCUI::Set( void )
{
    NPCSET(0);
    NPCSET(1);
    NPCSET(2);
    NPCSET(3);
    NPCSET(4);
    NPCSET(5);
}

void NPCUI::Off( void )
{
    int i;
    int j;

    for (i = 0; i < ARRAYSIZE(nPage); i++)
    {
        nPage[i] = -1;
        nIndex[i] = 0;
        for (j = 0; j < ARRAYSIZE(uInv[0]); j++)
            uInv[i][j] = 0;
    }
}

#define UNUSED_SV_WORLD40
#define MY_NPC_MENU_INIT
#ifdef MY_NPC_MENU_INIT
typedef struct {
    int nMenu;
    int nWorkId;
} ENPC_MENU;
ENPC_MENU nMenuList[100] = {
    { 0,  4}, //Meet Elder
    { 1,  5}, //Teach - Learn Skill
    { 2,  6}, //Storage - Storage for character
    { 3,  7}, //Guild Create
    { 4,  8}, //Shop Buy-Sell
    { 5,  9}, //Join Nangin
    { 6, 10}, //Craft
    { 7, 11}, //Teleport - Move
    { 8, 12}, //Warehouse - Storage for account
    { 9, 13}, //Upgrade - Improve - Enchant
    {10, 46}, //Seal Remove
    {11, 22}, //Socket Item
    {12, 15}, //Stats Reset
    {13, 16}, //Expand Guild
    {14, 17}, //Combine - skills combine at Elder
    {15, 41}, //Produce Pet
    {16, 42}, //Gear Break
    {17, 18}, //Upgrade - Upgrade Item to next item
    {18, 14}, //Socket Remove
    {19, 20}, //Move - Teleport - Guard Caption
    {20, 21}, //Purchase Buy-Sell 2
    {21, 47}, //Clan Recovery - go back to original clan
    {22, 23}, //Add Gem
    {23, 19}, //Gem Remove
    {24, 24}, //B4G Castle
    {25, 25}, //Degrade - Downgrade Item
    {26, 26}, //Combination
    {27, 27}, //Dice Challenge
    {28, 28}, //Clan Leader - for making ACL
    {29, 48}, //Fortress Lost Soul
    {30, 29}, //Convert - teach point to cp
    {31, 30}, //Excahnge - rare to rare / elite to elite
    {32, 55}, //Receive a transfer scroll - for transfer to other server
    {33, 40}, //Convert - playtime to teach point
    {34, 54}, //Refine
    {35, 36}, //Convert - cp to item
    {36, 33}, //Search & Buy
    {37, 34}, //Teach - Learn Skill - for nangin clan
    {38, 35}, //Clan Weapon
    {39, 37}, //Title
    {40, 38}, //CP RFC
    {41, 39}, //Rebirth
    {42, 43}, //Battle | Unlimited War Register?
    {43, 44}, //Battle | Unlimited War Enter?
    {44, 45}, //aPlayTime3 | VIP ?
    {45, 49}, //Return - Teleport to town
    {46, 50}, //Withdrawal
    {47, 51}, //S.Powerman - upgrade set v1 to v2
    {48, 52}, //Time Effect
    {49, 53}, //Circuit Valley - Valley of Deceased
    {50,  0}, //Empty Menu
    {51,  0}, //Empty Menu
    {52, 59}, //Wing Upgrade
    {53, 58}, //Wing Craft
    {54, 56}, //Additional Socket | Over Socket
    {55,  0}, //Empty Menu
    {56, 61}, //Move - Teleport - Guard - Odawa
    {57, 62}, //Daily Mission
    {58, 63}, //Cloak Upgrade
    {59,  0}, //Empty Menu
    {60,  0}, //Empty Menu
    {61,  0}, //Empty Menu
    {62, 64}, //Rain Water Heaven
    {63,  0}, //Empty Menu
    {64,  0}, //Empty Menu
    {65, 66}, //Craft - Beggar
    {66, 67}, //Add Ability
    {67, 68}, //ULT UPG - Ultimate Upgrade
    {68, 69}, //ULT REINF - Ultimate Reinforcement
    {69, 70}, //Unseal(ULT)
    {70, 71}, //Requiem P
    {71, 72}, //Requiem R
    {72, 73}, //Accs Trf.
    {73,  0}, //Empty Menu
    {74,  0}, //Empty Menu
    {75,  0}, //Empty Menu
    {76,  0}, //Empty Menu
    {77,  0}, //Empty Menu
    {78,  0}, //Empty Menu
    {79,  0}, //Empty Menu
    {80,  0}, //Empty Menu
    {81,  0}, //Empty Menu
    {82,  0}, //Empty Menu
    {83,  0}, //Empty Menu
    {84,  0}, //Empty Menu
    {85,  0}, //Empty Menu
    {86,  0}, //Empty Menu
    {87,  0}, //Empty Menu
    {88,  0}, //Empty Menu
    {89,  0}, //Empty Menu
    {91,  0}, //Empty Menu
    {92,  0}, //Empty Menu
    {93,  0}, //Empty Menu
    {94,  0}, //Empty Menu
    {95,  0}, //Empty Menu
    {96,  0}, //Empty Menu
    {97,  0}, //Empty Menu
    {98,  0}, //Empty Menu
    {99,  0}  //Empty Menu
};
#endif

void NPCUI::InitForClickNPC( NPC_OBJECT *tNPC_INFO )
{
    int i;
    int j;
    int v9;

    mUI->OffAllSubUI(1);
    nInfo = tNPC_INFO->nInfo;
    mActive = 1;
    nPage[0] = -1;
    nPage[1] = -1;
    nPage[2] = -1;
    nPage[3] = -1;
    nPage[4] = -1;
    nPage[5] = -1;
    for ( i = 0; i < ARRAYSIZE(bIsClick); i++ )
        bIsClick[i] = 0;
    for ( i = 0; i < ARRAYSIZE(mMenuBtn); i++ )
        mMenuBtn[i] = 0;
    for ( i = 0; i < ARRAYSIZE(nIndex); i++ )
    {
        nIndex[i] = 0;
        for ( j = 0; j < ARRAYSIZE(uInv[i]); j++ )
            uInv[i][j] = 0;
    }
    mMenuBtn[0] = 1;
    mMenuBtn[1] = 2;
    v9 = 2;
    
    #define CREATE_NPC_MENU(npc_obj, npc_id, menu_id, enable_or_disable) npc_obj[npc_id-1].nMenu[menu_id] = (enable_or_disable ? 2 : 1)
    #define NMENU_MEET_ELDER(npc_obj, npc_id, enable_or_disable) CREATE_NPC_MENU( npc_obj, npc_id, 0, enable_or_disable )
    #define NMENU_TEACH(npc_obj, npc_id, enable_or_disable) CREATE_NPC_MENU( npc_obj, npc_id, 1, enable_or_disable )
    #define NMENU_STORAGE(npc_obj, npc_id, enable_or_disable) CREATE_NPC_MENU( npc_obj, npc_id, 2, enable_or_disable )
    #define NMENU_SHOP_BUY_SELL(npc_obj, npc_id, enable_or_disable) CREATE_NPC_MENU( npc_obj, npc_id, 4, enable_or_disable )
    #define NMENU_SOCKET_ITEM(npc_obj, npc_id, enable_or_disable) CREATE_NPC_MENU( npc_obj, npc_id, 11, enable_or_disable )
    #define NMENU_SOCKET_REMOVE(npc_obj, npc_id, enable_or_disable) CREATE_NPC_MENU( npc_obj, npc_id, 18, enable_or_disable )
    #define NMENU_ADD_GEM(npc_obj, npc_id, enable_or_disable) CREATE_NPC_MENU( npc_obj, npc_id, 22, enable_or_disable )
    #define NMENU_GEM_REMOVE(npc_obj, npc_id, enable_or_disable) CREATE_NPC_MENU( npc_obj, npc_id, 23, enable_or_disable )
    #define NMENU_OVER_SOCKET(npc_obj, npc_id, enable_or_disable) CREATE_NPC_MENU( npc_obj, npc_id, 54, enable_or_disable )

    #define NMENU_DISABLE(npc_id, nmenu_idx) CREATE_NPC_MENU( mNPC[0].mDATA, npc_id, nmenu_idx, FALSE )

    #ifndef USE_SOCKET_GEM
    if (nInfo->nIndex == 5)
    {
        NMENU_SHOP_BUY_SELL(mNPC->mDATA, nInfo->nIndex, FALSE);
    }
    #endif

    #ifndef USE_TITLE
    NMENU_DISABLE( nInfo->nIndex, 39 );
    #endif

    #ifndef USE_HALO
    NMENU_DISABLE( nInfo->nIndex, 40 );
    #endif

    #ifndef MAX_IMPROVE_150
    NMENU_DISABLE( nInfo->nIndex, 10 );
    #endif

    #ifndef USE_SOCKET_GEM
    NMENU_DISABLE( nInfo->nIndex, 11 );
    NMENU_DISABLE( nInfo->nIndex, 18 );
    NMENU_DISABLE( nInfo->nIndex, 22 );
    NMENU_DISABLE( nInfo->nIndex, 23 );
    NMENU_DISABLE( nInfo->nIndex, 54 );
    #endif

    #ifndef USE_REFINE
    NMENU_DISABLE( nInfo->nIndex, 34 );
    #endif

    #ifdef LNW33
    NMENU_DISABLE( nInfo->nIndex, 35 );
    #endif

    #ifndef __REBIRTH__
    NMENU_DISABLE( nInfo->nIndex, 41 );
    NMENU_DISABLE( nInfo->nIndex, 47 );
    #endif

    #ifndef USE_WING
        #ifndef LNW33
            NMENU_DISABLE( nInfo->nIndex, 52 );
            NMENU_DISABLE( nInfo->nIndex, 53 );
        #else
            NMENU_DISABLE( nInfo->nIndex, 52 );
            //NMENU_DISABLE( nInfo->nIndex, 53 );
        #endif
    #endif
    
    #ifndef __REBIRTH__

    //#ifndef USE_TAILOR_ADDON
    NMENU_DISABLE( nInfo->nIndex, 67 );
    NMENU_DISABLE( nInfo->nIndex, 68 );
    NMENU_DISABLE( nInfo->nIndex, 69 );
    //#endif
    
    //#ifndef USE_BEGGAR_ADDON
    NMENU_DISABLE( nInfo->nIndex, 58 );
    NMENU_DISABLE( nInfo->nIndex, 65 );
    NMENU_DISABLE( nInfo->nIndex, 66 );
    //#endif

    #endif

    #ifndef USE_REQUIM
    NMENU_DISABLE( nInfo->nIndex, 70 );
    NMENU_DISABLE( nInfo->nIndex, 71 );
    #endif

    for ( i = 0; i < 100; i++ )
    {
        if ( nInfo->nMenu[i] == 2 && v9 <= 8 )
        {
            #ifdef MY_NPC_MENU_INIT
            ENPC_MENU* nMenu = (ENPC_MENU*)nMenuList;
            if (nMenu[i].nWorkId != 0)
                mMenuBtn[v9++] = nMenu[i].nWorkId;
            #else
            switch ( i )
            {
                case 0:
                    mMenuBtn[v9++] = 4;
                    break;
                case 1:
                    mMenuBtn[v9++] = 5;
                    break;
                case 2:
                    mMenuBtn[v9++] = 6;
                    break;
                case 3:
                    mMenuBtn[v9++] = 7;
                    break;
                case 4:
                    mMenuBtn[v9++] = 8;
                    break;
                case 5:
                    mMenuBtn[v9++] = 9;
                    break;
                case 6:
                    mMenuBtn[v9++] = 10;
                    break;
                case 7:
                    mMenuBtn[v9++] = 11;
                    break;
                case 8:
                    mMenuBtn[v9++] = 12;
                    break;
                case 9:
                    mMenuBtn[v9++] = 13;
                    break;
                case 10:
                    mMenuBtn[v9++] = 46;
                    break;
                case 11:
                    mMenuBtn[v9++] = 22;
                    break;
                case 12:
                    mMenuBtn[v9++] = 15;
                    break;
                case 13:
                    mMenuBtn[v9++] = 16;
                    break;
                case 14:
                    mMenuBtn[v9++] = 17;
                    break;
                case 15:
                    mMenuBtn[v9++] = 41;
                    break;
                case 16:
                    mMenuBtn[v9++] = 42;
                    break;
                case 17:
                    mMenuBtn[v9++] = 18;
                    break;
                case 18:
                    mMenuBtn[v9++] = 14;
                    break;
                case 19:
                    mMenuBtn[v9++] = 20;
                    break;
                case 20:
                    mMenuBtn[v9++] = 21;
                    break;
                case 21:
                    mMenuBtn[v9++] = 47;
                    break;
                case 22:
                    mMenuBtn[v9++] = 23;
                    break;
                case 23:
                    mMenuBtn[v9++] = 19;
                    break;
                case 24:
                    #ifndef UNUSED_SV_WORLD40
                    if ( mMAIN->mWorldIndex == 40 )
                        mMenuBtn[v9] = 0;
                    else
                    #endif
                        mMenuBtn[v9] = 24;
                    ++v9;
                    break;
                case 25:
                    mMenuBtn[v9++] = 25;
                    break;
                case 26:
                    mMenuBtn[v9++] = 26;
                    break;
                case 27:
                    mMenuBtn[v9++] = 27;
                    break;
                case 28:
                    #ifndef UNUSED_SV_WORLD40
                    if ( mMAIN->mWorldIndex == 40 )
                        mMenuBtn[v9] = 0;
                    else
                    #endif
                        mMenuBtn[v9] = 28;
                    ++v9;
                    break;
                case 29:
                    #ifndef UNUSED_SV_WORLD40
                    if ( mMAIN->mWorldIndex == 40 )
                        mMenuBtn[v9] = 0;
                    else
                    #endif
                        mMenuBtn[v9] = 48;
                    ++v9;
                    break;
                case 30:
                    mMenuBtn[v9++] = 29;
                    break;
                case 31:
                    mMenuBtn[v9++] = 30;
                    break;
                case 32:
                    mMenuBtn[v9++] = 55;
                    break;
                case 33:
                    mMenuBtn[v9++] = 40;
                    break;
                case 34:
                    mMenuBtn[v9++] = 54;
                    break;
                case 35:
                    mMenuBtn[v9++] = 36;
                    break;
                case 36:
                    mMenuBtn[v9++] = 33;
                    break;
                case 37:
                    mMenuBtn[v9++] = 34;
                    break;
                case 38:
                    #ifndef UNUSED_SV_WORLD40
                    if ( mMAIN->mWorldIndex == 40 )
                        mMenuBtn[v9] = 0;
                    else
                    #endif
                        mMenuBtn[v9] = 35;
                    ++v9;
                    break;
                case 39:
                    mMenuBtn[v9++] = 37;
                    break;
                case 40:
                    mMenuBtn[v9++] = 38;
                    break;
                case 41:
                    mMenuBtn[v9++] = 39;
                    break;
                case 42:
                    mMenuBtn[v9++] = 43;
                    break;
                case 43:
                    mMenuBtn[v9++] = 44;
                    break;
                case 44:
                    mMenuBtn[v9++] = 45;
                    break;
                case 45:
                    mMenuBtn[v9++] = 49;
                    break;
                case 46:
                    mMenuBtn[v9++] = 50;
                    break;
                case 47:
                    mMenuBtn[v9++] = 51;
                    break;
                case 48:
                    mMenuBtn[v9++] = 52;
                    break;
                case 49:
                    mMenuBtn[v9++] = 53;
                    break;
                case 52:
                    mMenuBtn[v9++] = 58;
                    break;
                case 53:
                    mMenuBtn[v9++] = 59;
                    break;
                case 54:
                    mMenuBtn[v9++] = 56;
                    break;
                case 56:
                    mMenuBtn[v9++] = 61;
                    break;
                case 57:
                    mMenuBtn[v9++] = 62;
                    break;
                case 58:
                    mMenuBtn[v9++] = 63;
                    break;
                case 62:
                    mMenuBtn[v9++] = 64;
                    break;
                case 65:
                    mMenuBtn[v9++] = 66;
                    break;
                case 66:
                    mMenuBtn[v9++] = 67;
                    break;
                case 67:
                    mMenuBtn[v9++] = 68;
                    break;
                case 68:
                    mMenuBtn[v9++] = 69;
                    break;
                case 69:
                    mMenuBtn[v9++] = 70;
                    break;
                case 70:
                    mMenuBtn[v9++] = 71;
                    break;
                case 71:
                    mMenuBtn[v9++] = 72;
                    break;
                case 72:
                    mMenuBtn[v9++] = 73;
                    break;
                default:
                    continue;
            }
            #endif
        }
    }
    mMenuBtn[9] = 3;
    nWorkIdx = 0;
    for ( i = 0; i < MAX_NPC_SPEECH_NUM1; i++ )
        nSpeechNum[i] = i >= nInfo->nSpeechNum;
    nSpeechIndex = -1;
    if ( tNPC_INFO->nAction.aSort != 1 )
    {
        tNPC_INFO->nAction.aSort = 1;
        tNPC_INFO->nAction.aFrame = 0.0f;
        if ( tNPC_INFO->nInfo->nIndex != 63 && tNPC_INFO->nInfo->nIndex != 113 && tNPC_INFO->nInfo->nIndex != 213 && tNPC_INFO->nInfo->nIndex != 313 && tNPC_INFO->nInfo->nIndex != 7 )
            tNPC_INFO->nAction.aFront = mUTIL->GetYAngle( tNPC_INFO->nAction.aLocation[0], tNPC_INFO->nAction.aLocation[2], mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0], mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2]);
        tNPC_INFO->PlayActionSound();
    }
}

void NPCUI::OffForClickNPC( void )
{
    if ( mActive )
    {
        mActive = 0;
        NPCSET(0);
        NPCSET(1);
        NPCSET(2);
        NPCSET(3);
        NPCSET(4);
        NPCSET(5);        
        mINVENUI->Off();
        if ( mEDITBOX->mDataIndex == 7 || mEDITBOX->mDataIndex == 17 )
            mEDITBOX->Set(0);
        nWorkIdx = -1;
    }
}

BOOL NPCUI::LBUTTONDOWN( int mX, int mY )
{
    BOOL result;

    if ( !mActive )
        return 0;
    switch ( nWorkIdx )
    {
        case 0:
            LButtonDown_000(mX, mY);
            result = 1;
            break;
        case 1:
            LButtonDown_001(mX, mY);
            result = 1;
            break;
        case 2:
            LButtonDown_002(mX, mY);
            result = 1;
            break;
        case 3:
            LButtonDown_003(mX, mY);
            result = 1;
            break;
        case 4:
            LButtonDown_004(mX, mY);
            result = 1;
            break;
        case 5:
            LButtonDown_005(mX, mY);
            result = 1;
            break;
        case 6:
            LButtonDown_006(mX, mY);
            result = 1;
            break;
        case 7:
            LButtonDown_007(mX, mY);
            result = 1;
            break;
        case 8:
            LButtonDown_008(mX, mY);
            result = 1;
            break;
        case 9:
            LButtonDown_009(mX, mY);
            result = 1;
            break;
        case 10:
            LButtonDown_010(mX, mY);
            result = 1;
            break;
        case 11:
            LButtonDown_011(mX, mY);
            result = 1;
            break;
        case 12:
            LButtonDown_012(mX, mY);
            result = 1;
            break;
        case 13:
            LButtonDown_013(mX, mY);
            result = 1;
            break;
        case 14:
            LButtonDown_014(mX, mY);
            result = 1;
            break;
        case 15:
            LButtonDown_015(mX, mY);
            result = 1;
            break;
        case 16:
            LButtonDown_016(mX, mY);
            result = 1;
            break;
        case 17:
            LButtonDown_017(mX, mY);
            result = 1;
            break;
        case 18:
            LButtonDown_018(mX, mY);
            result = 1;
            break;
        case 19:
            LButtonDown_019(mX, mY);
            result = 1;
            break;
        case 20:
            LButtonDown_020(mX, mY);
            result = 1;
            break;
        case 21:
            LButtonDown_021(mX, mY);
            result = 1;
            break;
        case 22:
            LButtonDown_022(mX, mY);
            result = 1;
            break;
        case 23:
            LButtonDown_023(mX, mY);
            result = 1;
            break;
        case 24:
            LButtonDown_024(mX, mY);
            result = 1;
            break;
        case 25:
            LButtonDown_025(mX, mY);
            result = 1;
            break;
        case 26:
            LButtonDown_026(mX, mY);
            result = 1;
            break;
        case 27:
            LButtonDown_027(mX, mY);
            result = 1;
            break;
        case 28:
            LButtonDown_028(mX, mY);
            result = 1;
            break;
        case 29:
            LButtonDown_029(mX, mY);
            result = 1;
            break;
        case 30:
            LButtonDown_030(mX, mY);
            result = 1;
            break;
        case 33:
            LButtonDown_033(mX, mY);
            result = 1;
            break;
        case 34:
            LButtonDown_034(mX, mY);
            result = 1;
            break;
        case 35:
            LButtonDown_035(mX, mY);
            result = 1;
            break;
        case 36:
            LButtonDown_036(mX, mY);
            result = 1;
            break;
        case 37:
            LButtonDown_037(mX, mY);
            result = 1;
            break;
        case 38:
            LButtonDown_038(mX, mY);
            result = 1;
            break;
        case 39:
            LButtonDown_039(mX, mY);
            result = 1;
            break;
        case 40:
            LButtonDown_040(mX, mY);
            result = 1;
            break;
        case 41:
            LButtonDown_041(mX, mY);
            result = 1;
            break;
        case 42:
            LButtonDown_042(mX, mY);
            result = 1;
            break;
        case 43:
            LButtonDown_043(mX, mY);
            result = 1;
            break;
        case 44:
            LButtonDown_044(mX, mY);
            result = 1;
            break;
        case 45:
            LButtonDown_045(mX, mY);
            result = 1;
            break;
        case 46:
            LButtonDown_046(mX, mY);
            result = 1;
            break;
        case 47:
            LButtonDown_047(mX, mY);
            result = 1;
            break;
        case 48:
            LButtonDown_048(mX, mY);
            result = 1;
            break;
        case 49:
            LButtonDown_049(mX, mY);
            result = 1;
            break;
        case 50:
            LButtonDown_050(mX, mY);
            result = 1;
            break;
        case 51:
            LButtonDown_051(mX, mY);
            result = 1;
            break;
        case 52:
            LButtonDown_052(mX, mY);
            result = 1;
            break;
        case 53:
            LButtonDown_053(mX, mY);
            result = 1;
            break;
        case 54:
            LButtonDown_054(mX, mY);
            result = 1;
            break;
        case 55:
            LButtonDown_055(mX, mY);
            result = 1;
            break;
        case 56:
            LButtonDown_056(mX, mY);
            result = 1;
            break;
        case 58:
            LButtonDown_058(mX, mY);
            result = 1;
            break;
        case 61:
            LButtonDown_061(mX, mY);
            result = 1;
            break;
        case 62:
            LButtonDown_062(mX, mY);
            result = 1;
            break;
        case 63:
            LButtonDown_063(mX, mY);
            result = 1;
            break;
        case 64:
            LButtonDown_064(mX, mY);
            result = 1;
            break;
        case 66:
            LButtonDown_066(mX, mY);
            result = 1;
            break;
        case 67:
            LButtonDown_067(mX, mY);
            result = 1;
            break;
        case 68:
            LButtonDown_068(mX, mY);
            result = 1;
            break;
        case 69:
            LButtonDown_069(mX, mY);
            result = 1;
            break;
        case 70:
            LButtonDown_070(mX, mY);
            result = 1;
            break;
        case 72:
            LButtonDown_072(mX, mY);
            result = 1;
            break;
        case 73:
            LButtonDown_073(mX, mY);
            result = 1;
            break;
        case 74:
            LButtonDown_074(mX, mY);
            result = 1;
            break;
        default:
            result = 1;
            break;
    }
    return result;
}

BOOL NPCUI::LBUTTONUP(int mX, int mY)
{
    BOOL result;

    if ( !mActive )
        return 0;
    switch ( nWorkIdx )
    {
        case 0:
            LButtonUp_000(mX, mY);
            result = 1;
            break;
        case 1:
            LButtonUp_001(mX, mY);
            result = 1;
            break;
        case 2:
            LButtonUp_002(mX, mY);
            result = 1;
            break;
        case 3:
            LButtonUp_003(mX, mY);
            result = 1;
            break;
        case 4:
            LButtonUp_004(mX, mY);
            result = 1;
            break;
        case 5:
            LButtonUp_005(mX, mY);
            result = 1;
            break;
        case 6:
            LButtonUp_006(mX, mY);
            result = 1;
            break;
        case 7:
            LButtonUp_007(mX, mY);
            result = 1;
            break;
        case 8:
            LButtonUp_008(mX, mY);
            result = 1;
            break;
        case 9:
            LButtonUp_009(mX, mY);
            result = 1;
            break;
        case 10:
            LButtonUp_010(mX, mY);
            result = 1;
            break;
        case 11:
            LButtonUp_011(mX, mY);
            result = 1;
            break;
        case 12:
            LButtonUp_012(mX, mY);
            result = 1;
            break;
        case 13:
            LButtonUp_013(mX, mY);
            result = 1;
            break;
        case 14:
            LButtonUp_014(mX, mY);
            result = 1;
            break;
        case 15:
            LButtonUp_015(mX, mY);
            result = 1;
            break;
        case 16:
            LButtonUp_016(mX, mY);
            result = 1;
            break;
        case 17:
            LButtonUp_017(mX, mY);
            result = 1;
            break;
        case 18:
            LButtonUp_018(mX, mY);
            result = 1;
            break;
        case 19:
            LButtonUp_019(mX, mY);
            result = 1;
            break;
        case 20:
            LButtonUp_020(mX, mY);
            result = 1;
            break;
        case 21:
            LButtonUp_021(mX, mY);
            result = 1;
            break;
        case 22:
            LButtonUp_022(mX, mY);
            result = 1;
            break;
        case 23:
            LButtonUp_023(mX, mY);
            result = 1;
            break;
        case 24:
            LButtonUp_024(mX, mY);
            result = 1;
            break;
        case 25:
            LButtonUp_025(mX, mY);
            result = 1;
            break;
        case 26:
            LButtonUp_026(mX, mY);
            result = 1;
            break;
        case 27:
            LButtonUp_027(mX, mY);
            result = 1;
            break;
        case 28:
            LButtonUp_028(mX, mY);
            result = 1;
            break;
        case 29:
            LButtonUp_029(mX, mY);
            result = 1;
            break;
        case 30:
            LButtonUp_030(mX, mY);
            result = 1;
            break;
        case 33:
            LButtonUp_033(mX, mY);
            result = 1;
            break;
        case 34:
            LButtonUp_034(mX, mY);
            result = 1;
            break;
        case 35:
            LButtonUp_035(mX, mY);
            result = 1;
            break;
        case 36:
            LButtonUp_036(mX, mY);
            result = 1;
            break;
        case 37:
            LButtonUp_037(mX, mY);
            result = 1;
            break;
        case 38:
            LButtonUp_038(mX, mY);
            result = 1;
            break;
        case 39:
            LButtonUp_039(mX, mY);
            result = 1;
            break;
        case 40:
            LButtonUp_040(mX, mY);
            result = 1;
            break;
        case 41:
            LButtonUp_041(mX, mY);
            result = 1;
            break;
        case 42:
            LButtonUp_042(mX, mY);
            result = 1;
            break;
        case 43:
            LButtonUp_043(mX, mY);
            result = 1;
            break;
        case 44:
            LButtonUp_044(mX, mY);
            result = 1;
            break;
        case 45:
            LButtonUp_045(mX, mY);
            result = 1;
            break;
        case 46:
            LButtonUp_046(mX, mY);
            result = 1;
            break;
        case 47:
            LButtonUp_047(mX, mY);
            result = 1;
            break;
        case 48:
            LButtonUp_048(mX, mY);
            result = 1;
            break;
        case 49:
            LButtonUp_049(mX, mY);
            result = 1;
            break;
        case 50:
            LButtonUp_050(mX, mY);
            result = 1;
            break;
        case 51:
            LButtonUp_051(mX, mY);
            result = 1;
            break;
        case 52:
            LButtonUp_052(mX, mY);
            result = 1;
            break;
        case 53:
            LButtonUp_053(mX, mY);
            result = 1;
            break;
        case 54:
            LButtonUp_054(mX, mY);
            result = 1;
            break;
        case 55:
            LButtonUp_055(mX, mY);
            result = 1;
            break;
        case 56:
            LButtonUp_056(mX, mY);
            result = 1;
            break;
        case 58:
            LButtonUp_058(mX, mY);
            result = 1;
            break;
        case 61:
            LButtonUp_061(mX, mY);
            result = 1;
            break;
        case 62:
            LButtonUp_062(mX, mY);
            result = 1;
            break;
        case 63:
            LButtonUp_063(mX, mY);
            result = 1;
            break;
        case 64:
            LButtonUp_064(mX, mY);
            result = 1;
            break;
        case 66:
            LButtonUp_066(mX, mY);
            result = 1;
            break;
        case 67:
            LButtonUp_067(mX, mY);
            result = 1;
            break;
        case 68:
            LButtonUp_068(mX, mY);
            result = 1;
            break;
        case 69:
            LButtonUp_069(mX, mY);
            result = 1;
            break;
        case 70:
            LButtonUp_070(mX, mY);
            result = 1;
            break;
        case 72:
            LButtonUp_072(mX, mY);
            result = 1;
            break;
        case 73:
            LButtonUp_073(mX, mY);
            result = 1;
            break;
        case 74:
            LButtonUp_074(mX, mY);
            result = 1;
            break;
        default:
            result = 1;
            break;
    }
    return result;
}

BOOL NPCUI::RBUTTONDOWN( int mX, int mY )
{
    BOOL result;

    if ( !mActive )
        return 0;
    switch ( nWorkIdx )
    {
        case 6:
            RButtonDown_006(mX, mY);
            result = 0;
            break;
        case 8:
            RButtonDown_008(mX, mY);
            result = 0;
            break;
        case 10:
            RButtonDown_010(mX, mY);
            result = 0;
            break;
        case 12:
            RButtonDown_012(mX, mY);
            result = 0;
            break;
        case 13:
            RButtonDown_013(mX, mY);
            result = 0;
            break;
        case 14:
            RButtonDown_014(mX, mY);
            result = 0;
            break;
        case 17:
            RButtonDown_017(mX, mY);
            result = 0;
            break;
        case 18:
            RButtonDown_018(mX, mY);
            result = 0;
            break;
        case 19:
            RButtonDown_019(mX, mY);
            result = 0;
            break;
        case 22:
            RButtonDown_022(mX, mY);
            result = 0;
            break;
        case 23:
            RButtonDown_023(mX, mY);
            result = 0;
            break;
        case 25:
            RButtonDown_025(mX, mY);
            result = 0;
            break;
        case 26:
            RButtonDown_026(mX, mY);
            result = 0;
            break;
        case 30:
            RButtonDown_030(mX, mY);
            result = 0;
            break;
        case 41:
            RButtonDown_041(mX, mY);
            result = 0;
            break;
        case 42:
            RButtonDown_042(mX, mY);
            result = 0;
            break;
        case 46:
            RButtonDown_046(mX, mY);
            result = 0;
            break;
        case 51:
            RButtonDown_051(mX, mY);
            result = 0;
            break;
        case 54:
            RButtonDown_054(mX, mY);
            result = 0;
            break;
        case 56:
            RButtonDown_056(mX, mY);
            result = 0;
            break;
        case 58:
            RButtonDown_058(mX, mY);
            result = 0;
            break;
        case 63:
            RButtonDown_063(mX, mY);
            result = 0;
            break;
        case 66:
            RButtonDown_066(mX, mY);
            result = 0;
            break;
        case 67:
            RButtonDown_067(mX, mY);
            result = 0;
            break;
        case 68:
            RButtonDown_068(mX, mY);
            result = 0;
            break;
        case 69:
            RButtonDown_069(mX, mY);
            result = 0;
            break;
        case 70:
            RButtonDown_070(mX, mY);
            result = 0;
            break;
        case 72:
            RButtonDown_072(mX, mY);
            result = 0;
            break;
        case 73:
            RButtonDown_073(mX, mY);
            result = 0;
            break;
        default:
            result = 1;
            break;
    }
    return result;
}

BOOL NPCUI::RBUTTONUP( int mX, int mY )
{
    return mActive;
}

BOOL NPCUI::KEYBOARD( void )
{
    DWORD i;

    if ( !mActive )
        return 0;
    for ( i = 0; i < mGXD[0].mKeyboardBufferedDataNum && (mGXD[0].mKeyboardBufferedData[i].dwData & 0x80) == 0; ++i )
        ;
    if ( i == mGXD[0].mKeyboardBufferedDataNum )
        return 1;
    if ( mGXD[0].mKeyboardBufferedData[i].dwOfs != DIK_ESCAPE )
        return 1;
    if ( !mMYINFO->mUseAvatar.aTitle )
        mMYINFO->iTribeCallType = 0;
    if ( mDiceState == 4 )
    {
        if ( mDiceResult )
        {
            if ( mDiceResult == 1 )
                mMYINFO->mUseAvatar.aMoney += mDiceBetValue * mDiceValue02;
        }
        else
        {
            mMYINFO->mUseAvatar.aKillOtherTribe += mDiceBetValue * mDiceValue02;
        }
        mDiceState = 1;
        mDiceValue01 = -1;
        mDiceValue02 = 0;
        unkC7 = 0;
        unkC8 = 0;
    }
    OffForClickNPC();
    return 1;
}

void NPCUI::Draw( int mX, int mY )
{
    if (mActive)
    {
        mPOINTER->Set(0);
        switch ( nWorkIdx )
        {
            case 0:
                Draw_000(mX, mY);
                break;
            case 1:
                Draw_001(mX, mY);
                break;
            case 2:
                Draw_002(mX, mY);
                break;
            case 3:
                Draw_003(mX, mY);
                break;
            case 4:
                Draw_004(mX, mY);
                break;
            case 5:
                Draw_005(mX, mY);
                break;
            case 6:
                Draw_006(mX, mY);
                break;
            case 7:
                Draw_007(mX, mY);
                break;
            case 8:
                Draw_008(mX, mY);
                break;
            case 9:
                Draw_009(mX, mY);
                break;
            case 10:
                Draw_010(mX, mY);
                break;
            case 11:
                Draw_011(mX, mY);
                break;
            case 12:
                Draw_012(mX, mY);
                break;
            case 13:
                Draw_013(mX, mY);
                break;
            case 14:
                Draw_014(mX, mY);
                break;
            case 15:
                Draw_015(mX, mY);
                break;
            case 16:
                Draw_016(mX, mY);
                break;
            case 17:
                Draw_017(mX, mY);
                break;
            case 18:
                Draw_018(mX, mY);
                break;
            case 19:
                Draw_019(mX, mY);
                break;
            case 20:
                Draw_020(mX, mY);
                break;
            case 21:
                Draw_021(mX, mY);
                break;
            case 22:
                Draw_022(mX, mY);
                break;
            case 23:
                Draw_023(mX, mY);
                break;
            case 24:
                Draw_024(mX, mY);
                break;
            case 25:
                Draw_025(mX, mY);
                break;
            case 26:
                Draw_026(mX, mY);
                break;
            case 27:
                Draw_027(mX, mY);
                break;
            case 28:
                Draw_028(mX, mY);
                break;
            case 29:
                Draw_029(mX, mY);
                break;
            case 30:
                Draw_030(mX, mY);
                break;
            case 33:
                Draw_033(mX, mY);
                break;
            case 34:
                Draw_034(mX, mY);
                break;
            case 35:
                Draw_035(mX, mY);
                break;
            case 36:
                Draw_036(mX, mY);
                break;
            case 37:
                Draw_037(mX, mY);
                break;
            case 38:
                Draw_038(mX, mY);
                break;
            case 39:
                Draw_039(mX, mY);
                break;
            case 40:
                Draw_040(mX, mY);
                break;
            case 41:
                Draw_041(mX, mY);
                break;
            case 42:
                Draw_042(mX, mY);
                break;
            case 43:
                Draw_043(mX, mY);
                break;
            case 44:
                Draw_044(mX, mY);
                break;
            case 45:
                Draw_045(mX, mY);
                break;
            case 46:
                Draw_046(mX, mY);
                break;
            case 47:
                Draw_047(mX, mY);
                break;
            case 48:
                Draw_048(mX, mY);
                break;
            case 49:
                Draw_049(mX, mY);
                break;
            case 50:
                Draw_050(mX, mY);
                break;
            case 51:
                Draw_051(mX, mY);
                break;
            case 52:
                Draw_052(mX, mY);
                break;
            case 53:
                Draw_053(mX, mY);
                break;
            case 54:
                Draw_054(mX, mY);
                break;
            case 55:
                Draw_055(mX, mY);
                break;
            case 56:
                Draw_056(mX, mY);
                break;
            case 58:
                Draw_058(mX, mY);
                break;
            case 61:
                Draw_061(mX, mY);
                break;
            case 62:
                Draw_062(mX, mY);
                break;
            case 63:
                Draw_063(mX, mY);
                break;
            case 64:
                Draw_064(mX, mY);
                break;
            case 66:
                Draw_066(mX, mY);
                break;
            case 67:
                Draw_067(mX, mY);
                break;
            case 68:
                Draw_068(mX, mY);
                break;
            case 69:
                Draw_069(mX, mY);
                break;
            case 70:
                Draw_070(mX, mY);
                break;
            case 72:
                Draw_072(mX, mY);
                break;
            case 73:
                Draw_073(mX, mY);
                break;
            case 74:
                Draw_074(mX, mY);
                break;
            default:
                return;
        }
    }
}

BOOL NPCUI::DrawForRollover( int mX, int mY )
{
    BOOL result;

    if ( !mActive )
        return 0;
    switch ( nWorkIdx )
    {
        case 0:
            DrawForRollover_000(mX, mY);
            result = 1;
            break;
        case 1:
            DrawForRollover_001(mX, mY);
            result = 1;
            break;
        case 2:
            DrawForRollover_002(mX, mY);
            result = 1;
            break;
        case 3:
            DrawForRollover_003(mX, mY);
            result = 1;
            break;
        case 4:
            DrawForRollover_004(mX, mY);
            result = 1;
            break;
        case 5:
            DrawForRollover_005(mX, mY);
            result = 1;
            break;
        case 6:
            DrawForRollover_006(mX, mY);
            result = 1;
            break;
        case 7:
            DrawForRollover_007(mX, mY);
            result = 1;
            break;
        case 8:
            DrawForRollover_008(mX, mY);
            result = 1;
            break;
        case 9:
            DrawForRollover_009(mX, mY);
            result = 1;
            break;
        case 10:
            DrawForRollover_010(mX, mY);
            result = 1;
            break;
        case 11:
            DrawForRollover_011(mX, mY);
            result = 1;
            break;
        case 12:
            DrawForRollover_012(mX, mY);
            result = 1;
            break;
        case 13:
            DrawForRollover_013(mX, mY);
            result = 1;
            break;
        case 14:
            DrawForRollover_014(mX, mY);
            result = 1;
            break;
        case 15:
            DrawForRollover_015(mX, mY);
            result = 1;
            break;
        case 16:
            DrawForRollover_016(mX, mY);
            result = 1;
            break;
        case 17:
            DrawForRollover_017(mX, mY);
            result = 1;
            break;
        case 18:
            DrawForRollover_018(mX, mY);
            result = 1;
            break;
        case 19:
            DrawForRollover_019(mX, mY);
            result = 1;
            break;
        case 20:
            DrawForRollover_020(mX, mY);
            result = 1;
            break;
        case 21:
            DrawForRollover_021(mX, mY);
            result = 1;
            break;
        case 22:
            DrawForRollover_022(mX, mY);
            result = 1;
            break;
        case 23:
            DrawForRollover_023(mX, mY);
            result = 1;
            break;
        case 24:
            DrawForRollover_024(mX, mY);
            result = 1;
            break;
        case 25:
            DrawForRollover_025(mX, mY);
            result = 1;
            break;
        case 26:
            DrawForRollover_026(mX, mY);
            result = 1;
            break;
        case 27:
            DrawForRollover_027(mX, mY);
            result = 1;
            break;
        case 28:
            DrawForRollover_028(mX, mY);
            result = 1;
            break;
        case 29:
            DrawForRollover_029(mX, mY);
            result = 1;
            break;
        case 30:
            DrawForRollover_030(mX, mY);
            result = 1;
            break;
        case 33:
            DrawForRollover_033(mX, mY);
            result = 1;
            break;
        case 34:
            DrawForRollover_034(mX, mY);
            result = 1;
            break;
        case 35:
            DrawForRollover_035(mX, mY);
            result = 1;
            break;
        case 36:
            DrawForRollover_036(mX, mY);
            result = 1;
            break;
        case 37:
            DrawForRollover_037(mX, mY);
            result = 1;
            break;
        case 38:
            DrawForRollover_038(mX, mY);
            result = 1;
            break;
        case 39:
            DrawForRollover_039(mX, mY);
            result = 1;
            break;
        case 40:
            DrawForRollover_040(mX, mY);
            result = 1;
            break;
        case 41:
            DrawForRollover_041(mX, mY);
            result = 1;
            break;
        case 42:
            DrawForRollover_042(mX, mY);
            result = 1;
            break;
        case 43:
            DrawForRollover_043(mX, mY);
            result = 1;
            break;
        case 44:
            DrawForRollover_044(mX, mY);
            result = 1;
            break;
        case 45:
            DrawForRollover_045(mX, mY);
            result = 1;
            break;
        case 46:
            DrawForRollover_046(mX, mY);
            result = 1;
            break;
        case 47:
            DrawForRollover_047(mX, mY);
            result = 1;
            break;
        case 48:
            DrawForRollover_048(mX, mY);
            result = 1;
            break;
        case 49:
            DrawForRollover_049(mX, mY);
            result = 1;
            break;
        case 50:
            DrawForRollover_050(mX, mY);
            result = 1;
            break;
        case 51:
            DrawForRollover_051(mX, mY);
            result = 1;
            break;
        case 52:
            DrawForRollover_052(mX, mY);
            result = 1;
            break;
        case 53:
            DrawForRollover_053(mX, mY);
            result = 1;
            break;
        case 54:
            DrawForRollover_054(mX, mY);
            result = 1;
            break;
        case 55:
            DrawForRollover_055(mX, mY);
            result = 1;
            break;
        case 56:
            DrawForRollover_056(mX, mY);
            result = 1;
            break;
        case 58:
            DrawForRollover_058(mX, mY);
            result = 1;
            break;
        case 61:
            DrawForRollover_061(mX, mY);
            result = 1;
            break;
        case 62:
            DrawForRollover_062(mX, mY);
            result = 1;
            break;
        case 63:
            DrawForRollover_063(mX, mY);
            result = 1;
            break;
        case 64:
            DrawForRollover_064(mX, mY);
            result = 1;
            break;
        case 66:
            DrawForRollover_066(mX, mY);
            result = 1;
            break;
        case 67:
            DrawForRollover_067(mX, mY);
            result = 1;
            break;
        case 68:
            DrawForRollover_068(mX, mY);
            result = 1;
            break;
        case 69:
            DrawForRollover_069(mX, mY);
            result = 1;
            break;
        case 70:
            DrawForRollover_070(mX, mY);
            result = 1;
            break;
        case 72:
            DrawForRollover_072(mX, mY);
            result = 1;
            break;
        case 73:
            DrawForRollover_073(mX, mY);
            result = 1;
            break;
        case 74:
            DrawForRollover_074(mX, mY);
            result = 1;
            break;
        default:
            result = 1;
            break;
    }
    return result;
}

int NPCUI::Init_000( int tMenuIndex )
{
    int result;

    switch ( tMenuIndex )
    {
        case 1:
            result = 408;
            break;
        case 2:
            result = 411;
            break;
        case 3:
            result = 423;
            break;
        case 4:
            result = 468;
            break;
        case 5:
            result = 456;
            break;
        case 6:
            result = 450;
            break;
        case 7:
            result = 447;
            break;
        case 8:
            result = 414;
            break;
        case 9:
            result = 2394;
            break;
        case 10:
            result = 462;
            break;
        case 11:
            result = 417;
            break;
        case 12:
            result = 459;
            break;
        case 13:
            result = 728;
            break;
        case 14:
            result = 3327;
            break;
        case 15:
            result = 746;
            break;
        case 16:
            result = 831;
            break;
        case 17:
            result = 960;
            break;
        case 18:
            result = 976;
            break;
        case 19:
            result = 3330;
            break;
        case 20:
            result = 417;
            break;
        case 21:
            result = 1172;
            break;
        case 22:
            result = 3307;
            break;
        case 23:
            result = 3310;
            break;
        case 24:
            result = 3502;
            break;
        case 25:
            result = 1360;
            break;
        case 26:
            result = 1480;
            break;
        case 27:
            result = 1565;
            break;
        case 28:
            result = 1590;
            break;
        case 29:
            result = 1631;
            break;
        case 30:
            result = 1662;
            break;
        case 33:
            result = 2426;
            break;
        case 34:
            result = 456;
            break;
        case 35:
            result = 2650;
            break;
        case 36:
            result = 1815;
            break;
        case 37:
            result = 2813;
            break;
        case 38:
            result = 2976;
            break;
        case 39:
            result = 3079;
            break;
        case 40:
            result = 3133;
            break;
        case 41:
            result = 3144;
            break;
        case 42:
            result = 3139;
            break;
        case 43:
            result = 3158;
            break;
        case 44:
            result = 3161;
            break;
        case 45:
            result = 3172;
            break;
        case 46:
            result = 3176;
            break;
        case 47:
            result = 3195;
            break;
        case 48:
            result = 3199;
            break;
        case 49:
            result = 3202;
            break;
        case 50:
            result = 3205;
            break;
        case 51:
            result = 3244;
            break;
        case 52:
            result = 3266;
            break;
        case 53:
            result = 3291;
            break;
        case 54:
            result = 3449;
            break;
        case 55:
            result = 3706;
            break;
        case 56:
            result = 3513;
            break;
        case 58:
            result = 3779;
            break;
        case 59:
            result = 3782;
            break;
        case 61:
            result = 417;
            break;
        case 62:
            result = 2999;
            break;
        case 63:
            result = 3902;
            break;
        case 64:
            result = 3970;
            break;
        case 66:
            result = 3999;
            break;
        case 67:
            result = 4002;
            break;
        case 68:
            result = 4018;
            break;
        case 69:
            result = 4022;
            break;
        case 70:
            result = 4026;
            break;
        case 71:
            result = 4122;
            break;
        case 72:
            result = 4126;
            break;
        case 73:
            result = 4148;
            break;
        default:
            result = 0;
            break;
    }
    return result;
}

void NPCUI::LButtonDown_000( int mX, int mY )
{
    int i;

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[406]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[406]);
    for ( i = 0; i < 10; i++ )
    {
        if ( mMenuBtn[i] >= 1 && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[408], uX + 12, uY + 22 * i + 7, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[i] = 1;
            return;
        }
    }
}

void NPCUI::LButtonUp_000(int mX, int mY)
{
    int i;

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[406]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[406]);
    for ( i = 0; i < 10; ++i )
    {
        if ( bIsClick[i] )
        {
            bIsClick[i] = 0;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[408], uX + 12, uY + 22 * i + 7, mX, mY) )
            {
                printf("btn:%d\n", mMenuBtn[i]);
                switch ( mMenuBtn[i] )
                {
                    case 1:
                        Init_001();
                        break;
                    case 2:
                        Init_002();
                        break;
                    case 3:
                        Init_003();
                        break;
                    case 4:
                        Init_004();
                        break;
                    case 5:
                        Init_005();
                        break;
                    case 6:
                        Init_006();
                        break;
                    case 7:
                        Init_007();
                        break;
                    case 8:
                        Init_008();
                        break;
                    case 9:
                        Init_009();
                        break;
                    case 10:
                        if (nInfo->nIndex == 7) //Trader Nungsi
                            uType = 4;
                        else
                            uType = 0;
                        Init_010();
                        break;
                    case 11:
                        Init_011();
                        break;
                    case 12:
                        Init_012();
                        break;
                    case 13:
                        Init_013();
                        break;
                    case 14:
                        Init_014();
                        break;
                    case 15:
                        Init_015();
                        break;
                    case 16:
                        Init_016();
                        break;
                    case 17:
                        Init_017();
                        break;
                    case 18:
                        Init_018();
                        break;
                    case 19:
                        Init_019();
                        break;
                    case 20:
                        Init_020();
                        break;
                    case 21:
                        Init_021(1, 0);
                        break;
                    case 22:
                        Init_022();
                        break;
                    case 23:
                        Init_023();
                        break;
                    case 24:
                        Init_024();
                        break;
                    case 25:
                        Init_025();
                        break;
                    case 26:
                        Init_026();
                        break;
                    case 27:
                        Init_027();
                        break;
                    case 28:
                        Init_028();
                        break;
                    case 29:
                        Init_029();
                        break;
                    case 30:
                        Init_030();
                        break;
                    case 33:
                        Init_033();
                        break;
                    case 34:
                        Init_034();
                        break;
                    case 35:
                        Init_035();
                        break;
                    case 36:
                        Init_036();
                        break;
                    case 37:
                        Init_037();
                        break;
                    case 38:
                        Init_038();
                        break;
                    case 39:
                        Init_039();
                        break;
                    case 40:
                        Init_040();
                        break;
                    case 41:
                        Init_041();
                        break;
                    case 42:
                        Init_042();
                        break;
                    case 43:
                        Init_043();
                        break;
                    case 44:
                        Init_044();
                        break;
                    case 45:
                        Init_045();
                        break;
                    case 46:
                        Init_046();
                        break;
                    case 47:
                        Init_047();
                        break;
                    case 48:
                        Init_048();
                        break;
                    case 49:
                        Init_049();
                        break;
                    case 50:
                        Init_050();
                        break;
                    case 51:
                        Init_051();
                        break;
                    case 52:
                        Init_052();
                        break;
                    case 53:
                        Init_053();
                        break;
                    case 54:
                        Init_054();
                        break;
                    case 55:
                        Init_055();
                        break;
                    case 56:
                        Init_056();
                        break;
                    case 58:
                        uType = 2;
                        Init_010();
                        break;
                    case 59:
                        Init_058();
                        break;
                    case 61:
                        Init_061();
                        break;
                    case 62:
                        Init_062();
                        break;
                    case 63:
                        Init_063();
                        break;
                    case 64:
                        Init_064();
                        break;
                    case 66:
                        uType = 0;
                        Init_066();
                        break;
                    case 67:
                        Init_067();
                        break;
                    case 68:
                        Init_068();
                        break;
                    case 69:
                        Init_069();
                        break;
                    case 70:
                        Init_070();
                        break;
                    case 71:
                        uType = 3;
                        Init_010();
                        break;
                    case 72:
                        Init_072();
                        break;
                    case 73:
                        Init_073();
                        break;
                    default:
                        return;
                }
                return;
            }
        }
    }
}

void NPCUI::Draw_000( int mX, int mY )
{
    char tString[1000];
    int i;
    int tMenuIndex;

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[406]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[406]);
    if ( nSpeechIndex != -1 )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[405], uX, uY - 160);
        sprintf(tString, "%s.....", nInfo->nName);
        mUTIL->DrawFont2D(tString, uX + 22, uY - 144, 3);
        if ( nSpeechIndex != 5 )
        {
            for ( i = 0; i < 5; ++i )
                mUTIL->DrawFont2D(nInfo->nSpeech[nSpeechIndex][i], uX + 22, uY + 20 * i - 121, 1);
        }
    }
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[406], uX, uY);
    for ( i = 0; i < 10; ++i )
    {
        if ( mMenuBtn[i] >= 1 )
        {
            tMenuIndex = Init_000(mMenuBtn[i]);
            if ( bIsClick[i] )
            {
                tMenuIndex += 2;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[408], uX + 12, uY + 22 * i + 7, mX, mY) )
            {
                tMenuIndex += 1;
            }
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[tMenuIndex], uX + 12, uY + 22 * i + 7);
        }
    }
}

void NPCUI::DrawForRollover_000( int mX, int mY )
{
}
