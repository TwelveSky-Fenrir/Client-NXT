#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#include "function.h"
#include "make_item.cfg.h"

#define UMAKE( sSlot, I1, I2, I3, I4, IR, ICP, IMONEY ) \
    uMaxPage = sSlot + 1; \
    uSlot[sSlot].Val[0] = I1; \
    uSlot[sSlot].Val[1] = I2; \
    uSlot[sSlot].Val[2] = I3; \
    uSlot[sSlot].Val[3] = I4; \
    uSlot[sSlot].Val[4] = IR; \
    uSlot[sSlot].Val[5] = 0; \
    my.mCraft[sSlot].cp = ICP; \
    my.mCraft[sSlot].money = IMONEY; 

#define UMAKE_COUNT( sSlot, I1, I2, I3, I4, IR, C1, C2, C3, C4, C5, ICP, IMONEY ) \
    uMaxPage = sSlot + 1; \
    uSlot[sSlot].Val[0] = I1; \
    uSlot[sSlot].Val[1] = I2; \
    uSlot[sSlot].Val[2] = I3; \
    uSlot[sSlot].Val[3] = I4; \
    uSlot[sSlot].Val[4] = IR; \
    uSlot[sSlot].Val[5] = 0; \
    uSlot[sSlot].Count[0] = C1; \
    uSlot[sSlot].Count[1] = C2; \
    uSlot[sSlot].Count[2] = C3; \
    uSlot[sSlot].Count[3] = C4; \
    uSlot[sSlot].Count[4] = C5; \
    uSlot[sSlot].Count[5] = 0; \
    my.mCraft[sSlot].cp = ICP; \
    my.mCraft[sSlot].money = IMONEY; 

#pragma region NPC010
//craf item
//NPC071
void NPCUI::Init_010(void)
{
	int i;

	nWorkIdx = 10;
	for (i = 0; i < 100; i++)
		bIsClick[i] = 0;

	ZeroMemory(&my.mCraft, sizeof(my.mCraft));

	if (uType == 1)
	{
		uMinPage = 20;
		//uMaxPage = 22;
		UMAKE(20, 1379, 1379, 1379, 1379, 702, 0, 0);
		UMAKE(21, 1125, 1125, 1125, 1125, 702, 0, 0);
	}
	else if (uType == 2)
	{
		//wing-feather
		uMinPage = 40;
		//uMaxPage = 42;

#ifdef USE_WING
		UMAKE(MK_WING_0, 695, 695, 695, 0, 0, 50, 0);//wing

#ifndef LNW33
		UMAKE(MK_WING_1, 695, 695, 695, 0, 696, 0, 0);//feather
#else
		//UMAKE(MK_WING_1, 695, 695, 695, 695, 0, 0, 0);//feather
#endif

#endif

#ifndef LNW33
		UMAKE(MK_WING_2, 204, 213, 2150, 0, 216, 1000, 0);//aaw
#else

#ifdef USE_WING

#ifndef LNW33
		UMAKE(MK_WING_2, 201, 207, 210, 0, 0, 0, 0);//White Tiger Wings/Golden Sparrow Wings/Red Sparrow Wings
		UMAKE(MK_WING_3, 204, 213, 0, 0, 216, 0, 0);//aaw
#else
		UMAKE(MK_WING_2, 201, 201, 201, 2477, 0, 0, 0);//3xWhite Tiger Wings/ + Wing Stone
#endif

#endif

		UMAKE(MK_WING_4, 1407, 1407, 1407, 92289, 1401, 0, 0);//noble

		//UMAKE(MK_WING_5, 1401, 1401, 1401, 92290, 1403, 0, 0);//noble
		//UMAKE(MK_WING_6, 1403, 1403, 92290, 92290, 94100, 0, 0);//noble
#endif
	}
	else if (uType == 3)
	{
		uMinPage = 60;
		//uMaxPage = 62;
		UMAKE(60, 2483, 2475, 2150, 2150, 2474, 1000, 0);
		UMAKE(61, 2485, 2150, 2150, 0, 2474, 1000, 0);
	}
	else if (uType == 4) //Craft Dust Trader
	{
		uMinPage = MK_DUST_WING;
		UMAKE_COUNT(MK_DUST_WING, 92291, 0, 0, 0, 0, 15, 0, 0, 0, 0, 0, 0);
		UMAKE_COUNT(MK_DUST_CLOAK, 92291, 0, 0, 0, 1401, 45, 0, 0, 0, 0, 0, 0);
		UMAKE_COUNT(MK_DUST_ANIMAL, 92291, 0, 0, 0, 92284, 15, 0, 0, 0, 0, 0, 0);
		UMAKE_COUNT(MK_DUST_PET1, 92291, 0, 0, 0, 0, 15, 0, 0, 0, 0, 0, 0);
		UMAKE_COUNT(MK_DUST_PET2, 92291, 0, 0, 0, 0, 300, 0, 0, 0, 0, 0, 0);
	}
	else if (uType == 0)
	{
		//        UMAKE( 2, 1473, 1474, 1475, 1476, 1477, 0, 0 );//new craft = 1477
		//        UMAKE(2, 522, 523, 524, 525, 1236, 0, 0 );//P L A Y = Heavenly Jade Chest
		//        UMAKE(3, 708, 709, 710, 711, 707, 0, 0 );//new craft = 707
		//        UMAKE(4, 983, 983, 983, 983, 984, 0, 0 );//new craft = 984
		//        UMAKE(5, 870, 871, 872, 873, 0, 0, 0 );//new craft = ?
		//        UMAKE(6, 874, 875, 876, 877, 0, 0, 0 );//new craft = ?
		//        UMAKE(7, 576, 576, 576, 576, 2476, 300, 0 );//Genuine Jade = 2476
		//        UMAKE(8, 2476, 2150, 0, 0, 2477, 300, 0 );//new craft = 2477
		//        UMAKE(9, 1886, 1886, 1886, 1886, 2150, 9, 0 );//new craft = 2150
		//        UMAKE(10, 17086, 17089, 17090, 17093, 17102, 1000, 0 );//new craft = 17102
		//        UMAKE(11, 17087, 17088, 17091, 17092, 17103, 1000, 0 );//new craft = 17103
		//        UMAKE(12, 17102, 17103, 2150, 17104, mMYINFO->mUseAvatar.aPreviousTribe == 0 ? 90786 : mMYINFO->mUseAvatar.aPreviousTribe == 1 ? 90789 : 90792, 1000, 0 );//new craft = 90786 ? 90789 ? 90792 //8th sword,katana,lsword
		//        UMAKE(13, 17102, 17103, 2150, 17104, mMYINFO->mUseAvatar.aPreviousTribe == 0 ? 90787 : mMYINFO->mUseAvatar.aPreviousTribe == 1 ? 90790 : 90793, 1000, 0 );//new craft = 90787 ? 90790 ? 90793 //8th blade,dblade,lspear
		//        UMAKE(14, 17102, 17103, 2150, 17104, mMYINFO->mUseAvatar.aPreviousTribe == 0 ? 90788 : mMYINFO->mUseAvatar.aPreviousTribe == 1 ? 90791 : 90794, 1000, 0 );//new craft = 90788 ? 90791 ? 90794 //8th marble,lute,scepter
		//        UMAKE(15, 17111, 17111, 17111, 17111, 17112, 0, 1000000);//new craft = 17112
		//        UMAKE(16, 17112, 17112, 17112, 17112, 17113, 0, 2000000);//new craft = 17113


		uMinPage = 0;
		//uMaxPage = MK_ANIMAL_NUM_CP2+1;//27;
		UMAKE(MK_MATS_01019, 1019, 1019, 1019, 1019, 0, 0, 0);//4x3% = ?
		UMAKE(MK_MATS_01024, 1024, 1024, 0, 0, 1025, 0, 0);//2xpurple jade = red jad

#ifdef LNW33

		UMAKE(MK_ANIMAL_NUM_1, 92283, 92283, 92283, 92286, 0, 0, 0);
		UMAKE(MK_ANIMAL_NUM_2, 92284, 92284, 92284, 92287, 0, 0, 0);
		UMAKE_COUNT(MK_ELIXIR_NEW, 506, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0);
		//UMAKE(MK_ANIMAL_NUM_3, 2296, 2296, 2296, 92288, 0, 0, 0);

#ifdef USE_HALLOWEEN
		UMAKE(MK_HALLOWEEN_NUM_1, 7101, 7102, 7103, 7104, 7105, 0, MONEY_100M);
		UMAKE(MK_HALLOWEEN_NUM_2, 7101, 7102, 7103, 7104, 7106, 0, MONEY_100M);
#endif

#ifdef USE_LOY_KRATHONG
		UMAKE(MK_LOY_KRATHONG_NUM, 7107, 7108, 0, 0, 1103, 0, MONEY_500M);
#endif

#else
		UMAKE(MK_MATS_00576, 576, 576, 576, 576, 0, 0, 0);//4x gj = pj or abticket
		UMAKE(MK_MATS_01437, 828, 1437, 1437, 1437, 0, 0, 0);//1x aps + 3x poe = aps or perfect

		UMAKE(MK_ELIXIR_VIT, 1017, 1017, 1017, 1017, 801, 0, 0);//4x vit = vit+
		UMAKE(MK_ELIXIR_INT, 1018, 1018, 1018, 1018, 802, 0, 0);//4x int = int+
		UMAKE(MK_ELIXIR_STR, 1092, 1092, 1092, 1092, 803, 0, 0);//4x str = str+
		UMAKE(MK_ELIXIR_DEX, 1093, 1093, 1093, 1093, 804, 0, 0);//4x dex = dex+
		UMAKE(MK_ELIXIR_ATK, 578, 578, 578, 578, 805, 0, 0);//4x e.dmg = e.dmg+
		UMAKE(MK_ELIXIR_DEF, 579, 579, 579, 579, 806, 0, 0);//4x e.def = d.def+
		UMAKE(MK_ANIMAL_NUM_TIGER1, ANIMAL_NUM_TIGER1, ANIMAL_NUM_TIGER1, 0, 0, 0, 0, 0);//tiger1 = tiger1/2
		UMAKE(MK_ANIMAL_NUM_BEAR1, ANIMAL_NUM_BEAR1, ANIMAL_NUM_BEAR1, 0, 0, 0, 0, 0);//bear1 = bear1/2
		UMAKE(MK_ANIMAL_NUM_CAT1, ANIMAL_NUM_CAT1, ANIMAL_NUM_CAT1, 0, 0, 0, 0, 0);//cat1 = cat1/2
		UMAKE(MK_ANIMAL_NUM_PIG1, ANIMAL_NUM_PIG1, ANIMAL_NUM_PIG1, 0, 0, 0, 0, 0);//pig1 = pig1/2
		UMAKE(MK_ANIMAL_NUM_BULL1, ANIMAL_NUM_BULL1, ANIMAL_NUM_BULL1, 0, 0, 0, 0, 0);//bull1 = bull1/2
		UMAKE(MK_ANIMAL_NUM_WOLF1, ANIMAL_NUM_WOLF1, ANIMAL_NUM_WOLF1, 0, 0, 0, 0, 0);//wolf1 = wolf1/2
		UMAKE(MK_ANIMAL_NUM_DEER1, ANIMAL_NUM_DEER1, ANIMAL_NUM_DEER1, 0, 0, 0, 0, 0);//deer1 = deer1/2
		UMAKE(MK_ANIMAL_NUM_LION1, ANIMAL_NUM_LION1, ANIMAL_NUM_LION1, 0, 0, 0, 0, 0);//lion1 = lion1/2
		UMAKE(MK_ANIMAL_NUM_CP1, ANIMAL_NUM_WOLF1, ANIMAL_NUM_DEER1, ANIMAL_NUM_LION1, 0, 1448, 0, 0);//wolf11 + deer1 + lion1 = cp500
		UMAKE(MK_ANIMAL_NUM_CP2, ANIMAL_NUM_WOLF2, ANIMAL_NUM_DEER2, ANIMAL_NUM_LION2, 0, 1499, 0, 0);//wolf2 + deer2 + lion2 = cp5000
		UMAKE(MK_EVENT_NUM_E1, 96522, 96522, 96522, 96522, 0, 0, 0);
		UMAKE(MK_EVENT_NUM_E2, 96523, 96523, 96523, 96523, 0, 0, 0);
		UMAKE(MK_EVENT_NUM_E3, 96524, 96524, 96524, 96524, 0, 0, 0);
#endif
		//        UMAKE(21, 96525, 96525, 96525, 96525, 0, 0, 0);
	}
	mINVENUI->Set();
}

