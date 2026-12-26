#include "H01_Platform.h"
#include "H07_GUI.h"
#include "safestring.h"
#include "../Server/Header/Protocol/MyAnimal.h"
extern float dTime6;

static float mHeightForCulling = 20.0f;

#ifndef _USREXE
BOOL bAvatarOnAnimal = FALSE;
#endif

#ifdef LNW33
//const char* Lnw33UIImage = "Lnw33UI\\assets\\images\\";
//const char* EXTRAAtlas = "EXTRAAtlas\\";
//GIMAGE2D mAnimalAtlas[20];
//void InitAnimalAtlasPng(int num, int pngNum)
//{
//    GIMAGE2D::Init(&mAnimalAtlas[num], 0,0,0);
//    sprintf(mAnimalAtlas[num].mFileName, "%s%s002_%05d_24x24.IMG.png", Lnw33UIImage, EXTRAAtlas, pngNum);
//}
void InitAnimalAtlasAll()
{
	//InitAnimalAtlasPng(0, 1264);
	//InitAnimalAtlasPng(1, 1265);
	//InitAnimalAtlasPng(2, 1266);
}

//[3][3][4]
GSOBJECT_OLD mWLightningEffect[MAX_PRE_TRIBE][MAX_GSOBJECT_GENDER_SORT_NUM][9][3];
const char* WLightningEffectPath = "G03_GDATA\\D04_GSOBJECT\\006\\XC_06\\";
void InitWLightningEffect(int tPreTribe, int tGender, int iSort)
{
	int w = tPreTribe + 3 * tGender + 1;
	sprintf(mWLightningEffect[tPreTribe][tGender][iSort - 13][0].mFileName, "%sW%03d%03d%03d%03d.SOBJECT", WLightningEffectPath, w, 5, iSort, 6);
	sprintf(mWLightningEffect[tPreTribe][tGender][iSort - 13][1].mFileName, "%sW%03d%03d%03d%03d.SOBJECT", WLightningEffectPath, w, 5, iSort, 7);
	sprintf(mWLightningEffect[tPreTribe][tGender][iSort - 13][2].mFileName, "%sW%03d%03d%03d%03d.SOBJECT", WLightningEffectPath, w, 5, iSort, 8);
}
void InitWLightningEffectAll()
{
	for (int i = 0; i < MAX_GSOBJECT_GENDER_SORT_NUM; i++)
	{
		//ND - Male
		InitWLightningEffect(0, i, 13);
		InitWLightningEffect(0, i, 14);
		InitWLightningEffect(0, i, 15);

		//RS - Male
		InitWLightningEffect(1, i, 16);
		InitWLightningEffect(1, i, 17);
		InitWLightningEffect(1, i, 18);

		//GT - Male
		InitWLightningEffect(2, i, 19);
		InitWLightningEffect(2, i, 20);
		InitWLightningEffect(2, i, 21);
	}
}

//#define TEST_PET_FOLLOW
#ifdef TEST_PET_FOLLOW
GSOBJECT mPetFP;
GMOTION mPetMotionFP[4];
void InitPetFollow()
{
	strcpy(mPetFP.mFileName, "Y036001.SOBJECT");
	strcpy(mPetMotionFP[0].mFileName, "F036001003.MOTION");
}
#else
void InitPetFollow()
{
}
#endif

BOOL IsSunglasses28(int deco1)
{
	return deco1 >= 91483 && deco1 <= 91485;
}

BOOL IsAnonymousMask(int deco1)
{
	return deco1 >= 91486 && deco1 <= 91488;
}


void DrawWLightningEffect(int tPreTribe, int tGender, int iSort, int tWeaponValue, int tDrawSort, float aFrame, float* aLocation, float aFront, GMOTION* tMOTION, BOOL tLoadSort)
{
	GSOBJECT_OLD* s = NULL;
	int idx = 0;
	if (tWeaponValue < 47) { //123-139
	}
	else if (tWeaponValue < 50) { //147
		idx = 1;
	}
	else { //150
		idx = 2;
	}
	s = &mWLightningEffect[tPreTribe][tGender][iSort - 13][idx];
	s->DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort, NULL, 2);
}
#endif

extern BOOL Draw28Cape(int aPreviousTribe, int aGender, ITEM_INFO* iITEM, int tDrawSort, float pFrame, float tCoord[3], float tYAngle, float tHeightForCulling, GMOTION* tMOTION, BOOL tLoadSort);

extern GMOBJECT* GetMobject28(int mobID);




extern void Draw28Deco1(int sobject_id, int aTribe, int aPreviousTribe, int aGender, int tDrawSort, float pFrame, float tCoord[3], float tYAngle, float tHeightForCulling, GMOTION* tMOTION, BOOL tLoadSort);
extern void Draw28Pet(int growth_id, int tDrawSort, float tCoord[3], float tYAngle, float tHeightForCulling, BOOL tLoadSort);


//#define USE_SHARE_PSHOP_MODEL
#ifdef USE_SHARE_PSHOP_MODEL
extern void CreateShareProxyShop(char* pPShopName, float pLocation[3], float angleY);
extern void DrawShareProxyShop(int tDrawSort, float dTime);
extern void DrawInfoShareProxyShop(float dTime);
#endif


#define USE_JSON
#ifdef USE_JSON
#include "cJSON.h"
BOOL GetJsonInt(cJSON* obj, const char* name, int* ret)
{
	cJSON* c = cJSON_GetObjectItemCaseSensitive(obj, name);
	if (cJSON_IsNumber(c))
	{
		*ret = c->valueint;
		return TRUE;
	}
	return FALSE;
}
BOOL GetJsonString(cJSON* obj, const char* name, std::string& ret)
{
	cJSON* c = cJSON_GetObjectItemCaseSensitive(obj, name);
	if (cJSON_IsString(c))
	{
		int len = strlen(c->valuestring);
		ret = c->valuestring;
		return TRUE;
	}
	return FALSE;
}
#endif

#ifdef USE_TEST_COSTUME
DWORD mLastCheckCostume = 0;
typedef struct {
	int valid;
	int costumeid;
	int tribe;
	int ptribe;
	int gender;
	int hair;
	int face;
} JSON_COSTUME;
JSON_COSTUME mJson = { 0, };

