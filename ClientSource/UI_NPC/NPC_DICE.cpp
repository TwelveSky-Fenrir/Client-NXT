#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC027
//dice
void NPCUI::Init_027( void )
{
    int i;

    nWorkIdx = 27;
    for ( i = 0; i < 100; ++i )
        bIsClick[i] = 0;
    mDiceState = 0;
    mDiceResult = -1;
    mDiceValue01 = -1;
    mDiceValue02 = 0;
    unkC4 = 0;
    unkC5 = 0;
    mDiceBetValue = 0;
    unkC7 = 0;
    unkC8 = 0;
    unkC9 = 0;
}

void NPCUI::LButtonDown_027( int mX, int mY )
{
    if (mDiceState == 0)
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3255]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3255]);
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3256], uX + 125, uY + 93, mX, mY))
        {
            bIsClick[0] = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3259], uX + 249, uY + 93, mX, mY))
        {
            bIsClick[1] = 1;
        }
    }
    else if (mDiceState == 1)
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3262]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3262]);
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[997], uX + 513, uY + 283, mX, mY))
        {
            bIsClick[0] = 1;
            bIsClick[1] = 0;
            bIsClick[2] = 0;
            bIsClick[3] = 0;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[998], uX + 553, uY + 283, mX, mY))
        {
            bIsClick[1] = 1;
            bIsClick[0] = 0;
            bIsClick[2] = 0;
            bIsClick[3] = 0;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[999], uX + 593, uY + 283, mX, mY))
        {
            bIsClick[2] = 1;
            bIsClick[0] = 0;
            bIsClick[1] = 0;
            bIsClick[3] = 0;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1000], uX + 633, uY + 283, mX, mY))
        {
            bIsClick[3] = 1;
            bIsClick[0] = 0;
            bIsClick[1] = 0;
            bIsClick[2] = 0;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1001], uX + 517, uY + 328, mX, mY))
        {
            bIsClick[4] = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1002], uX + 542, uY + 328, mX, mY))
        {
            bIsClick[5] = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[713], uX + 515, uY + 380, mX, mY))
        {
            mDiceValue01 = 0;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[713], uX + 594, uY + 380, mX, mY))
        {
            mDiceValue01 = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1491], uX + 522, uY + 457, mX, mY))
        {
            bIsClick[8] = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1005], uX + 581, uY + 457, mX, mY))
        {
            bIsClick[9] = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1007], uX + 639, uY + 457, mX, mY))
        {
            bIsClick[10] = 1;
        }
    }
}

