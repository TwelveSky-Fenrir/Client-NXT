#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#pragma region NPC011
void NPCUI::Init_011( void )
{
    int i;

    nWorkIdx = 11;
    for ( i = 0; i < ARRAYSIZE(bIsClick); ++i )
        bIsClick[i] = 0;
}

void NPCUI::LButtonDown_011( int mX, int mY )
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
    for (i = 0; i < ReturnMoneyMoveNum(); ++i)
    {
        if (ReturnMoneyMoveZoneNumber(i) != mMYINFO->mPresentZoneNumber && mX > uX + 37 && mX < uX + 217 && mY > uY + 18 * i + 26 && mY < uY + 18 * i + 38)
        {
            GSOUND::PlayClick();
            bIsClick[i + 1] = 1;
            return;
        }
    }
}

void NPCUI::LButtonUp_011( int mX, int mY )
{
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
        return;
    }

    for (i = 0; i < ReturnMoneyMoveNum(); ++i)
    {
        if (!bIsClick[i + 1])
            continue;

        bIsClick[i + 1] = 0;
        if (mX > uX + 37 && mX < uX + 217 && mY > uY + 18 * i + 26 && mY < uY + 18 * i + 38)
        {
            tZoneNumber = ReturnMoneyMoveZoneNumber(i);
            if (!tZoneNumber)
                return;

            if (mMYINFO->mUseAvatar.aLevel1 < mZONEMAININFO->ReturnMinZoneLevelInfo(tZoneNumber) || mMYINFO->mUseAvatar.aLevel1 > mZONEMAININFO->ReturnMaxZoneLevelInfo(tZoneNumber))
            {
                mBASICUI->Insert1(227);
                return;
            }
            if (mMYINFO->mUseAvatar.aMoney < 1000)
            {
                mBASICUI->Insert1(214);
                return;
            }
            if (!mZONEMOVEINFO->ReturnNPCTelepoterCoord1(tZoneNumber, tCoord))
                return;

            switch (tZoneNumber)
            {
            case 50:
            case 52:
            case 170:
                if (mPLAY->mWorldInfo.mTribeSymbolBattle == 1)
                {
                    mBASICUI->Insert1(2042);
                    return;
                }
                if (mMYINFO->mUseAvatar.aZone050Time2 < 1)
                {
                    mBASICUI->Insert1(2014);
                    return;
                }
                if (mMYINFO->mUseAvatar.aLevel1 < 113 && !mMYINFO->mUseAvatar.aFishingZoneDate)
                {
                    mBASICUI->Insert1(2116);
                    return;
                }
                break;
            }
            if (!mMYINFO->mMoveZoneState)
            {
                mMYINFO->Teleport(5, 1000, tZoneNumber, tCoord);
            }
            OffForClickNPC();
        }
        return;
    }
}

void NPCUI::Draw_011( int mX, int mY )
{
    int tColorNumber;
    char tString[1000];
    int i;
    
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[596]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[596]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[596], uX, uY);
    if ( bIsClick[0] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 235, uY + 4);
    for ( i = 0; i < ReturnMoneyMoveNum(); ++i )
    {
        if ( ReturnMoneyMoveZoneNumber(i) != mMYINFO->mPresentZoneNumber )
        {
            if ( bIsClick[i + 1] )
            {
                tColorNumber = 2;
            }
            else if ( mX <= uX + 37 || mX >= uX + 217 || mY <= uY + 18 * i + 26 || mY >= uY + 18 * i + 38 )
            {
                tColorNumber = 1;
            }
            else
            {
                tColorNumber = 3;
            }
            strcpy(tString, ReturnMoneyMoveContent(i));
            mUTIL->DrawFont2D(tString, (uX + 127) - mUTIL->ReturnStringLength(tString) / 2, (uY + 18 * i + 26), tColorNumber);
        }
    }
}

void NPCUI::DrawForRollover_011( int mX, int mY )
{
}

