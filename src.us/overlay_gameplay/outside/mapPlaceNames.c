#include <ultra64.h>
#include <stdarg.h>
#include "common.h"
#include "overlay_gameplay/outside/mapPlaceNames.h"

/* 801488F0_1578A0: map place names, referenced by mapFocusPoints in weaponData.c. mapPlaceNames itself is in .data,
 * which is not linked. */
const char D_801488F0_1578A0[] = "Parenthos Village";
const char D_80148904_1578B4[] = "Trumptonas Town";
const char D_80148914_1578C4[] = "Pollstura Suburbs";
const char D_80148928_1578D8[] = "Perikonous Settlement";
const char D_80148940_1578F0[] = "Genakos Coastal Village";
const char D_80148958_157908[] = "Mikatos Hamlet";
const char D_80148968_157918[] = "Mixapolous Town";
const char D_80148978_157928[] = "Nestavosi Suburbs";
const char D_8014898C_15793C[] = "Tamalopolous Settlement";
const char D_801489A4_157954[] = "ALIEN PROCESSOR";
const char D_801489B4_157964[] = "ALIEN PROCESSOR";
const char D_801489C4_157974[] = "ALIEN PROCESSOR";
const char D_801489D4_157984[] = "SHIELD GENERATOR";
const char D_801489E8_157998[] = "Mackenzie Military Hangar";
const char D_80148A04_1579B4[] = "The Red Mountains Entrance";
const char D_80148A20_1579D0[] = "Saint Mungo's Monastery";
const char D_80148A38_1579E8[] = "Summit Of Light";
const char D_80148A48_1579F8[] = "The Statues Of Talosous";
const char D_80148A60_157A10[] = "Xerxas Military Depot";
const char D_80148A78_157A28[] = "Mikatos Windmill";
const char D_80148A8C_157A3C[] = "Mikatos Watergate";
const char D_80148AA0_157A50[] = "Mixapolous Chapel";
const char D_80148AB4_157A64[] = "Captain Punto's Boatshed";
const char D_80148AD0_157A80[] = "The Pointer Statues";
const char D_80148AE4_157A94[] = "Atlantous Temple";
const char D_80148AF8_157AA8[] = "Ancient Tunnel";
const char D_80148B08_157AB8[] = "Winthropp Airfield";
const char D_80148B1C_157ACC[] = "Davrosi Airfield South";
const char D_80148B34_157AE4[] = "Crossing Point";
const char D_80148B44_157AF4[] = "SHIELD PORTAL";
const char D_80148B54_157B04[] = "SHIELD PORTAL";
const char D_80148B64_157B14[] = "SHIELD PORTAL";
const char D_80148B74_157B24[] = "Swampville";
const char D_80148B80_157B30[] = "Bob's Bargain Boathouse";
const char D_80148B98_157B48[] = "Rob's Reliable Rentals";
const char D_80148BB0_157B60[] = "Swampville Cable Car";
const char D_80148BC8_157B78[] = "SHIELD PORTAL";
const char D_80148BD8_157B88[] = "SHIELD PORTAL";
const char D_80148BE8_157B98[] = "Jonesville Military Base";
const char D_80148C04_157BB4[] = "Elemental Earth Temple";
const char D_80148C1C_157BCC[] = "Guardian of Mount Rua-Rua";
const char D_80148C38_157BE8[] = "Great Elemental Temple";
const char D_80148C50_157C00[] = "SHIELD PORTAL";
const char D_80148C60_157C10[] = "Rua-Rua West Village";
const char D_80148C78_157C28[] = "Rua-Rua East Village";
const char D_80148C90_157C40[] = "Mount Rua-Rua";
const char D_80148CA0_157C50[] = "Mosy Isle Village";
const char D_80148CB4_157C64[] = "Port Humphrey";
const char D_80148CC4_157C74[] = "Elemental Fire Temple";
const char D_80148CDC_157C8C[] = "SHIELD PORTAL";
const char D_80148CEC_157C9C[] = "Elemental Water Temple";
const char D_80148D04_157CB4[] = "North Fang Village";
const char D_80148D18_157CC8[] = "South Fang Village";
const char D_80148D2C_157CDC[] = "Blackness Naval Base";
const char D_80148D44_157CF4[] = "Blackness Airfield";
const char D_80148D58_157D08[] = "Wavell Gunnery Range";
const char D_80148D70_157D20[] = "ALIEN PROCESSOR";
const char D_80148D80_157D30[] = "ALIEN PROCESSOR";
const char D_80148D90_157D40[] = "ALIEN PROCESSOR";
const char D_80148DA0_157D50[] = "ALIEN PROCESSOR";
const char D_80148DB0_157D60[] = "SHIELD GENERATOR";
const char D_80148DC4_157D74[] = "ALIEN BARRIER";
const char D_80148DD4_157D84[] = "Craggy Island Generator";
const char D_80148DEC_157D9C[] = "Radio Station";
const char D_80148DFC_157DAC[] = "Karl's Kustom Kars";
const char D_80148E10_157DC0[] = "Temporary Sewer Outlet";
const char D_80148E28_157DD8[] = "SpringVille SW Police Station";
const char D_80148E48_157DF8[] = "SpringVille Suburbs";
const char D_80148E5C_157E0C[] = "Campbellfield District Church";
const char D_80148E7C_157E2C[] = "Campbellfield Elementary";
const char D_80148E98_157E48[] = "Halsall Hospital Grounds";
const char D_80148EB4_157E64[] = "Halsall Storm Drain";
const char D_80148EC8_157E78[] = "Halsall Suburbs";
const char D_80148ED8_157E88[] = "Halsall Bridge";
const char D_80148EE8_157E98[] = "Pitts Industrial Works";
const char D_80148F00_157EB0[] = "Blackfoot Gulch";
const char D_80148F10_157EC0[] = "Terra Pueblos";
const char D_80148F20_157ED0[] = "Creek of the Running Buffalo";
const char D_80148F40_157EF0[] = "Slow Bull Point";
const char D_80148F50_157F00[] = "ALIEN PROCESSOR";
const char D_80148F60_157F10[] = "Wakon-Tinka Reservation";
const char D_80148F78_157F28[] = "Chieftain Payohteh's Hut";
const char D_80148F94_157F44[] = "Wakon-Tinka Ridge";
const char D_80148FA8_157F58[] = "Base Station 508";
const char D_80148FBC_157F6C[] = "Administration Office";
const char D_80148FD4_157F84[] = "Main Barracks 01-08";
const char D_80148FE8_157F98[] = "Barracks 09-16";
const char D_80148FF8_157FA8[] = "Science Block";
const char D_80149008_157FB8[] = "Military Complex";
const char D_8014901C_157FCC[] = "ALIEN PROCESSOR";
const char D_8014902C_157FDC[] = "SHIELD GENERATOR";
const char D_80149040_157FF0[] = "ALIEN PROCESSOR";
const char D_80149050_158000[] = "SHIELD PORTAL";
const char D_80149060_158010[] = "SHIELD PORTAL";
const char D_80149070_158020[] = "SHIELD PORTAL";
const char D_80149080_158030[] = "SHIELD PORTAL";
const char D_80149090_158040[] = "Petrozansk";
const char D_8014909C_15804C[] = "East Petrozansk";
const char D_801490AC_15805C[] = "Dorzet";
const char D_801490B4_158064[] = "Chemical Factory";
const char D_801490C8_158078[] = "Pelatz";
const char D_801490D0_158080[] = "Research Base";
const char D_801490E0_158090[] = "Railway Station";
const char D_801490F0_1580A0[] = "Novoscale Nuclear Base";
const char D_80149108_1580B8[] = "Djugashvilli";
const char D_80149118_1580C8[] = "Tibernaya";
const char D_80149124_1580D4[] = "Zhivago";
const char D_8014912C_1580DC[] = "Military Base";
const char D_8014913C_1580EC[] = "Vadensk";
const char D_80149144_1580F4[] = "ALIEN PROCESSOR";
const char D_80149154_158104[] = "ALIEN PROCESSOR";
const char D_80149164_158114[] = "ALIEN PROCESSOR";
const char D_80149174_158124[] = "ALIEN PROCESSOR";
const char D_80149184_158134[] = "Novoscale";
const char D_80149190_158140[] = "Oil Rig Adnah";
const char D_801491A0_158150[] = "Oil Rig Dvah";
const char D_801491B0_158160[] = "Oil Rig Tree";
const char D_801491C0_158170[] = "Oil Rig Chetree";
const char D_801491D0_158180[] = "SHIELD GENERATOR";
const char D_801491E4_158194[] = "SHIELD PORTAL";
const char D_801491F4_1581A4[] = "SHIELD PORTAL";
const char D_80149204_1581B4[] = "SHIELD PORTAL";
const char D_80149214_1581C4[] = "SHIELD PORTAL";
const char D_80149224_1581D4[] = "SHIELD PORTAL";
const char D_80149234_1581E4[] = "SHIELD PORTAL";
const char D_80149244_1581F4[] = "Thruster Engine Lambda";
const char D_8014925C_15820C[] = "Thruster Engine Omicron";
const char D_80149274_158224[] = "Thruster Engine Epsilon";
const char D_8014928C_15823C[] = "Thruster Engine Gamma";
const char D_801492A4_158254[] = "Detention Center";
const char D_801492B8_158268[] = "Central Command Tower";
const char D_801492D0_158280[] = "Crystal Wastes";
const char D_801492E0_158290[] = "Alien Spore Pod";
const char D_801492F0_1582A0[] = "Acid Processor";
const char D_80149300_1582B0[] = "Acid Processor";
const char D_80149310_1582C0[] = "Acid Processor";
const char D_80149320_1582D0[] = "Acid Processor";
const char D_80149330_1582E0[] = "Alien City Entrance";
const char D_80149344_1582F4[] = "Alien Radar Station";
const char D_80149358_158308[] = "Fundus Forest";
const char D_80149368_158318[] = "Alien Power Station";

