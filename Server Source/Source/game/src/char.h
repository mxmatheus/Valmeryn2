#ifndef __INC_CHAR_H__
#define __INC_CHAR_H__

#include <boost/unordered_map.hpp>

#if defined(USE_PET_SEAL_ON_LOGIN)
#	include <unordered_set>
#endif
#if defined(__ENABLE_SKILL_SELECT__)
#	include <initializer_list>
#endif

#include "../../common/stl.h"
#include "entity.h"
#include "FSM.h"
#include "horse_rider.h"
#include "vid.h"
#include "constants.h"
#include "affect.h"
#include "affect_flag.h"

#if !defined(__CUBE_RENEWAL__)
#include "cube.h"
#endif

#include "mining.h"
#include "packet.h"

#if defined(__MAILBOX__)
#	include "MailBox.h"
#endif

#if defined(__LUCKY_BOX__)
#	include "item_manager.h"
#endif

#if defined(__CHANGE_LOOK_SYSTEM__)
#	include "changelook.h"
#endif

#if defined(__PREMIUM_PRIVATE_SHOP__)
#	include "packet.h"
class CPrivateShop;
#endif

enum eMountType { MOUNT_TYPE_NONE = 0, MOUNT_TYPE_NORMAL = 1, MOUNT_TYPE_COMBAT = 2, MOUNT_TYPE_MILITARY = 3 };
eMountType GetMountLevelByVnum(DWORD dwMountVnum, bool IsNew);
const DWORD GetRandomSkillVnum(BYTE bJob = JOB_MAX_NUM);

class CBuffOnAttributes;
class CPetSystem;
#if defined(__GROWTH_PET_SYSTEM__)
class CGrowthPetSystem;
#endif
#if defined(__LOOT_FILTER_SYSTEM__)
class CLootFilter;
#endif

#define INSTANT_FLAG_DEATH_PENALTY (1 << 0)
#define INSTANT_FLAG_SHOP (1 << 1)
#define INSTANT_FLAG_EXCHANGE (1 << 2)
#define INSTANT_FLAG_STUN (1 << 3)
#define INSTANT_FLAG_NO_REWARD (1 << 4)

#define AI_FLAG_NPC (1 << 0)
#define AI_FLAG_AGGRESSIVE (1 << 1)
#define AI_FLAG_HELPER (1 << 2)
#define AI_FLAG_STAYZONE (1 << 3)

#define SET_OVER_TIME(ch, time) (ch)->SetOverTime(time)

extern int g_nPortalLimitTime;

extern bool IS_SUMMON_ITEM(LPITEM item, int map_index);
extern bool IS_SUMMONABLE_ZONE(int map_index);

extern bool IS_MONKEY_DUNGEON(int map_index);
extern bool IS_MAZE_DUNGEON(int map_index);

extern bool CAN_ENTER_ZONE(const LPCHARACTER& ch, int map_index);
extern bool IS_BLOCKED_PET_SUMMON_MAP(int map_index);
extern bool IS_MOUNTABLE_ZONE(int map_index);

enum
{
	MAIN_RACE_WARRIOR_M,
	MAIN_RACE_ASSASSIN_W,
	MAIN_RACE_SURA_M,
	MAIN_RACE_SHAMAN_W,
	MAIN_RACE_WARRIOR_W,
	MAIN_RACE_ASSASSIN_M,
	MAIN_RACE_SURA_W,
	MAIN_RACE_SHAMAN_M,
	MAIN_RACE_WOLFMAN_M,
	MAIN_RACE_MAX_NUM,
};

enum
{
	POISON_LENGTH = 30,
	BLEEDING_LENGTH = 30,
	STAMINA_PER_STEP = 1,
	SAFEBOX_PAGE_SIZE = 9,
	AI_CHANGE_ATTACK_POISITION_TIME_NEAR = 10000,
	AI_CHANGE_ATTACK_POISITION_TIME_FAR = 1000,
	AI_CHANGE_ATTACK_POISITION_DISTANCE = 100,
	SUMMON_MONSTER_COUNT = 3,
#if defined(__DAWNMIST_DUNGEON__)
	SUMMON_HEALER_COUNT = 4,
#endif
};

enum
{
	FLY_NONE,
	FLY_EXP,
	FLY_HP_MEDIUM,
	FLY_HP_BIG,
	FLY_SP_SMALL,
	FLY_SP_MEDIUM,
	FLY_SP_BIG,
	FLY_FIREWORK1,
	FLY_FIREWORK2,
	FLY_FIREWORK3,
	FLY_FIREWORK4,
	FLY_FIREWORK5,
	FLY_FIREWORK6,
	FLY_FIREWORK_CHRISTMAS,
	FLY_CHAIN_LIGHTNING,
	FLY_HP_SMALL,
	FLY_SKILL_MUYEONG,
#if defined(__QUIVER_SYSTEM__)
	FLY_QUIVER_ATTACK_NORMAL,
#endif
#if defined(__CONQUEROR_LEVEL__)
	FLY_CONQUEROR_EXP,
#endif
};

enum class EDamageType
{
	DAMAGE_TYPE_NONE,
	DAMAGE_TYPE_NORMAL,
	DAMAGE_TYPE_NORMAL_RANGE,
	DAMAGE_TYPE_MELEE,
	DAMAGE_TYPE_RANGE,
	DAMAGE_TYPE_FIRE,
	DAMAGE_TYPE_ICE,
	DAMAGE_TYPE_ELEC,
	DAMAGE_TYPE_MAGIC,
	DAMAGE_TYPE_POISON,
	DAMAGE_TYPE_SPECIAL,
	DAMAGE_TYPE_BLEEDING,
};

enum DamageFlag
{
	DAMAGE_NORMAL = (1 << 0),
	DAMAGE_POISON = (1 << 1),
	DAMAGE_DODGE = (1 << 2),
	DAMAGE_BLOCK = (1 << 3),
	DAMAGE_PENETRATE = (1 << 4),
	DAMAGE_CRITICAL = (1 << 5),
	DAMAGE_BLEEDING = (1 << 6),
	DAMAGE_FIRE = (1 << 7),
};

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
	POINT_DEF_GRADE, // 16
	POINT_ATT_SPEED, // 17
	POINT_ATT_GRADE, // 18
	POINT_MOV_SPEED, // 19
	POINT_CLIENT_DEF_GRADE, // 20
	POINT_CASTING_SPEED, // 21
	POINT_MAGIC_ATT_GRADE, // 22
	POINT_MAGIC_DEF_GRADE, // 23
	POINT_EMPIRE_POINT, // 24
	POINT_LEVEL_STEP, // 25
	POINT_STAT, // 26
	POINT_SUB_SKILL, // 27
	POINT_SKILL, // 28
	POINT_WEAPON_MIN, // 29
	POINT_WEAPON_MAX, // 30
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

	POINT_PARTY_ATTACKER_BONUS, // 91
	POINT_PARTY_TANKER_BONUS, // 92

	POINT_ATT_BONUS, // 93
	POINT_DEF_BONUS, // 94

	POINT_ATT_GRADE_BONUS, // 95
	POINT_DEF_GRADE_BONUS, // 96
	POINT_MAGIC_ATT_GRADE_BONUS, // 97
	POINT_MAGIC_DEF_GRADE_BONUS, // 98

	POINT_RESIST_NORMAL_DAMAGE, // 99

	POINT_HIT_HP_RECOVERY, // 100
	POINT_HIT_SP_RECOVERY, // 101
	POINT_MANASHIELD, // 102

	POINT_PARTY_BUFFER_BONUS, // 103
	POINT_PARTY_SKILL_MASTER_BONUS, // 104

	POINT_HP_RECOVER_CONTINUE, // 105
	POINT_SP_RECOVER_CONTINUE, // 106

	POINT_STEAL_GOLD, // 107
	POINT_POLYMORPH, // 108
	POINT_MOUNT, // 109

	POINT_PARTY_HASTE_BONUS, // 110
	POINT_PARTY_DEFENDER_BONUS, // 111
	POINT_STAT_RESET_COUNT, // 112

	POINT_HORSE_SKILL, // 113

	POINT_MALL_ATTBONUS, // 114
	POINT_MALL_DEFBONUS, // 115
	POINT_MALL_EXPBONUS, // 116
	POINT_MALL_ITEMBONUS, // 117
	POINT_MALL_GOLDBONUS, // 118

	POINT_MAX_HP_PCT, // 119
	POINT_MAX_SP_PCT, // 120

	POINT_SKILL_DAMAGE_BONUS, // 121
	POINT_NORMAL_HIT_DAMAGE_BONUS, // 122

	// DEFEND_BONUS_ATTRIBUTES
	POINT_SKILL_DEFEND_BONUS, // 123
	POINT_NORMAL_HIT_DEFEND_BONUS, // 124
	// END_OF_DEFEND_BONUS_ATTRIBUTES

	// PC_BANG_ITEM_ADD 
	POINT_PC_BANG_EXP_BONUS, // 125
	POINT_PC_BANG_DROP_BONUS, // 126
	// END_PC_BANG_ITEM_ADD
	POINT_RAMADAN_CANDY_BONUS_EXP, // 127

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

#if defined(__ACCE_COSTUME_SYSTEM__)
	POINT_ACCEDRAIN_RATE, // 143
#endif

#if defined(__MAGIC_REDUCTION__)
	POINT_RESIST_MAGIC_REDUCTION, // 144
#endif

#if defined(__ELEMENT_SYSTEM__)
	POINT_ENCHANT_ELECT, // 145
	POINT_ENCHANT_FIRE, // 146
	POINT_ENCHANT_ICE, // 147
	POINT_ENCHANT_WIND, // 148
	POINT_ENCHANT_EARTH, // 149
	POINT_ENCHANT_DARK, // 150
	POINT_ATTBONUS_CZ, // 151
	POINT_ATTBONUS_SWORD, // 152
	POINT_ATTBONUS_TWOHAND, // 153
	POINT_ATTBONUS_DAGGER, // 154
	POINT_ATTBONUS_BELL, // 155
	POINT_ATTBONUS_FAN, // 156
	POINT_ATTBONUS_BOW, // 157
	POINT_ATTBONUS_CLAW, // 158
	POINT_RESIST_HUMAN, // 159
#endif
	POINT_ATTBONUS_STONE, // 160
#if defined(__ITEM_APPLY_RANDOM__)
	POINT_RANDOM, // 161
#endif

	// 20220314
	POINT_RESERVED_200 = 200,
	POINT_RESERVED_201,
	POINT_RESERVED_202,
	POINT_RESERVED_203,
	POINT_RESERVED_204,

#if defined(__CONQUEROR_LEVEL__)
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

	// 20220314
	POINT_RESERVED_240 = 240,
#if defined(__CHEQUE_SYSTEM__)
	POINT_CHEQUE = 241,
#endif
#if defined(__GEM_SYSTEM__)
	POINT_GEM = 242,
#endif

#if defined(__ATTR_6TH_7TH__)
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

#if defined(__EXTEND_INVEN_SYSTEM__)
	POINT_INVENTORY_UNLOCK = 900,
#endif

	// POINT_MAX_NUM = 1000, // common/length.h
};

enum EPKModes
{
	PK_MODE_PEACE,
	PK_MODE_REVENGE,
	PK_MODE_FREE,
	PK_MODE_PROTECT,
	PK_MODE_GUILD,
	PK_MODE_MAX_NUM
};

enum EPositions
{
	POS_DEAD,
	POS_SLEEPING,
	POS_RESTING,
	POS_SITTING,
	POS_FISHING,
	POS_FIGHTING,
	POS_MOUNTING,
	POS_STANDING
};

enum EBlockAction
{
	BLOCK_EXCHANGE = (1 << 0),
	BLOCK_PARTY_INVITE = (1 << 1),
	BLOCK_GUILD_INVITE = (1 << 2),
	BLOCK_WHISPER = (1 << 3),
	BLOCK_MESSENGER_INVITE = (1 << 4),
	BLOCK_PARTY_REQUEST = (1 << 5),
};

// <Factor> Dynamically evaluated CHARACTER* equivalent.
// Referring to SCharDeadEventInfo.
struct DynamicCharacterPtr
{
	DynamicCharacterPtr() : is_pc(false), id(0) {}
	DynamicCharacterPtr(const DynamicCharacterPtr& o)
		: is_pc(o.is_pc), id(o.id) {}

	// Returns the LPCHARACTER found in CHARACTER_MANAGER.
	LPCHARACTER Get() const;
	// Clears the current settings.
	void Reset()
	{
		is_pc = false;
		id = 0;
	}

	// Basic assignment operator.
	DynamicCharacterPtr& operator=(const DynamicCharacterPtr& rhs)
	{
		is_pc = rhs.is_pc;
		id = rhs.id;
		return *this;
	}
	// Supports assignment with LPCHARACTER type.
	DynamicCharacterPtr& operator=(LPCHARACTER character);
	// Supports type casting to LPCHARACTER.
	operator LPCHARACTER() const
	{
		return Get();
	}

	bool is_pc;
	uint32_t id;
};

typedef struct character_point
{
	int64_t points[POINT_MAX_NUM];

	BYTE job;
	BYTE voice;

	BYTE level;
	DWORD exp;

#if defined(__CONQUEROR_LEVEL__)
	BYTE conqueror_level;
	DWORD conqueror_exp;
#endif

	long long gold;
#if defined(__CHEQUE_SYSTEM__)
	int cheque;
#endif
#if defined(__GEM_SYSTEM__)
	int gem;
#endif
#if defined(__EXTEND_INVEN_SYSTEM__)
	int inventory;
#endif

	int64_t hp;
	int64_t sp;

	int iRandomHP;
	int iRandomSP;

	int stamina;

	BYTE skill_group;
} CHARACTER_POINT;