int NPCUI::ReturnMoneyMoveNum( void )
{
    int result = 0;

    switch (mMYINFO->mUseAvatar.aTribe)
    {
    case 0:
        switch (mPLAY->ReturnAllianceTribe(mMYINFO->mUseAvatar.aTribe))
        {
        case -1:
            result = 8;
            break;
        case 0:
            result = 8;
            break;
        case 1:
            result = 14;
            break;
        case 2:
            result = 14;
            break;
        case 3:
            result = 12;
            break;
        }
        break;
    case 1:
        switch (mPLAY->ReturnAllianceTribe(mMYINFO->mUseAvatar.aTribe))
        {
        case -1:
            result = 8;
            break;
        case 0:
            result = 14;
            break;
        case 1:
            result = 8;
            break;
        case 2:
            result = 14;
            break;
        case 3:
            result = 12;
            break;
        }
        break;
    case 2:
        switch (mPLAY->ReturnAllianceTribe(mMYINFO->mUseAvatar.aTribe))
        {
        case -1:
            result = 8;
            break;
        case 0:
            result = 14;
            break;
        case 1:
            result = 14;
            break;
        case 2:
            result = 8;
            break;
        case 3:
            result = 12;
            break;
        }
        break;
    case 3:
        switch (mPLAY->ReturnAllianceTribe(mMYINFO->mUseAvatar.aTribe))
        {
        case -1:
            result = 6;
            break;
        case 0:
            result = 12;
            break;
        case 1:
            result = 12;
            break;
        case 2:
            result = 12;
            break;
        case 3:
            result = 6;
            break;
        }
        break;
    }
    return result;
}

char* NPCUI::ReturnMoneyMoveContent( int tMoveIndex )
{
    sprintf(mMoveZoneString, "%s %s (%s 1000)", mZONENAME->Return(NPCUI::ReturnMoneyMoveZoneNumber(tMoveIndex)), mMESSAGE->Return(225), mMESSAGE->Return(226) );
    return mMoveZoneString;
}