BOOL LoadCostumeJson()
{
	BOOL result = FALSE;
	DWORD t = GetTickCount();
	char* str = NULL;
	cJSON* obj = NULL;
	cJSON* res = NULL;
	BOOL isError = TRUE;

	if (t - mLastCheckCostume >= 1000)
	{
		mJson.valid = result;
		mLastCheckCostume = t;
		std::string s = std::string("costume.json").c_str();
		HANDLE hFile = CreateFileA(s.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
		if (hFile == INVALID_HANDLE_VALUE)
		{
			goto end;
		}

		DWORD size = GetFileSize(hFile, 0);
		if (size != INVALID_FILE_SIZE)
		{
			DWORD read;
			str = (char*)malloc(size + 1);
			if (str)
			{
				if (ReadFile(hFile, str, size, &read, 0) && read == size && CloseHandle(hFile))
				{
					isError = FALSE;
				}
				str[size] = '\0';
			}
		}

		if (isError)
		{
			CloseHandle(hFile);
			goto end;
		}

		obj = cJSON_Parse(str);
		if (obj == NULL)
		{
			const char* error_ptr = cJSON_GetErrorPtr();
			if (error_ptr != NULL)
			{
				//fprintf(stderr, "Error before: %s\n", error_ptr);
			}
			goto end;
		}

		if (
			GetJsonInt(obj, "costumeid", &mJson.costumeid) &&
			GetJsonInt(obj, "tribe", &mJson.tribe) &&
			GetJsonInt(obj, "ptribe", &mJson.ptribe) &&
			GetJsonInt(obj, "gender", &mJson.gender) &&
			GetJsonInt(obj, "hair", &mJson.hair) &&
			GetJsonInt(obj, "face", &mJson.face)
			)
		{
			result = TRUE;
			mJson.valid = result;
		}
	}
end:
	cJSON_Delete(obj);
	free(str);
	return result;
}
#endif
void Costume28DrawType(int tCostumeIdx, int tTribe, int tPreTribe, int tGender, BOOL* tDrawHair, BOOL* tDrawFace, BOOL* tDrawDeco1, int* t28Deco1)
{
	*tDrawHair = TRUE;
	*tDrawFace = TRUE;
	*tDrawDeco1 = TRUE;
	*t28Deco1 = -1;
	int val = tCostumeIdx - 100;
	int slot = -1;

	if (tCostumeIdx >= 100 && tCostumeIdx <= 130)
	{
		if (tTribe == 0 && tPreTribe == 0 && tGender == 0)
		{
			slot = 0;
		}
		else if (tTribe == 1 && tPreTribe == 1 && tGender == 0)
		{
			slot = 1;
		}
		else if (tTribe == 2 && tPreTribe == 2 && tGender == 0)
		{
			slot = 2;
		}
		else if (tTribe == 0 && tPreTribe == 0 && tGender == 1)
		{
			slot = 3;
		}
		else if (tTribe == 1 && tPreTribe == 1 && tGender == 1)
		{
			slot = 4;
		}
		else if (tTribe == 2 && tPreTribe == 2 && tGender == 1)
		{
			slot = 5;
		}
		else if (tTribe == 3 && tPreTribe == 0 && tGender == 0)
		{
			slot = 6;
		}
		else if (tTribe == 3 && tPreTribe == 1 && tGender == 0)
		{
			slot = 7;
		}
		else if (tTribe == 3 && tPreTribe == 2 && tGender == 0)
		{
			slot = 8;
		}
		else if (tTribe == 3 && tPreTribe == 0 && tGender == 1)
		{
			slot = 9;
		}
		else if (tTribe == 3 && tPreTribe == 1 && tGender == 1)
		{
			slot = 10;
		}
		else if (tTribe == 3 && tPreTribe == 2 && tGender == 1)
		{
			slot = 11;
		}

		if (slot != -1)
		{
			typedef struct {
				int hair;
				int face;
				int deco;
			} C28DRAW_HELPER;
			const static int cos28DrawType[][12][3] = {
				//  ndm_h,f,d   rsm_h,f,d   gtm_h,f,d	ndf_h,f,d	rsf_h,f,d	gtf_h,f,d	nndm_h,f,d	nrsm_h,f,d	ngtm_h,f,d	nndf_h,f,d	nrsf_h,f,d	ngtf_h,f,d  //cid | so | idx
				{   {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1} },  //301 | 22 | 0
				{   {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1} },  //304 | 23 | 1
				{   {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1} },  //307 | 24 | 2
				{   {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1} },  //310 | 25 | 3
				{   {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1} },  //313 | 26 | 4
				{   {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {0,1,1},    {1,1,1},    {1,1,1},    {0,1,1},    {1,1,1},    {1,1,1},    {0,1,1} },  //316 | 27 | 5 --no costume for nd/rs 
				{   {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1} },  //319 | 28 | 6
				{   {0,1,1},    {0,1,0},    {0,1,0},    {0,1,0},    {0,1,0},    {0,1,0},    {0,1,1},    {0,1,0},    {0,1,0},    {0,1,0},    {0,1,0},    {0,1,0} },  //322 | 29 | 7
				{   {0,1,0},    {0,1,0},    {0,1,0},    {0,1,0},    {0,1,0},    {0,1,0},    {0,1,0},    {0,1,0},    {0,1,0},    {0,1,0},    {0,1,0},    {0,1,0} },  //325 | 30 | 8
				{   {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1} },  //328 | 31 | 9
				{   {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1} },  //331 | 32 | 10 --no costume for nd/rs/gt
				{   {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1} },  //334 | 33 | 11
				{   {0,0,1},    {0,0,1},    {0,0,1},    {0,0,1},    {0,0,1},    {0,0,1},    {0,0,1},    {0,0,1},    {0,0,1},    {0,0,1},    {0,0,1},    {0,0,1} },  //337 | 34 | 12
				{   {0,0,1},    {0,0,1},    {0,0,1},    {0,0,1},    {0,0,1},    {0,0,1},    {0,0,1},    {0,0,1},    {0,0,1},    {0,0,1},    {0,0,1},    {0,0,1} },  //340 | 35 | 13
				{   {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1} },  //343 | 36 | 14
				{   {0,1,1},    {1,1,1},    {0,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {0,1,1},    {1,1,1},    {0,1,1},    {1,1,1},    {1,1,1},    {1,1,1} },  //376 | 37 | 15
				{   {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1},    {0,1,1} },  //379 | 38 | 16
				{   {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1} },  //382 | 39 | 17
				{   {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0} },  //379 | 38 | 18
				{   {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0} },  //379 | 38 | 19
				{   {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0} },  //379 | 38 | 20
				{   {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0} },  //379 | 38 | 21
				{   {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0} },  //379 | 38 | 22
				{   {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1},    {1,1,1} },  //379 | 38 | 23
				{   {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0} },  //379 | 38 | 24
				{   {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0} },  //379 | 38 | 25
				{   {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0},    {0,0,0} },  //379 | 38 | 26
			};
			C28DRAW_HELPER* h = (C28DRAW_HELPER*)cos28DrawType[val][slot];
			*tDrawHair = h->hair;
			*tDrawFace = h->face;
			*tDrawDeco1 = h->deco;
			if (val == 7 && (slot == 4 || slot == 10))
			{
				*t28Deco1 = 16;
			}
		}
	}

	//printf("cos: %d >> val: %d, slot: %d", tCostumeIdx, val, slot);
	//printf(",,, t: %d >> p: %d, g: %d", tTribe, tPreTribe , tGender);
	//printf(",,, Draw h: %d >> f: %d, d: %d\n", *tDrawHair, *tDrawFace, *tDrawDeco1);
}

//#define USE_TEST_MOBJECT
#ifdef USE_TEST_MOBJECT
DWORD mLastCheckMobject = 0;
struct MOBJECT_JSON
{
	int id;
	int pos[3];
	int add_pos[3];
};
MOBJECT_JSON mob_json;
BOOL LoadMobjectJson()
{
	BOOL result = FALSE;
	DWORD t = GetTickCount();
	char* str = NULL;
	cJSON* obj = NULL;
	cJSON* res = NULL;
	BOOL isError = TRUE;

	if (t - mLastCheckMobject >= 1000)
	{
		mLastCheckMobject = t;
		std::string s = std::string("mobject.json").c_str();
		HANDLE hFile = CreateFileA(s.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
		if (hFile == INVALID_HANDLE_VALUE)
		{
			goto end;
		}

		DWORD size = GetFileSize(hFile, 0);
		if (size != INVALID_FILE_SIZE)
		{
			DWORD read;
			str = (char*)malloc(size + 1);
			if (str)
			{
				if (ReadFile(hFile, str, size, &read, 0) && read == size && CloseHandle(hFile))
				{
					isError = FALSE;
				}
				str[size] = '\0';
			}
		}

		if (isError)
		{
			CloseHandle(hFile);
			goto end;
		}

		obj = cJSON_Parse(str);
		if (obj == NULL)
		{
			const char* error_ptr = cJSON_GetErrorPtr();
			if (error_ptr != NULL)
			{
				//fprintf(stderr, "Error before: %s\n", error_ptr);
			}
			goto end;
		}

		if (
			GetJsonInt(obj, "id", &mob_json.id) &&
			GetJsonInt(obj, "x", (int*)&mob_json.pos[0]) &&
			GetJsonInt(obj, "y", (int*)&mob_json.pos[1]) &&
			GetJsonInt(obj, "z", (int*)&mob_json.pos[2]) &&
			GetJsonInt(obj, "add_x", (int*)&mob_json.add_pos[0]) &&
			GetJsonInt(obj, "add_y", (int*)&mob_json.add_pos[1]) &&
			GetJsonInt(obj, "add_z", (int*)&mob_json.add_pos[2])
			)
		{
			result = TRUE;
		}
	}
end:
	cJSON_Delete(obj);
	free(str);
	return result;
}
#endif

//#define USE_TEST_SOBJECT
#ifdef USE_TEST_SOBJECT
DWORD mLastCheckSobject = 0;
std::string mSobjectFileName;
char mCurFileName[1024] = { 0, };
BOOL LoadSobjectJson()
{
	BOOL result = FALSE;
	DWORD t = GetTickCount();
	char* str = NULL;
	cJSON* obj = NULL;
	cJSON* res = NULL;
	BOOL isError = TRUE;

	if (t - mLastCheckSobject >= 1000)
	{
		mLastCheckSobject = t;
		std::string s = std::string("w.json").c_str();
		HANDLE hFile = CreateFileA(s.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
		if (hFile == INVALID_HANDLE_VALUE)
		{
			goto end;
		}
		//printf("loaded %s\n", s.c_str());

		DWORD size = GetFileSize(hFile, 0);
		if (size != INVALID_FILE_SIZE)
		{
			DWORD read;
			str = (char*)malloc(size + 1);
			if (str)
			{
				if (ReadFile(hFile, str, size, &read, 0) && read == size && CloseHandle(hFile))
				{
					isError = FALSE;
				}
				str[size] = '\0';
				//printf("data %s\n", str);
			}
		}

		if (isError)
		{
			CloseHandle(hFile);
			goto end;
		}

		obj = cJSON_Parse(str);
		if (obj == NULL)
		{
			const char* error_ptr = cJSON_GetErrorPtr();
			if (error_ptr != NULL)
			{
				printf("Error before: %s\n", error_ptr);
			}
			goto end;
		}

		if (GetJsonString(obj, "file", mSobjectFileName))
		{
			//printf("get %s\n", mSobjectFileName.c_str());
			result = TRUE;
		}
	}
end:
	cJSON_Delete(obj);
	free(str);
	return result;
}
#endif

int strcmp(const char* party_leader, char party_member[MAX_PARTY_AVATAR_NUM][MAX_AVATAR_NAME_LENGTH])
{
	return ::strcmp(party_leader, party_member[0]);
}

void GetEnchantValue(ITEM_INFO* tWEAPON, int tWeaponEnchant, int* tIsValue, int* tReinforcement, int* tLastSet)
{
	*tLastSet = -1;
	*tReinforcement = -1;
	*tIsValue = mUTIL->ReturnISValue(tWeaponEnchant);
	if (*tIsValue <= 0)
	{
		return;
	}
	if (tWEAPON)
	{
		if (tWEAPON->iCheckSetItem == 3)
		{
			if (*tIsValue < 5)
				*tReinforcement = 1;
			else if (*tIsValue < 9)
				*tReinforcement = 6;
			else if (*tIsValue < 11)
				*tReinforcement = 7;
			else if (*tIsValue >= 11)
				*tReinforcement = 7;
		}
		else
		{
			int chkLastSet = mUTIL->ReturnItemSort(tWEAPON->iIndex);
			if (chkLastSet == 1 || chkLastSet == 4)
			{
				if (*tIsValue > 2 && *tIsValue < 100)
				{
					if (*tIsValue < 6)
						*tReinforcement = 0;
					else if (*tIsValue < 9)
						*tReinforcement = 1;
					else if (*tIsValue < 12)
						*tReinforcement = 2;
					else if (*tIsValue >= 12)
						*tReinforcement = 3;
					*tLastSet = 1;
				}
				return;
			}
			if (*tIsValue < 10)
				*tReinforcement = 0;
			else if (*tIsValue < 20)
				*tReinforcement = 1;
			else if (*tIsValue < 30)
				*tReinforcement = 2;
			else if (*tIsValue < 40)
				*tReinforcement = 3;
			else if (*tIsValue < 41)
				*tReinforcement = 4;
			else if (*tIsValue < 44)
				*tReinforcement = 5;
			else if (*tIsValue < 47)
				*tReinforcement = 6;
			else if (*tIsValue < 50)
				*tReinforcement = 7;
			else if (*tIsValue == 50)
				*tReinforcement = 8;
			else if (*tIsValue == 51)
				*tReinforcement = 0;
			else if (*tIsValue == 52)
				*tReinforcement = 1;
			else if (*tIsValue == 53)
				*tReinforcement = 2;
			else if (*tIsValue == 54)
				*tReinforcement = 3;
		}
	}
}

int GetCostumeIdx(int aCostumeNumber)
{
	int v48 = -1;
	switch (aCostumeNumber)
	{
	case 301:
	case 302:
	case 303:
	case 346:
	case 347:
	case 348:
	case 388:
	case 389:
	case 390:
		v48 = 0;
		break;
	case 304:
	case 305:
	case 306:
	case 349:
	case 350:
	case 351:
	case 391:
	case 392:
	case 393:
		v48 = 1;
		break;
	case 307:
	case 308:
	case 309:
		v48 = 2;
		break;
	case 310:
	case 311:
	case 312:
	case 352:
	case 353:
	case 354:
		v48 = 3;
		break;
	case 313:
	case 314:
	case 315:
		v48 = 4;
		break;
	case 316:
	case 317:
	case 318:
	case 355:
	case 356:
	case 357:
		v48 = 5;
		break;
	case 319:
	case 320:
	case 321:
	case 358:
	case 359:
	case 360:
		v48 = 6;
		break;
	case 322:
	case 323:
	case 324:
	case 361:
	case 362:
	case 363:
		v48 = 7;
		break;
	case 325:
	case 326:
	case 327:
		v48 = 8;
		break;
	case 328:
	case 329:
	case 330:
		v48 = 9;
		break;
	case 331:
	case 332:
	case 333:
		v48 = 10;
		break;
	case 334:
	case 335:
	case 336:
	case 364:
	case 365:
	case 366:
		v48 = 11;
		break;
	case 337:
	case 338:
	case 339:
	case 367:
	case 368:
	case 369:
	case 17701:
	case 17702:
	case 17703:
		v48 = 12;
		break;
	case 340:
	case 341:
	case 342:
	case 370:
	case 371:
	case 372:
		v48 = 13;
		break;
	case 343:
	case 344:
	case 345:
	case 373:
	case 374:
	case 375:
		v48 = 14;
		break;
	case 376:
	case 377:
	case 378:
	case 7003:
	case 7004:
	case 7005:
		v48 = 15;
		break;
	case 379:
	case 380:
	case 381:
		v48 = 16;
		break;
	case 382:
	case 383:
	case 384:
		v48 = 17;
		break;
	case 385:
	case 386:
	case 387:
		v48 = 18;
		break;
	case 394:
	case 395:
	case 396:
		v48 = 19;
		break;
	case 397:
	case 398:
	case 399:
		v48 = 20;
		break;
	case 2146:
	case 2147:
	case 2148:
	case 76524:
	case 76525:
	case 76526:
		v48 = 21;
		break;
	case 1801:
	case 1802:
	case 1803:
		v48 = 22;
		break;
	case 1891:
	case 1892:
	case 1893:
		v48 = 23;
		break;
	case 18124:
	case 18125:
	case 18126:
		v48 = 24;
		break;
	case 18127:
	case 18128:
	case 18129:
		v48 = 25;
		break;
	case 18130:
	case 18131:
	case 18132:
		v48 = 26;
		break;

	case 400:
	case 401:
	case 402:
		v48 = 27;
		break;

	case 93301:
	case 93302:
	case 93303:
		v48 = 100;
		break;
	case 93304:
	case 93305:
	case 93306:
		v48 = 101;
		break;
	case 93307:
	case 93308:
	case 93309:
		v48 = 102;
		break;
	case 93310:
	case 93311:
	case 93312:
		v48 = 103;
		break;
	case 93313:
	case 93314:
	case 93315:
		v48 = 104;
		break;
	case 93316:
	case 93317:
	case 93318:
		v48 = 105;
		break;
	case 93319:
	case 93320:
	case 93321:
		v48 = 106;
		break;
	case 93322:
	case 93323:
	case 93324:
		v48 = 107;
		break;
	case 93325:
	case 93326:
	case 93327:
		v48 = 108;
		break;
	case 93328:
	case 93329:
	case 93330:
		v48 = 109;
		break;
		//case 93331:
		//case 93332:
		//case 93332:
		//    v48 = 110;
		break;
	case 93334:
	case 93335:
	case 93336:
		v48 = 111;
		break;
	case 93337:
	case 93338:
	case 93339:
		v48 = 112;
		break;
	case 93340:
	case 93341:
	case 93342:
		v48 = 113;
		break;
	case 93343:
	case 93344:
	case 93345:
		v48 = 114;
		break;
	case 93376:
	case 93377:
	case 93378:
		v48 = 115;
		break;
	case 93379:
	case 93380:
	case 93381:
		v48 = 116;
		break;
	case 93388:
	case 93389:
	case 93390:
		v48 = 121;
		break;
	case 93391:
	case 93392:
	case 93393:
		v48 = 118;
		break;
	case 93394:
	case 93395:
	case 93396:
		v48 = 119;
		break;
	case 93397:
	case 93398:
	case 93399:
		v48 = 120;
		break;
	case 93400:
	case 93401:
	case 93402:
		v48 = 123;
		break;
	case 93385:
	case 93386:
	case 93387:
		v48 = 122;
		break;
		//case 93382:
		//case 93383:
		//case 93384:
		//    v48 = 117;
		//    break;
	}


	return v48;
}

void AVATAR_OBJECT::DrawPet(ITEM_INFO* tITEM_INFO, int tDrawSort, int tObjIndex, BOOL tLoadSort)
{
	if (!tITEM_INFO)
		return;

	float tCoord[3] = { 0 };
	float tYAngle[3] = { 0 };
	float tPetFollowPos[3] = { 0 };
	float tPetFollowFrame;
	int tCoordIdx;
	GMOTION* tPetMotion = NULL;
	float tPetFrame;
	int tFrameNum;

	/*New Coord, Always Left Side*/
	// Adjust the angle for desired direction
	// angleOffset in degrees; positive for leftward, negative for rightward adjustments
	// Example offsets:
	// -70 for front-left, -110 for front-right, 110 for back-left, 180 for directly behind

	float angleOffset = 120; // Change this value based on the desired direction

//#define C_PI 3.14159265358979323846
//	float radians = (360.0f - mDATA.aAction.aPetFront + angleOffset) * C_PI / 180.0;
//	float shiftX = 10.0f * cos(radians);
//	float shiftZ = 10.0f * sin(radians);
//	tCoord[0] = mDATA.aAction.aPetLocation[0] + shiftZ;  // Adjusted as per rotation
//	tCoord[2] = mDATA.aAction.aPetLocation[2] - shiftX;  // Adjusted as per rotation

	/*Old Coord*/
	/*tCoord[0] = mDATA.aAction.aPetLocation[0];
	tCoord[2] = mDATA.aAction.aPetLocation[2];*/
	tCoord[0] = mDATA.aAction.aLocation[0];
	tCoord[2] = mDATA.aAction.aLocation[2];

	//Twin Swords
	if (tITEM_INFO->iIndex == 2302 || tITEM_INFO->iIndex == 8290)
	{
		tCoord[0] = mDATA.aAction.aLocation[0];
		tCoord[2] = mDATA.aAction.aLocation[2];
		tCoord[1] = mDATA.aAction.aLocation[1] + 19.0f;

		tYAngle[0] = 0.0f;
		tYAngle[1] = mDATA.aAction.aFront;
		tYAngle[2] = 0.0f;
	}
	else
	{

		tYAngle[0] = 0.0f;
		tYAngle[1] = mDATA.aAction.aFront;
		tYAngle[2] = 0.0f;
		tCoord[1] = mDATA.aAction.aLocation[1] + 27.0f; //25.0f;
	}

	if (bAvatarOnAnimal)
		tCoord[1] += 10.0f;//29.0f - 35.0f
	//Draw28Pet(5, tDrawSort, tCoord, tYAngle[1], 10.0f, tLoadSort);

	int tDataNumber3D = tITEM_INFO->iDataNumber3D - 1;
	int tPetGrowthIndex = (int)mPET->ReturnGrowStep(mDATA.aEquipForView[8][0], mDATA.aEquipForView[8][1]);
	if (!mPET->CheckPetGrow(mDATA.aEquipForView[8][0], mDATA.aEquipForView[8][1]))
		tPetGrowthIndex = 5;
	int tISort = mUTIL->ReturnItemSort(mDATA.aEquipForView[EPET][0]);
	if (tISort == 5 || tISort == 6 || tISort == 10)
	{
		tPetGrowthIndex = 0;
	}


	float tScale[3] = { 1,1,1 };

	//switch ( tITEM_INFO->iIndex )
	//{
	////case 1839:
	////case 1840:
	////case 1841:
	////case 1842:
	////case 1889:
	////case 1890:
	////case 17204:
	////case 1838:
	////case 1887:
	////case 1888:
	////case 17202:
	////case 17203:
	//case 17335:
	//case 17336:
	//case 17337:
	//case 17338:
	//case 17339:
	//case 17340:
	//case 17341:
	//case 17342:
	//case 17343:
	//case 17344:
	//case 17345:
	//case 17346:
	//    tScale[0] = tScale[1] = tScale[2] = 2.0f;
	//    break;
	//}

	BOOL bDraw = FALSE;
	int tPetSort = 0;

	if (mDATA.aPetValid)
		tPetSort = 1;

	tPetMotion = mGDATA->GetPetMotion(tDataNumber3D, tPetGrowthIndex, tPetSort);
	tFrameNum = tPetMotion->GetTotalFrameNum(tLoadSort);

	if (mDATA.aPetValid)
	{
		if (tFrameNum > 0)
		{
			mDATA.aPetFrame = mDATA.aPetFrame + 0.7f;
			if (mDATA.aPetFrame <= (float)tFrameNum)
			{
				tPetFrame = mDATA.aPetFrame;
			}
			else
			{
				tPetFrame = (float)tFrameNum;
			}
			bDraw = TRUE;
		}
	}
	else
	{
		if (tFrameNum > 0)
		{
			tPetFrame = my.GetNewFrame(tFrameNum);
			bDraw = TRUE;
		}
	}

	if (bDraw)
	{
		mGDATA->DrawPet(tDataNumber3D, tPetGrowthIndex, tPetSort, tDrawSort, tPetFrame, tScale, tCoord, tYAngle[1], 10.0f, tPetMotion, tLoadSort);
	}

	if (mDATA.aPetValid)
	{
		tPetFollowPos[0] = mDATA.aPetLocation[0];
		tPetFollowPos[1] = mDATA.aPetLocation[1] + 10.0f;
		tPetFollowPos[2] = mDATA.aPetLocation[2];
		tPetFollowFrame = mDATA.aPetFrame / float(tFrameNum / 2);
		for (tCoordIdx = 0; tCoordIdx < 3; tCoordIdx++)
			tCoord[tCoordIdx] = (1.0f - tPetFollowFrame) * tCoord[tCoordIdx] + tPetFollowPos[tCoordIdx] * tPetFollowFrame;
		if (tPetFollowFrame < 1.0f)
			DisplayMObject5(235, tDrawSort, tPetFollowFrame, tCoord, tYAngle, 0);
		if (mDATA.aPetFrame >= tFrameNum && !tObjIndex)
			mTRANSFER->T_PAT_ACTION_SEND(0);
	}

#ifdef TEST_PET_FOLLOW
	GSOBJECT* tSOBJECT = &mPetFP;
	tPetMotion = &mPetMotionFP[0];
	tFrameNum = tPetMotion->GetTotalFrameNum(tLoadSort);
	if (tFrameNum > 0)
	{
		tPetFrame = my.GetNewFrame(tFrameNum);

		tPetFollowPos[0] = mDATA.aAction.aLocation[0];
		tPetFollowPos[1] = mDATA.aAction.aLocation[1];
		tPetFollowPos[2] = mDATA.aAction.aLocation[2];

		tSOBJECT->DisplaySObject(tDrawSort, tPetFrame, tPetFollowPos, mDATA.aAction.aFront, mHeightForCulling, tPetMotion, tLoadSort);
	}
	printf("tFrameNum %d >> %d >> %d\n", tFrameNum, tSOBJECT->mCheckValidState, tPetMotion->mCheckValidState);
#endif

}

void AVATAR_OBJECT::DrawAnimal(int tDrawSort, BOOL tLoadSort)
{
	GSOBJECT* tAnimalModel = 0;
	GMOTION* tAnimalMotion = 0;
	int tMotionIndex = 0;
	float tDrawFrame = -1;
	int tAnimalFrameNum = -1;
	int tAnimalIdx = mANIMAL_SYSTEM.GetAnimalIdx(mDATA.aAnimalNumber);
	if (tAnimalIdx != -1)
	{
		switch (mDATA.aAction.aSort)
		{
		case 1:
			tMotionIndex = 0;
			tAnimalMotion = mGDATA->GetAnimalMotion(tAnimalIdx, tMotionIndex);
			tDrawFrame = mDATA.aAction.aFrame;
			//GSOBJECT::DisplaySObject( &mGDATA->mANIMAL[tAnimalIdx][0], tDrawSort, mDATA.aAction.aFrame, mDATA.aAction.aLocation, mDATA.aAction.aFront, mHeightForCulling, &mGDATA->mANIMAL_MOTION[tAnimalIdx][0], tLoadSort );
			break;
		case 2:
		case 32:
			tMotionIndex = 1;
			tAnimalMotion = mGDATA->GetAnimalMotion(tAnimalIdx, tMotionIndex);
			tDrawFrame = mDATA.aAction.aFrame;
			//GSOBJECT::DisplaySObject( &mGDATA->mANIMAL[tAnimalIdx][0], tDrawSort, mDATA.aAction.aFrame, mDATA.aAction.aLocation, mDATA.aAction.aFront, mHeightForCulling, &mGDATA->mANIMAL_MOTION[tAnimalIdx][1], tLoadSort );
			break;
		case 0:
		case 5:
		case 6:
		case 7:
		case 42:
		case 43:
		case 44:
		case 45:
		case 46:
		case 48:
		case 49:
		case 50:
		case 51:
		case 52:
		case 54:
		case 55:
		case 56:
		case 57:
		case 58:
		case 69:
		case 70:
		case 71:
		case 72:
		case 73:
		case 74:
		case 81:
		case 82:
		case 83:
		case 85:
		case 86:
		case 87:
		case 88:
		case 89:
		case 90:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 30:
		case 31:
		case 38:
		case 39:
		case 40:
		case 41:
		case 66:
		case 67:
		case 68:
		case 75:
		case 60:
		case 61:
		case 62:
		case 63:
		case 64:
		case 65:
			tMotionIndex = 2;
			//tAnimalMotion = &mGDATA->mANIMAL_MOTION[tAnimalIdx][2];
			tAnimalMotion = mGDATA->GetAnimalMotion(tAnimalIdx, tMotionIndex);
			tAnimalFrameNum = tAnimalMotion->GetTotalFrameNum(tLoadSort);
			if (tAnimalFrameNum >= 1)
			{
				tDrawFrame = my.GetNewFrame(tAnimalFrameNum);
				//GSOBJECT::DisplaySObject(&mGDATA->mANIMAL[tAnimalIdx][0], tDrawSort, my.GetNewFrame(tAnimalFrameNum), mDATA.aAction.aLocation, mDATA.aAction.aFront, mHeightForCulling, tAnimalMotion, tLoadSort );
			}
			break;
		default:
			return;
		}
		mGDATA->DrawAnimal(tAnimalIdx, tMotionIndex, tDrawSort, tDrawFrame, mDATA.aAction.aLocation, mDATA.aAction.aFront, mHeightForCulling, tAnimalMotion, tLoadSort);
		//GSOBJECT::DisplaySObject(&mGDATA->mANIMAL[tAnimalIdx][0], tDrawSort, my.GetNewFrame(tAnimalFrameNum), mDATA.aAction.aLocation, mDATA.aAction.aFront, mHeightForCulling, tAnimalMotion, tLoadSort );            
	}
}

void AVATAR_OBJECT::DrawAvatarDeco(int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort, int tCostumeIdx, BOOL tDrawDeco1, int t28Deco1)
{
	ITEM_INFO* tDeco1 = mITEM->Search(mDATA.aEquipForView[9][0]);
	ITEM_INFO* tDeco2 = mITEM->Search(mDATA.aEquipForView[10][0]);
	ITEM_INFO* tDeco3 = mITEM->Search(mDATA.aEquipForView[11][0]);
	ITEM_INFO* tDeco4 = mITEM->Search(mDATA.aEquipForView[12][0]);
	int tDeco1Enchant = mDATA.aEquipForView[9][1];
	int tDeco2Enchant = mDATA.aEquipForView[10][1];
	int tDeco3Enchant = mDATA.aEquipForView[11][1];
	int tDeco4Enchant = mDATA.aEquipForView[12][1];

	GSOBJECT* deco1, * deco2, * deco3, * deco4;
	GSOBJECT_OLD* deco_old1;
	GMOBJECT* gxcw_wing;
	int gxcw_wing_idx = 0;
	BOOL is_gxcw_wing = FALSE;
	BOOL draw_gxcw_wing = FALSE;

	int aTribe = mDATA.aTribe;
	int aPreviousTribe = mDATA.aPreviousTribe;
	int aGender = mDATA.aGender;
	float aFrame = mDATA.aAction.aFrame;
	float* aCoord = mDATA.aAction.aLocation;
	float aYAngle = mDATA.aAction.aFront;

	//get deco
#define GDECO(sort, idx) deco##sort = ( (aTribe == aPreviousTribe) ? &mGDATA->mDECO##sort[aPreviousTribe][aGender][idx] : &mGDATA->nDECO##sort[aPreviousTribe][aGender][idx] )
#define GDECO_OLD(sort, idx) deco_old##sort = ( (aTribe == aPreviousTribe) ? &mGDATA->mDECO_OLD##sort[aPreviousTribe][aGender][idx] : &mGDATA->mDECO_OLD##sort[aPreviousTribe][aGender][idx] )

//draw deco
#define DDECO(obj) if(obj){ obj->DisplaySObject( tDrawSort, aFrame, aCoord, aYAngle, mHeightForCulling, tMOTION, tLoadSort); }
#define DDECO_OLD(obj) if(obj){ obj->DisplaySObject( tDrawSort, aFrame, aCoord, aYAngle, mHeightForCulling, tMOTION, tLoadSort); }

	if (t28Deco1 != -1)
	{
		Draw28Deco1(t28Deco1, aTribe, aPreviousTribe, aGender, tDrawSort, aFrame, aCoord, aYAngle, mHeightForCulling, tMOTION, tLoadSort);
	}
	if (tDeco1 && tDrawDeco1)
	{
		//2.0 Pumpkin
		if (tDeco1->iIndex >= 8010 && tDeco1->iIndex <= 8012)
		{
			GDECO_OLD(1, 12);
			DDECO_OLD(deco_old1);
		}
		else
		{
			GDECO(1, tDeco1->iDataNumber3D - 1);
			DDECO(deco1);
		}
	}
	if (tDeco2 && tCostumeIdx == -1)
	{
		switch (tDeco2->iIndex)
		{
		case 219:
		case 220:
		case 221:
			is_gxcw_wing = TRUE;
			draw_gxcw_wing = TRUE;
			gxcw_wing_idx = 508;
			break;
		case 222:
		case 223:
		case 224:
			is_gxcw_wing = TRUE;
			draw_gxcw_wing = TRUE;
			gxcw_wing_idx = 608;
			break;
		case 225:
		case 226:
		case 227:
			is_gxcw_wing = TRUE;
			draw_gxcw_wing = TRUE;
			gxcw_wing_idx = 708;
			break;
		case 228:
		case 229:
		case 230:
			is_gxcw_wing = TRUE;
			draw_gxcw_wing = TRUE;
			gxcw_wing_idx = 808;
			break;
		case 231:
		case 232:
		case 233:
			is_gxcw_wing = TRUE;
			draw_gxcw_wing = TRUE;
			gxcw_wing_idx = 908;
			break;
		default:
			draw_gxcw_wing = FALSE;
		}

		if (is_gxcw_wing)
		{
			int tWingEnchant = mUTIL->ReturnISValue(tDeco2Enchant);
			if (tWingEnchant == 40)
			{
				gxcw_wing_idx += 20;
			}
			else if (tWingEnchant >= 33)
			{
				gxcw_wing_idx += 10;
			}

			if (mDATA.aAction.aSort == 1)
			{
				if (bAvatarOnAnimal || mMAIN->mMainMode == 4)
				{
					if (tWingEnchant == 40)
					{
						gxcw_wing_idx += 11;
					}
					else if (tWingEnchant >= 33)
					{
						gxcw_wing_idx += 20;
					}
					else
					{
						gxcw_wing_idx += 29;
					}
				}
			}
			else if (mDATA.aAction.aSort == 2)
			{
				gxcw_wing_idx += 1;
			}
			else if (mDATA.aAction.aSort == 32)
			{
				gxcw_wing_idx += 3;
			}
			else
			{
				draw_gxcw_wing = FALSE;
			}
		}
		if (!draw_gxcw_wing && !is_gxcw_wing)
		{
			if (tDeco2->iIndex >= 2355 && tDeco2->iIndex <= 2372)
			{
				if (mUTIL->ReturnIZValue(tDeco2Enchant) > 0)
				{
					GDECO(2, 21);
				}
				else
				{
					GDECO(2, tDeco2->iDataNumber3D - 1);
				}
				DDECO(deco2);
			}
			else if (tDeco2->iIndex >= 2379 && tDeco2->iIndex <= 2381)
			{
				GDECO(2, tDeco2->iDataNumber3D - 1);
				DDECO(deco2);
			}
			else
			{
				GDECO(2, tDeco2->iDataNumber3D - 1);
				DDECO(deco2);
				if (mUTIL->ReturnItemSort(tDeco2->iIndex) != 2)
				{
					//if (mUTIL->ReturnISValue(tDeco2Enchant) < 40)
					//{
					//    if (mUTIL->ReturnISValue(tDeco2Enchant) >= 33)
					//    {
					//        if (tDeco2->iIndex == 216 || tDeco2->iIndex == 217 || tDeco2->iIndex == 218)
					//            GSOBJECT_OLD::DisplaySObject(&mGDATA->mENCHANT[aPreviousTribe][aGender][1][5][2], tDrawSort, tFrame, tCoord, tAngle[1], mHeightForCulling, tMOTION, 1);
					//        else
					//            GSOBJECT_OLD::DisplaySObject(&mGDATA->mENCHANT[aPreviousTribe][aGender][1][5][0], tDrawSort, tFrame, tCoord, tAngle[1], mHeightForCulling, tMOTION, 1);
					//    }
					//}
					//else if (tDeco2->iIndex == 216 || tDeco2->iIndex == 217 || tDeco2->iIndex == 218)
					//{
					//    GSOBJECT_OLD::DisplaySObject(&mGDATA->mENCHANT[aPreviousTribe][aGender][1][5][3], tDrawSort, tFrame, tCoord, tAngle[1], mHeightForCulling, tMOTION, 1);
					//}
					//else
					//{
					//    GSOBJECT_OLD::DisplaySObject(&mGDATA->mENCHANT[aPreviousTribe][aGender][1][5][1], tDrawSort, tFrame, tCoord, tAngle[1], mHeightForCulling, tMOTION, 1);
					//}
					int tWingSobjectID = -1;
					int tWingID = tDeco2->iIndex;
					int tWingEnchant = mUTIL->ReturnISValue(tDeco2Enchant);
					if (tWingID == 216 || tWingID == 217 || tWingID == 218)
					{
						if (tWingEnchant == 40)
							tWingSobjectID = 3;
						else if (tWingEnchant >= 33)
							tWingSobjectID = 2;
					}
					else
					{
						if (tWingEnchant == 40)
							tWingSobjectID = 1;
						else if (tWingEnchant >= 33)
							tWingSobjectID = 0;
					}
					if (tWingSobjectID != -1)
					{
						mGDATA->mENCHANT[aPreviousTribe][aGender][1][5][tWingSobjectID].DisplaySObject(tDrawSort, aFrame, aCoord, aYAngle, mHeightForCulling, tMOTION, tLoadSort);
					}
				}
			}
		}
		if (is_gxcw_wing && draw_gxcw_wing)
		{
			gxcw_wing = &mGDATA->mMOB_WING[mDATA.aPreviousTribe][mDATA.aGender][gxcw_wing_idx];
			int tFrameNum = gxcw_wing->GetTotalFrameNum(0);
			if (gxcw_wing)
			{
				if (tFrameNum > 0)
				{
					float tMCoord[3], tMAngle[3];
					tMCoord[0] = mDATA.aAction.aLocation[0];
					if (bAvatarOnAnimal)
						tMCoord[1] = mDATA.aAction.aLocation[1] + 7.0f;
					else
						tMCoord[1] = mDATA.aAction.aLocation[1];
					tMCoord[2] = mDATA.aAction.aLocation[2];
					tMAngle[0] = 0.0f;
					tMAngle[1] = mDATA.aAction.aFront;
					tMAngle[2] = 0.0f;
					gxcw_wing->DisplayMObject(tDrawSort, my.GetNewFrame(tFrameNum), tMCoord, tMAngle, 0);
					//DisplayMObject5(839, tDrawSort, my.GetNewFrame(tFrameNum), tMCoord, tMAngle, 0);
				}
			}
		}
	}
	if (tDeco3 && tCostumeIdx == -1)
	{
		GDECO(3, tDeco3->iDataNumber3D - 1);
		DDECO(deco3);
	}
	if (tDeco4 && tCostumeIdx == -1)
	{
		GDECO(4, tDeco4->iDataNumber3D - 1);
		DDECO(deco4);
	}
#undef GDECO
#undef DDECO

	//#define USE_WING_ANIMATE
#ifdef USE_WING_ANIMATE
	extern GMOBJECT mWing;
	GMOBJECT* tWing = &mWing;
	if (tWing)
	{
		int tFrameNum = tWing->GetTotalFrameNum(0);
		if (tFrameNum > 0)
		{
			float tMCoord[3], tMAngle[3];
			tMCoord[0] = mDATA.aAction.aLocation[0];
			if (bAvatarOnAnimal)
				tMCoord[1] = mDATA.aAction.aLocation[1] + 7.0f;
			else
				tMCoord[1] = mDATA.aAction.aLocation[1];
			tMCoord[2] = mDATA.aAction.aLocation[2];
			tMAngle[0] = 0.0f;
			tMAngle[1] = mDATA.aAction.aFront;
			tMAngle[2] = 0.0f;
			tWing->DisplayMObject(tDrawSort, my.GetNewFrame(tFrameNum), tMCoord, tMAngle, 0);
		}
	}
#endif

}

void AVATAR_OBJECT::DrawPartyBuffAction(int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort)
{
	if (mMAIN->mMainMode != 6)
		return;

	int a4;
	int tFrameNum;
	float pFrame;
	float tL[3] = { 0 }, tA[3] = { 0 };

	tL[0] = mDATA.aAction.aLocation[0];
	tL[1] = mDATA.aAction.aLocation[1];
	tL[2] = mDATA.aAction.aLocation[2];
	tA[0] = 0.0f;
	tA[1] = mDATA.aAction.aFront;
	tA[2] = 0.0f;

	if (mDATA.aAction.aSort == 64 && mDATA.aAction.aSkillValue == 1)
	{
		if (!strcmp(mDATA.aPartyName, mMYINFO->mUseAvatar.aPartyName))
		{
			tFrameNum = GetTotalFrameNum5(170, 0);
			if (tFrameNum > 0)
			{
				pFrame = my.GetNewFrame(tFrameNum);
				DisplayMObject5(170, tDrawSort, pFrame, tL, tA, 0);
				for (a4 = 0; a4 < 4; ++a4)
				{
					if (mPLAY->GetPartySkillLocation(mDATA.aAction.aFront, mDATA.aAction.aLocation, mDATA.aAction.aSkillNumber, a4, tL))
						DisplayMObject5(170, tDrawSort, pFrame, tL, tA, 0);
				}
			}
		}
		else
		{
			tFrameNum = GetTotalFrameNum5(29, 0);
			if (tFrameNum > 0)
			{
				pFrame = my.GetNewFrame(tFrameNum);
				DisplayMObject5(29, tDrawSort, pFrame, tL, tA, 0);
				for (a4 = 0; a4 < 4; ++a4)
				{
					if (mPLAY->GetPartySkillLocation(mDATA.aAction.aFront, mDATA.aAction.aLocation, mDATA.aAction.aSkillNumber, a4, tL))
						DisplayMObject5(29, tDrawSort, pFrame, tL, tA, 0);
				}
			}
		}
	}
}

void AVATAR_OBJECT::DrawSkillEffect(int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort)
{
	int a4;
	int tFrameNum;
	float pFrame;
	float tCoord[3] = { 0 }, tYAngle[3] = { 0 }, tMCoord[3] = { 0 };
	int v40 = -1, v41 = -1;
	BOOL bNoAnimalRequired = FALSE;

	if (mGAMEOPTION->mSkillEffect != 1 || mMAIN->mMainMode != 6)
	{
		return;
	}

	memcpy(tCoord, mDATA.aAction.aLocation, sizeof(tCoord));
	tYAngle[0] = 0.0f;
	tYAngle[1] = mDATA.aAction.aFront;
	tYAngle[2] = 0.0f;

	switch (mDATA.aAction.aSort)
	{
	case 0:
		v40 = 1;
		break;
	case 5:
		switch (mDATA.aAction.aType)
		{
		case 3:
			v40 = 3;
			break;
		case 5:
			v40 = 7;
			break;
		case 7:
			v40 = 11;
			break;
		}
		break;
	case 6:
		switch (mDATA.aAction.aType)
		{
		case 3:
			v40 = 4;
			break;
		case 5:
			v40 = 8;
			break;
		case 7:
			v40 = 12;
			break;
		}
		break;
	case 7:
		switch (mDATA.aAction.aType)
		{
		case 3:
			v40 = 5;
			break;
		case 5:
			v40 = 9;
			break;
		case 7:
			v40 = 13;
			break;
		}
		break;
	case 11:
		v40 = 20;
		break;
	case 14:
		v40 = 15;
		break;
	case 15:
		v40 = 16;
		break;
	case 16:
		v40 = 22;
		break;
	case 31:
		v40 = 18;
		break;
	case 38:
		v40 = 19;
		break;
	case 39:
		v40 = 21;
		break;
	case 41:
		v40 = 24;

		//use 41 buff[ skill id 7,26,45,139,142,143,146,147,150]
		if (mDATA.unk_625 == 2)
			v40 = 506;
		break;
	case 42:
	case 43:
	case 44:
	case 45:
	case 46:
		v40 = 12 * (mDATA.aAction.aSort - 42) + 32;
		if (mDATA.aAction.aSort == 44 && mUTIL->ReturnMixSkillState(0, 91383, mDATA.aAction.aSkillNumber, -1, -1, -1))
			v40 = 493;
		break;
	case 48:
	case 49:
	case 50:
	case 51:
	case 52:
		v40 = 12 * (mDATA.aAction.aSort - 48) + 93;
		if (mDATA.aAction.aSort == 50 && mUTIL->ReturnMixSkillState(0, 91383, mDATA.aAction.aSkillNumber, -1, -1, -1))
			v40 = 494;
		break;
	case 54:
		bNoAnimalRequired = TRUE;
		v40 = 154;
		break;
	case 55:
		v40 = 190;
		break;
	case 56:
		v40 = 226;
		if (mUTIL->ReturnMixSkillState(0, 91383, mDATA.aAction.aSkillNumber, -1, -1, -1))
			v40 = 494;
		break;
	case 57:
		v40 = 238;
		break;
	case 58:
		v40 = 274;
		break;
	case 60:
	case 61:
	case 62:
		v40 = 2 * mDATA.aAction.aSort - 94;
		break;
	case 64:
		switch (mDATA.aAction.aSkillNumber)
		{
		case 76:
			v40 = 311;
			break;
		case 77:
			v40 = 314;
			break;
		case 78:
			v40 = 317;
			break;
		case 79:
			v40 = 320;
			break;
		case 80:
			v40 = 323;
			break;
		case 81:
			v40 = 326;
			break;
		}
		break;
	case 65:
		switch (mDATA.aAction.aSkillNumber)
		{
		case 76:
			v40 = 312;
			break;
		case 77:
			v40 = 315;
			break;
		case 78:
			v40 = 318;
			break;
		case 79:
			v40 = 321;
			break;
		case 80:
			v40 = 324;
			break;
		case 81:
			v40 = 327;
			break;
		}
		if (mDATA.aAction.aSkillValue == 1)
		{
			switch (mDATA.aAction.aSkillNumber)
			{
			case 76:
				v41 = 30;
				break;
			case 77:
				v41 = 31;
				break;
			case 78:
				v41 = 32;
				break;
			case 79:
				v41 = 33;
				break;
			case 80:
				v41 = 34;
				break;
			case 81:
				v41 = 35;
				break;
			}
		}
		break;
	case 66:
		v40 = 329;
		break;
	case 67:
		v40 = 330;
		break;
	case 68:
		v40 = 332;
		break;
	case 69:
	case 70:
		v40 = 12 * (mDATA.aAction.aSort - 69) + 334;
		if (mDATA.aAction.aSort == 70 && mUTIL->ReturnMixSkillState(0, 91384, mDATA.aAction.aSkillNumber, mDATA.aAction.aTargetObjectSort, mDATA.aAction.aTargetObjectIndex, mDATA.aAction.aTargetObjectUniqueNumber))
			v40 = 496;
		break;
	case 71:
	case 72:
		v40 = 12 * (mDATA.aAction.aSort - 71) + 358;
		if (mDATA.aAction.aSort == 72 && mUTIL->ReturnMixSkillState(0, 91384, mDATA.aAction.aSkillNumber, mDATA.aAction.aTargetObjectSort, mDATA.aAction.aTargetObjectIndex, mDATA.aAction.aTargetObjectUniqueNumber))
			v40 = 497;
		break;
	case 73:
		v40 = 382;
		break;
	case 74:
		v40 = 418;
		if (mUTIL->ReturnMixSkillState(0, 91384, mDATA.aAction.aSkillNumber, mDATA.aAction.aTargetObjectSort, mDATA.aAction.aTargetObjectIndex, mDATA.aAction.aTargetObjectUniqueNumber))
			v40 = 497;
		break;
	case 75:
		switch (mDATA.aAction.aSkillNumber)
		{
		case 103:
			v40 = 454;
			break;
		case 104:
			v40 = 457;
			break;
		case 105:
			v40 = 459;
			break;
		}
		break;
	case 76:
		switch (mDATA.aAction.aSkillNumber)
		{
		case 106:
		case 108:
		case 110:
			v40 = 462;
			break;
		case 107:
		case 109:
		case 111:
			v40 = 464;
			break;
		}
		break;
	case 81:
		v40 = 475;
		break;
	case 82:
		v40 = 476;
		break;
	case 83:
		v40 = 477;
		break;
	case 85:
		v40 = 478;
		break;
	case 86:
		v40 = 479;
		if (mUTIL->ReturnMixSkillState(0, 91385, mDATA.aAction.aSkillNumber, -1, -1, -1))
			v40 = 501;
		break;
	case 87:
		v40 = 480;
		break;
	case 88:
		v40 = 481;
		if (mUTIL->ReturnMixSkillState(0, 91385, mDATA.aAction.aSkillNumber, -1, -1, -1))
			v40 = 502;
		break;
	case 89:
		v40 = 482;
		break;
	case 90:
		v40 = 485;
		if (mUTIL->ReturnMixSkillState(0, 91385, mDATA.aAction.aSkillNumber, -1, -1, -1))
			v40 = 503;
		break;
	case 91:
		v40 = 488;
		break;
	case 92:
		v40 = 489;
		break;
	case 93:
		v40 = 490;
		if (mDATA.mFishingState)
			v41 = 226;
		break;
	case 94:
		v40 = 491;
		if (mDATA.mFishingState)
			v41 = 228;
		break;
	case 95:
		v40 = 492;
		break;
	}

	if (v40 != -1) {
		if (!bNoAnimalRequired && bAvatarOnAnimal)
			mGDATA->mMOB_002[mDATA.aPreviousTribe][mDATA.aGender][v40].DisplayMObject(tDrawSort, mDATA.aAction.aFrame, tCoord, tYAngle, 0);
		else
			mGDATA->mMOB_001[mDATA.aPreviousTribe][mDATA.aGender][v40].DisplayMObject(tDrawSort, mDATA.aAction.aFrame, tCoord, tYAngle, 0);
	}
	if (v41 != -1)
		DisplayMObject5(v41, tDrawSort, mDATA.aAction.aFrame, tCoord, tYAngle, 0);

	for (a4 = 0; a4 < MAX_AVATAR_EFFECT_SORT_NUM; a4++)
	{
		if (a4 == 6) continue;
		if (mDATA.aEffectValueForView[a4] >= 1 && (a4 < 17 || a4 > 28))
		{
			v40 = a4;

			if (v40 == 11 && mMYINFO->mMixSkillWaitingTime[0] > 0)
				v40 = 15;

			if (v40 == 13 && mMYINFO->mMixSkillWaitingTime[1] > 0)
				v40 = 16;

			if (v40 == 29)
				v40 = 17;
			else if (v40 == 30)
				v40 = 18;

			tFrameNum = mGDATA->mMOB_003[mDATA.aPreviousTribe][mDATA.aGender][v40].GetTotalFrameNum(0);
			if (tFrameNum >= 1)
			{
				pFrame = my.GetNewFrame(tFrameNum);

				tMCoord[0] = tCoord[0];
				tMCoord[1] = tCoord[1];
				tMCoord[2] = tCoord[2];
				if (bAvatarOnAnimal)
				{
					tMCoord[1] = tCoord[1] + 7.0f;
					if (mDATA.aPreviousTribe == 2 && v40 == 3)
						tMCoord[1] = tCoord[1] + 14.0f;
				}
				mGDATA->mMOB_003[mDATA.aPreviousTribe][mDATA.aGender][v40].DisplayMObject(tDrawSort, pFrame, tMCoord, tYAngle, 0);
			}
		}
	}
}

void AVATAR_OBJECT::DrawItemSetEffect(int tDrawSort, GMOTION* tMOTION)
{
	float tL[3] = { 0 }, tA[3] = { 0 };
	int tFrameNum;
	int tSetId = mUTIL->ReturnSetItemValue2(mDATA.aEquipForView);
	int tSetEffect = -1;
	int aPreviousTribe = mDATA.aPreviousTribe;
	int aGender = mDATA.aGender;
	float aFrame = mDATA.aAction.aFrame;
	float* tCoord = mDATA.aAction.aLocation;
	float tYAngle = mDATA.aAction.aFront;

	memcpy(tL, tCoord, sizeof(tL));
	tA[0] = 0.0f;
	tA[1] = mDATA.aAction.aFront;
	tA[2] = 0.0f;

	if (tSetId > 0)
	{
		switch (tSetId % 10)
		{
		case 0:
			tSetEffect = 206;
			break;
		case 1:
			tSetEffect = 197;
			break;
		case 2:
			tSetEffect = 198;
			break;
		case 3:
			tSetEffect = 199;
			break;
		case 4:
			tSetEffect = 200;
			break;
		case 5:
			tSetEffect = 201;
			break;
		case 6:
			tSetEffect = 202;
			break;
		case 7:
			tSetEffect = 203;
			break;
		case 8:
			tSetEffect = 204;
			break;
		case 9:
			tSetEffect = 205;
			break;
		}

		if (tSetId == 103)
			tSetEffect = 206;
		else if (tSetId == 102)
			tSetEffect = 205;
		else if (tSetId == 101)
			tSetEffect = 203;

		if (tSetEffect != -1)
		{
			tFrameNum = GetTotalFrameNum5(tSetEffect, 0);
			if (tFrameNum > 0)
			{
				mGDATA->mOBJCOORD[aPreviousTribe][aGender][0].GetSObjectCoord(4, tL, aFrame, tCoord, tA[1], tMOTION, 1);
				DisplayMObject5(tSetEffect, tDrawSort, my.GetNewFrame(tFrameNum), tL, tA, 0);
			}

			if (tSetId == 51)
			{
				tFrameNum = GetTotalFrameNum5(206, 0);
				if (tFrameNum > 0)
				{
					mGDATA->mOBJCOORD[aPreviousTribe][aGender][0].GetSObjectCoord(4, tL, aFrame, tCoord, tA[1], tMOTION, 1);
					DisplayMObject5(206, tDrawSort, my.GetNewFrame(tFrameNum), tL, tA, 0);
				}
				tFrameNum = GetTotalFrameNum5(266, 0);
				tL[1] = tL[1] + 12.0f;
				if (tFrameNum > 0)
				{
					DisplayMObject5(266, tDrawSort, my.GetNewFrame(tFrameNum), tL, tA, 0);
				}
			}

			if (tSetId == 20 && mDATA.aRebirthNum == 12)
			{
				float c37 = dTime6 * 30.0f;

				//light cloud effect
				//DisplayMObject5( 67, tDrawSort, c37, This->mDATA.aAction.aLocation, tA, 0);

				//fire effect
				//DisplayMObject( 68, tDrawSort, c37, This->mDATA.aAction.aLocation, tA, 0);

				//light area effect
				float fScale[3] = { 0.07f, 0.07f, 0.07f };
				DisplayMObject4(138, tDrawSort, c37, mDATA.aAction.aLocation, tA, 0, fScale);
			}
		}
	}

#ifdef USE_TEST_MOBJECT
	//tSetEffect = &mGDATA->mMOB_005[206];
	LoadMobjectJson();
	tSetEffect = GetMobject28(mob_json.id);
	if (tSetEffect)
	{
		tFrameNum = tSetEffect->GetTotalFrameNum(0);
		if (tFrameNum > 0)
		{
			//GSOBJECT::GetSObjectCoord(&mGDATA->mSKEL[aPreviousTribe][aGender][0], 4, tL, aFrame, tCoord, tA[1], tMOTION, 1);
			tL[0] += (float)mob_json.add_pos[0];
			tL[1] += (float)mob_json.add_pos[1];
			tL[2] += (float)mob_json.add_pos[2];
			tSetEffect->DisplayMObject(tDrawSort, my.GetNewFrame(tFrameNum), tL, tA, 0);
		}
	}
#endif
}

void AVATAR_OBJECT::DrawRebirthEffect(int tDrawSort, GMOTION* tMOTION)
{
	int tFrameNum;
	int tRebirthEffect = -1;
	float tMCoord[3] = { 0 }, tMAngle[3] = { 0 };
	int aRebirthNum = mDATA.aRebirthNum;
	if (aRebirthNum > 0)
	{
		switch (aRebirthNum)
		{
		case 1:
			tRebirthEffect = 208;
			break;
		case 2:
			tRebirthEffect = 209;
			break;
		case 3:
			tRebirthEffect = 210;
			break;
		case 4:
			tRebirthEffect = 211;
			break;
		case 5:
			tRebirthEffect = 212;
			break;
		case 6:
			tRebirthEffect = 213;
			break;
		case 7:
			tRebirthEffect = 214;
			break;
		case 8:
			tRebirthEffect = 215;
			break;
		case 9:
			tRebirthEffect = 216;
			break;
		case 10:
			tRebirthEffect = 220;
			break;
		case 11:
			tRebirthEffect = 221;
			break;
		case 12:
			tRebirthEffect = 222;
			break;
		}
		if (tRebirthEffect != -1)
		{
			tFrameNum = GetTotalFrameNum5(tRebirthEffect, 0);
			if (tFrameNum > 0)
			{
				tMCoord[0] = mDATA.aAction.aLocation[0];
				tMCoord[2] = mDATA.aAction.aLocation[2];
				if (mMAIN->mMainMode == 6)
				{
					if (bAvatarOnAnimal)
						tMCoord[1] = mDATA.aAction.aLocation[1] + 7.0f;
					else
						tMCoord[1] = mDATA.aAction.aLocation[1];
				}
				else
				{
					tMCoord[1] = mDATA.aAction.aLocation[1];
				}
				tMAngle[0] = 0.0f;
				tMAngle[1] = mDATA.aAction.aFront;
				tMAngle[2] = 0.0f;
				DisplayMObject5(tRebirthEffect, tDrawSort, my.GetNewFrame(tFrameNum), tMCoord, tMAngle, 0);
			}
		}
	}
}

void AVATAR_OBJECT::DrawHaloEffect(int tDrawSort, GMOTION* tMOTION)
{
	int mobID;
	int tFrameNum;
	float pFrame;
	float tMCoord[3] = { 0 }, tYAngle[3] = { 0 };

	tYAngle[0] = 0;
	tYAngle[1] = mDATA.aAction.aFront;
	tYAngle[2] = 0;

	if (mDATA.aHalo > 0)
	{
		if (mDATA.aGender)
		{
			mobID = (mDATA.aHalo - 1) / 8 + 183;
			if (mobID > 194)
				mobID = 194;
		}
		else
		{
			mobID = (mDATA.aHalo - 1) / 8 + 171;
			if (mobID > 182)
				mobID = 182;
		}
		tFrameNum = GetTotalFrameNum5(mobID, 0);
		if (tFrameNum > 0)
		{
			memcpy(tMCoord, mDATA.aAction.aLocation, sizeof(tMCoord));
			if (bAvatarOnAnimal)
				tMCoord[1] = mDATA.aAction.aLocation[1] + 7.0f;

			pFrame = my.GetNewFrame(tFrameNum);
			DisplayMObject5(mobID, tDrawSort, pFrame, tMCoord, tYAngle, 0);
		}
	}
}

void AVATAR_OBJECT::DrawStellarEffect(int tDrawSort, GMOTION* tMOTION)
{
	int mobID;
	int tFrameNum;
	float pFrame;
	float tMCoord[3] = { 0 }, tYAngle[3] = { 0 };
	float pScale[3];

	tYAngle[0] = 0;
	tYAngle[1] = mDATA.aAction.aFront;
	tYAngle[2] = 0;

	if (mDATA.aStellarCoreNumber <= 0)
	{
		return;
	}

	switch (mDATA.aStellarCoreNumber)
	{
	case 76527:
	case 76528:
	case 76529:
	case 76530:
	case 76531:
		//
	case 93500:
	case 93501:
	case 93502:
	case 93503:
	case 93504:
		mobID = 13;
		break;
	case 76532:
	case 76533:
		//
	case 93505:
	case 93506:
		mobID = 14;
		break;
	case 76534:
	case 76535:
		//
	case 93507:
	case 93508:
		mobID = 11;
		break;
	case 76536:
	case 76537:
		//
	case 93509:
	case 93510:
		mobID = 13;
		break;
	case 76538:
	case 76539:
		//
	case 93511:
	case 93512:
		mobID = 6;
		break;
	case 93513:
		//
	case 76540:
		mobID = 1;
		break;
	default:
		return;
	}
	if (mobID >= 10 && mobID <= 14)
	{
		pScale[0] = 0.2f;
		pScale[1] = 0.2f;
		pScale[2] = 0.2f;
	}
	else if (mobID >= 7 && mobID <= 9)
	{
		pScale[0] = 0.15f;
		pScale[1] = 0.15f;
		pScale[2] = 0.15f;
	}
	else
	{
		pScale[0] = 0.05f;
		pScale[1] = 0.05f;
		pScale[2] = 0.05f;
	}
	tFrameNum = mGDATA->mMOB_STELLAR[mobID - 1].GetTotalFrameNum(0);
	if (tFrameNum > 0)
	{
		memcpy(tMCoord, mDATA.aAction.aLocation, sizeof(tMCoord));
		if (bAvatarOnAnimal)
			tMCoord[1] = mDATA.aAction.aLocation[1] + 7.0f;

		pFrame = my.GetNewFrame(tFrameNum);
		mGDATA->mMOB_STELLAR[mobID - 1].DisplayMObject(tDrawSort, pFrame, tMCoord, tYAngle, 0, pScale);
	}
}

void AVATAR_OBJECT::DrawMobjectOnAnimal(int mobIdx, int tDrawSort, float tFrame, float* tCoord, float* tYAngle, BOOL tLoadSort)
{
	if (bAvatarOnAnimal)
		mGDATA->mMOB_002[mDATA.aPreviousTribe][mDATA.aGender][mobIdx].DisplayMObject(tDrawSort, tFrame, tCoord, tYAngle, tLoadSort);
	else
		mGDATA->mMOB_001[mDATA.aPreviousTribe][mDATA.aGender][mobIdx].DisplayMObject(tDrawSort, tFrame, tCoord, tYAngle, tLoadSort);
}

void AVATAR_OBJECT::DrawAvatarEffect(int tDrawSort, int tObjIndex, GMOTION* tMOTION, BOOL tLoadSort)
{
	int tFrameNum;
	float tMCoord[3] = { 0 }, tCoord[3] = { 0 }, tYAngle[3] = { 0 };
	D3DXMATRIX pOut, pM1, v15;
	int v40;

	tYAngle[0] = 0;
	tYAngle[1] = mDATA.aAction.aFront;
	tYAngle[2] = 0;
	memcpy(tCoord, mDATA.aAction.aLocation, sizeof(tCoord));
	memcpy(tMCoord, tCoord, sizeof(tMCoord));

	DrawItemSetEffect(tDrawSort, tMOTION);
	DrawRebirthEffect(tDrawSort, tMOTION);
	DrawHaloEffect(tDrawSort, tMOTION);
	if (mGAMEOPTION->mStellarEffect)
	{
		DrawStellarEffect(tDrawSort, tMOTION);
	}

	if (mEffect2[0].Valid)
		DrawMobjectOnAnimal(2, tDrawSort, mEffect2[0].Frame, tCoord, tYAngle, 0);

	if (mEffect2[1].Valid)
		DisplayMObject5(207, tDrawSort, mEffect2[1].Frame, tCoord, tYAngle, 0);

	if (mEffect2[2].Valid)
		DrawMobjectOnAnimal(456, tDrawSort, mEffect2[2].Frame, tCoord, tYAngle, 0);

	if (mEffect2[3].Valid)
		DrawMobjectOnAnimal(461, tDrawSort, mEffect2[3].Frame, tCoord, tYAngle, 0);

	if (mEffect2[4].Valid)
		DrawMobjectOnAnimal(463, tDrawSort, mEffect2[4].Frame, tCoord, tYAngle, 0);

	if (mEffect2[5].Valid)
		DrawMobjectOnAnimal(465, tDrawSort, mEffect2[5].Frame, tCoord, tYAngle, 0);

	if (bAvatarOnAnimal)
		tMCoord[1] = tCoord[1] + 7.0f;
	else
		tMCoord[1] = tCoord[1];

	if (mEffect2[6].Valid)
		DisplayMObject5(195, tDrawSort, mEffect2[6].Frame, tMCoord, tYAngle, 0);

	if (bHitratePillEffect == 1 || bDodgePillEffect == 1)
	{
		if (bHitratePillEffect == 1)
			DisplayMObject5(219, tDrawSort, fHitratePillEffect, tMCoord, tYAngle, 0);
		else
			DisplayMObject5(219, tDrawSort, fDodgePillEffect, tMCoord, tYAngle, 0);
	}
	if (mEffect2[7].Valid)
	{
		tCoord[0] = mDATA.aAction.aLocation[0];
		if (bAvatarOnAnimal)
			tCoord[1] = mDATA.aAction.aLocation[1] + 35.0f;
		else
			tCoord[1] = mDATA.aAction.aLocation[1] + 25.0f;
		tCoord[2] = mDATA.aAction.aLocation[2];
		DisplayMObject5(158, tDrawSort, mEffect2[7].Frame, tCoord, tYAngle, 0);
	}

	if (mDATA.aPShopState == 1)
	{
#ifndef USE_SHARE_PSHOP_MODEL
		float tPShopFlagAngle;
		tFrameNum = GetTotalFrameNum5(159, 0);
		if (tFrameNum > 0)
		{
			tPShopFlagAngle = mDATA.aAction.aFront + 0.0f;
			if (tPShopFlagAngle > 360.0f)
				tPShopFlagAngle = tPShopFlagAngle - 360.0f;
			D3DXMatrixTranslation(&pOut, mDATA.aAction.aLocation[0], 0.0f, mDATA.aAction.aLocation[2]);
			D3DXMatrixRotationY(&pM1, tPShopFlagAngle * D3DXToRadian(1.0f));
			D3DXMatrixMultiply(&v15, &pM1, &pOut);
			tCoord[0] = 0.0f;
			tCoord[1] = 0.0f;
			tCoord[2] = 5.0f;
			tYAngle[0] = 0.0f;
			tYAngle[1] = mDATA.aAction.aFront;
			tYAngle[2] = 0.0f;
			D3DXVec3TransformCoord((D3DXVECTOR3*)tCoord, (D3DXVECTOR3*)tCoord, &v15);
			if (mGDATA->mZONE.mWORLD.GetYCoord(tCoord[0], tCoord[2], &tCoord[1], 1, mDATA.aAction.aLocation[1] + mHeightForCulling, 0, 0))
			{
				switch (mDATA.aTribe)
				{
				case 0:
				case 1:
				case 2:
				case 3:
					DisplayMObject5(159 + mDATA.aTribe, tDrawSort, my.GetNewFrame(tFrameNum), tCoord, tYAngle, 0);
					break;
				}
			}
		}
#endif
	}

	if (mDATA.mTargetState == 1)
		DisplayMObject5(106, tDrawSort, mTargetFrame, tCoord, tYAngle, 0);

	if (mDATA.aUniqueSkillNumber > 0)
	{
		v40 = -1;
		switch (mDATA.aUniqueSkillNumber)
		{
		case 91393:
		case 91397:
		case 91401:
			v40 = 242;
			break;
		case 91394:
		case 91398:
		case 91402:
			v40 = 243;
			break;
		case 91395:
		case 91399:
		case 91403:
			v40 = 244;
			break;
		case 91396:
		case 91400:
		case 91404:
			v40 = 245;
			break;
		}
		if (v40 != -1)
		{
			tFrameNum = GetTotalFrameNum5(v40, 0);
			if (tFrameNum > 0)
			{
				DisplayMObject5(v40, tDrawSort, my.GetNewFrame(tFrameNum), tCoord, tYAngle, 0);
			}
		}
	}
}

void AVATAR_OBJECT::DrawFlagSymbol(int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort, ITEM_INFO* tEquip[MAX_EQUIP_SLOT_NUM])
{
	int i, tLegendarySet, tTribeRole;
	int tFrameNum;
	GMOTION* tSymbolMotion;
	float tCoord[3] = { 0 }, tYAngle[3] = { 0 }, tMCoord[3] = { 0 };
	int tSymbolId = -1;
	int t28CLEffect = -1;
	int t28CapeEffect = -1;

	if (mMAIN->mMainMode != 6)
		return;

	tCoord[0] = mDATA.aAction.aLocation[0];
	tCoord[1] = mDATA.aAction.aLocation[1];
	tCoord[2] = mDATA.aAction.aLocation[2];
	if (bAvatarOnAnimal)
		tCoord[1] += 27.0f;
	else
		tCoord[1] += 21.0f;
	if (!mDATA.aGender)
		tCoord[1] = tCoord[1] + 1.0f;

	tYAngle[0] = 0.0f;
	tYAngle[1] = mDATA.aAction.aFront;
	tYAngle[2] = 0.0f;

	tTribeRole = mPLAY->ReturnTribeRole(mDATA.aName, mDATA.aTribe);
	if (tTribeRole == 1)
	{
		tSymbolId = 0;
		t28CLEffect = 254;
	}
	else if (tTribeRole == 2)
	{
		tSymbolId = 1;
		t28CLEffect = 255;
	}
#ifndef USE_GUILD_LOGO
	else if (mDATA.aGuildMarkEffect == 1)
	{
		TW2AddIn::TEXTURE_FOR_GXD* tGuildMark;
		tGuildMark = mGUILDUI->LoadMark(mDATA.aGuildName);
		if (tGuildMark)
		{
			if (mDATA.aTribe == 3)
			{
				GSOBJECT::DisplaySObject(&mGDATA->nFLAG[mDATA.aPreviousTribe][mDATA.aGender][2 * mDATA.aGuildRole], tDrawSort, mDATA.aAction.aFrame, mDATA.aAction.aLocation, mDATA.aAction.aFront, mHeightForCulling, tMOTION, tLoadSort);
				GSOBJECT::DisplaySObjectForEffect(&mGDATA->nFLAG[mDATA.aPreviousTribe][mDATA.aGender][2 * mDATA.aGuildRole + 1], tDrawSort, tGuildMark, mDATA.aAction.aFrame, mDATA.aAction.aLocation, mDATA.aAction.aFront, mHeightForCulling, tMOTION, tLoadSort);
			}
			else
			{
				GSOBJECT::DisplaySObject(&mGDATA->mFLAG[mDATA.aPreviousTribe][mDATA.aGender][2 * mDATA.aGuildRole], tDrawSort, mDATA.aAction.aFrame, mDATA.aAction.aLocation, mDATA.aAction.aFront, mHeightForCulling, tMOTION, tLoadSort);
				GSOBJECT::DisplaySObjectForEffect(&mGDATA->mFLAG[mDATA.aPreviousTribe][mDATA.aGender][2 * mDATA.aGuildRole + 1], tDrawSort, tGuildMark, mDATA.aAction.aFrame, mDATA.aAction.aLocation, mDATA.aAction.aFront, mHeightForCulling, tMOTION, tLoadSort);
			}
			tSymbolId = -1;
		}
	}
#endif
	if (tSymbolId != -1)
	{
		GSOBJECT
			* tSymbol1, //head
			* tSymbol2; //back

		tSymbolMotion = &mGDATA->nSYMBOL_MOTION[mDATA.aPreviousTribe][mDATA.aGender];
		if (mDATA.aTribe == 3)
		{
			tSymbol1 = &mGDATA->nSYMBOL1[mDATA.aPreviousTribe][mDATA.aGender][tSymbolId];
			tSymbol2 = &mGDATA->nSYMBOL2[mDATA.aPreviousTribe][mDATA.aGender][tSymbolId];
		}
		else
		{
			tSymbol1 = &mGDATA->mSYMBOL1[mDATA.aPreviousTribe][mDATA.aGender][tSymbolId];
			tSymbol2 = &mGDATA->mSYMBOL2[mDATA.aPreviousTribe][mDATA.aGender][tSymbolId];
		}

		float ff[3] = { 0.50f, 0.50f, 0.50f };
		tSymbol2->DisplaySObject(tDrawSort, mDATA.aAction.aFrame, mDATA.aAction.aLocation, mDATA.aAction.aFront, mHeightForCulling, tMOTION, tLoadSort);
		tFrameNum = tSymbolMotion->GetTotalFrameNum(tLoadSort);
		if (tFrameNum > 0)
		{
			tSymbol1->DisplaySObject(tDrawSort, my.GetNewFrame(tFrameNum), tCoord, mDATA.aAction.aFront, 10.0f, tSymbolMotion, tLoadSort, ff);
		}
		if (t28CLEffect && mDATA.aLifeValue)
		{
			tFrameNum = GetTotalFrameNum5(t28CLEffect, tLoadSort);
			if (tFrameNum > 0)
			{
				memcpy(tMCoord, mDATA.aAction.aLocation, sizeof(tMCoord));
				if (bAvatarOnAnimal)
					tMCoord[1] += 7.0f;
				DisplayMObject5(t28CLEffect, tDrawSort, my.GetNewFrame(tFrameNum), tMCoord, tYAngle, tLoadSort);
			}
		}
	}

	if (mDATA.aLifeValue)
	{
		if (tEquip[1] && tEquip[1]->iIndex == 94100)
		{
			t28CapeEffect = 260;
			tFrameNum = GetTotalFrameNum5(t28CapeEffect, tLoadSort);
			if (tFrameNum > 0)
			{
				memcpy(tMCoord, mDATA.aAction.aLocation, sizeof(tMCoord));
				if (bAvatarOnAnimal)
					tMCoord[1] += 7.0f;
				DisplayMObject5(t28CapeEffect, tDrawSort, my.GetNewFrame(tFrameNum), tMCoord, tYAngle, tLoadSort);
			}
		}
	}

	tLegendarySet = 0;
	for (i = 0; i < MAX_EQUIP_SLOT_NUM; i++)
	{
		int sort = mUTIL->ReturnItemSort2(tEquip[i]);
		if (tEquip[i] && (i == EAMULET || i == EARMOR || i == EGLOVES || i == ERING || i == EBOOTS || i == EWEAPON) && (sort == 1 || sort == 4))
			tLegendarySet++;
	}
	if (tLegendarySet == 6)
		mGDATA->nNEWSYMBOL[mDATA.aPreviousTribe][mDATA.aGender][0].DisplaySObject(tDrawSort, mDATA.aAction.aFrame, mDATA.aAction.aLocation, mDATA.aAction.aFront, mHeightForCulling, tMOTION, tLoadSort);

	if (mDATA.aSpecialState == 1)
		mGDATA->mGMHAT[mDATA.aPreviousTribe][mDATA.aGender][0].DisplaySObject(tDrawSort, mDATA.aAction.aFrame, mDATA.aAction.aLocation, mDATA.aAction.aFront, mHeightForCulling, tMOTION, tLoadSort);
}

void AVATAR_OBJECT::DrawWarMode(int tDrawSort, GMOTION* tMOTION, BOOL tLoadSort, ITEM_INFO* tEquip[MAX_EQUIP_SLOT_NUM])
{
	int aPreviousTribe = mDATA.aPreviousTribe;
	int aTribe = mDATA.aTribe;
	int aGender = mDATA.aGender;
	int aHairType = mDATA.aHeadType;
	int aFaceType = mDATA.aFaceType;
	float aFrame = mDATA.aAction.aFrame;
	float* aLocation = mDATA.aAction.aLocation;
	float aFront = mDATA.aAction.aFront;
	GSOBJECT* wmBody, * wmWeapon;
	wmBody = wmWeapon = NULL;

	wmBody = &mGDATA->mWARMODE[aPreviousTribe][aGender][0];
	wmBody = &mGDATA->mWARMODE[aPreviousTribe][aGender][1];
	wmBody = &mGDATA->mWARMODE[aPreviousTribe][aGender][2];

	if (mGAMEOPTION->mWarMode == 1)
		if (aTribe == 3)
			wmBody = &mGDATA->nWARMODE[aPreviousTribe][aGender][0];
		else if (mGAMEOPTION->mWarMode == 2)
			if (aTribe == 3)
				wmBody = &mGDATA->nWARMODE[aPreviousTribe][aGender][1];
			else if (mGAMEOPTION->mWarMode == 3)
				if (aTribe == 3)
					wmBody = &mGDATA->nWARMODE[aPreviousTribe][aGender][2];

	if (tEquip[7])
	{
		int wType = -1;
		switch (tEquip[7]->iSort)
		{
		case 13:
		case 16:
		case 19:
			wType = 3;
			break;
		case 14:
		case 17:
		case 20:
			wType = 4;
			break;
		case 15:
		case 18:
		case 21:
			wType = 5;
			break;
		}
		if (wType)
		{
			if (aTribe == aPreviousTribe)
				wmWeapon = &mGDATA->mWARMODE[aPreviousTribe][aGender][wType];
			else
				wmWeapon = &mGDATA->nWARMODE[aPreviousTribe][aGender][wType];
		}
	}
	if (wmBody) { wmBody->DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, 1); }
	if (wmWeapon) { wmWeapon->DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, 1); }
}

void AVATAR_OBJECT::Init(void)
{
	mCheckValidState = FALSE;
	mTargetFrame = 0.0f;
	mUpdateTimeForRageTime = 0.0f;
	mUpdateTime3 = 0.0f;
}

void AVATAR_OBJECT::Free(void)
{
	mCheckValidState = FALSE;
}

void AVATAR_OBJECT::PlayActionSound(int tObjIndex)
{
	GSOUND* v2; // eax
	GSOUND* v3; // eax
	int v4; // [esp+0h] [ebp-14h]
	int v5; // [esp+4h] [ebp-10h]
	int v6; // [esp+8h] [ebp-Ch]
	int v7; // [esp+Ch] [ebp-8h]

	if (!mCheckValidState || !mDATA.aVisibleState)
		return;
	if (mDATA.aAction.aSort != 2)
	{
		if (tObjIndex)
		{
			if (mDATA.aAnimalAbsorbState)
				v3 = mGDATA->ReturnCharacterSound(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, 0);
			else
				v3 = mGDATA->ReturnCharacterSound(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber);
			GSOUND::Play3(v3, mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
		}
		else
		{
			if (mDATA.aAnimalAbsorbState)
				v2 = mGDATA->ReturnCharacterSound(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, 0);
			else
				v2 = mGDATA->ReturnCharacterSound(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber);
			v2->Play2();
		}
		return;
	}
	if (tObjIndex)
		return;
	if (bAvatarOnAnimal)
	{
		if (mDeathTick)
		{
			v4 = mDATA.aAnimalNumber;
			if (v4 > 1301)
			{
				if (v4 <= 1936)
				{
					if (v4 >= 1917)
					{
					LABEL_195:
						if (mDATA.aAction.aFrame < 10.0f || mDATA.aAction.aFrame >= 12.0f)
							mDeathTick = 0;
					}
					else
					{
						switch (v4)
						{
						case 1302:
						case 1305:
						case 1308:
							goto LABEL_191;
						case 1303:
						case 1306:
						case 1309:
							goto LABEL_195;
						case 1304:
						case 1307:
							goto LABEL_187;
						case 1313:
						case 1314:
						case 1315:
							goto LABEL_199;
						case 1317:
						case 1318:
						case 1319:
							goto LABEL_203;
						case 1320:
						case 1321:
						case 1322:
							goto LABEL_207;
						case 1323:
						case 1324:
						case 1325:
						case 1339:
						case 1340:
						case 1341:
							goto LABEL_211;
						case 1326:
						case 1327:
						case 1328:
						case 1329:
						case 1330:
						case 1331:
						case 1332:
						case 1333:
						case 1334:
						case 1335:
						case 1336:
						case 1337:
						case 1338:
							goto LABEL_215;
						default:
							return;
						}
					}
					return;
				}
				if (v4 > 17044)
				{
					switch (v4)
					{
					case 17045:
					LABEL_191:
						if (mDATA.aAction.aFrame < 10.0f || mDATA.aAction.aFrame >= 12.0f)
							mDeathTick = 0;
						break;
					case 17046:
						goto LABEL_195;
					case 17047:
					LABEL_199:
						if (mDATA.aAction.aFrame < 10.0f || mDATA.aAction.aFrame >= 12.0f)
							mDeathTick = 0;
						break;
					case 17048:
					LABEL_203:
						if (mDATA.aAction.aFrame < 10.0f || mDATA.aAction.aFrame >= 12.0f)
							mDeathTick = 0;
						break;
					case 17049:
					case 17058:
					LABEL_207:
						if (mDATA.aAction.aFrame < 10.0f || mDATA.aAction.aFrame >= 12.0f)
							mDeathTick = 0;
						break;
					case 17050:
					LABEL_211:
						if (mDATA.aAction.aFrame < 10.0f || mDATA.aAction.aFrame >= 12.0f)
							mDeathTick = 0;
						break;
					case 17051:
					case 17059:
					case 17060:
					case 17061:
					LABEL_215:
						if (mDATA.aAction.aFrame < 10.0f || mDATA.aAction.aFrame >= 12.0f)
							mDeathTick = 0;
						break;
					default:
						return;
					}
					return;
				}
				if (v4 != 17044)
				{
					if (v4 > 2441)
					{
						if (v4 != 7011)
							return;
					}
					else if (v4 < 2422)
					{
						switch (v4)
						{
						case 2266:
						case 2267:
						case 2268:
						case 2269:
						case 2270:
						case 2271:
						case 2272:
						case 2273:
						case 2274:
						case 2275:
						case 2276:
						case 2277:
						case 2278:
						case 2279:
						case 2280:
						case 2281:
						case 2282:
						case 2283:
						case 2284:
						case 2285:
						case 2316:
						case 2317:
							goto LABEL_187;
						default:
							return;
						}
						return;
					}
				}
			}
			else if (v4 != 1301)
			{
				if (v4 > 814)
				{
					switch (v4)
					{
					case 815:
						goto LABEL_211;
					case 816:
						goto LABEL_215;
					case 817:
						goto LABEL_195;
					case 818:
						goto LABEL_203;
					case 819:
						goto LABEL_191;
					case 820:
						goto LABEL_199;
					case 821:
						goto LABEL_207;
					default:
						return;
					}
					return;
				}
				if (v4 != 814 && v4 != 559)
					return;
			}
		LABEL_187:
			if (mDATA.aAction.aFrame < 10.0f || mDATA.aAction.aFrame >= 12.0f)
				mDeathTick = 0;
			return;
		}
		v5 = mDATA.aAnimalNumber;
		if (v5 > 1301)
		{
			if (v5 <= 1936)
			{
				if (v5 < 1917)
				{
					switch (v5)
					{
					case 1302:
					case 1305:
					case 1308:
						goto LABEL_140;
					case 1303:
					case 1306:
					case 1309:
					case 1316:
						goto LABEL_144;
					case 1304:
					case 1307:
						goto LABEL_136;
					case 1313:
					case 1314:
					case 1315:
						goto LABEL_148;
					case 1317:
					case 1318:
					case 1319:
						goto LABEL_152;
					case 1320:
					case 1321:
					case 1322:
						goto LABEL_156;
					case 1323:
					case 1324:
					case 1325:
					case 1339:
					case 1340:
					case 1341:
						goto LABEL_160;
					case 1326:
					case 1327:
					case 1328:
					case 1329:
					case 1330:
					case 1331:
					case 1332:
					case 1333:
					case 1334:
					case 1335:
					case 1336:
					case 1337:
					case 1338:
						goto LABEL_164;
					default:
						return;
					}
					return;
				}
				goto LABEL_144;
			}
			if (v5 > 17044)
			{
				switch (v5)
				{
				case 17045:
				LABEL_140:
					if (mDATA.aAction.aFrame >= 10.0f && mDATA.aAction.aFrame < 12.0f)
					{
						mDeathTick = 1;
						mGDATA->mSOUND_05[354].Play2();
					}
					break;
				case 17046:
					goto LABEL_144;
				case 17047:
				LABEL_148:
					if (mDATA.aAction.aFrame >= 10.0f && mDATA.aAction.aFrame < 12.0f)
					{
						mDeathTick = 1;
						mGDATA->mSOUND_05[371].Play2();
					}
					break;
				case 17048:
				LABEL_152:
					if (mDATA.aAction.aFrame >= 10.0f && mDATA.aAction.aFrame < 12.0f)
					{
						mDeathTick = 1;
						mGDATA->mSOUND_05[394].Play2();
					}
					break;
				case 17049:
				case 17058:
				LABEL_156:
					if (mDATA.aAction.aFrame >= 10.0f && mDATA.aAction.aFrame < 12.0f)
					{
						mDeathTick = 1;
						mGDATA->mSOUND_05[395].Play2();
					}
					break;
				case 17050:
				LABEL_160:
					if (mDATA.aAction.aFrame >= 10.0f && mDATA.aAction.aFrame < 12.0f)
					{
						mDeathTick = 1;
						mGDATA->mSOUND_05[343].Play2();
					}
					break;
				case 17051:
				case 17059:
				case 17060:
				case 17061:
				LABEL_164:
					if (mDATA.aAction.aFrame >= 10.0f && mDATA.aAction.aFrame < 12.0f)
					{
						mDeathTick = 1;
						mGDATA->mSOUND_05[353].Play2();
					}
					break;
				default:
					return;
				}
				return;
			}
			if (v5 != 17044)
			{
				if (v5 > 2441)
				{
					if (v5 != 7011)
						return;
				}
				else if (v5 < 2422)
				{
					switch (v5)
					{
					case 2266:
					case 2267:
					case 2268:
					case 2269:
					case 2270:
					case 2271:
					case 2272:
					case 2273:
					case 2274:
					case 2275:
					case 2276:
					case 2277:
					case 2278:
					case 2279:
					case 2280:
					case 2281:
					case 2282:
					case 2283:
					case 2284:
					case 2285:
					case 2316:
					case 2317:
						goto LABEL_136;
					default:
						return;
					}
					return;
				}
			}
		}
		else if (v5 != 1301)
		{
			if (v5 > 814)
			{
				switch (v5)
				{
				case 815:
					goto LABEL_160;
				case 816:
					goto LABEL_164;
				case 817:
					goto LABEL_144;
				case 818:
					goto LABEL_152;
				case 819:
					goto LABEL_140;
				case 820:
					goto LABEL_148;
				case 821:
					goto LABEL_156;
				default:
					return;
				}
				return;
			}
			if (v5 != 814)
			{
				if (v5 < 510)
					return;
				if (v5 > 511)
				{
					if (v5 != 559)
						return;
					goto LABEL_136;
				}
			LABEL_144:
				if (mDATA.aAction.aFrame >= 10.0f && mDATA.aAction.aFrame < 12.0f)
				{
					mDeathTick = 1;
					mGDATA->mSOUND_05[355].Play2();
				}
				return;
			}
		}
	LABEL_136:
		if (mDATA.aAction.aFrame >= 10.0f && mDATA.aAction.aFrame < 12.0f)
		{
			mDeathTick = 1;
			mGDATA->mSOUND_05[353].Play2();
		}
		return;
	}
	if (mDeathTick)
	{
		v6 = mDATA.aPreviousTribe;
		if (v6)
		{
			if (v6 == 1)
			{
				if (mDATA.aGender)
				{
					if (mDATA.aAction.aFrame < 2.0f || mDATA.aAction.aFrame >= 12.0f)
					{
						if (mDATA.aAction.aFrame >= 14.0f && mDATA.aAction.aFrame <= 24.0f)
							mDeathTick = 0;
					}
					else
					{
						mDeathTick = 0;
					}
				}
				else if (mDATA.aAction.aFrame < 2.0f || mDATA.aAction.aFrame >= 12.0f)
				{
					if (mDATA.aAction.aFrame >= 14.0f && mDATA.aAction.aFrame <= 24.0f)
						mDeathTick = 0;
				}
				else
				{
					mDeathTick = 0;
				}
			}
			else if (v6 == 2)
			{
				if (mDATA.aGender)
				{
					if (mDATA.aAction.aFrame < 2.0f || mDATA.aAction.aFrame >= 13.0f)
					{
						if (mDATA.aAction.aFrame >= 15.0f && mDATA.aAction.aFrame <= 25.0f)
							mDeathTick = 0;
					}
					else
					{
						mDeathTick = 0;
					}
				}
				else if (mDATA.aAction.aFrame < 0.0f || mDATA.aAction.aFrame >= 7.0f)
				{
					if (mDATA.aAction.aFrame < 9.0f || mDATA.aAction.aFrame >= 21.0f)
					{
						if (mDATA.aAction.aFrame >= 23.0f && mDATA.aAction.aFrame <= 28.0f)
							mDeathTick = 0;
					}
					else
					{
						mDeathTick = 0;
					}
				}
				else
				{
					mDeathTick = 0;
				}
			}
		}
		else if (mDATA.aGender)
		{
			if (mDATA.aAction.aFrame < 2.0f || mDATA.aAction.aFrame >= 13.0f)
			{
				if (mDATA.aAction.aFrame >= 15.0f && mDATA.aAction.aFrame <= 25.0f)
					mDeathTick = 0;
			}
			else
			{
				mDeathTick = 0;
			}
		}
		else if (mDATA.aAction.aFrame < 2.0f || mDATA.aAction.aFrame >= 13.0f)
		{
			if (mDATA.aAction.aFrame >= 15.0f && mDATA.aAction.aFrame <= 25.0f)
				mDeathTick = 0;
		}
		else
		{
			mDeathTick = 0;
		}
	}
	else
	{
		v7 = mDATA.aPreviousTribe;
		if (v7)
		{
			if (v7 == 1)
			{
				if (mDATA.aGender)
				{
					if (mDATA.aAction.aFrame >= 0.0f && mDATA.aAction.aFrame < 2.0f)
						goto LABEL_58;
					if (mDATA.aAction.aFrame >= 12.0f && mDATA.aAction.aFrame < 14.0f)
					{
						mDeathTick = 1;
						mGDATA->mSOUND_05[25].Play2();
					}
				}
				else
				{
					if (mDATA.aAction.aFrame >= 0.0f && mDATA.aAction.aFrame < 2.0f)
						goto LABEL_58;
					if (mDATA.aAction.aFrame >= 12.0f && mDATA.aAction.aFrame < 14.0f)
					{
						mDeathTick = 1;
						mGDATA->mSOUND_05[25].Play2();
					}
				}
			}
			else
			{
				if (v7 != 2)
					return;
				if (!mDATA.aGender)
				{
					if (mDATA.aAction.aFrame < 7.0f || mDATA.aAction.aFrame >= 9.0f)
					{
						if (mDATA.aAction.aFrame >= 21.0f && mDATA.aAction.aFrame < 23.0f)
						{
							mDeathTick = 1;
							mGDATA->mSOUND_05[25].Play2();
						}
						return;
					}
				LABEL_58:
					mDeathTick = 1;
					mGDATA->mSOUND_05[25].Play2();
					return;
				}
				if (mDATA.aAction.aFrame >= 0.0f && mDATA.aAction.aFrame < 2.0f)
					goto LABEL_58;
				if (mDATA.aAction.aFrame >= 13.0f && mDATA.aAction.aFrame < 15.0f)
				{
					mDeathTick = 1;
					mGDATA->mSOUND_05[25].Play2();
				}
			}
		}
		else if (mDATA.aGender)
		{
			if (mDATA.aAction.aFrame >= 0.0f && mDATA.aAction.aFrame < 2.0f)
				goto LABEL_58;
			if (mDATA.aAction.aFrame >= 13.0f && mDATA.aAction.aFrame < 15.0f)
			{
				mDeathTick = 1;
				mGDATA->mSOUND_05[25].Play2();
			}
		}
		else
		{
			if (mDATA.aAction.aFrame >= 0.0f && mDATA.aAction.aFrame < 2.0f)
				goto LABEL_58;
			if (mDATA.aAction.aFrame >= 13.0f && mDATA.aAction.aFrame < 15.0f)
			{
				mDeathTick = 1;
				mGDATA->mSOUND_05[25].Play2();
			}
		}
	}
}

void AVATAR_OBJECT::Draw(int tDrawSort, int tObjIndex, float dTime)
{
	//    D3DXMATRIX v15;
	//    GMOBJECT* tRebirthEffect;
	//    GMOBJECT* tSetEffect;
	//    GMOTION* tSymbolMotion;
	//    float pFrame;
	//    float tCoord[3];
	//    float tL[3];
#ifndef USE_GUILD_LOGO
	TW2AddIn::TEXTURE_FOR_GXD* tGuildMark;
#endif
	//    int tGukjinSet;
	float tA[3] = { 0 }, tL[3] = { 0 };
	int tIsValue = 0;
	int tReinforcement = 0;
	int tLastSet = 0;
	//    int v40;
	int tCostumeIdx = -1;
	//    int a4;
	//    int tTribeRole;
	//    int tFrameNum;
	//    float tPShopFlagAngle;
	//    D3DXMATRIX pOut;
	//    D3DXMATRIX pM1;
	//    float tMCoord[3];
	//    float tMAngle[3];
	//    float tYAngle[3];
	ITEM_INFO* tEquip[MAX_EQUIP_SLOT_NUM] = { 0 };
	GMOTION* tMOTION = NULL;
	BOOL tLoadSort = tObjIndex == 0;

	if (!mCheckValidState || tDrawSort < 1 || tDrawSort > 2 || !mDATA.aVisibleState || !mUTIL->CheckPossibleDrawMeWithCamera(mDATA.aAction.aLocation, 20.0f))
	{
		return;
	}

#ifdef USE_SHARE_PSHOP_MODEL
	if (mDATA.aPShopState == 1)
	{
		CreateShareProxyShop(mDATA.aPShopName, mDATA.aAction.aLocation, mDATA.aAction.aFront);
		DrawShareProxyShop(tDrawSort, dTime6);
		return;
	}
#endif

	bAvatarOnAnimal = FALSE;
	if (mDATA.aAnimalNumber && !mDATA.aAnimalAbsorbState)
	{
		DrawAnimal(tDrawSort, tLoadSort);
		bAvatarOnAnimal = TRUE;
	}

	int aPreviousTribe = mDATA.aPreviousTribe;
	int aTribe = mDATA.aTribe;
	int aGender = mDATA.aGender;
	int aHeadType = mDATA.aHeadType;
	int aFaceType = mDATA.aFaceType;
	float aFrame = mDATA.aAction.aFrame;
	float* aLocation = mDATA.aAction.aLocation;
	float aFront = mDATA.aAction.aFront;
	int aSpecialState = mDATA.aSpecialState;
	int aCostumeNumber = mDATA.aCostumeNumber;
	BOOL tDrawDeco1 = TRUE;

	//LoadCostumeJson();
	//if (mJson.valid)
	//{
	//    mDATA.aCostumeNumber = aCostumeNumber = mJson.costumeid;
	//    mDATA.aTribe = aTribe = mJson.tribe;
	//    mDATA.aPreviousTribe = aPreviousTribe = mJson.ptribe;
	//    mDATA.aGender = aGender = mJson.gender;
	//}

	tCostumeIdx = -1;
	if (aCostumeNumber > 0 && !mDATA.aCostumeState)
	{
		tCostumeIdx = GetCostumeIdx(aCostumeNumber);
	}

	for (int i = 0; i < MAX_EQUIP_SLOT_NUM; i++)
		tEquip[i] = mITEM->Search(mDATA.aEquipForView[i][0]);

	tMOTION = mGDATA->ReturnCharacterMotion(aPreviousTribe, aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, mDATA.aAnimalAbsorbState);

	switch (mMYINFO->mPresentZoneNumber)
	{
	case 270:
	case 271:
	case 272:
	case 273:
	case 274:
	{
		int btFlag = mDATA.aBattleTeam == 1 ? 6 : 7;
		mGDATA->mFLAG[aPreviousTribe][aGender][btFlag].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);
	}
	break;
	}

	if (mGAMEOPTION->mWarMode == 0 || mMAIN->mMainMode == 4 && tObjIndex == 0)
	{
		ITEM_INFO* tCape = tEquip[1];
		ITEM_INFO* tArmor = tEquip[2];
		ITEM_INFO* tBoot = tEquip[5];
		ITEM_INFO* tWeapon = tEquip[7];
		ITEM_INFO* tPet = tEquip[8];

		if (tPet)
		{
			DrawPet(tPet, tDrawSort, tObjIndex, tLoadSort);
		}
		if (aTribe == 3 && tCostumeIdx == -1)
		{
			if (tArmor && aGender == 1)
			{
				if (tArmor->iDataNumber3D != 37 && tArmor->iDataNumber3D != 39)
					mGDATA->nHAT[aPreviousTribe][aGender][0].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);
			}
			else
			{
				mGDATA->nHAT[aPreviousTribe][aGender][0].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);
			}
		}

		BOOL tDrawHair = FALSE, tDrawFace = FALSE;
		int t28Deco1 = -1;

		if (tCostumeIdx < 100)
		{
			if (aSpecialState != 1)
			{
				if (tArmor && aGender == 1)
				{
					if (tArmor->iDataNumber3D != 37 && tArmor->iDataNumber3D != 39)
						tDrawHair = TRUE;
				}
				else if (tCostumeIdx == 27 && aGender == 0)
				{
				}
				else
				{
					tDrawHair = TRUE;
				}
				if (tCostumeIdx == 3)
				{
					tDrawHair = FALSE;
				}
			}
			tDrawFace = TRUE;
		}
		else
		{
			Costume28DrawType(tCostumeIdx, aTribe, aPreviousTribe, aGender, &tDrawHair, &tDrawFace, &tDrawDeco1, &t28Deco1);
		}

#ifdef LNW33
		if (tCostumeIdx <= 117)
		{
			if (IsSunglasses28(mDATA.aEquipForView[9][0]))
			{
				tDrawDeco1 = FALSE;
				t28Deco1 = 18;
			}
			else if (IsAnonymousMask(mDATA.aEquipForView[9][0]))
			{
				tDrawDeco1 = FALSE;
				t28Deco1 = 19;
			}
		}
#endif

		if (tDrawHair)
			mGDATA->mHAIR[aPreviousTribe][aGender][aHeadType].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);

		if (tDrawFace)
			mGDATA->mFACE[aPreviousTribe][aGender][aFaceType].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);

		if (tCostumeIdx == -1)
		{
			if (tArmor)
			{
				if (tArmor->iIndex == 77003 || tArmor->iIndex == 77011 || tArmor->iIndex == 77019)
				{
					//if (aTribe == 3 && mGDATA->nBODY[aPreviousTribe][aGender][tArmor->iDataNumber3D].Load(1))
					//	mGDATA->nBODY[aPreviousTribe][aGender][tArmor->iDataNumber3D].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);
					//else
					mGDATA->mBODY_GXCW[aPreviousTribe][aGender][tArmor->iDataNumber3D].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);
				}
				else
				{
					if (aTribe == 3 && mGDATA->nBODY[aPreviousTribe][aGender][tArmor->iDataNumber3D].Load(1))
						mGDATA->nBODY[aPreviousTribe][aGender][tArmor->iDataNumber3D].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);
					else
						mGDATA->mBODY[aPreviousTribe][aGender][tArmor->iDataNumber3D].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);
				}
			}
			else
			{
				mGDATA->mBODY[aPreviousTribe][aGender][0].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);
			}
			if (tBoot)
			{
				if (tBoot->iIndex == 77004 || tBoot->iIndex == 77012 || tBoot->iIndex == 77020)
				{
					mGDATA->mFOOT_GXCW[aPreviousTribe][aGender][tBoot->iDataNumber3D].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);
				}
				else
				{
					if (aTribe == 3 && mGDATA->nFOOT[aPreviousTribe][aGender][tBoot->iDataNumber3D].Load(1))
						mGDATA->nFOOT[aPreviousTribe][aGender][tBoot->iDataNumber3D].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);
					else
						mGDATA->mFOOT[aPreviousTribe][aGender][tBoot->iDataNumber3D].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);
				}
			}
			else
			{
				mGDATA->mFOOT[aPreviousTribe][aGender][0].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);
			}
		}
		else
		{
			mGDATA->DrawCostume(this, tCostumeIdx, tDrawSort, mHeightForCulling, tMOTION, tLoadSort);
		}
		DrawAvatarDeco(tDrawSort, tMOTION, tLoadSort, tCostumeIdx, tDrawDeco1, t28Deco1);

		if (tWeapon)
		{
			tReinforcement = -1;
			tIsValue = mUTIL->ReturnISValue(mDATA.aEquipForView[7][1]);
			GetEnchantValue(tEquip[7], mDATA.aEquipForView[7][1], &tIsValue, &tReinforcement, &tLastSet);

			switch (tWeapon->iSort)
			{
			case ISWORD:
			case IKATANA:
			case ILBLADE:
				if (tWeapon->iIndex == 77000 || tWeapon->iIndex == 77009 || tWeapon->iIndex == 77016)
				{
					mGDATA->mWEAPON1_GXCW[aPreviousTribe][aGender][tWeapon->iDataNumber3D - 1].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);
				}
				else
				{
					mGDATA->mWEAPON1[aPreviousTribe][aGender][tWeapon->iDataNumber3D - 1].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);
				}
				break;
			case IBLADE:
			case IDBLADE:
			case ISPEAR:
				if (tWeapon->iIndex == 77001 || tWeapon->iIndex == 77008 || tWeapon->iIndex == 77017)
				{
					mGDATA->mWEAPON2_GXCW[aPreviousTribe][aGender][tWeapon->iDataNumber3D - 1].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);
				}
				else
				{
					mGDATA->mWEAPON2[aPreviousTribe][aGender][tWeapon->iDataNumber3D - 1].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);
				}
				break;
			case IMARBLE:
			case ILUTE:
			case ISCEPTER:
				if (tWeapon->iIndex == 77002 || tWeapon->iIndex == 77010 || tWeapon->iIndex == 77018)
				{
					mGDATA->mWEAPON3_GXCW[aPreviousTribe][aGender][tWeapon->iDataNumber3D - 1].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);
				}
				else
				{
					mGDATA->mWEAPON3[aPreviousTribe][aGender][tWeapon->iDataNumber3D - 1].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);
				}
				if (aPreviousTribe == 0)
				{
					memset(tA, 0, 12);
					mGDATA->mOBJCOORD[aPreviousTribe][aGender][0].GetSObjectCoord(2, tL, aFrame, aLocation, aFront, tMOTION, 0);
					DisplayMObject5(27, tDrawSort, 0.0f, tL, tA, 0);
					mGDATA->mOBJCOORD[aPreviousTribe][aGender][0].GetSObjectCoord(3, tL, aFrame, aLocation, aFront, tMOTION, 0);
					DisplayMObject5(27, tDrawSort, 0.0f, tL, tA, 0);
				}
				else if (aPreviousTribe == 2)
				{
					memset(tA, 0, 12);
					mGDATA->mOBJCOORD[aPreviousTribe][aGender][0].GetSObjectCoord(2, tL, aFrame, aLocation, aFront, tMOTION, 0);
					DisplayMObject5(28, tDrawSort, 0.0f, tL, tA, 0);
				}
				break;
			}
			if (tLastSet != -1)
			{
				if (tReinforcement != -1)
				{
					mGDATA->mENCHANT[aPreviousTribe][aGender][tWeapon->iType - 1][tWeapon->iSort - 1][tReinforcement].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);
				}
			}
			else
			{
				if (tReinforcement != -1)
				{
					if (tWeapon->iCheckSetItem == 3 || tIsValue <= 50)
					{
						mGDATA->mENCHANT[aPreviousTribe][aGender][tWeapon->iType - 1][tWeapon->iSort - 1][tReinforcement].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);
#ifdef LNW33
						if (tWeapon->iType == IELITE && tIsValue >= 41)
						{
							if (mGAMEOPTION->mEnchantEffect == 1)
							DrawWLightningEffect(aPreviousTribe, aGender, tWeapon->iSort, tIsValue, tDrawSort, aFrame, aLocation, aFront, tMOTION, tLoadSort);
						}
#endif
					}
					else
					{
						//#define USE_NEW_ENCHANT
#ifdef USE_NEW_ENCHANT
						extern void DrawNewEnchant(int aPreviousTribe, int aGender, ITEM_INFO * iITEM, int tReinforcement, int tDrawSort, float pFrame, float tCoord[3], float tYAngle, float tHeightForCulling, GMOTION * tMOTION, BOOL tLoadSort);
						DrawNewEnchant(aPreviousTribe, aGender, tWeapon, tReinforcement, tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);
#endif
					}
				}
			}

