#include "H01_Platform.h"
#include "H07_GUI.h"

#include <Core/Math.h>


BOOL TS_INPUT::Init()
{
    if ( !GetCursorPos( &mMousePosition ) )
        return FALSE;
    if ( !ScreenToClient( mApp->hMainWindow, &mMousePosition ) )
        return FALSE;
    mCheckDisplayUI = 1;
    mDisplayInfoState = 1;
    InitForCameraRecord();
    mCameraHRotateSpeed = 0.2f;
    mCameraVRotateSpeed = 0.3f;
    mMinCameraAngle = 30.0f;
    mMaxCameraAngle = 80.0f;
    mCameraStrafeSpeed = 0.1f;
    mPostCameraLength = 1.0f;
    mMinCameraLength = 25.0f;
    mMaxCameraLength = 190.0f;
    return 1;
}

void TS_INPUT::Free()
{
}

#define ACTION_VALID() ( mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort != 11 && mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort != 12 && mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort != 33 && mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort != 34 && mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort != 35 && mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort != 36 && mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort != 37 )
BOOL TS_INPUT::LBUTTONDOWN( int mX, int mY )
{
    BOOL result = FALSE;

    if ( mMAIN->mMainMode != 6 || mMAIN->mSubMode != 4 || ACTION_VALID() )
    {
        result = mUI->LBUTTONDOWN(mX, mY);
        if ( !result )
            mMAIN->LBUTTONDOWN(mX, mY);
    }
    return result;
}

BOOL TS_INPUT::LBUTTONUP(int mX, int mY)
{
    BOOL result = FALSE;

    if ( mMAIN->mMainMode != 6 || mMAIN->mSubMode != 4 || ACTION_VALID() )
    {
        result = mUI->LBUTTONUP(mX, mY);
        if ( !result )
            mMAIN->LBUTTONUP(mX, mY);
    }
    return result;
}

BOOL TS_INPUT::RBUTTONDOWN( int mX, int mY )
{
    BOOL result = FALSE;

    if ( mMAIN->mMainMode != 6 || mMAIN->mSubMode != 4 || ACTION_VALID() )
    {
        result = mUI->RBUTTONDOWN(mX, mY);
        if ( !result )
            mMAIN->RBUTTONDOWN(mX, mY);
    }
    return result;
}

BOOL TS_INPUT::RBUTTONUP( int mX, int mY )
{
    BOOL result = FALSE;

    if ( mMAIN->mMainMode != 6 || mMAIN->mSubMode != 4 || ACTION_VALID() )
    {
        result = mUI->RBUTTONUP(mX, mY);
        if ( !result )
            mMAIN->RBUTTONUP(mX, mY);
    }
    return result;
}

void TS_INPUT::MBUTTONDOWN( int mX, int mY )
{
    D3DXVECTOR3 camEye;
    D3DXVECTOR3 camLook;
    
    if ( mMAIN->mMainMode != 6 || mMAIN->mSubMode != 4 )
        return;
    if ( ( mMYINFO->mUseAvatar.aVisibleState || !mCheckCameraRecord || mCameraRecordState == 1 ) )
    {
        camLook.x = mGXD->mCameraLook.x;
        camLook.y = mGXD->mCameraLook.y;
        camLook.z = mGXD->mCameraLook.z;
        camEye.x = mGXD->mCameraLook.x * 2.0f - mGXD->mCameraEye.x;
        camEye.y = mGXD->mCameraEye.y;
        camEye.z = mGXD->mCameraLook.z * 2.0f - mGXD->mCameraEye.z;
        mGXD->SetCameraPosition( camEye.x, mGXD->mCameraEye.y, camEye.z, mGXD->mCameraLook.x, mGXD->mCameraLook.y, mGXD->mCameraLook.z );
        TW2AddIn::mGXD->SetCameraPosition( camEye.x, camEye.y, camEye.z, camLook.x, camLook.y, camLook.z );
    }
}

