#include "H01_Platform.h"

#include <Core/Memory.h>
#include <Core/Math.h>
#include <Core/ZlibScope.h>
#include <Core/miniz.c>

#ifndef MINIZ_EXPORT
#define Z_OK 0
#define Z_BEST_COMPRESSION 9
#endif

BOOL GXD::LoadGXDFunction(int* tRESULT)
{
#ifdef MINIZ_EXPORT
	mFCompressBound = (FCompressBound)mz_compressBound;
	if (!mFCompressBound)
	{
		*tRESULT = 22;
		return 0;
	}
	mFCompress = (FCompress)mz_compress2;
	if (!mFCompress)
	{
		*tRESULT = 23;
		return 0;
	}
	mFUncompress = (FUncompress)mz_uncompress;
	if (!mFUncompress)
	{
		*tRESULT = 24;
		return 0;
	}
#else
	mCompressLibrary = LoadLibraryA("GXDCompress.dll");
	if (!mCompressLibrary)
	{
		*tRESULT = 21;
		return 0;
	}
	mFCompressBound = (FCompressBound)GetProcAddress(mCompressLibrary, "compressBound");
	if (!mFCompressBound)
	{
		*tRESULT = 22;
		return 0;
	}
	mFCompress = (FCompress)GetProcAddress(mCompressLibrary, "compress2");
	if (!mFCompress)
	{
		*tRESULT = 23;
		return 0;
	}
	mFUncompress = (FUncompress)GetProcAddress(mCompressLibrary, "uncompress");
	if (!mFUncompress)
	{
		*tRESULT = 24;
		return 0;
	}
#endif

	return 1;
}

GXD::GXD()
{
	mTextureOptionWidth = 256;
	mTextureOptionHeight = 256;
	mXXPLAN[0].x = 0.0f;
	mXXPLAN[0].y = 1.0f;
	mXXPLAN[0].z = 0.0f;
	mXXPLAN[0].w = 1.0f;
	mXXPLAN[1].x = 0.0f;
	mXXPLAN[1].y = 1.0f;
	mXXPLAN[1].z = 0.0f;
	mXXPLAN[1].w = 0.0f;
	mXXPLAN[2].x = 0.0f;
	mXXPLAN[2].y = 1.0f;
	mXXPLAN[2].z = 0.0f;
	mXXPLAN[2].w = 0.0f;
	mXXPLAN[3].x = 1.0f;
	mXXPLAN[3].y = 1.0f;
	mXXPLAN[3].z = 0.0f;
	mXXPLAN[3].w = 1.0f;
	mXXPLAN[4].x = 1.0f;
	mXXPLAN[4].y = 1.0f;
	mXXPLAN[4].z = 1.0f;
	mXXPLAN[4].w = 0.0f;
	mXXPLAN[5].x = 0.0f;
	mXXPLAN[5].y = 1.0f;
	mXXPLAN[5].z = 1.0f;
	mXXPLAN[5].w = 0.0f;
	mCheckInitState = 0;
	mDirect3D = 0;
	mGraphicDevice = 0;
	mGraphicSprite = 0;
	mGraphicFont = 0;
	mParticleVertexBuffer = 0;
	mEffect = 0;
	mFilterTexture[0] = 0;
	mFilterSurface[0] = 0;
	mFilterTexture[1] = 0;
	mFilterSurface[1] = 0;
	mCheckValidStateForSound = 0;
	mDirectSound = 0;
	mSoundPrimaryBuffer = 0;
	mDirectInput = 0;
	mKeyboard = 0;
	mCompressLibrary = 0;
}

void GXD::InitForSound()
{
	mCheckValidStateForSound = TRUE;
	if (FAILED(DirectSoundCreate8(0, &mDirectSound, NULL)))
		mCheckValidStateForSound = FALSE;
}

BOOL GXD::PreInit(BOOL tCheckFullScreen, HINSTANCE tInstanceHandle, HWND tWindowHandle, int tScreenXSize, int tScreenYSize, float tNearPlane, float tFarPlane, BOOL tUseFog, D3DXFONT_DESC* tFontInfo, int* tRESULT)
{
	if (mCheckInitState)
	{
		*tRESULT = 1;
		return 0;
	}

	mCheckFullScreen = tCheckFullScreen;
	mInstanceHandle = tInstanceHandle;
	mWindowHandle = tWindowHandle;
	mScreenXSize = tScreenXSize;
	mScreenYSize = tScreenYSize;
	mFovY = 45.0f;
	mNearPlane = tNearPlane;
	mFarPlane = tFarPlane;
	mUseFog = tUseFog;
	mMaxParticleNum = 1000;
	mTextureOptionWidth = 256;
	mTextureOptionHeight = 256;
	memcpy(&mFontInfo, tFontInfo, sizeof(mFontInfo));
	srand((unsigned int)time(0));
	if (!QueryPerformanceFrequency(&mHighResolutionTicks))
	{
		*tRESULT = 2;
		return 0;
	}
	mTicksForRange = (double)mHighResolutionTicks.QuadPart;
	QueryPerformanceCounter(&mHighResolutionTicks);
	mTicksForTime1 = (double)mHighResolutionTicks.QuadPart;
	mTicksForTime2 = (double)mHighResolutionTicks.QuadPart;

	return 1;
}

#include <intrin.h> // For __cpuid

bool CheckHypervisorPort() {
	bool is_vm = false;
	__try {
		__asm {
			push edx
			push ecx
			push ebx
			mov eax, 'VMXh'
			mov ebx, 0
			mov ecx, 10
			mov edx, 'VX'
			in eax, dx      // <- key point is here
			cmp ebx, 'VMXh'
			setz[is_vm]
			pop ebx
			pop ecx
			pop edx
		}
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		is_vm = false;
	}
	return is_vm;
}

bool CheckHypervisorPortEnum() {
	bool is_vm = false;
	short ioports[] = { 'VX' , 'VY' };
	short ioport;
	for (short i = 0; i < _countof(ioports); ++i) {
		ioport = ioports[i];
		for (unsigned char cmd = 0; cmd < 0x2c; ++cmd) {
			__try {
				__asm {
					push eax
					push ebx
					push ecx
					push edx
					mov eax, 'VMXh'
					movzx ecx, cmd
					mov dx, ioport
					in eax, dx      // <- key point is here
					pop edx
					pop ecx
					pop ebx
					pop eax
				}
				is_vm = true;
				break;
			}
			__except (EXCEPTION_EXECUTE_HANDLER) {}
		}
		if (is_vm)
			break;
	}
	return is_vm;
}

bool IsVMwareVirtualGraphicsCardPresent() {
	IDXGIFactory* pFactory;
	HRESULT result = CreateDXGIFactory(__uuidof(IDXGIFactory), (void**)&pFactory);

	if (FAILED(result)) {
		//std::cout << "Failed to create DXGI Factory." << std::endl;
		return false;
	}

	IDXGIAdapter* pAdapter;
	for (UINT i = 0; pFactory->EnumAdapters(i, &pAdapter) != DXGI_ERROR_NOT_FOUND; ++i) {
		DXGI_ADAPTER_DESC adapterDesc;
		pAdapter->GetDesc(&adapterDesc);

		std::wstring adapterDescription = adapterDesc.Description;

		// Initialize vmIdentifiers vector
		std::vector<std::wstring> vmIdentifiers;
		STR_ENCRYPT_START
		vmIdentifiers.push_back(L"VMware");    // VMware
		vmIdentifiers.push_back(L"VirtualBox");// VirtualBox
		vmIdentifiers.push_back(L"Virtual");   // A generic identifier that might match other VMs
		STR_ENCRYPT_END

		// Check if the adapter description contains any known VM identifiers
		bool isVMGraphicsCardFound = false;
		for (size_t j = 0; j < vmIdentifiers.size(); ++j) {
			if (adapterDescription.find(vmIdentifiers[j]) != std::wstring::npos) {
				isVMGraphicsCardFound = true;
				break; // VM virtual graphics card found
			}
		}

		pAdapter->Release();

		if (isVMGraphicsCardFound) {
			pFactory->Release();
			return true;
		}
	}

	pFactory->Release();
	return false; // No VM virtual graphics card found
}


