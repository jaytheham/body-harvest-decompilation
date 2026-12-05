#ifndef COMMON_H
#define COMMON_H

#define ABS(x) ((x)<0 ? -(x) : (x))
#define BH_ABS(x) (-(x)<(x) ? (x) : -(x))
#define ABSF(x) ((x)<0.0f ? -(x) : (x))
#define ABSD(x) ((x)<0.0 ? -(x) : (x))

// opposite of ABS
#define NABS(x) ((x)>0 ? -(x) : (x))
#define BH_NABS(x) ((x)<(-x) ? (x) : -(x))

#define SIGNUM(x) ((x)<0 ? -1 : 1)
#define SIGNUMF(x) ((x)<0.0f ? -1 : 1)

#define SQ(x) ((x)*(x))

#define MAX_INT                0x7FFFFFFF
#define MAX_SHORT              0x7FFF

#define ARRAY_COUNT(arr) (s32)(sizeof(arr) / sizeof(arr[0]))

typedef u8 Addr[];

#ifdef VERSION_US
#include "common.us.h"
#endif

#ifdef VERSION_EU
#include "common.eu.h"
#endif

#define CONTROLLER_ONE 0
#define CONTROLLER_TWO 1
#define CONTROLLER_THREE 2
#define CONTROLLER_FOUR 3

#define BUTTON_NONE 0
#define BUTTON_D_RIGHT 0x0100
#define BUTTON_D_LEFT 0x0200
#define BUTTON_D_DOWN 0x0400
#define BUTTON_D_UP 0x0800
#define BUTTON_START 0x1000
#define BUTTON_Z 0x2000
#define BUTTON_B 0x4000
#define BUTTON_A 0x8000
#define BUTTON_C_RIGHT 0x0001
#define BUTTON_C_LEFT 0x0002
#define BUTTON_C_DOWN 0x0004
#define BUTTON_C_UP 0x0008
#define BUTTON_R 0x0010
#define BUTTON_L 0x0020

// Values for gameplayMode
#define GAMEPLAY_MODE_LEVEL_MAP 0 // Actually something else?
#define GAMEPLAY_MODE_NORMAL 1 // Normal gameplay
#define GAMEPLAY_MODE_PAUSE_MENU 2 // pause menu
#define GAMEPLAY_MODE_LEVEL_START_CUTSCENE 3 // AI - the cutscene that opens a level: func_800EFEB4_FEE64 enters this mode when called with arg2 != 0 (seen at the Greece start and again after a respawn)
#define GAMEPLAY_MODE_SAVE_BEACON 4 // Beacon UI (US GAMEPLAY_MODE_UNK4) (src: GUESS, medium)
#define GAMEPLAY_MODE_UNK5 5
#define GAMEPLAY_MODE_INSIDE 6 // AI - inside a building, held from entry to exit
#define GAMEPLAY_MODE_LOADING_LEVEL 7 // AI - set by LoadAndPlayLevels while the level loads (seen between FRONTEND and LEVEL_START_CUTSCENE)
#define GAMEPLAY_MODE_UNK8 8 // AI - set by the gameplay loop (101840.c) when D_80050AD4 is 0xC, as it sets LEVEL_MAP for 3 and INVENTORY for 0xD (pause-menu items); no store of 0xC was found, so this may be unreachable (read)
#define GAMEPLAY_MODE_DIALOGUE 9 // Talking to NPC/Signpost/Daisy
#define GAMEPLAY_MODE_END_OF_LEVEL 0xA // Show score screens
#define GAMEPLAY_MODE_UNKB 0xB // Beacon launch cutscene/Shield gen destroyed cutscene
#define GAMEPLAY_MODE_LEVEL_ENDING 0xC // AI - the level-ending sequence, about 300 frames: entered a few frames after the player hit points reach 0 (seen when drowning, in two runs), and when the attract demo ends; then LEVEL_ENDED. A boss kill or a quit may share it (not checked)
#define GAMEPLAY_MODE_FRONTEND 0xD // AI - the whole frontend sequence (intro to file select)
#define GAMEPLAY_MODE_UNKE 0xE
#define GAMEPLAY_MODE_LEVEL_ENDED 0xF // AI - set when the main loop has ended; followed LEVEL_ENDING in both observed deaths, then the level reloads
#define GAMEPLAY_MODE_INVENTORY 0x10

// Values for currentLevel
#define LEVEL_GREECE 1
#define LEVEL_JAVA 2
#define LEVEL_AMERICA 3
#define LEVEL_SIBERIA 4
#define LEVEL_COMET 5

// Values for D_80052ACA (game phase)
#define NORMAL_GAMEPLAY 0 // Set by the level/gameplay transition driver.
#define GAME_PHASE_UNKNOWN 1
#define GAME_PHASE_BOSS 2 // Boss encounter / boss phase
#define GAME_PHASE_FRONTEND 3 // Frontend / menus
#define GAME_PHASE_BETWEEN_LEVELS 4 // Between-level transition
#define GAME_PHASE_LEVEL_LOADING 5
#define GAME_PHASE_MOVIE_PLAYBACK 6 // Movie playback

#endif
