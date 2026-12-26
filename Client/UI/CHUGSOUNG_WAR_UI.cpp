#include "H01_Platform.h"
#include "H07_GUI.h"

#pragma region CHUGSOUNG_WAR_UI

BOOL CHUGSOUNG_WAR_UI::Init(void)
{
    return 1;
}

void CHUGSOUNG_WAR_UI::Free(void)
{
}

void CHUGSOUNG_WAR_UI::InitForEnterZone(void)
{
    mActive = 0;
}

void CHUGSOUNG_WAR_UI::Set(int tIndex)
{
    int i;

    mActive = 1;
    for (i = 0; i < ARRAYSIZE(bIsClick); i++)
        bIsClick[i] = 0;
    mTypeIndex = tIndex;
}

void CHUGSOUNG_WAR_UI::Off()
{
    if (mActive)
        mActive = 0;
}

BOOL CHUGSOUNG_WAR_UI::LBUTTONDOWN(int mX, int mY)
{
    if (!mActive)
        return 0;
    if (mTypeIndex == 1)
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3719]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3719]);
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 441, uY + 7, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[0] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3720], uX + 90, uY + 94, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[1] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3722], uX + 203, uY + 94, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[2] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3724], uX + 316, uY + 94, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[3] = 1;
            return 1;
        }
    }
    else if (mTypeIndex == 2)
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3726]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3726]);
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1600], uX + 269, uY + 443, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[0] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 207, uY + 60, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[1] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 207, uY + 120, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[2] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 207, uY + 180, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[3] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 523, uY + 60, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[4] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 523, uY + 120, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[5] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 523, uY + 180, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[6] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 207, uY + 269, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[7] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 207, uY + 329, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[8] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 207, uY + 389, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[9] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 523, uY + 269, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[10] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 523, uY + 329, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[11] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 523, uY + 389, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[12] = 1;
            return 1;
        }
    }
    return 0;
}