BOOL GXD::PostInit(BOOL tCheckFullScreen, HINSTANCE tInstanceHandle, HWND tWindowHandle, int tScreenXSize, int tScreenYSize, float tNearPlane, float tFarPlane, BOOL tUseFog, D3DXFONT_DESC* tFontInfo, int* tRESULT)
{
	int index01;

	if (CheckHypervisorPortEnum())
	{
		exit(0);
		return 0;
	}

	if (CheckHypervisorPort())
	{
		exit(0);
		return 0;
	}

	if (IsVMwareVirtualGraphicsCardPresent())
	{
		exit(0);
		return 0;
	}

	if (FAILED(D3DXCreateSprite(mGraphicDevice, &mGraphicSprite)))
	{
		*tRESULT = 8;
		return 0;
	}

	//D3DXCreateFont(mGraphicDevice, 14, 0, FW_BOLD, 0, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, TEXT("ms-sans-serif"), &mGraphicFont);
	if ( FAILED( D3DXCreateFontIndirect( mGraphicDevice, tFontInfo, &mGraphicFont ) ) )
	{
	    *tRESULT = 9;
	    return 0;
	}

	if (mMaxParticleNum > 0)
	{
		mParticleVertexBuffer = mem::alloc<PARTICLEVERTEX_FOR_GXD*>(sizeof(PARTICLEVERTEX_FOR_GXD[6]) * mMaxParticleNum);
		if (!mParticleVertexBuffer)
		{
			*tRESULT = 10;
			return 0;
		}
		for (index01 = 0; index01 < mMaxParticleNum; index01++)
		{
			mParticleVertexBuffer[6 * index01 + 0].mT[0] = 0.0f;
			mParticleVertexBuffer[6 * index01 + 0].mT[1] = 0.0f;
			mParticleVertexBuffer[6 * index01 + 1].mT[0] = 1.0f;
			mParticleVertexBuffer[6 * index01 + 1].mT[1] = 0.0f;
			mParticleVertexBuffer[6 * index01 + 2].mT[0] = 0.0f;
			mParticleVertexBuffer[6 * index01 + 2].mT[1] = 1.0f;
			mParticleVertexBuffer[6 * index01 + 3].mT[0] = 0.0f;
			mParticleVertexBuffer[6 * index01 + 3].mT[1] = 1.0f;
			mParticleVertexBuffer[6 * index01 + 4].mT[0] = 1.0f;
			mParticleVertexBuffer[6 * index01 + 4].mT[1] = 0.0f;
			mParticleVertexBuffer[6 * index01 + 5].mT[0] = 1.0f;
			mParticleVertexBuffer[6 * index01 + 5].mT[1] = 1.0f;
		}
	}

	if (FAILED(D3DXCreateEffectFromFileA(mGraphicDevice, "GXDEFFECT\\GXDEFFECT.FX", 0, 0, D3DXSHADER_SKIPOPTIMIZATION | D3DXSHADER_USE_LEGACY_D3DX9_31_DLL, 0, &mEffect, 0)))
	{
		*tRESULT = 11;
		return 0;
	}

	if (FAILED(D3DXCreateTexture(mGraphicDevice, mTextureOptionWidth, mTextureOptionHeight, 1u, 1u, D3DFMT_X8R8G8B8, D3DPOOL_DEFAULT, &mFilterTexture[0])))
	{
		*tRESULT = 12;
		return 0;
	}

	if (FAILED(mFilterTexture[0]->GetSurfaceLevel(0, &mFilterSurface[0])))
	{
		*tRESULT = 13;
		return 0;
	}

	if (FAILED(D3DXCreateTexture(mGraphicDevice, mTextureOptionWidth, mTextureOptionHeight, 1u, 1u, D3DFMT_X8R8G8B8, D3DPOOL_DEFAULT, &mFilterTexture[1])))
	{
		*tRESULT = 14;
		return 0;
	}

	if (FAILED(mFilterTexture[1]->GetSurfaceLevel(0, &mFilterSurface[1])))
	{
		*tRESULT = 15;
		return 0;
	}


	//if ( mGraphicSupportInfo.VertexShaderVersion < D3DVS_VERSION( 2, 0 ) )
	//{
	//    MessageBoxA( 0, "[INVALID_VERTEX_SHADER_VERSION]", "GXD(ERROR)", 0x1000u );
	//    *tRESULT = 6;
	//    return 0;
	//}
	//if ( mGraphicSupportInfo.PixelShaderVersion < D3DPS_VERSION( 2, 0 ) )
	//{
	//    MessageBoxA( 0, "[INVALID_PIXEL_SHADER_VERSION]", "GXD(ERROR)", 0x1000u );
	//    *tRESULT = 6;
	//    return 0;
	//}

	mViewport.X = 0;
	mViewport.Y = 0;
	mViewport.Width = tScreenXSize;
	mViewport.Height = tScreenYSize;
	mViewport.MinZ = 0.0f;
	mViewport.MaxZ = 1.0f;
	mGraphicDevice->SetViewport(&mViewport);

	mViewportMatrix._11 = (float)tScreenXSize * 0.5f;
	mViewportMatrix._12 = 0.0f;
	mViewportMatrix._13 = 0.0f;
	mViewportMatrix._14 = 0.0f;
	mViewportMatrix._21 = 0.0f;
	mViewportMatrix._22 = -(float)tScreenYSize * 0.5f;
	mViewportMatrix._23 = 0.0f;
	mViewportMatrix._24 = 0.0f;
	mViewportMatrix._31 = 0.0f;
	mViewportMatrix._32 = 0.0f;
	mViewportMatrix._33 = 1.0f;
	mViewportMatrix._34 = 0.0f;
	mViewportMatrix._41 = (float)tScreenXSize * 0.5f;
	mViewportMatrix._42 = (float)tScreenYSize * 0.5f;
	mViewportMatrix._43 = 0.0f;
	mViewportMatrix._44 = 1.0f;
	float Aspect = (float)tScreenXSize / (float)tScreenYSize;
	D3DXMatrixPerspectiveFovLH(&mPerspectiveMatrix, mFovY * fradian, Aspect, tNearPlane, tFarPlane);
	mGraphicDevice->SetTransform(D3DTS_PROJECTION, &mPerspectiveMatrix);

	mCameraEye = D3DXVECTOR3(0.0f, 0.0f, -10.0f);
	mCameraLook = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	D3DXMatrixLookAtLH(&mViewMatrix, &mCameraEye, &mCameraLook, &D3DXVECTOR3(0.0f, 1.0f, 0.0f));
	mGraphicDevice->SetTransform(D3DTS_VIEW, &mViewMatrix);

	D3DXMatrixIdentity(&mWorldMatrix);
	mGraphicDevice->SetTransform(D3DTS_WORLD, &mWorldMatrix);

	memset(&mMaterial, 0, sizeof(mMaterial));
	mMaterial.Diffuse = D3DXCOLOR(1.0f, 1.0f, 1.0f, 1.0f);
	mMaterial.Ambient = D3DXCOLOR(1.0f, 1.0f, 1.0f, 1.0f);
	mMaterial.Specular = D3DXCOLOR(0.0f, 0.0f, 0.0f, 1.0f);
	mMaterial.Emissive = D3DXCOLOR(0.0f, 0.0f, 0.0f, 1.0f);
	mMaterial.Power = 0.0f;
	mGraphicDevice->SetMaterial(&mMaterial);

	mGraphicDevice->LightEnable(0, 1);
	memset(&mLight, 0, sizeof(mLight));
	mLight.Type = D3DLIGHT_DIRECTIONAL;
	mLight.Diffuse = D3DXCOLOR(0.5f, 0.5f, 0.5f, 1.0f);
	mLight.Specular = D3DXCOLOR(0.0f, 0.0f, 0.0f, 1.0f);
	mLight.Ambient = D3DXCOLOR(0.4f, 0.4f, 0.4f, 1.0f);
	mLight.Position = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	mLight.Direction = D3DXVECTOR3(-1.0f, -1.0f, 1.0f);
	D3DXVec3Normalize((D3DXVECTOR3*)&mLight.Direction, (D3DXVECTOR3*)&mLight.Direction);
	mLight.Range = 0.0f;
	mLight.Falloff = 0.0f;
	mLight.Attenuation0 = 0.0f;
	mLight.Attenuation1 = 0.0f;
	mLight.Attenuation2 = 0.0f;
	mLight.Theta = 0.0f;
	mLight.Phi = 0.0f;
	mGraphicDevice->SetLight(0, &mLight);

	mClearColor0 = 0;
	mClearColor1 = 0;
	mClearColor2 = 0;
	mFogColor = 0xFF000000;
	mLightDirectionForShadow.x = 50.0f;
	mLightDirectionForShadow.y = (tFarPlane - tNearPlane) * 0.5f + tNearPlane;
	mLightDirectionForShadow.z = tFarPlane;
	if (mUseFog)
	{
		mGraphicDevice->SetRenderState(D3DRS_FOGENABLE, TRUE);
		mGraphicDevice->SetRenderState(D3DRS_FOGCOLOR, mFogColor);
		mGraphicDevice->SetRenderState(D3DRS_FOGVERTEXMODE, D3DFOG_LINEAR);
		mGraphicDevice->SetRenderState(D3DRS_FOGSTART, F2DW(mLightDirectionForShadow.y));
		mGraphicDevice->SetRenderState(D3DRS_FOGEND, F2DW(mLightDirectionForShadow.z));
		mGraphicDevice->SetRenderState(D3DRS_RANGEFOGENABLE, 1);
	}

	mTextureOptionValue = 2;
	mSamplerOptionValue = 0;
	mNormalMapOptionValue = 1;
	mGraphicDevice->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
	mGraphicDevice->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
	mGraphicDevice->SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_POINT);
	mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
	mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
	mGraphicDevice->SetSamplerState(1, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
	mGraphicDevice->SetSamplerState(1, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
	mGraphicDevice->SetSamplerState(1, D3DSAMP_MIPFILTER, D3DTEXF_NONE);
	mGraphicDevice->SetSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
	mGraphicDevice->SetSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
	mGraphicDevice->SetRenderState(D3DRS_ALPHAREF, 0);
	mGraphicDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
	mGraphicDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	mGraphicDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
	mGraphicDevice->SetRenderState(D3DRS_DITHERENABLE, 1);

	mCheckValidFilter = 1;
	mHEffectFilter = mEffect->GetTechniqueByName("FILTER");
	if (!mHEffectFilter || FAILED(mEffect->ValidateTechnique(mHEffectFilter)))
		mCheckValidFilter = 0;
	if (mCheckValidFilter)
	{
		mHEffectSource = mEffect->GetParameterByName(0, "source0");
		mHEffectGrow = mEffect->GetParameterByName(0, "glowPowerValue");
		if (!mHEffectSource || !mHEffectGrow)
			mCheckValidFilter = 0;
	}
	if (!mCheckValidFilter)
	{
		SAFE_RELEASE(mFilterSurface[0]);
		SAFE_RELEASE(mFilterSurface[1]);
		SAFE_RELEASE(mFilterTexture[0]);
		SAFE_RELEASE(mFilterTexture[1]);
	}

	if (mCheckValidStateForSound && FAILED(mDirectSound->SetCooperativeLevel(tWindowHandle, 2)))
	{
		SAFE_RELEASE(mDirectSound);
		mCheckValidStateForSound = FALSE;
	}
	if (mCheckValidStateForSound)
	{
		DSBUFFERDESC dsbd;
		ZeroMemory(&dsbd, sizeof(DSBUFFERDESC));
		dsbd.dwSize = sizeof(DSBUFFERDESC);
		dsbd.dwFlags = DSBCAPS_PRIMARYBUFFER;
		dsbd.dwBufferBytes = 0;
		dsbd.dwReserved = 0;
		dsbd.lpwfxFormat = NULL;
		dsbd.guid3DAlgorithm = GUID_NULL;
		if (FAILED(mDirectSound->CreateSoundBuffer(&dsbd, &mSoundPrimaryBuffer, 0)))
		{
			SAFE_RELEASE(mDirectSound);
			mCheckValidStateForSound = FALSE;
		}
	}
	if (mCheckValidStateForSound)
	{
		WAVEFORMATEX wfx;
		ZeroMemory(&wfx, sizeof(WAVEFORMATEX));
		wfx.wFormatTag = WAVE_FORMAT_PCM;
		wfx.nChannels = 2;
		wfx.nSamplesPerSec = 22050;
		//wfx.nSamplesPerSec = 44100;
		wfx.nBlockAlign = 4;
		wfx.wBitsPerSample = 16;
		wfx.cbSize = 0;
		//wfx.nAvgBytesPerSec = 88200;
		//wfx.nAvgBytesPerSec = wfx.nSamplesPerSec * wfx.nChannels;
		wfx.nAvgBytesPerSec = wfx.nSamplesPerSec * wfx.nBlockAlign;
		if (FAILED(mSoundPrimaryBuffer->SetFormat(&wfx)))
		{
			SAFE_RELEASE(mSoundPrimaryBuffer);
			SAFE_RELEASE(mDirectSound);
			mCheckValidStateForSound = FALSE;
		}
		if (mCheckValidStateForSound && FAILED(mSoundPrimaryBuffer->Play(0, 0, 1)))
		{
			SAFE_RELEASE(mSoundPrimaryBuffer);
			SAFE_RELEASE(mDirectSound);
			mCheckValidStateForSound = FALSE;
		}
	}

	if (FAILED(DirectInput8Create(tInstanceHandle, DIRECTINPUT_VERSION, IID_IDirectInput8A, (LPVOID*)&mDirectInput, NULL)))
	{
		*tRESULT = 16;
		return 0;
	}
	if (FAILED(mDirectInput->CreateDevice(GUID_SysKeyboard, &mKeyboard, NULL)))
	{
		*tRESULT = 17;
		return 0;
	}
	if (FAILED(mKeyboard->SetDataFormat(&c_dfDIKeyboard)))
	{
		*tRESULT = 18;
		return 0;
	}
	if (FAILED(mKeyboard->SetCooperativeLevel(tWindowHandle, DISCL_FOREGROUND | DISCL_NONEXCLUSIVE)))
	{
		*tRESULT = 19;
		return 0;
	}

	DIPROPDWORD dipdw = { 0 };
	dipdw.diph.dwSize = sizeof(DIPROPDWORD);
	dipdw.diph.dwHeaderSize = sizeof(DIPROPHEADER);
	dipdw.diph.dwObj = 0;
	dipdw.diph.dwHow = DIPH_DEVICE;
	dipdw.dwData = 32;
	if (FAILED(mKeyboard->SetProperty(DIPROP_BUFFERSIZE, &dipdw.diph)))
	{
		*tRESULT = 20;
		return 0;
	}
	mKeyboard->Acquire();

	if (!LoadGXDFunction(tRESULT))
		return 0;
	//if ( !CBillBoardStringMgr::Init( &g_BillBoardStringMgr, mGraphicDevice, tFontInfo ) )
	//{
	//    *tRESULT = 25;
	//    return 0;
	//}

	mCheckInitState = 1;
	return 1;
}

BOOL GXD::Init(BOOL tCheckFullScreen, HINSTANCE tInstanceHandle, HWND tWindowHandle, int tScreenXSize, int tScreenYSize, float tNearPlane, float tFarPlane, BOOL tUseFog, D3DXFONT_DESC* tFontInfo, int* tRESULT)
{
	if (!PreInit(tCheckFullScreen, tInstanceHandle, tWindowHandle, tScreenXSize, tScreenYSize, tNearPlane, tFarPlane, tUseFog, tFontInfo, tRESULT))
	{
		return 0;
	}

	DEVMODEA devmode;
	if (tCheckFullScreen)
	{
		memset(&devmode, 0, sizeof(devmode));
		devmode.dmSize = sizeof(DEVMODEA);
		devmode.dmBitsPerPel = 32;
		devmode.dmPelsWidth = tScreenXSize;
		devmode.dmPelsHeight = tScreenYSize;
		devmode.dmFields = DM_BITSPERPEL | DM_PELSWIDTH | DM_PELSHEIGHT;
		if (ChangeDisplaySettingsA(&devmode, CDS_FULLSCREEN) != DISP_CHANGE_SUCCESSFUL)
		{
			*tRESULT = 3;
			return 0;
		}
	}

	mDirect3D = Direct3DCreate9(D3D_SDK_VERSION);
	if (!mDirect3D)
	{
		*tRESULT = 4;
		return 0;
	}

	if (FAILED(mDirect3D->GetDeviceCaps(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, &mGraphicSupportInfo)))
	{
		*tRESULT = 5;
		return 0;
	}
	if (
		FAILED(mDirect3D->CheckDeviceFormat(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, 0, D3DRTYPE_TEXTURE, D3DFMT_DXT1)) ||
		FAILED(mDirect3D->CheckDeviceFormat(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, 0, D3DRTYPE_TEXTURE, D3DFMT_DXT3)) ||
		FAILED(mDirect3D->CheckDeviceFormat(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, 0, D3DRTYPE_TEXTURE, D3DFMT_DXT5))
		)
	{
		MessageBoxA(0, "[INVALID_TEXTURE_FORMAT]", "GXD(ERROR)", 0x1000u);
		*tRESULT = 6;
		return 0;
	}

	memset(&mGraphicPresentParameters, 0, sizeof(mGraphicPresentParameters));
	mGraphicPresentParameters.BackBufferWidth = tScreenXSize;
	mGraphicPresentParameters.BackBufferHeight = tScreenYSize;
	mGraphicPresentParameters.BackBufferFormat = D3DFMT_X8R8G8B8;
	mGraphicPresentParameters.BackBufferCount = 1;
	mGraphicPresentParameters.MultiSampleType = D3DMULTISAMPLE_NONE;
	mGraphicPresentParameters.MultiSampleQuality = 0;
	mGraphicPresentParameters.SwapEffect = D3DSWAPEFFECT_DISCARD;
	mGraphicPresentParameters.hDeviceWindow = tWindowHandle;
	mGraphicPresentParameters.Windowed = TRUE;
	mGraphicPresentParameters.EnableAutoDepthStencil = TRUE;
	mGraphicPresentParameters.AutoDepthStencilFormat = D3DFMT_D24S8;
	mGraphicPresentParameters.Flags = D3DPRESENTFLAG_DISCARD_DEPTHSTENCIL;
	mGraphicPresentParameters.FullScreen_RefreshRateInHz = D3DPRESENT_INTERVAL_DEFAULT;
	mGraphicPresentParameters.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;

	const DWORD BehaviorFlags = D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED;
	if (FAILED(mDirect3D->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, tWindowHandle, BehaviorFlags, &mGraphicPresentParameters, &mGraphicDevice)))
	{
		*tRESULT = 7;
		return 0;
	}

	BOOL result = PostInit(tCheckFullScreen, tInstanceHandle, tWindowHandle, tScreenXSize, tScreenYSize, tNearPlane, tFarPlane, tUseFog, tFontInfo, tRESULT);

	//printf("mTextureOptionWidth = %d\n", mTextureOptionWidth);
	//printf("mTextureOptionHeight = %d\n", mTextureOptionHeight);
	//printf("mTextureOptionValue = %d\n", mTextureOptionValue);
	//printf("mSamplerOptionValue = %d\n", mSamplerOptionValue);
	//printf("mNormalMapOptionValue = %d\n", mNormalMapOptionValue);

	return result;
}

void GXD::Free()
{
	if (mCompressLibrary)
	{
		FreeLibrary(mCompressLibrary);
		mCompressLibrary = 0;
	}
	if (mKeyboard)
	{
		mKeyboard->Unacquire();
		SAFE_RELEASE(mKeyboard);
	}
	SAFE_RELEASE(mDirectInput);
	SAFE_RELEASE(mSoundPrimaryBuffer);
	SAFE_RELEASE(mDirectSound);
	SAFE_RELEASE(mFilterSurface[0]);
	SAFE_RELEASE(mFilterTexture[0]);
	SAFE_RELEASE(mFilterSurface[1]);
	SAFE_RELEASE(mFilterTexture[1]);

	mCheckValidStateForSound = 0;

	SAFE_RELEASE(mEffect);
	mem::release(&mParticleVertexBuffer);

	SAFE_RELEASE(mGraphicFont);
	SAFE_RELEASE(mGraphicSprite);
	SAFE_RELEASE(mGraphicDevice);
	SAFE_RELEASE(mDirect3D);
	if (mCheckFullScreen)
		ChangeDisplaySettingsA(0, 0);

}

float GXD::GetRandomNumber(float tMinValue, float tMaxValue)
{
	if (tMaxValue <= tMinValue)
		return (tMaxValue + (tMinValue - tMaxValue) * ((rand() % 10001) / 10000.0f));
	return (tMinValue + (tMaxValue - tMinValue) * ((rand() % 10001) / 10000.0f));
}

float GXD::GetTotalElapsedSeconds()
{
	QueryPerformanceCounter(&mHighResolutionTicks);
	mTicksForTime2 = (double)mHighResolutionTicks.QuadPart;
	return (float)((mTicksForTime2 - mTicksForTime1) / mTicksForRange);
}

void GXD::ResetTotalElapsedSeconds()
{
	QueryPerformanceCounter(&mHighResolutionTicks); // Get current counter value
	mTicksForTime1 = (double)mHighResolutionTicks.QuadPart; // Reset start time to current
}

void GXD::ChangeViewLength(float tNearPlane, float tFarPlane)
{
	float fovy;
	float Aspect;

	mNearPlane = tNearPlane;
	mFarPlane = tFarPlane;
	Aspect = float(mScreenXSize / mScreenYSize);
	fovy = mFovY * fradian;
	D3DXMatrixPerspectiveFovLH(&mPerspectiveMatrix, fovy, Aspect, tNearPlane, tFarPlane);
	mGraphicDevice->SetTransform(D3DTS_PROJECTION, &mPerspectiveMatrix);
	if (mUseFog)
	{
		mLightDirectionForShadow.z = tFarPlane;
		mLightDirectionForShadow.y = 100.0f - mLightDirectionForShadow.x * (tFarPlane - tNearPlane) * 0.01f + tNearPlane;
		mGraphicDevice->SetRenderState(D3DRS_FOGENABLE, TRUE);
		mGraphicDevice->SetRenderState(D3DRS_FOGCOLOR, mFogColor);
		mGraphicDevice->SetRenderState(D3DRS_FOGVERTEXMODE, D3DFOG_LINEAR);
		mGraphicDevice->SetRenderState(D3DRS_FOGSTART, F2DW(mLightDirectionForShadow.y));
		mGraphicDevice->SetRenderState(D3DRS_FOGEND, F2DW(mLightDirectionForShadow.z));
		mGraphicDevice->SetRenderState(D3DRS_RANGEFOGENABLE, TRUE);
	}
}

BOOL GXD::SetCameraPosition(float tCameraEyeX, float tCameraEyeY, float tCameraEyeZ, float tCameraLookX, float tCameraLookY, float tCameraLookZ)
{
	D3DXVECTOR3 v24 = D3DXVECTOR3();
	D3DXVECTOR3 X = D3DXVECTOR3(tCameraLookX, tCameraLookY, tCameraLookZ);
	D3DXVECTOR3 V22 = D3DXVECTOR3(tCameraEyeX, tCameraEyeY, tCameraEyeZ);
	if (V22 == X)
		return 0;

	D3DXVECTOR3 Xa = D3DXVECTOR3(tCameraLookX, tCameraLookY, tCameraLookZ);
	D3DXVECTOR3 Xb = D3DXVECTOR3(tCameraEyeX, tCameraEyeY, tCameraEyeZ);
	D3DXVECTOR3 v8 = Xb - Xa;
	v24[0] = v8[0];
	v24[1] = v8[1];
	v24[2] = v8[2];
	float v25 = D3DXVec3Length(&v24);
	float v9 = fabsf(v24[1]);
	float v14 = v9 / v25;
	float v23 = asinf(v14) * 57.2957763671875f;
	if (fabsf(v23) > 89.98999786376953f)
		return 0;

	mCameraEye = D3DXVECTOR3(tCameraEyeX, tCameraEyeY, tCameraEyeZ);
	mCameraLook = D3DXVECTOR3(tCameraLookX, tCameraLookY, tCameraLookZ);

	return TRUE;
}

BOOL GXD::SetCameraPosition(D3DXVECTOR3* tCameraEye, D3DXVECTOR3* tCameraLook)
{
	BOOL f = FALSE;
	f = SetCameraPosition(tCameraEye->x, tCameraEye->y, tCameraEye->z, tCameraLook->x, tCameraLook->y, tCameraLook->z);
	return f;
}

void GXD::ChangeCameraForForward(float tFD)
{
	D3DXVECTOR3 pOut;
	D3DXVECTOR3 pos;
	float camLen;

	pos.x = mCameraEye.x - mCameraLook.x;
	pos.y = mCameraEye.y - mCameraLook.y;
	pos.z = mCameraEye.z - mCameraLook.z;
	camLen = D3DXVec3Length(&pos);
	if (camLen > tFD)
	{
		D3DXVec3Normalize(&pOut, &pos);
		mCameraEye.x = mCameraEye.x - pOut.x * tFD;
		mCameraEye.y = mCameraEye.y - pOut.y * tFD;
		mCameraEye.z = mCameraEye.z - pOut.z * tFD;
	}
}

void GXD::ChangeCameraForHorizon(float tRA)
{
	float c;
	float s;
	D3DXVECTOR3 pos;

	float x = tRA * fradian;
	c = cosf(x);
	s = sinf(x);
	pos.x = mCameraEye.x - mCameraLook.x;
	pos.y = mCameraEye.y - mCameraLook.y;
	pos.z = mCameraEye.z - mCameraLook.z;
	mCameraEye.x = pos.z * s + pos.x * c + mCameraLook.x;
	mCameraEye.y = pos.y + mCameraLook.y;
	mCameraEye.z = pos.z * c - pos.x * s + mCameraLook.z;
}

void GXD::ChangeCameraForVertical(float tRA)
{
	float v6;
	float v7;
	float camYZ;
	float camXZ;
	D3DXVECTOR3 pOut;
	D3DXVECTOR3 pos;

	pOut.x = pos.x = mCameraEye.x - mCameraLook.x;
	pOut.y = pos.y = mCameraEye.y - mCameraLook.y;
	pOut.z = pos.z = mCameraEye.z - mCameraLook.z;
	camXZ = pos.x * pos.x + pos.z * pos.z;
	camYZ = sqrtf(pos.y * pos.y + camXZ);
	v6 = asinf(fabsf(pos.y) / camYZ) * fagree;
	if (pos.y < 0.0f)
		v6 = v6 * -1.0f;

	v7 = v6 + tRA;
	float f = fabsf(v7);
	if (f < 89.9f)
	{
		pos.y = tanf(v7 * fradian) * sqrtf(camXZ);
		D3DXVec3Normalize(&pOut, &pos);
		mCameraEye.x = pOut.x * camYZ + mCameraLook.x;
		mCameraEye.y = pOut.y * camYZ + mCameraLook.y;
		mCameraEye.z = pOut.z * camYZ + mCameraLook.z;
	}
}

