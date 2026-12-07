#include <ultra64.h>
#include "common.h"

// The Greece sign texts, one block per language: the text, then a table of u16
// offsets to the start of each message. The loader copies the chosen language's text and offsets to
// signStrings and signsDialogueOffsets (loader.c, "SignStrings").
// ';' ends a line; '@', '&', '%' and '^' are in-game markup.

#ifdef VERSION_EU
char greeceSignTextEnglish[0xC00] = // new (src: EXE, high)
	"CAUTION  !;DRAWBRIDGE AHEAD  !;To cross, see Toll-Master."
	"PARENTHOS VILLAGE;Founded 1897;Current Population: 10"
	"DANGER  ! SHEER DROP  !;Please exercise extreme caution;when close to the cliff edge."
	"WARNING  ! JUMP AHEAD  !;Motor Vehicles Strictly;Forbidden Beyond This Point"
	"TRUMPTONAS TOWN;Please keep FIRESTATION doors;clear in case of emergencies."
	"POLLSTURA SUBURBS;CAUTION  ! Elderly Residents  !;Please drive slowly and quietly."
	"MACKENZIE MILITARY OUTPOST;Left for TUNNEL entrance.;HANGAR prohibited to civilians."
	"SAINT MUNGO'S MONASTERY;Chapel, Dining Hall, Library;all open to the public."
	"PERIKONOUS SETTLEMENT;All visitors welcome.;Please take care on the bridge."
	"NORTH: SUMMIT OF LIGHT;EAST: TALOSOUS STATUES"
	"In bygone times passage between;these landmasses was only;granted on TALOSOUS authority."
	"XERXAS MILITARY DEPOT;Warning !;Heavy Vehicles Turning !"
	"GENAKOS COASTAL VILLAGE;Current Population 14;Take care near water's edge."
	"Trespassers Will Be Shot !;Authorised persons follow path;for XERXAS MILITARY RETREAT."
	"DANGER ! Road Ends Suddenly !;NORTH: MIKATOS WATERGATE;EAST: MIKATOS WINDMILL"
	"NOTICE ! EAST road to;MIKATOS WINDMILL impassable.;Work to clear road due soon."
	"MIKATOS HAMLET Road;Stay Off The WATERGATE !;Maximum Fine: 100 Drachmas"
	"Passage through WATERGATE;outside business hours must be;cleared by the OPERATOR."
	"MACKENZIE MOUNTAIN RESIDENCE;No Traders Or Hawkers !"
	"BEWARE ! INFESTED WATER !;Please exercise caution when;passing through this area."
	"MIXAPOLOUS TOWN;EAST: Puntos BOATSHED"
	"MIXAPOLOUS CHAPEL;Our doors are always open !;Father THEOPOLIS residing."
	"SOUTH: Puntos BOATSHED;ATLANTOUS TEMPLE boat trips;available here."
	";CAUTION ! Road Out !"
	";EAST: THE POINTER STATUES"
	"ATLANTOUS Look-Out Point;NOTICE ! The fences are here;for your own personal safety."
	"Follow West Path For QUARRY;CAUTION ! QUARRY often;flooded due to heavy rain."
	"NORTH: NESTAVOSI SUBURBS;EAST: WINTHROPP AIRFIELD;Open Day 15th June"
	"NORTH: NESTAVOSI SUBURBS;EAST: TAMALOPOLOUS"
	"EAST: WINTHROPP AIRFIELD;350m Exclusion Zone;Around AIRFIELD"
	"WINTHROPP AIRFIELD;Flying prohibited without;Pilot consent."
	"CAUTION ! STEEP SLOPES !;Civilian vehicles are not;excused past this point."
	".;";