void NPCUI::LButtonDown_010(int mX, int mY)
{
	int v5;
	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[612]);
	if (!mINVENUI->LBUTTONDOWN(mX, mY))
	{
		v5 = GetMakeItemIndex1(mX, mY);
		switch (v5)
		{
		case -1:
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY))
			{
				GSOUND::PlayClick();
				bIsClick[0] = 1;
			}
			else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[613], uX + 172, uY + 414, mX, mY))
			{
				GSOUND::PlayClick();
				bIsClick[1] = 1;
			}
			else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 56, uY + 10, mX, mY))
			{
				GSOUND::PlayClick();
				bIsClick[2] = 1;
			}
			else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 154, uY + 10, mX, mY))
			{
				GSOUND::PlayClick();
				bIsClick[3] = 1;
			}
			break;
		case 0:
			GSOUND::PlayClick();
			mCHOICEUI->Set(8, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
			break;
		case 1:
			GSOUND::PlayClick();
			mCHOICEUI->Set(9, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
			break;
		case 2:
			GSOUND::PlayClick();
			mCHOICEUI->Set(16, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
			break;
		case 3:
			GSOUND::PlayClick();
			mCHOICEUI->Set(17, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
			break;
		default:
			return;
		}
	}
}

void NPCUI::LButtonUp_010(int mX, int mY)
{
	int index01;
	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[612]);
	if (!mINVENUI->LBUTTONUP(mX, mY))
	{
		if (bIsClick[0])
		{
			bIsClick[0] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY))
				OffForClickNPC();
			return;
		}
		if (!bIsClick[1])
		{
			if (bIsClick[2])
			{
				bIsClick[2] = 0;
				if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 56, uY + 10, mX, mY))
					return;
				--uMinPage;
				if (uType)
				{
					if (uType == 1)
					{
						if (uMinPage < 20)
						{
							uMinPage = 20;
							return;
						}
					}
					else if (uType == 2)
					{
						if (uMinPage < 40)
						{
							uMinPage = 40;
							return;
						}
					}
					else if (uType == 3 && uMinPage < 60)
					{
						uMinPage = 60;
					}
					else if (uType == 4 && uMinPage < MK_DUST_WING)
					{
						uMinPage = MK_DUST_WING;
					}
				}
				else if (uMinPage < 0)
				{
					uMinPage = 0;
					return;
				}
			}
			else
			{
				if (!bIsClick[3])
					return;
				bIsClick[3] = 0;
				if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 154, uY + 10, mX, mY))
					return;
				if (++uMinPage > uMaxPage - 1)
				{
					uMinPage = uMaxPage - 1;
					return;
				}
			}
			Set();
			Off();
			return;
		}
		bIsClick[1] = 0;
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[613], uX + 172, uY + 414, mX, mY))
		{
			if (mMYINFO->mUseAvatar.aMoney < my.mCraft[uMinPage].money)
			{
				mBASICUI->Insert1(214);
				return;
			}
			if (mMYINFO->mUseAvatar.aKillOtherTribe < my.mCraft[uMinPage].cp)
			{
				mBASICUI->Insert1(871);
				return;
			}

			int tMaxCombine = 4;
			switch (uMinPage)
			{
#ifdef LNW33
			case MK_ANIMAL_NUM_1:
			case MK_ANIMAL_NUM_2:
		    //case MK_ANIMAL_NUM_3:
			break;
#endif
			case MK_WING_0: break;

#ifndef LNW33
			case MK_WING_1: tMaxCombine = 3; break;
			case MK_WING_2: tMaxCombine = 3; break;

#else
			case MK_WING_2: break;
				//case MK_WING_3: tMaxCombine = 2; break;
			case MK_WING_4: break;
			case MK_WING_5: break;
			case MK_WING_6: break;
			case MK_DUST_WING:
			case MK_DUST_CLOAK:
			case MK_DUST_ANIMAL:
			case MK_DUST_PET1:
			case MK_DUST_PET2: tMaxCombine = 1; break; 
			case MK_ELIXIR_NEW: tMaxCombine = 1; break;
#endif
			case 60: break;
			case 61: tMaxCombine = 3; break;
			default:
				for (index01 = 0; index01 < tMaxCombine; index01++)
				{
					if (uSlot[uMinPage].Val[index01] >= 1)
					{
						if (nPage[index01] == -1 || uInv[index01][0] != uSlot[uMinPage].Val[index01])
							break;
					}
					else if (nPage[index01] != -1)
					{
						break;
					}
				}
				if (index01 != tMaxCombine)
				{
					mBASICUI->Insert1(728);
					return;
				}
				goto LABEL_200;
			}

			for (index01 = 0; index01 < tMaxCombine; index01++)
			{
				if (nPage[index01] == -1)
				{
					mBASICUI->Insert1(728);
					return;
				}
			}
			//¤ÃÒ¿à·¾ªèÒ§
			switch (uMinPage)
			{
#ifdef LNW33
			case MK_ANIMAL_NUM_1:
				if (!IsValidMount5(uInv[0][0]) || !IsValidMount5(uInv[1][0]) || !IsValidMount5(uInv[2][0]) || uInv[3][0] != 92286)
				{
					mBASICUI->Insert1(728);
					return;
				}
				break;
			case MK_ANIMAL_NUM_2:
				if (!IsValidMount10(uInv[0][0]) || !IsValidMount10(uInv[1][0]) || !IsValidMount10(uInv[2][0]) || uInv[3][0] != 92287)
				{
					mBASICUI->Insert1(728);
					return;
				}
				break;
			case MK_ELIXIR_NEW:
				if (uInv[0][0] != 506 && uInv[0][0] != 507 && uInv[0][0] != 508 && uInv[0][0] != 509 && uInv[0][0] != 578 && uInv[0][0] != 579)
				{
					mBASICUI->Insert1(728); 
					return;
				}
				if (uInv[0][3] < 10)
				{
					mBASICUI->Insert1("Incorrect item quantity!");
					return;
				}
				if (uInv[1][0] != 0 || uInv[2][0] != 0 || uInv[3][0] != 0)
				{
					mBASICUI->Insert1(728);
					return;
				}
				break;

			//case MK_ANIMAL_NUM_3:
			//	if (!IsValidMount15(uInv[0][0]) || !IsValidMount15(uInv[1][0]) || !IsValidMount15(uInv[2][0]) || uInv[3][0] != 92288)
			//	{
			//		mBASICUI->Insert1(728);
			//		return;
			//	}
			//	break;
#endif


   //case 4:
   //    if ( (uInv[0][0] == 983 || uInv[0][0] == 2388) && (uInv[1][0] == 983 || uInv[1][0] == 2388) && (uInv[2][0] == 983 || uInv[2][0] == 2388) && (uInv[3][0] == 983 || uInv[3][0] == 2388) )
   //        goto LABEL_200;
   //    goto LABEL_199;
   //case 7:
   //    if ( mMYINFO->mUseAvatar.aKillOtherTribe < 300 )
   //        goto LABEL_177;
   //    v11 = 0;
   //    while ( 2 )
   //    {
   //        if ( v11 >= 4 )
   //        {
   //            if ( (uInv[0][0] == 576 || uInv[0][0] == 2390) && (uInv[1][0] == 576 || uInv[1][0] == 2390) && (uInv[2][0] == 576 || uInv[2][0] == 2390) && (uInv[3][0] == 576 || uInv[3][0] == 2390) )
   //                goto LABEL_200;
   //        }
   //        else if ( nPage[v11] != -1 )
   //        {
   //            ++v11;
   //            continue;
   //        }
   //        goto LABEL_199;
   //    }
   //case 8:
   //    if ( mMYINFO->mUseAvatar.aKillOtherTribe < 300 )
   //        goto LABEL_177;
   //    v12 = 0;
   //    while ( 2 )
   //    {
   //        if ( v12 >= 2 )
   //        {
   //            if ( (uInv[0][0] == 2476 || uInv[0][0] == 2482) && (uInv[1][0] == 2150 || uInv[1][0] == 1878) )
   //                goto LABEL_200;
   //        }
   //        else if ( nPage[v12] != -1 )
   //        {
   //            ++v12;
   //            continue;
   //        }
   //        goto LABEL_199;
   //    }
   //case 9:
   //    if ( mMYINFO->mUseAvatar.aKillOtherTribe < 10 )
   //        goto LABEL_177;
   //    v13 = 0;
   //    while ( 2 )
   //    {
   //        if ( v13 >= 4 )
   //        {
   //            if ( (uInv[0][0] == 1879 || uInv[0][0] == 1880 || uInv[0][0] == 1881) && (uInv[1][0] == 1879 || uInv[1][0] == 1880 || uInv[1][0] == 1881) && (uInv[2][0] == 1879 || uInv[2][0] == 1880 || uInv[2][0] == 1881) && (uInv[3][0] == 1879 || uInv[3][0] == 1880 || uInv[3][0] == 1881) )
   //                goto LABEL_200;
   //        }
   //        else if ( nPage[v13] != -1 )
   //        {
   //            ++v13;
   //            continue;
   //        }
   //        goto LABEL_199;
   //    }
   //case 10:
   //    if ( mMYINFO->mUseAvatar.aKillOtherTribe < 1000 )
   //        goto LABEL_177;
   //    v14 = 0;
   //    while ( 2 )
   //    {
   //        if ( v14 >= 4 )
   //        {
   //            if ( uInv[0][0] == 17086 && uInv[1][0] == 17089 && uInv[2][0] == 17090 && uInv[3][0] == 17093 )
   //                goto LABEL_200;
   //        }
   //        else if ( nPage[v14] != -1 )
   //        {
   //            ++v14;
   //            continue;
   //        }
   //        goto LABEL_199;
   //    }
   //case 11:
   //    if ( mMYINFO->mUseAvatar.aKillOtherTribe < 1000 )
   //        goto LABEL_177;
   //    v15 = 0;
   //    while ( 2 )
   //    {
   //        if ( v15 >= 4 )
   //        {
   //            if ( uInv[0][0] == 17087 && uInv[1][0] == 17088 && uInv[2][0] == 17091 && uInv[3][0] == 17092 )
   //                goto LABEL_200;
   //        }
   //        else if ( nPage[v15] != -1 )
   //        {
   //            ++v15;
   //            continue;
   //        }
   //        goto LABEL_199;
   //    }
   //case 12:
   //case 13:
   //case 14:
   //    if ( mMYINFO->mUseAvatar.aKillOtherTribe < 1000 )
   //        goto LABEL_177;
   //    v16 = 0;
   //    while ( 2 )
   //    {
   //        if ( v16 >= 4 )
   //        {
   //            if ( uInv[0][0] == 17102 && uInv[1][0] == 17103 && (uInv[2][0] == 1878 || uInv[2][0] == 2150) && uInv[3][0] == 17104 )
   //                goto LABEL_200;
   //        }
   //        else if ( nPage[v16] != -1 )
   //        {
   //            ++v16;
   //            continue;
   //        }
   //        goto LABEL_199;
   //    }
   //case 15:
   //    if ( mMYINFO->mUseAvatar.aMoney < 1000000 )
   //     {
   //         mBASICUI->Insert1(214);
   //         return;
   //     }
   //    v17 = 0;
   //    while ( 2 )
   //    {
   //        if ( v17 >= 4 )
   //        {
   //            if ( uInv[0][0] == 17111 && uInv[1][0] == 17111 && uInv[2][0] == 17111 && uInv[3][0] == 17111 )
   //                goto LABEL_200;
   //        }
   //        else if ( nPage[v17] != -1 )
   //        {
   //            ++v17;
   //            continue;
   //        }
   //        goto LABEL_199;
   //    }
   //case 16:
   //    if ( mMYINFO->mUseAvatar.aMoney < 2000000 )
   //    {
   //        mBASICUI->Insert1(214);
   //        return;
   //    }
   //    v18 = 0;
   //    while ( 2 )
   //    {
   //        if ( v18 >= 4 )
   //        {
   //            if ( uInv[0][0] == 17112 && uInv[1][0] == 17112 && uInv[2][0] == 17112 && uInv[3][0] == 17112 )
   //                goto LABEL_200;
   //        }
   //        else if ( nPage[v18] != -1 )
   //        {
   //            ++v18;
   //            continue;
   //        }
   //        goto LABEL_199;
   //    }
			case MK_WING_0:
				//for ( index01 = 0; index01 < 4; index01++ )
				//{
				//    if ( nPage[index01] != -1 )
				//    {
				//        continue;
				//    }
				//    goto LABEL_199;
				//}
				if (
					uInv[0][0] != 695 && uInv[0][0] != 2387 ||
					uInv[1][0] != 695 && uInv[1][0] != 2387 ||
					uInv[2][0] != 695 && uInv[2][0] != 2387 ||
					uInv[3][0] != 126 && uInv[3][0] != 129 &&
					uInv[3][0] != 132 && uInv[3][0] != 135 &&
					uInv[3][0] != 138 && uInv[3][0] != 141 &&
					uInv[3][0] != 144 && uInv[3][0] != 147 &&
					uInv[3][0] != 150
					)
				{
					mBASICUI->Insert1(728);
					return;
				}
				break;
			case MK_WING_1:
				//for ( index01 = 0; index01 < 3; index01++ )
				//{
				//    if ( nPage[index01] != -1 )
				//    {
				//        continue;
				//    }
				//    goto LABEL_199;
				//}
//				if (
//					(uInv[0][0] != 695 && uInv[0][0] != 2387) ||
//					(uInv[1][0] != 695 && uInv[1][0] != 2387) ||
//					(uInv[2][0] != 695 && uInv[2][0] != 2387) ||
//#ifndef LNW33
//					(uInv[3][0] > 0)
//#else
//					(uInv[3][0] != 695 && uInv[3][0] != 2387)
//#endif
//					)
//				{
//					mBASICUI->Insert1(728);
//					return;
//				}
//				break;
#ifndef LNW33
			case MK_WING_2:
				if ((uInv[0][0] != (uSlot[uMinPage].Val[0] + mMYINFO->mUseAvatar.aPreviousTribe)) ||
					(uInv[0][4] != 40) ||
					(uInv[1][0] != (uSlot[uMinPage].Val[1] + mMYINFO->mUseAvatar.aPreviousTribe)) ||
					(uInv[1][4] != 40) ||
					(uInv[2][0] != 2150 && uInv[2][0] != 1878) || uInv[3][0] > 0
					)
				{
					mBASICUI->Insert1(728);
					return;
				}
				break;
#else
			case MK_WING_2:
				if (
					(uInv[0][0] != (uSlot[uMinPage].Val[0] + mMYINFO->mUseAvatar.aPreviousTribe)) ||
					(uInv[1][0] != (uSlot[uMinPage].Val[1] + mMYINFO->mUseAvatar.aPreviousTribe)) ||
					(uInv[2][0] != (uSlot[uMinPage].Val[2] + mMYINFO->mUseAvatar.aPreviousTribe)) ||
					(uInv[3][0] != uSlot[uMinPage].Val[3])
					)
				{
					mBASICUI->Insert1(728);
					return;
				}
				break;
				//case MK_WING_3:
				//    if ( ( uInv[0][0] != ( uSlot[uMinPage].Val[0] + mMYINFO->mUseAvatar.aPreviousTribe ) ) || ( uInv[0][4] < 33 ) ||
				//         ( uInv[1][0] != ( uSlot[uMinPage].Val[1] + mMYINFO->mUseAvatar.aPreviousTribe ) ) || ( uInv[1][4] < 33 )
				//        )
				//    {
				//        mBASICUI->Insert1(728);
				//        return;
				//    }
				//    break;
			case MK_WING_4:
				if ((uInv[0][0] != 1407) || (uInv[1][0] != 1407) || (uInv[2][0] != 1407) || (uInv[3][0] != 92289))
				{
					mBASICUI->Insert1(728);
					return;
				}
				break;
			case MK_DUST_WING:
			case MK_DUST_CLOAK:
			case MK_DUST_ANIMAL:
			case MK_DUST_PET1:
			case MK_DUST_PET2:
				if ((uInv[0][0] != 92291) || (uInv[1][0] != 0) || (uInv[2][0] != 0) || (uInv[3][0] != 0))
				{
					mBASICUI->Insert1(728);
					return;
				}
				if (uInv[0][3] != uSlot[uMinPage].Count[0])
				{
					mBASICUI->Insert1("Incorrect crafting dust Qty!");
					return;
				}
				break;
			

			//case MK_WING_5:
			//    if ( ( uInv[0][0] != 1401 ) || ( uInv[1][0] != 1401 ) || ( uInv[2][0] != 1401 ) || ( uInv[3][0] != 92290) )
			//    {
			//        mBASICUI->Insert1(728);
			//        return;
			//    }
			//    break;

				//case MK_WING_6:
				//if ( ( uInv[0][0] != 1403 ) || ( uInv[1][0] != 1403 ) || ( uInv[2][0] != 92290 ) || ( uInv[3][0] != 92290 ) )
				//{
				//    mBASICUI->Insert1(728);
				//    return;
				//}
				//break;
#endif
			case 60:
				//for ( index01 = 0; index01 < 4; index01++ )
				//{
				//    if ( nPage[index01] != -1 )
				//    {
				//        continue;
				//    }
				//    goto LABEL_199;
				//}
				if (!mITEM->IsHeroSet(uMinPage, uInv[0][0]) && uInv[1][0] == 2475 && (uInv[2][0] == 2150 || uInv[2][0] == 1878) && (uInv[3][0] == 2150 || uInv[3][0] == 1878))
				{
					mBASICUI->Insert1(728);
					return;
				}
				break;
			case 61:
				//for ( index01 = 0; index01 < 3; index01++ )
				//{
				//    if ( nPage[index01] != -1 )
				//    {
				//        continue;
				//    }
				//    goto LABEL_199;
				//}
				if (!mITEM->IsHeroSet(uMinPage, uInv[0][0]) && (uInv[1][0] == 2150 || uInv[1][0] == 1878) && (uInv[2][0] == 2150 || uInv[2][0] == 1878))
				{
					mBASICUI->Insert1(728);
					return;
				}
				break;
			default:
				for (index01 = 0; index01 < tMaxCombine; index01++)
				{
					if (uSlot[uMinPage].Val[index01] > 0)
					{
						if (uInv[index01][0] != uSlot[uMinPage].Val[index01])
						{
							mBASICUI->Insert1(728);
							return;
						}
					}
				}
				break;
			}
		LABEL_200:
			if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
			{
#ifdef LNW33
				switch (uMinPage)
				{
				case MK_ANIMAL_NUM_1:
				case MK_ANIMAL_NUM_2:
			    //case MK_ANIMAL_NUM_3:
				case MK_WING_0:
				case MK_WING_2:
				case MK_WING_4:
				case MK_WING_5:
					mCBOXUI->Set(1000, 2752, "");
					return;
				}
#endif
				mTRANSFER->T_MAKE_ITEM_SEND(uMinPage, nPage[0], nIndex[0], nPage[1], nIndex[1], nPage[2], nIndex[2], nPage[3], nIndex[3]);
				mMYINFO->mCheckSendItemPacket = 1;
				mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
			}
		}
	}
}