void GXD::SetDefaultMaterial()
{
	mGraphicDevice->SetMaterial(&mMaterial);
}

void GXD::SetPresentMaterial(D3DXCOLOR tColor)
{
	D3DMATERIAL9 mat;

	ZeroMemory(&mat, sizeof(mat));
	mat.Diffuse = D3DXCOLOR(tColor);
	mat.Ambient = D3DXCOLOR(tColor);
	mat.Specular = D3DXCOLOR(0.0f, 0.0f, 0.0f, 1.0f);
	mat.Emissive = D3DXCOLOR(0.0f, 0.0f, 0.0f, 1.0f);
	mat.Power = 0.0f;
	mGraphicDevice->SetMaterial(&mat);
}

void GXD::SetPresentMaterialForSpecular(float tSpecluarEMV[4], float tSpecluarEMP)
{
	D3DMATERIAL9 mat;

	ZeroMemory(&mat, sizeof(mat));
	mat.Diffuse = D3DXCOLOR(1.0f, 1.0f, 1.0f, 1.0f);
	mat.Ambient = D3DXCOLOR(1.0f, 1.0f, 1.0f, 1.0f);
	mat.Specular.r = tSpecluarEMV[0];
	mat.Specular.g = tSpecluarEMV[1];
	mat.Specular.b = tSpecluarEMV[2];
	mat.Specular.a = tSpecluarEMV[3];
	mat.Emissive = D3DXCOLOR(0.0f, 0.0f, 0.0f, 1.0f);
	mat.Power = tSpecluarEMP;
	mGraphicDevice->SetMaterial(&mat);
}

void GXD::ChangeLight(D3DXVECTOR3 dirLight, D3DXCOLOR diffuseColor, D3DXCOLOR ambientColor)
{
	ZeroMemory(&mLight, sizeof(mLight));
	mLight.Diffuse = diffuseColor;
	mLight.Type = D3DLIGHT_DIRECTIONAL;

#define LMIN_MAX(x) { \
        x.r = x.r < 0.0f ? 0.0f : x.r; \
        x.r = x.r > 1.0f ? 1.0f : x.r; \
        x.g = x.g < 0.0f ? 0.0f : x.g; \
        x.g = x.g > 1.0f ? 1.0f : x.g; \
        x.b = x.b < 0.0f ? 0.0f : x.b; \
        x.b = x.b > 1.0f ? 1.0f : x.b; \
    }

	LMIN_MAX(mLight.Diffuse);
	mLight.Diffuse.a = 1.0f;

	mLight.Specular.r = 0.0f;
	mLight.Specular.g = 0.0f;
	mLight.Specular.b = 0.0f;
	mLight.Specular.a = 1.0f;

	mLight.Ambient = ambientColor;
	LMIN_MAX(mLight.Ambient);
	mLight.Ambient.a = 1.0f;

#undef LMIN_MAX

	mLight.Position.x = 0.0f;
	mLight.Position.y = 0.0f;
	mLight.Position.z = 0.0f;
	mLight.Direction = dirLight;
	mLight.Direction.y = sqrtf(mLight.Direction.x * mLight.Direction.x + mLight.Direction.z * mLight.Direction.z) * -1.0f / sqrtf(2.0f);
	D3DXVec3Normalize((D3DXVECTOR3*)&mLight.Direction, (D3DXVECTOR3*)&mLight.Direction);
	mLight.Range = 0.0f;
	mLight.Falloff = 0.0f;
	mLight.Attenuation0 = 0.0f;
	mLight.Attenuation1 = 0.0f;
	mLight.Attenuation2 = 0.0f;
	mLight.Theta = 0.0f;
	mLight.Phi = 0.0f;
	mGraphicDevice->SetLight(0, &mLight);
}

void GXD::SetAmbientLight(int tAmbientSort, D3DXCOLOR tAmbientValue)
{
	D3DLIGHT9 light;

	ZeroMemory(&light, sizeof(light));

	mGraphicDevice->LightEnable(0, TRUE);

	light.Type = D3DLIGHT_DIRECTIONAL;
	light.Diffuse.r = 0.0f;
	light.Diffuse.g = 0.0f;
	light.Diffuse.b = 0.0f;
	light.Diffuse.a = 1.0f;
	light.Specular.r = 0.0f;
	light.Specular.g = 0.0f;
	light.Specular.b = 0.0f;
	light.Specular.a = 1.0f;
	if (tAmbientSort == 1)
	{
		light.Ambient.r = mLight.Diffuse.r * 0.5f + mLight.Ambient.r;
		light.Ambient.g = mLight.Diffuse.g * 0.5f + mLight.Ambient.g;
		light.Ambient.b = mLight.Diffuse.b * 0.5f + mLight.Ambient.b;
		light.Ambient.a = 1.0f;
	}
	else if (tAmbientSort == 2)
	{
		light.Ambient = tAmbientValue;
	}
	light.Position.x = 0.0f;
	light.Position.y = 0.0f;
	light.Position.z = 0.0f;
	light.Direction.x = -1.0f;
	light.Direction.y = -1.0f;
	light.Direction.z = 1.0f;
	light.Range = 0.0f;
	light.Falloff = 0.0f;
	light.Attenuation0 = 0.0f;
	light.Attenuation1 = 0.0f;
	light.Attenuation2 = 0.0f;
	light.Theta = 0.0f;
	light.Phi = 0.0f;
	mGraphicDevice->SetLight(0, &light);
}

void GXD::SetAmbientLight(int tAmbientSort, float r, float g, float b, float a)
{
	SetAmbientLight(tAmbientSort, D3DXCOLOR(r, g, b, a));
}

void GXD::OffAmbientLight()
{
	mGraphicDevice->SetLight(0, &mLight);
}

void GXD::SetCameraSpecularEffect(float tSpecularAdd, float tLightAdd)
{
	D3DLIGHT9 light;

	ZeroMemory(&light, sizeof(light));

	light.Type = D3DLIGHT_DIRECTIONAL;
	light.Diffuse.r = 0.0f;
	light.Diffuse.g = 0.0f;
	light.Diffuse.b = 0.0f;
	light.Diffuse.a = 1.0f;
	light.Specular.r = mLight.Diffuse.r * 0.5f + mLight.Ambient.r + tSpecularAdd * tLightAdd;
	light.Specular.g = mLight.Diffuse.g * 0.5f + mLight.Ambient.g + tSpecularAdd * tLightAdd;
	light.Specular.b = mLight.Diffuse.b * 0.5f + mLight.Ambient.b + tSpecularAdd * tLightAdd;
	light.Specular.a = 1.0f;
	light.Ambient.r = 0.0f;
	light.Ambient.a = 1.0f;
	light.Ambient.g = 0.0f;
	light.Ambient.b = 0.0f;
	light.Position.x = 0.0f;
	light.Position.y = 0.0f;
	light.Position.z = 0.0f;
	light.Direction.x = mCameraLook.x - mCameraEye.x;
	light.Direction.y = mCameraLook.y - mCameraEye.y;
	light.Direction.z = mCameraLook.z - mCameraEye.z;
	light.Range = 0.0f;
	light.Falloff = 0.0f;
	light.Attenuation0 = 0.0f;
	light.Attenuation1 = 0.0f;
	light.Attenuation2 = 0.0f;
	light.Theta = 0.0f;
	light.Phi = 0.0f;
	mGraphicDevice->SetLight(1, &light);
	mGraphicDevice->LightEnable(1, TRUE);
	mGraphicDevice->SetRenderState(D3DRS_SPECULARENABLE, TRUE);
}

void GXD::OffCameraSpecularEffect()
{
	mGraphicDevice->LightEnable(1, FALSE);
	mGraphicDevice->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
}

BYTE GXD::GetShadowIntensityValueForWorld()
{
	float val;
	if (mLight.Diffuse.r <= mLight.Diffuse.g || mLight.Diffuse.r <= mLight.Diffuse.b)
	{
		if (mLight.Diffuse.g <= mLight.Diffuse.r || mLight.Diffuse.g <= mLight.Diffuse.b)
			val = mLight.Diffuse.b;
		else
			val = mLight.Diffuse.g;
	}
	else
	{
		val = mLight.Diffuse.r;
	}
	return BYTE(-1 - (val * 128.0f));
}

BYTE GXD::GetShadowIntensityValueForObject()
{
	if (mLight.Diffuse.r > mLight.Diffuse.g && mLight.Diffuse.r > mLight.Diffuse.b)
		return BYTE(mLight.Diffuse.r * 128.0f);
	if (mLight.Diffuse.g <= mLight.Diffuse.r || mLight.Diffuse.g <= mLight.Diffuse.b)
		return BYTE(mLight.Diffuse.b * 128.0f);
	return BYTE(mLight.Diffuse.g * 128.0f);
}

void GXD::ChangeFogEffect(BYTE* a2, float a3)
{
	float v4;
	unsigned int v9;
	unsigned int v12;

	if (mUseFog)
	{
		v4 = a3;
		if (a3 >= 1.0f)
		{
			if (v4 > 99.0f)
				v4 = 99.0f;
		}
		else
		{
			v4 = 1.0f;
		}
		mClearColor0 = a2[0];
		mClearColor1 = a2[1];
		mClearColor2 = a2[2];
		v9 = (
			((unsigned int(mLight.Diffuse.g * 0.5f + mLight.Ambient.g) * mClearColor1)) |
			((unsigned int((mLight.Diffuse.r * 0.5f + mLight.Ambient.r) * mClearColor2) | 0xFFFFFF00) << 8)) << 8;
		v12 = unsigned int(mFarPlane - mNearPlane);
		mFogColor = v12 | v9;
		mLightDirectionForShadow.x = v4;
		mLightDirectionForShadow.y = v12 * (100.0f - v4) * 0.01f + mNearPlane;
		mLightDirectionForShadow.z = ((mLight.Diffuse.b * 0.5f + mLight.Ambient.b) * a2[2]);
		mGraphicDevice->SetRenderState(D3DRS_FOGENABLE, TRUE);
		mGraphicDevice->SetRenderState(D3DRS_FOGCOLOR, mFogColor);
		mGraphicDevice->SetRenderState(D3DRS_FOGVERTEXMODE, D3DFOG_LINEAR);
		mGraphicDevice->SetRenderState(D3DRS_FOGSTART, F2DW(mLightDirectionForShadow.y));
		mGraphicDevice->SetRenderState(D3DRS_FOGEND, F2DW(mLightDirectionForShadow.z));
		mGraphicDevice->SetRenderState(D3DRS_RANGEFOGENABLE, TRUE);
	}
}

void GXD::ChangeTextureFilter(DWORD tTextureOptionValue, DWORD tSamplerOptionValue, DWORD tNormalMapOptionValue)
{
	DWORD tMaxAnisotropy = 0;

	mTextureOptionValue = tTextureOptionValue;
	if (tTextureOptionValue == D3DTEXF_ANISOTROPIC)
	{
		tMaxAnisotropy = tSamplerOptionValue;
		if (tSamplerOptionValue > mGraphicSupportInfo.MaxAnisotropy)
			tMaxAnisotropy = mGraphicSupportInfo.MaxAnisotropy;
	}
	mSamplerOptionValue = tMaxAnisotropy;
	mNormalMapOptionValue = tNormalMapOptionValue;
	mGraphicDevice->SetSamplerState(0, D3DSAMP_MAGFILTER, tTextureOptionValue);
	mGraphicDevice->SetSamplerState(0, D3DSAMP_MINFILTER, tTextureOptionValue);
	if (tMaxAnisotropy)
		mGraphicDevice->SetSamplerState(0, D3DSAMP_MAXANISOTROPY, tMaxAnisotropy);
	mGraphicDevice->SetSamplerState(0, D3DSAMP_MIPFILTER, tNormalMapOptionValue);
}

#ifdef  LNW33
#include "webui/webui.h"
#endif //  LNW33

BOOL GXD::ReadyForDrawing(int* tRESULT)
{
	HRESULT hr;

	hr = mGraphicDevice->TestCooperativeLevel();
	if (hr == D3DERR_DEVICELOST)
	{
		*tRESULT = 0;
		return 0;
	}
	if (hr == D3DERR_DEVICENOTRESET)
	{
		SAFE_RELEASE(mFilterSurface[0]);
		SAFE_RELEASE(mFilterTexture[0]);
		SAFE_RELEASE(mFilterSurface[1]);
		SAFE_RELEASE(mFilterTexture[1]);

#ifdef LNW33
		mWebUI.onReset();
#endif

		if (FAILED(mEffect->OnLostDevice()) || FAILED(mGraphicFont->OnLostDevice()) || FAILED(mGraphicSprite->OnLostDevice()))
		{
			*tRESULT = 1;
			return 0;
		}
		if (FAILED(mGraphicDevice->Reset(&mGraphicPresentParameters)))
		{
			*tRESULT = 1;
			return 0;
		}
		if (FAILED(mEffect->OnResetDevice()) || FAILED(mGraphicFont->OnResetDevice()) || FAILED(mGraphicSprite->OnResetDevice()))
		{
			*tRESULT = 1;
			return 0;
		}
		if (!mCheckValidFilter)
		{
			if (
				FAILED(D3DXCreateTexture(mGraphicDevice, mTextureOptionWidth, mTextureOptionHeight, 1u, 1u, D3DFMT_X8R8G8B8, D3DPOOL_DEFAULT, &mFilterTexture[0])) ||
				FAILED(mFilterTexture[0]->GetSurfaceLevel(0, &mFilterSurface[0])))
			{
				*tRESULT = 1;
				return 0;
			}
			if (
				FAILED(D3DXCreateTexture(mGraphicDevice, mTextureOptionWidth, mTextureOptionHeight, 1u, 1u, D3DFMT_X8R8G8B8, D3DPOOL_DEFAULT, &mFilterTexture[1])) ||
				FAILED(mFilterTexture[1]->GetSurfaceLevel(0, &mFilterSurface[1])))
			{
				*tRESULT = 1;
				return 0;
			}
		}
		mGraphicDevice->SetViewport(&mViewport);
		mGraphicDevice->SetTransform(D3DTS_PROJECTION, &mPerspectiveMatrix);
		mGraphicDevice->SetTransform(D3DTS_VIEW, &mViewMatrix);
		mGraphicDevice->SetTransform(D3DTS_WORLD, &mWorldMatrix);
		mGraphicDevice->SetMaterial(&mMaterial);
		mGraphicDevice->LightEnable(0, TRUE);
		mGraphicDevice->SetLight(0, &mLight);
		if (mUseFog)
		{
			mGraphicDevice->SetRenderState(D3DRS_FOGENABLE, TRUE);
			mGraphicDevice->SetRenderState(D3DRS_FOGCOLOR, mFogColor);
			mGraphicDevice->SetRenderState(D3DRS_FOGVERTEXMODE, D3DFOG_LINEAR);
			mGraphicDevice->SetRenderState(D3DRS_FOGSTART, F2DW(mLightDirectionForShadow.y));
			mGraphicDevice->SetRenderState(D3DRS_FOGEND, F2DW(mLightDirectionForShadow.z));
			mGraphicDevice->SetRenderState(D3DRS_RANGEFOGENABLE, TRUE);
		}
		mGraphicDevice->SetSamplerState(0, D3DSAMP_MAGFILTER, mTextureOptionValue);
		mGraphicDevice->SetSamplerState(0, D3DSAMP_MINFILTER, mTextureOptionValue);
		if (mSamplerOptionValue)
			mGraphicDevice->SetSamplerState(0, D3DSAMP_MAXANISOTROPY, mSamplerOptionValue);
		else
			mGraphicDevice->SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
		mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
		mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
		mGraphicDevice->SetSamplerState(1, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
		mGraphicDevice->SetSamplerState(1, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
		mGraphicDevice->SetSamplerState(1, D3DSAMP_MIPFILTER, D3DTEXF_NONE);
		mGraphicDevice->SetSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
		mGraphicDevice->SetSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
		mGraphicDevice->SetRenderState(D3DRS_ALPHAREF, 0);
		mGraphicDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
		mGraphicDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
		mGraphicDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
		mGraphicDevice->SetRenderState(D3DRS_DITHERENABLE, TRUE);
		if (!mCheckValidFilter)
		{
			*tRESULT = 0;
			return 0;
		}
		mHEffectFilter = mEffect->GetTechniqueByName("FILTER");
		if (!mHEffectFilter || FAILED(mEffect->ValidateTechnique(mHEffectFilter)))
			mCheckValidFilter = 0;
		if (mCheckValidFilter)
		{
			mHEffectSource = mEffect->GetParameterByName(0, "source0");
			mHEffectGrow = mEffect->GetParameterByName(0, "glowPowerValue");
			if (!mHEffectSource || !mHEffectGrow)
				mCheckValidFilter = 0;
			if (mCheckValidFilter)
			{
				*tRESULT = 0;
				return 0;
			}
		}
	}
	if (FAILED(hr))
	{
		*tRESULT = 1;
		return 0;
	}
	*tRESULT = 0;
	return 1;
}

void GXD::BeginForDrawing(SKY_FOR_GXD* tSky)
{
	D3DXVECTOR3 pUp(0.0f, 1.0f, 0.0f);
	D3DXMATRIX pM;

	if (tSky && tSky->mCheckValidState)
		mGraphicDevice->Clear(0, 0, 2, 0, 1065353216, 0);
	else
		mGraphicDevice->Clear(0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, mFogColor, 1.0f, 0);
	mCameraForward = mCameraLook - mCameraEye;
	D3DXVec3Normalize(&mCameraForward, &mCameraForward);
	D3DXMatrixLookAtLH(&mViewMatrix, &mCameraEye, &mCameraLook, &pUp);
	mGraphicDevice->SetTransform(D3DTS_VIEW, &mViewMatrix);
	CalculateFrustum();
	D3DXMatrixInverse(&mBillboardMatrixInfoForAll, 0, &mViewMatrix);
	mBillboardVertexInfoForAll[0].x = mBillboardMatrixInfoForAll._11;
	mBillboardVertexInfoForAll[0].y = mBillboardMatrixInfoForAll._12;
	mBillboardVertexInfoForAll[0].z = mBillboardMatrixInfoForAll._13;
	mBillboardVertexInfoForAll[1].x = mBillboardMatrixInfoForAll._21;
	mBillboardVertexInfoForAll[1].y = mBillboardMatrixInfoForAll._22;
	mBillboardVertexInfoForAll[1].z = mBillboardMatrixInfoForAll._23;
	D3DXVec3Normalize(&mBillboardVertexInfoForAll[0], &mBillboardVertexInfoForAll[0]);
	D3DXVec3Normalize(&mBillboardVertexInfoForAll[1], &mBillboardVertexInfoForAll[1]);

	/*
	x 0 x 0
	0 1 0 0
	x 0 x 0
	0 0 0 1
	*/
	ZeroMemory(&pM, sizeof(pM));
	pM._11 = mViewMatrix._11;
	pM._12 = 0.0f;
	pM._13 = mViewMatrix._13;
	pM._14 = 0.0f;

	pM._21 = 0.0f;
	pM._22 = 1.0f;
	pM._23 = 0.0f;
	pM._24 = 0.0f;

	pM._31 = mViewMatrix._31;
	pM._32 = 0.0f;
	pM._33 = mViewMatrix._33;
	pM._34 = 0.0f;

	pM._41 = 0.0f;
	pM._42 = 0.0f;
	pM._43 = 0.0f;
	pM._44 = 1.0f;
	D3DXMatrixInverse(&mBillboardMatrixInfoForY, 0, &pM);

	mBillboardVertexInfoForY[0].x = mBillboardMatrixInfoForY._11;
	mBillboardVertexInfoForY[0].y = mBillboardMatrixInfoForY._12;
	mBillboardVertexInfoForY[0].z = mBillboardMatrixInfoForY._13;
	mBillboardVertexInfoForY[1].x = mBillboardMatrixInfoForY._21;
	mBillboardVertexInfoForY[1].y = mBillboardMatrixInfoForY._22;
	mBillboardVertexInfoForY[1].z = mBillboardMatrixInfoForY._23;
	D3DXVec3Normalize(&mBillboardVertexInfoForY[0], &mBillboardVertexInfoForY[0]);
	D3DXVec3Normalize(&mBillboardVertexInfoForY[1], &mBillboardVertexInfoForY[1]);
	mGraphicDevice->BeginScene();
	/*if (tSky)
	{
	    if (tSky->mCheckValidState)
		{
			tSky->DrawForSkyBox();
		}
	}*/
}


void GXD::EndForDrawing()
{
	mGraphicDevice->EndScene();
	mGraphicDevice->Present(0, 0, 0, 0);
}

#ifdef USE_SHADOW
void GXD::BeginForShadow()
{
	mGraphicDevice->Clear(0, 0, 4, 0, 0, 0);
	mGraphicDevice->SetRenderState(D3DRS_LIGHTING, 0);
	mGraphicDevice->SetRenderState(D3DRS_SHADEMODE, 1);
	mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, 0);
	mGraphicDevice->SetRenderState(D3DRS_STENCILENABLE, 1);
	mGraphicDevice->SetRenderState(D3DRS_STENCILFUNC, 3);
	mGraphicDevice->SetRenderState(D3DRS_STENCILPASS, 7);
	mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
	mGraphicDevice->SetRenderState(D3DRS_TEXTUREFACTOR, GXD::GetShadowIntensityValueForObject() << 24);
	mGraphicDevice->SetTextureStageState(0, D3DTSS_COLOROP, 2);
	mGraphicDevice->SetTextureStageState(0, D3DTSS_COLORARG1, 3);
	mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAARG1, 3);
}