typedef struct character_point_instant
{
	long long points[POINT_MAX_NUM];

	float fRot;

	int64_t iMaxHP;
	int64_t iMaxSP;

	long position;

	long instant_flag;
	DWORD dwAIFlag;
	DWORD dwImmuneFlag;
	DWORD dwLastShoutPulse;

	WORD parts[PART_MAX_NUM];

	LPCHARACTER pCubeNpc;
	LPCHARACTER battle_victim;
#if defined(__ACCE_COSTUME_SYSTEM__)
	LPITEM pAcceMaterials[ACCE_WINDOW_MAX_MATERIALS];
#endif

	BYTE gm_level;

	BYTE bBasePart;

	int iMaxStamina;

	BYTE bBlockMode;

	int iDragonSoulActiveDeck;
	LPENTITY m_pDragonSoulRefineWindowOpener;
#if defined(__AURA_COSTUME_SYSTEM__)
	LPENTITY m_pAuraRefineWindowOpener;
#endif
#if defined(__ATTR_6TH_7TH__)
	LPITEM pAttr67AddItem;
#endif
} CHARACTER_POINT_INSTANT;

struct PlayerSlotT {
	std::array<LPITEM,INVENTORY_AND_EQUIP_SLOT_MAX> pItems;
	std::array<WORD,INVENTORY_AND_EQUIP_SLOT_MAX> wItemGrid;

	std::array<LPITEM,DRAGON_SOUL_INVENTORY_MAX_NUM> pDSItems;
	std::array<WORD,DRAGON_SOUL_INVENTORY_MAX_NUM> wDSItemGrid;
#ifdef ENABLE_SWITCHBOT
	LPITEM pSwitchbotItems[SWITCHBOT_SLOT_COUNT] = {};
#endif
#if !defined(__CUBE_RENEWAL__)
	std::array<LPITEM,CUBE_MAX_NUM> pCubeItems;
#endif
	std::array<TQuickslot,QUICKSLOT_MAX_NUM> pQuickslot;
};

#define TRIGGERPARAM LPCHARACTER ch, LPCHARACTER causer

typedef struct trigger
{
	BYTE type;
	int (*func) (TRIGGERPARAM);
	long value;
} TRIGGER;

class CTrigger
{
public:
	CTrigger() : bType(0), pFunc(NULL)
	{
	}

	BYTE bType;
	int (*pFunc) (TRIGGERPARAM);
};

EVENTINFO(char_event_info)
{
	DynamicCharacterPtr ch;
};

#if defined(__ATTR_6TH_7TH__)
EVENTINFO(hitbuff_event_info)
{
	DynamicCharacterPtr ch;
};
#endif

struct TSkillUseInfo
{
	int iHitCount;
	int iMaxHitCount;
	int iSplashCount;
	DWORD dwNextSkillUsableTime;
	int iRange;
	bool bUsed;
	DWORD dwVID;
	bool isGrandMaster;

	boost::unordered_map<DWORD, size_t> TargetVIDMap;

	TSkillUseInfo()
		: iHitCount(0), iMaxHitCount(0), iSplashCount(0), dwNextSkillUsableTime(0), iRange(0), bUsed(false),
		dwVID(0), isGrandMaster(false)
	{}

	bool HitOnce(DWORD dwVnum = 0);

	bool UseSkill(bool isGrandMaster, DWORD vid, DWORD dwCooltime, int splashcount = 1, int hitcount = -1, int range = -1);
	DWORD GetMainTargetVID() const { return dwVID; }
	void SetMainTargetVID(DWORD vid) { dwVID = vid; }
	void ResetHitCount() { if (iSplashCount) { iHitCount = iMaxHitCount; iSplashCount--; } }
};

typedef struct packet_party_update TPacketGCPartyUpdate;
class CExchange;
class CSkillProto;
class CParty;
class CDungeon;
class CWarMap;
class CAffect;
class CGuild;
class CSafebox;
class CArena;

class CShop;
typedef class CShop* LPSHOP;

class CMob;
class CMobInstance;
typedef struct SMobSkillInfo TMobSkillInfo;

// SKILL_POWER_BY_LEVEL
extern int GetSkillPowerByLevelFromType(int job, int skillgroup, int skilllevel);
// END_SKILL_POWER_BY_LEVEL

namespace marriage
{
	class WeddingMap;
}
enum e_overtime
{
	OT_NONE,
	OT_3HOUR,
	OT_5HOUR,
};

typedef std::list<CAffect*> AffectContainerList;
typedef TR1_NS::unordered_map<DWORD, BYTE> AffectStackMap;
typedef std::map<int, LPEVENT> MobSkillEventMap;

class CHARACTER : public CEntity, public CFSM, public CHorseRider
{
protected:
	//////////////////////////////////////////////////////////////////////////////////
	// Entity
	virtual void EncodeInsertPacket(LPENTITY entity);
	virtual void EncodeRemovePacket(LPENTITY entity);
	//////////////////////////////////////////////////////////////////////////////////

public:
	LPCHARACTER FindCharacterInView(const char* name, bool bFindPCOnly);
	void UpdatePacket();

	//////////////////////////////////////////////////////////////////////////////////
	// FSM (Finite State Machine)
protected:
	CStateTemplate<CHARACTER> m_stateMove;
	CStateTemplate<CHARACTER> m_stateBattle;
	CStateTemplate<CHARACTER> m_stateIdle;

public:
	virtual void StateMove();
	virtual void StateBattle();
	virtual void StateIdle();
	virtual void StateFlag();
	virtual void StateFlagBase();
	void StateHorse();

protected:
	// STATE_IDLE_REFACTORING
	void __StateIdle_Monster();
	void __StateIdle_Stone();
	void __StateIdle_NPC();
	// END_OF_STATE_IDLE_REFACTORING

public:
	DWORD GetAIFlag() const { return m_pointsInstant.dwAIFlag; }

	void SetAggressive();
	bool IsAggressive() const;

	void SetCoward();
	bool IsCoward() const;
	void CowardEscape();

	void SetNoAttackShinsu();
	bool IsNoAttackShinsu() const;

	void SetNoAttackChunjo();
	bool IsNoAttackChunjo() const;

	void SetNoAttackJinno();
	bool IsNoAttackJinno() const;

	void SetAttackMob();
	bool IsAttackMob() const;

	virtual void BeginStateEmpty();
	virtual void EndStateEmpty() {}

	void RestartAtSamePos();

protected:
	DWORD m_dwStateDuration;
	//////////////////////////////////////////////////////////////////////////////////

public:
	CHARACTER();
	virtual ~CHARACTER();

	void Create(const char* c_pszName, DWORD vid, bool isPC);
	void Destroy();

	void Disconnect(const char* c_pszReason);

protected:
	void Initialize();

	//////////////////////////////////////////////////////////////////////////////////
	// Basic Points

#if defined(__SEND_TARGET_INFO__)
private:
	DWORD dwLastTargetInfoPulse;

public:
	DWORD GetLastTargetInfoPulse() const { return dwLastTargetInfoPulse; }
	void SetLastTargetInfoPulse(DWORD pulse) { dwLastTargetInfoPulse = pulse; }
#endif

public:
	DWORD GetPlayerID() const { return m_dwPlayerID; }

	void SetPlayerProto(const TPlayerTable* table);
	void CreatePlayerProto(TPlayerTable& tab);

	void SetProto(const CMob* c_pkMob);
	WORD GetRaceNum() const;

	void Save(); // DelayedSave
	void SaveReal();
	void FlushDelayedSaveItem();

	const char* GetName() const;
	const char* GetProtoName() const;

	const VID& GetVID() const { return m_vid; }

	void SetName(const std::string& name) { m_stName = name; }

	void SetRace(BYTE race);
	bool ChangeSex();

	bool IsFemale() const;
	bool IsMale() const;

	DWORD GetAID() const;
	int GetChangeEmpireCount() const;
	void SetChangeEmpireCount();
	int ChangeEmpire(BYTE empire);

	BYTE GetJob() const;
	BYTE GetCharType() const;

	bool IsPC() const { return GetDesc() ? true : false; }
	bool IsNPC() const { return m_bCharType != CHAR_TYPE_PC; }

	bool IsMonster() const { return m_bCharType == CHAR_TYPE_MONSTER; }
	bool IsStone() const { return m_bCharType == CHAR_TYPE_STONE; }
	bool IsDoor() const { return m_bCharType == CHAR_TYPE_DOOR; }
	bool IsBuilding() const { return m_bCharType == CHAR_TYPE_BUILDING; }
	bool IsWarp() const { return m_bCharType == CHAR_TYPE_WARP; }
	bool IsGoto() const { return m_bCharType == CHAR_TYPE_GOTO; }
	bool IsHorse() const { return m_bCharType == CHAR_TYPE_HORSE; }
	bool IsPet() const { return m_bCharType == CHAR_TYPE_PET; }
	bool IsPetPay() const { return m_bCharType == CHAR_TYPE_PET_PAY; }

	DWORD GetLastShoutPulse() const { return m_pointsInstant.dwLastShoutPulse; }
	void SetLastShoutPulse(DWORD pulse) { m_pointsInstant.dwLastShoutPulse = pulse; }
	int GetLevel() const { return m_points.level; }
	void SetLevel(BYTE level);

#if defined(__CONQUEROR_LEVEL__)
	void SetConqueror(bool bSet = true);
	int GetConquerorLevel() const { return m_points.conqueror_level; }
	void SetConquerorLevel(BYTE level) { m_points.conqueror_level = level; }

	DWORD GetConquerorExp() const { return m_points.conqueror_exp; }
	void SetConquerorExp(DWORD conqueror_exp) { m_points.conqueror_exp = conqueror_exp; }
	DWORD GetConquerorNextExp() const;
	
	void DetermineDropSungmaStone();
#endif

	BYTE GetGMLevel() const;
	BOOL IsGM() const;
	void SetGMLevel();

	DWORD GetExp() const { return m_points.exp; }
	void SetExp(DWORD exp) { m_points.exp = exp; }
	DWORD GetNextExp() const;
	LPCHARACTER DistributeExp();
	void DistributeHP(LPCHARACTER pkKiller);
	void DistributeSP(LPCHARACTER pkKiller, int iMethod = 0);

#if defined(__KILL_EVENT_FIX__)
	LPCHARACTER GetMostAttacked();
#endif

	void SetPosition(int pos);
	bool IsPosition(int pos) const { return m_pointsInstant.position == pos ? true : false; }
	int GetPosition() const { return m_pointsInstant.position; }

	void SetPart(BYTE bPartPos, WORD wVal);
	DWORD GetPart(BYTE bPartPos) const;
	DWORD GetOriginalPart(BYTE bPartPos) const;

	void SetHP(int64_t hp) { m_points.hp = hp; }
	int64_t GetHP() const { return m_points.hp; }

	void SetSP(int64_t sp) { m_points.sp = sp; }
	int64_t GetSP() const { return m_points.sp; }

	void SetMaxHP(int64_t iVal) { m_pointsInstant.iMaxHP = iVal; }
	int64_t GetMaxHP() const { return m_pointsInstant.iMaxHP; }

	void SetMaxSP(int64_t iVal) { m_pointsInstant.iMaxSP = iVal; }
	int64_t GetMaxSP() const { return m_pointsInstant.iMaxSP; }

	void SetStamina(int64_t stamina) { m_points.stamina = stamina; }
	int64_t GetStamina() const { return m_points.stamina; }

	void SetMaxStamina(int64_t iVal) { m_pointsInstant.iMaxStamina = iVal; }
	int64_t GetMaxStamina() const { return m_pointsInstant.iMaxStamina; }

	void SetRandomHP(int v) { m_points.iRandomHP = v; }
	void SetRandomSP(int v) { m_points.iRandomSP = v; }

	int GetRandomHP() const { return m_points.iRandomHP; }
	int GetRandomSP() const { return m_points.iRandomSP; }

	int GetHPPct() const;

	void SetRealPoint(WORD idx, int64_t val);
	int64_t GetRealPoint(WORD idx) const;

	void SetPoint(WORD idx, int64_t val);
	int64_t GetPoint(WORD idx) const;
	int64_t GetLimitPoint(WORD idx) const;
	int64_t GetPolymorphPoint(WORD idx) const;

	const TMobTable& GetMobTable() const;
	BYTE GetMobRank() const;
	BYTE GetMobBattleType() const;
	BYTE GetMobSize() const;
	DWORD GetMobDamageMin() const;
	DWORD GetMobDamageMax() const;
	WORD GetMobAttackRange() const;
	float GetMonsterHitRange() const;
	DWORD GetMobDropItemVnum() const;
	float GetMobDamageMultiply() const;
#if defined(__ELEMENT_SYSTEM__)
	int GetMobElement(BYTE bElement) const;
#endif
	uint8_t GetMobScale() const;
	uint8_t GetMobLevel() const;

	// NEWAI
	bool IsBerserker() const;
	bool IsBerserk() const;
	void SetBerserk(bool mode);

	bool IsStoneSkinner() const;

	bool IsGodSpeeder() const;
	bool IsGodSpeed() const;
	void SetGodSpeed(bool mode);

	bool IsDeathBlower() const;
	bool IsDeathBlow() const;

	bool IsHealer() const;

	bool IsReviver() const;
	bool HasReviverInParty() const;
	bool IsRevive() const;
	void SetRevive(bool mode);
	// NEWAI END

