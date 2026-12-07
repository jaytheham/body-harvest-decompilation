#include <ultra64.h>
#include "common.h"

// The America comms texts, one block per language: the text, then a table of u16
// offsets to the start of each message. The loader copies the chosen language's text and offsets to
// commsMessages and commsDialogueOffsets (loader.c, "comms_dialogue").
// ';' ends a line; '@', '&', '%' and '^' are in-game markup.

char americaCommsTextEnglish[0x1800] = // new (src: EXE, high)
	"&;WARNING !@Listen up !;Your luck may be;about to run out.@The aliens have;already built up a;sizeable force here.@I suggest you stock up;on weapons before;you go any further."
	"&;WARNING !@The kids from that;school are in danger;out in the open.@Try to lure them to;safety in the church;South of the school."
	"%;INFO TRANSMISSION !@The processor is in;the hospital grounds to;the South of the city...@...but the bridge is;down. See if you can;find another way inside."
	"%;INFO TRANSMISSION !@Well done !;Now BZZT! to;find some BZZT!@....get past BZZT!;ruin blocking...;BZZT! path.@BZZT! ...look for;more... BZZT!;powerful weapons."
	"&;MESSAGE INTERCEPT !@My, you certainly;are a persistent;little MAGGOT !@Think you can;outsmart, me?@THINK AGAIN !@I have activated;the devices I stole;from these FOOLS !@BETTER GET MOVING !;HA HA HA !"
	"&;MESSAGE INTERCEPT !@Well ! I never;expected you;to get THIS far !@I'm starting to;tire of your;interference.@THIS SHOULD MAKE;YOU THINK TWICE !"
	"&;MESSAGE INTERCEPT !@Very well, runt.;I have toyed with;you long enough.@You will PAY;for this !@IN BLOOD !"
	"&;ATTENTION !@I'm sending you;a Status Beacon.@Remain in your;current position."
	"%;INFO TRANSMISSION !@There's something;very strange going;on here.@I'm getting a bizarre;reading from the ground;beneath your feet...@...and this whole area;is peppered with;underground tunnels.@Find someone or;something to explain;what's going on."
	"&;WARNING !@This place is a mess !;Someone... Something;has BZZT! busy.@Stay alert !@BZZT! but...;BZZT! you...;...your back !"
	"&;INFO TRANSMISSION !@Well done !;That only leaves;the shield generator !"
	"%;INFO TRANSMISSION !@These creatures...;BZZT!;...much disruption.@...can't get BZZT!;ANY BZZT! readings.@...destroy them all;then maybe scan...;...surrounding area."
	"%;INFO TRANSMISSION !@It looks like the roads;in some areas of the;city are blocked off.@You need to find;alternative routes...@...and perhaps find out;who's responsible."
	"&;INFO TRANSMISSION !@There's a sizeable gap;spanning that bypass.@I wouldn't try to;make that jump if;I were you...@Not unless you can;get your hands on a;fast car..."
	"%;INFO TRANSMISSION !@Well done !;The children should;be safe in there."
	"%;INFO TRANSMISSION !@Your signal...;BZZT! breaking up.@These mountains...;BZZT! extremely dense.@Try BZZT! way;through mountains;BZZT! clear ground."
	"&;MESSAGE INTERCEPT !@We shall finish this;another time,;little man...@In the meantime, meet;some of my friends !@;HA HA HA !"
	"%;INFO TRANSMISSION !@At last - a clear;readout...@I'm now picking up;high power signals...@...from some kind of;outpost to the East.@See if you can get;there and find out;what's causing it."
	"%;INFO TRANSMISSION !@That craft appears to;be responsible for;the high power levels.@I don't think you can;get in that way. Try;the long way round..."
	"%;INFO TRANSMISSION !@The high power levels;I was reading have;just stopped.@The craft is shut down.;I don't think there's;a way to get inside."
	"%;INFO TRANSMISSION !@I have been scanning;that compound since;you entered this area.@It's huge.;Try to find a way inside."
	"%;INFO TRANSMISSION !@The gate has some kind;of proximity sensor.@It shuts too fast for;you to get through."
	"&;WARNING !@The troops must be;confusing you for;one of the aliens.@I suggest you find a;way to show them you;mean to help - and fast.@And find that other;access card !"
	"%;INFO TRANSMISSION !@What IS all that;slime dotted around;the compound?@The South-East;section is;covered in it.@The aliens must be;trying to alter the;terrain to suit them."
	"&;WARNING !@YOU FAILED !@The explosions are;beginning to spread;across the globe...@The planet won't last;much longer !@Get out of there !;GET OUT NOW !"
	"&Unused"
	"&Unused"
	"&Unused"
	"&Unused"
	"&Unused"
	"&Unused"
	"&Unused"
	"&Unused"
	"&Unused"
	"&Unused"
	"&Gain access to all;main sections of;the city."
	"&Lead the school;children to;the church."
	"&Destroy the processor;and proceed to;the next area."
	"&Head East through;the mountains to;clear ground."
	"&Gain access to;the military outpost;in this area."
	"&Destroy the processor;and proceed to;the next area."
	"&Locate the;entrance to the;main compound."
	"&Destroy the processor;and proceed to;the next area."
	"&Quickly !;Destroy all five;Doomsday devices !"
	"&Destroy the shield;generator and free;this area."
	"^65Do you want to save;your progress?"
	".;";