void GXD::EndForShadow()
{
	mGraphicDevice->SetRenderState(D3DRS_TEXTUREFACTOR, -1);
	mGraphicDevice->SetTextureStageState(0, D3DTSS_COLOROP, 4);
	mGraphicDevice->SetTextureStageState(0, D3DTSS_COLORARG1, 2);
	mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAARG1, 2);
	mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, 0);
	mGraphicDevice->SetRenderState(D3DRS_STENCILENABLE, 0);
	mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, 1);
	mGraphicDevice->SetRenderState(D3DRS_SHADEMODE, 2);
	mGraphicDevice->SetRenderState(D3DRS_LIGHTING, 1);
}
#endif

void GXD::BeginForPOBJECT(void)
{
	mGraphicDevice->SetRenderState(D3DRS_LIGHTING, 0);
	mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, 0);
	mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
	mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, 4);
	mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, 0);
	mGraphicDevice->SetFVF(322);
	D3DXMatrixIdentity(&mWorldMatrix);
	mGraphicDevice->SetTransform(D3DTS_WORLD, &mWorldMatrix);
}

void GXD::EndForPOBJECT(void)
{
	mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, 2);
	mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, 1);
	mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, 0);
	mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, 1);
	mGraphicDevice->SetRenderState(D3DRS_LIGHTING, 1);
}

void GXD::BeginFor2D()
{
	mGraphicDevice->SetRenderState(D3DRS_ZENABLE, 0);
	mGraphicSprite->Begin(D3DTS_TEXTURE0);
}

void GXD::EndFor2D()
{
	mGraphicSprite->End();
	mGraphicDevice->SetRenderState(D3DRS_ZENABLE, 1);
}

int GXD::GetStringLength(char* tString)
{
	size_t i;
	RECT rect = {};
	char tStr[1000];

	strcpy(tStr, tString);
	for (i = 0; i < strlen(tStr); i++)
	{
		if (tStr[i] == ' ')
			tStr[i] = '_';
	}
	rect.left = 0;
	rect.top = 0;
	rect.right = mScreenXSize - 1;
	rect.bottom = mScreenYSize - 1;
	mGraphicFont->DrawTextA(mGraphicSprite, tStr, -1, &rect, DT_CALCRECT, 0);
	return rect.right;
}

void PrintShadowedText(LPD3DXFONT Font, int x, int y, D3DCOLOR fontColor, D3DCOLOR fontColorShadow, int xDisplacement, int YDisplacement, const char* text, ...)
{
	RECT rctA;
	rctA.left = x;
	rctA.top = y;
	rctA.right = rctA.left + 1000;
	rctA.bottom = rctA.top + 1000;

	RECT rctB; rctB.left = x + xDisplacement;
	rctB.top = y + YDisplacement;
	rctB.right = rctB.left + 1000;
	rctB.bottom = rctB.top + 1000;

	RECT rctC; rctC.left = x - xDisplacement;
	rctC.top = y - YDisplacement;
	rctC.right = rctC.left + 1000;
	rctC.bottom = rctC.top + 1000;

	va_list va_alist;
	char logbuf[256] = { 0 };
	va_start(va_alist, text);
	_vsnprintf(logbuf + strlen(logbuf), sizeof(logbuf) - strlen(logbuf), text, va_alist);
	va_end(va_alist);

	Font->DrawText(mGXD->mGraphicSprite, logbuf, -1, &rctB, 0, fontColorShadow);
	Font->DrawText(mGXD->mGraphicSprite, logbuf, -1, &rctC, 0, fontColorShadow);
	Font->DrawText(mGXD->mGraphicSprite, logbuf, -1, &rctA, 0, fontColor);
}

void GXD::DrawString(char* tString, int sX, int sY, D3DCOLOR tColorNumber, int tOutLineSort)
{
	RECT rect = { 0 };
	
#define DEFAULT_DSTRING
#ifdef DEFAULT_DSTRING
	rect.left = sX;
	rect.top = sY;
	rect.right = mScreenXSize - 1;
	rect.bottom = mScreenYSize - 1;

	if (!tOutLineSort)
	{
		mGraphicFont->DrawTextA(mGraphicSprite, tString, -1, &rect, DT_LEFT, tColorNumber);
	}
	else if (tOutLineSort == 1)
	{
		mGraphicFont->DrawTextA(mGraphicSprite, tString, -1, &rect, DT_LEFT, 0xFF000000);
		rect.left = sX;
		rect.top = sY;
		mGraphicFont->DrawTextA(mGraphicSprite, tString, -1, &rect, DT_LEFT, tColorNumber);
	}
	else if (tOutLineSort == 2)
	{

		//PrintShadowedText(mGraphicFont, sX, sY, tColorNumber, 0xFF000000, 1, 1, tString);
		mGraphicFont->DrawTextA(mGraphicSprite, tString, -1, &rect, DT_LEFT, 0xFF000000);
		rect.left = sX;
		rect.top = sY - 1;
		mGraphicFont->DrawTextA(mGraphicSprite, tString, -1, &rect, DT_LEFT, 0xFF000000);
		rect.left = sX + 1;
		rect.top = sY - 1;
		mGraphicFont->DrawTextA(mGraphicSprite, tString, -1, &rect, DT_LEFT, 0xFF000000);
		rect.left = sX - 1;
		rect.top = sY;
		mGraphicFont->DrawTextA(mGraphicSprite, tString, -1, &rect, DT_LEFT, 0xFF000000);
		rect.left = sX + 1;
		rect.top = sY;
		mGraphicFont->DrawTextA(mGraphicSprite, tString, -1, &rect, DT_LEFT, 0xFF000000);
		rect.left = sX - 1;
		rect.top = sY + 1;
		mGraphicFont->DrawTextA(mGraphicSprite, tString, -1, &rect, DT_LEFT, 0xFF000000);
		rect.left = sX;
		rect.top = sY + 1;
		mGraphicFont->DrawTextA(mGraphicSprite, tString, -1, &rect, DT_LEFT, 0xFF000000);
		rect.left = sX + 1;
		rect.top = sY + 1;
		mGraphicFont->DrawTextA(mGraphicSprite, tString, -1, &rect, DT_LEFT, 0xFF000000);
		rect.left = sX;
		rect.top = sY;
		mGraphicFont->DrawTextA(mGraphicSprite, tString, -1, &rect, DT_LEFT, tColorNumber);
	}
#else
	SetRect(&rect, sX + 1, sY + 1, mScreenXSize - 1, mScreenYSize - 1);
	mGraphicFont->DrawTextA(mGraphicSprite, tString, -1, &rect, DT_LEFT, 0xFF000000);
	SetRect(&rect, sX, sY, mScreenXSize - 1, mScreenYSize - 1);
	mGraphicFont->DrawTextA(mGraphicSprite, tString, -1, &rect, DT_LEFT, tColorNumber);
#endif // !DEFAULT_DSTRING
}

#define SaveScreenToFile( extention ) { \
    LPDIRECT3DSURFACE9 pSurface; \
    if ( SUCCEEDED( mGraphicDevice->GetBackBuffer( 0, 0, D3DBACKBUFFER_TYPE_MONO, &pSurface ) ) ) \
    { \
        D3DXSaveSurfaceToFileA( tFileName, D3DXIFF_##extention, pSurface, 0, 0 ); \
        SAFE_RELEASE( pSurface ); \
    } \
}

void GXD::SaveScreenToBMP(char* tFileName)
{
	SaveScreenToFile(BMP);
}

void GXD::SaveScreenToJPG(char* tFileName)
{
	SaveScreenToFile(JPG);
}

void GXD::CalculateFrustum()
{
	float x, y, z, w;
	float norm;
	D3DXMATRIX pOut;

	D3DXMatrixMultiply(&pOut, &mViewMatrix, &mPerspectiveMatrix);

	//left
	x = pOut._11 + pOut._14;
	y = pOut._21 + pOut._24;
	z = pOut._31 + pOut._34;
	w = pOut._41 + pOut._44;
	norm = 1.0f / sqrtf(x * x + y * y + z * z);
	mFrustumPlane[0][0] = x * norm;
	mFrustumPlane[0][1] = y * norm;
	mFrustumPlane[0][2] = z * norm;
	mFrustumPlane[0][3] = w * norm;

	//right
	x = pOut._14 - pOut._11;
	y = pOut._24 - pOut._21;
	z = pOut._34 - pOut._31;
	w = pOut._44 - pOut._41;
	norm = 1.0f / sqrtf(x * x + y * y + z * z);
	mFrustumPlane[1][0] = x * norm;
	mFrustumPlane[1][1] = y * norm;
	mFrustumPlane[1][2] = z * norm;
	mFrustumPlane[1][3] = w * norm;

	//bottom
	x = pOut._12 + pOut._14;
	y = pOut._22 + pOut._24;
	z = pOut._32 + pOut._34;
	w = pOut._42 + pOut._44;
	norm = 1.0f / sqrtf(x * x + y * y + z * z);
	mFrustumPlane[2][0] = x * norm;
	mFrustumPlane[2][1] = y * norm;
	mFrustumPlane[2][2] = z * norm;
	mFrustumPlane[2][3] = w * norm;

	//top
	x = pOut._14 - pOut._12;
	y = pOut._24 - pOut._22;
	z = pOut._34 - pOut._32;
	w = pOut._44 - pOut._42;
	norm = 1.0f / sqrtf(x * x + y * y + z * z);
	mFrustumPlane[3][0] = x * norm;
	mFrustumPlane[3][1] = y * norm;
	mFrustumPlane[3][2] = z * norm;
	mFrustumPlane[3][3] = w * norm;

	//zNear
	x = pOut._13;
	y = pOut._23;
	z = pOut._33;
	w = pOut._43;
	norm = 1.0f / sqrtf(x * x + y * y + z * z);
	mFrustumPlane[4][0] = x * norm;
	mFrustumPlane[4][1] = y * norm;
	mFrustumPlane[4][2] = z * norm;
	mFrustumPlane[4][3] = w * norm;

	//zFar
	x = pOut._14 - pOut._13;
	y = pOut._24 - pOut._23;
	z = pOut._34 - pOut._33;
	w = pOut._44 - pOut._43;
	norm = 1.0f / sqrtf(x * x + y * y + z * z);
	mFrustumPlane[5][0] = x * norm;
	mFrustumPlane[5][1] = y * norm;
	mFrustumPlane[5][2] = z * norm;
	mFrustumPlane[5][3] = w * norm;
}

BOOL GXD::CheckPointInFrustum(float tPoint[3])
{
	if (mFrustumPlane[0][0] * tPoint[0] + mFrustumPlane[0][1] * tPoint[1] + mFrustumPlane[0][2] * tPoint[2] + mFrustumPlane[0][3] < 0.0f)
		return 0;
	if (mFrustumPlane[1][0] * tPoint[0] + mFrustumPlane[1][1] * tPoint[1] + mFrustumPlane[1][2] * tPoint[2] + mFrustumPlane[1][3] < 0.0f)
		return 0;
	if (mFrustumPlane[2][0] * tPoint[0] + mFrustumPlane[2][1] * tPoint[1] + mFrustumPlane[2][2] * tPoint[2] + mFrustumPlane[2][3] < 0.0f)
		return 0;
	if (mFrustumPlane[3][0] * tPoint[0] + mFrustumPlane[3][1] * tPoint[1] + mFrustumPlane[3][2] * tPoint[2] + mFrustumPlane[3][3] < 0.0f)
		return 0;
	if (mFrustumPlane[4][0] * tPoint[0] + mFrustumPlane[4][1] * tPoint[1] + mFrustumPlane[4][2] * tPoint[2] + mFrustumPlane[4][3] < 0.0f)
		return 0;
	if (mFrustumPlane[5][0] * tPoint[0] + mFrustumPlane[5][1] * tPoint[1] + mFrustumPlane[5][2] * tPoint[2] + mFrustumPlane[5][3] < 0.0f)
		return 0;
	return 1;
}

BOOL GXD::CheckPointInFrustumWithoutFarPlane(float tPoint[3])
{
	if (mFrustumPlane[0][0] * tPoint[0] + mFrustumPlane[0][1] * tPoint[1] + mFrustumPlane[0][2] * tPoint[2] + mFrustumPlane[0][3] < 0.0f)
		return 0;
	if (mFrustumPlane[1][0] * tPoint[0] + mFrustumPlane[1][1] * tPoint[1] + mFrustumPlane[1][2] * tPoint[2] + mFrustumPlane[1][3] < 0.0f)
		return 0;
	if (mFrustumPlane[2][0] * tPoint[0] + mFrustumPlane[2][1] * tPoint[1] + mFrustumPlane[2][2] * tPoint[2] + mFrustumPlane[2][3] < 0.0f)
		return 0;
	if (mFrustumPlane[3][0] * tPoint[0] + mFrustumPlane[3][1] * tPoint[1] + mFrustumPlane[3][2] * tPoint[2] + mFrustumPlane[3][3] < 0.0f)
		return 0;
	if (mFrustumPlane[4][0] * tPoint[0] + mFrustumPlane[4][1] * tPoint[1] + mFrustumPlane[4][2] * tPoint[2] + mFrustumPlane[4][3] < 0.0f)
		return 0;
	return 1;
}

