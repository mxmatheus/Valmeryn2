#ifndef __INC_PACKET_H__
#define __INC_PACKET_H__

enum CG_HEADERS
{
	HEADER_CG_LOGIN = 1,
	HEADER_CG_ATTACK = 2,
	HEADER_CG_CHAT = 3,
	HEADER_CG_CHARACTER_CREATE = 4,
	HEADER_CG_CHARACTER_DELETE = 5,
	HEADER_CG_CHARACTER_SELECT = 6,
	HEADER_CG_MOVE = 7,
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
#if defined(__NEW_DROP_DIALOG__)
	HEADER_CG_ITEM_DESTROY = 21,
#endif

	//HEADER_CG_UNUSED = 22,
#if defined(__EXTEND_INVEN_SYSTEM__)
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
#if defined(__MYSHOP_DECO__)
	HEADER_CG_MYSHOP_DECO = 56,
#endif
	//HEADER_CG_UNUSED = 58,

#if defined(__SEND_TARGET_INFO__)
	HEADER_CG_TARGET_INFO = 59,
#endif
	HEADER_CG_ITEM_USE_TO_ITEM = 60,
	HEADER_CG_TARGET = 61,

	//HEADER_CG_UNUSED = 62,
	//HEADER_CG_UNUSED = 63,

	HEADER_CG_TEXT = 64,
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
	HEADER_CG_ITEM_GIVE = 83,

	//HEADER_CG_UNUSED = 84,
	//HEADER_CG_UNUSED = 85,
	//HEADER_CG_UNUSED = 86,
	//HEADER_CG_UNUSED = 87,
	//HEADER_CG_UNUSED = 88,
	//HEADER_CG_UNUSED = 89,

	HEADER_CG_EMPIRE = 90,

#if defined(__GEM_SYSTEM__)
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
	//HEADER_CG_UNUSED = 107,
	//HEADER_CG_UNUSED = 108,
	HEADER_CG_LOGIN2 = 109,
	HEADER_CG_DUNGEON = 110,
	HEADER_CG_LOGIN3 = 111,

	HEADER_CG_GUILD_SYMBOL_UPLOAD = 112,
	HEADER_CG_SYMBOL_CRC = 113,

	// SCRIPT_SELECT_ITEM
	HEADER_CG_SCRIPT_SELECT_ITEM = 114,
	// END_OF_SCRIPT_SELECT_ITEM

	//HEADER_CG_UNUSED = 115,

	//HEADER_CG_UNUSED = 116,

	//HEADER_CG_UNUSED = 118,
#ifdef __EVENT_MANAGER__
	HEADER_CG_REQUEST_EVENT_DATA = 118,
#endif
	//HEADER_CG_UNUSED = 119,
	HEADER_CG_WHISPER_DETAILS = 120,
#if defined(__LEFT_SEAT__)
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
#if defined(__SKILLBOOK_COMB_SYSTEM__)
	HEADER_CG_SKILLBOOK_COMB = 151,
#endif
	//HEADER_CG_UNUSED = 152,
	//HEADER_CG_UNUSED = 153,
	//HEADER_CG_UNUSED = 154,
	//HEADER_CG_UNUSED = 155,
	//HEADER_CG_UNUSED = 156,
	//HEADER_CG_UNUSED = 157,
	//HEADER_CG_UNUSED = 158,
#if defined(__GROWTH_PET_SYSTEM__)
	HEADER_CG_GROWTH_PET = 160,
	HEADER_CG_GROWTH_PET_HATCHING = 161,
	HEADER_CG_GROWTH_PET_LEARN_SKILL = 162,
	HEADER_CG_GROWTH_PET_SKILL_UPGRADE = 163,
	HEADER_CG_GROWTH_PET_SKILL_UPGRADE_REQUEST = 164,
	HEADER_CG_GROWTH_PET_FEED_REQUEST = 165,
	HEADER_CG_GROWTH_PET_DELETE_SKILL = 166,
	HEADER_CG_GROWTH_PET_ALL_DEL_SKILL = 167,
	HEADER_CG_GROWTH_PET_NAME_CHANGE = 168,
#if defined(__GROWTH_PET_SYSTEM__)
	HEADER_CG_GROWTH_PET_ATTR_DETERMINE = 169,
	HEADER_CG_GROWTH_PET_ATTR_CHANGE = 170,
#endif
#if defined(__GROWTH_PET_SYSTEM__)
	HEADER_CG_GROWTH_PET_REVIVE_REQUEST = 171,
#endif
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
#if defined(__REFINE_ELEMENT_SYSTEM__)
	HEADER_CG_REFINE_ELEMENT = 199,
#endif

	//HEADER_CG_ROULETTE = 200,
	//HEADER_CG_UNUSED = 201,
#if defined(__RIDING_EXTENDED__)
	HEADER_CG_MOUNT_UP_GRADE = 202,
#endif

	//HEADER_CG_HS_ACK = 203,
	//HEADER_CG_XTRAP_ACK = 204,

	HEADER_CG_DRAGON_SOUL_REFINE = 205,
	HEADER_CG_STATE_CHECKER = 206,

	HEADER_CG_PHASE = 207,
#if defined(__LUCKY_BOX__)
	HEADER_CG_LUCKY_BOX = 208,
#endif
#if defined(__PREMIUM_PRIVATE_SHOP__)
	HEADER_CG_PRIVATE_SHOP = 209,
#endif
#if defined(__MOVE_COSTUME_ATTR__)
	HEADER_CG_MOVE_COSTUME_ATTR = 210,
#endif
#if defined(__ACCE_COSTUME_SYSTEM__)
	HEADER_CG_ACCE = 211,
#endif
	//HEADER_CG_UNUSED = 212,
	//HEADER_CG_UNUSED = 214,
#if defined(__MAILBOX__)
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
#if defined(__CHANGE_LOOK_SYSTEM__)
	HEADER_CG_CHANGE_LOOK = 228,
#endif
#if defined(__LOOT_FILTER_SYSTEM__)
	HEADER_CG_LOOT_FILTER = 229,
#endif
	HEADER_CG_CHANGE_LANGUAGE = 230,
#if defined(__AURA_COSTUME_SYSTEM__)
	HEADER_CG_AURA = 231,
#endif
	//HEADER_CG_UNUSED = 232,
#if defined(__CUBE_RENEWAL__)
	HEADER_CG_CUBE_RENEWAL = 236,
#endif
	//HEADER_CG_UNUSED = 238,
#if defined(__TREASURE_HUNT__)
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
	HEADER_CG_KEY_AGREEMENT = 0xfb, // 251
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
	HEADER_GC_MOVE = 3,
	HEADER_GC_CHAT = 4,
	HEADER_GC_SYNC_POSITION = 5,

	HEADER_GC_LOGIN_SUCCESS = 6,
	HEADER_GC_LOGIN_FAILURE = 7,

	HEADER_GC_CHARACTER_CREATE_SUCCESS = 8,
	HEADER_GC_CHARACTER_CREATE_FAILURE = 9,
	HEADER_GC_CHARACTER_DELETE_SUCCESS = 10,
	HEADER_GC_CHARACTER_DELETE_WRONG_SOCIAL_ID = 11,

	//HEADER_CG_UNUSED = 12,
	HEADER_GC_STUN = 13,
	HEADER_GC_DEAD = 14,

	HEADER_GC_MAIN_CHARACTER_OLD = 15,
	HEADER_GC_CHARACTER_POINTS = 16,
	HEADER_GC_CHARACTER_POINT_CHANGE = 17,
	HEADER_GC_CHANGE_SPEED = 18,
	HEADER_GC_CHARACTER_UPDATE = 19,

	HEADER_GC_ITEM_DEL = 20,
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

	HEADER_GC_LOGIN_SUCCESS_NEWSLOT = 32,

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
#if defined(__SEND_TARGET_INFO__)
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
	HEADER_GC_SKILL_LEVEL_OLD = 72,
	//HEADER_GC_UNUSED = 73,
	HEADER_GC_MESSENGER = 74,
	HEADER_GC_GUILD = 75,
	HEADER_GC_SKILL_LEVEL = 76,

	HEADER_GC_PARTY_INVITE = 77,
	HEADER_GC_PARTY_ADD = 78,
	HEADER_GC_PARTY_UPDATE = 79,
	HEADER_GC_PARTY_REMOVE = 80,

	HEADER_GC_QUEST_INFO = 81,
	HEADER_GC_REQUEST_MAKE_GUILD = 82,
	HEADER_GC_PARTY_PARAMETER = 83,
#if defined(__WJ_SHOW_PARTY_ON_MINIMAP__)
	HEADER_GC_PARTY_POSITION_INFO = 84,
#endif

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
	HEADER_GC_REFINE_INFORMATION_OLD = 95,
	//HEADER_GC_OBSERVER_ADD = 96,
	//HEADER_GC_OBSERVER_REMOVE = 97,
	//HEADER_GC_OBSERVER_MOVE = 98,
	HEADER_GC_VIEW_EQUIP = 99,

	HEADER_GC_MARK_BLOCK = 100,
	//HEADER_GC_MARK_DIFF_DATA = 101,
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
	HEADER_GC_SKILL_GROUP = 112,
	HEADER_GC_MAIN_CHARACTER = 113,

	HEADER_GC_SEPCIAL_EFFECT = 114,
	HEADER_GC_NPC_POSITION = 115,

	//HEADER_CG_UNUSED = 116,
	//HEADER_GC_UNUSED = 117,
	HEADER_GC_LOGIN_KEY = 118,

	HEADER_GC_REFINE_INFORMATION = 119,
	//HEADER_GC_CHARACTER_ADD2 = 120,
	HEADER_GC_CHANNEL = 121,

	HEADER_GC_MALL_OPEN = 122,

	HEADER_GC_TARGET_UPDATE = 123,
	HEADER_GC_TARGET_DELETE = 124,
	HEADER_GC_TARGET_CREATE = 125,

	HEADER_GC_AFFECT_ADD = 126,
	HEADER_GC_AFFECT_REMOVE = 127,

	HEADER_GC_MALL_SET = 128,
	HEADER_GC_MALL_DEL = 129,

	HEADER_GC_LAND_LIST = 130,
	HEADER_GC_LOVER_INFO = 131,
	HEADER_GC_LOVE_POINT_UPDATE = 132,

