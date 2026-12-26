#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#pragma region NPC020
//war teleport
void NPCUI::Init_020( void )
{
    int i;

    if ( nInfo->nTribe - 2 == mMYINFO->mUseAvatar.aTribe )
    {
        nWorkIdx = 20;
        for ( i = 0; i < 100; ++i )
            bIsClick[i] = 0;
        mTRANSFER->T_GET_ZONE_CONNECT_USER_SEND(84);
        mTRANSFER->T_GET_ZONE_CONNECT_USER_SEND(84);
        unkB00 = GetTickCount();
    }
    else
    {
        mBASICUI->Insert1(143);
    }
}

void NPCUI::LButtonDown_020( int mX, int mY )
{
    int i;

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[596]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[596]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 235, uY + 4, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
        return;
    }
    for (i = 0; i < ReturnGuardMoveNum(); ++i)
    {
        if (ReturnGuardMoveZoneNumber(i) && mX > uX + 37 && mX < uX + 217 && mY > uY + 18 * i + 9 && mY < uY + 18 * i + 21)
        {
            GSOUND::PlayClick();
            bIsClick[i + 1] = 1;
            return;
        }
    }
}

void NPCUI::LButtonUp_020( int mX, int mY )
{
    int tLevel = mMYINFO->mUseAvatar.aLevel2 + mMYINFO->mUseAvatar.aLevel1;
    int v50;
    float tCoord[3];
    int a3;
    int i, j;

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[596]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[596]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 235, uY + 4, mX, mY ) )
            OffForClickNPC();
        return;
    }

    for (i = 0; i < ReturnGuardMoveNum(); i++)
    {
        if (!bIsClick[i + 1])
            continue;

        bIsClick[i + 1] = 0;
        if (mX > uX + 37 && mX < uX + 217 && mY > uY + 18 * i + 9 && mY < uY + 18 * i + 21)
        {
            a3 = ReturnGuardMoveZoneNumber(i);
            if (a3)
            {
                if (tLevel >= mZONEMAININFO->ReturnMinZoneLevelInfo(a3) && tLevel <= mZONEMAININFO->ReturnMaxZoneLevelInfo(a3))
                {
                    switch (i)
                    {
                    case 1:
                        if (CheckPossibleMoveLevelBattleZone())
                            goto LABEL_117;
                        mBASICUI->Insert1(229);
                        return;
                    case 2:
                        if (CheckPossibleMoveLevelBattleZone2())
                            goto LABEL_117;
                        mBASICUI->Insert1(229);
                        return;
                    case 3:
                        if (mPLAY->mWorldInfo.mTribeSymbolBattle != 1)
                            goto LABEL_117;
                        mBASICUI->Insert1(229);
                        return;
                    case 4:
                        if (mPLAY->mWorldInfo.mZone194TypeState != 1)
                        {
                            mBASICUI->Insert1(229);
                            return;
                        }
                        goto LABEL_117;
                    case 7:
                        if (mMYINFO->mUseAvatar.aZone125Time >= 1)
                            goto LABEL_117;
                        mBASICUI->Insert1(484);
                        return;
                    case 8:
                        if (!CheckPossibleMoveZone175TypeZone())
                        {
                            mBASICUI->Insert1(229);
                            return;
                        }
                        if (mMYINFO->mUseAvatar.aZone175Time >= 1)
                            goto LABEL_117;
                        mBASICUI->Insert1(819);
                        return;
                    case 9:
                        if (!CheckPossibleMoveTotalLevelBattleZone())
                        {
                            mBASICUI->Insert1(229);
                            return;
                        }
                        goto LABEL_117;
                    case 24:
                        if (mPLAY->mWorldInfo.mZone200TypeState != 2)
                        {
                            mBASICUI->Insert1(229);
                            return;
                        }
                        goto LABEL_117;
                    case 25:
                        if (mPLAY->mWorldInfo.mZoneFFATypeState != 1)
                        {
                            mBASICUI->Insert1(229);
                            return;
                        }
                        goto LABEL_117;
                    case 10:
                        if (mMYINFO->mUseAvatar.aLevel2 < 12)
                        {
                            mBASICUI->Insert1(1221);
                            return;
                        }
                        if (mMYINFO->mUseAvatar.aZone234Time >= 1)
                            goto LABEL_117;
                        mBASICUI->Insert1(1222);
                        return;
                    case 11:
                        #ifndef USE_INSTANCE
                        if (!mPLAY->mWorldInfo.mZone241TypeState[mMYINFO->mUseAvatar.aRebirthNum])
                            goto LABEL_117;
                        if (mMYINFO->mUseAvatar.aRebirthNum == 6 && !mPLAY->mWorldInfo.mZone241TypeState[12])
                        {
                            a3 = 311;
                            goto LABEL_117;
                        }
                        if (mMYINFO->mUseAvatar.aRebirthNum != 12 || mPLAY->mWorldInfo.mZone241TypeState[13])
                        {
                            mBASICUI->Insert1(229);
                            return;
                        }
                        a3 = 312;
                        #else
                        if (mMYINFO->mUseAvatar.aZone241Time < 1 || mMYINFO->mUseAvatar.aRebirthNum < 1)
                        {
                            mBASICUI->Insert1(229);
                            return;
                        }
                        a3 = 325;
                        #endif
                        goto LABEL_117;
                    case 12:
                        if (mMYINFO->mUseAvatar.aMoney >= 1000000)
                        {
                            if (mPLAY->mConnectedUser[84] < 100)
                            {
                                mCBOXUI->Set(43, mMESSAGE->Return(1550), mMESSAGE->Return(1551));
                            }
                            else
                            {
                                mBASICUI->Insert1(1554);
                            }
                        }
                        else
                        {
                            mBASICUI->Insert1(214);
                        }
                        return;
                    case 13:
                        if (mMYINFO->mUseAvatar.aZone050Time >= 1)
                            goto LABEL_117;
                        mBASICUI->Insert1(1899);
                        return;
                    case 15:
                        if (mMYINFO->mUseAvatar.aKillOtherTribe >= 30)
                        {
                            mCBOXUI->Set(53, mMESSAGE->Return(1757), mMESSAGE->Return(1943));
                        }
                        else
                        {
                            mBASICUI->Insert1(965);
                        }
                        return;
                    case 16:
                        if (mMYINFO->mUseAvatar.aKillOtherTribe >= 10)
                        {
                            mCBOXUI->Set(55, mMESSAGE->Return(2062), mMESSAGE->Return(2063));
                        }
                        else
                        {
                            mBASICUI->Insert1(1414);
                        }
                        return;
                    case 17:
                        if (mMYINFO->mUseAvatar.aLevel2 >= 12)
                            goto LABEL_117;
                        return;
                    case 18:
                        if (mMYINFO->mUseAvatar.aLevel2 < 12 || mMYINFO->mUseAvatar.aRebirthNum < 12)
                            return;
                        if (mMYINFO->mUseAvatar.aBywonjiTime < 1)
                            goto LABEL_109;
                        goto LABEL_117;
                    case 19:
                        if (mMYINFO->mUseAvatar.aLevel2 < 12)
                            return;
                        if (mMYINFO->mUseAvatar.aBywonjiTime >= 1)
                            goto LABEL_117;
                        goto LABEL_109;
                    case 20:
                        if (mMYINFO->mUseAvatar.aChallengeNum <= 0)
                        {
                            mBASICUI->Insert1(229);
                            return;
                        }
                        if (mMYINFO->mUseAvatar.aRebirthNum != 12)
                            goto LABEL_117;
                        if (mPLAY->mWorldInfo.mZone241TypeState[14])
                        {
                            if (mPLAY->mWorldInfo.mZone241TypeState[15])
                            {
                                if (mPLAY->mWorldInfo.mZone241TypeState[16])
                                {
                                    if (mPLAY->mWorldInfo.mZone241TypeState[17])
                                    {
                                        if (mPLAY->mWorldInfo.mZone241TypeState[18])
                                        {
                                            if (mPLAY->mWorldInfo.mZone241TypeState[19])
                                            {
                                                mBASICUI->Insert1(229);
                                                return;
                                            }
                                            a3 = 330;
                                        }
                                        else
                                        {
                                            a3 = 329;
                                        }
                                    }
                                    else
                                    {
                                        a3 = 328;
                                    }
                                }
                                else
                                {
                                    a3 = 327;
                                }
                            }
                            else
                            {
                                a3 = 326;
                            }
                        }
                        else
                        {
                            a3 = 325;
                        }
                        goto LABEL_117;
                    case 21:
                        if (mMYINFO->mUseAvatar.aRebirthNum < 12)
                            goto LABEL_95;
                        if (mMYINFO->mUseAvatar.aGoldenLakeTime < 1)
                        {
                            mBASICUI->Insert1(2583);
                            return;
                        }
                        v50 = 0;
                        for (j = 0; j < 13; ++j)
                        {
                            if (mUTIL->ReturnItemSort(mMYINFO->mUseAvatar.aEquip[j][0]) == 1 || mUTIL->ReturnItemSort(mMYINFO->mUseAvatar.aEquip[j][0]) == 4)
                                ++v50;
                        }
                        if (v50 < 6)
                        {
                            mBASICUI->Insert1(2584);
                            return;
                        }
                        a3 = 339;
                        goto LABEL_117;
                    case 22:
                        if (mMYINFO->mUseAvatar.aRebirthNum < 12)
                        {
                        LABEL_95:
                            mBASICUI->Insert1(2323);
                            return;
                        }
                        if (mMYINFO->mUseAvatar.aBywonjiTime < 1)
                        {
                        LABEL_109:
                            mBASICUI->Insert1(2394);
                            return;
                        }
                        if (mMYINFO->mUseAvatar.aKillOtherTribe >= 100)
                            goto LABEL_117;
                        mBASICUI->Insert1(871);
                        break;
                    case 23:
                        if (mMYINFO->mUseAvatar.aLevel2 >= 1)
                        {
                            if (mMYINFO->mUseAvatar.aMammothRoad >= 1)
                            {
                            LABEL_117:
                                if (!mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, a3, tCoord))
                                    mZONEMOVEINFO->SetFirstCoord(a3, tCoord);
                                if (!mMYINFO->mMoveZoneState)
                                {
                                    mMYINFO->Teleport(6, 0, a3, tCoord);
                                }
                                OffForClickNPC();
                            }
                            else
                            {
                                mBASICUI->Insert1(2750);
                            }
                        }
                        else
                        {
                            mBASICUI->Insert1(2540);
                        }
                        break;
                    default:
                        goto LABEL_117;
                    }
                }
                else
                {
                    mBASICUI->Insert1(227);
                }
            }
        }
        return;

    }
}

