#pragma once


#define MAX_FONTCOLOR_NUM											44
#define MAX_FONTCOLOR_SYS_NUM										7
class FONTCOLOR
{
public:
	int mDataNum;
	D3DCOLOR mData[MAX_FONTCOLOR_NUM];
	D3DCOLOR mSystemColor[MAX_FONTCOLOR_SYS_NUM];

	BOOL Init( void );
	void Free( void );
    D3DCOLOR Return( int tDataNumber );
};