void NPCUI::Draw_010(int mX, int mY)
{
	ITEM_INFO* v27;
	char tString[1000];
	int i;
	static const int elixirIconPool[] = { 506, 507, 508, 509, 578, 579 };

	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[612]);
	if (uType == 2)
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[3785], uX, uY);
	else
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[612], uX, uY);
	switch (uType)
	{
	case 1:
		sprintf(tString, "%d / %d", uMinPage - 19, uMaxPage - 20);
		break;
	case 2:
		sprintf(tString, "%d / %d", uMinPage - 39, uMaxPage - 40);
		break;
	case 3:
		sprintf(tString, "%d / %d", uMinPage - 59, uMaxPage - 60);
		break;
	case 4:
		sprintf(tString, "%d / %d", uMinPage - 79, uMaxPage - 80);
		break;
	default:
		sprintf(tString, "%d / %d", uMinPage + 1, uMaxPage);
		break;
	}
	mUTIL->DrawFont2D(tString, (uX + 114) - mUTIL->ReturnStringLength(tString) / 2, (uY + 13), 3);
	if (my.mCraft[uMinPage].cp)
	{
		sprintf(tString, "%s : %d %s", mMESSAGE->Return(215), my.mCraft[uMinPage].cp, mMESSAGE->Return(239));
		mUTIL->DrawFont2D(tString, uX + 15, uY + 415, 21);
	}
	else if (my.mCraft[uMinPage].money)
	{
		char tMoneyString[1000];
		int tColorNumber = 0;
		mUTIL->ChangeMoneyToString(my.mCraft[uMinPage].money, tMoneyString, &tColorNumber);
		sprintf(tString, "%s : %s %s", mMESSAGE->Return(215), tMoneyString, mMESSAGE->Return(216));
		mUTIL->DrawFont2D(tString, uX + 15, uY + 415, 21);
	}
	switch (uMinPage)
	{
	case MK_WING_0:
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[3787], uX + 167, uY + 74);
		break;
	}

	int tValue;
	for (i = 0; i < 4; i++)
	{
		if (uSlot[uMinPage].Val[i] >= 1)
		{
			tValue = uSlot[uMinPage].Val[i];

			if (uMinPage == MK_ELIXIR_NEW && i == 0)
			{
				DWORD currentTime = GetTickCount();
				if (currentTime > dwElixirIconTime + 1000)
				{
					dwElixirIconTime = currentTime;
					nElixirIconIndex++;
					if (nElixirIconIndex >= 4)
					{
						nElixirIconIndex = 0;
					}
				}
				tValue = elixirIconPool[nElixirIconIndex];
			}
			else if (uMinPage == 42 && i < 2)
			{
				tValue += mMYINFO->mUseAvatar.aPreviousTribe;
			}

			v27 = mITEM->Search(tValue);
			if (v27)
			{
				if (v27->iSort == 7 || v27->iSort == 11)
					Img2::Display(v27->iDataNumber2D - 1, uX + 52 * i + 24, uY + 87);
				else
					Img2::Display(v27->iDataNumber2D - 1, uX + 52 * i + 11, uY + 74);
			}
		}
		if (uSlot[uMinPage].Count[i] > 0)
		{
			sprintf(tString, "%d", uSlot[uMinPage].Count[i]);
			mUTIL->DrawFont2D(tString, uX + 52 * i + 11, uY + 107, 3);
			break;
		}
	}
	if (uSlot[uMinPage].Val[4] > 0)
	{
		tValue = uSlot[uMinPage].Val[4];
		if (uMinPage == 42)
			tValue += mMYINFO->mUseAvatar.aPreviousTribe;
		v27 = mITEM->Search(tValue);
		if (v27)
		{
			if (v27->iSort == 7 || v27->iSort == 11)
				Img2::Display(v27->iDataNumber2D - 1, uX + 102, uY + 193);
			else
				Img2::Display(v27->iDataNumber2D - 1, uX + 89, uY + 180);
		}
	}
	if (uMinPage == MK_DUST_WING)
	{
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[3787], uX + 89, uY + 180);
	}
	if (uMinPage == MK_DUST_PET1)
	{
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[3147], uX + 89, uY + 180);
	}
	if (uMinPage == MK_DUST_PET2)
	{
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[3148], uX + 89, uY + 180);
	}
	for (i = 0; i < 4; i++)
	{
		if (nPage[i] != -1)
		{
			v27 = mITEM->Search(uInv[i][0]);
			if (v27)
			{
				if (v27->iSort == 7 || v27->iSort == 11)
					Img2::Display(v27->iDataNumber2D - 1, uX + 52 * i + 24, uY + 340);
				else
					Img2::Display(v27->iDataNumber2D - 1, uX + 52 * i + 11, uY + 327);
			}
			if (uInv[i][3] > 0)
			{
				sprintf(tString, "%d", uInv[i][3]);
				mUTIL->DrawFont2D(tString, uX + 52 * i + 11, uY + 360, 3);
			}
		}
	}
	if (bIsClick[0])
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
	if (bIsClick[1])
	{
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[614], uX + 172, uY + 414);
	}
	else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[613], uX + 172, uY + 414, mX, mY))
	{
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[613], uX + 172, uY + 414);
	}
	if (bIsClick[2])
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 56, uY + 10);
	if (bIsClick[3])
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 154, uY + 10);
}

