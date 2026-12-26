#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"
#include "function.h"

#pragma region NPC026
void NPCUI::Init_026( void )
{
    NPCUI_INIT(26);
}

void NPCUI::LButtonDown_026( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1477]);
    if (mINVENUI->LBUTTONDOWN(mX, mY))
        return;

    v5 = GetAddIndex1(mX, mY);
    if (v5 != -1)
    {
        GSOUND::PlayClick();
        if (v5)
            mCHOICEUI->Set(9, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
        else
            mCHOICEUI->Set(8, nPage[0], nIndex[0], uInv[0][0], uInv[0][1], uInv[0][2], uInv[0][3], uInv[0][4], uInv[0][5], 0, 0, 0);
        return;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
        return;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1478], uX + 172, uY + 414, mX, mY))
    {
        GSOUND::PlayClick();
        bIsClick[1] = 1;
        return;
    }
}

void NPCUI::LButtonUp_026( int mX, int mY )
{
    ITEM_INFO* v10;
    ITEM_INFO* v11;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1477]);
    if (mINVENUI->LBUTTONUP(mX, mY))
        return;

    if (bIsClick[0])
    {
        bIsClick[0] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY))
            OffForClickNPC();
        return;
    }
    if (bIsClick[1])
    {
        bIsClick[1] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1478], uX + 172, uY + 414, mX, mY))
            return;

        if (nPage[0] == -1 || nPage[1] == -1)
        {
            mBASICUI->Insert1(221);
            return;
        }
        v10 = mITEM->Search(uInv[0][0]);
        v11 = mITEM->Search(uInv[1][0]);
        if (!v10 || !v11)
            return;

        if (mUTIL->ReturnIUMaterialRate(v11->iIndex) <= 0)
        {
            if (v10->iSort != v11->iSort)
            {
                #ifdef MG5ORIGIN
                if (v10->iSort == 29)
                {
                    if (v11->iSort != ICAPE)
                    {
                        mBASICUI->Insert1(692);
                        return;
                    }
                }
                else
                {
                    mBASICUI->Insert1(695);
                    return;
                }
                #else
                mBASICUI->Insert1(692);
                return;
                #endif
            }
            if (v10->iCheckSetItem == 2 || v11->iCheckSetItem == 2)
            {
                if (v10->iCheckSetItem != v11->iCheckSetItem || v10->iType != v11->iType)
                {
                    mBASICUI->Insert1(698);
                    return;
                }
            }
            if (v10->iType == 3)
            {
                if (v11->iMartialLevel + v11->iLevel == v10->iMartialLevel + v10->iLevel)
                    goto LABEL_65;
            }
            else
            {
                if (v10->iType != 4)
                    goto LABEL_65;
                switch (v10->iLevel)
                {
                case 100:
                    if (v11->iLevel == 95)
                        goto LABEL_65;
                    break;
                case 110:
                    if (v11->iLevel == 105)
                        goto LABEL_65;
                    break;
                case LV_M1:
                case LV_M3:
                    if (v11->iLevel != 114)
                        break;
                    goto LABEL_65;
                case 118:
                    if (v11->iLevel == 117)
                        goto LABEL_65;
                    break;
                case 121:
                    if (v11->iLevel != 120)
                        break;
                    goto LABEL_65;
                case 124:
                    if (v11->iLevel == 123)
                        goto LABEL_65;
                    break;
                case 127:
                    if (v11->iLevel != 126)
                        break;
                    goto LABEL_65;
                case 130:
                    if (v11->iLevel == 129)
                        goto LABEL_65;
                    break;
                case 133:
                    if (v11->iLevel != 132)
                        break;
                    goto LABEL_65;
                case 136:
                    if (v11->iLevel == 135)
                        goto LABEL_65;
                    break;
                case 139:
                    if (v11->iLevel != 138)
                        break;
                    goto LABEL_65;
                case 142:
                    if (v11->iLevel == 141)
                        goto LABEL_65;
                    break;
                case 145:
                    if (v10->iMartialLevel >= 1)
                    {
                        if (v11->iMartialLevel + v11->iLevel == v10->iMartialLevel + v10->iLevel)
                            goto LABEL_65;
                    }
                    else if (v11->iLevel == 144 || v11->iLevel == 145)
                    {
                        goto LABEL_65;
                    }
                    break;
                default:
                    goto LABEL_65;
                }
            }
            mBASICUI->Insert1(693);
            return;
        }
    LABEL_65:
        if (mMYINFO->mUseAvatar.aMoney >= GetAddMoney(v10, mUTIL->ReturnIUValue(uInv[0][4]), mMYINFO->mLoginPremium, &mMYINFO->mUseAvatar))
        {
            if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
            {
                if (v11->iCheckSetItem == 2 && mUTIL->ReturnISValue(uInv[1][4]) > 0)
                {
                    mCBOXUI->Set(82, mMESSAGE->Return(2357), mMESSAGE->Return(2358));
                }
                else
                {
                    mTRANSFER->T_ADD_ITEM_SEND(nPage[0], nIndex[0], nPage[1], nIndex[1]);
                    mMYINFO->mCheckSendItemPacket = 1;
                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                }
            }
        }
        else
        {
            mBASICUI->Insert1(214);
        }
        return;

    }
}

