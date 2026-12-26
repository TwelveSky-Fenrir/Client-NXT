#include "H01_Platform.h"
#include <Core/Memory.h>

#define GORET() {  goto RET; }

SKIN3_FOR_GXD::SKIN3_FOR_GXD(void)
{
	Init();
}

SKIN3_FOR_GXD::~SKIN3_FOR_GXD(void)
{
	Free();
}

void SKIN3_FOR_GXD::Init(void)
{
	mCheckValidState = FALSE;
	mVertexBuffer = 0;
	mWeightBuffer = 0;
	mIndexBuffer = 0;
	mMotionVertex = 0;
	mMotionNormal = 0;
	mUseVertexBuffer = 0;
	mUseIndexBuffer = 0;
	mTexture[0].Init();
	mTexture[1].Init();
	mTexture[2].Init();
	mAnimationMapNum = 0;
	mAnimationMap = 0;
	aa = 0;
	a3[0] = 1.0f;
	a3[1] = 1.0f;
	a3[2] = 1.0f;
}


void SKIN3_FOR_GXD::Free(void)
{
	mCheckValidState = 0;
	mem::release(&mVertexBuffer);
	mem::release(&mWeightBuffer);
	mem::release(&mIndexBuffer);
	mem::release(&mMotionVertex);
	mem::release(&mMotionNormal);
	SAFE_RELEASE(mUseVertexBuffer);
	SAFE_RELEASE(mUseIndexBuffer);
	mTexture[0].Free();
	mTexture[1].Free();
	mTexture[2].Free();
	if (mAnimationMap)
	{
		for (int i = 0; i < mAnimationMapNum; i++)
		{
			mAnimationMap[i].Free();
		}
		mem::release(&mAnimationMap);
	}
	mAnimationMapNum = 0;

	//mem::release(&mScaleKeyMatrix);
}

