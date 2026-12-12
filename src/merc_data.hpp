// merc_data.hpp - mercenaries (Heroes Mode): names, affinity levels and the bar talks.
// A mercenary is one of the other 11 heroes. You can hire up to MERC_MAX at a campfire.
// Winning a run with one gives affinity points; the bar (opened by the first such win)
// lets you talk to them. Talks are written in the four languages right here.
#pragma once
#include "data.hpp"

constexpr int BAR_DRINK_GOLD = 10;     // a drink at the bar: taken from the next run's starting gold, gives one potion
constexpr int MERC_MAX = 2;            // hired at the same time
const sf::Vector2f MERC_STAGE_POS[MERC_MAX] = {{62.f, 234.f}, {132.f, 266.f}};   // where they stand in battle
constexpr int MERC_OFFER_PCT = 40;     // chance that a campfire has a mercenary resting by it
// (an enemy now picks its target with pickFoeAim; there is no random chance any more)
constexpr int MERC_LEVELS = 10;        // affinity levels (bonuses); every even level opens a talk
constexpr int MERC_TALKS = 5;          // talks per hero
constexpr int MERC_WIN_POINTS = 2;     // affinity for a won run with the mercenary
constexpr int MERC_TALK_POINTS = 1;    // affinity for reading a new talk the first time
// Points needed to reach affinity level 1..10 (levels 1-5 are the original ones, so older profiles keep their bonuses).
constexpr int MERC_LEVEL_POINTS[MERC_LEVELS] = {2, 4, 6, 9, 12, 16, 20, 25, 31, 38};
// Affinity level that opens talk 1..5.
constexpr int MERC_TALK_LEVEL[MERC_TALKS] = {2, 4, 6, 8, 10};
constexpr int BAR_GIFT_COST = 40;      // fund gold for a gift to a mercenary at the bar
constexpr int BAR_GIFT_POINTS = 2;     // affinity points a gift gives (once per hero per visit)
constexpr int BAR_GIFT_MAX_POINTS = 20;   // gifts alone get a hero to affinity 6 (MERC_LEVEL_POINTS[5])
const char* const BAR_GIFTS[4] = {"a whetstone", "a worn book", "a lucky charm", "a bottle of good wine"};   // by hero number mod 4
constexpr int BAR_FUND_PCT = 20;       // share of the gold left at the end of a run that goes to the tavern fund
constexpr int BAR_LEVELS = 4;          // tavern levels
constexpr int BAR_LEVEL_COST[BAR_LEVELS] = {0, 300, 700, 1200};   // fund gold to reach level 1..4

const sf::FloatRect MERC_STRIP(48.f, 424.f, 704.f, 62.f);       // campfire: the mercenary offer
const sf::FloatRect MERC_HIRE_BTN(580.f, 436.f, 160.f, 38.f);

struct Merc {
    int cls = -1;        // ClassType, -1 = empty, -2 = Tamer pet
    int petKind = -1;    // EnemyKind index for a tamed Slime, Bat, Skeleton or Lizard
    bool petAwakened = false;
    int hp = 0;          // current HP (maxHp follows the hero's level)
    bool down = false;   // fallen in a fight; gets up at the next campfire rest
    int cd = 0;          // rounds until the next skill
    bool isPet() const { return cls == -2 && petKind >= 0 && petKind < 4; }
    bool occupied() const { return cls >= 0 || isPet(); }
};

inline int mercLevel(int points) {
    int lvl = 0;
    for (int i = 0; i < MERC_LEVELS; ++i) if (points >= MERC_LEVEL_POINTS[i]) lvl = i + 1;
    return lvl;
}

// One line per talk: 0 = the first (affinity 1), 2 = the third (affinity 3), 4 = the fifth (affinity 5).
// Talks 2 and 4 (affinity 2 and 4) are shared and use the name of the mercenary.
struct MercLore {
    const char* name;
    const char* talk[3][LANG_COUNT];   // [origin, dream, secret][en, es, pt, fr]
};

