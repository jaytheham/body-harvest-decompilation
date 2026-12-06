#include <ultra64.h>
#include "common.h"

// The Java sign texts, one block per language: the text, then a table of u16
// offsets to the start of each message. The loader copies the chosen language's text and offsets to
// signStrings and signsDialogueOffsets (loader.c, "SignStrings").
// ';' ends a line; '@', '&', '%' and '^' are in-game markup.

#ifdef VERSION_EU
char javaSignTextEnglish[0xC00] = // new (src: EXE, high)
	"DANGEROUS SWAMPLAND;Swimming NOT Advised."
	"BOB'S BARGAIN BOATHOUSE;Friendly service, reasonable rates.;Credit terms available."
	"CABLE CAR STATION;Please purchase tickets from;the Main Station Building."
	"No Text."
	"DANGER OF DEATH !;Electricity Can Kill !"
	"RATLABOR VILLAGE;Rat-free for 20 years;and proud of it !"
	"ROB'S RELIABLE RENTALS;Carpentry, general repairs and;undertaking services available."
	"WARNING ! MINEFIELD !;Extreme Danger;Beyond This Point !"
	"FOR SALE !;Colonel Murtz's House.;Offers over 1,000 rupiah."
	"JONESVILLE MILITARY BASE;Non-Military Personnel will be;fired upon without warning."
	"ARTILLERY BATTERY BRAVO;Closed to Non- Military Personnel.;Beware vehicles turning."
	"CRAGGY ISLAND STATION;Access to Military;Personnel ONLY."
	"Village Of The;Elemental;Earth Temple"
	"Tunnel Of The;Earth Spirits;Closed Due To Landslide"
	"Village Of;The Great;Elemental Temple"
	";EAST RUA-RUA VILLAGE"
	";WEST RUA-RUA VILLAGE"
	"MOUNT RUA-RUA;This dormant volcano last;erupted 100 years ago."
	"PORT HUMPHREY;Harbour facilities available.;Island boat tours a speciality."
	"MOSY ISLE VILLAGE;A wretched hive of scum;and villainy. Be cautious !"
	"ELEMENTAL FIRE TEMPLE;Proceed with caution.;Lava pit contents may be hot."
	"WITCH HAG HERBAL CURES;No credit given as being;transmogrified often offends."
	";SOUTH FANG VILLAGE"
	";NORTH FANG VILLAGE"
	"BLACKNESS HARBOUR;Beware Sandbanks !"
	"BLACKNESS HARBOUR NAVY BASE;Military Personnel Only"
	"BLACKNESS AIRFIELD;Flights Available;Weather Permitting"
	"WAVELL GUNNERY RANGE;Proceed no further if red;danger flag is flying."
	";100m Marker; "
	".";
u16 javaSignOffsetsEnglish[0x80] = { // new (src: EXE, high)
	0x0000, 0x0029, 0x007C, 0x00C5, 0x00CD, 0x00F5, 0x012D, 0x0182,
	0x01BA, 0x01F5, 0x0248, 0x029B, 0x02D3, 0x02F8, 0x032B, 0x0350,
	0x0365, 0x037A, 0x03B8, 0x0403, 0x0448, 0x0491, 0x04DE, 0x04F1,
	0x0504, 0x0528, 0x055B, 0x0592, 0x05D7, 0x05E5, 0x05E6, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};
