#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC061
//teleport at npc-guard
void NPCUI::Init_061( void )
{
    int i;

    if ( nInfo->nTribe - 2 != mMYINFO->mUseAvatar.aTribe )
    {
        mBASICUI->Insert1(143);
        return;
    }
    nWorkIdx = 61;
    for (i = 0; i < ARRAYSIZE(bIsClick); ++i)
        bIsClick[i] = 0;
    mTRANSFER->T_GET_ZONE_CONNECT_USER_SEND(84);
    mTRANSFER->T_GET_ZONE_CONNECT_USER_SEND(84);
    unkB00 = GetTickCount();
}

void NPCUI::LButtonDown_061( int mX, int mY )
{
    int i;

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[596]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[596]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 235, uY + 4, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
    }
    else
    {
        for ( i = 0; i < ReturnGuardMoveNum2(); ++i )
        {
            if ( ReturnGuardMoveZoneNumber2(i) && mX > uX + 37 && mX < uX + 217 && mY > uY + 18 * i + 9 && mY < uY + 18 * i + 21 )
            {
                GSOUND::PlayClick();
                bIsClick[i + 1] = 1;
                return;
            }
        }
    }
}

void NPCUI::LButtonUp_061( int mX, int mY )
{
    int tLevel = mMYINFO->mUseAvatar.aLevel2 + mMYINFO->mUseAvatar.aLevel1;
    float tCoord[3];
    int tZoneNumber;
    int i;

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[596]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[596]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 235, uY + 4, mX, mY ) )
            OffForClickNPC();
    }
    else
    {
        for ( i = 0; i < ReturnGuardMoveNum2(); ++i )
        {
            if ( bIsClick[i + 1] )
            {
                bIsClick[i + 1] = 0;
                if ( mX > uX + 37 && mX < uX + 217 && mY > uY + 18 * i + 9 && mY < uY + 18 * i + 21 )
                {
                    tZoneNumber = ReturnGuardMoveZoneNumber2(i);
                    if ( tZoneNumber )
                    {
                        if ( tLevel >= mZONEMAININFO->ReturnMinZoneLevelInfo(tZoneNumber) && tLevel <= mZONEMAININFO->ReturnMaxZoneLevelInfo(tZoneNumber) )
                        {
                            switch ( i )
                            {
                                #ifndef USE_FREE_ZONE101
                                case 1:
                                    if ( mMYINFO->mUseAvatar.aLevel2 <= 0 || mMYINFO->mUseAvatar.aZone101Time >= 1 )
                                        goto LABEL_55;
                                    goto LABEL_48;
                                case 2:
                                    if ( mMYINFO->mUseAvatar.aLevel2 <= 0 || mMYINFO->mUseAvatar.aZone101Time >= 1 )
                                        goto LABEL_55;
                                    goto LABEL_48;
                                case 3:
                                    if ( mMYINFO->mUseAvatar.aLevel2 <= 0 || mMYINFO->mUseAvatar.aZone101Time >= 1 )
                                        goto LABEL_55;
                                    goto LABEL_48;
                                case 4:
                                    if ( mMYINFO->mUseAvatar.aLevel2 > 0 && mMYINFO->mUseAvatar.aZone101Time < 1 )
                                        goto LABEL_48;
                                    goto LABEL_55;
                                case 5:
                                    if ( mMYINFO->mUseAvatar.aLevel2 <= 0 || mMYINFO->mUseAvatar.aZone101Time >= 1 )
                                        goto LABEL_55;
                                    goto LABEL_48;
                                case 6:
                                    if ( mMYINFO->mUseAvatar.aLevel2 > 0 && mMYINFO->mUseAvatar.aZone101Time < 1 )
                                        goto LABEL_48;
                                    goto LABEL_55;
                                case 7:
                                    if ( mMYINFO->mUseAvatar.aLevel2 <= 0 || mMYINFO->mUseAvatar.aZone101Time >= 1 )
                                        goto LABEL_55;
                                    goto LABEL_48;
                                case 8:
                                    if ( mMYINFO->mUseAvatar.aLevel2 > 0 && mMYINFO->mUseAvatar.aZone101Time < 1 )
                                        goto LABEL_48;
                                    goto LABEL_55;
                                case 9:
                                    if ( mMYINFO->mUseAvatar.aLevel2 <= 0 || mMYINFO->mUseAvatar.aZone101Time >= 1 )
                                        goto LABEL_55;
                                    LABEL_48:
                                    mBASICUI->Insert1(483);
                                    break;
                                #else
                            case 1://Solemn Ground
                            case 2://Odawa Cave 1st
                            case 3://Odawa Cave 2nd
                            case 4://Odawa Cave 3rd
                            case 5://Odawa Cave 4th
                            case 6://Odawa Cave 5th
                            case 7://Odawa Cave 6th
                            case 8://Odawa Cave 7th
                            case 9://Odawa Cave 8th
                                goto LABEL_55;
                                #endif
                                case 10:
                                case 11:
                                case 12:
                                case 13:
                                    if ( mMYINFO->mLoginPremium == 2 || mMYINFO->mUseAvatar.aPremium >= 1 || mMYINFO->mLoginPremium == 3 || mMYINFO->mUseAvatar.aZone126Time >= 1 )
                                        goto LABEL_55;
                                    mBASICUI->Insert1(814);
                                    break;
                                case 17:
                                    if (mMYINFO->mUseAvatar.aZone050Time2 >= 1)
                                        goto LABEL_55;
                                    mBASICUI->Insert1("[SYSTEM] No fishing time left.");
                                    break;
                                default:
                                    LABEL_55:
                                    if ( !mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, tZoneNumber, tCoord) )
                                        mZONEMOVEINFO->SetFirstCoord(tZoneNumber, tCoord);
                                    if ( !mMYINFO->mMoveZoneState )
                                    {
                                       mMYINFO->Teleport(6, 0, tZoneNumber, tCoord);
                                    }
                                    OffForClickNPC();
                                    break;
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
    }
}

void NPCUI::Draw_061( int mX, int mY )
{
    int tColorNumber;
    char tString[1000];
    int i;

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[596]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[596]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[596], uX, uY);
    if ( bIsClick[0] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 235, uY + 4);
    for ( i = 0; i < ReturnGuardMoveNum2(); ++i )
    {
        if ( ReturnGuardMoveZoneNumber2(i) )
        {
            if ( bIsClick[i + 1] )
            {
                tColorNumber = 2;
            }
            else if ( mX <= uX + 37 || mX >= uX + 217 || mY <= uY + 18 * i + 9 || mY >= uY + 18 * i + 21 )
            {
                tColorNumber = 1;
            }
            else
            {
                tColorNumber = 3;
            }
            strcpy(tString, ReturnGuardMoveContent2(i));
            mUTIL->DrawFont2D(tString, (uX + 127) - mUTIL->ReturnStringLength(tString) / 2, (uY + 18 * i + 9), tColorNumber);
            if ( ReturnGuardMoveZoneNumber2(i) == 84 && GetTickCount() - unkB00 > 3000 )
            {
                unkB00 = GetTickCount();
                mTRANSFER->T_GET_ZONE_CONNECT_USER_SEND(84);
            }
        }
    }
}

void NPCUI::DrawForRollover_061( int mX, int mY )
{
}

int NPCUI::ReturnGuardMoveNum2()
{
    int result = 0;

    switch ( mMYINFO->mPresentZoneNumber )
    {
    case 1:
        if ( mMYINFO->mUseAvatar.aTribe == 0 )
            result = 18;
        break;
    case 6:
        if ( mMYINFO->mUseAvatar.aTribe == 1 )
            result = 18;
        break;
    case 11:
        if ( mMYINFO->mUseAvatar.aTribe == 2 )
            result = 18;
        break;
    case 140:
        if ( mMYINFO->mUseAvatar.aTribe == 3 )
            result = 18;
        break;
    }
    return result;
}

char* NPCUI::ReturnGuardMoveContent2(int tIndex)
{
    int v2 = ReturnGuardMoveZoneNumber2(tIndex);
    mMoveZoneString2[0] = '\0';
    if (v2)
    {
        sprintf( mMoveZoneString2, "%s", mZONENAME->Return(v2) );
    }
    return mMoveZoneString2;
}

int guard2z[2][18][4] = {
{
    { 0, 0, 0, 0 },
    #ifdef __GOD__
    { 0, 0, 0, 0 },
    #else
    { 101, 102, 103, 167 },
    #endif
    { 104, 106, 108, 168 },
    { 105, 107, 109, 169 },
    { 0, 0, 0, 0 },//{ 110, 112, 114, 116 },
    { 0, 0, 0, 0 },//{ 111, 113, 115, 117 },
    { 0, 0, 0, 0 },//{ 251, 253, 255, 257 },
    { 0, 0, 0, 0 },//{ 252, 254, 256, 258 },
    { 0, 0, 0, 0 },//{ 259, 261, 263, 265 },
    { 0, 0, 0, 0 },//{ 260, 262, 264, 266 },
    { 126, 130, 134, 171 },
    { 127, 131, 135, 172 },
    { 128, 132, 136, 173 },
    { 129, 133, 137, 174 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },
    {   52,   52,   52,   52 }
}
,
{
    #ifdef __GOD__
    { 0, 0, 0, 0 },
    #else
    { 101, 102, 103, 167 },
    #endif
    { 104, 106, 108, 168 },
    { 105, 107, 109, 169 },
    { 110, 112, 114, 116 },
    { 111, 113, 115, 117 },
    #ifdef __GOD__
    { 251, 253, 255, 257 },
    { 252, 254, 256, 258 },
    { 259, 261, 263, 265 },
    { 260, 262, 264, 266 },
    { 210, 213, 216, 219 },
    { 211, 214, 217, 220 },
    { 212, 215, 218, 221 },
    {   0,   0,   0,   0 },
    {   0,   0,   0,   0 },//{  75,  75,  75,  75 },
    {  90,  90,  90,  90 },
    { 201, 201, 201, 201 },
    {   0,   0,   0,   0 }/*mMYINFO->mUseAvatar.aLevel2 == 12 && mMYINFO->mUseAvatar.aRebirthNum > 0 ReturnZone275TypeZoneNumber()*/
    #else
   { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }
    #endif
}
};
int NPCUI::ReturnGuardMoveZoneNumber2( int tIndex )
{
    if ( tIndex < 0 || tIndex > 17 )
    {
        return 0;
    }
    //if ( tIndex == 17 && mMYINFO->mUseAvatar.aLevel2 == 12 && mMYINFO->mUseAvatar.aRebirthNum > 0 )
    //{
    //    return NPCUI::ReturnZone275TypeZoneNumber();
    //}

    int tRet = -1;
    switch (mMYINFO->mPresentZoneNumber)
    {
    case 1:
        if (mMYINFO->mUseAvatar.aTribe == 0)
            tRet = 0;
        break;
    case 6:
        if (mMYINFO->mUseAvatar.aTribe == 1)
            tRet = 1;
        break;
    case 11:
        if (mMYINFO->mUseAvatar.aTribe == 2)
            tRet = 2;
        break;
    case 140:
        if (mMYINFO->mUseAvatar.aTribe == 3)
            tRet = 3;
        break;
    }
    if (tRet != -1)
    {
        return guard2z[mMYINFO->mUseAvatar.aLevel2 > 0 ? 1 : 0][tIndex][tRet];
    }
    return 0;
}

#pragma endregion NPC061
