#include "H01_Platform.h"

#include <Core/Math.h>
#include <Core/Memory.h>
#include <Core/FileScope.h>
#include <Core/ZlibScope.h>

#define MAX_FM_FILE_INFO_LENGTH 100

#define WORLD_WG_LOADED	1
#define WORLD_WM_LOADED	2

//#define GORET() { TRACEI(); goto RET; }
#define GORET() { goto RET; }

void WORLD_FOR_GXD::Init(void)
{
	mWaterWaveTextureSize = 256;
	mCheckValidState = 0;
	mTexture = 0;
	mWaterWaveTexture = 0;
	mShadowTexture.Init();
	mG3WMesh = 0;
	mWorldTris = 0;
	mMObject = 0;
	mMObjectFileName = 0;
	mMObjectInfo = 0;
	mPSystem = 0;
	mPSystemFileName = 0;
	mPObjectInfo = 0;
	mQuadtree = 0;
	mTextureTrisPostIndex = 0;
	mSaveDrawQuadtreeNodeIndex = 0;
	mSaveDrawWorldTrisFlag = 0;
	m_dwpIndexNumOfTexture = 0;
	mVertexBuffer = 0;
}

void WORLD_FOR_GXD::Free(void)
{
	int i;

	mWaterWaveTextureSize = 256;
	mCheckValidState = 0;
	if (mTexture)
	{
		for (i = 0; i < mTextureNum; i++)
		{
			mTexture[i].Free();
		}
		mem::release(&mTexture);
	}

	SAFE_RELEASE(mWaterWaveTexture);
	mShadowTexture.Free();
	if (mG3WMesh)
	{
		for (i = 0; i < mG3WMeshNum; i++)
		{
			mem::release(&mG3WMesh[i].mVertex);
			mem::release(&mG3WMesh[i].mUV);
			mem::release(&mG3WMesh[i].mTris);
		}
		mem::release(&mG3WMesh);
	}
	mem::release(&mWorldTris);

	FreeMObjectInfo();
	FreePObjectInfo();

	if (mQuadtree)
	{
		for (i = 0; i < mTotalQuadtreeNodeNum; i++)
		{
			mem::release(&mQuadtree[i].mTrisIndex);
		}
		mem::release(&mQuadtree);
	}

	mem::release(&mTextureTrisPostIndex);
	mem::release(&mSaveDrawQuadtreeNodeIndex);
	mem::release(&mSaveDrawWorldTrisFlag);
	mem::release(&m_dwpIndexNumOfTexture);
	mem::release(&mVertexBuffer);
}

//#define WORLD_TEA1
BOOL WORLD_FOR_GXD::LoadWG(char* tFileName, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData)
{
	BOOL result = FALSE;
	int i;

	if (mCheckValidState)
		return 0;

	FileScope f(tFileName);

	if (!f.opened)
		return 0;

	ZlibScope z(&f);
	if (z.error)
		GORET();

	int pos = 0;

	mem::cpy(&mWorldTrisNum, z.mOriginal, 4, &pos);

	BOOL isTEA1 = FALSE;
#ifdef WORLD_TEA1
	char tea1[4];
	memcpy(tea1, z.mOriginal, 4);
	isTEA1 = tea1[0] == 'T' && tea1[1] == 'E' && tea1[2] == 'A' && tea1[3] == '1';
	if (isTEA1)
	{
		mem::cpy(&mWorldTrisNum, z.mOriginal, 4, &pos);
	}
#endif

	int wtSize = sizeof(WORLDTRIS_FOR_GXD) * mWorldTrisNum;
	//printf("%s >> wnum:%d, wsize:%d\n", tFileName, mWorldTrisNum, wtSize);
	mWorldTris = mem::alloc<WORLDTRIS_FOR_GXD*>(wtSize);
	if (!mWorldTris)
		GORET();

	mem::cpy(mWorldTris, z.mOriginal, wtSize, &pos);

#ifndef WORLD_TEA1

	mem::cpy(&mTotalQuadtreeNodeNum, z.mOriginal, 4, &pos);
	mem::cpy(&mMaxQuadtreeNodeLeafNum, z.mOriginal, 4, &pos);

#else

	if (!isTEA1)
	{
		mem::cpy(&mTotalQuadtreeNodeNum, z.mOriginal, 4, &pos);
		mem::cpy(&mMaxQuadtreeNodeLeafNum, z.mOriginal, 4, &pos);
	}

	if (isTEA1)
	{
		unsigned int v37[2];
		mem::cpy(v37, z.mOriginal, 8, &pos);


		extern int MOBJECT_TEA1(int IsEnc1OrDec0, unsigned int* value, int value_length);
		if (!MOBJECT_TEA1(0, v37, 2))
			GORET();

		mTotalQuadtreeNodeNum = v37[0];
		mMaxQuadtreeNodeLeafNum = v37[1];
	}
#endif

	int qtSize = sizeof(QUADTREENODE_FOR_GXD) * mTotalQuadtreeNodeNum;
	mQuadtree = mem::alloc<QUADTREENODE_FOR_GXD*>(qtSize);
	if (!mQuadtree)
		GORET();

	for (i = 0; i < mTotalQuadtreeNodeNum; i++)
	{
		mQuadtree[i].mTrisNum = 0;
		mQuadtree[i].mTrisIndex = 0;
	}
	for (i = 0; i < mTotalQuadtreeNodeNum; i++)
	{
		mem::cpy(&mQuadtree[i].mBoxMin, z.mOriginal, 12, &pos);
		mem::cpy(&mQuadtree[i].mBoxMax, z.mOriginal, 12, &pos);
		mem::cpy(&mQuadtree[i].mTrisNum, z.mOriginal, 4, &pos);

		BOOL tCheckExistTrisIndex;
		mem::cpy(&tCheckExistTrisIndex, z.mOriginal, 4, &pos);
		if (tCheckExistTrisIndex)
		{
			mQuadtree[i].mTrisIndex = mem::alloc<int*>(4 * mQuadtree[i].mTrisNum);
			if (!mQuadtree[i].mTrisIndex)
				GORET();
			mem::cpy(mQuadtree[i].mTrisIndex, z.mOriginal, 4 * mQuadtree[i].mTrisNum, &pos);
		}
		mem::cpy(mQuadtree[i].mChildNodeIndex, z.mOriginal, 16, &pos);
	}

	if (!f.Read(&mTextureNum, 4))
		GORET();

	mTexture = mem::alloc<TEXTURE_FOR_GXD*>(sizeof(TEXTURE_FOR_GXD) * mTextureNum);
	if (!mTexture)
		GORET();

	for (i = 0; i < mTextureNum; i++)
		mTexture[i].Init();

	for (i = 0; i < mTextureNum; i++)
	{
		if (!mTexture[i].Load(f.hfile, tCheckCreateTexture, tCheckRemoveFileData))
			GORET();
	}

	mTextureTrisPostIndex = mem::alloc<int*>(4 * mTextureNum);
	if (!mTextureTrisPostIndex)
		GORET();

	if (!f.Read(mTextureTrisPostIndex, 4 * mTextureNum))
		GORET();

	if (!f.Close())
		GORET();

	for (i = 0; i < mTextureNum; i++)
	{
		if (mTexture[i].mProcessModeCase == 3)
			break;
	}

	if (i < mTextureNum)
		MakeWaterWaveTexture();

	mSaveDrawQuadtreeNodeIndex = mem::alloc<int*>(4 * mMaxQuadtreeNodeLeafNum);
	if (!mSaveDrawQuadtreeNodeIndex)
		GORET();

	mSaveDrawWorldTrisFlag = mem::alloc<int*>(4 * mWorldTrisNum);
	if (!mSaveDrawWorldTrisFlag)
		GORET();

	m_dwpIndexNumOfTexture = mem::alloc<LPDWORD>(4 * mTextureNum);
	if (!m_dwpIndexNumOfTexture)
		GORET();

	mVertexBuffer = mem::alloc<WORLDVERTEXONLY_FOR_GXD*>(sizeof(WORLDVERTEXONLY_FOR_GXD) * mWorldTrisNum);
	if (!mVertexBuffer)
		GORET();

	result = TRUE;
	mLoadSort = WORLD_WG_LOADED;
	mCheckValidState = TRUE;

RET:

	if (!result)
		Free();

	return result;
}

BOOL WORLD_FOR_GXD::LoadWM(char* tFileName)
{
	if (mCheckValidState)
		return 0;

	BOOL result = FALSE;
	int index01;
	int pos = 0;
	BOOL tCheckExistTrisIndex;

	FileScope f(tFileName);
	if (!f.opened)
		return 0;

	ZlibScope z(&f);
	if (z.error)
		GORET();

	mem::cpy(&mWorldTrisNum, z.mOriginal, 4, &pos);
	mWorldTris = mem::alloc<WORLDTRIS_FOR_GXD*>(mWorldTrisNum * sizeof(WORLDTRIS_FOR_GXD));
	if (!mWorldTris)
		GORET();

	mem::cpy(&mWorldTris[0], z.mOriginal, mWorldTrisNum * sizeof(WORLDTRIS_FOR_GXD), &pos);
	mem::cpy(&mTotalQuadtreeNodeNum, z.mOriginal, 4, &pos);
	mem::cpy(&mMaxQuadtreeNodeLeafNum, z.mOriginal, 4, &pos);

	mQuadtree = mem::alloc<QUADTREENODE_FOR_GXD*>((mTotalQuadtreeNodeNum * sizeof(QUADTREENODE_FOR_GXD)));
	if (mQuadtree == NULL)
		GORET();
	for (index01 = 0; index01 < mTotalQuadtreeNodeNum; index01++)
	{
		mQuadtree[index01].mTrisNum = 0;
		mQuadtree[index01].mTrisIndex = NULL;
		mem::cpy(&mQuadtree[index01].mBoxMin[0], z.mOriginal, 12, &pos);
		mem::cpy(&mQuadtree[index01].mBoxMax[0], z.mOriginal, 12, &pos);
		mem::cpy(&mQuadtree[index01].mTrisNum, z.mOriginal, 4, &pos);
		mem::cpy(&tCheckExistTrisIndex, z.mOriginal, 4, &pos);
		if (tCheckExistTrisIndex)
		{
			int trisIdxSize = mQuadtree[index01].mTrisNum * 4;
			mQuadtree[index01].mTrisIndex = mem::alloc<int*>(trisIdxSize);
			if (mQuadtree[index01].mTrisIndex == NULL)
				GORET();
			mem::cpy(&mQuadtree[index01].mTrisIndex[0], z.mOriginal, trisIdxSize, &pos);
		}
		mem::cpy(&mQuadtree[index01].mChildNodeIndex[0], z.mOriginal, 16, &pos);
	}

	if (f.Close())
	{
		result = TRUE;
		mLoadSort = WORLD_WM_LOADED;
		mCheckValidState = TRUE;
	}

RET:

	if (!result)
		Free();


	return result;
}

BOOL WORLD_FOR_GXD::LoadWO(char* tFileName, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData)
{
	BOOL result = FALSE;
	int i;

	if (!mCheckValidState || mLoadSort != WORLD_WG_LOADED)
		return 0;

	FreeMObjectInfo();

	FileScope f(tFileName);

	if (!f.Read(&mMObjectNum, 4))
		return 0;
	if (!mMObjectNum)
	{
		result = f.Close();
		GORET();
	}

	mMObject = mem::alloc<MOBJECT_FOR_GXD*>(sizeof(MOBJECT_FOR_GXD) * mMObjectNum);
	if (!mMObject)
		GORET();
	for (i = 0; i < mMObjectNum; i++)
		mMObject[i].Init();
	for (i = 0; i < mMObjectNum; i++)
	{
		if (!mMObject[i].Load(f.hfile, tCheckCreateTexture, tCheckRemoveFileData))
			GORET();
	}

	int mfSize = MAX_FM_FILE_INFO_LENGTH * mMObjectNum;
	mMObjectFileName = mem::alloc<char*>(mfSize);
	if (!mMObjectFileName)
		GORET();

	if (!f.Read(mMObjectFileName, mfSize))
		GORET();

	if (!f.Read(&mMObjectInfoNum, 4))
		GORET();

	if (mMObjectInfoNum > 0)
	{
		mMObjectInfo = mem::alloc<MOBJECTINFO_FOR_GXD*>(sizeof(MOBJECTINFO_FOR_GXD) * mMObjectInfoNum);
		if (!mMObjectInfo)
			GORET();

		for (i = 0; i < mMObjectInfoNum; i++)
		{
			if (!f.Read(&mMObjectInfo[i].mIndex, 4) || !f.Read(mMObjectInfo[i].mCoord, 12) || !f.Read(mMObjectInfo[i].mAngle, 12))
				GORET();
		}
		for (i = 0; i < mMObjectInfoNum; i++)
		{
			mMObjectInfo[i].mFrame = mGXD->GetRandomNumber(0.0, 100.0f);
			mMObjectInfo[i].mPostTimeForEffect = mGXD->GetRandomNumber(0.0, 100.0f);
		}
	}

	result = f.Close();

RET:

	if (!result)
		FreeMObjectInfo();

	return result;
}

void WORLD_FOR_GXD::FreeMObjectInfo(void)
{
	int i;

	if (mMObject)
	{
		for (i = 0; i < mMObjectNum; i++)
			mMObject[i].Free();
		mem::release(&mMObject);
	}
	mem::release(&mMObjectFileName);
	mem::release(&mMObjectInfo);
}