	bool IsRaceFlag(DWORD dwBit) const;
	bool IsSummonMonster() const;
	DWORD GetSummonVnum() const;

	int m_newSummonInterval;
	int m_lastSummonTime;
#if defined(__DAWNMIST_DUNGEON__)
	int m_iLastHealerSummonDelay;
#endif
	bool CanSummonMonster() const;
	void MarkSummonedMonster();

	DWORD GetPolymorphItemVnum() const;
	DWORD GetMonsterDrainSPPoint() const;

	void MainCharacterPacket();

	void ComputePoints();
	void ComputeBattlePoints();
	void PointChange(WORD type, int64_t amount, bool bAmount = false, bool bBroadcast = false);
	void PointsPacket();
	// void UpdatePointsPacket(POINT_TYPE wPointType, POINT_VALUE lPointValue, POINT_VALUE lPointAmount, bool bAmount = false, bool bBroadcast = false);
	void UpdatePointsPacket(WORD type, long long val, long long amount = 0, bool bAmount = false, bool bBroadcast = false);
	void ApplyPoint(WORD wApplyType, int iVal);
	void CheckMaximumPoints(); // HP, SP

#if defined(__WJ_SHOW_MOB_INFO__)
	bool Show(long lMapIndex, long x, long y, long z = LONG_MAX, bool bShowSpawnMotion = false, bool bAggressive = false);
#else
	bool Show(long lMapIndex, long x, long y, long z = LONG_MAX, bool bShowSpawnMotion = false);
#endif

	void Sitdown(int is_ground);
	void Standup();

	void SetRotation(float fRot);
	void SetRotationToXY(long x, long y);
	float GetRotation() const { return m_pointsInstant.fRot; }

	void MotionPacketEncode(BYTE motion, LPCHARACTER victim, struct packet_motion* packet);
	void Motion(BYTE motion, LPCHARACTER victim = NULL);

	void ChatPacket(BYTE type, const char* format, ...);
	void MonsterChat(BYTE bMonsterChatType);
	void SendGreetMessage();

	void ResetPoint(int iLv);
	void ResetExp();

	void SetBlockMode(BYTE bFlag);
	void SetBlockModeForce(BYTE bFlag);
	bool IsBlockMode(BYTE bFlag) const { return (m_pointsInstant.bBlockMode & bFlag) ? true : false; }

	bool IsPolymorphed() const { return m_dwPolymorphRace > 0; }
	bool IsPolyMaintainStat() const { return m_bPolyMaintainStat; }
	void SetPolymorph(DWORD dwRaceNum, bool bMaintainStat = false);
	DWORD GetPolymorphVnum() const { return m_dwPolymorphRace; }
	int GetPolymorphPower() const;

	// FISING
#if defined(__FISHING_RENEWAL__)
	void fishing(uint8_t fg_success);
#else
	void fishing();
#endif
	void fishing_take();
	// END_OF_FISHING

	// MINING
	void mining(LPCHARACTER chLoad);
	void mining_cancel();
	void mining_take();
	// END_OF_MINING

	void ResetPlayTime(DWORD dwTimeRemain = 0);

	void CreateFly(BYTE bType, LPCHARACTER pkVictim);

	void ResetChatCounter() { m_bChatCounter = 0; }
	void IncreaseChatCounter() { ++m_bChatCounter; }
	BYTE GetChatCounter() const { return m_bChatCounter; }

#if defined(__GROWTH_PET_SYSTEM__)
	void EvolvePetRace(uint32_t dwRaceNum);
	void SendPetLevelUpEffect(int vid, int value);
#endif

	void ResetWhisperCounter() { m_bWhisperCounter = 0; }
	bool IncreaseWhisperCounter() { ++m_bWhisperCounter; return m_bWhisperCounter; }
	BYTE GetWhisperCounter() const { return m_bWhisperCounter; }

protected:
	DWORD m_dwPolymorphRace;
	bool m_bPolyMaintainStat;
	DWORD m_dwLoginPlayTime;
	DWORD m_dwPlayerID;
	VID m_vid;
	std::string m_stName;
	BYTE m_bCharType;

	CHARACTER_POINT m_points;
	CHARACTER_POINT_INSTANT m_pointsInstant;
	std::unique_ptr<PlayerSlotT> m_PlayerSlots;

	int m_iMoveCount;
	DWORD m_dwPlayStartTime;
	BYTE m_bAddChrState;
	bool m_bSkipSave;
	BYTE m_bChatCounter;
	BYTE m_bWhisperCounter;

	// End of Basic Points

	//////////////////////////////////////////////////////////////////////////////////
	// Move & Synchronize Positions
	//////////////////////////////////////////////////////////////////////////////////
public:
	bool IsStateMove() const { return IsState((CState&)m_stateMove); }
	bool IsStateIdle() const { return IsState((CState&)m_stateIdle); }
	bool IsWalking() const { return m_bNowWalking || GetStamina() <= 0; }
	void SetWalking(bool bWalkFlag) { m_bWalking = bWalkFlag; }
	void SetNowWalking(bool bWalkFlag);
	void ResetWalking() { SetNowWalking(m_bWalking); }

	bool Goto(long x, long y);
	void Stop();

	bool CanMove() const;

	void SyncPacket();
	bool Sync(long x, long y);
	bool Move(long x, long y);
	void OnMove(bool bIsAttack = false);
	DWORD GetMotionMode() const;
	float GetMoveMotionSpeed() const;
	void ResyncMoveDuration(float fMotionSpeed = 0.0f);
	void SetNoMove();
	void RemoveNoMove();
	bool IsNoMove() const;
	float GetMoveSpeed() const;
	void CalculateMoveDuration();
	void SendMovePacket(BYTE bFunc, BYTE bArg, DWORD x, DWORD y, DWORD dwDuration, DWORD dwTime = 0, int iRot = -1);

	DWORD GetCurrentMoveDuration() const { return m_dwMoveDuration; }
	DWORD GetWalkStartTime() const { return m_dwWalkStartTime; }
	DWORD GetLastMoveTime() const { return m_dwLastMoveTime; }
	DWORD GetLastAttackTime() const { return m_dwLastAttackTime; }

	void SetLastAttacked(DWORD time);

	bool SetSyncOwner(LPCHARACTER ch, bool bRemoveFromList = true);
	bool IsSyncOwner(LPCHARACTER ch) const;

	bool WarpSet(long x, long y, long lRealMapIndex = 0, long lCustomAddr = 0, WORD wCustomPort = 0);
	void SetWarpLocation(long lMapIndex, long x, long y);
	void WarpEnd();
	const PIXEL_POSITION& GetWarpPosition() const { return m_posWarp; }
	bool WarpToPID(DWORD dwPID, bool bWarpForce = false);

	void SaveExitLocation();
	void ExitToSavedLocation();

	void StartStaminaConsume();
	void StopStaminaConsume();
	bool IsStaminaConsume() const;
	bool IsStaminaHalfConsume() const;

	void ResetStopTime();
	DWORD GetStopTime() const;

#if defined(__MOVE_CHANNEL__)
	bool MoveChannel(long lNewAddr, WORD wNewPort);
	bool StartMoveChannel(long lNewAddr, WORD wNewPort);
#endif

	BYTE GetLanguage() const;
	bool ChangeLanguage(BYTE bLanguage);

protected:
	void ClearSync();

	float m_fSyncTime;
	LPCHARACTER m_pkChrSyncOwner;
	CHARACTER_LIST m_kLst_pkChrSyncOwned;

	PIXEL_POSITION m_posDest;
	PIXEL_POSITION m_posStart;
	PIXEL_POSITION m_posWarp;
	long m_lWarpMapIndex;

	PIXEL_POSITION m_posExit;
	long m_lExitMapIndex;

	DWORD m_dwMoveStartTime;
	DWORD m_dwMoveDuration;

	DWORD m_dwLastMoveTime;
	DWORD m_dwLastAttackTime;
	DWORD m_dwWalkStartTime;
	DWORD m_dwStopTime;

	bool m_bWalking;
	bool m_bNowWalking;
	bool m_bStaminaConsume;
	// End

	// Quickslot
public:
	void SyncQuickslot(BYTE bType, WORD wOldPos, WORD wNewPos);
	bool GetQuickslot(BYTE pos, TQuickslot** ppSlot);
	bool SetQuickslot(BYTE pos, TQuickslot& rSlot);
	bool DelQuickslot(BYTE pos);
	bool SwapQuickslot(BYTE a, BYTE b);
	void ChainQuickslotItem(LPITEM pItem, BYTE bType, WORD wOldPos);

protected:
	TQuickslot m_quickslot[QUICKSLOT_MAX_NUM];

#if defined(__LUCKY_BOX__)
public:
	void SetLuckyBoxSrcItem(LPITEM lpItem);
	void SendLuckyBoxInfo();
	void LuckyBoxRetry();
	void LuckyBoxReceive();
	int GetLuckyBoxPrice() const;
	bool IsLuckyBoxOpen() const;
	void ResetLuckyBoxData();

private:
	struct
	{
		DWORD dwSrcItemVNum;
		DWORD dwSrcItemID;
		WORD wSrcSlotIndex;
		BYTE bTryCount;
		DWORD dwItemVNum;
		BYTE bItemCount;
	} m_sLuckyBox;
#endif

	////////////////////////////////////////////////////////////////////////////////////////
	// Affect
public:
	void StartAffectEvent();
	void ClearAffect(bool bSave = false);
	void ComputeAffect(CAffect* pkAff, bool bAdd);
	bool AddAffect(DWORD dwType, WORD wApplyOn, long lApplyValue, DWORD dwFlag, long lDuration, long lSPCost, bool bOverride, bool IsCube = false);
	void RefreshAffect();
	bool RemoveAffect(DWORD dwType);
#if defined(__SOUL_SYSTEM__)
	void RemoveAffect(DWORD dwType, WORD wApplyType);
#endif
	bool IsAffectFlag(DWORD dwAff) const;

	bool UpdateAffect(); // called from EVENT
	int ProcessAffect();

	void LoadAffect(DWORD dwCount, TPacketAffectElement* pElements);
	void SaveAffect();

	struct load_affect_login_event_info
	{
		DWORD pid;
		DWORD count;
		char* data;

		load_affect_login_event_info()
			: pid(0)
			, count(0)
			, data(0)
		{
		}
	};

	load_affect_login_event_info* affectInfo;

public:
	// Affect loading
	bool IsLoadedAffect() const { return m_bIsLoadedAffect; }

	bool IsGoodAffect(const DWORD& dwAffectType) const noexcept;

	void RemoveGoodAffect();
	void RemoveBadAffect();

	CAffect* FindAffect(DWORD dwType, WORD wApply = APPLY_NONE) const;
	const AffectContainerList& GetAffectContainer() const { return m_list_pkAffect; }
	bool RemoveAffect(CAffect* pkAff, bool single = true);

	void SetAffectStack(CAffect* pkAff, BYTE value);
	BYTE GetAffectStack(CAffect* pkAff);
	void ClearAffectStack(CAffect* pkAff);

	AffectStackMap m_map_affectStack;

protected:
	bool m_bIsLoadedAffect;
	TAffectFlag m_afAffectFlag;
	AffectContainerList m_list_pkAffect;

public:
	// PARTY_JOIN_BUG_FIX
	void SetParty(LPPARTY pkParty);
	LPPARTY GetParty() const { return m_pkParty; }

	bool RequestToParty(LPCHARACTER leader);
	void DenyToParty(LPCHARACTER member);
	void AcceptToParty(LPCHARACTER member);

	void PartyInvite(LPCHARACTER pchInvitee);
	void PartyInviteAccept(LPCHARACTER pchInvitee);
	void PartyInviteDeny(DWORD dwPID);

	bool BuildUpdatePartyPacket(TPacketGCPartyUpdate& out);
	int GetLeadershipSkillLevel() const;
#if defined(__PARTY_PROFICY__)
	int GetRoleProficiencySkillLevel() const;
#endif
#if defined(__PARTY_INSIGHT__)
	int GetInSightSkillLevel() const;
#endif
#if defined(__CONQUEROR_LEVEL__)
	int GetHitSkillLevel() const;
#endif

	bool CanSummon(int iLeaderShip);

	void SetPartyRequestEvent(LPEVENT pkEvent) { m_pkPartyRequestEvent = pkEvent; }

protected:
	void PartyJoin(LPCHARACTER pkLeader);

	enum PartyJoinErrCode
	{
		PERR_NONE = 0,
		PERR_SERVER,
		PERR_DUNGEON,
		PERR_OBSERVER,
		PERR_LVBOUNDARY,
		PERR_LOWLEVEL,
		PERR_HILEVEL,
		PERR_ALREADYJOIN,
		PERR_PARTYISFULL,
		PERR_SEPARATOR, 
		PERR_DIFFEMPIRE,
		PERR_MAX
	};

	static PartyJoinErrCode IsPartyJoinableCondition(const LPCHARACTER pchLeader, const LPCHARACTER pchGuest);
	static PartyJoinErrCode IsPartyJoinableMutableCondition(const LPCHARACTER pchLeader, const LPCHARACTER pchGuest);

	LPPARTY m_pkParty;
	DWORD m_dwLastDeadTime;
	LPEVENT m_pkPartyRequestEvent;

	typedef std::map<DWORD, LPEVENT> EventMap;
	EventMap m_PartyInviteEventMap;
	// END_OF_PARTY_JOIN_BUG_FIX

