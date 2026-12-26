#pragma once

#include <Core/ShareHeader.h>

class IMAGE_FOR_GXD
{
public:
    BOOL mCheckValidState;
    D3DXIMAGE_INFO mTextureInfo;
    D3DFORMAT mLoadFormat;
    IDirect3DTexture9* mTexture;

    IMAGE_FOR_GXD( void );
    ~IMAGE_FOR_GXD( void );
     void Init( void );
     void Free( void );
     int GetTwoPowerNumber( int tNumber );
     BOOL Load( char *tFileName );
     void Draw( int tX, int tY, BOOL tCheckExistPartInfo = FALSE, int iX = 0, int iY = 0, int lX = 0, int lY = 0 );
     void Draw2( int tX, int tY, float tScaleX, float tScaleY );
};

class TEXTURE_FOR_GXD
{
public:
    BOOL mCheckValidState;
    DWORD mFileDataSize;
    BYTE* mFileData;
    D3DXIMAGE_INFO mTextureInfo;
    int mProcessModeCase;
    int mAlphaModeCase;
    IDirect3DTexture9* mTexture;
    
	TEXTURE_FOR_GXD( void );
    ~TEXTURE_FOR_GXD( void );

     void Init( void );
     void Free( void );
     BOOL Load ( HANDLE hFile, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData );
     BOOL LoadGXCW(BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData, BYTE* tBuffer, int* newPos);
     BOOL LoadFromDDS( char *tFileName, int tProcessModeCase, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData );
};

typedef struct
{
    float mAxis[3][3];
    float mExtent[3];
    float mCenter[3];
    float mRadius;
} MESHSIZE_FOR_GXD;

typedef struct
{
    float mV[3];
    float mN[3];
    float mT[2];
} MESHVERTEX_FOR_GXD;

typedef struct
{
    BOOL mCheckTwoSide;
    BOOL mCheckRadiation;
    float mRadiationSpeed;
    float mRadiationLowLimit[4];
    float mRadiationHighLimit[4];
    BOOL mCheckLightBright;
    BOOL mCheckCameraSpecularEffect;
    int mCameraSpecularEffectSort;
    float mCameraSpecularEffectMaterialValue[4];
    float mCameraSpecularEffectMaterialPower;
    float mCameraSpecularEffectLightAddValue;
    BOOL mCheckTextureAnimation;
    float mTextureAnimationSpeed;
    BOOL mCheckUVScroll1;
    int mUVScrollSort1;
    float mUVScrollSpeed1;
    BOOL mCheckBillboard;
    int mBillboardSort;
    BOOL mCheckUVScroll2;
    int mUVScrollSort2;
    float mUVScrollSpeed2;
} MESHEFFECT_FOR_GXD;

class MESH_FOR_GXD
{
public:
    MESHVERTEX_FOR_GXD mVertexBufferForBillboard[4];
    BOOL mCheckValidState;
    MESHEFFECT_FOR_GXD mEffect;
    int mFrameNum;
    int mVertexNum;
    int mUVNum;
    int mTrisNum;
    float* mVertex;
    float* mNormal;
    float* mUV;
    WORD* mTris;
    MESHSIZE_FOR_GXD* mSize;
    IDirect3DVertexBuffer9* mVertexBuffer;
    IDirect3DIndexBuffer9* mIndexBuffer;
    TEXTURE_FOR_GXD mTexture[2];
    int mTextureAnimationNum;
    TEXTURE_FOR_GXD* mTextureAnimation;
    
    MESH_FOR_GXD( void );
    ~MESH_FOR_GXD( void );

     void Init( void );
     void Free( void );
     BOOL Load( HANDLE hFile, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData );

     void Draw( int tFrame, float tPostTimeForEffect, TEXTURE_FOR_GXD* tTexture, BOOL tCheckDrawCameraSpecularEffect, BYTE tBlendValue );
};

class MOBJECT_FOR_GXD
{
public:
    BOOL mCheckValidState;
    int mMeshNum;
    MESH_FOR_GXD* mMesh;
    MESHSIZE_FOR_GXD* mSize;
    
    MOBJECT_FOR_GXD( void );
    ~MOBJECT_FOR_GXD( void );

     void Init( void );
     void Free( void );
    
	 BOOL CreateWithBlankMesh( int tMeshNum );
	 BOOL Save( char *tFileName );
	 BOOL Save2( HANDLE hFile );
     BOOL Load( char *tFileName, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData );
	 BOOL Load( HANDLE hFile, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData );

	 void Draw( int tDrawSort, float tFrame, float tCoord[3], float tAngle[3], float tPostTimeForEffect, TEXTURE_FOR_GXD *tTexture, BOOL tCheckDrawCameraSpecularEffect, BYTE tBlendValue, float tScale[3] );

	//void MultiDraw( int tDrawSort, LPMOBJECTINFO_FOR_MULTIDRAW MultiDrawInfo, TEXTURE_FOR_GXD *tTexture, BOOL tCheckDrawCameraSpecularEffect  );

	 void DrawForShadow( float tFrame, float tCoord[3], float tAngle[3] );
	 void DrawForSelect( int tSelectMeshIndex, float tFrame, float tCoord[3], float tAngle[3] );
	 BOOL GetMeshSize( float tFrame, float tCoord[3], float tAngle[3], float tScale[3] );

