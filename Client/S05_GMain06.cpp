#include "H01_Platform.h"
#include "H07_GUI.h"
#include "CIMGUI.h"
#include "KAntiCheat.h"
float dTime6 = 0.0f;

#ifdef LNW33
#include "webui/webui.h"
#endif

//#define PREVENT_VACCUM   1

#define USE_FIX_DEATH_DISPLAY_BUG
#ifdef USE_FIX_DEATH_DISPLAY_BUG
float mPLAY_mAVATAR_OBJECT_mUpdateDeathTime[1000] = {0};
#endif

#define USE_SHOW_TEXT_DAMAGE
#ifdef USE_SHOW_TEXT_DAMAGE
#include "cJSON.h"
class IMG_FRAME_LIST
{
public:
    char res[100];
    int x;
    int y;
    IMG_FRAME_LIST( const char* _res, int _x, int _y )
    {
        strcpy( res, _res );
        x = _x;
        y = _y;
    }
} ;
class IMG_RES_LIST
{
public:
    int x;
    int y;
    int w;
    int h;
    IMG_RES_LIST( int _x, int _y, int _w, int _h )
    {
        x = _x;
        y = _y;
        w = _w;
        h = _h;
    }
};
class IMG_NUM_LIST
{
public:
    int x;
    int y;
    int w;
    int h;
    int offX;
    int offY;
    int sourceW;
    int sourceH;
    IMG_NUM_LIST(int _x, int _y, int _w, int _h, int _offX, int _offY, int _sourceW, int _sourceH)
    {
        x = _x;
        y = _y;
        w = _w;
        h = _h;
        offX = _offX;
        offY = _offY;
        sourceW = _sourceW;
        sourceH = _sourceH;
    }
};

class PNG_RESOURCE
{
public:
    char mFileName[100];
    int mFrameRate;
    std::vector<IMG_FRAME_LIST> mFrameList;
    std::vector<IMG_RES_LIST> mResList;
    std::vector<IMG_NUM_LIST> mNumList;
    GIMAGE2D mDATA;
    int mTicks;
    int mDrawIndex;

    PNG_RESOURCE()
    {
        mFrameRate = 0;
        mFrameList.clear();
        mResList.clear();
        mNumList.clear();
    }
    ~PNG_RESOURCE()
    {
        mFrameList.clear();
        mResList.clear();
        mNumList.clear();
    }

    virtual void Init( const char* tFileName)
    {
        if (mDATA.mCheckValidState) return;
        mDATA.mCheckValidState = FALSE;
        mTicks = 0;
        mDrawIndex = 0;
        sprintf(mFileName, "%s", tFileName);
        sprintf(mDATA.mFileName, "G03_GDATA\\D01_GIMAGE2D\\010\\%s", tFileName);
    }

    virtual BOOL Load()
    {
        BOOL result = FALSE;
        if (!mDATA.mCheckValidState)
        {
            std::string s = std::string(mDATA.mFileName).append(".json").c_str();
            HANDLE hFile = CreateFileA( s.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );
            if (hFile == INVALID_HANDLE_VALUE)
            {
                //printf("%s not found\n",s.c_str());
                return FALSE;
            }

            char* str = NULL;
            cJSON* obj = NULL;
            cJSON* res = NULL;
            BOOL isError = TRUE;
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
            cJSON* mc = cJSON_GetObjectItemCaseSensitive(obj, "mc");
            if (mc != NULL)
            {
                cJSON* frame = NULL;;
                cJSON* frames = NULL;
                cJSON* name = cJSON_GetObjectItemCaseSensitive(mc, mFileName);
                if (name != NULL)
                {
                    cJSON* frameRate = cJSON_GetObjectItemCaseSensitive(name, "frameRate");
                    if (frameRate != NULL && cJSON_IsNumber(frameRate))
                    {
                        mFrameRate = frameRate->valueint;
                        //printf("frameRate: %d\n", frameRate->valueint);
                    }
                    frames = cJSON_GetObjectItem(name, "frames");
                }

                int i = 0;
                cJSON_ArrayForEach(frame, frames)
                {
                    cJSON* jres = cJSON_GetObjectItemCaseSensitive(frame, "res");
                    cJSON* y = cJSON_GetObjectItemCaseSensitive(frame, "y");
                    cJSON* x = cJSON_GetObjectItemCaseSensitive(frame, "x");
                    if (jres == NULL)
                        break;
                    mFrameList.push_back(IMG_FRAME_LIST(std::string(jres->valuestring).c_str(), x->valueint, y->valueint));
                    //printf("%s: %d: %d\n", mFrameList[i].res, mFrameList[i].x, mFrameList[i].y);
                    i++;
                }
            }
            cJSON* ress = cJSON_GetObjectItemCaseSensitive(obj, "res");
            if (ress != NULL)
            {
                int i = 0;
                cJSON* resa;
                cJSON_ArrayForEach(resa, ress)
                {
                    cJSON* x = cJSON_GetObjectItemCaseSensitive(resa, "x");
                    cJSON* y = cJSON_GetObjectItemCaseSensitive(resa, "y");
                    cJSON* w = cJSON_GetObjectItemCaseSensitive(resa, "w");
                    cJSON* h = cJSON_GetObjectItemCaseSensitive(resa, "h");
                    if (x == NULL)
                        break;
                    mResList.push_back(IMG_RES_LIST(x->valueint, y->valueint, w->valueint, h->valueint));
                    //printf("%d: %d: %d: %d\n", mResList[i].x, mResList[i].y, mResList[i].w, mResList[i].h);
                    i++;
                }
                result = TRUE;
            }

        end:
            cJSON_Delete(obj);
            free(str);

            std::string ss = std::string(mDATA.mFileName).append(".png").c_str();
            sprintf(mDATA.mFileName, "%s", ss.c_str());
            if (!mDATA.MyLoad(&mDATA))
            {
                //printf( "%s not found\n", ss.c_str() );
                return FALSE;
            }
            result = TRUE;
        }
        return result;
    }
    
    virtual BOOL LoadTextNumber()
    {
        BOOL result = FALSE;
        if (!mDATA.mCheckValidState)
        {
            std::string s = std::string(mDATA.mFileName).append(".json").c_str();
            HANDLE hFile = CreateFileA( s.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );
            if (hFile == INVALID_HANDLE_VALUE)
            {
                //printf("%s not found\n",s.c_str());
                return FALSE;
            }

            char* str = NULL;
            cJSON* obj = NULL;
            cJSON* res = NULL;
            BOOL isError = TRUE;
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
                //printf("read file error: %s\n", s.c_str());
                goto end;
            }

            obj = cJSON_Parse(str);
            if (obj == NULL)
            {
                const char* error_ptr = cJSON_GetErrorPtr();
                if (error_ptr != NULL)
                {
                    //printf("Parse Error before: %s\n", error_ptr);
                }
                goto end;
            }
            cJSON* frames = cJSON_GetObjectItemCaseSensitive(obj, "frames");
            if (frames != NULL)
            {
                cJSON* j9b_png = cJSON_GetObjectItemCaseSensitive(frames, "j9b_png");
                cJSON* j90_png = cJSON_GetObjectItemCaseSensitive(frames, "j90_png");
                cJSON* j91_png = cJSON_GetObjectItemCaseSensitive(frames, "j91_png");
                cJSON* j92_png = cJSON_GetObjectItemCaseSensitive(frames, "j92_png");
                cJSON* j93_png = cJSON_GetObjectItemCaseSensitive(frames, "j93_png");
                cJSON* j94_png = cJSON_GetObjectItemCaseSensitive(frames, "j94_png");
                cJSON* j95_png = cJSON_GetObjectItemCaseSensitive(frames, "j95_png");
                cJSON* j96_png = cJSON_GetObjectItemCaseSensitive(frames, "j96_png");
                cJSON* j97_png = cJSON_GetObjectItemCaseSensitive(frames, "j97_png");
                cJSON* j98_png = cJSON_GetObjectItemCaseSensitive(frames, "j98_png");
                cJSON* j99_png = cJSON_GetObjectItemCaseSensitive(frames, "j99_png");
                result = TRUE;

                #define CHK_NUM_NULL( x ) x==NULL?0:x->valueint
                #define CJS_NUM_NULL( data ) \
                if(data!=NULL) \
                { \
                    cJSON* x = cJSON_GetObjectItemCaseSensitive(data, "x"); \
                    cJSON* y = cJSON_GetObjectItemCaseSensitive(data, "y"); \
                    cJSON* w = cJSON_GetObjectItemCaseSensitive(data, "w"); \
                    cJSON* h = cJSON_GetObjectItemCaseSensitive(data, "h"); \
                    cJSON* ox = cJSON_GetObjectItemCaseSensitive(data, "offX"); \
                    cJSON* oy = cJSON_GetObjectItemCaseSensitive(data, "offY"); \
                    cJSON* sw = cJSON_GetObjectItemCaseSensitive(data, "sourceW"); \
                    cJSON* sh = cJSON_GetObjectItemCaseSensitive(data, "sourceH"); \
                    mNumList.push_back( IMG_NUM_LIST( CHK_NUM_NULL(x), CHK_NUM_NULL(y), CHK_NUM_NULL(w), CHK_NUM_NULL(h), CHK_NUM_NULL(ox), CHK_NUM_NULL(oy), CHK_NUM_NULL(sw), CHK_NUM_NULL(sh) ) ); \
                }

                CJS_NUM_NULL(j90_png);
                CJS_NUM_NULL(j91_png);
                CJS_NUM_NULL(j92_png);
                CJS_NUM_NULL(j93_png);
                CJS_NUM_NULL(j94_png);
                CJS_NUM_NULL(j95_png);
                CJS_NUM_NULL(j96_png);
                CJS_NUM_NULL(j97_png);
                CJS_NUM_NULL(j98_png);
                CJS_NUM_NULL(j99_png);
                CJS_NUM_NULL(j9b_png);

                //for( size_t i = 0; i < mNumList.size(); i++ )
                //    printf( "%d >> x:%d, y:%d, w:%d, h:%d, offX:%d, offY:%d, sourceW:%d, sourceH:%d\n"
                //        ,
                //        i,
                //        mNumList[i].x,
                //        mNumList[i].y,
                //        mNumList[i].w,
                //        mNumList[i].h,
                //        mNumList[i].offX,
                //        mNumList[i].offY,
                //        mNumList[i].sourceW,
                //        mNumList[i].sourceH
                //    );
            }
            else
            {
                //printf( "frames is null\n" );
            }

        end:
            cJSON_Delete(obj);
            free(str);

            std::string ss = std::string(mDATA.mFileName).append(".png").c_str();
            sprintf(mDATA.mFileName, "%s", ss.c_str());
            if (!mDATA.MyLoad(&mDATA))
            {
                //printf( "%s not found\n", ss.c_str() );
                return FALSE;
            }
            result = TRUE;
        } else result = TRUE;
        return result;
    }
};

class IMG_EFFECT : public PNG_RESOURCE
{
public:

    void Draw(float dTime)
    {
        if(!Load()) return;
        mTicks++;
        if (mTicks >= 9)
        {
            mTicks = 0;
            mDrawIndex++;
        }
        if (mDrawIndex >= (int)mResList.size())
        {
            mDrawIndex = 0;
        }
        //printf("mTick:%d, mDrawIndex:%d\n", mTicks, mDrawIndex);

        int i = mDrawIndex;

        GIMAGE2D* This = &mDATA;
        This->mLastUsedTime = mApp->hPresentElapsedSeconds;
        This->mDATA.Draw( 0, 0, TRUE, mResList[i].x, mResList[i].y, mResList[i].w, mResList[i].h);
    }
};

class DRAW_NUM_INFO
{
public:
    int num;
    int posX;
    int posY;
    DRAW_NUM_INFO()
    {
    }
    void Set(int _num, int _posX, int _posY)
    {
        num = _num;
        posX = _posX;
        posY = _posY;
    }
};

typedef struct {
    int count;
    int expire;
    DRAW_NUM_INFO d[11];
} DRAW_NUM_INFO2;

class IMG_NUMBER : public PNG_RESOURCE
{
public:
    std::vector<DRAW_NUM_INFO2> mDrawList;
    IMG_NUMBER()
    {
        Clear();
    }
    ~IMG_NUMBER()
    {
        Clear();
    }
    void Clear()
    {
        mDrawList.clear();
    }
    void Draw(float dTime)
    {
        if (mDrawList.size() < 1) return;

        if(!LoadTextNumber()) return;

        GIMAGE2D* This = &mDATA;
        This->mLastUsedTime = mApp->hPresentElapsedSeconds;

        std::vector<DRAW_NUM_INFO2>::iterator it = mDrawList.begin();
        while ( it != mDrawList.end() )
        {
            #if (_MSC_VER == 1500)
            DRAW_NUM_INFO2* myptr = (DRAW_NUM_INFO2*)&(*it._Myptr).count;
            #else
            DRAW_NUM_INFO2* myptr = (DRAW_NUM_INFO2*)&it->count;
            #endif
            int exp = myptr->expire--;
            //printf( "exp: %d\n", exp );
            if ( exp < 0 )
            {
                mDrawList.erase( it );
                continue;
            }
        
            for (int i = myptr->count - 1; i >= 0; i--)
            {
                int num = myptr->d[i].num;
                int posX = myptr->d[i].posX;
                int posY = myptr->d[i].posY;
                This->mDATA.Draw( posX, posY, TRUE, mNumList[num].x, mNumList[num].y, mNumList[num].w, mNumList[num].h);

                //myptr->d[i].posX -= 3;
                myptr->d[i].posY -= ((int)(float)1.5f);
            }
            ++it;
        }
    }

    void AddDamage(BOOL cri, int dmg, float tCoord[3], int expire = (30 * mApp->hFrameStage))
    {
        if ( !IsShowDamage() )
        {
            return;
        }
        if( dmg < 1 ) return;

        int sX, sY;
        if (!mGXD->WorldCoordToScreenCoord(tCoord, &sX, &sY))
        {
            return;
        }

        if (!LoadTextNumber()) return;

        int count = 0;//(int)mNumList.size();
        //int dmg = 1234567895;
        int l[11] = {0};
        l[0] = dmg % 10;
        l[1] = dmg % 100 / 10;
        l[2] = dmg % 1000 / 100;
        l[3] = dmg % 10000 / 1000;
        l[4] = dmg % 100000 / 10000;
        l[5] = dmg % 1000000 / 100000;
        l[6] = dmg % 10000000 / 1000000;
        l[7] = dmg % 100000000 / 10000000;
        l[8] = dmg % 1000000000 / 100000000;
        l[9] = dmg % 10000000000 / 1000000000;
        if (dmg >= 1000000000)
        {
            count = 10;
        }
        else if (dmg >= 100000000)
        {
            count = 9;
        }
        else if (dmg >= 10000000)
        {
            count = 8;
        }
        else if (dmg >= 1000000)
        {
            count = 7;
        }
        else if (dmg >= 100000)
        {
            count = 6;
        }
        else if (dmg >= 10000)
        {
            count = 5;
        }
        else if (dmg >= 1000)
        {
            count = 4;
        }
        else if (dmg >= 100)
        {
            count = 3;
        }
        else if (dmg >= 10)
        {
            count = 2;
        }
        else if (dmg >= 1)
        {
            count = 1;
        }

        DRAW_NUM_INFO2 data;
        data.expire = expire;
        data.count = count;

        int width = sX+100; //mMYINFO->mScreenXSize - 100;
        for (int i = 0; i < count; i++)
        {
            int num = l[i];
            //printf( "%d\n", num );
            data.d[i].Set(num, width, sY );
            width -= mNumList[num].sourceW;
        }
        if ( cri )
        {
            //data.d[count].Set( 10, width-20, sY+20 );
            data.d[count].Set( 10, width-mNumList[10].sourceW/2+10, sY);
            data.count += 1;
        }

        mDrawList.push_back( data );
    }
};

IMG_EFFECT imgeffect;
IMG_NUMBER imgnumber;

void AddTextDamagePlayer(BOOL cri, int dmg, int objIndex)
{
    imgnumber.Init("num_j9");

    float tCoord[3] = {0};

    AVATAR_OBJECT* This = &mPLAY->mAVATAR_OBJECT[objIndex];
    tCoord[0] = This->mDATA.aAction.aLocation[0];
    tCoord[1] = This->mDATA.aAction.aLocation[1];
    if (This->mDATA.aAnimalNumber && !This->mDATA.aAnimalAbsorbState)
        tCoord[1] = tCoord[1] + 7.0f;
    else
        tCoord[1] = tCoord[1];
    tCoord[2] = This->mDATA.aAction.aLocation[2];

    imgnumber.AddDamage(cri, dmg, tCoord);
}
void AddTextDamageMonster(BOOL cri, int dmg, int objIndex)
{
    imgnumber.Init("num_j9");

    float tCoord[3] = {0};

    MONSTER_OBJECT* This = &mPLAY->mMONSTER_OBJECT[objIndex];
    tCoord[0] = This->mDATA.mAction.aLocation[0];
    tCoord[1] = float(This->mMONSTER_INFO->mSize[1] + This->mMONSTER_INFO->mSize[3] + 1) + This->mDATA.mAction.aLocation[1] + 5;
    tCoord[2] = This->mDATA.mAction.aLocation[2];
    imgnumber.AddDamage(cri, dmg, tCoord);
}
#else

class IMG_EFFECT
{
public:
};

class IMG_NUMBER
{
public:
    void Clear(){}
    void Draw(float dTime){}
};

IMG_EFFECT imgeffect;
IMG_NUMBER imgnumber;

void AddTextDamagePlayer(BOOL cri, int dmg, int objIndex) {}
void AddTextDamageMonster(BOOL cri, int dmg, int objIndex) {}

#endif

void DrawLifeBar(int img_id, int sX, int sY)
{
    if (img_id > 392)
        img_id = 392;
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[img_id], sX + 16, sY + 29);
}

void Draw6Shadow()
{
    #ifdef USE_SHADOW

    int index01;

    TW2AddIn::mGXD->BeginForLowShadow();
    for ( index01 = 0; index01 < mPLAY->MAX_AVATAR_OBJECT; index01++ )
    {
        if ( mPLAY->mAVATAR_OBJECT[index01].mCheckValidState )
            AVATAR_OBJECT::DrawLowShadow(&mPLAY->mAVATAR_OBJECT[index01], index01, dTime);
    }
    for ( index01 = 0; index01 < mPLAY->MAX_NPC_OBJECT; index01++ )
    {
        if ( mPLAY->mNPC_OBJECT[index01].mCheckValidState )
            NPC_OBJECT::DrawLowShadow(&mPLAY->mNPC_OBJECT[index01], index01, dTime);
    }
    for ( index01 = 0; index01 < mPLAY->MAX_MONSTER_OBJECT; index01++ )
    {
        if ( mPLAY->mMONSTER_OBJECT[index01].mCheckValidState )
            MONSTER_OBJECT::DrawLowShadow(&mPLAY->mMONSTER_OBJECT[index01], index01, dTime);
    }
    TW2AddIn::mGXD->EndForLowShadow();

    #endif
}

void MAIN::Draw6SObject( int tDrawSort, float dTime )
{
    int index01;
    
    #ifdef PREVENT_VACCUM
    ACTION_INFO* tAction0 = &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction;
    #endif

    for ( index01 = 0; index01 < mPLAY->MAX_AVATAR_OBJECT; index01++ )
    {
        if ( mPLAY->mAVATAR_OBJECT[index01].mCheckValidState )
        {
            #ifdef PREVENT_VACCUM
            if ( index01 )
            {
                ACTION_INFO* tAction1 = &mPLAY->mAVATAR_OBJECT[index01].mDATA.aAction;
                if( 
                    tAction1->aSort != 12 &&
                    tAction0->aLocation[0] == tAction1->aLocation[0] &&
                    tAction0->aLocation[1] == tAction1->aLocation[1] &&
                    tAction0->aLocation[2] == tAction1->aLocation[2]
                )
                {
                    continue;
                }
            }
            #endif
            mPLAY->mAVATAR_OBJECT[index01].Draw( tDrawSort, index01, dTime );
        }
    }
    for ( index01 = 0; index01 < mPLAY->MAX_NPC_OBJECT; index01++ )
    {
        if ( mPLAY->mNPC_OBJECT[index01].mCheckValidState )
            mPLAY->mNPC_OBJECT[index01].Draw( tDrawSort, index01, dTime );
    }
    for ( index01 = 0; index01 < mPLAY->MAX_MONSTER_OBJECT; index01++ )
    {
        if ( mPLAY->mMONSTER_OBJECT[index01].mCheckValidState )
        {            
            #ifdef PREVENT_VACCUM
            {
                ACTION_INFO* tAction1 = &mPLAY->mMONSTER_OBJECT[index01].mDATA.mAction;
                if(
                    tAction1->aSort != 12 &&
                    tAction0->aLocation[0] == tAction1->aLocation[0] &&
                    tAction0->aLocation[1] == tAction1->aLocation[1] &&
                    tAction0->aLocation[2] == tAction1->aLocation[2]
                )
                {
                    continue;
                }
            }
            #endif
            mPLAY->mMONSTER_OBJECT[index01].Draw( tDrawSort, index01, dTime );
        }
    }
    for ( index01 = 0; index01 < mPLAY->MAX_ITEM_OBJECT; index01++ )
    {
        if ( mPLAY->mITEM_OBJECT[index01].mCheckValidState )
            mPLAY->mITEM_OBJECT[index01].Draw( tDrawSort, index01, dTime );
    }
    for ( index01 = 0; index01 < mPLAY->MAX_EFFECT_OBJECT; index01++ )
    {
        if ( mPLAY->mEFFECT_OBJECT[index01].mCheckValidState )
            mPLAY->mEFFECT_OBJECT[index01].Draw( tDrawSort, index01, dTime );
    }

    for ( index01 = 0; index01 < mPLAY->MAX_DEPUTY_PSHOP; index01++ )
    {
        if ( mPLAY->mDEPUTY_PSHOP[index01].mCheckValidState )
            mPLAY->mDEPUTY_PSHOP[index01].Draw( tDrawSort, dTime);
    }
}

void MAIN::Draw6SelectTarget( int tDrawSort )
{
    int index01, i;
    int v66;
    float v44;
    float tCoord[3] = { 0 }, tAngle[3] = {0};

    switch (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort)
    {
    case 2:
        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectIndex == -1)
        {
            v66 = GetTotalFrameNum5( mPLAY->mAVATAR_OBJECT[0].mDATA.aPreviousTribe, 1 );
            if (v66 >= 1)
            {
                tCoord[0] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetLocation[0];
                tCoord[1] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetLocation[1];
                tCoord[2] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetLocation[2];
                tAngle[0] = 0.0f;
                tAngle[1] = 0.0f;
                tAngle[2] = 0.0f;
                DisplayMObject5( mPLAY->mAVATAR_OBJECT[0].mDATA.aPreviousTribe, tDrawSort, my.GetNewFrame(v66), tCoord, tAngle, 0 );
            }
        }
        break;
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
        v66 = GetTotalFrameNum5( mPLAY->mAVATAR_OBJECT[0].mDATA.aPreviousTribe, 1 );
        if (v66 >= 1)
        {
            tCoord[0] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetLocation[0];
            tCoord[1] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetLocation[1];
            tCoord[2] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetLocation[2];
            tAngle[0] = 0.0f;
            tAngle[1] = 0.0f;
            tAngle[2] = 0.0f;
            DisplayMObject5( mPLAY->mAVATAR_OBJECT[0].mDATA.aPreviousTribe, tDrawSort, my.GetNewFrame(v66), tCoord, tAngle, 0 );
        }
        break;
    case 40:
        v44 = (mApp->hPresentElapsedSeconds - mMYINFO->mSkillRunPostTime1) * 10.0f;
        if (mPLAY->mAVATAR_OBJECT[0].mDATA.unk_624 > 0)
            v44 = v44 + v44;
        if (v44 > 10.0f)
            v44 = 10.0f;
        tCoord[0] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0];
        tCoord[1] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1];
        tCoord[2] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2];
        tAngle[0] = 0.0f;
        tAngle[1] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFront;
        tAngle[2] = 0.0f;
        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber && !mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalAbsorbState)
            mGDATA->mMOB_002[mPLAY->mAVATAR_OBJECT[0].mDATA.aPreviousTribe][mPLAY->mAVATAR_OBJECT[0].mDATA.aGender][0].DisplayMObject( tDrawSort, v44, tCoord, tAngle, 0 );
        else
            mGDATA->mMOB_001[mPLAY->mAVATAR_OBJECT[0].mDATA.aPreviousTribe][mPLAY->mAVATAR_OBJECT[0].mDATA.aGender][0].DisplayMObject( tDrawSort, v44, tCoord, tAngle, 0 );
        break;
    }
    for (index01 = 0; index01 < mMYINFO->mTotalTargetNum; ++index01)
    {
        if (mMYINFO->mTargetSort[index01] == 1)
        {
            for (i = 0; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || !mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState || !mPLAY->CheckPossibleAvatarTarget(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSort) || mPLAY->mAVATAR_OBJECT[i].mServerIndex != mMYINFO->mTargetServerIndex[index01] || mPLAY->mAVATAR_OBJECT[i].mUniqueNumber != mMYINFO->mTargetUniqueNumber[index01]); ++i)
                ;
            if (i != mPLAY->MAX_AVATAR_OBJECT)
            {
                v66 = GetTotalFrameNum5( 136, i == 0 );
                if (v66 >= 1)
                {
                    tCoord[0] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[0];
                    tCoord[1] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[1];
                    tCoord[2] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[2];
                    tAngle[0] = 0.0f;
                    tAngle[1] = 0.0f;
                    tAngle[2] = 0.0f;
                    DisplayMObject5(136, tDrawSort, my.GetNewFrame(v66), tCoord, tAngle, 0 );
                }
            }
        }
        else if (mMYINFO->mTargetSort[index01] == 2)
        {
            for (i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || !mPLAY->CheckPossibleMonsterTarget(mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aSort) || mPLAY->mMONSTER_OBJECT[i].mIndex != mMYINFO->mTargetServerIndex[index01] || mPLAY->mMONSTER_OBJECT[i].mUniqueNumber != mMYINFO->mTargetUniqueNumber[index01]); ++i)
                ;
            if (i != mPLAY->MAX_MONSTER_OBJECT)
            {
                v66 = GetTotalFrameNum5( mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSizeCategory + 135, 1);
                if (v66 >= 1)
                {
                    tCoord[0] = mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation[0];
                    tCoord[1] = mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation[1];
                    tCoord[2] = mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation[2];
                    tAngle[0] = 0.0f;
                    tAngle[1] = 0.0f;
                    tAngle[2] = 0.0f;
                    DisplayMObject5( mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSizeCategory + 135, tDrawSort, my.GetNewFrame(v66), tCoord, tAngle, 0 );
                }
            }
        }
    }
    switch (mMYINFO->mSelectObjSort)
    {
    case 1:
    case 2:
    case 3:
        for (index01 = 1; index01 < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[index01].mCheckValidState || !mPLAY->mAVATAR_OBJECT[index01].mDATA.aVisibleState || !mPLAY->CheckPossibleAvatarTarget(mPLAY->mAVATAR_OBJECT[index01].mDATA.aAction.aSort) || mPLAY->mAVATAR_OBJECT[index01].mServerIndex != mMYINFO->mSelectObjIndex || mPLAY->mAVATAR_OBJECT[index01].mUniqueNumber != mMYINFO->mSelectObjUniqueNumber); ++index01)
            ;
        if (index01 != mPLAY->MAX_AVATAR_OBJECT)
        {
            v66 = GetTotalFrameNum5( 136, index01 == 0 );
            if (v66 >= 1)
            {
                tCoord[0] = mPLAY->mAVATAR_OBJECT[index01].mDATA.aAction.aLocation[0];
                tCoord[1] = mPLAY->mAVATAR_OBJECT[index01].mDATA.aAction.aLocation[1];
                tCoord[2] = mPLAY->mAVATAR_OBJECT[index01].mDATA.aAction.aLocation[2];
                tAngle[0] = 0.0f;
                tAngle[1] = 0.0f;
                tAngle[2] = 0.0f;
                DisplayMObject5( 136, tDrawSort, my.GetNewFrame(v66), tCoord, tAngle, 0);
            }
        }
        break;
    case 4:
        if (mUTIL->ReturnLengthXYZ(mPLAY->mNPC_OBJECT[mMYINFO->mSelectObjIndex].nAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 500.0f)
        {
            v66 = GetTotalFrameNum5( 136, 0 );
            if (v66 >= 1)
            {
                tCoord[0] = mPLAY->mNPC_OBJECT[mMYINFO->mSelectObjIndex].nAction.aLocation[0];
                tCoord[1] = mPLAY->mNPC_OBJECT[mMYINFO->mSelectObjIndex].nAction.aLocation[1];
                tCoord[2] = mPLAY->mNPC_OBJECT[mMYINFO->mSelectObjIndex].nAction.aLocation[2];
                tAngle[0] = 0.0f;
                tAngle[1] = 0.0f;
                tAngle[2] = 0.0f;
                DisplayMObject5( 136, tDrawSort, my.GetNewFrame(v66), tCoord, tAngle, 0 );
            }
        }
        break;
    case 5:
        for (index01 = 0; index01 < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[index01].mCheckValidState || !mPLAY->CheckPossibleMonsterTarget(mPLAY->mMONSTER_OBJECT[index01].mDATA.mAction.aSort) || mPLAY->mMONSTER_OBJECT[index01].mIndex != mMYINFO->mSelectObjIndex || mPLAY->mMONSTER_OBJECT[index01].mUniqueNumber != mMYINFO->mSelectObjUniqueNumber); ++index01)
            ;
        if (index01 != mPLAY->MAX_MONSTER_OBJECT)
        {
            v66 = GetTotalFrameNum5( mPLAY->mMONSTER_OBJECT[index01].mMONSTER_INFO->mSizeCategory + 135, 1 );
            if (v66 >= 1)
            {
                tCoord[0] = mPLAY->mMONSTER_OBJECT[index01].mDATA.mAction.aLocation[0];
                tCoord[1] = mPLAY->mMONSTER_OBJECT[index01].mDATA.mAction.aLocation[1];
                tCoord[2] = mPLAY->mMONSTER_OBJECT[index01].mDATA.mAction.aLocation[2];
                tAngle[0] = 0.0f;
                tAngle[1] = 0.0f;
                tAngle[2] = 0.0f;
                DisplayMObject5( mPLAY->mMONSTER_OBJECT[index01].mMONSTER_INFO->mSizeCategory + 135, tDrawSort, my.GetNewFrame(v66), tCoord, tAngle, 0 );
            }
        }
        break;
    case 7:
        if ( mUTIL->ReturnLengthXYZ(mPLAY->mDEPUTY_PSHOP[mMYINFO->mSelectObjIndex].mInfo.pLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 500.0f )
        {
            v66 = GetTotalFrameNum5( 136, 0 );
            if (v66 >= 1)
            {
                tCoord[0] = mPLAY->mDEPUTY_PSHOP[mMYINFO->mSelectObjIndex].mInfo.pLocation[0];
                tCoord[1] = mPLAY->mDEPUTY_PSHOP[mMYINFO->mSelectObjIndex].mInfo.pLocation[1];
                tCoord[2] = mPLAY->mDEPUTY_PSHOP[mMYINFO->mSelectObjIndex].mInfo.pLocation[2];
                tAngle[0] = 0.0f;
                tAngle[1] = 0.0f;
                tAngle[2] = 0.0f;
                DisplayMObject5( 136, tDrawSort, my.GetNewFrame(v66), tCoord, tAngle, 0 );
            }
        }
        break;
    }
}

