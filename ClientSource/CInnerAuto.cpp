#include "H01_Platform.h"
#include "H07_GUI.h"

#define OBTIAN_ITEM_FILE_NAME "G02_GINFO\\011.BIN"
#define LOST_ITEM_FILE_NAME "G02_GINFO\\012.BIN"
#define MAX_AUTO_ITEM_LIST  48

#define CINNTERAUTO_STD
#ifdef CINNTERAUTO_STD
std::vector<std::string> cstdObtianItem;
std::vector<std::string> cstdLoseItem;
void FillItemList( std::vector<std::string>& v, int idx )
{
    v.at(idx) = "\0";
}
void SetItemList( std::vector<std::string>& v, int idx, char *data )
{
    v.at(idx) = std::string(data);
}
#else
char mObtianItem[MAX_AUTO_ITEM_LIST][MAX_ITEM_NAME_LENGTH];
char mLostItem[MAX_AUTO_ITEM_LIST][MAX_ITEM_NAME_LENGTH];
void FillItemList( char* data )
{
    memset( data, '@', MAX_ITEM_NAME_LENGTH );
    data[MAX_ITEM_NAME_LENGTH - 1] = '\0';
}
#endif

BOOL CInnerAuto::SearchWall( float tCoord[3] )
{
    float tSpeed;
    int i;
    float *tFromPosition, tTargetLocation[3] = {0};
    /*left-right*/
    float x;
    /*forward-backword*/
    float z;
    float tReturnPosition[3];

    if ( !mGDATA->mZONE.mRANGE1.mCheckValidState )
        return 0;
    //grid slot 4x4
    for ( i = 0; i < 8; i++ )
    {
        switch (i)
        {
        case 0:
            x = 1.0f;
            z = 0.0f;
            break;
        case 1:
            x = 1.0f;
            z = 1.0f;
            break;
        case 2:
            x = 0.0f;
            z = 1.0f;
            break;
        case 3:
            x = -1.0f;
            z = 1.0f;
            break;
        case 4:
            x = -1.0f;
            z = 0.0f;
            break;
        case 5:
            x = -1.0f;
            z = -1.0f;
            break;
        case 6:
            x = 0.0f;
            z = -1.0f;
            break;
        case 7:
            x = 1.0f;
            z = -1.0f;
            break;
        }
        tFromPosition = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation;
        tTargetLocation[0] = x * 10.0f + tFromPosition[0];
        tTargetLocation[1] = tFromPosition[1];
        tTargetLocation[2] = z * 10.0f + tFromPosition[2];
        tSpeed = mFACTOR->GetRunSpeed();
        mGDATA->mZONE.mRANGE1.Path( tFromPosition, tTargetLocation, tSpeed, 0.033f, tReturnPosition );
        if ( tReturnPosition[0] == tTargetLocation[0] && tReturnPosition[2] == tTargetLocation[2] )
        {
            tCoord[0] = tTargetLocation[0];
            tCoord[1] = tTargetLocation[1];
            tCoord[2] = tTargetLocation[2];
            return 1;
        }
    }
    return 0;
}

BOOL CInnerAuto::SearchMonster( void )
{
    float tAtkRadius;
    float tSpeed;
    float tMonPosition[3] = {0};
    int bIsFoundForAuto;
    float tReturnPosition[3] = {0};
    int i;
    MONSTER_INFO *info;
    MONSTER_OBJECT *mon, *mon2;
    float tDistance;
    
    if ( !mGDATA->mZONE.mRANGE1.mCheckValidState )
        return 0;
    ClearMonster();
    for ( i = 0; i < mPLAY->MAX_MONSTER_OBJECT; i++ )
    {
        mon = &mPLAY->mMONSTER_OBJECT[i];
        info = mMONSTER->Search( mon->mDATA.mIndex );
        if ( !info || !mon->mCheckValidState || !mon->mDATA.mAction.aSort || mon->mDATA.mAction.aSort == 12 || info->mType > 3 || info->mSpecialType > 1 )
            continue;
        tReturnPosition[0] = 1.0f;
        tReturnPosition[1] = 0.0f;
        tReturnPosition[2] = 0.0f;
        tMonPosition[0] = mon->mDATA.mAction.aLocation[0];
        tMonPosition[1] = mon->mDATA.mAction.aLocation[1];
        tMonPosition[2] = mon->mDATA.mAction.aLocation[2];
        tDistance = GetDiatenceFromMonster( mon->mDATA.mAction.aLocation );
        if ( mMYINFO->mUseAvatar.aAutoHunt.hunt_type != 1 )
        {
            tSpeed = mFACTOR->GetRunSpeed();
            mGDATA->mZONE.mRANGE1.Path( mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation, tMonPosition, tSpeed, 0.033f, tReturnPosition );
            if ( tReturnPosition[0] != tMonPosition[0] || tReturnPosition[2] != tMonPosition[2] )
                continue;
        }
        else
        {
            mon2 = &mPLAY->mMONSTER_OBJECT[mTargetObjIndex];
            if ( GetWeponAttackKind(2) )
            {
                if ( mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][0] )
                    tAtkRadius = (float)mFACTOR->GetAttackRadius( mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][0] );
                else
                    tAtkRadius = (float)mFACTOR->GetAttackRadius( mMYINFO->mUseAvatar.aAutoHunt.attack_type[1][0] );
                tAtkRadius += mon2->mRadiusForSize;
            }
            else
            {
                tAtkRadius = mFACTOR->GetAttackRadius( mMYINFO->mUseAvatar.aAutoHunt.attack_type[1][0] ) + mon2->mRadiusForSize;
            }
            if ( tDistance > tAtkRadius )
                continue;
        }
        bIsFoundForAuto = mon->c23 != 1;
        if ( mMaxNearMonster )
        {
            SwapMinDistenceMonster( i, tDistance, bIsFoundForAuto );
        }
        else
        {
            mNearMonster[mMaxNearMonster].fDistance = tDistance;
            mNearMonster[mMaxNearMonster].mIndex = i;
            mNearMonster[mMaxNearMonster].bSomeValid = bIsFoundForAuto;
            mMaxNearMonster = 1;
        }
    }
    return mMaxNearMonster != 0;
}

int CInnerAuto::GetTargetMonster()
{
    float tSpeed;
    float tMonPosition[3] = {0}, tCharPosition[3] = {0};
    float tReturnPosition[3] = {0};
    int i;
    MONSTER_INFO *info;
    MONSTER_OBJECT* mon;

    if ( !mGDATA->mZONE.mRANGE1.mCheckValidState )
        return 0;
    for ( i = 0; i < mMaxNearMonster; ++i )
    {
        if ( mNearMonster[i].bSomeValid )
        {
            mTargetObjIndex = mNearMonster[i].mIndex;
            if ( mTargetObjIndex >= 0 )
            {
                mon = &mPLAY->mMONSTER_OBJECT[mTargetObjIndex];
                info = mMONSTER->Search( mon->mDATA.mIndex );
                if ( info && mon->mDATA.mAction.aSort > 0 && mon->mDATA.mAction.aSort != 12 && mon->mCheckValidState )
                {
                    if ( info->mType <= 3 && info->mSpecialType <= 1 )
                    {
                        tMonPosition[0] = mon->mDATA.mAction.aLocation[0];
                        tMonPosition[1] = mon->mDATA.mAction.aLocation[1];
                        tMonPosition[2] = mon->mDATA.mAction.aLocation[2];
                        tCharPosition[0] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0];
                        tCharPosition[1] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1];
                        tCharPosition[2] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2];
                        tSpeed = mFACTOR->GetRunSpeed();
                        mGDATA->mZONE.mRANGE1.Path( tCharPosition, tMonPosition, tSpeed, 0.033f, tReturnPosition );
                        if ( tReturnPosition[0] == tMonPosition[0] && tReturnPosition[2] == tMonPosition[2] )
                            return mNearMonster[i].mIndex;
                    }
                }
                SetTargetUnvalid0();
            }
        }
    }
    return -1;
}

void CInnerAuto::SetTargetUnvalid0( void )
{
    int i;

    for ( i = 0; i < MAX_NEAR_MONSTER; i++ )
    {
        if ( mNearMonster[i].mIndex == mTargetObjIndex )
        {
            mNearMonster[i].bSomeValid = 0;
            mNearMonster[i].fDistance = 0.0f;
            mNearMonster[i].mIndex = -1;
            mTargetObjIndex = -1;
            return;
        }
    }
}

void CInnerAuto::SwapMinDistenceMonster( int a2, float a3, int a4 )
{
    int i;

    for ( i = 0; i < mMaxNearMonster; i++ )
    {
        if ( a3 < mNearMonster[i].fDistance )
        {
            mNearMonster[i].mIndex = a2;
            mNearMonster[i].fDistance = a3;
            mNearMonster[i].bSomeValid = a4;
            a2 = mNearMonster[i].mIndex;
            a3 = mNearMonster[i].fDistance;
            a4 = mNearMonster[i].bSomeValid;
        }
    }
    if ( mMaxNearMonster < MAX_NEAR_MONSTER )
    {
        mNearMonster[mMaxNearMonster].mIndex = a2;
        mNearMonster[mMaxNearMonster].fDistance = a3;
        mNearMonster[mMaxNearMonster].bSomeValid = a4;
        mMaxNearMonster++;
    }
}

float CInnerAuto::GetDiatenceFromMonster( float tCoord[3] )
{
    return sqrtf( 
        powf((tCoord[0] - mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0]), 2) + 
        powf((tCoord[1] - mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1]), 2) + 
        powf((tCoord[2] - mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2]), 2) 
    );
}

void CInnerAuto::ClearMonster( void )
{
    MONSTER_DISTANCE n[MAX_NEAR_MONSTER] = {0};

    if ( !GetIsTargetValid0(mTargetObjIndex) )
        SetTargetUnvalid0();
    mMaxNearMonster = 0;
    for ( int i = 0; i < MAX_NEAR_MONSTER; i++ )
    {
        n[i].mIndex = -1;
        n[i].fDistance = 0.0f;
        n[i].bSomeValid = 0;
    }
    CopyMemory( mNearMonster, n, sizeof(mNearMonster) );
}

BOOL CInnerAuto::GetIsTargetValid0( int mIndex )
{
    if ( mMaxNearMonster >= MAX_NEAR_MONSTER )
        return 0;
    for ( int i = 0; i < mMaxNearMonster; i++ )
    {
        if ( mNearMonster[i].bSomeValid && mNearMonster[i].mIndex == mIndex )
            return 1;
    }
    return 0;
}

BOOL CInnerAuto::GetNearMonster( void )
{
    float tCoord[3] = {0};
    int i;
    int mon_num;
    float tDistance;
    int v8;
    MONSTER_INFO *v9;
    MONSTER_OBJECT* mon;

    mon_num = 0;
    tDistance = (float)mFACTOR->GetAttackRadius( mMYINFO->mUseAvatar.aAutoHunt.attack_type[1][0] );
    for ( i = 0; i < mMaxNearMonster; i++ )
    {
        v8 = mNearMonster[i].mIndex;
        if( v8 < 0 )
            continue;
        mon = &mPLAY->mMONSTER_OBJECT[v8];
        v9 = mMONSTER->Search( mon->mDATA.mIndex );
        if( !v9 )
        {
            SetTargetUnvalid(v8);
            continue;
        }
        if (
            mon->mCheckValidState && 
            mon->mDATA.mAction.aSort && 
            mon->mDATA.mAction.aSort != 12 && 
            v9->mType <= 3 && v9->mSpecialType <= 1 
            )
        {
            tCoord[0] = mPLAY->mMONSTER_OBJECT[v8].mDATA.mAction.aLocation[0];
            tCoord[1] = mPLAY->mMONSTER_OBJECT[v8].mDATA.mAction.aLocation[1];
            tCoord[2] = mPLAY->mMONSTER_OBJECT[v8].mDATA.mAction.aLocation[2];
            if ( GetDiatenceFromMonster(tCoord) <= ( tDistance + mPLAY->mMONSTER_OBJECT[v8].mRadiusForSize ) )
                mon_num++;
            if ( mon_num >= mMYINFO->mUseAvatar.aAutoHunt.mon_num )
                return 1;
        }
        else
        {
            SetTargetUnvalid(v8);
        }
    }
    return 0;
}

