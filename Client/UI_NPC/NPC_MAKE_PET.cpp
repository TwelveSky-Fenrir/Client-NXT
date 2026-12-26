#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#include "function.h"


#define UMAKE( sSlot, I1, I2, I3, I4, IR, ICP, IMONEY ) \
    uMaxPage = sSlot + 1; \
    uSlot[sSlot].Val[0] = I1; \
    uSlot[sSlot].Val[1] = I2; \
    uSlot[sSlot].Val[2] = I3; \
    uSlot[sSlot].Val[3] = I4; \
    uSlot[sSlot].Val[4] = IR; \
    uSlot[sSlot].Val[5] = 0; \
    my.mCraft[sSlot].cp = ICP; \
    my.mCraft[sSlot].money = IMONEY; 

const int CMAKE_PET_1 = 0;
const int CMAKE_PET_2 = 1;
const int CMAKE_PET_3 = 2;
const int CMAKE_PET_4 = 3;
const int CMAKE_PET_5 = 4;
const int CMAKE_PET_6 = 5;

#pragma region NPC041
//make pet
void NPCUI::Init_041( void )
{
    NPCUI_INIT(41);
    uMinPage = 0;
    uMaxPage = 0;

                                //1235
    UMAKE(CMAKE_PET_1, 0, 0, 0, 1178, 0, 0, 0);
    UMAKE(CMAKE_PET_2, 0, 0, 0, 1179, 0, 0, 0);
    UMAKE(CMAKE_PET_3, 1013, 1014, 1015, 1235, 0, 0, 0);

    #ifndef LNW33
    UMAKE(CMAKE_PET_3, 1013, 1014, 1015,    0, 1012, 0, 0);
    #else
    #endif

    //UMAKE(CMAKE_PET_4, 1012, 1012, 0, 0, 1016, 0, 0);

    #ifdef __GOD__
    UMAKE(CMAKE_PET_5, 1012, 1016,    0, 0, 2168, 0, 0);
    UMAKE(CMAKE_PET_6, 1012, 2160,    0, 0, 2168, 0, 0);
    #endif
}

void NPCUI::LButtonDown_041( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3143]);
    if (mINVENUI->LBUTTONDOWN(mX, mY))
        return;

    v5 = mNPCUI->GetMakeBirdIndex1(mX, mY);
    if (v5 == -1)
    {
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[0] = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[613], uX + 172, uY + 414, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[1] = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 56, uY + 10, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[2] = 1;
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 154, uY + 10, mX, mY))
        {
            GSOUND::PlayClick();
            bIsClick[3] = 1;
        }
    }
    else
    {
        switch (v5)
        {
        case 0:
            GSOUND::PlayClick();
            mCHOICEUI->Set(8, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
            break;
        case 1:
            GSOUND::PlayClick();
            mCHOICEUI->Set(9, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
            break;
        case 2:
            GSOUND::PlayClick();
            mCHOICEUI->Set(16, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
            break;
        case 3:
            GSOUND::PlayClick();
            mCHOICEUI->Set(17, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
            break;
        }
    }
}

void NPCUI::LButtonUp_041( int mX, int mY )
{
    int pGrowth = 0;
    BOOL tCantMake = FALSE;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3143]);
    if (mINVENUI->LBUTTONUP(mX, mY))
        return;

    if (bIsClick[0])
    {
        bIsClick[0] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY))
            mNPCUI->OffForClickNPC();
        return;
    }
    if (!bIsClick[1])
    {
        if (bIsClick[2])
        {
            bIsClick[2] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 56, uY + 10, mX, mY))
                return;
            if (--uMinPage < 0)
            {
                uMinPage = 0;
                return;
            }
        }
        else
        {
            if (!bIsClick[3])
                return;
            bIsClick[3] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 154, uY + 10, mX, mY))
                return;
            if (++uMinPage > uMaxPage - 1)
            {
                uMinPage = uMaxPage - 1;
                return;
            }
        }
        mNPCUI->Set();
        mNPCUI->Off();
        return;
    }
    bIsClick[1] = 0;
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[613], uX + 172, uY + 414, mX, mY))
    {
        switch (uMinPage)
        {
        case CMAKE_PET_1:
            if ((uInv[0][0] == 1002 ||
                uInv[0][0] == 1003 ||
                uInv[0][0] == 1004 ||
                uInv[0][0] == 1005) &&
                (uInv[1][0] == 1002 || uInv[1][0] == 1003 || uInv[1][0] == 1004 || uInv[1][0] == 1005) &&
                (uInv[2][0] == 1002 || uInv[2][0] == 1003 || uInv[2][0] == 1004 || uInv[2][0] == 1005) &&
                (uInv[3][0] == 1178 || uInv[3][0] == 1235))
                break;
            tCantMake = TRUE;
            break;
        case CMAKE_PET_2:
            if (uInv[0][0] != 1006 &&
                uInv[0][0] != 17052 &&
                uInv[0][0] != 1007 &&
                uInv[0][0] != 1008 &&
                uInv[0][0] != 1009 &&
                uInv[0][0] != 1010 &&
                uInv[0][0] != 1011 ||
                uInv[1][0] != 1006 &&
                uInv[1][0] != 17052 &&
                uInv[1][0] != 1007 &&
                uInv[1][0] != 1008 &&
                uInv[1][0] != 1009 &&
                uInv[1][0] != 1010 &&
                uInv[1][0] != 1011 ||
                uInv[2][0] != 1006 &&
                uInv[2][0] != 17052 &&
                uInv[2][0] != 1007 &&
                uInv[2][0] != 1008 &&
                uInv[2][0] != 1009 &&
                uInv[2][0] != 1010 &&
                uInv[2][0] != 1011 ||
                uInv[3][0] != 1179 &&
                uInv[3][0] != 1235)
                tCantMake = TRUE;
            break;
        case CMAKE_PET_3:
            //if (uInv[0][0] != 1002 && uInv[0][0] != 1003 && uInv[0][0] != 1004 && uInv[0][0] != 1005 || uInv[1][0] != 1002 && uInv[1][0] != 1003 && uInv[1][0] != 1004 && uInv[1][0] != 1005 || uInv[2][0] != 1184 || uInv[3][0])
            //    goto LABEL_81;
            pGrowth = 320000000;
            #ifdef LNW33
            pGrowth /= 8;
            #endif
            if (uInv[0][0] != 1013 || uInv[1][0] != 1014 || uInv[2][0] != 1015 /*|| uInv[0][4] < pGrowth || uInv[1][4] < pGrowth || uInv[2][4] < pGrowth*/)
                tCantMake = TRUE;
            #ifdef LNW33
            if (uInv[3][0] != 1235)
                tCantMake = TRUE;
            #endif
            break;
        //case CMAKE_PET_4:
        //    pGrowth = 320000000;
        //    #ifdef LNW33
        //    pGrowth /= 8;
        //    #endif
        //    if (uInv[0][0] != 1012 || uInv[1][0] != 1012 /*|| uInv[0][4] < pGrowth || uInv[1][4] < pGrowth*/ )
        //        tCantMake = TRUE;
        //    break;
        #ifdef __GOD__
        case CMAKE_PET_5:
            if (uInv[0][0] == 1012 && uInv[1][0] == 1016 && uInv[0][4] == 320000000 && uInv[1][4] == 640000000)
                break;
            tCantMake = TRUE;
            break;
        case CMAKE_PET_6:
            if (uInv[0][0] == 1012 && uInv[1][0] == 2160 && uInv[0][4] == 320000000 && uInv[1][4] == 640000000)
                break;
            tCantMake = TRUE;
            break;
        #endif
        }
        if (tCantMake)
        {
            mBASICUI->Insert1(1308);
            return;
        }
        if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
        {
            #ifdef LNW33
            switch (uMinPage)
            {
            case CMAKE_PET_1:
            case CMAKE_PET_2:
                mCBOXUI->Set(1001, 2752, "");
                return;
            }
            #endif
            mTRANSFER->T_MAKE_BIRD_SEND(uMinPage, nPage[0], nIndex[0], nPage[1], nIndex[1], nPage[2], nIndex[2], nPage[3], nIndex[3]);
            mMYINFO->mCheckSendItemPacket = 1;
            mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        }
    }
}

