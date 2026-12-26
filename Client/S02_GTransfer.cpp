#include "H01_Platform.h"
#include "H02_GNetwork.h"
#include "H07_GUI.h"

#include "Protocol/CLIENT.h"
#include "safestring.h"

#define CZSEND( packetName ) CZ_##packetName* s = (CZ_##packetName*)&mBuffer[0]; s->tProtocol = P_##packetName; mBufferSize = sizeof(*s);
#define czwrite( value ) s->value = value

BOOL TRANSFER::Init(void)
{
    return TRUE;
}

void TRANSFER::Free(void)
{
}

BOOL TRANSFER::SEND(void)
{
    int v2 = rand() % 10000;
    int v6 = rand() % 10000 * v2;
    int v3 = rand() % 10000;
    int v8 = rand() % 10000 * v3;
    CopyMemory(&mBuffer[0], &v6, 4);
    CopyMemory(&mBuffer[4], &v8, 4);
    CopyMemory(&mBuffer[7], &mNETWORK->mPacketEncryptionValue[1], 1);
    for (int i = 0; i < mBufferSize; i++)
        mBuffer[i] ^= mNETWORK->mPacketEncryptionValue[0];
    int tSendValue03 = mBufferSize;
    int tSendValue02 = 0, tSendValue01;
    while (tSendValue03 > 0)
    {
        tSendValue01 = send(mNETWORK->mSocket, (const char*)&mBuffer[tSendValue02], tSendValue03, 0);
        if (tSendValue01 == -1)
        {
            if (WSAGetLastError() != WSAEWOULDBLOCK)
            {
                mNETWORK->CLOSE();
                return 0;
            }
        }
        else
        {
            tSendValue03 -= tSendValue01;
            tSendValue02 += tSendValue01;
        }
    }
    ++mNETWORK->mPacketEncryptionValue[1];
    return 1;
}

BOOL TRANSFER::T_REGISTER_AVATAR_SEND( char tID[MAX_USER_ID_LENGTH], char tAvatarName[MAX_AVATAR_NAME_LENGTH], ACTION_INFO* tAction )
{
    CZSEND(REGISTER_AVATAR_SEND);
    CopyMemory(s->tID, tID, MAX_USER_ID_LENGTH);
    CopyMemory(s->tAvatarName, tAvatarName, MAX_AVATAR_NAME_LENGTH);
    CopyMemory(&s->tAction, tAction, sizeof(ACTION_INFO));
    return SEND();
}

BOOL TRANSFER::T_CLIENT_OK_FOR_ZONE_SEND( int tTribe, int tAutoTime, int tAutoTime2, int tAutoState )
{
    CZ_CLIENT_OK_FOR_ZONE_SEND;
    CZSEND(CLIENT_OK_FOR_ZONE_SEND);
    czwrite(tTribe);
    czwrite(tAutoTime);
    czwrite(tAutoTime2);
    czwrite(tAutoState);
    return SEND();
}

#pragma pack(push, 1)
typedef struct {
    BYTE tProtocol;
    int tAnswer;
} CZ_AUTO_CHECK_ASK_SEND;
#define P_AUTO_CHECK_ASK_SEND 14
#define S_AUTO_CHECK_ASK_SEND sizeof(CZ_AUTO_CHECK_ASK_SEND)
#pragma pack(pop)
BOOL TRANSFER::T_AUTO_CHECK_ASK_RECV(int tAnswer)
{
    CZSEND(AUTO_CHECK_ASK_SEND);
    s->tAnswer = tAnswer;
    return SEND();
    return TRUE;
}

BOOL TRANSFER::T_AVATAR_ACTION_SEND(ACTION_INFO* tAction)
{
    CZSEND(AVATAR_ACTION_SEND);
    CopyMemory(&s->tAction, tAction, sizeof(*tAction));
    return SEND();
}

BOOL TRANSFER::T_UPDATE_AVATAR_ACTION(ACTION_INFO* tAction)
{
    CZSEND(UPDATE_AVATAR_ACTION);
    CopyMemory(&s->tAction, tAction, sizeof(*tAction));
    return SEND();
}

BOOL TRANSFER::T_GENERAL_NOTICE_SEND(char tContent[MAX_CHAT_CONTENT_LENGTH])
{
    CZSEND(GENERAL_NOTICE_SEND);
    CopyMemory(s->tContent, tContent, MAX_CHAT_CONTENT_LENGTH);
    return SEND();
}

BOOL TRANSFER::T_PROCESS_ATTACK_SEND(ATTACK_FOR_PROTOCOL* tAttackInfo)
{
    CZSEND(PROCESS_ATTACK_SEND);
    CopyMemory(&s->tAttackInfo, tAttackInfo, sizeof(*tAttackInfo));
    return SEND();
}

BOOL TRANSFER::T_PROCESS_DATA_SEND(int tSort, BYTE* tData)
{
    CZSEND(PROCESS_DATA_SEND);
    czwrite(tSort);
    CopyMemory(s->tData, tData, sizeof(s->tData));
    return SEND();
}

BOOL TRANSFER::T_DEMAND_ZONE_SERVER_INFO_2( int tSort, int tZoneNumber, int tPresentZoneNumber )
{
    CZSEND(DEMAND_ZONE_SERVER_INFO_2);
    czwrite(tSort);
    czwrite(tZoneNumber);
    czwrite(tPresentZoneNumber);
    return SEND();
}

BOOL TRANSFER::T_FAIL_MOVE_ZONE_2_SEND(void)
{
    CZSEND(FAIL_MOVE_ZONE_2_SEND);
    return SEND();
}

BOOL TRANSFER::T_USE_HOTKEY_ITEM_SEND(int tPage1, int tIndex1)
{
    CZSEND(USE_HOTKEY_ITEM_SEND);
    czwrite(tPage1);
    czwrite(tIndex1);
    return SEND();
}