	HEADER_GC_SYMBOL_DATA = 133,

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

	//HEADER_CG_UNUSED = 154,
#if defined(__RIDING_EXTENDED__)
	HEADER_GC_MOUNT_UP_GRADE = 155,
	HEADER_GC_MOUNT_UP_GRADE_CHAT = 156,
#endif
	//HEADER_GC_UNUSED = 158,
	//HEADER_GC_UNUSED = 159,
#ifdef __EVENT_MANAGER__
	HEADER_GC_EVENT_INFO = 158,
	HEADER_GC_EVENT_RELOAD = 159,
#endif
	HEADER_GC_WHISPER_DETAILS = 160,
#if defined(__GEM_SYSTEM__)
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
#if defined(__GROWTH_PET_SYSTEM__)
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
#if defined(__REFINE_ELEMENT_SYSTEM__)
	HEADER_GC_REFINE_ELEMENT = 198,
#endif
	//HEADER_GC_UNUSED = 199,

	// ROULETTE
	HEADER_GC_ROULETTE = 200,
	// END_ROULETTE

	//HEADER_GC_UNUSED = 201,
	//HEADER_GC_UNUSED = 202,
	//HEADER_GC_UNUSED = 203,

	//HEADER_GC_UNUSED = 204,
	//HEADER_GC_UNUSED = 205,
	//HEADER_GC_UNUSED = 206,
	//HEADER_GC_UNUSED = 207,

	HEADER_GC_SPECIFIC_EFFECT = 208,

	HEADER_GC_DRAGON_SOUL_REFINE = 209,
	HEADER_GC_RESPOND_CHANNELSTATUS = 210,

#if defined(__PREMIUM_PRIVATE_SHOP__)
	HEADER_GC_PRIVATE_SHOP = 211,
#endif

#if defined(__DROP_DESTROY_TIME__)
	HEADER_GC_ITEM_DESTROY_TIME = 212,
#endif
#if defined(__ENTITY_PRELOADING__)
	HEADER_GC_PRELOAD_ENTITIES = 213,
#endif
	//HEADER_GC_UNUSED = 214,
#if defined(__ACCE_COSTUME_SYSTEM__)
	HEADER_GC_ACCE = 215,
#endif
	HEADER_GC_REQUEST_CHANGE_LANGUAGE = 216,
#if defined(__LUCKY_BOX__)
	HEADER_GC_LUCKY_BOX = 217,
#endif
#ifdef ENABLE_SHOW_CHEST_DROP
	HEADER_GC_CHEST_DROP_INFO = 219,
#else
	//HEADER_GC_UNUSED = 219,
#endif
	//HEADER_GC_UNUSED = 220,
#if defined(__MAILBOX__)
	HEADER_GC_MAILBOX_PROCESS = 221,
	HEADER_GC_MAILBOX = 222,
	HEADER_GC_MAILBOX_ADD_DATA = 223,
	HEADER_GC_MAILBOX_ALL = 224,
	HEADER_GC_MAILBOX_UNREAD = 225,
#endif
#if defined(__CUBE_RENEWAL__)
	HEADER_GC_CUBE_RENEWAL = 226,
#endif
#if defined(__CHANGE_LOOK_SYSTEM__)
	HEADER_GC_CHANGE_LOOK_SET = 228,
	HEADER_GC_CHANGE_LOOK_DEL = 229,
	HEADER_GC_CHANGE_LOOK_FREE_SET = 230,
	HEADER_GC_CHANGE_LOOK_FREE_DEL = 231,
#endif
#if defined(__AURA_COSTUME_SYSTEM__)
	HEADER_GC_AURA = 232,
#endif
	//HEADER_GC_UNUSED = 235,
	//HEADER_GC_UNUSED = 236,
	//HEADER_GC_UNUSED = 237,

	//HEADER_GC_UNUSED = 239,
#if defined(__LOOT_FILTER_SYSTEM__)
	HEADER_GC_LOOT_FILTER = 240,
#endif
	//HEADER_GC_UNUSED = 241,
	//HEADER_GC_UNUSED = 242,
	//HEADER_GC_UNUSED = 243,
	//HEADER_GC_UNUSED = 244,
	//HEADER_GC_UNUSED = 245,
	//HEADER_GC_UNUSED = 246,
	//HEADER_GC_UNUSED = 247,
#if defined(__TREASURE_HUNT__)
	HEADER_GC_TREASURE_HUNT = 247,
#endif
	//HEADER_GC_UNUSED = 248,
	//HEADER_GC_UNUSED = 249,
#if defined(__IMPROVED_PACKET_ENCRYPTION__)
	HEADER_GC_KEY_AGREEMENT_COMPLETED = 0xfa, // 250
	HEADER_GC_KEY_AGREEMENT = 0xfb, // 251
#endif
	HEADER_GC_TIME_SYNC = 0xfc, // 252
	HEADER_GC_PHASE = 0xfd, // 253
	HEADER_GC_BINDUDP = 0xfe, // 254
	HEADER_GC_HANDSHAKE = 0xff, // 255
};

enum GG_HEADERS
{
	HEADER_GG_LOGIN = 1,
	HEADER_GG_LOGOUT = 2,
	HEADER_GG_RELAY = 3,
	HEADER_GG_NOTICE = 4,
	HEADER_GG_SHUTDOWN = 5,
	HEADER_GG_GUILD = 6,
	HEADER_GG_DISCONNECT = 7,
	HEADER_GG_SHOUT = 8,
	HEADER_GG_SETUP = 9,
	HEADER_GG_MESSENGER_ADD = 10,
	HEADER_GG_MESSENGER_REMOVE = 11,
	HEADER_GG_FIND_POSITION = 12,
	HEADER_GG_WARP_CHARACTER = 13,
	//HEADER_GG_UNUSED = 14,
	HEADER_GG_GUILD_WAR_ZONE_MAP_INDEX = 15,
	HEADER_GG_TRANSFER = 16,
	HEADER_GG_XMAS_WARP_SANTA = 17,
	HEADER_GG_XMAS_WARP_SANTA_REPLY = 18,
	HEADER_GG_RELOAD_CRC_LIST = 19,
	HEADER_GG_LOGIN_PING = 20,
	HEADER_GG_CHECK_CLIENT_VERSION = 21,
	HEADER_GG_BLOCK_CHAT = 22,
	HEADER_GG_BIG_NOTICE = 23,
	HEADER_GG_BLOCK_EXCEPTION = 24,
	HEADER_GG_SIEGE = 25,
	HEADER_GG_MONARCH_NOTICE = 26,
	HEADER_GG_MONARCH_TRANSFER = 27,
	HEADER_GG_PCBANG_UPDATE = 28,
	HEADER_GG_CHECK_AWAKENESS = 29,
#if defined(__MESSENGER_BLOCK_SYSTEM__)
	HEADER_GG_MESSENGER_BLOCK_ADD = 30,
	HEADER_GG_MESSENGER_BLOCK_REMOVE = 31,
#endif
	HEADER_GG_LOCALE_NOTICE = 32,
#if defined(__PREMIUM_PRIVATE_SHOP__)
	HEADER_GG_PRIVATE_SHOP_ITEM_SEARCH_RESULT = 33,
	HEADER_GG_PRIVATE_SHOP_ITEM_SEARCH = 34,
	HEADER_GG_PRIVATE_SHOP_ITEM_SEARCH_UPDATE = 35,
#endif
#ifdef ENABLE_SWITCHBOT
	HEADER_GG_SWITCHBOT = 36,
#endif
#ifdef __EVENT_MANAGER__
	HEADER_GG_EVENT_RELOAD = 37,
	HEADER_GG_EVENT = 38,
#endif
#if defined(__TREASURE_HUNT__)
	HEADER_GG_TREASURE_HUNT = 39,
#endif
};

#pragma pack(1)
typedef struct SPacketGGSetup
{
	BYTE bHeader;
	WORD wPort;
	BYTE bChannel;
} TPacketGGSetup;

typedef struct SPacketGGLogin
{
	BYTE bHeader;
	char szName[CHARACTER_NAME_MAX_LEN + 1];
	DWORD dwPID;
	BYTE bEmpire;
	long lMapIndex;
	BYTE bChannel;
	BYTE bLanguage;
} TPacketGGLogin;

typedef struct SPacketGGLogout
{
	BYTE bHeader;
	char szName[CHARACTER_NAME_MAX_LEN + 1];
} TPacketGGLogout;

typedef struct SPacketGGRelay
{
	BYTE bHeader;
	char szName[CHARACTER_NAME_MAX_LEN + 1];
	long lSize;
} TPacketGGRelay;

typedef struct SPacketGGNotice
{
	BYTE bHeader;
	long lSize;
	char szArg[CHAT_MAX_LEN + 1];
} TPacketGGNotice;

typedef struct SPacketGGBigNotice
{
	BYTE bHeader;
	long lSize;
} TPacketGGBigNotice;

typedef struct SPacketGGMonarchNotice
{
	BYTE bHeader;
	BYTE bEmpire;
	long lSize;
} TPacketGGMonarchNotice;

// FORKED_ROAD
typedef struct SPacketGGForkedMapInfo
{
	BYTE bHeader;
	BYTE bPass;
	BYTE bSungzi;
} TPacketGGForkedMapInfo;
// END_FORKED_ROAD

typedef struct SPacketGGShutdown
{
	BYTE bHeader;
} TPacketGGShutdown;

typedef struct SPacketGGGuild
{
	BYTE bHeader;
	BYTE bSubHeader;
	DWORD dwGuild;
} TPacketGGGuild;

enum
{
	GUILD_SUBHEADER_GG_CHAT,
	GUILD_SUBHEADER_GG_SET_MEMBER_COUNT_BONUS,
};

typedef struct SPacketGGGuildChat
{
	BYTE bHeader;
	BYTE bSubHeader;
	DWORD dwGuild;
	char szText[CHAT_MAX_LEN + 1];
} TPacketGGGuildChat;

typedef struct SPacketGGParty
{
	BYTE header;
	BYTE subheader;
	DWORD pid;
	DWORD leaderpid;
} TPacketGGParty;

