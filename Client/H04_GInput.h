#pragma once

class TS_INPUT
{
public:
	BOOL mCheckDisplayUI;
	int mDisplayInfoState;
	BOOL mCheckCameraRecord;
	int mCameraRecordState;
	char mSelectAvatarName[MAX_AVATAR_NAME_LENGTH];
	int mCameraRecordSpeedMode;
	float mCameraRecordSpeed[4];
	POINT mMousePosition;
	float mCameraHRotateSpeed;
	float mCameraVRotateSpeed;
	float mMinCameraAngle;
	float mMaxCameraAngle;
	float mCameraStrafeSpeed;
	float mPostCameraLength;
	float mMinCameraLength;
	float mMaxCameraLength;
	float mCurrentCameraLength;

	BOOL Init( void );
	void Free( void );
	BOOL LBUTTONDOWN( int mX, int mY );
	BOOL LBUTTONUP( int mX, int mY );
	BOOL RBUTTONDOWN( int mX, int mY );
	BOOL RBUTTONUP( int mX, int mY );
	void MBUTTONDOWN( int mX, int mY );
	void MOUSEMOVE( int mX, int mY, WPARAM wPrm );
	void MOUSEWHEEL( short mD );
	void KEYBOARD( void );
	void InitForCameraRecord( void );
};
extern TS_INPUT* mTS_INPUT;


#define MAX_EDITBOX_NUM												21
class EDITBOX
{
public:
	int mDataIndex;
	HWND mDATA[MAX_EDITBOX_NUM];
	WNDPROC mEditBoxProc;
	int mEditBoxInfo[MAX_EDITBOX_NUM][4];
	int a;

	EDITBOX( void );
	BOOL Init( void );
	void Free( void );
	void Set( int tDataIndex );
	void SetMatch( int tDataIndex, int tSetIndex );
	void SetStringAndFocusA( int tDataIndex, __in_opt LPCSTR lpString );
	void SetStringAndFocusW( int tDataIndex, __in_opt LPCWSTR lpString );
	BOOL IsIn( BOOL tSetFocus, int tDataIndex, int mX, int mY );

	BOOL IsCurrent( int tDataIndex );

	BOOL GetStringA( int tDataIndex, __out_ecount(nMaxCount) LPSTR lpString, __in int nMaxCount );
	BOOL GetStringW( int tDataIndex, __out_ecount(nMaxCount) LPWSTR lpString, __in int nMaxCount );
	BOOL SetStringA( int tDataIndex, __in_opt LPCSTR lpString );
	BOOL SetStringW( int tDataIndex, __in_opt LPCWSTR lpString );

	LRESULT SendMsgA( int tDataIndex, __in UINT Msg, __in WPARAM wParam, __in LPARAM lParam );
	LRESULT SendMsgW( int tDataIndex, __in UINT Msg, __in WPARAM wParam, __in LPARAM lParam );

private:

	BOOL IsValid( int tDataIndex );

	void SetStringAndFocus( int type, int tDataIndex, __in_opt LPCVOID lpString );

	BOOL GetString( int type, int tDataIndex, __out_ecount(nMaxCount) LPVOID lpString, __in int nMaxCount );
	BOOL SetString( int type, int tDataIndex, __in_opt LPCVOID lpString );
	
	LRESULT SendMsg( int type, int tDataIndex, __in UINT Msg, __in WPARAM wParam, __in LPARAM lParam );

};
extern EDITBOX* mEDITBOX;


typedef enum EEDITBOX : int {
	EDIT00_MAIN_HWND = 0,
	EDIT04_CHAT_TEXT = 5,
	EDIT14_PSHOP_NAME = 14,
};
