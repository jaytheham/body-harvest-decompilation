#include <ultra64.h>
#include "common.h"

// The America sign texts, one block per language: the text, then a table of u16
// offsets to the start of each message. The loader copies the chosen language's text and offsets to
// signStrings and signsDialogueOffsets (loader.c, "SignStrings").
// ';' ends a line; '@', '&', '%' and '^' are in-game markup.

#ifdef VERSION_EU
char americaSignTextEnglish[0xC00] = // new (src: EXE, high)
	"BASE STATION 508;Property of the US Government;Military Testing - Keep clear !"
	"Follow the pass ahead for;WAKON-TINKA RESERVATION;Narrow Paths - Caution Advised"
	"CHIEFTAN PAYOHTEH'S HUT;Those seeking guidance may;proceed unhindered."
	";EAST: CLAMPOTT'S LODGINGS"
	"KARL'S KUSTOM KARS;Cool Deals on Hot Rods !;FREE TEST DRIVE"
	"TEMPORARY SEWER ENTRANCE;We apologise for the smell."
	"SPRINGVILLE SOUTHWEST;POLICE DEPARTMENT"
	"SPRINGVILLE SOUTH CAR PORT;For Private Use Only !;Spaces free on both levels."
	"Access to storm drain;via sewer outlet."
	"Military Access Point;Have secondary access cards;ready for authorisation please."
	"This bypass will be completed;when enough funds are available.;Signed - The Workers"
	"WAKON-TINKA RIDGE AHEAD;No vehicles advised past here.;Proceed with extreme caution."
	"WAKON-TINKA RIDGE AHEAD;No vehicles advised past here.;Proceed with extreme caution."
	"Control Room Access;Please have primary access cards;ready for authorisation."
	"TURN NORTH FOR THE;CREEK OF THE RUNNING BUFFALO;SOUTH: SLOW BULL POINT"
	"Follow path ahead for;CREEK OF THE RUNNING BUFFALO;and SLOW BULL POINT."
	"Take East path for;Blackfoot Industrial Works;and Blackfoot Gulch."
	"DANGER !;Sheer drop below !"
	"Access to Industrial Site;via sewer outlet.;Take care near excavated areas."
	"Bridge closed for urgent repairs.;No responsibility accepted by;any of the workers for delays."
	"East path for Bates Motel.;'A Family Business'"
	"RED BLOCK;Automatic Gate ! Stay Clear !"
	"BLUE BLOCK;Scientific Research Station"
	"Military Complex Access;Secondary access cards may;be required for some areas."
	"GREEN BLOCK;Main Barracks 01-08;Lights out at 22.00."
	"WAKON-TINKA RESERVATION;'The Great Spirit is in all things.';'He is in the air we breathe.'"
	";HALSALL HEIGHTS"
	"HALSALL POLICE HEADQUARTERS;Construction completed;17 days ahead of schedule."
	"CAMPBELLFIELD DISTRICT CHURCH;Contributions to our collection;much appreciated."
	";23rd and Main Street"
	"Mountain path through to;PITTS INDUSTRIAL WORKS;Narrow Paths - Caution Advised"
	"You are now entering;BLACKFOOT GULCH.;Have a nice day !"
	".;";
