
#include "H01_Platform.h"

#include <Core/TW2AddIn/CAtmosphere.h>

int gxdPresentZoneNumber;

#if 1
#pragma comment(lib, "SilverLining-MT.lib")
#pragma warning(disable: 4482)

static std::stringstream sm_EnvironmentDatas;
#endif

#define SILVERLINING_LICENSE "ALT1 License 3", "113e355254250a02094e32165441"

BEGIN_NS

static void SetupSandstorm()
{
    CloudLayer* ssl;

    ssl = CloudLayerFactory::Create(CUMULONIMBUS_CAPPILATUS);
    ssl->SetIsInfinite(false);
    ssl->SetLayerPosition(0, -25000);
    ssl->SetBaseAltitude(0);
    ssl->SetBaseLength(50000);
    ssl->SetBaseWidth(50000);
    ssl->SeedClouds(*mGXD->m_Atmosphere.m_pAtmosphere);

    mGXD->m_Atmosphere.m_pAtmosphere->GetConditions()->AddCloudLayer(ssl);
}
static void SetupCirrusClouds()
{
    CloudLayer* ccl;

    ccl = CloudLayerFactory::Create(CIRRUS_FIBRATUS);
    ccl->SetBaseAltitude(8000);
    ccl->SetThickness(500);
    ccl->SetBaseLength(100000);
    ccl->SetBaseWidth(100000);
    ccl->SetLayerPosition(0, 0);
    ccl->SeedClouds(*mGXD->m_Atmosphere.m_pAtmosphere);

    mGXD->m_Atmosphere.m_pAtmosphere->GetConditions()->AddCloudLayer(ccl);
}
static void SetupCumulusCongestusClouds()
{
    CloudLayer* ccl;

    ccl = CloudLayerFactory::Create(CUMULUS_CONGESTUS);
    ccl->SetIsInfinite(true);
    ccl->SetBaseAltitude(1500);
    ccl->SetThickness(100);
    ccl->SetBaseLength(30000);
    ccl->SetBaseWidth(30000);
    ccl->SetDensity(0.4);
    ccl->SetLayerPosition(0, 0);
    ccl->SetFadeTowardEdges(true);
    ccl->SetAlpha(0.8);
    // Enable convection effects, but not growth:
    //cumulusCongestusLayer->SetCloudAnimationEffects(0.1f, false, 0);
    ccl->SeedClouds(*mGXD->m_Atmosphere.m_pAtmosphere);

    mGXD->m_Atmosphere.m_pAtmosphere->GetConditions()->AddCloudLayer(ccl);
}
static void SetupRain()
{
    // First, ensure there is a cloud layer to produce the rain if not already set.
    CloudLayer* rainCloudLayer = CloudLayerFactory::Create(STRATUS);
    rainCloudLayer->SetIsInfinite(true);
    rainCloudLayer->SetBaseAltitude(2000); // Set a reasonable altitude for rain clouds.
    rainCloudLayer->SetThickness(500);     // Reasonable thickness for a rain-producing layer.
    rainCloudLayer->SetBaseLength(30000);  // Cover a large area.
    rainCloudLayer->SetBaseWidth(30000);
    rainCloudLayer->SetDensity(0.6);       // Dense enough to produce precipitation.
    rainCloudLayer->SetLayerPosition(0, 0); // Centered over the region of interest.
    rainCloudLayer->SetFadeTowardEdges(true);
    rainCloudLayer->SetAlpha(0.5);          // Partially transparent.
    mGXD->m_Atmosphere.m_pAtmosphere->GetConditions()->AddCloudLayer(rainCloudLayer);
}
static void SetupAtmosphericConditions()
{
    // Set up wind blowing south at 50 meters/sec
    //mGXD->m_Atmosphere.SetWind(180, 50);
    WindVolume wv;
    wv.SetDirection(180);
    wv.SetMinAltitude(0);
    wv.SetMaxAltitude(10000);
    wv.SetWindSpeed(50);
    mGXD->m_Atmosphere.m_pAtmosphere->GetConditions()->SetWind(wv);

    // Set up the desired cloud types.
    //SetupSandstorm(This);
    SetupCirrusClouds();
    SetupCumulusCongestusClouds();
    //SetupRain();

    // Set visibility in meters
    mGXD->m_Atmosphere.m_pAtmosphere->GetConditions()->SetVisibility(100000);
}

CAtmosphere::CAtmosphere()
{
    m_bUseSilverLining = 0;
    m_pAtmosphere = 0;
    m_pDevice = 0;
    m_ResourcePath = "";
    sm_EnvironmentDatas.str() = "";
}

CAtmosphere::~CAtmosphere()
{
    m_bUseSilverLining = 0;
    Destroy();
    m_pAtmosphere = 0;
    m_pDevice = 0;
    m_ResourcePath = "";
    sm_EnvironmentDatas.str() = "";
}

