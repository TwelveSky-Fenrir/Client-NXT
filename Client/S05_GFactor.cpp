#include "H01_Platform.h"

#include "../Server/Header/Protocol/MyAnimal.h"
#include "../Server/Header/Protocol/MyFactor.h"
MyFactor myFactor;

void FACTOR::Init( void )
{
	mANIMAL_SYSTEM.Init();
}

void FACTOR::Free( void )
{
}

void FACTOR::SetItemInfo()
{
	myFactor.SetAvatar(0, mMYINFO->mPresentZoneNumber, mMYINFO->mStatBalance, mMYINFO->mMaxPotionEventTribe, mMYINFO->mMaxPotionEventNum, mMYINFO->mMixSkillWaitingTime);
}

int FACTOR::GetWeaponClass( int aEquip[MAX_EQUIP_SLOT_NUM][MAX_EQUIP_VALUE_NUM] )
{
	EQUIP_INFO4 *a2 = (EQUIP_INFO4*)aEquip;

	int result;
	mEquip[EWEAPON] = mITEM->Search(a2->aEquipValue[EWEAPON][0]);
	if (!mEquip[EWEAPON])
		return 0;
	switch (mEquip[EWEAPON]->iSort)
	{
	case 13:
		result = 1;
		break;
	case 14:
		result = 2;
		break;
	case 15:
		result = 3;
		break;
	case 16:
		result = 1;
		break;
	case 17:
		result = 2;
		break;
	case 18:
		result = 3;
		break;
	case 19:
		result = 1;
		break;
	case 20:
		result = 2;
		break;
	case 21:
		result = 3;
		break;
	default:
		result = 0;
		break;
	}
	return result;
}

int FACTOR::GetWeaponClass2( int aEquip[MAX_EQUIP_SLOT_NUM][2] )
{
	EQUIP_INFO2 *a2 = (EQUIP_INFO2*)aEquip;
	int result;

	mEquip[EWEAPON] = mITEM->Search(a2->aEquipValue[EWEAPON][0]);
	if (!mEquip[EWEAPON])
		return 0;
	switch (mEquip[EWEAPON]->iSort)
	{
	case 13:
		result = 1;
		break;
	case 14:
		result = 2;
		break;
	case 15:
		result = 3;
		break;
	case 16:
		result = 1;
		break;
	case 17:
		result = 2;
		break;
	case 18:
		result = 3;
		break;
	case 19:
		result = 1;
		break;
	case 20:
		result = 2;
		break;
	case 21:
		result = 3;
		break;
	default:
		result = 0;
		break;
	}
	return result;
}

int FACTOR::GetWeaponClass3( void )
{
	int result; // eax

	mEquip[EWEAPON] = mITEM->Search( mMYINFO->mUseAvatar.aEquip[7][0] );
	if (!mEquip[EWEAPON])
		return 0;
	switch (mEquip[EWEAPON]->iSort)
	{
	case 13:
		result = 1;
		break;
	case 14:
		result = 2;
		break;
	case 15:
		result = 3;
		break;
	case 16:
		result = 1;
		break;
	case 17:
		result = 2;
		break;
	case 18:
		result = 3;
		break;
	case 19:
		result = 1;
		break;
	case 20:
		result = 2;
		break;
	case 21:
		result = 3;
		break;
	default:
		result = 0;
		break;
	}
	return result;
}

float FACTOR::GetRunSpeed()
{
	float v1; // [esp+4h] [ebp-4h]

	v1 = 60.0f;
	//if ( mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1301
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 7011
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1302
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1303
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1304
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 17044
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1305
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 17045
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1306
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 17046
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1307
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1308
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1309
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1313
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1314
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 17047
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1315
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1316
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 510
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 511
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1317
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1318
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 17048
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1319
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1320
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1321
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 17049
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1322
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 17058
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1323
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1324
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 17050
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1325
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1326
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1327
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 17051
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1328
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1329
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1330
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1331
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 17059
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 17060
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 17061
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 559
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 814
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 815
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 816
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 817
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 818
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 819
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 820
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 821)
	int midx = mANIMAL_SYSTEM.GetAnimalIdx(mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber);
	if( midx != -1 )
	{
		v1 = v1 * 1.1f;
	}
	if (mMYINFO->mBuffInfo.aBuff[7][0] > 0)
		v1 = (mMYINFO->mBuffInfo.aBuff[7][0] + 100.0f) * v1 * 0.01f;
	if (mMYINFO->mBuffInfo.aBuff[25][0] > 0)
		v1 = v1 * 0.5f;
	if (mMYINFO->mBuffInfo.aBuff[28][0] > 0)
		v1 = v1 * 0.9f;
	if ((mMYINFO->mUseAvatar.aEquip[1][0] == 1407 || mMYINFO->mUseAvatar.aEquip[1][0] == 1405) && mMYINFO->mUseAvatar.aLevel1 <= 100)
		v1 = GetFastRunSpeed( 2, 8 );
	return v1;
}

