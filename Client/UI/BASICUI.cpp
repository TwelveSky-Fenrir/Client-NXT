#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#include "function.h"
#include "safestring.h"
#include "mapcheck.h"

int mAttack175BossDmg;;

#undef USE_EMOTION
#ifdef USE_EMOTION
int MyCustom::GetEmotionFrame(int tTotalFrame, float tDuration)
{
    return int((mApp->hPresentElapsedSeconds * (float)tTotalFrame) / tDuration) % tTotalFrame;
}
#endif

#pragma region BASICUI


BOOL BASICUI::Init(void)
{
    mShowDescInfo = 1;
    InitForEnterZone();
    return 1;
}

void BASICUI::Free(void)
{
}

void BASICUI::InitForEnterZone(void)
{
    int i;

#ifdef TOURNAMENT_REGISTER
    my.mTournamentBtn = FALSE;
#endif
    my.mSpecialShopBtn = FALSE;
    for (i = 0; i < ARRAYSIZE(bIsClick); i++)
        bIsClick[i] = 0;
    if (!mMYINFO->mPreviousZoneNumber)
    {
        mShowMiniMap = 1;
        mMiniMapType = 0;
        mSystemChatCheck = 1;
        mNormalChatCheck = 1;
        mPartyChatCheck = 1;
        mGuildChatCheck = 1;
        mClanChatCheck = 1;
        mShoutChatCheck = 1;
        mChatType = 1;
        strcpy(mChatTypeString, mMESSAGE->Return(95));
        mSystemChatViewFirst = 0;
        mSystemChatViewLast = 0;
        mChatViewFirst = 0;
        mChatViewLast = 0;
    }
    mSystemChatDownLast = 0;
    mIsLastChatAction = 0;
    SetWindowTextA(mEDITBOX->mDATA[3], aEmptyChar);
    SetWindowTextA(mEDITBOX->mDATA[4], aEmptyChar);
}

BOOL CanDrawMiniMap()
{
    //return mMYINFO->mPresentZoneNumber != 295 && mMYINFO->mPresentZoneNumber != 296;
    return TRUE;
}

BOOL BASICUI::LBUTTONDOWN(int mX, int mY)
{
    BOOL result;
    ITEM_INFO* v12;
    int index01;
    int tHkIndex;
    int tHkValue;

    if (mMAIN->mMainMode != 6 || mMAIN->mSubMode != 4)
        return 0;
    if (!my.mBasicActive)
        return 0;

    int tEnterZone = mMYINFO->mPresentZoneNumber;
    BOOL bCanDrawMiniMap = CanDrawMiniMap();

    tHkIndex = GetHotKeyIndex1(mX, mY, -1);
    if (tHkIndex != -1)
    {
        GSOUND::PlayClick();
        tHkValue = mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][tHkIndex][2];
        if (tHkValue == 1 || tHkValue == 2)
        {
            mCHOICEUI->Set(5, mMYINFO->mHotKeyPage, tHkIndex, mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][tHkIndex][0], mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][tHkIndex][1], mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][tHkIndex][2], 0, 0, 0, 0, 0, 0);
            return 1;
        }
        if (tHkValue != 3)
            return 1;
        v12 = mITEM->Search(mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][tHkIndex][0]);
        if (!v12)
            return 1;
        if (v12->iSort == 2)
        {
            if (mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][tHkIndex][1] <= 1)
            {
                mCHOICEUI->Set(5, mMYINFO->mHotKeyPage, tHkIndex, mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][tHkIndex][0], 1, mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][tHkIndex][2], 0, 0, 0, 0, 0, 0);
                return 1;
            }
            if ((mGXD->mKeyboardImmediateData[DIK_LSHIFT] & 0x80) != 0)
            {
                mCHOICEUI->Set(5, mMYINFO->mHotKeyPage, tHkIndex, mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][tHkIndex][0], 0, mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][tHkIndex][2], 0, 0, 0, 1, mX - 52, mY - 72);
                return 1;
            }
        }
        mCHOICEUI->Set(5, mMYINFO->mHotKeyPage, tHkIndex, mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][tHkIndex][0], mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][tHkIndex][1], mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][tHkIndex][2], 0, 0, 0, 0, 0, 0);
        return 1;
    }
    uX = mMYINFO->mScreenXSize - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[241]) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1050]) - 1;
    uY = 27;
    if (mMYINFO->mUseAvatar.aEquip[EPET][0] > 0 && mITEM->Search(mMYINFO->mUseAvatar.aEquip[EPET][0]))
    {
        v12 = mITEM->Search(mMYINFO->mUseAvatar.aEquip[EPET][0]);
        if (!v12)
            return 1;
        if (v12->iSort == 22)
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1050], uX, uY, mX, mY))
                return 1;
            uY += GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[1050]);
        }
    }
    if (mMYINFO->mUseAvatar.aAnimalIndex >= 10 && mMYINFO->mUseAvatar.aAnimalIndex < 20)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3592], uX, uY, mX, mY))
            return 1;
        uY += GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3592]);
    }

    //PopUp Info
    if (IsPopUpRegularWar(&mPLAY->mWorldInfo, mMYINFO->mPresentZoneNumber) || 
        IsPopUpYanggok(&mPLAY->mWorldInfo, mMYINFO->mPresentZoneNumber) ||
        IsPopUpMonster(&mPLAY->mWorldInfo, mMYINFO->mPresentZoneNumber) ||
        IsPopUpInvasion(&mPLAY->mWorldInfo, mMYINFO->mPresentZoneNumber) ||
        IsPopUpRuins(&mPLAY->mWorldInfo, mMYINFO->mPresentZoneNumber)
        )
    {
        if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::BTN_POPUP_IDLE], mMYINFO->mPopUpScreenX + 190, mMYINFO->mPopUpScreenY, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[55] = 1;
            return 1;
        }
    }
    if (strcmp(mMYINFO->mUseAvatar.aTeacher, aEmptyChar) || strcmp(mMYINFO->mUseAvatar.aStudent, aEmptyChar))
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[395], 116, 105, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[0] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1624], 0, 105, mX, mY))
            return 1;
    }
    if (!strcmp(mMYINFO->mUseAvatar.aPartyName[0], mMYINFO->mUseAvatar.aName))
    {
        for (index01 = 1; index01 < MAX_PARTY_AVATAR_NUM && strcmp(mMYINFO->mUseAvatar.aPartyName[index01], aEmptyChar); index01++)
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[395], 116, 50 * index01 + 155, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[index01] = 1;
                return 1;
            }
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[393], 0, 50 * index01 + 155, mX, mY))
                return 1;
        }
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[93], 0, 0, mX, mY))
        return 1;
    uX = mMYINFO->mScreenXSize - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[241]);
    uY = 0;
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[245], uX + 132, uY + 3, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[10] = 1;
        return 1;
    }

    if (bCanDrawMiniMap) {
        if (mShowMiniMap == 1)
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[244], uX + 4, uY + 153, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[11] = 1;
                return 1;
            }
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[243], uX + 132, uY + 153, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[12] = 1;
                return 1;
            }
        }
        if (mShowMiniMap == 1)
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[241], uX, uY, mX, mY))
                return 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[242], uX, uY, mX, mY))
        {
            return 1;
        }
    }

    uX = 0;
    uY = mMYINFO->mScreenYSize - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[50]);
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[311], uX + 375, uY + 2, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[20] = 1;
        return 1;
    }
    if (mSystemChatCheck == 1)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2405], uX + 3, uY - 247, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[21] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2406], uX + 3, uY - 228, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[22] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2407], uX + 3, uY - 209, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[23] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2408], uX + 3, uY - 190, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[24] = 1;
            return 1;
        }
        for (index01 = mChatViewFirst; index01 < mChatViewFirst + 10 && index01 <= mChatViewLast - 1; index01++)
        {
            if (mX > uX + 25 && mX < uX + 106 && mY > uY + 15 * (index01 - mChatViewFirst) - 167 && mY < uY + 15 * (index01 - mChatViewFirst) - 157)
            {
                if (strcmp(mAvatarNameForChat[index01], aEmptyChar))
                {
                    mChatType = 0;
                    strcpy(mChatTypeString, mAvatarNameForChat[index01]);
                }
                return 1;
            }
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2543], uX + 3, uY - 170, mX, mY))
            goto LABEL_84;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2544], uX + 3, uY - 132, mX, mY))
            goto LABEL_86;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2545], uX + 3, uY - 91, mX, mY))
            goto LABEL_88;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2546], uX + 3, uY - 53, mX, mY))
        {
        LABEL_90:
            GSOUND::PlayClick();
            bIsClick[28] = 1;
            return 1;
        }
    }
    else
    {
        for (index01 = mChatViewFirst; index01 < mChatViewFirst + 5 && index01 <= mChatViewLast - 1; index01++)
        {
            if (mX > uX + 25 && mX < uX + 106 && mY > uY + 15 * (index01 - mChatViewFirst) - 89 && mY < uY + 15 * (index01 - mChatViewFirst) - 79)
            {
                if (strcmp(mAvatarNameForChat[index01], aEmptyChar))
                {
                    mChatType = 0;
                    strcpy(mChatTypeString, mAvatarNameForChat[index01]);
                }
                return 1;
            }
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2405], uX + 3, uY - 91, mX, mY))
        {
        LABEL_84:
            GSOUND::PlayClick();
            bIsClick[25] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2406], uX + 3, uY - 72, mX, mY))
        {
        LABEL_86:
            GSOUND::PlayClick();
            bIsClick[26] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2407], uX + 3, uY - 53, mX, mY))
        {
        LABEL_88:
            GSOUND::PlayClick();
            bIsClick[27] = 1;
            return 1;
        }
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2408], uX + 3, uY - 34, mX, mY))
            goto LABEL_90;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[52], uX + 182, uY + 19, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[30] = 1;
        return 1;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[53], uX + 205, uY + 19, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[31] = 1;
        return 1;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[54], uX + 228, uY + 19, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[32] = 1;
        return 1;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[55], uX + 251, uY + 19, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[33] = 1;
        return 1;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[56], uX + 274, uY + 19, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[34] = 1;
        return 1;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[57], uX + 297, uY + 19, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[35] = 1;
        return 1;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[58], uX + 320, uY + 19, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[36] = 1;
        return 1;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[59], uX + 343, uY + 19, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[37] = 1;
        return 1;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[60], uX + 366, uY + 19, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[38] = 1;
        return 1;
    }
    if (mSystemChatCheck == 1)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2404], uX, uY - 249, mX, mY))
            return 1;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[89], uX, uY - 173, mX, mY))
            return 1;
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2404], uX, uY - 93, mX, mY))
    {
        return 1;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1369], uX, uY - 16, mX, mY))
        return 1;
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[50], uX, uY, mX, mY))
        return 1;

#ifdef TOURNAMENT_REGISTER
    if (mMYINFO->mUseAvatar.aLevel1 == 145 && mMYINFO->mUseAvatar.aExp1 == MAX_NUMBER_SIZE && mMYINFO_TournamentFlag == 0 && GIMAGE2D::MyCheckIn(&my.mTournament[1], 10, 100, mX, mY))
    {
        GSOUND::PlayClick();
        my.mTournamentBtn = TRUE;
        return 1;
    }
#endif
    if (mMYINFO->mLoginEvent == -1 || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4107], uX + 32, uY - 382, mX, mY))
    {
        if (mMYINFO->mUseAvatar.aDungeonEvent > 0 && (uX = mMYINFO->mScreenXSize - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4158]) - 1, uY = GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[241]) + 3, GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4158], uX, uY + 23, mX, mY)))
        {
            GSOUND::PlayClick();
            bIsClick[117] = 1;
            result = 1;
        }
        else
        {
            if (mMYINFO->mScreenXSize > 1024)
            {
                uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2422]);
                uY = mMYINFO->mScreenYSize - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2422]);
            }
            else
            {
                uX = 391;
                uY = 728;
            }

            /*World Chat*/
            if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::BTN_WCHAT_IDLE], uX + 109, uY - 32, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[51] = 1;
                return 1;
            }
            /*Travel Storage*/
            //if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::BTN_TSTORE_IDLE], uX + 134, uY - 32, mX, mY))
            //{
            //    GSOUND::PlayClick();
            //    bIsClick[52] = 1;
            //    return 1;
            //}
            /*Calender*/
            if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::BTN_CALENDER_IDLE], uX + 183, uY - 32, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[53] = 1;
                return 1;
            }
            /*Stellar Core*/
            if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::BTN_STELLAR_IDLE], uX + 259, uY - 17, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[54] = 1;
                return 1;
            }
            /*Daily Reward*/
            if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::BTN_DREWARD_IDLE], uX + 208, uY - 17, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[56] = 1;
                return 1;
            }

            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2548], uX, uY - 17, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[29] = 1;
                result = 1;
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2705], uX + 434, uY - 17, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[99] = 1;
                result = 1;
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2793], uX + 409, uY - 17, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[98] = 1;
                result = 1;
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3218], uX + 309, uY - 17, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[100] = 1;
                result = 1;
            }
            else if (mMYINFO->mUseAvatar.aBonusItemValue == 1 && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2983], uX + 384, uY - 17, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[96] = 1;
                result = 1;
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3287], uX + 284, uY - 17, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[101] = 1;
                result = 1;
            }
            else if (my.mSpecialShopBtn && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3415], uX + 433, uY - 35, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[102] = 1;
                result = 1;
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3432], uX + 234, uY - 17, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[103] = 1;
                result = 1;
            }
            else if ((tEnterZone == 170 || tEnterZone == 50 || tEnterZone == 52) && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3482], uX + 184, uY - 16, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[105] = 1;
                result = 1;
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3498], uX + 458, uY + 2, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[106] = 1;
                result = 1;
            }
#ifndef DISABLE_PROXYSHOP
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3495], uX + 159, uY - 16, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[107] = 1;
                result = 1;
            }
#endif // !DISABLE_PROXYSHOP
            else if (mPLAY->mWorldInfo.mTribeSymbolBattle || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3524], uX + 134, uY - 16, mX, mY))
            {
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3588], uX + 109, uY - 16, mX, mY))
                {
                    GSOUND::PlayClick();
                    bIsClick[109] = 1;
                    result = 1;
                }
                #ifdef USE_CAPSULE
                else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3653], uX + 84, uY - 16, mX, mY))
                {
                    GSOUND::PlayClick();
                    bIsClick[110] = 1;
                    result = 1;
                }
                #endif
                else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3730], uX + 59, uY - 16, mX, mY))
                {
                    GSOUND::PlayClick();
                    bIsClick[111] = 1;
                    result = 1;
                }
                else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2988], uX + 359, uY - 17, mX, mY))
                {
                    GSOUND::PlayClick();
                    bIsClick[95] = 1;
                    result = 1;
                }
                else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2992], uX + 334, uY - 17, mX, mY))
                {
                    GSOUND::PlayClick();
                    bIsClick[94] = 1;
                    result = 1;
                }
                else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2796], uX + 25, uY - 17, mX, mY))
                {
                    GSOUND::PlayClick();
                    bIsClick[97] = 1;
                    result = 1;
                }
                else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[61], uX + 442, uY + 5, mX, mY))
                {
                    GSOUND::PlayClick();
                    bIsClick[39] = 1;
                    result = 1;
                }
                else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[62], uX + 442, uY + 22, mX, mY))
                {
                    GSOUND::PlayClick();
                    bIsClick[40] = 1;
                    result = 1;
                }
                else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2548], uX, uY - 17, mX, mY))
                {
                    result = 1;
                }
                else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2422], uX, uY, mX, mY))
                {
                    result = 1;
                }
                else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3054], mMYINFO->mScreenXSize - 174, mMYINFO->mScreenYSize - 55, mX, mY))
                {
                    GSOUND::PlayClick();
                    bIsClick[46] = 1;
                    result = 1;
                }
                else
                {
                    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3942], uX + mDRUNKUI->GetX(3942), uY + mDRUNKUI->GetY(3942), mX, mY))
                    {
                        GSOUND::PlayClick();
                        bIsClick[113] = 1;
                        result = 1;
                    }
                    else
                    {
                        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3924], uX + mMIXSKILLUI->GetX(3924), uY + mMIXSKILLUI->GetY(3924), mX, mY))
                        {
                            GSOUND::PlayClick();
                            bIsClick[114] = 1;
                            result = 1;
                        }
                        #ifdef USE_BLOOD//PK PONT
                        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4135], uX + 84, uY - 17, mX, mY))
                        {
                            GSOUND::PlayClick();
                            bIsClick[116] = 1;
                            result = 1;
                        }
                        #endif
                        else
                        {
                            uX = mMYINFO->mScreenXSize - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2423]);
                            uY = mMYINFO->mScreenYSize - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2423]);
                            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2000], uX + 3, uY + 6, mX, mY))
                            {
                                GSOUND::PlayClick();
                                bIsClick[41] = 1;
                                result = 1;
                            }
                            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2003], uX + 31, uY + 6, mX, mY))
                            {
                                GSOUND::PlayClick();
                                bIsClick[42] = 1;
                                result = 1;
                            }
                            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2073], uX + 59, uY + 6, mX, mY))
                            {
                                GSOUND::PlayClick();
                                bIsClick[43] = 1;
                                result = 1;
                            }
                            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2076], uX + 87, uY + 6, mX, mY))
                            {
                                GSOUND::PlayClick();
                                bIsClick[44] = 1;
                                result = 1;
                            }
                            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2079], uX + 115, uY + 6, mX, mY))
                            {
                                GSOUND::PlayClick();
                                bIsClick[45] = 1;
                                result = 1;
                            }
                            else
                            {
                                result = GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2423], uX, uY, mX, mY);
                            }
                        }
                    }
                }
            }
            else
            {
                GSOUND::PlayClick();
                bIsClick[108] = 1;
                result = 1;
            }
        }
    }
    else
    {
        GSOUND::PlayClick();
        bIsClick[115] = 1;
        result = 1;
    }
    return result;
}

BOOL BASICUI::LBUTTONUP(int mX, int mY)
{
    BOOL result;
    float v42;
    float v43;
    int tSort;
    float tCoord[3];
    int tZoneNumber;
    char tString01[1000];
    int i;
    BYTE tData[MAX_TRIBE_WORK_SIZE];
    int tPosX, tPosY;

    if (mMAIN->mMainMode != 6 || mMAIN->mSubMode != 4)
        return 0;
    if (!my.mBasicActive)
        return 0;

    int tEnterZone = mMYINFO->mPresentZoneNumber;
    BOOL bCanDrawMiniMap = CanDrawMiniMap();

    if ((strcmp(mMYINFO->mUseAvatar.aTeacher, aEmptyChar) || strcmp(mMYINFO->mUseAvatar.aStudent, aEmptyChar)) && bIsClick[0])
    {
        bIsClick[0] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[395], 116, 105, mX, mY))
        {
            mCBOXUI->Set(22, 533, aEmptyChar);
        }
        return 1;
    }
    if (!strcmp(mMYINFO->mUseAvatar.aPartyName[0], mMYINFO->mUseAvatar.aName))
    {
        for (i = 1; i < 5; ++i)
        {
            if (bIsClick[i])
            {
                bIsClick[i] = 0;
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[395], 116, 50 * i + 155, mX, mY))
                {
                    mKickPartyNum = i;
                    sprintf(tString01, "[%s]%s", mMYINFO->mUseAvatar.aPartyName[mKickPartyNum], mMESSAGE->Return(368));
                    mCBOXUI->Set(13, tString01, aEmptyChar);
                }
                return 1;
            }
        }
    }
    uX = mMYINFO->mScreenXSize - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[241]);
    uY = 0;

    if (bCanDrawMiniMap) {
        if (bIsClick[10])
        {
            bIsClick[10] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[245], uX + 132, uY + 3, mX, mY))
                return 1;
            mShowMiniMap = mShowMiniMap != 1;
            return 1;
        }
        if (bIsClick[11])
        {
            bIsClick[11] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[244], uX + 4, uY + 153, mX, mY))
                return 1;
            if (!mShowMiniMap)
                return 1;
            if (mMiniMapType)
                --mMiniMapType;
            return 1;
        }
        if (bIsClick[12])
        {
            bIsClick[12] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[243], uX + 132, uY + 153, mX, mY))
                return 1;
            if (!mShowMiniMap)
                return 1;
            if (mMiniMapType != 2)
                ++mMiniMapType;
            return 1;
        }
    }

    uX = 0;
    uY = mMYINFO->mScreenYSize - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[50]);
    if (bIsClick[20])
    {
        bIsClick[20] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[311], uX + 375, uY + 2, mX, mY))
            return 1;
        if (mSystemChatCheck == 1)
        {
            mSystemChatCheck = 2;
            mChatViewFirst = mChatViewLast - 5;
            if (mChatViewFirst < 0)
                mChatViewFirst = 0;
        }
        else
        {
            mSystemChatCheck = 1;
            mChatViewFirst = mChatViewLast - 10;
            if (mChatViewFirst < 0)
                mChatViewFirst = 0;
        }
        return 1;
    }
    if (mSystemChatCheck == 1)
    {
        if (bIsClick[21])
        {
            bIsClick[21] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2405], uX + 3, uY - 247, mX, mY))
                mSystemChatViewFirst = 0;
            return 1;
        }
        if (bIsClick[22])
        {
            bIsClick[22] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2406], uX + 3, uY - 228, mX, mY))
                return 1;
            mSystemChatViewFirst -= 5;
            if (mSystemChatViewFirst < 0)
                mSystemChatViewFirst = 0;
            return 1;
        }
        if (bIsClick[23])
        {
            bIsClick[23] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2407], uX + 3, uY - 209, mX, mY))
                return 1;
            if (mSystemChatViewLast <= 5)
            {
                mSystemChatViewFirst = 0;
            }
            else
            {
                mSystemChatViewFirst += 5;
                if (mSystemChatViewFirst > mSystemChatViewLast - 5)
                    mSystemChatViewFirst = mSystemChatViewLast - 5;
            }
            return 1;
        }
        if (bIsClick[24])
        {
            bIsClick[24] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2408], uX + 3, uY - 190, mX, mY))
                return 1;
            mSystemChatViewFirst = mSystemChatViewLast - 5;
            if (mSystemChatViewFirst < 0)
                mSystemChatViewFirst = 0;
            return 1;
        }
        if (bIsClick[25])
        {
            bIsClick[25] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2543], uX + 3, uY - 170, mX, mY))
                mChatViewFirst = 0;
            return 1;
        }
        if (bIsClick[26])
        {
            bIsClick[26] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2544], uX + 3, uY - 132, mX, mY))
                return 1;
            mChatViewFirst -= 10;
            if (mChatViewFirst < 0)
                mChatViewFirst = 0;
            return 1;
        }
        if (bIsClick[27])
        {
            bIsClick[27] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2545], uX + 3, uY - 91, mX, mY))
                return 1;
            if (mChatViewLast <= 10)
            {
                mChatViewFirst = 0;
            }
            else
            {
                mChatViewFirst += 10;
                if (mChatViewFirst > mChatViewLast - 10)
                    mChatViewFirst = mChatViewLast - 10;
            }
            return 1;
        }
        if (bIsClick[28])
        {
            bIsClick[28] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2546], uX + 3, uY - 53, mX, mY))
                return 1;
            mChatViewFirst = mChatViewLast - 10;
            if (mChatViewFirst < 0)
                mChatViewFirst = 0;
            return 1;
        }
    }
    else
    {
        if (bIsClick[25])
        {
            bIsClick[25] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2405], uX + 3, uY - 91, mX, mY))
                mChatViewFirst = 0;
            return 1;
        }
        if (bIsClick[26])
        {
            bIsClick[26] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2406], uX + 3, uY - 72, mX, mY))
                return 1;
            mChatViewFirst -= 5;
            if (mChatViewFirst < 0)
                mChatViewFirst = 0;
            return 1;
        }
        if (bIsClick[27])
        {
            bIsClick[27] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2407], uX + 3, uY - 53, mX, mY))
                return 1;
            if (mChatViewLast <= 5)
            {
                mChatViewFirst = 0;
            }
            else
            {
                mChatViewFirst += 5;
                if (mChatViewFirst > mChatViewLast - 5)
                    mChatViewFirst = mChatViewLast - 5;
            }
            return 1;
        }
        if (bIsClick[28])
        {
            bIsClick[28] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2408], uX + 3, uY - 34, mX, mY))
                return 1;
            mChatViewFirst = mChatViewLast - 5;
            if (mChatViewFirst < 0)
                mChatViewFirst = 0;
            return 1;
        }
    }
    if (bIsClick[30])
    {
        bIsClick[30] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[52], uX + 182, uY + 19, mX, mY))
            return 1;
        if (mSTATUSUI->mActive)
        {
            mSTATUSUI->Off();
        }
        else
        {
            mUI->OffAllSubUI(0);
            mSTATUSUI->Set();
        }
        return 1;
    }
    if (bIsClick[31])
    {
        bIsClick[31] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[53], uX + 205, uY + 19, mX, mY))
            return 1;
        if (mINVENUI->mActive)
        {
            mINVENUI->Off();
        }
        else
        {
            mUI->OffAllSubUI(0);
            mINVENUI->Set();
        }
        return 1;
    }
    if (bIsClick[32])
    {
        bIsClick[32] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[54], uX + 228, uY + 19, mX, mY))
            return 1;
        if (mSKILLUI->mActive)
        {
            mSKILLUI->Off();
        }
        else
        {
            mUI->OffAllSubUI(1);
            mSKILLUI->Set(0);
        }
        return 1;
    }
    if (bIsClick[33])
    {
        bIsClick[33] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[55], uX + 251, uY + 19, mX, mY))
            return 1;
        if (mQUESTUI->mActive)
        {
            mQUESTUI->Off();
        }
        else
        {
            mUI->OffAllSubUI(1);
            mQUESTUI->Set(1);
        }
        return 1;
    }
    if (bIsClick[34])
    {
        bIsClick[34] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[56], uX + 274, uY + 19, mX, mY))
            return 1;
        if (mPARTYUI->mActive)
        {
            mPARTYUI->Off();
        }
        else
        {
            mUI->OffAllSubUI(1);
            mPARTYUI->Set();
        }
        return 1;
    }
    if (bIsClick[35])
    {
        bIsClick[35] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[57], uX + 297, uY + 19, mX, mY))
            return 1;
        if (mFRIENDUI->mActive)
        {
            mFRIENDUI->Off();
        }
        else
        {
            mUI->OffAllSubUI(1);
            mFRIENDUI->Set();
        }
        return 1;
    }
    if (bIsClick[36])
    {
        bIsClick[36] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[58], uX + 320, uY + 19, mX, mY))
            return 1;
        if (mGUILDUI->mActive)
        {
            mGUILDUI->Off();
        }
        else
        {
            mUI->OffAllSubUI(1);
            mGUILDUI->Set();
        }
        return 1;
    }
    if (bIsClick[37])
    {
        bIsClick[37] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[59], uX + 343, uY + 19, mX, mY))
            return 1;
        if (mMAIN->mWorldIndex == 40 && mMYINFO->mUseAvatar.aLevel1 < 114)
        {
            Insert1(1921);
            result = 1;
        }
        else
        {
            mPSHOPUI->Set(1, mMYINFO->mUseAvatar.aName, -1);
            result = 1;
        }
        return result;
    }
    if (bIsClick[38])
    {
        bIsClick[38] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[60], uX + 366, uY + 19, mX, mY))
            return 1;
        if (mOPTIONUI[0].mActive)
        {
            mOPTIONUI->Off();
        }
        else
        {
            mUI->OffAllSubUI(1);
            mOPTIONUI->Set();
        }
        return 1;
    }

#ifdef TOURNAMENT_REGISTER
    if (mMYINFO->mUseAvatar.aLevel1 == 145 && mMYINFO->mUseAvatar.aExp1 == MAX_NUMBER_SIZE && mMYINFO_TournamentFlag == 0 && my.mTournamentBtn)
    {
        my.mTournamentBtn = 0;
        if (GIMAGE2D::MyCheckIn(&my.mTournament[2], 10, 100, mX, mY))
        {
            mCBOXUI->Set(130, "Your account will not be able to use the trading system.", "Would you like to register?");
        }
        return 1;
    }