	////////////////////////////////////////////////////////////////////////////////////////
	// Dungeon
public:
	void SetDungeon(LPDUNGEON pkDungeon);
	LPDUNGEON GetDungeon() const { return m_pkDungeon; }
	LPDUNGEON GetDungeonForce() const;
protected:
	LPDUNGEON m_pkDungeon;
	int m_iEventAttr;

	////////////////////////////////////////////////////////////////////////////////////////
	// Guild
public:
	void SetGuild(CGuild* pGuild);
	CGuild* GetGuild() const { return m_pGuild; }

	void SetWarMap(CWarMap* pWarMap);
	CWarMap* GetWarMap() const { return m_pWarMap; }

protected:
	CGuild* m_pGuild;
	DWORD m_dwUnderGuildWarInfoMessageTime;
	CWarMap* m_pWarMap;

	////////////////////////////////////////////////////////////////////////////////////////
	// Item related
public:
	bool CanHandleItem(bool bSkipRefineCheck = false, bool bSkipObserver = false);

	bool IsItemLoaded() const { return m_bItemLoaded; }
	void SetItemLoaded() { m_bItemLoaded = true; }

	void ClearItem();

#if defined(__SORT_INVENTORY_ITEMS__)
	void SortInventoryItems();
	void SetSortInventoryPulse(int pulse) { m_sortInventoryPulse = pulse; }
	int GetSortInventoryPulse() { return m_sortInventoryPulse; }
#if defined(__SPECIAL_INVENTORY_SYSTEM__)
	void SortSpecialInventoryItems(BYTE type);
	void SetSortSpecialInventoryPulse(int pulse) { m_sortSpecialInventoryPulse = pulse; }
	int GetSortSpecialInventoryPulse() { return m_sortSpecialInventoryPulse; }
#endif
#endif

#if defined(__WJ_PICKUP_ITEM_EFFECT__)
	void SetItem(TItemPos Cell, LPITEM item, bool isHighLight = false);
#else
	void SetItem(TItemPos Cell, LPITEM item);
#endif

	LPITEM GetItem(TItemPos Cell) const;
	LPITEM GetInventoryItem(WORD wCell) const;
	LPITEM GetDragonSoulItem(const WORD& wCell) const;
#if defined(__GROWTH_PET_SYSTEM__)
	LPITEM GetInventoryFeedItem(uint16_t wCell) const;
#endif
#if defined(__SPECIAL_INVENTORY_SYSTEM__)
	LPITEM GetSkillBookInventoryItem(WORD wCell) const;
	LPITEM GetUpgradeItemsInventoryItem(WORD wCell) const;
	LPITEM GetStoneInventoryItem(WORD wCell) const;
	LPITEM GetGiftBoxInventoryItem(WORD wCell) const;
#endif

	bool IsEmptyItemGrid(TItemPos Cell, BYTE size, int iExceptionCell = -1) const;
	bool IsEmptyItemGridSpecial(TItemPos Cell, BYTE bSize, int iExceptionCell, std::vector<WORD>& vec) const;

	void SetWear(UINT bCell, LPITEM item);
	LPITEM GetWear(UINT bCell) const;

	// MYSHOP_PRICE_LIST
	void UseSilkBotary(void);
#if defined(__MYSHOP_DECO__)
	void UseDecoBundle(void);
#endif
	void UseSilkBotaryReal(const TPacketMyshopPricelistHeader* p);
	// END_OF_MYSHOP_PRICE_LIST

	bool UseItemEx(LPITEM item, TItemPos DestCell);
	bool UseItem(TItemPos Cell, TItemPos DestCell = NPOS);

	// ADD_REFINE_BUILDING
	bool IsRefineThroughGuild() const;
	CGuild* GetRefineGuild() const;
	int ComputeRefineFee(int iCost, int iMultiply = 5) const;
	void PayRefineFee(int iTotalMoney);
	void SetRefineNPC(LPCHARACTER ch);
	// END_OF_ADD_REFINE_BUILDING

	bool RefineItem(LPITEM pkItem, LPITEM pkTarget);
	// DETACH_METIN_REFACTORING
	bool DetachMetin(LPITEM pkItem, LPITEM pkTarget);
	// END_OF_DETACH_METIN_REFACTORING
	bool DropItem(TItemPos Cell, WORD wCount = 0);
#if defined(__NEW_DROP_DIALOG__)
	bool RemoveItem(TItemPos Cell);
#endif
	bool GiveRecallItem(LPITEM item);
	void ProcessRecallItem(LPITEM item);

	// void PotionPacket(int iPotionType);
	void EffectPacket(int enumEffectType);
	void SpecificEffectPacket(const char filename[128]);

	// ADD_MONSTER_REFINE
	bool DoRefine(LPITEM item, bool bMoneyOnly = false);
	// END_OF_ADD_MONSTER_REFINE

	bool DoRefineWithScroll(LPITEM item);
	bool RefineInformation(BYTE bCell, BYTE bType, int iAdditionalCell = -1);

	void SetRefineMode(int iAdditionalCell = -1);
	void ClearRefineMode();
	bool IsRefineWindowOpen() noexcept { return m_bUnderRefine ? true : false; };

	bool GiveItem(LPCHARACTER victim, TItemPos Cell);
	bool CanReceiveItem(LPCHARACTER from, LPITEM item) const;
	void ReceiveItem(LPCHARACTER from, LPITEM item);
	//bool GiveItemFromSpecialItemGroup(DWORD dwGroupNum, std::vector<DWORD>& dwItemVnums,
	//	std::vector<DWORD>& dwItemCounts, std::vector<LPITEM>& item_gets, int& count);
	bool GiveItemFromSpecialItemGroup(DWORD dwGroupNum);

	bool MoveItem(TItemPos pos, TItemPos change_pos, WORD num);
	bool PickupItem(DWORD vid);
	bool EquipItem(LPITEM item, int iCandidateCell = -1);
	bool UnequipItem(LPITEM item);
	bool CanEquipNow(const LPITEM item, const TItemPos& srcCell = NPOS, const TItemPos& destCell = NPOS);

	bool CanUnequipNow(const LPITEM item, const TItemPos& srcCell = NPOS, const TItemPos& destCell = NPOS);
	// bool CanUnequipNow(const LPITEM item, const TItemPos& swapCell = NPOS);

	bool SwapItem(UINT bCell, UINT bDestCell);
#if defined(__WJ_PICKUP_ITEM_EFFECT__)
	LPITEM AutoGiveItem(DWORD dwItemVnum, WORD wCount = 1, int iRarePct = -1, bool bMsg = true, bool isHighLight = false);
	void AutoGiveItem(LPITEM item, bool longOwnerShip = false, bool isHighLight = false);
#else
	LPITEM AutoGiveItem(DWORD dwItemVnum, WORD wCount = 1, int iRarePct = -1, bool bMsg = true);
	void AutoGiveItem(LPITEM item, bool longOwnerShip = false);
#endif

	int GetEmptyInventory(BYTE size) const;
	int GetEmptyInventoryCount(BYTE size) const;
	int GetEmptyDragonSoulInventory(LPITEM pItem) const;
	int GetEmptyDragonSoulInventoryWithExceptions(LPITEM pItem, std::vector<WORD>& vec /*= -1*/) const;
#if defined(__SPECIAL_INVENTORY_SYSTEM__)
	int GetEmptySkillBookInventory(BYTE size) const;
	int GetEmptyUpgradeItemsInventory(BYTE size) const;
	int GetEmptyStoneInventory(BYTE size) const;
	int GetEmptyGiftBoxInventory(BYTE size) const;
#endif
	void CopyDragonSoulItemGrid(std::vector<WORD>& vDragonSoulItemGrid) const;

	int CountEmptyInventory() const;

#if defined(__CUBE_RENEWAL__) && defined(__SET_ITEM__)
	int CountSpecifyItem(DWORD vnum, int iExceptionCell = -1, bool bIgnoreSetValue = false) const;
	void RemoveSpecifyItem(DWORD vnum, DWORD count = 1, int iExceptionCell = -1, bool bIgnoreSetValue = false);
#else
	int CountSpecifyItem(DWORD vnum, int iExceptionCell = -1) const;
	void RemoveSpecifyItem(DWORD vnum, DWORD count = 1, int iExceptionCell = -1);
#endif

#if defined(__GROWTH_PET_SYSTEM__)
	int CountSpecifyPetFeedItem(uint32_t vnum, int iExceptionCell = -1) const;
	void RemoveSpecifyPetFeedItem(uint32_t vnum, uint32_t count = 1, int iExceptionCell = -1);
#endif

#if defined(__CUBE_RENEWAL__) && defined(__SET_ITEM__)
	LPITEM FindSpecifyItem(DWORD vnum, bool bIgnoreSetValue = false) const;
#else
	LPITEM FindSpecifyItem(DWORD vnum) const;
#endif
	LPITEM FindItemByID(DWORD id) const;

	int CountSpecifyTypeItem(BYTE type) const;
	void RemoveSpecifyTypeItem(BYTE type, int count = 1);

	bool IsEquipUniqueItem(DWORD dwItemVnum) const;

	// CHECK_UNIQUE_GROUP
	bool IsEquipUniqueGroup(DWORD dwGroupVnum) const;
	// END_OF_CHECK_UNIQUE_GROUP

	void SendEquipment(LPCHARACTER ch);
	// End of Item

protected:
#if defined(__CHEQUE_SYSTEM__)
	void SendMyShopPriceListCmd(DWORD dwItemVnum, DWORD dwItemPrice, DWORD dwItemPriceCheque);
#else
	void SendMyShopPriceListCmd(DWORD dwItemVnum, DWORD dwItemPrice);
#endif

	bool m_bNoOpenedShop;

	bool m_bItemLoaded;
	int m_iRefineAdditionalCell;

public:
	bool IsUnderRefine() const { return m_bUnderRefine; }
	void SetUnderRefine(bool bState) { m_bUnderRefine = bState; }
protected:
	bool m_bUnderRefine;
	DWORD m_dwRefineNPCVID;

#if defined(__SORT_INVENTORY_ITEMS__)
	int m_sortInventoryPulse;
#endif
#if defined(__SPECIAL_INVENTORY_SYSTEM__)
	int m_sortSpecialInventoryPulse;
#endif
	int m_sortSafeboxPulse;

public:
	////////////////////////////////////////////////////////////////////////////////////////
	// Money related
	long long GetGold() const { return m_points.gold; }
	void SetGold(long long gold) { m_points.gold = gold; }
	bool DropGold(INT gold);
	long long GetAllowedGold() const;
	void GiveGold(long long llAmount);
	// End of Money

#if defined(__CHEQUE_SYSTEM__)
	////////////////////////////////////////////////////////////////////////////////////////
	// Cheque related
	INT GetCheque() const { return m_points.cheque; }
	void SetCheque(INT cheque) { m_points.cheque = cheque; }
	bool DropCheque(INT cheque);
	void GiveCheque(INT iAmount);
	// End of Cheque
#endif

#if defined(__GEM_SYSTEM__)
	////////////////////////////////////////////////////////////////////////////////////////
	// Gem related
	INT GetGem() const noexcept { return m_points.gem; }
	void SetGem(INT gem) noexcept { m_points.gem = gem; }
	// End of Gem
#endif

#if defined(__EXTEND_INVEN_SYSTEM__)
	////////////////////////////////////////////////////////////////////////////////////////
	// Inventory related
	INT InventoryPoint() const { return m_points.inventory; }
	INT InventorySize() const { return INVENTORY_OPEN_PAGE_SIZE + (INVENTORY_WIDTH*InventoryPoint()); }
	void SetInventoryPoint(INT inventory) { m_points.inventory = inventory; }
	bool Update_Inven();
	// End of Inventory
#endif

	////////////////////////////////////////////////////////////////////////////////////////
	// Shop related
public:
	void SetShop(LPSHOP pkShop);
	LPSHOP GetShop() const { return m_pkShop; }
	void ShopPacket(BYTE bSubHeader);

	void SetShopOwner(LPCHARACTER ch) { m_pkChrShopOwner = ch; }
	LPCHARACTER GetShopOwner() const { return m_pkChrShopOwner; }

	void OpenMyShop(const char* c_pszSign, TShopItemTable* pTable, WORD wItemCount);
	LPSHOP GetMyShop() const { return m_pkMyShop; }
	void CloseMyShop();

protected:
	LPSHOP m_pkShop;
	LPSHOP m_pkMyShop;
	std::string m_stShopSign;
	LPCHARACTER m_pkChrShopOwner;
	// End of shop

#if defined(__GEM_SYSTEM__)
public:
	BYTE GetGemShopOpenSlotCount() noexcept;
	BYTE GetGemShopOpenSlotItemCount(BYTE slot_count);
	void OpenGemShop(bool bAllSlotUnlocked = false);
	void RefreshGemShop();
	void OpenGemShopFirstTime();
	void RefreshGemShopItems();
	void RefreshGemShopWithItem();
	void GemShopBuy(BYTE bPos);
	void GemShopAdd();
	bool CreateGem(int glimmerstone_count, LPITEM metinstone_item, unsigned long long cost, BYTE pct);

	int GetGemNextRefresh() const noexcept { return m_dwGemNextRefresh; }
	void SetGemNextRefresh(int next_time) noexcept { m_dwGemNextRefresh = next_time; }

protected:
	TPlayerGemItems* m_gemItems{ nullptr };

private:
	int m_dwGemNextRefresh{ 0 };
	bool m_bGemShopAllSlotUnlocked{ false };
#endif

#if defined(__GROWTH_PET_SYSTEM__)
protected:
	std::unordered_map<uint32_t, TGrowthPetInfo> m_GrowthPetInfo;

public:
	std::vector<TGrowthPetInfo> GetPetList() const;
	void SetGrowthPetInfo(TGrowthPetInfo petInfo);
	void SendGrowthPetInfoPacket();
#endif