BOOL SKIN3_FOR_GXD::Load(BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData, BYTE* tBuffer, int* newPos)
{
	int fPos;

	if (mCheckValidState)
	{
		return FALSE;
	}
	memcpy(&mCheckValidState, &tBuffer[*newPos], sizeof(mCheckValidState));
	*newPos += 4;
	if (!mCheckValidState)
	{
		return TRUE;
	}
	mCheckValidState = FALSE;
	memcpy(&mEffect, &tBuffer[*newPos], sizeof(mEffect));
	*newPos += 120;
	memcpy(&mVertexNum, &tBuffer[*newPos], sizeof(mVertexNum));
	*newPos += 4;
	memcpy(&mUVNum, &tBuffer[*newPos], sizeof(mUVNum));
	*newPos += 4;
	memcpy(&mWeightNum, &tBuffer[*newPos], sizeof(mWeightNum));
	*newPos += 4;
	memcpy(&mTrisNum, &tBuffer[*newPos], sizeof(mTrisNum));
	*newPos += 4;
	memcpy(&mSize, &tBuffer[*newPos], sizeof(mSize));
	*newPos += 40;

	mVertexBuffer = (SKINVERTEX_FOR_GXD*)HeapAlloc(GetProcessHeap(), 0, sizeof(SKINVERTEX_FOR_GXD) * mVertexNum);
	if (!mVertexBuffer)
	{
		Free();
		return FALSE;
	}
	memcpy(mVertexBuffer, &tBuffer[*newPos], 32 * mVertexNum);

	if (mVertexNum == 4 && mUVNum == 4 && mTrisNum == 2)
	{
		SKINVERTEX_FOR_GXD tBillboard[4];
		memcpy(tBillboard, mVertexBuffer, sizeof(tBillboard));
		float v21, v64[2], v65[2], v66[2], v67[2], v62[2], v63[1];

		v64[0] = tBillboard[0].mT[0];
		v64[1] = tBillboard[0].mT[1];
		v21 = tBillboard[0].mT[1];
		v65[0] = tBillboard[1].mT[0];
		v65[1] = tBillboard[1].mT[1];
		v66[0] = tBillboard[2].mT[0];
		v66[1] = tBillboard[2].mT[1];
		v67[0] = tBillboard[3].mT[0];
		v67[1] = tBillboard[3].mT[1];
		v62[0] = tBillboard[0].mT[0];
		v63[0] = tBillboard[0].mT[1];
		v63[1] = tBillboard[0].mT[0];
		if (tBillboard[0].mT[0] < tBillboard[1].mT[0])
			v62[0] = v65[0];
		if (v64[0] > v65[0])
			v63[1] = v65[0];
		if (v64[1] < v65[1])
			v63[0] = v65[1];
		if (v64[1] > v65[1])
			v21 = v65[1];
		if (v62[0] < v66[0])
			v62[0] = v66[0];
		if (v63[1] > v66[0])
			v63[1] = v66[0];
		if (v63[0] < v66[1])
			v63[0] = v66[1];
		if (v21 > v66[1])
			v21 = v66[1];
		if (v62[0] < v67[0])
			v62[0] = v67[0];
		if (v63[1] > v67[0])
			v63[1] = v67[0];
		if (v63[0] < v67[1])
			v63[0] = v67[1];
		if (v21 > v67[1])
			v21 = v67[1];

		mVertextForBillboard[0].mN[0] = 0.0f;
		mVertextForBillboard[0].mN[1] = 0.0f;
		mVertextForBillboard[0].mN[2] = 0.0f;
		mVertextForBillboard[0].mT[0] = v63[1];
		mVertextForBillboard[0].mT[1] = v63[0];

		mVertextForBillboard[1].mN[0] = 0.0f;
		mVertextForBillboard[1].mN[1] = 0.0f;
		mVertextForBillboard[1].mN[2] = 0.0f;
		mVertextForBillboard[1].mT[0] = v63[1];
		mVertextForBillboard[1].mT[1] = v21;

		mVertextForBillboard[2].mN[0] = 0.0f;
		mVertextForBillboard[2].mN[1] = 0.0f;
		mVertextForBillboard[2].mN[2] = 0.0f;
		mVertextForBillboard[2].mT[0] = v62[0];
		mVertextForBillboard[2].mT[1] = v63[0];

		mVertextForBillboard[3].mN[0] = 0.0f;
		mVertextForBillboard[3].mN[1] = 0.0f;
		mVertextForBillboard[3].mN[2] = 0.0f;
		mVertextForBillboard[3].mT[0] = v62[0];
		mVertextForBillboard[3].mT[1] = v21;
	}
	*newPos += 32 * mVertexNum;

	mWeightBuffer = (SKINWEIGHT_FOR_GXD*)HeapAlloc(GetProcessHeap(), 0, sizeof(SKINWEIGHT_FOR_GXD) * mVertexNum);
	if (!mWeightBuffer)
	{
		Free();
		return FALSE;
	}
	memcpy(mWeightBuffer, &tBuffer[*newPos], 32 * mVertexNum);
	*newPos += 32 * mVertexNum;

	mIndexBuffer = (WORD*)HeapAlloc(GetProcessHeap(), 0, 6 * mTrisNum);
	if (!mIndexBuffer)
	{
		Free();
		return FALSE;
	}
	memcpy(mIndexBuffer, &tBuffer[*newPos], 6 * mTrisNum);
	*newPos += 6 * mTrisNum;

	mMotionVertex = (float*)HeapAlloc(GetProcessHeap(), 0, 12 * mVertexNum);
	if (!mMotionVertex)
	{
		Free();
		return FALSE;
	}

	for (int i = 0; i < mVertexNum; i++)
	{
		memcpy(&mMotionVertex[3 * i], &mVertexBuffer[i].mV, 12u);
	}
	mMotionNormal = (float*)HeapAlloc(GetProcessHeap(), 0, 12 * mVertexNum);
	if (!mMotionNormal)
	{
		Free();
		return FALSE;
	}
	for (int i = 0; i < mVertexNum; i++)
	{
		memcpy(&mMotionNormal[3 * i], &mVertexBuffer[i].mN, 12u);
	}


	if (FAILED(mGXD->mGraphicDevice->CreateVertexBuffer((sizeof(SKINVERTEX_FOR_GXD) * mVertexNum), D3DUSAGE_WRITEONLY, 0, D3DPOOL_MANAGED, &mUseVertexBuffer, 0)))
	{
		Free();
		return FALSE;
	}

	if (FAILED(mGXD->mGraphicDevice->CreateIndexBuffer((6 * mTrisNum), D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, D3DPOOL_MANAGED, &mUseIndexBuffer, 0)))
	{
		Free();
		return FALSE;
	}

	if (!mTexture[0].LoadGXCW(tCheckCreateTexture, tCheckRemoveFileData, tBuffer, newPos))
	{
		Free();
		return FALSE;
	}

	if (!mTexture[1].LoadGXCW(tCheckCreateTexture, tCheckRemoveFileData, tBuffer, newPos))
	{
		Free();
		return FALSE;
	}

	if (!mTexture[2].LoadGXCW(tCheckCreateTexture, tCheckRemoveFileData, tBuffer, newPos))
	{
		Free();
		return FALSE;
	}


	memcpy(&mAnimationMapNum, &tBuffer[*newPos], sizeof(mAnimationMapNum));
	*newPos += 4;
	if (mAnimationMapNum > 0)
	{
		mem::alloc(&mAnimationMap, sizeof(TEXTURE_FOR_GXD) * mAnimationMapNum);
		if (!mAnimationMap)
		{
			Free();
			return FALSE;
		}
		for (int i = 0; i < mAnimationMapNum; ++i)
		{
			mAnimationMap[i].Init();
		}
		for (int i = 0; i < mAnimationMapNum; ++i)
		{
			if (!mAnimationMap[i].LoadGXCW(1, 1, tBuffer, newPos))
			{
				Free();
				return FALSE;
			}
		}
	}
	mCheckValidState = TRUE;
	mCheckChangeNormalState = FALSE;

	return TRUE;
}


