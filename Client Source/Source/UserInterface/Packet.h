#pragma once

#include "../GameLib/RaceData.h"
#include "PythonNonPlayer.h"
#include "Locale_inc.h"

typedef BYTE TPacketHeader;

enum CG_HEADERS
{
	HEADER_CG_LOGIN = 1,
	HEADER_CG_ATTACK = 2,
	HEADER_CG_CHAT = 3,
	HEADER_CG_PLAYER_CREATE = 4,
	HEADER_CG_PLAYER_DESTROY = 5,
	HEADER_CG_PLAYER_SELECT = 6,
	HEADER_CG_CHARACTER_MOVE = 7,
	HEADER_CG_SYNC_POSITION = 8,
	//HEADER_CG_DIRECT_ENTER = 9,
	HEADER_CG_ENTERGAME = 10,

	HEADER_CG_ITEM_USE = 11,
	HEADER_CG_ITEM_DROP = 12,
	HEADER_CG_ITEM_MOVE = 13,
	//HEADER_CG_UNUSED = 14,
	HEADER_CG_ITEM_PICKUP = 15,

	HEADER_CG_QUICKSLOT_ADD = 16,
	HEADER_CG_QUICKSLOT_DEL = 17,
	HEADER_CG_QUICKSLOT_SWAP = 18,
	HEADER_CG_WHISPER = 19,
	HEADER_CG_ITEM_DROP2 = 20,
#if defined(ENABLE_NEW_DROP_DIALOG)
	HEADER_CG_ITEM_DESTROY = 21,
#endif

	//HEADER_CG_UNUSED = 22,
#if defined(ENABLE_EXTEND_INVEN_SYSTEM)
	HEADER_CG_INVENTORY_UNLOCK = 23,
#endif
	//HEADER_CG_UNUSED = 24,
	//HEADER_CG_UNUSED = 25,

	HEADER_CG_ON_CLICK = 26,
	HEADER_CG_EXCHANGE = 27,
	HEADER_CG_CHARACTER_POSITION = 28,
	HEADER_CG_SCRIPT_ANSWER = 29,
	HEADER_CG_QUEST_INPUT_STRING = 30,
	HEADER_CG_QUEST_CONFIRM = 31,
	HEADER_CG_REQUEST_EVENT_QUEST = 33,
	//HEADER_CG_UNUSED = 34,
	//HEADER_CG_UNUSED = 35,
	//HEADER_CG_UNUSED = 36,
	//HEADER_CG_UNUSED = 37,
	//HEADER_CG_UNUSED = 38,
	//HEADER_CG_UNUSED = 39,
	//HEADER_CG_UNUSED = 40,
	//HEADER_CG_UNUSED = 41,
	//HEADER_CG_UNUSED = 42,
#if defined(__ENABLE_SKILL_SELECT__)
	HEADER_CG_SKILL_SELECT = 43,
#else
	//HEADER_CG_UNUSED = 43,
#endif
	//HEADER_CG_UNUSED = 44,
	//HEADER_CG_UNUSED = 45,
	//HEADER_CG_UNUSED = 46,
	//HEADER_CG_UNUSED = 47,
	//HEADER_CG_UNUSED = 48,
	//HEADER_CG_UNUSED = 49,

	HEADER_CG_SHOP = 50,
	HEADER_CG_FLY_TARGETING = 51,
	HEADER_CG_USE_SKILL = 52,
	HEADER_CG_ADD_FLY_TARGETING = 53,
	HEADER_CG_SHOOT = 54,
	HEADER_CG_MYSHOP = 55,
#if defined(ENABLE_MYSHOP_DECO)
	HEADER_CG_MYSHOP_DECO = 56,
#endif
	//HEADER_CG_UNUSED = 58,

#if defined(ENABLE_SEND_TARGET_INFO)
	HEADER_CG_TARGET_INFO = 59,
#endif
	HEADER_CG_ITEM_USE_TO_ITEM = 60,
	HEADER_CG_TARGET = 61,

	//HEADER_CG_UNUSED = 62,
	//HEADER_CG_UNUSED = 63,

	//HEADER_CG_UNUSED = 64,
	HEADER_CG_WARP = 65,
	HEADER_CG_SCRIPT_BUTTON = 66,
	HEADER_CG_MESSENGER = 67,

	//HEADER_CG_UNUSED = 68,

	HEADER_CG_MALL_CHECKOUT = 69,
	HEADER_CG_SAFEBOX_CHECKIN = 70,
	HEADER_CG_SAFEBOX_CHECKOUT = 71,

	HEADER_CG_PARTY_INVITE = 72,
	HEADER_CG_PARTY_INVITE_ANSWER = 73,
	HEADER_CG_PARTY_REMOVE = 74,
	HEADER_CG_PARTY_SET_STATE = 75,
	HEADER_CG_PARTY_USE_SKILL = 76,
	HEADER_CG_SAFEBOX_ITEM_MOVE = 77,
	HEADER_CG_PARTY_PARAMETER = 78,

	//HEADER_CG_UNUSED = 79,

	HEADER_CG_GUILD = 80,
	HEADER_CG_ANSWER_MAKE_GUILD = 81,
	HEADER_CG_FISHING = 82,
	HEADER_CG_GIVE_ITEM = 83,

	//HEADER_CG_UNUSED = 84,
	//HEADER_CG_UNUSED = 85,
	//HEADER_CG_UNUSED = 86,
	//HEADER_CG_UNUSED = 87,
	//HEADER_CG_UNUSED = 88,
	//HEADER_CG_UNUSED = 89,

	HEADER_CG_EMPIRE = 90,

#if defined(ENABLE_GEM_SYSTEM)
	HEADER_CG_GEM_SHOP = 91,
	HEADER_CG_SCRIPT_SELECT_ITEM_EX = 92,
#endif
	//HEADER_CG_UNUSED = 93,

	HEADER_CG_REFINE = 96,

	//HEADER_CG_UNUSED = 97,
	//HEADER_CG_UNUSED = 98,
	//HEADER_CG_UNUSED = 99,

	HEADER_CG_MARK_LOGIN = 100,
	HEADER_CG_MARK_CRCLIST = 101,
	HEADER_CG_MARK_UPLOAD = 102,
	//HEADER_CG_CRC_REPORT = 103,
	HEADER_CG_MARK_IDXLIST = 104,

	HEADER_CG_HACK = 105,
	HEADER_CG_CHANGE_NAME = 106,
	//HEADER_CG_UNUSED = 107, // Old SMS header
	//HEADER_CG_CHINA_MATRIX_CARD = 108,
	HEADER_CG_LOGIN2 = 109,
	HEADER_CG_DUNGEON = 110,
	HEADER_CG_LOGIN3 = 111,

	HEADER_CG_GUILD_SYMBOL_UPLOAD = 112,
	HEADER_CG_GUILD_SYMBOL_CRC = 113,

	// SCRIPT_SELECT_ITEM
	HEADER_CG_SCRIPT_SELECT_ITEM = 114,
	// END_OF_SCRIPT_SELECT_ITEM

	//HEADER_CG_UNUSED = 115,

	//HEADER_CG_UNUSED = 116,
	//HEADER_CG_UNUSED = 118,
#ifdef ENABLE_EVENT_MANAGER
	HEADER_CG_REQUEST_EVENT_DATA = 118,
#endif
	//HEADER_CG_UNUSED = 119,
	HEADER_CG_WHISPER_DETAILS = 120,
#if defined(ENABLE_LEFT_SEAT)
	HEADER_CG_LEFT_SEAT = 121,
#else
	//HEADER_CG_UNUSED = 121,
#endif
	//HEADER_CG_UNUSED = 122,
	//HEADER_CG_UNUSED = 123,
	//HEADER_CG_UNUSED = 124,
	//HEADER_CG_UNUSED = 125,
	//HEADER_CG_UNUSED = 126,
	//HEADER_CG_UNUSED = 127,
	//HEADER_CG_UNUSED = 128,
	//HEADER_CG_UNUSED = 129,
	//HEADER_CG_UNUSED = 130,
	//HEADER_CG_UNUSED = 131,
	//HEADER_CG_UNUSED = 132,
	//HEADER_CG_UNUSED = 133,
	//HEADER_CG_UNUSED = 134,
	//HEADER_CG_UNUSED = 135,
	//HEADER_CG_UNUSED = 136,
	//HEADER_CG_UNUSED = 137,
	//HEADER_CG_UNUSED = 138,
	//HEADER_CG_UNUSED = 139,
	//HEADER_CG_UNUSED = 140,
	//HEADER_CG_UNUSED = 141,
	//HEADER_CG_UNUSED = 142,
	//HEADER_CG_UNUSED = 143,
	//HEADER_CG_UNUSED = 144,
	//HEADER_CG_UNUSED = 145,
	//HEADER_CG_UNUSED = 146,
	//HEADER_CG_UNUSED = 147,
	//HEADER_CG_UNUSED = 148,
	//HEADER_CG_UNUSED = 149,
	//HEADER_CG_UNUSED = 150,
#if defined(ENABLE_SKILLBOOK_COMB_SYSTEM)
	HEADER_CG_SKILLBOOK_COMB = 151,
#endif
	//HEADER_CG_UNUSED = 152,
	//HEADER_CG_UNUSED = 153,
	//HEADER_CG_UNUSED = 154,
	//HEADER_CG_UNUSED = 155,
	//HEADER_CG_UNUSED = 156,
	//HEADER_CG_UNUSED = 157,
	//HEADER_CG_UNUSED = 158,
#if defined(ENABLE_GROWTH_PET_SYSTEM)
	HEADER_CG_GROWTH_PET = 160,
	HEADER_CG_GROWTH_PET_HATCHING = 161,
	HEADER_CG_GROWTH_PET_LEARN_SKILL = 162,
	HEADER_CG_GROWTH_PET_SKILL_UPGRADE = 163,
	HEADER_CG_GROWTH_PET_SKILL_UPGRADE_REQUEST = 164,
	HEADER_CG_GROWTH_PET_FEED_REQUEST = 165,
	HEADER_CG_GROWTH_PET_DELETE_SKILL = 166,
	HEADER_CG_GROWTH_PET_ALL_DEL_SKILL = 167,
	HEADER_CG_GROWTH_PET_NAME_CHANGE = 168,
	HEADER_CG_GROWTH_PET_ATTR_DETERMINE = 169,
	HEADER_CG_GROWTH_PET_ATTR_CHANGE = 170,
	HEADER_CG_GROWTH_PET_REVIVE_REQUEST = 171,
#endif
	//HEADER_CG_UNUSED = 174,
#ifdef ENABLE_SWITCHBOT
	HEADER_CG_SWITCHBOT = 175,
#else
	//HEADER_CG_UNUSED = 175,
#endif
	//HEADER_CG_UNUSED = 176,
	//HEADER_CG_UNUSED = 177,
	//HEADER_CG_UNUSED = 178,
	//HEADER_CG_UNUSED = 179,
	//HEADER_CG_UNUSED = 180,
	//HEADER_CG_UNUSED = 181,
	//HEADER_CG_UNUSED = 182,
	//HEADER_CG_UNUSED = 183,
	//HEADER_CG_UNUSED = 184,
	//HEADER_CG_UNUSED = 185,
	//HEADER_CG_UNUSED = 186,
	//HEADER_CG_UNUSED = 187,
	//HEADER_CG_UNUSED = 188,
	//HEADER_CG_UNUSED = 189,
	//HEADER_CG_UNUSED = 190,
	//HEADER_CG_UNUSED = 191,
	//HEADER_CG_UNUSED = 192,
	//HEADER_CG_UNUSED = 193,
	//HEADER_CG_UNUSED = 194,
	//HEADER_CG_UNUSED = 195,
	//HEADER_CG_UNUSED = 196,
	//HEADER_CG_UNUSED = 197,
	//HEADER_CG_UNUSED = 198,
#if defined(ENABLE_REFINE_ELEMENT)
	HEADER_CG_REFINE_ELEMENT = 199,
#endif
	//HEADER_CG_UNUSED = 200,
	//HEADER_CG_UNUSED = 201,

	//HEADER_CG_NEWCIBN_PASSPOD_ANSWER = 202,
#if defined(ENABLE_RIDING_EXTENDED)
	HEADER_CG_MOUNT_UP_GRADE = 202,
#endif
	//HEADER_CG_HS_ACK = 203,
	//HEADER_CG_XTRAP_ACK = 204,

	HEADER_CG_DRAGON_SOUL_REFINE = 205,
	HEADER_CG_STATE_CHECKER = 206,

	//HEADER_CG_UNUSED = 207,
#if defined(ENABLE_LUCKY_BOX)
	HEADER_CG_LUCKY_BOX = 208,
#endif
#if defined(ENABLE_PREMIUM_PRIVATE_SHOP)
	HEADER_CG_PRIVATE_SHOP = 209,
#endif
#if defined(ENABLE_MOVE_COSTUME_ATTR)
	HEADER_CG_MOVE_COSTUME_ATTR = 210,
#endif
#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
	HEADER_CG_ACCE = 211,
#endif
	//HEADER_CG_UNUSED = 212,
	//HEADER_CG_UNUSED = 214,
#if defined(ENABLE_MAILBOX)
	HEADER_CG_MAILBOX_WRITE = 215,
	HEADER_CG_MAILBOX_WRITE_CONFIRM = 216,
	HEADER_CG_MAILBOX_PROCESS = 217,
#endif
	//HEADER_CG_UNUSED = 218,
#ifdef ENABLE_SHOW_CHEST_DROP
	HEADER_CG_CHEST_DROP_INFO = 219,
#else
	//HEADER_CG_UNUSED = 219,
#endif
	//HEADER_CG_UNUSED = 223,
	//HEADER_CG_UNUSED = 224,
	//HEADER_CG_UNUSED = 225,
#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
	HEADER_CG_CHANGE_LOOK = 228,
#endif
#if defined(ENABLE_LOOTING_SYSTEM)
	HEADER_CG_LOOT_FILTER = 229,
#endif
	HEADER_CG_CHANGE_LANGUAGE = 230,
#if defined(ENABLE_AURA_COSTUME_SYSTEM)
	HEADER_CG_AURA = 231,
#endif
	//HEADER_CG_UNUSED = 232,
#if defined(ENABLE_CUBE_RENEWAL)
	HEADER_CG_CUBE_RENEWAL = 236,
#endif
	//HEADER_CG_UNUSED = 238,
#if defined(ENABLE_TREASURE_HUNT)
	HEADER_CG_TREASURE_HUNT = 238,
#endif
	//HEADER_CG_UNUSED = 239,
	//HEADER_CG_UNUSED = 240,
	HEADER_CG_CLIENT_VERSION2 = 0xf1, // 241
	//HEADER_CG_UNUSED = 242,
	//HEADER_CG_UNUSED = 243,
	//HEADER_CG_UNUSED = 244,
	//HEADER_CG_UNUSED = 245,
	//HEADER_CG_UNUSED = 246,
	//HEADER_CG_UNUSED = 247,
	//HEADER_CG_UNUSED = 248,
	//HEADER_CG_UNUSED = 249,
	//HEADER_CG_UNUSED = 250,
#if defined(__IMPROVED_PACKET_ENCRYPTION__)
	HEADER_CG_KEY_AGREEMENT = 0xfb, // __IMPROVED_PACKET_ENCRYPTION__ // 251
#endif
	HEADER_CG_TIME_SYNC = 0xfc, // 252
	HEADER_CG_CLIENT_VERSION = 0xfd, // 253
	HEADER_CG_PONG = 0xfe, // 254
	HEADER_CG_HANDSHAKE = 0xff, // 255
};

enum GC_HEADERS
{
	HEADER_GC_CHARACTER_ADD = 1,
	HEADER_GC_CHARACTER_DEL = 2,
	HEADER_GC_CHARACTER_MOVE = 3,
	HEADER_GC_CHAT = 4,
	HEADER_GC_SYNC_POSITION = 5,

	HEADER_GC_LOGIN_SUCCESS3 = 6,
	HEADER_GC_LOGIN_FAILURE = 7,

	HEADER_GC_PLAYER_CREATE_SUCCESS = 8,
	HEADER_GC_PLAYER_CREATE_FAILURE = 9,
	HEADER_GC_PLAYER_DELETE_SUCCESS = 10,
	HEADER_GC_PLAYER_DELETE_WRONG_SOCIAL_ID = 11,

	//HEADER_CG_UNUSED = 12,
	HEADER_GC_STUN = 13,
	HEADER_GC_DEAD = 14,

	HEADER_GC_MAIN_CHARACTER = 15,
	HEADER_GC_PLAYER_POINTS = 16,
	HEADER_GC_PLAYER_POINT_CHANGE = 17,
	HEADER_GC_CHANGE_SPEED = 18,
	HEADER_GC_CHARACTER_UPDATE = 19,

	HEADER_GC_ITEM_SET_EMPTY = 20,
	HEADER_GC_ITEM_SET = 21,
	HEADER_GC_ITEM_USE = 22,
	HEADER_GC_ITEM_DROP = 23,

	//HEADER_CG_UNUSED = 24,
	HEADER_GC_ITEM_UPDATE = 25,
	HEADER_GC_ITEM_GROUND_ADD = 26,
	HEADER_GC_ITEM_GROUND_DEL = 27,

	HEADER_GC_QUICKSLOT_ADD = 28,
	HEADER_GC_QUICKSLOT_DEL = 29,
	HEADER_GC_QUICKSLOT_SWAP = 30,

	HEADER_GC_ITEM_OWNERSHIP = 31,

	HEADER_GC_LOGIN_SUCCESS4 = 32,

	//HEADER_GC_UNUSED = 33,
	HEADER_GC_WHISPER = 34,
	//HEADER_GC_UNUSED = 35,

	HEADER_GC_MOTION = 36,
	//HEADER_GC_UNUSED = 37,

	HEADER_GC_SHOP = 38,
	HEADER_GC_SHOP_SIGN = 39,

	HEADER_GC_DUEL_START = 40,
	HEADER_GC_PVP = 41,
	HEADER_GC_EXCHANGE = 42,
	HEADER_GC_CHARACTER_POSITION = 43,

	HEADER_GC_PING = 44,
	HEADER_GC_SCRIPT = 45,
	HEADER_GC_QUEST_CONFIRM = 46,

	//HEADER_GC_UNUSED = 47,
	//HEADER_GC_UNUSED = 48,
	//HEADER_GC_UNUSED = 49,
	//HEADER_GC_UNUSED = 50,
	//HEADER_GC_UNUSED = 51,
	//HEADER_GC_UNUSED = 52,
	//HEADER_GC_UNUSED = 53,
#if defined(__ENABLE_SKILL_SELECT__)
	HEADER_GC_SKILL_SELECT = 54,
#else
	//HEADER_GC_UNUSED = 54,
#endif
	//HEADER_GC_UNUSED = 55,
	//HEADER_GC_UNUSED = 56,
	//HEADER_GC_UNUSED = 57,
#if defined(ENABLE_SEND_TARGET_INFO)
	HEADER_GC_TARGET_INFO = 58,
#endif
	//HEADER_GC_UNUSED = 59,
	//HEADER_GC_UNUSED = 60,
	HEADER_GC_MOUNT = 61,
	HEADER_GC_OWNERSHIP = 62,
	HEADER_GC_TARGET = 63,
	//HEADER_GC_UNUSED = 64,
	HEADER_GC_WARP = 65,
	//HEADER_GC_UNUSED = 66,
	//HEADER_GC_UNUSED = 67,
	//HEADER_GC_UNUSED = 68,
	HEADER_GC_ADD_FLY_TARGETING = 69,

	HEADER_GC_CREATE_FLY = 70,
	HEADER_GC_FLY_TARGETING = 71,
	HEADER_GC_SKILL_LEVEL = 72,
	HEADER_GC_SKILL_COOLTIME_END = 73,
	HEADER_GC_MESSENGER = 74,
	HEADER_GC_GUILD = 75,
	HEADER_GC_SKILL_LEVEL_NEW = 76,

	HEADER_GC_PARTY_INVITE = 77,
	HEADER_GC_PARTY_ADD = 78,
	HEADER_GC_PARTY_UPDATE = 79,
	HEADER_GC_PARTY_REMOVE = 80,

	HEADER_GC_QUEST_INFO = 81,
	HEADER_GC_REQUEST_MAKE_GUILD = 82,
	HEADER_GC_PARTY_PARAMETER = 83,
#if defined(WJ_SHOW_PARTY_ON_MINIMAP)
	HEADER_GC_PARTY_POSITION_INFO = 84,
#endif

	HEADER_GC_SAFEBOX_MONEY_CHANGE = 84,
	HEADER_GC_SAFEBOX_SET = 85,
	HEADER_GC_SAFEBOX_DEL = 86,
	HEADER_GC_SAFEBOX_WRONG_PASSWORD = 87,
	HEADER_GC_SAFEBOX_SIZE = 88,

	HEADER_GC_FISHING = 89,

	HEADER_GC_EMPIRE = 90,

	HEADER_GC_PARTY_LINK = 91,
	HEADER_GC_PARTY_UNLINK = 92,
	//HEADER_GC_UNUSED = 93,
	//HEADER_GC_UNUSED = 94,
	HEADER_GC_REFINE_INFORMATION = 95,
	HEADER_GC_OBSERVER_ADD = 96,
	HEADER_GC_OBSERVER_REMOVE = 97,
	HEADER_GC_OBSERVER_MOVE = 98,
	HEADER_GC_VIEW_EQUIP = 99,

