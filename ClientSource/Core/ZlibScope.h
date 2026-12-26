#pragma once

#include "Memory.h"
#include "FileScope.h"

class ZlibScope
{
public:
    DWORD mOriginalSize, mCompressSize;
    BYTE* mOriginal, * mCompress;
    BOOL mReleaseOriginal, mReleaseCompress;
    BOOL error;
    ZlibScope()
    {
        error = FALSE;
        mOriginal = NULL;
        mCompress = NULL;
        mReleaseOriginal = mReleaseCompress = TRUE;
    }

    ZlibScope(FileScope* f)
    {
        error = FALSE;
        mOriginal = NULL;
        mCompress = NULL;
        mReleaseOriginal = mReleaseCompress = TRUE;
        GetZData(f);
    }

    ~ZlibScope()
    {
        Release();
    }

    //Manual Release
    void Release()
    {
        if ( mReleaseOriginal )
            mem::release( &mOriginal );
        if ( mReleaseCompress )
            mem::release( &mCompress );
    }

    void Free()
    {
        mReleaseOriginal = TRUE;
        mReleaseCompress = TRUE;
        Release();
    }

    BOOL GetZData(FileScope* f)
    {
        error = TRUE;
        if ( !f->Read( &mOriginalSize, sizeof(DWORD) ) || !f->Read( &mCompressSize, sizeof(DWORD) ) )
        {
            return FALSE;
        }
        mOriginal = mem::alloc<BYTE*>( mOriginalSize );
        mCompress = mem::alloc<BYTE*>( mCompressSize );
        if ( !mOriginal || !mCompress )
        {
            return FALSE;
        }
        if ( !f->Read( mCompress, mCompressSize ) )
        {
            return FALSE;
        }
        if ( !mGXD->Decompress( mCompressSize, mCompress, mOriginalSize, mOriginal ) )
        {
            return FALSE;
        }

        error = FALSE;
        return TRUE;
    }

    template<typename T>
    BOOL Unpack005( char* tFileName, int* mDataNum, int mCheckDataNum, int mXorData, int mDataOffset, T** mDATA )
    {
        FileScope f(tFileName);
        if ( !f.opened )
            return FALSE;

        if ( !GetZData( &f ) || !f.Close() )
        {
            Release();
            return FALSE;
        }

        CopyMemory( mDataNum, &mOriginal[0], 4 );
        *mDataNum ^= mXorData;
        if ( *mDataNum != mCheckDataNum )
        {
            return FALSE;
        }

        *mDATA = (T*)reinterpret_cast<T*>( &mOriginal[mDataOffset] );
        mReleaseOriginal = FALSE;

        return TRUE;
    }

    BOOL UnpackMotion( FileScope* f, int* mFrameNum, int* mBoneNum, int* offset )
    {
        if( !f )
            return FALSE;
        if ( !f->Read( mFrameNum, sizeof(int) ) || *mFrameNum < 1 )
            return FALSE;

        if ( !f->Read( mBoneNum, sizeof(int) ) || *mBoneNum < 1 )
            return FALSE;

        if ( !GetZData(f) )
            return FALSE;

        mem::cpy( mFrameNum, mOriginal, sizeof(int), offset );
        mem::cpy( mBoneNum, mOriginal, sizeof(int), offset );

        return TRUE;
    }
};