void NPCUI::Draw_020( int mX, int mY )
{
    int tColorNumber;
    char tString[1000];
    int i;
    int tMoveZoneNumber;

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[596]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[596]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[596], uX, uY);
    if ( bIsClick[0] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 235, uY + 4);
    for ( i = 0; i < ReturnGuardMoveNum(); i++ )
    {
        tMoveZoneNumber = ReturnGuardMoveZoneNumber(i);
        if ( !tMoveZoneNumber )
            continue;

        if (bIsClick[i + 1])
        {
            tColorNumber = 2;
        }
        else if (mX <= uX + 37 || mX >= uX + 217 || mY <= uY + 18 * i + 9 || mY >= uY + 18 * i + 21)
        {
            tColorNumber = 1;
        }
        else
        {
            tColorNumber = 3;
        }
        strcpy(tString, ReturnGuardMoveContent(i));
        mUTIL->DrawFont2D(tString, (uX + 127) - mUTIL->ReturnStringLength(tString) / 2, (uY + 18 * i + 9), tColorNumber);
        if (tMoveZoneNumber == 84 && GetTickCount() - unkB00 > 3000)
        {
            unkB00 = GetTickCount();
            mTRANSFER->T_GET_ZONE_CONNECT_USER_SEND(84);
        }
    }
}