BOOL WORLD_FOR_GXD::LoadWP(char* tFileName, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData)
{
	BOOL result = FALSE;
	int i;

	if (!mCheckValidState || mLoadSort != WORLD_WG_LOADED)
		return 0;

	FreePObjectInfo();

	FileScope f(tFileName);

	if (!f.opened)
		GORET();

	if (!f.Read(&mPSystemNum, 4))
		GORET();

	if (!mPSystemNum)
	{
		result = f.Close();
		GORET();
	}
	mPSystem = mem::alloc<PSYSTEM_FOR_GXD*>(sizeof(PSYSTEM_FOR_GXD) * mPSystemNum);
	if (!mPSystem)
		GORET();

	for (i = 0; i < mPSystemNum; i++)
		mPSystem[i].Init();

	for (i = 0; i < mPSystemNum; i++)
	{
		if (!mPSystem[i].Load(f.hfile, tCheckCreateTexture, tCheckRemoveFileData))
			GORET();
	}

	int mfSize = MAX_FM_FILE_INFO_LENGTH * mPSystemNum;
	mPSystemFileName = mem::alloc<char*>(mfSize);
	if (!mPSystemFileName)
		GORET();
	if (!f.Read(mPSystemFileName, mfSize))
		GORET();

	if (!f.Read(&mPObjectInfoNum, 4))
		GORET();

	if (mPObjectInfoNum > 0)
	{
		mPObjectInfo = mem::alloc<POBJECTINFO_FOR_GXD*>(sizeof(POBJECTINFO_FOR_GXD) * mPObjectInfoNum);
		for (i = 0; i < mPObjectInfoNum; i++)
		{
			if (!f.Read(&mPObjectInfo[i].mIndex, 4))
				GORET();
			if (!f.Read(&mPObjectInfo[i].mCoord, 12))
				GORET();
			if (!f.Read(&mPObjectInfo[i].mAngle, 12))
				GORET();
		}
		for (i = 0; i < mPObjectInfoNum; i++)
			mPObjectInfo[i].mParticle.Init();
	}

	result = f.Close();


RET:

	if (!result)
		FreePObjectInfo();

	return result;

}

void WORLD_FOR_GXD::FreePObjectInfo(void)
{
	int i;

	if (mPSystem)
	{
		for (i = 0; i < mPSystemNum; i++)
			mPSystem[i].Free();
		mem::release(&mPSystem);
	}
	mem::release(&mPSystemFileName);

	if (mPObjectInfo)
	{
		for (i = 0; i < mPObjectInfoNum; i++)
		{
			mPObjectInfo[i].mParticle.Free();
		}
		mem::release(&mPObjectInfo);
	}
}

void WORLD_FOR_GXD::Update(float tFrameRatio, float tTime)
{
	int i;

	if (!mCheckValidState || mLoadSort != WORLD_WG_LOADED)
		return;

	if (mMObjectInfo)
	{
		for (i = 0; i < mMObjectInfoNum; i++)
		{
			for (mMObjectInfo[i].mFrame = tFrameRatio * tTime + mMObjectInfo[i].mFrame;
				mMObjectInfo[i].mFrame > mMObject[mMObjectInfo[i].mIndex].mMesh->mFrameNum - 1;
				mMObjectInfo[i].mFrame = mMObjectInfo[i].mFrame - mMObject[mMObjectInfo[i].mIndex].mMesh->mFrameNum)
			{
				;
			}
		}
	}
	if (mPObjectInfo)
	{
		for (i = 0; i < mPObjectInfoNum; i++)
		{
			if (mPObjectInfo[i].mParticle.mCheckValidState)
				mPObjectInfo[i].mParticle.Update(tTime, mPObjectInfo[i].mCoord, mPObjectInfo[i].mAngle);
			else
				mPObjectInfo[i].mParticle.Set(&mPSystem[mPObjectInfo[i].mIndex]);
		}
	}
}

void WORLD_FOR_GXD::DrawWithWM(void)
{
	if (!mCheckValidState || mLoadSort != 2) {
		return;  // Early exit if the state is invalid or load sort is not equal to 2
	}

	// Allocation size for drawing quadtree node indices
	SIZE_T size = sizeof(int) * mMaxQuadtreeNodeLeafNum;
	HANDLE processHeap = GetProcessHeap();
	mSaveDrawQuadtreeNodeIndex = (int*)HeapAlloc(processHeap, HEAP_ZERO_MEMORY, size);

	if (mSaveDrawQuadtreeNodeIndex == NULL) {
		return;  // Exit if memory allocation fails
	}

	mSaveDrawQuadtreeNodeNum = 0;
	RecursionForDrawWithWM(0);  // Assuming this function sets mSaveDrawQuadtreeNodeNum

	IDirect3DDevice9* device = mGXD[0].mGraphicDevice;  // Assuming mGXD is accessible
	device->SetFVF(530);  // Example FVF value, adjust as needed

	// Initialize the world matrix to identity
	D3DXMATRIX identityMatrix;
	D3DXMatrixIdentity(&identityMatrix);
	device->SetTransform(D3DTS_WORLD, &identityMatrix);
	device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);

	for (int i = 0; i < mSaveDrawQuadtreeNodeNum; ++i) {
		int nodeIndex = mSaveDrawQuadtreeNodeIndex[i];
		QUADTREENODE_FOR_GXD& node = mQuadtree[nodeIndex];

		for (int j = 0; j < node.mTrisNum; ++j) {
			int trisIndex = node.mTrisIndex[j];
			WORLDTRIS_FOR_GXD& tris = mWorldTris[trisIndex];

			if (mGXD[0].mCameraEye.z * tris.mPlaneInfo[2] +
				mGXD[0].mCameraEye.y * tris.mPlaneInfo[1] +
				mGXD[0].mCameraEye.x * tris.mPlaneInfo[0] >= tris.mPlaneInfo[3]) {

				float radius = 2 * tris.mSphereInfo[3];
				if (mGXD->CheckSphereInFrustumForWorld(tris.mSphereInfo, radius)) {
					device->DrawPrimitiveUP(D3DPT_TRIANGLELIST, 1, &tris.mVertex, sizeof(WORLDVERTEX_FOR_GXD));
				}
			}
		}
	}

	device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);

	// Free the allocated memory
	HeapFree(processHeap, 0, mSaveDrawQuadtreeNodeIndex);
	mSaveDrawQuadtreeNodeIndex = NULL;
}

