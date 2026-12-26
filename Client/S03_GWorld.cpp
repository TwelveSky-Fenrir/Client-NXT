#include "H01_Platform.h"

extern int gxdPresentZoneNumber;

GWORLD::GWORLD( void )
{
    Init();
}

GWORLD::~GWORLD( void )
{
}

void GWORLD::Init( void )
{
    mWORLD.Init();
    mRANGE1.Init();
    mRANGE2.Init();
    mRANGE3.Init();
    mSKY.Init();
    mMINIMAP[0].Init();
    mMINIMAP[1].Init();
    mMINIMAP[2].Init();
    mWSOUND.Init();
    mBGM.Init();
}

void GWORLD::Free( void )
{
    mWORLD.Free();
    mRANGE1.Free();
    mRANGE2.Free();
    mRANGE3.Free();
    mSKY.Free();
    mMINIMAP[0].Free();
    mMINIMAP[1].Free();
    mMINIMAP[2].Free();
    mWSOUND.Free();
    mBGM.Free();

    TW2AddIn::mGXD->m_Atmosphere.Destroy();
}

int GWORLD::GetRealDataNumberForWORLD( int tZoneNumber )
{
    int result;

    switch ( tZoneNumber )
    {
    case 344: result = 344; break;
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    case 4:
        result = 4;
        break;
    case 5:
        result = 175;
        break;
    case 6:
        result = 6;
        break;
    case 7:
        result = 7;
        break;
    case 8:
        result = 8;
        break;
    case 9:
        result = 9;
        break;
    case 10:
        result = 175;
        break;
    case 11:
        result = 11;
        break;
    case 12:
        result = 12;
        break;
    case 13:
        result = 13;
        break;
    case 14:
        result = 14;
        break;
    case 15:
        result = 175;
        break;
    case 16:
        result = 16;
        break;
    case 17:
        result = 17;
        break;
    case 18:
        result = 18;
        break;
    case 19:
        result = 175;
        break;
    case 20:
        result = 175;
        break;
    case 21:
        result = 175;
        break;
    case 22:
        result = 16;
        break;
    case 23:
        result = 17;
        break;
    case 24:
        result = 18;
        break;
    case 25:
        result = 175;
        break;
    case 26:
        result = 175;
        break;
    case 27:
        result = 175;
        break;
    case 28:
        result = 16;
        break;
    case 29:
        result = 17;
        break;
    case 30:
        result = 18;
        break;
    case 31:
        result = 175;
        break;
    case 32:
        result = 175;
        break;
    case 33:
        result = 175;
        break;
    case 34:
        result = 175;
        break;
    case 35:
        result = 175;
        break;
    case 36:
        result = 175;
        break;
    case 37:
        result = 37;
        break;
    case 38:
        result = 38;
        break;
    case 39:
    case 144:
    case 145:
    case 313:
    case 314:
    case 315:
    case 316:
        #ifndef LNW33
        result = 39;
        #else
        result = 126;
        #endif
        break;

    case 40:
        result = 40;
        break;
    case 41:
        result = 40;
        break;
    case 42:
        result = 40;
        break;
    case 43:
        result = 43;
        break;
    case 44:
        result = 43;
        break;
    case 45:
        result = 43;
        break;
    case 46:
        result = 46;
        break;
    case 47:
        result = 46;
        break;
    case 48:
        result = 46;
        break;
    case 49:
        result = 49;
        break;
    case 50:
        result = 170;
        break;
    case 51:
        result = 51;
        break;
    case 52:
        result = 170;
        break;
    case 53:
        result = 53;
        break;
    case 54:
        result = 54;
        break;
    case 55:
        result = 55;
        break;
    case 56:
        result = 56;
        break;
    case 57:
        result = 56;
        break;
    case 58:
        result = 56;
        break;
    case 59:
        result = 59;
        break;
    case 60:
        result = 59;
        break;
    case 61:
        result = 59;
        break;
    case 62:
        result = 16;
        break;
    case 63:
        result = 17;
        break;
    case 64:
        result = 18;
        break;
    case 65:
        result = 16;
        break;
    case 66:
        result = 17;
        break;
    case 67:
        result = 18;
        break;
    case 68:
        result = 16;
        break;
    case 69:
        result = 17;
        break;
    case 70:
        result = 18;
        break;
    case 71:
        result = 71;
        break;
    case 72:
        result = 72;
        break;
    case 73:
        result = 73;
        break;
    case 74:
        result = 74;
        break;
    case 75:
        result = 75;
        break;
    case 76:
        result = 76;
        break;
    case 77:
        result = 76;
        break;
    case 78:
        result = 76;
        break;
    case 79:
        result = 76;
        break;
    case 80:
        result = 80;
        break;
    case 81:
        result = 80;
        break;
    case 82:
        result = 80;
        break;
    case 83:
        result = 80;
        break;
    case 84:
        result = 84;
        break;
    case 85:
    case 86:
    case 87:
    case 99:
    case 100:
        result = 196;
        break;
    case 88:
        result = 88;
        break;
    case 89:
        result = 89;
        break;
    case 90:
        result = 90;
        break;
    case 91:
        result = 91;
        break;
    case 92:
        result = 91;
        break;
    case 93:
        result = 91;
        break;
    case 94:
        result = 91;
        break;
    case 95:
        result = 95;
        break;
    case 96:
        result = 95;
        break;
    case 97:
        result = 95;
        break;
    case 98:
        result = 95;
        break;
    case 101:
        result = 101;
        break;
    case 102:
        result = 101;
        break;
    case 103:
        result = 101;
        break;
    case 104:
        result = 104;
        break;
    case 105:
        result = 105;
        break;
    case 106:
        result = 104;
        break;
    case 107:
        result = 105;
        break;
    case 108:
        result = 104;
        break;
    case 109:
        result = 105;
        break;
    case 110:
        result = 104;
        break;
    case 111:
        result = 105;
        break;
    case 112:
        result = 104;
        break;
    case 113:
        result = 105;
        break;
    case 114:
        result = 104;
        break;
    case 115:
        result = 105;
        break;
    case 116:
        result = 104;
        break;
    case 117:
        result = 105;
        break;
    case 118:
        result = 118;
        break;
    case 119:
        result = 119;
        break;
    case 120:
        result = 154;
        break;
    case 121:
        result = 154;
        break;
    case 122:
    case 295:
    case 296:
        result = 154;
        break;
    case 123:
        result = 175;
        break;
    case 124:
        result = 124;
        break;
    case 125:
        result = 125;
        break;
    case 126:
        result = 126;
        break;
    case 127:
        result = 126;
        break;
    case 128:
        result = 126;
        break;
    case 129:
        result = 126;
        break;
    case 130:
        result = 126;
        break;
    case 131:
        result = 126;
        break;
    case 132:
        result = 126;
        break;
    case 133:
        result = 126;
        break;
    case 134:
        result = 126;
        break;
    case 135:
        result = 126;
        break;
    case 136:
        result = 126;
        break;
    case 137:
        result = 126;
        break;
    case 138:
        result = 138;
        break;
    case 139:
        result = 138;
        break;
    case 140:
        result = 140;
        break;
    case 141:
        result = 141;
        break;
    case 142:
        result = 142;
        break;
    case 143:
        result = 143;
        break;
    case 146:
        result = 49;
        break;
    case 147:
        result = 51;
        break;
    case 148:
        result = 53;
        break;
    case 149:
        result = 49;
        break;
    case 150:
        result = 51;
        break;
    case 151:
        result = 53;
        break;
    case 152:
        result = 53;
        break;
    case 153:
        result = 53;
        break;
    case 154:
        result = 154;
        break;
    case 155:
        result = 155;
        break;
    case 156:
        result = 156;
        break;
    case 157:
        result = 154;
        break;
    case 158:
        result = 155;
        break;
    case 159:
        result = 156;
        break;
    case 160:
        result = 154;
        break;
    case 161:
        result = 155;
        break;
    case 162:
        result = 156;
        break;
    case 163:
        result = 156;
        break;
    case 164:
        result = 156;
        break;
    case 165:
        result = 138;
        break;
    case 166:
        result = 138;
        break;
    case 167:
        result = 101;
        break;
    case 168:
        result = 104;
        break;
    case 169:
        result = 105;
        break;
    case 170:
        result = 170;
        break;
    case 171:
        result = 126;
        break;
    case 172:
        result = 126;
        break;
    case 173:
        result = 126;
        break;
    case 174:
        result = 126;
        break;
    case 175:
    case 176:
    case 177:
    case 178:
    case 179:
    case 180:
    case 181:
    case 182:
    case 183:
    case 184:
    case 185:
    case 186:
    case 187:
    case 188:
    case 189:
    case 190:
    case 191:
    case 192:
    case 193:
        result = 175;
        break;
    case 194:
        result = 194;
        break;
    case 195:
        result = 195;
        break;
    case 196:
    case 197:
    case 198:
    case 199:
        result = 196;
        break;
    case 200:
    case 297:
    case 298:
    case 299:
        result = 297;
        break;
    case 201:
        result = 201;
        break;
    case 202:
        result = 202;
        break;
    case 203:
        result = 202;
        break;
    case 204:
        result = 202;
        break;
    case 205:
        result = 202;
        break;
    case 206:
        result = 206;
        break;
    case 207:
        result = 206;
        break;
    case 208:
        result = 206;
        break;
    case 209:
        result = 206;
        break;
    case 210:
        result = 126;
        break;
    case 211:
        result = 126;
        break;
    case 212:
        result = 126;
        break;
    case 213:
        result = 126;
        break;
    case 214:
        result = 126;
        break;
    case 215:
        result = 126;
        break;
    case 216:
        result = 126;
        break;
    case 217:
        result = 126;
        break;
    case 218:
        result = 126;
        break;
    case 219:
        result = 126;
        break;
    case 220:
        result = 126;
        break;
    case 221:
        result = 126;
        break;
    case 222:
        result = 222;
        break;
    case 223:
        result = 222;
        break;
    case 224:
        result = 222;
        break;
    case 225:
        result = 222;
        break;
    case 226:
        result = 222;
        break;
    case 227:
        result = 222;
        break;
    case 228:
        result = 222;
        break;
    case 229:
        result = 222;
        break;
    case 230:
        result = 222;
        break;
    case 231:
        result = 222;
        break;
    case 232:
        result = 222;
        break;
    case 233:
        result = 222;
        break;
    case 234:
        result = 234;
        break;
    case 235:
        result = 235;
        break;
    case 236:
        result = 236;
        break;
    case 237:
        result = 237;
        break;
    case 238:
        result = 235;
        break;
    case 239:
        result = 236;
        break;
    case 240:
        result = 237;
        break;
    case 241:
        result = 241;
        break;
    case 242:
        result = 241;
        break;
    case 243:
        result = 241;
        break;
    case 244:
        result = 241;
        break;
    case 245:
        result = 241;
        break;
    case 246:
        result = 241;
        break;
    case 247:
        result = 241;
        break;
    case 248:
        result = 241;
        break;
    case 249:
        result = 241;
        break;
    case 250:
        result = 267;
        break;
    case 251:
        result = 104;
        break;
    case 252:
        result = 105;
        break;
    case 253:
        result = 104;
        break;
    case 254:
        result = 105;
        break;
    case 255:
        result = 104;
        break;
    case 256:
        result = 105;
        break;
    case 257:
        result = 104;
        break;
    case 258:
        result = 105;
        break;
    case 259:
        result = 104;
        break;
    case 260:
        result = 105;
        break;
    case 261:
        result = 104;
        break;
    case 262:
        result = 105;
        break;
    case 263:
        result = 104;
        break;
    case 264:
        result = 105;
        break;
    case 265:
        result = 104;
        break;
    case 266:
        result = 105;
        break;
    case 267:
        result = 267;
        break;
    case 268:
        result = 267;
        break;
    case 269:
        result = 267;
        break;
    case 270:
        result = 270;
        break;
    case 271:
        result = 270;
        break;
    case 272:
        result = 270;
        break;
    case 273:
        result = 270;
        break;
    case 274:
        result = 270;
        break;
    case 275:
        result = 275;
        break;
    case 276:
        result = 275;
        break;
    case 277:
        result = 275;
        break;
    case 278:
        result = 275;
        break;
    case 279:
        result = 279;
        break;
    case 280:
        result = 279;
        break;
    case 281:
        result = 279;
        break;
    case 282:
        result = 279;
        break;
    case 283:
        result = 283;
        break;
    case 284:
        result = 283;
        break;
    case 285:
        result = 283;
        break;
    case 286:
        result = 283;
        break;
    case 287:
    case 288:
    case 289:
    case 290:
        result = 287;
        break;
    case 291:
        result = 291;
        break;
    case 292:
    case 293:
    case 294:
        result = 241;
        break;
    case 302:
        result = 302;
        break;
    case 303:
        result = 303;
        break;
    case 304:
        result = 304;
        break;
    case 305:
        result = 304;
        break;
    case 306:
        result = 304;
        break;
    case 307:
        result = 304;
        break;
    case 310:
        result = 310;
        break;
    case 311:
        result = 241;
        break;
    case 312:
        result = 241;
        break;
    case 319:
        result = 319;
        break;
    case 320:
        result = 319;
        break;
    case 321:
        result = 319;
        break;
    case 322:
        result = 319;
        break;
    case 323:
        result = 319;
        break;
    case 324:
        result = 324;
        break;
    case 325:
        result = 241;
        break;
    case 326:
        result = 241;
        break;
    case 327:
        result = 241;
        break;
    case 328:
        result = 241;
        break;
    case 329:
        result = 241;
        break;
    case 330:
        result = 241;
        break;
    case 337:
        result = 337;
        break;
    case 339:
        result = 118;
        break;
    case 340:
        result = 340;
        break;
    case 341:
        result = 341;
        break;
    case 335:
        result = 310;
        break;
    case 345:
        result = 302;
        break;
    default:
        result = -1;
        break;
    }
    return result;
}