void NPCUI::DrawForRollover_020( int mX, int mY )
{
}

int NPCUI::ReturnGuardMoveNum()
{
    int result = 0;

    switch (mMYINFO->mPresentZoneNumber)
    {
    case 1:
        if (mMYINFO->mUseAvatar.aTribe == 0)
            result = 26;
        break;
    case 6:
        if (mMYINFO->mUseAvatar.aTribe == 1)
            result = 26;
        break;
    case 11:
        if (mMYINFO->mUseAvatar.aTribe == 2)
            result = 26;
        break;
    case 140:
        if (mMYINFO->mUseAvatar.aTribe == 3)
            result = 26;
        break;
    }
    return result;
}

char* NPCUI::ReturnGuardMoveContent(int tIndex)
{
    int v2 = ReturnGuardMoveZoneNumber(tIndex);
    mMoveZoneString[0] = '\0';
    if (v2)
    {
        sprintf( mMoveZoneString, "%s - %s", mZONENAME->Return(v2), mMESSAGE->Return( 225 ) );
    }
    return mMoveZoneString;
}

int NPCUI::ReturnGuardMoveZoneNumber(int tIndex)
{
    int result = 0;
    int tCase19 = 304;
    switch (mMYINFO->mPresentZoneNumber)
    {
    case 1:
        if (mMYINFO->mUseAvatar.aLevel2 < 1)
        {
            goto LABEL_L_M_WAR;
        }
        if (mMYINFO->mUseAvatar.aTribe != 0)
            return 0;
        goto LABEL_G_R_WAR;
    case 6:
        if (mMYINFO->mUseAvatar.aLevel2 < 1)
        {
            goto LABEL_L_M_WAR;
        }
        if (mMYINFO->mUseAvatar.aTribe != 1)
            return 0;
        goto LABEL_G_R_WAR;
    case 11:
        if (mMYINFO->mUseAvatar.aLevel2 < 1)
        {
            goto LABEL_L_M_WAR;
        }
        if (mMYINFO->mUseAvatar.aTribe != 2)
            return 0;
        goto LABEL_G_R_WAR;
    case 140:
        if (mMYINFO->mUseAvatar.aLevel2 < 1)
        {
            goto LABEL_L_M_WAR;
        }
        if (mMYINFO->mUseAvatar.aTribe != 3)
            return 0;
LABEL_G_R_WAR:
        switch (tIndex)
        {
        case 0:
            result = 0;
            break;
        case 1:
LABEL_172:
            result = ReturnLevelBattleZoneNumber();
            break;
        case 2:
LABEL_173:
            result = ReturnLevelBattleZoneNumber2();
            break;
        case 3:
LABEL_174:
            result = ReturnZone195TypeZoneNumber();
            break;
        case 4:
            if (mMYINFO->mUseAvatar.aLevel2 == 12)
                result = 194;
            break;
        case 5:
            result = 55;
            break;
        case 6:
            result = 89;
            break;
        case 7:
            result = 125;
            break;
        case 8:
LABEL_181:
            result = ReturnZone175TypeZoneNumber();
            break;
        case 9:
            result = ReturnZone267TypeZoneNumber();
            break;
        case 10:
            result = 234;
            break;
        case 11:
        #ifndef LNW33
            LABEL_184:
        #endif
            result = ReturnZone241TypeZoneNumber();
            break;
        case 12:
            result = 84;
            break;
        case 13:
            result = 118;
            break;
        case 14:
            result = 88;
            break;
        case 15:
            if (mMYINFO->mUseAvatar.aLevel2 == 12)
                result = 200;
            break;
        case 16:
            if (mMYINFO->mUseAvatar.aLevel2 == 12)
                result = 123;
            break;
        case 17:
            if (mMYINFO->mUseAvatar.aLevel2 == 12)
                result = 54;
            break;
        case 18:
            if (mMYINFO->mUseAvatar.aLevel2 == 12 && mMYINFO->mUseAvatar.aRebirthNum == 12)
                result = 302;
            break;
        case 19:
            if (mMYINFO->mUseAvatar.aLevel2 == 12)
                result = tCase19 + mMYINFO->mUseAvatar.aTribe;
            break;
        case 22:
            if (mMYINFO->mUseAvatar.aLevel2 == 12 && mMYINFO->mUseAvatar.aRebirthNum == 12)
                result = 341;
            break;
        case 23:
            if (mMYINFO->mUseAvatar.aLevel2 > 0)
                result = 345;
            break;
        case 25:
            if (mMYINFO->mUseAvatar.aLevel1 >= LV_M15 && mMYINFO->mUseAvatar.aLevel1 <= LV_M33 && mMYINFO->mUseAvatar.aLevel2 == 0)
            result = FFAMAPNUM;
            break;
        default:
            return 0;
        }
        return result;
    default:
        return 0;
    }

LABEL_L_M_WAR:
    result = 0;
    switch (tIndex)
    {
    case 0:
        break;
    case 1:
        goto LABEL_172;
    case 2:
        goto LABEL_173;
    case 3:
        goto LABEL_174;
    case 5:
        result = 55;
        break;
    case 6:
        result = 89;
        break;
    case 7:
        result = 125;
        break;
    case 8:
        goto LABEL_181;
    #ifndef LNW33
    case 9:
        goto LABEL_184;

    #else
    case 4:
        if (mMYINFO->mUseAvatar.aLevel1 == LV_M33 && mMYINFO->mUseAvatar.aLevel2 == 0)
            result = 194;
        break;
    case 9:
        result = ReturnZone267TypeZoneNumber();
        break;
    #endif

    case 24:
        if (mMYINFO->mUseAvatar.aLevel1 >= LV_M15 && mMYINFO->mUseAvatar.aLevel1 <= LV_M33 && mMYINFO->mUseAvatar.aLevel2 == 0)
            result = 200;
        break;
    case 25:
        if (mMYINFO->mUseAvatar.aLevel1 >= LV_M15 && mMYINFO->mUseAvatar.aLevel1 <= LV_M33 && mMYINFO->mUseAvatar.aLevel2 == 0)
            result = FFAMAPNUM;
        break;

    default:
        return 0;
    }
    return result;
}

