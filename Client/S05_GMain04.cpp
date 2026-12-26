#include "H01_Platform.h"
#include "H02_GNetwork.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#include "Protocol/LOGIN.h"
#include "Protocol/CLIENT.h"

#include "CIMGUI.h"
extern int cimgui_GetTribe();

#define FAST_SC4    1

float dTime4 = 0.0f;

#define USE_CHANGE_AVATAR_NAME

//#define CHAR_DEL_POS_X  (sX)
//#define CHAR_DEL_POS_Y  (sY+74)
#define CHAR_DEL_POS_X  (10)
#define CHAR_DEL_POS_Y  (mMYINFO->mScreenYSize-50)

void DrawGift( int mX, int mY )
{
    int i, sX, sY;
    int v134, v140, v141;
    ITEM_INFO* v130;
    char tString[100] = {0};
    
    int vX = mMYINFO->mScreenXSize / 2;
    int vY = mMYINFO->mScreenYSize / 2;

    sX = mMYINFO->mScreenXSize - 140;
    sY = mMYINFO->mScreenYSize - 301;
    if ( mMAIN->mSelectType == 1 && mMAIN->mWorldIndex != 60 || mMAIN->mMainMode == 6 && mMAIN->mSubMode == 4 )
    {
        if (mMAIN->bIsClick[4])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1927], sX, sY + 148);
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1925], sX, sY + 148, mX, mY))
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1926], sX, sY + 148);
        else
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1925], sX, sY + 148);
    }

    if (mMAIN->mWorldIndex == 40 && mMAIN->mSelectState || mMAIN->mMainMode == 6 && mMAIN->mSubMode == 4 )
    {
        sX = vX - (GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3448]) / 2);
        sY = vY - (GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3448]) / 2);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3448], sX, sY);
        if (mMAIN->bIsClick[83])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1884], sX + 64, sY + 357);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1883], sX + 64, sY + 357, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1883], sX + 64, sY + 357);
        }
        if (mMAIN->bIsClick[84])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1886], sX + 284, sY + 357);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1885], sX + 284, sY + 357, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1885], sX + 284, sY + 357);
        }
    }
    if (mMAIN->mGiftType && mMAIN->mGiftType == 1 || mMAIN->mMainMode == 6 && mMAIN->mSubMode == 4 )
    {
        sX = vX - (GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3169]) / 2);
        sY = vY - (GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3169]) / 2);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3169], sX, sY);
        for (i = 0; i < 10; ++i)
        {
            if (mMYINFO->mGiftItem[i][0] >= 1)
            {
                v134 = sX + 55 * (i % 5) + 19;
                v141 = sY + 55 * (i / 5) + 41;
                v130 = mITEM->Search(mMYINFO->mGiftItem[i][0]);
                if (v130)
                {
                    v140 = v130->iDataNumber2D - 1;
                    Img2::Display(v140, v134, v141);
                    
                    
                    #ifdef GIFT_V2
                    if ( v130->iSort == 2 || v130->iSort == 99)
                    {
                        sprintf(tString, "%d", mMYINFO->mGiftItem[i][1]);
                        mUTIL->DrawFont2D(tString, v134 + 20, v141 + 35, 1 );
                    }
                    #endif

                    if (i == mMAIN->mWantGiftIndex)
                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2792], v134, v141);
                }
            }
        }
        if (mMAIN->bIsClick[83])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3171], sX + 158, sY + 165);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3170], sX + 158, sY + 165, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3170], sX + 158, sY + 165);
        }
        if (mMAIN->bIsClick[84])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2790], sX + 229, sY + 165);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2789], sX + 229, sY + 165, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2789], sX + 229, sY + 165);
        }
        for (i = 0; i < 10; ++i)
        {
            if (mMYINFO->mGiftItem[i][0] >= 1)
            {
                v134 = sX + 55 * (i % 5) + 19;
                v141 = sY + 55 * (i / 5) + 41;
                if (mX > v134 && mX < v134 + 55 && mY > v141 && mY < v141 + 55)
                {
                    #ifndef GIFT_V2
                    int v2 = mMYINFO->mGiftItem[i][1];
                    #else
                    int v2 = mMYINFO->mGiftItem[i][2];
                    #endif
                    //int v1 = mMYINFO->mGiftItem[i][1];
                    int v1 = 0;

                    mINVENUI->IsFindItem(mX, mY, mMYINFO->mGiftItem[i][0], v1, v2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                    break;
                }
            }
        }
    }
}

typedef enum SELECT_CREATE {
    SELECTION,
    CREATION
};

void MAIN::Logic4(float dTime)
{
    int rPort;
    char tIP[16];
    char tVirtualIP[16];
    int i;
    int v25;
    int tResult;
    float tMaxFrame;

    if ( mSubMode == 0 )
    {
        #ifndef FAST_SC4
        if (++mTicks >= 30)
        #endif
        {
            mGXD->mCameraEye = D3DXVECTOR3(0.0f, 5.0f, -35.0f);
            mGXD->mCameraLook = D3DXVECTOR3(0.0f, 10.0f, 0.0f);
            TW2AddIn::mGXD->mCameraEye = mGXD->mCameraEye;
            TW2AddIn::mGXD->mCameraLook = mGXD->mCameraLook;
            mPOINTER->Set(0);
            mEDITBOX->Set(0);
            for (i = 0; i < 150; ++i)
                bIsClick[i] = 0;
            if (mMYINFO->mSecondLoginSort)
            {
                mSecondPasswordState = 1;
                mSelectState = 0;
                if (!strcmp(mMYINFO->uMousePassword, aEmptyChar))
                    mSecondPasswordType = 1;
                else
                    mSecondPasswordType = 2;
                mSecondPasswordInputIndex = 0;
                mInputNum[0] = 0;
                mInputNum[1] = 0;
                mInputNum[2] = 0;
                strcpy(aInputText[0], aEmptyChar);
                strcpy(aInputText[1], aEmptyChar);
                strcpy(aInputText[2], aEmptyChar);
                for (i = 0; i < 10; ++i)
                    mSecondPasswordImage[i] = -1;
                for (i = 0; i < 10; ++i)
                {
                    do
                        v25 = rand() % 10;
                    while (mSecondPasswordImage[v25] != -1);
                    mSecondPasswordImage[v25] = i;
                }
                mSecondLoginTryNum = 0;
            }
            else
            {
                mSecondPasswordState = 0;
                for (i = 0; i < MAX_USER_AVATAR_NUM && !strcmp(mMYINFO->mSelectAvt[i].aName, aEmptyChar); ++i)
                    ;
                if (i >= MAX_USER_AVATAR_NUM)
                    mSelectState = 1;
            }
            mGiftType = 0;
            if (mMYINFO->mServerType)
            {
                if (mWorldIndex == 40)
                    unk101[0] = 1;
                else
                    unk101[0] = 7;
            }
            else
            {
                if (mWorldIndex == 40)
                    unk101[0] = 3;
                else
                    unk101[0] = 5;
            }
            unk101[1] = 1;
            unk101[2] = 5;
            unk101[3] = 6;
            unk101[4] = 4;
            unk101[5] = 5;
            unk101[6] = 6;
            unk101[7] = 7;
            unk101[8] = 8;
            unk101[9] = 9;

            bTransferState = 0;
            mTransferIndex = -1;
            unk1d = 0;
            bOpenWebStorageState = 0;
            uCurrentGiftPage = 0;
            uMaxGiftPage = -1;
            bResetInputSecondPassword = 0;
            unk6 = 0;
            mSelectBG = 2383 + (rand() % 3);
            mSelectType = 1;
            mSelectAvtIndex = -1;
            unka1b = 0;
            unka1c = 0;
            mPlayOnlineSort = -1;
            int tLevel1, tLevel2;
            for (i = 0; i < 3; ++i)
            {
                if (strcmp(mMYINFO->mSelectAvt[i].aName, aEmptyChar))
                {
                    tLevel1 = mMYINFO->mSelectAvt[i].aLevel1 + mMYINFO->mSelectAvt[i].aLevel2 + mMYINFO->mSelectAvt[i].aRebirthNum;
                    if (mSelectAvtIndex == -1)
                    {
                        mSelectAvtIndex = i;
                        continue;
                    }
                    tLevel2 = mMYINFO->mSelectAvt[mSelectAvtIndex].aLevel1 + mMYINFO->mSelectAvt[mSelectAvtIndex].aLevel2 + mMYINFO->mSelectAvt[mSelectAvtIndex].aRebirthNum;
                    if (tLevel1 > tLevel2)
                    {
                        mSelectAvtIndex = i;
                    }
                }
            }
            mActType = 0;
            mActSort = 1;
            mActFrame = 0.0f;
            mActCoord[0] = 0.0f;
            mActCoord[1] = 0.0f;
            mActCoord[2] = 0.0f;
            mActAngle[0] = 0.0f;
            mActAngle[1] = 0.0f;
            mActAngle[2] = 0.0f;
            mSubMode = 1;
            mTicks = 0;
        }
        return;
    }

    if (mActSort == 4)
    {
        goto START_GAME;
    }
    if (mSubMode != 1)
        return;

    if (++mTicks % (30 * mApp->hFrameStage) || (TW_CLIENT_OK_FOR_LOGIN_SEND(&tResult), tResult != 101))
    {
        if (mSelectType == 1)
        {
            if (mSelectAvtIndex != -1)
            {
                tMaxFrame = (float)mGDATA->ReturnCharacterMotionFrameNum(mMYINFO->mSelectAvt[mSelectAvtIndex].aPreviousTribe, mMYINFO->mSelectAvt[mSelectAvtIndex].aGender, mActType, mActSort, 1, 0, 0, 1, 0);
                if (mActSort == 1)
                {
                    mActFrame = dTime * 30.0f + mActFrame;
                    if (mActFrame >= tMaxFrame)
                        mActFrame = mActFrame - tMaxFrame;
                }
                else if (mActSort == 3)
                {
                    mActFrame = dTime * 30.0f + mActFrame;
                    if (mActFrame >= tMaxFrame)
                    {
                        mActFrame = tMaxFrame - 1.0f;
                        if (mMYINFO->mMoveZoneState)
                        {
                            mActType = 0;
                            mActSort = 1;
                            mActFrame = 0.0f;
                            return;
                        }

                        START_GAME:
                        CopyMemory(&mMYINFO->mUseAvatar, &mMYINFO->mSelectAvt[mSelectAvtIndex], sizeof(AVATAR_INFO));
                        mMYINFO->mMoveZoneState = 1;
                        mMYINFO->mMoveZoneSort = 1;
                        mMYINFO->mMoveZoneValue = 0;
                        mMYINFO->mPreviousZoneNumber = 0;
                        mMYINFO->mPresentZoneNumber = 0;
                        extern int mEnterZone;
                        mEnterZone = 0;
                        mMYINFO->mNextZoneNumber = mMYINFO->mSelectAvt[mSelectAvtIndex].aLogoutInfo[0];
                        memset(&mMYINFO->mAction, 0, sizeof(mMYINFO->mAction));
                        mMYINFO->mAction.aType = 0;
                        mMYINFO->mAction.aSort = 0;
                        mMYINFO->mAction.aFrame = 0.0f;
                        mMYINFO->mAction.aLocation[0] = (float)mMYINFO->mSelectAvt[mSelectAvtIndex].aLogoutInfo[1];
                        mMYINFO->mAction.aLocation[1] = (float)mMYINFO->mSelectAvt[mSelectAvtIndex].aLogoutInfo[2];
                        mMYINFO->mAction.aLocation[2] = (float)mMYINFO->mSelectAvt[mSelectAvtIndex].aLogoutInfo[3];
                        mMYINFO->mAction.aFront = float(rand() % 360);
                        mMYINFO->mAction.aTargetFront = mMYINFO->mAction.aFront;
                        mMYINFO->mAction.aPetLocation[0] = (float)mMYINFO->mSelectAvt[mSelectAvtIndex].aLogoutInfo[1];
                        mMYINFO->mAction.aPetLocation[1] = (float)mMYINFO->mSelectAvt[mSelectAvtIndex].aLogoutInfo[2];
                        mMYINFO->mAction.aPetLocation[2] = (float)mMYINFO->mSelectAvt[mSelectAvtIndex].aLogoutInfo[3];
                        mMYINFO->mAction.aPetFront = float(rand() % 360);
                        int zNum = mMYINFO->mNextZoneNumber;
                        TW_DEMAND_ZONE_SERVER_INFO_1(mSelectAvtIndex, tVirtualIP, &rPort, &zNum, &tResult);
                        switch (tResult)
                        {
                        case 0:
                            mUTIL->GetRealIPFromVirtualIP(tVirtualIP, tIP);
                            mNETWORK->CONNECT_2(tIP, rPort, &tResult);
                            switch (tResult)
                            {
                            case 0:
                                mMainMode = 5;
                                mSubMode = 0;
                                mTicks = 0;
                                break;
                            case 1:
                                mMBOXUI->Set(2, mMESSAGE->Return(59), aEmptyChar);
                                mSubMode = 2;
                                mTicks = 0;
                                break;
                            case 2:
                                mMBOXUI->Set(2, mMESSAGE->Return(60), aEmptyChar);
                                mSubMode = 2;
                                mTicks = 0;
                                break;
                            case 3:
                                mMBOXUI->Set(1, mMESSAGE->Return(61), aEmptyChar);
                                TW_FAIL_MOVE_ZONE_1_SEND(&tResult);
                                if (tResult)
                                {
                                    if (tResult == 101)
                                        goto LABEL_89;
                                }
                                else
                                {
                                    mMYINFO->mMoveZoneState = 0;
                                    mActType = 0;
                                    mActSort = 1;
                                    mActFrame = 0.0f;
                                }
                                break;
                            case 4:
                                mMBOXUI->Set(1, mMESSAGE->Return(62), aEmptyChar);
                                TW_FAIL_MOVE_ZONE_1_SEND(&tResult);
                                if (tResult)
                                {
                                    if (tResult == 101)
                                        goto LABEL_89;
                                }
                                else
                                {
                                    mMYINFO->mMoveZoneState = 0;
                                    mActType = 0;
                                    mActSort = 1;
                                    mActFrame = 0.0f;
                                }
                                return;
                            case 5:
                                mMBOXUI->Set(1, mMESSAGE->Return(63), aEmptyChar);
                                TW_FAIL_MOVE_ZONE_1_SEND(&tResult);
                                if (tResult)
                                {
                                    if (tResult == 101)
                                    {
                                    LABEL_89:
                                        mMBOXUI->Set(2, mMESSAGE->Return(20), aEmptyChar);
                                        mSubMode = 2;
                                        mTicks = 0;
                                    }
                                }
                                else
                                {
                                    mMYINFO->mMoveZoneState = 0;
                                    mActType = 0;
                                    mActSort = 1;
                                    mActFrame = 0.0f;
                                }
                                return;
                            case 6:
                                mMBOXUI->Set(2, mMESSAGE->Return(64), aEmptyChar);
                                mSubMode = 2;
                                mTicks = 0;
                                break;
                            case 7:
                                mMBOXUI->Set(2, mMESSAGE->Return(65), aEmptyChar);
                                mSubMode = 2;
                                mTicks = 0;
                                break;
                            }
                            return;
                        case 1:
                            //mMBOXUI->Set(1, mMESSAGE->Return(55), aEmptyChar);
                            mMBOXUI->Set(1, mZONENAME->Return(mMYINFO->mNextZoneNumber), "Zone is not open");
                            mMYINFO->mMoveZoneState = 0;
                            mActType = 0;
                            mActSort = 1;
                            mActFrame = 0.0f;
                            return;
                        case 2:
                            mMBOXUI->Set(2, mMESSAGE->Return(1347), aEmptyChar);
                            mSubMode = 2;
                            mTicks = 0;
                            return;
                        case 3:
                            mMBOXUI->Set(2, mMESSAGE->Return(1348), aEmptyChar);
                            mSubMode = 2;
                            mTicks = 0;
                            return;
                        case 4:
                            mMBOXUI->Set(2, mMESSAGE->Return(229), aEmptyChar);
                            mSubMode = 2;
                            mTicks = 0;
                            return;
                        case 101:
                            mMBOXUI->Set(2, mMESSAGE->Return(56), aEmptyChar);
                            mSubMode = 2;
                            mTicks = 0;
                            return;
                        case 102:
                            mMBOXUI->Set(2, mMESSAGE->Return(57), aEmptyChar);
                            mSubMode = 2;
                            mTicks = 0;
                            return;
                        }
                        return;
                    }
                }
            }
        }
        else if (mSelectType == 2)
        {
            tMaxFrame = (float)mGDATA->ReturnCharacterMotionFrameNum(mMYINFO->mCreateAvatar.aTribe, mMYINFO->mCreateAvatar.aGender, mActType, mActSort, 1, 0, 0, 1, 0);
            mActFrame = dTime * 30.0f + mActFrame;
            if (mActFrame >= tMaxFrame)
                mActFrame = mActFrame - tMaxFrame;
            if (bIsClick[12])
                mActAngle[1] = mActAngle[1] + 3.0f;
            if (bIsClick[13])
                mActAngle[1] = mActAngle[1] - 3.0f;
        }
    }
    else
    {
        mMBOXUI->Set(2, mMESSAGE->Return(20), aEmptyChar);
        mSubMode = 2;
        mTicks = 0;
    }
}