void NPCUI::DrawForRollover_010(int mX, int mY)
{
	int v4;

	int iIndex = 0,
		tValue = 0,
		tSocket1 = 0,
		tSocket2 = 0,
		tSocket3 = 0;

	if (!mINVENUI->DrawForRollover(mX, mY))
	{
		v4 = GetMakeItemIndex1(mX, mY);
		if (v4 != -1)
		{
			iIndex = 0;
			tValue = 0;
			tSocket1 = 0;
			tSocket2 = 0;
			tSocket3 = 0;

			switch (v4)
			{

				//hover input items
			case 0:
			case 1:
			case 2:
			case 3:
				iIndex = uInv[v4][0];
				tValue = uInv[v4][4];
				tSocket1 = uInv[v4][6];
				tSocket2 = uInv[v4][7];
				tSocket3 = uInv[v4][8];
				break;

				//hover require items
			case 4://require item no.1
			case 5:
			case 6:
			case 7:

				//hover result items
			case 8:
				iIndex = uSlot[uMinPage].Val[v4 - 4];

#ifdef LNW33
				if (uMinPage == MK_WING_2 || uMinPage == MK_WING_3)
				{
					if (v4 == 4 || v4 == 5 || v4 == 6 || v4 == 8)
					{
						//if(v4 != 8)
						//    tValue = 33;
						iIndex += mMYINFO->mUseAvatar.aPreviousTribe;
			}
		}
#else
				if (uMinPage == MK_WING_2)
				{
					if (v4 == 4 || v4 == 5 || v4 == 8)
					{
						tValue = 40;
						iIndex += mMYINFO->mUseAvatar.aPreviousTribe;
					}
				}
#endif
				break;
	}

			if (iIndex != 0)
				mINVENUI->IsFindItem(mX, mY, iIndex, 0, tValue, 1, tSocket1, tSocket2, tSocket3, 0, 0, 0, 0, 0, 0);
}
	}
}

