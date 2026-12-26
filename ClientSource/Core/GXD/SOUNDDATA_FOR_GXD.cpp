#include "H01_Platform.h"
#include <Core/Memory.h>

//#define GORET() { TRACEI(); goto RET; }
#define GORET() { goto RET; }

#define MY_OGG
#ifdef MY_OGG
#ifdef _OV_FILE_H_
#undef _OV_FILE_H_
#endif


#define OGG_IMPL
#define VORBIS_IMPL
#pragma warning( disable : 4244 4305 )
#include "Core/GXD/minivorbis.h"
#pragma warning( default: 4244 4305 )

#else
//#pragma comment( lib, "ogg_static.lib" )
//#pragma comment( lib, "vorbis_static.lib" )
//#pragma comment( lib, "vorbisfile_static.lib" )
//#pragma comment( lib, "vorbisenc_static.lib" )

#endif

SOUNDDATA_FOR_GXD::SOUNDDATA_FOR_GXD( void )
{
    Init();
}

SOUNDDATA_FOR_GXD::~SOUNDDATA_FOR_GXD( void )
{
    Free();
}


void SOUNDDATA_FOR_GXD::Init( void )
{
    mFileData = 0;
    mCheckValidState = 0;
    for (int i = 0; i < ARRAYSIZE(mSoundData); i++)
        mSoundData[i] = 0;
}

void SOUNDDATA_FOR_GXD::Free( void )
{
    #ifndef MY_OGG
	CVOID_ARG0( SOUNDDATA_FOR_GXD, Free, addr_sfg_free, This );
    #else
    mCheckValidState = 0;
    mem::release( &mFileData );
    for(int i = 0; i < ARRAYSIZE(mSoundData); i++)
        SAFE_RELEASE( mSoundData[i] );
    #endif
}

