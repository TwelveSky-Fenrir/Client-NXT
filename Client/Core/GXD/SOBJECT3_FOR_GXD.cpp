#include "H01_Platform.h"
#include <Core/ZlibScope.h>

#define GORET() { goto RET; }

SOBJECT3_FOR_GXD::SOBJECT3_FOR_GXD(void)
{
    Init();
}

SOBJECT3_FOR_GXD::~SOBJECT3_FOR_GXD(void)
{
    Free();
}

void SOBJECT3_FOR_GXD::Init(void)
{
    mCheckValidState = 0;
    mSkin = 0;
}
void SOBJECT3_FOR_GXD::Free(void)
{
    mCheckValidState = FALSE;
    if (mSkin)
    {
        for (int i = 0; i < mSkinNum; i++)
        {
            mSkin[i].Free();
        }
        mem::release(&mSkin);
    }
}

BYTE* GXCWKey = NULL;
BYTE* GXCWCreatekey()
{
	if (GXCWKey != NULL)
	{
		return GXCWKey;
	}
	GXCWKey = (BYTE*)GlobalAlloc(GMEM_FIXED, 200000);
	if (GXCWKey == NULL)
		return NULL;

	int oldPos, newPost;
	BYTE tmp[16];
	BYTE cur;
	int i;

	tmp[0] = 0xAD;
	tmp[1] = 0x3F;
	tmp[2] = 0xBB;
	tmp[3] = 0x3B;
	tmp[4] = 0x7E;
	tmp[5] = 0xE5;
	tmp[6] = 0xD6;
	tmp[7] = 0x6A;
	tmp[8] = 0x1B;
	tmp[9] = 0xCC;
	tmp[10] = 0x39;
	tmp[11] = 0x3B;
	tmp[12] = 0xF5;
	memcpy(&tmp[13], ",=J", 3);
	for (i = 0; i < 256; ++i)
		GXCWKey[i] = i;
	newPost = 0;
	for (i = 0; i < 256; ++i)
	{
		oldPos = (GXCWKey[i] + tmp[newPost]) % 256;
		cur = GXCWKey[i];
		GXCWKey[i] = GXCWKey[oldPos];
		GXCWKey[oldPos] = cur;
		newPost = (newPost + 1) % 16;
	}
	for (i = 0; i < 256; ++i)
		GXCWKey[GXCWKey[i] + 256] = i;
	return GXCWKey;
}
BYTE* GXCWGetKey()
{
	return GXCWCreatekey();
}

void GXCWNewDecrypt(BYTE* key, BYTE* tData1, BYTE* tData2, DWORD tSize)
{
	DWORD i;
	DWORD tCount;

	tCount = tSize >> 1;
	for (i = 0; i < tCount; ++i)
	{
		tData2[i] = key[tData1[i] + 256];
	}
}

BOOL SOBJECT3_FOR_GXD::Load(char* tFileName, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData)
{
	BOOL result = FALSE;
	int i;
	int newPos;
	BYTE* tBuffer;
	DWORD output_size, NumberOfBytesRead;

	if (mCheckValidState)
		return 0;

	FileScope f(tFileName);
	HANDLE hFile = f.hfile;
	if (!f.opened)
		return FALSE;

	BYTE* tFileData = mem::alloc<BYTE*>(f.fileSize);
	if (!tFileData)
	{
		printf("alloc file error: %s \r\n", tFileName);
		mem::release(&tFileData);
		Free();
		return FALSE;
	}
	//if (!ReadFile(hFile, tFileData, f.fileSize, &NumberOfBytesRead, 0) || NumberOfBytesRead != f.fileSize)
	if (!f.Read(tFileData, f.fileSize))
    {
		printf("can not read tFileData\r\n");
		mem::release(&tFileData);
		CloseHandle(hFile);
		Free();
		return FALSE;
	}

	CloseHandle(hFile);
	hFile = INVALID_HANDLE_VALUE;
	GXCWNewDecrypt(GXCWGetKey(), tFileData, tFileData, f.fileSize);
	memcpy(&output_size, tFileData, sizeof(output_size));

	if (output_size > f.fileSize)
	{
		printf("output_size(%ld) > tFileSize(%ld)\r\n", output_size, f.fileSize);
		mem::release(&tFileData);
		Free();
		return FALSE;
	}

	tBuffer = tFileData + 4;
	memcpy(&mSkinNum, &tFileData[4], sizeof(mSkinNum));
	newPos = 4;
	mSkin = mem::alloc<SKIN3_FOR_GXD*>(mSkinNum * sizeof(SKIN3_FOR_GXD));

	if (!mSkin)
	{
		printf("mSkin is null\r\n", output_size, f.fileSize);
		mem::release(&tFileData);
		Free();
		return FALSE;
	}

	for (i = 0; i < mSkinNum; ++i)
		mSkin[i].Init();

	for (i = 0; i < mSkinNum; ++i)
	{
		if (!mSkin[i].Load(tCheckCreateTexture, tCheckRemoveFileData, tBuffer, &newPos))
		{
			printf("!mSkin[%d].Load(TRUE,TRUE,%d,%d)\r\n", i, output_size, f.fileSize);
			mem::release(&tFileData);
			Free();
			return FALSE;
		}
	}
	mem::release(&tFileData);
	//Free();
	mCheckValidState = TRUE;
	return TRUE;
}

