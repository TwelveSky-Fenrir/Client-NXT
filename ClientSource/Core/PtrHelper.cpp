#include "H01_Platform.h"
#include "H02_GNetwork.h"
#include "H07_GUI.h"

#undef PInstance
#undef PInstance2

#ifndef _USREXE

#define GXDInstance(class_name, var_name, addr) class_name* m##var_name = reinterpret_cast<class_name*>(addr);
#define TWGXDInstance(addr) TW2AddIn::GXD* TW2AddIn::mGXD = reinterpret_cast<TW2AddIn::GXD*>(addr);
#define PInstanceVtx(addr) D3DVERTEXELEMENT9* mVertexElementForSKIN2 = reinterpret_cast<D3DVERTEXELEMENT9*>(addr);

#else

//#define GXDInstance( class_name, var_name, addr ) GXD* mGXD = new GXD;
//#define TWGXDInstance( addr ) TW2AddIn::GXD* TW2AddIn::mGXD = new TW2AddIn::GXD;
//#define PInstanceVtx(addr)

GXD* mGXD;
TW2AddIn::GXD* TW2AddIn::mGXD;

#endif

#if defined _USREXE || defined _USRUNITY


//namespace TW2AddIn {
//}

//GXDInstance(GXD, GXD, 0x007B60B0);
//TWGXDInstance(0x0180B9E8);
//PInstanceVtx(0x007C9A78);


#ifndef _USREXE
GXD* mGXD;
TW2AddIn::GXD* TW2AddIn::mGXD;
#endif



#define PInstance(class_name, var_name, addr) class_name* m##var_name
#define PInstance2(class_name, var_name, addr, size) class_name* var_name


#else

GXDInstance(GXD, GXD, 0x007B60B0);
TWGXDInstance(0x0180B9E8);
PInstanceVtx(0x007C9A78);

#define PInstance(class_name, var_name, addr) class_name* m##var_name = reinterpret_cast<class_name*>(addr);
#define PInstance2(class_name, var_name, addr, size) class_name* var_name = reinterpret_cast<class_name*>(addr);

#endif


PInstance(FONTCOLOR, FONTCOLOR, 0x008010E0);

PInstance(BADCHAT, BADCHAT, 0x00863BE8);
PInstance(GAMENOTICE, GAMENOTICE, 0x0084B150);
PInstance(ZONENAME, ZONENAME, 0x7FF3C0);
PInstance(MESSAGE, MESSAGE, 0x008011B0);
PInstance(BADWORD, BADWORD, 0x0087CA60);

PInstance(GAMEOPTION, GAMEOPTION, 0x00801080);
PInstance(ZONENPCINFO, ZONENPCINFO, 0x01401A40);
PInstance(ZONEMOVEINFO, ZONEMOVEINFO, 0x014ACE18);
PInstance(ZONEMAININFO, ZONEMAININFO, 0x01400460);

PInstance(APP, App, 0x007CA290);
PInstance(NETWORK, NETWORK, 0x007CA3B8);
PInstance(WORKER, WORKER, 0x007FB520);
PInstance2(CWFUNCTION, W_FUNCTION, 0x007FB120, MAX_WORKER_FUNCTION);
PInstance(TRANSFER, TRANSFER, 0x007FB920);

PInstance(GDATA, GDATA, 0x008972B8);
PInstance(FONTDATA, FONTDATA, 0x007CA2B0);
PInstance(POINTER, POINTER, 0x008958D4);

PInstance(EDITBOX, EDITBOX, 0x015C00D0);
PInstance(TS_INPUT, TS_INPUT, 0x015C0070);

PInstance(MAIN, MAIN, 0x015CD090);
PInstance(MYINFO, MYINFO, 0x015C0280);
PInstance(FACTOR, FACTOR, 0x00895924);
PInstance(UTIL, UTIL, 0x015D6894);
PInstance(PLAY, PLAY, 0x015D6898);

PInstance(LEVEL, LEVEL, 0x00895990);
PInstance(ITEM, ITEM, 0x00895974);
PInstance(SKILL, SKILL, 0x0089597C);
PInstance(MONSTER, MONSTER, 0x00895984);
PInstance(NPC, NPC, 0x008972AC);
PInstance(QUEST, QUEST, 0x0089596C);
PInstance(HELP, HELP, 0x00895960);
PInstance(GSOCKET, GSOCKET, 0x00895958);
PInstance(PET, PET, 0x00895904);

