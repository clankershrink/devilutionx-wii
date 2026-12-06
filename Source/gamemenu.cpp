/**
 * @file gamemenu.cpp
 *
 * Implementation of the in-game menu functions.
 */
#include "gamemenu.h"

#include <algorithm>

#ifdef USE_SDL3
#include <SDL3/SDL_timer.h>
#endif

#include "cursor.h"
#include "diablo.h"
#include "diablo_msg.hpp"
#include "engine/backbuffer_state.hpp"
#include "engine/demomode.h"
#include "engine/events.hpp"
#include "engine/sound.h"
#include "engine/sound_defs.hpp"
#include "game_mode.hpp"
#include "gmenu.h"
#include "headless_mode.hpp"
#include "loadsave.h"
#include "multi.h"
#include "options.h"
#include "pfile.h"
#include "qol/floatingnumbers.h"
#include "utils/language.h"

#ifdef __wii__
#include "engine/render/scrollrt.h"
#endif

#ifndef USE_SDL1
#include "controls/touch/renderers.h"
#endif

namespace devilution {

bool isGameMenuOpen = false;

namespace {

// Forward-declare menu handlers, used by the global menu structs below.
void GamemenuPrevious(bool bActivate);
void GamemenuNewGame(bool bActivate);
void GamemenuOptions(bool bActivate);
void GamemenuMusicVolume(bool bActivate);
void GamemenuSoundVolume(bool bActivate);
void GamemenuBrightness(bool bActivate);
void GamemenuSpeed(bool bActivate);
#ifdef __wii__
void GamemenuQuickSettings(bool bActivate);
void GamemenuQuickSettingsPage2(bool bActivate);
void GamemenuQuickSettingsPrevious(bool bActivate);
void GamemenuQuickRunInTown(bool bActivate);
void GamemenuQuickAutoGold(bool bActivate);
void GamemenuQuickItemLabels(bool bActivate);
void GamemenuQuickEnemyHealthBar(bool bActivate);
void GamemenuQuickExperienceBar(bool bActivate);
void GamemenuQuickHealthValues(bool bActivate);
void GamemenuQuickManaValues(bool bActivate);
void GamemenuQuickZoom(bool bActivate);
#endif

/** Contains the game menu items of the single player menu. */
TMenuItem sgSingleMenu[] = {
	// clang-format off
	// dwFlags,      pszStr,                  fnMenu
	{ GMENU_ENABLED, N_("Options"),           &GamemenuOptions    },
	{ GMENU_ENABLED, N_("Save Game"),         &gamemenu_save_game },
	{ GMENU_ENABLED, N_("Load Game"),         &gamemenu_load_game },
#ifdef __wii__
	// Indices 0..2 above are used by GamemenuUpdateSingle(); keep Quick Settings after them.
	{ GMENU_ENABLED, N_("Quick Settings"),    &GamemenuQuickSettings },
	// Keep a single in-game exit entry that returns to the title menu.
	// "Exit Diablo" on the title screen (NOEXIT stays off) still quits to HBC.
	{ GMENU_ENABLED, N_("Exit to Main Menu"), &gamemenu_quit_game },
#else
	{ GMENU_ENABLED, N_("Exit to Main Menu"), &GamemenuNewGame    },
	{ GMENU_ENABLED, N_("Quit Game"),         &gamemenu_quit_game },
#endif
	{ GMENU_ENABLED, nullptr,                 nullptr             },
	// clang-format on
};
/** Contains the game menu items of the multi player menu. */
TMenuItem sgMultiMenu[] = {
	// clang-format off
	// dwFlags,      pszStr,                  fnMenu
	{ GMENU_ENABLED, N_("Options"),           &GamemenuOptions    },
#ifdef __wii__
	{ GMENU_ENABLED, N_("Quick Settings"),    &GamemenuQuickSettings },
	{ GMENU_ENABLED, N_("Exit to Main Menu"), &gamemenu_quit_game },
#else
	{ GMENU_ENABLED, N_("Exit to Main Menu"), &GamemenuNewGame    },
	{ GMENU_ENABLED, N_("Quit Game"),         &gamemenu_quit_game },
#endif
	{ GMENU_ENABLED, nullptr,                 nullptr             },
	// clang-format on
};
TMenuItem sgOptionsMenu[] = {
	// clang-format off
	// dwFlags,                     pszStr,              fnMenu
	{ GMENU_ENABLED | GMENU_SLIDER, nullptr,             &GamemenuMusicVolume  },
	{ GMENU_ENABLED | GMENU_SLIDER, nullptr,             &GamemenuSoundVolume  },
	{ GMENU_ENABLED | GMENU_SLIDER, N_("Gamma"),         &GamemenuBrightness   },
	{ GMENU_ENABLED | GMENU_SLIDER, N_("Speed"),         &GamemenuSpeed        },
	{ GMENU_ENABLED               , N_("Previous Menu"), &GamemenuPrevious     },
	{ GMENU_ENABLED               , nullptr,             nullptr               },
	// clang-format on
};
#ifdef __wii__
/**
 * Quick Settings, page 1. At most five lines fit above the main panel at 640x480.
 * The labels and the enabled state are refreshed every frame by GamemenuUpdateQuickSettings().
 */
TMenuItem sgQuickSettingsMenu1[] = {
	// clang-format off
	// dwFlags,      pszStr,                    fnMenu
	{ GMENU_ENABLED, N_("Run in Town: Off"),    &GamemenuQuickRunInTown        },
	{ GMENU_ENABLED, N_("Gold Pickup: Off"),    &GamemenuQuickAutoGold         },
	{ GMENU_ENABLED, N_("Item Labels: Off"),    &GamemenuQuickItemLabels       },
	{ GMENU_ENABLED, N_("Enemy HP Bar: Off"), &GamemenuQuickEnemyHealthBar },
	{ GMENU_ENABLED, N_("More Settings"),       &GamemenuQuickSettingsPage2    },
	{ GMENU_ENABLED, nullptr,                   nullptr                        },
	// clang-format on
};
/** Quick Settings, page 2. */
TMenuItem sgQuickSettingsMenu2[] = {
	// clang-format off
	// dwFlags,      pszStr,                    fnMenu
	{ GMENU_ENABLED, N_("Experience Bar: Off"), &GamemenuQuickExperienceBar    },
	{ GMENU_ENABLED, N_("Health Values: Off"),  &GamemenuQuickHealthValues     },
	{ GMENU_ENABLED, N_("Mana Values: Off"),    &GamemenuQuickManaValues       },
	{ GMENU_ENABLED, N_("Zoom: Off"),           &GamemenuQuickZoom             },
	{ GMENU_ENABLED, N_("Previous Menu"),       &GamemenuQuickSettingsPrevious },
	{ GMENU_ENABLED, nullptr,                   nullptr                        },
	// clang-format on
};
#endif
/** Specifies the menu names for music enabled and disabled. */
const char *const MusicToggleNames[] = {
	N_("Music"),
	N_("Music Disabled"),
};
/** Specifies the menu names for sound enabled and disabled. */
const char *const SoundToggleNames[] = {
	N_("Sound"),
	N_("Sound Disabled"),
};

void GamemenuUpdateSingle()
{
	sgSingleMenu[2].setEnabled(gbValidSaveFile);

	const bool enable = MyPlayer->_pmode != PM_DEATH && !MyPlayerIsDead;

	sgSingleMenu[0].setEnabled(enable);
}

void GamemenuPrevious(bool /*bActivate*/)
{
	gamemenu_on();
}

void GamemenuNewGame(bool /*bActivate*/)
{
	for (Player &player : Players) {
		player._pmode = PM_QUIT;
		player._pInvincible = true;
	}

	MyPlayerIsDead = false;
	if (!HeadlessMode) {
		RedrawEverything();
		scrollrt_draw_game_screen();
	}
	CornerStone.activated = false;
	gbRunGame = false;
	gamemenu_off();
}

void GamemenuSoundMusicToggle(const char *const *names, TMenuItem *menuItem, int volume)
{
	if (gbSndInited) {
		menuItem->addFlags(GMENU_ENABLED | GMENU_SLIDER);
		menuItem->pszStr = names[0];
		gmenu_slider_steps(menuItem, VOLUME_STEPS);
		gmenu_slider_set(menuItem, VOLUME_MIN, VOLUME_MAX, volume);
		return;
	}

	menuItem->removeFlags(GMENU_ENABLED | GMENU_SLIDER);
	menuItem->pszStr = names[1];
}

int GamemenuSliderMusicSound(TMenuItem *menuItem)
{
	return gmenu_slider_get(menuItem, VOLUME_MIN, VOLUME_MAX);
}

void GamemenuGetMusic()
{
	GamemenuSoundMusicToggle(MusicToggleNames, sgOptionsMenu, sound_get_or_set_music_volume(1));
}

void GamemenuGetSound()
{
	GamemenuSoundMusicToggle(SoundToggleNames, &sgOptionsMenu[1], sound_get_or_set_sound_volume(1));
}

void GamemenuGetBrightness()
{
	gmenu_slider_steps(&sgOptionsMenu[2], 21);
	gmenu_slider_set(&sgOptionsMenu[2], 0, 100, UpdateBrightness(-1));
}

void GamemenuGetSpeed()
{
	if (gbIsMultiplayer) {
		sgOptionsMenu[3].removeFlags(GMENU_ENABLED | GMENU_SLIDER);
		if (sgGameInitInfo.nTickRate >= 50)
			sgOptionsMenu[3].pszStr = _("Speed: Fastest").data();
		else if (sgGameInitInfo.nTickRate >= 40)
			sgOptionsMenu[3].pszStr = _("Speed: Faster").data();
		else if (sgGameInitInfo.nTickRate >= 30)
			sgOptionsMenu[3].pszStr = _("Speed: Fast").data();
		else if (sgGameInitInfo.nTickRate == 20)
			sgOptionsMenu[3].pszStr = _("Speed: Normal").data();
		return;
	}

	sgOptionsMenu[3].addFlags(GMENU_ENABLED | GMENU_SLIDER);

	sgOptionsMenu[3].pszStr = _("Speed").data();
	gmenu_slider_steps(&sgOptionsMenu[3], 46);
	const int speed = std::clamp<int>(sgGameInitInfo.nTickRate, MinGameSpeed, MaxGameSpeed);
	gmenu_slider_set(&sgOptionsMenu[3], MinGameSpeed, MaxGameSpeed, speed);
}

int GamemenuSliderBrightness()
{
	return gmenu_slider_get(&sgOptionsMenu[2], 0, 100);
}

void GamemenuOptions(bool /*bActivate*/)
{
	GamemenuGetMusic();
	GamemenuGetSound();
	GamemenuGetBrightness();
	GamemenuGetSpeed();
	gmenu_set_items(sgOptionsMenu, nullptr);
}

void GamemenuMusicVolume(bool bActivate)
{
	if (bActivate) {
		if (gbMusicOn) {
			gbMusicOn = false;
			music_stop();
			sound_get_or_set_music_volume(VOLUME_MIN);
		} else {
			gbMusicOn = true;
			sound_get_or_set_music_volume(VOLUME_MAX);
			music_start(GetLevelMusic(leveltype));
		}
	} else {
		const int volume = GamemenuSliderMusicSound(&sgOptionsMenu[0]);
		sound_get_or_set_music_volume(volume);
		if (volume == VOLUME_MIN) {
			if (gbMusicOn) {
				gbMusicOn = false;
				music_stop();
			}
		} else if (!gbMusicOn) {
			gbMusicOn = true;
			music_start(GetLevelMusic(leveltype));
		}
	}

	GamemenuGetMusic();
}

void GamemenuSoundVolume(bool bActivate)
{
	if (bActivate) {
		if (gbSoundOn) {
			gbSoundOn = false;
			sound_stop();
			sound_get_or_set_sound_volume(VOLUME_MIN);
		} else {
			gbSoundOn = true;
			sound_get_or_set_sound_volume(VOLUME_MAX);
		}
	} else {
		const int volume = GamemenuSliderMusicSound(&sgOptionsMenu[1]);
		sound_get_or_set_sound_volume(volume);
		if (volume == VOLUME_MIN) {
			if (gbSoundOn) {
				gbSoundOn = false;
				sound_stop();
			}
		} else if (!gbSoundOn) {
			gbSoundOn = true;
		}
	}
	PlaySFX(SfxID::MenuMove);
	GamemenuGetSound();
}

void GamemenuBrightness(bool bActivate)
{
	int brightness;
	if (bActivate) {
		brightness = UpdateBrightness(-1);
		brightness = (brightness == 0) ? 100 : 0;
	} else {
		brightness = GamemenuSliderBrightness();
	}

	UpdateBrightness(brightness);
	GamemenuGetBrightness();
}

void GamemenuSpeed(bool bActivate)
{
	if (bActivate) {
		SetGameSpeed(sgGameInitInfo.nTickRate == MinGameSpeed ? MaxGameSpeed : MinGameSpeed);
		gmenu_slider_set(&sgOptionsMenu[3], MinGameSpeed, MaxGameSpeed, sgGameInitInfo.nTickRate);
	} else {
		SetGameSpeed(gmenu_slider_get(&sgOptionsMenu[3], MinGameSpeed, MaxGameSpeed));
	}
}

#ifdef __wii__
void SetQuickToggleLabel(TMenuItem &item, bool value, const char *on, const char *off)
{
	item.pszStr = value ? on : off;
}

void GamemenuUpdateQuickSettings1()
{
	const GameplayOptions &gameplay = GetOptions().Gameplay;
	SetQuickToggleLabel(sgQuickSettingsMenu1[0], *gameplay.runInTown, N_("Run in Town: On"), N_("Run in Town: Off"));
	// The option is flagged CantChangeInMultiPlayer: show the current value but grey it out.
	sgQuickSettingsMenu1[0].setEnabled(!gbIsMultiplayer);
	SetQuickToggleLabel(sgQuickSettingsMenu1[1], *gameplay.autoGoldPickup, N_("Gold Pickup: On"), N_("Gold Pickup: Off"));
	SetQuickToggleLabel(sgQuickSettingsMenu1[2], *gameplay.showItemLabels, N_("Item Labels: On"), N_("Item Labels: Off"));
	SetQuickToggleLabel(sgQuickSettingsMenu1[3], *gameplay.enemyHealthBar, N_("Enemy HP Bar: On"), N_("Enemy HP Bar: Off"));
}

void GamemenuUpdateQuickSettings2()
{
	const Options &options = GetOptions();
	SetQuickToggleLabel(sgQuickSettingsMenu2[0], *options.Gameplay.experienceBar, N_("Experience Bar: On"), N_("Experience Bar: Off"));
	SetQuickToggleLabel(sgQuickSettingsMenu2[1], *options.Gameplay.showHealthValues, N_("Health Values: On"), N_("Health Values: Off"));
	SetQuickToggleLabel(sgQuickSettingsMenu2[2], *options.Gameplay.showManaValues, N_("Mana Values: On"), N_("Mana Values: Off"));
	SetQuickToggleLabel(sgQuickSettingsMenu2[3], *options.Graphics.zoom, N_("Zoom: On"), N_("Zoom: Off"));
}

void ToggleQuickOption(OptionEntryBoolean &option)
{
	option.SetValue(!*option);
}

void GamemenuQuickSettings(bool /*bActivate*/)
{
	gmenu_set_items(sgQuickSettingsMenu1, GamemenuUpdateQuickSettings1);
}

void GamemenuQuickSettingsPage2(bool /*bActivate*/)
{
	gmenu_set_items(sgQuickSettingsMenu2, GamemenuUpdateQuickSettings2);
}

void GamemenuQuickSettingsPrevious(bool /*bActivate*/)
{
	// Closing the whole game menu saves the options (gmenu_set_items(nullptr)); going back one level does not.
	if (!demo::IsRunning())
		SaveOptions();
	gamemenu_on();
}

void GamemenuQuickRunInTown(bool /*bActivate*/)
{
	if (gbIsMultiplayer)
		return;
	ToggleQuickOption(GetOptions().Gameplay.runInTown);
}

void GamemenuQuickAutoGold(bool /*bActivate*/)
{
	ToggleQuickOption(GetOptions().Gameplay.autoGoldPickup);
}

void GamemenuQuickItemLabels(bool /*bActivate*/)
{
	ToggleQuickOption(GetOptions().Gameplay.showItemLabels);
}

void GamemenuQuickEnemyHealthBar(bool /*bActivate*/)
{
	ToggleQuickOption(GetOptions().Gameplay.enemyHealthBar);
}

void GamemenuQuickExperienceBar(bool /*bActivate*/)
{
	ToggleQuickOption(GetOptions().Gameplay.experienceBar);
}

void GamemenuQuickHealthValues(bool /*bActivate*/)
{
	ToggleQuickOption(GetOptions().Gameplay.showHealthValues);
}

void GamemenuQuickManaValues(bool /*bActivate*/)
{
	ToggleQuickOption(GetOptions().Gameplay.showManaValues);
}

void GamemenuQuickZoom(bool /*bActivate*/)
{
	ToggleQuickOption(GetOptions().Graphics.zoom);
	CalcViewportGeometry();
}
#endif

} // namespace

void gamemenu_exit_game(bool bActivate)
{
	GamemenuNewGame(bActivate);
}

void gamemenu_quit_game(bool bActivate)
{
	GamemenuNewGame(bActivate);
#if defined(__wii__)
	// NOEXIT stays off so the title menu keeps "Exit Diablo" (process exit / HBC).
	ReturnToMainMenu = true;
#elif !defined(NOEXIT)
	gbRunGameResult = false;
#else
	ReturnToMainMenu = true;
#endif
}

void gamemenu_load_game(bool /*bActivate*/)
{
	EventHandler saveProc = SetEventHandler(DisableInputEventHandler);
	gamemenu_off();
	ClearFloatingNumbers();
	NewCursor(CURSOR_NONE);
	InitDiabloMsg(EMSG_LOADING);
	RedrawEverything();
	DrawAndBlit();

	const std::array<SDL_Color, 256> prevPalette = logical_palette;
#ifndef USE_SDL1
	DeactivateVirtualGamepad();
	FreeVirtualGamepadTextures();
#endif
	if (std::expected<void, std::string> result = LoadGame(false); !result.has_value()) {
		app_fatal(result.error());
	}
#if !defined(USE_SDL1) && !defined(__vita__)
	if (renderer != nullptr) {
		InitVirtualGamepadTextures(*renderer);
	}
#endif
	ClrDiabloMsg();
	PaletteFadeOut(8, prevPalette);

	LoadPWaterPalette();
	NewCursor(CURSOR_HAND);
	CornerStone.activated = false;
	MyPlayerIsDead = false;
	RedrawEverything();
	DrawAndBlit();
	PaletteFadeIn(8);
	NewCursor(CURSOR_HAND);
	interface_msg_pump();
	SetEventHandler(saveProc);
}

void gamemenu_save_game(bool /*bActivate*/)
{
	if (pcurs != CURSOR_HAND) {
		return;
	}

	if (MyPlayer->_pmode == PM_DEATH || MyPlayerIsDead) {
		gamemenu_off();
		return;
	}

	EventHandler saveProc = SetEventHandler(DisableInputEventHandler);
	NewCursor(CURSOR_NONE);
	gamemenu_off();
	InitDiabloMsg(EMSG_SAVING);
	RedrawEverything();
	DrawAndBlit();
	const uint32_t currentTime = SDL_GetTicks();
	SaveGame();
	ClrDiabloMsg();
	InitDiabloMsg(EMSG_GAME_SAVED, currentTime + 1000 - SDL_GetTicks());
	RedrawEverything();
	NewCursor(CURSOR_HAND);
	if (CornerStone.activated) {
		CornerstoneSave();
		if (!demo::IsRunning()) SaveOptions();
	}
	interface_msg_pump();
	SetEventHandler(saveProc);
}

void gamemenu_on()
{
	isGameMenuOpen = true;
	if (!gbIsMultiplayer) {
		gmenu_set_items(sgSingleMenu, GamemenuUpdateSingle);
	} else {
		gmenu_set_items(sgMultiMenu, nullptr);
	}
	PressEscKey();
}

void gamemenu_off()
{
	isGameMenuOpen = false;
	gmenu_set_items(nullptr, nullptr);
}

void gamemenu_handle_previous()
{
	if (gmenu_is_active())
		gamemenu_off();
	else
		gamemenu_on();
}

} // namespace devilution