void TS_INPUT::MOUSEMOVE( int mX, int mY, WPARAM wPrm )
{
    D3DXVECTOR3 tCameraLook = D3DXVECTOR3();
    D3DXVECTOR3 tCameraEye = D3DXVECTOR3();
    float tLength;
    float tAngle;

    if (mMAIN->mMainMode != 6 || mMAIN->mSubMode != 4)
    {
        mMousePosition.x = mX;
        mMousePosition.y = mY;
        return;
    }
    if ( wPrm != MK_RBUTTON )
    {
        mMousePosition.x = mX;
        mMousePosition.y = mY;
        return;
    }
    if (!mMYINFO->mUseAvatar.aVisibleState && !mCheckCameraRecord && mMYINFO->mPresentZoneNumber == 1194 || !mMYINFO->mUseAvatar.aVisibleState && mCheckCameraRecord && mCameraRecordState != 1)
    {
        mMousePosition.x = mX;
        mMousePosition.y = mY;
        return;
    }
    tCameraLook[0] = mGXD->mCameraLook.x;
    tCameraLook[1] = mGXD->mCameraLook.y;
    tCameraLook[2] = mGXD->mCameraLook.z;
    tCameraEye[0] = mGXD->mCameraEye.x;
    tCameraEye[1] = mGXD->mCameraEye.y;
    tCameraEye[2] = mGXD->mCameraEye.z;
	mGXD->ChangeCameraForHorizon( (float) ( mX - mMousePosition.x ) * mCameraHRotateSpeed );
	mGXD->ChangeCameraForVertical( (float) ( mY - mMousePosition.y ) * mCameraVRotateSpeed );
    tLength = mUTIL->ReturnLengthXYZ( (float*)&mGXD->mCameraEye, (float*)&mGXD->mCameraLook );
    //tAngle = D3DXToDegree( asinf( fabsf( mGXD->mCameraEye.y - mGXD->mCameraLook.y ) / tLength ) );
    if (tLength <= 0.0f)
    {
        tAngle = 0.0f;
    }
    else
    {
        //tAngle = asin( fabs(mGXD->mCameraEye.y - mGXD->mCameraLook.y) / tLength ) * (float)57.2957763671875;
        tAngle = D3DXToDegree( asinf( fabsf( mGXD->mCameraEye.y - mGXD->mCameraLook.y ) / tLength ) );
    }

    mMousePosition.x = mX;
    mMousePosition.y = mY;
    //if( mGXD->mCameraEye.y > mGXD->mCameraLook.y )
	//{
	//	if( fabsf( tAngle ) > mMaxCameraAngle )
	//	{
	//		mGXD->SetCameraPosition( tCameraEye, tCameraLook );
    //        TW2AddIn::mGXD->SetCameraPosition(tCameraEye, tCameraLook);
    //        return;
	//	}
	//}
	//else
	//{
	//	if( fabsf( tAngle ) > mMinCameraAngle )
	//	{
    //        mGXD->SetCameraPosition(tCameraEye, tCameraLook);
    //        TW2AddIn::mGXD->SetCameraPosition(tCameraEye, tCameraLook);
    //        return;
	//	}
	//}

    float aAngle = fabsf(tAngle);
    if (mGXD->mCameraLook.y >= mGXD->mCameraEye.y)
    {
        if (mMinCameraAngle < aAngle)
        {
            mGXD->SetCameraPosition(&tCameraEye, &tCameraLook);
            TW2AddIn::mGXD->SetCameraPosition(&tCameraEye, &tCameraLook);
            return;
        }
    }
    else
    {
        if (mMaxCameraAngle < aAngle)
        {
            mGXD->SetCameraPosition(&tCameraEye, &tCameraLook);
            TW2AddIn::mGXD->SetCameraPosition(&tCameraEye, &tCameraLook);
            return;
        }
    }

    D3DXVECTOR3 tCameraDir = D3DXVECTOR3(
        mGXD->mCameraEye.x - mGXD->mCameraLook.x,
        mGXD->mCameraEye.y - mGXD->mCameraLook.y,
        mGXD->mCameraEye.z - mGXD->mCameraLook.z
    );
    tLength = sqrtf( tCameraDir.z * tCameraDir.z + tCameraDir.y * tCameraDir.y + tCameraDir.x * tCameraDir.x );
    if (tLength > 0.0f)
    {
        tCameraDir = D3DXVECTOR3(
            tCameraDir.x / tLength,
            tCameraDir.y / tLength,
            tCameraDir.z / tLength
        );
    }
    tCameraEye[0] = mPostCameraLength * tCameraDir[0] + tCameraLook[0];
    tCameraEye[1] = mPostCameraLength * tCameraDir[1] + tCameraLook[1];
    tCameraEye[2] = mPostCameraLength * tCameraDir[2] + tCameraLook[2];
    mGXD->SetCameraPosition(&tCameraEye, &tCameraLook);
    TW2AddIn::mGXD->SetCameraPosition(&tCameraEye, &tCameraLook);
}