#if 1
			//float pScale[3] = {1.0f, 1.0f, 1.0f};
			//float pLocation[3];
			//memcpy(pLocation, aLocation, 12);
			//if (aPreviousTribe==1) {
			//    pScale[1] = 1.5f;
			//    //pScale[2] = 1.5f;
			//    pLocation[0] += 2.2f;
			//    pLocation[1] -= 10.2f;
			//    //pLocation[2] -= 5.0f;
			//}
			//GSOBJECT_OLD::DisplaySObject(&mGDATA->mENCHANT[aPreviousTribe][aGender][5][tWeapon->iSort - 1][3], tDrawSort, aFrame, pLocation, aFront, mHeightForCulling, tMOTION, tLoadSort, pScale);

			//static GSOBJECT_OLD ws;
			//LoadSobjectJson();
			//if ( mSobjectFileName.length() && !IsMatchString(mCurFileName, mSobjectFileName.c_str()))
			//{
			//    ws.mCheckValidState = 0;
			//    ws.mDATA.Free();
			//    sprintf(ws.mFileName, "%s", mSobjectFileName.c_str());
			//    strcpy(mCurFileName, mSobjectFileName.c_str());
			//    printf("load new %s\n", mSobjectFileName.c_str());
			//}
			//GSOBJECT_OLD::DisplaySObject(&ws, tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort, NULL, 2);

			//static GSOBJECT_OLD s2;
			//static GMOTION m2;
			//if (!s2.mCheckValidState)
			//{
			//    sprintf(s2.mFileName, "C099001001.SOBJECT");
			//    sprintf(m2.mFileName, "C099001001.MOTION");
			//}
			//GSOBJECT_OLD::DisplaySObject(&s2, tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, &m2, tLoadSort);
			//static GSOBJECT ws3;
			//if ( mSobjectFileName.length() && !IsMatchString(mCurFileName, mSobjectFileName.c_str()))
			//{
			//    ws3.mCheckValidState = 0;
			//    ws3.mDATA.Free();
			//    sprintf(ws3.mFileName, "%s", mSobjectFileName.c_str());
			//    strcpy(mCurFileName, mSobjectFileName.c_str());
			//    //printf("load new %s\n", mSobjectFileName.c_str());
			//}
			//GSOBJECT::DisplaySObject(&ws3, tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, 1);
