#pragma once

#define MAX_BAD_WORD_NUM		2000
#define MAX_BAD_WORD_LENGTH     51

class BADWORD
{
public:
	
    #ifndef _USREXE
    int mIndex;
    char mString[MAX_BAD_WORD_NUM][MAX_BAD_WORD_LENGTH];
	#endif

	BOOL Init( void );
	void Free( void );
	BOOL Compare( char *a2 );
};

extern BADWORD* mBADWORD;