	 BOOL TestCameraInMObject( float tFrame, float tCoord[3], float tAngle[3], float tCameraLook[3], float tCameraEye[3] );
	// BOOL SetScale( float x, float y, float z);
	// BOOL GetMeshSizeAfterScale( int tMeshIndex, int tFrameNum, MESHSIZE_FOR_GXD *tResultSize );
	// BOOL GetMeshSizeBeforeScale( int tMeshIndex, int tFrameNum, MESHSIZE_FOR_GXD *tResultSize );
	// D3DXVECTOR3 GetScaleValue( void );

	//--------//
	//MOBJECT2//
	//--------//
	// BOOL SaveToMOBJECT2( HANDLE hFile, int tLODStepNum );
	//--------//
	//--------//
	//--------//

};



typedef struct 
{
    float mV[3];
    DWORD mC;
    float mT[2];
} PARTICLEVERTEX_FOR_GXD;

typedef struct
{
    float mV[3];
    float mN[3];
    float mT[2];
} SKINVERTEX_FOR_GXD;

typedef struct
{
    float mBoxMin[3];
    float mBoxMax[3];
    float mCenter[3];
    float mRadius;
} SKINSIZE_FOR_GXD;

typedef struct
{
    BOOL mCheckTwoSide;
    BOOL mCheckRadiation;
    float mRadiationSpeed;
    float mRadiationLowLimit[4];
    float mRadiationHighLimit[4];
    BOOL mCheckLightBright;
    BOOL mCheckCameraSpecularEffect;
    int mCameraSpecularEffectSort;
    float mCameraSpecularEffectMaterialValue[4];
    float mCameraSpecularEffectMaterialPower;
    float mCameraSpecularEffectLightAddValue;
    BOOL mCheckTextureAnimation;
    float mTextureAnimationSpeed;
    BOOL mCheckUVScroll1;
    int mUVScrollSort1;
    float mUVScrollSpeed1;
    BOOL mCheckBillboard;
    int mBillboardSort;
    BOOL mCheckUVScroll2;
    int mUVScrollSort2;
    float mUVScrollSpeed2;
} SKINEFFECT_FOR_GXD;

typedef struct
{
    int mBoneIndex[4];
    float mBlendValue[4];
} SKINWEIGHT_FOR_GXD;

struct BUMPEFFECT_FOR_GXD
{
    DWORD dwPass;
    float fAmdPower;
    float fSpecPower;
    int iMetrialType;
};

class MOTION_FOR_GXD
{
public:
    BOOL mCheckValidState;
    int mFrameNum;
    int mBoneNum;
    D3DXMATRIX* mKeyMatrix;
    
    MOTION_FOR_GXD( void );
    ~MOTION_FOR_GXD( void );

     void Init( void );
     void Free( void );
     BOOL Load( char* tFileName );
     BOOL Load( HANDLE hFile );

};

class WORLD_FOR_GXD;
class SKIN_FOR_GXD
{
public:
    SKINVERTEX_FOR_GXD mVertexBufferForBillboard[4];
    BOOL mCheckChangeNormalState;
    BOOL mCheckValidState;
    SKINEFFECT_FOR_GXD mEffect;
    int mVertexNum;
    int mUVNum;
    int mWeightNum;
    int mTrisNum;
    float* mVertex;
    float* mNormal;
    float* mUV;
    float* mWeight;
    WORD* mTris;
    SKINSIZE_FOR_GXD mSize;
    SKINVERTEX_FOR_GXD* mVertexBuffer;
    SKINWEIGHT_FOR_GXD* mWeightBuffer;
    WORD* mIndexBuffer;
    float* mMotionVertex;
    float* mMotionNormal;
    TEXTURE_FOR_GXD mTexture[2];
    int mAnimationMapNum;
    TEXTURE_FOR_GXD* mAnimationMap;

    //
    //D3DXMATRIX* mScaleKeyMatrix;
    //D3DXVECTOR3 mScaleValue;
    //D3DXMATRIX mBillboardMatrix;
    //
    
    SKIN_FOR_GXD( void );
    ~SKIN_FOR_GXD( void );

     void Init( void );
     void Free( void );

    
	 BOOL ChangeStructureForAcceleration( void );
	 BOOL Save( HANDLE hFile );
     BOOL Load( HANDLE hFile, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData, BOOL isXTea, BOOL tCheckValidValue );
     void CreateTexture( BOOL tCheckRemoveFileData );
	 void DeleteTexture( void );

	 BOOL ProcessInvertNormal( void );
	 BOOL ProcessTwoSide( BOOL tCheckTwoSide );
	 BOOL ProcessRadiation( BOOL tCheckRadiation, float tRadiationSpeed, float tRadiationLowLimit[4], float tRadiationHighLimit[4] );
	 BOOL ProcessLightBright( BOOL tCheckLightBright );
	 BOOL ProcessCameraSpecularEffect( BOOL tCheckCameraSpecularEffect, int tCameraSpecularEffectSort, float tCameraSpecularEffectMaterialValue[4], float tCameraSpecularEffectMaterialPower, float tCameraSpecularEffectLightAddValue );
	 BOOL CreateWithBlankTextureAnimation( int tTextureAnimationNum );
	 BOOL ProcessTextureAnimation( BOOL tCheckTextureAnimation, float tTextureAnimationSpeed );
	 BOOL ProcessUVScroll1( BOOL tCheckUVScroll1, int tUVScrollSort1, float tUVScrollSpeed1 );
	 BOOL ProcessBillboard( BOOL tCheckBillboard, int tBillboardSort );
	 BOOL ProcessUVScroll2( BOOL tCheckUVScroll2, int tUVScrollSort2, float tUVScrollSpeed2 );