#endif
    if (mMYINFO->mLoginEvent != -1 && bIsClick[115])
    {
        bIsClick[115] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4109], uX + 32, uY - 382, mX, mY))
        {
            sprintf(tString01, mMESSAGE->Return(2900), mMYINFO->mLoginEvent + 1);
            mCBOXUI->Set(87, tString01, aEmptyChar);
        }
        return 1;
    }
    if (bIsClick[117])
    {
        uX = mMYINFO->mScreenXSize - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4158]) - 1;
        uY = GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[241]) + 3;
        bIsClick[117] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4160], uX, uY + 23, mX, mY))
            return 1;
        if (mMYINFO->mUseAvatar.aRebirthNum >= 12)
        {
            if (tEnterZone == 1 || tEnterZone == 6 || tEnterZone == 11 || tEnterZone == 140)
            {
                if (mMYINFO->mUseAvatar.aDungeonEvent <= 0)
                {
                    Insert1(2711);
                }
                else
                {
                    sprintf(tString01, mMESSAGE->Return(2712), mITEM->Search(1894)->iName);
                    mCBOXUI->Set(93, tString01, aEmptyChar);
                }
                result = 1;
            }
            else
            {
                Insert1(229);
                result = 1;
            }
        }
        else
        {
            Insert1(2330);
            result = 1;
        }
        return result;
    }
    if (mMYINFO->mScreenXSize > 1024)
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2422]);
        uY = mMYINFO->mScreenYSize - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2422]);
    }
    else
    {
        uX = 391;
        uY = 728;
    }

    /*World Chat*/
    if (bIsClick[51])
    {
        bIsClick[51] = 0;
        if (!GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::BTN_WCHAT_IDLE], uX + 109, uY - 32, mX, mY))
        {
            return TRUE;
        }
        if (mMYINFO->mUseAvatar.aLevel1 < 10)
        {
            Insert1("Require Level 10 to use!");
            return TRUE;
        }

        if (mWORLDCHATUI->mActive || mTRIBENOTIFYUI->mActive)
        {
            mWORLDCHATUI->Off();
        }
        else
        {
            mUI->OffAllSubUI(1);
            mWORLDCHATUI->Set();
        }
        return 1;
    }
    /*Travel Storage*/
    //if (bIsClick[52])
    //{
    //    bIsClick[52] = 0;
    //    return 1;
    //}
    /*Calender*/
    if (bIsClick[53])
    {
        bIsClick[53] = 0;
        mMYINFO->mCalenderActive = !mMYINFO->mCalenderActive;
        return 1;
    }
    /*Stellar Core*/
    if (bIsClick[54])
    {
        bIsClick[54] = 0;
        if (!GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::BTN_STELLAR_CLICK], uX + 259, uY - 17, mX, mY))
            return 1;
        if (mSTELLARUI->mActive)
        {
            mSTELLARUI->Off();
        }
        else
        {
            mUI->OffAllSubUI(1);
            mSTELLARUI->Set();
        }
        return 1;
    }
    /*Daily Reward*/
    if (bIsClick[56])
    {
        bIsClick[56] = 0;
        if (!GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::BTN_DREWARD_CLICK], uX + 208, uY - 17, mX, mY))
            return 1;
        if (mDREWARD_UI->mActive)
        {
            mDREWARD_UI->Off();
        }
        else
        {
            mUI->OffAllSubUI(1);
            mDREWARD_UI->Set();
        }
        return 1;
    }
    //PopUp Info
    if (bIsClick[55])
    {
        bIsClick[55] = 0;
        mMYINFO->mPopUpActive = !mMYINFO->mPopUpActive;
        return 1;
    }

    if (bIsClick[29])
    {
        bIsClick[29] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2548], uX, uY - 17, mX, mY))
            return 1;
        if (mTRIBENOTICEUI->mActive)
        {
            mTRIBENOTICEUI->Off();
        }
        else
        {
            mUI->OffAllSubUI(1);
            mTRIBENOTICEUI->Set();
        }
        return 1;
    }
    if (bIsClick[99])
    {
        bIsClick[99] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2705], uX + 434, uY - 17, mX, mY))
            return 1;
        if (mAUTOUI->mActive)
        {
            mAUTOUI->Off();
        }
        else
        {
            mUI->OffAllSubUI(1);
            mAUTOUI->Set();
        }
        return 1;
    }
    if (bIsClick[98])
    {
        bIsClick[98] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2793], uX + 409, uY - 17, mX, mY))
            return 1;
        if (mANIMALUI->mActive)
        {
            mANIMALUI->Off();
        }
        else
        {
            mUI->OffAllSubUI(1);
            mANIMALUI->Set();
        }
        return 1;
    }
    if (bIsClick[100])
    {
        bIsClick[100] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3218], uX + 309, uY - 17, mX, mY))
            return 1;
        if (mCOSTUMEUI->mActive)
        {
            mCOSTUMEUI->Off();
        }
        else
        {
            mUI->OffAllSubUI(1);
            mCOSTUMEUI->Set();
        }
        return 1;
    }
    if (bIsClick[96])
    {
        bIsClick[96] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2983], uX + 384, uY - 17, mX, mY))
            return 1;
        if (mBONUSUI->mActive)
        {
            mBONUSUI->Off();
        }
        else
        {
            mUI->OffAllSubUI(1);
            mBONUSUI->Set();
        }
        return 1;
    }
    if (bIsClick[101])
    {
        bIsClick[101] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3287], uX + 284, uY - 17, mX, mY))
            return 1;
        if (mMYINFO->mUseAvatar.aLevel1 < 100 || mMYINFO->mUseAvatar.aLevel1 > 112)
        {
            if (mMYINFO->mUseAvatar.aLevel1 < 113 || mMYINFO->mUseAvatar.aLevel1 > 145 || mMYINFO->mUseAvatar.aLevel2)
            {
                if (mMYINFO->mUseAvatar.aLevel2 <= 0)
                    return 1;
                tZoneNumber = 299;
            }
            else
            {
                tZoneNumber = 298;
            }
        }
        else
        {
            tZoneNumber = 297;
        }
        if (mHOISUNDO_UI->mActive)
        {
            mHOISUNDO_UI->Off();
        }
        else
        {
            mUI->OffAllSubUI(1);
            mHOISUNDO_UI->Set();
        }
        return 1;
    }
    if (bIsClick[103])
    {
        bIsClick[103] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3432], uX + 234, uY - 17, mX, mY))
            return 1;
        if (tEnterZone == 319 || tEnterZone == 320 || tEnterZone == 321 || tEnterZone == 322 ||
            tEnterZone == 323 ||
            tEnterZone == 38 ||
            /*mZONEMAININFO->Return241TypeZoneNumber(tEnterZone) ||*/
            tEnterZone == 325 ||
            mZONEMAININFO->CheckLevelBattleZoneNumber(tEnterZone)
            )
        {
            Insert1(1496);
        }
        else if (mMYINFO->mUseAvatar.aEquip[EWEAPON][0] > 0)
        {
            if (mCInnerAuto->mActive)
            {
                mSKILLUI->Off();
                mCInnerAuto->mActive = 0;
                if (mEDITBOX->mDataIndex == 20)
                    mEDITBOX->Set(0);
            }
            else
            {
                mUI->OffAllSubUI(1);
                mCInnerAuto->OnView();
            }
        }
        return 1;
    }
    if (bIsClick[106])
    {
        bIsClick[106] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3498], uX + 458, uY + 2, mX, mY))
            return 1;
        if (mGUILD_RANKING_UI->mActive)
        {
            mGUILD_RANKING_UI->Off();
        }
        else
        {
            mUI->OffAllSubUI(1);
            mGUILD_RANKING_UI->Set();
        }
        return 1;
    }
    if ((tEnterZone == 170 || tEnterZone == 50 || tEnterZone == 52) && bIsClick[105])
    {
        bIsClick[105] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3482], uX + 184, uY - 16, mX, mY))
            return 1;
        if (mPLAY->mAVATAR_OBJECT[0].mDATA.mFishingState)
        {
            mCBOXUI->Set(51, 1958, aEmptyChar);
        }
        else
        {
            if (mMYINFO->mUseAvatar.aAnimalIndex >= 10)
            {
                Insert1(2016);
                return 1;
            }
            if (!mUTIL->CheckFishingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
            {
                Insert1(1976);
                return 1;
            }
            if (mMYINFO->mCheckSendActionPacket || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort != 1)
            {
                Insert1(120);
                return 1;
            }
            v43 = -(sinf(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFront * D3DX_PI / 180.0f) * 100.0f);
            v42 = -(cosf(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFront * D3DX_PI / 180.0f) * 100.0f);
            //v43 = -(sin( D3DXToRadian( mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFront ) ) * 100.0f );
            //v42 = -(cos( D3DXToRadian( mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFront ) ) * 100.0f );
            mPLAY->mAVATAR_OBJECT[0].mDATA.mFishingPoint[0] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0] + v43;
            mPLAY->mAVATAR_OBJECT[0].mDATA.mFishingPoint[1] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1];
            mPLAY->mAVATAR_OBJECT[0].mDATA.mFishingPoint[2] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2] + v42;
            if (mUTIL->CheckGeneralMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.mFishingPoint))
            {
                Insert1(1979);
                return 1;
            }
            mPLAY->mAVATAR_OBJECT[0].mDATA.mFishingPoint[1] = 0.0f;
            mCBOXUI->Set(50, 1957, aEmptyChar);
        }
        return 1;
    }
#ifndef DISABLE_PROXYSHOP
    if (bIsClick[107])
    {
        bIsClick[107] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3495], uX + 159, uY - 16, mX, mY))
            return 1;
        if (!mPSHOPUI->mActive)
        {
            mUI->OffAllSubUI(1);
            mPSHOPUI->Set(3, mMYINFO->mUseAvatar.aName, -1);
        }
        return 1;
    }
#endif // !DISABLE_PROXYSHOP
    if (!mPLAY->mWorldInfo.mTribeSymbolBattle && bIsClick[108])
    {
        bIsClick[108] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3524], uX + 134, uY - 16, mX, mY))
            return 1;
        if (mRANK_BUFF_UI->mActive)
        {
            mRANK_BUFF_UI->Off();
        }
        else
        {
            mUI->OffAllSubUI(1);
            mRANK_BUFF_UI->Set();
        }
        return 1;
    }
    /*Chat Guild*/
    if (bIsClick[109])
    {
        bIsClick[109] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3588], uX + 109, uY - 16, mX, mY))
            return 1;
        if (mMYINFO->mUseAvatar.aTribeNotifyNum)
        {
            if (mTRIBENOTIFYUI->mActive || mWORLDCHATUI->mActive)
            {
                mTRIBENOTIFYUI->Off();
            }
            else
            {
                mUI->OffAllSubUI(1);
                mTRIBENOTIFYUI->Set();
            }
            result = 1;
        }
        else
        {
            Insert1(2119);
            result = 1;
        }
        return result;
    }
    #ifdef USE_CAPSULE
    if (bIsClick[110])
    {
        bIsClick[110] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3653], uX + 84, uY - 16, mX, mY))
            return 1;
        if (mCAPSULE_SHOPUI->mActive)
        {
            mCAPSULE_SHOPUI->Off();
        }
        else
        {
            mUI->OffAllSubUI(1);
            mCAPSULE_SHOPUI->Set();
        }
        return 1;
    }
    #endif
    if (bIsClick[111])
    {
        bIsClick[111] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3730], uX + 59, uY - 16, mX, mY))
            return 1;
        if (mCHUGSOUNG_WAR_UI->mActive)
        {
            mCHUGSOUNG_WAR_UI->Off();
        }
        else
        {
            mUI->OffAllSubUI(1);
            mCHUGSOUNG_WAR_UI->Set(2);
        }
        return 1;
    }
    if (!bIsClick[95])
    {
        if (!bIsClick[94])
        {
            if (bIsClick[97])
            {
                bIsClick[97] = 0;
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2796], uX + 25, uY - 17, mX, mY))
                {
                    if (mTRIBESKILLUI->mActive)
                        mTRIBESKILLUI->Off();
                    else
                        mTRIBESKILLUI->Set();
                    result = 1;
                }
                else
                {
                    result = 1;
                }
            }
            else if (bIsClick[39])
            {
                bIsClick[39] = 0;
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[61], uX + 442, uY + 5, mX, mY))
                {
                    if (mMYINFO->mHotKeyPage < 2)
                    {
                        ++mMYINFO->mHotKeyPage;
                        mMYINFO->mHotKeyIndex = -1;
                    }
                    result = 1;
                }
                else
                {
                    result = 1;
                }
            }
            else if (bIsClick[40])
            {
                bIsClick[40] = 0;
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[62], uX + 442, uY + 22, mX, mY))
                {
                    if (mMYINFO->mHotKeyPage > 0)
                    {
                        --mMYINFO->mHotKeyPage;
                        mMYINFO->mHotKeyIndex = -1;
                    }
                    result = 1;
                }
                else
                {
                    result = 1;
                }
            }
            else if (bIsClick[46])
            {
                bIsClick[46] = 0;
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3054], mMYINFO->mScreenXSize - 174, mMYINFO->mScreenYSize - 55, mX, mY))
                    mShowDescInfo = mShowDescInfo != 1;
                result = 1;
            }
            else
            {
                if ((tEnterZone == 319 || tEnterZone == 320 || tEnterZone == 321 || tEnterZone == 322 || tEnterZone == 323) && mMYINFO->mCheckLevelBattle319TypeInfo)
                {
                    if (mMYINFO->mShowTop4Rank)
                    {
                        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2799], 1000, 191, mX, mY))
                            mMYINFO->mShowTop4Rank = 0;
                    }
                    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3802], 874, 191, mX, mY))
                    {
                        mMYINFO->mShowTop4Rank = 1;
                    }
                }
                //if (bIsClick[113])
                //{
                //    bIsClick[113] = 0;
                //    tPosY = uY + mDRUNKUI->GetY(3942);
                //    tPosX = uX + mDRUNKUI->GetX(3942);
                //    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3942], tPosX, tPosY, mX, mY))
                //    {
                //        if (mDRUNKUI->mActive)
                //        {
                //            mDRUNKUI->Off();
                //        }
                //        else
                //        {
                //            mUI->OffAllSubUI(1);
                //            mDRUNKUI->Set();
                //        }
                //        result = 1;
                //    }
                //    else
                //    {
                //        result = 1;
                //    }
                //}
                //else if (bIsClick[114])
                //{
                //    bIsClick[114] = 0;
                //    tPosY = uY + mMIXSKILLUI->GetY(3924);
                //    tPosX = uX + mMIXSKILLUI->GetX(3924);
                //    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3924], tPosX, tPosY, mX, mY))
                //    {
                //        if (mMIXSKILLUI->mActive)
                //        {
                //            mMIXSKILLUI->Off();
                //        }
                //        else
                //        {
                //            mUI->OffAllSubUI(1);
                //            mMIXSKILLUI->Set(0);
                //        }
                //        result = 1;
                //    }
                //    else
                //    {
                //        result = 1;
                //    }
                //}
                #ifdef USE_BLOOD//PK POINT
                else if (bIsClick[116])
                {
                    bIsClick[116] = 0;
                    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4135], uX + 84, uY - 17, mX, mY))
                        mNPCUI->Init_074();
                    result = 1;
                }
                #endif
                else
                {
                    uX = mMYINFO->mScreenXSize - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2423]);
                    uY = mMYINFO->mScreenYSize - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2423]);
                    if (bIsClick[41])
                    {
                        bIsClick[41] = 0;
                        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2000], uX + 3, uY + 6, mX, mY))
                        {
                            if (mHELPUI->mActive)
                            {
                                mHELPUI->Off();
                            }
                            else
                            {
                                mUI->OffAllSubUI(1);
                                mHELPUI->Set();
                            }
                            result = 1;
                        }
                        else
                        {
                            result = 1;
                        }
                    }
                    else if (bIsClick[42])
                    {
                        bIsClick[42] = 0;
                        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2003], uX + 31, uY + 6, mX, mY))
                            mNPCUI->Init_021(1, 0);
                        result = 1;
                    }
                    else if (bIsClick[43])
                    {
                        bIsClick[43] = 0;
                        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2073], uX + 59, uY + 6, mX, mY))
                        {
                            if (mTRIBEUI->mActive)
                            {
                                mTRIBEUI->Off();
                            }
                            else
                            {
                                mUI->OffAllSubUI(1);
                                mTRIBEUI->Set();
                            }
                            result = 1;
                        }
                        else
                        {
                            result = 1;
                        }
                    }
                    else if (bIsClick[44])
                    {
                        bIsClick[44] = 0;
                        if (mMAIN->mWorldIndex == 40)
                        {
                            result = 1;
                        }
                        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2076], uX + 87, uY + 6, mX, mY))
                        {
                            if (mTRIBEBANKUI->mActive)
                            {
                                mTRIBEBANKUI->Off();
                            }
                            else
                            {
                                mUI->OffAllSubUI(1);
                                mTRIBEBANKUI->Set();
                            }
                            result = 1;
                        }
                        else
                        {
                            result = 1;
                        }
                    }
                    else if (bIsClick[45])
                    {
                        bIsClick[45] = 0;
                        if (mMAIN->mWorldIndex == 40)
                        {
                            result = 1;
                        }
                        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2079], uX + 115, uY + 6, mX, mY))
                        {
                            if (mTRIBEVOTEUI->mActive)
                            {
                                mTRIBEVOTEUI->Off();
                            }
                            else
                            {
                                mUI->OffAllSubUI(1);
                                mTRIBEVOTEUI->Set();
                            }
                            result = 1;
                        }
                        else
                        {
                            result = 1;
                        }
                    }
                    else
                    {
                        result = 0;
                    }
                }
            }
            return result;
        }
        bIsClick[94] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2992], uX + 334, uY - 17, mX, mY))
            return 1;
        if (!mUTIL->CheckInfiniteBattleZone())
        {
            tSort = mMYINFO->mUseAvatar.aUseOrnament ? 10 : 9;
            if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
                mTRANSFER->T_TRIBE_WORK_SEND(tSort, tData);
            return 1;
        }
    LABEL_348:
        Insert1(1352);
        return 1;
    }
    bIsClick[95] = 0;
    if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2988], uX + 359, uY - 17, mX, mY))
        return 1;
    if (mUTIL->CheckInfiniteBattleZone())
        goto LABEL_348;

    tZoneNumber = mZONEMAININFO->CheckLevelBattleZoneNumber2();
    if (tZoneNumber)
        return 1;

    tZoneNumber = mZONEMAININFO->ReturnLevelBattlerZoneNumber1();
    if (!tZoneNumber)
        return 1;

    if (mZONEMAININFO->CheckPossibleEnterLevelBattlerZoneNumber(tZoneNumber))
        goto LABEL_466;

    tZoneNumber = mZONEMAININFO->ReturnLevelBattlerZoneNumber2();
    if (!tZoneNumber)
        return 1;

    if (mZONEMAININFO->CheckPossibleEnterLevelBattlerZoneNumber(tZoneNumber))
    {
    LABEL_466:
        if (!mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, tZoneNumber, tCoord))
            mZONEMOVEINFO->SetFirstCoord(tZoneNumber, tCoord);
        if (!mMYINFO->mMoveZoneState)
        {
           mMYINFO->Teleport(6, 0, tZoneNumber, tCoord);
        }
        result = 1;
    }
    else
    {
        Insert1(1193);
        result = 1;
    }
    return result;
}

void DrawServerRate2(char* tString, int sX, int* sY, char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    vsprintf(tString, fmt, args);
    va_end(args);
    mUTIL->DrawFont2D(tString, sX - mGXD->GetStringLength(tString), *sY, 3);
    *sY += 15;
}
#ifdef USE_DESC_DRAW_FUNC
void DrawServerRate(char* tString, int tMessageID, int tValue, int sX, int* sY)
{
    sprintf(tString, mMESSAGE->Return(tMessageID), tValue);
    mUTIL->DrawFont2D(tString, sX - GXD::GetStringLength(tString), *sY, 3);
    *sY += 15;
}
void DrawInfoTime(char* tString, int tMessageID1, int tMessageID2, int tValue, int sX, int* sY)
{
    if (tValue <= 0)
        return;
    if (tMessageID2 >= 1 && tMessageID2 <= 3000)
        sprintf(tString, "%s %d%s", mMESSAGE->Return(tMessageID1), tValue, mMESSAGE->Return(tMessageID2));
    else
        sprintf(tString, mMESSAGE->Return(tMessageID1), tValue);
    mUTIL->DrawFont2D(tString, sX - GXD::GetStringLength(tString), *sY, 3);
    *sY -= 15;
}
void DrawInfoDate(char* tString, char* tDateInfo, int tMessageID, int tValue, int sX, int* sY)
{
    if (tValue <= 0)
        return;

    _itoa(tValue, tString, 10);
    tDateInfo[0] = tString[0];
    tDateInfo[1] = tString[1];
    tDateInfo[2] = tString[2];
    tDateInfo[3] = tString[3];
    tDateInfo[4] = '.';
    tDateInfo[5] = tString[4];
    tDateInfo[6] = tString[5];
    tDateInfo[7] = '.';
    tDateInfo[8] = tString[6];
    tDateInfo[9] = tString[7];
    tDateInfo[10] = 0;
    sprintf(tString, "%s %s", mMESSAGE->Return(tMessageID), tDateInfo);
    mUTIL->DrawFont2D(tString, sX - GXD::GetStringLength(tString), *sY, 3);
    *sY -= 15;
}
#else
#define DrawServerRate( tString, tMessageID, tValue, sX, sYTT ) \
{ \
	sprintf( tString, mMESSAGE->Return(tMessageID), tValue ); \
	mUTIL->DrawFont2D( tString, sX - mGXD->GetStringLength(tString), sY, 3 ); \
	sY += 15; \
}
#define DrawInfoTime( tString, tMessageID1, tMessageID2, tValue, sX, sYTT ) \
{ \
	if( tValue > 0 ) \
    { \
        if( tMessageID2 >= 1 && tMessageID2 <= 3000 ) \
	        sprintf( tString, "%s %d%s", mMESSAGE->Return(tMessageID1), tValue, mMESSAGE->Return(tMessageID2) ); \
        else \
	        sprintf( tString, mMESSAGE->Return(tMessageID1), tValue ); \
	    mUTIL->DrawFont2D( tString, sX - mGXD->GetStringLength(tString), sYY, 3 ); \
	    sYY -= 15; \
    } \
}
#define DrawInfoDate( tString, tDateInfo, tMessageID, tValue, sX, sYTT ) \
{ \
	if( tValue > 0 ) \
    { \
	    _itoa( tValue, tString, 10 ); \
	    tDateInfo[0] = tString[0]; \
	    tDateInfo[1] = tString[1]; \
	    tDateInfo[2] = tString[2]; \
	    tDateInfo[3] = tString[3]; \
	    tDateInfo[4] = '.'; \
	    tDateInfo[5] = tString[4]; \
	    tDateInfo[6] = tString[5]; \
	    tDateInfo[7] = '.'; \
	    tDateInfo[8] = tString[6]; \
	    tDateInfo[9] = tString[7]; \
	    tDateInfo[10] = 0; \
	    sprintf( tString, "%s %s", mMESSAGE->Return(tMessageID), tDateInfo ); \
	    mUTIL->DrawFont2D( tString, sX - mGXD->GetStringLength(tString), sYY, 3 ); \
	    sYY -= 15; \
    } \
}
#define DrawInfoDate2( tString, tDateInfo, tMessageID, tValue, sX, sYTT ) \
{ \
	if( tValue > 0 ) \
    { \
	    time_t now = tValue; \
        struct tm nowTime; \
        nowTime = *localtime(&now); \
	    sprintf( tString, "%s %04d/%02d/%02d %02d:%02d:%02d", mMESSAGE->Return(tMessageID),nowTime.tm_year+1900,nowTime.tm_mon+1,nowTime.tm_mday,nowTime.tm_hour,nowTime.tm_min,nowTime.tm_sec); \
	    mUTIL->DrawFont2D( tString, sX - mGXD->GetStringLength(tString), sYY, 3 ); \
	    sYY -= 15; \
    } \
}
#endif

void BASICUI::Draw(int mX, int mY)
{
#pragma region VAR
    int v427;
    int v428;
    int v430;
    int v431;
    int v432;
    int v433;
    int v434;
    ITEM_INFO* v435;
    ITEM_INFO* v436;
    float v437;
    int tMinimapWidth, tMinimapHeight;
    int v441;
    SKILL_INFO* v442;
    int tMaxCharExp;
    int tCurCharExp;
    float tBoxMinX, tBoxMaxX, tBoxMaxZ, tBoxMinZ;
    int v449;
    int v450;
    int v451;
    int v452;
    int v453;
    char tString[1000] = {0};
    int a5, a6;
    float tFront;
    int i, j, k;
    int sX, sY;
    int v460;
    float tLocationX, tLocationZ;
    char tDateInfo[11] = {0};
    float tPetGrowth;
    int sXX, sYY;
    int tImgNumber;
    int v469;
    int v471;
    int tAnimalExp, tAnimalActivity;
    float v473;
    int checkX;

    DWORD tPopUpRowTick;
    DWORD tPopUpRowResult;
    DWORD tPopUpRowRemain;

#pragma endregion VAR

    if (mMAIN->mMainMode != 6 || mMAIN->mSubMode != 4)
        return;
    if (!my.mBasicActive)
        return;

    int tEnterZone = mMYINFO->mPresentZoneNumber;
    BOOL bCanDrawMiniMap = CanDrawMiniMap();

    checkX = 220;
    tAnimalExp = 0;
    tAnimalActivity = 0;
    memset(tString, 0, sizeof(tString));

#pragma region CHAR
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[93], 0, 0, mX, mY))
        mPOINTER->Set(0);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[93], 0, 0);
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue > 0)
    {
        tImgNumber = int((float)mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue * 41.0f / (float)mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue) + 95;
        if (tImgNumber > 136)
            tImgNumber = 136;
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgNumber], 57, 8);
    }
    sprintf(tString, "%d/%d", mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue, mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue);
    mUTIL->DrawFont2D(tString, 207 - mUTIL->ReturnStringLength(tString), 7, 1);
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue > 0)
    {
        tImgNumber = int((float)mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue * 41.0f / (float)mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue) + 137;
        if (tImgNumber > 178)
            tImgNumber = 178;
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgNumber], 57, 22);
    }
    sprintf(tString, "%d/%d", mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue, mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue);
    mUTIL->DrawFont2D(tString, 207 - mUTIL->ReturnStringLength(tString), 21, 1);
    if (mMYINFO->mUseAvatar.aLevel2 >= 1)
    {
        tMaxCharExp = mLEVEL->ReturnHighExpValue(mMYINFO->mUseAvatar.aLevel2);
        tCurCharExp = mMYINFO->mUseAvatar.aExp2;
    }
    else
    {
        if (mMYINFO->mUseAvatar.aLevel1 >= LV_M33)
        {
            tMaxCharExp = MAX_NUMBER_SIZE - mLEVEL->ReturnLevelFactor1(mMYINFO->mUseAvatar.aLevel1);
        }
        else
        {
            tMaxCharExp = mLEVEL->ReturnLevelFactor2(mMYINFO->mUseAvatar.aLevel1) - mLEVEL->ReturnLevelFactor1(mMYINFO->mUseAvatar.aLevel1);
        }
        tCurCharExp = mMYINFO->mUseAvatar.aExp1 - mLEVEL->ReturnLevelFactor1(mMYINFO->mUseAvatar.aLevel1);
    }
    if (tCurCharExp > 0)
    {
        tImgNumber = int((float)tCurCharExp * 41.0f / (float)tMaxCharExp) + 179;
        if (tImgNumber > 220)
            tImgNumber = 220;
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgNumber], 57, 36);
    }
    float chkExp = (float)tCurCharExp * 100.0f / (float)tMaxCharExp;
    if (tCurCharExp < tMaxCharExp && chkExp == 100.0f)
    {
        sprintf(tString, "%.3f", 99.999f);
    }
    else
    {
        sprintf(tString, "%.3f", chkExp);
    }
    mUTIL->DrawFont2D(tString, 207 - mUTIL->ReturnStringLength(tString), 35, 1);
#ifdef USE_RANK_POINT
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aRankPoint > 0)
    {
        tImgNumber = int((float)mPLAY->mAVATAR_OBJECT[0].mDATA.aRankPoint * 41.0f / 3000.0f) + 3543;
        if (tImgNumber > 3584)
            tImgNumber = 3584;
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgNumber], 57, 50);
    }
    sprintf(tString, "%d/%d", mPLAY->mAVATAR_OBJECT[0].mDATA.aRankPoint, 3000);
    mUTIL->DrawFont2D(tString, 207 - mUTIL->ReturnStringLength(tString), 49, 1);
#endif // USE_RANK_POINT
    uX = mMYINFO->mScreenXSize - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[241]) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3475]) - 1;
    uY = 3;
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3475], uX, uY);
    sprintf(tString, "%d", mMYINFO->mUseAvatar.aKillOtherTribe);
    mUTIL->DrawFont2D(tString, uX + 128 - mUTIL->ReturnStringLength(tString), uY + 5, 1);
    uY += GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3475]);
#pragma endregion CHAR

#pragma region PET
    if (mMYINFO->mUseAvatar.aEquip[8][0] > 0)
    {
        v435 = mITEM->Search(mMYINFO->mUseAvatar.aEquip[8][0]);
        if (v435)
        {
            if (v435->iSort == 22) // v435->iSort != 28 && v435->iSort != 31 && v435->iSort != 32 )
            {
                uX = mMYINFO->mScreenXSize - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[241]) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1050]) - 1;
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1050], uX, uY, mX, mY))
                    mPOINTER->Set(0);
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1050], uX, uY);
                if (mMYINFO->mUseAvatar.aEquip[8][1] > 0)
                {
                    tImgNumber = int((float)mMYINFO->mUseAvatar.aEquip[8][1] * 42.0f / 100.0f) + 1051;
                    if (tImgNumber > 1093)
                        tImgNumber = 1093;
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgNumber], uX + 82, uY + 5);
                }
                sprintf(tString, "%d/100", mMYINFO->mUseAvatar.aEquip[8][1]);
                mUTIL->DrawFont2D(tString, uX + 168 - mUTIL->ReturnStringLength(tString), uY + 5, 1);
                tPetGrowth = mPET->ReturnGrowPercent(mMYINFO->mUseAvatar.aEquip[8][0], mMYINFO->mUseAvatar.aEquip[8][2]);
                if (mMYINFO->mUseAvatar.aEquip[8][2] > 0)
                {
                    tImgNumber = int(tPetGrowth * 42.0f / 100.0f) + 1094;
                    if (tImgNumber > 1136)
                        tImgNumber = 1136;
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgNumber], uX + 82, uY + 18);
                }
                sprintf(tString, "%.3f", tPetGrowth);
                mUTIL->DrawFont2D(tString, uX + 168 - mUTIL->ReturnStringLength(tString), uY + 18, 1);
                uY += GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[1050]);
            }
        }
    }