	HEADER_GC_MARK_BLOCK = 100,
	HEADER_GC_MARK_DIFF_DATA = 101,
	HEADER_GC_MARK_IDXLIST = 102,
	//HEADER_GC_UNUSED = 103,
	//HEADER_GC_UNUSED = 104,
	//HEADER_GC_SLOW_TIMER = 105,
	HEADER_GC_TIME = 106,
	HEADER_GC_CHANGE_NAME = 107,
	//HEADER_GC_UNUSED = 108,
	//HEADER_GC_UNUSED = 109,

	HEADER_GC_DUNGEON = 110,

	HEADER_GC_WALK_MODE = 111,
	HEADER_GC_CHANGE_SKILL_GROUP = 112,
	HEADER_GC_MAIN_CHARACTER2_EMPIRE = 113,

	HEADER_GC_SEPCIAL_EFFECT = 114,
	HEADER_GC_NPC_POSITION = 115,

	//HEADER_GC_CHINA_MATRIX_CARD = 116,
	HEADER_GC_CHARACTER_UPDATE2 = 117,
	HEADER_GC_LOGIN_KEY = 118,

	HEADER_GC_REFINE_INFORMATION_NEW = 119,
	HEADER_GC_CHARACTER_ADD2 = 120,
	HEADER_GC_CHANNEL = 121,

	HEADER_GC_MALL_OPEN = 122,

	HEADER_GC_TARGET_UPDATE = 123,
	HEADER_GC_TARGET_DELETE = 124,
	HEADER_GC_TARGET_CREATE_NEW = 125,

	HEADER_GC_AFFECT_ADD = 126,
	HEADER_GC_AFFECT_REMOVE = 127,

	HEADER_GC_MALL_SET = 128,
	HEADER_GC_MALL_DEL = 129,

	HEADER_GC_LAND_LIST = 130,
	HEADER_GC_LOVER_INFO = 131,
	HEADER_GC_LOVE_POINT_UPDATE = 132,

	HEADER_GC_GUILD_SYMBOL_DATA = 133,

	// MINING
	HEADER_GC_DIG_MOTION = 134,
	// END_OF_MINING

	HEADER_GC_DAMAGE_INFO = 135,
	HEADER_GC_CHAR_ADDITIONAL_INFO = 136,

	// SUPPORT_BGM
	HEADER_GC_MAIN_CHARACTER3_BGM = 137,
	HEADER_GC_MAIN_CHARACTER4_BGM_VOL = 138,
	// END_OF_SUPPORT_BGM

	//HEADER_GC_UNUSED = 142,
	//HEADER_GC_UNUSED = 143,
	//HEADER_GC_UNUSED = 144,
	//HEADER_GC_UNUSED = 145,
	//HEADER_GC_UNUSED = 149,

	HEADER_GC_AUTH_SUCCESS = 150,
	HEADER_GC_PANAMA_PACK = 151,

	// HYBRID CRYPT
	HEADER_GC_HYBRIDCRYPT_KEYS = 152,
	HEADER_GC_HYBRIDCRYPT_SDB = 153, // SDB means Supplmentary Data Blocks
	// HYBRID CRYPT

	//HEADER_GC_AUTH_SUCCESS_OPENID = 154,
#if defined(ENABLE_RIDING_EXTENDED)
	HEADER_GC_MOUNT_UP_GRADE = 155,
	HEADER_GC_MOUNT_UP_GRADE_CHAT = 156,
#endif
	//HEADER_GC_UNUSED = 158,
	//HEADER_GC_UNUSED = 159,
#ifdef ENABLE_EVENT_MANAGER
	HEADER_GC_EVENT_INFO = 158,
	HEADER_GC_EVENT_RELOAD = 159,
#endif
	HEADER_GC_WHISPER_DETAILS = 160,
#if defined(ENABLE_GEM_SYSTEM)
	HEADER_GC_GEM_SHOP_OPEN = 161,
	HEADER_GC_GEM_SHOP_REFRESH = 162,
	HEADER_GC_GEM_SHOP_BUY = 163,
	HEADER_GC_GEM_SHOP_ADD = 164,
#endif
	//HEADER_GC_UNUSED = 165,
	//HEADER_GC_UNUSED = 166,
	//HEADER_GC_UNUSED = 167,
	//HEADER_GC_UNUSED = 168,
	//HEADER_GC_UNUSED = 169,
	//HEADER_GC_UNUSED = 170,
	//HEADER_GC_UNUSED = 171,
#ifdef ENABLE_SWITCHBOT
	HEADER_GC_SWITCHBOT = 175,
#else
	//HEADER_GC_UNUSED = 175,
#endif
	//HEADER_GC_UNUSED = 176,
	//HEADER_GC_UNUSED = 177,
#if defined(ENABLE_GROWTH_PET_SYSTEM)
	HEADER_GC_GROWTH_PET = 178,
	HEADER_GC_GROWTH_PET_INFO = 179,
	HEADER_GC_GROWTH_PET_HATCHING = 180,
	HEADER_GC_GROWTH_PET_UPGRADE_SKILL_REQUEST = 181,
	HEADER_GC_GROWTH_PET_FEED_RESULT = 182,
	HEADER_GC_GROWTH_PET_NAME_CHANGE_RESULT = 183,
	HEADER_GC_GROWTH_ATTR_DETERMINE_RESULT = 184,
	HEADER_GC_GROWTH_ATTR_CHANGE_RESULT = 185,
	HEADER_GC_GROWTH_PET_REVIVE_RESULT = 186,
#endif

	HEADER_GC_HWID = 190,
	//HEADER_GC_UNUSED = 191,
	//HEADER_GC_UNUSED = 192,
	//HEADER_GC_UNUSED = 193,
	//HEADER_GC_UNUSED = 194,
	//HEADER_GC_UNUSED = 195,
	//HEADER_GC_UNUSED = 196,
	//HEADER_GC_UNUSED = 197,
#if defined(ENABLE_REFINE_ELEMENT)
	HEADER_GC_REFINE_ELEMENT = 198,
#endif
	//HEADER_GC_UNUSED = 199,

	// ROULETTE
	HEADER_GC_ROULETTE = 200,
	// END_ROULETTE

	//HEADER_GC_RUNUP_MATRIX_QUIZ = 201,
	//HEADER_GC_NEWCIBN_PASSPOD_REQUEST = 202,
	//HEADER_GC_NEWCIBN_PASSPOD_FAILURE = 203,

	//HEADER_GC_UNUSED = 204,
	//HEADER_GC_UNUSED = 205,
	//HEADER_GC_UNUSED = 206,
	//HEADER_GC_UNUSED = 207,

	HEADER_GC_SPECIFIC_EFFECT = 208,

	HEADER_GC_DRAGON_SOUL_REFINE = 209,
	HEADER_GC_RESPOND_CHANNELSTATUS = 210,

#if defined(ENABLE_PREMIUM_PRIVATE_SHOP)
	HEADER_GC_PRIVATE_SHOP = 211,
#endif

#if defined(ENABLE_DROP_DESTROY_TIME)
	HEADER_GC_ITEM_DESTROY_TIME = 212,
#endif

#if defined(ENABLE_ENTITY_PRELOADING)
	HEADER_GC_PRELOAD_ENTITIES = 213,
#endif
	//HEADER_GC_UNUSED = 214,
#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
	HEADER_GC_ACCE = 215,
#endif
	HEADER_GC_REQUEST_CHANGE_LANGUAGE = 216,
#if defined(ENABLE_LUCKY_BOX)
	HEADER_GC_LUCKY_BOX = 217,
#endif
#ifdef ENABLE_SHOW_CHEST_DROP
	HEADER_GC_CHEST_DROP_INFO = 219,
#else
	//HEADER_GC_UNUSED = 219,
#endif
	//HEADER_GC_UNUSED = 220,
#if defined(ENABLE_MAILBOX)
	HEADER_GC_MAILBOX_PROCESS = 221,
	HEADER_GC_MAILBOX = 222,
	HEADER_GC_MAILBOX_ADD_DATA = 223,
	HEADER_GC_MAILBOX_ALL = 224,
	HEADER_GC_MAILBOX_UNREAD = 225,
#endif
#if defined(ENABLE_CUBE_RENEWAL)
	HEADER_GC_CUBE_RENEWAL = 226,
#endif
#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
	HEADER_GC_CHANGE_LOOK_SET = 228,
	HEADER_GC_CHANGE_LOOK_DEL = 229,
	HEADER_GC_CHANGE_LOOK_FREE_SET = 230,
	HEADER_GC_CHANGE_LOOK_FREE_DEL = 231,
#endif
#if defined(ENABLE_AURA_COSTUME_SYSTEM)
	HEADER_GC_AURA = 232,
#endif
	//HEADER_GC_UNUSED = 235,
	//HEADER_GC_UNUSED = 236,
	//HEADER_GC_UNUSED = 237,

	//HEADER_GC_UNUSED = 239,
#if defined(ENABLE_LOOTING_SYSTEM)
	HEADER_GC_LOOT_FILTER = 240,
#endif
	//HEADER_GC_UNUSED = 241,
	//HEADER_GC_UNUSED = 242,
	//HEADER_GC_UNUSED = 243,
	//HEADER_GC_UNUSED = 244,
	//HEADER_GC_UNUSED = 245,
	//HEADER_GC_UNUSED = 246,
	//HEADER_GC_UNUSED = 247,
#if defined(ENABLE_TREASURE_HUNT)
	HEADER_GC_TREASURE_HUNT = 247,
#endif
	//HEADER_GC_UNUSED = 248,
	//HEADER_GC_UNUSED = 249,

#if defined(__IMPROVED_PACKET_ENCRYPTION__)
	HEADER_GC_KEY_AGREEMENT_COMPLETED = 0xfa, // __IMPROVED_PACKET_ENCRYPTION__ // 250
	HEADER_GC_KEY_AGREEMENT = 0xfb, // __IMPROVED_PACKET_ENCRYPTION__ // 251
#endif
	HEADER_GC_HANDSHAKE_OK = 0xfc, // 252
	HEADER_GC_PHASE = 0xfd, // 253
	HEADER_GC_BINDUDP = 0xfe, // 254
	HEADER_GC_HANDSHAKE = 0xff, // 255
};

enum
{
	ID_MAX_NUM = 30,
	PASS_MAX_NUM = 16,
	CHAT_MAX_NUM = 128,
	PATH_NODE_MAX_NUM = 64,
	SHOP_SIGN_MAX_LEN = 32,

	PLAYER_PER_ACCOUNT3 = 3,
#if !defined(ENABLE_PLAYER_PER_ACCOUNT5)
	PLAYER_PER_ACCOUNT4 = 4,
#else
	PLAYER_PER_ACCOUNT4 = 5,
	PLAYER_PER_ACCOUNT5 = 5,
#endif

	PLAYER_ITEM_SLOT_MAX_NUM = 20,

	QUICKSLOT_MAX_LINE = 4,
	QUICKSLOT_MAX_COUNT_PER_LINE = 8,
	QUICKSLOT_MAX_COUNT = QUICKSLOT_MAX_LINE * QUICKSLOT_MAX_COUNT_PER_LINE,

	QUICKSLOT_MAX_NUM = 36,

#if defined(ENABLE_SHOPEX_RENEWAL)
	SHOP_HOST_ITEM_MAX = 80,
#endif
	SHOP_HOST_ITEM_MAX_NUM = 40,
#if defined(ENABLE_GEM_SYSTEM)
	GEM_SHOP_HOST_ITEM_MAX_NUM = 9,
#endif

	METIN_SOCKET_COUNT = 6,

	PARTY_AFFECT_SLOT_MAX_NUM = 7,

	GUILD_GRADE_NAME_MAX_LEN = 8,
	GUILD_NAME_MAX_LEN = 12,
	GUILD_GRADE_COUNT = 15,
	GULID_COMMENT_MAX_LEN = 50,

	MARK_CRC_NUM = 8 * 8,
	MARK_DATA_SIZE = 16 * 12,
	SYMBOL_DATA_SIZE = 128 * 256,
	QUEST_INPUT_STRING_MAX_NUM = 64,
	QUEST_NAME_MAX_NUM = 64,

	PRIVATE_CODE_LENGTH = 8,
	HWID_MAX_NUM = 128,

	REFINE_MATERIAL_MAX_NUM = 5,

	WEAR_MAX_NUM = CItemData::WEAR_MAX_NUM,

	SHOP_TAB_NAME_MAX = 32,
	SHOP_TAB_COUNT_MAX = 3,

#if defined(ENABLE_PREMIUM_PRIVATE_SHOP)
	PRIVATE_SHOP_PAGE_MAX_NUM = 2,
	PRIVATE_SHOP_WIDTH = 5,
	PRIVATE_SHOP_HEIGHT = 8,
	PRIVATE_SHOP_PAGE_ITEM_MAX_NUM = PRIVATE_SHOP_WIDTH * PRIVATE_SHOP_HEIGHT,
	PRIVATE_SHOP_HOST_ITEM_MAX_NUM = (PRIVATE_SHOP_WIDTH * PRIVATE_SHOP_HEIGHT) * PRIVATE_SHOP_PAGE_MAX_NUM,

	TITLE_MAX_LEN = 32,
	TITLE_MIN_LEN = 3,
#endif
};

#pragma pack(push)
#pragma pack(1)

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Mark
typedef struct command_mark_login
{
	BYTE header;
	DWORD handle;
	DWORD random_key;
} TPacketCGMarkLogin;

typedef struct command_mark_upload
{
	BYTE header;
	DWORD gid;
	BYTE image[16 * 12 * 4];
} TPacketCGMarkUpload;

typedef struct command_mark_idxlist
{
	BYTE header;
} TPacketCGMarkIDXList;

typedef struct command_mark_crclist
{
	BYTE header;
	BYTE imgIdx;
	DWORD crclist[80];
} TPacketCGMarkCRCList;

typedef struct packet_mark_idxlist
{
	BYTE header;
	DWORD bufSize;
	WORD count;
} TPacketGCMarkIDXList;

typedef struct packet_mark_block
{
	BYTE header;
	DWORD bufSize;
	BYTE imgIdx;
	DWORD count;
} TPacketGCMarkBlock;

typedef struct command_symbol_upload
{
	BYTE header;
	WORD size;
	DWORD handle;
} TPacketCGSymbolUpload;

typedef struct command_symbol_crc
{
	BYTE header;
	DWORD dwGuildID;
	DWORD dwCRC;
	DWORD dwSize;
} TPacketCGSymbolCRC;

typedef struct packet_symbol_data
{
	BYTE header;
	WORD size;
	DWORD guild_id;
} TPacketGCGuildSymbolData;

typedef struct packet_observer_add
{
	BYTE header;
	DWORD vid;
	WORD x;
	WORD y;
} TPacketGCObserverAdd;

typedef struct packet_observer_move
{
	BYTE header;
	DWORD vid;
	WORD x;
	WORD y;
} TPacketGCObserverMove;

typedef struct packet_observer_remove
{
	BYTE header;
	DWORD vid;
} TPacketGCObserverRemove;

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// To Server
typedef struct command_checkin
{
	BYTE header;
	char name[ID_MAX_NUM + 1];
	char pwd[PASS_MAX_NUM + 1];
} TPacketCGCheckin;

typedef struct command_login
{
	BYTE header;
	char name[ID_MAX_NUM + 1];
	char pwd[PASS_MAX_NUM + 1];
} TPacketCGLogin;

// start
typedef struct command_login2
{
	BYTE header;
	char name[ID_MAX_NUM + 1];
	DWORD login_key;
	DWORD adwClientKey[4];
} TPacketCGLogin2;

typedef struct command_login3
{
	BYTE header;
	char name[ID_MAX_NUM + 1];
	char pwd[PASS_MAX_NUM + 1];
	DWORD adwClientKey[4];
	char hwid[HWID_MAX_NUM + 1];
	BYTE bLanguage;
} TPacketCGLogin3;
// end

typedef struct command_direct_enter
{
	BYTE bHeader;
	char login[ID_MAX_NUM + 1];
	char passwd[PASS_MAX_NUM + 1];
	BYTE index;
} TPacketCGDirectEnter;

typedef struct command_player_select
{
	BYTE header;
	BYTE player_index;
} TPacketCGSelectCharacter;

typedef struct command_attack
{
	BYTE header;
	BYTE bType;
	DWORD dwVictimVID;
	BYTE bCRCMagicCubeProcPiece;
	BYTE bCRCMagicCubeFilePiece;
} TPacketCGAttack;

typedef struct command_chat
{
	BYTE header;
	WORD length;
	BYTE type;
} TPacketCGChat;

typedef struct command_whisper
{
	BYTE bHeader;
	WORD wSize;
	char szNameTo[CHARACTER_NAME_MAX_LEN + 1];
} TPacketCGWhisper;

enum EBattleMode
{
	BATTLEMODE_ATTACK = 0,
	BATTLEMODE_DEFENSE = 1,
};

typedef struct command_EnterFrontGame
{
	BYTE header;
} TPacketCGEnterFrontGame;

typedef struct command_item_use
{
	BYTE header;
	TItemPos pos;
} TPacketCGItemUse;

typedef struct command_item_use_to_item
{
	BYTE header;
	TItemPos source_pos;
	TItemPos target_pos;
} TPacketCGItemUseToItem;

typedef struct command_item_drop
{
	BYTE header;
	TItemPos pos;
	DWORD elk;
#if defined(ENABLE_CHEQUE_SYSTEM)
	DWORD cheque;
#endif
} TPacketCGItemDrop;

typedef struct command_item_drop2
{
	BYTE header;
	TItemPos pos;
	DWORD gold;
#if defined(ENABLE_CHEQUE_SYSTEM)
	DWORD cheque;
#endif
	WORD count;
} TPacketCGItemDrop2;

#if defined(ENABLE_NEW_DROP_DIALOG)
typedef struct command_item_destroy
{
	BYTE header;
	TItemPos pos;
} TPacketCGItemDestroy;
#endif

typedef struct command_item_move
{
	BYTE header;
	TItemPos pos;
	TItemPos change_pos;
	WORD num;
} TPacketCGItemMove;

#if defined(ENABLE_EXTEND_INVEN_SYSTEM)
typedef struct inventory_unlock
{
	BYTE header;
} TPacketCGInventory;
#endif

typedef struct command_item_pickup
{
	BYTE header;
	DWORD vid;
} TPacketCGItemPickUp;

typedef struct command_quickslot_add
{
	BYTE header;
	BYTE pos;
	TQuickSlot slot;
}TPacketCGQuickSlotAdd;

#if defined(ENABLE_GEM_SYSTEM)
enum
{
	GEM_SHOP_SUBHEADER_CG_BUY,
	GEM_SHOP_SUBHEADER_CG_ADD,
	GEM_SHOP_SUBHEADER_CG_REFRESH,
};

typedef struct command_gem_shop
{
	BYTE header;
	BYTE subheader;
} TPacketCGGemShop;

typedef struct command_gem_shop_items
{
	BYTE header;
	int nextRefreshTime;
	BYTE bGemShopOpenSlotCount;
	BYTE bGemShopOpenSlotItemCount[GEM_SHOP_HOST_ITEM_MAX_NUM];
	TGemShopItem gemShopItems[GEM_SHOP_HOST_ITEM_MAX_NUM];
} TPacketGCGemShopItems;

typedef struct command_gem_shop_buy
{
	BYTE header;
	BYTE bSlotIndex;
	BYTE bEnable;
} TPacketGCGemShopBuy;

typedef struct command_gem_shop_add
{
	BYTE header;
	BYTE bSlotIndex;
	BYTE bEnable;
} TPacketGCGemShopAdd;

typedef struct command_script_select_item_ex
{
	BYTE header;
	DWORD selection;
} TPacketCGScriptSelectItemEx;
#endif

typedef struct command_quickslot_del
{
	BYTE header;
	BYTE pos;
}TPacketCGQuickSlotDel;

typedef struct command_quickslot_swap
{
	BYTE header;
	BYTE pos;
	BYTE change_pos;
}TPacketCGQuickSlotSwap;

typedef struct command_on_click
{
	BYTE header;
	DWORD vid;
} TPacketCGOnClick;

#if defined(ENABLE_LUCKY_BOX)
enum ELUCKY_BOX_ACTION
{
	LUCKY_BOX_ACTION_RETRY,
	LUCKY_BOX_ACTION_RECEIVE,
};

typedef struct SPacketCGLuckyBox
{
	BYTE bHeader;
	BYTE bAction;
} TPacketCGLuckyBox;

typedef struct SPacketGCLuckyBox
{
	BYTE bHeader;
	DWORD dwVNum;
	BYTE bCount;
	int iNeedMoney;
	WORD wSlotIndex;
} TPacketGCLuckyBox;
#endif

enum
{
	SHOP_SUBHEADER_CG_END,
	SHOP_SUBHEADER_CG_BUY,
	SHOP_SUBHEADER_CG_SELL,
	SHOP_SUBHEADER_CG_SELL2,
};

typedef struct command_shop
{
	BYTE header;
	WORD subheader;
} TPacketCGShop;

typedef struct command_shop_sell
{
	WORD wPos;
	WORD wCount;
	BYTE bType;
} TPacketCGShopSell;