float FACTOR::GetFastRunSpeed( int sIndex, int sPoint )
{
	float v3; // [esp+4h] [ebp-4h]

	v3 = mSKILL->ReturnSkillValue( sIndex, sPoint, 6 );
	//if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1301
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 7011
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1302
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1303
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1304
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 17044
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1305
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 17045
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1306
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 17046
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1307
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1308
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1309
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1313
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1314
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 17047
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1315
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1316
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 510
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 511
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1317
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1318
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 17048
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1319
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1320
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1321
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 17049
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1322
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 17058
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1323
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1324
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 17050
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1325
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1326
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1327
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 17051
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1328
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1329
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1330
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 1331
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 17059
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 17060
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 17061
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 559
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 814
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 815
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 816
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 817
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 818
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 819
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 820
	//	|| mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber == 821 )
	int midx = mANIMAL_SYSTEM.GetAnimalIdx(mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber);
	if( midx != -1 )
	{
		v3 = v3 * 1.1f;
	}
	if (mMYINFO->mBuffInfo.aBuff[7][0] > 0)
		v3 = (mMYINFO->mBuffInfo.aBuff[7][0] + 100.0f) * v3 * 0.01f;
	if (mMYINFO->mBuffInfo.aBuff[25][0] > 0)
		v3 = v3 * 0.5f;
	if (mMYINFO->mBuffInfo.aBuff[28][0] > 0)
		v3 = v3 * 0.9f;
	return v3;
}