#pragma endregion PET

#pragma region ANIMAL
    if (mMYINFO->mUseAvatar.aAnimalIndex >= 10 && mMYINFO->mUseAvatar.aAnimalIndex < 20)
    {
        uX = mMYINFO->mScreenXSize - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[241]) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3592]) - 1;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3592], uX, uY, mX, mY))
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3592], uX, uY);
        if (!(mUTIL->ReturnAnimalSort(mMYINFO->mUseAvatar.aAnimal[mMYINFO->mUseAvatar.aAnimalIndex % 10]) == 30))
            mUTIL->GetAnimalExpActivity(mMYINFO->mUseAvatar.aAnimalExpActivity[mMYINFO->mUseAvatar.aAnimalIndex % 10], &tAnimalActivity, &tAnimalExp);
        if (tAnimalActivity > 0)
        {
            tImgNumber = int((float)tAnimalActivity * 42.0f / 100.0f) + 1051;
            if (tImgNumber > 1093)
                tImgNumber = 1093;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgNumber], uX + 82, uY + 5);
        }
        sprintf(tString, "%d/100", tAnimalActivity);
        mUTIL->DrawFont2D(tString, uX + 168 - mUTIL->ReturnStringLength(tString), uY + 5, 1);
        v437 = tAnimalExp * 100.0f / 100000.0f;
        if (tAnimalExp > 0)
        {
            tImgNumber = int((float)v437 * 42.0f / 100.0f) + 1094;
            if (tImgNumber > 1136)
                tImgNumber = 1136;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgNumber], uX + 82, uY + 18);
        }
        sprintf(tString, "%.3f", v437);
        mUTIL->DrawFont2D(tString, uX + 168 - mUTIL->ReturnStringLength(tString), uY + 18, 1);
        uY += GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3592]);
    }
#pragma endregion ANIMAL

#pragma region POPUP
    //PopUp Info
    if (IsPopUpRegularWar(&mPLAY->mWorldInfo, mMYINFO->mPresentZoneNumber) ||
        IsPopUpYanggok(&mPLAY->mWorldInfo, mMYINFO->mPresentZoneNumber) ||
        IsPopUpMonster(&mPLAY->mWorldInfo, mMYINFO->mPresentZoneNumber) ||
        IsPopUpInvasion(&mPLAY->mWorldInfo, mMYINFO->mPresentZoneNumber) ||
        IsPopUpRuins(&mPLAY->mWorldInfo, mMYINFO->mPresentZoneNumber)
        )
    {
        uX = mMYINFO->mScreenXSize - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[241]) - GIMAGE2D::GetMyXSize(&my.mPNG_UI[PNG_UI::UI_POPUP_INFO]) - 1;
        mMYINFO->mPopUpScreenX = uX;
        mMYINFO->mPopUpScreenY = uY;

        BOOL popUpStateWar = IsPopUpRegularWar(&mPLAY->mWorldInfo, mMYINFO->mPresentZoneNumber);
        BOOL popUpStateYanggok = IsPopUpYanggok(&mPLAY->mWorldInfo, mMYINFO->mPresentZoneNumber);
        BOOL popUpStateMonster = IsPopUpMonster(&mPLAY->mWorldInfo, mMYINFO->mPresentZoneNumber);
        BOOL popUpStateInvasion = IsPopUpInvasion(&mPLAY->mWorldInfo, mMYINFO->mPresentZoneNumber);
        BOOL popUpStateRuins = IsPopUpRuins(&mPLAY->mWorldInfo, mMYINFO->mPresentZoneNumber);

        int poKillAvt = 0;
        int poKillMonster = 0;
        int poIndex = -1;

        if (mMYINFO->mPopUpActive)
        {
            GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::UI_POPUP_INFO], uX, uY);
            if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::UI_POPUP_INFO], uX, uY, mX, mY))
            {
                mPOINTER->Set(0);
            }
            if (popUpStateWar || popUpStateRuins)
            {
                poKillAvt = mMYINFO->mUseAvatar.aPopUpKillAvtWar;
            }
            else
            {
              poKillAvt = mMYINFO->mUseAvatar.aPopUpKillAvt;
            }

            if (popUpStateWar)
                poIndex = POPUP_TYPE::REGULAR_WAR;
            else if (popUpStateYanggok)
                poIndex = POPUP_TYPE::YANGGOK_PVP;
            else if (popUpStateMonster)
                poIndex = POPUP_TYPE::MONSTER_PVE;
            else if (popUpStateInvasion)
                poIndex = POPUP_TYPE::INVASION_PVP;
            else if (popUpStateRuins)
                poIndex = POPUP_TYPE::RUINS_PVP;
            else
                poIndex = -1;

            if (poIndex >= 0 && poIndex != POPUP_TYPE::MONSTER_PVE)
            {
                sprintf(tString, "%s", "Kill Player");
                mUTIL->DrawFont2D(tString, (uX + 61) - mUTIL->ReturnStringLength(tString) / 2, uY + 55, 3);

                sprintf(tString, "PVP : %d/%d", poKillAvt, mPLAY->mWorldInfo.mPopUpKillAvt[poIndex]);
                mUTIL->DrawFont2D(tString, (uX + 170) - mUTIL->ReturnStringLength(tString) / 2, uY + 55, 3);
            }

            if (poIndex == POPUP_TYPE::MONSTER_PVE)
            {
                sprintf(tString, "%s", "Kill Monster");
                mUTIL->DrawFont2D(tString, (uX + 61) - mUTIL->ReturnStringLength(tString) / 2, uY + 80, 3);

                sprintf(tString, "PVE : %d/%d", mMYINFO->mUseAvatar.aPopUpKillMonster, mPLAY->mWorldInfo.mPopUpKillMonster[poIndex]);
                mUTIL->DrawFont2D(tString, (uX + 170) - mUTIL->ReturnStringLength(tString) / 2, uY + 80, 3);
            }

            tPopUpRowTick = GetTickCount();
            tPopUpRowResult = tPopUpRowTick - mMYINFO->mPopUpRowTick;
            tPopUpRowRemain = (4000 - tPopUpRowResult) / 1000;
            //if ( tChatFloodResult < 3000 )
            if (tPopUpRowResult >= 1000 )
            {
                mMYINFO->mPopUpRowIndex[0]++;
                if (mMYINFO->mPopUpRowIndex[0] > 14)
                    mMYINFO->mPopUpRowIndex[0] = 0;
                mMYINFO->mPopUpRowIndex[1]++;
                if (mMYINFO->mPopUpRowIndex[1] > 4)
                    mMYINFO->mPopUpRowIndex[1] = 0;
                mMYINFO->mPopUpRowIndex[2]++;
                if (mMYINFO->mPopUpRowIndex[2] > 17)
                    mMYINFO->mPopUpRowIndex[2] = 0;
                mMYINFO->mPopUpRowTick = tPopUpRowTick;
            }
            GIMAGE2D::DisplayPNG(&my.mPOPUI_ROW_1[mMYINFO->mPopUpRowIndex[0]], uX, uY + 170);
            GIMAGE2D::DisplayPNG(&my.mPOPUI_ROW_2[mMYINFO->mPopUpRowIndex[1]], uX, uY + 200);
            GIMAGE2D::DisplayPNG(&my.mPOPUI_ROW_3[mMYINFO->mPopUpRowIndex[2]], uX, uY + 230);
        }


        if (bIsClick[55])
        {
            GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::BTN_POPUP_CLICK], uX + 190, uY);
        }
        else if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::BTN_POPUP_IDLE], uX + 190, uY, mX, mY))
        {
            mPOINTER->Set(0);
            GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::BTN_POPUP_HOVER], uX + 190, uY);
        }
        else
        {
            GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::BTN_POPUP_IDLE], uX + 190, uY);
        }
    }
#pragma endregion

#pragma region UNIQUESKILL
    if (mMYINFO->mUseAvatar.aUniqueSkill)
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[350]) + 20;
        switch (mMYINFO->mUseAvatar.aUniqueSkill)
        {
        case 91393:
        case 91397:
        case 91401:
            tImgNumber = 3930;
            break;
        case 91394:
        case 91398:
        case 91402:
            tImgNumber = 3933;
            break;
        case 91395:
        case 91399:
        case 91403:
            tImgNumber = 3936;
            break;
        case 91396:
        case 91400:
        case 91404:
            tImgNumber = 3939;
            break;
        }
        if (mMYINFO->mUseAvatar.aUniqueSkillBuffTime > 0)
            ++tImgNumber;
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgNumber], uX, 4);
        if (mMYINFO->mUseAvatar.aUniqueSkillBuffTime > 0)
        {
            sprintf(tString, "%02d%s", mMYINFO->mUseAvatar.aUniqueSkillBuffTime, mMESSAGE->Return(859));
            mUTIL->DrawFont2D(tString, (GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[tImgNumber]) / 2 + uX) - mUTIL->ReturnStringLength(tString) / 2, GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[tImgNumber]) - 11, 1);
        }
    }
#pragma endregion UNIQUESKILL

#pragma region RAGE

#ifdef RAGE_UI
    uX = (mMYINFO->mScreenXSize - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[241])) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3657]) - 1;
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3657], uX, uY);
    if (mMYINFO->mUseAvatar.aRageGauge > 0 && !mMYINFO->mUseAvatar.aRageBuffState)
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[mMYINFO->mUseAvatar.aRageGauge + 3657], uX, uY);
    uY += GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3657]);
#endif
#pragma endregion RAGE

#pragma region TEACHER
    if (strcmp(mMYINFO->mUseAvatar.aTeacher, aEmptyChar))
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1624], 0, 105, mX, mY))
            mPOINTER->Set(0);
        for (i = 0; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || strcmp(mPLAY->mAVATAR_OBJECT[i].mDATA.aName, mMYINFO->mUseAvatar.aTeacher)); ++i)
            ;
        if (i == mPLAY->MAX_AVATAR_OBJECT)
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1626], 0, 105);
            strcpy(tString, mMYINFO->mUseAvatar.aTeacher);
            mUTIL->DrawFont2D(tString, 69 - mUTIL->ReturnStringLength(tString) / 2, 113, 1);
        }
        else
        {
            if (mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel2 >= 1)
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2590], 0, 105);
            else
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1625], 0, 105);
            if (mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel2 >= 1)
                sprintf(tString, "%d", mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel2);
            else
                sprintf(tString, "%d", mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel1 - 112);
            mUTIL->DrawFont2D(tString, 13 - mUTIL->ReturnStringLength(tString) / 2, 113, 31);
            strcpy(tString, mPLAY->mAVATAR_OBJECT[i].mDATA.aName);
            mUTIL->DrawFont2D(tString, 75 - mUTIL->ReturnStringLength(tString) / 2, 113, 1);
            if (mPLAY->mAVATAR_OBJECT[i].mDATA.aLifeValue > 0)
            {
                tImgNumber = int((float)mPLAY->mAVATAR_OBJECT[i].mDATA.aLifeValue * 36.0f / (float)mPLAY->mAVATAR_OBJECT[i].mDATA.aMaxLifeValue) + 520;
                if (tImgNumber > 556)
                    tImgNumber = 556;
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgNumber], 5, 129);
            }
            if (mMYINFO->mTeacherStudentState == 1)
            {
                if (mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel2 >= 1)
                {
                    if (mMYINFO->mUseAvatar.aLevel2 >= mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel2)
                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1639], 0, 105);
                }
                else if (mMYINFO->mUseAvatar.aLevel1 >= mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel1)
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[1639], 0, 105);
                }
            }
            if (mMYINFO->mTeacherStudentState == 2)
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3198], 0, 105);
        }
        if (bIsClick[0])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[396], 116, 105);
        else
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[395], 116, 105);
    }
#pragma endregion TEACHER

#pragma region STUDENT
    if (strcmp(mMYINFO->mUseAvatar.aStudent, aEmptyChar))
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1625], 0, 105, mX, mY))
            mPOINTER->Set(0);
        for (i = 0; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || strcmp(mPLAY->mAVATAR_OBJECT[i].mDATA.aName, mMYINFO->mUseAvatar.aStudent)); ++i)
            ;
        if (i == mPLAY->MAX_AVATAR_OBJECT)
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1627], 0, 105);
            strcpy(tString, mMYINFO->mUseAvatar.aStudent);
            mUTIL->DrawFont2D(tString, 69 - mUTIL->ReturnStringLength(tString) / 2, 113, 1);
            sprintf(tString, "%d", mMYINFO->mUseAvatar.aTeacherPoint);
            mUTIL->DrawFont2D(tString, 106 - mUTIL->ReturnStringLength(tString), 139, 3);
        }
        else
        {
            if (mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel2 >= 1)
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2590], 0, 105);
            }
            else if (mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel1 >= 113)
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1625], 0, 105);
            }
            else
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1624], 0, 105);
            }
            if (mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel2 >= 1)
            {
                sprintf(tString, "%d", mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel2);
            }
            else if (mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel1 >= 113)
            {
                sprintf(tString, "%d", mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel1 - 112);
            }
            else
            {
                sprintf(tString, "%d", mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel1);
            }
            mUTIL->DrawFont2D(tString, 13 - mUTIL->ReturnStringLength(tString) / 2, 113, 31);
            strcpy(tString, mPLAY->mAVATAR_OBJECT[i].mDATA.aName);
            mUTIL->DrawFont2D(tString, 75 - mUTIL->ReturnStringLength(tString) / 2, 113, 1);
            if (mPLAY->mAVATAR_OBJECT[i].mDATA.aLifeValue > 0)
            {
                tImgNumber = int((float)mPLAY->mAVATAR_OBJECT[i].mDATA.aLifeValue * 36.0f / (float)mPLAY->mAVATAR_OBJECT[i].mDATA.aMaxLifeValue) + 520;
                if (tImgNumber > 556)
                    tImgNumber = 556;
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgNumber], 5, 129);
            }
            sprintf(tString, "%d", mMYINFO->mUseAvatar.aTeacherPoint);
            mUTIL->DrawFont2D(tString, 106 - mUTIL->ReturnStringLength(tString), 139, 3);
            if (mMYINFO->mTeacherStudentState == 1)
            {
                if (mMYINFO->mUseAvatar.aLevel2 >= 1)
                {
                    if (mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel2 >= mMYINFO->mUseAvatar.aLevel2)
                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1639], 0, 105);
                }
                else if (mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel1 >= mMYINFO->mUseAvatar.aLevel1)
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[1639], 0, 105);
                }
            }
            if (mMYINFO->mTeacherStudentState == 2)
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3198], 0, 105);
        }
        if (bIsClick[0])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[396], 116, 105);
        else
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[395], 116, 105);
    }
#pragma endregion STUDENT

#pragma region PARTY
    if (strcmp(mMYINFO->mUseAvatar.aPartyName[0], aEmptyChar))
    {
        for (i = 0; i < MAX_PARTY_AVATAR_NUM && strcmp(mMYINFO->mUseAvatar.aPartyName[i], aEmptyChar); ++i)
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[393], 0, 50 * i + 155, mX, mY))
                mPOINTER->Set(0);
            for (j = 0; j < mPLAY->MAX_AVATAR_OBJECT && strcmp(mPLAY->mAVATAR_OBJECT[j].mDATA.aName, mMYINFO->mUseAvatar.aPartyName[i]); ++j)
                ;
            if (j == mPLAY->MAX_AVATAR_OBJECT)
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[394], 0, 50 * i + 155);
                strcpy(tString, mMYINFO->mUseAvatar.aPartyName[i]);
                mUTIL->DrawFont2D(tString, 69 - mUTIL->ReturnStringLength(tString) / 2, 50 * i + 162, 1);
            }
            else
            {
                if (mPLAY->mAVATAR_OBJECT[j].mDATA.aLevel2 >= 1)
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2975], 0, 50 * i + 155);
                }
                else if (mPLAY->mAVATAR_OBJECT[j].mDATA.aLevel1 >= 113)
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[1043], 0, 50 * i + 155);
                }
                else
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[393], 0, 50 * i + 155);
                }
                if (mPLAY->mAVATAR_OBJECT[j].mDATA.aLevel2 >= 1)
                {
                    sprintf(tString, "%d", mPLAY->mAVATAR_OBJECT[j].mDATA.aLevel2);
                }
                else if (mPLAY->mAVATAR_OBJECT[j].mDATA.aLevel1 >= 113)
                {
                    sprintf(tString, "%d", mPLAY->mAVATAR_OBJECT[j].mDATA.aLevel1 - 112);
                }
                else
                {
                    sprintf(tString, "%d", mPLAY->mAVATAR_OBJECT[j].mDATA.aLevel1);
                }
                mUTIL->DrawFont2D(tString, 13 - mUTIL->ReturnStringLength(tString) / 2, 50 * i + 161, 35);
                strcpy(tString, mPLAY->mAVATAR_OBJECT[j].mDATA.aName);
                mUTIL->DrawFont2D(tString, 75 - mUTIL->ReturnStringLength(tString) / 2, 50 * i + 162, 1);
                if (mPLAY->mAVATAR_OBJECT[j].mDATA.aLifeValue > 0)
                {
                    tImgNumber = int((float)mPLAY->mAVATAR_OBJECT[j].mDATA.aLifeValue * 36.0f / (float)mPLAY->mAVATAR_OBJECT[j].mDATA.aMaxLifeValue) + 520;
                    if (tImgNumber > 556)
                        tImgNumber = 556;
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgNumber], 5, 50 * i + 180);
                }
                if (mPLAY->mAVATAR_OBJECT[j].mDATA.aManaValue > 0)
                {
                    tImgNumber = int((float)mPLAY->mAVATAR_OBJECT[j].mDATA.aManaValue * 36.0f / (float)mPLAY->mAVATAR_OBJECT[j].mDATA.aMaxManaValue) + 557;
                    if (tImgNumber > 593)
                        tImgNumber = 593;
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgNumber], 5, 50 * i + 191);
                }
            }
            if (!strcmp(mMYINFO->mUseAvatar.aPartyName[0], mMYINFO->mUseAvatar.aName) && i > 0)
            {
                if (bIsClick[i])
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[396], 116, 50 * i + 155);
                else
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[395], 116, 50 * i + 155);
            }
        }
    }
#pragma endregion PARTY    

#pragma region BUFFICON
    j = 0;
    for (k = 0; k < 3; k++)
    {
        v427 = mCHUGSOUNG_WAR_UI->mState1Tower[3 * mMYINFO->mUseAvatar.aTribe + k] % 100;
        v428 = mCHUGSOUNG_WAR_UI->mState1Tower[3 * mMYINFO->mUseAvatar.aTribe + k] / 100;
        if (v427 == 1 && (v428 == 2 || v428 == 4 || v428 == 6 || v428 == 8 || v428 == 3 || v428 == 5 || v428 == 7))
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3734], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
                mPOINTER->Set(0);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3734], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
            ++j;
        }
        if (v427 == 2 && (v428 == 2 || v428 == 4 || v428 == 6 || v428 == 8 || v428 == 3 || v428 == 5 || v428 == 7))
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3736], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
                mPOINTER->Set(0);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3736], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
            ++j;
        }
        if (v427 == 3 && (v428 == 2 || v428 == 4 || v428 == 6 || v428 == 8 || v428 == 3 || v428 == 5 || v428 == 7))
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3738], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
                mPOINTER->Set(0);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3738], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
            ++j;
        }
    }
    switch (mPLAY->mWorldInfo.mTribeMasterCallAbility[mMYINFO->mUseAvatar.aTribe])
    {
    case 1:
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2819], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2819], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
        ++j;
        break;
    case 2:
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2820], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2820], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
        ++j;
        break;
    case 3:
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2821], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2821], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
        ++j;
        break;
    case 4:
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2822], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2822], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
        ++j;
        break;
    }
    if (mMYINFO->mUseAvatar.aTribe == mPLAY->mWorldInfo.mZone038WinTribe || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(mPLAY->mWorldInfo.mZone038WinTribe))
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[869], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[869], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
        sprintf(tString, "%d%%", 10);
        mUTIL->DrawFont2D(tString, checkX + 28 * (j % 7) + 3, 28 * (j / 7) + 17, 3);
        ++j;
    }
    if (tEnterZone != 124)
    {
        if (mPLAY->ReturnTribeRole(mMYINFO->mUseAvatar.aName, mMYINFO->mUseAvatar.aTribe) == 1)
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3989], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
                mPOINTER->Set(0);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3989], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
            ++j;
        }
        else if (mPLAY->ReturnTribeRole(mMYINFO->mUseAvatar.aName, mMYINFO->mUseAvatar.aTribe) == 2)
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3991], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
                mPOINTER->Set(0);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3991], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
            ++j;
        }
    }
    if (mMYINFO->mUseAvatar.aTevushi % 10000 > 0)
    {
        if (mMYINFO->mUseAvatar.aTevushi / 10000)
        {
            switch (mMYINFO->mUseAvatar.aTevushi / 10000)
            {
            case 1:
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4165], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
                    mPOINTER->Set(0);
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[4165], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
                break;
            case 2:
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4166], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
                    mPOINTER->Set(0);
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[4166], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
                break;
            case 3:
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4167], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
                    mPOINTER->Set(0);
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[4167], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
                break;
            }
        }
        else
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4164], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
                mPOINTER->Set(0);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[4164], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
        }
        ++j;
    }
    if (mMYINFO->mUseAvatar.aEventValue2 > 0)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4119], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[4119], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
        ++j;
    }
    if (tEnterZone != 297 && tEnterZone != 298 && tEnterZone != 299)
    {
        if (mPLAY->ReturnSymbolDamageUp(mMYINFO->mUseAvatar.aTribe) > 0)
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[870], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
                mPOINTER->Set(0);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[870], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
            sprintf(tString, "%d", mPLAY->ReturnSymbolNum(mMYINFO->mUseAvatar.aTribe));
            mUTIL->DrawFont2D(tString, checkX + 28 * (j % 7) + 10, 28 * (j / 7) + 17, 3);
            ++j;
        }
        if (mPLAY->ReturnSymbolDamageDown(mMYINFO->mUseAvatar.aTribe) < 0)
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[871], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
                mPOINTER->Set(0);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[871], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
            sprintf(tString, "%d%%", mPLAY->ReturnSymbolDamageDown(mMYINFO->mUseAvatar.aTribe));
            mUTIL->DrawFont2D(tString, checkX + 28 * (j % 7), 28 * (j / 7) + 17, 2);
            ++j;
        }
    }
    if (mPLAY->mWorldInfo.mTribeNokSanStone[mMYINFO->mUseAvatar.aTribe] > 0)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3749], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3749], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
        sprintf(tString, "+%d", mPLAY->mWorldInfo.mTribeNokSanStone[mMYINFO->mUseAvatar.aTribe]);
        mUTIL->DrawFont2D(tString, checkX + 28 * (j % 7) + 10, 28 * (j / 7) + 17, 3);
        ++j;
    }
    if (mPLAY->mWorldInfo.mTribeGeneralExperienceUpRatioInfo[mMYINFO->mUseAvatar.aTribe] > 0.0f)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[873], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[873], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
        ++j;
    }
    if (mPLAY->mWorldInfo.mTribeItemDropUpRatioInfo[mMYINFO->mUseAvatar.aTribe] > 0.0f)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[874], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[874], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
        ++j;
    }
    if (mPLAY->mWorldInfo.mTribeItemDropUpRatioForMyoungInfo[mMYINFO->mUseAvatar.aTribe] > 0.0f)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[875], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[875], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
        ++j;
    }
    if (mPLAY->mWorldInfo.mTribeKillOtherTribeAddValueInfo[mMYINFO->mUseAvatar.aTribe] > 0)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[876], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[876], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
        ++j;
    }
    if (mMYINFO->mUseAvatar.aPremium > 0)
    {
        if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::UI_PREMIUM_ICON], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
            mPOINTER->Set(0);
        GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::UI_PREMIUM_ICON], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
        ++j;
    }

    if (mUTIL->ReturnSetItemValue2(mPLAY->mAVATAR_OBJECT[0].mDATA.aEquipForView) == 103 || mUTIL->ReturnSetItemValue2(mPLAY->mAVATAR_OBJECT[0].mDATA.aEquipForView) == 102 || mUTIL->ReturnSetItemValue2(mPLAY->mAVATAR_OBJECT[0].mDATA.aEquipForView) == 101)
    {
        if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[41], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
            mPOINTER->Set(0);
        GIMAGE2D::DisplayPNG(&my.mPNG_UI[41], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
        ++j;
    }
    if (mMYINFO->mTribeAddCP == mMYINFO->mUseAvatar.aTribe)
    {
        if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::UI_CP_ADD_ICON], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
            mPOINTER->Set(0);
        GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::UI_CP_ADD_ICON], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
        ++j;
    }

    if (mPLAY->mWorldInfo.mZone038_DTMValue[mMYINFO->mUseAvatar.aTribe] > 0 && mPLAY->mWorldInfo.mZone038_DTMValue[mMYINFO->mUseAvatar.aTribe] <= 3)
    {
        switch (mPLAY->mWorldInfo.mZone038_DTMValue[mMYINFO->mUseAvatar.aTribe])
        {
        case 1: //Crit
            if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::UI_DTM_CRIT_ICON], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
                mPOINTER->Set(0);
            GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::UI_DTM_CRIT_ICON], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
            break;
        case 2: //Dmg
            if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::UI_DTM_DMG_ICON], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
                mPOINTER->Set(0);
            GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::UI_DTM_DMG_ICON], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
            break;
        case 3: //HP
            if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::UI_DTM_HP_ICON], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
                mPOINTER->Set(0);
            GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::UI_DTM_HP_ICON], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
            break;
        }
        ++j;
    }
    if (mMYINFO->mUseAvatar.aHalo == 96)
    {
        if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::UI_HALOMAX_ICON], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
            mPOINTER->Set(0);
        GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::UI_HALOMAX_ICON], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
        ++j;
    }
    for (i = 0; i < MAX_AVATAR_EFFECT_SORT_NUM; i++)
    {
        if (mMYINFO->mBuffInfo.aBuff[i][0] >= 1 && (i < 19 || i > 28))
        {
            v473 = (float)mMYINFO->mBuffInfo.aBuff[i][1] - (mApp->hPresentElapsedSeconds - mMYINFO->mElementValue[i]);
            if (v473 > 10.0f)
            {
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_BUFFICON[mMYINFO->mUseAvatar.aPreviousTribe][i], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
                    mPOINTER->Set(0);
                goto LABEL_319;
            }
            if (int(mApp->hPresentElapsedSeconds + mApp->hPresentElapsedSeconds) % 2 == 1)
            {
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_BUFFICON[mMYINFO->mUseAvatar.aPreviousTribe][i], checkX + 28 * (j % 7), 28 * (j / 7) + 5, mX, mY))
                    mPOINTER->Set(0);
            LABEL_319:
                GIMAGE2D::Display(&mGDATA->mUI_BUFFICON[mMYINFO->mUseAvatar.aPreviousTribe][i], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
            }
            ++j;
            continue;
        }
    }
    if (mMYINFO->mUseAvatar.aStateTimeEffect < 120 || mMYINFO->mUseAvatar.aStateTimeEffect == 360)
    {
        if (mMYINFO->mUseAvatar.aStateTimeEffect == 360)
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3651], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
            ++j;
        }
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[mMYINFO->mUseAvatar.aStateTimeEffect / 60 + 3267], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
        ++j;
    }
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aBufEffectTimeState == 1 && mPLAY->mAVATAR_OBJECT[0].mDATA.aBufSort >= 0 && mPLAY->mAVATAR_OBJECT[0].mDATA.aBufSort <= 4)
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[mPLAY->mAVATAR_OBJECT[0].mDATA.aBufSort + 3296], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
        ++j;
    }
    if (mMYINFO->mUseAvatar.aRankBuffType > 0)
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[mMYINFO->mUseAvatar.aRankBuffType + 3527], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
        ++j;
    }
    if (mMYINFO->mUseAvatar.aRageBuffState == 1)
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3601], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
        ++j;
    }
    if (mMYINFO->mUseAvatar.aRebirthNum > 0 && mMYINFO->mUseAvatar.aRebirthNum < 13)
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3224], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
        ++j;
    }
    if (mMYINFO->mUseAvatar.aRebirthNum > 6 && mMYINFO->mUseAvatar.aRebirthNum < 13)
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3225], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
        ++j;
    }
    if (mMYINFO->mUseAvatar.aDefenceUpNum > 0 && mMYINFO->mUseAvatar.aDefenceUpNum < 13)
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3839], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
        ++j;
    }
    if (mMYINFO->mUseAvatar.aMixSkillBuffTime > 0)
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3928], checkX + 28 * (j % 7), 28 * (j / 7) + 5);
        ++j;
    }
