#include <ultra64.h>
#include "common.h"

// The Greece comms texts, one block per language: the text, then a table of u16
// offsets to the start of each message. The loader copies the chosen language's text and offsets to
// commsMessages and commsDialogueOffsets (loader.c, "comms_dialogue").
// ';' ends a line; '@', '&', '%' and '^' are in-game markup.

#ifdef VERSION_EU
char greeceCommsTextEnglish[0x1800] = // new (src: EXE, high)
	" "
	"&;MISSION DIRECTIVE !@Let's see if we can;find out what's been;happening here...@Try the village ahead.;Check your MAP;to fix your position.@And remember, I'm;always here for you in;ALPHA COMMAND.@Good luck !"
	"&;WARNING ! @I'm detecting a huge;energy surge nearby.@This could be our;first contact with;the enemy.@GET READY !"
	"%;INFO TRANSMISSION ! @I'm picking up a;distress signal from;the mountains...@...to the North of;Trumptonas Town.@The main road;leads straight to;the entrance."
	"&;WARNING ! @The alien attack on;Pollstura Suburbs has;left the houses ablaze.@Help the villagers;before their homes;are destroyed.@Return to the;firestation at;Trumptonas Town."
	"%;INFO TRANSMISSION ! @Congratulations !;The fires have been;extinguished.@You saved as many;villagers as you could.;Well done !"
	"%;INFO TRANSMISSION ! @You didn't make it !;There have been some;heavy casualties.@Try to be more careful;from now on."
	"%;MISSION DIRECTIVE ! @I have located the;entrance through the;Shield wall to...@...the next area.;Wait ! There's an;Alien Processor...@...controlling the;Portal which must;be destroyed first.@Remember: you can;always re-arm at;the General's hangar."
	"&;ATTENTION ! @I am sending you a;status beacon.@Remain at your;current position."
	"&;INFO TRANSMISSION ! @To refuel vehicles,;select the FUEL icon;from the Pause Menu."
	"&;MISSION DIRECTIVE ! @There seems to be;only one way in.@You have to find;some way to remove;that boulder.@There's a tunnel;at the end of this road !"
	"%;INFO TRANSMISSION ! @I have located two;large statues at;the far East of...@...this land-mass.;They appear to;be hollow."
	"%;INFO TRANSMISSION ! @The road to the;windmill is blocked.@You need something;more powerful than;dynamite to clear it.@Search for any military;outposts in the area."
	"%;INFO TRANSMISSION ! @It looks like the;watergate needs;to be operated manually.@See if you can find;some local advice."
	"&;INFO TRANSMISSION ! @There's a monastery;just on the other side;of the bridge ahead.@It may contain some;useful information about;this area."
	"&;WARNING ! @This area is crawling;with aliens !@Keep on your toes;and keep moving !"
	"%;MISSION DIRECTIVE ! @Scanners detect what;looks like a...@...submerged temple;in a lagoon in this area.@There's a boatshed to;the South-East of here."
	"%;INFO TRANSMISSION ! @Well, it looks like;the bridge is done for.@Wait...;I think the scanners;are malfunctioning.@I'm detecting TWO;signal returns from;your bio-armour."
	"%;MISSION DIRECTIVE ! @There's an airfield;to the North-East of;this area.@You might find a vehicle;to gain a direct route to;the Alien Processor."
	"&;WARNING ! @Airborne aliens are;heading upstream,;on a direct...@collision course;with a bridge and a;refugee truck.@Fly South-East down;the river and;destroy the aliens !"
	"%;INFO TRANSMISSION ! @You saved so many;lives ! Well done !@Don't get complacent.;We still have plenty;of work to do."
	"&;MISSION DIRECTIVE ! @You now have access;to the Alien;Shield Generator.@Make your way there;immediately  !"
	"%;MISSION DIRECTIVE ! @Now all you need to;do is destroy the;Alien Processor.@I recommend using a;plane to reach it.@Remember: you can;always return for;another plane.@Let's go !"
	"&;WARNING ! @Don't try to swim;out to the temple.@The weight of your;bio-armour will;surely drag you down."
	"&;MISSION DIRECTIVE !@There's no time for;this now  !@Another wave of;aliens is about to land;at Pollstura Suburbs .@Your first priority;is to save the;villagers. Hurry  !"
	"&;WARNING ! @;TOO LATE !@The aliens have enough;genetic material to;sustain them !@Get out of there !;GET OUT NOW !"
	"&;ATTENTION ! @That's far enough.;You can hit the;blockage from here."
	"%;INFO TRANSMISSION ! @You need a boat;to get to the;Alien Processor.@There may be some;around the waterways;to the West."
	"&;First, the take off...@Press and hold;the A BUTTON...@...then pull back on the;CONTROL STICK.@In the air move the;CONTROL STICK;left or right to STEER...@...and push it;forwards to DIVE.;Pull back to CLIMB.@Chocks away !"
	"&To complete the;training mission destroy;all six balloons...@...dotted around the;airfield. Then land;the plane, but...@...be careful not to;approach the ground;too steeply !"
	"&Don't fly so far;from the airfield.@I'm turning the plane;around. Hang on tight !"
	"&Jolly good show !;Now try to land. But;don't come in too steep !"
	"&Unlimited planes are;available from;the main hangar doors."
	"&Make your way;to the mainland."
	"&Investigate areas of;interest along this;main road."
	"&Gain access to the;Red Mountain area."
	"&Locate source of;the distress signal."
	"&Energy surge detected in;Pollstura Suburbs.;Investigate immediately."
	"&Access the hangar;in this vicinity."
	"&Destroy the Processor;and access the;Shield Portal."
	"&Find out background;information about;this area."
	"&Make your way;to Southern;land-mass."
	"&Boats detected;in this area."
	"&Retrieve the cog from;the windmill to;repair the watergate."
	"&Destroy the Processor;and access the;Shield Portal."
	"&Cross the bridge as;a shortcut to the;Processor."
	"&Attempt to pass;through the tunnel."
	"&Aircraft detected;in this area."
	"&Prevent airborne aliens;from destroying;the bridge."
	"&Destroy the Processor;and access the;Shield Portal."
	"&Destroy the Shield;Generator to free;the area."
	"^65Do you want to save;your progress?"
	"&Run towards a vehicle;and press the ;BOTTOM C BUTTON@to take control;of it."
	"&To activate the;beacon save function;touch the beacon@and press;the A BUTTON."
	".;";
