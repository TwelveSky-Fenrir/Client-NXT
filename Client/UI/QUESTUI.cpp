#include "H01_Platform.h"
#include "H07_GUI.h"

#pragma region QUESTUI

BOOL QUESTUI::Init( void )
{
    mActive = 0;
    return 1;
}

void QUESTUI::Free( void )
{
}

void QUESTUI::InitForEnterZone( void )
{
    Init();
}

void QUESTUI::Set( int tQuestSort )
{
    int i;

    if ( mUTIL->CheckInfiniteBattleZone() )
    {
        mBASICUI->Insert1(1352);
    }
    else if ( mMYINFO->mUseAvatar.aQuestInfo[1] == 1 )
    {
        mQUEST_INFO = mQUEST->Search(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aQuestInfo[0]);
        if ( mQUEST_INFO )
        {
            mActive = 1;
            for ( i = 0; i < 3; ++i )
                bIsClick[i] = 0;
            mQuestSort = tQuestSort;
        }
    }
    else
    {
        mBASICUI->Insert1(21);
    }
}

void QUESTUI::Off( void )
{
    if ( mActive )
    {
        mActive = 0;
    }
}

BOOL QUESTUI::LBUTTONDOWN( int mX, int mY )
{
    if ( !mActive )
        return 0;
    if ( mQuestSort == 1 )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2425]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2425]);
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[911], uX + 614, uY + 383, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[0] = 1;
            return 1;
        }
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[909], uX + 667, uY + 383, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[1] = 1;
            return 1;
        }
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2425], uX, uY, mX, mY) )
            return 1;
    }
    else if ( mQuestSort == 2 )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[904]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[904]);
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[909], uX + 344, uY + 416, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[2] = 1;
            return 1;
        }
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[904], uX, uY, mX, mY) )
            return 1;
    }
    return 0;
}

BOOL QUESTUI::LBUTTONUP( int mX, int mY )
{
    BOOL result;

    if ( !mActive )
        return 0;
    if ( mQuestSort != 1 )
    {
        if ( mQuestSort == 2 )
        {
            uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[904]);
            uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[904]);
            if ( bIsClick[2] )
            {
                bIsClick[2] = 0;
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[909], uX + 344, uY + 416, mX, mY) )
                    Off();
                return 1;
            }
        }
        return 0;
    }
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2425]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2425]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[911], uX + 614, uY + 383, mX, mY) )
        {
            if ( mQUEST_INFO->qType == 1 )
            {
                mBASICUI->Insert1(46);
                result = 1;
            }
            else
            {
                if ( mMYINFO->ReturnQuestEndConditionState() )
                {
                    mBASICUI->Insert1(447);
                }
                else
                {
                    mCBOXUI->Set(15, mMESSAGE->Return(440), aEmptyChar);
                    Off();
                }
                result = 1;
            }
        }
        else
        {
            result = 1;
        }
    }
    else
    {
        if ( !bIsClick[1] )
            return 0;
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[909], uX + 667, uY + 383, mX, mY) )
            Off();
        result = 1;
    }
    return result;
}

BOOL QUESTUI::RBUTTONDOWN( int mX, int mY )
{
    return 0;
}

BOOL QUESTUI::RBUTTONUP( int mX, int mY )
{
    return 0;
}

BOOL QUESTUI::KEYBOARD( void )
{
    BOOL result;
    DWORD i, j;

    if ( mActive )
    {
        for ( i = 0; i < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[i].dwData & 0x80) == 0; ++i )
            ;
        if ( i != mGXD->mKeyboardBufferedDataNum && mGXD->mKeyboardBufferedData[i].dwOfs == DIK_M )
        {
            Off();
            result = 1;
        }
        else
        {
            result = 0;
        }
    }
    else if ( mMAIN->mMainMode == 6 && mMAIN->mSubMode == 4 )
    {
        for ( j = 0; j < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[j].dwData & 0x80) == 0; ++j )
            ;
        if ( j == mGXD->mKeyboardBufferedDataNum )
        {
            result = 0;
        }
        else if ( mGXD->mKeyboardBufferedData[j].dwOfs == DIK_M )
        {
            mUI->OffAllSubUI(1);
            Set(1);
            result = 1;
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
    return result;
}

