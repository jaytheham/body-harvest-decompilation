#include <ultra64.h>
#include "common.h"

// The Comet comms texts, one block per language: the text, then a table of u16
// offsets to the start of each message. The loader copies the chosen language's text and offsets to
// commsMessages and commsDialogueOffsets (loader.c, "comms_dialogue").
// ';' ends a line; '@', '&', '%' and '^' are in-game markup.

char cometCommsTextEnglish[0x1800] = // new (src: EXE, high)
	"&MISSION DIRECTIVE :;Locate and rescue;mistress Daisy.@WARNING !;Enormous alien;presence detected."
	"&HELP ME !;I managed to escape;but I need your help !@I'm broadcasting my;position. It should;appear on your map.@Help me Adam !;You're my;ONLY HOPE !"
	"&;SENTIMENTAL FOOL !@You have fallen into;my trap ! The girl is;still our prisoner...@And you are about to;experience my wrath...;DESTROY HIM !"
	"&My sensors detect;a humanoid life-form.;It could be DAISY !@ALERT !;Sensors show life;signs fading RAPIDLY !@Proceed to the;Alien City;at once !"
	"&Have you come to;save the girl ?;Weak minded FOOL !@The HIVEMIND has told;me to take care of you;personally.@I'm going to enjoy;killing you.;BROTHER."
	"&How could you do this ?;We are of the same flesh.;Your blood gave me life.@To kill me;would be to;kill yourself."
	"&The Comet is on a;collision course;with the Earth !@When it strikes,;it'll ANNIHILATE;the entire planet !@Destroy all of;the Engines to;knock it off course !@I'll stay in the Alpha;Tank and man the ;scanners. Let's ROLL !"
	"&Good work ! Now;head for the Central;Command Tower.@Looks like we'll;get a crack at the;Hivemind !@But be careful.;I have a VERY BAD;feeling about this..."
	"&YEEE-HAH !;That was a close;one Flyboy !@Get to the Central;Command Tower and;kill the Hivemind.@And hop to it,;we haven't got;all day !"
	"&We have to get;clear of the;Alien City NOW !@The core of the;Comet is going;critical...@We have FIVE;minutes to reach;a safe distance."
	"&Leaving so soon ?;No, my Brother.;I DON'T THINK SO.@My Masters built me;to be superior to;you in every way.@NO-ONE GETS;OUT OF;HERE ALIVE !"
	"&We learned much;from playing with;the girl...@A shame she didn't;survive the experience !;HA HA HA !"
	"&You cannot;defeat me !;I AM YOU !@But I am stronger !;I am not deluded;by sentiment...@As you shall SEE !"
	"&No ! NO !;This cannot be.;I cannot be beaten !@If you strike me down;brother, I shall;become more...@...powerful than;you can POSSIBLY;imagine."
	"&The bugs have set their;Comet on a collision;course with Earth.@Destroy the four;Thruster Engines or;the Earth is doomed !@I'm staying put in;Alpha Tank.;MOVE IT !"
	"&"
	"&Poor FOOL.;Only now, at the end;do you understand.@Killing the Hivemind;made me heir to;its POWER !@And now you will;feel its;FULL EXTENT !"
	"&He's changed back !;Finish him NOW before;he regains his power !"
	"&How can this be ?;How could you;do this to ME ?@I was cloned from;a drop of your blood.;I am your BROTHER !@To kill me would be;to kill part of YOURSELF.;Don't be a fool..."
	"^65Do you want to save;your progress?"
	"&Unused 7"
	"&Unused 8"
	"&Unused 9"
	"&Unused 10"
	"&Unused 11"
	"&Unused 12"
	"&Unused 13"
	"&Unused 14"
	"&Unused 15"
	"&Unused 16"
	"&Unused 17"
	"&Unused 18"
	"&Unused 19"
	"&Unused 20"
	"&Unused 21"
	"&Unused 22"
	"&Unused 23"
	"&Unused 24"
	"&Unused 25"
	"&All Alien life-forms;must be destroyed.;I recommend caution."
	"&Daisy's distress;signal was coming;from here."
	"&The Bugs must;be holding Daisy;in their City."
	"&Detecting faint;humanoid life signs;from this building !"
	"&You must knock out the;Thruster Engines to stop;Earth's destruction."
	"&Proceed to the;Central Command Tower;and kill the Hivemind."
	"&Well done. Now I;recommend we GET;OUT OF HERE !"
	"&Unused 32"
	"&Unused 33"
	"&Unused 34"
	"&Unused 35"
	"&Unused 36"
	"&Unused 37"
	"&Unused 38"
	"&Unused 39"
	"&Unused 40"
	"&Unused 41"
	"&Unused 42"
	"&Unused 43"
	"&Unused 44"
	"&Unused 45"
	"&Unused 46"
	"&Unused 47"
	"&Unused 48"
	".";
