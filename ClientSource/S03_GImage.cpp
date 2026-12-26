#include "H01_Platform.h"

#ifdef _USRDLL
#define THISS GIMAGE2D *This
#define THISC GIMAGE2D *This,
#endif

GIMAGE2D::GIMAGE2D(void)
{
	mCheckValidState = FALSE;
	mDATA.Init();
}

GIMAGE2D::~GIMAGE2D(void)
{
}


extern char* mCurLang;

void GIMAGE2D::Init(THISC int tValue01, int tValue02, int tValue03)
{
	switch (tValue01)
	{
	case 1:
		sprintf( This->mFileName, "G03_GDATA\\D01_GIMAGE2D\\001%s001_%05d.IMG", mCurLang, tValue02 + 1);
		//sprintf(This->mFileName, "G03_GDATA\\D01_GIMAGE2D\\001\\001_%05d.IMG", tValue02 + 1);
		break;
	case 2:
		sprintf(This->mFileName, "G03_GDATA\\D01_GIMAGE2D\\002\\002_%05d.IMG", tValue02 + 1);
		break;
	case 3:
		sprintf(This->mFileName, "G03_GDATA\\D01_GIMAGE2D\\003\\003_%05d.IMG", tValue02 + 1);
		break;
	case 4:
		sprintf(This->mFileName, "G03_GDATA\\D01_GIMAGE2D\\004%s004_%05d.IMG", mCurLang, tValue02 + 1);
		break;
	case 5:
		sprintf(This->mFileName, "G03_GDATA\\D01_GIMAGE2D\\006\\006_%05d.IMG", tValue02 + 1);
		break;
	case 6:
		sprintf(This->mFileName, "G03_GDATA\\D01_GIMAGE2D\\007\\007_%03d%03d.IMG", tValue02 + 1, tValue03 + 1);
		break;
	case 7:
		sprintf(This->mFileName, "G03_GDATA\\D01_GIMAGE2D\\008\\008_%05d.IMG", tValue02 + 1);
		break;
	case 9://emotion
		switch (tValue02)
		{
		case 2:
		case 3:
		case 4:
			sprintf(This->mFileName, "G03_GDATA\\D01_GIMAGE2D\\009\\%03d\\frame_%02d_delay-0.05s.png", tValue02 + 1, tValue03);
			break;
		case 11:
			sprintf(This->mFileName, "G03_GDATA\\D01_GIMAGE2D\\009\\%03d.png", tValue03 + 1);
			break;
		default:
			sprintf(This->mFileName, "G03_GDATA\\D01_GIMAGE2D\\009\\%03d\\frame_%02d_delay-0.1s.png", tValue02 + 1, tValue03);
			break;
		}
		return;
	case 10:
		sprintf(This->mFileName, "G03_GDATA\\D01_GIMAGE2D\\009\\UI\\%03d.png", tValue03 + 1);
		break;
	case 11://Npc Head
		sprintf(This->mFileName, "G03_GDATA\\D01_GIMAGE2D\\001\\001_%05d.IMG", tValue02);
		break;
	case 12:
		sprintf(This->mFileName, "G03_GDATA\\D01_GIMAGE2D\\009\\UI\\POPUP\\%03d\\%03d.png", tValue02, tValue03 + 1);
		break;
	default:
		strcpy(This->mFileName, aEmptyChar);
		return;
	}
}

void GIMAGE2D::Free(THISS)
{
	This->mCheckValidState = FALSE;
	This->mDATA.Free();
}

BOOL GIMAGE2D::Load(THISS)
{
	if (This->mCheckValidState)
		return 1;
	if (!This->mDATA.Load(This->mFileName))
		return 0;
	This->mCheckValidState = 1;
	return 1;
}

void GIMAGE2D::ProcessForMemory(THISC float tPresentTime, float tValidTimeLength)
{
	if (!This->mCheckValidState)
		return;
	if ((tPresentTime - This->mLastUsedTime) > tValidTimeLength)
	{
		GIMAGE2D::Free(This);
	}
}

