#include "H01_Platform.h"

#include "H090_Img.h"

GIMAGE2D* GetImage2D( int uiType, int uiNumber )
{
    GIMAGE2D* img = NULL;
    int tribe = 0;
    int num2 = 0;
    if ( uiNumber >= 0 )
    {
        switch (uiType)
        {
        case EUI_MAIN:
            if (uiNumber >= MAX_GIMAGE2D_UI_MAIN_NUM)
                break;
            img = &mGDATA->mUI_MAIN[uiNumber];
            break;
        case EUI_ITEM:
            if (uiNumber >= MAX_GIMAGE2D_UI_ITEM_NUM)
                break;
            img = &mGDATA->mUI_ITEM[uiNumber];
            break;
        case EUI_ICON:
            if (uiNumber >= MAX_GIMAGE2D_UI_ICON_NUM)
                break;
            img = &mGDATA->mUI_ICON[uiNumber];
            break;
        case EUI_SKILLINFO:
            if (uiNumber >= MAX_GIMAGE2D_UI_SKILL_INFO_NUM)
                break;
            img = &mGDATA->mUI_SKILLINFO[uiNumber];
            break;
        case EUI_HELP:
            if (uiNumber >= MAX_GIMAGE2D_UI_HELP_NUM)
                break;
            img = &mGDATA->mUI_HELP[uiNumber];
            break;
        case EUI_BUFFICON:
            if (uiNumber >= MAX_PRE_TRIBE*MAX_GIMAGE2D_UI_BUFF_ICON_NUM)
                break;
            if(uiNumber >= MAX_GIMAGE2D_UI_BUFF_ICON_NUM)
            {
                num2 = uiNumber-MAX_GIMAGE2D_UI_BUFF_ICON_NUM;
            }
            tribe = num2 / MAX_GIMAGE2D_UI_BUFF_ICON_NUM;
            img = &mGDATA->mUI_BUFFICON[tribe][num2];
            break;
        case EUI_LOAD:
            if (uiNumber >= MAX_GIMAGE2D_UI_LOAD_NUM)
                break;
            img = &mGDATA->mUI_LOAD[uiNumber];
            break;
        }
    }
    return img;
}

void Img::Ctor( int uiType, int uiNumber )
{
    GIMAGE2D* img = GetImage2D( uiType, uiNumber );
    if (img)
    {
    }
}

void Img::Dtor( int uiType, int uiNumber )
{
    GIMAGE2D* img = GetImage2D(uiType, uiNumber);
    if (img)
    {
    }
}

void Img::Init( int uiType, int uiNumber, int tValue1, int tValue2, int tValue3 )
{
    GIMAGE2D* img = GetImage2D(uiType, uiNumber);
    if (img)
    {
        //img->Init(tValue1, tValue2, tValue3);
    }
}

void Img::Free( int uiType, int uiNumber )
{
    GIMAGE2D* img = GetImage2D(uiType, uiNumber);
    if (img)
    {
    }
}

BOOL Img::Load( int uiType, int uiNumber )
{
    GIMAGE2D* img = GetImage2D(uiType, uiNumber);
    if (img)
    {
    }
    return FALSE;
}

void Img::ProcessForMemory( int uiType, int uiNumber, float tPresentTime, float tValidTimeLength )
{
    GIMAGE2D* img = GetImage2D(uiType, uiNumber);
    if (img)
    {
    }
}

void Img::Display( int uiType, int uiNumber, int sX, int sY)
{
    GIMAGE2D* img = GetImage2D(uiType, uiNumber);
    if (img)
    {
    }
}

void Img::Display2( int uiType, int uiNumber, int sX, int sY, float tScaleX, float tScaleY )
{
    GIMAGE2D* img = GetImage2D(uiType, uiNumber);
    if (img)
    {
    }
}

BOOL Img::CheckIn( int uiType, int uiNumber, int sX, int sY, int mX, int mY )
{
    GIMAGE2D* img = GetImage2D(uiType, uiNumber);
    if (img)
    {
    }
    return FALSE;
}

WORD Img::GetXSize( int uiType, int uiNumber )
{
    GIMAGE2D* img = GetImage2D(uiType, uiNumber);
    if (img)
    {
    }
    return (WORD)0;
}

WORD Img::GetYSize( int uiType, int uiNumber )
{
    GIMAGE2D* img = GetImage2D(uiType, uiNumber);
    if (img)
    {
    }
    return (WORD)0;
}
