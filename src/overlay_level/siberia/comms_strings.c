#include <ultra64.h>
#include "common.h"

// The Siberia comms texts, one block per language: the text, then a table of u16
// offsets to the start of each message. The loader copies the chosen language's text and offsets to
// commsMessages and commsDialogueOffsets (loader.c, "comms_dialogue").
// ';' ends a line; '@', '&', '%' and '^' are in-game markup.

#ifdef VERSION_EU
char siberiaCommsTextEnglish[0x1800] = // new (src: EXE, high)
	"&;INFO TRANSMISSION !@I'm picking up weird;life signs around here.;Watch your step."
	"%;INFO TRANSMISSION !@This place is crawling;with zombies ! What;caused this?"
	"&;MESSAGE INTERCEPT !@Once more you come;too late, worm !@WOO WOO !;HA HA HA!"
	"&;WARNING !@I'm detecting a large;power build-up in;your area...@...and life signs from;a nearby building;in the nuclear base.@Check it out."
	"%;INFO TRANSMISSION !@That was close !;Wait... The Reactor's;still overloading.@Go back and see the;Engineer."
	"&;MESSAGE INTERCEPT !@MEDDLING MAGGOT !;You will not be so lucky;with the Processor !"
	"&;INFO TRANSMISSION !@You took too long !;The Reactor has;hit meltdown and...@...another Processor;has beamed down.;Destroy it !@...and free this area;from the bugs."
	"&;ATTENTION !@I am sending you a;Status Beacon.@Remain at your;current position."
	"&;MESSAGE INTERCEPT !@You think you can;defeat us so easily?@HA ! Deal with THIS !"
	"&;MISSION DIRECTIVE !@Records show a form;of Research Facility to;the South.@That might be a good;place to start..."
	"&;MISSION DIRECTIVE !@Too late ! The people;in Tibernaya have;been poisoned.@Destroy those aliens;then make your way to;the Processor.@Consult your map for;its location."
	"%;INFO TRANSMISSION !@Faint radio signals;are coming from;a nearby building.@Check it out. There;may be survivors;able to help us."
	"&;INFO TRANSMISSION !@Something strange is;going on here...;Keep on your toes."
	"&;ALERT !@Alpha Command is;under attack ! Shields;are at 60 percent...@...and falling. I suggest;you return to base.;Immediately."
	"%;INFO TRANSMISSION !@Scanners detect traces;of explosives in;this area.@Mmm. It looks like;the Processor is;submerged somewhere."
	"&;MESSAGE INTERCEPT !@Playing with fireworks...;You need adult;supervision !@Go back home. Your;precious humans are;in danger !"
	"&;ATTENTION !@I am sending you a;Status Beacon."
	"&;ATTENTION !@MALFUNCTION !@The Beacon will be;sent to the previous;Processor position."
	"&;MISSION DIRECTIVE !@Good work. The;Processor has;appeared to the East...@...of your position.;Check your map for;the exact location."
	"&;INFO TRANMISSION !@This iceberg is melting;but you still need some;big firepower to shift it."
	"%;INFO TRANSMISSION !@Well done. You saved all;the people. Now get;them to dry land."
	"%;MISSION DIRECTIVE !@The bugs are in control;now. Return to the base;and see if you can help."
	"%;INFO TRANSMISSION !@This is it ! This is where;the gas has been leaking.@Find the main building.;Question anyone inside."
	"%;INFO TRANMISSION !@Strange... The Processor;should be here.@Something must be;blocking its arrival."
	"&;WARNING !@All human life;extinguished.;No time to evacuate...@Circuits melting...;Auntie Em !;Auntie Em !"
	"^65Do you want to save;your progress ?"
	"unused"
	"unused"
	"unused"
	"unused"
	"unused"
	"unused"
	"unused"
	"unused"
	"unused"
	"&Try to find what is;causing these strange;life readings."
	"&The source of the;gas is a factory;in the North."
	"&Destroy the Processor;and proceed to;the next area."
	"&Reading high neutron;emissions here.;Investigate."
	"&Destroy the Processor;and proceed to;the next area."
	"&Locate and destroy;the hidden Processor."
	"&Head into the next;area and continue;the mission."
	"&The army base here;should hold useful;equipment."
	"&Destroy the Alien;Communications Centre;in the city of Vadensk."
	"&;Destroy the Processor."
	"&Danger ! Danger !;Alpha Command is;under attack !"
	"&Destroy the Shield;Generator and free;this area."
	".;";
