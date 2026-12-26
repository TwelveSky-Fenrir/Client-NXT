#include "H01_Platform.h"
#include "H07_GUI.h"

BOOL UI::Init( void )
{
    if ( !mAUTOCHECKUI->Init() )
        return 0;
    if ( !mBOARDUI->Init() )
        return 0;
    if ( !mCHOICEUI->Init() )
        return 0;
    if ( !mMBOXUI->Init() )
        return 0;
    if ( !mCBOXUI->Init() )
        return 0;
    if ( !mTRIBENOTICEUI->Init() )
        return 0;
    if ( !mAUTOUI->Init() )
        return 0;
    if ( !mANIMALUI->Init() )
        return 0;
    if ( !mBONUSUI->Init() )
        return 0;
    if ( !mTRIBESKILLUI->Init() )
        return 0;
    if ( !mDREWARD_UI->Init() )
        return 0;
    if ( !mSTELLARUI->Init() )
        return 0;
    if ( !mCOSTUMEUI->Init() )
        return 0;
    if ( !mTRADEUI->Init() )
        return 0;
    if ( !mPSHOPUI->Init() )
        return 0;
    if ( !mAVATARUI->Init() )
        return 0;
    if ( !mNPCUI->Init() )
        return 0;
    if ( !mSTATUSUI->Init() )
        return 0;
    if ( !mINVENUI->Init() )
        return 0;
    if ( !mSKILLUI->Init() )
        return 0;
    if ( !mQUESTUI->Init() )
        return 0;
    if ( !mPARTYUI->Init() )
        return 0;
    if ( !mFRIENDUI->Init() )
        return 0;
    if ( !mGUILDUI->Init() )
        return 0;
    if ( !mOPTIONUI->Init() )
        return 0;
    if ( !mHELPUI->Init() )
        return 0;
    if ( !mTRIBEUI->Init() )
        return 0;
    if ( !mTRIBEBANKUI->Init() )
        return 0;
    if ( !mTRIBEVOTEUI->Init() )
        return 0;
    //if ( !mCInnerAuto->Init() )
    //    return 0;
    if ( !mBASICUI->Init() )
        return 0;
    if ( !mSPECIAL_SHOPUI->Init() )
        return 0;
    if ( !mHOISUNDO_UI->Init() )
        return 0;
    if ( !mGUILD_RANKING_UI->Init() )
        return 0;
    if ( !mRANK_BUFF_UI->Init() )
        return 0;
    if ( !mTRIBENOTIFYUI->Init() )
        return 0;
    if (!mWORLDCHATUI->Init())
        return 0;
    #ifdef USE_CAPSULE
    if ( !mCAPSULE_SHOPUI->Init() )
        return 0;
    #endif
    if ( !mHERORANKUI->Init() )
        return 0;
    if ( !mCHUGSOUNG_WAR_UI->Init() )
        return 0;
    if ( !mDRUNKUI->Init() )
        return 0;
    return mMIXSKILLUI->Init();
}

void UI::Free( void )
{
    mBASICUI->Free();
    mTRIBEVOTEUI->Free();
    mTRIBEBANKUI->Free();
    mTRIBEUI->Free();
    mHELPUI->Free();
    mOPTIONUI->Free();
    mGUILDUI->Free();
    mFRIENDUI->Free();
    mPARTYUI->Free();
    mQUESTUI->Free();
    mSKILLUI->Free();
    mINVENUI->Free();
    mSTATUSUI->Free();
    mNPCUI->Free();
    mAVATARUI->Free();
    mPSHOPUI->Free();
    mTRADEUI->Free();
    mTRIBESKILLUI->Free();
    mDREWARD_UI->Free();
    mSTELLARUI->Free();
    mCOSTUMEUI->Free();
    mBONUSUI->Free();
    mANIMALUI->Free();
    mAUTOUI->Free();
    mTRIBENOTICEUI->Free();
    mCBOXUI->Free();
    mMBOXUI->Free();
    mCHOICEUI->Free();
    mBOARDUI->Free();
    mAUTOCHECKUI->Free();
    mSPECIAL_SHOPUI->Free();
    mHOISUNDO_UI->Free();
    mGUILD_RANKING_UI->Free();
    mRANK_BUFF_UI->Free();
    mTRIBENOTIFYUI->Free();
    mWORLDCHATUI->Free();
    #ifdef USE_CAPSULE
    mCAPSULE_SHOPUI->Free();
    #endif
    mHERORANKUI->Free();
    mCHUGSOUNG_WAR_UI->Free();
    mDRUNKUI->Free();
    mMIXSKILLUI->Free();
}