void NPCUI::Draw_041( int mX, int mY )
{
    ITEM_INFO* v9;
    char tString[1000];
    int i;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3143]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3143], uX, uY);
    sprintf(tString, "%d / %d", uMinPage + 1, uMaxPage);
    mUTIL->DrawFont2D(tString, uX + 114 - (mUTIL->ReturnStringLength(tString) / 2), uY + 13, 3);
    switch (uMinPage)
    {
    case 0:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3147], uX + 11, uY + 74);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3147], uX + 63, uY + 74);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3147], uX + 115, uY + 74);
        v9 = mITEM->Search(uSlot[0].Val[3]);
        if (v9)
            Img2::Display(v9->iDataNumber2D - 1, uX + 167, uY + 74);
        break;
    case 1:
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3148], uX + 11, uY + 74);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3148], uX + 63, uY + 74);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3148], uX + 115, uY + 74);
        v9 = mITEM->Search(uSlot[1].Val[3]);
        if (v9)
            Img2::Display(v9->iDataNumber2D - 1, uX + 167, uY + 74);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        //GIMAGE2D::Display(&mGDATA->mUI_MAIN[3149], uX + 11, uY + 74);
        //GIMAGE2D::Display(&mGDATA->mUI_MAIN[3149], uX + 63, uY + 74);
        //GIMAGE2D::Display(&mGDATA->mUI_MAIN[3149], uX + 115, uY + 74);
        //GIMAGE2D::Display(&mGDATA->mUI_MAIN[3149], uX + 167, uY + 74);
        v9 = mITEM->Search(uSlot[uMinPage].Val[0]);
        if (v9)
            Img2::Display(v9->iDataNumber2D - 1, uX + 11, uY + 74);
        v9 = mITEM->Search(uSlot[uMinPage].Val[1]);
        if (v9)
            Img2::Display(v9->iDataNumber2D - 1, uX + 63, uY + 74);
        v9 = mITEM->Search(uSlot[uMinPage].Val[2]);
        if (v9)
            Img2::Display(v9->iDataNumber2D - 1, uX + 115, uY + 74);
        v9 = mITEM->Search(uSlot[uMinPage].Val[3]);
        if (v9)
            Img2::Display(v9->iDataNumber2D - 1, uX + 167, uY + 74);
        break;