void CInnerAuto::SetTargetUnvalid( int mIndex )
{
    int i;

    for ( i = 0; i < MAX_NEAR_MONSTER; i++ )
    {
        if ( mNearMonster[i].mIndex == mIndex )
        {
            mNearMonster[i].bSomeValid = 0;
            mNearMonster[i].fDistance = 0.0f;
            mNearMonster[i].mIndex = -1;
            mTargetObjIndex = -1;
            return;
        }
    }
}

int CInnerAuto::GetItemIndex( void )
{
    int v1;
    int v2;
    int j;
    int i;
    int v5;
    float v6;
    float v7;
    float v8;

    v5 = -1;
    for ( i = 0; i < mPLAY->MAX_ITEM_OBJECT; ++i )
    {
        if ( mPLAY->mITEM_OBJECT[i].mCheckValidState && mPLAY->mITEM_OBJECT[i].CheckPossibleGetItem() && mPLAY->mITEM_OBJECT[i].mITEM_INFO->iSort == 1)
        {
            if ( mPLAY->mITEM_OBJECT[i].mDATA.iQuantity + mMYINFO->mUseAvatar.aMoney > MAX_NUMBER_SIZE )
            {
                v5 = -1;
                break;
            }
            if ( mMYINFO->mUseAvatar.aAutoHunt.hunt_type != 1 )
            {
                v5 = i;
                break;
            }
            v6 = GetDiatenceFromMonster(mPLAY->mITEM_OBJECT[i].mDATA.iLocation);
            if ( v6 < 50.0f )
            {
                v5 = i;
                break;
            }
        }
    }
    if ( v5 == -1 )
    {
        for ( j = 0; j < mPLAY->MAX_ITEM_OBJECT; ++j )
        {
            if ( mPLAY->mITEM_OBJECT[j].mCheckValidState && mPLAY->mITEM_OBJECT[j].CheckPossibleGetItem() )
            {
                if ( IsPriorityObtainItem(mPLAY->mITEM_OBJECT[j].mITEM_INFO->iName) )
                {
                    if ( mMYINFO->mUseAvatar.aAutoHunt.hunt_type != 1 )
                        return j;
                    v7 = GetDiatenceFromMonster(mPLAY->mITEM_OBJECT[j].mDATA.iLocation);
                    if ( v7 < 50.0f )
                        return j;
                }
                else
                {
                    v1 = mPLAY->mITEM_OBJECT[j].mITEM_INFO->iType;
                    switch ( v1 )
                    {
                        case 1:
                            v2 = 1;
                            break;
                        case 2:
                            v2 = 2;
                            break;
                        case 3:
                            v2 = 4;
                            break;
                        case 4:
                            v2 = 8;
                            break;
                        default:
                            v2 = 0;
                            break;
                    }
                    if ( !v2 )
                        return -1;
                    if ( (mMYINFO->mUseAvatar.aAutoHunt.item_type & v2) == v2 && !IsPriorityLoseItem(mPLAY->mITEM_OBJECT[j].mITEM_INFO->iName) )
                    {
                        if ( mMYINFO->mUseAvatar.aAutoHunt.hunt_type != 1 )
                            return j;
                        v8 = GetDiatenceFromMonster(mPLAY->mITEM_OBJECT[j].mDATA.iLocation);
                        if ( v8 < 50.0f )
                            return j;
                    }
                }
            }
        }
    }
    return v5;
}

void CInnerAuto::DrawSkillPosition( void )
{
    int i; 
    int v3;
    SKILL_INFO *v4;
    SKILL_INFO *v5;
    SKILL_INFO *v6;
    int v7;

    if ( !mActive )
        return;
    mMYINFO->AdjustScreenCoord(3420, 270, 182, &uX, &uY);
    if ( !mIsAutoState )
    {
        for ( i = 0; ; ++i )
        {
            if ( i >= 8 )
                return;
            v3 = 93 * (i / 4) + 149;
            v7 = ((i & 3) << 6) + 23;
            if ( mMYINFO->mUseAvatar.aAutoHunt.buff_store[i][0] )
            {
                v4 = mSKILL->Search(mMYINFO->mUseAvatar.aAutoHunt.buff_store[i][0]);
                if ( !v4 )
                    continue;
                GIMAGE2D::Display(&mGDATA->mUI_ICON[(v4->sDataNumber2D - 1)], uX + v7, uY + v3);
            }
            if ( mMYINFO->mUseAvatar.aAutoBuffTime <= 0 && i > 1 )
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3436], uX + v7, uY + v3);
        }
    }
    if ( mIsAutoState == 1 )
    {
        if ( mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][0] )
        {
            v5 = mSKILL->Search(mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][0]);
            if ( !v5 )
                return;
            GIMAGE2D::Display(&mGDATA->mUI_ICON[(v5->sDataNumber2D + 1)], uX + 44, uY + 164);
        }
        if ( mMYINFO->mUseAvatar.aAutoHunt.attack_type[1][0] )
        {
            v6 = mSKILL->Search(mMYINFO->mUseAvatar.aAutoHunt.attack_type[1][0]);
            if ( v6 )
                GIMAGE2D::Display(&mGDATA->mUI_ICON[(v6->sDataNumber2D + 1)], uX + 74, uY + 164);
        }
    }
}

void CInnerAuto::DrawForBuff( int mX, int mY )
{
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3420], uX, uY);
    DrawSkillPosition();
}

void CInnerAuto::DrawForHunt( int mX, int mY )
{
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3421], uX, uY);
    if ( mMYINFO->mUseAvatar.aAutoHunt.hunt_type )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[713], uX + 100, uY + 117);
    else
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[713], uX + 225, uY + 117);

    if ( mMYINFO->mUseAvatar.aAutoHunt.mon_num && mMYINFO->mUseAvatar.aAutoHunt.mon_num < 6 )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[mMYINFO->mUseAvatar.aAutoHunt.mon_num + 782], uX + 12 * (mMYINFO->mUseAvatar.aAutoHunt.mon_num - 1) + 173, uY + 170);

    if ( bIsClick[3] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[782], uX + 156, uY + 169);
    else if ( bIsClick[4] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[788], uX + 235, uY + 169);

    if ( (mMYINFO->mUseAvatar.aAutoHunt.item_type & 1) != 0 )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[713], uX + 128, uY + 232);
    if ( (mMYINFO->mUseAvatar.aAutoHunt.item_type & 2) != 0 )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[713], uX + 163, uY + 232);

    if ( (mMYINFO->mUseAvatar.aAutoHunt.item_type & 4) != 0 )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[713], uX + 198, uY + 232);
    if ( (mMYINFO->mUseAvatar.aAutoHunt.item_type & 8) != 0 )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[713], uX + 233, uY + 232);

    if ( mMYINFO->mUseAvatar.aAutoHunt.inven_cmd )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[713], uX + 205, uY + 257);
    else
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[713], uX + 131, uY + 257);

    GIMAGE2D::Display(&mGDATA->mUI_MAIN[713], uX + 205, uY + 282);
    if ( mMYINFO->mUseAvatar.aAutoHunt.animal_prey_cmd )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[713], uX + 131, uY + 307);
    else
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[713], uX + 205, uY + 307);

    if ( mMYINFO->mUseAvatar.aAutoHunt.animal_food_cmd )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[713], uX + 131, uY + 332);
    else
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[713], uX + 205, uY + 332);
    DrawSkillPosition();
}

void CInnerAuto::DrawForItemList( int mX, int mY )
{
    int v3, v4, v5, v6, v7, v8;
    int v13, v14, v15, v16, v18, v19;
    char tString[1000];
    int i;

    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3422], uX, uY);
    GetWindowTextA( mEDITBOX->mDATA[19], tString, 1000 );
    v15 = uY + 282;
    v3 = uX + 139;
    v4 = mUTIL->ReturnStringLength(tString);
    mUTIL->DrawFont2D(tString, v3 - v4 / 2, v15, 1);
    if ( mEDITBOX->mDataIndex == 20 )
    {
        v19 = uY + 282;
        v5 = uX;
        v6 = mUTIL->ReturnStringLength(tString);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], v5 + v6 / 2 + 139, v19);
    }
    sprintf(tString, "%d / %d", unk75, 8);
    v16 = uY + 326;
    v7 = uX + 139;
    v8 = mUTIL->ReturnStringLength(tString);
    mUTIL->DrawFont2D(tString, v7 - v8 / 2, v16, 1);
    if ( mItemSetupTab == 0 || mItemSetupTab == 1 )
    {
        //mItemSetupTab == 0 stdObtianItem
        //mItemSetupTab == 1 stdLoseItem
        //std::list<std::tString>::iterator itBegin;
        //std::list<std::tString>::iterator itEnd;
        //char** itList;
        //if ( mItemSetupTab == 0 )
        //{
        //    //itBegin = stdObtianItem.begin();
        //    //itEnd = stdObtianItem.end();
        //}
        //else
        //{
        //    //itBegin = stdLoseItem.begin();
        //    //itEnd = stdLoseItem.end();
        //}
        //int iCount = 0;
        //i = 0;
        //while ( itBegin != itEnd )
        //{
        //    int chk = i / 6 == unk75 - 1;
        //    if ( i / 6 == unk75 - 1 )
        //    {
        //        itList[iCount] = (char*)(itBegin)->c_str();
        //        iCount++;
        //        if( iCount == 6 )
        //        {
        //            break;
        //        }
        //    }
        //    i++;
        //    ++itBegin;
        //}

        int iPage, iSlot;
        for ( i = 0; i < 6; i++ )
        {
            iPage = unk75 - 1;
            //if ( i / 6 == iPage )
            {
                ZeroMemory( tString, MAX_ITEM_NAME_LENGTH );

                iSlot = (iPage * 6) + i;
                #ifndef CINNTERAUTO_STD
                if ( mItemSetupTab == 0 )
                    strcpy( tString, (const char*)mObtianItem[iSlot] );
                else
                    strcpy( tString, (const char*)mLostItem[iSlot] );
                #else
                if ( mItemSetupTab == 0 )
                    strcpy( tString, cstdObtianItem.at(iSlot).c_str() );
                else
                    strcpy( tString, cstdLoseItem.at(iSlot).c_str() );
                #endif
                v18 = uY + 24 * (i % 6) + 139;
                v13 = uX + 139;
                v14 = mUTIL->ReturnStringLength(tString);
                mUTIL->DrawFont2D(tString, v13 - v14 / 2, v18, 1);
            }
        }
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3476], uX + 74, uY + 303, mX, mY) )
    {
        if ( bIsClick[5] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3477], uX + 74, uY + 303);
        else
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3476], uX + 74, uY + 303);
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3478], uX + 144, uY + 303, mX, mY) )
    {
        if ( bIsClick[6] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3479], uX + 144, uY + 303);
        else
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3478], uX + 144, uY + 303);
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3484], uX + 26, uY + 103, mX, mY) )
    {
        if ( !bIsClick[7] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3484], uX + 26, uY + 103);
            goto LABEL_45;
        }
    }
    else if ( mItemSetupTab )
    {
        goto LABEL_45;
    }
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3485], uX + 26, uY + 103);
LABEL_45:
    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3486], uX + 153, uY + 103, mX, mY) )
    {
        if ( mItemSetupTab != 1 )
            goto LABEL_51;
LABEL_50:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3487], uX + 153, uY + 103);
        goto LABEL_51;
    }
    if ( bIsClick[8] )
        goto LABEL_50;
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3486], uX + 153, uY + 103);
LABEL_51:
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[782], uX + 78, uY + 325, mX, mY) && bIsClick[9] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[782], uX + 78, uY + 325);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[788], uX + 197, uY + 325, mX, mY) )
    {
        if ( bIsClick[10] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[788], uX + 197, uY + 325);
    }
}