BOOL CHUGSOUNG_WAR_UI::LBUTTONUP(int mX, int mY)
{
    ITEM_INFO* v24;
    ITEM_INFO* v27;
    char tString[1000] = {0};
    ITEM_INFO* v30;

    if (!mActive)
        return 0;
    if (mTypeIndex != 1)
    {
        if (mTypeIndex == 2)
        {
            uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3726]);
            uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3726]);
            if (bIsClick[0])
            {
                bIsClick[0] = 0;
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1600], uX + 269, uY + 443, mX, mY))
                    mCHUGSOUNG_WAR_UI->Off();
                return 1;
            }
            if (bIsClick[1])
            {
                bIsClick[1] = 0;
                if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 207, uY + 60, mX, mY))
                    return 1;
                mWarIndex = 2;
                if (mCHUGSOUNG_WAR_UI->IsUpChugSoungWar(mWarIndex))
                {
                    mCBOXUI->Set(77, 2262, aEmptyChar);
                }
                return 1;
            }
            if (bIsClick[2])
            {
                bIsClick[2] = 0;
                if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 207, uY + 120, mX, mY))
                    return 1;
                mWarIndex = 3;
                if (mCHUGSOUNG_WAR_UI->IsUpChugSoungWar(mWarIndex))
                {
                    mCBOXUI->Set(77, 2262, aEmptyChar);
                }
                return 1;
            }
            if (bIsClick[3])
            {
                bIsClick[3] = 0;
                if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 207, uY + 180, mX, mY))
                    return 1;
                mWarIndex = 4;
                if (mCHUGSOUNG_WAR_UI->IsUpChugSoungWar(mWarIndex))
                {
                    mCBOXUI->Set(77, 2262, aEmptyChar);
                }
                return 1;
            }
            if (bIsClick[4])
            {
                bIsClick[4] = 0;
                if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 523, uY + 60, mX, mY))
                    return 1;
                mWarIndex = 7;
                if (mCHUGSOUNG_WAR_UI->IsUpChugSoungWar(mWarIndex))
                {
                    mCBOXUI->Set(77, 2262, aEmptyChar);
                }
                return 1;
            }
            if (bIsClick[5])
            {
                bIsClick[5] = 0;
                if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 523, uY + 120, mX, mY))
                    return 1;
                mWarIndex = 8;
                if (mCHUGSOUNG_WAR_UI->IsUpChugSoungWar(mWarIndex))
                {
                    mCBOXUI->Set(77, 2262, aEmptyChar);
                }
                return 1;
            }
            if (bIsClick[6])
            {
                bIsClick[6] = 0;
                if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 523, uY + 180, mX, mY))
                    return 1;
                mWarIndex = 9;
                if (mCHUGSOUNG_WAR_UI->IsUpChugSoungWar(mWarIndex))
                {
                    mCBOXUI->Set(77, 2262, aEmptyChar);
                }
                return 1;
            }
            if (bIsClick[7])
            {
                bIsClick[7] = 0;
                if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 207, uY + 269, mX, mY))
                    return 1;
                mWarIndex = 12;
                if (mCHUGSOUNG_WAR_UI->IsUpChugSoungWar(mWarIndex))
                {
                    mCBOXUI->Set(77, 2262, aEmptyChar);
                }
                return 1;
            }
            if (bIsClick[8])
            {
                bIsClick[8] = 0;
                if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 207, uY + 329, mX, mY))
                    return 1;
                mWarIndex = 13;
                if (mCHUGSOUNG_WAR_UI->IsUpChugSoungWar(mWarIndex))
                {
                    mCBOXUI->Set(77, 2262, aEmptyChar);
                }
                return 1;
            }
            if (bIsClick[9])
            {
                bIsClick[9] = 0;
                if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 207, uY + 389, mX, mY))
                    return 1;
                mWarIndex = 14;
                if (mCHUGSOUNG_WAR_UI->IsUpChugSoungWar(mWarIndex))
                {
                    mCBOXUI->Set(77, 2262, aEmptyChar);
                }
                return 1;
            }
            if (bIsClick[10])
            {
                bIsClick[10] = 0;
                if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 523, uY + 269, mX, mY))
                    return 1;
                mWarIndex = 141;
                if (mCHUGSOUNG_WAR_UI->IsUpChugSoungWar(mWarIndex))
                {
                    mCBOXUI->Set(77, 2262, aEmptyChar);
                }
                return 1;
            }
            if (bIsClick[11])
            {
                bIsClick[11] = 0;
                if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 523, uY + 329, mX, mY))
                    return 1;
                mWarIndex = 142;
                if (mCHUGSOUNG_WAR_UI->IsUpChugSoungWar(mWarIndex))
                {
                    mCBOXUI->Set(77, 2262, aEmptyChar);
                }
                return 1;
            }
            if (bIsClick[12])
            {
                bIsClick[12] = 0;
                if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 523, uY + 389, mX, mY))
                    return 1;
                mWarIndex = 143;
                if (mCHUGSOUNG_WAR_UI->IsUpChugSoungWar(mWarIndex))
                {
                    mCBOXUI->Set(77, 2262, aEmptyChar);
                }
                return 1;
            }
        }
        return 0;
    }
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3719]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3719]);
    if (bIsClick[0])
    {
        bIsClick[0] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 441, uY + 7, mX, mY))
            mCHUGSOUNG_WAR_UI->Off();
        return 1;
    }
    if (bIsClick[1])
    {
        bIsClick[1] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3720], uX + 90, uY + 94, mX, mY))
            return 1;
        if (mCHUGSOUNG_WAR_UI->IsMakeChugSoungWar(1))
        {
            v30 = mITEM->Search(665);
            if (!v30)
                return 1;
            sprintf(tString, mMESSAGE->Return(2998), v30->iName);
            mCBOXUI->Set(74, tString, aEmptyChar);
        }
        return 1;
    }
    if (bIsClick[2])
    {
        bIsClick[2] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3722], uX + 203, uY + 94, mX, mY))
            return 1;
        if (mCHUGSOUNG_WAR_UI->IsMakeChugSoungWar(2))
        {
            v27 = mITEM->Search(665);
            if (!v27)
                return 1;
            sprintf(tString, mMESSAGE->Return(2998), v27->iName);
            mCBOXUI->Set(75, tString, aEmptyChar);
        }
        return 1;
    }
    if (!bIsClick[3])
        return 0;
    bIsClick[3] = 0;
    if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3724], uX + 316, uY + 94, mX, mY))
        return 1;
    if (mCHUGSOUNG_WAR_UI->IsMakeChugSoungWar(3))
    {
        v24 = mITEM->Search(665);
        if (!v24)
            return 1;
        sprintf(tString, mMESSAGE->Return(2998), v24->iName);
        mCBOXUI->Set(76, tString, aEmptyChar);
    }
    return 1;
}

