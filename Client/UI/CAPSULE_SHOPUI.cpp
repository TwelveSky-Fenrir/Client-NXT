#include "H01_Platform.h"
#include "H07_GUI.h"

#pragma region CAPSULE_SHOPUI

typedef struct
{
    int a;
    int b;
    int c;
    int d;
    int e;
} CAPSULE_SELL_ITEM;
std::map<int, CAPSULE_SELL_ITEM> capsuleStdMap;
void CAPSULE_SHOPUI::InitForEnterZone(void)
{
    mActive = 0;
    mCapsuleActive = 0;
}

BOOL CAPSULE_SHOPUI::Init(void)
{
    BOOL result;
    CAPSULE_SELL_ITEM v11;
    DWORD tReadBytes;
    HANDLE hFile;
    BYTE* lpBuffer;
    SIZE_T dwBytes;

    hFile = CreateFileA( ImgHelper( 5, 8 ), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;
    dwBytes = GetFileSize(hFile, 0);
    if (dwBytes == -1 || (lpBuffer = (BYTE*)GlobalAlloc(0, dwBytes)) == 0)
    {
        CloseHandle(hFile);
        return 0;
    }
    if (ReadFile(hFile, lpBuffer, dwBytes, &tReadBytes, 0) && tReadBytes == dwBytes)
    {
        if (CloseHandle(hFile))
        {
            int sellSize = sizeof(CAPSULE_SELL_ITEM);
            int v17 = dwBytes / sellSize;
            mCapSuleNum = dwBytes / sellSize;
            if (!(dwBytes % sellSize) && v17)
            {
                capsuleStdMap.clear();
                int v18 = 1;
                for (DWORD i = 0; i < dwBytes; i += sellSize)
                {
                    CopyMemory(&v11.a, &lpBuffer[i], sellSize);
                    capsuleStdMap.insert(std::make_pair(v18, v11));
                    v18++;
                }
                result = 1;
                //std::map<int, CAPSULE_SELL_ITEM>::iterator it;
                //for ( it = capsuleStdMap.begin(); it != capsuleStdMap.end(); ++it )
                //{
                //    printf( "i:%d, a:%d, b:%d, c:%d, d:%d, e:%d\n"
                //        , it->first
                //        , it->second.a
                //        , it->second.b
                //        , it->second.c
                //        , it->second.d
                //        , it->second.e
                //    );
                //}

            }
            else
            {
                result = 0;
            }
        }
        else
        {
            result = 0;
        }
    }
    else
    {
        CloseHandle(hFile);
        result = 0;
    }
    return result;
}

void CAPSULE_SHOPUI::Free(void)
{
    //CVOID_ARG0_AUTO_MEMBER( CAPSULE_SHOPUI, Free, 0x00671620 );
    capsuleStdMap.clear();
}

void CAPSULE_SHOPUI::Set(void)
{
    int i;

    mActive = 1;
    for (i = 0; i < ARRAYSIZE(bIsClick); i++)
        bIsClick[i] = 0;
    mBetType = 0;
    mBetValue = 1;
    bUnkC = 0;
    memset(mString1, 0, sizeof(mString1));
    memset(mString2, 0, sizeof(mString2));
}

void CAPSULE_SHOPUI::SetCashSize(char* tString)
{
    int slen1 = mUTIL->ReturnStringLength(mString1);
    int slen2 = mUTIL->ReturnStringLength(mString2);
    if (slen1 && slen2)
    {
        sprintf(mString1, "%s", mString2);
        sprintf(mString2, "%s", tString);
    }
    else if (!slen1 || slen2)
    {
        if (!slen1 && !slen2)
            sprintf(mString1, "%s", tString);
    }
    else
    {
        sprintf(mString2, "%s", tString);
    }
}

void CAPSULE_SHOPUI::Off(void)
{
    if (mActive)
    {
        mActive = 0;
        mCapsuleActive = 0;
    }
}

BOOL CAPSULE_SHOPUI::LBUTTONDOWN(int mX, int mY)
{
    if (!mActive)
        return 0;
    if (mCapsuleActive)
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[4015]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[4015]);
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1600], uX + 401, uY + 413, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[10] = 1;
            return 1;
        }
    }
    else
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3634]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3634]);
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4013], uX + 504, uY + 74, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[0] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[331], uX + 504, uY + 303, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[1] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[331], uX + 504, uY + 325, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[2] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[331], uX + 504, uY + 447, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[3] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[331], uX + 563, uY + 447, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[4] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[331], uX + 622, uY + 447, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[5] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[331], uX + 504, uY + 471, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[6] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[331], uX + 563, uY + 471, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[7] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3647], uX + 581, uY + 549, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[8] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3649], uX + 639, uY + 549, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[9] = 1;
            return 1;
        }
    }
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3634]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3634]);
    return GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3634], uX, uY, mX, mY);
}