u16 americaSignOffsetsEnglish[0x80] = { // new (src: EXE, high)
	0x0000, 0x004E, 0x009E, 0x00E4, 0x00FE, 0x0139, 0x016D, 0x0194,
	0x01E1, 0x0208, 0x0259, 0x02AC, 0x0300, 0x0354, 0x03A1, 0x03E7,
	0x042E, 0x0470, 0x048B, 0x04D6, 0x0534, 0x0562, 0x0589, 0x05AF,
	0x05FD, 0x0631, 0x068C, 0x069C, 0x06E9, 0x0738, 0x074D, 0x079B,
	0x07D2, 0x07D4, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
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
char americaSignTextEnglish[0xC00] = // new (src: EXE, high)
	"BASE STATION 508;Property of the US Government;Military Testing - Keep clear !"
	"Follow the pass ahead for;WAKON-TINKA RESERVATION;Narrow Paths - Caution Advised"
	"CHIEFTAN PAYOHTEH'S HUT;Those seeking guidance may;proceed unhindered."
	";EAST: CLAMPOTT'S LODGINGS"
	"KARL'S KUSTOM KARS;Cool Deals on Hot Rods !;FREE TEST DRIVE"
	"TEMPORARY SEWER ENTRANCE;We apologize for the smell."
	"SPRINGVILLE SOUTHWEST;POLICE DEPARTMENT"
	"SPRINGVILLE SOUTH CAR PORT;For Private Use Only !;Spaces free on both levels."
	"Access to storm drain;via sewer outlet."
	"Military Access Point;Have secondary access cards;ready for authorization please."
	"This bypass will be completed;when enough funds are available.;Signed - The Workers"
	"WAKON-TINKA RIDGE AHEAD;No vehicles advised past here.;Proceed with extreme caution."
	"WAKON-TINKA RIDGE AHEAD;No vehicles advised past here.;Proceed with extreme caution."
	"Control Room Access;Please have primary access cards;ready for authorization."
	"TURN NORTH FOR THE;CREEK OF THE RUNNING BUFFALO;SOUTH: SLOW BULL POINT"
	"Follow path ahead for;CREEK OF THE RUNNING BUFFALO;and SLOW BULL POINT."
	"Take East path for;Blackfoot Industrial Works;and Blackfoot Gulch."
	"DANGER !;Sheer drop below !"
	"Access to Industrial Site;via sewer outlet.;Take care near excavated areas."
	"Bridge closed for urgent repairs.;No responsibility accepted by;any of the workers for delays."
	"East path for Bates Motel.;'A Family Business'"
	"RED BLOCK;Automatic Gate ! Stay Clear !"
	"BLUE BLOCK;Scientific Research Station"
	"Military Complex Access;Secondary access cards may;be required for some areas."
	"GREEN BLOCK;Main Barracks 01-08;Lights out at 22.00."
	"WAKON-TINKA RESERVATION;'The Great Spirit is in all things.';'He is in the air we breathe.'"
	";HALSALL HEIGHTS"
	"HALSALL POLICE HEADQUARTERS;Construction completed;17 days ahead of schedule."
	"CAMPBELLFIELD DISTRICT CHURCH;Contributions to our collection;much appreciated."
	";23rd and Main Street"
	"Mountain path through to;PITTS INDUSTRIAL WORKS;Narrow Paths - Caution Advised"
	"You are now entering;BLACKFOOT GULCH.;Have a nice day !"
	".;";
u16 americaSignOffsetsEnglish[0x80] = { // new (src: EXE, high)
	0x0000, 0x004E, 0x009E, 0x00E4, 0x00FE, 0x0139, 0x016D, 0x0194,
	0x01E1, 0x0208, 0x0259, 0x02AC, 0x0300, 0x0354, 0x03A1, 0x03E7,
	0x042E, 0x0470, 0x048B, 0x04D6, 0x0534, 0x0562, 0x0589, 0x05AF,
	0x05FD, 0x0631, 0x068C, 0x069C, 0x06E9, 0x0738, 0x074D, 0x079B,
	0x07D2, 0x07D4, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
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

char americaSignTextFrench[0xC00] = // new (src: EXE, high)
	"BASE 508;Propri\351t\351 du Gouvernement US.;Danger: exercices militaires."
	"Cette route m\350ne \340 la RESERVE;de WAKON-TINKA. Passages;escarp\351s, restez vigilants."
	"TIPI DU CHEF PAYOTEH;Ceux qui cherchent leur voie;peuvent entrer sans crainte."
	";EST : PENSION CLAMPOTT"
	"KARL LE CARROSSIER COOL;Petit prix pour autos gonfl\351es!;ESSAYEZ-LES GRATUITEMENT!"
	"ENTREE TEMPORAIRE DES EGOUTS;Veuillez excuser la puanteur."
	"COMMISSARIAT DE POLICE DE;SPRINGVILLE SUD-OUEST"
	"PARKING DE SPRINGVILLE SUD;Parc de stationnement priv\351. ;Places libres aux 2 niveaux."
	"Acc\350s au centre de;drainage par les \351gouts."
	"Point de Contr\364le Militaire;Veuillez pr\351senter la carte;d'acc\350s de niveau DEUX."
	"Ce conduit sera achev\351 quand;les fonds seront d\351bloqu\351s.;Sign\351 : Les ouvriers."
	"CRETE DE WAKON-TINKA;V\351hicules interdits. Zone;dangereuse, restez prudents."
	"CRETE DE WAKON-TINKA;V\351hicules interdits. Secteur;dangereux, restez vigilants."
	"Salle de Contr\364le;Veuillez pr\351senter la carte;d'acc\350s de niveau UN."
	"PRENEZ AU NORD POUR LA CRIQUE;DU BUFFLE GALOPANT.;SUD : LE TAUREAU TRANQUILLE"
	"Cette route m\350ne \340 la crique;du Buffle Galopant et au;secteur du Taureau Tranquille."
	"Vers l'est : Usines Blackfoot;et canyon Blackfoot."
	"DANGER!;Falaises \340 pic!"
	"Zone industrielle accessible par;les \351gouts. Attention travaux!"
	"Pont ferm\351 pour r\351parations.;Le retard ne pourra en aucun;cas \352tre imput\351 aux ouvriers."
	"Motel Bates: 'Une Affaire de;Famille', suivre \340 l'Est."
	"SAS ROUGE;Attention! Porte automatique!"
	"SAS BLEU;Centre de Recherches Scientifiques."
	"La carte d'acc\350s de niveau;DEUX peut \352tre exig\351e pour;les zones militaires secr\350tes."
	"SAS VERT;Caserne principale 01-08;Extinction des feux \340 22h00."
	"RESERVE WAKON-TINKA;'Le Grand Esprit est partout,;en nous et autour de nous.'"
	";COLLINES DE HALSALL"
	"PREFECTURE DE HALSALL;Construction termin\351e avec;17 jours d'avance."
	"EGLISE DE CAMPBELLFIELD;Toute contribution \340 notre;oeuvre sera la bienvenue."
	";23\350me rue & Main Street"
	"ZONE INDUSTRIELLE PITTS:;Suivre la route de montagne.;Passages \351troits. Prudence."
	"Vous p\351n\351trez dans le;canyon de BLACKFOOT.;Bonne journ\351e!"
	".;";
u16 americaSignOffsetsFrench[0x80] = { // new (src: EXE, high)
	0x0000, 0x0044, 0x0096, 0x00E4, 0x00FB, 0x014C, 0x0186, 0x01B5,
	0x020A, 0x0235, 0x0284, 0x02D2, 0x031D, 0x036B, 0x03AE, 0x03FB,
	0x044F, 0x0481, 0x0498, 0x04D7, 0x052E, 0x0564, 0x058B, 0x05B7,
	0x060B, 0x0649, 0x0696, 0x06AA, 0x06ED, 0x0739, 0x0751, 0x07A2,
	0x07DB, 0x07DD, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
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

char americaSignTextGerman[0xC00] = // new (src: EXE, high)
	"BASIS 508;Eigentum der US-Regierung;Vorsicht - Testgel\344nde!"
	"Folgen Sie diesem Weg zum;WAKON-TINKA-RESERVAT;Vorsicht - sehr enger Weg"
	"H\304UPTLING PAYOHTEHS H\334TTE;Wer die Erleuchtung sucht,;darf ungehindert passieren."
	";OSTEN: CLAMPOTTS UNTERKUNFT"
	"KARLS KOOLE KARREN;Alles auf R\344dern!;GRATIS PROBEFAHRTEN"
	"TEMPOR. EINGANG;Wir bitten den Geruch;zu entschuldigen."
	"POLIZEIWACHE;S\334DWEST-SPRINGVILLE"
	"PARKPLATZ S\334D-SPRINGVILLE;Nur f\374r den privaten Gebrauch!;Freie Pl\344tze auf beiden Etagen."
	"Zugang zur Kanalisation;durch den Abwasserkanal."
	"Milit\344rischer Kontrollposten;Bitte halten Sie Ihren;Berechtigungsschein bereit."
	"Diese Umleitung wird fertiggestellt;wenn die n\366tigen Mittel bereitstehen.;Die Arbeiter"
	"WAKON-TINKA-KAMM VORAUS;Fahrzeuge hier abstellen.;Nur mit Vorsicht betreten."
	"WAKON-TINKA-KAMM VORAUS;Fahrzeuge hier abstellen.;Nur mit Vorsicht betreten."
	"Zugang Kontrollraum;Bitte halten Sie Ihren;Ausweis bereit."
	"IM NORDEN LIEGT DIE BUCHT;DES RENNENDEN STIERS;S\334DEN: PLATZ LANGSAMER STIER"
	"Folgen Sie dem Weg zur;BUCHT DES RENNENDEN STIERS;und dem PLATZ LANGSAMER STIER."
	"Im Osten liegen das;Blackfoot-Industriegebiet;und die Blackfoot-Schlucht."
	"VORSICHT!;Steiler Abhang!"
	"Zugang zum Industriegebiet;durch den Abwasserkanal.;Vorsicht an bestimmten Stellen."
	"Br\374cke wegen Sanierung;geschlossen. Die Arbeiter nehmen;sich keiner Beschwerde an."
	"Im Osten liegt Bates Motel.;'Ein netter Familienbetrieb'"
	"ROTER BLOCK;Automatisches Tor, Vorsicht!"
	"BLAUER BLOCK;Forschungsstation"
	"Zugang Milit\344rkomplex;Eventuell ben\366tigen Sie;einen Berechtigungsschein."
	"GR\334NER BLOCK;Haupttrakt 01-08;Zapfenstreich 22.00."
	"WAKON-TINKA-RESERVAT;'Der gute Geist wacht \374ber alles.';'Er ist die Luft, die wir atmen.'"
	";DIE H\326HEN VON HALSALL"
	"HALSALL-POLIZEIWACHE;Bau 17 Tage vor;Plan abgeschlossen."
	"CAMPBELLFIELD-KIRCHE;Spenden f\374r unsere Kollekte;sind willkommen."
	";23rd  Main Street"
	"Gebirgsstra\337e ins;PITTS-INDUSTRIEGEBIET;Schmale Stra\337e - Vorsicht!"
	"Sie betreten jetzt die;BLACKFOOT-SCHLUCHT.;Guten Aufenthalt!;";
u16 americaSignOffsetsGerman[0x80] = { // new (src: EXE, high)
	0x0000, 0x003B, 0x0083, 0x00D3, 0x00EF, 0x0127, 0x015E, 0x017E,
	0x01D6, 0x0206, 0x0255, 0x02AB, 0x02F7, 0x0343, 0x037D, 0x03C8,
	0x0418, 0x0461, 0x047A, 0x04CD, 0x051F, 0x0557, 0x057F, 0x059D,
	0x05E5, 0x0617, 0x0670, 0x0686, 0x06BE, 0x06FF, 0x0711, 0x0753,
	0x0790, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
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
