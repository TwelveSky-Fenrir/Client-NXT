#include "H01_Platform.h"
#include "H07_GUI.h"

LRESULT EditBoxProcedure( HWND hWnd, UINT nMss, WPARAM wPrm, LPARAM lPrm )
{
    int index01;

	for( index01 = 0 ; index01 < MAX_EDITBOX_NUM ; index01++ )
	{
		if( hWnd == mEDITBOX->mDATA[index01] )
		{
			break;
		}
	}

	if( index01 == MAX_EDITBOX_NUM )
	{
		return 1;
	}
    
#if defined(USE_ITEM_LINK_V2)
    char tString[1000] = {0};
    int* ilink = &my.myItemLink.iIndex;
    if ( *ilink && index01 >= 4 )
    {
        tString[0] = tString[1] = tString[2] = tString[3] = 0;
        if ( nMss == WM_KEYDOWN && wPrm == VK_BACK )//Press Keyboard + Backspace = check
        {
            if ( mTRIBENOTICEUI->mActive )
            {
                //GetWindowTextA( mDATA[15], tString, 1000 );//tribe notice
            }
            else if ( mTRIBENOTIFYUI->mActive )
            {
                //GetWindowTextA( mDATA[20], tString, 1000 );//tribe notify
            }
            else if ( mGUILDUI->mActive )
            {
            }
            else
            {
                GetWindowTextA( mEDITBOX->mDATA[4], tString, 1000 );
            }
            if ( tString[0] != 'L' || tString[1] != 'i' || tString[2] != 'n' || tString[3] != 'k ')
            {
                *ilink = 0;
            }
        }
    }
#endif

    switch ( index01 )
    {
    case 0://login username
	    switch( nMss )
	    {
	    case WM_KEYDOWN :
		    switch( wPrm )
		    {
		    case VK_TAB :
                mEDITBOX->Set(2);
			    return 1;
            case VK_RETURN:
                mMAIN->mSubMode = 3;
                return 1;
		    }
		    break;
	    }
        break;

    //2023.07.11
    case 1://login password
	    switch( nMss )
	    {
	    case WM_KEYDOWN :
		    switch( wPrm )
		    {
		    case VK_TAB :
                mEDITBOX->Set(1);
			    return 1;
            case VK_RETURN:
                mMAIN->mSubMode = 3;
                return 1;
		    }
		    break;
	    }
        break;
    //2023.07.11

    case 3:
	    switch( nMss )
	    {
	    case WM_KEYDOWN :
		    switch( wPrm )
		    {
		    case VK_RETURN:
                mBASICUI->ProcessEnterForEditBox04();
			    return 1;
		    }
		    break;
	    }
        break;
    case 4:
	    switch( nMss )
	    {
	    case WM_KEYDOWN :
		    switch( wPrm )
		    {
		    case VK_TAB:
                mEDITBOX->Set(4);
			    return 1;
            case VK_RETURN:
                mBASICUI->ProcessEnterForEditBox05();
                return 1;
		    }
		    break;
	    }
        break;
    case 5:
	    switch( nMss )
	    {
	    case WM_KEYDOWN :
		    switch( wPrm )
		    {
            case VK_RETURN:
                mHELPUI->ProcessForSearchHelp();
                return 1;
		    }
		    break;
	    }
        break;
    case 7:
	    switch( nMss )
	    {
	    case WM_KEYDOWN :
		    switch( wPrm )
		    {
            case VK_RETURN:
                mGUILDUI->ProcessForGuildNotice();
                return 1;
		    }
		    break;
	    }
        break;
    case 8:
	    switch( nMss )
	    {
	    case WM_KEYDOWN :
		    switch( wPrm )
		    {
            case VK_RETURN:
                mEDITBOX->Set(10);
                return 1;
		    }
		    break;
	    }
        break;
    case 9:
	    switch( nMss )
	    {
	    case WM_KEYDOWN :
		    switch( wPrm )
		    {
            case VK_RETURN:
                mEDITBOX->Set(11);
                return 1;
		    }
		    break;
	    }
        break;
    case 10:
	    switch( nMss )
	    {
	    case WM_KEYDOWN :
		    switch( wPrm )
		    {
            case VK_RETURN:
                mEDITBOX->Set(12);
                return 1;
		    }
		    break;
	    }
        break;
    case 15:
	    switch( nMss )
	    {
	    case WM_KEYDOWN :
		    switch( wPrm )
		    {
            case VK_RETURN:
                mTRIBENOTICEUI->ProcessForTribeNotice();
                return 1;
		    }
		    break;
	    }
        break;
    }
    switch( nMss )
	{
	case WM_CONTEXTMENU :
		return 1;
	case WM_PASTE :
		if( mMYINFO->mUserSort < 1 && index01 != 14 )
            return 1;
        break;
	case WM_KEYDOWN :
		switch( wPrm )
		{
		case VK_END :
		case VK_HOME :
		case VK_UP :
		case VK_RIGHT :
		case VK_LEFT :
		case VK_DOWN :
			return 1;
		}
		break;
	}
    return CallWindowProcA( mEDITBOX->mEditBoxProc, hWnd, nMss, wPrm, lPrm );
}

