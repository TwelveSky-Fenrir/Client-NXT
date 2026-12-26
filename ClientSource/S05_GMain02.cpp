#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H02_GNetwork.h"

#include "function.h"
#include "Protocol/LOGIN.h"

#ifdef LNW33
#include "webui/webui.h"
GIMAGE2D mainBG;
#endif

void DrawMainBG()
{
    float tScaleY = (float)mMYINFO->mScreenYSize / mMYINFO->mScreenYPosSize;
    float tScaleX = (float)mMYINFO->mScreenXSize / mMYINFO->mScreenXPosSize;
    //#ifndef LNW33
        GIMAGE2D::Display2(&mGDATA->mUI_MAIN[mMAIN->mGroupBG], 0, 0, tScaleX, tScaleY);
    //#else
    //    if (mainBG.mFileName[0] == '\0')
    //        sprintf(mainBG.mFileName, "G03_GDATA\\D01_GIMAGE2D\\010\\main-bg.png");
    //
    //    //if( mMYINFO->mScreenXSize <= 1024 || mMYINFO->mScreenYSize <= 768 )
    //    //    GIMAGE2D::DisplayPNG2(&mainBG, 0, 0, 1.0f, 1.0f);
    //    //else
    //        GIMAGE2D::DisplayPNG2(&mainBG, 0, 0, tScaleX, tScaleY);
    //#endif
}

//#define NO_CHANNEL

DWORD THREAD_FOR_GET_USER_NUM( LPVOID lpThreadParameter )
{
    GetIP( mMAIN->mWorldIP[0] );
    mMAIN->mWorldPort[0] = GetLoginPort();


    printf("THREAD_FOR_GET_USER_NUM()\n");
    printf("ip: %s:%d\n", mMAIN->mWorldIP[0], mMAIN->mWorldPort[0]);
#ifndef DEV_SERVER
#ifdef SEA_SERVER
    mNETWORK->SendApiLogin();
#endif // SEA_SERVER
#endif // !DEV_SERVER

    for ( int i = mMAIN->mWorldMin; i <= mMAIN->mWorldMax; i++ )
        mMAIN->mPresentPlayerNum[i] = mMAIN->GetWorldUser( mMAIN->mWorldIP[i], mMAIN->mWorldPort[i], &mMAIN->mMaxPlayerNum[i], &mMAIN->mGagePlayerNum[i] );
    //mMAIN->mPresentPlayerNum[40] = FACTOR::GetWorldUser(mMAIN->mWorldIP[40], mMAIN->mWorldPort[40], &mMAIN->mMaxPlayerNum[40], &mMAIN->mGagePlayerNum[40]);
    //mMAIN->mPresentPlayerNum[50] = FACTOR::GetWorldUser(mMAIN->mWorldIP[50], mMAIN->mWorldPort[50], &mMAIN->mMaxPlayerNum[50], &mMAIN->mGagePlayerNum[50]);
    //mMAIN->mPresentPlayerNum[60] = FACTOR::GetWorldUser(mMAIN->mWorldIP[60], mMAIN->mWorldPort[60], &mMAIN->mMaxPlayerNum[60], &mMAIN->mGagePlayerNum[60]);
    return 0;
}

void CreateChannelThread()
{
    DWORD ThreadId;
    CreateThread(0, 0, (LPTHREAD_START_ROUTINE)THREAD_FOR_GET_USER_NUM, 0, 0, &ThreadId);
}

