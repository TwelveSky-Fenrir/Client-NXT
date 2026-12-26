#include "H01_Platform.h"

#include "function.h"

PET::PET( void )
{
}

BOOL PET::Init( void )
{
	mMaxRangeValue[0] = 40000000;
	mMaxRangeValue[1] = 80000000;
	mMaxRangeValue[2] = 160000000;
	mMaxRangeValue[3] = 320000000;
	mMaxRangeValue[4] = 80000000;
	mMaxRangeValue[5] = 160000000;
	mMaxRangeValue[6] = 320000000;
	mMaxRangeValue[7] = 640000000;
	return 1;
}

void PET::Free( void )
{
}

/*float PET::ReturnGrowStep(int pIndex, int pGrowUpValue)
{
    float v4;
    int v5;

    if ( pGrowUpValue < 1 )
        return 0.0f;
    if ( pIndex <= 1005 )
    {
        if ( pIndex < 1002 )
        {
            switch ( pIndex )
            {
                case 541:
                case 542:
                case 547:
                case 560:
                    break;
                case 543:
                case 544:
                case 548:
                case 561:
                    goto LABEL_24;
                case 545:
                case 549:
                case 562:
                    goto LABEL_25;
                case 546:
                case 550:
                    goto LABEL_26;
                default:
                    return 0.0f;
            }
        }
        v5 = 0;
        goto LABEL_28;
    }
    if ( pIndex > 2144 )
    {
        if ( pIndex > 17057 )
        {
            if ( pIndex == 86819 )
                goto LABEL_24;
            if ( pIndex != 86820 )
                return 0.0f;
        }
        else
        {
            if ( pIndex >= 17055 || pIndex == 2160 )
                goto LABEL_26;
            if ( pIndex == 17052 )
                goto LABEL_24;
            if ( pIndex != 17053 )
                return 0.0f;
        }
LABEL_25:
        v5 = 2;
        goto LABEL_28;
    }
    if ( pIndex == 2144 )
        goto LABEL_26;
    if ( pIndex <= 1312 )
    {
        if ( pIndex < 1310 )
        {
            switch ( pIndex )
            {
                case 1006:
                case 1007:
                case 1008:
                case 1009:
                case 1010:
                case 1011:
                    goto LABEL_24;
                case 1012:
                case 1013:
                    goto LABEL_25;
                default:
                    return 0.0f;
            }
        }
        goto LABEL_26;
    }
    if ( pIndex == 1452 )
    {
LABEL_24:
        v5 = 1;
        goto LABEL_28;
    }
    if ( pIndex != 2133 )
        return 0.0f;
LABEL_26:
    v5 = 3;
LABEL_28:
    if ( pGrowUpValue >= mMaxRangeValue[v5] )
        return 4.0f;
    v4 = pGrowUpValue * 100.0f / mMaxRangeValue[v5];
    if ( v4 < 25.0f )
        return 0.0f;
    if ( v4 < 50.0f )
        return 1.0f;
    if ( v4 < 75.0f )
        return 2.0f;
    if ( v4 >= 100.0f )
        return 4.0f;
    return 3.0f;
}*/

float PET::ReturnGrowStep( int pIndex, int pGrowUpValue )
{
	int tMaxRangeValueIndex, tMaxRangeValueIndex2;
	float tDegree;

	if ( pGrowUpValue < 1 )
		return 0.0f;

	switch ( pIndex )
	{
	case 541:
	case 542:
	case 547:
	case 560:
	case 1002:
	case 2140:
	case 1003:
	case 1004:
	case 1005:
	#ifdef GIFT_EVENT
	case 8202:
	case 8203:
	case 8204:
	case 8205:
	#endif
		tMaxRangeValueIndex = 0;
		tMaxRangeValueIndex2 = 4;
		break;
	case 543:
	case 544:
	case 548:
	case 561:
	case 1006:
	case 1007:
	case 1008:
	case 1009:
	case 1010:
	case 1011:
	case 1452:
 	case 17052:
	case 86819:
	#ifdef GIFT_EVENT
	case 8206:
	case 8207:
	case 8208:
	case 8209:
	case 8210:
	case 8211:
	#endif
		tMaxRangeValueIndex = 1;
		tMaxRangeValueIndex2 = 5;
		break;
	case 545:
	case 549:
	case 562:
	case 1012:
	case 1013:
	case 1014:
	case 1015:
 	case 17053:
	case 86820:
	#ifdef GIFT_EVENT
	case 8212:
	case 8213:
	case 8214:
	case 8215:
	#endif
		tMaxRangeValueIndex = 2;
		tMaxRangeValueIndex2 = 6;
		break;
	case 546:
	case 550:
	case 1016:
	case 1310:
	case 1311:
	case 1312:
	case 2133:
	case 2144:
	case 2160:
	case 17055:
	case 17056:
	case 17057:
	#ifdef GIFT_EVENT
	case 8216:
	#endif
		tMaxRangeValueIndex = 3;
		tMaxRangeValueIndex2 = 7;
		break;
	default: return 0.0f;
	}
	if ( pGrowUpValue >= mMaxRangeValue[tMaxRangeValueIndex2] )
		return 5.0f;//100.00+
	if ( pGrowUpValue >= mMaxRangeValue[tMaxRangeValueIndex] )
		return 4.0f;//100.00+
	tDegree = pGrowUpValue * 100.0f / mMaxRangeValue[tMaxRangeValueIndex];
	if ( tDegree < 25.0f )//0.00-24.99
		return 0.0f;
	if ( tDegree < 50.0f )//25.00-49.99
		return 1.0f;
	if ( tDegree < 75.0f )//50.00-74.99
		return 2.0f;
	return 3.0f;//75.00+
}