EDITBOX::EDITBOX( void )
{
    int i;

    mDataIndex = 0;
    for ( i = 0; i < MAX_EDITBOX_NUM; i++ )
        mDATA[i] = 0;
}

BOOL EDITBOX::Init( void )
{
    int v1;
    int v2;
    int v3;
    int v4;
    int v5;
    int v6;
    int v7;
    int v8;
    int v9;
    int v10;
    int v11;
    int tX, tY;
    int index01;

    #define EDITBOX_BG_LOGIN    14
    #define EDITBOX_LOGIN_USERNAME      0
    #define EDITBOX_LOGIN_PASSWORD      1
    //#define EDITBOX_X_LOGIN           371
    //#define EDITBOX_Y_LOGIN           294
    //#define EDITBOX_INFO00_LOGIN    122
    //#define EDITBOX_INFO01_LOGIN    54
    //#define EDITBOX_INFO02_LOGIN    243
    //#define EDITBOX_INFO03_LOGIN    75
    //#define EDITBOX_INFO10_LOGIN    122
    //#define EDITBOX_INFO11_LOGIN    89
    //#define EDITBOX_INFO12_LOGIN    243
    //#define EDITBOX_INFO13_LOGIN    110

    #define EDITBOX_X_LOGIN         277
    #define EDITBOX_Y_LOGIN         301
    #define EDITBOX_INFO00_LOGIN    118
    #define EDITBOX_INFO01_LOGIN    54
    #define EDITBOX_INFO02_LOGIN    436
    #define EDITBOX_INFO03_LOGIN    74
    #define EDITBOX_INFO10_LOGIN    118
    #define EDITBOX_INFO11_LOGIN    90
    #define EDITBOX_INFO12_LOGIN    436
    #define EDITBOX_INFO13_LOGIN    110

    mMYINFO->AdjustScreenCoord(EDITBOX_BG_LOGIN, EDITBOX_X_LOGIN, EDITBOX_Y_LOGIN, &tX, &tY);
    mEditBoxInfo[EDITBOX_LOGIN_USERNAME][0] = tX + EDITBOX_INFO00_LOGIN;
    mEditBoxInfo[EDITBOX_LOGIN_USERNAME][1] = tY + EDITBOX_INFO01_LOGIN;
    mEditBoxInfo[EDITBOX_LOGIN_USERNAME][2] = tX + EDITBOX_INFO02_LOGIN;
    mEditBoxInfo[EDITBOX_LOGIN_USERNAME][3] = tY + EDITBOX_INFO03_LOGIN;
    mMYINFO->AdjustScreenCoord(EDITBOX_BG_LOGIN, EDITBOX_X_LOGIN, EDITBOX_Y_LOGIN, &tX, &tY);
    mEditBoxInfo[EDITBOX_LOGIN_PASSWORD][0] = tX + EDITBOX_INFO10_LOGIN;
    mEditBoxInfo[EDITBOX_LOGIN_PASSWORD][1] = tY + EDITBOX_INFO11_LOGIN;
    mEditBoxInfo[EDITBOX_LOGIN_PASSWORD][2] = tX + EDITBOX_INFO12_LOGIN;
    mEditBoxInfo[EDITBOX_LOGIN_PASSWORD][3] = tY + EDITBOX_INFO13_LOGIN;
    tX = mMYINFO->mScreenXSize - 335;
    tY = 73;
    mEditBoxInfo[2][0] = mMYINFO->mScreenXSize - 335 + 113;
    mEditBoxInfo[2][1] = tY + 48;
    mEditBoxInfo[2][2] = tX + 212;
    mEditBoxInfo[2][3] = tY + 70;
    tX = 0;
    tY = mMYINFO->mScreenYSize - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[50]);
    mEditBoxInfo[3][0] = tX + 67;
    mEditBoxInfo[3][1] = tY + 20;
    mEditBoxInfo[3][2] = tX + 179;
    mEditBoxInfo[3][3] = tY + 36;
    tX = 0;
    tY = mMYINFO->mScreenYSize - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[50]);
    mEditBoxInfo[4][0] = tX + 3;
    mEditBoxInfo[4][1] = tY + 3;
    mEditBoxInfo[4][2] = tX + 374;
    mEditBoxInfo[4][3] = tY + 16;
    mMYINFO->AdjustScreenCoord(2019, 0, 0, &tX, &tY);
    mEditBoxInfo[5][0] = tX + 686;
    mEditBoxInfo[5][1] = tY + 141;
    mEditBoxInfo[5][2] = tX + 849;
    mEditBoxInfo[5][3] = tY + 158;
    mMYINFO->AdjustScreenCoord(760, 387, 334, &tX, &tY);
    mEditBoxInfo[6][0] = tX + 71;
    mEditBoxInfo[6][1] = tY + 71;
    mEditBoxInfo[6][2] = tX + 152;
    mEditBoxInfo[6][3] = tY + 86;
    mMYINFO->AdjustScreenCoord(834, 316, 335, &tX, &tY);
    mEditBoxInfo[7][0] = tX + 16;
    mEditBoxInfo[7][1] = tY + 43;
    mEditBoxInfo[7][2] = tX + 374;
    mEditBoxInfo[7][3] = tY + 55;
    mMYINFO->AdjustScreenCoord(840, 351, 298, &tX, &tY);
    mEditBoxInfo[8][0] = tX + 11;
    mEditBoxInfo[8][1] = tY + 43;
    mEditBoxInfo[8][2] = tX + 310;
    mEditBoxInfo[8][3] = tY + 55;
    mMYINFO->AdjustScreenCoord(840, 351, 298, &tX, &tY);
    mEditBoxInfo[9][0] = tX + 11;
    mEditBoxInfo[9][1] = tY + 68;
    mEditBoxInfo[9][2] = tX + 310;
    mEditBoxInfo[9][3] = tY + 80;
    mMYINFO->AdjustScreenCoord(840, 351, 298, &tX, &tY);
    mEditBoxInfo[10][0] = tX + 11;
    mEditBoxInfo[10][1] = tY + 93;
    mEditBoxInfo[10][2] = tX + 310;
    mEditBoxInfo[10][3] = tY + 105;
    mMYINFO->AdjustScreenCoord(840, 351, 298, &tX, &tY);
    mEditBoxInfo[11][0] = tX + 11;
    mEditBoxInfo[11][1] = tY + 118;
    mEditBoxInfo[11][2] = tX + 310;
    mEditBoxInfo[11][3] = tY + 130;
    mMYINFO->AdjustScreenCoord(956, 435, 444, &tX, &tY);
    mEditBoxInfo[12][0] = tX + 112;
    mEditBoxInfo[12][1] = tY + 18;
    mEditBoxInfo[12][2] = tX + 134;
    mEditBoxInfo[12][3] = tY + 30;
    mMYINFO->AdjustScreenCoord(299, 764, 182, &tX, &tY);
    v1 = tX + 23;
    tX = v1 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[669]);
    mEditBoxInfo[EDIT14_PSHOP_NAME-1][0] = tX + 40;
    mEditBoxInfo[EDIT14_PSHOP_NAME-1][1] = tY + 11;
    mEditBoxInfo[EDIT14_PSHOP_NAME-1][2] = tX + 196;
    mEditBoxInfo[EDIT14_PSHOP_NAME-1][3] = tY + 25;
    v2 = mMYINFO->mScreenXSize / 2;
    tX = v2 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1928]) / 2;
    v3 = mMYINFO->mScreenYSize / 2;
    tY = v3 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[1928]) / 2;
    mEditBoxInfo[14][0] = tX + 55;
    mEditBoxInfo[14][1] = tY + 49;
    mEditBoxInfo[14][2] = tX + 334;
    mEditBoxInfo[14][3] = tY + 68;
    v4 = mMYINFO->mScreenXSize / 2;
    tX = v4 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1602]) / 2;
    tY = mMYINFO->mScreenYSize - 160;
    mEditBoxInfo[15][0] = tX + 7;
    mEditBoxInfo[15][1] = tY + 40;
    mEditBoxInfo[15][2] = tX + 383;
    mEditBoxInfo[15][3] = tY + 56;
    v5 = mMYINFO->mScreenXSize / 2;
    tX = v5 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1593]) / 2;
    v6 = mMYINFO->mScreenYSize / 2;
    tY = v6 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[1593]) / 2;
    mEditBoxInfo[16][0] = tX + 71;
    mEditBoxInfo[16][1] = tY + 92;
    mEditBoxInfo[16][2] = tX + 163;
    mEditBoxInfo[16][3] = tY + 110;
    v7 = mMYINFO->mScreenXSize / 2;
    tX = v7 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[1359]) / 2;
    v8 = mMYINFO->mScreenYSize / 2;
    tY = v8 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[1359]) / 2;
    mEditBoxInfo[17][0] = tX + 88;
    mEditBoxInfo[17][1] = tY + 31;
    mEditBoxInfo[17][2] = tX + 178;
    mEditBoxInfo[17][3] = tY + 47;
    v9 = mMYINFO->mScreenXSize / 2;
    tX = v9 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2998]) / 2;
    v10 = mMYINFO->mScreenYSize / 2;
    tY = v10 - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2998]) / 2;
    mEditBoxInfo[18][0] = tX + 112;
    mEditBoxInfo[18][1] = tY + 66;
    mEditBoxInfo[18][2] = tX + 412;
    mEditBoxInfo[18][3] = tY + 86;
    mMYINFO->AdjustScreenCoord(3420, 270, 182, &tX, &tY);
    mEditBoxInfo[19][0] = tX + 35;
    mEditBoxInfo[19][1] = tY + 279;
    mEditBoxInfo[19][2] = tX + 252;
    mEditBoxInfo[19][3] = tY + 295;
    v11 = mMYINFO->mScreenXSize / 2;
    tX = v11 - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3587]) / 2;
    tY = mMYINFO->mScreenYSize - 160;
    mEditBoxInfo[20][0] = tX + 7;
    mEditBoxInfo[20][1] = tY + 40;
    mEditBoxInfo[20][2] = tX + 383;
    mEditBoxInfo[20][3] = tY + 56;
    mDataIndex = 0;

    for( index01 = 0 ; index01 < MAX_EDITBOX_NUM ; index01++ )
    {
        mDATA[index01] = CreateWindowExA( WS_EX_WINDOWEDGE, "edit", NULL, 
            ( WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL ), 
            mEditBoxInfo[index01][0], mEditBoxInfo[index01][1], mEditBoxInfo[index01][2] - mEditBoxInfo[index01][0] + 1, mEditBoxInfo[index01][3] - mEditBoxInfo[index01][1] + 1, 
            mApp->hMainWindow, (HMENU)(index01 + 1), 
            mApp->hMainInstance, 0 
        );
		if( mDATA[index01] == NULL )
		{
			return FALSE;
		}
        ShowWindow( mDATA[index01], SW_HIDE );

        switch ( index01 )
        {
            case 0:
                SendMessageA( mDATA[index01], EM_LIMITTEXT, ( MAX_USER_ID_LENGTH - 1 ), 0 );
                mEditBoxProc = (WNDPROC) SetWindowLongA( mDATA[index01], GWL_WNDPROC, (LONG) EditBoxProcedure );
                if( mEditBoxProc == NULL )
			    {
				    return FALSE;
			    }
                break;
            case 1:
                SendMessageA( mDATA[index01], EM_LIMITTEXT, ( MAX_USER_PW_LENGTH - 1 ), 0 );
                
                mEditBoxProc = (WNDPROC) SetWindowLongA( mDATA[index01], GWL_WNDPROC, (LONG) EditBoxProcedure );
                if( mEditBoxProc == NULL )
			    {
				    return FALSE;
			    }
                break;
            case 2:
                SendMessageA( mDATA[index01], EM_LIMITTEXT, ( MAX_AVATAR_NAME_LENGTH - 1 ), 0 );
                mEditBoxProc = (WNDPROC) SetWindowLongA( mDATA[index01], GWL_WNDPROC, (LONG) EditBoxProcedure );
                if( mEditBoxProc == NULL )
			    {
				    return FALSE;
			    }
                break;
            case 3:
                SendMessageA( mDATA[index01], EM_LIMITTEXT, ( MAX_AVATAR_NAME_LENGTH - 1 ), 0 );
                mEditBoxProc = (WNDPROC) SetWindowLongA( mDATA[index01], GWL_WNDPROC, (LONG) EditBoxProcedure );
                if( mEditBoxProc == NULL )
			    {
				    return FALSE;
			    }
                break;
            case 4:
                SendMessageA( mDATA[index01], EM_LIMITTEXT, ( MAX_CHAT_CONTENT_LENGTH - 1 ), 0 );
                mEditBoxProc = (WNDPROC) SetWindowLongA( mDATA[index01], GWL_WNDPROC, (LONG) EditBoxProcedure );
                if( mEditBoxProc == NULL )
			    {
				    return FALSE;
			    }
                break;
            case 5:
                SendMessageA( mDATA[index01], EM_LIMITTEXT, 12u, 0 );
                mEditBoxProc = (WNDPROC) SetWindowLongA( mDATA[index01], GWL_WNDPROC, (LONG) EditBoxProcedure );
                if( mEditBoxProc == NULL )
			    {
				    return FALSE;
			    }
                break;
            case 6:
                SendMessageA( mDATA[index01], EM_LIMITTEXT, 12u, 0 );
                mEditBoxProc = (WNDPROC) SetWindowLongA( mDATA[index01], GWL_WNDPROC, (LONG) EditBoxProcedure );
                if( mEditBoxProc == NULL )
			    {
				    return FALSE;
			    }
                break;
            case 7:
                SendMessageA( mDATA[index01], EM_LIMITTEXT, ( MAX_CHAT_CONTENT_LENGTH - 1 ), 0 );
                mEditBoxProc = (WNDPROC) SetWindowLongA( mDATA[index01], GWL_WNDPROC, (LONG) EditBoxProcedure );
                if( mEditBoxProc == NULL )
			    {
				    return FALSE;
			    }
                break;
            case 8:
                SendMessageA( mDATA[index01], EM_LIMITTEXT, 50u, 0 );
                mEditBoxProc = (WNDPROC) SetWindowLongA( mDATA[index01], GWL_WNDPROC, (LONG) EditBoxProcedure );
                if( mEditBoxProc == NULL )
			    {
				    return FALSE;
			    }
                break;
            case 9:
                SendMessageA( mDATA[index01], EM_LIMITTEXT, 50u, 0 );
                mEditBoxProc = (WNDPROC) SetWindowLongA( mDATA[index01], GWL_WNDPROC, (LONG) EditBoxProcedure );
                if( mEditBoxProc == NULL )
			    {
				    return FALSE;
			    }
                break;
            case 10:
                SendMessageA( mDATA[index01], EM_LIMITTEXT, 50u, 0 );
                mEditBoxProc = (WNDPROC) SetWindowLongA( mDATA[index01], GWL_WNDPROC, (LONG) EditBoxProcedure );
                if( mEditBoxProc == NULL )
			    {
				    return FALSE;
			    }
                break;
            case 11:
                SendMessageA( mDATA[index01], EM_LIMITTEXT, 50u, 0 );
                mEditBoxProc = (WNDPROC) SetWindowLongA( mDATA[index01], GWL_WNDPROC, (LONG) EditBoxProcedure );
                if( mEditBoxProc == NULL )
			    {
				    return FALSE;
			    }
                break;
            case 12:
                SendMessageA( mDATA[index01], EM_LIMITTEXT, 4u, 0 );
                mEditBoxProc = (WNDPROC) SetWindowLongA( mDATA[index01], GWL_WNDPROC, (LONG) EditBoxProcedure );
                if( mEditBoxProc == NULL )
			    {
				    return FALSE;
			    }
                break;
            case 13:
                SendMessageA( mDATA[index01], EM_LIMITTEXT, ( MAX_PSHOP_NAME_LENGTH - 1 ), 0);
                mEditBoxProc = (WNDPROC) SetWindowLongA( mDATA[index01], GWL_WNDPROC, (LONG) EditBoxProcedure );
                if( mEditBoxProc == NULL )
			    {
				    return FALSE;
			    }
                break;
            case 14:
                SendMessageA( mDATA[index01], EM_LIMITTEXT, 32u, 0 );
                mEditBoxProc = (WNDPROC) SetWindowLongA( mDATA[index01], GWL_WNDPROC, (LONG) EditBoxProcedure );
                if( mEditBoxProc == NULL )
			    {
				    return FALSE;
			    }
                break;
            case 15:
                SendMessageA( mDATA[index01], EM_LIMITTEXT, ( MAX_CHAT_CONTENT_LENGTH - 1 ), 0 );
                mEditBoxProc = (WNDPROC) SetWindowLongA( mDATA[index01], GWL_WNDPROC, (LONG) EditBoxProcedure );
                if( mEditBoxProc == NULL )
			    {
				    return FALSE;
			    }
                break;
            case 16:
                SendMessageA( mDATA[index01], EM_LIMITTEXT, 12u, 0 );
                mEditBoxProc = (WNDPROC) SetWindowLongA( mDATA[index01], GWL_WNDPROC, (LONG) EditBoxProcedure );
                if( mEditBoxProc == NULL )
			    {
				    return FALSE;
			    }
                break;
            case 17:
                SendMessageA( mDATA[index01], EM_LIMITTEXT, 12u, 0 );
                mEditBoxProc = (WNDPROC) SetWindowLongA( mDATA[index01], GWL_WNDPROC, (LONG) EditBoxProcedure );
                if( mEditBoxProc == NULL )
			    {
				    return FALSE;
			    }
                break;
            case 18:
                SendMessageA( mDATA[index01], EM_LIMITTEXT, 48u, 0 );
                mEditBoxProc = (WNDPROC) SetWindowLongA( mDATA[index01], GWL_WNDPROC, (LONG) EditBoxProcedure );
                if( mEditBoxProc == NULL )
			    {
				    return FALSE;
			    }
                break;
            case 19:
                SendMessageA( mDATA[index01], EM_LIMITTEXT, 24u, 0 );
                mEditBoxProc = (WNDPROC) SetWindowLongA( mDATA[index01], GWL_WNDPROC, (LONG) EditBoxProcedure );
                if( mEditBoxProc == NULL )
			    {
				    return FALSE;
			    }
                break;
        }
    }
    return TRUE;
}

