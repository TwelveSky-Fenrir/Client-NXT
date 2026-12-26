#include "H01_Platform.h"

#include <Core/ZlibScope.h>
ZlibScope zNPC;

BOOL NPC::CheckValidElement( int tArrayIndex )
{
    int i2; // [esp+4h] [ebp-10h]
    int i; // [esp+8h] [ebp-Ch]
    int j; // [esp+8h] [ebp-Ch]
    int m; // [esp+8h] [ebp-Ch]
    int n; // [esp+8h] [ebp-Ch]
    int ii; // [esp+8h] [ebp-Ch]
    int kk; // [esp+8h] [ebp-Ch]
    int mm; // [esp+8h] [ebp-Ch]
    //int i3; // [esp+8h] [ebp-Ch]
    int k; // [esp+Ch] [ebp-8h]
    int jj; // [esp+Ch] [ebp-8h]
    int ll; // [esp+Ch] [ebp-8h]
    int nn; // [esp+Ch] [ebp-8h]
    //int i4; // [esp+Ch] [ebp-8h]
    int l; // [esp+10h] [ebp-4h]
    int i1; // [esp+10h] [ebp-4h]

    if (!mDATA[tArrayIndex].nIndex)
        return 1;
    if (mDATA[tArrayIndex].nIndex < 1 || mDATA[tArrayIndex].nIndex > 500)
        return 0;
    if (mDATA[tArrayIndex].nIndex != tArrayIndex + 1)
        return 0;
    for (i = 0; i < 25 && mDATA[tArrayIndex].nName[i]; ++i)
        ;
    if (i == 25)
        return 0;
    if (mDATA[tArrayIndex].nSpeechNum < 1 || mDATA[tArrayIndex].nSpeechNum > 5)
        return 0;
    for (j = 0; j < 5; ++j)
    {
        for (k = 0; k < 5; ++k)
        {
            for (l = 0; l < 51 && mDATA[tArrayIndex].nSpeech[j][k][l]; ++l)
                ;
            if (l == 51)
                return 0;
        }
    }
    if (mDATA[tArrayIndex].nTribe < 1 || mDATA[tArrayIndex].nTribe > 5)
        return 0;
    if (mDATA[tArrayIndex].nType < 1 || mDATA[tArrayIndex].nType > 17)
        return 0;
    if (mDATA[tArrayIndex].nDataSortNumber2D < 1 || mDATA[tArrayIndex].nDataSortNumber2D > 10000)
        return 0;
    if (mDATA[tArrayIndex].nDataSortNumber3D < 1 || mDATA[tArrayIndex].nDataSortNumber3D > 10000)
        return 0;
    for (m = 0; m < 3; ++m)
    {
        if (mDATA[tArrayIndex].nSize[m] < 1 || mDATA[tArrayIndex].nSize[m] > 1000)
            return 0;
    }
    for (n = 0; n < 100; ++n)
    {
        if (mDATA[tArrayIndex].nMenu[n] < 1 || mDATA[tArrayIndex].nMenu[n] > 2)
            return 0;
    }
    for (ii = 0; ii < 3; ++ii)
    {
        for (jj = 0; jj < 28; ++jj)
        {
            if (mDATA[tArrayIndex].nShopInfo[ii][jj] < 0 || mDATA[tArrayIndex].nShopInfo[ii][jj] > 99999)
                return 0;
        }
    }
    for (kk = 0; kk < 3; ++kk)
    {
        for (ll = 0; ll < 8; ++ll)
        {
            if (mDATA[tArrayIndex].nSkillInfo1[kk][ll] < 0 || mDATA[tArrayIndex].nSkillInfo1[kk][ll] > 300)
                return 0;
        }
    }
    for (mm = 0; mm < 3; ++mm)
    {
        for (nn = 0; nn < 3; ++nn)
        {
            for (i1 = 0; i1 < 3; ++i1)
            {
                for (i2 = 0; i2 < 8; ++i2)
                {
                    if (mDATA[tArrayIndex].nSkillInfo2[mm][nn][i1][i2] < 0 || mDATA[tArrayIndex].nSkillInfo2[mm][nn][i1][i2] > 300)
                        return 0;
                }
            }
        }
    }
    //for (i3 = 0; i3 < 145; ++i3)
    //{
    //    for (i4 = 0; i4 < 15; ++i4)
    //    {
    //        if (mDATA[tArrayIndex].nGambleCostInfo[i3][i4] < 0 || mDATA[tArrayIndex].nGambleCostInfo[i3][i4] > 100000000)
    //            return 0;
    //    }
    //}
    return 1;
}


