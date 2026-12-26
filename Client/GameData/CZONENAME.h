#pragma once


#define MAX_ZONE_NAME_LENGTH	31
class ZONENAME
{
public:
	int mDataNum;
	char mData[MAX_ZONE_NUMBER_NUM][MAX_ZONE_NAME_LENGTH];
	int a;

	BOOL Init( void );
	void Free( void );
	char* Return( int tDataNumber );
};