BOOL TRANSFER::T_USE_INVENTORY_ITEM_SEND(int tPage, int tIndex, int tValue)
{
    CZSEND(USE_INVENTORY_ITEM_SEND);
    czwrite(tPage);
    czwrite(tIndex);
    czwrite(tValue);
    return SEND();
}
BOOL TRANSFER::T_RUNE_SYSTEM_SEND(int tSort, int tRuneIndex, int tItemIndex, int tPage, int tIndex)
{
    CZSEND(RUNE_SYSTEM_SEND);
    czwrite(tSort);
    czwrite(tRuneIndex);
    czwrite(tItemIndex);
    czwrite(tPage);
    czwrite(tIndex);
    return SEND();
}
BOOL TRANSFER::T_IMPROVE_ITEM_SEND(int tPage1, int tIndex1, int tPage2, int tIndex2)
{
    CZSEND(IMPROVE_ITEM_SEND);
    czwrite(tPage1);
    czwrite(tIndex1);
    czwrite(tPage2);
    czwrite(tIndex2);
    int tLuck = mFACTOR->GetLuck();
    czwrite(tLuck);
    return SEND();
}

BOOL TRANSFER::T_ADD_ITEM_SEND(int tPage1, int tIndex1, int tPage2, int tIndex2)
{
    CZSEND(ADD_ITEM_SEND);
    czwrite(tPage1);
    czwrite(tIndex1);
    czwrite(tPage2);
    czwrite(tIndex2);
    int tLuck = mFACTOR->GetLuck();
    czwrite(tLuck);
    return SEND();
}

BOOL TRANSFER::T_EXCHANGE_ITEM_SEND(int tSort, int tPage1, int tIndex1, int tValue1, int tValue2, int tTribe)
{
    CZSEND(EXCHANGE_ITEM_SEND);
    czwrite(tSort);
    czwrite(tPage1);
    czwrite(tIndex1);
    czwrite(tValue1);
    czwrite(tValue2);
    #ifdef USE_EXCHANGE_ITEM_V2
    czwrite(tTribe);
    #endif
    return SEND();
}

BOOL TRANSFER::T_HIGH_ITEM_SEND(int tPage1, int tIndex1, int tPage2, int tIndex2)
{
    CZSEND(HIGH_ITEM_SEND);
    czwrite(tPage1);
    czwrite(tIndex1);
    czwrite(tPage2);
    czwrite(tIndex2);
    int tLuck = mFACTOR->GetLuck();
    czwrite(tLuck);
    return SEND();
}

BOOL TRANSFER::T_LOW_ITEM_SEND(int tPage1, int tIndex1, int tPage2, int tIndex2)
{
    CZSEND(LOW_ITEM_SEND);
    czwrite(tPage1);
    czwrite(tIndex1);
    czwrite(tPage2);
    czwrite(tIndex2);
    int tLuck = mFACTOR->GetLuck();
    czwrite(tLuck);
    return SEND();
}

BOOL TRANSFER::T_MAKE_ITEM_SEND(int tSort, int tPage1, int tIndex1, int tPage2, int tIndex2, int tPage3, int tIndex3, int tPage4, int tIndex4)
{
    CZSEND(MAKE_ITEM_SEND);
    czwrite(tSort);
    czwrite(tPage1);
    czwrite(tIndex1);
    czwrite(tPage2);
    czwrite(tIndex2);
    czwrite(tPage3);
    czwrite(tIndex3);
    czwrite(tPage4);
    czwrite(tIndex4);
    return SEND();
}

BOOL TRANSFER::T_MAKE_SKILL_SEND(int tSort, int tPage1, int tIndex1, int tPage2, int tIndex2, int tPage3, int tIndex3, int tPage4, int tIndex4)
{
    CZSEND(MAKE_SKILL_SEND);
    czwrite(tSort);
    czwrite(tPage1);
    czwrite(tIndex1);
    czwrite(tPage2);
    czwrite(tIndex2);
    czwrite(tPage3);
    czwrite(tIndex3);
    czwrite(tPage4);
    czwrite(tIndex4);
    return SEND();
}

BOOL TRANSFER::T_START_PSHOP_SEND(int tSort, PSHOP_INFO* tPShopInfo)
{
    CZSEND(START_PSHOP_SEND);
    czwrite(tSort);
    CopyMemory(&s->tPShopInfo, tPShopInfo, sizeof(*tPShopInfo));
    return SEND();
}

BOOL TRANSFER::T_END_PSHOP_SEND(int tSort)
{
    CZSEND(END_PSHOP_SEND);
    czwrite(tSort);
    return SEND();
}

BOOL TRANSFER::T_DEMAND_PSHOP_SEND(char tAvatarName[MAX_AVATAR_NAME_LENGTH])
{
    CZSEND(DEMAND_PSHOP_SEND);
    CopyMemory(s->tAvatarName, tAvatarName, MAX_AVATAR_NAME_LENGTH);
    return SEND();
}

BOOL TRANSFER::T_PSHOP_ITEM_INFO_SEND(int nSearchGrade, int nSearchType)
{
    CZSEND(PSHOP_ITEM_INFO_SEND);
    s->tSort1 = nSearchGrade;
    s->tSort2 = nSearchType;
    return SEND();
}

BOOL TRANSFER::T_BUY_PSHOP_SEND(DWORD tUniqueNumber, char tAvatarName[MAX_AVATAR_NAME_LENGTH], int tPage1, int tIndex1, int tQuantity1, int tPage2, int tIndex2, int tXPost2, int tYPost2)
{
    CZSEND(BUY_PSHOP_SEND);
    czwrite(tUniqueNumber);
    CopyMemory(s->tAvatarName, tAvatarName, MAX_AVATAR_NAME_LENGTH);
    czwrite(tPage1);
    czwrite(tIndex1);
    czwrite(tQuantity1);
    czwrite(tPage2);
    czwrite(tIndex2);
    czwrite(tXPost2);
    czwrite(tYPost2);
    return SEND();
}