int NPCUI::ReturnLevelBattleZoneNumber( void )
{
    int tLevel = mMYINFO->mUseAvatar.aLevel2 + mMYINFO->mUseAvatar.aLevel1;
    if (tLevel >= mZONEMAININFO->ReturnMinZoneLevelInfo(49) && tLevel <= mZONEMAININFO->ReturnMaxZoneLevelInfo(49))
        return 49;
    if (tLevel >= mZONEMAININFO->ReturnMinZoneLevelInfo(120) && tLevel <= mZONEMAININFO->ReturnMaxZoneLevelInfo(120))
        return 120;
    if (tLevel >= mZONEMAININFO->ReturnMinZoneLevelInfo(146) && tLevel <= mZONEMAININFO->ReturnMaxZoneLevelInfo(146))
        return 146;
    if (tLevel >= mZONEMAININFO->ReturnMinZoneLevelInfo(154) && tLevel <= mZONEMAININFO->ReturnMaxZoneLevelInfo(154))
        return 154;
    if (tLevel >= mZONEMAININFO->ReturnMinZoneLevelInfo(157) && tLevel <= mZONEMAININFO->ReturnMaxZoneLevelInfo(157))
        return 157;

    if (tLevel >= mZONEMAININFO->ReturnMinZoneLevelInfo(160) && tLevel <= mZONEMAININFO->ReturnMaxZoneLevelInfo(160))
        return 160;

    if (tLevel < mZONEMAININFO->ReturnMinZoneLevelInfo(295) || tLevel > mZONEMAININFO->ReturnMinZoneLevelInfo(295))
        return 0;
    //if (mMYINFO->mUseAvatar.aRebirthNum < 4)
    //    return 295;
    #ifndef WAR_REBIRTH_TOGETHER
    if (mMYINFO->mUseAvatar.aRebirthNum >= 7)
        return 296;
    #endif
    return 295;
}

