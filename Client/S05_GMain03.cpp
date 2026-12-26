#include "H01_Platform.h"
#include "H02_GNetwork.h"
#include "H07_GUI.h"

#include "Protocol/LOGIN.h"
#include "Protocol/CLIENT.h"
#include "function.h"

#include <Iphlpapi.h>

void mac_main();
BOOL mac_socket(SOCKET sockfd, LOGIN_ADAPTER_INFO* tAdapter);

//api > result: string
char tResultString[200] = {0};

#define BG_LOGIN 14
#define INPUT_CARET 43

#define BTN_LOGIN_CONFIRM_NORMAL 8
#define BTN_LOGIN_CONFIRM_HOVER 9
#define BTN_LOGIN_CONFIRM_PRESS 10
//#define BTN_LOGIN_CONFIRM_X 106
#define BTN_LOGIN_CONFIRM_X 298

#define BTN_LOGIN_CANCEL_NORMAL 11
#define BTN_LOGIN_CANCEL_HOVER 12
#define BTN_LOGIN_CANCEL_PRESS 13
//#define BTN_LOGIN_CANCEL_X 182
#define BTN_LOGIN_CANCEL_X 374

template<typename T, int sizeofArray>
class StringArray
{
private:
    char data[sizeofArray];

public:

    StringArray()
    {
        clear();
    }
    ~StringArray()
    {
        clear();
    }

    const int size() { return sizeofArray; }

    const int length() { return (int)strlen(data); }

    void clear()
    {
        ZeroMemory(data, sizeofArray);
    }

    void copyFrom(char* other, int otherSize)
    {
        if (other && otherSize && otherSize <= sizeofArray)
        {
            CopyMemory(data, other, otherSize);
            data[otherSize-1] = '\0';
        }
    }

    void copyTo(char* other, int otherSize)
    {
        if (other && otherSize && otherSize <= sizeofArray)
        {
            CopyMemory(other, data, otherSize);
            data[otherSize - 1] = '\0';
        }
    }

    operator T* ()
    {
        return data;
    }
};
StringArray<char, MAX_USER_ID_LENGTH> uid;
StringArray<char, MAX_USER_PW_LENGTH> upw;