BOOL CInnerAuto::LbuttonDownForBuff( int mX, int mY )
{
    BOOL result;

    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3426], uX + 14, uY + 365, mX, mY) )
    {
        bIsClick[0] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3428], uX + 103, uY + 365, mX, mY) )
    {
        bIsClick[1] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3430], uX + 192, uY + 365, mX, mY) )
    {
        bIsClick[2] = 1;
        result = 1;
    }
    else
    {
        result = 0;
    }
    return result;
}

BOOL CInnerAuto::LbuttonDownForHunt( int mX, int mY )
{
    BOOL result;
    int i;

    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3426], uX + 14, uY + 365, mX, mY) )
    {
        if ( mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 )
        {
            mBASICUI->Insert1(120);
        }
        else
        {
            bIsClick[0] = 1;
        }
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3428], uX + 103, uY + 365, mX, mY) )
    {
        bIsClick[1] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3430], uX + 192, uY + 365, mX, mY) )
    {
        bIsClick[2] = 1;
        result = 1;
    }
    else if ( mMYINFO->mUseAvatar.aAutoState == 1 )
    {
        mBASICUI->Insert1(1905);
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[782], uX + 156, uY + 169, mX, mY) )
    {
        bIsClick[3] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[788], uX + 235, uY + 169, mX, mY) )
    {
        bIsClick[4] = 1;
        result = 1;
    }
    else
    {
        for ( i = 1; i < 6; ++i )
        {
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[i + 782], uX + 12 * (i - 1) + 173, uY + 177, mX, mY) )
            {
                mMYINFO->mUseAvatar.aAutoHunt.mon_num = i;
                break;
            }
        }
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[713], uX + 100, uY + 117, mX, mY) )
        {
            mMYINFO->mUseAvatar.aAutoHunt.hunt_type = 1;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[713], uX + 225, uY + 117, mX, mY) )
        {
            mMYINFO->mUseAvatar.aAutoHunt.hunt_type = 0;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[713], uX + 128, uY + 232, mX, mY) )
        {
            if ( (mMYINFO->mUseAvatar.aAutoHunt.item_type & 1) != 0 )
                mMYINFO->mUseAvatar.aAutoHunt.item_type ^= 1;
            else
                mMYINFO->mUseAvatar.aAutoHunt.item_type |= 1;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[713], uX + 163, uY + 232, mX, mY) )
        {
            if ( (mMYINFO->mUseAvatar.aAutoHunt.item_type & 2) != 0 )
                mMYINFO->mUseAvatar.aAutoHunt.item_type ^= 2;
            else
                mMYINFO->mUseAvatar.aAutoHunt.item_type |= 2;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[713], uX + 198, uY + 232, mX, mY) )
        {
            if ( (mMYINFO->mUseAvatar.aAutoHunt.item_type & 4) != 0 )
                mMYINFO->mUseAvatar.aAutoHunt.item_type ^= 4;
            else
                mMYINFO->mUseAvatar.aAutoHunt.item_type |= 4;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[713], uX + 233, uY + 232, mX, mY) )
        {
            if ( (mMYINFO->mUseAvatar.aAutoHunt.item_type & 8) != 0 )
                mMYINFO->mUseAvatar.aAutoHunt.item_type ^= 8;
            else
                mMYINFO->mUseAvatar.aAutoHunt.item_type |= 8;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[713], uX + 131, uY + 257, mX, mY) )
        {
            mMYINFO->mUseAvatar.aAutoHunt.inven_cmd = 0;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[713], uX + 205, uY + 257, mX, mY) )
        {
            mMYINFO->mUseAvatar.aAutoHunt.inven_cmd = 1;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[713], uX + 131, uY + 307, mX, mY) )
        {
            mMYINFO->mUseAvatar.aAutoHunt.animal_prey_cmd = 1;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[713], uX + 205, uY + 307, mX, mY) )
        {
            mMYINFO->mUseAvatar.aAutoHunt.animal_prey_cmd = 0;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[713], uX + 131, uY + 332, mX, mY) )
        {
            mMYINFO->mUseAvatar.aAutoHunt.animal_food_cmd = 1;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[713], uX + 205, uY + 332, mX, mY) )
        {
            mMYINFO->mUseAvatar.aAutoHunt.animal_food_cmd = 0;
        }
        mMYINFO->mUseAvatar.aAutoHunt.death_cmd = 1;
       mTRANSFER->T_AUTO_CONFIG_SEND(mMYINFO->mUseAvatar.aAutoState);
        result = 1;
    }
    return result;
}

BOOL CInnerAuto::LbuttonDownForItemList( int mX, int mY )
{
    BOOL result = 1;

    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3426], uX + 14, uY + 365, mX, mY) )
    {
        bIsClick[0] = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3428], uX + 103, uY + 365, mX, mY) )
    {
        bIsClick[1] = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3430], uX + 192, uY + 365, mX, mY) )
    {
        bIsClick[2] = 1;
    }
    else if ( mX <= mEDITBOX->mEditBoxInfo[19][0] || mX >= mEDITBOX->mEditBoxInfo[19][2] || mY <= mEDITBOX->mEditBoxInfo[19][1] || mY >= mEDITBOX->mEditBoxInfo[19][3] )
    {
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3476], uX + 74, uY + 303, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[5] = 1;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3478], uX + 144, uY + 303, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[6] = 1;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3484], uX + 26, uY + 103, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[7] = 1;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3486], uX + 153, uY + 103, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[8] = 1;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[782], uX + 78, uY + 325, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[9] = 1;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[788], uX + 197, uY + 325, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[10] = 1;
        }
        else
        {
            result = 0;
        }
    }
    else
    {
        mEDITBOX->Set(20);
    }
    return result;
}

BOOL CInnerAuto::LbuttonUpForBuff( int mX, int mY )
{
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3426], uX + 14, uY + 365, mX, mY) )
        {
            if (CheckIsBegin())
            {
                if (CheckPotion())
                {
                    mMYINFO->mHotKeyIndex = -1;
                    if (!mMYINFO->mUseAvatar.aAutoState)
                    {
                        mMYINFO->mUseAvatar.aAutoState = 1;
                       mTRANSFER->T_AUTO_CONFIG_SEND(1);
                        mSKILLUI->Off();
                        mActive = FALSE;
                        if (mEDITBOX->mDataIndex == 20)
                            mEDITBOX->Set(0);
                        mBASICUI->Insert1(1907);
                        mChangeZone = FALSE;
                    }
                }
                else
                {
                    mBASICUI->Insert1(1792);
                }
            }
            else
            {
                mBASICUI->Insert1(1790);
            }
        }
        return 1;
    }
    if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3428], uX + 103, uY + 365, mX, mY) )
        {
            mMYINFO->mUseAvatar.aAutoState = 0;
           mTRANSFER->T_AUTO_CONFIG_SEND(0);
            ClearMonster();
            mBASICUI->Insert1(1908);
        }
        return 1;
    }
    if ( bIsClick[2] )
    {
        bIsClick[2] = 0;
        if ( GIMAGE2D::CheckIn( &mGDATA->mUI_MAIN[3430], uX + 192, uY + 365, mX, mY ) )
        {
            mSKILLUI->Off();
            mActive = 0;
            if ( mEDITBOX->mDataIndex == 20 )
                mEDITBOX->Set(0);
        }
        return 1;
    }
    return 0;
}

BOOL CInnerAuto::LbuttonUpForHunt( int mX, int mY )
{
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3426], uX + 14, uY + 365, mX, mY) )
        {
            if (CheckIsBegin())
            {
                if (CheckPotion())
                {
                    mMYINFO->mHotKeyIndex = -1;
                    if (!mMYINFO->mUseAvatar.aAutoState)
                    {
                        mMYINFO->mUseAvatar.aAutoState = 1;
                       mTRANSFER->T_AUTO_CONFIG_SEND(1);
                        mSKILLUI->Off();
                        mActive = FALSE;
                        mChangeZone = FALSE;
                        if (mEDITBOX->mDataIndex == 20)
                            mEDITBOX->Set(0);
                        mBASICUI->Insert1(1907);
                    }
                }
                else
                {
                    mBASICUI->Insert1(1792);
                }
            }
            else
            {
                mBASICUI->Insert1(1790);
            }
        }
        return 1;
    }
    if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3428], uX + 103, uY + 365, mX, mY) )
        {
            mMYINFO->mUseAvatar.aAutoState = 0;
           mTRANSFER->T_AUTO_CONFIG_SEND(0);
            ClearMonster();
            mBASICUI->Insert1(1908);
        }
        return 1;
    }
    if ( bIsClick[2] )
    {
        bIsClick[2] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3430], uX + 192, uY + 365, mX, mY) )
        {
            mSKILLUI->Off();
            mActive = 0;
            if ( mEDITBOX->mDataIndex == 20 )
                mEDITBOX->Set(0);
        }
        return 1;
    }
    if ( bIsClick[3] )
    {
        bIsClick[3] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[782], uX + 156, uY + 169, mX, mY) )
        {
            if ( --mMYINFO->mUseAvatar.aAutoHunt.mon_num < 1 )
                mMYINFO->mUseAvatar.aAutoHunt.mon_num = 1;
        }
        return 1;
    }    
    if ( bIsClick[4] )
    {
        bIsClick[4] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[788], uX + 235, uY + 169, mX, mY) )
        {
            if ( ++mMYINFO->mUseAvatar.aAutoHunt.mon_num > 5 )
                mMYINFO->mUseAvatar.aAutoHunt.mon_num = 5;
        }
        return 1;
    }
    return 0;
}