int NPCUI::CheckPossibleMoveLevelBattleZone( void )
{
    int v1 = ReturnLevelBattleZoneNumber();
    switch (v1)
    {
    case 49:
        return mPLAY->mWorldInfo.mZone049TypeState[0] == 1;
    case 51:
        return mPLAY->mWorldInfo.mZone051TypeState[0] == 1;
    case 53:
        return mPLAY->mWorldInfo.mZone053TypeState[0] == 1;
    case 120:
        return mPLAY->mWorldInfo.mZone049TypeState[6] == 1;
    case 121:
        return mPLAY->mWorldInfo.mZone049TypeState[7] == 1;
    case 122:
        return mPLAY->mWorldInfo.mZone049TypeState[8] == 1;
    case 146:
        return mPLAY->mWorldInfo.mZone049TypeState[1] == 1;
    case 147:
        return mPLAY->mWorldInfo.mZone051TypeState[1] == 1;
    case 148:
        return mPLAY->mWorldInfo.mZone053TypeState[1] == 1;
    case 149:
        return mPLAY->mWorldInfo.mZone049TypeState[2] == 1;
    case 150:
        return mPLAY->mWorldInfo.mZone051TypeState[2] == 1;
    case 151:
        return mPLAY->mWorldInfo.mZone053TypeState[2] == 1;
    case 152:
        return mPLAY->mWorldInfo.mZone053TypeState[3] == 1;
    case 153:
        return mPLAY->mWorldInfo.mZone053TypeState[4] == 1;
    case 154:
        return mPLAY->mWorldInfo.mZone049TypeState[3] == 1;
    case 155:
        return mPLAY->mWorldInfo.mZone051TypeState[3] == 1;
    case 156:
        return mPLAY->mWorldInfo.mZone053TypeState[5] == 1;
    case 157:
        return mPLAY->mWorldInfo.mZone049TypeState[4] == 1;
    case 158:
        return mPLAY->mWorldInfo.mZone051TypeState[4] == 1;
    case 159:
        return mPLAY->mWorldInfo.mZone053TypeState[6] == 1;
    case 160:
        return mPLAY->mWorldInfo.mZone049TypeState[5] == 1;
    case 161:
        return mPLAY->mWorldInfo.mZone051TypeState[5] == 1;
    case 162:
        return mPLAY->mWorldInfo.mZone053TypeState[7] == 1;
    case 163:
        return mPLAY->mWorldInfo.mZone053TypeState[8] == 1;
    case 164:
        return mPLAY->mWorldInfo.mZone053TypeState[9] == 1;
    case 295:
        return mPLAY->mWorldInfo.mZone049TypeState[9] == 1;
    case 296:
        return mPLAY->mWorldInfo.mZone049TypeState[10] == 1;
    }
    return 0;
}