void WORLD_FOR_GXD::Draw(int tDrawSort, BOOL tCheckDrawWaterEffect, float tWaterEffectValue, BOOL tCheckDrawCameraSpecularEffect, float tPostLimitCoord[3], float tPostLimitLength, float tPostLengthRatioForBlendValue)
{
	float v14;
	float xyz;
	float v31;
	BYTE v33;
	float v35;
	float v36;
	float v51;
	D3DXMATRIX v52;
	int i, k;
	int ii;
	float tScale[3] = { 1,1,1 };

	if (!mCheckValidState)
		return;
	if (mLoadSort != WORLD_WG_LOADED)
		return;
	if (tDrawSort < 1 || tDrawSort > 2)
		return;

	v35 = mGXD->GetTotalElapsedSeconds();
	v51 = tPostLimitLength * tPostLimitLength;
	v36 = (1.0f - tPostLengthRatioForBlendValue) * tPostLimitLength;
	if (v36 < 0.0f || tPostLimitLength <= v36)
		v36 = tPostLimitLength + tPostLimitLength;
	if (tDrawSort == 1)
	{
		mSaveDrawQuadtreeNodeNum = 0;
		ZeroMemory(mSaveDrawWorldTrisFlag, 4 * mWorldTrisNum);
		ZeroMemory(m_dwpIndexNumOfTexture, 4 * mTextureNum);
		RecursionForDraw(0);
		if (mSaveDrawQuadtreeNodeNum > 0)
		{
#if 1
			for (i = 0; i < mTotalQuadtreeNodeNum; i++)
			{
				QUADTREENODE_FOR_GXD* q = &mQuadtree[i];
				int qIndex = mSaveDrawQuadtreeNodeIndex[i];
				for (k = 0; k < q->mTrisNum && q->mTrisIndex; k++)
				{
					int trisIndex = q->mTrisIndex[k];
					if (mSaveDrawWorldTrisFlag[trisIndex] != 1)
					{
						mSaveDrawWorldTrisFlag[trisIndex] = 1;
						WORLDTRIS_FOR_GXD* v40 = &mWorldTris[trisIndex];
						if (mGXD->mCameraEye.z * v40->mPlaneInfo[2] + mGXD->mCameraEye.y * v40->mPlaneInfo[1] + mGXD->mCameraEye.x * v40->mPlaneInfo[0] >= v40->mPlaneInfo[3])
						{
							if (mGXD->CheckSphereInFrustumForWorld(v40->mSphereInfo, v40->mSphereInfo[3]))
							{
								memcpy(&mVertexBuffer[m_dwpIndexNumOfTexture[v40->mTextureIndex] + mTextureTrisPostIndex[v40->mTextureIndex]], v40->mVertex, sizeof(WORLDVERTEXONLY_FOR_GXD));
								m_dwpIndexNumOfTexture[v40->mTextureIndex]++;
							}
						}
					}
				}
			}
#else
			for (i = 0; i < mSaveDrawQuadtreeNodeNum; i++)
			{
				int a2 = 0;
				int qIndex = mSaveDrawQuadtreeNodeIndex[i];
				QUADTREENODE_FOR_GXD* q = &mQuadtree[qIndex];
				for (k = 0; k < q->mTrisNum; k++)
				{
					int trisIndex = q->mTrisIndex[k];
					if (mSaveDrawWorldTrisFlag[trisIndex] != 1)
					{
						mSaveDrawWorldTrisFlag[trisIndex] = 1;
						WORLDTRIS_FOR_GXD* v40 = &mWorldTris[trisIndex];
						if (mGXD->mCameraEye.z * v40->mPlaneInfo[2] + mGXD->mCameraEye.y * v40->mPlaneInfo[1] + mGXD->mCameraEye.x * v40->mPlaneInfo[0] >= v40->mPlaneInfo[3])
						{
							if (mGXD->CheckSphereInFrustumForWorld(v40->mSphereInfo, v40->mSphereInfo[3]))
							{
								memcpy(&mVertexBuffer[m_dwpIndexNumOfTexture[v40->mTextureIndex] + mTextureTrisPostIndex[v40->mTextureIndex]], v40->mVertex, sizeof(WORLDVERTEXONLY_FOR_GXD));
								m_dwpIndexNumOfTexture[v40->mTextureIndex]++;
							}
						}
					}
				}
			}
#endif
		}

		//mGXD->mGraphicDevice->SetStreamSource(0, (IDirect3DVertexBuffer9*)mVertexBuffer, 0, sizeof(WORLDVERTEX_FOR_GXD));
		mGXD->mGraphicDevice->SetFVF(WORLD_FVF);
		D3DXMatrixIdentity(&mGXD->mWorldMatrix);
		mGXD->mGraphicDevice->SetTransform(D3DTS_WORLD, &mGXD->mWorldMatrix);

		mGXD->mGraphicDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
		if (mShadowTexture.mCheckValidState)
		{
			mGXD->mGraphicDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
			mGXD->mGraphicDevice->SetTexture(1, mShadowTexture.mTexture);
		}
		mGXD->mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
		mGXD->mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
		for (ii = 0; ii < mTextureNum; ++ii)
		{
			if (mTexture[ii].mProcessModeCase == 2 && m_dwpIndexNumOfTexture[ii])
			{
				mGXD->mGraphicDevice->SetTexture(0, mTexture[ii].mTexture);
				mGXD->mGraphicDevice->DrawPrimitiveUP(D3DPT_TRIANGLELIST, m_dwpIndexNumOfTexture[ii], &mVertexBuffer[mTextureTrisPostIndex[ii]], sizeof(WORLDVERTEX_FOR_GXD));
			}
		}
		mGXD->mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
		mGXD->mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
		for (ii = 0; ii < mTextureNum; ++ii)
		{
			if (mTexture[ii].mProcessModeCase == 4 && m_dwpIndexNumOfTexture[ii])
			{
				mGXD->mGraphicDevice->SetTexture(0, mTexture[ii].mTexture);
				mGXD->mGraphicDevice->DrawPrimitiveUP(D3DPT_TRIANGLELIST, m_dwpIndexNumOfTexture[ii], &mVertexBuffer[mTextureTrisPostIndex[ii]], sizeof(WORLDVERTEX_FOR_GXD));
			}
		}
		if (mShadowTexture.mCheckValidState)
		{
			mGXD->mGraphicDevice->SetTextureStageState(1, (D3DTEXTURESTAGESTATETYPE)1, 1);
			mGXD->mGraphicDevice->SetTexture(1, 0);
		}
		for (ii = 0; ii < mTextureNum; ++ii)
		{
			if (mTexture[ii].mProcessModeCase == 1 && !mTexture[ii].mAlphaModeCase && m_dwpIndexNumOfTexture[ii])
			{
				mGXD->mGraphicDevice->SetTexture(0, mTexture[ii].mTexture);
				mGXD->mGraphicDevice->DrawPrimitiveUP(D3DPT_TRIANGLELIST, m_dwpIndexNumOfTexture[ii], &mVertexBuffer[mTextureTrisPostIndex[ii]], sizeof(WORLDVERTEX_FOR_GXD));
			}
		}
		for (ii = 0; ii < mTextureNum; ++ii)
		{
			if (mTexture[ii].mProcessModeCase == 3 && !mTexture[ii].mAlphaModeCase && m_dwpIndexNumOfTexture[ii])
				break;
		}

		if (ii < mTextureNum)
		{
			mGXD->mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
			mGXD->mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
			if (tCheckDrawWaterEffect && mWaterWaveTexture)
			{
				D3DXMatrixIdentity(&v52);
				v14 = v35 * 10.0f;
				v52._11 = cosf(v14) * tWaterEffectValue;
				v52._12 = sinf(v14) * -tWaterEffectValue;
				v52._21 = sinf(v14) * tWaterEffectValue;
				v52._22 = cosf(v14) * tWaterEffectValue;
				mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_BUMPENVMAPLUMINANCE);
				mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_BUMPENVMAT00, GXD::F2DW(v52._11));
				mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_BUMPENVMAT01, GXD::F2DW(v52._12));
				mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_BUMPENVMAT10, GXD::F2DW(v52._21));
				mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_BUMPENVMAT11, GXD::F2DW(v52._22));
				mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_BUMPENVLSCALE, GXD::F2DW(1.0f));
				mGXD->mGraphicDevice->SetTexture(0, mWaterWaveTexture);
				mGXD->mGraphicDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
				mGXD->mGraphicDevice->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
			}
			for (ii = 0; ii < mTextureNum; ++ii)
			{
				if (mTexture[ii].mProcessModeCase == 3 && m_dwpIndexNumOfTexture[ii])
				{
					if (tCheckDrawWaterEffect && mWaterWaveTexture)
						mGXD->mGraphicDevice->SetTexture(1, mTexture[ii].mTexture);
					else
						mGXD->mGraphicDevice->SetTexture(0, mTexture[ii].mTexture);
					mGXD->mGraphicDevice->DrawPrimitiveUP(D3DPT_TRIANGLELIST, m_dwpIndexNumOfTexture[ii], &mVertexBuffer[mTextureTrisPostIndex[ii]], sizeof(WORLDVERTEX_FOR_GXD));
				}
			}
			if (tCheckDrawWaterEffect && mWaterWaveTexture)
			{
				mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
				mGXD->mGraphicDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
				mGXD->mGraphicDevice->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
				mGXD->mGraphicDevice->SetTexture(1, 0);
				mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_BUMPENVLSCALE, GXD::F2DW(0.0f));
			}
			mGXD->mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
			mGXD->mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
		}
		mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
		mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHAREF, 128);

		for (ii = 0; ii < mTextureNum; ++ii)
		{
			//if (mTexture[ii].mProcessModeCase == 1 && mTexture[ii].mProcessModeCase == 1 && m_dwpIndexNumOfTexture[ii])
			if (mTexture[ii].mProcessModeCase == 1 && mTexture[ii].mAlphaModeCase == 1 && m_dwpIndexNumOfTexture[ii])
			{
				mGXD->mGraphicDevice->SetTexture(0, mTexture[ii].mTexture);
				mGXD->mGraphicDevice->DrawPrimitiveUP(D3DPT_TRIANGLELIST, m_dwpIndexNumOfTexture[ii], &mVertexBuffer[mTextureTrisPostIndex[ii]], sizeof(WORLDVERTEX_FOR_GXD));
			}
		}
		for (ii = 0; ii < mTextureNum; ++ii)
		{
			//if (mTexture[ii].mProcessModeCase == 3 && mTexture[ii].mProcessModeCase == 1 && m_dwpIndexNumOfTexture[ii])
			if (mTexture[ii].mProcessModeCase == 3 && mTexture[ii].mAlphaModeCase == 1 && m_dwpIndexNumOfTexture[ii])
				break;
		}
		if (ii < mTextureNum)
		{
			mGXD->mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
			mGXD->mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);

			D3DXMatrixIdentity(&v52);
			v14 = v35 * 10.0f;
			v52._11 = cosf(v14) * tWaterEffectValue;
			v52._12 = sinf(v14) * -tWaterEffectValue;
			v52._21 = sinf(v14) * tWaterEffectValue;
			v52._22 = cosf(v14) * tWaterEffectValue;
			mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_BUMPENVMAPLUMINANCE);
			mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_BUMPENVMAT00, GXD::F2DW(v52._11));
			mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_BUMPENVMAT01, GXD::F2DW(v52._12));
			mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_BUMPENVMAT10, GXD::F2DW(v52._21));
			mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_BUMPENVMAT11, GXD::F2DW(v52._22));
			mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_BUMPENVLSCALE, DWORD(1.0f));
			mGXD->mGraphicDevice->SetTexture(0, mWaterWaveTexture);
			mGXD->mGraphicDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
			mGXD->mGraphicDevice->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);

			for (ii = 0; ii < mTextureNum; ++ii)
			{
				if (mTexture[ii].mProcessModeCase == 3 && m_dwpIndexNumOfTexture[ii])
				{
					if (tCheckDrawWaterEffect && mWaterWaveTexture)
						mGXD->mGraphicDevice->SetTexture(1, mTexture[ii].mTexture);
					else
						mGXD->mGraphicDevice->SetTexture(0, mTexture[ii].mTexture);
					mGXD->mGraphicDevice->DrawPrimitiveUP(D3DPT_TRIANGLELIST, m_dwpIndexNumOfTexture[ii], &mVertexBuffer[mTextureTrisPostIndex[ii]], sizeof(WORLDVERTEX_FOR_GXD));
				}
			}
			if (tCheckDrawWaterEffect && mWaterWaveTexture)
			{
				mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
				mGXD->mGraphicDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
				mGXD->mGraphicDevice->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
				mGXD->mGraphicDevice->SetTexture(1, 0);
			}
			mGXD->mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
			mGXD->mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);

		}
		mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHAREF, 0);
		mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
		mGXD->mGraphicDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);

		if (mMObjectInfo)
		{
			for (i = 0; i < mMObjectInfoNum; ++i)
			{
				MOBJECTINFO_FOR_GXD* m = &mMObjectInfo[i];
				//xyz = GetLengthXYZ(tPostLimitCoord, m->mCoord);
				xyz = (tPostLimitCoord[0] - m->mCoord[0]) * (tPostLimitCoord[0] - m->mCoord[0])
					+ (tPostLimitCoord[1] - m->mCoord[1]) * (tPostLimitCoord[1] - m->mCoord[1])
					+ (tPostLimitCoord[2] - m->mCoord[2]) * (tPostLimitCoord[2] - m->mCoord[2]);
				if (v51 >= xyz)
				{
					v31 = sqrtf(xyz);
					v33 = v36 <= v31 ? static_cast<BYTE>((v31 - v36) * 255.0f / (tPostLimitLength - v36)) : 0;
					if (!v33)
						mMObject[m->mIndex].Draw(1, m->mFrame, m->mCoord, m->mAngle, m->mPostTimeForEffect, 0, tCheckDrawCameraSpecularEffect, 0, tScale);
				}
			}
		}
		return;
	}

	//mGXD->mGraphicDevice->SetStreamSource(0, (IDirect3DVertexBuffer9*)mVertexBuffer, 0, sizeof(WORLDVERTEX_FOR_GXD));
	mGXD->mGraphicDevice->SetFVF(WORLD_FVF);
	D3DXMatrixIdentity(&mGXD->mWorldMatrix);
	mGXD->mGraphicDevice->SetTransform(D3DTS_WORLD, &mGXD->mWorldMatrix);
	mGXD->mGraphicDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
	mGXD->mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
	mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	for (ii = 0; ii < mTextureNum; ++ii)
	{
		if (mTexture[ii].mProcessModeCase == 1 && mTexture[ii].mAlphaModeCase == 2 && m_dwpIndexNumOfTexture[ii])
		{
			mGXD->mGraphicDevice->SetTexture(0, mTexture[ii].mTexture);
			mGXD->mGraphicDevice->DrawPrimitiveUP(D3DPT_TRIANGLELIST, m_dwpIndexNumOfTexture[ii], &mVertexBuffer[mTextureTrisPostIndex[ii]], sizeof(WORLDVERTEX_FOR_GXD));
		}
	}
	for (ii = 0; ii < mTextureNum; ++ii)
	{
		if (mTexture[ii].mProcessModeCase == 3 && mTexture[ii].mAlphaModeCase == 2 && m_dwpIndexNumOfTexture[ii])
			break;
	}
	if (ii < mTextureNum)
	{
		mGXD->mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
		mGXD->mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
		if (tCheckDrawWaterEffect && mWaterWaveTexture)
		{
			D3DXMatrixIdentity(&v52);
			v14 = v35 * 10.0f;
			v52._11 = cosf(v14) * tWaterEffectValue;
			v52._12 = sinf(v14) * -tWaterEffectValue;
			v52._21 = sinf(v14) * tWaterEffectValue;
			v52._22 = cosf(v14) * tWaterEffectValue;
			mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_BUMPENVMAPLUMINANCE);
			mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_BUMPENVMAT00, GXD::F2DW(v52._11));
			mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_BUMPENVMAT01, GXD::F2DW(v52._12));
			mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_BUMPENVMAT10, GXD::F2DW(v52._21));
			mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_BUMPENVMAT11, GXD::F2DW(v52._22));
			mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_BUMPENVLSCALE, GXD::F2DW(1.0f));
			mGXD->mGraphicDevice->SetTexture(0, mWaterWaveTexture);
			mGXD->mGraphicDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
			mGXD->mGraphicDevice->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
		}
		for (ii = 0; ii < mTextureNum; ++ii)
		{
			if (mTexture[ii].mProcessModeCase == 3 && m_dwpIndexNumOfTexture[ii])
			{
				if (tCheckDrawWaterEffect && mWaterWaveTexture)
					mGXD->mGraphicDevice->SetTexture(1, mTexture[ii].mTexture);
				else
					mGXD->mGraphicDevice->SetTexture(0, mTexture[ii].mTexture);
				mGXD->mGraphicDevice->DrawPrimitiveUP(D3DPT_TRIANGLELIST, m_dwpIndexNumOfTexture[ii], &mVertexBuffer[mTextureTrisPostIndex[ii]], sizeof(WORLDVERTEX_FOR_GXD));
			}
		}
		if (tCheckDrawWaterEffect && mWaterWaveTexture)
		{
			mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
			mGXD->mGraphicDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
			mGXD->mGraphicDevice->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
			mGXD->mGraphicDevice->SetTexture(1, 0);
		}
		mGXD->mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
		mGXD->mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
	}
	mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
	mGXD->mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
	mGXD->mGraphicDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);

	if (mMObjectInfo)
	{
		for (i = 0; i < mMObjectInfoNum; ++i)
		{
			MOBJECTINFO_FOR_GXD* m = &mMObjectInfo[i];
			//xyz = GetLengthXYZ(tPostLimitCoord, m->mCoord);
			xyz = (tPostLimitCoord[0] - m->mCoord[0]) * (tPostLimitCoord[0] - m->mCoord[0])
				+ (tPostLimitCoord[1] - m->mCoord[1]) * (tPostLimitCoord[1] - m->mCoord[1])
				+ (tPostLimitCoord[2] - m->mCoord[2]) * (tPostLimitCoord[2] - m->mCoord[2]);
			if (v51 >= xyz)
			{
				v31 = sqrtf(xyz);
				if (v36 <= v31)
					v33 = static_cast<BYTE>((v31 - v36) * 255.0f / (tPostLimitLength - v36));
				else
					v33 = 0;
				if (v33)
					mMObject[m->mIndex].Draw(1, m->mFrame, m->mCoord, m->mAngle, m->mPostTimeForEffect, 0, tCheckDrawCameraSpecularEffect, 0, tScale);
				mMObject[m->mIndex].Draw(2, m->mFrame, m->mCoord, m->mAngle, m->mPostTimeForEffect, 0, tCheckDrawCameraSpecularEffect, 0, tScale);
			}
		}
	}
	if (mPObjectInfo)
	{
		mGXD->BeginForPOBJECT();
		for (i = 0; i < mPObjectInfoNum; ++i)
		{
			POBJECTINFO_FOR_GXD* p = &mPObjectInfo[i];
			//xyz = GetLengthXYZ(tPostLimitCoord, mPObjectInfo[i].mCoord);
			xyz = (tPostLimitCoord[0] - p->mCoord[0]) * (tPostLimitCoord[0] - p->mCoord[0])
				+ (tPostLimitCoord[1] - p->mCoord[1]) * (tPostLimitCoord[1] - p->mCoord[1])
				+ (tPostLimitCoord[2] - p->mCoord[2]) * (tPostLimitCoord[2] - p->mCoord[2]);
			if (v51 >= xyz)
				p->mParticle.Draw();
		}
		mGXD->EndForPOBJECT();
	}
}

void WORLD_FOR_GXD::RecursionForDraw(int tParentNodeIndex)
{
	if (mQuadtree[tParentNodeIndex].mTrisNum && mGXD->CheckBoxInFrustum(mQuadtree[tParentNodeIndex].mBoxMin, mQuadtree[tParentNodeIndex].mBoxMax))
	{
		if (mQuadtree[tParentNodeIndex].mChildNodeIndex[0] == -1)
		{
			mSaveDrawQuadtreeNodeIndex[mSaveDrawQuadtreeNodeNum++] = tParentNodeIndex;
		}
		else
		{
			RecursionForDraw(mQuadtree[tParentNodeIndex].mChildNodeIndex[0]);
			RecursionForDraw(mQuadtree[tParentNodeIndex].mChildNodeIndex[1]);
			RecursionForDraw(mQuadtree[tParentNodeIndex].mChildNodeIndex[2]);
			RecursionForDraw(mQuadtree[tParentNodeIndex].mChildNodeIndex[3]);
		}
	}
}

//capi void WORLD_FOR_GXD::DrawWithWM( void );

