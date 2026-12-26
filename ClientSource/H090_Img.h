#pragma once

const static int max_img = MAX_GIMAGE2D_UI_ITEM_NUM - 1;
#define ITEM_ADD_IN_START   8500
#define ITEM_ADD_IN_END   (ITEM_ADD_IN_START+500)
#define ITEM_ADD_IN_NUM   (ITEM_ADD_IN_END-ITEM_ADD_IN_START)
extern GIMAGE2D gimage_item[ITEM_ADD_IN_NUM];

#define SETLOAD( ... ) { \
    if( !obj->mCheckValidState ) \
	{ \
		if( !Load( num + add ) ) \
		{ \
			return __VA_ARGS__; \
		} \
        obj->mCheckValidState = TRUE; \
	} \
    obj->mLastUsedTime = mApp->hPresentElapsedSeconds; \
}

class Img2
{
public:
    static void InitItem( int num, int tValue1, int tValue2, int tValue3 )
    {
        if ( num >= 0 && num <= max_img )
            GIMAGE2D::Init( &mGDATA->mUI_ITEM[num], tValue1, tValue2, tValue3 );
    }
    static void InitItemAddIn()
    {
        for(int num = 0; num < ITEM_ADD_IN_NUM; num++)
            GIMAGE2D::Init( &gimage_item[num], 2, num+ITEM_ADD_IN_START, 0 );
    }
    static void FreeItem( int num )
    {
        if ( num >= 0 && num <= max_img )
            GIMAGE2D::Free( &mGDATA->mUI_ITEM[num] );
    }
    static void FreeItemAddIn()
    {
        for(int num = 0; num < ITEM_ADD_IN_NUM; num++)
            GIMAGE2D::Free( &gimage_item[num] );
    }

    static BOOL IsItemAddIn( int num )
    {
        return num >= ITEM_ADD_IN_START && num <= ITEM_ADD_IN_END;
    }

    static BOOL Load( int num )
    {
        int add;
        GIMAGE2D* obj = GetObj(num, &add);
        if (obj) {
            if (obj->mCheckValidState)
                return 1;
            if (!obj->mDATA.Load( obj->mFileName))
                return 0;
            obj->mCheckValidState = 1;
            return 1;
        }
        return 0;
    }

    static void ProcessForMemoryItem( int num, float tPresentTime, float tValidTimeLength )
    {
        if ( num >= 0 && num <= max_img )
            GIMAGE2D::ProcessForMemory( &mGDATA->mUI_ITEM[num], tPresentTime, tValidTimeLength );
    }
    static void ProcessForMemoryItemAddIn( float tPresentTime, float tValidTimeLength )
    {
        for(int num = 0; num < ITEM_ADD_IN_NUM; num++)
            GIMAGE2D::ProcessForMemory( &gimage_item[num], tPresentTime, tValidTimeLength );
    }

    static GIMAGE2D* GetObj(int num, int *add)
    {
        GIMAGE2D* obj = NULL;
        *add = 0;
        if (num >= 0 && num <= max_img)
            obj = &mGDATA->mUI_ITEM[num];
        else if( IsItemAddIn(num) )
        {
            if (num == (8654-1))//cape
                *add += mMYINFO->mUseAvatar.aPreviousTribe;
            obj = &gimage_item[num + *add - ITEM_ADD_IN_START];
        }
        return obj;
    }

    static void Display( int num, int sX, int sY )
    {
        int add;
        GIMAGE2D* obj = GetObj(num, &add);
        if (obj) {
            SETLOAD();
            obj->mDATA.Draw( sX, sY, FALSE, 0, 0, 0, 0);
        }
    }
    static void Display2( int num, int sX, int sY, float tScaleX, float tScaleY )
    {
        int add;
        GIMAGE2D* obj = GetObj(num, &add);
        if (obj) {
            SETLOAD();
            obj->mDATA.Draw2( sX, sY, tScaleX, tScaleY);
        }

    }
    static BOOL CheckIn( int num, int sX, int sY, int mX, int mY )
    {
        int add;
        GIMAGE2D* obj = GetObj(num, &add);
        if (obj) {
            SETLOAD(FALSE);
            if ((mX >= sX) && (mX < (sX + (int)obj->mDATA.mTextureInfo.Width)) && (mY >= sY) && (mY < (sY + (int)obj->mDATA.mTextureInfo.Height)))
            {
                return TRUE;
            }
        }
        return FALSE;
    }
    static WORD GetXSize( int num )
    {
        int add;
        GIMAGE2D* obj = GetObj(num, &add);
        if (obj) {
            SETLOAD(0);
            return obj->mDATA.mTextureInfo.Width;
        }
        return 0;
    }
    static WORD GetYSize( int num )
    {
        int add;
        GIMAGE2D* obj = GetObj(num, &add);
        if (obj) {
            SETLOAD(0);
            return obj->mDATA.mTextureInfo.Height;
        }
        return 0;
    }
};

typedef enum : int {
    EUI_MAIN,
    EUI_ITEM,
    EUI_ICON,
    EUI_SKILLINFO,
    EUI_HELP,
    EUI_BUFFICON,
    EUI_LOAD
} UITYPE;

class Img
{
public:
    static void Ctor( int uiType, int uiNumber );
    static void Dtor( int uiType, int uiNumber );

    static void Init( int uiType, int uiNumber, int tValue1, int tValue2, int tValue3 );
    static void Free( int uiType, int uiNumber );
    static BOOL Load( int uiType, int uiNumber );

    static void ProcessForMemory( int uiType, int uiNumber, float tPresentTime, float tValidTimeLength );
    static void Display( int uiType, int uiNumber, int sX, int sY );
    static void Display2( int uiType, int uiNumber, int sX, int sY, float tScaleX, float tScaleY );
    static BOOL CheckIn( int uiType, int uiNumber, int sX, int sY, int mX, int mY );
    static WORD GetXSize( int uiType, int uiNumber );
    static WORD GetYSize( int uiType, int uiNumber );

};

#undef SETLOAD