u16 cometCommsOffsetsEnglish[0x80] = { // new (src: EXE, high)
	0x0000, 0x0062, 0x00F8, 0x0187, 0x0218, 0x02AE, 0x031F, 0x03FD,
	0x0498, 0x0521, 0x05A8, 0x0634, 0x0699, 0x0703, 0x0793, 0x0837,
	0x0838, 0x08C4, 0x0905, 0x09B2, 0x09D7, 0x09E0, 0x09E9, 0x09F2,
	0x09FC, 0x0A06, 0x0A10, 0x0A1A, 0x0A24, 0x0A2E, 0x0A38, 0x0A42,
	0x0A4C, 0x0A56, 0x0A60, 0x0A6A, 0x0A74, 0x0A7E, 0x0A88, 0x0A92,
	0x0ACF, 0x0AFD, 0x0B2B, 0x0B64, 0x0BA9, 0x0BE5, 0x0C15, 0x0C1F,
	0x0C29, 0x0C33, 0x0C3D, 0x0C47, 0x0C51, 0x0C5B, 0x0C65, 0x0C6F,
	0x0C79, 0x0C83, 0x0C8D, 0x0C97, 0x0CA1, 0x0CAB, 0x0CB5, 0x0CBF,
	0x0CC0, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

char cometCommsTextFrench[0x1800] = // new (src: EXE, high)
	"&BRIEFING DE MISSION:;Trouver et sauver le;lieutenant Daisy.@DANGER!;Pr\351sence massive;d'extra-terrestres"
	"&AU SECOURS!;J'ai r\351ussi \340 m'enfuir;mais j'ai besoin d'aide!@Je te transmets ma;position. Elle devrait;appara\356tre sur ta carte.@Fais vite! Tu es mon;seul espoir de survie!"
	"&;ABRUTI AU GRAND COEUR!@Comment as-tu pu croire;que Daisy pourrait ;m'\351chapper?@D\351sormais, Tu n'as plus;aucune chance.;ABATTEZ-LE!"
	"&ATTENTION :;Mes capteurs d\351tectent;une pr\351sence humano\357de.@C'est peut-\352tre Daisy.@ALERTE! Les capteurs;indiquent que la forme;de vie dispara\356t.@Acc\351dez \340 la cit\351;extra-terrestre dans;les plus brefs d\351lais."
	"&Pauvre demeur\351!;Tu es venu sauver la;demoiselle en d\351tresse?@Rien ne pourra me faire;plus plaisir que ta mort;mon fr\350re."
	"&Comment peux-tu faire \347a;\340 un des tiens? Je suis;ta chair et ton sang...@Me tuer, serait ;signer ta propre mort."
	"&Cette com\350te va;s'abattre sur la terre!@Vite! D\351truis les;moteurs!"
	"&Beau travail. Maintenant;dirige-toi vers la tour;de contr\364le centrale.@On devrait pouvoir;affronter l'Hexapode;finalement.@Mais prends garde,;cet endroit ne me dit ;rien qui vaille..."
	"&;Tu as failli y passer...@Acc\350de \340 la tour de;contr\364le et \351limine;l'Hexapode."
	"&Nous devons quitter;cette ville au plus;vite!@Le coeur de la com\350te;ne tiendra pas plus;longtemps...@Nous avons CINQ;minutes pour nous ;mettre \340 l'abri."
	"&Tu veux d\351j\340 partir?;MAUVAISE IDEE.@PERSONNE NE ;QUITTERA CET;ENDROIT VIVANT!"
	"&Notre petit jeu avec;cette fille a \351t\351 tr\350s;instructif...@Dommage qu'elle n'ait;pas surv\351cu \340 ;l'exp\351rience. HA HA !@"
	"&Tu ne peux pas me;battre! JE SUIS TOI!@Sauf, que je suis ;plus fort. Moi, mes;sentiments ne sont@pas mes ennemis... ;Et tu vas en avoir;la preuve!"
	"&NON! C'est;impossible, je suis;invincible!@Frappe-moi, mon fr\350re, ;pour que j'augmente;mon pouvoir...@Je serai plus puissant;que tu ne pourras;jamais l'imaginer."
	"&La com\350te a \351t\351 ;programm\351e pour;entrer en collision@avec la Terre. D\351truis;les 4 propulseurs pour;sauver notre plan\350te.@Je reste dans le;tank Alpha. Fais;vite!"
	"&"
	"&Oh, pauvre cr\351tin.;Tu commences \340;peine \340 comprendre.@En \351liminant;l'Hexapode, tu as ;transf\351r\351 ses pouvoirs@sur moi! Tu vas ;maintenant r\351aliser;ton erreur..."
	"&Il s'est modifi\351!;Ach\350ve-le avant qu'il;retrouve ses pouvoirs."
	"&Comment est-ce;possible? Comment;as-tu pu me faire \347a?@Je suis n\351 d'une goutte;de ton sang. Je suis;ton FRERE! En@me tuant, tu \351limineras;une partie de toi-m\352me.;Ne sois pas stupide."
	"^65Enregistrer votre;progression?"
	"&Unused 7"
	"&Unused 8"
	"&Unused 9"
	"&Unused 10"
	"&Unused 11"
	"&Unused 12"
	"&Unused 13"
	"&Unused 14"
	"&Unused 15"
	"&Unused 16"
	"&Unused 17"
	"&Unused 18"
	"&Unused 19"
	"&Unused 20"
	"&Unused 21"
	"&Unused 22"
	"&Unused 23"
	"&Unused 24"
	"&Unused 25"
	"&La forme de vie;extra-terrestre doit;\352tre \351limin\351e. "
	"&Le signal de d\351tresse;de Daisy provenait de;cet endroit."
	"&Les extra-terrestres;doivent retenir Daisy;prisonni\350re en ville."
	"&Faible signal de vie;humano\357de provenant;de ce b\342timent."
	"&Vous devez d\351truire les;propulseurs pour \351viter;la collision."
	"&Rejoignez la tour de;contr\364le centrale et;tuez l'Hexapode."
	"&Bien jou\351. Maintenant;je vous conseille de;filer au plus vite!"
	"&Unused 32"
	"&Unused 33"
	"&Unused 34"
	"&Unused 35"
	"&Unused 36"
	"&Unused 37"
	"&Unused 38"
	"&Unused 39"
	"&Unused 40"
	"&Unused 41"
	"&Unused 42"
	"&Unused 43"
	"&Unused 44"
	"&Unused 45"
	"&Unused 46"
	"&Unused 47"
	"&Unused 48"
	".@";
u16 cometCommsOffsetsFrench[0x80] = { // new (src: EXE, high)
	0x0000, 0x0068, 0x0113, 0x0196, 0x0264, 0x02DD, 0x034E, 0x0391,
	0x0449, 0x0497, 0x0530, 0x057E, 0x05F4, 0x0687, 0x0729, 0x07CA,
	0x07CB, 0x086B, 0x08AA, 0x0961, 0x0982, 0x098B, 0x0994, 0x099D,
	0x09A7, 0x09B1, 0x09BB, 0x09C5, 0x09CF, 0x09D9, 0x09E3, 0x09ED,
	0x09F7, 0x0A01, 0x0A0B, 0x0A15, 0x0A1F, 0x0A29, 0x0A33, 0x0A3D,
	0x0A72, 0x0AAB, 0x0AEC, 0x0B25, 0x0B63, 0x0B9E, 0x0BDD, 0x0BE7,
	0x0BF1, 0x0BFB, 0x0C05, 0x0C0F, 0x0C19, 0x0C23, 0x0C2D, 0x0C37,
	0x0C41, 0x0C4B, 0x0C55, 0x0C5F, 0x0C69, 0x0C73, 0x0C7D, 0x0C87,
	0x0C89, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

char cometCommsTextGerman[0x1800] = // new (src: EXE, high)
	"&EINSATZZIEL:;Finde und rette;die gute Daisy.@WARNUNG!;Verst\344rkte;Alienpr\344senz."
	"&HILF MIR!;Ich konnte fliehen,;brauche Deine Hilfe!@Ich sende Dir meine;Position. Sie sollte auf;der Karte erscheinen.@Schnell! Du bist meine;LETZTE HOFFNUNG!"
	"&;VERLIEBTER NARR!@Wie konntest Du nur;glauben, da\337 ich sie;habe entfliehen lassen?@Jetzt bekommst Du die;Macht zu sp\374ren ...;ZERST\326RT IHN!"
	"&ACHTUNG :;Meine Sensoren orten;ein menschliches Wesen.@Es k\366nnte Daisy sein.@ACHTUNG!;Die Sensoren melden;geringe Lebensfunktionen.@Geh schnell zur;Alien-Stadt."
	"&Du kamst also, um;das M\344del zu retten ...;DUMMKOPF!@Ich freue mich;auf Deinen Tod ...;BRUDER."
	"&Wie kannst Du nur, wo;wir aus einem Fleische;sind? Dein Blut lebt in mir.@Du w\374rdest Dich dabei;selber t\366ten."
	"&Der Komet befindet;sich auf Kollisionskurs;mit der Erde!@Schnell!;Zerst\366r den Antrieb!"
	"&Gut! Jetzt begib;Dich zum zentralen;Kommandoturm.@Sieht so aus, als;k\366nnten wir den;Brainbug angreifen.@Pa\337 auf. Ich habe;ein schlechtes;Gef\374hl dabei ..."
	"&;Das war knapp ...@Geh zum zentralen;Kommandoturm und;t\366te den Brainbug."
	"&Wir m\374ssen;SOFORT aus;der Stadt!@Der Kern des Kometen;wird instabil ...@Wir haben F\334NF;Minuten, um uns;sicher zu entfernen."
	"&Du gehst schon?;ICH DENKE NICHT!@NIEMAND;GEHT LEBEND;VON HIER!"
	"&Wir haben viel von;dem M\344del lernen;k\366nnen ...@Leider hat sie das;Experiment nicht;\374berlebt. HA, HA!"
	"&Du kannst mich nicht;besiegen! Ich bin Du!@Aber ich bin st\344rker!;Ich lasse mich nicht;von Gef\374hlen lenken!@Wie Du gleich siehst!"
	"&NEIN ! Das darf;nicht sein! Ich;bin unbesiegbar!@Streck mich nieder;Bruder, und ich;werde noch viel ...@... m\344chtiger, als;Du es Dir;vorstellen kannst."
	"&Die Viecher haben;Ihren Kometen auf;Kollisionskurs gebracht.@Zerst\366r die vier;Triebwerke oder;die Erde ist erledigt!@Ich bleibe hier;drau\337en.;Mach hin!"
	"&"
	"&Du armer Verr\374ckter.;Erst jetzt bist Du;dahinter gekommen.@Du hast den Brainbug;get\366tet, und ich habe;jetzt seine MACHT!@Und jetzt wirst Du sie;zu sp\374ren bekommen!"
	"&Er mutiert wieder!;Mach ihn fertig, bevor;er Energie sammelt!"
	"&Wie kann das sein?;Wie kannst Du;MIR das antun?@Ich wurde aus Deinem;Blut geklont, ich bin;Dein Bruder!@T\366test Du mich, t\366test;Du einen Teil von Dir.;Sei kein Idiot ..."
	"^65M\366chtest Du das;Spiel speichern?"
	"&Unused 7"
	"&Unused 8"
	"&Unused 9"
	"&Unused 10"
	"&Unused 11"
	"&Unused 12"
	"&Unused 13"
	"&Unused 14"
	"&Unused 15"
	"&Unused 16"
	"&Unused 17"
	"&Unused 18"
	"&Unused 19"
	"&Unused 20"
	"&Unused 21"
	"&Unused 22"
	"&Unused 23"
	"&Unused 24"
	"&Unused 25"
	"&Die Aliens m\374ssen;vernichtet werden.;Pa\337 ja auf."
	"&Daisys;Notsignal;kam von hier."
	"&Die Aliens m\374ssen;Daisy in ihrer;Stadt festhalten."
	"&Ich empfange;schwache Lebenszeichen;aus dem Geb\344ude!"
	"&Du mu\337t den Antrieb;ausschalten, um die;Erde zu retten."
	"&Geh weiter zum zentralen;Kommandoturm und;zerst\366re den Brainbug."
	"&Sehr gut. Jetzt sollten;wir SCHNELL;HIER RAUS!"
	"&Unused 32"
	"&Unused 33"
	"&Unused 34"
	"&Unused 35"
	"&Unused 36"
	"&Unused 37"
	"&Unused 38"
	"&Unused 39"
	"&Unused 40"
	"&Unused 41"
	"&Unused 42"
	"&Unused 43"
	"&Unused 44"
	"&Unused 45"
	"&Unused 46"
	"&Unused 47"
	"&Unused 48"
	".";
u16 cometCommsOffsetsGerman[0x80] = { // new (src: EXE, high)
	0x0000, 0x004F, 0x00ED, 0x0178, 0x0219, 0x0277, 0x02E5, 0x033C,
	0x03D6, 0x041F, 0x049B, 0x04DA, 0x053F, 0x05C0, 0x0658, 0x06F0,
	0x06F1, 0x0795, 0x07D3, 0x087C, 0x089F, 0x08A8, 0x08B1, 0x08BA,
	0x08C4, 0x08CE, 0x08D8, 0x08E2, 0x08EC, 0x08F6, 0x0900, 0x090A,
	0x0914, 0x091E, 0x0928, 0x0932, 0x093C, 0x0946, 0x0950, 0x095A,
	0x098B, 0x09AA, 0x09DD, 0x0A12, 0x0A4A, 0x0A8B, 0x0ABA, 0x0AC4,
	0x0ACE, 0x0AD8, 0x0AE2, 0x0AEC, 0x0AF6, 0x0B00, 0x0B0A, 0x0B14,
	0x0B1E, 0x0B28, 0x0B32, 0x0B3C, 0x0B46, 0x0B50, 0x0B5A, 0x0B64,
	0x0B65, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};