typedef struct
{
    int nIndex;
    char nName[MAX_NPC_NAME_LENGTH];
    int nSpeechNum;
    char nSpeech[5][5][MAX_NPC_SPEECH_LENGTH];
    int nTribe;
    int nType;
    int nDataSortNumber2D;
    int nDataSortNumber3D;
    int nSize[3];
    int nMenu[MAX_NPC_MENU_NUM];
    int nShopInfo[MAX_NPC_SHOP_PAGE_NUM][MAX_NPC_SHOP_SLOT_NUM];
    int nSkillInfo1[3][8];
    int nSkillInfo2[3][3][3][8];
    int nGambleCostInfo[145][15];
    int nHeadImg[6];
}
NPC_INFO28;
#define FNPC_INFO2 sizeof( NPC_INFO28 )
#include <Core/Memory.h>
#include <Core/FileScope.h>
#include <Core/ZlibScope.h>
NPC_INFO28* m28DATA;
int m28DataNum;
BOOL NPC28_Init()
{
    BOOL result = 0;
    int offset;

    FileScope f("F:\\12SKY2\\12SKY_GXCW\\12Sky3\\G03_GDATA\\D01_GIMAGE2D\\005\\005_00005.IMG");
    if (!f.opened)
        return 0;

    ZlibScope z(&f);
    if (z.error)
        goto RET;
    
    if (!f.Close())
        goto RET;

    offset = 0;
    mem::cpy(&m28DataNum, z.mOriginal, 4, &offset);
    if (m28DataNum != 500)
        goto RET;

    m28DATA = mem::alloc<NPC_INFO28*>(sizeof(NPC_INFO28) * m28DataNum);
    if (!m28DATA)
        goto RET;

    mem::cpy(m28DATA, z.mOriginal, sizeof(NPC_INFO28) * m28DataNum, &offset);

    result = TRUE;

RET:

	return result;
}

#include <set>
struct NPCHEAD_IMG {
    int imgId;
    GIMAGE2D ptr;
};
int mNPC_nHeadImg[500][6];
extern std::set<NPCHEAD_IMG*> mNPCHeadImg;
void DrawNpcHead(int nIndex, float tCoord[3])
{
    std::set<NPCHEAD_IMG*>::iterator it;
    for ( it = mNPCHeadImg.begin(); it != mNPCHeadImg.end(); ++it )
    {
        BOOL pDraw = FALSE;

        switch ( mNPC_nHeadImg[nIndex][4] )
        {
        case 10:

            if ( ( (*it)->imgId == mNPC_nHeadImg[nIndex][0] + 1 ) )
            {
                pDraw = TRUE;
                GIMAGE2D::Display2( &(*it)->ptr, (int)tCoord[0], (int)tCoord[1]-mNPC_nHeadImg[nIndex][2], (float)mNPC_nHeadImg[nIndex][1] / 100.0f, (float)mNPC_nHeadImg[nIndex][2] / 100.0f );
                break;
            }

            break;

        case 11:

            //if (mNPC_nHeadImg[nIndex][5] == 0) {
            //}

            //Phamacy //Trader //NpcShop
            if ( (*it)->imgId == mNPC_nHeadImg[nIndex][0] + 1 && mNPC_nHeadImg[nIndex][5] == 0 )
            {
                pDraw = TRUE;
                GIMAGE2D::Display2( &(*it)->ptr, (int)tCoord[0], (int)tCoord[1]-mNPC_nHeadImg[nIndex][2], (float)mNPC_nHeadImg[nIndex][1] / 100.0f, (float)mNPC_nHeadImg[nIndex][2] / 100.0f );
                break;
            }
            if ( nIndex == 364 && (*it)->imgId == 4323 )
            {
                pDraw = TRUE;
                GIMAGE2D::Display2( &(*it)->ptr, (int)tCoord[0], (int)tCoord[1]-mNPC_nHeadImg[nIndex][2], (float)mNPC_nHeadImg[nIndex][1] / 100.0f, (float)mNPC_nHeadImg[nIndex][2] / 100.0f );
                break;
            }

            //Guard
            if ( (*it)->imgId == mNPC_nHeadImg[nIndex][0] + 1 && mNPC_nHeadImg[nIndex][5] >= 1001 )
            {
                pDraw = TRUE;
                GIMAGE2D::Display2( &(*it)->ptr, (int)tCoord[0], (int)tCoord[1]-mNPC_nHeadImg[nIndex][2], (float)mNPC_nHeadImg[nIndex][1] / 100.0f, (float)mNPC_nHeadImg[nIndex][2] / 100.0f );
                break;
            }
            

            break;

        case 18:

            //Blacksmith
            if ( (*it)->imgId == mNPC_nHeadImg[nIndex][0] && mNPC_nHeadImg[nIndex][5] == 0 )
            {
                pDraw = TRUE;
                GIMAGE2D::Display2( &(*it)->ptr, (int)tCoord[0], (int)tCoord[1]-mNPC_nHeadImg[nIndex][2], (float)mNPC_nHeadImg[nIndex][1] / 100.0f, (float)mNPC_nHeadImg[nIndex][2] / 100.0f );
                break;
            }

            break;

        case 100000:

            if ( (*it)->imgId == mNPC_nHeadImg[nIndex][0] )
            {
                pDraw = TRUE;
                GIMAGE2D::Display2( &(*it)->ptr, (int)tCoord[0], (int)tCoord[1]-mNPC_nHeadImg[nIndex][2], (float)mNPC_nHeadImg[nIndex][1] / 100.0f, (float)mNPC_nHeadImg[nIndex][2] / 100.0f );
                break;
            }

            break;

        }

        if (pDraw)
            return;
    }
}