void MAIN::Logic3( float dTime )
{
    mMAIN_mLoginType = 1;
    int i;
    int tConnectResult;
    int tLoginResult;
    int getID = FALSE;
    int getPW = FALSE;

    switch ( mSubMode )
    {
    case 0:
        mPOINTER->Set( 0 );
        mEDITBOX->Set( 0 );
        for ( i = 0; i < ARRAYSIZE(bIsClick); i++ )
            bIsClick[i] = 0;
        mSubMode = 1;
        mTicks = 0;
        if ( mMAIN_mLoginType == 1 )
        {
            mEDITBOX->Set( 1 );
            SetWindowTextA( mEDITBOX->mDATA[0], aEmptyChar );
            SetWindowTextA( mEDITBOX->mDATA[1], aEmptyChar );
        }
        mac_main();
        return;
    case 1:
        //{
        //    DWORD ii;
        //    for (ii = 0; ii < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[ii].dwData & 0x80) == 0; ++ii)
        //        ;
        //    if (ii != mGXD->mKeyboardBufferedDataNum)
        //        if ( mGXD->mKeyboardBufferedData[ii].dwOfs == DIK_RETURN || mGXD->mKeyboardBufferedData[ii].dwOfs == DIK_NUMPADENTER )
        //            mSubMode = 2;
        //}

        return;
    case 2:
        if ( mMAIN_mLoginType == 1 )
        {
            mSubMode = 3;
            mTicks = 0;
        }
        return;
    case 3:
        if ( mMAIN_mLoginType != 1 )
        {
            mSubMode = 4;
            mTicks = 0;
            return;
        }
        //ZeroMemory( mMYINFO->uID, sizeof( mMYINFO->uID ) );
        //ZeroMemory( mMYINFO->uPW, sizeof( mMYINFO->uPW ) );
        uid.clear();
        upw.clear();


        //getID = GetWindowTextA( mEDITBOX->mDATA[0], mMYINFO->uID, sizeof( mMYINFO->uID ) );
        //getPW = GetWindowTextA( mEDITBOX->mDATA[1], mMYINFO->uPW, sizeof( mMYINFO->uPW ) );
        getID = GetWindowTextA( mEDITBOX->mDATA[0], uid, uid.size() );
        getPW = GetWindowTextA( mEDITBOX->mDATA[1], upw, upw.size() );

        #define MBOX_LOGIN_SHOW 222
        if ( !getID || !getPW )
        {
            mMBOXUI->Set( MBOX_LOGIN_SHOW, mMESSAGE->Return(12), aEmptyChar );
            mSubMode = 4;
            mTicks = 0;
            return;
        }

        mNETWORK->CONNECT_1( mWorldIP[mWorldIndex], mWorldPort[mWorldIndex], &tConnectResult );
        switch (tConnectResult)
        {
        case 0:
            //TW_LOGIN_SEND( mMYINFO->uID, mMYINFO->uPW, 90220, &tLoginResult );
            TW_LOGIN_SEND( uid, upw, 90354, &tLoginResult );
            switch (tLoginResult)
            {
            case 0:
                mMainMode = 4;
                mSubMode = 0;
                mTicks = 0;
                return;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
                mMBOXUI->Set( MBOX_LOGIN_SHOW, mMESSAGE->Return(tLoginResult + 6), aEmptyChar);
                break;
            case 8:
            case 18:
                mMBOXUI->Set( MBOX_LOGIN_SHOW, mMESSAGE->Return(2453), aEmptyChar);
                break;
            case 9:
                mMBOXUI->Set( MBOX_LOGIN_SHOW, mMESSAGE->Return(15), aEmptyChar);
                break;
            case 10:
                mMBOXUI->Set( MBOX_LOGIN_SHOW, mMESSAGE->Return(16), aEmptyChar);
                break;
            case 11:
                mMBOXUI->Set( MBOX_LOGIN_SHOW, mMESSAGE->Return(369), mMESSAGE->Return(616));
                break;
            case 12:
                mMBOXUI->Set( MBOX_LOGIN_SHOW, mMESSAGE->Return(813), aEmptyChar);
                break;
            case 13:
                mMBOXUI->Set( MBOX_LOGIN_SHOW, mMESSAGE->Return(817), aEmptyChar);
                break;
            case 14:
                mMBOXUI->Set( MBOX_LOGIN_SHOW, mMESSAGE->Return(1347), aEmptyChar);
                break;
            case 15:
                mMBOXUI->Set( MBOX_LOGIN_SHOW, mMESSAGE->Return(1349), aEmptyChar);
                break;
            case 16:
                mMBOXUI->Set( MBOX_LOGIN_SHOW, mMESSAGE->Return(229), aEmptyChar);
                break;
            case 17:
                mMBOXUI->Set( MBOX_LOGIN_SHOW, mMESSAGE->Return(1840), aEmptyChar);
                break;
            case 101:
                mMBOXUI->Set( MBOX_LOGIN_SHOW, mMESSAGE->Return(17), aEmptyChar);
                break;
            case 102:
                mMBOXUI->Set( MBOX_LOGIN_SHOW, mMESSAGE->Return(18), aEmptyChar);
                break;
            case 10000:
                mMBOXUI->Set( MBOX_LOGIN_SHOW, tResultString, aEmptyChar);
                break;
            default:
                mMBOXUI->Set( MBOX_LOGIN_SHOW, mMESSAGE->Return(19), aEmptyChar);
                break;
            }
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            mMBOXUI->Set(2, mMESSAGE->Return(tConnectResult + 1), aEmptyChar);
            break;
        default:
            mMBOXUI->Set(2, mMESSAGE->Return(6), aEmptyChar);
            break;
        }
        mSubMode = 4;
        mTicks = 0;
        return;
    }
}