float PET::ReturnGrowPercent( int pIndex, int pGrowUpValue )
{
	int tMaxRangeValueIndex;

	if ( pGrowUpValue < 1 )
		return 0.0f;

	switch ( pIndex )
	{
	case 541:
	case 542:
	case 547:
	case 560:
	case 1002:
	case 2140:
	case 1003:
	case 1004:
	case 1005:
	#ifdef GIFT_EVENT
	case 8202:
	case 8203:
	case 8204:
	case 8205:
	#endif
		tMaxRangeValueIndex = 0;
		break;
	case 543:
	case 544:
	case 548:
	case 561:
	case 1006:
	case 1007:
	case 1008:
	case 1009:
	case 1010:
	case 1011:
	case 1452:
 	case 17052:
	case 86819:
	#ifdef GIFT_EVENT
	case 8206:
	case 8207:
	case 8208:
	case 8209:
	case 8210:
	case 8211:
	#endif
		tMaxRangeValueIndex = 1;
		break;
	case 545:
	case 549:
	case 562:
	case 1012:
	case 1013:
	case 1014:
	case 1015:
 	case 17053:
	case 86820:
	#ifdef GIFT_EVENT
	case 8212:
	case 8213:
	case 8214:
	case 8215:
	#endif
		tMaxRangeValueIndex = 2;
		break;
	case 546:
	case 550:
	case 1016:
	case 1310:
	case 1311:
	case 1312:
	case 2133:
	case 2144:
	case 2160:
	case 2168:
	case 17055:
	case 17056:
	case 17057:
	#ifdef GIFT_EVENT
	case 8216:
	#endif
		tMaxRangeValueIndex = 3;
		break;
	default: return 0.0f;
	}
	return float( pGrowUpValue / ( mMaxRangeValue[tMaxRangeValueIndex] / 100000 ) ) / 1000.0f;
}

float PET::ReturnAttackPower( int pIndex, int pGrowUpValue, int pActivityValue )
{
	int tMaxRangeValueIndex;

	switch ( pIndex )
	{
	case 541:
	case 560:
	case 1002:
	case 2140:
	#ifdef GIFT_EVENT
	case 8202:
	#endif
		tMaxRangeValueIndex = 0;
		break;
	case 543:
	case 544:
	case 548:
	case 561:
	case 1006:
	case 1007:
	case 1008:
	case 1452:
 	case 17052:
	case 86819:
	#ifdef GIFT_EVENT
	case 8206:
	case 8207:
	case 8208:
	#endif
		tMaxRangeValueIndex = 1;
		break;
	case 545:
	case 549:
	case 562:
	case 1012:
	case 1013:
	case 1014:
 	case 17053:
	case 86820:
	#ifdef GIFT_EVENT
	case 8212:
	case 8213:
	case 8214:
	#endif
		tMaxRangeValueIndex = 2;
		break;
	case 546:
	case 550:
	case 1016:
	case 1310:
	case 1311:
	case 1312:
	case 2133:
	case 2144:
	case 2160:
	case 17055:
	case 17056:
	case 17057:
	#ifdef GIFT_EVENT
	case 8216:
	#endif
		tMaxRangeValueIndex = 3;
		break;
	default: return 0.0f;
	}
	if ( pGrowUpValue < 1 || pActivityValue < 1 )
		return 0.0f;
	if ( pIndex != 1312 && pIndex != 17057 && pIndex != 2133 && pIndex != 2144 && pIndex != 2160 )
	{
		if ( pGrowUpValue < mMaxRangeValue[tMaxRangeValueIndex] )
		{
			return ( ( (float) pGrowUpValue * 1000.0f ) / (float) mMaxRangeValue[tMaxRangeValueIndex] );
		}
		return 1100.0f;
	}
	else if ( pGrowUpValue < mMaxRangeValue[tMaxRangeValueIndex] )
	{
		return ( ( (float) pGrowUpValue * 2000.0f ) / (float) mMaxRangeValue[tMaxRangeValueIndex] );
	}
	return 2200.0f;
}

float PET::ReturnDefensePower( int pIndex, int pGrowUpValue, int pActivityValue )
{
	int tMaxRangeValueIndex;

	switch ( pIndex )
	{
	case 542:
	case 547:
	case 1003:
	#ifdef GIFT_EVENT
	case 8203:
	#endif
		tMaxRangeValueIndex = 0;
		break;
	case 543:
	case 548:
	case 561:
	case 1006:
	case 1009:
	case 1010:
	case 1452:
 	case 17052:
	case 86819:
	#ifdef GIFT_EVENT
	case 8206:
	case 8209:
	case 8210:
	#endif
		tMaxRangeValueIndex = 1;
		break;
	case 545:
	case 549:
	case 562:
	case 1012:
	case 1013:
	case 1015:
 	case 17053:
	case 86820:
	#ifdef GIFT_EVENT
	case 8212:
	case 8213:
	case 8215:
	#endif
		tMaxRangeValueIndex = 2;
		break;
	case 546:
	case 550:
	case 1016:
	case 1310:
	case 1311:
	case 1312:
	case 2133:
	case 2144:
	case 2160:
	case 17055:
	case 17056:
	case 17057:
	#ifdef GIFT_EVENT
	case 8216:
	#endif
		tMaxRangeValueIndex = 3;
		break;
	default: return 0.0f;
	}
	if ( pIndex != 1311 && pIndex != 17056 )
	{
		if ( pGrowUpValue < mMaxRangeValue[tMaxRangeValueIndex] )
		{
			return ( ( (float) pGrowUpValue * 2000.0f ) / (float) mMaxRangeValue[tMaxRangeValueIndex] );
		}
		return 2200.0f;		
	}
	else if ( pGrowUpValue < mMaxRangeValue[tMaxRangeValueIndex] )
	{
		return ( ( (float) pGrowUpValue * 4000.0f ) / (float) mMaxRangeValue[tMaxRangeValueIndex] );
	}
	return 4400.0f;
}