BOOL CInnerAuto::LbuttonUpForItemList( int mX, int mY )
{
    char tString[1000];
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3426], uX + 14, uY + 365, mX, mY) )
        {
            if ( CheckIsBegin() )
            {
                if ( CheckPotion() )
                {
                    mMYINFO->mHotKeyIndex = -1;
                    if ( !mMYINFO->mUseAvatar.aAutoState )
                    {
                        mMYINFO->mUseAvatar.aAutoState = 1;
                       mTRANSFER->T_AUTO_CONFIG_SEND(1);
                        mSKILLUI->Off();
                        mActive = 0;
                        if ( mEDITBOX->mDataIndex == 20 )
                            mEDITBOX->Set(0);

                        mBASICUI->Insert1(mMESSAGE->Return(1907));
                        mChangeZone = 0;
                    }
                }
                else
                {
                    mBASICUI->Insert1(mMESSAGE->Return(1792));
                }
            }
            else
            {
                mBASICUI->Insert1(mMESSAGE->Return(1790));
            }
            return 1;
        }
    }
    if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3428], uX + 103, uY + 365, mX, mY) )
        {
            mMYINFO->mUseAvatar.aAutoState = 0;
           mTRANSFER->T_AUTO_CONFIG_SEND(0);
            ClearMonster();
            mBASICUI->Insert1(mMESSAGE->Return(1908));
            return 1;
        }
    }
    if ( bIsClick[2] )
    {
        bIsClick[2] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3430], uX + 192, uY + 365, mX, mY) )
        {
            mSKILLUI->Off();
            mActive = 0;
            if ( mEDITBOX->mDataIndex == 20 )
                mEDITBOX->Set(0);
            return 1;
        }
    }
    if ( bIsClick[7] )
    {
        bIsClick[7] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3484], uX + 26, uY + 103, mX, mY) )
            mItemSetupTab = 0;
        return 1;
    }
    if ( bIsClick[8] )
    {
        bIsClick[8] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3486], uX + 153, uY + 103, mX, mY) )
            mItemSetupTab = 1;
        return 1;
    }
    if ( bIsClick[9] )
    {
        bIsClick[9] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[782], uX + 78, uY + 325, mX, mY) )
            return 1;
        if ( unk75 >= 2 )
            --unk75;
        else
            unk75 = 1;
        return 1;
    }
    if ( !bIsClick[10] )
    {
        if ( mMYINFO->mUseAvatar.aAutoState == 1 )
        {
            mBASICUI->Insert1(mMESSAGE->Return(1905));
            bIsClick[5] = 0;
            bIsClick[6] = 0;
            return 1;
        }
        if ( bIsClick[5] )
        {
            bIsClick[5] = 0;
            if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3476], uX + 74, uY + 303, mX, mY) )
                return 1;
            if ( !GetWindowTextA(mEDITBOX->mDATA[19], tString, 25) )
            {
                mBASICUI->Insert1(mMESSAGE->Return(1949));
                return 1;
            }
            if ( !mITEM->IsItemExist(tString) )
            {
                mBASICUI->Insert1(mMESSAGE->Return(1948));
                return 0;
            }
            if ( IsItemListExist(tString) )
            {
                mBASICUI->Insert1(mMESSAGE->Return(1947));
                return 0;
            }
            if ( mItemSetupTab == 0 || mItemSetupTab == 1 )
            {
                int tAdd = MAX_AUTO_ITEM_LIST;
                if ( mItemSetupTab == 0 )
                {
                    if( !IsPriorityObtainItem(tString) && !IsPriorityLoseItem(tString) )
                    {
                        for ( tAdd = 0; tAdd < MAX_AUTO_ITEM_LIST; tAdd++ )
                        {
                            #ifndef CINNTERAUTO_STD
                            if ( strcmp( mObtianItem[tAdd], "" ) == 0 )
                            {
                                FillItemList( mObtianItem[tAdd] );
                                strcpy( mObtianItem[tAdd], tString );
                                SaveObtainItemList();
                                break;
                            }
                            #else
                            if ( strcmp( cstdObtianItem.at(tAdd).c_str(), "" ) == 0 )
                            {
                                SetItemList(cstdObtianItem, tAdd, tString);
                                SaveObtainItemList();
                                break;
                            }
                            #endif
                        }
                    }
                    else mBASICUI->Insert1(mMESSAGE->Return(1947));
                }
                else
                {
                    if( !IsPriorityObtainItem(tString) && !IsPriorityLoseItem(tString) )
                    {
                        for ( tAdd = 0; tAdd < MAX_AUTO_ITEM_LIST; tAdd++ )
                        {
                            #ifndef CINNTERAUTO_STD
                            if ( strcmp( mLostItem[tAdd], "" ) == 0 )
                            {
                                FillItemList( mLostItem[tAdd] );
                                strcpy( mLostItem[tAdd], tString );
                                SaveLoseItemList();
                                break;
                            }
                            #else
                            if ( strcmp( cstdLoseItem.at(tAdd).c_str(), "" ) == 0 )
                            {
                                SetItemList(cstdLoseItem, tAdd, tString);
                                SaveLoseItemList();
                                break;
                            }
                            #endif
                        }
                    }
                    else mBASICUI->Insert1(mMESSAGE->Return(1947));
                }
                if ( tAdd == MAX_AUTO_ITEM_LIST)
                {
                    mBASICUI->Insert1(mMESSAGE->Return(1980));
                }
                SetWindowTextA( mEDITBOX->mDATA[19], aEmptyChar );
                return 1;
            }
        }
        if ( !bIsClick[6] )
            return 0;
        bIsClick[6] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3478], uX + 144, uY + 303, mX, mY) )
            return 1;
        if ( !GetWindowTextA(mEDITBOX->mDATA[19], tString, 25) )
        {
            mBASICUI->Insert1(mMESSAGE->Return(1950));
            return 1;
        }
        if ( !mITEM->IsItemExist(tString) )
        {
            mBASICUI->Insert1(mMESSAGE->Return(1948));
            return 0;
        }
        if ( mItemSetupTab == 0 || mItemSetupTab == 1 )
        {
            int tAdd = 0;
            if ( mItemSetupTab == 0 )
            {
                //Delete Obtian Item
                if ( IsPriorityObtainItem(tString) )
                {
                    for ( tAdd = 0; tAdd < MAX_AUTO_ITEM_LIST; tAdd++ )
                    {
                        #ifndef CINNTERAUTO_STD
                        if ( strcmp( mObtianItem[tAdd], tString ) == 0 )
                        {
                            FillItemList( mObtianItem[tAdd] );
                            mObtianItem[tAdd][0] = '\0';
                            SaveObtainItemList();
                            SetWindowTextA( mEDITBOX->mDATA[19], aEmptyChar );
                            return 1;
                        }
                        #else
                        if ( strcmp( cstdObtianItem.at(tAdd).c_str(), tString ) == 0 )
                        {
                            FillItemList( cstdObtianItem, tAdd );
                            SaveObtainItemList();
                            SetWindowTextA( mEDITBOX->mDATA[19], aEmptyChar );
                            return 1;
                        }
                        #endif
                    }
                }
            }
            else
            {
                //Delete Lose Item
                if ( IsPriorityLoseItem(tString) )
                {
                    for ( tAdd = 0; tAdd < MAX_AUTO_ITEM_LIST; tAdd++ )
                    {
                        #ifndef CINNTERAUTO_STD
                        if ( strcmp( mLostItem[tAdd], tString ) == 0 )
                        {
                            FillItemList( mLostItem[tAdd] );
                            mLostItem[tAdd][0] = '\0';
                            SaveLoseItemList();
                            SetWindowTextA( mEDITBOX->mDATA[19], aEmptyChar );
                            return 1;
                        }
                        #else
                        if ( strcmp( cstdLoseItem.at(tAdd).c_str(), tString ) == 0 )
                        {
                            FillItemList( cstdLoseItem, tAdd );
                            SaveLoseItemList();
                            SetWindowTextA( mEDITBOX->mDATA[19], aEmptyChar );
                            return 1;
                        }
                        #endif
                    }
                }
            }
        }
        mBASICUI->Insert1(mMESSAGE->Return(1981));
        SetWindowTextA(mEDITBOX->mDATA[19], aEmptyChar);
        return 1;
    }
    bIsClick[10] = 0;
    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[788], uX + 197, uY + 325, mX, mY) )
        return 1;
    if ( ++unk75 > 8 )
        unk75 = 8;
    return 1;
}

BOOL CInnerAuto::IsAttackSkill( int tSort, int s )
{
    BOOL result;

    if ( tSort )
        result = GetWeponKind(0) && (s == 10 || s == 112) 
        || GetWeponKind(1) && (s == 14 || s == 113) 
        || GetWeponKind(2) && (s == 18 || s == 114) 
        || GetWeponKind(3) && (s == 29 || s == 115) 
        || GetWeponKind(4) && (s == 33 || s == 116) 
        || GetWeponKind(5) && (s == 37 || s == 117) 
        || GetWeponKind(6) && (s == 48 || s == 118) 
        || GetWeponKind(7) && (s == 52 || s == 119) 
        || GetWeponKind(8) && (s == 56 || s == 120);
    else
        result = GetWeponKind(0) && (s == 8 || s == 9 || s == 58 || s == 59 || s == 85 || s == 86 || s == 121 || s == 122)
              || GetWeponKind(1) && (s == 12 || s == 13 || s == 60 || s == 61 || s == 87 || s == 88 || s == 123 || s == 124)
              || GetWeponKind(2) && (s == 16 || s == 17 || s == 62 || s == 63 || s == 89 || s == 90 || s == 125 || s == 126)
              || GetWeponKind(3) && (s == 27 || s == 28 || s == 64 || s == 65 || s == 91 || s == 92 || s == 127 || s == 128)
              || GetWeponKind(4) && (s == 31 || s == 32 || s == 66 || s == 67 || s == 93 || s == 94 || s == 129 || s == 130)
              || GetWeponKind(5) && (s == 35 || s == 36 || s == 68 || s == 69 || s == 95 || s == 96 || s == 131 || s == 132)
              || GetWeponKind(6) && (s == 46 || s == 47 || s == 70 || s == 71 || s == 97 || s == 98 || s == 133 || s == 134)
              || GetWeponKind(7) && (s == 50 || s == 51 || s == 72 || s == 73 || s == 99 || s == 100 || s == 135 || s == 136)
              || GetWeponKind(8) && (s == 54 || s == 55 || s == 74 || s == 75 || s == 101 || s == 102 || s == 137 || s == 138);
    return result;
}

BOOL CInnerAuto::IsBuffSkill( int tSort, int s )
{
    BOOL result;

    switch ( tSort )
    {
        case 0:
        case 1:
            result = GetTribeKind(0) && s == 7 || GetTribeKind(1) && s == 26 || GetTribeKind(2) && s == 45 || GetWeponKind(0) && s == 11 || GetWeponKind(1) && s == 15 || GetWeponKind(2) && s == 19 || GetWeponKind(3) && s == 30 || GetWeponKind(4) && s == 34 || GetWeponKind(5) && s == 38 || GetWeponKind(6) && s == 49 || GetWeponKind(7) && s == 53 || GetWeponKind(8) && s == 57;
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            result = s == 82 || s == 83 || s == 84 || s == 103 || s == 104 || s == 105;
            break;
        default:
            result = 0;
            break;
    }
    return result;
}

BOOL CInnerAuto::GetWeponAttackKind( int tWeaponKind )
{
    ITEM_INFO *tITEM_INFO;

    tITEM_INFO = mITEM->Search( mMYINFO->mUseAvatar.aEquip[EWEAPON][0] );
    if( !tITEM_INFO ) return 0;
    if ( tWeaponKind )
    {
        if ( tWeaponKind == 1 )
        {
            if ( tITEM_INFO->iSort == 14 || tITEM_INFO->iSort == 17 || tITEM_INFO->iSort == 20 )
                return 1;
        }
        else if ( tWeaponKind == 2 && (tITEM_INFO->iSort == 15 || tITEM_INFO->iSort == 18 || tITEM_INFO->iSort == 21) )
        {
            return 1;
        }
    }
    else if ( tITEM_INFO->iSort == 13 || tITEM_INFO->iSort == 16 || tITEM_INFO->iSort == 19 )
    {
        return 1;
    }
    return 0;
}

BOOL CInnerAuto::GetWeponKind( int tWeaponKind )
{
    return tWeaponKind + 13 == mITEM->Search(mMYINFO->mUseAvatar.aEquip[EWEAPON][0])->iSort;
}

BOOL CInnerAuto::GetTribeKind( int tTribe )
{
    return mMYINFO->mUseAvatar.aTribe == tTribe || mMYINFO->mUseAvatar.aPreviousTribe == tTribe;
}

BOOL CInnerAuto::TakeItem( void )
{
    int tPage, tIndex;
    int tX, tY;
    int v7;
    DWORD tTickCount;

    v7 = GetItemIndex();
    if ( v7 != -1 )
    {
        tTickCount = GetTickCount();
        if ( tTickCount - dSkillTick < 50 )
            return 1;
        if (!mMAIN->CheckForInventory())
            return 1;
        if ( mPLAY->mITEM_OBJECT[v7].mITEM_INFO->iSort == 1 )
        {
            mMAIN->ProcessForGetItem1(mPLAY->mITEM_OBJECT[v7].mServerIndex, mPLAY->mITEM_OBJECT[v7].mUniqueNumber);
            return 1;
        }
        mINVENUI->PutInventory1( -1, -1, mPLAY->mITEM_OBJECT[v7].mDATA.iIndex, mPLAY->mITEM_OBJECT[v7].mDATA.iQuantity, &tPage, &tIndex, &tX, &tY, -1 );
        if ( tPage >= 0 )
        {
            mMAIN->ProcessForGetItem1(mPLAY->mITEM_OBJECT[v7].mServerIndex, mPLAY->mITEM_OBJECT[v7].mUniqueNumber);
            dSkillTick = tTickCount;
            return 1;
        }
        if ( mMYINFO->mUseAvatar.aAutoHunt.inven_cmd == 1 )
        {
            if ( mMYINFO->mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction() )
                return 1;
            mPLAY->ReturnToBonSungAuto(0);
        }
    }
    return 0;
}