#else
char javaSignTextEnglish[0xC00] = // new (src: EXE, high)
	"DANGEROUS SWAMPLAND;Swimming NOT Advised."
	"BOB'S BARGAIN BOATHOUSE;Friendly service, reasonable rates.;Credit terms available."
	"CABLE CAR STATION;Please purchase tickets from;the Main Station Building."
	"No Text."
	"DANGER OF DEATH !;Electricity Can Kill !"
	"RATLABOR VILLAGE;Rat-free for 20 years;and proud of it !"
	"ROB'S RELIABLE RENTALS;Carpentry, general repairs and;undertaking services available."
	"WARNING ! MINEFIELD !;Extreme Danger;Beyond This Point !"
	"FOR SALE !;Colonel Murtz's House.;Offers over 1,000 rupiah."
	"JONESVILLE MILITARY BASE;Non-Military Personnel will be;fired upon without warning."
	"ARTILLERY BATTERY BRAVO;Closed to Non- Military Personnel.;Beware vehicles turning."
	"CRAGGY ISLAND STATION;Access to Military;Personnel ONLY."
	"Village Of The;Elemental;Earth Temple"
	"Tunnel Of The;Earth Spirits;Closed Due To Landslide"
	"Village Of;The Great;Elemental Temple"
	";EAST RUA-RUA VILLAGE"
	";WEST RUA-RUA VILLAGE"
	"MOUNT RUA-RUA;This dormant volcano last;erupted 100 years ago."
	"PORT HUMPHREY;Harbor facilities available.;Island boat tours a specialty."
	"MOSY ISLE VILLAGE;A wretched hive of scum;and villainy. Be cautious !"
	"ELEMENTAL FIRE TEMPLE;Proceed with caution.;Lava pit contents may be hot."
	"WITCH HAG HERBAL CURES;No credit given as being;transmogrified often offends."
	";SOUTH FANG VILLAGE"
	";NORTH FANG VILLAGE"
	"BLACKNESS HARBOUR;Beware Sandbanks !"
	"BLACKNESS HARBOUR NAVY BASE;Military Personnel Only"
	"BLACKNESS AIRFIELD;Flights Available;Weather Permitting"
	"WAVELL GUNNERY RANGE;Proceed no further if red;danger flag is flying."
	";100m Marker; "
	".;";
u16 javaSignOffsetsEnglish[0x80] = { // new (src: EXE, high)
	0x0000, 0x0029, 0x007C, 0x00C5, 0x00CD, 0x00F5, 0x012D, 0x0182,
	0x01BA, 0x01F5, 0x0248, 0x029B, 0x02D3, 0x02F8, 0x032B, 0x0350,
	0x0365, 0x037A, 0x03B8, 0x0401, 0x0446, 0x048F, 0x04DC, 0x04EF,
	0x0502, 0x0526, 0x0559, 0x0590, 0x05D5, 0x05E3, 0x05E5, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};
#endif

char javaSignTextFrench[0xC00] = // new (src: EXE, high)
	"MARECAGES DANGEREUX;Baignade interdite."
	"LES BEAUX BATEAUX DE BOB;Conseils amicaux, prix raisonnables,;paiement \340 cr\351dit envisageable."
	"TRANSPORT INTER-ILES;Veuillez acheter votre billet;dans le b\342timent principal."
	"Unused 1"
	"RISQUE D'ELECTROCUTION;Attention! Danger de mort."
	"VILLAGE DE RATLABOR;Communaut\351 pilote, sans rat;depuis 20 ans!"
	"ROB LOUE TOUT;Menuiserie, r\351paration g\351n\351rale;et pompes fun\350bres (si n\351cessaire)."
	"DANGER! CHAMPS DE MINES!;Terrain min\351 au-del\340;de cette limite!"
	"A VENDRE;Maison du capitaine Kurtz.;Proposition: \340 partir de 1000$."
	"BASE MILITAIRE DE JONESVILLE;Entr\351e interdite! Les intrus;seront abattus sans sommation. "
	"BATTERIE D'ARTILLERIE BRAVO;Secteur interdit au public.;Attention aux sorties de v\351hicules."
	"STATION DE L'ILE ESCARPEE;Acc\350s r\351serv\351 au;personnel militaire."
	"Village du temple;\351l\351mentaire de;la Terre"
	"Tunnel des esprits Terriens;Ferm\351 pour cause d'\351boulement."
	"Village du temple;\351l\351mentaire Supr\352me."
	";VILLAGE EST DE RUA-RUA"
	";VILLAGE OUEST DE RUA-RUA"
	"MONT RUA-RUA;Ce volcan endormi s'est r\351veill\351;pour la derni\350re fois il y a 100 ans."
	"PORT HUMPHREY;Services portuaires et croisi\350res;maritimes disponibles."
	"VILLAGE DE L'ILE DE MOSY;Un vrai coupe-gorge, infest\351 de;brigands caract\351riels. Prenez garde!"
	"TEMPLE DE FEU;Avancez prudemment. Les ;puits de lave peuvent \352tre chauds."
	"POTIONS D'HERBES DE SORCIERE;Attention aux remarques @d\351sobligeantes si vous ne ;voulez pas \352tre m\351tamorphos\351..."
	";VILLAGE DE CROC SUD"
	";VILLAGE DE CROC NORD"
	"PORT TENEBREUX;Attention aux sables mouvants"
	"BASE NAVALE DE PORT TENEBREUX;Secteur strictement r\351serv\351;au personnel militaire"
	"AERODROME TENEBREUX;Vols disponibles, temps permettant."
	"CENTRE DE TIR DE WAVELL;N'avancez pas si le drapeau;rouge est visible."
	";Jalon des 100m"
	".";
