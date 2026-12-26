#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC037
//titile upgrade
void NPCUI::Init_037( void )
{
    int i;

    int titleLv = mMYINFO->mUseAvatar.aTitle % 100;
    if ( titleLv >= 12 )
    {
        mBASICUI->Insert1(940);
        return;
    }

    if (nInfo->nTribe - 2 != mMYINFO->mUseAvatar.aTribe)
    {
        mBASICUI->Insert1(143);
        return;
    }
    
    if(mMYINFO->mUseAvatar.aTitle <= 100)
        mMYINFO->iTribeCallType = mMYINFO->mUseAvatar.aTitle > 0;
    else if (mMYINFO->mUseAvatar.aTitle <= 200)
        mMYINFO->iTribeCallType = 2;
    else if (mMYINFO->mUseAvatar.aTitle <= 300)
        mMYINFO->iTribeCallType = 3;
    else if (mMYINFO->mUseAvatar.aTitle <= 400)
        mMYINFO->iTribeCallType = 4;
    else if (mMYINFO->mUseAvatar.aTitle <= 500)
        mMYINFO->iTribeCallType = 5;

    int cpReq[12] = {
        800,
        1700,
        2500,
        3400,
        4200,
        5100,
        5900,
        6800,
        7600,
        8500,
        9300,
        10000
    };
    mReqCP = cpReq[titleLv];
    nWorkIdx = 37;
    for (i = 0; i < ARRAYSIZE(bIsClick); ++i)
        bIsClick[i] = 0;
}

void NPCUI::LButtonDown_037( int mX, int mY )
{
    if ( !mMYINFO->mUseAvatar.aTitle && !mMYINFO->iTribeCallType )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3227]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3227]);
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3229], uX + 37, uY + 94, mX, mY ) )
        {
            LABEL_4:
            GSOUND::PlayClick();
            bIsClick[0] = 1;
            return;
        }
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3232], uX + 120, uY + 94, mX, mY ) )
        {
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3235], uX + 203, uY + 94, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[2] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3238], uX + 286, uY + 94, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[3] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3241], uX + 369, uY + 94, mX, mY ) )
            {
                GSOUND::PlayClick();
                bIsClick[4] = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 441, uY + 7, mX, mY ) )
            {
                if ( !mMYINFO->mUseAvatar.aTitle )
                    mMYINFO->iTribeCallType = 0;
                OffForClickNPC();
            }
            return;
        }
        LABEL_19:
        GSOUND::PlayClick();
        bIsClick[1] = 1;
        return;
    }
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2816]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2816]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2817], uX + 89, uY + 208, mX, mY ) )
        goto LABEL_4;
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 252, uY + 24, mX, mY ) )
        goto LABEL_19;
}

void NPCUI::LButtonUp_037( int mX, int mY )
{
    int i;
    BYTE tData[MAX_TRIBE_WORK_SIZE] = {0,};

    if ( mMYINFO->mUseAvatar.aTitle || mMYINFO->iTribeCallType )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2816]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2816]);
        if ( bIsClick[0] )
        {
            bIsClick[0] = 0;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2817], uX + 89, uY + 208, mX, mY ) )
            {
                if ( mMYINFO->mUseAvatar.aKillOtherTribe >= mReqCP )
                {
                    if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                    {
                        CopyMemory(tData, &mMYINFO->iTribeCallType, 4);
                        mTRANSFER->T_TRIBE_WORK_SEND(6, tData);
                        OffForClickNPC();
                    }
                }
                else
                {
                    mBASICUI->Insert1(965);
                }
            }
        }
        else if ( bIsClick[1] )
        {
            bIsClick[1] = 0;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 252, uY + 24, mX, mY ) )
                OffForClickNPC();
        }
    }
    else
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3227]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3227]);
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3229], uX + 37, uY + 94, mX, mY ) )
            mMYINFO->iTribeCallType = 1;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3232], uX + 120, uY + 94, mX, mY ) )
            mMYINFO->iTribeCallType = 2;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3235], uX + 203, uY + 94, mX, mY ) )
            mMYINFO->iTribeCallType = 3;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3238], uX + 286, uY + 94, mX, mY ) )
            mMYINFO->iTribeCallType = 4;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3241], uX + 369, uY + 94, mX, mY ) )
            mMYINFO->iTribeCallType = 5;
        for ( i = 0; i < ARRAYSIZE(bIsClick); ++i )
            bIsClick[i] = 0;
    }
}

void NPCUI::Draw_037( int mX, int mY )
{
    char tString[1000];
    int tPosX, tPosY;

    if ( mMYINFO->mUseAvatar.aTitle || mMYINFO->iTribeCallType )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2816]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2816]);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2816], uX, uY);

        sprintf(tString, "%d", mReqCP);
        tPosY = uY + 58;
        tPosX = uX + 176;
        tPosX = tPosX - mUTIL->ReturnStringLength(tString) / 2;
        mUTIL->DrawFont2D(tString, tPosX, tPosY, 1);

        sprintf(tString, "%s", mUTIL->ReturnTribeCallName(mMYINFO->iTribeCallType, mMYINFO->mUseAvatar.aTitle + 1) );
        tPosY = uY + 82;
        tPosX = uX + 176;
        tPosX = tPosX - mUTIL->ReturnStringLength(tString) / 2;
        mUTIL->DrawFont2D(tString, tPosX, tPosY, 1);

        //sprintf(tString, "%d", mMYINFO->mUseAvatar.aKillOtherTribe);
        //tPosY = uY + 154;
        //tPosX = uX + 85;
        //tPosX = tPosX - mUTIL->ReturnStringLength(tString);

        mUTIL->DrawFont2D(tString, tPosX, tPosY, 3);
        if ( bIsClick[0] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2818], uX + 89, uY + 208);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2817], uX + 89, uY + 208, mX, mY ) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2817], uX + 89, uY + 208);
        }
        if ( bIsClick[1] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 252, uY + 24);
    }
    else
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3227]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3227]);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3227], uX, uY);
        if ( bIsClick[0] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3230], uX + 37, uY + 94);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3229], uX + 37, uY + 94, mX, mY ) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3229], uX + 37, uY + 94);
        }
        if ( bIsClick[1] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3233], uX + 120, uY + 94);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3232], uX + 120, uY + 94, mX, mY ) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3232], uX + 120, uY + 94);
        }
        if ( bIsClick[2] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3236], uX + 203, uY + 94);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3235], uX + 203, uY + 94, mX, mY ) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3235], uX + 203, uY + 94);
        }
        if ( bIsClick[3] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3239], uX + 286, uY + 94);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3238], uX + 286, uY + 94, mX, mY ) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3238], uX + 286, uY + 94);
        }
        if ( bIsClick[4] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3242], uX + 369, uY + 94);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3241], uX + 369, uY + 94, mX, mY ) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3241], uX + 369, uY + 94);
        }
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 202, uY + 90, mX, mY ) )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 202, uY + 90);
    }
}

void NPCUI::DrawForRollover_037( int mX, int mY )
{
}

#pragma endregion NPC037
