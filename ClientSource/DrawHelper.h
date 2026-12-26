#pragma once


class TRIBE_GENDER_ST
{
public:
    int aPreviousTribe;
    int aTribe;
    int aGender;
    void Set( OBJECT_FOR_AVATAR* avt );
    BOOL IsValid();
};

class GMOTION;
class DrawAvatarHelper
{
public:
	void* mDATA;
	OBJECT_FOR_AVATAR* avt;
	TRIBE_GENDER_ST tg;
	DrawAvatarHelper( void );
	DrawAvatarHelper( void* avatar_object );
	void DrawHead( int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort );
	void DrawFace( int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort );
	void DrawBody( int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort, ITEM_INFO* body );
	void DrawCostume( int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort );
	void DrawFoot( int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort, ITEM_INFO* foot );
	void DrawWeapon( int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort, ITEM_INFO* weapon );
	void DrawPet( int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort );
	void DrawMount( int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort );
	void DrawHalo( int tDrawSort, BOOL tLoadSort );
	void DrawRebirth( int tDrawSort, BOOL tLoadSort );
	void DrawItemSetEffect( int tDrawSort, BOOL tLoadSort );
	void DrawAll( int tDrawSort, BOOL tLoadSort );
};