void WORLD_FOR_GXD::RecursionForDrawWithWM(int tParentNodeIndex)
{
	if (mQuadtree[tParentNodeIndex].mTrisNum && mGXD->CheckBoxInFrustum(mQuadtree[tParentNodeIndex].mBoxMin, mQuadtree[tParentNodeIndex].mBoxMax))
	{
		if (mQuadtree[tParentNodeIndex].mChildNodeIndex[0] == -1)
		{
			mSaveDrawQuadtreeNodeIndex[mSaveDrawQuadtreeNodeNum++] = tParentNodeIndex;
		}
		else
		{
			RecursionForDraw(mQuadtree[tParentNodeIndex].mChildNodeIndex[0]);
			RecursionForDraw(mQuadtree[tParentNodeIndex].mChildNodeIndex[1]);
			RecursionForDraw(mQuadtree[tParentNodeIndex].mChildNodeIndex[2]);
			RecursionForDraw(mQuadtree[tParentNodeIndex].mChildNodeIndex[3]);
		}
	}
}

BOOL WORLD_FOR_GXD::MakeWaterWaveTexture(void)
{
	if (mWaterWaveTexture)
		return 0;

	int i;
	int j;
	D3DLOCKED_RECT pRect;
	HRESULT hr;

	//SAFE_RELEASE(mWaterWaveTexture);

	hr = D3DXCreateTexture(mGXD->mGraphicDevice, mWaterWaveTextureSize, mWaterWaveTextureSize, 1, 0, D3DFMT_V8U8, D3DPOOL_MANAGED, &mWaterWaveTexture);
	if (FAILED(hr))
		return 0;

	hr = mWaterWaveTexture->LockRect(0, &pRect, 0, 0);
	if (SUCCEEDED(hr))
	{
		//BYTE* v23 = (BYTE*)pRect.pBits;
		//for (i = 0; i < mWaterWaveTextureSize; ++i)
		//{
		//	BYTE* v21 = v23;
		//	for (j = 0; j < mWaterWaveTextureSize; ++j)
		//	{
		//		double v20 = j / static_cast<double>( mWaterWaveTextureSize ) - 0.5;
		//		double v19 = i / static_cast<double>( mWaterWaveTextureSize ) - 0.5;
		//		double X = v20 * v20 + v19 * v19;
		//		double v18 = sqrt(X);
		//		double v6 = v18 * 360.0;
		//		double v4 = -v18 * 1.0;
		//		double v2 = cos(v6) * 64.0;
		//		double v15 = (exp(v4) * v2);
		//		double v7 = (v20 + v19) * 180.0;
		//		double v16 = (cos(v7) * 32.0) + v15;
		//		double v8 = (v20 * 1.0 - v19) * 90.0;
		//		double v17 = (cos(v8) * 16.0) + v16;
		//		double v9 = v18 * 360.0;
		//		double v3 = sin(v9) * 64.0;
		//		double v12 = (exp(v4) * v3);
		//		double v10 = (v20 + v19) * 180.0;
		//		double v13 = (sin(v10) * 32.0) + v12;
		//		double v11 = (v20 * 1.0 - v19) * 90.0;
		//		double v14 = (sin(v11) * 16.0) + v13;
		//		*v21 = static_cast<BYTE>( v17 );
		//		BYTE* v22 = v21 + 1;
		//		*v22 = static_cast<BYTE>( v14 );
		//		v21 = v22 + 1;
		//	}
		//	v23 += pRect.Pitch;
		//}

		double dTexSize = static_cast<double>(mWaterWaveTextureSize);
		BYTE* blt = (BYTE*)pRect.pBits;
		for (i = 0; i < mWaterWaveTextureSize; ++i)
		{
			BYTE* cBlt = blt;
			for (j = 0; j < mWaterWaveTextureSize; ++j)
			{
				double sy = j / dTexSize - 0.5;
				double sx = i / dTexSize - 0.5;
				double length = sx * sx + sy * sy;
				double lsqrt = sqrt(length);
				double pos = lsqrt * 360.0;
				double neg = -lsqrt * 1.0;
				double halfxy = (sx + sy) * 180.0;
				double data = (sy * 1.0 - sx) * 90.0;
				double dx = ((cos(halfxy) * 32.0) + (exp(neg) * (cos(pos) * 64.0)));
				double dy = ((sin(halfxy) * 32.0) + (exp(neg) * (sin(pos) * 64.0)));
				*cBlt = static_cast<BYTE>(((cos(data) * 16.0) + dx));
				BYTE* nBlt = cBlt + 1;
				*nBlt = static_cast<BYTE>(((sin(data) * 16.0) + dy));
				cBlt = nBlt + 1;
			}
			blt += pRect.Pitch;
		}

		if (SUCCEEDED(mWaterWaveTexture->UnlockRect(0)))
			return 1;
	}

	SAFE_RELEASE(mWaterWaveTexture);

	return 0;
}

//capi BOOL WORLD_FOR_GXD::MakeShadowTexture( char *tFileName );
BOOL WORLD_FOR_GXD::ScreenCoordToWorldCoord(int tX, int tY, int* tTrisIndex, float tCoord[3], BOOL tCheckTwoSide)
{
	int i;
	float v19;
	float v20;
	float tC[3];
	int pTrixIndex;

	if (!mCheckValidState)
		return 0;

	float tQ[3];
	memcpy(tQ, &mGXD->mCameraEye, sizeof(tQ));

	float x = (tX * 2.0f / (mGXD->mViewport.Width - 1) - 1.0f) / mGXD->mPerspectiveMatrix._11;
	float y = (tY * -2.0f / (mGXD->mViewport.Height - 1) + 1.0f) / mGXD->mPerspectiveMatrix._22;

	D3DXVECTOR3 tV = D3DXVECTOR3(x, y, 1.0f);

	D3DXVec3TransformNormal(&tV, &tV, &mGXD->mBillboardMatrixInfoForAll);
	if (!mGXD->CheckCollisionForRayBox(tQ, tV, mQuadtree->mBoxMin, mQuadtree->mBoxMax))
		return 0;

	v19 = -1.0f;
	for (i = 0; i < 4; i++)
	{
		if (RecursionForScreenCoordToWorldCoord(mQuadtree->mChildNodeIndex[i], tQ, tV, &pTrixIndex, tC, tCheckTwoSide))
		{
			D3DXVECTOR3 vq2 = D3DXVECTOR3(tQ) - D3DXVECTOR3(tC);
			v20 = D3DXVec3Length(&vq2);
			//v20 = sqrtf((tC[2] - tQ[2]) * (tC[2] - tQ[2]) + (tC[1] - tQ[1]) * (tC[1] - tQ[1]) + (tC[0] - tQ[0]) * (tC[0] - tQ[0]));
			if (v19 == -1.0f || v19 > v20)
			{
				v19 = v20;
				*tTrisIndex = pTrixIndex;
				memcpy(tCoord, tC, sizeof(tC));
			}
		}
	}
	return v19 != -1.0f;
}

//

BOOL WORLD_FOR_GXD::RecursionForScreenCoordToWorldCoord(int tParentNodeIndex, float tQ[3], float tV[3], int* tTrisIndex, float tCoord[3], BOOL tCheckTwoSide)
{
	int pTrisIndex;
	int i;
	float v19;
	float v20;
	float tC[3];

	if (!mQuadtree[tParentNodeIndex].mTrisNum || !mGXD->CheckCollisionForRayBox(tQ, tV, mQuadtree[tParentNodeIndex].mBoxMin, mQuadtree[tParentNodeIndex].mBoxMax))
		return 0;

	v19 = -1.0f;
	if (mQuadtree[tParentNodeIndex].mChildNodeIndex[0] == -1)
	{
		for (i = 0; i < mQuadtree[tParentNodeIndex].mTrisNum; i++)
		{
			if (CheckRayInTris(mQuadtree[tParentNodeIndex].mTrisIndex[i], tQ, tV, tC, tCheckTwoSide))
			{
				D3DXVECTOR3 vq2 = D3DXVECTOR3(tQ) - D3DXVECTOR3(tC);
				v20 = D3DXVec3Length(&vq2);
				//v20 = sqrtf((tC[2] - tQ[2]) * (tC[2] - tQ[2]) + (tC[1] - tQ[1]) * (tC[1] - tQ[1]) + (tC[0] - tQ[0]) * (tC[0] - tQ[0]));
				if (v19 == -1.0f || v19 > v20)
				{
					v19 = v20;
					*tTrisIndex = mQuadtree[tParentNodeIndex].mTrisIndex[i];
					memcpy(tCoord, tC, sizeof(tC));
				}
			}
		}
	}
	else
	{
		for (i = 0; i < 4; i++)
		{
			if (RecursionForScreenCoordToWorldCoord(mQuadtree[tParentNodeIndex].mChildNodeIndex[i], tQ, tV, &pTrisIndex, tC, tCheckTwoSide))
			{
				D3DXVECTOR3 vq2 = D3DXVECTOR3(tQ) - D3DXVECTOR3(tC);
				v20 = D3DXVec3Length(&vq2);
				//v20 = sqrtf((tC[2] - tQ[2]) * (tC[2] - tQ[2]) + (tC[1] - tQ[1]) * (tC[1] - tQ[1]) + (tC[0] - tQ[0]) * (tC[0] - tQ[0]));
				if (v19 == -1.0f || v19 > v20)
				{
					v19 = v20;
					*tTrisIndex = pTrisIndex;
					memcpy(tCoord, tC, sizeof(tC));
				}
			}
		}
	}
	return v19 != -1.0f;
}


//BOOL WORLD_FOR_GXD::TestRayInWorld( float tSCoord[3], float tECoord[3], BOOL tCheckTwoSide );
//{}


//BOOL WORLD_FOR_GXD::RecursionForTestRayInWorld( int tParentNodeIndex, float tQ[3], float tV[3], BOOL tCheckTwoSide );
//{}


//BOOL WORLD_FOR_GXD::FindRayInWorld( float tSCoord[3], float tECoord[3], int *tTrisIndex, float tCoord[3], BOOL tCheckTwoSide );
//{}


//BOOL WORLD_FOR_GXD::RecursionForFindRayInWorld( int tParentNodeIndex, float tQ[3], float tV[3], int *tTrisIndex, float tCoord[3], BOOL tCheckTwoSide );
//{}


//BOOL WORLD_FOR_GXD::TestSegmentInWorld( float tSCoord[3], float tECoord[3], BOOL tCheckTwoSide );
//{}


//BOOL WORLD_FOR_GXD::RecursionForTestSegmentInWorld( int tParentNodeIndex, float tQ[3], float tV[3], BOOL tCheckTwoSide );
//{}


//BOOL WORLD_FOR_GXD::FindSegmentInWorld( float tSCoord[3], float tECoord[3], int *tTrisIndex, float tCoord[3], BOOL tCheckTwoSide );
//{}


//BOOL WORLD_FOR_GXD::RecursionForFindSegmentInWorld( int tParentNodeIndex, float tQ[3], float tV[3], int *tTrisIndex, float tCoord[3], BOOL tCheckTwoSide );
//{}

#if 1

BOOL WORLD_FOR_GXD::FindCameraInWorld(float tCameraLook[3], float tCameraEye[3], float tCameraRadius, float tCameraCoord[3])
{
	int i;
	float v14;
	float v15;
	float Src[3];
	float tBoxMin[3];
	float tBoxMax[3];

	if (!mCheckValidState)
		return 0;

	D3DXVECTOR3 cLook = D3DXVECTOR3(tCameraLook);
	D3DXVECTOR3 cEye = D3DXVECTOR3(tCameraEye);

	if (cEye == cLook)
		return FALSE;

	D3DXVECTOR3 cOutMin = D3DXVECTOR3();
	D3DXVECTOR3 cOutMax = D3DXVECTOR3();
	D3DXVec3Maximize(&cOutMax, (const D3DXVECTOR3*)&cLook, (const D3DXVECTOR3*)&cEye);
	D3DXVec3Minimize(&cOutMin, (const D3DXVECTOR3*)&cLook, (const D3DXVECTOR3*)&cEye);

	tBoxMin[0] = cOutMin.x - tCameraRadius;
	tBoxMin[1] = cOutMin.y - tCameraRadius;
	tBoxMin[2] = cOutMin.z - tCameraRadius;

	tBoxMax[0] = cOutMax.x + tCameraRadius;
	tBoxMax[1] = cOutMax.y + tCameraRadius;
	tBoxMax[2] = cOutMax.z + tCameraRadius;

	if (!mGXD->CheckCollisionForBoxBox(tBoxMin, tBoxMax, mQuadtree->mBoxMin, mQuadtree->mBoxMax))
		return 0;

	v14 = -1.0f;
	for (i = 0; i < 4; ++i)
	{
		if (RecursionForFindCameraInWorld(mQuadtree->mChildNodeIndex[i], tCameraLook, tCameraEye, tCameraRadius, Src))
		{
			v15 = (Src[0] - tCameraLook[0]) * (Src[0] - tCameraLook[0]) + (Src[1] - tCameraLook[1]) * (Src[1] - tCameraLook[1]) + (Src[2] - tCameraLook[2]) * (Src[2] - tCameraLook[2]);
			if (v14 == -1.0f || v14 > v15)
			{
				v14 = v15;
				memcpy(tCameraCoord, Src, 12);
			}
		}
	}
	return v14 != -1.0f;
}