int FACTOR::GetAttackRadius(int tSkillNumber)
{
	int result; // eax

	switch (tSkillNumber)
	{
	case 1:
		result = 0;
		break;
	case 2:
		result = 0;
		break;
	case 3:
		result = 0;
		break;
	case 4:
		result = 15;
		break;
	case 5:
		result = 15;
		break;
	case 6:
		result = 0;
		break;
	case 7:
		result = 0;
		break;
	case 8:
		result = 20;
		break;
	case 9:
		result = 20;
		break;
	case 10:
		result = 45;
		break;
	case 11:
		result = 0;
		break;
	case 12:
		result = 25;
		break;
	case 13:
		result = 25;
		break;
	case 14:
		result = 50;
		break;
	case 15:
		result = 0;
		break;
	case 16:
		result = 120;
		break;
	case 17:
		result = 120;
		break;
	case 18:
		result = 45;
		break;
	case 19:
		result = 0;
		break;
	case 20:
		result = 0;
		break;
	case 21:
		result = 0;
		break;
	case 22:
		result = 0;
		break;
	case 23:
		result = 15;
		break;
	case 24:
		result = 15;
		break;
	case 25:
		result = 0;
		break;
	case 26:
		result = 0;
		break;
	case 27:
		result = 25;
		break;
	case 28:
		result = 25;
		break;
	case 29:
		result = 50;
		break;
	case 30:
		result = 0;
		break;
	case 31:
		result = 15;
		break;
	case 32:
		result = 15;
		break;
	case 33:
		result = 45;
		break;
	case 34:
		result = 0;
		break;
	case 35:
		result = 120;
		break;
	case 36:
		result = 120;
		break;
	case 37:
		result = 45;
		break;
	case 38:
		result = 0;
		break;
	case 39:
		result = 0;
		break;
	case 40:
		result = 0;
		break;
	case 41:
		result = 0;
		break;
	case 42:
		result = 15;
		break;
	case 43:
		result = 15;
		break;
	case 44:
		result = 0;
		break;
	case 45:
		result = 0;
		break;
	case 46:
		result = 20;
		break;
	case 47:
		result = 20;
		break;
	case 48:
		result = 45;
		break;
	case 49:
		result = 0;
		break;
	case 50:
		result = 25;
		break;
	case 51:
		result = 25;
		break;
	case 52:
		result = 50;
		break;
	case 53:
		result = 0;
		break;
	case 54:
		result = 120;
		break;
	case 55:
		result = 120;
		break;
	case 56:
		result = 45;
		break;
	case 57:
		result = 0;
		break;
	case 58:
		result = 20;
		break;
	case 59:
		result = 20;
		break;
	case 60:
		result = 25;
		break;
	case 61:
		result = 25;
		break;
	case 62:
		result = 120;
		break;
	case 63:
		result = 120;
		break;
	case 64:
		result = 25;
		break;
	case 65:
		result = 25;
		break;
	case 66:
		result = 15;
		break;
	case 67:
		result = 15;
		break;
	case 68:
		result = 120;
		break;
	case 69:
		result = 120;
		break;
	case 70:
		result = 20;
		break;
	case 71:
		result = 20;
		break;
	case 72:
		result = 25;
		break;
	case 73:
		result = 25;
		break;
	case 74:
		result = 120;
		break;
	case 75:
		result = 120;
		break;
	case 76:
		result = 30;
		break;
	case 77:
		result = 30;
		break;
	case 78:
		result = 30;
		break;
	case 79:
		result = 30;
		break;
	case 80:
		result = 150;
		break;
	case 81:
		result = 30;
		break;
	case 82:
		result = 0;
		break;
	case 83:
		result = 0;
		break;
	case 84:
		result = 0;
		break;
	case 85:
		result = 20;
		break;
	case 86:
		result = 20;
		break;
	case 87:
		result = 25;
		break;
	case 88:
		result = 25;
		break;
	case 89:
		result = 120;
		break;
	case 90:
		result = 120;
		break;
	case 91:
		result = 25;
		break;
	case 92:
		result = 25;
		break;
	case 93:
		result = 15;
		break;
	case 94:
		result = 15;
		break;
	case 95:
		result = 120;
		break;
	case 96:
		result = 120;
		break;
	case 97:
		result = 20;
		break;
	case 98:
		result = 20;
		break;
	case 99:
		result = 25;
		break;
	case 100:
		result = 25;
		break;
	case 101:
		result = 120;
		break;
	case 102:
		result = 120;
		break;
	case 103:
		result = 0;
		break;
	case 104:
		result = 0;
		break;
	case 105:
		result = 0;
		break;
	case 106:
		result = 300;
		break;
	case 107:
		result = 300;
		break;
	case 108:
		result = 300;
		break;
	case 109:
		result = 300;
		break;
	case 110:
		result = 300;
		break;
	case 111:
		result = 300;
		break;
	case 112:
		result = 70;
		break;
	case 113:
		result = 70;
		break;
	case 114:
		result = 70;
		break;
	case 115:
		result = 70;
		break;
	case 116:
		result = 70;
		break;
	case 117:
		result = 70;
		break;
	case 118:
		result = 70;
		break;
	case 119:
		result = 70;
		break;
	case 120:
		result = 70;
		break;
	case 121:
		result = 20;
		break;
	case 122:
		result = 20;
		break;
	case 123:
		result = 25;
		break;
	case 124:
		result = 25;
		break;
	case 125:
		result = 120;
		break;
	case 126:
		result = 120;
		break;
	case 127:
		result = 25;
		break;
	case 128:
		result = 25;
		break;
	case 129:
		result = 15;
		break;
	case 130:
		result = 15;
		break;
	case 131:
		result = 120;
		break;
	case 132:
		result = 120;
		break;
	case 133:
		result = 20;
		break;
	case 134:
		result = 20;
		break;
	case 135:
		result = 25;
		break;
	case 136:
		result = 25;
		break;
	case 137:
		result = 120;
		break;
	case 138:
		result = 120;
		break;
	default:
		mEquip[EWEAPON] = mITEM->Search(mMYINFO->mUseAvatar.aEquip[EWEAPON][0]);
		if (mEquip[EWEAPON])
		{
			switch (mEquip[EWEAPON]->iSort)
			{
			case 13:
				result = 20;
				break;
			case 14:
				result = 25;
				break;
			case 15:
				result = 15;
				break;
			case 16:
				result = 25;
				break;
			case 17:
				result = 15;
				break;
			case 18:
				result = 20;
				break;
			case 19:
				result = 20;
				break;
			case 20:
				result = 25;
				break;
			case 21:
				result = 15;
				break;
			default:
				result = 0;
				break;
			}
		}
		else
		{
			result = 15;
		}
		break;
	}
	return result;
}