enum
{
	EXCHANGE_SUBHEADER_CG_START, // arg1 == vid of target character
	EXCHANGE_SUBHEADER_CG_ITEM_ADD, // arg1 == position of item
	EXCHANGE_SUBHEADER_CG_ITEM_DEL, // arg1 == position of item
	EXCHANGE_SUBHEADER_CG_ELK_ADD, // arg1 == amount of elk
#if defined(ENABLE_CHEQUE_SYSTEM)
	EXCHANGE_SUBHEADER_CG_CHEQUE_ADD, // arg1 == amount of cheque
#endif
	EXCHANGE_SUBHEADER_CG_ACCEPT, // arg1 == not used
	EXCHANGE_SUBHEADER_CG_CANCEL, // arg1 == not used
};

typedef struct command_exchange
{
	BYTE header;
	BYTE subheader;
	DWORD arg1;
	BYTE arg2;
	TItemPos Pos;
#if defined(ENABLE_SAFEBOX_IMPROVING)
	bool SelectPosAuto;
#endif
} TPacketCGExchange;

typedef struct command_position
{
	BYTE header;
	BYTE position;
} TPacketCGPosition;

typedef struct command_script_answer
{
	BYTE header;
	BYTE answer;
} TPacketCGScriptAnswer;

typedef struct command_script_button
{
	BYTE header;
	unsigned int idx;
} TPacketCGScriptButton;

typedef struct command_target
{
	BYTE header;
	DWORD dwVID;
} TPacketCGTarget;

typedef struct command_move
{
	BYTE bHeader;
	BYTE bFunc;
	BYTE bArg;
	BYTE bRot;
	LONG lX;
	LONG lY;
	DWORD dwTime;
} TPacketCGMove;

typedef struct command_sync_position_element
{
	DWORD dwVID;
	long lX;
	long lY;
} TPacketCGSyncPositionElement;

typedef struct command_sync_position
{
	BYTE bHeader;
	WORD wSize;
} TPacketCGSyncPosition;

typedef struct command_fly_targeting
{
	BYTE bHeader;
	DWORD dwTargetVID;
	long lX;
	long lY;
} TPacketCGFlyTargeting;

typedef struct packet_fly_targeting
{
	BYTE bHeader;
	DWORD dwShooterVID;
	DWORD dwTargetVID;
	long lX;
	long lY;
} TPacketGCFlyTargeting;

typedef struct packet_shoot
{
	BYTE bHeader;
	BYTE bType;
} TPacketCGShoot;

typedef struct command_warp
{
	BYTE bHeader;
} TPacketCGWarp;

enum
{
#if defined(ENABLE_MESSENGER_GM)
	MESSENGER_SUBHEADER_GC_GM_LIST,
	MESSENGER_SUBHEADER_GC_GM_LOGIN,
	MESSENGER_SUBHEADER_GC_GM_LOGOUT,
#endif
#if defined(ENABLE_MESSENGER_BLOCK)
	MESSENGER_SUBHEADER_GC_BLOCK_LIST,
	MESSENGER_SUBHEADER_GC_BLOCK_LOGIN,
	MESSENGER_SUBHEADER_GC_BLOCK_LOGOUT,
	MESSENGER_SUBHEADER_GC_BLOCK_INVITE, //not used
#endif
	MESSENGER_SUBHEADER_GC_LIST,
	MESSENGER_SUBHEADER_GC_LOGIN,
	MESSENGER_SUBHEADER_GC_LOGOUT,
	MESSENGER_SUBHEADER_GC_INVITE,
#if defined(ENABLE_MESSENGER_RENEWAL)
	MESSENGER_SUBHEADER_GC_CONNECTION_STATE,
	MESSENGER_SUBHEADER_GC_MY_STATUS_MESSAGE,
	MESSENGER_SUBHEADER_GC_STATUS_MESSAGE,
	MESSENGER_SUBHEADER_GC_RENEWAL_DETAILS,
#endif
};

#if defined(ENABLE_MESSENGER_RENEWAL)
enum EMessengerConnectionState
{
	MESSENGER_CONNECTION_STATE_CONNECT = 0,
	MESSENGER_CONNECTION_STATE_LEFT_SEAT = 1,
	MESSENGER_CONNECTION_STATE_AUTO_HUNT = 2,
	MESSENGER_CONNECTION_STATE_SHOP_OPEN = 3,
	MESSENGER_CONNECTION_STATE_DISCONNECT = 4,
};

enum
{
	MESSENGER_STATUS_MESSAGE_MAX_LEN = 50,
};

typedef struct packet_messenger_renewal_info
{
	char szName[CHARACTER_NAME_MAX_LEN + 1];
	BYTE bConnected;
	BYTE bLevel;
	BYTE bIsConqueror;
	BYTE bChannel;
	long lMapIndex;
	BYTE bConnectionState;
	char szStatusMessage[MESSENGER_STATUS_MESSAGE_MAX_LEN + 1];
} TPacketGCMessengerRenewalInfo;

typedef struct packet_messenger_my_status_message
{
	char szStatusMessage[MESSENGER_STATUS_MESSAGE_MAX_LEN + 1];
} TPacketGCMessengerMyStatusMessage;

typedef struct packet_messenger_status_message
{
	char szName[CHARACTER_NAME_MAX_LEN + 1];
	char szStatusMessage[MESSENGER_STATUS_MESSAGE_MAX_LEN + 1];
} TPacketGCMessengerStatusMessage;

typedef struct command_messenger_set_connection_state
{
	BYTE bConnectionState;
} TPacketCGMessengerSetConnectionState;

typedef struct command_messenger_set_status_message
{
	char szStatusMessage[MESSENGER_STATUS_MESSAGE_MAX_LEN + 1];
} TPacketCGMessengerSetStatusMessage;
#endif

typedef struct packet_messenger
{
	BYTE header;
	WORD size;
	BYTE subheader;
} TPacketGCMessenger;

typedef struct packet_messenger_list_offline
{
	BYTE connected; // always 0
	BYTE length;
} TPacketGCMessengerListOffline;

#if defined(ENABLE_MESSENGER_GM)
typedef struct packet_messenger_gm_list_offline
{
	BYTE connected; // always 0
	BYTE length;
} TPacketGCMessengerGMListOffline;

typedef struct packet_messenger_gm_list_online
{
	BYTE connected; // always 1
	BYTE length;
} TPacketGCMessengerGMListOnline;
#endif

#if defined(ENABLE_MESSENGER_BLOCK)
typedef struct packet_messenger_block_list_offline
{
	BYTE connected; // always 0
	BYTE length;
} TPacketGCMessengerBlockListOffline;

typedef struct packet_messenger_block_list_online
{
	BYTE connected; // always 1
	BYTE length;
} TPacketGCMessengerBlockListOnline;
#endif

enum
{
	MESSENGER_CONNECTED_STATE_OFFLINE,
	MESSENGER_CONNECTED_STATE_ONLINE,
};

typedef struct packet_messenger_list_online
{
	BYTE connected;
	BYTE length;
	//BYTE length_char_name;
} TPacketGCMessengerListOnline;

typedef struct packet_messenger_login
{
	//BYTE length_login;
	//BYTE length_char_name;
	BYTE length;
} TPacketGCMessengerLogin;

typedef struct packet_messenger_logout
{
	BYTE length;
} TPacketGCMessengerLogout;

enum
{
#if defined(ENABLE_MESSENGER_BLOCK)
	MESSENGER_SUBHEADER_CG_BLOCK_ADD_BY_VID,
	MESSENGER_SUBHEADER_CG_BLOCK_ADD_BY_NAME,
	MESSENGER_SUBHEADER_CG_BLOCK_REMOVE,
#endif
	MESSENGER_SUBHEADER_CG_ADD_BY_VID,
	MESSENGER_SUBHEADER_CG_ADD_BY_NAME,
	MESSENGER_SUBHEADER_CG_REMOVE,
	MESSENGER_SUBHEADER_CG_INVITE_ANSWER,
#if defined(ENABLE_MESSENGER_RENEWAL)
	MESSENGER_SUBHEADER_CG_SET_CONNECTION_STATE,
	MESSENGER_SUBHEADER_CG_SET_STATUS_MESSAGE,
	MESSENGER_SUBHEADER_CG_DELETE_STATUS_MESSAGE,
#endif
};

typedef struct command_messenger
{
	BYTE header;
	BYTE subheader;
} TPacketCGMessenger;

typedef struct command_messenger_remove
{
	BYTE length;
} TPacketCGMessengerRemove;

enum
{
	SAFEBOX_MONEY_STATE_SAVE,
	SAFEBOX_MONEY_STATE_WITHDRAW,
};

typedef struct command_safebox_money
{
	BYTE bHeader;
	BYTE bState;
	DWORD dwMoney;
} TPacketCGSafeboxMoney;

typedef struct command_safebox_checkout
{
	BYTE bHeader;
#if defined(ENABLE_EXTEND_SAFEBOX_SYSTEM)
	DWORD bSafePos;
#else
	BYTE bSafePos;
#endif
	TItemPos ItemPos;
#if defined(ENABLE_SAFEBOX_IMPROVING)
	bool SelectPosAuto;
#endif
} TPacketCGSafeboxCheckout;

typedef struct command_safebox_checkin
{
	BYTE bHeader;
#if defined(ENABLE_EXTEND_SAFEBOX_SYSTEM)
	DWORD bSafePos;
#else
	BYTE bSafePos;
#endif
	TItemPos ItemPos;
#if defined(ENABLE_SAFEBOX_IMPROVING)
	bool SelectPosAuto;
#endif
} TPacketCGSafeboxCheckin;

typedef struct command_mall_checkout
{
	BYTE bHeader;
#if defined(ENABLE_EXTEND_MALLBOX_SYSTEM)
	DWORD bMallPos;
#else
	BYTE bMallPos;
#endif
	TItemPos ItemPos;
#if defined(ENABLE_SAFEBOX_IMPROVING)
	bool SelectPosAuto;
#endif
} TPacketCGMallCheckout;

///////////////////////////////////////////////////////////////////////////////////
// Party
typedef struct command_use_skill
{
	BYTE bHeader;
	DWORD dwVnum;
	DWORD dwTargetVID;
} TPacketCGUseSkill;

typedef struct command_party_invite
{
	BYTE header;
	DWORD vid;
} TPacketCGPartyInvite;

typedef struct command_party_invite_answer
{
	BYTE header;
	DWORD leader_pid;
	BYTE accept;
} TPacketCGPartyInviteAnswer;

typedef struct command_party_remove
{
	BYTE header;
	DWORD pid;
} TPacketCGPartyRemove;

typedef struct command_party_set_state
{
	BYTE byHeader;
	DWORD dwVID;
	BYTE byState;
	BYTE byFlag;
} TPacketCGPartySetState;

typedef struct packet_party_link
{
	BYTE header;
	DWORD pid;
	DWORD vid;
#if defined(WJ_SHOW_PARTY_ON_MINIMAP)
	long mapIdx;
	BYTE channel;
#endif
} TPacketGCPartyLink;

typedef struct packet_party_unlink
{
	BYTE header;
	DWORD pid;
	DWORD vid;
} TPacketGCPartyUnlink;

typedef struct command_party_use_skill
{
	BYTE byHeader;
	BYTE bySkillIndex;
	DWORD dwTargetVID;
} TPacketCGPartyUseSkill;

enum
{
	GUILD_SUBHEADER_CG_ADD_MEMBER,
	GUILD_SUBHEADER_CG_REMOVE_MEMBER,
	GUILD_SUBHEADER_CG_CHANGE_GRADE_NAME,
	GUILD_SUBHEADER_CG_CHANGE_GRADE_AUTHORITY,
	GUILD_SUBHEADER_CG_OFFER,
	GUILD_SUBHEADER_CG_POST_COMMENT,
	GUILD_SUBHEADER_CG_DELETE_COMMENT,
	GUILD_SUBHEADER_CG_REFRESH_COMMENT,
	GUILD_SUBHEADER_CG_CHANGE_MEMBER_GRADE,
	GUILD_SUBHEADER_CG_USE_SKILL,
	GUILD_SUBHEADER_CG_CHANGE_MEMBER_GENERAL,
	GUILD_SUBHEADER_CG_GUILD_INVITE_ANSWER,
	GUILD_SUBHEADER_CG_CHARGE_GSP,
	GUILD_SUBHEADER_CG_DEPOSIT_MONEY,
	GUILD_SUBHEADER_CG_WITHDRAW_MONEY,
};

typedef struct command_guild
{
	BYTE byHeader;
	BYTE bySubHeader;
} TPacketCGGuild;

typedef struct command_guild_answer_make_guild
{
	BYTE header;
	char guild_name[GUILD_NAME_MAX_LEN + 1];
} TPacketCGAnswerMakeGuild;

typedef struct command_give_item
{
	BYTE byHeader;
	DWORD dwTargetVID;
	TItemPos ItemPos;
	WORD byItemCount;
} TPacketCGGiveItem;

typedef struct SPacketCGHack
{
	BYTE bHeader;
	char szBuf[255 + 1];
} TPacketCGHack;

typedef struct command_dungeon
{
	BYTE bHeader;
	WORD size;
} TPacketCGDungeon;

// Private Shop
typedef struct SShopItemTable
{
	DWORD vnum;
	WORD count;

	TItemPos pos; // PC
	DWORD price; // PC
#if defined(ENABLE_CHEQUE_SYSTEM)
	DWORD price_cheque;
#endif
	BYTE display_pos; // PC
} TShopItemTable;

typedef struct SPacketCGMyShop
{
	BYTE bHeader;
	char szSign[SHOP_SIGN_MAX_LEN + 1];
	WORD wCount; // count of TShopItemTable, max 39
} TPacketCGMyShop;

#if defined(ENABLE_MYSHOP_DECO)
typedef struct SPacketCGMyShopDeco
{
	BYTE bHeader;
	BYTE bType;
	DWORD dwPolyVnum;
} TPacketCGMyShopDeco;
#endif

typedef struct SPacketCGRefine
{
	BYTE header;
	BYTE pos;
	BYTE type;
} TPacketCGRefine;

#if defined(ENABLE_LOOTING_SYSTEM)
typedef struct SPacketCGLootFilter
{
	BYTE header;
	BYTE settings[ELootFilter::LOOT_FILTER_SETTINGS_MAX];
} TPacketCGLootFilter;

typedef struct SPacketGCLootFilter
{
	BYTE header;
	bool enable;
	DWORD vid;
} TPacketGCLootFilter;
#endif

typedef struct SPacketCGChangeName
{
	BYTE header;
	BYTE index;
	char name[CHARACTER_NAME_MAX_LEN + 1];
} TPacketCGChangeName;

typedef struct command_client_version
{
	BYTE header;
	char filename[32 + 1];
	char timestamp[32 + 1];
} TPacketCGClientVersion;

typedef struct command_client_version2
{
	BYTE header;
	char filename[32 + 1];
	char timestamp[32 + 1];
} TPacketCGClientVersion2;

typedef struct command_crc_report
{
	BYTE header;
	BYTE byPackMode;
	DWORD dwBinaryCRC32;
	DWORD dwProcessCRC32;
	DWORD dwRootPackCRC32;
} TPacketCGCRCReport;

enum EPartyExpDistributionType
{
	PARTY_EXP_DISTRIBUTION_NON_PARITY,
	PARTY_EXP_DISTRIBUTION_PARITY,
};

typedef struct command_party_parameter
{
	BYTE bHeader;
	BYTE bDistributeMode;
} TPacketCGPartyParameter;

typedef struct command_quest_input_string
{
	BYTE bHeader;
	char szString[QUEST_INPUT_STRING_MAX_NUM + 1];
} TPacketCGQuestInputString;

typedef struct command_quest_confirm
{
	BYTE header;
	BYTE answer;
	DWORD requestPID;
} TPacketCGQuestConfirm;

typedef struct command_script_select_item
{
	BYTE header;
	DWORD selection;
} TPacketCGScriptSelectItem;

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// From Server
enum EPhase
{
	PHASE_CLOSE,
	PHASE_HANDSHAKE,
	PHASE_LOGIN,
	PHASE_SELECT,
	PHASE_LOADING,
	PHASE_GAME,
	PHASE_DEAD,

	PHASE_DBCLIENT_CONNECTING,
	PHASE_DBCLIENT,
	PHASE_P2P,
	PHASE_AUTH,
};

typedef struct packet_phase
{
	BYTE header;
	BYTE phase;
} TPacketGCPhase;

typedef struct packet_blank
{
	BYTE header;
} TPacketGCBlank;

typedef struct packet_blank_dynamic
{
	BYTE header;
	WORD size;
} TPacketGCBlankDynamic;

typedef struct packet_header_handshake
{
	BYTE header;
	DWORD dwHandshake;
	DWORD dwTime;
	LONG lDelta;
} TPacketGCHandshake;

typedef struct packet_header_bindudp
{
	BYTE header;
	DWORD addr;
	WORD port;
} TPacketGCBindUDP;

typedef struct packet_header_dynamic_size
{
	BYTE header;
	WORD size;
} TDynamicSizePacketHeader;

#ifdef ENABLE_LARGE_DYNAMIC_PACKET
typedef struct packet_header_large_dynamic_size
{
	BYTE header;
	int size;
} TLargeDynamicSizePacketHeader;
#endif

typedef struct SSimplePlayerInformation
{
	DWORD dwID;
	char szName[CHARACTER_NAME_MAX_LEN + 1];
	BYTE byJob;
	BYTE byLevel;
	DWORD dwPlayMinutes;
	BYTE byST, byHT, byDX, byIQ;
	//WORD wParts[CRaceData::PART_MAX_NUM];
	WORD wMainPart;
	BYTE bChangeName;
	WORD wHairPart;
#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
	WORD wAccePart;
#endif
#if defined(ENABLE_AURA_COSTUME_SYSTEM)
	WORD wAuraPart;
#endif
	BYTE bDummy[4];
	long x, y;
	LONG lAddr;
	WORD wPort;
	BYTE bySkillGroup;
	DWORD dwLastPlay;
#if defined(ENABLE_CONQUEROR_LEVEL)
	BYTE byConquerorLevel;
	BYTE bySungmaStr, bySungmaHp, bySungmaMove, bySungmaImmune;
#endif
} TSimplePlayerInformation;

typedef struct packet_login_success3
{
	BYTE header;
	TSimplePlayerInformation akSimplePlayerInformation[PLAYER_PER_ACCOUNT3];
	DWORD guild_id[PLAYER_PER_ACCOUNT3];
	char guild_name[PLAYER_PER_ACCOUNT3][GUILD_NAME_MAX_LEN + 1];
	DWORD handle;
	DWORD random_key;
} TPacketGCLoginSuccess3;

typedef struct packet_login_success4
{
	BYTE header;
	TSimplePlayerInformation akSimplePlayerInformation[PLAYER_PER_ACCOUNT4];
	DWORD guild_id[PLAYER_PER_ACCOUNT4];
	char guild_name[PLAYER_PER_ACCOUNT4][GUILD_NAME_MAX_LEN + 1];
	DWORD handle;
	DWORD random_key;
} TPacketGCLoginSuccess4;

#if defined(ENABLE_PLAYER_PER_ACCOUNT5)
typedef struct packet_login_success5
{
	BYTE header;
	TSimplePlayerInformation akSimplePlayerInformation[PLAYER_PER_ACCOUNT5];
	DWORD guild_id[PLAYER_PER_ACCOUNT5];
	char guild_name[PLAYER_PER_ACCOUNT5][GUILD_NAME_MAX_LEN + 1];
	DWORD handle;
	DWORD random_key;
} TPacketGCLoginSuccess5;
#endif

enum { LOGIN_STATUS_MAX_LEN = 8 };
typedef struct packet_login_failure
{
	BYTE header;
	char szStatus[LOGIN_STATUS_MAX_LEN + 1];
} TPacketGCLoginFailure;

typedef struct command_player_create
{
	BYTE header;
	BYTE index;
	char name[CHARACTER_NAME_MAX_LEN + 1];
	WORD job;
	BYTE shape;
	BYTE CON;
	BYTE INT;
	BYTE STR;
	BYTE DEX;
} TPacketCGCreateCharacter;

typedef struct command_player_create_success
{
	BYTE header;
	BYTE bAccountCharacterSlot;
	TSimplePlayerInformation kSimplePlayerInfomation;
} TPacketGCPlayerCreateSuccess;

typedef struct command_create_failure
{
	BYTE header;
	BYTE bType;
} TPacketGCCreateFailure;

typedef struct command_player_delete
{
	BYTE header;
	BYTE index;
	char szPrivateCode[PRIVATE_CODE_LENGTH];
} TPacketCGDestroyCharacter;

typedef struct packet_player_delete_success
{
	BYTE header;
	BYTE account_index;
} TPacketGCDestroyCharacterSuccess;

enum
{
	ADD_CHARACTER_STATE_DEAD = (1 << 0),
	ADD_CHARACTER_STATE_SPAWN = (1 << 1),
	ADD_CHARACTER_STATE_GUNGON = (1 << 2),
	ADD_CHARACTER_STATE_KILLER = (1 << 3),
	ADD_CHARACTER_STATE_PARTY = (1 << 4),
};

enum EPKModes
{
	PK_MODE_PEACE,
	PK_MODE_REVENGE,
	PK_MODE_FREE,
	PK_MODE_PROTECT,
	PK_MODE_GUILD,
	PK_MODE_MAX_NUM,
};

