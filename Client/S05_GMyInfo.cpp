#include "H01_Platform.h"
#include "H02_GNetwork.h"
#include "H07_GUI.h"

int mMYINFO_PetExp;
int mMYINFO_MountExp;
int mMYINFO_HeroPoint;
int mMYINFO_Pvp_Point1;
int mMYINFO_Pvp_Point2;
char mMYINFO_Pvp_Name1[MAX_AVATAR_NAME_LENGTH];
char mMYINFO_Pvp_Name2[MAX_AVATAR_NAME_LENGTH];
#ifdef TOURNAMENT_REGISTER
int mMYINFO_TournamentFlag;
#endif

MYINFO::MYINFO( void )
{
    iTribeCallType = 0;
    bIsUseContinueSkill = 0;
}

BOOL MYINFO::Init()
{
    mMoveZoneState = 0;
    mClientTickNew = 0;
    mServerMon = 0;
    mServerDay = 0;
    mServerHour = 0;
    mServerMin = 0;
    ZeroMemory(mServerWDay, sizeof(mServerWDay));
    mLoginEvent = -1;
    mWarningDisplayState = 0;
    mPopUpRowIndex[0] = 0;
    mPopUpRowIndex[1] = 0;
    mPopUpRowIndex[2] = 0;
    mLoginRewardDay = -1;
    return TRUE;
}

void MYINFO::Free()
{
}

void MYINFO::ResetAction( float tCoord[3] )
{
    ZeroMemory(&mAction, sizeof(mAction));
    mAction.aType = 0;
    mAction.aSort = 1;
    mAction.aFrame = 0.0f;
    mAction.aLocation[0] = tCoord[0];
    mAction.aLocation[1] = tCoord[1];
    mAction.aLocation[2] = tCoord[2];
    mAction.aFront = float(rand() % 360);
    mAction.aTargetFront = mAction.aFront;
}

void MYINFO::Teleport( int tMoveZoneSort, int tMoveZoneValue, int tNextZoneNumber, float tCoord[3] )
{
    mMoveZoneState = 1;
    mMoveZoneSort = tMoveZoneSort;
    mMoveZoneValue = tMoveZoneValue;
    mNextZoneNumber = tNextZoneNumber;
    ResetAction(tCoord);
    extern int GetEnterZone();
    int tEnterZone = GetEnterZone();
    if(tEnterZone)
        mTRANSFER->T_DEMAND_ZONE_SERVER_INFO_2(tMoveZoneSort, tNextZoneNumber, tEnterZone);
}

void MYINFO::AdjustScreenCoord(int tUINum, int sX, int sY, int* tX, int* tY)
{
    int sImgX = GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[tUINum]) / 2;
    int sImgY = GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[tUINum]) / 2;

    *tX = int( static_cast<float>( mScreenXSize * (sX + sImgX) ) / mScreenXPosSize ) - sImgX;
    *tY = int( static_cast<float>( mScreenYSize * (sY + sImgY) ) / mScreenYPosSize ) - sImgY;
}

void MYINFO::InitForEnterZone()
{
    int tZoneNumber[4] = {0};
    int i;

    mMoveZoneState = 0;
    mCheckQuestCall = 0;
    if (!mPreviousZoneNumber)
        mQuestCallPostTime = mApp->hPresentElapsedSeconds - 590.0f;
    mCheckSendActionPacket = 0;
    mCheckSendItemPacket = 0;
    mTeacherStudentState = 0;
    if (strcmp(mUseAvatar.aTeacher, aEmptyChar) || strcmp(mUseAvatar.aStudent, aEmptyChar))
        mTRANSFER->T_TEACHER_STATE_SEND();
    mBGMPlayPostTime = mApp->hPresentElapsedSeconds;

    if (mGAMEOPTION->mSoundOption[2] == 1)
        mGDATA->mZONE.mBGM.Play( 0, 100, 0);

    mSelectObjSort = 0;
    mTotalTargetNum = 0;
    if (mPreviousZoneNumber)
    {
        mCheckHelpConditionEffect = 0;
    }
    else
    {
        mHotKeyPage = 0;
        mHotKeyIndex = -1;
        mHelpConditionEffectIndex = mHELP->ReturnHelpConditionEffectForEnterZone(mUseAvatar.aPreviousTribe, mUseAvatar.aLevel1, mUseAvatar.aExp1);
        if (mHelpConditionEffectIndex <= 0)
        {
            mCheckHelpConditionEffect = 0;
        }
        else
        {
            mCheckHelpConditionEffect = 1;
            GSOUND::Play(&mGDATA->mSOUND_05[207], 0, 100, 1);
        }
    }
    mCheckLevelBattle49TypeOpenEffect = 0;
    mLevelBattle49TypeRemainTime = 0;
    mCheckLevelBattle49TypeInfo = 0;
    mLevelBattle49TypeInfo[0] = 0;
    mLevelBattle49TypeInfo[1] = 0;
    mLevelBattle49TypeInfo[2] = 0;
    mLevelBattle49TypeInfo[3] = 0;
    mCheckLevelBattle51TypeOpenEffect = 0;
    mCheckLevelBattle53TypeOpenEffect = 0;
    mCheckLevelBattleOpenGateEffect = 0;
    mLevelBattleOpenGateEffectFrame = 0.0f;
    mCheckLevelBattle53TypeEffect1 = 0;
    mLevelBattle53TypeEffectFrame1 = 0.0f;
    mCheckLevelBattle53TypeEffect2 = 0;
    mLevelBattle53TypeEffectFrame2 = 0.0f;
    mCheckZone038Effect1 = 0;
    mZone038EffectFrame1 = 0.0f;
    mCheckZone038Effect2 = 0;
    mZone038EffectFrame2 = 0.0f;
    mCheckZone037Effect1 = 0;
    mZone037EffectFrame1 = 0.0f;
    mCheckZone037Effect2 = 0;
    mZone037EffectFrame2 = 0.0f;
    for (i = 0; i < ARRAYSIZE(mCheckZone175TypeGateEffect1); ++i)
    {
        mCheckZone175TypeGateEffect1[i] = 0;
        mCheckZone175TypeGateEffect2[i] = 0;
        mZone175TypeGateFrame[i] = 0.0f;
    }
    mCheckZone194BattleOpenGateEffect = 0;
    mZone194BattleOpenGateEffectFrame = 0.0f;
    mZone194BattleRemainTime = 0;
    mZone194BattleInfo[0] = 0;
    mZone194BattleInfo[1] = 0;
    mZone194BattleInfo[2] = 0;
    mZone194BattleInfo[3] = 0;
    mCheckZone196Effect1 = 0;
    mZone196EffectFrame1 = 0.0f;
    mCheckZone196Effect2 = 0;
    mZone196EffectFrame2 = 0.0f;
    mCheck267TypeOpenGateEffect = 0;
    m267TypeOpenGateEffectFrame = 0.0f;
    mCheckZone291Effect = 0;
    mZone291EffectFrame = 0.0f;
    m267TypeRemainTime = 0;
    mCheck267TypeInfo = 0;
    m267TypeInfo[0] = 0;
    m267TypeInfo[1] = 0;
    m267TypeInfo[2] = 0;
    m267TypeInfo[3] = 0;
    mZone335BattleRemainTime = 0;
    mZone335BattleInfo[0] = 0;
    mZone335BattleInfo[1] = 0;
    mZone335BattleInfo[2] = 0;
    mZone335BattleInfo[3] = 0;
    mEatDrugStateForAuto = 1;
    for (i = 0; i < ARRAYSIZE(mCheckZone297TypeGateEffect1); ++i)
    {
        mCheckZone297TypeGateEffect1[i] = 0;
        mCheckZone297TypeGateEffect2[i] = 0;
        mZone297TypeGateFrame1[i] = 0.0f;
        mZone297TypeGateFrame2[i] = 0.0f;
    }
    for (i = 0; i < ARRAYSIZE(mCheckZone200TypeGateEffect1); ++i)
    {
        mCheckZone200TypeGateEffect1[i] = 0;
        mCheckZone200TypeGateEffect2[i] = 0;
        mZone200TypeGateFrame1[i] = 0.0f;
        mZone200TypeGateFrame2[i] = 0.0f;
    }
    mCheck297TypeInfo = 0;
    mCheck200TypeInfo = 0;
    for (i = 0; i < ARRAYSIZE(mZone297TypeMonsterInfo); ++i)
    {
        mZone297TypeMonsterInfo[i] = 0;
    }
    for (i = 0; i < ARRAYSIZE(mCheckZone88TypeGateEffect); ++i)
    {
        mCheckZone88TypeGateEffect[i] = 0;
        mZone88TypeGateFrame[i] = 0.0f;
        mZone88OpenGateState[i] = 0;
    }
    for (i = 0; i < ARRAYSIZE(mZone88TypeCenterEffect); ++i)
    {
        mZone88TypeCenterEffect[i] = 0;
        mZone88TypeCenterFrame[i] = 0.0f;
    }
    for (i = 0; i < ARRAYSIZE(mCheckFourGuildTypeGateEffect); ++i)
    {
        mCheckFourGuildTypeGateEffect[i] = 0;
        mZoneFourGuildTypeGateFrame[i] = 0.0f;
    }
    tZoneNumber[0] = 138;
    tZoneNumber[1] = 139;
    tZoneNumber[2] = 165;
    tZoneNumber[3] = 166;
    if (mPresentZoneNumber == tZoneNumber[mUseAvatar.aTribe])
    {
        switch (mPLAY->mWorldInfo.mFourGuildState[mUseAvatar.aTribe])
        {
        case 4:
        case 5:
        case 6:
            mCheckFourGuildTypeGateEffect[0] = 1;
            break;
        case 7:
        case 8:
        case 9:
            mCheckFourGuildTypeGateEffect[0] = 1;
            mCheckFourGuildTypeGateEffect[1] = 1;
            break;
        case 10:
        case 11:
        case 12:
            mCheckFourGuildTypeGateEffect[0] = 1;
            mCheckFourGuildTypeGateEffect[1] = 1;
            mCheckFourGuildTypeGateEffect[2] = 1;
            break;
        case 13:
        case 14:
            mCheckFourGuildTypeGateEffect[0] = 1;
            mCheckFourGuildTypeGateEffect[1] = 1;
            mCheckFourGuildTypeGateEffect[2] = 1;
            mCheckFourGuildTypeGateEffect[3] = 1;
            break;
        }
    }
    for (i = 0; i < ARRAYSIZE(mCheckZone5TypeGateEffect1); ++i)
    {
        mCheckZone5TypeGateEffect1[i] = 0;
        mCheckZone5TypeGateEffect2[i] = 0;
        mZone5TypeGateFrame[i] = 0.0f;
    }
    for (i = 0; i < ARRAYSIZE(mCheckZone54TypeGateEffect); ++i)
    {
        mCheckZone54TypeGateEffect[i] = 0;
        mZone54TypeGateFrame[i] = 0.0f;
    }
    mCheckLevelBattle319TypeOpenEffect = 0;
    mLevelBattle319TypeRemainTime = 0;
    mCheckLevelBattle319TypeInfo = 0;
    for (i = 0; i < ARRAYSIZE(mLevelBattle319TypeInfo); ++i)
        mLevelBattle319TypeInfo[i] = 0;
    mCheck319TypeTop20RankState = 0;
    mShowTop4Rank = 0;
    mClientTickNew = 0;
    mServerMon = 0;
    mServerDay = 0;
    mServerHour = 0;
    mServerMin = 0;
    ZeroMemory(mServerWDay, sizeof(mServerWDay));
    mStatBalance = 0;
    mCalenderActive = FALSE;
    mTribeAddCP = -1;
}