void MAIN::Draw62D(int mX, int mY, float dTime )
{
    int index01;
    int sX, sY;
    int tSelectObjectIndex;
    int tSelectObjectSort;
    int img_id;
    char tString[1000];
    {
        imgnumber.Draw(dTime);
    }
    if (mTS_INPUT->mDisplayInfoState == 1 || mTS_INPUT->mDisplayInfoState == 2)
    {
        for (index01 = 0; index01 < mPLAY->MAX_AVATAR_OBJECT; index01++)
        {
            if (mPLAY->mAVATAR_OBJECT[index01].mCheckValidState)
                mPLAY->mAVATAR_OBJECT[index01].DrawInfo( 1, index01, dTime );
        }
    }
    if (mTS_INPUT->mDisplayInfoState == 1)
    {
        for (index01 = 0; index01 < mPLAY->MAX_NPC_OBJECT; ++index01)
        {
            if (mPLAY->mNPC_OBJECT[index01].mCheckValidState)
                mPLAY->mNPC_OBJECT[index01].DrawInfo( 1, index01, dTime );
        }
        for (index01 = 0; index01 < mPLAY->MAX_ITEM_OBJECT; ++index01)
        {
            if (mPLAY->mITEM_OBJECT[index01].mCheckValidState)
                mPLAY->mITEM_OBJECT[index01].DrawInfo( index01, dTime );
        }
        for (index01 = 0; index01 < mPLAY->MAX_DEPUTY_PSHOP; ++index01)
        {
            if (mPLAY->mDEPUTY_PSHOP[index01].mCheckValidState)
                mPLAY->mDEPUTY_PSHOP[index01].DrawInfo( dTime );
        }
    }
    if (mTS_INPUT->mCheckDisplayUI)
    {
        sX = mMYINFO->mScreenXSize / 2;
        sX = sX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[350]) / 2;
        sY = 4;
        switch (mMYINFO->mSelectObjSort)
        {
        case 1:
            for (index01 = 1; index01 < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[index01].mCheckValidState || !mPLAY->mAVATAR_OBJECT[index01].mDATA.aVisibleState || !mPLAY->CheckPossibleAvatarTarget(mPLAY->mAVATAR_OBJECT[index01].mDATA.aAction.aSort) || mPLAY->mAVATAR_OBJECT[index01].mServerIndex != mMYINFO->mSelectObjIndex || mPLAY->mAVATAR_OBJECT[index01].mUniqueNumber != mMYINFO->mSelectObjUniqueNumber); ++index01)
                ;
            if (index01 != mPLAY->MAX_AVATAR_OBJECT)
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[350], sX, sY);
                if (mMYINFO->mPresentZoneNumber == 324)
                    sprintf(tString, "%s", mMESSAGE->Return(mPLAY->mAVATAR_OBJECT[index01].mDATA.aBattleTeam + 2685));
                else
                    sprintf(tString, "%s(%d)", mPLAY->mAVATAR_OBJECT[index01].mDATA.aName, mPLAY->mAVATAR_OBJECT[index01].mDATA.aKillOtherTribe);
                mUTIL->DrawFont2D(tString, (sX + 74) - mUTIL->ReturnStringLength(tString) / 2, (sY + 8), 1);
                if (mPLAY->mAVATAR_OBJECT[index01].mDATA.aLifeValue >= 1)
                {
                    img_id = int((float)mPLAY->mAVATAR_OBJECT[index01].mDATA.aLifeValue * 41.0f / (float)mPLAY->mAVATAR_OBJECT[index01].mDATA.aMaxLifeValue) + 351;
                    DrawLifeBar(img_id, sX, sY);
                }
            }
            break;
        case 2:
            for (index01 = 1; index01 < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[index01].mCheckValidState || !mPLAY->mAVATAR_OBJECT[index01].mDATA.aVisibleState || !mPLAY->CheckPossibleAvatarTarget(mPLAY->mAVATAR_OBJECT[index01].mDATA.aAction.aSort) || mPLAY->mAVATAR_OBJECT[index01].mServerIndex != mMYINFO->mSelectObjIndex || mPLAY->mAVATAR_OBJECT[index01].mUniqueNumber != mMYINFO->mSelectObjUniqueNumber); ++index01)
                ;
            if (index01 != mPLAY->MAX_AVATAR_OBJECT)
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[350], sX, sY);
                if (mMYINFO->mPresentZoneNumber == 324)
                    sprintf(tString, "%s", mMESSAGE->Return(mPLAY->mAVATAR_OBJECT[index01].mDATA.aBattleTeam + 2685));
                else
                    sprintf(tString, "%s(%d)", mPLAY->mAVATAR_OBJECT[index01].mDATA.aName, mPLAY->mAVATAR_OBJECT[index01].mDATA.aKillOtherTribe);
                mUTIL->DrawFont2D(tString, (sX + 74) - mUTIL->ReturnStringLength(tString) / 2, (sY + 8), 2);
                if (mPLAY->mAVATAR_OBJECT[index01].mDATA.aLifeValue >= 1)
                {
                    img_id = int((float)mPLAY->mAVATAR_OBJECT[index01].mDATA.aLifeValue * 41.0f / (float)mPLAY->mAVATAR_OBJECT[index01].mDATA.aMaxLifeValue) + 351;
                    DrawLifeBar(img_id, sX, sY);
                }
            }
            break;
        case 3:
            for (index01 = 1; index01 < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[index01].mCheckValidState || !mPLAY->mAVATAR_OBJECT[index01].mDATA.aVisibleState || !mPLAY->CheckPossibleAvatarTarget(mPLAY->mAVATAR_OBJECT[index01].mDATA.aAction.aSort) || mPLAY->mAVATAR_OBJECT[index01].mServerIndex != mMYINFO->mSelectObjIndex || mPLAY->mAVATAR_OBJECT[index01].mUniqueNumber != mMYINFO->mSelectObjUniqueNumber); ++index01)
                ;
            if (index01 != mPLAY->MAX_AVATAR_OBJECT)
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[350], sX, sY);
                if (mMYINFO->mPresentZoneNumber == 324)
                    sprintf(tString, "%s", mMESSAGE->Return(mPLAY->mAVATAR_OBJECT[index01].mDATA.aBattleTeam + 2685));
                else
                {
                    #ifndef LNW33
                    sprintf( tString, "%s(%d)", mPLAY->mAVATAR_OBJECT[index01].mDATA.aName, mPLAY->mAVATAR_OBJECT[index01].mDATA.aKillOtherTribe);
                    #else
                    sprintf( tString, "%s(%d)", mMESSAGE->Return( mPLAY->mAVATAR_OBJECT[index01].mDATA.aTribe + 75 ), mPLAY->mAVATAR_OBJECT[index01].mDATA.aKillOtherTribe );
                    #endif
                }
                mUTIL->DrawFont2D(tString, (sX + 74) - mUTIL->ReturnStringLength(tString) / 2, (sY + 8), 2);
                if (mPLAY->mAVATAR_OBJECT[index01].mDATA.aLifeValue >= 1)
                {
                    img_id = int((float)mPLAY->mAVATAR_OBJECT[index01].mDATA.aLifeValue * 41.0f / (float)mPLAY->mAVATAR_OBJECT[index01].mDATA.aMaxLifeValue) + 351;
                    DrawLifeBar(img_id, sX, sY);
                }
            }
            break;
        case 4:
            if (mUTIL->ReturnLengthXYZ(mPLAY->mNPC_OBJECT[mMYINFO->mSelectObjIndex].nAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 500.0f)
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[350], sX, sY);
                strcpy(tString, mPLAY->mNPC_OBJECT[mMYINFO->mSelectObjIndex].nInfo->nName);
                mUTIL->DrawFont2D(tString, (sX + 74) - mUTIL->ReturnStringLength(tString) / 2, (sY + 8), mUTIL->ReturnNPCNameColor(mPLAY->mNPC_OBJECT[mMYINFO->mSelectObjIndex].nInfo->nIndex));
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[392], sX + 16, sY + 29);
            }
            break;
        case 5:
            for (index01 = 0; index01 < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[index01].mCheckValidState || !mPLAY->CheckPossibleMonsterTarget(mPLAY->mMONSTER_OBJECT[index01].mDATA.mAction.aSort) || mPLAY->mMONSTER_OBJECT[index01].mIndex != mMYINFO->mSelectObjIndex || mPLAY->mMONSTER_OBJECT[index01].mUniqueNumber != mMYINFO->mSelectObjUniqueNumber); ++index01)
                ;
            if (index01 != mPLAY->MAX_MONSTER_OBJECT)
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[350], sX, sY);
                sprintf(tString, "%s", mPLAY->mMONSTER_OBJECT[index01].mMONSTER_INFO->mName);
                mUTIL->DrawFont2D(tString, (sX + 74) - mUTIL->ReturnStringLength(tString) / 2, (sY + 8), mUTIL->ReturnMonsterNameColor(&mPLAY->mMONSTER_OBJECT[index01]));

                //sprintf(tString, "HP %d / %d", mPLAY->mMONSTER_OBJECT[index01].mDATA.mLifeValue, mPLAY->mMONSTER_OBJECT[index01].mMONSTER_INFO->mLife);

                if (mPLAY->mMONSTER_OBJECT[index01].mMONSTER_INFO->mIndex != 1407)
                {
                    int tColor;
                    char curHp[128] = { 0 }, maxHp[128] = { 0 };
                    mUTIL->ChangeMoneyToString(mPLAY->mMONSTER_OBJECT[index01].mDATA.mLifeValue, curHp, &tColor);
                    mUTIL->ChangeMoneyToString(mPLAY->mMONSTER_OBJECT[index01].mMONSTER_INFO->mLife, maxHp, &tColor);

                    sprintf(tString, "HP %s / %s", curHp, maxHp);

                    mUTIL->DrawFont2D(tString, (sX + 74) - mUTIL->ReturnStringLength(tString) / 2, (sY + 50), 12);

                    if (mPLAY->mMONSTER_OBJECT[index01].mDATA.mLifeValue >= 1)
                    {
                        img_id = int((float)mPLAY->mMONSTER_OBJECT[index01].mDATA.mLifeValue * 41.0f / (float)mPLAY->mMONSTER_OBJECT[index01].mMONSTER_INFO->mLife) + 351;
                        DrawLifeBar(img_id, sX, sY);
                    }
                }
            }
            break;
        }
        
        ExamineSelectObject(mX, mY, &tSelectObjectSort, &tSelectObjectIndex, mGAMEOPTION->mDisplayName ? 1 : 0);
        
        //if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue > 0) {
        //    extern void MONSTER_OBJECT__DrawHPBar(MONSTER_OBJECT*);
        //    for (index01 = 0; index01 < mPLAY->MAX_MONSTER_OBJECT; index01++)
        //        MONSTER_OBJECT__DrawHPBar(&mPLAY->mMONSTER_OBJECT[index01]);
        //}
        
        switch (tSelectObjectSort)
        {
        case 0:
            if (mUTIL->CheckPossibleMoveForMousePoint(mX, mY))
                mPOINTER->Set(7);
            else
                mPOINTER->Set(8);
            break;
        case 1:
            mPOINTER->Set(int(mApp->hPresentElapsedSeconds + mApp->hPresentElapsedSeconds) % 2 + 1);
            mPLAY->mAVATAR_OBJECT[tSelectObjectIndex].DrawInfo(2, tSelectObjectIndex, dTime);
            break;
        case 2:
        case 3:
            mPOINTER->Set((int(mApp->hPresentElapsedSeconds + mApp->hPresentElapsedSeconds) % 2) + 3);
            mPLAY->mAVATAR_OBJECT[tSelectObjectIndex].DrawInfo(2, tSelectObjectIndex, dTime);
            break;
        case 4:
            mPOINTER->Set((int)(mApp->hPresentElapsedSeconds + mApp->hPresentElapsedSeconds) % 2 + 1);
            mPLAY->mNPC_OBJECT[tSelectObjectIndex].DrawInfo(2, tSelectObjectIndex, dTime);
            break;
        case 5:
            mPOINTER->Set((int)(mApp->hPresentElapsedSeconds + mApp->hPresentElapsedSeconds) % 2 + 3);
            mPLAY->mMONSTER_OBJECT[tSelectObjectIndex].DrawInfo(tSelectObjectIndex, dTime);
            break;
        case 6:
            mPOINTER->Set((int)(mApp->hPresentElapsedSeconds + mApp->hPresentElapsedSeconds) % 2 + 5);
            break;
        case 7:
            mPOINTER->Set((int)(mApp->hPresentElapsedSeconds + mApp->hPresentElapsedSeconds) % 2 + 1);
            mPLAY->mDEPUTY_PSHOP[tSelectObjectIndex].DrawInfo(dTime);
            break;
        }
        if (mMYINFO->mCheckLevelBattle49TypeOpenEffect)
        {
            mMYINFO->AdjustScreenCoord(mMYINFO->mLevelBattle49TypeOpenEffectImageIndex + 2472, 0, 192, &sX, &sY);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[mMYINFO->mLevelBattle49TypeOpenEffectImageIndex + 2472], sX, sY);
        }
        if (mMYINFO->mCheckLevelBattle51TypeOpenEffect)
        {
            mMYINFO->AdjustScreenCoord(mMYINFO->mLevelBattle51TypeOpenEffectImageIndex + 2487, 0, 192, &sX, &sY);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[mMYINFO->mLevelBattle51TypeOpenEffectImageIndex + 2487], sX, sY);
        }
        if (mMYINFO->mCheckLevelBattle53TypeOpenEffect)
        {
            mMYINFO->AdjustScreenCoord(mMYINFO->mLevelBattle53TypeOpenEffectImageIndex + 2502, 0, 192, &sX, &sY);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[mMYINFO->mLevelBattle53TypeOpenEffectImageIndex + 2502], sX, sY);
        }
        if (mMYINFO->mCheckLevelBattle319TypeOpenEffect)
        {
            mMYINFO->AdjustScreenCoord(mMYINFO->mLevelBattle319TypeOpenEffectImageIndex + 2472, 0, 192, &sX, &sY);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[mMYINFO->mLevelBattle319TypeOpenEffectImageIndex + 2472], sX, sY);
        }
        mUI->Draw();
        CIMGUI::End();

        if (mTS_INPUT->mCheckCameraRecord)
        {
            switch (mTS_INPUT->mCameraRecordState)
            {
            case 1:
                strcpy(tString, "[CAMERA_RECORD_MODE]::F_MODE");
                break;
            case 2:
                strcpy(tString, "[CAMERA_RECORD_MODE]::P_MODE");
                break;
            case 3:
                strcpy(tString, "[CAMERA_RECORD_MODE]::L_MODE");
                break;
            }
            mUTIL->DrawFont2D(tString, 100, 100, 1);
            sprintf(tString, "[(W)-(S)-SPEED]::%.1f", mTS_INPUT->mCameraRecordSpeed[0]);
            if (mTS_INPUT->mCameraRecordSpeedMode)
                mUTIL->DrawFont2D(tString, 100, 120, 1);
            else
                mUTIL->DrawFont2D(tString, 100, 120, 3);
            sprintf(tString, "[(A)-(D)-SPEED]::%.1f", mTS_INPUT->mCameraRecordSpeed[1]);
            if (mTS_INPUT->mCameraRecordSpeedMode == 1)
                mUTIL->DrawFont2D(tString, 100, 140, 3);
            else
                mUTIL->DrawFont2D(tString, 100, 140, 1);
            sprintf(tString, "[(Q)-(E)-SPEED]::%.1f", mTS_INPUT->mCameraRecordSpeed[2]);
            if (mTS_INPUT->mCameraRecordSpeedMode == 2)
                mUTIL->DrawFont2D(tString, 100, 160, 3);
            else
                mUTIL->DrawFont2D(tString, 100, 160, 1);
            sprintf(tString, "[(R)-(F)-SPEED]::%.1f", mTS_INPUT->mCameraRecordSpeed[3]);
            if (mTS_INPUT->mCameraRecordSpeedMode == 3)
                mUTIL->DrawFont2D(tString, 100, 180, 3);
            else
                mUTIL->DrawFont2D(tString, 100, 180, 1);
        }
    }
    sY = 80;
    if (mMYINFO->mPresentZoneNumber == 49 || mMYINFO->mPresentZoneNumber == 146 || mMYINFO->mPresentZoneNumber == 149)
    {
        if (mMYINFO->mCheckLevelBattle49TypeInfo)
        {
            sX = mMYINFO->mScreenXSize / 2;
            sX = sX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3035]) / 2;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3035], sX, sY);
            for (index01 = 0; index01 < 3; index01++)
            {
                img_id = mMYINFO->mLevelBattle49TypeInfo[index01] % 1000 / 100 + 2117;
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[img_id], sX + 104 * index01 + 32, sY + 28);
                img_id = mMYINFO->mLevelBattle49TypeInfo[index01] % 100 / 10 + 2117;
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[img_id], sX + 104 * index01 + 57, sY + 28);
                img_id = mMYINFO->mLevelBattle49TypeInfo[index01] % 10 + 2117;
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[img_id], sX + 104 * index01 + 82, sY + 28);
            }
        }
    }
    else if ((mMYINFO->mPresentZoneNumber == 154 || mMYINFO->mPresentZoneNumber == 157 || mMYINFO->mPresentZoneNumber == 160 || mMYINFO->mPresentZoneNumber == 120 || mMYINFO->mPresentZoneNumber == 121 || mMYINFO->mPresentZoneNumber == 122 || mMYINFO->mPresentZoneNumber == 295 || mMYINFO->mPresentZoneNumber == 296) && mMYINFO->mCheckLevelBattle49TypeInfo)
    {
        sX = mMYINFO->mScreenXSize / 2;
        sX = sX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2703]) / 2;
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2703], sX, sY);
        for (index01 = 0; index01 < 4; index01++)
        {
            img_id = mMYINFO->mLevelBattle49TypeInfo[index01] % 1000 / 100 + 2117;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[img_id], sX + 104 * index01 + 32, sY + 28);
            img_id = mMYINFO->mLevelBattle49TypeInfo[index01] % 100 / 10 + 2117;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[img_id], sX + 104 * index01 + 57, sY + 28);
            img_id = mMYINFO->mLevelBattle49TypeInfo[index01] % 10 + 2117;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[img_id], sX + 104 * index01 + 82, sY + 28);
        }
    }
    if (mMYINFO->mPresentZoneNumber == 194 && (mPLAY->mWorldInfo.mZone194TypeState == 3 || mPLAY->mWorldInfo.mZone194TypeState == 4))
    {
        sX = mMYINFO->mScreenXSize / 2;
        sX = sX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2703]) / 2;
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2703], sX, sY);
        for (index01 = 0; index01 < 4; ++index01)
        {
            img_id = mMYINFO->mZone194BattleInfo[index01] % 1000 / 100 + 2117;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[img_id], sX + 104 * index01 + 32, sY + 28);
            img_id = mMYINFO->mZone194BattleInfo[index01] % 100 / 10 + 2117;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[img_id], sX + 104 * index01 + 57, sY + 28);
            img_id = mMYINFO->mZone194BattleInfo[index01] % 10 + 2117;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[img_id], sX + 104 * index01 + 82, sY + 28);
        }
    }
    if ((mMYINFO->mPresentZoneNumber == 267 || mMYINFO->mPresentZoneNumber == 268 || mMYINFO->mPresentZoneNumber == 269 || mMYINFO->mPresentZoneNumber == 250) && mMYINFO->mCheck267TypeInfo)
    {
        if (mMYINFO->mPresentZoneNumber == 267)
        {
            sX = mMYINFO->mScreenXSize / 2;
            sX = sX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3035]) / 2;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3035], sX, sY);
            for (index01 = 0; index01 < 3; ++index01)
            {
                img_id = mMYINFO->m267TypeInfo[index01] % 1000 / 100 + 2117;
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[img_id], sX + 104 * index01 + 32, sY + 28);
                img_id = mMYINFO->m267TypeInfo[index01] % 100 / 10 + 2117;
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[img_id], sX + 104 * index01 + 57, sY + 28);
                img_id = mMYINFO->m267TypeInfo[index01] % 10 + 2117;
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[img_id], sX + 104 * index01 + 82, sY + 28);
            }
        }
        else
        {
            sX = mMYINFO->mScreenXSize / 2;
            sX = sX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2703]) / 2;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2703], sX, sY);
            for (index01 = 0; index01 < 4; ++index01)
            {
                img_id = mMYINFO->m267TypeInfo[index01] % 1000 / 100 + 2117;
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[img_id], sX + 104 * index01 + 32, sY + 28);
                img_id = mMYINFO->m267TypeInfo[index01] % 100 / 10 + 2117;
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[img_id], sX + 104 * index01 + 57, sY + 28);
                img_id = mMYINFO->m267TypeInfo[index01] % 10 + 2117;
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[img_id], sX + 104 * index01 + 82, sY + 28);
            }
        }
    }
    if (mMYINFO->mCheck297TypeInfo || mMYINFO->mCheck200TypeInfo)
    {
        if (mMYINFO->mPresentZoneNumber == 297)
        {
            sX = mMYINFO->mScreenXSize / 2;
            sX = sX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[3035]) / 2;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3035], sX, 80);
            for (index01 = 0; index01 < 3; ++index01)
            {
                img_id = mMYINFO->mZone297TypeMonsterInfo[index01] % 1000 / 100 + 2117;
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[img_id], sX + 104 * index01 + 32, sY + 28);
                img_id = mMYINFO->mZone297TypeMonsterInfo[index01] % 100 / 10 + 2117;
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[img_id], sX + 104 * index01 + 57, sY + 28);
                img_id = mMYINFO->mZone297TypeMonsterInfo[index01] % 10 + 2117;
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[img_id], sX + 104 * index01 + 82, sY + 28);
            }
        }
        else
        {
            sX = mMYINFO->mScreenXSize / 2;
            sX = sX - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[2703]) / 2;
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2703], sX, 80);
            for (index01 = 0; index01 < 4; ++index01)
            {
                img_id = mMYINFO->mZone297TypeMonsterInfo[index01] % 1000 / 100 + 2117;
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[img_id], sX + 104 * index01 + 32, sY + 28);
                img_id = mMYINFO->mZone297TypeMonsterInfo[index01] % 100 / 10 + 2117;
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[img_id], sX + 104 * index01 + 57, sY + 28);
                img_id = mMYINFO->mZone297TypeMonsterInfo[index01] % 10 + 2117;
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[img_id], sX + 104 * index01 + 82, sY + 28);
            }
        }
    }
}

void MAIN::DrawWorld(int tDrawSort, float dTime, float* tPostLimitCoord, D3DLIGHT9* light ) 
{
    mGDATA->mZONE.mWORLD.Draw( tDrawSort, 1, 0.005f, 1, tPostLimitCoord, mUTIL->ReturnViewLength(), 0.3f );
    Draw6ForZone( tDrawSort, dTime );
    
    if(tDrawSort == 1)
        Draw6Shadow();
    
    Draw6SObject( tDrawSort, dTime );
    Draw6SelectTarget( tDrawSort );
    
    mGXD->mGraphicDevice->SetRenderState( D3DRS_ALPHAFUNC, D3DCMP_GREATER );
    mGXD->mGraphicDevice->SetRenderState( D3DRS_SRCBLEND, D3DBLEND_SRCALPHA );
    mGXD->mGraphicDevice->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA );
    if ( TW2AddIn::mGXD->mPresentShaderProgramNumber )
    {
        TW2AddIn::mGXD->mPresentShaderProgramNumber = 0;
        TW2AddIn::mGXD->mGraphicDevice->SetVertexShader( 0 );
        TW2AddIn::mGXD->mGraphicDevice->SetPixelShader( 0 );
    }

    if (tDrawSort == 2) {
        mGXD->BeginForPOBJECT();
        for (int index01 = 0; index01 < mPLAY->MAX_EFFECT_OBJECT; ++index01)
        {
            if (mPLAY->mEFFECT_OBJECT[index01].mCheckValidState)
                mPLAY->mEFFECT_OBJECT[index01].Draw(3, index01, dTime);
        }
        mGXD->EndForPOBJECT();

        mGXD->SetLight(light);
        TW2AddIn::mGXD->SetLight(light);

        if (TW2AddIn::mGXD->m_Atmosphere.m_bUseSilverLining)
            TW2AddIn::mGXD->m_Atmosphere.EndRender();

        TW2AddIn::mGXD->ProcessForFilter();
    }
};

#include "H02_GNetwork.h"
void MAIN::Logic6( float dTime )
{
    float tCameraEyeX, tCameraEyeY, tCameraEyeZ, tCameraLookY;
    int index01;
    int tZoneNumber;
    dTime6 = dTime;

    switch ( mSubMode )
    {
    case 0:
        imgnumber.Clear();
        mUTIL->AdjustViewEnvironment2();
        mPOINTER->Set(0);
        mEDITBOX->Set(0);
        for ( int i = 0; i < ARRAYSIZE(bIsClick); i++ )
            bIsClick[i] = 0;
        mSubMode = 1;
        mTicks = 0;
        return;
    case 1:
        if (++mTicks >= (5000 * mApp->hFrameStage))
        {
            mMBOXUI->Set(2, mMESSAGE->Return(71), aEmptyChar);
            mSubMode = 2;
            mTicks = 0;
        }
        return;
    case 2:
        return;
    case 3:
        tCameraLookY = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1] + 10.0f;
        tCameraEyeX = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0] + 50.0f;
        tCameraEyeY = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1] + 60.0f;
        tCameraEyeZ = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2] + 50.0f;
        mGXD->SetCameraPosition(tCameraEyeX, tCameraEyeY, tCameraEyeZ, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0], tCameraLookY, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2] );
        TW2AddIn::mGXD->SetCameraPosition(tCameraEyeX, tCameraEyeY, tCameraEyeZ, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0], tCameraLookY, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2]);
        mTS_INPUT->mPostCameraLength = mUTIL->ReturnLengthXYZ( &mGXD->mCameraEye.x, &mGXD->mCameraLook.x );
        mSubMode = 4;
        mTicks = 0;
        mNPCUI->mResetCashItemInfo = 1;
        mNPCUI->mValidCashItemInfo = 0;
        return;
    default:
        if (!(++mTicks % (300 * mApp->hFrameStage)))
        {
            if (!mTRANSFER->T_HEARTBEAT_SEND(KAntiCheat::GetInstance()->GetLastSend(), (BYTE*)KAntiCheat::GetInstance()->GetData()))
            {
                //mBASICUI->Insert1("Anti Cheat Disconnected");
                mCHOICEUI->m01Active = 0;
                mCHOICEUI->OffForDeath();
            }
            if (!mTRANSFER->T_CLIENT_OK_FOR_ZONE_SEND(mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aAutoTime, mMYINFO->mUseAvatar.aAutoTime2, mMYINFO->mUseAvatar.aAutoState))
            {
                mBASICUI->Insert1(70);
                mCHOICEUI->m01Active = 0;
                mCHOICEUI->OffForDeath();
            }
            if (strcmp(mMYINFO->mUseAvatar.aTeacher, aEmptyChar) || strcmp(mMYINFO->mUseAvatar.aStudent, aEmptyChar))
                mTRANSFER->T_TEACHER_STATE_SEND();
        }

        mCycleHour = mMYINFO->mServerHour;
        mCycleMin = mMYINFO->mServerMin;
        //mCycleSec++;
        //if (mCycleSec >= 1) {
        //    mCycleSec = 0;
        //    mCycleMin++;
        //    if (mCycleMin >= 60) {
        //        mCycleMin = 0;
        //        mCycleHour = (mCycleHour + 1) % 24; // Increment hour and wrap around every 24 hours
        //    }
        //}
        if ((mMYINFO->mServerHour >= 20 && mMYINFO->mServerMin >= 55) || (mMYINFO->mServerHour <= 3 && mMYINFO->mServerMin <= 59))
        {
            mCycleHour = 3;
            mCycleMin = 59;
        }
        //printf("H:%d,M:%d,S:%d\n", mCycleHour, mCycleMin, mCycleSec);
        if (mMYINFO->mCheckSendActionPacket && mApp->hPresentElapsedSeconds - mMYINFO->mSendActionPacketPostTime > 10.0f )
            mMYINFO->mCheckSendActionPacket = 0;

        mAUTOUI->ProcessForAuto();
        mGDATA->mZONE.mWORLD.Update( 15.0f, dTime );
        Logic6ForZone(dTime);

        mPLAY->mAVATAR_OBJECT[0].Update(0, dTime);
        ProcessForCamera();

        for ( index01 = 1; index01 < mPLAY->MAX_AVATAR_OBJECT; index01++ )
        {
            if ( mPLAY->mAVATAR_OBJECT[index01].mCheckValidState )
            {
                #ifdef USE_FIX_DEATH_DISPLAY_BUG
                if ( mPLAY->mAVATAR_OBJECT[index01].mDATA.aAction.aSort == 12 )
                {
                    if (mPLAY_mAVATAR_OBJECT_mUpdateDeathTime[index01] != 0.0f)
                    {
                        float t = mApp->hPresentElapsedSeconds - mPLAY_mAVATAR_OBJECT_mUpdateDeathTime[index01];
                        if (t > 5.0f)
                        {
                            mPLAY_mAVATAR_OBJECT_mUpdateDeathTime[index01] = 0.0f;
                            mPLAY->mAVATAR_OBJECT[index01].Free();
                            continue;
                        }
                    }
                }
                #endif

                if (mApp->hPresentElapsedSeconds - mPLAY->mAVATAR_OBJECT[index01].mUpdateTime <= 7.5f)
                    mPLAY->mAVATAR_OBJECT[index01].Update( index01, dTime );
                else
                    mPLAY->mAVATAR_OBJECT[index01].Free();
            }
        }
        for ( index01 = 0; index01 < mPLAY->MAX_NPC_OBJECT; index01++ )
        {
            if ( mPLAY->mNPC_OBJECT[index01].mCheckValidState )
                mPLAY->mNPC_OBJECT[index01].Update( index01, dTime );
        }
        for (index01 = 0; index01 < mPLAY->MAX_MONSTER_OBJECT; index01++)
        {
            if (!mPLAY->mMONSTER_OBJECT[index01].mCheckValidState && mPLAY->mMONSTER_OBJECT[index01].mDATA.mLifeValue > 0)
                mPLAY->mMONSTER_OBJECT[index01].mCheckValidState = TRUE;
            if (mPLAY->mMONSTER_OBJECT[index01].mCheckValidState)
            {
                if (mApp->hPresentElapsedSeconds - mPLAY->mMONSTER_OBJECT[index01].mUpdateTime <= 7.5f)
                    mPLAY->mMONSTER_OBJECT[index01].Update(index01, dTime);
                else
                    mPLAY->mMONSTER_OBJECT[index01].Free();
            }
        }

        for ( index01 = 0; index01 < mPLAY->MAX_ITEM_OBJECT; index01++ )
        {
            if ( mPLAY->mITEM_OBJECT[index01].mCheckValidState )
            {
                if ( mApp->hPresentElapsedSeconds - mPLAY->mITEM_OBJECT[index01].mUpdateTime <= 7.5f )
                    mPLAY->mITEM_OBJECT[index01].Update( index01, dTime );
                else
                    mPLAY->mITEM_OBJECT[index01].Free();
            }
        }
        for ( index01 = 0; index01 < mPLAY->MAX_EFFECT_OBJECT; index01++ )
        {
            if ( mPLAY->mEFFECT_OBJECT[index01].mCheckValidState )
                mPLAY->mEFFECT_OBJECT[index01].Update( index01, dTime);
        }
        for ( index01 = 0; index01 < mPLAY->MAX_DEPUTY_PSHOP; index01++ )
        {
            if ( mPLAY->mDEPUTY_PSHOP[index01].mCheckValidState )
                mPLAY->mDEPUTY_PSHOP[index01].Update( dTime );
        }

        if (mTicks % (30 * mApp->hFrameStage) || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 11 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 12 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 33 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 34 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 35 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 36 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 37 || mUI->CheckActiveUIForItem())
            goto LABEL_66;
        if ( CheckForInventory() && mMYINFO->mUseAvatar.aAutoState != 1 )
        {
            ProcessForGetItem4();
        LABEL_66:
            switch (mMYINFO->mSelectObjSort)
            {
            case 1:
            case 2:
            case 3:
                for (index01 = 1; index01 < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[index01].mCheckValidState || !mPLAY->mAVATAR_OBJECT[index01].mDATA.aVisibleState || !mPLAY->CheckPossibleAvatarTarget(mPLAY->mAVATAR_OBJECT[index01].mDATA.aAction.aSort) || mPLAY->mAVATAR_OBJECT[index01].mServerIndex != mMYINFO->mSelectObjIndex || mPLAY->mAVATAR_OBJECT[index01].mUniqueNumber != mMYINFO->mSelectObjUniqueNumber); ++index01)
                    ;
                if (index01 == mPLAY->MAX_AVATAR_OBJECT)
                    mMYINFO->mSelectObjSort = 0;
                break;
            case 4:
                if (mUTIL->ReturnLengthXYZ(mPLAY->mNPC_OBJECT[mMYINFO->mSelectObjIndex].nAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) > 500.0f)
                    mMYINFO->mSelectObjSort = 0;
                break;
            case 5:
                for (index01 = 0; index01 < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[index01].mCheckValidState || !mPLAY->CheckPossibleMonsterTarget(mPLAY->mMONSTER_OBJECT[index01].mDATA.mAction.aSort) || mPLAY->mMONSTER_OBJECT[index01].mIndex != mMYINFO->mSelectObjIndex || mPLAY->mMONSTER_OBJECT[index01].mUniqueNumber != mMYINFO->mSelectObjUniqueNumber); ++index01)
                    ;
                if (index01 == mPLAY->MAX_MONSTER_OBJECT)
                    mMYINFO->mSelectObjSort = 0;
                break;
            case 7:
                if (mUTIL->ReturnLengthXYZ(mPLAY->mDEPUTY_PSHOP[mMYINFO->mSelectObjIndex].mInfo.pLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) > 500.0f)
                    mMYINFO->mSelectObjSort = 0;
                break;
            }
            mMYINFO->ProcessForQuestCall();
            if (!(mTicks % (30 * mApp->hFrameStage)))
            {
                tZoneNumber = mZONEMOVEINFO->ReturnNextZone(mMYINFO->mPresentZoneNumber, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
                if (tZoneNumber != -1 && !mMYINFO->mMoveZoneState)
                {
                    float tCoord[3];
                    mZONEMOVEINFO->SetStartCoord(tZoneNumber, mMYINFO->mPresentZoneNumber, tCoord);
                    mMYINFO->Teleport(4, 0, tZoneNumber, tCoord);
                }
            }
            if ( mPLAY->CheckTrap(mMYINFO->mUseAvatar.aTribe) && !mMYINFO->mUserSort )
            {
                for (index01 = 0; index01 < 5; ++index01)
                {
                    if ((mMYINFO->mTrapPosition[index01][0] != 0.0f || mMYINFO->mTrapPosition[index01][1] != 0.0f || mMYINFO->mTrapPosition[index01][2] != 0.0f) && mUTIL->ReturnLengthXYZ(mMYINFO->mTrapPosition[index01], mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) < 100.0f)
                    {
                        mMYINFO->mTrapPosition[index01][0] = 0.0f;
                        mMYINFO->mTrapPosition[index01][1] = 0.0f;
                        mMYINFO->mTrapPosition[index01][2] = 0.0f;
                        mTRANSFER->T_TRAP_CHECK_SEND(index01, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
                    }
                }
            }
            mGAMENOTICE->ProcessForInsert();
        }
        /*MoveSpeed Protect*/
        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aEffectValueForView[7] > 0)
        {
            if (mFACTOR->GetWeaponClass2(mPLAY->mAVATAR_OBJECT[0].mDATA.aEquipForView) != 3)
            {
                mNETWORK->CLOSE();
                return;
            }
            if (mPLAY->mAVATAR_OBJECT[0].mDATA.aEffectValueForView[7] > 30)
            {
                mNETWORK->CLOSE();
                return;
            }
        }
        return;
    }

}

