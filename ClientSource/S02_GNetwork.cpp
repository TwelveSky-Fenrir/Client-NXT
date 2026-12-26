#include "H01_Platform.h"
#include "H02_GNetwork.h"

#include "Protocol/CLIENT.h"
#include "Protocol/LOGIN.h"
#include "Protocol/ZONE.h"
#include "function.h"

//#define USE_MY_DUMP
//#ifdef USE_MY_DUMP
//#include "../Header/MyDump.cpp"
//#endif

#include "zlibpacket.h"
#ifdef USE_ZPACKET
BYTE tmpZCompress[20000];
BYTE tmpZUnCompress[20000];
#endif

BOOL NETWORK::Init( void )
{
    struct WSAData WSAData;

    mCheckInitForNetwork = FALSE;
    mCheckConnectState = FALSE;
    mSocket = SOCKET_ERROR;
    memset( &WSAData, 0, sizeof(WSAData) );
    if ( WSAStartup( MAKEWORD(2, 2), &WSAData ) != 0 )
        return FALSE;
    mCheckInitForNetwork = TRUE;
    mCheckConnectState = FALSE;
    mSocket = SOCKET_ERROR;
    return TRUE;
}

void NETWORK::Free( void )
{
    if ( mCheckConnectState )
    {
        mCheckConnectState = FALSE;
        closesocket( mSocket );
        mSocket = SOCKET_ERROR;
    }
    if ( mCheckInitForNetwork )
        WSACleanup();
}

void NETWORK::CONNECT_1( char* tIP, int tPort, int* tResult )
{
    char tPacketEncryptionValue[4] = {0};
    int tWSALastError = 0;
    int tRecvValue01 = 0;
    int tRecvValue02 = 0;
    SOCKADDR_IN tAddress = { 0 };

    if ( mCheckConnectState )
    {
        *tResult = 1;
        return;
    }
    mSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_IP );
    if ( mSocket == SOCKET_ERROR )
    {
        *tResult = 2;
        return;
    }
    while ( TRUE )
    {
        mAddress.sin_family = AF_INET;
        mAddress.sin_addr.S_un.S_addr = inet_addr(tIP);
        mAddress.sin_port = htons(tPort);

        if ( connect( mSocket, (LPSOCKADDR)&mAddress, sizeof(SOCKADDR_IN) ) != SOCKET_ERROR )
            break;
        tWSALastError = WSAGetLastError();
        if ( tWSALastError != WSAECONNREFUSED && tWSALastError != WSAENETUNREACH && tWSALastError != WSAETIMEDOUT )
        {
            closesocket( mSocket );
            *tResult = 3;
            return;
        }
        closesocket( mSocket );
    }
    int clogin_ok = sizeof(LC_LOGIN_CONNECT_OK_RECV);
    
    while ( TRUE )
    {
        tRecvValue01 = recv( mSocket, (char*)&mBuffer[tRecvValue02], MAX_NETWORK_BUFFER_SIZE - tRecvValue02, 0 );
        if ( tRecvValue01 <= 0 )
        {
            closesocket( mSocket );
            *tResult = 4;
            return;
        }
        tRecvValue02 += tRecvValue01;
        if( tRecvValue02 >= clogin_ok )
            break;
    }
    #ifdef USE_XOR_PACKET
    XOR_PACKET(mBuffer, clogin_ok);
    #endif

    LC_LOGIN_CONNECT_OK_RECV* r = (LC_LOGIN_CONNECT_OK_RECV*)mBuffer;
    CopyMemory( tPacketEncryptionValue, &r->tRandomNumber, 4 );
    CopyMemory( &mPacketEncryptionValue[0], tPacketEncryptionValue, 1 );
    CopyMemory( &mPacketEncryptionValue[1], tPacketEncryptionValue, 1 );
    mPacketEncryptionValue[1] += 127;
    mCheckConnectState = 1;
    mBufferSize = 0;
    *tResult = 0;
}