enum ECharacterEquipmentPart
{
	CHR_EQUIPPART_ARMOR,
	CHR_EQUIPPART_WEAPON,
	CHR_EQUIPPART_HEAD,
	CHR_EQUIPPART_HAIR,
#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
	CHR_EQUIPPART_ACCE,
#endif
#if defined(ENABLE_AURA_COSTUME_SYSTEM)
	CHR_EQUIPPART_AURA,
#endif

	CHR_EQUIPPART_NUM,
};

typedef struct packet_char_additional_info
{
	BYTE header;
	DWORD dwVID;
	char name[CHARACTER_NAME_MAX_LEN + 1];
	WORD awPart[CHR_EQUIPPART_NUM];
	BYTE bEmpire;
	DWORD dwGuildID;
	DWORD dwLevel;
#if defined(ENABLE_CONQUEROR_LEVEL)
	DWORD dwConquerorLevel;
#endif
	short sAlignment;
	BYTE bPKMode;
	DWORD dwMountVnum;
#if defined(ENABLE_QUIVER_SYSTEM)
	DWORD dwArrow;
#endif
#if defined(ENABLE_GUILD_LEADER_GRADE_NAME)
	BYTE bGuildLeaderGrade;
#endif
#if defined(ENABLE_GENDER_ALIGNMENT)
	BYTE bJob;
#endif
	BYTE bLanguage;
#if defined(ENABLE_REFINE_ELEMENT)
	BYTE bRefineElementType;
#endif
} TPacketGCCharacterAdditionalInfo;

typedef struct packet_add_char
{
	BYTE header;
	DWORD dwVID;
#if defined(WJ_SHOW_MOB_INFO)
	DWORD dwLevel;
	DWORD dwAIFlag;
#endif
	//char name[CHARACTER_NAME_MAX_LEN + 1];
	float angle;
	long x;
	long y;
	long z;
	BYTE bType;
	WORD wRaceNum;
	//WORD awPart[CHR_EQUIPPART_NUM];
	BYTE bMovingSpeed;
	BYTE bAttackSpeed;
	BYTE bStateFlag;
	DWORD dwAffectFlag[2]; // ??
	//BYTE bEmpire;
	//DWORD dwGuild;
	//short sAlignment;
	//BYTE bPKMode;
	//DWORD dwMountVnum;
} TPacketGCCharacterAdd;

typedef struct packet_add_char2
{
	BYTE header;

	DWORD dwVID;

	char name[CHARACTER_NAME_MAX_LEN + 1];

	float angle;
	long x;
	long y;
	long z;

	BYTE bType;
	WORD wRaceNum;
	WORD awPart[CHR_EQUIPPART_NUM];
	BYTE bMovingSpeed;
	BYTE bAttackSpeed;

	BYTE bStateFlag;
	DWORD dwAffectFlag[2];
	BYTE bEmpire;

	DWORD dwGuild;
	short sAlignment;
	DWORD dwLevel;
	BYTE bPKMode;
	DWORD dwMountVnum;
#if defined(ENABLE_QUIVER_SYSTEM)
	DWORD dwArrow;
#endif
#if defined(ENABLE_GUILD_LEADER_GRADE_NAME)
	BYTE bGuildLeaderGrade;
#endif
} TPacketGCCharacterAdd2;

typedef struct packet_update_char
{
	BYTE header;
	DWORD dwVID;

	WORD awPart[CHR_EQUIPPART_NUM];
	BYTE bMovingSpeed;
	BYTE bAttackSpeed;

	BYTE bStateFlag;
	DWORD dwAffectFlag[2];

	DWORD dwGuildID;
	short sAlignment;
	DWORD dwLevel;
#if defined(ENABLE_CONQUEROR_LEVEL)
	DWORD dwConquerorLevel;
#endif
	BYTE bPKMode;
	DWORD dwMountVnum;
#if defined(ENABLE_QUIVER_SYSTEM)
	DWORD dwArrow;
#endif
#if defined(ENABLE_GUILD_LEADER_GRADE_NAME)
	BYTE bGuildLeaderGrade;
#endif
	BYTE bLanguage;
#if defined(ENABLE_REFINE_ELEMENT)
	BYTE bRefineElementType;
#endif
#if defined(ENABLE_LEFT_SEAT)
	bool bLeftSeat;
#endif
} TPacketGCCharacterUpdate;

typedef struct packet_update_char2
{
	BYTE header;
	DWORD dwVID;

	WORD awPart[CHR_EQUIPPART_NUM];
	BYTE bMovingSpeed;
	BYTE bAttackSpeed;

	BYTE bStateFlag;
	DWORD dwAffectFlag[2];

	DWORD dwGuildID;
	short sAlignment;
	DWORD dwLevel;
	BYTE bPKMode;
	DWORD dwMountVnum;
#if defined(ENABLE_QUIVER_SYSTEM)
	DWORD dwArrow;
#endif
#if defined(ENABLE_GUILD_LEADER_GRADE_NAME)
	BYTE bGuildLeaderGrade;
#endif
} TPacketGCCharacterUpdate2;

typedef struct packet_del_char
{
	BYTE header;
	DWORD dwVID;
} TPacketGCCharacterDelete;

typedef struct packet_GlobalTime
{
	BYTE header;
	float GlobalTime;
} TPacketGCGlobalTime;

enum EChatType
{
	CHAT_TYPE_TALKING,
	CHAT_TYPE_INFO,
	CHAT_TYPE_NOTICE,
	CHAT_TYPE_PARTY,
	CHAT_TYPE_GUILD,
	CHAT_TYPE_COMMAND,
	CHAT_TYPE_SHOUT,
	CHAT_TYPE_WHISPER,
	CHAT_TYPE_BIG_NOTICE,
	CHAT_TYPE_MONARCH_NOTICE,
	CHAT_TYPE_BIG_CONTROL_NOTICE,
#if defined(ENABLE_DICE_SYSTEM)
	CHAT_TYPE_DICE_INFO,
#endif
#if defined(ENABLE_12ZI)
	CHAT_TYPE_MISSION,
	CHAT_TYPE_SUB_MISSION,
#endif
#if defined(ENABLE_CHATTING_WINDOW_RENEWAL)
	CHAT_TYPE_EXP_INFO,
	CHAT_TYPE_ITEM_INFO,
	CHAT_TYPE_MONEY_INFO,
#endif
	CHAT_TYPE_MAX_NUM,
};

typedef struct packet_chatting
{
	BYTE header;
	WORD size;
	BYTE type;
	DWORD dwVID;
	BYTE bEmpire;
} TPacketGCChat;

typedef struct packet_whisper
{
	BYTE bHeader;
	WORD wSize;
	BYTE bType;
	char szNameFrom[CHARACTER_NAME_MAX_LEN + 1];
} TPacketGCWhisper;

typedef struct packet_stun
{
	BYTE header;
	DWORD vid;
} TPacketGCStun;

typedef struct packet_dead
{
	BYTE header;
	DWORD vid;
} TPacketGCDead;

typedef struct packet_main_character
{
	BYTE header;
	DWORD dwVID;
	WORD wRaceNum;
	char szName[CHARACTER_NAME_MAX_LEN + 1];
	long lX, lY, lZ;
	BYTE empire;
	BYTE bySkillGroup;
} TPacketGCMainCharacter;

// SUPPORT_BGM
typedef struct packet_main_character2_empire
{
	BYTE header;
	DWORD dwVID;
	WORD wRaceNum;
	char szName[CHARACTER_NAME_MAX_LEN + 1];
	long lX, lY, lZ;
	BYTE byEmpire;
	BYTE bySkillGroup;
} TPacketGCMainCharacter2_EMPIRE;

typedef struct packet_main_character3_bgm
{
	enum
	{
		MUSIC_NAME_MAX_LEN = 24,
	};
	BYTE header;
	DWORD dwVID;
	WORD wRaceNum;
	char szUserName[CHARACTER_NAME_MAX_LEN + 1];
	char szBGMName[MUSIC_NAME_MAX_LEN + 1];
	long lX, lY, lZ;
	BYTE byEmpire;
	BYTE bySkillGroup;
} TPacketGCMainCharacter3_BGM;

typedef struct packet_main_character4_bgm_vol
{
	enum
	{
		MUSIC_NAME_MAX_LEN = 24,
	};
	BYTE header;
	DWORD dwVID;
	WORD wRaceNum;
	char szUserName[CHARACTER_NAME_MAX_LEN + 1];
	char szBGMName[MUSIC_NAME_MAX_LEN + 1];
	float fBGMVol;
	long lX, lY, lZ;
	BYTE byEmpire;
	BYTE bySkillGroup;
} TPacketGCMainCharacter4_BGM_VOL;
// END_OF_SUPPORT_BGM

enum EPointTypes
{
	POINT_NONE, // 0
	POINT_LEVEL, // 1
	POINT_VOICE, // 2
	POINT_EXP, // 3
	POINT_NEXT_EXP, // 4
	POINT_HP, // 5
	POINT_MAX_HP, // 6
	POINT_SP, // 7
	POINT_MAX_SP, // 8
	POINT_STAMINA, // 9
	POINT_MAX_STAMINA, // 10

	POINT_GOLD, // 11
	POINT_ST, // 12
	POINT_HT, // 13
	POINT_DX, // 14
	POINT_IQ, // 15
	POINT_ATT_POWER, // 16
	POINT_ATT_SPEED, // 17
	POINT_EVADE_RATE, // 18
	POINT_MOV_SPEED, // 19
	POINT_DEF_GRADE, // 20
	POINT_CASTING_SPEED, // 21
	POINT_MAGIC_ATT_GRADE, // 22
	POINT_MAGIC_DEF_GRADE, // 23
	POINT_EMPIRE_POINT, // 24
	POINT_LEVEL_STEP, // 25
	POINT_STAT, // 26
	POINT_SUB_SKILL, // 27
	POINT_SKILL, // 28
	//POINT_SKILL_PASV, // 27
	//POINT_SKILL_ACTIVE, // 28
	POINT_MIN_ATK, // 29
	POINT_MAX_ATK, // 30
	POINT_PLAYTIME, // 31
	POINT_HP_REGEN, // 32
	POINT_SP_REGEN, // 33

	POINT_BOW_DISTANCE, // 34

	POINT_HP_RECOVERY, // 35
	POINT_SP_RECOVERY, // 36

	POINT_POISON_PCT, // 37
	POINT_STUN_PCT, // 38
	POINT_SLOW_PCT, // 39
	POINT_CRITICAL_PCT, // 40
	POINT_PENETRATE_PCT, // 41
	POINT_CURSE_PCT, // 42

	POINT_ATTBONUS_HUMAN, // 43
	POINT_ATTBONUS_ANIMAL, // 44
	POINT_ATTBONUS_ORC, // 45
	POINT_ATTBONUS_MILGYO, // 46
	POINT_ATTBONUS_UNDEAD, // 47
	POINT_ATTBONUS_DEVIL, // 48
	POINT_ATTBONUS_INSECT, // 49
	POINT_ATTBONUS_FIRE, // 50
	POINT_ATTBONUS_ICE, // 51
	POINT_ATTBONUS_DESERT, // 52
	POINT_ATTBONUS_MONSTER, // 53
	POINT_ATTBONUS_WARRIOR, // 54
	POINT_ATTBONUS_ASSASSIN, // 55
	POINT_ATTBONUS_SURA, // 56
	POINT_ATTBONUS_SHAMAN, // 57
	POINT_ATTBONUS_TREE, // 58
	POINT_RESIST_WARRIOR, // 59
	POINT_RESIST_ASSASSIN, // 60
	POINT_RESIST_SURA, // 61
	POINT_RESIST_SHAMAN, // 62

	POINT_STEAL_HP, // 63
	POINT_STEAL_SP, // 64

	POINT_MANA_BURN_PCT, // 65

	/// ///
	POINT_DAMAGE_SP_RECOVER, // 66

	POINT_BLOCK, // 67
	POINT_DODGE, // 68

	POINT_RESIST_SWORD, // 69
	POINT_RESIST_TWOHAND, // 70
	POINT_RESIST_DAGGER, // 71
	POINT_RESIST_BELL, // 72
	POINT_RESIST_FAN, // 73
	POINT_RESIST_BOW, // 74
	POINT_RESIST_FIRE, // 75
	POINT_RESIST_ELEC, // 76
	POINT_RESIST_MAGIC, // 77
	POINT_RESIST_WIND, // 78

	POINT_REFLECT_MELEE, // 79

	/// ///
	POINT_REFLECT_CURSE, // 80
	POINT_POISON_REDUCE, // 81

	/// ///
	POINT_KILL_SP_RECOVER, // 82
	POINT_EXP_DOUBLE_BONUS, // 83
	POINT_GOLD_DOUBLE_BONUS, // 84
	POINT_ITEM_DROP_BONUS, // 85

	/// ///
	POINT_POTION_BONUS, // 86
	POINT_KILL_HP_RECOVERY, // 87

	POINT_IMMUNE_STUN, // 88
	POINT_IMMUNE_SLOW, // 89
	POINT_IMMUNE_FALL, // 90
	//////////////////

	POINT_PARTY_ATT_GRADE, // 91
	POINT_PARTY_DEF_GRADE, // 92

	POINT_ATT_BONUS, // 93
	POINT_DEF_BONUS, // 94

	POINT_ATT_GRADE_BONUS, // 95
	POINT_DEF_GRADE_BONUS, // 96
	POINT_MAGIC_ATT_GRADE_BONUS, // 97
	POINT_MAGIC_DEF_GRADE_BONUS, // 98

	POINT_RESIST_NORMAL_DAMAGE, // 99

#if defined(ENABLE_MOUNT_COSTUME_SYSTEM)
	POINT_MOUNT = 109, // 109
#endif

	POINT_STAT_RESET_COUNT = 112, // 112
	POINT_HORSE_SKILL = 113, // 113

	POINT_MALL_ATTBONUS, // 114
	POINT_MALL_DEFBONUS, // 115
	POINT_MALL_EXPBONUS, // 116
	POINT_MALL_ITEMBONUS, // 117
	POINT_MALL_GOLDBONUS, // 118
	POINT_MAX_HP_PCT, // 119
	POINT_MAX_SP_PCT, // 120

	POINT_SKILL_DAMAGE_BONUS, // 121
	POINT_NORMAL_HIT_DAMAGE_BONUS, // 122

	POINT_SKILL_DEFEND_BONUS, // 123
	POINT_NORMAL_HIT_DEFEND_BONUS, // 124
	POINT_PC_BANG_EXP_BONUS, // 125
	POINT_PC_BANG_DROP_BONUS, // 126

	POINT_ENERGY = 128, // 128

	POINT_ENERGY_END_TIME = 129, // 129

	POINT_COSTUME_ATTR_BONUS = 130, // 130
	POINT_MAGIC_ATT_BONUS_PER = 131, // 131
	POINT_MELEE_MAGIC_ATT_BONUS_PER = 132, // 132

	POINT_RESIST_ICE = 133, // 133
	POINT_RESIST_EARTH = 134, // 134
	POINT_RESIST_DARK = 135, // 135

	POINT_RESIST_CRITICAL = 136, // 136
	POINT_RESIST_PENETRATE = 137, // 137

	POINT_BLEEDING_REDUCE = 138, // 138
	POINT_BLEEDING_PCT = 139, // 139
	POINT_ATTBONUS_WOLFMAN = 140, // 140
	POINT_RESIST_WOLFMAN = 141, // 141
	POINT_RESIST_CLAW = 142, // 142

#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
	POINT_ACCEDRAIN_RATE, // 143
#endif

#if defined(ENABLE_MAGIC_REDUCTION)
	POINT_RESIST_MAGIC_REDUCTION, // 144
#endif

#if defined(ENABLE_ELEMENT_ADD)
	POINT_ENCHANT_ELECT, // 145
	POINT_ENCHANT_FIRE, // 146
	POINT_ENCHANT_ICE, // 147
	POINT_ENCHANT_WIND, // 148
	POINT_ENCHANT_EARTH, // 149
	POINT_ENCHANT_DARK, // 150
	POINT_ATTBONUS_CZ, // 151
	POINT_RESIST_SWORD_REDUCTION, // 152
	POINT_RESIST_TWOHAND_REDUCTION, // 153
	POINT_RESIST_DAGGER_REDUCTION, // 154
	POINT_RESIST_BELL_REDUCTION, // 155
	POINT_RESIST_FAN_REDUCTION, // 156
	POINT_RESIST_BOW_REDUCTION, // 157
	POINT_RESIST_CLAW_REDUCTION, // 158
	POINT_RESIST_HUMAN, // 159
#endif
	POINT_ATTBONUS_STONE, // 160
#if defined(ENABLE_APPLY_RANDOM)
	POINT_RANDOM, // 161
#endif

	POINT_MIN_WEP = 200,
	POINT_MAX_WEP,
	POINT_MIN_MAGIC_WEP,
	POINT_MAX_MAGIC_WEP,
	POINT_HIT_RATE,

#if defined(ENABLE_CONQUEROR_LEVEL)
	POINT_SUNGMA_STR = 219,
	POINT_SUNGMA_HP = 220,
	POINT_SUNGMA_MOVE = 221,
	POINT_SUNGMA_IMMUNE = 222,

	POINT_CONQUEROR_LEVEL = 223,
	POINT_CONQUEROR_LEVEL_STEP = 224,
	POINT_CONQUEROR_EXP = 225,
	POINT_CONQUEROR_NEXT_EXP = 226,
	POINT_CONQUEROR_POINT = 227,
#endif

