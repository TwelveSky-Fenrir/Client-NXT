#include "H01_Platform.h"

#include <Core/ZlibScope.h>
ZlibScope zHELP;

BOOL HELP::CheckValidElement( int tArrayIndex )
{
    int i;
    int j;

    if (!mDATA[tArrayIndex].hIndex)
        return 1;
    if (mDATA[tArrayIndex].hIndex < 1 || mDATA[tArrayIndex].hIndex > 999)
        return 0;
    if (mDATA[tArrayIndex].hIndex != tArrayIndex + 1)
        return 0;
    for (i = 0; i < 5; ++i)
    {
        for (j = 0; j < 13 && mDATA[tArrayIndex].hKeyword[i][j]; ++j)
            ;
        if (j == 13)
            return 0;
    }
    if (mDATA[tArrayIndex].hTribe < 1 || mDATA[tArrayIndex].hTribe > 4)
        return 0;
    if (mDATA[tArrayIndex].hLevel >= 1 && mDATA[tArrayIndex].hLevel <= 145)
        return mDATA[tArrayIndex].h2DImage >= 1 && mDATA[tArrayIndex].h2DImage <= 999;
    return 0;
}

BOOL HELP::Init()
{
    BOOL result = FALSE;
    int tArrayIndex;

    if (!zHELP.Unpack005("G03_GDATA\\D01_GIMAGE2D\\005\\005_00007.IMG", &mDataNum, 999, 0, 4, &mDATA))
        goto RET;

    for (tArrayIndex = 0; tArrayIndex < mDataNum; tArrayIndex++)
    {
        if (!CheckValidElement(tArrayIndex))
            goto RET;
    }

    result = TRUE;

RET:

    return result;
}

void HELP::Free()
{
    mDataNum = 0;
    //GlobalFree(mDATA);
    zHELP.Free();
}

HELP_INFO *HELP::Search( int hIndex )
{
    if ( hIndex < 1 || hIndex > mDataNum )
        return 0;
    if ( mDATA[hIndex - 1].hIndex )
        return &mDATA[hIndex - 1];
    return 0;
}

HELP_INFO *HELP::Search2( int hTribe, char *hKeyword )
{
    int i; // [esp+4h] [ebp-8h]
    int j; // [esp+8h] [ebp-4h]

    for ( i = 0; i < mDataNum; ++i )
    {
        if ( mDATA[i].hIndex && mDATA[i].hTribe - 1 == hTribe )
        {
            for ( j = 0; j < 5; ++j )
            {
                if ( !_stricmp(mDATA[i].hKeyword[j], hKeyword) )
                    return &mDATA[i];
            }
        }
    }
    return 0;
}

int HELP::ReturnHelpConditionEffectForEnterZone(int a2, int a3, int a4)
{
    int i; // [esp+4h] [ebp-4h]

    if (a3 != 1 || a4)
        return 0;
    for (i = 0; i < mDataNum; ++i)
    {
        if (mDATA[i].hIndex && mDATA[i].hTribe - 1 == a2 && mDATA[i].hLevel == 1)
            return mDATA[i].hIndex;
    }
    return 0;
}

int HELP::ReturnHelpConditionEffectForLevelUp( int a2, int a3 )
{
    int i; // [esp+4h] [ebp-4h]

    for ( i = 0; i < mDataNum; ++i )
    {
        if ( mDATA[i].hIndex && mDATA[i].hTribe - 1 == a2 && mDATA[i].hLevel == a3 )
            return mDATA[i].hIndex;
    }
    return 0;
}

int HELP::ReturnMaxHelpNum( int a2 )
{
    int i; // [esp+4h] [ebp-8h]
    int v4; // [esp+8h] [ebp-4h]

    v4 = 0;
    for ( i = 0; i < mDataNum; ++i )
    {
        if ( mDATA[i].hIndex )
        {
            if ( mDATA[i].hTribe - 1 == a2 )
                ++v4;
        }
    }
    return v4;
}

int HELP::ReturnPresentHelpNum( int a2, int a3 )
{
    int i; // [esp+4h] [ebp-8h]
    int v5; // [esp+8h] [ebp-4h]

    v5 = 0;
    for ( i = 0; i < a3; ++i )
    {
        if ( mDATA[i].hIndex )
        {
            if ( mDATA[i].hTribe - 1 == a2 )
                ++v5;
        }
    }
    return v5;
}

int HELP::ReturnFirstHelpIndex( int a2 )
{
    int i; // [esp+4h] [ebp-4h]

    for ( i = 0; i < mDataNum; ++i )
    {
        if ( mDATA[i].hIndex && mDATA[i].hTribe - 1 == a2 )
            return mDATA[i].hIndex;
    }
    return 0;
}

int HELP::ReturnPreviousHelpIndex( int a2, int a3 )
{
    int i; // [esp+4h] [ebp-8h]
    int v5; // [esp+8h] [ebp-4h]

    v5 = a3;
    for ( i = a3 - 2; i >= 0; --i )
    {
        if ( mDATA[i].hIndex && mDATA[i].hTribe - 1 == a2 )
            return mDATA[i].hIndex;
    }
    return v5;
}

int HELP::ReturnNextHelpIndex( int a2, int a3 )
{
    int i; // [esp+4h] [ebp-8h]
    int v5; // [esp+8h] [ebp-4h]

    v5 = a3;
    for ( i = a3; i < mDataNum; ++i )
    {
        if ( mDATA[i].hIndex && mDATA[i].hTribe - 1 == a2 )
            return mDATA[i].hIndex;
    }
    return v5;
}
