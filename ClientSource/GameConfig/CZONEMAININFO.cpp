#include "H01_Platform.h"

#if 0
BOOL ZONEMAININFO::Init()
{
    int i;

    for (i = 0; i < MAX_ZONE_NUMBER_NUM; i++)
    {
        mZoneLevelInfo[i][0] = 0;
        mZoneLevelInfo[i][1] = 0;
        mZoneTribeInfo[i][0] = -1;
        mZoneTribeInfo[i][1] = 0;
        switch (i)
        {
        case 0:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 0;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 1:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 0;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 2:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 0;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 3:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 0;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 4:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 5:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 6:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 7:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 8:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 9:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 10:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 2;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 11:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 2;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 12:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 2;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 13:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 2;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 14:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 15:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 0;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 16:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 0;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 17:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 0;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 18:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 19:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 20:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 21:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 22:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 23:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 24:
            mZoneLevelInfo[i][0] = 150;
            mZoneLevelInfo[i][1] = 153;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 25:
            mZoneLevelInfo[i][0] = 150;
            mZoneLevelInfo[i][1] = 153;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 26:
            mZoneLevelInfo[i][0] = 150;
            mZoneLevelInfo[i][1] = 153;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 27:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 2;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 28:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 2;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 29:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 2;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 30:
            mZoneLevelInfo[i][0] = 154;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 31:
            mZoneLevelInfo[i][0] = 154;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 32:
            mZoneLevelInfo[i][0] = 154;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 33:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 34:
            mZoneLevelInfo[i][0] = 150;
            mZoneLevelInfo[i][1] = 153;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 35:
            mZoneLevelInfo[i][0] = 154;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 36:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 37:
            mZoneLevelInfo[i][0] = 90;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 38:
            mZoneLevelInfo[i][0] = 90;
            mZoneLevelInfo[i][1] = 112;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 39:
            mZoneLevelInfo[i][0] = 90;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 0;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 40:
            mZoneLevelInfo[i][0] = 90;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 41:
            mZoneLevelInfo[i][0] = 90;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 2;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 42:
            mZoneLevelInfo[i][0] = 90;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 0;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 43:
            mZoneLevelInfo[i][0] = 90;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 44:
            mZoneLevelInfo[i][0] = 90;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 2;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 45:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 0;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 46:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 47:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 2;
            mZoneTribeInfo[i][1] = 0;
            break;
        #ifndef NEW_ZONE049_L
        case 48: mZoneLevelInfo[i][0] = 10; mZoneLevelInfo[i][1] = 112; mZoneTribeInfo[i][0] = 11; mZoneTribeInfo[i][1] = 1; break;
        #else
        case 48: mZoneLevelInfo[i][0] = 106; mZoneLevelInfo[i][1] = 112; mZoneTribeInfo[i][0] = 11; mZoneTribeInfo[i][1] = 1; break;
        #endif
        case 49:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 112;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 50:
            mZoneLevelInfo[i][0] = 20;
            mZoneLevelInfo[i][1] = 29;
            mZoneTribeInfo[i][0] = 12;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 51:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 52:
            mZoneLevelInfo[i][0] = 30;
            mZoneLevelInfo[i][1] = 39;
            mZoneTribeInfo[i][0] = 13;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 53:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 54:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 55:
            mZoneLevelInfo[i][0] = 90;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 0;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 56:
            mZoneLevelInfo[i][0] = 90;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 57:
            mZoneLevelInfo[i][0] = 90;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 2;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 58:
            mZoneLevelInfo[i][0] = 90;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 0;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 59:
            mZoneLevelInfo[i][0] = 90;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 60:
            mZoneLevelInfo[i][0] = 90;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 2;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 61:
            mZoneLevelInfo[i][0] = 90;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 0;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 62:
            mZoneLevelInfo[i][0] = 90;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 0;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 63:
            mZoneLevelInfo[i][0] = 90;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 0;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 64:
            mZoneLevelInfo[i][0] = 90;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 65:
            mZoneLevelInfo[i][0] = 90;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 66:
            mZoneLevelInfo[i][0] = 90;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 67:
            mZoneLevelInfo[i][0] = 90;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 2;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 68:
            mZoneLevelInfo[i][0] = 90;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 2;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 69:
            mZoneLevelInfo[i][0] = 90;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 2;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 70:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 0;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 71:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 72:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 2;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 73:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 74:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 75:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 76:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 77:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 78:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 79:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 80:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 81:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 82:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 83:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 84:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 2;
            break;
        case 85:
            mZoneLevelInfo[i][0] = 150;
            mZoneLevelInfo[i][1] = 153;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 2;
            break;
        case 86:
            mZoneLevelInfo[i][0] = 154;
            mZoneLevelInfo[i][1] = 156;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 2;
            break;
        case 87:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 16;
            mZoneTribeInfo[i][1] = 2;
            break;
        case 88:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 89:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 90:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 91:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 92:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 93:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 94:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 95:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 96:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 97:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 98:
            mZoneLevelInfo[i][0] = 154;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 2;
            break;
        case 99:
            mZoneLevelInfo[i][0] = 154;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 2;
            break;
        case 100:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 101:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 102:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 103:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 104:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 105:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 106:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 107:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 108:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        #ifndef NEW_ZONE104_G
        case 109: mZoneLevelInfo[i][0] = 146; mZoneLevelInfo[i][1] = 157; mZoneTribeInfo[i][0] = 4; mZoneTribeInfo[i][1] = 0; break;
        #else
        case 109: mZoneLevelInfo[i][0] = 145; mZoneLevelInfo[i][1] = 145; mZoneTribeInfo[i][0] = 4; mZoneTribeInfo[i][1] = 2; break;
        #endif
        case 110:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 111:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 112:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 113:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 114:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 115:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 116:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 117:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 10;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 118: mZoneLevelInfo[i][0] = 1; mZoneLevelInfo[i][1] = 157; mZoneTribeInfo[i][0] = 10; mZoneTribeInfo[i][1] = 0; break;
        case 119:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 156;
            mZoneTribeInfo[i][0] = 11;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 120:
            mZoneLevelInfo[i][0] = 150;
            mZoneLevelInfo[i][1] = 153;
            mZoneTribeInfo[i][0] = 11;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 121:
            mZoneLevelInfo[i][0] = 154;
            mZoneLevelInfo[i][1] = 156;
            mZoneTribeInfo[i][0] = 11;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 122:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 123:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 124:
            mZoneLevelInfo[i][0] = 145;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 125:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 126:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 127:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 128:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 129:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 130:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 131:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 132:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 133:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 134:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 135:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 136:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 137:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 138:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 139:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 3;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 140:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 3;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 141:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 3;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 142:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 3;
            mZoneTribeInfo[i][1] = 1;
            break;
        #ifndef NEW_ZONE039_M
        case 143:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 145;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 144:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        #else
        case 143: mZoneLevelInfo[i][0] = 113; mZoneLevelInfo[i][1] = 126; mZoneTribeInfo[i][0] = -1; mZoneTribeInfo[i][1] = 0; break;
        case 144: mZoneLevelInfo[i][0] = 127; mZoneLevelInfo[i][1] = 145; mZoneTribeInfo[i][0] = -1; mZoneTribeInfo[i][1] = 0; break;
        #endif
        case 145:
            mZoneLevelInfo[i][0] = 40;
            mZoneLevelInfo[i][1] = 49;
            mZoneTribeInfo[i][0] = 11;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 146:
            mZoneLevelInfo[i][0] = 50;
            mZoneLevelInfo[i][1] = 59;
            mZoneTribeInfo[i][0] = 12;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 147:
            mZoneLevelInfo[i][0] = 60;
            mZoneLevelInfo[i][1] = 69;
            mZoneTribeInfo[i][0] = 13;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 148:
            mZoneLevelInfo[i][0] = 70;
            mZoneLevelInfo[i][1] = 79;
            mZoneTribeInfo[i][0] = 11;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 149:
            mZoneLevelInfo[i][0] = 80;
            mZoneLevelInfo[i][1] = 89;
            mZoneTribeInfo[i][0] = 12;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 150:
            mZoneLevelInfo[i][0] = 90;
            mZoneLevelInfo[i][1] = 99;
            mZoneTribeInfo[i][0] = 13;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 151:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 105;
            mZoneTribeInfo[i][0] = 13;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 152:
            mZoneLevelInfo[i][0] = 106;
            mZoneLevelInfo[i][1] = 112;
            mZoneTribeInfo[i][0] = 13;
            mZoneTribeInfo[i][1] = 1;
            break;
        #ifndef NEW_ZONE049_M
        case 153: mZoneLevelInfo[i][0] = 113; mZoneLevelInfo[i][1] = 145; mZoneTribeInfo[i][0] = 11; mZoneTribeInfo[i][1] = 1; break;
        #else
        case 153: mZoneLevelInfo[i][0] = 143; mZoneLevelInfo[i][1] = 145; mZoneTribeInfo[i][0] = 11; mZoneTribeInfo[i][1] = 1; break;
        #endif
        case 154:
            mZoneLevelInfo[i][0] = 116;
            mZoneLevelInfo[i][1] = 118;
            mZoneTribeInfo[i][0] = 12;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 155:
            mZoneLevelInfo[i][0] = 119;
            mZoneLevelInfo[i][1] = 121;
            mZoneTribeInfo[i][0] = 13;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 156:
            mZoneLevelInfo[i][0] = 122;
            mZoneLevelInfo[i][1] = 124;
            mZoneTribeInfo[i][0] = 11;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 157:
            mZoneLevelInfo[i][0] = 125;
            mZoneLevelInfo[i][1] = 127;
            mZoneTribeInfo[i][0] = 12;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 158:
            mZoneLevelInfo[i][0] = 128;
            mZoneLevelInfo[i][1] = 130;
            mZoneTribeInfo[i][0] = 13;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 159:
            mZoneLevelInfo[i][0] = 131;
            mZoneLevelInfo[i][1] = 133;
            mZoneTribeInfo[i][0] = 11;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 160:
            mZoneLevelInfo[i][0] = 134;
            mZoneLevelInfo[i][1] = 136;
            mZoneTribeInfo[i][0] = 12;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 161:
            mZoneLevelInfo[i][0] = 137;
            mZoneLevelInfo[i][1] = 139;
            mZoneTribeInfo[i][0] = 13;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 162:
            mZoneLevelInfo[i][0] = 140;
            mZoneLevelInfo[i][1] = 142;
            mZoneTribeInfo[i][0] = 13;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 163:
            mZoneLevelInfo[i][0] = 143;
            mZoneLevelInfo[i][1] = 145;
            mZoneTribeInfo[i][0] = 13;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 164:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 165:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 166:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 167:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 168:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 169:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 170:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 171:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 172:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 173:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 174:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 112;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 175:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 112;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 176:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 112;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 177:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 122;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 178:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 122;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 179:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 122;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 180:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 122;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 181:
            mZoneLevelInfo[i][0] = 123;
            mZoneLevelInfo[i][1] = 132;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 182:
            mZoneLevelInfo[i][0] = 123;
            mZoneLevelInfo[i][1] = 132;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 183:
            mZoneLevelInfo[i][0] = 123;
            mZoneLevelInfo[i][1] = 132;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 184:
            mZoneLevelInfo[i][0] = 123;
            mZoneLevelInfo[i][1] = 132;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 185:
            mZoneLevelInfo[i][0] = 133;
            mZoneLevelInfo[i][1] = 142;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 186:
            mZoneLevelInfo[i][0] = 133;
            mZoneLevelInfo[i][1] = 142;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 187:
            mZoneLevelInfo[i][0] = 133;
            mZoneLevelInfo[i][1] = 142;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 188:
            mZoneLevelInfo[i][0] = 133;
            mZoneLevelInfo[i][1] = 142;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        #ifndef NEW_ZONE175_M
        case 189: mZoneLevelInfo[i][0] = 113; mZoneLevelInfo[i][1] = 145; mZoneTribeInfo[i][0] = 4; mZoneTribeInfo[i][1] = 0; break;
        case 190: mZoneLevelInfo[i][0] = 113; mZoneLevelInfo[i][1] = 145; mZoneTribeInfo[i][0] = 5; mZoneTribeInfo[i][1] = 0; break;
        case 191: mZoneLevelInfo[i][0] = 113; mZoneLevelInfo[i][1] = 145; mZoneTribeInfo[i][0] = 6; mZoneTribeInfo[i][1] = 0; break;
        case 192: mZoneLevelInfo[i][0] = 113; mZoneLevelInfo[i][1] = 145; mZoneTribeInfo[i][0] = 7; mZoneTribeInfo[i][1] = 0; break;
        #else
        case 189: mZoneLevelInfo[i][0] = 143; mZoneLevelInfo[i][1] = 145; mZoneTribeInfo[i][0] = 4; mZoneTribeInfo[i][1] = 0; break;
        case 190: mZoneLevelInfo[i][0] = 143; mZoneLevelInfo[i][1] = 145; mZoneTribeInfo[i][0] = 5; mZoneTribeInfo[i][1] = 0; break;
        case 191: mZoneLevelInfo[i][0] = 143; mZoneLevelInfo[i][1] = 145; mZoneTribeInfo[i][0] = 6; mZoneTribeInfo[i][1] = 0; break;
        case 192: mZoneLevelInfo[i][0] = 143; mZoneLevelInfo[i][1] = 145; mZoneTribeInfo[i][0] = 7; mZoneTribeInfo[i][1] = 0; break;
        #endif
        case 193:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 14;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 194:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 112;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        #ifndef NEW_ZONE195_M
        case 195: mZoneLevelInfo[i][0] = 113; mZoneLevelInfo[i][1] = 145; mZoneTribeInfo[i][0] = -1; mZoneTribeInfo[i][1] = 2; break;
        #else
        case 195: mZoneLevelInfo[i][0] = 143; mZoneLevelInfo[i][1] = 145; mZoneTribeInfo[i][0] = -1; mZoneTribeInfo[i][1] = 2; break;
        #endif
        case 196:
            mZoneLevelInfo[i][0] = 123;
            mZoneLevelInfo[i][1] = 132;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 2;
            break;
        case 197:
            mZoneLevelInfo[i][0] = 133;
            mZoneLevelInfo[i][1] = 142;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 2;
            break;
        case 198:
            mZoneLevelInfo[i][0] = 143;
            mZoneLevelInfo[i][1] = 145;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 2;
            break;
        case 199:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 200:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 201:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 202:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 203:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 204:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 205:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 206:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 207:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 208:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 209:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 210:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 211:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 212:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 213:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 214:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 215:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 216:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 217:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 218:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 219:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 220:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 221:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 222:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 223:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 224:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 225:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 226:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 227:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 228:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 229:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 230:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 231:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 232:
            mZoneLevelInfo[i][0] = 100;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 233:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 234:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 235:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 236:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 237:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 238:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 239:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 240:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 241:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 242:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 243:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 244:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 245:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 246:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 247:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 248:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 249:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 15;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 250:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 251:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 252:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 253:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 254:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 255:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 256:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 257:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 258:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 259:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 260:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 261:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 262:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 263:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 264:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 265:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 266:
            mZoneLevelInfo[i][0] = 70;
            mZoneLevelInfo[i][1] = 112;
            mZoneTribeInfo[i][0] = 15;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 267:
            mZoneLevelInfo[i][0] = 113;
            mZoneLevelInfo[i][1] = 145;
            mZoneTribeInfo[i][0] = 15;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 268:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 15;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 269:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 270:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 271:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 272:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 273:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 274:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 275:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 276:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 277:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 278:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 279:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 280:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 281:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 282:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 283:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 284:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 285:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 286:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 4;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 287:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 5;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 288:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 6;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 289:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 7;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 290:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 291:
        case 292:
        case 293:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 294:
        case 295:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 11;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 296:
        case 297:
        case 298:
            mZoneLevelInfo[i][0] = 1;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 301:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 302:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 303:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 304:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 305:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 306:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 309:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 310:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 311:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 318:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 149;
            mZoneTribeInfo[i][0] = 11;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 319:
            mZoneLevelInfo[i][0] = 150;
            mZoneLevelInfo[i][1] = 153;
            mZoneTribeInfo[i][0] = 11;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 320:
            mZoneLevelInfo[i][0] = 154;
            mZoneLevelInfo[i][1] = 156;
            mZoneTribeInfo[i][0] = 11;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 321:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 11;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 322:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 11;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 323:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 324:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 325:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 326:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 327:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 328:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 329:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = -1;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 338:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 10;
            mZoneTribeInfo[i][1] = 0;
            break;
        case 339:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 16;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 340:
            mZoneLevelInfo[i][0] = 157;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 11;
            mZoneTribeInfo[i][1] = 1;
            break;
        case 344:
            mZoneLevelInfo[i][0] = 146;
            mZoneLevelInfo[i][1] = 157;
            mZoneTribeInfo[i][0] = 11;
            mZoneTribeInfo[i][1] = 1;
            break;
        default:
            continue;
        }
    }
    return 1;
}

