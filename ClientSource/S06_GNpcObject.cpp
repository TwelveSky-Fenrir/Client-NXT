#include "H01_Platform.h"

void NPC_OBJECT::Init( void )
{
    mCheckValidState = FALSE;
}

void NPC_OBJECT::Free( void )
{
    mCheckValidState = FALSE;
}

void NPC_OBJECT::PlayActionSound( void )
{
    GSOUND *v1;

    if ( mCheckValidState )
    {
        if ( mUTIL->ReturnLengthXYZ(nAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 1000.0f )
        {
            v1 = mGDATA->ReturnNPCSound(nInfo->nDataSortNumber3D - 1, nAction.aSort);
            GSOUND::Play3(v1, nAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
        }
    }
}

void NPC_OBJECT::Draw( int tDrawSort, int tObjIndex, float dTime )
{
    float tLength;
    float tFrame;
    float tL[3];
    int tFrameNum;
    float tA[3];
    int v12;
    GMOTION* tMOTION;

    if ( mCheckValidState )
    {
        if ( tDrawSort >= 1 && tDrawSort <= 2 && mUTIL->ReturnLengthXYZ(nAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 1000.0f )
        {
            tLength = (float)nInfo->nSize[1];
            if ( mUTIL->CheckPossibleDrawMeWithCamera( nAction.aLocation, tLength) )
            {
                tMOTION = mGDATA->ReturnNPCMotion(nInfo->nDataSortNumber3D - 1, nAction.aSort);

                extern void DrawNPC(NPC_OBJECT * This, int tDrawSort, float tLength, GMOTION * tMOTION);
                DrawNPC(this, tDrawSort, tLength, tMOTION);

                if ( nInfo->nIndex == mMYINFO->ReturnQuestNextNPCNumber() )
                {
                    if ( mMYINFO->ReturnQuestPresentState() == 1 )
                        v12 = 153;
                    else
                        v12 = 152;
                    tFrameNum = GetTotalFrameNum5(v12,0);
                    if ( tFrameNum > 0 )
                    {
                        tFrame = my.GetNewFrame(tFrameNum);
                        tL[0] = nAction.aLocation[0];
                        tL[1] = float(nInfo->nSize[1] + nAction.aLocation[1]);
                        tL[2] = nAction.aLocation[2];
                        tA[0] = 0.0f;
                        tA[1] = nAction.aFront;
                        tA[2] = 0.0f;
                        DisplayMObject5( v12, tDrawSort, tFrame, tL, tA, 0 );
                    }
                }
            }
        }
    }
}


//not in use
void NPC_OBJECT::DrawShadow( int tObjIndex, float dTime )
{
    #ifdef USE_SHADOW
    GMOTION * tMOTION;
    float tLength;

    if ( mCheckValidState && mUTIL->ReturnLengthXYZ(nAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 300.0f )
    {
        tLength = (float)nInfo->nSize[1];
        if ( mUTIL->CheckPossibleDrawMeWithCamera(nAction.aLocation, tLength) )
        {
            tMOTION = mGDATA->ReturnNPCMotion(nInfo->nDataSortNumber3D - 1, nAction.aSort);
            GSOBJECT::DisplaySObjectShadow( mGDATA->mNPC[nInfo->nDataSortNumber3D - 1], nAction.aFrame, nAction.aLocation, nAction.aFront, tLength, &mGDATA->mZONE, tMOTION, 0 );
        }
    }
    #endif
}

void NPC_OBJECT::DrawLowShadow( int tObjIndex, float dTime )
{
    #ifdef USE_SHADOW
    GMOTION *tMOTION;
    float tLength;

    if ( mCheckValidState && mUTIL->ReturnLengthXYZ(nAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 300.0f )
    {
        tLength = (float)nInfo->nSize[1];
        if ( mUTIL->CheckPossibleDrawMeWithCamera(nAction.aLocation, tLength) )
        {
            tMOTION = mGDATA->ReturnNPCMotion(nInfo->nDataSortNumber3D - 1, nAction.aSort);
            tHeightForCulling = nInfo->nSize[1];
            GSOBJECT::DisplaySObjectLowShadow( mGDATA->mNPC[nInfo->nDataSortNumber3D - 1], nAction.aFrame, nAction.aLocation, nAction.aFront, tLength, &mGDATA->mZONE, tMOTION, 0 );
        }
    }
    #endif
}

void NPC_OBJECT::DrawInfo( int tDrawSort, int tObjIndex, float dTime )
{
    float tCoord[3];

    if ( !mCheckValidState )
        return;

    if ( mUTIL->CheckPossibleDrawMeWithCamera( nAction.aLocation, (float)nInfo->nSize[1] ) )
    {
        if ( tDrawSort != 1 || mGAMEOPTION->mDisplayName && mUTIL->ReturnLengthXYZ(nAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 300.0f )
        {
            tCoord[0] = nAction.aLocation[0];
            tCoord[1] = float(nInfo->nSize[1] + 1) + nAction.aLocation[1];
            tCoord[2] = nAction.aLocation[2];
            mUTIL->DrawFont3D( nInfo->nName, tCoord, mUTIL->ReturnNPCNameColor(nInfo->nIndex) );

            extern int mNPC_nHeadImg[500][6];
            extern void DrawNpcHead(int nIndex, float tCoord[3]);
            if (mNPC_nHeadImg[nInfo->nIndex-1][0])
            {
                DrawNpcHead(nInfo->nIndex-1, tCoord);
            }
        }
    }
}

void NPC_OBJECT::Update( int tObjIndex, float dTime )
{
    if ( !mCheckValidState )
        return;

    switch ( nAction.aSort )
    {
    case 0: A001(tObjIndex, dTime); break;
    case 1: A002(tObjIndex, dTime); break;
    }
}

void NPC_OBJECT::A001( int tObjIndex, float dTime )
{
    int v4;

    v4 = mGDATA->ReturnNPCMotionFrameNum(nInfo->nDataSortNumber3D - 1, nAction.aSort);
    nAction.aFrame = dTime * 30.0f + nAction.aFrame;
    if ( nAction.aFrame >= v4 )
        nAction.aFrame = nAction.aFrame - v4;
    if ( mUTIL->ReturnLengthXYZ(nAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) > 400.0f )
        nAction.aFront = nFront;
}

void NPC_OBJECT::A002( int tObjIndex, float dTime )
{
    int v4;

    v4 = mGDATA->ReturnNPCMotionFrameNum(nInfo->nDataSortNumber3D - 1, nAction.aSort);
    nAction.aFrame = dTime * 30.0f + nAction.aFrame;
    if ( nAction.aFrame >= v4 )
    {
        nAction.aSort = 0;
        nAction.aFrame = 0.0f;
    }
}
