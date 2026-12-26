#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region BOARDUI

BOOL BOARDUI::Init( void )
{
    int i;

    for ( i = 0; i < ARRAYSIZE(bIsClick); i++ )
        bIsClick[i] = 0;
    return 1;
}

void BOARDUI::Free( void )
{
}

void BOARDUI::InitForEnterZone( void )
{
    Init();
}

void BOARDUI::Set( int tBoardType, int tBoardIndex, char *tString01, char *tString02 )
{
    if ( tBoardType >= 0 && tBoardType <= 12 )
    {
        bIsClick[tBoardType] = 1;
        int len = sizeof(mString02) - 1;
        memset( mString02, 0, sizeof(mString02) );
        strncpy( mString01[tBoardType], tString01, len );
        strncpy( mString02, tString02, len );
        mString01[tBoardType][len] = '\0';
        mString02[len] = '\0';
        mUpdateForBoard[tBoardType] = mApp->hPresentElapsedSeconds;
        if ( tBoardType == 12 )
            mUpdateForBoard[12] = mUpdateForBoard[12] + 20.0f;
        switch ( tBoardType )
        {
            case 0:
                bIsClick[2] = 0;
                bIsClick[12] = 0;
                GSOUND::Play(&mGDATA->mSOUND_05[213], 0, 100, 1);
                break;
            case 1:
                bIsClick[11] = 0;
                GSOUND::Play(&mGDATA->mSOUND_05[254], 0, 100, 1);
                break;
            case 2:
                bIsClick[0] = 0;
                bIsClick[12] = 0;
                switch ( tBoardIndex )
                {
                    case 1:
                        GSOUND::Play(&mGDATA->mSOUND_05[217], 0, 100, 1);
                        break;
                    case 2:
                        GSOUND::Play(&mGDATA->mSOUND_05[218], 0, 100, 1);
                        break;
                    case 3:
                        GSOUND::Play(&mGDATA->mSOUND_05[219], 0, 100, 1);
                        break;
                    case 4:
                        GSOUND::Play(&mGDATA->mSOUND_05[256], 0, 100, 1);
                        break;
                    default:
                        return;
                }
                break;
            case 3:
                bIsClick[10] = 0;
                switch ( tBoardIndex )
                {
                    case 1:
                    case 6:
                        GSOUND::Play(&mGDATA->mSOUND_05[214], 0, 100, 1);
                        break;
                    case 2:
                        GSOUND::Play(&mGDATA->mSOUND_05[215], 0, 100, 1);
                        break;
                    case 3:
                        goto LABEL_17;
                    case 4:
                        goto LABEL_18;
                    case 5:
                        goto LABEL_37;
                    case 7:
                        GSOUND::Play(&mGDATA->mSOUND_05[255], 0, 100, 1);
                        break;
                    default:
                        return;
                }
                break;
            case 4:
                bIsClick[5] = 0;
                switch ( tBoardIndex )
                {
                    case 1:
                        GSOUND::Play(&mGDATA->mSOUND_05[223], 0, 100, 1);
                        break;
                    case 2:
                        GSOUND::Play(&mGDATA->mSOUND_05[224], 0, 100, 1);
                        break;
                    case 3:
                        GSOUND::Play(&mGDATA->mSOUND_05[225], 0, 100, 1);
                        break;
                    case 4:
                        GSOUND::Play(&mGDATA->mSOUND_05[258], 0, 100, 1);
                        break;
                    default:
                        return;
                }
                break;
            case 5:
                bIsClick[4] = 0;
                switch ( tBoardIndex )
                {
                    case 1:
                        GSOUND::Play(&mGDATA->mSOUND_05[220], 0, 100, 1);
                        break;
                    case 2:
                        GSOUND::Play(&mGDATA->mSOUND_05[221], 0, 100, 1);
                        break;
                    case 3:
                        GSOUND::Play(&mGDATA->mSOUND_05[222], 0, 100, 1);
                        break;
                    case 4:
                        GSOUND::Play(&mGDATA->mSOUND_05[257], 0, 100, 1);
                        break;
                    default:
                        return;
                }
                break;
            case 6:
                bIsClick[7] = 0;
                bIsClick[8] = 0;
                bIsClick[9] = 0;
                GSOUND::Play(&mGDATA->mSOUND_05[106], 0, 100, 1);
                break;
            case 7:
                bIsClick[6] = 0;
                bIsClick[8] = 0;
                bIsClick[9] = 0;
                GSOUND::Play(&mGDATA->mSOUND_05[107], 0, 100, 1);
                break;
            case 8:
                bIsClick[6] = 0;
                bIsClick[7] = 0;
                bIsClick[9] = 0;
                GSOUND::Play(&mGDATA->mSOUND_05[208], 0, 100, 1);
                break;
            case 9:
                bIsClick[6] = 0;
                bIsClick[7] = 0;
                bIsClick[8] = 0;
                GSOUND::Play(&mGDATA->mSOUND_05[209], 0, 100, 1);
                break;
            case 10:
                bIsClick[3] = 0;
                switch ( tBoardIndex )
                {
                    case 1:
                        GSOUND::Play(&mGDATA->mSOUND_05[280], 0, 100, 1);
                        break;
                    case 2:
                        GSOUND::Play(&mGDATA->mSOUND_05[292], 0, 100, 1);
                        break;
                    case 3:
LABEL_17:
                        GSOUND::Play(&mGDATA->mSOUND_05[293], 0, 100, 1);
                        break;
                    case 4:
LABEL_18:
                        GSOUND::Play(&mGDATA->mSOUND_05[294], 0, 100, 1);
                        break;
                    case 5:
LABEL_37:
                        GSOUND::Play(&mGDATA->mSOUND_05[295], 0, 100, 1);
                        break;
                    default:
                        return;
                }
                break;
            case 11:
                bIsClick[1] = 0;
                switch ( tBoardIndex )
                {
                    case 1:
                        GSOUND::Play(&mGDATA->mSOUND_05[314], 0, 100, 1);
                        break;
                    case 2:
                        GSOUND::Play(&mGDATA->mSOUND_05[315], 0, 100, 1);
                        break;
                    case 3:
                        GSOUND::Play(&mGDATA->mSOUND_05[316], 0, 100, 1);
                        break;
                    case 4:
                        GSOUND::Play(&mGDATA->mSOUND_05[317], 0, 100, 1);
                        break;
                    default:
                        return;
                }
                break;
            case 12:
                bIsClick[0] = 0;
                bIsClick[2] = 0;
                GSOUND::Play(&mGDATA->mSOUND_05[254], 0, 100, 1);
                break;
            default:
                return;
        }
    }
}

