#ifndef SHARE_HEADER_H
#define SHARE_HEADER_H
//-------------------------------------------------------------------------------------------------
//_WIN32_WINDOWS
//-------------------------------------------------------------------------------------------------
#define _WIN32_WINDOWS												0x0500
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
//WIN32_LEAN_AND_MEAN
//-------------------------------------------------------------------------------------------------
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
//DIRECTINPUT_VERSION
//-------------------------------------------------------------------------------------------------
#define DIRECTINPUT_VERSION											0x0800
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
//DIRECTSOUND_VERSION
//-------------------------------------------------------------------------------------------------
#define DIRECTSOUND_VERSION											0x0900
//-------------------------------------------------------------------------------------------------

#ifdef _DEBUG
#define D3D_DEBUG_INFO
#endif

#ifndef SAFE_RELEASE
#define SAFE_RELEASE(p) { if(p) { p->Release(); p = NULL; } }
#endif

#ifndef SAFE_DELETE
#define SAFE_DELETE(p)  { if(p) { delete p; p = NULL; } }
#endif

#ifdef _DEBUG
#define DEBUGMSG(x) printf x
#define TRACEMSG() printf( "[%s](%s:%d) TRACE\n", __FUNCTION__, __FILE__, __LINE__  )
#else
#define DEBUGMSG(x)
#define TRACEMSG()
#endif

//#define DEV_MODE
#ifdef DEV_MODE
#define USE_TRACE
#define OPEN_CONSOLE
#endif
#define TRACEI() printf( "%s,%s,%d\n",__FILE__,__FUNCTION__,__LINE__)
#ifdef USE_TRACE
#define TRACE() TRACEI()
#else
#define TRACE()
#endif


//#include "Atmosphere.h"
//#include "RenderStateMgr.h"
//#include "TextureStageStateMgr.h"
//#include "BillboardStringMgr.h"
//#include "Frustum.h"
//#include "MiniMap.h"
//#include "WorldMobjectScale.h"

//-------------------------------------------------------------------------------------------------
//DEFINE_GXD_VERSION
//-------------------------------------------------------------------------------------------------
#define GXD_VERSION													"VER3.0"
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
//DEFINE_MACRO
//-------------------------------------------------------------------------------------------------
#define F_EPSILON													0.0001f
#define FLOAT_EQUAL( a, b )											( ( ( ( b) - F_EPSILON ) < ( a) ) && ( ( a) < ( ( b) + F_EPSILON ) ) )
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
//HEADER
//-------------------------------------------------------------------------------------------------
#include <windows.h>
#include <windowsx.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <mmsystem.h>
#include <Ole2.h>
#include <io.h>
#include <fcntl.h>
#include <ddraw.h>
#include <d3d9.h>
#include <d3dx9.h>
#include <dsound.h>
#include <dinput.h>
#include <map>
#include <string>
#include <shellapi.h>
#include <shlwapi.h>
#include <Imm.h>
#include <DXGI.h>
//#include <vorbis\\vorbisfile.h>



typedef DWORD(*FCompressBound)(DWORD tSourceLength);
typedef int (*FCompress)(BYTE* tDest, DWORD* tDestLength, BYTE* tSource, DWORD tSourceLength, int tLevel);
typedef int (*FUncompress)(BYTE* tDest, DWORD* tDestLength, BYTE* tSource, DWORD tSourceLength);

#define MAX_SAVE_SHADOW_VERTEX_NUM									10000
//MAX_DRAW_SHADOW_TRIS_NUM
#define MAX_DRAW_SHADOW_TRIS_NUM									10000
//MAX_DRAW_SHADOW_VERTEX_NUM
#define MAX_DRAW_SHADOW_VERTEX_NUM									100000

//-------------------------------------------------------------------------------------------------
//DEFINE_NAMESPACE
//-------------------------------------------------------------------------------------------------
#ifndef __cplusplus
#define NS_BEGIN struct TW2AddIn {
#define NS_END };
#define NSAPI TW2AddIn::
#define BEGIN_NS
#define NE_NS
#else
#define NS_BEGIN namespace TW2AddIn {
#define NS_END };
#define NSAPI
#define BEGIN_NS NS_BEGIN
#define END_NS NS_END
#endif


//-------------------------------------------------------------------------------------------------
//DEFINE_INSTANCE_WRAPPER
//-------------------------------------------------------------------------------------------------