void UI::InitForEnterZone( void )
{
    mEDITBOX->Set(0);
    mAUTOCHECKUI->InitForEnterZone();
    mBOARDUI->InitForEnterZone();
    mCHOICEUI->InitForEnterZone();
    mMBOXUI->InitForEnterZone();
    mCBOXUI->InitForEnterZone();
    mTRIBENOTICEUI->InitForEnterZone();
    mAUTOUI->InitForEnterZone();
    mANIMALUI->InitForEnterZone();
    mBONUSUI->InitForEnterZone();
    mTRIBESKILLUI->InitForEnterZone();
    mDREWARD_UI->InitForEnterZone();
    mSTELLARUI->InitForEnterZone();
    mCOSTUMEUI->InitForEnterZone();
    mTRADEUI->InitForEnterZone();
    mPSHOPUI->InitForEnterZone();
    mAVATARUI->InitForEnterZone();
    mNPCUI->InitForEnterZone();
    mSTATUSUI->InitForEnterZone();
    mINVENUI->InitForEnterZone();
    mSKILLUI->InitForEnterZone();
    mQUESTUI->InitForEnterZone();
    mPARTYUI->InitForEnterZone();
    mFRIENDUI->InitForEnterZone();
    mGUILDUI->InitForEnterZone();
    mOPTIONUI->InitForEnterZone();
    mHELPUI->InitForEnterZone();
    mTRIBEUI->InitForEnterZone();
    mTRIBEBANKUI->InitForEnterZone();
    mTRIBEVOTEUI->InitForEnterZone();
    mCInnerAuto->InitForMovezone();
    mBASICUI->InitForEnterZone();
    mSPECIAL_SHOPUI->InitForEnterZone();
    mHOISUNDO_UI->InitForEnterZone();
    mGUILD_RANKING_UI->InitForEnterZone();
    mRANK_BUFF_UI->InitForEnterZone();
    mTRIBENOTIFYUI->InitForEnterZone();
    mWORLDCHATUI->InitForEnterZone();
    #ifdef USE_CAPSULE
    mCAPSULE_SHOPUI->InitForEnterZone();
    #endif
    mHERORANKUI->InitForEnterZone();
    mCHUGSOUNG_WAR_UI->InitForEnterZone();
    mDRUNKUI->InitForEnterZone();
    mMIXSKILLUI->InitForEnterZone();
}

void UI::OffAllSubUI( int tCheckAllSubUI )
{
	if ( tCheckAllSubUI )
    {
        mSTATUSUI->Off();
        mINVENUI->Off();
    }
    mSKILLUI->Off();
    mQUESTUI->Off();
    mPARTYUI->Off();
    mFRIENDUI->Off();
    mGUILDUI->Off();
    mOPTIONUI->Off();
    mHELPUI->Off();
    mTRIBEUI->Off();
    mTRIBEBANKUI->Off();
    mTRIBEVOTEUI->Off();
    mAUTOUI->Off();
    mBONUSUI->Off();
    mANIMALUI->Off();
    mTRIBESKILLUI->Off();
    mDREWARD_UI->Off();
    mSTELLARUI->Off();
    mCOSTUMEUI->Off();
    mSPECIAL_SHOPUI->Off();
    mSKILLUI->Off();
    mCInnerAuto->mActive = 0;
    if ( mEDITBOX->mDataIndex == 20 )
        mEDITBOX->Set(0);
    mHOISUNDO_UI->Off();
    mGUILD_RANKING_UI->Off();
    mRANK_BUFF_UI->Off();
    #ifdef USE_CAPSULE
    mCAPSULE_SHOPUI->Off();
    #endif
    mHERORANKUI->Off();
    mCHUGSOUNG_WAR_UI->Off();
    mMYINFO->mCheck319TypeTop20RankState = 0;
    mDRUNKUI->Off();
    mMIXSKILLUI->Off();
}

