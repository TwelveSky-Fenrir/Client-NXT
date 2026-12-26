#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region NPC035
void NPCUI::Init_035( void )
{
    int i;
    int j;

    if ( mMAIN->mWorldIndex == 40 )
    {
        mBASICUI->Insert1(110);
        return;
    }
    if ( nInfo->nTribe - 2 != mMYINFO->mUseAvatar.aTribe )
    {
        mBASICUI->Insert1(143);
        return;
    }
    if (mPLAY->ReturnTribeRole(mMYINFO->mUseAvatar.aName, mMYINFO->mUseAvatar.aTribe) != 1 && mPLAY->ReturnTribeRole(mMYINFO->mUseAvatar.aName, mMYINFO->mUseAvatar.aTribe) != 2)
    {
        mBASICUI->Insert1(785);
        return;
    }
    nWorkIdx = 35;
    for (i = 0; i < ARRAYSIZE(bIsClick); ++i)
        bIsClick[i] = 0;
    for (j = 0; j < ARRAYSIZE(mTribeWeaponItem); ++j)
        mTribeWeaponItem[j] = 0;

    mTribeWeaponItem[0] = 1075 + mMYINFO->mUseAvatar.aTribe;
    mTribeWeaponItem[1] = 591;
    mTribeWeaponItem[2] = 590;
    mTribeWeaponItem[3] = 665;
}

void NPCUI::LButtonDown_035( int mX, int mY )
{
    int i;

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2653]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2653]);
    for ( i = 0; i < 10; ++i )
    {
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2654], uX + 296, uY + 33 * i + 44, mX, mY ) )
        {
            GSOUND::PlayClick();
            bIsClick[i] = 1;
            return;
        }
    }
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2600], uX + 298, uY + 377, mX, mY ) )
    {
        GSOUND::PlayClick();
        bIsClick[10] = 1;
    }
}

void NPCUI::LButtonUp_035( int mX, int mY )
{
    int i;

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2653]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2653]);
    for ( i = 0; i < 10; i++ )
    {
        if ( bIsClick[i] )
        {
            bIsClick[i] = 0;
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2654], uX + 296, uY + 33 * i + 44, mX, mY ) )
            {
                if ( mTribeWeaponItem[i] >= 1 )
                {
                    switch ( i )
                    {
                    case 0:

                        //if (mMYINFO->mUseAvatar.aKillOtherTribe < 500)
                        //    goto LABEL_14;

                        if ( mMYINFO->mUseAvatar.aMoney < mTribeWeaponMoneyCost )
                            goto LABEL_16;

                        mCBOXUI->Set(35, 781, aEmptyChar);
                        OffForClickNPC();
                        break;
                    case 1:
                        if ( mMYINFO->mUseAvatar.aKillOtherTribe < 1 )
                            goto LABEL_14;
                        mCBOXUI->Set(48, 781, aEmptyChar);
                        OffForClickNPC();
                        break;
                    case 2:
                        if ( mMYINFO->mUseAvatar.aKillOtherTribe >= 10 )
                        {
                            mCBOXUI->Set(52, 781, aEmptyChar);
                            OffForClickNPC();
                        }
                        else
                        {
                        LABEL_14:
                            mBASICUI->Insert1(871);
                        }
                        break;
                    case 3:
                        if ( mMYINFO->mUseAvatar.aMoney >= 500000000 )
                        {
                            mCBOXUI->Set(78, 781, aEmptyChar);
                            OffForClickNPC();
                        }
                        else
                        {
                        LABEL_16:
                            mBASICUI->Insert1(214);
                        }
                        break;
                    default:
                        return;
                    }
                }
                else
                {
                    mBASICUI->Insert1(780);
                }
            }
            return;
        }
    }
    if ( bIsClick[10] )
    {
        bIsClick[10] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2600], uX + 298, uY + 377, mX, mY ) )
            OffForClickNPC();
    }
}

void NPCUI::Draw_035( int mX, int mY )
{
    int tPosX, tPosY;
    ITEM_INFO* v21;
    char tString[1000];
    int i;

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2653]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2653]);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2653], uX, uY);
    for ( i = 0; i < 10; i++ )
    {
        if (mTribeWeaponItem[i] < 1)
            continue;

        v21 = mITEM->Search(mTribeWeaponItem[i]);
        if (!v21)
            continue;
        strcpy(tString, v21->iName);
        tPosY = uY + 33 * i + 50;
        tPosX = uX + 108;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 3);

        tPosY = uY + 33 * i + 50;
        tPosX = uX + 281;
        switch (i)
        {
        case 0:
            sprintf(tString, "%d", mTribeWeaponMoneyCost);
            mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString), tPosY, 3);
            break;
        case 1:
            strcpy(tString, "1");
            mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString), tPosY, 3);
            break;
        case 2:
            strcpy(tString, "10");
            mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString), tPosY, 3);
            break;
        case 3:
            strcpy(tString, "500000000");
            mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString), tPosY, 3);
            break;
        }
    }
    for ( i = 0; i < 10; i++ )
    {
        if ( bIsClick[i] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2655], uX + 296, uY + 33 * i + 44);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2654], uX + 296, uY + 33 * i + 44, mX, mY ) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2654], uX + 296, uY + 33 * i + 44);
        }
    }
    if ( bIsClick[10] )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2601], uX + 298, uY + 377);
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2600], uX + 298, uY + 377, mX, mY ) )
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2600], uX + 298, uY + 377);
    }
}

void NPCUI::DrawForRollover_035( int mX, int mY )
{
}

#pragma endregion NPC035