void MAIN::Draw6( float dTime )
{
    float tPostLimitCoord[3] = {0};
    D3DLIGHT9 light;
    POINT Point;
    
    if( !ReadyForDrawing() )
        return;

    mGXD->BeginForDrawing(0);
    //mGXD->BeginForDrawing(&mGDATA->mZONE.mSKY);

    if (  mSubMode >= 0 && mSubMode <= 1 )
    {
        mGXD->EndForDrawing();
        return;
    }
    else if ( mSubMode == 2 )
    {
        mGXD->BeginFor2D();
        mUI->Draw();
        mGXD->EndFor2D();
        mGXD->EndForDrawing();
        return;
    }
    else if ( mSubMode >= 3 )
    {
        TW2AddIn::mGXD->mPerspectiveMatrix = mGXD->mPerspectiveMatrix;
        TW2AddIn::mGXD->mViewMatrix = mGXD->mViewMatrix;
        TW2AddIn::mGXD->mWorldMatrix = mGXD->mWorldMatrix;
        TW2AddIn::mGXD->mCameraEye = mGXD->mCameraEye;
        TW2AddIn::mGXD->mCameraLook = mGXD->mCameraLook;
        TW2AddIn::mGXD->mCameraForward = mGXD->mCameraForward;
        TW2AddIn::mGXD->SetDefaultTextureSamplerState();
        mGXD->mGraphicDevice->Clear( 0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL, 0, 1.0f, 0 );
        mGXD->mGraphicDevice->SetRenderState( D3DRS_ALPHAFUNC, D3DCMP_GREATER );
        mGXD->mGraphicDevice->SetRenderState( D3DRS_SRCBLEND, D3DBLEND_SRCALPHA );
        mGXD->mGraphicDevice->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA );
        if ( TW2AddIn::mGXD->mPresentShaderProgramNumber )
        {
            TW2AddIn::mGXD->mPresentShaderProgramNumber = 0;
            TW2AddIn::mGXD->mGraphicDevice->SetVertexShader( 0 );
            TW2AddIn::mGXD->mGraphicDevice->SetPixelShader( 0 );
        }

        if(TW2AddIn::mGXD->m_Atmosphere.m_bUseSilverLining)
            TW2AddIn::mGXD->m_Atmosphere.StartRender();
        //TW2AddIn::mGXD->m_Atmosphere.SetTimeAndLocation(37.6, 127.0, 2024, mMYINFO->mServerMon, 26, mMYINFO->mServerHour, mMYINFO->mServerMin, 0);

        CopyMemory(&mGXD->mLight, &TW2AddIn::mGXD->mLight, sizeof(D3DLIGHT9));
        CopyMemory(&light , &mGXD->mLight, sizeof(D3DLIGHT9));
        mGXD->SetBrightness(mGAMEOPTION->mBrightness, &light);
        mGXD->mGraphicDevice->SetLight( 0, &mGXD->mLight );
        CopyMemory(&TW2AddIn::mGXD->mLight, &mGXD->mLight, sizeof(D3DLIGHT9));
        TW2AddIn::mGXD->mGraphicDevice->SetLight( 0, &TW2AddIn::mGXD->mLight );

        tPostLimitCoord[0] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0];
        tPostLimitCoord[1] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1];
        tPostLimitCoord[2] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2];

        DrawWorld( 1, dTime, tPostLimitCoord, &light );
        DrawWorld( 2, dTime, tPostLimitCoord, &light );
        //TW2AddIn::mGXD->m_Atmosphere.SetTimeAndLocation(40.0, 116.0, 2010, mMYINFO->mServerMon, mMYINFO->mServerDay, mCycleHour, mCycleMin, 0);

        GetCursorPos(&Point);
        ScreenToClient(mApp->hMainWindow, &Point);
        mGXD->BeginFor2D();
        Draw62D(Point.x, Point.y, dTime);
        mGXD->EndFor2D();
        
        #ifdef LNW33
        if (mWebUI.mReady)
            mWebUI.render();
        #endif

        mGXD->EndForDrawing();
    }
}