int MYINFO::ReturnQuestPresentState()
{
    int result = 0;
    int v2; // [esp+0h] [ebp-18h]
    int i; // [esp+Ch] [ebp-Ch]
    int k; // [esp+Ch] [ebp-Ch]
    int m; // [esp+Ch] [ebp-Ch]
    int ii; // [esp+Ch] [ebp-Ch]
    int kk; // [esp+Ch] [ebp-Ch]
    QUEST_INFO* v9; // [esp+10h] [ebp-8h]
    QUEST_INFO* v10; // [esp+10h] [ebp-8h]
    int j; // [esp+14h] [ebp-4h]
    int l; // [esp+14h] [ebp-4h]
    int n; // [esp+14h] [ebp-4h]
    int jj; // [esp+14h] [ebp-4h]
    int ll; // [esp+14h] [ebp-4h]

    if (mUseAvatar.aQuestInfo[1] || mUseAvatar.aQuestInfo[2] || mUseAvatar.aQuestInfo[3] || mUseAvatar.aQuestInfo[4])
    {
        if (mUseAvatar.aQuestInfo[1] == 1)
        {
            v10 = mQUEST->Search(mUseAvatar.aTribe, mUseAvatar.aQuestInfo[0]);
            if (v10)
            {
                switch (mUseAvatar.aQuestInfo[2])
                {
                case 1:
                    if (mUseAvatar.aQuestInfo[3] != v10->qSolution[0])
                        return 0;
                    if (mUseAvatar.aQuestInfo[4] >= v10->qSolution[1])
                        return 3;
                    return 2;
                case 2:
                    if (mUseAvatar.aQuestInfo[3] != v10->qSolution[0])
                        return 0;
                    for (i = 0; i < MAX_INVENTORY_PAGE_NUM; ++i)
                    {
                        for (j = 0; j < MAX_INVENTORY_SLOT_NUM && mUseAvatar.aInventory[i][j][0] != v10->qSolution[0]; ++j)
                            ;
                        if (j < MAX_INVENTORY_SLOT_NUM)
                            break;
                    }
                    if (i == MAX_INVENTORY_PAGE_NUM)
                        result = 2;
                    else
                        result = 3;
                    return result;
                case 3:
                    if (mUseAvatar.aQuestInfo[3] != v10->qSolution[0])
                        return 0;
                    for (k = 0; k < MAX_INVENTORY_PAGE_NUM; ++k)
                    {
                        for (l = 0; l < MAX_INVENTORY_SLOT_NUM && mUseAvatar.aInventory[k][l][0] != v10->qSolution[0]; ++l)
                            ;
                        if (l < MAX_INVENTORY_SLOT_NUM)
                            break;
                    }
                    if (k == MAX_INVENTORY_PAGE_NUM)
                        result = 2;
                    else
                        result = 3;
                    return result;
                case 4:
                    if (mUseAvatar.aQuestInfo[3] != v10->qSolution[0])
                        return 0;
                    for (m = 0; m < MAX_INVENTORY_PAGE_NUM; ++m)
                    {
                        for (n = 0; n < MAX_INVENTORY_SLOT_NUM && mUseAvatar.aInventory[m][n][0] != v10->qSolution[0]; ++n)
                            ;
                        if (n < MAX_INVENTORY_SLOT_NUM)
                            break;
                    }
                    if (m == MAX_INVENTORY_PAGE_NUM)
                        result = 2;
                    else
                        result = 3;
                    return result;
                case 5:
                    if (mUseAvatar.aQuestInfo[3] != v10->qSolution[0])
                        return 0;
                    if (mUseAvatar.aQuestInfo[4] >= 1)
                        return 3;
                    return 2;
                case 6:
                    v2 = mUseAvatar.aQuestInfo[3];
                    if (v2 == 1)
                    {
                        if (mUseAvatar.aQuestInfo[4] == v10->qSolution[0])
                        {
                            for (ii = 0; ii < MAX_INVENTORY_PAGE_NUM; ++ii)
                            {
                                for (jj = 0; jj < MAX_INVENTORY_SLOT_NUM && mUseAvatar.aInventory[ii][jj][0] != v10->qSolution[0]; ++jj)
                                    ;
                                if (jj < MAX_INVENTORY_SLOT_NUM)
                                    break;
                            }
                            if (ii == MAX_INVENTORY_PAGE_NUM)
                                result = 2;
                            else
                                result = 3;
                        }
                    }
                    else
                    {
                        if (v2 != 2)
                            return 0;
                        if (mUseAvatar.aQuestInfo[4] == v10->qSolution[1])
                        {
                            for (kk = 0; kk < MAX_INVENTORY_PAGE_NUM; ++kk)
                            {
                                for (ll = 0; ll < MAX_INVENTORY_SLOT_NUM && mUseAvatar.aInventory[kk][ll][0] != v10->qSolution[1]; ++ll)
                                    ;
                                if (ll < MAX_INVENTORY_SLOT_NUM)
                                    break;
                            }
                            if (kk == MAX_INVENTORY_PAGE_NUM)
                                result = 4;
                            else
                                result = 5;
                        }
                    }
                    break;
                case 7:
                    if (mUseAvatar.aQuestInfo[3] == v10->qSolution[0])
                        result = 2;
                    return result;
                case 8:
                    if (mUseAvatar.aQuestInfo[3] != v10->qSolution[0])
                        return 0;
                    if (mUseAvatar.aQuestInfo[4] >= 1)
                        return 3;
                    return 2;
                }
            }
        }
    }
    else
    {
        v9 = mQUEST->Search(mUseAvatar.aTribe, mUseAvatar.aQuestInfo[0] + 1);
        if (v9)
            result = mUseAvatar.aLevel1 >= v9->qLevel;
    }
    return result;
}