int GWORLD::GetRealDataNumberForSky( int tZoneNumber )
{
    int result;

    switch ( tZoneNumber )
    {
    case 344: result = 1; break;
    case 1:
        result = 1;
        break;
    case 2:
        result = 1;
        break;
    case 3:
        result = 1;
        break;
    case 4:
        result = 1;
        break;
    case 6:
        result = 2;
        break;
    case 7:
        result = 2;
        break;
    case 8:
        result = 2;
        break;
    case 9:
        result = 2;
        break;
    case 11:
        result = 3;
        break;
    case 12:
        result = 3;
        break;
    case 13:
        result = 3;
        break;
    case 14:
        result = 3;
        break;
    case 37:
        result = 1;
        break;
    case 38:
        result = 2;
        break;
    case 43:
        result = 2;
        break;
    case 44:
        result = 2;
        break;
    case 45:
        result = 2;
        break;
    case 49:
        result = 5;
        break;
    case 50:
        result = 2;
        break;
    case 51:
        result = 5;
        break;
    case 52:
        result = 2;
        break;
    case 53:
        result = 5;
        break;
    case 54:
        result = 4;
        break;
    case 55:
        result = 3;
        break;
    case 56:
        result = 2;
        break;
    case 57:
        result = 2;
        break;
    case 58:
        result = 2;
        break;
    case 74:
        result = 3;
        break;
    case 75:
        result = 1;
        break;
    case 84:
        result = 1;
        break;
    case 85:
        result = 2;
        break;
    case 86:
        result = 2;
        break;
    case 87:
        result = 2;
        break;
    case 89:
        result = 2;
        break;
    case 90:
        result = 1;
        break;
    case 99:
        result = 2;
        break;
    case 100:
        result = 2;
        break;
    case 101:
        result = 1;
        break;
    case 102:
        result = 1;
        break;
    case 103:
        result = 1;
        break;
    case 120:
        result = 5;
        break;
    case 121:
        result = 5;
        break;
    case 122:
    case 295:
    case 296:
        result = 5;
        break;
    case 125:
        result = 5;
        break;
    case 126:
        result = 5;
        break;
    case 127:
        result = 5;
        break;
    case 128:
        result = 5;
        break;
    case 129:
        result = 5;
        break;
    case 130:
        result = 5;
        break;
    case 131:
        result = 5;
        break;
    case 132:
        result = 5;
        break;
    case 133:
        result = 5;
        break;
    case 134:
        result = 5;
        break;
    case 135:
        result = 5;
        break;
    case 136:
        result = 5;
        break;
    case 137:
        result = 5;
        break;
    case 138:
        result = 3;
        break;
    case 139:
        result = 3;
        break;
    case 140:
        result = 6;
        break;
    case 141:
        result = 1;
        break;
    case 142:
        result = 2;
        break;
    case 143:
        result = 3;
        break;
    case 146:
        result = 5;
        break;
    case 147:
        result = 5;
        break;
    case 148:
        result = 5;
        break;
    case 149:
        result = 5;
        break;
    case 150:
        result = 5;
        break;
    case 151:
        result = 5;
        break;
    case 152:
        result = 5;
        break;
    case 153:
        result = 5;
        break;
    case 154:
        result = 5;
        break;
    case 155:
        result = 5;
        break;
    case 156:
        result = 5;
        break;
    case 157:
        result = 5;
        break;
    case 158:
        result = 5;
        break;
    case 159:
        result = 5;
        break;
    case 160:
        result = 5;
        break;
    case 161:
        result = 5;
        break;
    case 162:
        result = 5;
        break;
    case 163:
        result = 5;
        break;
    case 164:
        result = 5;
        break;
    case 165:
        result = 3;
        break;
    case 166:
        result = 3;
        break;
    case 167:
        result = 1;
        break;
    case 170:
        result = 2;
        break;
    case 171:
        result = 5;
        break;
    case 172:
        result = 5;
        break;
    case 173:
        result = 5;
        break;
    case 174:
        result = 5;
        break;
    case 195:
        result = 2;
        break;
    case 196:
        result = 2;
        break;
    case 197:
        result = 2;
        break;
    case 198:
        result = 2;
        break;
    case 199:
        result = 2;
        break;
    case 200:
    case 297:
    case 298:
    case 299:
        result = 7;
        break;
    case 201:
        result = 7;
        break;
    case 210:
        result = 5;
        break;
    case 211:
        result = 5;
        break;
    case 212:
        result = 5;
        break;
    case 213:
        result = 5;
        break;
    case 214:
        result = 5;
        break;
    case 215:
        result = 5;
        break;
    case 216:
        result = 5;
        break;
    case 217:
        result = 5;
        break;
    case 218:
        result = 5;
        break;
    case 219:
        result = 5;
        break;
    case 220:
        result = 5;
        break;
    case 221:
        result = 5;
        break;
    case 234:
        result = 8;
        break;
    case 275:
        result = 3;
        break;
    case 276:
        result = 3;
        break;
    case 277:
        result = 3;
        break;
    case 278:
        result = 3;
        break;
    case 279:
        result = 3;
        break;
    case 280:
        result = 3;
        break;
    case 281:
        result = 3;
        break;
    case 282:
        result = 3;
        break;
    case 283:
        result = 3;
        break;
    case 284:
        result = 3;
        break;
    case 285:
        result = 3;
        break;
    case 286:
        result = 3;
        break;
    case 287:
    case 288:
    case 289:
    case 290:
        result = 3;
        break;
    case 291:
        result = 1;
        break;
    case 302:
        result = 1;
        break;
    case 303:
        result = 1;
        break;
    case 304:
        result = 1;
        break;
    case 305:
        result = 1;
        break;
    case 306:
        result = 1;
        break;
    case 307:
        result = 1;
        break;
    case 319:
        result = 9;
        break;
    case 320:
        result = 9;
        break;
    case 321:
        result = 9;
        break;
    case 322:
        result = 9;
        break;
    case 323:
        result = 9;
        break;
    case 340:
        result = 1;
        break;
    case 341:
        result = 1;
        break;
    case 345:
        result = 1;
        break;
    default:
        result = -1;
        break;
    }
    return result;
}