bool CAtmosphere::Create(const char* pResourcePath, IDirect3DDevice9* pDevice)
{
    Atmosphere* a = new Atmosphere(SILVERLINING_LICENSE);
    if (!a)
        return false;

    m_pAtmosphere = a;
    m_ResourcePath = pResourcePath;
    m_pDevice = pDevice;

    m_pDevice->BeginScene();
    if (a->Initialize(1, pResourcePath, 0, pDevice) != Atmosphere::InitializeErrors::E_NOERROR )
    {
        m_pDevice->EndScene();
        return false;
    }


    m_pDevice->EndScene();

    //m_pAtmosphere->EnableHDR(true);
    m_pAtmosphere->EnableLensFlare(true);
    m_bUseSilverLining = 1;
    CopyMemory(&m_GXDLightSave, &mGXD->mLight, sizeof(D3DLIGHT9));

    std::ifstream f("Atmosphere.DAT", std::ios::binary );
    if (f.bad() || !f.is_open())
    {
        SetTimeAndLocation(37.6, 127.0, 2010, 7, 26, 15, 0, 0.0);
    }
    else
    {
        sm_EnvironmentDatas.clear();

        f.seekg(0, f.end);
        int s = (int)f.tellg();
        f.seekg(0, f.beg);
        if (s)
        {
            char* buff = new char[s];
            if (buff)
            {
                f.read(buff, s);
                sm_EnvironmentDatas.write(buff, s);
                delete[] buff;
            }
        }

        f.close();
        RestoreEnvironments();
    }

    return 1;
}

void CAtmosphere::Destroy(void)
{
    if (m_pAtmosphere)
    {
        m_pAtmosphere->~Atmosphere();
        operator delete(m_pAtmosphere);
        m_pAtmosphere = 0;
        m_bUseSilverLining = 0;
        memcpy(&mGXD->mLight, &m_GXDLightSave, sizeof(D3DLIGHT9));
    }
}

bool CAtmosphere::Load(const char* pAtmosphereDataPath)
{
    AtmosphericConditions* v9 = m_pAtmosphere->GetConditions();
    v9->RemoveAllCloudLayers();
    v9->ClearWindVolumes();
    std::ifstream f(pAtmosphereDataPath, std::ios::binary);

    if (f.bad() || !f.is_open())
    {
        return false;
    }

    sm_EnvironmentDatas.clear();

    f.seekg(0, f.end);
    int s = (int)f.tellg();
    f.seekg(0, f.beg);
    if (s)
    {
        char* buff = new char[s];
        if (buff)
        {
            f.read(buff, s);
            sm_EnvironmentDatas.write(buff, s);
            delete[] buff;
        }
    }

    f.close();
    RestoreEnvironments();

    return true;
}

bool CAtmosphere::UseSilverLining(void) { return m_bUseSilverLining; }

void CAtmosphere::SetTimeAndLocation(double latitude, double longitude, int year, int month, int day, int hour, int minutes, double seconds)
{
    Location v13;
    LocalTime v14;
 

    v13.SetLatitude(latitude);
    v13.SetLongitude(longitude);

    v14.SetYear(year);
    v14.SetMonth(month);
    v14.SetDay(day);
    v14.SetHour(hour);
    v14.SetMinutes(minutes);
    v14.SetSeconds(seconds);
    v14.SetTimeZone(CCT);

    AtmosphericConditions* v9 = m_pAtmosphere->GetConditions();
    v9->SetTime(v14);
    v9->SetLocation(v13);
    v9->SetTurbidity(2.0);

}

void CAtmosphere::SetViewProjectionMatrix(void)
{
    double pView[16];
    double pProj[16];
    int i = 0;
    if (m_pAtmosphere)
    {
        for(int row = 0; row < 4; row++)
            for (int col = 0; col < 4; col++)
            {
                pView[i] = mGXD->mViewMatrix(row, col);
                pProj[i] = mGXD->mPerspectiveMatrix(row, col);
                i++;
            }
        m_pAtmosphere->SetCameraMatrix(pView);
        m_pAtmosphere->SetProjectionMatrix(pProj);
    }
}
void CAtmosphere::SetSceneLighting(void)
{
    D3DXVECTOR3 lPos;
    D3DCOLORVALUE lDiffuse;
    D3DCOLORVALUE lAmbient;
    m_pAtmosphere->GetSunOrMoonPosition(&lPos.x, &lPos.y, &lPos.z);
    m_pAtmosphere->GetSunOrMoonColor(&lDiffuse.r, &lDiffuse.g, &lDiffuse.b);
    m_pAtmosphere->GetAmbientColor(&lAmbient.r, &lAmbient.g, &lAmbient.b);
    lDiffuse.a = lAmbient.a = 1.0f;
    D3DXVec3Normalize(&lPos, &lPos);

    ZeroMemory(&mGXD->mLight, sizeof(D3DLIGHT9));

    mGXD->mLight.Diffuse = lDiffuse;
    mGXD->mLight.Ambient = lAmbient;
    mGXD->mLight.Specular = D3DXCOLOR(1, 1, 1, 1);
    mGXD->mLight.Type = D3DLIGHT_DIRECTIONAL;
    mGXD->mLight.Direction = D3DXVECTOR3(-lPos.x, -lPos.y, -lPos.z);
    if ( m_pDevice )
    {
        m_pDevice->SetLight(0, &mGXD->mLight);
        m_pDevice->LightEnable(0, true);
        m_pDevice->SetRenderState(D3DRS_NORMALIZENORMALS, true);
        m_pDevice->SetRenderState(D3DRS_SPECULARENABLE, false);
    }
}