#endif

		}
		if (tCape && tCostumeIdx == -1)
		{
			if (Draw28Cape(aPreviousTribe, aGender, tCape, tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort))
			{
			}
			else if (tCape->iSort == 8)
			{
				mGDATA->mCAPE[aPreviousTribe][aGender][tCape->iDataNumber3D - 1].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);
			}
			else if (tCape->iSort == 29)
			{
				mGDATA->mNEWCAPE[aPreviousTribe][aGender][tCape->iDataNumber3D - 1].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);
			}
		}
		if (aSpecialState == 1)
			mGDATA->mGMHAT[aPreviousTribe][aGender][0].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);

		DrawFlagSymbol(tDrawSort, tMOTION, tLoadSort, tEquip);
		DrawAvatarEffect(tDrawSort, tObjIndex, tMOTION, tLoadSort);
		DrawSkillEffect(tDrawSort, tMOTION, tLoadSort);

#if 0
		static GSOBJECT ws;
		LoadSobjectJson();
		if (mSobjectFileName.length() && !IsMatchString(mCurFileName, mSobjectFileName.c_str()))
		{
			ws.mCheckValidState = 0;
			TW2AddIn::SOBJECT2_FOR_GXD::Free(&ws.mDATA);
			sprintf(ws.mFileName, "%s", mSobjectFileName.c_str());
			memset(mCurFileName, 0, sizeof(mCurFileName));
			strcpy(mCurFileName, mSobjectFileName.c_str());
			printf("load new %s\n", mSobjectFileName.c_str());
		}
		GSOBJECT::DisplaySObject(&ws, tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, 1);
		GSOBJECT_OLD::DisplaySObject(&mGDATA->mENCHANT[aPreviousTribe][aGender][3][13][8], tDrawSort, aFrame, aLocation, aFront, mHeightForCulling, tMOTION, tLoadSort);
#endif

	}
	else if (mGAMEOPTION->mWarMode >= 1 && mGAMEOPTION->mWarMode <= 3)
	{
		DrawWarMode(tDrawSort, tMOTION, tLoadSort, tEquip);
	}
	DrawPartyBuffAction(tDrawSort, tMOTION, tLoadSort);
}

void AVATAR_OBJECT::DrawShadow(int tObjIndex, float dTime)
{
#ifdef USE_SHADOW
#endif
}

void AVATAR_OBJECT::DrawLowShadow(int tObjIndex, float dTime)
{
#ifdef USE_SHADOW
#endif
}

void AVATAR_OBJECT::DrawInfo(int tDrawSort, int tObjIndex, float dTime)
{
	int sX, sY;
	int tColorNumber;
	char tString01[1000] = { 0 };
	char tString02[1000] = { 0 };
	int tHPImg, tMPImg;
	float tCoord[3] = { 0 }, tYAngle[3] = { 0 };

	if (!mCheckValidState)
		return;
	if (!mDATA.aVisibleState)
		return;
	if (!mUTIL->CheckPossibleDrawMeWithCamera(mDATA.aAction.aLocation, 20.0f))
		return;

#ifdef USE_SHARE_PSHOP_MODEL
	if (mDATA.aPShopState == 1)
	{
		if (mTS_INPUT->mDisplayInfoState == 1)
		{
			CreateShareProxyShop(mDATA.aPShopName, mDATA.aAction.aLocation, mDATA.aAction.aFront);
			DrawInfoShareProxyShop(dTime6);
		}
		return;
	}
#endif

	if (tDrawSort == 1 && !tObjIndex && mGAMEOPTION->mDisplayStat == 1)
	{
		tCoord[0] = mDATA.aAction.aLocation[0];
		tCoord[1] = mDATA.aAction.aLocation[1] - 2.0f;
		tCoord[2] = mDATA.aAction.aLocation[2];
		if (mGXD->WorldCoordToScreenCoord(tCoord, &sX, &sY))
		{
			if (mDATA.aLifeValue <= 0)
			{
				tHPImg = 1375;
			}
			else
			{
				tHPImg = int((float)mDATA.aLifeValue * 48.0f / (float)mDATA.aMaxLifeValue) + 1376;
				if (tHPImg > 1424)
					tHPImg = 1424;
			}
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[tHPImg], sX - 44, sY);
			if (mDATA.aManaValue <= 0)
			{
				tMPImg = 1425;
			}
			else
			{
				tMPImg = int((float)mDATA.aManaValue * 48.0f / (float)mDATA.aMaxManaValue) + 1426;
				if (tMPImg > 1474)
					tMPImg = 1474;
			}
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[tMPImg], sX - 44, sY + 9);
		}
	}
	if (bAvatarOnAnimal)
	{
		tCoord[0] = mDATA.aAction.aLocation[0];
		tCoord[1] = mDATA.aAction.aLocation[1] + 31.0f;
		tCoord[2] = mDATA.aAction.aLocation[2];
	}
	else
	{
		tCoord[0] = mDATA.aAction.aLocation[0];
		tCoord[1] = mDATA.aAction.aLocation[1] + 21.0f;
		tCoord[2] = mDATA.aAction.aLocation[2];
	}
	tYAngle[0] = 0.0f;
	tYAngle[1] = mDATA.aAction.aFront;
	tYAngle[2] = 0.0f;

	if (!mGXD->WorldCoordToScreenCoord(tCoord, &sX, &sY))
		return;

	if (mMYINFO->mPresentZoneNumber == 270 || mMYINFO->mPresentZoneNumber == 271 || mMYINFO->mPresentZoneNumber == 272 || mMYINFO->mPresentZoneNumber == 273 || mMYINFO->mPresentZoneNumber == 274)
	{
		if (mDATA.aTitle >= 1)
		{
			sprintf(tString01, "%s(%s) [%d]", mDATA.aName, mUTIL->ReturnTribeCallName(int((float)mDATA.aTitle * 0.01f) + 1, mDATA.aTitle), mDATA.aKillOtherTribe);
		}
		else
		{
			sprintf(tString01, "%s [%d]", mDATA.aName, mDATA.aKillOtherTribe);
		}
		if (mDATA.aBattleTeam == 1)
			tColorNumber = 32;
		else
			tColorNumber = 13;
		if (mDATA.aSpecialState == 1)
			tColorNumber = 35;
		sprintf(tString02, "%s%s", mUTIL->ReturnRankName(mDATA.aRankPoint), tString01);
		mUTIL->DrawFont2D(tString02, sX - mUTIL->ReturnStringLength(tString02) / 2, sY, tColorNumber);
		sY -= GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[32]) + 1;
		if (mDATA.aBattleTeam == 1)
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[32], sX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[32]) / 2, sY);
		}
		else
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[33], sX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[33]) / 2, sY);
		}
		sY -= GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2863]) + 1;
		if (mDATA.aEffectValueForView[16] > 0)
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[2863], sX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2863]) / 2, sY);
		}
	}
	else if (mMYINFO->mPresentZoneNumber == 291)
	{
		sprintf(tString01, "%s[%d]", mDATA.aName, mDATA.aKillOtherTribe);
		if (!strcmp(mDATA.aGuildName, mPLAY->mWorldInfo.mGuildName1))
		{
			if (!strcmp(mDATA.aPartyName, aEmptyChar))
			{
				tColorNumber = 1;
			}
			else if (!strcmp(mDATA.aPartyName, mMYINFO->mUseAvatar.aPartyName))
			{
				tColorNumber = 29;
			}
			else
			{
				tColorNumber = 1;
			}
		}
		else
		{
			tColorNumber = 2;
		}
		if (mDATA.aSpecialState == 1)
			tColorNumber = 35;
		sprintf(tString02, "%s%s", mUTIL->ReturnRankName(mDATA.aRankPoint), tString01);
		mUTIL->DrawFont2D(tString02, sX - mUTIL->ReturnStringLength(tString02) / 2, sY, tColorNumber);
		sY -= 14;
		sprintf(tString01, "%s", mDATA.aGuildName);
		mUTIL->DrawFont2D(tString01, sX - mUTIL->ReturnStringLength(tString01) / 2, sY, tColorNumber);
		sY -= GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2863]) + 1;
		if (mDATA.aEffectValueForView[16] > 0)
		{
			GIMAGE2D::Display(&mGDATA->mUI_MAIN[2863], sX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2863]) / 2, sY);
		}
	}
	else if (tDrawSort != 1 || mGAMEOPTION->mDisplayName && (mMYINFO->mUserSort >= 1 || mUTIL->ReturnLengthXYZ(mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 300.0f))
	{
		if (
			mMYINFO->mUserSort <= 0 &&
			mPLAY->CheckPossibleTribeAttack(mDATA.aTribe, mDATA.aBattleTeam, mDATA.aGuildName))
		{

#ifndef LNW33
			const char* aName = mDATA.aName;
			const char* aCP = "CP:";
#else
			const char* aName = mMESSAGE->Return(mDATA.aTribe + 75);
			const char* aCP = "";
#endif

			strcpy(tString01, aEmptyChar);
			if (mMYINFO->mPresentZoneNumber == 324)
			{
				if (mDATA.aTitle <= 0)
				{
					sprintf(tString01, "%s-%s", aName, mMESSAGE->Return(mDATA.aBattleTeam + 2685));
				}
				else
				{
					sprintf(tString01, "%s-%s(%s)", aName, mMESSAGE->Return(mDATA.aBattleTeam + 2685), mUTIL->ReturnTribeCallName(int((float)mDATA.aTitle * 0.01f) + 1, mDATA.aTitle));
				}
			}
			else
			{
				switch (mDATA.aTribe)
				{
				case 0:
				case 1:
				case 2:
				case 3:
					if (mDATA.aTitle < 1)
						sprintf(tString01, "%s (%s%d)", aName, aCP, mDATA.aKillOtherTribe);
					else
						sprintf(tString01, "%s (%s) (%d)", aName, mUTIL->ReturnTribeCallName(int((float)mDATA.aTitle * 0.01f) + 1, mDATA.aTitle), mDATA.aKillOtherTribe);
					break;
				}
			}
			tColorNumber = 2;
		}
		else
		{
			if (mDATA.aDuelState[0] == 1)
			{
				if (mDATA.aTitle >= 1)
				{
					sprintf(tString01, "%s (%s) %s", mDATA.aName, mUTIL->ReturnTribeCallName(int((float)mDATA.aTitle * 0.01f) + 1, mDATA.aTitle), mMESSAGE->Return(72));
				}
				else
				{
					sprintf(tString01, "%s %s", mDATA.aName, mMESSAGE->Return(72));
				}
			}
			else if (mDATA.aTitle >= 1)
			{
				sprintf(tString01, "%s (%s)", mDATA.aName, mUTIL->ReturnTribeCallName(int((float)mDATA.aTitle * 0.01f) + 1, mDATA.aTitle));
			}
			else
			{
				sprintf(tString01, "%s", mDATA.aName);
			}
			if (mDATA.aDuelState[0] == 1)
			{
				if (mDATA.aDuelState[2] == 1)
					tColorNumber = 3;
				else
					tColorNumber = 4;
			}
			else
			{
				tColorNumber = 0;
				if (strcmp(mDATA.aPartyName, aEmptyChar) && !strcmp(mDATA.aPartyName, mMYINFO->mUseAvatar.aPartyName) && tObjIndex)
					tColorNumber = 29;
				if (strcmp(mDATA.aGuildName, aEmptyChar) && !strcmp(mDATA.aGuildName, mMYINFO->mUseAvatar.aGuildName) && tObjIndex)
					tColorNumber = 9;
				if (!tColorNumber)
					tColorNumber = 1;
			}
		}
		if (mDATA.aAutoState == 1)
			tColorNumber = 5;
		if (mDATA.aSpecialState == 1)
			tColorNumber = 35;
		if (mDATA.aAction.aSort == 12)
			tColorNumber = 44;
		sprintf(tString02, "%s %s", mUTIL->ReturnRankName(mDATA.aRankPoint), tString01);
		mUTIL->DrawFont2D(tString02, sX - mUTIL->ReturnStringLength(tString02) / 2, sY, tColorNumber);
		if (mTS_INPUT->mDisplayInfoState == 1)
		{
			int gPosX = 0, gPosY = 0;
			sY -= 14;
			if (strcmp(mDATA.aGuildName, aEmptyChar))
			{
				if (mDATA.aGuildRole == 0)
				{
					sprintf(tString01, "%s %s", mMESSAGE->Return(73), mDATA.aGuildName);
				}
				else if (mDATA.aGuildRole == 1)
				{
					sprintf(tString01, "%s %s", mMESSAGE->Return(74), mDATA.aGuildName);
				}
				else if (mDATA.aGuildRole == 2)
				{
					if (!strcmp(mDATA.aCallName, aEmptyChar))
						sprintf(tString01, "%s", mDATA.aGuildName);
					else
						sprintf(tString01, "(%s) %s", mDATA.aCallName, mDATA.aGuildName);
				}
				if (mPLAY->CheckPossibleTribeAttack(mDATA.aTribe, mDATA.aBattleTeam, mDATA.aGuildName))
				{
					int tcl[4] = { 5, 33, 24, 44 };
					if (mMYINFO->mPresentZoneNumber == 324)
					{
						tColorNumber = tcl[mDATA.aBattleTeam];
					}
					else
					{
						tColorNumber = tcl[mDATA.aTribe];
					}
				}
				else
				{
					tColorNumber = 9;
				}
				gPosX = sX - mUTIL->ReturnStringLength(tString01) / 2;
				mUTIL->DrawFont2D(tString01, gPosX, sY, tColorNumber);
				sY -= 14;

				gPosX = gPosX - 24;
				gPosY = sY + 6;

#ifdef USE_GUILD_LOGO
				if (mDATA.aGuildMarkEffect > 0)
				{
					int fol = (mDATA.aGuildMarkEffect % 100000) / 1000;
					int png = (mDATA.aGuildMarkEffect % 1000);
					if (fol >= 1 && fol <= 17 && png >= 1 && png <= 200)
					{
						if (mGAMEOPTION->mGuildLogoUI == 1)
						{
							GIMAGE2D::DisplayPNG(&my.mGuildLogo[fol - 1][png - 1], gPosX, gPosY);
						}
					}
				}
#endif
			}
			if (mDATA.aPShopState == 1)
			{
				mUTIL->DrawFont2D(mDATA.aPShopName, sX - mUTIL->ReturnStringLength(mDATA.aPShopName) / 2, sY, 7);
				sY -= 14;
			}

			if (mCheckNormalChat && !mDATA.aPShopState)
			{
				mUTIL->DrawFont2D(mContentNormalChat, sX - mUTIL->ReturnStringLength(mContentNormalChat) / 2, sY, mFONTCOLOR[0].mSystemColor[1]);

#undef USE_EMOTION
#ifdef USE_EMOTION
				int tEmotion = my.mAvatarEmo[mServerIndex] - 1;
				if (tEmotion >= 0 && tEmotion <= 4)
				{
					GIMAGE2D* img = &my.mGIF[my.GetEmotionFrame(my.mEmotionFrameNum[tEmotion], my.mEmotionFrameDuration[tEmotion]) + my.mEmotionPos[tEmotion]];
					if (img)
						GIMAGE2D::DisplayPNG(img, sX, sY);
				}
#endif

				sY -= 17;
			}
			if (mDATA.aEffectValueForView[16] > 0)
			{
				GIMAGE2D::Display(&mGDATA->mUI_MAIN[2863], sX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2863]) / 2, sY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[2863]) / 2);
				sY -= 26;
			}
			if (mDATA.aEffectValueForView[19] > 0)
			{
				GIMAGE2D::Display(&mGDATA->mUI_MAIN[3335], sX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3335]) / 2, sY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3335]) / 2);
				sY -= 26;
			}
			if (mDATA.aEffectValueForView[20] > 0)
			{
				GIMAGE2D::Display(&mGDATA->mUI_MAIN[3336], sX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3336]) / 2, sY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3336]) / 2);
				sY -= 26;
			}
			if (mDATA.aEffectValueForView[25] > 0)
			{
				GIMAGE2D::Display(&mGDATA->mUI_MAIN[3337], sX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3337]) / 2, sY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3337]) / 2);
				sY -= 26;
			}
			if (mDATA.aEffectValueForView[27] > 0)
			{
				GIMAGE2D::Display(&mGDATA->mUI_MAIN[3338], sX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3338]) / 2, sY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3338]) / 2);
				sY -= 26;
			}
			if (!tObjIndex && mMYINFO->mUseAvatar.aBottleTime > 0)
			{
				GIMAGE2D::Display(&mGDATA->mUI_MAIN[3953], sX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3953]) / 2, sY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3953]) / 2);
				sY -= 26;
			}
			if (mDATA.aEffectValueForView[28] > 0)
			{
				GIMAGE2D::Display(&mGDATA->mUI_MAIN[3337], sX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3337]) / 2, sY - GIMAGE2D::GetYSize(&mGDATA->mUI_MAIN[3337]) / 2);
				sY -= 26;
			}
			if (mMYINFO->mUserSort > 0 && mBASICUI->mShowDescInfo)
			{
				sprintf(tString01, "[X: %.2f, Y: %.2f, Z: %.2f]", mDATA.aAction.aLocation[0], mDATA.aAction.aLocation[1], mDATA.aAction.aLocation[2]);
				mUTIL->DrawFont2D(tString01, sX - mUTIL->ReturnStringLength(tString01) / 2, sY, 3);
				sY -= 14;

				sprintf(tString01, "L::[%d],R::[%d]", mDATA.aLevel2 + mDATA.aLevel1, mDATA.aRebirthNum);
				mUTIL->DrawFont2D(tString01, sX - mUTIL->ReturnStringLength(tString01) / 2, sY, 3);
				sY -= 14;
				sprintf(tString01, "RANK::[%d]", mDATA.aRankPoint);
				mUTIL->DrawFont2D(tString01, sX - mUTIL->ReturnStringLength(tString01) / 2, sY, 3);
				sY -= 14;
				sprintf(tString01, "CRKDEF::[%d]", mFACTOR->GetCriticalDefence());
				mUTIL->DrawFont2D(tString01, sX - mUTIL->ReturnStringLength(tString01) / 2, sY, 3);
			}
			//#ifdef LNW33
			//if (mDATA.aAnimalAbsorbState && mDATA.aAnimalNumber)
			//{
			//    int animalAtlasIndex = -1;
			//    switch (mDATA.aAnimalNumber)
			//    {
			//    case ANIMAL_NUM_TIGER1: animalAtlasIndex = 0; break;
			//    case ANIMAL_NUM_TIGER2: animalAtlasIndex = 1; break;
			//    case ANIMAL_NUM_TIGER3: animalAtlasIndex = 2; break;
			//    }
			//    if (animalAtlasIndex != -1)
			//    {
			//        GIMAGE2D* img = &mAnimalAtlas[animalAtlasIndex];
			//        GIMAGE2D::DisplayPNG(img, sX+40, sY+70);
			//    }
			//}
			//#endif
		}
	}
}