PInstance(CInnerAuto, CInnerAuto, 0x007CA130);
PInstance(NPCUI, NPCUI, 0x0176D2B0);
PInstance(UI, UI, 0x0176C140);
PInstance(BOARDUI, BOARDUI, 0x0176C148);
PInstance(AUTOCHECKUI, AUTOCHECKUI, 0x0176C740);
PInstance(CHOICEUI, CHOICEUI, 0x0176C770);
PInstance(MBOXUI, MBOXUI, 0x0176C9B8);
PInstance(CBOXUI, CBOXUI, 0x0176C828);
PInstance(TRIBENOTICEUI, TRIBENOTICEUI, 0x0176C9A8);
PInstance(TRIBENOTIFYUI, TRIBENOTIFYUI, 0x0176CB0C);
PInstance(WORLDCHATUI, WORLDCHATUI, 0x0176CB0C);
PInstance(AUTOUI, AUTOUI, 0x0176CBA8);
PInstance(ANIMALUI, ANIMALUI, 0x0176CA98);
PInstance(BONUSUI, BONUSUI, 0x0176C814);
PInstance(TRIBESKILLUI, TRIBESKILLUI, 0x0176CB8C);
PInstance(COSTUMEUI, COSTUMEUI, 0x0176C98C);
PInstance(STELLARUI, STELLARUI, 0x0176C98C);
PInstance(DREWARD_UI, DREWARD_UI, 0x0176C98C);
PInstance(HOISUNDO_UI, HOISUNDO_UI, 0x0176CBC8);
PInstance(GUILD_RANKING_UI, GUILD_RANKING_UI, 0x0176CB20);
PInstance(RANK_BUFF_UI, RANK_BUFF_UI, 0x0176C7E0);
PInstance(TRADEUI, TRADEUI, 0x0176CC10);
PInstance(PSHOPUI, PSHOPUI, 0x0176CD78);
PInstance(AVATARUI, AVATARUI, 0x0176CD28);
PInstance(STATUSUI, STATUSUI, 0x01783678);
PInstance(INVENUI, INVENUI, 0x01783950);
PInstance(SKILLUI, SKILLUI, 0x017836A8);
PInstance(QUESTUI, QUESTUI, 0x01783D10);
PInstance(PARTYUI, PARTYUI, 0x01783D30);
PInstance(FRIENDUI, FRIENDUI, 0x01796218);
PInstance(GUILDUI, GUILDUI, 0x01783D48);
PInstance(OPTIONUI, OPTIONUI, 0x01796258);
PInstance(HELPUI, HELPUI, 0x01796334);
PInstance(HERORANKUI, HERORANKUI, 0x01796320);
PInstance(TRIBEUI, TRIBEUI, 0x017965A0);
PInstance(TRIBEBANKUI, TRIBEBANKUI, 0x01796400);
PInstance(TRIBEVOTEUI, TRIBEVOTEUI, 0x01796370);
PInstance(BASICUI, BASICUI, 0x017967C0);
PInstance(SPECIAL_SHOPUI, SPECIAL_SHOPUI, 0x01796658);
PInstance(CAPSULE_SHOPUI, CAPSULE_SHOPUI, 0x017966D8);
PInstance(CHUGSOUNG_WAR_UI, CHUGSOUNG_WAR_UI, 0x017965B0);
PInstance(DRUNKUI, DRUNKUI, 0x0176C950);
PInstance(MIXSKILLUI, MIXSKILLUI, 0x0176C910);

#undef PInstance
#undef PInstance2

std::vector<void*> mPTR;

