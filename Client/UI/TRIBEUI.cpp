#include "H01_Platform.h"
#include "H07_GUI.h"


#pragma region TRIBEUI

BOOL TRIBEUI::Init( void )
{
    mActive = FALSE;
	return TRUE;
}

void TRIBEUI::Free( void )
{
}

void TRIBEUI::InitForEnterZone( void )
{
    Init();
}

void TRIBEUI::Set( void )
{
    int i;

    if ( mUTIL->CheckInfiniteBattleZone() )
    {
        mBASICUI->Insert1(1352);
    }
    else
    {
        mActive = 1;
        for ( i = 0; i < 1; ++i )
            bIsClick[i] = 0;
    }
}

void TRIBEUI::Off()
{
    if ( mActive )
        mActive = 0;
}

BOOL TRIBEUI::LBUTTONDOWN( int mX, int mY )
{
    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2331]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2331]);
    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1600], uX + 269, uY + 535, mX, mY) )
        return GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2331], uX, uY, mX, mY);
    GSOUND::PlayClick();
    bIsClick[0] = 1;
    return 1;
}

BOOL TRIBEUI::LBUTTONUP( int mX, int mY )
{
    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2331]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2331]);
    if ( !bIsClick[0] )
        return 0;
    bIsClick[0] = 0;
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1600], uX + 269, uY + 535, mX, mY) )
        Off();
    return 1;
}

BOOL TRIBEUI::RBUTTONDOWN( int mX, int mY )
{
    return 0;
}

BOOL TRIBEUI::RBUTTONUP( int mX, int mY )
{
    return 0;
}

BOOL TRIBEUI::KEYBOARD( void )
{
    return 0;
}

void SetWarTime(char * tString, char v45[5], char _hour[3], char _min[3] )
{
    int v36 = (int)strlen(v45);
    if (v36)
    {
        strcpy(tString, aEmptyChar);
        tString[4] = '\0';
        for (int i = 0; i < (4 - v36); ++i)
            tString[i] = '0';
        int v39 = 4 - v36;
        int v37 = 0;
        while (v39 < 4)
            tString[v39++] = v45[v37++];
        strcpy(v45, tString);
    }
    else
    {
        strcpy(v45, "0000");
    }
    _hour[0] = v45[0];
    _hour[1] = v45[1];
    _hour[2] = 0;
    _min[0] = v45[2];
    _min[1] = v45[3];
    _min[2] = 0;
}