BOOL UI::CheckActiveUIForItem( void )
{
	if ( mTRADEUI->mActive )
		return 1;
	if ( mPSHOPUI->mActive )
		return 1;
	if ( mAVATARUI[0].mActive )
		return 1;
	if ( mNPCUI->mActive )
		return 1;
	return mINVENUI->mActive;
}

BOOL UI::LBUTTONDOWN( int mX, int mY )
{
    BOOL result = 0;

    if (mMAIN->mMainMode != 6 || mMAIN->mSubMode != 4)
        goto LABEL_112;

    if (mX > mEDITBOX->mEditBoxInfo[3][0] && mX < mEDITBOX->mEditBoxInfo[3][2] && mY > mEDITBOX->mEditBoxInfo[3][1] && mY < mEDITBOX->mEditBoxInfo[3][3])
    {
        mEDITBOX->Set(4);
        return 1;
    }
    if (mX > mEDITBOX->mEditBoxInfo[4][0] && mX < mEDITBOX->mEditBoxInfo[4][2] && mY > mEDITBOX->mEditBoxInfo[4][1] && mY < mEDITBOX->mEditBoxInfo[4][3])
    {
        mEDITBOX->Set(5);
        return 1;
    }
    uX = 0;
    uY = mMYINFO->mScreenYSize - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[50]);
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1370], uX + 3, uY - 13, mX, mY))
    {
        GSOUND::PlayClick();
        mBASICUI->mChatType = 1;
        strcpy(mBASICUI->mChatTypeString, mMESSAGE->Return(94 + mBASICUI->mChatType));
        return 1;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1371], uX + 80, uY - 13, mX, mY))
    {
        GSOUND::PlayClick();
        mBASICUI->mChatType = 2;
        strcpy(mBASICUI->mChatTypeString, mMESSAGE->Return(94 + mBASICUI->mChatType));
        return 1;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1372], uX + 157, uY - 13, mX, mY))
    {
        GSOUND::PlayClick();
        mBASICUI->mChatType = 3;
        strcpy(mBASICUI->mChatTypeString, mMESSAGE->Return(94 + mBASICUI->mChatType));
        return 1;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1373], uX + 234, uY - 13, mX, mY))
    {
        GSOUND::PlayClick();
        mBASICUI->mChatType = 4;
        strcpy(mBASICUI->mChatTypeString, mMESSAGE->Return(94 + mBASICUI->mChatType));
        return 1;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1374], uX + 311, uY - 13, mX, mY))
    {
        GSOUND::PlayClick();
        mBASICUI->mChatType = 5;
        strcpy(mBASICUI->mChatTypeString, mMESSAGE->Return(94 + mBASICUI->mChatType));
        return 1;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1657], uX + 65, uY - 13, mX, mY))
    {
        GSOUND::PlayClick();
        mBASICUI->mNormalChatCheck = mBASICUI->mNormalChatCheck != 1;
        return 1;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1657], uX + 142, uY - 13, mX, mY))
    {
        GSOUND::PlayClick();
        mBASICUI->mPartyChatCheck = mBASICUI->mPartyChatCheck != 1;
        return 1;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1657], uX + 219, uY - 13, mX, mY))
    {
        GSOUND::PlayClick();
        mBASICUI->mGuildChatCheck = mBASICUI->mGuildChatCheck != 1;
        return 1;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1657], uX + 296, uY - 13, mX, mY))
    {
        GSOUND::PlayClick();
        mBASICUI->mClanChatCheck = mBASICUI->mClanChatCheck != 1;
        return 1;
    }
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1657], uX + 373, uY - 13, mX, mY))
    {
        GSOUND::PlayClick();
        mBASICUI->mShoutChatCheck = mBASICUI->mShoutChatCheck != 1;
        return 1;
    }
    else
    {
    LABEL_112:
        if (mAUTOCHECKUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mBOARDUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mCHOICEUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mMBOXUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mCBOXUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mTRIBENOTICEUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mAUTOUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mANIMALUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mBONUSUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mTRIBESKILLUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mDREWARD_UI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mSTELLARUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mCOSTUMEUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mTRADEUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mPSHOPUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mAVATARUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mNPCUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mSTATUSUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mINVENUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mSKILLUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mQUESTUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mPARTYUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mFRIENDUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mGUILDUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mOPTIONUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mHELPUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mTRIBEUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mTRIBEBANKUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mTRIBEVOTEUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mCInnerAuto->LBUTTONDOWN(mX, mY))
            return 1;
        if (mBASICUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mSPECIAL_SHOPUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mHOISUNDO_UI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mGUILD_RANKING_UI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mRANK_BUFF_UI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mWORLDCHATUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mTRIBENOTIFYUI->LBUTTONDOWN(mX, mY))
            return 1;
        #ifdef USE_CAPSULE
        if (mCAPSULE_SHOPUI->LBUTTONDOWN(mX, mY))
            return 1;
        #endif
        if (mHERORANKUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mCHUGSOUNG_WAR_UI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mDRUNKUI->LBUTTONDOWN(mX, mY))
            return 1;
        if (mMIXSKILLUI->LBUTTONDOWN(mX, mY))
            return 1;
    }
    return 0;
}