void MAIN::Draw4(float dTime)
{
    int sXX, sYY;
    float tScaleY;
    float tScaleX;
    int tGiftIndex;
    LONG mX, mY;
    ITEM_INFO* v131;
    char tString[1000];
    int i;
    POINT tPoint;
    int tImgIndex;
    int sX, sY;

    //static PostProcessing pp;
    //if (TW2AddIn::mGXD->m_bNeedReset)
    //    pp.Release();

    if( !ReadyForDrawing() )
        return;

    mGXD->BeginForDrawing(0);
    TW2AddIn::mGXD->mPerspectiveMatrix = mGXD->mPerspectiveMatrix;
    TW2AddIn::mGXD->mViewMatrix = mGXD->mViewMatrix;
    TW2AddIn::mGXD->mWorldMatrix = mGXD->mWorldMatrix;
    TW2AddIn::mGXD->mCameraEye = mGXD->mCameraEye;
    TW2AddIn::mGXD->mCameraLook = mGXD->mCameraLook;
    TW2AddIn::mGXD->mCameraForward = mGXD->mCameraForward;
    TW2AddIn::mGXD->SetDefaultTextureSamplerState();
    mGXD->mGraphicDevice->Clear(0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL, 0, 1.0f, 0);
    mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
    mGXD->mGraphicDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
    mGXD->mGraphicDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    if (TW2AddIn::mGXD->mPresentShaderProgramNumber)
    {
        TW2AddIn::mGXD->mPresentShaderProgramNumber = 0;
        TW2AddIn::mGXD->mGraphicDevice->SetVertexShader(0);
        TW2AddIn::mGXD->mGraphicDevice->SetPixelShader(0);
    }
    TW2AddIn::mGXD->mLight.Type = D3DLIGHT_DIRECTIONAL;
    TW2AddIn::mGXD->mLight.Diffuse.r = 0.80000001f;
    TW2AddIn::mGXD->mLight.Diffuse.g = 0.80000001f;
    TW2AddIn::mGXD->mLight.Diffuse.b = 0.80000001f;
    TW2AddIn::mGXD->mLight.Diffuse.a = 1.0f;
    TW2AddIn::mGXD->mLight.Specular.r = 0.0f;
    TW2AddIn::mGXD->mLight.Specular.g = 0.0f;
    TW2AddIn::mGXD->mLight.Specular.b = 0.0f;
    TW2AddIn::mGXD->mLight.Specular.a = 1.0f;
    TW2AddIn::mGXD->mLight.Ambient.r = 0.80000001f;
    TW2AddIn::mGXD->mLight.Ambient.g = 0.80000001f;
    TW2AddIn::mGXD->mLight.Ambient.b = 0.80000001f;
    TW2AddIn::mGXD->mLight.Ambient.a = 1.0f;
    TW2AddIn::mGXD->mLight.Position.x = 0.0f;
    TW2AddIn::mGXD->mLight.Position.y = 0.0f;
    TW2AddIn::mGXD->mLight.Position.z = 0.0f;
    TW2AddIn::mGXD->mLight.Direction.x = -1.0f;
    TW2AddIn::mGXD->mLight.Direction.y = -1.0f;
    TW2AddIn::mGXD->mLight.Direction.z = -1.0f;
    D3DXVec3Normalize((D3DXVECTOR3*)&TW2AddIn::mGXD->mLight.Direction, (D3DXVECTOR3*)&TW2AddIn::mGXD->mLight.Direction);
    TW2AddIn::mGXD->mLight.Range = 0.0f;
    TW2AddIn::mGXD->mLight.Falloff = 0.0f;
    TW2AddIn::mGXD->mLight.Attenuation0 = 0.0f;
    TW2AddIn::mGXD->mLight.Attenuation1 = 0.0f;
    TW2AddIn::mGXD->mLight.Attenuation2 = 0.0f;
    TW2AddIn::mGXD->mLight.Theta = 0.0f;
    TW2AddIn::mGXD->mLight.Phi = 0.0f;
    TW2AddIn::mGXD->mGraphicDevice->SetLight(0, &TW2AddIn::mGXD->mLight);
    mGXD->BeginFor2D();
    if (!mSubMode)
    {
        mGXD->EndFor2D();
        CIMGUI::End();
        mGXD->EndForDrawing();
        return;
    }

    tScaleY = (float)mMYINFO->mScreenYSize / mMYINFO->mScreenYPosSize;
    tScaleX = (float)mMYINFO->mScreenXSize / mMYINFO->mScreenXPosSize;
    GIMAGE2D::Display2(&mGDATA->mUI_MAIN[mSelectBG], 0, 0, tScaleX, tScaleY);
    mGXD->EndFor2D();

    dTime4 = dTime;
    //add for 2.8 cape - in web store
    if (mSelectAvtIndex == -1)
    {
        mMYINFO->mUseAvatar.aPreviousTribe = 0;
    }
    //
    if (mSelectType == 1)
    {
        if (mSelectAvtIndex != -1)
        {
            DrawAvatarInfo(1, 0, &mMYINFO->mSelectAvt[mSelectAvtIndex], mActType, mActSort, mActFrame, mActCoord, mActAngle);
            DrawAvatarInfo(2, 0, &mMYINFO->mSelectAvt[mSelectAvtIndex], mActType, mActSort, mActFrame, mActCoord, mActAngle);
        }
    }
    else if (mSelectType == 2)
    {
        DrawAvatarInfo(1, 1, &mMYINFO->mCreateAvatar, mActType, mActSort, mActFrame, mActCoord, mActAngle);
        DrawAvatarInfo(2, 1, &mMYINFO->mCreateAvatar, mActType, mActSort, mActFrame, mActCoord, mActAngle);
    }

    //pp.Create( mGXD->mGraphicDevice, "VignetteEffect", "VignetteEffect.fx" );
    //pp.Begin();
    //pp.End(mMYINFO->mScreenXSize, mMYINFO->mScreenYSize);

    mGXD->BeginFor2D();
    GetCursorPos(&tPoint);
    ScreenToClient(mApp->hMainWindow, &tPoint);
    mX = tPoint.x;
    mY = tPoint.y;
    if (mSelectType == 1)
    {
        sX = mMYINFO->mScreenXSize - 194;
        sY = 19;
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2012], mMYINFO->mScreenXSize - 194, 19);
        for (i = 0; i < MAX_USER_AVATAR_NUM; ++i)
        {
            if (strcmp(mMYINFO->mSelectAvt[i].aName, aEmptyChar))
            {
                if (mMYINFO->mSelectAvt[i].aLevel2 >= 1)
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2729], sX, sY + 44 * i + 34);
                }
                else if (mMYINFO->mSelectAvt[i].aLevel1 >= 113)
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2018], sX, sY + 44 * i + 34);
                }
                else
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2013], sX, sY + 44 * i + 34);
                }
                if (i == mSelectAvtIndex)
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[1657], sX + 25, sY + 44 * i + 50);
                if (mMYINFO->mSelectAvt[i].aLevel2 >= 1)
                {
                    sprintf(tString, "%d", mMYINFO->mSelectAvt[i].aLevel2);
                }
                else if (mMYINFO->mSelectAvt[i].aLevel1 >= 113)
                {
                    sprintf(tString, "%d", mMYINFO->mSelectAvt[i].aLevel1 - 112);
                }
                else
                {
                    sprintf(tString, "%d", mMYINFO->mSelectAvt[i].aLevel1);
                }
                sYY = sY + 44 * i + 51;
                sXX = sX + 54;
                mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sYY, 1);
                strcpy(tString, mMYINFO->mSelectAvt[i].aName);
                sXX = sX + 118;
                mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sYY, 1);
            }
        }
        if (mSelectAvtIndex != -1)
        {
            sX = 15;
            sY = 19;
            if (mMYINFO->mSelectAvt[mSelectAvtIndex].aLevel2 >= 1)
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2727], sX, sY);
            }
            else if (mMYINFO->mSelectAvt[mSelectAvtIndex].aLevel1 >= 113)
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1044], sX, sY);
            }
            else
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[15], sX, sY);
            }
            strcpy(tString, mMYINFO->mSelectAvt[mSelectAvtIndex].aName);
            sXX = sX + 119;
            sYY = sY + 32;
            mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sYY, 1);
            if (mMYINFO->mSelectAvt[mSelectAvtIndex].aLevel2 >= 1)
            {
                sprintf(tString, "%d", mMYINFO->mSelectAvt[mSelectAvtIndex].aLevel2);
            }
            else if (mMYINFO->mSelectAvt[mSelectAvtIndex].aLevel1 >= 113)
            {
                sprintf(tString, "%d", mMYINFO->mSelectAvt[mSelectAvtIndex].aLevel1 - 112);
            }
            else
            {
                sprintf(tString, "%d", mMYINFO->mSelectAvt[mSelectAvtIndex].aLevel1);
            }

            sXX = sX + 117;
            mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sY + 53, 1);
            sprintf(tString, "%d", mMYINFO->mSelectAvt[mSelectAvtIndex].aKillOtherTribe);
            mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sY + 72, 1);
            sprintf(tString, "%d", mMYINFO->mSelectAvt[mSelectAvtIndex].aLogoutInfo[4]);
            mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sY + 91, 1);
            sprintf(tString, "%d", mMYINFO->mSelectAvt[mSelectAvtIndex].aLogoutInfo[5]);
            mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sY + 110, 1);
            sprintf(tString, "%d", mMYINFO->mSelectAvt[mSelectAvtIndex].aSkillPoint);
            mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sY + 129, 1);
            strcpy(tString, mMYINFO->mSelectAvt[mSelectAvtIndex].aGuildName);
            mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sY + 148, 1);
            sprintf(tString, "%d", mMYINFO->mSelectAvt[mSelectAvtIndex].aEatLifePotion);
            mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sY + 167, 1);
            sprintf(tString, "%d", mMYINFO->mSelectAvt[mSelectAvtIndex].aEatManaPotion);
            mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sY + 186, 1);
            sprintf(tString, "%d", mMYINFO->mSelectAvt[mSelectAvtIndex].aEatStrPotion);
            mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sY + 205, 1);
            sprintf(tString, "%d", mMYINFO->mSelectAvt[mSelectAvtIndex].aEatDexPotion);
            mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sY + 224, 1);
            sprintf(tString, "%d", mMYINFO->mSelectAvt[mSelectAvtIndex].aEatElePotion / 1000);
            mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sY + 243, 1);
            sprintf(tString, "%d", mMYINFO->mSelectAvt[mSelectAvtIndex].aEatElePotion % 1000);
            mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sY + 262, 1);
        }
        sX = mMYINFO->mScreenXSize - 140;
        sY = mMYINFO->mScreenYSize - 301;
        if (bIsClick[0])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[18], sX, sY);
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[16], sX, sY, mX, mY))
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[17], sX, sY);
        else
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[16], sX, sY);
        if (mWorldIndex != 60 && mWorldIndex != 50)
        {
            if (bIsClick[1])
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[21], sX, sY + 37);
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[19], sX, sY + 37, mX, mY))
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[20], sX, sY + 37);
            else
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[19], sX, sY + 37);
        }
        if (mWorldIndex != 60)
        {
            if (bIsClick[2])
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[24], CHAR_DEL_POS_X, CHAR_DEL_POS_Y);
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[22], CHAR_DEL_POS_X, CHAR_DEL_POS_Y, mX, mY))
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[23], CHAR_DEL_POS_X, CHAR_DEL_POS_Y);
            else
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[22], CHAR_DEL_POS_X, CHAR_DEL_POS_Y);
        }
        #ifdef USE_CHANGE_AVATAR_NAME
        if (mWorldIndex != 60)
        {
            if (bIsClick[3])
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1814], sX, sY + 111);
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1812], sX, sY + 111, mX, mY))
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1813], sX, sY + 111);
            else
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1812], sX, sY + 111);
        }
        #endif
        if (mWorldIndex != 60)
        {
            if (bIsClick[4])
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1927], sX, sY + 148);
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1925], sX, sY + 148, mX, mY))
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1926], sX, sY + 148);
            else
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1925], sX, sY + 148);
        }
        if (bIsClick[5])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[965], sX, sY + 185);
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[963], sX, sY + 185, mX, mY))
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[964], sX, sY + 185);
        else
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[963], sX, sY + 185);
        if (bIsClick[6])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[27], sX, sY + 222);
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[25], sX, sY + 222, mX, mY))
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[26], sX, sY + 222);
        else
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[25], sX, sY + 222);
        if (mWorldIndex == 50 || mWorldIndex == 40)
        {
            if (bIsClick[7])
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3088], sX, sY - 37);
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3086], sX, sY - 37, mX, mY))
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3087], sX, sY - 37);
            else
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3086], sX, sY - 37);
        }
        if (mWorldIndex == 40)
        {
            if (bIsClick[9])
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3194], 15, 404);
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3192], 15, 404, mX, mY))
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3193], 15, 404);
            else
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3192], 15, 404);
        }
        if (bIsClick[85])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[4118], 15, 368);
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4116], 15, 368, mX, mY))
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[4117], 15, 368);
        else
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[4116], 15, 368);
    }
    else if (mSelectType == 2)
    {
        sX = mMYINFO->mScreenXSize - 335;
        sY = 73;
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[40], mMYINFO->mScreenXSize - 335, 73);
        mEDITBOX->GetStringA(3, tString, sizeof(tString));
        mUTIL->DrawFont2D(tString, sX + 127, 126, 1);
        if (mEDITBOX->mDataIndex == 3)
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], sX + mUTIL->ReturnStringLength(tString) + 128, sY + 53);
        }
        if (mMYINFO->mCreateAvatar.aPreviousTribe == 1)
            strcpy(tString, mMESSAGE->Return(24));
        else if (mMYINFO->mCreateAvatar.aPreviousTribe == 2)
            strcpy(tString, mMESSAGE->Return(25));
        else
            strcpy(tString, mMESSAGE->Return(23));
        sXX = sX + 163;
        mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sY + 79, 1);
        strcpy(tString, mMYINFO->mCreateAvatar.aGender == 0 ? mMESSAGE->Return(26) : mMESSAGE->Return(27));
        mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sY + 103, 1);
        sprintf(tString, "%c %s", mMYINFO->mCreateAvatar.aHeadType + 65, mMESSAGE->Return(28));
        mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sY + 127, 1);
        sprintf(tString, "%c %s", mMYINFO->mCreateAvatar.aFaceType + 65, mMESSAGE->Return(28));
        mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sY + 151, 1);

        switch (mMYINFO->mCreateAvatar.aPreviousTribe)
        {
        case 0:
        case 1:
        case 2:
            if (mCreateWeaponType >= 0 && mCreateWeaponType <= 2)
            {
                int msId = 29 + (mMYINFO->mCreateAvatar.aPreviousTribe * 3) + mCreateWeaponType;//29 30 31, 32 33 34, 35 36 37
                strcpy(tString, mMESSAGE->Return(msId));
            }
            break;
        }
        //if (mMYINFO->mCreateAvatar.aTribe == 0)
        //{
        //    if ( mCreateWeaponType >= 0 && mCreateWeaponType <= 2 )
        //    {
        //        strcpy( tString, mMESSAGE->Return(29 + mCreateWeaponType) );
        //    }
        //}
        //else if (mMYINFO->mCreateAvatar.aTribe == 1)
        //{
        //    if ( mCreateWeaponType >= 0 && mCreateWeaponType <= 2 )
        //    {
        //        strcpy( tString, mMESSAGE->Return(32+mCreateWeaponType) );
        //    }
        //}
        //else if (mMYINFO->mCreateAvatar.aTribe == 2)
        //{
        //    if ( mCreateWeaponType >= 0 && mCreateWeaponType <= 2 )
        //    {
        //        strcpy( tString, mMESSAGE->Return(35+mCreateWeaponType) );
        //    }
        //}
        sXX = sX + 163;
        mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sY + 175, 1);
        if (bIsClick[0])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[41], sX + 115, sY + 78);
        if (bIsClick[1])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[42], sX + 196, sY + 78);//
        if (bIsClick[2])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[41], sX + 115, sY + 102);
        if (bIsClick[3])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[42], sX + 196, sY + 102);
        if (bIsClick[4])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[41], sX + 115, sY + 126);
        if (bIsClick[5])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[42], sX + 196, sY + 126);
        if (bIsClick[6])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[41], sX + 115, sY + 150);
        if (bIsClick[7])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[42], sX + 196, sY + 150);
        if (bIsClick[8])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[41], sX + 115, sY + 174);
        if (bIsClick[9])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[42], sX + 196, sY + 174);
        if (bIsClick[10])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[10], sX + 47, sY + 203);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], sX + 47, sY + 203, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[9], sX + 47, sY + 203);
        }
        if (bIsClick[11])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[13], sX + 149, sY + 203);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], sX + 149, sY + 203, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[12], sX + 149, sY + 203);
        }
        mMYINFO->AdjustScreenCoord(44, 390, 628, &sX, &sY);
        if (bIsClick[12])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[45], sX, sY);
        else
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[44], sX, sY);
        mMYINFO->AdjustScreenCoord(46, 557, 628, &sX, &sY);
        if (bIsClick[13])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[47], sX, sY);
        else
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[46], sX, sY);
    }
    if (mSecondPasswordState)
    {
        switch (mSecondPasswordType)
        {
        case 1:
            sXX = mMYINFO->mScreenXSize / 2;
            sX = sXX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2387]) / 2;
            sYY = mMYINFO->mScreenYSize / 2;
            sY = sYY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2387]) / 2;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2387], sX, sY);
            for (i = 0; i < mInputNum[0]; ++i)
                tString[i] = 42;
            tString[i] = 0;
            mUTIL->DrawFont2D(tString, sX + 123, sY + 143, 3);
            if (!mSecondPasswordInputIndex)
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], sX + mUTIL->ReturnStringLength(tString) + 124, sY + 143);
            }
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2597], sX + 176, sY + 141, mX, mY))
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2597], sX + 176, sY + 141);
            for (i = 0; i < mInputNum[1]; ++i)
                tString[i] = 42;
            tString[i] = 0;
            mUTIL->DrawFont2D(tString, sX + 123, sY + 163, 3);
            if (mSecondPasswordInputIndex == 1)
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], sX + mUTIL->ReturnStringLength(tString) + 124, sY + 163);
            }
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2597], sX + 176, sY + 161, mX, mY))
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2597], sX + 176, sY + 161);
            for (i = 0; i < 10; ++i)
            {
                tImgIndex = 3 * mSecondPasswordImage[i] + 2035;
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[tImgIndex], sX + 38 * (i % 5) + 43, sY + 39 * (i / 5) + 210, mX, mY))
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgIndex + 1], sX + 38 * (i % 5) + 43, sY + 39 * (i / 5) + 210);
                else
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgIndex], sX + 38 * (i % 5) + 43, sY + 39 * (i / 5) + 210);
            }
            if (bIsClick[51])
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2390], sX + 158, sY + 299);
            if (bIsClick[52])
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2391], sX + 212, sY + 299);
            break;
        case 2:
            sXX = mMYINFO->mScreenXSize / 2;
            sX = sXX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2388]) / 2;
            sYY = mMYINFO->mScreenYSize / 2;
            sY = sYY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2388]) / 2;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2388], sX, sY);
            for (i = 0; i < mInputNum[0]; ++i)
                tString[i] = 42;
            tString[i] = 0;
            mUTIL->DrawFont2D(tString, sX + 123, sY + 143, 3);
            if (!mSecondPasswordInputIndex)
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], sX + mUTIL->ReturnStringLength(tString) + 124, sY + 143);
            }
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2597], sX + 176, sY + 141, mX, mY))
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2597], sX + 176, sY + 141);
            for (i = 0; i < 10; ++i)
            {
                tImgIndex = 3 * mSecondPasswordImage[i] + 2035;
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[tImgIndex], sX + 38 * (i % 5) + 43, sY + 39 * (i / 5) + 210, mX, mY))
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgIndex + 1], sX + 38 * (i % 5) + 43, sY + 39 * (i / 5) + 210);
                else
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgIndex], sX + 38 * (i % 5) + 43, sY + 39 * (i / 5) + 210);
            }
            if (bIsClick[51])
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2390], sX + 158, sY + 299);
            if (bIsClick[52])
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2391], sX + 212, sY + 299);
            if (bIsClick[53])
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2392], sX + 104, sY + 299);
            break;
        case 3:
            sXX = mMYINFO->mScreenXSize / 2;
            sX = sXX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2389]) / 2;
            sYY = mMYINFO->mScreenYSize / 2;
            sY = sYY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2389]) / 2;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2389], sX, sY);
            for (i = 0; i < mInputNum[0]; ++i)
                tString[i] = 42;
            tString[i] = 0;
            mUTIL->DrawFont2D(tString, sX + 123, sY + 143, 3);
            if (!mSecondPasswordInputIndex)
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], sX + mUTIL->ReturnStringLength(tString) + 124, sY + 143);
            }
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2597], sX + 176, sY + 141, mX, mY))
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2597], sX + 176, sY + 141);
            for (i = 0; i < mInputNum[1]; ++i)
                tString[i] = 42;
            tString[i] = 0;
            mUTIL->DrawFont2D(tString, sX + 123, sY + 163, 3);
            if (mSecondPasswordInputIndex == 1)
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], sX + mUTIL->ReturnStringLength(tString) + 124, sY + 163);
            }
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2597], sX + 176, sY + 161, mX, mY))
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2597], sX + 176, sY + 161);
            for (i = 0; i < mInputNum[2]; ++i)
                tString[i] = 42;
            tString[i] = 0;
            mUTIL->DrawFont2D(tString, sX + 123, sY + 183, 3);
            if (mSecondPasswordInputIndex == 2)
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], sX + mUTIL->ReturnStringLength(tString) + 124, sY + 183);
            }
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2597], sX + 176, sY + 181, mX, mY))
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2597], sX + 176, sY + 181);
            for (i = 0; i < 10; ++i)
            {
                tImgIndex = 3 * mSecondPasswordImage[i] + 2035;
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[tImgIndex], sX + 38 * (i % 5) + 43, sY + 39 * (i / 5) + 210, mX, mY))
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgIndex + 1], sX + 38 * (i % 5) + 43, sY + 39 * (i / 5) + 210);
                else
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImgIndex], sX + 38 * (i % 5) + 43, sY + 39 * (i / 5) + 210);
            }
            if (bIsClick[51])
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2390], sX + 158, sY + 299);
            if (bIsClick[52])
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2391], sX + 212, sY + 299);
            break;
        }
    }
    DrawGift(mX, mY);
    if (unka1b)
    {
        sXX = mMYINFO->mScreenXSize / 2;
        sX = sXX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4111]) / 2;
        sYY = mMYINFO->mScreenYSize / 2;
        sY = sYY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[4111]) / 2;
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[4111], sX, sY);
        sprintf(tString, "%d", mMYINFO->mUseAvatar.aPlayOnlineTime2 % 1000);
        mUTIL->DrawFont2D(tString, sX + 394 - mUTIL->ReturnStringLength(tString), sY + 14, 3);
        for (i = 0; i < 10; ++i)
        {
            if (arra1e[40 * unka1c + 4 * i] >= 1)
            {
                v131 = mITEM->Search(arra1e[40 * unka1c + 4 * i]);
                if (v131)
                {
                    tImgIndex = v131->iDataNumber2D - 1;
                    if (v131->iSort == 2 || v131->iSort == 7 || v131->iSort == 11)
                        Img2::Display(tImgIndex, sX + 195 * (i / 5) + 41, sY + 69 * (i % 5) + 67);
                    else
                        Img2::Display(tImgIndex, sX + 195 * (i / 5) + 28, sY + 69 * (i % 5) + 54);
                    if (i + 10 * unka1c == mPlayOnlineSort)
                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2627], sX + 195 * (i / 5) + 28, sY + 69 * (i % 5) + 54);
                    switch (v131->iEquipInfo[0])
                    {
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                        strcpy(tString, mMESSAGE->Return(584 + v131->iEquipInfo[0]));//585-588
                        break;
                    }
                    sYY = sY + 69 * (i % 5) + 57;
                    sXX = sX + 195 * (i / 5) + 144;
                    mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sYY, 1);
                    strcpy(tString, v131->iName);
                    sYY = sY + 69 * (i % 5) + 73;
                    sXX = sX + 195 * (i / 5) + 144;
                    mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sYY, 1);
                    sprintf(tString, "%d p", arra1e[40 * unka1c + 1 + 4 * i]);
                    sYY = sY + 69 * (i % 5) + 89;
                    sXX = sX + 195 * (i / 5) + 144;
                    mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sYY, 3);
                }
            }
        }
        sprintf(tString, "%d / %d", unka1c + 1, unka1d + 1);
        sXX = sX + 210;
        mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sY + 414, 1);
        if (bIsClick[87])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], sX + 7, sY + 7);
        if (bIsClick[88])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], sX + 152, sY + 411);
        if (bIsClick[89])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], sX + 250, sY + 411);
        if (bIsClick[86])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1339], sX + 361, sY + 411);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1338], sX + 361, sY + 411, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1338], sX + 361, sY + 411);
        }
        tGiftIndex = GetGiftIndex(sX, sY, mX, mY);
        if (tGiftIndex != -1)
            mINVENUI->IsFindItem(mX, mY, arra1e[4 * tGiftIndex], arra1e[4 * tGiftIndex + 2], 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0);
    }
    if (bTransferState)
    {
        sXX = mMYINFO->mScreenXSize / 2;
        sX = sXX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3085]) / 2;
        sYY = mMYINFO->mScreenYSize / 2;
        sY = sYY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3085]) / 2;
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3085], sX, sY);
        if (mMYINFO->mServerType)
        {
            switch (mTransferIndex)
            {
            case 0:
            LABEL_335:
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3119], sX + 116, sY + 61);
                break;
            case 1:
            LABEL_336:
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3120], sX + 116, sY + 61);
                break;
            case 2:
            LABEL_337:
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3121], sX + 116, sY + 61);
                break;
            case 3:
            LABEL_338:
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3122], sX + 116, sY + 61);
                break;
            case 4:
            LABEL_339:
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3123], sX + 116, sY + 61);
                break;
            case 5:
            LABEL_340:
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3124], sX + 116, sY + 61);
                break;
            case 6:
            LABEL_341:
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3125], sX + 116, sY + 61);
                break;
            case 7:
            LABEL_342:
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3126], sX + 116, sY + 61);
                break;
            case 8:
            LABEL_343:
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[3127], sX + 116, sY + 61);
                break;
            default:
                break;
            }
        }
        else
        {
            switch (mTransferIndex)
            {
            case 0:
                goto LABEL_335;
            case 1:
                goto LABEL_336;
            case 2:
                goto LABEL_337;
            case 3:
                goto LABEL_338;
            case 4:
                goto LABEL_339;
            case 5:
                goto LABEL_340;
            case 6:
                goto LABEL_341;
            case 7:
                goto LABEL_342;
            case 8:
                goto LABEL_343;
            default:
                break;
            }
        }
        if (bIsClick[71])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], sX + 83, sY + 59);
        if (bIsClick[72])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], sX + 206, sY + 59);
        if (bIsClick[73])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[10], sX + 60, sY + 114);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], sX + 60, sY + 114, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[9], sX + 60, sY + 114);
        }
        if (bIsClick[74])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[13], sX + 135, sY + 114);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], sX + 135, sY + 114, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[12], sX + 135, sY + 114);
        }
    }
    if (unk1d)
    {
        sXX = mMYINFO->mScreenXSize / 2;
        sX = sXX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1359]) / 2;
        sYY = mMYINFO->mScreenYSize / 2;
        sY = sYY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[1359]) / 2;
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1359], sX, sY);
        GetWindowTextA(mEDITBOX->mDATA[17], tString, sizeof(tString));
        mUTIL->DrawFont2D(tString, sX + 93, sY + 34, 1);
        if (mEDITBOX->mDataIndex == 18)
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], sX + mUTIL->ReturnStringLength(tString) + 94, sY + 34);
        }
        if (bIsClick[75])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[722], sX + 110, sY + 55);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[721], sX + 110, sY + 55, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[721], sX + 110, sY + 55);
        }
        if (bIsClick[76])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[724], sX + 147, sY + 55);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[723], sX + 147, sY + 55, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[723], sX + 147, sY + 55);
        }
    }
    if (bOpenWebStorageState)
    {
        sXX = mMYINFO->mScreenXSize / 2;
        sX = sXX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3169]) / 2;
        sYY = mMYINFO->mScreenYSize / 2;
        sY = sYY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3169]) / 2;
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3169], sX, sY);
        for (i = 0; i < 10; ++i)
        {
            if (mMYINFO->mWebItem[10 * uCurrentGiftPage + i] >= 1)
            {
                sXX = sX + 55 * (i % 5) + 19;
                sYY = sY + 55 * (i / 5) + 41;
                v131 = mITEM->Search(mMYINFO->mWebItem[10 * uCurrentGiftPage + i]);
                if (v131)
                {
                    tImgIndex = v131->iDataNumber2D - 1;
                    Img2::Display(tImgIndex, sXX, sYY);
                    if (i + 10 * uCurrentGiftPage == uMaxGiftPage)
                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2792], sXX, sYY);
                }
            }
        }
        sprintf(tString, "%d / 5", uCurrentGiftPage + 1);
        sXX = sX + 81;
        mUTIL->DrawFont2D(tString, sXX - mUTIL->ReturnStringLength(tString) / 2, sY + 171, 1);
        if (bIsClick[77])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3171], sX + 158, sY + 165);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3170], sX + 158, sY + 165, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3170], sX + 158, sY + 165);
        }
        if (bIsClick[78])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2790], sX + 229, sY + 165);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2789], sX + 229, sY + 165, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2789], sX + 229, sY + 165);
        }
        if (bIsClick[79])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], sX + 23, sY + 167);
        if (bIsClick[80])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], sX + 121, sY + 167);
        for (i = 0; i < 10; ++i)
        {
            if (mMYINFO->mWebItem[10 * uCurrentGiftPage + i] >= 1)
            {
                sXX = sX + 55 * (i % 5) + 19;
                sYY = sY + 55 * (i / 5) + 41;
                if (mX > sXX && mX < sXX + 55 && mY > sYY && mY < sYY + 55)
                {
                    mINVENUI->IsFindItem(mX, mY, mMYINFO->mWebItem[10 * uCurrentGiftPage + i], 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                    break;
                }
            }
        }
    }
    if (bResetInputSecondPassword)
    {
        sXX = mMYINFO->mScreenXSize / 2;
        sX = sXX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2998]) / 2;
        sYY = mMYINFO->mScreenYSize / 2;
        sY = sYY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2998]) / 2;
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2998], sX, sY);
        GetWindowTextA(mEDITBOX->mDATA[18], tString, sizeof(tString));
        mUTIL->DrawFont2D(tString, sX + 119, sY + 71, 1);
        if (mEDITBOX->mDataIndex == 19)
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], sX + mUTIL->ReturnStringLength(tString) + 120, sY + 71);
        }
        if (bIsClick[81])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[10], sX + 287, sY + 233);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], sX + 287, sY + 233, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[9], sX + 287, sY + 233);
        }
        if (bIsClick[82])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[13], sX + 360, sY + 233);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], sX + 360, sY + 233, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[12], sX + 360, sY + 233);
        }
    }
    mUI->Draw();

    CIMGUI::End();
    mGXD->EndFor2D();

    //TW2AddIn::mGXD->ProcessForFilter();
    mGXD->EndForDrawing();

}

