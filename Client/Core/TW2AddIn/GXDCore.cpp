#include "H01_Platform.h"
#include <Core/Memory.h>
#include <Core/Math.h>
#include <Core/miniz.h>

#ifndef MINIZ_EXPORT
#define Z_OK 0
#define Z_BEST_COMPRESSION 9
#endif

D3DXHANDLE mAmbient1_VS_LightDirection;
D3DXHANDLE mAmbient1_VS_Diffuse;

#ifndef _USREXE
extern D3DVERTEXELEMENT9* mVertexElementForSKIN;
extern D3DVERTEXELEMENT9* mVertexElementForSKIN2;
extern D3DVERTEXELEMENT9* mVertexElementForSKIN2SHADOW;
extern GXD* mGXD;

#else

D3DVERTEXELEMENT9 mVertexElementForSKIN[] = {
    {0,  0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION,           0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL,             0},
    {0, 24, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD,           0},
    D3DDECL_END()
};
D3DVERTEXELEMENT9 mVertexElementForSKIN2[] = {
    {0,  0, D3DDECLTYPE_FLOAT3,     D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION,       0},
    {0, 12, D3DDECLTYPE_FLOAT4,     D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDWEIGHT,    0},
    {0, 28, D3DDECLTYPE_D3DCOLOR,   D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDINDICES,   0},
    {0, 32, D3DDECLTYPE_FLOAT3,     D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT,        0},
    {0, 44, D3DDECLTYPE_FLOAT3,     D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BINORMAL,       0},
    {0, 56, D3DDECLTYPE_FLOAT3,     D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL,         0},
    {0, 68, D3DDECLTYPE_FLOAT2,     D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD,       0},
    D3DDECL_END()
};
D3DVERTEXELEMENT9 mVertexElementForSKIN2SHADOW[] = {
    {0,  0, D3DDECLTYPE_FLOAT3,     D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION,       0},
    {0, 12, D3DDECLTYPE_FLOAT4,     D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDWEIGHT,    0},
    {0, 28, D3DDECLTYPE_D3DCOLOR,   D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDINDICES,   0},
    D3DDECL_END()
};

#endif


BEGIN_NS

#define USE_MYADDIN
#define USE_MYADDIN_SHADER
#ifdef USE_MYADDIN_SHADER

#ifdef USE_NPK

#include <fstream>
#include <string>
#include <iostream>
#include <vector>

#pragma comment( lib, "lib/libnpk2008.lib" )
#include "npk.h"

#define DECLARE_SHADER( Type, ConstantTable, CShader ) \
Shader::Shader<IDirect3D##Type##Shader9, Shader::DXHandle> shader( &ConstantTable, &CShader );

//extern BOOL InitShader();

namespace Shader
{
    typedef struct DXHandle
    {
        std::string Name;
        D3DXHANDLE* Handle;
        D3DXCONSTANT_DESC* Desc;
        DXHandle( std::string Name, D3DXHANDLE* Handle, D3DXCONSTANT_DESC* Desc = NULL )
        {
            this->Name = Name;
            this->Handle = Handle;
            this->Desc = Desc;
        }
    } DXHandle;

    template <typename T, typename H>
    class Shader
    {
    private:
        ID3DXConstantTable** mConstantTable;
        T** mShader;
        std::vector<H> mData;
        BOOL mCheckValid;

    public:

        Shader( ID3DXConstantTable** tConstantTable, T** tShader )
        {
            this->mCheckValid = FALSE;
            this->mConstantTable = tConstantTable;
            this->mShader = tShader;
            this->mData.clear();
        }

        ~Shader( void )
        {
        }

        const BOOL IsValid() { return this->mCheckValid; }
        
        void AddHandle( H& d )
        {
            this->mData.push_back( d );
        }

        std::vector<H> GetHandle()
        {
            return this->mData;
        }

        void Set( ID3DXConstantTable* tConstantTable, T* tShader )
        {
            if ( this->mConstantTable && this->mShader )
            {
                this->mCheckValid = TRUE;
                *this->mConstantTable = tConstantTable;
                *this->mShader = tShader;
            }
        }

    };

    NPK_PACKAGE package = 0;
    NPK_TEAKEY teakey[4] = { 1, 4, 4, 1 };
    IDirect3DDevice9* GraphicDevice;
    BOOL OpenNpk( NPK_CSTR filename, IDirect3DDevice9* tGraphicDevice )
    {
        package = npk_package_open("./GXDEFFECT/GXDEffect.npk", teakey);
        GraphicDevice = tGraphicDevice;
        return package != 0;
    }
    void CloseNpk()
    {
        if( package )
            npk_package_close(package);
    }

    template <typename T, typename H>
    BOOL Create( NPK_CSTR entityname, Shader<T, H> *shader )
    {
        BYTE* buf;
        NPK_SIZE SrcDataLen;
        NPK_ENTITY entity;
        LPD3DXBUFFER ppErrorMsgs;
        LPD3DXBUFFER ppShader;
        UINT count;

        ppShader = 0;
        ppErrorMsgs = 0;
        if (!package)
            goto END;

        entity = npk_package_get_entity( package, entityname );
        if ( entity && (SrcDataLen = npk_entity_get_size(entity) + 1) )
        {
            buf = new BYTE[SrcDataLen];
            if ( buf )
            {
                memset( buf, 0, SrcDataLen );
                if ( npk_entity_read( entity, buf ) )
                {
                    buf[SrcDataLen-1] = '\0';
                    //printf( "%s\r\n", buf);
                    //std::string input = (char*)&buf[0];
                    //std::ofstream out( entityname );
                    //out << input;
                    //out.close();
                    ID3DXConstantTable* ConstantTable;
                    T* VPShader;
                    BOOL IsVertexShader = strcmp( typeid(T).name(), "struct IDirect3DVertexShader9" ) == 0;
                    const char* pFunctionName = "Main";
                    const char* pProfile = IsVertexShader ? "vs_2_0" : "ps_2_0";

                    if ( SUCCEEDED( D3DXCompileShader( (LPCSTR)buf, SrcDataLen, 0, 0, pFunctionName, pProfile, 0, &ppShader, &ppErrorMsgs, &ConstantTable ) ) )
                    {
                        if ( ppShader )
                        {
                            size_t checked = 0;

                            std::vector<H> handle = shader->GetHandle();

                            if ( IsVertexShader )
                            {
                                if ( SUCCEEDED( GraphicDevice->CreateVertexShader( (const DWORD*)ppShader->GetBufferPointer(), (IDirect3DVertexShader9**)&VPShader ) ) )
                                {
                                    for ( size_t i = 0; i < handle.size(); i++ )
                                    {
                                        if ( handle[i].Handle )
                                        {
                                            *handle[i].Handle = ConstantTable->GetConstantByName( 0, handle[i].Name.c_str() );
                                            if ( !*handle[i].Handle )
                                            {
                                                MessageBoxA( 0, std::string( entityname ).append(" : GetConstantByName : ").append( handle[i].Name ).c_str(), "Shader::Create(ERROR)", 0x1000u );
                                                goto CLEAR;
                                            }
                                            //printf( "Shader::Create : %s : %s\r\n", entityname, handle[i].Name.c_str() );
                                            checked++;
                                        }
                                    }
                                }
                            }
                            else
                            {
                                if ( SUCCEEDED( GraphicDevice->CreatePixelShader( (const DWORD*)ppShader->GetBufferPointer(), (IDirect3DPixelShader9**)&VPShader ) ) )
                                {
                                    for ( size_t i = 0; i < handle.size(); i++ )
                                    {
                                        if ( handle[i].Handle )
                                        {
                                            *handle[i].Handle = ConstantTable->GetConstantByName( 0, handle[i].Name.c_str() );                                        
                                            if ( !*handle[i].Handle )
                                            {
                                                MessageBoxA( 0, std::string( entityname ).append( handle[i].Name ).append(" : GetConstantByName" ).append( handle[i].Name ).c_str(), "Shader::Create(ERROR)", 0x1000u);
                                                goto CLEAR;
                                            }
                                            else if ( *handle[i].Handle && handle[i].Desc )
                                            {
                                                if( ConstantTable->GetConstantDesc( *handle[i].Handle, handle[i].Desc, &count ) < 0 )
                                                {
                                                    MessageBoxA( 0, std::string( entityname ).append( ": GetConstantDesc : " ).append( handle[i].Name ).c_str(), "Shader::Create(ERROR)", 0x1000u );
                                                    goto CLEAR;
                                                }
                                            }
                                            //printf("Shader::Create : %s : %s\r\n", entityname, handle[i].Name.c_str() );
                                            checked++;
                                        }

                                    }
                                }
                            }
                            if ( checked == handle.size() )
                            {
                                if ( SUCCEEDED( ConstantTable->SetDefaults( GraphicDevice ) ) )
                                {
                                    shader->Set( ConstantTable, VPShader );
                                }
                            }
                        }
                    }
                    else if ( ppErrorMsgs )
                    {
                        MessageBoxA( 0, std::string( entityname ).append(" : ").append( (LPCSTR)ppErrorMsgs->GetBufferPointer() ).c_str(), "Shader::Create(ERROR)", 0x1000u );
                    }
                }
            CLEAR:
                if ( ppShader )
                    ppShader->Release();
                if ( ppErrorMsgs )
                    ppErrorMsgs->Release();
                operator delete[](buf);
            }
        }
    END:
        return shader->IsValid();
    }
}

#else

#define SHADER_PATH "./GXDEFFECT/"

#define FAST_COMPILE_SHADER