/*
void TS_INPUT::MOUSEMOVE(int mX, int mY, WPARAM wPrm)
{
    float v4;
    float v5;
    float v6;
    float v7;
    float v8;
    float v9;
    float v10;
    float v11;
    float v12;
    float v14;
    float tCameraEyeX;
    float v16;
    float tCameraEyeY;
    float v18;
    float tCameraEyeZ;
    float v20;
    float v21;
    float v22;
    float v23;
    float v24;
    float mCameraLookX;
    float mCamLookX_2;
    float mCameraLookY;
    float mCamLookY_2;
    float mCameraLookZ;
    float mCamLookZ_2;
    float v31;

    if (mMAIN->mMainMode != 6 || mMAIN->mSubMode != 4)
    {
        mMousePosition.x = mX;
        mMousePosition.y = mY;
        return;
    }
    if (wPrm != 2)
    {
        mMousePosition.x = mX;
        mMousePosition.y = mY;
        return;
    }
    if (!mMYINFO->mUseAvatar.aVisibleState && !mCheckCameraRecord && mMYINFO->mPresentZoneNumber == 1194 || !mMYINFO->mUseAvatar.aVisibleState && mCheckCameraRecord && mCameraRecordState != 1)
    {
        mMousePosition.x = mX;
        mMousePosition.y = mY;
        return;
    }
    mCameraLookX = mGXD->mCameraLook.x;
    mCameraLookY = mGXD->mCameraLook.y;
    mCameraLookZ = mGXD->mCameraLook.z;
    tCameraEyeX = mGXD->mCameraEye.x;
    tCameraEyeY = mGXD->mCameraEye.y;
    tCameraEyeZ = mGXD->mCameraEye.z;
    v12 = (float)(mX - mMousePosition.x) * mCameraHRotateSpeed;
    mGXD->ChangeCameraForHorizon(v12);
    v11 = (float)(mY - mMousePosition.y) * mCameraVRotateSpeed;
    mGXD->ChangeCameraForVertical(v11);
    v21 = mUTIL->ReturnLengthXYZ(&mGXD->mCameraEye.x, &mGXD->mCameraLook.x);
    if (v21 <= 0.0)
    {
        v31 = 0.0;
    }
    else
    {
        v14 = mGXD->mCameraEye.y - mGXD->mCameraLook.y;
        v10 = fabs(v14);
        v9 = v10 / v21;
        v8 = asin(v9);
        v31 = v8 * 57.2957763671875;
    }
    if (mGXD->mCameraLook.y >= (float)mGXD->mCameraEye.y)
    {
        v6 = fabs(v31);
        if (mMinCameraAngle < (float)v6)
        {
            mGXD->SetCameraPosition(tCameraEyeX, tCameraEyeY, tCameraEyeZ, mCameraLookX, mCameraLookY, mCameraLookZ);
            TW2AddIn::mGXD->SetCameraPosition(tCameraEyeX, tCameraEyeY, tCameraEyeZ, mCameraLookX, mCameraLookY, mCameraLookZ);
            mMousePosition.x = mX;
            mMousePosition.y = mY;
            return;
        }
    }
    else
    {
        v7 = fabs(v31);
        if (mMaxCameraAngle < (float)v7)
        {
            mGXD->SetCameraPosition(tCameraEyeX, tCameraEyeY, tCameraEyeZ, mCameraLookX, mCameraLookY, mCameraLookZ);
            TW2AddIn::mGXD->SetCameraPosition(tCameraEyeX, tCameraEyeY, tCameraEyeZ, mCameraLookX, mCameraLookY, mCameraLookZ);
            mMousePosition.x = mX;
            mMousePosition.y = mY;
            return;
        }
    }
    mMousePosition.x = mX;
    mMousePosition.y = mY;
    mCamLookX_2 = mGXD->mCameraLook.x;
    mCamLookY_2 = mGXD->mCameraLook.y;
    mCamLookZ_2 = mGXD->mCameraLook.z;
    v22 = mGXD->mCameraEye.x - mGXD->mCameraLook.x;
    v23 = mGXD->mCameraEye.y - mGXD->mCameraLook.y;
    v24 = mGXD->mCameraEye.z - mGXD->mCameraLook.z;
    v5 = v24 * v24 + v23 * v23 + v22 * v22;
    v4 = sqrt(v5);
    if (v4 > 0.0f)
    {
        v22 = v22 / v4;
        v23 = v23 / v4;
        v24 = v24 / v4;
    }
    v16 = mPostCameraLength * v22 + mCamLookX_2;
    v18 = mPostCameraLength * v23 + mCamLookY_2;
    v20 = mPostCameraLength * v24 + mCamLookZ_2;
    mGXD->SetCameraPosition(v16, v18, v20, mCamLookX_2, mCamLookY_2, mCamLookZ_2);
    TW2AddIn::mGXD->SetCameraPosition(v16, v18, v20, mCamLookX_2, mCamLookY_2, mCamLookZ_2);
}
*/
void TS_INPUT::MOUSEWHEEL( short mD )
{
    if ( mMAIN->mMainMode != 6 || mMAIN->mSubMode != 4 )
        return;

	float tCameraLook[3] = {0};
	float tCameraEye[3] = {0};
	D3DXVECTOR3 tCameraDirection;
	float tCameraPostLength;
    float tCameraUnitDirection[3] = {0};
    BOOL tPostChange = FALSE;
    float tCamLength;

	tCameraLook[0] = mMYINFO->mAction.aLocation[0];
	tCameraLook[1] = mMYINFO->mAction.aLocation[1] + 10.0f;
	tCameraLook[2] = mMYINFO->mAction.aLocation[2];
	tCameraEye[0] = mGXD->mCameraEye.x - mGXD->mCameraLook.x + tCameraLook[0];
	tCameraEye[1] = mGXD->mCameraEye.y - mGXD->mCameraLook.y + tCameraLook[1];
	tCameraEye[2] = mGXD->mCameraEye.z - mGXD->mCameraLook.z + tCameraLook[2];

	mGXD->ChangeCameraForForward( ( (float) mD ) * mCameraStrafeSpeed );
	mPostCameraLength = mUTIL->ReturnLengthXYZ( (float *)&mGXD->mCameraEye, (float *)&mGXD->mCameraLook );

	if( mD > 0 )
	{
		if( mPostCameraLength < mMinCameraLength )
		{
            tPostChange = TRUE;
            tCamLength = mMinCameraLength;
		}
	}
	else
	{
        if ( mPostCameraLength > mMaxCameraLength )
        {
            tPostChange = TRUE;
            tCamLength = mMaxCameraLength;
        }
	}

    if ( tPostChange )
    {
        tCameraLook[0] = mGXD->mCameraLook.x;
        tCameraLook[1] = mGXD->mCameraLook.y;
        tCameraLook[2] = mGXD->mCameraLook.z;
        tCameraEye[0] = mGXD->mCameraEye.x;
        tCameraEye[1] = mGXD->mCameraEye.y;
        tCameraEye[2] = mGXD->mCameraEye.z;
        tCameraDirection[0] = tCameraEye[0] - tCameraLook[0];
        tCameraDirection[1] = tCameraEye[1] - tCameraLook[1];
        tCameraDirection[2] = tCameraEye[2] - tCameraLook[2];
        tCameraPostLength = D3DXVec3Length(&tCameraDirection);
        if (tCameraPostLength > 0.0f)
        {
            tCameraUnitDirection[0] = tCameraDirection[0] / tCameraPostLength;
            tCameraUnitDirection[1] = tCameraDirection[1] / tCameraPostLength;
            tCameraUnitDirection[2] = tCameraDirection[2] / tCameraPostLength;
        }
        else
        {
            tCameraUnitDirection[0] = 0.0f;
            tCameraUnitDirection[1] = 0.0f;
            tCameraUnitDirection[2] = 0.0f;
        }
        tCameraEye[0] = tCameraLook[0] + tCamLength * tCameraUnitDirection[0];
        tCameraEye[1] = tCameraLook[1] + tCamLength * tCameraUnitDirection[1];
        tCameraEye[2] = tCameraLook[2] + tCamLength * tCameraUnitDirection[2];
        mGXD->SetCameraPosition(tCameraEye[0], tCameraEye[1], tCameraEye[2], tCameraLook[0], tCameraLook[1], tCameraLook[2]);
        TW2AddIn::mGXD->SetCameraPosition(tCameraEye[0], tCameraEye[1], tCameraEye[2], tCameraLook[0], tCameraLook[1], tCameraLook[2]);
        mPostCameraLength = tCamLength;
    }
}