void NETWORK::CONNECT_2( char* tIP, int tPort, int* tResult )
{
    int index01;
    SOCKET tSocket;
    SOCKADDR_IN tAddress = {0};
    int tRecvValue01, tRecvValue02;
    int tSendValue01, tSendValue02;
    int tBufferSize;
    int tWSALastError;
    BYTE tPacketEncryptionValue01;
    BYTE tPacketEncryptionValue02;
    char tSendBuffer[1000] = {0};
    int tRecvResult;

    mMYINFO->mWarningDisplayState = 0;
    if ( !mCheckConnectState )
    {
        *tResult = 1;
        return;
    }
    while ( TRUE )
    {
        tSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_IP );
        if ( tSocket == SOCKET_ERROR )
        {
            *tResult = 2;
            return;
        }
        tAddress.sin_family = AF_INET;
        tAddress.sin_addr.S_un.S_addr = inet_addr( tIP );
        tAddress.sin_port = htons(tPort);
        if ( connect( tSocket, (LPSOCKADDR)&tAddress, sizeof(SOCKADDR_IN) ) != SOCKET_ERROR )
            break;
        tWSALastError = WSAGetLastError();
        if ( tWSALastError != WSAECONNREFUSED && tWSALastError != WSAENETUNREACH && tWSALastError != WSAETIMEDOUT )
        {
            closesocket( tSocket );
            *tResult = 3;
            return;
        }
        closesocket( tSocket );
    }
    int optval = 1;
    if (setsockopt(tSocket, IPPROTO_TCP, TCP_NODELAY, (const char*)&optval, sizeof(optval)) == SOCKET_ERROR)
    {
        closesocket(tSocket);
        *tResult = 3;
        return;
    }


    tRecvValue01 = 0;
    int total_size = sizeof(ZC_CONNECT_OK_RECV);
    while ( TRUE )
    {
        tRecvValue02 = recv( tSocket, (char*)&mBuffer[tRecvValue01], ( MAX_NETWORK_BUFFER_SIZE - tRecvValue01 ), 0 );
        if ( tRecvValue02 <= 0 )
        {
            closesocket( tSocket );
            *tResult = 4;
            return;
        }
        tRecvValue01 += tRecvValue02;
		if( tRecvValue01 == total_size )
			break;
    }

    ZC_CONNECT_OK_RECV* r = (ZC_CONNECT_OK_RECV*)&mBuffer[0];
    CopyMemory( &tPacketEncryptionValue01, &r->tRandomNumber, 1 );
    CopyMemory( &tPacketEncryptionValue02, &r->tRandomNumber, 1 );
    tPacketEncryptionValue02 += 127;

    CZ_TEMP_REGISTER_SEND* s = (CZ_TEMP_REGISTER_SEND*)&tSendBuffer[0];
    s->tPacket1 = ( rand() % 10000 ) * ( rand() % 10000 );
    s->tPacket2 = ( rand() % 10000 ) * ( rand() % 10000 );
    CopyMemory( &tSendBuffer[7], &tPacketEncryptionValue02, 1 );
    s->tProtocol = P_TEMP_REGISTER_SEND;
    CopyMemory( s->tID, mMYINFO->uID, MAX_USER_ID_LENGTH );
    s->tTribe = mMYINFO->mUseAvatar.aTribe;
    s->tUserSort = mMYINFO->mUserSort;
    tBufferSize = sizeof( CZ_TEMP_REGISTER_SEND );
    for ( index01 = 0; index01 < tBufferSize; index01++ )
        tSendBuffer[index01] ^= tPacketEncryptionValue01;
    tSendValue02 = 0;
    while ( tBufferSize > 0 )
    {
        tSendValue01 = send( tSocket, &tSendBuffer[tSendValue02], tBufferSize, 0 );
        if ( tSendValue01 == -1 )
        {
            closesocket( tSocket );
            *tResult = 2;
            return;
        }
        tBufferSize -= tSendValue01;
        tSendValue02 += tSendValue01;
    }
    ++tPacketEncryptionValue02;

    tRecvValue01 = 0;
    total_size = sizeof(ZC_TEMP_REGISTER_RECV);
    while ( TRUE )
    {
        tRecvValue02 = recv( tSocket, (char*)&mBuffer[tRecvValue01], MAX_NETWORK_BUFFER_SIZE - tRecvValue01, 0 );
        if ( tRecvValue02 <= 0 )
            break;
        tRecvValue01 += tRecvValue02;
        if ( tRecvValue01 == total_size )
        {
            tRecvResult = ((ZC_TEMP_REGISTER_RECV*)&mBuffer[0])->tResult;
            if ( tRecvResult != 0 )
            {
                closesocket( tSocket );
                if ( tRecvResult == 1 )
                    *tResult = 5;
                else
                    *tResult = 7;
            }
            else if ( WSAAsyncSelect( tSocket, mApp->hMainWindow, WM_NETWORK_MESSAGE_1, FD_READ | FD_CLOSE ) == SOCKET_ERROR )
            {
                closesocket( tSocket );
                *tResult = 6;
            }
            else
            {
                mPacketEncryptionValue[0] = tPacketEncryptionValue01;
                mPacketEncryptionValue[1] = tPacketEncryptionValue02;
                closesocket( mSocket );
                mSocket = tSocket;
                CopyMemory( &mAddress, &tAddress, sizeof(tAddress) );
                mBufferSize = 0;
                *tResult = 0;
            }
            return;
        }
    }
    closesocket( tSocket );
    *tResult = 2;
}