class ShaderScope
{
public:
    BOOL Error;
    HANDLE hFile;
    ID3DXBuffer* ppShader;
    ID3DXBuffer* ppErrorMsgs;
    ID3DXConstantTable** mConstantTable;
    LPDIRECT3DDEVICE9 mGraphicDevice;
    char* elp_name;
    template<typename T>
    ShaderScope( char* txt, ID3DXConstantTable** constantTable, T vs_or_ps_shader     
        #ifndef FAST_COMPILE_SHADER    
        , DWORD compileFlag = 0
        #else
        , DWORD compileFlag = D3DXSHADER_SKIPOPTIMIZATION | D3DXSHADER_USE_LEGACY_D3DX9_31_DLL
        #endif
    )
    {
        elp_name = txt;
        Error = TRUE;
        hFile = NULL;
        ppShader = NULL;
        ppErrorMsgs = NULL;
        mConstantTable = NULL;

        mGraphicDevice = mGXD->mGraphicDevice;
        //DWORD NumberOfBytesWritten;
        //hFile = CreateFileA( "TEMP", GENERIC_WRITE, FILE_SHARE_WRITE, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
        //if (hFile == INVALID_HANDLE_VALUE)
        //{
        //    MessageBoxA( 0, "create file", "GXD(ERROR)", MB_OK | MB_ICONERROR );
        //    return;
        //}
        //if (!WriteFile(hFile, txt, strlen(txt), &NumberOfBytesWritten, 0))
        //{
        //    MessageBoxA( 0, "write file", "GXD(ERROR)", MB_OK | MB_ICONERROR );
        //    return;
        //}
        //if ( !CloseHandle( hFile ) )
        //{
        //    MessageBoxA( 0, "close file", "GXD(ERROR)", MB_OK | MB_ICONERROR );
        //    return;
        //}
        //const char* file_name = "TEMP";
        //const char* file_name = txt;

        char cpfile[1024];
        const char* type_name = typeid(T).name();
        BOOL isVS = strstr( type_name, "VertexShader" ) != 0;
        const char* shaderType = isVS ? "vs_2_0" : "ps_2_0";
        //if ( FAILED( D3DXCompileShaderFromFileA( file_name, 0, 0, "Main", shaderType, 0, &ppShader, &ppErrorMsgs, constantTable ) ) )
        if ( FAILED( D3DXCompileShaderFromFileA( txt, 0, 0, "Main", shaderType, compileFlag, &ppShader, &ppErrorMsgs, constantTable ) ) )
        {
            sprintf( cpfile, "compile file: %s", txt );
            MessageBoxA( 0, cpfile, "GXD(ERROR)", MB_OK | MB_ICONERROR );
            if ( ppErrorMsgs )
            {
                MessageBoxA( 0, (char*)ppErrorMsgs->GetBufferPointer(), "GXD(ERROR)", MB_OK | MB_ICONERROR );
            }
            return;
        }
        mConstantTable = constantTable;
        if ( isVS )
        {
            if ( FAILED( mGraphicDevice->CreateVertexShader( (const DWORD*)ppShader->GetBufferPointer(), (IDirect3DVertexShader9**)vs_or_ps_shader ) ) )
            {
                sprintf( cpfile, "compile file: %s", txt );
                sprintf( &cpfile[strlen(cpfile)], " : compile type: vertex, shader type: %s, type: %s", shaderType, type_name );
                MessageBoxA( 0, cpfile, "GXD(ERROR)", MB_OK | MB_ICONERROR );
                return;
            }
        }
        else
        {
            if ( FAILED( mGraphicDevice->CreatePixelShader( (const DWORD*)ppShader->GetBufferPointer(), (IDirect3DPixelShader9**)vs_or_ps_shader ) ) )
            {
                sprintf( cpfile, "compile file: %s", txt );
                sprintf( &cpfile[strlen(cpfile)], " : compile type: pixel, shader type: %s, type: %s", shaderType, type_name );
                MessageBoxA( 0, cpfile, "GXD(ERROR)", MB_OK | MB_ICONERROR );
                return;
            }
        }
        printf("%s :: %s -> compiled\n", txt, shaderType);
        Error = FALSE;
    }
    ~ShaderScope()
    {
        if ( hFile )
        {
            DeleteFileA( "TEMP" );
        }
        SAFE_RELEASE( ppShader );
        SAFE_RELEASE( ppErrorMsgs );
    }
    BOOL GetConstantByName( D3DXHANDLE* hConstant, LPCSTR pName )
    {
        if ( Error )
            return FALSE;
        return ( *hConstant = ( *mConstantTable )->GetConstantByName( 0, pName ) ) != NULL;
    }
    BOOL GetConstantDesc( D3DXHANDLE* hConstant, D3DXCONSTANT_DESC* pConstantDesc, LPCSTR pName )
    {
        UINT count;
        if ( Error )
            return FALSE;
        if ( !GetConstantByName( hConstant, pName ) )
            return FALSE;
        return SUCCEEDED( ( *mConstantTable )->GetConstantDesc( *hConstant, pConstantDesc, &count ) );
    }
    BOOL SetDefaults() {
        if ( Error )
            return FALSE;
        return SUCCEEDED( ( *mConstantTable )->SetDefaults( mGraphicDevice ) );
    }
};


#endif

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
    if ( !mFCompressBound )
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

GXD::GXD( void )
{
    //CAtmosphere::CAtmosphere(&m_Atmosphere);
    //CRenderStateMgr::CRenderStateMgr(&m_RenderStateMgr);
    //CTextureStageStateMgr::CTextureStageStateMgr(&m_TextureStateMgr);
    mCheckInitState = 0;
    mTextureOptionValue = 0;
    mLODLengthInfo[0] = 999999.0f;
    mLODLengthInfo[1] = 1000000.0f;
    mSamplerOptionValue = 0;
    mNormalMapOptionValue = 2;
    mFilterOptionValue = 1;
    mCheckDepthBias = 1;
    mCheckTwoSideStencilFunction = 1;
    mDirect3D = 0;
    mGraphicDevice = 0;
    mGraphicSprite = 0;
    mGraphicFont = 0;
    mParticleVertexBuffer = 0;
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
    m_pOriginalSurface = 0;
    m_pRenderTargetTexture = 0;
    m_pRenderTargetSurface = 0;
    m_pOriginalDepthStencilSurface = 0;
    m_pRenderTargetDepthStencilSurface = 0;
    m_bUseMultiDraw = 1;
    mDECLForSKIN2 = 0;
    mAmbient1_VS_ConstantTable = 0;
    mAmbient1_VS_Shader = 0;
    mAmbient1_PS_ConstantTable = 0;
    mAmbient1_PS_Shader = 0;
    mAmbient2_VS_ConstantTable = 0;
    mAmbient2_VS_Shader = 0;
    mAmbient2_PS_ConstantTable = 0;
    mAmbient2_PS_Shader = 0;
    mNormal1_VS_ConstantTable = 0;
    mNormal1_VS_Shader = 0;
    mNormal1_PS_ConstantTable = 0;
    mNormal1_PS_Shader = 0;
    mNormal2_VS_ConstantTable = 0;
    mNormal2_VS_Shader = 0;
    mNormal2_PS_ConstantTable = 0;
    mNormal2_PS_Shader = 0;
    mAmbient3_VS_ConstantTable = 0;
    mAmbient3_VS_Shader = 0;
    mFilter1_PS_ConstantTable = 0;
    mFilter1_PS_Shader = 0;
    mFilter2_PS_ConstantTable = 0;
    mFilter2_PS_Shader = 0;
    mShadow1_VS_ConstantTable = 0;
    mShadow1_VS_Shader = 0;
}

GXD::~GXD( void )
{
    //int v1; // ecx
    //
    //CTextureStageStateMgr::DCTextureStageStateMgr(this, &TW2AddIn::mGXD->m_TextureStateMgr);
    //sub_41B910(TW2AddIn::mGXD->m_RenderStateMgr.unk, v1);
    //TW2AddIn::mGXD->m_RenderStateMgr.unk[6] = 0;
    //if (TW2AddIn::mGXD->m_RenderStateMgr.unk[3])
    //    operator delete(TW2AddIn::mGXD->m_RenderStateMgr.unk[3]);
    //TW2AddIn::mGXD->m_RenderStateMgr.unk[3] = 0;
    //TW2AddIn::mGXD->m_RenderStateMgr.unk[4] = 0;
    //TW2AddIn::mGXD->m_RenderStateMgr.unk[5] = 0;
    //operator delete(TW2AddIn::mGXD->m_RenderStateMgr.unk[0]);
    //CAtmosphere::DCAtmosphere(&TW2AddIn::mGXD->m_Atmosphere);
}