BOOL BOARDUI::LBUTTONDOWN( int mX, int mY )
{
    return 0;
}

BOOL BOARDUI::LBUTTONUP( int mX, int mY )
{
    return 0;
}

BOOL BOARDUI::RBUTTONDOWN( int mX, int mY )
{
    return 0;
}

BOOL BOARDUI::RBUTTONUP( int mX, int mY )
{
    return 0;
}

BOOL BOARDUI::KEYBOARD( void )
{
    return 0;
}

void BOARDUI::Draw( int mX, int mY )
{
    int j;
    int i;
    int tPosX, tPosX2;

    if ( mMAIN->mMainMode == 6 && mMAIN->mSubMode == 4 )
    {
        for ( i = 0; i < 13; i++ )
        {
            if (!bIsClick[i])
                continue;

            if (mApp->hPresentElapsedSeconds - mUpdateForBoard[i] <= 10.0f)
            {
                switch (i)
                {
                case 0:
                case 2:
                    mMYINFO->AdjustScreenCoord(744, 287, 56, &uX, &uY);
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[744], uX, uY + 22);
                    tPosX = uX + 225;
                    mUTIL->DrawFont2D(mString01[i], tPosX - mUTIL->ReturnStringLength(mString01[i]) / 2, (uY + 26), 1);
                    break;
                case 1:
                case 11:
                    mMYINFO->AdjustScreenCoord(744, 287, 56, &uX, &uY);
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[744], uX, uY);
                    tPosX = uX + 225;
                    mUTIL->DrawFont2D(mString01[i], tPosX - mUTIL->ReturnStringLength(mString01[i]) / 2, (uY + 4), 1);
                    break;
                case 3:
                case 10:
                    mMYINFO->AdjustScreenCoord(744, 287, 56, &uX, &uY);
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[744], uX, uY + 44);
                    tPosX = uX + 225;
                    mUTIL->DrawFont2D(mString01[i], tPosX - mUTIL->ReturnStringLength(mString01[i]) / 2, (uY + 48), 1);
                    break;
                case 4:
                case 5:
                    mMYINFO->AdjustScreenCoord(744, 287, 56, &uX, &uY);
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[744], uX, uY + 66);
                    tPosX = uX + 225;
                    mUTIL->DrawFont2D(mString01[i], tPosX - mUTIL->ReturnStringLength(mString01[i]) / 2, (uY + 70), 1);
                    break;
                case 6:
                case 7:
                case 8:
                case 9:
                    mMYINFO->AdjustScreenCoord(744, 287, 56, &uX, &uY);
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[744], uX, uY + 88);
                    tPosX = uX + 225;
                    mUTIL->DrawFont2D(mString01[i], tPosX - mUTIL->ReturnStringLength(mString01[i]) / 2, (uY + 92), 1);
                    break;
                case 12:
                    mMYINFO->AdjustScreenCoord(1027, 287, 78, &uX, &uY);
                    tPosX2 = uX + 222;
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[1027], uX, uY);
                    mUTIL->DrawFont2D(mString01[i], tPosX2 - mUTIL->ReturnStringLength(mString01[i]) / 2, (uY + 16), 1);
                    mUTIL->DrawFont2D(mString02, tPosX2 - mUTIL->ReturnStringLength(mString02) / 2, (uY + 38), 1);
                    break;
                }
            }
            else
            {
                bIsClick[i] = 0;
            }
        }
    }
    else
    {
        for ( j = 0; j < ARRAYSIZE(bIsClick); ++j )
            bIsClick[j] = 0;
    }
}

BOOL BOARDUI::DrawForRollover( int mX, int mY )
{
    return 0;
}

#pragma endregion BOARDUI