int NPCUI::GetMakeItemIndex1(int mX, int mY)
{
	int result;

	if (!mActive || nWorkIdx != 10)
		return -1;
	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[612]);
	if (mX <= uX + 11 || mX >= uX + 61 || mY <= uY + 327 || mY >= uY + 377)
	{
		if (mX <= uX + 63 || mX >= uX + 113 || mY <= uY + 327 || mY >= uY + 377)
		{
			if (mX <= uX + 115 || mX >= uX + 165 || mY <= uY + 327 || mY >= uY + 377)
			{
				if (mX <= uX + 167 || mX >= uX + 217 || mY <= uY + 327 || mY >= uY + 377)
				{
					if (mX <= uX + 11 || mX >= uX + 61 || mY <= uY + 74 || mY >= uY + 124)
					{
						if (mX <= uX + 63 || mX >= uX + 113 || mY <= uY + 74 || mY >= uY + 124)
						{
							if (mX <= uX + 115 || mX >= uX + 165 || mY <= uY + 74 || mY >= uY + 124)
							{
								if (mX <= uX + 167 || mX >= uX + 217 || mY <= uY + 74 || mY >= uY + 124)
								{
									if (mX <= uX + 89 || mX >= uX + 139 || mY <= uY + 180 || mY >= uY + 230)
									{
										result = -1;
									}
									else if (uSlot[uMinPage].Val[4] <= 0)
									{
										result = -1;
									}
									else
									{
										result = 8;
									}
								}
								else if (uSlot[uMinPage].Val[3] <= 0)
								{
									result = -1;
								}
								else
								{
									result = 7;
								}
							}
							else if (uSlot[uMinPage].Val[2] <= 0)
							{
								result = -1;
							}
							else
							{
								result = 6;
							}
						}
						else if (uSlot[uMinPage].Val[1] <= 0)
						{
							result = -1;
						}
						else
						{
							result = 5;
						}
					}
					else if (uSlot[uMinPage].Val[0] <= 0)
					{
						result = -1;
					}
					else
					{
						result = 4;
					}
				}
				else if (nPage[3] == -1)
				{
					result = -1;
				}
				else
				{
					result = 3;
				}
			}
			else if (nPage[2] == -1)
			{
				result = -1;
			}
			else
			{
				result = 2;
			}
		}
		else if (nPage[1] == -1)
		{
			result = -1;
		}
		else
		{
			result = 1;
		}
	}
	else if (nPage[0] == -1)
	{
		result = -1;
	}
	else
	{
		result = 0;
	}
	return result;
}