BOOL CheckInHotkey( int* tHkPage, int* tHkSlot, int tItemId )
{
    int tPage = 0;
    int tIndex = 0;
    //BOOL bFound = FALSE;
    for ( tPage = 0; tPage < MAX_HOT_KEY_PAGE; tPage++ )
    {
        for ( tIndex = 0; tIndex < MAX_HOT_KEY_NUM; tIndex++ )
        {
            if ( mMYINFO->mUseAvatar.aHotKey[tPage][tIndex][2] == 3 && mMYINFO->mUseAvatar.aHotKey[tPage][tIndex][0] == tItemId && mMYINFO->mUseAvatar.aHotKey[tPage][tIndex][1] > 0 )
            {
                //bFound = TRUE;
                //break;
                *tHkPage = tPage;
                *tHkSlot = tIndex;
                return TRUE;
            }
        
        }
        //if( bFound ) break;
    }
    //*tHkPage = tPage;
    //*tHkSlot = tIndex;
    //return tPage < MAX_HOT_KEY_PAGE && tIndex < MAX_HOT_KEY_NUM;
    return FALSE;
}

BOOL CheckNotInInventory( int tItemId, int tMsgId )
{
    int i, j;
    int tMaxInvPage = 1;
    if ( mMYINFO->mUseAvatar.aInventoryDate > 0 )
        tMaxInvPage = 2;
    for ( i = 0; i < tMaxInvPage; i++ )
    {
        for ( j = 0; j < MAX_INVENTORY_SLOT_NUM; j++ )
        {
            if ( mMYINFO->mUseAvatar.aInventory[i][j][0] == tItemId )
                return 0;
        }
    }
    if ( i == tMaxInvPage && j == MAX_INVENTORY_SLOT_NUM )
    {
        mBASICUI->Insert1(tMsgId);
        mTRANSFER->T_AUTO_CONFIG_SEND( mMYINFO->mUseAvatar.aAutoState );
        return 1;
    }
    return 0;
}

BOOL BotUseHotKey( int tHkPage, int tHkSlot )
{
    if ( mMYINFO->mMoveZoneState )
        return 1;
    if ( mMYINFO->mCheckSendItemPacket )
        return 1;
    mMYINFO->mHotKeyPage = tHkPage;
    mMYINFO->mHotKeyIndex = tHkSlot;
    if (mTRANSFER->T_USE_HOTKEY_ITEM_SEND( tHkPage, tHkSlot ) )
    {
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
    }
    return 1;
}

//Pet Food
BOOL CInnerAuto::EatChunGongDan( void )
{
    int tHkPage, tHkSlot;
    ITEM_INFO* v5;

    v5 = mITEM->Search( mMYINFO->mUseAvatar.aEquip[8][0] );
    if ( !v5 || v5->iSort != 22 )
        return 0;
    if ( mMYINFO->mUseAvatar.aAutoHunt.animal_prey_cmd != 1 || mMYINFO->mUseAvatar.aEquip[8][0] <= 0 || mMYINFO->mUseAvatar.aEquip[8][1] >= 50 )
        return 0;

    if ( !CheckInHotkey( &tHkPage, &tHkSlot, 1001 ) )
    {
        if ( CheckNotInInventory( 1001, 1793 ) )
        {
            mMYINFO->mUseAvatar.aAutoHunt.animal_prey_cmd = 0;
        }
        return 0;
    }
    return BotUseHotKey( tHkPage, tHkSlot );
}

//Mount Food
BOOL CInnerAuto::EatChunWangDan( void )
{
    int tHkPage, tHkSlot;
    int tActivity;
    int tExp;

    tActivity = 0;
    tExp = 0;
    if ( mMYINFO->mUseAvatar.aAutoHunt.animal_food_cmd != 1 || mMYINFO->mUseAvatar.aAnimalIndex <= 9 || mMYINFO->mUseAvatar.aAnimalIndex >= 20 )
        return 0;
    mUTIL->GetAnimalExpActivity( mMYINFO->mUseAvatar.aAnimalExpActivity[mMYINFO->mUseAvatar.aAnimalIndex%10], &tActivity, &tExp );
    if ( tActivity > 50 )
        return 0;

    if ( !CheckInHotkey( &tHkPage, &tHkSlot, 563 ) )
    {
        if ( CheckNotInInventory( 563, 2185 ) )
        {
            mMYINFO->mUseAvatar.aAutoHunt.animal_food_cmd = 0;
        }
        return 0;
    }
    return BotUseHotKey( tHkPage, tHkSlot );
}

BOOL CInnerAuto::CheckPotion( void )
{
    BOOL bHPPill, bMPPill;
    int tHkPage, tHkIndex;
    int tPage, tIndex;
    int tMaxPage;

    tMaxPage = 1;
    bHPPill = FALSE;
    bMPPill = FALSE;
    for ( tHkPage = 0; tHkPage < MAX_HOT_KEY_PAGE; tHkPage++ )
    {
        for ( tHkIndex = 0; tHkIndex < MAX_HOT_KEY_NUM; tHkIndex++ )
        {
            if ( mMYINFO->mUseAvatar.aHotKey[tHkPage][tHkIndex][2] == 3 )
            {
                switch ( mMYINFO->mUseAvatar.aHotKey[tHkPage][tHkIndex][0] )
                {
                case 2:
                case 3:
                case 4:
                case 23:
                case 24:
                case 25:
                case 7007:
                    bHPPill = TRUE;
                    break;
                case 26:
                case 27:
                case 28:
                case 29:
                case 30:
                case 31:
                case 7008:
                    bMPPill = TRUE;
                    break;
                case 32:
                case 33:
                case 34:
                    bHPPill = TRUE;
                    bMPPill = TRUE;
                    break;
                }
                if ( bHPPill && bMPPill )
                {
                    return TRUE;
                }
            }
        }
    }

    if ( mMYINFO->mUseAvatar.aInventoryDate > 0 )
        tMaxPage = MAX_INVENTORY_PAGE_NUM;
    for ( tPage = 0; tPage < tMaxPage; tPage++ )
    {
        for ( tIndex = 0; tIndex < MAX_INVENTORY_SLOT_NUM; tIndex++ )
        {
            switch ( mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] )
            {
            case 2:
            case 3:
            case 4:
            case 23:
            case 24:
            case 25:
            case 7007:
                bHPPill = TRUE;
                break;
            case 26:
            case 27:
            case 28:
            case 29:
            case 30:
            case 31:
            case 7008:
                bMPPill = TRUE;
                break;
            case 32:
            case 33:
            case 34:
                bHPPill = TRUE;
                bMPPill = TRUE;
                break;
            }
            if ( bHPPill && bMPPill )
            {
                return TRUE;
            }
        }
    }
    return FALSE;
}

BOOL CInnerAuto::SetAvatarTarget( void )
{
    BOOL result;
    MONSTER_OBJECT* mon;
    DWORD tTickCount = GetTickCount();
    
    BOOL getTarget = GetIsTargetValid0(mTargetObjIndex);
    if ( tTickCount - dSearchTick <= 1000 || getTarget )
    {
        if ( getTarget || GetTargetMonster() >= 0 )
        {
            if ( mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame >= 0.0f && mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFrame < 1.0f )
            {
                mon = &mPLAY->mMONSTER_OBJECT[mTargetObjIndex];
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectSort = 5;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectIndex = mon->mIndex;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectUniqueNumber = mon->mUniqueNumber;

                mMYINFO->mSelectObjSort = 5;
                mMYINFO->mSelectObjIndex = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectIndex;
                mMYINFO->mSelectObjUniqueNumber = mon->mUniqueNumber;
            }
            result = 1;
        }
        else
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectSort = 5;
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectIndex = 0;
            mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectUniqueNumber = -1;

            mMYINFO->mSelectObjSort = 5;
            mMYINFO->mSelectObjIndex = 0;
            mMYINFO->mSelectObjUniqueNumber = -1;
            ClearMonster();
            result = 0;
        }
    }
    else
    {
        if ( SearchMonster() )
            dSearchTick = tTickCount;
        result = 0;
    }
    return result;
}

BOOL CInnerAuto::MoveNoTarget( void )
{
    BOOL result;
    DWORD tTickCount = GetTickCount();
    if ( mWantToMove )
    {
        mMYINFO->A002(aActTargetLocation, 0, -1, 0, 0, 0, 0);
        if ( aActTargetLocation[0] == mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0] && aActTargetLocation[2] == mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2] )
        {
            mWantToMove = FALSE;
            memset(aActTargetLocation, 0, sizeof(aActTargetLocation));
            bIsAction = 1;
            dActionTick = tTickCount;
        }
        result = 1;
    }
    else
    {
        if ( !mCurActionSort || mCurActionSort != mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort )
        {
            mCurActionSort = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort;
            dCurActionTick = tTickCount;
        }
        if ( tTickCount - mCurActionSortTick > 2000 )
        {
            if ( mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0] == aActLocation[0] && 
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2] == aActLocation[2] && 
                tTickCount - dCurActionTick > 3000 && 
                (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 2 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 1 && (!GetIsTargetValid() || !mMYINFO->mSelectObjIndex)) 
                )
            {
                if ( !SearchWall(aActTargetLocation) )
                {
                    ClearMonster();
                    return 1;
                }
                mWantToMove = TRUE;
            }
            aActLocation[0] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0];
            aActLocation[1] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1];
            aActLocation[2] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2];
            mCurActionSortTick = tTickCount;
        }
        result = 0;
    }
    return result;
}

BOOL CInnerAuto::GetIsTargetValid( void )
{
    if ( mMaxNearMonster >= MAX_NEAR_MONSTER )
        return 0;
    for ( int i = 0; i < mMaxNearMonster; i++ )
    {
        if ( mNearMonster[i].bSomeValid )
            return 1;
    }
    return 0;
}

BOOL CInnerAuto::IsAbleKey( int a1, int a2 )
{
    if ( !mMYINFO->mUseAvatar.aAutoState || mMYINFO->mUseAvatar.aAutoState == 1 && mMYINFO->mUseAvatar.aAutoTime < 1 && mMYINFO->mUseAvatar.aAutoTime2 < 1 )
        return 1;
    if ( !a2 )
        return 0;
    if ( a1 == 1 )
    {
        switch ( a2 )
        {
        case 2:
        case 3:
        case 4:
        case 5:
        case 59:
        case 60:
        case 61:
        case 62:
        case 63:
        case 64:
        case 65:
        case 66:
        case 67:
        case 68:
            return 0;
        default:
            return 1;
        }
    }
    else
    {
        switch ( a2 )
        {
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 16:
        case 17:
        case 18:
        case 19:
            return 0;
        default:
            return 1;
        }
    }
}

BOOL CInnerAuto::Init( void )
{
    DWORD tTickCount = GetTickCount();
    mMaxNearMonster = 0;
    mTargetObjIndex = -1;
    mIsAutoState = 0;
    uY = 0;
    uX = 0;
    mCurActionSort = 0;
    dSearchTick = tTickCount;
    mCurActionSortTick = tTickCount;
    dActionTick = tTickCount;
    dSkillTick = tTickCount;
    dCurActionTick = tTickCount;
    dPotionTIck = tTickCount;
    bIsAction = TRUE;
    mChangeZone = TRUE;
    bTakeItem = TRUE;
    mItemSetupTab = 0;
    unk75 = 1;
    ClearMonster();
    memset( aActLocation, 0, sizeof(aActLocation) );
    memset( aActTargetLocation, 0, sizeof(aActTargetLocation) );
    mWantToMove = FALSE;
    mMYINFO->mUseAvatar.aAutoHunt.mon_num = 3;
    mMYINFO->mUseAvatar.aAutoHunt.death_cmd = 1;
    if ( !mMYINFO->mUseAvatar.aAutoHunt.item_type )
        mMYINFO->mUseAvatar.aAutoHunt.item_type = 2;
    mMYINFO->mUseAvatar.aAutoHunt.animal_food_cmd = 0;
    LoadObtainItemList();
    LoadLoseItemList();
    mSKILLUI->Off();
    mActive = 0;
    if ( mEDITBOX->mDataIndex == 20 )
        mEDITBOX->Set(0);
    return 1;
}