void EDITBOX::Free( void )
{
    int index01;

	mDataIndex = 0;
	for( index01 = 0 ; index01 < MAX_EDITBOX_NUM ; index01++ )
	{
		if( mDATA[index01] )
		{
			DestroyWindow( mDATA[index01] );
            mDATA[index01] = NULL;
		}
	}
}

void EDITBOX::Set( int tDataIndex )
{
    if ( tDataIndex >= 0 && tDataIndex <= MAX_EDITBOX_NUM )
    {
	    mDataIndex = tDataIndex;
	    if( mDataIndex == 0 )
	    {
		    SetFocus( mApp->hMainWindow );
		    return;
	    }
	    SetFocus( mDATA[( mDataIndex - 1 )] );
    }
}


void EDITBOX::SetMatch( int tDataIndex, int tSetIndex )
{
    if( mDataIndex == tDataIndex )
        Set( tSetIndex );
}

void EDITBOX::SetStringAndFocus( int type, int tDataIndex, __in_opt LPCVOID lpString )
{
    Set( tDataIndex );

    if( type == 0)
        SetStringA( mDataIndex, (LPCSTR)lpString );
    else
        SetStringW( mDataIndex, (LPCWSTR)lpString );
}

void EDITBOX::SetStringAndFocusA( int tDataIndex, __in_opt LPCSTR lpString )
{
    SetStringAndFocus( 0, tDataIndex, (LPCVOID)lpString );
}