BOOL CAPSULE_SHOPUI::LBUTTONUP(int mX, int mY)
{
    BOOL result;

    if (!mActive)
        return 0;
    if (mCapsuleActive)
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[4015]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[4015]);
        if (bIsClick[10])
        {
            bIsClick[10] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1600], uX + 401, uY + 413, mX, mY))
                mCapsuleActive = 0;
            return 1;
        }
        return 0;
    }
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3634]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3634]);
    if (bIsClick[0])
    {
        bIsClick[0] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4014], uX + 504, uY + 74, mX, mY))
            mCapsuleActive = 1;
        result = 1;
    }
    else if (bIsClick[1])
    {
        bIsClick[1] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[331], uX + 504, uY + 303, mX, mY))
            mBetType = 1;
        result = 1;
    }
    else if (bIsClick[2])
    {
        bIsClick[2] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[331], uX + 504, uY + 325, mX, mY))
            mBetType = 2;
        result = 1;
    }
    else if (bIsClick[3])
    {
        bIsClick[3] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[331], uX + 504, uY + 447, mX, mY))
            mBetValue = 1;
        result = 1;
    }
    else if (bIsClick[4])
    {
        bIsClick[4] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[331], uX + 563, uY + 447, mX, mY))
            mBetValue = 2;
        result = 1;
    }
    else if (bIsClick[5])
    {
        bIsClick[5] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[331], uX + 622, uY + 447, mX, mY))
            mBetValue = 3;
        result = 1;
    }
    else if (bIsClick[6])
    {
        bIsClick[6] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[331], uX + 504, uY + 471, mX, mY))
            mBetValue = 4;
        result = 1;
    }
    else if (bIsClick[7])
    {
        bIsClick[7] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[331], uX + 563, uY + 471, mX, mY))
            mBetValue = 5;
        result = 1;
    }
    else if (bIsClick[8])
    {
        bIsClick[8] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3647], uX + 581, uY + 549, mX, mY))
            return 1;
        if (mBetType <= 0 || mBetType > 2)
        {
            mBASICUI->Insert1(2176);
            mCAPSULE_SHOPUI->SetCashSize(mMESSAGE->Return(2176));
            return 1;
        }
        if (mBetValue <= 0 || mBetValue > 5)
        {
            mBASICUI->Insert1(2177);
            mCAPSULE_SHOPUI->SetCashSize(mMESSAGE->Return(2177));
            return 1;
        }
        if (mBetType == 1)
        {
            if (mMYINFO->mUseAvatar.aCapsuleCashPoint < 2000 * mBetValue)
            {
                mBASICUI->Insert1(2227);
                mCAPSULE_SHOPUI->SetCashSize(mMESSAGE->Return(2227));
                return 1;
            }
        }
        else
        {
            if (mBetType != 2)
                return 1;
            if (mMYINFO->mUseAvatar.aPlayTimeEvent < 4000 * mBetValue)
            {
                mBASICUI->Insert1(2174);
                mCAPSULE_SHOPUI->SetCashSize(mMESSAGE->Return(2174));
                return 1;
            }
        }
        mCBOXUI->Set(73, 687, aEmptyChar);
        result = 1;
    }
    else
    {
        if (!bIsClick[9])
            return 0;
        bIsClick[9] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3649], uX + 639, uY + 549, mX, mY))
            mCAPSULE_SHOPUI->Off();
        result = 1;
    }
    return result;
}