enum
{
	PARTY_SUBHEADER_GG_CREATE,
	PARTY_SUBHEADER_GG_DESTROY,
	PARTY_SUBHEADER_GG_JOIN,
	PARTY_SUBHEADER_GG_QUIT,
};

typedef struct SPacketGGDisconnect
{
	BYTE bHeader;
	char szLogin[LOGIN_MAX_LEN + 1];
} TPacketGGDisconnect;

typedef struct SPacketGGShout
{
	BYTE bHeader;
	BYTE bEmpire;
	char szText[CHAT_MAX_LEN + 1];
#if defined(__MESSENGER_BLOCK_SYSTEM__)
	char szName[CHARACTER_NAME_MAX_LEN + 1];
#endif
} TPacketGGShout;

typedef struct SPacketGGXmasWarpSanta
{
	BYTE bHeader;
	BYTE bChannel;
	long lMapIndex;
} TPacketGGXmasWarpSanta;

typedef struct SPacketGGXmasWarpSantaReply
{
	BYTE bHeader;
	BYTE bChannel;
} TPacketGGXmasWarpSantaReply;

typedef struct SPacketGGMessenger
{
	BYTE bHeader;
	char szAccount[CHARACTER_NAME_MAX_LEN + 1];
	char szCompanion[CHARACTER_NAME_MAX_LEN + 1];
} TPacketGGMessenger;

typedef struct SPacketGGFindPosition
{
	BYTE header;
	DWORD dwFromPID;
	DWORD dwTargetPID;
} TPacketGGFindPosition;

typedef struct SPacketGGWarpCharacter
{
	BYTE header;
	DWORD pid;
	long x;
	long y;
} TPacketGGWarpCharacter;

//HEADER_GG_GUILD_WAR_ZONE_MAP_INDEX = 15,

typedef struct SPacketGGGuildWarMapIndex
{
	BYTE bHeader;
	DWORD dwGuildID1;
	DWORD dwGuildID2;
	long lMapIndex;
} TPacketGGGuildWarMapIndex;

typedef struct SPacketGGTransfer
{
	BYTE bHeader;
	char szName[CHARACTER_NAME_MAX_LEN + 1];
	long lX, lY;
} TPacketGGTransfer;

typedef struct SPacketGGLoginPing
{
	BYTE bHeader;
	char szLogin[LOGIN_MAX_LEN + 1];
} TPacketGGLoginPing;

typedef struct SPacketGGBlockChat
{
	BYTE bHeader;
	char szName[CHARACTER_NAME_MAX_LEN + 1];
	long lBlockDuration;
} TPacketGGBlockChat;

typedef struct command_text
{
	BYTE bHeader;
} TPacketCGText;

typedef struct command_phase
{
	BYTE bHeader;
} TPacketCGPhase;

typedef struct command_handshake
{
	BYTE bHeader;
	DWORD dwHandshake;
	DWORD dwTime;
	long lDelta;
} TPacketCGHandshake;

typedef struct command_login
{
	BYTE header;
	char login[LOGIN_MAX_LEN + 1];
	char passwd[PASSWD_MAX_LEN + 1];
} TPacketCGLogin;

typedef struct command_login2
{
	BYTE header;
	char login[LOGIN_MAX_LEN + 1];
	DWORD dwLoginKey;
	DWORD adwClientKey[4];
} TPacketCGLogin2;

typedef struct command_login3
{
	BYTE header;
	char login[LOGIN_MAX_LEN + 1];
	char passwd[PASSWD_MAX_LEN + 1];
	DWORD adwClientKey[4];
	char hwid[HWID_MAX_NUM + 1];
	BYTE bLanguage;
} TPacketCGLogin3;

typedef struct packet_login_key
{
	BYTE bHeader;
	DWORD dwLoginKey;
} TPacketGCLoginKey;

typedef struct command_player_select
{
	BYTE header;
	BYTE index;
} TPacketCGPlayerSelect;

typedef struct command_player_delete
{
	BYTE header;
	BYTE index;
	char private_code[8];
} TPacketCGPlayerDelete;

typedef struct command_player_create
{
	BYTE header;
	BYTE index;
	char name[CHARACTER_NAME_MAX_LEN + 1];
	WORD job;
	BYTE shape;
	BYTE Con;
	BYTE Int;
	BYTE Str;
	BYTE Dex;
} TPacketCGPlayerCreate;

typedef struct command_player_create_success
{
	BYTE header;
	BYTE bAccountCharacterIndex;
	TSimplePlayer player;
} TPacketGCPlayerCreateSuccess;

typedef struct command_attack
{
	BYTE bHeader;
	BYTE bType;
	DWORD dwVID;
	BYTE bCRCMagicCubeProcPiece;
	BYTE bCRCMagicCubeFilePiece;
} TPacketCGAttack;

enum EMoveFuncType
{
	FUNC_WAIT,
	FUNC_MOVE,
	FUNC_ATTACK,
	FUNC_COMBO,
	FUNC_MOB_SKILL,
	_FUNC_SKILL,
	FUNC_MAX_NUM,
	FUNC_SKILL = 0x80,
};

typedef struct command_move
{
	BYTE bHeader;
	BYTE bFunc;
	BYTE bArg;
	BYTE bRot;
	long lX;
	long lY;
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

typedef struct command_chat
{
	BYTE header;
	WORD size;
	BYTE type;
} TPacketCGChat;

typedef struct command_whisper
{
	BYTE bHeader;
	WORD wSize;
	char szNameTo[CHARACTER_NAME_MAX_LEN + 1];
} TPacketCGWhisper;

typedef struct command_entergame
{
	BYTE header;
} TPacketCGEnterGame;

typedef struct command_item_use
{
	BYTE header;
	TItemPos Cell;
} TPacketCGItemUse;

typedef struct command_item_use_to_item
{
	BYTE header;
	TItemPos Cell;
	TItemPos TargetCell;
} TPacketCGItemUseToItem;

typedef struct command_item_drop
{
	BYTE header;
	TItemPos Cell;
	DWORD gold;
#if defined(__CHEQUE_SYSTEM__)
	DWORD cheque;
#endif
} TPacketCGItemDrop;

typedef struct command_item_drop2
{
	BYTE header;
	TItemPos Cell;
	DWORD gold;
#if defined(__CHEQUE_SYSTEM__)
	DWORD cheque;
#endif
	WORD count;
} TPacketCGItemDrop2;

#if defined(__NEW_DROP_DIALOG__)
typedef struct command_item_destroy
{
	BYTE header;
	TItemPos Cell;
} TPacketCGItemDestroy;
#endif

typedef struct command_item_move
{
	BYTE header;
	TItemPos Cell;
	TItemPos CellTo;
	WORD count;
} TPacketCGItemMove;

#if defined(__EXTEND_INVEN_SYSTEM__)
typedef struct inventory_unlock
{
	BYTE header;
} TPacketCGInventory;
#endif

typedef struct command_item_pickup
{
	BYTE header;
	DWORD vid;
} TPacketCGItemPickup;

typedef struct command_quickslot_add
{
	BYTE header;
	BYTE pos;
	TQuickslot slot;
} TPacketCGQuickslotAdd;

typedef struct command_quickslot_del
{
	BYTE header;
	BYTE pos;
} TPacketCGQuickslotDel;

typedef struct command_quickslot_swap
{
	BYTE header;
	BYTE pos;
	BYTE change_pos;
} TPacketCGQuickslotSwap;

#if defined(__LOOT_FILTER_SYSTEM__)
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

enum
{
	SHOP_SUBHEADER_CG_END,
	SHOP_SUBHEADER_CG_BUY,
	SHOP_SUBHEADER_CG_SELL,
	SHOP_SUBHEADER_CG_SELL2,
};

typedef struct command_shop_buy
{
	WORD count;
} TPacketCGShopBuy;

typedef struct command_shop_sell
{
	WORD wPos;
	WORD wCount;
	BYTE bType;
} TPacketCGShopSell;

typedef struct command_shop
{
	BYTE header;
	WORD subheader;
} TPacketCGShop;

typedef struct command_on_click
{
	BYTE header;
	DWORD vid;
} TPacketCGOnClick;

enum
{
	EXCHANGE_SUBHEADER_CG_START, /* arg1 == vid of target character */
	EXCHANGE_SUBHEADER_CG_ITEM_ADD, /* arg1 == position of item */
	EXCHANGE_SUBHEADER_CG_ITEM_DEL, /* arg1 == position of item */
	EXCHANGE_SUBHEADER_CG_ELK_ADD, /* arg1 == amount of gold */
#if defined(__CHEQUE_SYSTEM__)
	EXCHANGE_SUBHEADER_CG_CHEQUE_ADD, /* arg1 == amount of cheque */
#endif
	EXCHANGE_SUBHEADER_CG_ACCEPT, /* arg1 == not used */
	EXCHANGE_SUBHEADER_CG_CANCEL, /* arg1 == not used */
};

typedef struct command_exchange
{
	BYTE header;
	BYTE sub_header;
	DWORD arg1;
	BYTE arg2;
	TItemPos Pos;
#if defined(__SAFEBOX_IMPROVING__)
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
	//char file[32 + 1];
	//BYTE answer[16 + 1];
} TPacketCGScriptAnswer;

typedef struct command_script_button
{
	BYTE header;
	unsigned int idx;
} TPacketCGScriptButton;

typedef struct command_quest_input_string
{
	BYTE header;
	char msg[64 + 1];
} TPacketCGQuestInputString;

typedef struct command_quest_confirm
{
	BYTE header;
	BYTE answer;
	DWORD requestPID;
} TPacketCGQuestConfirm;

typedef struct packet_quest_confirm
{
	BYTE header;
	char msg[64 + 1];
	long timeout;
	DWORD requestPID;
} TPacketGCQuestConfirm;

typedef struct packet_handshake
{
	BYTE bHeader;
	DWORD dwHandshake;
	DWORD dwTime;
	long lDelta;
} TPacketGCHandshake;

enum EPhase
{
	PHASE_CLOSE,
	PHASE_HANDSHAKE,
	PHASE_LOGIN,
	PHASE_SELECT,
	PHASE_LOADING,
	PHASE_GAME,
	PHASE_DEAD,

	PHASE_CLIENT_CONNECTING,
	PHASE_DBCLIENT,
	PHASE_P2P,
	PHASE_AUTH,
};

typedef struct packet_phase
{
	BYTE header;
	BYTE phase;
} TPacketGCPhase;

typedef struct packet_bindudp
{
	BYTE header;
	DWORD addr;
	WORD port;
} TPacketGCBindUDP;

enum
{
	LOGIN_FAILURE_ALREADY = 1,
	LOGIN_FAILURE_ID_NOT_EXIST = 2,
	LOGIN_FAILURE_WRONG_PASS = 3,
	LOGIN_FAILURE_FALSE = 4,
	LOGIN_FAILURE_NOT_TESTOR = 5,
	LOGIN_FAILURE_NOT_TEST_TIME = 6,
	LOGIN_FAILURE_FULL = 7
};

typedef struct packet_login_success
{
	BYTE bHeader;
	TSimplePlayer players[PLAYER_PER_ACCOUNT];
	DWORD guild_id[PLAYER_PER_ACCOUNT];
	char guild_name[PLAYER_PER_ACCOUNT][GUILD_NAME_MAX_LEN + 1];

	DWORD handle;
	DWORD random_key;
} TPacketGCLoginSuccess;

typedef struct packet_auth_success
{
	BYTE bHeader;
	DWORD dwLoginKey;
	BYTE bResult;
	BOOL bState;
} TPacketGCAuthSuccess;

typedef struct packet_login_failure
{
	BYTE header;
	char szStatus[ACCOUNT_STATUS_MAX_LEN + 1];
} TPacketGCLoginFailure;

typedef struct packet_create_failure
{
	BYTE header;
	BYTE bType;
} TPacketGCCreateFailure;

enum
{
	ADD_CHARACTER_STATE_DEAD = (1 << 0),
	ADD_CHARACTER_STATE_SPAWN = (1 << 1),
	ADD_CHARACTER_STATE_GUNGON = (1 << 2),
	ADD_CHARACTER_STATE_KILLER = (1 << 3),
	ADD_CHARACTER_STATE_PARTY = (1 << 4),
};

enum ECharacterEquipmentPart
{
	CHR_EQUIPPART_ARMOR,
	CHR_EQUIPPART_WEAPON,
	CHR_EQUIPPART_HEAD,
	CHR_EQUIPPART_HAIR,
#if defined(__ACCE_COSTUME_SYSTEM__)
	CHR_EQUIPPART_ACCE,
#endif
#if defined(__AURA_COSTUME_SYSTEM__)
	CHR_EQUIPPART_AURA,
#endif

	CHR_EQUIPPART_NUM,
};

typedef struct packet_add_char
{
	BYTE header;
	DWORD dwVID;

#if defined(__WJ_SHOW_MOB_INFO__)
	DWORD dwLevel;
	DWORD dwAIFlag;
#endif

	float angle;
	long x;
	long y;
	long z;

	BYTE bType;
	WORD wRaceNum;
	BYTE bMovingSpeed;
	BYTE bAttackSpeed;

	BYTE bStateFlag;
	DWORD dwAffectFlag[2];
} TPacketGCCharacterAdd;

typedef struct packet_char_additional_info
{
	BYTE header;
	DWORD dwVID;
	char name[CHARACTER_NAME_MAX_LEN + 1];
	WORD awPart[CHR_EQUIPPART_NUM];
	BYTE bEmpire;
	DWORD dwGuildID;
	DWORD dwLevel;
#if defined(__CONQUEROR_LEVEL__)
	DWORD dwConquerorLevel;
#endif
	short sAlignment;
	BYTE bPKMode;
	DWORD dwMountVnum;
#if defined(__QUIVER_SYSTEM__)
	DWORD dwArrow;
#endif
#if defined(__GUILD_LEADER_GRADE_NAME__)
	BYTE bGuildLeaderGrade;
#endif
#if defined(__GENDER_ALIGNMENT__)
	BYTE bJob;
#endif
	BYTE bLanguage;
#if defined(__REFINE_ELEMENT_SYSTEM__)
	BYTE bRefineElementType;
#endif
} TPacketGCCharacterAdditionalInfo;

/*
typedef struct packet_update_char_old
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
	BYTE bPKMode;
	DWORD dwMountVnum;
} TPacketGCCharacterUpdateOld;
*/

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
#if defined(__CONQUEROR_LEVEL__)
	DWORD dwConquerorLevel;
#endif
	BYTE bPKMode;
	DWORD dwMountVnum;
#if defined(__QUIVER_SYSTEM__)
	DWORD dwArrow;
#endif
#if defined(__GUILD_LEADER_GRADE_NAME__)
	BYTE bGuildLeaderGrade;
#endif
	//WORD wRaceNum;
	BYTE bLanguage;
#if defined(__REFINE_ELEMENT_SYSTEM__)
	BYTE bRefineElementType;
#endif
#if defined(__LEFT_SEAT__)
	bool bLeftSeat;
#endif
} TPacketGCCharacterUpdate;

