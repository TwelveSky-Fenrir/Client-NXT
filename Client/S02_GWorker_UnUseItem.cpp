#include <H01_Platform.h>

/*




    switch (ttItem->iIndex)
    {
    case 512:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            PrintBasic(1677);
        }
        break;
    case 530:
        wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
        wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
        SetPlaySound(296);
        PrintBasic(1766);
        break;
    case 536:
        if (r->tResult == 1 || r->tResult == 2)
            goto LABEL_1375;
        if (r->tResult == 3)
        {
            PrintBasic(117);
        }
        break;
    case 537:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            PrintBasic(1851);
        }
        break;
    case 552:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            PrintBasic(1946);
        }
        return;
    case 2396:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            P2999;
        }
        return;
    case 554:
        if (!r->tResult)
        {
            wAvatar.aB4GStrElixir = 1;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(2008);
        }
        return;
    case 555:
        if (!r->tResult)
        {
            wAvatar.aB4GHPElixir = 1;
            mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(2009);
        }
        return;
    case 556:
        if (!r->tResult)
        {
            wAvatar.aB4GDexElixir = 1;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(2010);
        }
        return;
    case 557:
        if (!r->tResult)
        {
            wAvatar.aB4GMPElixir = 1;
            mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(2011);
        }
        return;
    case 559:
        if (r->tResult)
            return;
        wAvatar.aAnimal[r->tValue] = 559;
        SetUseItem(ttItem->iIndex, r->tPage, r->tIndex, 1223);
        return;
    case 577:
    case 1242:
        if (!r->tResult)
        {
            wAvatar.aZone050Time += 30;
            SetPlaySound(296);
            ClearInv( r->tPage, r->tIndex );
            PrintBasic(1897);
        }
        return;
    case 580:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            PrintBasic(1961);
        }
        return;
    case 581:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            PrintBasic(1963);
        }
        return;
    case 582:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            PrintBasic(1965);
        }
        return;
    case 588:
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aCriticalSpeedTime += 10;
        ClearInv( r->tPage, r->tIndex );
        GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 0);
        P2999;
        return;
    case 589:
        if (r->tResult)
        {
            if (r->tResult == 1)
            {
                ClearInv( r->tPage, r->tIndex );
                if (r->tValue == 1)
                {
                    wAvatar.aAnimalAbsorbTime += 600;
                    PrintBasic(2318);
                }
                else if (r->tValue == 2)
                {
                    wAvatar.aAnimalTime += 900;
                    PrintBasic(2130);
                }
                else if (r->tValue < 0)
                {
                    wAvatar.aAutoBuffTime = -r->tValue;
                    PrintBasic(2132);
                }
            }
        }
        else
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
        }
        P2999;
        return;
    case 590:
        if (r->tResult)
        {
            PrintBasic(2023);
        }
        else
        {
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(2018);
        }
        return;
    case 591:
        if (!r->tResult)
        {
            SetPlaySound(296);
            PrintBasic(902);
        }
        return;
    case 603:
    case 604:
        if (!r->tResult)
        {            
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1582);
            bsprintf("%d%s", r->tValue, mMESSAGE->Return(1471));
        }
        return;
    case 605:
    case 606:
    case 607:
    case 608:
    case 609:
        if (!r->tResult)
        {
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            P2999;
        }
        return;

    case 620:
        if (r->tResult)
        {
            P3000;
            return;
        }
        ++wAvatar.aRageBuffPotion;
            ClearInv( r->tPage, r->tIndex );
        SetPlaySound(296);
        P2999;
        return;
    case 621:
    case 622:
    case 623:
    case 624:
    case 625:
        if (r->tResult)
        {
            P3000;
            return;
        }
        ClearInv( r->tPage, r->tIndex );
        P2999;
        return;
    case 629:
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aRageDoubleEffect += 30;
        ClearInv( r->tPage, r->tIndex );
        SetPlaySound(296);
        P2999;
        return;
    case 635:
    case 17054:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            P2999;
        }
        return;
    case 642:
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
        wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
        SetPlaySound(296);
        P2999;
        return;
    case 664:
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
        wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
        SetPlaySound(296);
        P2999;
        return;
    case 701:
    case 702:
    case 703:
    case 704:
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
        wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
        SetPlaySound(296);
        P2999;
        return;
    case 705:
    case 706:
        if (r->tResult)
        {
            PrintBasic(2179);
        }
        else
        {
            wAvatar.aInventory[r->tPage / 100][r->tIndex / 100][0] = 0;
            wAvatar.aInventory[r->tPage / 100][r->tIndex / 100][1] = 0;
            wAvatar.aInventory[r->tPage / 100][r->tIndex / 100][2] = 0;
            wAvatar.aInventory[r->tPage / 100][r->tIndex / 100][3] = 0;
            wAvatar.aInventory[r->tPage / 100][r->tIndex / 100][4] = 0;
            wAvatar.aInventory[r->tPage / 100][r->tIndex / 100][5] = 0;
            if (r->tValue == 1471 || r->tValue == 1472)
            {
                wAvatar.aInventory[r->tPage % 100][r->tIndex % 100][0] = r->tValue;
                wAvatar.aInventory[r->tPage % 100][r->tIndex % 100][3] = 99;
                wAvatar.aInventory[r->tPage % 100][r->tIndex % 100][4] = 0;
                wAvatar.aInventory[r->tPage % 100][r->tIndex % 100][5] = 0;
            }
            else
            {
                wAvatar.aInventory[r->tPage % 100][r->tIndex % 100][0] = r->tValue;
                wAvatar.aInventory[r->tPage % 100][r->tIndex % 100][3] = 0;
                wAvatar.aInventory[r->tPage % 100][r->tIndex % 100][4] = 0;
                wAvatar.aInventory[r->tPage % 100][r->tIndex % 100][5] = 0;
            }
            SetPlaySound(296);
            P2999;
        }
        return;
    case 707:
        if (r->tResult)
        {
            P3000;
            return;
        }
        ++wAvatar.aDefenceUpNum;
        ClearInv( r->tPage, r->tIndex );
        GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 0);
        P2999;
        return;
    case 712:
        if (!r->tResult)
        {
            wAvatar.aZone038Ticket += 10;
            ClearInv( r->tPage, r->tIndex );
            GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 0);
            P2999;
        }
        return;
    case 713:
        if (!r->tResult)
        {
            wAvatar.aZone038Ticket += 30;
            ClearInv( r->tPage, r->tIndex );
            GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 0);
            P2999;
        }
        return;
    case 809:
    case 810:
    case 811:
    case 812:
        if (r->tResult == 1 || r->tResult == 2)
            goto LABEL_1375;
        if (r->tResult == 3)
        {
            PrintBasic(117);
        }
        return;
    case 813:
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
        wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
        SetPlaySound(296);
        P2999;
        return;
    case 814:
    case 815:
    case 816:
    case 817:
    case 818:
    case 819:
    case 820:
    case 821:
        if (!r->tResult)
        {
            wAvatar.aAnimal[r->tValue] = ttItem->iIndex;
            ClearInv( r->tPage, r->tIndex );
            switch (ttItem->iIndex)
            {
            case 814:
                SetPlaySound(296);
                PrintBasic(1226);
                break;
            case 815:
                SetPlaySound(296);
                PrintBasic(1735);
                break;
            case 816:
                SetPlaySound(296);
                PrintBasic(1738);
                break;
            case 817:
                SetPlaySound(296);
                PrintBasic(1228);
                break;
            case 818:
                SetPlaySound(296);
                PrintBasic(1563);
                break;
            case 819:
                SetPlaySound(296);
                PrintBasic(1227);
                break;
            case 820:
                SetPlaySound(296);
                PrintBasic(1360);
                break;
            case 821:
                SetPlaySound(296);
                PrintBasic(1566);
                break;
            }
        }
        return;
    case 835:
        if (r->tResult == 1 || r->tResult == 2)
            goto LABEL_1375;
        if (r->tResult == 3)
        {
            PrintBasic(117);
        }
        return;
    case 836:
        if (r->tResult)
        {
            P3000;
            return;
        }
        ClearInv( r->tPage, r->tIndex );
        GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 0);
        P2999;
        return;
    case 838:
    case 839:
    case 840:
    case 2018:
        if (r->tResult == 1 || r->tResult == 2)
            goto LABEL_1375;
        if (r->tResult == 3)
            goto LABEL_1377;
        P2999;
        return;
    case 841:
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aAutoTime = r->tValue;
        wAvatar.aFightingGodForDestroy += 100;
        wAvatar.aDoubleExpTime1 += 300;
        wAvatar.aDoubleExpTime2 += 300;
        wAvatar.aDoubleKillNumTime2 += 100;
        ClearInv( r->tPage, r->tIndex );
        GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 0);
        P2999;
        return;
    case 842:
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aAnimalTime += 500;
        wAvatar.aDoubleExpTime1 += 500;
        wAvatar.aDoubleKillNumTime += 30;
        wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
        wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
        GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 0);
        P2999;
        return;
    case 843:
    case 844:
    case 845:
    case 846:
    case 847:
    case 848:
    case 849:
    case 850:
    case 851:
    case 852:
    case 853:
    case 854:
    case 855:
    case 856:
    case 857:
    case 858:
    case 859:
    case 860:
    case 861:
    case 862:
    case 863:
        if (r->tResult == 1 || r->tResult == 2 || r->tResult == 4)
            goto LABEL_1375;
        if (r->tResult == 3)
        {
            PrintBasic(117);
        }
        return;
    case 864:
    case 889:
    case 865:
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aMoney += 500000000;
        wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
        wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
        GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 0);
        P2999;
        return;
    case 869:
    case 2389:
        if (!r->tResult)
        {
            wAvatar.aBywonjiTime += 30;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            P2999;
        }
        return;

    #ifdef WUSE_ITEM_883
    case 883:
        if (r->tResult)
        {
            if (r->tResult != 1)
            {
                P3000;
                return;
            }
            switch (r->tValue)
            {
            case 1:
                wAvatar.aDoubleKillNumTime2 += 12;
                v674 = mITEM->Search(574);
                SetUseItem(1155, r->tPage, r->tIndex, 2160);
                return;
            case 2:
                wAvatar.aAutoTime2 += 300;
                v674 = mITEM->Search(574);
                break;
            case 3:
                ++wAvatar.aProtectForDestroy;
                v674 = mITEM->Search(1103);
                break;
            default:
                wAvatar.aSearchAndBuyDate = r->tValue;
                v674 = mITEM->Search(1168);
                break;
            }
            if (v674)
            {
                sprintf(tString, mMESSAGE->Return(2996), ttItem->iName);
                SetUseItem2(ttItem->iIndex, r->tPage, r->tIndex, tString);
            }
            return;
        }
        wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
        if (r->tValue == 1109 || r->tValue == 1224)
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 12;
        else
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
        GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 0);
        P2999;
        return;
    #endif

    #ifdef WUSE_ITEM_885
    case 885:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            P2999;
            return;
        }
        if (r->tResult != 1)
        {
            P3000;
            return;
        }
        ClearInv( r->tPage, r->tIndex );
        switch (r->tValue)
        {
        case 1:
            wAvatar.aAnimalAbsorbTime += 300;
            PrintBasic(mMESSAGE->Return(2318), 300);
            return;
        case 2:
            wAvatar.aRageDoubleEffect += 50;
            PrintBasic(mMESSAGE->Return(2319), 50);
            return;
        case 3:
            wAvatar.aBuffX2Time += 600;
            PrintBasic(mMESSAGE->Return(2317), 600);
            return;
        }
        P2999;
        return;
    #endif

    #ifdef WUSE_ITEM_891
    case 891:
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aKillOtherTribe = r->tValue;
        ++wAvatar.aTitle;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe = r->tValue;
        ++mPLAY->mAVATAR_OBJECT[0].mDATA.aTitle;
        mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
        mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
        ClearInv( r->tPage, r->tIndex );
        GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 0);
        P2999;
        return;
    #endif

    #ifdef WUSE_ITEM_979
    case 979:
    case 980:
    case 981:
        if (r->tResult)
        {
            P3000;
            return;
        }
        mMYINFO->mStatBalance = 1;
        ClearInv( r->tPage, r->tIndex );
        mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue > mFACTOR->GetMaxLife())
            mPLAY->mAVATAR_OBJECT[0].mDATA.aLifeValue = mFACTOR->GetMaxLife();
        mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
        if (mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue > mFACTOR->GetMaxMana())
            mPLAY->mAVATAR_OBJECT[0].mDATA.aManaValue = mFACTOR->GetMaxMana();
        P2999;
        return;
    #endif

    #ifdef WUSE_ITEM_982
    case 982:
        if (r->tResult)
        {
            P3000;
            return;
        }
        else
        {
            wAvatar.aMoney += 500000000;
            PrintBasic(mMESSAGE->Return(2997), 500000000);
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            P2999;
        }
        return;
    #endif

    #ifdef WUSE_ITEM_998
    case 998:
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
        wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
        GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 0);
        P2999;
        return;
    #endif

    #ifdef WUSE_ITEM_999
    case 999:
        if (r->tResult)
        {
            P3000;
        }
        return;
    #endif
    case 1043:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            PrintBasic(838);
        }
        return;


    case 1069:
    case 1070:
    case 1071:
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
        wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
        GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 0);
        P2999;
        return;

    case 1094:
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aMoney = r->tValue;
        ClearInv( r->tPage, r->tIndex );
        GSOUND::Play(&mGDATA->mSOUND_05[193], 0, 100, 1);
        P2999;
        return;
    case 1095:
    case 1104:
        if (!r->tResult)
        {
            for (index01 = 0; index01 < 40; ++index01)
            {
                if (wAvatar.aSkill[index01][0] >= 1 && wAvatar.aSkill[index01][0] != 139 && wAvatar.aSkill[index01][0] != 140 && wAvatar.aSkill[index01][0] != 141 && wAvatar.aSkill[index01][0] != 142 && wAvatar.aSkill[index01][0] != 143 && wAvatar.aSkill[index01][0] != 144 && wAvatar.aSkill[index01][0] != 145 && wAvatar.aSkill[index01][0] != 146 && wAvatar.aSkill[index01][0] != 147 && wAvatar.aSkill[index01][0] != 148 && wAvatar.aSkill[index01][0] != 149 && wAvatar.aSkill[index01][0] != 150)
                {
                    wAvatar.aSkillPoint = wAvatar.aSkillPoint + wAvatar.aSkill[index01][1] - 1;
                    wAvatar.aSkill[index01][1] = 1;
                }
            }
            for (index01 = 0; index01 < 3; ++index01)
            {
                for (i = 0; i < 14; ++i)
                {
                    if (wAvatar.aHotKey[index01][i][2] == 1 && wAvatar.aHotKey[index01][i][0] != 139 && wAvatar.aHotKey[index01][i][0] != 140 && wAvatar.aHotKey[index01][i][0] != 141 && wAvatar.aHotKey[index01][i][0] != 142 && wAvatar.aHotKey[index01][i][0] != 143 && wAvatar.aHotKey[index01][i][0] != 144 && wAvatar.aHotKey[index01][i][0] != 145 && wAvatar.aHotKey[index01][i][0] != 146 && wAvatar.aHotKey[index01][i][0] != 147 && wAvatar.aHotKey[index01][i][0] != 148 && wAvatar.aHotKey[index01][i][0] != 149 && wAvatar.aHotKey[index01][i][0] != 150)
                    {
                        wAvatar.aHotKey[index01][i][0] = 0;
                        wAvatar.aHotKey[index01][i][1] = 0;
                        wAvatar.aHotKey[index01][i][2] = 0;
                    }
                }
            }
            for (j = 0; j < 8u; ++j)
            {
                wAvatar.aAutoBuffSkill[j][0] = 0;
                wAvatar.aAutoBuffSkill[j][1] = 0;
            }
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(653);
            mMYINFO->mHotKeyIndex = -1;
        }
        return;
    case 1105:
        if (!r->tResult)
        {
            if (r->tValue >= 0)
            {
                v700 = r->tValue / 1000;
                r->tValue %= 1000;
            }
            else
            {
                v700 = -1;
                r->tValue = -r->tValue;
            }
            for (index01 = 0; index01 < 3; ++index01)
            {
                for (i = 0; i < 14; ++i)
                {
                    if (wAvatar.aHotKey[index01][i][2] == 1 && wAvatar.aHotKey[index01][i][0] == wAvatar.aSkill[r->tValue][0])
                    {
                        wAvatar.aHotKey[index01][i][0] = 0;
                        wAvatar.aHotKey[index01][i][1] = 0;
                        wAvatar.aHotKey[index01][i][2] = 0;
                    }
                }
            }
            for (k = 0; k < 8u; ++k)
            {
                if (wAvatar.aSkill[r->tValue][0] == wAvatar.aAutoBuffSkill[k][0])
                {
                    wAvatar.aAutoBuffSkill[k][0] = 0;
                    wAvatar.aAutoBuffSkill[k][1] = 0;
                }
            }
            if (v700 >= 0)
            {
                wAvatar.aSkillPoint += wAvatar.aSkill[r->tValue][1];
                if (v700)
                {
                    wAvatar.aSkill[r->tValue][0] = 0;
                    wAvatar.aSkill[r->tValue][1] = 0;
                    wAvatar.aInventory[r->tPage][r->tIndex][0] = v700;
                    wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
                    wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
                    wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
                }
                else
                {
                    wAvatar.aSkill[r->tValue][0] = 0;
                    wAvatar.aSkill[r->tValue][1] = 0;
                    ClearInv( r->tPage, r->tIndex );
                }
            }
            else
            {
                wAvatar.aSkillPoint = wAvatar.aSkillPoint + wAvatar.aSkill[r->tValue][1] - 1;
                wAvatar.aSkill[r->tValue][1] = 1;
                ClearInv( r->tPage, r->tIndex );
            }
            SetPlaySound(296);
            PrintBasic(655);
            mMYINFO->mHotKeyIndex = -1;
        }
        return;
    case 1125:
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
        wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][5] = 100000004;
        SetPlaySound(296);
        P2999;
        return;
    case 1144:
    case 1239:
    case 1450:
        if (!r->tResult)
        {
            if (r->tValue == -1)
            {
                wAvatar.aDoubleKillExpTime += 10;
                ClearInv( r->tPage, r->tIndex );
                PrintBasic(1278);
            }
            else if (r->tValue == -2)
            {
                wAvatar.aDoubleKillNumTime += 10;
                ClearInv( r->tPage, r->tIndex );
                PrintBasic(1279);
            }
            else
            {
                wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
                wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
                wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
                wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            }
            GSOUND::Play(&mGDATA->mSOUND_05[341], 0, 100, 1);
            PrintBasic(892);
        }
        return;


    case 1157:
        if (r->tResult)
        {
            PrintBasic(1160);
        }
        else
        {
            ++wAvatar.aProtectForDestroy;
            wAvatar.aDoubleKillExpTime += 30;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1161);
        }
        return;
    case 1158:
        if (r->tResult)
        {
            PrintBasic(1162);
        }
        else
        {
            ++wAvatar.aProtectForDestroy;
            wAvatar.aDoubleKillExpTime += 30;
            wAvatar.aDoubleKillNumTime += 30;
            wAvatar.aInventory[r->tPage][r->tIndex][0] = 1109;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 12;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            PrintBasic(1163);
        }
        return;
    case 1160:
        if (r->tResult)
        {
            PrintBasic(1166);
        }
        else
        {
            wAvatar.aDoubleKillNumTime += 30;
            wAvatar.aHighItemValue += 2;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1167);
        }
        return;
    case 1161:
        if (r->tResult)
        {
            PrintBasic(1168);
        }
        else
        {
            wAvatar.aDoubleKillNumTime2 += 50;
            wAvatar.aZone126Time += 180;
            wAvatar.aDoubleKillExpTime += 30;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1169);
        }
        return;
    case 1162:
        if (r->tResult)
        {
            PrintBasic(1170);
        }
        else
        {
            wAvatar.aDoubleKillNumTime += 30;
            wAvatar.aZone126Time += 180;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1171);
        }
        return;
    case 1164:
        if (r->tResult)
        {
            PrintBasic(1174);
        }
        else
        {
            ++wAvatar.aProtectForDestroy;
            wAvatar.aInventory[r->tPage][r->tIndex][0] = 1143;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            PrintBasic(1175);
        }
        return;
    case 1165:
        if (r->tResult)
        {
            PrintBasic(1176);
        }
        else
        {
            wAvatar.aDoubleKillNumTime += 30;
            wAvatar.aInventory[r->tPage][r->tIndex][0] = 1143;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            PrintBasic(1177);
        }
        return;
    case 1167:
    case 1168:
        if (r->tResult)
        {
            PrintBasic(1315);
        }
        else
        {
            wAvatar.aSearchAndBuyDate = r->tValue;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1316);
        }
        return;
    case 1169:
        if (r->tResult)
        {
            PrintBasic(1317);
        }
        else
        {
            wAvatar.aSearchAndBuyDate = r->tValue;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1318);
        }
        return;
    case 1170:
        if (r->tResult)
        {
            PrintBasic(1319);
        }
        else
        {
            wAvatar.aSearchAndBuyDate = r->tValue;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1320);
        }
        return;
    case 1173:
        if (!r->tResult)
        {
            wAvatar.aDropItemTime += 180;
            wAvatar.aAddItemValue += 3;
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            PrintBasic(1260);
        }
        return;
    case 1174:
        if (!r->tResult)
        {
            wAvatar.aHighItemValue += 3;
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            PrintBasic(1261);
        }
        return;
    case 1175:
        if (!r->tResult)
        {
            wAvatar.aAddItemValue += 3;
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            PrintBasic(1262);
        }
        return;
    case 1176:
        if (!r->tResult)
        {
            ++wAvatar.aHighItemValue;
            wAvatar.aDropItemTime += 60;
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            PrintBasic(1263);
        }
        return;
    case 1177:
        if (!r->tResult)
        {
            ++wAvatar.aProtectForDeath;
            wAvatar.aDoubleKillNumTime2 += 50;
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            PrintBasic(1264);
        }
        return;
    case 1180:
        if (!r->tResult)
        {
            ++wAvatar.aZone234X2Time;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1290);
        }
        return;
    case 1181:
        if (!r->tResult)
        {
            ++wAvatar.aZone235X2Time;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1291);
        }
        return;
    case 1185:
        if (!r->tResult)
        {
            wAvatar.aProtectForDestroy += 5;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1391);
        }
        return;
    case 1189:
        return;
    case 1202:
    case 1203:
    case 1204:
    case 1205:
    case 1206:
    case 1207:
    case 1208:
    case 1209:
    case 1210:
        if (r->tResult == 2)
            goto LABEL_1377;
        if (r->tResult == 1)
            goto LABEL_1375;
        v675 = 0;
        switch (ttItem->iIndex)
        {
        case 1202:
            v675 = 1103;
            break;
        case 1203:
            v675 = 1120;
            break;
        case 1204:
            v675 = 1102;
            break;
        case 1205:
            v675 = 1130;
            break;
        case 1206:
            v675 = 1166;
            break;
        case 1207:
            v675 = 1143;
            break;
        case 1208:
            v675 = 1139;
            break;
        case 1209:
            v675 = 1138;
            break;
        case 1210:
            v675 = 1137;
            break;
        }
        wAvatar.aInventory[r->tPage % 100][r->tIndex % 100][0] = v675;
        wAvatar.aInventory[r->tPage % 100][r->tIndex % 100][3] = 0;
        wAvatar.aInventory[r->tPage % 100][r->tIndex % 100][4] = 0;
        wAvatar.aInventory[r->tPage % 100][r->tIndex % 100][5] = 0;
        wAvatar.aInventory[r->tPage / 100][r->tIndex / 100][0] = 512;
        wAvatar.aInventory[r->tPage / 100][r->tIndex / 100][1] = r->tValue % 8;
        wAvatar.aInventory[r->tPage / 100][r->tIndex / 100][2] = r->tValue / 8;
        wAvatar.aInventory[r->tPage / 100][r->tIndex / 100][3] = 0;
        wAvatar.aInventory[r->tPage / 100][r->tIndex / 100][4] = 0;
        wAvatar.aInventory[r->tPage / 100][r->tIndex / 100][5] = 0;
        SetPlaySound(296);
        if (ttItem->iIndex < 1202 || ttItem->iIndex > 1206)
        {
            switch (ttItem->iIndex)
            {
            case 1207:
                PrintBasic(1740);
                break;
            case 1208:
                PrintBasic(1742);
                break;
            case 1209:
                PrintBasic(1744);
                break;
            case 1210:
                PrintBasic(1746);
                break;
            }
        }
        else
        {
            PrintBasic(ttItem->iIndex + 481);
        }
        return;
    case 1220:
        if (!r->tResult)
        {
            SetPlaySound(296);
            PrintBasic(2122);
            if (r->tValue >= 0)
            {
                wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
                wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
                wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
                wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            }
            else
            {
                ClearInv( r->tPage, r->tIndex );
                switch (r->tValue)
                {
                case -1:
                    PrintBasic(2132);
                    break;
                case -2:
                    wAvatar.aAnimalTime += 1080;
                    PrintBasic(2130);
                    break;
                case -3:
                    wAvatar.aZone050Time2 += 1080;
                    PrintBasic(2131);
                    break;
                case -4:
                    PrintBasic(2539);
                    break;
                }
            }
        }
        return;
    case 1223:
    case 1238:
        if (r->tResult)
            return;
        switch (r->tValue)
        {
        case -7:
            wAvatar.aTribeNotifyNum += 15;
            PrintBasic(2161);
            break;
        case -6:
            PrintBasic(2157);
            break;
        case -5:
            wAvatar.aDoubleKillNumTime2 += 12;
            PrintBasic(2160);
            break;
        case -4:
            wAvatar.aGoldTime += 210;
            PrintBasic(2156);
            break;
        case -3:
            wAvatar.aBuffX2Time += 80;
            PrintBasic(2155);
            break;
        case -2:
            PrintBasic(2159);
            break;
        case -1:
            PrintBasic(2158);
            break;
        }
        if (r->tValue >= 0)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
        }
        else
        {
            ClearInv( r->tPage, r->tIndex );
        }
        wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
        GSOUND::Play(&mGDATA->mSOUND_05[341], 0, 100, 1);
        P2999;
        return;
    case 1224:
        if (!r->tResult)
        {
            if (--wAvatar.aInventory[r->tPage][r->tIndex][3] < 1)
            {
                ClearInv( r->tPage, r->tIndex );
            }
            GSOUND::Play(&mGDATA->mSOUND_05[341], 0, 100, 1);
            P2999;
        }
        return;
    case 1229:
        if (!r->tResult)
        {
            wAvatar.aAutoBuffTime = r->tValue;
            wAvatar.aDropItemTime += 180;
            wAvatar.aInventory[r->tPage][r->tIndex][0] = 664;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            P2999;
            return;
        }
        P3000;
        if (r->tResult != 2)
            return;
        goto LABEL_1377;
    case 1230:
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aDoubleExpTime2 += 180;
        wAvatar.aInventory[r->tPage % 100][r->tIndex % 100][0] = 602;
        wAvatar.aInventory[r->tPage % 100][r->tIndex % 100][3] = 0;
        wAvatar.aInventory[r->tPage % 100][r->tIndex % 100][4] = 0;
        wAvatar.aInventory[r->tPage % 100][r->tIndex % 100][5] = 0;
        wAvatar.aInventory[r->tPage / 100][r->tIndex / 100][0] = 1223;
        wAvatar.aInventory[r->tPage / 100][r->tIndex / 100][1] = r->tValue % 8;
        wAvatar.aInventory[r->tPage / 100][r->tIndex / 100][2] = r->tValue / 8;
        wAvatar.aInventory[r->tPage / 100][r->tIndex / 100][3] = 0;
        wAvatar.aInventory[r->tPage / 100][r->tIndex / 100][4] = 0;
        wAvatar.aInventory[r->tPage / 100][r->tIndex / 100][5] = 0;
        SetPlaySound(296);
        P2999;
        return;
    case 1301:
        if (!r->tResult)
        {
            wAvatar.aAnimal[r->tValue] = 1301;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(915);
        }
        return;
    case 1302:
        if (!r->tResult)
        {
            wAvatar.aAnimal[r->tValue] = 1302;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(916);
        }
        return;
    case 1303:
        if (!r->tResult)
        {
            wAvatar.aAnimal[r->tValue] = 1303;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(917);
        }
        return;
    case 1304:
    case 17044:
        if (!r->tResult)
        {
            wAvatar.aAnimal[r->tValue] = ttItem->iIndex;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1223);
        }
        return;
    case 1305:
    case 17045:
        if (!r->tResult)
        {
            wAvatar.aAnimal[r->tValue] = ttItem->iIndex;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1224);
        }
        return;
    case 1306:
    case 17046:
        if (!r->tResult)
        {
            wAvatar.aAnimal[r->tValue] = ttItem->iIndex;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1225);
        }
        return;
    case 1307:
        if (!r->tResult)
        {
            wAvatar.aAnimal[r->tValue] = ttItem->iIndex;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1226);
        }
        return;
    case 1308:
        if (!r->tResult)
        {
            wAvatar.aAnimal[r->tValue] = 1308;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1227);
        }
        return;
    case 1309:
        if (!r->tResult)
        {
            wAvatar.aAnimal[r->tValue] = 1309;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1228);
        }
        return;
    case 1313:
    case 1451:
        if (!r->tResult)
        {
            wAvatar.aAnimal[r->tValue] = 1313;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1358);
        }
        return;
    case 1314:
    case 17047:
        if (!r->tResult)
        {
            wAvatar.aAnimal[r->tValue] = ttItem->iIndex;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1359);
        }
        return;
    case 1315:
        if (!r->tResult)
        {
            wAvatar.aAnimal[r->tValue] = 1315;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1360);
        }
        return;
    case 1316:
        if (!r->tResult)
        {
            wAvatar.aAnimal[r->tValue] = ttItem->iIndex;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1407);
        }
        return;
    case 1317:
    case 1318:
    case 1319:
    case 1320:
    case 1321:
    case 1322:
    case 17048:
    case 17049:
    case 17058:
        if (!r->tResult)
        {
            wAvatar.aAnimal[r->tValue] = ttItem->iIndex;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            P2999;
            //switch (ttItem->iIndex)
            //{
            //case 1317:
            //    PrintBasic(1561);
            //    break;
            //case 1318:
            //case 17048:
            //    PrintBasic(1562);
            //    break;
            //case 1319:
            //    PrintBasic(1563);
            //    break;
            //case 1320:
            //    PrintBasic(1564);
            //    break;
            //case 1321:
            //case 17049:
            //    PrintBasic(1565);
            //    break;
            //case 1322:
            //case 17058:
            //    PrintBasic(1566);
            //    break;
            //}
        }
        return;
    case 1323:
    case 1324:
    case 1325:
    case 1326:
    case 1327:
    case 1328:
    case 1329:
    case 1330:
    case 1331:
    case 17050:
    case 17051:
    case 17059:
    case 17060:
    case 17061:
        if (r->tResult)
            return;
        wAvatar.aAnimal[r->tValue] = ttItem->iIndex;
        ClearInv( r->tPage, r->tIndex );
        SetPlaySound(296);
        P2999;
        //switch (ttItem->iIndex)
        //{
        //case 1323:
        //    PrintBasic(1733);
        //    return;
        //case 1324:
        //case 17050:
        //    PrintBasic(1734);
        //    return;
        //case 1325:
        //    PrintBasic(1735);
        //    return;
        //case 1326:
        //    PrintBasic(1736);
        //    return;
        //case 1327:
        //case 17051:
        //    PrintBasic(1737);
        //    return;
        //case 1328:
        //    PrintBasic(1738);
        //    return;
        //case 1329:
        //    goto LABEL_451;
        //case 1330:
        //    goto LABEL_453;
        //case 1331:
        //    PrintBasic(2338);
        //    break;
        //case 17059:
        //LABEL_451:
        //    PrintBasic(2336);
        //    break;
        //case 17060:
        //LABEL_453:
        //    PrintBasic(2337);
        //    break;
        //case 17061:
        //    PrintBasic(2338);
        //    break;
        //}
        return;
    case 1335:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 40000000;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            PrintBasic(1127);
        }
        return;
    case 1367:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            PrintBasic(1181);
        }
        return;
    case 1371:
        if (!r->tResult)
        {
            if (wAvatar.aZone234X2Time >= 1)
            {
                wAvatar.aZone234Time += 60;
                --wAvatar.aZone234X2Time;
                PrintBasic(1294);
            }
            else
            {
                wAvatar.aZone234Time += 30;
            }
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1205);
        }
        return;
    case 1372:
        if (!r->tResult)
        {
            if (wAvatar.aZone235X2Time >= 1)
            {
                wAvatar.aZone235Time += 60;
                --wAvatar.aZone235X2Time;
                PrintBasic(1295);
            }
            else
            {
                wAvatar.aZone235Time += 30;
            }
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1206);
        }
        return;
    case 1373:
        if (!r->tResult)
        {
            if (wAvatar.aZone235X2Time >= 1)
            {
                wAvatar.aZone236Time += 60;
                --wAvatar.aZone235X2Time;
                PrintBasic(1295);
            }
            else
            {
                wAvatar.aZone236Time += 30;
            }
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1207);
        }
        return;
    case 1374:
        if (!r->tResult)
        {
            if (wAvatar.aZone235X2Time >= 1)
            {
                wAvatar.aZone237Time += 60;
                --wAvatar.aZone235X2Time;
                PrintBasic(1295);
            }
            else
            {
                wAvatar.aZone237Time += 30;
            }
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1208);
        }
        return;
    case 1375:
        if (!r->tResult)
        {
            if (wAvatar.aZone235X2Time >= 1)
            {
                wAvatar.aZone238Time += 60;
                --wAvatar.aZone235X2Time;
                PrintBasic(1295);
            }
            else
            {
                wAvatar.aZone238Time += 30;
            }
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1209);
        }
        return;
    case 1376:
        if (!r->tResult)
        {
            if (wAvatar.aZone235X2Time >= 1)
            {
                wAvatar.aZone239Time += 60;
                --wAvatar.aZone235X2Time;
                PrintBasic(1295);
            }
            else
            {
                wAvatar.aZone239Time += 30;
            }
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1210);
        }
        return;
    case 1377:
        if (!r->tResult)
        {
            if (wAvatar.aZone235X2Time >= 1)
            {
                wAvatar.aZone240Time += 60;
                --wAvatar.aZone235X2Time;
                PrintBasic(1295);
            }
            else
            {
                wAvatar.aZone240Time += 30;
            }
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1211);
        }
        return;
    case 1419:
        if (!r->tResult)
        {
            wAvatar.aFightingGodForDestroy += 60;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1364);
        }
        return;
    case 1420:
        if (!r->tResult)
        {
            wAvatar.aFightingGodForDestroy += 120;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(1365);
        }
        return;
    case 1445:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 100000011;
            SetPlaySound(296);
            PrintBasic(1452);
        }
        return;
    case 1446:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 100000012;
            SetPlaySound(296);
            PrintBasic(1453);
        }
        return;
    case 1477:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            PrintBasic(1549);
        }
        return;
    case 1833:
    case 1834:
        if (!r->tResult)
        {
            ++wAvatar.aHeavenlyTicket;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            P2999;
        }
        return;
    case 1850:
        if (!r->tResult)
        {
            wAvatar.aBloodCoin = r->tValue;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            P2999;
        }
        return;
    case 1894:
        if (r->tResult != -1)
        {
            wAvatar.aDungeonEvent = r->tValue;
            ClearInv( r->tPage, r->tIndex );
            P2999;
        }
        return;
    case 1897:
        if (r->tResult != -1)
        {
            wAvatar.aTevushi = r->tValue;
            ClearInv( r->tPage, r->tIndex );
            P2999;
        }
        return;
    case 1898:
    case 2008:
    case 2025:
    case 2068:
    case 2069:
    case 2070:
    case 2076:
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
        wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
        GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 0);
        P2999;
        return;
    case 2071:
    case 2072:
    case 2073:
    case 2074:
        if (r->tResult == 1 || r->tResult == 2)
            goto LABEL_1375;
        if (r->tResult == 3)
            goto LABEL_1377;
        P2999;
        return;
    case 2137:
        if (r->tResult)
        {
            if (r->tResult != 1)
            {
                P3000;
                return;
            }
            ClearInv( r->tPage, r->tIndex );
            if (r->tValue == 1)
            {
                wAvatar.aRageDoubleEffect += 50;
            }
            else if (r->tValue == 2)
            {
                wAvatar.aAnimalAbsorbTime += 300;
            }
        }
        else
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
        }
        P2999;
        return;
    case 2139:
        if (r->tResult)
        {
            P3000;
        }
        else
        {
            ++wAvatar.aProtectForDestroy;
            wAvatar.aDoubleKillNumTime += 30;
            wAvatar.aPetExpX2Time += 180;
            wAvatar.aDoubleExpTime1 += 180;
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 12;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            P2999;
        }
        return;
    case 2141:
        if (r->tResult)
        {
            P3000;
        }
        else
        {
            SetPlaySound(296);
            ClearInv( r->tPage, r->tIndex );
            P2999;
        }
        return;
    case 2142:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            P2999;
            return;
        }
        if (r->tResult != 1)
        {
            P3000;
            return;
        }
        ClearInv( r->tPage, r->tIndex );
        if (r->tValue == 1)
            goto LABEL_1353;
        if (r->tValue != 2)
        {
            P3000;
            return;
        }
        goto LABEL_1268;
    case 2143:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            P2999;
            return;
        }
        if (r->tResult != 1)
        {
            P3000;
            return;
        }
        ClearInv( r->tPage, r->tIndex );
        if (r->tValue == 1)
            goto LABEL_1276;
        if (r->tValue == 2)
        {
        LABEL_1268:
            wAvatar.aBuffX2Time += 300;
            PrintBasic(mMESSAGE->Return(2317), 300);
        }
        P2999;
        return;
    case 2170:
    case 2251:
        if (r->tResult == 1 || r->tResult == 2 || r->tResult == 4)
            goto LABEL_1375;
        if (r->tResult != 3)
        {
            P3000;
            return;
        }
        goto LABEL_1377;
    case 2194:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            P2999;
            return;
        }
        if (r->tResult != 1)
        {
            P3000;
            return;
        }
        ClearInv( r->tPage, r->tIndex );
        if (r->tValue == 1)
            goto LABEL_1353;
        if (r->tValue == 2)
            goto LABEL_1354;
        if (r->tValue < 0)
        {
            wAvatar.aAutoBuffTime = -r->tValue;
            PrintBasic(2524);
        }
        P2999;
        return;
    case 2250:
        if (r->tResult == 1 || r->tResult == 2)
            goto LABEL_1375;
        if (r->tResult == 3)
            goto LABEL_1377;
        P2999;
        return;
    case 2255:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            P2999;
            return;
        }
        if (r->tResult != 1)
        {
            P3000;
            return;
        }
        ClearInv( r->tPage, r->tIndex );
        if (r->tValue == 1)
            goto LABEL_1353;
        if (r->tValue == 2)
            goto LABEL_1354;
        if (r->tValue < 0)
        {
            wAvatar.aAutoBuffTime = -r->tValue;
            PrintBasic(2524);
        }
        P2999;
        return;
    case 2258:
        if (r->tResult)
            goto LABEL_1299;
        wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
        wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
        wAvatar.aMoney += 400000;
        GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 0);
        P2999;
        return;
    case 2259:
        if (r->tResult)
            goto LABEL_1299;
        wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
        wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
        wAvatar.aMoney += 600000;
        GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 0);
        P2999;
        return;
    case 2260:
        if (r->tResult)
        {
        LABEL_1299:
            PrintBasic(2526);
        }
        else
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            wAvatar.aMoney += 800000;
            GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 0);
            P2999;
        }
        return;
    case 2263:
        if (!r->tResult)
        {
            ++wAvatar.aProtectForCombine;
            ClearInv( r->tPage, r->tIndex );
            GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 0);
            P2999;
        }
        return;
    case 2264:
    case 2294:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            P2999;
            return;
        }
        if (r->tResult != 1)
        {
            P3000;
            return;
        }
        ClearInv( r->tPage, r->tIndex );
        if (r->tValue == 1)
            goto LABEL_1353;
        if (r->tValue == 2)
            goto LABEL_1354;
        if (r->tValue < 0)
        {
            wAvatar.aAutoBuffTime = -r->tValue;
            PrintBasic(2524);
        }
        P2999;
        return;
    case 2306:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            P2999;
            return;
        }
        if (r->tResult != 1)
        {
            P3000;
            return;
        }
        ClearInv( r->tPage, r->tIndex );
        if (r->tValue == 1)
            goto LABEL_1353;
        if (r->tValue == 2)
            goto LABEL_1354;
        if (r->tValue < 0)
        {
            wAvatar.aAutoBuffTime = -r->tValue;
            PrintBasic(2524);
        }
        P2999;
        return;
    case 2310:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            P2999;
            return;
        }
        if (r->tResult != 1)
        {
            P3000;
            return;
        }
        ClearInv( r->tPage, r->tIndex );
        if (r->tValue == 1)
        {
            wAvatar.aRageDoubleEffect += 50;
            PrintBasic(mMESSAGE->Return(2319), 50);
        }
        else if (r->tValue == 2)
        {
        LABEL_1276:
            wAvatar.aAnimalAbsorbTime += 300;
            PrintBasic(mMESSAGE->Return(2318), 300);
        }
        P2999;
        return;
    case 2315:
    case 2384:
        if (!r->tResult)
        {
            mUTIL->SetAnimalPower(wAvatar.aAnimalIndex - 10, 3, r->tValue);
            mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxLifeValue = mFACTOR->GetMaxLife();
            mPLAY->mAVATAR_OBJECT[0].mDATA.aMaxManaValue = mFACTOR->GetMaxMana();
            ClearInv( r->tPage, r->tIndex );
            GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 0);
            P2999;
        }
        return;
    case 2323:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            P2999;
            return;
        }
        if (r->tResult != 1)
        {
            if (r->tResult != 2)
            {
                P3000;
                return;
            }
            ClearInv( r->tPage, r->tIndex );
            wAvatar.aPremium = -r->tValue;
            PrintBasic(2553);
            P2999;
            return;
        }
        ClearInv( r->tPage, r->tIndex );
        if (r->tValue == 1)
            goto LABEL_1353;
        if (r->tValue != 2)
        {
            if (r->tValue < 0)
            {
                wAvatar.aAutoBuffTime = -r->tValue;
                PrintBasic(2524);
            }
            P2999;
            return;
        }
        goto LABEL_1354;
    case 2334:
        if (!r->tResult)
        {
            ++wAvatar.aChallengeNum;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(2557);
        }
        return;
    case 2336:
    case 2377:
        if (r->tResult == 1 || r->tResult == 2 || r->tResult == 4)
            goto LABEL_1375;
        if (r->tResult == 3)
            goto LABEL_1377;
        P2999;
        return;
    case 2339:
    case 2378:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            P2999;
            return;
        }
        if (r->tResult != 1)
        {
            P3000;
            return;
        }
        ClearInv( r->tPage, r->tIndex );
        if (r->tValue == 1)
            goto LABEL_1353;
        if (r->tValue == 2)
            goto LABEL_1354;
        if (r->tValue < 0)
        {
            wAvatar.aAutoBuffTime = -r->tValue;
            PrintBasic(2524);
        }
        P2999;
        return;
    case 2344:
        if (r->tResult)
            goto LABEL_1377;
        SetPlaySound(296);
        PrintBasic(2122);
        switch (r->tValue)
        {
        case -1:
            PrintBasic(2132);
            break;
        case -2:
            wAvatar.aAnimalTime += 1080;
            PrintBasic(2130);
            break;
        case -3:
            wAvatar.aZone050Time2 += 1080;
            PrintBasic(2131);
            break;
        case -4:
            PrintBasic(2539);
            break;
        }
        wAvatar.aInventory[r->tPage][r->tIndex][0] = 531;
        wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
        return;
    case 2382:
        if (r->tResult == 1 || r->tResult == 2)
            goto LABEL_1375;
        if (r->tResult != 3)
            return;
        goto LABEL_1377;
    case 2391:
        if (!r->tResult)
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            PrintBasic(1946);
        }
        return;
    case 2393:
        if (!r->tResult)
        {
            ++wAvatar.aChallengeNum;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(2557);
        }
        return;
    case 2398:
    case 2343:
        if (!r->tResult)
        {
            wAvatar.aGoldenLakeTime += 30;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(2581);
        }
        return;
    case 2399:
    case 2408:
    case 2409:
    case 2448:
    case 2456:
    case 2457:
    case 2458:
    case 2465:
    case 2466:
    case 2467:
    case 2474:
    case 2481:
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
        wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
        GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 0);
        P2999;
        return;
    case 1938:
    case 1939:
    case 2298:
    case 2299:
    case 2327:
    case 2328:
    case 2443:
    case 2444:
    case 2486:
    case 2487:
        if (!(r->tResult / 10000000))
        {
            v671 = r->tResult % 10000000 / 100000;
            v672 = r->tValue / 1000000;
            tDataNumber = r->tValue % 1000000 / 1000;
            wAvatar.aAnimal[v671] = r->tResult % 100000;
            mUTIL->SetAnimalPower(v671, 1, v672);
            mUTIL->SetAnimalPower(v671, 2, tDataNumber);
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            bsprintf("%s %s%s", mMESSAGE->Return(2532), mMESSAGE->Return(2534), mMESSAGE->Return(2533));
        }
        return;
    case 1837:
    case 1873:
    case 1885:
    case 1942:
    case 2446:
    case 2454:
    case 2461:
    case 2480:
    case 17062:
        if (r->tResult)
        {
            if (r->tResult == 1)
            {
                ClearInv( r->tPage, r->tIndex );
                if (r->tValue == 1)
                {
                LABEL_1353:
                    wAvatar.aAnimalAbsorbTime += 600;
                    PrintBasic(mMESSAGE->Return(2318), 600);
                }
                else if (r->tValue == 2)
                {
                LABEL_1354:
                    wAvatar.aAnimalTime += 900;
                    PrintBasic(mMESSAGE->Return(2554), 900);
                }
                else if (r->tValue < 0)
                {
                    wAvatar.aAutoBuffTime = -r->tValue;
                    PrintBasic(2524);
                }
            }
            else if (r->tResult == 2)
            {
                ClearInv( r->tPage, r->tIndex );
                wAvatar.aPremium = -r->tValue;
                PrintBasic(2641);
            }
            else
            {
                wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
                wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
                wAvatar.aInventory[r->tPage][r->tIndex][4] = r->tResult;
                wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            }
        }
        else
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
        }
        P2999;
        return;
    case 2460:
        ClearInv( r->tPage, r->tIndex );
        PrintBasic(2649);
        return;
    case 2463:
        if (!r->tResult)
        {
            ++wAvatar.aPreventForSmelt;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(2653);
        }
        return;
    case 2464:
        if (r->tResult)
        {
            if (r->tResult == 1)
            {
                switch (r->tValue)
                {
                case -1:
                    wAvatar.aMoney += 1000000;
                    PrintBasic(mMESSAGE->Return(2997), 1000000);
                    break;
                case -2:
                    wAvatar.aKillOtherTribe += 100;
                    mPLAY->mAVATAR_OBJECT[0].mDATA.aKillOtherTribe += 100;
                    PrintBasic(mMESSAGE->Return(1845), 100);
                    break;
                case -3:
                    PrintBasic(2657);
                    break;
                }
                ClearInv( r->tPage, r->tIndex );
            }
            else if (r->tResult == -1)
            {
                PrintBasic(116);
            }
        }
        else
        {
            wAvatar.aInventory[r->tPage][r->tIndex][0] = 2463;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            bmsprintf(2996, mMESSAGE->Return(2658));
        }
        return;
    case 7011:
        if (!r->tResult)
        {
            wAvatar.aAnimal[r->tValue] = 7011;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            PrintBasic(915);
        }
        return;
    case 7017:
    case 7025:
    case 7026:
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
        wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
        GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 0);
        P2999;
        return;
    case 7018:
    case 7019:
    case 7020:
    case 7021:
    case 7022:
    case 7023:
    case 7024:
    case 7027:
        if (r->tResult == 1 || r->tResult == 2 || r->tResult == 4)
        {
            PrintBasic(223);
            return;
        }
        if (r->tResult == 3)
        {
            PrintBasic(117);
            return;
        }
        if (!r->tResult)
        {
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
        }
        return;

    case 17008:
    case 17009:
    case 17020:
    case 17021:
    case 17067:
    case 17074:
    case 17075:
    case 17076:
    case 17077:
    case 17081:
    case 17082:
    case 17094:
    case 17095:
    case 17096:
    case 17097:
    case 17098:
    case 17099:
    case 17100:
    case 17101:
    case 17105:
    case 17109:
    case 17112:
    case 17113:
    case 17114:
    case 17115:
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
        wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
        GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 0);
        P2999;
        return;
    case 17010:
    case 17011:
    case 17012:
    case 17022:
    case 17023:
    case 17024:
    case 17025:
    case 17068:
    case 17069:
    case 17070:
    case 17071:
    case 17072:
    case 17073:
    case 17117:
    case 17118:
    case 17119:
    case 17120:
    case 17121:
    case 17122:
    case 17123:
    case 17125:
    case 17126:
    case 17127:
        if (r->tResult == 1 || r->tResult == 2 || r->tResult == 4)
        {
        LABEL_1375:
            PrintBasic(223);
            return;
        }
        if (r->tResult == 3)
        {
        LABEL_1377:
            PrintBasic(117);
            return;
        }
        return;
    case 17030:
    case 17031:
    case 17032:
        if (!r->tResult)
        {
            ClearInv( r->tPage, r->tIndex );
            GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 0);
            P2999;
        }
        return;
    case 17083:
        if (r->tResult)
        {
            P3000;
            return;
        }
        wAvatar.aInventory[r->tPage][r->tIndex][0] = r->tValue;
        if (r->tValue == 1224 || r->tValue == 1109)
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 12;
        else
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
        wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
        GSOUND::Play(&mGDATA->mSOUND_05[296], 0, 100, 0);
        P2999;
        return;
    case 17084:
    case 17085:
        if (!r->tResult)
        {
            wAvatar.aMammothRoad += 180;
            ClearInv( r->tPage, r->tIndex );
            SetPlaySound(296);
            P2999;
        }
        return;
    }


    case 1159:
        if (r->tResult)
        {
            PrintBasic(1164);
        }
        else
        {
            wAvatar.aInventoryDate = r->tValue;
            wAvatar.aInventory[r->tPage][r->tIndex][0] = 1109;
            wAvatar.aInventory[r->tPage][r->tIndex][3] = 12;
            wAvatar.aInventory[r->tPage][r->tIndex][4] = 0;
            wAvatar.aInventory[r->tPage][r->tIndex][5] = 0;
            SetPlaySound(296);
            PrintBasic(1165);
        }
        return;


*/