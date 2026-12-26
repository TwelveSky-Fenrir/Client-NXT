#include "H01_Platform.h"
#include "safestring.h"

#include <Core/ZlibScope.h>
ZlibScope zQUEST;

BOOL QUEST::CheckValidElement( int tArrayIndex )
{
    int i; // [esp+4h] [ebp-8h]
    int j; // [esp+4h] [ebp-8h]
    int k; // [esp+4h] [ebp-8h]
    int l; // [esp+4h] [ebp-8h]
    int n; // [esp+4h] [ebp-8h]
    int jj; // [esp+4h] [ebp-8h]
    int ll; // [esp+4h] [ebp-8h]
    int nn; // [esp+4h] [ebp-8h]
    int i2; // [esp+4h] [ebp-8h]
    int i4; // [esp+4h] [ebp-8h]
    int i6; // [esp+4h] [ebp-8h]
    int i8; // [esp+4h] [ebp-8h]
    int i10; // [esp+4h] [ebp-8h]
    int m; // [esp+8h] [ebp-4h]
    int ii; // [esp+8h] [ebp-4h]
    int kk; // [esp+8h] [ebp-4h]
    int mm; // [esp+8h] [ebp-4h]
    int i1; // [esp+8h] [ebp-4h]
    int i3; // [esp+8h] [ebp-4h]
    int i5; // [esp+8h] [ebp-4h]
    int i7; // [esp+8h] [ebp-4h]
    int i9; // [esp+8h] [ebp-4h]
    int i11; // [esp+8h] [ebp-4h]

    if ( !strcmp(mDATA[tArrayIndex].qSubject, aEmptyChar) )
        return 1;
    if ( mDATA[tArrayIndex].qIndex < 1 || mDATA[tArrayIndex].qIndex > 1000 )
        return 0;
    if ( mDATA[tArrayIndex].qIndex != tArrayIndex + 1 )
        return 0;
    for ( i = 0; i < 51 && mDATA[tArrayIndex].qSubject[i]; ++i )
        ;
    if ( i == 51 )
        return 0;
    if ( mDATA[tArrayIndex].qCategory < 1 || mDATA[tArrayIndex].qCategory > 4 )
        return 0;
    if ( mDATA[tArrayIndex].qStep < 1 || mDATA[tArrayIndex].qStep > 1000 )
        return 0;
    if ( mDATA[tArrayIndex].qLevel < 1 || mDATA[tArrayIndex].qLevel > 145 )
        return 0;
    if ( mDATA[tArrayIndex].qType < 1 || mDATA[tArrayIndex].qType > 2 )
        return 0;
    if ( mDATA[tArrayIndex].qSort < 1 || mDATA[tArrayIndex].qSort > 8 )
        return 0;
    if ( mDATA[tArrayIndex].qSummonInfo[0] < 0 || mDATA[tArrayIndex].qSummonInfo[0] > 200 )
        return 0;
    if ( mDATA[tArrayIndex].qStartNPCNumber < 1 || mDATA[tArrayIndex].qStartNPCNumber > 500 )
        return 0;
    for ( j = 0; j < 5; ++j )
    {
        if ( mDATA[tArrayIndex].qKeyNPCNumber[j] < 0 || mDATA[tArrayIndex].qKeyNPCNumber[j] > 500 )
            return 0;
    }
    if ( mDATA[tArrayIndex].qEndNPCNumber < 1 || mDATA[tArrayIndex].qEndNPCNumber > 500 )
        return 0;
    for ( k = 0; k < 3; ++k )
    {
        if ( mDATA[tArrayIndex].qReward[k][0] < 1 || mDATA[tArrayIndex].qReward[k][0] > 6 )
            return 0;
        if ( mDATA[tArrayIndex].qReward[k][1] < 0 || mDATA[tArrayIndex].qReward[k][1] > 100000000 )
            return 0;
    }
    if ( mDATA[tArrayIndex].qNextIndex < 0 || mDATA[tArrayIndex].qNextIndex > 1000 )
        return 0;
    for ( l = 0; l < 15; ++l )
    {
        for ( m = 0; m < 51 && mDATA[tArrayIndex].qStartSpeech[l][m]; ++m )
            ;
        if ( m == 51 )
            return 0;
    }
    for ( n = 0; n < 15; ++n )
    {
        for ( ii = 0; ii < 51 && mDATA[tArrayIndex].qHurrySpeech[n][ii]; ++ii )
            ;
        if ( ii == 51 )
            return 0;
    }
    for ( jj = 0; jj < 15; ++jj )
    {
        for ( kk = 0; kk < 51 && mDATA[tArrayIndex].qProcessSpeech1[jj][kk]; ++kk )
            ;
        if ( kk == 51 )
            return 0;
    }
    for ( ll = 0; ll < 15; ++ll )
    {
        for ( mm = 0; mm < 51 && mDATA[tArrayIndex].qProcessSpeech2[ll][mm]; ++mm )
            ;
        if ( mm == 51 )
            return 0;
    }
    for ( nn = 0; nn < 15; ++nn )
    {
        for ( i1 = 0; i1 < 51 && mDATA[tArrayIndex].qProcessSpeech3[nn][i1]; ++i1 )
            ;
        if ( i1 == 51 )
            return 0;
    }
    for ( i2 = 0; i2 < 15; ++i2 )
    {
        for ( i3 = 0; i3 < 51 && mDATA[tArrayIndex].qProcessSpeech4[i2][i3]; ++i3 )
            ;
        if ( i3 == 51 )
            return 0;
    }
    for ( i4 = 0; i4 < 15; ++i4 )
    {
        for ( i5 = 0; i5 < 51 && mDATA[tArrayIndex].qProcessSpeech5[i4][i5]; ++i5 )
            ;
        if ( i5 == 51 )
            return 0;
    }
    for ( i6 = 0; i6 < 15; ++i6 )
    {
        for ( i7 = 0; i7 < 51 && mDATA[tArrayIndex].qSuccessSpeech[i6][i7]; ++i7 )
            ;
        if ( i7 == 51 )
            return 0;
    }
    for ( i8 = 0; i8 < 15; ++i8 )
    {
        for ( i9 = 0; i9 < 51 && mDATA[tArrayIndex].qFailureSpeech[i8][i9]; ++i9 )
            ;
        if ( i9 == 51 )
            return 0;
    }
    for ( i10 = 0; i10 < 15; ++i10 )
    {
        for ( i11 = 0; i11 < 51 && mDATA[tArrayIndex].qCallSpeech[i10][i11]; ++i11 )
            ;
        if ( i11 == 51 )
            return 0;
    }
    return 1;
}

