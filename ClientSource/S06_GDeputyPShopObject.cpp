#include "H01_Platform.h"

void DEPUTY_PSHOP_OBJECT::Init( void )
{
    mCheckValidState = FALSE;
}

void DEPUTY_PSHOP_OBJECT::Free( void )
{
    mCheckValidState = FALSE;
}

void DEPUTY_PSHOP_OBJECT::Draw( int tDrawSort, float dTime )
{
    int v5;
    int tFrmaeNum;
    float tAngle[3];

    if ( !mCheckValidState || tDrawSort < 1 || tDrawSort > 2 )
        return;
    
    v5 = -1;
    tAngle[0] = 0.0f;
    tAngle[1] = dstYAngle;
    tAngle[2] = 0.0f;
    //switch ( mMYINFO[0].mPresentZoneNumber )
    //{
    //    case 1:
    //        v5 = 0;
    //        break;
    //    case 6:
    //        v5 = 1;
    //        break;
    //    case 11:
    //        v5 = 2;
    //        break;
    //    case 140:
    //        v5 = 3;
    //        break;
    //}
    v5 = 0;
    if ( v5 != -1 )
    {
        v5 += 230;
        tFrmaeNum = GetTotalFrameNum5(v5, 0);
        if ( tFrmaeNum > 0 )
        {
            DisplayMObject5( v5, tDrawSort, my.GetNewFrame(tFrmaeNum), mInfo.pLocation, tAngle, 0);
        }
    }
}

void DEPUTY_PSHOP_OBJECT::DrawInfo( float dTime )
{
    char tString[1000];
    float tCoord[3];

    if ( !mCheckValidState )
        return;
    if ( mUTIL->ReturnLengthXYZ(mInfo.pLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 300.0f )
    {
        tCoord[0] = mInfo.pLocation[0];
        tCoord[1] = mInfo.pLocation[1] + 12.0f;
        tCoord[2] = mInfo.pLocation[2];
        sprintf(tString, "%s", mInfo.pPShopName);
        mUTIL->DrawFont3D(tString, tCoord, 7);
    }
}

void DEPUTY_PSHOP_OBJECT::Update( float dTime )
{
}

DEPUTY_PSHOP_OBJECT mShareProxyShop;
void CreateShareProxyShop(char* pPShopName, float pLocation[3], float angleY)
{
    mShareProxyShop.mCheckValidState = TRUE;
    mShareProxyShop.dstYAngle = angleY;
    CopyMemory( &mShareProxyShop.mInfo.pPShopName[0], pPShopName, MAX_PSHOP_NAME_LENGTH );
    CopyMemory( &mShareProxyShop.mInfo.pLocation[0], pLocation, 12 );
}

void DrawShareProxyShop(int tDrawSort, float dTime)
{
    mShareProxyShop.Draw(tDrawSort, dTime);
}

void DrawInfoShareProxyShop(float dTime)
{
    mShareProxyShop.DrawInfo(dTime);
}