void GWORLD::Load( int tZoneNumber, int tStep )
{
    int v4;
    int v5;
    int v6;
    int v8;
    int v9;
    int v10;
    int v11;
    int v12;
    int v13;
    char tFileName[MAX_PATH] = {0};

    switch (tStep)
    {
    case 1:
        Free();
        return;
    case 2:
        v4 = GetRealDataNumberForWORLD(tZoneNumber);
        if (v4 != -1)
        {
            sprintf(tFileName, "G03_GDATA\\D07_GWORLD\\Z%03d.WG", v4);
            mWORLD.LoadWG(tFileName, 1, 1);
        }
        return;
    case 3:
        v5 = GetRealDataNumberForWORLD(tZoneNumber);
        if (v5 != -1)
        {
            sprintf(tFileName, "G03_GDATA\\D07_GWORLD\\Z%03d.WO", v5);
            mWORLD.LoadWO(tFileName, 1, 1);
        }
        return;
    case 4:
        v6 = GetRealDataNumberForWORLD(tZoneNumber);
        if (v6 != -1)
        {
            sprintf(tFileName, "G03_GDATA\\D07_GWORLD\\Z%03d.WP", v6);
            mWORLD.LoadWP(tFileName, 1, 1);
        }
        return;
    case 5:
//#define USE_WORLD_SHADOW
#ifdef USE_WORLD_SHADOW
    {
        int v7 = GetRealDataNumberForWORLD(tZoneNumber);
        if (v7 != -1)
        {
            sprintf(tFileName, "G03_GDATA\\D07_GWORLD\\Z%03d.SHADOW", v7);
            mWORLD.mShadowTexture.LoadFromDDS(tFileName, 1, 1, 1);
        }
    }
#endif
    return;
    case 6:
        v8 = GetRealDataNumberForWORLD(tZoneNumber);
        if (v8 == -1)
            return;

        switch (v8)
        {
        case 34:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z034_1.WM");
            break;
        case 49:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z049_1.WM");
            break;
        case 50:
        case 52:
        case 170:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z170_2.WM");
            mRANGE3.LoadWM(tFileName);
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z170_1.WM");
            break;
        case 51:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z051_1.WM");
            break;
        case 53:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z053_1.WM");
            break;
        case 54:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z054_1.WM");
            break;
        case 138:
        case 139:
        case 165:
        case 166:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z138_1.WM");
            break;
        case 154:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z154_1.WM");
            break;
        case 155:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z155_1.WM");
            break;
        case 156:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z156_1.WM");
            break;
        case 175:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z175_01.WM");
            break;
        case 194:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z194_1.WM");
            break;
        case 267:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z267_1.WM");
            break;
        case 270:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z270_1.WM");
            break;
        case 291:
            if (mPLAY->mWorldInfo.mGuildBattle)
                strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z291_2.WM");
            else
                strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z291_1.WM");
            break;
        case 297:
        case 298:
        case 299:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z297_1.WM");
            break;
        case 319:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z319_1.WM");
            break;
        default:
            sprintf(tFileName, "G03_GDATA\\D07_GWORLD\\Z%03d.WM", v8);
            break;
        }
        mRANGE1.LoadWM(tFileName);

        switch ( v8 )
        {
        case 34:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z034_1.WJ");
            break;
        case 49:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z049_1.WJ");
            break;
        case 51:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z051_1.WJ");
            break;
        case 53:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z053_1.WJ");
            break;
        case 154:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z154_1.WJ");
            break;
        case 155:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z155_1.WJ");
            break;
        case 156:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z156_1.WJ");
            break;
        case 175:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z175_01.WJ");
            break;
        case 194:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z194_1.WJ");
            break;
        case 267:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z267_1.WJ");
            break;
        case 270:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z270_1.WJ");
            break;
        default:
            sprintf(tFileName, "G03_GDATA\\D07_GWORLD\\Z%03d.WJ", v8);
            break;
        }
        mRANGE2.LoadWM( tFileName );
        return;
    case 7:
        gxdPresentZoneNumber = mMYINFO->mPresentZoneNumber;
        if ( tZoneNumber != -1 && ( TW2AddIn::mGXD->m_Atmosphere.m_bUseSilverLining || TW2AddIn::mGXD->m_Atmosphere.Create( "G03_GDATA\\D11_ATMOSPHERE\\", mGXD->mGraphicDevice ) ) )
        {
            sprintf( tFileName, "G03_GDATA\\D07_GWORLD\\Z%03d.ATM", tZoneNumber );
            TW2AddIn::mGXD->m_Atmosphere.Load( tFileName );
        }

        //v6 = GetRealDataNumberForSky(tZoneNumber);
        //if (v6 != -1)
        //{
        //    sprintf(tFileName, "G03_GDATA\\D08_SKY\\Z%03d.SKY", v6);
        //    mSKY.Load(tFileName, 1, 1);
        //}
        //return;
    case 8:
        v9 = GetRealDataNumberForWORLD(tZoneNumber);
        if (v9 != -1)
        {
            sprintf(tFileName, "G03_GDATA\\D07_GWORLD\\Z%03d_MINIMAP01.IMG", v9);
            mMINIMAP[0].Load( tFileName );
        }
        return;
    case 9:
        v10 = GetRealDataNumberForWORLD(tZoneNumber);
        if (v10 != -1)
        {
            sprintf(tFileName, "G03_GDATA\\D07_GWORLD\\Z%03d_MINIMAP02.IMG", v10);
            mMINIMAP[1].Load(tFileName );
        }
        return;
    case 10:
        v11 = GetRealDataNumberForWORLD(tZoneNumber);
        if ( v11 != -1 )
        {
            sprintf( tFileName, "G03_GDATA\\D07_GWORLD\\Z%03d_MINIMAP03.IMG", v11 );
            mMINIMAP[2].Load( tFileName );
        }
        return;
    case 11:
        v12 = GetRealDataNumberForWORLD(tZoneNumber);
        if ( v12 != -1 )
        {
            sprintf(tFileName, "G03_GDATA\\D09_WSOUND\\Z%03d\\Z%03d.WSOUND", v12, v12);
            mWSOUND.Load( tFileName);
        }
        return;
    case 12:
        v13 = GetRealDataNumberForWORLD(tZoneNumber);
        if (v13 != -1)
        {
            sprintf(tFileName, "G03_GDATA\\D10_WORLDBGM\\Z%03d.BGM", v13);
            mBGM.LoadFromOGG(tFileName, 1, 1, 1);
        }
        return;
    }
}