BOOL CHUGSOUNG_WAR_UI::RBUTTONDOWN(int mX, int mY)
{
    return 0;
}

BOOL CHUGSOUNG_WAR_UI::RBUTTONUP(int mX, int mY)
{
    return 0;
}

BOOL CHUGSOUNG_WAR_UI::KEYBOARD(void)
{
    return 0;
}

void CHUGSOUNG_WAR_UI::Draw(int mX, int mY)
{
    int sX, sY;
    int i,j,k,l;

    if (!mActive)
        return;

    sX = mMYINFO->mScreenXSize / 2;
    sY = mMYINFO->mScreenYSize / 2;
    if (mTypeIndex == 1)
    {
        uX = sX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3719]) / 2;
        uY = sY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3719]) / 2;
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3719], uX, uY);
        if (bIsClick[0])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 441, uY + 7);
        if (bIsClick[1])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3721], uX + 90, uY + 94);
        if (bIsClick[2])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3723], uX + 203, uY + 94);
        if (bIsClick[3])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3725], uX + 316, uY + 94);
    }
    else if (mTypeIndex == 2)
    {
        uX = sX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3726]) / 2;
        uY = sY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3726]) / 2;
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3726], uX, uY);
        if (bIsClick[0])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1601], uX + 269, uY + 443);

        int tTowerIndex, tTowerState, tTowerType;
        char* towerName = NULL; int towerNameLength = 0;
        char* ConstructingText = NULL; int ConstructingLength = 0;
        char* DestroyingText = NULL; int DestroyingLength = 0;
        char* TowerPhase = NULL; int TowerPhaseLength = 0;
        char* AttackingText = NULL; int AttackingLength = 0;
        for (i = 0; i < 3; i++)
        {
            tTowerIndex = mCHUGSOUNG_WAR_UI->ZoneIndex(i + 2);
            if (tTowerIndex != -1)
            {
                if (bIsClick[i + 1])
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3729], uX + 207, uY + 60 * i + 60);
                if (mState1Tower[tTowerIndex] > 0)
                {
                    tTowerState = mState1Tower[tTowerIndex] / 100;
                    tTowerType = mState1Tower[tTowerIndex] % 100;
                    towerName = mMESSAGE->Return(tTowerType + 2249);
                    towerNameLength = mUTIL->ReturnStringLength(towerName);
                    if (towerNameLength > 0)
                    {
                        sY = uY + 60 * i + 63;
                        sX = uX + 161;
                        sX = sX - towerNameLength / 2;
                        mUTIL->DrawFont2D(towerName, sX, sY, 1);
                    }
                    if (tTowerState == 1 || tTowerState == 3 || tTowerState == 5 || tTowerState == 7)
                    {
                        ConstructingText = mMESSAGE->Return(2263);
                        ConstructingLength = mUTIL->ReturnStringLength(ConstructingText);
                        if (ConstructingLength > 0)
                        {
                            sY = uY + 60 * i + 64;
                            sX = uX + 309;
                            sX = sX - ConstructingLength / 2;
                            mUTIL->DrawFont2D(ConstructingText, sX, sY, 1);
                        }
                    }
                    else if (tTowerState == 9)
                    {
                        DestroyingText = mMESSAGE->Return(2264);
                        DestroyingLength = mUTIL->ReturnStringLength(DestroyingText);
                        if (DestroyingLength > 0)
                        {
                            sY = uY + 60 * i + 64;
                            sX = uX + 309;
                            sX = sX - DestroyingLength / 2;
                            mUTIL->DrawFont2D(DestroyingText, sX, sY, 1);
                        }
                    }
                    else if (mState2Tower[tTowerIndex] <= -1)
                    {
                        if (tTowerState == 2 || tTowerState == 4 || tTowerState == 6 || tTowerState == 8)
                        {
                            TowerPhase = mMESSAGE->Return(tTowerState / 2 + 181);
                            TowerPhaseLength = mUTIL->ReturnStringLength(TowerPhase);
                            if (TowerPhaseLength > 0)
                            {
                                sY = uY + 60 * i + 64;
                                sX = uX + 309;
                                sX = sX - mUTIL->ReturnStringLength( mMESSAGE->Return(tTowerState / 2 + 182) ) / 2;
                                mUTIL->DrawFont2D(TowerPhase, sX, sY, 1);
                            }
                        }
                    }
                    else
                    {
                        AttackingText = mMESSAGE->Return(2276);
                        AttackingLength = mUTIL->ReturnStringLength(AttackingText);
                        if (AttackingLength > 0)
                        {
                            sY = uY + 60 * i + 64;
                            sX = uX + 309;
                            sX = sX - mUTIL->ReturnStringLength( mMESSAGE->Return(2264) ) / 2;
                            mUTIL->DrawFont2D(AttackingText, sX, sY, 1);
                        }
                    }
                }
            }
        }
        for (j = 0; j < 3; j++)
        {
            tTowerIndex = mCHUGSOUNG_WAR_UI->ZoneIndex(j + 7);
            if (tTowerIndex != -1)
            {
                if (bIsClick[j + 4])
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3729], uX + 523, uY + 60 * j + 60);
                if (mState1Tower[tTowerIndex] > 0)
                {
                    tTowerState = mState1Tower[tTowerIndex] / 100;
                    tTowerType = mState1Tower[tTowerIndex] % 100;
                    towerName = mMESSAGE->Return(tTowerType + 2249);
                    towerNameLength = mUTIL->ReturnStringLength(towerName);
                    if (towerNameLength > 0)
                    {
                        sY = uY + 60 * j + 63;
                        sX = uX + 477;
                        sX = sX - towerNameLength / 2;
                        mUTIL->DrawFont2D(towerName, sX, sY, 1);
                    }
                    if (tTowerState == 1 || tTowerState == 3 || tTowerState == 5 || tTowerState == 7)
                    {
                        ConstructingText = mMESSAGE->Return(2263);
                        ConstructingLength = mUTIL->ReturnStringLength(ConstructingText);
                        if (ConstructingLength > 0)
                        {
                            sY = uY + 60 * j + 64;
                            sX = uX + 625;
                            sX = sX - ConstructingLength / 2;
                            mUTIL->DrawFont2D(ConstructingText, sX, sY, 1);
                        }
                    }
                    else if (tTowerState == 9)
                    {
                        DestroyingText = mMESSAGE->Return(2264);
                        DestroyingLength = mUTIL->ReturnStringLength(DestroyingText);
                        if (DestroyingLength > 0)
                        {
                            sY = uY + 60 * j + 64;
                            sX = uX + 625;
                            sX = sX - DestroyingLength / 2;
                            mUTIL->DrawFont2D(DestroyingText, sX, sY, 1);
                        }
                    }
                    else if (mState2Tower[tTowerIndex] <= -1)
                    {
                        if (tTowerState == 2 || tTowerState == 4 || tTowerState == 6 || tTowerState == 8)
                        {
                            TowerPhase = mMESSAGE->Return(tTowerState / 2 + 181);
                            TowerPhaseLength = mUTIL->ReturnStringLength(TowerPhase);
                            if (TowerPhaseLength > 0)
                            {
                                sY = uY + 60 * j + 64;
                                sX = uX + 625;
                                sX = sX - mUTIL->ReturnStringLength( mMESSAGE->Return(tTowerState / 2 + 182) ) / 2;
                                mUTIL->DrawFont2D(TowerPhase, sX, sY, 1);
                            }
                        }
                    }
                    else
                    {
                        AttackingText = mMESSAGE->Return(2276);
                        AttackingText = mMESSAGE->Return(2264);
                        AttackingLength = mUTIL->ReturnStringLength(AttackingText);
                        if (AttackingLength > 0)
                        {
                            sY = uY + 60 * i + 64;
                            sX = uX + 309;
                            sX = sX - mUTIL->ReturnStringLength( mMESSAGE->Return(2264) ) / 2;
                            mUTIL->DrawFont2D(AttackingText, sX, sY, 1);
                        }
                    }
                }
            }
        }
        for (k = 0; k < 3; k++)
        {
            tTowerIndex = mCHUGSOUNG_WAR_UI->ZoneIndex(k + 12);
            if (tTowerIndex != -1)
            {
                if (bIsClick[k + 7])
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3729], uX + 207, uY + 60 * k + 269);
                if (mState1Tower[tTowerIndex] > 0)
                {
                    tTowerState = mState1Tower[tTowerIndex] / 100;
                    tTowerType = mState1Tower[tTowerIndex] % 100;
                    towerName = mMESSAGE->Return(tTowerType + 2249);
                    towerNameLength = mUTIL->ReturnStringLength(towerName);
                    if (towerNameLength > 0)
                    {
                        sY = uY + 60 * k + 272;
                        sX = uX + 161;
                        sX = sX - towerNameLength / 2;
                        mUTIL->DrawFont2D(towerName, sX, sY, 1);
                    }
                    if (tTowerState == 1 || tTowerState == 3 || tTowerState == 5 || tTowerState == 7)
                    {
                        ConstructingText = mMESSAGE->Return(2263);
                        ConstructingLength = mUTIL->ReturnStringLength(ConstructingText);
                        if (ConstructingLength > 0)
                        {
                            sY = uY + 60 * k + 273;
                            sX = uX + 309;
                            sX = sX - ConstructingLength / 2;
                            mUTIL->DrawFont2D(ConstructingText, sX, sY, 1);
                        }
                    }
                    else if (tTowerState == 9)
                    {
                        DestroyingText = mMESSAGE->Return(2264);
                        DestroyingLength = mUTIL->ReturnStringLength(DestroyingText);
                        if (DestroyingLength > 0)
                        {
                            sY = uY + 60 * k + 273;
                            sX = uX + 309;
                            sX = sX - DestroyingLength / 2;
                            mUTIL->DrawFont2D(DestroyingText, sX, sY, 1);
                        }
                    }
                    else if (mState2Tower[tTowerIndex] <= -1)
                    {
                        if (tTowerState == 2 || tTowerState == 4 || tTowerState == 6 || tTowerState == 8)
                        {
                            TowerPhase = mMESSAGE->Return(tTowerState / 2 + 181);
                            TowerPhaseLength = mUTIL->ReturnStringLength(TowerPhase);
                            if (TowerPhaseLength > 0)
                            {
                                sY = uY + 60 * k + 273;
                                sX = uX + 309;
                                sX = sX - mUTIL->ReturnStringLength( mMESSAGE->Return(tTowerState / 2 + 182) ) / 2;
                                mUTIL->DrawFont2D(TowerPhase, sX, sY, 1);
                            }
                        }
                    }
                    else
                    {
                        AttackingText = mMESSAGE->Return(2276);
                        AttackingLength = mUTIL->ReturnStringLength(AttackingText);
                        if (AttackingLength > 0)
                        {
                            sY = uY + 60 * k + 273;
                            sX = uX + 309;
                            sX = sX - mUTIL->ReturnStringLength(mMESSAGE->Return(2264)) / 2;
                            mUTIL->DrawFont2D(AttackingText, sX, sY, 1);
                        }
                    }
                }
            }
        }
        for (l = 0; l < 3; l++)
        {
            tTowerIndex = mCHUGSOUNG_WAR_UI->ZoneIndex(l + 141);
            if (tTowerIndex != -1)
            {
                if (bIsClick[l + 10])
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3729], uX + 523, uY + 60 * l + 269);
                if (mState1Tower[tTowerIndex] > 0)
                {
                    tTowerState = mState1Tower[tTowerIndex] / 100;
                    tTowerType = mState1Tower[tTowerIndex] % 100;
                    towerName = mMESSAGE->Return(tTowerType + 2249);
                    towerNameLength = mUTIL->ReturnStringLength(towerName);
                    if (towerNameLength > 0)
                    {
                        sY = uY + 60 * l + 272;
                        sX = uX + 477;
                        sX = sX - towerNameLength / 2;
                        mUTIL->DrawFont2D(towerName, sX, sY, 1);
                    }
                    if (tTowerState == 1 || tTowerState == 3 || tTowerState == 5 || tTowerState == 7)
                    {
                        ConstructingText = mMESSAGE->Return(2263);
                        ConstructingLength = mUTIL->ReturnStringLength(ConstructingText);
                        if (ConstructingLength > 0)
                        {
                            sY = uY + 60 * l + 273;
                            sX = uX + 625;
                            sX = sX - ConstructingLength / 2;
                            mUTIL->DrawFont2D(ConstructingText, sX, sY, 1);
                        }
                    }
                    else if (tTowerState == 9)
                    {
                        DestroyingText = mMESSAGE->Return(2264);
                        DestroyingLength = mUTIL->ReturnStringLength(DestroyingText);
                        if (DestroyingLength > 0)
                        {
                            sY = uY + 60 * l + 273;
                            sX = uX + 625;
                            sX = sX - DestroyingLength / 2;
                            mUTIL->DrawFont2D(DestroyingText, sX, sY, 1);
                        }
                    }
                    else if (mState2Tower[tTowerIndex] <= -1)
                    {
                        if (tTowerState == 2 || tTowerState == 4 || tTowerState == 6 || tTowerState == 8)
                        {
                            TowerPhase = mMESSAGE->Return(tTowerState / 2 + 181);
                            TowerPhaseLength = mUTIL->ReturnStringLength(TowerPhase);
                            if (TowerPhaseLength > 0)
                            {
                                sY = uY + 60 * l + 273;
                                sX = uX + 625;
                                sX = sX - mUTIL->ReturnStringLength(mMESSAGE->Return(tTowerState / 2 + 182)) / 2;
                                mUTIL->DrawFont2D(TowerPhase, sX, sY, 1);
                            }
                        }
                    }
                    else
                    {
                        AttackingText = mMESSAGE->Return(2276);
                        AttackingLength = mUTIL->ReturnStringLength(AttackingText);
                        if (AttackingLength > 0)
                        {
                            sY = uY + 60 * l + 273;
                            sX = uX + 625;
                            sX = sX - mUTIL->ReturnStringLength(mMESSAGE->Return(2264)) / 2;
                            mUTIL->DrawFont2D(AttackingText, sX, sY, 1);
                        }
                    }
                }
            }
        }
    }
}