	////////////////////////////////////////////////////////////////////////////////////////
	// Exchange related
public:
	bool ExchangeStart(LPCHARACTER victim);
	void SetExchange(CExchange* pkExchange);
	CExchange* GetExchange() const { return m_pkExchange; }

protected:
	CExchange* m_pkExchange;
	// End of Exchange

public:
	void SetDamage(int iDmg) { iDamage = iDmg; }
	int GetDamage() { return iDamage; }

private:
	int iDamage;

	////////////////////////////////////////////////////////////////////////////////////////
	// Battle
public:
	struct TBattleInfo
	{
		int iTotalDamage;
		int iAggro;

		TBattleInfo(int iTot, int iAggr)
			: iTotalDamage(iTot), iAggro(iAggr)
		{}
	};
	typedef std::map<VID, TBattleInfo> TDamageMap;

	typedef struct SAttackLog
	{
		DWORD dwVID;
		DWORD dwTime;
	} AttackLog;

	bool Damage(LPCHARACTER pAttacker, int dam, EDamageType type = EDamageType::DAMAGE_TYPE_NORMAL);
	bool __Profile__Damage(LPCHARACTER pAttacker, int dam, EDamageType type = EDamageType::DAMAGE_TYPE_NORMAL);
	void DeathPenalty(BYTE bExpLossPercent);
	void ReviveInvisible(int iDur);

	bool Attack(LPCHARACTER pkVictim, BYTE bType = 0);
	bool IsAlive() const { return m_pointsInstant.position == POS_DEAD ? false : true; }
	bool CanFight() const;

	bool CanBeginFight() const;
	void BeginFight(LPCHARACTER pkVictim);

	bool CounterAttack(LPCHARACTER pkChr);

	bool IsStun() const;
	void Stun(bool bImmediate = false);
	bool IsDead() const;
	void Dead(LPCHARACTER pkKiller = NULL, bool bImmediateDead = false);
	void RewardlessDead();

	void SetNoRewardFlag() { SET_BIT(m_pointsInstant.instant_flag, INSTANT_FLAG_NO_REWARD); }
	void RemoveNoRewardFlag() { REMOVE_BIT(m_pointsInstant.instant_flag, INSTANT_FLAG_NO_REWARD); }
	bool HasNoRewardFlag() const { return IS_SET(m_pointsInstant.instant_flag, INSTANT_FLAG_NO_REWARD); }

	void Reward(bool bItemDrop);
	void RewardGold(LPCHARACTER pkAttacker);

	bool Shoot(BYTE bType);
	void FlyTarget(DWORD dwTargetVID, long x, long y, BYTE bHeader);

	void ForgetMyAttacker();
	void AggregateMonster();
	void AttractRanger();
	void PullMonster();

	int GetArrowAndBow(LPITEM* ppkBow, LPITEM* ppkArrow, int iArrowCount = 1);
	void UseArrow(LPITEM pkArrow, DWORD dwArrowCount);

	void AttackedByPoison(LPCHARACTER pkAttacker);
	void RemovePoison();

	void AttackedByBleeding(LPCHARACTER pkAttacker);
	void RemoveBleeding();

	void AttackedByFire(LPCHARACTER pkAttacker, int amount, int count);
	void RemoveFire();

	void UpdateAlignment(int iAmount);
	int GetAlignment() const;

	int GetRealAlignment() const;
	void ShowAlignment(bool bShow);

	void SetKillerMode(bool bOn);
	bool IsKillerMode() const;
	void UpdateKillerMode();

	BYTE GetPKMode() const;
	void SetPKMode(BYTE bPKMode);

	void ItemDropPenalty(LPCHARACTER pkKiller);

	void UpdateAggrPoint(LPCHARACTER ch, EDamageType type, int dam);

#if defined(__GROWTH_PET_SYSTEM__)
	bool CanAttack() { return FindAffect(AFFECT_IMPOSSIBLE_ATTACK) ? false : true; };
#endif

	////////////////////////////////////////////////////////////////////////////////////////
	// HACK
public:
	void SetComboSequence(BYTE seq);
	BYTE GetComboSequence() const;

	void SetLastComboTime(DWORD time);
	DWORD GetLastComboTime() const;

	int GetValidComboInterval() const;
	void SetValidComboInterval(int interval);

	BYTE GetComboIndex() const;

	void IncreaseComboHackCount(int k = 1);
	void ResetComboHackCount();
	void SkipComboAttackByTime(int interval);
	DWORD GetSkipComboAttackByTime() const;

protected:
	BYTE m_bComboSequence;
	DWORD m_dwLastComboTime;
	int m_iValidComboInterval;
	BYTE m_bComboIndex;
	int m_iComboHackCount;
	DWORD m_dwSkipComboAttackByTime;

protected:
	void UpdateAggrPointEx(LPCHARACTER ch, EDamageType type, int dam, TBattleInfo& info);
	void ChangeVictimByAggro(int iNewAggro, LPCHARACTER pNewVictim);

	DWORD m_dwFlyTargetID;
	std::vector<DWORD> m_vec_dwFlyTargets;
	TDamageMap m_map_kDamage;
	//AttackLog m_kAttackLog;
	DWORD m_dwKillerPID;

	int m_iAlignment; // Lawful / Chaotic value -200000 ~ 200000
	int m_iRealAlignment;
	int m_iKillerModePulse;
	BYTE m_bPKMode;

	// Aggro
	DWORD m_dwLastVictimSetTime;
	int m_iMaxAggro;
	// End of Battle

	// Stone
public:
	void SetStone(LPCHARACTER pkChrStone);
	void ClearStone();
	void DetermineDropMetinStone();
	DWORD GetDropMetinStoneVnum() const { return m_dwDropMetinStone; }
	BYTE GetDropMetinStonePct() const { return m_bDropMetinStonePct; }

protected:
	LPCHARACTER m_pkChrStone;
	CHARACTER_SET m_set_pkChrSpawnedBy;
	DWORD m_dwDropMetinStone;
	BYTE m_bDropMetinStonePct;
	// End of Stone

public:
	enum
	{
		SKILL_UP_BY_POINT,
		SKILL_UP_BY_BOOK,
		SKILL_UP_BY_TRAIN,

		// ADD_GRANDMASTER_SKILL
		SKILL_UP_BY_QUEST,
		// END_OF_ADD_GRANDMASTER_SKILL
	};

	void SkillLevelPacket();
#if defined(__7AND8TH_SKILLS__)
	bool SkillCanUp(DWORD dwVnum);
#endif
#if defined(__CONQUEROR_LEVEL__)
	bool Is9ThSkill(DWORD dwSkillVnum);
#endif
	void SkillLevelUp(DWORD dwVnum, BYTE bMethod = SKILL_UP_BY_POINT);
	bool SkillLevelDown(DWORD dwVnum);
	// ADD_GRANDMASTER_SKILL
	bool UseSkill(DWORD dwVnum, LPCHARACTER pkVictim, bool bUseGrandMaster = true);
	void ResetSkill();
#if defined(__SKILL_COOLTIME_UPDATE__)
	void ResetSkillCoolTimes();
#endif
	void SetSkillLevel(DWORD dwVnum, BYTE bLev);
	int GetUsedSkillMasterType(DWORD dwVnum);

	bool IsLearnableSkill(DWORD dwSkillVnum) const;
	// END_OF_ADD_GRANDMASTER_SKILL

	bool CheckSkillHitCount(const BYTE SkillID, const VID dwTargetVID);
	bool CanUseSkill(DWORD dwSkillVnum) const;
	bool IsUsableSkillMotion(DWORD dwMotionIndex) const;
	int GetSkillLevel(DWORD dwVnum) const;
	int GetSkillMasterType(DWORD dwVnum) const;
	int GetSkillPower(DWORD dwVnum, BYTE bLevel = 0) const;

	time_t GetSkillNextReadTime(DWORD dwVnum) const;
	void SetSkillNextReadTime(DWORD dwVnum, time_t time);
	void SkillLearnWaitMoreTimeMessage(DWORD dwVnum);

	void ComputePassiveSkill(DWORD dwVnum);
	int ComputeSkill(DWORD dwVnum, LPCHARACTER pkVictim, BYTE bSkillLevel = 0);
#if defined(__SKILL_FLAG_PARTY__)
	int ComputeSkillParty(DWORD dwVnum, LPCHARACTER pkVictim, BYTE bSkillLevel = 0);
#endif
	int ComputeSkillAtPosition(DWORD dwVnum, const PIXEL_POSITION& posTarget, BYTE bSkillLevel = 0);
	void ComputeSkillPoints();

	void SetSkillGroup(BYTE bSkillGroup);
	BYTE GetSkillGroup() const { return m_points.skill_group; }

	int ComputeCooltime(int time);

	void GiveRandomSkillBook();
	/* Removed
	void GiveSkillBook(DWORD dwSkillVnum, WORD wCount); */
	void DisableCooltime();
	bool LearnSkillByBook(DWORD dwSkillVnum, BYTE bProb = 0);
	bool LearnGrandMasterSkill(DWORD dwSkillVnum);

private:
	bool m_bDisableCooltime;
	DWORD m_dwLastSkillTime;
	// End of Skill

	// MOB_SKILL
public:
	bool HasMobSkill() const;
	size_t CountMobSkill() const;
	const TMobSkillInfo* GetMobSkill(unsigned int idx) const;
	bool CanUseMobSkill(unsigned int idx) const;
	bool UseMobSkill(unsigned int idx);
	void ResetMobSkillCooltime();
protected:
	DWORD m_adwMobSkillCooltime[MOB_SKILL_MAX_NUM];
	// END_OF_MOB_SKILL

	// for SKILL_MUYEONG
public:
	void StartMuyeongEvent();
	void StopMuyeongEvent();

#if defined(__9TH_SKILL__)
	void StartCheonunEvent(long lApplyValue);
	void StopCheonunEvent();
#endif

#if defined(__ATTR_6TH_7TH__)
	// Timer running when an item have hit buff element bonus
	void StartHitBuffElementEvent();
	void StopHitBuffElementEvent();
#endif

private:
	LPEVENT m_pkMuyeongEvent;
#if defined(__9TH_SKILL__)
	LPEVENT m_pkCheonunEvent;
#endif
#if defined(__ATTR_6TH_7TH__)
	LPEVENT m_pkHitBuffElementEvent;
#endif

	// for SKILL_CHAIN lighting
public:
	int GetChainLightningIndex() const { return m_iChainLightingIndex; }
	void IncChainLightningIndex() { ++m_iChainLightingIndex; }
	void AddChainLightningExcept(LPCHARACTER ch) { m_setExceptChainLighting.insert(ch); }
	void ResetChainLightningIndex() { m_iChainLightingIndex = 0; m_setExceptChainLighting.clear(); }
	int GetChainLightningMaxCount() const;
	const CHARACTER_SET& GetChainLightingExcept() const { return m_setExceptChainLighting; }

private:
	int m_iChainLightingIndex;
	CHARACTER_SET m_setExceptChainLighting;

	// for SKILL_EUNHYUNG
public:
	void SetAffectedEunhyung();
	void ClearAffectedEunhyung() { m_dwAffectedEunhyungLevel = 0; }
	bool GetAffectedEunhyung() const { return m_dwAffectedEunhyungLevel; }

private:
	DWORD m_dwAffectedEunhyungLevel;

	//
	// Skill levels
	//
protected:
	TPlayerSkill* m_pSkillLevels;
	boost::unordered_map<BYTE, int> m_SkillDamageBonus;
	std::map<int, TSkillUseInfo> m_SkillUseInfo;

	////////////////////////////////////////////////////////////////////////////////////////
	// AI related
public:
	void AssignTriggers(const TMobTable* table);
	LPCHARACTER GetVictim() const;
	void SetVictim(LPCHARACTER pkVictim);
	LPCHARACTER GetNearestVictim(LPCHARACTER pkChr);
	LPCHARACTER GetProtege() const;

	bool Follow(LPCHARACTER pkChr, float fMinimumDistance = 150.0f);
	bool Return();
	bool IsGuardNPC() const;
	bool IsChangeAttackPosition(LPCHARACTER target) const;
	void ResetChangeAttackPositionTime() { m_dwLastChangeAttackPositionTime = get_dword_time() - AI_CHANGE_ATTACK_POISITION_TIME_NEAR; }
	void SetChangeAttackPositionTime() { m_dwLastChangeAttackPositionTime = get_dword_time(); }

	bool OnIdle();

	void OnAttack(LPCHARACTER pkChrAttacker);
	void OnClick(LPCHARACTER pkChrCauser);

	VID m_kVIDVictim;

protected:
	DWORD m_dwLastChangeAttackPositionTime;
	CTrigger m_triggerOnClick;
	// End of AI

	////////////////////////////////////////////////////////////////////////////////////////
	// Target
protected:
	LPCHARACTER m_pkChrTarget;
	CHARACTER_SET m_set_pkChrTargetedBy;

public:
	void SetTarget(LPCHARACTER pkChrTarget);
	void BroadcastTargetPacket();
	void ClearTarget();
	void CheckTarget();
	LPCHARACTER GetTarget() const { return m_pkChrTarget; }