     void ReadyForDraw( int tFrame, MOTION_FOR_GXD *tMotion, BOOL tCheckCalculateNormal, float *tScale );
     void ReadyForDraw2( int tFrame, MOTION_FOR_GXD *tMotion, BOOL tCheckCalculateNormal, float *tScale );
     void Draw( int tFrame, float tPostTimeForEffect, TEXTURE_FOR_GXD* tTexture, BOOL tCheckDrawCameraSpecularEffect, MOTION_FOR_GXD* tMotion, BOOL tCheckShadow, WORLD_FOR_GXD* tWorld, BOOL tCheckCalculateNormal );
     void Draw2( int tFrame, float tPostTimeForEffect, TEXTURE_FOR_GXD* tTexture, BOOL tCheckDrawCameraSpecularEffect, MOTION_FOR_GXD* tMotion, BOOL tCheckShadow, WORLD_FOR_GXD* tWorld, BOOL tCheckCalculateNormal );
    
     void GetCenterCoord( float tCoord[3] );
	 BOOL SetScale( float x, float y, float z );
	 D3DXVECTOR3 GetScaleValue( void );
	 BOOL GetBBoxInfo( SKINSIZE_FOR_GXD *tResultSize);//Bounding Box
    
	//--------//
	//SOBJECT2//
	//--------//
	//int mPostVertexNum;
	//SKINVERTEX_FOR_GXD *mPostVertexBuffer;
	//SKINWEIGHT_FOR_GXD *mPostWeightBuffer;
	//int mPostTrisNum;
	//WORD *mPostIndexBuffer;
	//BOOL SaveToSOBJECT2( HANDLE hFile, int tLODStepNum );
	//BOOL AdjustDataForLOD( int tPostLODPolygonNum );
	//--------//
	//--------//
	//--------//

};

class SKIN3_FOR_GXD
{
public:

    BOOL mCheckChangeNormalState;
    BOOL mCheckValidState;
    SKINEFFECT_FOR_GXD mEffect;
    SKINSIZE_FOR_GXD mSize;
    SKINVERTEX_FOR_GXD mVertextForBillboard[4];
    int mVertexNum;
    int mWeightNum;
    int mTrisNum;
    int mUVNum;
    SKINVERTEX_FOR_GXD* mVertexBuffer;
    SKINWEIGHT_FOR_GXD* mWeightBuffer;
    WORD* mIndexBuffer;
    float* mMotionVertex;
    float* mMotionNormal;
    IDirect3DVertexBuffer9* mUseVertexBuffer;
    IDirect3DIndexBuffer9* mUseIndexBuffer;
    TEXTURE_FOR_GXD mTexture[3];
    int mAnimationMapNum;
    TEXTURE_FOR_GXD* mAnimationMap;
    int* aa;
    float a3[3];

    SKIN3_FOR_GXD(void);
    ~SKIN3_FOR_GXD(void);

    void Init(void);
    void Free(void);

    BOOL Load(BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData, BYTE* tBuffer, int* newPos);
    void ReadyForDraw(int tFrame, MOTION_FOR_GXD* tMotion, BOOL tCheckCalculateNormal, float* tScale);
    void GetCenterCoord(float tCoord[3]);
    void Draw(int tFrame, float tPostTimeForEffect, TEXTURE_FOR_GXD* tTexture, BOOL tCheckDrawCameraSpecularEffect, MOTION_FOR_GXD* tMotion, BOOL tCheckShadow, WORLD_FOR_GXD* tWorld, BOOL tCheckCalculateNormal);
};

class SOBJECT_FOR_GXD
{
public:
    BOOL mCheckValidState;
    int mSkinNum;
    SKIN_FOR_GXD* mSkin;

    SOBJECT_FOR_GXD( void );
    ~SOBJECT_FOR_GXD( void );


     void Init( void );
     void Free( void );

     BOOL CreateWithBlankSkin( int tSkinNum );
	 BOOL Save( char *tFileName );
     BOOL Load( char *tFileName, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData );
	 void CreateTexture( BOOL tCheckRemoveFileData );
	 void DeleteTexture( void );

     void Draw( int tDrawSort, float tFrame, float* tCoord, float* tAngle, float tPostTimeForEffect, TEXTURE_FOR_GXD* tTexture, BOOL tCheckDrawCameraSpecularEffect, MOTION_FOR_GXD* tMotion, float tRangeForCulling, BOOL tCheckShadow, /*WORLD_FOR_GXD*/ void* tWorld, BOOL tCheckCalculateNormal, float tScale[3], int tEffectSort );

     void DrawForSelect( int tSelectSkinIndex, float tFrame, float tCoord[3], float tAngle[3], MOTION_FOR_GXD *tMotion, float tRangeForCulling );

     void GetSkinCoord( int tSelectSkinIndex, float tFrame, float tCoord[3], float tAngle[3], MOTION_FOR_GXD *tMotion, float tSkinCoord[3], float tScale[3] );
     BOOL SetScale( float x, float y, float z );