void MAIN::LBUTTONDOWN4(int mX, int mY)
{
    int v3; // esi
    int v4; // esi
    int v5; // esi
    int v6; // esi
    int v7; // esi
    int v8; // esi
    int v9; // esi
    int v10; // esi
    int v11; // esi
    int v12; // esi
    int v13; // esi
    int v14; // esi
    int v15; // esi
    int v16; // esi
    int v17; // esi
    int v18; // esi
    int v19; // esi
    int v20; // esi
    int v21; // esi
    int v22; // esi
    int v23; // esi
    int v24; // esi
    int v26; // [esp+8h] [ebp-28h]
    int v29; // [esp+14h] [ebp-1Ch]
    int sX, sY;
    int v31; // [esp+1Ch] [ebp-14h]
    int i; // [esp+20h] [ebp-10h]
    int v33; // [esp+24h] [ebp-Ch]
    int v34; // [esp+28h] [ebp-8h]

    if ( mSubMode != 1 )
        return;
    if ( !mSecondPasswordState )
    {
        if ( mWorldIndex == 40 && mSelectState )
        {
            v9 = mMYINFO->mScreenXSize / 2;
            sX = v9 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3448]) / 2;
            v10 = mMYINFO->mScreenYSize / 2;
            sY = v10 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3448]) / 2;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1883], sX + 64, sY + 357, mX, mY) )
                goto LABEL_83;
            if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1885], sX + 284, sY + 357, mX, mY) )
                return;
        }
        else
        {
            if ( !mGiftType )
            {
                if ( unka1b )
                {
                    v15 = mMYINFO->mScreenXSize / 2;
                    sX = v15 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4111]) / 2;
                    v16 = mMYINFO->mScreenYSize / 2;
                    sY = v16 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[4111]) / 2;
                    v29 = GetGiftIndex(sX, sY, mX, mY);
                    if ( v29 == -1 )
                    {
                        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1339], sX + 361, sY + 411, mX, mY) )
                        {
                            GSOUND::PlayClick();
                            bIsClick[86] = 1;
                        }
                        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], sX + 7, sY + 7, mX, mY) )
                        {
                            GSOUND::PlayClick();
                            bIsClick[87] = 1;
                        }
                        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], sX + 152, sY + 411, mX, mY) )
                        {
                            GSOUND::PlayClick();
                            bIsClick[88] = 1;
                        }
                        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], sX + 250, sY + 411, mX, mY) )
                        {
                            GSOUND::PlayClick();
                            bIsClick[89] = 1;
                        }
                    }
                    else if ( v29 != mPlayOnlineSort )
                    {
                        GSOUND::PlayClick();
                        mPlayOnlineSort = v29;
                    }
                }
                else if ( bTransferState )
                {
                    v17 = mMYINFO->mScreenXSize / 2;
                    sX = v17 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3085]) / 2;
                    v18 = mMYINFO->mScreenYSize / 2;
                    sY = v18 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3085]) / 2;
                    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], sX + 83, sY + 59, mX, mY) )
                    {
                        GSOUND::PlayClick();
                        bIsClick[71] = 1;
                    }
                    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], sX + 206, sY + 59, mX, mY) )
                    {
                        GSOUND::PlayClick();
                        bIsClick[72] = 1;
                    }
                    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], sX + 60, sY + 114, mX, mY) )
                    {
                        GSOUND::PlayClick();
                        bIsClick[73] = 1;
                    }
                    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], sX + 135, sY + 114, mX, mY) )
                    {
                        GSOUND::PlayClick();
                        bIsClick[74] = 1;
                    }
                }
                else if ( unk1d )
                {
                    v19 = mMYINFO->mScreenXSize / 2;
                    sX = v19 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1359]) / 2;
                    v20 = mMYINFO->mScreenYSize / 2;
                    sY = v20 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[1359]) / 2;
                    if ( mX <= mEDITBOX->mEditBoxInfo[17][0] || mX >= mEDITBOX->mEditBoxInfo[17][2] || mY <= mEDITBOX->mEditBoxInfo[17][1] || mY >= mEDITBOX->mEditBoxInfo[17][3] )
                    {
                        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[721], sX + 110, sY + 55, mX, mY) )
                        {
                            GSOUND::PlayClick();
                            bIsClick[75] = 1;
                        }
                        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[723], sX + 147, sY + 55, mX, mY) )
                        {
                            GSOUND::PlayClick();
                            bIsClick[76] = 1;
                        }
                    }
                    else
                    {
                        mEDITBOX->Set(18);
                    }
                }
                else if ( bOpenWebStorageState )
                {
                    v21 = mMYINFO->mScreenXSize / 2;
                    sX = v21 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3169]) / 2;
                    v22 = mMYINFO->mScreenYSize / 2;
                    sY = v22 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3169]) / 2;
                    for ( i = 0; i < 10; ++i )
                    {
                        if ( mMYINFO->mWebItem[10 * uCurrentGiftPage + i] >= 1 )
                        {
                            v31 = sX + 55 * (i % 5) + 19;
                            v34 = sY + 55 * (i / 5) + 41;
                            if ( mX > v31 && mX < v31 + 55 && mY > v34 && mY < v34 + 55 )
                            {
                                uMaxGiftPage = i + 10 * uCurrentGiftPage;
                                return;
                            }
                        }
                    }
                    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3170], sX + 158, sY + 165, mX, mY) )
                    {
                        GSOUND::PlayClick();
                        bIsClick[77] = 1;
                    }
                    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2789], sX + 229, sY + 165, mX, mY) )
                    {
                        GSOUND::PlayClick();
                        bIsClick[78] = 1;
                    }
                    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], sX + 23, sY + 167, mX, mY) )
                    {
                        GSOUND::PlayClick();
                        bIsClick[79] = 1;
                    }
                    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], sX + 121, sY + 167, mX, mY) )
                    {
                        GSOUND::PlayClick();
                        bIsClick[80] = 1;
                    }
                }
                else if ( bResetInputSecondPassword )
                {
                    v23 = mMYINFO->mScreenXSize / 2;
                    sX = v23 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2998]) / 2;
                    v24 = mMYINFO->mScreenYSize / 2;
                    sY = v24 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2998]) / 2;
                    if ( mX <= mEDITBOX->mEditBoxInfo[18][0] || mX >= mEDITBOX->mEditBoxInfo[18][2] || mY <= mEDITBOX->mEditBoxInfo[18][1] || mY >= mEDITBOX->mEditBoxInfo[18][3] )
                    {
                        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], sX + 287, sY + 233, mX, mY) )
                        {
                            GSOUND::PlayClick();
                            bIsClick[81] = 1;
                        }
                        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], sX + 360, sY + 233, mX, mY) )
                        {
                            GSOUND::PlayClick();
                            bIsClick[82] = 1;
                        }
                    }
                    else
                    {
                        mEDITBOX->Set(19);
                    }
                }
                else
                {
                    if ( mSelectType == 1 )
                    {
                        sX = mMYINFO->mScreenXSize - 194;
                        sY = 19;
                        for ( i = 0; i < 3; ++i )
                        {
                            if ( strcmp(mMYINFO->mSelectAvt[i].aName, aEmptyChar) && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1657], sX + 25, sY + 44 * i + 50, mX, mY) )
                            {
                                if ( i != mSelectAvtIndex )
                                {
                                    GSOUND::PlayClick();
                                    mActFrame = 0.0f;
                                    mSelectAvtIndex = i;
                                }
                                return;
                            }
                        }
                        sX = mMYINFO->mScreenXSize - 140;
                        sY = mMYINFO->mScreenYSize - 301;
                        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[16], mMYINFO->mScreenXSize - 140, mMYINFO->mScreenYSize - 301, mX, mY) )
                        {
                            GSOUND::Play(mGDATA->mSOUND_05, 0, 100, 1);
                            bIsClick[0] = 1;
                        }
                        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[19], sX, sY + 37, mX, mY) )
                        {
                            if ( mWorldIndex != 60 && mWorldIndex != 50 )
                            {
                                GSOUND::Play(mGDATA->mSOUND_05, 0, 100, 1);
                                bIsClick[1] = 1;
                            }
                        }
                        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[22], CHAR_DEL_POS_X, CHAR_DEL_POS_Y, mX, mY) )
                        {
                            if ( mWorldIndex != 60 )
                            {
                                GSOUND::Play(mGDATA->mSOUND_05, 0, 100, 1);
                                bIsClick[2] = 1;
                            }
                        }
                        #ifdef USE_CHANGE_AVATAR_NAME
                        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1812], sX, sY + 111, mX, mY) )
                        {
                            if ( mWorldIndex != 60 )
                            {
                                GSOUND::Play(mGDATA->mSOUND_05, 0, 100, 1);
                                bIsClick[3] = 1;
                            }
                        }
                        #endif
                        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1925], sX, sY + 148, mX, mY) )
                        {
                            if ( mWorldIndex != 60 )
                            {
                                GSOUND::Play(mGDATA->mSOUND_05, 0, 100, 1);
                                bIsClick[4] = 1;
                            }
                        }
                        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[963], sX, sY + 185, mX, mY) )
                        {
                            GSOUND::Play(mGDATA->mSOUND_05, 0, 100, 1);
                            bIsClick[5] = 1;
                        }
                        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[25], sX, sY + 222, mX, mY) )
                        {
                            GSOUND::Play(mGDATA->mSOUND_05, 0, 100, 1);
                            bIsClick[6] = 1;
                        }
                        else if ( (mWorldIndex == 50 || mWorldIndex == 40) && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3086], sX, sY - 37, mX, mY) )
                        {
                            GSOUND::Play(mGDATA->mSOUND_05, 0, 100, 1);
                            bIsClick[7] = 1;
                        }
                        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4116], 15, 368, mX, mY) )
                        {
                            GSOUND::Play(mGDATA->mSOUND_05, 0, 100, 1);
                            bIsClick[85] = 1;
                        }
                        else if ( mWorldIndex == 40 && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3192], 15, 404, mX, mY) )
                        {
                            GSOUND::Play(mGDATA->mSOUND_05, 0, 100, 1);
                            bIsClick[9] = 1;
                        }
                    }
                    else if ( mSelectType == 2 )
                    {
                        sX = mMYINFO->mScreenXSize - 335;
                        sY = 73;
                        if ( mX <= mEDITBOX->mEditBoxInfo[2][0] || mX >= mEDITBOX->mEditBoxInfo[2][2] || mY <= mEDITBOX->mEditBoxInfo[2][1] || mY >= mEDITBOX->mEditBoxInfo[2][3] )
                        {
                            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[41], sX + 115, sY + 78, mX, mY) )
                            {
                                GSOUND::PlayClick();
                                bIsClick[0] = 1;
                            }
                            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[42], sX + 196, sY + 78, mX, mY) )
                            {
                                GSOUND::PlayClick();
                                bIsClick[1] = 1;
                            }
                            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[41], sX + 115, sY + 102, mX, mY) )
                            {
                                GSOUND::PlayClick();
                                bIsClick[2] = 1;
                            }
                            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[42], sX + 196, sY + 102, mX, mY) )
                            {
                                GSOUND::PlayClick();
                                bIsClick[3] = 1;
                            }
                            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[41], sX + 115, sY + 126, mX, mY) )
                            {
                                GSOUND::PlayClick();
                                bIsClick[4] = 1;
                            }
                            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[42], sX + 196, sY + 126, mX, mY) )
                            {
                                GSOUND::PlayClick();
                                bIsClick[5] = 1;
                            }
                            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[41], sX + 115, sY + 150, mX, mY) )
                            {
                                GSOUND::PlayClick();
                                bIsClick[6] = 1;
                            }
                            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[42], sX + 196, sY + 150, mX, mY) )
                            {
                                GSOUND::PlayClick();
                                bIsClick[7] = 1;
                            }
                            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[41], sX + 115, sY + 174, mX, mY) )
                            {
                                GSOUND::PlayClick();
                                bIsClick[8] = 1;
                            }
                            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[42], sX + 196, sY + 174, mX, mY) )
                            {
                                GSOUND::PlayClick();
                                bIsClick[9] = 1;
                            }
                            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], sX + 47, sY + 203, mX, mY) )
                            {
                                GSOUND::Play(mGDATA->mSOUND_05, 0, 100, 1);
                                bIsClick[10] = 1;
                            }
                            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], sX + 149, sY + 203, mX, mY) )
                            {
                                GSOUND::Play(mGDATA->mSOUND_05, 0, 100, 1);
                                bIsClick[11] = 1;
                            }
                            else
                            {
                                mMYINFO->AdjustScreenCoord(44, 390, 628, &sX, &sY);
                                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[44], sX, sY, mX, mY) )
                                {
                                    GSOUND::PlayClick();
                                    bIsClick[12] = 1;
                                }
                                else
                                {
                                    mMYINFO->AdjustScreenCoord(46, 557, 628, &sX, &sY);
                                    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[46], sX, sY, mX, mY) )
                                    {
                                        GSOUND::PlayClick();
                                        bIsClick[13] = 1;
                                    }
                                }
                            }
                        }
                        else
                        {
                            mEDITBOX->Set(3);
                        }
                    }
                }
                return;
            }
            v26 = mGiftType;
            if ( v26 != 1 )
            {
                if ( v26 == 2 )
                {
                    v13 = mMYINFO->mScreenXSize / 2;
                    sX = v13 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1929]) / 2;
                    v14 = mMYINFO->mScreenYSize / 2;
                    sY = v14 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[1929]) / 2;
                    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1930], sX + 25, sY + 193, mX, mY) )
                    {
                        GSOUND::PlayClick();
                        bIsClick[61] = 1;
                    }
                    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1930], sX + 90, sY + 193, mX, mY) )
                    {
                        GSOUND::PlayClick();
                        bIsClick[62] = 1;
                    }
                    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1930], sX + 155, sY + 193, mX, mY) )
                    {
                        GSOUND::PlayClick();
                        bIsClick[63] = 1;
                    }
                    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1930], sX + 220, sY + 193, mX, mY) )
                    {
                        GSOUND::PlayClick();
                        bIsClick[64] = 1;
                    }
                    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1930], sX + 285, sY + 193, mX, mY) )
                    {
                        GSOUND::PlayClick();
                        bIsClick[65] = 1;
                    }
                    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1622], sX + 285, sY + 236, mX, mY) )
                    {
                        GSOUND::PlayClick();
                        bIsClick[66] = 1;
                    }
                }
                return;
            }
            v11 = mMYINFO->mScreenXSize / 2;
            sX = v11 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3169]) / 2;
            v12 = mMYINFO->mScreenYSize / 2;
            sY = v12 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3169]) / 2;
            for ( i = 0; i < 10; ++i )
            {
                if ( mMYINFO->mGiftItem[i][0] >= 1 )
                {
                    v31 = sX + 55 * (i % 5) + 19;
                    v34 = sY + 55 * (i / 5) + 41;
                    if ( mX > v31 && mX < v31 + 55 && mY > v34 && mY < v34 + 55 )
                    {
                        mWantGiftIndex = i;
                        return;
                    }
                }
            }
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3170], sX + 158, sY + 165, mX, mY) )
            {
LABEL_83:
                GSOUND::PlayClick();
                bIsClick[83] = 1;
                return;
            }
            if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2789], sX + 229, sY + 165, mX, mY) )
                return;
        }
        GSOUND::PlayClick();
        bIsClick[84] = 1;
        return;
    }
    if ( mSecondPasswordType == 1 )
    {
        v3 = mMYINFO->mScreenXSize / 2;
        sX = v3 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2387]) / 2;
        v4 = mMYINFO->mScreenYSize / 2;
        sY = v4 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2387]) / 2;
        if ( mX > sX + 112 && mX < sX + 160 && mY > sY + 141 && mY < sY + 158 )
        {
            mSecondPasswordInputIndex = 0;
            return;
        }
        if ( mX > sX + 112 && mX < sX + 160 && mY > sY + 161 && mY < sY + 178 )
        {
            mSecondPasswordInputIndex = 1;
            return;
        }
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2597], sX + 176, sY + 141, mX, mY) )
            goto LABEL_65;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2597], sX + 176, sY + 161, mX, mY) )
            goto LABEL_20;
        for ( i = 0; i < 10; ++i )
        {
            v33 = 3 * mSecondPasswordImage[i] + 2035;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[v33], sX + 38 * (i % 5) + 43, sY + 39 * (i / 5) + 210, mX, mY) )
            {
                if ( mInputNum[mSecondPasswordInputIndex] != 4 )
                {
LABEL_74:
                    GSOUND::PlayClick();
                    aInputText[mSecondPasswordInputIndex][mInputNum[mSecondPasswordInputIndex]++] = mSecondPasswordImage[i] + 48;
                    aInputText[mSecondPasswordInputIndex][mInputNum[mSecondPasswordInputIndex]] = 0;
                }
                return;
            }
        }
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2390], sX + 158, sY + 299, mX, mY) )
        {
LABEL_76:
            GSOUND::PlayClick();
            bIsClick[51] = 1;
            return;
        }
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2391], sX + 212, sY + 299, mX, mY) )
            return;