BOOL GXD::InitForAddIn( int tScreenXSize, int tScreenYSize, float tNearPlane, float tFarPlane, IDirect3D9 *tDirect3D, IDirect3DDevice9 *tGraphicDevice, int *tRESULT )
{
#ifndef USE_MYADDIN
	CRET_ARG7_AUTO_MEMBER(BOOL, GXD, InitForAddIn, addr_tw2adin_gxd_init, int, tScreenXSize, int, tScreenYSize, float, tNearPlane, float, tFarPlane, IDirect3D9 *, tDirect3D, IDirect3DDevice9 *, tGraphicDevice, int*, tRESULT );
	return result;
#else

    HRESULT hr;
    D3DXVECTOR3 up( 0.0f, 1.0f, 0.0f );

    float sX = static_cast<float>( tScreenXSize );
    float sY = static_cast<float>( tScreenYSize );

    m_bNeedReset = 0;
    mScreenXSize = tScreenXSize;
    mScreenYSize = tScreenYSize;
    mFovY = 45.0f;
    mNearPlane = tNearPlane;
    mFarPlane = tFarPlane;
    mViewport.X = 0;
    mViewport.Y = 0;
    mViewport.Width = tScreenXSize;
    mViewport.Height = tScreenYSize;
    mViewport.MinZ = 0.0f;
    mViewport.MaxZ = 1.0f;
    mViewportMatrix._11 = sX * 0.5f;
    mViewportMatrix._12 = 0.0f;
    mViewportMatrix._13 = 0.0f;
    mViewportMatrix._14 = 0.0f;
    mViewportMatrix._21 = 0.0f;
    mViewportMatrix._22 = -sY * 0.5f;
    mViewportMatrix._23 = 0.0f;
    mViewportMatrix._24 = 0.0f;
    mViewportMatrix._31 = 0.0f;
    mViewportMatrix._32 = 0.0f;
    mViewportMatrix._33 = 1.0f;
    mViewportMatrix._34 = 0.0f;
    mViewportMatrix._41 = sX * 0.5f;
    mViewportMatrix._42 = sY * 0.5f;
    mViewportMatrix._43 = 0.0f;
    mViewportMatrix._44 = 1.0f;
    float Aspect = sX / sY;
    D3DXMatrixPerspectiveFovLH( &mPerspectiveMatrix, mFovY * fradian, Aspect, tNearPlane, tFarPlane );
    mCameraEye = D3DXVECTOR3( 0.0f, 0.0f, -10.0f );
    mCameraLook = D3DXVECTOR3( 0.0f, 0.0f, 0.0f );
    D3DXMatrixLookAtLH( &mViewMatrix, &mCameraEye, &mCameraLook, &up );
    D3DXMatrixIdentity( &mWorldMatrix );

    ZeroMemory( &mMaterial, sizeof(mMaterial) );
    mMaterial.Diffuse = D3DXCOLOR( 1.0f, 1.0f, 1.0f, 1.0f );
    mMaterial.Ambient = D3DXCOLOR( 1.0f, 1.0f, 1.0f, 1.0f );
    mMaterial.Specular = D3DXCOLOR( 0.0f, 0.0f, 0.0f, 1.0f );
    mMaterial.Emissive = D3DXCOLOR( 0.0f, 0.0f, 0.0f, 1.0f );
    mMaterial.Power = 0.0f;
    ZeroMemory( &mLight, sizeof(mLight) );
    mLight.Type = D3DLIGHT_DIRECTIONAL;
    mLight.Ambient = D3DXCOLOR( 0.3f, 0.3f, 0.3f, 1.0f );
    mLight.Diffuse = D3DXCOLOR( 0.7f, 0.7f, 0.7f, 1.0f );
    mLight.Specular = D3DXCOLOR( 0.0f, 0.0f, 0.0f, 1.0f );
    mLight.Position = D3DXVECTOR3( 0.0f, 0.0f, 0.0f );
    mLight.Direction = D3DXVECTOR3( -1.0f, -1.0f, 1.0f );
    D3DXVec3Normalize( (D3DXVECTOR3*)&mLight.Direction, (D3DXVECTOR3*)&mLight.Direction );
    mLight.Range = 0.0f;
    mLight.Falloff = 0.0f;
    mLight.Attenuation0 = 0.0f;
    mLight.Attenuation1 = 0.0f;
    mLight.Attenuation2 = 0.0f;
    mLight.Theta = 0.0f;
    mLight.Phi = 0.0f;

    if ( !tDirect3D )
    {
        *tRESULT = 1;
        return 0;
    }
    mDirect3D = tDirect3D;

    hr = mDirect3D->GetDeviceCaps( 0, D3DDEVTYPE_HAL, &mGraphicSupportInfo );
    if ( FAILED( hr ) )
    {
        *tRESULT = 2;
        return 0;
    }

    const DWORD vs = D3DVS_VERSION(2, 0);
    const DWORD ps= D3DPS_VERSION(2, 0);
    if ( mGraphicSupportInfo.VertexShaderVersion < vs )
    {
        MessageBoxA(0, "[INVALID_VERTEX_SHADER_VERSION]", "GXD(ERROR)", 4096u );
        *tRESULT = 3;
        return 0;
    }
    if ( mGraphicSupportInfo.PixelShaderVersion < ps )
    {
        MessageBoxA(0, "[INVALID_PIXEL_SHADER_VERSION]", "GXD(ERROR)", 4096u );
        *tRESULT = 4;
        return 0;
    }

    if( ( mGraphicSupportInfo.RasterCaps & 0x4000000 ) != 0 )
        mCheckDepthBias = TRUE;
    if( ( mGraphicSupportInfo.StencilCaps & 0x100 ) != 0 )
        mCheckTwoSideStencilFunction = TRUE;

    if ( !tGraphicDevice )
    {
        *tRESULT = 5;
        return 0;
    }
    mGraphicDevice = tGraphicDevice;

    hr = mGraphicDevice->CreateVertexDeclaration( mVertexElementForSKIN2, &mDECLForSKIN2 );
    if ( FAILED( hr ) )
    {
        MessageBoxA( 0, "[INVALID_SHADER_PROGRAM-#01]", "GXD(ERROR)", 4096u );
        *tRESULT = 6;
        return 0;
    }

    #ifdef USE_NPK
    Shader::OpenNpk( "./GXDEFFECT/GXDEffect.npk", mGraphicDevice );
    #endif
    if ( !InitShader() )
    {
        *tRESULT = 7;
        MessageBoxA( 0, "[INVALID_SHADER_PROGRAM-#02]", "GXD(ERROR)", 0x1000u );
        #ifdef USE_NPK
        Shader::CloseNpk();
        #endif
        return FALSE;
    }
    #ifdef USE_NPK
    Shader::CloseNpk();
    #endif
    
    if (!LoadGXDFunction(tRESULT))
    {
        return 0;
    }
    //mCompressLibrary = LoadLibraryA( "GXDCompress.dll" );
    //if ( !mCompressLibrary )
    //{
    //    *tRESULT = 8;
    //    return 0;
    //}
    //mFCompressBound = (FCompressBound)GetProcAddress( mCompressLibrary, "compressBound" );
    //if ( !mFCompressBound )
    //{
    //    *tRESULT = 9;
    //    return 0;
    //}
    //mFCompress = (FCompress)GetProcAddress( mCompressLibrary, "compress2" );
    //if ( !mFCompress )
    //{
    //    *tRESULT = 10;
    //    return 0;
    //}
    //mFUncompress = (FUncompress)GetProcAddress( mCompressLibrary, "uncompress" );
    //if ( !mFUncompress )
    //{
    //    *tRESULT = 11;
    //    return 0;
    //}

    srand( (unsigned int)time(0) );
    if ( !QueryPerformanceFrequency( &mHighResolutionTicks ) )
    {
        *tRESULT = 12;
        return 0;
    }
    
    mTicksForRange = (double)mHighResolutionTicks.QuadPart;
    QueryPerformanceCounter( &mHighResolutionTicks );
    mTicksForTime1 = (double)mHighResolutionTicks.QuadPart;
    mTicksForTime2 = (double)mHighResolutionTicks.QuadPart;
    m_dwEngineStartTime = timeGetTime();

    return TRUE;
#endif
}

void GXD::FreeForAddIn( void )
{
#ifdef USE_MYADDIN
    SAFE_RELEASE( mDECLForSKIN2 );
    SAFE_RELEASE( mAmbient1_VS_ConstantTable );
    SAFE_RELEASE( mAmbient1_VS_Shader );
    SAFE_RELEASE( mAmbient1_PS_ConstantTable );
    SAFE_RELEASE( mAmbient1_PS_Shader );
    SAFE_RELEASE( mAmbient2_VS_ConstantTable );
    SAFE_RELEASE( mAmbient2_VS_Shader );
    SAFE_RELEASE( mAmbient2_PS_ConstantTable );
    SAFE_RELEASE( mAmbient2_PS_Shader );
    SAFE_RELEASE( mNormal1_VS_ConstantTable );
    SAFE_RELEASE( mNormal1_VS_Shader );
    SAFE_RELEASE( mNormal2_VS_ConstantTable );
    SAFE_RELEASE( mNormal2_VS_Shader );
    SAFE_RELEASE( mAmbient3_VS_ConstantTable );
    SAFE_RELEASE( mAmbient3_VS_Shader );
    SAFE_RELEASE( mFilter1_PS_ConstantTable );
    SAFE_RELEASE( mFilter1_PS_Shader );
    SAFE_RELEASE( mFilter2_PS_ConstantTable );
    SAFE_RELEASE( mFilter2_PS_Shader );
    SAFE_RELEASE( mShadow1_VS_ConstantTable );
    SAFE_RELEASE( mShadow1_VS_Shader );
    SAFE_RELEASE( m_pOriginalSurface );
    SAFE_RELEASE( m_pRenderTargetSurface );
    SAFE_RELEASE( m_pRenderTargetTexture );
    SAFE_RELEASE( m_pOriginalDepthStencilSurface );
    SAFE_RELEASE( m_pRenderTargetDepthStencilSurface );

    if ( mCompressLibrary )
    {
        FreeLibrary( mCompressLibrary );
        mCompressLibrary = 0;
    }

    if ( mKeyboard )
    {
        mKeyboard->Unacquire();
        SAFE_RELEASE( mKeyboard );
    }

    mCheckValidStateForSound = 0;
    SAFE_RELEASE ( mDirectInput );
    SAFE_RELEASE ( mSoundPrimaryBuffer );

    SAFE_RELEASE ( mFilterSurface[0] );
    SAFE_RELEASE ( mFilterTexture[0] );
    SAFE_RELEASE ( mFilterSurface[1] );
    SAFE_RELEASE ( mFilterTexture[1] );
    mem::release( &mParticleVertexBuffer );
    SAFE_RELEASE( mGraphicFont );
    SAFE_RELEASE( mGraphicSprite );
#endif
}

BOOL GXD::SetCameraPosition( float tCameraEyeX, float tCameraEyeY, float tCameraEyeZ, float tCameraLookX, float tCameraLookY, float tCameraLookZ )
{
//    D3DXVECTOR3 pos;
//
//    if (tCameraEyeX == tCameraLookX && tCameraEyeY == tCameraLookY && tCameraEyeZ == tCameraLookZ)
//        return 0;
//    pos.x = tCameraEyeX - tCameraLookX;
//    pos.y = tCameraEyeY - tCameraLookY;
//    pos.z = tCameraEyeZ - tCameraLookZ;
//    if (fabs(asin(fabs(pos.y) / sqrt(pos.z * pos.z + pos.x * pos.x + pos.y * pos.y)) * 57.295776) > 89.989998)
//        return 0;
//    mCameraEye.x = tCameraEyeX;
//    mCameraEye.y = tCameraEyeY;
//    mCameraEye.z = tCameraEyeZ;
//    mCameraLook.x = tCameraLookX;
//    mCameraLook.y = tCameraLookY;
//    mCameraLook.z = tCameraLookZ;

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

    return 1;
}

BOOL GXD::SetCameraPosition( D3DXVECTOR3* tCameraEye, D3DXVECTOR3* tCameraLook )
{
    return SetCameraPosition( tCameraEye->x, tCameraEye->y, tCameraEye->z, tCameraLook->x, tCameraLook->y, tCameraLook->z );
}

#if defined(USE_MYADDIN) 
#if defined(USE_NPK)
BOOL GXD::MakeShaderProgram01( void )
{
    DECLARE_SHADER( Vertex, mAmbient1_VS_ConstantTable, mAmbient1_VS_Shader );

    shader.AddHandle( Shader::DXHandle( "mWorldViewProjMatrix", &mAmbient1_VS_WorldViewProjMatrix ) );
    shader.AddHandle( Shader::DXHandle( "mLightAmbient", &mAmbient1_VS_LightAmbient ) );

    return Shader::Create( "Shader01.fx", &shader );
}

BOOL GXD::MakeShaderProgram02( void )
{
    DECLARE_SHADER( Pixel, mAmbient1_PS_ConstantTable, mAmbient1_PS_Shader );
 
    shader.AddHandle( Shader::DXHandle( "mTexture0", &mAmbient1_PS_Texture0, &mAmbient1_PS_Texture0_DESC ) );

    return Shader::Create( "Shader02.fx", &shader );
}

BOOL GXD::MakeShaderProgram03( void )
{
    DECLARE_SHADER( Vertex, mAmbient2_VS_ConstantTable, mAmbient2_VS_Shader );

    shader.AddHandle( Shader::DXHandle( "mKeyMatrix", &mAmbient2_VS_KeyMatrix ) );
    shader.AddHandle( Shader::DXHandle( "mWorldViewProjMatrix", &mAmbient2_VS_WorldViewProjMatrix ) );
    shader.AddHandle( Shader::DXHandle( "mLightDirection", &mAmbient2_VS_LightDirection ) );
    shader.AddHandle( Shader::DXHandle( "mLightAmbient", &mAmbient2_VS_LightAmbient ) );
    shader.AddHandle( Shader::DXHandle( "mLightDiffuse", &mAmbient2_VS_LightDiffuse ) );

    return Shader::Create( "Shader03.fx", &shader );
}

BOOL GXD::MakeShaderProgram04( void )
{
    DECLARE_SHADER( Pixel, mAmbient2_PS_ConstantTable, mAmbient2_PS_Shader );
    
    shader.AddHandle( Shader::DXHandle( "mTexture0", &mAmbient2_PS_Texture0, &mAmbient2_PS_Texture0_DESC ) );

    return Shader::Create( "Shader04.fx", &shader );
}

BOOL GXD::MakeShaderProgram05( void )
{
    DECLARE_SHADER( Vertex, mNormal1_VS_ConstantTable, mNormal1_VS_Shader );

    shader.AddHandle( Shader::DXHandle( "mKeyMatrix", &mNormal1_VS_KeyMatrix ) );
    shader.AddHandle( Shader::DXHandle( "mWorldViewProjMatrix", &mNormal1_VS_WorldViewProjMatrix ) );
    shader.AddHandle( Shader::DXHandle( "mLightDirection", &mNormal1_VS_LightDirection ) );

    return Shader::Create( "Shader05.fx", &shader );
}