const char *mapPlaceNames[] = {
	D_801488F0_1578A0,
	D_80148904_1578B4,
	D_80148914_1578C4,
	D_80148928_1578D8,
	D_80148940_1578F0,
	D_80148958_157908,
	D_80148968_157918,
	D_80148978_157928,
	D_8014898C_15793C,
	D_801489A4_157954,
	D_801489B4_157964,
	D_801489C4_157974,
	D_801489D4_157984,
	D_801489E8_157998,
	D_80148A04_1579B4,
	D_80148A20_1579D0,
	D_80148A38_1579E8,
	D_80148A48_1579F8,
	D_80148A60_157A10,
	D_80148A78_157A28,
	D_80148A8C_157A3C,
	D_80148AA0_157A50,
	D_80148AB4_157A64,
	D_80148AD0_157A80,
	D_80148AE4_157A94,
	D_80148AF8_157AA8,
	D_80148B08_157AB8,
	D_80148B1C_157ACC,
	D_80148B34_157AE4,
	D_80148B44_157AF4,
	D_80148B54_157B04,
	D_80148B64_157B14,
	D_80148B74_157B24,
	D_80148B80_157B30,
	D_80148B98_157B48,
	D_80148BB0_157B60,
	D_80148BC8_157B78,
	D_80148BD8_157B88,
	D_80148BE8_157B98,
	D_80148C04_157BB4,
	D_80148C1C_157BCC,
	D_80148C38_157BE8,
	D_80148C50_157C00,
	D_80148C60_157C10,
	D_80148C78_157C28,
	D_80148C90_157C40,
	D_80148CA0_157C50,
	D_80148CB4_157C64,
	D_80148CC4_157C74,
	D_80148CDC_157C8C,
	D_80148CEC_157C9C,
	D_80148D04_157CB4,
	D_80148D18_157CC8,
	D_80148D2C_157CDC,
	D_80148D44_157CF4,
	D_80148D58_157D08,
	D_80148D70_157D20,
	D_80148D80_157D30,
	D_80148D90_157D40,
	D_80148DA0_157D50,
	D_80148DB0_157D60,
	D_80148DC4_157D74,
	D_80148DD4_157D84,
	D_80148DEC_157D9C,
	D_80148DFC_157DAC,
	D_80148E10_157DC0,
	D_80148E28_157DD8,
	D_80148E48_157DF8,
	D_80148E5C_157E0C,
	D_80148E7C_157E2C,
	D_80148E98_157E48,
	D_80148EB4_157E64,
	D_80148EC8_157E78,
	D_80148ED8_157E88,
	D_80148EE8_157E98,
	D_80148F00_157EB0,
	D_80148F10_157EC0,
	D_80148F20_157ED0,
	D_80148F40_157EF0,
	D_80148F50_157F00,
	D_80148F60_157F10,
	D_80148F78_157F28,
	D_80148F94_157F44,
	D_80148FA8_157F58,
	D_80148FBC_157F6C,
	D_80148FD4_157F84,
	D_80148FE8_157F98,
	D_80148FF8_157FA8,
	D_80149008_157FB8,
	D_8014901C_157FCC,
	D_8014902C_157FDC,
	D_80149040_157FF0,
	D_80149050_158000,
	D_80149060_158010,
	D_80149070_158020,
	D_80149080_158030,
	D_80149090_158040,
	D_8014909C_15804C,
	D_801490AC_15805C,
	D_801490B4_158064,
	D_801490C8_158078,
	D_801490D0_158080,
	D_801490E0_158090,
	D_801490F0_1580A0,
	D_80149108_1580B8,
	D_80149118_1580C8,
	D_80149124_1580D4,
	D_8014912C_1580DC,
	D_8014913C_1580EC,
	D_80149144_1580F4,
	D_80149154_158104,
	D_80149164_158114,
	D_80149174_158124,
	D_80149184_158134,
	D_80149190_158140,
	D_801491A0_158150,
	D_801491B0_158160,
	D_801491C0_158170,
	D_801491D0_158180,
	D_801491E4_158194,
	D_801491F4_1581A4,
	D_80149204_1581B4,
	D_80149214_1581C4,
	D_80149224_1581D4,
	D_80149234_1581E4,
	D_80149244_1581F4,
	D_8014925C_15820C,
	D_80149274_158224,
	D_8014928C_15823C,
	D_801492A4_158254,
	D_801492B8_158268,
	D_801492D0_158280,
	D_801492E0_158290,
	D_801492F0_1582A0,
	D_80149300_1582B0,
	D_80149310_1582C0,
	D_80149320_1582D0,
	D_80149330_1582E0,
	D_80149344_1582F4,
	D_80149358_158308,
	D_80149368_158318,
};