BOOL LoadItemList( const char* tFileName
    #ifndef CINNTERAUTO_STD
    , std::list<std::string>& obj
    , char ptr[MAX_AUTO_ITEM_LIST][MAX_ITEM_NAME_LENGTH] 
    #else
    , std::vector<std::string>& obj
    #endif
)
{
    HANDLE hFile;
    char tBuffer[MAX_AUTO_ITEM_LIST][MAX_ITEM_NAME_LENGTH];
    DWORD nReadBytes;
    BOOL result = FALSE;

    ZeroMemory( tBuffer, sizeof(tBuffer) );

    hFile = CreateFileA( tFileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );
    if ( hFile == INVALID_HANDLE_VALUE )
    {
        goto CLEANUP;
    }
    if( !ReadFile( hFile, tBuffer, sizeof(tBuffer), &nReadBytes, 0 ) || nReadBytes != sizeof(tBuffer) )
    {
        ZeroMemory( tBuffer, sizeof(tBuffer) );
        CloseHandle( hFile );
        goto CLEANUP;
    }
    if( !CloseHandle( hFile ) )
        goto CLEANUP;

    for ( int i = 0; i < MAX_AUTO_ITEM_LIST; i++ )
    {
        if ( strlen( tBuffer[i] ) > 0 )
        {
            if ( !mITEM->IsItemExist( tBuffer[i] ) )
            {
                tBuffer[i][0] = '\0';
            }
        }
    }

    CLEANUP:
    for ( int i = 0; i < MAX_AUTO_ITEM_LIST; i++ )
    {
        #ifndef CINNTERAUTO_STD
        FillItemList( ptr[i] );

        size_t len = strlen( tBuffer[i] );
        if ( len > 0 )
        {
            CopyMemory( ptr[i], tBuffer[i], len );
        }
        if( len <= (MAX_ITEM_NAME_LENGTH-1) )
        {
            ptr[i][len] = '\0';
        }
        #else
        
        size_t len = strlen( tBuffer[i] );
        if ( len > 0 )
        {
            obj.push_back( tBuffer[i] );
        }
        else
        {
            obj.push_back("");
        }
        #endif
    }

    return result;
}

BOOL CInnerAuto::LoadObtainItemList( void )
{
    return LoadItemList( OBTIAN_ITEM_FILE_NAME
        #ifndef CINNTERAUTO_STD
        , stdObtianItem
        , mObtianItem
        #else
        , cstdObtianItem
        #endif
    );
}

BOOL CInnerAuto::LoadLoseItemList( void )
{
    return LoadItemList( LOST_ITEM_FILE_NAME
        #ifndef CINNTERAUTO_STD
        , stdLoseItem
        , mLostItem
        #else
        , cstdLoseItem
        #endif
    );
}

BOOL SaveAutoItemToFile( const char* tFileName, 
    #ifndef CINNTERAUTO_STD
    char tBuffer[MAX_AUTO_ITEM_LIST][MAX_ITEM_NAME_LENGTH]
    #else
    std::vector<std::string>& obj
    #endif
)
{
    HANDLE hFile;
    DWORD NumberOfBytesWritten;
    DWORD size = MAX_AUTO_ITEM_LIST * MAX_ITEM_NAME_LENGTH;
        
    hFile = CreateFileA( tFileName, GENERIC_WRITE, FILE_SHARE_WRITE, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
    if ( hFile == INVALID_HANDLE_VALUE )
    {
        return 0;
    }

    #ifdef CINNTERAUTO_STD
    char tBuffer[MAX_AUTO_ITEM_LIST][MAX_ITEM_NAME_LENGTH];
    ZeroMemory(tBuffer, MAX_AUTO_ITEM_LIST * MAX_ITEM_NAME_LENGTH);
    for (int i = 0; i < MAX_AUTO_ITEM_LIST; i++) {
        const char* c = obj.at(i).c_str();
        size_t s = strlen(c);
        if(!s) continue;
        CopyMemory( tBuffer[i], c, s );
    }
    #endif

    if ( WriteFile( hFile, tBuffer, size, &NumberOfBytesWritten, 0 ) && NumberOfBytesWritten == size )
    {
        return CloseHandle( hFile );
    }
    CloseHandle(hFile);
    return 0;
}

BOOL CInnerAuto::SaveObtainItemList( void )
{
    return SaveAutoItemToFile( OBTIAN_ITEM_FILE_NAME, 
        #ifndef CINNTERAUTO_STD
        mObtianItem 
        #else
        cstdObtianItem
        #endif
    );
}

BOOL CInnerAuto::SaveLoseItemList( void )
{
    return SaveAutoItemToFile( LOST_ITEM_FILE_NAME,
        #ifndef CINNTERAUTO_STD
        mLostItem
        #else
        cstdLoseItem
        #endif
    );
}

BOOL CInnerAuto::InitForMovezone( void )
{
    DWORD tTickCount = GetTickCount();
    ClearMonster();
    memset(aActTargetLocation, 0, sizeof(aActTargetLocation));
    mWantToMove = 0;
    mChangeZone = TRUE;
    mCurActionSort = 0;
    dSearchTick = tTickCount;
    mCurActionSortTick = tTickCount;
    dActionTick = tTickCount;
    dSkillTick = tTickCount;
    dCurActionTick = tTickCount;
    dPotionTIck = tTickCount;
    mSKILLUI->Off();
    mActive = 0;
    if ( mEDITBOX->mDataIndex == 20 )
        mEDITBOX->Set(0);
    return 1;
}

BOOL CInnerAuto::UseItem()
{
    int tIndex;
    int tPage;
    int tMaxPage;
    BOOL bFound = FALSE;

    tMaxPage = 1;
    if ( mMYINFO->mUseAvatar.aInventoryDate > 0 )
        tMaxPage = MAX_INVENTORY_PAGE_NUM;

    for ( tPage = 0; tPage < tMaxPage; tPage++ )
    {
        for ( tIndex = 0; tIndex < MAX_INVENTORY_SLOT_NUM; tIndex++ )
        {
            if ( mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] == 1045 || 
                /*mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] == 1035 ||
                mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] == 1036 || 
                mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] == 1037 ||*/
                mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] == 1094 && mMYINFO->mUseAvatar.aMoney <= 1900000000
                ||
                mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] == 691 ||
                mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] == 692 ||
                mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] == 693 ||
                mMYINFO->mUseAvatar.aInventory[tPage][tIndex][0] == 694
                )
            {
                bFound = TRUE;
                break;
            }
        }
        if( bFound )
            break;
    }
    if ( tPage >= MAX_INVENTORY_PAGE_NUM || tIndex >= MAX_INVENTORY_SLOT_NUM )
    {
        return 0;
    }
    if ( mMYINFO->mMoveZoneState )
        return 1;
    if ( !mMYINFO->mCheckSendItemPacket )
    {
        mMYINFO->mUseInventoryPage = tPage;
        mMYINFO->mUseInventoryIndex = tIndex;
        mTRANSFER->T_USE_INVENTORY_ITEM_SEND( tPage, tIndex, mMYINFO->mUseAvatar.aInventory[tPage][tIndex][1] );
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
    }
    return 1;
}

BOOL CInnerAuto::CheckParty( void )
{
    int i;
    int v2;

    v2 = 0;
    for ( i = 0; i < MAX_PARTY_AVATAR_NUM; i++ )
    {
        if ( strcmp(mMYINFO->mUseAvatar.aPartyName[i], aEmptyChar) )
            ++v2;
    }
    if ( v2 != 1 || strcmp( mMYINFO->mUseAvatar.aPartyName[0], mMYINFO->mUseAvatar.aName ) )
        return 0;
    mTRANSFER->T_PARTY_BREAK_SEND();
    return 1;
}

BOOL CInnerAuto::CheckIsBegin()
{
    int i, j;
    for ( i = 0; i < MAX_AUTO_HUNT_ATK_SKILL_NUM; i++ )
    {
        for ( j = 0; j < MAX_AUTO_HUNT_ATK_SKILL_VAL; j++ )
        {
            if ( mMYINFO->mUseAvatar.aAutoHunt.attack_type[i][j] > 0 )
                return 1;
        }
    }
    return 0;
}

#if 0
void CInnerAuto::Update( void )
{
    float tAtkRadius;
    int i;
    DWORD tTickCount;
    AVATAR_OBJECT* avt;
    MONSTER_OBJECT* mon;
    float tMonDistance;

    if ( mMYINFO->mUseAvatar.aAutoState != 1 || mMYINFO->mUseAvatar.aAutoTime <= 0 && mMYINFO->mUseAvatar.aAutoTime2 <= 0 )
    {
        return;
    }
    if ( mChangeZone )
    {
        mMYINFO->mUseAvatar.aAutoState = 0;
        mTRANSFER->T_AUTO_CONFIG_SEND(0);
        mChangeZone = FALSE;
        return;
    }
    if ( mMYINFO->mUseAvatar.aAutoBuffTime <= 0 )
    {
        for ( i = 2; i < MAX_AUTO_BUFF_SKILL_NUM; i++ )
        {
            mMYINFO->mUseAvatar.aAutoHunt.buff_store[i][0] = 0;
            mMYINFO->mUseAvatar.aAutoHunt.buff_store[i][1] = 0;
        }
    }
    tTickCount = GetTickCount();
    if ( tTickCount - dSkillTick > 2000 )
    {
        dPotionTIck = tTickCount;
        if ( !CheckPotion() )
        {
            mPLAY->ReturnToBonSungAuto(0);
            return;
        }
    }
    if ( bTakeItem && (TakeItem() || UseItem() || CheckParty() || EatChunGongDan() || EatChunWangDan()) )
        return;

    avt = &mPLAY->mAVATAR_OBJECT[0];
    mon = &mPLAY->mMONSTER_OBJECT[mTargetObjIndex];
    
    //Stand Mode
    if ( mMYINFO->mUseAvatar.aAutoHunt.hunt_type == 1 )
    {
        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 1 && !bIsAction)
        {
            bIsAction = 1;
            dActionTick = tTickCount;
        }

        if ( !SetAvatarTarget() )
        {
            return;
        }

        if ( GetNearMonster() )
        {
            if (mMYINFO->mUseAvatar.aAutoHunt.attack_type[1][0] && mMYINFO->mUseAvatar.aAutoHunt.attack_type[1][1] && bIsAction)
            {
                mMAIN->ProcessForSkill1(-1, 0, 0, 0, 1);
                dSkillTick = tTickCount;
                bIsAction = 0;
            }
            return;
        }

        tMonDistance = GetDiatenceFromMonster(mon->mDATA.mAction.aLocation);
        //1-3 Hits
        if (mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][0] && mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][1] && bIsAction)
        {
            tAtkRadius = (float)mFACTOR->GetAttackRadius(mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][0]);
            if (!GetWeponAttackKind(2))
                tAtkRadius += mon->mRadiusForSize;
            //if ( tAtkRadius <= GetDiatenceFromMonster( mon->mDATA.mAction.aLocation) || !mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][0] || !mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][1] || !bIsAction )
            if (tAtkRadius >= tMonDistance)
            {
                mMAIN->ProcessForSkill1(-1, 0, 0, 0, 2);
                dSkillTick = tTickCount;
                bIsAction = 0;
                return;
            }
        }
        return;
    }

    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 1 && !bIsAction)
    {
        bIsAction = 1;
        dActionTick = tTickCount;
    }

    //Walk Mode
    if ( MoveNoTarget() )
    {
        return;
    }
    if (!SetAvatarTarget())
    {
        return;
    }

    tMonDistance = GetDiatenceFromMonster(mon->mDATA.mAction.aLocation);
    if (GetNearMonster())
    {
        if (mMYINFO->mUseAvatar.aAutoHunt.attack_type[1][0] && mMYINFO->mUseAvatar.aAutoHunt.attack_type[1][1])
        {
            tAtkRadius = (float)mFACTOR->GetAttackRadius(mMYINFO->mUseAvatar.aAutoHunt.attack_type[1][0]) + mon->mRadiusForSize;
            if (tAtkRadius >= tMonDistance)
            {
                if (bIsAction)
                {
                    mMAIN->ProcessForSkill1(-1, 0, 0, 0, 1);
                    dSkillTick = tTickCount;
                    bIsAction = 0;
                }
            }
            //else
            //{
            //    mMYINFO->A002(mon->mDATA.mAction.aLocation, 5, mon->mIndex, mon->mUniqueNumber, 0, 0, 0);
            //    bIsAction = 1;
            //    dActionTick = GetTickCount();
            //}
            return;
        }
    }

    if (mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][0] && mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][1])
    {
        tAtkRadius = (float)mFACTOR->GetAttackRadius(mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][0]);
        if (!GetWeponAttackKind(2))
            tAtkRadius += mon->mRadiusForSize;

        if (tAtkRadius >= tMonDistance)
        {
            if (bIsAction)
            {
                mMAIN->ProcessForSkill1(-1, 0, 0, 0, 2);
                dSkillTick = tTickCount;
                bIsAction = 0;
            }
            return;
        }
        //else
    }
    {
        mMYINFO->A002(mon->mDATA.mAction.aLocation, 5, mon->mIndex, mon->mUniqueNumber, 0, 0, 0);
        bIsAction = 1;
        dActionTick = GetTickCount();
    }
}
#else