	//--------//
	//SOBJECT2//
	//--------//
	// BOOL SaveToSOBJECT2( char *tFileName, int tLODStepNum );
	//--------//
	//--------//
	//--------//
    
};

class SOBJECT3_FOR_GXD
{
public:

    BOOL mCheckValidState;
    int mSkinNum;
    SKIN3_FOR_GXD* mSkin;

    SOBJECT3_FOR_GXD(void);
    ~SOBJECT3_FOR_GXD(void);

    void Init(void);
    void Free(void);

    BOOL Load(char* tFileName, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData);
    void Draw(int tDrawSort, float tFrame, float* tCoord, float* tAngle, float tPostTimeForEffect, TEXTURE_FOR_GXD* tTexture, BOOL tCheckDrawCameraSpecularEffect, MOTION_FOR_GXD* tMotion, float tRangeForCulling, BOOL tCheckShadow, /*WORLD_FOR_GXD*/ void* tWorld, BOOL tCheckCalculateNormal, float tScale[3], int tEffectSort);
};

typedef struct
{
    BOOL mCheckValidState;
    float mOneLifeTime;
    float mLocation[3];
    float mVelocity[3];
    float mWeight;
    float mSize;
    float mColor[4];
} PARTICLE_FOR_GXD;


class PSYSTEM_FOR_GXD
{
public:
    BOOL mCheckValidState;
    TEXTURE_FOR_GXD mTexture;
    MOTION_FOR_GXD mMotion;
    float mTotalLifeTime;
    float mFrameRatio;
    float mEmitRate;
    float mEmitSort;
    float mEmitRadius;
    float mEmitRange[3];
    float mOneLifeTime;
    float mMinRandomVelocity[3];
    float mMaxRandomVelocity[3];
    float mWeight;
    float mSize;
    float mMinColor[4];
    float mMaxColor[4];
    float mMainForce[3];
    float mMinRandomForce[3];
    float mMaxRandomForce[3];
    float mWeightDelta;
    float mSizeDelta;
    float mColorDelta[4];
    
	PSYSTEM_FOR_GXD( void );
   ~PSYSTEM_FOR_GXD( void );

	 void Init( void );
	 void Free( void );

	 BOOL Save( char *tFileName );
	 BOOL Save( HANDLE hFile );
	 BOOL Load( char *tFileName, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData );
	 BOOL Load( HANDLE hFile, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData );
	 void Adjust( void );
};

class POBJECT_FOR_GXD
{
public:
    BOOL mCheckValidState;
    PSYSTEM_FOR_GXD* mPSystem;
    float mTotalLifeTime;
    float mCoord[3];
    float mAngle[3];
    float mEmitParticleNum;
    int mMaxParticleNum;
    PARTICLE_FOR_GXD* mParticle;
    
	POBJECT_FOR_GXD( void );
   ~POBJECT_FOR_GXD( void );

	 void Init( void );
	 void Free( void );

	 void Set( PSYSTEM_FOR_GXD *tPSystem );
	 void Update( float tTime, float tCoord[3], float tAngle[3] );
	 void Draw( void );
};


typedef struct
{
    float mV[3];
    float mT[2];
} SKYBOXVERTEX_FOR_GXD;

typedef struct
{
    float mV[4];
    float mT[2];
} LENSFLAREVERTEX_FOR_GXD;


class SKY_FOR_GXD
{
public:
    BOOL mCheckValidState;
    TEXTURE_FOR_GXD mTextureForSkyBox[6];
    float mLensFlareShapeRatio;
    TEXTURE_FOR_GXD mTextureForLensFlare[10];
    float mPostFarPlane;
    //SKYBOXVERTEX_FOR_GXD mSkyBoxVertexBuffer[21];
    //LENSFLAREVERTEX_FOR_GXD mLensFlareVertexBuffer[4];
    //float unk[15];

    SKYBOXVERTEX_FOR_GXD mSkyBoxVertexBuffer[24];
    LENSFLAREVERTEX_FOR_GXD mLensFlareVertexBuffer[4];

    SKY_FOR_GXD( void );
   ~SKY_FOR_GXD( void );

	 void Init( void );
	 void Free( void );

	 BOOL Save( char *tFileName );
	 BOOL Load( char *tFileName, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData );
	 void DrawForSkyBox( void );
	 void DrawForLensFlare( WORLD_FOR_GXD *tWorld );
};



typedef struct
{
    WORLDVERTEX_FOR_GXD mVertex[3];
} WORLDVERTEXONLY_FOR_GXD;

typedef struct
{
    int mTextureIndex;
    int mVertexIndex[3];
    int mUVIndex[3];
} G3WTRIS_FOR_GXD;

typedef struct
{
    char mName[256];
    int mVertexNum;
    int mUVNum;
    int mTrisNum;
    float* mVertex;
    float* mUV;
    G3WTRIS_FOR_GXD* mTris;
} G3WMESH_FOR_GXD;

typedef struct
{
    int mIndex;
    float mCoord[3];
    float mAngle[3];
    float mFrame;
    float mPostTimeForEffect;
} MOBJECTINFO_FOR_GXD;

typedef struct
{
    int mIndex;
    float mCoord[3];
    float mAngle[3];
    POBJECT_FOR_GXD mParticle;
} POBJECTINFO_FOR_GXD;

