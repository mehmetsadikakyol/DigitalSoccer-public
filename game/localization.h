#pragma once

#include <string>
#include <vector>

enum Language
{
	LANG_EN = 0,
	LANG_FR,
	LANG_DE,
	LANG_IT,
	LANG_ES,
	LANG_PT_BR,
	LANG_RU,
	LANG_TR,
	LANG_ZH_CN, // Simplified Chinese
	LANG_ZH_TW, // Traditional Chinese
	LANG_COUNT
};

// Maps an OS locale language code (e.g. "fr", "pt", "tr") to a supported Language,
// falling back to LANG_EN for anything not translated.
Language languageFromCode(const std::string& code);

void setLanguage(Language lang);

Language getLanguage();

enum StringId
{
	STR_EASY,
	STR_MEDIUM,
	STR_HARD,

	// mainMenu.cpp
	STR_INSTALL_FREE_GAME,
	STR_EXIT_FROM_GAME,
	STR_PLAY,
	STR_OTHER_GAMES,
	STR_BEST_GOALS,
	STR_PROFILE,
	STR_YES,
	STR_NO,
	STR_NOT_NOW,
	STR_OK,
	STR_SEE_YOU_LATER,
	STR_ACHIEVEMENTS,
	STR_LEADERBOARDS,
	STR_CLOUD_SAVED_GAMES,
	STR_NEW_SAVE,
	STR_LOAD,
	STR_DAILY_BONUS,
	STR_COLLECT,
	STR_LIKE,
	STR_FOLLOW,
	STR_SUBSCRIBE,
	STR_WATCH,

	// playMenu.cpp
	STR_DISTANCE_PREFIX,
	STR_DIFFICULTY_PREFIX,
	STR_UNKNOWN,
	STR_STAGE_PREFIX,
	STR_MULTIPLAYER_POINTS_PREFIX,
	STR_BEST_RECORD_PREFIX,
	STR_CANT_START_MULTIPLAYER,
	STR_PLEASE_TRY_AGAIN_LATER,
	STR_AUTO_MATCH,
	STR_INVITE,
	STR_ALL_STAGES,
	STR_COMPLETED,
	STR_TOURNAMENT,
	STR_MULTI_PLAYER,
	STR_SURVIVAL,
	STR_WALL_KICK,
	STR_RANDOM_SHOOTS,
	STR_HIT_TARGETS,
	STR_DISTANCE,

	// profileMenu.cpp
	STR_SHOOT_POWER_PREFIX,
	STR_SWERVE_PREFIX,
	STR_POKER_FACE_PREFIX,
	STR_SIZE_PREFIX,
	STR_SPEED_PREFIX,
	STR_ANTICIPATION_PREFIX,
	STR_NOT_ENOUGH_GOLD,
	STR_PURCHASE_GOLD_PROMPT,
	STR_SHIRT_TYPE,
	STR_PRIMARY_COLOR,
	STR_SECONDARY_COLOR,
	STR_SHIRT_TEXT,
	STR_TEXT_COLOR,
	STR_SHORT_TYPE,
	STR_SOCKS_TYPE,
	STR_HAIR_TYPE,
	STR_HAIR_COLOR,
	STR_SKIN_TYPE,
	STR_TEAM,
	STR_OFFENSIVE_SKILLS,
	STR_DEFENSIVE_SKILLS,
	STR_SHOES,
	STR_BALL_TYPE,
	STR_BONUS_NONE,
	STR_BONUS_PLUS1_POWER,
	STR_BONUS_PLUS1_SWERVE,
	STR_BONUS_PLUS1_POWER_SWERVE,
	STR_BONUS_PLUS2_POWER_SWERVE,
	STR_BONUS_PLUS1_POKERFACE,
	STR_BONUS_PLUS2_POKERFACE,

	// bestGoalsMenu.cpp
	STR_WORLD_BEST_GOALS,
	STR_TODAYS_BEST_GOALS,
	STR_YOUR_BEST_GOALS,

	// storeMenu.cpp
	STR_RESTORE_NO_ADS,
	STR_MARKET,
	STR_STORE_NOTE,

	// footballCraftApp.cpp
	STR_SEARCH_TIME_PREFIX,

	// shotInputs.cpp
	STR_SCORE_PREFIX,
	STR_SKIP_TUTORIAL,
	STR_CONNECTION_LOST,
	STR_PAUSED,
	STR_RESUME,
	STR_QUIT,
	STR_OTHER_PLAYERS_TURN,
	STR_TUTORIAL_WELCOME,
	STR_GOALKEEPER_UPGRADED,
	STR_BALL_LEFT_PREFIX,

	// gameModeManager.cpp tutorial popups
	STR_TUTORIAL_TURN,
	STR_TUTORIAL_AIM,
	STR_TUTORIAL_POWER,
	STR_TUTORIAL_CONFIRM,

	// matchScreen.cpp
	STR_VS,
	STR_SUCCEED,
	STR_FAILED,
	STR_YOU_WIN,
	STR_DRAW,
	STR_YOU_LOSE,
	STR_CONTINUE,
	STR_LOADING,
	STR_SHOOT_POWER,
	STR_SWERVE,
	STR_POKER_FACE,
	STR_SIZE,
	STR_SPEED,
	STR_ANTICIPATION,

	STR_COUNT
};

// Returns the current language's UTF-8 encoded translation for the given string.
const char* L(StringId id);

// Splits a '\n'-delimited translated string into a vector, one entry per line, for
// multi-line labels (e.g. hand-wrapped tutorial popups) built from a vector<string>.
std::vector<std::string> L_lines(StringId id);

// "PlayerName's Turn" needs different grammar per language (word order, possessive
// suffixes) rather than simple string concatenation.
std::string formatPlayerTurn(const std::string& playerName);

// The bundled arialbd.ttf has no CJK glyphs, so Chinese needs its own font asset -
// returns the asset path the UI's font objects should load for the current language.
const char* fontPathForLanguage();
