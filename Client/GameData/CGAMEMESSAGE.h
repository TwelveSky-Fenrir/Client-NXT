#pragma once

#define MAX_MESSAGE_NUM											3000
#define MAX_MESSAGE_LENGTH										101
class MESSAGE
{
public:
    int mDataNum;
    char mData[MAX_MESSAGE_NUM][MAX_MESSAGE_LENGTH];
    int unk;

	BOOL Init( void );
	void Free( void );
	char* Return( int tDataIndex );
};