void SKIN3_FOR_GXD::ReadyForDraw(int tFrame, MOTION_FOR_GXD* tMotion, BOOL tCheckCalculateNormal, float* tScale)
{
	int i;
	D3DXVECTOR3 pOut;

	if (tMotion && tMotion->mCheckValidState)
	{
		D3DXMATRIX* mx = &tMotion->mKeyMatrix[tFrame * tMotion->mBoneNum];
		if (tCheckCalculateNormal)
		{
			for (i = 0; i < mVertexNum; i++)
			{
				SKIN3_FOR_GXD* s = this;
				SKINWEIGHT_FOR_GXD* w = &s->mWeightBuffer[i];
				SKINVERTEX_FOR_GXD* v = &s->mVertexBuffer[i];
				float* mv = &s->mMotionVertex[i * 3];
				float* mn = &s->mMotionNormal[i * 3];

#if 1
				D3DXVECTOR3 bi0, bi1, bi2, bi3;

				bi0 = D3DXVECTOR3(0, 0, 0);
				bi1 = D3DXVECTOR3(0, 0, 0);
				bi2 = D3DXVECTOR3(0, 0, 0);
				bi3 = D3DXVECTOR3(0, 0, 0);
				D3DXVec3TransformCoord(&bi0, (D3DXVECTOR3*)mv, &mx[w->mBoneIndex[0]]);
				D3DXVec3TransformCoord(&bi1, (D3DXVECTOR3*)mv, &mx[w->mBoneIndex[1]]);
				if (w->mBlendValue[2] > 0.0f)
					D3DXVec3TransformCoord(&bi2, (D3DXVECTOR3*)mv, &mx[w->mBoneIndex[2]]);
				if (w->mBlendValue[3] > 0.0f)
					D3DXVec3TransformCoord(&bi3, (D3DXVECTOR3*)mv, &mx[w->mBoneIndex[3]]);
				v->mV[0] = bi0.x * w->mBlendValue[0]
					+ bi1.x * w->mBlendValue[1]
					+ bi2.x * w->mBlendValue[2]
					+ bi3.x * w->mBlendValue[3];
				v->mV[1] = bi0.y * w->mBlendValue[0]
					+ bi1.y * w->mBlendValue[1]
					+ bi2.y * w->mBlendValue[2]
					+ bi3.y * w->mBlendValue[3];
				v->mV[2] = bi0.z * w->mBlendValue[0]
					+ bi1.z * w->mBlendValue[1]
					+ bi2.z * w->mBlendValue[2]
					+ bi3.z * w->mBlendValue[3];

				bi0 = D3DXVECTOR3(0, 0, 0);
				bi1 = D3DXVECTOR3(0, 0, 0);
				bi2 = D3DXVECTOR3(0, 0, 0);
				bi3 = D3DXVECTOR3(0, 0, 0);
				D3DXVec3TransformNormal(&bi0, (D3DXVECTOR3*)mn, &mx[w->mBoneIndex[0]]);
				D3DXVec3TransformNormal(&bi1, (D3DXVECTOR3*)mn, &mx[w->mBoneIndex[1]]);
				if (w->mBlendValue[2] > 0.0f)
					D3DXVec3TransformNormal(&bi2, (D3DXVECTOR3*)mn, &mx[w->mBoneIndex[2]]);
				if (w->mBlendValue[3] > 0.0f)
					D3DXVec3TransformNormal(&bi3, (D3DXVECTOR3*)mn, &mx[w->mBoneIndex[3]]);
				v->mN[0] = bi0.x * w->mBlendValue[0]
					+ bi1.x * w->mBlendValue[1]
					+ bi2.x * w->mBlendValue[2]
					+ bi3.x * w->mBlendValue[3];
				v->mN[1] = bi0.y * w->mBlendValue[0]
					+ bi1.y * w->mBlendValue[1]
					+ bi2.y * w->mBlendValue[2]
					+ bi3.y * w->mBlendValue[3];
				v->mN[2] = bi0.z * w->mBlendValue[0]
					+ bi1.z * w->mBlendValue[1]
					+ bi2.z * w->mBlendValue[2]
					+ bi3.z * w->mBlendValue[3];


#else

				D3DXVec3TransformCoord(&pOut, (D3DXVECTOR3*)mv, &mx[w->mBoneIndex[0]]);
				v->mV[0] = pOut.x;
				v->mV[1] = pOut.y;
				v->mV[2] = pOut.z;

				D3DXVec3TransformNormal(&pOut, (D3DXVECTOR3*)mn, &mx[w->mBoneIndex[0]]);
				v->mN[0] = pOut.x;
				v->mN[1] = pOut.y;
				v->mN[2] = pOut.z;
				D3DXVec3Normalize((D3DXVECTOR3*)v->mN, (CONST D3DXVECTOR3*)v->mN);

#endif

				mCheckChangeNormalState = 1;
			}
		}
		else
		{
			for (i = 0; i < mVertexNum; i++)
			{

				SKIN3_FOR_GXD* s = this;
				SKINWEIGHT_FOR_GXD* w = &s->mWeightBuffer[i];
				SKINVERTEX_FOR_GXD* v = &s->mVertexBuffer[i];
				float* mv = &s->mMotionVertex[i * 3];
				float* mn = &s->mMotionNormal[i * 3];

#if 1
				D3DXVECTOR3 bi0, bi1, bi2, bi3;

				bi0 = D3DXVECTOR3(0, 0, 0);
				bi1 = D3DXVECTOR3(0, 0, 0);
				bi2 = D3DXVECTOR3(0, 0, 0);
				bi3 = D3DXVECTOR3(0, 0, 0);
				D3DXVec3TransformCoord(&bi0, (D3DXVECTOR3*)mv, &mx[w->mBoneIndex[0]]);
				D3DXVec3TransformCoord(&bi1, (D3DXVECTOR3*)mv, &mx[w->mBoneIndex[1]]);
				if (w->mBlendValue[2] > 0.0f)
					D3DXVec3TransformCoord(&bi2, (D3DXVECTOR3*)mv, &mx[w->mBoneIndex[2]]);
				if (w->mBlendValue[3] > 0.0f)
					D3DXVec3TransformCoord(&bi3, (D3DXVECTOR3*)mv, &mx[w->mBoneIndex[3]]);
				v->mV[0] = bi0.x * w->mBlendValue[0]
					+ bi1.x * w->mBlendValue[1]
					+ bi2.x * w->mBlendValue[2]
					+ bi3.x * w->mBlendValue[3];
				v->mV[1] = bi0.y * w->mBlendValue[0]
					+ bi1.y * w->mBlendValue[1]
					+ bi2.y * w->mBlendValue[2]
					+ bi3.y * w->mBlendValue[3];
				v->mV[2] = bi0.z * w->mBlendValue[0]
					+ bi1.z * w->mBlendValue[1]
					+ bi2.z * w->mBlendValue[2]
					+ bi3.z * w->mBlendValue[3];
#else

				D3DXVec3TransformCoord(&pOut, (D3DXVECTOR3*)mv, &mx[w->mBoneIndex[0]]);
				v->mV[0] = pOut.x;
				v->mV[1] = pOut.y;
				v->mV[2] = pOut.z;

#endif

				if (mCheckChangeNormalState)
				{
					mCheckChangeNormalState = 0;
					memcpy(v->mN, mn, 12);
				}
			}
		}
	}
	else
	{
		for (i = 0; i < mVertexNum; i++)
		{
			SKINVERTEX_FOR_GXD* v = &mVertexBuffer[i];
			memcpy(v->mV, &mMotionVertex[i * 3], 12);
			memcpy(v->mN, &mMotionNormal[i * 3], 12);
		}
	}
}