void MAIN::Draw3( float dTime )
{
    LONG mX = 0, mY = 0;
    int sX = 0, sY = 0;
    int tLength = 0;
    char tString1[1000] = {0};
    CHAR tString2[1000] = {0};
    POINT Point = {0};
    
    if( !ReadyForDrawing() )
        return;

    mGXD->BeginForDrawing(0);
    TW2AddIn::mGXD->mViewMatrix = mGXD->mViewMatrix;
    TW2AddIn::mGXD->mWorldMatrix = mGXD->mWorldMatrix;
    TW2AddIn::mGXD->mCameraForward = mGXD->mCameraForward;
    TW2AddIn::mGXD->SetDefaultTextureSamplerState();
    mGXD->mGraphicDevice->Clear(0, 0, 7, 0, 1.0f, 0);
    mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
    mGXD->mGraphicDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
    mGXD->mGraphicDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    if ( TW2AddIn::mGXD->mPresentShaderProgramNumber )
    {
        TW2AddIn::mGXD->mPresentShaderProgramNumber = 0;
        TW2AddIn::mGXD->mGraphicDevice->SetVertexShader(0);
        TW2AddIn::mGXD->mGraphicDevice->SetPixelShader(0);
    }
    mGXD->BeginFor2D();
    if ( mSubMode )
    {
        extern void DrawMainBG();
        DrawMainBG();

        if (mMAIN_mLoginType == 1)
        {
            GetCursorPos(&Point);
            ScreenToClient(mApp->hMainWindow, &Point);
            mX = Point.x;
            mY = Point.y;
            sX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[BG_LOGIN]);
            sY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[BG_LOGIN]);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[BG_LOGIN], sX, sY);
            GetWindowTextA(mEDITBOX->mDATA[0], tString1, 1000);
            tLength = strlen(tString1);
            if (tString1[tLength] == 9)
            {
                tString1[tLength] = 0;
                SetWindowTextA(mEDITBOX->mDATA[0], tString1);
            }
            mUTIL->DrawFont2D(tString1, sX + 126, sY + 60, 1);
            if (mEDITBOX->mDataIndex == 1)
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[INPUT_CARET], sX + mUTIL->ReturnStringLength(tString1) + 127, sY + 60);
            }
            GetWindowTextA(mEDITBOX->mDATA[1], tString2, 1000);
            tLength = strlen(tString2);
            if (tString2[tLength] == 9)
            {
                tString2[tLength] = 0;
                SetWindowTextA(mEDITBOX->mDATA[1], tString2);
            }
            memset(tString2, '*', tLength);
            tString2[tLength] = 0;
            mUTIL->DrawFont2D(tString2, sX + 126, sY + 95, 1);
            if (mEDITBOX->mDataIndex == 2)
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[INPUT_CARET], sX + mUTIL->ReturnStringLength(tString2) + 127, sY + 95);
            }
            if (bIsClick[0])
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[BTN_LOGIN_CONFIRM_PRESS], sX + BTN_LOGIN_CONFIRM_X, sY + 126);
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[BTN_LOGIN_CONFIRM_HOVER], sX + BTN_LOGIN_CONFIRM_X, sY + 126, mX, mY) && mSubMode == 1 && !mCBOXUI->mActive)
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[BTN_LOGIN_CONFIRM_HOVER], sX + BTN_LOGIN_CONFIRM_X, sY + 126);
            }
            if (bIsClick[1])
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[BTN_LOGIN_CANCEL_PRESS], sX + BTN_LOGIN_CANCEL_X, sY + 126);
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[BTN_LOGIN_CANCEL_HOVER], sX + BTN_LOGIN_CANCEL_X, sY + 126, mX, mY) && mSubMode == 1 && !mCBOXUI->mActive)
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[BTN_LOGIN_CANCEL_HOVER], sX + BTN_LOGIN_CANCEL_X, sY + 126);
            }
        }
        mUI->Draw();
    }
    mGXD->EndFor2D();
    mGXD->EndForDrawing();
}