const static DWORD WORLD_FVF = D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_TEX2;
class WORLD_FOR_GXD
{
public:    
    int mWaterWaveTextureSize;
    BOOL mCheckValidState;
    int mLoadSort;
    int mTextureNum;
    TEXTURE_FOR_GXD* mTexture;
    IDirect3DTexture9* mWaterWaveTexture;
    TEXTURE_FOR_GXD mShadowTexture;
    int mG3WMeshNum;
    G3WMESH_FOR_GXD* mG3WMesh;

    int mWorldTrisNum;
    WORLDTRIS_FOR_GXD* mWorldTris;

    int mMObjectNum;
    MOBJECT_FOR_GXD* mMObject;
    char* mMObjectFileName;
    int mMObjectInfoNum;
    MOBJECTINFO_FOR_GXD* mMObjectInfo;
    int mPSystemNum;
    PSYSTEM_FOR_GXD* mPSystem;
    char* mPSystemFileName;
    int mPObjectInfoNum;
    POBJECTINFO_FOR_GXD* mPObjectInfo;

    int mTotalQuadtreeNodeNum;
    int mMaxQuadtreeNodeLeafNum;
    QUADTREENODE_FOR_GXD* mQuadtree;
    int* mTextureTrisPostIndex;
    int mSaveDrawQuadtreeNodeNum;
    int* mSaveDrawQuadtreeNodeIndex;
    int* mSaveDrawWorldTrisFlag;

    LPDWORD m_dwpIndexNumOfTexture;
    WORLDVERTEXONLY_FOR_GXD* mVertexBuffer;
    CRITICAL_SECTION mLock;
    
	 void Init( void );
	 void Free( void );

     BOOL LoadWG( char* tFileName, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData );
     BOOL LoadWM( char* tFileName );
     BOOL LoadWO( char* tFileName, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData );

	 void FreeMObjectInfo( void );
     BOOL LoadWP( char* tFileName, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData );
	 void FreePObjectInfo( void );
    
     void Update( float tFrameRatio, float tTime );
    
     void StartDraw(int tDrawSort, BOOL tCheckDrawWaterEffect, float tWaterEffectValue,
         BOOL tCheckDrawCameraSpecularEffect, float tPostLimitCoord[3],
         float tPostLimitLength, float tPostLengthRatioForBlendValue);
     void ApplyWaterEffect(IDirect3DDevice9* device, float elapsedSeconds, float waterEffectValue);
	 void Draw( int tDrawSort, BOOL tCheckDrawWaterEffect, float tWaterEffectValue, BOOL tCheckDrawCameraSpecularEffect, float tPostLimitCoord[3], float tPostLimitLength, float tPostLengthRatioForBlendValue );
    
     void RecursionForDraw( int tParentNodeIndex );
	 void DrawWithWM( void );
	 void RecursionForDrawWithWM( int tParentNodeIndex );
	 BOOL MakeWaterWaveTexture( void );
	 BOOL MakeShadowTexture( char *tFileName );

     BOOL ScreenCoordToWorldCoord( int tX, int tY, int *tTrisIndex, float tCoord[3], BOOL tCheckTwoSide );
	 BOOL RecursionForScreenCoordToWorldCoord( int tParentNodeIndex, float tQ[3], float tV[3], int *tTrisIndex, float tCoord[3], BOOL tCheckTwoSide );
	 BOOL TestRayInWorld( float tSCoord[3], float tECoord[3], BOOL tCheckTwoSide );
	 BOOL RecursionForTestRayInWorld( int tParentNodeIndex, float tQ[3], float tV[3], BOOL tCheckTwoSide );
	 BOOL FindRayInWorld( float tSCoord[3], float tECoord[3], int *tTrisIndex, float tCoord[3], BOOL tCheckTwoSide );
	 BOOL RecursionForFindRayInWorld( int tParentNodeIndex, float tQ[3], float tV[3], int *tTrisIndex, float tCoord[3], BOOL tCheckTwoSide );
	 BOOL TestSegmentInWorld( float tSCoord[3], float tECoord[3], BOOL tCheckTwoSide );
	 BOOL RecursionForTestSegmentInWorld( int tParentNodeIndex, float tQ[3], float tV[3], BOOL tCheckTwoSide );
	 BOOL FindSegmentInWorld( float tSCoord[3], float tECoord[3], int *tTrisIndex, float tCoord[3], BOOL tCheckTwoSide );
	 BOOL RecursionForFindSegmentInWorld( int tParentNodeIndex, float tQ[3], float tV[3], int *tTrisIndex, float tCoord[3], BOOL tCheckTwoSide );

	 BOOL FindCameraInWorld( float tCameraLook[3], float tCameraEye[3], float tCameraRadius, float tCameraCoord[3] );
	 BOOL RecursionForFindCameraInWorld( int tParentNodeIndex, float tCameraLook[3], float tCameraEye[3], float tCameraRadius, float tCameraCoord[3] );
	 BOOL TestCameraInWorldMObject( float tCameraLook[3], float tCameraEye[3] );

	 BOOL GetYCoord( float x, float z, float *y, BOOL tCheckExistPostYCoord, float tPostYCoord, BOOL tCheckTwoSide, BOOL tCheckOnlyOne );
	 void Path( float tSCoord[3], float tECoord[3], float tSpeed, float tPostTime, float tResult[3] );
	 BOOL Move( float tSCoord[3], float tECoord[3], float tSpeed, float tPostTime, BOOL *tCheckArrival );
     BOOL Move2( float tSCoord[3], float tECoord[3], float tSpeed, float tPostTime, BOOL *tCheckArrival );
    