BOOL MYINFO::ReturnQuestEndConditionState()
{
    BOOL result;

    switch (mUseAvatar.aQuestInfo[2])
    {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 8:
        result = ReturnQuestPresentState() == 3;
        break;
    case 6:
        result = ReturnQuestPresentState() == 5;
        break;
    case 7:
        result = ReturnQuestPresentState() == 2;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

int MYINFO::ReturnQuestNextNPCNumber()
{
    int result = 0;
    int v2; // [esp+0h] [ebp-18h]
    int i; // [esp+Ch] [ebp-Ch]
    int k; // [esp+Ch] [ebp-Ch]
    int m; // [esp+Ch] [ebp-Ch]
    int ii; // [esp+Ch] [ebp-Ch]
    int kk; // [esp+Ch] [ebp-Ch]
    QUEST_INFO* v9; // [esp+10h] [ebp-8h]
    QUEST_INFO* v10; // [esp+10h] [ebp-8h]
    int j; // [esp+14h] [ebp-4h]
    int l; // [esp+14h] [ebp-4h]
    int n; // [esp+14h] [ebp-4h]
    int jj; // [esp+14h] [ebp-4h]
    int ll; // [esp+14h] [ebp-4h]

    if (mUseAvatar.aQuestInfo[1] || mUseAvatar.aQuestInfo[2] || mUseAvatar.aQuestInfo[3] || mUseAvatar.aQuestInfo[4])
    {
        if (mUseAvatar.aQuestInfo[1] == 1)
        {
            v10 = mQUEST->Search(mUseAvatar.aTribe, mUseAvatar.aQuestInfo[0]);
            if (v10)
            {
                switch (mUseAvatar.aQuestInfo[2])
                {
                case 1:
                    if (mUseAvatar.aQuestInfo[3] != v10->qSolution[0])
                        return 0;
                    if (mUseAvatar.aQuestInfo[4] >= v10->qSolution[1])
                        return v10->qEndNPCNumber;
                    return v10->qStartNPCNumber;
                case 2:
                    if (mUseAvatar.aQuestInfo[3] != v10->qSolution[0])
                        return 0;
                    for (i = 0; i < MAX_INVENTORY_PAGE_NUM; ++i)
                    {
                        for (j = 0; j < MAX_INVENTORY_SLOT_NUM && mUseAvatar.aInventory[i][j][0] != v10->qSolution[0]; ++j)
                            ;
                        if (j < MAX_INVENTORY_SLOT_NUM)
                            break;
                    }
                    if (i == MAX_INVENTORY_PAGE_NUM)
                        result = v10->qStartNPCNumber;
                    else
                        result = v10->qEndNPCNumber;
                    return result;
                case 3:
                    if (mUseAvatar.aQuestInfo[3] != v10->qSolution[0])
                        return 0;
                    for (k = 0; k < MAX_INVENTORY_PAGE_NUM; ++k)
                    {
                        for (l = 0; l < MAX_INVENTORY_SLOT_NUM && mUseAvatar.aInventory[k][l][0] != v10->qSolution[0]; ++l)
                            ;
                        if (l < MAX_INVENTORY_SLOT_NUM)
                            break;
                    }
                    if (k == MAX_INVENTORY_PAGE_NUM)
                        result = v10->qStartNPCNumber;
                    else
                        result = v10->qEndNPCNumber;
                    return result;
                case 4:
                    if (mUseAvatar.aQuestInfo[3] != v10->qSolution[0])
                        return 0;
                    for (m = 0; m < MAX_INVENTORY_PAGE_NUM; ++m)
                    {
                        for (n = 0; n < MAX_INVENTORY_SLOT_NUM && mUseAvatar.aInventory[m][n][0] != v10->qSolution[0]; ++n)
                            ;
                        if (n < MAX_INVENTORY_SLOT_NUM)
                            break;
                    }
                    if (m == MAX_INVENTORY_PAGE_NUM)
                        result = v10->qKeyNPCNumber[0];
                    else
                        result = v10->qEndNPCNumber;
                    return result;
                case 5:
                    if (mUseAvatar.aQuestInfo[3] != v10->qSolution[0])
                        return 0;
                    if (mUseAvatar.aQuestInfo[4] >= 1)
                        return v10->qEndNPCNumber;
                    return v10->qStartNPCNumber;
                case 6:
                    v2 = mUseAvatar.aQuestInfo[3];
                    if (v2 == 1)
                    {
                        if (mUseAvatar.aQuestInfo[4] == v10->qSolution[0])
                        {
                            for (ii = 0; ii < MAX_INVENTORY_PAGE_NUM; ++ii)
                            {
                                for (jj = 0; jj < MAX_INVENTORY_SLOT_NUM && mUseAvatar.aInventory[ii][jj][0] != v10->qSolution[0]; ++jj)
                                    ;
                                if (jj < MAX_INVENTORY_SLOT_NUM)
                                    break;
                            }
                            if (ii == MAX_INVENTORY_PAGE_NUM)
                                result = v10->qStartNPCNumber;
                            else
                                result = v10->qKeyNPCNumber[0];
                        }
                    }
                    else
                    {
                        if (v2 != 2)
                            return 0;
                        if (mUseAvatar.aQuestInfo[4] == v10->qSolution[1])
                        {
                            for (kk = 0; kk < MAX_INVENTORY_PAGE_NUM; ++kk)
                            {
                                for (ll = 0; ll < MAX_INVENTORY_SLOT_NUM && mUseAvatar.aInventory[kk][ll][0] != v10->qSolution[1]; ++ll)
                                    ;
                                if (ll < MAX_INVENTORY_SLOT_NUM)
                                    break;
                            }
                            if (kk == MAX_INVENTORY_PAGE_NUM)
                                result = v10->qStartNPCNumber;
                            else
                                result = v10->qEndNPCNumber;
                        }
                    }
                    break;
                case 7:
                    if (mUseAvatar.aQuestInfo[3] == v10->qSolution[0])
                        result = v10->qEndNPCNumber;
                    return result;
                case 8:
                    if (mUseAvatar.aQuestInfo[3] != v10->qSolution[0])
                        return 0;
                    if (mUseAvatar.aQuestInfo[4] >= 1)
                        return v10->qEndNPCNumber;
                    return v10->qStartNPCNumber;
                }
            }
        }
    }
    else
    {
        v9 = mQUEST->Search(mUseAvatar.aTribe, mUseAvatar.aQuestInfo[0] + 1);
        if (v9)
        {
            if (mUseAvatar.aLevel1 >= v9->qLevel)
                result = v9->qStartNPCNumber;
        }
    }
    return result;
}

int MYINFO::ReturnItemNumberForQuestReward()
{
    int i;
    QUEST_INFO* v3;

    v3 = mQUEST->Search(mUseAvatar.aTribe, mUseAvatar.aQuestInfo[0]);
    if (!v3)
        return 0;
    for (i = 0; i < 3; ++i)
    {
        if (v3->qReward[i][0] == 6)
            return v3->qReward[i][1];
    }
    return 0;
}

int MYINFO::ReturnItemQuantityForQuestReward()
{
    ITEM_INFO* v2;
    int i;
    QUEST_INFO* v4;

    v4 = mQUEST->Search(mUseAvatar.aTribe, mUseAvatar.aQuestInfo[0]);
    if (!v4)
        return 0;
    for (i = 0; i < 3; ++i)
    {
        if (v4->qReward[i][0] == 6)
            break;
    }
    if( i >= 3 )
        return 0;
    v2 = mITEM->Search(v4->qReward[i][1]);
    return v2 ? v2->iSort == 2 : 0;
}

int MYINFO::ChangeQuestItem(int tItemNumber1, int tItemNumber2)
{
    int i, j;

    for (i = 0; i < MAX_INVENTORY_PAGE_NUM; ++i)
    {
        for (j = 0; j < MAX_INVENTORY_SLOT_NUM; ++j)
        {
            if (mUseAvatar.aInventory[i][j][0] == tItemNumber1)
            {
                mUseAvatar.aInventory[i][j][0] = tItemNumber2;
                mUseAvatar.aInventory[i][j][3] = 0;
                mUseAvatar.aInventory[i][j][4] = 0;
                mUseAvatar.aInventory[i][j][5] = 0;
                return i;
            }
        }
    }
    return -1;
}

int MYINFO::DeleteQuestItem(int tItemNumber)
{
    int i, j;

    for (i = 0; i < MAX_INVENTORY_PAGE_NUM; ++i)
    {
        for (j = 0; j < MAX_INVENTORY_SLOT_NUM; ++j)
        {
            if (mUseAvatar.aInventory[i][j][0] == tItemNumber)
            {
                mUseAvatar.aInventory[i][j][0] = 0;
                mUseAvatar.aInventory[i][j][1] = 0;
                mUseAvatar.aInventory[i][j][2] = 0;
                mUseAvatar.aInventory[i][j][3] = 0;
                mUseAvatar.aInventory[i][j][4] = 0;
                mUseAvatar.aInventory[i][j][5] = 0;
                return i;
            }
        }
    }
    return -1;
}

void MYINFO::ProcessForQuestCall()
{
    QUEST_INFO* v1;
    QUEST_INFO* v4;

    if (!mUTIL->CheckInfiniteBattleZone())
    {
        if (mCheckQuestCall)
        {
            if (mNPCUI->mActive && mNPCUI->nInfo && mNPCUI->nInfo->nIndex == mQuestCallNPCNumber)
            {
                mCheckQuestCall = 0;
            }
            else if (mApp->hPresentElapsedSeconds - mQuestCallPostTime >= 30.0f)
            {
                mQuestCallPostTime = mApp->hPresentElapsedSeconds;
                mCheckQuestCall = 0;
            }
        }
        else if (mApp->hPresentElapsedSeconds - mQuestCallPostTime >= 600.0f)
        {
            mQuestCallPostTime = mApp->hPresentElapsedSeconds;
            mQuestCallPresentState = ReturnQuestPresentState();
            if (mQuestCallPresentState)
            {
                if (mQuestCallPresentState == 1)
                {
                    v4 = mQUEST->Search(mUseAvatar.aTribe, mUseAvatar.aQuestInfo[0] + 1);
                    if (v4 && (!mNPCUI->mActive || !mNPCUI->nInfo || mNPCUI->nInfo->nIndex != v4->qStartNPCNumber))
                    {
                        GSOUND::Play(&mGDATA->mSOUND_05[104], 0, 100, 1);
                        mCheckQuestCall = 1;
                        mQuestCallNPCNumber = v4->qStartNPCNumber;
                        mQuestCallSpeechIndex = 0;
                    }
                }
                else
                {
                    v1 = mQUEST->Search(mUseAvatar.aTribe, mUseAvatar.aQuestInfo[0]);
                    if (v1 && (!mNPCUI->mActive || !mNPCUI->nInfo || mNPCUI->nInfo->nIndex != v1->qStartNPCNumber))
                    {
                        mCheckQuestCall = 1;
                        mQuestCallNPCNumber = v1->qStartNPCNumber;
                        mQuestCallSpeechIndex = rand() % 3 + 1;
                    }
                }
            }
        }
    }
}

void MYINFO::DrawForQuestCall()
{
    int v1;
    char tString[1000];
    QUEST_INFO* v8;
    int sX, sY;
    NPC_INFO* v10;

    if (mCheckQuestCall)
    {
        sX = 0;
        sY = mBASICUI->mSystemChatCheck == 1 ? mScreenYSize - 352 : mScreenYSize - 196;
        v10 = mNPC->Search(mQuestCallNPCNumber);
        if (v10)
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[v10->nDataSortNumber2D - 1], sX + 2, sY);
            v8 = mQUEST->Search(mUseAvatar.aTribe, mUseAvatar.aQuestInfo[0] + ( mQuestCallPresentState == 1 ? 1 : 0 ));
            if (v8)
            {
                strcpy(tString, v10->nName);
                v1 = mUTIL->ReturnNPCNameColor(mQuestCallNPCNumber);
                mUTIL->DrawFont2D(tString, sX + 67, sY + 3, v1);
                sprintf(tString, "%s (%d,%d)", 
                    mZONENAME->Return( mZONENPCINFO->ReturnZoneNumber(mQuestCallNPCNumber) ), 
                    mZONENPCINFO->ReturnZoneCoord(mQuestCallNPCNumber), 
                    mZONENPCINFO->ReturnZoneCoord2(mQuestCallNPCNumber)
                );
                mUTIL->DrawFont2D(tString, sX + 67, sY + 19, 7);
                sprintf(tString, "%s!", mUseAvatar.aName);
                mUTIL->DrawFont2D(tString, sX + 67, sY + 35, 1);
                strcpy(tString, v8->qCallSpeech[mQuestCallSpeechIndex]);
                mUTIL->DrawFont2D(tString, sX + 67, sY + 51, v8->qCallSpeechColor[mQuestCallSpeechIndex]);
            }
        }
    }
}