void MAIN::LBUTTONDOWN3( int mX, int mY )
{
    if ( mSubMode != 1 || !mMAIN_mLoginType )
    {
        return;
    }

    int sX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[BG_LOGIN]);
    int sY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[BG_LOGIN]);
    if (mX <= mEDITBOX->mEditBoxInfo[0][0] || mX >= mEDITBOX->mEditBoxInfo[0][2] || mY <= mEDITBOX->mEditBoxInfo[0][1] || mY >= mEDITBOX->mEditBoxInfo[0][3])
    {
        if (mX <= mEDITBOX->mEditBoxInfo[1][0] || mX >= mEDITBOX->mEditBoxInfo[1][2] || mY <= mEDITBOX->mEditBoxInfo[1][1] || mY >= mEDITBOX->mEditBoxInfo[1][3])
        {
            if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[BTN_LOGIN_CONFIRM_HOVER], sX + BTN_LOGIN_CONFIRM_X, sY + 126, mX, mY))
            {
                GSOUND::Play(&mGDATA->mSOUND_05[2], 0, 100, 0);
                bIsClick[0] = 1;
            }
            else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[BTN_LOGIN_CANCEL_HOVER], sX + BTN_LOGIN_CANCEL_X, sY + 126, mX, mY))
            {
                GSOUND::Play(&mGDATA->mSOUND_05[2], 0, 100, 0);
                bIsClick[1] = 1;
            }
        }
        else
        {
            mEDITBOX->Set(2);
        }
    }
    else
    {
        mEDITBOX->Set(1);
    }
}

void MAIN::LBUTTONUP3( int mX, int mY )
{
    if ( mSubMode != 1 || !mMAIN_mLoginType )
    {
        return;
    }

    int sX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[BG_LOGIN]);
    int sY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[BG_LOGIN]);
    if (bIsClick[0])
    {
        bIsClick[0] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[BTN_LOGIN_CONFIRM_HOVER], sX + BTN_LOGIN_CONFIRM_X, sY + 126, mX, mY))
        {
            mSubMode = 2;
        }
    }
    else if (bIsClick[1])
    {
        bIsClick[1] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[BTN_LOGIN_CANCEL_HOVER], sX + BTN_LOGIN_CANCEL_X, sY + 126, mX, mY))
        {
            mMainMode = 2;
            mSubMode = 0;
            mTicks = 0;
        }
    }
}

void MAIN::TW_LOGIN_SEND(char* tID, char* tPassword, int tVersion, int* tResult)
{
    TW_LOGIN_SEND2(tID, tPassword, tVersion, tResult);
}