u16 americaCommsOffsetsEnglish[0x80] = { // new (src: EXE, high)
	0x0000, 0x00AF, 0x0131, 0x01CE, 0x026E, 0x0337, 0x03C8, 0x0434,
	0x0483, 0x057C, 0x05F9, 0x0642, 0x06E7, 0x0791, 0x0838, 0x087F,
	0x0914, 0x0991, 0x0A4F, 0x0AE5, 0x0B74, 0x0BEE, 0x0C59, 0x0D01,
	0x0DAF, 0x0E47, 0x0E4E, 0x0E55, 0x0E5C, 0x0E63, 0x0E6A, 0x0E71,
	0x0E78, 0x0E7F, 0x0E86, 0x0E8D, 0x0EBB, 0x0EE3, 0x0F17, 0x0F48,
	0x0F7A, 0x0FAE, 0x0FD8, 0x100C, 0x103A, 0x106B, 0x1090, 0x1092,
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

char americaCommsTextFrench[0x1800] = // new (src: EXE, high)
	"&;DANGER@Attention, Adam!;Ne force pas le;destin.@Les insectes ont d\351j\340;constitu\351 une puissante;arm\351e ici.@Je te conseille de faire;le plein de munitions;avant de continuer."
	"&;ALERTE@Les enfants sont en;danger tant qu'ils;sont \340 d\351couvert.@Essaie de les placer;\340 l'abri, dans l'\351glise;au sud de l'\351cole."
	"%;TRANSMISSION D'INFOS@Le Processeur se trouve;dans le secteur de;l'h\364pital, plus au sud.@Mais le pont est ferm\351.;Essaie de trouver une;autre voie d'acc\350s."
	"%;TRANSMISSION D'INFOS@Bien jou\351!;Maintenant BZZT! dois;trouver des BZZZT!@pour pouvoir ;d\351bloquer le passage.@Bzzt! te faut des;armes ... BZZT!;puissantes."
	"&;MESSAGE PIRATE!@Eh bien, tu es vraiment;du genre collant...;pitoyable humain!@Tu penses vraiment \352tre;plus malin que moi?@Ce n'est pas mon avis.@J'ai activ\351 les;engins que j'ai vol\351s;aux autres idiots...@Et je te conseille de;DEGUERPIR rapidement!;HA HA HA!"
	"&;MESSAGE PIRATE!@Eh bien! Je ne;m'attendais pas \340 te;voir ici!@Il va vraiment falloir;que je me d\351barrasse;de toi.@CECI DEVRAIT TE FAIRE;REFLECHIR..."
	"&;MESSAGE PIRATE!@Tr\350s bien, avorton.;Cette petite com\351die;a assez dur\351...@Tu vas payer pour;tout \347a...@DE TON PROPRE SANG!"
	"&;ATTENTION!@Je t'envoie une balise;de situation.@Conserve ta position."
	"%;TRANSMISSION D'INFOS@Il se passe quelque;chose de bizarre dans;ce secteur.@Je re\347ois d'\351tranges;signaux en provenance;du sol, juste sous toi.@Toute cette zone est;compos\351e de tunnels.@Trouve un indice ou une;personne pour savoir;ce qui se passe ici."
	"&;DANGER!@L'endroit est d\351vast\351!;Quelqu'un ou quelque ;chose s'est d\351cha\356n\351!@BZZZT! Tiens-toi;sur tes gardes!@Bzzt! interf\351rences;ne me disent BZZT!;qui vaillent..."
	"&;TRANSMISSION D'INFOS@Bien jou\351! Il ne reste;plus que le bouclier;\351nerg\351tique maintenant."
	"%;TRANSMISSION D'INFOS@Ces cr\351atures...;BZZZT! ...beaucoup;d'interf\351rences.@...je ne re\347ois BZZT!;aucun BZZT! signal.@Tue les insectes Bzzzt!;peut-\352tre qu'ensuite les;capteurs fonctionneront."
	"%;TRANSMISSION D'INFOS@On dirait que les routes;de certaines parties de;la ville sont bloqu\351es.@Tu dois trouver des;itin\351raires de rechange.@Essaie aussi de ;d\351couvrir qui a cr\351\351;tous ces barrages."
	"&;TRANSMISSION D'INFOS@Ce passage semble;difficile \340 emprunter.@Je ne m'aventurerais;pas \340 sauter, si;j'\351tais toi...@A moins d'avoir un vrai;bolide entre les mains."
	"%;TRANSMISSION D'INFOS@Bien jou\351!;Les enfants devraient;\352tre \340 l'abri ici."
	"%;TRANSMISSION D'INFOS@Ton signal...BZZT!;s'affaiblit.@Cette cha\356ne de mont-;agne BZZT! tr\350s large.@Essaie BZZT! traverser;la montagne pour BZZT!;une clairi\350re."
	"&;MESSAGE PIRATE!@J'en finirai tr\350s;bient\364t avec toi,;pauvre minable...@En attendant, fais;connaissance avec mes;amis!@HA HA HA !"
	"%;TRANSMISSION D'INFOS@Enfin, je n'ai plus;d'interf\351rence...@Je re\347ois d'\351tranges;signaux en provenance@d'une esp\350ce de poste;de garde, vers l'Est.@Essaie de te rendre sur;place et de savoir;de quoi il s'agit."
	"%;TRANSMISSION D'INFOS@On dirait que l'\351nergie;Provient de l'appareil.;Je ne crois pas que tu@puisses entrer par l\340.;Essaie de faire le tour."
	"%;TRANSMISSION D'INFOS@Les signaux d'\351nergie;que je recevais viennent;de s'interrompre.@Les r\351acteurs sont;morts. Tu ne pourras;plus y p\351n\351trer."
	"%;TRANSMISSION D'INFOS@Je scrute cette base;depuis ton arriv\351e.@Elle est \351norme. Essaie;de trouver une entr\351e."
	"%;TRANSMISSION D'INFOS@La porte est activ\351e par;une cellule sensorielle.;Elle se referme trop@vite pour que tu puisses;passer."
	"&;DANGER@On dirait que les;militaires te prennent;pour un des monstres.@Montre leur que tu es;l\340 pour les aider.;D\351p\352che-toi!@Trouve aussi l'autre;carte d'acc\350s!"
	"%;TRANSMISSION D'INFOS@Mais qu'est-ce que;c'est que ce truc;gluant par terre?@La section sud-est;en est recouverte.@On dirait que ces;bestioles se pr\351parent;un petit nid douillet..."
	"&;DANGER@TU AS ECHOUE!@La plan\350te commence \340;exploser...@Elle ne tiendra plus;longtemps maintenant!@Sauve-toi de l\340!;D\351guerpis, VITE!@"
	"&Unused"
	"&Unused"
	"&Unused"
	"&Unused"
	"&Unused"
	"&Unused"
	"&Unused"
	"&Unused"
	"&Unused"
	"&Unused"
	"&P\351n\351trez dans les;principaux secteurs;de la ville."
	"&Ramenez l'ensemble des;\351coliers \340 l'\351glise."
	"&D\351truisez le Processeur;et localisez le portail;\351nerg\351tique."
	"&Allez \340 l'Est, passez;la montagne et trouvez;un espace d\351gag\351."
	"&L'objectif est l'avant-;poste militaire du;secteur."
	"&D\351truisez le Processeur;et passez au secteur;suivant."
	"&Localisez l'entr\351e de;la structure principale."
	"&Eliminez le Processeur;pour rejoindre la zone;suivante."
	"&Vite!;D\351truisez les cinq;bombes FLEAU!"
	"&D\351truisez le bouclier;et lib\351rez ce secteur."
	"^65Enregistrer votre;progression?"
	".";
u16 americaCommsOffsetsFrench[0x80] = { // new (src: EXE, high)
	0x0000, 0x00AD, 0x012E, 0x01C9, 0x0265, 0x0368, 0x03FE, 0x0479,
	0x04C0, 0x05BB, 0x065F, 0x06B9, 0x0778, 0x083D, 0x08E1, 0x092B,
	0x09CB, 0x0A4C, 0x0B1D, 0x0BAA, 0x0C3A, 0x0CA8, 0x0D26, 0x0DC7,
	0x0E7C, 0x0F02, 0x0F09, 0x0F10, 0x0F17, 0x0F1E, 0x0F25, 0x0F2C,
	0x0F33, 0x0F3A, 0x0F41, 0x0F48, 0x0F7B, 0x0FA7, 0x0FE4, 0x1023,
	0x1057, 0x108D, 0x10BC, 0x10F4, 0x111B, 0x1148, 0x1169, 0x116A,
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

char americaCommsTextGerman[0x1800] = // new (src: EXE, high)
	"&;WARNUNG!@H\366r zu!;Dein Gl\374ck k\366nnte;Dich bald verlassen.@Die Aliens haben;bereits eine beachtliche;Truppe erstellt.@Du solltest besser;aufr\374sten, bevor;Du weitermachst."
	"&;WARNUNG!@Die Kinder der Schule;sind dort drau\337en;in gro\337er Gefahr.@Versuche sie in die;Kirche s\374dlich der;Schule zu bringen."
	"%;INFORMATION!@Der Prozessor ist im;S\374den der Stadt, unter;dem Krankenhaus ...@... aber die Br\374cke ist;unpassierbar. Versuch;'nen anderen Weg dorthin."
	"%;INFORMATION!@Gut gemacht! Nun;BZZT! um einige;BZZT! zu finden.@... gehe an BZZT!;vorbei ... zerst\366re die;Blockade ... BZZT! ...@... Weg. BZZT!.. suche;nach mehr ... BZZT!;starken Waffen."
	"&;ABGEFANGENE NACHRICHT!@Oh ja, Du bist;eine kleine, l\344stige;SCHMEISSFLIEGE!@Denkst wohl, Du kannst;mich austricksen, wie?@VERSUCH'S NOCH MAL!@Ich habe die gestohlenen;Ger\344te dieser NARREN;aktiviert.@BEWEG DICH LIEBER!;HA HA HA"
	"&;ABGEFANGENE NACHRICHT!@Nun gut! Ich habe;nicht erwartet, da\337;Du SO weit kommst!@Langsam erm\374den;mich Deine;St\366rungen.@DU SOLLTEST DAS;\334BERDENKEN!"
	"&;ABGEFANGENE NACHRICHT!@Nun gut, Zwerg. Ich;hab jetzt lange genug;mit Dir gespielt.@Du wirst daf\374r;BEZAHLEN!@MIT DEM LEBEN!"
	"&;ACHTUNG!@Ich sende Dir;eine Statusboje.@Bleib an Deiner;jetzigen Position."
	"%;INFORMATION!@Hier geht;etwas h\366chst;Seltsames vor.@Ich empfange ein;komisches Signal aus;dem Boden unter Dir, ...@... die gesamte Gegend;ist von Tunneln;untergraben.@Finde etwas;oder jemanden, der;Dir helfen kann."
	"&;WARNUNG!@Wie sieht's denn hier;aus? Da war wohl;jemand BZZT!@Sei auf der Hut!@BZZT! aber ...;BZZT! Du ...;... hinter Dir!"
	"&;INFORMATION!@Gut gemacht! Jetzt;ist nur noch der;Barrikaden-Generator da."
	"%;INFORMATION!@Diese Kreaturen ...;BZZT! ... viel;Zerst\366rung.@... bekomme KEINE;BZZT! Anzeigen.@... zerst\366re sie alle und;scanne dann ... die;umliegenden Gebiete."
	"%;INFORMATION!@Sieht so aus, als w\344ren;in einigen Gebieten die;Stra\337en blockiert.@Finde eine;Alternative ...@...und vielleicht auch;den Verantwortlichen."
	"&;INFORMATION!@Ein gro\337er Spalt;erstreckt sich ;\374ber diesen Weg.@An Deiner Stelle,;w\374rde ich den Sprung;nicht versuchen, ...@... nicht solange Du;ein schnelleres Auto;bekommen kannst ..."
	"%;INFORMATION!@Gut gemacht!;Die Kinder m\374\337ten;dort sicher sein."
	"%;INFORMATION!@Dein Signal ...;BZZT! rei\337t ab.@Diese Berge ...;BZZT! extrem dicht.@Versuch BZZT! Weg;durch Berge;BZZT! zur Freifl\344che."
	"&;ABGEFANGENE NACHRICHT!@Wir sollten dies ein;anderes Mal zu Ende;bringen, Kleiner ...@Triff in der Zwischenzeit;einige meiner Freunde!@HA HA HA!"
	"%;INFORMATION!@Endlich - eine;deutliche Anzeige ...@Ich empfange jetzt;starke Stromsignale ...@... von einer Art;Vorposten im S\374den.@Versuche ihn zu;finden und den Grund;daf\374r zu finden."
	"%;INFORMATION!@Dieses Schiff scheint;f\374r die hohe Stromanzeige;verantwortlich zu sein.@Ich glaube nicht, da\337 Du;da hinein kannst. Versuch;den anderen Weg ..."
	"%;INFORMATION!@Die starke Stromanzeige,;die ich eben empfangen;habe, ist verschwunden.@Das Schiff ist stillgelegt.;Ich glaube nicht, da\337;Du da hinein kannst."
	"%;INFORMATION!@Seitdem Du in diesem;Gebiet bist, scanne ich;die Gegend. Es ist ...@... riesig. Find einen;anderen Weg hinein."
	"%;INFORMATION!@Das Tor hat eine Art;Bewegungsmelder.@Du kannst nicht durch,;es schlie\337t zu schnell."
	"&;WARNUNG!@Die Truppen halten Dich;anscheinend f\374r ein;Alien. Ich schlage vor,@Du beweist ihnen, da\337;Du nur helfen m\366chtest,;aber beeil Dich@Und finde die andere;Zugangs-Karte!"
	"%;INFORMATION!@Was ist eigentlich;dieses schleimige;Zeug ums Areal?@Die S\374dwest-Sektion;ist davon vollkommen;\374berdeckt. Die Aliens ...@... haben versucht,;das Terrain zu \344ndern;und anzupassen."
	"&;WARNUNG !@DU HAST VERSAGT!@Explosionen fangen;an, sich \374ber dem;Globus zu verbreiten ...@Diesen Planeten wird es;nicht mehr lange geben!@Mach, da\337 Du daraus;kommst! SOFORT!"
	"&Unused"
	"&Unused"
	"&Unused"
	"&Unused"
	"&Unused"
	"&Unused"
	"&Unused"
	"&Unused"
	"&Unused"
	"&Unused"
	"&Erreiche Zugang;zu allen Sektionen;der Stadt."
	"&F\374hre;Schulkinder;zur Kirche."
	"&Zerst\366re Prozessor und;finde Barrikaden-Portal;vom n\344chsten Gebiet."
	"&Geh durch Berge;gen Osten zur;Freifl\344che."
	"&Erreiche Zugang;zum milit\344rischen;Vorposten."
	"&Zerst\366re Prozessor,;und zieh weiter;zum n\344chsten Gebiet."
	"&Finde;Eingang zum;Hauptkomplex."
	"&Zerst\366re Prozessor,;und zieh weiter;zum n\344chsten Gebiet."
	"&Schnell!;Zerst\366re alle f\374nf;Doomsday-Bomben!"
	"&Zerst\366re Barrikaden-;Generator zum Befreien;dieser Region."
	"^65M\366chtest Du das;Spiel speichern?"
	".";
u16 americaCommsOffsetsGerman[0x80] = { // new (src: EXE, high)
	0x0000, 0x00A9, 0x0127, 0x01BD, 0x0279, 0x035C, 0x03EF, 0x046B,
	0x04B7, 0x058E, 0x0609, 0x0654, 0x06F6, 0x078F, 0x0849, 0x0888,
	0x090E, 0x099F, 0x0A59, 0x0AF6, 0x0B93, 0x0C10, 0x0C73, 0x0D23,
	0x0DE3, 0x0E91, 0x0E98, 0x0E9F, 0x0EA6, 0x0EAD, 0x0EB4, 0x0EBB,
	0x0EC2, 0x0EC9, 0x0ED0, 0x0ED7, 0x0F05, 0x0F23, 0x0F67, 0x0F91,
	0x0FBE, 0x0FF7, 0x1017, 0x1050, 0x107D, 0x10B8, 0x10DB, 0x10DC,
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