typedef struct packet_del_char
{
	BYTE header;
	DWORD id;
} TPacketGCCharacterDelete;

#if defined(__LUCKY_BOX__)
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

typedef struct packet_chat
{
	BYTE header;
	WORD size;
	BYTE type;
	DWORD id;
	BYTE bEmpire;
} TPacketGCChat;

typedef struct packet_whisper
{
	BYTE bHeader;
	WORD wSize;
	BYTE bType;
	char szNameFrom[CHARACTER_NAME_MAX_LEN + 1];
} TPacketGCWhisper;

typedef struct packet_main_character
{
	BYTE header;
	DWORD dwVID;
	WORD wRaceNum;
	char szName[CHARACTER_NAME_MAX_LEN + 1];
	long lx, ly, lz;
	BYTE empire;
	BYTE skill_group;
} TPacketGCMainCharacter;

// SUPPORT_BGM
typedef struct packet_main_character3_bgm
{
	enum
	{
		MUSIC_NAME_LEN = 24,
	};

	BYTE header;
	DWORD dwVID;
	WORD wRaceNum;
	char szChrName[CHARACTER_NAME_MAX_LEN + 1];
	char szBGMName[MUSIC_NAME_LEN + 1];
	long lx, ly, lz;
	BYTE empire;
	BYTE skill_group;
} TPacketGCMainCharacter3_BGM;

typedef struct packet_main_character4_bgm_vol
{
	enum
	{
		MUSIC_NAME_LEN = 24,
	};

	BYTE header;
	DWORD dwVID;
	WORD wRaceNum;
	char szChrName[CHARACTER_NAME_MAX_LEN + 1];
	char szBGMName[MUSIC_NAME_LEN + 1];
	float fBGMVol;
	long lx, ly, lz;
	BYTE empire;
	BYTE skill_group;
} TPacketGCMainCharacter4_BGM_VOL;
// END_OF_SUPPORT_BGM

typedef struct packet_points
{
	BYTE header;
	long long points[POINT_MAX_NUM];
} TPacketGCPoints;

typedef struct packet_skill_level
{
	BYTE bHeader;
	TPlayerSkill skills[SKILL_MAX_NUM];
} TPacketGCSkillLevel;

typedef struct packet_point_change
{
	int header;
	DWORD dwVID;
	WORD type;
	long long amount;
	long long value;
} TPacketGCPointChange;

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

typedef struct packet_item_set_empty
{
	BYTE header;
	TItemPos Cell;
	DWORD vnum;
	WORD count;
	long alSockets[ITEM_SOCKET_MAX_NUM];
#if defined(__ITEM_VALUE10__)
	long alMinMaxValue[ITEM_MIN_MAX_VALUE_MAX_NUM];
#endif
#if defined(__ITEM_APPLY_RANDOM__)
	TPlayerItemAttribute aApplyRandom[ITEM_APPLY_MAX_NUM];
#endif
	TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_MAX_NUM];
#if defined(__CHANGE_LOOK_SYSTEM__)
	DWORD dwTransmutationVnum;
#endif
#if defined(__REFINE_ELEMENT_SYSTEM__)
	DWORD dwRefineElement;
#endif
#if defined(__SET_ITEM__)
	uint8_t set_value;
#endif
} TPacketGCItemSetEmpty;

typedef struct packet_item_set
{
	BYTE header;
	TItemPos Cell;
	DWORD vnum;
	WORD count;
#if defined(__SOUL_BIND_SYSTEM__)
	long soulbind;
#endif
	DWORD flags;
	DWORD anti_flags;
	bool highlight;
	long alSockets[ITEM_SOCKET_MAX_NUM];
#if defined(__ITEM_VALUE10__)
	long alMinMaxValue[ITEM_MIN_MAX_VALUE_MAX_NUM];
#endif
#if defined(__ITEM_APPLY_RANDOM__)
	TPlayerItemAttribute aApplyRandom[ITEM_APPLY_MAX_NUM];
#endif
	TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_MAX_NUM];
#if defined(__CHANGE_LOOK_SYSTEM__)
	DWORD dwTransmutationVnum;
#endif
#if defined(__REFINE_ELEMENT_SYSTEM__)
	DWORD dwRefineElement;
#endif
#if defined(__SET_ITEM__)
	uint8_t set_value;
#endif
} TPacketGCItemSet;

typedef struct packet_item_del
{
	BYTE header;
#if defined(__EXTEND_SAFEBOX__)
	DWORD pos;
#else
	BYTE pos;
#endif
} TPacketGCItemDel;

struct packet_item_use
{
	BYTE header;
	TItemPos Cell;
	DWORD ch_vid;
	DWORD victim_vid;
	DWORD vnum;
};

struct packet_item_move
{
	BYTE header;
	TItemPos Cell;
	TItemPos CellTo;
};

typedef struct packet_item_update
{
	BYTE header;
	TItemPos Cell;
	WORD count;
#if defined(__SOUL_BIND_SYSTEM__)
	long soulbind;
#endif
	long alSockets[ITEM_SOCKET_MAX_NUM];
#if defined(__ITEM_VALUE10__)
	long alMinMaxValue[ITEM_MIN_MAX_VALUE_MAX_NUM];
#endif
#if defined(__ITEM_APPLY_RANDOM__)
	TPlayerItemAttribute aApplyRandom[ITEM_APPLY_MAX_NUM];
#endif
	TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_MAX_NUM];