void NPCUI::LButtonUp_027( int mX, int mY )
{
    int v27;

    v27 = mDiceValue02;
    if (mDiceState == 0)
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3255]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3255]);
        if (bIsClick[0])
        {
            bIsClick[0] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3256], uX + 125, uY + 93, mX, mY))
            {
                mDiceResult = 0;
                mDiceState = 1;
            }
        }
        else if (bIsClick[1])
        {
            bIsClick[1] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3259], uX + 249, uY + 93, mX, mY))
            {
                mDiceResult = 1;
                mDiceState = 1;
            }
        }
    }
    else if (mDiceState == 1)
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3262]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3262]);
        if (bIsClick[4])
        {
            bIsClick[4] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1001], uX + 517, uY + 328, mX, mY))
            {
                if (mDiceResult)
                {
                    if (mDiceResult == 1)
                    {
                        if (bIsClick[0])
                        {
                            v27 += 100000;
                        }
                        else if (bIsClick[1])
                        {
                            v27 += 500000;
                        }
                        else if (bIsClick[2])
                        {
                            v27 += 1000000;
                        }
                        else if (bIsClick[3])
                        {
                            v27 += 5000000;
                        }
                        if (v27 <= 10000000)
                        {
                            if (v27 <= mMYINFO->mUseAvatar.aMoney)
                            {
                                mDiceValue02 = v27;
                            }
                            else
                            {
                                mBASICUI->Insert1(1666);
                            }
                        }
                        else
                        {
                            mBASICUI->Insert1(1664);
                        }
                    }
                }
                else
                {
                    if (bIsClick[0])
                    {
                        ++v27;
                    }
                    else if (bIsClick[1])
                    {
                        v27 += 5;
                    }
                    else if (bIsClick[2])
                    {
                        v27 += 10;
                    }
                    else if (bIsClick[3])
                    {
                        v27 += 50;
                    }
                    if (v27 <= 100)
                    {
                        if (v27 <= mMYINFO->mUseAvatar.aKillOtherTribe)
                        {
                            mDiceValue02 = v27;
                        }
                        else
                        {
                            mBASICUI->Insert1(1667);
                        }
                    }
                    else
                    {
                        mBASICUI->Insert1(1665);
                    }
                }
            }
        }
        else if (bIsClick[5])
        {
            bIsClick[5] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1002], uX + 542, uY + 328, mX, mY))
            {
                if (mDiceResult)
                {
                    if (mDiceResult == 1)
                    {
                        if (bIsClick[0])
                        {
                            v27 -= 100000;
                        }
                        else if (bIsClick[1])
                        {
                            v27 -= 500000;
                        }
                        else if (bIsClick[2])
                        {
                            v27 -= 1000000;
                        }
                        else if (bIsClick[3])
                        {
                            v27 -= 5000000;
                        }
                        if (v27 >= 0)
                        {
                            mDiceValue02 = v27;
                        }
                        else
                        {
                            mBASICUI->Insert1(1668);
                        }
                    }
                }
                else
                {
                    if (bIsClick[0])
                    {
                        --v27;
                    }
                    else if (bIsClick[1])
                    {
                        v27 -= 5;
                    }
                    else if (bIsClick[2])
                    {
                        v27 -= 10;
                    }
                    else if (bIsClick[3])
                    {
                        v27 -= 50;
                    }
                    if (v27 >= 0)
                    {
                        mDiceValue02 = v27;
                    }
                    else
                    {
                        mBASICUI->Insert1(1669);
                    }
                }
            }
        }
        else if (bIsClick[6])
        {
            bIsClick[6] = 0;
            GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[713], uX + 515, uY + 380, mX, mY);
        }
        else if (bIsClick[7])
        {
            bIsClick[7] = 0;
            GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[713], uX + 594, uY + 380, mX, mY);
        }
        else if (bIsClick[8])
        {
            bIsClick[8] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1491], uX + 522, uY + 457, mX, mY))
            {
                if (mDiceValue02)
                {
                    if (!mDiceValue01 || mDiceValue01 == 1)
                    {
                        mDiceState = 2;
                        GSOUND::Play(&mGDATA->mSOUND_05[149], 0, 100, 1);
                        unkC5 = timeGetTime();
                    }
                    else
                    {
                        mBASICUI->Insert1(1663);
                    }
                }
                else if (mDiceResult)
                {
                    if (mDiceResult == 1)
                    {
                        mBASICUI->Insert1(1661);
                    }
                }
                else
                {
                    mBASICUI->Insert1(1662);
                }
            }
        }
        else if (bIsClick[9])
        {
            bIsClick[9] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1005], uX + 581, uY + 457, mX, mY))
            {
                mDiceValue02 = 0;
                mDiceValue01 = -1;
            }
        }
        else if (bIsClick[10])
        {
            bIsClick[10] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1007], uX + 639, uY + 457, mX, mY))
                OffForClickNPC();
        }
    }
}