BOOL mGXD_CheckCollisionForWorldTrisBoxSimple(WORLDTRIS_FOR_GXD* a2, float* const tBoxMin, float* const tBoxMax)
{
	float v11;
	float v14;

	D3DXVECTOR3 v17 = D3DXVECTOR3(a2->mVertex[0].mV);
	D3DXVECTOR3 v16 = D3DXVECTOR3(a2->mVertex[1].mV);
	D3DXVECTOR3 v18 = D3DXVECTOR3(a2->mVertex[2].mV);
	D3DXVECTOR3 v19 = D3DXVECTOR3();
	D3DXVECTOR3 v12 = D3DXVECTOR3();
	D3DXVECTOR3 v13 = D3DXVECTOR3();

	D3DXVec3Maximize(&v19, (const D3DXVECTOR3*)&v17, (const D3DXVECTOR3*)&v16);
	D3DXVec3Maximize(&v12, (const D3DXVECTOR3*)&v19, (const D3DXVECTOR3*)&v18);
	D3DXVec3Minimize(&v19, (const D3DXVECTOR3*)&v17, (const D3DXVECTOR3*)&v16);
	D3DXVec3Minimize(&v13, (const D3DXVECTOR3*)&v19, (const D3DXVECTOR3*)&v18);

	v11 = tBoxMax[0] - tBoxMin[0] + tBoxMax[1] - tBoxMin[1] + tBoxMax[2] - tBoxMin[2];

	v14 = (v12.x - v13.x) + (v12.y - v13.y) + (v12.z - v13.z);
	if (v14 > v11 * 0.800000011920929)
		return mGXD->CheckCollisionForWorldTrisBox(a2, tBoxMin, tBoxMax);
	return *tBoxMax >= v13.x && *tBoxMin <= v12.x && tBoxMax[1] >= v13.y && tBoxMin[1] <= v12.y && tBoxMax[2] >= v13.z && tBoxMin[2] <= v12.z;
}

#if 1
BOOL WORLD_FOR_GXD::RecursionForFindCameraInWorld(int tParentNodeIndex, float tCameraLook[3], float tCameraEye[3], float tCameraRadius, float tCameraCoord[3])
{

#if 0

	BOOL result;

	if (!mQuadtree[tParentNodeIndex].mTrisNum)
		return 0;

	float Src[3];
	float v17[3];
	float v18[3];

	if (!mCheckValidState)
		return 0;

	if (tCameraEye[0] <= tCameraLook[0])
		v17[0] = tCameraEye[0] - tCameraRadius;
	else
		v17[0] = tCameraLook[0] - tCameraRadius;

	if (tCameraEye[1] <= tCameraLook[1])
		v17[1] = tCameraEye[1] - tCameraRadius;
	else
		v17[1] = tCameraLook[1] - tCameraRadius;

	if (tCameraEye[2] <= tCameraLook[2])
		v17[2] = tCameraEye[2] - tCameraRadius;
	else
		v17[2] = tCameraLook[2] - tCameraRadius;

	if (tCameraEye[0] <= tCameraLook[0])
		v18[0] = tCameraLook[0] + tCameraRadius;
	else
		v18[0] = tCameraEye[0] + tCameraRadius;

	if (tCameraEye[1] <= tCameraLook[1])
		v18[1] = tCameraLook[1] + tCameraRadius;
	else
		v18[1] = tCameraEye[1] + tCameraRadius;

	if (tCameraEye[2] <= tCameraLook[2])
		v18[2] = tCameraLook[2] + tCameraRadius;
	else
		v18[2] = tCameraEye[2] + tCameraRadius;

	if (!mGXD->CheckCollisionForBoxBox(v17, v18, mQuadtree[tParentNodeIndex].mBoxMin, mQuadtree[tParentNodeIndex].mBoxMax))
		return 0;


	int i;
	float v28;
	float v29;
	float v30;
	float v25;
	int v35 = 0;
	float v111[3], v112[3], v113[3];
	float xyz;

	result = 0;
	v25 = -1.0f;

	if (mQuadtree[tParentNodeIndex].mChildNodeIndex[0] == -1)
	{
		float v21 = tCameraEye[0] - tCameraLook[0];
		float v22 = tCameraEye[1] - tCameraLook[1];
		float v23 = tCameraEye[2] - tCameraLook[2];
		float v27 = sqrtf(v21 * v21 + v22 * v22 + v23 * v23);

		if (v27 >= tCameraRadius + 1.0f)
		{
			v28 = v21 / v27;
			v29 = v22 / v27;
			v30 = v23 / v27;
			for (i = 0; i < mQuadtree[tParentNodeIndex].mTrisNum; i++)
			{
				BOOL res = mGXD->CheckCollisionForWorldTrisBox(&mWorldTris[mQuadtree[tParentNodeIndex].mTrisIndex[i]], v17, v18);
				if (res)
				{
					v35 = 0;
					v111[0] = tCameraLook[0] - tCameraRadius;
					v111[1] = tCameraLook[1] - tCameraRadius;
					v111[2] = tCameraLook[2] - tCameraRadius;
					v112[0] = tCameraLook[0] + tCameraRadius;
					v112[1] = tCameraLook[1] + tCameraRadius;
					v112[2] = tCameraLook[2] + tCameraRadius;
					v113[0] = tCameraLook[0];
					v113[1] = tCameraLook[1];
					v113[2] = tCameraLook[2];
					BOOL res = mGXD->CheckCollisionForWorldTrisBox(&mWorldTris[mQuadtree[tParentNodeIndex].mTrisIndex[i]], v111, v112);
					while (!res)
					{
						v111[0] += v28;
						v111[1] += v29;
						v111[2] += v30;
						v112[0] += v28;
						v112[1] += v29;
						v112[2] += v30;
						v113[0] += v28;
						v113[1] += v29;
						v113[2] += v30;
						//xyz = GetLengthXYZ(v113, tCameraLook);
						xyz = (v113[0] - tCameraLook[0]) * (v113[0] - tCameraLook[0]) + (v113[1] - tCameraLook[1]) * (v113[1] - tCameraLook[1]) + (v113[2] - tCameraLook[2]) * (v113[2] - tCameraLook[2]);
						if (v27 * v27 < xyz)
							break;
						v35 = 1;
					}
					if (v35)
					{
						//xyz = GetLengthXYZ(v113, tCameraLook);
						xyz = (v113[0] - tCameraLook[0]) * (v113[0] - tCameraLook[0]) + (v113[1] - tCameraLook[1]) * (v113[1] - tCameraLook[1]) + (v113[2] - tCameraLook[2]) * (v113[2] - tCameraLook[2]);
						if (v25 == -1.0f)
						{
							v25 = xyz;
							memcpy(tCameraCoord, v113, 0xCu);
						}
						else if (v25 > xyz)
						{
							v25 = xyz;
							memcpy(tCameraCoord, v113, 0xCu);
						}
					}
				}
			}
			result = v25 != -1.0f;
		}
	}
	else
	{
		for (i = 0; i < 4; i++)
		{
			if (RecursionForFindCameraInWorld(mQuadtree[tParentNodeIndex].mChildNodeIndex[i], tCameraLook, tCameraEye, tCameraRadius, Src))
			{
				xyz = GetLengthXYZ(v113, tCameraLook);
				//xyz = (Src[0] - tCameraLook[0]) * (Src[0] - tCameraLook[0]) + (Src[1] - tCameraLook[1]) * (Src[1] - tCameraLook[1]) + (Src[2] - tCameraLook[2]) * (Src[2] - tCameraLook[2]);
				if (v25 == -1.0f)
				{
					v25 = xyz;
					memcpy(tCameraCoord, Src, 0xCu);
				}
				else if (v25 > xyz)
				{
					v25 = xyz;
					memcpy(tCameraCoord, Src, 0xCu);
				}
			}
		}
		result = v25 != -1.0f;
	}
	return result;

#else

	float X; // [esp+18h] [ebp-7Ch]
	float nBoxMin[3]; // [esp+20h] [ebp-74h] BYREF
	float nBoxMax[3]; // [esp+2Ch] [ebp-68h] BYREF
	float cEyeLook[3]; // [esp+38h] [ebp-5Ch]
	int i; // [esp+44h] [ebp-50h]
	float setCurLook; // [esp+48h] [ebp-4Ch]
	float v20; // [esp+4Ch] [ebp-48h]
	float cLength; // [esp+50h] [ebp-44h]
	float cRadius[3]; // [esp+54h] [ebp-40h]
	float r[3]; // [esp+60h] [ebp-34h] BYREF
	float tBoxMin[3]; // [esp+6Ch] [ebp-28h] BYREF
	float tBoxMax[3]; // [esp+78h] [ebp-1Ch] BYREF
	float Src[3]; // [esp+84h] [ebp-10h] BYREF
	int v27; // [esp+90h] [ebp-4h]

	if (!mQuadtree[tParentNodeIndex].mTrisNum)
		return 0;

	D3DXVECTOR3 cLook = D3DXVECTOR3(tCameraLook);
	D3DXVECTOR3 cEye = D3DXVECTOR3(tCameraEye);
	D3DXVECTOR3 cOutMin = D3DXVECTOR3();
	D3DXVECTOR3 cOutMax = D3DXVECTOR3();
	D3DXVec3Maximize(&cOutMax, (const D3DXVECTOR3*)&cLook, (const D3DXVECTOR3*)&cEye);
	D3DXVec3Minimize(&cOutMin, (const D3DXVECTOR3*)&cLook, (const D3DXVECTOR3*)&cEye);

	tBoxMin[0] = cOutMin.x - tCameraRadius;
	tBoxMin[1] = cOutMin.y - tCameraRadius;
	tBoxMin[2] = cOutMin.z - tCameraRadius;

	tBoxMax[0] = cOutMax.x + tCameraRadius;
	tBoxMax[1] = cOutMax.y + tCameraRadius;
	tBoxMax[2] = cOutMax.z + tCameraRadius;

	if (!mGXD->CheckCollisionForBoxBox(tBoxMin, tBoxMax, mQuadtree[tParentNodeIndex].mBoxMin, mQuadtree[tParentNodeIndex].mBoxMax))
		return 0;

	setCurLook = -1.0f;
	if (mQuadtree[tParentNodeIndex].mChildNodeIndex[0] == -1)
	{
		cEyeLook[0] = tCameraEye[0] - tCameraLook[0];
		cEyeLook[1] = tCameraEye[1] - tCameraLook[1];
		cEyeLook[2] = tCameraEye[2] - tCameraLook[2];
		X = cEyeLook[0] * cEyeLook[0] + cEyeLook[1] * cEyeLook[1] + cEyeLook[2] * cEyeLook[2];
		cLength = sqrtf(X);
		if (cLength >= tCameraRadius + 1.0f)
		{
			cRadius[0] = cEyeLook[0] / cLength;
			cRadius[1] = cEyeLook[1] / cLength;
			cRadius[2] = cEyeLook[2] / cLength;
			for (i = 0; i < mQuadtree[tParentNodeIndex].mTrisNum; ++i)
			{
				if (mGXD_CheckCollisionForWorldTrisBoxSimple(&mWorldTris[mQuadtree[tParentNodeIndex].mTrisIndex[i]], tBoxMin, tBoxMax))
				{
					v27 = 0;
					nBoxMin[0] = tCameraLook[0] - tCameraRadius;
					nBoxMin[1] = tCameraLook[1] - tCameraRadius;
					nBoxMin[2] = tCameraLook[2] - tCameraRadius;
					nBoxMax[0] = tCameraLook[0] + tCameraRadius;
					nBoxMax[1] = tCameraLook[1] + tCameraRadius;
					nBoxMax[2] = tCameraLook[2] + tCameraRadius;
					Src[0] = tCameraLook[0];
					Src[1] = tCameraLook[1];
					Src[2] = tCameraLook[2];
					while (!mGXD_CheckCollisionForWorldTrisBoxSimple(&mWorldTris[mQuadtree[tParentNodeIndex].mTrisIndex[i]], nBoxMin, nBoxMax))
					{
						nBoxMin[0] = nBoxMin[0] + cRadius[0];
						nBoxMin[1] = nBoxMin[1] + cRadius[1];
						nBoxMin[2] = nBoxMin[2] + cRadius[2];
						nBoxMax[0] = nBoxMax[0] + cRadius[0];
						nBoxMax[1] = nBoxMax[1] + cRadius[1];
						nBoxMax[2] = nBoxMax[2] + cRadius[2];
						Src[0] = Src[0] + cRadius[0];
						Src[1] = Src[1] + cRadius[1];
						Src[2] = Src[2] + cRadius[2];
						if (cLength * cLength < (Src[0] - tCameraLook[0]) * (Src[0] - tCameraLook[0]) + (Src[1] - tCameraLook[1]) * (Src[1] - tCameraLook[1]) + (Src[2] - tCameraLook[2]) * (Src[2] - tCameraLook[2]))
							goto LABEL_44;
					}
					v27 = 1;
				LABEL_44:
					if (v27)
					{
						v20 = (Src[0] - tCameraLook[0]) * (Src[0] - tCameraLook[0]) + (Src[1] - tCameraLook[1]) * (Src[1] - tCameraLook[1]) + (Src[2] - tCameraLook[2]) * (Src[2] - tCameraLook[2]);
						if (setCurLook == -1.0f)
						{
							setCurLook = v20;
							memcpy(tCameraCoord, Src, 12);
						}
						else if (setCurLook > v20)
						{
							setCurLook = v20;
							memcpy(tCameraCoord, Src, 12);
						}
					}
				}
			}
		}
	}
	else
	{
		for (i = 0; i < 4; ++i)
		{
			if (RecursionForFindCameraInWorld(mQuadtree[tParentNodeIndex].mChildNodeIndex[i], tCameraLook, tCameraEye, tCameraRadius, r))
			{
				v20 = (r[0] - tCameraLook[0]) * (r[0] - tCameraLook[0]) + (r[1] - tCameraLook[1]) * (r[1] - tCameraLook[1]) + (r[2] - tCameraLook[2]) * (r[2] - tCameraLook[2]);
				if (setCurLook == -1.0f)
				{
					setCurLook = v20;
					memcpy(tCameraCoord, r, 0xCu);
				}
				else if (setCurLook > v20)
				{
					setCurLook = v20;
					memcpy(tCameraCoord, r, 0xCu);
				}
			}
		}
	}
	return setCurLook != -1.0f;
#endif
}