int NPCUI::CheckPossibleMoveLevelBattleZone2( void )
{
    int v1 = ReturnLevelBattleZoneNumber2();
    switch (v1)
    {
    //case 319:
    //case 320:
    //case 321:
    //case 322:
    //case 323:
    //    return mPLAY->mWorldInfo.mZone319TypeState[(v1-319)] == 1;
    case 153:
        return mPLAY->mWorldInfo.mZone053TypeState[4] == 1;
    case 164:
        return mPLAY->mWorldInfo.mZone053TypeState[9] == 1;
    }
    return 0;
}

int NPCUI::ReturnZone175TypeZoneNumber( void )
{
    int tLevel = mMYINFO->mUseAvatar.aLevel2 + mMYINFO->mUseAvatar.aLevel1;
    #ifndef LNW33
    if (tLevel < 70) return 0;
    if (tLevel < 113)
    {
            switch ( mMYINFO->mUseAvatar.aTribe )
            {
            case 0:
            case 1:
            case 2:
                return mMYINFO->mUseAvatar.aTribe + 175;
            }
            return 0;
    }
    #else
    if (tLevel < 145)
        return 0;
    #endif
    if (tLevel < 146)
        return mMYINFO->mUseAvatar.aTribe + 190;
    switch (mMYINFO->mUseAvatar.aTribe)
    {
    case 0:
    case 1:
    case 2:
        return mMYINFO->mUseAvatar.aTribe + 19;
    case 3:
        return 34;
    }
    return 0;
}

BOOL NPCUI::CheckPossibleMoveZone175TypeZone( void )
{
    switch ( NPCUI::ReturnZone175TypeZoneNumber() )
    {
    case 19: return mPLAY->mWorldInfo.mZone175TypeState[0][5] == 1;
    case 20: return mPLAY->mWorldInfo.mZone175TypeState[1][5] == 1;
    case 21: return mPLAY->mWorldInfo.mZone175TypeState[2][5] == 1;
    case 25: return mPLAY->mWorldInfo.mZone175TypeState[0][6] == 1;
    case 26: return mPLAY->mWorldInfo.mZone175TypeState[1][6] == 1;
    case 27: return mPLAY->mWorldInfo.mZone175TypeState[2][6] == 1;
    case 31: return mPLAY->mWorldInfo.mZone175TypeState[0][7] == 1;
    case 32: return mPLAY->mWorldInfo.mZone175TypeState[1][7] == 1;
    case 33: return mPLAY->mWorldInfo.mZone175TypeState[2][7] == 1;
    case 34: return mPLAY->mWorldInfo.mZone175TypeState[3][5] == 1;
    case 35: return mPLAY->mWorldInfo.mZone175TypeState[3][6] == 1;
    case 36: return mPLAY->mWorldInfo.mZone175TypeState[3][7] == 1;
    case 175: return mPLAY->mWorldInfo.mZone175TypeState[0][0] == 1;
    case 176: return mPLAY->mWorldInfo.mZone175TypeState[1][0] == 1;
    case 177: return mPLAY->mWorldInfo.mZone175TypeState[2][0] == 1;
    case 178: return mPLAY->mWorldInfo.mZone175TypeState[0][1] == 1;
    case 179: return mPLAY->mWorldInfo.mZone175TypeState[1][1] == 1;
    case 180: return mPLAY->mWorldInfo.mZone175TypeState[2][1] == 1;
    case 181: return mPLAY->mWorldInfo.mZone175TypeState[3][1] == 1;
    case 182: return mPLAY->mWorldInfo.mZone175TypeState[0][2] == 1;
    case 183: return mPLAY->mWorldInfo.mZone175TypeState[1][2] == 1;
    case 184: return mPLAY->mWorldInfo.mZone175TypeState[2][2] == 1;
    case 185: return mPLAY->mWorldInfo.mZone175TypeState[3][2] == 1;
    case 186: return mPLAY->mWorldInfo.mZone175TypeState[0][3] == 1;
    case 187: return mPLAY->mWorldInfo.mZone175TypeState[1][3] == 1;
    case 188: return mPLAY->mWorldInfo.mZone175TypeState[2][3] == 1;
    case 189: return mPLAY->mWorldInfo.mZone175TypeState[3][3] == 1;
    case 190: return mPLAY->mWorldInfo.mZone175TypeState[0][4] == 1;
    case 191: return mPLAY->mWorldInfo.mZone175TypeState[1][4] == 1;
    case 192: return mPLAY->mWorldInfo.mZone175TypeState[2][4] == 1;
    case 193: return mPLAY->mWorldInfo.mZone175TypeState[3][4] == 1;
    default: return 0;
    }
}