void NPCUI::Draw_027( int mX, int mY )
{
    char tString[1000];
    int tPosX, tPosY;

    if (mDiceState == 0)
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3255]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3255]);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3255], uX, uY);
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3256], uX + 125, uY + 93, mX, mY))
        {
            if (bIsClick[0])
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3258], uX + 125, uY + 93);
            else
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3257], uX + 125, uY + 93);
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3259], uX + 249, uY + 93, mX, mY))
        {
            if (bIsClick[1])
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3261], uX + 249, uY + 93);
            else
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3260], uX + 249, uY + 93);
        }
    }
    else if (mDiceState >= 1 && mDiceState <= 4)
    {
        mDiceResult = mDiceResult;
        if (mDiceResult == 0)
        {
            uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3262]);
            uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3262]);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3262], uX, uY);
            tPosX = uX + 663;
            tPosY = uY + 333;
            sprintf(tString, "%d", mDiceValue02);
            mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString), tPosY, 3);
            tPosY = uY + 410;
            sprintf(tString, "%d", mMYINFO->mUseAvatar.aKillOtherTribe - mDiceValue02);
            mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString), tPosY, 3);
        }
        else if (mDiceResult == 1)
        {
            uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[1490]);
            uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[1490]);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1490], uX, uY);
            tPosX = uX + 663;
            tPosY = uY + 333;
            sprintf(tString, "%d", mDiceValue02);
            mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString), tPosY, 3);
            tPosY = uY + 410;
            sprintf(tString, "%d", mMYINFO->mUseAvatar.aMoney - mDiceValue02);
            mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString), tPosY, 3);
        }
        if (bIsClick[0])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[997], uX + 513, uY + 283);
        if (bIsClick[1])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[998], uX + 553, uY + 283);
        if (bIsClick[2])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[999], uX + 593, uY + 283);
        if (bIsClick[3])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1000], uX + 633, uY + 283);
        if (bIsClick[4])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1001], uX + 517, uY + 328);
        if (bIsClick[5])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1002], uX + 542, uY + 328);

        if (mDiceValue01 == 0)
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[713], uX + 515, uY + 380);
        else if (mDiceValue01 == 1)
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[713], uX + 594, uY + 380);

        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1491], uX + 522, uY + 457, mX, mY))
        {
            if (bIsClick[8])
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1492], uX + 522, uY + 457);
            else
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1491], uX + 522, uY + 457);
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1005], uX + 581, uY + 457, mX, mY))
        {
            if (bIsClick[9])
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1006], uX + 581, uY + 457);
            else
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1005], uX + 581, uY + 457);
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1007], uX + 639, uY + 457, mX, mY))
        {
            if (bIsClick[10])
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1008], uX + 639, uY + 457);
            else
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1007], uX + 639, uY + 457);
        }
        if (mDiceState == 2)
        {
            if (unkC4 > 24)
                unkC4 = 0;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[unkC4 + 1493], uX + 137, uY + 104);
            ++unkC4;
            if (timeGetTime() - unkC5 > 5000)
            {
                mDiceState = 3;
                mTRANSFER->T_DICE_BATTLE_SEND(mDiceResult, mDiceValue01, mDiceValue02);
            }
        }
        if (mDiceState == 4)
        {
            uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[1555]);
            uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[1555]);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1555], uX, uY);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[unkC7 + 1555], uX + 107, uY + 61);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[unkC8 + 1555], uX + 247, uY + 61);
            tPosX = uX + 240;
            tPosY = uY + 199;
            tPosX = tPosX - mUTIL->ReturnStringLength(mMESSAGE->Return(1659 - mDiceBetValue)) / 2;
            mUTIL->DrawFont2D(mMESSAGE->Return(1659 - mDiceBetValue), tPosX, tPosY, 3);
            tPosX = uX + 573;
            tPosY = uY + 200;
            sprintf(tString, "%d", mDiceBetValue * mDiceValue02);
            mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString), tPosY, 3);
            if (timeGetTime() - unkC9 > 3000)
            {
                if (mDiceResult)
                {
                    if (mDiceResult == 1)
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
        }
    }
}

void NPCUI::DrawForRollover_027( int mX, int mY )
{
}

#pragma endregion NPC027