int NPCUI::ReturnMoneyMoveZoneNumber( int tMoveIndex )
{
    int result = 0;
    BOOL moveFishMap = FALSE;

    switch (mMYINFO->mUseAvatar.aTribe)
    {
    case 0:
        switch (mPLAY->ReturnAllianceTribe(mMYINFO->mUseAvatar.aTribe))
        {
        case -1:
            switch (tMoveIndex)
            {
            case 0:
                result = 37;
                break;
            case 1:
                result = 1;
                break;
            case 2:
                result = 2;
                break;
            case 3:
                result = 3;
                break;
            case 4:
                result = 4;
                break;
            case 5:
                result = 43;
                break;
            case 6:
                result = 56;
                break;
            case 7:
                moveFishMap = TRUE;
                break;
            }
            break;
        case 0:
            switch (tMoveIndex)
            {
            case 0:
                result = 37;
                break;
            case 1:
                result = 1;
                break;
            case 2:
                result = 2;
                break;
            case 3:
                result = 3;
                break;
            case 4:
                result = 4;
                break;
            case 5:
                result = 43;
                break;
            case 6:
                result = 56;
                break;
            case 7:
                moveFishMap = TRUE;
                break;
            }
            break;
        case 1:
            switch (tMoveIndex)
            {
            case 0:
                result = 37;
                break;
            case 1:
                result = 1;
                break;
            case 2:
                result = 2;
                break;
            case 3:
                result = 3;
                break;
            case 4:
                result = 4;
                break;
            case 5:
                result = 43;
                break;
            case 6:
                result = 56;
                break;
            case 7:
                result = 6;
                break;
            case 8:
                result = 7;
                break;
            case 9:
                result = 8;
                break;
            case 10:
                result = 9;
                break;
            case 11:
                result = 44;
                break;
            case 12:
                result = 57;
                break;
            case 13:
                moveFishMap = TRUE;
                break;
            }
            break;
        case 2:
            switch (tMoveIndex)
            {
            case 0:
                result = 37;
                break;
            case 1:
                result = 1;
                break;
            case 2:
                result = 2;
                break;
            case 3:
                result = 3;
                break;
            case 4:
                result = 4;
                break;
            case 5:
                result = 43;
                break;
            case 6:
                result = 56;
                break;
            case 7:
                result = 11;
                break;
            case 8:
                result = 12;
                break;
            case 9:
                result = 13;
                break;
            case 10:
                result = 14;
                break;
            case 11:
                result = 45;
                break;
            case 12:
                result = 58;
                break;
            case 13:
                moveFishMap = TRUE;
                break;
            }
            break;
        case 3:
            switch (tMoveIndex)
            {
            case 0:
                result = 37;
                break;
            case 1:
                result = 1;
                break;
            case 2:
                result = 2;
                break;
            case 3:
                result = 3;
                break;
            case 4:
                result = 4;
                break;
            case 5:
                result = 43;
                break;
            case 6:
                result = 56;
                break;
            case 7:
                result = 140;
                break;
            case 8:
                result = 141;
                break;
            case 9:
                result = 142;
                break;
            case 10:
                result = 143;
                break;
            case 11:
                moveFishMap = TRUE;
                break;
            }
            break;
        }
        break;
    case 1:
        switch (mPLAY->ReturnAllianceTribe(mMYINFO->mUseAvatar.aTribe))
        {
        case -1:
            switch (tMoveIndex)
            {
            case 0:
                result = 37;
                break;
            case 1:
                result = 6;
                break;
            case 2:
                result = 7;
                break;
            case 3:
                result = 8;
                break;
            case 4:
                result = 9;
                break;
            case 5:
                result = 44;
                break;
            case 6:
                result = 57;
                break;
            case 7:
                moveFishMap = TRUE;
                break;
            }
            break;
        case 0:
            switch (tMoveIndex)
            {
            case 0:
                result = 37;
                break;
            case 1:
                result = 6;
                break;
            case 2:
                result = 7;
                break;
            case 3:
                result = 8;
                break;
            case 4:
                result = 9;
                break;
            case 5:
                result = 44;
                break;
            case 6:
                result = 57;
                break;
            case 7:
                result = 1;
                break;
            case 8:
                result = 2;
                break;
            case 9:
                result = 3;
                break;
            case 10:
                result = 4;
                break;
            case 11:
                result = 43;
                break;
            case 12:
                result = 56;
                break;
            case 13:
                moveFishMap = TRUE;
                break;
            }
            break;
        case 1:
            switch (tMoveIndex)
            {
            case 0:
                result = 37;
                break;
            case 1:
                result = 6;
                break;
            case 2:
                result = 7;
                break;
            case 3:
                result = 8;
                break;
            case 4:
                result = 9;
                break;
            case 5:
                result = 44;
                break;
            case 6:
                result = 57;
                break;
            case 7:
                moveFishMap = TRUE;
                break;
            }
            break;
        case 2:
            switch (tMoveIndex)
            {
            case 0:
                result = 37;
                break;
            case 1:
                result = 6;
                break;
            case 2:
                result = 7;
                break;
            case 3:
                result = 8;
                break;
            case 4:
                result = 9;
                break;
            case 5:
                result = 44;
                break;
            case 6:
                result = 57;
                break;
            case 7:
                result = 11;
                break;
            case 8:
                result = 12;
                break;
            case 9:
                result = 13;
                break;
            case 10:
                result = 14;
                break;
            case 11:
                result = 45;
                break;
            case 12:
                result = 58;
                break;
            case 13:
                moveFishMap = TRUE;
                break;
            }
            break;
        case 3:
            switch (tMoveIndex)
            {
            case 0:
                result = 37;
                break;
            case 1:
                result = 6;
                break;
            case 2:
                result = 7;
                break;
            case 3:
                result = 8;
                break;
            case 4:
                result = 9;
                break;
            case 5:
                result = 44;
                break;
            case 6:
                result = 57;
                break;
            case 7:
                result = 140;
                break;
            case 8:
                result = 141;
                break;
            case 9:
                result = 142;
                break;
            case 10:
                result = 143;
                break;
            case 11:
                moveFishMap = TRUE;
                break;
            }
            break;
        }
        break;
    case 2:
        switch (mPLAY->ReturnAllianceTribe(mMYINFO->mUseAvatar.aTribe))
        {
        case -1:
            switch (tMoveIndex)
            {
            case 0:
                result = 37;
                break;
            case 1:
                result = 11;
                break;
            case 2:
                result = 12;
                break;
            case 3:
                result = 13;
                break;
            case 4:
                result = 14;
                break;
            case 5:
                result = 45;
                break;
            case 6:
                result = 58;
                break;
            case 7:
                moveFishMap = TRUE;
                break;
            }
            break;
        case 0:
            switch (tMoveIndex)
            {
            case 0:
                result = 37;
                break;
            case 1:
                result = 11;
                break;
            case 2:
                result = 12;
                break;
            case 3:
                result = 13;
                break;
            case 4:
                result = 14;
                break;
            case 5:
                result = 45;
                break;
            case 6:
                result = 58;
                break;
            case 7:
                result = 1;
                break;
            case 8:
                result = 2;
                break;
            case 9:
                result = 3;
                break;
            case 10:
                result = 4;
                break;
            case 11:
                result = 43;
                break;
            case 12:
                result = 56;
                break;
            case 13:
                moveFishMap = TRUE;
                break;
            }
            break;
        case 1:
            switch (tMoveIndex)
            {
            case 0:
                result = 37;
                break;
            case 1:
                result = 11;
                break;
            case 2:
                result = 12;
                break;
            case 3:
                result = 13;
                break;
            case 4:
                result = 14;
                break;
            case 5:
                result = 45;
                break;
            case 6:
                result = 58;
                break;
            case 7:
                result = 6;
                break;
            case 8:
                result = 7;
                break;
            case 9:
                result = 8;
                break;
            case 10:
                result = 9;
                break;
            case 11:
                result = 44;
                break;
            case 12:
                result = 57;
                break;
            case 13:
                moveFishMap = TRUE;
                break;
            }
            break;
        case 2:
            switch (tMoveIndex)
            {
            case 0:
                result = 37;
                break;
            case 1:
                result = 11;
                break;
            case 2:
                result = 12;
                break;
            case 3:
                result = 13;
                break;
            case 4:
                result = 14;
                break;
            case 5:
                result = 45;
                break;
            case 6:
                result = 58;
                break;
            case 7:
                moveFishMap = TRUE;
                break;
            }
            break;
        case 3:
            switch (tMoveIndex)
            {
            case 0:
                result = 37;
                break;
            case 1:
                result = 11;
                break;
            case 2:
                result = 12;
                break;
            case 3:
                result = 13;
                break;
            case 4:
                result = 14;
                break;
            case 5:
                result = 45;
                break;
            case 6:
                result = 58;
                break;
            case 7:
                result = 140;
                break;
            case 8:
                result = 141;
                break;
            case 9:
                result = 142;
                break;
            case 10:
                result = 143;
                break;
            case 11:
                moveFishMap = TRUE;
                break;
            }
            break;
        }
        break;
    case 3:
        switch (mPLAY->ReturnAllianceTribe(mMYINFO->mUseAvatar.aTribe))
        {
        case -1:
            switch (tMoveIndex)
            {
            case 0:
                result = 37;
                break;
            case 1:
                result = 140;
                break;
            case 2:
                result = 141;
                break;
            case 3:
                result = 142;
                break;
            case 4:
                result = 143;
                break;
            case 5:
                moveFishMap = TRUE;
                break;
            }
            break;
        case 0:
            switch (tMoveIndex)
            {
            case 0:
                result = 37;
                break;
            case 1:
                result = 140;
                break;
            case 2:
                result = 141;
                break;
            case 3:
                result = 142;
                break;
            case 4:
                result = 143;
                break;
            case 5:
                result = 1;
                break;
            case 6:
                result = 2;
                break;
            case 7:
                result = 3;
                break;
            case 8:
                result = 4;
                break;
            case 9:
                result = 43;
                break;
            case 10:
                result = 56;
                break;
            case 11:
                moveFishMap = TRUE;
                break;
            }
            break;
        case 1:
            switch (tMoveIndex)
            {
            case 0:
                result = 37;
                break;
            case 1:
                result = 140;
                break;
            case 2:
                result = 141;
                break;
            case 3:
                result = 142;
                break;
            case 4:
                result = 143;
                break;
            case 5:
                result = 6;
                break;
            case 6:
                result = 7;
                break;
            case 7:
                result = 8;
                break;
            case 8:
                result = 9;
                break;
            case 9:
                result = 44;
                break;
            case 10:
                result = 57;
                break;
            case 11:
                moveFishMap = TRUE;
                break;
            }
            break;
        case 2:
            switch (tMoveIndex)
            {
            case 0:
                result = 37;
                break;
            case 1:
                result = 140;
                break;
            case 2:
                result = 141;
                break;
            case 3:
                result = 142;
                break;
            case 4:
                result = 143;
                break;
            case 5:
                result = 11;
                break;
            case 6:
                result = 12;
                break;
            case 7:
                result = 13;
                break;
            case 8:
                result = 14;
                break;
            case 9:
                result = 45;
                break;
            case 10:
                result = 58;
                break;
            case 11:
                moveFishMap = TRUE;
                break;
            }
            break;
        case 3:
            switch (tMoveIndex)
            {
            case 0:
                result = 37;
                break;
            case 1:
                result = 140;
                break;
            case 2:
                result = 141;
                break;
            case 3:
                result = 142;
                break;
            case 4:
                result = 143;
                break;
            case 5:
                moveFishMap = TRUE;
                break;
            }
            break;
        }
        break;
    }

    if (moveFishMap)
    {
        if (mMYINFO->mUseAvatar.aLevel1 >= 113)
        {
            if (mMYINFO->mUseAvatar.aLevel1 >= 146 || mMYINFO->mUseAvatar.aLevel2)
                result = 170;
            else
                result = 52;
        }
        else
        {
            result = 50;
        }
    }

    return result;
}

#pragma endregion NPC011