BOOL GXD::MakeShaderProgram06( void )
{
    DECLARE_SHADER( Pixel, mNormal1_PS_ConstantTable, mNormal1_PS_Shader );
    
    shader.AddHandle( Shader::DXHandle( "mTexture0", &mNormal1_PS_Texture0, &mNormal1_PS_Texture0_DESC ) );
    shader.AddHandle( Shader::DXHandle( "mTexture1", &mNormal1_PS_Texture1, &mNormal1_PS_Texture1_DESC ) );
    shader.AddHandle( Shader::DXHandle( "mLightAmbient", &mNormal1_PS_LightAmbient ) );
    shader.AddHandle( Shader::DXHandle( "mLightDiffuse", &mNormal1_PS_LightDiffuse ) );

    return Shader::Create( "Shader06.fx", &shader );
}

BOOL GXD::MakeShaderProgram07( void )
{
    DECLARE_SHADER( Vertex, mNormal2_VS_ConstantTable, mNormal2_VS_Shader );

    shader.AddHandle( Shader::DXHandle( "mKeyMatrix", &mNormal2_VS_KeyMatrix ) );
    shader.AddHandle( Shader::DXHandle( "mWorldViewProjMatrix", &mNormal2_VS_WorldViewProjMatrix ) );
    shader.AddHandle( Shader::DXHandle( "mLightDirection", &mNormal2_VS_LightDirection ) );
    shader.AddHandle( Shader::DXHandle( "mCameraEye", &mNormal2_VS_CameraEye ) );

    return Shader::Create( "Shader07.fx", &shader );
}

BOOL GXD::MakeShaderProgram08( void )
{
    DECLARE_SHADER( Pixel, mNormal2_PS_ConstantTable, mNormal2_PS_Shader );

    shader.AddHandle( Shader::DXHandle( "mTexture0", &mNormal2_PS_Texture0, &mNormal2_PS_Texture0_DESC ) );
    shader.AddHandle( Shader::DXHandle( "mTexture1", &mNormal2_PS_Texture1, &mNormal2_PS_Texture1_DESC ) );
    shader.AddHandle( Shader::DXHandle( "mTexture2", &mNormal2_PS_Texture2, &mNormal2_PS_Texture2_DESC ) );
    shader.AddHandle( Shader::DXHandle( "mLightAmbient", &mNormal2_PS_LightAmbient ) );
    shader.AddHandle( Shader::DXHandle( "mLightDiffuse", &mNormal2_PS_LightDiffuse ) );

    return Shader::Create( "Shader08.fx", &shader );
}

BOOL GXD::MakeShaderProgram09( void )
{
    DECLARE_SHADER( Vertex, mAmbient3_VS_ConstantTable, mAmbient3_VS_Shader );

    shader.AddHandle( Shader::DXHandle( "mKeyMatrix", &mAmbient3_VS_KeyMatrix ) );
    shader.AddHandle( Shader::DXHandle( "mWorldViewProjMatrix", &mAmbient3_VS_WorldViewProjMatrix ) );

    return Shader::Create( "Shader09.fx", &shader );
}

BOOL GXD::MakeShaderProgram10( void )
{
    return 1;
}

BOOL GXD::MakeShaderProgram11( void )
{
    return 1;
}

BOOL GXD::MakeShaderProgram12( void )
{
    DECLARE_SHADER( Pixel, mFilter1_PS_ConstantTable, mFilter1_PS_Shader );

    shader.AddHandle( Shader::DXHandle( "mTexture0", &mFilter1_PS_Texture0, &mFilter1_PS_Texture0_DESC ) );
    shader.AddHandle( Shader::DXHandle( "mTexture0PostSize", &mFilter1_PS_Texture0PostSize ) );

    return Shader::Create( "Shader12.fx", &shader );
}

BOOL GXD::MakeShaderProgram13( void )
{
    return 1;
}

BOOL GXD::MakeShaderProgram14( void )
{
    DECLARE_SHADER( Pixel, mFilter2_PS_ConstantTable, mFilter2_PS_Shader );

    shader.AddHandle( Shader::DXHandle( "mTexture0", &mFilter2_PS_Texture0, &mFilter2_PS_Texture0_DESC ) );
    shader.AddHandle( Shader::DXHandle( "mTexture0PostSize", &mFilter2_PS_Texture0PostSize ) );

    return Shader::Create( "Shader14.fx", &shader );
}

BOOL GXD::MakeShaderProgram15( void )
{
    DECLARE_SHADER( Vertex, mShadow1_VS_ConstantTable, mShadow1_VS_Shader );

    shader.AddHandle( Shader::DXHandle( "mWorldViewProjMatrix", &mShadow1_VS_WorldViewProjMatrix ) );

    return Shader::Create( "Shader15.fx", &shader );
}

BOOL GXD::MakeShaderProgram16( void )
{
    return 1;
}

#else


#endif

#endif



BOOL GXD::InitShader()
{
    return MakeShaderProgram01()
        && MakeShaderProgram02()
        && MakeShaderProgram03()
        && MakeShaderProgram04()
        && MakeShaderProgram05()
        && MakeShaderProgram06()
        && MakeShaderProgram07()
        && MakeShaderProgram08()
        && MakeShaderProgram09()
        && MakeShaderProgram10()
        && MakeShaderProgram11()
        && MakeShaderProgram12()
        && MakeShaderProgram13()
        && MakeShaderProgram14()
        && MakeShaderProgram15()
        && MakeShaderProgram16()
        ;
}

#define LoadFile( path ) path
BOOL GXD::MakeShaderProgram01( void )
{
    ShaderScope shader( LoadFile( SHADER_PATH "01.Ambient1.vs.fx" ), &mAmbient1_VS_ConstantTable, &mAmbient1_VS_Shader );
    shader.GetConstantByName( &mAmbient1_VS_WorldViewProjMatrix, "mWorldViewProjMatrix" );
    shader.GetConstantByName( &mAmbient1_VS_LightAmbient, "mLightAmbient" );

    //shader.GetConstantByName( &mAmbient1_VS_LightDirection, "mLightDirection" );
    //shader.GetConstantByName( &mAmbient1_VS_Diffuse, "mLightDiffuse" );

    return shader.SetDefaults();
}
BOOL GXD::MakeShaderProgram02( void )
{
    ShaderScope shader( LoadFile( SHADER_PATH "01.Ambient1.ps.fx" ), &mAmbient1_PS_ConstantTable, &mAmbient1_PS_Shader );
    shader.GetConstantDesc( &mAmbient1_PS_Texture0, &mAmbient1_PS_Texture0_DESC, "mTexture0" );
    return shader.SetDefaults();
}
BOOL GXD::MakeShaderProgram03( void )
{
    ShaderScope shader( LoadFile( SHADER_PATH "02.Ambient2.vs.fx" ), &mAmbient2_VS_ConstantTable, &mAmbient2_VS_Shader );
    shader.GetConstantByName( &mAmbient2_VS_KeyMatrix, "mKeyMatrix" );
    shader.GetConstantByName( &mAmbient2_VS_WorldViewProjMatrix, "mWorldViewProjMatrix" );
    shader.GetConstantByName( &mAmbient2_VS_LightDirection, "mLightDirection" );
    shader.GetConstantByName( &mAmbient2_VS_LightAmbient, "mLightAmbient" );
    shader.GetConstantByName( &mAmbient2_VS_LightDiffuse, "mLightDiffuse" );
    return shader.SetDefaults();
}
BOOL GXD::MakeShaderProgram04( void )
{
    ShaderScope shader( LoadFile( SHADER_PATH "02.Ambient2.ps.fx" ), &mAmbient2_PS_ConstantTable, &mAmbient2_PS_Shader );
    shader.GetConstantDesc( &mAmbient2_PS_Texture0, &mAmbient2_PS_Texture0_DESC, "mTexture0" );
    return shader.SetDefaults();
}
BOOL GXD::MakeShaderProgram05( void )
{
    ShaderScope shader( LoadFile( SHADER_PATH "03.Normal1.vs.fx" ), &mNormal1_VS_ConstantTable, &mNormal1_VS_Shader );
    shader.GetConstantByName( &mNormal1_VS_KeyMatrix, "mKeyMatrix" );
    shader.GetConstantByName( &mNormal1_VS_WorldViewProjMatrix, "mWorldViewProjMatrix" );
    shader.GetConstantByName( &mNormal1_VS_LightDirection, "mLightDirection" );
    return shader.SetDefaults();
}
BOOL GXD::MakeShaderProgram06( void )
{
    ShaderScope shader( LoadFile( SHADER_PATH "03.Normal1.ps.fx" ), &mNormal1_PS_ConstantTable, &mNormal1_PS_Shader );
    shader.GetConstantDesc( &mNormal1_PS_Texture0, &mNormal1_PS_Texture0_DESC, "mTexture0" );
    shader.GetConstantDesc( &mNormal1_PS_Texture1, &mNormal1_PS_Texture1_DESC, "mTexture1" );
    shader.GetConstantByName( &mNormal1_PS_LightAmbient, "mLightAmbient" );
    shader.GetConstantByName( &mNormal1_PS_LightDiffuse, "mLightDiffuse" );
    return shader.SetDefaults();
}