float FACTOR::GetAttackSpeed( int tBuffEffect[MAX_AVATAR_EFFECT_SORT_NUM], int tEquip[MAX_EQUIP_SLOT_NUM][2] )
{
	float v3; // [esp+8h] [ebp-4h]
	BUFF_INFO1* a1 = (BUFF_INFO1*)tBuffEffect;
	EQUIP_INFO2* a2 = (EQUIP_INFO2*)tEquip;

	v3 = 100.0f;
	if (a1->aBuff[6] > 0)
		v3 = a1->aBuff[6] + v3;
	if (a1->aBuff[25] > 0)
		v3 = v3 * 0.5f;
	return (mUTIL->ReturnAttackSpeedUp(a2->aEquipValue[3][1]) * v3) + v3;
}

//#define MY_HP
int FACTOR::GetMaxLife()
{
	int res;
	SetItemInfo();
	res = myFactor.mMaxLife = myFactor.GetBaseMaxLife();
	mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = res;
	return res;
}

int FACTOR::GetMaxMana()
{
	int res;
	SetItemInfo();
	res = myFactor.mMaxMana = myFactor.GetBaseMaxMana();
	mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = res;
	return res;
}

int FACTOR::GetCallVitality()
{
	int res;
	SetItemInfo();
	res = myFactor.GetBaseCallVitality();
	return res;
}

int FACTOR::GetCallStrength()
{
	int res;
	SetItemInfo();
	res = myFactor.GetBaseCallStrength();
	return res;
}

int FACTOR::GetCallKi()
{
	int res;
	SetItemInfo();
	res = myFactor.GetBaseCallKi();
	return res;
}

int FACTOR::GetCallWisdom()
{
	int res;
	SetItemInfo();
	res = myFactor.GetBaseCallWisdom();
	return res;
}

int FACTOR::GetVitality()
{
	int res;
	SetItemInfo();
	res = myFactor.GetBaseVitality();
	return res;
}

int FACTOR::GetStrength()
{
	int res;
	SetItemInfo();
	res = myFactor.GetBaseStrength();
	return res;
}

int FACTOR::GetKi()
{
	int res;
	SetItemInfo();
	res = myFactor.GetBaseKi();
	return res;
}

int FACTOR::GetWisdom()
{
	int res;
	SetItemInfo();
	res = myFactor.GetBaseWisdom();
	return res;
}

int FACTOR::GetAttackPower()
{
	int res;
	SetItemInfo();
	myFactor.mAttackPower = myFactor.GetBaseAttackPower();
	res = myFactor.GetAttackPower();
	return res;
}

int FACTOR::GetDefensePower()
{
	int res;
	SetItemInfo();
	myFactor.mDefensePower = myFactor.GetBaseDefensePower();
	res = myFactor.GetDefensePower();
	return res;
}

int FACTOR::GetAttackSuccess()
{
	int res;
	SetItemInfo();
	myFactor.mAttackSuccess = myFactor.GetBaseAttackSuccess();
	res = myFactor.GetAttackSuccess();
	return res;
}

int FACTOR::GetAttackBlock()
{
	int res;
	SetItemInfo();
	myFactor.mAttackBlock = myFactor.GetBaseAttackBlock();
	res = myFactor.GetAttackBlock();
	return res;
}

int FACTOR::GetCritical()
{
	int res;
	SetItemInfo();
	myFactor.mCritical = myFactor.GetBaseCritical();
	res = myFactor.GetCritical();
	return res;
}

int FACTOR::GetCriticalDefence()
{
	int res;
	SetItemInfo();
	myFactor.mCriticalDefense = myFactor.GetBaseCriticalDefence();
	res = myFactor.GetCriticalDefense();
	return res;
}

int FACTOR::GetLuck()
{
	int res;
	SetItemInfo();
	myFactor.mLuck = myFactor.GetBaseLuck();
	res = myFactor.GetLuck();
	return res;
}

int FACTOR::GetElementAttackPower()
{
	int res;
	SetItemInfo();
	myFactor.mElementAttackPower = myFactor.GetBaseElementAttackPower();
	res = myFactor.GetElementAttackPower();
	return res;
}

int FACTOR::GetElementDefensePower()
{
	int res;
	SetItemInfo();
	myFactor.mElementDefensePower = myFactor.GetBaseElementDefensePower();
	res = myFactor.GetElementDefensePower();
	return res;
}

int FACTOR::GetBonusSkillValue( int sIndex )
{
	int res;
	SetItemInfo();
	res = myFactor.GetBonusSkillValue(sIndex);
	return res;
}

int FACTOR::GetReduceManaRatio()
{
	int res;
	SetItemInfo();
	res = myFactor.GetReduceManaRatio();
	return res;
}