#define SETLOAD( ... ) { \
    if( !This->mCheckValidState ) \
	{ \
		if( !GIMAGE2D::Load( This ) ) \
		{ \
			return __VA_ARGS__; \
		} \
        This->mCheckValidState = TRUE; \
	} \
    This->mLastUsedTime = mApp->hPresentElapsedSeconds; \
}

#define DRAW_IMG_DBUG() { \
    char tmp[256]; \
    sprintf(tmp, "%s\r\n x:%d, y:%d, w:%d, h:%d", strrchr(This->mFileName, '\\') + 1, sX, sY, This->mDATA.mTextureInfo.Width, This->mDATA.mTextureInfo.Height); \
    int ssY = sY - 15; \
    if( ssY < 0 ) \
        ssY = 0; \
    mUTIL->DrawFont2D(tmp, sX, sY, mFONTCOLOR[0].mSystemColor[0]); \
}

void GIMAGE2D::Display(THISC int sX, int sY)
{
	SETLOAD();
	This->mDATA.Draw(sX, sY, FALSE, 0, 0, 0, 0);
}

void GIMAGE2D::Display2(THISC int sX, int sY, float tScaleX, float tScaleY)
{
	SETLOAD();
	This->mDATA.Draw2(sX, sY, tScaleX, tScaleY);
}

BOOL GIMAGE2D::CheckIn(THISC int sX, int sY, int mX, int mY)
{
	SETLOAD(FALSE);
	if ((mX >= sX) && (mX < (sX + (int)This->mDATA.mTextureInfo.Width)) && (mY >= sY) && (mY < (sY + (int)This->mDATA.mTextureInfo.Height)))
	{
		return TRUE;
	}
	return FALSE;
}

WORD GIMAGE2D::GetXSize(THISS)
{
	SETLOAD(0);
	return This->mDATA.mTextureInfo.Width;
}

WORD GIMAGE2D::GetYSize(THISS)
{
	SETLOAD(0);
	return This->mDATA.mTextureInfo.Height;
}

class MyLoadImg
{
public:
	BYTE* data;
	BOOL success;
	MyLoadImg()
	{
		data = 0;
		success = 0;
	}
	~MyLoadImg()
	{
		GlobalFree(data);
	}
	MyLoadImg(GIMAGE2D* that)
	{
		data = 0;
		success = 0;
		HANDLE hFile = CreateFileA(that->mFileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
		if (hFile == INVALID_HANDLE_VALUE)
		{
			//printf("%s not found\n", that->mFileName);
			return;
		}

		BOOL isError = TRUE;
		DWORD size = GetFileSize(hFile, 0);
		if (size != INVALID_FILE_SIZE)
		{
			DWORD read;
			data = (BYTE*)GlobalAlloc(GMEM_FIXED, size);
			if (data)
			{
				if (ReadFile(hFile, data, size, &read, 0) && read == size)
				{
					if (CloseHandle(hFile))
						isError = FALSE;
				}
				else {
					//printf("%s reading error\n", that->mFileName);
				}
			}
			else {
				//printf("%s memory error\n", that->mFileName);
			}
		}
		if (isError)
		{
			CloseHandle(hFile);
			return;
		}
		if (FAILED(D3DXGetImageInfoFromFileInMemory(data, size, &that->mDATA.mTextureInfo)))
		{
			//printf("%s D3DXGetImageInfoFromFileInMemory() error\n", that->mFileName);
			return;
		}
		if (FAILED(D3DXCreateTextureFromFileInMemoryEx(
			mGXD->mGraphicDevice,
			data,
			size,
			that->mDATA.mTextureInfo.Width,
			that->mDATA.mTextureInfo.Height,
			0,
			0,
			that->mDATA.mTextureInfo.Format,
			D3DPOOL_MANAGED,
			1,
			1,
			0,
			0,
			0,
			&that->mDATA.mTexture))
			)
		{
			//printf("%s D3DXCreateTextureFromFileInMemoryEx() error\n", that->mFileName);
			return;
		}
		success = 1;
	}
};

#include <Core/FileScope.h>
#include <Core/Memory.h>

class PNGIMAGE
{
public:
	BYTE* tData;
	BOOL isLoad;
	DWORD png_key;
	DWORD ori_size;