BOOL TRANSFER::T_GET_DEPUTY_PSHOP_SEND(int tSort, int tUniqueNumber, char tAvatarName[MAX_AVATAR_NAME_LENGTH])
{
    CZSEND(GET_DEPUTY_PSHOP_SEND);
    czwrite(tSort);
    czwrite(tUniqueNumber);
    CopyMemory(s->tAvatarName, tAvatarName, MAX_AVATAR_NAME_LENGTH);
    return SEND();
}

BOOL TRANSFER::T_SET_DEPUTY_PSHOP_SEND(int tBuySort, char tAvatarName[MAX_AVATAR_NAME_LENGTH], int tSellPage, int tSellIndex, int tSellItemIndex, int tSelfPage, int tSelfIndex, int tSelfX, int tSelfY, int tValue[7])
{
    CZSEND(SET_DEPUTY_PSHOP_SEND);
    CopyMemory(s->tAvatarName, tAvatarName, MAX_AVATAR_NAME_LENGTH);
    s->tSellPage = tSellPage;
    s->tSellIndex = tSellIndex;
    s->tSellItemIndex = tSellItemIndex;
    s->tSelfPage = tSelfPage;
    s->tSelfIndex = tSelfIndex;
    s->tSelfX = tSelfX;
    s->tSelfY = tSelfY;
    s->tBuySort = tBuySort;
    s->tQuantity = tValue[0];
    s->tValue = tValue[1];
    s->tSerial = tValue[2];
    s->tPrice = tValue[3];
    s->tSocket[0] = tValue[4];
    s->tSocket[1] = tValue[5];
    s->tSocket[2] = tValue[6];
    return SEND();
}

BOOL TRANSFER::T_SET_DEPUTY_PSHOP_MONEY_SEND(int tMoney, int tBigMoney)
{
    CZSEND(SET_DEPUTY_PSHOP_MONEY_SEND);
    czwrite(tMoney);
    czwrite(tBigMoney);
    return SEND();
}

BOOL TRANSFER::T_PROCESS_QUEST_SEND(int tSort, int tPage1, int tIndex1, int tXPost, int tYPost)
{
    CZSEND(PROCESS_QUEST_SEND);
    czwrite(tSort);
    czwrite(tPage1);
    czwrite(tIndex1);
    czwrite(tXPost);
    czwrite(tYPost);
    return SEND();
}

BOOL TRANSFER::T_CHANGE_TO_TRIBE4_SEND(void)
{
    CZSEND(CHANGE_TO_TRIBE4_SEND);
    return SEND();
}

enum ECHAT
{
    GENERAL,//normal chat
    SECRET,//whisper chat
    SHOUT,//shout chat
    PARTY,//party chat
    GNOTICE,//for guild master notice
    GCHAT,//guild chat
    TNOTICE,//clan leader/assiant clan leader notice
    TCHAT,//clan chat
    TNOTIFY,//world chat
    WCHAT,//world chat
};

#define PREVENT_CHAT_FLOOD
DWORD mChatFloodTick = 0;

#pragma warning( disable : 4482 )
BOOL CreateChat(int packetID, char* tAvatarName, char* tContent, ECHAT tChatType)
{
    char cContent[101];

    #ifdef PREVENT_CHAT_FLOOD
    DWORD tChatFloodTick;
    DWORD tChatFloodResult;
    DWORD tChatFloodRemain;
    switch (tChatType)
    {
    case ECHAT::GENERAL:
    case ECHAT::TCHAT:
    case ECHAT::SHOUT:
        tChatFloodTick = GetTickCount();
        tChatFloodResult = tChatFloodTick - mChatFloodTick;
        tChatFloodRemain = (4000 - tChatFloodResult) / 1000;
        //if ( tChatFloodResult < 3000 )
        if( tChatFloodResult < 3000 && tChatFloodRemain > 0 )
        {
            sprintf(cContent, "Prevents chat flooding: remain %d%s", tChatFloodRemain, tChatFloodRemain==1 ? "second" : "seconds" );
            mBASICUI->Insert1( cContent );
            return FALSE;
        }
        mChatFloodTick = tChatFloodTick;
        break;
    case ECHAT::WCHAT:
        tChatFloodTick = GetTickCount();
        tChatFloodResult = tChatFloodTick - mChatFloodTick;
        tChatFloodRemain = (10000 - tChatFloodResult) / 1000;
        //if ( tChatFloodResult < 3000 )
        if (tChatFloodResult < 9000 && tChatFloodRemain > 0)
        {
            sprintf(cContent, "Prevents chat flooding: remain %d%s", tChatFloodRemain, tChatFloodRemain == 1 ? "second" : "seconds");
            mBASICUI->Insert1(cContent);
            return FALSE;
        }
        mChatFloodTick = tChatFloodTick;
        break;
    }
    #endif



#ifdef USE_STAT_COMMAND
    char tAddCommand[7];
    int tAddValue;
    int tAddSort;
    BYTE tData[MAX_BROADCAST_DATA_SIZE] = {0};
    switch (tChatType)
    {
    case ECHAT::GENERAL:
    case ECHAT::PARTY:
    case ECHAT::GCHAT:
    case ECHAT::TCHAT:
    case ECHAT::SHOUT:
        if (tContent[0] != '/')
            break;
        if (IsMatchString(tContent, gmCommandList[40]))
        {
            my.mBasicActive = FALSE;
            return TRUE;
        }
        if (IsMatchString(tContent, gmCommandList[41]))
        {
            my.mBasicActive = TRUE;
            return TRUE;
        }
        strncpy(tAddCommand, tContent, 6);
        tAddCommand[6] = '\0';
        tAddValue = atoi(&tContent[6]);
        if (tAddValue >= 1 && tAddValue <= 1000)
        {
            if (IsMatchString(tAddCommand, "/str +"))
            {
                tAddSort = 9;
            }
            else if (IsMatchString(tAddCommand, "/dex +"))
            {
                tAddSort = 10;
            }
            else if (IsMatchString(tAddCommand, "/vit +"))
            {
                tAddSort = 11;
            }
            else if (IsMatchString(tAddCommand, "/int +"))
            {
                tAddSort = 12;
            }
            else
            {
                mBASICUI->Insert1("[SYSTEM] ERROR", 2);
                return TRUE;
            }
            if (mMYINFO->mUseAvatar.aStatPoint < tAddValue)
                tAddValue = mMYINFO->mUseAvatar.aStatPoint;
            if (tAddValue < 1)
            {
                mBASICUI->Insert1("[SYSTEM] NOT_ENOUGH_STATE_POINT", 2);
                return TRUE;
            }
            CopyMemory(&tData[0], &tAddSort, 4);
            CopyMemory(&tData[4], &tAddValue, 4);
            return mTRANSFER->T_PROCESS_DATA_SEND(206, tData);
        }
        break;
    }
#endif

#if defined(USE_ITEM_LINK_V2)
    size_t clen = strlen(tContent);

    if (clen >= 4 && my.myItemLink.iIndex && tContent[0] == 'L' && tContent[1] == 'i' && tContent[2] == 'n' && tContent[3] == 'k')
    {
        memcpy(cContent, &tContent[4], MAX_CHAT_CONTENT_LENGTH);
    }
    else
        memcpy(cContent, tContent, MAX_CHAT_CONTENT_LENGTH);
#else
    memcpy(cContent, tContent, MAX_CHAT_CONTENT_LENGTH);
#endif

    mTRANSFER->mBuffer[8] = packetID;
    size_t avtLen = strlen(tAvatarName);
    if (avtLen)
    {
        CopyMemory(&mTRANSFER->mBuffer[9], tAvatarName, MAX_AVATAR_NAME_LENGTH);
        avtLen = MAX_AVATAR_NAME_LENGTH;
    }
    else
    {
        avtLen = 0;
    }
    CopyMemory(&mTRANSFER->mBuffer[9 + avtLen], cContent, MAX_CHAT_CONTENT_LENGTH);
    mTRANSFER->mBufferSize = (9 + MAX_CHAT_CONTENT_LENGTH) + avtLen;

#if defined(USE_ITEM_LINK_V2)
    switch (tChatType)
    {
    case ECHAT::GENERAL:
    case ECHAT::PARTY:
    case ECHAT::GCHAT:
    case ECHAT::TCHAT:
    case ECHAT::SHOUT:
    case ECHAT::SECRET:
        CopyMemory(&mTRANSFER->mBuffer[mTRANSFER->mBufferSize], &my.myItemLink, sizeof(ITEM_LINK_INFO));
        mTRANSFER->mBufferSize += sizeof(ITEM_LINK_INFO);
        break;
    }
    ZeroMemory(&my.myItemLink, sizeof(ITEM_LINK_INFO));
#endif

    return mTRANSFER->SEND();
}