	// Reserved Misc.
	POINT_RESERVED_240 = 240,
#if defined(ENABLE_CHEQUE_SYSTEM)
	POINT_CHEQUE = 241,
#endif
#if defined(ENABLE_GEM_SYSTEM)
	POINT_GEM = 242,
#endif

#if defined(ENABLE_ATTR_6TH_7TH)
	POINT_SKILL_DAMAGE_SAMYEON = 250,
	POINT_SKILL_DAMAGE_TANHWAN = 251,
	POINT_SKILL_DAMAGE_PALBANG = 252,
	POINT_SKILL_DAMAGE_GIGONGCHAM = 253,
	POINT_SKILL_DAMAGE_GYOKSAN = 254,
	POINT_SKILL_DAMAGE_GEOMPUNG = 255,
	POINT_SKILL_DAMAGE_AMSEOP = 256,
	POINT_SKILL_DAMAGE_GUNGSIN = 257,
	POINT_SKILL_DAMAGE_CHARYUN = 258,
	POINT_SKILL_DAMAGE_SANGONG = 259,
	POINT_SKILL_DAMAGE_YEONSA = 260,
	POINT_SKILL_DAMAGE_KWANKYEOK = 261,
	POINT_SKILL_DAMAGE_GIGUNG = 262,
	POINT_SKILL_DAMAGE_HWAJO = 263,
	POINT_SKILL_DAMAGE_SWAERYUNG = 264,
	POINT_SKILL_DAMAGE_YONGKWON = 265,
	POINT_SKILL_DAMAGE_PABEOB = 266,
	POINT_SKILL_DAMAGE_MARYUNG = 267,
	POINT_SKILL_DAMAGE_HWAYEOMPOK = 268,
	POINT_SKILL_DAMAGE_MAHWAN = 269,
	POINT_SKILL_DAMAGE_BIPABU = 270,
	POINT_SKILL_DAMAGE_YONGBI = 271,
	POINT_SKILL_DAMAGE_PAERYONG = 272,
	POINT_SKILL_DAMAGE_NOEJEON = 273,
	POINT_SKILL_DAMAGE_BYEURAK = 274,
	POINT_SKILL_DAMAGE_CHAIN = 275,
	POINT_SKILL_DAMAGE_CHAYEOL = 276,
	POINT_SKILL_DAMAGE_SALPOONG = 277,
	POINT_SKILL_DAMAGE_GONGDAB = 278,
	POINT_SKILL_DAMAGE_PASWAE = 279,
	POINT_NORMAL_HIT_DEFEND_BONUS_BOSS_OR_MORE = 280,
	POINT_SKILL_DEFEND_BONUS_BOSS_OR_MORE = 281,
	POINT_NORMAL_HIT_DAMAGE_BONUS_BOSS_OR_MORE = 282,
	POINT_SKILL_DAMAGE_BONUS_BOSS_OR_MORE = 283,
	POINT_HIT_BUFF_ENCHANT_FIRE = 284,
	POINT_HIT_BUFF_ENCHANT_ICE = 285,
	POINT_HIT_BUFF_ENCHANT_ELEC = 286,
	POINT_HIT_BUFF_ENCHANT_WIND = 287,
	POINT_HIT_BUFF_ENCHANT_DARK = 288,
	POINT_HIT_BUFF_ENCHANT_EARTH = 289,
	POINT_HIT_BUFF_RESIST_FIRE = 290,
	POINT_HIT_BUFF_RESIST_ICE = 291,
	POINT_HIT_BUFF_RESIST_ELEC = 292,
	POINT_HIT_BUFF_RESIST_WIND = 293,
	POINT_HIT_BUFF_RESIST_DARK = 294,
	POINT_HIT_BUFF_RESIST_EARTH = 295,
	POINT_USE_SKILL_CHEONGRANG_MOV_SPEED = 296,
	POINT_USE_SKILL_CHEONGRANG_CASTING_SPEED = 297,
	POINT_USE_SKILL_CHAYEOL_CRITICAL_PCT = 298,
	POINT_USE_SKILL_SANGONG_ATT_GRADE_BONUS = 299,
	POINT_USE_SKILL_GIGUNG_ATT_GRADE_BONUS = 300,
	POINT_USE_SKILL_JEOKRANG_DEF_BONUS = 301,
	POINT_USE_SKILL_GWIGEOM_DEF_BONUS = 302,
	POINT_USE_SKILL_TERROR_ATT_GRADE_BONUS = 303,
	POINT_USE_SKILL_MUYEONG_ATT_GRADE_BONUS = 304,
	POINT_USE_SKILL_MANASHILED_CASTING_SPEED = 305,
	POINT_USE_SKILL_HOSIN_DEF_BONUS = 306,
	POINT_USE_SKILL_GICHEON_ATT_GRADE_BONUS = 307,
	POINT_USE_SKILL_JEONGEOP_ATT_GRADE_BONUS = 308,
	POINT_USE_SKILL_JEUNGRYEOK_DEF_BONUS = 309,
	POINT_USE_SKILL_GIHYEOL_ATT_GRADE_BONUS = 310,
	POINT_USE_SKILL_CHUNKEON_CASTING_SPEED = 311,
	POINT_USE_SKILL_NOEGEOM_ATT_GRADE_BONUS = 312,
	POINT_SKILL_DURATION_INCREASE_EUNHYUNG = 313,
	POINT_SKILL_DURATION_INCREASE_GYEONGGONG = 314,
	POINT_SKILL_DURATION_INCREASE_GEOMKYUNG = 315,
	POINT_SKILL_DURATION_INCREASE_JEOKRANG = 316,
	POINT_USE_SKILL_PALBANG_HP_ABSORB = 317,
	POINT_USE_SKILL_AMSEOP_HP_ABSORB = 318,
	POINT_USE_SKILL_YEONSA_HP_ABSORB = 319,
	POINT_USE_SKILL_YONGBI_HP_ABSORB = 320,
	POINT_USE_SKILL_CHAIN_HP_ABSORB = 321,
	POINT_USE_SKILL_PASWAE_SP_ABSORB = 322,
	POINT_USE_SKILL_GIGONGCHAM_STUN = 323,
	POINT_USE_SKILL_CHARYUN_STUN = 324,
	POINT_USE_SKILL_PABEOB_STUN = 325,
	POINT_USE_SKILL_MAHWAN_STUN = 326,
	POINT_USE_SKILL_GONGDAB_STUN = 327,
	POINT_USE_SKILL_SAMYEON_STUN = 328,
	POINT_USE_SKILL_GYOKSAN_KNOCKBACK = 329,
	POINT_USE_SKILL_SEOMJEON_KNOCKBACK = 330,
	POINT_USE_SKILL_SWAERYUNG_KNOCKBACK = 331,
	POINT_USE_SKILL_HWAYEOMPOK_KNOCKBACK = 332,
	POINT_USE_SKILL_GONGDAB_KNOCKBACK = 333,
	POINT_USE_SKILL_KWANKYEOK_KNOCKBACK = 334,
	POINT_USE_SKILL_SAMYEON_NEXT_COOLTIME_DECREASE_10PER = 335,
	POINT_USE_SKILL_GEOMPUNG_NEXT_COOLTIME_DECREASE_10PER = 336,
	POINT_USE_SKILL_GUNGSIN_NEXT_COOLTIME_DECREASE_10PER = 337,
	POINT_USE_SKILL_KWANKYEOK_NEXT_COOLTIME_DECREASE_10PER = 338,
	POINT_USE_SKILL_YONGKWON_NEXT_COOLTIME_DECREASE_10PER = 339,
	POINT_USE_SKILL_MARYUNG_NEXT_COOLTIME_DECREASE_10PER = 340,
	POINT_USE_SKILL_BIPABU_NEXT_COOLTIME_DECREASE_10PER = 341,
	POINT_USE_SKILL_NOEJEON_NEXT_COOLTIME_DECREASE_10PER = 342,
	POINT_USE_SKILL_SALPOONG_NEXT_COOLTIME_DECREASE_10PER = 343,
	POINT_USE_SKILL_PASWAE_NEXT_COOLTIME_DECREASE_10PER = 344,
	POINT_DAMAGE_HP_RECOVERY = 345,
	POINT_DAMAGE_SP_RECOVERY = 346,
	POINT_ALIGNMENT_DAMAGE_BONUS = 347,
	POINT_NORMAL_DAMAGE_GUARD = 348,
	POINT_MORE_THEN_HP90_DAMAGE_REDUCE = 349,
	POINT_USE_SKILL_TUSOK_HP_ABSORB = 350,
	POINT_USE_SKILL_PAERYONG_HP_ABSORB = 351,
	POINT_USE_SKILL_BYEURAK_HP_ABSORB = 352,
	POINT_FIRST_ATTRIBUTE_BONUS = 353,
	POINT_SECOND_ATTRIBUTE_BONUS = 354,
	POINT_THIRD_ATTRIBUTE_BONUS = 355,
	POINT_FOURTH_ATTRIBUTE_BONUS = 356,
	POINT_FIFTH_ATTRIBUTE_BONUS = 357,
	POINT_USE_SKILL_SAMYEON_NEXT_COOLTIME_DECREASE_20PER = 358,
	POINT_USE_SKILL_GEOMPUNG_NEXT_COOLTIME_DECREASE_20PER = 359,
	POINT_USE_SKILL_GUNGSIN_NEXT_COOLTIME_DECREASE_20PER = 360,
	POINT_USE_SKILL_KWANKYEOK_NEXT_COOLTIME_DECREASE_20PER = 361,
	POINT_USE_SKILL_YONGKWON_NEXT_COOLTIME_DECREASE_20PER = 362,
	POINT_USE_SKILL_MARYUNG_NEXT_COOLTIME_DECREASE_20PER = 363,
	POINT_USE_SKILL_BIPABU_NEXT_COOLTIME_DECREASE_20PER = 364,
	POINT_USE_SKILL_NOEJEON_NEXT_COOLTIME_DECREASE_20PER = 365,
	POINT_USE_SKILL_SALPOONG_NEXT_COOLTIME_DECREASE_20PER = 366,
	POINT_USE_SKILL_PASWAE_NEXT_COOLTIME_DECREASE_20PER = 367,
	POINT_USE_SKILL_CHAYEOL_HP_ABSORB = 368,
	POINT_HIT_PCT = 369,
	POINT_ATTBONUS_PER_HUMAN = 370,
	POINT_ATTBONUS_PER_ANIMAL = 371,
	POINT_ATTBONUS_PER_ORC = 372,
	POINT_ATTBONUS_PER_MILGYO = 373,
	POINT_ATTBONUS_PER_UNDEAD = 374,
	POINT_ATTBONUS_PER_DEVIL = 375,
	POINT_ENCHANT_PER_ELECT = 376,
	POINT_ENCHANT_PER_FIRE = 377,
	POINT_ENCHANT_PER_ICE = 378,
	POINT_ENCHANT_PER_WIND = 379,
	POINT_ENCHANT_PER_EARTH = 380,
	POINT_ENCHANT_PER_DARK = 381,
	POINT_ATTBONUS_PER_CZ = 382,
	POINT_ATTBONUS_PER_INSECT = 383,
	POINT_ATTBONUS_PER_DESERT = 384,
	POINT_ATTBONUS_PER_STONE = 385,
	POINT_ATTBONUS_PER_MONSTER = 386,
	POINT_RESIST_PER_HUMAN = 387,
	POINT_RESIST_PER_ICE = 388,
	POINT_RESIST_PER_DARK = 389,
	POINT_RESIST_PER_EARTH = 390,
	POINT_RESIST_PER_FIRE = 391,
	POINT_RESIST_PER_ELEC = 392,
	POINT_RESIST_PER_MAGIC = 393,
	POINT_RESIST_PER_WIND = 394,
	POINT_HIT_BUFF_SUNGMA_STR = 395,
	POINT_HIT_BUFF_SUNGMA_MOVE = 396,
	POINT_HIT_BUFF_SUNGMA_HP = 397,
	POINT_HIT_BUFF_SUNGMA_IMMUNE = 398,
	POINT_MOUNT_MELEE_MAGIC_ATTBONUS_PER = 399,
	POINT_DISMOUNT_MOVE_SPEED_BONUS_PER = 400,
	POINT_HIT_AUTO_HP_RECOVERY = 401,
	POINT_HIT_AUTO_SP_RECOVERY = 402,
	POINT_USE_SKILL_COOLTIME_DECREASE_ALL = 403,
	POINT_HIT_STONE_ATTBONUS_STONE = 404,
	POINT_HIT_STONE_DEF_GRADE_BONUS = 405,
	POINT_KILL_BOSS_ITEM_BONUS = 406,
	POINT_MOB_HIT_MOB_AGGRESSIVE = 407,
	POINT_NO_DEATH_AND_HP_RECOVERY30 = 408,
	POINT_AUTO_PICKUP = 409,
	POINT_MOUNT_NO_KNOCKBACK = 410,
	POINT_SUNGMA_PER_STR = 411,
	POINT_SUNGMA_PER_HP = 412,
	POINT_SUNGMA_PER_MOVE = 413,
	POINT_SUNGMA_PER_IMMUNE = 414,
	POINT_IMMUNE_POISON100 = 415,
	POINT_IMMUNE_BLEEDING100 = 416,
	POINT_MONSTER_DEFEND_BONUS = 417,
	POINT_RESIST_FIST = 418,
#endif

#if defined(ENABLE_EXTEND_INVEN_SYSTEM)
	POINT_INVENTORY_UNLOCK = 900,
#endif

	//POINT_MAX_NUM = 1000, // stdafx.h/
};

typedef struct packet_points
{
	BYTE header;
	long long points[POINT_MAX_NUM];
} TPacketGCPoints;

typedef struct packet_point_change
{
	int header;

	DWORD dwVID;
	WORD wType;

	long long amount;
	long long value;
} TPacketGCPointChange;

typedef struct packet_motion
{
	BYTE header;
	DWORD vid;
	DWORD victim_vid;
	WORD motion;
} TPacketGCMotion;

typedef struct packet_set_empty_item
{
	BYTE header;
	TItemPos Cell;
	DWORD vnum;
	WORD count;
	long alSockets[ITEM_SOCKET_SLOT_MAX_NUM];
#if defined(ENABLE_ITEM_VALUE10)
	long alMinMaxValue[ITEM_MIN_MAX_VALUE_MAX_NUM];
#endif
#if defined(ENABLE_APPLY_RANDOM)
	TPlayerItemAttribute aApplyRandom[ITEM_APPLY_RANDOM_SLOT_MAX_NUM];
#endif
	TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_SLOT_MAX_NUM];
#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
	DWORD dwTransmutationVnum;
#endif
#if defined(ENABLE_REFINE_ELEMENT)
	DWORD dwRefineElement;
#endif
#if defined(ENABLE_SET_ITEM)
	uint8_t set_value;
#endif
} TPacketGCItemSetEmpty;

typedef struct packet_set_item
{
	BYTE header;
	TItemPos Cell;
	DWORD vnum;
	WORD count;
#if defined(ENABLE_SOUL_BIND_SYSTEM)
	long soulbind;
#endif
	DWORD flags;
	DWORD anti_flags;
	bool highlight;
	long alSockets[ITEM_SOCKET_SLOT_MAX_NUM];
#if defined(ENABLE_ITEM_VALUE10)
	long alMinMaxValue[ITEM_MIN_MAX_VALUE_MAX_NUM];
#endif
#if defined(ENABLE_APPLY_RANDOM)
	TPlayerItemAttribute aApplyRandom[ITEM_APPLY_RANDOM_SLOT_MAX_NUM];
#endif
	TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_SLOT_MAX_NUM];
#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
	DWORD dwTransmutationVnum;
#endif
#if defined(ENABLE_REFINE_ELEMENT)
	DWORD dwRefineElement;
#endif
#if defined(ENABLE_SET_ITEM)
	uint8_t set_value;
#endif
} TPacketGCItemSet;

typedef struct packet_del_item
{
	BYTE header;
#if defined(ENABLE_EXTEND_SAFEBOX_SYSTEM)
	DWORD pos;
#else
	BYTE pos;
#endif
} TPacketGCItemDel;

typedef struct packet_use_item
{
	BYTE header;
	TItemPos Cell;
	DWORD ch_vid;
	DWORD victim_vid;

	DWORD vnum;
} TPacketGCItemUse;

typedef struct packet_update_item
{
	BYTE header;
	TItemPos Cell;
	WORD count;
#if defined(ENABLE_SOUL_BIND_SYSTEM)
	long soulbind;
#endif
	long alSockets[ITEM_SOCKET_SLOT_MAX_NUM];
#if defined(ENABLE_ITEM_VALUE10)
	long alMinMaxValue[ITEM_MIN_MAX_VALUE_MAX_NUM];
#endif
#if defined(ENABLE_APPLY_RANDOM)
	TPlayerItemAttribute aApplyRandom[ITEM_APPLY_RANDOM_SLOT_MAX_NUM];
#endif
	TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_SLOT_MAX_NUM];
#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
	DWORD dwTransmutationVnum;
#endif
#if defined(ENABLE_REFINE_ELEMENT)
	DWORD dwRefineElement;
#endif
#if defined(ENABLE_SET_ITEM)
	uint8_t set_value;
#endif
} TPacketGCItemUpdate;

typedef struct packet_ground_add_item
{
#if defined(ENABLE_ITEM_DROP_RENEWAL)
	packet_ground_add_item()
	{
		memset(&alSockets, 0, sizeof(alSockets));
		memset(&aAttrs, 0, sizeof(aAttrs));
	}
#endif

	BYTE bHeader;
	long lX;
	long lY;
	long lZ;

	DWORD dwVID;
	DWORD dwVnum;
#if defined(ENABLE_ITEM_DROP_RENEWAL)
	long alSockets[ITEM_SOCKET_SLOT_MAX_NUM]; // 3
	TPlayerItemAttribute aAttrs[ITEM_ATTRIBUTE_SLOT_MAX_NUM]; // 7
#endif
} TPacketGCItemGroundAdd;

typedef struct packet_ground_del_item
{
	BYTE header;
	DWORD vid;
} TPacketGCItemGroundDel;

typedef struct packet_item_ownership
{
	BYTE bHeader;
	DWORD dwVID;
	char szName[CHARACTER_NAME_MAX_LEN + 1];
} TPacketGCItemOwnership;

#if defined(ENABLE_DROP_DESTROY_TIME)
typedef struct packet_item_destroy_time
{
	BYTE bHeader;
	DWORD dwVID;
	time_t tDestroyTime;
} TPacketGCItemDestroyTime;
#endif

typedef struct packet_quickslot_add
{
	BYTE header;
	BYTE pos;
	TQuickSlot slot;
} TPacketGCQuickSlotAdd;

typedef struct packet_quickslot_del
{
	BYTE header;
	BYTE pos;
} TPacketGCQuickSlotDel;

typedef struct packet_quickslot_swap
{
	BYTE header;
	BYTE pos;
	BYTE change_pos;
} TPacketGCQuickSlotSwap;

typedef struct packet_shop_start
{
	struct packet_shop_item items[SHOP_HOST_ITEM_MAX_NUM];
#if defined(ENABLE_MYSHOP_DECO)
	BYTE shop_tab_count;
#endif
} TPacketGCShopStart;

typedef struct packet_shop_start_ex // TSubPacketShopTab* shop_tabs
{
	typedef struct sub_packet_shop_tab
	{
		char name[SHOP_TAB_NAME_MAX];
		BYTE coin_type;
		packet_shop_item items[SHOP_HOST_ITEM_MAX_NUM];
	} TSubPacketShopTab;
	DWORD owner_vid;
	BYTE shop_tab_count;
} TPacketGCShopStartEx;

typedef struct packet_shop_update_item
{
	BYTE pos;
	struct packet_shop_item item;
} TPacketGCShopUpdateItem;

typedef struct packet_shop_update_price
{
	int iElkAmount;
#if defined(ENABLE_CHEQUE_SYSTEM)
	int iChequeAmount;
#endif
} TPacketGCShopUpdatePrice;

enum EPacketShopSubHeaders
{
	SHOP_SUBHEADER_GC_START,
	SHOP_SUBHEADER_GC_END,
	SHOP_SUBHEADER_GC_UPDATE_ITEM,
	SHOP_SUBHEADER_GC_UPDATE_PRICE,
	SHOP_SUBHEADER_GC_OK,
	SHOP_SUBHEADER_GC_NOT_ENOUGH_MONEY,
#if defined(ENABLE_CHEQUE_SYSTEM)
	SHOP_SUBHEADER_GC_NOT_ENOUGH_CHEQUE,
#endif
	SHOP_SUBHEADER_GC_SOLDOUT,
	SHOP_SUBHEADER_GC_INVENTORY_FULL,
	SHOP_SUBHEADER_GC_INVALID_POS,
	SHOP_SUBHEADER_GC_SOLD_OUT,
	SHOP_SUBHEADER_GC_START_EX,
	SHOP_SUBHEADER_GC_NOT_ENOUGH_MONEY_EX,
#if defined(ENABLE_CHEQUE_SYSTEM)
	SHOP_SUBHEADER_GC_NOT_ENOUGH_CHEQUE_EX,
#endif
#if defined(ENABLE_SHOPEX_RENEWAL)
	SHOP_SUBHEADER_GC_NOT_ENOUGH_ITEM,
	SHOP_SUBHEADER_GC_NOT_ENOUGH_EXP,
#endif
};

typedef struct packet_shop
{
	BYTE header;
	WORD size;
	BYTE subheader;
} TPacketGCShop;

typedef struct packet_exchange
{
	BYTE header;
	BYTE subheader;
	BYTE is_me;
	DWORD arg1;
	TItemPos arg2;
	DWORD arg3;
	TItemPos arg4;
	long alValues[ITEM_SOCKET_SLOT_MAX_NUM];
#if defined(ENABLE_ITEM_VALUE10)
	long alMinMaxValue[ITEM_MIN_MAX_VALUE_MAX_NUM];
#endif
#if defined(ENABLE_APPLY_RANDOM)
	TPlayerItemAttribute aApplyRandom[ITEM_APPLY_RANDOM_SLOT_MAX_NUM];
#endif
	TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_SLOT_MAX_NUM];
#if defined(ENABLE_GROWTH_PET_SYSTEM)
	TGrowthPetInfo aPetInfo{0};
#endif
#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
	DWORD dwTransmutationVnum;
#endif
#if defined(ENABLE_REFINE_ELEMENT)
	DWORD dwRefineElement;
#endif
#if defined(ENABLE_SET_ITEM)
	uint8_t set_value;
#endif
} TPacketGCExchange;

enum
{
	EXCHANGE_SUBHEADER_GC_START, // arg1 == vid
	EXCHANGE_SUBHEADER_GC_ITEM_ADD, // arg1 == vnum  arg2 == pos  arg3 == count
	EXCHANGE_SUBHEADER_GC_ITEM_DEL, // arg1 == pos
	EXCHANGE_SUBHEADER_GC_ELK_ADD, // arg1 == elk
#if defined(ENABLE_CHEQUE_SYSTEM)
	EXCHANGE_SUBHEADER_GC_CHEQUE_ADD, // arg1 == cheque
#endif
	EXCHANGE_SUBHEADER_GC_ACCEPT, // arg1 == accept
	EXCHANGE_SUBHEADER_GC_END, // arg1 == not used
	EXCHANGE_SUBHEADER_GC_ALREADY, // arg1 == not used
	EXCHANGE_SUBHEADER_GC_LESS_ELK, // arg1 == not used
#if defined(ENABLE_CHEQUE_SYSTEM)
	EXCHANGE_SUBHEADER_GC_LESS_CHEQUE, // arg1 == not used
#endif
};

typedef struct packet_position
{
	BYTE header;
	DWORD vid;
	BYTE position;
} TPacketGCPosition;

typedef struct packet_ping
{
	BYTE header;
} TPacketGCPing;

typedef struct packet_pong
{
	BYTE bHeader;
} TPacketCGPong;

typedef struct packet_script
{
	BYTE header;
	WORD size;
	BYTE skin;
	WORD src_size;
} TPacketGCScript;

typedef struct packet_target
{
	BYTE header;
	DWORD dwVID;
	BYTE bHPPercent;
#if defined(ENABLE_VIEW_TARGET_DECIMAL_HP)
	int64_t iMinHP;
	int64_t iMaxHP;
#endif
#if defined(ENABLE_ELEMENT_ADD)
	BYTE bElement[CPythonNonPlayer::MOB_ELEMENT_MAX_NUM];
#endif
#if defined(ENABLE_SHIP_DEFENSE)
	bool bAlliance;
	int64_t iAllianceMinHP, iAllianceMaxHP;
#endif
} TPacketGCTarget;

#if defined(ENABLE_SEND_TARGET_INFO)
typedef struct SPacketGCTargetDropInfo
{
	DWORD dwVnum;
	BYTE bCount;
} TPacketGCTargetDropInfo;

typedef struct SPacketGCTargetInfo
{
	BYTE bHeader;
	WORD wSize;
	DWORD dwRaceVnum;
	DWORD dwVID;
	bool bDropMetinStone;
} TPacketGCTargetInfo;

typedef struct SPacketCGTargetInfo
{
	BYTE bHeader;
	DWORD dwVID;
} TPacketCGTargetInfo;
#endif

typedef struct packet_damage_info
{
	BYTE header;
	DWORD dwVID;
	BYTE flag;
	int  damage;
} TPacketGCDamageInfo;

