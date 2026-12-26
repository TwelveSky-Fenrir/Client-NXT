#pragma once

extern BYTE* CharToByte( const char* str, int* s );
extern void Patchs( int addr, BYTE* value, SIZE_T size );
extern void Patchs( int addr, const char* value );
extern void Patchs( int addr, BYTE value );
extern void Jump(int addr, LPVOID func_addr);



#define XING_INIT_ADDR	0x461DA0
#define XING_ARGA_ADDR	0x461C70

#define LOGIN_PK_ADDR	0x517868
#define LOGIN_IP_ADDR	0x76835C
#define LOGIN_PT_ADDR	0x514207
#define WORLD_IP_ADDR	0x768590



#define VOTE_RQ1_ADDR	0x658C17
#define VOTE_RQ2_ADDR	0x658EB7