void AVATAR_OBJECT::DestroyEffect(int tObjIndex)
{
	int i;
	for (i = 0; i < mPLAY->MAX_EFFECT_OBJECT; i++)
	{
		if (mPLAY->mEFFECT_OBJECT[i].mCheckValidState && mPLAY->mEFFECT_OBJECT[i].mServerIndex == mServerIndex && mPLAY->mEFFECT_OBJECT[i].mUniqueNumber == mUniqueNumber)
			mPLAY->mEFFECT_OBJECT[i].Free();
	}
}

void AVATAR_OBJECT::CreateEffect(int tObjIndex, BOOL tCreateGLevel, BOOL tCreateAbsorb)
{
	int i, m;
	int mm;

	for (i = 0; i < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[i].mCheckValidState; ++i)
		;
	if (i < mPLAY->MAX_EFFECT_OBJECT)
		mPLAY->mEFFECT_OBJECT[i].SetLevelEffectForLeftEye(this);

	for (i = 0; i < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[i].mCheckValidState; ++i)
		;
	if (i < mPLAY->MAX_EFFECT_OBJECT)
		mPLAY->mEFFECT_OBJECT[i].SetLevelEffectForRightEye(this);

	for (i = 0; i < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[i].mCheckValidState; ++i)
		;
	if (i < mPLAY->MAX_EFFECT_OBJECT)
		mPLAY->mEFFECT_OBJECT[i].SetLevelEffectForLeftHand(this);

	for (i = 0; i < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[i].mCheckValidState; ++i)
		;
	if (i < mPLAY->MAX_EFFECT_OBJECT)
		mPLAY->mEFFECT_OBJECT[i].SetLevelEffectForRightHand(this);

	if (tCreateAbsorb && mDATA.aAnimalAbsorbState == 1)
	{
		for (m = 0; m < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[m].mCheckValidState; ++m)
			;
		if (m < mPLAY->MAX_EFFECT_OBJECT)
			mPLAY->mEFFECT_OBJECT[m].SetAnimalAbsorbEffect_1(this);

		for (m = 0; m < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[m].mCheckValidState; ++m)
			;
		if (m < mPLAY->MAX_EFFECT_OBJECT)
			mPLAY->mEFFECT_OBJECT[m].SetAnimalAbsorbEffect_2(this);

		for (m = 0; m < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[m].mCheckValidState; ++m)
			;
		if (m < mPLAY->MAX_EFFECT_OBJECT)
			mPLAY->mEFFECT_OBJECT[m].SetAnimalAbsorbEffect_3(this);

		for (m = 0; m < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[m].mCheckValidState; ++m)
			;
		if (m < mPLAY->MAX_EFFECT_OBJECT)
			mPLAY->mEFFECT_OBJECT[m].SetAnimalAbsorbEffect_4(this);

		for (m = 0; m < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[m].mCheckValidState; ++m)
			;
		if (m < mPLAY->MAX_EFFECT_OBJECT)
			mPLAY->mEFFECT_OBJECT[m].SetAnimalAbsorbEffect_5(this);

		for (m = 0; m < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[m].mCheckValidState; ++m)
			;
		if (m < mPLAY->MAX_EFFECT_OBJECT)
			mPLAY->mEFFECT_OBJECT[m].SetAnimalAbsorbEffect_6(this);
	}
	if (tCreateGLevel && mDATA.aLevel2 >= 1)
	{
		for (mm = 0; mm < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[mm].mCheckValidState; ++mm)
			;
		if (mm < mPLAY->MAX_EFFECT_OBJECT)
			mPLAY->mEFFECT_OBJECT[mm].SetHighLevelEffect_1(this);

		for (mm = 0; mm < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[mm].mCheckValidState; ++mm)
			;
		if (mm < mPLAY->MAX_EFFECT_OBJECT)
			mPLAY->mEFFECT_OBJECT[mm].SetHighLevelEffect_2(this);

		for (mm = 0; mm < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[mm].mCheckValidState; ++mm)
			;
		if (mm < mPLAY->MAX_EFFECT_OBJECT)
			mPLAY->mEFFECT_OBJECT[mm].SetHighLevelEffect_3(this);

		for (mm = 0; mm < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[mm].mCheckValidState; ++mm)
			;
		if (mm < mPLAY->MAX_EFFECT_OBJECT)
			mPLAY->mEFFECT_OBJECT[mm].SetHighLevelEffect_4(this);

		for (mm = 0; mm < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[mm].mCheckValidState; ++mm)
			;
		if (mm < mPLAY->MAX_EFFECT_OBJECT)
			mPLAY->mEFFECT_OBJECT[mm].SetHighLevelEffect_5(this);

		for (mm = 0; mm < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[mm].mCheckValidState; ++mm)
			;
		if (mm < mPLAY->MAX_EFFECT_OBJECT)
			mPLAY->mEFFECT_OBJECT[mm].SetHighLevelEffect_6(this);
	}
}

void AVATAR_OBJECT::InitForCreate(int tObjIndex)
{
	if (!mCheckValidState)
		return;
	mUsingSkill = 0;
	munke = 0;
	mCheckNormalChat = 0;
	mEffect2[0].Valid = 0;
	mEffect2[1].Valid = 0;
	mEffect2[2].Valid = 0;
	mEffect2[3].Valid = 0;
	mEffect2[4].Valid = 0;
	mEffect2[5].Valid = 0;
	mEffect2[6].Valid = 0;
	mEffect2[7].Valid = 0;
	bSantaEffect = 0;
	DestroyEffect(tObjIndex);
	CreateEffect(tObjIndex, TRUE, TRUE);
}

void AVATAR_OBJECT::InitForAction(int tObjIndex)
{
	int i;
	int j;
	int k;
	int l;
	int m;

	if (!mCheckValidState)
		return;

	PlayActionSound(tObjIndex);
	mUsingSkill = 0;
	mCheckDeath = 0;
	switch (mDATA.aAction.aSort)
	{
	case 5:
	case 6:
	case 7:
		mUsingSkill = 1;
		SGAttackState = 1;
		BAttackState = 1;
		RAttackState = 1;
		mIsAttack = 0;
		break;
	case 12:
		mCheckDeath = 1;
		if (mAttackInfo.mAttackCriticalExist)
			mDeathFrame = 100.0f;
		else
			mDeathFrame = 50.0f;
		for (i = 0; i < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[i].mCheckValidState; ++i)
			;
		if (i != mPLAY->MAX_EFFECT_OBJECT)
			mPLAY->mEFFECT_OBJECT[i].SetBloodForAvatar(this, 2);
		break;
	case 32:
		for (j = 0; j < mPLAY->MAX_EFFECT_OBJECT && (!mPLAY->mEFFECT_OBJECT[j].mCheckValidState || mPLAY->mEFFECT_OBJECT[j].mObjType != 6 || mPLAY->mEFFECT_OBJECT[j].mServerIndex != mServerIndex || mPLAY->mEFFECT_OBJECT[j].mUniqueNumber != mUniqueNumber); ++j)
			;
		if (j >= mPLAY->MAX_EFFECT_OBJECT)
		{
			for (k = 0; k < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[k].mCheckValidState; ++k)
				;
			if (k != mPLAY->MAX_EFFECT_OBJECT)
				mPLAY->mEFFECT_OBJECT[k].SetFastRunForAvatar(this);
		}
		break;
	case 33:
		mLocation[0] = mDATA.aAction.aLocation[0];
		mLocation[1] = mDATA.aAction.aLocation[1];
		mLocation[2] = mDATA.aAction.aLocation[2];
		for (l = 0; l < mPLAY->MAX_EFFECT_OBJECT && (!mPLAY->mEFFECT_OBJECT[l].mCheckValidState || mPLAY->mEFFECT_OBJECT[l].mObjType != 7 || mPLAY->mEFFECT_OBJECT[l].mServerIndex != mServerIndex || mPLAY->mEFFECT_OBJECT[l].mUniqueNumber != mUniqueNumber); ++l)
			;
		if (l >= mPLAY->MAX_EFFECT_OBJECT)
		{
			for (m = 0; m < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[m].mCheckValidState; ++m)
				;
			if (m != mPLAY->MAX_EFFECT_OBJECT)
				mPLAY->mEFFECT_OBJECT[m].SetJumpRunForAvatar(this);
		}
		break;
	case 38:
	case 71:
	case 72:
	case 87:
	case 88:
		mUsingSkill = 1;
		SGAttackState = 2;
		BAttackState = 1;
		RAttackState = 1;
		mIsAttack = 0;
		break;
	case 39:
	case 45:
	case 46:
	case 51:
	case 52:
		mUsingSkill = 1;
		SGAttackState = 2;
		BAttackState = 1;
		RAttackState = 1;
		mIsAttack = 0;
		break;
	case 42:
	case 43:
	case 48:
	case 49:
	case 69:
	case 70:
	case 85:
	case 86:
		mUsingSkill = 1;
		SGAttackState = 2;
		BAttackState = 1;
		RAttackState = 1;
		mIsAttack = 0;
		break;
	case 44:
	case 50:
	case 56:
	case 82:
		mUsingSkill = 1;
		SGAttackState = 2;
		BAttackState = 1;
		RAttackState = 2;
		mIsAttack = 0;
		break;
	case 54:
	case 55:
		mUsingSkill = 1;
		SGAttackState = 2;
		BAttackState = 2;
		RAttackState = 1;
		mIsAttack = 0;
		break;
	case 57:
	case 58:
	case 73:
	case 74:
	case 89:
	case 90:
		mUsingSkill = 1;
		SGAttackState = 2;
		BAttackState = 2;
		RAttackState = 1;
		mIsAttack = 0;
		break;
	case 81:
		mUsingSkill = 1;
		SGAttackState = 2;
		BAttackState = 1;
		RAttackState = 2;
		mIsAttack = 0;
		break;
	case 83:
		mUsingSkill = 1;
		SGAttackState = 2;
		BAttackState = 1;
		RAttackState = 2;
		mIsAttack = 0;
		break;
	}
	if (!tObjIndex)
	{
		if (mDATA.aAction.aSort != 1 && mDATA.aAction.aSort != 2)
			mMYINFO->mCheckSendActionPacket = 0;
		switch (mDATA.aAction.aSort)
		{
		case 11:
			mMYINFO->mSelectObjSort = 0;
			mMYINFO->mSkillRunPostTime1 = mApp->hPresentElapsedSeconds;
			break;
		case 12:
			mCHOICEUI->OffForDeath();
			mMBOXUI->Off();
			mCBOXUI->Off();
			mTRIBENOTICEUI->Off();
			mAUTOUI->Off();
			mTRIBENOTIFYUI->Off();
			mANIMALUI->Off();
			mBONUSUI->Off();
			mTRIBESKILLUI->Off();
			mTRADEUI->Off(1);
			mPSHOPUI->Off();
			mAVATARUI->Off();
			mNPCUI->OffForClickNPC();
			mUI->OffAllSubUI(1);
			mMYINFO->mSelectObjSort = 0;
			mMYINFO->mSkillRunPostTime1 = mApp->hPresentElapsedSeconds;
			break;
		case 2:
		case 32:
		case 40:
			mMYINFO->mSkillRunPostTime1 = mApp->hPresentElapsedSeconds;
			break;
		}
	}
}

void AVATAR_OBJECT::Update(int tObjIndex, float dTime)
{
	int i;
	int j;
	int k;
	int v25;
	int v26;
	int tSkillIndex;

	if (!mCheckValidState)
		return;

	if (mMYINFO->mUseAvatar.aRageBuffState == 1 && !tObjIndex)
	{
		mUpdateTimeForRageTime = mUpdateTimeForRageTime - dTime;
		if (mUpdateTimeForRageTime < 0.0f)
			mUpdateTimeForRageTime = 0.0f;
		mMYINFO->mUseAvatar.aRageBuffTime = (int)mUpdateTimeForRageTime;
	}
	if (mUpdateTime3 > 0.0f)
	{
		mUpdateTime3 = mUpdateTime3 - dTime;
		if (mUpdateTime3 < 0.0f)
			mUpdateTime3 = 0.0f;
	}

#define GATK_FRAME( aAnimalNumber ) mPLAY->CheckGAttackFrame( mDATA.aPreviousTribe, mFACTOR->GetWeaponClass2(mDATA.aEquipForView), mDATA.aAction.aSort - 5, mDATA.aAction.aFrame, &tSkillIndex, aAnimalNumber )
#define SATK_FRAME() mPLAY->CheckSAttackFrame( mDATA.aAction.aSkillNumber, mDATA.aAction.aFrame, mFACTOR->GetWeaponClass2(mDATA.aEquipForView) )

	if (mUsingSkill == 1)
	{
		v25 = 0;
		if (mIsAttack)
		{
			if (SGAttackState == 1)
			{
				if (mDATA.aAnimalAbsorbState)
				{
					if (!GATK_FRAME(0))
						mIsAttack = 0;
				}
				else
				{
					if (!GATK_FRAME(mDATA.aAnimalNumber))
						mIsAttack = 0;
				}
			}
			else
			{
				if (!SATK_FRAME())
					mIsAttack = 0;
			}
		}
		else if (SGAttackState == 1)
		{
			if (mDATA.aAnimalAbsorbState)
			{
				if (GATK_FRAME(0))
				{
					mIsAttack = 1;
					v25 = 1;
				}
			}
			else
			{
				if (GATK_FRAME(mDATA.aAnimalNumber))
				{
					mIsAttack = 1;
					v25 = 1;
				}
			}
		}
		else
		{
			if (SATK_FRAME())
			{
				mIsAttack = 1;
				v25 = 1;
			}
		}
		if (v25 == 1)
		{
			v26 = 0;
			switch (mDATA.aAction.aTargetObjectSort)
			{
			case 0:
				v26 = 1;
				break;
			case 2:
			case 3:
				for (i = 0; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || !mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState || !mPLAY->CheckPossibleAvatarTarget(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSort) || mPLAY->mAVATAR_OBJECT[i].mServerIndex != mDATA.aAction.aTargetObjectIndex || mPLAY->mAVATAR_OBJECT[i].mUniqueNumber != mDATA.aAction.aTargetObjectUniqueNumber); ++i)
					;
				if (i != mPLAY->MAX_AVATAR_OBJECT)
					v26 = 1;
				break;
			case 5:
				for (j = 0; j < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[j].mCheckValidState || !mPLAY->CheckPossibleMonsterTarget(mPLAY->mMONSTER_OBJECT[j].mDATA.mAction.aSort) || mPLAY->mMONSTER_OBJECT[j].mIndex != mDATA.aAction.aTargetObjectIndex || mPLAY->mMONSTER_OBJECT[j].mUniqueNumber != mDATA.aAction.aTargetObjectUniqueNumber); ++j)
					;
				if (j != mPLAY->MAX_MONSTER_OBJECT)
					v26 = 1;
				break;
			}
			if (v26)
			{
				if (BAttackState == 1)
				{
					if (RAttackState == 1)
					{
						if (!tObjIndex)
						{
							if (SGAttackState == 1)
								ProcessGAttackPacket(tSkillIndex);
							else
								ProcessSAttackPacket();
						}
					}
					else if (RAttackState == 2 && !tObjIndex)
					{
						/*Attack Speed Send Cooldown*/
						if (mApp->hPresentElapsedSeconds - mMYINFO->mAttackMonsterCooldownTick > 0.6f)
						{
							ProcessRAttackPacket();
							mMYINFO->mAttackMonsterCooldownTick = mApp->hPresentElapsedSeconds;
						}
					}
				}
				else if (BAttackState == 2)
				{
					ProcessBAttackPacket();
				}
			}
		}
	}
	if (mCheckNormalChat && mApp->hPresentElapsedSeconds - mFrameNormalChat > 10.0f)
		mCheckNormalChat = 0;
	if (mEffect2[0].Valid)
	{
		mEffect2[0].Frame = dTime * 30.0f + mEffect2[0].Frame;
		if (bAvatarOnAnimal)
		{
			if (mEffect2[0].Frame >= mGDATA->mMOB_002[mDATA.aPreviousTribe][mDATA.aGender][2].GetTotalFrameNum(0))
				mEffect2[0].Valid = 0;
		}
		else if (mEffect2[0].Frame >= mGDATA->mMOB_001[mDATA.aPreviousTribe][mDATA.aGender][2].GetTotalFrameNum(0))
		{
			mEffect2[0].Valid = 0;
		}
	}
	if (mEffect2[1].Valid)
	{
		mEffect2[1].Frame = dTime * 30.0f + mEffect2[1].Frame;
		if (mEffect2[1].Frame >= GetTotalFrameNum5(207, 0))
		{
			mEffect2[1].Valid = 0;
		}
	}
	if (mEffect2[2].Valid)
	{
		mEffect2[2].Frame = dTime * 30.0f + mEffect2[2].Frame;
		if (bAvatarOnAnimal)
		{
			if (mEffect2[2].Frame >= mGDATA->mMOB_002[mDATA.aPreviousTribe][mDATA.aGender][456].GetTotalFrameNum(0))
				mEffect2[2].Valid = 0;
		}
		else if (mEffect2[2].Frame >= mGDATA->mMOB_001[mDATA.aPreviousTribe][mDATA.aGender][456].GetTotalFrameNum(0))
		{
			mEffect2[2].Valid = 0;
		}
	}
	if (mEffect2[3].Valid)
	{
		mEffect2[3].Frame = dTime * 30.0f + mEffect2[3].Frame;
		if (bAvatarOnAnimal)
		{
			if (mEffect2[3].Frame >= mGDATA->mMOB_002[mDATA.aPreviousTribe][mDATA.aGender][461].GetTotalFrameNum(0))
				mEffect2[3].Valid = 0;
		}
		else if (mEffect2[3].Frame >= mGDATA->mMOB_001[mDATA.aPreviousTribe][mDATA.aGender][461].GetTotalFrameNum(0))
		{
			mEffect2[3].Valid = 0;
		}
	}
	if (mEffect2[4].Valid)
	{
		mEffect2[4].Frame = dTime * 30.0f + mEffect2[4].Frame;
		if (bAvatarOnAnimal)
		{
			if (mEffect2[4].Frame >= mGDATA->mMOB_002[mDATA.aPreviousTribe][mDATA.aGender][463].GetTotalFrameNum(0))
				mEffect2[4].Valid = 0;
		}
		else if (mEffect2[4].Frame >= mGDATA->mMOB_001[mDATA.aPreviousTribe][mDATA.aGender][463].GetTotalFrameNum(0))
		{
			mEffect2[4].Valid = 0;
		}
	}
	if (mEffect2[5].Valid)
	{
		mEffect2[5].Frame = dTime * 30.0f + mEffect2[5].Frame;
		if (bAvatarOnAnimal)
		{
			if (mEffect2[5].Frame >= mGDATA->mMOB_002[mDATA.aPreviousTribe][mDATA.aGender][465].GetTotalFrameNum(0))
				mEffect2[5].Valid = 0;
		}
		else if (mEffect2[5].Frame >= mGDATA->mMOB_001[mDATA.aPreviousTribe][mDATA.aGender][465].GetTotalFrameNum(0))
		{
			mEffect2[5].Valid = 0;
		}
	}
	if (mEffect2[6].Valid)
	{
		mEffect2[6].Frame = dTime * 30.0f + mEffect2[6].Frame;
		if (mEffect2[6].Frame >= GetTotalFrameNum5(195, 0))
			mEffect2[6].Valid = 0;
	}
	if (bHitratePillEffect == 1)
	{
		fHitratePillEffect = dTime * 30.0f + fHitratePillEffect;
		if (fHitratePillEffect >= GetTotalFrameNum5(219, 0))
			bHitratePillEffect = 0;
	}
	if (bDodgePillEffect == 1)
	{
		fDodgePillEffect = dTime * 30.0f + fDodgePillEffect;
		if (fDodgePillEffect >= GetTotalFrameNum5(219, 0))
			bDodgePillEffect = 0;
	}
	if (mEffect2[7].Valid)
	{
		mEffect2[7].Frame = dTime * 30.0f + mEffect2[7].Frame;
		if (mEffect2[7].Frame >= GetTotalFrameNum5(158, 0))
			mEffect2[7].Valid = 0;
	}
	if (mDATA.aEquipForView[8][0] == 2160)
	{
		if (!bSantaEffect)
		{
			bSantaEffect = 1;
			for (k = 0; k < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[k].mCheckValidState; ++k)
				;
			if (k != mPLAY->MAX_EFFECT_OBJECT)
				mPLAY->mEFFECT_OBJECT[k].SetSantaEffect(this);
		}
	}
	else if (bSantaEffect)
	{
		bSantaEffect = 0;
	}
	if (mDATA.mTargetState == 1)
	{
		mTargetFrame = dTime * 30.0f + mTargetFrame;
		if (mTargetFrame >= GetTotalFrameNum5(106, 0))
			mTargetFrame = 0.0f;
	}
	if (mDATA.aAction.aTargetFront >= mDATA.aAction.aFront)
	{
		if (mDATA.aAction.aTargetFront > mDATA.aAction.aFront)
		{
			if (mDATA.aAction.aFront + 360.0f - mDATA.aAction.aTargetFront <= mDATA.aAction.aTargetFront - mDATA.aAction.aFront)
			{
				mDATA.aAction.aFront = mDATA.aAction.aFront - dTime * 540.0f;
				if (mDATA.aAction.aFront < 0.0f)
				{
					mDATA.aAction.aFront = mDATA.aAction.aFront + 360.0f;
					if (mDATA.aAction.aTargetFront > mDATA.aAction.aFront)
						mDATA.aAction.aFront = mDATA.aAction.aTargetFront;
				}
			}
			else
			{
				mDATA.aAction.aFront = dTime * 540.0f + mDATA.aAction.aFront;
				if (mDATA.aAction.aTargetFront < mDATA.aAction.aFront)
					mDATA.aAction.aFront = mDATA.aAction.aTargetFront;
			}
		}
	}
	else if (mDATA.aAction.aTargetFront + 360.0f - mDATA.aAction.aFront <= mDATA.aAction.aFront - mDATA.aAction.aTargetFront)
	{
		mDATA.aAction.aFront = dTime * 540.0f + mDATA.aAction.aFront;
		if (mDATA.aAction.aFront >= 360.0f)
		{
			mDATA.aAction.aFront = mDATA.aAction.aFront - 360.0f;
			if (mDATA.aAction.aTargetFront < mDATA.aAction.aFront)
				mDATA.aAction.aFront = mDATA.aAction.aTargetFront;
		}
	}
	else
	{
		mDATA.aAction.aFront = mDATA.aAction.aFront - dTime * 540.0f;
		if (mDATA.aAction.aTargetFront > mDATA.aAction.aFront)
			mDATA.aAction.aFront = mDATA.aAction.aTargetFront;
	}
	if (mMYINFO->mUseAvatar.aAutoState == 1 && (mMYINFO->mUseAvatar.aAutoTime > 0 || mMYINFO->mUseAvatar.aAutoTime2 > 0) && mServerIndex == mPLAY->mAVATAR_OBJECT[0].mServerIndex && (mDATA.aAction.aSort == 5 || mDATA.aAction.aSort == 6 || mDATA.aAction.aSort == 7))
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
	}

	switch (mDATA.aAction.aSort)
	{
	case 0:
		A001(tObjIndex, dTime);
		break;
	case 1:
		A002(tObjIndex, dTime);
		break;
	case 2:
		A003(tObjIndex, dTime);
		break;
	case 3:
		A004(tObjIndex, dTime);
		break;
	case 4:
		A005(tObjIndex, dTime);
		break;
	case 5:
		A006(tObjIndex, dTime);
		break;
	case 6:
		A007(tObjIndex, dTime);
		break;
	case 7:
		A008(tObjIndex, dTime);
		break;
	case 9:
		A010(tObjIndex, dTime);
		break;
	case 10:
		A011(tObjIndex, dTime);
		break;
	case 11:
		A012(tObjIndex, dTime);
		break;
	case 12:
		A013(tObjIndex, dTime);
		break;
	case 13:
		A014(tObjIndex, dTime);
		break;
	case 14:
		A015(tObjIndex, dTime);
		break;
	case 15:
		A016(tObjIndex, dTime);
		break;
	case 16:
		A017(tObjIndex, dTime);
		break;
	case 17:
		A018(tObjIndex, dTime);
		break;
	case 18:
		A019(tObjIndex, dTime);
		break;
	case 19:
		A020(tObjIndex, dTime);
		break;
	case 20:
		A021(tObjIndex, dTime);
		break;
	case 21:
		A022(tObjIndex, dTime);
		break;
	case 22:
		A023(tObjIndex, dTime);
		break;
	case 23:
		A024(tObjIndex, dTime);
		break;
	case 30:
		A031(tObjIndex, dTime);
		break;
	case 31:
		A032(tObjIndex, dTime);
		break;
	case 32:
		A033(tObjIndex, dTime);
		break;
	case 33:
		A034(tObjIndex, dTime);
		break;
	case 34:
		A035(tObjIndex, dTime);
		break;
	case 35:
		A036(tObjIndex, dTime);
		break;
	case 36:
		A037(tObjIndex, dTime);
		break;
	case 37:
		A038(tObjIndex, dTime);
		break;
	case 38:
		A039(tObjIndex, dTime);
		break;
	case 39:
		A040(tObjIndex, dTime);
		break;
	case 40:
		A041(tObjIndex, dTime);
		break;
	case 41:
		A042(tObjIndex, dTime);
		break;
	case 42:
		A043(tObjIndex, dTime);
		break;
	case 43:
		A044(tObjIndex, dTime);
		break;
	case 44:
		A045(tObjIndex, dTime);
		break;
	case 45:
		A046(tObjIndex, dTime);
		break;
	case 46:
		A047(tObjIndex, dTime);
		break;
	case 48:
		A049(tObjIndex, dTime);
		break;
	case 49:
		A050(tObjIndex, dTime);
		break;
	case 50:
		A051(tObjIndex, dTime);
		break;
	case 51:
		A052(tObjIndex, dTime);
		break;
	case 52:
		A053(tObjIndex, dTime);
		break;
	case 54:
		A055(tObjIndex, dTime);
		break;
	case 55:
		A056(tObjIndex, dTime);
		break;
	case 56:
		A057(tObjIndex, dTime);
		break;
	case 57:
		A058(tObjIndex, dTime);
		break;
	case 58:
		A059(tObjIndex, dTime);
		break;
	case 60:
		A061(tObjIndex, dTime);
		break;
	case 61:
		A062(tObjIndex, dTime);
		break;
	case 62:
		A063(tObjIndex, dTime);
		break;
	case 63:
		A064(tObjIndex, dTime);
		break;
	case 64:
		A065(tObjIndex, dTime);
		break;
	case 65:
		A066(tObjIndex, dTime);
		break;
	case 66:
		A067(tObjIndex, dTime);
		break;
	case 67:
		A068(tObjIndex, dTime);
		break;
	case 68:
		A069(tObjIndex, dTime);
		break;
	case 69:
		A070(tObjIndex, dTime);
		break;
	case 70:
		A071(tObjIndex, dTime);
		break;
	case 71:
		A072(tObjIndex, dTime);
		break;
	case 72:
		A073(tObjIndex, dTime);
		break;
	case 73:
		A074(tObjIndex, dTime);
		break;
	case 74:
		A075(tObjIndex, dTime);
		break;
	case 75:
		A076(tObjIndex, dTime);
		break;
	case 76:
		A077(tObjIndex, dTime);
		break;
	case 81:
		A082(tObjIndex, dTime);
		break;
	case 82:
		A083(tObjIndex, dTime);
		break;
	case 83:
		A084(tObjIndex, dTime);
		break;
	case 85:
		A086(tObjIndex, dTime);
		break;
	case 86:
		A087(tObjIndex, dTime);
		break;
	case 87:
		A088(tObjIndex, dTime);
		break;
	case 88:
		A089(tObjIndex, dTime);
		break;
	case 89:
		A090(tObjIndex, dTime);
		break;
	case 90:
		A091(tObjIndex, dTime);
		break;
	case 91:
		A092(tObjIndex, dTime);
		break;
	case 92:
		A093(tObjIndex, dTime);
		break;
	case 93:
		A094(tObjIndex, dTime);
		break;
	case 94:
		A095(tObjIndex, dTime);
		break;
	case 95:
		A096(tObjIndex, dTime);
		break;
	default:
		break;
	}
	/*if (mDATA.aEquipForView[FEQUIP_TYPE::EPET][0])
	{
		switch (mDATA.aAction.aPetSort)
		{
		case 2:
			if (mUTIL->ReturnLengthXYZ(mDATA.aAction.aPetLocation, mDATA.aAction.aLocation) < 30.0f)
			{
				break;
			}
			A003_PET(tObjIndex, dTime);
			break;
		case 32:
			if (mUTIL->ReturnLengthXYZ(mDATA.aAction.aPetLocation, mDATA.aAction.aLocation) < 30.0f)
			{
				break;
			}
			A033_PET(tObjIndex, dTime);
			break;
		default:
			break;
		}
	}*/