void CInnerAuto::Update()
{
    float tMonDistance = 0.0f,tAtkDistance = 0.0f;
    int i;

    if (mMYINFO->mUseAvatar.aAutoState != 1 || mMYINFO->mUseAvatar.aAutoTime <= 0 && mMYINFO->mUseAvatar.aAutoTime2 <= 0)
        return;
    if (mChangeZone)
    {
        mMYINFO->mUseAvatar.aAutoState = 0;
        mTRANSFER->T_AUTO_CONFIG_SEND(0);
        mChangeZone = 0;
        return;
    }
    if (mMYINFO->mUseAvatar.aAutoBuffTime <= 0)
    {
        for (i = 2; i < MAX_AUTO_BUFF_SKILL_NUM; ++i)
        {
            mMYINFO->mUseAvatar.aAutoHunt.buff_store[i][0] = 0;
            mMYINFO->mUseAvatar.aAutoHunt.buff_store[i][1] = 0;
        }
    }
    if (GetTickCount() - dSkillTick > 2000)
    {
        dPotionTIck = GetTickCount();
        if (!CheckPotion())
        {
            mPLAY->ReturnToBonSungAuto(0);
            return;
        }
    }
    if (bTakeItem && (TakeItem() || UseItem() || CheckParty() || EatChunGongDan() || EatChunWangDan()))
        return;

//    MONSTER_OBJECT* mon = NULL;
//    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 1 && !bIsAction)
//    {
//        bIsAction = 1;
//        dActionTick = GetTickCount();
//    }
//
//    int one_skill_idx = mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][0];
//    int one_skill_lv = mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][1];
//    int aoe_skill_idx = mMYINFO->mUseAvatar.aAutoHunt.attack_type[1][0];
//    int aoe_skill_lv = mMYINFO->mUseAvatar.aAutoHunt.attack_type[1][1];
//
//    //Stand Mode
//    if (mMYINFO->mUseAvatar.aAutoHunt.hunt_type == 1)
//    {
//        if (!SetAvatarTarget())
//            return;
//        if (GetNearMonster())
//        {
//            if (aoe_skill_idx && aoe_skill_lv && bIsAction)
//            {
//                mMAIN->ProcessForSkill1(-1, 0, 0, 0, 1);
//                dSkillTick = GetTickCount();
//                bIsAction = 0;
//                printf("stand aoe\n");
//                return;
//            }
//        }
//
//        if (mTargetObjIndex == -1)
//            return;
//
//        mon = &mPLAY->mMONSTER_OBJECT[mTargetObjIndex];
//        tAtkDistance = (float)mFACTOR->GetAttackRadius(one_skill_idx);
//        if (!GetWeponAttackKind(2))
//            tAtkDistance += mon->mRadiusForSize;
//        if (tAtkDistance <= GetDiatenceFromMonster(mon->mDATA.mAction.aLocation) || !one_skill_idx || !one_skill_lv || !bIsAction)
//            return;
//        mMAIN->ProcessForSkill1(-1, 0, 0, 0, 2);
//        dSkillTick = GetTickCount();
//        bIsAction = 0;
//        printf("stand hit\n");
//        return;
//    }
//
//    //Walking Mode
//    if (MoveNoTarget() || !SetAvatarTarget())
//        return;
//    if (GetNearMonster())
//    {
//        mon = &mPLAY->mMONSTER_OBJECT[mTargetObjIndex];
//        tMonDistance = (float)GetDiatenceFromMonster(mon->mDATA.mAction.aLocation);
//        tAtkDistance = (float)mFACTOR->GetAttackRadius(aoe_skill_idx) + mon->mRadiusForSize;
//        if (tAtkDistance >= tMonDistance)
//        {
//            if (aoe_skill_idx && aoe_skill_lv && bIsAction)
//            {
//                mMAIN->ProcessForSkill1(-1, 0, 0, 0, 1);
//                dSkillTick = GetTickCount();
//                bIsAction = 0;
//                printf("walk aoe\n");
//                return;
//            }
//        }
//        else
//        {
//            mMYINFO->A002(mon->mDATA.mAction.aLocation, 5, mon->mIndex, mon->mUniqueNumber, 0, 0, 0);
//            printf("walk to\n");
//            //if(aoe_skill_idx)
//            //    return;
//        }
//        return;
//    }
//
//    //if (mTargetObjIndex == -1)
//    //    return;
//
//    mon = &mPLAY->mMONSTER_OBJECT[mTargetObjIndex];
//    tAtkDistance = (float)mFACTOR->GetAttackRadius(one_skill_idx);
//    if (!GetWeponAttackKind(2))
//        tAtkDistance += mon->mRadiusForSize;
//    if (tAtkDistance < GetDiatenceFromMonster(mon->mDATA.mAction.aLocation))
//    {
//        mMYINFO->A002(mon->mDATA.mAction.aLocation, 5, mon->mIndex, mon->mUniqueNumber, 0, 0, 0);
//        bIsAction = 1;
//        dActionTick = GetTickCount();
//        printf("walk to\n");
//        return;
//    }
//    if (one_skill_idx && one_skill_lv && bIsAction)
//    {
//        mMAIN->ProcessForSkill1(-1, 0, 0, 0, 2);
//        dSkillTick = GetTickCount();
//        bIsAction = 0;
//        printf("walk hit\n");
//        return;
//    }

    //Stand Mode
    if (mMYINFO->mUseAvatar.aAutoHunt.hunt_type == 1)
    {
        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 1 && !bIsAction)
        {
            bIsAction = 1;
            dActionTick = GetTickCount();
        }
        if (!SetAvatarTarget())
            return;
        if (GetNearMonster())
        {
            if (mMYINFO->mUseAvatar.aAutoHunt.attack_type[1][0] && mMYINFO->mUseAvatar.aAutoHunt.attack_type[1][1] && bIsAction)
            {
                mMAIN->ProcessForSkill1(-1, 0, 0, 0, 1);
                dSkillTick = GetTickCount();
                bIsAction = 0;
                return;
            }
            return;
        }
        tAtkDistance = (float)mFACTOR->GetAttackRadius(mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][0]);
        if (!GetWeponAttackKind(2))
            tAtkDistance += mPLAY->mMONSTER_OBJECT[mTargetObjIndex].mRadiusForSize;
        if (tAtkDistance <= GetDiatenceFromMonster(mPLAY->mMONSTER_OBJECT[mTargetObjIndex].mDATA.mAction.aLocation)
            || !mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][0]
            || !mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][1]
            || !bIsAction)
        {
            return;
        }
        mMAIN->ProcessForSkill1(-1, 0, 0, 0, 2);
        dSkillTick = GetTickCount();
        bIsAction = 0;
        return;
    }

    //Walk Mode
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 1 && !bIsAction)
    {
        bIsAction = 1;
        dActionTick = GetTickCount();
    }
    if (MoveNoTarget() || !SetAvatarTarget())
        return;
    if (GetNearMonster())
    {
        float v11 = GetDiatenceFromMonster(mPLAY->mMONSTER_OBJECT[mTargetObjIndex].mDATA.mAction.aLocation);
        if (mFACTOR->GetAttackRadius(mMYINFO->mUseAvatar.aAutoHunt.attack_type[1][0]) + mPLAY->mMONSTER_OBJECT[mTargetObjIndex].mRadiusForSize >= v11)
        {
            if (mMYINFO->mUseAvatar.aAutoHunt.attack_type[1][0]
                && mMYINFO->mUseAvatar.aAutoHunt.attack_type[1][1]
                && bIsAction)
            {
                mMAIN->ProcessForSkill1(-1, 0, 0, 0, 1);
                dSkillTick = GetTickCount();
                bIsAction = 0;
                return;
            }
        }
        else
        {
            mMYINFO->A002(
                mPLAY->mMONSTER_OBJECT[mTargetObjIndex].mDATA.mAction.aLocation,
                5,
                mPLAY->mMONSTER_OBJECT[mTargetObjIndex].mIndex,
                mPLAY->mMONSTER_OBJECT[mTargetObjIndex].mUniqueNumber,
                0,
                0,
                0);
        }
        return;
    }

    float v3 = (float)mFACTOR->GetAttackRadius(mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][0]);
    if (!GetWeponAttackKind(2))
        v3 += mPLAY->mMONSTER_OBJECT[mTargetObjIndex].mRadiusForSize;
    if (v3 < GetDiatenceFromMonster(mPLAY->mMONSTER_OBJECT[mTargetObjIndex].mDATA.mAction.aLocation))
    {
        mMYINFO->A002(
            mPLAY->mMONSTER_OBJECT[mTargetObjIndex].mDATA.mAction.aLocation,
            5,
            mPLAY->mMONSTER_OBJECT[mTargetObjIndex].mIndex,
            mPLAY->mMONSTER_OBJECT[mTargetObjIndex].mUniqueNumber,
            0,
            0,
            0);
        bIsAction = 1;
        dActionTick = GetTickCount();
        return;
    }
    if (mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][0] && mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][1] && bIsAction)
    {
        mMAIN->ProcessForSkill1(-1, 0, 0, 0, 2);
        dSkillTick = GetTickCount();
        bIsAction = 0;
        return;
    }
}

#endif

BOOL CInnerAuto::KeyBoard( void )
{
    DWORD i;

    if ( !mActive )
        return 0;
    for ( i = 0; i < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[i].dwData & 0x80) == 0; ++i )
        ;
    if ( i == mGXD->mKeyboardBufferedDataNum )
        return 0;
    if ( mGXD->mKeyboardBufferedData[i].dwOfs != DIK_ESCAPE )
        return 0;
    mSKILLUI->Off();
    mActive = 0;
    if ( mEDITBOX->mDataIndex == 20 )
        mEDITBOX->Set(0);
    return 1;
}