BOOL SOUNDDATA_FOR_GXD::LoadFromOGG( char *tFileName, int tLoadSort, int tDuplicateNum, BOOL tCheckRemoveFileData )
{
    #ifndef MY_OGG
    CRET_ARG4( BOOL, SOUNDDATA_FOR_GXD, LoadFromOGG, addr_sfg_loadfromogg, This, char *, tFileName, int, tLoadSort, int, tDuplicateNum, BOOL, tCheckRemoveFileData );
    return result;
    #else

    BYTE* tFileData = NULL;
    BOOL result = FALSE;
    DSBUFFERDESC dsbd;
    WAVEFORMATEX pwf;
    BOOL ov_read_error = FALSE;
    int bitstream;
    long i = 0, Size;

    if ( !mGXD->mCheckValidStateForSound || mCheckValidState )
        return FALSE;

    #if 0
    DWORD tReadBytes;
    HANDLE hFile;
    if (!tCheckRemoveFileData)
    {
        hFile = CreateFileA( tFileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );
        if (hFile == INVALID_HANDLE_VALUE)
        {
            SOUNDDATA_FOR_GXD::Free(This);
            return 0;
        }
        mFileDataSize = GetFileSize(hFile, 0);
        if ( mFileDataSize == INVALID_FILE_SIZE )
        {
            CloseHandle(hFile);
            SOUNDDATA_FOR_GXD::Free(This);
            return 0;
        }
        mFileData = mem::alloc<BYTE*>(mFileDataSize);
        if (!mFileData)
        {
            CloseHandle(hFile);
            SOUNDDATA_FOR_GXD::Free(This);
            return 0;
        }
        if (!ReadFile(hFile, mFileData, mFileDataSize, &tReadBytes, 0) || tReadBytes != mFileDataSize)
        {
            CloseHandle(hFile);
            SOUNDDATA_FOR_GXD::Free(This);
            return 0;
        }
        if (!CloseHandle(hFile))
        {
            SOUNDDATA_FOR_GXD::Free(This);
            return 0;
        }
    }
    #endif


    /* Open sound file. */
    FILE* fp = fopen(tFileName, "rb");
    if (!fp) {
        //printf("Failed to open file '%s'.", tFileName);
        return FALSE;
    }

    /* Open sound stream. */
    OggVorbis_File vorbis;
    int v7 = _fileno(fp);
    if (_setmode(v7, 0x8000) == -1 || ov_open(fp, &vorbis, 0, 0) < 0)
    {
        fclose(fp);
        return FALSE;
    }

    //if (ov_open_callbacks(fp, &vorbis, NULL, 0, OV_CALLBACKS_DEFAULT) != 0) {
    //    //printf("Invalid Ogg file '%s'.", tFileName);
    //    fclose(fp);
    //    SOUNDDATA_FOR_GXD::Free(This);
    //    return FALSE;
    //}

    ogg_int64_t tFileSize;
    /* Print sound information. */
    vorbis_info* info = ov_info(&vorbis, -1);
    //printf("Ogg file %d Hz, %d channels, %d kbit/s.\n", info->rate, info->channels, info->bitrate_nominal / 1024);
    /* Read the entire sound stream. */

    //Ogg file 2 channels
    //Ogg file Sample rate 44100Hz
    if( !info || info->channels != 2 || info->rate != 44100 )
        GORET();

    tFileSize = 4 * ov_pcm_total(&vorbis, -1);
    tFileData = mem::alloc<BYTE*>((int)tFileSize);
    if (!tFileData)
        GORET();

    for(;;)
    {
        Size = ov_read(&vorbis, mGXD->mSoundOutBufferForPCM, sizeof(mGXD->mSoundOutBufferForPCM), 0, 2, 1, &bitstream);
        if ( (Size & 0x80000000) != 0 )
        {
            ov_read_error = TRUE;
            break;
        }
        if (!Size)
            break;
        if (Size + i > tFileSize)
        {
            ov_read_error = TRUE;
            break;
        }
        memcpy( &tFileData[i], mGXD->mSoundOutBufferForPCM, Size );
        i += Size;
    }

    /* Close sound file */
    ov_clear(&vorbis);
    if (ov_read_error)
        GORET();

    #endif

    switch (tLoadSort)
    {
    case 1:
        mDuplicateNum = 1;
        break;
    case 2:
        mDuplicateNum = 1;
        break;
    case 3:
        mDuplicateNum = tDuplicateNum;
        break;
    default:
        GORET();
    }

    ZeroMemory(&pwf, sizeof(WAVEFORMATEX));
    pwf.wFormatTag = 1;
    pwf.nChannels = 2;
    pwf.nSamplesPerSec = 44100;
    pwf.nAvgBytesPerSec = 176400;
    pwf.nBlockAlign = 4;
    pwf.wBitsPerSample = 16;

    ZeroMemory(&dsbd, sizeof(dsbd));
    dsbd.dwSize = sizeof(dsbd);
    dsbd.dwFlags = DSBCAPS_STATIC | DSBCAPS_CTRLPAN | DSBCAPS_CTRLVOLUME;
    dsbd.dwBufferBytes = (DWORD)tFileSize;
    dsbd.lpwfxFormat = &pwf;
    dsbd.guid3DAlgorithm = GUID_NULL;

    for(int i = 0; i < mDuplicateNum; i++ )
    {
        if( FAILED( mGXD->mDirectSound->CreateSoundBuffer( &dsbd, &mSoundData[i], NULL ) ) )
            GORET();
        void* pv;
        DWORD pl;
        if( FAILED( mSoundData[i]->Lock( 0, 0, &pv, &pl, NULL, NULL, 2 ) ) )
            GORET();
        CopyMemory( pv, tFileData, (size_t)tFileSize );
        if( FAILED( mSoundData[i]->Unlock( pv, pl, NULL, NULL ) ) )
            GORET();
    }

    mLoadSort = tLoadSort;
    result = TRUE;

RET:
    mem::release(&tFileData);

    if (!result)
        Free();

    fclose(fp);
    mCheckValidState = result;

    return result;
}

//BOOL SOUNDDATA_FOR_GXD::SaveToOGG( char *tFileName )
//{
//	CRET_ARG1( BOOL, SOUNDDATA_FOR_GXD, SaveToOGG, addr_sfg_savetoogg, This, char *, tFileName );
//	return result;
//}