BOOL MYINFO::GetSelectAvatarName(char tAvatarName[MAX_AVATAR_NAME_LENGTH])
{
    int i;

    if (mSelectObjSort <= 0 || mSelectObjSort > 3)
        return 0;
    for (i = 1; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || mPLAY->mAVATAR_OBJECT[i].mServerIndex != mSelectObjIndex || mPLAY->mAVATAR_OBJECT[i].mUniqueNumber != mSelectObjUniqueNumber); ++i)
        ;
    if (i == mPLAY->MAX_AVATAR_OBJECT)
        return 0;
    strcpy(tAvatarName, mPLAY->mAVATAR_OBJECT[i].mDATA.aName);
    return 1;
}

const int KeyBoardArraySize = 14;
const static int mHotkeyPressed[2][KeyBoardArraySize] = {
    { DIK_F1, DIK_F2, DIK_F3, DIK_F4, DIK_F5, DIK_F6, DIK_F7, DIK_F8, DIK_F9, DIK_F10, DIK_1, DIK_2, DIK_3, DIK_4 },
    { DIK_1, DIK_2, DIK_3, DIK_4, DIK_5, DIK_6, DIK_7, DIK_8, DIK_9, DIK_0, DIK_Q, DIK_W, DIK_E, DIK_R }
};