#pragma endregion BUFFICON
    if (mMYINFO->mCalenderActive)
    {
        uX = GIMAGE2D::GetPngXScreen(&my.mPNG_UI[PNG_UI::UI_CALENDER]);
        if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::UI_CALENDER], uX, uY, mX, mY))
            mPOINTER->Set(0);
        GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::UI_CALENDER], uX , uY);
    }

#pragma region HIDESHOWBUTTON
    if (mShowDescInfo == 1)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3054], mMYINFO->mScreenXSize - 174, mMYINFO->mScreenYSize - 55, mX, mY))
        {
            if (bIsClick[46])
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3056], mMYINFO->mScreenXSize - 174, mMYINFO->mScreenYSize - 55);
            else
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3055], mMYINFO->mScreenXSize - 174, mMYINFO->mScreenYSize - 55);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3054], mMYINFO->mScreenXSize - 174, mMYINFO->mScreenYSize - 55);
        }
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3051], mMYINFO->mScreenXSize - 174, mMYINFO->mScreenYSize - 55, mX, mY))
    {
        if (bIsClick[46])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3053], mMYINFO->mScreenXSize - 174, mMYINFO->mScreenYSize - 55);
        else
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3052], mMYINFO->mScreenXSize - 174, mMYINFO->mScreenYSize - 55);
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3051], mMYINFO->mScreenXSize - 174, mMYINFO->mScreenYSize - 55);
    }
#pragma endregion HIDESHOWBUTTON

#pragma region ZONE319
    if (tEnterZone == 319 || tEnterZone == 320 || tEnterZone == 321 || tEnterZone == 322 || tEnterZone == 323)
    {
        if (mMYINFO->mCheckLevelBattle319TypeInfo)
        {
            uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2703]);
            uY = 80;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2703], uX, uY);
            for (i = 0; i < 4; ++i)
            {
                tImgNumber = mMYINFO->mLevelBattle319TypeInfo[i] % 1000 / 100 + 2117;
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgNumber], uX + 104 * i + 32, uY + 28);
                tImgNumber = mMYINFO->mLevelBattle319TypeInfo[i] % 100 / 10 + 2117;
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgNumber], uX + 104 * i + 57, uY + 28);
                tImgNumber = mMYINFO->mLevelBattle319TypeInfo[i] % 10 + 2117;
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgNumber], uX + 104 * i + 82, uY + 28);
            }
            if (mMYINFO->mShowTop4Rank)
            {
                uX = mMYINFO->mScreenXSize - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3799]);
                uY = 191;
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3799], uX, uY);
                for (i = 0; i < 3 && mMYINFO->mZone319TopRank.aScore[i]; ++i)
                {
                    sprintf(tString, "%s", mMESSAGE->Return(mMYINFO->mZone319TopRank.aTribe[i] + 1112));
                    mUTIL->DrawFont2D(tString, (uX + 61) - mUTIL->ReturnStringLength(tString) / 2, uY + 42 * i + 79, 3);
                    sprintf(tString, "%s", mMYINFO->mZone319TopRank.aName[i]);
                    mUTIL->DrawFont2D(tString, (uX + 163) - mUTIL->ReturnStringLength(tString) / 2, uY + 42 * i + 79, 3);
                    sprintf(tString, "%d", mMYINFO->mZone319TopRank.aScore[i]);
                    mUTIL->DrawFont2D(tString, (uX + 241) - mUTIL->ReturnStringLength(tString) / 2, uY + 42 * i + 79, 3);
                }
            }
            else
            {
                uX = mMYINFO->mScreenXSize - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3802]);
                uY = 191;
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3802], uX, uY);
            }
        }
        if (mMYINFO->mCheck319TypeTop20RankState)
        {
            uX = 137;
            uY = 162;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3800], uX, uY);
            for (i = 0; i < 10 && mMYINFO->mZone319TopRank.aScore[i]; ++i)
            {
                sprintf(tString, "%d", mMYINFO->mZone319TypeLineUpRank[i]);
                int v235 = uY + 33 * i + 92;
                mUTIL->DrawFont2D(tString, (uX + 28) - mUTIL->ReturnStringLength(tString) / 2, v235, 3);
                sprintf(tString, "%s", mMESSAGE->Return(mMYINFO->mZone319TopRank.aTribe[i] + 1112));
                mUTIL->DrawFont2D(tString, (uX + 100) - mUTIL->ReturnStringLength(tString) / 2, v235, 3);
                sprintf(tString, "%s", mMYINFO->mZone319TopRank.aName[i]);
                mUTIL->DrawFont2D(tString, (uX + 218) - mUTIL->ReturnStringLength(tString) / 2, v235, 3);
                sprintf(tString, "%d", mMYINFO->mZone319TopRank.aScore[i]);
                mUTIL->DrawFont2D(tString, (uX + 322) - mUTIL->ReturnStringLength(tString) / 2, v235, 3);
            }
            for (i = 10; i < 20 && mMYINFO->mZone319TopRank.aScore[i]; ++i)
            {
                sprintf(tString, "%d", mMYINFO->mZone319TypeLineUpRank[i]);
                int v239 = uY + 33 * (i % 10) + 92;
                mUTIL->DrawFont2D(tString, (uX + 401) - mUTIL->ReturnStringLength(tString) / 2, v239, 3);
                sprintf(tString, "%s", mMESSAGE->Return(mMYINFO->mZone319TopRank.aTribe[i] + 1112));
                mUTIL->DrawFont2D(tString, (uX + 473) - mUTIL->ReturnStringLength(tString) / 2, v239, 3);
                sprintf(tString, "%s", mMYINFO->mZone319TopRank.aName[i]);
                mUTIL->DrawFont2D(tString, (uX + 591) - mUTIL->ReturnStringLength(tString) / 2, v239, 3);
                sprintf(tString, "%d", mMYINFO->mZone319TopRank.aScore[i]);
                mUTIL->DrawFont2D(tString, (uX + 695) - mUTIL->ReturnStringLength(tString) / 2, v239, 3);
            }
        }
    }
#pragma endregion ZONE319

#pragma region ZONE324
    if (tEnterZone == 324)
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2703]);
        uY = 80;
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[4121], uX, uY);
        for (i = 0; i < 4; ++i)
        {
            tImgNumber = mMYINFO->unk_CD8C[i] % 1000 / 100 + 2117;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgNumber], uX + 104 * i + 32, uY + 28);
            tImgNumber = mMYINFO->unk_CD8C[i] % 100 / 10 + 2117;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgNumber], uX + 104 * i + 57, uY + 28);
            tImgNumber = mMYINFO->unk_CD8C[i] % 10 + 2117;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgNumber], uX + 104 * i + 82, uY + 28);
        }
    }
#pragma endregion ZONE324

#pragma region DESCINFO
    if (mShowDescInfo == 1)
    {
        sXX = mMYINFO->mScreenXSize - 3;//139;
        sYY = mMYINFO->mScreenYSize - 75;


        memset(tString, 0, sizeof(tString));
        DrawInfoDate(tString, tDateInfo, 81, mMYINFO->mUseAvatar.aInventoryDate, sXX, &sYY);
        DrawInfoDate(tString, tDateInfo, 82, mMYINFO->mUseAvatar.aStoreDate, sXX, &sYY);
        //		DrawInfoDate( tString, tDateInfo, 1311, mMYINFO->mUseAvatar.aSearchAndBuyDate,             sXX, &sYY );
        DrawInfoDate(tString, tDateInfo, 1648, mMYINFO->mUseAvatar.aAutoBuffTime, sXX, &sYY);
        //for ( i = 0; i < 10; ++i )
        //	if ( mMYINFO->mUseAvatar.aCostumeDate[i] > 0 )
        DrawInfoTime(tString, 84, 79, mMYINFO->mUseAvatar.aFightingGodForDestroy, sXX, &sYY);
        DrawInfoTime(tString, 85, 79, mMYINFO->mUseAvatar.aDoubleExpTime1, sXX, &sYY);
        DrawInfoTime(tString, 1425, 79, mMYINFO->mUseAvatar.aDoubleExpTime2, sXX, &sYY);
        DrawInfoTime(tString, 86, 80, mMYINFO->mUseAvatar.aDoubleKillNumTime, sXX, &sYY);
        DrawInfoTime(tString, 1136, 80, mMYINFO->mUseAvatar.aDoubleKillNumTime2, sXX, &sYY);
        DrawInfoTime(tString, 87, 80, mMYINFO->mUseAvatar.aDoubleKillExpTime, sXX, &sYY);
        DrawInfoTime(tString, 88, 80, mMYINFO->mUseAvatar.aProtectForDeath, sXX, &sYY);
        DrawInfoTime(tString, 89, 80, mMYINFO->mUseAvatar.aProtectForDestroy, sXX, &sYY);
        DrawInfoTime(tString, 2655, 80, mMYINFO->mUseAvatar.aPreventForSmelt, sXX, &sYY);
        DrawInfoTime(tString, 1182, 80, mMYINFO->mUseAvatar.aProtectForHalo, sXX, &sYY);
        DrawInfoTime(tString, 2982, 80, mMYINFO->mUseAvatar.aProtectForCostume, sXX, &sYY);
        DrawInfoTime(tString, 90, 79, mMYINFO->mUseAvatar.aZone101Time, sXX, &sYY);
        DrawInfoTime(tString, 91, 79, mMYINFO->mUseAvatar.aZone125Time, sXX, &sYY);
        DrawInfoTime(tString, 92, 79, mMYINFO->mUseAvatar.aZone126Time, sXX, &sYY);
        DrawInfoTime(tString, 93, 80, mMYINFO->mUseAvatar.aZone175Time, sXX, &sYY);
        DrawInfoTime(tString, 741, 80, mMYINFO->mUseAvatar.aLifePotionConvertNum, sXX, &sYY);
        DrawInfoTime(tString, 742, 80, mMYINFO->mUseAvatar.aManaPotionConvertNum, sXX, &sYY);
        DrawInfoTime(tString, 919, 79, mMYINFO->mUseAvatar.aAnimalTime, sXX, &sYY);
        DrawInfoTime(tString, 985, 79, mMYINFO->mUseAvatar.aDropItemTime, sXX, &sYY);
        DrawInfoTime(tString, 986, 80, mMYINFO->mUseAvatar.aHighItemValue, sXX, &sYY);
        DrawInfoTime(tString, 987, 80, mMYINFO->mUseAvatar.aAddItemValue, sXX, &sYY);
        DrawInfoTime(tString, 2980, 80, mMYINFO->mUseAvatar.aImproveItemValue, sXX, &sYY);
        DrawInfoTime(tString, 1197, 79, mMYINFO->mUseAvatar.aSilverTime, sXX, &sYY);
        DrawInfoTime(tString, 1287, 79, mMYINFO->mUseAvatar.aGoldTime, sXX, &sYY);
        DrawInfoTime(tString, 1198, 79, mMYINFO->mUseAvatar.aZone234Time, sXX, &sYY);
        DrawInfoTime(tString, 1199, 79, mMYINFO->mUseAvatar.aZone235Time, sXX, &sYY);
        DrawInfoTime(tString, 1200, 79, mMYINFO->mUseAvatar.aZone236Time, sXX, &sYY);
        DrawInfoTime(tString, 1201, 79, mMYINFO->mUseAvatar.aZone237Time, sXX, &sYY);
        DrawInfoTime(tString, 1202, 79, mMYINFO->mUseAvatar.aZone238Time, sXX, &sYY);
        DrawInfoTime(tString, 1203, 79, mMYINFO->mUseAvatar.aZone239Time, sXX, &sYY);
        DrawInfoTime(tString, 1204, 79, mMYINFO->mUseAvatar.aZone240Time, sXX, &sYY);
        DrawInfoTime(tString, 1239, 80, mMYINFO->mUseAvatar.aZone241Time, sXX, &sYY);
        DrawInfoTime(tString, 2559, 80, mMYINFO->mUseAvatar.aChallengeNum, sXX, &sYY);
        DrawInfoTime(tString, 1292, 80, mMYINFO->mUseAvatar.aZone234X2Time, sXX, &sYY);
        DrawInfoTime(tString, 1293, 80, mMYINFO->mUseAvatar.aZone235X2Time, sXX, &sYY);
        DrawInfoTime(tString, 1393, 79, mMYINFO->mUseAvatar.aBuffX2Time, sXX, &sYY);
        DrawInfoTime(tString, 1439, 80, mMYINFO->mUseAvatar.aReturnTribeNum, sXX, &sYY);
        DrawInfoTime(tString, 1440, 79, mMYINFO->mUseAvatar.aPetExpX2Time, sXX, &sYY);
        DrawInfoTime(tString, 2666, 0,	mMYINFO->mUseAvatar.aBloodCoin, sXX, &sYY );
        DrawInfoTime(tString, 2700, 80, mMYINFO->mUseAvatar.aHeavenlyTicket, sXX, &sYY);
        DrawInfoTime(tString, 2749, 79, mMYINFO->mUseAvatar.aMammothRoad, sXX, &sYY);
        DrawInfoDate(tString, tDateInfo, 1345, mMYINFO->mUseAvatar.aBattleEnterDate, sXX, &sYY);
        DrawInfoTime(tString, 1527, 79, mMYINFO->mUseAvatar.aDmgBoost, sXX, &sYY);
        DrawInfoTime(tString, 1528, 79, mMYINFO->mUseAvatar.aHPBoost, sXX, &sYY);
        DrawInfoTime(tString, 1529, 79, mMYINFO->mUseAvatar.aCriBoost, sXX, &sYY);
        DrawInfoTime(tString, 2189, 79, mMYINFO->mUseAvatar.aWarriorPill, sXX, &sYY);
        DrawInfoTime(tString, 2718, 80, mMYINFO->mUseAvatar.aDungeonEvent, sXX, &sYY);
        DrawInfoTime(tString, 2718, 80, mMYINFO->mUseAvatar.aDungeonEvent, sXX, &sYY);
        #ifdef LNW33
        DrawInfoDate(tString, tDateInfo, 1890, mMYINFO->mUseAvatar.aAutoTime, sXX, &sYY );
        DrawInfoTime(tString,1889,  79,	mMYINFO->mUseAvatar.aAutoTime2, sXX, &sYY );
        #endif
        DrawInfoTime(tString, 1898, 79, mMYINFO->mUseAvatar.aZone050Time, sXX, &sYY);
        DrawInfoTime(tString, 1902, 80, mMYINFO->mUseAvatar.aProtectForRefine, sXX, &sYY);
        DrawInfoTime(tString, 2582, 79, mMYINFO->mUseAvatar.aGoldenLakeTime, sXX, &sYY);
        DrawInfoTime(tString, 1956, 79, mMYINFO->mUseAvatar.aZone050Time2, sXX, &sYY);
        DrawInfoDate(tString, tDateInfo, 1895, mMYINFO->mUseAvatar.aProxyShopDate, sXX, &sYY);
        DrawInfoTime(tString, 2118, 80, mMYINFO->mUseAvatar.aTribeNotifyNum, sXX, &sYY);
        DrawInfoTime(tString, 2144, 79, mMYINFO->mUseAvatar.aAnimalDoubleExp, sXX, &sYY);
        DrawInfoTime(tString, 2151, 79, mMYINFO->mUseAvatar.aAnimalAbsorbTime, sXX, &sYY);
        DrawInfoTime(tString, 2187, 79, mMYINFO->mUseAvatar.aRageDoubleEffect, sXX, &sYY);
        DrawInfoTime(tString, 2188, 80, mMYINFO->mUseAvatar.aRageBuffPotion, sXX, &sYY);
        DrawInfoTime(tString, 2240, 79, mMYINFO->mUseAvatar.aWarriorScroll, sXX, &sYY);
        DrawInfoTime(tString, 2311, 80, mMYINFO->mUseAvatar.aProtectForWing, sXX, &sYY);
        DrawInfoTime(tString, 2353, 80, mMYINFO->mUseAvatar.aProtectForDestroy2, sXX, &sYY);
        DrawInfoTime(tString, 2379, 79, mMYINFO->mUseAvatar.aCriticalSpeedTime, sXX, &sYY);
        DrawInfoTime(tString, 2381, 79, mMYINFO->mUseAvatar.aZone038Ticket, sXX, &sYY);
        DrawInfoTime(tString, 2382, 80, mMYINFO->mStatBalance, sXX, &sYY);
        DrawInfoDate(tString, tDateInfo, 2370, mMYINFO->mUseAvatar.aPetBagDate, sXX, &sYY);
        DrawInfoTime(tString, 2395, 79, mMYINFO->mUseAvatar.aBywonjiTime, sXX, &sYY);
        #ifndef USE_PREMIUM_LONGTIME
        DrawInfoDate(tString, tDateInfo, 2501, mMYINFO->mUseAvatar.aPremium, sXX, &sYY);
        #else
        DrawInfoDate2(tString, tDateInfo, 2501, mMYINFO->mUseAvatar.aPremium, sXX, &sYY);
        #endif
        DrawInfoTime(tString, 2527, 80, mMYINFO->mUseAvatar.aProtectForCombine, sXX, &sYY);
        DrawInfoTime(tString, 2731, 1275, mMYINFO->mUseAvatar.aTevushi % 10000, sXX, &sYY);
        DrawInfoTime(tString, 2678, 1275, mMYINFO->mUseAvatar.aEventValue2, sXX, &sYY);
        DrawInfoTime(tString, 2690, 80, mMYINFO->mUseAvatar.aEventValue4, sXX, &sYY);
        DrawInfoTime(tString, 2823, 0, mMYINFO->mUseAvatar.aWarPoint, sXX, &sYY);
    }
#pragma endregion DESCINFO

#pragma region RATEINFO
    sX = mMYINFO->mScreenXSize - 3;//882;
    sY = 190;
    if (!mShowMiniMap)
        sY = 55;
    if (mShowDescInfo == 1)
    {
        int leftY = 70;//150

        if (mMYINFO->mClientTickNew > 0)// && mMYINFO->mUserSort > 0 )
        {
            sprintf(tString, "Server Time : %02d / %02d %02d:%02d %s", (int)mMYINFO->mServerMon, (int)mMYINFO->mServerDay, (int)mMYINFO->mServerHour, (int)mMYINFO->mServerMin, mMYINFO->mServerWDay);
            //mUTIL->DrawFont2D( tString, 10, 150, 3 );
            mUTIL->DrawFont2D(tString, 10, leftY, 3);
            leftY += 15;
        }

        extern long long pingMs;
        sprintf(tString, "Network Latency : %ld ms", pingMs);
        mUTIL->DrawFont2D(tString, 10, leftY, 3);
        leftY += 15;

        if (mMYINFO_HeroPoint > 0)
        {
            sprintf(tString, "Hero Points : %d", mMYINFO_HeroPoint);
            mUTIL->DrawFont2D(tString, 10, leftY, 3);
            leftY += 15;
        }
        //sprintf( tString, "DS Point : %d", mMYINFO->mUseAvatar.aBloodCoin );
        //if (mMYINFO->mUseAvatar.aBloodCoin > 0)
        //{
        //    sprintf(tString, mMESSAGE->Return(2666), mMYINFO->mUseAvatar.aBloodCoin);
        //    mUTIL->DrawFont2D(tString, 10, leftY, 3);
        //    leftY += 15;
        //}

        #ifdef LNW33
        if (mZONEMAININFO->CheckZone175TypeZoneNumber2())
        {
            int tColorNumber;
            strcpy(tString, "Labyrinth Damage: ");
            mUTIL->ChangeMoneyToString(mAttack175BossDmg, &tString[strlen(tString)], &tColorNumber);
            mUTIL->DrawFont2D(tString, 10, leftY, 3);
            leftY += 15;
        }
        #endif
        
	    //#define SONGKRAN_EVENT
	    #ifdef SONGKRAN_EVENT
        if( mMYINFO->mUseAvatar.aLevel2 == MAX_LIMIT_HIGH_LEVEL_NUM && mMYINFO->mUseAvatar.aCostumeIndex >= 10 && IsSwimCostume(mMYINFO->mUseAvatar.aCostume[mMYINFO->mUseAvatar.aCostumeIndex % MAX_AVATAR_COSTUME_NUM]))
        {
            sprintf(tString, "Songkran Event");
            mUTIL->DrawFont2D(tString, 10, leftY, 3);
            leftY += 15;
        }
        #endif


        if (bCanDrawMiniMap) {

            if (mMYINFO->mGeneralExperienceUpRatio > 10)
            {
                #ifndef LNW33
                DrawServerRate(tString, 1724, mMYINFO->mGeneralExperienceUpRatio / 10, sX, &sY);
                #else

                switch ( tEnterZone )
                {
                case 39:
                case 144:
                case 145:
                case 313:
                    {
                        sprintf(tString, "EXP x %d.5", mMYINFO->mGeneralExperienceUpRatio / 10 );
                        mUTIL->DrawFont2D(tString, sX - mGXD->GetStringLength(tString), sY, 3);
                        sY += 15;
                    }
                    break;
                default:
                    DrawServerRate(tString, 1724, mMYINFO->mGeneralExperienceUpRatio / 10, sX, &sY);
                    break;
                }

                #endif
            }

            if (mMYINFO->mItemDropUpRatio > 10)
            {
                #ifndef LNW33
                DrawServerRate(tString, 1725, mMYINFO->mItemDropUpRatio / 10, sX, &sY);
                #else

                switch ( tEnterZone )
                {
                case 39:
                case 144:
                case 145:
                case 313:
                    {
                        sprintf(tString, "DROP x %d.5", mMYINFO->mItemDropUpRatio / 10 );
                        mUTIL->DrawFont2D(tString, sX - mGXD->GetStringLength(tString), sY, 3);
                        sY += 15;
                    }
                    break;
                default:
                    DrawServerRate(tString, 1725, mMYINFO->mItemDropUpRatio / 10, sX, &sY);
                    break;
                }

                #endif
            }
            if (mMYINFO->mKillOtherTribeAddValue > 0)
                DrawServerRate(tString, 1726, mMYINFO->mKillOtherTribeAddValue, sX, &sY);
            if (mMYINFO->mPvPDamageUpRatio > 10 && (mMYINFO->mPvPDamageUpTribe == mMYINFO->mUseAvatar.aTribe || mMYINFO->mPvPDamageUpTribe == 4))
                DrawServerRate(tString, 2271, 10 * (mMYINFO->mPvPDamageUpRatio - 10), sX, &sY);
            if (mMYINFO->mPvMDamageUpRatio > 10 && (mMYINFO->mPvMDamageUpTribe == mMYINFO->mUseAvatar.aTribe || mMYINFO->mPvMDamageUpTribe == 4))
                DrawServerRate(tString, 2272, 10 * (mMYINFO->mPvMDamageUpRatio - 10), sX, &sY);
            if (mMYINFO->mMaxPotionEventNum > 0 && (mMYINFO->mMaxPotionEventTribe == mMYINFO->mUseAvatar.aTribe || mMYINFO->mMaxPotionEventTribe == 4))
                DrawServerRate(tString, 2273, 10 * (mMYINFO->mMaxPotionEventNum - 10), sX, &sY);
            if (mMYINFO_PetExp > 0)
                DrawServerRate2(tString, sX, &sY, "Pet Exp x %d%s", mMYINFO_PetExp, "%");
            if (mMYINFO_MountExp > 0)
                DrawServerRate2(tString, sX, &sY, "Mount Exp x %.3f", (float)mMYINFO_MountExp * 0.001f);
            //if (mMYINFO->mClientTickNew > 0)
            //{
                //if ( mMYINFO->mServerMon <= 2 )
                //{
                //    if( mMYINFO->mServerMon == 2 && mMYINFO->mServerDay <= 18 )
                //    {
                //        DrawServerRate2( tString, sX, &sY, "Topup GP x 1.5" );
                //        DrawServerRate2( tString, sX, &sY, "Topup PP x 1.0" );
                //    }
                //}
                //if (
                //    (mMYINFO->mServerMon == 12) ||
                //    (mMYINFO->mServerMon == 1) ||
                //    (mMYINFO->mServerMon == 2 && mMYINFO->mServerDay <= 7)
                //    )
                //{
                //    DrawServerRate2(tString, sX, &sY, "Topup GP x 1.5");
                //    DrawServerRate2(tString, sX, &sY, "Topup PP x 1.0");
                //}
            //}
        }
    }
#pragma endregion RATEINFO    