BOOL CHUGSOUNG_WAR_UI::DrawForRollover(int mX, int mY)
{
    int l;
    int k;
    int j;
    int i;

    if (!mActive)
        return 0;
    if (mTypeIndex == 1)
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3719]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3719]);
        if (!bIsClick[1] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3720], uX + 90, uY + 94, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3720], uX + 90, uY + 94);
            return 1;
        }
        if (!bIsClick[2] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3722], uX + 203, uY + 94, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3722], uX + 203, uY + 94);
            return 1;
        }
        if (!bIsClick[3] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3724], uX + 316, uY + 94, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3724], uX + 316, uY + 94);
            return 1;
        }
    }
    else if (mTypeIndex == 2)
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3726]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3726]);
        if (!bIsClick[0] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1600], uX + 269, uY + 443, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1600], uX + 269, uY + 443);
            return 1;
        }
        for (i = 0; i < 3; ++i)
        {
            if (!bIsClick[i + 1] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 207, uY + 60 * i + 60, mX, mY))
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3728], uX + 207, uY + 60 * i + 60);
                return 1;
            }
        }
        for (j = 0; j < 3; ++j)
        {
            if (!bIsClick[j + 4] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 523, uY + 60 * j + 60, mX, mY))
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3728], uX + 523, uY + 60 * j + 60);
                return 1;
            }
        }
        for (k = 0; k < 3; ++k)
        {
            if (!bIsClick[k + 7] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 207, uY + 60 * k + 269, mX, mY))
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3728], uX + 207, uY + 60 * k + 269);
                return 1;
            }
        }
        for (l = 0; l < 3; ++l)
        {
            if (!bIsClick[l + 10] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3728], uX + 523, uY + 60 * l + 269, mX, mY))
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3728], uX + 523, uY + 60 * l + 269);
                return 1;
            }
        }
    }
    return 0;
}