BOOL QUEST::Init( void )
{
    BOOL result = FALSE;
    int tArrayIndex;

    char* img = ImgHelper(5, 6);

    if (!zQUEST.Unpack005(img, &mDataNum, 1000, 0, 4, &mDATA))
        goto RET;

    for (tArrayIndex = 0; tArrayIndex < mDataNum; tArrayIndex++)
    {
        if (!QUEST::CheckValidElement(tArrayIndex))
            goto RET;
    }

    result = TRUE;

RET:

    free(img);

    return result;
}

void QUEST::Free( void )
{
    mDataNum = 0;
    //GlobalFree(mDATA);
    zQUEST.Free();
}

QUEST_INFO * QUEST::Search( int qTribe, int qStep )
{
	int index01;

	for( index01 = 0 ; index01 < mDataNum ; index01++ )
	{
		if( IsEmptyString( mDATA[index01].qSubject ) )
		{
			continue;
		}
		if( ( mDATA[index01].qCategory == ( qTribe + 1 ) ) && ( mDATA[index01].qStep == qStep ) )
		{
			return &mDATA[index01];
		}
	}
	return NULL;
}

int QUEST::ReturnMaxStep( int qTribe )
{
    int index01;

    for ( index01 = 0; index01 < mDataNum; ++index01 )
    {
		if( IsEmptyString( mDATA[index01].qSubject ) )
		{
			continue;
		}
		if( ( mDATA[index01].qCategory == ( qTribe + 1 ) ) && ( !mDATA[index01].qNextIndex ) )
		{
			return mDATA[index01].qStep;
		}
    }
    return 0;
}