typedef struct packet_mount
{
	BYTE header;
	DWORD vid;
	DWORD mount_vid;
	BYTE pos;
	DWORD _x, _y;
} TPacketGCMount;

typedef struct packet_change_speed
{
	BYTE header;
	DWORD vid;
	WORD moving_speed;
} TPacketGCChangeSpeed;

typedef struct packet_move
{
	BYTE bHeader;
	BYTE bFunc;
	BYTE bArg;
	BYTE bRot;
	DWORD dwVID;
	LONG lX;
	LONG lY;
	DWORD dwTime;
	DWORD dwDuration;
} TPacketGCMove;

enum
{
	QUEST_SEND_IS_BEGIN = 1 << 0,
	QUEST_SEND_TITLE = 1 << 1, // 28
	QUEST_SEND_CLOCK_NAME = 1 << 2, // 16
	QUEST_SEND_CLOCK_VALUE = 1 << 3,
	QUEST_SEND_COUNTER_NAME = 1 << 4, // 16
	QUEST_SEND_COUNTER_VALUE = 1 << 5,
	QUEST_SEND_ICON_FILE = 1 << 6, // 24
};

typedef struct packet_quest_info
{
	BYTE header;
	WORD size;
	WORD index;
	BYTE flag;
#if defined(ENABLE_QUEST_RENEWAL)
	BYTE type;
	bool is_confirmed;
#endif
} TPacketGCQuestInfo;

typedef struct packet_quest_confirm
{
	BYTE header;
	char msg[64 + 1];
	long timeout;
	DWORD requestPID;
} TPacketGCQuestConfirm;

typedef struct packet_attack
{
	BYTE header;
	DWORD dwVID;
	DWORD dwVictimVID; // VID
	BYTE bType;
} TPacketGCAttack;

typedef struct packet_c2c
{
	BYTE header;
	WORD wSize;
} TPacketGCC2C;

typedef struct packetd_sync_position_element
{
	DWORD dwVID;
	long lX;
	long lY;
} TPacketGCSyncPositionElement;

typedef struct packetd_sync_position
{
	BYTE bHeader;
	WORD wSize;
} TPacketGCSyncPosition;

typedef struct packet_ownership
{
	BYTE bHeader;
	DWORD dwOwnerVID;
	DWORD dwVictimVID;
} TPacketGCOwnership;

#define	SKILL_MAX_NUM 255

typedef struct packet_skill_level
{
	BYTE bHeader;
	BYTE abSkillLevels[SKILL_MAX_NUM];
} TPacketGCSkillLevel;

typedef struct SPlayerSkill
{
	BYTE bMasterType;
	BYTE bLevel;
	time_t tNextRead;
} TPlayerSkill;

typedef struct packet_skill_level_new
{
	BYTE bHeader;
	TPlayerSkill skills[SKILL_MAX_NUM];
} TPacketGCSkillLevelNew;

// fly
typedef struct packet_fly
{
	BYTE bHeader;
	BYTE bType;
	DWORD dwStartVID;
	DWORD dwEndVID;
} TPacketGCCreateFly;

enum EPVPModes
{
	PVP_MODE_NONE,
	PVP_MODE_AGREE,
	PVP_MODE_FIGHT,
	PVP_MODE_REVENGE,
};

typedef struct packet_duel_start
{
	BYTE header;
	WORD wSize; // DWORD = (wSize - sizeof(TPacketGCPVPList)) / 4
} TPacketGCDuelStart;

typedef struct packet_pvp
{
	BYTE header;
	DWORD dwVIDSrc;
	DWORD dwVIDDst;
	BYTE bMode;
} TPacketGCPVP;

typedef struct packet_skill_cooltime_end
{
	BYTE header;
	BYTE bSkill;
} TPacketGCSkillCoolTimeEnd;

typedef struct packet_warp
{
	BYTE bHeader;
	LONG lX;
	LONG lY;
	LONG lAddr;
	WORD wPort;
} TPacketGCWarp;

typedef struct packet_party_invite
{
	BYTE header;
	DWORD leader_pid;
} TPacketGCPartyInvite;

typedef struct packet_party_add
{
	BYTE header;
	DWORD pid;
	char name[CHARACTER_NAME_MAX_LEN + 1];
#if defined(WJ_SHOW_PARTY_ON_MINIMAP)
	long mapIdx;
	BYTE channel;
#endif
} TPacketGCPartyAdd;

typedef struct packet_party_update
{
	BYTE header;
	DWORD pid;
	BYTE state;
	BYTE percent_hp;
	short affects[PARTY_AFFECT_SLOT_MAX_NUM];
} TPacketGCPartyUpdate;

typedef struct packet_party_remove
{
	BYTE header;
	DWORD pid;
} TPacketGCPartyRemove;

typedef TPacketCGSafeboxCheckout TPacketGCSafeboxCheckout;
typedef TPacketCGSafeboxCheckin TPacketGCSafeboxCheckin;

typedef struct packet_safebox_wrong_password
{
	BYTE bHeader;
} TPacketGCSafeboxWrongPassword;

typedef struct packet_safebox_size
{
	BYTE bHeader;
	BYTE bSize;
} TPacketGCSafeboxSize;

typedef struct packet_safebox_money_change
{
	BYTE bHeader;
	DWORD dwMoney;
} TPacketGCSafeboxMoneyChange;

typedef struct command_empire
{
	BYTE bHeader;
	BYTE bEmpire;
} TPacketCGEmpire;

typedef struct packet_empire
{
	BYTE bHeader;
	BYTE bEmpire;
} TPacketGCEmpire;

enum
{
	FISHING_SUBHEADER_GC_START,
	FISHING_SUBHEADER_GC_STOP,
	FISHING_SUBHEADER_GC_REACT,
	FISHING_SUBHEADER_GC_SUCCESS,
	FISHING_SUBHEADER_GC_FAIL,
	FISHING_SUBHEADER_GC_FISH,
};

// Fishing
typedef struct command_fishing
{
	BYTE header;
	BYTE dir;
#if defined(ENABLE_FISHING_RENEWAL)
	uint8_t fgSuccess; // fishing game success or failure
#endif
} TPacketCGFishing;

typedef struct packet_fishing
{
	BYTE header;
	BYTE subheader;
	DWORD info;
	BYTE dir;
} TPacketGCFishing;

typedef struct paryt_parameter
{
	BYTE bHeader;
	BYTE bDistributeMode;
} TPacketGCPartyParameter;

#if defined(WJ_SHOW_PARTY_ON_MINIMAP)
struct SPartyPosition
{
	DWORD dwPID;
	long lX;
	long lY;
	float fRot;
};

typedef struct SPacketGCPartyPosition
{
	BYTE bHeader;
	WORD wSize;
} TPacketGCPartyPosition;
#endif

//////////////////////////////////////////////////////////////////////////
// Guild
enum
{
	GUILD_SUBHEADER_GC_LOGIN,
	GUILD_SUBHEADER_GC_LOGOUT,
	GUILD_SUBHEADER_GC_LIST,
	GUILD_SUBHEADER_GC_GRADE,
	GUILD_SUBHEADER_GC_ADD,
	GUILD_SUBHEADER_GC_REMOVE,
	GUILD_SUBHEADER_GC_GRADE_NAME,
	GUILD_SUBHEADER_GC_GRADE_AUTH,
	GUILD_SUBHEADER_GC_INFO,
	GUILD_SUBHEADER_GC_COMMENTS,
	GUILD_SUBHEADER_GC_CHANGE_EXP,
	GUILD_SUBHEADER_GC_CHANGE_MEMBER_GRADE,
	GUILD_SUBHEADER_GC_SKILL_INFO,
	GUILD_SUBHEADER_GC_CHANGE_MEMBER_GENERAL,
	GUILD_SUBHEADER_GC_GUILD_INVITE,
	GUILD_SUBHEADER_GC_WAR,
	GUILD_SUBHEADER_GC_GUILD_NAME,
	GUILD_SUBHEADER_GC_GUILD_WAR_LIST,
	GUILD_SUBHEADER_GC_GUILD_WAR_END_LIST,
	GUILD_SUBHEADER_GC_WAR_POINT,
	GUILD_SUBHEADER_GC_MONEY_CHANGE,
};

typedef struct packet_guild
{
	BYTE header;
	WORD size;
	BYTE subheader;
} TPacketGCGuild;

// SubHeader - Grade
enum
{
	GUILD_AUTH_ADD_MEMBER = (1 << 0),
	GUILD_AUTH_REMOVE_MEMBER = (1 << 1),
	GUILD_AUTH_NOTICE = (1 << 2),
	GUILD_AUTH_SKILL = (1 << 3),
};

typedef struct packet_guild_sub_grade
{
	char grade_name[GUILD_GRADE_NAME_MAX_LEN + 1]; // 8+1
	BYTE auth_flag;
} TPacketGCGuildSubGrade;

typedef struct packet_guild_sub_member
{
	DWORD pid;
	BYTE byGrade;
	BYTE byIsGeneral;
	BYTE byJob;
	BYTE byLevel;
	DWORD dwOffer;
	BYTE byNameFlag;
	// if NameFlag is TRUE, name is sent from server.
		// char szName[CHARACTER_ME_MAX_LEN + 1];
} TPacketGCGuildSubMember;

typedef struct packet_guild_sub_info
{
	WORD member_count;
	WORD max_member_count;
	DWORD guild_id;
	DWORD master_pid;
	DWORD exp;
	BYTE level;
	char name[GUILD_NAME_MAX_LEN + 1];
	DWORD gold;
	BYTE hasLand;
} TPacketGCGuildInfo;

enum EGuildWarState
{
	GUILD_WAR_NONE,
	GUILD_WAR_SEND_DECLARE,
	GUILD_WAR_REFUSE,
	GUILD_WAR_RECV_DECLARE,
	GUILD_WAR_WAIT_START,
	GUILD_WAR_CANCEL,
	GUILD_WAR_ON_WAR,
	GUILD_WAR_END,

	GUILD_WAR_DURATION = 2 * 60 * 60, // 2
};

typedef struct packet_guild_war
{
	DWORD dwGuildSelf;
	DWORD dwGuildOpp;
	BYTE bType;
	BYTE bWarState;
} TPacketGCGuildWar;

typedef struct SPacketGuildWarPoint
{
	DWORD dwGainGuildID;
	DWORD dwOpponentGuildID;
	long lPoint;
} TPacketGuildWarPoint;

// SubHeader - Dungeon
enum
{
	DUNGEON_SUBHEADER_GC_TIME_ATTACK_START = 0,
	DUNGEON_SUBHEADER_GC_DESTINATION_POSITION = 1,
};

typedef struct packet_dungeon
{
	BYTE bHeader;
	WORD size;
	BYTE subheader;
} TPacketGCDungeon;

// Private Shop
typedef struct SPacketGCShopSign
{
	BYTE bHeader;
	DWORD dwVID;
	char szSign[SHOP_SIGN_MAX_LEN + 1];
#if defined(ENABLE_MYSHOP_DECO)
	BYTE bType;
#endif
} TPacketGCShopSign;

typedef struct SPacketGCTime
{
	BYTE bHeader;
	time_t time;
} TPacketGCTime;

enum
{
	WALKMODE_RUN,
	WALKMODE_WALK,
};

typedef struct SPacketGCWalkMode
{
	BYTE header;
	DWORD vid;
	BYTE mode;
} TPacketGCWalkMode;

typedef struct SPacketGCChangeSkillGroup
{
	BYTE header;
	BYTE skill_group;
} TPacketGCChangeSkillGroup;

struct TMaterial
{
	DWORD vnum;
	DWORD count;
};

typedef struct SRefineTable
{
	DWORD src_vnum;
	DWORD result_vnum;
	WORD material_count;
	int cost;
	int prob;
	TMaterial materials[REFINE_MATERIAL_MAX_NUM];
} TRefineTable;

typedef struct SPacketGCRefineInformation
{
	BYTE header;
	BYTE pos;
	TRefineTable refine_table;
} TPacketGCRefineInformation;

typedef struct SPacketGCRefineInformationNew
{
	BYTE header;
	BYTE type;
	BYTE pos;
	TRefineTable refine_table;
#if defined(ENABLE_APPLY_RANDOM)
	TPlayerItemAttribute aApplyRandom[ITEM_APPLY_RANDOM_SLOT_MAX_NUM];
#endif
} TPacketGCRefineInformationNew;

enum SPECIAL_EFFECT
{
	SE_NONE,
	SE_HPUP_RED,
	SE_SPUP_BLUE,
	SE_SPEEDUP_GREEN,
	SE_DXUP_PURPLE,
	SE_CRITICAL,
	SE_PENETRATE,
	SE_BLOCK,
	SE_DODGE,
	SE_CHINA_FIREWORK,
	SE_SPIN_TOP,
	SE_SUCCESS,
	SE_FAIL,
	SE_FR_SUCCESS,
	SE_LEVELUP_ON_14_FOR_GERMANY,
	SE_LEVELUP_UNDER_15_FOR_GERMANY,
	SE_PERCENT_DAMAGE1,
	SE_PERCENT_DAMAGE2,
	SE_PERCENT_DAMAGE3,
	SE_AUTO_HPUP,
	SE_AUTO_SPUP,
	SE_EQUIP_RAMADAN_RING,
	SE_EQUIP_HALLOWEEN_CANDY,
	SE_EQUIP_HAPPINESS_RING,
	SE_EQUIP_LOVE_PENDANT,

	SE_EQUIP_MAGIC_RING,
#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
	SE_ACCE_SUCESS_ABSORB,
	SE_EQUIP_ACCE,
#endif
#if defined(ENABLE_AURA_COSTUME_SYSTEM)
	SE_EQUIP_AURA,
#endif
	SE_EQUIP_EASTER_CANDY,
	SE_CAPE_OF_COURAGE,
	SE_EQUIP_CHOCOLATE_PENDANT,
	SE_PEPSI_EVENT,

	SE_BATTLE_POTION,

	SE_EQUIP_NAZAR_PENDANT,
	SE_EQUIP_GUARDIAN_PENDANT,
	SE_FLOWER_EVENT,
#if defined(ENABLE_GEM_SYSTEM)
	SE_EQUIP_GEM_PENDANT,
#endif
	SE_EQUIP_HEROMEDAL,
	SE_EQUIP_BOOTS,
	SE_EQUIP_EMOTION_MASK,

	SE_THUNDER_AREA,
	SE_THUNDER,
	SE_HEAL,
};

typedef struct SPacketGCSpecialEffect
{
	BYTE header;
	BYTE type;
	DWORD vid;
} TPacketGCSpecialEffect;

typedef struct SPacketGCNPCPosition
{
	BYTE header;
	WORD size;
	WORD count;
} TPacketGCNPCPosition;

struct TNPCPosition
{
	BYTE bType;
	char name[CHARACTER_NAME_MAX_LEN + 1];
	long x;
	long y;
};

typedef struct SPacketGCChangeName
{
	BYTE header;
	DWORD pid;
	char name[CHARACTER_NAME_MAX_LEN + 1];
} TPacketGCChangeName;

enum EBlockAction
{
	BLOCK_EXCHANGE = (1 << 0),
	BLOCK_PARTY_INVITE = (1 << 1),
	BLOCK_GUILD_INVITE = (1 << 2),
	BLOCK_WHISPER = (1 << 3),
	BLOCK_MESSENGER_INVITE = (1 << 4),
	BLOCK_PARTY_REQUEST = (1 << 5),
};

typedef struct packet_login_key
{
	BYTE bHeader;
	DWORD dwLoginKey;
} TPacketGCLoginKey;

typedef struct packet_auth_success
{
	BYTE bHeader;
	DWORD dwLoginKey;
	BYTE bResult;
	BOOL bState;
} TPacketGCAuthSuccess;

typedef struct packet_channel
{
	BYTE header;
	BYTE channel;
} TPacketGCChannel;

typedef struct SEquipmentItemSet
{
	DWORD vnum;
	WORD count;
	long alSockets[ITEM_SOCKET_SLOT_MAX_NUM];
	TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_SLOT_MAX_NUM];
#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
	DWORD dwTransmutationVnum;
#endif
} TEquipmentItemSet;

typedef struct pakcet_view_equip
{
	BYTE header;
	DWORD dwVID;
	TEquipmentItemSet equips[WEAR_MAX_NUM];
} TPacketGCViewEquip;

typedef struct
{
	DWORD dwID;
	long x, y;
	long width, height;
	DWORD dwGuildID;
} TLandPacketElement;

typedef struct packet_land_list
{
	BYTE header;
	WORD size;
} TPacketGCLandList;

typedef struct
{
	BYTE bHeader;
	long lID;
	char szTargetName[32 + 1];
} TPacketGCTargetCreate;

enum
{
	CREATE_TARGET_TYPE_NONE,
	CREATE_TARGET_TYPE_LOCATION,
	CREATE_TARGET_TYPE_CHARACTER,
};

typedef struct
{
	BYTE bHeader;
	long lID;
	char szTargetName[32 + 1];
	DWORD dwVID;
	BYTE byType;
} TPacketGCTargetCreateNew;

typedef struct
{
	BYTE bHeader;
	long lID;
	long lX, lY;
} TPacketGCTargetUpdate;

typedef struct
{
	BYTE bHeader;
	long lID;
} TPacketGCTargetDelete;

typedef struct
{
	DWORD dwType;
	WORD wApplyOn;
	long lApplyValue;
	DWORD dwFlag;
	long lDuration;
	long lSPCost;
} TPacketAffectElement;

typedef struct
{
	BYTE bHeader;
	TPacketAffectElement elem;
} TPacketGCAffectAdd;

typedef struct
{
	BYTE bHeader;
	DWORD dwType;
	WORD wApplyOn;
} TPacketGCAffectRemove;

typedef struct packet_mall_open
{
	BYTE bHeader;
	BYTE bSize;
} TPacketGCMallOpen;

typedef struct packet_lover_info
{
	BYTE bHeader;
	char szName[CHARACTER_NAME_MAX_LEN + 1];
	BYTE byLovePoint;
} TPacketGCLoverInfo;

typedef struct packet_love_point_update
{
	BYTE bHeader;
	BYTE byLovePoint;
} TPacketGCLovePointUpdate;

typedef struct packet_dig_motion
{
	BYTE header;
	DWORD vid;
	DWORD target_vid;
	BYTE count;
} TPacketGCDigMotion;

typedef struct SPacketGCOnTime
{
	BYTE header;
	int ontime; // sec
} TPacketGCOnTime;

typedef struct SPacketGCResetOnTime
{
	BYTE header;
} TPacketGCResetOnTime;

typedef struct SPacketGCPanamaPack
{
	BYTE bHeader;
	char szPackName[256];
	BYTE abIV[32];
} TPacketGCPanamaPack;

typedef struct SPacketGCHybridCryptKeys
{
private:
	SPacketGCHybridCryptKeys() : m_pStream(NULL) {}

public:
	SPacketGCHybridCryptKeys(int iStreamSize) : iKeyStreamLen(iStreamSize)
	{
		m_pStream = new BYTE[iStreamSize];
	}
	~SPacketGCHybridCryptKeys()
	{
		if (m_pStream)
		{
			delete[] m_pStream;
			m_pStream = NULL;
		}
	}
	static int GetFixedHeaderSize()
	{
		return sizeof(BYTE) + sizeof(WORD) + sizeof(int);
	}

	BYTE bHeader;
	WORD wDynamicPacketSize;
	int iKeyStreamLen;
	BYTE* m_pStream;

} TPacketGCHybridCryptKeys;

typedef struct SPacketGCHybridSDB
{
private:
	SPacketGCHybridSDB() : m_pStream(NULL) {}

public:
	SPacketGCHybridSDB(int iStreamSize) : iSDBStreamLen(iStreamSize)
	{
		m_pStream = new BYTE[iStreamSize];
	}
	~SPacketGCHybridSDB()
	{
		delete[] m_pStream;
		m_pStream = NULL;
	}
	static int GetFixedHeaderSize()
	{
		return sizeof(BYTE) + sizeof(WORD) + sizeof(int);
	}

	BYTE bHeader;
	WORD wDynamicPacketSize;
	int iSDBStreamLen;
	BYTE* m_pStream;

} TPacketGCHybridSDB;

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Client To Client
typedef struct packet_state
{
	BYTE bHeader;
	BYTE bFunc;
	BYTE bArg;
	BYTE bRot;
	DWORD dwVID;
	DWORD dwTime;
	TPixelPosition kPPos;
} TPacketCCState;

#if defined(__IMPROVED_PACKET_ENCRYPTION__)
struct TPacketKeyAgreement
{
	static const int MAX_DATA_LEN = 256;
	BYTE bHeader;
	WORD wAgreedLength;
	WORD wDataLength;
	BYTE data[MAX_DATA_LEN];
};

struct TPacketKeyAgreementCompleted
{
	BYTE bHeader;
	BYTE data[3]; // dummy (not used)
};
#endif

typedef struct SPacketGCSpecificEffect
{
	BYTE header;
	DWORD vid;
	char effect_file[128];
} TPacketGCSpecificEffect;

enum EDragonSoulRefineWindowRefineType
{
	DragonSoulRefineWindow_UPGRADE,
	DragonSoulRefineWindow_IMPROVEMENT,
	DragonSoulRefineWindow_REFINE,
};

