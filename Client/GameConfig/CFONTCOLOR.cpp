#include "H01_Platform.h"


#pragma region FONTCOLOR
BOOL FONTCOLOR::Init( void )
{
    mDataNum = MAX_FONTCOLOR_NUM;
    mData[0] = D3DCOLOR_RGBA( 255, 255, 255, 255 );
    mData[1] = D3DCOLOR_RGBA( 255,   0,   0, 255 );
    mData[2] = D3DCOLOR_RGBA( 255, 255,   0, 255 );
    mData[3] = D3DCOLOR_RGBA(   0,   0, 255, 255 );
    //const D3DCOLOR a = D3DCOLOR_RGBA( 141, 207, 244, 255 );
    mData[4] = D3DCOLOR_RGBA( 0, 159, 98, 255 );
    mData[5] = D3DCOLOR_RGBA( 61, 17, 123, 255 );
    mData[6] = D3DCOLOR_RGBA( 179, 179, 179, 255 );
    mData[7] = D3DCOLOR_RGBA( 249, 205, 138, 255 );
    mData[8] = D3DCOLOR_RGBA( 141, 207, 244, 255 );
    mData[9] = 0xFF89CA9D;
    mData[10] = 0xFFFFF99D;
    mData[11] = 0xFFF4A0BD;
    mData[12] = 0xFFDF0029;
    mData[13] = 0xFF528413;
    mData[14] = 0xFFA8A400;
    mData[15] = 0xFF00693F;
    mData[16] = 0xFF006D69;
    mData[17] = 0xFF004477;
    mData[18] = 0xFF260751;
    mData[19] = 0xFF6D0026;
    mData[20] = 0xFFCBB99C;
    mData[21] = 0xFF332A29;
    mData[22] = 0xFF5B3714;
    mData[23] = 0xFFD19C2B;
    mData[24] = 0xFF8C388F;
    mData[25] = 0xFFF99E6C;
    mData[26] = 0xFF9999CC;
    mData[27] = 0xFFA6D59D;
    mData[28] = 0xFF8CE691;
    mData[29] = 0xFF3FBBEF;
    mData[30] = 0xFFC3FCB5;
    mData[31] = 0xFF3BB3FF;
    mData[32] = 0xFFF888FF;
    mData[33] = 0xFF7BDBFA;
    mData[34] = 0xFFFA9600;
    mData[35] = 0xFF8ACD9C;
    mData[36] = 0xFF00C078;
    mData[37] = 0xFFFFFB9C;
    mData[38] = 0xFFF7CF8C;
    mData[39] = 0xFF35E0FF;
    mData[40] = 0xFF33D899;
    mData[41] = 0xFFE6A3EA;
    mData[42] = 0xFFDDC4A0;
    mData[43] = 0xFFAAAAAA;
    mSystemColor[0] = 15;
    mSystemColor[1] = 1;
    mSystemColor[2] = 40;
    mSystemColor[3] = 39;
    mSystemColor[4] = 36;
    mSystemColor[5] = 37;
    mSystemColor[6] = 38;
    return TRUE;
}

void FONTCOLOR::Free( void )
{
}

D3DCOLOR FONTCOLOR::Return( int tDataNumber )
{
	if( ( tDataNumber < 1 ) || ( tDataNumber > mDataNum ) )
	{
		return D3DCOLOR_RGBA( 0, 0, 0, 255 );
	}
	return mData[( tDataNumber - 1 )];
}