void CAtmosphere::SetSceneFog(void)
{
    float fR, fG, fB;
    float density;
    float smR, smG, smB;
    
    m_pAtmosphere->GetSunOrMoonColor(&smR, &smG, &smB);
    if (m_pAtmosphere->GetFogEnabled())
    {
        m_pAtmosphere->GetFogSettings(&density, &fR, &fG, &fB);
        fR *= smR;
        fG *= smG;
        fB *= smB;
    }
    else
    {
        m_pAtmosphere->GetHorizonColor(0.0f, &fR, &fG, &fB);
    
        // Decrease fog density with altitude, to avoid fog effects through the vacuum of space.
        static const double H = 8435.0; // Pressure scale height of Earth's atmosphere
        double isothermalEffect = exp(-(m_pAtmosphere->GetConditions()->GetLocation().GetAltitude() / H));
        if (isothermalEffect <= 0) isothermalEffect = 1E-9;
        if (isothermalEffect > 1.0) isothermalEffect = 1.0;
        density = (float)(isothermalEffect * 0.0000049999999);
    }
    
    BYTE cr, cg, cb, ca;
    cr = (BYTE)(fR * 255.0f);
    cg = (BYTE)(fG * 255.0f);
    cb = (BYTE)(fB * 255.0f);
    ca = 255;
    D3DXCOLOR fogColor = D3DCOLOR_RGBA(cr, cg, cb, ca);
    mGXD->mGraphicDevice->SetRenderState(D3DRS_FOGENABLE, TRUE);
    mGXD->mGraphicDevice->SetRenderState(D3DRS_FOGCOLOR, fogColor);
    mGXD->mGraphicDevice->SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_EXP);
    mGXD->mGraphicDevice->SetRenderState(D3DRS_FOGDENSITY, ::GXD::F2DW(density));
}

void CAtmosphere::SetPassage(int iTime)
{
    if (iTime)
    {
        m_pAtmosphere->GetConditions()->SetMillisecondTimer( new CAtmosphereTimer(iTime) );
    }
    m_pAtmosphere->GetConditions()->EnableTimePassage(1, -1);
}

void CAtmosphere::SetWind(double direction, double speed)
{
    WindVolume wv;
    wv.SetDirection(direction);
    wv.SetMinAltitude(0);
    wv.SetMaxAltitude(10000);
    wv.SetWindSpeed(speed);
    m_pAtmosphere->GetConditions()->ClearWindVolumes();
    m_pAtmosphere->GetConditions()->SetWind(wv);
}

void CAtmosphere::StartRender(void)
{
    SetViewProjectionMatrix();
    m_pAtmosphere->BeginFrame(true);
    SetSceneLighting();
    SetSceneFog();
}

void CAtmosphere::EndRender(void)
{
    m_pAtmosphere->EndFrame();
    //CRenderStateMgr::RevertState(&TW2AddIn::mGXD->m_RenderStateMgr, (TW2AddIn::mGXD->m_RenderStateMgr.unk[4] - TW2AddIn::mGXD->m_RenderStateMgr.unk[3]) / 1020 - 2);
}

void CAtmosphere::SaveEnvironments(bool bDelete)
{
    if (m_pDevice && m_pAtmosphere)
    {
        m_pAtmosphere->Serialize(sm_EnvironmentDatas);
        //sm_EnvironmentDatas.flush();
        //sm_EnvironmentDatas.seekg(0, std::ios_base::beg);
        if (bDelete)
        {
            m_pAtmosphere->~Atmosphere();
            operator delete (m_pAtmosphere);
        }
        m_pAtmosphere = NULL;
    }
}

void CAtmosphere::RestoreEnvironments(void)
{
    if (sm_EnvironmentDatas.str().size())
    {
        //sm_EnvironmentDatas.seekg(0, std::ios_base::beg);
        m_pAtmosphere->Unserialize(sm_EnvironmentDatas);
        sm_EnvironmentDatas.clear();

        //if (gxdPresentZoneNumber == 38)
        //{
        //    SetupAtmosphericConditions();
        //}
        //mGXD->m_Atmosphere.m_pAtmosphere->GetConditions()->SetVisibility(100000);
    }
}

void CAtmosphere::ResetDevice(void)
{
    m_pAtmosphere = new Atmosphere(SILVERLINING_LICENSE);

    m_pDevice->BeginScene();

    if (m_pAtmosphere->Initialize(1, m_ResourcePath.size() ? m_ResourcePath.c_str() : "", 0, m_pDevice) == Atmosphere::InitializeErrors::E_NOERROR)
    {
        RestoreEnvironments();
    }

    m_pDevice->EndScene();
}




END_NS