void ZONEMAININFO::Free()
{
}

int ZONEMAININFO::ReturnMinZoneLevelInfo(int tZoneNumber)
{
    if ( ( tZoneNumber < MIN_VALID_ZONE_NUMBER ) || ( tZoneNumber > MAX_VALID_ZONE_NUMBER ) )
    {
        return 0;
    }
    return mZoneLevelInfo[( tZoneNumber - 1 )][0];
}

int ZONEMAININFO::ReturnMaxZoneLevelInfo(int tZoneNumber)
{
    if ( ( tZoneNumber < MIN_VALID_ZONE_NUMBER ) || ( tZoneNumber > MAX_VALID_ZONE_NUMBER ) )
    {
        return 0;
    }
    return mZoneLevelInfo[( tZoneNumber - 1 )][1];
}

int ZONEMAININFO::ReturnZoneTribeInfo1(int tZoneNumber)
{
    if ( ( tZoneNumber < MIN_VALID_ZONE_NUMBER ) || ( tZoneNumber > MAX_VALID_ZONE_NUMBER ) )
    {
        return -1;
    }
    return mZoneTribeInfo[ ( tZoneNumber - 1 )][0];
}

int ZONEMAININFO::ReturnZoneTribeInfo2(int tZoneNumber)
{
    if ( ( tZoneNumber < MIN_VALID_ZONE_NUMBER ) || ( tZoneNumber > MAX_VALID_ZONE_NUMBER ) )
    {
        return -1;
    }
    return mZoneTribeInfo[ ( tZoneNumber - 1 )][1];
}
#else
#include "../Header/S18_MyZoneInfo.cpp"
#endif