#if defined(__CHANGE_LOOK_SYSTEM__)
	DWORD dwTransmutationVnum;
#endif
#if defined(__REFINE_ELEMENT_SYSTEM__)
	DWORD dwRefineElement;
#endif
#if defined(__SET_ITEM__)
	uint8_t set_value;
#endif
} TPacketGCItemUpdate;

typedef struct packet_item_ground_add
{
#if defined(__ITEM_DROP_RENEWAL__)
	packet_item_ground_add()
	{
		memset(&alSockets, 0, sizeof(alSockets));
		memset(&aAttrs, 0, sizeof(aAttrs));
	}
#endif

	BYTE bHeader;
	long x, y, z;
	DWORD dwVID;
	DWORD dwVnum;
#if defined(__ITEM_DROP_RENEWAL__)
	long alSockets[ITEM_SOCKET_MAX_NUM]; // 3
	TPlayerItemAttribute aAttrs[ITEM_ATTRIBUTE_MAX_NUM]; // 7
#endif
} TPacketGCItemGroundAdd;

typedef struct packet_item_ownership
{
	BYTE bHeader;
	DWORD dwVID;
	char szName[CHARACTER_NAME_MAX_LEN + 1];
} TPacketGCItemOwnership;

#if defined(__DROP_DESTROY_TIME__)
typedef struct packet_item_destroy_time
{
	BYTE bHeader;
	DWORD dwVID;
	time_t tDestroyTime;
} TPacketGCItemDestroyTime;
#endif

typedef struct packet_item_ground_del
{
	BYTE bHeader;
	DWORD dwVID;
} TPacketGCItemGroundDel;

struct packet_quickslot_add
{
	BYTE header;
	BYTE pos;
	TQuickslot slot;
};

struct packet_quickslot_del
{
	BYTE header;
	BYTE pos;
};

struct packet_quickslot_swap
{
	BYTE header;
	BYTE pos;
	BYTE pos_to;
};

struct packet_motion
{
	BYTE header;
	DWORD vid;
	DWORD victim_vid;
	WORD motion;
};

enum EPacketShopSubHeaders
{
	SHOP_SUBHEADER_GC_START,
	SHOP_SUBHEADER_GC_END,
	SHOP_SUBHEADER_GC_UPDATE_ITEM,
	SHOP_SUBHEADER_GC_UPDATE_PRICE,
	SHOP_SUBHEADER_GC_OK,
	SHOP_SUBHEADER_GC_NOT_ENOUGH_MONEY,
#if defined(__CHEQUE_SYSTEM__)
	SHOP_SUBHEADER_GC_NOT_ENOUGH_CHEQUE,
#endif
	SHOP_SUBHEADER_GC_SOLDOUT,
	SHOP_SUBHEADER_GC_INVENTORY_FULL,
	SHOP_SUBHEADER_GC_INVALID_POS,
	SHOP_SUBHEADER_GC_SOLD_OUT,
	SHOP_SUBHEADER_GC_START_EX,
	SHOP_SUBHEADER_GC_NOT_ENOUGH_MONEY_EX,
#if defined(__CHEQUE_SYSTEM__)
	SHOP_SUBHEADER_GC_NOT_ENOUGH_CHEQUE_EX,
#endif
};

struct packet_shop_item
{
	DWORD vnum;
	DWORD price;
#if defined(__CHEQUE_SYSTEM__)
	DWORD price_cheque;
#endif
	WORD count;
	BYTE display_pos;
	long alSockets[ITEM_SOCKET_MAX_NUM];
#if defined(__ITEM_VALUE10__)
	long alMinMaxValue[ITEM_MIN_MAX_VALUE_MAX_NUM];
#endif
#if defined(__ITEM_APPLY_RANDOM__)
	TPlayerItemAttribute aApplyRandom[ITEM_APPLY_MAX_NUM];
#endif
	TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_MAX_NUM];
#if defined(__CHANGE_LOOK_SYSTEM__)
	DWORD dwTransmutationVnum;
#endif
#if defined(__REFINE_ELEMENT_SYSTEM__)
	DWORD dwRefineElement;
#endif
#if defined(__SET_ITEM__)
	uint8_t set_value;
#endif
};

typedef struct packet_shop_start
{
	DWORD owner_vid;
	struct packet_shop_item	items[SHOP_HOST_ITEM_MAX_NUM];
#if defined(__MYSHOP_DECO__)
	BYTE shop_tab_count;
#endif
} TPacketGCShopStart;

typedef struct packet_shop_start_ex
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
	int iPrice;
#if defined(__CHEQUE_SYSTEM__)
	int iPriceCheque;
#endif
} TPacketGCShopUpdatePrice;

typedef struct packet_shop
{
	BYTE header;
	WORD size;
	BYTE subheader;
} TPacketGCShop;

typedef struct packet_exchange
{
	BYTE header;
	BYTE sub_header;
	BYTE is_me;
	DWORD arg1; // vnum
	TItemPos arg2; // cell
	DWORD arg3; // count
	TItemPos arg4;
	long alSockets[ITEM_SOCKET_MAX_NUM];
#if defined(__ITEM_VALUE10__)
	long alMinMaxValue[ITEM_MIN_MAX_VALUE_MAX_NUM];
#endif
#if defined(__ITEM_APPLY_RANDOM__)
	TPlayerItemAttribute aApplyRandom[ITEM_APPLY_MAX_NUM];
#endif
	TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_MAX_NUM];
#if defined(__GROWTH_PET_SYSTEM__)
	TGrowthPetInfo aPetInfo{0};
#endif
#if defined(__CHANGE_LOOK_SYSTEM__)
	DWORD dwTransmutationVnum;
#endif
#if defined(__REFINE_ELEMENT_SYSTEM__)
	DWORD dwRefineElement;
#endif
#if defined(__SET_ITEM__)
	uint8_t set_value;
#endif
} TPacketGCExchange;

enum EPacketTradeSubHeaders
{
	EXCHANGE_SUBHEADER_GC_START, /* arg1 == vid */
	EXCHANGE_SUBHEADER_GC_ITEM_ADD, /* arg1 == vnum arg2 == pos arg3 == count */
	EXCHANGE_SUBHEADER_GC_ITEM_DEL,
	EXCHANGE_SUBHEADER_GC_GOLD_ADD, /* arg1 == gold */
#if defined(__CHEQUE_SYSTEM__)
	EXCHANGE_SUBHEADER_GC_CHEQUE_ADD, /* arg1 == cheque */
#endif
	EXCHANGE_SUBHEADER_GC_ACCEPT, /* arg1 == accept */
	EXCHANGE_SUBHEADER_GC_END, /* arg1 == not used */
	EXCHANGE_SUBHEADER_GC_ALREADY, /* arg1 == not used */
	EXCHANGE_SUBHEADER_GC_LESS_GOLD, /* arg1 == not used */
#if defined(__CHEQUE_SYSTEM__)
	EXCHANGE_SUBHEADER_GC_LESS_CHEQUE, /* arg1 == not used */
#endif
};

struct packet_position
{
	BYTE header;
	DWORD vid;
	BYTE position;
};

typedef struct packet_ping
{
	BYTE header;
} TPacketGCPing;

struct packet_script
{
	BYTE header;
	WORD size;
	BYTE skin;
	WORD src_size;
};

typedef struct packet_change_speed
{
	BYTE header;
	DWORD vid;
	WORD moving_speed;
} TPacketGCChangeSpeed;

struct packet_mount
{
	BYTE header;
	DWORD vid;
	DWORD mount_vid;
	BYTE pos;
	DWORD x, y;
};

typedef struct packet_move
{
	BYTE bHeader;
	BYTE bFunc;
	BYTE bArg;
	BYTE bRot;
	DWORD dwVID;
	long lX;
	long lY;
	DWORD dwTime;
	DWORD dwDuration;
} TPacketGCMove;

typedef struct packet_ownership
{
	BYTE bHeader;
	DWORD dwOwnerVID;
	DWORD dwVictimVID;
} TPacketGCOwnership;

typedef struct packet_sync_position_element
{
	DWORD dwVID;
	long lX;
	long lY;
} TPacketGCSyncPositionElement;

typedef struct packet_sync_position
{
	BYTE bHeader;
	WORD wSize; // (wSize - sizeof(TPacketGCSyncPosition)) / sizeof(TPacketGCSyncPositionElement) 
} TPacketGCSyncPosition;

typedef struct packet_fly
{
	BYTE bHeader;
	BYTE bType;
	DWORD dwStartVID;
	DWORD dwEndVID;
} TPacketGCCreateFly;

typedef struct command_fly_targeting
{
	BYTE bHeader;
	DWORD dwTargetVID;
	long x, y;
} TPacketCGFlyTargeting;

typedef struct packet_fly_targeting
{
	BYTE bHeader;
	DWORD dwShooterVID;
	DWORD dwTargetVID;
	long x, y;
} TPacketGCFlyTargeting;

typedef struct packet_shoot
{
	BYTE bHeader;
	BYTE bType;
} TPacketCGShoot;

typedef struct packet_duel_start
{
	BYTE header;
	WORD wSize; // DWORD = (wSize - sizeof(TPacketGCPVPList)) / 4
} TPacketGCDuelStart;

enum EPVPModes
{
	PVP_MODE_NONE,
	PVP_MODE_AGREE,
	PVP_MODE_FIGHT,
	PVP_MODE_REVENGE
};

typedef struct packet_pvp
{
	BYTE bHeader;
	DWORD dwVIDSrc;
	DWORD dwVIDDst;
	BYTE bMode;
} TPacketGCPVP;

typedef struct command_use_skill
{
	BYTE bHeader;
	DWORD dwVnum;
	DWORD dwVID;
} TPacketCGUseSkill;

typedef struct command_target
{
	BYTE header;
	DWORD dwVID;
} TPacketCGTarget;

typedef struct packet_target
{
	BYTE header;
	DWORD dwVID;
	BYTE bHPPercent;
#if defined(__VIEW_TARGET_HP__)
	int64_t iMinHP;
	int64_t iMaxHP;
#endif
#if defined(__ELEMENT_SYSTEM__)
	BYTE bElement[MOB_ELEMENT_MAX_NUM];
#endif
#if defined(__SHIP_DEFENSE__)
	bool bAlliance;
	int64_t iAllianceMinHP, iAllianceMaxHP;
#endif
} TPacketGCTarget;