void MAIN::Logic2( float dTime )
{
    int i;
    int v5;
    char tIP[16];

    #ifdef NO_CHANNEL
    mMainMode = 3;
    mSubMode = 0;
    mTicks = 0;
    if ( rand() % 2 )
        mGroupBG = 2381;
    else
        mGroupBG = 2380;

    GetIP(tIP);
    strcpy( mWorldIP[0], tIP );
    mWorldPort[0] = GetLoginPort();
    mWorldState[0] = 0;
    mMaxPlayerNum[0] = 0;
    mGagePlayerNum[0] = 0;
    mPresentPlayerNum[0] = -1;
    return;
    #endif


    if ( !mSubMode )// && ++mTicks >= 30 )
    {
        mUI->InitForEnterZone();
        mGDATA->mZONE.Free();
        mUTIL->AdjustViewEnvironment1();
        mPOINTER->Set(0);
        mEDITBOX->Set(0);
        for ( i = 0; i < 150; ++i )
            bIsClick[i] = 0;

        mSOUND.Free();
        mSOUND.LoadFromOGG( "G03_GDATA\\D10_WORLDBGM\\Z000.BGM", 3, 1, 1);
        if (mGAMEOPTION->mSoundOption[2] == 1)
            mSOUND.Play( 1, 100, 0);

        if ( rand() % 2 )
            mGroupBG = 2381;
        else
            mGroupBG = 2380;
        mGroupNum = 0;
        for ( i = 0; i < 200; ++i )
            mGroupIndex[i] = -1;
        mWorldNum = 0;
        for ( i = 0; i < 1000; ++i )
        {
            strcpy(mWorldIP[i], "0.0.0.0");
            mWorldPort[i] = 0;
            mPresentPlayerNum[i] = -1;
        }
        GetIP(tIP);
        if ( mMYINFO->mServerType )
        {
            mGroupNum = 1;
            mGroupIndex[0] = 0;
            mWorldNum = 61;
            //strcpy( mWorldIP[0], "113.196.245.176" );
            //mWorldPort[0] = 11091;
            strcpy( mWorldIP[0], tIP );
            mWorldPort[0] = GetLoginPort();
            mWorldPageInfo = 0;
            mWorldMin = 0;
            mWorldMax = 0;
        }
        else
        {
            mGroupNum = 1;
            for ( i = 0; i < mGroupNum; ++i )
            {
                do
                    v5 = rand() % mGroupNum;
                while ( mGroupIndex[v5] != -1 );
                mGroupIndex[v5] = i;
            }
            mWorldNum = 61;
            //strcpy( mWorldIP[0], "113.196.245.171" );
            //mWorldPort[0] = 11091;
            strcpy( mWorldIP[0], tIP );
            mWorldPort[0] = GetLoginPort();
            mWorldState[0] = 0;
            mMaxPlayerNum[0] = 0;
            mGagePlayerNum[0] = 0;
            mPresentPlayerNum[0] = -1;
            LoadSelectWorldPageInfo();
            if ( mWorldPageInfo == -1 || mWorldPageInfo > mGroupNum - 1 )
                mWorldPageInfo = rand() % mGroupNum;
            mWorldMin = 5 * mWorldPageInfo;
            if ( mWorldPageInfo )
            {
                if ( mWorldPageInfo == 1 )
                    mWorldMax = 5 * mWorldPageInfo + 4;
            }
            else
            {
                mWorldMax = 5 * mWorldPageInfo;
            }
        }
        mWorldIndex = -1;
        mSubMode = 1;
        mTicks = 0;
        CreateChannelThread();
        return;
    }
    int noPresent = 0;
    for (int i = mMAIN->mWorldMin; i <= mMAIN->mWorldMax; i++)
        if (mMAIN->mPresentPlayerNum[i] >= 0)
            noPresent++;

    if (noPresent == 0 && ++mTicks % (250 * mApp->hFrameStage) == 0)
        CreateChannelThread();
}