LABEL_78:
        GSOUND::PlayClick();
        bIsClick[52] = 1;
        return;
    }
    if ( mSecondPasswordType == 2 )
    {
        v5 = mMYINFO->mScreenXSize / 2;
        sX = v5 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2388]) / 2;
        v6 = mMYINFO->mScreenYSize / 2;
        sY = v6 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2388]) / 2;
        if ( mX > sX + 112 && mX < sX + 160 && mY > sY + 141 && mY < sY + 158 )
        {
            mSecondPasswordInputIndex = 0;
            return;
        }
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2597], sX + 176, sY + 141, mX, mY) )
            goto LABEL_65;
        for ( i = 0; i < 10; ++i )
        {
            v33 = 3 * mSecondPasswordImage[i] + 2035;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[v33], sX + 38 * (i % 5) + 43, sY + 39 * (i / 5) + 210, mX, mY) )
            {
                if ( mInputNum[mSecondPasswordInputIndex] == 4 )
                    return;
                goto LABEL_74;
            }
        }
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2390], sX + 158, sY + 299, mX, mY) )
            goto LABEL_76;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2391], sX + 212, sY + 299, mX, mY) )
        {
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2392], sX + 104, sY + 299, mX, mY) )
            {
                GSOUND::PlayClick();
                bIsClick[53] = 1;
            }
            return;
        }
        goto LABEL_78;
    }
    if ( mSecondPasswordType != 3 )
        return;
    v7 = mMYINFO->mScreenXSize / 2;
    sX = v7 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2389]) / 2;
    v8 = mMYINFO->mScreenYSize / 2;
    sY = v8 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2389]) / 2;
    if ( mX > sX + 112 && mX < sX + 160 && mY > sY + 141 && mY < sY + 158 )
    {
        mSecondPasswordInputIndex = 0;
        return;
    }
    if ( mX > sX + 112 && mX < sX + 160 && mY > sY + 161 && mY < sY + 178 )
    {
        mSecondPasswordInputIndex = 1;
        return;
    }
    if ( mX > sX + 112 && mX < sX + 160 && mY > sY + 181 && mY < sY + 198 )
    {
        mSecondPasswordInputIndex = 2;
        return;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2597], sX + 176, sY + 141, mX, mY) )
    {
LABEL_65:
        GSOUND::PlayClick();
        mInputNum[0] = 0;
        strcpy(aInputText[0], aEmptyChar);
        return;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2597], sX + 176, sY + 161, mX, mY) )
    {
LABEL_20:
        GSOUND::PlayClick();
        mInputNum[1] = 0;
        strcpy(aInputText[1], aEmptyChar);
        return;
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2597], sX + 176, sY + 181, mX, mY) )
    {
        GSOUND::PlayClick();
        mInputNum[2] = 0;
        strcpy(aInputText[2], aEmptyChar);
        return;
    }
    for ( i = 0; i < 10; ++i )
    {
        v33 = 3 * mSecondPasswordImage[i] + 2035;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[v33], sX + 38 * (i % 5) + 43, sY + 39 * (i / 5) + 210, mX, mY) )
        {
            if ( mInputNum[mSecondPasswordInputIndex] == 4 )
                return;
            goto LABEL_74;
        }
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2390], sX + 158, sY + 299, mX, mY) )
        goto LABEL_76;
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2391], sX + 212, sY + 299, mX, mY) )
        goto LABEL_78;
}