#if defined(__SEND_TARGET_INFO__)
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

typedef struct packet_warp
{
	BYTE bHeader;
	long lX;
	long lY;
	long lAddr;
	WORD wPort;
} TPacketGCWarp;

typedef struct command_warp
{
	BYTE bHeader;
} TPacketCGWarp;

struct packet_quest_info
{
	BYTE header;
	WORD size;
	WORD index;
	BYTE flag;
#if defined(__QUEST_RENEWAL__)
	BYTE type;
	bool is_confirmed;
#endif
};

enum
{
#if defined(__MESSENGER_GM__)
	MESSENGER_SUBHEADER_GC_GM_LIST,
	MESSENGER_SUBHEADER_GC_GM_LOGIN,
	MESSENGER_SUBHEADER_GC_GM_LOGOUT,
#endif
#if defined(__MESSENGER_BLOCK_SYSTEM__)
	MESSENGER_SUBHEADER_GC_BLOCK_LIST,
	MESSENGER_SUBHEADER_GC_BLOCK_LOGIN,
	MESSENGER_SUBHEADER_GC_BLOCK_LOGOUT,
	MESSENGER_SUBHEADER_GC_BLOCK_INVITE, //not used
#endif
	MESSENGER_SUBHEADER_GC_LIST,
	MESSENGER_SUBHEADER_GC_LOGIN,
	MESSENGER_SUBHEADER_GC_LOGOUT,
	MESSENGER_SUBHEADER_GC_INVITE,
#if defined(__MESSENGER_RENEWAL__)
	MESSENGER_SUBHEADER_GC_CONNECTION_STATE,
	MESSENGER_SUBHEADER_GC_MY_STATUS_MESSAGE,
	MESSENGER_SUBHEADER_GC_STATUS_MESSAGE,
	MESSENGER_SUBHEADER_GC_RENEWAL_DETAILS,
#endif
};

#if defined(__MESSENGER_RENEWAL__)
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

typedef struct packet_messenger_guild_list
{
	BYTE connected;
	BYTE length;
	//char login[LOGIN_MAX_LEN+1];
} TPacketGCMessengerGuildList;

typedef struct packet_messenger_guild_login
{
	BYTE length;
	//char login[LOGIN_MAX_LEN+1];
} TPacketGCMessengerGuildLogin;

typedef struct packet_messenger_guild_logout
{
	BYTE length;
	//char login[LOGIN_MAX_LEN+1];
} TPacketGCMessengerGuildLogout;

typedef struct packet_messenger_list_offline
{
	BYTE connected; // always 0
	BYTE length;
} TPacketGCMessengerListOffline;

typedef struct packet_messenger_list_online
{
	BYTE connected; // always 1
	BYTE length;
} TPacketGCMessengerListOnline;

#if defined(__MESSENGER_GM__)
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

#if defined(__MESSENGER_BLOCK_SYSTEM__)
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
#if defined(__MESSENGER_BLOCK_SYSTEM__)
	MESSENGER_SUBHEADER_CG_BLOCK_ADD_BY_VID,
	MESSENGER_SUBHEADER_CG_BLOCK_ADD_BY_NAME,
	MESSENGER_SUBHEADER_CG_BLOCK_REMOVE,
#endif
	MESSENGER_SUBHEADER_CG_ADD_BY_VID,
	MESSENGER_SUBHEADER_CG_ADD_BY_NAME,
	MESSENGER_SUBHEADER_CG_REMOVE,
	MESSENGER_SUBHEADER_CG_INVITE_ANSWER,
#if defined(__MESSENGER_RENEWAL__)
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

typedef struct command_messenger_add_by_vid
{
	DWORD vid;
} TPacketCGMessengerAddByVID;

typedef struct command_messenger_add_by_name
{
	BYTE length;
	//char login[LOGIN_MAX_LEN+1];
} TPacketCGMessengerAddByName;

typedef struct command_messenger_remove
{
	char login[LOGIN_MAX_LEN + 1];
	//DWORD account;
} TPacketCGMessengerRemove;

#if defined(__MESSENGER_BLOCK_SYSTEM__)
typedef struct command_messenger_add_block_by_vid
{
	DWORD vid;
} TPacketCGMessengerAddBlockByVID;

typedef struct command_messenger_add_block_by_name
{
	BYTE length;
} TPacketCGMessengerAddBlockByName;

typedef struct command_messenger_remove_block
{
	char login[LOGIN_MAX_LEN + 1];
} TPacketCGMessengerRemoveBlock;
#endif

typedef struct command_safebox_checkout
{
	BYTE bHeader;
#if defined(__EXTEND_SAFEBOX__)
	DWORD bSafePos;
#else
	BYTE bSafePos;
#endif
	TItemPos ItemPos;
#if defined(__SAFEBOX_IMPROVING__)
	bool SelectPosAuto;
#endif
} TPacketCGSafeboxCheckout;

typedef struct command_safebox_checkin
{
	BYTE bHeader;
#if defined(__EXTEND_SAFEBOX__)
	DWORD bSafePos;
#else
	BYTE bSafePos;
#endif
	TItemPos ItemPos;
#if defined(__SAFEBOX_IMPROVING__)
	bool SelectPosAuto;
#endif
} TPacketCGSafeboxCheckin;

///////////////////////////////////////////////////////////////////////////////////
// Party
typedef struct command_party_parameter
{
	BYTE bHeader;
	BYTE bDistributeMode;
} TPacketCGPartyParameter;

typedef struct paryt_parameter
{
	BYTE bHeader;
	BYTE bDistributeMode;
} TPacketGCPartyParameter;

#if defined(__WJ_SHOW_PARTY_ON_MINIMAP__)
struct TPartyPosition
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

typedef struct packet_party_add
{
	BYTE header;
	DWORD pid;
	char name[CHARACTER_NAME_MAX_LEN + 1];
#if defined(__WJ_SHOW_PARTY_ON_MINIMAP__)
	long mapIdx;
	BYTE channel;
#endif
} TPacketGCPartyAdd;

typedef struct command_party_invite
{
	BYTE header;
	DWORD vid;
} TPacketCGPartyInvite;

typedef struct packet_party_invite
{
	BYTE header;
	DWORD leader_vid;
} TPacketGCPartyInvite;

typedef struct command_party_invite_answer
{
	BYTE header;
	DWORD leader_vid;
	BYTE accept;
} TPacketCGPartyInviteAnswer;

typedef struct packet_party_update
{
	BYTE header;
	DWORD pid;
	BYTE role;
	BYTE percent_hp;
	short affects[7];
} TPacketGCPartyUpdate;

typedef struct packet_party_remove
{
	BYTE header;
	DWORD pid;
} TPacketGCPartyRemove;

typedef struct packet_party_link
{
	BYTE header;
	DWORD pid;
	DWORD vid;
#if defined(__WJ_SHOW_PARTY_ON_MINIMAP__)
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

typedef struct command_party_remove
{
	BYTE header;
	DWORD pid;
} TPacketCGPartyRemove;

typedef struct command_party_set_state
{
	BYTE header;
	DWORD pid;
	BYTE byRole;
	BYTE flag;
} TPacketCGPartySetState;

enum
{
	PARTY_SKILL_HEAL = 1,
	PARTY_SKILL_WARP = 2
};

typedef struct command_party_use_skill
{
	BYTE header;
	BYTE bySkillIndex;
	DWORD vid;
} TPacketCGPartyUseSkill;

typedef struct packet_safebox_size
{
	BYTE bHeader;
#if defined(__EXTEND_SAFEBOX__)
	DWORD bSize;
#else
	BYTE bSize;
#endif
} TPacketCGSafeboxSize;

typedef struct packet_safebox_wrong_password
{
	BYTE bHeader;
} TPacketCGSafeboxWrongPassword;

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
	SAFEBOX_MONEY_STATE_SAVE,
	SAFEBOX_MONEY_STATE_WITHDRAW,
};

typedef struct command_safebox_money
{
	BYTE bHeader;
	BYTE bState;
	long lMoney;
} TPacketCGSafeboxMoney;

typedef struct packet_safebox_money_change
{
	BYTE bHeader;
	long lMoney;
} TPacketGCSafeboxMoneyChange;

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
	GUILD_SUBHEADER_GC_WAR_SCORE,
	GUILD_SUBHEADER_GC_MONEY_CHANGE,
};

enum GUILD_SUBHEADER_CG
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

typedef struct packet_guild
{
	BYTE header;
	WORD size;
	BYTE subheader;
} TPacketGCGuild;

typedef struct packet_guild_name_t
{
	BYTE header;
	WORD size;
	BYTE subheader;
	DWORD guildID;
	char guildName[GUILD_NAME_MAX_LEN];
} TPacketGCGuildName;

typedef struct packet_guild_war
{
	DWORD dwGuildSelf;
	DWORD dwGuildOpp;
	BYTE bType;
	BYTE bWarState;
} TPacketGCGuildWar;

typedef struct command_guild
{
	BYTE header;
	BYTE subheader;
} TPacketCGGuild;

typedef struct command_guild_answer_make_guild
{
	BYTE header;
	char guild_name[GUILD_NAME_MAX_LEN + 1];
} TPacketCGAnswerMakeGuild;

typedef struct command_guild_use_skill
{
	DWORD dwVnum;
	DWORD dwPID;
} TPacketCGGuildUseSkill;

// Guild Mark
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
	DWORD guild_id;
} TPacketCGGuildSymbolUpload;

typedef struct command_symbol_crc
{
	BYTE header;
	DWORD guild_id;
	DWORD crc;
	DWORD size;
} TPacketCGSymbolCRC;

typedef struct packet_symbol_data
{
	BYTE header;
	WORD size;
	DWORD guild_id;
} TPacketGCGuildSymbolData;