BOOL GXD::CheckSphereInFrustum(float tCenter[3], float tRadius)
{
	float pRadius;

	pRadius = tRadius * -1.0f;

	if (pRadius > mFrustumPlane[0][0] * tCenter[0] + mFrustumPlane[0][1] * tCenter[1] + mFrustumPlane[0][2] * tCenter[2] + mFrustumPlane[0][3])
		return 0;
	if (pRadius > mFrustumPlane[1][0] * tCenter[0] + mFrustumPlane[1][1] * tCenter[1] + mFrustumPlane[1][2] * tCenter[2] + mFrustumPlane[1][3])
		return 0;
	if (pRadius > mFrustumPlane[2][0] * tCenter[0] + mFrustumPlane[2][1] * tCenter[1] + mFrustumPlane[2][2] * tCenter[2] + mFrustumPlane[2][3])
		return 0;
	if (pRadius > mFrustumPlane[3][0] * tCenter[0] + mFrustumPlane[3][1] * tCenter[1] + mFrustumPlane[3][2] * tCenter[2] + mFrustumPlane[3][3])
		return 0;
	if (pRadius > mFrustumPlane[4][0] * tCenter[0] + mFrustumPlane[4][1] * tCenter[1] + mFrustumPlane[4][2] * tCenter[2] + mFrustumPlane[4][3])
		return 0;
	if (pRadius > mFrustumPlane[5][0] * tCenter[0] + mFrustumPlane[5][1] * tCenter[1] + mFrustumPlane[5][2] * tCenter[2] + mFrustumPlane[5][3])
		return 0;
	return 1;
}

BOOL GXD::CheckSphereInFrustumForWorld(float tCenter[3], float tRadius)
{
	float pRadius;

	pRadius = tRadius * -2.0f;

	if (pRadius > mFrustumPlane[0][0] * tCenter[0] + mFrustumPlane[0][1] * tCenter[1] + mFrustumPlane[0][2] * tCenter[2] + mFrustumPlane[0][3])
		return 0;
	if (pRadius > mFrustumPlane[1][0] * tCenter[0] + mFrustumPlane[1][1] * tCenter[1] + mFrustumPlane[1][2] * tCenter[2] + mFrustumPlane[1][3])
		return 0;
	if (pRadius > mFrustumPlane[2][0] * tCenter[0] + mFrustumPlane[2][1] * tCenter[1] + mFrustumPlane[2][2] * tCenter[2] + mFrustumPlane[2][3])
		return 0;
	if (pRadius > mFrustumPlane[3][0] * tCenter[0] + mFrustumPlane[3][1] * tCenter[1] + mFrustumPlane[3][2] * tCenter[2] + mFrustumPlane[3][3])
		return 0;
	if (pRadius > mFrustumPlane[4][0] * tCenter[0] + mFrustumPlane[4][1] * tCenter[1] + mFrustumPlane[4][2] * tCenter[2] + mFrustumPlane[4][3])
		return 0;
	if (pRadius > mFrustumPlane[5][0] * tCenter[0] + mFrustumPlane[5][1] * tCenter[1] + mFrustumPlane[5][2] * tCenter[2] + mFrustumPlane[5][3])
		return 0;
	return 1;
}

BOOL GXD::CheckBoxInFrustum(float tBoxMin[3], float tBoxMax[3])
{
	if (mFrustumPlane[0][0] * tBoxMin[0] + mFrustumPlane[0][1] * tBoxMin[1] + mFrustumPlane[0][2] * tBoxMin[2] + mFrustumPlane[0][3] < 0.0f
		&& mFrustumPlane[0][0] * tBoxMax[0] + mFrustumPlane[0][1] * tBoxMin[1] + mFrustumPlane[0][2] * tBoxMin[2] + mFrustumPlane[0][3] < 0.0f
		&& mFrustumPlane[0][0] * tBoxMax[0] + mFrustumPlane[0][1] * tBoxMin[1] + mFrustumPlane[0][2] * tBoxMax[2] + mFrustumPlane[0][3] < 0.0f
		&& mFrustumPlane[0][0] * tBoxMin[0] + mFrustumPlane[0][1] * tBoxMin[1] + mFrustumPlane[0][2] * tBoxMax[2] + mFrustumPlane[0][3] < 0.0f
		&& mFrustumPlane[0][0] * tBoxMin[0] + mFrustumPlane[0][1] * tBoxMax[1] + mFrustumPlane[0][2] * tBoxMin[2] + mFrustumPlane[0][3] < 0.0f
		&& mFrustumPlane[0][0] * tBoxMax[0] + mFrustumPlane[0][1] * tBoxMax[1] + mFrustumPlane[0][2] * tBoxMin[2] + mFrustumPlane[0][3] < 0.0f
		&& mFrustumPlane[0][0] * tBoxMax[0] + mFrustumPlane[0][1] * tBoxMax[1] + mFrustumPlane[0][2] * tBoxMax[2] + mFrustumPlane[0][3] < 0.0f
		&& mFrustumPlane[0][0] * tBoxMin[0] + mFrustumPlane[0][1] * tBoxMax[1] + mFrustumPlane[0][2] * tBoxMax[2] + mFrustumPlane[0][3] < 0.0f)
	{
		return 0;
	}
	if (mFrustumPlane[1][0] * tBoxMin[0] + mFrustumPlane[1][1] * tBoxMin[1] + mFrustumPlane[1][2] * tBoxMin[2] + mFrustumPlane[1][3] < 0.0f
		&& mFrustumPlane[1][0] * tBoxMax[0] + mFrustumPlane[1][1] * tBoxMin[1] + mFrustumPlane[1][2] * tBoxMin[2] + mFrustumPlane[1][3] < 0.0f
		&& mFrustumPlane[1][0] * tBoxMax[0] + mFrustumPlane[1][1] * tBoxMin[1] + mFrustumPlane[1][2] * tBoxMax[2] + mFrustumPlane[1][3] < 0.0f
		&& mFrustumPlane[1][0] * tBoxMin[0] + mFrustumPlane[1][1] * tBoxMin[1] + mFrustumPlane[1][2] * tBoxMax[2] + mFrustumPlane[1][3] < 0.0f
		&& mFrustumPlane[1][0] * tBoxMin[0] + mFrustumPlane[1][1] * tBoxMax[1] + mFrustumPlane[1][2] * tBoxMin[2] + mFrustumPlane[1][3] < 0.0f
		&& mFrustumPlane[1][0] * tBoxMax[0] + mFrustumPlane[1][1] * tBoxMax[1] + mFrustumPlane[1][2] * tBoxMin[2] + mFrustumPlane[1][3] < 0.0f
		&& mFrustumPlane[1][0] * tBoxMax[0] + mFrustumPlane[1][1] * tBoxMax[1] + mFrustumPlane[1][2] * tBoxMax[2] + mFrustumPlane[1][3] < 0.0f
		&& mFrustumPlane[1][0] * tBoxMin[0] + mFrustumPlane[1][1] * tBoxMax[1] + mFrustumPlane[1][2] * tBoxMax[2] + mFrustumPlane[1][3] < 0.0f)
	{
		return 0;
	}
	if (mFrustumPlane[2][0] * tBoxMin[0] + mFrustumPlane[2][1] * tBoxMin[1] + mFrustumPlane[2][2] * tBoxMin[2] + mFrustumPlane[2][3] < 0.0f
		&& mFrustumPlane[2][0] * tBoxMax[0] + mFrustumPlane[2][1] * tBoxMin[1] + mFrustumPlane[2][2] * tBoxMin[2] + mFrustumPlane[2][3] < 0.0f
		&& mFrustumPlane[2][0] * tBoxMax[0] + mFrustumPlane[2][1] * tBoxMin[1] + mFrustumPlane[2][2] * tBoxMax[2] + mFrustumPlane[2][3] < 0.0f
		&& mFrustumPlane[2][0] * tBoxMin[0] + mFrustumPlane[2][1] * tBoxMin[1] + mFrustumPlane[2][2] * tBoxMax[2] + mFrustumPlane[2][3] < 0.0f
		&& mFrustumPlane[2][0] * tBoxMin[0] + mFrustumPlane[2][1] * tBoxMax[1] + mFrustumPlane[2][2] * tBoxMin[2] + mFrustumPlane[2][3] < 0.0f
		&& mFrustumPlane[2][0] * tBoxMax[0] + mFrustumPlane[2][1] * tBoxMax[1] + mFrustumPlane[2][2] * tBoxMin[2] + mFrustumPlane[2][3] < 0.0f
		&& mFrustumPlane[2][0] * tBoxMax[0] + mFrustumPlane[2][1] * tBoxMax[1] + mFrustumPlane[2][2] * tBoxMax[2] + mFrustumPlane[2][3] < 0.0f
		&& mFrustumPlane[2][0] * tBoxMin[0] + mFrustumPlane[2][1] * tBoxMax[1] + mFrustumPlane[2][2] * tBoxMax[2] + mFrustumPlane[2][3] < 0.0f)
	{
		return 0;
	}
	if (mFrustumPlane[3][0] * tBoxMin[0] + mFrustumPlane[3][1] * tBoxMin[1] + mFrustumPlane[3][2] * tBoxMin[2] + mFrustumPlane[3][3] < 0.0f
		&& mFrustumPlane[3][0] * tBoxMax[0] + mFrustumPlane[3][1] * tBoxMin[1] + mFrustumPlane[3][2] * tBoxMin[2] + mFrustumPlane[3][3] < 0.0f
		&& mFrustumPlane[3][0] * tBoxMax[0] + mFrustumPlane[3][1] * tBoxMin[1] + mFrustumPlane[3][2] * tBoxMax[2] + mFrustumPlane[3][3] < 0.0f
		&& mFrustumPlane[3][0] * tBoxMin[0] + mFrustumPlane[3][1] * tBoxMin[1] + mFrustumPlane[3][2] * tBoxMax[2] + mFrustumPlane[3][3] < 0.0f
		&& mFrustumPlane[3][0] * tBoxMin[0] + mFrustumPlane[3][1] * tBoxMax[1] + mFrustumPlane[3][2] * tBoxMin[2] + mFrustumPlane[3][3] < 0.0f
		&& mFrustumPlane[3][0] * tBoxMax[0] + mFrustumPlane[3][1] * tBoxMax[1] + mFrustumPlane[3][2] * tBoxMin[2] + mFrustumPlane[3][3] < 0.0f
		&& mFrustumPlane[3][0] * tBoxMax[0] + mFrustumPlane[3][1] * tBoxMax[1] + mFrustumPlane[3][2] * tBoxMax[2] + mFrustumPlane[3][3] < 0.0f
		&& mFrustumPlane[3][0] * tBoxMin[0] + mFrustumPlane[3][1] * tBoxMax[1] + mFrustumPlane[3][2] * tBoxMax[2] + mFrustumPlane[3][3] < 0.0f)
	{
		return 0;
	}
	if (mFrustumPlane[4][0] * tBoxMin[0] + mFrustumPlane[4][1] * tBoxMin[1] + mFrustumPlane[4][2] * tBoxMin[2] + mFrustumPlane[4][3] < 0.0f
		&& mFrustumPlane[4][0] * tBoxMax[0] + mFrustumPlane[4][1] * tBoxMin[1] + mFrustumPlane[4][2] * tBoxMin[2] + mFrustumPlane[4][3] < 0.0f
		&& mFrustumPlane[4][0] * tBoxMax[0] + mFrustumPlane[4][1] * tBoxMin[1] + mFrustumPlane[4][2] * tBoxMax[2] + mFrustumPlane[4][3] < 0.0f
		&& mFrustumPlane[4][0] * tBoxMin[0] + mFrustumPlane[4][1] * tBoxMin[1] + mFrustumPlane[4][2] * tBoxMax[2] + mFrustumPlane[4][3] < 0.0f
		&& mFrustumPlane[4][0] * tBoxMin[0] + mFrustumPlane[4][1] * tBoxMax[1] + mFrustumPlane[4][2] * tBoxMin[2] + mFrustumPlane[4][3] < 0.0f
		&& mFrustumPlane[4][0] * tBoxMax[0] + mFrustumPlane[4][1] * tBoxMax[1] + mFrustumPlane[4][2] * tBoxMin[2] + mFrustumPlane[4][3] < 0.0f
		&& mFrustumPlane[4][0] * tBoxMax[0] + mFrustumPlane[4][1] * tBoxMax[1] + mFrustumPlane[4][2] * tBoxMax[2] + mFrustumPlane[4][3] < 0.0f
		&& mFrustumPlane[4][0] * tBoxMin[0] + mFrustumPlane[4][1] * tBoxMax[1] + mFrustumPlane[4][2] * tBoxMax[2] + mFrustumPlane[4][3] < 0.0f)
	{
		return 0;
	}
	return mFrustumPlane[5][0] * tBoxMin[0] + mFrustumPlane[5][1] * tBoxMin[1] + mFrustumPlane[5][2] * tBoxMin[2] + mFrustumPlane[5][3] >= 0.0f
		|| mFrustumPlane[5][0] * tBoxMax[0] + mFrustumPlane[5][1] * tBoxMin[1] + mFrustumPlane[5][2] * tBoxMin[2] + mFrustumPlane[5][3] >= 0.0f
		|| mFrustumPlane[5][0] * tBoxMax[0] + mFrustumPlane[5][1] * tBoxMin[1] + mFrustumPlane[5][2] * tBoxMax[2] + mFrustumPlane[5][3] >= 0.0f
		|| mFrustumPlane[5][0] * tBoxMin[0] + mFrustumPlane[5][1] * tBoxMin[1] + mFrustumPlane[5][2] * tBoxMax[2] + mFrustumPlane[5][3] >= 0.0f
		|| mFrustumPlane[5][0] * tBoxMin[0] + mFrustumPlane[5][1] * tBoxMax[1] + mFrustumPlane[5][2] * tBoxMin[2] + mFrustumPlane[5][3] >= 0.0f
		|| mFrustumPlane[5][0] * tBoxMax[0] + mFrustumPlane[5][1] * tBoxMax[1] + mFrustumPlane[5][2] * tBoxMin[2] + mFrustumPlane[5][3] >= 0.0f
		|| mFrustumPlane[5][0] * tBoxMax[0] + mFrustumPlane[5][1] * tBoxMax[1] + mFrustumPlane[5][2] * tBoxMax[2] + mFrustumPlane[5][3] >= 0.0f
		|| mFrustumPlane[5][0] * tBoxMin[0] + mFrustumPlane[5][1] * tBoxMax[1] + mFrustumPlane[5][2] * tBoxMax[2] + mFrustumPlane[5][3] >= 0.0f;
}

void GXD::TrisProjection(float rkD[3], float akV[3][3], float* rfMin, float* rfMax)
{
	float v5;
	float v6;
	float v7;

	v5 = rkD[0] * akV[0][0] + rkD[1] * akV[0][1] + rkD[2] * akV[0][2];
	v6 = rkD[0] * akV[1][0] + rkD[1] * akV[1][1] + rkD[2] * akV[1][2];
	v7 = rkD[0] * akV[2][0] + rkD[1] * akV[2][1] + rkD[2] * akV[2][2];
	*rfMin = v5;
	*rfMax = v5;
	if (*rfMin <= v6)
	{
		if (*rfMax < v6)
			*rfMax = v6;
	}
	else
	{
		*rfMin = v6;
	}
	if (*rfMin <= v7)
	{
		if (*rfMax < v7)
			*rfMax = v7;
	}
	else
	{
		*rfMin = v7;
	}
}

void GXD::BoxProjection(float rkAxis[3], float rkOrigin[3], float akAxis[3][3], float afExtent[3], float* rfMin, float* rfMax)
{
	float v8;
	float v9;
	float v10;
	float v13;
	float v14;

	v13 = rkAxis[0] * rkOrigin[0] + rkAxis[1] * rkOrigin[1] + rkAxis[2] * rkOrigin[2];
	v10 = fabsf(rkAxis[0] * akAxis[0][0] + rkAxis[1] * akAxis[0][1] + rkAxis[2] * akAxis[0][2]) * afExtent[0];
	v8 = fabsf(rkAxis[0] * akAxis[1][0] + rkAxis[1] * akAxis[1][1] + rkAxis[2] * akAxis[1][2]) * afExtent[1];
	v9 = fabsf(rkAxis[0] * akAxis[2][0] + rkAxis[1] * akAxis[2][1] + rkAxis[2] * akAxis[2][2]) * afExtent[2];
	v14 = v9 + v8 + v10;
	*rfMin = v13 - v14;
	*rfMax = v13 + v14;
}

