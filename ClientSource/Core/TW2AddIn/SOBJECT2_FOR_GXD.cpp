#include "H01_Platform.h"
#include <Core/ZlibScope.h>

//#define GORET() { TRACEI(); goto RET; }
#define GORET() { goto RET; }

#define USE_LOAD_XXTEA111
//int sub_4D2C70(int a2, DWORD* a3, int a4)
int XXTEA111(int a2, DWORD* a3, int a4)
{
	int v5; // eax
	int v6; // [esp+4Ch] [ebp-30h]
	int j; // [esp+50h] [ebp-2Ch]
	int l; // [esp+50h] [ebp-2Ch]
	int v9; // [esp+58h] [ebp-24h]
	int v10; // [esp+58h] [ebp-24h]
	unsigned int v11; // [esp+5Ch] [ebp-20h]
	unsigned int k; // [esp+5Ch] [ebp-20h]
	unsigned int v13; // [esp+60h] [ebp-1Ch]
	unsigned int i; // [esp+64h] [ebp-18h]
	unsigned long v15[4] = { 0 };

	if (a4 <= 1)
		return 0;
	v15[0] = 0x173456A8;
	v15[1] = 0xB34A67FC;
	v15[2] = 0x3C67A642;
	v15[3] = 0x1E432526;
	v11 = 0;
	v6 = 6;
	if (a2)
	{
		for (i = a3[a4 - 1]; ; i = a3[a4 - 1])
		{
			v5 = v6--;
			if (v5 <= 0)
				break;
			v11 -= 0x61C88647;
			v9 = (v11 >> 2) & 3;
			for (j = 0; j < a4 - 1; ++j)
			{
				a3[j] += ((i ^ v15[v9 ^ j & 3]) + (a3[j + 1] ^ v11)) ^ (((16 * i) ^ (a3[j + 1] >> 3))
					+ ((4 * a3[j + 1]) ^ (i >> 5)));
				i = a3[j];
			}
			a3[a4 - 1] += ((i ^ v15[v9 ^ j & 3]) + (*a3 ^ v11)) ^ (((16 * i) ^ (*a3 >> 3)) + ((4 * *a3) ^ (i >> 5)));
		}
	}
	else
	{
		v13 = *a3;
		for (k = 0xB54CDA56; k; k += 0x61C88647)
		{
			v10 = (k >> 2) & 3;
			for (l = a4 - 1; l > 0; --l)
			{
				a3[l] -= ((a3[l - 1] ^ v15[v10 ^ l & 3]) + (v13 ^ k)) ^ (((16 * a3[l - 1]) ^ (v13 >> 3))
					+ ((4 * v13) ^ (a3[l - 1] >> 5)));
				v13 = a3[l];
			}
			*a3 -= ((a3[a4 - 1] ^ v15[v10 ^ l & 3]) + (v13 ^ k)) ^ (((16 * a3[a4 - 1]) ^ (v13 >> 3))
				+ ((4 * v13) ^ (a3[a4 - 1] >> 5)));
			v13 = *a3;
		}
	}
	return 1;
}

BEGIN_NS


BOOL SOBJECT2_FOR_GXD::LoadCompressedChunk2(HANDLE hFile, int xxteaVersion)
{
	BOOL result = 0;
	DWORD tOriginalSize, tCompressSize;
	BYTE* tOriginal = NULL, * tCompress = NULL;
	DWORD xxteaData[2] = { 0,0 };
	int i;
	int tPos = 0;

	FileScope f(hFile);

	if (!f.Read(&tOriginalSize, 4))
		GORET();
	if (!f.Read(&tCompressSize, 4))
		GORET();

	xxteaData[0] = tOriginalSize;
	xxteaData[1] = tCompressSize;
	if (!XXTEA111(0, xxteaData, 2))
		GORET();

	tOriginalSize = xxteaData[0];
	tCompressSize = xxteaData[1];

	mem::alloc(&tOriginal, tOriginalSize);
	mem::alloc(&tCompress, tCompressSize);
	if (!tOriginal || !tCompress)
		GORET();
	if (!f.Read(tCompress, tCompressSize))
		GORET();
	if (!::mGXD->Decompress(tCompressSize, tCompress, tOriginalSize, tOriginal))
		GORET();

	mem::cpy(&mSkinNum, tOriginal, 4, &tPos);
	if (!mSkinNum)
		GORET();

	mem::alloc(&mSkin, mSkinNum * sizeof(SKIN2_FOR_GXD));
	if (!mSkin)
		GORET();

	for (i = 0; i < mSkinNum; i++)
	{
		mSkin[i].Init();
	}
	for (i = 0; i < mSkinNum; i++)
	{
		if (!mSkin[i].Load(tOriginal, &tPos, xxteaVersion))
			GORET();
	}

	result = tPos == tOriginalSize;

RET:
	mem::release(&tOriginal);
	mem::release(&tCompress);

	return result;
}