enum EPacketCGDragonSoulSubHeaderType
{
	DS_SUB_HEADER_OPEN,
	DS_SUB_HEADER_CLOSE,
	DS_SUB_HEADER_DO_UPGRADE,
	DS_SUB_HEADER_DO_IMPROVEMENT,
	DS_SUB_HEADER_DO_REFINE,
	DS_SUB_HEADER_REFINE_FAIL,
	DS_SUB_HEADER_REFINE_FAIL_MAX_REFINE,
	DS_SUB_HEADER_REFINE_FAIL_INVALID_MATERIAL,
	DS_SUB_HEADER_REFINE_FAIL_NOT_ENOUGH_MONEY,
	DS_SUB_HEADER_REFINE_FAIL_NOT_ENOUGH_MATERIAL,
	DS_SUB_HEADER_REFINE_FAIL_TOO_MUCH_MATERIAL,
	DS_SUB_HEADER_REFINE_SUCCEED,
#if defined(ENABLE_DS_CHANGE_ATTR)
	DS_SUB_HEADER_OPEN_CHANGE_ATTR,
	DS_SUB_HEADER_DO_CHANGE_ATTR,
#endif
};

typedef struct SPacketCGDragonSoulRefine
{
	SPacketCGDragonSoulRefine() : header(HEADER_CG_DRAGON_SOUL_REFINE) {}
	BYTE header;
	BYTE bSubType;
	TItemPos ItemGrid[DS_REFINE_WINDOW_MAX_NUM];
} TPacketCGDragonSoulRefine;

typedef struct SPacketGCDragonSoulRefine
{
	SPacketGCDragonSoulRefine() : header(HEADER_GC_DRAGON_SOUL_REFINE) {}
	BYTE header;
	BYTE bSubType;
	TItemPos Pos;
} TPacketGCDragonSoulRefine;

typedef struct SChannelStatus
{
	short nPort;
	BYTE bStatus;
} TChannelStatus;

#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
enum EAcceSubHeader
{
	ACCE_SUBHEADER_GC_OPEN = 0,
	ACCE_SUBHEADER_GC_CLOSE,
	ACCE_SUBHEADER_GC_ADDED,
	ACCE_SUBHEADER_GC_REMOVED,
	ACCE_SUBHEADER_CG_REFINED,
	ACCE_SUBHEADER_CG_CLOSE = 0,
	ACCE_SUBHEADER_CG_ADD,
	ACCE_SUBHEADER_CG_REMOVE,
	ACCE_SUBHEADER_CG_REFINE,
};

typedef struct SPacketAcce
{
	BYTE header;
	BYTE subheader;
	bool bWindow;
	DWORD dwPrice;
	BYTE bPos;
	TItemPos tPos;
	DWORD dwItemVnum;
	DWORD dwMinAbs;
	DWORD dwMaxAbs;
} TPacketAcce;

typedef struct SAcceMaterial
{
	BYTE bHere;
	WORD wCell;
} TAcceMaterial;

typedef struct SAcceResult
{
	DWORD dwItemVnum;
	DWORD dwMinAbs;
	DWORD dwMaxAbs;
} TAcceResult;
#endif

#if defined(ENABLE_AURA_COSTUME_SYSTEM)
enum EPacketGCAuraSubHeader
{
	AURA_SUBHEADER_GC_OPEN,
	AURA_SUBHEADER_GC_CLOSE,
	AURA_SUBHEADER_GC_SET_ITEM,
	AURA_SUBHEADER_GC_CLEAR_SLOT,
	AURA_SUBHEADER_GC_CLEAR_ALL,
	AURA_SUBHEADER_GC_CLEAR_RIGHT,
	AURA_SUBHEADER_GC_REFINE_INFO,
};

typedef struct SSubPacketGCAuraOpenClose
{
	BYTE bAuraWindowType;
} TSubPacketGCAuraOpenClose;

typedef struct SSubPacketGCAuraSetItem
{
	TItemPos Cell;
	TItemPos AuraCell;
	TItemData pItem;
} TSubPacketGCAuraSetItem;

typedef struct SSubPacketGCAuraClearSlot
{
	BYTE bAuraSlotPos;
} TSubPacketGCAuraClearSlot;

typedef struct SSubPacketGCAuraRefineInfo
{
	BYTE bAuraRefineInfoType;
	BYTE bAuraRefineInfoLevel;
	BYTE bAuraRefineInfoExpPercent;
} TSubPacketGCAuraRefineInfo;

enum EPacketCGAuraSubHeader
{
	AURA_SUBHEADER_CG_REFINE_CHECKIN,
	AURA_SUBHEADER_CG_REFINE_CHECKOUT,
	AURA_SUBHEADER_CG_REFINE_ACCEPT,
	AURA_SUBHEADER_CG_REFINE_CANCEL,
};

typedef struct SSubPacketCGAuraRefineCheckIn
{
	TItemPos ItemCell;
	TItemPos AuraCell;
	BYTE byAuraRefineWindowType;
} TSubPacketCGAuraRefineCheckIn;

typedef struct SSubPacketCGAuraRefineCheckOut
{
	TItemPos AuraCell;
	BYTE byAuraRefineWindowType;
} TSubPacketCGAuraRefineCheckOut;

typedef struct SSubPacketCGAuraRefineAccept
{
	BYTE byAuraRefineWindowType;
} TSubPacketCGAuraRefineAccept;

typedef struct SPacketGCAura
{
	SPacketGCAura() : bHeader(HEADER_GC_AURA) {}
	BYTE bHeader;
	WORD wSize;
	BYTE bSubHeader;
} TPacketGCAura;

typedef struct SPacketCGAura
{
	SPacketCGAura() : bHeader(HEADER_CG_AURA) {}
	BYTE bHeader;
	WORD wSize;
	BYTE bSubHeader;
} TPacketCGAura;
#endif

#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
enum class EPacketCGChangeLookSubHeader : BYTE
{
	ITEM_CHECK_IN,
	ITEM_CHECK_OUT,
	FREE_ITEM_CHECK_IN,
	FREE_ITEM_CHECK_OUT,
	ACCEPT,
	CANCEL
};

typedef struct packet_changelook_set
{
	BYTE bHeader;
	WORD wCell;
	BYTE bSlotIndex;
} TPacketGCChangeLookSet;

typedef struct packet_changelook_del
{
	BYTE bHeader;
	WORD wCell;
	BYTE bSlotIndex;
} TPacketGCChangeLookDel;

typedef struct command_changelook
{
	command_changelook(const BYTE c_bSubHeader) :
		bHeader(HEADER_CG_CHANGE_LOOK),
		bSubHeader(c_bSubHeader),
		bSlotIndex(255)
	{}
	BYTE bHeader;
	BYTE bSubHeader;
	BYTE bSlotIndex;
	TItemPos ItemPos;
} TPacketCGChangeLook;
#endif

typedef struct SPacketChangeLanguage
{
	BYTE bHeader;
	BYTE bLanguage;
} TPacketChangeLanguage;

typedef struct SPacketCGWhisperDetails
{
	BYTE header;
	char name[CHARACTER_NAME_MAX_LEN + 1];
} TPacketCGWhisperDetails;

typedef struct SPacketGCWhisperDetails
{
	BYTE header;
	char name[CHARACTER_NAME_MAX_LEN + 1];
	BYTE bLanguage;
} TPacketGCWhisperDetails;

#if defined(ENABLE_SKILLBOOK_COMB_SYSTEM)
typedef struct SPacketCGSkillBookCombination
{
	BYTE bHeader;
	BYTE bAction;
	TItemPos CombItemGrid[SKILLBOOK_COMB_SLOT_MAX];
} TPacketCGSkillBookCombination;
#endif

typedef struct SPacketGCHWID
{
	BYTE bHeader;
	BYTE bStatus;
	BYTE bVerifiedPIN[PLAYER_PER_ACCOUNT5];
} TPacketGCHWID;

#if defined(ENABLE_MAILBOX)
typedef struct packet_mailbox_process
{
	packet_mailbox_process() : bArg1(0), bArg2(0) {}
	BYTE bHeader;
	BYTE bSubHeader;
	BYTE bArg1;
	BYTE bArg2;
} TPacketMailboxProcess;

typedef struct SMailBoxRespondUnreadData
{
	BYTE bHeader;
	BYTE bItemMessageCount;
	BYTE bCommonMessageCount;
	bool bGMVisible;
} TMailBoxRespondUnreadData;

typedef struct packet_mailbox_process_all
{
	BYTE Index;
} TPacketGCMailboxProcessAll;

typedef struct packet_mailbox_add_data
{
	BYTE bHeader;
	BYTE Index;
	char szFrom[CHARACTER_NAME_MAX_LEN + 1];
	char szMessage[100 + 1];
	int iYang;
	int iWon;
	DWORD ItemVnum;
	DWORD ItemCount;
#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
	DWORD ChangeLookVnum;
#endif
#if defined(ENABLE_REFINE_ELEMENT)
	DWORD RefineElement;
#endif
#if defined(ENABLE_SET_ITEM)
	uint8_t set_value;
#endif
	long alSockets[ITEM_SOCKET_SLOT_MAX_NUM];
#if defined(ENABLE_ITEM_VALUE10)
	long alMinMaxValue[ITEM_MIN_MAX_VALUE_MAX_NUM];
#endif
#if defined(ENABLE_APPLY_RANDOM)
	TPlayerItemAttribute aApplyRandom[ITEM_APPLY_RANDOM_SLOT_MAX_NUM];
#endif
	TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_SLOT_MAX_NUM];
} TPacketGCMailBoxAddData;

typedef struct packet_mailbox_message
{
	time_t SendTime;
	time_t DeleteTime;
	char szTitle[25 + 1];
	bool bIsGMPost;
	bool bIsItemExist;
	bool bIsConfirm;
} TPacketGCMailBoxMessage;

typedef struct packet_mailbox
{
	BYTE bHeader;
	WORD wSize;
} TPacketGCMailBox;

typedef struct packet_mailbox_write
{
	BYTE bHeader;
	char szName[CHARACTER_NAME_MAX_LEN + 1];
	char szTitle[25 + 1];
	char szMessage[100 + 1];
	TItemPos pos;
	int iYang;
	int iWon;
} TPacketCGMailboxWrite;

typedef struct packet_mailbox_write_confirm
{
	BYTE bHeader;
	char szName[CHARACTER_NAME_MAX_LEN + 1];
} TPacketCGMailboxWriteConfirm;
#endif

#if defined(ENABLE_REFINE_ELEMENT)
typedef struct SPacketCGRefineElement
{
	BYTE bHeader;
	
	// 1. bArg is used for close window to clear the info
	// 2. bArg is used for change element type and it represent the new type
	BYTE bArg;
} TPacketCGRefineElement;

typedef struct SPacketGCRefineElement
{
	BYTE bHeader;
	WORD wSrcCell;
	WORD wDstCell;
	BYTE bType;
} TPacketGCRefineElement;
#endif

#if defined(ENABLE_GROWTH_PET_SYSTEM)
enum EPacketGCGrowthPetSubHeader
{
	GROWTHPET_SUBHEADER_GC_WINDOW,
};

enum EPacketCGGrowthPetSubHeader
{
	GROWTHPET_SUBHEADER_CG_WINDOW_TYPE,
	GROWTHPET_SUBHEADER_CG_HATCHING_WINDOW,
};

typedef struct SSubPacketCGGrowthPetWindowType
{
	uint8_t bPetWindowType;
} TSubPacketCGGrowthPetWindowType;

typedef struct SSubPacketCGGrowthPetHatchWindow
{
	bool isOpen;
} TSubPacketCGGrowthPetHatchWindow;

typedef struct SPacketGCGrowthPet
{
	SPacketGCGrowthPet() : bHeader(HEADER_GC_GROWTH_PET) {}
	uint8_t bHeader;
	uint16_t wSize;
	uint8_t bSubHeader;
} TPacketGCGrowthPet;

typedef struct SPacketCGGrowthPet
{
	SPacketCGGrowthPet() : bHeader(HEADER_CG_GROWTH_PET) {}
	uint8_t bHeader;
	uint16_t wSize;
	uint8_t bSubHeader;
} TPacketCGGrowthPet;

// Client > Game Pet Hatching
typedef struct SPacketCGGrowthPetHatching
{
	uint8_t bHeader;
	uint8_t bPos;
	char sGrowthPetName[CItemData::PET_NAME_MAX_SIZE + 1];
} TPacketCGGrowthPetHatching;

// GC: Pet Hatching Response
typedef struct SPacketGCGrowthPetHatching
{
	uint8_t bHeader;
	uint8_t bPos;
	uint8_t bResult;
} TPacketGCGrowthPetHatching;

// CG: Pet Learn Skill Request
typedef struct SPacketCGGrowthPetLearnSkill
{
	uint8_t bHeader;
	uint8_t bSkillBookSlotIndex;
	uint8_t bSkillBookInvenIndex;
} TPacketCGGrowthPetLearnSkill;

// Client to Game
typedef struct SPacketCGGrowthPetSkillUpgrade
{
	uint8_t bHeader;
	uint8_t bslotPos;
	uint8_t bslotIndex;
} TPacketCGGrowthPetSkillUpgrade;

typedef struct SPacketCGGrowthPetSkillUpgradeRequest
{
	uint8_t bHeader;
	uint8_t bslotPos;
	uint8_t bslotIndex;
} TPacketCGGrowthPetSkillUpgradeRequest;

typedef struct SPacketGCGrowthPetSkillUpgradeRequest
{
	uint8_t bHeader;
	uint8_t bSkillSlot;
	uint8_t bSkillIndex;
	uint32_t iPrice;
} TPacketGCGrowthPetSkillUpgradeRequest;

typedef struct SPacketCGGrowthPetFeedRequest
{
	uint8_t bHeader;
	uint8_t bIndex;
	uint16_t iFeedItemsCount;
	uint16_t iFeedItemsCubeSlot[9];
} TPacketCGGrowthPetFeedRequest;

typedef struct SPacketGCGrowthPetFeedResult
{
	uint8_t bHeader;
	bool bResult;
} TPacketGCGrowthPetFeedResult;

typedef struct SPacketCGGrowthPetDeleteSkill
{
	uint8_t bHeader;
	uint8_t bSkillBookDelSlotIndex;
	uint8_t bSkillBookDelInvenIndex;
} TPacketCGGrowthPetDeleteSkill;

typedef struct SPacketCGGrowthPetDeleteAllSkill
{
	uint8_t bHeader;
	uint8_t bPetSkillAllDelBookIndex;
} TPacketCGGrowthPetDeleteAllSkill;

typedef struct SPacketCGGrowthPetNameChange
{
	uint8_t bHeader;
	char sPetName[CItemData::PET_NAME_MAX_SIZE + 1];
	uint8_t bItemWindowType;
	uint16_t bItemWindowCell;
	uint8_t bPetWindowType;
	uint16_t bPetWindowCell;
} TPacketCGGrowthPetNameChange;

typedef struct SPacketGCGrowthPetNameChangeResult
{
	uint8_t bHeader;
	uint8_t bResult;
} TPacketGCGrowthPetNameChangeResult;

// Client Game
// Pet Attr Determine
typedef struct SPacketCGGrowthPetAttrDetermine
{
	uint8_t bHeader;
} TPacketCGGrowthPetAttrDetermine;

// Pet Attr Change
typedef struct SPacketCGGrowthPetAttrChange
{
	uint8_t bHeader;
	uint8_t bPetSlotIndex;
	uint8_t bMaterialSlotIndex;
} TPacketCGGrowthPetAttrChange;

// Game Client
// Pet Attr Determine Result
typedef struct SPacketGCGrowthPetAttrDetermineResult
{
	uint8_t bHeader;
	uint8_t bResult;
} TPacketGCGrowthPetAttrDetermineResult;

// Pet Attr Change
typedef struct SPacketGCGrowthPetAttrChangeResult
{
	uint8_t bHeader;
	uint8_t bResult;
} TPacketGCGrowthPetAttrChangeResult;

typedef struct SPacketCGGrowthPetReviveRequest
{
	uint8_t bHeader;
	TItemPos upBringingPos;
	uint16_t pos[PET_REVIVE_MATERIAL_SLOT_MAX];
	uint16_t count[PET_REVIVE_MATERIAL_SLOT_MAX];
} TPacketCGGrowthPetReviveRequest;

typedef struct SPacketGCGrowthPetReviveResult
{
	uint8_t bHeader;
	bool bResult;
} TPacketGCGrowthPetReviveResult;

typedef struct SPacketGrowthPetInfo
{
	uint8_t bHeader;
	uint16_t wSize;
} TPacketGCGrowthPetInfo;
#endif

#if defined(ENABLE_PREMIUM_PRIVATE_SHOP)
enum EPrivateShopGCSubheader
{
	SUBHEADER_GC_PRIVATE_SHOP_ADD_ENTITY,
	SUBHEADER_GC_PRIVATE_SHOP_DEL_ENTITY,
	SUBHEADER_GC_PRIVATE_SHOP_TITLE,
	SUBHEADER_GC_PRIVATE_SHOP_LOAD,
	SUBHEADER_GC_PRIVATE_SHOP_SET_ITEM,
	SUBHEADER_GC_PRIVATE_SHOP_BALANCE_UPDATE,
	SUBHEADER_GC_PRIVATE_SHOP_OPEN_PANEL,
	SUBHEADER_GC_PRIVATE_SHOP_CLOSE_PANEL,
	SUBHEADER_GC_PRIVATE_SHOP_CLOSE,
	SUBHEADER_GC_PRIVATE_SHOP_START,
	SUBHEADER_GC_PRIVATE_SHOP_END,
	SUBHEADER_GC_PRIVATE_SHOP_REMOVE_ITEM,
	SUBHEADER_GC_PRIVATE_SHOP_REMOVE_MY_ITEM,
	SUBHEADER_GC_PRIVATE_SHOP_ADD_ITEM,
	SUBHEADER_GC_PRIVATE_SHOP_STATE_UPDATE,
	SUBHEADER_GC_PRIVATE_SHOP_WITHDRAW,
	SUBHEADER_GC_PRIVATE_SHOP_ITEM_PRICE_CHANGE,
	SUBHEADER_GC_PRIVATE_SHOP_ITEM_MOVE,
	SUBHEADER_GC_PRIVATE_SHOP_TITLE_CHANGE,

	SUBHEADER_GC_PRIVATE_SHOP_SEARCH_OPEN_LOOK_MODE,
	SUBHEADER_GC_PRIVATE_SHOP_SEARCH_OPEN_TRADE_MODE,
	SUBHEADER_GC_PRIVATE_SHOP_SEARCH_RESULT,
	SUBHEADER_GC_PRIVATE_SHOP_SEARCH_UPDATE,
};

enum EPrivateShopCGSubheader
{
	SUBHEADER_CG_PRIVATE_SHOP_BUILD,
	SUBHEADER_CG_PRIVATE_SHOP_CLOSE,
	SUBHEADER_CG_PRIVATE_SHOP_PANEL_OPEN,
	SUBHEADER_CG_PRIVATE_SHOP_PANEL_CLOSE,
	SUBHEADER_CG_PRIVATE_SHOP_START,
	SUBHEADER_CG_PRIVATE_SHOP_END,
	SUBHEADER_CG_PRIVATE_SHOP_BUY,
	SUBHEADER_CG_PRIVATE_SHOP_WITHDRAW,
	SUBHEADER_CG_PRIVATE_SHOP_MODIFY,
	SUBHEADER_CG_PRIVATE_SHOP_STATE_UPDATE,
	SUBHEADER_CG_PRIVATE_SHOP_ITEM_PRICE_CHANGE,
	SUBHEADER_CG_PRIVATE_SHOP_ITEM_MOVE,
	SUBHEADER_CG_PRIVATE_SHOP_ITEM_CHECKIN,
	SUBHEADER_CG_PRIVATE_SHOP_ITEM_CHECKOUT,
	SUBHEADER_CG_PRIVATE_SHOP_TITLE_CHANGE,
	SUBHEADER_CG_PRIVATE_SHOP_WARP_REQUEST,

	SUBHEADER_CG_PRIVATE_SHOP_SEARCH_CLOSE,
	SUBHEADER_CG_PRIVATE_SHOP_SEARCH,
	SUBHEADER_CG_PRIVATE_SHOP_SEARCH_BUY,
};

typedef struct SSalePrice
{
	long long llGold;
	DWORD dwCheque;
} TItemPrice;

typedef struct SPrivateShopItem
{
	TItemPos TPos;
	long long llGold;
	DWORD dwCheque;
	WORD wDisplayPos;
} TPrivateShopItem;

typedef struct SPrivateShopItemData
{
	DWORD dwVnum;
	TItemPrice TPrice;
	time_t tCheckin;
	DWORD dwCount;
	WORD wPos;
#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
	DWORD dwTransmutationVnum;
#endif
#if defined(ENABLE_REFINE_ELEMENT)
	DWORD dwRefineElement;
#endif
#if defined(ENABLE_SET_ITEM)
	uint8_t set_value;
#endif
	long alSockets[ITEM_SOCKET_SLOT_MAX_NUM];
#if defined(ENABLE_ITEM_VALUE10)
	long alMinMaxValue[ITEM_MIN_MAX_VALUE_MAX_NUM];
#endif
#if defined(ENABLE_APPLY_RANDOM)
	TPlayerItemAttribute aApplyRandom[ITEM_APPLY_RANDOM_SLOT_MAX_NUM];
#endif
	TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_SLOT_MAX_NUM];
} TPrivateShopItemData;