BOOL GXD::CheckCollisionForRayBox(float tQ[3], float tV[3], float tBoxMin[3], float tBoxMax[3])
{
	float v9;
	float v10;
	float v11;
	float v12;
	float v13;
	float v14;
	float v15;
	float v16;
	float v17;
	float v18;
	float v19;
	float v20;
	float v21;
	float v22;
	float v23;
	float v24;
	float v25;
	float v26;
	float v27;
	float v28;
	float v29;
	float v30;
	float v31;
	float v32;
	float v33;
	float v34;
	float v35;
	float v36;
	float v37;
	float v38;
	float v39;
	float v40;
	float v41;
	float v42;
	float v43;
	float v44;

	if (tBoxMin[0] <= tQ[0] && tBoxMax[0] >= tQ[0] && tBoxMin[1] <= tQ[1] && tBoxMax[1] >= tQ[1] && tBoxMin[2] <= tQ[2] && tBoxMax[2] >= tQ[2])
		return 1;
	v18 = (tBoxMin[0] + tBoxMax[0]) * 0.5f;
	v19 = (tBoxMin[1] + tBoxMax[1]) * 0.5f;
	v20 = (tBoxMin[2] + tBoxMax[2]) * 0.5f;
	v24 = 0.0f;
	v25 = 1.0f;
	v26 = 0.0f;
	v27 = 0.0f;
	v28 = 0.0f;
	v29 = 1.0f;
	v39 = (tBoxMax[0] - tBoxMin[0]) * 0.5f;
	v40 = (tBoxMax[1] - tBoxMin[1]) * 0.5f;
	v41 = (tBoxMax[2] - tBoxMin[2]) * 0.5f;
	v30 = tQ[0] - v18;
	v31 = tQ[1] - v19;
	v32 = tQ[2] - v20;
	v36 = tV[0] * 1.0f + tV[1] * 0.0f + tV[2] * 0.0f;
	v21 = fabsf(v36);
	v15 = v30 * 1.0f + v31 * 0.0f + v32 * 0.0f;
	v12 = fabsf(v15);
	if (v39 < v12 && v15 * v36 >= 0.0f)
		return 0;
	v37 = tV[0] * v24 + tV[1] * v25 + tV[2] * v26;
	v22 = fabsf(v37);
	v16 = v30 * v24 + v31 * v25 + v32 * v26;
	v13 = fabsf(v16);
	if (v40 < v13 && v16 * v37 >= 0.0f)
		return 0;
	v38 = tV[0] * v27 + tV[1] * v28 + tV[2] * v29;
	v23 = fabsf(v38);
	v17 = v30 * v27 + v31 * v28 + v32 * v29;
	v14 = fabsf(v17);
	if (v41 < v14 && v17 * v38 >= 0.0f)
		return 0;
	v42 = tV[1] * v32 - tV[2] * v31;
	v43 = tV[2] * v30 - tV[0] * v32;
	v44 = tV[0] * v31 - tV[1] * v30;
	v9 = fabsf(v42 * 1.0f + v43 * 0.0f + v44 * 0.0f);
	v33 = v40 * v23 + v41 * v22;
	if (v33 < v9)
		return 0;
	v10 = fabsf(v42 * v24 + v43 * v25 + v44 * v26);
	v34 = v39 * v23 + v41 * v21;
	if (v34 < v10)
		return 0;
	v11 = fabsf(v42 * v27 + v43 * v28 + v44 * v29);
	v35 = v39 * v22 + v40 * v21;
	return v35 >= v11;
}

BOOL GXD::CheckCollisionForSegmentBox(float tQ[3], float tV[3], float tBoxMin[3], float tBoxMax[3])
{
	float v15;
	float v16;
	float v17;
	float v18;
	float v19;
	float v20;
	float v21;
	float v22;
	float v23;
	float v24;
	float v25;
	float v26;
	float v27;
	float v28;
	float v29;
	float v30;
	float v31;
	float v32;
	float v33;
	float v34;
	float v35;
	float v36;
	float v37;
	float v38;
	float v39;
	float v40;
	float v41;
	float v42;
	float v43;
	float v44;
	float v45;
	float v46;
	float v47;
	float v48;
	float v49;
	float v50;
	float v51;
	float v52;
	float v53;

	if (tBoxMin[0] <= tQ[0] && tBoxMax[0] >= tQ[0] && tBoxMin[1] <= tQ[1] && tBoxMax[1] >= tQ[1] && tBoxMin[2] <= tQ[2] && tBoxMax[2] >= tQ[2])
		return 1;
	v27 = (tBoxMin[0] + tBoxMax[0]) * 0.5f;
	v28 = (tBoxMin[1] + tBoxMax[1]) * 0.5f;
	v29 = (tBoxMin[2] + tBoxMax[2]) * 0.5f;
	v33 = 0.0f;
	v34 = 1.0f;
	v35 = 0.0f;
	v36 = 0.0f;
	v37 = 0.0f;
	v38 = 1.0f;
	v48 = (tBoxMax[0] - tBoxMin[0]) * 0.5f;
	v49 = (tBoxMax[1] - tBoxMin[1]) * 0.5f;
	v50 = (tBoxMax[2] - tBoxMin[2]) * 0.5f;
	v18 = tV[0] * 0.5f;
	v19 = tV[1] * 0.5f;
	v20 = tV[2] * 0.5f;
	v21 = tQ[0] + v18;
	v22 = tQ[1] + v19;
	v23 = tQ[2] + v20;
	v39 = v21 - v27;
	v40 = v22 - v28;
	v41 = v23 - v29;
	v30 = fabsf(v18 * 1.0f + v19 * 0.0f + v20 * 0.0f);
	v24 = fabsf(v39 * 1.0f + v40 * 0.0f + v41 * 0.0f);
	v42 = v48 + v30;
	if (v42 < v24)
		return 0;
	v31 = fabsf(v18 * v33 + v19 * v34 + v20 * v35);
	v25 = fabsf(v39 * v33 + v40 * v34 + v41 * v35);
	v43 = v49 + v31;
	if (v43 < v25)
		return 0;
	v32 = fabsf(v18 * v36 + v19 * v37 + v20 * v38);
	v26 = fabsf(v39 * v36 + v40 * v37 + v41 * v38);
	v44 = v50 + v32;
	if (v44 < v26)
		return 0;
	v51 = v19 * v41 - v20 * v40;
	v52 = v20 * v39 - v18 * v41;
	v53 = v18 * v40 - v19 * v39;
	v15 = fabsf(v51 * 1.0f + v52 * 0.0f + v53 * 0.0f);
	v45 = v49 * v32 + v50 * v31;
	if (v45 < v15)
		return 0;
	v16 = fabsf(v51 * v33 + v52 * v34 + v53 * v35);
	v46 = v48 * v32 + v50 * v30;
	if (v46 < v16)
		return 0;
	v17 = fabsf(v51 * v36 + v52 * v37 + v53 * v38);
	v47 = v48 * v31 + v49 * v30;
	return v47 >= v17;
}

BOOL GXD::CheckCollisionForWorldTrisBox(WORLDTRIS_FOR_GXD* tWorldTris, float tBoxMin[3], float tBoxMax[3])
{
	float rkOrigin[3] = { 0 };
	float rkD[3] = { 0 };
	float akAxis[3][3] = { {0} };
	float rkAxis[3] = { 0 };
	float rfMax;
	float rfMin;
	int i;
	float nfMax;
	int j;
	float nfMin;
	float nkV[3][3] = { {0} };
	float akV[3][3] = { {0} };
	float afExtent[3] = { 0 };

	if (
		tBoxMin[0] <= tWorldTris->mVertex[0].mV[0] && tBoxMax[0] >= tWorldTris->mVertex[0].mV[0] &&
		tBoxMin[1] <= tWorldTris->mVertex[0].mV[1] && tBoxMax[1] >= tWorldTris->mVertex[0].mV[1] &&
		tBoxMin[2] <= tWorldTris->mVertex[0].mV[2] && tBoxMax[2] >= tWorldTris->mVertex[0].mV[2] ||
		tBoxMin[0] <= tWorldTris->mVertex[1].mV[0] && tBoxMax[0] >= tWorldTris->mVertex[1].mV[0] &&
		tBoxMin[1] <= tWorldTris->mVertex[1].mV[1] && tBoxMax[1] >= tWorldTris->mVertex[1].mV[1] &&
		tBoxMin[2] <= tWorldTris->mVertex[1].mV[2] && tBoxMax[2] >= tWorldTris->mVertex[1].mV[2] ||
		tBoxMin[0] <= tWorldTris->mVertex[2].mV[0] && tBoxMax[0] >= tWorldTris->mVertex[2].mV[0] &&
		tBoxMin[1] <= tWorldTris->mVertex[2].mV[1] && tBoxMax[1] >= tWorldTris->mVertex[2].mV[1] &&
		tBoxMin[2] <= tWorldTris->mVertex[2].mV[2] && tBoxMax[2] >= tWorldTris->mVertex[2].mV[2]
		)
	{
		return 1;
	}

	D3DXVECTOR3 v17 = D3DXVECTOR3(tWorldTris->mVertex[0].mV);
	D3DXVECTOR3 v13 = D3DXVECTOR3(tWorldTris->mVertex[1].mV);
	D3DXVECTOR3 v21 = D3DXVECTOR3(tWorldTris->mVertex[2].mV);

	D3DXVECTOR3 v24 = D3DXVECTOR3();
	D3DXVECTOR3 v9 = D3DXVECTOR3();
	D3DXVECTOR3 v11 = D3DXVECTOR3();

	D3DXVec3Maximize(&v24, (const D3DXVECTOR3*)&v17, (const D3DXVECTOR3*)&v13);
	D3DXVec3Maximize(&v9, (const D3DXVECTOR3*)&v24, (const D3DXVECTOR3*)&v21);
	D3DXVec3Minimize(&v24, (const D3DXVECTOR3*)&v17, (const D3DXVECTOR3*)&v13);
	D3DXVec3Minimize(&v11, (const D3DXVECTOR3*)&v24, (const D3DXVECTOR3*)&v21);

	if (tBoxMax[0] < v11.x || tBoxMin[0] > v9.x || tBoxMax[1] < v11.y || tBoxMin[1] > v9.y || tBoxMax[2] < v11.z || tBoxMin[2] > v9.z)
		return 0;

	memcpy(akV[0], tWorldTris->mVertex[0].mV, sizeof(tWorldTris->mVertex[0].mV));
	memcpy(akV[1], tWorldTris->mVertex[1].mV, sizeof(tWorldTris->mVertex[1].mV));
	memcpy(akV[2], tWorldTris->mVertex[2].mV, sizeof(tWorldTris->mVertex[2].mV));
	rkOrigin[0] = (tBoxMin[0] + tBoxMax[0]) * 0.5f;
	rkOrigin[1] = (tBoxMin[1] + tBoxMax[1]) * 0.5f;
	rkOrigin[2] = (tBoxMin[2] + tBoxMax[2]) * 0.5f;
	akAxis[0][0] = 1.0f;
	akAxis[0][1] = 0.0f;
	akAxis[0][2] = 0.0f;
	akAxis[1][0] = 0.0f;
	akAxis[1][1] = 1.0f;
	akAxis[1][2] = 0.0f;
	akAxis[2][0] = 0.0f;
	akAxis[2][1] = 0.0f;
	akAxis[2][2] = 1.0f;
	afExtent[0] = (tBoxMax[0] - tBoxMin[0]) * 0.5f;
	afExtent[1] = (tBoxMax[1] - tBoxMin[1]) * 0.5f;
	afExtent[2] = (tBoxMax[2] - tBoxMin[2]) * 0.5f;
	nkV[0][0] = akV[1][0] - akV[0][0];
	nkV[0][1] = akV[1][1] - akV[0][1];
	nkV[0][2] = akV[1][2] - akV[0][2];
	nkV[1][0] = akV[2][0] - akV[1][0];
	nkV[1][1] = akV[2][1] - akV[1][1];
	nkV[1][2] = akV[2][2] - akV[1][2];
	nkV[2][0] = akV[0][0] - akV[2][0];
	nkV[2][1] = akV[0][1] - akV[2][1];
	nkV[2][2] = akV[0][2] - akV[2][2];
	rkD[0] = nkV[0][1] * nkV[1][2] - nkV[0][2] * nkV[1][1];
	rkD[1] = nkV[0][2] * nkV[1][0] - nkV[0][0] * nkV[1][2];
	rkD[2] = nkV[0][0] * nkV[1][1] - nkV[0][1] * nkV[1][0];
	TrisProjection(rkD, akV, &rfMin, &rfMax);
	BoxProjection(rkD, rkOrigin, akAxis, afExtent, &nfMin, &nfMax);
	if (nfMax < rfMin || nfMin > rfMax)
		return 0;
	for (i = 0; i < 3; ++i)
	{
		TrisProjection(akAxis[i], akV, &rfMin, &rfMax);
		BoxProjection(akAxis[i], rkOrigin, akAxis, afExtent, &nfMin, &nfMax);
		if (nfMax < rfMin || nfMin > rfMax)
			return 0;
	}
	for (i = 0; i < 3; ++i)
	{
		for (j = 0; j < 3; ++j)
		{
			rkAxis[0] = akAxis[i][1] * nkV[j][2] - akAxis[i][2] * nkV[j][1];
			rkAxis[1] = akAxis[i][2] * nkV[j][0] - akAxis[i][0] * nkV[j][2];
			rkAxis[2] = akAxis[i][0] * nkV[j][1] - akAxis[i][1] * nkV[j][0];
			TrisProjection(rkAxis, akV, &rfMin, &rfMax);
			BoxProjection(rkAxis, rkOrigin, akAxis, afExtent, &nfMin, &nfMax);
			if (nfMax < rfMin || nfMin > rfMax)
				return 0;
		}
	}
	return 1;
}

BOOL GXD::CheckCollisionForBoxBox(float tBoxMin01[3], float tBoxMax01[3], float tBoxMin02[3], float tBoxMax02[3])
{
	return tBoxMin01[0] <= tBoxMax02[0] && tBoxMin01[1] <= tBoxMax02[1] && tBoxMin01[2] <= tBoxMax02[2] && tBoxMax01[0] >= tBoxMin02[0] && tBoxMax01[1] >= tBoxMin02[1] && tBoxMax01[2] >= tBoxMin02[2];
	//return tBoxMax02[0] >= tBoxMin01[0] && tBoxMax02[1] >= tBoxMin01[1] && tBoxMax02[2] >= tBoxMin01[2] && tBoxMin02[0] <= tBoxMax01[0] && tBoxMin02[1] <= tBoxMax01[1] && tBoxMin02[2] <= tBoxMax01[2];
}

BOOL GXD::CheckCollisionForMouseBox(int tX, int tY, float tBoxMin[3], float tBoxMax[3])
{
	float tV[3] = {};
	float tQ[3] = {};

	D3DXMATRIX x;
	D3DXMatrixIdentity(&x);

	tQ[0] = mCameraEye.x;
	tQ[1] = mCameraEye.y;
	tQ[2] = mCameraEye.z;
	tV[0] = (tX * 2.0f / mViewport.Width - 1.0f) / mPerspectiveMatrix._11;
	tV[1] = (tY * -2.0f / mViewport.Height + 1.0f) / mPerspectiveMatrix._22;
	tV[2] = 1.0f;
	D3DXVec3TransformNormal((D3DXVECTOR3*)tV, (D3DXVECTOR3*)tV, &mBillboardMatrixInfoForAll);
	return CheckCollisionForRayBox(tQ, tV, tBoxMin, tBoxMax);
}

BOOL GXD::CheckCollisionForRayMS(float tQ[3], float tV[3], MESHSIZE_FOR_GXD* tMeshSize)
{
	float v8;
	float v9;
	float v10;
	float v11;
	float v12;
	float v13;
	float v14;
	float v15;
	float v16;
	float tCenter[3];
	float v18;
	float v19;
	float v20;
	float tAxis0[3];
	float tAxis1[3];
	float tAxis2[3];
	float v24;
	float v25;
	float v26;
	float v27;
	float v28;
	float v29;
	float v30;
	float tExtent[3];
	float v32;
	float v33;
	float v34;

	memcpy(tAxis0, tMeshSize->mAxis[0], sizeof(tAxis0));
	memcpy(tAxis1, tMeshSize->mAxis[1], sizeof(tAxis1));
	memcpy(tAxis2, tMeshSize->mAxis[2], sizeof(tAxis2));
	memcpy(tExtent, tMeshSize->mExtent, sizeof(tExtent));
	memcpy(tCenter, tMeshSize->mCenter, sizeof(tCenter));
	v24 = tQ[0] - tCenter[0];
	v25 = tQ[1] - tCenter[1];
	v26 = tQ[2] - tCenter[2];
	v28 = tV[0] * tAxis0[0] + tV[1] * tAxis0[1] + tV[2] * tAxis0[2];
	v18 = fabsf(v28);
	v14 = v24 * tAxis0[0] + v25 * tAxis0[1] + v26 * tAxis0[2];
	v11 = fabsf(v14);
	if (tExtent[0] < v11 && v14 * v28 >= 0.0f)
		return 0;
	v29 = tV[0] * tAxis1[0] + tV[1] * tAxis1[1] + tV[2] * tAxis1[2];
	v19 = fabsf(v29);
	v15 = v24 * tAxis1[0] + v25 * tAxis1[1] + v26 * tAxis1[2];
	v12 = fabsf(v15);
	if (tExtent[1] < v12 && v15 * v29 >= 0.0f)
		return 0;
	v30 = tV[0] * tAxis2[0] + tV[1] * tAxis2[1] + tV[2] * tAxis2[2];
	v20 = fabsf(v30);
	v16 = v24 * tAxis2[0] + v25 * tAxis2[1] + v26 * tAxis2[2];
	v13 = fabsf(v16);
	if (tExtent[2] < v13 && v16 * v30 >= 0.0f)
		return 0;
	v32 = tV[1] * v26 - tV[2] * v25;
	v33 = tV[2] * v24 - tV[0] * v26;
	v34 = tV[0] * v25 - tV[1] * v24;
	v8 = fabsf(v32 * tAxis0[0] + v33 * tAxis0[1] + v34 * tAxis0[2]);
	v27 = tExtent[1] * v20 + tExtent[2] * v19;
	if (v27 < v8)
		return 0;
	v9 = fabsf(v32 * tAxis1[0] + v33 * tAxis1[1] + v34 * tAxis1[2]);
	v27 = tExtent[0] * v20 + tExtent[2] * v18;
	if (v27 < v9)
		return 0;
	v10 = fabsf(v32 * tAxis2[0] + v33 * tAxis2[1] + v34 * tAxis2[2]);
	v27 = tExtent[0] * v19 + tExtent[1] * v18;
	return v27 >= v10;
}