int NPCUI::GetMakeItemIndex2(int mX, int mY)
{
	int result;

	if (!mActive || nWorkIdx != 10)
		return -1;
	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[612]);
	if (mX <= uX + 11 || mX >= uX + 61 || mY <= uY + 327 || mY >= uY + 377)
	{
		if (mX <= uX + 63 || mX >= uX + 113 || mY <= uY + 327 || mY >= uY + 377)
		{
			if (mX <= uX + 115 || mX >= uX + 165 || mY <= uY + 327 || mY >= uY + 377)
			{
				if (mX <= uX + 167 || mX >= uX + 217 || mY <= uY + 327 || mY >= uY + 377)
				{
					result = -1;
				}
				else if (nPage[3] == -1)
				{
					result = 3;
				}
				else
				{
					result = -1;
				}
			}
			else if (nPage[2] == -1)
			{
				result = 2;
			}
			else
			{
				result = -1;
			}
		}
		else if (nPage[1] == -1)
		{
			result = 1;
		}
		else
		{
			result = -1;
		}
	}
	else if (nPage[0] == -1)
	{
		result = 0;
	}
	else
	{
		result = -1;
	}
	return result;
}

void NPCUI::RButtonDown_010(int mX, int mY)
{
	int v5;

	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[612]);
	if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[612], uX, uY, mX, mY))
	{
		v5 = GetMakeItemIndex1(mX, mY);
		if (v5 != -1)
		{
			if (mITEM->Search(uInv[v5][0]))
			{
				mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][0] = uInv[v5][0];
				mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][1] = uInv[v5][1];
				mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][2] = uInv[v5][2];
				mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][3] = uInv[v5][3];
				mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][4] = uInv[v5][4];
				mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][5] = uInv[v5][5];
				mMYINFO->mUseAvatar.aInvenSocket[nPage[v5]][nIndex[v5]][0] = uInv[v5][6];
				mMYINFO->mUseAvatar.aInvenSocket[nPage[v5]][nIndex[v5]][1] = uInv[v5][7];
				mMYINFO->mUseAvatar.aInvenSocket[nPage[v5]][nIndex[v5]][2] = uInv[v5][8];
				nPage[v5] = -1;
				nIndex[v5] = 0;
				uInv[v5][0] = 0;
				uInv[v5][1] = 0;
				uInv[v5][2] = 0;
				uInv[v5][3] = 0;
				uInv[v5][4] = 0;
				uInv[v5][5] = 0;
				uInv[v5][6] = 0;
				uInv[v5][7] = 0;
				uInv[v5][8] = 0;
			}
		}
	}
}