void MAIN::TW_LOGIN_SEND2( char* tID, char* tPassword, int tVersion, int* tResult )
{
    int index01 = 0;
    int tSendValue01 = 0, tSendValue02 = 0;
    int tRecvValue01 = 0, tRecvValue02 = 0;
    int tAddKillEvent0 = 0, tAddKillEvent1 = 0, tAddKillEvent2 = 0;
    char tBuffer[1000] = {0};
    int tBufferSize = 0;

    CL_LOGIN_SEND *s = (CL_LOGIN_SEND*)&tBuffer[0];

    #ifdef LNW33
    if( !mac_socket(mNETWORK->mSocket, &s->tAdapter) )
    {
        *tResult = 10000;
        strcpy(tResultString, "!!!MAC Address: Error!!!");
        return;
    }
    #endif

    s->tProtocol = CLP_LOGIN_SEND;
    CopyMemory( s->tID, tID, MAX_USER_ID_LENGTH );
    CopyMemory( s->tPassword, tPassword, MAX_USER_PW_LENGTH );
    CopyMemory( &s->tVersion, &tVersion, 4 );
    tBufferSize = sizeof(CL_LOGIN_SEND);

    *tResult = mNETWORK->SendToLoginServer( tBuffer, tBufferSize );
    if( *tResult )
        return;

    *tResult = mNETWORK->RecvFromLoginServer( sizeof(LC_LOGIN_RECV_ALL) );
    if( *tResult )
        return;
 
    LC_LOGIN_RECV_ALL*r = (LC_LOGIN_RECV_ALL*)&mNETWORK->mBuffer[0];
    LC_LOGIN_RECV* login_enc = &r->login;
    XOR_PACKET(login_enc, sizeof(*login_enc));

    *tResult = r->login.tResult;
    CopyMemory( mMYINFO->uID, r->login.tID, MAX_USER_ID_LENGTH );
    mMYINFO->mUserSort = r->login.tUserSort;
    mMYINFO->mGoodFellow = r->login.tGoodFellow;
    mMYINFO->mLoginPlace = r->login.tLoginPlace;
    mMYINFO->mLoginPremium = r->login.tLoginPremium;
    mMYINFO->mSecondLoginSort = r->login.tSecondLoginSort;
    CopyMemory( mMYINFO->uMousePassword, r->login.tMousePassword, MAX_MOUSE_PASSWORD_LENGTH );
    mMYINFO->mSecretCardIndex01 = r->login.tSecretCardIndex01;
    mMYINFO->mSecretCardIndex02 = r->login.tSecretCardIndex02;
    CopyMemory( mMYINFO->mWebItem, r->login.tGiftInfo, sizeof(r->login.tGiftInfo) );

    #ifdef LNW33
    CopyMemory(tResultString, r->login.tResultString, sizeof(r->login.tResultString));
    #endif

    if ( r->login.tResult != 0 )
    {
        return;
    }

    #ifndef USE_AVATAR_RECV2

    CopyMemory(&mMYINFO->mSelectAvt[0], &r->avatar[0].tAvatarInfo, sizeof(AVATAR_INFO));
    CopyMemory(&mMYINFO->mSelectAvt[1], &r->avatar[1].tAvatarInfo, sizeof(AVATAR_INFO));
    CopyMemory(&mMYINFO->mSelectAvt[2], &r->avatar[2].tAvatarInfo, sizeof(AVATAR_INFO));

    #else

    for (int avtIndex = 0; avtIndex < MAX_USER_AVATAR_NUM; avtIndex++)
    {
        AVATAR_INFO* p1 = &mMYINFO->mSelectAvt[avtIndex];
        LC_USER_AVATAR_RECV2* p2 = &r->avatar[avtIndex];
        scopyAvtXorInt(p1, p2, aVisibleState);
        scopyAvtXorInt(p1, p2, aSpecialState);
        scopyAvtXorInt(p1, p2, aTribe);
        scopyAvtXorInt(p1, p2, aPreviousTribe);
        scopyAvtXorInt(p1, p2, aGender);
        scopyAvtXorInt(p1, p2, aHeadType);
        scopyAvtXorInt(p1, p2, aFaceType);
        scopyAvtXorInt(p1, p2, aLevel1);
        scopyAvtXorInt(p1, p2, aLevel2);
        scopyAvtXorInt(p1, p2, aHalo);
        scopyAvtXorInt(p1, p2, aRebirthNum);
        scopyAvtXorInt(p1, p2, aKillOtherTribe);
        scopyAvtXorInt(p1, p2, aSkillPoint);
        scopyAvtXorInt(p1, p2, aEatLifePotion);
        scopyAvtXorInt(p1, p2, aEatManaPotion);
        scopyAvtXorInt(p1, p2, aEatStrPotion);
        scopyAvtXorInt(p1, p2, aEatDexPotion);
        scopyAvtXorInt(p1, p2, aEatElePotion);
        scopyAvtXorInt(p1, p2, aCostumeIndex);

        scopyAvtXorChar(p1, p2, aName, MAX_AVATAR_NAME_LENGTH);
        scopyAvtXorChar(p1, p2, aGuildName, MAX_GUILD_NAME_LENGTH);
        scopyAvtXorChar2(p1, p2, aFriend, MAX_FRIEND_NUM, MAX_AVATAR_NAME_LENGTH);
        scopyAvtXorChar(p1, p2, aTeacher, MAX_AVATAR_NAME_LENGTH);
        scopyAvtXorChar(p1, p2, aStudent, MAX_AVATAR_NAME_LENGTH);

        scopyAvtXorIntArr(p1, p2, aLogoutInfo, _int * MAX_LOG_OUT_INFO_NUM);
        scopyAvtXorIntArr(p1, p2, aEquip, _int * (MAX_EQUIP_SLOT_NUM * MAX_EQUIP_VALUE_NUM));
        scopyAvtXorIntArr(p1, p2, aInventory, _int * (MAX_INVENTORY_PAGE_NUM * MAX_INVENTORY_SLOT_NUM * MAX_INVENTORY_VALUE_NUM));
        scopyAvtXorIntArr(p1, p2, aStoreItem, _int * (MAX_STORE_ITEM_PAGE_NUM * MAX_STORE_ITEM_SLOT_NUM * MAX_STORE_ITEM_VALUE_NUM));
        scopyAvtXorIntArr(p1, p2, aPetBag, _int * MAX_PET_BAG_SLOT_NUM);
        scopyAvtXorIntArr(p1, p2, aCostume, _int * MAX_AVATAR_COSTUME_NUM);
    }

    #endif

    tAddKillEvent0 = r->recom.tAddKillOtherTribe0;
    tAddKillEvent1 = r->recom.tAddKillOtherTribe1;
    tAddKillEvent2 = r->recom.tAddKillOtherTribe2;
    mMYINFO->mSelectAvt[0].aKillOtherTribe += tAddKillEvent0;
    mMYINFO->mSelectAvt[1].aKillOtherTribe += tAddKillEvent1;
    mMYINFO->mSelectAvt[2].aKillOtherTribe += tAddKillEvent2;

    mMYINFO->unk_CE10 = r->recom2.tAddKillOtherTribe0;
    mMYINFO->unk_CE14 = r->recom2.tAddKillOtherTribe1;
    mMYINFO->unk_CE18 = r->recom2.tAddKillOtherTribe2;

    if ( tAddKillEvent0 > 0 || tAddKillEvent1 > 0 || tAddKillEvent2 > 0 )
    {
        mMBOXUI->Set(1, mMESSAGE->Return(1785), aEmptyChar);
    }
    mMYINFO_PetExp = 0;
    mMYINFO_MountExp = 0;
    mMYINFO_HeroPoint = 0;
    #ifdef TOURNAMENT_REGISTER
    mMYINFO_TournamentFlag = 0;
    #endif
    mMYINFO->mMoveZoneState = 0;



}


