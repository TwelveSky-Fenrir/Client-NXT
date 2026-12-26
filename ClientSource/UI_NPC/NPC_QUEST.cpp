#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC002
void NPCUI::Init_002( void )
{
    int tItemReward, tQuestState;
    int i;

    if ( nInfo->nIndex == mMYINFO->ReturnQuestNextNPCNumber() )
    {
        tItemReward = mMYINFO->ReturnItemNumberForQuestReward();
        tQuestState = mMYINFO->ReturnQuestPresentState();
        switch ( mMYINFO->mUseAvatar.aQuestInfo[2] )
        {
            case 0:
                nQUEST = mQUEST->Search(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aQuestInfo[0] + 1);
                if ( nQUEST )
                {
                    nQuestSort = 1;
                    if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                    {
                        if ( nQUEST->qSort != 3 && nQUEST->qSort != 6 )
                            goto LABEL_78;
                        mINVENUI->PutInventory2(nQUEST->qSolution[0], &nQuestInvPage, &nQuestInvIndex, &nQuestInvX, &nQuestInvY);
                        if ( nQuestInvPage != -1 )
                            goto LABEL_78;
                        goto LABEL_75;
                    }
                }
                break;
            case 1:
            case 2:
            case 5:
            case 8:
                nQUEST = mQUEST->Search(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aQuestInfo[0]);
                if ( nQUEST )
                {
                    if ( tQuestState == 2 )
                    {
                        nQuestSort = 2;
                        goto LABEL_78;
                    }
                    if ( tQuestState == 3 )
                    {
                        nQuestSort = 3;
                        if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                        {
                            if ( tItemReward > 0 )
                            {
                                mINVENUI->PutInventory2(tItemReward, &nQuestInvPage, &nQuestInvIndex, &nQuestInvX, &nQuestInvY);
                                if ( nQuestInvPage == -1 )
                                    goto LABEL_75;
                            }
                            goto LABEL_78;
                        }
                    }
                }
                break;
            case 3:
                nQUEST = mQUEST->Search(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aQuestInfo[0]);
                if ( nQUEST )
                {
                    if ( tQuestState == 2 )
                    {
                        nQuestSort = 2;
                        if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                        {
                            mINVENUI->PutInventory2(nQUEST->qSolution[0], &nQuestInvPage, &nQuestInvIndex, &nQuestInvX, &nQuestInvY);
                            if ( nQuestInvPage == -1 )
                                goto LABEL_75;
                            goto LABEL_78;
                        }
                    }
                    else if ( tQuestState == 3 )
                    {
                        nQuestSort = 3;
                        if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                        {
                            if ( tItemReward <= 0 )
                                goto LABEL_78;
                            mINVENUI->PutInventory2(tItemReward, &nQuestInvPage, &nQuestInvIndex, &nQuestInvX, &nQuestInvY);
                            if ( nQuestInvPage != -1 )
                                goto LABEL_78;
                            goto LABEL_75;
                        }
                    }
                }
                break;
            case 4:
                nQUEST = mQUEST->Search(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aQuestInfo[0]);
                if ( nQUEST )
                {
                    if ( tQuestState == 2 )
                    {
                        nQuestSort = 4;
                        if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                        {
                            mINVENUI->PutInventory2(nQUEST->qSolution[0], &nQuestInvPage, &nQuestInvIndex, &nQuestInvX, &nQuestInvY);
                            if ( nQuestInvPage == -1 )
                                goto LABEL_75;
                            goto LABEL_78;
                        }
                    }
                    else if ( tQuestState == 3 )
                    {
                        nQuestSort = 3;
                        if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                        {
                            if ( tItemReward <= 0 )
                                goto LABEL_78;
                            mINVENUI->PutInventory2(tItemReward, &nQuestInvPage, &nQuestInvIndex, &nQuestInvX, &nQuestInvY);
                            if ( nQuestInvPage != -1 )
                                goto LABEL_78;
                            goto LABEL_75;
                        }
                    }
                }
                break;
            case 6:
                nQUEST = mQUEST->Search(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aQuestInfo[0]);
                if ( nQUEST )
                {
                    switch ( tQuestState )
                    {
                        case 2:
                            nQuestSort = 2;
                            if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                            {
                                mINVENUI->PutInventory2(nQUEST->qSolution[0], &nQuestInvPage, &nQuestInvIndex, &nQuestInvX, &nQuestInvY);
                                if ( nQuestInvPage == -1 )
                                    goto LABEL_75;
                                goto LABEL_78;
                            }
                            break;
                        case 3:
                            nQuestSort = 4;
                            if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                                goto LABEL_78;
                            break;
                        case 4:
                            nQuestSort = 2;
                            if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                            {
                                mINVENUI->PutInventory2(nQUEST->qSolution[0], &nQuestInvPage, &nQuestInvIndex, &nQuestInvX, &nQuestInvY);
                                if ( nQuestInvPage != -1 )
                                    goto LABEL_78;
                                goto LABEL_75;
                            }
                            break;
                        case 5:
                            nQuestSort = 3;
                            if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                            {
                                if ( tItemReward > 0 )
                                {
                                    mINVENUI->PutInventory2(tItemReward, &nQuestInvPage, &nQuestInvIndex, &nQuestInvX, &nQuestInvY);
                                    if ( nQuestInvPage == -1 )
                                        goto LABEL_75;
                                }
                                goto LABEL_78;
                            }
                            break;
                        default:
                            return;
                    }
                }
                break;
            case 7:
                nQUEST = mQUEST->Search(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aQuestInfo[0]);
                if ( nQUEST )
                {
                    if ( tQuestState == 2 )
                    {
                        nQuestSort = 3;
                        if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                        {
                            if ( tItemReward > 0 )
                            {
                                mINVENUI->PutInventory2(tItemReward, &nQuestInvPage, &nQuestInvIndex, &nQuestInvX, &nQuestInvY);
                                if( nQuestInvPage == -1 )
                                {
LABEL_75:
                                    mBASICUI->Insert1(58);
                                }
                            }
                            else
                            {
LABEL_78:
                                nWorkIdx = 2;
                                for ( i = 0; i < 100; ++i )
                                    bIsClick[i] = 0;
                            }
                        }
                    }
                }
                break;
            default:
                return;
        }
    }
    else
    {
        mBASICUI->Insert1(54);
    }
}