//    case 3:
//        v9 = mITEM->Search(uSlot[3].Val[0]);
//        if (v9)
//            Img2::Display(v9->iDataNumber2D - 1, uX + 11, uY + 74);
//        v9 = mITEM->Search(uSlot[3].Val[1]);
//        if (v9)
//            Img2::Display(v9->iDataNumber2D - 1, uX + 63, uY + 74);
//        break;
    }
    for (i = 0; i < 4; i++)
    {
        if (nPage[i] != -1)
        {
            v9 = mITEM->Search(uInv[i][0]);
            if (v9)
            {
                if (v9->iSort == 7 || v9->iSort == 11)
                    Img2::Display(v9->iDataNumber2D - 1, uX + 52 * i + 24, uY + 340);
                else
                    Img2::Display(v9->iDataNumber2D - 1, uX + 52 * i + 11, uY + 327);
            }
        }
    }
    //result ?
    v9 = mITEM->Search(uSlot[uMinPage].Val[4]);
    if (v9)
    {
        Img2::Display(v9->iDataNumber2D - 1, uX + 89, uY + 180);
    }

    if (bIsClick[0])
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
    if (bIsClick[1])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[614], uX + 172, uY + 414);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[613], uX + 172, uY + 414, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[613], uX + 172, uY + 414);
    }
    if (bIsClick[2])
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 56, uY + 10);
    if (bIsClick[3])
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 154, uY + 10);
}

void NPCUI::DrawForRollover_041( int mX, int mY )
{
    int v4;
    int pID = 0;
    int pGrow = 0;

    if ( !mINVENUI->DrawForRollover( mX, mY ) )
    {
        v4 = mNPCUI->GetMakeBirdIndex1( mX, mY );
        if (v4 != -1)
        {
            switch (v4)
            {
            case 0:
            case 1:
            case 2:
            case 3:
                mINVENUI->IsFindItem( mX, mY, uInv[v4][0], uInv[v4][3], uInv[v4][4], 1, uInv[v4][6], uInv[v4][7], uInv[v4][8], 0 , 0, 0, 0, 0, 0);
                break;
            }
        }
        if ( uMinPage == CMAKE_PET_3 || uMinPage == CMAKE_PET_4 || uMinPage == CMAKE_PET_5 || uMinPage == CMAKE_PET_6 )
        {
            //hover need item detail
            v4 = mNPCUI->GetMakeBirdIndex0( mX, mY );
            switch (v4)
            {
            case 0://slot
            case 1://slot
            case 2://slot
            case 3://slot
                pID = uSlot[uMinPage].Val[v4];
                if ( uSlot[uMinPage].Val[v4] == 0 )
                    break;
                if ( uMinPage == CMAKE_PET_3 )
                {
                    pGrow = 320000000;
                    #ifdef LNW33
                    //pGrow /= 8;
                    //if (pID == 1235)
                        pGrow = 0;
                    #endif
                    mINVENUI->IsFindItem( mX, mY, pID, 100, pGrow, 1, 0, 0, 0, 0 , 0, 0, 0, 0, 0);
                }
                else if ( uMinPage == CMAKE_PET_4 || uMinPage == CMAKE_PET_5 || uMinPage == CMAKE_PET_6 )
                {
                    pGrow = 320000000;
                    #ifdef LNW33
                        //pGrow /= 8;
                        pGrow = 0;
                    #else
                    if (pID == 1016 || pID == 2160)
                        pGrow *= 2;
                    #endif
                    mINVENUI->IsFindItem( mX, mY, pID, 100, pGrow, 1, 0, 0, 0, 0 , 0, 0, 0, 0, 0);
                }
                break;
            default:
                //hover result item detail
                if (mX >= uX + 89 && mX <= uX + 139 && mY >= uY + 180 && mY <= uY + 230)
                {
                    if ( uMinPage == CMAKE_PET_3 )
                    {
                        #ifndef LNW33
                        mINVENUI->IsFindItem( mX, mY, 1012, 100, 160000000, 1, 0, 0, 0, 0 , 0, 0, 0, 0, 0);
                        #endif
                    }
                    else if ( uMinPage == CMAKE_PET_4 )
                    {
                        #ifndef LNW33
                        pGrow = 640000000;
                        #endif
                        mINVENUI->IsFindItem( mX, mY, 1016, 100, pGrow, 1, 0, 0, 0, 0 , 0, 0, 0, 0, 0);
                    }
                    #ifdef __GOD__
                    else if ( uMinPage == CMAKE_PET_5 || uMinPage == CMAKE_PET_6 )
                    {
                        mINVENUI->IsFindItem( mX, mY, 2168, 100, 160000000, 1, 0, 0, 0, 0 , 0, 0, 0, 0, 0);
                    }
                    #endif
                }
                break;
            }
        }
    }
}

int NPCUI::GetMakeBirdIndex0(int mX, int mY)
{
    if (!mActive || nWorkIdx != 41)
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3143]);
    if ( mX >= uX + 11 && mX <= uX + 61 && mY >= uY + 74 && mY <= uY + 124 )
        return 0;
    if ( mX >= uX + 63 && mX <= uX + 113 && mY >= uY + 74 && mY <= uY + 124 )
        return 1;
    if ( mX >= uX + 115 && mX <= uX + 165 && mY >= uY + 74 && mY <= uY + 124 )
        return 2;
    if ( mX >= uX + 167 && mX <= uX + 217 && mY >= uY + 74 && mY <= uY + 124 )
        return 3;
    return -1;
}

int NPCUI::GetMakeBirdIndex1( int mX, int mY )
{
    int result;

    if (!mActive || nWorkIdx != 41)
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3143]);
    if (mX <= uX + 11 || mX >= uX + 61 || mY <= uY + 327 || mY >= uY + 377)
    {
        if (mX <= uX + 63 || mX >= uX + 113 || mY <= uY + 327 || mY >= uY + 377)
        {
            if (mX <= uX + 115 || mX >= uX + 165 || mY <= uY + 327 || mY >= uY + 377)
            {
                if (mX <= uX + 167 || mX >= uX + 217 || mY <= uY + 327 || mY >= uY + 377)
                {
                    result = -1;
                }
                else if (nPage[3] == -1)
                {
                    result = -1;
                }
                else
                {
                    result = 3;
                }
            }
            else if (nPage[2] == -1)
            {
                result = -1;
            }
            else
            {
                result = 2;
            }
        }
        else if (nPage[1] == -1)
        {
            result = -1;
        }
        else
        {
            result = 1;
        }
    }
    else if (nPage[0] == -1)
    {
        result = -1;
    }
    else
    {
        result = 0;
    }
    return result;
}