BOOL GXD::CheckCollisionForSegmentMS(float tQ[3], float tV[3], MESHSIZE_FOR_GXD* tMeshSize)
{
	float v5;
	float v6;
	float v7;
	float v8;
	float v9;
	float v10;
	float v11;
	float v12;
	float v13;
	float v14;
	float v15;
	float v16;
	float v17;
	float v18;
	float v19;
	float v20;
	float v21;
	float v22;
	float v23;
	float v24;
	float v25;
	float tCenter[3];
	float v27;
	float v28;
	float v29;
	float tAxis0[3];
	float tAxis1[3];
	float tAxis2[3];
	float v33;
	float v34;
	float v35;
	float v36;
	float tExtent[3];
	float v38;
	float v39;
	float v40;

	memcpy(tAxis0, tMeshSize->mAxis[0], sizeof(tAxis0));
	memcpy(tAxis1, tMeshSize->mAxis[1], sizeof(tAxis1));
	memcpy(tAxis2, tMeshSize->mAxis[2], sizeof(tAxis2));
	memcpy(tExtent, tMeshSize->mExtent, sizeof(tExtent));
	memcpy(tCenter, tMeshSize->mCenter, sizeof(tCenter));
	v17 = tV[0] * 0.5f;
	v18 = tV[1] * 0.5f;
	v19 = tV[2] * 0.5f;
	v20 = tQ[0] + v17;
	v21 = tQ[1] + v18;
	v22 = tQ[2] + v19;
	v33 = v20 - tCenter[0];
	v34 = v21 - tCenter[1];
	v35 = v22 - tCenter[2];
	v13 = v17 * tAxis0[0] + v18 * tAxis0[1] + v19 * tAxis0[2];
	v27 = fabsf(v13);
	v12 = v33 * tAxis0[0] + v34 * tAxis0[1] + v35 * tAxis0[2];
	v23 = fabsf(v12);
	v36 = tExtent[0] + v27;
	if (v36 < v23)
		return 0;
	v11 = v17 * tAxis1[0] + v18 * tAxis1[1] + v19 * tAxis1[2];
	v28 = fabsf(v11);
	v10 = v33 * tAxis1[0] + v34 * tAxis1[1] + v35 * tAxis1[2];
	v24 = fabsf(v10);
	v36 = tExtent[1] + v28;
	if (v36 < v24)
		return 0;
	v9 = v17 * tAxis2[0] + v18 * tAxis2[1] + v19 * tAxis2[2];
	v29 = fabsf(v9);
	v8 = v33 * tAxis2[0] + v34 * tAxis2[1] + v35 * tAxis2[2];
	v25 = fabsf(v8);
	v36 = tExtent[2] + v29;
	if (v36 < v25)
		return 0;
	v38 = v18 * v35 - v19 * v34;
	v39 = v19 * v33 - v17 * v35;
	v40 = v17 * v34 - v18 * v33;
	v7 = v38 * tAxis0[0] + v39 * tAxis0[1] + v40 * tAxis0[2];
	v14 = fabsf(v7);
	v36 = tExtent[1] * v29 + tExtent[2] * v28;
	if (v36 < v14)
		return 0;
	v6 = v38 * tAxis1[0] + v39 * tAxis1[1] + v40 * tAxis1[2];
	v15 = fabsf(v6);
	v36 = tExtent[0] * v29 + tExtent[2] * v27;
	if (v36 < v15)
		return 0;
	v5 = v38 * tAxis2[0] + v39 * tAxis2[1] + v40 * tAxis2[2];
	v16 = fabsf(v5);
	v36 = tExtent[0] * v28 + tExtent[1] * v27;
	return v36 >= v16;
}

BOOL GXD::CheckCollisionForWorldTrisMS(WORLDTRIS_FOR_GXD* tWorldTris, MESHSIZE_FOR_GXD* tMeshSize)
{
	float rkOrigin[3] = { 0 };
	float rkD[3] = { 0 };
	float akAxis[3][3] = { {0} };
	float rkAxis[3] = { 0 };
	float rfMax;
	float rfMin;
	int i;
	float v12;
	int j;
	float v14;
	float v15[3][3] = { {0} };
	float akV[3][3] = { {0} };
	float afExtent[3] = { 0 };

	memcpy(akV[0], tWorldTris->mVertex[0].mV, sizeof(akV[0]));
	memcpy(akV[1], tWorldTris->mVertex[1].mV, sizeof(akV[1]));
	memcpy(akV[2], tWorldTris->mVertex[2].mV, sizeof(akV[2]));
	memcpy(akAxis[0], tMeshSize->mAxis[0], sizeof(akAxis[0]));
	memcpy(akAxis[1], tMeshSize->mAxis[1], sizeof(akAxis[1]));
	memcpy(akAxis[2], tMeshSize->mAxis[2], sizeof(akAxis[2]));
	memcpy(afExtent, tMeshSize->mExtent, sizeof(afExtent));
	memcpy(rkOrigin, tMeshSize->mCenter, sizeof(rkOrigin));
	v15[0][0] = akV[1][0] - akV[0][0];
	v15[0][1] = akV[1][1] - akV[0][1];
	v15[0][2] = akV[1][2] - akV[0][2];
	v15[1][0] = akV[2][0] - akV[1][0];
	v15[1][1] = akV[2][1] - akV[1][1];
	v15[1][2] = akV[2][2] - akV[1][2];
	v15[2][0] = akV[0][0] - akV[2][0];
	v15[2][1] = akV[0][1] - akV[2][1];
	v15[2][2] = akV[0][2] - akV[2][2];
	rkD[0] = v15[0][1] * v15[1][2] - v15[0][2] * v15[1][1];
	rkD[1] = v15[0][2] * v15[1][0] - v15[0][0] * v15[1][2];
	rkD[2] = v15[0][0] * v15[1][1] - v15[0][1] * v15[1][0];
	TrisProjection(rkD, akV, &rfMin, &rfMax);
	BoxProjection(rkD, rkOrigin, akAxis, afExtent, &v14, &v12);
	if (v12 < rfMin || v14 > rfMax)
		return 0;
	for (i = 0; i < 3; ++i)
	{
		TrisProjection(akAxis[i], akV, &rfMin, &rfMax);
		BoxProjection(akAxis[i], rkOrigin, akAxis, afExtent, &v14, &v12);
		if (v12 < rfMin || v14 > rfMax)
			return 0;
	}
	for (i = 0; i < 3; ++i)
	{
		for (j = 0; j < 3; ++j)
		{
			rkAxis[0] = akAxis[i][1] * v15[j][2] - akAxis[i][2] * v15[j][1];
			rkAxis[1] = akAxis[i][2] * v15[j][0] - akAxis[i][0] * v15[j][2];
			rkAxis[2] = akAxis[i][0] * v15[j][1] - akAxis[i][1] * v15[j][0];
			TrisProjection(rkAxis, akV, &rfMin, &rfMax);
			BoxProjection(rkAxis, rkOrigin, akAxis, afExtent, &v14, &v12);
			if (v12 < rfMin || v14 > rfMax)
				return 0;
		}
	}
	return 1;
}

BOOL GXD::CheckCollisionForMSMS(MESHSIZE_FOR_GXD* tMeshSize01, MESHSIZE_FOR_GXD* tMeshSize02)
{
	float v4;
	float v5;
	float v6;
	float v7;
	float v8;
	float v9;
	float v10;
	float v11;
	float v12;
	float v13;
	float v14;
	float v15;
	float v16;
	float v17;
	float v18;
	float v19;
	float v20;
	float v21;
	float v22;
	float v23;
	float v24;
	float tAxis10[3] = { 0 };
	float tAxis11[3] = { 0 };
	float tAxis12[3] = { 0 };
	float v28;
	float v29;
	float v30;
	float v31;
	float v32;
	float tCenter[3] = { 0 };
	float tAxis20[3] = { 0 };
	float tAxis21[3] = { 0 };
	float tAxis22[3] = { 0 };
	float* tExtent02;
	float v40;
	float* tExtent01;
	float v42;
	float v43;
	float v44;
	float v45;
	float v46;
	float v47;
	float v48;
	float v49;
	float v50;
	float v51;

	if (
		(tMeshSize01->mRadius + tMeshSize02->mRadius) * (tMeshSize01->mRadius + tMeshSize02->mRadius) <
		(tMeshSize01->mCenter[0] - tMeshSize02->mCenter[0]) * (tMeshSize01->mCenter[0] - tMeshSize02->mCenter[0]) +
		(tMeshSize01->mCenter[1] - tMeshSize02->mCenter[1]) * (tMeshSize01->mCenter[1] - tMeshSize02->mCenter[1]) +
		(tMeshSize01->mCenter[2] - tMeshSize02->mCenter[2]) * (tMeshSize01->mCenter[2] - tMeshSize02->mCenter[2]))
		return 0;
	tExtent01 = tMeshSize01->mExtent;
	tExtent02 = tMeshSize02->mExtent;
	memcpy(tAxis10, tMeshSize01->mAxis[0], sizeof(tAxis10));
	memcpy(tAxis11, tMeshSize01->mAxis[1], sizeof(tAxis11));
	memcpy(tAxis12, tMeshSize01->mAxis[2], sizeof(tAxis12));
	memcpy(tAxis20, tMeshSize02->mAxis[0], sizeof(tAxis20));
	memcpy(tAxis21, tMeshSize02->mAxis[1], sizeof(tAxis21));
	memcpy(tAxis22, tMeshSize02->mAxis[2], sizeof(tAxis22));
	tCenter[0] = tMeshSize02->mCenter[0] - tMeshSize01->mCenter[0];
	tCenter[1] = tMeshSize02->mCenter[1] - tMeshSize01->mCenter[1];
	tCenter[2] = tMeshSize02->mCenter[2] - tMeshSize01->mCenter[2];
	v42 = tAxis10[0] * tAxis20[0] + tAxis10[1] * tAxis20[1] + tAxis10[2] * tAxis20[2];
	v43 = tAxis10[0] * tAxis21[0] + tAxis10[1] * tAxis21[1] + tAxis10[2] * tAxis21[2];
	v44 = tAxis10[0] * tAxis22[0] + tAxis10[1] * tAxis22[1] + tAxis10[2] * tAxis22[2];
	v29 = tAxis10[0] * tCenter[0] + tAxis10[1] * tCenter[1] + tAxis10[2] * tCenter[2];
	v16 = fabsf(v42);
	v17 = fabsf(v43);
	v18 = fabsf(v44);
	v32 = fabsf(v29);
	v51 = tExtent02[0] * v16 + tExtent02[1] * v17 + tExtent02[2] * v18;
	v28 = tExtent01[0] + v51;
	if (v28 < v32)
		return 0;
	v45 = tAxis11[0] * tAxis20[0] + tAxis11[1] * tAxis20[1] + tAxis11[2] * tAxis20[2];
	v46 = tAxis11[0] * tAxis21[0] + tAxis11[1] * tAxis21[1] + tAxis11[2] * tAxis21[2];
	v47 = tAxis11[0] * tAxis22[0] + tAxis11[1] * tAxis22[1] + tAxis11[2] * tAxis22[2];
	v30 = tAxis11[0] * tCenter[0] + tAxis11[1] * tCenter[1] + tAxis11[2] * tCenter[2];
	v19 = fabsf(v45);
	v20 = fabsf(v46);
	v21 = fabsf(v47);
	v32 = fabsf(v30);
	v51 = tExtent02[0] * v19 + tExtent02[1] * v20 + tExtent02[2] * v21;
	v28 = tExtent01[1] + v51;
	if (v28 < v32)
		return 0;
	v48 = tAxis12[0] * tAxis20[0] + tAxis12[1] * tAxis20[1] + tAxis12[2] * tAxis20[2];
	v49 = tAxis12[0] * tAxis21[0] + tAxis12[1] * tAxis21[1] + tAxis12[2] * tAxis21[2];
	v50 = tAxis12[0] * tAxis22[0] + tAxis12[1] * tAxis22[1] + tAxis12[2] * tAxis22[2];
	v31 = tAxis12[0] * tCenter[0] + tAxis12[1] * tCenter[1] + tAxis12[2] * tCenter[2];
	v22 = fabsf(v48);
	v23 = fabsf(v49);
	v24 = fabsf(v50);
	v32 = fabsf(v31);
	v51 = tExtent02[0] * v22 + tExtent02[1] * v23 + tExtent02[2] * v24;
	v28 = tExtent01[2] + v51;
	if (v28 < v32)
		return 0;
	v15 = tAxis20[0] * tCenter[0] + tAxis20[1] * tCenter[1] + tAxis20[2] * tCenter[2];
	v32 = fabsf(v15);
	v40 = tExtent01[0] * v16 + tExtent01[1] * v19 + tExtent01[2] * v22;
	v28 = v40 + tExtent02[0];
	if (v28 < v32)
		return 0;
	v14 = tAxis21[0] * tCenter[0] + tAxis21[1] * tCenter[1] + tAxis21[2] * tCenter[2];
	v32 = fabsf(v14);
	v40 = tExtent01[0] * v17 + tExtent01[1] * v20 + tExtent01[2] * v23;
	v28 = v40 + tExtent02[1];
	if (v28 < v32)
		return 0;
	v13 = tAxis22[0] * tCenter[0] + tAxis22[1] * tCenter[1] + tAxis22[2] * tCenter[2];
	v32 = fabsf(v13);
	v40 = tExtent01[0] * v18 + tExtent01[1] * v21 + tExtent01[2] * v24;
	v28 = v40 + tExtent02[2];
	if (v28 < v32)
		return 0;
	v12 = v31 * v45 - v30 * v48;
	v32 = fabsf(v12);
	v40 = tExtent01[1] * v22 + tExtent01[2] * v19;
	v51 = tExtent02[1] * v18 + tExtent02[2] * v17;
	v28 = v40 + v51;
	if (v28 < v32)
		return 0;
	v11 = v31 * v46 - v30 * v49;
	v32 = fabsf(v11);
	v40 = tExtent01[1] * v23 + tExtent01[2] * v20;
	v51 = tExtent02[0] * v18 + tExtent02[2] * v16;
	v28 = v40 + v51;
	if (v28 < v32)
		return 0;
	v10 = v31 * v47 - v30 * v50;
	v32 = fabsf(v10);
	v40 = tExtent01[1] * v24 + tExtent01[2] * v21;
	v51 = tExtent02[0] * v17 + tExtent02[1] * v16;
	v28 = v40 + v51;
	if (v28 < v32)
		return 0;
	v9 = v29 * v48 - v31 * v42;
	v32 = fabsf(v9);
	v40 = tExtent01[0] * v22 + tExtent01[2] * v16;
	v51 = tExtent02[1] * v21 + tExtent02[2] * v20;
	v28 = v40 + v51;
	if (v28 < v32)
		return 0;
	v8 = v29 * v49 - v31 * v43;
	v32 = fabsf(v8);
	v40 = tExtent01[0] * v23 + tExtent01[2] * v17;
	v51 = tExtent02[0] * v21 + tExtent02[2] * v19;
	v28 = v40 + v51;
	if (v28 < v32)
		return 0;
	v7 = v29 * v50 - v31 * v44;
	v32 = fabsf(v7);
	v40 = tExtent01[0] * v24 + tExtent01[2] * v18;
	v51 = tExtent02[0] * v20 + tExtent02[1] * v19;
	v28 = v40 + v51;
	if (v28 < v32)
		return 0;
	v6 = v30 * v42 - v29 * v45;
	v32 = fabsf(v6);
	v40 = tExtent01[0] * v19 + tExtent01[1] * v16;
	v51 = tExtent02[1] * v24 + tExtent02[2] * v23;
	v28 = v40 + v51;
	if (v28 < v32)
		return 0;
	v5 = v30 * v43 - v29 * v46;
	v32 = fabsf(v5);
	v40 = tExtent01[0] * v20 + tExtent01[1] * v17;
	v51 = tExtent02[0] * v24 + tExtent02[2] * v22;
	v28 = v40 + v51;
	if (v28 < v32)
		return 0;
	v4 = v30 * v44 - v29 * v47;
	v32 = fabsf(v4);
	v40 = tExtent01[0] * v21 + tExtent01[1] * v18;
	v51 = tExtent02[0] * v23 + tExtent02[1] * v22;
	v28 = v40 + v51;
	return v28 >= v32;
}

BOOL GXD::CheckCollisionForMouseMS(int tX, int tY, MESHSIZE_FOR_GXD* tMeshSize)
{
	float tV[3] = { 0 };
	float tQ[3] = { 0 };

	tQ[0] = mCameraEye.x;
	tQ[1] = mCameraEye.y;
	tQ[2] = mCameraEye.z;
	tV[0] = (tX * 2.0f / mViewport.Width - 1.0f) / mPerspectiveMatrix._11;
	tV[1] = (tY * -2.0f / mViewport.Height + 1.0f) / mPerspectiveMatrix._22;
	tV[2] = 1.0f;
	D3DXVec3TransformNormal((D3DXVECTOR3*)tV, (D3DXVECTOR3*)tV, &mBillboardMatrixInfoForAll);
	return CheckCollisionForRayMS(tQ, tV, tMeshSize);
}