BOOL UI::LBUTTONUP( int mX, int mY )
{
    if (mAUTOCHECKUI->LBUTTONUP(mX, mY))
        return 1;
    if (mBOARDUI->LBUTTONUP(mX, mY))
        return 1;
    if (mCHOICEUI->LBUTTONUP(mX, mY))
        return 1;
    if (mMBOXUI->LBUTTONUP(mX, mY))
        return 1;
    if (mCBOXUI->LBUTTONUP(mX, mY))
        return 1;
    if (mTRIBENOTICEUI->LBUTTONUP(mX, mY))
        return 1;
    if (mAUTOUI->LBUTTONUP(mX, mY))
        return 1;
    if (mANIMALUI->LBUTTONUP(mX, mY))
        return 1;
    if (mBONUSUI->LBUTTONUP(mX, mY))
        return 1;
    if (mTRIBESKILLUI->LBUTTONUP(mX, mY))
        return 1;
    if (mDREWARD_UI->LBUTTONUP(mX, mY))
        return 1;
    if (mSTELLARUI->LBUTTONUP(mX, mY))
        return 1;
    if (mCOSTUMEUI->LBUTTONUP(mX, mY))
        return 1;
    if (mTRADEUI->LBUTTONUP(mX, mY))
        return 1;
    if (mPSHOPUI->LBUTTONUP(mX, mY))
        return 1;
    if (mAVATARUI->LBUTTONUP(mX, mY))
        return 1;
    if (mNPCUI->LBUTTONUP(mX, mY))
        return 1;
    if (mSTATUSUI->LBUTTONUP(mX, mY))
        return 1;
    if (mINVENUI->LBUTTONUP(mX, mY))
        return 1;
    if (mSKILLUI->LBUTTONUP(mX, mY))
        return 1;
    if (mQUESTUI->LBUTTONUP(mX, mY))
        return 1;
    if (mPARTYUI->LBUTTONUP(mX, mY))
        return 1;
    if (mFRIENDUI->LBUTTONUP(mX, mY))
        return 1;
    if (mGUILDUI->LBUTTONUP(mX, mY))
        return 1;
    if (mOPTIONUI->LBUTTONUP(mX, mY))
        return 1;
    if (mHELPUI->LBUTTONUP(mX, mY))
        return 1;
    if (mTRIBEUI->LBUTTONUP(mX, mY))
        return 1;
    if (mTRIBEBANKUI->LBUTTONUP(mX, mY))
        return 1;
    if (mTRIBEVOTEUI->LBUTTONUP(mX, mY))
        return 1;
    if (mCInnerAuto->LBUTTONUP(mX, mY))
        return 1;
    if (mBASICUI->LBUTTONUP(mX, mY))
        return 1;
    if (mSPECIAL_SHOPUI->LBUTTONUP(mX, mY))
        return 1;
    if (mHOISUNDO_UI->LBUTTONUP(mX, mY))
        return 1;
    if (mGUILD_RANKING_UI->LBUTTONUP(mX, mY))
        return 1;
    if (mRANK_BUFF_UI->LBUTTONUP(mX, mY))
        return 1;
    if (mWORLDCHATUI->LBUTTONUP(mX, mY))
        return 1;
    if (mTRIBENOTIFYUI->LBUTTONUP(mX, mY))
        return 1;
    #ifdef USE_CAPSULE
    if (mCAPSULE_SHOPUI->LBUTTONUP(mX, mY))
        return 1;
    #endif
    if (mHERORANKUI->LBUTTONUP(mX, mY))
        return 1;
    if (mCHUGSOUNG_WAR_UI->LBUTTONUP(mX, mY))
        return 1;
    if (mDRUNKUI->LBUTTONUP(mX, mY))
        return 1;
    return mMIXSKILLUI->LBUTTONUP(mX, mY);
}