BOOL TRANSFER::T_GENERAL_CHAT_SEND(char tContent[MAX_CHAT_CONTENT_LENGTH])
{
    return CreateChat(P_GENERAL_CHAT_SEND, "", tContent, ECHAT::GENERAL);
}

BOOL TRANSFER::T_SECRET_CHAT_SEND(char tAvatarName[MAX_AVATAR_NAME_LENGTH], char tContent[MAX_CHAT_CONTENT_LENGTH])
{
    return CreateChat(P_SECRET_CHAT_SEND, tAvatarName, tContent, ECHAT::SECRET);
}

BOOL TRANSFER::T_GENERAL_SHOUT_SEND(char tContent[MAX_CHAT_CONTENT_LENGTH])
{
    return CreateChat(P_GENERAL_SHOUT_SEND, "", tContent, ECHAT::SHOUT);
}

BOOL TRANSFER::T_GET_CASH_SIZE_SEND(int tSort)
{
    CZSEND(GET_CASH_SIZE_SEND);
    czwrite(tSort);
    return SEND();
}

BOOL TRANSFER::T_BUY_CASH_ITEM_SEND(int tCostInfoIndex, int tPage, int tIndex, int tValue[6], int tVersion)
{
    CZSEND(BUY_CASH_ITEM_SEND);
    czwrite(tCostInfoIndex);
    czwrite(tPage);
    czwrite(tIndex);
    CopyMemory(s->tValue, tValue, sizeof(s->tValue));
    czwrite(tVersion);
    return SEND();
}

BOOL TRANSFER::T_DUEL_ASK_SEND(char tAvatarName[MAX_AVATAR_NAME_LENGTH], int tSort)
{
    CZSEND(DUEL_ASK_SEND);
    CopyMemory(s->tAvatarName, tAvatarName, MAX_AVATAR_NAME_LENGTH);
    czwrite(tSort);
    return SEND();
}

BOOL TRANSFER::T_DUEL_CANCEL_SEND(void)
{
    CZSEND(DUEL_CANCEL_SEND);
    return SEND();
}

BOOL TRANSFER::T_DUEL_ANSWER_SEND(int tAnswer)
{
    CZSEND(DUEL_ANSWER_SEND);
    czwrite(tAnswer);
    return SEND();
}

BOOL TRANSFER::T_DUEL_START_SEND(void)
{
    CZSEND(DUEL_START_SEND);
    return SEND();
}

BOOL TRANSFER::T_TRADE_ASK_SEND(char tAvatarName[MAX_AVATAR_NAME_LENGTH])
{
    CZSEND(TRADE_ASK_SEND);
    CopyMemory(s->tAvatarName, tAvatarName, MAX_AVATAR_NAME_LENGTH);
    return SEND();
}

BOOL TRANSFER::T_TRADE_CANCEL_SEND(void)
{
    CZSEND(TRADE_CANCEL_SEND);
    return SEND();
}

BOOL TRANSFER::T_TRADE_ANSWER_SEND(int tAnswer)
{
    CZSEND(TRADE_ANSWER_SEND);
    czwrite(tAnswer);
    return SEND();
}