// Fishing
typedef struct command_fishing
{
	BYTE header;
	BYTE dir;
#if defined(__FISHING_RENEWAL__)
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

enum
{
	FISHING_SUBHEADER_GC_START,
	FISHING_SUBHEADER_GC_STOP,
	FISHING_SUBHEADER_GC_REACT,
	FISHING_SUBHEADER_GC_SUCCESS,
	FISHING_SUBHEADER_GC_FAIL,
	FISHING_SUBHEADER_GC_FISH,
};

typedef struct command_give_item
{
	BYTE byHeader;
	DWORD dwTargetVID;
	TItemPos ItemPos;
	WORD wItemCount;
} TPacketCGGiveItem;

typedef struct SPacketCGHack
{
	BYTE bHeader;
	char szBuf[255 + 1];
} TPacketCGHack;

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

typedef struct packet_dungeon_dest_position
{
	long x;
	long y;
} TPacketGCDungeonDestPosition;

typedef struct SPacketGCShopSign
{
	BYTE bHeader;
	DWORD dwVID;
	char szSign[SHOP_SIGN_MAX_LEN + 1];
#if defined(__MYSHOP_DECO__)
	BYTE bType;
#endif
} TPacketGCShopSign;

typedef struct SPacketCGMyShop
{
	BYTE bHeader;
	char szSign[SHOP_SIGN_MAX_LEN + 1];
	WORD wCount;
} TPacketCGMyShop;

#if defined(__MYSHOP_DECO__)
typedef struct SPacketCGMyShopDeco
{
	BYTE bHeader;
	BYTE bType;
	DWORD dwPolyVnum;
} TPacketCGMyShopDeco;
#endif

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

typedef struct SPacketCGRefine
{
	BYTE header;
	BYTE pos;
	BYTE type;
} TPacketCGRefine;

typedef struct SPacketCGRequestRefineInfo
{
	BYTE header;
	BYTE pos;
} TPacketCGRequestRefineInfo;

typedef struct SPacketGCRefineInformaion
{
	BYTE header;
	BYTE type;
	BYTE pos;
	DWORD src_vnum;
	DWORD result_vnum;
	WORD material_count;
	int cost;
	int prob;
	TRefineMaterial materials[REFINE_MATERIAL_MAX_NUM];
#if defined(__ITEM_APPLY_RANDOM__)
	TPlayerItemAttribute aApplyRandom[ITEM_APPLY_MAX_NUM];
#endif
} TPacketGCRefineInformation;

struct TNPCPosition
{
	BYTE bType;
	char name[CHARACTER_NAME_MAX_LEN + 1];
	long x;
	long y;
};

typedef struct SPacketGCNPCPosition
{
	BYTE header;
	WORD size;
	WORD count;
	// array of TNPCPosition
} TPacketGCNPCPosition;

typedef struct SPacketGCSpecialEffect
{
	BYTE header;
	BYTE type;
	DWORD vid;
} TPacketGCSpecialEffect;

typedef struct SPacketCGChangeName
{
	BYTE header;
	BYTE index;
	char name[CHARACTER_NAME_MAX_LEN + 1];
} TPacketCGChangeName;

typedef struct SPacketGCChangeName
{
	BYTE header;
	DWORD pid;
	char name[CHARACTER_NAME_MAX_LEN + 1];
} TPacketGCChangeName;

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

typedef struct packet_channel
{
	BYTE header;
	BYTE channel;
} TPacketGCChannel;

typedef struct pakcet_view_equip
{
	BYTE header;
	DWORD vid;
	struct {
		DWORD vnum;
		WORD count;
		long alSockets[ITEM_SOCKET_MAX_NUM];
		TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_MAX_NUM];
#if defined(__CHANGE_LOOK_SYSTEM__)
		DWORD dwTransmutationVnum;
#endif
	} equips[WEAR_MAX_NUM];
} TPacketViewEquip;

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
	char szName[32 + 1];
	DWORD dwVID;
	BYTE bType;
} TPacketGCTargetCreate;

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

typedef struct SPacketGCAffectElement
{
	DWORD dwType;
	WORD wApplyOn;
	long lApplyValue;
	DWORD dwFlag;
	long lDuration;
	long lSPCost;
} TPacketGCAffectElement;

typedef struct SPacketGCAffectAdd
{
	BYTE bHeader;
	TPacketGCAffectElement elem;
} TPacketGCAffectAdd;

typedef struct
{
	BYTE bHeader;
	DWORD dwType;
	WORD wApplyOn;
} TPacketGCAffectRemove;

typedef struct packet_lover_info
{
	BYTE header;
	char name[CHARACTER_NAME_MAX_LEN + 1];
	BYTE love_point;
} TPacketGCLoverInfo;

typedef struct packet_love_point_update
{
	BYTE header;
	BYTE love_point;
} TPacketGCLovePointUpdate;

// MINING
typedef struct packet_dig_motion
{
	BYTE header;
	DWORD vid;
	DWORD target_vid;
	BYTE count;
} TPacketGCDigMotion;
// END_OF_MINING

// SCRIPT_SELECT_ITEM
typedef struct command_script_select_item
{
	BYTE header;
	DWORD selection;
} TPacketCGScriptSelectItem;
// END_OF_SCRIPT_SELECT_ITEM

typedef struct packet_damage_info
{
	BYTE header;
	DWORD dwVID;
	BYTE flag;
	int damage;
} TPacketGCDamageInfo;

typedef struct tag_GGSiege
{
	BYTE bHeader;
	BYTE bEmpire;
	BYTE bTowerCount;
} TPacketGGSiege;

typedef struct SPacketGGMonarchTransfer
{
	BYTE bHeader;
	DWORD dwTargetPID;
	long x;
	long y;
} TPacketMonarchGGTransfer;

typedef struct SPacketGGPCBangUpdate
{
	BYTE bHeader;
	unsigned long ulPCBangID;
} TPacketPCBangUpdate;

typedef struct SPacketGGCheckAwakeness
{
	BYTE bHeader;
} TPacketGGCheckAwakeness;

typedef struct SPacketGCPanamaPack
{
	BYTE bHeader;
	char szPackName[256];
	BYTE abIV[32];
} TPacketGCPanamaPack;

typedef struct SPacketGCHybridCryptKeys
{
	SPacketGCHybridCryptKeys() : m_pStream(NULL) {}
	~SPacketGCHybridCryptKeys()
	{
		if (m_pStream)
		{
			delete[] m_pStream;
			m_pStream = NULL;
		}
	}

	DWORD GetStreamSize()
	{
		return sizeof(bHeader) + sizeof(WORD) + sizeof(int) + KeyStreamLen;
	}

	BYTE* GetStreamData()
	{
		if (m_pStream)
			delete[] m_pStream;

		uDynamicPacketSize = (WORD)GetStreamSize();

		m_pStream = new BYTE[uDynamicPacketSize];

		memcpy(m_pStream, &bHeader, 1);
		memcpy(m_pStream + 1, &uDynamicPacketSize, 2);
		memcpy(m_pStream + 3, &KeyStreamLen, 4);

		if (KeyStreamLen > 0)
			memcpy(m_pStream + 7, pDataKeyStream, KeyStreamLen);

		return m_pStream;
	}

	BYTE bHeader;
	WORD uDynamicPacketSize;
	int KeyStreamLen;
	BYTE* pDataKeyStream;

private:
	BYTE* m_pStream;

} TPacketGCHybridCryptKeys;

typedef struct SPacketGCPackageSDB
{
	SPacketGCPackageSDB() : m_pDataSDBStream(NULL), m_pStream(NULL) {}
	~SPacketGCPackageSDB()
	{
		if (m_pStream)
		{
			delete[] m_pStream;
			m_pStream = NULL;
		}
	}

	DWORD GetStreamSize()
	{
		return sizeof(bHeader) + sizeof(WORD) + sizeof(int) + iStreamLen;
	}

	BYTE* GetStreamData()
	{
		if (m_pStream)
			delete[] m_pStream;

		uDynamicPacketSize = static_cast<WORD>(GetStreamSize());

		m_pStream = new BYTE[uDynamicPacketSize];

		memcpy(m_pStream, &bHeader, 1);
		memcpy(m_pStream + 1, &uDynamicPacketSize, 2);
		memcpy(m_pStream + 3, &iStreamLen, 4);

		if (iStreamLen > 0)
			memcpy(m_pStream + 7, m_pDataSDBStream, iStreamLen);

		return m_pStream;
	}

	BYTE bHeader;
	WORD uDynamicPacketSize;
	int iStreamLen;
	BYTE* m_pDataSDBStream;

private:
	BYTE* m_pStream;

} TPacketGCPackageSDB;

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

#define MAX_EFFECT_FILE_NAME 128
typedef struct SPacketGCSpecificEffect
{
	BYTE header;
	DWORD vid;
	char effect_file[MAX_EFFECT_FILE_NAME];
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
	DS_SUB_HEADER_DO_REFINE_GRADE,
	DS_SUB_HEADER_DO_REFINE_STEP,
	DS_SUB_HEADER_DO_REFINE_STRENGTH,
	DS_SUB_HEADER_REFINE_FAIL,
	DS_SUB_HEADER_REFINE_FAIL_MAX_REFINE,
	DS_SUB_HEADER_REFINE_FAIL_INVALID_MATERIAL,
	DS_SUB_HEADER_REFINE_FAIL_NOT_ENOUGH_MONEY,
	DS_SUB_HEADER_REFINE_FAIL_NOT_ENOUGH_MATERIAL,
	DS_SUB_HEADER_REFINE_FAIL_TOO_MUCH_MATERIAL,
	DS_SUB_HEADER_REFINE_SUCCEED,
#if defined(__DS_CHANGE_ATTR__)
	DS_SUB_HEADER_OPEN_CHANGE_ATTR,
	DS_SUB_HEADER_DO_CHANGE_ATTR,
#endif
};

typedef struct SPacketCGDragonSoulRefine
{
	SPacketCGDragonSoulRefine() : header(HEADER_CG_DRAGON_SOUL_REFINE)
	{}
	BYTE header;
	BYTE bSubType;
	TItemPos ItemGrid[DRAGON_SOUL_REFINE_GRID_SIZE];
} TPacketCGDragonSoulRefine;

typedef struct SPacketGCDragonSoulRefine
{
	SPacketGCDragonSoulRefine() : header(HEADER_GC_DRAGON_SOUL_REFINE)
	{}
	BYTE header;
	BYTE bSubType;
	TItemPos Pos;
} TPacketGCDragonSoulRefine;