void MAIN::Draw2( float dTime )
{
    char tString[1000];
    POINT Point;
    int sX, sY;
    int mX, mY;
    int i;
    
    if( !ReadyForDrawing() )
        return;

    mGXD->BeginForDrawing(0);

    TW2AddIn::mGXD->mViewMatrix = mGXD->mViewMatrix;
    TW2AddIn::mGXD->mWorldMatrix = mGXD->mWorldMatrix;
    TW2AddIn::mGXD->mCameraForward = mGXD->mCameraForward;
    TW2AddIn::mGXD->SetDefaultTextureSamplerState();
    mGXD->mGraphicDevice->Clear( 0, 0, 7, 0, 1.0f, 0 );
    mGXD->mGraphicDevice->SetRenderState( D3DRS_ALPHAFUNC, D3DCMP_GREATER );
    mGXD->mGraphicDevice->SetRenderState( D3DRS_SRCBLEND, D3DBLEND_SRCALPHA );
    mGXD->mGraphicDevice->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA );
    if ( TW2AddIn::mGXD->mPresentShaderProgramNumber )
    {
        TW2AddIn::mGXD->mPresentShaderProgramNumber = 0;
        TW2AddIn::mGXD->mGraphicDevice->SetVertexShader( 0 );
        TW2AddIn::mGXD->mGraphicDevice->SetPixelShader( 0 );
    }
    mGXD->BeginFor2D();
    if ( mSubMode )
    {
        GetCursorPos(&Point);
        ScreenToClient(mApp->hMainWindow, &Point);
        mX = Point.x;
        mY = Point.y;

        DrawMainBG();

        sX = mMYINFO->mScreenXSize / 2;
        sX = sX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1785]) / 2;
        sY = mMYINFO->mScreenYSize / 2;
        sY = sY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[1785]) / 2;

        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1785], sX, sY);
        if ( mMYINFO->mServerType )
        {
            strcpy(tString, "[OUTER_TEST_WORLD1]");
            mUTIL->DrawFont2D(tString, ReturnXCoord(0), ReturnYCoord(0), 3);
            DisplayWorldUserNumber(0, mPresentPlayerNum[0]);
            strcpy(tString, "[OUTER_TEST_WORLD2]");
            mUTIL->DrawFont2D(tString, ReturnXCoord(1), ReturnYCoord(1), 3);
            DisplayWorldUserNumber(1, mPresentPlayerNum[1]);
        }
        else
        {
            for ( i = mWorldMin; i <= mWorldMax; ++i )
            {
                int tImg = ReturnWorldNameImage(i);
                int v9 = ReturnYCoord(i);
                int v4 = ReturnXCoord(i);
                if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[tImg], v4, v9, mX, mY) && mPresentPlayerNum[i] >= 0 && mPresentPlayerNum[i] < mMaxPlayerNum[i])
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImg + 1], v4, v9);
                }
                else
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImg], v4, v9);
                }
                DisplayWorldUserNumber(i, mPresentPlayerNum[i]);
            }
        }
        mMYINFO->AdjustScreenCoord(4, 891, 701, &sX, &sY);
        if (bIsClick[0])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[6], sX, sY);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4], sX, sY, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[5], sX, sY);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[4], sX, sY);
        }
        mUI->Draw();
    }
    mGXD->EndFor2D();
    mGXD->EndForDrawing();
}

