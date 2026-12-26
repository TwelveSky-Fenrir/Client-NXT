#include "H01_Platform.h"

#define USE_PING
#ifdef USE_PING
//-------------------------------------------------------------------------------------------------
//CLASS_OF_PING
//-------------------------------------------------------------------------------------------------
//DEFINE
typedef struct icmp_hdr
{
    unsigned char icmp_type;
    unsigned char icmp_code;
    unsigned short icmp_checksum;
    unsigned short icmp_id;
    unsigned short icmp_sequence;
    DWORD icmp_timestamp;
} ICMP_HDR, * PICMP_HDR, FAR* LPICMP_HDR;

class CPing
{
private:
    u_short InChkSum(u_short* p, int n);
public:
    long long PingToHost(char* ip_addr, int TimeoutSec);
};
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
//CLASS_OF_CPING
//-------------------------------------------------------------------------------------------------
//INCHKSUM
u_short CPing::InChkSum(u_short* p, int n)
{
    u_short odd_byte = 0;
    register long sum = 0;
    register u_short answer;

    while (n > 1) {
        sum += *p++;
        n -= 2;
    }

    if (n == 1) {
        *(u_char*)(&odd_byte) = *(u_char*)p;
        sum += odd_byte;
    }

    sum = (sum >> 16) + (sum & 0xffff);
    sum += (sum >> 16);
    answer = (USHORT)~sum;

    return answer;
}
//PINGTOHOST
long long CPing::PingToHost(char* ip_addr, int TimeoutSec)
{
    fd_set rfds = {0};
    WSADATA wsaData;
    int ret_val = 0;
    char buffer[512];
    SOCKET icmp_socket = {0};
    SOCKADDR_STORAGE dest = {0};
    ICMP_HDR* icmp = NULL;
    struct timeval waitTime = {0};
    char buf[sizeof(ICMP_HDR) + 32] = {0};

    icmp = (ICMP_HDR*)buf;
    icmp->icmp_type = 8;
    icmp->icmp_code = 0;
    icmp->icmp_id = (unsigned short)GetCurrentProcessId();
    icmp->icmp_checksum = 0;
    icmp->icmp_sequence = 0;
    icmp->icmp_timestamp = GetTickCount();
    memset(&buf[sizeof(ICMP_HDR)], '@', 32);
    icmp->icmp_checksum = InChkSum((u_short*)buf, sizeof(ICMP_HDR) + 32);

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        return 999;
    }

    icmp_socket = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (icmp_socket == SOCKET_ERROR) {
        WSACleanup();
        return 9999;
    }

    ((SOCKADDR_IN*)&dest)->sin_family = AF_INET;
    ((SOCKADDR_IN*)&dest)->sin_port = htons(0);
    ((SOCKADDR_IN*)&dest)->sin_addr.S_un.S_addr = inet_addr(ip_addr);

    FD_ZERO(&rfds);
    FD_SET(icmp_socket, &rfds);
    waitTime.tv_sec = TimeoutSec;
    waitTime.tv_usec = 0;

    if (sendto(icmp_socket, buf, sizeof(ICMP_HDR) + 32, 0, (SOCKADDR*)&dest, sizeof(dest)) < 0) {
        closesocket(icmp_socket);
        WSACleanup();
        return 99999;
    }

    ret_val = select(icmp_socket + 1, &rfds, NULL, NULL, &waitTime);
    if (ret_val == 0) {
        closesocket(icmp_socket);
        WSACleanup();
        return 999999;
    }
    else if (ret_val < 0) {
        closesocket(icmp_socket);
        WSACleanup();
        return 9999999;
    }
    else {
        if (FD_ISSET(icmp_socket, &rfds)) {
            ret_val = sizeof(dest);
            if (recvfrom(icmp_socket, buffer, 512, 0, (SOCKADDR*)&dest, &ret_val) > 0) {
                closesocket(icmp_socket);
                WSACleanup();
                return long long(GetTickCount() - icmp->icmp_timestamp);
            }
            else {
                closesocket(icmp_socket);
                WSACleanup();
                return 99999999;
            }
        }
        else {
            closesocket(icmp_socket);
            WSACleanup();
            return 999999999;
        }
    }

    closesocket(icmp_socket);
    WSACleanup();

    return 9999999999;
}

#endif