BOOL TRANSFER::T_TRADE_START_SEND(void)
{
    CZSEND(TRADE_START_SEND);
    return SEND();
}

BOOL TRANSFER::T_TRADE_MENU_SEND(void)
{
    CZSEND(TRADE_MENU_SEND);
    return SEND();
}

BOOL TRANSFER::T_TRADE_END_SEND(void)
{
    CZSEND(TRADE_END_SEND);
    return SEND();
}

BOOL TRANSFER::T_FRIEND_ASK_SEND(char tAvatarName[MAX_AVATAR_NAME_LENGTH])
{
    CZSEND(FRIEND_ASK_SEND);
    CopyMemory(s->tAvatarName, tAvatarName, MAX_AVATAR_NAME_LENGTH);
    return SEND();
}

BOOL TRANSFER::T_FRIEND_CANCEL_SEND(void)
{
    CZSEND(FRIEND_CANCEL_SEND);
    return SEND();
}

BOOL TRANSFER::T_FRIEND_ANSWER_SEND(int tAnswer)
{
    CZSEND(FRIEND_ANSWER_SEND);
    czwrite(tAnswer);
    return SEND();
}

BOOL TRANSFER::T_FRIEND_MAKE_SEND(int tIndex)
{
    CZSEND(FRIEND_MAKE_SEND);
    czwrite(tIndex);
    return SEND();
}

BOOL TRANSFER::T_FRIEND_FIND_SEND(int tIndex)
{
    CZSEND(FRIEND_FIND_SEND);
    czwrite(tIndex);
    return SEND();
}

BOOL TRANSFER::T_FRIEND_DELETE_SEND(int tIndex)
{
    CZSEND(FRIEND_DELETE_SEND);
    czwrite(tIndex);
    return SEND();
}

BOOL TRANSFER::T_TEACHER_ASK_SEND(char tAvatarName[MAX_AVATAR_NAME_LENGTH])
{
    CZSEND(TEACHER_ASK_SEND);
    CopyMemory(s->tAvatarName, tAvatarName, MAX_AVATAR_NAME_LENGTH);
    return SEND();
}

BOOL TRANSFER::T_TEACHER_CANCEL_SEND(void)
{
    CZSEND(TEACHER_CANCEL_SEND);
    return SEND();
}

BOOL TRANSFER::T_TEACHER_ANSWER_SEND(int tAnswer)
{
    CZSEND(TEACHER_ANSWER_SEND);
    czwrite(tAnswer);
    return SEND();
}

BOOL TRANSFER::T_TEACHER_START_SEND(void)
{
    CZSEND(TEACHER_START_SEND);
    return SEND();
}

BOOL TRANSFER::T_TEACHER_END_SEND(void)
{
    CZSEND(TEACHER_END_SEND);
    return SEND();
}

BOOL TRANSFER::T_TEACHER_STATE_SEND(void)
{
    CZSEND(TEACHER_STATE_SEND);
    return SEND();
}

BOOL TRANSFER::T_PARTY_ASK_SEND(char tAvatarName[MAX_AVATAR_NAME_LENGTH])
{
    CZSEND(PARTY_ASK_SEND);
    CopyMemory(s->tAvatarName, tAvatarName, MAX_AVATAR_NAME_LENGTH);
    return SEND();
}

BOOL TRANSFER::T_PARTY_CANCEL_SEND(void)
{
    CZSEND(PARTY_CANCEL_SEND);
    return SEND();
}

BOOL TRANSFER::T_PARTY_ANSWER_SEND(int tAnswer)
{
    CZSEND(PARTY_ANSWER_SEND);
    czwrite(tAnswer);
    return SEND();
}

BOOL TRANSFER::T_PARTY_CHAT_SEND(char tContent[MAX_CHAT_CONTENT_LENGTH])
{
    return CreateChat(P_PARTY_CHAT_SEND, "", tContent, ECHAT::PARTY);
}

BOOL TRANSFER::T_PARTY_LEAVE_SEND(void)
{
    CZSEND(PARTY_LEAVE_SEND);
    return SEND();
}

BOOL TRANSFER::T_PARTY_EXILE_SEND(char tAvatarName[MAX_AVATAR_NAME_LENGTH])
{
    CZSEND(PARTY_EXILE_SEND);
    CopyMemory(s->tAvatarName, tAvatarName, MAX_AVATAR_NAME_LENGTH);
    return SEND();
}

BOOL TRANSFER::T_PARTY_BREAK_SEND(void)
{
    CZSEND(PARTY_BREAK_SEND);
    return SEND();
}

BOOL TRANSFER::T_GUILD_ASK_SEND(char tAvatarName[MAX_AVATAR_NAME_LENGTH])
{
    CZSEND(GUILD_ASK_SEND);
    CopyMemory(s->tAvatarName, tAvatarName, MAX_AVATAR_NAME_LENGTH);
    return SEND();
}

BOOL TRANSFER::T_GUILD_CANCEL_SEND(void)
{
    CZSEND(GUILD_CANCEL_SEND);
    return SEND();
}

BOOL TRANSFER::T_GUILD_ANSWER_SEND(int tAnswer)
{
    CZSEND(GUILD_ANSWER_SEND);
    czwrite(tAnswer);
    return SEND();
}

BOOL TRANSFER::T_GUILD_WORK_SEND(int tSort, BYTE tData[MAX_GUILD_WORK_SIZE])
{
    CZSEND(GUILD_WORK_SEND);
    czwrite(tSort);
    CopyMemory(s->tData, tData, sizeof(s->tData));
    mMYINFO->mCheckSendItemPacket = 1;
    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
    return SEND();
}

BOOL TRANSFER::T_GUILD_NOTICE_SEND(char tContent[MAX_CHAT_CONTENT_LENGTH])
{
    return CreateChat(P_GUILD_NOTICE_SEND, "", tContent, ECHAT::GNOTICE);
}

