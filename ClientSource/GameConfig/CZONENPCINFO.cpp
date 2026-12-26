#include "H01_Platform.h"

BOOL ZONENPCINFO::Init()
{
    DWORD tReadBytes;
    HANDLE hFile;

    hFile = CreateFileA( "G02_GINFO\\002.BIN", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;
    if (!ReadFile(hFile, mDATA, sizeof(mDATA), &tReadBytes, 0) || tReadBytes != sizeof(mDATA))
    {
        CloseHandle(hFile);
        return 0;
    }

    mDATA[124 - 1].mTotalNPCNum = 0;

    //ZONENPCINFODATA tDATA[350];
    //HANDLE hFile2 = CreateFileA( "G02_GINFO\\002.BIN", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );
    //if (hFile2)
    //{
    //    if (ReadFile(hFile2, tDATA, sizeof(mDATA), &tReadBytes, 0) && tReadBytes == sizeof(tDATA))
    //    {
    //        printf("mTotalNPCNum = %d\n", tDATA[337 - 1].mTotalNPCNum);
    //        for (int i = 0; i < MAX_NPC_OBJECT_NUM; i++) {
    //        }
    //
    //        memcpy(&mDATA[0], &tDATA[337 - 1], sizeof(ZONENPCINFODATA));
    //
    //    }
    //    CloseHandle(hFile2);
    //}

    return CloseHandle(hFile);
}

void ZONENPCINFO::Free()
{
}

int ZONENPCINFO::ReturnZoneNumber(int a2)
{
    int i; // [esp+4h] [ebp-8h]
    int j; // [esp+8h] [ebp-4h]
    for (i = 0; i < MAX_ZONE_NUMBER_NUM; ++i)
    {
        for (j = 0; j < mDATA[i].mTotalNPCNum; ++j)
        {
            if (mDATA[i].mNPCNumber[j] == a2)
                return i + 1;
        }
    }
    return 0;
}

int ZONENPCINFO::ReturnZoneCoord(int a2)
{
    float xCoord; // [esp+4h] [ebp-28h]
    int tZoneNumber; // [esp+10h] [ebp-1Ch]
    float tCoord[3]; // [esp+14h] [ebp-18h] BYREF
    int i; // [esp+24h] [ebp-8h]
    int j; // [esp+28h] [ebp-4h]

    for (i = 0; i < MAX_ZONE_NUMBER_NUM; ++i)
    {
        for (j = 0; j < mDATA[i].mTotalNPCNum; ++j)
        {
            if (mDATA[i].mNPCNumber[j] == a2)
            {
                tZoneNumber = i + 1;
                xCoord = mDATA[i].mNPCCoord[j][0];
                break;
            }
        }
        if (j < mDATA[i].mTotalNPCNum)
            break;
    }
    if (i == MAX_ZONE_NUMBER_NUM)
        return 0;
    mZONEMAININFO->GetZoneBoxInfo(tZoneNumber, tCoord);
    return int(xCoord - tCoord[0]);
}

int ZONENPCINFO::ReturnZoneCoord2(int a2)
{
    float zCoord;
    int tZoneNumber; // [esp+10h] [ebp-1Ch]
    float tCoord[3]; // [esp+14h] [ebp-18h] BYREF
    int i; // [esp+24h] [ebp-8h]
    int j; // [esp+28h] [ebp-4h]

    for (i = 0; i < MAX_ZONE_NUMBER_NUM; ++i)
    {
        for (j = 0; j < mDATA[i].mTotalNPCNum; ++j)
        {
            if (mDATA[i].mNPCNumber[j] == a2)
            {
                tZoneNumber = i + 1;
                zCoord = mDATA[i].mNPCCoord[j][2];
                break;
            }
        }
        if (j < mDATA[i].mTotalNPCNum)
            break;
    }
    if (i == MAX_ZONE_NUMBER_NUM)
        return 0;
    mZONEMAININFO->GetZoneBoxInfo(tZoneNumber, tCoord);
    return int(zCoord - tCoord[2]);
}