int NPCUI::GetMakeBirdIndex2( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 41 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3143]);
    if ( mX <= uX + 11 || mX >= uX + 61 || mY <= uY + 327 || mY >= uY + 377 )
    {
        if ( mX <= uX + 63 || mX >= uX + 113 || mY <= uY + 327 || mY >= uY + 377 )
        {
            if ( mX <= uX + 115 || mX >= uX + 165 || mY <= uY + 327 || mY >= uY + 377 )
            {
                if ( mX <= uX + 167 || mX >= uX + 217 || mY <= uY + 327 || mY >= uY + 377 )
                {
                    result = -1;
                }
                else if ( nPage[3] == -1 )
                {
                    result = 3;
                }
                else
                {
                    result = -1;
                }
            }
            else if ( nPage[2] == -1 )
            {
                result = 2;
            }
            else
            {
                result = -1;
            }
        }
        else if ( nPage[1] == -1 )
        {
            result = 1;
        }
        else
        {
            result = -1;
        }
    }
    else if ( nPage[0] == -1 )
    {
        result = 0;
    }
    else
    {
        result = -1;
    }
    return result;
}

void NPCUI::RButtonDown_041( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3143]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3143], uX, uY, mX, mY ) )
    {
        v5 = mNPCUI->GetMakeBirdIndex1( mX, mY);
        if ( v5 != -1 )
        {
            if ( mITEM->Search(uInv[v5][0]) )
            {
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][0] = uInv[v5][0];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][1] = uInv[v5][1];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][2] = uInv[v5][2];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][3] = uInv[v5][3];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][4] = uInv[v5][4];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][5] = uInv[v5][5];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[v5]][nIndex[v5]][0] = uInv[v5][6];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[v5]][nIndex[v5]][1] = uInv[v5][7];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[v5]][nIndex[v5]][2] = uInv[v5][8];
                nPage[v5] = -1;
                nIndex[v5] = 0;
                uInv[v5][0] = 0;
                uInv[v5][1] = 0;
                uInv[v5][2] = 0;
                uInv[v5][3] = 0;
                uInv[v5][4] = 0;
                uInv[v5][5] = 0;
                uInv[v5][6] = 0;
                uInv[v5][7] = 0;
                uInv[v5][8] = 0;
            }
        }
    }
}

#pragma endregion NPC041


#pragma region NPC066

#define ALGPET_GEN2
//baggar craf
void NPCUI::Init_066(void)
{
    ZeroMemory(&my.mCraft, sizeof(my.mCraft));
    if (!uType)
    {
        uMinPage = 0;
        //uMaxPage = 8;
        UMAKE(0, 2168, 2168, 2150, 2150, 2172, 1000, 0);
        UMAKE(1, 2172, 2150, 2150, 0, 2172, 3000, 0);//UMAKE(1, 2172, 2150, 2150, 0, 2169, 500, 0);
#ifdef ALGPET_GEN2
        UMAKE(2, 92172, 2150, 2150, 0, 92172, 10000, 0);
        UMAKE(3, 92173, 2150, 2150, 0, 92173, 25000, 0);
#endif
        //UMAKE(2, 2248, 2150, 0, 0, 2249, 500, 0);
        //UMAKE(3, 2256, 2150, 0, 0, 2249, 500, 0);
        //UMAKE(4, 2296, 2286, 2150, 0, 2297, 500, 0);
        //UMAKE(5, 2296, 2286, 2150, 0, 2326, 500, 0);
        //UMAKE(6, 2296, 2286, 2150, 0, 2442, 500, 0);
        //UMAKE(7, 1895, 2286, 2150, 0, 1937, 500, 0);
    }
    NPCUI_INIT(66);
}