void SOUNDDATA_FOR_GXD::Play( BOOL tCheckLoop, int tVolume, int tPan )
{
    #ifndef MY_OGG
	CVOID_ARG3( SOUNDDATA_FOR_GXD, Play, addr_sfg_play, This, BOOL, tCheckLoop, int, tVolume, int, tPan );
    #else

    DWORD v6;
    int i;
    float v8;
    LONG tVolumea;
    LONG tPana;

    if ( !mGXD->mCheckValidStateForSound || !mCheckValidState )
        return;
    v8 = tVolume * 0.01f;
    if (v8 > 0.0f)
    {
        if (v8 < 1.0f)
            tVolumea = LONG( log10(1.0f / v8) * -2000.0f );
        else
            tVolumea = 0;
    }
    else
    {
        tVolumea = -10000;
    }
    tPana = 100 * tPan;

    switch ( mLoadSort )
    {
    case 1:
        if ( SUCCEEDED( mSoundData[0]->GetStatus( &v6 ) ) && (v6 & 2) == 0 )
        {
            mSoundData[0]->SetVolume(tVolumea);
            mSoundData[0]->SetPan(tPana);
            mSoundData[0]->Play(0, 0, tCheckLoop ? 1 : 0);
            return;
        }
        Free();
        return;
    case 2:
        if ( SUCCEEDED( mSoundData[0]->GetStatus( &v6 ) ) && (v6 & 2) == 0 )
        {
            mSoundData[0]->SetVolume(tVolumea);
            mSoundData[0]->SetPan(tPana);
            mSoundData[0]->Play(0, 0, 1);
            return;
        }
        Free();
        return;
    case 3:
        if ( tVolumea != -10000 )
        {
            for (i = 0; i < mDuplicateNum; i++)
            {
                if ( FAILED( mSoundData[i]->GetStatus( &v6 ) ) || (v6 & 2) != 0 )
                {
                    Free();
                    return;
                }
                if ((v6 & 1) == 0)
                    break;
            }
            if (i != mDuplicateNum)
            {
                mSoundData[i]->SetVolume(tVolumea);
                mSoundData[i]->SetPan(tPana);
                mSoundData[i]->Play( 0, 0, tCheckLoop ? 1 : 0 );
            }
        }
        return;
    }
    #endif
}

void SOUNDDATA_FOR_GXD::Stop( void )
{
    #ifndef MY_OGG
	CVOID_ARG0( SOUNDDATA_FOR_GXD, Stop, addr_sfg_stop, This );
    #else

    DWORD v3;
    int i;

    if ( !mGXD->mCheckValidStateForSound || !mCheckValidState )
        return;
    switch ( mLoadSort )
    {
    case 1:
    case 2:
        if ( FAILED( mSoundData[0]->GetStatus( &v3 ) ) || (v3 & 2) != 0 )
        {
            Free();
            return;
        }
        mSoundData[0]->Stop();
        mSoundData[0]->SetCurrentPosition(0);
        return;
    case 3:
        for (i = 0; i < mDuplicateNum; i++)
        {
            if ( FAILED( mSoundData[i]->GetStatus( &v3 ) ) || (v3 & 2) != 0 )
            {
                Free();
                return;
            }
            mSoundData[i]->Stop();
            mSoundData[i]->SetCurrentPosition(0);
        }
        break;
    }
    #endif
}

void SOUNDDATA_FOR_GXD::ChangeVolumeAndPan( int tVolume, int tPan )
{
    #ifndef MY_OGG
	CVOID_ARG2( SOUNDDATA_FOR_GXD, ChangeVolumeAndPan, addr_sfg_changevolumeandpan, This, int, tVolume, int, tPan );
    #else

    int v3;
    DWORD v5;
    int i;
    float v7;
    int tVolumea;
    int tPana;

    if ( !mGXD->mCheckValidStateForSound || !mCheckValidState )
        return;
    v7 = tVolume * 0.01f;
    if (v7 > 0.0f)
    {
        if (v7 < 1.0f)
            tVolumea = int( log10( 1.0f / v7 ) * -2000.0f );
        else
            tVolumea = 0;
    }
    else
    {
        tVolumea = -10000;
    }
    tPana = 100 * tPan;
    v3 = mLoadSort;
    switch (v3)
    {
    case 1:
    case 2:
        if ( FAILED( mSoundData[0]->GetStatus( &v5 ) ) || (v5 & 2) != 0 )
        {
            Free();
            return;
        }
        if ((v5 & 1) == 0)
            return;
        mSoundData[0]->SetVolume(tVolumea);
        mSoundData[0]->SetPan(tPana);
        return;
    case 3:
        for ( i = 0; i < mDuplicateNum; i++ )
        {
            if ( FAILED( mSoundData[i]->GetStatus( &v5 ) ) || (v5 & 2) != 0 )
            {
                Free();
                return;
            }
            if ((v5 & 1) != 0)
            {
                mSoundData[i]->SetVolume(tVolumea);
                mSoundData[i]->SetPan(tPana);
            }
        }
        return;
    }

    #endif
}

BOOL SOUNDDATA_FOR_GXD::IsPlaying( void )
{
    DWORD v3;

    if ( !mGXD->mCheckValidStateForSound )
        return 0;
    if ( !mCheckValidState )
        return 0;
    if ( mLoadSort != 1 && mLoadSort != 2 )
        return 0;
    if ( SUCCEEDED( mSoundData[0]->GetStatus( &v3 ) ) )
        return (v3 & 1) != 0;
    Free();
    return 0;
}

#undef THISC
#undef void