#else

BOOL WORLD_FOR_GXD::RecursionForFindCameraInWorld(int tParentNodeIndex, float tCameraLook[3], float tCameraEye[3], float tCameraRadius, float tCameraCoord[3])
{
	BOOL result; // eax
	float X; // [esp+18h] [ebp-C0h]
	float nBoxMin[3]; // [esp+44h] [ebp-94h] BYREF
	float nBoxMax[3]; // [esp+50h] [ebp-88h] BYREF
	float calRadius; // [esp+5Ch] [ebp-7Ch]
	int v15; // [esp+60h] [ebp-78h]
	float curEye[3]; // [esp+64h] [ebp-74h]
	int i; // [esp+70h] [ebp-68h]
	float setCurLook; // [esp+74h] [ebp-64h]
	float retLook; // [esp+78h] [ebp-60h]
	float curRadius; // [esp+7Ch] [ebp-5Ch]
	float rEyeRadius[3]; // [esp+80h] [ebp-58h]
	float tOutCameraCoord[3]; // [esp+98h] [ebp-40h] BYREF
	float tBoxMin[3]; // [esp+A4h] [ebp-34h] BYREF
	float tBoxMax[3]; // [esp+BCh] [ebp-1Ch] BYREF
	float rOutLook[3]; // [esp+C8h] [ebp-10h] BYREF
	int v28; // [esp+D4h] [ebp-4h]

	if (!mQuadtree[tParentNodeIndex].mTrisNum)
		return 0;
	D3DXVECTOR3 cLook = D3DXVECTOR3(tCameraLook);
	D3DXVECTOR3 cEye = D3DXVECTOR3(tCameraEye);
	D3DXVECTOR3 cOutMin = D3DXVECTOR3();
	D3DXVECTOR3 cOutMax = D3DXVECTOR3();
	D3DXVec3Maximize(&cOutMax, (const D3DXVECTOR3*)&cLook, (const D3DXVECTOR3*)&cEye);
	D3DXVec3Minimize(&cOutMin, (const D3DXVECTOR3*)&cLook, (const D3DXVECTOR3*)&cEye);

	tBoxMin[0] = cOutMin.x - tCameraRadius;
	tBoxMin[1] = cOutMin.y - tCameraRadius;
	tBoxMin[2] = cOutMin.z - tCameraRadius;
	tBoxMax[0] = cOutMax.x + tCameraRadius;
	tBoxMax[1] = cOutMax.y + tCameraRadius;
	tBoxMax[2] = cOutMax.y + tCameraRadius;

	if (!mGXD->CheckCollisionForBoxBox(tBoxMin, tBoxMax, mQuadtree[tParentNodeIndex].mBoxMin, mQuadtree[tParentNodeIndex].mBoxMax))
		return 0;
	curEye[0] = tCameraEye[0] - tCameraLook[0];
	curEye[1] = tCameraEye[1] - tCameraLook[1];
	curEye[2] = tCameraEye[2] - tCameraLook[2];
	X = curEye[0] * curEye[0] + curEye[1] * curEye[1] + curEye[2] * curEye[2];
	curRadius = sqrtf(X);
	if (mQuadtree[tParentNodeIndex].mChildNodeIndex[0] == -1)
	{
		if (curRadius >= tCameraRadius + 1.0f)
		{
			calRadius = tCameraRadius / curRadius;
			rEyeRadius[0] = curEye[0] * calRadius;
			rEyeRadius[1] = curEye[1] * calRadius;
			rEyeRadius[2] = curEye[2] * calRadius;
			setCurLook = -1.0f;
			v15 = 0;
			for (i = 0; i < mQuadtree[tParentNodeIndex].mTrisNum; ++i)
			{
				if (mGXD_CheckCollisionForWorldTrisBoxSimple(&mWorldTris[mQuadtree[tParentNodeIndex].mTrisIndex[i]], tBoxMin, tBoxMax))
				{
					v28 = 0;
					nBoxMin[0] = *tCameraLook - tCameraRadius;
					nBoxMin[1] = tCameraLook[1] - tCameraRadius;
					nBoxMin[2] = tCameraLook[2] - tCameraRadius;
					nBoxMax[0] = *tCameraLook + tCameraRadius;
					nBoxMax[1] = tCameraLook[1] + tCameraRadius;
					nBoxMax[2] = tCameraLook[2] + tCameraRadius;
					rOutLook[0] = tCameraLook[0];
					rOutLook[1] = tCameraLook[1];
					rOutLook[2] = tCameraLook[2];
					v15 = 0;
					while (!mGXD_CheckCollisionForWorldTrisBoxSimple(&mWorldTris[mQuadtree[tParentNodeIndex].mTrisIndex[i]], nBoxMin, nBoxMax))
					{
						nBoxMin[0] = nBoxMin[0] + rEyeRadius[0];
						nBoxMin[1] = nBoxMin[1] + rEyeRadius[1];
						nBoxMin[2] = nBoxMin[2] + rEyeRadius[2];
						nBoxMax[0] = nBoxMax[0] + rEyeRadius[0];
						nBoxMax[1] = nBoxMax[1] + rEyeRadius[1];
						nBoxMax[2] = nBoxMax[2] + rEyeRadius[2];
						rOutLook[0] = rOutLook[0] + rEyeRadius[0];
						rOutLook[1] = rOutLook[1] + rEyeRadius[1];
						rOutLook[2] = rOutLook[2] + rEyeRadius[2];
						if (curRadius * curRadius < (rOutLook[0] - tCameraLook[0]) * (rOutLook[0] - tCameraLook[0]) + (rOutLook[1] - tCameraLook[1]) * (rOutLook[1] - tCameraLook[1]) + (rOutLook[2] - tCameraLook[2]) * (rOutLook[2] - tCameraLook[2]))
							goto LABEL_27;
						++v15;
					}
					v28 = 1;
				LABEL_27:
					if (v28)
					{
						retLook = (rOutLook[0] - tCameraLook[0]) * (rOutLook[0] - tCameraLook[0]) + (rOutLook[1] - tCameraLook[1]) * (rOutLook[1] - tCameraLook[1]) + (rOutLook[2] - tCameraLook[2]) * (rOutLook[2] - tCameraLook[2]);
						if (setCurLook == -1.0f || setCurLook > retLook)
						{
							setCurLook = retLook;
							memcpy(tCameraCoord, rOutLook, 0xCu);
						}
						D3DXVECTOR3 v9(tCameraCoord);
						D3DXVec3Maximize(&cOutMax, (const D3DXVECTOR3*)&cLook, (const D3DXVECTOR3*)&v9);
						D3DXVec3Minimize(&cOutMin, (const D3DXVECTOR3*)&cLook, (const D3DXVECTOR3*)&v9);
						tBoxMin[0] = cOutMin.x - tCameraRadius;
						tBoxMin[1] = cOutMin.y - tCameraRadius;
						tBoxMin[2] = cOutMin.z - tCameraRadius;
						tBoxMax[0] = cOutMax.x + tCameraRadius;
						tBoxMax[1] = cOutMax.y + tCameraRadius;
						tBoxMax[2] = cOutMax.y + tCameraRadius;
					}
				}
			}
			result = setCurLook != -1.0f;
		}
		else
		{
			result = 0;
		}
	}
	else
	{
		setCurLook = -1.0f;
		for (i = 0; i < 4; ++i)
		{
			if (RecursionForFindCameraInWorld(mQuadtree[tParentNodeIndex].mChildNodeIndex[i], tCameraLook, tCameraEye, tCameraRadius, tOutCameraCoord))
			{
				retLook = (tOutCameraCoord[0] - *tCameraLook) * (tOutCameraCoord[0] - *tCameraLook) + (tOutCameraCoord[1] - tCameraLook[1]) * (tOutCameraCoord[1] - tCameraLook[1]) + (tOutCameraCoord[2] - tCameraLook[2]) * (tOutCameraCoord[2] - tCameraLook[2]);
				if (setCurLook == -1.0f || setCurLook > retLook)
				{
					setCurLook = retLook;
					memcpy(tCameraCoord, tOutCameraCoord, 0xCu);
				}
			}
		}
		result = setCurLook != -1.0f;
	}
	return result;
}

#endif

#else

int WORLD2_FOR_GXD__CheckPointInTris(WORLD_FOR_GXD* This, int a2, float* a3)
{
	float v4; // [esp+4h] [ebp-28h]
	float v5; // [esp+4h] [ebp-28h]
	float v6; // [esp+4h] [ebp-28h]
	float v7; // [esp+8h] [ebp-24h]
	float v8; // [esp+Ch] [ebp-20h]
	float v9; // [esp+10h] [ebp-1Ch]
	float v10; // [esp+14h] [ebp-18h]
	float v11; // [esp+18h] [ebp-14h]
	float v12; // [esp+1Ch] [ebp-10h]
	float v13; // [esp+20h] [ebp-Ch]
	float v14; // [esp+20h] [ebp-Ch]
	float v15; // [esp+20h] [ebp-Ch]
	float v16; // [esp+24h] [ebp-8h]
	float v17; // [esp+28h] [ebp-4h]

	v7 = This->mWorldTris[a2].mVertex[0].mV[0];
	v8 = This->mWorldTris[a2].mVertex[0].mV[2];
	v9 = This->mWorldTris[a2].mVertex[1].mV[0];
	v10 = This->mWorldTris[a2].mVertex[1].mV[2];
	v11 = This->mWorldTris[a2].mVertex[2].mV[0];
	v12 = This->mWorldTris[a2].mVertex[2].mV[2];
	v16 = (v7 + v9 + v11) / 3.0f;
	v17 = (v8 + v10 + v12) / 3.0f;
	if (v9 - v7 == 0.0f)
	{
		if (v7 < v16 && v7 > *a3)
			return 0;
		if (v7 > v16 && v7 < *a3)
			return 0;
		if (v7 == v16 && v7 != *a3)
			return 0;
	}
	else
	{
		v13 = (v10 - v8) / (v9 - v7);
		v4 = v8 - v13 * v7;
		if (v17 > v13 * v16 + v4 && a3[2] < v13 * *a3 + v4)
			return 0;
		if (v17 < v13 * v16 + v4 && a3[2] > v13 * *a3 + v4)
			return 0;
		if (v17 == v13 * v16 + v4 && a3[2] != v13 * *a3 + v4)
			return 0;
	}
	if (v11 - v9 == 0.0f)
	{
		if (v9 < v16 && v9 > *a3)
			return 0;
		if (v9 > v16 && v9 < *a3)
			return 0;
		if (v9 == v16 && v9 != *a3)
			return 0;
	}
	else
	{
		v14 = (v12 - v10) / (v11 - v9);
		v5 = v10 - v14 * v9;
		if (v17 > v14 * v16 + v5 && a3[2] < v14 * *a3 + v5)
			return 0;
		if (v17 < v14 * v16 + v5 && a3[2] > v14 * *a3 + v5)
			return 0;
		if (v17 == v14 * v16 + v5 && a3[2] != v14 * *a3 + v5)
			return 0;
	}
	if (v7 - v11 == 0.0f)
	{
		if (v11 < v16 && v11 > *a3)
			return 0;
		if (v11 > v16 && v11 < *a3)
			return 0;
		if (v11 == v16 && v11 != *a3)
			return 0;
	}
	else
	{
		v15 = (v8 - v12) / (v7 - v11);
		v6 = v12 - v15 * v11;
		if (v17 > v15 * v16 + v6 && a3[2] < v15 * *a3 + v6)
			return 0;
		if (v17 < v15 * v16 + v6 && a3[2] > v15 * *a3 + v6)
			return 0;
		if (v17 == v15 * v16 + v6 && a3[2] != v15 * *a3 + v6)
			return 0;
	}
	return 1;
}

BOOL WORLD2_FOR_GXD__GetYCoord(WORLD_FOR_GXD* This, float x, float z, float* y)
{
	int v6; // [esp+8h] [ebp-18h]
	float v7[3];
	int i; // [esp+18h] [ebp-8h]
	int v11; // [esp+1Ch] [ebp-4h]

	if (!This->mCheckValidState || This->mLoadSort != 2)
		return 0;
	v11 = 0;
	while (This->mQuadtree[v11].mChildNodeIndex[0] != -1)
	{
		for (i = 0; i < 4; ++i)
		{
			v6 = This->mQuadtree[v11].mChildNodeIndex[i];
			if (This->mQuadtree[v6].mBoxMin[0] <= x
				&& This->mQuadtree[v6].mBoxMax[0] >= x
				&& This->mQuadtree[v6].mBoxMin[2] <= z
				&& This->mQuadtree[v6].mBoxMax[2] >= z)
			{
				v11 = This->mQuadtree[v11].mChildNodeIndex[i];
				break;
			}
		}
		if (i == 4)
			return 0;
	}
	v7[0] = x;
	v7[2] = z;
	for (i = 0; i < This->mQuadtree[v11].mTrisNum; ++i)
	{
		if (This->mWorldTris[This->mQuadtree[v11].mTrisIndex[i]].mTextureIndex == 1)
		{
			v7[1] = (This->mWorldTris[This->mQuadtree[v11].mTrisIndex[i]].mPlaneInfo[3]
				- This->mWorldTris[This->mQuadtree[v11].mTrisIndex[i]].mPlaneInfo[0] * v7[0]
				- This->mWorldTris[This->mQuadtree[v11].mTrisIndex[i]].mPlaneInfo[2] * v7[2])
				/ This->mWorldTris[This->mQuadtree[v11].mTrisIndex[i]].mPlaneInfo[1];
			if (WORLD2_FOR_GXD__CheckPointInTris(This, This->mQuadtree[v11].mTrisIndex[i], v7))
				break;
		}
	}
	if (i == This->mQuadtree[v11].mTrisNum)
		return 0;
	*y = v7[1];
	return 1;
}