void MAIN::LBUTTONUP4( int mX, int mY )
{
    GSOUND *v62; // eax
    int v102;
    int v103;
    int v104;
    int tIndex;
    int tPage;
    char tString[1000];
    int tAvatarPost;
    int sX, sY;
    int i;
    char tInputAvatarName[MAX_AVATAR_NAME_LENGTH];
    int k;
    int sXX, sYY;
    int tResult;

    if ( mSubMode != 1 )
        return;
    if (!mSecondPasswordState)
    {
        if (mWorldIndex == 40 && mSelectState)
        {
            sXX = mMYINFO->mScreenXSize / 2;
            sX = sXX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3448]) / 2;
            sYY = mMYINFO->mScreenYSize / 2;
            sY = sYY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3448]) / 2;
            if (bIsClick[83])
            {
                bIsClick[83] = 0;
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1883], sX + 64, sY + 357, mX, mY))
                    mSelectState = 0;
            }
            else if (bIsClick[84])
            {
                bIsClick[84] = 0;
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1885], sX + 284, sY + 357, mX, mY))
                {
                    mSelectState = 0;
                    mNETWORK->CLOSE();
                    mMainMode = 2;
                    mSubMode = 0;
                    mTicks = 0;
                }
            }
            return;
        }
        if (mGiftType)
        {
            if (mGiftType != 1)
                return;
            sXX = mMYINFO->mScreenXSize / 2;
            sX = sXX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3169]) / 2;
            sYY = mMYINFO->mScreenYSize / 2;
            sY = sYY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3169]) / 2;
            if (!bIsClick[83])
            {
                if (bIsClick[84])
                {
                    bIsClick[84] = 0;
                    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2789], sX + 229, sY + 165, mX, mY))
                    {
                        for (i = 0; i < 150; ++i)
                            bIsClick[i] = 0;
                        mGiftType = 0;
                        mWantGiftIndex = -1;
                    }
                }
                return;
            }
            bIsClick[83] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3170], sX + 158, sY + 165, mX, mY))
                return;
            if (mWantGiftIndex != -1)
            {
                TW_WANT_GIFT_SEND(1, mWantGiftIndex, &tResult);
                switch (tResult)
                {
                case 0:
                    mWantGiftIndex = -1;
                    mMBOXUI->Set(1, mMESSAGE->Return(1355), aEmptyChar);
                    break;
                case 1:
                    goto LABEL_95;
                case 2:
                    goto LABEL_96;
                case 101:
                    goto LABEL_202;
                case 102:
                    goto LABEL_203;
                default:
                    return;
                }
                return;
            }
            goto LABEL_199;
        }
        if (unka1b)
        {
            sXX = mMYINFO->mScreenXSize / 2;
            sX = sXX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[4111]) / 2;
            sYY = mMYINFO->mScreenYSize / 2;
            sY = sYY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[4111]) / 2;
            if (!bIsClick[86])
            {
                if (bIsClick[87])
                {
                    bIsClick[87] = 0;
                    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], sX + 7, sY + 7, mX, mY))
                    {
                        for (i = 0; i < 150; ++i)
                            bIsClick[i] = 0;
                        unka1b = 0;
                        unka1c = 0;
                        mPlayOnlineSort = -1;
                    }
                }
                else if (bIsClick[88])
                {
                    bIsClick[88] = 0;
                    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], sX + 152, sY + 411, mX, mY) && unka1c > 0)
                        --unka1c;
                }
                else if (bIsClick[89])
                {
                    bIsClick[89] = 0;
                    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], sX + 250, sY + 411, mX, mY))
                    {
                        if (unka1c < unka1d)
                            ++unka1c;
                    }
                }
                return;
            }
            bIsClick[86] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3170], sX + 361, sY + 411, mX, mY))
                return;
            if (mPlayOnlineSort != -1)
            {
                TW_GET_PLAY_ONLINE_TIME(mPlayOnlineSort, &tResult);
                switch (tResult)
                {
                case 0:
                    mPlayOnlineSort = -1;
                    mMBOXUI->Set(1, mMESSAGE->Return(2650), aEmptyChar);
                    break;
                case 1:
                    mMBOXUI->Set(1, mMESSAGE->Return(2651), aEmptyChar);
                    break;
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 8:
                case 9:
                case 10:
                case 11:
                    sprintf(tString, mMESSAGE->Return(2661), tResult);
                    mMBOXUI->Set(1, mMESSAGE->Return(2660), tString);
                    break;
                case 7:
                    mMBOXUI->Set(1, mMESSAGE->Return(2662), aEmptyChar);
                    break;
                case 12:
                case 13:
                case 14:
                    sprintf(tString, mMESSAGE->Return(2661), tResult);
                    mMBOXUI->Set(1, mMESSAGE->Return(2665), tString);
                    break;
                case 101:
                    goto LABEL_202;
                case 102:
                    goto LABEL_203;
                default:
                    return;
                }
                return;
            }
            goto LABEL_199;
        }
        if (bTransferState)
        {
            sXX = mMYINFO->mScreenXSize / 2;
            sX = sXX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3085]) / 2;
            sYY = mMYINFO->mScreenYSize / 2;
            sY = sYY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3085]) / 2;
            if (bIsClick[71])
            {
                bIsClick[71] = 0;
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], sX + 83, sY + 59, mX, mY) && mTransferIndex > 0)
                    --mTransferIndex;
            }
            else if (bIsClick[72])
            {
                bIsClick[72] = 0;
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], sX + 206, sY + 59, mX, mY) && mTransferIndex < unk101[0] - 1)
                    ++mTransferIndex;
            }
            else if (bIsClick[73])
            {
                bIsClick[73] = 0;
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], sX + 60, sY + 114, mX, mY))
                {
                    mCBOXUI->Set(39, mMESSAGE->Return(1282), mMESSAGE->Return(1283));
                    mPOINTER->Set(0);
                    mEDITBOX->Set(0);
                    for (i = 0; i < 150; ++i)
                        bIsClick[i] = 0;
                    bTransferState = 0;
                }
            }
            else if (bIsClick[74])
            {
                bIsClick[74] = 0;
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], sX + 135, sY + 114, mX, mY))
                {
                    mPOINTER->Set(0);
                    mEDITBOX->Set(0);
                    for (i = 0; i < 150; ++i)
                        bIsClick[i] = 0;
                    bTransferState = 0;
                }
            }
            return;
        }
        if (unk1d)
        {
            sXX = mMYINFO->mScreenXSize / 2;
            sX = sXX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1359]) / 2;
            sYY = mMYINFO->mScreenYSize / 2;
            sY = sYY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[1359]) / 2;
            if (bIsClick[75])
            {
                bIsClick[75] = 0;
                if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[721], sX + 110, sY + 55, mX, mY))
                    return;

                if (!GetWindowTextA(mEDITBOX->mDATA[17], tInputAvatarName, sizeof(tInputAvatarName)))
                {
                    mMBOXUI->Set(1, mMESSAGE->Return(38), aEmptyChar);
                    return;
                }
                if (!mUTIL->CheckNameString(tInputAvatarName))
                {
                    mMBOXUI->Set(1, mMESSAGE->Return(39), aEmptyChar);
                    return;
                }
                if (mBADWORD->Compare(tInputAvatarName))
                {
                    mMBOXUI->Set(1, mMESSAGE->Return(40), aEmptyChar);
                    return;
                }
                tPage = 0;
                tIndex = 0;
                if (mUTIL->CheckNameString(mMYINFO->mSelectAvt[mSelectAvtIndex].aName))
                {
                    if (mINVENUI->CheckIsInInventoryForLogin(mSelectAvtIndex, 1133, &tPage, &tIndex) || mINVENUI->CheckIsInInventoryForLogin(mSelectAvtIndex, 8424, &tPage, &tIndex))
                        TW_CHANGE_AVATAR_NAME_SEND(mSelectAvtIndex, tInputAvatarName, tPage, tIndex, &tResult);
                }
                else
                {
                    TW_CHANGE_AVATAR_NAME_SEND(mSelectAvtIndex, tInputAvatarName, -1, -1, &tResult);
                }
                switch (tResult)
                {
                case 0:
                    mMBOXUI->Set(1, mMESSAGE->Return(1327), aEmptyChar);
                    mPOINTER->Set(0);
                    mEDITBOX->Set(0);
                    for (i = 0; i < 150; ++i)
                        bIsClick[i] = 0;
                    unk1d = 0;
                    break;
                case 1:
                    mMBOXUI->Set(1, mMESSAGE->Return(1328), aEmptyChar);
                    mPOINTER->Set(0);
                    mEDITBOX->Set(0);
                    for (i = 0; i < 150; ++i)
                        bIsClick[i] = 0;
                    unk1d = 0;
                    break;
                case 2:
                    mMBOXUI->Set(1, mMESSAGE->Return(1329), aEmptyChar);
                    break;
                case 3:
                    mMBOXUI->Set(1, mMESSAGE->Return(1330), aEmptyChar);
                    mPOINTER->Set(0);
                    mEDITBOX->Set(0);
                    for (i = 0; i < 150; ++i)
                        bIsClick[i] = 0;
                    unk1d = 0;
                    break;
                case 101:
                    mMBOXUI->Set(2, mMESSAGE->Return(703), aEmptyChar);
                    mSubMode = 2;
                    mTicks = 0;
                    break;
                case 102:
                    mMBOXUI->Set(2, mMESSAGE->Return(704), aEmptyChar);
                    mSubMode = 2;
                    mTicks = 0;
                    break;
                default:
                    mPOINTER->Set(0);
                    mEDITBOX->Set(0);
                    for (i = 0; i < 150; ++i)
                        bIsClick[i] = 0;
                    unk1d = 0;
                    break;
                }
            }
            else if (bIsClick[76])
            {
                bIsClick[76] = 0;
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[723], sX + 147, sY + 55, mX, mY))
                {
                    mPOINTER->Set(0);
                    mEDITBOX->Set(0);
                    for (i = 0; i < 150; ++i)
                        bIsClick[i] = 0;
                    unk1d = 0;
                }
            }
            return;
        }
        if (bOpenWebStorageState)
        {
            sXX = mMYINFO->mScreenXSize / 2;
            sX = sXX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3169]) / 2;
            sYY = mMYINFO->mScreenYSize / 2;
            sY = sYY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3169]) / 2;
            if (!bIsClick[77])
            {
                if (bIsClick[78])
                {
                    bIsClick[78] = 0;
                    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2789], sX + 229, sY + 165, mX, mY))
                    {
                        for (i = 0; i < 150; ++i)
                            bIsClick[i] = 0;
                        bOpenWebStorageState = 0;
                        uCurrentGiftPage = 0;
                        uMaxGiftPage = -1;
                    }
                }
                else if (bIsClick[79])
                {
                    bIsClick[79] = 0;
                    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], sX + 23, sY + 167, mX, mY) && uCurrentGiftPage > 0)
                        --uCurrentGiftPage;
                }
                else if (bIsClick[80])
                {
                    bIsClick[80] = 0;
                    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], sX + 121, sY + 167, mX, mY))
                    {
                        if (uCurrentGiftPage < 4)
                            ++uCurrentGiftPage;
                    }
                }
                return;
            }
            bIsClick[77] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3170], sX + 158, sY + 165, mX, mY))
                return;
            if (uMaxGiftPage != -1)
            {
                TW_WANT_GIFT_SEND(2, uMaxGiftPage, &tResult);
                switch (tResult)
                {
                case 0:
                    uMaxGiftPage = -1;
                    mMBOXUI->Set(1, mMESSAGE->Return(1355), aEmptyChar);
                    break;
                case 1:
                LABEL_95:
                    mMBOXUI->Set(1, mMESSAGE->Return(1356), aEmptyChar);
                    break;
                case 2:
                LABEL_96:
                    mMBOXUI->Set(1, mMESSAGE->Return(1357), aEmptyChar);
                    break;
                case 101:
                LABEL_202:
                    mMBOXUI->Set(2, mMESSAGE->Return(708), aEmptyChar);
                    mSubMode = 2;
                    mTicks = 0;
                    break;
                case 102:
                LABEL_203:
                    mMBOXUI->Set(2, mMESSAGE->Return(709), aEmptyChar);
                    mSubMode = 2;
                    mTicks = 0;
                    break;
                default:
                    return;
                }
                return;
            }
        LABEL_199:
            mMBOXUI->Set(1, mMESSAGE->Return(1354), aEmptyChar);
            return;
        }
        if (bResetInputSecondPassword)
        {
            sXX = mMYINFO->mScreenXSize / 2;
            sX = sXX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2998]) / 2;
            sYY = mMYINFO->mScreenYSize / 2;
            sY = sYY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2998]) / 2;
            if (bIsClick[81])
            {
                bIsClick[81] = 0;
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], sX + 287, sY + 233, mX, mY))
                {
                    mCBOXUI->Set(41, mMESSAGE->Return(1467), aEmptyChar);
                }
                return;
            }
            if (bIsClick[82])
            {
                bIsClick[82] = 0;
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], sX + 360, sY + 233, mX, mY))
                {
                    mPOINTER->Set(0);
                    mEDITBOX->Set(0);
                    for (i = 0; i < 150; ++i)
                        bIsClick[i] = 0;
                    bResetInputSecondPassword = 0;
                    unk6 = 0;
                }
                return;
            }
        }
        if (mSelectType != 1)
        {
            if (mSelectType == 2)
            {
                sX = mMYINFO->mScreenXSize - 335;
                sY = 73;
                if (bIsClick[0])
                {
                    bIsClick[0] = 0;
                    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[41], sX + 115, sY + 78, mX, mY) && mMYINFO->mCreateAvatar.aPreviousTribe)
                    {
                        --mMYINFO->mCreateAvatar.aPreviousTribe;
                        mMYINFO->mCreateAvatar.aTribe = cimgui_GetTribe();
                        mMYINFO->mCreateAvatar.aGender = 0;
                        mMYINFO->mCreateAvatar.aHeadType = 0;
                        mMYINFO->mCreateAvatar.aFaceType = 0;
                        mCreateWeaponType = 0;
                        mActFrame = 0.0f;
                    }
                }
                else if (bIsClick[1])
                {
                    bIsClick[1] = 0;
                    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[42], sX + 196, sY + 78, mX, mY) && mMYINFO->mCreateAvatar.aPreviousTribe != 2)
                    {
                        ++mMYINFO->mCreateAvatar.aPreviousTribe;
                        mMYINFO->mCreateAvatar.aTribe = cimgui_GetTribe();
                        mMYINFO->mCreateAvatar.aGender = 0;
                        mMYINFO->mCreateAvatar.aHeadType = 0;
                        mMYINFO->mCreateAvatar.aFaceType = 0;
                        mCreateWeaponType = 0;
                        mActFrame = 0.0f;
                    }
                }
                else if (bIsClick[2])
                {
                    bIsClick[2] = 0;
                    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[41], sX + 115, sY + 102, mX, mY) && mMYINFO->mCreateAvatar.aGender)
                    {
                        --mMYINFO->mCreateAvatar.aGender;
                        mMYINFO->mCreateAvatar.aHeadType = 0;
                        mMYINFO->mCreateAvatar.aFaceType = 0;
                        mActFrame = 0.0f;
                    }
                }
                else if (bIsClick[3])
                {
                    bIsClick[3] = 0;
                    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[42], sX + 196, sY + 102, mX, mY) && mMYINFO->mCreateAvatar.aGender != 1)
                    {
                        ++mMYINFO->mCreateAvatar.aGender;
                        mMYINFO->mCreateAvatar.aHeadType = 0;
                        mMYINFO->mCreateAvatar.aFaceType = 0;
                        mActFrame = 0.0f;
                    }
                }
                else if (bIsClick[4])
                {
                    bIsClick[4] = 0;
                    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[41], sX + 115, sY + 126, mX, mY) && mMYINFO->mCreateAvatar.aHeadType)
                        --mMYINFO->mCreateAvatar.aHeadType;
                }
                else if (bIsClick[5])
                {
                    bIsClick[5] = 0;
                    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[42], sX + 196, sY + 126, mX, mY) && mMYINFO->mCreateAvatar.aHeadType != 6)
                        ++mMYINFO->mCreateAvatar.aHeadType;
                }
                else if (bIsClick[6])
                {
                    bIsClick[6] = 0;
                    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[41], sX + 115, sY + 150, mX, mY) && mMYINFO->mCreateAvatar.aFaceType)
                        --mMYINFO->mCreateAvatar.aFaceType;
                }
                else if (bIsClick[7])
                {
                    bIsClick[7] = 0;
                    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[42], sX + 196, sY + 150, mX, mY) && mMYINFO->mCreateAvatar.aFaceType != 2)
                        ++mMYINFO->mCreateAvatar.aFaceType;
                }
                else if (bIsClick[8])
                {
                    bIsClick[8] = 0;
                    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[41], sX + 115, sY + 174, mX, mY) && mCreateWeaponType)
                        --mCreateWeaponType;
                }
                else if (bIsClick[9])
                {
                    bIsClick[9] = 0;
                    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[42], sX + 196, sY + 174, mX, mY) && mCreateWeaponType != 2)
                        ++mCreateWeaponType;
                }
                else if (bIsClick[10])
                {
                    bIsClick[10] = 0;
                    if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], sX + 47, sY + 203, mX, mY))
                        return;

                    if (!GetWindowTextA(mEDITBOX->mDATA[2], mMYINFO->mCreateAvatar.aName, MAX_AVATAR_NAME_LENGTH))
                    {
                        mMBOXUI->Set(1, mMESSAGE->Return(38), aEmptyChar);
                        return;
                    }
                    if (!mUTIL->CheckNameString(mMYINFO->mCreateAvatar.aName))
                    {
                        mMBOXUI->Set(1, mMESSAGE->Return(39), aEmptyChar);
                        return;
                    }

                    if (mBADWORD->Compare(mMYINFO->mCreateAvatar.aName))
                    {
                        mMBOXUI->Set(1, mMESSAGE->Return(40), aEmptyChar);
                        return;
                    }

                    ZeroMemory(mMYINFO->mCreateAvatar.aEquip, sizeof(mMYINFO->mCreateAvatar.aEquip));
                    int weaponIdx = 0;
                    switch (mMYINFO->mCreateAvatar.aPreviousTribe)
                    {
                    case 0: weaponIdx = 5; break;
                    case 1: weaponIdx = 11; break;
                    case 2: weaponIdx = 17; break;
                    }
                    if (weaponIdx > 0)
                        weaponIdx += mCreateWeaponType;//5,6,7 11,12,13 17,18,19

                    mMYINFO->mCreateAvatar.aEquip[7][0] = weaponIdx;

                    for (i = 0; i < MAX_USER_AVATAR_NUM && strcmp(mMYINFO->mSelectAvt[i].aName, aEmptyChar); ++i)
                        ;
                    if (i == MAX_USER_AVATAR_NUM)
                    {
                        mMBOXUI->Set(1, mMESSAGE->Return(22), aEmptyChar);
                        return;
                    }

                    tAvatarPost = i;
                    TW_CREATE_AVATAR_SEND(tAvatarPost, &mMYINFO->mCreateAvatar, &tResult);
                    switch (tResult)
                    {
                    case 0:
                        mMBOXUI->Set(1, mMESSAGE->Return(41), aEmptyChar);
                        mPOINTER->Set(0);
                        mEDITBOX->Set(0);
                        for (i = 0; i < ARRAYSIZE(bIsClick); ++i)
                            bIsClick[i] = 0;
                        mSelectType = 1;
                        mSelectAvtIndex = tAvatarPost;
                        mActType = 0;
                        mActSort = 1;
                        mActFrame = 0.0f;
                        mActCoord[0] = 0.0f;
                        mActCoord[1] = 0.0f;
                        mActCoord[2] = 0.0f;
                        mActAngle[0] = 0.0f;
                        mActAngle[1] = 0.0f;
                        mActAngle[2] = 0.0f;
                        break;
                    case 1:
                        mMBOXUI->Set(2, mMESSAGE->Return(42), aEmptyChar);
                        mSubMode = 2;
                        mTicks = 0;
                        break;
                    case 2:
                        mMBOXUI->Set(1, mMESSAGE->Return(43), aEmptyChar);
                        break;
                    case 3:
                        mMBOXUI->Set(1, mMESSAGE->Return(701), aEmptyChar);
                        break;
                    case 101:
                        mMBOXUI->Set(2, mMESSAGE->Return(44), aEmptyChar);
                        mSubMode = 2;
                        mTicks = 0;
                        break;
                    case 102:
                        mMBOXUI->Set(2, mMESSAGE->Return(45), aEmptyChar);
                        mSubMode = 2;
                        mTicks = 0;
                        break;
                    }
                }
                else if (bIsClick[11])
                {
                    bIsClick[11] = 0;
                    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], sX + 149, sY + 203, mX, mY))
                    {
                        mPOINTER->Set(0);
                        mEDITBOX->Set(0);
                        for (i = 0; i < 150; ++i)
                            bIsClick[i] = 0;
                        mSelectType = 1;
                        mActType = 0;
                        mActSort = 1;
                        mActFrame = 0.0f;
                        mActCoord[0] = 0.0f;
                        mActCoord[1] = 0.0f;
                        mActCoord[2] = 0.0f;
                        mActAngle[0] = 0.0f;
                        mActAngle[1] = 0.0f;
                        mActAngle[2] = 0.0f;
                    }
                }
                else if (bIsClick[12])
                {
                    bIsClick[12] = 0;
                }
                else if (bIsClick[13])
                {
                    bIsClick[13] = 0;
                }
            }
            return;
        }
        sX = mMYINFO->mScreenXSize - 140;
        sY = mMYINFO->mScreenYSize - 301;
        if (bIsClick[0])
        {
            bIsClick[0] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[16], sX, sY, mX, mY) || mActSort == 3)
                return;
            if (mSelectAvtIndex != -1)
            {
                if (!mUTIL->CheckNameString(mMYINFO->mSelectAvt[mSelectAvtIndex].aName))
                {
                    mMBOXUI->Set(1, mMESSAGE->Return(1856), aEmptyChar);
                    return;
                }
                mActType = 2 * mFACTOR->GetWeaponClass(mMYINFO->mSelectAvt[mSelectAvtIndex].aEquip);
                mActSort = 3;
                mActFrame = 0.0f;
                v62 = mGDATA->ReturnCharacterSound(mMYINFO->mSelectAvt[mSelectAvtIndex].aPreviousTribe, mMYINFO->mSelectAvt[mSelectAvtIndex].aGender, mActType, mActSort, 1, 0, 0);
                GSOUND::Play(v62, 0, 100, 1);
                return;
            }
            goto LABEL_365;
        }
        if (bIsClick[1])
        {
            bIsClick[1] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[19], sX, sY + 37, mX, mY) && mActSort != 3)
            {
                for (i = 0; i < MAX_USER_AVATAR_NUM && strcmp(mMYINFO->mSelectAvt[i].aName, aEmptyChar); ++i)
                    ;
                if (i == MAX_USER_AVATAR_NUM)
                {
                    mMBOXUI->Set(1, mMESSAGE->Return(22), aEmptyChar);
                }
                else if (mWorldIndex != 40 || mMYINFO->mServerType)
                {
                    mPOINTER->Set(0);
                    mEDITBOX->SetStringAndFocusA(3, aEmptyChar);
                    for (i = 0; i < 150; ++i)
                        bIsClick[i] = 0;
                    mSelectType = 2;
                    mCreateWeaponType = 0;
                    mMYINFO->mCreateAvatar.aName[0] = 0;
                    mMYINFO->mCreateAvatar.aPreviousTribe = rand() % 3;
                    mMYINFO->mCreateAvatar.aTribe = mMYINFO->mCreateAvatar.aPreviousTribe;
                    mMYINFO->mCreateAvatar.aGender = 0;
                    mMYINFO->mCreateAvatar.aHeadType = 0;
                    mMYINFO->mCreateAvatar.aFaceType = 0;
                    mActType = 0;
                    mActSort = 1;
                    mActFrame = 0.0f;
                    mActCoord[0] = 0.0f;
                    mActCoord[1] = 0.0f;
                    mActCoord[2] = 0.0f;
                    mActAngle[0] = 0.0f;
                    mActAngle[1] = 0.0f;
                    mActAngle[2] = 0.0f;
                }
                else
                {
                    mMBOXUI->Set(1, mMESSAGE->Return(2163), aEmptyChar);
                }
            }
            return;
        }
        if (bIsClick[2])
        {
            bIsClick[2] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[22], CHAR_DEL_POS_X, CHAR_DEL_POS_Y, mX, mY) || mWorldIndex == 60 || mActSort == 3)
                return;
            if (mSelectAvtIndex != -1)
            {
                mCBOXUI->Set(2, mMESSAGE->Return(49), aEmptyChar);
                return;
            }
            goto LABEL_365;
        }
        #ifdef USE_CHANGE_AVATAR_NAME
        if (bIsClick[3])
        {
            bIsClick[3] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1812], sX, sY + 111, mX, mY) || mWorldIndex == 60 || mActSort == 3)
                return;
            if (mSelectAvtIndex != -1)
            {
                int v107 = 0;
                int v106 = 0;
                if (mUTIL->CheckNameString(mMYINFO->mSelectAvt[mSelectAvtIndex].aName))
                {
                    if ( !mINVENUI->CheckIsInInventoryForLogin(mSelectAvtIndex, 1133, &v107, &v106) && !mINVENUI->CheckIsInInventoryForLogin(mSelectAvtIndex, 8424, &v107, &v106) )
                    {
                        mMBOXUI->Set(1, mMESSAGE->Return(1325), aEmptyChar);
                        return;
                    }
                    if (mPLAY->mWorldInfo.mTribeVoteState[0] || mPLAY->mWorldInfo.mTribeVoteState[1] || mPLAY->mWorldInfo.mTribeVoteState[2] || mPLAY->mWorldInfo.mTribeVoteState[3])
                    {
                        for (int j = 0; j < MAX_TRIBE_VOTE_AVATAR_NUM; ++j)
                        {
                            if (!strcmp(mPLAY->mTribeInfo.mTribeVoteName[mMYINFO->mUseAvatar.aTribe][j], mMYINFO->mUseAvatar.aName))
                            {
                                mMBOXUI->Set(1, mMESSAGE->Return(1524), aEmptyChar);
                                return;
                            }
                        }
                    }
                }
                if (!strcmp(mMYINFO->mSelectAvt[mSelectAvtIndex].aGuildName, aEmptyChar))
                {
                    mPOINTER->Set(0);
                    mEDITBOX->Set(18);
                    SetWindowTextA(mEDITBOX->mDATA[17], aEmptyChar);
                    for (i = 0; i < 150; ++i)
                        bIsClick[i] = 0;
                    unk1d = 1;
                }
                else
                {
                    mMBOXUI->Set(1, mMESSAGE->Return(1326), aEmptyChar);
                }
                return;
            }
            goto LABEL_365;
        }
        #endif
        if (bIsClick[4])
        {
            bIsClick[4] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1925], sX, sY + 148, mX, mY) || mWorldIndex == 60)
                return;
            if (mWorldIndex != 40)
            {
                if (mActSort != 3)
                {
                    memset(mMYINFO->mGiftItem, 0, sizeof(mMYINFO->mGiftItem));
                    TW_GIFT_INFO_SEND(&tResult);
                    switch (tResult)
                    {
                    case 0:
                        mPOINTER->Set(0);
                        mEDITBOX->Set(0);
                        for (i = 0; i < 150; ++i)
                            bIsClick[i] = 0;
                        mGiftType = 1;
                        unka1a = 1;
                        break;
                    case 1:
                        mPOINTER->Set(0);
                        mEDITBOX->Set(0);
                        for (i = 0; i < 150; ++i)
                            bIsClick[i] = 0;
                        mGiftType = 1;
                        unka1a = 1;
                        break;
                    case 2:
                        mPOINTER->Set(0);
                        mEDITBOX->Set(0);
                        for (i = 0; i < 150; ++i)
                            bIsClick[i] = 0;
                        mGiftType = 1;
                        unka1a = 1;
                        break;
                    case 101:
                        mMBOXUI->Set(2, mMESSAGE->Return(44), aEmptyChar);
                        break;
                    case 102:
                        mMBOXUI->Set(2, mMESSAGE->Return(45), aEmptyChar);
                        break;
                    default:
                        return;
                    }
                }
                return;
            }
        }
        else
        {
            if (bIsClick[5])
            {
                bIsClick[5] = 0;
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[963], sX, sY + 185, mX, mY) && mActSort != 3)
                {
                    mNETWORK->CLOSE();
                    mMainMode = 2;
                    mSubMode = 0;
                    mTicks = 0;
                }
                return;
            }
            if (bIsClick[6])
            {
                bIsClick[6] = 0;
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[25], sX, sY + 222, mX, mY) && mActSort != 3)
                {
                    mCBOXUI->Set(1, mMESSAGE->Return(1), aEmptyChar);
                }
                return;
            }
            if ((mWorldIndex == 50 || mWorldIndex == 40) && bIsClick[7])
            {
                bIsClick[7] = 0;
                if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3086], sX, sY - 37, mX, mY) || mActSort == 3)
                    return;
                if (mSelectAvtIndex != -1)
                {
                    if (mWorldIndex != 40)
                        goto LABEL_335;
                    if (mMYINFO->mSelectAvt[mSelectAvtIndex].aLevel2 < 1)
                    {
                        mMBOXUI->Set(1, mMESSAGE->Return(2540), aEmptyChar);
                        return;
                    }
                    for (i = 0; i < 10; ++i)
                    {
                        if (strcmp(mMYINFO->mSelectAvt[mSelectAvtIndex].aFriend[i], aEmptyChar))
                        {
                            mMBOXUI->Set(1, mMESSAGE->Return(1266), aEmptyChar);
                            return;
                        }
                    }
                    if (strcmp(mMYINFO->mSelectAvt[mSelectAvtIndex].aTeacher, aEmptyChar))
                    {
                        mMBOXUI->Set(1, mMESSAGE->Return(1267), aEmptyChar);
                        return;
                    }
                    if (!strcmp(mMYINFO->mSelectAvt[mSelectAvtIndex].aStudent, aEmptyChar))
                    {
                    LABEL_335:
                        if (!strcmp(mMYINFO->mSelectAvt[mSelectAvtIndex].aGuildName, aEmptyChar))
                        {
                            for (i = 0; i < 150; ++i)
                                bIsClick[i] = 0;
                            bTransferState = 1;
                            mTransferIndex = 0;
                        }
                        else
                        {
                            mMBOXUI->Set(1, mMESSAGE->Return(1265), aEmptyChar);
                        }
                    }
                    else
                    {
                        mMBOXUI->Set(1, mMESSAGE->Return(1268), aEmptyChar);
                    }
                    return;
                }
            LABEL_365:
                mMBOXUI->Set(1, mMESSAGE->Return(47), aEmptyChar);
                return;
            }
            if (bIsClick[8])
            {
                bIsClick[8] = 0;
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3166], 15, 332, mX, mY) && mWorldIndex != 60 && mWorldIndex != 40 && mActSort != 3)
                {
                    for (i = 0; i < 150; ++i)
                        bIsClick[i] = 0;
                    bOpenWebStorageState = 1;
                    uCurrentGiftPage = 0;
                    uMaxGiftPage = -1;
                }
                return;
            }
            if (bIsClick[85])
            {
                bIsClick[85] = 0;
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4116], 15, 368, mX, mY) && mActSort != 3)
                {
                    for (i = 0; i < 150; ++i)
                        bIsClick[i] = 0;
                    sub_527D50();
                }
                return;
            }
            if (mWorldIndex != 40)
                return;
            if (!bIsClick[9])
                return;
            bIsClick[9] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3192], 15, 404, mX, mY) || mWorldIndex == 60)
                return;
            if (mWorldIndex != 40)
            {
                if (mActSort == 3)
                    return;
                if (mSelectAvtIndex != -1)
                {
                    v102 = 0;
                    v103 = 0;
                    if (strncmp(mMYINFO->uID, "KD", 2)==0)
                        goto LABEL_396;
                    for (i = 0; i < MAX_INVENTORY_PAGE_NUM; ++i)
                    {
                        for (k = 0; k < MAX_INVENTORY_SLOT_NUM; ++k)
                        {
                            if (mMYINFO->mSelectAvt[mSelectAvtIndex].aInventory[i][k][0] == 1172)
                            {
                                v102 = 1;
                            }
                            else if (mMYINFO->mSelectAvt[mSelectAvtIndex].aInventory[i][k][0])
                            {
                                v103 = 1;
                            }
                        }
                    }
                    if (v103)
                        goto LABEL_395;
                    v104 = 0;
                    for (i = 0; i < MAX_STORE_ITEM_PAGE_NUM; ++i)
                    {
                        for (k = 0; k < MAX_STORE_ITEM_SLOT_NUM; ++k)
                        {
                            if (mMYINFO->mSelectAvt[mSelectAvtIndex].aStoreItem[i][k][0])
                                v104 = 1;
                        }
                    }
                    if (v104)
                        goto LABEL_395;
                    for (i = 0; i < MAX_PET_BAG_SLOT_NUM; ++i)
                    {
                        if (mMYINFO->mSelectAvt[mSelectAvtIndex].aPetBag[i])
                            v104 = 1;
                    }
                    if (v104)
                    {
                    LABEL_395:
                        mMBOXUI->Set(1, mMESSAGE->Return(1797), aEmptyChar);
                    }
                    else
                    {
                    LABEL_396:
                        if (v102)
                        {
                            mPOINTER->Set(0);
                            mEDITBOX->Set(19);
                            SetWindowTextA(mEDITBOX->mDATA[18], aEmptyChar);
                            for (i = 0; i < ARRAYSIZE(bIsClick); ++i)
                                bIsClick[i] = 0;
                            bResetInputSecondPassword = 1;
                            unk6 = 1;
                        }
                        else
                        {
                            mMBOXUI->Set(1, mMESSAGE->Return(1462), aEmptyChar);
                        }
                    }
                    return;
                }
                goto LABEL_365;
            }
        }
        mMBOXUI->Set(1, mMESSAGE->Return(110), aEmptyChar);
        return;
    }
    switch (mSecondPasswordType)
    {
    case 1:
        sXX = mMYINFO->mScreenXSize / 2;
        sX = sXX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2387]) / 2;
        sYY = mMYINFO->mScreenYSize / 2;
        sY = sYY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2387]) / 2;
        if (bIsClick[51])
        {
            bIsClick[51] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2390], sX + 158, sY + 299, mX, mY))
                return;
            if (mInputNum[0] < 4 || mInputNum[1] < 4)
                goto LABEL_32;
            if (strcmp(aInputText[0], aInputText[1]))
                goto LABEL_13;
            TW_CREATE_MOUSE_PASSWORD_SEND(aInputText[0], &tResult);
            switch (tResult)
            {
            case 0:
                mMBOXUI->Set(1, mMESSAGE->Return(622), mMESSAGE->Return(623));
                mSecondPasswordState = 0;
                for (i = 0; i < 3 && !strcmp(mMYINFO->mSelectAvt[i].aName, aEmptyChar); ++i)
                    ;
                if (i >= 3)
                    mSelectState = 1;
                break;
            case 1:
                mMBOXUI->Set(2, mMESSAGE->Return(619), aEmptyChar);
                mSubMode = 2;
                mTicks = 0;
                break;
            case 101:
                mMBOXUI->Set(2, mMESSAGE->Return(620), aEmptyChar);
                mSubMode = 2;
                mTicks = 0;
                break;
            case 102:
                mMBOXUI->Set(2, mMESSAGE->Return(621), aEmptyChar);
                mSubMode = 2;
                mTicks = 0;
                break;
            default:
                return;
            }
        }
        else if (bIsClick[52])
        {
            bIsClick[52] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2391], sX + 212, sY + 299, mX, mY))
            {
                mMYINFO->mWarningDisplayState = 0;
                mApp->hAbortProgram = 1;
            }
        }
        break;
    case 2:
        sXX = mMYINFO->mScreenXSize / 2;
        sX = sXX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2388]) / 2;
        sYY = mMYINFO->mScreenYSize / 2;
        sY = sYY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2388]) / 2;
        if (bIsClick[51])
        {
            bIsClick[51] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2390], sX + 158, sY + 299, mX, mY))
                return;
            if (mInputNum[0] < 4)
                goto LABEL_32;
            TW_LOGIN_MOUSE_PASSWORD_SEND(aInputText[0], &tResult);
            switch (tResult)
            {
            case 0:
                mSecondPasswordState = 0;
                for (i = 0; i < MAX_AVATAR_NAME_LENGTH && !strcmp(mMYINFO->mSelectAvt[i].aName, aEmptyChar); ++i)
                    ;
                if (i >= MAX_AVATAR_NAME_LENGTH)
                    mSelectState = 1;
                break;
            case 1:
                if (++mSecondLoginTryNum == 3)
                {
                    mApp->hAbortProgram = 1;
                }
                else
                {
                LABEL_43:
                    mMBOXUI->Set(1, mMESSAGE->Return(624), aEmptyChar);
                    mSecondPasswordInputIndex = 0;
                    mInputNum[0] = 0;
                    strcpy(aInputText[0], aEmptyChar);
                }
                break;
            case 101:
                mMBOXUI->Set(2, mMESSAGE->Return(625), aEmptyChar);
                mSubMode = 2;
                mTicks = 0;
                break;
            case 102:
                mMBOXUI->Set(2, mMESSAGE->Return(626), aEmptyChar);
                mSubMode = 2;
                mTicks = 0;
                break;
            default:
                return;
            }
        }
        else if (bIsClick[52])
        {
            bIsClick[52] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2391], sX + 212, sY + 299, mX, mY))
                mApp->hAbortProgram = 1;
        }
        else if (bIsClick[53])
        {
            bIsClick[53] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2392], sX + 104, sY + 299, mX, mY))
            {
                mSecondPasswordType = 3;
                mSecondPasswordInputIndex = 0;
                mInputNum[0] = 0;
                mInputNum[1] = 0;
                mInputNum[2] = 0;
                strcpy(aInputText[0], aEmptyChar);
                strcpy(aInputText[1], aEmptyChar);
                strcpy(aInputText[2], aEmptyChar);
            }
        }
        break;
    case 3:
        sXX = mMYINFO->mScreenXSize / 2;
        sX = sXX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2389]) / 2;
        sYY = mMYINFO->mScreenYSize / 2;
        sY = sYY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2389]) / 2;
        if (bIsClick[51])
        {
            bIsClick[51] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2390], sX + 158, sY + 299, mX, mY))
                return;
            if (mInputNum[0] < 4 || mInputNum[1] < 4 || mInputNum[2] < 4)
            {
            LABEL_32:
                mMBOXUI->Set(1, mMESSAGE->Return(617), aEmptyChar);
                return;
            }
            if (!strcmp(aInputText[1], aInputText[2]))
            {
                TW_CHANGE_MOUSE_PASSWORD_SEND(aInputText[0], aInputText[1], &tResult);
                switch (tResult)
                {
                case 0:
                    mMBOXUI->Set(1, mMESSAGE->Return(627), mMESSAGE->Return(623));
                    mSecondPasswordState = 0;
                    for (i = 0; i < MAX_AVATAR_NAME_LENGTH && !strcmp(mMYINFO->mSelectAvt[i].aName, aEmptyChar); ++i)
                        ;
                    if (i >= MAX_AVATAR_NAME_LENGTH)
                        mSelectState = 1;
                    break;
                case 1:
                    if (++mSecondLoginTryNum != 3)
                        goto LABEL_43;
                    mApp->hAbortProgram = 1;
                    break;
                case 2:
                    mMBOXUI->Set(2, mMESSAGE->Return(628), aEmptyChar);
                    mSubMode = 2;
                    mTicks = 0;
                    break;
                case 101:
                    mMBOXUI->Set(2, mMESSAGE->Return(629), aEmptyChar);
                    mSubMode = 2;
                    mTicks = 0;
                    break;
                case 102:
                    mMBOXUI->Set(2, mMESSAGE->Return(630), aEmptyChar);
                    mSubMode = 2;
                    mTicks = 0;
                    break;
                default:
                    return;
                }
                return;
            }
        LABEL_13:
            mMBOXUI->Set(1, mMESSAGE->Return(618), aEmptyChar);
            return;
        }
        if (bIsClick[52])
        {
            bIsClick[52] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2391], sX + 212, sY + 299, mX, mY))
            {
                mSecondPasswordType = 2;
                mSecondPasswordInputIndex = 0;
                mInputNum[0] = 0;
                strcpy(aInputText[0], aEmptyChar);
            }
        }
        break;
    }
}