BOOL GXD::MakeShaderProgram07( void )
{
    ShaderScope shader( LoadFile( SHADER_PATH "04.Normal2.vs.fx" ), &mNormal2_VS_ConstantTable, &mNormal2_VS_Shader );
    shader.GetConstantByName( &mNormal2_VS_KeyMatrix, "mKeyMatrix" );
    shader.GetConstantByName( &mNormal2_VS_WorldViewProjMatrix, "mWorldViewProjMatrix" );
    shader.GetConstantByName( &mNormal2_VS_LightDirection, "mLightDirection" );
    shader.GetConstantByName( &mNormal2_VS_CameraEye, "mCameraEye" );
    return shader.SetDefaults();
}
BOOL GXD::MakeShaderProgram08( void )
{
    ShaderScope shader( LoadFile( SHADER_PATH "04.Normal2.ps.fx" ), &mNormal2_PS_ConstantTable, &mNormal2_PS_Shader );
    shader.GetConstantDesc( &mNormal2_PS_Texture0, &mNormal2_PS_Texture0_DESC, "mTexture0"  );
    shader.GetConstantDesc( &mNormal2_PS_Texture1, &mNormal2_PS_Texture1_DESC, "mTexture1"  );
    shader.GetConstantDesc( &mNormal2_PS_Texture2, &mNormal2_PS_Texture2_DESC, "mTexture2"  );
    shader.GetConstantByName( &mNormal2_PS_LightAmbient, "mLightAmbient" );
    shader.GetConstantByName( &mNormal2_PS_LightDiffuse, "mLightDiffuse" );
    return shader.SetDefaults();
}
BOOL GXD::MakeShaderProgram09( void )
{
    ShaderScope shader( LoadFile( SHADER_PATH "05.Ambient3.vs.fx" ), &mAmbient3_VS_ConstantTable, &mAmbient3_VS_Shader );
    shader.GetConstantByName( &mAmbient3_VS_KeyMatrix, "mKeyMatrix" );
    shader.GetConstantByName( &mAmbient3_VS_WorldViewProjMatrix, "mWorldViewProjMatrix" );
    return shader.SetDefaults();
}
BOOL GXD::MakeShaderProgram10( void )
{
    return TRUE;
}
BOOL GXD::MakeShaderProgram11( void )
{
    return TRUE;
}
BOOL GXD::MakeShaderProgram12( void )
{
    ShaderScope shader( LoadFile( SHADER_PATH "06.Filter1.ps.fx" ), &mFilter1_PS_ConstantTable, &mFilter1_PS_Shader
        #ifdef FAST_COMPILE_SHADER
        , D3DXSHADER_OPTIMIZATION_LEVEL3
        #endif
    );
    shader.GetConstantDesc( &mFilter1_PS_Texture0, &mFilter1_PS_Texture0_DESC, "mTexture0"  );
    shader.GetConstantByName( &mFilter1_PS_Texture0PostSize, "mTexture0PostSize" );
    return shader.SetDefaults();
}
BOOL GXD::MakeShaderProgram13( void )
{
    return TRUE;
}
BOOL GXD::MakeShaderProgram14( void )
{
    ShaderScope shader( LoadFile( SHADER_PATH "07.Filter2.ps.fx" ), &mFilter2_PS_ConstantTable, &mFilter2_PS_Shader        
        #ifdef FAST_COMPILE_SHADER
        , D3DXSHADER_OPTIMIZATION_LEVEL3
        #endif
    );
    shader.GetConstantDesc( &mFilter2_PS_Texture0, &mFilter2_PS_Texture0_DESC, "mTexture0"  );
    shader.GetConstantByName( &mFilter2_PS_Texture0PostSize, "mTexture0PostSize" );
    return shader.SetDefaults();
}
BOOL GXD::MakeShaderProgram15( void )
{
    ShaderScope shader( LoadFile( SHADER_PATH "08.Shadow1.vs.fx" ), &mShadow1_VS_ConstantTable, &mShadow1_VS_Shader );
    shader.GetConstantByName( &mShadow1_VS_WorldViewProjMatrix, "mWorldViewProjMatrix" );
    return shader.SetDefaults();
}
BOOL GXD::MakeShaderProgram16( void )
{
    return TRUE;
}

float GXD::GetRandomNumber( float tMinValue, float tMaxValue )
{
    if ( tMaxValue <= tMinValue )
    {
        return (float)( (rand() % 10001 ) / 10000.0f * ( tMinValue - tMaxValue ) + tMaxValue );
    }
    return (float)( (rand() % 10001) / 10000.0f * ( tMaxValue - tMinValue ) + tMinValue );
}

float GXD::GetTotalElapsedSeconds( void )
{
    QueryPerformanceCounter( &mHighResolutionTicks );
    mTicksForTime2 = (double)mHighResolutionTicks.QuadPart;
    return (float)( ( mTicksForTime2 - mTicksForTime1 ) / mTicksForRange );
}

float GXD::GetTotalElapsedSecondsFromMMT()
{

    return ( ( timeGetTime() - m_dwEngineStartTime ) / 1000.0f );
}

