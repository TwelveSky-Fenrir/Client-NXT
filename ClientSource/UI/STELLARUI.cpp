#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region STELLAR_CORE_UI
BOOL STELLARUI::Init(void)
{
	mActive = FALSE;
	return TRUE;
}

void STELLARUI::Free(void)
{
}

void STELLARUI::InitForEnterZone(void)
{
	Init();
}

void STELLARUI::Set(void)
{
	int i;

	if (mUTIL->CheckInfiniteBattleZone())
	{
		mBASICUI->Insert1(1352);
	}
	else
	{
		mActive = 1;
		for (i = 0; i < ARRAYSIZE(bIsClick); i++)
			bIsClick[i] = FALSE;
	}
}

void STELLARUI::Off(void)
{
	if (mActive)
		mActive = FALSE;
}

BOOL STELLARUI::LBUTTONDOWN(int mX, int mY)
{
	int i;

	if (!mActive)
		return 0;

	uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3209]);
	uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3209]);
	for (i = 0; i < MAX_AVATAR_STELLAR_NUM; i++)
	{
		if (mMYINFO->mUseAvatar.aStellarCore[i] >= 1 && mX > uX + 55 * (i % 5) + 19 && mX < uX + 55 * (i % 5) + 74 && mY > uY + 55 * (i / 5) + 41 && mY < uY + 55 * (i / 5) + 96)
			break;
	}

	if (i == MAX_AVATAR_STELLAR_NUM)
	{
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3210], uX + 16, uY + 165, mX, mY))
		{
			GSOUND::PlayClick();
			bIsClick[0] = 1;
			return 1;
		}
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3212], uX + 87, uY + 165, mX, mY))
		{
			GSOUND::PlayClick();
			bIsClick[1] = 1;
			return 1;
		}
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3214], uX + 158, uY + 165, mX, mY))
		{
			GSOUND::PlayClick();
			bIsClick[2] = 1;
			return 1;
		}
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3216], uX + 229, uY + 165, mX, mY))
		{
			GSOUND::PlayClick();
			bIsClick[3] = 1;
			return 1;
		}
		return GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3209], uX, uY, mX, mY);
	}

	if (mMYINFO->mUseAvatar.aStellarCoreIndex < MAX_AVATAR_STELLAR_NUM || mMYINFO->mUseAvatar.aStellarCoreIndex > MAX_AVATAR_STELLAR_NUM2)
	{
		GSOUND::PlayClick();
		if (!mMYINFO->mMoveZoneState)
		{
			if (mMYINFO->mUseAvatar.aStellarCoreIndex == i)
				mTRANSFER->T_STELLAR_STATE_SEND(2, i);
			else
				mTRANSFER->T_STELLAR_STATE_SEND(1, i);
		}
	}
	else
	{
		mBASICUI->Insert1(1523);
	}
	return 1;
}

BOOL STELLARUI::LBUTTONUP(int mX, int mY)
{
	BOOL result = 1;

	if (!mActive)
		return 0;
	uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3209]);
	uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3209]);
	if (bIsClick[0])
	{
		bIsClick[0] = 0;
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3210], uX + 16, uY + 165, mX, mY))
		{
			if (mMYINFO->mUseAvatar.aStellarCoreIndex == -1)
			{
				mBASICUI->Insert1(1518);
			}
			else if (mMYINFO->mUseAvatar.aStellarCoreIndex < MAX_AVATAR_STELLAR_NUM || mMYINFO->mUseAvatar.aStellarCoreIndex > MAX_AVATAR_STELLAR_NUM2)
			{
				if (!mMYINFO->mMoveZoneState)
				{
					mTRANSFER->T_STELLAR_STATE_SEND(5, mMYINFO->mUseAvatar.aStellarCoreIndex);
				}
			}
			else
			{
				mBASICUI->Insert1(1523);
			}
		}
	}
	else if (bIsClick[1])
	{
		bIsClick[1] = 0;
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3212], uX + 87, uY + 165, mX, mY))
			Up(1);
	}
	else if (bIsClick[2])
	{
		bIsClick[2] = 0;
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3214], uX + 158, uY + 165, mX, mY))
			Down(1);
	}
	else if (bIsClick[3])
	{
		bIsClick[3] = 0;
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3216], uX + 229, uY + 165, mX, mY))
			Off();
	}
	else
	{
		result = 0;
	}
	return result;
}

BOOL STELLARUI::RBUTTONDOWN(int mX, int mY)
{
	return 0;
}

BOOL STELLARUI::RBUTTONUP(int mX, int mY)
{
	return 0;
}

BOOL STELLARUI::KEYBOARD(void)
{
	return 0;
}