#ifndef DECLARE_CLASS_H
#define DECLARE_CLASS_H
#ifndef __cplusplus
#define BEGIN_CLASS( name ) typedef struct name {
#define END_CLASS( name ) } name;
#define CTOR( name )
#define FRIEND_CLASS( name ) struct name;
#else
#define BEGIN_CLASS( name ) class name { public:
#define END_CLASS( name ) };
#define CTOR( name ) name( void )
#define FRIEND_CLASS( name ) class name;
#endif
#endif //DECLARE_CLASS_H



#endif //SHARE_HEADER_H

#ifndef _USREXE

#ifndef DEF_ARG_IMP
#define DEF_ARG_IMP
#define STDVOID_ARG0(class_name,function_name,function_addr)\
typedef void(__stdcall* class_name##__##function_name)(); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
p##class_name##__##function_name();

#define STDRET_ARG0(return_type,class_name,function_name,function_addr)\
typedef return_type(__stdcall* class_name##__##function_name)(); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
return_type result = p##class_name##__##function_name();

#define STDRET_ARG1(return_type,class_name,function_name,function_addr,a1,v1)\
typedef return_type(__stdcall* class_name##__##function_name)(a1); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
return_type result = p##class_name##__##function_name(v1);

#define STDRET_ARG2(return_type,class_name,function_name,function_addr,a1,v1,a2,v2)\
typedef return_type(__stdcall* class_name##__##function_name)(a1,a2); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
return_type result = p##class_name##__##function_name(v1,v2);

#define STDRET_ARG3(return_type,class_name,function_name,function_addr,a1,v1,a2,v2,a3,v3)\
typedef return_type(__stdcall* class_name##__##function_name)(a1,a2,a3); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
return_type result = p##class_name##__##function_name(v1,v2,v3);

#define STDRET_ARG4(return_type,class_name,function_name,function_addr,a1,v1,a2,v2,a3,v3,a4,v4)\
typedef return_type(__stdcall* class_name##__##function_name)(a1,a2,a3,a4); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
return_type result = p##class_name##__##function_name(v1,v2,v3,v4);


#define CVOID_ARG0(class_name,function_name,function_addr,member_addr) typedef void(__thiscall* class_name##__##function_name)(class_name*); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
p##class_name##__##function_name(member_addr)

#define CVOID_ARG1(class_name,function_name,function_addr,member_addr,a1,v1) typedef void(__thiscall* class_name##__##function_name)(class_name*,a1); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
p##class_name##__##function_name(member_addr, v1)

#define CVOID_ARG2(class_name,function_name,function_addr,member_addr,a1,v1,a2,v2) typedef void(__thiscall* class_name##__##function_name)(class_name*,a1,a2); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
p##class_name##__##function_name(member_addr,v1,v2)

#define CVOID_ARG3(class_name,function_name,function_addr,member_addr,a1,v1,a2,v2,a3,v3 ) typedef void(__thiscall* class_name##__##function_name)(class_name*,a1,a2,a3); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
p##class_name##__##function_name(member_addr,v1,v2,v3)

#define CVOID_ARG4(class_name,function_name,function_addr, member_addr,a1,v1,a2,v2,a3,v3,a4,v4 ) typedef void(__thiscall* class_name##__##function_name)(class_name*,a1,a2,a3,a4); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
p##class_name##__##function_name(member_addr, v1, v2, v3, v4)

#define CVOID_ARG5(class_name,function_name,function_addr,member_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5) typedef void(__thiscall* class_name##__##function_name)(class_name*,a1,a2,a3,a4,a5); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
p##class_name##__##function_name(member_addr,v1,v2,v3,v4,v5)

#define CVOID_ARG6(class_name,function_name,function_addr, member_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6) typedef void(__thiscall* class_name##__##function_name)(class_name*,a1,a2,a3,a4,a5,a6); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
p##class_name##__##function_name(member_addr,v1,v2,v3,v4,v5,v6)

#define CVOID_ARG7(class_name,function_name,function_addr, member_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7) typedef void(__thiscall* class_name##__##function_name)(class_name*,a1,a2,a3,a4,a5,a6,a7); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
p##class_name##__##function_name(member_addr,v1,v2,v3,v4,v5,v6,v7)

#define CVOID_ARG8(class_name,function_name,function_addr, member_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8) typedef void(__thiscall* class_name##__##function_name)(class_name*,a1,a2,a3,a4,a5,a6,a7,a8); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
p##class_name##__##function_name(member_addr,v1,v2,v3,v4,v5,v6,v7,v8)

#define CVOID_ARG9(class_name,function_name,function_addr, member_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8,a9,v9) typedef void(__thiscall* class_name##__##function_name)(class_name*,a1,a2,a3,a4,a5,a6,a7,a8,a9); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
p##class_name##__##function_name(member_addr,v1,v2,v3,v4,v5,v6,v7,v8,v9)

#define CVOID_ARG10(class_name,function_name,function_addr, member_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8,a9,v9,a10,v10) typedef void(__thiscall* class_name##__##function_name)(class_name*,a1,a2,a3,a4,a5,a6,a7,a8,a9,a10); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
p##class_name##__##function_name(member_addr,v1,v2,v3,v4,v5,v6,v7,v8,v9,v10)

#define CVOID_ARG11(class_name,function_name,function_addr, member_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8,a9,v9,a10,v10,a11,v11) typedef void(__thiscall* class_name##__##function_name)(class_name*,a1,a2,a3,a4,a5,a6,a7,a8,a9,a10,a11); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
p##class_name##__##function_name(member_addr,v1,v2,v3,v4,v5,v6,v7,v8,v9,v10,v11)

#define CVOID_ARG12(class_name,function_name,function_addr, member_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8,a9,v9,a10,v10,a11,v11,a12,v12) typedef void(__thiscall* class_name##__##function_name)(class_name*,a1,a2,a3,a4,a5,a6,a7,a8,a9,a10,a11,a12); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
p##class_name##__##function_name(member_addr,v1,v2,v3,v4,v5,v6,v7,v8,v9,v10,v11,v12)


#define CRET_ARG0(return_type,class_name,function_name,function_addr,member_addr) typedef return_type(__thiscall* class_name##__##function_name)(class_name*); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
return_type result = p##class_name##__##function_name(member_addr);

#define CRET_ARG1(return_type,class_name,function_name,function_addr,member_addr,a1,v1) typedef return_type(__thiscall* class_name##__##function_name)(class_name*,a1); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
return_type result = p##class_name##__##function_name(member_addr,v1);

#define CRET_ARG2(return_type, class_name,function_name, function_addr, member_addr, a1, v1, a2, v2 ) typedef return_type(__thiscall* class_name##__##function_name)(class_name*,a1,a2); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
return_type result = p##class_name##__##function_name(member_addr,v1,v2);

#define CRET_ARG3(return_type, class_name,function_name, function_addr, member_addr, a1, v1, a2, v2, a3, v3 ) typedef return_type(__thiscall* class_name##__##function_name)(class_name*,a1,a2,a3); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
return_type result = p##class_name##__##function_name(member_addr,v1,v2,v3);

#define CRET_ARG4(return_type, class_name,function_name,function_addr,member_addr,a1,v1,a2,v2,a3,v3,a4,v4) typedef return_type(__thiscall* class_name##__##function_name)(class_name*,a1,a2,a3,a4); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
return_type result = p##class_name##__##function_name(member_addr,v1,v2,v3,v4);

#define CRET_ARG5(return_type, class_name,function_name,function_addr,member_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5) typedef return_type(__thiscall* class_name##__##function_name)(class_name*,a1,a2,a3,a4,a5); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
return_type result = p##class_name##__##function_name(member_addr,v1,v2,v3,v4,v5);

#define CRET_ARG6(return_type, class_name,function_name,function_addr,member_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6) typedef return_type(__thiscall* class_name##__##function_name)(class_name*,a1,a2,a3,a4,a5,a6); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
return_type result = p##class_name##__##function_name(member_addr,v1,v2,v3,v4,v5,v6);

#define CRET_ARG7(return_type, class_name,function_name,function_addr,member_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7) typedef return_type(__thiscall* class_name##__##function_name)(class_name*,a1,a2,a3,a4,a5,a6,a7); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
return_type result = p##class_name##__##function_name(member_addr,v1,v2,v3,v4,v5,v6,v7);

#define CRET_ARG8(return_type, class_name,function_name,function_addr,member_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8) typedef return_type(__thiscall* class_name##__##function_name)(class_name*,a1,a2,a3,a4,a5,a6,a7,a8); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
return_type result = p##class_name##__##function_name(member_addr,v1,v2,v3,v4,v5,v6,v7,v8);

#define CRET_ARG9(return_type, class_name,function_name,function_addr,member_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8,a9,v9) typedef return_type(__thiscall* class_name##__##function_name)(class_name*,a1,a2,a3,a4,a5,a6,a7,a8,a9); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
return_type result = p##class_name##__##function_name(member_addr,v1,v2,v3,v4,v5,v6,v7,v8,v9);

#define CRET_ARG10(return_type, class_name,function_name,function_addr,member_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8,a9,v9,a10,v10) typedef return_type(__thiscall* class_name##__##function_name)(class_name*,a1,a2,a3,a4,a5,a6,a7,a8,a9,a10); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
return_type result = p##class_name##__##function_name(member_addr,v1,v2,v3,v4,v5,v6,v7,v8,v9,v10);

#define CRET_ARG11(return_type, class_name,function_name,function_addr,member_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8,a9,v9,a10,v10,a11,v11) typedef return_type(__thiscall* class_name##__##function_name)(class_name*,a1,a2,a3,a4,a5,a6,a7,a8,a9,a10,a11); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
return_type result = p##class_name##__##function_name(member_addr,v1,v2,v3,v4,v5,v6,v7,v8,v9,v10,v11);

#define CRET_ARG12(return_type, class_name,function_name,function_addr,member_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8,a9,v9,a10,v10,a11,v11,a12,v12) typedef return_type(__thiscall* class_name##__##function_name)(class_name*,a1,a2,a3,a4,a5,a6,a7,a8,a9,a10,a11,a12); \
class_name##__##function_name p##class_name##__##function_name = (class_name##__##function_name)function_addr; \
return_type result = p##class_name##__##function_name(member_addr,v1,v2,v3,v4,v5,v6,v7,v8,v9,v10,v11,v12);


#define CVOID_ARG0_AUTO_MEMBER(class_name,function_name,function_addr) CVOID_ARG0(class_name,function_name,function_addr,m##class_name)
#define CVOID_ARG1_AUTO_MEMBER(class_name,function_name,function_addr,a1,v1) CVOID_ARG1(class_name,function_name,function_addr,m##class_name,a1,v1)
#define CVOID_ARG2_AUTO_MEMBER(class_name,function_name,function_addr,a1,v1,a2,v2) CVOID_ARG2(class_name,function_name,function_addr,m##class_name,a1,v1,a2,v2)
#define CVOID_ARG3_AUTO_MEMBER(class_name,function_name,function_addr,a1,v1,a2,v2,a3,v3) CVOID_ARG3(class_name,function_name,function_addr,m##class_name,a1,v1,a2,v2,a3,v3)
#define CVOID_ARG4_AUTO_MEMBER(class_name, function_name, function_addr,a1,v1,a2,v2,a3,v3,a4,v4 ) CVOID_ARG4(class_name,function_name,function_addr,m##class_name,a1,v1,a2,v2,a3,v3,a4,v4)
#define CVOID_ARG5_AUTO_MEMBER(class_name,function_name,function_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5) CVOID_ARG5(class_name,function_name,function_addr,m##class_name,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5)
#define CVOID_ARG6_AUTO_MEMBER(class_name,function_name,function_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6) CVOID_ARG6(class_name,function_name,function_addr,m##class_name,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6)
#define CVOID_ARG7_AUTO_MEMBER(class_name,function_name,function_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7) CVOID_ARG7(class_name,function_name,function_addr,m##class_name,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7)
#define CVOID_ARG8_AUTO_MEMBER(class_name,function_name,function_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8) CVOID_ARG8(class_name,function_name,function_addr,m##class_name,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8)
#define CVOID_ARG9_AUTO_MEMBER(class_name,function_name,function_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8,a9,v9) CVOID_ARG9(class_name,function_name,function_addr,m##class_name,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8,a9,v9)
#define CVOID_ARG10_AUTO_MEMBER(class_name,function_name,function_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8,a9,v9,a10,v10) CVOID_ARG10(class_name,function_name,function_addr,m##class_name,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8,a9,v9,a10,v10)
#define CVOID_ARG11_AUTO_MEMBER(class_name,function_name,function_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8,a9,v9,a10,v10,a11,v11) CVOID_ARG11(class_name,function_name,function_addr,m##class_name,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8,a9,v9,a10,v10,a11,v11)
#define CVOID_ARG12_AUTO_MEMBER(class_name,function_name,function_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8,a9,v9,a10,v10,a11,v11,a12,v12) CVOID_ARG12(class_name,function_name,function_addr,m##class_name,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8,a9,v9,a10,v10,a11,v11,a12,v12)


#define CRET_ARG0_AUTO_MEMBER(return_type,class_name,function_name,function_addr) CRET_ARG0(return_type,class_name,function_name,function_addr,m##class_name)
#define CRET_ARG1_AUTO_MEMBER(return_type,class_name,function_name,function_addr,a1,v1) CRET_ARG1(return_type,class_name,function_name,function_addr,m##class_name,a1,v1)
#define CRET_ARG2_AUTO_MEMBER(return_type,class_name,function_name,function_addr,a1,v1,a2,v2) CRET_ARG2(return_type,class_name,function_name,function_addr,m##class_name,a1,v1,a2,v2)
#define CRET_ARG3_AUTO_MEMBER(return_type,class_name,function_name,function_addr,a1,v1,a2,v2,a3,v3) CRET_ARG3(return_type,class_name,function_name,function_addr,m##class_name,a1,v1,a2,v2,a3,v3)
#define CRET_ARG4_AUTO_MEMBER(return_type,class_name,function_name,function_addr,a1,v1,a2,v2,a3,v3,a4,v4) CRET_ARG4(return_type,class_name,function_name,function_addr,m##class_name,a1,v1,a2,v2,a3,v3,a4,v4)
#define CRET_ARG5_AUTO_MEMBER(return_type,class_name,function_name,function_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5) CRET_ARG5(return_type,class_name,function_name,function_addr,m##class_name,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5)
#define CRET_ARG6_AUTO_MEMBER(return_type,class_name,function_name,function_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6) CRET_ARG6(return_type,class_name,function_name,function_addr,m##class_name,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6)
#define CRET_ARG7_AUTO_MEMBER(return_type,class_name,function_name,function_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7) CRET_ARG7(return_type,class_name,function_name,function_addr,m##class_name,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7)
#define CRET_ARG8_AUTO_MEMBER(return_type,class_name,function_name,function_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8) CRET_ARG8(return_type,class_name,function_name,function_addr,m##class_name,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8)
#define CRET_ARG9_AUTO_MEMBER(return_type,class_name,function_name,function_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8,a9,v9) CRET_ARG9(return_type,class_name,function_name,function_addr,m##class_name,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8,a9,v9)
#define CRET_ARG10_AUTO_MEMBER(return_type,class_name,function_name,function_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8,a9,v9,a10,v10) CRET_ARG10(return_type,class_name,function_name,function_addr,m##class_name,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8,a9,v9,a10,v10)
#define CRET_ARG11_AUTO_MEMBER(return_type,class_name,function_name,function_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8,a9,v9,a10,v10,a11,v11) CRET_ARG11(return_type,class_name,function_name,function_addr,m##class_name,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8,a9,v9,a10,v10,a11,v11)
#define CRET_ARG12_AUTO_MEMBER(return_type,class_name,function_name,function_addr,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8,a9,v9,a10,v10,a11,v11,a12,v12) CRET_ARG12(return_type,class_name,function_name,function_addr,m##class_name,a1,v1,a2,v2,a3,v3,a4,v4,a5,v5,a6,v6,a7,v7,a8,v8,a9,v9,a10,v10,a11,v11,a12,v12)




#define DCLASS_FUNC(return_type, class_name, function_name, ...) typedef return_type(THISCALL * T##class_name##_##function_name)(__VA_ARGS__); \
T##class_name##_##function_name O##class_name##_##function_name; \

#define DCLASS_CALL(cls, func, ...) O##cls##_##func(self,__VA_ARGS__) 

#define DCLARE_STD_FUNC(return_type, class_name, function_name, ...) typedef return_type(STDCALL * T##class_name##_##function_name)(__VA_ARGS__); \
T##class_name##_##function_name O##class_name##function_name; \

#define DCLARE_FUNC(return_type, class_name, function_name, ...) typedef return_type(*T##class_name##_##function_name)(__VA_ARGS__); \
T##class_name##_##function_name O##class_name##_##function_name; \

#define DCALL_FUNC(cls, func, ...) O##cls##_##func(self,__VA_ARGS__) 
#endif


#endif



#define TRS() \
     D3DXMATRIX xTRSMatrix, matT, matRX, matRY, matRZ, matS; \
     D3DXMatrixTranslation( &matT, tCoord[0], tCoord[1], tCoord[2] ); \
     D3DXMatrixRotationX( &matRX, tAngle[0] * D3DXToRadian(1.0f) ); \
     D3DXMatrixRotationY( &matRY, tAngle[1] * D3DXToRadian(1.0f) ); \
     D3DXMatrixRotationZ( &matRZ, tAngle[2] * D3DXToRadian(1.0f) ); \
     D3DXMatrixScaling( &matS, tScale[0], tScale[1], tScale[2] ); \
     xTRSMatrix = matRZ * matRY * matRX * matS * matT;


#define capi static

#include "../Server/Header/Protocol/DEFINE.h"
#include "../Server/Header/Protocol/STRUCT.h"