float PET::ReturnAmuletLifeValue( int pIndex )
{
	ITEM_INFO* v3;

	v3 = mITEM->Search( pIndex );
	if ( !v3 )
		return 0.0f;
	if ( v3->iSort != 28 )
		return 0.0f;

	switch ( pIndex )
	{
	case 2151: return 4000.0f;
	case 2152: return 4000.0f;//return 3500.0f;
	case 2153: return 4000.0f;//return 3000.0f;
	case 2154: return 4000.0f;//return 3500.0f;
	case 2174: return 3800.0f;
	case 2175: return 3600.0f;
	case 2176: return 3400.0f;
	case 2177: return 3200.0f;
	case 2178: return 3400.0f;
	case 2179: return 3300.0f;
	case 2180: return 3200.0f;
	case 2181: return 3100.0f;
	case 2182: return 3000.0f;
	case 2183: return 3000.0f;
	case 2184: return 3000.0f;
	case 2185: return 3000.0f;
	case 2186: return 3400.0f;
	case 2187: return 3300.0f;
	case 2188: return 3200.0f;
	case 2189: return 3100.0f;
	case 2195: return 4000.0f;//return 4000.0f;
	case 2196: return 3800.0f;
	case 2197: return 3600.0f;
	case 2198: return 3000.0f;
	case 2199: return 3000.0f;
	case 2200: return 3000.0f;
	case 2201: return 3500.0f;
	case 2202: return 3400.0f;
	case 2203: return 3300.0f;
	case 2204: return 3500.0f;
	case 2205: return 3400.0f;
	case 2206: return 3300.0f;
	case 2253: return 2000.0f;
	case 2254: return 4000.0f;//return 4000.0f;
	case 2261: return 2000.0f;
	case 2262: return 4000.0f;//return 4000.0f;
	/*case 2300: return 2000.0f;*/
	case 2301: return 4000.0f;
	case 2302: return 4000.0f;//return 3500.0f;
	case 2410: return 4000.0f;
	case 2411: return 3800.0f;
	case 2412: return 3600.0f;
	case 2413: return 3000.0f;
	case 2414: return 3000.0f;
	case 2415: return 3000.0f;
	case 2416: return 3500.0f;
	case 2417: return 3400.0f;
	case 2418: return 3300.0f;
	case 2419: return 3500.0f;
	case 2420: return 3400.0f;
	case 2421: return 3300.0f;

	#ifdef GIFT_EVENT
	case 8290: return 550.0f;
	#endif
	case 76000: return 3000.0f;
	case 76001: return 3000.0f;
	case 76002: return 3000.0f;
	case 76003: return 3000.0f;
	case 76004: return 3000.0f;
	case 76005: return 3000.0f;
	case 76006: return 3000.0f;
	case 76007: return 3000.0f;

	default: return 0.0f;
	}
}

float PET::ReturnAmuletManaValue( int pIndex )
{
	ITEM_INFO* v3;

	v3 = mITEM->Search( pIndex );
	if ( !v3 )
		return 0.0f;
	if ( v3->iSort != 28 )
		return 0.0f;

	switch ( pIndex )
	{
	case 2151: return 4000.0f;//return 3500.0f;
	case 2152: return 4000.0f;
	case 2153: return 4000.0f;//return 3500.0f;
	case 2154: return 4000.0f;//return 3000.0f;
	case 2174: return 3400.0f;
	case 2175: return 3300.0f;
	case 2176: return 3200.0f;
	case 2177: return 3100.0f;
	case 2178: return 3800.0f;
	case 2179: return 3600.0f;
	case 2180: return 3400.0f;
	case 2181: return 3200.0f;
	case 2182: return 3400.0f;
	case 2183: return 3300.0f;
	case 2184: return 3200.0f;
	case 2185: return 3100.0f;
	case 2186: return 3000.0f;
	case 2187: return 3000.0f;
	case 2188: return 3000.0f;
	case 2189: return 3000.0f;
	case 2195: return 4000.0f;//return 3500.0f;
	case 2196: return 3400.0f;
	case 2197: return 3300.0f;
	case 2198: return 3500.0f;
	case 2199: return 3400.0f;
	case 2200: return 3300.0f;
	case 2201: return 4000.0f;
	case 2202: return 3800.0f;
	case 2203: return 3600.0f;
	case 2204: return 3000.0f;
	case 2205: return 3000.0f;
	case 2206: return 3000.0f;
	case 2253: return 2000.0f;
	case 2254: return 4000.0f;
	case 2261: return 2000.0f;
	case 2262: return 4000.0f;
	/*case 2300: return 2000.0f;*/
	case 2301: return 4000.0f;
	case 2302: return 4000.0f;//return 3500.0f;
	case 2410: return 4000.0f;//return 3500.0f;
	case 2411: return 3400.0f;
	case 2412: return 3300.0f;
	case 2413: return 3500.0f;
	case 2414: return 3400.0f;
	case 2415: return 3300.0f;
	case 2416: return 4000.0f;
	case 2417: return 3800.0f;
	case 2418: return 3600.0f;
	case 2419: return 3000.0f;
	case 2420: return 3000.0f;
	case 2421: return 3000.0f;

	#ifdef GIFT_EVENT
	case 8290: return 500.0f;
	#endif
	case 76000: return 3000.0f;
	case 76001: return 3000.0f;
	case 76002: return 3000.0f;
	case 76003: return 3000.0f;
	case 76004: return 3000.0f;
	case 76005: return 3000.0f;
	case 76006: return 3000.0f;
	case 76007: return 3000.0f;

	default: return 0.0f;
	}
}