void EDITBOX::SetStringAndFocusW( int tDataIndex, __in_opt LPCWSTR lpString )
{
    SetStringAndFocus( 1, tDataIndex, (LPCVOID)lpString );
}

BOOL EDITBOX::IsIn( BOOL tSetFocus, int tDataIndex, int mX, int mY )
{    
    if( !IsValid(tDataIndex) )
		return FALSE;

    int sDataIndex = tDataIndex - 1;
    if ( mX > mEDITBOX->mEditBoxInfo[sDataIndex][0] && mX < mEDITBOX->mEditBoxInfo[sDataIndex][2] && mY > mEDITBOX->mEditBoxInfo[sDataIndex][1] && mY < mEDITBOX->mEditBoxInfo[sDataIndex][3] )
    {
        if ( tSetFocus )
        {
            Set( tDataIndex );
        }
        return TRUE;
    }

    return FALSE;
}


BOOL EDITBOX::IsCurrent( int tDataIndex )
{
    return mDataIndex == (tDataIndex - 1);
}

BOOL EDITBOX::IsValid( int tDataIndex )
{
	if( ( tDataIndex < 0 ) || ( tDataIndex > MAX_EDITBOX_NUM ) )
	{
		return FALSE;
	}
    return TRUE;
}

BOOL EDITBOX::GetString( int type, int tDataIndex, __out_ecount(nMaxCount) LPVOID lpString, __in int nMaxCount )
{
    if (type == 0)
    {
        LPSTR lpString2 = (LPSTR)lpString;
        if (lpString2)
            lpString2[0] = '\0';
    }
    else
    {
        LPWSTR lpString2 = (LPWSTR)lpString;
        if (lpString2) {
            lpString2[0] = '\0';
            lpString2[1] = '\0';
        }
    }

	if( !IsValid( tDataIndex ) )
		return FALSE;

    if (type == 0)
	    return GetWindowTextA( mDATA[tDataIndex - 1], (LPSTR)lpString, nMaxCount );

    return GetWindowTextW( mDATA[tDataIndex - 1], (LPWSTR)lpString, nMaxCount );
}
BOOL EDITBOX::GetStringA( int tDataIndex, __out_ecount(nMaxCount) LPSTR lpString, __in int nMaxCount )
{
	return GetString( 0, tDataIndex, lpString, nMaxCount );
}
BOOL EDITBOX::GetStringW( int tDataIndex, __out_ecount(nMaxCount) LPWSTR lpString, __in int nMaxCount )
{
	return GetString( 1, tDataIndex, lpString, nMaxCount );
}

