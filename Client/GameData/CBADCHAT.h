#pragma once

#define MAX_BAD_CHAT_NUM		2000
#define MAX_BAD_CHAT_LENGTH     51

class BADCHAT
{
public:

    #ifndef _USREXE
    int mIndex;
    char mString[MAX_BAD_CHAT_NUM][MAX_BAD_CHAT_LENGTH];
    int a;
    #endif

    BOOL Init(void);
    void Free(void);
    BOOL Compare(char* a2);
};

extern BADCHAT* mBADCHAT;