void STELLARUI::Draw(int mX, int mY)
{
	ITEM_INFO* v6;
	int i;
	int sX, sY;

	if (mActive)
	{
		uX = GIMAGE2D::GetPngXScreen(&my.mPNG_UI[PNG_UI::UI_STELLAR]);
		uY = GIMAGE2D::GetPngYScreen(&my.mPNG_UI[PNG_UI::UI_STELLAR]);
		if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::UI_STELLAR], uX, uY, mX, mY))
			mPOINTER->Set(0);
		GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::UI_STELLAR], uX, uY);
		for (i = 0; i < MAX_AVATAR_STELLAR_NUM; i++)
		{
			if (mMYINFO->mUseAvatar.aStellarCore[i] >= 1)
			{
				sX = uX + 55 * (i % 5) + 19;
				sY = uY + 55 * (i / 5) + 41;
				v6 = mITEM->Search(mMYINFO->mUseAvatar.aStellarCore[i]);
				if (v6)
				{
					Img2::Display(v6->iDataNumber2D - 1, sX, sY);
					if (mMYINFO->mUseAvatar.aStellarCoreIndex == i || mMYINFO->mUseAvatar.aStellarCoreIndex == i + MAX_AVATAR_STELLAR_NUM)
						GIMAGE2D::Display(&mGDATA->mUI_MAIN[2792], sX, sY);
				}
			}
		}
		if (bIsClick[0])
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[3211], uX + 16, uY + 165);
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3210], uX + 16, uY + 165, mX, mY))
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[3210], uX + 16, uY + 165);
		}
		if (bIsClick[1])
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[3213], uX + 87, uY + 165);
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3212], uX + 87, uY + 165, mX, mY))
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[3212], uX + 87, uY + 165);
		}
		if (bIsClick[2])
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[3215], uX + 158, uY + 165);
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3214], uX + 158, uY + 165, mX, mY))
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[3214], uX + 158, uY + 165);
		}
		if (bIsClick[3])
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[3217], uX + 229, uY + 165);
		}
		else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3216], uX + 229, uY + 165, mX, mY))
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[3216], uX + 229, uY + 165);
		}
	}
}

BOOL STELLARUI::DrawForRollover(int mX, int mY)
{
	int i;

	if (!mActive)
		return 0;
	uX = GIMAGE2D::GetPngXScreen(&my.mPNG_UI[PNG_UI::UI_STELLAR]);
	uY = GIMAGE2D::GetPngYScreen(&my.mPNG_UI[PNG_UI::UI_STELLAR]);
	for (i = 0; i < MAX_AVATAR_STELLAR_NUM; i++)
	{
		if (mMYINFO->mUseAvatar.aStellarCore[i] >= 1 && mX > uX + 55 * (i % 5) + 19 && mX < uX + 55 * (i % 5) + 74 && mY > uY + 55 * (i / 5) + 41 && mY < uY + 55 * (i / 5) + 96)
		{
			mINVENUI->IsFindItem(mX, mY, mMYINFO->mUseAvatar.aStellarCore[i], 0, 0, 0, 0, 0, 0, 0, mMYINFO->mUseAvatar.aStellarCoreExpireDate[i], 0, 0, 0, 0);
			return 1;
		}
	}
	return 0;
}

void STELLARUI::Up(int a1)
{
	if (mUTIL->CheckInfiniteBattleZone())
	{
		mBASICUI->Insert1(1352);
	}
	else if (mMYINFO->mUseAvatar.aStellarCoreIndex == -1)
	{
		if (a1)
		{
			mBASICUI->Insert1(1518);
		}
	}
	else if (mMYINFO->mUseAvatar.aStellarCoreIndex >= 0 && mMYINFO->mUseAvatar.aStellarCoreIndex <= (MAX_AVATAR_STELLAR_NUM - 1))
	{
		if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 1)
		{
			if (!mMYINFO->mMoveZoneState)
			    mTRANSFER->T_STELLAR_STATE_SEND(3, 0);
		}
		else if (a1)
		{
			mBASICUI->Insert1(925);
		}
	}
	else if (a1)
	{
		mBASICUI->Insert1(1520);
	}
}

void STELLARUI::Down(int a1)
{
	if (mUTIL->CheckInfiniteBattleZone())
	{
		mBASICUI->Insert1(1352);
	}
	else if (mMYINFO->mUseAvatar.aStellarCoreIndex == -1)
	{
		if (a1)
		{
			mBASICUI->Insert1(1518);
		}
	}
	else if (mMYINFO->mUseAvatar.aStellarCoreIndex >= MAX_AVATAR_STELLAR_NUM && mMYINFO->mUseAvatar.aStellarCoreIndex <= MAX_AVATAR_STELLAR_NUM2)
	{
		if (!mMYINFO->mMoveZoneState)
		    mTRANSFER->T_STELLAR_STATE_SEND(4, 0);
	}
	else if (a1)
	{
		mBASICUI->Insert1(1526);
	}
}

#pragma endregion STELLAR_CORE_UI