void NPCUI::LButtonDown_002( int mX, int mY )
{
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[904]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[904]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[909], uX + 344, uY + 416, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
    }
}

void NPCUI::LButtonUp_002( int mX, int mY )
{
    int tItemReward, tQuestState;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[904]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[904]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[909], uX + 344, uY + 416, mX, mY ) )
        {
            mNPCUI->OffForClickNPC();
            tItemReward = mMYINFO->ReturnItemNumberForQuestReward();
            tQuestState = mMYINFO->ReturnQuestPresentState();
            switch ( mMYINFO->mUseAvatar.aQuestInfo[2] )
            {
                case 0:
                    if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                    {
                        nQuestInvPage = -1;
                        if ( nQUEST->qSort == 3 || nQUEST->qSort == 6 )
                        {
                            mINVENUI->PutInventory2(nQUEST->qSolution[0], &nQuestInvPage, &nQuestInvIndex, &nQuestInvX, &nQuestInvY);
                            if ( nQuestInvPage == -1 )
                                goto LABEL_67;
                        }
                       mTRANSFER->T_PROCESS_QUEST_SEND(1, nQuestInvPage, nQuestInvIndex, nQuestInvX, nQuestInvY);
                        mMYINFO->mCheckSendItemPacket = 1;
                        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                    }
                    break;
                case 1:
                case 2:
                case 5:
                case 8:
                    if ( tQuestState == 3 && !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                    {
                        nQuestInvPage = -1;
                        if ( tItemReward > 0 )
                        {
                            mINVENUI->PutInventory2(tItemReward, &nQuestInvPage, &nQuestInvIndex, &nQuestInvX, &nQuestInvY);
                            if ( nQuestInvPage == -1 )
                                goto LABEL_67;
                        }
                        goto LABEL_68;
                    }
                    break;
                case 3:
                    if ( tQuestState == 2 )
                    {
                        if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                        {
                            mINVENUI->PutInventory2(nQUEST->qSolution[0], &nQuestInvPage, &nQuestInvIndex, &nQuestInvX, &nQuestInvY);
                            if ( nQuestInvPage == -1 )
                                goto LABEL_67;
                            goto LABEL_24;
                        }
                    }
                    else if ( tQuestState == 3 && !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                    {
                        nQuestInvPage = -1;
                        if ( tItemReward <= 0 )
                            goto LABEL_68;
                        mINVENUI->PutInventory2(tItemReward, &nQuestInvPage, &nQuestInvIndex, &nQuestInvX, &nQuestInvY);
                        if ( nQuestInvPage != -1 )
                            goto LABEL_68;
                        goto LABEL_67;
                    }
                    break;
                case 4:
                    if ( tQuestState == 2 )
                    {
                        if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                        {
                            mINVENUI->PutInventory2(nQUEST->qSolution[0], &nQuestInvPage, &nQuestInvIndex, &nQuestInvX, &nQuestInvY);
                            if ( nQuestInvPage == -1 )
                                goto LABEL_67;
LABEL_24:
                           mTRANSFER->T_PROCESS_QUEST_SEND(3, nQuestInvPage, nQuestInvIndex, nQuestInvX, nQuestInvY);
                            mMYINFO->mCheckSendItemPacket = 1;
                            mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                        }
                    }
                    else if ( tQuestState == 3 && !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                    {
                        nQuestInvPage = -1;
                        if ( tItemReward <= 0 )
                            goto LABEL_68;
                        mINVENUI->PutInventory2(tItemReward, &nQuestInvPage, &nQuestInvIndex, &nQuestInvX, &nQuestInvY);
                        if ( nQuestInvPage != -1 )
                            goto LABEL_68;
                        goto LABEL_67;
                    }
                    break;
                case 6:
                    switch ( tQuestState )
                    {
                        case 2:
                            if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                            {
                                mINVENUI->PutInventory2(nQUEST->qSolution[0], &nQuestInvPage, &nQuestInvIndex, &nQuestInvX, &nQuestInvY);
                                if ( nQuestInvPage == -1 )
                                    goto LABEL_67;
                                goto LABEL_24;
                            }
                            break;
                        case 3:
                            if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                            {
                               mTRANSFER->T_PROCESS_QUEST_SEND(4, nQuestInvPage, nQuestInvIndex, nQuestInvX, nQuestInvY);
                                mMYINFO->mCheckSendItemPacket = 1;
                                mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                            }
                            break;
                        case 4:
                            if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                            {
                                mINVENUI->PutInventory2(nQUEST->qSolution[0], &nQuestInvPage, &nQuestInvIndex, &nQuestInvX, &nQuestInvY);
                                if ( nQuestInvPage != -1 )
                                    goto LABEL_24;
                                goto LABEL_67;
                            }
                            break;
                        case 5:
                            if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                            {
                                nQuestInvPage = -1;
                                if ( tItemReward > 0 )
                                {
                                    mINVENUI->PutInventory2(tItemReward, &nQuestInvPage, &nQuestInvIndex, &nQuestInvX, &nQuestInvY);
                                    if ( nQuestInvPage == -1 )
                                        goto LABEL_67;
                                }
                                goto LABEL_68;
                            }
                            break;
                        default:
                            return;
                    }
                    break;
                case 7:
                    if ( mMYINFO->ReturnQuestPresentState() == 2 && !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                    {
                        nQuestInvPage = -1;
                        if ( tItemReward > 0  )
                        {
                            mINVENUI->PutInventory2( tItemReward, &nQuestInvPage, &nQuestInvIndex, &nQuestInvX, &nQuestInvY );
                            if( nQuestInvPage == -1 )
                            {
LABEL_67:
                                mBASICUI->Insert1(58);
                            }
                        }
                        else
                        {
LABEL_68:
                           mTRANSFER->T_PROCESS_QUEST_SEND(2, nQuestInvPage, nQuestInvIndex, nQuestInvX, nQuestInvY);
                            mMYINFO->mCheckSendItemPacket = 1;
                            mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                        }
                    }
                    break;
                default:
                    return;
            }
        }
    }
}

void NPCUI::Draw_002( int mX, int mY )
{
    char tString[1000];
    int i;

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[904]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[904]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[904], uX, uY);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[nInfo->nDataSortNumber2D - 1], uX + 31, uY + 27);
    strcpy(tString, nInfo->nName);
    mUTIL->DrawFont2D(tString, (uX + 192) - mUTIL->ReturnStringLength(tString) / 2, (uY + 54), mUTIL->ReturnNPCNameColor(nInfo->nIndex));
    switch ( nQuestSort )
    {
        case 1:
            for ( i = 0; i < 15; ++i )
                mUTIL->DrawFont2D(nQUEST->qStartSpeech[i], uX + 37, uY + 19 * i + 107, nQUEST->qStartSpeechColor[i]);
            break;
        case 2:
            for ( i = 0; i < 15; ++i )
                mUTIL->DrawFont2D(nQUEST->qHurrySpeech[i], uX + 37, uY + 19 * i + 107, nQUEST->qHurrySpeechColor[i]);
            break;
        case 3:
            for ( i = 0; i < 15; ++i )
                mUTIL->DrawFont2D(nQUEST->qSuccessSpeech[i], uX + 37, uY + 19 * i + 107, nQUEST->qSuccessSpeechColor[i]);
            break;
        case 4:
            for ( i = 0; i < 15; ++i )
                mUTIL->DrawFont2D(nQUEST->qProcessSpeech1[i], uX + 37, uY + 19 * i + 107, nQUEST->qProcessSpeech1Color[i]);
            break;
        default:
            break;
    }
    if ( bIsClick[0] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[910], uX + 344, uY + 416);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[909], uX + 344, uY + 416, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[909], uX + 344, uY + 416);
    }
}

void NPCUI::DrawForRollover_002( int mX, int mY )
{
}

#pragma endregion NPC002
