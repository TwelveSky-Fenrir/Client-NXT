#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#pragma region MIXSKILLUI

std::map<int, D3DXVECTOR2> mixskillStdMap;
int MIXSKILLUI::GetX(int imgId)
{
    std::map<int, D3DXVECTOR2>::iterator it = mixskillStdMap.find(imgId);
    if (it != mixskillStdMap.end())
        return (int)it->second.x;
    return 0;
}
int MIXSKILLUI::GetY(int imgId)
{
    std::map<int, D3DXVECTOR2>::iterator it = mixskillStdMap.find(imgId);
    if (it != mixskillStdMap.end())
        return (int)it->second.y;
    return 0;
}

void MIXSKILLUI::InitMap(int imgId, int x, int y)
{
    D3DXVECTOR2 m;
    m.x = (float)x;
    m.y = (float)y;
    mixskillStdMap.insert(std::make_pair(imgId, m));
}

BOOL MIXSKILLUI::Init(void)
{
    mActive = 0;
    mIndex = 0;
    mixskillStdMap.clear();
    MIXSKILLUI::InitMap(3917, 302, 274);
    MIXSKILLUI::InitMap(3918, 16, 165);
    MIXSKILLUI::InitMap(3919, 16, 165);
    MIXSKILLUI::InitMap(3920, 87, 165);
    MIXSKILLUI::InitMap(3921, 87, 165);
    MIXSKILLUI::InitMap(3922, 339, 165);
    MIXSKILLUI::InitMap(3923, 339, 165);
    MIXSKILLUI::InitMap(298, 397, 6);
    MIXSKILLUI::InitMap(3924, 59, -32);
    MIXSKILLUI::InitMap(3925, 59, -32);
    MIXSKILLUI::InitMap(3926, 59, -32);
    MIXSKILLUI::InitMap(3927, 7, -54);

    return 1;
}

void MIXSKILLUI::Free(void)
{
    mixskillStdMap.clear();
}

void MIXSKILLUI::InitForEnterZone(void)
{
    mActive = 0;
}

void MIXSKILLUI::Set(int tIndex)
{
    int i;

    if (mUTIL->CheckInfiniteBattleZone())
    {
        mBASICUI->Insert1(1352);
    }
    else
    {
        mActive = 1;
        mIndex = tIndex;
        for (i = 0; i < 4; ++i)
            bIsClick[i] = 0;
    }
}

void MIXSKILLUI::Off(void)
{
    if (mActive)
        mActive = 0;
}

BOOL MIXSKILLUI::LBUTTONDOWN(int mX, int mY)
{
    BOOL result;
    int tPosX, tPosY;
    int i;

    if (!mActive)
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3917]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3917]);
    for (i = 0; ; ++i)
    {
        if (i >= 14)
        {
            tPosY = uY + mMIXSKILLUI->GetY(3918);
            tPosX = uX + mMIXSKILLUI->GetX(3918);
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3918], tPosX, tPosY, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[0] = 1;
                result = 1;
            }
            else
            {
                tPosY = uY + mMIXSKILLUI->GetY(3920);
                tPosX = uX + mMIXSKILLUI->GetX(3920);
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3920], tPosX, tPosY, mX, mY))
                {
                    GSOUND::PlayClick();
                    bIsClick[1] = 1;
                    result = 1;
                }
                else
                {
                    tPosY = uY + mMIXSKILLUI->GetY(3922);
                    tPosX = uX + mMIXSKILLUI->GetX(3922);
                    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3922], tPosX, tPosY, mX, mY))
                    {
                        GSOUND::PlayClick();
                        bIsClick[2] = 1;
                        result = 1;
                    }
                    else
                    {
                        tPosY = uY + mMIXSKILLUI->GetY(298);
                        tPosX = uX + mMIXSKILLUI->GetX(298);
                        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], tPosX, tPosY, mX, mY))
                        {
                            GSOUND::PlayClick();
                            bIsClick[3] = 1;
                            result = 1;
                        }
                        else
                        {
                            result = GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3917], uX, uY, mX, mY);
                        }
                    }
                }
            }
            return result;
        }
        if (mMYINFO->mUseAvatar.aMixSkill[mIndex][i] >= 1 && mX > uX + 55 * (i % 5) + 19 && mX < uX + 55 * (i % 5) + 74 && mY > uY + 55 * (i / 5) + 41 && mY < uY + 55 * (i / 5) + 96)
            break;
    }
    GSOUND::PlayClick();
    if (!mMYINFO->mMoveZoneState)
       mTRANSFER->T_COSTUME_STATE_SEND(1, i);
    return 1;
}