#pragma region MINIMAP
    if (bCanDrawMiniMap) {
        tBoxMinX = 0.0f;
        tBoxMaxX = 0.0f;
        tBoxMinZ = 0.0f;
        tBoxMaxZ = 0.0f;
        QUADTREENODE_FOR_GXD* tQuadtree = mGDATA->mZONE.mWORLD.mQuadtree;
        if (tQuadtree)
        {
            tBoxMinX = tQuadtree->mBoxMin[0];
            tBoxMaxX = tQuadtree->mBoxMax[0];
            tBoxMinZ = -tQuadtree->mBoxMin[2];
            tBoxMaxZ = -tQuadtree->mBoxMax[2];
        }
        tMinimapWidth = mGDATA->mZONE.mMINIMAP[mMiniMapType].mTextureInfo.Width;
        tMinimapHeight = mGDATA->mZONE.mMINIMAP[mMiniMapType].mTextureInfo.Height;
        uX = mMYINFO->mScreenXSize - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[241]);
        uY = 0;

        if (bCanDrawMiniMap) {
            if (mShowMiniMap == 1)
            {
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[241], uX, uY, mX, mY))
                    mPOINTER->Set(0);
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[242], uX, uY, mX, mY))
            {
                mPOINTER->Set(0);
            }
            if (mShowMiniMap == 1)
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[241], uX, uY);
                //GIMAGE2D::Display(&mGDATA->mUI_MAIN[mMAIN->ReturnWorldNameImageForConnect(mMAIN->mWorldIndex)], uX + 10, 175);
            }
            else
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[242], uX, uY);
                //GIMAGE2D::Display(&mGDATA->mUI_MAIN[mMAIN->ReturnWorldNameImageForConnect(mMAIN->mWorldIndex)], uX + 10, 40);
            }
        }

        //
        //float taLocation[3];
        //int a1a = mCHUGSOUNG_WAR_UI->ZoneIndex(mMYINFO->mPresentZoneNumber);
        //if (a1a != -1)
        //{
        //    mUTIL->ReturnChugSoungWarCastleInfo(a1a, taLocation);
        //    tLocationX = taLocation[0];
        //    tLocationZ = -taLocation[2];
        //
        //    printf("minX:%f, maxX:%f\n", tBoxMinX, tBoxMaxX);
        //    printf("minZ:%f, maxZ:%f\n", tBoxMinZ, tBoxMaxZ);
        //    printf("%d, %d\n", int(tLocationX - tBoxMinX), int(tLocationZ - tBoxMaxZ));
        //}
        //

        strcpy( tString, mZONENAME->Return( tEnterZone ) );
        mUTIL->DrawFont2D(tString, (uX + 68) - mUTIL->ReturnStringLength(tString) / 2, uY + 5, 1);
        tLocationX = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0];
        tLocationZ = -mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2];
        if (tEnterZone != 341)
        {
            sprintf(tString, "%d , %d", int(tLocationX - tBoxMinX), int(tLocationZ - tBoxMaxZ));
            mUTIL->DrawFont2D(tString, (uX + 68) - mUTIL->ReturnStringLength(tString) / 2, uY + 25, 1);
            //sprintf(tString, "%f , %f", tLocationX, tLocationZ);
            //mUTIL->DrawFont2D(tString, (uX + 68) - mUTIL->ReturnStringLength(tString) / 2, uY + 35, 1);
        }


        if (mShowMiniMap == 1)
        {
            if (bIsClick[10])
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[246], uX + 132, uY + 3);
            else
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[245], uX + 132, uY + 3);
        }
        else if (bIsClick[10])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[248], uX + 132, uY + 3);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[247], uX + 132, uY + 3);
        }
        if (mShowMiniMap == 1)
        {
            tLocationX = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0];
            tLocationZ = -mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2];
            v449 = uX + 76;
            v469 = uY + 106;
            switch (mMiniMapType)
            {
            case 0:
                v430 = int((float)tMinimapHeight * (tLocationZ - tBoxMaxZ) / (tBoxMinZ - tBoxMaxZ));
                a5 = int((float)tMinimapWidth * (tLocationX - tBoxMinX) / (tBoxMaxX - tBoxMinX)) - 72;
                if (a5 >= 0)
                {
                    if (a5 > tMinimapWidth - 145)
                    {
                        v449 = a5 + v449 - (tMinimapWidth - 145);
                        a5 = tMinimapWidth - 145;
                    }
                }
                else
                {
                    v449 += a5;
                    a5 = 0;
                }
                a6 = v430 - 64;
                if (a6 >= 0)
                {
                    if (a6 > tMinimapHeight - 128)
                    {
                        v469 = a6 + v469 - (tMinimapHeight - 128);
                        a6 = tMinimapHeight - 128;
                    }
                }
                else
                {
                    v469 += a6;
                    a6 = 0;
                }
                break;
            case 1:
                v431 = int((float)tMinimapHeight * (tLocationZ - tBoxMaxZ) / (tBoxMinZ - tBoxMaxZ));
                a5 = int((float)tMinimapWidth * (tLocationX - tBoxMinX) / (tBoxMaxX - tBoxMinX)) - 72;
                if (a5 >= 0)
                {
                    if (a5 > tMinimapWidth - 145)
                    {
                        v449 = a5 + v449 - (tMinimapWidth - 145);
                        a5 = tMinimapWidth - 145;
                    }
                }
                else
                {
                    v449 += a5;
                    a5 = 0;
                }
                a6 = v431 - 64;
                if (a6 >= 0)
                {
                    if (a6 > tMinimapHeight - 128)
                    {
                        v469 = a6 + v469 - (tMinimapHeight - 128);
                        a6 = tMinimapHeight - 128;
                    }
                }
                else
                {
                    v469 += a6;
                    a6 = 0;
                }
                break;
            case 2:
                v449 = uX + int((float)tMinimapWidth * (tLocationX - tBoxMinX) / (tBoxMaxX - tBoxMinX)) + 4;
                v469 = uY + int((float)tMinimapHeight * (tLocationZ - tBoxMaxZ) / (tBoxMinZ - tBoxMaxZ)) + 42;
                v460 = 0;
                v441 = 0;
                mGDATA->mZONE.mMINIMAP[mMiniMapType].Draw( uX + 4, uY + 42, 0, 0, 0, 0, 0);
                break;
            }
            if(mMiniMapType != 2)
            {
                v460 = a5;
                v441 = a6;
                mGDATA->mZONE.mMINIMAP[mMiniMapType].Draw(uX + 4, uY + 42, 1, a5, a6, 145, 128);
            }

            for (i = 0; i < mPLAY->MAX_NPC_OBJECT; ++i)
            {
                if (mPLAY->mNPC_OBJECT[i].mCheckValidState && mPLAY->mNPC_OBJECT[i].nInfo->nType != 4)
                {
                    tLocationX = mPLAY->mNPC_OBJECT[i].nAction.aLocation[0];
                    tLocationZ = -mPLAY->mNPC_OBJECT[i].nAction.aLocation[2];
                    v449 = uX + int((float)tMinimapWidth * (tLocationX - tBoxMinX) / (tBoxMaxX - tBoxMinX)) + 4 - v460;
                    v469 = uY + int((float)tMinimapHeight * (tLocationZ - tBoxMaxZ) / (tBoxMinZ - tBoxMaxZ)) + 42 - v441;
                    BOOL isValidMiniMap = v449 >= uX + 4 && v449 <= uX + 150 && v469 >= uY + 42 && v469 <= uY + 168;
                    if (!isValidMiniMap)
                        continue;
                    if (mMiniMapType == 0)
                    {
                        switch (mPLAY->mNPC_OBJECT[i].nInfo->nTribe)
                        {
                        case 1:
                            tImgNumber = 2349;
                            break;
                        case 2:
                            tImgNumber = 2352;
                            break;
                        case 3:
                            tImgNumber = 2355;
                            break;
                        case 4:
                            tImgNumber = 2358;
                            break;
                        case 5:
                            tImgNumber = 2361;
                            break;
                        }
                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgNumber], v449 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[tImgNumber]) / 2, v469 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[tImgNumber]) / 2);
                        if (mPLAY->mNPC_OBJECT[i].nInfo->nIndex == mMYINFO->ReturnQuestNextNPCNumber() && int(mApp->hPresentElapsedSeconds + mApp->hPresentElapsedSeconds) % 2 == 1)
                        {
                            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2467], v449 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2467]) / 2, v469 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2467]) / 2);
                        }
                    }
                    else if (mMiniMapType == 1)
                    {
                        tLocationX = mPLAY->mNPC_OBJECT[i].nAction.aLocation[0];
                        tLocationZ = -mPLAY->mNPC_OBJECT[i].nAction.aLocation[2];
                        v449 = uX + int((float)tMinimapWidth * (tLocationX - tBoxMinX) / (tBoxMaxX - tBoxMinX)) + 4 - v460;
                        v469 = uY + int((float)tMinimapHeight * (tLocationZ - tBoxMaxZ) / (tBoxMinZ - tBoxMaxZ)) + 42 - v441;
                        switch (mPLAY->mNPC_OBJECT[i].nInfo->nTribe)
                        {
                        case 1:
                            tImgNumber = 2350;
                            break;
                        case 2:
                            tImgNumber = 2353;
                            break;
                        case 3:
                            tImgNumber = 2356;
                            break;
                        case 4:
                            tImgNumber = 2359;
                            break;
                        case 5:
                            tImgNumber = 2362;
                            break;
                        }
                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgNumber], v449 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[tImgNumber]) / 2, v469 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[tImgNumber]) / 2);
                        if (mPLAY->mNPC_OBJECT[i].nInfo->nIndex == mMYINFO->ReturnQuestNextNPCNumber() && int(mApp->hPresentElapsedSeconds + mApp->hPresentElapsedSeconds) % 2 == 1)
                        {
                            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2468], v449 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2468]) / 2, v469 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2468]) / 2);
                        }
                    }
                }
            }
            v434 = 0;
            for (i = 0; i < mPLAY->MAX_NPC_OBJECT; ++i)
            {
                if (mPLAY->mNPC_OBJECT[i].mCheckValidState && mPLAY->mNPC_OBJECT[i].nInfo->nType != 4)
                {
                    if (mMiniMapType)
                    {
                        if (mMiniMapType == 1)
                        {
                            tLocationX = mPLAY->mNPC_OBJECT[i].nAction.aLocation[0];
                            tLocationZ = -mPLAY->mNPC_OBJECT[i].nAction.aLocation[2];
                            v449 = uX + int((float)tMinimapWidth * (tLocationX - tBoxMinX) / (tBoxMaxX - tBoxMinX)) + 4 - v460;
                            v469 = uY + int((float)tMinimapHeight * (tLocationZ - tBoxMaxZ) / (tBoxMinZ - tBoxMaxZ)) + 42 - v441;
                            if (v449 >= uX + 4 && v449 <= uX + 150 && v469 >= uY + 42 && v469 <= uY + 168)
                            {
                                switch (mPLAY->mNPC_OBJECT[i].nInfo->nTribe)
                                {
                                case 1:
                                    tImgNumber = 2350;
                                    break;
                                case 2:
                                    tImgNumber = 2353;
                                    break;
                                case 3:
                                    tImgNumber = 2356;
                                    break;
                                case 4:
                                    tImgNumber = 2359;
                                    break;
                                case 5:
                                    tImgNumber = 2362;
                                    break;
                                }
                                if (!v434)
                                {
                                    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[tImgNumber], v449 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[tImgNumber]) / 2, v469 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[tImgNumber]) / 2, mX, mY))
                                    {
                                        v434 = 1;
                                        sprintf(tString, "%s", mPLAY->mNPC_OBJECT[i].nInfo->nName);
                                        mUTIL->DrawFont2D(tString, v449 - mUTIL->ReturnStringLength(tString) / 2, 469 - 15, 1);
                                    }
                                }
                                if (mPLAY->mNPC_OBJECT[i].nInfo->nIndex == mMYINFO->ReturnQuestNextNPCNumber())
                                {
                                    sprintf(tString, "%s", mPLAY->mNPC_OBJECT[i].nInfo->nName);
                                    mUTIL->DrawFont2D(tString, v449 - mUTIL->ReturnStringLength(tString) / 2, v469 - 15, 3);
                                }
                            }
                        }
                    }
                    else
                    {
                        tLocationX = mPLAY->mNPC_OBJECT[i].nAction.aLocation[0];
                        tLocationZ = -mPLAY->mNPC_OBJECT[i].nAction.aLocation[2];
                        v449 = uX + int((float)tMinimapWidth * (tLocationX - tBoxMinX) / (tBoxMaxX - tBoxMinX)) + 4 - v460;
                        v469 = uY + int((float)tMinimapHeight * (tLocationZ - tBoxMaxZ) / (tBoxMinZ - tBoxMaxZ)) + 42 - v441;
                        if (v449 >= uX + 4 && v449 <= uX + 150 && v469 >= uY + 42 && v469 <= uY + 168)
                        {
                            switch (mPLAY->mNPC_OBJECT[i].nInfo->nTribe)
                            {
                            case 1:
                                tImgNumber = 2349;
                                break;
                            case 2:
                                tImgNumber = 2352;
                                break;
                            case 3:
                                tImgNumber = 2355;
                                break;
                            case 4:
                                tImgNumber = 2358;
                                break;
                            case 5:
                                tImgNumber = 2361;
                                break;
                            default:
                                break;
                            }
                            if (!v434)
                            {
                                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[tImgNumber], v449 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[tImgNumber]) / 2, v469 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[tImgNumber]) / 2, mX, mY))
                                {
                                    v434 = 1;
                                    sprintf(tString, "%s", mPLAY->mNPC_OBJECT[i].nInfo->nName);
                                    mUTIL->DrawFont2D(tString, v449 - mUTIL->ReturnStringLength(tString) / 2, v469 - 15, 1);
                                }
                            }
                            if (mPLAY->mNPC_OBJECT[i].nInfo->nIndex == mMYINFO->ReturnQuestNextNPCNumber())
                            {
                                sprintf(tString, "%s", mPLAY->mNPC_OBJECT[i].nInfo->nName);
                                mUTIL->DrawFont2D(tString, v449 - mUTIL->ReturnStringLength(tString) / 2, v469 - 15, 3);
                            }
                        }
                    }
                }
            }
            for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT; ++i)
            {
                if (mPLAY->mMONSTER_OBJECT[i].mCheckValidState)
                {
                    if (mMiniMapType)
                    {
                        if (mMiniMapType == 1)
                        {
                            tLocationX = mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation[0];
                            tLocationZ = -mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation[2];
                            v449 = uX + int((float)tMinimapWidth * (tLocationX - tBoxMinX) / (tBoxMaxX - tBoxMinX)) + 4 - v460;
                            v469 = uY + int((float)tMinimapHeight * (tLocationZ - tBoxMaxZ) / (tBoxMinZ - tBoxMaxZ)) + 42 - v441;
                            if (v449 >= uX + 4 && v449 <= uX + 150 && v469 >= uY + 42 && v469 <= uY + 168 && !mUTIL->CheckMonsterForMe(&mPLAY->mMONSTER_OBJECT[i]))
                            {
                                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2371], v449 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2371]) / 2, v469 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2371]) / 2);
                            }
                        }
                    }
                    else
                    {
                        tLocationX = mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation[0];
                        tLocationZ = -mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation[2];
                        v449 = uX + int((float)tMinimapWidth * (tLocationX - tBoxMinX) / (tBoxMaxX - tBoxMinX)) + 4 - v460;
                        v469 = uY + int((float)tMinimapHeight * (tLocationZ - tBoxMaxZ) / (tBoxMinZ - tBoxMaxZ)) + 42 - v441;
                        if (v449 >= uX + 4 && v449 <= uX + 150 && v469 >= uY + 42 && v469 <= uY + 168 && !mUTIL->CheckMonsterForMe(&mPLAY->mMONSTER_OBJECT[i]))
                        {
                            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2370], v449 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2370]) / 2, v469 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2370]) / 2);
                        }
                    }
                }
            }
            if (mMiniMapType)
            {
                if (mMiniMapType == 1)
                {
                    tLocationX = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0];
                    tLocationZ = -mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2];
                    v433 = int((float)tMinimapHeight * (tLocationZ - tBoxMaxZ) / (tBoxMinZ - tBoxMaxZ));
                    v449 = uX + 76;
                    v469 = uY + 106;
                    a5 = int((float)tMinimapWidth * (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0] - tBoxMinX) / (tBoxMaxX - tBoxMinX)) - 72;
                    if (a5 >= 0)
                    {
                        if (a5 > tMinimapWidth - 145)
                        {
                            v449 = a5 + v449 - (tMinimapWidth - 145);
                            a5 = tMinimapWidth - 145;
                        }
                    }
                    else
                    {
                        v449 += a5;
                        a5 = 0;
                    }
                    a6 = v433 - 64;
                    if (v433 - 64 >= 0)
                    {
                        if (a6 > tMinimapHeight - 128)
                        {
                            v469 = a6 + v469 - (tMinimapHeight - 128);
                            a6 = tMinimapHeight - 128;
                        }
                    }
                    else
                    {
                        v469 += a6;
                        a6 = 0;
                    }
                }
                else if (mMiniMapType == 2)
                {
                    tLocationX = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0];
                    tLocationZ = -mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2];
                    v449 = uX + int((float)tMinimapWidth * (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0] - tBoxMinX) / (tBoxMaxX - tBoxMinX)) + 4;
                    v469 = uY + int((float)tMinimapHeight * (tLocationZ - tBoxMaxZ) / (tBoxMinZ - tBoxMaxZ)) + 42;
                }
            }
            else
            {
                tLocationX = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0];
                tLocationZ = -mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2];
                v432 = int((float)tMinimapHeight * (tLocationZ - tBoxMaxZ) / (tBoxMinZ - tBoxMaxZ));
                v449 = uX + 76;
                v469 = uY + 106;
                a5 = int((float)tMinimapWidth * (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0] - tBoxMinX) / (tBoxMaxX - tBoxMinX)) - 72;
                if (a5 >= 0)
                {
                    if (a5 > tMinimapWidth - 145)
                    {
                        v449 = a5 + v449 - (tMinimapWidth - 145);
                        a5 = tMinimapWidth - 145;
                    }
                }
                else
                {
                    v449 += a5;
                    a5 = 0;
                }
                a6 = v432 - 64;
                if (v432 - 64 >= 0)
                {
                    if (a6 > tMinimapHeight - 128)
                    {
                        v469 = a6 + v469 - (tMinimapHeight - 128);
                        a6 = tMinimapHeight - 128;
                    }
                }
                else
                {
                    v469 += a6;
                    a6 = 0;
                }
            }
            tFront = 360.0f - mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFront;
            if (tFront == 360.0f)
                tFront = 0.0f;
            tImgNumber = int((float)tFront / 30.0f) + 249;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgNumber], v449 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[tImgNumber]) / 2, v469 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[tImgNumber]) / 2);
            tFront = 360.0f - mUTIL->GetYAngle(mGXD->mCameraEye.x, mGXD->mCameraEye.z, mGXD->mCameraLook.x, mGXD->mCameraLook.z);
            if (tFront == 360.0f)
                tFront = 0.0f;
            tImgNumber = int((float)tFront / 30.0f) + 261;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgNumber], v449 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[tImgNumber]) / 2, v469 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[tImgNumber]) / 2);
            if (strcmp(mMYINFO->mUseAvatar.aPartyName[0], aEmptyChar))
            {
                for (i = 1; i < mPLAY->MAX_AVATAR_OBJECT; ++i)
                {
                    if (mPLAY->mAVATAR_OBJECT[i].mCheckValidState && mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState && !strcmp(mPLAY->mAVATAR_OBJECT[i].mDATA.aPartyName, mMYINFO->mUseAvatar.aPartyName[0]))
                    {
                        if (mMiniMapType)
                        {
                            if (mMiniMapType == 1)
                            {
                                tLocationX = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[0];
                                tLocationZ = -mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[2];
                                v451 = uX + int((float)tMinimapWidth * (tLocationX - tBoxMinX) / (tBoxMaxX - tBoxMinX)) + 4 - v460;
                                v469 = uY + int((float)tMinimapHeight * (tLocationZ - tBoxMaxZ) / (tBoxMinZ - tBoxMaxZ)) + 42 - v441;
                                if (v451 >= uX + 4 && v451 <= uX + 150 && v469 >= uY + 42 && v469 <= uY + 168)
                                {
                                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2368], v451 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2368]) / 2, v469 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2368]) / 2);
                                }
                            }
                        }
                        else
                        {
                            tLocationX = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[0];
                            tLocationZ = -mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[2];
                            v450 = uX + int((float)tMinimapWidth * (tLocationX - tBoxMinX) / (tBoxMaxX - tBoxMinX)) + 4 - v460;
                            v469 = uY + int((float)tMinimapHeight * (tLocationZ - tBoxMaxZ) / (tBoxMinZ - tBoxMaxZ)) + 42 - v441;
                            if (v450 >= uX + 4 && v450 <= uX + 150 && v469 >= uY + 42 && v469 <= uY + 168)
                            {
                                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2367], v450 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2367]) / 2, v469 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2367]) / 2);
                            }
                        }
                    }
                }
            }
            if (strcmp(mMYINFO->mUseAvatar.aGuildName, aEmptyChar))
            {
                for (i = 1; i < mPLAY->MAX_AVATAR_OBJECT; ++i)
                {
                    if (mPLAY->mAVATAR_OBJECT[i].mCheckValidState && mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState && !strcmp(mPLAY->mAVATAR_OBJECT[i].mDATA.aGuildName, mMYINFO->mUseAvatar.aGuildName))
                    {
                        if (mMiniMapType)
                        {
                            if (mMiniMapType == 1)
                            {
                                tLocationX = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[0];
                                tLocationZ = -mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[2];
                                v453 = uX + int((float)tMinimapWidth * (tLocationX - tBoxMinX) / (tBoxMaxX - tBoxMinX)) + 4 - v460;
                                v469 = uY + int((float)tMinimapHeight * (tLocationZ - tBoxMaxZ) / (tBoxMinZ - tBoxMaxZ)) + 42 - v441;
                                if (v453 >= uX + 4 && v453 <= uX + 150 && v469 >= uY + 42 && v469 <= uY + 168)
                                {
                                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2365], v453 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2365]) / 2, v469 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2365]) / 2);
                                }
                            }
                        }
                        else
                        {
                            tLocationX = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[0];
                            tLocationZ = -mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[2];
                            v452 = uX + int((float)tMinimapWidth * (tLocationX - tBoxMinX) / (tBoxMaxX - tBoxMinX)) + 4 - v460;
                            v469 = uY + int((float)tMinimapHeight * (tLocationZ - tBoxMaxZ) / (tBoxMinZ - tBoxMaxZ)) + 42 - v441;
                            if (v452 >= uX + 4 && v452 <= uX + 150 && v469 >= uY + 42 && v469 <= uY + 168)
                            {
                                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2364], v452 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2364]) / 2, v469 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2364]) / 2);
                            }
                        }
                    }
                }
            }
            mZONEMOVEINFO->DrawZonePortalForMinimap(mMiniMapType);

            if (bIsClick[11])
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[244], uX + 4, uY + 153);
            else
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[512], uX + 4, uY + 153);
            if (bIsClick[12])
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[243], uX + 132, uY + 153);
            else
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[513], uX + 132, uY + 153);
        }
    }
#pragma endregion MINIMAP

#pragma region CHAT
    uX = 0;
    uY = mMYINFO->mScreenYSize - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[50]);
    if (mSystemChatCheck == 1)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2404], uX, uY - 249, mX, mY))
            mPOINTER->Set(0);
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[89], uX, uY - 173, mX, mY))
            mPOINTER->Set(0);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2404], uX, uY - 93, mX, mY))
    {
        mPOINTER->Set(0);
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1369], uX, uY - 16, mX, mY))
        mPOINTER->Set(0);
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[50], uX, uY, mX, mY))
        mPOINTER->Set(0);
    if (mSystemChatCheck == 1)
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2404], uX, uY - 249);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[89], uX, uY - 173);
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2404], uX, uY - 93);
    }
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[1369], uX, uY - 16);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[50], uX, uY);
    switch (mChatType)
    {
    case 1:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1370], uX + 3, uY - 13);
        break;
    case 2:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1371], uX + 80, uY - 13);
        break;
    case 3:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1372], uX + 157, uY - 13);
        break;
    case 4:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1373], uX + 234, uY - 13);
        break;
    case 5:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1374], uX + 311, uY - 13);
        break;
    }
    if (mNormalChatCheck == 1)
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1657], uX + 65, uY - 13);
    if (mPartyChatCheck == 1)
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1657], uX + 142, uY - 13);
    if (mGuildChatCheck == 1)
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1657], uX + 219, uY - 13);
    if (mClanChatCheck == 1)
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1657], uX + 296, uY - 13);
    if (mShoutChatCheck == 1)
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1657], uX + 373, uY - 13);
    if (mEDITBOX->mDataIndex == 4)
    {
        GetWindowTextA(mEDITBOX->mDATA[3], tString, 1000);
        mUTIL->DrawFont2D(tString, uX + 85, uY + 23, 1);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], uX + mUTIL->ReturnStringLength(tString) + 86, uY + 23);
    }
    else
    {
        int tChatTypePosY = uY + 23;
        int tChatTypePosX = (uX + 123) - mUTIL->ReturnStringLength(mChatTypeString) / 2;
        switch (mChatType)
        {
        case 0:
            mUTIL->DrawFont2D(mChatTypeString, tChatTypePosX, tChatTypePosY, mFONTCOLOR->mSystemColor[2]);
            break;
        case 1:
            mUTIL->DrawFont2D(mChatTypeString, tChatTypePosX, tChatTypePosY, mFONTCOLOR->mSystemColor[1]);
            break;
        case 2:
            mUTIL->DrawFont2D(mChatTypeString, tChatTypePosX, tChatTypePosY, mFONTCOLOR->mSystemColor[4]);
            break;
        case 3:
            mUTIL->DrawFont2D(mChatTypeString, tChatTypePosX, tChatTypePosY, mFONTCOLOR->mSystemColor[5]);
            break;
        case 4:
            mUTIL->DrawFont2D(mChatTypeString, tChatTypePosX, tChatTypePosY, mFONTCOLOR->mSystemColor[6]);
            break;
        case 5:
            mUTIL->DrawFont2D(mChatTypeString, tChatTypePosX, tChatTypePosY, mFONTCOLOR->mSystemColor[3]);
            break;
        }
    }
    GetWindowTextA(mEDITBOX->mDATA[4], tString, 1000);
    mUTIL->DrawFont2D(tString, uX + 8, uY + 4, 1);
    if (mEDITBOX->mDataIndex == 5)
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], uX + mUTIL->ReturnStringLength(tString) + 9, uY + 4);
    }
    if (mSystemChatCheck == 1)
    {
        if (bIsClick[20])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[312], uX + 375, uY + 2);
        else
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[311], uX + 375, uY + 2);
    }
    else if (bIsClick[20])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[314], uX + 375, uY + 2);
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[313], uX + 375, uY + 2);
    }

#ifdef USE_EMOTION
    int tEmotion = -1;
    if (mSystemChatCheck == 1)
    {
        for (i = mChatViewFirst; i < mChatViewFirst + 10 && i <= mChatViewLast - 1; ++i)
        {
            tEmotion = my.mEmotionCode[i] - 1;
            if (tEmotion >= 0 && tEmotion <= 4)
            {
                sX = uX + 26 + mUTIL->ReturnStringLength(mChatStr[i]);
                sY = (uY + 14 * (i - mChatViewFirst) - 167);
                GIMAGE2D::DisplayPNG(&my.mGIF[my.GetEmotionFrame(my.mEmotionFrameNum[tEmotion], my.mEmotionFrameDuration[tEmotion]) + my.mEmotionPos[tEmotion]], sX + 4, sY);
            }
        }
    }
    else
    {
        for (i = mChatViewFirst; i < mChatViewFirst + 5 && i <= mChatViewLast - 1; ++i)
        {
            tEmotion = my.mEmotionCode[i] - 1;
            if (tEmotion >= 0 && tEmotion <= 4)
            {
                sX = uX + 26 + mUTIL->ReturnStringLength(mChatStr[i]);
                sY = (uY + 14 * (i - mChatViewFirst) - 89);
                GIMAGE2D::DisplayPNG(&my.mGIF[my.GetEmotionFrame(my.mEmotionFrameNum[tEmotion], my.mEmotionFrameDuration[tEmotion]) + my.mEmotionPos[tEmotion]], sX + 4, sY);
            }
        }
    }
#endif
    if (mSystemChatCheck == 1)
    {
        for (i = mSystemChatViewFirst; i < mSystemChatViewFirst + 5 && i <= mSystemChatViewLast - 1; ++i)
            mUTIL->DrawFont2D(mSystemChatStr[i], uX + 26, uY + 15 * (i - mSystemChatViewFirst) - 244, mSystemChatColor[i]);
        if (bIsClick[21])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2405], uX + 3, uY - 247);
        if (bIsClick[22])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2406], uX + 3, uY - 228);
        if (bIsClick[23])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2407], uX + 3, uY - 209);
        if (bIsClick[24])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2408], uX + 3, uY - 190);
        }
        else if (mSystemChatDownLast)
        {
            if (mApp->hPresentElapsedSeconds - mSystemChatDownLastFrame > 1.0f)
                mSystemChatDownLast = 0;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2416], uX + 3, uY - 190);
        }
        for (i = mChatViewFirst; i < mChatViewFirst + 10 && i <= mChatViewLast - 1; ++i)
            mUTIL->DrawFont2D(mChatStr[i], uX + 26, uY + 15 * (i - mChatViewFirst) - 167, mChatColor[i]);
        if (bIsClick[25])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2543], uX + 3, uY - 170);
        if (bIsClick[26])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2544], uX + 3, uY - 132);
        if (bIsClick[27])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2545], uX + 3, uY - 91);
        if (bIsClick[28])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2546], uX + 3, uY - 53);
        }
        else if (mIsLastChatAction)
        {
            if (mApp->hPresentElapsedSeconds - mIsLastFrameAction > 1.0f)
                mIsLastChatAction = 0;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2547], uX + 3, uY - 53);
        }
    }
    else
    {
        for (i = mChatViewFirst; i < mChatViewFirst + 5 && i <= mChatViewLast - 1; ++i)
            mUTIL->DrawFont2D(mChatStr[i], uX + 26, uY + 15 * (i - mChatViewFirst) - 89, mChatColor[i]);
        if (bIsClick[25])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2405], uX + 3, uY - 91);
        if (bIsClick[26])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2406], uX + 3, uY - 72);
        if (bIsClick[27])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2407], uX + 3, uY - 53);
        if (bIsClick[28])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2408], uX + 3, uY - 34);
        }
        else if (mIsLastChatAction)
        {
            if (mApp->hPresentElapsedSeconds - mIsLastFrameAction > 1.0f)
                mIsLastChatAction = 0;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2416], uX + 3, uY - 34);
        }
    }
    if (bIsClick[30])
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[52], uX + 182, uY + 19);
    if (bIsClick[31])
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[53], uX + 205, uY + 19);
    if (bIsClick[32])
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[54], uX + 228, uY + 19);
    if (bIsClick[33])
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[55], uX + 251, uY + 19);
    if (bIsClick[34])
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[56], uX + 274, uY + 19);
    if (bIsClick[35])
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[57], uX + 297, uY + 19);
    if (bIsClick[36])
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[58], uX + 320, uY + 19);
    if (bIsClick[37])
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[59], uX + 343, uY + 19);
    if (bIsClick[38])
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[60], uX + 366, uY + 19);
#pragma endregion CHAT

#pragma region LOGINEVENT
#ifdef TOURNAMENT_REGISTER
    if (mMYINFO->mUseAvatar.aLevel1 == 145 && mMYINFO->mUseAvatar.aExp1 == MAX_NUMBER_SIZE && mMYINFO_TournamentFlag == 0)
    {
        if (GIMAGE2D::MyCheckIn(&my.mTournament[0], 10, 100, mX, mY))
            mPOINTER->Set(0);
        if (my.mTournamentBtn)
        {
            GIMAGE2D::DisplayPNG(&my.mTournament[2], 10, 100);
        }
        else if (GIMAGE2D::MyCheckIn(&my.mTournament[0], 10, 100, mX, mY))
        {
            GIMAGE2D::DisplayPNG(&my.mTournament[1], 10, 100);
        }
        else
        {
            GIMAGE2D::DisplayPNG(&my.mTournament[0], 10, 100);
        }
    }
#else
    if (mMYINFO->mLoginEvent != -1)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4107], uX + 32, uY - 382, mX, mY))
            mPOINTER->Set(0);
        if (bIsClick[115])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[4109], uX + 32, uY - 382);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4107], uX + 32, uY - 382, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[4108], uX + 32, uY - 382);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[4107], uX + 32, uY - 382);
        }
    }
#endif
#pragma endregion LOGINEVENT

#pragma region DUNGEONEVENT
    if (mMYINFO->mUseAvatar.aDungeonEvent > 0)
    {
        uX = mMYINFO->mScreenXSize - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4158]) - 1;
        uY = GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[241]) + 3;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4158], uX, uY + 23, mX, mY))
            mPOINTER->Set(0);
        if (tEnterZone == 1 || tEnterZone == 6 || tEnterZone == 11 || tEnterZone == 140)
        {
            if (bIsClick[117])
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[4160], uX, uY + 23);
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4158], uX, uY + 23, mX, mY))
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[4159], uX, uY + 23);
            }
            else
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[4158], uX, uY + 23);
            }
        }
    }
#pragma endregion DUNGEONEVENT

    if (mMYINFO->mScreenXSize > 1024)
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2422]);
        uY = mMYINFO->mScreenYSize - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2422]);
    }
    else
    {
        uX = 391;
        uY = 728;
    }