void SOBJECT3_FOR_GXD::Draw(int tDrawSort, float tFrame, float* tCoord, float* tAngle, float tPostTimeForEffect, TEXTURE_FOR_GXD* tTexture, BOOL tCheckDrawCameraSpecularEffect, MOTION_FOR_GXD* tMotion, float tRangeForCulling, BOOL tCheckShadow, void* tWorld, BOOL tCheckCalculateNormal, float tScale[3], int tEffectSort)
{
    int i;
    int iFrame = (int)tFrame;
    TEXTURE_FOR_GXD* pTexture;
    BOOL pDraw;

    if (!mCheckValidState)
        return;

    if (!tMotion || !tMotion->mCheckValidState || iFrame < 0 || iFrame >= tMotion->mFrameNum)
        return;

    float tCenter[3];
    float tRadius = tRangeForCulling * 0.5f;
    tCenter[0] = tCoord[0];
    tCenter[1] = tRadius + tCoord[1];
    tCenter[2] = tCoord[2];

    if (!mGXD->CheckSphereInFrustum(tCenter, tRadius))
        return;

    if (tEffectSort == 2)
    {
        int v56;
        mGXD->mGraphicDevice->SetFVF(274);
        TRS();
        mGXD->mWorldMatrix = xTRSMatrix;
        mGXD->mGraphicDevice->SetTransform(D3DTS_WORLD, &xTRSMatrix);

        for (i = 0; i < mSkinNum; i++)
            mSkin[i].ReadyForDraw(iFrame, tMotion, tCheckCalculateNormal, tScale);
        if (tDrawSort == 1)
        {
            if (tTexture && tTexture->mTexture)
            {
                if (tTexture->mAlphaModeCase != 2)
                {
                    for (i = 0; i < mSkinNum; i++)
                    {
                        if (mSkin[i].mCheckValidState)
                        {
                            mSkin[i].Draw(iFrame, tPostTimeForEffect, tTexture, tCheckDrawCameraSpecularEffect, tMotion, 0, 0, 0);
                        }
                    }
                }
            }
            else
            {
                for (i = 0; i < mSkinNum; i++)
                {
                    if (mSkin[i].mCheckValidState)
                    {
                        v56 = 0;
                        pTexture = 0;
                        if (mSkin[i].mEffect.mCheckTextureAnimation && mSkin[i].mAnimationMap->mTexture)
                        {
                            if (mSkin[i].mAnimationMap->mAlphaModeCase == 2 || mSkin[i].mAnimationMap->mAlphaModeCase == 3)
                                continue;
                            v56 = 1;
                        }
                        if (!v56 && mSkin[i].mTexture[0].mTexture)
                        {
                            if (mSkin[i].mTexture[0].mAlphaModeCase == 2 || mSkin[i].mTexture[0].mAlphaModeCase == 3)
                                continue;
                            v56 = 1;
                        }
                        if (v56)
                            goto LABEL_44;
                        if (mSkin->mTexture[0].mAlphaModeCase != 2 && mSkin->mTexture[0].mAlphaModeCase != 3)
                        {
                            pTexture = mSkin->mTexture;
                        LABEL_44:
                            mSkin[i].Draw(iFrame, tPostTimeForEffect, pTexture, tCheckDrawCameraSpecularEffect, tMotion, 0, 0, 0);
                            continue;
                        }
                    }
                }
            }
        }
        if (tDrawSort == 2)
        {
            if (tTexture && tTexture->mTexture)
            {
                if (tTexture->mAlphaModeCase == 2)
                {
                    for (i = 0; i < mSkinNum; i++)
                    {
                        if (mSkin[i].mCheckValidState)
                        {
                            mSkin[i].Draw(iFrame, tPostTimeForEffect, tTexture, tCheckDrawCameraSpecularEffect, tMotion, 0, 0, 0);
                        }
                    }
                }
            }
            else
            {
                for (i = 0; i < mSkinNum; i++)
                {
                    if (mSkin[i].mCheckValidState)
                    {
                        v56 = 0;
                        pTexture = 0;
                        if (mSkin[i].mEffect.mCheckTextureAnimation && mSkin[i].mAnimationMap->mTexture)
                        {
                            if (mSkin[i].mAnimationMap->mAlphaModeCase != 2 && mSkin[i].mAnimationMap->mAlphaModeCase != 3)
                                continue;
                            v56 = 1;
                        }
                        if (!v56 && mSkin[i].mTexture[0].mTexture)
                        {
                            if (mSkin[i].mTexture[0].mAlphaModeCase != 2 && mSkin[i].mTexture[0].mAlphaModeCase != 3)
                                continue;
                            v56 = 1;
                        }
                        if (v56)
                            goto LABEL_76;
                        if (mSkin->mTexture[0].mAlphaModeCase == 2 || mSkin->mTexture[0].mAlphaModeCase == 3)
                        {
                            pTexture = mSkin->mTexture;
                        LABEL_76:
                            mSkin[i].Draw(iFrame, tPostTimeForEffect, pTexture, tCheckDrawCameraSpecularEffect, tMotion, 0, 0, 0);
                            continue;
                        }
                    }
                }
            }
        }

        return;
    }

    mGXD->mGraphicDevice->SetFVF(274);
    TRS();
    mGXD->mWorldMatrix = xTRSMatrix;
    mGXD->mGraphicDevice->SetTransform(D3DTS_WORLD, &xTRSMatrix);

    for (i = 0; i < mSkinNum; i++)
        mSkin[i].ReadyForDraw(iFrame, tMotion, tCheckCalculateNormal, tScale);

    if (tDrawSort == 2)
    {
        if (tTexture && tTexture->mTexture)
        {
            if (tTexture->mAlphaModeCase == 2)
            {
                for (i = 0; i < mSkinNum; i++)
                {
                    if (!mCheckValidState)
                        continue;
                    mSkin[i].Draw(iFrame, 0.0f, tTexture, tCheckDrawCameraSpecularEffect, tMotion, 0, (WORLD_FOR_GXD*)tWorld, tCheckCalculateNormal);
                }
            }
        }
        else
        {
            for (i = 0; i < mSkinNum; i++)
            {
                SKIN3_FOR_GXD* v24 = mSkin;
                SKIN3_FOR_GXD* v25 = &mSkin[i];
                pDraw = FALSE;

                if (!v25->mCheckValidState)
                    continue;

                if (v25->mEffect.mCheckTextureAnimation && v25->mAnimationMap->mTexture)
                    pDraw = TRUE;

                if (!pDraw)
                {
                    if (v25->mTexture[0].mTexture ? v25->mTexture[0].mAlphaModeCase == 2 : v24->mTexture[0].mAlphaModeCase == 2)
                        pDraw = TRUE;
                }

                if (pDraw)
                    mSkin[i].Draw(iFrame, 0.0f, tTexture, tCheckDrawCameraSpecularEffect, tMotion, 0, (WORLD_FOR_GXD*)tWorld, tCheckCalculateNormal);
            }
        }
        return;
    }
    if (!tTexture || !tTexture->mTexture)
    {
        for (i = 0; i < mSkinNum; i++)
        {
            SKIN3_FOR_GXD* v28 = mSkin;
            SKIN3_FOR_GXD* v29 = &mSkin[i];
            pDraw = FALSE;
            pTexture = NULL;

            if (!v29->mCheckValidState)
                continue;


            if (v29->mEffect.mCheckTextureAnimation)
            {
                if (v29->mAnimationMap->mTexture)
                    continue;
            }
            if (v29->mTexture[0].mTexture)
            {
                if (v29->mTexture[0].mAlphaModeCase != 2)
                    pDraw = TRUE;
            }
            else if (v28->mTexture[0].mAlphaModeCase != 2)
            {
                pDraw = TRUE;
                pTexture = &v28->mTexture[0];
            }

            if (pDraw)
                mSkin[i].Draw(iFrame, 0.0f, pTexture, tCheckDrawCameraSpecularEffect, tMotion, 0, (WORLD_FOR_GXD*)tWorld, tCheckCalculateNormal);
        }
        return;
    }
    if (tTexture->mAlphaModeCase != 2)
    {
        for (i = 0; i < mSkinNum; i++)
        {
            if (!mSkin[i].mCheckValidState)
                continue;
            mSkin[i].Draw(iFrame, 0.0f, tTexture, tCheckDrawCameraSpecularEffect, tMotion, 0, (WORLD_FOR_GXD*)tWorld, tCheckCalculateNormal);
        }
    }
}