void MAIN::LBUTTONDOWN2( int mX, int mY )
{
    int i;
    int tImg;
    int sX, sY;
    if ( mSubMode )
    {
        sX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[1785]);
        sY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[1785]);
        if ( !mMYINFO->mServerType )
        {
            for ( i = 0; i < mGroupNum; ++i )
            {
                tImg = ReturnWorldGroupImage(mGroupIndex[i], 1);
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[tImg], sX + 84 * i + 285, sY + 165, mX, mY) )
                {
                    if ( mWorldPageInfo != mGroupIndex[i] )
                    {
                        GSOUND::Play(mGDATA->mSOUND_05, 0, 100, 1);
                        mWorldPageInfo = mGroupIndex[i];
                        mWorldMin = 5 * mWorldPageInfo;
                        if ( mWorldPageInfo )
                        {
                            if ( mWorldPageInfo == 1 )
                                mWorldMax = 5 * mWorldPageInfo + 4;
                        }
                        else
                        {
                            mWorldMax = 5 * mWorldPageInfo + 4;
                        }
                        SaveSelectWorldPageInfo();
                        for ( i = mWorldMin; i <= mWorldMax; ++i )
                            mPresentPlayerNum[i] = -1;
                        CreateChannelThread();
                    }
                    return;
                }
            }
        }
        for ( i = mWorldMin; i <= mWorldMax; ++i )
        {
            if ( mPresentPlayerNum[i] >= 0 )
            {
                tImg = ReturnWorldNameImage(i);
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[tImg], ReturnXCoord(i), ReturnYCoord(i), mX, mY) )
                {
                    if ( mPresentPlayerNum[i] >= 0 && mPresentPlayerNum[i] < mMaxPlayerNum[i] )
                    {
                        GSOUND::Play(mGDATA->mSOUND_05, 0, 100, 0);
                        mWorldIndex = i;
                        mMainMode = 3;
                        mSubMode = 0;
                        mTicks = 0;
                    }
                    return;
                }
            }
        }
        mMYINFO->AdjustScreenCoord(4, 891, 701, &sX, &sY);
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4], sX, sY, mX, mY) )
        {
            GSOUND::Play(mGDATA->mSOUND_05, 0, 100, 1);
            bIsClick[0] = 1;
        }
    }
}

void MAIN::LBUTTONUP2( int mX, int mY )
{
    int sX, sY;
    if ( mSubMode )
    {
        mMYINFO->AdjustScreenCoord(4, 891, 701, &sX, &sY);
        if ( bIsClick[0] )
        {
            bIsClick[0] = 0;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[4], sX, sY, mX, mY) )
            {
                mCBOXUI->Set(1, 1, aEmptyChar);
            }
        }
    }
}

void MAIN::LoadSelectWorldPageInfo( void )
{
    DWORD nReadBytes;
    HANDLE hFile;

    hFile = CreateFileA( "G02_GINFO\\010.BIN", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );
    if ( hFile == INVALID_HANDLE_VALUE )
    {
        mWorldPageInfo = -1;
    }
    else if ( ReadFile( hFile, &mWorldPageInfo, 4u, &nReadBytes, 0) && nReadBytes == 4 )
    {
        if ( CloseHandle( hFile ) )
        {
            if ( mWorldPageInfo < 0 || mWorldPageInfo > mGroupNum - 1 )
                mWorldPageInfo = -1;
        }
        else
        {
            mWorldPageInfo = -1;
        }
    }
    else
    {
        CloseHandle( hFile );
        mWorldPageInfo = -1;
    }
}