	 BOOL GetXCoordWithTris( int tTrisIndex, float y, float z, float *x );
	 BOOL GetYCoordWithTris( int tTrisIndex, float x, float z, float *y );
	 BOOL GetZCoordWithTris( int tTrisIndex, float x, float y, float *z );
	 BOOL CheckPointInTris( int tTrisIndex, float tPoint[3] );
	 BOOL CheckPointInTrisWithoutYCoord( int tTrisIndex, float tPoint[3] );
	 BOOL CheckPointInWorldWithoutYCoord( float tPoint[3] );
	 BOOL CheckRayInTris( int tTrisIndex, float tQ[3], float tV[3], float tCoord[3], BOOL tCheckTwoSide );
	 BOOL CheckSegmentInTris( int tTrisIndex, float tQ[3], float tV[3], float tCoord[3], BOOL tCheckTwoSide );
};

#define DEF_MINIMAP_VERSION											0x00000002
class MINIMAPIMG_FOR_GXD
{

public:

	BOOL mCheckValidState;
	IMAGE_FOR_GXD mMapImg;
	float mSclaeRate;
	float mCropSize[2][2];
	char mImgFileName[260];

	MINIMAPIMG_FOR_GXD();
	virtual ~MINIMAPIMG_FOR_GXD();

	 void Init( void );
	 bool Free( void );
	 bool Load( const char *tFileName );
	 bool Load( HANDLE hFile, const char *tFilePath, const char *tMainFileName );
	 bool Save( const char *tFileName );
	 bool Save( HANDLE hFile );
	 bool ChangeImg( char *tImgFilName );

};


class SOUNDDATA_FOR_GXD
{
public:
    DWORD mFileDataSize;
    BYTE* mFileData;
    BOOL mCheckValidState;
    int mLoadSort;
    int mDuplicateNum;
    IDirectSoundBuffer* mSoundData[10];

    SOUNDDATA_FOR_GXD( void );
    ~SOUNDDATA_FOR_GXD( void );

     void Init( void );
     void Free( void );
     BOOL LoadFromOGG( char *tFileName, int tLoadSort, int tDuplicateNum, BOOL tCheckRemoveFileData);
     BOOL SaveToOGG( char *tFileName );
     void Play( BOOL tCheckLoop, int tVolume, int tPan);
     void Stop( void );
     void ChangeVolumeAndPan( int tVolume, int tPan );
     BOOL IsPlaying( void );
};


typedef struct XXPLAN {
    float x, y, z, w;
} XXPLAN;


class GXD
{
public:
    static inline DWORD F2DW(FLOAT f) { return *((DWORD*)&f); }

    int mTextureOptionWidth;
    int mTextureOptionHeight;

    XXPLAN mXXPLAN[6];
    BOOL mCheckInitState;

    BOOL mCheckFullScreen;
    HINSTANCE mInstanceHandle;
    HWND mWindowHandle;
    int mScreenXSize;
    int mScreenYSize;
    float mFovY;
    float mNearPlane;
    float mFarPlane;
    BOOL mUseFog;
    D3DXFONT_DESC mFontInfo;
    int mMaxParticleNum;
    int unk1;

    LARGE_INTEGER mHighResolutionTicks;
    double mTicksForRange;
    double mTicksForTime1;
    double mTicksForTime2;

    IDirect3D9* mDirect3D;
    D3DCAPS9 mGraphicSupportInfo;
    D3DPRESENT_PARAMETERS mGraphicPresentParameters;
    IDirect3DDevice9* mGraphicDevice;
    ID3DXSprite* mGraphicSprite;
    ID3DXFont* mGraphicFont;
    PARTICLEVERTEX_FOR_GXD* mParticleVertexBuffer;

    ID3DXEffect* mEffect;
    IDirect3DTexture9* mFilterTexture[2];
    IDirect3DSurface9* mFilterSurface[2];

    //int mDRAW_POLYGON_NUM;

    D3DVIEWPORT9 mViewport;
    D3DXMATRIX mViewportMatrix;
    D3DXMATRIX mPerspectiveMatrix;
    D3DXVECTOR3 mCameraEye;
    D3DXVECTOR3 mCameraLook;
    D3DXVECTOR3 mCameraForward;
    D3DXMATRIX mViewMatrix;
    D3DXMATRIX mBillboardMatrixInfoForAll;
    D3DXVECTOR3 mBillboardVertexInfoForAll[2];
    D3DXMATRIX mBillboardMatrixInfoForY;
    D3DXVECTOR3 mBillboardVertexInfoForY[2];
    D3DXMATRIX mWorldMatrix;
    D3DMATERIAL9 mMaterial;
    D3DLIGHT9 mLight;
    BYTE mClearColor0;//clear color?
    BYTE mClearColor1;//clear color?
    BYTE mClearColor2;//clear color?
    D3DCOLOR mFogColor;
    D3DXVECTOR3 mLightDirectionForShadow;

    //------//
    //OPTION//
    //------//
    int mTextureOptionValue;
    int mSamplerOptionValue;
    int mNormalMapOptionValue;
  //  float mLODLengthInfo[2];
  //  int mFilterOptionValue;
  //  BOOL mCheckDepthBias;
  //  BOOL mCheckTwoSideStencilFunction;
      //------//
      //------//
      //------//