void MAIN::Logic6ForZone( float dTime )
{
    int v4;

    mGDATA->mZONE.mWSOUND.Play( mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation, mGAMEOPTION->mSoundOption[0] );
    if ( mApp->hPresentElapsedSeconds - mMYINFO->mBGMPlayPostTime > 900.0f )
    {
        mMYINFO->mBGMPlayPostTime = mApp->hPresentElapsedSeconds;
        if ( mGAMEOPTION->mSoundOption[2] == 1 )
            mGDATA->mZONE.mBGM.Play(0, 100, 0);
    }
    if ( mMYINFO->mCheckLevelBattle49TypeOpenEffect )
    {
        if (!(mTicks % (6 * mApp->hFrameStage)))
            ++mMYINFO->mLevelBattle49TypeOpenEffectImageIndex;
        if ( mMYINFO->mLevelBattle49TypeOpenEffectImageIndex > 14 )
            mMYINFO->mCheckLevelBattle49TypeOpenEffect = 0;
    }
    if ( mMYINFO->mCheckLevelBattle51TypeOpenEffect )
    {
        if ( !(mTicks % (6 * mApp->hFrameStage)) )
            ++mMYINFO->mLevelBattle51TypeOpenEffectImageIndex;
        if ( mMYINFO->mLevelBattle51TypeOpenEffectImageIndex > 14 )
            mMYINFO->mCheckLevelBattle51TypeOpenEffect = 0;
    }
    if ( mMYINFO->mCheckLevelBattle53TypeOpenEffect )
    {
        if (!(mTicks % (6 * mApp->hFrameStage)))
            ++mMYINFO->mLevelBattle53TypeOpenEffectImageIndex;
        if (mMYINFO->mLevelBattle53TypeOpenEffectImageIndex > 14)
            mMYINFO->mCheckLevelBattle53TypeOpenEffect = 0;
    }
    if ( mMYINFO->mCheckLevelBattleOpenGateEffect )
    {
        v4 = mMYINFO->mPresentZoneNumber >= 319 && mMYINFO->mPresentZoneNumber <= 323 ? 241 : mMYINFO->mPresentZoneNumber >= 154 ? 128 : 127;
        mMYINFO->mLevelBattleOpenGateEffectFrame = dTime * 30.0f + mMYINFO->mLevelBattleOpenGateEffectFrame;
        if (mMYINFO->mLevelBattleOpenGateEffectFrame >= (float)GetTotalFrameNum5(v4, 0))
        {
            mMYINFO->mCheckLevelBattleOpenGateEffect = 0;
            mMYINFO->mLevelBattleOpenGateEffectFrame = float(GetTotalFrameNum5(v4, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 2);
        }
    }
    if ( mMYINFO->mCheckLevelBattle53TypeEffect1 )
    {
        v4 = mMYINFO->mPresentZoneNumber >= 154 ? 142 : 140;
        mMYINFO->mLevelBattle53TypeEffectFrame1 = dTime * 30.0f + mMYINFO->mLevelBattle53TypeEffectFrame1;
        if (mMYINFO->mLevelBattle53TypeEffectFrame1 >= (float)GetTotalFrameNum5(v4, 0))
            mMYINFO->mCheckLevelBattle53TypeEffect1 = 0;
    }
    if (mMYINFO->mCheckLevelBattle53TypeEffect2)
    {
        v4 = mMYINFO->mPresentZoneNumber >= 154 ? 143 : 141;
        mMYINFO->mLevelBattle53TypeEffectFrame2 = dTime * 30.0f + mMYINFO->mLevelBattle53TypeEffectFrame2;
        if (mMYINFO->mLevelBattle53TypeEffectFrame2 >= (float)GetTotalFrameNum5(v4, 0))
            mMYINFO->mCheckLevelBattle53TypeEffect2 = 0;
    }
    if (mMYINFO->mCheckZone038Effect1)
    {
        mMYINFO->mZone038EffectFrame1 = dTime * 30.0f + mMYINFO->mZone038EffectFrame1;
        if (mMYINFO->mZone038EffectFrame1 >= (float)GetTotalFrameNum5(37, 0))
            mMYINFO->mCheckZone038Effect1 = 0;
    }
    if (mMYINFO->mCheckZone038Effect2)
    {
        mMYINFO->mZone038EffectFrame2 = dTime * 30.0f + mMYINFO->mZone038EffectFrame2;
        if (mMYINFO->mZone038EffectFrame2 >= (float)GetTotalFrameNum5(38, 0))
            mMYINFO->mCheckZone038Effect2 = 0;
    }
    if (mMYINFO->mCheckZone037Effect1)
    {
        mMYINFO->mZone037EffectFrame1 = dTime * 30.0f + mMYINFO->mZone037EffectFrame1;
        if (mMYINFO->mZone037EffectFrame1 >= (float)GetTotalFrameNum5(134, 0))
            mMYINFO->mCheckZone037Effect1 = 0;
    }
    if (mMYINFO->mCheckZone037Effect2)
    {
        mMYINFO->mZone037EffectFrame2 = dTime * 30.0f + mMYINFO->mZone037EffectFrame2;
        if (mMYINFO->mZone037EffectFrame2 >= (float)GetTotalFrameNum5(154, 0))
            mMYINFO->mCheckZone037Effect2 = 0;
    }
    if ( mMYINFO->mCheckZone175TypeGateEffect1[0] )
    {
        mMYINFO->mZone175TypeGateFrame[0] = dTime * 30.0f + mMYINFO->mZone175TypeGateFrame[0];
        if (mMYINFO->mZone175TypeGateFrame[0] >= (float)GetTotalFrameNum5(163, 0))
        {
            mMYINFO->mCheckZone175TypeGateEffect1[0] = 0;
            mMYINFO->mZone175TypeGateFrame[0] = float(GetTotalFrameNum5(163, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 2 );
        }
    }
    if (mMYINFO->mCheckZone175TypeGateEffect2[0])
    {
        mMYINFO->mZone175TypeGateFrame[0] = mMYINFO->mZone175TypeGateFrame[0] - dTime * 30.0f;
        if (mMYINFO->mZone175TypeGateFrame[0] < 0.0f)
        {
            mMYINFO->mCheckZone175TypeGateEffect2[0] = 0;
            mMYINFO->mZone175TypeGateFrame[0] = 0.0f;
        }
    }
    if (mMYINFO->mCheckZone175TypeGateEffect1[1])
    {
        mMYINFO->mZone175TypeGateFrame[1] = dTime * 30.0f + mMYINFO->mZone175TypeGateFrame[1];
        if (mMYINFO->mZone175TypeGateFrame[1] >= (float)GetTotalFrameNum5(164, 0))
        {
            mMYINFO->mCheckZone175TypeGateEffect1[1] = 0;
            mMYINFO->mZone175TypeGateFrame[1] = float(GetTotalFrameNum5(164, 0) - 1);
        }
    }
    if ( mMYINFO->mCheckZone175TypeGateEffect2[1] )
    {
        mMYINFO->mZone175TypeGateFrame[1] = mMYINFO->mZone175TypeGateFrame[1] - dTime * 30.0f;
        if ( mMYINFO->mZone175TypeGateFrame[1] < 0.0f )
        {
            mMYINFO->mCheckZone175TypeGateEffect2[1] = 0;
            mMYINFO->mZone175TypeGateFrame[1] = 0.0f;
            mGDATA->mZONE.ChangePresentMovingZone( 3 );
            if (!mUTIL->CheckGeneralMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
                mPLAY->ReturnToBonSung(0);
        }
    }
    if (mMYINFO->mCheckZone175TypeGateEffect1[2])
    {
        mMYINFO->mZone175TypeGateFrame[2] = dTime * 30.0f + mMYINFO->mZone175TypeGateFrame[2];
        if (mMYINFO->mZone175TypeGateFrame[2] >= (float)GetTotalFrameNum5(164, 0))
        {
            mMYINFO->mCheckZone175TypeGateEffect1[2] = 0;
            mMYINFO->mZone175TypeGateFrame[2] = float(GetTotalFrameNum5(164, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 4);
        }
    }
    if (mMYINFO->mCheckZone175TypeGateEffect2[2])
    {
        mMYINFO->mZone175TypeGateFrame[2] = mMYINFO->mZone175TypeGateFrame[2] - dTime * 30.0f;
        if (mMYINFO->mZone175TypeGateFrame[2] < 0.0f)
        {
            mMYINFO->mCheckZone175TypeGateEffect2[2] = 0;
            mMYINFO->mZone175TypeGateFrame[2] = 0.0f;
        }
    }
    if (mMYINFO->mCheckZone175TypeGateEffect1[3])
    {
        mMYINFO->mZone175TypeGateFrame[3] = dTime * 30.0f + mMYINFO->mZone175TypeGateFrame[3];
        if (mMYINFO->mZone175TypeGateFrame[3] >= (float)GetTotalFrameNum5(165, 0))
        {
            mMYINFO->mCheckZone175TypeGateEffect1[3] = 0;
            mMYINFO->mZone175TypeGateFrame[3] = float(GetTotalFrameNum5(165, 0) - 1);
        }
    }
    if (mMYINFO->mCheckZone175TypeGateEffect2[3])
    {
        mMYINFO->mZone175TypeGateFrame[3] = mMYINFO->mZone175TypeGateFrame[3] - dTime * 30.0f;
        if (mMYINFO->mZone175TypeGateFrame[3] < 0.0f)
        {
            mMYINFO->mCheckZone175TypeGateEffect2[3] = 0;
            mMYINFO->mZone175TypeGateFrame[3] = 0.0f;
            mGDATA->mZONE.ChangePresentMovingZone( 5);
            if (!mUTIL->CheckGeneralMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
                mPLAY->ReturnToBonSung(0);
        }
    }
    if (mMYINFO->mCheckZone175TypeGateEffect1[4])
    {
        mMYINFO->mZone175TypeGateFrame[4] = dTime * 30.0f + mMYINFO->mZone175TypeGateFrame[4];
        if (mMYINFO->mZone175TypeGateFrame[4] >= (float)GetTotalFrameNum5(165, 0))
        {
            mMYINFO->mCheckZone175TypeGateEffect1[4] = 0;
            mMYINFO->mZone175TypeGateFrame[4] = float(GetTotalFrameNum5(165, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 6);
        }
    }
    if (mMYINFO->mCheckZone175TypeGateEffect2[4])
    {
        mMYINFO->mZone175TypeGateFrame[4] = mMYINFO->mZone175TypeGateFrame[4] - dTime * 30.0f;
        if (mMYINFO->mZone175TypeGateFrame[4] < 0.0f)
        {
            mMYINFO->mCheckZone175TypeGateEffect2[4] = 0;
            mMYINFO->mZone175TypeGateFrame[4] = 0.0f;
        }
    }
    if (mMYINFO->mCheckZone175TypeGateEffect1[5])
    {
        mMYINFO->mZone175TypeGateFrame[5] = dTime * 30.0f + mMYINFO->mZone175TypeGateFrame[5];
        if (mMYINFO->mZone175TypeGateFrame[5] >= (float)GetTotalFrameNum5(166, 0))
        {
            mMYINFO->mCheckZone175TypeGateEffect1[5] = 0;
            mMYINFO->mZone175TypeGateFrame[5] = float(GetTotalFrameNum5(166, 0) - 1);
        }
    }
    if (mMYINFO->mCheckZone175TypeGateEffect2[5])
    {
        mMYINFO->mZone175TypeGateFrame[5] = mMYINFO->mZone175TypeGateFrame[5] - dTime * 30.0f;
        if (mMYINFO->mZone175TypeGateFrame[5] < 0.0f)
        {
            mMYINFO->mCheckZone175TypeGateEffect2[5] = 0;
            mMYINFO->mZone175TypeGateFrame[5] = 0.0f;
            mGDATA->mZONE.ChangePresentMovingZone( 7);
            if (!mUTIL->CheckGeneralMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
                mPLAY->ReturnToBonSung(0);
        }
    }
    if (mMYINFO->mCheckZone175TypeGateEffect1[6])
    {
        mMYINFO->mZone175TypeGateFrame[6] = dTime * 30.0f + mMYINFO->mZone175TypeGateFrame[6];
        if (mMYINFO->mZone175TypeGateFrame[6] >= (float)GetTotalFrameNum5(166, 0))
        {
            mMYINFO->mCheckZone175TypeGateEffect1[6] = 0;
            mMYINFO->mZone175TypeGateFrame[6] = float(GetTotalFrameNum5(166, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 8);
        }
    }
    if (mMYINFO->mCheckZone175TypeGateEffect2[6])
    {
        mMYINFO->mZone175TypeGateFrame[6] = mMYINFO->mZone175TypeGateFrame[6] - dTime * 30.0f;
        if (mMYINFO->mZone175TypeGateFrame[6] < 0.0f)
        {
            mMYINFO->mCheckZone175TypeGateEffect2[6] = 0;
            mMYINFO->mZone175TypeGateFrame[6] = 0.0f;
        }
    }
    if (mMYINFO->mCheckZone175TypeGateEffect1[7])
    {
        mMYINFO->mZone175TypeGateFrame[7] = dTime * 30.0f + mMYINFO->mZone175TypeGateFrame[7];
        if (mMYINFO->mZone175TypeGateFrame[7] >= (float)GetTotalFrameNum5(167, 0))
        {
            mMYINFO->mCheckZone175TypeGateEffect1[7] = 0;
            mMYINFO->mZone175TypeGateFrame[7] = float(GetTotalFrameNum5(167, 0) - 1);
        }
    }
    if (mMYINFO->mCheckZone175TypeGateEffect2[7])
    {
        mMYINFO->mZone175TypeGateFrame[7] = mMYINFO->mZone175TypeGateFrame[7] - dTime * 30.0f;
        if (mMYINFO->mZone175TypeGateFrame[7] < 0.0f)
        {
            mMYINFO->mCheckZone175TypeGateEffect2[7] = 0;
            mMYINFO->mZone175TypeGateFrame[7] = 0.0f;
            mGDATA->mZONE.ChangePresentMovingZone( 9);
            if (!mUTIL->CheckGeneralMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
                mPLAY->ReturnToBonSung(0);
        }
    }
    if (mMYINFO->mCheckZone175TypeGateEffect1[8])
    {
        mMYINFO->mZone175TypeGateFrame[8] = dTime * 30.0f + mMYINFO->mZone175TypeGateFrame[8];
        if (mMYINFO->mZone175TypeGateFrame[8] >= (float)GetTotalFrameNum5(167, 0))
        {
            mMYINFO->mCheckZone175TypeGateEffect1[8] = 0;
            mMYINFO->mZone175TypeGateFrame[8] = float(GetTotalFrameNum5(167, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 10);
        }
    }
    if (mMYINFO->mCheckZone175TypeGateEffect2[8])
    {
        mMYINFO->mZone175TypeGateFrame[8] = mMYINFO->mZone175TypeGateFrame[8] - dTime * 30.0f;
        if (mMYINFO->mZone175TypeGateFrame[8] < 0.0f)
        {
            mMYINFO->mCheckZone175TypeGateEffect2[8] = 0;
            mMYINFO->mZone175TypeGateFrame[8] = 0.0f;
        }
    }
    if (mMYINFO->mCheckZone175TypeGateEffect1[9])
    {
        mMYINFO->mZone175TypeGateFrame[9] = dTime * 30.0f + mMYINFO->mZone175TypeGateFrame[9];
        if (mMYINFO->mZone175TypeGateFrame[9] >= (float)GetTotalFrameNum5(168, 0))
        {
            mMYINFO->mCheckZone175TypeGateEffect1[9] = 0;
            mMYINFO->mZone175TypeGateFrame[9] = float(GetTotalFrameNum5(168, 0) - 1);
        }
    }
    if (mMYINFO->mCheckZone175TypeGateEffect2[9])
    {
        mMYINFO->mZone175TypeGateFrame[9] = mMYINFO->mZone175TypeGateFrame[9] - dTime * 30.0f;
        if (mMYINFO->mZone175TypeGateFrame[9] < 0.0f)
        {
            mMYINFO->mCheckZone175TypeGateEffect2[9] = 0;
            mMYINFO->mZone175TypeGateFrame[9] = 0.0f;
            mGDATA->mZONE.ChangePresentMovingZone( 11);
            if (!mUTIL->CheckGeneralMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
                mPLAY->ReturnToBonSung(0);
        }
    }
    if (mMYINFO->mCheckZone194BattleOpenGateEffect)
    {
        mMYINFO->mZone194BattleOpenGateEffectFrame = dTime * 30.0f + mMYINFO->mZone194BattleOpenGateEffectFrame;
        if (mMYINFO->mZone194BattleOpenGateEffectFrame >= (float)GetTotalFrameNum5(169, 0))
        {
            mMYINFO->mCheckZone194BattleOpenGateEffect = 0;
            mMYINFO->mZone194BattleOpenGateEffectFrame = float(GetTotalFrameNum5(169, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 2);
        }
    }
    if (mMYINFO->mCheckZone196Effect1)
    {
        mMYINFO->mZone196EffectFrame1 = dTime * 30.0f + mMYINFO->mZone196EffectFrame1;
        if (mMYINFO->mZone196EffectFrame1 >= (float)GetTotalFrameNum5(37, 0))
            mMYINFO->mCheckZone196Effect1 = 0;
    }
    if (mMYINFO->mCheckZone196Effect2)
    {
        mMYINFO->mZone196EffectFrame2 = dTime * 30.0f + mMYINFO->mZone196EffectFrame2;
        if (mMYINFO->mZone196EffectFrame2 >= (float)GetTotalFrameNum5(38, 0))
            mMYINFO->mCheckZone196Effect2 = 0;
    }
    if (mMYINFO->mCheck267TypeOpenGateEffect)
    {
        mMYINFO->m267TypeOpenGateEffectFrame = dTime * 30.0f + mMYINFO->m267TypeOpenGateEffectFrame;
        if (mMYINFO->m267TypeOpenGateEffectFrame >= (float)GetTotalFrameNum5(196, 0))
        {
            mMYINFO->mCheck267TypeOpenGateEffect = 0;
            mMYINFO->m267TypeOpenGateEffectFrame = float(GetTotalFrameNum5(196, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 2);
        }
    }
    if (mMYINFO->mCheckZone291Effect)
    {
        mMYINFO->mZone291EffectFrame = dTime * 30.0f + mMYINFO->mZone291EffectFrame;
        if (mMYINFO->mZone291EffectFrame >= (float)GetTotalFrameNum5(217, 0))
        {
            mMYINFO->mCheckZone291Effect = 0;
            mMYINFO->mZone291EffectFrame = float(GetTotalFrameNum5(217, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 2);
        }
    }
    if (mMYINFO->mCheckZone297TypeGateEffect1[0])
    {
        mMYINFO->mZone297TypeGateFrame1[0] = dTime * 30.0f + mMYINFO->mZone297TypeGateFrame1[0];
        if (mMYINFO->mZone297TypeGateFrame1[0] >= (float)GetTotalFrameNum5(223, 0))
        {
            mMYINFO->mCheckZone297TypeGateEffect1[0] = 0;
            mMYINFO->mZone297TypeGateFrame1[0] = float(GetTotalFrameNum5(223, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 2);
        }
    }
    if (mMYINFO->mCheckZone297TypeGateEffect1[1])
    {
        mMYINFO->mZone297TypeGateFrame1[1] = dTime * 30.0f + mMYINFO->mZone297TypeGateFrame1[1];
        if (mMYINFO->mZone297TypeGateFrame1[1] >= (float)GetTotalFrameNum5(223, 0))
        {
            mMYINFO->mCheckZone297TypeGateEffect1[1] = 0;
            mMYINFO->mZone297TypeGateFrame1[1] = float(GetTotalFrameNum5(223, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 2);
        }
    }
    if (mMYINFO->mCheckZone297TypeGateEffect1[2])
    {
        mMYINFO->mZone297TypeGateFrame1[2] = dTime * 30.0f + mMYINFO->mZone297TypeGateFrame1[2];
        if (mMYINFO->mZone297TypeGateFrame1[2] >= (float)GetTotalFrameNum5(223, 0))
        {
            mMYINFO->mCheckZone297TypeGateEffect1[2] = 0;
            mMYINFO->mZone297TypeGateFrame1[2] = float(GetTotalFrameNum5(223, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 2);
        }
    }
    if (mMYINFO->mCheckZone297TypeGateEffect1[3])
    {
        mMYINFO->mZone297TypeGateFrame1[3] = dTime * 30.0f + mMYINFO->mZone297TypeGateFrame1[3];
        if (mMYINFO->mZone297TypeGateFrame1[3] >= (float)GetTotalFrameNum5(223, 0))
        {
            mMYINFO->mCheckZone297TypeGateEffect1[3] = 0;
            mMYINFO->mZone297TypeGateFrame1[3] = float(GetTotalFrameNum5(223, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 2);
        }
    }
    if (mMYINFO->mCheckZone297TypeGateEffect2[0])
    {
        mMYINFO->mZone297TypeGateFrame2[0] = dTime * 30.0f + mMYINFO->mZone297TypeGateFrame2[0];
        if (mMYINFO->mZone297TypeGateFrame2[0] >= (float)GetTotalFrameNum5(223, 0))
        {
            mMYINFO->mCheckZone297TypeGateEffect2[0] = 0;
            mMYINFO->mZone297TypeGateFrame2[0] = float(GetTotalFrameNum5(223, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 3);
        }
    }
    if (mMYINFO->mCheckZone297TypeGateEffect2[1])
    {
        mMYINFO->mZone297TypeGateFrame2[1] = dTime * 30.0f + mMYINFO->mZone297TypeGateFrame2[1];
        if (mMYINFO->mZone297TypeGateFrame2[1] >= (float)GetTotalFrameNum5(223, 0))
        {
            mMYINFO->mCheckZone297TypeGateEffect2[1] = 0;
            mMYINFO->mZone297TypeGateFrame2[1] = float(GetTotalFrameNum5(223, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 3);
        }
    }
    if (mMYINFO->mCheckZone297TypeGateEffect2[2])
    {
        mMYINFO->mZone297TypeGateFrame2[2] = dTime * 30.0f + mMYINFO->mZone297TypeGateFrame2[2];
        if (mMYINFO->mZone297TypeGateFrame2[2] >= (float)GetTotalFrameNum5(223, 0))
        {
            mMYINFO->mCheckZone297TypeGateEffect2[2] = 0;
            mMYINFO->mZone297TypeGateFrame2[2] = float(GetTotalFrameNum5(223, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 3);
        }
    }
    if (mMYINFO->mCheckZone297TypeGateEffect2[3])
    {
        mMYINFO->mZone297TypeGateFrame2[3] = dTime * 30.0f + mMYINFO->mZone297TypeGateFrame2[3];
        if (mMYINFO->mZone297TypeGateFrame2[3] >= (float)GetTotalFrameNum5(223, 0))
        {
            mMYINFO->mCheckZone297TypeGateEffect2[3] = 0;
            mMYINFO->mZone297TypeGateFrame2[3] = float(GetTotalFrameNum5(223, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 3);
        }
    }
    if (mMYINFO->mCheckZone88TypeGateEffect[mMYINFO->mUseAvatar.aTribe])
    {
        mMYINFO->mZone88TypeGateFrame[mMYINFO->mUseAvatar.aTribe] = dTime * 30.0f + mMYINFO->mZone88TypeGateFrame[mMYINFO->mUseAvatar.aTribe];
        if (mMYINFO->mZone88TypeGateFrame[mMYINFO->mUseAvatar.aTribe] >= (float)GetTotalFrameNum5(225, 0))
        {
            mMYINFO->mCheckZone88TypeGateEffect[mMYINFO->mUseAvatar.aTribe] = 0;
            mMYINFO->mZone88TypeGateFrame[mMYINFO->mUseAvatar.aTribe] = float(GetTotalFrameNum5(225, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( mMYINFO->mUseAvatar.aTribe + 1);
        }
    }
    if (mMYINFO->mZone88TypeCenterEffect[0])
    {
        mMYINFO->mZone88TypeCenterFrame[0] = dTime * 30.0f + mMYINFO->mZone88TypeCenterFrame[0];
        if (mMYINFO->mZone88TypeCenterFrame[0] >= (float)GetTotalFrameNum5(146, 0))
        {
            mMYINFO->mZone88TypeCenterEffect[0] = 0;
            mMYINFO->mZone88TypeCenterFrame[0] = float(GetTotalFrameNum5(146, 0) - 1);
        }
    }
    if (mMYINFO->mZone88TypeCenterEffect[1])
    {
        mMYINFO->mZone88TypeCenterFrame[1] = dTime * 30.0f + mMYINFO->mZone88TypeCenterFrame[1];
        if (mMYINFO->mZone88TypeCenterFrame[1] >= (float)GetTotalFrameNum5(147, 0))
        {
            mMYINFO->mZone88TypeCenterEffect[1] = 0;
            mMYINFO->mZone88TypeCenterFrame[1] = float(GetTotalFrameNum5(147, 0) - 1);
        }
    }
    if (mMYINFO->mCheckFourGuildTypeGateEffect[0])
    {
        mMYINFO->mZoneFourGuildTypeGateFrame[0] = dTime * 30.0f + mMYINFO->mZoneFourGuildTypeGateFrame[0];
        if (mMYINFO->mZoneFourGuildTypeGateFrame[0] >= (float)GetTotalFrameNum5(227, 0))
        {
            mMYINFO->mCheckFourGuildTypeGateEffect[0] = 0;
            mMYINFO->mZoneFourGuildTypeGateFrame[0] = float(GetTotalFrameNum5(227, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 2);
        }
    }
    if (mMYINFO->mCheckFourGuildTypeGateEffect[1])
    {
        mMYINFO->mZoneFourGuildTypeGateFrame[1] = dTime * 30.0f + mMYINFO->mZoneFourGuildTypeGateFrame[1];
        if (mMYINFO->mZoneFourGuildTypeGateFrame[1] >= (float)GetTotalFrameNum5(227, 0))
        {
            mMYINFO->mCheckFourGuildTypeGateEffect[1] = 0;
            mMYINFO->mZoneFourGuildTypeGateFrame[1] = float(GetTotalFrameNum5(227, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 3);
        }
    }
    if (mMYINFO->mCheckFourGuildTypeGateEffect[2])
    {
        mMYINFO->mZoneFourGuildTypeGateFrame[2] = dTime * 30.0f + mMYINFO->mZoneFourGuildTypeGateFrame[2];
        if (mMYINFO->mZoneFourGuildTypeGateFrame[2] >= (float)GetTotalFrameNum5(227, 0))
        {
            mMYINFO->mCheckFourGuildTypeGateEffect[2] = 0;
            mMYINFO->mZoneFourGuildTypeGateFrame[2] = float(GetTotalFrameNum5(227, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 4);
        }
    }
    if (mMYINFO->mCheckFourGuildTypeGateEffect[3])
    {
        mMYINFO->mZoneFourGuildTypeGateFrame[3] = dTime * 30.0f + mMYINFO->mZoneFourGuildTypeGateFrame[3];
        if (mMYINFO->mZoneFourGuildTypeGateFrame[3] >= (float)GetTotalFrameNum5(227, 0))
        {
            mMYINFO->mCheckFourGuildTypeGateEffect[3] = 0;
            mMYINFO->mZoneFourGuildTypeGateFrame[3] = float(GetTotalFrameNum5(227, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 5);
        }
    }
    if (mMYINFO->mCheckZone200TypeGateEffect1[0])
    {
        mMYINFO->mZone200TypeGateFrame1[0] = dTime * 30.0f + mMYINFO->mZone200TypeGateFrame1[0];
        if (mMYINFO->mZone200TypeGateFrame1[0] >= (float)GetTotalFrameNum5(223, 0))
        {
            mMYINFO->mCheckZone200TypeGateEffect1[0] = 0;
            mMYINFO->mZone200TypeGateFrame1[0] = float(GetTotalFrameNum5(223, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 2);
        }
    }
    if (mMYINFO->mCheckZone200TypeGateEffect1[1])
    {
        mMYINFO->mZone200TypeGateFrame1[1] = dTime * 30.0f + mMYINFO->mZone200TypeGateFrame1[1];
        if (mMYINFO->mZone200TypeGateFrame1[1] >= (float)GetTotalFrameNum5(223, 0))
        {
            mMYINFO->mCheckZone200TypeGateEffect1[1] = 0;
            mMYINFO->mZone200TypeGateFrame1[1] = float(GetTotalFrameNum5(223, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 2);
        }
    }
    if (mMYINFO->mCheckZone200TypeGateEffect1[2])
    {
        mMYINFO->mZone200TypeGateFrame1[2] = dTime * 30.0f + mMYINFO->mZone200TypeGateFrame1[2];
        if (mMYINFO->mZone200TypeGateFrame1[2] >= (float)GetTotalFrameNum5(223, 0))
        {
            mMYINFO->mCheckZone200TypeGateEffect1[2] = 0;
            mMYINFO->mZone200TypeGateFrame1[2] = float(GetTotalFrameNum5(223, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 2);
        }
    }
    if (mMYINFO->mCheckZone200TypeGateEffect1[3])
    {
        mMYINFO->mZone200TypeGateFrame1[3] = dTime * 30.0f + mMYINFO->mZone200TypeGateFrame1[3];
        if (mMYINFO->mZone200TypeGateFrame1[3] >= (float)GetTotalFrameNum5(223, 0))
        {
            mMYINFO->mCheckZone200TypeGateEffect1[3] = 0;
            mMYINFO->mZone200TypeGateFrame1[3] = float(GetTotalFrameNum5(223, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 2);
        }
    }
    if (mMYINFO->mCheckZone200TypeGateEffect2[0])
    {
        mMYINFO->mZone200TypeGateFrame2[0] = dTime * 30.0f + mMYINFO->mZone200TypeGateFrame2[0];
        if (mMYINFO->mZone200TypeGateFrame2[0] >= (float)GetTotalFrameNum5(223, 0))
        {
            mMYINFO->mCheckZone200TypeGateEffect2[0] = 0;
            mMYINFO->mZone200TypeGateFrame2[0] = float(GetTotalFrameNum5(223, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 3);
        }
    }
    if (mMYINFO->mCheckZone200TypeGateEffect2[1])
    {
        mMYINFO->mZone200TypeGateFrame2[1] = dTime * 30.0f + mMYINFO->mZone200TypeGateFrame2[1];
        if (mMYINFO->mZone200TypeGateFrame2[1] >= (float)GetTotalFrameNum5(223, 0))
        {
            mMYINFO->mCheckZone200TypeGateEffect2[1] = 0;
            mMYINFO->mZone200TypeGateFrame2[1] = float(GetTotalFrameNum5(223, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 3);
        }
    }
    if (mMYINFO->mCheckZone200TypeGateEffect2[2])
    {
        mMYINFO->mZone200TypeGateFrame2[2] = dTime * 30.0f + mMYINFO->mZone200TypeGateFrame2[2];
        if (mMYINFO->mZone200TypeGateFrame2[2] >= (float)GetTotalFrameNum5(223, 0))
        {
            mMYINFO->mCheckZone200TypeGateEffect2[2] = 0;
            mMYINFO->mZone200TypeGateFrame2[2] = float(GetTotalFrameNum5(223, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 3);
        }
    }
    if (mMYINFO->mCheckZone200TypeGateEffect2[3])
    {
        mMYINFO->mZone200TypeGateFrame2[3] = dTime * 30.0f + mMYINFO->mZone200TypeGateFrame2[3];
        if (mMYINFO->mZone200TypeGateFrame2[3] >= (float)GetTotalFrameNum5(223, 0))
        {
            mMYINFO->mCheckZone200TypeGateEffect2[3] = 0;
            mMYINFO->mZone200TypeGateFrame2[3] = float(GetTotalFrameNum5(223, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 3);
        }
    }
    if (mMYINFO->mCheckZone5TypeGateEffect1[0])
    {
        mMYINFO->mZone5TypeGateFrame[0] = dTime * 30.0f + mMYINFO->mZone5TypeGateFrame[0];
        if (mMYINFO->mZone5TypeGateFrame[0] >= (float)GetTotalFrameNum5(163, 0))
        {
            mMYINFO->mCheckZone5TypeGateEffect1[0] = 0;
            mMYINFO->mZone5TypeGateFrame[0] = float(GetTotalFrameNum5(163, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 2);
        }
    }
    if (mMYINFO->mCheckZone5TypeGateEffect2[0])
    {
        mMYINFO->mZone5TypeGateFrame[0] = mMYINFO->mZone5TypeGateFrame[0] - dTime * 30.0f;
        if (mMYINFO->mZone5TypeGateFrame[0] < 0.0f)
        {
            mMYINFO->mCheckZone5TypeGateEffect2[0] = 0;
            mMYINFO->mZone5TypeGateFrame[0] = 0.0f;
        }
    }
    if (mMYINFO->mCheckZone5TypeGateEffect1[1])
    {
        mMYINFO->mZone5TypeGateFrame[1] = dTime * 30.0f + mMYINFO->mZone5TypeGateFrame[1];
        if (mMYINFO->mZone5TypeGateFrame[1] >= (float)GetTotalFrameNum5(164, 0))
        {
            mMYINFO->mCheckZone5TypeGateEffect1[1] = 0;
            mMYINFO->mZone5TypeGateFrame[1] = float(GetTotalFrameNum5(164, 0) - 1);
        }
    }
    if (mMYINFO->mCheckZone5TypeGateEffect2[1])
    {
        mMYINFO->mZone5TypeGateFrame[1] = mMYINFO->mZone5TypeGateFrame[1] - dTime * 30.0f;
        if (mMYINFO->mZone5TypeGateFrame[1] < 0.0f)
        {
            mMYINFO->mCheckZone5TypeGateEffect2[1] = 0;
            mMYINFO->mZone5TypeGateFrame[1] = 0.0f;
            mGDATA->mZONE.ChangePresentMovingZone( 3);
            if (!mUTIL->CheckGeneralMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
                mPLAY->ReturnToBonSung(0);
        }
    }
    if (mMYINFO->mCheckZone5TypeGateEffect1[2])
    {
        mMYINFO->mZone5TypeGateFrame[2] = dTime * 30.0f + mMYINFO->mZone5TypeGateFrame[2];
        if (mMYINFO->mZone5TypeGateFrame[2] >= (float)GetTotalFrameNum5(164, 0))
        {
            mMYINFO->mCheckZone5TypeGateEffect1[2] = 0;
            mMYINFO->mZone5TypeGateFrame[2] = float(GetTotalFrameNum5(164, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 4);
        }
    }
    if (mMYINFO->mCheckZone5TypeGateEffect2[2])
    {
        mMYINFO->mZone5TypeGateFrame[2] = mMYINFO->mZone5TypeGateFrame[2] - dTime * 30.0f;
        if (mMYINFO->mZone5TypeGateFrame[2] < 0.0f)
        {
            mMYINFO->mCheckZone5TypeGateEffect2[2] = 0;
            mMYINFO->mZone5TypeGateFrame[2] = 0.0f;
        }
    }
    if (mMYINFO->mCheckZone5TypeGateEffect1[3])
    {
        mMYINFO->mZone5TypeGateFrame[3] = dTime * 30.0f + mMYINFO->mZone5TypeGateFrame[3];
        if (mMYINFO->mZone5TypeGateFrame[3] >= (float)GetTotalFrameNum5(165, 0))
        {
            mMYINFO->mCheckZone5TypeGateEffect1[3] = 0;
            mMYINFO->mZone5TypeGateFrame[3] = float(GetTotalFrameNum5(165, 0) - 1);
        }
    }
    if (mMYINFO->mCheckZone5TypeGateEffect2[3])
    {
        mMYINFO->mZone5TypeGateFrame[3] = mMYINFO->mZone5TypeGateFrame[3] - dTime * 30.0f;
        if (mMYINFO->mZone5TypeGateFrame[3] < 0.0f)
        {
            mMYINFO->mCheckZone5TypeGateEffect2[3] = 0;
            mMYINFO->mZone5TypeGateFrame[3] = 0.0f;
            mGDATA->mZONE.ChangePresentMovingZone( 5);
            if (!mUTIL->CheckGeneralMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
                mPLAY->ReturnToBonSung(0);
        }
    }
    if (mMYINFO->mCheckZone5TypeGateEffect1[4])
    {
        mMYINFO->mZone5TypeGateFrame[4] = dTime * 30.0f + mMYINFO->mZone5TypeGateFrame[4];
        if (mMYINFO->mZone5TypeGateFrame[4] >= (float)GetTotalFrameNum5(165, 0))
        {
            mMYINFO->mCheckZone5TypeGateEffect1[4] = 0;
            mMYINFO->mZone5TypeGateFrame[4] = float(GetTotalFrameNum5(165, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 6);
        }
    }
    if (mMYINFO->mCheckZone5TypeGateEffect2[4])
    {
        mMYINFO->mZone5TypeGateFrame[4] = mMYINFO->mZone5TypeGateFrame[4] - dTime * 30.0f;
        if (mMYINFO->mZone5TypeGateFrame[4] < 0.0f)
        {
            mMYINFO->mCheckZone5TypeGateEffect2[4] = 0;
            mMYINFO->mZone5TypeGateFrame[4] = 0.0f;
        }
    }
    if (mMYINFO->mCheckZone5TypeGateEffect1[5])
    {
        mMYINFO->mZone5TypeGateFrame[5] = dTime * 30.0f + mMYINFO->mZone5TypeGateFrame[5];
        if (mMYINFO->mZone5TypeGateFrame[5] >= (float)GetTotalFrameNum5(166, 0))
        {
            mMYINFO->mCheckZone5TypeGateEffect1[5] = 0;
            mMYINFO->mZone5TypeGateFrame[5] = float(GetTotalFrameNum5(166, 0) - 1);
        }
    }
    if (mMYINFO->mCheckZone5TypeGateEffect2[5])
    {
        mMYINFO->mZone5TypeGateFrame[5] = mMYINFO->mZone5TypeGateFrame[5] - dTime * 30.0f;
        if (mMYINFO->mZone5TypeGateFrame[5] < 0.0f)
        {
            mMYINFO->mCheckZone5TypeGateEffect2[5] = 0;
            mMYINFO->mZone5TypeGateFrame[5] = 0.0f;
            mGDATA->mZONE.ChangePresentMovingZone( 7);
            if (!mUTIL->CheckGeneralMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
                mPLAY->ReturnToBonSung(0);
        }
    }
    if (mMYINFO->mCheckZone5TypeGateEffect1[6])
    {
        mMYINFO->mZone5TypeGateFrame[6] = dTime * 30.0f + mMYINFO->mZone5TypeGateFrame[6];
        if (mMYINFO->mZone5TypeGateFrame[6] >= (float)GetTotalFrameNum5(166, 0))
        {
            mMYINFO->mCheckZone5TypeGateEffect1[6] = 0;
            mMYINFO->mZone5TypeGateFrame[6] = float(GetTotalFrameNum5(166, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 8);
        }
    }
    if (mMYINFO->mCheckZone5TypeGateEffect2[6])
    {
        mMYINFO->mZone5TypeGateFrame[6] = mMYINFO->mZone5TypeGateFrame[6] - dTime * 30.0f;
        if (mMYINFO->mZone5TypeGateFrame[6] < 0.0f)
        {
            mMYINFO->mCheckZone5TypeGateEffect2[6] = 0;
            mMYINFO->mZone5TypeGateFrame[6] = 0.0f;
        }
    }
    if (mMYINFO->mCheckZone5TypeGateEffect1[7])
    {
        mMYINFO->mZone5TypeGateFrame[7] = dTime * 30.0f + mMYINFO->mZone5TypeGateFrame[7];
        if (mMYINFO->mZone5TypeGateFrame[7] >= (float)GetTotalFrameNum5(167, 0))
        {
            mMYINFO->mCheckZone5TypeGateEffect1[7] = 0;
            mMYINFO->mZone5TypeGateFrame[7] = float(GetTotalFrameNum5(167, 0) - 1);
        }
    }
    if (mMYINFO->mCheckZone5TypeGateEffect2[7])
    {
        mMYINFO->mZone5TypeGateFrame[7] = mMYINFO->mZone5TypeGateFrame[7] - dTime * 30.0f;
        if (mMYINFO->mZone5TypeGateFrame[7] < 0.0f)
        {
            mMYINFO->mCheckZone5TypeGateEffect2[7] = 0;
            mMYINFO->mZone5TypeGateFrame[7] = 0.0f;
            mGDATA->mZONE.ChangePresentMovingZone( 9);
            if (!mUTIL->CheckGeneralMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
                mPLAY->ReturnToBonSung(0);
        }
    }
    if (mMYINFO->mCheckZone5TypeGateEffect1[8])
    {
        mMYINFO->mZone5TypeGateFrame[8] = dTime * 30.0f + mMYINFO->mZone5TypeGateFrame[8];
        if (mMYINFO->mZone5TypeGateFrame[8] >= (float)GetTotalFrameNum5(167, 0))
        {
            mMYINFO->mCheckZone5TypeGateEffect1[8] = 0;
            mMYINFO->mZone5TypeGateFrame[8] = float(GetTotalFrameNum5(167, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 10);
        }
    }
    if (mMYINFO->mCheckZone5TypeGateEffect2[8])
    {
        mMYINFO->mZone5TypeGateFrame[8] = mMYINFO->mZone5TypeGateFrame[8] - dTime * 30.0f;
        if (mMYINFO->mZone5TypeGateFrame[8] < 0.0f)
        {
            mMYINFO->mCheckZone5TypeGateEffect2[8] = 0;
            mMYINFO->mZone5TypeGateFrame[8] = 0.0f;
        }
    }
    if (mMYINFO->mCheckZone5TypeGateEffect1[9])
    {
        mMYINFO->mZone5TypeGateFrame[9] = dTime * 30.0f + mMYINFO->mZone5TypeGateFrame[9];
        if (mMYINFO->mZone5TypeGateFrame[9] >= (float)GetTotalFrameNum5(168, 0))
        {
            mMYINFO->mCheckZone5TypeGateEffect1[9] = 0;
            mMYINFO->mZone5TypeGateFrame[9] = float(GetTotalFrameNum5(168, 0) - 1);
        }
    }
    if (mMYINFO->mCheckZone5TypeGateEffect2[9])
    {
        mMYINFO->mZone5TypeGateFrame[9] = mMYINFO->mZone5TypeGateFrame[9] - dTime * 30.0f;
        if (mMYINFO->mZone5TypeGateFrame[9] < 0.0f)
        {
            mMYINFO->mCheckZone5TypeGateEffect2[9] = 0;
            mMYINFO->mZone5TypeGateFrame[9] = 0.0f;
            mGDATA->mZONE.ChangePresentMovingZone( 11);
            if (!mUTIL->CheckGeneralMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
                mPLAY->ReturnToBonSung(0);
        }
    }
    if (mMYINFO->mCheckZone54TypeGateEffect[0])
    {
        mMYINFO->mZone54TypeGateFrame[0] = dTime * 30.0f + mMYINFO->mZone54TypeGateFrame[0];
        if (mMYINFO->mZone54TypeGateFrame[0] >= (float)GetTotalFrameNum5(234, 0))
        {
            mMYINFO->mCheckZone54TypeGateEffect[0] = 0;
            mMYINFO->mZone54TypeGateFrame[0] = float(GetTotalFrameNum5(234, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 2);
        }
    }
    if (mMYINFO->mCheckZone54TypeGateEffect[1])
    {
        mMYINFO->mZone54TypeGateFrame[1] = dTime * 30.0f + mMYINFO->mZone54TypeGateFrame[1];
        if (mMYINFO->mZone54TypeGateFrame[1] >= (float)GetTotalFrameNum5(234, 0))
        {
            mMYINFO->mCheckZone54TypeGateEffect[1] = 0;
            mMYINFO->mZone54TypeGateFrame[1] = float(GetTotalFrameNum5(234, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 2);
        }
    }
    if (mMYINFO->mCheckZone54TypeGateEffect[2])
    {
        mMYINFO->mZone54TypeGateFrame[2] = dTime * 30.0f + mMYINFO->mZone54TypeGateFrame[2];
        if (mMYINFO->mZone54TypeGateFrame[2] >= (float)GetTotalFrameNum5(234, 0))
        {
            mMYINFO->mCheckZone54TypeGateEffect[2] = 0;
            mMYINFO->mZone54TypeGateFrame[2] = float(GetTotalFrameNum5(234, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 2);
        }
    }
    if (mMYINFO->mCheckZone54TypeGateEffect[3])
    {
        mMYINFO->mZone54TypeGateFrame[3] = dTime * 30.0f + mMYINFO->mZone54TypeGateFrame[3];
        if (mMYINFO->mZone54TypeGateFrame[3] >= (float)GetTotalFrameNum5(234, 0))
        {
            mMYINFO->mCheckZone54TypeGateEffect[3] = 0;
            mMYINFO->mZone54TypeGateFrame[3] = float(GetTotalFrameNum5(234, 0) - 1);
            mGDATA->mZONE.ChangePresentMovingZone( 2);
        }
    }
    if (mMYINFO->mCheckLevelBattle319TypeOpenEffect)
    {
        if (!(mTicks % (6 * mApp->hFrameStage)))
            ++mMYINFO->mLevelBattle319TypeOpenEffectImageIndex;
        if (mMYINFO->mLevelBattle319TypeOpenEffectImageIndex > 14)
            mMYINFO->mCheckLevelBattle319TypeOpenEffect = 0;
    }
    if (mMYINFO->mPresentZoneNumber == 196 && mPLAY->mWorldInfo.mTribeSymbolBattle == 1)
        mPLAY->ReturnToBonSung(0);
}

void MAIN::Draw6ForZone( int tDrawSort, float dTime )
{
    float pFrame;
    float tZoneCoord[4] = {0};
    int i;
    int guardArr[4] = {0};
    int tFrameNum;
    float tAngle[3] = {0};
    int mobjID[4] = {0};
    float guardCoord[4][3] = { {0}  };
    float guardCoord2[4][3] = { {0} };

    const int coordSize = ARRAYSIZE(guardArr);

    pFrame = 0.0f;
    mZONEMOVEINFO->DrawZonePortal(tDrawSort);
    for ( i = 0; i < coordSize; i++ )
    {
        guardArr[i] = 0;
        guardCoord[i][0] = 0.0f;
        guardCoord[i][1] = 0.0f;
        guardCoord[i][2] = 0.0f;
        guardCoord2[i][0] = 0.0f;
        guardCoord2[i][1] = 0.0f;
        guardCoord2[i][2] = 0.0f;
        switch ( i )
        {
            case 0:
                mobjID[0] = 40;
                break;
            case 1:
                mobjID[1] = 41;
                break;
            case 2:
                mobjID[2] = 42;
                break;
            case 3:
                mobjID[3] = 148;
                break;
        }
    }
    switch ( mMYINFO->mPresentZoneNumber )
    {
        case 2:
            if ( mPLAY->mWorldInfo.mTribeGuardState[0][3] == 1 )
            {
                guardArr[0] = 1;
                mZONEMOVEINFO->ReturnGuardStoneEffectCoord(0, mMYINFO->mPresentZoneNumber, guardCoord[0]);
            }
            break;
        case 3:
            if ( mPLAY->mWorldInfo.mTribeGuardState[0][2] == 1 )
            {
                guardArr[0] = 1;
                mZONEMOVEINFO->ReturnGuardStoneEffectCoord(0, mMYINFO->mPresentZoneNumber, guardCoord[0]);
            }
            break;
        case 4:
            if ( mPLAY->mWorldInfo.mTribeGuardState[0][1] == 1 )
            {
                guardArr[0] = 1;
                mZONEMOVEINFO->ReturnGuardStoneEffectCoord(0, mMYINFO->mPresentZoneNumber, guardCoord[0]);
            }
            break;
        case 7:
            if ( mPLAY->mWorldInfo.mTribeGuardState[1][3] == 1 )
            {
                guardArr[1] = 1;
                mZONEMOVEINFO->ReturnGuardStoneEffectCoord(1, mMYINFO->mPresentZoneNumber, guardCoord[1]);
            }
            break;
        case 8:
            if ( mPLAY->mWorldInfo.mTribeGuardState[1][2] == 1 )
            {
                guardArr[1] = 1;
                mZONEMOVEINFO->ReturnGuardStoneEffectCoord(1, mMYINFO->mPresentZoneNumber, guardCoord[1]);
            }
            break;
        case 9:
            if ( mPLAY->mWorldInfo.mTribeGuardState[1][1] == 1 )
            {
                guardArr[1] = 1;
                mZONEMOVEINFO->ReturnGuardStoneEffectCoord(1, mMYINFO->mPresentZoneNumber, guardCoord[1]);
            }
            break;
        case 12:
            if ( mPLAY->mWorldInfo.mTribeGuardState[2][3] == 1 )
            {
                guardArr[2] = 1;
                mZONEMOVEINFO->ReturnGuardStoneEffectCoord(2, mMYINFO->mPresentZoneNumber, guardCoord[2]);
            }
            break;
        case 13:
            if ( mPLAY->mWorldInfo.mTribeGuardState[2][2] == 1 )
            {
                guardArr[2] = 1;
                mZONEMOVEINFO->ReturnGuardStoneEffectCoord(2, mMYINFO->mPresentZoneNumber, guardCoord[2]);
            }
            break;
        case 14:
            if ( mPLAY->mWorldInfo.mTribeGuardState[2][1] == 1 )
            {
                guardArr[2] = 1;
                mZONEMOVEINFO->ReturnGuardStoneEffectCoord(2, mMYINFO->mPresentZoneNumber, guardCoord[2]);
            }
            break;
        case 38:
            if ( mPLAY->mWorldInfo.mTribeGuardState[0][0] == 1 )
            {
                guardArr[0] = 1;
                mZONEMOVEINFO->ReturnGuardStoneEffectCoord(0, mMYINFO->mPresentZoneNumber, guardCoord[0]);
            }
            if ( mPLAY->mWorldInfo.mTribeGuardState[1][0] == 1 )
            {
                guardArr[1] = 1;
                mZONEMOVEINFO->ReturnGuardStoneEffectCoord(1, mMYINFO->mPresentZoneNumber, guardCoord[1]);
            }
            if ( mPLAY->mWorldInfo.mTribeGuardState[2][0] == 1 )
            {
                guardArr[2] = 1;
                mZONEMOVEINFO->ReturnGuardStoneEffectCoord(2, mMYINFO->mPresentZoneNumber, guardCoord[2]);
            }
            if ( mPLAY->mWorldInfo.mTribeGuardState[3][0] == 1 )
            {
                guardArr[3] = 1;
                mZONEMOVEINFO->ReturnGuardStoneEffectCoord(3, mMYINFO->mPresentZoneNumber, guardCoord[3]);
            }
            break;
        case 141:
            if ( mPLAY->mWorldInfo.mTribeGuardState[3][3] == 1 )
            {
                guardArr[3] = 1;
                mZONEMOVEINFO->ReturnGuardStoneEffectCoord(3, mMYINFO->mPresentZoneNumber, guardCoord[3]);
            }
            break;
        case 142:
            if ( mPLAY->mWorldInfo.mTribeGuardState[3][2] == 1 )
            {
                guardArr[3] = 1;
                mZONEMOVEINFO->ReturnGuardStoneEffectCoord(3, mMYINFO->mPresentZoneNumber, guardCoord[3]);
            }
            break;
        case 143:
            if ( mPLAY->mWorldInfo.mTribeGuardState[3][1] == 1 )
            {
                guardArr[3] = 1;
                mZONEMOVEINFO->ReturnGuardStoneEffectCoord(3, mMYINFO->mPresentZoneNumber, guardCoord[3]);
            }
            break;
    }
    for ( i = 0; i < coordSize; i++ )
    {
        if ( guardArr[i] )
        {
            tFrameNum = GetTotalFrameNum5(mobjID[i], 0);
            if ( tFrameNum >= 1 )
            {
                pFrame = my.GetNewFrame(tFrameNum);
                DisplayMObject5( mobjID[i], tDrawSort, pFrame, guardCoord[i], guardCoord2[i], 0 );
            }
        }
    }
    if ( mZONEMAININFO->CheckLevelBattleZoneNumber2() )
    {
        switch (mMYINFO->mPresentZoneNumber)
        {
        case 49:
        case 51:
        case 53:
        case 146:
        case 147:
        case 148:
        case 149:
        case 150:
        case 151:
        case 152:
        case 153:
            mobjID[0] = 127;
            break;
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
        case 120:
        case 121:
        case 122:
        case 295:
        case 296:
            mobjID[0] = 128;
            break;
        case 319:
        case 320:
        case 321:
        case 322:
        case 323:
            mobjID[0] = 241;
            break;
        }
        mZONEMOVEINFO->ReturnLevelBattleGateCoord(0, mMYINFO->mPresentZoneNumber, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( mobjID[0], tDrawSort, mMYINFO->mLevelBattleOpenGateEffectFrame, tZoneCoord, tAngle, 0 );
        mZONEMOVEINFO->ReturnLevelBattleGateCoord(1, mMYINFO->mPresentZoneNumber, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( mobjID[0], tDrawSort, mMYINFO->mLevelBattleOpenGateEffectFrame, tZoneCoord, tAngle, 0 );
        mZONEMOVEINFO->ReturnLevelBattleGateCoord(2, mMYINFO->mPresentZoneNumber, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( mobjID[0], tDrawSort, mMYINFO->mLevelBattleOpenGateEffectFrame, tZoneCoord, tAngle, 0 );
        switch ( mMYINFO->mPresentZoneNumber )
        {
            case 120:
            case 121:
            case 122:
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
            case 319:
            case 320:
            case 321:
            case 322:
            case 323:
                mZONEMOVEINFO->ReturnLevelBattleGateCoord(3, mMYINFO->mPresentZoneNumber, tZoneCoord);
                tAngle[0] = 0.0f;
                tAngle[1] = tZoneCoord[3];
                tAngle[2] = 0.0f;
                DisplayMObject5( mobjID[0], tDrawSort, mMYINFO->mLevelBattleOpenGateEffectFrame, tZoneCoord, tAngle, 0 );
                break;
        }
    }
    switch ( mMYINFO->mPresentZoneNumber )
    {
        case 53:
        case 148:
        case 151:
        case 152:
        case 153:
            tFrameNum = GetTotalFrameNum5(150, 0);
            if ( tFrameNum > 0 )
                pFrame = my.GetNewFrame(tFrameNum);
            tZoneCoord[0] = 0.0f;
            tZoneCoord[1] = 0.0f;
            tZoneCoord[2] = 400.0f;
            tAngle[0] = 0.0f;
            tAngle[1] = 0.0f;
            tAngle[2] = 0.0f;
            DisplayMObject5( 150, tDrawSort, pFrame, tZoneCoord, tAngle, 0);
            break;
        case 54:
            tFrameNum = GetTotalFrameNum5(151, 0);
            if ( tFrameNum > 0 )
                pFrame = my.GetNewFrame(tFrameNum);
            tZoneCoord[0] = 1.0f;
            tZoneCoord[1] = 55.0f;
            tZoneCoord[2] = 0.0f;
            tAngle[0] = 0.0f;
            tAngle[1] = 0.0f;
            tAngle[2] = 0.0f;
            DisplayMObject5( 151, tDrawSort, pFrame, tZoneCoord, tAngle, 0);
            break;
        case 156:
        case 159:
        case 162:
        case 163:
        case 164:
            tFrameNum = GetTotalFrameNum5(151, 0);
            if ( tFrameNum > 0 )
                pFrame = my.GetNewFrame(tFrameNum);
            tZoneCoord[0] = 60.0f;
            tZoneCoord[1] = 106.0f;
            tZoneCoord[2] = 4190.0f;
            tAngle[0] = 0.0f;
            tAngle[1] = 0.0f;
            tAngle[2] = 0.0f;
            DisplayMObject5( 151, tDrawSort, pFrame, tZoneCoord, tAngle, 0);
            break;
    }
    if ( mMYINFO->mCheckLevelBattle53TypeEffect1 )
    {
        if ( mMYINFO->mPresentZoneNumber >= 154 )
        {
            mobjID[0] = 142;
            tZoneCoord[0] = 60.0f;
            tZoneCoord[1] = 106.0f;
            tZoneCoord[2] = 4190.0f;
        }
        else
        {
            mobjID[0] = 140;
            tZoneCoord[0] = 0.0f;
            tZoneCoord[1] = 0.0f;
            tZoneCoord[2] = 400.0f;
        }
        tAngle[0] = 0.0f;
        tAngle[1] = 0.0f;
        tAngle[2] = 0.0f;
        DisplayMObject5( mobjID[0], tDrawSort, mMYINFO->mLevelBattle53TypeEffectFrame1, tZoneCoord, tAngle, 0 );
    }
    if ( mMYINFO->mCheckLevelBattle53TypeEffect2 )
    {
        if ( mMYINFO->mPresentZoneNumber >= 154 )
        {
            mobjID[0] = 143;
            tZoneCoord[0] = 60.0f;
            tZoneCoord[1] = 106.0f;
            tZoneCoord[2] = 4190.0f;
        }
        else
        {
            mobjID[0] = 141;
            tZoneCoord[0] = 0.0f;
            tZoneCoord[1] = 0.0f;
            tZoneCoord[2] = 400.0f;
        }
        tAngle[0] = 0.0f;
        tAngle[1] = 0.0f;
        tAngle[2] = 0.0f;
        DisplayMObject5( mobjID[0], tDrawSort, mMYINFO->mLevelBattle53TypeEffectFrame2, tZoneCoord, tAngle, 0);
    }
    if ( mMYINFO->mPresentZoneNumber == 38 )
    {
        tFrameNum = GetTotalFrameNum5(39, 0);
        if ( tFrameNum > 0 )
            pFrame = my.GetNewFrame(tFrameNum);
        tZoneCoord[0] = -40.0f;
        tZoneCoord[1] = 200.0f;
        tZoneCoord[2] = 6379.0f;
        tAngle[0] = 0.0f;
        tAngle[1] = 0.0f;
        tAngle[2] = 0.0f;
        DisplayMObject5( 39, tDrawSort, pFrame, tZoneCoord, tAngle, 0);
    }
    if ( mMYINFO->mCheckZone038Effect1 )
    {
        tZoneCoord[0] = -40.0f;
        tZoneCoord[1] = 200.0f;
        tZoneCoord[2] = 6379.0f;
        tAngle[0] = 0.0f;
        tAngle[1] = 0.0f;
        tAngle[2] = 0.0f;
        DisplayMObject5( 37, tDrawSort, mMYINFO->mZone038EffectFrame1, tZoneCoord, tAngle, 0);
    }
    if ( mMYINFO->mCheckZone038Effect2 )
    {
        tZoneCoord[0] = -40.0f;
        tZoneCoord[1] = 200.0f;
        tZoneCoord[2] = 6379.0f;
        tAngle[0] = 0.0f;
        tAngle[1] = 0.0f;
        tAngle[2] = 0.0f;
        DisplayMObject5( 38, tDrawSort, mMYINFO->mZone038EffectFrame2, tZoneCoord, tAngle, 0);
    }
    if ( mMYINFO->mCheckZone037Effect1 )
    {
        tZoneCoord[0] = -4.0f;
        tZoneCoord[1] = 8.0f;
        tZoneCoord[2] = -272.0f;
        tAngle[0] = 0.0f;
        tAngle[1] = 0.0f;
        tAngle[2] = 0.0f;
        DisplayMObject5( 134, tDrawSort, mMYINFO->mZone037EffectFrame1, tZoneCoord, tAngle, 0);
    }
    if ( mMYINFO->mCheckZone037Effect2 )
    {
        tZoneCoord[0] = -4.0f;
        tZoneCoord[1] = 8.0f;
        tZoneCoord[2] = -272.0f;
        tAngle[0] = 0.0f;
        tAngle[1] = 0.0f;
        tAngle[2] = 0.0f;
        DisplayMObject5( 154, tDrawSort, mMYINFO->mZone037EffectFrame2, tZoneCoord, tAngle, 0);
    }
    if ( mMYINFO->mCheckZone291Effect )
    {
        tZoneCoord[0] = -6.0700002f;
        tZoneCoord[1] = 233.62f;
        tZoneCoord[2] = 3960.45f;
        tAngle[0] = 0.0f;
        tAngle[1] = 0.0f;
        tAngle[2] = 0.0f;
        DisplayMObject5( 217, tDrawSort, mMYINFO->mZone291EffectFrame, tZoneCoord, tAngle, 0);
    }
    else if ( mMYINFO->mPresentZoneNumber == 291 )
    {
        tZoneCoord[0] = -6.0700002f;
        tZoneCoord[1] = 233.62f;
        tZoneCoord[2] = 3960.45f;
        tAngle[0] = 0.0f;
        tAngle[1] = 0.0f;
        tAngle[2] = 0.0f;
        pFrame = 0.0f;
        if ( mPLAY->mWorldInfo.mGuildBattle )
        {
            tFrameNum = GetTotalFrameNum5(217, 0) - 1;
            if ( tFrameNum > 0 )
                pFrame = my.GetNewFrame(tFrameNum);
        }
        DisplayMObject5( 217, tDrawSort, pFrame, tZoneCoord, tAngle, 0);
    }
    if ( mZONEMAININFO->CheckZone175TypeZoneNumber2() )
    {
        mZONEMOVEINFO->ReturnMysteryDungeonGateCoord(1, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 163, tDrawSort, mMYINFO->mZone175TypeGateFrame[0], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnMysteryDungeonGateCoord(2, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 164, tDrawSort, mMYINFO->mZone175TypeGateFrame[1], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnMysteryDungeonGateCoord(3, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 164, tDrawSort, mMYINFO->mZone175TypeGateFrame[2], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnMysteryDungeonGateCoord(4, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 165, tDrawSort, mMYINFO->mZone175TypeGateFrame[3], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnMysteryDungeonGateCoord(5, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 165, tDrawSort, mMYINFO->mZone175TypeGateFrame[4], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnMysteryDungeonGateCoord(6, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 166, tDrawSort, mMYINFO->mZone175TypeGateFrame[5], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnMysteryDungeonGateCoord(7, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 166, tDrawSort, mMYINFO->mZone175TypeGateFrame[6], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnMysteryDungeonGateCoord(8, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 167, tDrawSort, mMYINFO->mZone175TypeGateFrame[7], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnMysteryDungeonGateCoord(9, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 167, tDrawSort, mMYINFO->mZone175TypeGateFrame[8], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnMysteryDungeonGateCoord(10, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 168, tDrawSort, mMYINFO->mZone175TypeGateFrame[9], tZoneCoord, tAngle, 0);
    }
    if ( mMYINFO->mPresentZoneNumber == 194 )
    {
        tZoneCoord[0] = 0.0f;
        tZoneCoord[1] = 62.0f;
        tZoneCoord[2] = 0.0f;
        tAngle[0] = 0.0f;
        tAngle[1] = 0.0f;
        tAngle[2] = 0.0f;
        DisplayMObject5( 169, tDrawSort, mMYINFO->mZone194BattleOpenGateEffectFrame, tZoneCoord, tAngle, 0);
    }
    if ( mZONEMAININFO->Check267TypeZoneNumber2() )
    {
        mobjID[0] = 196;
        mZONEMOVEINFO->ReturnLevelBattleGateCoord(0, mMYINFO->mPresentZoneNumber, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( mobjID[0], tDrawSort, mMYINFO->m267TypeOpenGateEffectFrame, tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnLevelBattleGateCoord(1, mMYINFO->mPresentZoneNumber, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( mobjID[0], tDrawSort, mMYINFO->m267TypeOpenGateEffectFrame, tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnLevelBattleGateCoord(2, mMYINFO->mPresentZoneNumber, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( mobjID[0], tDrawSort, mMYINFO->m267TypeOpenGateEffectFrame, tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnLevelBattleGateCoord(3, mMYINFO->mPresentZoneNumber, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( mobjID[0], tDrawSort, mMYINFO->m267TypeOpenGateEffectFrame, tZoneCoord, tAngle, 0);
    }
    if ( mZONEMAININFO->CheckZone297TypeZoneNumber() )
    {
        mZONEMOVEINFO->ReturnHoisundoGateCoord(1, 0, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 223, tDrawSort, mMYINFO->mZone297TypeGateFrame1[0], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnHoisundoGateCoord(1, 1, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 223, tDrawSort, mMYINFO->mZone297TypeGateFrame1[1], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnHoisundoGateCoord(1, 2, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 223, tDrawSort, mMYINFO->mZone297TypeGateFrame1[2], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnHoisundoGateCoord(1, 3, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 223, tDrawSort, mMYINFO->mZone297TypeGateFrame1[3], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnHoisundoGateCoord(2, 0, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 223, tDrawSort, mMYINFO->mZone297TypeGateFrame2[0], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnHoisundoGateCoord(2, 1, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 223, tDrawSort, mMYINFO->mZone297TypeGateFrame2[1], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnHoisundoGateCoord(2, 2, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 223, tDrawSort, mMYINFO->mZone297TypeGateFrame2[2], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnHoisundoGateCoord(2, 3, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 223, tDrawSort, mMYINFO->mZone297TypeGateFrame2[3], tZoneCoord, tAngle, 0);
    }
    if ( mMYINFO->mPresentZoneNumber == 88 )
    {
        mZONEMOVEINFO->ReturnSamgundoGateCoord(mMYINFO->mUseAvatar.aTribe, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 225, tDrawSort, mMYINFO->mZone88TypeGateFrame[mMYINFO->mUseAvatar.aTribe], tZoneCoord, tAngle, 0);
        tFrameNum = GetTotalFrameNum5(151, 0);
        if ( tFrameNum > 0 )
            pFrame = my.GetNewFrame(tFrameNum);
        tZoneCoord[0] = 4.0f;
        tZoneCoord[1] = -140.0f;
        tZoneCoord[2] = 2514.0f;
        tAngle[0] = 0.0f;
        tAngle[1] = 0.0f;
        tAngle[2] = 0.0f;
        DisplayMObject5( 151, tDrawSort, pFrame, tZoneCoord, tAngle, 0);
        if ( mMYINFO->mZone88TypeCenterEffect[0] )
            DisplayMObject5( 146, tDrawSort, mMYINFO->mZone88TypeCenterFrame[0], tZoneCoord, tAngle, 0);
        if ( mMYINFO->mZone88TypeCenterEffect[1] )
            DisplayMObject5( 147, tDrawSort, mMYINFO->mZone88TypeCenterFrame[1], tZoneCoord, tAngle, 0);
    }
    if ( mZONEMAININFO->CheckFourGuildTypeZoneNumber() )
    {
        mZONEMOVEINFO->ReturnFourGuildGateCoord(0, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 227, tDrawSort, mMYINFO->mZoneFourGuildTypeGateFrame[0], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnFourGuildGateCoord(1, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 227, tDrawSort, mMYINFO->mZoneFourGuildTypeGateFrame[1], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnFourGuildGateCoord(2, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 227, tDrawSort, mMYINFO->mZoneFourGuildTypeGateFrame[2], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnFourGuildGateCoord(3, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 227, tDrawSort, mMYINFO->mZoneFourGuildTypeGateFrame[3], tZoneCoord, tAngle, 0);
    }
    if ( mMYINFO->mPresentZoneNumber == 200 )
    {
        mZONEMOVEINFO->ReturnHoisundoGateCoord(1, 0, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 223, tDrawSort, mMYINFO->mZone200TypeGateFrame1[0], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnHoisundoGateCoord(1, 1, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 223, tDrawSort, mMYINFO->mZone200TypeGateFrame1[1], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnHoisundoGateCoord(1, 2, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 223, tDrawSort, mMYINFO->mZone200TypeGateFrame1[2], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnHoisundoGateCoord(1, 3, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 223, tDrawSort, mMYINFO->mZone200TypeGateFrame1[3], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnHoisundoGateCoord(2, 0, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 223, tDrawSort, mMYINFO->mZone200TypeGateFrame2[0], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnHoisundoGateCoord(2, 1, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 223, tDrawSort, mMYINFO->mZone200TypeGateFrame2[1], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnHoisundoGateCoord(2, 2, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 223, tDrawSort, mMYINFO->mZone200TypeGateFrame2[2], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnHoisundoGateCoord(2, 3, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 223, tDrawSort, mMYINFO->mZone200TypeGateFrame2[3], tZoneCoord, tAngle, 0);
    }
    if ( mPLAY->CheckTrapView(mMYINFO->mUseAvatar.aTribe) || mMYINFO->mUserSort > 0 )
    {
        tFrameNum = GetTotalFrameNum5(229, 0);
        if ( tFrameNum > 0 )
            pFrame = my.GetNewFrame(tFrameNum);
        tAngle[0] = 0.0f;
        tAngle[1] = 0.0f;
        tAngle[2] = 0.0f;
        for ( i = 0; i < 5; ++i )
        {
            if ( mMYINFO->mTrapPosition[i][0] != 0.0f || mMYINFO->mTrapPosition[i][1] != 0.0f || mMYINFO->mTrapPosition[i][2] != 0.0f )
                DisplayMObject5( 229, tDrawSort, pFrame, mMYINFO->mTrapPosition[i], tAngle, 0);
        }
    }
    if ( mZONEMAININFO->CheckSungWallTypeZoneNumber() )
    {
        mZONEMOVEINFO->ReturnMysteryDungeonGateCoord(1, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 163, tDrawSort, mMYINFO->mZone5TypeGateFrame[0], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnMysteryDungeonGateCoord(2, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 164, tDrawSort, mMYINFO->mZone5TypeGateFrame[1], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnMysteryDungeonGateCoord(3, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 164, tDrawSort, mMYINFO->mZone5TypeGateFrame[2], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnMysteryDungeonGateCoord(4, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 165, tDrawSort, mMYINFO->mZone5TypeGateFrame[3], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnMysteryDungeonGateCoord(5, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 165, tDrawSort, mMYINFO->mZone5TypeGateFrame[4], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnMysteryDungeonGateCoord(6, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 166, tDrawSort, mMYINFO->mZone5TypeGateFrame[5], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnMysteryDungeonGateCoord(7, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 166, tDrawSort, mMYINFO->mZone5TypeGateFrame[6], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnMysteryDungeonGateCoord(8, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 167, tDrawSort, mMYINFO->mZone5TypeGateFrame[7], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnMysteryDungeonGateCoord(9, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 167, tDrawSort, mMYINFO->mZone5TypeGateFrame[8], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnMysteryDungeonGateCoord(10, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 168, tDrawSort, mMYINFO->mZone5TypeGateFrame[9], tZoneCoord, tAngle, 0);
    }
    if ( mMYINFO->mPresentZoneNumber == 54 )
    {
        mZONEMOVEINFO->ReturnGoldMoonGateCoord(0, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 234, tDrawSort, mMYINFO->mZone54TypeGateFrame[0], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnGoldMoonGateCoord(1, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 234, tDrawSort, mMYINFO->mZone54TypeGateFrame[1], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnGoldMoonGateCoord(2, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 234, tDrawSort, mMYINFO->mZone54TypeGateFrame[2], tZoneCoord, tAngle, 0);
        mZONEMOVEINFO->ReturnGoldMoonGateCoord(3, tZoneCoord);
        tAngle[0] = 0.0f;
        tAngle[1] = tZoneCoord[3];
        tAngle[2] = 0.0f;
        DisplayMObject5( 234, tDrawSort, mMYINFO->mZone54TypeGateFrame[3], tZoneCoord, tAngle, 0);
    }
    mUTIL->DrawReservedRegion(tDrawSort);
    switch ( mMYINFO->mPresentZoneNumber )
    {
        case 85:
        case 99:
        case 100:
        case 196:
            tFrameNum = GetTotalFrameNum5(39, 0);
            if ( tFrameNum > 0 )
                pFrame = my.GetNewFrame(tFrameNum);
            tZoneCoord[0] = -20.0f;
            tZoneCoord[1] = -144.0f;
            tZoneCoord[2] = 2511.0f;
            tAngle[0] = 0.0f;
            tAngle[1] = 0.0f;
            tAngle[2] = 0.0f;
            DisplayMObject5( 39, tDrawSort, pFrame, tZoneCoord, tAngle, 0);
            if ( mMYINFO->mCheckZone196Effect1 )
            {
                tZoneCoord[0] = -20.0f;
                tZoneCoord[1] = -144.0f;
                tZoneCoord[2] = 2511.0f;
                tAngle[0] = 0.0f;
                tAngle[1] = 0.0f;
                tAngle[2] = 0.0f;
                DisplayMObject5( 140, tDrawSort, mMYINFO->mZone196EffectFrame1, tZoneCoord, tAngle, 0);
            }
            if ( mMYINFO->mCheckZone196Effect2 )
            {
                tZoneCoord[0] = -20.0f;
                tZoneCoord[1] = -144.0f;
                tZoneCoord[2] = 2511.0f;
                tAngle[0] = 0.0f;
                tAngle[1] = 0.0f;
                tAngle[2] = 0.0f;
                DisplayMObject5( 141, tDrawSort, mMYINFO->mZone196EffectFrame2, tZoneCoord, tAngle, 0);
            }
            break;
        default:
            return;
    }
}

void MAIN::LBUTTONDOWN6( int mX, int mY )
{
    float v3;
    float v4;
    int tTrisIndex;
    int tSelectObjectIndex;
    int v8;
    int tSelectObjectSort;
    float tCoord[3];
    float tTargetLocation[3];

    if (mSubMode != 4)
        return;

    if (mMYINFO->mSelectObjSort)
    {
        v8 = 0;
        switch (mMYINFO->mSelectObjSort)
        {
        case 1:
            mUTIL->ExamineSelectAvatar(mX, mY, &tSelectObjectIndex);
            if (tSelectObjectIndex != -1 && mPLAY->mAVATAR_OBJECT[tSelectObjectIndex].mServerIndex == mMYINFO->mSelectObjIndex && mPLAY->mAVATAR_OBJECT[tSelectObjectIndex].mUniqueNumber == mMYINFO->mSelectObjUniqueNumber)
                v8 = 1;
            break;
        case 2:
            mUTIL->ExamineSelectAvatar(mX, mY, &tSelectObjectIndex);
            if (tSelectObjectIndex != -1 && mPLAY->mAVATAR_OBJECT[tSelectObjectIndex].mServerIndex == mMYINFO->mSelectObjIndex && mPLAY->mAVATAR_OBJECT[tSelectObjectIndex].mUniqueNumber == mMYINFO->mSelectObjUniqueNumber)
                v8 = 1;
            break;
        case 3:
            mUTIL->ExamineSelectAvatar(mX, mY, &tSelectObjectIndex);
            if (tSelectObjectIndex != -1 && mPLAY->mAVATAR_OBJECT[tSelectObjectIndex].mServerIndex == mMYINFO->mSelectObjIndex && mPLAY->mAVATAR_OBJECT[tSelectObjectIndex].mUniqueNumber == mMYINFO->mSelectObjUniqueNumber)
                v8 = 1;
            break;
        case 4:
            mUTIL->ExamineSelectNPC(mX, mY, &tSelectObjectIndex);
            if (tSelectObjectIndex != -1 && tSelectObjectIndex == mMYINFO->mSelectObjIndex)
                v8 = 1;
            break;
        case 5:
            mUTIL->ExamineSelectMonster(mX, mY, &tSelectObjectIndex);
            if (tSelectObjectIndex != -1 && mPLAY->mMONSTER_OBJECT[tSelectObjectIndex].mIndex == mMYINFO->mSelectObjIndex && mPLAY->mMONSTER_OBJECT[tSelectObjectIndex].mUniqueNumber == mMYINFO->mSelectObjUniqueNumber)
                v8 = 1;
            break;
        case 7:
            mUTIL->ExamineSelectDeputyPShop(mX, mY, &tSelectObjectIndex);
            if (tSelectObjectIndex != -1 && tSelectObjectIndex == mMYINFO->mSelectObjIndex && mPLAY->mDEPUTY_PSHOP[tSelectObjectIndex].mUniqueNumber == mMYINFO->mSelectObjUniqueNumber)
                v8 = 1;
            break;
        }
        if (v8)
        {
            switch (mMYINFO->mSelectObjSort)
            {
            case 1:
                if (mMYINFO->mUseAvatar.aVisibleState)
                    ProcessForGetAvatar1(mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber);
                break;
            case 2:
                if (mMYINFO->mUseAvatar.aVisibleState)
                    ProcessForGetAvatar1(mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber);
                break;
            case 3:
                if (mMYINFO->mUseAvatar.aVisibleState)
                    ProcessForGetAvatar1(mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber);
                break;
            case 4:
                if (mMYINFO->mUseAvatar.aVisibleState)
                    ProcessForGetNPC1(mMYINFO->mSelectObjIndex);
                break;
            case 5:
                if (mMYINFO->mUseAvatar.aVisibleState)
                    ProcessForGetMonster1(mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber);
                break;
            case 7:
                if (mMYINFO->mUseAvatar.aVisibleState)
                    ProcessForGetDeputyPShop1(mMYINFO->mSelectObjIndex);
                break;
            default:
                return;
            }
        }
        else
        {
            ExamineSelectObject(mX, mY, &tSelectObjectSort, &tSelectObjectIndex, 1);
            switch (tSelectObjectSort)
            {
            case 0:
                strcpy(mTS_INPUT->mSelectAvatarName, aEmptyChar);
                if (mMYINFO->mUseAvatar.aVisibleState)
                {
                    if (mMYINFO->mHotKeyIndex != -1 && mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][mMYINFO->mHotKeyIndex][2] == 1 && (mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][mMYINFO->mHotKeyIndex][0] == 2 || mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][mMYINFO->mHotKeyIndex][0] == 21 || mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][mMYINFO->mHotKeyIndex][0] == 40 || mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][mMYINFO->mHotKeyIndex][0] == 3 || mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][mMYINFO->mHotKeyIndex][0] == 22 || mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][mMYINFO->mHotKeyIndex][0] == 41))
                    {
                    LABEL_16:
                        ProcessForSkill1(mMYINFO->mHotKeyIndex, mX, mY, 1, 0);
                    }
                    else if (!mUTIL->CheckJumpRunMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
                    {
                        if (mGDATA->mZONE.mRANGE1.ScreenCoordToWorldCoord(mX, mY, &tTrisIndex, tCoord, 0))
                        {
                            v4 = mFACTOR->GetRunSpeed();
                            if (mUTIL->Path(1, tCoord, v4, tTargetLocation))
                                goto LABEL_20;
                        }
                    }
                }
                else if (mGDATA->mZONE.mRANGE1.ScreenCoordToWorldCoord(mX, mY, &tTrisIndex, tCoord, 0) && !mMYINFO->mMoveZoneState)
                {
                LABEL_7:
                    mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0] = tCoord[0];
                    mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1] = tCoord[1];
                    mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2] = tCoord[2];
                    mPLAY->PROCESS_DATA_SEND_507(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
                }
                break;
            case 1:
            case 2:
            case 3:
            LABEL_77:
                if ((mGXD->mKeyboardImmediateData[DIK_LSHIFT] & 0x80) != 0)
                {
                    mBASICUI->mChatType = 0;

                    strcpy(mBASICUI->mChatTypeString, mPLAY->mAVATAR_OBJECT[tSelectObjectIndex].mDATA.aName);
                }

                strcpy(mTS_INPUT->mSelectAvatarName, mPLAY->mAVATAR_OBJECT[tSelectObjectIndex].mDATA.aName);
                mMYINFO->mSelectObjSort = tSelectObjectSort;
                mMYINFO->mSelectObjIndex = mPLAY->mAVATAR_OBJECT[tSelectObjectIndex].mServerIndex;
                mMYINFO->mSelectObjUniqueNumber = mPLAY->mAVATAR_OBJECT[tSelectObjectIndex].mUniqueNumber;
                break;
            case 4:
            LABEL_22:
                strcpy(mTS_INPUT->mSelectAvatarName, aEmptyChar);
                mMYINFO->mSelectObjSort = tSelectObjectSort;
                mMYINFO->mSelectObjIndex = tSelectObjectIndex;
                break;
            case 5:
            LABEL_23:
                strcpy(mTS_INPUT->mSelectAvatarName, aEmptyChar);
                mMYINFO->mSelectObjSort = tSelectObjectSort;
                mMYINFO->mSelectObjIndex = mPLAY->mMONSTER_OBJECT[tSelectObjectIndex].mIndex;
                mMYINFO->mSelectObjUniqueNumber = mPLAY->mMONSTER_OBJECT[tSelectObjectIndex].mUniqueNumber;
                break;
            case 6:
                strcpy(mTS_INPUT->mSelectAvatarName, aEmptyChar);
                if (mMYINFO->mUseAvatar.aVisibleState && CheckForInventory())
                    LABEL_26:
                ProcessForGetItem1(mPLAY->mITEM_OBJECT[tSelectObjectIndex].mServerIndex, mPLAY->mITEM_OBJECT[tSelectObjectIndex].mUniqueNumber);
                break;
            case 7:
                strcpy(mTS_INPUT->mSelectAvatarName, aEmptyChar);
                mMYINFO->mSelectObjSort = tSelectObjectSort;
                mMYINFO->mSelectObjIndex = tSelectObjectIndex;
                mMYINFO->mSelectObjUniqueNumber = mPLAY->mDEPUTY_PSHOP[tSelectObjectIndex].mUniqueNumber;
                break;
            default:
                return;
            }
        }
    }
    else
    {
        ExamineSelectObject(mX, mY, &tSelectObjectSort, &tSelectObjectIndex, 1);
        switch (tSelectObjectSort)
        {
        case 0:
            strcpy(mTS_INPUT->mSelectAvatarName, aEmptyChar);
            if (!mMYINFO->mUseAvatar.aVisibleState)
            {
                if (!mGDATA->mZONE.mRANGE1.ScreenCoordToWorldCoord(mX, mY, &tTrisIndex, tCoord, 0) || mMYINFO->mMoveZoneState)
                    return;
                goto LABEL_7;
            }
            if (mMYINFO->mHotKeyIndex != -1 && mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][mMYINFO->mHotKeyIndex][2] == 1 && (mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][mMYINFO->mHotKeyIndex][0] == 2 || mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][mMYINFO->mHotKeyIndex][0] == 21 || mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][mMYINFO->mHotKeyIndex][0] == 40 || mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][mMYINFO->mHotKeyIndex][0] == 3 || mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][mMYINFO->mHotKeyIndex][0] == 22 || mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][mMYINFO->mHotKeyIndex][0] == 41))
                goto LABEL_16;
            if (mUTIL->CheckJumpRunMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
                return;
            if (!mGDATA->mZONE.mRANGE1.ScreenCoordToWorldCoord(mX, mY, &tTrisIndex, tCoord, 0))
                return;
            v3 = mFACTOR->GetRunSpeed();
            if (!mUTIL->Path(1, tCoord, v3, tTargetLocation))
                return;
            break;
        case 1:
        case 2:
        case 3:
            goto LABEL_77;
        case 4:
            goto LABEL_22;
        case 5:
            goto LABEL_23;
        case 6:
            strcpy(mTS_INPUT->mSelectAvatarName, aEmptyChar);
            if (mMYINFO->mUseAvatar.aVisibleState && CheckForInventory())
                goto LABEL_26;
            return;
        case 7:
            strcpy(mTS_INPUT->mSelectAvatarName, aEmptyChar);
            strcpy(mTS_INPUT->mSelectAvatarName, mPLAY->mDEPUTY_PSHOP[tSelectObjectIndex].mInfo.pPShopName);
            mMYINFO->mSelectObjSort = tSelectObjectSort;
            mMYINFO->mSelectObjIndex = tSelectObjectIndex;
            mMYINFO->mSelectObjUniqueNumber = mPLAY->mDEPUTY_PSHOP[tSelectObjectIndex].mUniqueNumber;
            return;
        default:
            return;
        }
    LABEL_20:
        mMYINFO->A002(tTargetLocation, 0, -1, 0, 0, 0, 0);
    }
}

void MAIN::LBUTTONUP6( int mX, int mY )
{
}

void MAIN::RBUTTONDOWN6( int mX, int mY )
{
}

void MAIN::RBUTTONUP6( int mX, int mY )
{
}

void MAIN::KEYBOARD6( void )
{
    int v7;
    ITEM_INFO *v8;
    ITEM_INFO *v9;
    int hIndex;
    DWORD i;
    
    if (mSubMode != 4 || !mMYINFO->mUseAvatar.aVisibleState)
        return;


    for (i = 0; i < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[i].dwData & 0x80) == 0; ++i)
        ;

    if (i != mGXD->mKeyboardBufferedDataNum)
    {
        if (mGXD->mKeyboardBufferedData[i].dwOfs == DIK_Y)
        {
            if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber)
                mANIMALUI->Down(1);
            else
                mANIMALUI->Up(1);
        }
        else if (mCInnerAuto->IsAbleKey(mGAMEOPTION->mQSlotStyle, mGXD->mKeyboardBufferedData[i].dwOfs))
        {
            hIndex = -1;
            if (mGAMEOPTION->mQSlotStyle == 1)
            {
                switch (mGXD->mKeyboardBufferedData[i].dwOfs)
                {
                case DIK_GRAVE:
                    if (CheckForInventory())
                        goto LABEL_76;
                    return;
                case DIK_SPACE:
                    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber && !mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalAbsorbState)
                        goto CANT_ACTION_ON_MOUNT;
                    if (!(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aType % 2))
                        goto LABEL_107;
                    goto LABEL_108;
                case DIK_F1:
                    hIndex = 0;
                    break;
                case DIK_F2:
                    hIndex = 1;
                    break;
                case DIK_F3:
                    hIndex = 2;
                    break;
                case DIK_F4:
                    hIndex = 3;
                    break;
                case DIK_F5:
                    hIndex = 4;
                    break;
                case DIK_F6:
                    hIndex = 5;
                    break;
                case DIK_F7:
                    hIndex = 6;
                    break;
                case DIK_F8:
                    hIndex = 7;
                    break;
                case DIK_F9:
                    hIndex = 8;
                    break;
                case DIK_F10:
                    hIndex = 9;
                    break;
                case DIK_1:
                    hIndex = 10;
                    break;
                case DIK_2:
                    hIndex = 11;
                    break;
                case DIK_3:
                    hIndex = 12;
                    break;
                case DIK_4:
                    hIndex = 13;
                    break;
                }
            }
            else
            {
                switch (mGXD->mKeyboardBufferedData[i].dwOfs)
                {
                case DIK_1:
                    hIndex = 0;
                    break;
                case DIK_2:
                    hIndex = 1;
                    break;
                case DIK_3:
                    hIndex = 2;
                    break;
                case DIK_4:
                    hIndex = 3;
                    break;
                case DIK_5:
                    hIndex = 4;
                    break;
                case DIK_6:
                    hIndex = 5;
                    break;
                case DIK_7:
                    hIndex = 6;
                    break;
                case DIK_8:
                    hIndex = 7;
                    break;
                case DIK_9:
                    hIndex = 8;
                    break;
                case DIK_0:
                    hIndex = 9;
                    break;
                case DIK_Q:
                    hIndex = 10;
                    break;
                case DIK_W:
                    hIndex = 11;
                    break;
                case DIK_E:
                    hIndex = 12;
                    break;
                case DIK_R:
                    hIndex = 13;
                    break;
                case DIK_GRAVE:
                    if (CheckForInventory())
                        LABEL_76 :
                        ProcessForGetItem3();
                    return;
                case DIK_SPACE:
                    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber && !mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalAbsorbState)
                    {
                    CANT_ACTION_ON_MOUNT:
                        mBASICUI->Insert1(1186);
                    }
                    else if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aType % 2)
                    {
                    LABEL_108:
                        mMYINFO->A004();
                    }
                    else
                    {
                    LABEL_107:
                        mMYINFO->A003();
                    }
                    return;
                }
            }
            if (hIndex != -1)
            {
                v7 = mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][hIndex][2];
                switch (v7)
                {
                case 1:
                    if (mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][hIndex][0] == 2 || mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][hIndex][0] == 21 || mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][hIndex][0] == 40 || mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][hIndex][0] == 3 || mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][hIndex][0] == 22 || mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][hIndex][0] == 41)
                    {
                        if (mMYINFO->mHotKeyIndex == hIndex)
                            mMYINFO->mHotKeyIndex = -1;
                        else
                            mMYINFO->mHotKeyIndex = hIndex;
                    }
                    else
                    {
                        ProcessForSkill1(hIndex, 0, 0, 1, 0);
                    }
                    break;
                case 2:
                    switch (mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][hIndex][0])
                    {
                    case 1:
                        if (CheckForInventory())
                            goto LABEL_76;
                        break;
                    case 2:
                        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber && !mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalAbsorbState)
                            goto CANT_ACTION_ON_MOUNT;
                        mMYINFO->A021();
                        break;
                    case 3:
                        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber && !mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalAbsorbState)
                            goto CANT_ACTION_ON_MOUNT;
                        mMYINFO->A022();
                        break;
                    case 4:
                        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber && !mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalAbsorbState)
                            goto CANT_ACTION_ON_MOUNT;
                        mMYINFO->A023();
                        break;
                    case 5:
                        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber && !mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalAbsorbState)
                            goto CANT_ACTION_ON_MOUNT;
                        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSort == 19)
                            mMYINFO->A020();
                        else
                            mMYINFO->A018();
                        break;
                    case 6:
                        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber && !mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalAbsorbState)
                            goto CANT_ACTION_ON_MOUNT;
                        mMYINFO->A015();
                        break;
                    case 7:
                        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber && !mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalAbsorbState)
                            goto CANT_ACTION_ON_MOUNT;
                        mMYINFO->A014();
                        break;
                    case 8:
                        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber && !mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalAbsorbState)
                            goto CANT_ACTION_ON_MOUNT;
                        mMYINFO->A016(0);
                        break;
                    case 9:
                        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber && !mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalAbsorbState)
                            goto CANT_ACTION_ON_MOUNT;
                        if (!(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aType % 2))
                            goto LABEL_107;
                        goto LABEL_108;
                    default:
                        return;
                    }
                    break;
                case 3:
                    v9 = mITEM->Search(mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][hIndex][0]);
                    if (v9)
                    {
                        switch (v9->iPotionType[0])
                        {
                        case 1:
                            if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue < mFACTOR->GetMaxLife() && !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
                                goto LABEL_163;
                            break;
                        case 2:
                            if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue < mFACTOR->GetMaxLife() && !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
                                goto LABEL_163;
                            break;
                        case 3:
                            if (mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue < mFACTOR->GetMaxMana() && !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
                                goto LABEL_163;
                            break;
                        case 4:
                            if (mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue < mFACTOR->GetMaxMana() && !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
                                goto LABEL_163;
                            break;
                        case 5:
                            if ((mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue < mFACTOR->GetMaxLife() || mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue < mFACTOR->GetMaxMana()) && !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
                                goto LABEL_163;
                            break;
                        case 6:
                            if (mMYINFO->mUseAvatar.aEquip[8][0] >= 1 && !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
                            {
                                v8 = mITEM->Search(mMYINFO->mUseAvatar.aEquip[8][0]);
                                if (v8)
                                {
                                    if (v8->iSort == 22)
                                        goto LABEL_163;
                                }
                            }
                            break;
                        case 9:
                            if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
                                goto LABEL_163;
                            break;
                        case 12:
                            if (mMYINFO->mUseAvatar.aLevel1 < 70 && !mZONEMAININFO->CheckLevelBattleZoneNumber2() && !mZONEMAININFO->Check267TypeZoneNumber2())
                                goto LABEL_145;
                            if (!mUTIL->CheckPossibleEatPotionAttack(mMYINFO->mPresentZoneNumber))
                                goto LABEL_147;
                            if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
                                goto LABEL_163;
                            break;
                        case 13:
                            if (mMYINFO->mUseAvatar.aLevel1 >= 70 || mZONEMAININFO->CheckLevelBattleZoneNumber2() || mZONEMAININFO->Check267TypeZoneNumber2())
                            {
                                if (mUTIL->CheckPossibleEatPotionAttack(mMYINFO->mPresentZoneNumber))
                                {
                                    if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
                                        goto LABEL_163;
                                }
                                else
                                {
                                LABEL_147:
                                    mBASICUI->Insert1(1149);
                                }
                            }
                            else
                            {
                            LABEL_145:
                                mBASICUI->Insert1(1150);
                            }
                            break;
                        case 14:
                        case 15:
                            if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
                                goto LABEL_163;
                            break;
                        case 16:
                            if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
                            {
                            LABEL_163:
                                mTRANSFER->T_USE_HOTKEY_ITEM_SEND(mMYINFO->mHotKeyPage, hIndex);
                                mMYINFO->mCheckSendItemPacket = 1;
                                mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                            }
                            break;
                        default:
                            return;
                        }
                    }
                    break;
                }
            }
        }
    }
}

BOOL MAIN::KEYBOARD6_FOR_SKILL()
{
    int hIndex;

    if ( mMYINFO->mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction() )
        return 0;
    hIndex = -1;
    if ( !mCInnerAuto->IsAbleKey(mGAMEOPTION->mQSlotStyle, 0) )
        return 0;
    if ( mGAMEOPTION->mQSlotStyle == 1 )
    {
        if ( (mGXD->mKeyboardImmediateData[DIK_F1] & 0x80) != 0 )
            hIndex = 0;
        if ( (mGXD->mKeyboardImmediateData[DIK_F2] & 0x80) != 0 )
            hIndex = 1;
        if ( (mGXD->mKeyboardImmediateData[DIK_F3] & 0x80) != 0 )
            hIndex = 2;
        if ( (mGXD->mKeyboardImmediateData[DIK_F4] & 0x80) != 0 )
            hIndex = 3;
        if ( (mGXD->mKeyboardImmediateData[DIK_F5] & 0x80) != 0 )
            hIndex = 4;
        if ( (mGXD->mKeyboardImmediateData[DIK_F6] & 0x80) != 0 )
            hIndex = 5;
        if ( (mGXD->mKeyboardImmediateData[DIK_F7] & 0x80) != 0 )
            hIndex = 6;
        if ( (mGXD->mKeyboardImmediateData[DIK_F8] & 0x80) != 0 )
            hIndex = 7;
        if ( (mGXD->mKeyboardImmediateData[DIK_F9] & 0x80) != 0 )
            hIndex = 8;
        if ( (mGXD->mKeyboardImmediateData[DIK_F10] & 0x80) != 0 )
            hIndex = 9;
        if ( (mGXD->mKeyboardImmediateData[DIK_1] & 0x80) != 0 )
            hIndex = 10;
        if ( (mGXD->mKeyboardImmediateData[DIK_2] & 0x80) != 0 )
            hIndex = 11;
        if ( (mGXD->mKeyboardImmediateData[DIK_3] & 0x80) != 0 )
            hIndex = 12;
        if ( (mGXD->mKeyboardImmediateData[DIK_4] & 0x80) != 0 )
            hIndex = 13;
    }
    else
    {
        if ( (mGXD->mKeyboardImmediateData[DIK_1] & 0x80) != 0 )
            hIndex = 0;
        if ( (mGXD->mKeyboardImmediateData[DIK_2] & 0x80) != 0 )
            hIndex = 1;
        if ( (mGXD->mKeyboardImmediateData[DIK_3] & 0x80) != 0 )
            hIndex = 2;
        if ( (mGXD->mKeyboardImmediateData[DIK_4] & 0x80) != 0 )
            hIndex = 3;
        if ( (mGXD->mKeyboardImmediateData[DIK_5] & 0x80) != 0 )
            hIndex = 4;
        if ( (mGXD->mKeyboardImmediateData[DIK_6] & 0x80) != 0 )
            hIndex = 5;
        if ( (mGXD->mKeyboardImmediateData[DIK_7] & 0x80) != 0 )
            hIndex = 6;
        if ( (mGXD->mKeyboardImmediateData[DIK_8] & 0x80) != 0 )
            hIndex = 7;
        if ( (mGXD->mKeyboardImmediateData[DIK_9] & 0x80) != 0 )
            hIndex = 8;
        if ( (mGXD->mKeyboardImmediateData[DIK_0] & 0x80) != 0 )
            hIndex = 9;
        if ( (mGXD->mKeyboardImmediateData[DIK_Q] & 0x80) != 0 )
            hIndex = 10;
        if ( (mGXD->mKeyboardImmediateData[DIK_W] & 0x80) != 0 )
            hIndex = 11;
        if ( (mGXD->mKeyboardImmediateData[DIK_E] & 0x80) != 0 )
            hIndex = 12;
        if ( (mGXD->mKeyboardImmediateData[DIK_R] & 0x80) != 0 )
            hIndex = 13;
    }
    if ( hIndex == -1 )
        return 0;
    if ( mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][hIndex][2] != 1 )
        return 0;
    if ( mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][hIndex][0] != 2 && mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][hIndex][0] != 21 && mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][hIndex][0] != 40 && mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][hIndex][0] != 3 && mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][hIndex][0] != 22 && mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][hIndex][0] != 41 )
        return ProcessForSkill1(hIndex, 0, 0, 0, 0);
    if ( mMYINFO->mHotKeyIndex == hIndex )
        mMYINFO->mHotKeyIndex = -1;
    else
        mMYINFO->mHotKeyIndex = hIndex;
    return 1;
}

void MAIN::ProcessForCamera( void )
{
    float fTempEye[3] = {0};
    float fTempEyeCoord[3] = {0};
    D3DXVECTOR3 tCameraEye;
    float tCameraCoord[3] = {0};
    D3DXVECTOR3 tCameraDirection;
    int i;
    float tCameraPostLength;
    D3DXVECTOR3 tCameraLook;
    float fTempLength;

    if ( !mMYINFO->mUseAvatar.aVisibleState && !mTS_INPUT->mCheckCameraRecord && mMYINFO->mPresentZoneNumber == 1194 )
        return;

    if ( !mMYINFO->mUseAvatar.aVisibleState && mTS_INPUT->mCheckCameraRecord && mTS_INPUT->mCameraRecordState == 3 )
    {
        for (i = 0; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || strcmp(mPLAY->mAVATAR_OBJECT[i].mDATA.aName, mTS_INPUT->mSelectAvatarName)); ++i)
            ;
        if ( i == mPLAY->MAX_AVATAR_OBJECT )
            return;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[0];
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[1];
        mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[2];
        mPLAY->PROCESS_DATA_SEND_507(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
    }
    tCameraLook.x = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0];
    tCameraLook.y = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1] + 10.0f;
    tCameraLook.z = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2];
    tCameraEye.x = mGXD->mCameraEye.x - mGXD->mCameraLook.x + tCameraLook.x;
    tCameraEye.y = mGXD->mCameraEye.y - mGXD->mCameraLook.y + tCameraLook.y;
    tCameraEye.z = mGXD->mCameraEye.z - mGXD->mCameraLook.z + tCameraLook.z;
    tCameraDirection.x = tCameraEye.x - mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0];
    tCameraDirection.y = tCameraEye.y - tCameraLook.y;
    tCameraDirection.z = tCameraEye.z - mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2];
    tCameraPostLength = D3DXVec3Length( &tCameraDirection );
    if ( tCameraPostLength <= 0.0f )
    {
        tCameraDirection.x = 0.0f;
        tCameraDirection.y = 0.0f;
        tCameraDirection.z = 0.0f;
    }
    else
    {
        tCameraDirection.x = tCameraDirection.x / tCameraPostLength;
        tCameraDirection.y = tCameraDirection.y / tCameraPostLength;
        tCameraDirection.z = tCameraDirection.z / tCameraPostLength;
    }

    tCameraEye.x = mTS_INPUT->mPostCameraLength * tCameraDirection.x + tCameraLook.x;
    tCameraEye.y = mTS_INPUT->mPostCameraLength * tCameraDirection.y + tCameraLook.y;
    tCameraEye.z = mTS_INPUT->mPostCameraLength * tCameraDirection.z + tCameraLook.z;

    if ( mGDATA->mZONE.mWORLD.FindCameraInWorld( &tCameraLook.x, &tCameraEye.x, 2.5f, tCameraCoord ) )
        CopyMemory( &tCameraEye, tCameraCoord, sizeof(tCameraCoord) );

    if ( !mUTIL->CheckJumpRunMovingZoneForLocation( mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) && mGDATA->mZONE.mWORLD.TestCameraInWorldMObject( &tCameraLook.x, &tCameraEye.x ) )
    {
        tCameraDirection.x = tCameraEye.x - tCameraLook.x;
        tCameraDirection.y = tCameraEye.y - tCameraLook.y;
        tCameraDirection.z = tCameraEye.z - tCameraLook.z;
        tCameraPostLength = D3DXVec3Length( &tCameraDirection );
        if ( tCameraPostLength <= 0.0f )
        {
            tCameraDirection.x = 0.0f;
            tCameraDirection.y = 0.0f;
            tCameraDirection.z = 0.0f;
        }
        else
        {
            tCameraDirection.x = tCameraDirection.x / tCameraPostLength;
            tCameraDirection.y = tCameraDirection.y / tCameraPostLength;
            tCameraDirection.z = tCameraDirection.z / tCameraPostLength;
        }

        fTempLength = 1.0f;
        fTempEye[0] = fTempLength * tCameraDirection.x + tCameraLook.x;
        fTempEye[1] = fTempLength * tCameraDirection.y + tCameraLook.y;
        fTempEye[2] = fTempLength * tCameraDirection.z + tCameraLook.z;
        while ( mGDATA->mZONE.mRANGE1.GetYCoord( fTempEye[0], fTempEye[2], &fTempEyeCoord[0], 0, 0.0f, 0, TRUE ) )
        {
            fTempLength += 1.0f;
            fTempEye[0] = fTempLength * tCameraDirection.x + tCameraLook.x;
            fTempEye[1] = fTempLength * tCameraDirection.y + tCameraLook.y;
            fTempEye[2] = fTempLength * tCameraDirection.z + tCameraLook.z;
            if ( tCameraPostLength < fTempLength )
            {
                fTempEye[0] = tCameraPostLength * tCameraDirection.x + tCameraLook.x;
                fTempEye[1] = tCameraPostLength * tCameraDirection.y + tCameraLook.y;
                fTempEye[2] = tCameraPostLength * tCameraDirection.z + tCameraLook.z;
                break;
            }
			fTempEye[0] = tCameraLook[0] + fTempLength * tCameraDirection[0];
			fTempEye[1] = tCameraLook[1] + fTempLength * tCameraDirection[1];
			fTempEye[2] = tCameraLook[2] + fTempLength * tCameraDirection[2];
			if( fTempLength > tCameraPostLength )
			{
				fTempEye[0] = tCameraLook[0] + tCameraPostLength * tCameraDirection[0];
				fTempEye[1] = tCameraLook[1] + tCameraPostLength * tCameraDirection[1];
				fTempEye[2] = tCameraLook[2] + tCameraPostLength * tCameraDirection[2];
				break;
			}
        }
        CopyMemory( &tCameraEye, fTempEye, sizeof(fTempEye) );
    }
    tCameraDirection.x = tCameraEye.x - tCameraLook.x;
    tCameraDirection.y = tCameraEye.y - tCameraLook.y;
    tCameraDirection.z = tCameraEye.z - tCameraLook.z;
    tCameraPostLength = sqrtf( tCameraDirection.z * tCameraDirection.z + tCameraDirection.y * tCameraDirection.y + tCameraDirection.x * tCameraDirection.x );
    if ( tCameraPostLength <= 0.0f )
    {
        tCameraDirection.x = 0.0f;
        tCameraDirection.y = 0.0f;
        tCameraDirection.z = 0.0f;
    }
    else
    {
        tCameraDirection.x = tCameraDirection.x / tCameraPostLength;
        tCameraDirection.y = tCameraDirection.y / tCameraPostLength;
        tCameraDirection.z = tCameraDirection.z / tCameraPostLength;
    }
    if ( tCameraPostLength < 10.0f )
    {
        tCameraEye.x = tCameraDirection.x * 4.0f + tCameraLook.x;
        tCameraEye.y = tCameraDirection.y * 4.0f + tCameraLook.y;
        tCameraEye.z = tCameraDirection.z * 4.0f + tCameraLook.z;
    }
    mGXD->SetCameraPosition( &tCameraEye, &tCameraLook );
    TW2AddIn::mGXD->SetCameraPosition( &tCameraEye, &tCameraLook );
}

void MAIN::ExamineSelectObject( int mX, int mY, int* tSelectObjectSort, int* tSelectObjectIndex, BOOL tCheckKeyPress )
{
    float v6 = 0.f;
    float v7;
    float v8;
    float v9;
    float v10;
    float v11;
    int i;
    int j;
    int k;
    int l;
    int m;

    *tSelectObjectSort = 0;
    *tSelectObjectIndex = -1;
    for ( i = 1; i < mPLAY->MAX_AVATAR_OBJECT; ++i )
    {
        if ( mPLAY->mAVATAR_OBJECT[i].mCheckValidState && mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState && mPLAY->CheckPossibleAvatarTarget(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSort) && mUTIL->CheckSelectAvatar(&mPLAY->mAVATAR_OBJECT[i], mX, mY) )
        {
            v7 = mUTIL->ReturnLengthXYZ(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation, &mGXD->mCameraEye.x);
            if ( mPLAY->mAVATAR_OBJECT[0].mDATA.aDuelState[0] == 1 && mPLAY->mAVATAR_OBJECT[i].mDATA.aDuelState[0] == 1 && mPLAY->mAVATAR_OBJECT[0].mDATA.aDuelState[1] == mPLAY->mAVATAR_OBJECT[i].mDATA.aDuelState[1] && mPLAY->mAVATAR_OBJECT[0].mDATA.aDuelState[2] != mPLAY->mAVATAR_OBJECT[i].mDATA.aDuelState[2] )
            {
                if ( *tSelectObjectSort )
                {
                    if ( v6 > v7 )
                    {
                        *tSelectObjectSort = 2;
                        *tSelectObjectIndex = i;
                        v6 = v7;
                    }
                }
                else
                {
                    *tSelectObjectSort = 2;
                    *tSelectObjectIndex = i;
                    v6 = v7;
                }
            }
            else if ( mPLAY->CheckPossibleTribeAttack(mPLAY->mAVATAR_OBJECT[i].mDATA.aTribe, mPLAY->mAVATAR_OBJECT[i].mDATA.aBattleTeam, mPLAY->mAVATAR_OBJECT[i].mDATA.aGuildName) )
            {
                if ( *tSelectObjectSort )
                {
                    if ( v6 > v7 )
                    {
                        *tSelectObjectSort = 3;
                        *tSelectObjectIndex = i;
                        v6 = v7;
                    }
                }
                else
                {
                    *tSelectObjectSort = 3;
                    *tSelectObjectIndex = i;
                    v6 = v7;
                }
            }
            else if ( mMYINFO->mPresentZoneNumber != 270 && mMYINFO->mPresentZoneNumber != 271 && mMYINFO->mPresentZoneNumber != 272 && mMYINFO->mPresentZoneNumber != 273 && mMYINFO->mPresentZoneNumber != 274 )
            {
                if ( tCheckKeyPress )
                {
                    if ( (mGXD->mKeyboardImmediateData[DIK_LSHIFT] & 0x80) != 0 )
                    {
                        if ( *tSelectObjectSort )
                        {
                            if ( v6 > v7 )
                            {
                                *tSelectObjectSort = 1;
                                *tSelectObjectIndex = i;
                                v6 = v7;
                            }
                        }
                        else
                        {
                            *tSelectObjectSort = 1;
                            *tSelectObjectIndex = i;
                            v6 = v7;
                        }
                    }
                }
                else if ( *tSelectObjectSort )
                {
                    if ( v6 > v7 )
                    {
                        *tSelectObjectSort = 1;
                        *tSelectObjectIndex = i;
                        v6 = v7;
                    }
                }
                else
                {
                    *tSelectObjectSort = 1;
                    *tSelectObjectIndex = i;
                    v6 = v7;
                }
            }
        }
    }
    for ( j = 0; j < mPLAY->MAX_NPC_OBJECT; ++j )
    {
        if ( mPLAY->mNPC_OBJECT[j].mCheckValidState )
        {
            if ( mUTIL->ReturnLengthXYZ(mPLAY->mNPC_OBJECT[j].nAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 500.0f )
            {
                if ( mUTIL->CheckSelectNPC(&mPLAY->mNPC_OBJECT[j], mX, mY) )
                {
                    v8 = mUTIL->ReturnLengthXYZ(mPLAY->mNPC_OBJECT[j].nAction.aLocation, &mGXD->mCameraEye.x);
                    if ( !*tSelectObjectSort || v6 > v8 )
                    {
                        *tSelectObjectSort = 4;
                        *tSelectObjectIndex = j;
                        v6 = v8;
                    }
                }
            }
        }
    }
    for ( k = 0; k < mPLAY->MAX_MONSTER_OBJECT; ++k )
    {
        if ( mPLAY->mMONSTER_OBJECT[k].mCheckValidState
          && mPLAY->CheckPossibleMonsterTarget(mPLAY->mMONSTER_OBJECT[k].mDATA.mAction.aSort)
          && mUTIL->CheckSelectMonster(&mPLAY->mMONSTER_OBJECT[k], mX, mY)
          && (mPLAY->mMONSTER_OBJECT[k].mMONSTER_INFO->mType != 10 && mPLAY->mMONSTER_OBJECT[k].mMONSTER_INFO->mType != 11 && mPLAY->mMONSTER_OBJECT[k].mMONSTER_INFO->mType != 12 && mPLAY->mMONSTER_OBJECT[k].mMONSTER_INFO->mType != 13 || (mPLAY->mMONSTER_OBJECT[k].mMONSTER_INFO->mType != 10 || mMYINFO->mUseAvatar.aTribe && mMYINFO->mUseAvatar.aTribe != mPLAY->ReturnAllianceTribe(0)) && (mPLAY->mMONSTER_OBJECT[k].mMONSTER_INFO->mType != 11 || mMYINFO->mUseAvatar.aTribe != 1 && mMYINFO->mUseAvatar.aTribe != mPLAY->ReturnAllianceTribe(1)) && (mPLAY->mMONSTER_OBJECT[k].mMONSTER_INFO->mType != 12 || mMYINFO->mUseAvatar.aTribe != 2 && mMYINFO->mUseAvatar.aTribe != mPLAY->ReturnAllianceTribe(2)) && (mPLAY->mMONSTER_OBJECT[k].mMONSTER_INFO->mType != 13 || mMYINFO->mUseAvatar.aTribe != 3 && mMYINFO->mUseAvatar.aTribe != mPLAY->ReturnAllianceTribe(3))) )
        {
            v9 = mUTIL->ReturnLengthXYZ(mPLAY->mMONSTER_OBJECT[k].mDATA.mAction.aLocation, &mGXD->mCameraEye.x);
            if ( !*tSelectObjectSort || v6 > v9 )
            {
                *tSelectObjectSort = 5;
                *tSelectObjectIndex = k;
                v6 = v9;
            }
        }
    }
    for ( l = 0; l < mPLAY->MAX_ITEM_OBJECT; ++l )
    {
        if ( mPLAY->mITEM_OBJECT[l].mCheckValidState )
        {
            if ( mUTIL->CheckSelectItem(&mPLAY->mITEM_OBJECT[l], mX, mY) )
            {
                v10 = mUTIL->ReturnLengthXYZ(mPLAY->mITEM_OBJECT[l].iLocation, &mGXD->mCameraEye.x);
                if ( !*tSelectObjectSort || v6 > v10 )
                {
                    *tSelectObjectSort = 6;
                    *tSelectObjectIndex = l;
                    v6 = v10;
                }
            }
        }
    }
    for ( m = 0; m < mPLAY->MAX_DEPUTY_PSHOP; ++m )
    {
        if ( mPLAY->mDEPUTY_PSHOP[m].mCheckValidState && mUTIL->CheckSelectDeputyPSHOP(&mPLAY->mDEPUTY_PSHOP[m], mX, mY) )
        {
            v11 = mUTIL->ReturnLengthXYZ(mPLAY->mDEPUTY_PSHOP[m].mInfo.pLocation, &mGXD->mCameraEye.x);
            if ( tCheckKeyPress )
            {
                if ( (mGXD->mKeyboardImmediateData[DIK_LSHIFT] & 0x80) != 0 )
                {
                    if ( *tSelectObjectSort )
                    {
                        if ( v6 > v11 )
                        {
                            *tSelectObjectSort = 7;
                            *tSelectObjectIndex = m;
                            v6 = v11;
                        }
                    }
                    else
                    {
                        *tSelectObjectSort = 7;
                        *tSelectObjectIndex = m;
                        v6 = v11;
                    }
                }
            }
            else if ( !*tSelectObjectSort || v6 > v11 )
            {
                *tSelectObjectSort = 7;
                *tSelectObjectIndex = m;
                v6 = v11;
            }
        }
    }
}

void MAIN::ProcessForGetAvatar1( int tTargetObjectIndex, int tTargetObjectUniqueNumber )
{
    int v4;
    float v5;
    int i;
    float tLocation[3] = {0};
    float tTargetLocation[3] = {0};

    for ( i = 1; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || !mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState || !mPLAY->CheckPossibleAvatarTarget(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSort) || mPLAY->mAVATAR_OBJECT[i].mServerIndex != tTargetObjectIndex || mPLAY->mAVATAR_OBJECT[i].mUniqueNumber != tTargetObjectUniqueNumber); ++i )
        ;
    if ( i != mPLAY->MAX_AVATAR_OBJECT )
    {
        if ( mMYINFO->mSelectObjSort == 1 )
        {
            if ( mUTIL->ReturnLengthXYZ(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 30.0f )
            {
                if ( !mMYINFO->mCheckSendActionPacket && mPLAY->CheckPossibleChangeAction() )
                {
                    mMYINFO->A001();
                    if ( mPLAY->mAVATAR_OBJECT[i].mDATA.aPShopState )
                        mPSHOPUI->Set(2, mPLAY->mAVATAR_OBJECT[i].mDATA.aName, -1);
                    else
                        mAVATARUI->Set( mPLAY->mAVATAR_OBJECT[i].mDATA.aName, mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel1, mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel2, mPLAY->mAVATAR_OBJECT[i].mDATA.aTribe );
                }
            }
            else
            {
                tLocation[0] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[0];
                tLocation[1] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[1];
                tLocation[2] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[2];
                if ( !mUTIL->CheckJumpRunMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) )
                {
                    if ( mUTIL->Path(1, tLocation, mFACTOR->GetRunSpeed(), tTargetLocation) )
                        goto LABEL_18;
                }
            }
        }
        else
        {
            if ( mMYINFO->mSelectObjSort <= 1 || mMYINFO->mSelectObjSort > 3 )
                return;
            v5 = mUTIL->ReturnLengthXYZ(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
            if ( mFACTOR->GetAttackRadius(0) + 4.5f < v5 )
            {
                tLocation[0] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[0];
                tLocation[1] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[1];
                tLocation[2] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[2];
                if ( mUTIL->CheckJumpRunMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) )
                    return;
                if ( !mUTIL->Path(1, tLocation, mFACTOR->GetRunSpeed(), tTargetLocation) )
                    return;
                LABEL_18:
                mMYINFO->A002(tTargetLocation, mMYINFO->mSelectObjSort, tTargetObjectIndex, tTargetObjectUniqueNumber, 0, 0, 0);
                return;
            }
            v4 = rand() % 3;
            if ( v4 )
            {
                if ( v4 == 1 )
                {
                    mMYINFO->A006(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation, mMYINFO->mSelectObjSort, tTargetObjectIndex, tTargetObjectUniqueNumber, 0, 0, 0);
                }
                else if ( v4 == 2 )
                {
                    mMYINFO->A007(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation, mMYINFO->mSelectObjSort, tTargetObjectIndex, tTargetObjectUniqueNumber, 0, 0, 0);
                }
            }
            else
            {
                mMYINFO->A005(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation, mMYINFO->mSelectObjSort, tTargetObjectIndex, tTargetObjectUniqueNumber, 0, 0, 0);
            }
        }
    }
}

BOOL MAIN::ProcessForGetAvatar2( void )
{
    BOOL result = FALSE;
    int v1;
    float v2;
    float v3;
    int i;

    for ( i = 1; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || !mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState || !mPLAY->CheckPossibleAvatarTarget(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSort) || mPLAY->mAVATAR_OBJECT[i].mServerIndex != mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectIndex || mPLAY->mAVATAR_OBJECT[i].mUniqueNumber != mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectUniqueNumber); ++i )
        ;
    if ( i == mPLAY->MAX_AVATAR_OBJECT )
        return 0;
    if ( mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectSort != 1 )
    {
        if ( mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectSort <= 1 || mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectSort > 3 )
            return 0;
        v2 = mUTIL->ReturnLengthXYZ(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
        if ( mFACTOR->GetAttackRadius(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSkillNumber) + 4.5f < v2 )
            return 1;
        if ( !mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSkillNumber )
        {
            v1 = rand() % 3;
            if ( v1 )
            {
                if ( v1 == 1 )
                {
                    mMYINFO->A006(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectSort, mPLAY->mAVATAR_OBJECT[i].mServerIndex, mPLAY->mAVATAR_OBJECT[i].mUniqueNumber, 0, 0, 0);
                    result = 1;
                }
                else if ( v1 == 2 )
                {
                    mMYINFO->A007(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectSort, mPLAY->mAVATAR_OBJECT[i].mServerIndex, mPLAY->mAVATAR_OBJECT[i].mUniqueNumber, 0, 0, 0);
                    result = 1;
                }
            }
            else
            {
                mMYINFO->A005(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectSort, mPLAY->mAVATAR_OBJECT[i].mServerIndex, mPLAY->mAVATAR_OBJECT[i].mUniqueNumber, 0, 0, 0);
                result = 1;
            }
            return result;
        }
        return ProcessForSkill2(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction) != 0;
    }
    if ( mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSkillNumber )
    {
        v3 = mUTIL->ReturnLengthXYZ(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
        if ( mFACTOR->GetAttackRadius(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSkillNumber) + 4.5f < v3 )
            return 1;
        return ProcessForSkill2(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction) != 0;
    }
    if ( mUTIL->ReturnLengthXYZ(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) > 30.0f )
        return 1;
    mMYINFO->A001();
    if ( mPLAY->mAVATAR_OBJECT[i].mDATA.aPShopState )
        mPSHOPUI->Set(2, mPLAY->mAVATAR_OBJECT[i].mDATA.aName, -1);
    else
        mAVATARUI->Set( mPLAY->mAVATAR_OBJECT[i].mDATA.aName, mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel1, mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel2, mPLAY->mAVATAR_OBJECT[i].mDATA.aTribe );
    return 1;
}

void MAIN::ProcessForGetAvatar3( void )
{
    float v0; // [esp+0h] [ebp-38h]
    int v1; // [esp+8h] [ebp-30h]
    float v2; // [esp+10h] [ebp-28h]
    int i; // [esp+1Ch] [ebp-1Ch]
    float v4[3] = { 0 }; // [esp+20h] [ebp-18h] BYREF
    float tTargetLocation[3] = { 0 }; // [esp+2Ch] [ebp-Ch] BYREF

    for ( i = 1; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || !mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState || !mPLAY->CheckPossibleAvatarTarget(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSort) || mPLAY->mAVATAR_OBJECT[i].mServerIndex != mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectIndex || mPLAY->mAVATAR_OBJECT[i].mUniqueNumber != mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectUniqueNumber); ++i )
        ;
    if ( i != mPLAY->MAX_AVATAR_OBJECT )
    {
        v2 = mUTIL->ReturnLengthXYZ(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
        if ( mFACTOR->GetAttackRadius(0) + 4.5f >= v2 )
        {
            v1 = rand() % 3;
            if ( v1 )
            {
                if ( v1 == 1 )
                {
                    mMYINFO->A006(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectSort, mPLAY->mAVATAR_OBJECT[i].mServerIndex, mPLAY->mAVATAR_OBJECT[i].mUniqueNumber, 0, 0, 0);
                }
                else if ( v1 == 2 )
                {
                    mMYINFO->A007(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectSort, mPLAY->mAVATAR_OBJECT[i].mServerIndex, mPLAY->mAVATAR_OBJECT[i].mUniqueNumber, 0, 0, 0);
                }
            }
            else
            {
                mMYINFO->A005(mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectSort, mPLAY->mAVATAR_OBJECT[i].mServerIndex, mPLAY->mAVATAR_OBJECT[i].mUniqueNumber, 0, 0, 0);
            }
        }
        else
        {
            v4[0] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[0];
            v4[1] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[1];
            v4[2] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[2];
            if ( !mUTIL->CheckJumpRunMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) )
            {
                v0 = mFACTOR->GetRunSpeed();
                if ( mUTIL->Path(1, v4, v0, tTargetLocation) )
                    mMYINFO->A002(tTargetLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectSort, mPLAY->mAVATAR_OBJECT[i].mServerIndex, mPLAY->mAVATAR_OBJECT[i].mUniqueNumber, 0, 0, 0);
            }
        }
    }
}

void MAIN::ProcessForGetNPC1(int tTargetObjectIndex)
{
    float v1;
    float v2[3] = {0};
    float tTargetLocation[3] = {0};

    if ( mUTIL->ReturnLengthXYZ(mPLAY->mNPC_OBJECT[tTargetObjectIndex].nAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 20.0f )
    {
        if ( !mMYINFO->mCheckSendActionPacket && mPLAY->CheckPossibleChangeAction() )
        {
            mMYINFO->A001();
            mNPCUI->InitForClickNPC( &mPLAY->mNPC_OBJECT[tTargetObjectIndex] );
        }
    }
    else
    {
        v2[0] = mPLAY->mNPC_OBJECT[tTargetObjectIndex].nAction.aLocation[0];
        v2[1] = mPLAY->mNPC_OBJECT[tTargetObjectIndex].nAction.aLocation[1];
        v2[2] = mPLAY->mNPC_OBJECT[tTargetObjectIndex].nAction.aLocation[2];
        if ( !mUTIL->CheckJumpRunMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) )
        {
            v1 = mFACTOR->GetRunSpeed();
            if ( mUTIL->Path(1, v2, v1, tTargetLocation) )
                mMYINFO->A002(tTargetLocation, 4, tTargetObjectIndex, 0, 0, 0, 0);
        }
    }
}

BOOL MAIN::ProcessForGetNPC2( void )
{
    if ( mUTIL->ReturnLengthXYZ(mPLAY->mNPC_OBJECT[mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectIndex].nAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 20.0f )
    {
        mMYINFO->A001();
        mNPCUI->InitForClickNPC( &mPLAY->mNPC_OBJECT[mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectIndex] );
    }
    return 1;
}

void MAIN::ProcessForGetMonster1( int tTargetObjectIndex, int tTargetObjectUniqueNumber )
{
    float v2; // [esp+0h] [ebp-38h]
    int v3; // [esp+8h] [ebp-30h]
    float v4; // [esp+10h] [ebp-28h]
    int i; // [esp+1Ch] [ebp-1Ch]
    float v6[3] = { 0 };
    float tTargetLocation[3] = { 0 };

    for ( i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || !mPLAY->CheckPossibleMonsterTarget(mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aSort) || mPLAY->mMONSTER_OBJECT[i].mIndex != tTargetObjectIndex || mPLAY->mMONSTER_OBJECT[i].mUniqueNumber != tTargetObjectUniqueNumber); ++i )
        ;
    if ( i != mPLAY->MAX_MONSTER_OBJECT )
    {
        v4 = mUTIL->ReturnLengthXYZ(mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
        if ( mFACTOR->GetAttackRadius(0) + mPLAY->mMONSTER_OBJECT[i].mRadiusForSize >= v4 )
        {
            v3 = rand() % 3;
            if ( v3 )
            {
                if ( v3 == 1 )
                {
                    mMYINFO->A006(mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation, 5, tTargetObjectIndex, tTargetObjectUniqueNumber, 0, 0, 0);
                }
                else if ( v3 == 2 )
                {
                    mMYINFO->A007(mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation, 5, tTargetObjectIndex, tTargetObjectUniqueNumber, 0, 0, 0);
                }
            }
            else
            {
                mMYINFO->A005(mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation, 5, tTargetObjectIndex, tTargetObjectUniqueNumber, 0, 0, 0);
            }
        }
        else
        {
            v6[0] = mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation[0];
            v6[1] = mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation[1];
            v6[2] = mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation[2];
            if ( !mUTIL->CheckJumpRunMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) )
            {
                v2 = mFACTOR->GetRunSpeed();
                if ( mUTIL->Path(1, v6, v2, tTargetLocation) )
                    mMYINFO->A002(tTargetLocation, 5, tTargetObjectIndex, tTargetObjectUniqueNumber, 0, 0, 0);
            }
        }
    }
}

BOOL MAIN::ProcessForGetMonster2( void )
{
    BOOL result = FALSE;
    int v1;
    float v2;
    int i;

    for ( i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || !mPLAY->CheckPossibleMonsterTarget(mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aSort) || mPLAY->mMONSTER_OBJECT[i].mIndex != mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectIndex || mPLAY->mMONSTER_OBJECT[i].mUniqueNumber != mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectUniqueNumber); ++i )
        ;
    if ( i == mPLAY->MAX_MONSTER_OBJECT )
        return 0;
    v2 = mUTIL->ReturnLengthXYZ(mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
    if ( mFACTOR->GetAttackRadius(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSkillNumber) + mPLAY->mMONSTER_OBJECT[i].mRadiusForSize < v2 )
        return 1;
    if ( mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSkillNumber )
        return ProcessForSkill2(mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation, &mPLAY->mAVATAR_OBJECT[0].mDATA.aAction);
    v1 = rand() % 3;
    if ( v1 )
    {
        if ( v1 == 1 )
        {
            mMYINFO->A006(mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation, 5, mPLAY->mMONSTER_OBJECT[i].mIndex, mPLAY->mMONSTER_OBJECT[i].mUniqueNumber, 0, 0, 0);
            result = 1;
        }
        else if ( v1 == 2 )
        {
            mMYINFO->A007(mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation, 5, mPLAY->mMONSTER_OBJECT[i].mIndex, mPLAY->mMONSTER_OBJECT[i].mUniqueNumber, 0, 0, 0);
            result = 1;
        }
    }
    else
    {
        mMYINFO->A005(mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation, 5, mPLAY->mMONSTER_OBJECT[i].mIndex, mPLAY->mMONSTER_OBJECT[i].mUniqueNumber, 0, 0, 0);
        result = 1;
    }
    return result;
}

void MAIN::ProcessForGetMonster3( void )
{
    float v0;
    int v1;
    float v2;
    int i;
    float v4[3] = {0};
    float tTargetLocation[3] = {0};

    for ( i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || !mPLAY->CheckPossibleMonsterTarget(mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aSort) || mPLAY->mMONSTER_OBJECT[i].mIndex != mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectIndex || mPLAY->mMONSTER_OBJECT[i].mUniqueNumber != mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectUniqueNumber); ++i )
        ;
    if ( i != mPLAY->MAX_MONSTER_OBJECT )
    {
        v2 = mUTIL->ReturnLengthXYZ(mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
        if ( mFACTOR->GetAttackRadius(0) + mPLAY->mMONSTER_OBJECT[i].mRadiusForSize >= v2 )
        {
            v1 = rand() % 3;
            if ( v1 )
            {
                if ( v1 == 1 )
                {
                    mMYINFO->A006(mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation, 5, mPLAY->mMONSTER_OBJECT[i].mIndex, mPLAY->mMONSTER_OBJECT[i].mUniqueNumber, 0, 0, 0);
                }
                else if ( v1 == 2 )
                {
                    mMYINFO->A007(mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation, 5, mPLAY->mMONSTER_OBJECT[i].mIndex, mPLAY->mMONSTER_OBJECT[i].mUniqueNumber, 0, 0, 0);
                }
            }
            else
            {
                mMYINFO->A005(mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation, 5, mPLAY->mMONSTER_OBJECT[i].mIndex, mPLAY->mMONSTER_OBJECT[i].mUniqueNumber, 0, 0, 0);
            }
        }
        else
        {
            v4[0] = mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation[0];
            v4[1] = mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation[1];
            v4[2] = mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation[2];
            if ( !mUTIL->CheckJumpRunMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) )
            {
                v0 = mFACTOR->GetRunSpeed();
                if ( mUTIL->Path(1, v4, v0, tTargetLocation) )
                    mMYINFO->A002(tTargetLocation, 5, mPLAY->mMONSTER_OBJECT[i].mIndex, mPLAY->mMONSTER_OBJECT[i].mUniqueNumber, 0, 0, 0);
            }
        }
    }
}

void MAIN::ProcessForGetItem1( int tTargetObjectIndex, int tTargetObjectUniqueNumber )
{
    float v5; // [esp+0h] [ebp-44h]
    int a6; // [esp+10h] [ebp-34h] BYREF
    int a8; // [esp+14h] [ebp-30h] BYREF
    int a7; // [esp+18h] [ebp-2Ch] BYREF
    int v12; // [esp+1Ch] [ebp-28h]
    int i; // [esp+20h] [ebp-24h]
    int a9; // [esp+24h] [ebp-20h] BYREF
    int v15; // [esp+28h] [ebp-1Ch]
    float v16[3] = { 0 };
    float tTargetLocation[3] = { 0 };

    for ( i = 0; i < mPLAY->MAX_ITEM_OBJECT && (!mPLAY->mITEM_OBJECT[i].mCheckValidState || mPLAY->mITEM_OBJECT[i].mServerIndex != tTargetObjectIndex || mPLAY->mITEM_OBJECT[i].mUniqueNumber != tTargetObjectUniqueNumber); ++i )
        ;
    if ( i != mPLAY->MAX_ITEM_OBJECT )
    {
        if ( !mPLAY->mITEM_OBJECT[i].CheckPossibleGetItem() )
        {
            mBASICUI->Insert1(115);
            return;
        }
        if ( mUTIL->ReturnLengthX_Z(mPLAY->mITEM_OBJECT[i].iLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 50.0f )
        {
            if ( mPLAY->mITEM_OBJECT[i].mITEM_INFO->iSort == 1 )
            {
                if ( mUTIL->CheckOverMaximum(mMYINFO->mUseAvatar.aMoney, mPLAY->mITEM_OBJECT[i].mDATA.iQuantity) )
                {
                    mBASICUI->Insert1(116);
                    return;
                }
                v15 = mPLAY->mITEM_OBJECT[i].mServerIndex;
                v12 = mPLAY->mITEM_OBJECT[i].mUniqueNumber;
                a6 = 0;
                a7 = 0;
                a8 = 0;
                a9 = 0;
            }
            else
            {
                v15 = mPLAY->mITEM_OBJECT[i].mServerIndex;
                v12 = mPLAY->mITEM_OBJECT[i].mUniqueNumber;
                mINVENUI->PutInventory1(-1, -1, mPLAY->mITEM_OBJECT[i].mDATA.iIndex, mPLAY->mITEM_OBJECT[i].mDATA.iQuantity, &a6, &a7, &a8, &a9, -1);
                if ( a6 == -1 )
                {
                    mBASICUI->Insert1(117);
                    return;
                }
            }
            if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
            {
                mPLAY->PROCESS_DATA_SEND_201(v15, v12, 0, a6, a7, a8, a9);
                mMYINFO->mCheckSendItemPacket = 1;
                mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
            }
        }
        else
        {
            v16[0] = mPLAY->mITEM_OBJECT[i].iLocation[0];
            v16[1] = mPLAY->mITEM_OBJECT[i].iLocation[1];
            v16[2] = mPLAY->mITEM_OBJECT[i].iLocation[2];
            if ( !mUTIL->CheckJumpRunMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) )
            {
                v5 = mFACTOR->GetRunSpeed();
                if ( mUTIL->Path(1, v16, v5, tTargetLocation) )
                    mMYINFO->A002(tTargetLocation, 6, tTargetObjectIndex, tTargetObjectUniqueNumber, 0, 0, 0);
            }
        }
    }
}

BOOL MAIN::ProcessForGetItem2( void )
{
    int a6; // [esp+8h] [ebp-1Ch] BYREF
    int a8; // [esp+Ch] [ebp-18h] BYREF
    int a7; // [esp+10h] [ebp-14h] BYREF
    int tIndex1; // [esp+14h] [ebp-10h]
    int i; // [esp+18h] [ebp-Ch]
    int a9; // [esp+1Ch] [ebp-8h] BYREF
    int tPage1; // [esp+20h] [ebp-4h]

    for ( i = 0; i < mPLAY->MAX_ITEM_OBJECT && (!mPLAY->mITEM_OBJECT[i].mCheckValidState || mPLAY->mITEM_OBJECT[i].mServerIndex != mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectIndex || mPLAY->mITEM_OBJECT[i].mUniqueNumber != mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectUniqueNumber); ++i )
        ;
    if ( i == mPLAY->MAX_ITEM_OBJECT )
        return 0;
    if ( !mPLAY->mITEM_OBJECT[i].CheckPossibleGetItem() )
        return 0;
    if ( mUTIL->ReturnLengthX_Z(mPLAY->mITEM_OBJECT[i].iLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) > 50.0f )
        return 1;
    if ( mPLAY->mITEM_OBJECT[i].mITEM_INFO->iSort == 1 )
    {
        if ( mUTIL->CheckOverMaximum(mMYINFO->mUseAvatar.aMoney, mPLAY->mITEM_OBJECT[i].mDATA.iQuantity) )
            return 0;
        tPage1 = mPLAY->mITEM_OBJECT[i].mServerIndex;
        tIndex1 = mPLAY->mITEM_OBJECT[i].mUniqueNumber;
        a6 = 0;
        a7 = 0;
        a8 = 0;
        a9 = 0;
    }
    else
    {
        tPage1 = mPLAY->mITEM_OBJECT[i].mServerIndex;
        tIndex1 = mPLAY->mITEM_OBJECT[i].mUniqueNumber;
        mINVENUI->PutInventory1(-1, -1, mPLAY->mITEM_OBJECT[i].mDATA.iIndex, mPLAY->mITEM_OBJECT[i].mDATA.iQuantity, &a6, &a7, &a8, &a9, -1);
        if ( a6 == -1 )
            return 0;
    }
    if ( mMYINFO->mMoveZoneState )
        return 0;
    if ( mMYINFO->mCheckSendItemPacket )
        return 0;
    mPLAY->PROCESS_DATA_SEND_201(tPage1, tIndex1, 0, a6, a7, a8, a9);
    mMYINFO->mCheckSendItemPacket = 1;
    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
    return 1;
}

void MAIN::ProcessForGetItem3( void )
{
    int tQuantity1;
    int a6; // [esp+8h] [ebp-24h] BYREF
    int a8; // [esp+Ch] [ebp-20h] BYREF
    int a7; // [esp+10h] [ebp-1Ch] BYREF
    int tIndex1; // [esp+14h] [ebp-18h]
    int i; // [esp+18h] [ebp-14h]
    int v10; // [esp+1Ch] [ebp-10h]
    int v11; // [esp+20h] [ebp-Ch]
    int a9; // [esp+24h] [ebp-8h] BYREF
    int tPage1; // [esp+28h] [ebp-4h]

    v10 = 0;
    v11 = 0;
    for ( i = 0; i < mPLAY->MAX_ITEM_OBJECT; ++i )
    {
        if ( mPLAY->mITEM_OBJECT[i].mCheckValidState && mUTIL->ReturnLengthXYZ(mPLAY->mITEM_OBJECT[i].iLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 50.0f && mPLAY->mITEM_OBJECT[i].CheckPossibleGetItem() && mPLAY->mITEM_OBJECT[i].mITEM_INFO->iSort == 1 )
        {
            if ( !mUTIL->CheckOverMaximum(mMYINFO->mUseAvatar.aMoney, mPLAY->mITEM_OBJECT[i].mDATA.iQuantity) )
            {
                tPage1 = mPLAY->mITEM_OBJECT[i].mServerIndex;
                tIndex1 = mPLAY->mITEM_OBJECT[i].mUniqueNumber;
                tQuantity1 = 0;
                a6 = 0;
                a7 = 0;
                a8 = 0;
                a9 = 0;
                break;
            }
            v10 = 1;
        }
    }
    if ( i < mPLAY->MAX_ITEM_OBJECT )
    {
        if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
        {
            mPLAY->PROCESS_DATA_SEND_201(tPage1, tIndex1, tQuantity1, a6, a7, a8, a9);
            mMYINFO->mCheckSendItemPacket = 1;
            mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        }
        return;
    }
    for ( i = 0; i < mPLAY->MAX_ITEM_OBJECT; ++i )
    {
        if ( mPLAY->mITEM_OBJECT[i].mCheckValidState && mUTIL->ReturnLengthXYZ(mPLAY->mITEM_OBJECT[i].iLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 50.0f && mPLAY->mITEM_OBJECT[i].CheckPossibleGetItem() && mPLAY->mITEM_OBJECT[i].mITEM_INFO->iSort != 1 && (mPLAY->mITEM_OBJECT[i].mITEM_INFO->iType == 5 || mPLAY->mITEM_OBJECT[i].mITEM_INFO->iType == 6) )
        {
            tPage1 = mPLAY->mITEM_OBJECT[i].mServerIndex;
            tIndex1 = mPLAY->mITEM_OBJECT[i].mUniqueNumber;
            tQuantity1 = 0;
            mINVENUI->PutInventory1(-1, -1, mPLAY->mITEM_OBJECT[i].mDATA.iIndex, mPLAY->mITEM_OBJECT[i].mDATA.iQuantity, &a6, &a7, &a8, &a9, -1);
            if ( a6 != -1 )
                break;
            v11 = 1;
        }
    }
    if ( i < mPLAY->MAX_ITEM_OBJECT )
    {
        if ( mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket )
            return;
        goto LABEL_96;
    }
    for ( i = 0; i < mPLAY->MAX_ITEM_OBJECT; ++i )
    {
        if ( mPLAY->mITEM_OBJECT[i].mCheckValidState && mUTIL->ReturnLengthXYZ(mPLAY->mITEM_OBJECT[i].iLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 50.0f && mPLAY->mITEM_OBJECT[i].CheckPossibleGetItem() && mPLAY->mITEM_OBJECT[i].mITEM_INFO->iSort != 1 && mPLAY->mITEM_OBJECT[i].mITEM_INFO->iType == 4 )
        {
            tPage1 = mPLAY->mITEM_OBJECT[i].mServerIndex;
            tIndex1 = mPLAY->mITEM_OBJECT[i].mUniqueNumber;
            tQuantity1 = 0;
            mINVENUI->PutInventory1(-1, -1, mPLAY->mITEM_OBJECT[i].mDATA.iIndex, mPLAY->mITEM_OBJECT[i].mDATA.iQuantity, &a6, &a7, &a8, &a9, -1);
            if ( a6 != -1 )
                break;
            v11 = 1;
        }
    }
    if ( i < mPLAY->MAX_ITEM_OBJECT )
    {
        if ( mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket )
            return;
        goto LABEL_96;
    }
    for ( i = 0; i < mPLAY->MAX_ITEM_OBJECT; ++i )
    {
        if ( mPLAY->mITEM_OBJECT[i].mCheckValidState && mUTIL->ReturnLengthXYZ(mPLAY->mITEM_OBJECT[i].iLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 50.0f && mPLAY->mITEM_OBJECT[i].CheckPossibleGetItem() && mPLAY->mITEM_OBJECT[i].mITEM_INFO->iSort != 1 && mPLAY->mITEM_OBJECT[i].mITEM_INFO->iType == 3 )
        {
            tPage1 = mPLAY->mITEM_OBJECT[i].mServerIndex;
            tIndex1 = mPLAY->mITEM_OBJECT[i].mUniqueNumber;
            tQuantity1 = 0;
            mINVENUI->PutInventory1(-1, -1, mPLAY->mITEM_OBJECT[i].mDATA.iIndex, mPLAY->mITEM_OBJECT[i].mDATA.iQuantity, &a6, &a7, &a8, &a9, -1);
            if ( a6 != -1 )
                break;
            v11 = 1;
        }
    }
    if ( i < mPLAY->MAX_ITEM_OBJECT )
    {
        if ( mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket )
            return;
        goto LABEL_96;
    }
    for ( i = 0; i < mPLAY->MAX_ITEM_OBJECT; ++i )
    {
        if ( mPLAY->mITEM_OBJECT[i].mCheckValidState && mUTIL->ReturnLengthXYZ(mPLAY->mITEM_OBJECT[i].iLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 50.0f && mPLAY->mITEM_OBJECT[i].CheckPossibleGetItem() && mPLAY->mITEM_OBJECT[i].mITEM_INFO->iSort != 1 && mPLAY->mITEM_OBJECT[i].mITEM_INFO->iType == 2 )
        {
            tPage1 = mPLAY->mITEM_OBJECT[i].mServerIndex;
            tIndex1 = mPLAY->mITEM_OBJECT[i].mUniqueNumber;
            tQuantity1 = 0;
            mINVENUI->PutInventory1(-1, -1, mPLAY->mITEM_OBJECT[i].mDATA.iIndex, mPLAY->mITEM_OBJECT[i].mDATA.iQuantity, &a6, &a7, &a8, &a9, -1);
            if ( a6 != -1 )
                break;
            v11 = 1;
        }
    }
    if ( i < mPLAY->MAX_ITEM_OBJECT )
    {
        if ( mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket )
            return;
        goto LABEL_96;
    }
    for ( i = 0; i < mPLAY->MAX_ITEM_OBJECT; ++i )
    {
        if ( mPLAY->mITEM_OBJECT[i].mCheckValidState && mUTIL->ReturnLengthXYZ(mPLAY->mITEM_OBJECT[i].iLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 50.0f && mPLAY->mITEM_OBJECT[i].CheckPossibleGetItem() && mPLAY->mITEM_OBJECT[i].mITEM_INFO->iSort != 1 && mPLAY->mITEM_OBJECT[i].mITEM_INFO->iType == 1 )
        {
            tPage1 = mPLAY->mITEM_OBJECT[i].mServerIndex;
            tIndex1 = mPLAY->mITEM_OBJECT[i].mUniqueNumber;
            tQuantity1 = 0;
            mINVENUI->PutInventory1(-1, -1, mPLAY->mITEM_OBJECT[i].mDATA.iIndex, mPLAY->mITEM_OBJECT[i].mDATA.iQuantity, &a6, &a7, &a8, &a9, -1);
            if ( a6 != -1 )
                break;
            v11 = 1;
        }
    }
    if ( i < mPLAY->MAX_ITEM_OBJECT )
    {
        if ( mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket )
            return;
LABEL_96:
        mPLAY->PROCESS_DATA_SEND_201(tPage1, tIndex1, tQuantity1, a6, a7, a8, a9);
        mMYINFO->mCheckSendItemPacket = 1;
        mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
        return;
    }
    if ( v10 == 1 || v11 == 1 )
    {
        if ( v10 == 1 )
            mBASICUI->Insert1(116);
        else
            mBASICUI->Insert1(117);
    }
    else
    {
        mBASICUI->Insert1(632);
    }
}

void MAIN::ProcessForGetItem4( void )
{
    int tQuantity1; // [esp+4h] [ebp-24h]
    int a6; // [esp+8h] [ebp-20h] BYREF
    int a8; // [esp+Ch] [ebp-1Ch] BYREF
    int a7; // [esp+10h] [ebp-18h] BYREF
    int tIndex1; // [esp+14h] [ebp-14h]
    int i; // [esp+18h] [ebp-10h]
    ITEM_INFO *v6; // [esp+1Ch] [ebp-Ch]
    int a9; // [esp+20h] [ebp-8h] BYREF
    int tPage1; // [esp+24h] [ebp-4h]

    if ( mMYINFO->mUseAvatar.aEquip[8][0] >= 1 )
    {
        v6 = mITEM->Search(mMYINFO->mUseAvatar.aEquip[8][0]);
        if ( v6 )
        {
            if ( v6->iSort != 22 || mPET->ReturnGrowPercent(mMYINFO->mUseAvatar.aEquip[8][0], mMYINFO->mUseAvatar.aEquip[8][2]) >= 100.0f && mMYINFO->mUseAvatar.aEquip[8][1] >= 1 )
            {
                for ( i = 0; i < mPLAY->MAX_ITEM_OBJECT; ++i )
                {
                    if ( mPLAY->mITEM_OBJECT[i].mCheckValidState && mUTIL->ReturnLengthXYZ(mPLAY->mITEM_OBJECT[i].iLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 50.0f && mPLAY->mITEM_OBJECT[i].CheckPossibleGetItem() )
                    {
                        if ( mPLAY->mITEM_OBJECT[i].mITEM_INFO->iSort == 1 )
                        {
                            if ( !mUTIL->CheckOverMaximum(mMYINFO->mUseAvatar.aMoney, mPLAY->mITEM_OBJECT[i].mDATA.iQuantity) )
                            {
                                tPage1 = mPLAY->mITEM_OBJECT[i].mServerIndex;
                                tIndex1 = mPLAY->mITEM_OBJECT[i].mUniqueNumber;
                                tQuantity1 = 0;
                                a6 = 0;
                                a7 = 0;
                                a8 = 0;
                                a9 = 0;
                                break;
                            }
                        }
                        else if ( mPLAY->mITEM_OBJECT[i].mITEM_INFO->iIndex != 1401 && mPLAY->mITEM_OBJECT[i].mITEM_INFO->iIndex != 2132 && mPLAY->mITEM_OBJECT[i].mITEM_INFO->iIndex != 1401 )
                        {
                            if ( (mPLAY->mITEM_OBJECT[i].mITEM_INFO->iType == 3 || mPLAY->mITEM_OBJECT[i].mITEM_INFO->iType == 4) && mUTIL->AutoPatSort(mMYINFO->mUseAvatar.aEquip[8][0]) == 1 )
                            {
                                tPage1 = mPLAY->mITEM_OBJECT[i].mServerIndex;
                                tIndex1 = mPLAY->mITEM_OBJECT[i].mUniqueNumber;
                                tQuantity1 = 0;
                                mINVENUI->PutInventory1(-1, -1, mPLAY->mITEM_OBJECT[i].mDATA.iIndex, mPLAY->mITEM_OBJECT[i].mDATA.iQuantity, &a6, &a7, &a8, &a9, -1);
                                if ( a6 != -1 )
                                    break;
                            }
                            else if ( mPLAY->mITEM_OBJECT[i].mITEM_INFO->iType == 4 && mUTIL->AutoPatSort(mMYINFO->mUseAvatar.aEquip[8][0]) == 2 )
                            {
                                tPage1 = mPLAY->mITEM_OBJECT[i].mServerIndex;
                                tIndex1 = mPLAY->mITEM_OBJECT[i].mUniqueNumber;
                                tQuantity1 = 0;
                                mINVENUI->PutInventory1(-1, -1, mPLAY->mITEM_OBJECT[i].mDATA.iIndex, mPLAY->mITEM_OBJECT[i].mDATA.iQuantity, &a6, &a7, &a8, &a9, -1);
                                if ( a6 != -1 )
                                    break;
                            }
                        }
                    }
                }
                if ( i != mPLAY->MAX_ITEM_OBJECT && !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
                {
                    mPLAY->PROCESS_DATA_SEND_201(tPage1, tIndex1, tQuantity1, a6, a7, a8, a9);
                    mMYINFO->mCheckSendItemPacket = 1;
                    mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                }
            }
        }
    }
}

BOOL MAIN::CheckForInventory( void )
{
    return mCHOICEUI->cType != 1 || !mCHOICEUI->mActive;
}

void MAIN::ProcessForGetDeputyPShop1( int tTargetObjectIndex )
{
    float tLocation[3] = {0};
    float tTargetLocation[3] = {0};

    if ( mUTIL->ReturnLengthXYZ(mPLAY->mDEPUTY_PSHOP[tTargetObjectIndex].mInfo.pLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 20.0f )
    {
        if ( !mMYINFO->mCheckSendActionPacket && mPLAY->CheckPossibleChangeAction() )
        {
            mMYINFO->A001();
            if ( !strcmp(mPLAY->mDEPUTY_PSHOP[tTargetObjectIndex].mInfo.pName, mPLAY->mAVATAR_OBJECT[0].mDATA.aName) )
                mPSHOPUI->Set(4, mPLAY->mDEPUTY_PSHOP[tTargetObjectIndex].mInfo.pName, mPLAY->mDEPUTY_PSHOP[tTargetObjectIndex].mUniqueNumber);
            else
                mPSHOPUI->Set(5, mPLAY->mDEPUTY_PSHOP[tTargetObjectIndex].mInfo.pName, mPLAY->mDEPUTY_PSHOP[tTargetObjectIndex].mUniqueNumber);
        }
    }
    else
    {
        tLocation[0] = mPLAY->mDEPUTY_PSHOP[tTargetObjectIndex].mInfo.pLocation[0];
        tLocation[1] = mPLAY->mDEPUTY_PSHOP[tTargetObjectIndex].mInfo.pLocation[1];
        tLocation[2] = mPLAY->mDEPUTY_PSHOP[tTargetObjectIndex].mInfo.pLocation[2];
        if ( !mUTIL->CheckJumpRunMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) )
        {
            if ( mUTIL->Path(1, tLocation, mFACTOR->GetRunSpeed(), tTargetLocation) )
                mMYINFO->A002(tTargetLocation, 4, tTargetObjectIndex, 0, 0, 0, 0);
        }
    }
}

BOOL MAIN::ProcessForGetDeputyPShop2( void )
{
    if ( mUTIL->ReturnLengthXYZ(mPLAY->mDEPUTY_PSHOP[mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectIndex].mInfo.pLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) > 20.0f )
        return 1;
    mMYINFO->A001();
    if ( !strcmp(mPLAY->mDEPUTY_PSHOP[mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectIndex].mInfo.pName, mPLAY->mAVATAR_OBJECT[0].mDATA.aName) )
        mPSHOPUI->Set(4, mPLAY->mDEPUTY_PSHOP[mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectIndex].mInfo.pName, mPLAY->mDEPUTY_PSHOP[mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectIndex].mUniqueNumber);
    else
        mPSHOPUI->Set(5, mPLAY->mDEPUTY_PSHOP[mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectIndex].mInfo.pName, mPLAY->mDEPUTY_PSHOP[mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aTargetObjectIndex].mUniqueNumber);
    return 1;
}

int strcmp(char party_member[MAX_PARTY_AVATAR_NUM][MAX_AVATAR_NAME_LENGTH], const char* str2)
{
    return ::strcmp(&party_member[0][0], str2);
}

//enum EACTION_SORT : int
//{
//    E00_RESPAWN = 0,
//    E01_IDLE = 1,
//
//    E30_RECOVER_FULL = 30,//Skill Id[1,20,39]
//    E30_RUN = 32,//Skill Id[2,21,40]
//    E32_JUMP = 32,//Skill Id[3,22,41]
//    E38_STUN_ATK = 38,//Skill Id[4,23,42]
//    E39_STUN_DEF = 39,//Skill Id[5,24,43]
//    E40_CHARGE = 40,//Skill Id[6,25,44]
//    E41_BUFF1 = 41,//Skill Id[7,26,45,139,142,143,146,147,150] - Buff1
//    E42_ATK1_TYPE1 = 42,//Skill Id[8,27,46] 1st - 1HIT CRIT - Sword,Katana,L.Blade
//    E43_ATK2_TYPE1 = 43,//Skill Id[9,28,47] 2nd - 3HIT - Sword,Katana,L.Blade
//    E44_ATK3_TYPE1 = 44,//Skill Id[10,29,48,(140,144,148)] 3rd - AOE - Sword,Katana,L.Blade
//    E45_ATK4_TYPE1 = 45,//Skill Id[58,64,70] 4th - 1HIT CRIT - Sword,Katana,L.Blade
//    E46_ATK5_TYPE1 = 46,//Skill Id[59,65,71] 5th - 3HIT - Sword,Katana,L.Blade
//    E69_ATK6_TYPE1 = 69,//Skill Id[85,91,97] 6th - 1HIT CRIT - Sword,Katana,L.Blade
//    E70_ATK7_TYPE1 = 70,//Skill Id[86,92,98] 7th - 3HIT - Sword,Katana,L.Blade
//    E81_ATK8_TYPE1 = 81,//Skill Id[112,115,118,(141,145,149)] 8th - AOE CRIT - Sword,Katana,L.Blade
//    E85_ATK9_TYPE1 = 85,//Skill Id[121,127,133] 9th - 1HIT CRIT - Sword,Katana,L.Blade
//    E86_ATK10_TYPE1 = 86,//Skill Id[122,128,134] 10th - 3HIT - Sword,Katana,L.Blade
//    
//    E48_ATK1_TYPE2 = 48,//Skill Id[12,31,50] 1st - 1HIT CRIT - Blade,DB.Blade,L.Spear
//    E49_ATK2_TYPE2 = 49,//Skill Id[13,32,51] 2nd - 3HIT - Blade,DB.Blade,L.Spear
//    E50_ATK3_TYPE2 = 50,//Skill Id[14,33,52,(140,144,148)] 3rd - AOE - Blade,DB.Blade,L.Spear
//    E51_ATK4_TYPE2 = 51,//Skill Id[60,66,72] 4th - 1HIT CRIT - Blade,DB.Blade,L.Spear
//    E52_ATK5_TYPE2 = 52,//Skill Id[61,67,73] 5th - 3HIT - Blade,DB.Blade,L.Spear
//    E71_ATK6_TYPE2 = 71,//Skill Id[87,93,99] 6th - 1HIT CRIT - Blade,DB.Blade,L.Spear
//    E72_ATK7_TYPE2 = 72,//Skill Id[88,94,100] 7th - 3HIT - Blade,DB.Blade,L.Spear
//    E82_ATK8_TYPE2 = 82,//Skill Id[113,116,119,(141,145,149)] 8th - AOE CRIT - Blade,DB.Blade,L.Spear
//    E87_ATK9_TYPE2 = 87,//Skill Id[123,129,135] 9th - 1HIT CRIT - Blade,DB.Blade,L.Spear
//    E88_ATK10_TYPE2 = 88,//Skill Id[124,130,136] 10th - 3HIT - Blade,DB.Blade,L.Spear
//
//    E54_ATK1_TYPE3 = 54,//Skill Id[16,35,54] 1st - 1HIT CRIT - Marble,Lute,Scepter
//    E55_ATK2_TYPE3 = 55,//Skill Id[17,36,55] 2nd - 3HIT - Marble,Lute,Scepter
//    E56_ATK3_TYPE3 = 56,//Skill Id[18,37,56,(140,144,148)] 3rd - AOE - Marble,Lute,Scepter
//    E57_ATK4_TYPE3 = 57,//Skill Id[62,68,74] 4th - 1HIT CRIT - Marble,Lute,Scepter
//    E58_ATK5_TYPE3 = 58,//Skill Id[63,69,75] 5th - 3HIT - Marble,Lute,Scepter
//    E73_ATK6_TYPE3 = 73,//Skill Id[89,95,101] 6th - 1HIT CRIT - Marble,Lute,Scepter
//    E74_ATK7_TYPE3 = 74,//Skill Id[90,96,102] 7th - 3HIT - Marble,Lute,Scepter
//    E83_ATK8_TYPE3 = 83,//Skill Id[114,117,120,(141,145,149)] 8th - AOE CRIT - Marble,Lute,Scepter
//    E89_ATK9_TYPE3 = 89,//Skill Id[125,131,137] 9th - 1HIT CRIT - Marble,Lute,Scepter
//    E90_ATK10_TYPE3 = 90,//Skill Id[126,132,138] 10th - 3HIT - Marble,Lute,Scepter
//
//    E60_BUFF_DEF = 60,//Skill Id[11,30,49] - Defense up buff
//    E60_BUFF_ATK = 61,//Skill Id[15,34,53] - Attack up buff
//    E62_BUFF_MOVE_DODGE = 62,//Skill Id[19,38,57] - Movement speed & Dodge up
//    E63_PARTY_SKILL = 63,//Skill Id[76,77,78,79,80,81] - Party Skill
//
//    E76_BUFF_EHN = 75,//Skill Id[103,104,105] - Extreme Bullet Proof,Heavenly Backdraft,Nirvana Soul Blast
//    E76_RECOVER_TARGET_HP_MP = 76,//Skill Id[106,107,108,109,110,111] - Recover target hp/mp
//
//    /*
//    case 140:
//    case 144:
//    case 148:
//        switch ( mFACTOR->GetWeaponClass2(mPLAY->mAVATAR_OBJECT[0].mDATA.aEquipForView) )
//        {
//            case 1: sort = 44; break;
//            case 2: sort = 50; break;
//            case 3: sort = 56; break;
//        }
//        return 1;
//    case 141:
//    case 145:
//    case 149:
//        switch ( mFACTOR->GetWeaponClass2(mPLAY->mAVATAR_OBJECT[0].mDATA.aEquipForView) )
//        {
//            case 1: sort = 81; break;
//            case 2: sort = 82; break;
//            case 3: sort = 83; break;
//        }        
//    */
//
//};

BOOL MAIN::ProcessForSkill1( int hIndex, int tX, int tY, BOOL tShowMessage, int tBotSkillType )
{
    BOOL result = FALSE;
    int tAtkRadius;
    float fFastRunSpeed;
    float fRunSpeed;
    float fLengthXYZ;
    int sIndex = 0, sPoint = 0, tSkillGradeNum2 = 0, tCostMP = 0, tReduceMana = 0;
    ITEM_INFO* iItemInfo;
    SKILL_INFO* sSkillInfo;
    float tLoc[3] = {0};
    int tIndex;
    int tTrisIndex; 
    float tCoord[3] = {0};
    float v135 = 4.5f;
    float tTargetLocation[3] = {0};

    if (mMYINFO->mCheckSendActionPacket || !mPLAY->CheckPossibleChangeAction())
        return 0;

    sIndex = 0;
    mMYINFO->mHotKeyIndex = hIndex;
    if (mMYINFO->mHotKeyIndex >= 0)
    {
    }
    else if (mMYINFO->mHotKeyIndex != -1)
    {
        mMYINFO->mHotKeyIndex = -1;
    }
    if (tBotSkillType == 0)
    {
        sIndex = mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][hIndex][0];
        sPoint = mMYINFO->mUseAvatar.aHotKey[mMYINFO->mHotKeyPage][hIndex][1];
        tSkillGradeNum2 = mFACTOR->GetBonusSkillValue(sIndex);
    }
    else if (tBotSkillType == 1)
    {
        sIndex = mMYINFO->mUseAvatar.aAutoHunt.attack_type[1][0];
        sPoint = mMYINFO->mUseAvatar.aAutoHunt.attack_type[1][1];
        tSkillGradeNum2 = mFACTOR->GetBonusSkillValue(sIndex);
    }
    else if (tBotSkillType == 2)
    {
        sIndex = mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][0];
        sPoint = mMYINFO->mUseAvatar.aAutoHunt.attack_type[0][1];
        tSkillGradeNum2 = mFACTOR->GetBonusSkillValue(sIndex);
    }

    sSkillInfo = mSKILL->Search(sIndex);
    if (!sSkillInfo)
        return 0;

    if ((mMYINFO->mPresentZoneNumber == 88 || mMYINFO->mPresentZoneNumber == 54) && (sSkillInfo->sAttackType == 4 || sSkillInfo->sAttackType == 5 || sSkillInfo->sIndex == 78))
    {
        mBASICUI->Insert1(mMESSAGE->Return(1920));
        return 0;
    }
    if (sSkillInfo->sTribeInfo[0] != 1 && sSkillInfo->sTribeInfo[0] - 2 != mMYINFO->mUseAvatar.aPreviousTribe)
    {
        if (tShowMessage)
        {
            mBASICUI->Insert1(mMESSAGE->Return(145));
        }
        return 0;
    }
    if (sSkillInfo->sTribeInfo[1] != 1)
    {
        iItemInfo = mITEM->Search(mMYINFO->mUseAvatar.aEquip[7][0]);
        if (!iItemInfo)
            return 0;
        if (sSkillInfo->sTribeInfo[1] != iItemInfo->iSort - 11)
        {
            if (tShowMessage)
            {
                mBASICUI->Insert1(mMESSAGE->Return(146));
            }
            return 0;
        }
    }
    tCostMP = (int)mSKILL->ReturnSkillValue(sSkillInfo->sIndex, sPoint, 1);
    tReduceMana = mFACTOR->GetReduceManaRatio();
    if (tReduceMana > 0)
        tCostMP -= tReduceMana * tCostMP / 100;
    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue < tCostMP)
    {
        if (tShowMessage)
        {
            mBASICUI->Insert1(mMESSAGE->Return(147));
        }
        if (mMYINFO->mUseAvatar.aAutoState == 1)
        {
            mBASICUI->Insert1(mMESSAGE->Return(147));
        }
        return 0;
    }
    switch (sIndex)
    {
    case 140:
    case 141:
    case 144:
    case 145:
    case 148:
    case 149:
        if (mMYINFO->mUseAvatar.aUniqueSkillBuffTime <= 0)
            break;
        mBASICUI->Insert1(mMESSAGE->Return(2397));
        return 0;
    }
    switch (sIndex)
    {
    case 1:
    case 20:
    case 39:
        return mMYINFO->A030(tTargetLocation, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2);
    case 2:
    case 21:
    case 40:
        if (mUTIL->CheckJumpRunMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
            return 0;
        if (!mGDATA->mZONE.mRANGE1.ScreenCoordToWorldCoord( tX, tY, &tTrisIndex, tCoord, 0))
            return 0;
        fFastRunSpeed = mFACTOR->GetFastRunSpeed(sIndex, tSkillGradeNum2 + sPoint);
        if ( !mUTIL->Path(1, tCoord, fFastRunSpeed, tTargetLocation) )
            return 0;
        if ( !mMYINFO->A032(tTargetLocation, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2) )
            return 0;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
        return 1;
    case 3:
    case 22:
    case 41:
        if (!mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalNumber || mPLAY->mAVATAR_OBJECT[0].mDATA.aAnimalAbsorbState)
        {
            if (mZONEMAININFO->CheckPossibleJumpRun())
            {
                if (mGDATA->mZONE.mRANGE2.ScreenCoordToWorldCoord( tX, tY, &tTrisIndex, tCoord, 1))
                {
                    if (mUTIL->ReturnLengthXYZ(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation, tCoord) >= 10.0f)
                    {
                        fLengthXYZ = mUTIL->ReturnLengthXYZ(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation, tCoord);
                        if (mSKILL->ReturnSkillValue(sIndex, tSkillGradeNum2 + sPoint, 6) >= fLengthXYZ)
                        {
                            if (mUTIL->Collision(tCoord))
                            {
                                if (tShowMessage)
                                {
                                    mBASICUI->Insert1(mMESSAGE->Return(733));
                                }
                            }
                            else if (mMYINFO->A033(tCoord, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2))
                            {
                                mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                                result = 1;
                            }
                        }
                        else
                        {
                            if (tShowMessage)
                            {
                                mBASICUI->Insert1(mMESSAGE->Return(250));
                            }
                        }
                    }
                    else
                    {
                        if (tShowMessage)
                        {
                            mBASICUI->Insert1(mMESSAGE->Return(249));
                        }
                    }
                }
                else if (mGDATA->mZONE.mRANGE1.ScreenCoordToWorldCoord( tX, tY, &tTrisIndex, tCoord, 1))
                {
                    if (mUTIL->ReturnLengthXYZ(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation, tCoord) >= 10.0f)
                    {
                        fLengthXYZ = mUTIL->ReturnLengthXYZ(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation, tCoord);
                        if (mSKILL->ReturnSkillValue(sIndex, tSkillGradeNum2 + sPoint, 6) >= fLengthXYZ)
                        {
                            if (mUTIL->Collision(tCoord))
                            {
                                if (tShowMessage)
                                {
                                    mBASICUI->Insert1(mMESSAGE->Return(733));
                                }
                            }
                            else if (mMYINFO->A033(tCoord, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2))
                            {
                                mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                                result = 1;
                            }
                        }
                        else
                        {
                            if (tShowMessage)
                            {
                                mBASICUI->Insert1(mMESSAGE->Return(250));
                            }
                        }
                    }
                    else
                    {
                        if (tShowMessage)
                        {
                            mBASICUI->Insert1(mMESSAGE->Return(249));
                        }
                    }
                }
                else
                {
                    mBASICUI->Insert1(mMESSAGE->Return(248));
                }
            }
            else
            {
                if (tShowMessage)
                {
                    mBASICUI->Insert1(mMESSAGE->Return(247));
                }
            }
        }
        else
        {
            mBASICUI->Insert1(mMESSAGE->Return(1186));
        }
        return result;
    case 4:
    case 23:
    case 42:
        if (mZONEMAININFO->CheckLevelBattleZoneNumber2() || mZONEMAININFO->Check267TypeZoneNumber2() || mMYINFO->mUseAvatar.aLevel1 >= 70)
        {
            if (mMYINFO->mPresentZoneNumber == 234 || mMYINFO->mPresentZoneNumber == 235 || mMYINFO->mPresentZoneNumber == 236 || mMYINFO->mPresentZoneNumber == 237 || mMYINFO->mPresentZoneNumber == 238 || mMYINFO->mPresentZoneNumber == 239 || mMYINFO->mPresentZoneNumber == 240)
            {
                mBASICUI->Insert1(mMESSAGE->Return(1212));
            }
            else if (mMYINFO->mSelectObjSort)
            {
                if (mMYINFO->mSelectObjSort > 1 && mMYINFO->mSelectObjSort <= 3)
                {
                    for (tIndex = 1; tIndex < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[tIndex].mCheckValidState || !mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aVisibleState || mPLAY->mAVATAR_OBJECT[tIndex].mServerIndex != mMYINFO->mSelectObjIndex || mPLAY->mAVATAR_OBJECT[tIndex].mUniqueNumber != mMYINFO->mSelectObjUniqueNumber); ++tIndex)
                        ;
                    if (tIndex == mPLAY->MAX_AVATAR_OBJECT)
                    {
                        if (tShowMessage)
                        {
                            mBASICUI->Insert1(mMESSAGE->Return(457));
                        }
                    }
                    else if (mPLAY->CheckPossibleAvatarTarget(mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aAction.aSort))
                    {
                        tLoc[0] = mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aAction.aLocation[0];
                        tLoc[1] = mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aAction.aLocation[1];
                        tLoc[2] = mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aAction.aLocation[2];
                        fLengthXYZ = mUTIL->ReturnLengthXYZ(tLoc, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
                        tAtkRadius = mFACTOR->GetAttackRadius(sIndex);
                        if (tAtkRadius + v135 >= fLengthXYZ)
                        {
                            if (mMYINFO->A038(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                            {
                                mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                                result = 1;
                            }
                        }
                        else
                        {
                            tCoord[0] = tLoc[0];
                            tCoord[1] = tLoc[1];
                            tCoord[2] = tLoc[2];
                            if (!mUTIL->CheckJumpRunMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
                            {
                                fRunSpeed = mFACTOR->GetRunSpeed();
                                if (mUTIL->Path(1, tCoord, fRunSpeed, tTargetLocation))
                                    goto LABEL_421;
                            }
                        }
                    }
                    else
                    {
                        if (tShowMessage)
                        {
                            mBASICUI->Insert1(mMESSAGE->Return(458));
                        }
                    }
                }
                else
                {
                    if (tShowMessage)
                    {
                        mBASICUI->Insert1(mMESSAGE->Return(138));
                    }
                }
            }
            else
            {
                if (tShowMessage)
                {
                    mBASICUI->Insert1(mMESSAGE->Return(456));
                }
            }
        }
        else
        {
            mBASICUI->Insert1(mMESSAGE->Return(1146));
        }
        return result;
    case 5:
    case 24:
    case 43:
        if (!mZONEMAININFO->CheckLevelBattleZoneNumber2() && !mZONEMAININFO->Check267TypeZoneNumber2() && mMYINFO->mUseAvatar.aLevel1 < 70)
        {
            mBASICUI->Insert1(mMESSAGE->Return(1147));
            return 0;
        }
        for( tIndex = 1; tIndex < mPLAY->MAX_AVATAR_OBJECT; tIndex++ )
        {
            if ( mPLAY->mAVATAR_OBJECT[tIndex].mCheckValidState && mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aVisibleState )
            {
                BOOL tChecked = FALSE;
                if (mMYINFO->mPresentZoneNumber == 270 || mMYINFO->mPresentZoneNumber == 271 || mMYINFO->mPresentZoneNumber == 272 || mMYINFO->mPresentZoneNumber == 273 || mMYINFO->mPresentZoneNumber == 274)
                {
                    if (mPLAY->mAVATAR_OBJECT[0].mDATA.aBattleTeam == mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aBattleTeam)
                        tChecked = TRUE;
                }
                else if (mMYINFO->mPresentZoneNumber == 291 || mMYINFO->mPresentZoneNumber == 138 || mMYINFO->mPresentZoneNumber == 139 || mMYINFO->mPresentZoneNumber == 165 || mMYINFO->mPresentZoneNumber == 166)
                {
                    if (strcmp(mMYINFO->mUseAvatar.aGuildName, mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aGuildName))
                        tChecked = TRUE;
                }
                else if (mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aTribe == mMYINFO->mUseAvatar.aTribe || mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aTribe == mPLAY->ReturnAllianceTribe(mMYINFO->mUseAvatar.aTribe))
                {
                    tChecked = TRUE;
                }
                if (tChecked)
                {
                    if (mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aAction.aSort == 11)
                    {
                        fLengthXYZ = mUTIL->ReturnLengthXYZ(mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
                        if (mFACTOR->GetAttackRadius(sIndex) + v135 > fLengthXYZ)
                            break;
                    }
                }
            }
        }
        if (tIndex == mPLAY->MAX_AVATAR_OBJECT)
        {
            if (tShowMessage)
            {
                mBASICUI->Insert1(mMESSAGE->Return(459));
            }
        }
        else if (mMYINFO->A039(mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aAction.aLocation, 2, mPLAY->mAVATAR_OBJECT[tIndex].mServerIndex, mPLAY->mAVATAR_OBJECT[tIndex].mUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
            result = 1;
        }
        return result;
    case 6:
    case 25:
    case 44:
        if (!mMYINFO->A040(tTargetLocation, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2))
            return 0;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
        return 1;
    case 7:
    case 26:
    case 45:
    case 139:
    case 142:
    case 143:
    case 146:
    case 147:
    case 150:
        if (!mMYINFO->A041(tTargetLocation, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2))
            return 0;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
        return 1;
    case 8:
    case 9:
    case 12:
    case 13:
    case 16:
    case 17:
    case 27:
    case 28:
    case 31:
    case 32:
    case 35:
    case 36:
    case 46:
    case 47:
    case 50:
    case 51:
    case 54:
    case 55:
    case 58:
    case 59:
    case 60:
    case 61:
    case 62:
    case 63:
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
    case 74:
    case 75:
    case 85:
    case 86:
    case 87:
    case 88:
    case 89:
    case 90:
    case 91:
    case 92:
    case 93:
    case 94:
    case 95:
    case 96:
    case 97:
    case 98:
    case 99:
    case 100:
    case 101:
    case 102:
    case 121:
    case 122:
    case 123:
    case 124:
    case 125:
    case 126:
    case 127:
    case 128:
    case 129:
    case 130:
    case 131:
    case 132:
    case 133:
    case 134:
    case 135:
    case 136:
    case 137:
    case 138:
        switch (mMYINFO->mSelectObjSort)
        {
        case 0:
            if (tShowMessage)
            {
                mBASICUI->Insert1(mMESSAGE->Return(148));
            }
            break;
        case 2:
        case 3:
            for (tIndex = 1; tIndex < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[tIndex].mCheckValidState || !mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aVisibleState || mPLAY->mAVATAR_OBJECT[tIndex].mServerIndex != mMYINFO->mSelectObjIndex || mPLAY->mAVATAR_OBJECT[tIndex].mUniqueNumber != mMYINFO->mSelectObjUniqueNumber); ++tIndex)
                ;
            if (tIndex == mPLAY->MAX_AVATAR_OBJECT)
            {
                if (tShowMessage)
                {
                    mBASICUI->Insert1(mMESSAGE->Return(150));
                }
            }
            else
            {
                if (mPLAY->CheckPossibleAvatarTarget(mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aAction.aSort))
                {
                    tLoc[0] = mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aAction.aLocation[0];
                    tLoc[1] = mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aAction.aLocation[1];
                    tLoc[2] = mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aAction.aLocation[2];
                    goto LABEL_240;
                }
                if (tShowMessage)
                {
                    mBASICUI->Insert1(mMESSAGE->Return(151));
                }
            }
            break;
        case 5:
            for (tIndex = 0; tIndex < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[tIndex].mCheckValidState || mPLAY->mMONSTER_OBJECT[tIndex].mIndex != mMYINFO->mSelectObjIndex || mPLAY->mMONSTER_OBJECT[tIndex].mUniqueNumber != mMYINFO->mSelectObjUniqueNumber); ++tIndex)
                ;
            if (tIndex == mPLAY->MAX_MONSTER_OBJECT)
            {
                if (tShowMessage)
                {
                    mBASICUI->Insert1(mMESSAGE->Return(150));
                }
            }
            else if (mPLAY->CheckPossibleMonsterTarget(mPLAY->mMONSTER_OBJECT[tIndex].mDATA.mAction.aSort))
            {
                v135 = mPLAY->mMONSTER_OBJECT[tIndex].mRadiusForSize;
                tLoc[0] = mPLAY->mMONSTER_OBJECT[tIndex].mDATA.mAction.aLocation[0];
                tLoc[1] = mPLAY->mMONSTER_OBJECT[tIndex].mDATA.mAction.aLocation[1];
                tLoc[2] = mPLAY->mMONSTER_OBJECT[tIndex].mDATA.mAction.aLocation[2];
            LABEL_240:
                fLengthXYZ = mUTIL->ReturnLengthXYZ(tLoc, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
                tAtkRadius = mFACTOR->GetAttackRadius(sIndex);
                if (tAtkRadius + v135 >= fLengthXYZ)
                {
                    switch (sIndex)
                    {
                    case 8:
                    case 27:
                    case 46:
                        if (mMYINFO->A042(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                        break;
                    case 9:
                    case 28:
                    case 47:
                        if (mMYINFO->A043(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                        break;
                    case 12:
                    case 31:
                    case 50:
                        if (mMYINFO->A048(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                        break;
                    case 13:
                    case 32:
                    case 51:
                        if (mMYINFO->A049(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                        break;
                    case 16:
                    case 35:
                    case 54:
                        if (mMYINFO->A054(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                        break;
                    case 17:
                    case 36:
                    case 55:
                        if (mMYINFO->A055(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                        break;
                    case 58:
                    case 64:
                    case 70:
                        if (mMYINFO->A045(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                        break;
                    case 59:
                    case 65:
                    case 71:
                        if (mMYINFO->A046(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                        break;
                    case 60:
                    case 66:
                    case 72:
                        if (mMYINFO->A051(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                        break;
                    case 61:
                    case 67:
                    case 73:
                        if (mMYINFO->A052(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                        break;
                    case 62:
                    case 68:
                    case 74:
                        if (mMYINFO->A057(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                        break;
                    case 63:
                    case 69:
                    case 75:
                        if (mMYINFO->A058(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                        break;
                    case 85:
                    case 91:
                    case 97:
                        if (mMYINFO->A069(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                        break;
                    case 86:
                    case 92:
                    case 98:
                        if (mMYINFO->A070(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                        break;
                    case 87:
                    case 93:
                    case 99:
                        if (mMYINFO->A071(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                        break;
                    case 88:
                    case 94:
                    case 100:
                        if (mMYINFO->A072(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                        break;
                    case 89:
                    case 95:
                    case 101:
                        if (mMYINFO->A073(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                        break;
                    case 90:
                    case 96:
                    case 102:
                        if (mMYINFO->A074(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                        break;
                    case 121:
                    case 127:
                    case 133:
                        if (mMYINFO->A085(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                        break;
                    case 122:
                    case 128:
                    case 134:
                        if (mMYINFO->A086(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                        break;
                    case 123:
                    case 129:
                    case 135:
                        if (mMYINFO->A087(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                        break;
                    case 124:
                    case 130:
                    case 136:
                        if (mMYINFO->A088(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                        break;
                    case 125:
                    case 131:
                    case 137:
                        if (mMYINFO->A089(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                        break;
                    case 126:
                    case 132:
                    case 138:
                        if (mMYINFO->A090(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                        break;
                    }
                }
                else
                {
                    tCoord[0] = tLoc[0];
                    tCoord[1] = tLoc[1];
                    tCoord[2] = tLoc[2];
                    if (!mUTIL->CheckJumpRunMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
                    {
                        fRunSpeed = mFACTOR->GetRunSpeed();
                        if (mUTIL->Path(1, tCoord, fRunSpeed, tTargetLocation))
                            goto LABEL_421;
                    }
                }
            }
            else
            {
                if (tShowMessage)
                {
                    mBASICUI->Insert1(mMESSAGE->Return(151));
                }
            }
            break;
        default:
            if (tShowMessage)
            {
                mBASICUI->Insert1(mMESSAGE->Return(149));
            }
            break;
        }
        return result;
    case 10:
    case 29:
    case 48:
        if (!mMYINFO->A044(tTargetLocation, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2))
            return 0;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
        return 1;
    case 11:
    case 30:
    case 49:
        if (!mMYINFO->A060(tTargetLocation, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2))
            return 0;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
        return 1;
    case 14:
    case 33:
    case 52:
        if (!mMYINFO->A050(tTargetLocation, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2))
            return 0;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
        return 1;
    case 15:
    case 34:
    case 53:
        if (!mMYINFO->A061(tTargetLocation, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2))
            return 0;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
        return 1;
    case 18:
    case 37:
    case 56:
        if (!mMYINFO->A056(tTargetLocation, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2))
            return 0;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
        return 1;
    case 19:
    case 38:
    case 57:
        if (!mMYINFO->A062(tTargetLocation, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2))
            return 0;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
        return 1;
    case 76:
    case 77:
    case 79:
    case 80:
    case 81:
        if (mZONEMAININFO->CheckLevelBattleZoneNumber2())
        {
            if (tShowMessage)
            {
                mBASICUI->Insert1(mMESSAGE->Return(247));
            }
            return 0;
        }
        if (sIndex != 80)
            goto LABEL_444;
        if (mZONEMAININFO->CheckLevelBattleZoneNumber2() || mZONEMAININFO->Check267TypeZoneNumber2() || mMYINFO->mUseAvatar.aLevel1 >= 70)
        {
            if (mZONEMAININFO->CheckPossible234(mMYINFO->mPresentZoneNumber))
            {
            LABEL_444:
                if (!strcmp(mMYINFO->mUseAvatar.aPartyName, aEmptyChar))
                {
                    if (tShowMessage)
                    {
                        mBASICUI->Insert1(mMESSAGE->Return(525));
                    }
                }
                else if (mUTIL->CheckJumpRunMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
                {
                    if (tShowMessage)
                    {
                        mBASICUI->Insert1(mMESSAGE->Return(526));
                    }
                }
                else
                {
                    for (tIndex = 0; ; ++tIndex)
                    {
                        if (tIndex >= 4)
                        {
                            if (!mMYINFO->A063(tTargetLocation, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2, 1))
                                return 0;
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            return 1;
                        }
                        if (!mPLAY->GetPartySkillLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFront, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation, sIndex, tIndex, tLoc))
                            break;
                    }
                    if (tShowMessage)
                    {
                        mBASICUI->Insert1(mMESSAGE->Return(526));
                    }
                }
            }
            else
            {
                if (tShowMessage)
                {
                    mBASICUI->Insert1(mMESSAGE->Return(1212));
                }
            }
        }
        else
        {
            if (tShowMessage)
            {
                mBASICUI->Insert1(mMESSAGE->Return(893));
            }
        }
        return result;
    case 78:
        if (mZONEMAININFO->CheckLevelBattleZoneNumber2())
        {
            if (tShowMessage)
            {
                mBASICUI->Insert1(mMESSAGE->Return(247));
            }
            return 0;
        }
        if (mMYINFO->mPresentZoneNumber == 234 || mMYINFO->mPresentZoneNumber == 235 || mMYINFO->mPresentZoneNumber == 236 || mMYINFO->mPresentZoneNumber == 237 || mMYINFO->mPresentZoneNumber == 238 || mMYINFO->mPresentZoneNumber == 239 || mMYINFO->mPresentZoneNumber == 240)
        {
            if (tShowMessage)
            {
                mBASICUI->Insert1(mMESSAGE->Return(1212));
            }
            return 0;
        }
        if (!strcmp(mMYINFO->mUseAvatar.aPartyName, aEmptyChar))
        {
            if (tShowMessage)
            {
                mBASICUI->Insert1(mMESSAGE->Return(525));
            }
            return 0;
        }
        if (mUTIL->CheckJumpRunMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
        {
            if (tShowMessage)
            {
                mBASICUI->Insert1(mMESSAGE->Return(526));
            }
            return 0;
        }
        tIndex = 0;
        while (2)
        {
            if (tIndex >= 4)
            {
                if (mMYINFO->mSelectObjSort)
                {
                    if (mMYINFO->mSelectObjSort == 3)
                    {
                        for (tIndex = 1; tIndex < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[tIndex].mCheckValidState || !mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aVisibleState || mPLAY->mAVATAR_OBJECT[tIndex].mServerIndex != mMYINFO->mSelectObjIndex || mPLAY->mAVATAR_OBJECT[tIndex].mUniqueNumber != mMYINFO->mSelectObjUniqueNumber); ++tIndex)
                            ;
                        if (tIndex == mPLAY->MAX_AVATAR_OBJECT)
                        {
                            if (tShowMessage)
                            {
                                mBASICUI->Insert1(mMESSAGE->Return(150));
                            }
                        }
                        else if (mPLAY->CheckPossibleAvatarTarget(mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aAction.aSort))
                        {
                            if (mMYINFO->A063(tTargetLocation, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2, 1))
                            {
                                mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                                result = 1;
                            }
                        }
                        else
                        {
                            if (tShowMessage)
                            {
                                mBASICUI->Insert1(mMESSAGE->Return(151));
                            }
                        }
                    }
                    else
                    {
                        if (tShowMessage)
                        {
                            mBASICUI->Insert1(mMESSAGE->Return(149));
                        }
                    }
                }
                else
                {
                    if (tShowMessage)
                    {
                        mBASICUI->Insert1(mMESSAGE->Return(148));
                    }
                }
            }
            else
            {
                if (mPLAY->GetPartySkillLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aFront, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation, sIndex, tIndex, tLoc))
                {
                    ++tIndex;
                    continue;
                }
                if (tShowMessage)
                {
                    mBASICUI->Insert1(mMESSAGE->Return(526));
                }
            }
            break;
        }
        return result;
    case 82:
        if (!mMYINFO->A066(tTargetLocation, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2))
            return 0;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
        return 1;
    case 83:
        if (!mMYINFO->A067(tTargetLocation, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2))
            return 0;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
        return 1;
    case 84:
        if (!mMYINFO->A068(tTargetLocation, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2))
            return 0;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
        return 1;
    case 103:
    case 104:
    case 105:
        if (!mMYINFO->A075(tTargetLocation, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2))
            return 0;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
        return 1;
    case 106:
    case 107:
    case 108:
    case 109:
    case 110:
    case 111:
        if (mMYINFO->mSelectObjSort)
        {
            if (mMYINFO->mSelectObjSort == 1)
            {
                for (tIndex = 1; tIndex < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[tIndex].mCheckValidState || !mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aVisibleState || mPLAY->mAVATAR_OBJECT[tIndex].mServerIndex != mMYINFO->mSelectObjIndex || mPLAY->mAVATAR_OBJECT[tIndex].mUniqueNumber != mMYINFO->mSelectObjUniqueNumber); ++tIndex)
                    ;
                if (tIndex == mPLAY->MAX_AVATAR_OBJECT)
                {
                    if (tShowMessage)
                    {
                        mBASICUI->Insert1(mMESSAGE->Return(522));
                    }
                }
                else if (mPLAY->CheckPossibleAvatarTarget(mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aAction.aSort))
                {
                    tLoc[0] = mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aAction.aLocation[0];
                    tLoc[1] = mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aAction.aLocation[1];
                    tLoc[2] = mPLAY->mAVATAR_OBJECT[tIndex].mDATA.aAction.aLocation[2];
                    fLengthXYZ = mUTIL->ReturnLengthXYZ(tLoc, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
                    tAtkRadius = mFACTOR->GetAttackRadius(sIndex);
                    if (tAtkRadius + v135 >= fLengthXYZ)
                    {
                        if (mMYINFO->A076(tLoc, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2))
                        {
                            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
                            result = 1;
                        }
                    }
                    else
                    {
                        tCoord[0] = tLoc[0];
                        tCoord[1] = tLoc[1];
                        tCoord[2] = tLoc[2];
                        if (!mUTIL->CheckJumpRunMovingZoneForLocation(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation))
                        {
                            fRunSpeed = mFACTOR->GetRunSpeed();
                            if (mUTIL->Path(1, tCoord, fRunSpeed, tTargetLocation))
                            {
                            LABEL_421:
                                mMYINFO->A002(tTargetLocation, mMYINFO->mSelectObjSort, mMYINFO->mSelectObjIndex, mMYINFO->mSelectObjUniqueNumber, sIndex, sPoint, tSkillGradeNum2);
                                result = 1;
                            }
                        }
                    }
                }
                else
                {
                    if (tShowMessage)
                    {
                        mBASICUI->Insert1(mMESSAGE->Return(523));
                    }
                }
            }
            else
            {
                if (tShowMessage)
                {
                    mBASICUI->Insert1(mMESSAGE->Return(521));
                }
            }
        }
        else
        {
            if (tShowMessage)
            {
                mBASICUI->Insert1(mMESSAGE->Return(520));
            }
        }
        return result;
    case 112:
    case 115:
    case 118:
        if (mMYINFO->mPresentZoneNumber == 291 || mMYINFO->mPresentZoneNumber == 319 || mMYINFO->mPresentZoneNumber == 320 || mMYINFO->mPresentZoneNumber == 321 || mMYINFO->mPresentZoneNumber == 322 || mMYINFO->mPresentZoneNumber == 323)
        {
            if (tShowMessage)
            {
                mBASICUI->Insert1(mMESSAGE->Return(1496));
            }
        }
        else if (mMYINFO->A081(tTargetLocation, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
            result = 1;
        }
        return result;
    case 113:
    case 116:
    case 119:
        if (mMYINFO->mPresentZoneNumber == 291 || mMYINFO->mPresentZoneNumber == 319 || mMYINFO->mPresentZoneNumber == 320 || mMYINFO->mPresentZoneNumber == 321 || mMYINFO->mPresentZoneNumber == 322 || mMYINFO->mPresentZoneNumber == 323)
        {
            if (tShowMessage)
            {
                mBASICUI->Insert1(mMESSAGE->Return(1496));
            }
        }
        else if (mMYINFO->A082(tTargetLocation, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
            result = 1;
        }
        return result;
    case 114:
    case 117:
    case 120:
        if (mMYINFO->mPresentZoneNumber == 291 || mMYINFO->mPresentZoneNumber == 319 || mMYINFO->mPresentZoneNumber == 320 || mMYINFO->mPresentZoneNumber == 321 || mMYINFO->mPresentZoneNumber == 322 || mMYINFO->mPresentZoneNumber == 323)
        {
            if (tShowMessage)
            {
                mBASICUI->Insert1(mMESSAGE->Return(1496));
            }
        }
        else if (mMYINFO->A083(tTargetLocation, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
            result = 1;
        }
        return result;
    case 140:
    case 144:
    case 148:
        switch ( mFACTOR->GetWeaponClass2(mPLAY->mAVATAR_OBJECT[0].mDATA.aEquipForView) )
        {
        case 1:
            if (!mMYINFO->A044(tTargetLocation, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2))
                return 0;
            break;
        case 2:
            if (!mMYINFO->A050(tTargetLocation, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2))
                return 0;
            break;
        case 3:
            if (!mMYINFO->A056(tTargetLocation, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2))
                return 0;
            break;
        default:
            return 1;
        }
        mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
        return 1;
    case 141:
    case 145:
    case 149:
        switch ( mFACTOR->GetWeaponClass2(mPLAY->mAVATAR_OBJECT[0].mDATA.aEquipForView) )
        {
        case 1:
            if (!mMYINFO->A081(tTargetLocation, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2))
                return 0;
            break;
        case 2:
            if (!mMYINFO->A082(tTargetLocation, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2))
                return 0;
            break;
        case 3:
            if (!mMYINFO->A083(tTargetLocation, 0, -1, 0, sIndex, sPoint, tSkillGradeNum2))
                return 0;
            break;
        default:
            return 1;
        }
        mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMP;
        return 1;
    default:
        return 0;
    }
}

BOOL MAIN::ProcessForSkill2( float tTargetLocation[3], ACTION_INFO *tAction )
{
    BOOL result = FALSE;
    int tSkillNumber;
    int sPoint;
    SKILL_INFO *sSkillInfo;
    int tCostMana;
    int tSkillGradeNum2;
    int tReduceMana;

    tSkillNumber = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSkillNumber;
    sPoint = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSkillGradeNum1;
    tSkillGradeNum2 = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aSkillGradeNum2;
    tCostMana = (int)mSKILL->ReturnSkillValue(tSkillNumber, sPoint, 1);
    tReduceMana = mFACTOR->GetReduceManaRatio();
    if ( tReduceMana > 0 )
        tCostMana -= tReduceMana * tCostMana / 100;
    if ( mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue < tCostMana )
    {
        mBASICUI->Insert1(147);
        return result;
    }

    sSkillInfo = mSKILL->Search(tSkillNumber);
    if (!sSkillInfo)
        return result;

    if ((mMYINFO->mPresentZoneNumber == 88 || mMYINFO->mPresentZoneNumber == 54) && (sSkillInfo->sAttackType == 4 || sSkillInfo->sAttackType == 5 || sSkillInfo->sIndex == 78))
    {
        mBASICUI->Insert1(1920);
        return result;
    }

    switch (tSkillNumber)
    {
    case 4:
    case 23:
    case 42:
        if (mZONEMAININFO->CheckLevelBattleZoneNumber2() || mZONEMAININFO->Check267TypeZoneNumber2() || mMYINFO->mUseAvatar.aLevel1 >= 70)
        {
            if (mMYINFO->mPresentZoneNumber == 234 || mMYINFO->mPresentZoneNumber == 235 || mMYINFO->mPresentZoneNumber == 236 || mMYINFO->mPresentZoneNumber == 237 || mMYINFO->mPresentZoneNumber == 238 || mMYINFO->mPresentZoneNumber == 239 || mMYINFO->mPresentZoneNumber == 240)
            {
                mBASICUI->Insert1(1212);
            }
            else if (mMYINFO->A038(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
            {
                mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
                result = 1;
            }
        }
        else
        {
            mBASICUI->Insert1(1146);
        }
        break;
    case 8:
    case 27:
    case 46:
        if (mMYINFO->A042(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    case 9:
    case 28:
    case 47:
        if (mMYINFO->A043(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    case 12:
    case 31:
    case 50:
        if (mMYINFO->A048(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    case 13:
    case 32:
    case 51:
        if (mMYINFO->A049(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    case 16:
    case 35:
    case 54:
        if (mMYINFO->A054(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    case 17:
    case 36:
    case 55:
        if (mMYINFO->A055(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    case 58:
    case 64:
    case 70:
        if (mMYINFO->A045(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    case 59:
    case 65:
    case 71:
        if (mMYINFO->A046(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    case 60:
    case 66:
    case 72:
        if (mMYINFO->A051(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    case 61:
    case 67:
    case 73:
        if (mMYINFO->A052(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    case 62:
    case 68:
    case 74:
        if (mMYINFO->A057(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    case 63:
    case 69:
    case 75:
        if (mMYINFO->A058(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    case 85:
    case 91:
    case 97:
        if (mMYINFO->A069(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    case 86:
    case 92:
    case 98:
        if (mMYINFO->A070(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    case 87:
    case 93:
    case 99:
        if (mMYINFO->A071(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    case 88:
    case 94:
    case 100:
        if (mMYINFO->A072(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    case 89:
    case 95:
    case 101:
        if (mMYINFO->A073(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    case 90:
    case 96:
    case 102:
        if (mMYINFO->A074(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    case 106:
    case 107:
    case 108:
    case 109:
    case 110:
    case 111:
        if (mMYINFO->A076(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    case 121:
    case 127:
    case 133:
        if (mMYINFO->A085(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    case 122:
    case 128:
    case 134:
        if (mMYINFO->A086(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    case 123:
    case 129:
    case 135:
        if (mMYINFO->A087(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    case 124:
    case 130:
    case 136:
        if (mMYINFO->A088(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    case 125:
    case 131:
    case 137:
        if (mMYINFO->A089(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    case 126:
    case 132:
    case 138:
        if (mMYINFO->A090(tTargetLocation, tAction->aTargetObjectSort, tAction->aTargetObjectIndex, tAction->aTargetObjectUniqueNumber, tSkillNumber, sPoint, tSkillGradeNum2))
        {
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue -= tCostMana;
            result = 1;
        }
        break;
    }

    return result;
}