void NETWORK::CLOSE()
{
    if ( mCheckConnectState )
    {
        mCheckConnectState = FALSE;
        closesocket( mSocket );
        mSocket = SOCKET_ERROR;
        mMYINFO->mWarningDisplayState = FALSE;
    }
}

#ifndef USE_ZPACKET
void NETWORK::PROCESS_FOR_NETWORK( WPARAM wPrm, LPARAM lPrm )
{
    BYTE tProtocol;
    int tProtocolSize;
    int tRecvSize;

    if ( lPrm != FD_READ )
    {
        if ( lPrm != FD_CLOSE )
            return;
        CLOSE();
        return;
    }

    tRecvSize = recv( mSocket, (char*)&mBuffer[ mBufferSize ], MAX_NETWORK_BUFFER_SIZE - mBufferSize, 0 );
    if ( tRecvSize > 0 )
    {
        mBufferSize += tRecvSize;
        while ( mBufferSize >= 1 )
        {
            tProtocol = mBuffer[0];

            if ( !W_FUNCTION[tProtocol].PROC )
                break;

            tProtocolSize = mWORKER->mPacketSize[tProtocol];

            if ( mBufferSize < tProtocolSize )
                break;
            
            W_FUNCTION[tProtocol].PROC();
            if ( mBufferSize >= tProtocolSize )
            {
                CopyMemory( mBuffer, &mBuffer[ tProtocolSize ], mBufferSize - tProtocolSize );
                mBufferSize -= tProtocolSize;
            }
        }
    }
    else if ( tRecvSize != SOCKET_ERROR || WSAGetLastError() != WSAEWOULDBLOCK )
    {
        CLOSE();
        return;
    }
}
#else
void NETWORK::PROCESS_FOR_NETWORK( WPARAM wPrm, LPARAM lPrm )
{
    if ( lPrm != FD_READ )
    {
        if ( lPrm != FD_CLOSE )
            return;
        CLOSE();
        return;
    }


    int tRecvSize = recv( mSocket, (char*)&mBuffer[ mBufferSize ], MAX_NETWORK_BUFFER_SIZE - mBufferSize, 0 );
    if ( tRecvSize > 0 )
    {
        BYTE tProtocol;
        int tProtocolSize;
        mBufferSize += tRecvSize;
        while ( mBufferSize >= 1 )
        {
            tProtocol = mBuffer[0];

            //printf("P:%d\n", tProtocol);

            if ( !W_FUNCTION[tProtocol].PROC )
                break;
            
            #ifdef USE_MY_DUMP
            dump_file_txt(1, &mBuffer[0], mBufferSize, "zrecv_zone0.txt");
            #endif

            #ifdef USE_ZPACKET
            switch (tProtocol)
            {
            case ZCP_REGISTER_AVATAR_RECV:
            case ZCP_BROADCAST_WORLD_INFO:
            //case ZCP_AVATAR_ACTION_RECV:
            //case ZCP_AVATAR_EFFECT_VALUE_INFO:
            //case 18:
            //case 19:

                if ( mBufferSize < 13 )
                    return;
                tProtocolSize = 0;
                {
                    ZC_ZPACKET_OK_SEND* pOk = (ZC_ZPACKET_OK_SEND*)&mBuffer[0];

                    //printf("compress: %d", pOk->isCompress);
                    tmpZUnCompress[0] = tProtocol;
                    if (pOk->isCompress == 1)
                    {
                        CopyMemory( tmpZCompress, (BYTE*)&pOk->data, pOk->compressSize );
                        tProtocolSize = decompressZPacket( tmpZCompress, pOk->compressSize, pOk->originalSize );
                        if (tProtocolSize)
                            tProtocolSize = 13 + pOk->compressSize;
                    }
                    else
                    {
                        CopyMemory( &tmpZUnCompress[1], (BYTE*)&pOk->data, pOk->originalSize );
                        tProtocolSize = 13 + pOk->originalSize;
                    }

                    //printf("\tpacketSize: %d, oriSize: %d\n", tProtocolSize, pOk->originalSize);
                    if (!tProtocolSize)
                    {
                        //MessageBoxA(0, "Could not decompress data", "ERROR", MB_ICONERROR | MB_OK);
                        return;
                    }
                }
                break;
            default:
                tProtocolSize = mWORKER->mPacketSize[tProtocol];
                break;
            }
            #endif

            if ( mBufferSize < tProtocolSize )
                break;
            
            #ifdef USE_MY_DUMP
            dump_file_txt(1, &mBuffer[0], tProtocolSize, "zrecv_zone1.txt");
            #endif

            W_FUNCTION[tProtocol].PROC();
            if ( mBufferSize >= tProtocolSize )
            {
                CopyMemory( mBuffer, &mBuffer[ tProtocolSize ], mBufferSize - tProtocolSize );
                mBufferSize -= tProtocolSize;
            }
        }
    }
    else if ( tRecvSize != SOCKET_ERROR || WSAGetLastError() != WSAEWOULDBLOCK )
    {
        CLOSE();
        return;
    }
}

