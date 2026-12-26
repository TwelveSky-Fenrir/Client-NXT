#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region DREWARD_UI
BOOL DREWARD_UI::Init(void)
{
	mRewardItem[0] = 0;
	mRewardItem[1] = 0;
	mRewardItem[2] = 0;
	mRewardItem[3] = 0;
	mRewardItem[4] = 0;
	mRewardItem[5] = 0;
	mRewardItem[6] = 0;
	mRewardDay = 0;
	mActive = FALSE;
	return TRUE;
}

void DREWARD_UI::Free(void)
{
}

void DREWARD_UI::InitForEnterZone(void)
{
	Init();
}

void DREWARD_UI::Set(void)
{
	int i;

	mTRANSFER->T_GET_REWARD_ITEM_SEND();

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

void DREWARD_UI::Off(void)
{
	if (mActive)
		mActive = FALSE;
}

BOOL DREWARD_UI::LBUTTONDOWN(int mX, int mY)
{
	int i;

	if (!mActive)
		return 0;

	uX = GIMAGE2D::GetPngXScreen(&my.mPNG_UI[PNG_UI::UI_DREWARD]);
	uY = GIMAGE2D::GetPngYScreen(&my.mPNG_UI[PNG_UI::UI_DREWARD]);

	for (i = 0; i < 7; i++)
	{
		if (i < 6)
		{
			if (mX > uX + 115 * (i % 3) + 67
				&& mX < uX + 115 * (i % 3) + 122
				&& mY > uY + 95 * (i / 3) + 118
				&& mY < uY + 95 * (i / 3) + 173
				)
			{
				break;
			}
		}
		else
		{
			if (mX > uX + (115 * (i % 3) + 67) + 115
				&& mX < uX + (115 * (i % 3) + 122) + 115
				&& mY > uY + 95 * (i / 3) + 118
				&& mY < uY + 95 * (i / 3) + 173
				)
			{
				break;
			}
		}
	}

	if (i == 7)
	{
		return GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::UI_DREWARD], uX, uY, mX, mY);
	}

	if (i == mRewardDay)
	{
		mCBOXUI->Set(1002, "Claim this Rewards ?", aEmptyChar);
		GSOUND::PlayClick();
		return 1;
	}
	mBASICUI->Insert1("Day Mismatch");

	/*if (mMYINFO->mUseAvatar.aStellarCoreIndex < MAX_AVATAR_STELLAR_NUM || mMYINFO->mUseAvatar.aStellarCoreIndex > MAX_AVATAR_STELLAR_NUM2)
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
	}*/
	return 1;
}

BOOL DREWARD_UI::LBUTTONUP(int mX, int mY)
{
	return FALSE;
}

BOOL DREWARD_UI::RBUTTONDOWN(int mX, int mY)
{
	return 0;
}

BOOL DREWARD_UI::RBUTTONUP(int mX, int mY)
{
	return 0;
}

BOOL DREWARD_UI::KEYBOARD(void)
{
	return 0;
}

void DREWARD_UI::Draw(int mX, int mY)
{
	ITEM_INFO* v6;
	int i;
	int sX, sY;
	char tempString[100];

	if (mActive)
	{
		uX = GIMAGE2D::GetPngXScreen(&my.mPNG_UI[PNG_UI::UI_DREWARD]);
		uY = GIMAGE2D::GetPngYScreen(&my.mPNG_UI[PNG_UI::UI_DREWARD]);
		if (GIMAGE2D::MyCheckIn(&my.mPNG_UI[PNG_UI::UI_DREWARD], uX, uY, mX, mY))
			mPOINTER->Set(0);
		GIMAGE2D::DisplayPNG(&my.mPNG_UI[PNG_UI::UI_DREWARD], uX, uY);

		if (mRewardDay < 7)
		{
			sprintf(tempString, "Next Claim Position : Day %d", mRewardDay + 1);
			mUTIL->DrawFont2D(tempString, uX - mUTIL->ReturnStringLength(tempString) + 210, uY + 75, 3);
		}

		for (i = 0; i < 7; i++)
		{
			sX = uX + 115 * (i % 3) + 67;
			sY = uY + 95 * (i / 3) + 118;
			if (i == 6)
				sX += 115;

			v6 = mITEM->Search(mRewardItem[i]);
			if (v6)
			{
				sprintf(tempString, "Day %d", i + 1);
				mUTIL->DrawFont2D(tempString, sX - mUTIL->ReturnStringLength(tempString) + 45, sY + 55, 3);
				Img2::Display(v6->iDataNumber2D - 1, sX, sY);

				if (mRewardDay >= 0 && i == mRewardDay)
					GIMAGE2D::Display(&mGDATA->mUI_MAIN[2792], sX, sY);
				if (mRewardDay >= 0 && i < mRewardDay)
				{
					GIMAGE2D::Display(&mGDATA->mUI_MAIN[2627], sX, sY);
					GIMAGE2D::Display(&mGDATA->mUI_MAIN[1343], sX, sY);
				}
			}
		}
	}
}

BOOL DREWARD_UI::DrawForRollover(int mX, int mY)
{
	int i;

	if (!mActive)
		return 0;
	uX = GIMAGE2D::GetPngXScreen(&my.mPNG_UI[PNG_UI::UI_DREWARD]);
	uY = GIMAGE2D::GetPngYScreen(&my.mPNG_UI[PNG_UI::UI_DREWARD]);

	for (i = 0; i < 7; i++)
	{
		if (i < 6)
		{
			if (mX > uX + 115 * (i % 3) + 67
				&& mX < uX + 115 * (i % 3) + 122
				&& mY > uY + 95 * (i / 3) + 118
				&& mY < uY + 95 * (i / 3) + 173
				)
			{
				mINVENUI->IsFindItem(mX, mY, mRewardItem[i], 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
				return 1;
			}
		}
		else
		{
			if (mX > uX + (115 * (i % 3) + 67) + 115
				&& mX < uX + (115 * (i % 3) + 122) + 115
				&& mY > uY + 95 * (i / 3) + 118
				&& mY < uY + 95 * (i / 3) + 173
				)
			{
				mINVENUI->IsFindItem(mX, mY, mRewardItem[i], 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
				return 1;
			}
		}
	}

	return 0;
}

#pragma endregion DREWARD_UI