typedef std::map<std::string, PIP_ADAPTER_INFO> AddressTableMap;
AddressTableMap addressTable;

typedef struct _FIRST_ADAPTER_INFO {
    BOOL Valid;
    char AdapterName[MAX_ADAPTER_NAME_LENGTH + 4];
    char Description[MAX_ADAPTER_DESCRIPTION_LENGTH + 4];
    ULONG PhysicalAddressLength;
    BYTE PhysicalAddress[MAX_ADAPTER_ADDRESS_LENGTH];
    CHAR IPAddress[16];
    _FIRST_ADAPTER_INFO()
    {
        Valid = FALSE;
        AdapterName[0] = '\0';
        Description[0] = '\0';
        PhysicalAddressLength = 0UL;
        IPAddress[0] = '\0';
    }
} FIRST_ADAPTER_INFO;
FIRST_ADAPTER_INFO firstAdapter;
void mac_main() {
    PIP_ADAPTER_INFO pAdapterInfo = NULL;
    if (!addressTable.size())
    {
        IP_ADAPTER_INFO AdapterInfo[16];
        DWORD dwBufLen = sizeof(AdapterInfo);

        DWORD dwStatus = GetAdaptersInfo(AdapterInfo, &dwBufLen);

        pAdapterInfo = AdapterInfo;
        do {

            std::string key = "";
            for (UINT i = 0; i < pAdapterInfo->AddressLength; i++) {

                char mac[10] = { 0 };

                if (i == (pAdapterInfo->AddressLength - 1))
                    sprintf(mac, "%.2X", (int)pAdapterInfo->Address[i]);
                else
                    sprintf(mac, "%.2X-", (int)pAdapterInfo->Address[i]);
                key.append(mac);
            }

            addressTable.insert(std::make_pair(key, pAdapterInfo));

            const char* macAddress = key.c_str();
            printf("Adapter Name: %s\n", pAdapterInfo->AdapterName);
            printf("Adapter Description: %s\n", pAdapterInfo->Description);

            IP_ADDR_STRING* ipAddress = &(pAdapterInfo->IpAddressList);
            char* IPv4Address = NULL;
            while (ipAddress) {
                printf("IP Address: %s\n", ipAddress->IpAddress.String);
                IPv4Address = ipAddress->IpAddress.String;
                ipAddress = ipAddress->Next;
            }
            printf("MAC Address: %s\n\n", macAddress);

            if (!firstAdapter.Valid)
            {
                firstAdapter.Valid = TRUE;
                memcpy(firstAdapter.AdapterName, pAdapterInfo->AdapterName, sizeof(firstAdapter.AdapterName));
                memcpy(firstAdapter.Description, pAdapterInfo->Description, sizeof(firstAdapter.Description));
                firstAdapter.PhysicalAddressLength = pAdapterInfo->AddressLength;
                memcpy(firstAdapter.PhysicalAddress, pAdapterInfo->Address, sizeof(firstAdapter.PhysicalAddress));
                if(IPv4Address)
                    memcpy(firstAdapter.IPAddress, IPv4Address, sizeof(firstAdapter.IPAddress));
            }

            pAdapterInfo = pAdapterInfo->Next;
        } while (pAdapterInfo);

    }
	//for (AddressTableMap::iterator it = addressTable.begin(); it != addressTable.end(); ++it)
	//{
	//	pAdapterInfo = it->second;
	//	const char* macAddress = it->first.c_str();
	//	printf("Adapter Name: %s\n", pAdapterInfo->AdapterName);
	//	printf("Adapter Description: %s\n", pAdapterInfo->Description);
	//	printf("MAC Address: %s\n\n", macAddress);
	//}
}

