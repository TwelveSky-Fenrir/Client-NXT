#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#pragma region DRUNKUI

std::map<int, D3DXVECTOR2> drinkStdMap;
void DRUNKUI::InitMap(int tBottleId, int tXPos, int tYPos)
{
    D3DXVECTOR2 m;
    m.x = (float)tXPos;
    m.y = (float)tYPos;
    drinkStdMap.insert(std::make_pair(tBottleId, m));
}
int DRUNKUI::GetX(int tBottleId)
{
    std::map<int, D3DXVECTOR2>::iterator it = drinkStdMap.find(tBottleId);
    if (it != drinkStdMap.end())
        return (int)it->second.x;
    return 0;
}
int DRUNKUI::GetY(int tBottleId)
{
    std::map<int, D3DXVECTOR2>::iterator it = drinkStdMap.find(tBottleId);
    if (it != drinkStdMap.end())
        return (int)it->second.y;
    return 0;
}

BOOL DRUNKUI::Init(void)
{
    mActive = 0;

    drinkStdMap.clear();
    DRUNKUI::InitMap(3942, 25, -33);
    DRUNKUI::InitMap(3943, 25, -33);
    DRUNKUI::InitMap(3944, 25, -33);
    DRUNKUI::InitMap(3945, 357, 286);
    DRUNKUI::InitMap(3946, 158, 165);
    DRUNKUI::InitMap(3947, 158, 165);
    DRUNKUI::InitMap(3950, 229, 165);
    DRUNKUI::InitMap(3951, 229, 165);
    DRUNKUI::InitMap(3952, -26, -55);

    return 1;
}


void DRUNKUI::Free(void)
{
    drinkStdMap.clear();
}

void DRUNKUI::InitForEnterZone(void)
{
    mActive = 0;
}

void DRUNKUI::Set(void)
{
    int i;

    mActive = 1;
    for (i = 0; i < 4; ++i)
        bIsClick[i] = 0;
}

void DRUNKUI::Off(void)
{
    if (mActive)
        mActive = 0;
}

BOOL DRUNKUI::LBUTTONDOWN(int mX, int mY)
{
    BOOL result;
    int i;
    int tPosX, tPosY;

    if (!mActive)
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3945]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3945]);
    for (i = 0; i < 10; ++i)
    {
        if (mMYINFO->mUseAvatar.aBottle[i] >= 1 && mX > uX + 55 * (i % 5) + 19 && mX < uX + 55 * (i % 5) + 74 && mY > uY + 55 * (i / 5) + 41 && mY < uY + 55 * (i / 5) + 96)
        {
            GSOUND::PlayClick();
            mMYINFO->mBottleIndex = i;
            return 1;
        }
    }
    tPosY = uY + GetY(3946);
    tPosX = uX + GetX(3946);
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3946], tPosX, tPosY, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
        result = 1;
    }
    else
    {
        tPosY = uY + GetY(3950);
        tPosX = uX + GetX(3950);
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3950], tPosX, tPosY, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[2] = 1;
            result = 1;
        }
        else
        {
            result = GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3945], uX, uY, mX, mY);
        }
    }
    return result;
}

BOOL DRUNKUI::LBUTTONUP(int mX, int mY)
{
    BOOL result;
    int tPosX, tPosY;

    if (!mActive)
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3945]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3945]);
    if (bIsClick[0])
    {
        bIsClick[0] = 0;
        tPosY = uY + GetY(3946);
        tPosX = uX + GetX(3946);
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3946], tPosX, tPosY, mX, mY))
            Use(1, 1);
        result = 1;
    }
    else if (bIsClick[2])
    {
        bIsClick[2] = 0;
        tPosY = uY + GetY(3950);
        tPosX = uX + GetX(3950);
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3950], tPosX, tPosY, mX, mY))
            Off();
        result = 1;
    }
    else
    {
        result = 0;
    }
    return result;
}

BOOL DRUNKUI::RBUTTONDOWN(int mX, int mY)
{
    return 0;
}

BOOL DRUNKUI::RBUTTONUP(int mX, int mY)
{
    return 0;
}

BOOL DRUNKUI::KEYBOARD(void)
{
    return 0;
}