void MAIN::DrawAvatarInfo(int tDrawSort, int tSelectOrCreate, AVATAR_INFO *avt, int tType, int tSort, float tFrame, float tCoord[3], float tAngle[3] )
{
    GMOBJECT* v1a = NULL;
    float fDummyCoord[3] = {0,0,0};
    int tMobFrameNum = 0;
    float tA[3] = {0,0,0};
    float tL[3] = {0,0,0};
    //int tReinforcement;
    //int tIsValue;
    //int tLastSet;
    ITEM_INFO* tCape;
    ITEM_INFO* tArmor;
    ITEM_INFO* tBoot;
    ITEM_INFO* tWeapon;
    ITEM_INFO* tPet;
    ITEM_INFO* tDeco1;
    ITEM_INFO* tDeco2;
    ITEM_INFO* tDeco3;
    ITEM_INFO* tDeco4;
    GMOTION* tMOTION;

//    int a2[MAX_EQUIP_SLOT_NUM][2];

    int aPreviousTribe = avt->aPreviousTribe;
    int aTribe = avt->aTribe;
    int aGender = avt->aGender;
    int aHeadType = avt->aHeadType;
    int aFaceType = avt->aFaceType;

    if ( tSelectOrCreate == CREATION )
    {
        //tMOTION = mGDATA->ReturnCharacterMotion( aPreviousTribe, aGender, tType, tSort, 1, 0, 0 );

        #ifdef LNW33
        int tWeaponId = 0;

        if(mCreateWeaponType==0)
            tWeaponId = aPreviousTribe == 0 ? 15136 : aPreviousTribe == 1 ? 35136 : 55136;
        else if (mCreateWeaponType == 1)
            tWeaponId = aPreviousTribe == 0 ? 15158 : aPreviousTribe == 1 ? 35158 : 55158;
        else if (mCreateWeaponType == 2)
            tWeaponId = aPreviousTribe == 0 ? 15180 : aPreviousTribe == 1 ? 35180 : 55180;
        int tArmorId = 15202 + ( aPreviousTribe * 20000 );
        int tBootId = 15224 + ( aPreviousTribe * 20000 );
//        tWeapon = mITEM->Search( tWeaponId );
//        tArmor = mITEM->Search( tArmorId );
//        tBoot = mITEM->Search( tBootId );


        #else
        int tWeaponId = /*88125;//88101;//88025;//88001;*/87077;
        int tArmorId = /*88128;//88104;//88028;//88004;*/87080;
        int tBootId = /*88130;//88106;//88030;//88006;*/87082;
        int tAdd = /*8;*/22;
//        tWeapon = mITEM->Search( tWeaponId + ( tAdd * aPreviousTribe ) + mCreateWeaponType );
//        tArmor = mITEM->Search( tArmorId + ( tAdd * aPreviousTribe ) );
//        tBoot = mITEM->Search( tBootId + ( tAdd * aPreviousTribe ) );
        #endif

//        tCape = mITEM->Search( 1403 );
//
//        if( !tWeapon || !tArmor || !tBoot )
//            return;
//
//        a2[EWEAPON][0] = tWeapon->iIndex;
//        
//        tMOTION = mGDATA->ReturnCharacterMotion(aPreviousTribe, aGender,
//            (2 * mFACTOR->GetWeaponClass2(a2)) + 1, //tType, 
//            1,//tSort, 
//            1, 0, 0 , 0 );
//
//        int v47 = tMOTION->GetTotalFrameNum(1);
//        if ( v47 > 0 )
//        {
//            tFrame = my.GetNewFrame( v47 );
//        }
//        //if( tAngle[1] < 360.f )
//        //{
//        //    tAngle[1] += 1.f;
//        //}
//        //else
//        //{
//        //    tAngle[1] = 0.f;
//        //}
//        GSOBJECT::DisplaySObject(&mGDATA->mFACE[aPreviousTribe][aGender][aFaceType], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
//        GSOBJECT::DisplaySObject(&mGDATA->mHAIR[aPreviousTribe][aGender][aHeadType], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
//
//        if(aTribe==3)
//        GSOBJECT::DisplaySObject(&mGDATA->nBODY[aPreviousTribe][aGender][tArmor->iDataNumber3D], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
//        else
//        GSOBJECT::DisplaySObject(&mGDATA->mBODY[aPreviousTribe][aGender][tArmor->iDataNumber3D], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
//
//        if (aTribe == 3)
//        GSOBJECT::DisplaySObject(&mGDATA->nFOOT[aPreviousTribe][aGender][tBoot->iDataNumber3D], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
//        else
//        GSOBJECT::DisplaySObject(&mGDATA->mFOOT[aPreviousTribe][aGender][tBoot->iDataNumber3D], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
//
//        GSOBJECT::DisplaySObject(&mGDATA->mCAPE[aPreviousTribe][aGender][tCape->iDataNumber3D-1], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
//        switch (mCreateWeaponType)
//        {
//        case 0:
//            GSOBJECT::DisplaySObject(&mGDATA->mWEAPON1[aPreviousTribe][aGender][tWeapon->iDataNumber3D - 1], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
//            break;
//        case 1:
//            GSOBJECT::DisplaySObject(&mGDATA->mWEAPON2[aPreviousTribe][aGender][tWeapon->iDataNumber3D - 1], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
//            break;
//        case 2:
//            GSOBJECT::DisplaySObject(&mGDATA->mWEAPON3[aPreviousTribe][aGender][tWeapon->iDataNumber3D - 1], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
//            if (aPreviousTribe == 0)
//            {
//                memset(tA, 0, 12u);
//                GSOBJECT::GetSObjectCoord(mGDATA->mSKEL[aPreviousTribe][aGender], 2, tL, tFrame, tCoord, tAngle[1], tMOTION, 1);
//                GMOBJECT::DisplayMObject(&mGDATA->mMOB_005[27], tDrawSort, 0.0f, tL, tA, 0);
//                GSOBJECT::GetSObjectCoord(mGDATA->mSKEL[aPreviousTribe][aGender], 3, tL, tFrame, tCoord, tAngle[1], tMOTION, 1);
//                GMOBJECT::DisplayMObject(&mGDATA->mMOB_005[27], tDrawSort, 0.0f, tL, tA, 0);
//            }
//            else if (aPreviousTribe == 2)
//            {
//                memset(tA, 0, 12u);
//                GSOBJECT::GetSObjectCoord(mGDATA->mSKEL[aPreviousTribe][aGender], 2, tL, tFrame, tCoord, tAngle[1], tMOTION, 1);
//                GMOBJECT::DisplayMObject(&mGDATA->mMOB_005[28], tDrawSort, 0.0f, tL, tA, 0);
//            }
//            break;
//        }
//        
//        #ifndef LNW33
//        v1a = &mGDATA->mMOB_005[206];
//        if (v1a)
//        {
//            tMobFrameNum = GMOBJECT::GetTotalFrameNum(v1a, 0);
//            if (tMobFrameNum > 0)
//            {
//                GSOBJECT::GetSObjectCoord(mGDATA->mSKEL[aPreviousTribe][aGender], 4, fDummyCoord, tFrame, tCoord, tAngle[1], tMOTION, 1);
//                tA[0] = 0.0f;
//                tA[1] = tAngle[1];
//                tA[2] = 0.0f;
//                GMOBJECT::DisplayMObject(v1a, tDrawSort, my.GetNewFrame(tMobFrameNum), fDummyCoord, tA, 0);
//            }
//        }
//        #endif
//
//        //GSOBJECT_OLD::DisplaySObject(&mGDATA->mENCHANT[aPreviousTribe][aGender][tWeapon->iType+1][tWeapon->iSort - 1][3], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
//        mGDATA->mENCHANT[aPreviousTribe][aGender][tWeapon->iType - 1][tWeapon->iSort - 1][8].DisplaySObject(tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
//        return;

        avt->aEquip[1][0] = 1403;
        avt->aEquip[2][0] = tArmorId;
        avt->aEquip[5][0] = tBootId;
        avt->aEquip[7][0] = tWeaponId;
        avt->aEquip[7][2] = 50;
        avt->aEquip[8][0] = 0;
        avt->aEquip[9][0] = avt->aEquip[10][0] = avt->aEquip[11][0] = avt->aEquip[12][0] = 0;
        mActType = tType = (2 * mFACTOR->GetWeaponClass(avt->aEquip)) + 1;
        mActSort = tSort = 1;
        avt->aRebirthNum = 0;
        avt->aHalo = 0;
        avt->aSpecialState = 0;
        mActFrame = tFrame;
        memcpy(mActCoord, tCoord, 12);
        memcpy(mActAngle, tAngle, 12);
    }
    tCape = mITEM->Search(avt->aEquip[1][0]);
    tArmor = mITEM->Search(avt->aEquip[2][0]);
    tBoot = mITEM->Search(avt->aEquip[5][0]);
    tWeapon = mITEM->Search(avt->aEquip[7][0]);
    tPet = mITEM->Search(avt->aEquip[8][0]);
    tDeco1 = mITEM->Search(avt->aEquip[9][0]);
    tDeco2 = mITEM->Search(avt->aEquip[10][0]);
    tDeco3 = mITEM->Search(avt->aEquip[11][0]);
    tDeco4 = mITEM->Search(avt->aEquip[12][0]);
    tMOTION = mGDATA->ReturnCharacterMotion(aPreviousTribe, aGender, tType, tSort, 1, 0, 0, 0);

    //Draw Pet
    if (tPet)
    {
        char tString[1000];
        if (tPet->iSort == 22)
        {
            mGXD->BeginFor2D();
            int uuX = 200;
            int uuY = 20;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1050], uuX, uuY);
            if ( avt->aEquip[8][1] > 0)
            {
                int v469 = int((float)avt->aEquip[8][1] * 42.0f / 100.0f) + 1051;
                if (v469 > 1093)
                    v469 = 1093;
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[v469], uuX + 82, uuY + 5);
            }
            sprintf( tString, "%d/100", avt->aEquip[8][1]);
            mUTIL->DrawFont2D( tString, uuX + 168 - mUTIL->ReturnStringLength(tString), uuY + 5, 1);
            float v466 = mPET->ReturnGrowPercent( avt->aEquip[8][0], avt->aEquip[8][2] );
            if (avt->aEquip[8][2] > 0)
            {
                int v469 = int((float)v466 * 42.0f / 100.0f) + 1094;
                if (v469 > 1136)
                    v469 = 1136;
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[v469], uuX + 82, uuY + 18);
            }
            sprintf( tString, "%.3f", v466);
            mUTIL->DrawFont2D(tString, uuX + 168 - mUTIL->ReturnStringLength(tString), uuY + 18, 1);
            uuY += GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[1050]);
            mGXD->EndFor2D();
        }

        int v54 = (int)mPET->ReturnGrowStep(avt->aEquip[8][0], avt->aEquip[8][2]);
        if (!mPET->CheckPetGrow(avt->aEquip[8][0], avt->aEquip[8][1]))
            v54 = 5;
        int v228 = mUTIL->ReturnItemSort(avt->aEquip[8][0]);
        if (v228 == 5 || v228 == 6 || v228 == 10)
            v54 = 0;

        BOOL tLoadSort = 1;
        float pCoord[3] = {0};
        int tDataNumber3D = tPet->iDataNumber3D - 1;
        GMOTION* tPetMotion;
        int v47 = 0;
        pCoord[0] = -7.0f;
        pCoord[1] = 13.0f;
        pCoord[2] = 0.0f;
        tPetMotion = mGDATA->GetPetMotion( tDataNumber3D, v54, 0 );
        v47 = tPetMotion->GetTotalFrameNum(tLoadSort);
        if (v47 > 0)
        {
            float tScale[3] = {1,1,1};
            //GSOBJECT::DisplaySObject(&mGDATA->mPET[tDataNumber3D][v54][0], tDrawSort, GetNewFrame4(v47), cCoord, tAngle[1], 10.0f, tPetMotion, tLoadSort);
            mGDATA->DrawPet( tDataNumber3D, v54, 0, tDrawSort, my.GetNewFrame(v47), tScale, pCoord, tAngle[1], 10.0f, tPetMotion, tLoadSort );
        }
    }

    AVATAR_OBJECT* This = &mPLAY->mAVATAR_OBJECT[0];
    memset(This, 0, sizeof(*This));

    This->mCheckValidState = TRUE;
    This->mDATA.aVisibleState = TRUE;
    This->mDATA.aSpecialState = avt->aSpecialState;
    This->mDATA.aAnimalNumber = 0;
    This->mDATA.aAnimalAbsorbState = 0;
    This->mDATA.aCostumeNumber = 0;
    This->mDATA.aCostumeState = 0;
    for (int i = 0; i < MAX_EQUIP_SLOT_NUM; i++)
    {
        This->mDATA.aEquipForView[i][0] = avt->aEquip[i][0];
        This->mDATA.aEquipForView[i][1] = avt->aEquip[i][2];
    }
    This->mDATA.aEquipForView[8][0] = 0;
    This->mDATA.aAction.aType = mActType;
    This->mDATA.aAction.aSort = mActSort;
    This->mDATA.aAction.aFrame = mActFrame;
    memcpy( This->mDATA.aAction.aLocation, mActCoord, sizeof(mActCoord) );
    This->mDATA.aAction.aFront = mActAngle[1];
    This->mDATA.aTribe = aTribe;
    This->mDATA.aPreviousTribe = aPreviousTribe;
    This->mDATA.aHeadType = aHeadType;
    This->mDATA.aFaceType = aFaceType;
    This->mDATA.aGender = aGender;
    This->mDATA.aHalo = avt->aHalo;
    This->mDATA.aRebirthNum = avt->aRebirthNum;
    This->mDATA.aLevel1 = 1;
    This->mDATA.aLevel2 = 0;
    This->mDATA.aPartyName[0] = 0;

    if (avt->aCostumeIndex >= MAX_AVATAR_COSTUME_NUM)
    {
        This->mDATA.aCostumeNumber = avt->aCostume[avt->aCostumeIndex % MAX_AVATAR_COSTUME_NUM];
    }

    mPLAY->mAVATAR_OBJECT[0].Draw(tDrawSort, 0, dTime4);
    return;
    //old draw
    //int v9; // [esp+4Ch] [ebp-B0h]
    //float v13[3]; // [esp+60h] [ebp-9Ch] BYREF
    //float v14[3]; // [esp+6Ch] [ebp-90h] BYREF
    //GMOBJECT* v15; // [esp+78h] [ebp-84h]
    //int v16; // [esp+7Ch] [ebp-80h]
    //float v17; // [esp+80h] [ebp-7Ch]
    //if (avt->aTribe == 3)
    //{
    //    if (tArmor && aGender == 1)
    //    {
    //        if (tArmor->iDataNumber3D != 37 && tArmor->iDataNumber3D != 39)
    //            GSOBJECT::DisplaySObject(mGDATA->nHAT[avt->aPreviousTribe][aGender], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //    }
    //    else
    //    {
    //        GSOBJECT::DisplaySObject(mGDATA->nHAT[avt->aPreviousTribe][aGender], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //    }
    //}
    //if (avt->aSpecialState != 1)
    //{
    //    if (tArmor && aGender == 1)
    //    {
    //        if (tArmor->iDataNumber3D != 37 && tArmor->iDataNumber3D != 39)
    //            GSOBJECT::DisplaySObject(&mGDATA->mHAIR[avt->aPreviousTribe][aGender][avt->aHeadType], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //    }
    //    else
    //    {
    //        GSOBJECT::DisplaySObject(&mGDATA->mHAIR[avt->aPreviousTribe][aGender][avt->aHeadType], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //    }
    //}
    //GSOBJECT::DisplaySObject(&mGDATA->mFACE[avt->aPreviousTribe][aGender][avt->aFaceType], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //if (tArmor)
    //{
    //    if (avt->aTribe == 3 && GSOBJECT::Load(&mGDATA->nBODY[avt->aPreviousTribe][aGender][tArmor->iDataNumber3D], 1))
    //        GSOBJECT::DisplaySObject(&mGDATA->nBODY[avt->aPreviousTribe][aGender][tArmor->iDataNumber3D], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //    else
    //        GSOBJECT::DisplaySObject(&mGDATA->mBODY[avt->aPreviousTribe][aGender][tArmor->iDataNumber3D], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //}
    //else
    //{
    //    GSOBJECT::DisplaySObject(mGDATA->mBODY[avt->aPreviousTribe][aGender], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //}
    //if (tBoot)
    //{
    //    if (avt->aTribe == 3 && GSOBJECT::Load(&mGDATA->nFOOT[avt->aPreviousTribe][aGender][tBoot->iDataNumber3D], 1))
    //        GSOBJECT::DisplaySObject(&mGDATA->nFOOT[avt->aPreviousTribe][aGender][tBoot->iDataNumber3D], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //    else
    //        GSOBJECT::DisplaySObject(&mGDATA->mFOOT[avt->aPreviousTribe][aGender][tBoot->iDataNumber3D], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //}
    //else
    //{
    //    GSOBJECT::DisplaySObject(mGDATA->mFOOT[avt->aPreviousTribe][aGender], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //}
    //if (tDeco1)
    //{
    //    if (avt->aTribe == avt->aPreviousTribe)
    //        GSOBJECT::DisplaySObject(&mGDATA->mDECO1[avt->aPreviousTribe][aGender][tDeco1->iDataNumber3D-1], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //    else
    //        GSOBJECT::DisplaySObject(&mGDATA->nDECO1[avt->aPreviousTribe][aGender][tDeco1->iDataNumber3D-1], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //}
    //if (tDeco2)
    //{
    //    if (avt->aEquip[10][0] >= 2355 && avt->aEquip[10][0] <= 2372)
    //    {
    //        if (mUTIL->ReturnIZValue(avt->aEquip[10][2]) > 0)
    //        {
    //            GSOBJECT::DisplaySObject(&mGDATA->mDECO2[avt->aPreviousTribe][aGender][21], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //            goto LABEL_69;
    //        }
    //        goto LABEL_67;
    //    }
    //    if (avt->aEquip[10][0] >= 2379 && avt->aEquip[10][0] <= 2381)
    //        goto LABEL_67;
    //    if (mUTIL->ReturnItemSort(avt->aEquip[10][0]) != 2)
    //    {
    //        if (mUTIL->ReturnISValue(avt->aEquip[10][2]) < 40)
    //        {
    //            if (mUTIL->ReturnISValue(avt->aEquip[10][2]) >= 33)
    //            {
    //                if (avt->aEquip[10][0] == 216 || avt->aEquip[10][0] == 217 || avt->aEquip[10][0] == 218)
    //                    GSOBJECT_OLD::DisplaySObject(&mGDATA->mENCHANT[avt->aPreviousTribe][aGender][1][5][2], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //                else
    //                    GSOBJECT_OLD::DisplaySObject(mGDATA->mENCHANT[avt->aPreviousTribe][aGender][1][5], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //            }
    //        }
    //        else if (avt->aEquip[10][0] == 216 || avt->aEquip[10][0] == 217 || avt->aEquip[10][0] == 218)
    //        {
    //            GSOBJECT_OLD::DisplaySObject(&mGDATA->mENCHANT[avt->aPreviousTribe][aGender][1][5][3], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //        }
    //        else
    //        {
    //            GSOBJECT_OLD::DisplaySObject(&mGDATA->mENCHANT[avt->aPreviousTribe][aGender][1][5][1], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //        }
    //    }
    //    if (avt->aTribe == avt->aPreviousTribe)
    //    {
    //    LABEL_67:
    //        GSOBJECT::DisplaySObject(&mGDATA->mDECO2[avt->aPreviousTribe][aGender][tDeco2->iDataNumber3D-1], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //        goto LABEL_69;
    //    }
    //    GSOBJECT::DisplaySObject(&mGDATA->nDECO2[avt->aPreviousTribe][aGender][tDeco2->iDataNumber3D-1], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //}
    //LABEL_69:
    //if (tDeco3)
    //{
    //    if (avt->aTribe == avt->aPreviousTribe)
    //        GSOBJECT::DisplaySObject(&mGDATA->mDECO3[avt->aPreviousTribe][aGender][tDeco3->iDataNumber3D-1], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //    else
    //        GSOBJECT::DisplaySObject(&mGDATA->nDECO3[avt->aPreviousTribe][aGender][tDeco3->iDataNumber3D-1], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //}
    //if (tDeco4)
    //{
    //    if (avt->aTribe == avt->aPreviousTribe)
    //        GSOBJECT::DisplaySObject(&mGDATA->mDECO4[avt->aPreviousTribe][aGender][tDeco4->iDataNumber3D-1], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //    else
    //        GSOBJECT::DisplaySObject(&mGDATA->nDECO4[avt->aPreviousTribe][aGender][tDeco4->iDataNumber3D-1], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //}
    //if (tWeapon)
    //{
    //    switch (tWeapon->iSort)
    //    {
    //    case 13:
    //    case 16:
    //    case 19:
    //        GSOBJECT::DisplaySObject(&mGDATA->mWEAPON1[avt->aPreviousTribe][aGender][tWeapon->iDataNumber3D - 1], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //        break;
    //    case 14:
    //    case 17:
    //    case 20:
    //        GSOBJECT::DisplaySObject(&mGDATA->mWEAPON2[avt->aPreviousTribe][aGender][tWeapon->iDataNumber3D - 1], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //        break;
    //    case 15:
    //    case 18:
    //    case 21:
    //        GSOBJECT::DisplaySObject(&mGDATA->mWEAPON3[avt->aPreviousTribe][aGender][tWeapon->iDataNumber3D - 1], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //        v9 = avt->aPreviousTribe;
    //        if (v9 == 0)
    //        {
    //            memset(tA, 0, 12u);
    //            GSOBJECT::GetSObjectCoord(mGDATA->mSKEL[avt->aPreviousTribe][aGender], 2, tL, tFrame, tCoord, tAngle[1], tMOTION, 1);
    //            GMOBJECT::DisplayMObject(&mGDATA->mMOB_005[27], tDrawSort, 0.0f, tL, tA, 0);
    //            GSOBJECT::GetSObjectCoord(mGDATA->mSKEL[avt->aPreviousTribe][aGender], 3, tL, tFrame, tCoord, tAngle[1], tMOTION, 1);
    //            GMOBJECT::DisplayMObject(&mGDATA->mMOB_005[27], tDrawSort, 0.0f, tL, tA, 0);
    //        }
    //        else if (v9 == 2)
    //        {
    //            memset(tA, 0, 12u);
    //            GSOBJECT::GetSObjectCoord(mGDATA->mSKEL[avt->aPreviousTribe][aGender], 2, tL, tFrame, tCoord, tAngle[1], tMOTION, 1);
    //            GMOBJECT::DisplayMObject(&mGDATA->mMOB_005[28], tDrawSort, 0.0f, tL, tA, 0);
    //        }
    //        break;
    //    }
    //    if (tLastSet != -1)
    //    {
    //        if (tReinforcement != -1)
    //        {
    //            GSOBJECT_OLD::DisplaySObject(&mGDATA->mENCHANT[avt->aPreviousTribe][aGender][tWeapon->iType - 1][tWeapon->iSort - 1][tReinforcement], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //        }
    //    }
    //    else
    //    {
    //        if (tReinforcement != -1)
    //        {
    //            if (tWeapon->iCheckSetItem == 3 || tIsValue <= 50)
    //            {
    //                GSOBJECT_OLD::DisplaySObject(&mGDATA->mENCHANT[avt->aPreviousTribe][aGender][tWeapon->iType - 1][tWeapon->iSort - 1][tReinforcement], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //            }
    //            else
    //            {
    //                #define USE_NEW_ENCHANT
    //                #ifdef USE_NEW_ENCHANT
    //                extern void DrawNewEnchant(int aPreviousTribe, int aGender, ITEM_INFO * iITEM, int tReinforcement, int tDrawSort, float pFrame, float tCoord[3], float tYAngle, float tHeightForCulling, GMOTION * tMOTION, BOOL tLoadSort);
    //                DrawNewEnchant(avt->aPreviousTribe, aGender, tWeapon, tReinforcement, tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //                #endif
    //            }
    //        }
    //    }
    //}
    //if (tCape)
    //{
    //    if (tCape->iSort == 8)
    //    {
    //        GSOBJECT::DisplaySObject(&mGDATA->mCAPE[avt->aPreviousTribe][aGender][tCape->iDataNumber3D-1], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //    }
    //    else if (tCape->iSort == 29)
    //    {
    //        GSOBJECT::DisplaySObject(&mGDATA->mNEWCAPE[avt->aPreviousTribe][aGender][tCape->iDataNumber3D-1], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    //    }
    //}
    //if (avt->aSpecialState == 1)
    //    GSOBJECT::DisplaySObject(mGDATA->mGMHAT[avt->aPreviousTribe][aGender], tDrawSort, tFrame, tCoord, tAngle[1], 20.0f, tMOTION, 1);
    ////int tSetNumber = mUTIL->ReturnSetItemValue2((EQUIP_INFO4*)avt->aEquip);    
    //for (int i = 0; i < MAX_EQUIP_SLOT_NUM; i++)
    //{
    //    a2[i][0] = avt->aEquip[i][0];
    //    a2[i][1] = avt->aEquip[i][2];
    //}
    //int tSetNumber = mUTIL->ReturnSetItemValue2(a2);
    //if ( tSetNumber > 0)
    //{
    //    v1a = 0;
    //    switch (tSetNumber % 10)
    //    {
    //    case 0:
    //        v1a = &mGDATA->mMOB_005[206];
    //        break;
    //    case 1:
    //        v1a = &mGDATA->mMOB_005[197];
    //        break;
    //    case 2:
    //        v1a = &mGDATA->mMOB_005[198];
    //        break;
    //    case 3:
    //        v1a = &mGDATA->mMOB_005[199];
    //        break;
    //    case 4:
    //        v1a = &mGDATA->mMOB_005[200];
    //        break;
    //    case 5:
    //        v1a = &mGDATA->mMOB_005[201];
    //        break;
    //    case 6:
    //        v1a = &mGDATA->mMOB_005[202];
    //        break;
    //    case 7:
    //        v1a = &mGDATA->mMOB_005[203];
    //        break;
    //    case 8:
    //        v1a = &mGDATA->mMOB_005[204];
    //        break;
    //    case 9:
    //        v1a = &mGDATA->mMOB_005[205];
    //        break;
    //    default:
    //        break;
    //    }
    //    if (v1a)
    //    {
    //        v20 = GMOBJECT::GetTotalFrameNum(v1a, 0);
    //        if (v20 > 0)
    //        {
    //            v22 = float(int(mApp->hPresentElapsedSeconds * 30.0f) % v20);
    //            GSOBJECT::GetSObjectCoord(mGDATA->mSKEL[avt->aPreviousTribe][aGender], 4, fDummyCoord, tFrame, tCoord, tAngle[1], tMOTION, 1);
    //            v21[0] = 0.0f;
    //            v21[1] = tAngle[1];
    //            v21[2] = 0.0f;
    //            GMOBJECT::DisplayMObject(v1a, tDrawSort, v22, fDummyCoord, v21, 0);
    //        }
    //    }
    //}
    //if (avt->aRebirthNum > 0)
    //{
    //    v15 = 0;
    //    switch (avt->aRebirthNum)
    //    {
    //    case 1:
    //        v15 = &mGDATA->mMOB_005[208];
    //        break;
    //    case 2:
    //        v15 = &mGDATA->mMOB_005[209];
    //        break;
    //    case 3:
    //        v15 = &mGDATA->mMOB_005[210];
    //        break;
    //    case 4:
    //        v15 = &mGDATA->mMOB_005[211];
    //        break;
    //    case 5:
    //        v15 = &mGDATA->mMOB_005[212];
    //        break;
    //    case 6:
    //        v15 = &mGDATA->mMOB_005[213];
    //        break;
    //    case 7:
    //        v15 = &mGDATA->mMOB_005[214];
    //        break;
    //    case 8:
    //        v15 = &mGDATA->mMOB_005[215];
    //        break;
    //    case 9:
    //        v15 = &mGDATA->mMOB_005[216];
    //        break;
    //    case 10:
    //        v15 = &mGDATA->mMOB_005[220];
    //        break;
    //    case 11:
    //        v15 = &mGDATA->mMOB_005[221];
    //        break;
    //    case 12:
    //        v15 = &mGDATA->mMOB_005[222];
    //        break;
    //    default:
    //        break;
    //    }
    //    if (v15)
    //    {
    //        v16 = GMOBJECT::GetTotalFrameNum(v15, 0);
    //        if (v16 > 0)
    //        {
    //            v17 = float((int)(mApp->hPresentElapsedSeconds * 30.0f) % v16);
    //            v14[0] = tCoord[0];
    //            v14[1] = tCoord[1];
    //            v14[2] = tCoord[2];
    //            v13[0] = 0.0f;
    //            v13[1] = tAngle[1];
    //            v13[2] = 0.0f;
    //            GMOBJECT::DisplayMObject(v15, tDrawSort, v17, v14, v13, 0);
    //        }
    //    }
    //}
    ////float tMCoord[3], tYAngle[3];
    ////tYAngle[0] = 0.0f;
    ////tYAngle[1] = tAngle[1];
    ////tYAngle[2] = 0.0f;
    ////
    ////if (avt->aHalo > 0)
    ////{
    ////    int v40;
    ////    if (aGender)
    ////    {
    ////        v40 = (avt->aHalo - 1) / 8 + 183;
    ////        if (v40 > 194)
    ////            v40 = 194;
    ////    }
    ////    else
    ////    {
    ////        v40 = (avt->aHalo - 1) / 8 + 171;
    ////        if (v40 > 182)
    ////            v40 = 182;
    ////    }
    ////    int tFrameNum = GMOBJECT::GetTotalFrameNum(&mGDATA->mMOB_005[v40], 0);
    ////    if (tFrameNum > 0)
    ////    {
    ////        float pFrame = my.GetNewFrame(tFrameNum);
    ////
    ////        tMCoord[0] = tCoord[0]-5.0f;
    ////        tMCoord[1] = tCoord[1];
    ////        tMCoord[2] = tCoord[2];
    ////        GMOBJECT::DisplayMObject(&mGDATA->mMOB_005[v40], tDrawSort, pFrame, tMCoord, tYAngle, 0);
    ////
    ////        tMCoord[0] = tCoord[0];
    ////        tMCoord[1] = tCoord[1];
    ////        tMCoord[2] = tCoord[2];
    ////        GMOBJECT::DisplayMObject(&mGDATA->mMOB_005[v40], tDrawSort, pFrame, tMCoord, tYAngle, 0);
    ////
    ////        tMCoord[0] = tCoord[0]+5.0f;
    ////        tMCoord[1] = tCoord[1];
    ////        tMCoord[2] = tCoord[2];
    ////        GMOBJECT::DisplayMObject(&mGDATA->mMOB_005[v40], tDrawSort, pFrame, tMCoord, tYAngle, 0);
    ////
    ////    }
    ////}
    ////int tGukjinSet = 6;
    ////BOOL tLoadSort = 1;
    ////GSOBJECT::DisplaySObject( &mGDATA->nNEWSYMBOL[2][aGender][0], tDrawSort, tFrame, tCoord, tYAngle[1], 20.0f, tMOTION, tLoadSort );
    ////GSOBJECT::DisplaySObject( &mGDATA->nNEWSYMBOL[2][aGender][0], tDrawSort, tFrame, tCoord, tYAngle[1], 20.0f, tMOTION, tLoadSort );
    ////GSOBJECT::DisplaySObject( &mGDATA->nNEWSYMBOL[2][aGender][0], tDrawSort, tFrame, tCoord, tYAngle[1], 20.0f, tMOTION, tLoadSort );
}