CHANCE_RATIO GetAddRate( int mat, int IUValue, int tLuck, int tAddItemValue )
{
    CHANCE_RATIO val;
    int tProbability = 0;;
    
	switch ( mat )
	{
	case 2001: tProbability = 50;  break;
	case 2002: tProbability = 80;  break;
	case 2003: tProbability = 100;  break;
	default:
        tProbability = 65 - ( IUValue * 5 );
        if( tAddItemValue > 0 )
        {
            tProbability += 5;
        }
	    tProbability += (int) ( (float)tLuck / 300.0f );
        break;
    }

    val.success = tProbability;
    if( val.success > 100 )
        val.success = 100;
    val.failure = 100 - val.success;
    if( val.failure < 0 )
        val.failure = 0;
    return val;
}

void DrawAddRate( char *tString )
{
    CHANCE_RATIO val;
    int uX = mNPCUI->uX;
    int uY = mNPCUI->uY;
    if ( mNPCUI->nPage[0] != -1 && mNPCUI->nPage[1] != -1 )
    {
        val = GetAddRate( mNPCUI->uInv[1][0], mUTIL->ReturnIUValue( mNPCUI->uInv[0][4] ), mFACTOR->GetLuck(), mMYINFO->mUseAvatar.aAddItemValue );

        sprintf( tString, "Success Rate : %d%s", val.success, ccPercent );
        mUTIL->DrawFont2D( tString, uX + 15, uY + 355, 5);

        sprintf(tString, "Failure Rate : %d%s", val.failure, ccPercent);
        mUTIL->DrawFont2D(tString, uX + 15, uY + 385, 3 );
    }
}

void NPCUI::Draw_026( int mX, int mY )
{
    ITEM_INFO *v10;
    char tString[1000];

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1477]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[1477], uX, uY);
    if ( nPage[1] != -1 )
    {
        v10 = mITEM->Search(uInv[1][0]);
        if ( v10 )
        {
            if ( v10->iSort == 7 || v10->iSort == 11 )
                Img2::Display(v10->iDataNumber2D - 1, uX + 35, uY + 225);
            else
                Img2::Display(v10->iDataNumber2D - 1, uX + 22, uY + 212);
        }
    }
    if ( nPage[0] != -1 )
    {
        v10 = mITEM->Search(uInv[0][0]);
        if ( v10 )
        {
            if ( v10->iSort == 7 || v10->iSort == 11 )
                Img2::Display(v10->iDataNumber2D - 1, uX + 167, uY + 225);
            else
                Img2::Display(v10->iDataNumber2D - 1, uX + 154, uY + 212);
        }
    }
    if ( nPage[0] != -1 )
    {
        v10 = mITEM->Search(uInv[0][0]);
        if ( v10 )
        {
            char tMoneyString[128];
            int tMoneyColor;
            mUTIL->ChangeMoneyToString( GetAddMoney( v10, mUTIL->ReturnIUValue(uInv[0][4]), mMYINFO->mLoginPremium, &mMYINFO->mUseAvatar ), tMoneyString, &tMoneyColor );
            sprintf( tString, "%s : %s %s", mMESSAGE->Return(215), tMoneyString, mMESSAGE->Return(216) );
            //sprintf(tString, "%s : %d %s", mMESSAGE->Return(215), GetAddMoney( v10, mUTIL->ReturnIUValue(uInv[0][4]), mMYINFO->mLoginPremium, &mMYINFO->mUseAvatar ), mMESSAGE->Return(216));
            mUTIL->DrawFont2D(tString, uX + 15, uY + 415, 21);
        }
    }

    DrawAddRate( tString );

    if ( bIsClick[0] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
    if ( bIsClick[1] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1479], uX + 172, uY + 414);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1478], uX + 172, uY + 414, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1478], uX + 172, uY + 414);
    }
}

void NPCUI::DrawForRollover_026( int mX, int mY )
{
    int v4;

    if (mINVENUI->DrawForRollover(mX, mY))
        return;
    v4 = GetAddIndex1(mX, mY);
    if (v4 != -1)
        mINVENUI->IsFindItem(mX, mY, uInv[v4][0], 0, uInv[v4][4], 1, uInv[v4][6], uInv[v4][7], uInv[v4][8], 0, 0, 0, 0, 0, 0);
}

int NPCUI::GetAddIndex1( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 26 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1477]);
    if ( mX <= uX + 154 || mX >= uX + 204 || mY <= uY + 212 || mY >= uY + 262 )
    {
        if ( mX <= uX + 22 || mX >= uX + 72 || mY <= uY + 212 || mY >= uY + 262 )
        {
            result = -1;
        }
        else if ( nPage[1] == -1 )
        {
            result = -1;
        }
        else
        {
            result = 1;
        }
    }
    else if ( nPage[0] == -1 )
    {
        result = -1;
    }
    else
    {
        result = 0;
    }
    return result;
}

int NPCUI::GetAddIndex2( int mX, int mY )
{
    int result;

    if ( !mActive || nWorkIdx != 26 )
        return -1;
    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1477]);
    if ( mX <= uX + 154 || mX >= uX + 204 || mY <= uY + 212 || mY >= uY + 262 )
    {
        if ( mX <= uX + 22 || mX >= uX + 72 || mY <= uY + 212 || mY >= uY + 262 )
        {
            result = -1;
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

void NPCUI::RButtonDown_026( int mX, int mY )
{
    int v5;

    mMYINFO->AdjustScreenCoord( 299, 764, 182, &uX, &uY );
    uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1477]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1477], uX, uY, mX, mY ) )
    {
        v5 = GetAddIndex1( mX, mY);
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

#pragma endregion NPC026