void NPCUI::LButtonDown_066(int mX, int mY)
{
    int v5;

    mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3993]);
    if (!mINVENUI->LBUTTONDOWN(mX, mY))
    {
        v5 = GetMake2Index1(mX, mY);
        if (v5 == -1)
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[0] = 1;
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3994], uX + 172, uY + 414, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[1] = 1;
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 56, uY + 10, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[2] = 1;
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 154, uY + 10, mX, mY))
            {
                GSOUND::PlayClick();
                bIsClick[3] = 1;
            }
        }
        else
        {
            switch (v5)
            {
            case 0:
                GSOUND::PlayClick();
                mCHOICEUI->Set(8, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
                break;
            case 1:
                GSOUND::PlayClick();
                mCHOICEUI->Set(9, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
                break;
            case 2:
                GSOUND::PlayClick();
                mCHOICEUI->Set(16, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
                break;
            case 3:
                GSOUND::PlayClick();
                mCHOICEUI->Set(17, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
                break;
            }
        }
    }
}

void NPCUI::LButtonUp_066(int mX, int mY)
{
    mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3993]);
    if (mINVENUI->LBUTTONUP(mX, mY))
        return;
    if (bIsClick[0])
    {
        bIsClick[0] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY))
            OffForClickNPC();
        return;
    }
    if (!bIsClick[1])
    {
        if (bIsClick[2])
        {
            bIsClick[2] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 56, uY + 10, mX, mY))
                return;
            --uMinPage;
            if (!uType && uMinPage < 0)
            {
                uMinPage = 0;
                return;
            }
        }
        else
        {
            if (!bIsClick[3])
                return;
            bIsClick[3] = 0;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 154, uY + 10, mX, mY))
                return;
            if (++uMinPage > uMaxPage - 1)
            {
                uMinPage = uMaxPage - 1;
                return;
            }
        }
        Set();
        Off();
        return;
    }
    bIsClick[1] = 0;
    if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3994], uX + 172, uY + 414, mX, mY))
        return;
    if (mMYINFO->mUseAvatar.aKillOtherTribe < my.mCraft[uMinPage].cp)
    {
        mBASICUI->Insert1(871);
        return;
    }

    ITEM_INFO* tITEM_INFO1 = mITEM->Search(uInv[0][0]);
    ITEM_INFO* tITEM_INFO2 = mITEM->Search(uInv[1][0]);
    ITEM_INFO* tITEM_INFO3 = mITEM->Search(uInv[2][0]);
    ITEM_INFO* tITEM_INFO4 = mITEM->Search(uInv[3][0]);

    switch (uMinPage)
    {
    case 0:
        if (!tITEM_INFO1 || !tITEM_INFO2 || !tITEM_INFO3 || !tITEM_INFO4)
        {
        LABEL_INVALID:
            mBASICUI->Insert1(728);
            return;
        }
        if ((uInv[2][0] != 2150 && uInv[2][0] != 1878) || (uInv[3][0] != 2150 && uInv[3][0] != 1878))
        {
            goto LABEL_INVALID;
        }
        if (
            tITEM_INFO1->iType != 4 || tITEM_INFO2->iType != 4 ||
            tITEM_INFO1->iSort != 22 || tITEM_INFO2->iSort != 22 ||
            tITEM_INFO1->iMartialLevelLimit < 1 || tITEM_INFO2->iMartialLevelLimit < 1 ||
            mPET->ReturnGrowPercent(uInv[0][0], uInv[0][4]) != 200.0f ||
            mPET->ReturnGrowPercent(uInv[1][0], uInv[1][4]) != 200.0f
            )
        {
            goto LABEL_INVALID;
        }
        break;
        //for ( i = 0; i < 4; i++ )
            //{
            //    if ( uSlot[uMinPage].Val[i] >= 1 )
            //    {
            //        if ( nPage[i] == -1 )
            //            break;
            //        if ( i && i != 1 )
            //        {
            //            if ( i == 2 )
            //            {
            //                if ( uInv[2][0] != 2150 && uInv[2][0] != 1878 )
            //                    goto LABEL_224;
            //            }
            //            else if ( i == 3 && uInv[3][0] != 2150 && uInv[3][0] != 1878 )
            //            {
            //                goto LABEL_224;
            //            }
            //        }
            //        else
            //        {
            //            v9 = mITEM->Search(uInv[i][0]);
            //            if ( !v9 || v9->iType != 4 || v9->iSort != 22 || v9->iMartialLevelLimit < 1 || mPET->ReturnGrowPercent(uInv[i][0], uInv[i][4]) != 200.0f )
            //                goto LABEL_224;
            //        }
            //    }
            //    else if ( nPage[i] != -1 )
            //    {
            //        break;
            //    }
            //}
            //if ( i >= 4 )
            //    goto LABEL_225;
            //goto LABEL_224;
    case 1:
        if (!tITEM_INFO1 || !tITEM_INFO2 || !tITEM_INFO3)
        {
            goto LABEL_INVALID;
        }
        if ((uInv[1][0] != 2150 && uInv[1][0] != 1878) || (uInv[2][0] != 2150 && uInv[2][0] != 1878))
        {
            goto LABEL_INVALID;
        }
#ifndef ALGPET_GEN2
        if (tITEM_INFO1->iSort != 28 && tITEM_INFO1->iSort != 31 && tITEM_INFO1->iSort != 32 && tITEM_INFO1->iSort != 33)
#else
        if (tITEM_INFO1->iSort != 28)
#endif
        {
            goto LABEL_INVALID;
        }
        break;
#ifdef ALGPET_GEN2
    case 2:
        if (!tITEM_INFO1 || !tITEM_INFO2 || !tITEM_INFO3)
        {
            goto LABEL_INVALID;
        }
        if ((uInv[1][0] != 2150 && uInv[1][0] != 1878) || (uInv[2][0] != 2150 && uInv[2][0] != 1878))
        {
            goto LABEL_INVALID;
        }
        if (tITEM_INFO1->iSort != 31 && tITEM_INFO1->iSort != 32)
        {
            goto LABEL_INVALID;
        }
        break;
    case 3:
        if (!tITEM_INFO1 || !tITEM_INFO2 || !tITEM_INFO3)
        {
            goto LABEL_INVALID;
        }
        if ((uInv[1][0] != 2150 && uInv[1][0] != 1878) || (uInv[2][0] != 2150 && uInv[2][0] != 1878))
        {
            goto LABEL_INVALID;
        }
        if (tITEM_INFO1->iSort != 33)
        {
            goto LABEL_INVALID;
        }
        break;
#endif
        //v13 = 0;
            //while ( v13 < 4 )
            //{
            //    if ( uSlot[uMinPage].Val[v13] >= 1 )
            //    {
            //        if ( nPage[v13] != -1 )
            //        {
            //            if ( v13 )
            //            {
            //                if ( v13 == 1 )
            //                {
            //                    if ( uInv[1][0] == 2150 || uInv[1][0] == 1878 )
            //                        goto LABEL_41;
            //                }
            //                else if ( v13 != 2 || uInv[2][0] == 2150 || uInv[2][0] == 1878 )
            //                {
            //                    goto LABEL_41;
            //                }
            //            }
            //            else
            //            {
            //                v10 = mITEM->Search(uInv[0][0]);
            //                if ( v10 && v10->iSort == 28 && v10->iIndex != 2253 && v10->iIndex != 2254 && v10->iIndex != 2261 && v10->iIndex != 2262 && v10->iIndex != 2300 && v10->iIndex != 2301 )
            //                    goto LABEL_41;
            //            }
            //            goto LABEL_224;
            //        }
            //    }
            //    else if ( nPage[v13] == -1 )
            //    {
            //        LABEL_41:
            //        ++v13;
            //        continue;
            //    }
            //    break;
            //}
            //if ( v13 >= 4 )
            //    goto LABEL_225;
            //goto LABEL_224;
        /*case 2:
            v14 = 0;
            while ( v14 < 4 )
            {
                if ( uSlot[uMinPage].Val[v14] >= 1 )
                {
                    if ( nPage[v14] != -1 )
                    {
                        if ( v14 )
                        {
                            if ( v14 == 1 && uInv[1][0] != 2150 && uInv[1][0] != 1878 )
                                goto LABEL_224;
                        }
                        else if ( !mITEM->Search(uInv[0][0]) || uInv[0][0] != 2248 )
                        {
                            goto LABEL_224;
                        }
LABEL_72:
                        ++v14;
                        continue;
                    }
                }
                else if ( nPage[v14] == -1 )
                {
                    goto LABEL_72;
                }
                break;
            }
            if ( v14 >= 4 )
                goto LABEL_225;
            goto LABEL_224;
        case 3:
            v15 = 0;
            while ( v15 < 4 )
            {
                if ( uSlot[uMinPage].Val[v15] >= 1 )
                {
                    if ( nPage[v15] != -1 )
                    {
                        if ( v15 )
                        {
                            if ( v15 == 1 && uInv[1][0] != 2150 && uInv[1][0] != 1878 )
                                goto LABEL_224;
                        }
                        else
                        {
                            if ( !tITEM_INFO1 || tITEM_INFO1->iSort != 29 )
                                goto LABEL_224;
                        }
LABEL_93:
                        ++v15;
                        continue;
                    }
                }
                else if ( nPage[v15] == -1 )
                {
                    goto LABEL_93;
                }
                break;
            }
            if ( v15 >= 4 )
                goto LABEL_225;
            goto LABEL_224;
        case 4:
            v16 = 0;
            while ( v16 < 4 )
            {
                if ( uSlot[uMinPage].Val[v16] >= 1 )
                {
                    if ( nPage[v16] != -1 )
                    {
                        if ( v16 )
                        {
                            if ( v16 == 1 )
                            {
                                if ( uInv[1][0] != 2286 )
                                    goto LABEL_224;
                            }
                            else if ( v16 == 2 && uInv[2][0] != 2150 && uInv[2][0] != 1878 )
                            {
                                goto LABEL_224;
                            }
                        }
                        else if ( uInv[0][0] != 1307 && uInv[0][0] != 1308 && uInv[0][0] != 1309 && uInv[0][0] != 1315 && uInv[0][0] != 1319 && uInv[0][0] != 1322 && uInv[0][0] != 17058 && uInv[0][0] != 1325 && uInv[0][0] != 1328 )
                        {
                            goto LABEL_224;
                        }
LABEL_113:
                        ++v16;
                        continue;
                    }
                }
                else if ( nPage[v16] == -1 )
                {
                    goto LABEL_113;
                }
                break;
            }
            if ( v16 >= 4 )
                goto LABEL_225;
            goto LABEL_224;
        case 5:
            v17 = 0;
            while ( v17 < 4 )
            {
                if ( uSlot[uMinPage].Val[v17] >= 1 )
                {
                    if ( nPage[v17] != -1 )
                    {
                        if ( v17 )
                        {
                            if ( v17 == 1 )
                            {
                                if ( uInv[1][0] != 2286 )
                                    goto LABEL_224;
                            }
                            else if ( v17 == 2 && uInv[2][0] != 2150 && uInv[2][0] != 1878 )
                            {
                                goto LABEL_224;
                            }
                        }
                        else if ( uInv[0][0] != 1307 && uInv[0][0] != 1308 && uInv[0][0] != 1309 && uInv[0][0] != 1315 && uInv[0][0] != 1319 && uInv[0][0] != 1322 && uInv[0][0] != 17058 && uInv[0][0] != 1325 && uInv[0][0] != 1328 )
                        {
                            goto LABEL_224;
                        }
LABEL_144:
                        ++v17;
                        continue;
                    }
                }
                else if ( nPage[v17] == -1 )
                {
                    goto LABEL_144;
                }
                break;
            }
            if ( v17 >= 4 )
                goto LABEL_225;
            goto LABEL_224;
        case 6:
            v18 = 0;
            while ( v18 < 4 )
            {
                if ( uSlot[uMinPage].Val[v18] >= 1 )
                {
                    if ( nPage[v18] != -1 )
                    {
                        if ( v18 )
                        {
                            if ( v18 == 1 )
                            {
                                if ( uInv[1][0] != 2286 )
                                    goto LABEL_224;
                            }
                            else if ( v18 == 2 && uInv[2][0] != 2150 && uInv[2][0] != 1878 )
                            {
                                goto LABEL_224;
                            }
                        }
                        else if ( uInv[0][0] != 1307 && uInv[0][0] != 1308 && uInv[0][0] != 1309 && uInv[0][0] != 1315 && uInv[0][0] != 1319 && uInv[0][0] != 1322 && uInv[0][0] != 17058 && uInv[0][0] != 1325 && uInv[0][0] != 1328 )
                        {
                            goto LABEL_224;
                        }
LABEL_174:
                        ++v18;
                        continue;
                    }
                }
                else if ( nPage[v18] == -1 )
                {
                    goto LABEL_174;
                }
                break;
            }
            if ( v18 >= 4 )
                goto LABEL_225;
LABEL_224:
            mBASICUI->Insert1(728);
            return;
        case 7:
            v19 = 0;
            while ( v19 < 4 )
            {
                if ( uSlot[uMinPage].Val[v19] >= 1 )
                {
                    if ( nPage[v19] != -1 )
                    {
                        if ( v19 )
                        {
                            if ( v19 == 1 )
                            {
                                if ( uInv[1][0] != 2286 )
                                    goto LABEL_224;
                            }
                            else if ( v19 == 2 && uInv[2][0] != 2150 && uInv[2][0] != 1878 )
                            {
                                goto LABEL_224;
                            }
                        }
                        else if ( uInv[0][0] != 1895 )
                        {
                            goto LABEL_224;
                        }
LABEL_205:
                        ++v19;
                        continue;
                    }
                }
                else if ( nPage[v19] == -1 )
                {
                    goto LABEL_205;
                }
                break;
            }
            if ( v19 < 4 )
                goto LABEL_224;
LABEL_225:
            if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
            {
               mTRANSFER->T_MAKE_ITEM2_SEND(uMinPage, nPage[0], nIndex[0], nPage[1], nIndex[1], nPage[2], nIndex[2], nPage[3], nIndex[3]);
                mMYINFO->mCheckSendItemPacket = 1;
                mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
            }
            return;
        default:
            goto LABEL_225;*/
    default:
        return;
    }
    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
    {
        mTRANSFER->T_MAKE_ITEM2_SEND(uMinPage, nPage[0], nIndex[0], nPage[1], nIndex[1], nPage[2], nIndex[2], nPage[3], nIndex[3]);
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
    }
}