void DRUNKUI::Draw(int mX, int mY)
{
    ITEM_INFO* v19;
    char tString[1000];
    int i;
    int sX, sY;
    int tPosX, tPosY;

    if (mActive)
    {
        sY = 0;
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3945]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3945]);
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3945], uX, uY, mX, mY))
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3945], uX, uY);
        for (i = 0; i < 10; ++i)
        {
            if (mMYINFO->mUseAvatar.aBottle[i] >= 1)
            {
                sX = uX + 55 * (i % 5) + 19;
                sY = uY + 55 * (i / 5) + 41;
                v19 = mITEM->Search(mMYINFO->mUseAvatar.aBottle[i]);
                if (v19)
                {
                    Img2::Display(v19->iDataNumber2D - 1, sX, sY);
                    if (mMYINFO->mUseAvatar.aBottleIndex == i && mMYINFO->mUseAvatar.aBottleTime > 0)
                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2792], sX, sY);
                    if (mMYINFO->mBottleIndex == i)
                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2627], sX, sY);
                }
            }
        }
        if (bIsClick[0])
        {
            tPosY = uY + mDRUNKUI->GetY(3947);
            tPosX = uX + mDRUNKUI->GetX(3947);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3947], tPosX, tPosY);
        }
        else
        {
            tPosY = uY + mDRUNKUI->GetY(3946);
            tPosX = uX + mDRUNKUI->GetX(3946);
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3946], tPosX, tPosY, mX, mY))
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3946], tPosX, tPosY);
            }
        }
        if (bIsClick[2])
        {
            tPosY = uY + mDRUNKUI->GetY(3951);
            tPosX = uX + mDRUNKUI->GetX(3951);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3951], tPosX, tPosY);
        }
        else
        {
            tPosY = uY + mDRUNKUI->GetY(3950);
            tPosX = uX + mDRUNKUI->GetX(3950);
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3950], tPosX, tPosY, mX, mY))
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3950], tPosX, tPosY);
            }
        }
        for (i = 0; i < 10; ++i)
        {
            if (mMYINFO->mUseAvatar.aBottle[i])
            {
                sprintf(tString, "%d / %d", mMYINFO->mUseAvatar.aBottleCount[i], 30);
                sX = uX + 55 * (i % 5) + 44;
                sX = sX - mUTIL->ReturnStringLength(tString) / 2;
                sY = uY + 55 * (i / 5) + 77;
                mUTIL->DrawFont2D(tString, sX, sY, 1);
            }
        }
    }
}

BOOL DRUNKUI::DrawForRollover(int mX, int mY)
{
    int i;

    if (!mActive)
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3945]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3945]);
    for (i = 0; i < 10; ++i)
    {
        if (mMYINFO->mUseAvatar.aBottle[i] >= 1 && mX > uX + 55 * (i % 5) + 19 && mX < uX + 55 * (i % 5) + 74 && mY > uY + 55 * (i / 5) + 41 && mY < uY + 55 * (i / 5) + 96)
        {
            mINVENUI->IsFindItem(mX, mY, mMYINFO->mUseAvatar.aBottle[i], 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            return 1;
        }
    }
    return 0;
}

void DRUNKUI::Use(int tCheck, int tSkillNumber)
{
    if (mMYINFO->mBottleIndex < 0 || mMYINFO->mBottleIndex > 9)
    {
        if (tCheck)
        {
            mBASICUI->Insert1(2398);
        }
        return;
    }
    if (mMYINFO->mUseAvatar.aBottleCount[mMYINFO->mBottleIndex] < 1)
    {
        if (tCheck)
        {
            mBASICUI->Insert1(2399);
        }
        return;
    }
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 1)
    {
        if (!mMYINFO->mMoveZoneState)
        {
            if (!mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber || mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalAbsorbState)
            {
                mMYINFO->A016(tSkillNumber);
            }
            else
            {
                mBASICUI->Insert1(1186);
            }
        }
    }
    else if (tCheck)
    {
        mBASICUI->Insert1(925);
    }
}

//void DRUNKUI::Use2(int tCheck)
void sub_5BFB80(int tCheck)
{
    if (mMYINFO->mBottleIndex >= 0 && mMYINFO->mBottleIndex <= 9)
    {
        if (mMYINFO->mUseAvatar.aBottleCount[mMYINFO->mBottleIndex] < 30)
        {
            if (mMYINFO->mUseAvatar.aKillOtherTribe >= 10)
            {
                if (!mMYINFO->mMoveZoneState)
                   mTRANSFER->T_BOTTLE_STATE_SEND(1, mMYINFO->mBottleIndex);
            }
            else if (tCheck)
            {
                mBASICUI->Insert1(mMESSAGE->Return(871), mFONTCOLOR[0].mSystemColor[0]);
            }
        }
        else if (tCheck)
        {
            mBASICUI->Insert1(mMESSAGE->Return(2419), mFONTCOLOR[0].mSystemColor[0]);
        }
    }
    else if (tCheck)
    {
        mBASICUI->Insert1(mMESSAGE->Return(2398), mFONTCOLOR[0].mSystemColor[0]);
    }
}

#pragma endregion DRUNKUI
