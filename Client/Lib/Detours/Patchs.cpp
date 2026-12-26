#include "H01_Platform.h"
#include "detours/Patchs.h"

#ifndef _USREXE
BYTE* CharToByte( const char* str, int* s )
{
	*s = strlen( str ) + 1;
	BYTE* b = new BYTE[*s];
	CopyMemory( b, str, *s - 1 );
	b[*s-1] = 0;
	return b;
}

void Patchs( int addr, BYTE* value, SIZE_T size )
{
	//printf( "Patch: addr:0x%p, to:0x%p, size:%d\n", (LPVOID)addr, value, size );
	if ( !addr || !value || size < 1 ) return;
	DWORD oldProtect;
	VirtualProtect( (LPVOID)addr, size, PAGE_EXECUTE_READWRITE, &oldProtect );
	memcpy( (LPVOID)addr, value, size );
	VirtualProtect( (LPVOID)addr, size, oldProtect, NULL );
}

void Patchs( int addr, const char* value )
{
	int size;
	BYTE* val = CharToByte( value, &size );
	Patchs( addr, val, (SIZE_T)size );
	delete val;
}

void Patchs(int addr, BYTE value)
{
	Patchs(addr, (BYTE*)&value, 1);
}

void Jump(int addr, LPVOID func_addr)
{
	BYTE patch[6];
	patch[0] = 0xEB;
	CopyMemory(&patch[1], func_addr, 4);
	patch[5] = 0x90;
	Patchs(addr, patch, 6);
}
#endif