const MercLore MERC_LORE[ORIGINAL_CLASS_COUNT] = {
    {"Roland", {
        {"I was a guard at a gate nobody attacked. One day I got bored and walked in.",
         "Yo vigilaba una puerta que nadie atacaba. Un día me aburrí y entré.",
         "Eu guardava um portão que ninguém atacava. Um dia me entediei e entrei.",
         "Je gardais une porte que personne n'attaquait. Un jour, je me suis ennuyé et je suis entré."},
        {"I want a quiet house with a big door. One that I never have to guard.",
         "Quiero una casa tranquila con una puerta grande. Una que nunca tenga que vigilar.",
         "Quero uma casa tranquila com uma porta grande. Uma que eu nunca precise vigiar.",
         "Je veux une maison calme avec une grande porte. Une que je n'aurai jamais à garder."},
        {"The gate I guarded was this dungeon's. I let the first monster through. I came back to fix it.",
         "La puerta que vigilaba era la de esta mazmorra. Dejé pasar al primer monstruo. Volví a arreglarlo.",
         "O portão que eu guardava era o desta masmorra. Deixei o primeiro monstro passar. Voltei para consertar.",
         "La porte que je gardais était celle de ce donjon. J'ai laissé passer le premier monstre. Je suis revenu réparer ça."}}},
    {"Elowen", {
        {"I learned the bow from my grandmother, who never missed. I miss only when I am nervous.",
         "Aprendí el arco de mi abuela, que nunca fallaba. Yo solo fallo cuando estoy nerviosa.",
         "Aprendi o arco com minha avó, que nunca errava. Eu só erro quando estou nervosa.",
         "J'ai appris l'arc avec ma grand-mère, qui ne ratait jamais. Je rate seulement quand je suis nerveuse."},
        {"I dream of one perfect shot, from the top of a tower, with no enemy at all. Just for fun.",
         "Sueño con un tiro perfecto desde lo alto de una torre, sin ningún enemigo. Solo por diversión.",
         "Sonho com um tiro perfeito do alto de uma torre, sem nenhum inimigo. Só por diversão.",
         "Je rêve d'un tir parfait depuis le haut d'une tour, sans aucun ennemi. Juste pour le plaisir."},
        {"My grandmother's last arrow is still somewhere in here. I will not leave without it.",
         "La última flecha de mi abuela sigue por aquí. No me iré sin ella.",
         "A última flecha da minha avó ainda está por aqui. Não vou embora sem ela.",
         "La dernière flèche de ma grand-mère est encore quelque part ici. Je ne partirai pas sans elle."}}},
    {"Brakka", {
        {"They called me too loud for the army, so I became my own army.",
         "Decían que era demasiado ruidosa para el ejército, así que me hice mi propio ejército.",
         "Diziam que eu era barulhenta demais para o exército, então virei meu próprio exército.",
         "On disait que j'étais trop bruyante pour l'armée, alors je suis devenue ma propre armée."},
        {"One day I want to win a fight without shouting. I am practising. It is going badly.",
         "Algún día quiero ganar una pelea sin gritar. Estoy practicando. Va mal.",
         "Um dia quero vencer uma luta sem gritar. Estou praticando. Está indo mal.",
         "Un jour, je veux gagner un combat sans crier. Je m'entraîne. Ça va mal."},
        {"The rage is not mine. It sleeps in my axe. Sometimes I am afraid to put it down.",
         "La furia no es mía. Duerme en mi hacha. A veces me da miedo soltarla.",
         "A fúria não é minha. Ela dorme no meu machado. Às vezes tenho medo de largá-lo.",
         "La rage n'est pas à moi. Elle dort dans ma hache. Parfois j'ai peur de la poser."}}},
    {"Isolde", {
        {"I was thrown out of the academy for fixing the headmaster's spell. It was wrong. He still is angry.",
         "Me echaron de la academia por corregir el hechizo del director. Estaba mal. Sigue enfadado.",
         "Fui expulsa da academia por corrigir o feitiço do diretor. Estava errado. Ele ainda está bravo.",
         "J'ai été renvoyée de l'académie pour avoir corrigé le sort du directeur. Il était faux. Il est toujours fâché."},
        {"I want to write the book of every spell, with the mistakes left in on purpose.",
         "Quiero escribir el libro de todos los hechizos, con los errores a propósito.",
         "Quero escrever o livro de todos os feitiços, com os erros de propósito.",
         "Je veux écrire le livre de tous les sorts, avec les erreurs laissées exprès."},
        {"The deepest spell in this place is one I wrote as a student. I came to take it back.",
         "El hechizo más profundo de este lugar lo escribí yo de estudiante. Vine a recuperarlo.",
         "O feitiço mais profundo deste lugar fui eu que escrevi como estudante. Vim buscá-lo de volta.",
         "Le sort le plus profond de cet endroit, je l'ai écrit étudiante. Je suis venue le reprendre."}}},
    {"Vex", {
        {"I do not steal. I move things to where they will be happier. Mostly to my pockets.",
         "Yo no robo. Cambio las cosas de sitio para que sean más felices. Casi siempre a mis bolsillos.",
         "Eu não roubo. Mudo as coisas de lugar para elas ficarem mais felizes. Quase sempre para os meus bolsos.",
         "Je ne vole pas. Je déplace les choses là où elles seront plus heureuses. Surtout dans mes poches."},
        {"One day I will own the one lock I could never open. Then I can finally stop.",
         "Algún día tendré la única cerradura que nunca pude abrir. Entonces podré parar.",
         "Um dia terei a única fechadura que nunca consegui abrir. Aí poderei parar.",
         "Un jour, j'aurai la seule serrure que je n'ai jamais pu ouvrir. Alors je pourrai enfin arrêter."},
        {"I once took a ring from a dead king. It is the reason I keep coming back here.",
         "Una vez le quité un anillo a un rey muerto. Por eso sigo volviendo aquí.",
         "Uma vez tirei um anel de um rei morto. É por isso que continuo voltando aqui.",
         "Un jour, j'ai pris une bague à un roi mort. C'est la raison pour laquelle je reviens toujours ici."}}},
    {"Aldric", {
        {"I swore an oath to protect the weak. Then I met the weak. They are not weak. Just tired.",
         "Juré proteger a los débiles. Luego los conocí. No son débiles. Solo están cansados.",
         "Jurei proteger os fracos. Depois os conheci. Eles não são fracos. Só estão cansados.",
         "J'ai juré de protéger les faibles. Puis je les ai rencontrés. Ils ne sont pas faibles. Juste fatigués."},
        {"I want to build a small chapel with no sermons. Only a bench and a window.",
         "Quiero construir una capilla pequeña sin sermones. Solo un banco y una ventana.",
         "Quero construir uma capela pequena sem sermões. Só um banco e uma janela.",
         "Je veux bâtir une petite chapelle sans sermons. Seulement un banc et une fenêtre."},
        {"My order is gone. I wear the armour so that someone remembers what it stood for.",
         "Mi orden ya no existe. Llevo la armadura para que alguien recuerde lo que significaba.",
         "Minha ordem acabou. Uso a armadura para que alguém lembre o que ela significava.",
         "Mon ordre n'existe plus. Je porte l'armure pour que quelqu'un se souvienne de ce qu'elle voulait dire."}}},
    {"Kenji", {
        {"A master once told me to sheathe my sword and listen. I am still listening.",
         "Un maestro me dijo que envainara la espada y escuchara. Sigo escuchando.",
         "Um mestre me disse para embainhar a espada e escutar. Ainda estou escutando.",
         "Un maître m'a dit de rengainer mon sabre et d'écouter. J'écoute encore."},
        {"I want to cut one thing perfectly: a single leaf, falling, at dawn.",
         "Quiero cortar una sola cosa a la perfección: una hoja que cae al amanecer.",
         "Quero cortar uma única coisa com perfeição: uma folha caindo ao amanhecer.",
         "Je veux couper une seule chose à la perfection : une feuille qui tombe à l'aube."},
        {"I was sent to bring back my master's sword. I found it. I cannot make myself lift it.",
         "Me enviaron a traer la espada de mi maestro. La encontré. No puedo obligarme a levantarla.",
         "Fui enviado para trazer a espada do meu mestre. Eu a encontrei. Não consigo me obrigar a erguê-la.",
         "On m'a envoyé rapporter le sabre de mon maître. Je l'ai trouvé. Je ne peux pas me résoudre à le lever."}}},
    {"Sorin", {
        {"I fight from far enough that I never have to hear what they say. It helps.",
         "Peleo desde lo bastante lejos para no oír lo que dicen. Ayuda.",
         "Luto de longe o bastante para nunca ouvir o que eles dizem. Ajuda.",
         "Je combats d'assez loin pour ne jamais entendre ce qu'ils disent. Ça aide."},
        {"I would like a friend who is taller than me. It is harder than it sounds.",
         "Me gustaría un amigo más alto que yo. Es más difícil de lo que parece.",
         "Eu gostaria de um amigo mais alto que eu. É mais difícil do que parece.",
         "J'aimerais un ami plus grand que moi. C'est plus dur qu'il n'y paraît."},
        {"My spear was a gift from a dragon. Do not ask me what I gave in return.",
         "Mi lanza fue un regalo de un dragón. No me preguntes qué di a cambio.",
         "Minha lança foi um presente de um dragão. Não me pergunte o que dei em troca.",
         "Ma lance est un cadeau d'un dragon. Ne me demande pas ce que j'ai donné en échange."}}},
    {"Thalia", {
        {"Sword or spell? I asked myself that for years. Then I noticed I was doing both anyway.",
         "¿Espada o hechizo? Me lo pregunté durante años. Luego noté que ya hacía las dos cosas.",
         "Espada ou feitiço? Me perguntei isso por anos. Depois notei que já fazia as duas coisas.",
         "Épée ou sort ? Je me le suis demandé pendant des années. Puis j'ai remarqué que je faisais déjà les deux."},
        {"I want to teach someone who does not fit in either school. They are everywhere.",
         "Quiero enseñar a alguien que no encaje en ninguna escuela. Hay muchos.",
         "Quero ensinar alguém que não se encaixe em nenhuma escola. Há muitos.",
         "Je veux enseigner à quelqu'un qui n'entre dans aucune école. Il y en a partout."},
        {"Both schools forbade what I do. That is why I am good at it.",
         "Las dos escuelas prohibían lo que hago. Por eso se me da bien.",
         "As duas escolas proibiam o que eu faço. Por isso sou boa nisso.",
         "Les deux écoles interdisaient ce que je fais. C'est pour ça que je suis douée."}}},
    {"Mei", {
        {"I use no weapon because I once dropped one on my own foot. Fists cannot be dropped.",
         "No uso arma porque una vez se me cayó en el pie. Los puños no se caen.",
         "Não uso arma porque uma vez deixei uma cair no meu próprio pé. Punhos não caem.",
         "Je n'utilise pas d'arme parce que j'en ai déjà laissé tomber une sur mon pied. Les poings ne tombent pas."},
        {"I want to open a tea house where the only rule is: no fighting. I will enforce it.",
         "Quiero abrir una casa de té donde la única regla sea: nada de peleas. Yo la haré cumplir.",
         "Quero abrir uma casa de chá onde a única regra seja: sem brigas. Eu mesma vou cobrar.",
         "Je veux ouvrir une maison de thé dont l'unique règle est : pas de bagarre. Je la ferai respecter."},
        {"My teacher is somewhere below. He taught me everything except how to forgive him.",
         "Mi maestro está en algún lugar de abajo. Me enseñó todo menos a perdonarlo.",
         "Meu mestre está em algum lugar lá embaixo. Ele me ensinou tudo, menos a perdoá-lo.",
         "Mon maître est quelque part en bas. Il m'a tout appris sauf à lui pardonner."}}},
    {"Morrigan", {
        {"The dead are better listeners than the living. They also complain less.",
         "Los muertos escuchan mejor que los vivos. Y se quejan menos.",
         "Os mortos escutam melhor que os vivos. E reclamam menos.",
         "Les morts écoutent mieux que les vivants. Ils se plaignent aussi moins."},
        {"I would like to raise one thing that stays happy. A dog, maybe. A skeleton dog.",
         "Me gustaría criar algo que se quede feliz. Un perro, quizá. Un perro esqueleto.",
         "Gostaria de criar algo que fique feliz. Um cachorro, talvez. Um cachorro esqueleto.",
         "J'aimerais élever quelque chose qui reste heureux. Un chien, peut-être. Un chien squelette."},
        {"I never bring back anyone I loved. It is the one rule I never broke. Yet.",
         "Nunca devuelvo a nadie que amé. Es la única regla que nunca rompí. Todavía.",
         "Eu nunca trago de volta ninguém que amei. É a única regra que nunca quebrei. Ainda.",
         "Je ne ramène jamais personne que j'ai aimé. C'est la seule règle que je n'ai jamais brisée. Pas encore."}}},
    {"Borin", {
        {"I carve runes the way other people hum. If you hear tapping, that is me thinking.",
         "Tallo runas como otros tararean. Si oyes golpecitos, soy yo pensando.",
         "Eu entalho runas como os outros cantarolam. Se ouvir batidinhas, sou eu pensando.",
         "Je grave des runes comme d'autres fredonnent. Si tu entends des tapotements, c'est moi qui réfléchis."},
        {"I want to forge one door that opens only for those who need it.",
         "Quiero forjar una puerta que solo se abra para quien la necesite.",
         "Quero forjar uma porta que só abra para quem precisar dela.",
         "Je veux forger une porte qui ne s'ouvre que pour ceux qui en ont besoin."},
        {"A rune I carved long ago is holding this whole dungeon shut. If I stop, it opens.",
         "Una runa que tallé hace mucho mantiene cerrada toda esta mazmorra. Si paro, se abre.",
         "Uma runa que entalhei há muito tempo mantém toda esta masmorra fechada. Se eu parar, ela abre.",
         "Une rune que j'ai gravée il y a longtemps garde tout ce donjon fermé. Si je m'arrête, il s'ouvre."}}},
};