BOOL WORLD2_FOR_GXD__RecursionForTestBoxInWorld(WORLD_FOR_GXD* This, int a2, float* const a3, float* const a4)
{
	int result; // eax
	int j; // [esp+4h] [ebp-4h]
	int i; // [esp+4h] [ebp-4h]

	if (This->mLoadSort != 2
		|| !This->mQuadtree[a2].mTrisNum
		|| !mGXD->CheckCollisionForBoxBox(a3, a4, This->mQuadtree[a2].mBoxMin, This->mQuadtree[a2].mBoxMax))
	{
		return 0;
	}
	if (This->mQuadtree[a2].mChildNodeIndex[0] == -1)
	{
		for (i = 0; i < This->mQuadtree[a2].mTrisNum; ++i)
		{
			if (This->mWorldTris[This->mQuadtree[a2].mTrisIndex[i]].mTextureIndex == 1
				&& mGXD->CheckCollisionForWorldTrisBox(&This->mWorldTris[This->mQuadtree[a2].mTrisIndex[i]], a3, a4))
			{
				return 1;
			}
		}
		result = 0;
	}
	else
	{
		for (j = 0; j < 4; ++j)
		{
			if (WORLD2_FOR_GXD__RecursionForTestBoxInWorld(This, This->mQuadtree[a2].mChildNodeIndex[j], a3, a4))
				return 1;
		}
		result = 0;
	}
	return result;
}

BOOL WORLD2_FOR_GXD__TestBoxInWorld(WORLD_FOR_GXD* This, float* const a2, float* const a3)
{
	int i; // [esp+4h] [ebp-4h]

	if (!This->mCheckValidState || This->mLoadSort != 2)
		return 0;
	if (!mGXD->CheckCollisionForBoxBox(a2, a3, This->mQuadtree->mBoxMin, This->mQuadtree->mBoxMax))
		return 0;
	for (i = 0; i < 4; ++i)
	{
		if (WORLD2_FOR_GXD__RecursionForTestBoxInWorld(This, This->mQuadtree->mChildNodeIndex[i], a2, a3))
			return 1;
	}
	return 0;
}

BOOL WORLD2_FOR_GXD__FindCameraInWorld(WORLD_FOR_GXD* This, float* const tCameraLook, float* const tCameraEye, float* tCameraCoord)
{
	float v5; // [esp+Ch] [ebp-50h]
	float v6; // [esp+10h] [ebp-4Ch]
	float v7; // [esp+14h] [ebp-48h]
	float X; // [esp+18h] [ebp-44h]
	int v10; // [esp+20h] [ebp-3Ch]
	float v11; // [esp+24h] [ebp-38h] BYREF
	float v12; // [esp+28h] [ebp-34h]
	float v13; // [esp+2Ch] [ebp-30h]
	float v14; // [esp+30h] [ebp-2Ch]
	float v15; // [esp+34h] [ebp-28h]
	float v16; // [esp+38h] [ebp-24h]
	float v17; // [esp+3Ch] [ebp-20h]
	float v18; // [esp+40h] [ebp-1Ch]
	float v19[3]; // [esp+44h] [ebp-18h] BYREF
	float v20[3]; // [esp+50h] [ebp-Ch] BYREF

	if (!This->mCheckValidState || This->mLoadSort != 2)
		return 0;
	if (WORLD2_FOR_GXD__GetYCoord(This, tCameraLook[0], tCameraLook[2], &v11))
		v10 = 1;
	else
		v10 = 2;
	v13 = *tCameraEye - *tCameraLook;
	v14 = tCameraEye[1] - tCameraLook[1];
	v15 = tCameraEye[2] - tCameraLook[2];
	X = v13 * v13 + v14 * v14 + v15 * v15;
	v12 = sqrtf(X);
	if (v12 < 1.0f)
		return 0;
	v13 = v13 / v12;
	v14 = v14 / v12;
	v15 = v15 / v12;
	*tCameraCoord = *tCameraLook;
	tCameraCoord[1] = tCameraLook[1];
	tCameraCoord[2] = tCameraLook[2];
	v7 = (*tCameraCoord - *tCameraEye) * (*tCameraCoord - *tCameraEye)
		+ (tCameraCoord[1] - tCameraEye[1]) * (tCameraCoord[1] - tCameraEye[1])
		+ (tCameraCoord[2] - tCameraEye[2]) * (tCameraCoord[2] - tCameraEye[2]);
	v12 = sqrtf(v7);
	if (v12 <= 1.0f)
	{
		v16 = *tCameraEye;
		v17 = tCameraEye[1];
		v18 = tCameraEye[2];
	}
	else
	{
		v16 = v13 * 1.0f + *tCameraCoord;
		v17 = v14 * 1.0f + tCameraCoord[1];
		v18 = v15 * 1.0f + tCameraCoord[2];
	}
	while (1)
	{
		if (v10 == 1)
		{
			if (!WORLD2_FOR_GXD__GetYCoord(This, v16, v18, &v11))
				break;
		}
		else if (WORLD2_FOR_GXD__GetYCoord(This, v16, v18, &v11))
		{
			break;
		}
		v19[0] = v16 - 1.0f;
		v19[1] = v17 - 1.0f;
		v19[2] = v18 - 1.0f;
		v20[0] = v16 + 1.0f;
		v20[1] = v17 + 1.0f;
		v20[2] = v18 + 1.0f;
		if (WORLD2_FOR_GXD__TestBoxInWorld(This, v19, v20))
			break;
		*tCameraCoord = v16;
		tCameraCoord[1] = v17;
		tCameraCoord[2] = v18;
		if (*tCameraEye == *tCameraCoord && tCameraEye[1] == tCameraCoord[1] && tCameraEye[2] == tCameraCoord[2])
			break;
		v6 = (*tCameraCoord - *tCameraEye) * (*tCameraCoord - *tCameraEye)
			+ (tCameraCoord[1] - tCameraEye[1]) * (tCameraCoord[1] - tCameraEye[1])
			+ (tCameraCoord[2] - tCameraEye[2]) * (tCameraCoord[2] - tCameraEye[2]);
		v12 = sqrtf(v6);
		if (v12 <= 1.0f)
		{
			v16 = *tCameraEye;
			v17 = tCameraEye[1];
			v18 = tCameraEye[2];
		}
		else
		{
			v16 = v13 * 1.0f + *tCameraCoord;
			v17 = v14 * 1.0f + tCameraCoord[1];
			v18 = v15 * 1.0f + tCameraCoord[2];
		}
	}
	v5 = (*tCameraCoord - *tCameraLook) * (*tCameraCoord - *tCameraLook)
		+ (tCameraCoord[1] - tCameraLook[1]) * (tCameraCoord[1] - tCameraLook[1])
		+ (tCameraCoord[2] - tCameraLook[2]) * (tCameraCoord[2] - tCameraLook[2]);
	v12 = sqrtf(v5);
	if (v12 < 1.0)
	{
		tCameraCoord[0] = v13 * 1.0f + tCameraLook[0];
		tCameraCoord[1] = v14 * 1.0f + tCameraLook[1];
		tCameraCoord[2] = v15 * 1.0f + tCameraLook[2];
	}
	return 1;
}

BOOL WORLD_FOR_GXD::FindCameraInWorld(float tCameraLook[3], float tCameraEye[3], float tCameraRadius, float tCameraCoord[3])
{
	return WORLD2_FOR_GXD__FindCameraInWorld(this, tCameraLook, tCameraEye, tCameraCoord);
}
#endif

BOOL WORLD_FOR_GXD::TestCameraInWorldMObject(float tCameraLook[3], float tCameraEye[3])
{
	float X; // [esp+14h] [ebp-2Ch]
	float v6; // [esp+1Ch] [ebp-24h]
	float v7; // [esp+20h] [ebp-20h]
	float v8; // [esp+24h] [ebp-1Ch]
	int i; // [esp+28h] [ebp-18h]
	float v10; // [esp+2Ch] [ebp-14h]
	float v11; // [esp+30h] [ebp-10h]
	float v12; // [esp+34h] [ebp-Ch]
	float v13; // [esp+38h] [ebp-8h]
	float v14; // [esp+3Ch] [ebp-4h]

	if (!mCheckValidState)
		return 0;

	if (tCameraEye[0] == tCameraLook[0] && tCameraEye[1] == tCameraLook[1] && tCameraEye[2] == tCameraLook[2])
		return 0;

	if (!mMObjectInfo)
		return 0;

	v6 = tCameraEye[0] - tCameraLook[0];
	v7 = tCameraEye[1] - tCameraLook[1];
	v8 = tCameraEye[2] - tCameraLook[2];
	X = v6 * v6 + v7 * v7 + v8 * v8;
	v10 = sqrtf(X);
	if (v10 < 1.0f)
		return 0;
	for (i = 0; i < mMObjectInfoNum; i++)
	{
		v11 = v6 / v10;
		v12 = v7 / v10;
		v13 = v8 / v10;
		v14 = (mMObjectInfo[i].mCoord[0] - tCameraLook[0]) * v11 + (mMObjectInfo[i].mCoord[1] - tCameraLook[1]) * v12 + (mMObjectInfo[i].mCoord[2] - tCameraLook[2]) * v13;
		if (v14 >= 0.0f
			&& v10 >= v14
			&& mMObject[mMObjectInfo[i].mIndex].TestCameraInMObject(
				mMObjectInfo[i].mFrame,
				mMObjectInfo[i].mCoord,
				mMObjectInfo[i].mAngle,
				tCameraLook,
				tCameraEye))
		{
			return 1;
		}
	}
	return 0;
}

BOOL WORLD_FOR_GXD::GetYCoord(float x, float z, float* y, BOOL tCheckExistPostYCoord, float tPostYCoord, BOOL tCheckTwoSide, BOOL tCheckOnlyOne)
{
	if (!mCheckValidState)
	{
		return FALSE;
	}

	int index01;
	int tSelectNodeIndex;
	int tSelectChildIndex;
	BOOL tCheckExistYCoord;
	float tCoord[3];

	tSelectNodeIndex = 0;
	while (TRUE)
	{
		if (mQuadtree[tSelectNodeIndex].mChildNodeIndex[0] != -1)
		{
			for (index01 = 0; index01 < 4; index01++)
			{
				tSelectChildIndex = mQuadtree[tSelectNodeIndex].mChildNodeIndex[index01];
				if ((x >= mQuadtree[tSelectChildIndex].mBoxMin[0]) && (x <= mQuadtree[tSelectChildIndex].mBoxMax[0]) &&
					(z >= mQuadtree[tSelectChildIndex].mBoxMin[2]) && (z <= mQuadtree[tSelectChildIndex].mBoxMax[2]))
				{
					tSelectNodeIndex = tSelectChildIndex;
					break;
				}
			}
			if (index01 == 4)
			{
				return FALSE;
			}
		}
		else
		{
			break;
		}
	}
	if (!tCheckExistPostYCoord)
	{
		tPostYCoord = mQuadtree[0].mBoxMax[1];
	}
	tCheckExistYCoord = FALSE;
	tCoord[0] = x;
	tCoord[1] = 0.0f;
	tCoord[2] = z;
	for (index01 = 0; index01 < mQuadtree[tSelectNodeIndex].mTrisNum; index01++)
	{
		if (!tCheckTwoSide)
		{
			if (mWorldTris[mQuadtree[tSelectNodeIndex].mTrisIndex[index01]].mPlaneInfo[1] <= 0.0f)
			{
				continue;
			}
		}
		if (!GetYCoordWithTris(mQuadtree[tSelectNodeIndex].mTrisIndex[index01], tCoord[0], tCoord[2], &tCoord[1]))
		{
			continue;
		}
		if (tCoord[1] > tPostYCoord)
		{
			continue;
		}
		if (!CheckPointInTris(mQuadtree[tSelectNodeIndex].mTrisIndex[index01], &tCoord[0]))
		{
			continue;
		}
		if (!tCheckExistYCoord)
		{
			tCheckExistYCoord = TRUE;
			*y = tCoord[1];
			if (tCheckOnlyOne)
			{
				break;
			}
		}
		else
		{
			if (tCoord[1] > *y)
			{
				*y = tCoord[1];
			}
		}
	}
	return tCheckExistYCoord;
}