#ifndef LNW33
#define NO_PG
#endif
int NPCUI::ReturnZone195TypeZoneNumber( void )
{
#ifdef NO_PG
    return 0;
#else
    int tLevel = mMYINFO->mUseAvatar.aLevel1 + mMYINFO->mUseAvatar.aLevel2;

    #ifdef LNW33
    if( tLevel < LV_M1 )
        return 0;
    #endif

    if (tLevel >= LV_M1  && tLevel <= LV_M33 )
        return 196;
    if (tLevel >= 146 && tLevel <= 157)
        return 85;
    if (tLevel != 157)
        return 0;
    if (mMYINFO->mUseAvatar.aRebirthNum < 7)
        return 99;
    if (mMYINFO->mUseAvatar.aRebirthNum >= 13)
        return  0;
    return 100;
#endif
}

BOOL NPCUI::CheckPossibleMoveTotalLevelBattleZone( void )
{
    if ( mMYINFO->mUseAvatar.aLevel2 >= 1 )
    {
        if ( mPLAY->mWorldInfo.mZone267TypeState[2] == 1 )
            return 1;
    }
    else
    {
        if ( mMYINFO->mUseAvatar.aLevel1 >= 70 && mMYINFO->mUseAvatar.aLevel1 <= 112 && mPLAY->mWorldInfo.mZone267TypeState[0] == 1 )
            return 1;
        if ( mMYINFO->mUseAvatar.aLevel1 >= 113 && mMYINFO->mUseAvatar.aLevel1 <= 145 && mPLAY->mWorldInfo.mZone267TypeState[1] == 1 )
            return 1;
    }
    return 0;
}

int NPCUI::ReturnZone241TypeZoneNumber( void )
{
    int result = 0;
    
    #ifdef USE_INSTANCE
    if ( mMYINFO->mUseAvatar.aZone241Time <= 0 || mMYINFO->mUseAvatar.aRebirthNum <= 0 )
    {
        result = 0;
    }
    else
    {
        result = 325;
    }
    #else
    if ( mMYINFO->mUserSort >= 10 )
    {
        result = 0;
    }
    else if ( mMYINFO->mUseAvatar.aZone241Time <= 0 )
    {
        result = 0;
    }
    else
    {
        LABEL_0:
        switch ( mMYINFO->mUseAvatar.aRebirthNum )
        {
        case 1:
            result = 241;
            break;
        case 2:
            result = 242;
            break;
        case 3:
            result = 243;
            break;
        case 4:
            result = 244;
            break;
        case 5:
            result = 245;
            break;
        case 6:
            result = 246;
            break;
        case 7:
            result = 247;
            break;
        case 8:
            result = 248;
            break;
        case 9:
            result = 249;
            break;
        case 10:
            result = 292;
            break;
        case 11:
            result = 293;
            break;
        case 12:
            result = 294;
            break;
        default:
            result = 0;
            break;
        }
    }
    #endif
    return result;
}