void MAIN::ProcessForDeleteAvatar()
{
    int tResult;

    TW_DELETE_AVATAR_SEND(mSelectAvtIndex, 1, 0, &tResult);
    switch (tResult)
    {
    case 0:
        mMBOXUI->Set(1, mMESSAGE->Return(50), aEmptyChar);
        strcpy(mMYINFO->mSelectAvt[mSelectAvtIndex].aName, aEmptyChar);
        mSelectAvtIndex = -1;
        break;
    case 1:
        mMBOXUI->Set(2, mMESSAGE->Return(51), aEmptyChar);
        mSubMode = 2;
        mTicks = 0;
        break;
    case 2:
        mMBOXUI->Set(1, mMESSAGE->Return(411), aEmptyChar);
        break;
    case 3:
        mMBOXUI->Set(1, mMESSAGE->Return(48), aEmptyChar);
        break;
    case 4:
        mMBOXUI->Set(1, mMESSAGE->Return(633), aEmptyChar);
        break;
    case 5:
        mMBOXUI->Set(1, mMESSAGE->Return(2091), aEmptyChar);
        break;
    case 101:
        mMBOXUI->Set(2, mMESSAGE->Return(52), aEmptyChar);
        mSubMode = 2;
        mTicks = 0;
        break;
    case 102:
        mMBOXUI->Set(2, mMESSAGE->Return(53), aEmptyChar);
        mSubMode = 2;
        mTicks = 0;
        break;
    }
}