BOOL CHUGSOUNG_WAR_UI::IsMakeChugSoungWar(int tIndex)
{
    BOOL result;
    int i;
    int v19;
    int v20;

    if (mPLAY->ReturnTribeRole(mMYINFO->mUseAvatar.aName, mMYINFO->mUseAvatar.aTribe) == 1 || mPLAY->ReturnTribeRole(mMYINFO->mUseAvatar.aName, mMYINFO->mUseAvatar.aTribe) == 2)
    {
        if (mCHUGSOUNG_WAR_UI->IsMyTribeZone(mMYINFO->mPresentZoneNumber, mMYINFO->mUseAvatar.aTribe))
        {
            v20 = mCHUGSOUNG_WAR_UI->ZoneIndex(mMYINFO->mPresentZoneNumber);
            if (v20 == -1)
            {
                mBASICUI->Insert1(2261);
                result = 0;
            }
            else if (mState1Tower[v20] <= 0)
            {
                v19 = 0;
                for (i = 0; i < 12; i++)
                {
                    if (mState1Tower[i] % 100 == tIndex)
                    {
                        if (3 * mMYINFO->mUseAvatar.aTribe <= i && 3 * mMYINFO->mUseAvatar.aTribe + 2 >= i)
                        {
                            mBASICUI->Insert1(2260);
                            return 0;
                        }
                        if (mState1Tower[i] / 100 != 9)
                            ++v19;
                        if (v19 >= 3)
                        {
                            mBASICUI->Insert1(2258);
                            return 0;
                        }
                    }
                }
                result = 1;
            }
            else if (mState1Tower[v20] / 100 == 9)
            {
                mBASICUI->Insert1(2279);
                result = 0;
            }
            else
            {
                if (tIndex == mState1Tower[v20] % 100)
                    mBASICUI->Insert1(2244);
                else
                    mBASICUI->Insert1(2278);
                result = 0;
            }
        }
        else
        {
            mBASICUI->Insert1(2304);
            result = 0;
        }
    }
    else
    {
        mBASICUI->Insert1(842);
        result = 0;
    }
    return result;
}