int NPCUI::ReturnZone275TypeZoneNumber( void )
{
    int result = 0;

    switch ( mMYINFO->mPresentZoneNumber )
    {
    case 1:
        switch (mMYINFO->mUseAvatar.aRebirthNum)
        {
        case 1:
        case 2:
        case 3:
            result = 275;
            break;
        case 4:
        case 5:
        case 6:
            result = 279;
            break;
        case 7:
        case 8:
        case 9:
            result = 283;
            break;
        case 10:
        case 11:
        case 12:
            result = 287;
            break;
        }
        break;
    case 6:
        switch (mMYINFO->mUseAvatar.aRebirthNum)
        {
        case 1:
        case 2:
        case 3:
            result = 276;
            break;
        case 4:
        case 5:
        case 6:
            result = 280;
            break;
        case 7:
        case 8:
        case 9:
            result = 284;
            break;
        case 10:
        case 11:
        case 12:
            result = 288;
            break;
        }
        break;
    case 11:
        switch (mMYINFO->mUseAvatar.aRebirthNum)
        {
        case 1:
        case 2:
        case 3:
            result = 277;
            break;
        case 4:
        case 5:
        case 6:
            result = 281;
            break;
        case 7:
        case 8:
        case 9:
            result = 285;
            break;
        case 10:
        case 11:
        case 12:
            result = 289;
            break;
        }
        break;
    case 140:
        switch (mMYINFO->mUseAvatar.aRebirthNum)
        {
        case 1:
        case 2:
        case 3:
            result = 278;
            break;
        case 4:
        case 5:
        case 6:
            result = 282;
            break;
        case 7:
        case 8:
        case 9:
            result = 286;
            break;
        case 10:
        case 11:
        case 12:
            result = 290;
            break;
        }
        break;
    }
    return result;
}

int NPCUI::ReturnZone267TypeZoneNumber( void )
{
    //if ( mMYINFO->mUseAvatar.aRebirthNum <= 0 && mMYINFO->mUseAvatar.aLevel2 != 12 )
    //    return 269;
    //return 250;

    #ifndef LNW33
    if (mMYINFO->mUseAvatar.aLevel1 < 70) return 0;
    if (mMYINFO->mUseAvatar.aLevel1 < 113) return 267;

    #else

    if (mMYINFO->mUseAvatar.aLevel1 < LV_M1) return 0;

    #endif


    if (mMYINFO->mUseAvatar.aLevel2 < 1) return 268;
    if (mMYINFO->mUseAvatar.aRebirthNum < 1) return 269;
    return 250;
}

int NPCUI::ReturnLevelBattleZoneNumber2( void )
{
    //int tLevel = mMYINFO->mUseAvatar.aLevel2 + mMYINFO->mUseAvatar.aLevel1;
    //if ( tLevel >= mZONEMAININFO.ReturnMinZoneLevelInfo( 319 ) && tLevel <= mZONEMAININFO.ReturnMaxZoneLevelInfo( 319 ) )
    //{
    //    return 319;
    //}
    //if ( tLevel >= mZONEMAININFO.ReturnMinZoneLevelInfo( 320 ) && tLevel <= mZONEMAININFO.ReturnMaxZoneLevelInfo( 320 ) )
    //{
    //    return 320;
    //}
    //if ( tLevel >= mZONEMAININFO.ReturnMinZoneLevelInfo( 321 ) && tLevel <= mZONEMAININFO.ReturnMaxZoneLevelInfo( 321 ) )
    //{
    //    return 321;
    //}
    //if ( tLevel < mZONEMAININFO.ReturnMinZoneLevelInfo( 322 ) )
    //    return 0;
    //if ( tLevel > mZONEMAININFO.ReturnMinZoneLevelInfo( 322 ) )
    //    return 0;
    //if ( mMYINFO->mUseAvatar.aRebirthNum >= 7 )
    //    return 323;
    //return 322;
    //if (mMYINFO->mUseAvatar.aLevel1 < 106) return 0;
    //if (mMYINFO->mUseAvatar.aLevel1 < 113) return 153;
    //if (mMYINFO->mUseAvatar.aLevel1 < 143) return 0;
    //if (mMYINFO->mUseAvatar.aLevel2 < 1) return 164;
    return 0;
}

#pragma endregion NPC020