float PET::ReturnAmuletAttackValue( int pIndex )
{
	ITEM_INFO* v3;

	v3 = mITEM->Search( pIndex );
	if ( !v3 )
		return 0.0f;
	if ( v3->iSort != 28 )
		return 0.0f;

	#ifdef GIFT_EVENT
	if( pIndex == 8290 )
	{
		return 275.0f;
	}
	#endif
	switch (pIndex)
	{
	case 76000: return 3000.0f;
	case 76001: return 3000.0f;
	case 76002: return 3000.0f;
	case 76003: return 3000.0f;
	case 76004: return 3000.0f;
	case 76005: return 3000.0f;
	case 76006: return 3000.0f;
	case 76007: return 3000.0f;
	}
	return 0.0f;
}

float PET::ReturnAmuletDefenseValue( int pIndex )
{
	ITEM_INFO* v3;

	v3 = mITEM->Search( pIndex );
	if ( !v3 )
		return 0.0f;
	if ( v3->iSort != 28 )
		return 0.0f;
	
	#ifdef GIFT_EVENT
	if( pIndex == 8290 )
	{
		return 550.0f;
	}
	#endif
	switch (pIndex)
	{
	case 76000: return 3000.0f;
	case 76001: return 3000.0f;
	case 76002: return 3000.0f;
	case 76003: return 3000.0f;
	case 76004: return 3000.0f;
	case 76005: return 3000.0f;
	case 76006: return 3000.0f;
	case 76007: return 3000.0f;
	}
	return 0.0f;
}

float PET::ReturnAmuletLifeValue2( int pIndex )
{
	ITEM_INFO* v3;

	v3 = mITEM->Search( pIndex );
	if ( !v3 )
		return 0.0f;
	if ( v3->iSort != 31 && v3->iSort != 32 && v3->iSort != 33 )
		return 0.0f;
	switch ( pIndex )
	{
	case 1838: return 8000.0f;
	case 1840: return 8000.0f;
	case 1841: return 8000.0f;
	case 1842: return 8000.0f;
	case 1887: return 8000.0f;
	case 1889: return 8000.0f;
	case 17202: return 8000.0f;
	case 17203: return 8000.0f;
	case 17204: return 8000.0f;
	case 17335:
	case 17337:
	case 17338:
	case 17340:
	case 17341:
	case 17342:
	case 17343:
	case 17345:
	case 17346:
		return 10000.0f;
	default: return 0.0f;
	}
}

float PET::ReturnAmuletManaValue2( int pIndex )
{
	ITEM_INFO* v3;

	v3 = mITEM->Search( pIndex );
	if ( !v3 )
		return 0.0f;
	if ( v3->iSort != 31 && v3->iSort != 32 && v3->iSort != 33 )
		return 0.0f;
	switch (pIndex)
	{
	case 1839: return 8000.0f;
	case 1840: return 8000.0f;
	case 1841: return 8000.0f;
	case 1842: return 8000.0f;
	case 1889: return 8000.0f;
	case 1890: return 8000.0f;
	case 17204: return 8000.0f;
	case 17336:
	case 17339:
	case 17340:
	case 17341:
	case 17342:
	case 17345:
	case 17346:
		return 10000.0f;
	default: return 0.0f;
	}
}

float PET::ReturnAmuletGrowthValue( int pType, int pSort, int pIndex, int pValue )
{
	float result;
	int v7;

	v7 = mUTIL->ReturnItemSort( pIndex );
	if ( v7 != 5 && v7 != 6 && v7 != 10 )
		return 0.0f;
	switch ( pType )
	{
	case 1:
		if ( pSort == 1 )
		{
			switch ( ReturnISValue( pValue ) )
			{
			case 1:
				return 1.0f;
			case 2:
				return 2.0f;
			case 3:
				return 3.0f;
			}
			return 0.0f;
		}
		return 0.0f;
	case 2:
		if ( pSort != 2 )
			return 0.0f;
		switch ( ReturnIUValue( pValue ) )
		{
		case 11:
			result = 1.0f;
			break;
		case 12:
			result = 2.0f;
			break;
		case 13:
			result = 3.0f;
			break;
		default:
			result = 0.0f;
			break;
		}
		break;
	case 3:
		if ( pSort != 3 )
			return 0.0f;
		switch ( ReturnIMValue( pValue ) )
		{
		case 21:
			result = 1.0f;
			break;
		case 22:
			result = 2.0f;
			break;
		case 23:
			result = 3.0f;
			break;
		default:
			result = 0.0f;
			break;
		}
		break;
	case 4:
		if ( pSort != 3 )
			return 0.0f;
		switch ( ReturnIZValue( pValue ) )
		{
		case 31:
			result = 2.0f;
			break;
		case 32:
			result = 4.0f;
			break;
		case 33:
			result = 6.0f;
			break;
		default:
			result = 0.0f;
			break;
		}
		break;
	default: 
		return 0.0f;
	}
	return result;
}