BOOL mac_socket(SOCKET sockfd, LOGIN_ADAPTER_INFO* tAdapter) {
    PIP_ADAPTER_INFO pAdapterInfo = NULL;

    IP_ADAPTER_INFO AdapterInfo[16];
    DWORD dwBufLen = sizeof(AdapterInfo);

    DWORD dwStatus = GetAdaptersInfo(AdapterInfo, &dwBufLen);

    pAdapterInfo = AdapterInfo;
    do {

        //std::string key = "";
        //for (UINT i = 0; i < pAdapterInfo->AddressLength; i++) {
        //
        //    char mac[10] = { 0 };
        //    
        //    BYTE u = (BYTE)pAdapterInfo->Address[i];
        //    tAdapter->PhysicalAddress[i] = u;
        //
        //   // if (i == (pAdapterInfo->AddressLength - 1))
        //   //     sprintf(mac, "%.2X", (int)pAdapterInfo->Address[i]);
        //   // else
        //   //     sprintf(mac, "%.2X-", (int)pAdapterInfo->Address[i]);
        //   ////key.append(mac);
        //}

        //const char* macAddress = key.c_str();
        //printf("Adapter Name: %s\n", pAdapterInfo->AdapterName);
        //printf("Adapter Description: %s\n", pAdapterInfo->Description);

        IP_ADDR_STRING* ipAddress = &(pAdapterInfo->IpAddressList);
        char* IPv4Address = NULL;
        while (ipAddress) {
            //printf("IP Address: %s\n", ipAddress->IpAddress.String);
            if (strcmp(ipAddress->IpAddress.String, "0.0.0.0") != 0)
            {
                IPv4Address = ipAddress->IpAddress.String;
                break;
            }
            ipAddress = ipAddress->Next;
        }
        //printf("MAC Address: %s\n\n", macAddress);

        if (IPv4Address)
        {
            //StrCpyNW(tAdapter->FriendlyName, pAdapterInfo->FriendlyName, sizeof(tAdapter->FriendlyName)); tAdapter->FriendlyName[sizeof(tAdapter->FriendlyName)-1] = L'\0';
            StrCpyN(tAdapter->AdapterName, pAdapterInfo->AdapterName, sizeof(tAdapter->AdapterName)); tAdapter->AdapterName[sizeof(tAdapter->AdapterName) - 1] = '\0';
            //StrCpyNW(tAdapter->Description, pAdapterInfo->Description, sizeof(tAdapter->Description)); tAdapter->Description[sizeof(tAdapter->Description) - 1] = L'\0';
            StrCpyN(tAdapter->IPAddress, IPv4Address, sizeof(tAdapter->IPAddress)); tAdapter->IPAddress[sizeof(tAdapter->IPAddress) - 1] = '\0';
            tAdapter->PhysicalAddressLength = pAdapterInfo->AddressLength;
            memcpy(tAdapter->PhysicalAddress, pAdapterInfo->Address, pAdapterInfo->AddressLength);
            return TRUE;
        }

        pAdapterInfo = pAdapterInfo->Next;
    } while (pAdapterInfo);

    return FALSE;
}