BOOL TRANSFER::T_GUILD_CHAT_SEND(char tContent[MAX_CHAT_CONTENT_LENGTH])
{
    return CreateChat(P_GUILD_CHAT_SEND, "", tContent, ECHAT::GCHAT);
}

BOOL TRANSFER::T_GUILD_FIND_SEND(char tAvatarName[MAX_AVATAR_NAME_LENGTH])
{
    CZSEND(GUILD_FIND_SEND);
    CopyMemory(s->tAvatarName, tAvatarName, MAX_AVATAR_NAME_LENGTH);
    return SEND();
}

BOOL TRANSFER::T_TRIBE_WORK_SEND(int tSort, BYTE tData[MAX_TRIBE_WORK_SIZE])
{
    CZSEND(TRIBE_WORK_SEND);
    czwrite(tSort);
    CopyMemory(s->tData, tData, MAX_TRIBE_WORK_SIZE);
    mMYINFO->mCheckSendItemPacket = 1;
    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
    return SEND();
}

BOOL TRANSFER::T_TRIBE_NOTICE_SEND(char tContent[MAX_CHAT_CONTENT_LENGTH])
{
    return CreateChat(P_TRIBE_NOTICE_SEND, "", tContent, ECHAT::TNOTICE);
}

BOOL TRANSFER::T_TRIBE_CHAT_SEND(char tContent[MAX_CHAT_CONTENT_LENGTH])
{
    return CreateChat(P_TRIBE_CHAT_SEND, "", tContent, ECHAT::TCHAT);
}

BOOL TRANSFER::T_TRIBE_BANK_SEND(int tSort, int tValue)
{
    CZSEND(TRIBE_BANK_SEND);
    czwrite(tSort);
    czwrite(tValue);
    return SEND();
}

BOOL TRANSFER::T_TRIBE_VOTE_SEND(int tSort, int tValue)
{
    CZSEND(TRIBE_VOTE_SEND);
    czwrite(tSort);
    czwrite(tValue);
    return SEND();
}

BOOL TRANSFER::T_CHANGE_AUTO_INFO(int tValue01, int tValue02)
{
    CZSEND(CHANGE_AUTO_INFO);
    czwrite(tValue01);
    czwrite(tValue02);
    return SEND();
}

BOOL TRANSFER::T_ANIMAL_STATE_SEND(int tSort, int tValue)
{
    CZSEND(ANIMAL_STATE_SEND);
    czwrite(tSort);
    czwrite(tValue);
    return SEND();
}

BOOL TRANSFER::T_MAKE_BIRD_SEND(int tSort, int tPage1, int tIndex1, int tPage2, int tIndex2, int tPage3, int tIndex3, int tPage4, int tIndex4)
{
    CZSEND(MAKE_PET_SEND);
    czwrite(tSort);
    czwrite(tPage1);
    czwrite(tIndex1);
    czwrite(tPage2);
    czwrite(tIndex2);
    czwrite(tPage3);
    czwrite(tIndex3);
    czwrite(tPage4);
    czwrite(tIndex4);
    return SEND();
}

BOOL TRANSFER::T_DESTROY_ITEM_SEND(int tPage1, int tIndex1)
{
    CZSEND(DESTROY_ITEM_SEND);
    czwrite(tPage1);
    czwrite(tIndex1);
    return SEND();
}

BOOL TRANSFER::T_COSTUME_STATE_SEND(int tSort, int tValue)
{
    CZSEND(COSTUME_STATE_SEND);
    czwrite(tSort);
    czwrite(tValue);
    return SEND();
}

BOOL TRANSFER::T_GET_CASH_ITEM_INFO_SEND(void)
{
    CZSEND(GET_CASH_ITEM_INFO_SEND);
    return SEND();
}

BOOL TRANSFER::T_GET_ZONE_CONNECT_USER_SEND(int tZoneNumber)
{
    return FALSE;
//    CZSEND(GET_ZONE_CONNECT_USER_SEND);
//    czwrite(tZoneNumber);
//    return SEND();
}

BOOL TRANSFER::T_SKY_UP_ITEM_SEND(int tPage1, int tIndex1, int tPage2, int tIndex2)
{
    CZSEND(SKY_UP_ITEM_SEND);
    czwrite(tPage1);
    czwrite(tIndex1);
    czwrite(tPage2);
    czwrite(tIndex2);
    return SEND();
}

BOOL TRANSFER::T_CONTINUE_SKILL_STAT_SEND(void)
{
    CZSEND(CONTINUE_SKILL_STAT_SEND);
    CopyMemory(s->tSkill, mMYINFO->mUseAvatar.aAutoBuffSkill, sizeof(s->tSkill));
    return SEND();
}

BOOL TRANSFER::T_CONTINUE_SKILL_USE_SEND(int tSort)
{
    CZSEND(CONTINUE_SKILL_USE_SEND);
    czwrite(tSort);
    CopyMemory(s->tLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation, sizeof(s->tLocation));
    return SEND();
}

BOOL TRANSFER::T_DICE_BATTLE_SEND(int tDiceResult, int tDiceValue01, int tDiceValue02)
{
    CZSEND(DICE_BATTLE_SEND);
    czwrite(tDiceResult);
    czwrite(tDiceValue01);
    czwrite(tDiceValue02);
    return SEND();
}

BOOL TRANSFER::T_TIME_EFFECT_SEND(int tSort)
{
    CZSEND(TIME_EFFECT_SEND);
    czwrite(tSort);
    return SEND();
}

BOOL TRANSFER::T_SOCKET_SYSTEM_SEND(int tSort, int tPage, int tIndex)
{
    CZSEND(SOCKET_SYSTEM_SEND);
    czwrite(tSort);
    czwrite(tPage);
    czwrite(tIndex);
    return SEND();
}

BOOL TRANSFER::T_AUTO_CONFIG_SEND(int tSort)
{
    CZSEND(AUTO_CONFIG_SEND);
    czwrite(tSort);
    CopyMemory(&s->tAutoHunt, &mMYINFO->mUseAvatar.aAutoHunt, sizeof(s->tAutoHunt));
    return SEND();
}