void TRIBEUI::Draw( int mX, int mY )
{
    int i;
    char tString[1000];
    char _min[3];
    int a3;
    char v45[5];
    char _hour[3];

    if ( mActive )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2331]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2331]);
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2331], uX, uY, mX, mY) )
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2331], uX, uY);
        sprintf(tString, "[%d]", mPLAY->ReturnTribePointWithAlliance(0));
        mUTIL->DrawFont2D(tString, uX + 244, uY + 17, 1);
        sprintf(tString, "[%d]", mPLAY->ReturnTribePointWithAlliance(1));
        mUTIL->DrawFont2D(tString, uX + 468, uY + 17, 1);
        sprintf(tString, "[%d]", mPLAY->ReturnTribePointWithAlliance(2));
        mUTIL->DrawFont2D(tString, uX + 244, uY + 40, 1);
        sprintf(tString, "[%d]", mPLAY->ReturnTribePointWithAlliance(3));
        mUTIL->DrawFont2D(tString, uX + 468, uY + 40, 1);
        sprintf(tString, "[%s]", mMESSAGE->Return(mPLAY->mWorldInfo.mTribeSymbol[0] + 1112));
        mUTIL->DrawFont2D(tString, uX + 244, uY + 64, mPLAY->mWorldInfo.mTribeSymbol[0] + 41);
        sprintf(tString, "[%s]", mMESSAGE->Return(mPLAY->mWorldInfo.mTribeSymbol[1] + 1112));
        mUTIL->DrawFont2D(tString, uX + 405, uY + 64, mPLAY->mWorldInfo.mTribeSymbol[1] + 41);
        sprintf(tString, "[%s]", mMESSAGE->Return(mPLAY->mWorldInfo.mTribeSymbol[2] + 1112));
        mUTIL->DrawFont2D(tString, uX + 566, uY + 64, mPLAY->mWorldInfo.mTribeSymbol[2] + 41);
        sprintf(tString, "[%s]", mMESSAGE->Return(mPLAY->mWorldInfo.mTribeSymbol[3] + 1112));
        mUTIL->DrawFont2D(tString, uX + 244, uY + 87, mPLAY->mWorldInfo.mTribeSymbol[3] + 41);
        if ( mPLAY->mWorldInfo.mMonsterSymbol != -1 )
        {
            sprintf(tString, "[%s]", mMESSAGE->Return(mPLAY->mWorldInfo.mMonsterSymbol + 1112));
            mUTIL->DrawFont2D(tString, uX + 405, uY + 87, mPLAY->mWorldInfo.mMonsterSymbol + 41);
        }

        for ( i = 0; i < 4; i++ )
        {
            for ( a3 = 0; a3 < 4; ++a3 )
            {
                if ( mPLAY->mWorldInfo.mTribeGuardState[i][a3] == 1 )
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2107], uX + 30 * a3 + 260, uY + 29 * i + 117);
                else
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2333], uX + 30 * a3 + 260, uY + 29 * i + 117);
            }
        }
        if ( mPLAY->mWorldInfo.mZone038WinTribe != -1 )
        {
            sprintf(tString, "[%s]%s", mMESSAGE->Return(mPLAY->mWorldInfo.mZone038WinTribe + 1112), mMESSAGE->Return(1117));
            mUTIL->DrawFont2D(tString, uX + 177, uY + 247, 1);
        }
        if ( mPLAY->mWorldInfo.mAllianceState[0][0] != -1 && mPLAY->mWorldInfo.mAllianceState[0][1] != -1 )
        {
            sprintf(tString, "[%s],[%s] %s", 
                mMESSAGE->Return(mPLAY->mWorldInfo.mAllianceState[0][0] + 1112), 
                mMESSAGE->Return(mPLAY->mWorldInfo.mAllianceState[0][1] + 1112), 
                mMESSAGE->Return(1119));
            mUTIL->DrawFont2D(tString, uX + 177, uY + 270, 1);
        }
        if ( mPLAY->mWorldInfo.mAllianceState[1][0] != -1 && mPLAY->mWorldInfo.mAllianceState[1][1] != -1 )
        {
            sprintf(tString, "[%s],[%s] %s", 
                mMESSAGE->Return(mPLAY->mWorldInfo.mAllianceState[1][0] + 1112), 
                mMESSAGE->Return(mPLAY->mWorldInfo.mAllianceState[1][1] + 1112), 
                mMESSAGE->Return(1119));
            mUTIL->DrawFont2D(tString, uX + 177, uY + 293, 1);
        }
        if ( mMAIN->mWorldIndex != 40 )
        {
            if ( mPLAY->mWorldInfo.mTribeVoteState[0] > 0 )
            {
                sprintf(tString, "%s", mMESSAGE->Return(1120));
                mUTIL->DrawFont2D(tString, uX + 244, uY + 318, 1);
            }
            if ( mPLAY->mWorldInfo.mTribeVoteState[1] > 0 )
            {
                sprintf(tString, "%s", mMESSAGE->Return(1120));
                mUTIL->DrawFont2D(tString, uX + 468, uY + 318, 1);
            }
            if ( mPLAY->mWorldInfo.mTribeVoteState[2] > 0 )
            {
                sprintf(tString, "%s", mMESSAGE->Return(1120));
                mUTIL->DrawFont2D(tString, uX + 244, uY + 341, 1);
            }
            if ( mPLAY->mWorldInfo.mTribeVoteState[3] > 0 )
            {
                sprintf(tString, "%s", mMESSAGE->Return(1120));
                mUTIL->DrawFont2D(tString, uX + 468, uY + 341, 1);
            }
        }
        sprintf(tString, "%s", mPLAY->mTribeInfo.mTribeMaster[mMYINFO->mUseAvatar.aTribe]);
        mUTIL->DrawFont2D(tString, (uX + 400) - mUTIL->ReturnStringLength(tString) / 2, (uY + 364), 3);
        sprintf(tString, "%s", mPLAY->mTribeInfo.mTribeSubMaster[mMYINFO->mUseAvatar.aTribe]);
        mUTIL->DrawFont2D(tString, uX + 193, uY + 389, 3);
        sprintf(tString, "%s", mPLAY->mTribeInfo.mTribeSubMaster[mMYINFO->mUseAvatar.aTribe][1]);
        mUTIL->DrawFont2D(tString, uX + 313, uY + 389, 3);
        sprintf(tString, "%s", mPLAY->mTribeInfo.mTribeSubMaster[mMYINFO->mUseAvatar.aTribe][2]);
        mUTIL->DrawFont2D(tString, uX + 433, uY + 389, 3);
        sprintf(tString, "%s", mPLAY->mTribeInfo.mTribeSubMaster[mMYINFO->mUseAvatar.aTribe][3]);
        mUTIL->DrawFont2D(tString, uX + 553, uY + 389, 3);
        sprintf(tString, "%s", mPLAY->mTribeInfo.mTribeSubMaster[mMYINFO->mUseAvatar.aTribe][4]);
        mUTIL->DrawFont2D(tString, uX + 193, uY + 412, 3);
        sprintf(tString, "%s", mPLAY->mTribeInfo.mTribeSubMaster[mMYINFO->mUseAvatar.aTribe][5]);
        mUTIL->DrawFont2D(tString, uX + 313, uY + 412, 3);
        sprintf(tString, "%s", mPLAY->mTribeInfo.mTribeSubMaster[mMYINFO->mUseAvatar.aTribe][6]);
        mUTIL->DrawFont2D(tString, uX + 433, uY + 412, 3);
        sprintf(tString, "%s", mPLAY->mTribeInfo.mTribeSubMaster[mMYINFO->mUseAvatar.aTribe][7]);
        mUTIL->DrawFont2D(tString, uX + 553, uY + 412, 3);
        sprintf(tString, "%s", mPLAY->mTribeInfo.mTribeSubMaster[mMYINFO->mUseAvatar.aTribe][8]);
        mUTIL->DrawFont2D(tString, uX + 193, uY + 435, 3);
        sprintf(tString, "%s", mPLAY->mTribeInfo.mTribeSubMaster[mMYINFO->mUseAvatar.aTribe][9]);
        mUTIL->DrawFont2D(tString, uX + 313, uY + 435, 3);
        sprintf(tString, "%s", mPLAY->mTribeInfo.mTribeSubMaster[mMYINFO->mUseAvatar.aTribe][10]);
        mUTIL->DrawFont2D(tString, uX + 433, uY + 435, 3);
        sprintf(tString, "%s", mPLAY->mTribeInfo.mTribeSubMaster[mMYINFO->mUseAvatar.aTribe][11]);
        mUTIL->DrawFont2D(tString, uX + 553, uY + 435, 3);
        i = 0;
        a3 = 0;
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[mPLAY->mWorldInfo.mNokSanStoneState[0] + 3754], uX + 539, uY + 246);
        ++a3;
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[mPLAY->mWorldInfo.mNokSanStoneState[a3++] + 3754], uX + 25 * i + 539, uY + 267);
        for ( i = 0; i < 2; i++ )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[mPLAY->mWorldInfo.mNokSanStoneState[a3++] + 3754], uX + 25 * i + 539, uY + 288);
        i = 0;
        a3 = 0;
        if ( mPLAY->mWorldInfo.mNokSanStoneState[0] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[mPLAY->mWorldInfo.mNokSanStoneState[a3] + 3754], uX + 25 * i + 539, uY + 246, mX, mY) )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[mPLAY->mWorldInfo.mNokSanStoneState[a3] + 3758], uX + 25 * i + 539, uY + 246);
        if ( mPLAY->mWorldInfo.mNokSanStoneState[++a3] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[mPLAY->mWorldInfo.mNokSanStoneState[a3] + 3754], uX + 25 * i + 539, uY + 267, mX, mY) )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[mPLAY->mWorldInfo.mNokSanStoneState[a3] + 3758], uX + 25 * i + 539, uY + 267);
        ++a3;
        for ( i = 0; i < 2; i++ )
        {
            if ( mPLAY->mWorldInfo.mNokSanStoneState[a3] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[mPLAY->mWorldInfo.mNokSanStoneState[a3] + 3754], uX + 25 * i + 539, uY + 288, mX, mY) )
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[mPLAY->mWorldInfo.mNokSanStoneState[a3] + 3758], uX + 25 * i + 539, uY + 288);
            ++a3;
        }
        if ( bIsClick[0] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1601], uX + 269, uY + 535);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1600], uX + 269, uY + 535, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1600], uX + 269, uY + 535);
        }
        memset(v45, 0, sizeof(v45));
        mZONEMAININFO->GetLevelBattlerZoneNumber(&i, &a3);

        if (i == 0)
        {
            _itoa(mPLAY->mWorldInfo.mZone049TypeStateTime[a3], v45, 10);
        }
        else if (i == 1)
        {
            _itoa(mPLAY->mWorldInfo.mZone051TypeStateTime[a3], v45, 10);
        }
        else if (i == 2)
        {
            _itoa(mPLAY->mWorldInfo.mZone053TypeStateTime[a3], v45, 10);
        }

        //v36 = (int)strlen(v45);
        //if ( v36 )
        //{
        //    strcpy(tString, aEmptyChar);
        //    tString[4] = '\0';
        //    for ( i = 0; i < (4 - v36); ++i )
        //        tString[i] = '0';
        //    v39 = 4 - v36;
        //    v37 = 0;
        //    while ( v39 < 4 )
        //        tString[v39++] = v45[v37++];
        //    strcpy(v45, tString);
        //}
        //else
        //{
        //    strcpy(v45, "0000");
        //}
        //v46[0] = v45[0];
        //v46[1] = v45[1];
        //v46[2] = 0;
        //v43[0] = v45[2];
        //v43[1] = v45[3];
        //v43[2] = 0;
        SetWarTime(tString, v45, _hour, _min);
        sprintf(tString, "%s %s %s %s", _hour, mMESSAGE->Return(1309), _min, mMESSAGE->Return(1310));
        mUTIL->DrawFont2D(tString, uX + 559, uY + 137-1, 1);

        _itoa(mPLAY->mWorldInfo.mZone038WinTribeTime, v45, 10);
        //if ( strlen(v45) != 4 )
        //    strcpy(v45, "0000");
        //_hour[0] = v45[0];
        //_hour[1] = v45[1];
        //_hour[2] = 0;
        //_min[0] = v45[2];
        //_min[1] = v45[3];
        //_min[2] = 0;
        SetWarTime(tString, v45, _hour, _min);
        sprintf(tString, "%s %s %s %s", _hour, mMESSAGE->Return(1309), _min, mMESSAGE->Return(1310));
        mUTIL->DrawFont2D(tString, uX + 559, uY + 166-1, 1);

        _itoa(mPLAY->mWorldInfo.mMonsterSymbolEndTime, v45, 10);
        //if ( strlen(v45) != 4 )
        //    strcpy(v45, "0000");
        //_hour[0] = v45[0];
        //_hour[1] = v45[1];
        //_hour[2] = 0;
        //_min[0] = v45[2];
        //_min[1] = v45[3];
        //_min[2] = 0;
        SetWarTime(tString, v45, _hour, _min);
        sprintf(tString, "%s %s %s %s", _hour, mMESSAGE->Return(1309), _min, mMESSAGE->Return(1310));
        mUTIL->DrawFont2D(tString, uX + 559, uY + 195-1, 1);

        sprintf(tString, "%s", mPLAY->mWorldInfo.mGuildName1);
        mUTIL->DrawFont2D(tString, uX + 232, uY + 461, 1);
        sprintf(tString, "%s", mPLAY->mWorldInfo.mGuildName2);
        mUTIL->DrawFont2D(tString, uX + 232, uY + 507, 1);

        if (mPLAY->mWorldInfo.mGuildScore[0])
        {
            sprintf(tString, "%s(%d)", mPLAY->mWorldInfo.mGuildName3[0], mPLAY->mWorldInfo.mGuildScore[0]);
            mUTIL->DrawFont2D(tString, uX + 456, uY + 461, 1);
        }
        if (mPLAY->mWorldInfo.mGuildScore[1])
        {
            sprintf(tString, "%s(%d)", mPLAY->mWorldInfo.mGuildName3[1], mPLAY->mWorldInfo.mGuildScore[1]);
            mUTIL->DrawFont2D(tString, uX + 456, uY + 484, 1);
        }
        if (mPLAY->mWorldInfo.mGuildScore[2])
        {
            sprintf(tString, "%s(%d)", mPLAY->mWorldInfo.mGuildName3[2], mPLAY->mWorldInfo.mGuildScore[2]);
            mUTIL->DrawFont2D(tString, uX + 456, uY + 507, 1);
        }
    }
}

BOOL TRIBEUI::DrawForRollover( int mX, int mY )
{
    return 0;
}

#pragma endregion TRIBEUI