void MAIN::SaveSelectWorldPageInfo( void )
{
    DWORD nWriteBytes;
    HANDLE hFile;

    hFile = CreateFileA( "G02_GINFO\\010.BIN", GENERIC_WRITE, FILE_SHARE_WRITE, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
    if ( hFile != INVALID_HANDLE_VALUE )
    {
        WriteFile (hFile, &mWorldPageInfo, 4u, &nWriteBytes, 0 );
        CloseHandle( hFile );
    }
}

int MAIN::GetWorldUser( char* tIP, int tPort, int* tMaxPlayerNum, int* tGagePlayerNum )
{
    SOCKET tSocket = {0};
    SOCKADDR_IN tAddress = {0};
    int tRecvValue01 = 0;
    int tErrorCode;
    int tPresentPlayerNum;
    int tRecvValue02;
    char tRecvBuffer[1000] = {0,};

    tSocket = socket(AF_INET, SOCK_STREAM, 0);
    if ( tSocket == -1 )
        return -1;

    tAddress.sin_family = 2;
    tAddress.sin_addr.S_un.S_addr = inet_addr(tIP);
    tAddress.sin_port = htons(tPort);
    if ( connect(tSocket, (LPSOCKADDR)&tAddress, sizeof(SOCKADDR_IN)) == SOCKET_ERROR )
    {
        tErrorCode = WSAGetLastError();
    }
    else
    {
        while ( 1 )
        {
            tRecvValue02 = recv(tSocket, &tRecvBuffer[tRecvValue01], 1000 - tRecvValue01, 0);
            if ( tRecvValue02 <= 0 )
                break;
            tRecvValue01 += tRecvValue02;
            
            int clogin_ok = sizeof(LC_LOGIN_CONNECT_OK_RECV);

            if ( tRecvValue01 == clogin_ok )
            {
                XOR_PACKET(tRecvBuffer, clogin_ok );

                closesocket(tSocket);

                LC_LOGIN_CONNECT_OK_RECV* r = (LC_LOGIN_CONNECT_OK_RECV*)tRecvBuffer;
                *tMaxPlayerNum = r->tMaxPlayerNum;
                *tGagePlayerNum = r->tGagePlayerNum;
                tPresentPlayerNum = r->tPresentPlayerNum;
                return tPresentPlayerNum;
            }
        }
    }
    closesocket(tSocket);
    return -1;
}

int MAIN::ReturnWorldGroupImage(int a1, int a2)
{
    if ( a2 == 1 )
    {
        if ( !a1 )
            return 2586;
        if ( a1 == 1 )
            return 2612;
    }
    else if ( a2 == 2 )
    {
        if ( !a1 )
            return 2587;
        if ( a1 == 1 )
            return 2613;
    }
    return 0;
}

int MAIN::ReturnXCoord(int tSort)
{
    int result;
    int v3;

    v3 = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[1785]);
    GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[1785]);
    switch ( tSort )
    {
        case 0:
            result = v3 + 291;
            break;
        case 1:
            result = v3 + 291;
            break;
        case 2:
            result = v3 + 291;
            break;
        case 3:
            result = v3 + 291;
            break;
        case 4:
            result = v3 + 291;
            break;
        case 5:
            result = v3 + 291;
            break;
        case 6:
            result = v3 + 291;
            break;
        case 7:
            result = v3 + 291;
            break;
        case 8:
            result = v3 + 291;
            break;
        case 9:
            result = v3 + 291;
            break;
        case 60:
            result = v3 + 539;
            break;
        default:
            result = 0;
            break;
    }
    return result;
}

int MAIN::ReturnYCoord(int tSort)
{
    int result;
    int v3;

    GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1785]);
    v3 = mMYINFO->mScreenYSize / 2;
    v3 = v3 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[1785]) / 2;
    switch ( tSort )
    {
        case 0:
            result = v3 + 196;
            break;
        case 1:
            result = v3 + 287;
            break;
        case 2:
            result = v3 + 378;
            break;
        case 3:
            result = v3 + 469;
            break;
        case 4:
            result = v3 + 560;
            break;
        case 5:
            result = v3 + 651;
            break;
        case 6:
            result = v3 + 196;
            break;
        case 7:
            result = v3 + 278;
            break;
        case 8:
            result = v3 + 378;
            break;
        case 9:
            result = v3 + 469;
            break;
        case 40:
            result = v3 + 196;
            break;
        case 50:
            result = v3 + 196;
            break;
        case 60:
            result = v3 + 469;
            break;
        default:
            result = 0;
            break;
    }
    return result;
}

int MAIN::ReturnWorldNameImage(int tSort)
{
    int result;

    switch ( tSort )
    {
        case 0:
            result = 1786;
            break;
        case 1:
            result = 1788;
            break;
        case 2:
            result = 1790;
            break;
        case 3:
            result = 1792;
            break;
        case 4:
            result = 1794;
            break;
        case 5:
            result = 1810;
            break;
        case 6:
            result = 1798;
            break;
        case 7:
            result = 1800;
            break;
        case 8:
            result = 1802;
            break;
        case 9:
            result = 1808;
            break;
        case 40:
            result = 3452;
            break;
        case 50:
            result = 3099;
            break;
        case 60:
            result = 2630;
            break;
        default:
            result = 0;
            break;
    }
    return result;
}