BOOL UI::RBUTTONDOWN( int mX, int mY )
{
    if (mAUTOCHECKUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mBOARDUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mCHOICEUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mMBOXUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mCBOXUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mTRIBENOTICEUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mAUTOUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mANIMALUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mBONUSUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mTRIBESKILLUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mDREWARD_UI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mSTELLARUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mCOSTUMEUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mTRADEUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mPSHOPUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mAVATARUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mNPCUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mSTATUSUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mINVENUI->AskUseItem(mX, mY))
        return 1;
    if (mSKILLUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mQUESTUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mPARTYUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mFRIENDUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mGUILDUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mOPTIONUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mHELPUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mTRIBEUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mTRIBEBANKUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mTRIBEVOTEUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mBASICUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mSPECIAL_SHOPUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mHOISUNDO_UI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mGUILD_RANKING_UI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mRANK_BUFF_UI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mWORLDCHATUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mTRIBENOTIFYUI->RBUTTONDOWN(mX, mY))
        return 1;
    #ifdef USE_CAPSULE
    if (mCAPSULE_SHOPUI->RBUTTONDOWN(mX, mY))
        return 1;
    #endif
    if (mHERORANKUI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mCHUGSOUNG_WAR_UI->RBUTTONDOWN(mX, mY))
        return 1;
    if (mDRUNKUI->RBUTTONDOWN(mX, mY))
        return 1;
    return mMIXSKILLUI->RBUTTONDOWN(mX, mY);
}