#ifndef USE_GUILD_LOGO
	if (mDATA.aGuildMarkEffect == 1)
		mGUILDUI->FindMark(mDATA.aGuildName);
#endif
	if (mMYINFO->bIsUseContinueSkill && !tObjIndex && mDATA.aAction.aSort == 1)
	{
		mMYINFO->bIsUseContinueSkill = 0;
		mTRANSFER->T_CONTINUE_SKILL_USE_SEND(2);
	}
}

void AVATAR_OBJECT::ProcessGAttackPacket(int tSkillIndex)
{
	ATTACK_FOR_PROTOCOL tAttackInfo = { 0 };

	switch (mDATA.aAction.aTargetObjectSort)
	{
	case 2:
		tAttackInfo.mCase = 1;
		break;
	case 3:
		tAttackInfo.mCase = 2;
		break;
	case 5:
		tAttackInfo.mCase = 3;
		break;
	}
	tAttackInfo.mServerIndex1 = mServerIndex;
	tAttackInfo.mUniqueNumber1 = mUniqueNumber;
	tAttackInfo.mServerIndex2 = mDATA.aAction.aTargetObjectIndex;
	tAttackInfo.mUniqueNumber2 = mDATA.aAction.aTargetObjectUniqueNumber;
	tAttackInfo.mSenderLocation[0] = mDATA.aAction.aLocation[0];
	tAttackInfo.mSenderLocation[1] = mDATA.aAction.aLocation[1];
	tAttackInfo.mSenderLocation[2] = mDATA.aAction.aLocation[2];
	tAttackInfo.mAttackActionValue1 = 1;
	tAttackInfo.mAttackActionValue2 = tSkillIndex;
	tAttackInfo.mAttackActionValue3 = 0;
	tAttackInfo.mAttackActionValue4 = mDATA.aAction.aSort;
	mTRANSFER->T_PROCESS_ATTACK_SEND(&tAttackInfo);
}

void AVATAR_OBJECT::ProcessSAttackPacket(void)
{
	ATTACK_FOR_PROTOCOL tAttackInfo = { 0 };

	switch (mDATA.aAction.aSkillNumber)
	{
	case 4:
	case 23:
	case 42:
		tAttackInfo.mCase = 5;
		tAttackInfo.mServerIndex1 = mServerIndex;
		tAttackInfo.mUniqueNumber1 = mUniqueNumber;
		tAttackInfo.mServerIndex2 = mDATA.aAction.aTargetObjectIndex;
		tAttackInfo.mUniqueNumber2 = mDATA.aAction.aTargetObjectUniqueNumber;
		tAttackInfo.mSenderLocation[0] = mDATA.aAction.aLocation[0];
		tAttackInfo.mSenderLocation[1] = mDATA.aAction.aLocation[1];
		tAttackInfo.mSenderLocation[2] = mDATA.aAction.aLocation[2];
		tAttackInfo.mAttackActionValue1 = 2;
		tAttackInfo.mAttackActionValue2 = mDATA.aAction.aSkillNumber;
		tAttackInfo.mAttackActionValue3 = mDATA.aAction.aSkillGradeNum2 + mDATA.aAction.aSkillGradeNum1;
		tAttackInfo.mAttackActionValue4 = mDATA.aAction.aSort;
		break;
	case 5:
	case 24:
	case 43:
		tAttackInfo.mCase = 6;
		tAttackInfo.mServerIndex1 = mServerIndex;
		tAttackInfo.mUniqueNumber1 = mUniqueNumber;
		tAttackInfo.mServerIndex2 = mDATA.aAction.aTargetObjectIndex;
		tAttackInfo.mUniqueNumber2 = mDATA.aAction.aTargetObjectUniqueNumber;
		tAttackInfo.mSenderLocation[0] = mDATA.aAction.aLocation[0];
		tAttackInfo.mSenderLocation[1] = mDATA.aAction.aLocation[1];
		tAttackInfo.mSenderLocation[2] = mDATA.aAction.aLocation[2];
		tAttackInfo.mAttackActionValue1 = 2;
		tAttackInfo.mAttackActionValue2 = mDATA.aAction.aSkillNumber;
		tAttackInfo.mAttackActionValue3 = mDATA.aAction.aSkillGradeNum2 + mDATA.aAction.aSkillGradeNum1;
		tAttackInfo.mAttackActionValue4 = mDATA.aAction.aSort;
		break;
	default:
		switch (mDATA.aAction.aTargetObjectSort)
		{
		case 2:
			tAttackInfo.mCase = 1;
			break;
		case 3:
			tAttackInfo.mCase = 2;
			break;
		case 5:
			tAttackInfo.mCase = 3;
			break;
		}
		tAttackInfo.mServerIndex1 = mServerIndex;
		tAttackInfo.mUniqueNumber1 = mUniqueNumber;
		tAttackInfo.mServerIndex2 = mDATA.aAction.aTargetObjectIndex;
		tAttackInfo.mUniqueNumber2 = mDATA.aAction.aTargetObjectUniqueNumber;
		tAttackInfo.mSenderLocation[0] = mDATA.aAction.aLocation[0];
		tAttackInfo.mSenderLocation[1] = mDATA.aAction.aLocation[1];
		tAttackInfo.mSenderLocation[2] = mDATA.aAction.aLocation[2];
		tAttackInfo.mAttackActionValue1 = 2;
		tAttackInfo.mAttackActionValue2 = mDATA.aAction.aSkillNumber;
		tAttackInfo.mAttackActionValue3 = mDATA.aAction.aSkillGradeNum2 + mDATA.aAction.aSkillGradeNum1;
		tAttackInfo.mAttackActionValue4 = mDATA.aAction.aSort;
		break;
	}
	mTRANSFER->T_PROCESS_ATTACK_SEND(&tAttackInfo);
}

void AVATAR_OBJECT::ProcessRAttackPacket(void)
{
	ATTACK_FOR_PROTOCOL tAttackInfo = { 0 };
	int i;

	mMYINFO->mTotalTargetNum = 0;
	for (i = 1; i < mPLAY->MAX_AVATAR_OBJECT; i++)
	{
		if (mPLAY->mAVATAR_OBJECT[i].mCheckValidState && mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState && mPLAY->CheckPossibleAvatarTarget(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSort)
			&& mPLAY->CheckRAttackRange(mDATA.aAction.aSkillNumber, mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation, 4.5f
			))
		{
			if (mPLAY->mAVATAR_OBJECT[0].mDATA.aDuelState[0] == 1 && mPLAY->mAVATAR_OBJECT[i].mDATA.aDuelState[0] == 1 && mPLAY->mAVATAR_OBJECT[0].mDATA.aDuelState[1] == mPLAY->mAVATAR_OBJECT[i].mDATA.aDuelState[1] && mPLAY->mAVATAR_OBJECT[0].mDATA.aDuelState[2] != mPLAY->mAVATAR_OBJECT[i].mDATA.aDuelState[2])
			{
				if (mMYINFO->mTotalTargetNum < 5)
				{
					mMYINFO->mTargetSort[mMYINFO->mTotalTargetNum] = 1;
					mMYINFO->mTargetSort[mMYINFO->mTotalTargetNum + 5] = 1;
					mMYINFO->mTargetServerIndex[mMYINFO->mTotalTargetNum] = mPLAY->mAVATAR_OBJECT[i].mServerIndex;
					mMYINFO->mTargetUniqueNumber[mMYINFO->mTotalTargetNum++] = mPLAY->mAVATAR_OBJECT[i].mUniqueNumber;
				}
			}
			else if (mPLAY->CheckPossibleTribeAttack(mPLAY->mAVATAR_OBJECT[i].mDATA.aTribe, mPLAY->mAVATAR_OBJECT[i].mDATA.aBattleTeam, mPLAY->mAVATAR_OBJECT[i].mDATA.aGuildName) && mMYINFO->mTotalTargetNum < 5)
			{
				mMYINFO->mTargetSort[mMYINFO->mTotalTargetNum] = 1;
				mMYINFO->mTargetSort[mMYINFO->mTotalTargetNum + 5] = 2;
				mMYINFO->mTargetServerIndex[mMYINFO->mTotalTargetNum] = mPLAY->mAVATAR_OBJECT[i].mServerIndex;
				mMYINFO->mTargetUniqueNumber[mMYINFO->mTotalTargetNum++] = mPLAY->mAVATAR_OBJECT[i].mUniqueNumber;
			}
		}
	}
	for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT; i++)
	{
		if (mPLAY->mMONSTER_OBJECT[i].mCheckValidState && mPLAY->CheckPossibleMonsterTarget(mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aSort) && mMYINFO->mTotalTargetNum < 5
			&& mPLAY->CheckRAttackRange(
				mDATA.aAction.aSkillNumber,
				mDATA.aAction.aLocation, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation,
				mPLAY->mMONSTER_OBJECT[i].mRadiusForSize
			)
			)
		{
			mMYINFO->mTargetSort[mMYINFO->mTotalTargetNum] = 2;
			mMYINFO->mTargetSort[mMYINFO->mTotalTargetNum + 5] = 3;
			mMYINFO->mTargetServerIndex[mMYINFO->mTotalTargetNum] = mPLAY->mMONSTER_OBJECT[i].mIndex;
			mMYINFO->mTargetUniqueNumber[mMYINFO->mTotalTargetNum++] = mPLAY->mMONSTER_OBJECT[i].mUniqueNumber;
		}
	}
	for (i = 0; i < mMYINFO->mTotalTargetNum; i++)
	{
		tAttackInfo.mCase = mMYINFO->mTargetSort[i + 5];
		tAttackInfo.mServerIndex1 = mServerIndex;
		tAttackInfo.mUniqueNumber1 = mUniqueNumber;
		tAttackInfo.mServerIndex2 = mMYINFO->mTargetServerIndex[i];
		tAttackInfo.mUniqueNumber2 = mMYINFO->mTargetUniqueNumber[i];
		tAttackInfo.mSenderLocation[0] = mDATA.aAction.aLocation[0];
		tAttackInfo.mSenderLocation[1] = mDATA.aAction.aLocation[1];
		tAttackInfo.mSenderLocation[2] = mDATA.aAction.aLocation[2];
		tAttackInfo.mAttackActionValue1 = 2;
		tAttackInfo.mAttackActionValue2 = mDATA.aAction.aSkillNumber;
		tAttackInfo.mAttackActionValue3 = mDATA.aAction.aSkillGradeNum2 + mDATA.aAction.aSkillGradeNum1;
		tAttackInfo.mAttackActionValue4 = mDATA.aAction.aSort;
		mTRANSFER->T_PROCESS_ATTACK_SEND(&tAttackInfo);
	}
}

void AVATAR_OBJECT::ProcessRAttackPacketForPartySkill(void)
{
	int v1;
	ATTACK_FOR_PROTOCOL tAttackInfo = { 0 };
	int v4;
	int i;

	v4 = 0;
	tAttackInfo.mCase = 5;
	tAttackInfo.mServerIndex1 = mServerIndex;
	tAttackInfo.mUniqueNumber1 = mUniqueNumber;
	tAttackInfo.mServerIndex2 = -1;
	tAttackInfo.mUniqueNumber2 = 0;
	tAttackInfo.mSenderLocation[0] = mDATA.aAction.aLocation[0];
	tAttackInfo.mSenderLocation[1] = mDATA.aAction.aLocation[1];
	tAttackInfo.mSenderLocation[2] = mDATA.aAction.aLocation[2];
	tAttackInfo.mAttackActionValue1 = 2;
	tAttackInfo.mAttackActionValue2 = mDATA.aAction.aSkillNumber;
	tAttackInfo.mAttackActionValue3 = mDATA.aAction.aSkillGradeNum2 + mDATA.aAction.aSkillGradeNum1;
	tAttackInfo.mAttackActionValue4 = mDATA.aAction.aSort;
	for (i = 1; i < mPLAY->MAX_AVATAR_OBJECT; ++i)
	{
		if (mPLAY->mAVATAR_OBJECT[i].mCheckValidState)
		{
			if (mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState)
			{
				if (mPLAY->CheckPossibleAvatarTarget(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSort))
				{
					v1 = (int)mUTIL->ReturnLengthXYZ(mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation);
					if (mFACTOR->GetAttackRadius(mDATA.aAction.aSkillNumber) >= v1)
					{
						if (mPLAY->CheckPossibleTribeAttack(mPLAY->mAVATAR_OBJECT[i].mDATA.aTribe, mPLAY->mAVATAR_OBJECT[i].mDATA.aBattleTeam, mPLAY->mAVATAR_OBJECT[i].mDATA.aGuildName))
						{
							if (v4 < 10)
							{
								++v4;
								tAttackInfo.mServerIndex2 = mPLAY->mAVATAR_OBJECT[i].mServerIndex;
								tAttackInfo.mUniqueNumber2 = mPLAY->mAVATAR_OBJECT[i].mUniqueNumber;
								mTRANSFER->T_PROCESS_ATTACK_SEND(&tAttackInfo);
							}
						}
					}
				}
			}
		}
	}
}

void AVATAR_OBJECT::ProcessBAttackPacket(void)
{
	int i;

	for (i = 0; i < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[i].mCheckValidState; ++i)
		;
	if (i != mPLAY->MAX_EFFECT_OBJECT)
	{
		mPLAY->mEFFECT_OBJECT[i].mCheckValidState = 1;
		mPLAY->mEFFECT_OBJECT[i].mObjType = 1;
		mPLAY->mEFFECT_OBJECT[i].mObjSort = 1;
		mPLAY->mEFFECT_OBJECT[i].mServerIndex = mServerIndex;
		mPLAY->mEFFECT_OBJECT[i].mUniqueNumber = mUniqueNumber;
		switch (mDATA.aAction.aTargetObjectSort)
		{
		case 2:
			mPLAY->mEFFECT_OBJECT[i].mEffectTargetSort = 1;
			break;
		case 3:
			mPLAY->mEFFECT_OBJECT[i].mEffectTargetSort = 1;
			break;
		case 5:
			mPLAY->mEFFECT_OBJECT[i].mEffectTargetSort = 2;
			break;
		default:
			mPLAY->mEFFECT_OBJECT[i].mCheckValidState = 0;
			return;
		}
		mPLAY->mEFFECT_OBJECT[i].mTargetObjIndex = mDATA.aAction.aTargetObjectIndex;
		mPLAY->mEFFECT_OBJECT[i].mTargetUniqueIndex = mDATA.aAction.aTargetObjectUniqueNumber;
		mPLAY->mEFFECT_OBJECT[i].mEffectPTribe = mDATA.aPreviousTribe;
		mPLAY->mEFFECT_OBJECT[i].mEffectGender = mDATA.aGender;
		switch (mDATA.aAction.aSort)
		{
		case 54:
			mPLAY->mEFFECT_OBJECT[i].mMObjectIdx = 155;
			break;
		case 55:
			mPLAY->mEFFECT_OBJECT[i].mMObjectIdx = 191;
			break;
		case 57:
			mPLAY->mEFFECT_OBJECT[i].mMObjectIdx = 239;
			break;
		case 58:
			mPLAY->mEFFECT_OBJECT[i].mMObjectIdx = 275;
			break;
		case 73:
			mPLAY->mEFFECT_OBJECT[i].mMObjectIdx = 383;
			break;
		case 74:
			mPLAY->mEFFECT_OBJECT[i].mMObjectIdx = 419;
			break;
		case 89:
			mPLAY->mEFFECT_OBJECT[i].mMObjectIdx = 483;
			break;
		case 90:
			mPLAY->mEFFECT_OBJECT[i].mMObjectIdx = 486;
			break;
		default:
			mPLAY->mEFFECT_OBJECT[i].mCheckValidState = 0;
			return;
		}
		mPLAY->mEFFECT_OBJECT[i].mFrame = 0.0f;
		mPLAY->mEFFECT_OBJECT[i].mDstLocation[0] = mDATA.aAction.aLocation[0];
		if (bAvatarOnAnimal)
			mPLAY->mEFFECT_OBJECT[i].mDstLocation[1] = mDATA.aAction.aLocation[1] + 30.0f;
		else
			mPLAY->mEFFECT_OBJECT[i].mDstLocation[1] = mDATA.aAction.aLocation[1] + 15.0f;
		mPLAY->mEFFECT_OBJECT[i].mDstLocation[2] = mDATA.aAction.aLocation[2];
		mPLAY->mEFFECT_OBJECT[i].mAngle[0] = 0.0f;
		mPLAY->mEFFECT_OBJECT[i].mAngle[1] = mDATA.aAction.aFront;
		mPLAY->mEFFECT_OBJECT[i].mAngle[2] = 0.0f;
		mPLAY->mEFFECT_OBJECT[i].mLocation[0] = mPLAY->mEFFECT_OBJECT[i].mDstLocation[0];
		mPLAY->mEFFECT_OBJECT[i].mLocation[1] = mPLAY->mEFFECT_OBJECT[i].mDstLocation[1];
		mPLAY->mEFFECT_OBJECT[i].mLocation[2] = mPLAY->mEFFECT_OBJECT[i].mDstLocation[2];
		mPLAY->mEFFECT_OBJECT[i].mEffectBulletTime = 750.0f;
		switch (mDATA.aAction.aTargetObjectSort)
		{
		case 2:
			mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mCase = 1;
			break;
		case 3:
			mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mCase = 2;
			break;
		case 5:
			mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mCase = 3;
			break;
		default:
			mPLAY->mEFFECT_OBJECT[i].mCheckValidState = 0;
			return;
		}
		mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mServerIndex1 = mServerIndex;
		mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mUniqueNumber1 = mUniqueNumber;
		mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mServerIndex2 = mDATA.aAction.aTargetObjectIndex;
		mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mUniqueNumber2 = mDATA.aAction.aTargetObjectUniqueNumber;
		mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mSenderLocation[0] = mDATA.aAction.aLocation[0];
		mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mSenderLocation[1] = mDATA.aAction.aLocation[1];
		mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mSenderLocation[2] = mDATA.aAction.aLocation[2];
		mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mAttackActionValue1 = 2;
		mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mAttackActionValue2 = mDATA.aAction.aSkillNumber;
		mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mAttackActionValue3 = mDATA.aAction.aSkillGradeNum2 + mDATA.aAction.aSkillGradeNum1;
		mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mAttackActionValue4 = mDATA.aAction.aSort;
	}
}

void AVATAR_OBJECT::ProcessBAttackPacketForPartySkill(void)
{
	int i;
	int j;

	if (mDATA.aAction.aTargetObjectSort == 3)
	{
		for (i = 0; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || !mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState || mPLAY->mAVATAR_OBJECT[i].mServerIndex != mDATA.aAction.aTargetObjectIndex || mPLAY->mAVATAR_OBJECT[i].mUniqueNumber != mDATA.aAction.aTargetObjectUniqueNumber); ++i)
			;
		if (i != mPLAY->MAX_AVATAR_OBJECT && mPLAY->CheckPossibleAvatarTarget(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSort) && mUTIL->ReturnLengthXYZ(mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation) <= 300.0f)
		{
			for (j = 0; j < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[j].mCheckValidState; ++j)
				;
			if (j != mPLAY->MAX_EFFECT_OBJECT)
			{
				mPLAY->mEFFECT_OBJECT[j].mCheckValidState = 1;
				mPLAY->mEFFECT_OBJECT[j].mObjType = 12;
				mPLAY->mEFFECT_OBJECT[j].mObjSort = 1;
				mPLAY->mEFFECT_OBJECT[j].mServerIndex = mServerIndex;
				mPLAY->mEFFECT_OBJECT[j].mUniqueNumber = mUniqueNumber;
				mPLAY->mEFFECT_OBJECT[j].mEffectTargetSort = 1;
				mPLAY->mEFFECT_OBJECT[j].mTargetObjIndex = mDATA.aAction.aTargetObjectIndex;
				mPLAY->mEFFECT_OBJECT[j].mTargetUniqueIndex = mDATA.aAction.aTargetObjectUniqueNumber;
				mPLAY->mEFFECT_OBJECT[j].mMObjectIdx = 155;
				mPLAY->mEFFECT_OBJECT[j].mFrame = 0.0f;
				mPLAY->mEFFECT_OBJECT[j].mDstLocation[0] = mDATA.aAction.aLocation[0];
				if (bAvatarOnAnimal)
					mPLAY->mEFFECT_OBJECT[j].mDstLocation[1] = mDATA.aAction.aLocation[1] + 45.0f;
				else
					mPLAY->mEFFECT_OBJECT[j].mDstLocation[1] = mDATA.aAction.aLocation[1] + 30.0f;
				mPLAY->mEFFECT_OBJECT[j].mDstLocation[2] = mDATA.aAction.aLocation[2];
				mPLAY->mEFFECT_OBJECT[j].mAngle[0] = 0.0f;
				mPLAY->mEFFECT_OBJECT[j].mAngle[1] = mDATA.aAction.aFront;
				mPLAY->mEFFECT_OBJECT[j].mAngle[2] = 0.0f;
				mPLAY->mEFFECT_OBJECT[j].mLocation[0] = mPLAY->mEFFECT_OBJECT[j].mDstLocation[0];
				mPLAY->mEFFECT_OBJECT[j].mLocation[1] = mPLAY->mEFFECT_OBJECT[j].mDstLocation[1];
				mPLAY->mEFFECT_OBJECT[j].mLocation[2] = mPLAY->mEFFECT_OBJECT[j].mDstLocation[2];
				mPLAY->mEFFECT_OBJECT[j].mEffectBulletTime = 750.0f;
				mPLAY->mEFFECT_OBJECT[j].mAttackInfo.mCase = 2;
				mPLAY->mEFFECT_OBJECT[j].mAttackInfo.mServerIndex1 = mServerIndex;
				mPLAY->mEFFECT_OBJECT[j].mAttackInfo.mUniqueNumber1 = mUniqueNumber;
				mPLAY->mEFFECT_OBJECT[j].mAttackInfo.mServerIndex2 = mDATA.aAction.aTargetObjectIndex;
				mPLAY->mEFFECT_OBJECT[j].mAttackInfo.mUniqueNumber2 = mDATA.aAction.aTargetObjectUniqueNumber;
				mPLAY->mEFFECT_OBJECT[j].mAttackInfo.mSenderLocation[0] = mDATA.aAction.aLocation[0];
				mPLAY->mEFFECT_OBJECT[j].mAttackInfo.mSenderLocation[1] = mDATA.aAction.aLocation[1];
				mPLAY->mEFFECT_OBJECT[j].mAttackInfo.mSenderLocation[2] = mDATA.aAction.aLocation[2];
				mPLAY->mEFFECT_OBJECT[j].mAttackInfo.mAttackActionValue1 = 2;
				mPLAY->mEFFECT_OBJECT[j].mAttackInfo.mAttackActionValue2 = mDATA.aAction.aSkillNumber;
				mPLAY->mEFFECT_OBJECT[j].mAttackInfo.mAttackActionValue3 = mDATA.aAction.aSkillGradeNum2 + mDATA.aAction.aSkillGradeNum1;
				mPLAY->mEFFECT_OBJECT[j].mAttackInfo.mAttackActionValue4 = mDATA.aAction.aSort;
			}
		}
	}
}

BOOL AVATAR_OBJECT::ProcessForJumpRun(float tLocation1[3], float tLocation2[3], int tJumpStep, float tLocation3[3], float dTime)
{
	float v7;
	float v8;
	float v9;
	float v10;
	float v11;
	float v12;
	float v13;
	float v14;
	float v15;
	float v16;
	float tCoord[3] = { 0 };
	float v18;
	float v19;
	float v20;

	v18 = tLocation2[0] - tLocation1[0];
	v19 = tLocation2[1] - tLocation1[1];
	v20 = tLocation2[2] - tLocation1[2];
	v10 = v20 * v20 + v19 * v19 + v18 * v18;
	v9 = sqrtf(v10);
	if (v9 > 0.0f)
	{
		v18 = v18 / v9;
		v19 = v19 / v9;
		v20 = v20 / v9;
	}
	v12 = mUTIL->ReturnLengthXYZ(tLocation1, tLocation2);
	switch (tJumpStep)
	{
	case 1:
		v14 = tLocation1[0];
		v15 = tLocation1[1];
		v16 = tLocation1[2];
		tCoord[0] = (v18 * v12 + v18 * v12) / 5.0f + v14;
		tCoord[1] = (v19 * v12 + v19 * v12) / 5.0f + tLocation1[1] + v12;
		tCoord[2] = (v20 * v12 + v20 * v12) / 5.0f + tLocation1[2];
		v11 = 200.0f;
		break;
	case 2:
		v14 = (v18 * v12 + v18 * v12) / 5.0f + tLocation1[0];
		v15 = (v19 * v12 + v19 * v12) / 5.0f + tLocation1[1] + v12;
		v16 = (v20 * v12 + v20 * v12) / 5.0f + tLocation1[2];
		tCoord[0] = v18 * v12 * 3.0f / 5.0f + tLocation1[0];
		tCoord[1] = v19 * v12 * 3.0f / 5.0f + tLocation1[1] + v12;
		tCoord[2] = v20 * v12 * 3.0f / 5.0f + tLocation1[2];
		v11 = 100.0f;
		break;
	case 3:
		v14 = v18 * v12 * 3.0f / 5.0f + tLocation1[0];
		v15 = v19 * v12 * 3.0f / 5.0f + tLocation1[1] + v12;
		v16 = v20 * v12 * 3.0f / 5.0f + tLocation1[2];
		tCoord[0] = tLocation2[0];
		tCoord[1] = tLocation2[1];
		tCoord[2] = tLocation2[2];
		v11 = 300.0f;
		break;
	default:
		return FALSE;
	}
	v13 = mUTIL->ReturnLengthXYZ(tLocation3, tCoord);
	if (v13 >= v11 * dTime)
	{
		v18 = tCoord[0] - v14;
		v19 = tCoord[1] - v15;
		v20 = tCoord[2] - v16;
		v8 = v20 * v20 + v19 * v19 + v18 * v18;
		v7 = sqrtf(v8);
		if (v7 > 0.0f)
		{
			v18 = v18 / v7;
			v19 = v19 / v7;
			v20 = v20 / v7;
		}
		tLocation3[0] = v11 * dTime * v18 + tLocation3[0];
		tLocation3[1] = v11 * dTime * v19 + tLocation3[1];
		tLocation3[2] = v11 * dTime * v20 + tLocation3[2];
		return TRUE;
	}

	tLocation3[0] = tCoord[0];
	tLocation3[1] = tCoord[1];
	tLocation3[2] = tCoord[2];
	return FALSE;
}

