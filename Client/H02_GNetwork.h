#pragma once

#define MAX_NETWORK_BUFFER_SIZE										200000
class NETWORK
{
public:
	BOOL mCheckInitForNetwork;
	char mPacketEncryptionValue[4];
	BOOL mCheckConnectState;
	SOCKET mSocket;
	SOCKADDR_IN mAddress;
	BYTE mBuffer[MAX_NETWORK_BUFFER_SIZE];
	int mBufferSize;
	int unk;

	BOOL Init( void );
	void Free( void );
	void CONNECT_1( char* tIP, int tPort, int* tResult );
	void CONNECT_2( char* tIP, int tPort, int* tResult );
	void CLOSE( void );
	void PROCESS_FOR_NETWORK( WPARAM wPrm, LPARAM lPrm );

	int SendToLoginServer( char* tBuffer, int tBufferSize );
	int RecvFromLoginServer( int tRecvSize );
	void SendApiLogin();
	
	int SendToZoneServer( char* tBuffer, int tBufferSize );
	BOOL RecvFromZoneServer();
};
extern NETWORK* mNETWORK;

typedef struct {
	void (*PROC)(void);
}CWFUNCTION;

class WORKER
{
public:
	int mPacketSize[MAX_WORKER_FUNCTION];

	BOOL Init();
	void Free();
};
extern CWFUNCTION* W_FUNCTION;
extern WORKER* mWORKER;