BOOL TRANSFER::T_PCROOM_PET_SEND(void)
{
    CZSEND(PCROOM_PET_SEND);
    return SEND();
}

BOOL TRANSFER::T_297_TYPE_CANCEL_SEND(int tZoneNumber, int tTribe, char tAvatarName[MAX_AVATAR_NAME_LENGTH])
{
    CZSEND(297_TYPE_CANCEL_SEND);
    czwrite(tZoneNumber);
    czwrite(tTribe);
    CopyMemory(s->tAvatarName, tAvatarName, MAX_AVATAR_NAME_LENGTH);
    return SEND();
}

BOOL TRANSFER::T_SMELT_ITEM_SEND(int tPage1, int tIndex1, int tPage2, int tIndex2)
{
    CZSEND(SMELT_ITEM_SEND);
    czwrite(tPage1);
    czwrite(tIndex1);
    czwrite(tPage2);
    czwrite(tIndex2);
    return SEND();
}

BOOL TRANSFER::T_FISHING_STATE_SEND(int tSort, float tLocationX, float tLocationZ)
{
    CZSEND(FISHING_STATE_SEND);
    czwrite(tSort);
    czwrite(tLocationX);
    czwrite(tLocationZ);
    return SEND();
}

BOOL TRANSFER::T_FISHING_RESULT_SEND(int tSort, int tFishingStep)
{
    CZSEND(FISHING_RESULT_SEND);
    czwrite(tSort);
    czwrite(tFishingStep);
    return SEND();
}

BOOL TRANSFER::T_FISHING_REWARD_SEND()
{
    CZSEND(FISHING_REWARD_SEND);
    return SEND();
}

BOOL TRANSFER::T_TRAP_CHECK_SEND(int tTrapIndex, float tLocation[3])
{
    CZSEND(TRAP_CHECK_SEND);
    czwrite(tTrapIndex);
    CopyMemory(s->tLocation, tLocation, sizeof(s->tLocation));
    return SEND();
}

BOOL TRANSFER::T_DECIDE_CHALLENGE_FOURGUILD_SEND(int tTribe, char tGuildName[MAX_GUILD_NAME_LENGTH])
{
    CZSEND(DECIDE_CHALLENGE_FOURGUILD_SEND);
    czwrite(tTribe);
    CopyMemory(s->tGuildName, tGuildName, MAX_GUILD_NAME_LENGTH);
    return SEND();
}

BOOL TRANSFER::T_RANK_BUFF_SEND(int tSort)
{
    CZSEND(RANK_BUFF_SEND);
    czwrite(tSort);
    return SEND();
}

BOOL TRANSFER::T_TRIBE_NOTIFY_SEND(char tContent[MAX_CHAT_CONTENT_LENGTH])
{
    return CreateChat(P_TRIBE_NOTIFY_SEND, "", tContent, ECHAT::TNOTIFY);
}

BOOL TRANSFER::T_ANIMAL_ABSORB_SEND(int tSort)
{
    CZSEND(ANIMAL_ABSORB_SEND);
    czwrite(tSort);
    return SEND();
}

BOOL TRANSFER::T_CAPSULE_ITEM_BUY_SEND(int tSort, int tValue01, int tValue02)
{
    CZSEND(CAPSULE_ITEM_BUY_SEND);
    czwrite(tSort);
    czwrite(tValue01);
    czwrite(tValue02);
    return SEND();
}

BOOL TRANSFER::T_PAT_ACTION_SEND(int tSort)
{
    CZSEND(PAT_ACTION_SEND);
    czwrite(tSort);
    return SEND();
}

BOOL TRANSFER::T_RAGE_BUFF_SEND(void)
{
    CZSEND(RAGE_BUFF_SEND);
    return SEND();
}

BOOL TRANSFER::T_SERVICE_MOVE_SEND(void)
{
    CZSEND(RAGE_BUFF_SEND);
    return SEND();
}

BOOL TRANSFER::T_HERORANK_INFO_SEND(void)
{
    CZSEND(HERORANK_INFO_SEND);
    return SEND();
}

BOOL TRANSFER::T_HEROREWARD_SEND(void)
{
    CZSEND(HEROREWARD_SEND);
    return SEND();
}

BOOL TRANSFER::T_CHUGSOUNG_WAR_UP_SEND(int tIndex, int tValue01, int tValue02)
{
    CZSEND(CHUGSOUNG_WAR_UP_SEND);
    czwrite(tIndex);
    czwrite(tValue01);
    czwrite(tValue02);
    return SEND();
}

BOOL TRANSFER::T_SOCKET_SLOT_INSERT_SEND(int tPage1, int tIndex1, int tPage2, int tIndex2)
{
    CZSEND(SOCKET_SLOT_INSERT_SEND);
    czwrite(tPage1);
    czwrite(tIndex1);
    czwrite(tPage2);
    czwrite(tIndex2);
    return SEND();
}

BOOL TRANSFER::T_MISSION_COMPLETE_SEND(int tSort)
{
    CZSEND(MISSION_COMPLETE_SEND);
    czwrite(tSort);
    return SEND();
}

BOOL TRANSFER::T_UP_LEVEL_ITEM_SEND(int tPage1, int tIndex1, int tPage2, int tIndex2)
{
    CZSEND(UP_LEVEL_ITEM_SEND);
    czwrite(tPage1);
    czwrite(tIndex1);
    czwrite(tPage2);
    czwrite(tIndex2);
    return SEND();
}

BOOL TRANSFER::T_MIXSKILL_USE_SEND(void)
{
    CZSEND(MIXSKILL_USE_SEND);
    return SEND();
}

BOOL TRANSFER::T_BOTTLE_STATE_SEND(int tSort, int tValue)
{
    CZSEND(BOTTLE_STATE_SEND);
    czwrite(tSort);
    czwrite(tValue);
    return SEND();
}