u16 javaSignOffsetsFrench[0x80] = { // new (src: EXE, high)
	0x0000, 0x0027, 0x0084, 0x00D2, 0x00DA, 0x010B, 0x0149, 0x019A,
	0x01D8, 0x021B, 0x0274, 0x02CF, 0x030E, 0x0337, 0x0371, 0x0397,
	0x03AE, 0x03C7, 0x041A, 0x0460, 0x04BD, 0x0506, 0x0576, 0x058A,
	0x059F, 0x05CB, 0x061B, 0x0652, 0x0698, 0x06A7, 0x06A8, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

char javaSignTextGerman[0xC00] = // new (src: EXE, high)
	"GEF\304HRLICHER SUMPF;Schwimmen VERBOTEN."
	"BOBS BILLIGE BOOTE;Netter Service, g\374nstige Preise.;Wir gew\344hren Kredite."
	"SEILBAHN;Bitte erwerben Sie Tickets;im Hauptgeb\344ude."
	"unused"
	"TODESGEFAHR!;Elektrizit\344t ist t\366dlich!"
	"DORF RATTENHAUSEN;Rattenfrei seit 20 Jahren - ;und stolz darauf!"
	"ROBS ROSTIGER RAMSCH;Schreinerei, Reparaturen und;Bestattungen aller Art."
	"WARNUNG ! MINENFELD !;\304u\337erste Vorsicht;jenseits dieses Punktes!"
	"ZU VERKAUFEN!;Colonel Murtz' Haus.;Gebote erst ab 1.000."
	"JONESVILLE MILIT\304RBASIS;Unbefugtes Personal wird;jenseits dieses Punktes erschossen."
	"ARTILLERIE-BATTERIE-BRAVO;Nur f\374r Milit\344rs. Vorsicht;vor wendenden Fahrzeugen."
	"CRAGGY-ISLAND-STATION;Zutritt NUR f\374r;Milit\344rs."
	"Dorf des;Erde-Element-;Tempels"
	"Tunnel der Erdgeister;Durch Erdrutsch verschlossen"
	"Dorf des gro\337en;Element-Tempels"
	";\326STLICHES DORF RUA-RUA"
	";WESTLICHES DORF RUA-RUA"
	"BERG RUA-RUA;Dieser unt\344tige Vulkan;ruht seit 100 Jahren."
	"HAFEN HUMPHREY;Anlegepl\344tze frei.;Billige Insel-Bootstouren."
	"DORF MOSY-ISLE;Ein Nest voller Abschaum;und Schurken. Vorsicht!"
	"FEUER-ELEMENT-TEMPEL;Mit Vorsicht passieren.;Lavasenken eventuell hei\337!"
	"KR\304UTERHEXE;Trotz anders lautender;Ger\374chte keine Kredite!"
	";S\334DLICHES DORF FANG"
	";N\326RDLICHES DORF FANG"
	"SCHWARZER HAFEN;Vorsicht: Sandb\344nke!"
	"NAVY-BASIS SCHWARZER HAFEN;Nur f\374r Milit\344rs"
	"SCHWARZES FLUGFELD;Spielt das Wetter mit,;fliegen Sie richtig mit uns."
	"WAVELL-SCHIESSSTAND;Bei roter Fahne bitte;nicht weiter."
	";100m-Markierung"
	".";
u16 javaSignOffsetsGerman[0x80] = { // new (src: EXE, high)
	0x0000, 0x0026, 0x006F, 0x00A3, 0x00A9, 0x00CF, 0x010F, 0x0158,
	0x0198, 0x01D0, 0x0224, 0x0272, 0x02A1, 0x02BF, 0x02F1, 0x0310,
	0x0327, 0x033F, 0x0378, 0x03B4, 0x03F3, 0x043A, 0x0474, 0x0488,
	0x049D, 0x04C1, 0x04EC, 0x0532, 0x0569, 0x0579, 0x057A, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};