BOOL MIXSKILLUI::LBUTTONUP(int mX, int mY)
{
    BOOL result;
    int tPosX, tPosY;

    if (!mActive)
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3917]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3917]);
    if (bIsClick[0])
    {
        bIsClick[0] = 0;
        mIndex = 0;
        tPosY = uY + mMIXSKILLUI->GetY(3918);
        tPosX = uX + mMIXSKILLUI->GetX(3918);
        GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3918], tPosX, tPosY, mX, mY);
        return 1;
    }
    if (bIsClick[1])
    {
        bIsClick[1] = 0;
        mIndex = 1;
        tPosY = uY + mMIXSKILLUI->GetY(3920);
        tPosX = uX + mMIXSKILLUI->GetX(3920);
        GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3920], tPosX, tPosY, mX, mY);
        return 1;
    }
    if (bIsClick[2])
    {
        bIsClick[2] = 0;
        tPosY = uY + mMIXSKILLUI->GetY(3922);
        tPosX = uX + mMIXSKILLUI->GetX(3922);
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3922], tPosX, tPosY, mX, mY))
            return 1;
        switch (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort)
        {
        case 41:
            return 1;
        case 2:
        case 32:
            mMYINFO->A001();
            break;
        case 1:
            break;
        default:
            return 1;
        }
        Use(1);
        result = 1;
    }
    else if (bIsClick[3])
    {
        bIsClick[3] = 0;
        tPosY = uY + mMIXSKILLUI->GetY(298);
        tPosX = uX + mMIXSKILLUI->GetX(298);
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], tPosX, tPosY, mX, mY))
            mMIXSKILLUI->Off();
        result = 1;
    }
    else
    {
        result = 0;
    }
    return result;
}

BOOL MIXSKILLUI::RBUTTONDOWN(int mX, int mY)
{
    return 0;
}

BOOL MIXSKILLUI::RBUTTONUP(int mX, int mY)
{
    return 0;
}

BOOL MIXSKILLUI::KEYBOARD(void)
{
    return 0;
}

void MIXSKILLUI::Draw(int mX, int mY)
{
    ITEM_INFO* v26;
    int i;
    int sX, sY;
    int tPosX, tPosY;

    if (mActive)
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3917]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3917]);
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3917], uX, uY, mX, mY))
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3917], uX, uY);
        for (i = 0; i < 14; ++i)
        {
            if (mMYINFO->mUseAvatar.aMixSkill[mIndex][i] >= 1)
            {
                sX = uX + 55 * (i % 5) + 19;
                sY = uY + 55 * (i / 5) + 41;
                v26 = mITEM->Search(mMYINFO->mUseAvatar.aMixSkill[mIndex][i]);
                if (v26)
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[v26->iDataNumber2D + 4499], sX, sY);
                    if (mPLAY->mAVATAR_OBJECT[0].mDATA.unk_625 == 1 && mIndex == 1)
                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2792], sX, sY);
                }
            }
        }
        if (bIsClick[0])
        {
            tPosY = uY + mMIXSKILLUI->GetY(3919);
            tPosX = uX + mMIXSKILLUI->GetX(3919);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3919], tPosX, tPosY);
        }
        else
        {
            tPosY = uY + mMIXSKILLUI->GetY(3918);
            tPosX = uX + mMIXSKILLUI->GetX(3918);
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3918], tPosX, tPosY, mX, mY))
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3918], tPosX, tPosY);
            }
        }
        if (bIsClick[1])
        {
            tPosY = uY + mMIXSKILLUI->GetY(3921);
            tPosX = uX + mMIXSKILLUI->GetX(3921);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3921], tPosX, tPosY);
        }
        else
        {
            tPosY = uY + mMIXSKILLUI->GetY(3920);
            tPosX = uX + mMIXSKILLUI->GetX(3920);
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3920], tPosX, tPosY, mX, mY))
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3920], tPosX, tPosY);
            }
        }
        if (bIsClick[2])
        {
            tPosY = uY + mMIXSKILLUI->GetY(3923);
            tPosX = uX + mMIXSKILLUI->GetX(3923);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3923], tPosX, tPosY);
        }
        else
        {
            tPosY = uY + mMIXSKILLUI->GetY(3922);
            tPosX = uX + mMIXSKILLUI->GetX(3922);
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3922], tPosX, tPosY, mX, mY))
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3922], tPosX, tPosY);
            }
        }
        if (bIsClick[3])
        {
            tPosY = uY + mMIXSKILLUI->GetY(298);
            tPosX = uX + mMIXSKILLUI->GetX(298);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], tPosX, tPosY);
        }
    }
}

BOOL MIXSKILLUI::DrawForRollover(int mX, int mY)
{
    int i;

    if (!mActive)
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3917]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3917]);
    for (i = 0; i < 14; ++i)
    {
        if (mMYINFO->mUseAvatar.aMixSkill[mIndex][i] >= 1 && mX > uX + 55 * (i % 5) + 19 && mX < uX + 55 * (i % 5) + 74 && mY > uY + 55 * (i / 5) + 41 && mY < uY + 55 * (i / 5) + 96)
        {
            mINVENUI->IsFindItem(mX, mY, mMYINFO->mUseAvatar.aMixSkill[mIndex][i], 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            return 1;
        }
    }
    return 0;
}

void MIXSKILLUI::Use(int a1)
{
    int i;

    for (i = 0; i < 14 && mMYINFO->mUseAvatar.aMixSkill[1][i] <= 0; ++i)
        ;
    if (i == 14)
    {
        mBASICUI->Insert1(2393);
    }
    else if (!mMYINFO->mMoveZoneState)
    {
       mTRANSFER->T_MIXSKILL_USE_SEND();
    }
}


#pragma endregion MIXSKILLUI