void QUESTUI::Draw( int mX, int mY )
{
    MONSTER_INFO *v89;
    MONSTER_INFO *v90;
    ITEM_INFO *v91;
    char tString[1000];
    ITEM_INFO *v93;
    int i;
    NPC_INFO *v95;

    if ( mActive )
    {
        if ( mQuestSort == 1 )
        {
            uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2425]);
            uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2425]);
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2425], uX, uY, mX, mY) )
                mPOINTER->Set(0);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2425], uX, uY);
            v95 = mNPC->Search(mQUEST_INFO->qStartNPCNumber);
            if ( v95 )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[v95->nDataSortNumber2D - 1], uX + 31, uY + 27);
                strcpy(tString, v95->nName);
                mUTIL->DrawFont2D(tString, (uX + 192) - mUTIL->ReturnStringLength(tString) / 2, (uY + 54), mUTIL->ReturnNPCNameColor(v95->nIndex));
                for ( i = 0; i < 15; ++i )
                    mUTIL->DrawFont2D(mQUEST_INFO->qHurrySpeech[i], uX + 37, uY + 19 * i + 107, mQUEST_INFO->qHurrySpeechColor[i]);
                char* v7;
                if (mQUEST_INFO->qType == 1)
                    v7 = mMESSAGE->Return(441);
                else
                    v7 = mMESSAGE->Return(442);
                sprintf(tString, "%s(%s)", mQUEST_INFO->qSubject, v7);
                mUTIL->DrawFont2D(tString, (uX + 559) - mUTIL->ReturnStringLength(tString) / 2, (uY + 98), 11);
                switch ( mMYINFO->mUseAvatar.aQuestInfo[2] )
                {
                    case 1:
                        v89 = mMONSTER->Search(mQUEST_INFO->qSolution[0]);
                        if ( v89 )
                        {
                            sprintf(tString, "[%s] (%d)%s", v89->mName, mQUEST_INFO->qSolution[1], mMESSAGE->Return(443));
                            mUTIL->DrawFont2D(tString, (uX + 559) - mUTIL->ReturnStringLength(tString) / 2, (uY + 175), 1);
                            int v86 = mMYINFO->ReturnQuestPresentState();
                            if ( v86 == 2 )
                            {
                                sprintf(tString, "[%s] (%d)%s", v89->mName, mMYINFO->mUseAvatar.aQuestInfo[4], mMESSAGE->Return(444));
                                mUTIL->DrawFont2D(tString, (uX + 559) - mUTIL->ReturnStringLength(tString) / 2, (uY + 289), 5);
                                goto LABEL_70;
                            }
                            if ( v86 != 3 )
                                goto LABEL_70;
                            sprintf(tString, "%s", mMESSAGE->Return(445));
                            mUTIL->DrawFont2D(tString, (uX + 559) - mUTIL->ReturnStringLength(tString) / 2, (uY + 270), 5);
                            v95 = mNPC->Search(mQUEST_INFO->qEndNPCNumber);
                            if ( v95 )
                                goto LABEL_69;
                        }
                        break;
                    case 2:
                        v93 = mITEM->Search(mQUEST_INFO->qSolution[0]);
                        if ( v93 )
                        {
                            sprintf(tString, "[%s] %s", v93->iName, mMESSAGE->Return(449));
                            mUTIL->DrawFont2D(tString, (uX + 559) - mUTIL->ReturnStringLength(tString) / 2, (uY + 175), 1);
                            if ( mMYINFO->ReturnQuestPresentState() != 3 )
                                goto LABEL_70;
                            v95 = mNPC->Search(mQUEST_INFO->qEndNPCNumber);
                            if ( v95 )
                            {
                                sprintf(tString, "[%s]%s", v95->nName, mMESSAGE->Return(446));
                                mUTIL->DrawFont2D(tString, (uX + 559) - mUTIL->ReturnStringLength(tString) / 2, (uY + 289), 5);
                                goto LABEL_70;
                            }
                        }
                        break;
                    case 3:
                        v93 = mITEM->Search(mQUEST_INFO->qSolution[0]);
                        if ( v93 )
                        {
                            sprintf(tString, "[%s] %s", v93->iName, mMESSAGE->Return(450));
                            mUTIL->DrawFont2D(tString, (uX + 559) - mUTIL->ReturnStringLength(tString) / 2, (uY + 175), 1);
                            int v85 = mMYINFO->ReturnQuestPresentState();
                            if ( v85 == 2 )
                            {
                                v95 = mNPC->Search(mQUEST_INFO->qStartNPCNumber);
                                if ( v95 )
                                    goto LABEL_69;
                            }
                            else
                            {
                                if ( v85 != 3 )
                                    goto LABEL_70;
                                v95 = mNPC->Search(mQUEST_INFO->qEndNPCNumber);
                                if ( v95 )
                                    goto LABEL_69;
                            }
                        }
                        break;
                    case 4:
                        v93 = mITEM->Search(mQUEST_INFO->qSolution[0]);
                        if ( v93 )
                        {
                            char* v28;
                            if ( mQUEST_INFO->qStartNPCNumber == mQUEST_INFO->qEndNPCNumber )
                                v28 = mMESSAGE->Return(452);
                            else
                                v28 = mMESSAGE->Return(455);
                            sprintf(tString, "[%s] %s", v93->iName, v28 );
                            mUTIL->DrawFont2D(tString, (uX + 559) - mUTIL->ReturnStringLength(tString) / 2, (uY + 175), 1);
                            int v84 = mMYINFO->ReturnQuestPresentState();
                            if ( v84 == 2 )
                            {
                                v95 = mNPC->Search(mQUEST_INFO->qKeyNPCNumber[0]);
                                if ( v95 )
                                    goto LABEL_69;
                            }
                            else
                            {
                                if ( v84 != 3 )
                                    goto LABEL_70;
                                v95 = mNPC->Search(mQUEST_INFO->qEndNPCNumber);
                                if ( v95 )
                                    goto LABEL_69;
                            }
                        }
                        break;
                    case 5:
                        v90 = mMONSTER->Search(mQUEST_INFO->qSolution[0]);
                        if ( v90 )
                        {
                            sprintf(tString, "[%s] %s", v90->mName, mMESSAGE->Return(448));
                            mUTIL->DrawFont2D(tString, (uX + 559) - mUTIL->ReturnStringLength(tString) / 2, (uY + 175), 1);
                            if ( mMYINFO->ReturnQuestPresentState() != 3 )
                                goto LABEL_70;
                            sprintf(tString, "%s", mMESSAGE->Return(445));
                            mUTIL->DrawFont2D(tString, (uX + 559) - mUTIL->ReturnStringLength(tString) / 2, (uY + 270), 5);
                            v95 = mNPC->Search(mQUEST_INFO->qEndNPCNumber);
                            if ( v95 )
                            {
                                sprintf(tString, "[%s]%s", v95->nName, mMESSAGE->Return(446));
                                mUTIL->DrawFont2D(tString, (uX + 559) - mUTIL->ReturnStringLength(tString) / 2, (uY + 289), 5);
                                goto LABEL_70;
                            }
                        }
                        break;
                    case 6:
                        v93 = mITEM->Search(mQUEST_INFO->qSolution[0]);
                        if ( v93 )
                        {
                            v91 = mITEM->Search(mQUEST_INFO->qSolution[1]);
                            if ( v91 )
                            {
                                sprintf(tString, "[%s]<->[%s] %s", v93->iName, v91->iName, mMESSAGE->Return(451));
                                mUTIL->DrawFont2D(tString, (uX + 559) - mUTIL->ReturnStringLength(tString) / 2, (uY + 175), 1);
                                switch ( mMYINFO->ReturnQuestPresentState() )
                                {
                                    case 2:
                                        v95 = mNPC->Search(mQUEST_INFO->qStartNPCNumber);
                                        if ( v95 )
                                            goto LABEL_69;
                                        break;
                                    case 3:
                                        v95 = mNPC->Search(mQUEST_INFO->qKeyNPCNumber[0]);
                                        if ( v95 )
                                            goto LABEL_69;
                                        break;
                                    case 4:
                                        v95 = mNPC->Search(mQUEST_INFO->qStartNPCNumber);
                                        if ( v95 )
                                            goto LABEL_69;
                                        break;
                                    case 5:
                                        v95 = mNPC->Search(mQUEST_INFO->qEndNPCNumber);
                                        if ( v95 )
                                            goto LABEL_69;
                                        break;
                                    default:
                                        goto LABEL_70;
                                }
                            }
                        }
                        break;
                    case 7:
                        v95 = mNPC->Search(mQUEST_INFO->qEndNPCNumber);
                        if ( v95 )
                        {
                            sprintf(tString, "[%s] %s", v95->nName, mMESSAGE->Return(453));
                            mUTIL->DrawFont2D(tString, (uX + 559) - mUTIL->ReturnStringLength(tString) / 2, (uY + 175), 1);
                            if ( mMYINFO->ReturnQuestPresentState() != 2 )
                                goto LABEL_70;
                            v95 = mNPC->Search(mQUEST_INFO->qEndNPCNumber);
                            if ( v95 )
                            {
                                sprintf(tString, "[%s]%s", v95->nName, mMESSAGE->Return(446));
                                mUTIL->DrawFont2D(tString, (uX + 559) - mUTIL->ReturnStringLength(tString) / 2, (uY + 289), 5);
                                goto LABEL_70;
                            }
                        }
                        break;
                    case 8:
                        sprintf(tString, "%s%s", mZONENAME->Return(mQUEST_INFO->qSolution[0]), mMESSAGE->Return(454));
                        mUTIL->DrawFont2D(tString, (uX + 559) - mUTIL->ReturnStringLength(tString) / 2, (uY + 175), 1);
                        if ( mMYINFO->ReturnQuestPresentState() != 3 )
                            goto LABEL_70;
                        sprintf(tString, "%s", mMESSAGE->Return(445));
                        mUTIL->DrawFont2D(tString, (uX + 559) - mUTIL->ReturnStringLength(tString) / 2, (uY + 270), 5);
                        v95 = mNPC->Search(mQUEST_INFO->qEndNPCNumber);
                        if ( v95 )
                        {
LABEL_69:
                            sprintf(tString, "[%s]%s", v95->nName, mMESSAGE->Return(446));
                            mUTIL->DrawFont2D(tString, (uX + 559) - mUTIL->ReturnStringLength(tString) / 2, (uY + 289), 5);
                            goto LABEL_70;
                        }
                        break;
                    default:
LABEL_70:
                        if ( bIsClick[0] )
                        {
                            GIMAGE2D::Display(&mGDATA->mUI_MAIN[913], uX + 614, uY + 383);
                        }
                        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[911], uX + 614, uY + 383, mX, mY) )
                        {
                            GIMAGE2D::Display(&mGDATA->mUI_MAIN[912], uX + 614, uY + 383);
                        }
                        else
                        {
                            GIMAGE2D::Display(&mGDATA->mUI_MAIN[911], uX + 614, uY + 383);
                        }
                        if ( bIsClick[1] )
                        {
                            GIMAGE2D::Display(&mGDATA->mUI_MAIN[910], uX + 667, uY + 383);
                        }
                        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[909], uX + 667, uY + 383, mX, mY) )
                        {
                            GIMAGE2D::Display(&mGDATA->mUI_MAIN[909], uX + 667, uY + 383);
                        }
                        break;
                }
            }
        }
        else if ( mQuestSort == 2 )
        {
            uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[904]);
            uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[904]);
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[904], uX, uY, mX, mY) )
                mPOINTER->Set(0);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[904], uX, uY);
            v95 = mNPC->Search(mQUEST_INFO->qStartNPCNumber);
            if ( v95 )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[v95->nDataSortNumber2D - 1], uX + 31, uY + 27);
                strcpy(tString, v95->nName);
                mUTIL->DrawFont2D(tString, (uX + 192) - (mUTIL->ReturnStringLength(tString)) / 2, (uY + 54), mUTIL->ReturnNPCNameColor(v95->nIndex));
                for ( i = 0; i < 15; ++i )
                    mUTIL->DrawFont2D(mQUEST_INFO->qFailureSpeech[i], uX + 37, uY + 19 * i + 107, mQUEST_INFO->qFailureSpeechColor[i]);
                if ( bIsClick[2] )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[910], uX + 344, uY + 416);
                }
                else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[909], uX + 344, uY + 416, mX, mY) )
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[909], uX + 344, uY + 416);
                }
            }
        }
    }
}

BOOL QUESTUI::DrawForRollover( int mX, int mY )
{
    return 0;
}

#pragma endregion QUESTUI