void NPCUI::Draw_066(int mX, int mY)
{
    ITEM_INFO* v10;
    ITEM_INFO* v11;
    ITEM_INFO* v12;
    char tString[1000];
    int i;

    mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3993]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3993], uX, uY);
    sprintf(tString, "%d / %d", uMinPage + 1, uMaxPage);
    mUTIL->DrawFont2D(tString, (uX + 114) - mUTIL->ReturnStringLength(tString) / 2, (uY + 13), 3);
    if (my.mCraft[uMinPage].cp > 0)
    {
        sprintf(tString, "%s : %d (%s)", mMESSAGE->Return(215), my.mCraft[uMinPage].cp, mMESSAGE->Return(239));
        mUTIL->DrawFont2D(tString, uX + 15, uY + 415, 21);
    }
    //switch ( uMinPage )
    //{
    //    case 0:
    //    case 1:
    //    case 2:
    //    case 3:
    //    case 4:
    //    case 5:
    //    case 6:
    //        sprintf(tString, "%s : %d (%s)", mMESSAGE->Return(215), 100, mMESSAGE->Return(239));
    //        mUTIL->DrawFont2D(tString, uX + 15, uY + 415, 21);
    //        break;
    //}
    for (i = 0; i < 4; i++)
    {
        if (uSlot[uMinPage].Val[i] >= 1)
        {
            v10 = mITEM->Search(uSlot[uMinPage].Val[i]);
            if (v10)
            {
                Img2::Display(v10->iDataNumber2D - 1, uX + 52 * i + 11, uY + 74);
            }
        }
    }
    if (uSlot[uMinPage].Val[4] > 0)
    {
        v11 = mITEM->Search(uSlot[uMinPage].Val[4]);
        if (v11)
        {
            Img2::Display(v11->iDataNumber2D - 1, uX + 89, uY + 180);
        }
    }
    for (i = 0; i < 4; ++i)
    {
        if (nPage[i] != -1)
        {
            v12 = mITEM->Search(uInv[i][0]);
            if (v12)
            {
                Img2::Display(v12->iDataNumber2D - 1, uX + 52 * i + 11, uY + 327);
            }
        }
    }
    if (bIsClick[0])
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
    if (bIsClick[1])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3995], uX + 172, uY + 414);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3994], uX + 172, uY + 414, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3994], uX + 172, uY + 414);
    }
    if (bIsClick[2])
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 56, uY + 10);
    if (bIsClick[3])
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 154, uY + 10);
}