u16 greeceCommsOffsetsEnglish[0x80] = { // new (src: EXE, high)
	0x0001, 0x00D1, 0x0143, 0x01E2, 0x0293, 0x0313, 0x0389, 0x0482,
	0x04D3, 0x0527, 0x05BD, 0x0637, 0x06DC, 0x0754, 0x07E2, 0x0836,
	0x08CD, 0x0977, 0x0A09, 0x0AB5, 0x0B2B, 0x0B97, 0x0C49, 0x0CB3,
	0x0D5E, 0x0DD1, 0x0E16, 0x0E8F, 0x0F6D, 0x101C, 0x106E, 0x10AF,
	0x10EA, 0x1109, 0x113D, 0x1163, 0x1189, 0x11CE, 0x11F2, 0x1226,
	0x1257, 0x127C, 0x1299, 0x12D5, 0x1309, 0x133A, 0x135E, 0x137E,
	0x13B2, 0x13E6, 0x1415, 0x143A, 0x1486, 0x14D4, 0x14D6, 0x0000,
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
char greeceCommsTextEnglish[0x1800] = // new (src: EXE, high)
	" "
	"&;MISSION DIRECTIVE !@Let's see if we can;find out what's been;happening here...@Try the village ahead.;Check your MAP;to fix your position.@You should re-enter;Alpha Command;for important@instructions on;how to operate;your equipment.@Good luck !"
	"&;WARNING ! @I'm detecting a huge;energy surge nearby.@This could be our;first contact with;the enemy.@GET READY !"
	"%;INFO TRANSMISSION ! @I'm picking up a;distress signal from;the mountains...@...to the North of;Trumptonas Town.@The main road;leads straight to;the entrance."
	"&;WARNING ! @The alien attack on;Pollstura Suburbs has;left the houses ablaze.@Help the villagers;before their homes;are destroyed.@Return to the;firestation at;Trumptonas Town."
	"%;INFO TRANSMISSION ! @Congratulations !;The fires have been;extinguished.@You saved as many;villagers as you could.;Well done !"
	"%;INFO TRANSMISSION ! @You didn't make it !;There have been some;heavy casualties.@Try to be more careful;from now on."
	"%;MISSION DIRECTIVE ! @I have located the;entrance through the;Shield wall to...@...the next area.;Wait ! There's an;Alien Processor...@...controlling the;Portal which must;be destroyed first.@Remember: you can;always re-arm at;the General's hangar."
	"&;ATTENTION ! @I am sending you a;status beacon.@Remain at your;current position."
	"&;INFO TRANSMISSION ! @To refuel vehicles,;select the FUEL icon;from the Pause Menu."
	"&;MISSION DIRECTIVE ! @There seems to be;only one way in.@You have to find;some way to remove;that boulder.@There's a tunnel;at the end of this road !"
	"%;INFO TRANSMISSION ! @I have located two;large statues at;the far East of...@...this land-mass.;They appear to;be hollow."
	"%;INFO TRANSMISSION ! @The road to the;windmill is blocked.@You need something;more powerful than;dynamite to clear it.@Search for any military;outposts in the area."
	"%;INFO TRANSMISSION ! @It looks like the;watergate needs;to be operated manually.@See if you can find;some local advice."
	"&;INFO TRANSMISSION ! @There's a monastery;just on the other side;of the bridge ahead.@It may contain some;useful information about;this area."
	"&;WARNING ! @This area is crawling;with aliens !@Keep on your toes;and keep moving !"
	"%;MISSION DIRECTIVE ! @Scanners detect what;looks like a...@...submerged temple;in a lagoon in this area.@There's a boatshed to;the South-East of here."
	"%;INFO TRANSMISSION ! @Well, it looks like;the bridge is done for.@Wait...;I think the scanners;are malfunctioning.@I'm detecting TWO;signal returns from;your bio-armor."
	"%;MISSION DIRECTIVE ! @There's an airfield;to the North-East of;this area.@You might find a vehicle;to gain a direct route to;the Alien Processor."
	"&;WARNING ! @Airborne aliens are;heading upstream,;on a direct...@collision course;with a bridge and a;refugee truck.@Fly South-East down;the river and;destroy the aliens !"
	"%;INFO TRANSMISSION ! @You saved so many;lives ! Well done !@Don't get complacent.;We still have plenty;of work to do."
	"&;MISSION DIRECTIVE ! @You now have access;to the Alien;Shield Generator.@Make your way there;immediately  !"
	"%;MISSION DIRECTIVE ! @Now all you need to;do is destroy the;Alien Processor.@I recommend using a;plane to reach it.@Remember: you can;always return for;another plane.@Let's go !"
	"&;WARNING ! @Don't try to swim;out to the temple.@The weight of your;bio-armor will;surely drag you down."
	"&;MISSION DIRECTIVE !@There's no time for;this now  !@Another wave of;aliens is about to land;at Pollstura Suburbs .@Your first priority;is to save the;villagers. Hurry  !"
	"&;WARNING ! @;TOO LATE !@The aliens have enough;genetic material to;sustain them !@Get out of there !;GET OUT NOW !"
	"&;ATTENTION ! @That's far enough.;You can hit the;blockage from here."
	"%;INFO TRANSMISSION ! @You need a boat;to get to the;Alien Processor.@There may be some;around the waterways;to the West."
	"&;First, the take off...@Press and hold;the A BUTTON...@...then pull back on the;CONTROL STICK.@In the air move the;CONTROL STICK;left or right to STEER...@...and push it;forwards to DIVE.;Pull back to CLIMB.@Chocks away !"
	"&To complete the;training mission destroy;all six balloons...@...dotted around the;airfield. Then land;the plane, but...@...be careful not to;approach the ground;too steeply !"
	"&Don't fly so far;from the airfield.@I'm turning the plane;around. Hang on tight !"
	"&Jolly good show !;Now try to land. But;don't come in too steep !"
	"&Unlimited planes are;available from;the main hangar doors."
	"&Make your way;to the mainland."
	"&Investigate areas of;interest along this;main road."
	"&Gain access to the;Red Mountain area."
	"&Locate source of;the distress signal."
	"&Energy surge detected in;Pollstura Suburbs.;Investigate immediately."
	"&Access the hangar;in this vicinity."
	"&Destroy the Processor;and access the;Shield Portal."
	"&Find out background;information about;this area."
	"&Make your way;to Southern;land-mass."
	"&Boats detected;in this area."
	"&Retrieve the cog from;the windmill to;repair the watergate."
	"&Destroy the Processor;and access the;Shield Portal."
	"&Cross the bridge as;a shortcut to the;Processor."
	"&Attempt to pass;through the tunnel."
	"&Aircraft detected;in this area."
	"&Prevent airborne aliens;from destroying;the bridge."
	"&Destroy the Processor;and access the;Shield Portal."
	"&Destroy the Shield;Generator to free;the area."
	"^65Do you want to save;your progress?"
	"&Run towards a vehicle;and press the;BOTTOM C BUTTON@to take control;of it."
	"&To activate the;beacon save function;touch the beacon@and press;the A BUTTON."
	".;";
u16 greeceCommsOffsetsEnglish[0x80] = { // new (src: EXE, high)
	0x0001, 0x00F8, 0x016A, 0x0209, 0x02BA, 0x033A, 0x03B0, 0x04A9,
	0x04FA, 0x054E, 0x05E4, 0x065E, 0x0703, 0x077B, 0x0809, 0x085D,
	0x08F4, 0x099D, 0x0A2F, 0x0ADB, 0x0B51, 0x0BBD, 0x0C6F, 0x0CD8,
	0x0D83, 0x0DF6, 0x0E3B, 0x0EB4, 0x0F92, 0x1041, 0x1093, 0x10D4,
	0x110F, 0x112E, 0x1162, 0x1188, 0x11AE, 0x11F3, 0x1217, 0x124B,
	0x127C, 0x12A1, 0x12BE, 0x12FA, 0x132E, 0x135F, 0x1383, 0x13A3,
	0x13D7, 0x140B, 0x143A, 0x145F, 0x14AA, 0x14F8, 0x14FA, 0x0000,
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

char greeceCommsTextFrench[0x1800] = // new (src: EXE, high)
	"&;BRIEFING DE MISSION@Essayons de;d\351couvrir ce qui ;s'est pass\351 ici...@Commence par visiter;le village l\340-bas.@Regarde la carte pour;conna\356tre ta position.@Rappelle-toi, je suis \340;ta disposition au centre;de commande Alpha.@Bonne chance!"
	"&;DANGER@Je d\351tecte une \351norme;mont\351e d'\351nergie.@C'est peut-\352tre notre;premier contact;avec l'ennemi!@TIENS-TOI PR\312T!"
	"%;TRANSMISSION D'INFOS@Je re\347ois un signal;de d\351tresse en;provenance des@montagnes au Nord de;Trumptonas.@La route principale;m\350ne \340 l'entr\351e de;la cha\356ne de montagnes."
	"&;DANGER@Les maisons du faubourg;de Pollstura sont en feu.@Va aider les villageois;avant que leurs foyers;ne soient d\351truits!@Retourne \340 la caserne;des pompiers de;Trumptonas."
	"%;TRANSMISSION D'INFOS@F\351licitations!;L'incendie a \351t\351;ma\356tris\351.@Beaucoup de villageois;ont \351t\351 sauv\351s gr\342ce;\340 toi. Bravo!"
	"%;TRANSMISSION D'INFOS@Tu as \351chou\351! Par ta;faute, il y a eu de;nombreuses victimes.@Essaie de faire mieux;la prochaine fois!"
	"%;BRIEFING DE MISSION@J'ai localis\351 un passage;dans le CHAMP D'ENERGIE.;Il m\350ne \340 l'autre zone.@Attends! Un Processeur;extra-terrestre con-;tr\364le le portail.Tu dois @d\351truire ce Processeur.;Souviens toi que tu;peux faire le plein de@munitions dans le;hangar du G\351n\351ral."
	"&;ATTENTION@Je t'envoie une;balise de situation.@Conserve ta;position."
	"&;TRANSMISSION D'INFOS@Fais le plein, utilise;l'ic\364ne de CARBURANT;dans le Menu Pause."
	"&;BRIEFING DE MISSION@On dirait qu'il n'y a;qu'une seule entr\351e.@Il va falloir que tu;te d\351barrasses de ce;rocher.@Regarde, il y a un tunnel;au bout de cette route!"
	"%;TRANSMISSION D'INFOS@J'ai rep\351r\351 deux;grandes statues,;loin \340 l'Est de ce@secteur. Il semble;qu'elles soient;creuses."
	"%;TRANSMISSION D'INFOS@La route menant au moulin;est bloqu\351e. Sers-toi de@quelque chose de plus;puissant que la dynamite.@Cherche un base militaire;dans ce secteur."
	"%;TRANSMISSION D'INFOS@Il semble que l'on;doive actionner;l'\351cluse manuellement.@Essaie de trouver;quelqu'un pour t'aider."
	"&;TRANSMISSION D'INFOS@Il y a un monast\350re;juste de l'autre c\364t\351;du pont, l\340-bas.@Tu y trouveras s\373rement;des informations sur;les environs."
	"&;DANGER@Ce secteur est infest\351;d'extra-terrestres!@Sois prudent Adam, et;d\351p\352che-toi!"
	"%;BRIEFING DE MISSION@Les scanners ont;d\351tect\351 ce qui semble;\352tre un temple@englouti au fond;d'un lagon.@Il y a un embarcad\350re;au Sud-Est de cette zone."
	"%;TRANSMISSION D'INFOS@Il n'y a plus rien \340;faire pour le pont...@On dirait que le scanner;ne fonctionne plus!@Je d\351tecte DEUX;signaux en provenance;de ta bio-armure."
	"%;BRIEFING DE MISSION@Il y a un a\351rodrome;au Nord-Est de cette;zone.@Il te faut un engin pour;atteindre le Processeur;extra-terrestre."
	"&;DANGER@Des extra-terrestres;a\351roport\351s se dirigent;en amont, droit sur un@pont et un camion de;r\351fugi\351s.@Va vers le Sud-Est, en;descendant la rivi\350re.;Et extermine l'ennemi."
	"%;TRANSMISSION D'INFOS@Tu as sauv\351 beaucoup de;vies humaines! Merci.@Mais ne te r\351jouis pas;trop vite. On a encore;beaucoup \340 faire...@"
	"&;BRIEFING DE MISSION@Tu peux maintenant;atteindre le bouclier;d'\351nergie extra-@terrestre. Tu dois;t'y rendre,;imm\351diatement."
	"%;BRIEFING DE MISSION@Tu n'as plus qu'\340;d\351truire le Processeur;extra-terrestre.@Utilise plut\364t un;avion pour y aller.@Tu pourras revenir pour;prendre un autre avion.@Allez, en route!"
	"&;DANGER@N'essaie surtout pas de;nager pour atteindre;le temple.@Le poids de ta bio-armure;te fera couler."
	"&;BRIEFING DE MISSION@Ce n'est pas le;moment!@Les extra-terrestres;vont attaquer le;faubourg de Pollstura.@Ton premier objectif est;de sauver les habitants;D\351p\352che-toi!"
	"&;DANGER@;TROP TARD, ADAM!@Les extra-terrestres;ont maintenant assez;de mati\350re g\351n\351tique! @Sauve-toi!;SAUVE-TOI VITE!"
	"&;ATTENTION@OK! Tu es \340 bonne;distance pour atteindre;le barrage."
	"%;TRANSMISSION D'INFOS@Il te faut un bateau;pour atteindre le;Processeur Alien.@Tu en trouveras sans;doute un sur les voies;navigables \340 l'Ouest."
	"&Pour d\351coller, maintiens;enfonc\351 le BOUTON A et;tire le STICK vers toi.@En vol, appuie \340 droite et;\340 gauche pour VIRER, ou;vers l'avant pour PIQUER@Appuie vers l'arri\350re pour ;MONTER.@On y va!"
	"&Pour terminer cette;mission, d\351truis les six;BALLONS situ\351s tout@autour de l'a\351rodrome.;Ensuite, fais atterrir;l'avion en prenant garde@\340 ne pas descendre;trop rapidement!"
	"&Tu t'\351loignes;trop de l'a\351rodrome.@Je prends les;commandes.;Tiens-toi bien!"
	"&;Bien jou\351!@Essaie de te poser,;maintenant. Attention;\340 l'angle d'approche!"
	"&A chaque fois que;tu as besoin d'un;avion, rends-toi au@hangar principal."
	"&Dirigez-vous vers;le continent."
	"&Fouillez les secteurs;sensibles le long de;la route principale."
	"&Rejoignez le secteur;des Montagnes Rouges."
	"&Localisez l'origine;du signal de d\351tresse."
	"&Mont\351e d'\351nergie dans;le faubourg Pollstura.;Enqu\352te demand\351e."
	"&Acc\351dez au hangar;situ\351 \340 proximit\351."
	"&D\351truisez le Processeur;et acc\351dez au portail;\351nerg\351tique."
	"&Trouvez des \351l\351ments;d'information sur ce;secteur."
	"&Dirigez-vous vers;le secteur Sud."
	"&Embarcations d\351tect\351es;dans ce secteur."
	"&R\351cup\351rez le rouage;du moulin pour;r\351parer l'\351cluse."
	"&D\351truisez le Processeur;et acc\351dez au portail;\351nerg\351tique."
	"&Traversez le pont;pour atteindre le;Processeur."
	"&Essayez de traverser;le tunnel."
	"&Avion d\351tect\351;dans ce secteur."
	"&Emp\352chez les extra;terrestres a\351roport\351s;de d\351truire le pont."
	"&D\351truisez le Processeur;et acc\351dez au portail;\351nerg\351tique."
	"&D\351truisez le bouclier;pour lib\351rer ce secteur."
	"^65Enregistrer votre;progression?"
	"&Appuyez sur la;touche Bas des;boutons C@pour activer;un engin."
	"&Pour utiliser la;fonction 'sauvegarder;balise': toucher @la balise et appuyer;sur la BOUTON A"
	".";
u16 greeceCommsOffsetsFrench[0x80] = { // new (src: EXE, high)
	0x0000, 0x00ED, 0x0162, 0x020A, 0x02B9, 0x0333, 0x03B0, 0x04BD,
	0x0503, 0x0559, 0x05FD, 0x0674, 0x0718, 0x0792, 0x081E, 0x0874,
	0x090C, 0x09B2, 0x0A38, 0x0AE7, 0x0B6E, 0x0BEB, 0x0CA1, 0x0D0B,
	0x0DB3, 0x0E29, 0x0E6A, 0x0EFB, 0x0FBC, 0x1068, 0x10B4, 0x1100,
	0x114A, 0x116A, 0x11AA, 0x11D5, 0x1200, 0x123F, 0x1264, 0x129F,
	0x12D2, 0x12F4, 0x131C, 0x1351, 0x138C, 0x13BC, 0x13DC, 0x13FB,
	0x1439, 0x1474, 0x14A3, 0x14C4, 0x1503, 0x1561, 0x1562, 0x0000,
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

char greeceCommsTextGerman[0x1800] = // new (src: EXE, high)
	"&;EINSATZZIEL! @Mal sehen, ob wir;herausfinden k\366nnen,;was hier passiert ist.@Untersuch' den Ort da ;vorne. Schau' auf die ;Karte, wo Du gerade bist.@Vergi\337 nicht, Adam, Du;findest mich immer im;Alpha Command.@Viel Gl\374ck!"
	"&;WARNUNG!@Ich orte eine;Energie-Welle.@Dies k\366nnte unser;erster Kontakt mit;dem Feind sein.@BEREIT?"
	"%;INFORMATION!@Ich kann ein Notsignal;von den Bergen;n\366rdlich der ...@... Stadt Trumtonas;empfangen.@Die Hauptstra\337e;f\374hrt direkt zu;ihrem Eingang."
	"&;WARNUNG!@Die Alien-Attacke lie\337;den Vorort Pollstura;in Flammen aufgehen.@Hilf den Bewohnern,;bevor ihre H\344user v\366llig;zerst\366rt sind.@Kehre zur\374ck zur;Feuerwache der;Stadt Trumptonas."
	"%;INFORMATION!@Herzlichen Gl\374ckwunsch!;Das Feuer wurde;gel\366scht.@Du hast so vielen;Bewohnern das Leben;gerettet. Gut gemacht!"
	"%;INFORMATION! @Du hast es nicht;geschafft! Es gab;einige Opfer.@Versuche ab jetzt;vorsichtiger zu sein."
	"%;EINSATZZIEL!@Ich habe den Eingang;durch die Barrikade;zur n\344chsten Region ...@... entdeckt. Warte! Ein;Alien-Prozessor;kontrolliert das Portal.@Es mu\337 zuerst zerst\366rt;werden. Denk daran:;Du kannst Dich ...@...jederzeit beim Hangar;des Generals wieder;bewaffnen."
	"&;ACHTUNG!@Ich sende Dir eine;Statusboje.@Bleib an Deiner;jetzigen Position."
	"&;INFORMATION!@Zum Tanken w\344hle das;TANKEN-Icon;aus dem Pause-Men\374."
	"&;EINSATZZIEL!@Es gibt nur einen;Weg hinein.@Du mu\337t einen Weg;finden, den Fels;zu bewegen.@Es liegt ein Tunnel;am Ende der Stra\337e!"
	"%;INFORMATION!@Ich orte zwei gro\337e;Statuen am;\366stlichsten Punkt ...@... dieser Landmasse.;Sie scheinen innen;hohl zu sein."
	"%;INFORMATION!@Die Stra\337e zur;Windm\374hle ist blockiert.@Zum R\344umen brauchst;Du etwas St\344rkeres als;Dynamit.@Such den Milit\344r-;Vorposten in der N\344he."
	"%;INFORMATION!@Die Schleuse mu\337 wohl;manuell ge\366ffnet werden.@Vielleicht kann Dir ein;Einwohner helfen."
	"&;INFORMATION!@Es liegt ein Kloster;auf der anderen;Seite der Br\374cke.@Es hat vielleicht einige;Informationen \374ber;diese Gegend."
	"&;WARNUNG!@Diese Gegend wimmelt;nur so von Aliens!@Sei leise!;Und beeil Dich!"
	"%;EINSATZZIEL!@Der Scanner hat einen;\374berschwemmten ...@... Tempel in der Lagune;dieser Gegend entdeckt.@Ein Bootshaus ist;s\374d\366stlich von hier."
	"%;INFORMATION!@Nun gut, das mit der;Br\374cke hat sich erledigt.@Warte ...;Ich glaube die;Scanner sind defekt.@Ich empfange ZWEI;Signale Deiner;Bio-R\374stung."
	"%;EINSATZZIEL!@Nord\366stlich dieser Gegend;liegt ein Flugfeld. Finde;einen Wagen, und ...@... mach Dich auf die;direkte Route zum;Alien-Prozessor."
	"&;WARNUNG!@Die gestarteten;Aliens kommen;stromaufw\344rts auf ...@... Kollisionskurs mit;einer Br\374cke und;einem Fl\374chtlingszug.@Fliege s\374d\366stlich am;Flu\337 entlang und;zerst\366re die Aliens!"
	"%;INFORMATION!@Du hast viele Leben;gerettet. Gut gemacht!@Aber konzentriere Dich.;Wir haben noch jede;Menge Arbeit vor uns."
	"&;EINSATZZIEL!@Nun hast Du Zugang;zum Barrikaden-;Generator.@Begib Dich;sofort dorthin."
	"%;EINSATZZIEL!@Du mu\337t jetzt nur noch;den Alien-Prozessor;zerst\366ren.@Ich schlage vor, ein;Flugzeug zu nehmen@Denk daran: Du;kriegst hier immer;wieder ein neues.@Und los!"
	"&;WARNUNG!@Versuch nicht, zum;Tempel zu schwimmen.@Das Gewicht Deiner;Bio-R\374stung w\374rde;Dich herunterziehen."
	"&;EINSATZZIEL!@Daf\374r ist jetzt;wirklich keine Zeit!@Eine weitere Angriffswelle;f\344llt \374ber den Vorort;Pollstura her.@Dein erstes Ziel;ist das Retten der;Bev\366lkerung - na los!"
	"&;WARNUNG!@ZU SP\304T!@Die Aliens haben genug;genetisches Material, um;sich fortzupflanzen!@Mach da\337 Du da raus;kommst! SCHNELL!"
	"&;ACHTUNG!@Das ist weit genug.;Die Blockade kann von;hier zerst\366rt werden."
	"%;INFORMATION!@Nur ein Boot kann;Dich zum Alien-;Prozessor bringen.@Vielleicht findest Du;welche im Westen auf;den Flu\337armen."
	"&;Als erstes der Start ...@Halte den A-KNOPF;gedr\374ckt und zieh ...@... den ANALOG-;STICK zur\374ck.@In der Luft beweg' ihn;zum Lenken nach;links und rechts.@Zum SINKEN dr\374ck';ihn vor, zum STEIGEN;zieh ihn zur\374ck.@Und Los!"
	"&Um das Training zu;beenden, zerst\366re die;6 Ballons rund ...@... ums Flugfeld.;Dann lande das Flugzeug.;Sei vorsichtig, da\337 ...@... Du nicht;viel zu steil;landest!"
	"&Flieg nicht zu weit;vom Flugfeld weg.@Ich drehe das;Flugzeug. Folg mir!"
	"&H\374bsche Show!;Versuch zu landen, aber;komm nicht zu steil rein!"
	"&Neue Flugzeuge stehen;Dir an den Hangart\374ren;zur Verf\374gung."
	"&Begib Dich;zum Festland."
	"&Untersuche die;Gegend entlang;der Hauptstra\337e."
	"&Erlange Zugang zu der;Gegend 'Roter Berg'."
	"&Orte die Quelle;des Notsignals."
	"&Orte Energie-Schwankungen;im Vorort Pollustra.;Sofortige Untersuchung."
	"&Betritt den Hangar;in der Nachbarschaft."
	"&Zerst\366re den Prozessor;und durchschreite das;Barrikaden-Portal."
	"&Sammle Hintergrund-;Information \374ber;diese Gegend."
	"&Begib Dich;zu der s\374dlichen;Landmasse."
	"&Boote in der;N\344he gesichtet."
	"&Hol das Rad von;der Schleuse f\374r;die Windm\374hle."
	"&Zerst\366re den Prozessor;und durchschreite das;Barrikaden-Portal."
	"&Nimm die Br\374cke;als Abk\374rzung zum;Prozessor."
	"&Versuch den Tunnel;zu durchqueren."
	"&Flugzeuge in der;Umgebung geortet."
	"&Hindere aufgestiegene;Aliens am Zerst\366ren;der Br\374cke."
	"&Zerst\366re den Prozessor;und durchschreite das;Barrikaden-Portal."
	"&Zerst\366re Barrikaden-;Generator zum Befreien;dieser Region."
	"^65M\366chtest Du das;Spiel speichern?"
	"&Lauf' auf ein;Fahrzeug zu;und dr\374ck den@C-KNOPF UNTEN,;um es zu steuern."
	"&Um die;Speicherfunktion zu;nutzen, mu\337t Du die@Boje ber\374hren und;den A-Knopf;dr\374cken."
	".";
u16 greeceCommsOffsetsGerman[0x80] = { // new (src: EXE, high)
	0x0000, 0x00DD, 0x0141, 0x01D4, 0x028D, 0x030A, 0x0372, 0x0479,
	0x04C5, 0x0508, 0x058B, 0x0605, 0x0698, 0x06FF, 0x077E, 0x07CB,
	0x085A, 0x08F3, 0x0983, 0x0A3A, 0x0AB5, 0x0B0C, 0x0BB5, 0x0C21,
	0x0CCE, 0x0D4B, 0x0D95, 0x0E12, 0x0EEC, 0x0F8F, 0x0FD7, 0x1017,
	0x1053, 0x106C, 0x109B, 0x10C6, 0x10E6, 0x112D, 0x1156, 0x1196,
	0x11C9, 0x11F0, 0x120D, 0x123D, 0x127D, 0x12AA, 0x12CD, 0x12F0,
	0x1326, 0x1366, 0x13A1, 0x13C4, 0x140D, 0x1463, 0x1464, 0x0000,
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
