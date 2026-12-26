#pragma once

class ZONENPCINFO
{
public:
	ZONENPCINFODATA mDATA[MAX_ZONE_NUMBER_NUM];
	BOOL Init();
	void Free();
	int ReturnZoneNumber(int a2);
	int ReturnZoneCoord(int a2);
	int ReturnZoneCoord2(int a2);
};