BOOL CInnerAuto::LBUTTONDOWN( int mX, int mY )
{
    BOOL result = 0;
    int v8;
    BOOL v10 = 0;
    int v11 = 0;

    if ( !mActive )
        return 0;
    v11 = IsOnSkillBox( mX, mY );
    if ( v11 < 0 )
    {
        mMYINFO->mUseAvatar.aAutoHunt.death_cmd = 1;
        mMYINFO->AdjustScreenCoord(3420, 270, 182, &uX, &uY);
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3423], uX + 13, uY + 54, mX, mY) )
        {
            if ( mMYINFO->mUseAvatar.aAutoTime > 0 || mMYINFO->mUseAvatar.aAutoTime2 > 0 )
                mIsAutoState = 0;
            result = 1;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3424], uX + 102, uY + 54, mX, mY) )
        {
            if ( mMYINFO->mUseAvatar.aAutoTime <= 0 && mMYINFO->mUseAvatar.aAutoTime2 <= 0 )
            {
                mBASICUI->Insert1(1350);
            }
            else
            {
                mIsAutoState = 1;
            }
            result = 1;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3425], uX + 189, uY + 54, mX, mY) )
        {
            if ( mMYINFO->mUseAvatar.aAutoTime <= 0 && mMYINFO->mUseAvatar.aAutoTime2 <= 0 )
            {
                mBASICUI->Insert1(1350);
            }
            else
            {
                mIsAutoState = 2;
            }
            result = 1;
        }
        else
        {
            v8 = mIsAutoState;
            if ( mIsAutoState )
            {
                if ( v8 == 1 )
                {
                    v10 = LbuttonDownForHunt( mX, mY );
                }
                else if ( v8 == 2 )
                {
                    v10 = LbuttonDownForItemList( mX, mY );
                }
            }
            else
            {
                v10 = LbuttonDownForBuff( mX, mY );
            }
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3420], uX, uY, mX, mY) )
                v10 = 1;
            result = v10;
        }
    }
    else if ( mMYINFO->mUseAvatar.aAutoState == 1 )
    {
        result = 1;
    }
    else
    {
        if ( mIsAutoState )
        {
            if ( mIsAutoState == 1 )
            {
                mCHOICEUI->Set( 20, 0, 0, mMYINFO->mUseAvatar.aAutoHunt.attack_type[v11][0], mMYINFO->mUseAvatar.aAutoHunt.attack_type[v11][1], 0, 0, 0, 0, 0, 0, 0 );
                mMYINFO->mUseAvatar.aAutoHunt.attack_type[v11][0] = 0;
                mMYINFO->mUseAvatar.aAutoHunt.attack_type[v11][1] = 0;
            }
        }
        else
        {
            mCHOICEUI->Set( 20, 0, 0, mMYINFO->mUseAvatar.aAutoHunt.buff_store[v11][0], mMYINFO->mUseAvatar.aAutoHunt.buff_store[v11][1], 0, 0, 0, 0, 0, 0, 0 );
            mMYINFO->mUseAvatar.aAutoHunt.buff_store[v11][0] = 0;
            mMYINFO->mUseAvatar.aAutoHunt.buff_store[v11][1] = 0;
        }
        result = 1;
    }
    return result;
}

BOOL CInnerAuto::LBUTTONUP( int mX, int mY )
{
    BOOL result = 0;

    if ( !mActive )
        return 0;
    mMYINFO->AdjustScreenCoord( 3420, 270, 182, &uX, &uY );
    
    //add check for click start bot
    if ( GIMAGE2D::CheckIn( &mGDATA->mUI_MAIN[3426], uX + 14, uY + 365, mX, mY ) )
    {
        bIsClick[0] = 0;
        if ( mMYINFO->mPresentZoneNumber == 319 || mMYINFO->mPresentZoneNumber == 320 || mMYINFO->mPresentZoneNumber == 321 || mMYINFO->mPresentZoneNumber == 322 || 
		    mMYINFO->mPresentZoneNumber == 323 ||
            /*mZONEMAININFO->Return241TypeZoneNumber(mMYINFO->mPresentZoneNumber) ||*/
            mMYINFO->mPresentZoneNumber == 325 ||
		    mZONEMAININFO->CheckLevelBattleZoneNumber(mMYINFO->mPresentZoneNumber)
        )
        {
            mBASICUI->Insert1(1496);
            return 1;
        }
	    if ( ( !mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][0] && !mMYINFO->mUseAvatar.aAutoHunt.attack_type[1][0] ) ||
             ( !mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][1] && !mMYINFO->mUseAvatar.aAutoHunt.attack_type[1][1] )                
            )
	    {
		    mBASICUI->Insert1(1790);
            return 1;
	    }
        if ( CheckIsBegin() )
        {
            if ( CheckPotion() )
            {
                mMYINFO->mHotKeyIndex = -1;
                if ( !mMYINFO->mUseAvatar.aAutoState )
                {
                    mMYINFO->mUseAvatar.aAutoState = 1;
                    mTRANSFER->T_AUTO_CONFIG_SEND(1);
                    mSKILLUI->Off();
                    mActive = FALSE;
                    if ( mEDITBOX->mDataIndex == 20 )
                        mEDITBOX->Set(0);
                    mBASICUI->Insert1(1907);
                    mChangeZone = FALSE;
                }
            }
            else
            {
                mBASICUI->Insert1(1792);
            }
        }
        else
        {
            mBASICUI->Insert1(1790);
        }
        return 1;
    }
    //


    if ( mIsAutoState )
    {
        if ( mIsAutoState == 1 )
        {
            result = LbuttonUpForHunt( mX, mY );
        }
        else if ( mIsAutoState == 2 )
        {
            result = LbuttonUpForItemList( mX, mY );
        }
    }
    else
    {
        result = LbuttonUpForBuff( mX, mY);
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3420], uX, uY, mX, mY ) )
    {
        result = 1;
    }
    
    return result;
}

void CInnerAuto::Draw( int mX, int mY )
{
    if ( mActive )
    {
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3420], uX, uY, mX, mY) )
            mPOINTER->Set(0);
        mMYINFO->AdjustScreenCoord(3420, 270, 182, &uX, &uY);
        if ( mIsAutoState )
        {
            if ( mIsAutoState == 1 )
            {
                DrawForHunt( mX, mY);
            }
            else if ( mIsAutoState == 2 )
            {
                DrawForItemList( mX, mY);
            }
        }
        else
        {
            DrawForBuff( mX, mY);
        }
        if ( mIsAutoState )
        {
            if ( mIsAutoState == 1 )
            {
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3423], uX + 13, uY + 54, mX, mY) )
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3423], uX + 13, uY + 54);
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3425], uX + 189, uY + 54, mX, mY) )
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3425], uX + 189, uY + 54);
            }
            else if ( mIsAutoState == 2 )
            {
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3423], uX + 13, uY + 54, mX, mY) )
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3423], uX + 13, uY + 54);
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3424], uX + 102, uY + 54, mX, mY) )
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3424], uX + 102, uY + 54);
            }
        }
        else
        {
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3424], uX + 102, uY + 54, mX, mY) )
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3424], uX + 102, uY + 54);
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3425], uX + 189, uY + 54, mX, mY) )
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3425], uX + 189, uY + 54);
        }
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3426], uX + 14, uY + 365, mX, mY) )
        {
            if ( bIsClick[0] )
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3427], uX + 14, uY + 365);
            else
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3426], uX + 14, uY + 365);
        }
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3428], uX + 103, uY + 365, mX, mY) )
        {
            if ( bIsClick[1] )
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3429], uX + 103, uY + 365);
            else
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3428], uX + 103, uY + 365);
        }
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3430], uX + 192, uY + 365, mX, mY) )
        {
            if ( bIsClick[2] )
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3431], uX + 192, uY + 365);
            else
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3430], uX + 192, uY + 365);
        }
    }
}

int CInnerAuto::IsOnSkillBox( int mX, int mY )
{
    int i;
    int v6; 
    int v7; 
    int v8; 
    int v9; 
    int v10;

    if ( !mActive )
        return -1;
    mMYINFO->AdjustScreenCoord(3420, 270, 182, &uX, &uY);
    if ( mIsAutoState )
    {
        if ( mIsAutoState == 1 )
        {
            v7 = uY + 164;
            v9 = uX + 44;
            if ( v7 <= mY && v7 + 25 >= mY && v9 <= mX && v9 + 25 >= mX )
                return 0;
            v10 = uX + 74;
            if ( v7 <= mY && v7 + 25 >= mY && v10 <= mX && v10 + 25 >= mX )
                return 1;
        }
    }
    else
    {
        for ( i = 0; i < MAX_AUTO_BUFF_SKILL_NUM; i++ )
        {
            v6 = 93 * (i / 4) + uY + 149;
            v8 = ((i & 3) << 6) + uX + 23;
            if ( v6 <= mY && v6 + 55 >= mY && v8 <= mX && v8 + 64 >= mX )
                return i;
        }
    }
    return -1;
}

BOOL CInnerAuto::IsItemListExist( char *iName )
{
    if ( mItemSetupTab == 1 )
    {
        if (IsPriorityLoseItem(iName))
            return TRUE;

        return IsPriorityObtainItem( iName );
    }
    else
    {
        if (IsPriorityObtainItem(iName))
            return TRUE;

        return IsPriorityLoseItem( iName );
    }
    return FALSE;
}

BOOL CInnerAuto::IsPriorityObtainItem( char *iName )
{ 
    #ifdef CINNTERAUTO_STD
    for( std::vector<std::string>::iterator it = cstdObtianItem.begin(); it != cstdObtianItem.end(); ++it )
    {
        if( !_stricmp( it->c_str(), iName ) )
        {
            return TRUE;
        }
    }
    #else
    for ( int i = 0; i < MAX_AUTO_ITEM_LIST; i++ )
    {
        if ( strcmp( mObtianItem[i], iName ) == 0 )
        {
            return TRUE;
        }
    }
    #endif
    return FALSE;
}

BOOL CInnerAuto::IsPriorityLoseItem( char *iName )
{
    #ifdef CINNTERAUTO_STD
    for( std::vector<std::string>::iterator it = cstdLoseItem.begin(); it != cstdLoseItem.end(); ++it )
    {
        if( !_stricmp( it->c_str(), iName ) )
        {
            return TRUE;
        }
    }
    #else
    for ( int i = 0; i < MAX_AUTO_ITEM_LIST; i++ )
    {
        if ( strcmp( mLostItem[i], iName ) == 0 )
        {
            return TRUE;
        }
    }
    #endif
    return FALSE;
}

BOOL CInnerAuto::HotKeyAutoStart( void )
{
    bIsClick[0] = 1;
    return LbuttonUpForHunt( uX + 15, uY + 366 );
}

BOOL CInnerAuto::HotKeyAutoStop( void )
{
    bIsClick[1] = 1;
    return LbuttonUpForHunt( uX + 104, uY + 366 );
}

void CInnerAuto::HotKeyAutoPress( void )
{
    if (mMYINFO->mUseAvatar.aAutoState == 1)
        HotKeyAutoStop();
    else
        HotKeyAutoStart();
}

void CInnerAuto::SetBuffSkill( int sSlot, int sIndex, int sLevel )
{
    int i;

    if ( mMYINFO->mUseAvatar.aAutoState == 1 )
    {
        mBASICUI->Insert1(1891);
        return;
    }
    if ( !mIsAutoState )
    {
        if ( sSlot >= MAX_AUTO_HUNT_BUFF_SKILL_NUM )
            return;
        for ( i = 0; i < MAX_AUTO_HUNT_BUFF_SKILL_NUM; ++i )
        {
            if ( mMYINFO->mUseAvatar.aAutoHunt.buff_store[i][0] == sIndex )
            {
                mBASICUI->Insert1(1655);
                return;
            }
        }
        if ( IsBuffSkill(sSlot, sIndex) )
        {
            mMYINFO->mUseAvatar.aAutoHunt.buff_store[sSlot][0] = sIndex;
            mMYINFO->mUseAvatar.aAutoHunt.buff_store[sSlot][1] = sLevel;
           mTRANSFER->T_AUTO_CONFIG_SEND(0);
            return;
        }
        mBASICUI->Insert1(1652);
    }
    if ( mIsAutoState == 1 && sSlot < 2 )
    {
        if ( IsAttackSkill(sSlot, sIndex) )
        {
            mMYINFO->mUseAvatar.aAutoHunt.attack_type[sSlot][0] = sIndex;
            mMYINFO->mUseAvatar.aAutoHunt.attack_type[sSlot][1] = sLevel;
            mTRANSFER->T_AUTO_CONFIG_SEND(0);
            return;
        }
        mBASICUI->Insert1(1652);
    }
}

int CInnerAuto::GetIsBegin( void )
{
    return mMYINFO->mUseAvatar.aAutoState;
}

void CInnerAuto::SetIsTakeItem( BOOL tTakeItem )
{
    bTakeItem = tTakeItem;
}

void CInnerAuto::OnView( void )
{
    if ( mMYINFO->mUseAvatar.aAutoTime >= 1 || mMYINFO->mUseAvatar.aAutoTime2 >= 1 )
    {
        mUI->OffAllSubUI(1);
        mSKILLUI->Set(2);
        mSKILLUI[0].mActiveForAutoBuff = 0;
        mActive = 1;
        SetWindowTextA(mEDITBOX->mDATA[19], aEmptyChar);
    }
    else
    {
        mBASICUI->Insert1(1872);
    }
}