void AVATAR_OBJECT::A001(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aType = 2 * mFACTOR->GetWeaponClass2(mDATA.aEquipForView);
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
		}
	}
}

void AVATAR_OBJECT::A002(int tObjIndex, float dTime)
{
	float a2a[3] = { 0 };
	int i;
	int a4;
	int j;
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
		mDATA.aAction.aFrame = mDATA.aAction.aFrame - v4;
	if (!tObjIndex)
	{
		mMYINFO->mTotalTargetNum = 0;
		if (strcmp(mDATA.aPartyName, aEmptyChar))
		{
			if (mDATA.aPShopState != 1)
			{
				for (i = 1; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || strcmp(mPLAY->mAVATAR_OBJECT[i].mDATA.aPartyName, mDATA.aPartyName) || mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSort != 64 || mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSkillValue != 1); ++i)
					;
				if (i != mPLAY->MAX_AVATAR_OBJECT && (mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSkillNumber != 80 || mMYINFO->mUseAvatar.aLevel1 >= 70))
				{
					for (a4 = 0; a4 < 4; ++a4)
					{
						if (mPLAY->GetPartySkillLocation(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aFront, mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSkillNumber, a4, a2a) && mUTIL->ReturnLengthXYZ(mDATA.aAction.aLocation, a2a) <= 10.0f)
						{
							for (j = 1; j < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[j].mCheckValidState || strcmp(mPLAY->mAVATAR_OBJECT[j].mDATA.aPartyName, mDATA.aPartyName) || mUTIL->ReturnLengthXYZ(mPLAY->mAVATAR_OBJECT[j].mDATA.aAction.aLocation, a2a) >= 20.0f); ++j)
								;
							if (j == mPLAY->MAX_AVATAR_OBJECT)
								break;
						}
					}
					if (a4 != 4)
						mMYINFO->A064(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aTargetObjectSort, mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aTargetObjectIndex, mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aTargetObjectUniqueNumber, mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSkillNumber, mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSkillGradeNum1, mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSkillGradeNum2, 0);
				}
			}
		}
	}
}

void AVATAR_OBJECT::A003(int tObjIndex, float dTime)
{
	int a6;
	float v4;
	float a4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
		mDATA.aAction.aFrame = mDATA.aAction.aFrame - v4;
	PlayActionSound(tObjIndex);
	a4 = 60.0f;
	if (mANIMAL_SYSTEM.GetAnimalIdx(mDATA.aAnimalNumber) != -1)
	{
		a4 = a4 * ANIMAL_MOVE_RATE;
	}
	if (mDATA.aEffectValueForView[7] > 0)
		a4 = (mDATA.aEffectValueForView[7] + 100.0f) * a4 * 0.01f;
	if (mDATA.aEffectValueForView[25] > 0)
		a4 = a4 * 0.5f;
	if (mDATA.aEffectValueForView[28] > 0)
		a4 = a4 * 0.9f;
	a4 = float(mUTIL->ReturnMoveUp(mDATA.aEquipForView[5][1]) * a4) + a4;
	if ((mDATA.aEquipForView[1][0] == 1407 || mDATA.aEquipForView[1][0] == 1409 || mDATA.aEquipForView[1][0] == 1405) && mDATA.aLevel1 <= 100)
		a4 = mFACTOR->GetFastRunSpeed(2, 8);
	if (a4 > MiniRunSpeed(mDATA.aEffectValueForView) && a4 < MaxRunSpeed(mDATA.aEffectValueForView))
	{
		if (!mGDATA->mZONE.mRANGE1.Move(mDATA.aAction.aLocation, mDATA.aAction.aTargetLocation, a4, dTime, &a6))
		{
			mDATA.aAction.aSort = 1;
			mDATA.aAction.aFrame = 0.0f;
			mDATA.aAction.aFront = mDATA.aAction.aTargetFront;
			if (!tObjIndex)
			{
				mDATA.aAction.aSkillNumber = 0;
				mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			}
			return;
		}
		if (a6)
		{
			mDATA.aAction.aSort = 1;
			mDATA.aAction.aFrame = 0.0f;
			mDATA.aAction.aFront = mDATA.aAction.aTargetFront;
			if (!tObjIndex)
			{
				mDATA.aAction.aSkillNumber = 0;
				mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			}
			return;
		}
	}
	else if ((mDATA.aEquipForView[1][0] == 1407 || mDATA.aEquipForView[1][0] == 1409 || mDATA.aEquipForView[1][0] == 1405) && mDATA.aLevel1 <= 100)
	{
		if (!mGDATA->mZONE.mRANGE1.Move(mDATA.aAction.aLocation, mDATA.aAction.aTargetLocation, a4, dTime, &a6))
		{
			mDATA.aAction.aSort = 1;
			mDATA.aAction.aFrame = 0.0f;
			mDATA.aAction.aFront = mDATA.aAction.aTargetFront;
			if (!tObjIndex)
			{
				mDATA.aAction.aSkillNumber = 0;
				mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			}
			return;
		}
		if (a6)
		{
			mDATA.aAction.aSort = 1;
			mDATA.aAction.aFrame = 0.0f;
			mDATA.aAction.aFront = mDATA.aAction.aTargetFront;
			if (!tObjIndex)
			{
				mDATA.aAction.aSkillNumber = 0;
				mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			}
			return;
		}
	}
	//mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
	if (!tObjIndex)
	{
		if (mApp->hPresentElapsedSeconds - mMYINFO->mSkillRunPostTime1 >= 0.5f)
		{
			mMYINFO->mSkillRunPostTime1 = mApp->hPresentElapsedSeconds;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
		}
		switch (mDATA.aAction.aTargetObjectSort)
		{
		case 1:
		case 2:
		case 3:
			if (!mMAIN->ProcessForGetAvatar2())
			{
				mDATA.aAction.aSort = 1;
				mDATA.aAction.aFrame = 0.0f;
				mDATA.aAction.aFront = mDATA.aAction.aTargetFront;
				mDATA.aAction.aSkillNumber = 0;
				mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			}
			break;
		case 4:
			if (!mMAIN->ProcessForGetNPC2())
			{
				mDATA.aAction.aSort = 1;
				mDATA.aAction.aFrame = 0.0f;
				mDATA.aAction.aFront = mDATA.aAction.aTargetFront;
				mDATA.aAction.aSkillNumber = 0;
				mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			}
			break;
		case 5:
			if (!mMAIN->ProcessForGetMonster2())
			{
				mDATA.aAction.aSort = 1;
				mDATA.aAction.aFrame = 0.0f;
				mDATA.aAction.aFront = mDATA.aAction.aTargetFront;
				mDATA.aAction.aSkillNumber = 0;
				mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			}
			break;
		case 6:
			if (mMAIN->CheckForInventory() && !mMAIN->ProcessForGetItem2())
			{
				mDATA.aAction.aSort = 1;
				mDATA.aAction.aFrame = 0.0f;
				mDATA.aAction.aFront = mDATA.aAction.aTargetFront;
				mDATA.aAction.aSkillNumber = 0;
				mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			}
			break;
		case 7:
			if (!mMAIN->ProcessForGetDeputyPShop2())
			{
				mDATA.aAction.aSort = 1;
				mDATA.aAction.aFrame = 0.0f;
				mDATA.aAction.aFront = mDATA.aAction.aTargetFront;
				mDATA.aAction.aSkillNumber = 0;
				mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			}
			break;
		}
	}
}

void AVATAR_OBJECT::A003_PET(int tObjIndex, float dTime)
{
	BOOL isArrive = FALSE;
	float iSpeed;

	iSpeed = 60.0f;
	if (mANIMAL_SYSTEM.GetAnimalIdx(mDATA.aAnimalNumber) != -1)
	{
		iSpeed = iSpeed * ANIMAL_MOVE_RATE;
	}
	if (mDATA.aEffectValueForView[7] > 0)
		iSpeed = (mDATA.aEffectValueForView[7] + 100.0f) * iSpeed * 0.01f;
	if (mDATA.aEffectValueForView[25] > 0)
		iSpeed = iSpeed * 0.5f;
	if (mDATA.aEffectValueForView[28] > 0)
		iSpeed = iSpeed * 0.9f;
	iSpeed = float(mUTIL->ReturnMoveUp(mDATA.aEquipForView[5][1]) * iSpeed) + iSpeed;
	if ((mDATA.aEquipForView[1][0] == 1407 || mDATA.aEquipForView[1][0] == 1409 || mDATA.aEquipForView[1][0] == 1405) && mDATA.aLevel1 <= 100)
		iSpeed = mFACTOR->GetFastRunSpeed(2, 8);

	mDATA.aAction.aPetFront = mDATA.aAction.aFront;
	if (!mGDATA->mZONE.mRANGE1.Move(mDATA.aAction.aPetLocation, mDATA.aAction.aPetTargetLocation, iSpeed, dTime, &isArrive))
	{
		if (!tObjIndex)
		{
			mTRANSFER->T_UPDATE_PET_ACTION_SEND(&mDATA.aAction);
		}
		return;
	}
	if (isArrive)
	{
		mDATA.aAction.aPetSort = 1;
		if (!tObjIndex)
		{
			mTRANSFER->T_UPDATE_PET_ACTION_SEND(&mDATA.aAction);
		}
	}
	else
	{
	LABEL_P138:
		if (!tObjIndex)
		{
			mTRANSFER->T_UPDATE_PET_ACTION_SEND(&mDATA.aAction);
		}/*
		if (!tObjIndex && mApp->hPresentElapsedSeconds - mMYINFO->mSkillRunPostTime1 >= 0.5f)
		{
			mMYINFO->mSkillRunPostTime1 = mApp->hPresentElapsedSeconds;
		}*/
	}
}

void AVATAR_OBJECT::A004(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aType = 2 * mFACTOR->GetWeaponClass2(mDATA.aEquipForView) + 1;
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
		}
	}
}

void AVATAR_OBJECT::A005(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aType = 2 * mFACTOR->GetWeaponClass2(mDATA.aEquipForView);
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
		}
	}
}

void AVATAR_OBJECT::A006(int tObjIndex, float dTime)
{
	int v3;
	float v4;
	float v6;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v6 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v6 > MiniAttackSpeed(mDATA.aEffectValueForView) && v6 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v6 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			if (!mMAIN->KEYBOARD6_FOR_SKILL())
			{
				v3 = mDATA.aAction.aTargetObjectSort;
				if (v3 == 2 || v3 == 3)
				{
					mMAIN->ProcessForGetAvatar3();
				}
				else if (v3 == 5)
				{
					mMAIN->ProcessForGetMonster3();
				}
			}
		}
	}
}

void AVATAR_OBJECT::A007(int tObjIndex, float dTime)
{
	int v3;
	float v5;
	float v6;

	v5 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v6 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v6 > MiniAttackSpeed(mDATA.aEffectValueForView) && v6 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v6 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v5)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			if (!mMAIN->KEYBOARD6_FOR_SKILL())
			{
				v3 = mDATA.aAction.aTargetObjectSort;
				if (v3 == 2 || v3 == 3)
				{
					mMAIN->ProcessForGetAvatar3();
				}
				else if (v3 == 5)
				{
					mMAIN->ProcessForGetMonster3();
				}
			}
		}
	}
}

void AVATAR_OBJECT::A008(int tObjIndex, float dTime)
{
	int v3;
	float v5;
	float v6;

	v5 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v6 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v6 > MiniAttackSpeed(mDATA.aEffectValueForView) && v6 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v6 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v5)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			if (!mMAIN->KEYBOARD6_FOR_SKILL())
			{
				v3 = mDATA.aAction.aTargetObjectSort;
				if (v3 == 2 || v3 == 3)
				{
					mMAIN->ProcessForGetAvatar3();
				}
				else if (v3 == 5)
				{
					mMAIN->ProcessForGetMonster3();
				}
			}
		}
	}
}

void AVATAR_OBJECT::A010(int tObjIndex, float dTime)
{
	int v3;
	float v5;

	v5 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v5)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			if (!mMAIN->KEYBOARD6_FOR_SKILL())
			{
				v3 = mDATA.aAction.aTargetObjectSort;
				if (v3 == 2 || v3 == 3)
				{
					mMAIN->ProcessForGetAvatar3();
				}
				else if (v3 == 5)
				{
					mMAIN->ProcessForGetMonster3();
				}
			}
		}
	}
}

void AVATAR_OBJECT::A011(int tObjIndex, float dTime)
{
	int v3;
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			if (!mMAIN->KEYBOARD6_FOR_SKILL())
			{
				v3 = mDATA.aAction.aTargetObjectSort;
				if (v3 == 2 || v3 == 3)
				{
					mMAIN->ProcessForGetAvatar3();
				}
				else if (v3 == 5)
				{
					mMAIN->ProcessForGetMonster3();
				}
			}
		}
	}
}

void AVATAR_OBJECT::A012(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
		mDATA.aAction.aFrame = (v4 - 1.0f);
}

void AVATAR_OBJECT::A013(int tObjIndex, float dTime)
{
	float v75;
	float tTargetLocation[3] = { 0 };
	int tZoneNumber;
	float v79;

	v79 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mCheckDeath)
	{
		mDeathFrame = mDeathFrame - dTime * 100.0f;
		if (mDeathFrame < 0.0f)
			mDeathFrame = 0.0f;
		tTargetLocation[0] = mDATA.aAction.aTargetLocation[0] * mDeathFrame * dTime + mDATA.aAction.aLocation[0];
		tTargetLocation[1] = mDATA.aAction.aLocation[1];
		tTargetLocation[2] = mDATA.aAction.aTargetLocation[2] * mDeathFrame * dTime + mDATA.aAction.aLocation[2];
		v75 = mDATA.aAction.aLocation[1] + 20.0f;
		if (mGDATA->mZONE.mRANGE1.GetYCoord(tTargetLocation[0], tTargetLocation[2], &tTargetLocation[1], 1, v75, 0, 1) && !mUTIL->Collision(tTargetLocation))
		{
			mDATA.aAction.aLocation[0] = tTargetLocation[0];
			mDATA.aAction.aLocation[1] = tTargetLocation[1];
			mDATA.aAction.aLocation[2] = tTargetLocation[2];
		}
	}
	if (mDATA.aAction.aFrame >= v79)
	{
		mDATA.aAction.aFrame = v79 - 1.0f;
		if (tObjIndex)
		{
			mCheckDeath = 0;
		}
		else if (mCheckDeath)
		{
			mCheckDeath = 0;

			//if ( tObjIndex == 0 )
			//{
			//    switch (mMYINFO->mPresentZoneNumber)
			//    {
			//    case 1:
			//    case 2:
			//    case 3:
			//    case 4:
			//        if ( mDATA.aTribe != 0 )
			//        {
			//            mBASICUI->Insert1(213);
			//            goto LABEL_97;
			//        }
			//        break;
			//    case 6:
			//    case 7:
			//    case 8:
			//    case 9:
			//        if ( mDATA.aTribe != 1 )
			//        {
			//            mBASICUI->Insert1(213);
			//            goto LABEL_97;
			//        }
			//        break;
			//    case 11:
			//    case 12:
			//    case 13:
			//    case 14:
			//        if ( mDATA.aTribe != 2 )
			//        {
			//            mBASICUI->Insert1(213);
			//            goto LABEL_97;
			//        }
			//        break;
			//    case 140:
			//    case 141:
			//    case 142:
			//    case 143:
			//        if ( mDATA.aTribe != 3 )
			//        {
			//            mBASICUI->Insert1(213);
			//            goto LABEL_97;
			//        }
			//        break;
			//    }
			//}

			//if ( mMYINFO->mPresentZoneNumber == 194 )
			//{
			//    mDeathTick = 20;
			//    mBASICUI->Insert1(861);
			//}
			//else 
			//if ( mMYINFO->mPresentZoneNumber == 291 )
			//{
			//    if ( IsMatchString(mPLAY->mWorldInfo.mGuildName2, mMYINFO->mUseAvatar.aGuildName) )
			//    {
			//        mDeathTick = 15;
			//        mBASICUI->Insert1(866);
			//    }
			//    else
			//    {
			//        mDeathTick = 30;
			//        mBASICUI->Insert1(1481);
			//    }
			//}
			//else

			switch (mMYINFO->mPresentZoneNumber)
			{
			case 38:
			case 2:
			case 3:
			case 4:

			case 7:
			case 8:
			case 9:

			case 12:
			case 13:
			case 14:

			case 141:
			case 142:
			case 143:
				mDeathTick = 10;
				break;
			default:
				mDeathTick = 5;
				break;
			}
			mBASICUI->Insert1(214 - mDeathTick);
			mMYINFO->mSkillRunPostTime1 = mApp->hPresentElapsedSeconds;
		}
		else if (mApp->hPresentElapsedSeconds - mMYINFO->mSkillRunPostTime1 >= 1.0f)
		{
			--mDeathTick;
			mMYINFO->mSkillRunPostTime1 = mApp->hPresentElapsedSeconds;
			switch (mDeathTick)
			{
			case 0:
				if (mMYINFO->mPresentZoneNumber > 324)
				{
				LABEL_97:
					if (mMYINFO->mPresentZoneNumber == FFAMAPNUM)
					{
						if (mDATA.aAction.aSkillNumber > 0 && mDATA.aAction.aSkillNumber <= 2)
							goto LABEL_99;
						if (!mZONEMOVEINFO->randomLocFFAArena(tTargetLocation))
							goto LABEL_99;

						mMYINFO->A000(tTargetLocation, 0, -1, 0, 0, 0, 0);
						return;

					}
					if (mDATA.aAction.aSkillNumber <= 0 || mDATA.aAction.aSkillNumber > 2)
					{
						tZoneNumber = mZONEMOVEINFO->ReturnNextZoneAfterDeath(mDATA.aTribe, mMYINFO->mPresentZoneNumber);
						if (!mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mDATA.aTribe, tZoneNumber, tTargetLocation))
							mZONEMOVEINFO->SetFirstCoord(tZoneNumber, tTargetLocation);
						if (tZoneNumber == mMYINFO->mPresentZoneNumber)
						{
							if (mMYINFO->mUseAvatar.aAutoState == 1 && (mMYINFO->mUseAvatar.aAutoTime > 0 || mMYINFO->mUseAvatar.aAutoTime2 > 0) && mMYINFO->mUseAvatar.aAutoHunt.death_cmd == 1 && !mMYINFO->mbIsPVPDie)
							{
								mPLAY->ReturnToBonSungAuto(1);
							}
							else
							{
								mMYINFO->A000(tTargetLocation, 0, -1, 0, 0, 0, 0);
								mMYINFO->mbIsPVPDie = 0;
							}
						}
						else if (!mMYINFO->mMoveZoneState)
						{
							mMYINFO->Teleport(3, 0, tZoneNumber, tTargetLocation);
						}
					}
					else
					{
					LABEL_99:
						mMYINFO->A000(mDATA.aAction.aLocation, 0, -1, 0, 0, 0, 0);
					}
				}
				else
				{
					if (mMYINFO->mPresentZoneNumber == 324)
					{
						if (!mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mDATA.aBattleTeam, 324, tTargetLocation))
							mZONEMOVEINFO->SetFirstCoord(324, tTargetLocation);
					}
					else
					{
						switch (mMYINFO->mPresentZoneNumber)
						{
						case 49:
						case 51:
						case 53:
						case 120:
						case 121:
						case 122:
						case 146:
						case 147:
						case 148:
						case 149:
						case 150:
						case 151:
						case 152:
						case 153:
						case 154:
						case 155:
						case 156:
						case 157:
						case 158:
						case 159:
						case 160:
						case 161:
						case 162:
						case 163:
						case 164:
						case 295:
						case 296:
							if ((mDATA.aAction.aSkillNumber <= 0 || mDATA.aAction.aSkillNumber > 2) && mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, mMYINFO->mPresentZoneNumber, tTargetLocation))
								break;
							goto LABEL_99;
						case 138:
						case 139:
						case 165:
						case 166:
							if (mDATA.aAction.aSkillNumber > 0 && mDATA.aAction.aSkillNumber <= 2)
								goto LABEL_99;
							if (!mNPCUI->FourGuildZoneCoord(mDATA.aTribe, mDATA.aGuildName, tTargetLocation))
								mMYINFO->A000(mDATA.aAction.aLocation, 0, -1, 0, 0, 0, 0);
							break;
						case 194:
							if (mDATA.aAction.aSkillNumber > 0 && mDATA.aAction.aSkillNumber <= 2 || !mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, mMYINFO->mPresentZoneNumber, tTargetLocation))
								goto LABEL_99;
							break;
						case 195:
						case 196:
						case 197:
						case 198:
						case 199:
							if (mDATA.aAction.aSkillNumber > 0 && mDATA.aAction.aSkillNumber <= 2 || !mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, mMYINFO->mPresentZoneNumber, tTargetLocation))
								goto LABEL_99;
							break;
						case 250:
						case 267:
						case 268:
						case 269:
							if (mDATA.aAction.aSkillNumber > 0 && mDATA.aAction.aSkillNumber <= 2 || !mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, mMYINFO->mPresentZoneNumber, tTargetLocation))
								goto LABEL_99;
							break;
						case 270:
						case 271:
						case 272:
						case 273:
						case 274:
							if (mDATA.aAction.aSkillNumber > 0 && mDATA.aAction.aSkillNumber <= 2)
								goto LABEL_99;
							if (mDATA.aBattleTeam == 1)
							{
								tTargetLocation[0] = -2.0f;
								tTargetLocation[1] = 0.0f;
								tTargetLocation[2] = 5.0f;
							}
							else
							{
								tTargetLocation[0] = 0.0f;
								tTargetLocation[1] = 0.0f;
								tTargetLocation[2] = 4001.0f;
							}
							break;
						case 291:
							if (mDATA.aAction.aSkillNumber > 0 && mDATA.aAction.aSkillNumber <= 2)
								goto LABEL_99;
							if (!strcmp(mPLAY->mWorldInfo.mGuildName1, mDATA.aGuildName))
							{
								tTargetLocation[0] = 1.0f;
								tTargetLocation[1] = 238.0f;
								tTargetLocation[2] = 7959.0f;
							}
							else
							{
								tTargetLocation[0] = -8.0f;
								tTargetLocation[1] = 15.0f;
								tTargetLocation[2] = -37.0f;
							}
							break;
						case 124:
							//tTargetLocation[0] = 0.0f;
							//tTargetLocation[1] = 36.0f;
							//tTargetLocation[2] = -209.0f;
							tTargetLocation[0] = -2.0f;
							tTargetLocation[1] = 36.0f;
							tTargetLocation[2] = -370.0f;
							break;
						default:
							goto LABEL_97;
						}
					}
					mMYINFO->A000(tTargetLocation, 0, -1, 0, 0, 0, 0);
				}
				break;
			case 1:
			case 2:
			case 3:
			case 4:
			case 5:
			case 6:
			case 7:
			case 8:
			case 9:
			case 10:
				mBASICUI->Insert1(214 - mDeathTick);
				break;
			case 11:
			case 12:
			case 13:
			case 14:
			case 15:
			case 16:
			case 17:
			case 18:
			case 19:
			case 20:
				mBASICUI->Insert1(881 - mDeathTick);
				break;
			case 21:
			case 22:
			case 23:
			case 24:
			case 25:
			case 26:
			case 27:
			case 28:
			case 29:
				mBASICUI->Insert1(1511 - mDeathTick);
				break;
			}
		}
	}
}

void AVATAR_OBJECT::A014(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aType = 2 * mFACTOR->GetWeaponClass2(mDATA.aEquipForView);
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
		}
	}
}

void AVATAR_OBJECT::A015(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
		mDATA.aAction.aFrame = mDATA.aAction.aFrame - v4;
}

void AVATAR_OBJECT::A016(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
		mDATA.aAction.aFrame = mDATA.aAction.aFrame - v4;
}

void AVATAR_OBJECT::A017(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aType = 2 * mFACTOR->GetWeaponClass2(mDATA.aEquipForView);
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			if (mDATA.aAction.aSkillNumber == 1)
			{
				//mMYINFO->mUseAvatar.aBottleIndex = mMYINFO->mBottleIndex;
				mTRANSFER->T_BOTTLE_STATE_SEND(0, mMYINFO->mBottleIndex);
				mDATA.aAction.aSkillNumber = 0;
			}
			else if (mDATA.aAction.aSkillNumber == 2)
			{
				mTRANSFER->T_BOTTLE_STATE_SEND(0, mMYINFO->mUseAvatar.aBottleIndex);
				mDATA.aAction.aSkillNumber = 0;
			}
			else
			{
				mDATA.aAction.aSkillNumber = 0;
				mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
				if (!(rand() % 3))
					mMYINFO->A017();
			}
		}
	}
}

void AVATAR_OBJECT::A018(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aType = 2 * mFACTOR->GetWeaponClass2(mDATA.aEquipForView);
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
		}
	}
}

void AVATAR_OBJECT::A019(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 19;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
		}
	}
}

void AVATAR_OBJECT::A020(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
		mDATA.aAction.aFrame = mDATA.aAction.aFrame - v4;
}

void AVATAR_OBJECT::A021(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aType = 2 * mFACTOR->GetWeaponClass2(mDATA.aEquipForView);
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
		}
	}
}

void AVATAR_OBJECT::A022(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aType = 2 * mFACTOR->GetWeaponClass2(mDATA.aEquipForView);
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
		}
	}
}

void AVATAR_OBJECT::A023(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aType = 2 * mFACTOR->GetWeaponClass2(mDATA.aEquipForView);
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
		}
	}
}

void AVATAR_OBJECT::A024(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aType = 2 * mFACTOR->GetWeaponClass2(mDATA.aEquipForView);
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
		}
	}
}

void AVATAR_OBJECT::A031(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 31;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
	}
}

void AVATAR_OBJECT::A032(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
		mDATA.aAction.aFrame = mDATA.aAction.aFrame - v4;
}

void AVATAR_OBJECT::A033(int tObjIndex, float dTime)
{
	int a6;
	float v4;
	float v6;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
		mDATA.aAction.aFrame = mDATA.aAction.aFrame - v4;
	v6 = mSKILL->ReturnSkillValue(mDATA.aAction.aSkillNumber, mDATA.aAction.aSkillGradeNum2 + mDATA.aAction.aSkillGradeNum1, 6);
	if (mANIMAL_SYSTEM.GetAnimalIdx(mDATA.aAnimalNumber) != -1)
	{
		v6 = v6 * ANIMAL_MOVE_RATE;
	}
	if (mDATA.aEffectValueForView[7] > 0)
		v6 = (mDATA.aEffectValueForView[7] + 100.0f) * v6 * 0.01f;
	if (mDATA.aEffectValueForView[25] > 0)
		v6 = v6 * 0.5f;
	if (mDATA.aEffectValueForView[28] > 0)
		v6 = v6 * 0.9f;
	v6 = (mUTIL->ReturnMoveUp(mDATA.aEquipForView[5][1]) * v6) + v6;
	if (v6 <= MiniFastRunSpeed(mDATA.aEffectValueForView) || v6 >= MaxFastRunSpeed(mDATA.aEffectValueForView))
		goto LABEL_138;

	if (!mGDATA->mZONE.mRANGE1.Move(mDATA.aAction.aLocation, mDATA.aAction.aTargetLocation, v6, dTime, &a6))
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
		}
		return;
	}
	if (a6)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
		}
	}
	else
	{
	LABEL_138:
		if (!tObjIndex)
		{
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
		}
		if (!tObjIndex && mApp->hPresentElapsedSeconds - mMYINFO->mSkillRunPostTime1 >= 0.5f)
		{
			mMYINFO->mSkillRunPostTime1 = mApp->hPresentElapsedSeconds;
		}
	}
}

void AVATAR_OBJECT::A033_PET(int tObjIndex, float dTime)
{
	BOOL isArrive = FALSE;
	float iSpeed;

	iSpeed = mSKILL->ReturnSkillValue(mDATA.aAction.aSkillNumber, mDATA.aAction.aSkillGradeNum2 + mDATA.aAction.aSkillGradeNum1, 6);
	if (mANIMAL_SYSTEM.GetAnimalIdx(mDATA.aAnimalNumber) != -1)
	{
		iSpeed = iSpeed * ANIMAL_MOVE_RATE;
	}
	if (mDATA.aEffectValueForView[7] > 0)
		iSpeed = (mDATA.aEffectValueForView[7] + 100.0f) * iSpeed * 0.01f;
	if (mDATA.aEffectValueForView[25] > 0)
		iSpeed = iSpeed * 0.5f;
	if (mDATA.aEffectValueForView[28] > 0)
		iSpeed = iSpeed * 0.9f;
	iSpeed = (mUTIL->ReturnMoveUp(mDATA.aEquipForView[5][1]) * iSpeed) + iSpeed;
	if (iSpeed <= MiniFastRunSpeed(mDATA.aEffectValueForView) || iSpeed >= MaxFastRunSpeed(mDATA.aEffectValueForView))
		goto LABEL_P138;

	if (!mGDATA->mZONE.mRANGE1.Move(mDATA.aAction.aPetLocation, mDATA.aAction.aPetTargetLocation, iSpeed, dTime, &isArrive))
	{
		if (!tObjIndex)
		{
			mTRANSFER->T_UPDATE_PET_ACTION_SEND(&mDATA.aAction);
		}
		return;
	}
	if (isArrive)
	{
		mDATA.aAction.aPetSort = 1;
		if (!tObjIndex)
		{
			mTRANSFER->T_UPDATE_PET_ACTION_SEND(&mDATA.aAction);
		}
	}
	else
	{
	LABEL_P138:
		if (!tObjIndex)
		{
			mTRANSFER->T_UPDATE_PET_ACTION_SEND(&mDATA.aAction);
		}/*
		if (!tObjIndex && mApp->hPresentElapsedSeconds - mMYINFO->mSkillRunPostTime1 >= 0.5f)
		{
			mMYINFO->mSkillRunPostTime1 = mApp->hPresentElapsedSeconds;
		}*/
	}
}