	////////////////////////////////////////////////////////////////////////////////////////
	// Safebox
public:
	int GetSafeboxSize() const;
	void QuerySafeboxSize();
	void SetSafeboxSize(int size);

	CSafebox* GetSafebox() const;
	void LoadSafebox(int iSize, DWORD dwGold, int iItemCount, TPlayerItem* pItems);
	void ChangeSafeboxSize(BYTE bSize);
	void CloseSafebox();

	void ReqSafeboxLoad(const char* pszPassword);
	void CancelSafeboxLoad(void) { m_bOpeningSafebox = false; }

	void SetMallLoadTime(int t) { m_iMallLoadTime = t; }
	int GetMallLoadTime() const { return m_iMallLoadTime; }

	CSafebox* GetMall() const;
#if defined(__EXTEND_MALLBOX__)
	void LoadMall(int iSize, int iItemCount, TPlayerItem* pItems);
#else
	void LoadMall(int iItemCount, TPlayerItem* pItems);
#endif
	void CloseMall();

	void SetSafeboxOpenPosition();
	float GetDistanceFromSafeboxOpen() const;

protected:
	CSafebox* m_pkSafebox;
	int m_iSafeboxSize;
	int m_iSafeboxLoadTime;
	bool m_bOpeningSafebox;

	CSafebox* m_pkMall;
	int m_iMallLoadTime;

	PIXEL_POSITION m_posSafeboxOpen;

	////////////////////////////////////////////////////////////////////////////////////////

	////////////////////////////////////////////////////////////////////////////////////////
	// Mounting
public:
	void UnMount(bool bUnequipItem = false);
	void MountVnum(DWORD vnum);
	DWORD GetMountVnum() const { return m_dwMountVnum; }
	DWORD GetLastMountTime() const { return m_dwMountTime; }

	bool CanUseHorseSkill();

	// Horse
	virtual void SetHorseLevel(int iLevel);

	virtual bool StartRiding();
	virtual bool StopRiding();

	virtual DWORD GetMyHorseVnum() const;

	virtual void HorseDie();
	virtual bool ReviveHorse();

	virtual void SendHorseInfo();
	virtual void ClearHorseInfo();

	void HorseSummon(bool bSummon, bool bFromFar = false, DWORD dwVnum = 0, const char* name = 0);

	LPCHARACTER GetHorse() const { return m_chHorse; }
	LPCHARACTER GetRider() const; // rider on horse
	void SetRider(LPCHARACTER ch);

	bool IsRiding() const;

#if defined(__PET_SYSTEM__)
public:
	CPetSystem* GetPetSystem() { return m_petSystem; }

protected:
	CPetSystem* m_petSystem;
#endif

#if defined(USE_PET_SEAL_ON_LOGIN)
public:
	void EnterPet();
	bool SummonPetFromItem(LPITEM item);
	void AddLoadedPetItems(DWORD itemID) { m_loadedPetItems.emplace(itemID); }
	std::unordered_set<DWORD>& GetLoadedPetItems() { return m_loadedPetItems; }

protected:
	std::unordered_set<DWORD> m_loadedPetItems;
#endif

#if defined(__GROWTH_PET_SYSTEM__)
public:
	CGrowthPetSystem* GetGrowthPetSystem() noexcept { return m_GrowthPetSystem; }
protected:
	CGrowthPetSystem* m_GrowthPetSystem;
#endif

#if defined(__PREMIUM_PRIVATE_SHOP__)
private:
	LPPRIVATE_SHOP m_pPrivateShop;
	LPPRIVATE_SHOP m_pMyPrivateShop;
	DWORD m_dwPrivateShopOwner;
	TPrivateShop m_privateShopTable;
	bool m_bIsEditingPrivateShop;
	BYTE m_bShopSearchMode;

	time_t m_tLastPrivateShopModify;
	time_t m_tLastPrivateShopWithdraw;
	time_t m_tLastPrivateShopClose;
	time_t m_tLastPrivateShopBuy;
	time_t m_tLastPrivateShopSearch;
	time_t m_tLastPrivateShopStateChange;
	time_t m_tLastPrivateShopBuild;

	std::vector<TPlayerPrivateShopItem> m_vec_privateShopItem;

public:
	bool BuildPrivateShop(const char* c_szTitle, DWORD dwPolyVnum, BYTE bTitleType, BYTE bPageCount, WORD wItemCount, TPrivateShopItem* pShopItemTable);
	void ClosePrivateShop();

	void SetViewingPrivateShop(LPPRIVATE_SHOP pShop) { m_pPrivateShop = pShop; }
	LPPRIVATE_SHOP GetViewingPrivateShop() const { return m_pPrivateShop; }

	void SetMyPrivateShop(LPPRIVATE_SHOP pShop) { m_pMyPrivateShop = pShop; }
	LPPRIVATE_SHOP GetMyPrivateShop() const { return m_pMyPrivateShop; }

	void SetPrivateShopOwner(DWORD dwPID) { m_dwPrivateShopOwner = dwPID; }
	DWORD GetPrivateShopOwner() { return m_dwPrivateShopOwner; }

	void SetPrivateShopTable(const TPrivateShop& rPrivateShopTable);
	TPrivateShop* GetPrivateShopTable() { return &m_privateShopTable; }
	bool IsPrivateShopOwner() { return m_privateShopTable.dwOwner != 0; }
	bool CanModifyPrivateShop() { return m_privateShopTable.bState == STATE_MODIFY; }

	void SetEditingPrivateShop(bool bEditingPrivateShop) { m_bIsEditingPrivateShop = bEditingPrivateShop; }
	bool IsEditingPrivateShop() const { return m_bIsEditingPrivateShop; }
	void OpenPrivateShopPanel();
	void ClosePrivateShopPanel(bool bSendClient = false);

	void OpenShopSearch(BYTE bMode);
	void CloseShopSearch();
	bool IsShopSearch() const { return m_bShopSearchMode != MODE_NONE; }
	BYTE GetShopSearchMode() { return m_bShopSearchMode; }

	long long GetPrivateShopTotalGold();
	DWORD GetPrivateShopTotalCheque();

	void SetPrivateShopItem(const TPlayerPrivateShopItem& c_rPrivateShopItem);
	bool RemovePrivateShopItem(WORD wPos);
	const TPlayerPrivateShopItem* GetPrivateShopItem(WORD wPos);
	WORD GetPrivateShopItemCount() { return m_vec_privateShopItem.size(); }

	void ChangePrivateShopItemPrice(WORD wPos, long long llGold, DWORD dwCheque);
	void ChangePrivateShopItemPos(WORD wPos, WORD wChangePos);
	void ChangePrivateShopTitle(const char* c_szTitle);
	void SaleUpdate(const TPlayerPrivateShopItem& c_rPrivateShopItem, const char* c_szCustomerName);
	void ItemExpireUpdate(WORD wPos);
	void SetPrivateShopState(BYTE bState, bool bIsMainPlayerPrivateShop);
	void WithdrawPrivateShop(long long llGold, DWORD dwCheque);
	void WarpToPrivateShop(long lAddr, WORD wPort);

	bool SetPremiumPrivateShopBonus(time_t tDuration);

	int GetLastPrivateShopModifyTime() const { return m_tLastPrivateShopModify; }
	void SetLastPrivateShopModifyTime() { m_tLastPrivateShopModify = thecore_pulse(); }

	int GetLastPrivateShopWithdrawTime() const { return m_tLastPrivateShopWithdraw; }
	void SetLastPrivateShopWithdrawTime() { m_tLastPrivateShopWithdraw = thecore_pulse(); }

	int GetLastPrivateShopCloseTime() const { return m_tLastPrivateShopClose; }
	void SetLastPrivateShopCloseTime() { m_tLastPrivateShopClose = thecore_pulse(); }

	int GetLastPrivateShopBuildTime() const { return m_tLastPrivateShopBuild; }
	void SetLastPrivateShopBuildTime() { m_tLastPrivateShopBuild = thecore_pulse(); }

	int GetLastPrivateShopBuyTime() const { return m_tLastPrivateShopBuy; }
	void SetLastPrivateShopBuyTime() { m_tLastPrivateShopBuy = thecore_pulse(); }

	int GetLastPrivateShopSearchTime() const { return m_tLastPrivateShopSearch; }
	void SetLastPrivateShopSearchTime() { m_tLastPrivateShopSearch = thecore_pulse(); }

	int GetLastPrivateShopStateChangeTime() const { return m_tLastPrivateShopStateChange; }
	void SetLastPrivateShopStateChangeTime() { m_tLastPrivateShopStateChange = thecore_pulse(); }
#endif

protected:
	LPCHARACTER m_chHorse;
	LPCHARACTER m_chRider;

	DWORD m_dwMountVnum;
	DWORD m_dwMountTime;

	BYTE m_bSendHorseLevel;
	BYTE m_bSendHorseHealthGrade;
	BYTE m_bSendHorseStaminaGrade;

	////////////////////////////////////////////////////////////////////////////////////////
	// Detailed Log
public:
	void DetailLog() { m_bDetailLog = !m_bDetailLog; }
	void ToggleMonsterLog();
	void MonsterLog(const char* format, ...);

private:
	bool m_bDetailLog;
	bool m_bMonsterLog;

	////////////////////////////////////////////////////////////////////////////////////////
	// Empire
public:
	void SetEmpire(BYTE bEmpire);
	BYTE GetEmpire() const { return m_bEmpire; }

protected:
	BYTE m_bEmpire;

	////////////////////////////////////////////////////////////////////////////////////////
	// Regen
public:
	void SetRegen(LPREGEN pkRegen);

protected:
	PIXEL_POSITION m_posRegen;
	float m_fRegenAngle;
	LPREGEN m_pkRegen;
	size_t regen_id_; // to help dungeon regen identification
	// End of Regen

	////////////////////////////////////////////////////////////////////////////////////////
	// Resists & Proofs
public:
	bool CannotMoveByAffect() const;
	bool IsImmune(DWORD dwImmuneFlag);
	void SetImmuneFlag(DWORD dw) { m_pointsInstant.dwImmuneFlag = dw; }

protected:
	void ApplyMobAttribute(const TMobTable* table);
	// End of Resists & Proofs

	////////////////////////////////////////////////////////////////////////////////////////
	// QUEST
public:
	void SetQuestNPCID(DWORD vid);
	DWORD GetQuestNPCID() const { return m_dwQuestNPCVID; }
	LPCHARACTER GetQuestNPC() const;

	void SetQuestItemPtr(LPITEM item);
	void ClearQuestItemPtr();
	LPITEM GetQuestItemPtr() const;

	void SetQuestBy(DWORD dwQuestVnum) { m_dwQuestByVnum = dwQuestVnum; }
	DWORD GetQuestBy() const { return m_dwQuestByVnum; }

	int GetQuestFlag(const std::string& flag) const;
	void SetQuestFlag(const std::string& flag, int value);

	void ConfirmWithMsg(const char* szMsg, int iTimeout, DWORD dwRequestPID);

private:
	DWORD m_dwQuestNPCVID;
	DWORD m_dwQuestByVnum;
	DWORD m_dwQuestItemVID{};

	// Events
public:
	bool StartStateMachine(int iPulse = 1);
	void StopStateMachine();
	void UpdateStateMachine(DWORD dwPulse);
	void SetNextStatePulse(int iPulseNext);

	void UpdateCharacter(DWORD dwPulse);

protected:
	DWORD m_dwNextStatePulse;

	// Marriage
public:
	LPCHARACTER GetMarryPartner() const;
	void SetMarryPartner(LPCHARACTER ch);
	int GetMarriageBonus(DWORD dwItemVnum, bool bSum = true);

	bool IsWearingDress() const;

	void SetWeddingMap(marriage::WeddingMap* pMap);
	marriage::WeddingMap* GetWeddingMap() const { return m_pWeddingMap; }

private:
	marriage::WeddingMap* m_pWeddingMap;
	LPCHARACTER m_pkChrMarried;

	// Warp Character
public:
	void StartWarpNPCEvent();

public:
	void StartSaveEvent();
	void StartRecoveryEvent();
	void StartCheckSpeedHackEvent();
	void StartDestroyWhenIdleEvent();

	LPEVENT m_pkDeadEvent;
	LPEVENT m_pkStunEvent;
	LPEVENT m_pkSaveEvent;
	LPEVENT m_pkRecoveryEvent;
	LPEVENT m_pkTimedEvent;
	LPEVENT m_pkFishingEvent;
	LPEVENT m_pkAffectEvent;
	LPEVENT m_pkPoisonEvent;
	LPEVENT m_pkBleedingEvent;
	LPEVENT m_pkFireEvent;
	LPEVENT m_pkWarpNPCEvent;
	// DELAYED_WARP
	// END_DELAYED_WARP

	// MINING
	LPEVENT m_pkMiningEvent;
	// END_OF_MINING
	LPEVENT m_pkWarpEvent;
	LPEVENT m_pkCheckSpeedHackEvent;
	LPEVENT m_pkDestroyWhenIdleEvent;
	LPEVENT m_pkPetSystemUpdateEvent;

	bool IsWarping() const { return m_pkWarpEvent ? true : false; }

	bool m_bHasPoisoned;
	bool m_bHasBled;

	const CMob* m_pkMobData;
	CMobInstance* m_pkMobInst;

	MobSkillEventMap m_mapMobSkillEvent;

	friend struct FuncSplashDamage;
	friend struct FuncSplashAffect;
	friend struct RemoveInvisibleVictim;
	friend class CFuncShoot;

public:
	int GetPremiumRemainSeconds(BYTE bType) const;

private:
	int m_aiPremiumTimes[PREMIUM_MAX_NUM];