#pragma endregion NPC010



#pragma region NPC017
//make skill
void NPCUI::Init_017(void)
{
	int i;

	if (nInfo->nTribe - 2 == mMYINFO->mUseAvatar.aTribe)
	{
		nWorkIdx = 17;
		for (i = 0; i < 100; ++i)
			bIsClick[i] = 0;
		uMinPage = 0;
		//uMaxPage = 3;
		//uSlot[0].Val[0] = 1054;
		//uSlot[0].Val[1] = 1055;
		//uSlot[0].Val[2] = 1056;
		//uSlot[0].Val[3] = 1057;
		//uSlot[0].Val[4] = 90567;
		//uSlot[0].Val[5] = 0;
		//uSlot[1].Val[0] = 1058;
		//uSlot[1].Val[1] = 1059;
		//uSlot[1].Val[2] = 1060;
		//uSlot[1].Val[3] = 1061;
		//uSlot[1].Val[4] = 90568;
		//uSlot[1].Val[5] = 0;
		//uSlot[2].Val[0] = 1062;
		//uSlot[2].Val[1] = 1063;
		//uSlot[2].Val[2] = 1064;
		//uSlot[2].Val[3] = 1065;
		//uSlot[2].Val[4] = 90569;
		//uSlot[2].Val[5] = 0;

		UMAKE(0, 1054, 1055, 1056, 1057, 90567, 0, 0);
		UMAKE(1, 1058, 1059, 1060, 1061, 90568, 0, 0);
		UMAKE(2, 1062, 1063, 1064, 1065, 90569, 0, 0);
#ifdef __REBIRTH__
		UMAKE(3, 99301, 99302, 99303, 99304, (1069 + mMYINFO->mUseAvatar.aPreviousTribe), 0, 0);
#else
		//UMAKE( 3, 99301, 99301, 99301, 99301, (1069 + mMYINFO->mUseAvatar.aPreviousTribe), 0, 0 );
#endif

		mINVENUI->Set();
	}
	else
	{
		mBASICUI->Insert1(143);
	}
}

void NPCUI::LButtonDown_017(int mX, int mY)
{
	int v5;

	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[957]);
	if (!mINVENUI->LBUTTONDOWN(mX, mY))
	{
		v5 = GetMakeSkillIndex1(mX, mY);
		if (v5 == -1)
		{
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY))
			{
				GSOUND::PlayClick();
				bIsClick[0] = 1;
			}
			else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[958], uX + 172, uY + 414, mX, mY))
			{
				GSOUND::PlayClick();
				bIsClick[1] = 1;
			}
			else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 56, uY + 10, mX, mY))
			{
				GSOUND::PlayClick();
				bIsClick[2] = 1;
			}
			else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 154, uY + 10, mX, mY))
			{
				GSOUND::PlayClick();
				bIsClick[3] = 1;
			}
		}
		else
		{
			switch (v5)
			{
			case 0:
				GSOUND::PlayClick();
				mCHOICEUI->Set(8, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
				break;
			case 1:
				GSOUND::PlayClick();
				mCHOICEUI->Set(9, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
				break;
			case 2:
				GSOUND::PlayClick();
				mCHOICEUI->Set(16, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
				break;
			case 3:
				GSOUND::PlayClick();
				mCHOICEUI->Set(17, nPage[v5] + 100 * v5, nIndex[v5], uInv[v5][0], uInv[v5][1], uInv[v5][2], uInv[v5][3], uInv[v5][4], uInv[v5][5], 0, 0, 0);
				break;
			default:
				return;
			}
		}
	}
}

void NPCUI::LButtonUp_017(int mX, int mY)
{
	int i;

	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[957]);
	if (!mINVENUI->LBUTTONUP(mX, mY))
	{
		if (bIsClick[0])
		{
			bIsClick[0] = 0;
			if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6, mX, mY))
				OffForClickNPC();
			return;
		}
		if (!bIsClick[1])
		{
			if (bIsClick[2])
			{
				bIsClick[2] = 0;
				if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[995], uX + 56, uY + 10, mX, mY))
					return;
				if (--uMinPage < 0)
				{
					uMinPage = 0;
					return;
				}
			}
			else
			{
				if (!bIsClick[3])
					return;
				bIsClick[3] = 0;
				if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[996], uX + 154, uY + 10, mX, mY))
					return;
				if (++uMinPage > uMaxPage - 1)
				{
					uMinPage = uMaxPage - 1;
					return;
				}
			}
			Set();
			Off();
			return;
		}
		bIsClick[1] = 0;
		if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[958], uX + 172, uY + 414, mX, mY))
		{
			for (i = 0; i < 4; ++i)
			{
				if (uSlot[uMinPage].Val[i] >= 1)
				{
					if (nPage[i] == -1 || uInv[i][0] != uSlot[uMinPage].Val[i])
						break;
				}
				else if (nPage[i] != -1)
				{
					break;
				}
			}
			if (i >= 4)
			{
				if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
				{
					mTRANSFER->T_MAKE_SKILL_SEND(uMinPage, nPage[0], nIndex[0], nPage[1], nIndex[1], nPage[2], nIndex[2], nPage[3], nIndex[3]);
					mMYINFO->mCheckSendItemPacket = 1;
					mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
				}
			}
			else
			{
				mBASICUI->Insert1(729);
			}
		}
	}
}

void NPCUI::Draw_017(int mX, int mY)
{
	ITEM_INFO* v11;
	char tString[1000];
	int i;
	int v16;

	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[957]);
	GIMAGE2D::Display(&mGDATA->mUI_MAIN[957], uX, uY);
	sprintf(tString, "%d / %d", uMinPage + 1, uMaxPage);
	mUTIL->DrawFont2D(tString, (uX + 114) - mUTIL->ReturnStringLength(tString) / 2, (uY + 13), 3);
	for (i = 0; i < 4; ++i)
	{
		if (uSlot[uMinPage].Val[i] >= 1)
		{
			v11 = mITEM->Search(uSlot[uMinPage].Val[i]);
			if (v11)
			{
				v16 = v11->iDataNumber2D - 1;
				if (v11->iSort == 7 || v11->iSort == 11)
					Img2::Display(v16, uX + 52 * i + 24, uY + 87);
				else
					Img2::Display(v16, uX + 52 * i + 11, uY + 74);
			}
		}
	}
	if (uSlot[uMinPage].Val[4] > 0)
	{
		v11 = mITEM->Search(uSlot[uMinPage].Val[4]);
		if (v11)
		{
			if (v11->iSort == 7 || v11->iSort == 11)
				Img2::Display(v11->iDataNumber2D - 1, uX + 102, uY + 193);
			else
				Img2::Display(v11->iDataNumber2D - 1, uX + 89, uY + 180);
		}
	}
	for (i = 0; i < 4; ++i)
	{
		if (nPage[i] != -1)
		{
			v11 = mITEM->Search(uInv[i][0]);
			if (v11)
			{
				if (v11->iSort == 7 || v11->iSort == 11)
					Img2::Display(v11->iDataNumber2D - 1, uX + 52 * i + 24, uY + 340);
				else
					Img2::Display(v11->iDataNumber2D - 1, uX + 52 * i + 11, uY + 327);
			}
		}
	}
	if (bIsClick[0])
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 8, uY + 6);
	if (bIsClick[1])
	{
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[959], uX + 172, uY + 414);
	}
	else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[958], uX + 172, uY + 414, mX, mY))
	{
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[958], uX + 172, uY + 414);
	}
	if (bIsClick[2])
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[995], uX + 56, uY + 10);
	if (bIsClick[3])
		GIMAGE2D::Display(&mGDATA->mUI_MAIN[996], uX + 154, uY + 10);
}