#pragma region HOTKEY
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2422], uX, uY, mX, mY))
        mPOINTER->Set(0);
    if (mGAMEOPTION[0].mQSlotStyle == 1)
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[36], uX, uY);
    else
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2422], uX, uY);
    sprintf(tString, "%d", mMYINFO->mHotKeyPage + 1);
    mUTIL->DrawFont2D(tString, uX + 9, uY + 15, 1);
    for (i = 0; i < 14; ++i)
    {
        switch (mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][i][2])
        {
        case 1:
            v442 = mSKILL->Search(mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][i][0]);
            if (v442)
            {
                if (i == mMYINFO->mHotKeyIndex)
                    tImgNumber = mSKILLUI->CheckPossibleActionSkill(mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][i][0], mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][i][1]) ? v442->sDataNumber2D + 2 : v442->sDataNumber2D + 3;
                else
                    tImgNumber = v442->sDataNumber2D + 1;
                GIMAGE2D::Display(&mGDATA->mUI_ICON[tImgNumber], uX + 30 * i + 24, uY + 7);
                if (v442->sLearnSkillPoint != v442->sMaxUpgradePoint)
                {
                    v471 = int((float)mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][i][1] * 11.0f / (float)v442->sMaxUpgradePoint);
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[v471 + 616], uX + 30 * i + 24, uY + 7);
                }
            }
            break;
        case 2:
            tImgNumber = mSKILLUI->ReturnEmoticonImageIndex(mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][i][0]);
            if (tImgNumber != -1)
            {
                tImgNumber += 2;
                GIMAGE2D::Display(&mGDATA->mUI_ICON[tImgNumber], uX + 30 * i + 24, uY + 7);
            }
            break;
        case 3:
            v436 = mITEM->Search(mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][i][0]);
            if (v436)
            {
                Img2::Display(v436->iDataNumber2D - 1, uX + 30 * i + 24, uY + 7);
                if (mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][i][1] > 0)
                {
                    sprintf(tString, "%d", mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][i][1]);
                    mUTIL->DrawFont2D(tString, uX + 30 * i + 38, uY + 21, 1);
                }
            }
            break;
        }
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2548], uX, uY - 17, mX, mY))
        mPOINTER->Set(0);
#pragma endregion HOTKEY

#pragma region UPPER_HOTKEY
    if (bIsClick[29])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2552], uX, uY - 17);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2548], uX, uY - 17, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2549], uX, uY - 17);
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2548], uX, uY - 17);
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2705], uX + 434, uY - 17, mX, mY))
        mPOINTER->Set(0);
    if (bIsClick[99])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2707], uX + 434, uY - 17);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2705], uX + 434, uY - 17, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2706], uX + 434, uY - 17);
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2705], uX + 434, uY - 17);
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2793], uX + 409, uY - 17, mX, mY))
        mPOINTER->Set(0);
    if (bIsClick[98])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2733], uX + 409, uY - 17);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2793], uX + 409, uY - 17, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2732], uX + 409, uY - 17);
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2793], uX + 409, uY - 17);
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3218], uX + 309, uY - 17, mX, mY))
        mPOINTER->Set(0);
    if (bIsClick[100])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3220], uX + 309, uY - 17);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3218], uX + 309, uY - 17, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3219], uX + 309, uY - 17);
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3218], uX + 309, uY - 17);
    }
    if (mMYINFO->mUseAvatar.aBonusItemValue == 1)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2983], uX + 384, uY - 17, mX, mY))
            mPOINTER->Set(0);
        if (bIsClick[96])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2985], uX + 384, uY - 17);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2983], uX + 384, uY - 17, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2984], uX + 384, uY - 17);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2983], uX + 384, uY - 17);
        }
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3287], uX + 284, uY - 17, mX, mY))
        mPOINTER->Set(0);
    if (bIsClick[101])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3289], uX + 284, uY - 17);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3287], uX + 284, uY - 17, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3288], uX + 284, uY - 17);
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3287], uX + 284, uY - 17);
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3432], uX + 234, uY - 17, mX, mY))
        mPOINTER->Set(0);
    if (my.mSpecialShopBtn)
    {
        if (bIsClick[102])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3417], uX + 433, uY - 35);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3415], uX + 433, uY - 35, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3416], uX + 433, uY - 35);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3415], uX + 433, uY - 35);
        }
    }
    if (bIsClick[103])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3434], uX + 234, uY - 17);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3432], uX + 234, uY - 17, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3433], uX + 234, uY - 17);
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3432], uX + 234, uY - 17);
    }
    /*Stellar Core UI*/
    if (bIsClick[54])
    {
        GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::BTN_STELLAR_CLICK], uX + 259, uY - 17);
    }
    else if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::BTN_STELLAR_IDLE], uX + 259, uY - 17, mX, mY))
    {
        GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::BTN_STELLAR_HOVER], uX + 259, uY - 17);
    }
    else
    {
        GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::BTN_STELLAR_IDLE], uX + 259, uY - 17);
    }
    /*Daily Reward UI*/
    if (bIsClick[56])
    {
        GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::BTN_DREWARD_CLICK], uX + 208, uY - 17);
    }
    else if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::BTN_DREWARD_IDLE], uX + 208, uY - 17, mX, mY))
    {
        GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::BTN_DREWARD_HOVER], uX + 208, uY - 17);
    }
    else
    {
        GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::BTN_DREWARD_IDLE], uX + 208, uY - 17);
    }
    if (tEnterZone == 170 || tEnterZone == 50 || tEnterZone == 52)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3480], uX + 184, uY - 16, mX, mY))
            mPOINTER->Set(0);
        if (bIsClick[105])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3482], uX + 184, uY - 16);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3480], uX + 184, uY - 16, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3481], uX + 184, uY - 16);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3480], uX + 184, uY - 16);
        }
    }
#ifndef DISABLE_PROXYSHOP
    //Agent Shop
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3495], uX + 159, uY - 17, mX, mY))
        mPOINTER->Set(0);
    if (bIsClick[107])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3497], uX + 159, uY - 17);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3495], uX + 159, uY - 17, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3496], uX + 159, uY - 17);
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3495], uX + 159, uY - 17);
    }
#endif // !DISABLE_PROXYSHOP
    
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3498], uX + 458, uY + 2, mX, mY))
        mPOINTER->Set(0);
    if (bIsClick[106])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3500], uX + 458, uY + 2);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3498], uX + 458, uY + 2, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3499], uX + 458, uY + 2);
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3498], uX + 458, uY + 2);
    }
    //RANKING
    if (!mPLAY->mWorldInfo.mTribeSymbolBattle)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3524], uX + 134, uY - 17, mX, mY))
            mPOINTER->Set(0);
        if (bIsClick[108])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3526], uX + 134, uY - 17);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3524], uX + 134, uY - 17, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3525], uX + 134, uY - 17);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3524], uX + 134, uY - 17);
        }
    }
    /*World Chat UI*/
    if (bIsClick[51])
    {
        GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::BTN_WCHAT_CLICK], uX + 109, uY - 32);
    }
    else if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::BTN_WCHAT_IDLE], uX + 109, uY - 32, mX, mY))
    {
        GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::BTN_WCHAT_HOVER], uX + 109, uY - 32);
    }
    else
    {
        GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::BTN_WCHAT_IDLE], uX + 109, uY - 32);
    }
    /*TRAVEL STORAGE UI*/
    //if (bIsClick[52])
    //{
    //    GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::BTN_TSTORE_CLICK], uX + 134, uY - 32);
    //}
    //else if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::BTN_TSTORE_IDLE], uX + 134, uY - 32, mX, mY))
    //{
    //    GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::BTN_TSTORE_HOVER], uX + 134, uY - 32);
    //}
    //else
    //{
    //    GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::BTN_TSTORE_IDLE], uX + 134, uY - 32);
    //}
    /*Calender UI*/
    if (bIsClick[53])
    {
        GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::BTN_CALENDER_CLICK], uX + 183, uY - 32);
    }
    else if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::BTN_CALENDER_IDLE], uX + 183, uY - 32, mX, mY))
    {
        GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::BTN_CALENDER_HOVER], uX + 183, uY - 32);
    }
    else
    {
        GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::BTN_CALENDER_IDLE], uX + 183, uY - 32);
    }
    /*Chat Guild*/
    if (bIsClick[109])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3590], uX + 109, uY - 17);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3588], uX + 109, uY - 17, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3589], uX + 109, uY - 17);
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3588], uX + 109, uY - 17);
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3653], uX + 84, uY - 17, mX, mY))
        mPOINTER->Set(0);
    #ifdef USE_CAPSULE
    if (bIsClick[110])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3655], uX + 84, uY - 17);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3653], uX + 84, uY - 17, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3654], uX + 84, uY - 17);
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3653], uX + 84, uY - 17);
    }
    #endif//Current
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3730], uX + 59, uY - 17, mX, mY))
        mPOINTER->Set(0);
    if (bIsClick[111])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3732], uX + 59, uY - 17);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3730], uX + 59, uY - 17, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3731], uX + 59, uY - 17);
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3730], uX + 59, uY - 17);
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2988], uX + 359, uY - 17, mX, mY))
        mPOINTER->Set(0);
    if (bIsClick[95])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2990], uX + 359, uY - 17);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2988], uX + 359, uY - 17, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2989], uX + 359, uY - 17);
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2988], uX + 359, uY - 17);
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2992], uX + 334, uY - 17, mX, mY))
        mPOINTER->Set(0);
    if (bIsClick[94])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2994], uX + 334, uY - 17);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2992], uX + 334, uY - 17, mX, mY) || mMYINFO->mUseAvatar.aUseOrnament)
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2993], uX + 334, uY - 17);
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2992], uX + 334, uY - 17);
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2796], uX + 25, uY - 17, mX, mY))
        mPOINTER->Set(0);
    if (bIsClick[97])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2798], uX + 25, uY - 17);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2796], uX + 25, uY - 17, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2797], uX + 25, uY - 17);
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2796], uX + 25, uY - 17);
    }
    if (bIsClick[39])
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[61], uX + 442, uY + 5);
    if (bIsClick[40])
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[62], uX + 442, uY + 22);
    //if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3942], uX + mDRUNKUI->GetX(3942), uY + mDRUNKUI->GetY(3942), mX, mY))
    //    mPOINTER->Set(0);
    //if (bIsClick[113])
    //{
    //    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3944], uX + mDRUNKUI->GetX(3944), uY + mDRUNKUI->GetY(3944));
    //}
    //else
    //{
    //    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3942], uX + mDRUNKUI->GetX(3942), uY + mDRUNKUI->GetY(3942), mX, mY))
    //    {
    //        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3943], uX + mDRUNKUI->GetX(3943), uY + mDRUNKUI->GetY(3943));
    //    }
    //    else
    //    {
    //        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3942], uX + mDRUNKUI->GetX(3942), uY + mDRUNKUI->GetY(3942));
    //    }
    //}
    //if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3924], uX + mMIXSKILLUI->GetX(3924), uY + mMIXSKILLUI->GetY(3924), mX, mY))
    //    mPOINTER->Set(0);
    //if (bIsClick[114])
    //{
    //    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3926], uX + mMIXSKILLUI->GetX(3926), uY + mMIXSKILLUI->GetY(3926));
    //}
    //else
    //{
    //    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3924], uX + mMIXSKILLUI->GetX(3924), uY + mMIXSKILLUI->GetY(3924), mX, mY))
    //    {
    //        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3925], uX + mMIXSKILLUI->GetX(3925), uY + mMIXSKILLUI->GetY(3925));
    //    }
    //    else
    //    {
    //        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3924], uX + mMIXSKILLUI->GetX(3924), uY + mMIXSKILLUI->GetY(3924));
    //    }
    //}
    #ifdef USE_BLOOD//PK POINT
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4135], uX + 84, uY - 17, mX, mY))
        mPOINTER->Set(0);
    if (bIsClick[116])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[4137], uX + 84, uY - 17);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4135], uX + 84, uY - 17, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[4136], uX + 84, uY - 17);
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[4135], uX + 84, uY - 17);
    }
    #endif
    uX = mMYINFO->mScreenXSize - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2423]);
    uY = mMYINFO->mScreenYSize - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2423]);
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2423], uX, uY, mX, mY))
        mPOINTER->Set(0);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2423], uX, uY);
    if (bIsClick[41])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2000], uX + 3, uY + 6);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2000], uX + 3, uY + 6, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1999], uX + 3, uY + 6);
    }
    if (mMYINFO->mCheckHelpConditionEffect)
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[int(mApp->hPresentElapsedSeconds * 12.0f) % 6 + 1992], uX - 9, uY - 10);
    if (bIsClick[42])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2003], uX + 31, uY + 6);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2003], uX + 31, uY + 6, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2002], uX + 31, uY + 6);
    }
    if (bIsClick[43])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2073], uX + 59, uY + 6);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2073], uX + 59, uY + 6, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2072], uX + 59, uY + 6);
    }
    if (bIsClick[44])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2076], uX + 87, uY + 6);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2076], uX + 87, uY + 6, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2075], uX + 87, uY + 6);
    }
    if (bIsClick[45])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2079], uX + 115, uY + 6);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2079], uX + 115, uY + 6, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2078], uX + 115, uY + 6);
    }
#pragma endregion UPPER_HOTKEY
    if (mPLAY->mWorldInfo.mTribeVoteState[mMYINFO->mUseAvatar.aTribe])
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[int(mApp->hPresentElapsedSeconds * 16.0f) % 8 + 2091], uX + 115, uY + 6);
    mMYINFO->DrawForQuestCall();
    //if ( mMYINFO->mClientTickNew > 0 && mMYINFO->mUserSort > 0 )
    //{
    //    sprintf(tString, "NowTime : %d / %d %d:%d %s", mMYINFO->mServerMon, mMYINFO->mServerDay, mMYINFO->mServerHour, mMYINFO->mServerMin, mMYINFO->mServerWDay);
    //    mUTIL->DrawFont2D(tString, 10, 150, 3);
    //}
}

BOOL BASICUI::DrawForRollover(int mX, int mY)
{
    BOOL result;
    int v40, v42, v44, v45, v78;
    int v84;
    int v85;
    int v86;
    ITEM_INFO* v87;
    ITEM_INFO* v88;
    int v89;
    SKILL_INFO* v90;
    char tString[1000] = {0,};
    int v92;
    int j;
    int v94;
    int v97;
    int v98;
    int i;
    int v100;
    int v102;

    if (mMAIN->mMainMode != 6 || mMAIN->mSubMode != 4)
        return 0;
    if (!my.mBasicActive)
        return 0;

    int tEnterZone = mMYINFO->mPresentZoneNumber;

#if defined(USE_ITEM_LINK_V2)
    int sY = mMYINFO->mScreenYSize - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[50]);
    int x = 26;
    int y = 0;
    int yy = 0;
    int num = 0;
    if (mSystemChatCheck == 1)
    {
        yy = 167;
        num = 10;
    }
    else
    {
        yy = 89;
        num = 5;
    }
    memset(my.invOwner, 0, sizeof(my.invOwner));
    for (i = mChatViewFirst; i < mChatViewFirst + num && i <= mChatViewLast - 1 && mChatStr[mChatViewFirst][0] != '\0'; i++)
    {
        y = sY + 15 * (i - mChatViewFirst) - yy;
        if (mX >= x && mX <= (x + mUTIL->ReturnStringLength(mChatStr[i])) && mY >= y && mY <= y + 15)
        {
            int* iIndex = &my.cItemLink[i].iIndex;
            int* iActivity = &my.cItemLink[i].iActivity;
            int* iValue = &my.cItemLink[i].iValue;
            int* iSocket = my.cItemLink[i].iSocket;

            std::string str(mChatStr[i]);
            std::size_t found = str.find_first_of("[@");
            if (found != std::string::npos)
            {
                sprintf(my.invOwner, "Owner's : %s", my.cItemLinkOwner[i]);
                //mINVENUI->IsFindItem( mX+300, mY-100, *iIndex, *iActivity, *iValue, 1, iSocket[0], iSocket[1], iSocket[2], 0, 0, 0, 0, 0, 0);
                mINVENUI->IsFindItem(700, 400, *iIndex, *iActivity, *iValue, 1, iSocket[0], iSocket[1], iSocket[2], 0, 0, 0, 0, 0, 0);
                break;
            }
        }
    }
#endif

    j = 0;
    v94 = 0;
    v100 = 0;
    v102 = 220;
    v92 = 0;
    v89 = 0;

    for (i = 0; i < 3; i++)
    {
        v85 = mCHUGSOUNG_WAR_UI->mState1Tower[3 * mMYINFO->mUseAvatar.aTribe + i] % 100;
        v86 = mCHUGSOUNG_WAR_UI->mState1Tower[3 * mMYINFO->mUseAvatar.aTribe + i] / 100;
        if (v85 == 1 && (v86 == 2 || v86 == 4 || v86 == 6 || v86 == 8 || v86 == 3 || v86 == 5 || v86 == 7))
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3734], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
            {
                switch (v86)
                {
                case 2:
                case 3:
                    v92 = 5;
                    break;
                case 4:
                case 5:
                    v92 = 10;
                    break;
                case 6:
                case 7:
                    v92 = 15;
                    break;
                default:
                    v92 = 20;
                    break;
                }
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3735], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
                sprintf(tString, "%d", v92);
                mUTIL->DrawFont2D(tString, (v102 + 28 * (v94 % 7) + 121) - mUTIL->ReturnStringLength(tString), (28 * (v94 / 7) + 51), 3);
                return 1;
            }
            ++v94;
        }
        if (v85 == 2 && (v86 == 2 || v86 == 4 || v86 == 6 || v86 == 8 || v86 == 3 || v86 == 5 || v86 == 7))
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3736], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
            {
                switch (v86)
                {
                case 2:
                case 3:
                    v92 = 1;
                    break;
                case 4:
                case 5:
                    v92 = 2;
                    break;
                case 6:
                case 7:
                    v92 = 2;
                    v89 = 1;
                    break;
                default:
                    v92 = 2;
                    v89 = 2;
                    break;
                }
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3737], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
                sprintf(tString, "+%d", v92);
                mUTIL->DrawFont2D(tString, (v102 + 28 * (v94 % 7) + 121) - mUTIL->ReturnStringLength(tString), (28 * (v94 / 7) + 51), 3);
                if (v86 == 6 || v86 == 8)
                {
                    sprintf(tString, "+%d", v89);
                    mUTIL->DrawFont2D(tString, (v102 + 28 * (v94 % 7) + 121) - mUTIL->ReturnStringLength(tString), (28 * (v94 / 7) + 68), 3);
                }
                return 1;
            }
            ++v94;
        }
        if (v85 == 3 && (v86 == 2 || v86 == 4 || v86 == 6 || v86 == 8 || v86 == 3 || v86 == 5 || v86 == 7))
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3738], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
            {
                switch (v86)
                {
                case 2:
                case 3:
                    v92 = 25;
                    break;
                case 4:
                case 5:
                    v92 = 50;
                    break;
                case 6:
                case 7:
                    v92 = 75;
                    break;
                default:
                    v92 = 100;
                    break;
                }
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3739], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
                sprintf(tString, "%d", v92);
                mUTIL->DrawFont2D(tString, (v102 + 28 * (v94 % 7) + 121) - mUTIL->ReturnStringLength(tString), (28 * (v94 / 7) + 51), 3);
                return 1;
            }
            ++v94;
        }
    }

    switch (mPLAY->mWorldInfo.mTribeMasterCallAbility[mMYINFO->mUseAvatar.aTribe])
    {
    case 1:
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2819], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2805], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
            return 1;
        }
        ++v94;
        break;
    case 2:
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2820], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2806], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
            return 1;
        }
        ++v94;
        break;
    case 3:
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2821], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2807], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
            return 1;
        }
        ++v94;
        break;
    case 4:
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2822], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2808], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
            return 1;
        }
        ++v94;
        break;
    }

    if (mMYINFO->mUseAvatar.aTribe == mPLAY->mWorldInfo.mZone038WinTribe || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(mPLAY->mWorldInfo.mZone038WinTribe))
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[869], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1856], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
            return 1;
        }
        ++v94;
    }

    if (tEnterZone != 124)
    {
        if (mPLAY->ReturnTribeRole(mMYINFO->mUseAvatar.aName, mMYINFO->mUseAvatar.aTribe) == 1)
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3989], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3990], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
                return 1;
            }
            ++v94;
        }
        else if (mPLAY->ReturnTribeRole(mMYINFO->mUseAvatar.aName, mMYINFO->mUseAvatar.aTribe) == 2)
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3991], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3992], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
                return 1;
            }
            ++v94;
        }
    }

    if (mMYINFO->mUseAvatar.aTevushi % 10000 > 0)
    {
        if (mMYINFO->mUseAvatar.aTevushi / 10000)
        {
            if (mMYINFO->mUseAvatar.aTevushi / 10000 == 1)
            {
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4165], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[4169], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
                    return 1;
                }
            }
            else if (mMYINFO->mUseAvatar.aTevushi / 10000 == 2)
            {
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4166], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[4170], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
                    return 1;
                }
            }
            else if (mMYINFO->mUseAvatar.aTevushi / 10000 == 3 && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4167], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[4171], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
                return 1;
            }
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4164], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[4168], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
            return 1;
        }
        ++v94;
    }

    if (mMYINFO->mUseAvatar.aEventValue2 > 0)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4119], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[4120], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
            return 1;
        }
        ++v94;
    }

    if (tEnterZone != 297 && tEnterZone != 298 && tEnterZone != 299)
    {
        if (mPLAY->ReturnSymbolDamageUp(mMYINFO->mUseAvatar.aTribe) > 0)
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[870], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1857], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
                sprintf(tString, "%d", mPLAY->ReturnSymbolNum(mMYINFO->mUseAvatar.aTribe));
                mUTIL->DrawFont2D(tString, (v102 + 28 * (v94 % 7) + 121) - mUTIL->ReturnStringLength(tString), (28 * (v94 / 7) + 51), 3);

                sprintf(tString, "%d", mPLAY->ReturnSymbolDamageUp(mMYINFO->mUseAvatar.aTribe));
                mUTIL->DrawFont2D(tString, (v102 + 28 * (v94 % 7) + 133) - mUTIL->ReturnStringLength(tString), (28 * (v94 / 7) + 68), 3);
                return 1;
            }
            ++v94;
        }
        if (mPLAY->ReturnSymbolDamageDown(mMYINFO->mUseAvatar.aTribe) < 0)
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[871], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1855], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
                return 1;
            }
            ++v94;
        }
    }

    if (mPLAY->mWorldInfo.mTribeNokSanStone[mMYINFO->mUseAvatar.aTribe] > 0)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3749], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3954], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
            sprintf(tString, "%d", mPLAY->mWorldInfo.mTribeNokSanStone[mMYINFO->mUseAvatar.aTribe]);
            mUTIL->DrawFont2D(tString, (v102 + 28 * (v94 % 7) + 121) - mUTIL->ReturnStringLength(tString), (28 * (v94 / 7) + 51), 3);
            v100 = 100 * mPLAY->mWorldInfo.mTribeNokSanStone[mMYINFO->mUseAvatar.aTribe];
            if (mPLAY->mWorldInfo.mNokSanStoneState[3] - 1 == mMYINFO->mUseAvatar.aTribe)
                v100 += 100;
            sprintf(tString, "+%d", v100);
            mUTIL->DrawFont2D(tString, (v102 + 28 * (v94 % 7) + 121) - mUTIL->ReturnStringLength(tString), (28 * (v94 / 7) + 68), 3);
            return 1;
        }
        ++v94;
    }

    if (mPLAY->mWorldInfo.mTribeGeneralExperienceUpRatioInfo[mMYINFO->mUseAvatar.aTribe] > 0.0f)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[873], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1848], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
            sprintf(tString, "%d", int(mPLAY->mWorldInfo.mTribeGeneralExperienceUpRatioInfo[mMYINFO->mUseAvatar.aTribe] * 100.0f));
            mUTIL->DrawFont2D(tString, (28 * (v94 % 7) + 355) - mUTIL->ReturnStringLength(tString), (28 * (v94 / 7) + 51), 3);
            return 1;
        }
        ++v94;
    }

    if (mPLAY->mWorldInfo.mTribeItemDropUpRatioInfo[mMYINFO->mUseAvatar.aTribe] > 0.0f)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[874], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1849], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
            sprintf(tString, "%d", int(mPLAY->mWorldInfo.mTribeItemDropUpRatioInfo[mMYINFO->mUseAvatar.aTribe] * 100.0f));
            mUTIL->DrawFont2D(tString, (v102 + 28 * (v94 % 7) + 121) - mUTIL->ReturnStringLength(tString), (28 * (v94 / 7) + 51), 3);
            return 1;
        }
        ++v94;
    }

    if (mPLAY->mWorldInfo.mTribeItemDropUpRatioForMyoungInfo[mMYINFO->mUseAvatar.aTribe] > 0.0f)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[875], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1850], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
            sprintf(tString, "%d", int(mPLAY->mWorldInfo.mTribeItemDropUpRatioForMyoungInfo[mMYINFO->mUseAvatar.aTribe] * 100.0f));
            mUTIL->DrawFont2D(tString, (v102 + 28 * (v94 % 7) + 121) - mUTIL->ReturnStringLength(tString), (28 * (v94 / 7) + 51), 3);
            return 1;
        }
        ++v94;
    }

    if (mPLAY->mWorldInfo.mTribeKillOtherTribeAddValueInfo[mMYINFO->mUseAvatar.aTribe] > 0)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[876], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1851], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
            sprintf(tString, "%d", mPLAY->mWorldInfo.mTribeKillOtherTribeAddValueInfo[mMYINFO->mUseAvatar.aTribe]);
            mUTIL->DrawFont2D(tString, (v102 + 28 * (v94 % 7) + 121) - mUTIL->ReturnStringLength(tString), (28 * (v94 / 7) + 51), 3);
            return 1;
        }
        ++v94;
    }
    if (mMYINFO->mUseAvatar.aPremium > 0)
    {
        if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::UI_PREMIUM_ICON], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
        {
            GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::UI_PREMIUM_TEXT], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
            return 1;
        }
        ++v94;
    }
    int check = 0;
    int imgnum = 0;
    int imgnum2 = 0;
    switch (mUTIL->ReturnSetItemValue2(mPLAY->mAVATAR_OBJECT[0].mDATA.aEquipForView))
    {
    case 103:
        imgnum = 41;
        imgnum2 = 44;
        check = 1;
        break;
    case 102:
        imgnum = 41;
        imgnum2 = 43;
        check = 1;
        break;
    case 101:
        imgnum = 41;
        imgnum2 = 42;
        check = 1;
        break;
    }
    if (check == 1)
    {
        if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[imgnum], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
        {
            GIMAGE2D::DisplayPNG(&my.mPNG_UI[imgnum2], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
            return 1;
        }
        ++v94;
    }
    if (mMYINFO->mTribeAddCP == mMYINFO->mUseAvatar.aTribe)
    {
        if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::UI_CP_ADD_ICON], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
        {
            GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::UI_CP_ADD_TEXT], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
            return 1;
        }
        ++v94;
    }
    if (mPLAY->mWorldInfo.mZone038_DTMValue[mMYINFO->mUseAvatar.aTribe] > 0 && mPLAY->mWorldInfo.mZone038_DTMValue[mMYINFO->mUseAvatar.aTribe] <= 3)
    {
        switch (mPLAY->mWorldInfo.mZone038_DTMValue[mMYINFO->mUseAvatar.aTribe])
        {
        case 1: //Crit
            if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::UI_DTM_CRIT_ICON], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
            {
                GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::UI_DTM_CRIT_TEXT], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
                return 1;
            }
            break;
        case 2: //Dmg
            if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::UI_DTM_DMG_ICON], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
            {
                GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::UI_DTM_DMG_TEXT], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
                return 1;
            }
            break;
        case 3: //HP
            if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::UI_DTM_HP_ICON], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
            {
                GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::UI_DTM_HP_TEXT], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
                return 1;
            }
            break;
        }
        ++v94;
    }
    if (mMYINFO->mUseAvatar.aHalo == 96)
    {
        if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::UI_HALOMAX_ICON], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
        {
            GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::UI_HALOMAX_TEXT], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
            return 1;
        }
        ++v94;
    }

    v97 = 0;
    for (j = 0; j < MAX_AVATAR_EFFECT_SORT_NUM; j++)
    {
        if (mMYINFO->mBuffInfo.aBuff[j][0] >= 1 && (j < 19 || j > 28))
        {
            v98 = mMYINFO->mBuffInfo.aBuff[j][1] - int(mApp->hPresentElapsedSeconds - mMYINFO->mElementValue[j]);
            if (
                v98 > 10 
                && GIMAGE2D::CheckIn(&mGDATA->mUI_BUFFICON[mMYINFO->mUseAvatar.aPreviousTribe][j], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY)
                )
            {
                int tPosX = (v102 + 28 * (v94 % 7) + 121);
                int tPosY = (28 * (v94 / 7) + 51);
                switch (j)
                {
                case 12:
                case 14:
                    v97 = mMYINFO->mBuffInfo.aBuff[j][0];
                    if (j == 12 && mUTIL->ReturnMixSkillState(1, 91392, 0, -1, -1, -1))
                        v97 += int((float)v97 * 0.4f);
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[j + 1833], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
                    sprintf(tString, "%d", v97 / 10);
                    mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString), (28 * (v94 / 7) + 34), 3);
                    sprintf(tString, "%d", v98);
                    mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString), tPosY, 3);
                    result = 1;
                    break;
                case 15:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2870], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
                    sprintf(tString, "%d", mMYINFO->mBuffInfo.aBuff[j][0]);
                    mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString), tPosY, 3);
                    sprintf(tString, "%d", v98);
                    mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString), (28 * (v94 / 7) + 68), 3);
                    result = 1;
                    break;
                case 16:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2871], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
                    sprintf(tString, "%d", v98);
                    mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString), tPosY, 3);
                    goto LABEL_175;
                case 17:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3222], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
                    sprintf(tString, "%d", v98);
                    mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString), tPosY, 3);
                    goto LABEL_175;
                case 18:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3223], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
                    sprintf(tString, "%d", v98);
                    mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString), tPosY, 3);
                    goto LABEL_175;
                case 29:
                case 30:
                case 31:
                case 32:
                case 33:
                case 34:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[1842], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
                    sprintf(tString, "%d", mMYINFO->mBuffInfo.aBuff[j][0]);
                    mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString), (28 * (v94 / 7) + 34), 3);
                    sprintf(tString, "%d", v98);
                    mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString), tPosY, 3);
                    result = 1;
                    break;
                default:
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[j + 1833], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
                    sprintf(tString, "%d", mMYINFO->mBuffInfo.aBuff[j][0]);
                    mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString), (28 * (v94 / 7) + 34), 3);
                    sprintf(tString, "%d", v98);
                    mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString), tPosY, 3);
                    result = 1;
                    break;
                }
                return result;
            }
            LABEL_175:
            ++v94;
        }
    }
    if (mMYINFO->mUseAvatar.aStateTimeEffect < 120 || mMYINFO->mUseAvatar.aStateTimeEffect == 360)
    {
        if (mMYINFO->mUseAvatar.aStateTimeEffect == 360)
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3651], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3652], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
                return 1;
            }
            ++v94;
        }
    }
    else
    {
        v84 = mMYINFO->mUseAvatar.aStateTimeEffect / 60 - 2;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[v84 + 3269], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[v84 + 3273], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
            return 1;
        }
        ++v94;
    }
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aBufEffectTimeState == 1 && mPLAY->mAVATAR_OBJECT[0].mDATA.aBufSort >= 0 && mPLAY->mAVATAR_OBJECT[0].mDATA.aBufSort <= 4)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[mPLAY->mAVATAR_OBJECT[0].mDATA.aBufSort + 3296], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[mPLAY->mAVATAR_OBJECT[0].mDATA.aBufSort + 3301], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
            return 1;
        }
        ++v94;
    }
    if (mMYINFO->mUseAvatar.aRankBuffType > 0)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[mMYINFO->mUseAvatar.aRankBuffType + 3527], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[(mMYINFO->mUseAvatar.aRankBuffType - 1) + 3535], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
            return 1;
        }
        ++v94;
    }
    if (mMYINFO->mUseAvatar.aRageBuffState == 1)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3601], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3599], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
            sprintf(tString, "%d", int((mUTIL->ReturnRageBuffRate(mMYINFO->mUseAvatar.aRageGauge) * 100.0f) - 100.0f));
            mUTIL->DrawFont2D(tString, (v102 + 28 * (v94 % 7) + 121) - mUTIL->ReturnStringLength(tString), (28 * (v94 / 7) + 34), 3);
            sprintf(tString, "%d", mMYINFO->mUseAvatar.aRageBuffTime);
            mUTIL->DrawFont2D(tString, (v102 + 28 * (v94 % 7) + 121) - mUTIL->ReturnStringLength(tString), (28 * (v94 / 7) + 51), 3);
            return 1;
        }
        ++v94;
    }
    if (mMYINFO->mUseAvatar.aRebirthNum >= 1 && mMYINFO->mUseAvatar.aRebirthNum <= 12)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3224], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3226], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
            sprintf(tString, "%d", mMYINFO->mUseAvatar.aRebirthNum <= 6 ? mMYINFO->mUseAvatar.aRebirthNum : 6);
            mUTIL->DrawFont2D(tString, (v102 + 28 * (v94 % 7) + 121) - mUTIL->ReturnStringLength(tString), (28 * (v94 / 7) + 51), 3);
            return 1;
        }
        ++v94;
    }
    if (mMYINFO->mUseAvatar.aRebirthNum >= 7 && mMYINFO->mUseAvatar.aRebirthNum <= 12)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3225], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3243], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
            sprintf(tString, "%d", mMYINFO->mUseAvatar.aRebirthNum == 12 ? 8 : mMYINFO->mUseAvatar.aRebirthNum - 6);
            mUTIL->DrawFont2D(tString, (v102 + 28 * (v94 % 7) + 121) - mUTIL->ReturnStringLength(tString), (28 * (v94 / 7) + 51), 3);
            return 1;
        }
        ++v94;
    }
    if (mMYINFO->mUseAvatar.aDefenceUpNum > 0 && mMYINFO->mUseAvatar.aDefenceUpNum < 13)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3839], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3840], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
            sprintf(tString, "%d", mMYINFO->mUseAvatar.aDefenceUpNum);
            mUTIL->DrawFont2D(tString, (v102 + 28 * (v94 % 7) + 121) - mUTIL->ReturnStringLength(tString), (28 * (v94 / 7) + 34), 3);
            return 1;
        }
        ++v94;
    }
    if (mMYINFO->mUseAvatar.aMixSkillBuffTime > 0)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3928], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 5, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3929], v102 + 28 * (v94 % 7), 28 * (v94 / 7) + 31);
            v100 = 0;
            for (j = 0; j < 14; j++)
            {
                if (mMYINFO->mUseAvatar.aMixSkill[1][j] >= 1)
                {
                    v87 = mITEM->Search(mMYINFO->mUseAvatar.aMixSkill[1][j]);
                    if (v87)
                    {
                        sprintf(tString, "%s", v87->iName);
                        mUTIL->DrawFont2D(tString, (v102 + 28 * (v94 % 7) + 67) - mUTIL->ReturnStringLength(tString), (28 * (v94 / 7) + 17 * v100 + 41), 3);
                        ++v100;
                    }
                }
            }
            return 1;
        }
        ++v94;
    }
    uX = 0;
    uY = mMYINFO->mScreenYSize - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[50]);
    if (!bIsClick[30] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[52], uX + 182, uY + 19, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[275], uX + 130, uY - 3);
        return 1;
    }
    if (!bIsClick[31] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[53], uX + 205, uY + 19, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[276], uX + 153, uY - 3);
        return 1;
    }
    if (!bIsClick[32] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[54], uX + 228, uY + 19, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[277], uX + 176, uY - 3);
        return 1;
    }
    if (!bIsClick[33] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[55], uX + 251, uY + 19, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[278], uX + 199, uY - 3);
        return 1;
    }
    if (!bIsClick[34] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[56], uX + 274, uY + 19, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[279], uX + 222, uY - 3);
        return 1;
    }
    if (!bIsClick[35] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[57], uX + 297, uY + 19, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[280], uX + 245, uY - 3);
        return 1;
    }
    if (!bIsClick[36] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[58], uX + 320, uY + 19, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[281], uX + 268, uY - 3);
        return 1;
    }
    if (!bIsClick[37] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[59], uX + 343, uY + 19, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[282], uX + 291, uY - 3);
        return 1;
    }
    if (!bIsClick[38] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[60], uX + 366, uY + 19, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[283], uX + 314, uY - 3);
        return 1;
    }
    if (mMYINFO->mLoginEvent != -1 && !bIsClick[115])
    {
        uX = 0;
        uY = mMYINFO->mScreenYSize - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[50]);
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4107], uX + 32, uY - 382, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[4110], uX + 32, uY - 401);
            return 1;
        }
    }
    if (mMYINFO->mUseAvatar.aDungeonEvent > 0 && !bIsClick[117])
    {
        uX = mMYINFO->mScreenXSize - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4158]) - 1;
        uY = GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[241]) + 3;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4158], uX, uY + 23, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[4163], uX - 25, uY + 25);
            return 1;
        }
    }
    if (mMYINFO->mScreenXSize > 1024)
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2422]);
        uY = mMYINFO->mScreenYSize - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2422]);
    }
    else
    {
        uX = 391;
        uY = 728;
    }
    for (j = 0; j < MAX_HOT_KEY_NUM; j++)
    {
        v78 = mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][j][2];
        if (v78 == 1)
        {
            v90 = mSKILL->Search(mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][j][0]);
            if (v90)
            {
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_ICON[v90->sDataNumber2D + 1], uX + 30 * j + 24, uY + 7, mX, mY))
                {
                    GIMAGE2D::Display(&mGDATA->mUI_ICON[mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][j][0] + 759], uX + 30 * j + 24, uY - 79);

                    int v37 = mFACTOR->GetBonusSkillValue(mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][j][0]);
                    if (v37 <= 0)
                    {
                        sprintf(tString, "%d", mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][j][1]);
                    }
                    else
                    {
                        sprintf(tString, "%d(+%d)", mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][j][1], v37);
                    }
                    if (v90->sLearnSkillPoint != v90->sMaxUpgradePoint)
                        mUTIL->DrawFont2D(tString, uX + 30 * j + 91, uY - 18, 3);
                    return 1;
                }
            }
        }
        else if (v78 == 3)
        {
            v88 = mITEM->Search(mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][j][0]);
            if (v88)
            {
                if (Img2::CheckIn(v88->iDataNumber2D - 1, uX + 30 * j + 24, uY + 7, mX, mY))
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[404], uX + 30 * j + 24, uY - 21);
                    strcpy(tString, v88->iName);
                    mUTIL->DrawFont2D(tString, (uX + 30 * j + 63) - mUTIL->ReturnStringLength(tString) / 2, (uY - 16), 1);
                    return 1;
                }
            }
        }
    }

    //for (j = 0; ; ++j)
    //if (j >= MAX_HOT_KEY_NUM)

    /*World Chat*/
    if (!bIsClick[51] && GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::BTN_WCHAT_IDLE], uX + 109, uY - 32, mX, mY))
    {
        GIMAGE2D::DisplayPNG(&my.mPNG_UI[BTN_WCHAT_TEXT], uX + 57, uY - 54);
        return TRUE;
    }

    /*Travel Storage*/
    //if (!bIsClick[52] && GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::BTN_TSTORE_IDLE], uX + 134, uY - 32, mX, mY))
    //{
    //    GIMAGE2D::DisplayPNG(&my.mPNG_UI[BTN_TSTORE_TEXT], uX + 82, uY - 54);
    //    return TRUE;
    //}
    /*Calender*/
    if (!bIsClick[53] && GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::BTN_CALENDER_IDLE], uX + 183, uY - 32, mX, mY))
    {
        GIMAGE2D::DisplayPNG(&my.mPNG_UI[BTN_CALENDER_TEXT], uX + 132, uY - 38 - 15);
        return TRUE;
    }
    /*Stellar Core*/
    if (!bIsClick[54] && GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::BTN_STELLAR_IDLE], uX + 259, uY - 17, mX, mY))
    {
        GIMAGE2D::DisplayPNG(&my.mPNG_UI[BTN_STELLAR_TEXT], uX + 207, uY - 38);
        return TRUE;
    }
    /*Daily Reward*/
    if (!bIsClick[56] && GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::BTN_DREWARD_IDLE], uX + 208, uY - 17, mX, mY))
    {
        GIMAGE2D::DisplayPNG(&my.mPNG_UI[BTN_DREWARD_TEXT], uX + 155, uY - 38);
        return TRUE;
    }

    {
        if (bIsClick[29] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2552], uX, uY - 17, mX, mY))
        {
            if (bIsClick[99] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2705], uX + 434, uY - 17, mX, mY))
            {
                if (bIsClick[98] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2793], uX + 409, uY - 17, mX, mY))
                {
                    if (bIsClick[100] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3218], uX + 309, uY - 17, mX, mY))
                    {
                        if (mMYINFO->mUseAvatar.aBonusItemValue == 1 && !bIsClick[96] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2983], uX + 384, uY - 17, mX, mY))
                        {
                            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2987], uX + 311, uY - 39);
                            result = 1;
                        }
                        else if (bIsClick[101] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3287], uX + 284, uY - 17, mX, mY))
                        {
                            if (bIsClick[103] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3432], uX + 234, uY - 17, mX, mY))
                            {
                                if ((tEnterZone == 170 || tEnterZone == 50 || tEnterZone == 52) && !bIsClick[105] && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3480], uX + 184, uY - 16, mX, mY))
                                {
                                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3483], uX + 132, uY - 38);
                                    result = 1;
                                }