NSAPI SOBJECT2_FOR_GXD::SOBJECT2_FOR_GXD(void)
{
	Init();
}

NSAPI SOBJECT2_FOR_GXD::~SOBJECT2_FOR_GXD(void)
{
	Free();
}

void NSAPI SOBJECT2_FOR_GXD::Init(void)
{
	mCheckValidState = 0;
	mSkin = 0;
}

void NSAPI SOBJECT2_FOR_GXD::Free(void)
{
	mCheckValidState = 0;
	if (mSkin)
	{
		for (int i = 0; i < mSkinNum; i++)
		{
			mSkin[i].Free();
		}
		mem::release(&mSkin);
	}
}

//#define TEST_TEXTURE
#ifdef TEST_TEXTURE
BOOL mtestUpgradeTexture = FALSE;
#endif

BOOL NSAPI SOBJECT2_FOR_GXD::Load(char* tFileName, BOOL tLoadSort)
{
	BOOL result = FALSE;
	int tVersion;
	int tIsCompress;
	int tIsValid;

	if (mCheckValidState)
		return FALSE;

	FileScope f(tFileName);

	if (!f.opened)
		return FALSE;

#ifdef TEST_TEXTURE
	mtestUpgradeTexture = FALSE;
	if (strstr(tFileName, "A001001020.SOBJECT"))
	{
		mtestUpgradeTexture = TRUE;
		printf("%s : is test texture\n", tFileName);
	}
#endif

	if (!LoadHeader(f.hfile, &tVersion))
		GORET();
	if (tVersion == 3 || tVersion == 4 || tVersion == 5)
	{
		if (!LoadExtraHeader(f.hfile, &tIsValid, &tIsCompress))
			GORET();

#ifndef USE_LOAD_XXTEA111
		if (tIsCompress == 1)
		{
			result = SOBJECT2_FOR_GXD::LoadCompressedChunk(This, hFile);
			goto RET;
		}
#else
		if (tVersion == 3 && tIsCompress == 1)
		{
			result = LoadCompressedChunk(f.hfile);
			GORET();
		}
		else if (tVersion == 4)
		{
			result = LoadCompressedChunk2(f.hfile, 1);
			GORET();
		}
		else if (tVersion == 5)
		{
			result = LoadCompressedChunk2(f.hfile, 2);
			GORET();
		}
#endif

		DWORD tOriginalSize;
		DWORD tCompresslSize;
		if (!f.Read(&tOriginalSize, 4))
			GORET();
		if (!f.Read(&tCompresslSize, 4))
			GORET();
	}
	else if (!tLoadSort)
		GORET();

	result = LoadUncompressedChunk(f.hfile);

RET:
	if (result)
		result = f.Close();

	mCheckValidState = result;

	if (!result)
		Free();

	return result;
}

BOOL SOBJECT2_FOR_GXD::LoadHeader(HANDLE hFile, int* tVersion)
{
	BOOL result = 0;
	DWORD tReadBytes;
	char tBuffer[12];

	memset(tBuffer, 0, sizeof(tBuffer));

	FileScope f(hFile);

	//if (ReadFile(hFile, tBuffer, 8, &tReadBytes, 0) && tReadBytes == 8)
	if (f.Read(tBuffer, 8))
	{
		if (!strncmp("SOBJECT", tBuffer, 7))
		{
			*tVersion = tBuffer[7] - '0';
			if (*tVersion == 2 || *tVersion == 3)
				result = 1;
		}
#ifdef USE_LOAD_XXTEA111
		else if (!strncmp("XXTEA111", tBuffer, 8))
		{
			*tVersion = 4;
			result = 1;
		}
		else if (!strncmp("XXTEA222", tBuffer, 8))
		{
			*tVersion = 5;
			result = 1;
		}
#endif
	}
	return result;
}