typedef struct SPrivateShopSearchData
{
	DWORD dwShopID;
	char szOwnerName[CHARACTER_NAME_MAX_LEN + 1];
	DWORD dwVnum;
	TItemPrice TPrice;
	DWORD dwCount;
	WORD wPos;
#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
	DWORD dwTransmutationVnum;
#endif
#if defined(ENABLE_REFINE_ELEMENT)
	DWORD dwRefineElement;
#endif
#if defined(ENABLE_SET_ITEM)
	uint8_t set_value;
#endif
	long alSockets[ITEM_SOCKET_SLOT_MAX_NUM];
#if defined(ENABLE_ITEM_VALUE10)
	long alMinMaxValue[ITEM_MIN_MAX_VALUE_MAX_NUM];
#endif
#if defined(ENABLE_APPLY_RANDOM)
	TPlayerItemAttribute aApplyRandom[ITEM_APPLY_RANDOM_SLOT_MAX_NUM];
#endif
	TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_SLOT_MAX_NUM];
	time_t tCheckin;
	BYTE bState;
} TPrivateShopSearchData;

typedef struct SPacketCGPrivateShop
{
	BYTE bHeader;
	BYTE bSubHeader;
} TPacketCGPrivateShop;

typedef struct SPacketGCPrivateShopAddEntity
{
	long lX;
	long lY;
	long lZ;
	DWORD dwVID;
	DWORD dwVnum;
	char szName[CHARACTER_NAME_MAX_LEN + 1];
	BYTE bTitleType;
	char szTitle[TITLE_MAX_LEN + 1];
} TPacketGCPrivateShopAddEntity;

typedef struct SPacketGCPrivateShopDelEntity
{
	DWORD dwVID;
} TPacketGCPrivateShopDelEntity;

typedef struct SPacketGCPrivateShopTitle
{
	DWORD dwVID;
	char szTitle[TITLE_MAX_LEN + 1];
	BYTE bTitleType;
} TPacketGCPrivateShopTitle;

typedef struct SPacketCGPrivateShopBuild
{
	char szTitle[TITLE_MAX_LEN + 1];
	DWORD dwPolyVnum;
	BYTE bTitleType;
	BYTE bPageCount;
	WORD wItemCount;
} TPacketCGPrivateShopBuild;

typedef struct SPacketCGPrivateShopItemPriceChange
{
	WORD wPos;
	TItemPrice TPrice;
} TPacketCGPrivateShopItemPriceChange;

typedef struct SPacketCGPrivateShopItemMove
{
	WORD wPos;
	WORD wChangePos;
} TPacketCGPrivateShopItemMove;

typedef struct SPacketCGPrivateShopItemCheckin
{
	TItemPos TSrcPos;
	TItemPrice TPrice;
	int iDstPos;
} TPacketCGPrivateShopItemCheckin;

typedef struct SPacketCGPrivateShopItemCheckout
{
	WORD wSrcPos;
	int iDstPos;
} TPacketCGPrivateShopItemCheckout;

typedef struct SPrivateShopSearchFilter
{
	DWORD dwVnum;
	char szOwnerName[CHARACTER_NAME_MAX_LEN + 1];

	int iItemType;
	int iItemSubType;

	int iJob;
	int iGender;

	WORD wMinStack;
	WORD wMaxStack;

	BYTE bMinRefine;
	BYTE bMaxRefine;

	DWORD dwMinLevel;
	DWORD dwMaxLevel;

	TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_SLOT_MAX_NUM];
	WORD wAcceAbsorption;
	BYTE bAlchemyLevel;
	BYTE bAlchemyClarity;
} TPrivateShopSearchFilter;

typedef struct SPacketCGPrivateShopSearch
{
	TPrivateShopSearchFilter Filter;
	bool bUseFilter;
} TPacketCGPrivateShopSearch;

typedef struct SPrivateShopSearchSelectedItem
{
	DWORD dwShopID;
	WORD wPos;
	TItemPrice TPrice;
} SPrivateShopSearchSelectedItem;

typedef struct SPacketCGPrivateShopSearchBuy
{
	SPrivateShopSearchSelectedItem aSelectedItems[10]; // SELECTED_ITEM_MAX_NUM;
} TPacketCGPrivateShopSearchBuy;

typedef struct SPacketGCPrivateShop
{
	BYTE bHeader;
	WORD wSize;
	BYTE bSubHeader;
} TPacketGCPrivateShop;

typedef struct SPacketGCPrivateShopLoad
{
	char szTitle[SHOP_SIGN_MAX_LEN + 1];
	long long llGold;
	DWORD dwCheque;
	long lX;
	long lY;
	BYTE bChannel;
	BYTE bState;
	BYTE bPageCount;
} TPacketGCPrivateShopLoad;

typedef struct SPacketGCPrivateShopOpen
{
	char szTitle[SHOP_SIGN_MAX_LEN + 1];
	BYTE bState;
	BYTE bPageCount;
	DWORD dwVID;
	TPrivateShopItemData aItems[PRIVATE_SHOP_HOST_ITEM_MAX_NUM];
} TPacketGCPrivateShopOpen;

typedef struct SPacketGCPrivateStateUpdate
{
	BYTE bState;
	bool bIsMainPlayerPrivateShop;
} TPacketGCPrivateStateUpdate;

typedef struct SPacketGCPrivateShopBalanceUpdate
{
	TItemPrice TPrice;
} TPacketGCPrivateShopBalanceUpdate;

typedef struct SPacketGCPrivateShopItemPriceChange
{
	WORD wPos;
	TItemPrice TPrice;
} TPacketGCPrivateShopItemPriceChange;

typedef struct SPacketGCPrivateShopItemMove
{
	WORD wPos;
	WORD wChangePos;
} TPacketGCPrivateShopItemMove;

typedef struct SPacketGCPrivateShopSearchUpdate
{
	DWORD dwShopID;
	int iSpecificItemPos;
	BYTE bState;
} TPacketGCPrivateShopSearchUpdate;
#endif

#if defined(ENABLE_ATTR_6TH_7TH)
enum EAttr67AddHeader
{
	HEADER_CG_ATTR67_ADD = 173,
};

enum EAttr67AddSubHeader
{
	SUBHEADER_CG_ATTR67_ADD_CLOSE,
	SUBHEADER_CG_ATTR67_ADD_OPEN,
	SUBHEADER_CG_ATTR67_ADD_REGIST,
};

typedef struct SPacketCGAttr67Add
{
	BYTE byHeader;
	BYTE bySubHeader;
	TAttr67AddData Attr67AddData;
} TPacketCGAttr67Add;
#endif

#if defined(ENABLE_CUBE_RENEWAL)
enum EPacketCGCubeRenewalSubHeader
{
	CUBE_RENEWAL_MAKE,
	CUBE_RENEWAL_CLOSE_STATE,
};

/*Client -> Game*/
typedef struct SPacketCGCubeRenewal
{
	SPacketCGCubeRenewal() : bHeader(HEADER_CG_CUBE_RENEWAL) {}
	uint8_t bHeader;
	uint16_t wSize;
	uint8_t bSubHeader;
} TPacketCGCubeRenewal;

typedef struct SSubPacketCGCubeRenwalMake
{
	int vnum;
	int multiplier;
	int indexImprove;
	int itemReq[5];
} TSubPacketCGCubeRenwalMake;

typedef struct SSubPacketCGCubeRenwalClose
{
	int close_state;
} TSubPacketCGCubeRenwalClose;

/*Game -> Client*/
enum EPacketGCCubeRenewalSubHeader
{
	CUBE_RENEWAL_OPEN,
	CUBE_RENEWAL_CLOSE,
};

typedef struct SPacketGCCubeRenewal
{
	SPacketGCCubeRenewal() : bHeader(HEADER_GC_CUBE_RENEWAL) {}
	uint8_t bHeader;
	uint16_t wSize;
	uint8_t bSubHeader;
} TPacketGCCubeRenewal;

typedef struct SSubPacketGCCubeRenewalOpenClose
{
	uint32_t npc_vnum;
	bool open_state;
} TSubPacketGCCubeRenewalOpenClose;

typedef struct dates_cube_renewal
{
	uint32_t npc_vnum;
	uint32_t index;

	uint32_t vnum_reward;
	int count_reward;
	bool item_reward_stackable;

	uint32_t vnum_material_1;
	int count_material_1;
	uint32_t vnum_material_2;
	int count_material_2;
	uint32_t vnum_material_3;
	int count_material_3;
	uint32_t vnum_material_4;
	int count_material_4;
	uint32_t vnum_material_5;
	int count_material_5;

	int gold;
	int percent;
	int gem;

	uint32_t allowCopy;
#if defined(ENABLE_SET_ITEM)
	uint8_t set_value;
	uint32_t not_remove;
#endif

	char category[100];
} TInfoDateCubeRenewal;
#endif

#if defined(ENABLE_MOVE_COSTUME_ATTR)
typedef struct SMoveCostumeAttr
{
	BYTE header;
	TItemPos slotMedium;
	TItemPos slotBase;
	TItemPos slotMaterial;
} TMoveCostumeAttr;
#endif

#if defined(ENABLE_ENTITY_PRELOADING)
/*** HEADER_GC_PRELOAD_ENTITIES ***/
typedef struct packet_preload_entities
{
	uint8_t header;
	uint16_t size;
	uint16_t count;
} TPacketGCPreloadEntities;
#endif

#if defined(ENABLE_RIDING_EXTENDED)
typedef struct SPacketCGMountUpGrade
{
	uint8_t header;
	uint8_t iSubHeader;
} TPacketCGMountUpGrade;

typedef struct SPacketGCMountUpGrade
{
	uint8_t header;
	uint8_t subheader;
	uint8_t horse_level;
	uint8_t is_fail;
	uint32_t existing_exp;
} TPacketGCMountUpGrade;

typedef struct SPacketGCMountUpGradeChat
{
	uint8_t header;
	uint8_t type;
	uint16_t value;
} TPacketGCMountUpGradeChat;
#endif

#ifdef ENABLE_SWITCHBOT
enum ECGSwitchbotSubheader
{
	SUBHEADER_CG_SWITCHBOT_START,
	SUBHEADER_CG_SWITCHBOT_STOP,
};

struct TPacketCGSwitchbot
{
	BYTE header;
	int size;
	BYTE subheader;
	BYTE slot;
};

enum EGCSwitchbotSubheader
{
	SUBHEADER_GC_SWITCHBOT_UPDATE,
	SUBHEADER_GC_SWITCHBOT_UPDATE_ITEM,
	SUBHEADER_GC_SWITCHBOT_SEND_ATTRIBUTE_INFORMATION,
};

struct TPacketGCSwitchbot
{
	BYTE header;
	int size;
	BYTE subheader;
	BYTE slot;
};

struct TSwitchbotUpdateItem
{
	BYTE	slot;
	BYTE	vnum;
	BYTE	count;
	long	alSockets[ITEM_SOCKET_SLOT_MAX_NUM];
	TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_SLOT_MAX_NUM];
};
#endif

#ifdef ENABLE_SHOW_CHEST_DROP
typedef struct SPacketCGChestDropInfo
{
	BYTE header;
	DWORD dwChestVnum;
	TItemPos pos;
} TPacketCGChestDropInfo;

typedef struct SChestDropInfoTable
{
	BYTE bPageIndex;
	WORD bSlotIndex;
	DWORD dwItemVnum;
	DWORD bItemCount;
} TChestDropInfoTable;

typedef struct SPacketGCChestDropInfo
{
	BYTE bHeader;
	int wSize;
	DWORD dwChestVnum;
	TItemPos pos;
} TPacketGCChestDropInfo;
#endif

#if defined(ENABLE_LEFT_SEAT)
enum ELeftSeatCGSubHeader
{
	LEFT_SEAT_SET_WAIT_TIME_INDEX,
	LEFT_SEAT_SET_LOGOUT_TIME_INDEX,
	LEFT_SEAT_DISABLE_LOGOUT_STATE,
};

typedef struct SPacketCGLeftSeat
{
	BYTE bHeader;
	BYTE bSubHeader;
	BYTE bIndex;
} TPacketCGLeftSeat;
#endif

#ifdef ENABLE_EVENT_MANAGER
typedef struct SPacketCGRequestEventData
{
	BYTE bHeader;
	BYTE bMonth;
} TPacketCGRequestEventData;

typedef struct SPacketGCEventInfo
{
	BYTE	bHeader;
	int		iSize;
} TPacketGCEventInfo;

typedef struct SPacketGCEventReload
{
	BYTE	bHeader;
} TPacketGCEventReload;

typedef struct SPacketEventData
{
	DWORD	dwID;
	BYTE	bType;
	long	startTime;
	long	endTime;
	int		iValue0;
	int		iValue1;
	bool	bCompleted;
} TPacketEventData;
#endif

typedef struct command_request_event_quest
{
	BYTE		bHeader;
	char		szName[QUEST_NAME_MAX_NUM + 1];
} TPacketCGRequestEventQuest;

#if defined(ENABLE_TREASURE_HUNT)
enum
{
	TREASURE_HUNT_REWARD_LIST_COUNT = 25,
	TREASURE_HUNT_MAX_ROUND = 10,
	TREASURE_HUNT_ROUND_REWARD_MAX = 15,
	TREASURE_HUNT_CG_REQUEST_INFO = 0,
	TREASURE_HUNT_CG_LEAVE_DUNGEON = 1,
	TREASURE_HUNT_CG_GOBLIN_ARRIVED = 2,
	TREASURE_HUNT_CG_REQUEST_REWARD_SETTING = 3,
	TREASURE_HUNT_CG_REQUEST_REWARD_RESET = 4,
	TREASURE_HUNT_CG_REQUEST_TREASURE_HUNT = 5,
	TREASURE_HUNT_CG_REQUEST_ACCUMULATED_REWARD_INFO = 6,
	TREASURE_HUNT_CG_REQUEST_GET_ACCUMULATED_REWARD = 7,
	TREASURE_HUNT_CG_REQUEST_RANKING = 8,
};

enum ETreasureHuntMessageType
{
	TREASURE_HUNT_MSG_EVENT_ON = 0,
	TREASURE_HUNT_MSG_EVENT_OFF = 1,
	TREASURE_HUNT_MSG_NOTICE_CAN_GET_ACCUMULATED_REWARD = 2,
	TREASURE_HUNT_MSG_NOTICE_REMAIN_BUFF = 3,
	TREASURE_HUNT_MSG_NOTICE_EXHAUSTED_BUFF = 4,
	TREASURE_HUNT_MSG_NOT_ENOUGH_DRAGON_SOUL_INVENTORY_SPACE = 5,
	TREASURE_HUNT_MSG_CANNOT_ENTER_DUNGEON_MAX_GOLD = 6,
	TREASURE_HUNT_MSG_DUNGEON_REMAINING_TIME = 7,
	TREASURE_HUNT_MSG_DUNGEON_OVER_TIME = 8,
	TREASURE_HUNT_MSG_DUNGEON_FIND_TREASURE_BOX = 9,
	TREASURE_HUNT_MSG_DUNGEON_GIVE_REWARD_GOLD = 10,
	TREASURE_HUNT_MSG_DUNGEON_ESCORT_START_1 = 11,
	TREASURE_HUNT_MSG_DUNGEON_ESCORT_START_2 = 12,
	TREASURE_HUNT_MSG_DUNGEON_GET_GOLD_IN_DUNGEON_WHEN_MOB_KILL = 13,
	TREASURE_HUNT_MSG_DUNGEON_CANNOT_GET_GOLD_IN_DUNGEON = 14,
	TREASURE_HUNT_MSG_DUNGEON_REPLAY_ESCORT = 15,
	TREASURE_HUNT_MSG_DUNGEON_GIVEUP_1 = 16,
	TREASURE_HUNT_MSG_DUNGEON_GIVEUP_2 = 17,
	TREASURE_HUNT_MSG_EVENT_CANNOT_ENTER_DUNGEON_LEVEL = 18,
	TREASURE_HUNT_MSG_EVENT_CANNOT_ENTER_DUNGEON_PARTY = 19,
	TREASURE_HUNT_MSG_EVENT_CANNOT_RESET_REWARD_LIST = 20,
	TREASURE_HUNT_MSG_EVENT_CANNOT_REWARD_RESET = 21,
	TREASURE_HUNT_MSG_EVENT_GET_ACCUMULATED_REWARD_BUTTON_TOOLTIP = 22,
	TREASURE_HUNT_MSG_EVENT_INCREASE_ACCUMULATED_COUNT = 23,
	TREASURE_HUNT_MSG_EVENT_NOT_ENOUGH_GOLD = 24,
	TREASURE_HUNT_MSG_EVENT_NOT_ENOUGH_INVENTORY_SPACE = 25,
	TREASURE_HUNT_MSG_EVENT_NOT_ENOUGH_MASTER_KEY = 26,
	TREASURE_HUNT_MSG_EVENT_REWARD_BUTTON_TOOLTIP_2 = 27,
	TREASURE_HUNT_MSG_EVENT_CANNOT_INCREASE_ACCUMULATED_COUNT = 28,
	TREASURE_HUNT_MSG_EVENT_CANNOT_USE_DUNGEON_TICKET = 29,
};

enum
{
	TREASURE_HUNT_GC_MESSAGE = 0,
	TREASURE_HUNT_GC_UI_INFO = 1,
	TREASURE_HUNT_GC_DUNGEON_STATE = 2,
	TREASURE_HUNT_GC_OPEN_ACCUMULATED_REWARD_LIST = 3,
	TREASURE_HUNT_GC_REWARD_SETTING_SUCCESS = 4,
	TREASURE_HUNT_GC_GET_REWARD_SUCCESS = 5,
	TREASURE_HUNT_GC_RESET_REWARD_LIST_SUCCESS = 6,
	TREASURE_HUNT_GC_GET_ACCUMULATED_REWARD_SUCCESS = 7,
};

typedef struct SPacketCGTreasureHunt
{
	BYTE bHeader;
	BYTE bSubHeader;
} TPacketCGTreasureHunt;

typedef struct SPacketGCTreasureHuntMessage
{
	BYTE bHeader;
	WORD wSize;
	BYTE bSubHeader;
	BYTE bChatType;
	BYTE bMessageType;
	DWORD dwData;
} TPacketGCTreasureHuntMessage;

typedef struct STreasureHuntUISlotEntry
{
	DWORD dwVnum;
	WORD wCount;
	BYTE bClaimed;
	BYTE bEnabled;
} TTreasureHuntUISlotEntry;

typedef struct SPacketGCTreasureHuntUIInfo
{
	BYTE bHeader;
	WORD wSize;
	BYTE bSubHeader;
	BYTE bIsEnable;
	DWORD dwGold;
	DWORD dwRound;
	BYTE bVirtualKeyCount;
	BYTE bClaimCount;
	BYTE bRewardListType;
	BYTE bIsRewardRevealed;
	BYTE bCanGetReward;
	BYTE bCanGetAccumulatedReward;
	DWORD dwClaimedMask;
	TTreasureHuntUISlotEntry slots[25];
} TPacketGCTreasureHuntUIInfo;

typedef struct SPacketGCTreasureHuntDungeonState
{
	BYTE bHeader;
	WORD wSize;
	BYTE bSubHeader;
	BYTE bIsEnable;
	BYTE bInDungeon;
	BYTE bDungeonPhase;
	BYTE bCurrentPath;
	BYTE bCorrectChestPath;
	BYTE bGoblinBuffMask;
	DWORD dwGold;
	DWORD dwRound;
	int iCheckpointCleared;
	DWORD dwGoblinHP;
	DWORD dwGoblinMaxHP;
} TPacketGCTreasureHuntDungeonState;

typedef struct SPacketGCTreasureHuntGetRewardSuccess
{
	BYTE bHeader;
	WORD wSize;
	BYTE bSubHeader;
	BYTE bSlotIndex;
	DWORD dwVnum;
	WORD wCount;
	BYTE bVirtualKeyCount;
} TPacketGCTreasureHuntGetRewardSuccess;

typedef struct STreasureHuntRoundRewardEntry
{
	DWORD dwVnum;
	WORD wCount;
	BYTE bGuaranteed;
	BYTE bGlobalLimited;
	int iRemaining;
} TTreasureHuntRoundRewardEntry;

typedef struct STreasureHuntRoundInfo
{
	BYTE bRewardCount;
	BYTE bRandomPick;
	TTreasureHuntRoundRewardEntry rewards[15];
} TTreasureHuntRoundInfo;

typedef struct SPacketGCTreasureHuntAccumulatedList
{
	BYTE bHeader;
	WORD wSize;
	BYTE bSubHeader;
	BYTE bCurrentRound;
	BYTE bCanClaim;
	TTreasureHuntRoundInfo rounds[11];
} TPacketGCTreasureHuntAccumulatedList;
#endif

#if defined(__ENABLE_SKILL_SELECT__)
typedef struct SPacketCGSkillSelect
{
	uint8_t bHeader;
	uint8_t skill_group;
} TPacketCGSkillSelect;

enum class EPacketSkillSelectSkillGroup : uint8_t
{
	SKILL_GROUP_NONE,
	SKILL_GROUP_1,
	SKILL_GROUP_2
};

typedef struct SPacketOpenSkillSelect
{
	uint8_t bHeader;
	uint8_t bJob;
} TPacketOpenSkillSelect;
#endif

#pragma pack(pop)