int MAIN::ReturnWorldNameImageForConnect(int a1)
{
    int result;

    switch (a1)
    {
    case 0:
        result = 2656;
        break;
    case 1:
        result = 2657;
        break;
    case 2:
        result = 2658;
        break;
    case 3:
        result = 2659;
        break;
    case 4:
        result = 2660;
        break;
    case 5:
        result = 2661;
        break;
    case 6:
        result = 2662;
        break;
    case 7:
        result = 2663;
        break;
    case 8:
        result = 2664;
        break;
    case 9:
        result = 2666;
        break;
    case 40:
        result = 3454;
        break;
    case 50:
        result = 3101;
        break;
    case 60:
        result = 2679;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

void MAIN::DisplayWorldUserNumber(int a2, int a3)
{
    int v7;
    int v8;
    int v9;
    int sX, sY;
    int v11;

    v11 = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[1785]);
    v8 = mMYINFO->mScreenYSize / 2;
    v8 = v8 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[1785]) / 2;
    switch ( a2 )
    {
        case 0:
            sX = v11 + 291;
            sY = v8 + 237;
            v9 = v11 + 443;
            v7 = v8 + 234;
            break;
        case 1:
            sX = v11 + 291;
            sY = v8 + 328;
            v9 = v11 + 443;
            v7 = v8 + 325;
            break;
        case 2:
            sX = v11 + 291;
            sY = v8 + 419;
            v9 = v11 + 443;
            v7 = v8 + 416;
            break;
        case 3:
            sX = v11 + 291;
            sY = v8 + 510;
            v9 = v11 + 443;
            v7 = v8 + 507;
            break;
        case 4:
            sX = v11 + 291;
            sY = v8 + 601;
            v9 = v11 + 443;
            v7 = v8 + 598;
            break;
        case 5:
            sX = v11 + 291;
            sY = v8 + 692;
            v9 = v11 + 443;
            v7 = v8 + 689;
            break;
        case 6:
            sX = v11 + 291;
            sY = v8 + 237;
            v9 = v11 + 443;
            v7 = v8 + 234;
            break;
        case 7:
            sX = v11 + 291;
            sY = v8 + 328;
            v9 = v11 + 443;
            v7 = v8 + 325;
            break;
        case 8:
            sX = v11 + 291;
            sY = v8 + 419;
            v9 = v11 + 443;
            v7 = v8 + 416;
            break;
        case 9:
            sX = v11 + 291;
            sY = v8 + 510;
            v9 = v11 + 443;
            v7 = v8 + 507;
            break;
        case 60:
            sX = v11 + 542;
            sY = v8 + 510;
            v9 = v11 + 694;
            v7 = v8 + 507;
            break;
        default:
            break;
    }
    if ( a3 >= 0 )
    {
        if ( a3 >= mGagePlayerNum[a2] )
        {
            if ( a3 >= 2 * mGagePlayerNum[a2] )
            {
                if ( a3 >= 3 * mGagePlayerNum[a2] )
                {
                    if ( a3 >= 4 * mGagePlayerNum[a2] )
                    {
                        if ( a3 >= 5 * mGagePlayerNum[a2] )
                        {
                            if ( a3 >= 6 * mGagePlayerNum[a2] )
                            {
                                if ( a3 >= 7 * mGagePlayerNum[a2] )
                                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[1906], sX, sY);
                                else
                                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[1905], sX, sY);
                            }
                            else
                            {
                                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1904], sX, sY);
                            }
                        }
                        else
                        {
                            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1903], sX, sY);
                        }
                    }
                    else
                    {
                        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1902], sX, sY);
                    }
                }
                else
                {
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[1901], sX, sY);
                }
            }
            else
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[1900], sX, sY);
            }
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1899], sX, sY);
        }
    }
    else
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1907], sX, sY);
    }
    if ( a3 >= mMaxPlayerNum[a2] )
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2599], v9, v7);
}