	// CHANGE_ITEM_ATTRIBUTES
	static const DWORD msc_dwDefaultChangeItemAttrCycle;
	static const char msc_szLastChangeItemAttrFlag[];
	static const char msc_szChangeItemAttrCycleFlag[];
	// END_OF_CHANGE_ITEM_ATTRIBUTES

	// PC_BANG_ITEM_ADD
private:
	bool m_isinPCBang;

public:
	bool SetPCBang(bool flag) { m_isinPCBang = flag; return m_isinPCBang; }
	bool IsPCBang() const { return m_isinPCBang; }
	// END_PC_BANG_ITEM_ADD

	// NEW_HAIR_STYLE_ADD
public:
	bool ItemProcess_Hair(LPITEM item, int iDestCell);
	// END_NEW_HAIR_STYLE_ADD

public:
	void ClearSkill();
	void ClearSubSkill();

	// RESET_ONE_SKILL
	bool ResetOneSkill(DWORD dwVnum);
	// END_RESET_ONE_SKILL

private:
	void SendDamagePacket(LPCHARACTER pAttacker, int Damage, BYTE DamageFlag);

	// ARENA
private:
	CArena* m_pArena;
	bool m_ArenaObserver;
	int m_nPotionLimit;

public:
	void SetArena(CArena* pArena) { m_pArena = pArena; }
	void SetArenaObserverMode(bool flag) { m_ArenaObserver = flag; }

	CArena* GetArena() const { return m_pArena; }
	bool GetArenaObserverMode() const { return m_ArenaObserver; }

	void SetPotionLimit(int count) { m_nPotionLimit = count; }
	int GetPotionLimit() const { return m_nPotionLimit; }
	// END_ARENA

	// PREVENT_TRADE_WINDOW
public:
	bool IsOpenSafebox() const { return m_isOpenSafebox ? true : false; }
	void SetOpenSafebox(bool b) { m_isOpenSafebox = b; }

	int GetSafeboxLoadTime() const { return m_iSafeboxLoadTime; }
	void SetSafeboxLoadTime() { m_iSafeboxLoadTime = thecore_pulse(); }

private:
	bool m_isOpenSafebox;
	// END_PREVENT_TRADE_WINDOW

public:
	int GetSkillPowerByLevel(int level, bool bMob = false) const;

	// PREVENT_REFINE_HACK
	int GetRefineTime() const { return m_iRefineTime; }
	void SetRefineTime() { m_iRefineTime = thecore_pulse(); }
	int m_iRefineTime;
	// END_PREVENT_REFINE_HACK

	// RESTRICT_USE_SEED_OR_MOONBOTTLE
	int GetUseSeedOrMoonBottleTime() const { return m_iSeedTime; }
	void SetUseSeedOrMoonBottleTime() { m_iSeedTime = thecore_pulse(); }
	int m_iSeedTime;
	// END_RESTRICT_USE_SEED_OR_MOONBOTTLE

	// PREVENT_PORTAL_AFTER_EXCHANGE
	int GetExchangeTime() const { return m_iExchangeTime; }
	void SetExchangeTime() { m_iExchangeTime = thecore_pulse(); }
	int m_iExchangeTime;
	// END_PREVENT_PORTAL_AFTER_EXCHANGE

	int m_iMyShopTime;
	int GetMyShopTime() const { return m_iMyShopTime; }
	void SetMyShopTime() { m_iMyShopTime = thecore_pulse(); }

#if defined(__MYSHOP_DECO__)
public:
	BYTE GetMyShopDecoType() const { return m_bMyShopDecoType; }
	void SetMyShopDecoType(BYTE bType) { m_bMyShopDecoType = bType; }

	DWORD GetMyShopDecoPolyVnum() const { return m_dwMyShopDecoPolyVnum; }
	void SetMyShopDecoPolyVnum(DWORD dwPolyVnum) { m_dwMyShopDecoPolyVnum = dwPolyVnum; }

	BYTE GetMyShopTabs() const { return m_bMyShopTabs; }
	void SetMyShopTabs(BYTE bTabs) { m_bMyShopTabs = bTabs; }

private:
	BYTE m_bMyShopDecoType;
	DWORD m_dwMyShopDecoPolyVnum;
	BYTE m_bMyShopTabs;

public:
#endif

	// PREVENT_TRADE_WINDOW
	bool PreventTradeWindow(int flags, bool except = false) const;
	// END_PREVENT_TRADE_WINDOW

	// Hack
	bool IsHack(bool bSendMsg = true, bool bCheckShopOwner = true, int limittime = g_nPortalLimitTime);

	// MONARCH
	BOOL IsMonarch() const;
	// END_MONARCH
	void Say(const std::string& s);

	enum MONARCH_COOLTIME
	{
		MC_HEAL = 10,
		MC_WARP = 60,
		MC_TRANSFER = 60,
		MC_TAX = (60 * 60 * 24 * 7),
		MC_SUMMON = (60 * 60),
	};

	enum MONARCH_INDEX
	{
		MI_HEAL = 0,
		MI_WARP,
		MI_TRANSFER,
		MI_TAX,
		MI_SUMMON,
		MI_MAX
	};

	DWORD m_dwMonarchCooltime[MI_MAX];
	DWORD m_dwMonarchCooltimelimit[MI_MAX];

	void InitMC();
	DWORD GetMC(enum MONARCH_INDEX e) const;
	void SetMC(enum MONARCH_INDEX e);
	bool IsMCOK(enum MONARCH_INDEX e) const;
	DWORD GetMCL(enum MONARCH_INDEX e) const;
	DWORD GetMCLTime(enum MONARCH_INDEX e) const;

public:
	bool ItemProcess_Polymorph(LPITEM item);

	// by mhh
#if !defined(__CUBE_RENEWAL__)
	LPITEM*	GetCubeItem() { return (m_PlayerSlots) ? m_PlayerSlots->pCubeItems.data() : nullptr; }
#endif
	bool IsCubeOpen() const { return (m_pointsInstant.pCubeNpc ? true : false); }
	void SetCubeNpc(LPCHARACTER npc) { m_pointsInstant.pCubeNpc = npc; }
	bool CanDoCube() const;

#if defined(__CUBE_RENEWAL__)
	void SetTempCubeNPC(uint32_t vnum) { tempCubeNPC = vnum; }
	uint32_t GetTempCubeNPC() { return tempCubeNPC; }

	int GetCubeLastTime() const { return m_iCubeTime; }
	void SetCubeTime() { m_iCubeTime = thecore_pulse(); }

private:
	uint32_t tempCubeNPC;
	int m_iCubeTime;
#endif

public:
	bool IsSiegeNPC() const;

private:
	e_overtime m_eOverTime;

public:
	bool IsOverTime(e_overtime e) const { return (e == m_eOverTime); }
	void SetOverTime(e_overtime e) { m_eOverTime = e; }

private:
	int m_deposit_pulse;

public:
	void UpdateDepositPulse();
	bool CanDeposit() const;

private:
	void __OpenPrivateShop();
#if defined(__MYSHOP_DECO__)
	void __OpenMyShopDeco();
#endif

public:
	struct AttackedLog
	{
		DWORD dwPID;
		DWORD dwAttackedTime;

		AttackedLog() : dwPID(0), dwAttackedTime(0)
		{
		}
	};

	AttackLog m_kAttackLog;
	AttackedLog m_AttackedLog;
	int m_speed_hack_count;

private:
	std::string m_strNewName;

public:
	const std::string GetNewName() const { return this->m_strNewName; }
	void SetNewName(const std::string name) { this->m_strNewName = name; }

public:
	void GoHome();

private:
	std::set<DWORD> m_known_guild;

public:
	void SendGuildName(CGuild* pGuild);
	void SendGuildName(DWORD dwGuildID);

private:
	DWORD m_dwLogOffInterval;
	DWORD m_dwLastPlay;

public:
	DWORD GetLogOffInterval() const { return m_dwLogOffInterval; }
	DWORD GetLastPlay() const { return m_dwLastPlay; }

public:
	LPCHARACTER GetHighestDpsVictim(LPCHARACTER pkChr);
	bool UnEquipSpecialRideUniqueItem();
	bool CanWarp() const;
	bool IsInSafezone() const;
	bool IsInBlockedArea(long x = 0, long y = 0) const;

#if defined(__LOOT_FILTER_SYSTEM__)
public:
	CLootFilter* GetLootFilter();
	void SetLootFilter();
	void ClearLootFilter();

private:
	CLootFilter* m_pLootFilter;
#endif

private:
	DWORD m_dwLastGoldDropTime;
#if defined(__CHEQUE_SYSTEM__)
	DWORD m_dwLastChequeDropTime;
#endif

public:
	void AutoRecoveryItemProcess(const EAffectTypes);

public:
	void BuffOnAttr_AddBuffsFromItem(LPITEM pItem);
	void BuffOnAttr_RemoveBuffsFromItem(LPITEM pItem);

private:
	void BuffOnAttr_ValueChange(WORD wType, BYTE bOldValue, BYTE bNewValue);
	void BuffOnAttr_ClearAll();

	typedef std::map <WORD, CBuffOnAttributes*> TMapBuffOnAttrs;
	TMapBuffOnAttrs m_map_buff_on_attrs;

public:
	void SetArmada() { cannot_dead = true; }
	void ResetArmada() { cannot_dead = false; }

private:
	bool cannot_dead;

#if defined(__PET_SYSTEM__)
private:
	bool m_bIsPet;

public:
	void SetPet() { m_bIsPet = true; }
	bool IsPet() { return m_bIsPet; }
#endif

#if defined(__GROWTH_PET_SYSTEM__)
private:
	bool m_bIsGrowthPet;
	int m_GrowthPetEggVID;
	int m_GrowthPetEvolution;
	bool m_GrowthPetHachWindowIsOpen;
	uint8_t m_GrowthPetWindowType;

protected:
	int m_iGrowthPetDetermineLoadTime;

public:
	void SetGrowthPet() noexcept { m_bIsGrowthPet = true; }
	bool IsGrowthPet() const noexcept { return m_bIsGrowthPet ? true : false; }

	void SetGrowthPetEggVID(int EggVID) noexcept { m_GrowthPetEggVID = EggVID; }
	int GetGrowthPetEggVID() noexcept { return m_GrowthPetEggVID; }
	void SetPetEvolution(int PetEvolution) noexcept { m_GrowthPetEvolution = PetEvolution; }
	int GetPetEvolution() noexcept { return m_GrowthPetEvolution; }

	void SendGrowthPetHatching(uint8_t bResult, uint8_t pos);
	void SetGrowthPetHatchingWindow(bool isOpen) noexcept { m_GrowthPetHachWindowIsOpen = isOpen; };
	bool IsGrowthPetHatchingWindow() const noexcept { return m_GrowthPetHachWindowIsOpen; };

	void SetPetWindowType(uint8_t pet_window_type);
	uint8_t GetPetWindowType() const noexcept { return m_GrowthPetWindowType; };

	void SendGrowthPetUpgradeSkillRequest(uint8_t bSkillSlot, uint8_t bSkillIndex, int iPrice);
#if defined(__GROWTH_PET_SYSTEM__)
	void PetAttrChange(uint8_t bPetSlotIndex, uint8_t bMaterialSlotIndex);
	bool IsGrowthPetDetermineWindow() const noexcept { return m_GrowthPetWindowType == 1; };
	int GetGrowthPetDetermineLoadTime() const noexcept { return m_iGrowthPetDetermineLoadTime; }
	void SetGrowthPetDetermineLoadTime() noexcept { m_iGrowthPetDetermineLoadTime = thecore_pulse(); }
#endif
#if defined(__GROWTH_PET_SYSTEM__)
	bool IsGrowthPetPremiumFeedWindow() const noexcept { return m_GrowthPetWindowType == 2; };
	void RevivePet(const TPacketCGGrowthPetReviveRequest* revivePacket, LPITEM pSummonItem);
	void Revive(LPITEM pSummonItem, uint8_t bType);
#endif
#endif

private:
	float m_fAttMul;
	float m_fDamMul;

public:
	float GetAttMul() { return this->m_fAttMul; }
	void SetAttMul(float newAttMul) { this->m_fAttMul = newAttMul; }
	float GetDamMul() { return this->m_fDamMul; }
	void SetDamMul(float newDamMul) { this->m_fDamMul = newDamMul; }

private:
	bool IsValidItemPosition(TItemPos Pos) const;

private:
	unsigned int itemAward_vnum;
	char itemAward_cmd[20];
	//bool itemAward_flag;
public:
	unsigned int GetItemAward_vnum() { return itemAward_vnum; }
	char* GetItemAward_cmd() { return itemAward_cmd; }
	//bool GetItemAward_flag() { return itemAward_flag; }
	void SetItemAward_vnum(unsigned int vnum) { itemAward_vnum = vnum; }
	void SetItemAward_cmd(char* cmd) { strcpy(itemAward_cmd, cmd); }
	//void SetItemAward_flag(bool flag) { itemAward_flag = flag; }

public:
	void DragonSoul_Initialize();

	bool DragonSoul_IsQualified() const;
	void DragonSoul_GiveQualification();

	int DragonSoul_GetActiveDeck() const;
	bool DragonSoul_IsDeckActivated() const;
	bool DragonSoul_ActivateDeck(int deck_idx);