BOOL MYINFO::CheckAction041State(int tSkillNumber)
{
    if ( mHotKeyIndex == -1 )
        return 0;
    if ( mUseAvatar.aHotKey[mHotKeyPage][mHotKeyIndex][2] != 1 )
        return 0;
    if ( mUseAvatar.aHotKey[mHotKeyPage][mHotKeyIndex][0] != tSkillNumber )
        return 0;
    if ( mHotKeyIndex < 0 || mHotKeyIndex >= KeyBoardArraySize)
        return 1;
    if ( mGAMEOPTION->mQSlotStyle < 1 || mGAMEOPTION->mQSlotStyle > 2 )
        return 0;
    return CheckHotkeyPressed();
    //if ( mGAMEOPTION->mQSlotStyle == 1 )
    //{
    //    switch ( mHotKeyIndex )
    //    {
    //        case 0:
    //            if ( (mGXD->mKeyboardImmediateData[59] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 1:
    //            if ( (mGXD->mKeyboardImmediateData[60] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 2:
    //            if ( (mGXD->mKeyboardImmediateData[61] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 3:
    //            if ( (mGXD->mKeyboardImmediateData[62] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 4:
    //            if ( (mGXD->mKeyboardImmediateData[63] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 5:
    //            if ( (mGXD->mKeyboardImmediateData[64] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 6:
    //            if ( (mGXD->mKeyboardImmediateData[65] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 7:
    //            if ( (mGXD->mKeyboardImmediateData[66] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 8:
    //            if ( (mGXD->mKeyboardImmediateData[67] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 9:
    //            if ( (mGXD->mKeyboardImmediateData[68] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 10:
    //            if ( (mGXD->mKeyboardImmediateData[2] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 11:
    //            if ( (mGXD->mKeyboardImmediateData[3] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 12:
    //            if ( (mGXD->mKeyboardImmediateData[4] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 13:
    //            if ( (mGXD->mKeyboardImmediateData[5] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        default:
    //            goto LABEL_93;
    //    }
    //}
    //else
    //{
    //    switch ( mHotKeyIndex )
    //    {
    //        case 0:
    //            if ( (mGXD->mKeyboardImmediateData[2] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 1:
    //            if ( (mGXD->mKeyboardImmediateData[3] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 2:
    //            if ( (mGXD->mKeyboardImmediateData[4] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 3:
    //            if ( (mGXD->mKeyboardImmediateData[5] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 4:
    //            if ( (mGXD->mKeyboardImmediateData[6] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 5:
    //            if ( (mGXD->mKeyboardImmediateData[7] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 6:
    //            if ( (mGXD->mKeyboardImmediateData[8] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 7:
    //            if ( (mGXD->mKeyboardImmediateData[9] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 8:
    //            if ( (mGXD->mKeyboardImmediateData[10] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 9:
    //            if ( (mGXD->mKeyboardImmediateData[11] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 10:
    //            if ( (mGXD->mKeyboardImmediateData[16] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 11:
    //            if ( (mGXD->mKeyboardImmediateData[17] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 12:
    //            if ( (mGXD->mKeyboardImmediateData[18] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        case 13:
    //            if ( (mGXD->mKeyboardImmediateData[19] & 0x80) != 0 )
    //                goto LABEL_93;
    //            result = 0;
    //            break;
    //        default:
    //        LABEL_93:
    //            result = 1;
    //            break;
    //    }
    //}
    //return result;
}

void MYINFO::CheckPlayOnlineTime(void)
{
    if (mUseAvatar.aPlayOnlineTime % 10000 / 1000 == 1)
        mLoginEvent = 1;
    else
        mLoginEvent = -1;
}

BOOL MYINFO::CheckHotkeyPressed( void )
{
    return (mGXD->mKeyboardImmediateData[mHotkeyPressed[mGAMEOPTION->mQSlotStyle - 1][mHotKeyIndex]] & 0x80) != 0;
}

BOOL MYINFO::ReadyForSendItemPacket( BOOL tCheckMovingZone/* = FALSE*/ )
{
    if (!tCheckMovingZone)
        return !mCheckSendItemPacket;

    return !mMoveZoneState && !mCheckSendItemPacket;
}

void MYINFO::A000(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = {0};

    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 12)
    {
        tAction.aType = 0;
        tAction.aSort = 0;
        tAction.aFrame = 0.0f;
        tAction.aLocation[0] = tTargetLocation[0];
        tAction.aLocation[1] = tTargetLocation[1];
        tAction.aLocation[2] = tTargetLocation[2];
        tAction.aTargetLocation[0] = 0.0f;
        tAction.aTargetLocation[1] = 0.0f;
        tAction.aTargetLocation[2] = 0.0f;
        tAction.aFront = float(rand() % 360);
        tAction.aTargetFront = tAction.aFront;
        tAction.aTargetObjectSort = 0;
        tAction.aTargetObjectIndex = -1;
        tAction.aTargetObjectUniqueNumber = 0;
        tAction.aSkillNumber = 0;
        tAction.aSkillGradeNum1 = 0;
        tAction.aSkillGradeNum2 = 0;
        tAction.aSkillValue = 0;
        tAction.aPetLocation[0] = tAction.aLocation[0];
        tAction.aPetLocation[1] = tAction.aLocation[1];
        tAction.aPetLocation[2] = tAction.aLocation[2];
        tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
        tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
        tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
        tAction.aPetFront = tAction.aFront;
        mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
        mCheckSendActionPacket = 1;
        mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    }
}

void MYINFO::A001()
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v3 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    CopyMemory(&v3, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    if (v3.aType)
        tAction.aType = v3.aType;
    else
        tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip);
    tAction.aSort = 1;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v3.aLocation[0];
    tAction.aLocation[1] = v3.aLocation[1];
    tAction.aLocation[2] = v3.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v3.aTargetFront;
    tAction.aTargetFront = v3.aTargetFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = 0;
    tAction.aSkillGradeNum1 = 0;
    tAction.aSkillGradeNum2 = 0;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
}

void MYINFO::A001_2(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v10 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    CopyMemory(&v10, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    if (v10.aType)
        tAction.aType = v10.aType;
    else
        tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip);
    tAction.aSort = 1;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = tTargetLocation[0];
    tAction.aLocation[1] = tTargetLocation[1];
    tAction.aLocation[2] = tTargetLocation[2];
    tAction.aTargetLocation[0] = tAction.aLocation[0];
    tAction.aTargetLocation[1] = tAction.aLocation[1];
    tAction.aTargetLocation[2] = tAction.aLocation[2];
    tAction.aFront = v10.aTargetFront;
    tAction.aTargetFront = v10.aTargetFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = 0;
    tAction.aSkillGradeNum1 = 0;
    tAction.aSkillGradeNum2 = 0;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
}

void MYINFO::A002(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (!mNETWORK->mCheckConnectState || mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    if (a1.aType)
        tAction.aType = a1.aType;
    else
        tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip);
    tAction.aSort = 2;
    if (a1.aSort == 2)
        tAction.aFrame = a1.aFrame;
    else
        tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = a1.aFront;
    tAction.aTargetFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetSort = 2;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    CopyMemory(&mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, &tAction, sizeof(ACTION_INFO));
}

void MYINFO::A003(void)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v3 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    CopyMemory(&v3, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip);
    tAction.aSort = 3;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v3.aLocation[0];
    tAction.aLocation[1] = v3.aLocation[1];
    tAction.aLocation[2] = v3.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v3.aFront;
    tAction.aTargetFront = v3.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = 0;
    tAction.aSkillGradeNum1 = 0;
    tAction.aSkillGradeNum2 = 0;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
}

void MYINFO::A004(void)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v3 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    CopyMemory(&v3, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 4;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v3.aLocation[0];
    tAction.aLocation[1] = v3.aLocation[1];
    tAction.aLocation[2] = v3.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v3.aFront;
    tAction.aTargetFront = v3.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = 0;
    tAction.aSkillGradeNum1 = 0;
    tAction.aSkillGradeNum2 = 0;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
}

void MYINFO::A005(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = {0};
    ACTION_INFO a1 = {0};

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    if (
        (
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort < 5 || 
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort > 7 || 
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectSort != tTargetObjectSort || 
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectIndex != tTargetObjectIndex || 
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectUniqueNumber != tTargetObjectUniqueNumber
         )
        )
    {
        CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
        tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
        tAction.aSort = 5;
        tAction.aFrame = 0.0f;
        tAction.aLocation[0] = a1.aLocation[0];
        tAction.aLocation[1] = a1.aLocation[1];
        tAction.aLocation[2] = a1.aLocation[2];
        tAction.aTargetLocation[0] = tTargetLocation[0];
        tAction.aTargetLocation[1] = tTargetLocation[1];
        tAction.aTargetLocation[2] = tTargetLocation[2];
        tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
        tAction.aTargetFront = tAction.aFront;
        tAction.aTargetObjectSort = tTargetObjectSort;
        tAction.aTargetObjectIndex = tTargetObjectIndex;
        tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
        tAction.aSkillNumber = 0;
        tAction.aSkillGradeNum1 = 0;
        tAction.aSkillGradeNum2 = 0;
        tAction.aSkillValue = 0;
        tAction.aPetLocation[0] = tAction.aLocation[0];
        tAction.aPetLocation[1] = tAction.aLocation[1];
        tAction.aPetLocation[2] = tAction.aLocation[2];
        tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
        tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
        tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
        tAction.aPetFront = tAction.aFront;
        mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
        mCheckSendActionPacket = 1;
        mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
        }
    }
}