#endif


typedef struct : CLIENT_PACKET
{
} CL_DEFAULT_SEND_PACKET;

int NETWORK::SendToLoginServer( char* tBuffer, int tBufferSize )
{
    int index01;

    CL_DEFAULT_SEND_PACKET* s = (CL_DEFAULT_SEND_PACKET*)&tBuffer[0];

    s->tPacket1 = ( rand() % 10000 ) * ( rand() % 10000 );
    s->tPacket2 = ( rand() % 10000 ) * ( rand() % 10000 );
    CopyMemory( &tBuffer[7], &mPacketEncryptionValue[1], 1 );

    for ( index01 = 0; index01 < tBufferSize; index01++ )
        tBuffer[index01] ^= mPacketEncryptionValue[0];

    int tSendValue01 = 0, tSendValue02 = 0, tSendValue03 = tBufferSize;
    while ( tSendValue03 > 0 )
    {
        tSendValue01 = send( mSocket, &tBuffer[tSendValue02], tSendValue03, 0 );
        if ( tSendValue01 == SOCKET_ERROR )
        {
            CLOSE();
            return 101;
        }
        tSendValue03 -= tSendValue01;
        tSendValue02 += tSendValue01;
    }
    ++mPacketEncryptionValue[1];

    return 0;
}

int NETWORK::RecvFromLoginServer( int tRecvSize )
{
    int tRecvValue01, tRecvValue02 = 0;
    while ( TRUE )
    {
        tRecvValue01 = recv( mSocket, (char*)&mBuffer[tRecvValue02], MAX_NETWORK_BUFFER_SIZE - tRecvValue02, 0 );
        if ( tRecvValue01 <= 0 )
        {
            CLOSE();
            return 102;
        }
        tRecvValue02 += tRecvValue01;
        if( tRecvValue02 >= tRecvSize )
            break;
    }
    return 0;
}

#include <WinInet.h>
#pragma comment (lib, "wininet.lib")
void NETWORK::SendApiLogin()
{
    HINTERNET hInternet, hConnect;
    DWORD bytesRead;

    STR_ENCRYPT_START
    const char* userAgent = "NXTProjectAgents/1.0";
    STR_ENCRYPT_END

    hInternet = InternetOpen(userAgent, INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);
    if (!hInternet)
    {
        // Handle error
        return;
    }

    STR_ENCRYPT_START
    hConnect = InternetOpenUrl(hInternet, "http://15.235.214.193:55695/api/authx", NULL, 0, INTERNET_FLAG_RELOAD, 0);
    STR_ENCRYPT_END
    if (!hConnect)
    {
        // Handle error
        InternetCloseHandle(hInternet);
        return;
    }

    InternetCloseHandle(hConnect);
    InternetCloseHandle(hInternet);
}

int NETWORK::SendToZoneServer( char* tBuffer, int tBufferSize )
{
    return TRUE;
}
BOOL NETWORK::RecvFromZoneServer()
{
    return TRUE;
}