BOOL TRANSFER::T_MAKE_ITEM2_SEND(int tSort, int tPage1, int tIndex1, int tPage2, int tIndex2, int tPage3, int tIndex3, int tPage4, int tIndex4)
{
    CZSEND(MAKE_ITEM2_SEND);
    czwrite(tSort);
    czwrite(tPage1);
    czwrite(tIndex1);
    czwrite(tPage2);
    czwrite(tIndex2);
    czwrite(tPage3);
    czwrite(tIndex3);
    czwrite(tPage4);
    czwrite(tIndex4);
    return SEND();
}

BOOL TRANSFER::T_ADD_ABILITY_SEND(int tPage1, int tIndex1, int tPage2, int tIndex2)
{
    CZSEND(ADD_ABILITY_SEND);
    czwrite(tPage1);
    czwrite(tIndex1);
    czwrite(tPage2);
    czwrite(tIndex2);
    return SEND();
}

BOOL TRANSFER::T_MAKE_ITEM133_SEND(int tSort, int tPage1, int tIndex1, int tPage2, int tIndex2, int tPage3, int tIndex3, int tPage4, int tIndex4)
{
    CZSEND(MAKE_ITEM133_SEND);
    czwrite(tSort);
    czwrite(tPage1);
    czwrite(tIndex1);
    czwrite(tPage2);
    czwrite(tIndex2);
    czwrite(tPage3);
    czwrite(tIndex3);
    czwrite(tPage4);
    czwrite(tIndex4);
    return SEND();
}

BOOL TRANSFER::T_MAKE_ITEM134_SEND(int tPage1, int tIndex1, int tPage2, int tIndex2)
{
    CZSEND(MAKE_ITEM134_SEND);
    czwrite(tPage1);
    czwrite(tIndex1);
    czwrite(tPage2);
    czwrite(tIndex2);
    return SEND();
}

BOOL TRANSFER::T_MAKE_ITEM135_SEND(int tSort, int tPage1, int tIndex1, int tPage2, int tIndex2, int tPage3, int tIndex3, int tPage4, int tIndex4)
{
    CZSEND(MAKE_ITEM135_SEND);
    czwrite(tSort);
    czwrite(tPage1);
    czwrite(tIndex1);
    czwrite(tPage2);
    czwrite(tIndex2);
    czwrite(tPage3);
    czwrite(tIndex3);
    czwrite(tPage4);
    czwrite(tIndex4);
    return SEND();
}

BOOL TRANSFER::T_MAKE_ITEM137_SEND(int tPage1, int tIndex1, int tPage2, int tIndex2)
{
    CZSEND(MAKE_ITEM137_SEND);
    czwrite(tPage1);
    czwrite(tIndex1);
    czwrite(tPage2);
    czwrite(tIndex2);
    return SEND();
}

BOOL TRANSFER::T_MAKE_ITEM138_SEND(int tSort, int tPage1, int tIndex1, int tPage2, int tIndex2, int tPage3, int tIndex3, int tPage4, int tIndex4, int tPage5, int tIndex5, int tPage6, int tIndex6)
{
    CZSEND(MAKE_ITEM138_SEND);
    czwrite(tSort);
    czwrite(tPage1);
    czwrite(tIndex1);
    czwrite(tPage2);
    czwrite(tIndex2);
    czwrite(tPage3);
    czwrite(tIndex3);
    czwrite(tPage4);
    czwrite(tIndex4);
    czwrite(tPage5);
    czwrite(tIndex5);
    czwrite(tPage6);
    czwrite(tIndex6);
    return SEND();
}

BOOL TRANSFER::T_COSTUME_STATE2_SEND(int tSort)
{
    CZSEND(COSTUME_STATE2_SEND);
    czwrite(tSort);
    return SEND();
}

BOOL TRANSFER::T_DEMAND_BLOOD_MARK_SEND(void)
{
    CZSEND(DEMAND_BLOOD_MARK_SEND);
    return SEND();
}

BOOL TRANSFER::T_BUY_BLOOD_MARK_SEND(int tBloodIndex, int tPage, int tIndex, int tValue[6])
{
    CZSEND(BUY_BLOOD_MARK_SEND);
    czwrite(tBloodIndex);
    czwrite(tPage);
    czwrite(tIndex);
    CopyMemory(s->tValue, tValue, sizeof(s->tValue));
    return SEND();
}

BOOL TRANSFER::T_REGISTER_TOURNAMENT_SEND(void)
{
    CZSEND(REGISTER_TOURNAMENT_SEND);
    return SEND();
}

BOOL TRANSFER::T_HEARTBEAT_SEND(DWORD tLastSend, BYTE tData[32])
{
    CZSEND(HEARTBEAT_SEND);
    czwrite(tLastSend);
    CopyMemory(s->tData, tData, sizeof(s->tData));
    return SEND();
}

BOOL TRANSFER::T_WORLD_CHAT_SEND(char tContent[MAX_CHAT_CONTENT_LENGTH])
{
    return CreateChat(P_WORLD_CHAT_SEND, "", tContent, ECHAT::WCHAT);
}

BOOL TRANSFER::T_STELLAR_STATE_SEND(int tSort, int tValue)
{
    CZSEND(STELLAR_STATE_SEND);
    czwrite(tSort);
    czwrite(tValue);
    return SEND();
}

BOOL TRANSFER::T_GET_REWARD_ITEM_SEND(void)
{
    CZSEND(GET_REWARD_ITEM_SEND);
    return SEND();
}

BOOL TRANSFER::T_CLAIM_REWARD_ITEM_SEND(void)
{
    CZSEND(CLAIM_REWARD_ITEM_SEND);
    return SEND();
}

BOOL TRANSFER::T_UPDATE_PET_ACTION_SEND(ACTION_INFO* tAction)
{
    CZSEND(UPDATE_PET_ACTION_SEND);
    CopyMemory(&s->tAction, tAction, sizeof(*tAction));
    return SEND();
}