BOOL SOBJECT2_FOR_GXD::LoadExtraHeader(HANDLE hFile, int* tIsValid, int* tIsCompress)
{
	BOOL result = 0;
	DWORD tReadBytes;
	BYTE tBuffer[4] = { 0, };

	FileScope f(hFile);

	//if (ReadFile(hFile, tBuffer, 4, &tReadBytes, 0) && tReadBytes == 4)
	if (f.Read(tBuffer, 4))
	{
		*tIsValid = tBuffer[0];
		*tIsCompress = tBuffer[1];
		if (*tIsValid == 1)
		{
			if ((*tIsCompress == 0 || *tIsCompress == 1))//SOBJECT3
				result = 1;
#ifdef USE_LOAD_XXTEA111
			else if (*tIsCompress >= 2)//XXTEA111 XXTEA222
				result = 1;
#endif
		}
	}
	return result;
}

BOOL SOBJECT2_FOR_GXD::LoadCompressedChunk(HANDLE hFile)
{
	BOOL result = 0;
	int i;
	int tPos = 0;

	FileScope f(hFile);
	ZlibScope z(&f);

	if (z.error)
		return FALSE;

	mem::cpy(&mSkinNum, z.mOriginal, 4, &tPos);
	if (!mSkinNum)
		GORET();

	mem::alloc(&mSkin, mSkinNum * sizeof(SKIN2_FOR_GXD));
	if (!mSkin)
		GORET();

	for (i = 0; i < mSkinNum; i++)
	{
		mSkin[i].Init();
	}
	for (i = 0; i < mSkinNum; i++)
	{
		if (!mSkin[i].Load(z.mOriginal, &tPos, 0))
			GORET();
	}

	result = tPos == z.mOriginalSize;

RET:



	return result;
}

BOOL SOBJECT2_FOR_GXD::LoadUncompressedChunk(HANDLE hFile)
{
	FileScope f(hFile);

	if (!f.Read(&mSkinNum, 4))
		return FALSE;

	if (!mSkinNum)
		return FALSE;

	mSkin = mem::alloc<SKIN2_FOR_GXD*>(mSkinNum * sizeof(SKIN2_FOR_GXD));
	if (!mSkin)
		return FALSE;

	int i;
	for (i = 0; i < mSkinNum; i++)
	{
		mSkin[i].Init();
	}
	for (i = 0; i < mSkinNum; i++)
	{
		if (!mSkin[i].Load(hFile))
			return FALSE;
	}

	return TRUE;
}

void NSAPI SOBJECT2_FOR_GXD::Draw(float tValidObjectLength, float tScale[3], float tCoord[3], float tAngle[3], int tDrawSort, MOTION2_FOR_GXD* tMotion, float tFrame, TEXTURE_FOR_GXD* tDiffuseMap, TEXTURE_FOR_GXD* tNormalMap, TEXTURE_FOR_GXD* tSpecularMap)
{
	if (!mCheckValidState)
		return;
	if (tDrawSort < 1 || tDrawSort > 2)
		return;
	if (!tMotion || !tMotion->mCheckValidState)
		return;
	int pFrame = (int)tFrame;
	if (pFrame < 0 || pFrame >= tMotion->mFrameNum)
		return;

	float tCenter[3] = { 0 };
	float tRadius;

	tRadius = tValidObjectLength * 0.5f;
	tCenter[0] = tCoord[0];
	tCenter[1] = tRadius + tCoord[1];
	tCenter[2] = tCoord[2];
	if (!::mGXD->CheckSphereInFrustum(tCenter, tRadius))
		return;

	float LODLength = (tCoord[0] - mGXD->mCameraEye.x) * (tCoord[0] - mGXD->mCameraEye.x)
		+ (tCoord[1] - mGXD->mCameraEye.y) * (tCoord[1] - mGXD->mCameraEye.y)
		+ (tCoord[2] - mGXD->mCameraEye.z) * (tCoord[2] - mGXD->mCameraEye.z);
	LODLength = sqrtf(LODLength);
	float tLODRatio = 1.0f - (LODLength - mGXD->mLODLengthInfo[0]) / (mGXD->mLODLengthInfo[1] - mGXD->mLODLengthInfo[0]);
	if (tLODRatio < 0.0f)
		tLODRatio = 0.0f;
	if (tLODRatio > 1.0f)
		tLODRatio = 1.0f;

	TRS();

	mGXD->mWorldMatrix = xTRSMatrix;

	for (int i = 0; i < mSkinNum; i++)
	{
		if (!mSkin[i].mCheckValidState)
			continue;
		if (tDiffuseMap && tDiffuseMap->mTexture)
		{
			mSkin[i].Draw(tDrawSort, tMotion, tFrame, tLODRatio, tDiffuseMap, tNormalMap, tSpecularMap);
		}
		else if (mSkin[i].mDiffuseMap.mTexture || !mSkin[0].mDiffuseMap.mTexture)
		{
			mSkin[i].Draw(tDrawSort, tMotion, tFrame, tLODRatio, 0, 0, 0);
		}
		else
		{
			mSkin[i].Draw(tDrawSort, tMotion, tFrame, tLODRatio, &mSkin[0].mDiffuseMap, &mSkin[0].mNormalMap, &mSkin[0].mSpecularMap);
		}
	}
}