int PET::ReturnAmuletISValue( int pIndex, int pValue, int pType )
{
	int result;
	ITEM_INFO* v5;
	int v6;
	int v7;

	if ( pIndex == -1 || !pIndex )
		return 0;
	if ( !pValue )
		return 0;
	v5 = mITEM->Search( pIndex );
	if ( !v5 )
		return 0;
	if ( v5->iSort != 28 )
		return 0;
	if ( v5->iIndex == 2253 || v5->iIndex == 2254 )
		return 0;
	if ( v5->iIndex == 2261 || v5->iIndex == 2262 || v5->iIndex == 2300 || v5->iIndex == 2301 )
		return 0;
	v6 = ReturnISValue( pValue );
	if (v6 < 10)
		return 0;
	v7 = v6 % 10;
	if ( v6 / 10 != pType )
		return 0;
	switch ( pType )
	{
	case 1:
		switch ( v7 )
		{
		case 0:
			result = 30;
			break;
		case 1:
			result = 60;
			break;
		case 2:
			result = 90;
			break;
		case 3:
			result = 120;
			break;
		case 4:
			result = 150;
			break;
		case 5:
			result = 180;
			break;
		case 6:
			result = 210;
			break;
		case 7:
			result = 240;
			break;
		case 8:
			result = 270;
			break;
		case 9:
			result = 300;
			break;
		default:
			result = 0;
			break;
		}
		break;
	case 2:
		switch ( v7 )
		{
		case 0:
			result = 200;
			break;
		case 1:
			result = 400;
			break;
		case 2:
			result = 600;
			break;
		case 3:
			result = 800;
			break;
		case 4:
			result = 1000;
			break;
		case 5:
			result = 1200;
			break;
		case 6:
			result = 1400;
			break;
		case 7:
			result = 1600;
			break;
		case 8:
			result = 1800;
			break;
		case 9:
			result = 2000;
			break;
		default:
			result = 0;
			break;
		}
		break;
	case 3:
		switch ( v7 )
		{
		case 0:
			result = 20;
			break;
		case 1:
			result = 40;
			break;
		case 2:
			result = 60;
			break;
		case 3:
			result = 80;
			break;
		case 4:
			result = 100;
			break;
		case 5:
			result = 120;
			break;
		case 6:
			result = 140;
			break;
		case 7:
			result = 160;
			break;
		case 8:
			result = 180;
			break;
		case 9:
			result = 200;
			break;
		default:
			result = 0;
			break;
		}
		break;
	case 4:
		switch ( v7 )
		{
		case 0:
			result = 250;
			break;
		case 1:
			result = 500;
			break;
		case 2:
			result = 750;
			break;
		case 3:
			result = 1000;
			break;
		case 4:
			result = 1250;
			break;
		case 5:
			result = 1500;
			break;
		case 6:
			result = 1750;
			break;
		case 7:
			result = 2000;
			break;
		case 8:
			result = 2250;
			break;
		case 9:
			result = 2500;
			break;
		default:
			result = 0;
			break;
		}
		break;
	case 5:
		switch ( v7 )
		{
		case 0:
			result = 100;
			break;
		case 1:
			result = 200;
			break;
		case 2:
			result = 300;
			break;
		case 3:
			result = 400;
			break;
		case 4:
			result = 500;
			break;
		case 5:
			result = 600;
			break;
		case 6:
			result = 700;
			break;
		case 7:
			result = 800;
			break;
		case 8:
			result = 900;
			break;
		case 9:
			result = 1000;
			break;
		default:
			result = 0;
			break;
		}
		break;
	case 6:
		switch ( v7 )
		{
		case 0:
			result = 100;
			break;
		case 1:
			result = 200;
			break;
		case 2:
			result = 300;
			break;
		case 3:
			result = 400;
			break;
		case 4:
			result = 500;
			break;
		case 5:
			result = 600;
			break;
		case 6:
			result = 700;
			break;
		case 7:
			result = 800;
			break;
		case 8:
			result = 900;
			break;
		case 9:
			result = 1000;
			break;
		default:
			result = 0;
			break;
		}
		break;
	default:
		result = 0;
		break;
	}
	return result;
}

int PET::ReturnAmuletIUValue( int pIndex, int pValue, int pType )
{
	ITEM_INFO* v5;
	int v6;

	if ( pIndex == -1 || !pIndex )
		return 0;
	if ( !pValue )
		return 0;
	v5 = mITEM->Search( pIndex );
	if ( !v5 )
		return 0;
	if ( v5->iSort != 28 )
		return 0;
	if ( v5->iIndex == 2253 || v5->iIndex == 2254 )
		return 0;
	if ( v5->iIndex == 2261 || v5->iIndex == 2262 || v5->iIndex == 2300 || v5->iIndex == 2301 )
		return 0;
	v6 = ReturnIUValue( pValue );
	if ( v6 < 10 )
		return 0;
	if ( v6 / 10 == pType )
		return v6 % 10;
	return 0;
}