u16 siberiaCommsOffsetsEnglish[0x80] = { // new (src: EXE, high)
	0x0000, 0x0053, 0x00A0, 0x00ED, 0x0179, 0x01E6, 0x023B, 0x02E0,
	0x0330, 0x0382, 0x03F5, 0x049E, 0x0520, 0x056E, 0x05EF, 0x0670,
	0x06EF, 0x071E, 0x0775, 0x07FB, 0x085A, 0x08AE, 0x090C, 0x0986,
	0x09EB, 0x0A56, 0x0A7C, 0x0A82, 0x0A88, 0x0A8E, 0x0A94, 0x0A9A,
	0x0AA0, 0x0AA6, 0x0AAC, 0x0AB2, 0x0AEB, 0x0B1C, 0x0B50, 0x0B82,
	0x0BB6, 0x0BDF, 0x0C11, 0x0C42, 0x0C82, 0x0C9A, 0x0CCC, 0x0CFD,
	0x0CFF, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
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
char siberiaCommsTextEnglish[0x1800] = // new (src: EXE, high)
	"&;INFO TRANSMISSION !@I'm picking up weird;life signs around here.;Watch your step."
	"%;INFO TRANSMISSION !@This place is crawling;with zombies ! What;caused this?"
	"&;MESSAGE INTERCEPT !@Once more you come;too late, worm !@WOO WOO !;HA HA HA!"
	"&;WARNING !@I'm detecting a large;power build-up in;your area...@...and life signs from;a nearby building;in the nuclear base.@Check it out."
	"%;INFO TRANSMISSION !@That was close !;Wait... The Reactor's;still overloading.@Go back and see the;Engineer."
	"&;MESSAGE INTERCEPT !@MEDDLING MAGGOT !;You will not be so lucky;with the Processor !"
	"&;INFO TRANSMISSION !@You took too long !;The Reactor has;hit meltdown and...@...another Processor;has beamed down.;Destroy it !@...and free this area;from the bugs."
	"&;ATTENTION !@I am sending you a;Status Beacon.@Remain at your;current position."
	"&;MESSAGE INTERCEPT !@You think you can;defeat us so easily?@HA ! Deal with THIS !"
	"&;MISSION DIRECTIVE !@Records show a form;of Research Facility to;the South.@That might be a good;place to start..."
	"&;MISSION DIRECTIVE !@Too late ! The people;in Tibernaya have;been poisoned.@Destroy those aliens;then make your way to;the Processor.@Consult your map for;its location."
	"%;INFO TRANSMISSION !@Faint radio signals;are coming from;a nearby building.@Check it out. There;may be survivors;able to help us."
	"&;INFO TRANSMISSION !@Something strange is;going on here...;Keep on your toes."
	"&;ALERT !@Alpha Command is;under attack ! Shields;are at 60 percent...@...and falling. I suggest;you return to base.;Immediately."
	"%;INFO TRANSMISSION !@Scanners detect traces;of explosives in;this area.@Mmm. It looks like;the Processor is;submerged somewhere."
	"&;MESSAGE INTERCEPT !@Playing with fireworks...;You need adult;supervision !@Go back home. Your;precious humans are;in danger !"
	"&;ATTENTION !@I am sending you a;Status Beacon."
	"&;ATTENTION !@MALFUNCTION !@The Beacon will be;sent to the previous;Processor position."
	"&;MISSION DIRECTIVE !@Good work. The;Processor has;appeared to the East...@...of your position.;Check your map for;the exact location."
	"&;INFO TRANMISSION !@This iceberg is melting;but you still need some;big firepower to shift it."
	"%;INFO TRANSMISSION !@Well done. You saved all;the people. Now get;them to dry land."
	"%;MISSION DIRECTIVE !@The bugs are in control;now. Return to the base;and see if you can help."
	"%;INFO TRANSMISSION !@This is it ! This is where;the gas has been leaking.@Find the main building.;Question anyone inside."
	"%;INFO TRANMISSION !@Strange... The Processor;should be here.@Something must be;blocking its arrival."
	"&;WARNING !@All human life;extinguished.;No time to evacuate...@Circuits melting...;Auntie Em !;Auntie Em !"
	"^65Do you want to save;your progress ?"
	"unused"
	"unused"
	"unused"
	"unused"
	"unused"
	"unused"
	"unused"
	"unused"
	"unused"
	"&Try to find what is;causing these strange;life readings."
	"&The source of the;gas is a factory;in the North."
	"&Destroy the Processor;and proceed to;the next area."
	"&Reading high neutron;emissions here.;Investigate."
	"&Destroy the Processor;and proceed to;the next area."
	"&Locate and destroy;the hidden Processor."
	"&Head into the next;area and continue;the mission."
	"&The army base here;should hold useful;equipment."
	"&Destroy the Alien;Communications Center;in the city of Vadensk."
	"&;Destroy the Processor."
	"&Danger ! Danger !;Alpha Command is;under attack !"
	"&Destroy the Shield;Generator and free;this area."
	".;";
u16 siberiaCommsOffsetsEnglish[0x80] = { // new (src: EXE, high)
	0x0000, 0x0053, 0x00A0, 0x00ED, 0x0179, 0x01E6, 0x023B, 0x02E0,
	0x0330, 0x0382, 0x03F5, 0x049E, 0x0520, 0x056E, 0x05EF, 0x0670,
	0x06EF, 0x071E, 0x0775, 0x07FB, 0x085A, 0x08AE, 0x090C, 0x0986,
	0x09EB, 0x0A56, 0x0A7C, 0x0A82, 0x0A88, 0x0A8E, 0x0A94, 0x0A9A,
	0x0AA0, 0x0AA6, 0x0AAC, 0x0AB2, 0x0AEB, 0x0B1C, 0x0B50, 0x0B82,
	0x0BB6, 0x0BDF, 0x0C11, 0x0C42, 0x0C82, 0x0C9A, 0x0CCC, 0x0CFD,
	0x0CFF, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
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

char siberiaCommsTextFrench[0x1800] = // new (src: EXE, high)
	"&;TRANSMISSION D'INFOS@Je per\347ois d'\351tranges;signes de vie... Fais;attention."
	"%;TRANSMISSION D'INFOS@Ce secteur est rempli;de zombies! Pourquoi?"
	"&;MESSAGE PIRATE@Une fois de plus,;tu arrives trop;tard...@Pauvre minable!"
	"&;DANGER@Je capte une forte;accumulation;\351nerg\351tique et@une forme de vie;dans la centrale;nucl\351aire pr\350s de toi.@Va voir ce que c'est."
	"%;TRANSMISSION D'INFOS@On l'a \351chapp\351 belle.;Attends, le r\351acteur;surchauffe toujours!@Retourne sur place et;parle \340 l'ing\351nieur."
	"&;MESSAGE PIRATE@Larve r\351pugnante!;Le Processeur va se;charger de toi..."
	"&;TRANSMISSION D'INFOS@Tu es trop lent.;Le r\351acteur a ;surchauff\351 et un@autre Processeur est;apparu. Elimine-le;pour lib\351rer ce@secteur et d\351truire;les extra-terrestres."
	"&;ATTENTION@J'envoie une balise;de situation.@Restez en position."
	"&;MESSAGE PIRATE@Tu crois pouvoir nous;battre si facilement?@Tiens prends \347a!"
	"&;BRIEFING DE MISSION@Il existe un centre de;recherches au sud.@C'est peut-\352tre un;bon point de d\351part."
	"&;BRIEFING DE MISSION@Trop tard! Les;habitants de Tibernaya;sont empoisonn\351s.@Elimine ces extra-;terrestres et rejoins;le Processeur.@Cherche son emplacement;sur la carte."
	"%;TRANSMISSION D'INFOS@Je per\347ois un faible;message radio provenant;d'un de ces immeubles.@Va voir ce que c'est.;Il y a peut-\352tre des;survivants pour t'aider."
	"&;TRANSMISSION D'INFOS@Il se passe quelque;chose d'\351trange ici.;Sois vigilant."
	"&;ALERTE@Le centre Alpha est;attaqu\351. Les boucliers;ne sont plus qu'\340 60%!@Et \347a continue de;baisser! Aide demand\351;d'urgence!"
	"%;TRANSMISSION D'INFOS@Les scanners d\351tectent;la pr\351sence de bombes;dans cette zone.@A mon avis, le;Processeur est sous;l'eau, quelque part."
	"&;MESSAGE PIRATE@Il faut faire attention;lorsque l'on joue avec;des p\351tards...@Retourne \340 la base.;Tes humains ch\351ris;sont en danger..."
	"&;ATTENTION@J'envoie une balise;de situation."
	"&;ATTENTION !@DEFAILLANCE!@La balise va \352tre;envoy\351e pr\350s du;Processeur pr\351c\351dent."
	"&;BRIEFING DE MISSION@Joli travail. Le ;Processeur a atterri;\340 l'Est de ta position.@Inspecte ta carte;pour trouver;l'endroit exact."
	"&;TRANSMISSION D'INFOS@L'iceberg fond, mais il;faut des explosifs pour;terminer le travail."
	"%;TRANSMISSION D'INFOS@Bravo! Tu as sauv\351 de;nombreuses vies.;Maintenant, reviens."
	"%;BRIEFING DE MISSION@Les insectes ont le;dessus maintenant...;Reviens \340 la base."
	"%;TRANSMISSION D'INFOS@L\340! C'est d'ici que;vient la fuite de gaz.@Trouve le b\342timent;central et un ouvrier."
	"%;TRANSMISSION D'INFOS@Bizarre... Le Processeur;devrait \352tre ici.@Quelque chose doit;retarder son arriv\351e."
	"&;DANGER@Toute forme de vie;a disparu. Trop;tard pour \351vacuer.@Circuits en feu...;Je meurs!;Nous mourons!"
	"^65Enregistrer votre;progression?"
	"unused"
	"unused"
	"unused"
	"unused"
	"unused"
	"unused"
	"unused"
	"unused"
	"unused"
	"&Essayez de trouver la;source des \351tranges;signes de vie capt\351s."
	"&Le gaz provient de;l'usine situ\351e dans;le nord."
	"&D\351truisez le Processeur;pour passer \340 l'\351tape;suivante."
	"&Forte \351mission de;neutrons dans ce;secteur. A \351tudier."
	"&Eliminez le Processeur;pour rejoindre le;secteur suivant."
	"&Trouvez et ex\351cutez;le Processeur cach\351."
	"&Rejoignez le secteur;suivant pour poursuivre;la mission."
	"&La base militaire;contient s\373rement;du mat\351riel utile."
	"&D\351truisez le centre de;communications extra-;terrestre de Vadensk."
	"&;D\351truisez le Processeur."
	"&Alerte! Danger!;Le centre de commande;Alpha est attaqu\351!"
	"&Eliminez le bouclier;\351nerg\351tique et lib\351rez;ce secteur."
	".";
u16 siberiaCommsOffsetsFrench[0x80] = { // new (src: EXE, high)
	0x0000, 0x004D, 0x008F, 0x00D9, 0x015F, 0x01E0, 0x0228, 0x02D1,
	0x0312, 0x035F, 0x03C6, 0x0471, 0x050F, 0x055D, 0x05DA, 0x0666,
	0x06ED, 0x071A, 0x076C, 0x07F0, 0x084B, 0x089D, 0x08EE, 0x0959,
	0x09C3, 0x0A2C, 0x0A4D, 0x0A53, 0x0A59, 0x0A5F, 0x0A65, 0x0A6B,
	0x0A71, 0x0A77, 0x0A7D, 0x0A83, 0x0AC3, 0x0AF3, 0x0B2B, 0x0B62,
	0x0B9C, 0x0BC5, 0x0BFE, 0x0C35, 0x0C78, 0x0C92, 0x0CCB, 0x0D03,
	0x0D04, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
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

char siberiaCommsTextGerman[0x1800] = // new (src: EXE, high)
	"&;INFORMATION!@Ich empfange seltsame;Lebenszeichen von hier.;Pa\337 blo\337 auf."
	"%;INFORMATION!@Hier sind \374berall;Zombies! Was;soll das?"
	"&;ABGEFANGENE NACHRICHT!@Du kommst wieder;einmal zu sp\344t!@TUT, TUT!;HA, HA, HA!"
	"&;WARNUNG !@Ich empfange;gro\337e Energiewellen;in Deiner Gegend ...@... und Lebenszeichen;von dem Geb\344ude;im Kernkraftwerk.@Untersuch das."
	"%;INFORMATION!@Das war knapp!;Warte ... Der Reaktor;ist noch kritisch.@Such den;Techniker auf."
	"&;ABGEFANGENE NACHRICHT!@L\304STIGE SCHMEISSFLIEGE!;Du wirst kein Gl\374ck mit;dem Prozessor haben!"
	"&;INFORMATION!@Du hast zu lange;gebraucht!;Der Reaktor ist ...@geschmolzen und;noch ein anderer;Prozessor tauchte auf.@Zerst\366r ihn!;Und rette uns vor;den Viechern."
	"&;ACHTUNG!@Ich sende Dir eine;Statusboje.@Bleib an Deiner;jetzigen Position."
	"&;ABGEFANGENE NACHRICHT!@Du glaubst, uns so;leicht zu besiegen?@HA ! Dann nimm DIES!"
	"&;EINSATZZIEL!@Meine Daten registrieren;eine Art;Forschungsstation ...@... im S\374den.;Das sollte doch ein;Anfang sein ..."
	"&;EINSATZZIEL!@Zu sp\344t! Die Einwohner;von Tibernaya wurden;vergiftet.@Zerst\366r die Aliens und;begib Dich dann zum;Prozessor.@Wirf dazu einen Blick;auf Deine Karte!"
	"%;INFORMATION!@Schwache Funkwellen;kommen aus einem;nahegelegenen Geb\344ude.@Untersuch das. Vielleicht;gibt es dort noch;hilfreiche \334berlebende."
	"&;INFORMATION!@Hier geht irgendwas;Seltsames ab ... Mach;Dich auf die Socken."
	"&;WARNUNG!@Alpha-Command;wird angegriffen! Schilde;bei 60 Prozent und ...@... sinkend. Du;solltest schnell;hierher kommen."
	"%;INFORMATION!@Die Scanner orten;hier Spuren von;Sprengstoff.@Mhm. Sieht so aus,;als sei der Prozessor;irgendwie versteckt."
	"&;ABGEFANGENE NACHRICHT!@Spiele mit dem Feuer ...;Nicht f\374r Kinder;unter 18 Jahren!@Geh zur\374ck zur Basis.;Deine wertvollen;Menschen sind in Gefahr!"
	"&;ACHTUNG!@Ich sende Dir eine;Statusboje."
	"&;ACHTUNG!@FEHLFUNKTION!@Die Boje wird an die;Position des letzten;Prozessors geschickt."
	"&;EINSATZZIEL !@Gute Arbeit. Der;Prozessor ist \366stlich;von Deiner ...@... Position aufgetaucht.;Sieh mal auf Deine Karte,;dann findest Du ihn."
	"%;INFORMATION!@Der Eisberg schmilzt,;aber Du brauchst noch;mehr Feuerkraft."
	"%;INFORMATION!@Sehr gut. Du hast alle;Menschen gerettet.;Bring sie jetzt an Land."
	"%;EINSATZZIEL !@Die Viecher sind unter;Kontrolle. Komm zur;Basis und hilf uns."
	"%;INFORMATION!@Das ist es! Da kommt;das Gas-Leck her.@Suche das Hauptgeb\344ude.;Frag drinnen jemanden."
	"%;INFORMATION!@Seltsam ... Der;Prozessor sollte;hier sein.@Irgendwas mu\337 seine;Ankunft blockieren."
	"&;WARNUNG !@Alle Menschen;ausgel\366scht. Keine;Zeit zur Evakuierung ...@Stromkreise defekt ...;Tante Em !;Tante Em !"
	"^65M\366chtest Du das;Spiel speichern?"
	"unused"
	"unused"
	"unused"
	"unused"
	"unused"
	"unused"
	"unused"
	"unused"
	"unused"
	"&Find mal 'raus, was f\374r;diese komischen Lebens-;zeichen ist."
	"&Der Ursprung dieses;Gases liegt in einer;Fabrik im Norden."
	"&Zerst\366re Prozessor;zum Befreien;dieser Region."
	"&Empfange hohe;Neutronen-Emissionen.;Untersuche das!"
	"&Zerst\366re Prozessor;zum Befreien;dieser Region."
	"&Finde und zerst\366re den;versteckten Prozessor."
	"&Gehe zum n\344chsten;Gebiet, um den;Einsatz fortzusetzen."
	"&Die Armeebasis hier;sollte n\374tzliche;Informationen liefern."
	"&Zerst\366r Alien-;Kommunikationszentrum;in der Stadt Vadensk."
	"&;Zerst\366r den Prozessor."
	"&Gefahr! Gefahr!;Alpha-Command;wird angegriffen!"
	"&Zerst\366re Barrikaden-;Generator zum Befreien;dieser Region."
	".";
u16 siberiaCommsOffsetsGerman[0x80] = { // new (src: EXE, high)
	0x0000, 0x004A, 0x0081, 0x00D0, 0x0158, 0x01B6, 0x0213, 0x02B6,
	0x0302, 0x0356, 0x03CE, 0x0470, 0x04FE, 0x054B, 0x05C5, 0x0640,
	0x06D3, 0x06FC, 0x0754, 0x07E2, 0x082D, 0x087E, 0x08CC, 0x0930,
	0x0992, 0x0A04, 0x0A27, 0x0A2D, 0x0A33, 0x0A39, 0x0A3F, 0x0A45,
	0x0A4B, 0x0A51, 0x0A57, 0x0A5D, 0x0A9A, 0x0AD5, 0x0B04, 0x0B38,
	0x0B67, 0x0B95, 0x0BCC, 0x0C08, 0x0C43, 0x0C5B, 0x0C8B, 0x0CC6,
	0x0CC7, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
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