#ifndef DISABLE_PROXYSHOP
                                else if (bIsClick[107] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3495], uX + 159, uY - 16, mX, mY))
                                {
#endif // !DISABLE_PROXYSHOP
                                    if (mPLAY->mWorldInfo.mTribeSymbolBattle || bIsClick[108] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3524], uX + 134, uY - 16, mX, mY))
                                    {
                                        if (bIsClick[109] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3588], uX + 109, uY - 16, mX, mY))
                                        {
                                            #ifdef USE_CAPSULE
                                            if (bIsClick[110] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3653], uX + 84, uY - 16, mX, mY))
                                            {
                                            #endif
                                                if (bIsClick[111] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3730], uX + 59, uY - 16, mX, mY))
                                                {
                                                    if (bIsClick[95] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2988], uX + 359, uY - 17, mX, mY))
                                                    {
                                                        if (bIsClick[94] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2992], uX + 334, uY - 17, mX, mY))
                                                        {
                                                            if (bIsClick[97] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2796], uX + 25, uY - 17, mX, mY))
                                                            {
                                                                if (bIsClick[46] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3054], mMYINFO->mScreenXSize - 174, mMYINFO->mScreenYSize - 55, mX, mY))
                                                                {
                                                                    if (bIsClick[113] || (v44 = uY + mDRUNKUI->GetY(3942), v40 = mDRUNKUI->GetX(3942), !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3942], uX + v40, v44, mX, mY)))
                                                                    {
                                                                        if (bIsClick[114] || (v45 = uY + mMIXSKILLUI->GetY(3924), v42 = mMIXSKILLUI->GetX(3924), !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3924], uX + v42, v45, mX, mY)))
                                                                        {
                                                                            #ifdef USE_BLOOD//PK POINT
                                                                            if (bIsClick[116] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4135], uX + 84, uY - 10, mX, mY))
                                                                            {
                                                                            #endif
                                                                                uX = mMYINFO->mScreenXSize - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2423]);
                                                                                uY = mMYINFO->mScreenYSize - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2423]);
                                                                                if (bIsClick[41] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2000], uX + 3, uY + 6, mX, mY))
                                                                                {
                                                                                    if (bIsClick[42] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2003], uX + 31, uY + 6, mX, mY))
                                                                                    {
                                                                                        if (bIsClick[43] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2073], uX + 59, uY + 6, mX, mY))
                                                                                        {
                                                                                            if (bIsClick[44] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2076], uX + 87, uY + 6, mX, mY))
                                                                                            {
                                                                                                if (bIsClick[45] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2079], uX + 115, uY + 6, mX, mY))
                                                                                                {
                                                                                                    result = 0;
                                                                                                }
                                                                                                else
                                                                                                {
                                                                                                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2110], uX + 63, uY - 16);
                                                                                                    result = 1;
                                                                                                }
                                                                                            }
                                                                                            else
                                                                                            {
                                                                                                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2109], uX + 35, uY - 16);
                                                                                                result = 1;
                                                                                            }
                                                                                        }
                                                                                        else
                                                                                        {
                                                                                            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2108], uX + 7, uY - 16);
                                                                                            result = 1;
                                                                                        }
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2011], uX - 21, uY - 16);
                                                                                        result = 1;
                                                                                    }
                                                                                }
                                                                                else
                                                                                {
                                                                                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2010], uX - 49, uY - 16);
                                                                                    result = 1;
                                                                                }
                                                                            #ifdef USE_BLOOD//PK PINT
                                                                            }
                                                                            else
                                                                            {
                                                                                GIMAGE2D::Display(&mGDATA->mUI_MAIN[4138], uX + 30, uY - 38);
                                                                                result = 1;
                                                                            }
                                                                            #endif
                                                                        }
                                                                        else
                                                                        {
                                                                            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3927], (uX + mMIXSKILLUI->GetX(3927)), (uY + mMIXSKILLUI->GetY(3927)));
                                                                            result = 1;
                                                                        }
                                                                    }
                                                                    else
                                                                    {
                                                                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3952], (uX + mDRUNKUI->GetX(3952)), (uY + mDRUNKUI->GetY(3952)));
                                                                        result = 1;
                                                                    }
                                                                }
                                                                else
                                                                {
                                                                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3050], mMYINFO->mScreenXSize - 174, mMYINFO->mScreenYSize - 73);
                                                                    result = 1;
                                                                }
                                                            }
                                                            else
                                                            {
                                                                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2799], uX - 26, uY - 39);
                                                                result = 1;
                                                            }
                                                        }
                                                        else
                                                        {
                                                            if (mMYINFO->mUseAvatar.aUseOrnament)
                                                                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2996], uX + 261, uY - 39);
                                                            else
                                                                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2995], uX + 261, uY - 39);
                                                            result = 1;
                                                        }
                                                    }
                                                    else
                                                    {
                                                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2991], uX + 286, uY - 39);
                                                        result = 1;
                                                    }
                                                }
                                                else
                                                {
                                                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3733], uX + 7, uY - 38);
                                                    result = 1;
                                                }
                                            #ifdef USE_CAPSULE
                                            }
                                            else
                                            {
                                                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3656], uX + 32, uY - 38);
                                                result = 1;
                                            }
                                            #endif
                                        }
                                        else
                                        {
                                            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3591], uX + 57, uY - 38);
                                            result = 1;
                                        }
                                    }
                                    else
                                    {
                                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3527], uX + 82, uY - 38);
                                        result = 1;
                                    }
#ifndef DISABLE_PROXYSHOP
                                }
                                else
                                {
                                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3494], uX + 107, uY - 38);
                                    result = 1;
                                }
#endif // !DISABLE_PROXYSHOP
                            }
                            else
                            {
                                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3435], uX + 182, uY - 39);
                                result = 1;
                            }
                        }
                        else
                        {
                            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3290], uX + 257, uY - 39);
                            result = 1;
                        }
                    }
                    else
                    {
                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3221], uX + 282, uY - 39);
                        result = 1;
                    }
                }
                else
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2734], uX + 357, uY - 39);
                    result = 1;
                }
            }
            else
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2708], uX + 378, uY - 39);
                result = 1;
            }
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2550], uX - 52, uY - 39);
            result = 1;
        }
    }

    return result;
}

BOOL BASICUI::RBUTTONDOWN(int mX, int mY)
{
    //BOOL result;
    //
    //if ( mMAIN->mMainMode == 6 && mMAIN->mSubMode == 4 )
    //    result = 0;
    //else
    //    result = 0;
    return 0;
}

BOOL BASICUI::RBUTTONUP(int mX, int mY)
{
    //BOOL result;
    //
    //if ( mMAIN->mMainMode == 6 && mMAIN->mSubMode == 4 )
    //    result = 0;
    //else
    //    result = 0;
    return 0;
}

int curAvatarTarget = -1;
int GetTargetAvatar()
{
    AVATAR_OBJECT* lc = &mPLAY->mAVATAR_OBJECT[0];
    if ( lc->mDATA.aLifeValue < 1 )
    {
        return -1;
    }

    int i, j = -1;
    std::vector<int> f;

    for ( i = 1; i < mPLAY->MAX_AVATAR_OBJECT; i++ )
    {
        AVATAR_OBJECT* avt = &mPLAY->mAVATAR_OBJECT[i];
        if ( avt->mCheckValidState && avt->mDATA.aLifeValue > 0
            && mPLAY->CheckPossibleTribeAttack(mPLAY->mAVATAR_OBJECT[i].mDATA.aTribe, mPLAY->mAVATAR_OBJECT[i].mDATA.aBattleTeam, mPLAY->mAVATAR_OBJECT[i].mDATA.aGuildName)
            )
        {
            if ( CheckInRange( lc->mDATA.aAction.aLocation, avt->mDATA.aAction.aLocation, 100.0f ) )
            {
                //float t = GetLengthXYZ( avt->mDATA.aAction.aLocation, avt->mDATA.aAction.aLocation );
                //if( t <= f )
                {
                    f.push_back( i );
                }
            }
        }
    }


    int s = (int)f.size();
    if ( s )
    {
        if ( s == 1 )
        {
            j = f[0];
        }
        else
        {
            for( std::vector<int>::iterator it = f.begin(); it != f.end(); ++it )
            {
                if ( curAvatarTarget == (*it) )
                {
                    f.erase(it);
                    break;
                }
            }
            s = (int)f.size();
            if( s == 1 )
                j = f[0];
            else
                j = f[rand() % s];
        }
        curAvatarTarget = j;
    }

    return j;
}

int curMonsterTarget = -1;
int GetTargetMonster()
{
    AVATAR_OBJECT* lc = &mPLAY->mAVATAR_OBJECT[0];
    if ( lc->mDATA.aLifeValue < 1 )
    {
        return -1;
    }

    int i, j = -1;
    std::vector<int> f;

    for ( i = 0; i < mPLAY->MAX_AVATAR_OBJECT; i++ )
    {
        MONSTER_OBJECT* avt = &mPLAY->mMONSTER_OBJECT[i];
        if ( avt->mCheckValidState && avt->mDATA.mLifeValue > 0 )
        {
            if ( CheckInRange( lc->mDATA.aAction.aLocation, avt->mDATA.mAction.aLocation, 100.0f ) )
            {
                //float t = GetLengthXYZ( lc->mDATA.aAction.aLocation, avt->mDATA.mAction.aLocation );
                //printf( "mon[%d] -> %f\n", i, t );
                //if ( curMonsterTarget != i )
                {
                    f.push_back( i );
                }
            }
        }
    }
    
    int s = (int)f.size();
    if ( s )
    {
        if ( s == 1 )
        {
            j = f[0];
        }
        else
        {
            for( std::vector<int>::iterator it = f.begin(); it != f.end(); ++it )
            {
                if ( curMonsterTarget == (*it) )
                {
                    f.erase(it);
                    break;
                }
            }
            s = (int)f.size();
            if( s == 1 )
                j = f[0];
            else
                j = f[rand() % s];
        }
        curMonsterTarget = j;
    }

    return j;
}

BOOL BASICUI::KEYBOARD( void )
{
    DWORD i;
    int j;

    if (mMAIN->mMainMode != 6 || mMAIN->mSubMode != 4)
        return 0;

    int tEnterZone = mMYINFO->mPresentZoneNumber;

    for (i = 0; i < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[i].dwData & 0x80) == 0; ++i)
        ;
    if (i == mGXD->mKeyboardBufferedDataNum)
        return 0;
    switch (mGXD->mKeyboardBufferedData[i].dwOfs)
    {

    case DIK_MINUS:
        switch (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort)
        {
        case 41:
            return TRUE;
        case 2:
        case 32:
            mMYINFO->A001();
            break;
        case 1:
            break;
        default:
            return TRUE;
        }
        mMIXSKILLUI->Use(1);
        return TRUE;

    case DIK_TAB:

        if ( mMYINFO->mPresentZoneNumber != 37 && mMYINFO->mPresentZoneNumber != 124 )
        {
            j = GetTargetAvatar();
            //printf("GetTargetAvatar() = %d\n", j);
            if (j != -1)
            {
                curMonsterTarget = -1;
                mMYINFO->mSelectObjSort = 3;
                mMYINFO->mSelectObjIndex = mPLAY->mAVATAR_OBJECT[j].mServerIndex;
                mMYINFO->mSelectObjUniqueNumber = mPLAY->mAVATAR_OBJECT[j].mUniqueNumber;
                return TRUE;
            }
            curAvatarTarget = -1;

            j = GetTargetMonster();
            //printf("GetTargetMonster() = %d\n", j);
            if (j != -1)
            {
                mMYINFO->mSelectObjSort = 5;
                mMYINFO->mSelectObjIndex = mPLAY->mMONSTER_OBJECT[j].mIndex;
                mMYINFO->mSelectObjUniqueNumber = mPLAY->mMONSTER_OBJECT[j].mUniqueNumber;
                return TRUE;
            }
            curMonsterTarget = -1;
        }

        mMYINFO->mSelectObjSort = 0;
        return TRUE;

    case DIK_U:
        if (mANIMALUI->mActive)
        {
            mANIMALUI->Off();
        }
        else
        {
            mUI->OffAllSubUI(1);
            mANIMALUI->Set();
        }
        return TRUE;

    case DIK_O:
        if (mMYINFO->mUseAvatar.aAutoBuffTime <= 0)
            return FALSE;

        switch (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort)
        {
        case 41:
            return TRUE;
        case 2:
        case 32:
            mMYINFO->A001();
            break;
        case 1:
            break;
        default:
            return TRUE;
        }

        for (j = 0; j < MAX_AUTO_BUFF_SKILL_NUM && !mMYINFO->mUseAvatar.aAutoBuffSkill[j][0]; ++j)
            ;
        if (j == MAX_AUTO_BUFF_SKILL_NUM)
        {
            Insert1(1654);
            return TRUE;
        }
        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue >= (mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue * 0.9f) - 1)
        {
            mTRANSFER->T_CONTINUE_SKILL_USE_SEND(1);
            mMYINFO->mCheckSendActionPacket = 1;
        }
        else
        {
            Insert1(1651);
        }
        return TRUE;

    case DIK_J:
        if (!mApp->hActiveProgram)
            return TRUE;
        if (tEnterZone == 319 || tEnterZone == 320 || tEnterZone == 321 || tEnterZone == 322 ||
            tEnterZone == 323 ||
            tEnterZone == 38 ||
            /*mZONEMAININFO->Return241TypeZoneNumber(tEnterZone) ||*/
            tEnterZone == 325 ||
            mZONEMAININFO->CheckLevelBattleZoneNumber(tEnterZone)
            )
        {
            Insert1(1496);
        }
        else if (!mMYINFO->mUseAvatar.aEquip[EWEAPON][0] || (!mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][0] && !mMYINFO->mUseAvatar.aAutoHunt.attack_type[1][0]))
        {
            Insert1(1790);
        }
        else
        {
            mCInnerAuto->HotKeyAutoPress();
        }
        return TRUE;

    case DIK_K:
        mNPCUI->Init_021(1, 0);
        return TRUE;

    case DIK_L:
        if (mCHUGSOUNG_WAR_UI->mActive)
        {
            mCHUGSOUNG_WAR_UI->Off();
        }
        else
        {
            mUI->OffAllSubUI(1);
            mCHUGSOUNG_WAR_UI->Set(2);
        }
        return TRUE;

    case DIK_Z:
        GSOUND::Play(&mGDATA->mSOUND_05[286], 0, 100, 1);
        if (--mMYINFO->mHotKeyPage == -1)
            mMYINFO->mHotKeyPage = 2;
        mMYINFO->mHotKeyIndex = -1;
        return TRUE;

    case DIK_X:
        GSOUND::Play(&mGDATA->mSOUND_05[286], 0, 100, 1);
        if (++mMYINFO->mHotKeyPage == 3)
            mMYINFO->mHotKeyPage = 0;
        mMYINFO->mHotKeyIndex = -1;
        return TRUE;

    case DIK_V:
        mDRUNKUI->Use(1, 1);
        return TRUE;

    case DIK_B:
        if (mMYINFO->mUseAvatar.aRageGauge < 1)
        {
            Insert1(2168);
            return TRUE;
        }
        if (mMYINFO->mUseAvatar.aRageBuffState == 1)
        {
            Insert1(2266);
        }
        else if (mMYINFO->mUseAvatar.aRageBuffPotion >= 1)
        {
            mTRANSFER->T_RAGE_BUFF_SEND();
        }
        else
        {
            Insert1(2243);
        }
        return TRUE;

    case DIK_N:
        if (mHERORANKUI->mActive)
        {
            mHERORANKUI->Off();
        }
        else
        {
            mUI->OffAllSubUI(1);
            mHERORANKUI->Set();
        }
        return TRUE;

    }
    return FALSE;
}

void BASICUI::ProcessEnterForEditBox00(void)
{
    if (mMAIN->mMainMode == 6 && mMAIN->mSubMode == 4)
    {
        if (mTRIBENOTICEUI->mActive || mTRIBENOTIFYUI->mActive)
            mEDITBOX->Set(16);
        else
            mEDITBOX->Set(5);
    }
}

void BASICUI::ProcessEnterForEditBox04(void)
{
    char tString[1000];

    mEDITBOX->Set(5);
    if (GetWindowTextA(mEDITBOX->mDATA[3], tString, 1000))
    {
        SetWindowTextA(mEDITBOX->mDATA[3], aEmptyChar);
        mChatType = 0;
        strcpy(mChatTypeString, tString);
    }
    else
    {
        mChatType = 1;
        strcpy(mChatTypeString, mMESSAGE->Return(95));
    }
}