void GXD::SetDefaultTextureSamplerState( void )
{
    if (mSamplerOptionValue)
    {
        mGraphicDevice->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
        mGraphicDevice->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
        mGraphicDevice->SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
        mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
        mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
        mGraphicDevice->SetSamplerState(1, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
        mGraphicDevice->SetSamplerState(1, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
        mGraphicDevice->SetSamplerState(1, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
        mGraphicDevice->SetSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
        mGraphicDevice->SetSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
        mGraphicDevice->SetSamplerState(2, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
        mGraphicDevice->SetSamplerState(2, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
        mGraphicDevice->SetSamplerState(2, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
    }
    else
    {
        mGraphicDevice->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_ANISOTROPIC);
        mGraphicDevice->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_ANISOTROPIC);
        mGraphicDevice->SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_ANISOTROPIC);
        mGraphicDevice->SetSamplerState(0, D3DSAMP_MAXANISOTROPY, mGraphicSupportInfo.MaxAnisotropy);
        mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
        mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
        mGraphicDevice->SetSamplerState(1, D3DSAMP_MINFILTER, D3DTEXF_ANISOTROPIC);
        mGraphicDevice->SetSamplerState(1, D3DSAMP_MAGFILTER, D3DTEXF_ANISOTROPIC);
        mGraphicDevice->SetSamplerState(1, D3DSAMP_MIPFILTER, D3DTEXF_ANISOTROPIC);
        mGraphicDevice->SetSamplerState(1, D3DSAMP_MAXANISOTROPY, mGraphicSupportInfo.MaxAnisotropy);
        mGraphicDevice->SetSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
        mGraphicDevice->SetSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
        mGraphicDevice->SetSamplerState(2, D3DSAMP_MINFILTER, D3DTEXF_ANISOTROPIC);
        mGraphicDevice->SetSamplerState(2, D3DSAMP_MAGFILTER, D3DTEXF_ANISOTROPIC);
        mGraphicDevice->SetSamplerState(2, D3DSAMP_MIPFILTER, D3DTEXF_ANISOTROPIC);
        mGraphicDevice->SetSamplerState(2, D3DSAMP_MAXANISOTROPY, mGraphicSupportInfo.MaxAnisotropy);
    }
    mGraphicDevice->SetSamplerState(2, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
    mGraphicDevice->SetSamplerState(2, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
}

BOOL GXD::OnLostDevice( void )
{

    m_bNeedReset = 1;

    SAFE_RELEASE( mFilterSurface[0] );
    SAFE_RELEASE( mFilterTexture[0] );
    SAFE_RELEASE( mFilterSurface[1] );
    SAFE_RELEASE( mFilterTexture[1] );

    SAFE_RELEASE( mDECLForSKIN2 );

    SAFE_RELEASE( mAmbient1_VS_Shader );
    SAFE_RELEASE( mAmbient1_VS_ConstantTable );
    SAFE_RELEASE( mAmbient1_PS_Shader );
    SAFE_RELEASE( mAmbient1_PS_ConstantTable );
    SAFE_RELEASE( mAmbient2_VS_Shader );
    SAFE_RELEASE( mAmbient2_VS_ConstantTable );
    SAFE_RELEASE( mAmbient2_PS_Shader );
    SAFE_RELEASE( mAmbient2_PS_ConstantTable );
    SAFE_RELEASE( mNormal1_VS_Shader );
    SAFE_RELEASE( mNormal1_VS_ConstantTable );
    SAFE_RELEASE( mNormal2_VS_Shader );
    SAFE_RELEASE( mNormal2_VS_ConstantTable );
    SAFE_RELEASE( mAmbient3_VS_Shader );
    SAFE_RELEASE( mAmbient3_VS_ConstantTable );
    SAFE_RELEASE( mFilter1_PS_Shader );
    SAFE_RELEASE( mFilter1_PS_ConstantTable );
    SAFE_RELEASE( mFilter2_PS_Shader );
    SAFE_RELEASE( mFilter2_PS_ConstantTable );
    SAFE_RELEASE( mShadow1_VS_Shader );
    SAFE_RELEASE( mShadow1_VS_ConstantTable );

    if (m_Atmosphere.m_bUseSilverLining)
        m_Atmosphere.SaveEnvironments( true );

    return 1;
}

BOOL GXD::OnResetDevice( void )
{
    if (m_bNeedReset == 1)
    {
        if (m_Atmosphere.m_bUseSilverLining)
            m_Atmosphere.ResetDevice();
        if (
            !SUCCEEDED( mGraphicDevice->CreateVertexDeclaration( mVertexElementForSKIN2, &mDECLForSKIN2 ) ) || 
            !InitShader() 
            )
        {
            return 0;
        }
        m_bNeedReset = 0;
    }
    return 1;
}

#ifdef USE_SHADOW
void GXD::BeginForLowShadow( void )
{
	CVOID_ARG0_AUTO_MEMBER( GXD, BeginForLowShadow, 0x00404F20 );
/*
    TW2AddIn::GXD *v0; // ecx
    TW2AddIn::GXD *self; // esi
    D3DXVECTOR3 *v2; // edi

    self = v0;
    v0->mLightDirectionForShadow.x = v0->mLight.Direction.x;
    v2 = &v0->mLightDirectionForShadow;
    v0->mLightDirectionForShadow.y = 0.0f;
    v0->mLightDirectionForShadow.z = v0->mLight.Direction.z;
    D3DXVec3Normalize(&v0->mLightDirectionForShadow, &v0->mLightDirectionForShadow);
    mLightDirectionForShadow.y = -1.0f;
    D3DXVec3Normalize(v2, v2);
    mGraphicDevice->SetRenderState(mGraphicDevice, D3DRS_LIGHTING, 0);
    mGraphicDevice->SetRenderState(mGraphicDevice, D3DRS_SHADEMODE, 1);
    mGraphicDevice->SetRenderState(mGraphicDevice, D3DRS_ZWRITEENABLE, 0);
    mGraphicDevice->SetRenderState(mGraphicDevice, D3DRS_STENCILENABLE, 1);
    mGraphicDevice->SetRenderState(mGraphicDevice, D3DRS_STENCILFUNC, 3);
    mGraphicDevice->SetRenderState(mGraphicDevice, D3DRS_STENCILPASS, 7);
    mGraphicDevice->SetRenderState(mGraphicDevice, D3DRS_ALPHABLENDENABLE, 1);
    mGraphicDevice->SetRenderState(mGraphicDevice, D3DRS_SRCBLEND, 5);
    mGraphicDevice->SetRenderState(mGraphicDevice, D3DRS_DESTBLEND, 6);
    mGraphicDevice->SetRenderState(mGraphicDevice, D3DRS_TEXTUREFACTOR, ((mLight.Diffuse.g + mLight.Diffuse.r + mLight.Diffuse.b) / 3.0 * 128.0) << 24);
    mGraphicDevice->SetTextureStageState(mGraphicDevice, 0, D3DTSS_COLOROP, 2);
    mGraphicDevice->SetTextureStageState(mGraphicDevice, 0, D3DTSS_COLORARG1, 3);
    mGraphicDevice->SetTextureStageState(mGraphicDevice, 0, D3DTSS_ALPHAARG1, 3);
*/
}

void GXD::EndForLowShadow( void )
{
	CVOID_ARG0_AUTO_MEMBER( GXD, EndForLowShadow, 0x004050D0 );
/*
    TW2AddIn::GXD *v0; // ecx
    TW2AddIn::GXD *self; // esi

    self = v0;
    (*v0->mGraphicDevice)->SetTextureStageState(v0->mGraphicDevice, 0, D3DTSS_ALPHAARG1, 2);
    mGraphicDevice->SetTextureStageState(mGraphicDevice, 0, D3DTSS_COLORARG1, 2);
    mGraphicDevice->SetTextureStageState(mGraphicDevice, 0, D3DTSS_COLOROP, 4);
    mGraphicDevice->SetRenderState(mGraphicDevice, D3DRS_TEXTUREFACTOR, -1);
    mGraphicDevice->SetRenderState(mGraphicDevice, D3DRS_DESTBLEND, 1);
    mGraphicDevice->SetRenderState(mGraphicDevice, D3DRS_SRCBLEND, 2);
    mGraphicDevice->SetRenderState(mGraphicDevice, D3DRS_ALPHABLENDENABLE, 0);
    mGraphicDevice->SetRenderState(mGraphicDevice, D3DRS_STENCILPASS, 1);
    mGraphicDevice->SetRenderState(mGraphicDevice, D3DRS_STENCILFUNC, 8);
    mGraphicDevice->SetRenderState(mGraphicDevice, D3DRS_STENCILENABLE, 0);
    mGraphicDevice->SetRenderState(mGraphicDevice, D3DRS_ZWRITEENABLE, 1);
    mGraphicDevice->SetRenderState(mGraphicDevice, D3DRS_SHADEMODE, 2);
    mGraphicDevice->SetRenderState(mGraphicDevice, D3DRS_LIGHTING, 1);
*/
}
#endif

void GXD::ProcessForFilter( void )
{
    float Height; 
    float Width;
    IDirect3DSurface9* pBackBuffer;

    if (mFilterOptionValue != 1)
    {
        SAFE_RELEASE(mFilterTexture[0]);
        SAFE_RELEASE(mFilterSurface[0]);
        SAFE_RELEASE(mFilterTexture[1]);
        SAFE_RELEASE(mFilterSurface[1]);
        return;
    }
    Width = (float)( mScreenXSize / 2 );
    Height = (float)( mScreenYSize / 2 );
    if (!mFilterTexture[0])
    {
        if (FAILED(D3DXCreateTexture(mGraphicDevice, (UINT)Width, (UINT)Height, 1, 1, D3DFMT_X8R8G8B8, D3DPOOL_DEFAULT, &mFilterTexture[0])))
            return;
        if (FAILED(mFilterTexture[0]->GetSurfaceLevel(0, &mFilterSurface[0])))
        {
            SAFE_RELEASE(mFilterTexture[0]);
            return;
        }
    }
    if (!mFilterTexture[1])
    {
        if (FAILED(D3DXCreateTexture(mGraphicDevice, (UINT)Width, (UINT)Height, 1, 1, D3DFMT_X8R8G8B8, D3DPOOL_DEFAULT, &mFilterTexture[1])))
            return;
        if (FAILED(mFilterTexture[1]->GetSurfaceLevel(0, &mFilterSurface[1])))
        {
            SAFE_RELEASE(mFilterTexture[1]);
            return;
        }
    }

    if (FAILED(mGraphicDevice->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &pBackBuffer)))
    {
        return;
    }
    if (FAILED(mGraphicDevice->StretchRect(pBackBuffer, 0, mFilterSurface[0], 0, D3DTEXF_LINEAR)))
    {
        SAFE_RELEASE(pBackBuffer);
        return;
    }

    mGraphicDevice->SetRenderState(D3DRS_ZENABLE, 0);
    mGraphicDevice->SetRenderState(D3DRS_LIGHTING, 0);

    mGraphicDevice->EndScene();

    typedef struct _FILTERPLANE
    {
        float a;
        float b;
        float c;
        float d;
        float e;
        float f;
        _FILTERPLANE(float _a = 0.0f, float _b = 0.0f, float _c = 0.0f, float _d = 0.0f, float _e = 0.0f, float _f = 0.0f)
        {
            a = _a;
            b = _b;
            c = _c;
            d = _d;
            e = _e;
            f = _f;
        }
    } FILTERPLANE;
    FILTERPLANE v24[4];
    v24[0] = FILTERPLANE(0.0f, Height, 0.0f, 1.0f, 0.0f, 1.0f);
    v24[1] = FILTERPLANE(0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    v24[2] = FILTERPLANE(Width, Height, 0.0f, 1.0f, 1.0f, 1.0f);
    v24[3] = FILTERPLANE(Width, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f);

    mGraphicDevice->SetRenderTarget(0, mFilterSurface[0]);
    mGraphicDevice->BeginScene();
    mPresentShaderProgramNumber = 6;
    mGraphicDevice->SetVertexShader(0);
    mGraphicDevice->SetPixelShader(mFilter1_PS_Shader);
    mGraphicDevice->SetFVF(260);
    mGraphicDevice->SetTexture(mFilter1_PS_Texture0_DESC.RegisterIndex, mFilterTexture[0]);
    mGraphicDevice->SetSamplerState(mFilter1_PS_Texture0_DESC.RegisterIndex, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
    mGraphicDevice->SetSamplerState(mFilter1_PS_Texture0_DESC.RegisterIndex, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
    mFilter1_PS_ConstantTable->SetFloat(mGraphicDevice, mFilter1_PS_Texture0PostSize, Width);
    mGraphicDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, v24, sizeof(FILTERPLANE));
    mGraphicDevice->SetSamplerState(mFilter1_PS_Texture0_DESC.RegisterIndex, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
    mGraphicDevice->SetSamplerState(mFilter1_PS_Texture0_DESC.RegisterIndex, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
    mGraphicDevice->EndScene();

    mGraphicDevice->SetRenderTarget(0, mFilterSurface[1]);
    mGraphicDevice->BeginScene();
    mPresentShaderProgramNumber = 7;
    mGraphicDevice->SetVertexShader(0);
    mGraphicDevice->SetPixelShader(mFilter2_PS_Shader);
    mGraphicDevice->SetFVF(260);
    mGraphicDevice->SetTexture(mFilter2_PS_Texture0_DESC.RegisterIndex, mFilterTexture[1]);
    mGraphicDevice->SetSamplerState(mFilter2_PS_Texture0_DESC.RegisterIndex, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
    mGraphicDevice->SetSamplerState(mFilter2_PS_Texture0_DESC.RegisterIndex, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
    mFilter2_PS_ConstantTable->SetFloat(mGraphicDevice, mFilter2_PS_Texture0PostSize, Height);
    mGraphicDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, &v24[2], sizeof(FILTERPLANE));
    mGraphicDevice->SetSamplerState(mFilter2_PS_Texture0_DESC.RegisterIndex, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
    mGraphicDevice->SetSamplerState(mFilter2_PS_Texture0_DESC.RegisterIndex, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
    mGraphicDevice->EndScene();

    Width = (float)mScreenXSize;
    Height = (float)mScreenYSize;
    v24[0] = FILTERPLANE(0.0f, Height, 0.0f, 1.0f, 0.0f, 1.0f);
    v24[1] = FILTERPLANE(0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    v24[2] = FILTERPLANE(Width, Height, 0.0f, 1.0f, 1.0f, 1.0f);
    v24[3] = FILTERPLANE(Width, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f);

    mGraphicDevice->SetRenderTarget(0, pBackBuffer);
    mGraphicDevice->BeginScene();
    mPresentShaderProgramNumber = 0;
    mGraphicDevice->SetVertexShader(0);
    mGraphicDevice->SetPixelShader(0);
    mGraphicDevice->SetFVF(260);
    mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    mGraphicDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCCOLOR);
    mGraphicDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
    mGraphicDevice->SetTexture(0, mFilterTexture[0]);
    mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
    mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
    mGraphicDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, v24, sizeof(FILTERPLANE));
    mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
    mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
    mGraphicDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO);
    mGraphicDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
    mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
    mGraphicDevice->SetRenderState(D3DRS_LIGHTING, 1);
    mGraphicDevice->SetRenderState(D3DRS_ZENABLE, 1);

    SAFE_RELEASE(pBackBuffer);
}

void GXD::CalculateFrustum( void )
{
    float v1; // [esp+4h] [ebp-64h]
    float v2; // [esp+8h] [ebp-60h]
    float v3; // [esp+Ch] [ebp-5Ch]
    float v4; // [esp+10h] [ebp-58h]
    float v5; // [esp+14h] [ebp-54h]
    float X; // [esp+18h] [ebp-50h]
    D3DXMATRIX v8; // [esp+20h] [ebp-48h] BYREF
    float v9; // [esp+64h] [ebp-4h]

    D3DXMatrixMultiply( &v8, &mViewMatrix, &mPerspectiveMatrix );
    mFrustumPlane[0][0] = v8._14 + v8._11;
    mFrustumPlane[0][1] = v8._24 + v8._21;
    mFrustumPlane[0][2] = v8._34 + v8._31;
    mFrustumPlane[0][3] = v8._44 + v8._41;
    X = mFrustumPlane[0][0] * mFrustumPlane[0][0]
        + mFrustumPlane[0][1] * mFrustumPlane[0][1]
        + mFrustumPlane[0][2] * mFrustumPlane[0][2];
    v9 = 1.0f / sqrtf(X);
    mFrustumPlane[0][0] = mFrustumPlane[0][0] * v9;
    mFrustumPlane[0][1] = mFrustumPlane[0][1] * v9;
    mFrustumPlane[0][2] = mFrustumPlane[0][2] * v9;
    mFrustumPlane[0][3] = mFrustumPlane[0][3] * v9;
    mFrustumPlane[1][0] = v8._14 - v8._11;
    mFrustumPlane[1][1] = v8._24 - v8._21;
    mFrustumPlane[1][2] = v8._34 - v8._31;
    mFrustumPlane[1][3] = v8._44 - v8._41;
    v5 = mFrustumPlane[1][0] * mFrustumPlane[1][0]
        + mFrustumPlane[1][1] * mFrustumPlane[1][1]
        + mFrustumPlane[1][2] * mFrustumPlane[1][2];
    v9 = 1.0f / sqrtf(v5);
    mFrustumPlane[1][0] = mFrustumPlane[1][0] * v9;
    mFrustumPlane[1][1] = mFrustumPlane[1][1] * v9;
    mFrustumPlane[1][2] = mFrustumPlane[1][2] * v9;
    mFrustumPlane[1][3] = mFrustumPlane[1][3] * v9;
    mFrustumPlane[2][0] = v8._14 + v8._12;
    mFrustumPlane[2][1] = v8._24 + v8._22;
    mFrustumPlane[2][2] = v8._34 + v8._32;
    mFrustumPlane[2][3] = v8._44 + v8._42;
    v4 = mFrustumPlane[2][0] * mFrustumPlane[2][0]
        + mFrustumPlane[2][1] * mFrustumPlane[2][1]
        + mFrustumPlane[2][2] * mFrustumPlane[2][2];
    v9 = 1.0f / sqrtf(v4);
    mFrustumPlane[2][0] = mFrustumPlane[2][0] * v9;
    mFrustumPlane[2][1] = mFrustumPlane[2][1] * v9;
    mFrustumPlane[2][2] = mFrustumPlane[2][2] * v9;
    mFrustumPlane[2][3] = mFrustumPlane[2][3] * v9;
    mFrustumPlane[3][0] = v8._14 - v8._12;
    mFrustumPlane[3][1] = v8._24 - v8._22;
    mFrustumPlane[3][2] = v8._34 - v8._32;
    mFrustumPlane[3][3] = v8._44 - v8._42;
    v3 = mFrustumPlane[3][0] * mFrustumPlane[3][0]
        + mFrustumPlane[3][1] * mFrustumPlane[3][1]
        + mFrustumPlane[3][2] * mFrustumPlane[3][2];
    v9 = 1.0f / sqrtf(v3);
    mFrustumPlane[3][0] = mFrustumPlane[3][0] * v9;
    mFrustumPlane[3][1] = mFrustumPlane[3][1] * v9;
    mFrustumPlane[3][2] = mFrustumPlane[3][2] * v9;
    mFrustumPlane[3][3] = mFrustumPlane[3][3] * v9;
    mFrustumPlane[4][0] = v8._13;
    mFrustumPlane[4][1] = v8._23;
    mFrustumPlane[4][2] = v8._33;
    mFrustumPlane[4][3] = v8._43;
    v2 = mFrustumPlane[4][0] * mFrustumPlane[4][0]
        + mFrustumPlane[4][1] * mFrustumPlane[4][1]
        + mFrustumPlane[4][2] * mFrustumPlane[4][2];
    v9 = 1.0f / sqrtf(v2);
    mFrustumPlane[4][0] = mFrustumPlane[4][0] * v9;
    mFrustumPlane[4][1] = mFrustumPlane[4][1] * v9;
    mFrustumPlane[4][2] = mFrustumPlane[4][2] * v9;
    mFrustumPlane[4][3] = mFrustumPlane[4][3] * v9;
    mFrustumPlane[5][0] = v8._14 - v8._13;
    mFrustumPlane[5][1] = v8._24 - v8._23;
    mFrustumPlane[5][2] = v8._34 - v8._33;
    mFrustumPlane[5][3] = v8._44 - v8._43;
    v1 = mFrustumPlane[5][0] * mFrustumPlane[5][0]
        + mFrustumPlane[5][1] * mFrustumPlane[5][1]
        + mFrustumPlane[5][2] * mFrustumPlane[5][2];
    v9 = 1.0f / sqrtf(v1);
    mFrustumPlane[5][0] = mFrustumPlane[5][0] * v9;
    mFrustumPlane[5][1] = mFrustumPlane[5][1] * v9;
    mFrustumPlane[5][2] = mFrustumPlane[5][2] * v9;
    mFrustumPlane[5][3] = mFrustumPlane[5][3] * v9;
}

BOOL GXD::CheckPointInFrustum( float tPoint[3] )
{
    if ( mFrustumPlane[0][0] * tPoint[0]
        + mFrustumPlane[0][1] * tPoint[1]
        + mFrustumPlane[0][2] * tPoint[2]
        + mFrustumPlane[0][3] < 0.0f )
        return 0;
    if ( mFrustumPlane[1][0] * tPoint[0]
        + mFrustumPlane[1][1] * tPoint[1]
        + mFrustumPlane[1][2] * tPoint[2]
        + mFrustumPlane[1][3] < 0.0f )
        return 0;
    if ( mFrustumPlane[2][0] * tPoint[0]
        + mFrustumPlane[2][1] * tPoint[1]
        + mFrustumPlane[2][2] * tPoint[2]
        + mFrustumPlane[2][3] < 0.0f )
        return 0;
    if ( mFrustumPlane[3][0] * tPoint[0]
        + mFrustumPlane[3][1] * tPoint[1]
        + mFrustumPlane[3][2] * tPoint[2]
        + mFrustumPlane[3][3] < 0.0f )
        return 0;
    if ( mFrustumPlane[4][0] * tPoint[0]
        + mFrustumPlane[4][1] * tPoint[1]
        + mFrustumPlane[4][2] * tPoint[2]
        + mFrustumPlane[4][3] >= 0.0f )
        return mFrustumPlane[5][0] * tPoint[0]
        + mFrustumPlane[5][1] * tPoint[1]
        + mFrustumPlane[5][2] * tPoint[2]
        + mFrustumPlane[5][3] >= 0.0f;
    return 0;
}

BOOL GXD::CheckPointInFrustumWithoutFarPlane( float tPoint[3] )
{
    if ( mFrustumPlane[0][0] * tPoint[0]
        + mFrustumPlane[0][1] * tPoint[1]
        + mFrustumPlane[0][2] * tPoint[2]
        + mFrustumPlane[0][3] < 0.0f )
        return 0;
    if ( mFrustumPlane[1][0] * tPoint[0]
        + mFrustumPlane[1][1] * tPoint[1]
        + mFrustumPlane[1][2] * tPoint[2]
        + mFrustumPlane[1][3] < 0.0f )
        return 0;
    if ( mFrustumPlane[2][0] * tPoint[0]
        + mFrustumPlane[2][1] * tPoint[1]
        + mFrustumPlane[2][2] * tPoint[2]
        + mFrustumPlane[2][3] < 0.0f )
        return 0;
    if ( mFrustumPlane[3][0] * tPoint[0]
        + mFrustumPlane[3][1] * tPoint[1]
        + mFrustumPlane[3][2] * tPoint[2]
        + mFrustumPlane[3][3] >= 0.0f )
        return mFrustumPlane[4][0] * tPoint[0]
        + mFrustumPlane[4][1] * tPoint[1]
        + mFrustumPlane[4][2] * tPoint[2]
        + mFrustumPlane[4][3] >= 0.0f;
    return 0;
}

#define RetFrustum() \
    if ( tRadius > mFrustumPlane[0][0] * tCenter[0] + mFrustumPlane[0][1] * tCenter[1] + mFrustumPlane[0][2] * tCenter[2] + mFrustumPlane[0][3] ) \
        return 0; \
    if ( tRadius > mFrustumPlane[1][0] * tCenter[0] + mFrustumPlane[1][1] * tCenter[1] + mFrustumPlane[1][2] * tCenter[2] + mFrustumPlane[1][3]) \
        return 0; \
    if ( tRadius > mFrustumPlane[2][0] * tCenter[0] + mFrustumPlane[2][1] * tCenter[1] + mFrustumPlane[2][2] * tCenter[2] + mFrustumPlane[2][3] ) \
        return 0; \
    if ( tRadius > mFrustumPlane[3][0] * tCenter[0] + mFrustumPlane[3][1] * tCenter[1] + mFrustumPlane[3][2] * tCenter[2] + mFrustumPlane[3][3] ) \
        return 0; \
    if ( tRadius > mFrustumPlane[4][0] * tCenter[0] + mFrustumPlane[4][1] * tCenter[1] + mFrustumPlane[4][2] * tCenter[2] + mFrustumPlane[4][3] ) \
        return 0; \
    return tRadius <= mFrustumPlane[5][0] * tCenter[0] + mFrustumPlane[5][1] * tCenter[1] + mFrustumPlane[5][2] * tCenter[2] + mFrustumPlane[5][3]; \


BOOL GXD::CheckSphereInFrustum( float tCenter[3], float tRadius )
{
    tRadius = tRadius * -1.0f;
    RetFrustum();
}

BOOL GXD::CheckSphereInFrustumForWorld( float tCenter[3], float tRadius )
{
    tRadius = tRadius * -2.0f;
    RetFrustum();
}

BOOL GXD::CheckBoxInFrustum( float tBoxMin[3], float tBoxMax[3] )
{
    if ( mFrustumPlane[0][0] * tBoxMin[0]
        + mFrustumPlane[0][1] * tBoxMin[1]
        + mFrustumPlane[0][2] * tBoxMin[2]
        + mFrustumPlane[0][3] < 0.0f
        && mFrustumPlane[0][0] * tBoxMax[0]
        + mFrustumPlane[0][1] * tBoxMin[1]
        + mFrustumPlane[0][2] * tBoxMin[2]
        + mFrustumPlane[0][3] < 0.0f
        && mFrustumPlane[0][0] * tBoxMax[0]
        + mFrustumPlane[0][1] * tBoxMin[1]
        + mFrustumPlane[0][2] * tBoxMax[2]
        + mFrustumPlane[0][3] < 0.0f
        && mFrustumPlane[0][0] * tBoxMin[0]
        + mFrustumPlane[0][1] * tBoxMin[1]
        + mFrustumPlane[0][2] * tBoxMax[2]
        + mFrustumPlane[0][3] < 0.0f
        && mFrustumPlane[0][0] * tBoxMin[0]
        + mFrustumPlane[0][1] * tBoxMax[1]
        + mFrustumPlane[0][2] * tBoxMin[2]
        + mFrustumPlane[0][3] < 0.0f
        && mFrustumPlane[0][0] * tBoxMax[0]
        + mFrustumPlane[0][1] * tBoxMax[1]
        + mFrustumPlane[0][2] * tBoxMin[2]
        + mFrustumPlane[0][3] < 0.0f
        && mFrustumPlane[0][0] * tBoxMax[0]
        + mFrustumPlane[0][1] * tBoxMax[1]
        + mFrustumPlane[0][2] * tBoxMax[2]
        + mFrustumPlane[0][3] < 0.0f
        && mFrustumPlane[0][0] * tBoxMin[0]
        + mFrustumPlane[0][1] * tBoxMax[1]
        + mFrustumPlane[0][2] * tBoxMax[2]
        + mFrustumPlane[0][3] < 0.0f )
    {
        return 0;
    }
    if ( mFrustumPlane[1][0] * tBoxMin[0]
        + mFrustumPlane[1][1] * tBoxMin[1]
        + mFrustumPlane[1][2] * tBoxMin[2]
        + mFrustumPlane[1][3] < 0.0f
        && mFrustumPlane[1][0] * tBoxMax[0]
        + mFrustumPlane[1][1] * tBoxMin[1]
        + mFrustumPlane[1][2] * tBoxMin[2]
        + mFrustumPlane[1][3] < 0.0f
        && mFrustumPlane[1][0] * tBoxMax[0]
        + mFrustumPlane[1][1] * tBoxMin[1]
        + mFrustumPlane[1][2] * tBoxMax[2]
        + mFrustumPlane[1][3] < 0.0f
        && mFrustumPlane[1][0] * tBoxMin[0]
        + mFrustumPlane[1][1] * tBoxMin[1]
        + mFrustumPlane[1][2] * tBoxMax[2]
        + mFrustumPlane[1][3] < 0.0f
        && mFrustumPlane[1][0] * tBoxMin[0]
        + mFrustumPlane[1][1] * tBoxMax[1]
        + mFrustumPlane[1][2] * tBoxMin[2]
        + mFrustumPlane[1][3] < 0.0f
        && mFrustumPlane[1][0] * tBoxMax[0]
        + mFrustumPlane[1][1] * tBoxMax[1]
        + mFrustumPlane[1][2] * tBoxMin[2]
        + mFrustumPlane[1][3] < 0.0f
        && mFrustumPlane[1][0] * tBoxMax[0]
        + mFrustumPlane[1][1] * tBoxMax[1]
        + mFrustumPlane[1][2] * tBoxMax[2]
        + mFrustumPlane[1][3] < 0.0f
        && mFrustumPlane[1][0] * tBoxMin[0]
        + mFrustumPlane[1][1] * tBoxMax[1]
        + mFrustumPlane[1][2] * tBoxMax[2]
        + mFrustumPlane[1][3] < 0.0f )
    {
        return 0;
    }
    if ( mFrustumPlane[2][0] * tBoxMin[0]
        + mFrustumPlane[2][1] * tBoxMin[1]
        + mFrustumPlane[2][2] * tBoxMin[2]
        + mFrustumPlane[2][3] < 0.0f
        && mFrustumPlane[2][0] * tBoxMax[0]
        + mFrustumPlane[2][1] * tBoxMin[1]
        + mFrustumPlane[2][2] * tBoxMin[2]
        + mFrustumPlane[2][3] < 0.0f
        && mFrustumPlane[2][0] * tBoxMax[0]
        + mFrustumPlane[2][1] * tBoxMin[1]
        + mFrustumPlane[2][2] * tBoxMax[2]
        + mFrustumPlane[2][3] < 0.0f
        && mFrustumPlane[2][0] * tBoxMin[0]
        + mFrustumPlane[2][1] * tBoxMin[1]
        + mFrustumPlane[2][2] * tBoxMax[2]
        + mFrustumPlane[2][3] < 0.0f
        && mFrustumPlane[2][0] * tBoxMin[0]
        + mFrustumPlane[2][1] * tBoxMax[1]
        + mFrustumPlane[2][2] * tBoxMin[2]
        + mFrustumPlane[2][3] < 0.0f
        && mFrustumPlane[2][0] * tBoxMax[0]
        + mFrustumPlane[2][1] * tBoxMax[1]
        + mFrustumPlane[2][2] * tBoxMin[2]
        + mFrustumPlane[2][3] < 0.0f
        && mFrustumPlane[2][0] * tBoxMax[0]
        + mFrustumPlane[2][1] * tBoxMax[1]
        + mFrustumPlane[2][2] * tBoxMax[2]
        + mFrustumPlane[2][3] < 0.0f
        && mFrustumPlane[2][0] * tBoxMin[0]
        + mFrustumPlane[2][1] * tBoxMax[1]
        + mFrustumPlane[2][2] * tBoxMax[2]
        + mFrustumPlane[2][3] < 0.0f )
    {
        return 0;
    }
    if ( mFrustumPlane[3][0] * tBoxMin[0]
        + mFrustumPlane[3][1] * tBoxMin[1]
        + mFrustumPlane[3][2] * tBoxMin[2]
        + mFrustumPlane[3][3] < 0.0f
        && mFrustumPlane[3][0] * tBoxMax[0]
        + mFrustumPlane[3][1] * tBoxMin[1]
        + mFrustumPlane[3][2] * tBoxMin[2]
        + mFrustumPlane[3][3] < 0.0f
        && mFrustumPlane[3][0] * tBoxMax[0]
        + mFrustumPlane[3][1] * tBoxMin[1]
        + mFrustumPlane[3][2] * tBoxMax[2]
        + mFrustumPlane[3][3] < 0.0f
        && mFrustumPlane[3][0] * tBoxMin[0]
        + mFrustumPlane[3][1] * tBoxMin[1]
        + mFrustumPlane[3][2] * tBoxMax[2]
        + mFrustumPlane[3][3] < 0.0f
        && mFrustumPlane[3][0] * tBoxMin[0]
        + mFrustumPlane[3][1] * tBoxMax[1]
        + mFrustumPlane[3][2] * tBoxMin[2]
        + mFrustumPlane[3][3] < 0.0f
        && mFrustumPlane[3][0] * tBoxMax[0]
        + mFrustumPlane[3][1] * tBoxMax[1]
        + mFrustumPlane[3][2] * tBoxMin[2]
        + mFrustumPlane[3][3] < 0.0f
        && mFrustumPlane[3][0] * tBoxMax[0]
        + mFrustumPlane[3][1] * tBoxMax[1]
        + mFrustumPlane[3][2] * tBoxMax[2]
        + mFrustumPlane[3][3] < 0.0f
        && mFrustumPlane[3][0] * tBoxMin[0]
        + mFrustumPlane[3][1] * tBoxMax[1]
        + mFrustumPlane[3][2] * tBoxMax[2]
        + mFrustumPlane[3][3] < 0.0f )
    {
        return 0;
    }
    if ( mFrustumPlane[4][0] * tBoxMin[0]
        + mFrustumPlane[4][1] * tBoxMin[1]
        + mFrustumPlane[4][2] * tBoxMin[2]
        + mFrustumPlane[4][3] < 0.0f
        && mFrustumPlane[4][0] * tBoxMax[0]
        + mFrustumPlane[4][1] * tBoxMin[1]
        + mFrustumPlane[4][2] * tBoxMin[2]
        + mFrustumPlane[4][3] < 0.0f
        && mFrustumPlane[4][0] * tBoxMax[0]
        + mFrustumPlane[4][1] * tBoxMin[1]
        + mFrustumPlane[4][2] * tBoxMax[2]
        + mFrustumPlane[4][3] < 0.0f
        && mFrustumPlane[4][0] * tBoxMin[0]
        + mFrustumPlane[4][1] * tBoxMin[1]
        + mFrustumPlane[4][2] * tBoxMax[2]
        + mFrustumPlane[4][3] < 0.0f
        && mFrustumPlane[4][0] * tBoxMin[0]
        + mFrustumPlane[4][1] * tBoxMax[1]
        + mFrustumPlane[4][2] * tBoxMin[2]
        + mFrustumPlane[4][3] < 0.0f
        && mFrustumPlane[4][0] * tBoxMax[0]
        + mFrustumPlane[4][1] * tBoxMax[1]
        + mFrustumPlane[4][2] * tBoxMin[2]
        + mFrustumPlane[4][3] < 0.0f
        && mFrustumPlane[4][0] * tBoxMax[0]
        + mFrustumPlane[4][1] * tBoxMax[1]
        + mFrustumPlane[4][2] * tBoxMax[2]
        + mFrustumPlane[4][3] < 0.0f
        && mFrustumPlane[4][0] * tBoxMin[0]
        + mFrustumPlane[4][1] * tBoxMax[1]
        + mFrustumPlane[4][2] * tBoxMax[2]
        + mFrustumPlane[4][3] < 0.0f )
    {
        return 0;
    }
    return mFrustumPlane[5][0] * tBoxMin[0]
        + mFrustumPlane[5][1] * tBoxMin[1]
        + mFrustumPlane[5][2] * tBoxMin[2]
        + mFrustumPlane[5][3] >= 0.0f
        || mFrustumPlane[5][0] * tBoxMax[0]
        + mFrustumPlane[5][1] * tBoxMin[1]
        + mFrustumPlane[5][2] * tBoxMin[2]
        + mFrustumPlane[5][3] >= 0.0f
        || mFrustumPlane[5][0] * tBoxMax[0]
        + mFrustumPlane[5][1] * tBoxMin[1]
        + mFrustumPlane[5][2] * tBoxMax[2]
        + mFrustumPlane[5][3] >= 0.0f
        || mFrustumPlane[5][0] * tBoxMin[0]
        + mFrustumPlane[5][1] * tBoxMin[1]
        + mFrustumPlane[5][2] * tBoxMax[2]
        + mFrustumPlane[5][3] >= 0.0f
        || mFrustumPlane[5][0] * tBoxMin[0]
        + mFrustumPlane[5][1] * tBoxMax[1]
        + mFrustumPlane[5][2] * tBoxMin[2]
        + mFrustumPlane[5][3] >= 0.0f
        || mFrustumPlane[5][0] * tBoxMax[0]
        + mFrustumPlane[5][1] * tBoxMax[1]
        + mFrustumPlane[5][2] * tBoxMin[2]
        + mFrustumPlane[5][3] >= 0.0f
        || mFrustumPlane[5][0] * tBoxMax[0]
        + mFrustumPlane[5][1] * tBoxMax[1]
        + mFrustumPlane[5][2] * tBoxMax[2]
        + mFrustumPlane[5][3] >= 0.0f
        || mFrustumPlane[5][0] * tBoxMin[0]
        + mFrustumPlane[5][1] * tBoxMax[1]
        + mFrustumPlane[5][2] * tBoxMax[2]
        + mFrustumPlane[5][3] >= 0.0f;
}

void GXD::TrisProjection( float rkD[3], float akV[3][3], float *rfMin, float *rfMax )
{
    float v5; // [esp+4h] [ebp-Ch]
    float v6; // [esp+8h] [ebp-8h]
    float v7; // [esp+Ch] [ebp-4h]

    v5 = rkD[0] * akV[0][0] + rkD[1] * akV[0][1] + rkD[2] * akV[0][2];
    v6 = rkD[0] * akV[1][0] + rkD[1] * akV[1][1] + rkD[2] * akV[1][2];
    v7 = rkD[0] * akV[1][0] + rkD[1] * akV[2][1] + rkD[2] * akV[2][2];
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

void GXD::BoxProjection( float rkAxis[3], float rkOrigin[3], float akAxis[3][3], float afExtent[3], float *rfMin, float *rfMax )
{
    float x, y, z;
    float tMin;
    float tMax;

    tMin = rkAxis[0] * rkOrigin[0] + rkAxis[1] * rkOrigin[1] + rkAxis[2] * rkOrigin[2];
    x = fabsf( (rkAxis[0] * akAxis[0][0] + rkAxis[1] * akAxis[0][1] + rkAxis[2] * akAxis[0][2]) * afExtent[0] );
    y = fabsf( (rkAxis[0] * akAxis[1][0] + rkAxis[1] * akAxis[1][1] + rkAxis[2] * akAxis[1][2]) * afExtent[1] );
    z = fabsf( (rkAxis[0] * akAxis[2][0] + rkAxis[1] * akAxis[2][1] + rkAxis[2] * akAxis[2][2]) * afExtent[2] );
    tMax = x + y + z;
    *rfMin = tMin - tMax;
    *rfMax = tMin + tMax;
}

BOOL GXD::GetCompressSize( DWORD tOriginalSize, BYTE* tOriginal, DWORD* tCompressSize )
{
    BOOL result;
    BYTE* lpMem;
    DWORD dwBytes;

    dwBytes = mFCompressBound( tOriginalSize );
    lpMem = mem::alloc<BYTE*>( dwBytes );
    if ( !lpMem )
        return 0;
    result = mFCompress( lpMem, &dwBytes, tOriginal, tOriginalSize, Z_BEST_COMPRESSION ) == Z_OK;
    *tCompressSize = dwBytes;
    mem::release( &lpMem );
    return result;
}

BOOL GXD::Compress( DWORD tOriginalSize, BYTE* tOriginal, DWORD tCompressSize, BYTE* tCompress )
{
    return mFCompress( tCompress, &tCompressSize, tOriginal, tOriginalSize, Z_BEST_COMPRESSION ) == Z_OK;
}

BOOL GXD::Decompress( DWORD tCompressSize, BYTE* tCompress, DWORD tOriginalSize, BYTE* tOriginal )
{
    return mFUncompress( tOriginal, &tOriginalSize, tCompress, tCompressSize ) == Z_OK;
}

void GXD::SetLight(D3DLIGHT9* light)
{
    CopyMemory(&mLight, light, sizeof(D3DLIGHT9));
    mGraphicDevice->SetLight(0, &mLight);
}


END_NS