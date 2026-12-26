#pragma once


class GAMEOPTION
{
public:
	int mParticleEffect;
	int mVisualArea;
	int mShadow;
	int bb;
	int mDisplayName;
	int mDisplayStat;
	int mSkillEffect;
	int mWarMode;
	int c;
	int mBrightness;
	int mSoundOption[3];
	int mQSlotStyle;
	int mMetureMode;
	int mWhisperAccept;
	int mDuelAccept;
	int mTradeAccept;
	int mFriendAccept;
	int mTSAccept;
	int mPartyAccpet;
	int mGuildAccept;
	int mWarAccept;
	int pad;
	int mStellarEffect;

	void InitValue( void );
	BOOL Init( void );
	void Free( void );
	BOOL Load( void );
	void Save( void );
};