BOOL NPC::Init( void )
{
    BOOL result = FALSE;
    int tArrayIndex;

    char* img = ImgHelper(5, 5);

    if (!zNPC.Unpack005(img, &mDataNum, 500, 0x86A, 36, &mDATA))
        goto RET;

    for (tArrayIndex = 0; tArrayIndex < mDataNum; tArrayIndex++)
    {
        if (!CheckValidElement(tArrayIndex))
            goto RET;
    }


    ZeroMemory(mNPC_nHeadImg, sizeof(mNPC_nHeadImg));

    //if (NPC28_Init()) {
    //    if (mDataNum == m28DataNum) {
    //        for (tArrayIndex = 0; tArrayIndex < mDataNum; tArrayIndex++) {
    //            if (!mDATA[tArrayIndex].nIndex && m28DATA[tArrayIndex].nIndex) {
    //                mem::cpy(&mDATA[tArrayIndex], &m28DATA[tArrayIndex], sizeof(NPC_INFO));
    //
    //                //if (m28DATA[tArrayIndex].nHeadImg[0] > 1) {
    //
    //                    printf("%s", mDATA[tArrayIndex].nName);
    //                    for (int i = strlen(mDATA[tArrayIndex].nName); i < 28; i++)
    //                        printf(" ");
    //                    printf("\tnHeadImg[%d] ", tArrayIndex);
    //                    for (int i = 0; i < 6; i++) {
    //                        mNPC_nHeadImg[tArrayIndex][i] = m28DATA[tArrayIndex].nHeadImg[i];
    //                        if (i > 0)
    //                            printf("\t");
    //                        printf("[%d]=%d", i, mNPC_nHeadImg[tArrayIndex][i]);
    //                    }
    //                    printf("\n");
    //
    //                //}
    //
    //            }
    //        }
    //    }
    //    mem::release(&m28DATA);
    //}

    //เซียนช่าง
    mNPC_nHeadImg[0][0] = 4321;
    mNPC_nHeadImg[0][4] = 100000;

    //อวี่เจียวเหนียง
    mNPC_nHeadImg[1][0] = 4323;
    mNPC_nHeadImg[1][4] = 100000;

    //พ่อค้าหมากรุกดำ
    mNPC_nHeadImg[6][0] = 4323;
    mNPC_nHeadImg[6][4] = 100000;

    //หมอเทวดาปลิดชีพ
    mNPC_nHeadImg[2][0] = 4327;
    mNPC_nHeadImg[2][4] = 100000;

    //ผู้เฒ่าเสื้อฟ้า
    mNPC_nHeadImg[3][0] = 4325;
    mNPC_nHeadImg[3][4] = 100000;

    //ซินแสวานิช
    mNPC_nHeadImg[4][0] = 4322;
    mNPC_nHeadImg[4][4] = 100000;

    //เทพยาจกเงาไผ่
    mNPC_nHeadImg[5][0] = 4320;
    mNPC_nHeadImg[5][4] = 100000;

    //พันค้อนร้อยหลอม
    memcpy(&mNPC_nHeadImg[106-1], &mNPC_nHeadImg[0], sizeof(mNPC_nHeadImg[0]));
    //ผีโม่แป้ง
    memcpy(&mNPC_nHeadImg[108-1], &mNPC_nHeadImg[2], sizeof(mNPC_nHeadImg[0]));
    //ทังเปียว
    memcpy(&mNPC_nHeadImg[111-1], &mNPC_nHeadImg[4], sizeof(mNPC_nHeadImg[0]));
    //แม่ค้าไร้พิษสง
    memcpy(&mNPC_nHeadImg[112-1], &mNPC_nHeadImg[1], sizeof(mNPC_nHeadImg[0]));
    //พ่อค้าหมากรุกดำ
    memcpy(&mNPC_nHeadImg[113-1], &mNPC_nHeadImg[1], sizeof(mNPC_nHeadImg[0]));
    //ตาเฒ่าเนตรฟ้า
    memcpy(&mNPC_nHeadImg[114-1], &mNPC_nHeadImg[5], sizeof(mNPC_nHeadImg[0]));

    
    //ตาจิกวิญญาณ
    mNPC_nHeadImg[107-1][0] = 4326;
    mNPC_nHeadImg[107-1][4] = 100000;
    //นักพรตคิ้วขาว
    mNPC_nHeadImg[110-1][0] = 4317;
    mNPC_nHeadImg[110-1][4] = 100000;

    //มือกระบี่ไร้รัก
    mNPC_nHeadImg[103-1][0] = 4318;
    mNPC_nHeadImg[103-1][4] = 100000;
    //ดาบกันปีศาจ
    memcpy(&mNPC_nHeadImg[104-1], &mNPC_nHeadImg[103-1], sizeof(mNPC_nHeadImg[0]));
    //จอมหมัดพายุฟ้าคราม
    memcpy(&mNPC_nHeadImg[105-1], &mNPC_nHeadImg[103-1], sizeof(mNPC_nHeadImg[0]));
    
    //ซินแส7เคล็ด
    memcpy(&mNPC_nHeadImg[109-1], &mNPC_nHeadImg[3], sizeof(mNPC_nHeadImg[0]));
    //หัวหน้าองครักษ์
    mNPC_nHeadImg[116-1][0] = 4324;
    mNPC_nHeadImg[116-1][4] = 100000;
    //องครักษ์
    memcpy(&mNPC_nHeadImg[120-1], &mNPC_nHeadImg[116-1], sizeof(mNPC_nHeadImg[0]));
    
    //
    memcpy(&mNPC_nHeadImg[201-1], &mNPC_nHeadImg[101-1], sizeof(mNPC_nHeadImg[0]) * 100);
    memcpy(&mNPC_nHeadImg[301-1], &mNPC_nHeadImg[101-1], sizeof(mNPC_nHeadImg[0]) * 100);


    for (int i = 0; i < 500; i++) {
        if (mNPC_nHeadImg[i][0]) {
            mNPC_nHeadImg[i][1] = mNPC_nHeadImg[i][2] = 100;
        }
    }

    result = TRUE;

RET:

    free(img);

	return result;
}

void NPC::Free( void )
{
    mDataNum = 0;
    //mem::release(&mDATA);
    zNPC.Free();
}

NPC_INFO* NPC::Search(int a2)
{
    if ( a2 < 1 || a2 > mDataNum )
        return 0;
    if ( mDATA[a2 - 1].nIndex )
        return &mDATA[a2 - 1];
    return 0;
}