#include <ultra64.h>
#include "common.h"

// The Java comms texts, one block per language: the text, then a table of u16
// offsets to the start of each message. The loader copies the chosen language's text and offsets to
// commsMessages and commsDialogueOffsets (loader.c, "comms_dialogue").
// ';' ends a line; '@', '&', '%' and '^' are in-game markup.

#ifdef VERSION_EU
char javaCommsTextEnglish[0x1800] = // new (src: EXE, high)
	"&This is Java, 1941.;The bugs have already;set up a Shield Generator.@It won't be too long;before they drop by;for a visit..."
	"%Nice shooting !;Check the houses for;survivors.@I detect an Airboat;due North of;your location.@It may help;you get to;the Processor."
	"%Are you going to;hang around there;all day ?@Find a way to get;to the Processor.;And hurry !"
	"&Something nearby is;causing a severe;power drain.@Until you can stop;what's causing it,;that Cable Car...@...isn't going;to be moving;anywhere."
	"&Good work !;Power is restored;to the Cable Car.@That jelly must have;been draining the;Generator's electricity."
	"&Check out the;Temple on the hill;to the East.@Let's just hope the;natives around here;are all friendly..."
	"%Better check for any;survivors in the;buildings...@...then try to find;a way up to;the Temple.@Knowledge of;local customs could;prove useful."
	"&;Good work !@Remain in your present;location. I'm sending;you a Status Beacon."
	"%No time to dawdle !;Find a way inside the;Military Base...@...and get hold;of some heavy;firepower."
	"%The bugs have;caused a nearby;volcano to erupt.@The remaining;villagers are in;BIG trouble.@Check the houses;for more information.;Move it !"
	"%Use the Airboat to get;to the Old Freighter;and save those people.@And unless you like it;hot, find a safe path;across the lava."
	"&Be REAL careful here.;These guys are a;tad trigger happy.@Access is restricted;to Military traffic. You;might have to sneak in..."
	"%I hope you aren't being;distracted by the;local scenery...@Hey ! We have a job to;do here. Go check out;the Generator..."
	"%Try throwing Grenades;into the eye sockets.;That might clear it."
	"%Unused"
	"&That Old Freighter;wasn't built to;work near lava.@Get it to East Rua-Rua;before it blows and;kills everyone inside !"
	"%Sensors detect a;Motor Torpedo Boat;near you.@It might be useful;for destroying;the Processor."
	"&There's another;harvesting wave to;the North.@The Bugs are taking it;personally this time.;MOVE OUT !"
	"&;Who IS that guy ?@You'd better find a;way through that;barrier...@...or the guys at;Blackness Harbour are;going to be BUG FOOD !"
	"&Beware ! I'm detecting;severe weather to the;South of here.@Looks like all;the Elements are;against us now !"
	"&Almost done.;Take out the;Shield Generator...@...and then;we're OUT;of here !"
	"^65Do you want to save;your progress?"
	"&Unused 12"
	"&Unused 13"
	"&You've gone;and blown it;Flyboy !@Thanks to you,;too many people;have died !@The Bugs have WON !;And we're toast.;TOAST !@THE BUGS;HAVE;WON !"
	"&Well, if it isn't;our old friend;from Greece...@Come back;to play with;us again ?@You won't find;us so unprepared;this time...@ATTACK !"
	"&You are a fool;to think you;can defeat us.@Join us and I will;give you power;beyond measure.@Oppose us and;we will destroy;your world !"
	"&The men in;Blackness Harbour;are MINE !@Your puny weapons;cannot breach;this barrier.@All that effort.;All for NOTHING.;HAH HAH HAH !"
	"%Looks like the;Bugs are taking;us seriously !@There's an;Aircraft Factory;in this base...@Try to find the key.;Someone near here;must have it."
	"&Unused 18"
	"&Unused 19"
	"&Unused 20"
	"&Unused 21"
	"&Unused 22"
	"&Unused 23"
	"&Look for a way;to get on to the;Northern island."
	"&Investigate;this area;to find help."
	"&Destroy the Processor;and proceed through;the Shield Portal."
	"&Find a way;into the;Military Base."
	"&Find a way to;destroy the;Alien Warriors."
	"&Find a way to;clear the;tunnel entrance."
	"&Destroy the Processor;and proceed through;the Shield Portal."
	"&Explore this area.;Help the;village people."
	"&Evacuate the;people to the;Harbour here."
	"&You have to find;a way around;Mount Rua-Rua."
	"&Destroy the Processor;and proceed through;the Shield Portal."
	"&Find a way;into;Blackness Harbour."
	"&The Elemental;Temples may;hold some answers."
	"&Destroy the Processor;and proceed through;the Shield Portal."
	"&Destroy the Shield;Generator and free;this area."
	".;";