long long pingMs = 0;
DWORD pingID = 0;
HANDLE pingHandle = 0;
CPing mPing;
DWORD StartPing(void*)
{
    #ifdef USE_PING
    char tip[16];
    GetIP(tip);
    while (!mApp->hAbortProgram)
    {
        pingMs = mPing.PingToHost( tip, 100 );
        Sleep( 5000 );
    }
    #endif
    return 0;
}

void Logic7( float dTime );
void Draw7( float dTime );

MAIN::MAIN( void )
{
}

BOOL MAIN::Init( void )
{
    mMainMode = 0;
    mSubMode = 0;
    mTicks = 0;
    for ( int i = 0; i < ARRAYSIZE(bIsClick); i++ )
        bIsClick[i] = 0;
    mMAIN_mLoginType = 1;
    mSOUND.Init();
    InitializeCriticalSection(&mResetCriticalSection);
    return 1;
}

void MAIN::Free( void )
{
    mSOUND.Free();

    if(pingHandle)
        CloseHandle(pingHandle);

    DeleteCriticalSection(&mResetCriticalSection);
}

void MAIN::Start( void )
{
    if(!IsLocalClient())
        pingHandle = CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)StartPing, NULL, CREATE_ALWAYS, &pingID);

    mUTIL->AdjustViewEnvironment1();

    #ifndef LNW33_
    mMainMode = 2;
    #else
    mMainMode = 7;
    #endif

    mSubMode = 0;
    mTicks = 0;
    for ( int i = 0; i < ARRAYSIZE(bIsClick); i++ )
        bIsClick[i] = 0;
    mSOUND.Free();
}

void MAIN::Logic( float dTime )
{
    switch ( mMainMode )
    {
    case 1:
        Logic1( dTime );
        break;
    case 2:
        if (mSubMode == 0 && ++mTicks < (25 * mApp->hFrameStage))
        {
            mTicks = (25 * mApp->hFrameStage);
        }
        Logic2( dTime );
        break;
    case 3:
        Logic3( dTime );
        break;
    case 4:
        Logic4( dTime );
        break;
    case 5:
        Logic5( dTime );
        break;
    case 6:
        Logic6( dTime );
        mCInnerAuto->Update();
        break;
    case 7:
        Logic7( dTime );
        break;
    }
}

void MAIN::Draw( float dTime )
{
    switch ( mMainMode )
    {
    case 1:
        Draw1( dTime );
        break;
    case 2:
        Draw2( dTime );
        break;
    case 3:
        Draw3( dTime );
        break;
    case 4:
        Draw4( dTime );
        break;
    case 5:
        Draw5( dTime );
        break;
    case 6:
        Draw6( dTime );
        break;
    case 7:
        Draw7( dTime );
        break;
    }
}

void MAIN::LBUTTONDOWN( int mX, int mY )
{
    switch ( mMainMode )
    {
    case 2:
        LBUTTONDOWN2( mX, mY );
        break;
    case 3:
        LBUTTONDOWN3( mX, mY );
        break;
    case 4:
        LBUTTONDOWN4( mX, mY );
        break;
    case 6:
        LBUTTONDOWN6( mX, mY );
        break;
    }
}

void MAIN::LBUTTONUP( int mX, int mY )
{
    switch ( mMainMode )
    {
    case 2:
        LBUTTONUP2( mX, mY );
        break;
    case 3:
        LBUTTONUP3( mX, mY );
        break;
    case 4:
        LBUTTONUP4( mX, mY );
        break;
    case 6:
        LBUTTONUP6( mX, mY );
        break;
    }
}

void MAIN::RBUTTONDOWN( int mX, int mY )
{
    switch ( mMainMode )
    {
    case 6:
        RBUTTONDOWN6( mX, mY );
        break;
    }
}

void MAIN::RBUTTONUP( int mX, int mY )
{
    switch ( mMainMode )
    {
    case 6:
        RBUTTONUP6( mX, mY );
        break;
    }
}

void MAIN::KEYBOARD( void )
{
    switch ( mMainMode )
    {
    case 6:
        KEYBOARD6();
        break;
    }
}

BOOL MAIN::ReadyForDrawing()
{
    int tResult;
    if ( !mGXD->ReadyForDrawing( &tResult ) )
    {    
        if ( tResult == 1 )
        {
            TW2AddIn::mGXD->OnLostDevice();
        }
        return FALSE;
    }

    TW2AddIn::mGXD->OnResetDevice();

    return TRUE;
}