void TS_INPUT::KEYBOARD()
{
    float v3;
    float v4;
    float v5;
    float v6;
    float v7;
    float v8;
    float v9;
    float v10;
    float v11;
    float v12;
    float v13;
    float v14;
    D3DXVECTOR3 pOut;
    DWORD i;
    D3DXMATRIX pM;

    if ( mMAIN->mMainMode != 6 || mMAIN->mSubMode != 4 )
        return;

    if ( !mEDITBOX->mDataIndex )
    {
        if ( mMYINFO->mUseAvatar.aVisibleState || !mCheckCameraRecord )
        {
            if ( (mGXD->mKeyboardImmediateData[DIK_A] & 0x80) != 0 )
            {
#ifndef SEA_SERVER
                mGXD->ChangeCameraForHorizon(3.0f);
#else
                mGXD->ChangeCameraForHorizon(3.0f);
#endif // !SEA_SERVER
                return;
            }
            if ( (mGXD->mKeyboardImmediateData[DIK_D] & 0x80) != 0 )
            {
#ifndef SEA_SERVER
                mGXD->ChangeCameraForHorizon(-3.0f);
#else
                mGXD->ChangeCameraForHorizon(-3.0f);
#endif // !SEA_SERVER
                return;
            }
            goto LABEL_73;
        }
        if ( mCameraRecordState == 1 )
        {
            if ( (mGXD->mKeyboardImmediateData[DIK_W] & 0x80) != 0 )
            {
                if ( mMYINFO->mMoveZoneState )
                    return;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0] = mCameraRecordSpeed[0] * mGXD->mCameraForward.x + mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0];
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1] = mCameraRecordSpeed[0] * mGXD->mCameraForward.y + mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1];
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2] = mCameraRecordSpeed[0] * mGXD->mCameraForward.z + mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2];
                mPLAY->PROCESS_DATA_SEND_507(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
            }
            else if ( (mGXD->mKeyboardImmediateData[DIK_S] & 0x80) != 0 )
            {
                if ( mMYINFO->mMoveZoneState )
                    return;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0] - mCameraRecordSpeed[0] * mGXD->mCameraForward.x;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1] - mCameraRecordSpeed[0] * mGXD->mCameraForward.y;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2] - mCameraRecordSpeed[0] * mGXD->mCameraForward.z;
                mPLAY->PROCESS_DATA_SEND_507(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
            }
            else if ( (mGXD->mKeyboardImmediateData[DIK_A] & 0x80) != 0 )
            {
                v14 = mCameraRecordSpeed[1] * -1.0f;
                mGXD->ChangeCameraForHorizon(v14);
            }
            else if ( (mGXD->mKeyboardImmediateData[DIK_D] & 0x80) != 0 )
            {
                v13 = mCameraRecordSpeed[1] * 1.0f;
                mGXD->ChangeCameraForHorizon(v13);
            }
            else if ( (mGXD->mKeyboardImmediateData[DIK_Q] & 0x80) != 0 )
            {
                if ( mMYINFO->mMoveZoneState )
                    return;
                pOut.x = mGXD->mCameraForward.x;
                pOut.y = 0.0f;
                pOut.z = mGXD->mCameraForward.z;
                D3DXVec3Normalize(&pOut, &pOut);
                D3DXMatrixRotationY(&pM, 1.5707964f);
                D3DXVec3TransformNormal(&pOut, &pOut, &pM);
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0] - mCameraRecordSpeed[2] * pOut.x;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1] - mCameraRecordSpeed[2] * pOut.y;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2] - mCameraRecordSpeed[2] * pOut.z;
                mPLAY->PROCESS_DATA_SEND_507(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
            }
            else if ( (mGXD->mKeyboardImmediateData[DIK_E] & 0x80) != 0 )
            {
                if ( mMYINFO->mMoveZoneState )
                    return;
                pOut.x = mGXD->mCameraForward.x;
                pOut.y = 0.0f;
                pOut.z = mGXD->mCameraForward.z;
                D3DXVec3Normalize(&pOut, &pOut);
                D3DXMatrixRotationY(&pM, 1.5707964f);
                D3DXVec3TransformNormal(&pOut, &pOut, &pM);
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0] = mCameraRecordSpeed[2] * pOut.x + mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0];
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1] = mCameraRecordSpeed[2] * pOut.y + mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1];
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2] = mCameraRecordSpeed[2] * pOut.z + mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2];
                mPLAY->PROCESS_DATA_SEND_507(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
            }
            else if ( (mGXD->mKeyboardImmediateData[DIK_R] & 0x80) != 0 )
            {
                if ( mMYINFO->mMoveZoneState )
                    return;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1] + mCameraRecordSpeed[3];
                mPLAY->PROCESS_DATA_SEND_507(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
            }
            else if ( (mGXD->mKeyboardImmediateData[DIK_F] & 0x80) != 0 )
            {
                if ( mMYINFO->mMoveZoneState )
                    return;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1] - mCameraRecordSpeed[3];
                mPLAY->PROCESS_DATA_SEND_507(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
            }
            goto LABEL_73;
        }
        if ( mCameraRecordState != 2 )
        {
            if ( mCameraRecordState != 3 )
                goto LABEL_73;
            if ( (mGXD->mKeyboardImmediateData[DIK_W] & 0x80) != 0 )
            {
                v7 = mCameraRecordSpeed[0] * 0.1f;
                mGXD->ChangeCameraForForward(v7);
                mPostCameraLength = mUTIL->ReturnLengthXYZ(&mGXD->mCameraEye.x, &mGXD->mCameraLook.x);
                if ( mPostCameraLength < 10.0f )
                {
                    v6 = mCameraRecordSpeed[0] * -0.1f;
                    mGXD->ChangeCameraForForward(v6);
                    mPostCameraLength = mUTIL->ReturnLengthXYZ(&mGXD->mCameraEye.x, &mGXD->mCameraLook.x);
                }
                goto LABEL_73;
            }
            if ( (mGXD->mKeyboardImmediateData[DIK_S] & 0x80) != 0 )
            {
                v5 = mCameraRecordSpeed[0] * -0.1f;
                mGXD->ChangeCameraForForward(v5);
                mPostCameraLength = mUTIL->ReturnLengthXYZ(&mGXD->mCameraEye.x, &mGXD->mCameraLook.x);
                goto LABEL_73;
            }
            if ( (mGXD->mKeyboardImmediateData[DIK_A] & 0x80) != 0 )
            {
                v4 = mCameraRecordSpeed[1] * -1.0f;
                mGXD->ChangeCameraForHorizon(v4);
                goto LABEL_73;
            }
            if ( (mGXD->mKeyboardImmediateData[DIK_D] & 0x80) != 0 )
            {
                v3 = mCameraRecordSpeed[1] * 1.0f;
                mGXD->ChangeCameraForHorizon(v3);
                goto LABEL_73;
            }
            if ( (mGXD->mKeyboardImmediateData[DIK_Q] & 0x80) == 0 )
            {
                if ( (mGXD->mKeyboardImmediateData[DIK_E] & 0x80) == 0 )
                {
                    if ( (mGXD->mKeyboardImmediateData[DIK_R] & 0x80) == 0 )
                    {
                        if ( (mGXD->mKeyboardImmediateData[DIK_F] & 0x80) != 0 )
                        {
                            mGXD->mCameraEye.y = mGXD->mCameraEye.y - mCameraRecordSpeed[3];
                            mGXD->SetCameraPosition(mGXD->mCameraEye.x, mGXD->mCameraEye.y, mGXD->mCameraEye.z, mGXD->mCameraLook.x, mGXD->mCameraLook.y, mGXD->mCameraLook.z);
                            TW2AddIn::mGXD->SetCameraPosition(mGXD->mCameraEye.x, mGXD->mCameraEye.y, mGXD->mCameraEye.z, mGXD->mCameraLook.x, mGXD->mCameraLook.y, mGXD->mCameraLook.z);
                            mPostCameraLength = mUTIL->ReturnLengthXYZ(&mGXD->mCameraEye.x, &mGXD->mCameraLook.x);
                        }
                        goto LABEL_73;
                    }
                    goto LABEL_49;
                }
LABEL_47:
                pOut.x = mGXD->mCameraForward.x;
                pOut.y = 0.0f;
                pOut.z = mGXD->mCameraForward.z;
                D3DXVec3Normalize(&pOut, &pOut);
                D3DXMatrixRotationY(&pM, 1.5707964f);
                D3DXVec3TransformNormal(&pOut, &pOut, &pM);
                mGXD->mCameraEye.x = mCameraRecordSpeed[2] * 0.1f * pOut.x + mGXD->mCameraEye.x;
                mGXD->mCameraEye.y = mCameraRecordSpeed[2] * 0.1f * pOut.y + mGXD->mCameraEye.y;
                mGXD->mCameraEye.z = mCameraRecordSpeed[2] * 0.1f * pOut.z + mGXD->mCameraEye.z;
                mGXD->SetCameraPosition(mGXD->mCameraEye.x, mGXD->mCameraEye.y, mGXD->mCameraEye.z, mGXD->mCameraLook.x, mGXD->mCameraLook.y, mGXD->mCameraLook.z);
                TW2AddIn::mGXD->SetCameraPosition(mGXD->mCameraEye.x, mGXD->mCameraEye.y, mGXD->mCameraEye.z, mGXD->mCameraLook.x, mGXD->mCameraLook.y, mGXD->mCameraLook.z);
                mPostCameraLength = mUTIL->ReturnLengthXYZ(&mGXD->mCameraEye.x, &mGXD->mCameraLook.x);
                goto LABEL_73;
            }
LABEL_45:
            pOut.x = mGXD->mCameraForward.x;
            pOut.y = 0.0f;
            pOut.z = mGXD->mCameraForward.z;
            D3DXVec3Normalize(&pOut, &pOut);
            D3DXMatrixRotationY(&pM, 1.5707964f);
            D3DXVec3TransformNormal(&pOut, &pOut, &pM);
            mGXD->mCameraEye.x = mGXD->mCameraEye.x - mCameraRecordSpeed[2] * 0.1f * pOut.x;
            mGXD->mCameraEye.y = mGXD->mCameraEye.y - mCameraRecordSpeed[2] * 0.1f * pOut.y;
            mGXD->mCameraEye.z = mGXD->mCameraEye.z - mCameraRecordSpeed[2] * 0.1f * pOut.z;
            mGXD->SetCameraPosition(mGXD->mCameraEye.x, mGXD->mCameraEye.y, mGXD->mCameraEye.z, mGXD->mCameraLook.x, mGXD->mCameraLook.y, mGXD->mCameraLook.z);
            TW2AddIn::mGXD->SetCameraPosition(mGXD->mCameraEye.x, mGXD->mCameraEye.y, mGXD->mCameraEye.z, mGXD->mCameraLook.x, mGXD->mCameraLook.y, mGXD->mCameraLook.z);
            mPostCameraLength = mUTIL->ReturnLengthXYZ(&mGXD->mCameraEye.x, &mGXD->mCameraLook.x);
            goto LABEL_73;
        }
        if ( (mGXD->mKeyboardImmediateData[DIK_W] & 0x80) != 0 )
        {
            v12 = mCameraRecordSpeed[0] * 0.1f;
            mGXD->ChangeCameraForForward(v12);
            mPostCameraLength = mUTIL->ReturnLengthXYZ(&mGXD->mCameraEye.x, &mGXD->mCameraLook.x);
            if ( mPostCameraLength < 10.0f )
            {
                v11 = mCameraRecordSpeed[0] * -0.1f;
                mGXD->ChangeCameraForForward(v11);
                mPostCameraLength = mUTIL->ReturnLengthXYZ(&mGXD->mCameraEye.x, &mGXD->mCameraLook.x);
            }
            goto LABEL_73;
        }
        if ( (mGXD->mKeyboardImmediateData[DIK_S] & 0x80) != 0 )
        {
            v10 = mCameraRecordSpeed[0] * -0.1f;
            mGXD->ChangeCameraForForward(v10);
            mPostCameraLength = mUTIL->ReturnLengthXYZ(&mGXD->mCameraEye.x, &mGXD->mCameraLook.x);
        }
        else if ( (mGXD->mKeyboardImmediateData[DIK_A] & 0x80) != 0 )
        {
            v9 = mCameraRecordSpeed[1] * -1.0f;
            mGXD->ChangeCameraForHorizon(v9);
        }
        else
        {
            if ( (mGXD->mKeyboardImmediateData[DIK_D] & 0x80) == 0 )
            {
                if ( (mGXD->mKeyboardImmediateData[DIK_Q] & 0x80) == 0 )
                {
                    if ( (mGXD->mKeyboardImmediateData[DIK_E] & 0x80) == 0 )
                    {
                        if ( (mGXD->mKeyboardImmediateData[DIK_R] & 0x80) == 0 )
                        {
                            if ( (mGXD->mKeyboardImmediateData[DIK_F] & 0x80) != 0 )
                            {
                                mGXD->mCameraEye.y = mGXD->mCameraEye.y - mCameraRecordSpeed[3];
                                mGXD->SetCameraPosition(mGXD->mCameraEye.x, mGXD->mCameraEye.y, mGXD->mCameraEye.z, mGXD->mCameraLook.x, mGXD->mCameraLook.y, mGXD->mCameraLook.z);
                                TW2AddIn::mGXD->SetCameraPosition(mGXD->mCameraEye.x, mGXD->mCameraEye.y, mGXD->mCameraEye.z, mGXD->mCameraLook.x, mGXD->mCameraLook.y, mGXD->mCameraLook.z);
                                mPostCameraLength = mUTIL->ReturnLengthXYZ(&mGXD->mCameraEye.x, &mGXD->mCameraLook.x);
                            }
                            goto LABEL_73;
                        }
LABEL_49:
                        mGXD->mCameraEye.y = mGXD->mCameraEye.y + mCameraRecordSpeed[3];
                        mGXD->SetCameraPosition(mGXD->mCameraEye.x, mGXD->mCameraEye.y, mGXD->mCameraEye.z, mGXD->mCameraLook.x, mGXD->mCameraLook.y, mGXD->mCameraLook.z);
                        TW2AddIn::mGXD->SetCameraPosition(mGXD->mCameraEye.x, mGXD->mCameraEye.y, mGXD->mCameraEye.z, mGXD->mCameraLook.x, mGXD->mCameraLook.y, mGXD->mCameraLook.z);
                        mPostCameraLength = mUTIL->ReturnLengthXYZ(&mGXD->mCameraEye.x, &mGXD->mCameraLook.x);
                        goto LABEL_73;
                    }
                    goto LABEL_47;
                }
                goto LABEL_45;
            }
            v8 = mCameraRecordSpeed[1] * 1.0f;
            mGXD->ChangeCameraForHorizon(v8);
        }
    }