u16 javaCommsOffsetsEnglish[0x80] = { // new (src: EXE, high)
	0x0000, 0x007D, 0x0103, 0x0160, 0x01F0, 0x0260, 0x02CA, 0x0358,
	0x03A7, 0x040B, 0x0498, 0x0519, 0x059B, 0x0614, 0x0655, 0x065C,
	0x06D2, 0x0731, 0x0797, 0x0819, 0x0886, 0x08D4, 0x08F9, 0x0903,
	0x090D, 0x099B, 0x0A23, 0x0AAB, 0x0B31, 0x0BC0, 0x0BCA, 0x0BD4,
	0x0BDE, 0x0BE8, 0x0BF2, 0x0BFC, 0x0C2D, 0x0C51, 0x0C8E, 0x0CB1,
	0x0CDB, 0x0D04, 0x0D41, 0x0D6D, 0x0D96, 0x0DC3, 0x0E00, 0x0E23,
	0x0E50, 0x0E8D, 0x0EBE, 0x0EC0, 0x0000, 0x0000, 0x0000, 0x0000,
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
char javaCommsTextEnglish[0x1800] = // new (src: EXE, high)
	"&This is Java, 1941.;The bugs have already;set up a Shield Generator.@It won't be too long;before they drop by;for a visit..."
	"%Nice shooting !;Check the houses for;survivors.@I detect an Airboat;due North of;your location.@It may help;you get to;the Processor."
	"%Are you going to;hang around there;all day ?@Find a way to get;to the Processor.;And hurry !"
	"&Something nearby is;causing a severe;power drain.@Until you can stop;what's causing it,;that Cable Car...@...isn't going;to be moving;anywhere."
	"&Good work !;Power is restored;to the Cable Car.@That jelly must have;been draining the;Generator's electricity."
	"&Check out the;Temple on the hill;to the East.@Let's just hope the;natives around here;are all friendly..."
	"%Better check for any;survivors in the;buildings...@...then try to find;a way up to;the Temple.@Knowledge of;local customs could;prove useful."
	"&;Good work !@Remain in your present;location. I'm sending;you a Status Beacon."
	"%No time to dawdle !;Find a way inside the;Military Base...@...and get hold;of some heavy;firepower."
	"%The bugs have;caused a nearby;volcano to erupt.@The remaining;villagers are in;BIG trouble.@Check the houses;for more information.;Move it !"
	"%Use the Airboat to get;to the Old Freighter;and save those people.@And unless you like it;hot, find a safe path;across the lava."
	"&Be REAL careful here.;These guys are a;tad trigger happy.@Access is restricted;to Military traffic. You;might have to sneak in..."
	"%I hope you aren't being;distracted by the;local scenery...@Hey ! We have a job to;do here. Go check out;the Generator..."
	"%Try throwing Grenades;into the eye sockets.;That might clear it."
	"%Unused"
	"&That Old Freighter;wasn't built to;work near lava.@Get it to East Rua-Rua;before it blows and;kills everyone inside !"
	"%Sensors detect a;Motor Torpedo Boat;near you.@It might be useful;for destroying;the Processor."
	"&There's another;harvesting wave to;the North.@The Bugs are taking it;personally this time.;MOVE OUT !"
	"&;Who IS that guy ?@You'd better find a;way through that;barrier...@...or the guys at;Blackness Harbor are;going to be BUG FOOD !"
	"&Beware ! I'm detecting;severe weather to the;South of here.@Looks like all;the Elements are;against us now !"
	"&Almost done.;Take out the;Shield Generator...@...and then;we're OUT;of here !"
	"^65Do you want to save;your progress?"
	"&Unused 12"
	"&Unused 13"
	"&You've gone;and blown it;Flyboy !@Thanks to you,;too many people;have died !@The Bugs have WON !;And we're toast.;TOAST !@THE BUGS;HAVE;WON !"
	"&Well, if it isn't;our old friend;from Greece...@Come back;to play with;us again ?@You won't find;us so unprepared;this time...@ATTACK !"
	"&You are a fool;to think you;can defeat us.@Join us and I will;give you power;beyond measure.@Oppose us and;we will destroy;your world !"
	"&The men in;Blackness Harbor;are MINE !@Your puny weapons;cannot breach;this barrier.@All that effort.;All for NOTHING.;HAH HAH HAH !"
	"%Looks like the;Bugs are taking;us seriously !@There's an;Aircraft Factory;in this base...@Try to find the key.;Someone near here;must have it."
	"&Unused 18"
	"&Unused 19"
	"&Unused 20"
	"&Unused 21"
	"&Unused 22"
	"&Unused 23"
	"&Look for a way;to get on to the;Northern island."
	"&Investigate;this area;to find help."
	"&Destroy the Processor;and proceed through;the Shield Portal."
	"&Find a way;into the;Military Base."
	"&Find a way to;destroy the;Alien Warriors."
	"&Find a way to;clear the;tunnel entrance."
	"&Destroy the Processor;and proceed through;the Shield Portal."
	"&Explore this area.;Help the;village people."
	"&Evacuate the;people to the;Harbor here."
	"&You have to find;a way around;Mount Rua-Rua."
	"&Destroy the Processor;and proceed through;the Shield Portal."
	"&Find a way;into;Blackness Harbor."
	"&The Elemental;Temples may;hold some answers."
	"&Destroy the Processor;and proceed through;the Shield Portal."
	"&Destroy the Shield;Generator and free;this area."
	".;";
u16 javaCommsOffsetsEnglish[0x80] = { // new (src: EXE, high)
	0x0000, 0x007D, 0x0103, 0x0160, 0x01F0, 0x0260, 0x02CA, 0x0358,
	0x03A7, 0x040B, 0x0498, 0x0519, 0x059B, 0x0614, 0x0655, 0x065C,
	0x06D2, 0x0731, 0x0797, 0x0818, 0x0885, 0x08D3, 0x08F8, 0x0902,
	0x090C, 0x099A, 0x0A22, 0x0AAA, 0x0B2F, 0x0BBE, 0x0BC8, 0x0BD2,
	0x0BDC, 0x0BE6, 0x0BF0, 0x0BFA, 0x0C2B, 0x0C4F, 0x0C8C, 0x0CAF,
	0x0CD9, 0x0D02, 0x0D3F, 0x0D6B, 0x0D93, 0x0DC0, 0x0DFD, 0x0E1F,
	0x0E4C, 0x0E89, 0x0EBA, 0x0EBC, 0x0000, 0x0000, 0x0000, 0x0000,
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

char javaCommsTextFrench[0x1800] = // new (src: EXE, high)
	"&Nous sommes \340 Java en;1941. Les insectes ont;d\351j\340 install\351 un@bouclier \351nerg\351tique.;Ils ne vont pas tarder;\340 arriver...;"
	"%Joli tir! Inspecte;les maisons pour voir;s'il y a des survivants.@Je capte la pr\351sence;d'un bateau au Nord;de ta position.@Il pourrait t'aider;\340 d\351truire le;Processeur."
	"%Tu comptes faire le;touriste toute la;journ\351e?@Trouve un moyen ;d'\351liminer le;Processeur. Vite!"
	"&Trouve la raison;de cette soudaine;baisse d'\351nergie.@Impossible de partir;d'ici, tant que tu n'as;pas d\351couvert pourquoi@le transporteur ne;fonctionne plus."
	"&Bravo! Le courant;passe de nouveau et;le transporteur@fonctionne. Cet \352tre;translucide devait ;avaler toute l'\351nergie."
	"&Va voir le temple;sur la colline, \340;l'Est.@Les villageois te;feront peut-\352tre;bon accueil..."
	"%Regarde si tu trouves;des survivants dans;les b\342timents.@Cherche ensuite la;route qui m\350ne au;temple. Une bonne@connaissance des;coutumes locales;devrait t'\352tre utile."
	"&;Joli travail!@Ne bouge pas, je;t'envoie une balise;de situation."
	"%Inutile de tra\356ner!;Acc\350de au campement;militaire, tout proche.@Et trouve des armes de;gros calibre."
	"%Les aliens ont;provoqu\351 l'irruption;d'un ancien volcan.@Les habitants vont;avoir de s\351rieux;ennuis!@Trouve des informations;dans les maisons. Vite,;d\351p\352che-toi!"
	"%Sers-toi de l'hydravion;pour rejoindre le vieux;cargo et sauver ces gens.@Tu dois aussi penser \340;trouver ta route au;milieu de la lave."
	"&Attention, maintenant.;Ces types sont des;malades de la g\342chette.@L'acc\350s est r\351serv\351 au;personnel militaire. ;Avance discr\350tement."
	"%J'esp\350re que le;'paysage' ne te;monte pas \340 la t\352te@car on a du boulot!;Va inspecter le;g\351n\351rateur d'\351nergie."
	"%Essaie de balancer des;grenades dans l'orbite;pour d\351gager l'espace."
	"%Unused"
	"&Ce vieux cargo n'est;pas con\347u pour supporter;la chaleur de la lave.@Apporte-le \340 l'Est de;Rua-Rua, avant qu'il;n'explose!"
	"%Les capteurs indiquent;la pr\351sence d'un bateau;Torpedo pr\350s d'ici.@Il t'aidera \340;\351liminer le;Processeur."
	"&Une nouvelle Moisson a;lieu au nord. Cette fois;les insectes s'en @chargent personnellement.;Tu ferais bien de te;d\351p\352cher."
	"&;C'est qui celui-l\340?@Elimine vite cet;obstacle, si tu ne;veux pas que les@villageois de port;T\351n\351breux soient ;d\351vor\351s par les aliens."
	"&Attention! Je d\351tecte;une temp\352te dans le;sud de la r\351gion.@D\351cid\351ment, tout est;contre nous..."
	"&C'est presque fini.;Elimine le bouclier;\351nerg\351tique et@on fiche le camp;de cet endroit;maudit."
	"^65Enregistrer votre;progression?"
	"&Unused 12"
	"&Unused 13"
	"&Mon Dieu!;Tant de morts;par ta faute!@Et pour nous, c'est;termin\351 aussi!@Les insectes;triomphent..."
	"&Mais c'est notre vieil;ami de Gr\350ce. Tu;t'ennuyais de nous?@Nous sommes mieux;organis\351s cette;fois.@A l'attaque!"
	"&C'est stupide de croire;que tu peux nous battre.@Rejoins-nous et je te;donnerai des pouvoirs;inimaginables.@Affronte-nous et;ton monde finira;en poussi\350re."
	"&Les humains de port;T\351n\351breux sont \340;MOI!@Tes armes pitoyables;ne peuvent rien contre;cette barri\350re.@Tous tes efforts sont;vains... AH AH AH!"
	"%Ces bestioles ont eu;leur compte. Elles;ont fini de rire...@Il y a une usine;d'avions sur cette;base.@Essaie de trouver;la personne qui;poss\350de la clef."
	"&Unused 18"
	"&Unused 19"
	"&Unused 20"
	"&Unused 21"
	"&Unused 22"
	"&Unused 23"
	"&Cherchez le moyen de;rejoindre l'\356le;du nord."
	"&Fouillez le secteur;pour trouver de l'aide."
	"&Eliminez le Processeur;et passez le portail;\351nerg\351tique."
	"&P\351n\351trez dans la;base militaire."
	"&Trouvez comment tuer;les extra-terrestres."
	"&D\351gagez l'entr\351e du;tunnel."
	"&Eliminez le Processeur;et acc\351dez au portail;\351nerg\351tique."
	"&>>>Robot to Adam: (Objective message), Instructive tone.<<<;Explorez cette zone et;aidez les villageois."
	"&Evacuez les habitants;vers le port."
	"&Contournez le;mont Rua-Rua."
	"&Eliminez le Processeur;et acc\351dez au portail;\351nerg\351tique."
	"&Acc\351dez \340 Port;T\351n\351breux."
	"&Les temples El\351mentaires;contiennent la r\351ponse."
	"&An\351antissez le Processeur;et p\351n\351trez dans le;portail \351nerg\351tique."
	"&D\351truisez le bouclier;\351nerg\351tique et lib\351rez;ce secteur."
	".";
u16 javaCommsOffsetsFrench[0x80] = { // new (src: EXE, high)
	0x0000, 0x0079, 0x0122, 0x0182, 0x021F, 0x0296, 0x02F3, 0x039B,
	0x03DD, 0x0442, 0x04E3, 0x056B, 0x05EF, 0x065D, 0x06A2, 0x06A9,
	0x0724, 0x078D, 0x0809, 0x0890, 0x08F0, 0x094F, 0x0970, 0x097A,
	0x0984, 0x09E8, 0x0A59, 0x0AF5, 0x0B84, 0x0C1D, 0x0C27, 0x0C31,
	0x0C3B, 0x0C45, 0x0C4F, 0x0C59, 0x0C87, 0x0CB3, 0x0CEC, 0x0D0D,
	0x0D38, 0x0D54, 0x0D8E, 0x0DF7, 0x0E1B, 0x0E37, 0x0E71, 0x0E8B,
	0x0EBC, 0x0EFF, 0x0F38, 0x0F39, 0x0000, 0x0000, 0x0000, 0x0000,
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

char javaCommsTextGerman[0x1800] = // new (src: EXE, high)
	"&Dies ist Java, 1941.;Die Viecher haben schon;einen Barrikaden-Generator.@Sie werden uns schon;bald einen Besuch;abstatten ..."
	"%Gut geschossen!;Such in den H\344usern;nach \334berlebenden.@Ich orte ein Airboat;n\366rdlich von;Deiner Position.@Es sollte Dir helfen, zum;Prozessor zu gelangen."
	"%Willst Du den;ganzen Tag da;'rumh\344ngen?@Find einen Weg;zum Prozessor -;aber bitte pronto!"
	"&Irgendwas hier in;der N\344he raubt;gro\337e Energiemengen.@Wenn Du den Grund;nicht finden kannst,;wird die Seilbahn ...@... erstmal nicht;fahren."
	"&Gute Arbeit!;Der Strom f\374r die;Seilbahn ist da.@Diese Glibbermasse mu\337;dem Generator die;Energie geraubt haben."
	"&Untersuch den;Tempel auf dem;\366stlichen H\374gel.@Hoffen wir nur mal,;da\337 die Bewohner;freundlich sind ..."
	"%Such besser mal nach;\334berlebenden in;den Geb\344uden, ...@... und find dann;einen Weg oben;zum Tempel.@Das Wissen der;Einwohner k\366nnte;uns hilfreich sein."
	"&;Gute Arbeit!@Bleib an Deiner;Position, ich sende;Dir eine Statusboje."
	"%Zeit ist Geld! Finde;eine Weg in die;Milit\344rbasis ...@... und besorge Dir;mal Feuerkraft."
	"%Die Viecher haben;den Vulkan;ausbrechen lassen.@Die Einwohner;sind jetzt in;GROSSER Gefahr.@Sieh Dich in den;H\344usern nach;Informationen um."
	"%Fahr mit dem Airboat;zum alten Frachter und;rette die Leute.@Und wenn Du's nicht hei\337;magst, finde einen sicheren;Weg durch die Lava."
	"&Sei VORSICHTIG,;die Jungs haben einen;nerv\366sen Finger.@Das ist nur f\374r Milit\344rs.;Du mu\337t Dich vielleicht;'reinschleichen ..."
	"%La\337 Dich nicht so;von den \366rtlichen;Sch\366nheiten ablenken ...@Hey! Du hast doch eine;Aufgabe. K\374mmere;Dich um den Generator."
	"%Wirf doch ein paar;Granaten in die;Augenh\366hlen, das hilft!"
	"%unused"
	"&Dieser alte Frachter war;nicht f\374r den Gebrauch;in Lava gedacht.@Bring ihn ins \366stliche;Rua-Rua, bevor er;in die Luft geht!"
	"%Die Sensoren melden;ein Torpedo-Boot;in Deiner N\344he.@Es k\366nnte Dir beim;Zerst\366ren des;Prozessors helfen."
	"&Da ist noch eine;weitere Angriffswelle;im Norden.@Die Viecher nehmen;das diesmal pers\366nlich.;BEEIL DICH!"
	"&;Wer ist das denn?@Du findest besser;einen Weg durch;die Barriere, ...@... oder die Jungs im;Schwarzen Hafen;sind Viehfutter!"
	"&Vorsicht! Ich orte;unruhiges Wetter;s\374dlich von hier.@Sieht so aus, als;seien jetzt alle;Elemente gegen uns!"
	"&Fast fertig. Erledige;den Barrikaden-;Generator ...@... und dann k\366nnen;wir Leine ziehen!"
	"^65M\366chtest Du das;Spiel speichern?"
	"%unused"
	"%unused"
	"&NEIN!;Zu viele Leute;mu\337ten sterben ...@Und wir ...;sind ...;TOAST!@DIE VIECHER;HABEN;GEWONNEN!"
	"&Wenn das mal nicht;mein Freund aus;Griechenland ist?@Diesmal werden;wir nicht so;unvorbereitet sein ...@GREIF AN!"
	"&Hast Du wirklich;gedacht, Du k\366nntest;uns besiegen?@Verb\374nde Dich mit;mir, und ich gebe;Dir unendliche Macht.@Oder widersetze Dich,;und wir werden Deine;Welt vernichten!"
	"&Die Menschen im;Schwarzen Hafen;geh\366ren MIR!@Deine Waffen;k\366nnen die Barriere;nicht zerst\366ren.@Die ganze M\374he ...;Alles f\374r die Katz' ...;HA, HA, HA!"
	"%Sieht so aus, als;wenn es die Viecher;ernst meinen!@Es gibt eine;Flugzeug-Fabrik;in dieser Basis ...@Find den Schl\374ssel.;Jemand aus der;Nachbarschaft hat ihn."
	"&unused 18"
	"&unused 19"
	"&unused 20"
	"&unused 21"
	"&unused 22"
	"&unused 23"
	"&Finde einen Weg;auf die n\366rdliche;Insel."
	"&Finde hier jemanden,;der helfen kann."
	"&Zerst\366re Prozessor und;durchschreite das;Barrikaden-Portal."
	"&Finde einen Weg;in die Milit\344rbasis."
	"&Zerst\366re die;Aliens irgendwie."
	"&R\344um irgendwie den;Tunneleingang frei."
	"&Zerst\366re Prozessor und;durchschreite das;Barrikaden-Portal."
	"&Durchsuche die Gegend.;Hilf den Bewohnern."
	"&Evakuiere die Leute;hier zum Hafen."
	"&Du mu\337t einen;Weg um den Berg;Rua-Rua finden."
	"&Zerst\366re Prozessor und;durchschreite das;Barrikaden-Portal."
	"&Finde einen Weg in;den Schwarzen Hafen."
	"&Die Element-Tempel;werden Antworten liefern."
	"&Zerst\366re Prozessor und;durchschreite das;Barrikaden-Portal."
	"&Zerst\366re Barrikaden-;Generator zum Befreien;dieser Region."
	".";
u16 javaCommsOffsetsGerman[0x80] = { // new (src: EXE, high)
	0x0000, 0x007E, 0x0119, 0x0173, 0x0200, 0x0270, 0x02D7, 0x036F,
	0x03B6, 0x0410, 0x049C, 0x0522, 0x059F, 0x061B, 0x0656, 0x065D,
	0x06D9, 0x0742, 0x07AB, 0x0829, 0x0896, 0x08F0, 0x0913, 0x091A,
	0x0921, 0x0981, 0x09F3, 0x0A9D, 0x0B33, 0x0BD2, 0x0BDC, 0x0BE6,
	0x0BF0, 0x0BFA, 0x0C04, 0x0C0E, 0x0C37, 0x0C5D, 0x0C99, 0x0CBE,
	0x0CDD, 0x0D04, 0x0D40, 0x0D6B, 0x0D8F, 0x0DBD, 0x0DF9, 0x0E21,
	0x0E4E, 0x0E8A, 0x0EC5, 0x0EC6, 0x0000, 0x0000, 0x0000, 0x0000,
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