	PNGIMAGE()
	{
		isLoad = FALSE;
		tData = 0;
		ori_size = 0;
		png_key = 0;
	}
	~PNGIMAGE()
	{
		GlobalFree(tData);
		ori_size = 0;
	}
	PNGIMAGE(GIMAGE2D* pImg2d)
	{
		isLoad = FALSE;
		tData = 0;

		FileScope f(pImg2d->mFileName);

		if (!f.opened)
		{
			return;
		}
		if (!f.Read(&png_key, 4))
		{
			return;
		}
		if (!f.Read(&ori_size, 4))
		{
			return;
		}

		if (!mem::alloc(&tData, ori_size))
		{
			return;
		}
		if (!f.Read(tData, ori_size))
		{
			return;
		}

		if (FAILED(D3DXGetImageInfoFromFileInMemory(tData, f.fileSize, &pImg2d->mDATA.mTextureInfo)))
		{
			return;
		}
		if (FAILED(D3DXCreateTextureFromFileInMemoryEx(
			mGXD->mGraphicDevice,
			tData,
			f.fileSize,
			pImg2d->mDATA.mTextureInfo.Width,
			pImg2d->mDATA.mTextureInfo.Height,
			0,
			0,
			pImg2d->mDATA.mTextureInfo.Format,
			D3DPOOL_MANAGED,
			1,
			1,
			0,
			0,
			0,
			&pImg2d->mDATA.mTexture))
			)
		{
			return;
		}
		isLoad = TRUE;
	}
};

BOOL GIMAGE2D::MyLoad(THISS)
{
	if (This->mCheckValidState)
		return 1;

	//MyLoadImg load( This );
	//if( !load.success )
	//    return 0;
	PNGIMAGE cPng(This);
	if (!cPng.isLoad)
		return FALSE;

	This->mCheckValidState = TRUE;
	This->mDATA.mCheckValidState = TRUE;
	return 1;
}

void GIMAGE2D::DisplayPNG(THISC int sX, int sY)
{
	if (!This->mCheckValidState)
	{
		if (!GIMAGE2D::MyLoad(This))
			return;
	}
	This->mLastUsedTime = mApp->hPresentElapsedSeconds;
	int tX = sX; int tY = sY; BOOL tCheckExistPartInfo = 0; int iX = 0; int iY = 0; int lX = 0; int lY = 0;
	{
		LONG width;
		LONG height;
		float pos[3];
		RECT rect;
		if (This->mDATA.mCheckValidState)
		{
			if (tCheckExistPartInfo)
			{
				rect.left = iX;
				rect.right = lX + iX;
				rect.top = iY;
				height = lY + iY;
			}
			else
			{
				width = This->mDATA.mTextureInfo.Width;
				height = This->mDATA.mTextureInfo.Height;
				rect.left = 0;
				rect.top = 0;
				rect.right = width;
			}
			pos[0] = (float)tX;
			pos[1] = (float)tY;
			pos[2] = 0.0f;
			rect.bottom = height;
			mGXD->mGraphicSprite->Draw(This->mDATA.mTexture, &rect, NULL, (D3DXVECTOR3*)pos, -1);
		}
	}
}

void GIMAGE2D::DisplayPNG2(THISC int sX, int sY, float tScaleX, float tScaleY)
{
	if (!This->mCheckValidState)
	{
		if (!GIMAGE2D::MyLoad(This))
			return;
	}
	This->mLastUsedTime = mApp->hPresentElapsedSeconds;
	int tX = sX; int tY = sY;
	{
		RECT rect;
		D3DXMATRIX pTrans;
		D3DXMATRIX pScale;
		float pos[3];
		if (!This->mDATA.mCheckValidState)
		{
			return;
		}
		rect.left = 0;
		rect.top = 0;
		rect.right = This->mDATA.mTextureInfo.Width;
		rect.bottom = This->mDATA.mTextureInfo.Height;
		pos[0] = (float)tX;
		pos[1] = (float)tY;
		pos[2] = 0.0f;
		mGXD->mGraphicSprite->GetTransform(&pTrans);
		D3DXMatrixScaling(&pScale, tScaleX, tScaleY, 0.0f);
		mGXD->mGraphicSprite->SetTransform(&pScale);
		mGXD->mGraphicSprite->Draw(This->mDATA.mTexture, &rect, NULL, (D3DXVECTOR3*)pos, -1);
		mGXD->mGraphicSprite->SetTransform(&pTrans);
	}
}

BOOL GIMAGE2D::MyCheckIn(THISC int sX, int sY, int mX, int mY)
{
	if (!This->mCheckValidState)
	{
		if (!GIMAGE2D::MyLoad(This))
			return 0;
	}
	return CheckIn(This, sX, sY, mX, mY);
}

WORD GIMAGE2D::GetMyXSize(THISS)
{
	if (!This->mCheckValidState)
	{
		if (!GIMAGE2D::MyLoad(This))
			return 0;
	}
	This->mLastUsedTime = mApp->hPresentElapsedSeconds;
	return This->mDATA.mTextureInfo.Width;
}

WORD GIMAGE2D::GetMyYSize(THISS)
{
	if (!This->mCheckValidState)
	{
		if (!GIMAGE2D::MyLoad(This))
			return 0;
	}
	This->mLastUsedTime = mApp->hPresentElapsedSeconds;
	return This->mDATA.mTextureInfo.Height;
}

WORD GIMAGE2D::GetPngXScreen(THISS)
{
	if (!This->mCheckValidState)
	{
		if (!GIMAGE2D::MyLoad(This))
		{
			return 0;
		}
		This->mCheckValidState = TRUE;
	}
	This->mLastUsedTime = mApp->hPresentElapsedSeconds;

	WORD sX = mMYINFO->mScreenXSize / 2;
	sX = sX - This->mDATA.mTextureInfo.Width / 2;
	return sX;
}

WORD GIMAGE2D::GetPngYScreen(THISS)
{
	if (!This->mCheckValidState)
	{
		if (!GIMAGE2D::MyLoad(This))
		{
			return 0;
		}
		This->mCheckValidState = TRUE;
	}
	This->mLastUsedTime = mApp->hPresentElapsedSeconds;
	WORD sY = mMYINFO->mScreenYSize / 2;
	sY = sY - This->mDATA.mTextureInfo.Height / 2;
	return sY;
}

WORD GIMAGE2D::GetXScreen(THISS)
{
	//CRET_ARG0( WORD, GIMAGE2D, GetXSize, addr_gimage2d_getxize, This );
	//return ((mMYINFO->mScreenXSize / 2) - (result / 2));
	SETLOAD(0);
	WORD sX = mMYINFO->mScreenXSize / 2;
	sX = sX - This->mDATA.mTextureInfo.Width / 2;
	return sX;
}

WORD GIMAGE2D::GetYScreen(THISS)
{
	//CRET_ARG0( WORD, GIMAGE2D, GetYSize, addr_gimage2d_getySize, This );
	//return ((mMYINFO->mScreenYSize / 2) - (result / 2));
	SETLOAD(0);
	WORD sY = mMYINFO->mScreenYSize / 2;
	sY = sY - This->mDATA.mTextureInfo.Height / 2;
	return sY;
}

#undef THISC
#undef THISS
#undef This