void MYINFO::A006(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    if (
        (
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort < 5 ||
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort > 7 ||
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectSort != tTargetObjectSort ||
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectIndex != tTargetObjectIndex ||
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectUniqueNumber != tTargetObjectUniqueNumber
            )
        )
    {
        CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
        tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
        tAction.aSort = 6;
        tAction.aFrame = 0.0f;
        tAction.aLocation[0] = a1.aLocation[0];
        tAction.aLocation[1] = a1.aLocation[1];
        tAction.aLocation[2] = a1.aLocation[2];
        tAction.aTargetLocation[0] = tTargetLocation[0];
        tAction.aTargetLocation[1] = tTargetLocation[1];
        tAction.aTargetLocation[2] = tTargetLocation[2];
        tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
        tAction.aTargetFront = tAction.aFront;
        tAction.aTargetObjectSort = tTargetObjectSort;
        tAction.aTargetObjectIndex = tTargetObjectIndex;
        tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
        tAction.aSkillNumber = 0;
        tAction.aSkillGradeNum1 = 0;
        tAction.aSkillGradeNum2 = 0;
        tAction.aSkillValue = 0;
        tAction.aPetLocation[0] = tAction.aLocation[0];
        tAction.aPetLocation[1] = tAction.aLocation[1];
        tAction.aPetLocation[2] = tAction.aLocation[2];
        tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
        tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
        tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
        tAction.aPetFront = tAction.aFront;
        mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
        mCheckSendActionPacket = 1;
        mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
        }
    }
}

void MYINFO::A007(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };


    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    if (
        (
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort < 5 ||
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort > 7 ||
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectSort != tTargetObjectSort ||
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectIndex != tTargetObjectIndex ||
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectUniqueNumber != tTargetObjectUniqueNumber
            )
        )
    {
        CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
        tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
        tAction.aSort = 7;
        tAction.aFrame = 0.0f;
        tAction.aLocation[0] = a1.aLocation[0];
        tAction.aLocation[1] = a1.aLocation[1];
        tAction.aLocation[2] = a1.aLocation[2];
        tAction.aTargetLocation[0] = tTargetLocation[0];
        tAction.aTargetLocation[1] = tTargetLocation[1];
        tAction.aTargetLocation[2] = tTargetLocation[2];
        tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
        tAction.aTargetFront = tAction.aFront;
        tAction.aTargetObjectSort = tTargetObjectSort;
        tAction.aTargetObjectIndex = tTargetObjectIndex;
        tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
        tAction.aSkillNumber = 0;
        tAction.aSkillGradeNum1 = 0;
        tAction.aSkillGradeNum2 = 0;
        tAction.aSkillValue = 0;
        tAction.aPetLocation[0] = tAction.aLocation[0];
        tAction.aPetLocation[1] = tAction.aLocation[1];
        tAction.aPetLocation[2] = tAction.aLocation[2];
        tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
        tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
        tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
        tAction.aPetFront = tAction.aFront;
        mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
        mCheckSendActionPacket = 1;
        mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
        }
    }
}

void MYINFO::A009(void)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v3 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    CopyMemory(&v3, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 9;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v3.aLocation[0];
    tAction.aLocation[1] = v3.aLocation[1];
    tAction.aLocation[2] = v3.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v3.aFront;
    tAction.aTargetFront = v3.aFront;
    tAction.aTargetObjectSort = v3.aTargetObjectSort;
    tAction.aTargetObjectIndex = v3.aTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = v3.aTargetObjectUniqueNumber;
    tAction.aSkillNumber = 0;
    tAction.aSkillGradeNum1 = 0;
    tAction.aSkillGradeNum2 = 0;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
}

void MYINFO::A010( void )
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v3 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    CopyMemory(&v3, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    if (v3.aType)
        tAction.aType = v3.aType;
    else
        tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip);
    tAction.aSort = 10;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v3.aLocation[0];
    tAction.aLocation[1] = v3.aLocation[1];
    tAction.aLocation[2] = v3.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v3.aFront;
    tAction.aTargetFront = v3.aFront;
    tAction.aTargetObjectSort = v3.aTargetObjectSort;
    tAction.aTargetObjectIndex = v3.aTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = v3.aTargetObjectUniqueNumber;
    tAction.aSkillNumber = 0;
    tAction.aSkillGradeNum1 = 0;
    tAction.aSkillGradeNum2 = 0;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
}

void MYINFO::A013(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = {0};
    ACTION_INFO a1 = {0};

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 13;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = 0;
    tAction.aSkillGradeNum1 = 0;
    tAction.aSkillGradeNum2 = 0;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
}

void MYINFO::A014(void)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };
    int i;

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    for (i = 1; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || !mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState || mPLAY->mAVATAR_OBJECT[i].mDATA.aTribe != mPLAY->mAVATAR_OBJECT[0].mDATA.aTribe && mPLAY->mAVATAR_OBJECT[i].mDATA.aTribe != mPLAY->ReturnAllianceTribe(mPLAY->mAVATAR_OBJECT[0].mDATA.aTribe) || mUTIL->ReturnLengthXYZ(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) > 50.0f || mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSort != 15); ++i)
        ;
    if (i == mPLAY->MAX_AVATAR_OBJECT)
    {
        mBASICUI->Insert1(157);
    }
    else
    {
        CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
        tAction.aType = 0;
        tAction.aSort = 14;
        tAction.aFrame = 0.0f;
        tAction.aLocation[0] = a1.aLocation[0];
        tAction.aLocation[1] = a1.aLocation[1];
        tAction.aLocation[2] = a1.aLocation[2];
        tAction.aTargetLocation[0] = 0.0f;
        tAction.aTargetLocation[1] = 0.0f;
        tAction.aTargetLocation[2] = 0.0f;
        tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[0], mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[2]);
        tAction.aTargetFront = tAction.aFront;
        tAction.aTargetObjectSort = 0;
        tAction.aTargetObjectIndex = -1;
        tAction.aTargetObjectUniqueNumber = 0;
        tAction.aSkillNumber = 0;
        tAction.aSkillGradeNum1 = 0;
        tAction.aSkillGradeNum2 = 0;
        tAction.aSkillValue = 0;
        tAction.aPetLocation[0] = tAction.aLocation[0];
        tAction.aPetLocation[1] = tAction.aLocation[1];
        tAction.aPetLocation[2] = tAction.aLocation[2];
        tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
        tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
        tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
        tAction.aPetFront = tAction.aFront;
        mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
        mCheckSendActionPacket = 1;
        mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
        }
    }
}

