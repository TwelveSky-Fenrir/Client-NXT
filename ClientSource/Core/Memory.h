#pragma once

//#define USE_GLOBAL_MEMORY
#ifdef USE_GLOBAL_MEMORY
#define ALLOC(size) GlobalAlloc( 0, size ) 
#define FREE( ptr ) if( ptr ){ GlobalFree( ptr ); ptr = NULL; }
#define REALLOC( ptr, size ) GlobalReAlloc( ptr, size, 0 )
#else
#define ALLOC(size) HeapAlloc( GetProcessHeap(), 0, size ) 
#define FREE( ptr ) if( ptr ){ HeapFree( GetProcessHeap(), 0, ptr ); ptr = NULL; }
#define REALLOC( ptr, size )  HeapAlloc( GetProcessHeap(), 0, size )
#endif

class mem
{
public:

	template<typename T, typename T2>
	static int cpy(T dst, T2 src, int size)
	{
		if (!dst || !src || !size) return 0;
		memcpy( (void*)dst, (void*)src, size );
		return size;
	}

	static void cpy(void* dst, BYTE* src, int size, int *pos)
	{
		if (!dst || !src || !size || !pos || *pos < 0) return;

		memcpy(dst, &src[*pos], size);
		*pos += size;
	}

	template<typename T>
	static T alloc(int size)
	{
		T ptr;
		ptr = (T)ALLOC(size);

		return ptr;
	}

	template<typename T>
	static BOOL alloc(T* ptr, int size)
	{
		*ptr = (T)ALLOC(size);
		return *ptr != NULL;
	}

	template<typename T>
	static void release(T** ptr)
	{
		if (!*ptr) return ;
		
		FREE(*ptr );
		*ptr = NULL;
	}
};

class MemoryScope
{
public:
	BYTE* mData;
	DWORD mSize;
	MemoryScope()
	{
		mData = NULL;
		mSize = 0;
	}

	MemoryScope(DWORD size)
	{
		mData = NULL;
		mSize = 0;
		alloc(size);
	}

	~MemoryScope()
	{
		release();
	}

	BOOL alloc(DWORD tSize)
	{
		if (mSize >= tSize) return FALSE;

		mSize = tSize;

		return alloc();
	}

	BOOL alloc()
	{
		if (!mData)
			mData = (BYTE*)ALLOC( mSize );
		else
			mData = (BYTE*)REALLOC( mData, mSize );

		if (!mData)
			mSize = 0;

		return mData != NULL;
	}

	void release()
	{
		if (mData)
			FREE(mData);
		mSize = 0;
	}

	operator LPVOID()
	{
		return (LPVOID)mData;
	}
	operator BYTE*()
	{
		return mData;
	}
};