void NPCUI::DrawForRollover_066(int mX, int mY)
{
    int v4;

    if (!mINVENUI->DrawForRollover(mX, mY))
    {
        v4 = GetMake2Index1(mX, mY);
        if (v4 != -1)
        {
            switch (v4)
            {
            case 0:
            case 1:
            case 2:
            case 3:
                mINVENUI->IsFindItem(mX, mY, uInv[v4][0], 0, uInv[v4][4], 1, uInv[v4][6], uInv[v4][7], uInv[v4][8], 0, 0, 0, 0, 0, 0);
                break;
            case 4:
                mINVENUI->IsFindItem(mX, mY, uSlot[uMinPage].Val[0], 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                break;
            case 5:
                mINVENUI->IsFindItem(mX, mY, uSlot[uMinPage].Val[1], 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                break;
            case 6:
                mINVENUI->IsFindItem(mX, mY, uSlot[uMinPage].Val[2], 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                break;
            case 7:
                mINVENUI->IsFindItem(mX, mY, uSlot[uMinPage].Val[3], 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                break;
            case 8:
                mINVENUI->IsFindItem(mX, mY, uSlot[uMinPage].Val[4], 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                break;
            }
        }
    }
}

void NPCUI::RButtonDown_066(int mX, int mY)
{
    int v5;

    mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3993]);
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3993], uX, uY, mX, mY))
    {
        v5 = GetMake2Index1(mX, mY);
        if (v5 != -1)
        {
            if (mITEM->Search(uInv[v5][0]))
            {
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][0] = uInv[v5][0];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][1] = uInv[v5][1];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][2] = uInv[v5][2];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][3] = uInv[v5][3];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][4] = uInv[v5][4];
                mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][5] = uInv[v5][5];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[v5]][nIndex[v5]][0] = uInv[v5][6];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[v5]][nIndex[v5]][1] = uInv[v5][7];
                mMYINFO->mUseAvatar.aInvenSocket[nPage[v5]][nIndex[v5]][2] = uInv[v5][8];
                nPage[v5] = -1;
                nIndex[v5] = 0;
                uInv[v5][0] = 0;
                uInv[v5][1] = 0;
                uInv[v5][2] = 0;
                uInv[v5][3] = 0;
                uInv[v5][4] = 0;
                uInv[v5][5] = 0;
                uInv[v5][6] = 0;
                uInv[v5][7] = 0;
                uInv[v5][8] = 0;
            }
        }
    }
}