void MAIN::ProcessForChangeMaster()
{
    char tString01[1000];
    int i;
    char tString02[49];
    int tResult;

    if (!GetWindowTextA(mEDITBOX->mDATA[18], tString02, sizeof(tString02)))
    {
        mMBOXUI->Set(1, mMESSAGE->Return(1463), aEmptyChar);
        return;
    }

    TW_CHANGE_MASTER_SEND(mSelectAvtIndex + 100 * unk6, tString02, &tResult);
    switch (tResult)
    {
    case 0:
        mMBOXUI->Set(1, mMESSAGE->Return(1464), aEmptyChar);
        strcpy(mMYINFO->mSelectAvt[mSelectAvtIndex].aName, aEmptyChar);
        mSelectAvtIndex = -1;
        mPOINTER->Set(0);
        mEDITBOX->Set(0);
        for (i = 0; i < ARRAYSIZE(bIsClick); ++i)
            bIsClick[i] = 0;
        bResetInputSecondPassword = 0;
        unk6 = 0;
        break;
    case 1:
        mMBOXUI->Set(1, mMESSAGE->Return(1465), aEmptyChar);
        break;
    case 2:
        mMBOXUI->Set(1, mMESSAGE->Return(1468), aEmptyChar);
        break;
    case 3:
        mMBOXUI->Set(1, mMESSAGE->Return(1469), aEmptyChar);
        break;
    case 4:
    case 12:
        mMBOXUI->Set(1, mMESSAGE->Return(1466), aEmptyChar);
        break;
    case 5:
        mMBOXUI->Set(1, mMESSAGE->Return(1470), aEmptyChar);
        break;
    default:
        sprintf(tString01, "%s%d", mMESSAGE->Return(2455), tResult);
        mMBOXUI->Set(1, tString01, aEmptyChar);
        break;
    }
}

void MAIN::ProcessForMoveAvatar()
{
    int tResult;

    TW_DELETE_AVATAR_SEND(mSelectAvtIndex, 2, mTransferIndex, &tResult);
    switch ( tResult )
    {
        case 0:
            mMBOXUI->Set(1, mMESSAGE->Return(1271), aEmptyChar);
            strcpy(mMYINFO->mSelectAvt[mSelectAvtIndex].aName, aEmptyChar);
            mSelectAvtIndex = -1;
            break;
        case 1:
            mMBOXUI->Set(2, mMESSAGE->Return(51), aEmptyChar);
            mSubMode = 2;
            mTicks = 0;
            break;
        case 2:
            mMBOXUI->Set(1, mMESSAGE->Return(1272), aEmptyChar);
            break;
        case 5:
            mMBOXUI->Set(1, mMESSAGE->Return(2091), aEmptyChar);
            break;
        case 11:
            mMBOXUI->Set(1, mMESSAGE->Return(2541), mMESSAGE->Return(2546));
            break;
        case 12:
            mMBOXUI->Set(1, mMESSAGE->Return(2542), mMESSAGE->Return(2546));
            break;
        case 13:
            mMBOXUI->Set(1, mMESSAGE->Return(2545), mMESSAGE->Return(2546));
            break;
        case 14:
            mMBOXUI->Set(1, mMESSAGE->Return(2543), mMESSAGE->Return(2546));
            break;
        case 15:
            mMBOXUI->Set(1, mMESSAGE->Return(2544), mMESSAGE->Return(2546));
            break;
        case 101:
            mMBOXUI->Set(2, mMESSAGE->Return(52), aEmptyChar);
            mSubMode = 2;
            mTicks = 0;
            break;
        case 102:
            mMBOXUI->Set(2, mMESSAGE->Return(53), aEmptyChar);
            mSubMode = 2;
            mTicks = 0;
            break;
        default:
            return;
    }
}

//#define CREATE_LOGIN(T, s, ...) char* tSendBuffer = (char*)&mNETWORK->mBuffer[0]; int tSendValue01; T* s = CreateLoginHeader<T>( __VA_ARGS__ )
//#define RECV_LOGIN(T, r, ...) T* r = RecvLoginPacket<T>( __VA_ARGS__ )
template<typename T>
T* CreateLoginHeader( char *tBuffer, int tPacketID, int *tBufferSize )
{
    int tRandom1 = ( rand() % 10000 ) * ( rand() % 10000 );
    int tRandom2 = ( rand() % 10000 ) * ( rand() % 10000 );
    CopyMemory( &tBuffer[0], &tRandom1, 4 );
    CopyMemory( &tBuffer[4], &tRandom2, 4 );
    CopyMemory( &tBuffer[7], &mNETWORK->mPacketEncryptionValue[1], 1 );
    tBuffer[8] = tPacketID;
    *tBufferSize = sizeof(T);
    return (T*)&tBuffer[0];
}

BOOL SendLoginPacket( char *tSendBuffer, int tBufferSize, int *tResult )
{
    int index01;
    for (index01 = 0; index01 < tBufferSize; index01++)
        tSendBuffer[index01] ^= mNETWORK->mPacketEncryptionValue[0];

    int tSendValue01 = tBufferSize, tSendValue02 = 0, tSendValue03;
    while ( tSendValue01 > 0 )
    {
        tSendValue03 = send( mNETWORK->mSocket, &tSendBuffer[tSendValue02], tSendValue01, 0 );
        if ( tSendValue03 == SOCKET_ERROR )
        {
            mNETWORK->CLOSE();
            *tResult = 101;
            return FALSE;
        }
        tSendValue01 -= tSendValue03;
        tSendValue02 += tSendValue03;
    }
    ++mNETWORK->mPacketEncryptionValue[1];
    *tResult = 0;
    return TRUE;
}

template<typename T>
T* RecvLoginPacket( int *tResult )
{
    int total_size = sizeof(T);
    int tRecvValue01 = 0, tRecvValue02;
    while ( TRUE )
    {
        tRecvValue02 = recv( mNETWORK->mSocket, (char*)&mNETWORK->mBuffer[tRecvValue01], ( MAX_NETWORK_BUFFER_SIZE - tRecvValue01 ), 0 );
        if ( tRecvValue02 <= 0 )
        {
            mNETWORK->CLOSE();
            *tResult = 102;
            return NULL;
        }
        tRecvValue01 += tRecvValue02;
		if( tRecvValue01 == total_size )
		{
			break;
		}
    }
    //return TRUE;
    return (T*)&mNETWORK->mBuffer[0];
}

#define CREATE_LOGIN_SEND(protocol, ...) char tSendBuffer[1000]; \
    int protocol_id = CLP_##protocol; \
    CL_##protocol *s = (CL_##protocol*)&tSendBuffer[0]; \
    __VA_ARGS__ \
    int tSendBufferSize = sizeof(CL_##protocol); \
    s->tProtocol = protocol_id; \
    int tSendResult = mNETWORK->SendToLoginServer( tSendBuffer, tSendBufferSize ); \
    *tResult = tSendResult;

#define CREATE_LOGIN_RECV( protocol ) \
    int tRecvResult = mNETWORK->RecvFromLoginServer( sizeof(LC_##protocol) ); \
    LC_##protocol* r = (LC_##protocol*)&mNETWORK->mBuffer[0]; \
    *tResult = tRecvResult;

void MAIN::TW_CLIENT_OK_FOR_LOGIN_SEND( int *tResult )
{
    CREATE_LOGIN_SEND( CLIENT_OK_FOR_LOGIN_SEND );
}

void MAIN::TW_CREATE_MOUSE_PASSWORD_SEND( char* tMousePassword, int* tResult )
{
    CREATE_LOGIN_SEND( CREATE_MOUSE_PASSWORD_SEND,
        CopyMemory( s->tMousePassword, tMousePassword, MAX_MOUSE_PASSWORD_LENGTH );
    );
    if( tSendResult ) return;

    CREATE_LOGIN_RECV( CREATE_MOUSE_PASSWORD_RECV );
    if( tRecvResult ) return;

    *tResult = r->tResult;
    if ( *tResult == 0 )
    {
        mMYINFO->mSecondLoginSort = 0;
        CopyMemory( mMYINFO->uMousePassword, r->tMousePassword, MAX_MOUSE_PASSWORD_LENGTH );
    }
}

void MAIN::TW_CHANGE_MOUSE_PASSWORD_SEND( char *tMousePassword, char *tChangeMousePassword, int *tResult )
{
    CREATE_LOGIN_SEND( CHANGE_MOUSE_PASSWORD_SEND,
        CopyMemory( s->tMousePassword, tMousePassword, MAX_MOUSE_PASSWORD_LENGTH );
        CopyMemory( s->tChangeMousePassword, tChangeMousePassword, MAX_MOUSE_PASSWORD_LENGTH );
    );
    if( tSendResult ) return;
    
    CREATE_LOGIN_RECV( CHANGE_MOUSE_PASSWORD_RECV );
    if( tRecvResult ) return;

    *tResult = r->tResult;
    if ( *tResult == 0 )
    {
        mMYINFO->mSecondLoginSort = 0;
        CopyMemory( mMYINFO->uMousePassword, r->tMousePassword, MAX_MOUSE_PASSWORD_LENGTH );
    }
}

void MAIN::TW_LOGIN_MOUSE_PASSWORD_SEND( char* tMousePassword, int* tResult )
{
    CREATE_LOGIN_SEND( LOGIN_MOUSE_PASSWORD_SEND,
        CopyMemory( s->tMousePasswordInput, tMousePassword, MAX_MOUSE_PASSWORD_LENGTH );
    );
    if( tSendResult ) return;

    CREATE_LOGIN_RECV( LOGIN_MOUSE_PASSWORD_RECV );
    if( tRecvResult ) return;

    *tResult = r->tResult;
    if ( *tResult == 0 )
        mMYINFO->mSecondLoginSort = 0;
}

void MAIN::TW_CREATE_AVATAR_SEND( int tAvatarPost, void *tAvatarInfo, int *tResult )
{
    #ifndef USE_CREATE_AVATAR2
        CREATE_LOGIN_SEND(
            s->tAvatarPost = tAvatarPost;
            CopyMemory( &s->tAvatarInfo, tAvatarInfo, sizeof(s->tAvatarInfo) );
        );
    #else
        CREATE_LOGIN_SEND( CREATE_AVATAR_SEND2,
            AVATAR_INFO* avt = (AVATAR_INFO*)tAvatarInfo;
            s->tAvatarPost = tAvatarPost;
            s->tTribe = avt->aTribe;
            s->tPreviousTribe = avt->aPreviousTribe;
            s->tGender = avt->aGender;
            s->tHead = avt->aHeadType;
            s->tFace = avt->aFaceType;
            s->tWeapon = avt->aEquip[EWEAPON][0];
            CopyMemory( s->tAvatarName, avt->aName, MAX_AVATAR_NAME_LENGTH);
        );
    #endif
    if( tSendResult ) return;

    CREATE_LOGIN_RECV( CREATE_AVATAR_RECV );
    if( tRecvResult ) return;

    *tResult = r->tResult;
    if ( *tResult == 0 )
        CopyMemory( &mMYINFO->mSelectAvt[tAvatarPost], &r->tAvatarInfo, sizeof(r->tAvatarInfo) );
}

void MAIN::TW_DELETE_AVATAR_SEND( int tAvatarPost, int tSort, int tServerIndex, int *tResult )
{
    CREATE_LOGIN_SEND( DELETE_AVATAR_SEND,
        s->tAvatarPost = tAvatarPost;
        s->tUnknow1 = tSort;
        s->tUnknow2 = tServerIndex;
    );
    if( tSendResult ) return;

    CREATE_LOGIN_RECV( DELETE_AVATAR_RECV );
    if( tRecvResult ) return;

    *tResult = r->tResult;
}

void MAIN::TW_CHANGE_AVATAR_NAME_SEND( int tAvatarPost, char* tAvatarName, int tPage, int tIndex, int* tResult )
{
    CREATE_LOGIN_SEND( CHANGE_AVATAR_NAME_SEND,
        s->tAvatarPost = tAvatarPost;
        CopyMemory( s->tChangeAvatarName, tAvatarName, MAX_AVATAR_NAME_LENGTH );
        s->tPage = tPage;
        s->tIndex = tIndex;
    );
    if( tSendResult ) return;

    CREATE_LOGIN_RECV( CHANGE_AVATAR_NAME_RECV );
    if( tRecvResult ) return;

    *tResult = r->tResult;
    if ( r->tResult == 0 )
    {
        strcpy( mMYINFO->mSelectAvt[tAvatarPost].aName, tAvatarName );
        if ( mMYINFO->mSelectAvt[tAvatarPost].aInventory[tPage][tIndex][0] == 1133 || mMYINFO->mSelectAvt[tAvatarPost].aInventory[tPage][tIndex][0] == 8424 )
        {
            mMYINFO->mSelectAvt[tAvatarPost].aInventory[tPage][tIndex][0] = 0;
            mMYINFO->mSelectAvt[tAvatarPost].aInventory[tPage][tIndex][1] = 0;
            mMYINFO->mSelectAvt[tAvatarPost].aInventory[tPage][tIndex][2] = 0;
            mMYINFO->mSelectAvt[tAvatarPost].aInventory[tPage][tIndex][3] = 0;
            mMYINFO->mSelectAvt[tAvatarPost].aInventory[tPage][tIndex][4] = 0;
            mMYINFO->mSelectAvt[tAvatarPost].aInventory[tPage][tIndex][5] = 0;
        }
    }
    else if( r->tResult == 4 )
    {
        mMBOXUI->Set( 1, mMESSAGE->Return(2339), aEmptyChar );
    }
}

void MAIN::TW_WANT_GIFT_SEND( int tSort, int tGiftInfoIndex, int* tResult )
{
    CREATE_LOGIN_SEND( WANT_GIFT_SEND,
        s->tSort = tSort;
        s->tGiftInfoIndex = tGiftInfoIndex;
    );
    if( tSendResult ) return;

    CREATE_LOGIN_RECV( WANT_GIFT_RECV );
    if( tRecvResult ) return;

    *tResult = r->tResult;
    if ( r->tResult == 0 )
    {
        if ( tSort == 1 )
        {
            mMYINFO->mGiftItem[tGiftInfoIndex][0] = 0;
            mMYINFO->mGiftItem[tGiftInfoIndex][1] = 0;
            #ifdef GIFT_V2
            mMYINFO->mGiftItem[tGiftInfoIndex][2] = 0;
            #endif
        }
        else
        {
            mMYINFO->mWebItem[tGiftInfoIndex] = 0;
        }
    }
}

void MAIN::TW_DEMAND_ZONE_SERVER_INFO_1( int tAvatarPost, char *tIP, int *tPort, int *tZoneNumber, int *tResult )
{
    CREATE_LOGIN_SEND( DEMAND_ZONE_SERVER_INFO_SEND,
        s->tAvatarPost = tAvatarPost;
    );
    if( tSendResult ) return;

    CREATE_LOGIN_RECV( DEMAND_ZONE_SERVER_INFO_RECV );
    if( tRecvResult ) return;

    *tResult = r->tResult;
    if ( !r->tResult )
    {
        CopyMemory( tIP, r->tIP, sizeof(r->tIP) );
        CopyMemory( tPort, &r->tPort, 4 );
        CopyMemory( tZoneNumber, &r->tZone, 4 );
        mNPCUI->mNeedBloodShopInfo = 0;
    }
}

void MAIN::TW_FAIL_MOVE_ZONE_1_SEND( int *tResult )
{
    CREATE_LOGIN_SEND( FAIL_MOVE_ZONE_1_SEND );
    if( tSendResult ) return;

    *tResult = 0;
}

void MAIN::TW_CHANGE_MASTER_SEND( int tAvatarPost, void* tMasterID, int* tResult )
{
    CREATE_LOGIN_SEND( CHANGE_MASTER_SEND,
        s->tAvatarPost = tAvatarPost;
        CopyMemory( s->tMasterID, tMasterID, 49 );
    );
    if( tSendResult ) return;

    CREATE_LOGIN_RECV( CHANGE_MASTER_RECV );
    if( tRecvResult ) return;
    
    *tResult = r->tResult;
}

void MAIN::TW_GIFT_INFO_SEND( int* tResult )
{
    CREATE_LOGIN_SEND( GIFT_INFO_SEND );
    if( tSendResult ) return;

    CREATE_LOGIN_RECV( DEMAND_GIFT_RECV );
    if( tRecvResult ) return;

    *tResult = r->tResult;
    if ( r->tResult == 0 )
    {
        CopyMemory( mMYINFO->mGiftItem, r->tGiftItem, sizeof( r->tGiftItem ) );
    }
}

int MAIN::GetGiftIndex(int sX, int sY, int mX, int mY)
{
    int i;
    int v7;

    for (i = 0; i < 10 && (mX < sX + 195 * (i / 5) + 28 || mX > sX + 195 * (i / 5) + 78 || mY < sY + 69 * (i % 5) + 54 || mY > sY + 69 * (i % 5) + 104); ++i)
        ;
    v7 = i + 10 * unka1c;
    if (v7 >= 10 * (unka1c + 1))
        return -1;
    if (arra1e[4 * v7] <= -1)
        return -1;
    return v7;
}

void MAIN::sub_527D50( void )
{
}

void MAIN::TW_GET_PLAY_ONLINE_TIME( int tSort, int* tResult )
{
    *tResult = 0;
}