BOOL UI::RBUTTONUP(int mX, int mY)
{
    if (mAUTOCHECKUI->RBUTTONUP(mX, mY))
        return 1;
    if (mBOARDUI->RBUTTONUP(mX, mY))
        return 1;
    if (mCHOICEUI->RBUTTONUP(mX, mY))
        return 1;
    if (mMBOXUI->RBUTTONUP(mX, mY))
        return 1;
    if (mCBOXUI->RBUTTONUP(mX, mY))
        return 1;
    if (mTRIBENOTICEUI->RBUTTONUP(mX, mY))
        return 1;
    if (mAUTOUI->RBUTTONUP(mX, mY))
        return 1;
    if (mANIMALUI->RBUTTONUP(mX, mY))
        return 1;
    if (mBONUSUI->RBUTTONUP(mX, mY))
        return 1;
    if (mTRIBESKILLUI->RBUTTONUP(mX, mY))
        return 1;
    if (mDREWARD_UI->RBUTTONUP(mX, mY))
        return 1;
    if (mSTELLARUI->RBUTTONUP(mX, mY))
        return 1;
    if (mCOSTUMEUI->RBUTTONUP(mX, mY))
        return 1;
    if (mTRADEUI->RBUTTONUP(mX, mY))
        return 1;
    if (mPSHOPUI->RBUTTONUP(mX, mY))
        return 1;
    if (mAVATARUI->RBUTTONUP(mX, mY))
        return 1;
    if (mNPCUI->RBUTTONUP(mX, mY))
        return 1;
    if (mSTATUSUI->RBUTTONUP(mX, mY))
        return 1;
    if (mINVENUI->RBUTTONUP(mX, mY))
        return 1;
    if (mSKILLUI->RBUTTONUP(mX, mY))
        return 1;
    if (mQUESTUI->RBUTTONUP(mX, mY))
        return 1;
    if (mPARTYUI->RBUTTONUP(mX, mY))
        return 1;
    if (mFRIENDUI->RBUTTONUP(mX, mY))
        return 1;
    if (mGUILDUI->RBUTTONUP(mX, mY))
        return 1;
    if (mOPTIONUI->RBUTTONUP(mX, mY))
        return 1;
    if (mHELPUI->RBUTTONUP(mX, mY))
        return 1;
    if (mTRIBEUI->RBUTTONUP(mX, mY))
        return 1;
    if (mTRIBEBANKUI->RBUTTONUP(mX, mY))
        return 1;
    if (mTRIBEVOTEUI->RBUTTONUP(mX, mY))
        return 1;
    if (mBASICUI->RBUTTONUP(mX, mY))
        return 1;
    if (mSPECIAL_SHOPUI->RBUTTONUP(mX, mY))
        return 1;
    if (mHOISUNDO_UI->RBUTTONUP(mX, mY))
        return 1;
    if (mGUILD_RANKING_UI->RBUTTONUP(mX, mY))
        return 1;
    if (mRANK_BUFF_UI->RBUTTONUP(mX, mY))
        return 1;
    if (mWORLDCHATUI->RBUTTONUP(mX, mY))
        return 1;
    if (mTRIBENOTIFYUI->RBUTTONUP(mX, mY))
        return 1;
    #ifdef USE_CAPSULE
    if (mCAPSULE_SHOPUI->RBUTTONUP(mX, mY))
        return 1;
    #endif
    if (mHERORANKUI->RBUTTONUP(mX, mY))
        return 1;
    if (mCHUGSOUNG_WAR_UI->RBUTTONUP(mX, mY))
        return 1;
    if (mDRUNKUI->RBUTTONUP(mX, mY))
        return 1;
    return mMIXSKILLUI->RBUTTONUP(mX, mY);
}

