#include "H01_Platform.h"

#include <Core/ZlibScope.h>
ZlibScope zGSOCKET;

BOOL GSOCKET::CheckValidElement( int tArrayIndex )
{
    if ( !mDATA[tArrayIndex].mValue02 )
        return 1;
    if ( !mDATA[tArrayIndex].mType )
        return 1;
    if ( mDATA[tArrayIndex].mType < 1 || mDATA[tArrayIndex].mType > 46 )
        return 0;
    if ( mDATA[tArrayIndex].mValue01 < 0 && mDATA[tArrayIndex].mValue01 > 10000 )
        return 0;
    if ( mDATA[tArrayIndex].mType == 1 )
    {
        if ( mDATA[tArrayIndex].mValue02 < 1 || mDATA[tArrayIndex].mValue02 > 33 )
            return 0;
        if ( mDATA[tArrayIndex].mValue03 < 0 || mDATA[tArrayIndex].mValue03 > 400 )
            return 0;
        if ( mDATA[tArrayIndex].mValue04 < 0 || mDATA[tArrayIndex].mValue04 > 400 )
            return 0;
    }
    else if( mDATA[tArrayIndex].mType >= 2 && mDATA[tArrayIndex].mType <= 29 )
    {
        if ( mDATA[tArrayIndex].mValue02 < 1 || mDATA[tArrayIndex].mValue02 > 100 )
            return 0;
        if ( mDATA[tArrayIndex].mValue03 < 0 || mDATA[tArrayIndex].mValue03 > 1000 )
            return 0;
        if ( mDATA[tArrayIndex].mValue04 < 0 || mDATA[tArrayIndex].mValue04 > 1000 )
            return 0;
    }
    else if( mDATA[tArrayIndex].mType >= 30 && mDATA[tArrayIndex].mType <= 28 )
    {
        if ( mDATA[tArrayIndex].mValue02 < 1 || mDATA[tArrayIndex].mValue02 > 2)
            return 0;
        if ( mDATA[tArrayIndex].mValue03 < 0 || mDATA[tArrayIndex].mValue03 > 50)
            return 0;
        if ( mDATA[tArrayIndex].mValue04 )
        return 0;
    }
    else if ( mDATA[tArrayIndex].mType >= 39 && mDATA[tArrayIndex].mType <= 42 )
    {
        if ( mDATA[tArrayIndex].mValue02 < 1 || mDATA[tArrayIndex].mValue02 > 10 )
            return 0;
        if ( mDATA[tArrayIndex].mValue03 < 1 )
            return 0;
        if ( mDATA[tArrayIndex].mValue04 )
            return 0;
    }
    else if ( mDATA[tArrayIndex].mType >= 43 && mDATA[tArrayIndex].mType <= 46 )
    {
        if ( mDATA[tArrayIndex].mValue02 < 1 || mDATA[tArrayIndex].mValue02 > 10 )
            return 0;
        if (  mDATA[tArrayIndex].mValue03 < 6 )
            return 0;
        if (  mDATA[tArrayIndex].mValue04 )
            return 0;
    }
    return 1;
}

BOOL GSOCKET::Init()
{
    BOOL result = FALSE;
    int tArrayIndex;

    if (!zGSOCKET.Unpack005("G03_GDATA\\D01_GIMAGE2D\\005\\005_00010.IMG", &mDataNum, 2891, 0x24A6, 26, &mDATA))
        goto RET;

    for (tArrayIndex = 0; tArrayIndex < mDataNum; tArrayIndex++)
    {
        if (!GSOCKET::CheckValidElement(tArrayIndex))
            goto RET;
    }

    result = TRUE;

RET:

    return result;
}

void GSOCKET::Free()
{
    mDataNum = 0;
    //GlobalFree(mDATA);
    zGSOCKET.Free();
}

SOCKET_INFO* GSOCKET::Search(int tType, int tValue)
{
    int i;

    if (tType < 1 || tValue < 1)
        return 0;
    for (i = 0; i < 3000; i++)
    {
        if (mDATA[i].mType == tType && mDATA[i].mValue02 == tValue)
            return &mDATA[i];
    }
    return 0;
}