//BOOL mac_socket(SOCKET sockfd, LOGIN_ADAPTER_INFO* tAdapter) {
//    BOOL found = FALSE;
//    struct sockaddr_in localAddress = {0};
//    int addrLen = sizeof(localAddress);
//    getsockname(sockfd, (struct sockaddr*)&localAddress, &addrLen);
//
//    IP_ADAPTER_ADDRESSES* adapters, * adapter;
//    ULONG bufferSize = 0;
//    GetAdaptersAddresses(AF_INET, 0, NULL, NULL, &bufferSize);
//    adapters = (IP_ADAPTER_ADDRESSES*)malloc(bufferSize);
//    GetAdaptersAddresses(AF_INET, 0, NULL, adapters, &bufferSize);
//
//    for (adapter = adapters; adapter != NULL; adapter = adapter->Next) {
//        IP_ADAPTER_UNICAST_ADDRESS* address;
//        for (address = adapter->FirstUnicastAddress; address != NULL; address = address->Next) {
//            struct sockaddr_in* ipAddress = (struct sockaddr_in*)address->Address.lpSockaddr;
//            if (ipAddress->sin_addr.S_un.S_addr == localAddress.sin_addr.S_un.S_addr) {
//
//                //std::string macAddress = "";
//                tAdapter->PhysicalAddressLength = adapter->PhysicalAddressLength;
//                for (UINT i = 0; i < adapter->PhysicalAddressLength; i++) {
//
//                    char mac[10] = { 0 };
//
//                    BYTE u = (BYTE)adapter->PhysicalAddress[i];
//                    tAdapter->PhysicalAddress[i] = u;
//
//                    //if (i == (adapter->PhysicalAddressLength - 1)) {
//                    //    sprintf(mac, "%2X", u );
//                    //}
//                    //else {
//                    //    sprintf(mac, "%2X-", u);
//                    //}
//                    //macAddress.append(mac);
//                }
//
//                //StrCpyNW(tAdapter->FriendlyName, adapter->FriendlyName, sizeof(tAdapter->FriendlyName)); tAdapter->FriendlyName[sizeof(tAdapter->FriendlyName)-1] = L'\0';
//                StrCpyN(tAdapter->AdapterName, adapter->AdapterName, sizeof(tAdapter->AdapterName)); tAdapter->AdapterName[sizeof(tAdapter->AdapterName) - 1] = '\0';
//                //StrCpyNW(tAdapter->Description, adapter->Description, sizeof(tAdapter->Description)); tAdapter->Description[sizeof(tAdapter->Description) - 1] = L'\0';
//                StrCpyN(tAdapter->IPAddress, inet_ntoa(ipAddress->sin_addr), sizeof(tAdapter->IPAddress)); tAdapter->IPAddress[sizeof(tAdapter->IPAddress) - 1] = '\0';
//
//                //wprintf(L"Detected:\n");
//                //wprintf(L"Adapter Name: %s\n", tAdapter->FriendlyName);
//                //printf("Adapter Serial Name: %s\n", tAdapter->AdapterName);
//                //wprintf(L"Adapter Description: %s\n", tAdapter->Description);
//                //printf("MAC Address: %s, %d\n", macAddress.c_str(), macAddress.size());
//                //printf("IP Address: %s\n", tAdapter->IPAddress);
//                //printf("\n");
//
//                found = TRUE;
//                break;
//            }
//        }
//    }
//
//    free(adapters);
//
//    return found;
//}