BOOL UI::KEYBOARD(void)
{
    if (mAUTOCHECKUI->KEYBOARD())
        return 1;
    if (mBOARDUI->KEYBOARD())
        return 1;
    if (mCHOICEUI->KEYBOARD())
        return 1;
    if (mMBOXUI->KEYBOARD())
        return 1;
    if (mCBOXUI->KEYBOARD())
        return 1;
    if (mTRIBENOTICEUI->KEYBOARD())
        return 1;
    if (mAUTOUI->KEYBOARD())
        return 1;
    if (mANIMALUI->KEYBOARD())
        return 1;
    if (mBONUSUI->KEYBOARD())
        return 1;
    if (mTRIBESKILLUI->KEYBOARD())
        return 1;
    if (mDREWARD_UI->KEYBOARD())
        return 1;
    if (mSTELLARUI->KEYBOARD())
        return 1;
    if (mCOSTUMEUI->KEYBOARD())
        return 1;
    if (mTRADEUI->KEYBOARD())
        return 1;
    if (mPSHOPUI->KEYBOARD())
        return 1;
    if (mAVATARUI->KEYBOARD())
        return 1;
    if (mNPCUI->KEYBOARD())
        return 1;
    if (mSTATUSUI->KEYBOARD())
        return 1;
    if (mINVENUI->KEYBOARD())
        return 1;
    if (mSKILLUI->KEYBOARD())
        return 1;
    if (mQUESTUI->KEYBOARD())
        return 1;
    if (mPARTYUI->KEYBOARD())
        return 1;
    if (mFRIENDUI->KEYBOARD())
        return 1;
    if (mGUILDUI->KEYBOARD())
        return 1;
    if (mOPTIONUI->KEYBOARD())
        return 1;
    if (mHELPUI->KEYBOARD())
        return 1;
    if (mTRIBEUI->KEYBOARD())
        return 1;
    if (mTRIBEBANKUI->KEYBOARD())
        return 1;
    if (mTRIBEVOTEUI->KEYBOARD())
        return 1;
    if (mBASICUI->KEYBOARD())
        return 1;
    if (mSPECIAL_SHOPUI->KEYBOARD())
        return 1;
    if (mHOISUNDO_UI->KEYBOARD())
        return 1;
    if (mGUILD_RANKING_UI->KEYBOARD())
        return 1;
    if (mRANK_BUFF_UI->KEYBOARD())
        return 1;
    if (mWORLDCHATUI->KEYBOARD())
        return 1;
    if (mTRIBENOTIFYUI->KEYBOARD())
        return 1;
    #ifdef USE_CAPSULE
    if (mCAPSULE_SHOPUI->KEYBOARD())
        return 1;
    #endif
    if (mHERORANKUI->KEYBOARD())
        return 1;
    if (mCHUGSOUNG_WAR_UI->KEYBOARD())
        return 1;
    if (mDRUNKUI->KEYBOARD())
        return 1;
    return mMIXSKILLUI->KEYBOARD();
}

void UI::Draw( void )
{
    LONG mY;
    LONG mX;
    struct tagPOINT Point;

    GetCursorPos(&Point);
    ScreenToClient(mApp->hMainWindow, &Point);
    mX = Point.x;
    mY = Point.y;
    mBASICUI->Draw( mX, mY );
    mTRIBEVOTEUI->Draw( mX, mY );
    mTRIBEBANKUI->Draw( mX, mY );
    mTRIBEUI->Draw( mX, mY );
    mHELPUI->Draw( mX, mY );
    mOPTIONUI->Draw( mX, mY );
    mGUILDUI->Draw( mX, mY );
    mFRIENDUI->Draw( mX, mY );
    mPARTYUI->Draw( mX, mY );
    mQUESTUI->Draw( mX, mY );
    mCInnerAuto->Draw( mX, mY );
    mSKILLUI->Draw( mX, mY );
    mINVENUI->Draw( mX, mY );
    mSTATUSUI->Draw( mX, mY );
    mNPCUI->Draw( mX, mY );
    mAVATARUI->Draw( mX, mY );
    mPSHOPUI->Draw( mX, mY );
    mTRADEUI->Draw( mX, mY );
    mTRIBESKILLUI->Draw( mX, mY );
    mBONUSUI->Draw( mX, mY );
    mANIMALUI->Draw( mX, mY );
    mDREWARD_UI->Draw( mX, mY );
    mSTELLARUI->Draw( mX, mY );
    mCOSTUMEUI->Draw( mX, mY );
    mAUTOUI->Draw( mX, mY );
    mTRIBENOTICEUI->Draw( mX, mY );
    mHOISUNDO_UI->Draw( mX, mY );
    mGUILD_RANKING_UI->Draw( mX, mY );
    mSPECIAL_SHOPUI->Draw( mX, mY );
    mRANK_BUFF_UI->Draw( mX, mY );
    mWORLDCHATUI->Draw( mX, mY );
    mTRIBENOTIFYUI->Draw( mX, mY );
    #ifdef USE_CAPSULE
    mCAPSULE_SHOPUI->Draw( mX, mY );
    #endif
    mHERORANKUI->Draw( mX, mY );
    mCHUGSOUNG_WAR_UI->Draw( mX, mY );
    mDRUNKUI->Draw( mX, mY );
    mMIXSKILLUI->Draw( mX, mY );
    mCBOXUI->Draw( mX, mY );
    mMBOXUI->Draw( mX, mY );
    mCHOICEUI->Draw( mX, mY );
    mBOARDUI->Draw( mX, mY );
    mAUTOCHECKUI->Draw( mX, mY );
    mUI->DrawForRollover( mX, mY );
}

