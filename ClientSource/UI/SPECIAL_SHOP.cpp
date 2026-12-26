#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#pragma region SPECIAL_SHOPUI

BOOL SPECIAL_SHOPUI::Init(void)
{
    ZeroMemory( mSellItem, sizeof(mSellItem) );

    mSellItem[0] = 540;
    mSellItem[1] = 565;
    mSellItem[2] = 541;
    mSellItem[3] = 542;
    mSellItem[4] = 543;
    mSellItem[5] = 544;
    mSellItem[6] = 545;
    mSellItem[7] = 546;
    mSellItem[8] = 539;
    mSellItem[9] = 1240;
    mSellItem[10] = 1241;
    mSellItem[11] = 1244;
    mSellItem[12] = 1242;
    mSellItem[13] = 1243;

    return 1;
}

void SPECIAL_SHOPUI::Free(void)
{
}

void SPECIAL_SHOPUI::InitForEnterZone(void)
{
    mActive = 0;
}

void SPECIAL_SHOPUI::Set(void)
{
    mActive = 1;
    bIsClick = 0;
    mINVENUI->Set();
}

void SPECIAL_SHOPUI::Off(void)
{
    if (mActive)
        mActive = 0;
}

BOOL SPECIAL_SHOPUI::LBUTTONDOWN(int mX, int mY)
{
    BOOL result;
    ITEM_INFO* v6;
    int tSellIndex;

    if (!mActive)
        return 0;
    mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3419]);
    if (mINVENUI->LBUTTONDOWN(mX, mY))
        return 1;
    tSellIndex = SPECIAL_SHOPUI::GetSpecialShopIndex1(mX, mY);
    if (tSellIndex == -1)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick = 1;
            result = 1;
        }
        else
        {
            result = 0;
        }
    }
    else
    {
        GSOUND::PlayClick();
        v6 = mITEM->Search(mSellItem[tSellIndex]);
        if (v6)
        {
            if (v6->iSort == 2)
            {
                if ((mGXD->mKeyboardImmediateData[DIK_LSHIFT] & 0x80) != 0)
                    mCHOICEUI->Set(21, 0, 0, mSellItem[tSellIndex], 0, 0, 0, 0, 0, 1, mX - 52, mY - 72);
                else
                    mCHOICEUI->Set(21, 0, 0, mSellItem[tSellIndex], MAX_ITEM_DUPLICATION_NUM, 0, 0, 0, 0, 0, 0, 0);
            }
            else
            {
                mCHOICEUI->Set(21, 0, 0, mSellItem[tSellIndex], 0, 0, 0, 0, 0, 0, 0, 0);
            }
            result = 1;
        }
        else
        {
            result = 1;
        }
    }
    return result;
}

BOOL SPECIAL_SHOPUI::LBUTTONUP(int mX, int mY)
{
    if (!mActive)
        return 0;
    mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3419]);
    if (mINVENUI->LBUTTONUP(mX, mY))
        return 1;
    if (!bIsClick)
        return 0;
    bIsClick = 0;
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY))
        mSPECIAL_SHOPUI->Off();
    return 1;
}

BOOL SPECIAL_SHOPUI::RBUTTONDOWN(int mX, int mY)
{
    return 0;
}

BOOL SPECIAL_SHOPUI::RBUTTONUP(int mX, int mY)
{
    return 0;
}

BOOL SPECIAL_SHOPUI::KEYBOARD(void)
{
    return 0;
}

void SPECIAL_SHOPUI::Draw(int mX, int mY)
{
    ITEM_INFO* v6;
    int i;
    int v9;

    if (!mActive)
        return;

    v9 = 0;
    mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3419]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3419], uX, uY);
    for (i = 0; i < 28; ++i)
    {
        if (mSellItem[i] >= 1)
        {
            v6 = mITEM->Search(mSellItem[i]);
            if (v6)
            {
                v9 = v6->iDataNumber2D - 1;
                if (v6->iSort == 2 || v6->iSort == 7 || v6->iSort == 11)
                    Img2::Display(v9, uX + 52 * (i % 4) + 24, uY + 52 * (i / 4) + 50);
                else
                    Img2::Display(v9, uX + 52 * (i % 4) + 11, uY + 52 * (i / 4) + 37);
            }
        }
    }
    if (bIsClick)
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
}

BOOL SPECIAL_SHOPUI::DrawForRollover(int mX, int mY)
{
    int tSellIndex;

    if (!mActive)
        return 0;
    if (mINVENUI->DrawForRollover(mX, mY))
        return 1;
    tSellIndex = SPECIAL_SHOPUI::GetSpecialShopIndex1(mX, mY);
    if (tSellIndex == -1)
        return 0;
    mINVENUI->IsFindItem(mX, mY, mSellItem[tSellIndex], 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    return 1;
}

int SPECIAL_SHOPUI::GetSpecialShopIndex1(int mX, int mY)
{
    int i;

    mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3419]);
    for (i = 0; i < 28 && (mX < uX + 52 * (i % 4) + 11 || mX > uX + 52 * (i % 4) + 61 || mY < uY + 52 * (i / 4) + 37 || mY > uY + 52 * (i / 4) + 87); ++i)
        ;
    if (i == 28)
        return -1;
    if (mSellItem[i] <= 0)
        return -1;
    return i;
}

#pragma endregion SPECIAL_SHOPUI
