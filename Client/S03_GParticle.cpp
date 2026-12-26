#include "H01_Platform.h"

GPARTICLE::GPARTICLE( void )
{
	mCheckValidState = FALSE;
    mDATA.Init();
}

GPARTICLE::~GPARTICLE( void )
{
}

void GPARTICLE::Init( int tValue01 )
{
	sprintf( mFileName, "G03_GDATA\\D05_GPARTICLE\\%03d.PARTICLE", tValue01 + 1 );
}

void GPARTICLE::Free( void )
{
	mCheckValidState = 0;
    mDATA.Free();
}

BOOL GPARTICLE::Load( void )
{
	if ( mCheckValidState )
        return 1;
    if ( !mDATA.Load( mFileName, 1, 1 ) )
    {
        return 0;
    }
    mCheckValidState = TRUE;
    return 1;
}

#define SETLOAD( ... ) { \
    if ( !mCheckValidState ) \
    { \
        if ( !Load() ) \
            return __VA_ARGS__; \
        mCheckValidState = TRUE; \
    } \
}

void GPARTICLE::InitParticles( POBJECT_FOR_GXD* a2 )
{
    SETLOAD();
    a2->Set(&mDATA);
}

void GPARTICLE::UpdateParticles( POBJECT_FOR_GXD* a2, float tTime, float tCoord[3], float tCoord2[3] )
{
    SETLOAD();
    a2->Update( tTime, tCoord, tCoord2);
}

void GPARTICLE::DisplayParticles( POBJECT_FOR_GXD* a2 )
{
    SETLOAD();
    a2->Draw();
}

void GPARTICLE::FreeParticles( POBJECT_FOR_GXD* a2 )
{
    SETLOAD();
    a2->Free();
}