void BASICUI::ProcessEnterForEditBox05(void)
{
    int tCheckZone[4] = { 138, 139, 165, 166 };
    char tString[1000];
    int sLen;

    int tEnterZone = mMYINFO->mPresentZoneNumber;

    mEDITBOX->Set(0);

    if (GetWindowTextA(mEDITBOX->mDATA[4], tString, 1000))
    {
        SetWindowTextA(mEDITBOX->mDATA[4], aEmptyChar);

        //
        if (IsMatchString(tString, "/clear"))
        {
            mBASICUI->mChatViewFirst = 0;
            mBASICUI->mChatViewLast = 0;
            return;
        }
        /*if (IsMatchString(tString, "/showdamage"))
        {
            SetShowDamage(TRUE);
            return;
        }
        if (IsMatchString(tString, "/hidedamage"))
        {
            SetShowDamage(FALSE);
            return;
        }*/
        if (IsMatchString(tString, "/hideui"))
        {
            my.mBasicActive = FALSE;
            return;
        }
        if (IsMatchString(tString, "/showui"))
        {
            my.mBasicActive = TRUE;
            return;
        }
        //

        if (!mMYINFO->mMoveZoneState && (mMYINFO->mUserSort <= 0 || !ProcessForGMCommand(tString)))
        {
            if (!strcmp(tString, mMESSAGE->Return(738)))
            {
                if (mMYINFO->mUseAvatar.aLifePotionConvertNum >= 1 && !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
                {
                    mPLAY->PROCESS_DATA_SEND_234(1);
                    mMYINFO->mCheckSendItemPacket = 1;
                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                }
                return;
            }
            if (!strcmp(tString, mMESSAGE->Return(739)))
            {
                if (mMYINFO->mUseAvatar.aLifePotionConvertNum >= 1 && !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
                {
                    mPLAY->PROCESS_DATA_SEND_234(2);
                    mMYINFO->mCheckSendItemPacket = 1;
                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                }
            }
            else
            {
                if (!strcmp(tString, mMESSAGE->Return(740)))
                {
                    if (mMYINFO->mUseAvatar.aManaPotionConvertNum >= 1 && !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
                    {
                        mPLAY->PROCESS_DATA_SEND_234(3);
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    }
                }
                else
                {
                    switch (tString[0])
                    {
                    case '!':
                        if (tString[1])
                        {
                            if (mUTIL->CheckInfiniteBattleZone())
                                goto LABEL_86;
                            if (!strcmp(mMYINFO->mUseAvatar.aGuildName, aEmptyChar))
                            {
                            LABEL_35:
                                Insert1(371);
                            }
                            else
                            {
                                if (mBADCHAT->Compare(&tString[1]))
                                    goto LABEL_61;
                               mTRANSFER->T_GUILD_CHAT_SEND(&tString[1]);
                                strcpy(tString, "!");
                                SetWindowTextA(mEDITBOX->mDATA[4], tString);
                                sLen = strlen(tString);
                                SendMessageA(mEDITBOX->mDATA[4], EM_SETSEL, sLen, sLen);
                            }
                        }
                        break;
                    case '#':
                        if (tString[1])
                        {
                            if (mUTIL->CheckInfiniteBattleZone() || tEnterZone == 291)
                                goto LABEL_86;
                            if (tEnterZone == 37 || tEnterZone == 119 || tEnterZone == 124 || tEnterZone == 170 || tEnterZone == 50 || tEnterZone == 52)
                            {
                                if (mBADCHAT->Compare(&tString[1]))
                                    goto LABEL_61;
                                if (tEnterZone != tCheckZone[mMYINFO->mUseAvatar.aTribe])
                                {
                                   mTRANSFER->T_GENERAL_SHOUT_SEND(&tString[1]);
                                    strcpy(tString, "#");
                                    SetWindowTextA(mEDITBOX->mDATA[4], tString);
                                    sLen = strlen(tString);
                                    SendMessageA(mEDITBOX->mDATA[4], EM_SETSEL, sLen, sLen);
                                }
                            }
                            else
                            {
                            LABEL_55:
                                Insert1(111);
                            }
                        }
                        break;
                    case '@':
                        if (tString[1])
                        {
                            if (mUTIL->CheckInfiniteBattleZone() || tEnterZone == 291)
                                goto LABEL_86;
                            if (mBADCHAT->Compare(&tString[1]))
                                goto LABEL_61;
                            if (tEnterZone != tCheckZone[mMYINFO->mUseAvatar.aTribe])
                            {
                               mTRANSFER->T_TRIBE_CHAT_SEND(&tString[1]);
                                strcpy(tString, "@");
                                SetWindowTextA(mEDITBOX->mDATA[4], tString);
                                sLen = strlen(tString);
                                SendMessageA(mEDITBOX->mDATA[4], EM_SETSEL, sLen, sLen);
                            }
                        }
                        break;
                    case '~':
                        if (tString[1])
                        {
                            if (mUTIL->CheckInfiniteBattleZone())
                            {
                            LABEL_86:
                                Insert1(1352);
                            }
                            else if (!strcmp(mMYINFO->mUseAvatar.aPartyName[0], aEmptyChar))
                            {
                            LABEL_28:
                                Insert1(355);
                            }
                            else
                            {
                                if (mBADCHAT->Compare(&tString[1]))
                                    goto LABEL_61;
                               mTRANSFER->T_PARTY_CHAT_SEND(&tString[1]);
                                strcpy(tString, "~");
                                SetWindowTextA(mEDITBOX->mDATA[4], tString);
                                sLen = strlen(tString);
                                SendMessageA(mEDITBOX->mDATA[4], EM_SETSEL, sLen, sLen);
                            }
                        }
                        break;
                    default:
                        if (mBADCHAT->Compare(tString))
                        {
                        LABEL_61:
                            Insert1(112);
                        }
                        else
                        {
                            switch (mChatType)
                            {
                            case 0:
                                if (mUTIL->CheckInfiniteBattleZone())
                                    goto LABEL_86;
                                if (!_stricmp(mChatTypeString, mMYINFO->mUseAvatar.aName))
                                {
                                    Insert1(303);
                                }
                                else
                                {
                                   mTRANSFER->T_SECRET_CHAT_SEND(mChatTypeString, tString);
                                }
                                break;
                            case 1:
                                if (tEnterZone == tCheckZone[mMYINFO->mUseAvatar.aTribe])
                                {
                                    Insert1(2040);
                                }
                                else
                                {
                                   mTRANSFER->T_GENERAL_CHAT_SEND(tString);
                                }
                                break;
                            case 2:
                                if (mUTIL->CheckInfiniteBattleZone())
                                    goto LABEL_86;
                                if (!strcmp(mMYINFO->mUseAvatar.aPartyName[0], aEmptyChar))
                                    goto LABEL_28;
                               mTRANSFER->T_PARTY_CHAT_SEND(tString);
                                break;
                            case 3:
                                if (mUTIL->CheckInfiniteBattleZone())
                                    goto LABEL_86;
                                if (!strcmp(mMYINFO->mUseAvatar.aGuildName, aEmptyChar))
                                    goto LABEL_35;
                               mTRANSFER->T_GUILD_CHAT_SEND(tString);
                                break;
                            case 4:
                                if (mUTIL->CheckInfiniteBattleZone() || tEnterZone == 291)
                                    goto LABEL_86;
                                if (tEnterZone == tCheckZone[mMYINFO->mUseAvatar.aTribe])
                                {
                                    Insert1(2041);
                                }
                                else
                                {
                                   mTRANSFER->T_TRIBE_CHAT_SEND(tString);
                                }
                                break;
                            case 5:
                                if (mUTIL->CheckInfiniteBattleZone() || tEnterZone == 291)
                                    goto LABEL_86;
                                if (tEnterZone != 37 && tEnterZone != 119 && tEnterZone != 124 && tEnterZone != 170 && tEnterZone != 50 && tEnterZone != 52)
                                    goto LABEL_55;
                                if (tEnterZone != tCheckZone[mMYINFO->mUseAvatar.aTribe])
                                   mTRANSFER->T_GENERAL_SHOUT_SEND(tString);
                                break;
                            default:
                                return;
                            }
                        }
                        break;
                    }
                }
            }
        }
    }
}

#define USE_MY_GM_COMMAND
#define USE_20_TOURNAMENT_COMMAND
BOOL BASICUI::ProcessForGMCommand(char* tGMCommand)
{
    BOOL result;
    float tLocation[3] = {0};
    ITEM_INFO* v36;
    int var20C;
    char v39[5][100] = { {0} };
    int tCount;
    int tVal1, tVal2;
    int i;
    int tGMCmdLen = (int)strlen(tGMCommand);
    int tEnterZone = mMYINFO->mPresentZoneNumber;

    if (!strncmp(tGMCommand, "/notice ", 8u))
    {
        mTRANSFER->T_GENERAL_NOTICE_SEND(&tGMCommand[8]);
        return 1;
    }

    var20C = 0;
    tCount = 0;
    ZeroMemory(v39, sizeof(v39));
    for (i = 0; i < tGMCmdLen; i++)
    {
        if (tGMCommand[i] == ' ')
        {
            v39[var20C++][tCount] = 0;
            tCount = 0;
            if (var20C == 5)
                return 0;
        }
        else if (tGMCommand[i] != '\0')
        {
            v39[var20C][tCount++] = tGMCommand[i];
            if (tCount == 100)
                return 0;
        }
    }
    var20C++;
    
    #ifdef USE_STAT_COMMAND
    if (var20C == 2)
    {
        if ( !_stricmp(v39[0], "/str") || !_stricmp(v39[0], "/dex") || !_stricmp(v39[0], "/vit") || !_stricmp(v39[0], "/int") )
        {
            mTRANSFER->T_GENERAL_CHAT_SEND(tGMCommand);
            return 1;
        }
    }
    #endif


#ifdef USE_MY_GM_COMMAND
    if (var20C == 1 && !_stricmp(v39[0], "/lockexp"))
    {
        mTRANSFER->T_GENERAL_CHAT_SEND(tGMCommand);
        return TRUE;
    }
    if (var20C == 1 && !_stricmp(v39[0], "/unlockexp"))
    {
        mTRANSFER->T_GENERAL_CHAT_SEND(tGMCommand);
        return TRUE;
    }
    if (var20C == 1 && !_stricmp(v39[0], "/clear"))
    {
        mTRANSFER->T_GENERAL_CHAT_SEND(tGMCommand);
        return 1;
    }
    if (var20C == 1 && !_stricmp(v39[0], "/petexp"))
    {
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        mPLAY->PROCESS_DATA_SEND_700();
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (!_stricmp(v39[0], "/clearinv"))
    {
        if (var20C != 2)
        {
            Insert1("[SYSTEM] GM Command Error", 2);
            return 1;
        }
        if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
        {
            mPLAY->PROCESS_DATA_SEND_701(atoi(v39[1]));
            mMYINFO->mCheckSendItemPacket = 1;
            mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        }
        return 1;
    }
#endif

#ifdef USE_20_TOURNAMENT_COMMAND
    if (tEnterZone == 124)
    {
        if (!_stricmp(v39[0], "/ucall"))
        {
            if (var20C != 3)
            {
                Insert1("[SYSTEM] GM Command Error", 2);
                return 1;
            }
            if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
                return 1;
            mPLAY->PROCESS_DATA_SEND_599(atoi(v39[1]), v39[2]);
            mMYINFO->mCheckSendItemPacket = 1;
            mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
            return 1;
        }
        if (var20C == 1 && !_stricmp(v39[0], "/ready"))
        {
            if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
                return 1;
            mPLAY->PROCESS_DATA_SEND_600();
            mMYINFO->mCheckSendItemPacket = 1;
            mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
            return 1;
        }
        if (var20C == 1 && !_stricmp(v39[0], "/start"))
        {
            if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
                return 1;
            mPLAY->PROCESS_DATA_SEND_601();
            mMYINFO->mCheckSendItemPacket = 1;
            mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
            return 1;
        }
        if (var20C == 1 && !_stricmp(v39[0], "/end"))
        {
            if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
                return 1;
            mPLAY->PROCESS_DATA_SEND_602();
            mMYINFO->mCheckSendItemPacket = 1;
            mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
            return 1;
        }
        if (var20C == 1 && !_stricmp(v39[0], "/out"))
        {
            if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
                return 1;
            mPLAY->PROCESS_DATA_SEND_603();
            mMYINFO->mCheckSendItemPacket = 1;
            mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
            return 1;
        }
    }
#endif

    if (var20C == 2 && !_stricmp(v39[0], "/movezone"))
    {
        if (!mMYINFO->mMoveZoneState)
        {
            if (atoi(v39[1]) < 1 || atoi(v39[1]) > 350 || atoi(v39[1]) == tEnterZone || mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue < 1)
                return 1;
            tVal1 = atoi(v39[1]);
            float tCoord[3] = {0,};
            if (!mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, tVal1, tCoord))
                mZONEMOVEINFO->SetFirstCoord(tVal1, tCoord);
            mMYINFO->Teleport(2, 0, tVal1, tCoord);
        }
        return 1;
    }
    if (var20C == 1 && !_stricmp(v39[0], "/hide"))
    {
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        mPLAY->PROCESS_DATA_SEND_501();
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 1 && !_stricmp(v39[0], "/show"))
    {
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        mPLAY->PROCESS_DATA_SEND_502();
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 3 && !_stricmp(v39[0], "/exp"))
    {
        if (mMYINFO->mUserSort < 10)
            return 1;
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        mPLAY->PROCESS_DATA_SEND_503(atoi(v39[1]), atoi(v39[2]));
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 2 && !_stricmp(v39[0], "/money"))
    {
        if (mMYINFO->mUserSort < 10)
            return 1;
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        mPLAY->PROCESS_DATA_SEND_504(atoi(v39[1]));
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 2 && !_stricmp(v39[0], "/item"))
    {
        if (mMYINFO->mUserSort < 10)
            return 1;
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        mPLAY->PROCESS_DATA_SEND_505(atoi(v39[1]));
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (!_stricmp(v39[0], "/ffastart"))
    {

        if (mMYINFO->mUserSort < 10)
        {
            return 1;
        }

        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
        {
            return 1;
        }

        int timeValue = 0;
        if (var20C == 2)
        {
            timeValue = atoi(v39[1]);
        }

        mPLAY->PROCESS_DATA_SEND_333(timeValue);

        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 3 && !_stricmp(v39[0], "/moncall"))
    {
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        tVal1 = atoi(v39[1]);
        tVal2 = atoi(v39[2]);
        if (tVal2 < 1)
            return 1;
        for (i = 0; ; ++i)
        {
            if (i >= tVal2)
                break;
            mPLAY->PROCESS_DATA_SEND_506(tVal1);
        }
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 1 && !_stricmp(v39[0], "/die"))
    {
        if (mMYINFO->mSelectObjSort != 5)
            return 1;
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        mPLAY->PROCESS_DATA_SEND_508(mMYINFO->mSelectObjIndex);
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 1 && !_stricmp(v39[0], "/max"))
    {
        if (mMYINFO->mUserSort < 100)
            return 1;
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        mPLAY->PROCESS_DATA_SEND_509();
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 2 && !_stricmp(v39[0], "/tribe"))
    {
        if (mMYINFO->mUserSort < 100)
            return 1;
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        mPLAY->PROCESS_DATA_SEND_510(atoi(v39[1]));
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 1 && !_stricmp(v39[0], "/equip"))
    {
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        mPLAY->PROCESS_DATA_SEND_511();
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 1 && !_stricmp(v39[0], "/unequip"))
    {
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        mPLAY->PROCESS_DATA_SEND_512();
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 2 && !_stricmp(v39[0], "/find"))
    {
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        mPLAY->PROCESS_DATA_SEND_513(v39[1]);
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 2 && !_stricmp(v39[0], "/call"))
    {
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        mPLAY->PROCESS_DATA_SEND_514(v39[1]);
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 2 && !_stricmp(v39[0], "/move"))
    {
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        mPLAY->PROCESS_DATA_SEND_515(v39[1]);
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 1 && !_stricmp(v39[0], "/nchat"))
    {
        if (!mMYINFO->GetSelectAvatarName(v39[1]))
            return 1;
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        goto LABEL_135;
    }
    if (var20C == 2 && !_stricmp(v39[0], "/nchat"))
    {
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
    LABEL_135:
        mPLAY->PROCESS_DATA_SEND_516(v39[1]);
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 1 && !_stricmp(v39[0], "/ychat"))
    {
        if (!mMYINFO->GetSelectAvatarName(v39[1]))
            return 1;
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        goto LABEL_149;
    }
    if (var20C == 2 && !_stricmp(v39[0], "/ychat"))
    {
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
    LABEL_149:
        mPLAY->PROCESS_DATA_SEND_517(v39[1]);
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 1 && !_stricmp(v39[0], "/kick"))
    {
        if (!mMYINFO->GetSelectAvatarName(v39[1]))
            return 1;
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        goto LABEL_163;
    }
    if (var20C == 2 && !_stricmp(v39[0], "/kick"))
    {
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
    LABEL_163:
        mPLAY->PROCESS_DATA_SEND_518(v39[1]);
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 1 && !_stricmp(v39[0], "/block"))
    {
        if (!mMYINFO->GetSelectAvatarName(v39[1]))
            return 1;
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        goto LABEL_177;
    }
    if (var20C == 2 && !_stricmp(v39[0], "/block"))
    {
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
    LABEL_177:
        mPLAY->PROCESS_DATA_SEND_519(v39[1]);
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 3 && !_stricmp(v39[0], "/tribebank"))
    {
        tVal1 = atoi(v39[1]);
        tVal2 = atoi(v39[2]);
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
        {
            Insert1("Not Valid State.", 2u);
            result = 1;
        }
        else if (tVal1 >= 1 && tVal1 <= 4)
        {
            if (tVal2 >= 1 && tVal2 <= 1000000000)
            {
                mPLAY->PROCESS_DATA_SEND_520(tVal1, tVal2);
                mMYINFO->mCheckSendItemPacket = 1;
                mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                result = 1;
            }
            else
            {
                Insert1("Invalid Money 1~1000000000", 2u);
                result = 1;
            }
        }
        else
        {
            Insert1("Tribe Number Error 1~4", 2u);
            result = 1;
        }
        return result;
    }
    if (var20C == 2 && !_stricmp(v39[0], "/level"))
    {
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        mPLAY->PROCESS_DATA_SEND_521(atoi(v39[1]));
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 2 && !_stricmp(v39[0], "/message"))
    {
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        Insert1(atoi(v39[1]));
        return 1;
    }
    if (var20C == 2 && !_stricmp(v39[0], "/editstr"))
    {
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        mPLAY->PROCESS_DATA_SEND_522(1, atoi(v39[1]));
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 2 && !_stricmp(v39[0], "/editdex"))
    {
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        mPLAY->PROCESS_DATA_SEND_522(2, atoi(v39[1]));
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 2 && !_stricmp(v39[0], "/editcon"))
    {
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        mPLAY->PROCESS_DATA_SEND_522(3, atoi(v39[1]));
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 2 && !_stricmp(v39[0], "/editint"))
    {
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        mPLAY->PROCESS_DATA_SEND_522(4, atoi(v39[1]));
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 3 && !_stricmp(v39[0], "/item"))
    {
        if (mMYINFO->mUserSort < 10)
            return 1;
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        mPLAY->PROCESS_DATA_SEND_523(atoi(v39[1]), atoi(v39[2]));
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 2 && !_stricmp(v39[0], "/level2"))
    {
        if (mMYINFO->mUserSort < 10)
            return 1;
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        mPLAY->PROCESS_DATA_SEND_524(atoi(v39[1]));
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return 1;
    }
    if (var20C == 2 && !_stricmp(v39[0], "/useitem"))
    {
        if (mMYINFO->mUserSort < 10)
            return 1;
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        tVal1 = atoi(v39[1]);
        v36 = mITEM->Search(tVal1);
        if (!v36)
        {
            Insert1("Invalid Item Number", 2u);
            return 1;
        }
        if (v36->iSort != 3)
        {
            Insert1("The item is not available.", 2u);
            return 1;
        }
        if (mINVENUI->mActive && mINVENUI->uType == 1)
        {
            mPLAY->PROCESS_DATA_SEND_525(tVal1);
            mMYINFO->mCheckSendItemPacket = 1;
            mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
            return 1;
        }
        goto LABEL_261;
    }
    if (var20C == 1 && !_stricmp(v39[0], "/delitem"))
    {
        if (mMYINFO->mUserSort < 10)
            return 1;
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            return 1;
        if (mINVENUI->mActive && mINVENUI->uType == 1)
        {
            mPLAY->PROCESS_DATA_SEND_526();
            mMYINFO->mCheckSendItemPacket = 1;
            mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
            return 1;
        }
    LABEL_261:
        Insert1("Inventory Open!!", 2u);
        return 1;
    }
    if (var20C == 2 && !_stricmp(v39[0], "/monkill"))
    {
        if (mMYINFO->mUserSort >= 10)
        {
            if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            {
                result = 1;
            }
            else
            {
                tVal1 = atoi(v39[1]);
                if (mMONSTER->Search(tVal1))
                {
                    mPLAY->PROCESS_DATA_SEND_527(tVal1);
                    mMYINFO->mCheckSendItemPacket = 1;
                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                }
                else
                {
                    Insert1("Invalid Monster Number", 2u);
                }
                result = 1;
            }
        }
        else
        {
            result = 1;
        }
    }
    else if (var20C == 5 && !_stricmp(v39[0], "/movezonepos"))
    {
        if (!mMYINFO->mMoveZoneState)
        {
            int tZoneNumber = atoi(v39[1]);
            if (tZoneNumber < 1 || tZoneNumber > MAX_ZONE_NUMBER_NUM || tZoneNumber == tEnterZone || mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue < 1)
                return 1;
            tLocation[0] = (float)atof(v39[2]);
            tLocation[1] = (float)atof(v39[3]);
            tLocation[2] = (float)atof(v39[4]);
            mMYINFO->Teleport(2, 0, tZoneNumber, tLocation);
        }
        result = 1;
    }
    else if (var20C == 4 && !_stricmp(v39[0], "/movepos"))
    {
        if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
        {
            result = 1;
        }
        else
        {
            tLocation[0] = (float)atof(v39[1]);
            tLocation[1] = (float)atof(v39[2]);
            tLocation[2] = (float)atof(v39[3]);
            mPLAY->PROCESS_DATA_SEND_528(tLocation);
            mMYINFO->mCheckSendItemPacket = 1;
            mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
            result = 1;
        }
    }
    else if (var20C == 2 && !_stricmp(v39[0], "/pvpkill"))
    {
        if (mMYINFO->mUserSort >= 10)
        {
            if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            {
                result = 1;
            }
            else
            {
                mPLAY->PROCESS_DATA_SEND_529(atoi(v39[1]));
                mMYINFO->mCheckSendItemPacket = 1;
                mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                result = 1;
            }
        }
        else
        {
            result = 1;
        }
    }
    else if (var20C == 3 && !_stricmp(v39[0], "/319Battle"))
    {
        if (mMYINFO->mUserSort >= 10)
        {
            if (mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket)
            {
                result = 1;
            }
            else
            {
                tVal1 = atoi(v39[1]);
                tVal2 = atoi(v39[2]);
                mPLAY->PROCESS_DATA_SEND_530(10000 * tVal1 + tVal2);
                mMYINFO->mCheckSendItemPacket = 1;
                mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                result = 1;
            }
        }
        else
        {
            result = 1;
        }
    }
    else if (*tGMCommand == '/')
    {
        Insert1("[SYSTEM] UNKNOWN_COMMAND", 2u);
        result = 1;
    }
    else
    {
        result = 0;
    }
    return result;
}

void BASICUI::Insert1(char* tDrawString, D3DCOLOR tDrawColor)
{
    BOOL v4;
    int i;
    int tMaxChat = 5;

    if (mSystemChatViewLast <= tMaxChat)
        v4 = 1;
    else
        v4 = mSystemChatViewFirst == mSystemChatViewLast - tMaxChat;
    if (mSystemChatViewLast == MAX_CHAT_NUM)
    {
        for (i = 1; i < mSystemChatViewLast; ++i)
        {
            strcpy(mSystemChatStr[i - 1], mSystemChatStr[i]);
            mSystemChatColor[i - 1] = mSystemChatColor[i];
        }
        --mSystemChatViewLast;
    }
    strcpy(mSystemChatStr[mSystemChatViewLast], tDrawString);
    mSystemChatColor[mSystemChatViewLast++] = tDrawColor;
    if (v4)
    {
        mSystemChatViewFirst = mSystemChatViewLast - tMaxChat;
        if (mSystemChatViewFirst < 0)
            mSystemChatViewFirst = 0;
    }
    else
    {
        mSystemChatDownLast = 1;
        mSystemChatDownLastFrame = mApp->hPresentElapsedSeconds;
    }
}

void BASICUI::Insert1(char* tDrawString)
{
    Insert1(tDrawString, mFONTCOLOR->mSystemColor[0]);
}

void BASICUI::Insert2(char* tChatContent, int tColorNumber, char tAvatarName[MAX_AVATAR_NAME_LENGTH])
{
    BOOL v5;
    int i;
    int tMaxChat = 5;

    if (mSystemChatCheck == 1)
    {
        tMaxChat = 10;
    }

    if (mChatViewLast <= tMaxChat)
        v5 = 1;
    else
        v5 = mChatViewFirst == mChatViewLast - tMaxChat;
    if (mChatViewLast == MAX_CHAT_NUM)
    {
        for (i = 1; i < mChatViewLast; i++)
        {
            strcpy(mChatStr[i - 1], mChatStr[i]);
            mChatColor[i - 1] = mChatColor[i];
            strcpy(mAvatarNameForChat[i - 1], mAvatarNameForChat[i]);
        }
        --mChatViewLast;
    }
    strcpy(mChatStr[mChatViewLast], tChatContent);
    mChatColor[mChatViewLast] = tColorNumber;
    strcpy(mAvatarNameForChat[mChatViewLast], tAvatarName);
    ++mChatViewLast;
    if (v5)
    {
        if (mChatViewFirst == mChatViewLast - (tMaxChat + 1))
        {
            mChatViewFirst = mChatViewLast - tMaxChat;
            if (mChatViewFirst < 0)
                mChatViewFirst = 0;
        }
    }
    else
    {
        mIsLastChatAction = 1;
        mIsLastFrameAction = mApp->hPresentElapsedSeconds;
    }
}

void BASICUI::Insert1(int tMessageID, D3DCOLOR tDrawColor)
{
    if (tDrawColor == -1)
    {
        Insert1(mMESSAGE->Return(tMessageID), mFONTCOLOR->mSystemColor[0]);
    }
    else
    {
        Insert1(mMESSAGE->Return(tMessageID), tDrawColor);
    }
}

//void BASICUI::Insert1( D3DCOLOR tDrawColor, char* fmt, ... )
//{
//	va_list args;
//	va_start( args, fmt );
//	vsprintf( gString, fmt, args );
//	va_end( args );
//	Insert1( gString, tDrawColor );
//}

//void BASICUI::Insert1( char *fmt )
//{
//	va_list args;
//	va_start( args, fmt );
//	vsprintf( gString, fmt, args );
//	va_end( args );
//	Insert1( fmt, mFONTCOLOR->mSystemColor[0] );
//}

int BASICUI::GetHotKeyIndex1(int mX, int mY, int hIndex)
{
    int i;

    if (mMAIN->mMainMode != 6 || mMAIN->mSubMode != 4)
        return -1;
    if (mMYINFO->mScreenXSize > 1024)
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2422]);
        uY = mMYINFO->mScreenYSize - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2422]);
    }
    else
    {
        uX = 391;
        uY = 728;
    }
    for (i = 0; i < 14 && (mX < uX + 30 * i + 24 || mX > uX + 30 * i + 49 || mY < uY + 7 || mY > uY + 32); ++i)
        ;
    if (i == 14)
        return -1;
    if (i == hIndex)
        return -1;
    if (mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][i][0] <= 0)
        return -1;
    return i;
}

int BASICUI::GetHotKeyIndex2(int mX, int mY, int hIndex)
{
    int i;

    if (mMAIN->mMainMode != 6 || mMAIN->mSubMode != 4)
        return -1;
    if (mMYINFO->mScreenXSize > 1024)
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2422]);
        uY = mMYINFO->mScreenYSize - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2422]);
    }
    else
    {
        uX = 391;
        uY = 728;
    }
    for (i = 0; i < 14 && (mX < uX + 30 * i + 24 || mX > uX + 30 * i + 49 || mY < uY + 7 || mY > uY + 32); ++i)
        ;
    if (i == 14)
        return -1;
    if (i == hIndex)
        return -1;
    if (mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][i][0] >= 1)
        return -1;
    return i;
}

int BASICUI::PutHotKey1(int mX, int mY, int iIndex, int iCount, int hIndex)
{
    int v6;

    v6 = GetHotKeyIndex1(mX, mY, hIndex);
    if (v6 == -1)
        return GetHotKeyIndex2(mX, mY, hIndex);
    if (mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][v6][2] == 3 && mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][v6][0] == iIndex && iCount + mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][v6][1] <= MAX_ITEM_DUPLICATION_NUM)
        return v6;
    return -1;
}

#pragma endregion BASICUI