	void DragonSoul_DeactivateAll();
	void DragonSoul_CleanUp();

#if defined(__DS_SET__)
	void DragonSoul_HandleSetBonus(/*bool bSet = true*/);
#endif

public:
	bool DragonSoul_RefineWindow_Open(LPENTITY pEntity);
#if defined(__DS_CHANGE_ATTR__)
	bool DragonSoul_RefineWindow_ChangeAttr_Open(LPENTITY pEntity);
#endif
	bool DragonSoul_RefineWindow_Close();
	LPENTITY DragonSoul_RefineWindow_GetOpener() { return m_pointsInstant.m_pDragonSoulRefineWindowOpener; }
	bool DragonSoul_RefineWindow_CanRefine();

private:
	timeval m_tvLastSyncTime;
	int m_iSyncHackCount;
public:
	void SetLastSyncTime(const timeval& tv) { memcpy(&m_tvLastSyncTime, &tv, sizeof(timeval)); }
	const timeval& GetLastSyncTime() { return m_tvLastSyncTime; }
	void SetSyncHackCount(int iCount) { m_iSyncHackCount = iCount; }
	int GetSyncHackCount() { return m_iSyncHackCount; }

#if defined(__MOVE_COSTUME_ATTR__)
private:
	enum MOVE_COSTUME_INDEX
	{
		ACCE_SUCCESS = 1,
		ACCE_PARTIAL_SUCCESS,
		ACCE_FAILED,

		COSTUME_SUCCESS,
	};

public:
	void MoveCostumeAttr(TItemPos slotMedium, TItemPos slotBase, TItemPos slotMaterial);
	void SetBonusTransfer(int index, LPITEM medium, LPITEM base, LPITEM material);
#endif

#if defined(__HIDE_COSTUME_SYSTEM__)
public:
	void SetHideCostumePulse(int iPulse) { m_HideCostumePulse = iPulse; }
	int GetHideCostumePulse() { return m_HideCostumePulse; }

	void SetBodyCostumeHidden(bool hidden);
	bool IsBodyCostumeHidden() const { return m_bHideBodyCostume; };

	void SetHairCostumeHidden(bool hidden);
	bool IsHairCostumeHidden() const { return m_bHideHairCostume; };

#if defined(__ACCE_COSTUME_SYSTEM__)
	void SetAcceCostumeHidden(bool hidden);
	bool IsAcceCostumeHidden() const { return m_bHideAcceCostume; };
#endif

#if defined(__WEAPON_COSTUME_SYSTEM__)
	void SetWeaponCostumeHidden(bool hidden);
	bool IsWeaponCostumeHidden() const { return m_bHideWeaponCostume; };
#endif

#if defined(__AURA_COSTUME_SYSTEM__)
	void SetAuraCostumeHidden(bool hidden);
	bool IsAuraCostumeHidden() const { return m_bHideAuraCostume; };
#endif

private:
	int m_HideCostumePulse;
	bool m_bHideBodyCostume;
	bool m_bHideHairCostume;
#if defined(__ACCE_COSTUME_SYSTEM__)
	bool m_bHideAcceCostume;
#endif
#if defined(__WEAPON_COSTUME_SYSTEM__)
	bool m_bHideWeaponCostume;
#endif
#if defined(__AURA_COSTUME_SYSTEM__)
	bool m_bHideAuraCostume;
#endif
#endif

#if defined(__ACCE_COSTUME_SYSTEM__)
protected:
	bool m_bAcceCombination, m_bAcceAbsorption;

public:
	bool IsOpenAcce();
	bool isAcceOpened(bool bCombination) const { return bCombination ? m_bAcceCombination : m_bAcceAbsorption; }
	void OpenAcce(bool bCombination);
	void CloseAcce();
	void ClearAcceMaterials();
	bool CleanAcceAttr(LPITEM pkItem, LPITEM pkTarget);
	LPITEM* GetAcceMaterials() { return m_pointsInstant.pAcceMaterials; }
	bool AcceIsSameGrade(long lGrade);
	DWORD GetAcceCombinePrice(long lGrade);
	void GetAcceCombineResult(DWORD& dwItemVnum, DWORD& dwMinAbs, DWORD& dwMaxAbs);
	BYTE CheckEmptyMaterialSlot();
	void AddAcceMaterial(TItemPos tPos, BYTE bPos);
	void RemoveAcceMaterial(BYTE bPos);
	BYTE CanRefineAcceMaterials();
	void RefineAcceMaterials();
#endif

#if defined(__CHANGE_LOOK_SYSTEM__)
public:
	void SetChangeLook(CChangeLook* c);
	CChangeLook* GetChangeLook() const;
protected:
	CChangeLook* m_pkChangeLook;
#endif

#if defined(__MAILBOX__)
public:
	int GetMyMailBoxTime() const { return m_iMyMailBoxTime; }
	void SetMyMailBoxTime() { m_iMyMailBoxTime = thecore_pulse(); }

	void SetMailBox(CMailBox* m);

	void SetMailBoxLoading(const bool b) { bMailBoxLoading = b; }
	bool IsMailBoxLoading() const { return bMailBoxLoading; }

	CMailBox* GetMailBox() const { return m_pkMailBox; }

private:
	CMailBox* m_pkMailBox;
	bool bMailBoxLoading;
	int m_iMyMailBoxTime;
#endif

#if defined(__CONQUEROR_LEVEL__)
public:
	bool SetSungMaWill();
	BYTE GetSungMaWill(WORD wPoint, bool prem = false);
#endif

#if defined(__BLUE_DRAGON_RENEWAL__)
public:
	bool IsBlueDragonDungeon(long lMapIndex) noexcept { return ((lMapIndex >= 208 * 10000) && (lMapIndex < (208 + 1) * 10000)); }
#endif

#if defined(__AURA_COSTUME_SYSTEM__)
private:
	BYTE m_bAuraRefineWindowType;
	bool m_bAuraRefineWindowOpen;
	TItemPos m_pAuraRefineWindowItemSlot[AURA_SLOT_MAX];
	TAuraRefineInfo m_bAuraRefineInfo[AURA_REFINE_INFO_SLOT_MAX];

protected:
	BYTE __GetAuraAbsorptionRate(BYTE bLevel, BYTE bBoostIndex) const;
	TAuraRefineInfo __GetAuraRefineInfo(TItemPos Cell);
	TAuraRefineInfo __CalcAuraRefineInfo(TItemPos Cell, TItemPos MaterialCell);
	TAuraRefineInfo __GetAuraEvolvedRefineInfo(TItemPos Cell);

public:
	void OpenAuraRefineWindow(LPENTITY pOpener, EAuraWindowType type);
	bool IsAuraRefineWindowOpen() const { return  m_bAuraRefineWindowOpen; }
	BYTE GetAuraRefineWindowType() const { return  m_bAuraRefineWindowType; }
	LPENTITY GetAuraRefineWindowOpener() { return  m_pointsInstant.m_pAuraRefineWindowOpener; }

	bool IsAuraRefineWindowCanRefine();

	void AuraRefineWindowCheckIn(BYTE bAuraRefineWindowType, TItemPos AuraCell, TItemPos ItemCell);
	void AuraRefineWindowCheckOut(BYTE bAuraRefineWindowType, TItemPos AuraCell);
	void AuraRefineWindowAccept(BYTE bAuraRefineWindowType);
	void AuraRefineWindowClose();
#endif

#if defined(__REFINE_ELEMENT_SYSTEM__)
public:
	BYTE GetRefineElementType();
	
	void ClearRefineElement();
	bool DoRefineElement(BYTE bArg);
	void SendRefineElementPacket(WORD wSrcCell, WORD wDstCell, BYTE bType);
	bool RefineElementInformation(WORD wSrcCell, WORD wDstCell, BYTE bType);

private:
	short m_sRefineElementSrcCell;
	short m_sRefineElementDstCell;
	char m_cRefineElementType;

public:
	uint16_t GetPointElementSum();
#endif

#if defined(__SOUL_SYSTEM__)
public:
	void SoulItemProcess(ESoulSubType eSubType);
	void SoulRecoveryItemProcess();

	int GetSoulDamage(ESoulSubType eSubType) const;
	bool DoRefineSoul(LPITEM item);
#endif

#if defined(__ATTR_6TH_7TH__)
public:
	bool IsOpenAttr67Add() const { return m_bIsOpenAttr67Add ? true : false; }
	void SetOpenAttr67Add(bool bOpen) { m_bIsOpenAttr67Add = bOpen; }

	LPITEM GetAttr67AddItem(BYTE byCell = 0) const;
	bool Attr67Add(const TAttr67AddData kAttr67AddData);

private:
	bool m_bIsOpenAttr67Add;
#endif

#if defined(__ATTR_6TH_7TH__)
public:
	uint8_t GetAlignRank();
#endif

#if defined(__GAME_OPTION_ESCAPE__)
public:
	void SetEscapeCooltime(const DWORD dwTime) { m_dwEscapeCooltime = dwTime; }
	DWORD GetEscapeCooltime() const { return m_dwEscapeCooltime; }

private:
	DWORD m_dwEscapeCooltime;
#endif

#if defined(__SET_ITEM__)
public:
	void RefreshItemSetBonus();
#endif

#if defined(__RIDING_EXTENDED__)
public:
	void SetMountUpGradeExp(uint32_t exp) { m_mount_up_grade_exp = exp; }
	uint32_t GetMountUpGradeExp() const { return m_mount_up_grade_exp; }

	void SetMountUpGradeFail(uint8_t fail) { m_mount_up_grade_fail = fail; }
	uint8_t IsMountUpGradeFail() const { return m_mount_up_grade_fail; }

protected:
	uint32_t m_mount_up_grade_exp;
	uint8_t m_mount_up_grade_fail;
#endif
#ifdef ENABLE_ANTI_EXP
	private:
		bool m_bAntiExp;
	public:
		bool GetAffectAntiExp() const { return m_bAntiExp; }
		bool SetAffectAntiExp(bool flag) { return m_bAntiExp = flag; }
#endif
#if defined(__MESSENGER_RENEWAL__)
	public:
		void SetMessengerConnectionState(BYTE bState) { m_bMessengerConnectionState = bState; }
		BYTE GetMessengerConnectionState() const { return m_bMessengerConnectionState; }

		void SetStatusMessage(const char* c_szMessage);
		const char* GetStatusMessage() const { return m_strStatusMessage.c_str(); }

	protected:
		BYTE m_bMessengerConnectionState;
		std::string m_strStatusMessage;
#endif
#if defined(__LEFT_SEAT__)
	public:
		void SetLeftSeat(bool bLeftSeat);
		bool LeftSeat() const { return m_bLeftSeat; }

		void SetLeftSeatWaitTime(BYTE bIndex);
		DWORD GetLeftSeatWaitTime() const { return m_dwLeftSeatWaitTime; }

		void SetLeftSeatLogoutTime(BYTE bIndex);
		DWORD GetLeftSeatLogoutTime() const { return m_dwLeftSeatLogoutTime; }

		void DisableLeftSeatLogOutState(bool bClosePopup = false);

		void RestartLeftSeatWaitTimer();
		void RestartLeftSeatLogoutTimer();

		void SetLastRequestTime(DWORD dwRequestTime) { m_dwLastRequestTime = dwRequestTime; }
		DWORD GetLastRequestTime() const { return m_dwLastRequestTime; }

	public:
		LPEVENT m_pLeftSeatWaitTimerEvent;
		LPEVENT m_pLeftSeatLogoutTimerEvent;

	private:
		BOOL m_bLeftSeat;
		DWORD m_dwLeftSeatWaitTime;
		DWORD m_dwLeftSeatLogoutTime;
		DWORD m_dwLastRequestTime;
#endif
#if defined(__ENABLE_SKILL_SELECT__)
public:
	void SelectSkill_ForJob(std::initializer_list<uint8_t> skillList);
	void SelectSkill_JobSkillIndex(uint8_t skill_group);

	void SelectSkillGroup(uint8_t skill_group);
	void OpenSkillSelect();
#endif
#ifdef ENABLE_OKEY_EVENT_SYSTEM
	public:
		enum EOkeyCardConsts
		{
			MAX_CARDS_IN_HAND = 5,
			MAX_CARDS_IN_FIELD = 3,
		};

		struct S_CARD
		{
			DWORD	type;
			DWORD	value;
		};

		struct CARDS_INFO
		{
			S_CARD cards_in_hand[MAX_CARDS_IN_HAND];
			S_CARD cards_in_field[MAX_CARDS_IN_FIELD];
			DWORD	cards_left;
			DWORD	field_points;
			DWORD	points;
		};

		void			Cards_open(DWORD safemode);
		void			Cards_clean_list();
		DWORD			GetEmptySpaceInHand();
		void			Cards_pullout();
		void			RandomizeCards();
		bool			CardWasRandomized(DWORD type, DWORD value);
		void			SendUpdatedInformations();
		void			SendReward();
		void			CardsDestroy(DWORD reject_index);
		void			CardsAccept(DWORD accept_index);
		void			CardsRestore(DWORD restore_index);
		DWORD			GetEmptySpaceInField();
		DWORD			GetAllCardsCount();
		bool			TypesAreSame();
		bool			ValuesAreSame();
		bool			CardsMatch();
		DWORD			GetLowestCard();
		bool			CheckReward();
		void			CheckCards();
		void			RestoreField();
		void			ResetField();
		void			CardsEnd();
		void			GetGlobalRank(char* buffer, size_t buflen);
		void			GetRundRank(char* buffer, size_t buflen);
	protected:
		CARDS_INFO	character_cards;
		S_CARD		randomized_cards[24];
#endif
};

ESex GET_SEX(LPCHARACTER ch);

#endif // __INC_CHAR_H__