BOOL EDITBOX::SetString( int type, int tDataIndex, __in_opt LPCVOID lpString )
{
	if( !IsValid( tDataIndex ) )
		return FALSE;

    if( type == 0 )
        return SetWindowTextA( mDATA[tDataIndex - 1], (LPCSTR)lpString );

	return SetWindowTextW( mDATA[tDataIndex - 1], (LPCWSTR)lpString );
}
BOOL EDITBOX::SetStringA( int tDataIndex, __in_opt LPCSTR lpString )
{
	return SetString( 0, tDataIndex, lpString );
}
BOOL EDITBOX::SetStringW( int tDataIndex, __in_opt LPCWSTR lpString )
{
	return SetString( 1, tDataIndex, lpString );
}

LRESULT EDITBOX::SendMsg( int type, int tDataIndex, __in UINT Msg, __in WPARAM wParam, __in LPARAM lParam )
{
	if( !IsValid( tDataIndex ) )
		return FALSE;

    if( type == 0 )
        return SendMessageA( mDATA[tDataIndex - 1], Msg, wParam, lParam );

    return SendMessageW( mDATA[tDataIndex - 1], Msg, wParam, lParam );
}
LRESULT EDITBOX::SendMsgA( int tDataIndex, __in UINT Msg, __in WPARAM wParam, __in LPARAM lParam )
{
    return SendMsg( 0, tDataIndex, Msg, wParam, lParam );
}
LRESULT EDITBOX::SendMsgW( int tDataIndex, __in UINT Msg, __in WPARAM wParam, __in LPARAM lParam )
{
    return SendMsg( 1, tDataIndex, Msg, wParam, lParam );
}