    float mFrustumPlane[6][4];

    BOOL mCheckValidFilter;
    D3DXHANDLE mHEffectFilter;
    D3DXHANDLE mHEffectSource;
    D3DXHANDLE mHEffectGrow;

    BOOL mCheckValidStateForSound;
    IDirectSound8* mDirectSound;
    IDirectSoundBuffer* mSoundPrimaryBuffer;
    char mSoundOutBufferForPCM[4096];
    IDirectInput8A* mDirectInput;
    IDirectInputDevice8A* mKeyboard;
    BYTE mKeyboardImmediateData[256];
    DWORD mKeyboardBufferedDataNum;
    DIDEVICEOBJECTDATA mKeyboardBufferedData[32];
    //  CAtmosphere m_Atmosphere;
    //  CRenderStateMgr m_RenderStateMgr;
    //  CTextureStageStateMgr m_TextureStateMgr;
    HINSTANCE mCompressLibrary;
    FCompressBound mFCompressBound;
    FCompress mFCompress;
    FUncompress mFUncompress;
    //  BOOL m_bUseMultiDraw;
    //  DRAWSHADOWVERTEX_FOR_GXD mSaveShadowVertexBuffer[10000];
    //  int mDrawShadowTrisInfo[10000];
    //  int mDrawShadowVertexNum;
    //  IDirect3DVertexBuffer9 *mDrawShadowVertexBuffer;
    //  IDirect3DVertexDeclaration9 *mDECLForSKIN2;
    //  IDirect3DVertexDeclaration9 *mDECLForSKIN2SHADOW;
    //
    //	DWORD m_dwEngineStartTime;
    //	IDirect3DSurface9 *m_pOriginalSurface;
    //	IDirect3DTexture9 *m_pRenderTargetTexture; 
    //	IDirect3DSurface9 *m_pRenderTargetSurface;
    //	IDirect3DSurface9 *m_pOriginalDepthStencilSurface;
    //	IDirect3DSurface9 *m_pRenderTargetDepthStencilSurface;
    DWORD* unkC;
    //DWORD aa[32];
    //DWORD bb[10000];

public:
    
    GXD( void );
    ~GXD( void );

      void InitForSound( void );

      BOOL LoadGXDFunction( int* tRESULT );
      BOOL PreInit(BOOL tCheckFullScreen, HINSTANCE tInstanceHandle, HWND tWindowHandle, int tScreenXSize, int tScreenYSize, float tNearPlane, float tFarPlane, BOOL tUseFog, D3DXFONT_DESC* tFontInfo, int* tRESULT);
      BOOL PostInit(BOOL tCheckFullScreen, HINSTANCE tInstanceHandle, HWND tWindowHandle, int tScreenXSize, int tScreenYSize, float tNearPlane, float tFarPlane, BOOL tUseFog, D3DXFONT_DESC* tFontInfo, int* tRESULT);

      BOOL Init( BOOL tCheckFullScreen, HINSTANCE tInstanceHandle, HWND tWindowHandle, int tScreenXSize, int tScreenYSize, float tNearPlane, float tFarPlane, BOOL tUseFog, D3DXFONT_DESC* tFontInfo, int* tRESULT);
      void Free( void );


      void SetPresentMaterial( D3DXCOLOR a2 );
      void SetPresentMaterialForSpecular( float tSpecluarEMV[4], float tSpecluarEMP);
      void ChangeLight( D3DXVECTOR3 a2, D3DXCOLOR a3, D3DXCOLOR a4 );
      void OffAmbientLight();
      void SetCameraSpecularEffect(float a2, float a3);
      void OffCameraSpecularEffect();
      BYTE GetShadowIntensityValueForWorld();
      BYTE GetShadowIntensityValueForObject();
      void ChangeFogEffect(BYTE* a2, float a3);
      void ChangeTextureFilter( DWORD tTextureOptionValue, DWORD tSamplerOptionValue, DWORD tNormalMapOptionValue );
      void ChangeFilterTextureSize( UINT Width, UINT Height );

	  float GetRandomNumber( float tMinValue, float tMaxValue );

	  float GetTotalElapsedSeconds( void );
	  void ResetTotalElapsedSeconds( void );
	  float GetTotalElapsedSecondsFromMMT( void );

      void ChangeViewLength( float a2, float a3 );
	  BOOL SetCameraPosition( float tCameraEyeX, float tCameraEyeY, float tCameraEyeZ, float tCameraLookX, float tCameraLookY, float tCameraLookZ );
	  BOOL SetCameraPosition( D3DXVECTOR3* tCameraEye, D3DXVECTOR3* tCameraLook );
	  void ChangeCameraForHorizon( float tRA );
	  void ChangeCameraForVertical( float tRA );
	  void ChangeCameraForForward( float tFD );

      void SetDefaultMaterial( void );

      void SetAmbientLight( int tAmbientSort, D3DXCOLOR tAmbientValue );
      void SetAmbientLight( int tAmbientSort, float r, float g, float b, float a );

      BOOL ReadyForDrawing( int *tResult );
 
      void BeginForDrawing( SKY_FOR_GXD* tSky );
      void EndForDrawing();
 
      void BeginForShadow();
      void EndForShadow();

      void BeginForPOBJECT();
      void EndForPOBJECT();

      void BeginFor2D();
      void EndFor2D();

