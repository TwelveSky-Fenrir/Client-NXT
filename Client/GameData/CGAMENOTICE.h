#pragma once

#define MAX_GAME_NOTICE_NUM		1000
#define MAX_GAME_NOTICE_LENGTH	101
class GAMENOTICE
{
public:
	int mDataNum;
	char mData[MAX_GAME_NOTICE_NUM][MAX_GAME_NOTICE_LENGTH];
	float mLastUpdate;
	int mLastIndex;
	int c;

	BOOL Init( void );
	void Free( void );
	void ProcessForInsert( void );
};
