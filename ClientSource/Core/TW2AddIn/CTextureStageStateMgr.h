#pragma once

BEGIN_NS

typedef struct {
	DWORD       m_dwState[36];
} TEXTURESTAGE_STATE_LIST, * PTEXTURESTAGE_STATE_LIST;

#define EXE_LATEST
class CTextureStageStateMgr
{
public:
	//DWORD unk[5];
	//DWORD unkE[35];

	std::vector<TEXTURESTAGE_STATE_LIST>        m_vState[8];

#ifdef EXE_LATEST
//	DWORD unkSome[7];//some value v2.5 latest version
//	BYTE unkZ[5];
	DWORD some;
#endif


	CTextureStageStateMgr();
};

END_NS