float PET::ReturnAmuletIMValue( int pIndex, int pValue, int pType )
{
	float result;
	ITEM_INFO* v5;
	int v6;
	int v7;

	if ( pIndex == -1 || !pIndex )
		return 0.0f;
	if ( !pValue )
		return 0.0f;
	v5 = mITEM->Search( pIndex );
	if ( !v5 )
		return 0.0f;
	if ( v5->iSort != 28 )
		return 0.0f;
	if ( v5->iIndex == 2253 || v5->iIndex == 2254 )
		return 0.0f;
	if ( v5->iIndex == 2261 || v5->iIndex == 2262 || v5->iIndex == 2300 || v5->iIndex == 2301 )
		return 0.0f;
	v6 = ReturnIMValue( pValue );
	if ( v6 < 10 )
		return 0.0f;
	v7 = v6 % 10;
	if ( v6 / 10 != pType )
		return 0.0f;
	switch (pType)
	{
	case 1:
		switch ( v7 )
		{
		case 0:
			result = 30.0f;
			break;
		case 1:
			result = 60.0f;
			break;
		case 2:
			result = 90.0f;
			break;
		case 3:
			result = 120.0f;
			break;
		case 4:
			result = 150.0f;
			break;
		case 5:
			result = 180.0f;
			break;
		case 6:
			result = 210.0f;
			break;
		case 7:
			result = 240.0f;
			break;
		case 8:
			result = 270.0f;
			break;
		case 9:
			result = 300.0f;
			break;
		default:
			result = 0.0f;
			break;
		}
		break;
	case 2:
		switch ( v7 )
		{
		case 0:
			result = 200.0f;
			break;
		case 1:
			result = 400.0f;
			break;
		case 2:
			result = 600.0f;
			break;
		case 3:
			result = 800.0f;
			break;
		case 4:
			result = 1000.0f;
			break;
		case 5:
			result = 1200.0f;
			break;
		case 6:
			result = 1400.0f;
			break;
		case 7:
			result = 1600.0f;
			break;
		case 8:
			result = 1800.0f;
			break;
		case 9:
			result = 2000.0f;
			break;
		default:
			result = 0.0f;
			break;
		}
		break;
	case 3:
		switch ( v7 )
		{
		case 0:
			result = 100.0f;
			break;
		case 1:
			result = 200.0f;
			break;
		case 2:
			result = 300.0f;
			break;
		case 3:
			result = 400.0f;
			break;
		case 4:
			result = 500.0f;
			break;
		case 5:
			result = 600.0f;
			break;
		case 6:
			result = 700.0f;
			break;
		case 7:
			result = 800.0f;
			break;
		case 8:
			result = 900.0f;
			break;
		case 9:
			result = 1000.0f;
			break;
		default:
			result = 0.0f;
			break;
		}
		break;
	case 4:
		switch ( v7 )
		{
		case 0:
			result = 100.0f;
			break;
		case 1:
			result = 200.0f;
			break;
		case 2:
			result = 300.0f;
			break;
		case 3:
			result = 400.0f;
			break;
		case 4:
			result = 500.0f;
			break;
		case 5:
			result = 600.0f;
			break;
		case 6:
			result = 700.0f;
			break;
		case 7:
			result = 800.0f;
			break;
		case 8:
			result = 900.0f;
			break;
		case 9:
			result = 1000.0f;
			break;
		default:
			result = 0.0f;
			break;
		}
		break;
	case 5:
		switch ( v7 )
		{
		case 0:
			result = 0.3f;
			break;
		case 1:
			result = 0.3f;
			break;
		case 2:
			result = 0.9f;
			break;
		case 3:
			result = 1.2f;
			break;
		case 4:
			result = 1.5f;
			break;
		case 5:
			result = 1.8f;
			break;
		case 6:
			result = 2.1f;
			break;
		case 7:
			result = 2.4f;
			break;
		case 8:
			result = 2.7f;
			break;
		case 9:
			result = 3.0f;
			break;
		default:
			result = 0.0f;
			break;
		}
		break;
	default:
		result = 0.0f;
		break;
	}
	return result;
}

float PET::ReturnLifeValue( int pIndex, int pGrowUpValue )
{
	int tMaxRangeValueIndex;

	switch ( pIndex )
	{
	case 1004:
	#ifdef GIFT_EVENT
	case 8204:
	#endif
		tMaxRangeValueIndex = 0;
		break;
	case 544:
	case 1007:
	case 1009:
	case 1011:
	#ifdef GIFT_EVENT
	case 8207:
	case 8209:
	case 8211:
	#endif
		tMaxRangeValueIndex = 1;
		break;
	case 545:
	case 549:
	case 562:
	case 1012:
	case 1014:
	case 1015:
 	case 17053:
	case 86820:
	#ifdef GIFT_EVENT
	case 8212:
	case 8214:
	case 8215:
	#endif
		tMaxRangeValueIndex = 2;
		break;
	case 546:
	case 550:
	case 1016:
	case 1310:
	case 1311:
	case 1312:
	case 2133:
	case 2144:
	case 2160:
	case 17055:
	case 17056:
	case 17057:
	#ifdef GIFT_EVENT
	case 8216:
	#endif
		tMaxRangeValueIndex = 3;
		break;
	default: return 0.0f;
	}
	if ( pGrowUpValue < 1 )
		return 0.0f;
	if ( pIndex != 1310 && pIndex != 17055 )
	{
		if ( pGrowUpValue < mMaxRangeValue[tMaxRangeValueIndex] )
		{
			return ( ( (float) pGrowUpValue * 2000.0f ) / (float) mMaxRangeValue[tMaxRangeValueIndex] );
		}
		return 2200.0f;
	}
	else if ( pGrowUpValue < mMaxRangeValue[tMaxRangeValueIndex] )
	{
		return ( ( (float) pGrowUpValue * 4000.0f ) / (float) mMaxRangeValue[tMaxRangeValueIndex] );
	}
	return 4400.0f;
}