LABEL_73:
    for ( i = 0; i < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[i].dwData & 0x80) == 0; ++i )
        ;
    
    if ( i != mGXD->mKeyboardBufferedDataNum )
    {
        switch ( mGXD->mKeyboardBufferedData[i].dwOfs )
        {
            case DIK_1:
                if ( mMYINFO->mUseAvatar.aVisibleState || mCheckCameraRecord || mMYINFO->mPresentZoneNumber != 1194 )
                {
                    if ( mMYINFO->mUseAvatar.aVisibleState || mCheckCameraRecord || mMYINFO->mPresentZoneNumber != 270 && mMYINFO->mPresentZoneNumber != 271 && mMYINFO->mPresentZoneNumber != 272 && mMYINFO->mPresentZoneNumber != 273 && mMYINFO->mPresentZoneNumber != 274 )
                        break;
                    mGXD->SetCameraPosition(0.0f, 230.0f, 500.0f, 0.0f, 0.0f, 0.0f);
                    TW2AddIn::mGXD->SetCameraPosition(0.0f, 230.0f, 500.0f, 0.0f, 0.0f, 0.0f);
                }
                else
                {
                    mGXD->SetCameraPosition(0.0f, 273.0f, -892.0f, 0.0f, 63.0f, -1342.0f);
                    TW2AddIn::mGXD->SetCameraPosition(0.0f, 273.0f, -892.0f, 0.0f, 63.0f, -1342.0f);
                }
                mPostCameraLength = mUTIL->ReturnLengthXYZ(&mGXD->mCameraEye.x, &mGXD->mCameraLook.x);
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0] = mGXD->mCameraLook.x;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1] = mGXD->mCameraLook.y - 10.0f;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2] = mGXD->mCameraLook.z;
                mPLAY->PROCESS_DATA_SEND_507(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
                return;
            case DIK_2:
                if ( mMYINFO->mUseAvatar.aVisibleState || mCheckCameraRecord || mMYINFO->mPresentZoneNumber != 1194 )
                {
                    if ( mMYINFO->mUseAvatar.aVisibleState || mCheckCameraRecord || mMYINFO->mPresentZoneNumber != 270 && mMYINFO->mPresentZoneNumber != 271 && mMYINFO->mPresentZoneNumber != 272 && mMYINFO->mPresentZoneNumber != 273 && mMYINFO->mPresentZoneNumber != 274 )
                        break;
                    mGXD->SetCameraPosition(0.0f, 230.0f, 3500.0f, 0.0f, 0.0f, 4000.0f);
                    TW2AddIn::mGXD->SetCameraPosition(0.0f, 230.0f, 3500.0f, 0.0f, 0.0f, 4000.0f);
                }
                else
                {
                    mGXD->SetCameraPosition(-892.0f, 273.0f, 0.0f, -1342.0f, 63.0f, 0.0f);
                    TW2AddIn::mGXD->SetCameraPosition(-892.0f, 273.0f, 0.0f, -1342.0f, 63.0f, 0.0f);
                }
                mPostCameraLength = mUTIL->ReturnLengthXYZ(&mGXD->mCameraEye.x, &mGXD->mCameraLook.x);
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0] = mGXD->mCameraLook.x;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1] = mGXD->mCameraLook.y - 10.0f;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2] = mGXD->mCameraLook.z;
                mPLAY->PROCESS_DATA_SEND_507(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
                return;
            case DIK_3:
                if ( mMYINFO->mUseAvatar.aVisibleState || mCheckCameraRecord || mMYINFO->mPresentZoneNumber != 1194 )
                {
                    if ( mMYINFO->mUseAvatar.aVisibleState || mCheckCameraRecord || mMYINFO->mPresentZoneNumber != 270 && mMYINFO->mPresentZoneNumber != 271 && mMYINFO->mPresentZoneNumber != 272 && mMYINFO->mPresentZoneNumber != 273 && mMYINFO->mPresentZoneNumber != 274 )
                        break;
                    mGXD->SetCameraPosition(0.0f, 435.0f, -1280.0f, 0.0f, 0.0f, -800.0f);
                    TW2AddIn::mGXD->SetCameraPosition(0.0f, 435.0f, -1280.0f, 0.0f, 0.0f, -800.0f);
                }
                else
                {
                    mGXD->SetCameraPosition(0.0f, 273.0f, 892.0f, 0.0f, 63.0f, 1342.0f);
                    TW2AddIn::mGXD->SetCameraPosition(0.0f, 273.0f, 892.0f, 0.0f, 63.0f, 1342.0f);
                }
                mPostCameraLength = mUTIL->ReturnLengthXYZ(&mGXD->mCameraEye.x, &mGXD->mCameraLook.x);
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0] = mGXD->mCameraLook.x;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1] = mGXD->mCameraLook.y - 10.0f;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2] = mGXD->mCameraLook.z;
                mPLAY->PROCESS_DATA_SEND_507(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
                return;
            case DIK_4:
                if ( mMYINFO->mUseAvatar.aVisibleState || mCheckCameraRecord || mMYINFO->mPresentZoneNumber != 1194 )
                {
                    if ( mMYINFO->mUseAvatar.aVisibleState || mCheckCameraRecord || mMYINFO->mPresentZoneNumber != 270 && mMYINFO->mPresentZoneNumber != 271 && mMYINFO->mPresentZoneNumber != 272 && mMYINFO->mPresentZoneNumber != 273 && mMYINFO->mPresentZoneNumber != 274 )
                        break;
                    mGXD->SetCameraPosition(0.0f, 435.0f, 5250.0f, 0.0f, 0.0f, 4800.0f);
                    TW2AddIn::mGXD->SetCameraPosition(0.0f, 435.0f, 5250.0f, 0.0f, 0.0f, 4800.0f);
                }
                else
                {
                    mGXD->SetCameraPosition(892.0f, 273.0f, 0.0f, 1342.0f, 63.0f, 0.0f);
                    TW2AddIn::mGXD->SetCameraPosition(892.0f, 273.0f, 0.0f, 1342.0f, 63.0f, 0.0f);
                }
                mPostCameraLength = mUTIL->ReturnLengthXYZ(&mGXD->mCameraEye.x, &mGXD->mCameraLook.x);
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0] = mGXD->mCameraLook.x;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1] = mGXD->mCameraLook.y - 10.0f;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2] = mGXD->mCameraLook.z;
                mPLAY->PROCESS_DATA_SEND_507(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
                return;
            case DIK_5:
                if ( mMYINFO->mUseAvatar.aVisibleState || mCheckCameraRecord || mMYINFO->mPresentZoneNumber != 1194 )
                {
                    if ( mMYINFO->mUseAvatar.aVisibleState || mCheckCameraRecord || mMYINFO->mPresentZoneNumber != 270 && mMYINFO->mPresentZoneNumber != 271 && mMYINFO->mPresentZoneNumber != 272 && mMYINFO->mPresentZoneNumber != 273 && mMYINFO->mPresentZoneNumber != 274 )
                        break;
                    mGXD->SetCameraPosition(890.0f, 250.0f, 1690.0f, 520.0f, -59.0f, 1330.0f);
                    TW2AddIn::mGXD->SetCameraPosition(890.0f, 250.0f, 1690.0f, 520.0f, -59.0f, 1330.0f);
                }
                else
                {
                    mGXD->SetCameraPosition(151.0f, 366.0f, -418.0f, -419.0f, 136.0f, -531.0f);
                    TW2AddIn::mGXD->SetCameraPosition(151.0f, 366.0f, -418.0f, -419.0f, 136.0f, -531.0f);
                }
                mPostCameraLength = mUTIL->ReturnLengthXYZ(&mGXD->mCameraEye.x, &mGXD->mCameraLook.x);
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0] = mGXD->mCameraLook.x;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1] = mGXD->mCameraLook.y - 10.0f;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2] = mGXD->mCameraLook.z;
                mPLAY->PROCESS_DATA_SEND_507(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
                return;
            case DIK_6:
                if ( mMYINFO->mUseAvatar.aVisibleState || mCheckCameraRecord || mMYINFO->mPresentZoneNumber != 194 )
                {
                    if ( mMYINFO->mUseAvatar.aVisibleState || mCheckCameraRecord || mMYINFO->mPresentZoneNumber != 270 && mMYINFO->mPresentZoneNumber != 271 && mMYINFO->mPresentZoneNumber != 272 && mMYINFO->mPresentZoneNumber != 273 && mMYINFO->mPresentZoneNumber != 274 )
                        break;
                    mGXD->SetCameraPosition(-890.0f, 250.0f, 710.0f, -520.0f, -59.0f, 1050.0f);
                    TW2AddIn::mGXD->SetCameraPosition(-890.0f, 250.0f, 710.0f, -520.0f, -59.0f, 1050.0f);
                }
                else
                {
                    mGXD->SetCameraPosition(-418.0f, 366.0f, -151.0f, -531.0f, 136.0f, 419.0f);
                    TW2AddIn::mGXD->SetCameraPosition(-418.0f, 366.0f, -151.0f, -531.0f, 136.0f, 419.0f);
                }
                mPostCameraLength = mUTIL->ReturnLengthXYZ(&mGXD->mCameraEye.x, &mGXD->mCameraLook.x);
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0] = mGXD->mCameraLook.x;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1] = mGXD->mCameraLook.y - 10.0f;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2] = mGXD->mCameraLook.z;
                mPLAY->PROCESS_DATA_SEND_507(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
                return;
            case DIK_7:
                if ( mMYINFO->mUseAvatar.aVisibleState || mCheckCameraRecord || mMYINFO->mPresentZoneNumber != 1194 )
                {
                    if ( mMYINFO->mUseAvatar.aVisibleState || mCheckCameraRecord || mMYINFO->mPresentZoneNumber != 270 && mMYINFO->mPresentZoneNumber != 271 && mMYINFO->mPresentZoneNumber != 272 && mMYINFO->mPresentZoneNumber != 273 && mMYINFO->mPresentZoneNumber != 274 )
                        break;
                    mGXD->SetCameraPosition(-890.0f, 250.0f, 2310.0f, -535.0f, -59.0f, 2670.0f);
                    TW2AddIn::mGXD->SetCameraPosition(-890.0f, 250.0f, 2310.0f, -535.0f, -59.0f, 2670.0f);
                }
                else
                {
                    mGXD->SetCameraPosition(-151.0f, 366.0f, 418.0f, 419.0f, 136.0f, 531.0f);
                    TW2AddIn::mGXD->SetCameraPosition(-151.0f, 366.0f, 418.0f, 419.0f, 136.0f, 531.0f);
                }
                mPostCameraLength = mUTIL->ReturnLengthXYZ(&mGXD->mCameraEye.x, &mGXD->mCameraLook.x);
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0] = mGXD->mCameraLook.x;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1] = mGXD->mCameraLook.y - 10.0f;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2] = mGXD->mCameraLook.z;
                mPLAY->PROCESS_DATA_SEND_507(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
                return;
            case DIK_8:
                if ( mMYINFO->mUseAvatar.aVisibleState || mCheckCameraRecord || mMYINFO->mPresentZoneNumber != 1194 )
                {
                    if ( mMYINFO->mUseAvatar.aVisibleState || mCheckCameraRecord || mMYINFO->mPresentZoneNumber != 270 && mMYINFO->mPresentZoneNumber != 271 && mMYINFO->mPresentZoneNumber != 272 && mMYINFO->mPresentZoneNumber != 273 && mMYINFO->mPresentZoneNumber != 274 )
                        break;
                    mGXD->SetCameraPosition(890.0f, 250.0f, 3290.0f, 530.0f, -59.0f, 2925.0f);
                    TW2AddIn::mGXD->SetCameraPosition(890.0f, 250.0f, 3290.0f, 530.0f, -59.0f, 2925.0f);
                }
                else
                {
                    mGXD->SetCameraPosition(418.0f, 366.0f, 151.0f, 531.0f, 136.0f, -419.0f);
                    TW2AddIn::mGXD->SetCameraPosition(418.0f, 366.0f, 151.0f, 531.0f, 136.0f, -419.0f);
                }
                mPostCameraLength = mUTIL->ReturnLengthXYZ(&mGXD->mCameraEye.x, &mGXD->mCameraLook.x);
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0] = mGXD->mCameraLook.x;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1] = mGXD->mCameraLook.y - 10.0f;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2] = mGXD->mCameraLook.z;
                mPLAY->PROCESS_DATA_SEND_507(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
                return;
            case DIK_9:
                if ( mMYINFO->mUseAvatar.aVisibleState || mCheckCameraRecord || mMYINFO->mPresentZoneNumber != 1194 )
                    break;
                mGXD->SetCameraPosition(1185.0f, 1453.0f, 1185.0f, 0.0f, 0.0f, 63.0f);
                TW2AddIn::mGXD->SetCameraPosition(1185.0f, 1453.0f, 1185.0f, 0.0f, 0.0f, 63.0f);
                mPostCameraLength = mUTIL->ReturnLengthXYZ(&mGXD->mCameraEye.x, &mGXD->mCameraLook.x);
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0] = mGXD->mCameraLook.x;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1] = mGXD->mCameraLook.y - 10.0f;
                mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2] = mGXD->mCameraLook.z;
                mPLAY->PROCESS_DATA_SEND_507(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
                return;
            case DIK_P:
                if ( mMYINFO->mUseAvatar.aVisibleState || !mCheckCameraRecord )
                    break;
                if ( mCameraRecordState == 1 )
                {
                    mCameraRecordState = 2;
                }
                else if ( mCameraRecordState == 2 )
                {
                    mCameraRecordState = 1;
                }
                return;
            case DIK_L:
                if ( mMYINFO->mUseAvatar.aVisibleState || !mCheckCameraRecord )
                    break;
                if ( mCameraRecordState == 1 )
                {
                    if ( strcmp(mSelectAvatarName, aEmptyChar) )
                        mCameraRecordState = 3;
                }
                else if ( mCameraRecordState == 3 )
                {
                    mCameraRecordState = 1;
                    strcpy(mSelectAvatarName, aEmptyChar);
                }
                break;
            case DIK_Z:
                if ( mMYINFO->mUseAvatar.aVisibleState || !mCheckCameraRecord )
                    break;
                mCameraRecordSpeed[mCameraRecordSpeedMode] = mCameraRecordSpeed[mCameraRecordSpeedMode] - 1.0f;
                if ( mCameraRecordSpeed[mCameraRecordSpeedMode] < 1.0f )
                    mCameraRecordSpeed[mCameraRecordSpeedMode] = 1.0f;
                return;
            case DIK_X:
                if ( mMYINFO->mUseAvatar.aVisibleState || !mCheckCameraRecord )
                    break;
                if ( ++mCameraRecordSpeedMode == 4 )
                    mCameraRecordSpeedMode = 0;
                return;
            case DIK_C:
                if ( mMYINFO->mUseAvatar.aVisibleState || !mCheckCameraRecord )
                    break;
                mCameraRecordSpeed[mCameraRecordSpeedMode] = mCameraRecordSpeed[mCameraRecordSpeedMode] + 1.0f;
                if ( mCameraRecordSpeed[mCameraRecordSpeedMode] > 100.0f )
                    mCameraRecordSpeed[mCameraRecordSpeedMode] = 100.0f;
                return;
            case DIK_F12:
                mUTIL->ProcessForScreenShot();
                return;
            case DIK_HOME:
                if ( mMYINFO->mUseAvatar.aVisibleState )
                    break;
                mCheckDisplayUI = !mCheckDisplayUI;
                return;
            case DIK_PRIOR:
                if ( mMYINFO->mUseAvatar.aVisibleState )
                    break;
                if ( ++mDisplayInfoState == 4 )
                    mDisplayInfoState = 1;
                return;
            case DIK_END:
                if ( mMYINFO->mUseAvatar.aVisibleState )
                    break;
                if ( mCheckCameraRecord )
                {
                    InitForCameraRecord();
                    mCheckCameraRecord = 0;
                    mCameraRecordState = 0;
                }
                else
                {
                    InitForCameraRecord();
                    mCheckCameraRecord = 1;
                    mCameraRecordState = 1;
                }
                return;
            default:
                break;
        }
        if ( mMYINFO->mUseAvatar.aVisibleState || !mCheckCameraRecord || 
            (mGXD->mKeyboardImmediateData[DIK_W] & 0x80) == 0 && 
            (mGXD->mKeyboardImmediateData[DIK_S] & 0x80) == 0 &&
            (mGXD->mKeyboardImmediateData[DIK_A] & 0x80) == 0 &&
            (mGXD->mKeyboardImmediateData[DIK_D] & 0x80) == 0 &&
            (mGXD->mKeyboardImmediateData[DIK_R] & 0x80) == 0 &&
            (mGXD->mKeyboardImmediateData[DIK_F] & 0x80) == 0 &&
            (mGXD->mKeyboardImmediateData[DIK_Q] & 0x80) == 0 &&
            (mGXD->mKeyboardImmediateData[DIK_E] & 0x80) == 0 )
        {
            if ( !mEDITBOX->mDataIndex )
                goto LABEL_262;
            if ( mEDITBOX->mDataIndex == 6 )
            {
                for ( i = 0; i < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[i].dwData & 0x80) == 0; ++i )
                    ;
                if ( i != mGXD->mKeyboardBufferedDataNum && mGXD->mKeyboardBufferedData[i].dwOfs == 1 )
                {
                LABEL_262:
                    if ( (!mHELPUI->mActive || !mHELPUI->bIsClick[2]) && ACTION_VALID() && !mUI->KEYBOARD() )
                        mMAIN->KEYBOARD();
                }
            }
        }
    }
}

void TS_INPUT::InitForCameraRecord()
{
    mCheckCameraRecord = 0;
    mCameraRecordState = 0;
    strcpy(mSelectAvatarName, aEmptyChar);
    mCameraRecordSpeedMode = 0;
    mCameraRecordSpeed[0] = 20.0f;
    mCameraRecordSpeed[1] = 5.0f;
    mCameraRecordSpeed[2] = 5.0f;
    mCameraRecordSpeed[3] = 5.0f;
}