BOOL CHUGSOUNG_WAR_UI::IsUpChugSoungWar(int tZoneNumber)
{
    BOOL result;
    int v16;
    int v17;

    if (mMYINFO->mPresentZoneNumber != tZoneNumber)
    {
        mBASICUI->Insert1(2275);
        return 0;
    }
    if (!IsMyTribeZone(tZoneNumber, mMYINFO->mUseAvatar.aTribe) || (v17 = mCHUGSOUNG_WAR_UI->ZoneIndex(tZoneNumber), v17 == -1))
    {
        mBASICUI->Insert1(2261);
        return 0;
    }
    if (mState1Tower[v17] <= 0)
    {
        mBASICUI->Insert1(2256);
        return 0;
    }
    if (mState2Tower[v17] > -1)
        goto LABEL_9;
    v16 = mState1Tower[v17] / 100;
    switch (v16)
    {
    case 8:
        mBASICUI->Insert1(2255);
        result = 0;
        break;
    case 9:
    LABEL_9:
        mBASICUI->Insert1(2254);
        return 0;
    case 1:
    case 3:
    case 5:
    case 7:
        mBASICUI->Insert1(2253);
        result = 0;
        break;
    default:
        result = v16 == 2 || v16 == 4 || v16 == 6;
        break;
    }
    return result;
}

