#pragma once
#include <vector>

BEGIN_NS

typedef struct {
	DWORD       m_dwState[255];
} RENDER_STATE_LIST, * PRRENDER_STATE_LIST;

class CRenderStateMgr
{
public:

	std::vector<RENDER_STATE_LIST>  m_vState;
	IDirect3DDevice9* m_pDX9Device;

	CRenderStateMgr();
};

END_NS