void PtrHelper_Init()
{

#if defined _USREXE || defined _USRUNITY
#define PInstance(class_name, var_name, addr)\
    m##var_name = new class_name();\
    mPTR.push_back( m##var_name );
#define PInstance2(class_name, var_name, addr, size) { \
    var_name = new class_name[size];\
    mPTR.push_back( var_name ); \
}

    mGXD = new GXD;
    TW2AddIn::mGXD = new TW2AddIn::GXD;

    mPTR.push_back((void*)mGXD);
    mPTR.push_back((void*)TW2AddIn::mGXD);


    PInstance(FONTCOLOR, FONTCOLOR, 0x008010E0);

    PInstance(BADCHAT, BADCHAT, 0x00863BE8);
    PInstance(GAMENOTICE, GAMENOTICE, 0x0084B150);
    PInstance(ZONENAME, ZONENAME, 0x7FF3C0);
    PInstance(MESSAGE, MESSAGE, 0x008011B0);
    PInstance(BADWORD, BADWORD, 0x0087CA60);

    PInstance(GAMEOPTION, GAMEOPTION, 0x00801080);
    PInstance(ZONENPCINFO, ZONENPCINFO, 0x01401A40);
    PInstance(ZONEMOVEINFO, ZONEMOVEINFO, 0x014ACE18);
    PInstance(ZONEMAININFO, ZONEMAININFO, 0x01400460);

    PInstance(APP, App, 0x007CA290);
    PInstance(FONTDATA, FONTDATA, 0x007CA2B0);
    PInstance(POINTER, POINTER, 0x008958D4);

    PInstance(NETWORK, NETWORK, 0x007CA3B8);
    PInstance(WORKER, WORKER, 0x007FB520);
    PInstance2(CWFUNCTION, W_FUNCTION, 0x007FB120, MAX_WORKER_FUNCTION);
    PInstance(TRANSFER, TRANSFER, 0x007FB920);

    PInstance(GDATA, GDATA, 0x008972B8);

    PInstance(EDITBOX, EDITBOX, 0x015C00D0);
    PInstance(TS_INPUT, TS_INPUT, 0x015C0070);

    PInstance(MAIN, MAIN, 0x015CD090);
    PInstance(MYINFO, MYINFO, 0x015C0280);
    PInstance(FACTOR, FACTOR, 0x00895924);
    PInstance(UTIL, UTIL, 0x015D6894);
    PInstance(PLAY, PLAY, 0x015D6898);

    PInstance(LEVEL, LEVEL, 0x00895990);
    PInstance(ITEM, ITEM, 0x00895974);
    PInstance(SKILL, SKILL, 0x0089597C);
    PInstance(MONSTER, MONSTER, 0x00895984);
    PInstance(NPC, NPC, 0x008972AC);
    PInstance(QUEST, QUEST, 0x0089596C);
    PInstance(HELP, HELP, 0x00895960);
    PInstance(GSOCKET, GSOCKET, 0x00895958);
    PInstance(PET, PET, 0x00895904);

    PInstance(CInnerAuto, CInnerAuto, 0x007CA130);
    PInstance(NPCUI, NPCUI, 0x0176D2B0);
    PInstance(UI, UI, 0x0176C140);
    PInstance(AUTOCHECKUI, AUTOCHECKUI, 0x0176C740);
    PInstance(BOARDUI, BOARDUI, 0x0176C148);
    PInstance(CHOICEUI, CHOICEUI, 0x0176C770);
    PInstance(MBOXUI, MBOXUI, 0x0176C9B8);
    PInstance(CBOXUI, CBOXUI, 0x0176C828);
    PInstance(TRIBENOTICEUI, TRIBENOTICEUI, 0x0176C9A8);
    PInstance(TRIBENOTIFYUI, TRIBENOTIFYUI, 0x0176CB0C);
    PInstance(WORLDCHATUI, WORLDCHATUI, 0x0176CB0C);
    PInstance(AUTOUI, AUTOUI, 0x0176CBA8);
    PInstance(ANIMALUI, ANIMALUI, 0x0176CA98);
    PInstance(BONUSUI, BONUSUI, 0x0176C814);
    PInstance(TRIBESKILLUI, TRIBESKILLUI, 0x0176CB8C);
    PInstance(COSTUMEUI, COSTUMEUI, 0x0176C98C);
    PInstance(STELLARUI, STELLARUI, 0x0176C98C);
    PInstance(DREWARD_UI, DREWARD_UI, 0x0176C98C);
    PInstance(HOISUNDO_UI, HOISUNDO_UI, 0x0176CBC8);
    PInstance(GUILD_RANKING_UI, GUILD_RANKING_UI, 0x0176CB20);
    PInstance(RANK_BUFF_UI, RANK_BUFF_UI, 0x0176C7E0);
    PInstance(TRADEUI, TRADEUI, 0x0176CC10);
    PInstance(PSHOPUI, PSHOPUI, 0x0176CD78);
    PInstance(AVATARUI, AVATARUI, 0x0176CD28);
    PInstance(STATUSUI, STATUSUI, 0x01783678);
    PInstance(INVENUI, INVENUI, 0x01783950);
    PInstance(SKILLUI, SKILLUI, 0x017836A8);
    PInstance(QUESTUI, QUESTUI, 0x01783D10);
    PInstance(PARTYUI, PARTYUI, 0x01783D30);
    PInstance(FRIENDUI, FRIENDUI, 0x01796218);
    PInstance(GUILDUI, GUILDUI, 0x01783D48);
    PInstance(OPTIONUI, OPTIONUI, 0x01796258);
    PInstance(HELPUI, HELPUI, 0x01796334);
    PInstance(HERORANKUI, HERORANKUI, 0x01796320);
    PInstance(TRIBEUI, TRIBEUI, 0x017965A0);
    PInstance(TRIBEBANKUI, TRIBEBANKUI, 0x01796400);
    PInstance(TRIBEVOTEUI, TRIBEVOTEUI, 0x01796370);
    PInstance(BASICUI, BASICUI, 0x017967C0);
    PInstance(SPECIAL_SHOPUI, SPECIAL_SHOPUI, 0x01796658);
    PInstance(CAPSULE_SHOPUI, CAPSULE_SHOPUI, 0x017966D8);
    PInstance(CHUGSOUNG_WAR_UI, CHUGSOUNG_WAR_UI, 0x017965B0);
    PInstance(DRUNKUI, DRUNKUI, 0x0176C950);
    PInstance(MIXSKILLUI, MIXSKILLUI, 0x0176C910);
#endif
}

void PtrHelper_Free()
{
    for (std::vector<void*>::iterator it = mPTR.begin(); it != mPTR.end(); it++ ) {
        operator delete (*it);
    }
    mPTR.clear();
}