void AVATAR_OBJECT::A034(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 34;
		mDATA.aAction.aFrame = 0.0f;
	}
}

void AVATAR_OBJECT::A035(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
		mDATA.aAction.aFrame = (v4 - 1.0f);
	if (!ProcessForJumpRun(mLocation, mDATA.aAction.aTargetLocation, 1, mDATA.aAction.aLocation, dTime))
	{
		mDATA.aAction.aSort = 35;
		mDATA.aAction.aFrame = 0.0f;
		PlayActionSound(tObjIndex);
	}
}

void AVATAR_OBJECT::A036(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
		mDATA.aAction.aFrame = (v4 - 1);
	if (!ProcessForJumpRun(mLocation, mDATA.aAction.aTargetLocation, 2, mDATA.aAction.aLocation, dTime))
	{
		mDATA.aAction.aSort = 36;
		mDATA.aAction.aFrame = 0.0f;
	}
}

void AVATAR_OBJECT::A037(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
		mDATA.aAction.aFrame = (v4 - 1);
	if (!ProcessForJumpRun(mLocation, mDATA.aAction.aTargetLocation, 3, mDATA.aAction.aLocation, dTime))
	{
		mDATA.aAction.aSort = 37;
		mDATA.aAction.aFrame = 0.0f;
		PlayActionSound(tObjIndex);
	}
}

void AVATAR_OBJECT::A038(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aType = 2 * mFACTOR->GetWeaponClass2(mDATA.aEquipForView);
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
		}
	}
}

void AVATAR_OBJECT::A039(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aType = 2 * mFACTOR->GetWeaponClass2(mDATA.aEquipForView);
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mMAIN->KEYBOARD6_FOR_SKILL();
		}
	}
}

void AVATAR_OBJECT::A040(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aType = 2 * mFACTOR->GetWeaponClass2(mDATA.aEquipForView);
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mMAIN->KEYBOARD6_FOR_SKILL();
		}
	}
}

void AVATAR_OBJECT::A041(int tObjIndex, float dTime)
{
	float v3;
	float v4;

	if (!tObjIndex)
	{
		if (!mMYINFO->CheckAction041State(mDATA.aAction.aSkillNumber))
		{
			mMYINFO->A001();
			return;
		}
		if (
			(mDATA.unk_624 <= 0 && (mApp->hPresentElapsedSeconds - mMYINFO->mSkillRunPostTime1 >= 1.0f)) ||
			(mDATA.unk_624 && (mApp->hPresentElapsedSeconds - mMYINFO->mSkillRunPostTime1 + mApp->hPresentElapsedSeconds - mMYINFO->mSkillRunPostTime1 >= 1.0f))
			)
		{
			mDATA.aAction.aType = 2 * mFACTOR->GetWeaponClass2(mDATA.aEquipForView) + 1;
			mDATA.aAction.aSort = 1;
			mDATA.aAction.aFrame = 0.0f;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mDATA.aAction.aSkillNumber = 0;
			mMYINFO->A001();
			return;
		}
	}
	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	if (mDATA.unk_624 <= 0)
		v3 = dTime * 30.0f + mDATA.aAction.aFrame;
	else
		v3 = dTime * 60.0f + mDATA.aAction.aFrame;
	mDATA.aAction.aFrame = v3;
	if (mDATA.aAction.aFrame >= v4)
		mDATA.aAction.aFrame = (v4 - 1.0f);
}

void AVATAR_OBJECT::A042(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aType = 2 * mFACTOR->GetWeaponClass2(mDATA.aEquipForView);
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mDATA.aAction.aSkillNumber = 0;
		}
	}
}

void AVATAR_OBJECT::A043(int tObjIndex, float dTime)
{
	int v3;
	float v4;
	float v6;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v6 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v6 > MiniAttackSpeed(mDATA.aEffectValueForView) && v6 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v6 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			if (!mMAIN->KEYBOARD6_FOR_SKILL())
			{
				v3 = mDATA.aAction.aTargetObjectSort;
				if (v3 == 2 || v3 == 3)
				{
					mMAIN->ProcessForGetAvatar3();
				}
				else if (v3 == 5)
				{
					mMAIN->ProcessForGetMonster3();
				}
			}
		}
	}
}

void AVATAR_OBJECT::A044(int tObjIndex, float dTime)
{
	int v3;
	float v4;
	float v6;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v6 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v6 > MiniAttackSpeed(mDATA.aEffectValueForView) && v6 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v6 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			if (!mMAIN->KEYBOARD6_FOR_SKILL())
			{
				v3 = mDATA.aAction.aTargetObjectSort;
				if (v3 == 2 || v3 == 3)
				{
					mMAIN->ProcessForGetAvatar3();
				}
				else if (v3 == 5)
				{
					mMAIN->ProcessForGetMonster3();
				}
			}
		}
	}
}

void AVATAR_OBJECT::A045(int tObjIndex, float dTime)
{
	float v4;
	float v5;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v5 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v5 > MiniAttackSpeed(mDATA.aEffectValueForView) && v5 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v5 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mMAIN->KEYBOARD6_FOR_SKILL();
		}
	}
}

void AVATAR_OBJECT::A046(int tObjIndex, float dTime)
{
	int v3;
	float v4;
	float v6;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v6 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v6 > MiniAttackSpeed(mDATA.aEffectValueForView) && v6 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v6 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			if (!mMAIN->KEYBOARD6_FOR_SKILL())
			{
				v3 = mDATA.aAction.aTargetObjectSort;
				if (v3 == 2 || v3 == 3)
				{
					mMAIN->ProcessForGetAvatar3();
				}
				else if (v3 == 5)
				{
					mMAIN->ProcessForGetMonster3();
				}
			}
		}
	}
}

void AVATAR_OBJECT::A047(int tObjIndex, float dTime)
{
	int v3;
	float v4;
	float v6;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v6 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v6 > MiniAttackSpeed(mDATA.aEffectValueForView) && v6 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v6 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			if (!mMAIN->KEYBOARD6_FOR_SKILL())
			{
				v3 = mDATA.aAction.aTargetObjectSort;
				if (v3 == 2 || v3 == 3)
				{
					mMAIN->ProcessForGetAvatar3();
				}
				else if (v3 == 5)
				{
					mMAIN->ProcessForGetMonster3();
				}
			}
		}
	}
}

void AVATAR_OBJECT::A049(int tObjIndex, float dTime)
{
	int v3;
	float v4;
	float v6;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v6 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v6 > MiniAttackSpeed(mDATA.aEffectValueForView) && v6 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v6 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			if (!mMAIN->KEYBOARD6_FOR_SKILL())
			{
				v3 = mDATA.aAction.aTargetObjectSort;
				if (v3 == 2 || v3 == 3)
				{
					mMAIN->ProcessForGetAvatar3();
				}
				else if (v3 == 5)
				{
					mMAIN->ProcessForGetMonster3();
				}
			}
		}
	}
}

void AVATAR_OBJECT::A050(int tObjIndex, float dTime)
{
	int v3;
	float v4;
	float v6;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v6 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v6 > MiniAttackSpeed(mDATA.aEffectValueForView) && v6 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v6 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			if (!mMAIN->KEYBOARD6_FOR_SKILL())
			{
				v3 = mDATA.aAction.aTargetObjectSort;
				if (v3 == 2 || v3 == 3)
				{
					mMAIN->ProcessForGetAvatar3();
				}
				else if (v3 == 5)
				{
					mMAIN->ProcessForGetMonster3();
				}
			}
		}
	}
}

void AVATAR_OBJECT::A051(int tObjIndex, float dTime)
{
	float v4;
	float v5;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v5 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v5 > MiniAttackSpeed(mDATA.aEffectValueForView) && v5 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v5 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mMAIN->KEYBOARD6_FOR_SKILL();
		}
	}
}

void AVATAR_OBJECT::A052(int tObjIndex, float dTime)
{
	int v3;
	float v4;
	float v6;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v6 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v6 > MiniAttackSpeed(mDATA.aEffectValueForView) && v6 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v6 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			if (!mMAIN->KEYBOARD6_FOR_SKILL())
			{
				v3 = mDATA.aAction.aTargetObjectSort;
				if (v3 == 2 || v3 == 3)
				{
					mMAIN->ProcessForGetAvatar3();
				}
				else if (v3 == 5)
				{
					mMAIN->ProcessForGetMonster3();
				}
			}
		}
	}
}

void AVATAR_OBJECT::A053(int tObjIndex, float dTime)
{
	int v3;
	float v4;
	float v6;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v6 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v6 > MiniAttackSpeed(mDATA.aEffectValueForView) && v6 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v6 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			if (!mMAIN->KEYBOARD6_FOR_SKILL())
			{
				v3 = mDATA.aAction.aTargetObjectSort;
				if (v3 == 2 || v3 == 3)
				{
					mMAIN->ProcessForGetAvatar3();
				}
				else if (v3 == 5)
				{
					mMAIN->ProcessForGetMonster3();
				}
			}
		}
	}
}

void AVATAR_OBJECT::A055(int tObjIndex, float dTime)
{
	float v4;
	float v5;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v5 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v5 > MiniAttackSpeed(mDATA.aEffectValueForView) && v5 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v5 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mMAIN->KEYBOARD6_FOR_SKILL();
		}
	}
}

void AVATAR_OBJECT::A056(int tObjIndex, float dTime)
{
	float v4;
	float v5;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v5 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v5 > MiniAttackSpeed(mDATA.aEffectValueForView) && v5 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v5 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mMAIN->KEYBOARD6_FOR_SKILL();
		}
	}
}

void AVATAR_OBJECT::A057(int tObjIndex, float dTime)
{
	float v4;
	float v5;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v5 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v5 > MiniAttackSpeed(mDATA.aEffectValueForView) && v5 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v5 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mMAIN->KEYBOARD6_FOR_SKILL();
		}
	}
}

void AVATAR_OBJECT::A058(int tObjIndex, float dTime)
{
	float v4;
	float v5;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v5 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v5 > MiniAttackSpeed(mDATA.aEffectValueForView) && v5 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v5 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mMAIN->KEYBOARD6_FOR_SKILL();
		}
	}
}

void AVATAR_OBJECT::A059(int tObjIndex, float dTime)
{
	float v4;
	float v5;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v5 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v5 > MiniAttackSpeed(mDATA.aEffectValueForView) && v5 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v5 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mMAIN->KEYBOARD6_FOR_SKILL();
		}
	}
}

void AVATAR_OBJECT::A061(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mDATA.aAction.aSkillNumber = 0;
		}
	}
}

void AVATAR_OBJECT::A062(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mDATA.aAction.aSkillNumber = 0;
		}
	}
}

void AVATAR_OBJECT::A063(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mDATA.aAction.aSkillNumber = 0;
		}
	}
}

void AVATAR_OBJECT::A064(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 64;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
	}
}

void AVATAR_OBJECT::A065(int tObjIndex, float dTime)
{
	float tCoord[3] = { 0 };
	int a4;
	int i;
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
		mDATA.aAction.aFrame = mDATA.aAction.aFrame - v4;
	if (!tObjIndex)
	{
		if (!strcmp(mDATA.aPartyName, aEmptyChar))
		{
			mMYINFO->A001();
			return;
		}
		if (mDATA.aAction.aSkillValue)
		{
			for (a4 = 0; a4 < 4 && mPLAY->GetPartySkillLocation(mDATA.aAction.aFront, mDATA.aAction.aLocation, mDATA.aAction.aSkillNumber, a4, tCoord); ++a4)
			{
				for (i = 1; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || strcmp(mPLAY->mAVATAR_OBJECT[i].mDATA.aPartyName, mDATA.aPartyName) || mUTIL->ReturnLengthXYZ(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation, tCoord) > 10.0f || mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSort != 64); ++i)
					;
				if (i == mPLAY->MAX_AVATAR_OBJECT)
					break;
			}
			if (a4 >= 4)
				mMYINFO->A065(mDATA.aAction.aLocation, mDATA.aAction.aTargetObjectSort, mDATA.aAction.aTargetObjectIndex, mDATA.aAction.aTargetObjectUniqueNumber, mDATA.aAction.aSkillNumber, mDATA.aAction.aSkillGradeNum1, mDATA.aAction.aSkillGradeNum2, 1);
		}
		else
		{
			for (a4 = 1; a4 < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[a4].mCheckValidState || strcmp(mPLAY->mAVATAR_OBJECT[a4].mDATA.aPartyName, mDATA.aPartyName) || mPLAY->mAVATAR_OBJECT[a4].mDATA.aAction.aSort != 64 && mPLAY->mAVATAR_OBJECT[a4].mDATA.aAction.aSort != 65 || mPLAY->mAVATAR_OBJECT[a4].mDATA.aAction.aSkillValue != 1); ++a4)
				;
			if (a4 == mPLAY->MAX_AVATAR_OBJECT)
			{
				mMYINFO->A001();
				return;
			}
			if (mPLAY->mAVATAR_OBJECT[a4].mDATA.aAction.aSort == 65)
				mMYINFO->A065(mPLAY->mAVATAR_OBJECT[a4].mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[a4].mDATA.aAction.aTargetObjectSort, mPLAY->mAVATAR_OBJECT[a4].mDATA.aAction.aTargetObjectIndex, mPLAY->mAVATAR_OBJECT[a4].mDATA.aAction.aTargetObjectUniqueNumber, mPLAY->mAVATAR_OBJECT[a4].mDATA.aAction.aSkillNumber, mPLAY->mAVATAR_OBJECT[a4].mDATA.aAction.aSkillGradeNum1, mPLAY->mAVATAR_OBJECT[a4].mDATA.aAction.aSkillGradeNum2, 0);
		}
	}
}

void AVATAR_OBJECT::A066(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aType = 2 * mFACTOR->GetWeaponClass2(mDATA.aEquipForView);
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		switch (mDATA.aAction.aSkillNumber)
		{
		case 76:
			if (!tObjIndex)
				goto LABEL_19;
			break;
		case 77:
			if (!tObjIndex)
				goto LABEL_19;
			break;
		case 78:
			ProcessBAttackPacketForPartySkill();
			if (!tObjIndex)
			{
				mDATA.aAction.aSkillNumber = 0;
				mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			}
			break;
		case 79:
			if (!tObjIndex)
				goto LABEL_19;
			break;
		case 80:
			if (!tObjIndex)
			{
				if (mDATA.aAction.aSkillValue == 1)
					ProcessRAttackPacketForPartySkill();
				mDATA.aAction.aSkillNumber = 0;
				mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
				mMAIN->KEYBOARD6_FOR_SKILL();
			}
			break;
		case 81:
			if (!tObjIndex)
			{
			LABEL_19:
				mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
				mDATA.aAction.aSkillNumber = 0;
			}
			break;
		default:
			return;
		}
	}
}

void AVATAR_OBJECT::A067(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aType = 2 * mFACTOR->GetWeaponClass2(mDATA.aEquipForView);
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mDATA.aAction.aSkillNumber = 0;
		}
	}
}

void AVATAR_OBJECT::A068(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aType = 2 * mFACTOR->GetWeaponClass2(mDATA.aEquipForView);
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mDATA.aAction.aSkillNumber = 0;
		}
	}
}

void AVATAR_OBJECT::A069(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aType = 2 * mFACTOR->GetWeaponClass2(mDATA.aEquipForView);
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mDATA.aAction.aSkillNumber = 0;
		}
	}
}

void AVATAR_OBJECT::A070(int tObjIndex, float dTime)
{
	int v3;
	float v4;
	float v6;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v6 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v6 > MiniAttackSpeed(mDATA.aEffectValueForView) && v6 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v6 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			if (!mMAIN->KEYBOARD6_FOR_SKILL())
			{
				v3 = mDATA.aAction.aTargetObjectSort;
				if (v3 == 2 || v3 == 3)
				{
					mMAIN->ProcessForGetAvatar3();
				}
				else if (v3 == 5)
				{
					mMAIN->ProcessForGetMonster3();
				}
			}
		}
	}
}

void AVATAR_OBJECT::A071(int tObjIndex, float dTime)
{
	int v3;
	float v4;
	float v6;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v6 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v6 > MiniAttackSpeed(mDATA.aEffectValueForView) && v6 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v6 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			if (!mMAIN->KEYBOARD6_FOR_SKILL())
			{
				v3 = mDATA.aAction.aTargetObjectSort;
				if (v3 == 2 || v3 == 3)
				{
					mMAIN->ProcessForGetAvatar3();
				}
				else if (v3 == 5)
				{
					mMAIN->ProcessForGetMonster3();
				}
			}
		}
	}
}

void AVATAR_OBJECT::A072(int tObjIndex, float dTime)
{
	int v3;
	float v4;
	float v6;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v6 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v6 > MiniAttackSpeed(mDATA.aEffectValueForView) && v6 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v6 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			if (!mMAIN->KEYBOARD6_FOR_SKILL())
			{
				v3 = mDATA.aAction.aTargetObjectSort;
				if (v3 == 2 || v3 == 3)
				{
					mMAIN->ProcessForGetAvatar3();
				}
				else if (v3 == 5)
				{
					mMAIN->ProcessForGetMonster3();
				}
			}
		}
	}
}

void AVATAR_OBJECT::A073(int tObjIndex, float dTime)
{
	int v3;
	float v4;
	float v6;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v6 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v6 > MiniAttackSpeed(mDATA.aEffectValueForView) && v6 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v6 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			if (!mMAIN->KEYBOARD6_FOR_SKILL())
			{
				v3 = mDATA.aAction.aTargetObjectSort;
				if (v3 == 2 || v3 == 3)
				{
					mMAIN->ProcessForGetAvatar3();
				}
				else if (v3 == 5)
				{
					mMAIN->ProcessForGetMonster3();
				}
			}
		}
	}
}

void AVATAR_OBJECT::A074(int tObjIndex, float dTime)
{
	float v4;
	float v5;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v5 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v5 > MiniAttackSpeed(mDATA.aEffectValueForView) && v5 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v5 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mMAIN->KEYBOARD6_FOR_SKILL();
		}
	}
}

void AVATAR_OBJECT::A075(int tObjIndex, float dTime)
{
	float v4;
	float v5;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v5 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v5 > MiniAttackSpeed(mDATA.aEffectValueForView) && v5 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v5 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mMAIN->KEYBOARD6_FOR_SKILL();
		}
	}
}

void AVATAR_OBJECT::A076(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aType = 2 * mFACTOR->GetWeaponClass2(mDATA.aEquipForView);
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mDATA.aAction.aSkillNumber = 0;
		}
	}
}

void AVATAR_OBJECT::A077(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aType = 2 * mFACTOR->GetWeaponClass2(mDATA.aEquipForView);
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		if (!tObjIndex)
		{
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mDATA.aAction.aSkillNumber = 0;
			mMAIN->KEYBOARD6_FOR_SKILL();
		}
	}
}

void AVATAR_OBJECT::A082(int tObjIndex, float dTime)
{
	float v4;
	float v5;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v5 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v5 > MiniAttackSpeed(mDATA.aEffectValueForView) && v5 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v5 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mMAIN->KEYBOARD6_FOR_SKILL();
		}
	}
}

void AVATAR_OBJECT::A083(int tObjIndex, float dTime)
{
	float v4;
	float v5;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v5 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v5 > MiniAttackSpeed(mDATA.aEffectValueForView) && v5 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v5 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mMAIN->KEYBOARD6_FOR_SKILL();
		}
	}
}

void AVATAR_OBJECT::A084(int tObjIndex, float dTime)
{
	float v4;
	float v5;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v5 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v5 > MiniAttackSpeed(mDATA.aEffectValueForView) && v5 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v5 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mMAIN->KEYBOARD6_FOR_SKILL();
		}
	}
}

void AVATAR_OBJECT::A086(int tObjIndex, float dTime)
{
	int v3;
	float v4;
	float v6;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v6 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v6 > MiniAttackSpeed(mDATA.aEffectValueForView) && v6 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v6 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			if (!mMAIN->KEYBOARD6_FOR_SKILL())
			{
				v3 = mDATA.aAction.aTargetObjectSort;
				if (v3 == 2 || v3 == 3)
				{
					mMAIN->ProcessForGetAvatar3();
				}
				else if (v3 == 5)
				{
					mMAIN->ProcessForGetMonster3();
				}
			}
		}
	}
}

void AVATAR_OBJECT::A087(int tObjIndex, float dTime)
{
	int v3;
	float v4;
	float v6;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v6 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v6 > MiniAttackSpeed(mDATA.aEffectValueForView) && v6 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v6 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			if (!mMAIN->KEYBOARD6_FOR_SKILL())
			{
				v3 = mDATA.aAction.aTargetObjectSort;
				if (v3 == 2 || v3 == 3)
				{
					mMAIN->ProcessForGetAvatar3();
				}
				else if (v3 == 5)
				{
					mMAIN->ProcessForGetMonster3();
				}
			}
		}
	}
}

void AVATAR_OBJECT::A088(int tObjIndex, float dTime)
{
	int v3;
	float v4;
	float v6;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v6 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v6 > MiniAttackSpeed(mDATA.aEffectValueForView) && v6 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v6 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			if (!mMAIN->KEYBOARD6_FOR_SKILL())
			{
				v3 = mDATA.aAction.aTargetObjectSort;
				if (v3 == 2 || v3 == 3)
				{
					mMAIN->ProcessForGetAvatar3();
				}
				else if (v3 == 5)
				{
					mMAIN->ProcessForGetMonster3();
				}
			}
		}
	}
}

void AVATAR_OBJECT::A089(int tObjIndex, float dTime)
{
	int v3;
	float v4;
	float v6;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v6 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v6 > MiniAttackSpeed(mDATA.aEffectValueForView) && v6 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v6 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			if (!mMAIN->KEYBOARD6_FOR_SKILL())
			{
				v3 = mDATA.aAction.aTargetObjectSort;
				if (v3 == 2 || v3 == 3)
				{
					mMAIN->ProcessForGetAvatar3();
				}
				else if (v3 == 5)
				{
					mMAIN->ProcessForGetMonster3();
				}
			}
		}
	}
}

void AVATAR_OBJECT::A090(int tObjIndex, float dTime)
{
	float v4;
	float v5;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v5 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v5 > MiniAttackSpeed(mDATA.aEffectValueForView) && v5 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v5 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mMAIN->KEYBOARD6_FOR_SKILL();
		}
	}
}

void AVATAR_OBJECT::A091(int tObjIndex, float dTime)
{
	float v4;
	float v5;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	v5 = mFACTOR->GetAttackSpeed(mDATA.aEffectValueForView, mDATA.aEquipForView);
	if (v5 > MiniAttackSpeed(mDATA.aEffectValueForView) && v5 < MaxAttackSpeed(mDATA.aEffectValueForView))
		mDATA.aAction.aFrame = dTime * v5 * GetAttackFrame() + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 1;
		mDATA.aAction.aFrame = 0.0f;
		mUsingSkill = 0;
		if (!tObjIndex)
		{
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
			mMAIN->KEYBOARD6_FOR_SKILL();
		}
	}
}

void AVATAR_OBJECT::A092(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 92;
		mDATA.aAction.aFrame = 0.0f;
		mDATA.mFishingStep = 2;
		if (!tObjIndex)
		{
			mTRANSFER->T_FISHING_RESULT_SEND(3, mDATA.mFishingStep);
			mTRANSFER->T_FISHING_RESULT_SEND(2, 0);
			if (!mDATA.mFishingState)
			{
				mDATA.mFishingStep = 3;
				mDATA.aAction.aSort = 93;
				mTRANSFER->T_FISHING_RESULT_SEND(3, mDATA.mFishingStep);
			}
			PlayActionSound(0);
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
		}
	}
}

void AVATAR_OBJECT::A093(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.mFishingState)
	{
		if (mDATA.mFishingStep == 2 && mDATA.aAction.aFrame < v4)
			return;
		if (mDATA.mFishingStep == 2 && mDATA.aAction.aFrame > v4)
		{
			mDATA.aAction.aFrame = 0.0f;
			return;
		}
	}
	else
	{
		mDATA.aAction.aSort = 93;
		mDATA.mFishingStep = 3;
	}
	mDATA.aAction.aFrame = 0.0f;
	if (mDATA.mFishingStep == 3 && mDATA.mFishingState)
	{
		mDATA.aAction.aSort = 93;
		mDATA.mFishingStep = 3;
	}
	if (!tObjIndex)
	{
		if (mDATA.mFishingStep == 3 && mDATA.mFishingState)
			mTRANSFER->T_FISHING_RESULT_SEND(1, 0);
		PlayActionSound(0);
		mDATA.aAction.aSkillNumber = 0;
		mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
	}
}

void AVATAR_OBJECT::A094(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aFrame = 0.0f;
		if (mDATA.mFishingStep == 4)
		{
			mDATA.aAction.aSort = 94;
		}
		else if (mDATA.mFishingStep == 5)
		{
			mDATA.aAction.aSort = 95;
		}
		if (!mDATA.mFishingState)
		{
			mDATA.aAction.aSort = 1;
			mDATA.mFishingStep = 0;
		}
		if (!tObjIndex)
		{
			if (mDATA.mFishingStep == 4)
			{
				mTRANSFER->T_FISHING_REWARD_SEND();
			}
			else if (mDATA.mFishingStep == 5)
			{
				mBASICUI->Insert1(1978);
			}
			if (!mDATA.mFishingState)
				mTRANSFER->T_FISHING_RESULT_SEND(3, mDATA.mFishingStep);
			PlayActionSound(0);
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
		}
	}
}

void AVATAR_OBJECT::A095(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 91;
		mDATA.aAction.aFrame = 0.0f;
		mDATA.mFishingStep = 1;
		if (!mDATA.mFishingState)
		{
			mDATA.aAction.aSort = 1;
			mDATA.mFishingStep = 0;
		}
		if (!tObjIndex)
		{
			mTRANSFER->T_FISHING_RESULT_SEND(3, mDATA.mFishingStep);
			PlayActionSound(0);
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
		}
	}
}

void AVATAR_OBJECT::A096(int tObjIndex, float dTime)
{
	float v4;

	v4 = (float)mGDATA->ReturnCharacterMotionFrameNum(mDATA.aPreviousTribe, mDATA.aGender, mDATA.aAction.aType, mDATA.aAction.aSort, mDATA.aLevel1, mDATA.aLevel2, mDATA.aAnimalNumber, tObjIndex == 0, mDATA.aAnimalAbsorbState);
	mDATA.aAction.aFrame = dTime * 30.0f + mDATA.aAction.aFrame;
	if (mDATA.aAction.aFrame >= v4)
	{
		mDATA.aAction.aSort = 91;
		mDATA.aAction.aFrame = 0.0f;
		mDATA.mFishingStep = 1;
		if (!mDATA.mFishingState)
		{
			mDATA.aAction.aSort = 1;
			mDATA.mFishingStep = 0;
		}
		if (!tObjIndex)
		{
			mTRANSFER->T_FISHING_RESULT_SEND(3, mDATA.mFishingStep);
			mTRANSFER->T_FISHING_RESULT_SEND(2, 0);
			PlayActionSound(0);
			mDATA.aAction.aSkillNumber = 0;
			mTRANSFER->T_UPDATE_AVATAR_ACTION(&mDATA.aAction);
		}
	}
}

float AVATAR_OBJECT::MiniAttackSpeed(int tEffect[MAX_AVATAR_EFFECT_SORT_NUM])
{
	float v4;
	float v5;
	float v6;
	BUFF_INFO1* a2 = (BUFF_INFO1*)tEffect;

	v5 = 99.0f;
	if (a2->aBuff[25] > 0)
		v5 = v5 * 0.5f;
	v6 = (mUTIL->ReturnAttackSpeedUp(mDATA.aEquipForView[3][1]) * v5) + v5;
	v4 = v6 - 1.0f;
	return floor(v4);
}

float AVATAR_OBJECT::MaxAttackSpeed(int tEffect[MAX_AVATAR_EFFECT_SORT_NUM])
{
	float v4;
	float v5;
	float v6;
	BUFF_INFO1* a2 = (BUFF_INFO1*)tEffect;

	v5 = 121.0f;
	if (a2->aBuff[25] > 0)
		v5 = v5 * 0.5f;
	v6 = (mUTIL->ReturnAttackSpeedUp(mDATA.aEquipForView[3][1]) * v5) + v5;
	v4 = v6 + 1.0f;
	return floor(v4);
}

float AVATAR_OBJECT::MiniRunSpeed(int tEffect[MAX_AVATAR_EFFECT_SORT_NUM])
{
	float v4;
	float v5;
	float v6;
	BUFF_INFO1* a2 = (BUFF_INFO1*)tEffect;

	v5 = 59.0f;
	if (a2->aBuff[25] > 0)
		v5 = v5 * 0.5f;
	v6 = (mUTIL->ReturnMoveUp(mDATA.aEquipForView[5][1]) * v5) + v5;
	v4 = v6 - 1.0f;
	return floor(v4);
}

float AVATAR_OBJECT::MaxRunSpeed(int tEffect[MAX_AVATAR_EFFECT_SORT_NUM])
{
	float v4;
	float v5;
	float v6;
	BUFF_INFO1* a2 = (BUFF_INFO1*)tEffect;

	v5 = 101.0f;
	if (a2->aBuff[25] > 0)
		v5 = v5 * 0.5f;
	v6 = (mUTIL->ReturnMoveUp(mDATA.aEquipForView[5][1]) * v5) + v5;
	v4 = v6 + 1.0f;
	return floor(v4);
}

float AVATAR_OBJECT::MiniFastRunSpeed(int tEffect[MAX_AVATAR_EFFECT_SORT_NUM])
{
	float v4;
	float v5;
	float v6;
	BUFF_INFO1* a2 = (BUFF_INFO1*)tEffect;

	v5 = 79.0f;
	if (a2->aBuff[25] > 0)
		v5 = v5 * 0.5f;
	v6 = (mUTIL->ReturnMoveUp(mDATA.aEquipForView[5][1]) * v5) + v5;
	v4 = v6 - 1.0f;
	return floor(v4);
}

float AVATAR_OBJECT::MaxFastRunSpeed(int tEffect[MAX_AVATAR_EFFECT_SORT_NUM])
{
	float v4;
	float v5;
	float v6;
	BUFF_INFO1* a2 = (BUFF_INFO1*)tEffect;

	v5 = 271.0f;
	if (a2->aBuff[25] > 0)
		v5 = v5 * 0.5f;
	v6 = (mUTIL->ReturnMoveUp(mDATA.aEquipForView[5][1]) * v5) + v5;
	v4 = v6 + 1.0f;
	return floor(v4);
}


float AVATAR_OBJECT::GetAttackFrame()
{
	VM_TIGER_RED_START
		KEncrypt<float>res;
	res = 0.29f;
	VM_TIGER_RED_END
		return res;
}