// The shared talks (affinity 2 and 4). {0} is the mercenary's name.
const char* const MERC_SHARED_TALK[2][LANG_COUNT] = {
    {"We have shared a fire and a few lucky escapes, {0} says. Fight beside me and I will stay sharp.",
     "Hemos compartido fuego y unos cuantos escapes por suerte, dice {0}. Lucha a mi lado y me mantendré alerta.",
     "Dividimos uma fogueira e algumas fugas de sorte, diz {0}. Lute ao meu lado e eu me manterei afiado.",
     "On a partagé un feu et quelques fuites chanceuses, dit {0}. Combats à mes côtés et je resterai vif."},
    {"Funny, {0} says. I used to work alone. Now I look for you in the dark first. Let me show you a trick.",
     "Qué curioso, dice {0}. Antes trabajaba solo. Ahora te busco primero en la oscuridad. Déjame enseñarte un truco.",
     "Engraçado, diz {0}. Eu trabalhava sozinho. Agora procuro você primeiro no escuro. Deixe-me mostrar um truque.",
     "Drôle, dit {0}. Je travaillais seul. Maintenant, je te cherche d'abord dans le noir. Laisse-moi te montrer une astuce."},
};

// What each affinity level gives when you hire the mercenary (see Game::mercStats).
// 1: +3% HP, 2: +3% attack, 3: skill ready 1 round sooner, 4: +5% HP and attack,
// 5: another +5% HP and attack, plus the gear upgrade and awakening (coming with the bar upgrades).