int CHUGSOUNG_WAR_UI::ZoneIndex(int tZoneNumber)
{
    int result;

    switch (tZoneNumber)
    {
    case 2:
        result = 0;
        break;
    case 3:
        result = 1;
        break;
    case 4:
        result = 2;
        break;
    case 7:
        result = 3;
        break;
    case 8:
        result = 4;
        break;
    case 9:
        result = 5;
        break;
    case 12:
        result = 6;
        break;
    case 13:
        result = 7;
        break;
    case 14:
        result = 8;
        break;
    case 141:
        result = 9;
        break;
    case 142:
        result = 10;
        break;
    case 143:
        result = 11;
        break;
    default:
        result = -1;
        break;
    }
    return result;
}

BOOL CHUGSOUNG_WAR_UI::IsMyTribeZone(int tZoneNumber, int tTribe)
{
    BOOL result;

    switch (tZoneNumber)
    {
    case 2:
    case 3:
    case 4:
        result = tTribe == 0;
        break;
    case 7:
    case 8:
    case 9:
        result = tTribe == 1;
        break;
    case 12:
    case 13:
    case 14:
        result = tTribe == 2;
        break;
    case 141:
    case 142:
    case 143:
        result = tTribe == 3;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

#pragma endregion CHUGSOUNG_WAR_UI