typedef struct SPacketCGStateCheck
{
	BYTE header;
	unsigned long key;
	unsigned long index;
} TPacketCGStateCheck;

typedef struct SPacketGCStateCheck
{
	BYTE header;
	unsigned long key;
	unsigned long index;
	unsigned char state;
} TPacketGCStateCheck;

#if defined(__ACCE_COSTUME_SYSTEM__)
enum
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
#endif

#if defined(__CHANGE_LOOK_SYSTEM__)
enum class EPacketCGChangeLookSubHeader : BYTE
{
	ITEM_CHECK_IN,
	ITEM_CHECK_OUT,
	FREE_ITEM_CHECK_IN,
	FREE_ITEM_CHECK_OUT,
	ACCEPT,
	CANCEL
};

typedef struct packet_set_changelook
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
	BYTE bHeader;
	BYTE bSubHeader;
	BYTE bSlotIndex;
	TItemPos ItemPos;
} TPacketCGChangeLook;
#endif

typedef struct SPacketGGLocaleNotice
{
	BYTE bHeader;
	bool bBigFont;
	char szNotice[MAX_QUEST_NOTICE_ARGS + 1][CHAT_MAX_LEN + 1];
} TPacketGGLocaleNotice;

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

#if defined(__SKILLBOOK_COMB_SYSTEM__)
typedef struct SPacketCGSkillBookCombination
{
	BYTE bHeader;
	BYTE bAction;
	TItemPos ComwItemGrid[SKILLBOOK_COMB_SLOT_MAX];
} TPacketCGSkillBookCombination;
#endif

typedef struct SPacketGCHWID
{
	BYTE bHeader;
	BYTE bStatus;
	BYTE bVerifiedPIN[PLAYER_PER_ACCOUNT];
} TPacketGCHWID;

#if defined(__MAILBOX__)
typedef struct packet_mailbox_process
{
	BYTE bHeader;
	BYTE bSubHeader;
	BYTE bArg1;
	BYTE bArg2;
} TPacketMailboxProcess;

typedef struct packet_mailbox_process_all
{
	BYTE Index;
} TPacketGCMailboxProcessAll;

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

typedef struct SItemData
{
	DWORD vnum;
	WORD count;
	DWORD flags;
	DWORD anti_flags;
	long alSockets[ITEM_SOCKET_MAX_NUM];
#if defined(__ITEM_VALUE10__)
	long alMinMaxValue[ITEM_MIN_MAX_VALUE_MAX_NUM];
#endif
#if defined(__ITEM_APPLY_RANDOM__)
	TPlayerItemAttribute aApplyRandom[ITEM_APPLY_MAX_NUM];
#endif
	TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_MAX_NUM];
#if defined(__SOUL_BIND_SYSTEM__)
	long soulbind;
#endif
#if defined(__CHANGE_LOOK_SYSTEM__)
	DWORD dwTransmutationVnum;
#endif
#if defined(__REFINE_ELEMENT_SYSTEM__)
	DWORD dwRefineElement;
#endif
#if defined(__SET_ITEM__)
	uint8_t set_value;
#endif
} TItemData;

#if defined(__AURA_COSTUME_SYSTEM__)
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

#if defined(__REFINE_ELEMENT_SYSTEM__)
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

#if defined(__GROWTH_PET_SYSTEM__)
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
	char sGrowthPetName[PET_NAME_MAX_SIZE + 1];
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
	char sPetName[PET_NAME_MAX_SIZE + 1];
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

#if defined(__PREMIUM_PRIVATE_SHOP__)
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

typedef struct SPrivateShopItem
{
	TItemPos TPos;
	TItemPrice TPrice;
	WORD wDisplayPos;
} TPrivateShopItem;

typedef struct SPrivateShopItemData
{
	DWORD dwVnum;
	TItemPrice TPrice;
	time_t tCheckin;
	DWORD dwCount;
	WORD wPos;
#if defined(__CHANGE_LOOK_SYSTEM__)
    DWORD dwTransmutationVnum;
#endif
#if defined(__REFINE_ELEMENT_SYSTEM__)
    DWORD dwRefineElement;
#endif
#if defined(__SET_ITEM__)
	uint8_t set_value;
#endif
    long alSockets[ITEM_SOCKET_MAX_NUM];
#if defined(__ITEM_VALUE10__)
	long alMinMaxValue[ITEM_MIN_MAX_VALUE_MAX_NUM];
#endif
#if defined(__ITEM_APPLY_RANDOM__)
	TPlayerItemAttribute aApplyRandom[ITEM_APPLY_MAX_NUM];
#endif
    TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_MAX_NUM];
} TPrivateShopItemData;

typedef struct SPrivateShopSearchData
{
	DWORD dwShopID;
	char szOwnerName[CHARACTER_NAME_MAX_LEN + 1];
	DWORD dwVnum;
	TItemPrice TPrice;
	DWORD dwCount;
	WORD wPos;
#if defined(__CHANGE_LOOK_SYSTEM__)
    DWORD dwTransmutationVnum;
#endif
#if defined(__REFINE_ELEMENT_SYSTEM__)
    DWORD dwRefineElement;
#endif
#if defined(__SET_ITEM__)
	uint8_t set_value;
#endif
    long alSockets[ITEM_SOCKET_MAX_NUM];
#if defined(__ITEM_VALUE10__)
	long alMinMaxValue[ITEM_MIN_MAX_VALUE_MAX_NUM];
#endif
#if defined(__ITEM_APPLY_RANDOM__)
    TPlayerItemAttribute aApplyRandom[ITEM_APPLY_MAX_NUM];
#endif
    TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_MAX_NUM];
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

	TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_MAX_NUM];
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
	SPrivateShopSearchSelectedItem aSelectedItems[SELECTED_ITEM_MAX_NUM];
} TPacketCGPrivateShopSearchBuy;

typedef struct SPacketGCPrivateShopSearchUpdate
{
	DWORD dwShopID;
	int iSpecificItemPos;
	BYTE bState;
} TPacketGCPrivateShopSearchUpdate;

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

typedef struct SPacketCGPrivateShopItemCheckin
{
	TItemPos TSrcPos;
	long long llGold;
	DWORD dwCheque;
	int iDstPos;
} TPacketCGPrivateShopItemCheckin;

typedef struct SPacketCGPrivateShopItemCheckout
{
	WORD wSrcPos;
	int iDstPos;
} TPacketCGPrivateShopItemCheckout;

typedef struct SPacketGGPrivateShopItemRemove
{
	BYTE bHeader;
	DWORD dwShopID;
	WORD wPos;
} TPacketGGPrivateShopItemRemove;

typedef struct SPacketGGPrivateShopItemSearch
{
	BYTE bHeader;
	DWORD dwCustomerID;
	DWORD dwCustomerPort;
	bool bUseFilter;
	TPrivateShopSearchFilter Filter;
} TPacketGGPrivateShopItemSearch;

typedef struct SPacketGGPrivateShopItemSearchUpdate
{
	BYTE bHeader;
	DWORD dwShopID;
	int iSpecificItemPos;
	BYTE bState;
} TPacketGGPrivateShopItemSearchUpdate;

typedef struct SPacketGGPrivateShopItemSearchResult
{
	BYTE bHeader;
	WORD wSize;
	DWORD dwCustomerID;
} TPacketGGPrivateShopItemSearchResult;
#endif

#if defined(__ATTR_6TH_7TH__)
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

#if defined(__GEM_SYSTEM__)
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

/*typedef struct command_gem_shop_open
{
	BYTE header;
	int nextRefreshTime;
	TGemShopItem shopItems[GEM_SHOP_HOST_ITEM_MAX_NUM];
} TPacketGCGemShopOpen;

typedef struct command_gem_shop_refresh
{
	BYTE header;
	int nextRefreshTime;
	TGemShopItem shopItems[GEM_SHOP_HOST_ITEM_MAX_NUM];
} TPacketGCGemShopRefresh;*/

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

#if defined(__CUBE_RENEWAL__)
enum EPacketCGCubeRenewalSubHeader
{
	CUBE_RENEWAL_MAKE,
	CUBE_RENEWAL_CLOSE_STATE,
};

/*Client -> Game*/
typedef struct SPacketCGCubeRenewal
{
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
#endif

#if defined(__MOVE_COSTUME_ATTR__)
typedef struct SMoveCostumeAttr
{
	BYTE header;
	TItemPos slotMedium;
	TItemPos slotBase;
	TItemPos slotMaterial;
} TMoveCostumeAttr;
#endif

#if defined(__ENTITY_PRELOADING__)
/*** HEADER_GC_PRELOAD_ENTITIES ***/
typedef struct packet_preload_entities
{
	uint8_t header;
	uint16_t size;
	uint16_t count;
} TPacketGCPreloadEntities;
#endif

#if defined(__RIDING_EXTENDED__)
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
struct TPacketGGSwitchbot
{
	BYTE bHeader;
	WORD wPort;
	TSwitchbotTable table;

	TPacketGGSwitchbot() : bHeader(HEADER_GG_SWITCHBOT), wPort(0)
	{
		table = {};
	}
};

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
	long	alSockets[ITEM_SOCKET_MAX_NUM];
	TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_MAX_NUM];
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

#if defined(__LEFT_SEAT__)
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

#ifdef __EVENT_MANAGER__
typedef struct SPacketGGReloadEvent
{
	BYTE bHeader;
} TPacketGGReloadEvent;

typedef struct SPacketGGEvent
{
	BYTE			bHeader;
	TEventTable		table;
	bool			bState;
} TPacketGGEvent;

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

#if defined(__TREASURE_HUNT__)
#include "../../common/treasure_hunt.h"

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
	TTreasureHuntUISlotEntry slots[TREASURE_HUNT_REWARD_LIST_COUNT];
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
	TTreasureHuntRoundRewardEntry rewards[TREASURE_HUNT_ROUND_REWARD_MAX];
} TTreasureHuntRoundInfo;

typedef struct SPacketGCTreasureHuntAccumulatedList
{
	BYTE bHeader;
	WORD wSize;
	BYTE bSubHeader;
	BYTE bCurrentRound;
	BYTE bCanClaim;
	TTreasureHuntRoundInfo rounds[TREASURE_HUNT_MAX_ROUND];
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

#pragma pack()
#endif // __INC_PACKET_H__