int NPCUI::GetMake2Index1(int mX, int mY)
{
    int result;

    if (!mActive || nWorkIdx != 66)
        return -1;
    mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3993]);
    if (mX <= uX + 11 || mX >= uX + 61 || mY <= uY + 327 || mY >= uY + 377)
    {
        if (mX <= uX + 63 || mX >= uX + 113 || mY <= uY + 327 || mY >= uY + 377)
        {
            if (mX <= uX + 115 || mX >= uX + 165 || mY <= uY + 327 || mY >= uY + 377)
            {
                if (mX <= uX + 167 || mX >= uX + 217 || mY <= uY + 327 || mY >= uY + 377)
                {
                    if (mX <= uX + 11 || mX >= uX + 61 || mY <= uY + 74 || mY >= uY + 124)
                    {
                        if (mX <= uX + 63 || mX >= uX + 113 || mY <= uY + 74 || mY >= uY + 124)
                        {
                            if (mX <= uX + 115 || mX >= uX + 165 || mY <= uY + 74 || mY >= uY + 124)
                            {
                                if (mX <= uX + 167 || mX >= uX + 217 || mY <= uY + 74 || mY >= uY + 124)
                                {
                                    if (mX <= uX + 89 || mX >= uX + 139 || mY <= uY + 180 || mY >= uY + 230)
                                    {
                                        result = -1;
                                    }
                                    else if (uSlot[uMinPage].Val[4] <= 0)
                                    {
                                        result = -1;
                                    }
                                    else
                                    {
                                        result = 8;
                                    }
                                }
                                else if (uSlot[uMinPage].Val[3] <= 0)
                                {
                                    result = -1;
                                }
                                else
                                {
                                    result = 7;
                                }
                            }
                            else if (uSlot[uMinPage].Val[2] <= 0)
                            {
                                result = -1;
                            }
                            else
                            {
                                result = 6;
                            }
                        }
                        else if (uSlot[uMinPage].Val[1] <= 0)
                        {
                            result = -1;
                        }
                        else
                        {
                            result = 5;
                        }
                    }
                    else if (uSlot[uMinPage].Val[0] <= 0)
                    {
                        result = -1;
                    }
                    else
                    {
                        result = 4;
                    }
                }
                else if (nPage[3] == -1)
                {
                    result = -1;
                }
                else
                {
                    result = 3;
                }
            }
            else if (nPage[2] == -1)
            {
                result = -1;
            }
            else
            {
                result = 2;
            }
        }
        else if (nPage[1] == -1)
        {
            result = -1;
        }
        else
        {
            result = 1;
        }
    }
    else if (nPage[0] == -1)
    {
        result = -1;
    }
    else
    {
        result = 0;
    }
    return result;
}

int NPCUI::GetMake2Index2(int mX, int mY)
{
    int result;

    if (!mActive || nWorkIdx != 66)
        return -1;
    mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3993]);
    if (mX <= uX + 11 || mX >= uX + 61 || mY <= uY + 327 || mY >= uY + 377)
    {
        if (mX <= uX + 63 || mX >= uX + 113 || mY <= uY + 327 || mY >= uY + 377)
        {
            if (mX <= uX + 115 || mX >= uX + 165 || mY <= uY + 327 || mY >= uY + 377)
            {
                if (mX <= uX + 167 || mX >= uX + 217 || mY <= uY + 327 || mY >= uY + 377)
                {
                    result = -1;
                }
                else if (nPage[3] == -1)
                {
                    result = 3;
                }
                else
                {
                    result = -1;
                }
            }
            else if (nPage[2] == -1)
            {
                result = 2;
            }
            else
            {
                result = -1;
            }
        }
        else if (nPage[1] == -1)
        {
            result = 1;
        }
        else
        {
            result = -1;
        }
    }
    else if (nPage[0] == -1)
    {
        result = 0;
    }
    else
    {
        result = -1;
    }
    return result;
}

#pragma endregion NPC066
