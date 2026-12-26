#pragma once

#include <d3d9.h>
#include <sstream>
#include <ostream>
#include <fstream>
#include <string>
#include "../SilverLining/Include/SilverLining.h"
using namespace SilverLining;

BEGIN_NS

#pragma pack(push, 4)

class CAtmosphereTimer : public MillisecondTimer
{
public:
    CAtmosphereTimer(int iElapsed) {
        m_iElapsedTime = iElapsed;
    }

    virtual unsigned long GetMilliseconds() const {
        return ::timeGetTime() * m_iElapsedTime;
    }

private:
    int m_iElapsedTime;
};

class CAtmosphere
{
public:
    DWORD a;
    bool                m_bUseSilverLining;
    Atmosphere*         m_pAtmosphere;
    IDirect3DDevice9*   m_pDevice;
    std::string         m_ResourcePath;
    BYTE                m_EnvironmentDatas[136];
    D3DLIGHT9           m_GXDLightSave;

    CAtmosphere();
    ~CAtmosphere();

    bool                Create( const char* pResourcePath, IDirect3DDevice9* pDevice );
    void                Destroy( void );
    bool                Load( const char* pAtmosphereDataPath);

    void                SetViewProjectionMatrix(void);
    void                SetSceneLighting(void);
    void                SetSceneFog(void);

    void                SetPassage(int iTime);
    void                SetWind(double direction, double speed);

    void                StartRender( void );
    void                EndRender( void );

    void                SaveEnvironments( bool bDelete );
    void                RestoreEnvironments(void);
    void                ResetDevice(void );

    bool                UseSilverLining(void);

    void                SetTimeAndLocation(double latitude, double longitude, int year, int month, int day, int hour, int minutes, double seconds);
    void SetHazeForNight(double range);


};
#pragma pack(pop)


END_NS