void NSAPI SOBJECT2_FOR_GXD::Transform(int tTransformSort, float tCoord[3], D3DXMATRIX* tMatrix, float tResult[3])
{
	if (tTransformSort == 1)
	{
		tResult[0] = tCoord[0] * tMatrix->_11 + tCoord[1] * tMatrix->_21 + tCoord[2] * tMatrix->_31 + tMatrix->_41;
		tResult[1] = tCoord[0] * tMatrix->_12 + tCoord[1] * tMatrix->_22 + tCoord[2] * tMatrix->_32 + tMatrix->_42;
		tResult[2] = tCoord[0] * tMatrix->_13 + tCoord[1] * tMatrix->_23 + tCoord[2] * tMatrix->_33 + tMatrix->_43;
	}
	else
	{
		tResult[0] = tCoord[0] * tMatrix->_11 + tCoord[1] * tMatrix->_21 + tCoord[2] * tMatrix->_31;
		tResult[1] = tCoord[0] * tMatrix->_12 + tCoord[1] * tMatrix->_22 + tCoord[2] * tMatrix->_32;
		tResult[2] = tCoord[0] * tMatrix->_13 + tCoord[1] * tMatrix->_23 + tCoord[2] * tMatrix->_33;
	}
}

void NSAPI SOBJECT2_FOR_GXD::GetSkinCoord(int tSkinIndex, float tScale[3], float tCoord[3], float tAngle[3], MOTION2_FOR_GXD* tMotion, float tFrame, float tResult[3])
{
	int pFrame = (int)tFrame;

	if (!mCheckValidState)
	{
		return;
	}
	if (tSkinIndex < 0 || tSkinIndex >= mSkinNum)
	{
		return;
	}
	if (!mSkin[tSkinIndex].mCheckValidState)
	{
		return;
	}
	if (!tMotion || !tMotion->mCheckValidState)
	{
		return;
	}
	if (pFrame < 0 || pFrame >= tMotion->mFrameNum)
	{
		return;
	}

	float retT1[3], retT2[3], retT3[3], retT4[3];
	D3DXMATRIX* pKeyMatrix = &tMotion->mKeyMatrix[(tMotion->mBoneNum * pFrame)];
	float w0 = mSkin[tSkinIndex].mVertexBufferForBillboard[0].mW[0];
	float w1 = mSkin[tSkinIndex].mVertexBufferForBillboard[0].mW[1];
	float w2 = mSkin[tSkinIndex].mVertexBufferForBillboard[0].mW[2];
	float w3 = mSkin[tSkinIndex].mVertexBufferForBillboard[0].mW[3];
	BYTE b[4];
	memcpy(b, &mSkin[tSkinIndex].mVertexBufferForBillboard[0].mB, sizeof(b));
	Transform(1, mSkin[tSkinIndex].mVertexBufferForBillboard[0].mV, &pKeyMatrix[b[0]], retT1);
	Transform(1, mSkin[tSkinIndex].mVertexBufferForBillboard[0].mV, &pKeyMatrix[b[1]], retT2);
	Transform(1, mSkin[tSkinIndex].mVertexBufferForBillboard[0].mV, &pKeyMatrix[b[2]], retT3);
	Transform(1, mSkin[tSkinIndex].mVertexBufferForBillboard[0].mV, &pKeyMatrix[b[3]], retT4);

	D3DXVECTOR3 pV;
	pV.x = retT1[0] * w0 + retT2[0] * w1 + retT3[0] * w2 + retT4[0] * w3;
	pV.y = retT1[1] * w0 + retT2[1] * w1 + retT3[1] * w2 + retT4[1] * w3;
	pV.z = retT1[2] * w0 + retT2[2] * w1 + retT3[2] * w2 + retT4[2] * w3;

	TRS();

	D3DXVec3TransformCoord((D3DXVECTOR3*)tResult, &pV, &xTRSMatrix);
}


END_NS