float PET::ReturnManaValue( int pIndex, int pGrowUpValue )
{
	int tMaxRangeValueIndex;

	switch ( pIndex )
	{
	case 1005:
	#ifdef GIFT_EVENT
	case 8205:
	#endif
		tMaxRangeValueIndex = 0;
		break;
	case 1008:
	case 1010:
	case 1011:
	#ifdef GIFT_EVENT
	case 8208:
	case 8210:
	case 8211:
	#endif
		tMaxRangeValueIndex = 1;
		break;
	case 1013:
	case 1014:
	case 1015:
	#ifdef GIFT_EVENT
	case 8213:
	case 8214:
	case 8215:
	#endif
		tMaxRangeValueIndex = 2;
		break;
	case 546:
	case 550:
	case 1016:
	case 1310:
	case 1311:
	case 1312:
	case 2133:
	case 2144:
	case 2160:
	case 17055:
	case 17056:
	case 17057:
	#ifdef GIFT_EVENT
	case 8216:
	#endif
		tMaxRangeValueIndex = 3;
		break;
	default: return 0.0f;
	}
	if ( pGrowUpValue < 1 )
		return 0.0f;
	if ( pIndex != 1310 && pIndex != 17055 )
	{
		if ( pGrowUpValue < mMaxRangeValue[tMaxRangeValueIndex] )
		{
			return ( ( (float) pGrowUpValue * 1800.0f ) / (float) mMaxRangeValue[tMaxRangeValueIndex] );
		}
		return 2000.0f;
	}
	else if ( pGrowUpValue < mMaxRangeValue[tMaxRangeValueIndex] )
	{
		return ( ( (float) pGrowUpValue * 3600.0f ) / (float) mMaxRangeValue[tMaxRangeValueIndex] );
	}
	return 4000.0f;
}

int PET::ReturnAttackPower2( int pIndex, int pGrowUpValue, int pActivityValue )
{
	int tMaxRangeValueIndex;

	switch ( pIndex )
	{
	case 1002:
	case 2140:
	case 1003:
	case 1004:
	case 1005:
	#ifdef GIFT_EVENT
	case 8202:
	case 8203:
	case 8204:
	case 8205:
	#endif
		tMaxRangeValueIndex = 0;
		break;
	case 1006:
	case 1007:
	case 1008:
	case 1009:
	case 1010:
	case 1011:
	case 17052:
	#ifdef GIFT_EVENT
	case 8206:
	case 8207:
	case 8208:
	case 8209:
	case 8210:
	case 8211:
	#endif
		tMaxRangeValueIndex = 1;
		break;
	case 1012:
	case 1013:
	case 1014:
	case 1015:
	case 17053:
	#ifdef GIFT_EVENT
	case 8212:
	case 8213:
	case 8214:
	case 8215:
	#endif
		tMaxRangeValueIndex = 2;
		break;
	case 1016:
	case 1310:
	case 1311:
	case 1312:
	case 2133:
	case 2144:
	case 2160:
	case 17055:
	case 17056:
	case 17057:
	#ifdef GIFT_EVENT
	case 8216:
	#endif
		tMaxRangeValueIndex = 3;
		break;
	default: return 0;
	}
	if ( pActivityValue < 1 )
		return 0;
	float tDegree = ( float( pGrowUpValue / ( mMaxRangeValue[tMaxRangeValueIndex] / 100000 ) ) / 1000.0f );
	if ( tDegree < 101.0f )
		return 0;
	if ( tDegree < 125.0f )
		return 50;
	if ( tDegree < 150.0f )
		return 100;
	if ( tDegree < 175.0f )
		return 150;
	if ( tDegree < 200.0f )
		return 200;
	return 250;
}

BOOL PET::CheckPetGrow( int pIndex, int pGrowUpValue )
{
	int v4 = 0;

	switch (pIndex)
	{
	case 1002:
	case 2140:
	case 1003:
	case 1004:
	case 1005:
	#ifdef GIFT_EVENT
	case 8202:
	case 8203:
	case 8204:
	case 8205:
	#endif
		v4 = 4;
		break;
	case 1006:
	case 1007:
	case 1008:
	case 1009:
	case 1010:
	case 1011:
	case 17052:
	#ifdef GIFT_EVENT
	case 8206:
	case 8207:
	case 8208:
	case 8209:
	case 8210:
	case 8211:
	#endif
		v4 = 5;
		break;
	case 1012:
	case 1013:
	case 1014:
	case 1015:
	case 17053:
	#ifdef GIFT_EVENT
	case 8212:
	case 8213:
	case 8214:
	case 8215:
	#endif
		v4 = 6;
		break;
	case 1016:
	case 1310:
	case 1311:
	case 1312:
	case 2133:
	case 2144:
	case 2160:
	case 17055:
	case 17056:
	case 17057:
		v4 = 7;
	#ifdef GIFT_EVENT
	case 8216:
	#endif
		break;
	default:
		return 1;
	}
	return pGrowUpValue < mMaxRangeValue[v4];
}

