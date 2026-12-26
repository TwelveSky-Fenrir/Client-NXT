#pragma once

class ZONEMAININFO
{
public:
	int mZoneLevelInfo[MAX_ZONE_NUMBER_NUM][2];
	int mZoneTribeInfo[MAX_ZONE_NUMBER_NUM][2];

	BOOL Init( void );
	void Free( void );
	void GetZoneBoxInfo( int tZoneNumber, float tCoord[4] );
	int ReturnMinZoneLevelInfo( int tZoneNumber );
	int ReturnMaxZoneLevelInfo( int tZoneNumber );
	int ReturnZoneTribeInfo1( int tZoneNumber );
	int ReturnZoneTribeInfo2( int tZoneNumber );
	BOOL CheckPossibleJumpRun( void );
	int ReturnLevelBattlerZoneNumber( int tBattleSort, int tBattleIndex );
	BOOL CheckLevelBattleZoneNumber( int tZoneNumber );
	int CheckLevelBattleZoneNumber2( void );
	void GetLevelBattlerZoneNumber( int *a2, int *a3 );
	BOOL CheckPossibleEnterLevelBattlerZoneNumber( int tZoneNumber );
	int ReturnLevelBattlerZoneNumber1( void );
	int ReturnZone175TypeZoneNumber( int tTribe, int tTypeIndex );
	BOOL CheckZone175TypeZoneNumber( int tZoneNumber );
	BOOL CheckZone175TypeZoneNumber2( void );
	int Return267TypeZoneNumber( int tIndex );
	BOOL Check267TypeZoneNumber( int tZoneNumber );
	int Check267TypeZoneNumber2( void );
	int Return241TypeZoneNumber( int tZoneNumber );
	int CheckPossibleEnterHoisundoName( int tZoneNumber );
	int CheckPossibleEnterHoisundoZoneNumber( int tZoneNumber );
	BOOL CheckZone297TypeZoneNumber( void );
	BOOL CheckFourGuildTypeZoneNumber( void );
	BOOL CheckSungWallTypeZoneNumber( void );
	int ReturnLevelBattlerZoneNumber2( void );
	BOOL CheckPossible234( int tZoneNumber );
};