      void ProcessForFilter( IDirect3DSurface9* a2, IDirect3DSurface9* a3, IDirect3DSurface9* a4 );

      BOOL WorldCoordToScreenCoord( float tCoord[3], int *tX, int *tY );

	  int GetStringLength( char *tString );
	  void DrawString( char *tString, int tX, int tY, D3DCOLOR tColor, int tOutLineSort );

	  void SaveScreenToBMP( char *tFileName );
	  void SaveScreenToJPG( char *tFileName );

	  void CalculateFrustum( void );
	  BOOL CheckPointInFrustum( float tPoint[3] );
	  BOOL CheckPointInFrustumWithoutFarPlane( float tPoint[3] );
	  BOOL CheckSphereInFrustum( float tCenter[3], float tRadius );
	  BOOL CheckSphereInFrustumForWorld( float tCenter[3], float tRadius );
	  BOOL CheckBoxInFrustum( float tBoxMin[3], float tBoxMax[3] );

      void TrisProjection( float rkD[3], float akV[3][3], float *rfMin, float *rfMax );
      void BoxProjection( float rkAxis[3], float rkOrigin[3], float akAxis[3][3], float afExtent[3], float *rfMin, float *rfMax );

      BOOL CheckCollisionForRayBox( float tQ[3], float tV[3], float tBoxMin[3], float tBoxMax[3] );
	  BOOL CheckCollisionForSegmentBox( float tQ[3], float tV[3], float tBoxMin[3], float tBoxMax[3] );
	  BOOL CheckCollisionForWorldTrisBox( WORLDTRIS_FOR_GXD *tWorldTris, float tBoxMin[3], float tBoxMax[3] );
	  BOOL CheckCollisionForBoxBox( float tBoxMin01[3], float tBoxMax01[3], float tBoxMin02[3], float tBoxMax02[3] );
	  BOOL CheckCollisionForMouseBox( int tX, int tY, float tBoxMin[3], float tBoxMax[3] );
	  BOOL CheckCollisionForRayMS( float tQ[3], float tV[3], MESHSIZE_FOR_GXD *tMeshSize );
	  BOOL CheckCollisionForSegmentMS( float tQ[3], float tV[3], MESHSIZE_FOR_GXD *tMeshSize );
	  BOOL CheckCollisionForWorldTrisMS( WORLDTRIS_FOR_GXD *tWorldTris, MESHSIZE_FOR_GXD *tMeshSize );
	  BOOL CheckCollisionForMSMS( MESHSIZE_FOR_GXD *tMeshSize01, MESHSIZE_FOR_GXD *tMeshSize02 );
	  BOOL CheckCollisionForMouseMS( int tX, int tY, MESHSIZE_FOR_GXD *tMeshSize );
	  BOOL CheckCollisionForSphereSphere( float tCenter01[3], float tRadius01, float tCenter02[3], float tRadius02 );
 
      BOOL GetCompressSize( DWORD tOriginalSize, BYTE* tOriginal, DWORD* tCompressSize );
      BOOL Compress( DWORD tOriginalSize, BYTE* tOriginal, DWORD tCompressSize, BYTE* tCompress );
      BOOL Decompress( DWORD tCompressSize, BYTE* tCompress, DWORD tOriginalSize, BYTE* tOriginal );

      void UpdateForInputSystem( BOOL tApplicationActive );

      bool CreateTextureForRenderTarget( UINT width, UINT height, D3DFORMAT format );
	  void DestroyTextureForRenderTarget( void );

	  bool SetRenderTarget( void );
	  bool SetDepthStencilSurface( void );

	  IDirect3DTexture9 *  GetRenderTargetTexturePtr( void );
	  IDirect3DSurface9 *  GetRenderTargetSurfacePtr( void );

	  bool RestoreRenderTarget( void );
	  bool RestoreDepthStencilSurface( void );

      void SetBrightness(int tSort, D3DLIGHT9* light);
      void SetLight(D3DLIGHT9* light);


      void SetShader(int tSort);
      void SetDefaultLight();
      void SetMaterial(CONST D3DMATERIAL9* pMaterial);
      void SetTransform(D3DTRANSFORMSTATETYPE State, CONST D3DMATRIX* pMatrix);
      void SetRenderState(D3DRENDERSTATETYPE State, DWORD Value);
      void SetRenderState(DWORD State, DWORD Value);
      void SetTexture(DWORD State, IDirect3DBaseTexture9* pTexture);
      void SetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD Value);
      void SetTextureStageState(DWORD Stage, DWORD Type, DWORD Value);
      void DrawPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount, CONST void* pVertexStreamZeroData, UINT VertexStreamZeroStride);
      void DrawPrimitiveUP(DWORD PrimitiveType, UINT PrimitiveCount, CONST void* pVertexStreamZeroData, UINT VertexStreamZeroStride);
      void DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT MinVertexIndex, UINT NumVertices, UINT PrimitiveCount, CONST void* pIndexData, D3DFORMAT IndexDataFormat, CONST void* pVertexStreamZeroData, UINT VertexStreamZeroStride);
      void DrawIndexedPrimitiveUP(DWORD PrimitiveType, UINT MinVertexIndex, UINT NumVertices, UINT PrimitiveCount, CONST void* pIndexData, DWORD IndexDataFormat, CONST void* pVertexStreamZeroData, UINT VertexStreamZeroStride);

};


extern GXD* mGXD;