BOOL UI::DrawForRollover( int mX, int mY )
{
    if (mAUTOCHECKUI->DrawForRollover(mX, mY))
        return 1;
    if (mBOARDUI->DrawForRollover(mX, mY))
        return 1;
    if (mCHOICEUI->DrawForRollover(mX, mY))
        return 1;
    if (mMBOXUI->DrawForRollover(mX, mY))
        return 1;
    if (mCBOXUI->DrawForRollover(mX, mY))
        return 1;
    if (mTRIBENOTICEUI->DrawForRollover(mX, mY))
        return 1;
    if (mAUTOUI->DrawForRollover(mX, mY))
        return 1;
    if (mANIMALUI->DrawForRollover(mX, mY))
        return 1;
    if (mBONUSUI->DrawForRollover(mX, mY))
        return 1;
    if (mTRIBESKILLUI->DrawForRollover(mX, mY))
        return 1;
    if (mDREWARD_UI->DrawForRollover(mX, mY))
        return 1;
    if (mSTELLARUI->DrawForRollover(mX, mY))
        return 1;
    if (mCOSTUMEUI->DrawForRollover(mX, mY))
        return 1;
    if (mTRADEUI->DrawForRollover(mX, mY))
        return 1;
    if (mPSHOPUI->DrawForRollover(mX, mY))
        return 1;
    if (mAVATARUI->DrawForRollover(mX, mY))
        return 1;
    if (mNPCUI->DrawForRollover(mX, mY))
        return 1;
    if (mSTATUSUI->DrawForRollover(mX, mY))
        return 1;
    if (mINVENUI->DrawForRollover(mX, mY))
        return 1;
    if (mSKILLUI->DrawForRollover(mX, mY))
        return 1;
    if (mQUESTUI->DrawForRollover(mX, mY))
        return 1;
    if (mPARTYUI->DrawForRollover(mX, mY))
        return 1;
    if (mFRIENDUI->DrawForRollover(mX, mY))
        return 1;
    if (mGUILDUI->DrawForRollover(mX, mY))
        return 1;
    if (mOPTIONUI->DrawForRollover(mX, mY))
        return 1;
    if (mHELPUI->DrawForRollover(mX, mY))
        return 1;
    if (mTRIBEUI->DrawForRollover(mX, mY))
        return 1;
    if (mTRIBEBANKUI->DrawForRollover(mX, mY))
        return 1;
    if (mTRIBEVOTEUI->DrawForRollover(mX, mY))
        return 1;
    if (mBASICUI->DrawForRollover(mX, mY))
        return 1;
    if (mSPECIAL_SHOPUI->DrawForRollover(mX, mY))
        return 1;
    if (mWORLDCHATUI->DrawForRollover(mX, mY))
        return 1;
    if (mTRIBENOTIFYUI->DrawForRollover(mX, mY))
        return 1;
    #ifdef USE_CAPSULE
    if (mCAPSULE_SHOPUI->DrawForRollover(mX, mY))
        return 1;
    #endif
    if (mHERORANKUI->DrawForRollover(mX, mY))
        return 1;
    if (mCHUGSOUNG_WAR_UI->DrawForRollover(mX, mY))
        return 1;
    if (mDRUNKUI->DrawForRollover(mX, mY))
        return 1;
    return mMIXSKILLUI->DrawForRollover(mX, mY);
}