void GWORLD::ChangePresentMovingZone( int tMovingZoneSort )
{
    int v3;
    char tFileName[MAX_PATH] = {0};

    v3 = GetRealDataNumberForWORLD(mMYINFO->mPresentZoneNumber);
    if (v3 == -1)
        return;

    switch (v3)
    {
    case 291:
        if (tMovingZoneSort == 1)
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z291_1.WM");
        else
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z291_2.WM");
        break;
    case 297:
        if (tMovingZoneSort == 1)
        {
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z297_1.WM");
        }
        else if (tMovingZoneSort == 2)
        {
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z297_2.WM");
        }
        else
        {
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z297_3.WM");
        }
        break;
    case 319:
        if (tMovingZoneSort == 1)
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z319_1.WM");
        else
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z319_2.WM");
        break;
    case 324:
        if (tMovingZoneSort == 1)
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z324.WM");
        else
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z324_2.WM");
        break;
    case 34:
        if (tMovingZoneSort == 1)
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z034_1.WM");
        else
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z034_2.WM");
        break;
    case 49:
        if (tMovingZoneSort == 1)
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z049_1.WM");
        else
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z049_2.WM");
        break;
    case 51:
        if (tMovingZoneSort == 1)
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z051_1.WM");
        else
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z051_2.WM");
        break;
    case 53:
        if (tMovingZoneSort == 1)
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z053_1.WM");
        else
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z053_2.WM");
        break;
    case 54:
        if (tMovingZoneSort == 1)
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z054_1.WM");
        else
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z054_2.WM");
        break;
    case 88:
        switch (tMovingZoneSort)
        {
        case 1:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z088_1.WM");
            break;
        case 2:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z088_2.WM");
            break;
        case 3:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z088_3.WM");
            break;
        case 4:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z088_4.WM");
            break;
        case 5:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z088_5.WM");
            break;
        case 6:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z088.WM");
            break;
        }
        break;
    case 138:
    case 139:
    case 165:
    case 166:
        switch (tMovingZoneSort)
        {
        case 1:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z138_1.WM");
            break;
        case 2:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z138_2.WM");
            break;
        case 3:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z138_3.WM");
            break;
        case 4:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z138_4.WM");
            break;
        default:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z138_5.WM");
            break;
        }
        break;
    case 154:
        if (tMovingZoneSort == 1)
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z154_1.WM");
        else
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z154_2.WM");
        break;
    case 155:
        if (tMovingZoneSort == 1)
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z155_1.WM");
        else
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z155_2.WM");
        break;
    case 156:
        if (tMovingZoneSort == 1)
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z156_1.WM");
        else
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z156_2.WM");
        break;
    case 175:
        switch (tMovingZoneSort)
        {
        case 1:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z175_01.WM");
            break;
        case 2:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z175_02.WM");
            break;
        case 3:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z175_03.WM");
            break;
        case 4:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z175_04.WM");
            break;
        case 5:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z175_05.WM");
            break;
        case 6:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z175_06.WM");
            break;
        case 7:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z175_07.WM");
            break;
        case 8:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z175_08.WM");
            break;
        case 9:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z175_09.WM");
            break;
        case 10:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z175_10.WM");
            break;
        case 11:
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z175_11.WM");
            break;
        }
        break;
    case 194:
        if (tMovingZoneSort == 1)
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z194_1.WM");
        else
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z194_2.WM");
        break;
    case 267:
        if (tMovingZoneSort == 1)
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z267_1.WM");
        else
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z267_2.WM");
        break;
    case 270:
        if (tMovingZoneSort == 1)
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z270_1.WM");
        else
            strcpy(tFileName, "G03_GDATA\\D07_GWORLD\\Z270_2.WM");
        break;
    }

    if (strcmp(tFileName, aEmptyChar))
    {
        mRANGE1.Free();
        mRANGE1.LoadWM(tFileName);
    }
}