void SKIN3_FOR_GXD::GetCenterCoord(float tCoord[3])
{
	int i;
	if (!mCheckValidState)
		return;

	tCoord[0] = 0.0f;
	tCoord[1] = 0.0f;
	tCoord[2] = 0.0f;
	for (i = 0; i < mVertexNum; i++)
	{
		tCoord[0] = mVertexBuffer[i].mV[0] + tCoord[0];
		tCoord[1] = mVertexBuffer[i].mV[1] + tCoord[1];
		tCoord[2] = mVertexBuffer[i].mV[2] + tCoord[2];
	}
	tCoord[0] = tCoord[0] / mVertexNum;
	tCoord[1] = tCoord[1] / mVertexNum;
	tCoord[2] = tCoord[2] / mVertexNum;
}

void SKIN3_FOR_GXD::Draw(int tFrame, float tPostTimeForEffect, TEXTURE_FOR_GXD* tTexture, BOOL tCheckDrawCameraSpecularEffect, MOTION_FOR_GXD* tMotion, BOOL tCheckShadow, WORLD_FOR_GXD* tWorld, BOOL tCheckCalculateNormal)
{
	D3DMATERIAL9 mat;
	int v22;
	D3DXVECTOR3 pOut;
	D3DXVECTOR3* v24;
	int v25;
	TEXTURE_FOR_GXD* pTexture;
	float v27;
	float v28;
	int v29;
	float tEffectTime;
	int v31;
	int i;
	float espd;
	float v34;
	float v35;
	float v36;
	float rColor[4];
	D3DXMATRIX pMatrix;

	if (!mCheckValidState)
		return;

	tEffectTime = mGXD->GetTotalElapsedSeconds() + tPostTimeForEffect;
	v31 = 1;
	v22 = 0;
	v29 = 0;
	v25 = 0;
	if (mEffect.mCheckRadiation)
	{
		espd = tEffectTime * mEffect.mRadiationSpeed;
		for (i = 0; i < 4; i++)
		{
			v34 = mEffect.mRadiationHighLimit[i] - mEffect.mRadiationLowLimit[i];
			if (v34 <= 0.0f)
			{
				rColor[i] = mEffect.mRadiationLowLimit[i];
			}
			else
			{
				v35 = espd / v34;
				v36 = (v35 - v35) * v34;
				if ((int)v35 % 2)
					rColor[i] = mEffect.mRadiationHighLimit[i] - v36;
				else
					rColor[i] = mEffect.mRadiationLowLimit[i] + v36;
			}
		}
		v31 = 0;
		mGXD->SetAmbientLight(2, D3DXCOLOR(rColor));
	}
	//mGXD->SetShader(0);
	if (mEffect.mCheckLightBright && v31)
	{
		v31 = 0;
		mGXD->SetAmbientLight(1, D3DXCOLOR());
	}
	if (tTexture && tTexture->mTexture)
	{
		if (tTexture->mAlphaModeCase == 1)
		{
			v22 = 1;
			mGXD->SetRenderState(D3DRS_ALPHATESTENABLE, 1);
			mGXD->SetRenderState(D3DRS_ALPHAREF, 128);
		}
		else if (tTexture->mAlphaModeCase == 2)
		{
			v29 = 1;
			mGXD->SetRenderState(D3DRS_ZWRITEENABLE, 0);
			mGXD->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
		}
		mGXD->SetTexture(0, tTexture->mTexture);
	}
	else if (mEffect.mCheckTextureAnimation && mAnimationMap->mTexture)
	{
		v29 = 1;
		mGXD->SetRenderState(D3DRS_ZWRITEENABLE, 0);
		mGXD->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
		mGXD->SetTexture(0, mAnimationMap[int(tEffectTime * mEffect.mTextureAnimationSpeed) % mAnimationMapNum].mTexture);
	}
	else if (mTexture[0].mTexture)
	{
		if (mTexture[0].mAlphaModeCase && mTexture[0].mAlphaModeCase != 1)
		{
			if (mTexture[0].mAlphaModeCase == 2)
			{
				v29 = 1;
				mGXD->SetRenderState(D3DRS_ZWRITEENABLE, 0);
				mGXD->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
			}
			else if (mTexture[0].mAlphaModeCase == 3)
			{
				v25 = 1;
				memset(&mat, 0, sizeof(mat));
				mat.Ambient.r = 1.0f;
				mat.Diffuse.r = 1.0f;
				mat.Ambient.g = 1.0f;
				mat.Diffuse.g = 1.0f;
				mat.Ambient.b = 1.0f;
				mat.Diffuse.b = 1.0f;
				mat.Ambient.a = 1.0f;
				mat.Diffuse.a = 1.0f;
				mGXD->SetMaterial(&mat);
				mGXD->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
				mGXD->SetRenderState(D3DRS_TEXTUREFACTOR, -1);
				mGXD->SetTextureStageState(0, D3DTSS_COLOROP, 13);
				mGXD->SetTextureStageState(0, D3DTSS_COLORARG2, 3);
				mGXD->SetTextureStageState(0, D3DTSS_ALPHAARG1, 0);
				mGXD->SetTextureStageState(0, D3DTSS_ALPHAARG2, 0);
				mGXD->SetTextureStageState(1, D3DTSS_COLOROP, 4);
				mGXD->SetTextureStageState(1, D3DTSS_COLORARG1, 1);
				mGXD->SetTextureStageState(1, D3DTSS_COLORARG2, 0);
				mGXD->SetTextureStageState(1, D3DTSS_ALPHAOP, 2);
				mGXD->SetTextureStageState(1, D3DTSS_ALPHAARG1, 1);
				mGXD->SetTextureStageState(1, D3DTSS_TEXCOORDINDEX, 0);
			}
		}
		else
		{
			v22 = 1;
			mGXD->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
			mGXD->SetRenderState(D3DRS_ALPHAREF, 128);
			mGXD->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
		}
		mGXD->SetTexture(0, mTexture[0].mTexture);
	}
	else
	{
		mGXD->SetTexture(0, 0);
	}
	if (mEffect.mCheckUVScroll1)
	{
		mGXD->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
		D3DXMatrixIdentity(&pMatrix);
		switch (mEffect.mUVScrollSort1)
		{
		case 1:
			pMatrix._31 = tEffectTime * mEffect.mUVScrollSpeed1;
			pMatrix._32 = 0.0f;
			break;
		case 2:
			pMatrix._31 = 0.0f;
			pMatrix._32 = tEffectTime * mEffect.mUVScrollSpeed1;
			break;
		case 3:
			pMatrix._31 = tEffectTime * mEffect.mUVScrollSpeed1;
			pMatrix._32 = tEffectTime * mEffect.mUVScrollSpeed1;
			break;
		case 4:
			pMatrix._31 = tEffectTime * mEffect.mUVScrollSpeed1;
			pMatrix._32 = tEffectTime * -1.0f * mEffect.mUVScrollSpeed1;
			break;
		}
		mGXD->SetTransform(D3DTS_TEXTURE0, &pMatrix);
	}
	if (mEffect.mCheckBillboard)
	{
		if (v31)
		{
			v31 = 0;
			mGXD->SetAmbientLight(1, D3DXCOLOR());
		}
		D3DXMatrixIdentity(&pMatrix);
		mGXD->SetTransform(D3DTS_WORLD, &pMatrix);
		GetCenterCoord((float*)&pOut);
		D3DXVec3TransformCoord(&pOut, &pOut, &mGXD->mWorldMatrix);
		if (mEffect.mBillboardSort == 1)
			v24 = mGXD->mBillboardVertexInfoForAll;
		else
			v24 = mGXD->mBillboardVertexInfoForY;
		v27 = (mSize.mBoxMax[0] - mSize.mBoxMin[0]) * 0.5f;
		v28 = (mSize.mBoxMax[1] - mSize.mBoxMin[1]) * 0.5f;

		mVertextForBillboard[0].mV[0] = pOut.x - v24[0].x * v27 - v24[1].x * v28;
		mVertextForBillboard[0].mV[1] = pOut.y - v24[0].y * v27 - v24[1].y * v28;
		mVertextForBillboard[0].mV[2] = pOut.z - v24[0].z * v27 - v24[1].z * v28;
		mVertextForBillboard[1].mV[0] = pOut.x - v24->x * v27 + v24[1].x * v28;
		mVertextForBillboard[1].mV[1] = pOut.y - v24[0].y * v27 + v24[1].y * v28;
		mVertextForBillboard[1].mV[2] = pOut.z - v24[0].z * v27 + v24[1].z * v28;
		mVertextForBillboard[2].mV[0] = v24[0].x * v27 + pOut.x - v24[1].x * v28;
		mVertextForBillboard[2].mV[1] = v24[0].y * v27 + pOut.y - v24[1].y * v28;
		mVertextForBillboard[2].mV[2] = v24[0].z * v27 + pOut.z - v24[1].z * v28;
		mVertextForBillboard[3].mV[0] = v24[0].x * v27 + pOut.x + v24[1].x * v28;
		mVertextForBillboard[3].mV[1] = v24[0].y * v27 + pOut.y + v24[1].y * v28;
		mVertextForBillboard[3].mV[2] = v24[0].z * v27 + pOut.z + v24[1].z * v28;
		mGXD->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, mVertextForBillboard, sizeof(SKINVERTEX_FOR_GXD));
		mGXD->SetTransform(D3DTS_WORLD, &mGXD->mWorldMatrix);
	}
	else
	{
		mGXD->DrawIndexedPrimitiveUP(D3DPT_TRIANGLELIST, 0, mVertexNum, mTrisNum, mIndexBuffer, D3DFMT_INDEX16, mVertexBuffer, sizeof(SKINVERTEX_FOR_GXD));
	}

	if (mEffect.mCheckUVScroll1)
	{
		D3DXMatrixIdentity(&pMatrix);
		mGXD->SetTransform(D3DTS_TEXTURE0, &pMatrix);
		mGXD->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, 0);
	}
	pTexture = 0;
	if (mTexture[1].mCheckValidState)
		pTexture = &mTexture[1];
	if (pTexture)
	{
		if (pTexture->mAlphaModeCase == 1)
		{
			if (!v22)
			{
				v22 = 1;
				mGXD->SetRenderState(D3DRS_ALPHATESTENABLE, 1);
				mGXD->SetRenderState(D3DRS_ALPHAREF, 128);
			}
		}
		else if (pTexture->mAlphaModeCase == 2 && !v29)
		{
			v29 = 1;
			mGXD->SetRenderState(D3DRS_ZWRITEENABLE, 0);
			mGXD->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
		}
		if (pTexture)
			mGXD->SetTexture(0, pTexture->mTexture);
		else
			mGXD->SetTexture(0, 0);
		if (mEffect.mCheckUVScroll2)
		{
			mGXD->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, 2);
			D3DXMatrixIdentity(&pMatrix);
			switch (mEffect.mUVScrollSort2)
			{
			case 1:
				pMatrix._31 = tEffectTime * mEffect.mUVScrollSpeed2;
				pMatrix._32 = 0.0f;
				break;
			case 2:
				pMatrix._31 = 0.0f;
				pMatrix._32 = tEffectTime * mEffect.mUVScrollSpeed2;
				break;
			case 3:
				pMatrix._31 = tEffectTime * mEffect.mUVScrollSpeed2;
				pMatrix._32 = tEffectTime * mEffect.mUVScrollSpeed2;
				break;
			case 4:
				pMatrix._31 = tEffectTime * mEffect.mUVScrollSpeed2;
				pMatrix._32 = tEffectTime * -1.0f * mEffect.mUVScrollSpeed2;
				break;
			}
			mGXD->SetTransform(D3DTS_TEXTURE0, &pMatrix);
		}
		if (mEffect.mCheckBillboard)
		{
			if (v31)
			{
				v31 = 0;
				mGXD->SetAmbientLight(1, D3DXCOLOR());
			}
			mGXD->SetTransform(D3DTS_WORLD, &pMatrix);
			mGXD->DrawPrimitiveUP(5, 2, mVertextForBillboard, sizeof(SKINVERTEX_FOR_GXD));
			mGXD->SetTransform(D3DTS_WORLD, &mGXD->mWorldMatrix);
		}
		else
		{
			mGXD->DrawIndexedPrimitiveUP(4, 0, mVertexNum, mTrisNum, mIndexBuffer, D3DFMT_INDEX16, mVertexBuffer, sizeof(SKINVERTEX_FOR_GXD));
		}
		if (mEffect.mCheckUVScroll2)
		{
			D3DXMatrixIdentity(&pMatrix);
			mGXD->SetTransform(D3DTS_TEXTURE0, &pMatrix);
			mGXD->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, 0);
		}
	}

	if (v29)
	{
		mGXD->SetRenderState(D3DRS_ALPHABLENDENABLE, 0);
		mGXD->SetRenderState(D3DRS_ZWRITEENABLE, 1);
	}
	if (v22)
	{
		mGXD->SetRenderState(D3DRS_ALPHAREF, 0);
		mGXD->SetRenderState(D3DRS_ALPHATESTENABLE, 0);
	}
	if (v25 == 1)
	{
		mGXD->SetRenderState(D3DRS_ALPHABLENDENABLE, 0);
		mGXD->SetRenderState(D3DRS_TEXTUREFACTOR, -1);
	}
	if (!v31)
		mGXD->SetDefaultLight();
}