BOOL CAPSULE_SHOPUI::RBUTTONDOWN(int mX, int mY)
{
    return 0;
}

BOOL CAPSULE_SHOPUI::RBUTTONUP(int mX, int mY)
{
    return 0;
}

BOOL CAPSULE_SHOPUI::KEYBOARD(void)
{
    return 0;
}

void CAPSULE_SHOPUI::Draw(int mX, int mY)
{
    char tString[1000];
    if (mActive)
    {
        int v21 = 0;
        int v26 = 0;
        int v24 = 0;
        int v25 = 0;
        int v22 = 0;
        int v23 = 0;
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3634]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3634]);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3634], uX, uY);
        if (bUnkC > 23)
            bUnkC = 0;
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[bUnkC / 2 + 3635], uX + 51, uY + 24);
        ++bUnkC;
        if (bIsClick[0])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[4014], uX + 504, uY + 74);
        if (mBetType > 0)
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[331], uX + 504, uY + 22 * (mBetType - 1) + 303);
        if (mBetValue > 0 && mBetValue < 4)
        {
            v25 = 59 * (mBetValue - 1) + 504;
            v22 = 447;
        }
        if (mBetValue > 3 && mBetValue < 6)
        {
            v25 = 59 * (mBetValue - 4) + 504;
            v22 = 471;
        }
        if (mBetValue > 0)
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[331], v25 + uX, v22 + uY);
        if (bIsClick[8])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3648], uX + 581, uY + 549);
        if (bIsClick[9])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3650], uX + 639, uY + 549);
        sprintf(tString, "%d", mMYINFO->mUseAvatar.aCapsuleCashPoint);
        mUTIL->DrawFont2D(tString, (uX + 179) - mUTIL->ReturnStringLength(tString), (uY + 523), 3);

        sprintf(tString, "%d", mMYINFO->mUseAvatar.aPlayTimeEvent);
        mUTIL->DrawFont2D(tString, (uX + 345) - mUTIL->ReturnStringLength(tString), (uY + 523), 3);

        sprintf(tString, "%s", mString1);
        mUTIL->DrawFont2D(tString, (uX + 245) - mUTIL->ReturnStringLength(tString) / 2, (uY + 473), 3);

        sprintf(tString, "%s", mString2);
        mUTIL->DrawFont2D(tString, (uX + 245) - mUTIL->ReturnStringLength(tString) / 2, (uY + 491), 3);

        if (mCapsuleActive)
        {
            uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[4015]);
            uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[4015]);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[4015], uX, uY);
            if (bIsClick[10])
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1601], uX + 401, uY + 413);
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1600], uX + 401, uY + 413, mX, mY))
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1600], uX + 401, uY + 413);
            }
        }
    }
}

BOOL CAPSULE_SHOPUI::DrawForRollover(int mX, int mY)
{
    BOOL result;

    if (!mActive)
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3634]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3634]);
    if (mCapsuleActive || bIsClick[0] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4013], uX + 504, uY + 74, mX, mY))
    {
        if (bIsClick[8] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3647], uX + 581, uY + 549, mX, mY))
        {
            if (bIsClick[9] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3649], uX + 639, uY + 549, mX, mY))
            {
                result = 0;
            }
            else
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3649], uX + 639, uY + 549);
                result = 1;
            }
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3647], uX + 581, uY + 549);
            result = 1;
        }
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[4013], uX + 504, uY + 74);
        result = 1;
    }
    return result;
}

#pragma endregion CAPSULE_SHOPUI