void MYINFO::A015(void)
{
    ACTION_INFO tAction = {0};
    ACTION_INFO v3 = {0};

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    CopyMemory(&v3, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 15;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v3.aLocation[0];
    tAction.aLocation[1] = v3.aLocation[1];
    tAction.aLocation[2] = v3.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v3.aFront;
    tAction.aTargetFront = v3.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = 0;
    tAction.aSkillGradeNum1 = 0;
    tAction.aSkillGradeNum2 = 0;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
}

void MYINFO::A016(int tSkillNumber)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v4 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    CopyMemory(&v4, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 16;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v4.aLocation[0];
    tAction.aLocation[1] = v4.aLocation[1];
    tAction.aLocation[2] = v4.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v4.aFront;
    tAction.aTargetFront = v4.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = 0;
    tAction.aSkillGradeNum2 = 0;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
}

void MYINFO::A017(void)
{
    ACTION_INFO tAction = {0};
    ACTION_INFO v3 = {0};

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    CopyMemory(&v3, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 17;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v3.aLocation[0];
    tAction.aLocation[1] = v3.aLocation[1];
    tAction.aLocation[2] = v3.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v3.aFront;
    tAction.aTargetFront = v3.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = 0;
    tAction.aSkillGradeNum1 = 0;
    tAction.aSkillGradeNum2 = 0;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
}

void MYINFO::A018(void)
{
    ACTION_INFO tAction = {0};
    ACTION_INFO v3 = {0};

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    CopyMemory(&v3, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 18;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v3.aLocation[0];
    tAction.aLocation[1] = v3.aLocation[1];
    tAction.aLocation[2] = v3.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v3.aFront;
    tAction.aTargetFront = v3.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = 0;
    tAction.aSkillGradeNum1 = 0;
    tAction.aSkillGradeNum2 = 0;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
}

void MYINFO::A020(void)
{
    ACTION_INFO tAction = {0};
    ACTION_INFO v3 = {0};

    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 19)
    {
        CopyMemory(&v3, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
        tAction.aType = 0;
        tAction.aSort = 20;
        tAction.aFrame = 0.0f;
        tAction.aLocation[0] = v3.aLocation[0];
        tAction.aLocation[1] = v3.aLocation[1];
        tAction.aLocation[2] = v3.aLocation[2];
        tAction.aTargetLocation[0] = 0.0f;
        tAction.aTargetLocation[1] = 0.0f;
        tAction.aTargetLocation[2] = 0.0f;
        tAction.aFront = v3.aFront;
        tAction.aTargetFront = v3.aFront;
        tAction.aTargetObjectSort = 0;
        tAction.aTargetObjectIndex = -1;
        tAction.aTargetObjectUniqueNumber = 0;
        tAction.aSkillNumber = 0;
        tAction.aSkillGradeNum1 = 0;
        tAction.aSkillGradeNum2 = 0;
        tAction.aSkillValue = 0;
        tAction.aPetLocation[0] = tAction.aLocation[0];
        tAction.aPetLocation[1] = tAction.aLocation[1];
        tAction.aPetLocation[2] = tAction.aLocation[2];
        tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
        tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
        tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
        tAction.aPetFront = tAction.aFront;
        mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
        mCheckSendActionPacket = 1;
        mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    }
}

void MYINFO::A021(void)
{
    ACTION_INFO tAction = {0};
    ACTION_INFO v3 = {0};

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    CopyMemory(&v3, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 21;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v3.aLocation[0];
    tAction.aLocation[1] = v3.aLocation[1];
    tAction.aLocation[2] = v3.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v3.aFront;
    tAction.aTargetFront = v3.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = 0;
    tAction.aSkillGradeNum1 = 0;
    tAction.aSkillGradeNum2 = 0;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
}

void MYINFO::A022(void)
{
    ACTION_INFO tAction = {0};
    ACTION_INFO v3 = {0};

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    CopyMemory(&v3, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 22;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v3.aLocation[0];
    tAction.aLocation[1] = v3.aLocation[1];
    tAction.aLocation[2] = v3.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v3.aFront;
    tAction.aTargetFront = v3.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = 0;
    tAction.aSkillGradeNum1 = 0;
    tAction.aSkillGradeNum2 = 0;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
}

void MYINFO::A023(void)
{
    ACTION_INFO tAction = {0};
    ACTION_INFO v3 = {0};

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    CopyMemory(&v3, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 23;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v3.aLocation[0];
    tAction.aLocation[1] = v3.aLocation[1];
    tAction.aLocation[2] = v3.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v3.aFront;
    tAction.aTargetFront = v3.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = 0;
    tAction.aSkillGradeNum1 = 0;
    tAction.aSkillGradeNum2 = 0;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
}

BOOL MYINFO::A030(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = {0};
    ACTION_INFO v11 = {0};

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&v11, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 30;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v11.aLocation[0];
    tAction.aLocation[1] = v11.aLocation[1];
    tAction.aLocation[2] = v11.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v11.aFront;
    tAction.aTargetFront = v11.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A032(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    if (a1.aType)
        tAction.aType = a1.aType;
    else
        tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip);
    tAction.aSort = 32;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetSort = 32;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;

    #ifdef LNW33
    if ( mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32 )
    {
        tAction.aFrame = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame;
    }
    #endif

    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;

    #ifndef LNW33
    if ( mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32 )
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    #else
    if ( mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 )
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    else if ( mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32 )
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFront = tAction.aFront;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetFront = tAction.aFront;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetLocation[0] = tTargetLocation[0];
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetLocation[1] = tTargetLocation[1];
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetLocation[2] = tTargetLocation[2];

        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aPetSort = 32;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aPetFront = tAction.aFront;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aPetTargetLocation[0] = tTargetLocation[0];
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aPetTargetLocation[1] = tTargetLocation[1];
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aPetTargetLocation[2] = tTargetLocation[2];

        mTRANSFER->T_AVATAR_ACTION_SEND(&mPLAY->mAVATAR_OBJECT[0].mDATA.aAction);
        mCheckSendActionPacket = 1;
        mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
        //extern float dTime6;
        //mPLAY->mAVATAR_OBJECT[0].Update(0, dTime6);
        //mMAIN->ProcessForCamera();
    }
    #endif

    return 1;
}

BOOL MYINFO::A033(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 33;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A038(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 38;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A039(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 39;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A040(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v11 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&v11, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 40;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v11.aLocation[0];
    tAction.aLocation[1] = v11.aLocation[1];
    tAction.aLocation[2] = v11.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v11.aFront;
    tAction.aTargetFront = v11.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A041(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v11 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&v11, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 41;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v11.aLocation[0];
    tAction.aLocation[1] = v11.aLocation[1];
    tAction.aLocation[2] = v11.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v11.aFront;
    tAction.aTargetFront = v11.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A042(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 42;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A043(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 43;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A044(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v11 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&v11, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 44;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v11.aLocation[0];
    tAction.aLocation[1] = v11.aLocation[1];
    tAction.aLocation[2] = v11.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v11.aFront;
    tAction.aTargetFront = v11.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A045(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 45;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A046(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 46;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A048(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 48;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A049(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 49;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A050(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v11 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&v11, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 50;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v11.aLocation[0];
    tAction.aLocation[1] = v11.aLocation[1];
    tAction.aLocation[2] = v11.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v11.aFront;
    tAction.aTargetFront = v11.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A051(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 51;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A052(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 52;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A054(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 54;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A055(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 55;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A056(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v11 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&v11, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 56;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v11.aLocation[0];
    tAction.aLocation[1] = v11.aLocation[1];
    tAction.aLocation[2] = v11.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v11.aFront;
    tAction.aTargetFront = v11.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A057(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 57;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A058(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 58;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A060(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v11 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&v11, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 60;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v11.aLocation[0];
    tAction.aLocation[1] = v11.aLocation[1];
    tAction.aLocation[2] = v11.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v11.aFront;
    tAction.aTargetFront = v11.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A061(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v11 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&v11, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 61;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v11.aLocation[0];
    tAction.aLocation[1] = v11.aLocation[1];
    tAction.aLocation[2] = v11.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v11.aFront;
    tAction.aTargetFront = v11.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A062(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v11 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&v11, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 62;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v11.aLocation[0];
    tAction.aLocation[1] = v11.aLocation[1];
    tAction.aLocation[2] = v11.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v11.aFront;
    tAction.aTargetFront = v11.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A063(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2, int tSkillValue)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v11 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&v11, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 63;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v11.aLocation[0];
    tAction.aLocation[1] = v11.aLocation[1];
    tAction.aLocation[2] = v11.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v11.aFront;
    tAction.aTargetFront = v11.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = tSkillValue;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

void MYINFO::A064(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2, int tSkillValue)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 64;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = tSkillValue;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
}

void MYINFO::A065(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2, int tSkillValue)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v11 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    CopyMemory(&v11, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 65;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v11.aLocation[0];
    tAction.aLocation[1] = v11.aLocation[1];
    tAction.aLocation[2] = v11.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v11.aFront;
    tAction.aTargetFront = v11.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = tSkillValue;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
}

BOOL MYINFO::A066(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v11 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&v11, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 66;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v11.aLocation[0];
    tAction.aLocation[1] = v11.aLocation[1];
    tAction.aLocation[2] = v11.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v11.aFront;
    tAction.aTargetFront = v11.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A067(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v11 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&v11, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 67;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v11.aLocation[0];
    tAction.aLocation[1] = v11.aLocation[1];
    tAction.aLocation[2] = v11.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v11.aFront;
    tAction.aTargetFront = v11.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A068(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v11 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&v11, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 68;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v11.aLocation[0];
    tAction.aLocation[1] = v11.aLocation[1];
    tAction.aLocation[2] = v11.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v11.aFront;
    tAction.aTargetFront = v11.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A069(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 69;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A070(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 70;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A071(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 71;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A072(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 72;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A073(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 73;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A074(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 74;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A075(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v11 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&v11, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 75;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v11.aLocation[0];
    tAction.aLocation[1] = v11.aLocation[1];
    tAction.aLocation[2] = v11.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v11.aFront;
    tAction.aTargetFront = v11.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A076(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO a1 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&a1, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 76;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = a1.aLocation[0];
    tAction.aLocation[1] = a1.aLocation[1];
    tAction.aLocation[2] = a1.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(a1.aLocation[0], a1.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A081(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v11 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&v11, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 81;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v11.aLocation[0];
    tAction.aLocation[1] = v11.aLocation[1];
    tAction.aLocation[2] = v11.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v11.aFront;
    tAction.aTargetFront = v11.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A082(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v11 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&v11, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 82;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v11.aLocation[0];
    tAction.aLocation[1] = v11.aLocation[1];
    tAction.aLocation[2] = v11.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v11.aFront;
    tAction.aTargetFront = v11.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A083(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v11 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&v11, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 83;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v11.aLocation[0];
    tAction.aLocation[1] = v11.aLocation[1];
    tAction.aLocation[2] = v11.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v11.aFront;
    tAction.aTargetFront = v11.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A085(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v3 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&v3, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 85;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v3.aLocation[0];
    tAction.aLocation[1] = v3.aLocation[1];
    tAction.aLocation[2] = v3.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(v3.aLocation[0], v3.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A086(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v3 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&v3, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 86;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v3.aLocation[0];
    tAction.aLocation[1] = v3.aLocation[1];
    tAction.aLocation[2] = v3.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(v3.aLocation[0], v3.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A087(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v3 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&v3, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 87;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v3.aLocation[0];
    tAction.aLocation[1] = v3.aLocation[1];
    tAction.aLocation[2] = v3.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(v3.aLocation[0], v3.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A088(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v3 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&v3, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 88;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v3.aLocation[0];
    tAction.aLocation[1] = v3.aLocation[1];
    tAction.aLocation[2] = v3.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(v3.aLocation[0], v3.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A089(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v3 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;
    CopyMemory(&v3, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 89;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v3.aLocation[0];
    tAction.aLocation[1] = v3.aLocation[1];
    tAction.aLocation[2] = v3.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(v3.aLocation[0], v3.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

BOOL MYINFO::A090(float tTargetLocation[3], int tTargetObjectSort, int tTargetObjectIndex, int tTargetObjectUniqueNumber, int tSkillNumber, int tSkillGradeNum1, int tSkillGradeNum2)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v3 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;

    CopyMemory(&v3, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 2 * mFACTOR->GetWeaponClass(mUseAvatar.aEquip) + 1;
    tAction.aSort = 90;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v3.aLocation[0];
    tAction.aLocation[1] = v3.aLocation[1];
    tAction.aLocation[2] = v3.aLocation[2];
    tAction.aTargetLocation[0] = tTargetLocation[0];
    tAction.aTargetLocation[1] = tTargetLocation[1];
    tAction.aTargetLocation[2] = tTargetLocation[2];
    tAction.aFront = mUTIL->GetYAngle(v3.aLocation[0], v3.aLocation[2], tTargetLocation[0], tTargetLocation[2]);
    tAction.aTargetFront = tAction.aFront;
    tAction.aTargetObjectSort = tTargetObjectSort;
    tAction.aTargetObjectIndex = tTargetObjectIndex;
    tAction.aTargetObjectUniqueNumber = tTargetObjectUniqueNumber;
    tAction.aSkillNumber = tSkillNumber;
    tAction.aSkillGradeNum1 = tSkillGradeNum1;
    tAction.aSkillGradeNum2 = tSkillGradeNum2;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
    return 1;
}

void MYINFO::A091()
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v3 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    CopyMemory(&v3, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 91;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v3.aLocation[0];
    tAction.aLocation[1] = v3.aLocation[1];
    tAction.aLocation[2] = v3.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v3.aFront;
    tAction.aTargetFront = v3.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = 0;
    tAction.aSkillGradeNum1 = 0;
    tAction.aSkillGradeNum2 = 0;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
}

void MYINFO::A092(void)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v3 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    CopyMemory(&v3, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 92;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v3.aLocation[0];
    tAction.aLocation[1] = v3.aLocation[1];
    tAction.aLocation[2] = v3.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v3.aFront;
    tAction.aTargetFront = v3.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = 0;
    tAction.aSkillGradeNum1 = 0;
    tAction.aSkillGradeNum2 = 0;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
}

void MYINFO::A093(void)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v3 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    CopyMemory(&v3, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 93;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v3.aLocation[0];
    tAction.aLocation[1] = v3.aLocation[1];
    tAction.aLocation[2] = v3.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v3.aFront;
    tAction.aTargetFront = v3.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = 0;
    tAction.aSkillGradeNum1 = 0;
    tAction.aSkillGradeNum2 = 0;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
}

void MYINFO::A094(void)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v3 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    CopyMemory(&v3, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 94;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v3.aLocation[0];
    tAction.aLocation[1] = v3.aLocation[1];
    tAction.aLocation[2] = v3.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v3.aFront;
    tAction.aTargetFront = v3.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = 0;
    tAction.aSkillGradeNum1 = 0;
    tAction.aSkillGradeNum2 = 0;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
}

void MYINFO::A095(void)
{
    ACTION_INFO tAction = { 0 };
    ACTION_INFO v3 = { 0 };

    if (mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return;

    CopyMemory(&v3, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction, sizeof(ACTION_INFO));
    tAction.aType = 0;
    tAction.aSort = 95;
    tAction.aFrame = 0.0f;
    tAction.aLocation[0] = v3.aLocation[0];
    tAction.aLocation[1] = v3.aLocation[1];
    tAction.aLocation[2] = v3.aLocation[2];
    tAction.aTargetLocation[0] = 0.0f;
    tAction.aTargetLocation[1] = 0.0f;
    tAction.aTargetLocation[2] = 0.0f;
    tAction.aFront = v3.aFront;
    tAction.aTargetFront = v3.aFront;
    tAction.aTargetObjectSort = 0;
    tAction.aTargetObjectIndex = -1;
    tAction.aTargetObjectUniqueNumber = 0;
    tAction.aSkillNumber = 0;
    tAction.aSkillGradeNum1 = 0;
    tAction.aSkillGradeNum2 = 0;
    tAction.aSkillValue = 0;
    tAction.aPetLocation[0] = tAction.aLocation[0];
    tAction.aPetLocation[1] = tAction.aLocation[1];
    tAction.aPetLocation[2] = tAction.aLocation[2];
    tAction.aPetTargetLocation[0] = tAction.aTargetLocation[0];
    tAction.aPetTargetLocation[1] = tAction.aTargetLocation[1];
    tAction.aPetTargetLocation[2] = tAction.aTargetLocation[2];
    tAction.aPetFront = tAction.aFront;
    mTRANSFER->T_AVATAR_ACTION_SEND(&tAction);
    mCheckSendActionPacket = 1;
    mSendActionPacketPostTime = mApp->hPresentElapsedSeconds;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 32)
    {
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort = 1;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame = 0.0f;
    }
}