void NPCUI::DrawForRollover_017(int mX, int mY)
{
	int v4;

	if (!mINVENUI->DrawForRollover(mX, mY))
	{
		v4 = GetMakeSkillIndex1(mX, mY);
		if (v4 != -1)
		{
			switch (v4)
			{
			case 0:
			case 1:
			case 2:
			case 3:
				mINVENUI->IsFindItem(mX, mY, uInv[v4][0], 0, uInv[v4][4], 1, uInv[v4][6], uInv[v4][7], uInv[v4][8], 0, 0, 0, 0, 0, 0);
				break;
			case 4:
				mINVENUI->IsFindItem(mX, mY, uSlot[uMinPage].Val[0], 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
				break;
			case 5:
				mINVENUI->IsFindItem(mX, mY, uSlot[uMinPage].Val[1], 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
				break;
			case 6:
				mINVENUI->IsFindItem(mX, mY, uSlot[uMinPage].Val[2], 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
				break;
			case 7:
				mINVENUI->IsFindItem(mX, mY, uSlot[uMinPage].Val[3], 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
				break;
			case 8:
				mINVENUI->IsFindItem(mX, mY, uSlot[uMinPage].Val[4], 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
				break;
			default:
				return;
			}
		}
	}
}

int NPCUI::GetMakeSkillIndex1(int mX, int mY)
{
	int result;

	if (!mActive || nWorkIdx != 17)
		return -1;
	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[957]);
	if (mX <= uX + 11 || mX >= uX + 61 || mY <= uY + 327 || mY >= uY + 377)
	{
		if (mX <= uX + 63 || mX >= uX + 113 || mY <= uY + 327 || mY >= uY + 377)
		{
			if (mX <= uX + 115 || mX >= uX + 165 || mY <= uY + 327 || mY >= uY + 377)
			{
				if (mX <= uX + 167 || mX >= uX + 217 || mY <= uY + 327 || mY >= uY + 377)
				{
					if (mX <= uX + 11 || mX >= uX + 61 || mY <= uY + 74 || mY >= uY + 124)
					{
						if (mX <= uX + 63 || mX >= uX + 113 || mY <= uY + 74 || mY >= uY + 124)
						{
							if (mX <= uX + 115 || mX >= uX + 165 || mY <= uY + 74 || mY >= uY + 124)
							{
								if (mX <= uX + 167 || mX >= uX + 217 || mY <= uY + 74 || mY >= uY + 124)
								{
									if (mX <= uX + 89 || mX >= uX + 139 || mY <= uY + 180 || mY >= uY + 230)
									{
										result = -1;
									}
									else if (uSlot[uMinPage].Val[4] <= 0)
									{
										result = -1;
									}
									else
									{
										result = 8;
									}
								}
								else if (uSlot[uMinPage].Val[3] <= 0)
								{
									result = -1;
								}
								else
								{
									result = 7;
								}
							}
							else if (uSlot[uMinPage].Val[2] <= 0)
							{
								result = -1;
							}
							else
							{
								result = 6;
							}
						}
						else if (uSlot[uMinPage].Val[1] <= 0)
						{
							result = -1;
						}
						else
						{
							result = 5;
						}
					}
					else if (uSlot[uMinPage].Val[0] <= 0)
					{
						result = -1;
					}
					else
					{
						result = 4;
					}
				}
				else if (nPage[3] == -1)
				{
					result = -1;
				}
				else
				{
					result = 3;
				}
			}
			else if (nPage[2] == -1)
			{
				result = -1;
			}
			else
			{
				result = 2;
			}
		}
		else if (nPage[1] == -1)
		{
			result = -1;
		}
		else
		{
			result = 1;
		}
	}
	else if (nPage[0] == -1)
	{
		result = -1;
	}
	else
	{
		result = 0;
	}
	return result;
}

int NPCUI::GetMakeSkillIndex2(int mX, int mY)
{
	int result;

	if (!mActive || nWorkIdx != 17)
		return -1;
	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[957]);
	if (mX <= uX + 11 || mX >= uX + 61 || mY <= uY + 327 || mY >= uY + 377)
	{
		if (mX <= uX + 63 || mX >= uX + 113 || mY <= uY + 327 || mY >= uY + 377)
		{
			if (mX <= uX + 115 || mX >= uX + 165 || mY <= uY + 327 || mY >= uY + 377)
			{
				if (mX <= uX + 167 || mX >= uX + 217 || mY <= uY + 327 || mY >= uY + 377)
				{
					result = -1;
				}
				else if (nPage[3] == -1)
				{
					result = 3;
				}
				else
				{
					result = -1;
				}
			}
			else if (nPage[2] == -1)
			{
				result = 2;
			}
			else
			{
				result = -1;
			}
		}
		else if (nPage[1] == -1)
		{
			result = 1;
		}
		else
		{
			result = -1;
		}
	}
	else if (nPage[0] == -1)
	{
		result = 0;
	}
	else
	{
		result = -1;
	}
	return result;
}

void NPCUI::RButtonDown_017(int mX, int mY)
{
	int v5;

	mMYINFO->AdjustScreenCoord(299, 764, 182, &uX, &uY);
	uX = (uX + 23) - GIMAGE2D::GetXSize(&mGDATA->mUI_MAIN[957]);
	if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[957], uX, uY, mX, mY))
	{
		v5 = GetMakeSkillIndex1(mX, mY);
		if (v5 != -1)
		{
			if (mITEM->Search(uInv[v5][0]))
			{
				mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][0] = uInv[v5][0];
				mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][1] = uInv[v5][1];
				mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][2] = uInv[v5][2];
				mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][3] = uInv[v5][3];
				mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][4] = uInv[v5][4];
				mMYINFO->mUseAvatar.aInventory[nPage[v5]][nIndex[v5]][5] = uInv[v5][5];
				mMYINFO->mUseAvatar.aInvenSocket[nPage[v5]][nIndex[v5]][0] = uInv[v5][6];
				mMYINFO->mUseAvatar.aInvenSocket[nPage[v5]][nIndex[v5]][1] = uInv[v5][7];
				mMYINFO->mUseAvatar.aInvenSocket[nPage[v5]][nIndex[v5]][2] = uInv[v5][8];
				nPage[v5] = -1;
				nIndex[v5] = 0;
				uInv[v5][0] = 0;
				uInv[v5][1] = 0;
				uInv[v5][2] = 0;
				uInv[v5][3] = 0;
				uInv[v5][4] = 0;
				uInv[v5][5] = 0;
				uInv[v5][6] = 0;
				uInv[v5][7] = 0;
				uInv[v5][8] = 0;
			}
		}
	}
}

#pragma endregion NPC017