u16 greeceSignOffsetsEnglish[0x80] = { // new (src: EXE, high)
	0x0000, 0x0039, 0x006E, 0x00C3, 0x010F, 0x015A, 0x01AC, 0x0200,
	0x024C, 0x0297, 0x02C4, 0x031C, 0x0354, 0x039E, 0x03F4, 0x0441,
	0x0490, 0x04D7, 0x0528, 0x055C, 0x05AD, 0x05D2, 0x061A, 0x065C,
	0x0671, 0x068B, 0x06DE, 0x072B, 0x076F, 0x079A, 0x07D6, 0x0811,
	0x085C, 0x085E, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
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
char greeceSignTextEnglish[0xC00] = // new (src: EXE, high)
	"CAUTION  !;DRAWBRIDGE AHEAD  !;To cross, see Toll-Master."
	"PARENTHOS VILLAGE;Founded 1897;Current Population: 10"
	"DANGER  ! SHEER DROP  !;Please exercise extreme caution;when close to the cliff edge."
	"WARNING  ! JUMP AHEAD  !;Motor Vehicles Strictly;Forbidden Beyond This Point"
	"TRUMPTONAS TOWN;Please keep FIRESTATION doors;clear in case of emergencies."
	"POLLSTURA SUBURBS;CAUTION  ! Elderly Residents  !;Please drive slowly and quietly."
	"MACKENZIE MILITARY OUTPOST;Left for TUNNEL entrance.;HANGAR prohibited to civilians."
	"SAINT MUNGO'S MONASTERY;Chapel, Dining Hall, Library;all open to the public."
	"PERIKONOUS SETTLEMENT;All visitors welcome.;Please take care on the bridge."
	"NORTH: SUMMIT OF LIGHT;EAST: TALOSOUS STATUES"
	"In bygone times passage between;these landmasses was only;granted on TALOSOUS authority."
	"XERXAS MILITARY DEPOT;Warning !;Heavy Vehicles Turning !"
	"GENAKOS COASTAL VILLAGE;Current Population 14;Take care near water's edge."
	"Trespassers Will Be Shot !;Authorized persons follow path;for XERXAS MILITARY RETREAT."
	"DANGER ! Road Ends Suddenly !;NORTH: MIKATOS WATERGATE;EAST: MIKATOS WINDMILL"
	"NOTICE ! EAST road to;MIKATOS WINDMILL impassable.;Work to clear road due soon."
	"MIKATOS HAMLET Road;Stay Off The WATERGATE !;Maximum Fine: 100 Drachmas"
	"Passage through WATERGATE;outside business hours must be;cleared by the OPERATOR."
	"MACKENZIE MOUNTAIN RESIDENCE;No Traders Or Hawkers !"
	"BEWARE ! INFESTED WATER !;Please exercise caution when;passing through this area."
	"MIXAPOLOUS TOWN;EAST: Puntos BOATSHED"
	"MIXAPOLOUS CHAPEL;Our doors are always open !;Father THEOPOLIS residing."
	"SOUTH: Puntos BOATSHED;ATLANTOUS TEMPLE boat trips;available here."
	";CAUTION ! Road Out !"
	";EAST: THE POINTER STATUES"
	"ATLANTOUS Look-Out Point;NOTICE ! The fences are here;for your own personal safety."
	"Follow West Path For QUARRY;CAUTION ! QUARRY often;flooded due to heavy rain."
	"NORTH: NESTAVOSI SUBURBS;EAST: WINTHROPP AIRFIELD;Open Day 15th June"
	"NORTH: NESTAVOSI SUBURBS;EAST: TAMALOPOLOUS"
	"EAST: WINTHROPP AIRFIELD;350m Exclusion Zone;Around AIRFIELD"
	"WINTHROPP AIRFIELD;Flying prohibited without;Pilot consent."
	"CAUTION ! STEEP SLOPES !;Civilian vehicles are not;excused past this point."
	".;";
u16 greeceSignOffsetsEnglish[0x80] = { // new (src: EXE, high)
	0x0000, 0x0039, 0x006E, 0x00C3, 0x010F, 0x015A, 0x01AC, 0x0200,
	0x024C, 0x0297, 0x02C4, 0x031C, 0x0354, 0x039E, 0x03F4, 0x0441,
	0x0490, 0x04D7, 0x0528, 0x055C, 0x05AD, 0x05D2, 0x061A, 0x065C,
	0x0671, 0x068B, 0x06DE, 0x072B, 0x076F, 0x079A, 0x07D6, 0x0811,
	0x085C, 0x085E, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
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

char greeceSignTextFrench[0xC00] = // new (src: EXE, high)
	"ATTENTION!;PONT-LEVIS!;Pour traverser, voyez le Gardien."
	"PARENTHOS;Cr\351\351 en 1897;Population actuelle : 10"
	"DANGER! FALAISE A PIC!;Veuillez faire attention lorsque;vous \352tes pr\350s du bord."
	"CHUTE DANGEREUSE! ;Attention: v\351hicules motoris\351s;strictement interdits."
	"TRUMPTONAS;Ne pas stationner devant;les portes de la CASERNE."
	"FAUBOURG POLLSTURA;Attention! Personnes \342g\351es!;Conduisez prudemment."
	"POSTE MILITAIRE MACKENZIE;Entr\351e du TUNNEL \340 gauche.;HANGAR interdit aux civils."
	"MONAST\310RE SAINT MUNGO;Chapelle, r\351fectoire, biblioth\350que;ouverts au public."
	"CAMP PERIKOUNOS;Bienvenue \340 tous les visiteurs.;Soyez prudents sur le pont."
	"NORD : PIC DES LUMIERES;EST : STATUES DE TALOUSOS"
	"En ces temps recul\351s, seul;TALOUSOS autorisait le passage;entre ces deux terres."
	"DEPOT MILITAIRE DE XERXAS;Danger! Sortie de v\351hicules!"
	"VILLAGE COTIER GENAKOS;Population actuelle : 14;Soyez prudent sur le rivage."
	"Passage interdit. Tir \340 Vue!;Acc\350s au REFUGE MILITAIRE XERXAS.;Personnes autoris\351es uniquement."
	"DANGER ! Voie sans issue !;NORD : ECLUSE MIKATOS;EST : MOULIN MIKATOS"
	"ATTENTION ! Route Est vers;le MOULIN MIKATOS bloqu\351e;pour cause de travaux."
	"Route du HAMEAU MIKATOS;ECLUSE INTERDITE !;Amende : 100 Drachmes"
	"Pour passer l'ECLUSE, en dehors;des heures ouvrables, demandez;l'autorisation \340 l'\351clusier."
	"RESIDENCE MONTAGNE MACKENZIE;Repr\351sentants et vendeurs;interdits!"
	"ATTENTION! EAU POLLUEE!;Vous traversez cette zone \340 vos;risques et p\351rils."
	"MIXAPOLOUS;EST: EMBARCAD\310RE Punto."
	"CHAPELLE MIXAPOLOUS;Le P\350re THEOPOLIS vous;accueille chaleureusement."
	"SUD : EMBARCAD\310RE Punto;Bateau disponible pour le ;TEMPLE ATLANTE."
	";ATTENTION! Voie sans issue !"
	";EST: STATUES AUX TORCHES"
	"Belv\351d\350re ATLANTIDE;ATTENTION ! Ne vous penchez;pas au-dessus des rembardes."
	"Suivre le chemin Ouest pour;la CARRIERE. ATTENTION !;La carri\350re est souvent inond\351e."
	"NORD : FAUBOURG NESTAVOSI;EST : AERODROME WINTHROPP;Ouverture le 15 Juin."
	"NORD : FAUBOURG NESTAVOSI;EST : TAMALOPOULOS"
	"EST : AERODROME WINTHROPP;P\351rim\350tre de s\351curit\351 : 350m;autour de L'AERODROME"
	"AERODROME WINTHROPP;Vol interdit sans l'accord;du pilote."
	"ATTENTION! PENTES RAIDES!;V\351hicules civils interdits;au-del\340 de cette limite."
	".";
u16 greeceSignOffsetsFrench[0x80] = { // new (src: EXE, high)
	0x0000, 0x0038, 0x0067, 0x00B6, 0x00FE, 0x013B, 0x017F, 0x01CF,
	0x021A, 0x0265, 0x0296, 0x02E6, 0x031C, 0x0368, 0x03C7, 0x040C,
	0x0457, 0x0497, 0x04F2, 0x0533, 0x057D, 0x059F, 0x05E4, 0x0626,
	0x0643, 0x065C, 0x06A8, 0x06FD, 0x0746, 0x0772, 0x07BE, 0x07F7,
	0x0844, 0x0845, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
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

char greeceSignTextGerman[0xC00] = // new (src: EXE, high)
	"VORSICHT!;ZUGBR\334CKE VORAUS!;Bitte W\344rter aufsuchen."
	"DORF PARENTHOS;Gegr\374ndet: 1897;Bev\366lkerung: 10"
	"VORSICHT, KLIPPEN!;Bitte den Klippen nur mit;gr\366\337ter Vorsicht n\344hern."
	"WARNUNG! RAMPE VORAUS!;Motorfahrzeuge d\374rfen;nicht weiter."
	"STADT TRUMPTONAS;T\374ren der FEUERWACHE;f\374r Notf\344lle freihalten."
	"VORORT POLLSTURA;VORSICHT! Alterswohnsitz!;Langsam und vorsichtig fahren."
	"MILIT\304RVORPOSTEN MACKENZIE;TUNNEL-Eingang links.;HANGAR-Zutritt verboten."
	"ST. MUNGOS KLOSTER;Kapelle, B\374cherei und Speisesaal;f\374r Touristen freigegeben."
	"SIEDLUNG PERIKONOS;Herzlich willkommen.;Vorsicht auf der Br\374cke."
	"NORDEN: H\334GEL DES LICHTS;OSTEN: TALOSOS-STATUEN"
	"In vergangenen Tagen wurde;das \334berqueren nur durch;TALOSOS gew\344hrt."
	"XERXAS MILIT\304RDEPOT;Warnung! Fahrzeuge kreuzen!"
	"K\334STENSTADT GENAKOS;Bev\366lkerung: 14;Vorsicht in der N\344he des Wassers."
	"Unbefugte werden erschossen!;Autorisiertes Personal folgt dem Weg;zum MILIT\304RPOSTEN XERXAS."
	"VORSICHT! Abruptes Stra\337enende!;NORDEN: MIKATOS SCHLEUSE;OSTEN: MIKATOS WINDM\334HLE"
	"HINWEIS! \326STLICHE Stra\337e zu;MIKATOS WINDM\334HLE unpassierbar.;Die Arbeiten dauern an."
	"Stra\337e MIKATOS D\326RFCHEN;Meiden Sie die SCHLEUSE!;Maximale Strafe: 100 Drachmen"
	"Zutritt zur SCHLEUSE au\337erhalb;der \326ffnungszeiten gew\344hrt;nur der DIENSTHABENDE."
	"MACKENZIES GEBIRGSSITZ;Keine Vertreterbesuche erw\374nscht!"
	"VORSICHT! GIFTIGES WASSER!;Bitte passieren Sie diese Gegend;nur mit \344u\337erster Vorsicht."
	"STADT MIXAPOLOS;OSTEN: Puntos BOOTSHALLE"
	"MIXAPOLOS-KAPELLE;Unsere Pforten stehen offen!;Es betet Vater THEOPOLIS."
	"S\334DEN: Puntos BOOTSHALLE;Wir bieten Bootstouren;zum ATLANTOS TEMPEL."
	";VORSICHT! Stra\337enende!"
	";OSTEN: DIE ZEIGENDEN STATUEN"
	"Aussichtspunkt ATLANTOS;HINWEIS! Die Gatter sind nur;zu Ihrer eigenen Sicherheit."
	"Im Westen liegt der STEINBRUCH;VORSICHT! STEINBURCH;durch heftigen Regen \374berflutet."
	"NORDEN: VORORT NESTAVOSI;OSTEN: WINTHROPP-FLUGFELD;Er\366ffnung am 15. Juni"
	"NORDEN: VORORT NESTAVOSI;OSTEN: TAMALOPOLOS"
	"OSTEN: WINTHROPP-FLUGFELD;350m Sperrgebiet rings;um das FLUGFELD"
	"WINTHROPP-FLUGFELD;Fl\374ge ohne Zustimmung;eines Piloten untersagt."
	"VORSICHT! GEF\304LLE!;Personenwagen k\366nnen;diesen Punkt nicht passieren."
	".";
u16 greeceSignOffsetsGerman[0x80] = { // new (src: EXE, high)
	0x0000, 0x0033, 0x0061, 0x00A6, 0x00E0, 0x011E, 0x0167, 0x01B0,
	0x01FE, 0x023E, 0x026D, 0x02B1, 0x02E0, 0x0325, 0x0380, 0x03D1,
	0x0424, 0x0472, 0x04C2, 0x04FA, 0x0551, 0x0579, 0x05C1, 0x0605,
	0x061C, 0x0639, 0x068A, 0x06DE, 0x0726, 0x0751, 0x0791, 0x07D2,
	0x0817, 0x0818, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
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
