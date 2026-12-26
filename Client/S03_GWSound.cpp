#include "H01_Platform.h"

#include <Core/Memory.h>
#include <Core/FileScope.h>

WSOUND_FOR_GXD::WSOUND_FOR_GXD( void )
{
    mSound = 0;
    mSoundFileName = 0;
    mCheckPlaySound = 0;
    mSoundInfo = 0;
}

WSOUND_FOR_GXD::~WSOUND_FOR_GXD( void )
{
}

void WSOUND_FOR_GXD::Init( void )
{
    mSound = 0;
    mSoundFileName = 0;
    mCheckPlaySound = 0;
    mSoundInfo = 0;
}

void WSOUND_FOR_GXD::Free( void )
{
    int i;

    if (mSound)
    {
        for (i = 0; i < mSoundNum; i++)
            mSound[i].Free();
        mem::release(&mSound);
    }
    mem::release(&mSound);
    mem::release(&mSoundFileName);
    mem::release(&mCheckPlaySound);
    mem::release(&mSoundInfo);
}

BOOL WSOUND_FOR_GXD::Load( char *tFileName )
{
    BOOL result = FALSE;
    int i;
    char tString[1000];
    int pos = 0;

    Free();

    FileScope f(tFileName);
    if (!f.opened)
        return 0;

    if (!f.Read(&mSoundNum, 4))
        goto RET;

    if (mSoundNum > 0)
    {
        mSound = mem::alloc<SOUNDDATA_FOR_GXD*>( sizeof(SOUNDDATA_FOR_GXD) * mSoundNum );
        if (!mSound)
            goto RET;

        mSoundFileName = mem::alloc<char*>( 100 * mSoundNum);
        if (!mSoundFileName)
            goto RET;

        mCheckPlaySound = mem::alloc<BOOL*>(4 * mSoundNum);
        if (!mCheckPlaySound)
            goto RET;

        for (i = 0; i < mSoundNum; i++)
        {
            mCheckPlaySound[i] = 0;
            mSound[i].Init();
        }

        for (i = 1; i <= mSoundNum; i++)
        {
            sprintf(tString, "%s_%d%d%d%d.OGG", tFileName, i % 10000 / 1000, i % 1000 / 100, i % 100 / 10, i % 10);
            if (!mSound[i - 1].LoadFromOGG( tString, 2, 1, 1))
                goto RET;
            
            if (!f.Read(&mSoundFileName[100 * i - 100], 100))
                goto RET;
        }
    }

    if (!f.Read(&mSoundInfoNum, 4))
        goto RET;

    int sSize = sizeof(SOUNDINFO_FOR_GXD) * mSoundInfoNum;
    mSoundInfo = mem::alloc<SOUNDINFO_FOR_GXD*>( sSize );
    if (!mCheckPlaySound)
        goto RET;

    if (!f.Read(mSoundInfo, sSize))
        goto RET;

    result = f.Close();

RET:

    if (!result)
        Free();

    return result;
}

void WSOUND_FOR_GXD::Play( float tPostCoord[3], int tVolumeRatio )
{
    int k;
    int i;
    float v6;
    float v7;
    int j;
    int v9;
    int tVolume;

    if (!mSound)
        return;
    if (!mSoundInfo)
        return;

    if (!tVolumeRatio)
    {
        for (k = 0; k < mSoundNum; k++)
        {
            if (mCheckPlaySound[k])
            {
                mCheckPlaySound[k] = 0;
                mSound[k].Stop();
            }
        }
        return;
    }
    for (i = 0; i < mSoundNum; i++)
    {
        v9 = -1;
        for (j = 0; j < mSoundInfoNum; j++)
        {
            if (mSoundInfo[j].mIndex == i)
            {
                v7 = mUTIL->ReturnLengthXYZ(mSoundInfo[j].mCenter, tPostCoord);
                if (v9 == -1)
                {
                    v9 = j;
                    v6 = v7;
                }
                else if (v6 > v7)
                {
                    v9 = j;
                    v6 = v7;
                }
            }
        }
        if (v9 != -1)
        {
            if (mSoundInfo[v9].mRadius > v6)
            {
                tVolume = int((tVolumeRatio * ((mSoundInfo[v9].mRadius - v6) / mSoundInfo[v9].mRadius * 100.0f)) * 0.01f);
                if (mCheckPlaySound[i])
                {
                    mSound[i].ChangeVolumeAndPan( tVolume, 0);
                }
                else
                {
                    mCheckPlaySound[i] = 1;
                    mSound[i].Play( 1, tVolume, 0);
                }
            }
            else if (mCheckPlaySound[i])
            {
                mCheckPlaySound[i] = 0;
                mSound[i].Stop();
            }
        }
    }
}