BOOL PET::CheckPetGrowItem( int pIndex, int pExp, float pGrowthRate, int *tPetGrowIndex )
{
    float v6;
    int v7;

	*tPetGrowIndex = 0;

//    if ( pIndex != 1002 && pIndex != 1003 && pIndex != 1004 && pIndex != 1005 && pIndex != 1006 && pIndex != 17052 && pIndex != 1007 && pIndex != 1008 && pIndex != 1009 && pIndex != 1010 && pIndex != 1011 && pIndex != 1012 && pIndex != 17053 && pIndex != 1013 && pIndex != 1014 && pIndex != 1015 && pIndex != 1016 && pIndex != 1310 && pIndex != 17055 && pIndex != 1311 && pIndex != 17056 && pIndex != 1312 && pIndex != 17057 && pIndex != 541 && pIndex != 542 && pIndex != 547 && pIndex != 560 && pIndex != 543 && pIndex != 544 && pIndex != 548 && pIndex != 561 && pIndex != 1452 && pIndex != 545 && pIndex != 546 && pIndex != 549 && pIndex != 562 && pIndex != 86819 && pIndex != 86820 && pIndex != 550 && pIndex != 2133 && pIndex != 2144 && pIndex != 2160 )
//        return 0;
//
	switch ( pIndex )
	{
	case 541:
	case 542:
	case 547:
	case 560:
		v7 = 0;
		v6 = 100.0f;
		break;
	case 1002:
	case 2140:
	case 1003:
	case 1004:
	case 1005:
	#ifdef GIFT_EVENT
	case 8202:
	case 8203:
	case 8204:
	case 8205:
	#endif
		v7 = 0;
		v6 = 200.0f;
		break;
	case 543:
	case 544:
	case 548:
	case 561:
	case 1452:
	case 86819:
		v7 = 1;
		v6 = 100.0f;
		break;
	case 1006:
	case 1007:
	case 1008:
	case 1009:
	case 1010:
	case 1011:
	case 17052:
	#ifdef GIFT_EVENT
	case 8206:
	case 8207:
	case 8208:
	case 8209:
	case 8210:
	case 8211:
	#endif
		v7 = 1;
		v6 = 200.0f;
		break;
	case 545:
	case 546:
	case 549:
	case 562:
		v7 = 2;
		v6 = 100.0f;
		break;
	case 1012:
	case 1013:
	case 1014:
	case 1015:
	case 17053:
	#ifdef GIFT_EVENT
	case 8212:
	case 8213:
	case 8214:
	case 8215:
	#endif
		v7 = 2;
		v6 = 200.0f;
		break;
	case 550:
		v7 = 3;
		v6 = 100.0f;
		break;
	case 1016:
	case 1310:
	case 1311:
	case 1312:
	case 2144:
	case 2160:
	case 17055:
	case 17056:
	case 17057:
	#ifdef GIFT_EVENT
	case 8216:
	#endif
		v7 = 3;
		v6 = 200.0f;
		break;
	default:
		return 0;
	}
	*tPetGrowIndex = v7;
	return v6 - pGrowthRate >= pExp * 100.0f / mMaxRangeValue[v7];

//    if ( pIndex <= 1005 )
//    {
//        if ( pIndex < 1002 )
//        {
//            switch ( pIndex )
//            {
//                case 541:
//                case 542:
//                case 547:
//                case 560:
//                    v7 = 0;
//                    v6 = 100.0f;
//                    goto LABEL_70;
//                case 543:
//                case 544:
//                case 548:
//                case 561:
//                    goto LABEL_62;
//                case 545:
//                case 546:
//                case 549:
//                case 562:
//                    goto LABEL_63;
//                case 550:
//                    v7 = 3;
//                    v6 = 100.0f;
//                    goto LABEL_70;
//                default:
//                    goto LABEL_69;
//            }
//        }
//        v7 = 0;
//        v6 = 200.0f;
//        goto LABEL_70;
//    }
//    if ( pIndex > 2144 )
//    {
//        if ( pIndex <= 17057 )
//        {
//            if ( pIndex < 17055 && pIndex != 2160 )
//            {
//                if ( pIndex == 17052 )
//                {
//LABEL_66:
//                    v7 = 1;
//                    v6 = 200.0f;
//                }
//                else
//                {
//LABEL_67:
//                    v7 = 2;
//                    v6 = 200.0f;
//                }
//                goto LABEL_70;
//            }
//            goto LABEL_68;
//        }
//        if ( pIndex != 86819 )
//        {
//LABEL_63:
//            v7 = 2;
//            v6 = 100.0f;
//            goto LABEL_70;
//        }
//LABEL_62:
//        v7 = 1;
//        v6 = 100.0f;
//LABEL_70:
//        *tPetGrowIndex = v7;
//        return v6 - pGrowthRate >= pExp * 100.0f / mMaxRangeValue[v7];
//    }
//    if ( pIndex == 2144 )
//    {
//LABEL_68:
//        v7 = 3;
//        v6 = 200.0f;
//        goto LABEL_70;
//    }
//    if ( pIndex > 1312 )
//    {
//        if ( pIndex != 1452 )
//            goto LABEL_68;
//        goto LABEL_62;
//    }
//    if ( pIndex >= 1310 )
//        goto LABEL_68;
//    switch ( pIndex )
//    {
//        case 1006:
//        case 1007:
//        case 1008:
//        case 1009:
//        case 1010:
//        case 1011:
//            goto LABEL_66;
//        case 1012:
//        case 1013:
//        case 1014:
//        case 1015:
//            goto LABEL_67;
//        case 1016:
//            goto LABEL_68;
//        default:
//LABEL_69:
//            result = 0;
//            break;
//    }
//    return result;
}