BOOL GXD::CheckCollisionForSphereSphere(float tCenter01[3], float tRadius01, float tCenter02[3], float tRadius02)
{
	return
		(tRadius01 + tRadius02) * (tRadius01 + tRadius02) >=
		(tCenter01[0] - tCenter02[0]) * (tCenter01[0] - tCenter02[0]) +
		(tCenter01[1] - tCenter02[1]) * (tCenter01[1] - tCenter02[1]) +
		(tCenter01[2] - tCenter02[2]) * (tCenter01[2] - tCenter02[2]);
}

BOOL GXD::GetCompressSize(DWORD tOriginalSize, BYTE* tOriginal, DWORD* tCompressSize)
{
	int result;
	BYTE* lpMem;
	DWORD dwBytes;

	dwBytes = mFCompressBound(tOriginalSize);
	lpMem = mem::alloc<BYTE*>(dwBytes);
	if (!lpMem)
		return 0;
	result = mFCompress(lpMem, &dwBytes, tOriginal, tOriginalSize, Z_BEST_COMPRESSION) == Z_OK;
	*tCompressSize = dwBytes;
	mem::release(&lpMem);
	return result;
}

BOOL GXD::Compress(DWORD tOriginalSize, BYTE* tOriginal, DWORD tCompressSize, BYTE* tCompress)
{
	return mFCompress(tCompress, &tCompressSize, tOriginal, tOriginalSize, Z_BEST_COMPRESSION) == Z_OK;
}

BOOL GXD::Decompress(DWORD tCompressSize, BYTE* tCompress, DWORD tOriginalSize, BYTE* tOriginal)
{
	return mFUncompress(tOriginal, &tOriginalSize, tCompress, tCompressSize) == Z_OK;
}

void GXD::ChangeFilterTextureSize(UINT Width, UINT Height)
{
	BOOL err = TRUE;

	if (!mCheckValidFilter)
		return;

	SAFE_RELEASE(mFilterSurface[0]);
	SAFE_RELEASE(mFilterTexture[0]);
	SAFE_RELEASE(mFilterSurface[1]);
	SAFE_RELEASE(mFilterTexture[1]);

	mTextureOptionWidth = Width;
	mTextureOptionHeight = Height;

	if (FAILED(D3DXCreateTexture(mGraphicDevice, Width, Height, 1u, 1u, D3DFMT_X8R8G8B8, D3DPOOL_DEFAULT, &mFilterTexture[0])))
		goto RET;
	if (FAILED(mFilterTexture[0]->GetSurfaceLevel(0, &mFilterSurface[0])))
		goto RET;
	if (FAILED(D3DXCreateTexture(mGraphicDevice, Width, Height, 1u, 1u, D3DFMT_X8R8G8B8, D3DPOOL_DEFAULT, &mFilterTexture[1])))
		goto RET;
	if (FAILED(mFilterTexture[1]->GetSurfaceLevel(0, &mFilterSurface[1])))
		goto RET;

	err = FALSE;

RET:
	if (err)
	{
		SAFE_RELEASE(mFilterSurface[0]);
		SAFE_RELEASE(mFilterTexture[0]);
		SAFE_RELEASE(mFilterSurface[1]);
		SAFE_RELEASE(mFilterTexture[1]);
	}
}

//void GXD::ProcessForFilter(IDirect3DSurface9* a2, IDirect3DSurface9* a3, IDirect3DSurface9* a4)
//{
//}

void GXD::UpdateForInputSystem(BOOL tApplicationActive)
{
	if (!tApplicationActive)
	{
		mKeyboard->Unacquire();
		mKeyboardBufferedDataNum = 0;
		return;
	}
	mKeyboard->Acquire();
	memset(mKeyboardImmediateData, 0, sizeof(mKeyboardImmediateData));
	mKeyboard->GetDeviceState(sizeof(mKeyboardImmediateData), mKeyboardImmediateData);
	mKeyboardBufferedDataNum = 32;
	mKeyboard->GetDeviceData(20, mKeyboardBufferedData, &mKeyboardBufferedDataNum, 0);
}

BOOL GXD::WorldCoordToScreenCoord(float tCoord[3], int* tX, int* tY)
{
	if (!CheckPointInFrustumWithoutFarPlane(tCoord))
		return 0;

	D3DXMATRIX pOut, pM;

	D3DXMatrixMultiply(&pOut, &mViewMatrix, &mPerspectiveMatrix);
	D3DXMatrixMultiply(&pM, &pOut, &mViewportMatrix);

	D3DXVec3TransformCoord((D3DXVECTOR3*)tCoord, (D3DXVECTOR3*)tCoord, &pM);

	float x = roundf(tCoord[0]);
	float y = roundf(tCoord[1]);
	if (x - x >= 0.5f)
		x += 1.0f;
	*tX = static_cast<int>(x);

	if (y - y >= 0.5f)
		y += 1.0f;
	*tY = static_cast<int>(y);

	BOOL result = 1;

	return result;
}

void GXD::SetBrightness(int tSort, D3DLIGHT9* light)
{
	switch (tSort)
	{
	case 1:
		mLight.Ambient.r = light->Ambient.r * 0.4f;//0.4000000059604645;
		mLight.Ambient.g = light->Ambient.g * 0.4f;//0.4000000059604645;
		mLight.Ambient.b = light->Ambient.b * 0.4f;//0.4000000059604645;
		mLight.Ambient.a = light->Ambient.a;
		mLight.Diffuse.r = light->Diffuse.r * 0.4f;//0.4000000059604645;
		mLight.Diffuse.g = light->Diffuse.g * 0.4f;//0.4000000059604645;
		mLight.Diffuse.b = light->Diffuse.b * 0.4f;//0.4000000059604645;
		mLight.Diffuse.a = light->Diffuse.a;
		mLight.Specular.r = light->Specular.r * 0.4f;//0.4000000059604645;
		mLight.Specular.g = light->Specular.g * 0.4f;//0.4000000059604645;
		mLight.Specular.b = light->Specular.b * 0.4f;//0.4000000059604645;
		mLight.Specular.a = light->Specular.a;
		break;
	case 2:
		mLight.Ambient.r = light->Ambient.r * 0.6f;//0.6000000238418579;
		mLight.Ambient.g = light->Ambient.g * 0.6f;//0.6000000238418579;
		mLight.Ambient.b = light->Ambient.b * 0.6f;//0.6000000238418579;
		mLight.Ambient.a = light->Ambient.a;
		mLight.Diffuse.r = light->Diffuse.r * 0.6f;//0.6000000238418579;
		mLight.Diffuse.g = light->Diffuse.g * 0.6f;//0.6000000238418579;
		mLight.Diffuse.b = light->Diffuse.b * 0.6f;//0.6000000238418579;
		mLight.Diffuse.a = light->Diffuse.a;
		mLight.Specular.r = light->Specular.r * 0.6f;//0.6000000238418579;
		mLight.Specular.g = light->Specular.g * 0.6f;//0.6000000238418579;
		mLight.Specular.b = light->Specular.b * 0.6f;//0.6000000238418579;
		mLight.Specular.a = light->Specular.a;
		break;
	case 3:
		mLight.Ambient.r = light->Ambient.r * 0.8f;//0.800000011920929;
		mLight.Ambient.g = light->Ambient.g * 0.8f;//0.800000011920929;
		mLight.Ambient.b = light->Ambient.b * 0.8f;//0.800000011920929;
		mLight.Ambient.a = light->Ambient.a;
		mLight.Diffuse.r = light->Diffuse.r * 0.8f;//0.800000011920929;
		mLight.Diffuse.g = light->Diffuse.g * 0.8f;//0.800000011920929;
		mLight.Diffuse.b = light->Diffuse.b * 0.8f;//0.800000011920929;
		mLight.Diffuse.a = light->Diffuse.a;
		mLight.Specular.r = light->Specular.r * 0.8f;//0.800000011920929;
		mLight.Specular.g = light->Specular.g * 0.8f;//0.800000011920929;
		mLight.Specular.b = light->Specular.b * 0.8f;//0.800000011920929;
		mLight.Specular.a = light->Specular.a;
		break;
	case 4:
		mLight.Ambient.r = light->Ambient.r * 1.0f;
		mLight.Ambient.g = light->Ambient.g * 1.0f;
		mLight.Ambient.b = light->Ambient.b * 1.0f;
		mLight.Ambient.a = light->Ambient.a;
		mLight.Diffuse.r = light->Diffuse.r * 1.0f;
		mLight.Diffuse.g = light->Diffuse.g * 1.0f;
		mLight.Diffuse.b = light->Diffuse.b * 1.0f;
		mLight.Diffuse.a = light->Diffuse.a;
		mLight.Specular.r = light->Specular.r * 1.0f;
		mLight.Specular.g = light->Specular.g * 1.0f;
		mLight.Specular.b = light->Specular.b * 1.0f;
		mLight.Specular.a = light->Specular.a;
		break;
	case 5:
		mLight.Ambient.r = light->Ambient.r * 1.2f;//1.200000047683716;
		mLight.Ambient.g = light->Ambient.g * 1.2f;//1.200000047683716;
		mLight.Ambient.b = light->Ambient.b * 1.2f;//1.200000047683716;
		mLight.Ambient.a = light->Ambient.a;
		mLight.Diffuse.r = light->Diffuse.r * 1.2f;//1.200000047683716;
		mLight.Diffuse.g = light->Diffuse.g * 1.2f;//1.200000047683716;
		mLight.Diffuse.b = light->Diffuse.b * 1.2f;//1.200000047683716;
		mLight.Diffuse.a = light->Diffuse.a;
		mLight.Specular.r = light->Specular.r * 1.2f;//1.200000047683716;
		mLight.Specular.g = light->Specular.g * 1.2f;//1.200000047683716;
		mLight.Specular.b = light->Specular.b * 1.2f;//1.200000047683716;
		mLight.Specular.a = light->Specular.a;
		break;
	case 6:
		mLight.Ambient.r = light->Ambient.r * 1.4f;//1.399999976158142;
		mLight.Ambient.g = light->Ambient.g * 1.4f;//1.399999976158142;
		mLight.Ambient.b = light->Ambient.b * 1.4f;//1.399999976158142;
		mLight.Ambient.a = light->Ambient.a;
		mLight.Diffuse.r = light->Diffuse.r * 1.4f;//1.399999976158142;
		mLight.Diffuse.g = light->Diffuse.g * 1.4f;//1.399999976158142;
		mLight.Diffuse.b = light->Diffuse.b * 1.4f;//1.399999976158142;
		mLight.Diffuse.a = light->Diffuse.a;
		mLight.Specular.r = light->Specular.r * 1.4f;//1.399999976158142;
		mLight.Specular.g = light->Specular.g * 1.4f;//1.399999976158142;
		mLight.Specular.b = light->Specular.b * 1.4f;//1.399999976158142;
		mLight.Specular.a = light->Specular.a;
		break;
	case 7:
		mLight.Ambient.r = light->Ambient.r * 1.6f;//1.600000023841858;
		mLight.Ambient.g = light->Ambient.g * 1.6f;//1.600000023841858;
		mLight.Ambient.b = light->Ambient.b * 1.6f;//1.600000023841858;
		mLight.Ambient.a = light->Ambient.a;
		mLight.Diffuse.r = light->Diffuse.r * 1.6f;//1.600000023841858;
		mLight.Diffuse.g = light->Diffuse.g * 1.6f;//1.600000023841858;
		mLight.Diffuse.b = light->Diffuse.b * 1.6f;//1.600000023841858;
		mLight.Diffuse.a = light->Diffuse.a;
		mLight.Specular.r = light->Specular.r * 1.6f;//1.600000023841858;
		mLight.Specular.g = light->Specular.g * 1.6f;//1.600000023841858;
		mLight.Specular.b = light->Specular.b * 1.6f;//1.600000023841858;
		mLight.Specular.a = light->Specular.a;
		break;
	case 8:
		mLight.Ambient.r = light->Ambient.r * 1.8f;//1.799999952316284;
		mLight.Ambient.g = light->Ambient.g * 1.8f;//1.799999952316284;
		mLight.Ambient.b = light->Ambient.b * 1.8f;//1.799999952316284;
		mLight.Ambient.a = light->Ambient.a;
		mLight.Diffuse.r = light->Diffuse.r * 1.8f;//1.799999952316284;
		mLight.Diffuse.g = light->Diffuse.g * 1.8f;//1.799999952316284;
		mLight.Diffuse.b = light->Diffuse.b * 1.8f;//1.799999952316284;
		mLight.Diffuse.a = light->Diffuse.a;
		mLight.Specular.r = light->Specular.r * 1.8f;//1.799999952316284;
		mLight.Specular.g = light->Specular.g * 1.8f;//1.799999952316284;
		mLight.Specular.b = light->Specular.b * 1.8f;//1.799999952316284;
		mLight.Specular.a = light->Specular.a;
		break;
	case 9:
		mLight.Ambient.r = light->Ambient.r + light->Ambient.r;
		mLight.Ambient.g = light->Ambient.g + light->Ambient.g;
		mLight.Ambient.b = light->Ambient.b + light->Ambient.b;
		mLight.Ambient.a = light->Ambient.a;
		mLight.Diffuse.r = light->Diffuse.r + light->Diffuse.r;
		mLight.Diffuse.g = light->Diffuse.g + light->Diffuse.g;
		mLight.Diffuse.b = light->Diffuse.b + light->Diffuse.b;
		mLight.Diffuse.a = light->Diffuse.a;
		mLight.Specular.r = light->Specular.r + light->Specular.r;
		mLight.Specular.g = light->Specular.g + light->Specular.g;
		mLight.Specular.b = light->Specular.b + light->Specular.b;
		mLight.Specular.a = light->Specular.a;
		break;
	}
}

void GXD::SetLight(D3DLIGHT9* light)
{
	CopyMemory(&mLight, light, sizeof(D3DLIGHT9));
	mGraphicDevice->SetLight(0, &mLight);
}

void GXD::SetShader(int tSort)
{
	switch (tSort)
	{
	case 0:
		mGraphicDevice->SetVertexShader(0);
		mGraphicDevice->SetPixelShader(0);
		break;
	}
}

void GXD::SetDefaultLight()
{
	mGraphicDevice->LightEnable(0, 1);
	mGraphicDevice->SetLight(0, &mLight);
}

void GXD::SetMaterial(CONST D3DMATERIAL9* pMaterial)
{
	mGraphicDevice->SetMaterial(pMaterial);
}

void GXD::SetTransform(D3DTRANSFORMSTATETYPE State, const D3DMATRIX* pMatrix)
{
	mGraphicDevice->SetTransform(State, pMatrix);
}

void GXD::SetRenderState(D3DRENDERSTATETYPE State, DWORD Value)
{
	mGraphicDevice->SetRenderState(State, Value);
}
void GXD::SetRenderState(DWORD State, DWORD Value)
{
	mGraphicDevice->SetRenderState((D3DRENDERSTATETYPE)State, Value);
}

void GXD::SetTexture(DWORD State, IDirect3DBaseTexture9* pTexture)
{
	mGraphicDevice->SetTexture(State, pTexture);
}

void GXD::SetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD Value)
{
	mGraphicDevice->SetTextureStageState(Stage, Type, Value);
}
void GXD::SetTextureStageState(DWORD Stage, DWORD Type, DWORD Value)
{
	mGraphicDevice->SetTextureStageState(Stage, (D3DTEXTURESTAGESTATETYPE)Type, Value);
}

void GXD::DrawPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount, CONST void* pVertexStreamZeroData, UINT VertexStreamZeroStride)
{
	mGraphicDevice->DrawPrimitiveUP(PrimitiveType, PrimitiveCount, pVertexStreamZeroData, VertexStreamZeroStride);
}
void GXD::DrawPrimitiveUP(DWORD PrimitiveType, UINT PrimitiveCount, CONST void* pVertexStreamZeroData, UINT VertexStreamZeroStride)
{
	mGraphicDevice->DrawPrimitiveUP((D3DPRIMITIVETYPE)PrimitiveType, PrimitiveCount, pVertexStreamZeroData, VertexStreamZeroStride);
}

void GXD::DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT MinVertexIndex, UINT NumVertices, UINT PrimitiveCount, CONST void* pIndexData, D3DFORMAT IndexDataFormat, CONST void* pVertexStreamZeroData, UINT VertexStreamZeroStride)
{
	mGraphicDevice->DrawIndexedPrimitiveUP(PrimitiveType, MinVertexIndex, NumVertices, PrimitiveCount, pIndexData, IndexDataFormat, pVertexStreamZeroData, VertexStreamZeroStride);
}
void GXD::DrawIndexedPrimitiveUP(DWORD PrimitiveType, UINT MinVertexIndex, UINT NumVertices, UINT PrimitiveCount, CONST void* pIndexData, DWORD IndexDataFormat, CONST void* pVertexStreamZeroData, UINT VertexStreamZeroStride)
{
	mGraphicDevice->DrawIndexedPrimitiveUP((D3DPRIMITIVETYPE)PrimitiveType, MinVertexIndex, NumVertices, PrimitiveCount, pIndexData, (D3DFORMAT)IndexDataFormat, pVertexStreamZeroData, VertexStreamZeroStride);
}