void WORLD_FOR_GXD::Path(float tSCoord[3], float tECoord[3], float tSpeed, float tPostTime, float tResult[3])
{
	if ((!mCheckValidState) || (tSpeed <= 0.0f) || (tPostTime <= 0.0f))
	{
		CopyMemory(&tResult[0], &tSCoord[0], 12);
		return;
	}

	float tPostLength = tSpeed * tPostTime;
	float tDirection[3];
	float tLength;
	float tCoord[3];

	tResult[0] = tSCoord[0];
	tResult[2] = tSCoord[2];
	while (TRUE)
	{
		tDirection[0] = tECoord[0] - tResult[0];
		tDirection[2] = tECoord[2] - tResult[2];
		tLength = sqrtf(tDirection[0] * tDirection[0] + tDirection[2] * tDirection[2]);
		if (tLength <= tPostLength)
		{
			tCoord[0] = tECoord[0];
			tCoord[2] = tECoord[2];
			if (!CheckPointInWorldWithoutYCoord(&tCoord[0]))
			{
				break;
			}
			tResult[0] = tCoord[0];
			tResult[2] = tCoord[2];
			break;
		}
		tDirection[0] /= tLength;
		tDirection[2] /= tLength;
		tCoord[0] = tResult[0] + tPostLength * tDirection[0];
		tCoord[2] = tResult[2] + tPostLength * tDirection[2];
		if (!CheckPointInWorldWithoutYCoord(&tCoord[0]))
		{
			break;
		}
		tResult[0] = tCoord[0];
		tResult[2] = tCoord[2];
	}
	if (!GetYCoord(tResult[0], tResult[2], &tResult[1], FALSE, 0.0f, FALSE, TRUE))
	{
		CopyMemory(&tResult[0], &tSCoord[0], 12);
		return;
	}
}

BOOL WORLD_FOR_GXD::Move(float tSCoord[3], float tECoord[3], float tSpeed, float tPostTime, BOOL* tCheckArrival)
{
	if ((!mCheckValidState) || (tSpeed <= 0.0f) || (tPostTime <= 0.0f))
	{
		*tCheckArrival = FALSE;
		return FALSE;
	}

	float tPostLength = tSpeed * tPostTime;
	float tDirection[3];
	float tLength;
	float tCoord[3];

	tDirection[0] = tECoord[0] - tSCoord[0];
	tDirection[2] = tECoord[2] - tSCoord[2];
	tLength = sqrtf(tDirection[0] * tDirection[0] + tDirection[2] * tDirection[2]);
	if (tLength <= tPostLength)
	{
		tCoord[0] = tECoord[0];
		tCoord[2] = tECoord[2];
		if (!GetYCoord(tCoord[0], tCoord[2], &tCoord[1], FALSE, 0.0f, FALSE, TRUE))
		{
			*tCheckArrival = FALSE;
			return FALSE;
		}
		CopyMemory(&tSCoord[0], &tCoord[0], 12);
		*tCheckArrival = TRUE;
		return TRUE;
	}
	tDirection[0] /= tLength;
	tDirection[2] /= tLength;
	tCoord[0] = tSCoord[0] + tPostLength * tDirection[0];
	tCoord[2] = tSCoord[2] + tPostLength * tDirection[2];
	if (!GetYCoord(tCoord[0], tCoord[2], &tCoord[1], FALSE, 0.0f, FALSE, TRUE))
	{
		*tCheckArrival = FALSE;
		return FALSE;
	}
	CopyMemory(&tSCoord[0], &tCoord[0], 12);
	*tCheckArrival = FALSE;
	return TRUE;
}


//capi BOOL Move2( float tSCoord[3], float tECoord[3], float tSpeed, float tPostTime, BOOL *tCheckArrival );

BOOL WORLD_FOR_GXD::GetXCoordWithTris(int tTrisIndex, float y, float z, float* x)
{
	if (mWorldTris[tTrisIndex].mPlaneInfo[0] == 0.0f)
	{
		return FALSE;
	}
	*x = (mWorldTris[tTrisIndex].mPlaneInfo[3] - mWorldTris[tTrisIndex].mPlaneInfo[1] * y - mWorldTris[tTrisIndex].mPlaneInfo[2] * z) / mWorldTris[tTrisIndex].mPlaneInfo[0];
	return TRUE;
}

BOOL WORLD_FOR_GXD::GetYCoordWithTris(int tTrisIndex, float x, float z, float* y)
{
	if (mWorldTris[tTrisIndex].mPlaneInfo[1] == 0.0f)
	{
		return FALSE;
	}
	*y = (mWorldTris[tTrisIndex].mPlaneInfo[3] - mWorldTris[tTrisIndex].mPlaneInfo[0] * x - mWorldTris[tTrisIndex].mPlaneInfo[2] * z) / mWorldTris[tTrisIndex].mPlaneInfo[1];
	return TRUE;
}

BOOL WORLD_FOR_GXD::GetZCoordWithTris(int tTrisIndex, float x, float y, float* z)
{
	if (mWorldTris[tTrisIndex].mPlaneInfo[2] == 0.0f)
	{
		return FALSE;
	}
	*z = (mWorldTris[tTrisIndex].mPlaneInfo[3] - mWorldTris[tTrisIndex].mPlaneInfo[0] * x - mWorldTris[tTrisIndex].mPlaneInfo[1] * y) / mWorldTris[tTrisIndex].mPlaneInfo[2];
	return TRUE;
}

BOOL WORLD_FOR_GXD::CheckPointInTris(int tTrisIndex, float tPoint[3])
{
	float tV0[3];
	float tV1[3];
	float tV2[3];
	float tDot00;
	float tDot01;
	float tDot02;
	float tDot11;
	float tDot12;
	float tInvDenom;
	float tU;
	float tV;

	tV0[0] = mWorldTris[tTrisIndex].mVertex[1].mV[0] - mWorldTris[tTrisIndex].mVertex[0].mV[0];
	tV0[1] = mWorldTris[tTrisIndex].mVertex[1].mV[1] - mWorldTris[tTrisIndex].mVertex[0].mV[1];
	tV0[2] = mWorldTris[tTrisIndex].mVertex[1].mV[2] - mWorldTris[tTrisIndex].mVertex[0].mV[2];
	tV1[0] = mWorldTris[tTrisIndex].mVertex[2].mV[0] - mWorldTris[tTrisIndex].mVertex[0].mV[0];
	tV1[1] = mWorldTris[tTrisIndex].mVertex[2].mV[1] - mWorldTris[tTrisIndex].mVertex[0].mV[1];
	tV1[2] = mWorldTris[tTrisIndex].mVertex[2].mV[2] - mWorldTris[tTrisIndex].mVertex[0].mV[2];
	tV2[0] = tPoint[0] - mWorldTris[tTrisIndex].mVertex[0].mV[0];
	tV2[1] = tPoint[1] - mWorldTris[tTrisIndex].mVertex[0].mV[1];
	tV2[2] = tPoint[2] - mWorldTris[tTrisIndex].mVertex[0].mV[2];
	tDot00 = tV0[0] * tV0[0] + tV0[1] * tV0[1] + tV0[2] * tV0[2];
	tDot01 = tV0[0] * tV1[0] + tV0[1] * tV1[1] + tV0[2] * tV1[2];
	tDot02 = tV0[0] * tV2[0] + tV0[1] * tV2[1] + tV0[2] * tV2[2];
	tDot11 = tV1[0] * tV1[0] + tV1[1] * tV1[1] + tV1[2] * tV1[2];
	tDot12 = tV1[0] * tV2[0] + tV1[1] * tV2[1] + tV1[2] * tV2[2];
	if ((tDot00 * tDot11 - tDot01 * tDot01) == 0.0f)
	{
		return FALSE;
	}
	tInvDenom = 1.0f / (tDot00 * tDot11 - tDot01 * tDot01);
	tU = (tDot11 * tDot02 - tDot01 * tDot12) * tInvDenom;
	if (tU < 0.0f)
	{
		return FALSE;
	}
	tV = (tDot00 * tDot12 - tDot01 * tDot02) * tInvDenom;
	if (tV < 0.0f)
	{
		return FALSE;
	}
	if ((tU + tV) > 1.0f)
	{
		return FALSE;
	}
	return TRUE;
}

BOOL WORLD_FOR_GXD::CheckPointInTrisWithoutYCoord(int tTrisIndex, float tPoint[3])
{
	float tV0[2];
	float tV1[2];
	float tV2[2];
	float tDot00;
	float tDot01;
	float tDot02;
	float tDot11;
	float tDot12;
	float tInvDenom;
	float tU;
	float tV;

	tV0[0] = mWorldTris[tTrisIndex].mVertex[1].mV[0] - mWorldTris[tTrisIndex].mVertex[0].mV[0];
	tV0[1] = mWorldTris[tTrisIndex].mVertex[1].mV[2] - mWorldTris[tTrisIndex].mVertex[0].mV[2];
	tV1[0] = mWorldTris[tTrisIndex].mVertex[2].mV[0] - mWorldTris[tTrisIndex].mVertex[0].mV[0];
	tV1[1] = mWorldTris[tTrisIndex].mVertex[2].mV[2] - mWorldTris[tTrisIndex].mVertex[0].mV[2];
	tV2[0] = tPoint[0] - mWorldTris[tTrisIndex].mVertex[0].mV[0];
	tV2[1] = tPoint[2] - mWorldTris[tTrisIndex].mVertex[0].mV[2];
	tDot00 = tV0[0] * tV0[0] + tV0[1] * tV0[1];
	tDot01 = tV0[0] * tV1[0] + tV0[1] * tV1[1];
	tDot02 = tV0[0] * tV2[0] + tV0[1] * tV2[1];
	tDot11 = tV1[0] * tV1[0] + tV1[1] * tV1[1];
	tDot12 = tV1[0] * tV2[0] + tV1[1] * tV2[1];
	if ((tDot00 * tDot11 - tDot01 * tDot01) == 0.0f)
	{
		return FALSE;
	}
	tInvDenom = 1.0f / (tDot00 * tDot11 - tDot01 * tDot01);
	tU = (tDot11 * tDot02 - tDot01 * tDot12) * tInvDenom;
	if (tU < 0.0f)
	{
		return FALSE;
	}
	tV = (tDot00 * tDot12 - tDot01 * tDot02) * tInvDenom;
	if (tV < 0.0f)
	{
		return FALSE;
	}
	if ((tU + tV) > 1.0f)
	{
		return FALSE;
	}
	return TRUE;
}

BOOL WORLD_FOR_GXD::CheckPointInWorldWithoutYCoord(float tPoint[3])
{
	if (!mCheckValidState)
	{
		return FALSE;
	}

	int index01;
	int tSelectNodeIndex;
	int tSelectChildIndex;

	tSelectNodeIndex = 0;
	while (TRUE)
	{
		if (mQuadtree[tSelectNodeIndex].mChildNodeIndex[0] != -1)
		{
			for (index01 = 0; index01 < 4; index01++)
			{
				tSelectChildIndex = mQuadtree[tSelectNodeIndex].mChildNodeIndex[index01];
				if ((tPoint[0] >= mQuadtree[tSelectChildIndex].mBoxMin[0]) && (tPoint[0] <= mQuadtree[tSelectChildIndex].mBoxMax[0]) &&
					(tPoint[2] >= mQuadtree[tSelectChildIndex].mBoxMin[2]) && (tPoint[2] <= mQuadtree[tSelectChildIndex].mBoxMax[2]))
				{
					tSelectNodeIndex = tSelectChildIndex;
					break;
				}
			}
			if (index01 == 4)
			{
				return FALSE;
			}
		}
		else
		{
			break;
		}
	}
	for (index01 = 0; index01 < mQuadtree[tSelectNodeIndex].mTrisNum; index01++)
	{
		if (CheckPointInTrisWithoutYCoord(mQuadtree[tSelectNodeIndex].mTrisIndex[index01], &tPoint[0]))
		{
			return TRUE;
		}
	}
	return FALSE;
}

BOOL WORLD_FOR_GXD::CheckRayInTris(int tTrisIndex, float tQ[3], float tV[3], float tCoord[3], BOOL tCheckTwoSide)
{
	float v7;
	float v8;
	WORLDTRIS_FOR_GXD* t = &mWorldTris[tTrisIndex];

	v8 = t->mPlaneInfo[0] * tV[0] + t->mPlaneInfo[1] * tV[1] + t->mPlaneInfo[2] * tV[2];
	if (tCheckTwoSide)
	{
		if (v8 == 0.0f)
			return 0;
	}
	else if (v8 >= 0.0f)
	{
		return 0;
	}
	v7 = (t->mPlaneInfo[3] - (t->mPlaneInfo[0] * tQ[0] + t->mPlaneInfo[1] * tQ[1] + t->mPlaneInfo[2] * tQ[2])) / v8;
	if (v7 < 0.0f)
		return 0;
	tCoord[0] = v7 * tV[0] + tQ[0];
	tCoord[1] = v7 * tV[1] + tQ[1];
	tCoord[2] = v7 * tV[2] + tQ[2];
	return CheckPointInTris(tTrisIndex, tCoord);
}

BOOL WORLD_FOR_GXD::CheckSegmentInTris(int tTrisIndex, float tQ[3], float tV[3], float tCoord[3], BOOL tCheckTwoSide)
{
	float a2;
	float v8;
	WORLDTRIS_FOR_GXD* t = &mWorldTris[tTrisIndex];

	a2 = t->mPlaneInfo[1] * tV[1] + t->mPlaneInfo[2] * tV[2] + t->mPlaneInfo[0] * tV[0];
	if (tCheckTwoSide)
	{
		if (a2 == 0.0f)
			return 0;
	}
	else if (a2 >= 0.0f)
	{
		return 0;
	}
	v8 = (t->mPlaneInfo[3] - (t->mPlaneInfo[2] * tQ[2] + t->mPlaneInfo[0] * tQ[0] + t->mPlaneInfo[1] * tQ[1])) / a2;
	if (v8 < 0.0f || v8 > 1.0f)
		return 0;
	tCoord[0] = v8 * *tV + *tQ;
	tCoord[1] = v8 * tV[1] + tQ[1];
	tCoord[2] = v8 * tV[2] + tQ[2];
	return CheckPointInTris(tTrisIndex, tCoord);
}
