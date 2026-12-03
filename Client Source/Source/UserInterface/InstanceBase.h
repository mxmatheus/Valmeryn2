#pragma once

#include "../GameLib/RaceData.h"
#include "../GameLib/ActorInstance.h"
#include "../EterLib/GrpObjectInstance.h"

#include "AffectFlagContainer.h"

class CInstanceBase
{
public:
	struct SCreateData
	{
		BYTE m_bType;
		DWORD m_dwStateFlags;
		DWORD m_dwEmpireID;
		DWORD m_dwGuildID;
		DWORD m_dwLevel;
#if defined(ENABLE_CONQUEROR_LEVEL)
		DWORD m_dwConquerorLevel;
#endif
#if defined(WJ_SHOW_MOB_INFO)
		DWORD m_dwAIFlag;
#endif
		DWORD m_dwVID;
		DWORD m_dwRace;
#if defined(ENABLE_GENDER_ALIGNMENT)
		DWORD m_bJob;
#endif
		DWORD m_dwMovSpd;
		DWORD m_dwAtkSpd;
		LONG m_lPosX;
		LONG m_lPosY;
		FLOAT m_fRot;
		DWORD m_dwArmor;
		DWORD m_dwWeapon;
		DWORD m_dwHair;
#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
		DWORD m_dwAcce;
#endif
#if defined(ENABLE_AURA_COSTUME_SYSTEM)
		DWORD m_dwAura;
#endif
		DWORD m_dwMountVnum;
#if defined(ENABLE_QUIVER_SYSTEM)
		DWORD m_dwArrow;
#endif
#if defined(ENABLE_GUILD_LEADER_GRADE_NAME)
		BYTE m_bGuildLeaderGrade;
#endif
		BYTE m_bLanguage;
#if defined(ENABLE_REFINE_ELEMENT)
		BYTE m_bRefineElementType;
#endif

		short m_sAlignment;
		BYTE m_byPKMode;

		CAffectFlagContainer m_kAffectFlags;

		std::string m_stName;

		bool m_isMain;
	};

public:
	typedef DWORD TType;

	enum EDirection
	{
		DIR_NORTH,
		DIR_NORTHEAST,
		DIR_EAST,
		DIR_SOUTHEAST,
		DIR_SOUTH,
		DIR_SOUTHWEST,
		DIR_WEST,
		DIR_NORTHWEST,
		DIR_MAX_NUM,
	};

	enum
	{
		FUNC_WAIT,
		FUNC_MOVE,
		FUNC_ATTACK,
		FUNC_COMBO,
		FUNC_MOB_SKILL,
		FUNC_EMOTION,
		FUNC_SKILL = 0x80,
	};

	enum
	{
		AFFECT_YMIR, // 0
		AFFECT_INVISIBILITY, // 1
		AFFECT_SPAWN, // 2

		AFFECT_POISON, // 3
		AFFECT_SLOW, // 4
		AFFECT_STUN, // 5

		AFFECT_DUNGEON_READY, // 6
		AFFECT_SHOW_ALWAYS, // 7 AFFECT_DUNGEON_UNIQUE

		AFFECT_BUILDING_CONSTRUCTION_SMALL, // 8
		AFFECT_BUILDING_CONSTRUCTION_LARGE, // 9
		AFFECT_BUILDING_UPGRADE, // 10

		AFFECT_MOV_SPEED_POTION, // 11
		AFFECT_ATT_SPEED_POTION, // 12

		AFFECT_FISH_MIND, // 13

		AFFECT_JEONGWI, // 14
		AFFECT_GEOMGYEONG, // 15
		AFFECT_CHEONGEUN, // 16
		AFFECT_GYEONGGONG, // 17
		AFFECT_EUNHYEONG, // 18
		AFFECT_GWIGEOM, // 19
		AFFECT_GONGPO, // 20
		AFFECT_JUMAGAP, // 21
		AFFECT_HOSIN, // 22
		AFFECT_BOHO, // 23 
		AFFECT_KWAESOK, // 24
		AFFECT_HEUKSIN, // 25
		AFFECT_MUYEONG, // 26
		AFFECT_REVIVE_INVISIBILITY, // 27
		AFFECT_FIRE, // 28
		AFFECT_GICHEON, // 29
		AFFECT_JEUNGRYEOK, // 30
		AFFECT_DASH, // 31
		AFFECT_PABEOP, // 32
		AFFECT_FALLEN_CHEONGEUN, // 33
		AFFECT_POLYMORPH, // 34
		AFFECT_WAR_FLAG1, // 35
		AFFECT_WAR_FLAG2, // 36
		AFFECT_WAR_FLAG3, // 37
		AFFECT_CHINA_FIREWORK, // 38
		AFFECT_PREMIUM_SILVER, // 39
		AFFECT_PREMIUM_GOLD, // 40
		AFFECT_RAMADAN_RING, // 41

		AFFECT_BLEEDING, // 42
		AFFECT_RED_POSSESSION, // 43
		AFFECT_BLUE_POSSESSION, // 44

#if defined(ENABLE_GUILD_DRAGONLAIR_SYSTEM)
		AFFECT_STATUE1, // 45
		AFFECT_STATUE2, // 46
		AFFECT_STATUE3, // 47
		AFFECT_STATUE4, // 48
#endif

#if defined(ENABLE_CONQUEROR_LEVEL)
		AFFECT_CHEONUN, // 49
		AFFECT_CHUNWOON, // 50
#endif

#if defined(ENABLE_SHIP_DEFENSE)
		AFFECT_DEFENSE_WAVE_LASER, // 51
#endif

#if defined(ENABLE_SOUL_SYSTEM)
		AFFECT_SOUL_RED, // 52
		AFFECT_SOUL_BLUE, // 53
		AFFECT_SOUL_MIX, // 54
#endif

#if defined(ENABLE_TREASURE_HUNT)
		AFFECT_INCREASE_REFINE_PCT,
		AFFECT_REFINE_FREE_MATERIAL,
#endif

		AFFECT_NUM = 64,

		AFFECT_HWAYEOM = AFFECT_GEOMGYEONG,
	};

	enum
	{
		NEW_AFFECT_MOV_SPEED = 200,
		NEW_AFFECT_ATT_SPEED,
		NEW_AFFECT_ATT_GRADE,
		NEW_AFFECT_INVISIBILITY,
		NEW_AFFECT_STR,
		NEW_AFFECT_DEX, // 205
		NEW_AFFECT_CON,
		NEW_AFFECT_INT,
		NEW_AFFECT_FISH_MIND_PILL,

		NEW_AFFECT_POISON,
		NEW_AFFECT_STUN, // 210
		NEW_AFFECT_SLOW,
		NEW_AFFECT_DUNGEON_READY,
		NEW_AFFECT_DUNGEON_UNIQUE,

		NEW_AFFECT_BUILDING,
		NEW_AFFECT_REVIVE_INVISIBLE, // 215
		NEW_AFFECT_FIRE,
		NEW_AFFECT_CAST_SPEED,
		NEW_AFFECT_HP_RECOVER_CONTINUE,
		NEW_AFFECT_SP_RECOVER_CONTINUE,

		NEW_AFFECT_POLYMORPH, // 220
		NEW_AFFECT_MOUNT,

		NEW_AFFECT_WAR_FLAG, // 222

		NEW_AFFECT_BLOCK_CHAT, // 223
		NEW_AFFECT_CHINA_FIREWORK,

		NEW_AFFECT_BOW_DISTANCE, // 225

		NEW_AFFECT_RAMADAN_ABILITY = 300,
		NEW_AFFECT_RAMADAN_RING = 301,
		NEW_AFFECT_NOG_POCKET_ABILITY = 302,
		AFFECT_RESEARCHER_ELIXIR = 400,

		NEW_AFFECT_EXP_BONUS = 500,
		NEW_AFFECT_ITEM_BONUS = 501,
		NEW_AFFECT_SAFEBOX = 502, // PREMIUM_SAFEBOX,
		NEW_AFFECT_AUTOLOOT = 503, // PREMIUM_AUTOLOOT,
		NEW_AFFECT_FISH_MIND = 504, // PREMIUM_FISH_MIND,
		NEW_AFFECT_MARRIAGE_FAST = 505,
		NEW_AFFECT_GOLD_BONUS = 506,
		NEW_AFFECT_AUTO_USE = 507,
#if defined(ENABLE_CONQUEROR_LEVEL)
		NEW_AFFECT_SUNGMA_BONUS = 508,
#endif
#if defined(ENABLE_PREMIUM_PRIVATE_SHOP)
		NEW_AFFECT_PREMIUM_PRIVATE_SHOP = 509,
#endif

		NEW_AFFECT_MALL = 510,
		NEW_AFFECT_NO_DEATH_PENALTY = 511,
		NEW_AFFECT_SKILL_BOOK_BONUS = 512,
		NEW_AFFECT_SKILL_BOOK_NO_DELAY = 513,

		NEW_AFFECT_EXP_BONUS_EURO_FREE = 516,
		NEW_AFFECT_EXP_BONUS_EURO_FREE_UNDER_15 = 517,

		NEW_AFFECT_AUTO_HP_RECOVERY = 534, // HP
		NEW_AFFECT_AUTO_SP_RECOVERY = 535, // SP

		NEW_AFFECT_DRAGON_SOUL_QUALIFIED = 540,
		NEW_AFFECT_DRAGON_SOUL_DECK1 = 541,
		NEW_AFFECT_DRAGON_SOUL_DECK2 = 542,
#if defined(ENABLE_DS_SET)
		NEW_AFFECT_DS_SET = 543,
#endif

#if defined(ENABLE_SET_ITEM)
		NEW_AFFECT_SET_ITEM = 550,
#endif

#if defined(ENABLE_CONQUEROR_LEVEL)
		NEW_AFFECT_SUNGMA_STR = 623,
		NEW_AFFECT_SUNGMA_HP = 624,
		NEW_AFFECT_SUNGMA_MOVE = 625,
		NEW_AFFECT_SUNGMA_IMMUNE = 626,
#endif

#if defined(ENABLE_GUILD_DRAGONLAIR_SYSTEM)
		AFFECT_STATUE = 700,
#endif

#if defined(ENABLE_LOOTING_SYSTEM)
		NEW_AFFECT_LOOTING_SYSTEM = 537,
#endif

#if defined(ENABLE_SHIP_DEFENSE)
		NEW_AFFECT_DEFENSEWAVE_LASER = 573,
#endif

#if defined(ENABLE_SET_ITEM)
		NEW_AFFECT_SET_ITEM_SET_VALUE_1 = 601,
		NEW_AFFECT_SET_ITEM_SET_VALUE_2 = 602,
		NEW_AFFECT_SET_ITEM_SET_VALUE_3 = 603,
		NEW_AFFECT_SET_ITEM_SET_VALUE_4 = 604,
		NEW_AFFECT_SET_ITEM_SET_VALUE_5 = 605,
#endif

#if defined(ENABLE_CONQUEROR_LEVEL)
		NEW_AFFECT_SUNGMA_MAP_INFO = 800,
#endif

#if defined(ENABLE_TREASURE_HUNT)
		NEW_AFFECT_INCREASE_REFINE_PCT = 668,
		NEW_AFFECT_REFINE_FREE_MATERIAL = 669,
#endif

		NEW_AFFECT_QUEST_START_IDX = 1000,
	};

	enum
	{
		STONE_SMOKE1 = 0, // 99%
		STONE_SMOKE2 = 1, // 85%
		STONE_SMOKE3 = 2, // 80%
		STONE_SMOKE4 = 3, // 60%
		STONE_SMOKE5 = 4, // 45%
		STONE_SMOKE6 = 5, // 40%
		STONE_SMOKE7 = 6, // 20%
		STONE_SMOKE8 = 7, // 10%
		STONE_SMOKE_NUM = 4,
	};

	enum EBuildingAffect
	{
		BUILDING_CONSTRUCTION_SMALL = 0,
		BUILDING_CONSTRUCTION_LARGE = 1,
		BUILDING_UPGRADE = 2,
	};

	enum
	{
		WEAPON_DUALHAND,
		WEAPON_ONEHAND,
		WEAPON_TWOHAND,
		WEAPON_NUM,
	};

	enum
	{
		EMPIRE_NONE,
		EMPIRE_A,
		EMPIRE_B,
		EMPIRE_C,
		EMPIRE_NUM,
	};

	enum
	{
		NAMECOLOR_MOB,
		NAMECOLOR_NPC,
		NAMECOLOR_PC,
		NAMECOLOR_PC_END = NAMECOLOR_PC + EMPIRE_NUM,
		NAMECOLOR_NORMAL_MOB,
		NAMECOLOR_NORMAL_NPC,
		NAMECOLOR_NORMAL_PC,
		NAMECOLOR_NORMAL_PC_END = NAMECOLOR_NORMAL_PC + EMPIRE_NUM,
		NAMECOLOR_EMPIRE_MOB,
		NAMECOLOR_EMPIRE_NPC,
		NAMECOLOR_EMPIRE_PC,
		NAMECOLOR_EMPIRE_PC_END = NAMECOLOR_EMPIRE_PC + EMPIRE_NUM,
		NAMECOLOR_FUNC,
		NAMECOLOR_PK,
		NAMECOLOR_PVP,
		NAMECOLOR_PARTY,
		NAMECOLOR_WARP,
		NAMECOLOR_WAYPOINT,
		NAMECOLOR_EXTRA = NAMECOLOR_FUNC + 10,
		NAMECOLOR_NUM = NAMECOLOR_EXTRA + 10,
	};

	enum
	{
		ALIGNMENT_TYPE_WHITE,
		ALIGNMENT_TYPE_NORMAL,
		ALIGNMENT_TYPE_DARK,
	};

	enum
	{
		EMOTICON_EXCLAMATION = 1,
		EMOTICON_FISH = 11,
#if defined(ENABLE_FISHING_RENEWAL)
		EMOTICON_FISH_FAIL = 25, // This has to match playersettingmodule
#endif
		EMOTICON_NUM = 128,

		TITLE_NUM = 9,
		TITLE_NONE = 4,
	};

	enum
	{
		EFFECT_REFINED_NONE,

		EFFECT_SWORD_REFINED7,
		EFFECT_SWORD_REFINED8,
		EFFECT_SWORD_REFINED9,
		EFFECT_SWORD_REFINED10,

		EFFECT_BOW_REFINED7,
		EFFECT_BOW_REFINED8,
		EFFECT_BOW_REFINED9,
		EFFECT_BOW_REFINED10,

		EFFECT_FANBELL_REFINED7,
		EFFECT_FANBELL_REFINED8,
		EFFECT_FANBELL_REFINED9,
		EFFECT_FANBELL_REFINED10,

		EFFECT_SMALLSWORD_REFINED7,
		EFFECT_SMALLSWORD_REFINED8,
		EFFECT_SMALLSWORD_REFINED9,
		EFFECT_SMALLSWORD_REFINED10,

		EFFECT_SMALLSWORD_REFINED7_LEFT,
		EFFECT_SMALLSWORD_REFINED8_LEFT,
		EFFECT_SMALLSWORD_REFINED9_LEFT,
		EFFECT_SMALLSWORD_REFINED10_LEFT,

		EFFECT_CLAW_REFINED7,
		EFFECT_CLAW_REFINED8,
		EFFECT_CLAW_REFINED9,
		EFFECT_CLAW_REFINED10,

		EFFECT_CLAW_REFINED7_LEFT,
		EFFECT_CLAW_REFINED8_LEFT,
		EFFECT_CLAW_REFINED9_LEFT,
		EFFECT_CLAW_REFINED10_LEFT,

		EFFECT_BODYARMOR_REFINED7,
		EFFECT_BODYARMOR_REFINED8,
		EFFECT_BODYARMOR_REFINED9,
		EFFECT_BODYARMOR_REFINED10,

		EFFECT_BODYARMOR_SPECIAL, // 4-2-1
		EFFECT_BODYARMOR_SPECIAL2, // 4-2-2
		EFFECT_BODYARMOR_SPECIAL3, // 5-1
		EFFECT_BODYARMOR_SPECIAL4, // 5 jin

		EFFECT_H2026_BODY,
		EFFECT_H2026_SWORD,
		EFFECT_H2026_DAGGER,
		EFFECT_H2026_BOW,
		EFFECT_H2026_TWOHAND,
		EFFECT_H2026_BELL,
		EFFECT_H2026_FAN,
		EFFECT_H2026_CLAW,
		EFFECT_H2026_SURA_SWORD,
		EFFECT_C2026_BODY,
		EFFECT_C2026_SWORD,
		EFFECT_C2026_DAGGER,
		EFFECT_C2026_BOW,
		EFFECT_C2026_TWOHAND,
		EFFECT_C2026_BELL,
		EFFECT_C2026_FAN,
		EFFECT_C2026_CLAW,
		EFFECT_C2026_SURA_SWORD,
		EFFECT_C2026_03_BODY, EFFECT_C2026_03_SWORD, EFFECT_C2026_03_DAGGER, EFFECT_C2026_03_BOW,
		EFFECT_C2026_03_TWOHAND, EFFECT_C2026_03_BELL, EFFECT_C2026_03_FAN, EFFECT_C2026_03_CLAW, EFFECT_C2026_03_SURA_SWORD,
		EFFECT_C2026_04_BODY, EFFECT_C2026_04_SWORD, EFFECT_C2026_04_DAGGER, EFFECT_C2026_04_BOW,
		EFFECT_C2026_04_TWOHAND, EFFECT_C2026_04_BELL, EFFECT_C2026_04_FAN, EFFECT_C2026_04_CLAW, EFFECT_C2026_04_SURA_SWORD,
		EFFECT_C2026_05_BODY, EFFECT_C2026_05_SWORD, EFFECT_C2026_05_DAGGER, EFFECT_C2026_05_BOW,
		EFFECT_C2026_05_TWOHAND, EFFECT_C2026_05_BELL, EFFECT_C2026_05_FAN, EFFECT_C2026_05_CLAW, EFFECT_C2026_05_SURA_SWORD,

		EFFECT_REFINED_NUM,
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

#if defined(ENABLE_REFINE_ELEMENT)
	enum ERefineElementWeapon
	{
		EFFECT_REFINE_ELEMENT_WEAPON_SWORD,
		EFFECT_REFINE_ELEMENT_WEAPON_BOW,
		EFFECT_REFINE_ELEMENT_WEAPON_FAN,
		EFFECT_REFINE_ELEMENT_WEAPON_DAGGER,
		EFFECT_REFINE_ELEMENT_WEAPON_DAGGER_LEFT,
		EFFECT_REFINE_ELEMENT_WEAPON_CLAW,
		EFFECT_REFINE_ELEMENT_WEAPON_CLAW_LEFT,
		EFFECT_REFINE_ELEMENT_WEAPON_MAX,
	};

	enum ERefineElementType
	{
		REFINE_ELEMENT_CATEGORY_ELECT,
		REFINE_ELEMENT_CATEGORY_FIRE,
		REFINE_ELEMENT_CATEGORY_ICE,
		REFINE_ELEMENT_CATEGORY_WIND,
		REFINE_ELEMENT_CATEGORY_EARTH,
		REFINE_ELEMENT_CATEGORY_DARK,
		REFINE_ELEMENT_CATEGORY_MAX,
	};
#endif

	enum
	{
		EFFECT_DUST,
		EFFECT_STUN,
		EFFECT_HIT,
		EFFECT_FLAME_ATTACK,
		EFFECT_FLAME_HIT,
		EFFECT_FLAME_ATTACH,
		EFFECT_ELECTRIC_ATTACK,
		EFFECT_ELECTRIC_HIT,
		EFFECT_ELECTRIC_ATTACH,
		EFFECT_SPAWN_APPEAR,
		EFFECT_SPAWN_DISAPPEAR,
		EFFECT_LEVELUP,
		EFFECT_SKILLUP,
		EFFECT_HPUP_RED,
		EFFECT_SPUP_BLUE,
		EFFECT_SPEEDUP_GREEN,
		EFFECT_DXUP_PURPLE,
		EFFECT_CRITICAL,
		EFFECT_PENETRATE,
		EFFECT_BLOCK,
		EFFECT_DODGE,
		EFFECT_FIRECRACKER,
		EFFECT_SPIN_TOP,
		EFFECT_WEAPON,
		EFFECT_WEAPON_END = EFFECT_WEAPON + WEAPON_NUM,
		EFFECT_AFFECT,
		EFFECT_AFFECT_GYEONGGONG = EFFECT_AFFECT + AFFECT_GYEONGGONG,
		EFFECT_AFFECT_KWAESOK = EFFECT_AFFECT + AFFECT_KWAESOK,
		EFFECT_AFFECT_END = EFFECT_AFFECT + AFFECT_NUM,
		EFFECT_EMOTICON,
		EFFECT_EMOTICON_END = EFFECT_EMOTICON + EMOTICON_NUM,
		EFFECT_SELECT,
		EFFECT_TARGET,
		EFFECT_EMPIRE,
		EFFECT_EMPIRE_END = EFFECT_EMPIRE + EMPIRE_NUM,
		EFFECT_HORSE_DUST,
		EFFECT_REFINED,
		EFFECT_REFINED_END = EFFECT_REFINED + EFFECT_REFINED_NUM,
		EFFECT_DAMAGE_TARGET,
		EFFECT_DAMAGE_NOT_TARGET,
		EFFECT_DAMAGE_SELFDAMAGE,
		EFFECT_DAMAGE_SELFDAMAGE2,
		EFFECT_DAMAGE_POISON,
		EFFECT_DAMAGE_MISS,
		EFFECT_DAMAGE_TARGETMISS,
		EFFECT_DAMAGE_CRITICAL,
		EFFECT_SUCCESS,
		EFFECT_FAIL,
		EFFECT_FR_SUCCESS,
		EFFECT_LEVELUP_ON_14_FOR_GERMANY,
		EFFECT_LEVELUP_UNDER_15_FOR_GERMANY,
		EFFECT_PERCENT_DAMAGE1,
		EFFECT_PERCENT_DAMAGE2,
		EFFECT_PERCENT_DAMAGE3,
		EFFECT_AUTO_HPUP,
		EFFECT_AUTO_SPUP,
		EFFECT_RAMADAN_RING_EQUIP,
		EFFECT_HALLOWEEN_CANDY_EQUIP,
		EFFECT_HAPPINESS_RING_EQUIP,
		EFFECT_LOVE_PENDANT_EQUIP,

		EFFECT_MAGIC_RING_EQUIP,
#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
		EFFECT_ACCE_SUCESS_ABSORB,
		EFFECT_ACCE_EQUIP,
		EFFECT_ACCE_BACK,
#endif
#if defined(ENABLE_AURA_COSTUME_SYSTEM)
		EFFECT_AURA_EQUIP,
#endif
		EFFECT_EASTER_CANDY_EQIP,
		EFFECT_CAPE_OF_COURAGE,
		EFFECT_CHOCOLATE_PENDANT,
		EFFECT_PEPSI_EVENT,

		EFFECT_BATTLE_POTION,

		EFFECT_NAZAR_PENDANT,
		EFFECT_GUARDIAN_PENDANT,
		EFFECT_FLOWER_EVENT,
#if defined(ENABLE_GEM_SYSTEM)
		EFFECT_GEM_PENDANT,
#endif
		EFFECT_EQUIP_HEROMEDAL,
		EFFECT_EQUIP_BOOTS,
		EFFECT_EQUIP_EMOTION_MASK,

		EFFECT_THUNDER_AREA,
		EFFECT_THUNDER,
		EFFECT_HEAL,

		EFFECT_DAMAGE_BLEEDING,
		EFFECT_DAMAGE_FIRE,

		EFFECT_TEMP,

#if defined(ENABLE_PREMIUM_PRIVATE_SHOP)
		EFFECT_SELECT_PRIVATE_SHOP,
#endif

#if defined(ENABLE_REFINE_ELEMENT)
		EFFECT_REFINE_ELEMENT,
		EFFECT_REFINE_ELEMENT_END = EFFECT_REFINE_ELEMENT + (EFFECT_REFINE_ELEMENT_WEAPON_MAX * REFINE_ELEMENT_CATEGORY_MAX),
#endif

		EFFECT_NUM,
	};

	enum ETitleColor
	{
		TITLE_RGB_GOOD_4,
		TITLE_RGB_GOOD_3,
		TITLE_RGB_GOOD_2,
		TITLE_RGB_GOOD_1,
		TITLE_RGB_NORMAL,
		TITLE_RGB_EVIL_1,
		TITLE_RGB_EVIL_2,
		TITLE_RGB_EVIL_3,
		TITLE_RGB_EVIL_4,
	};

	enum EFlyEffects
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
		FLY_FIREWORK_XMAS,
		FLY_CHAIN_LIGHTNING,
		FLY_HP_SMALL,
		FLY_SKILL_MUYEONG,
#if defined(ENABLE_QUIVER_SYSTEM)
		FLY_QUIVER_ATTACK_NORMAL,
#endif
#if defined(ENABLE_CONQUEROR_LEVEL)
		FLY_CONQUEROR_EXP,
#endif
	};

#if defined(ENABLE_GUILD_DRAGONLAIR_SYSTEM)
	enum
	{
		EFFECT_DRAGONLAIR_STONE_UNBEATABLE_1 = EFFECT_AFFECT + AFFECT_STATUE1,
		EFFECT_DRAGONLAIR_STONE_UNBEATABLE_2 = EFFECT_AFFECT + AFFECT_STATUE2,
		EFFECT_DRAGONLAIR_STONE_UNBEATABLE_3 = EFFECT_AFFECT + AFFECT_STATUE3,
		EFFECT_DRAGONLAIR_STONE_UNBEATABLE_4 = EFFECT_AFFECT + AFFECT_STATUE4,
	};
#endif

	enum
	{
		DUEL_NONE,
		DUEL_CANNOTATTACK,
		DUEL_START,
	};

public:
	static void DestroySystem();
	static void CreateSystem(UINT uCapacity);
	static bool RegisterEffect(UINT eEftType, const char* c_szEftAttachBone, const char* c_szEftName, bool isCache);
#if defined(ENABLE_GENDER_ALIGNMENT)
	static void RegisterTitleName(const int iIndex, const char* c_szTitleNameF, const char* c_szTitleNameM);
#else
	static void RegisterTitleName(int iIndex, const char* c_szTitleName);
#endif
#if defined(ENABLE_GUILD_LEADER_GRADE_NAME)
	static void RegisterGuildLeaderGradeName(int iIndex, const char* szGradeName);
#endif
	static bool RegisterNameColor(UINT uIndex, UINT r, UINT g, UINT b);
	static bool RegisterTitleColor(UINT uIndex, UINT r, UINT g, UINT b);
	static bool ChangeEffectTexture(UINT eEftType, const char* c_szSrcFileName, const char* c_szDstFileName);

	static void SetDustGap(float fDustGap);
	static void SetHorseDustGap(float fDustGap);

	static void SetEmpireNameMode(bool isEnable);
	static const D3DXCOLOR& GetIndexedNameColor(UINT eNameColor);

public:
	void SetMainInstance();

	void OnSelected();
	void OnUnselected();
	void OnTargeted();
	void OnUntargeted();

protected:
	bool __IsExistMainInstance();
	bool __IsMainInstance();
	bool __MainCanSeeHiddenThing();
	float __GetBowRange();

protected:
	DWORD __AttachEffect(UINT eEftType, float fScale = 1.0f);
	DWORD __AttachEffect(char filename[128]);
	void __DetachEffect(DWORD dwEID);

public:
	void CreateSpecialEffect(DWORD iEffectIndex, float fScale = 1.0f);
	void AttachSpecialEffect(DWORD effect, float fScale = 1.0f);

#if defined(ENABLE_GENDER_ALIGNMENT)
public:
	const BYTE GetJob() { return m_bJob; }
	void SetJob(const BYTE job) { m_bJob = job; }

protected:
	BYTE m_bJob;
#endif

protected:
	static std::string ms_astAffectEffectAttachBone[EFFECT_NUM];
	static DWORD ms_adwCRCAffectEffect[EFFECT_NUM];
	static float ms_fDustGap;
	static float ms_fHorseDustGap;

public:
	CInstanceBase();
	virtual ~CInstanceBase();

	bool LessRenderOrder(CInstanceBase* pkInst);

	void MountHorse(UINT eRace);
	void DismountHorse();

	void SCRIPT_SetAffect(UINT eAffect, bool isVisible);

	float CalculateDistanceSq3d(const TPixelPosition& c_rkPPosDst);

	// Instance Data
	bool IsFlyTargetObject();
	void ClearFlyTargetInstance();
	void SetFlyTargetInstance(CInstanceBase& rkInstDst);
	void AddFlyTargetInstance(CInstanceBase& rkInstDst);
	void AddFlyTargetPosition(const TPixelPosition& c_rkPPosDst);

	float GetFlyTargetDistance();

	void SetAlpha(float fAlpha);

	void DeleteBlendOut();

	void AttachTextTail();
	void DetachTextTail();
	void UpdateTextTailLevel(DWORD level);
#if defined(ENABLE_CONQUEROR_LEVEL)
	void UpdateTextTailConquerorLevel(DWORD level);
#endif

	void RefreshTextTail();
	void RefreshTextTailTitle();

	bool Create(const SCreateData& c_rkCreateData);

	bool CreateDeviceObjects();
	void DestroyDeviceObjects();

	void Destroy();

	void Update();
	bool UpdateDeleting();

	void Transform();
	void Deform();
	void Render();
	void RenderTrace();
	void RenderToShadowMap();
	void RenderCollision();
	void RegisterBoundingSphere();

	// Temporary
	void GetBoundBox(D3DXVECTOR3* vtMin, D3DXVECTOR3* vtMax);

	void SetNameString(const char* c_szName, int len);
	bool SetRace(DWORD dwRaceIndex);
	void SetVirtualID(DWORD wVirtualNumber);
	void SetVirtualNumber(DWORD dwVirtualNumber);
	void SetInstanceType(int iInstanceType);
	void SetInstanceFallState(bool bIsFall);
	void SetAlignment(short sAlignment);
	void SetLevel(DWORD dwLevel); //{ m_dwLevel = dwLevel; }
	void SetLevelText(DWORD dwLevel);
#if defined(ENABLE_CONQUEROR_LEVEL)
	void SetConquerorLevelText(DWORD dwLevel);
#endif
	void SetPKMode(BYTE byPKMode);
	void SetKiller(bool bFlag);
	void SetPartyMemberFlag(bool bFlag);
	void SetStateFlags(DWORD dwStateFlags);

	void SetArmor(DWORD dwArmor);
	void SetShape(DWORD eShape, float fSpecular = 0.0f);
	void SetHair(DWORD eHair);
#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
	bool SetAcce(DWORD eAcce);
	void ChangeAcce(DWORD eAcce);
#endif
#if defined(ENABLE_AURA_COSTUME_SYSTEM)
	bool SetAura(DWORD eAura);
	void ChangeAura(DWORD eAura);
#endif
#if defined(ENABLE_QUIVER_SYSTEM)
	bool SetArrow(DWORD eArrow);
#endif
	bool SetWeapon(DWORD eWeapon);
	bool ChangeArmor(DWORD dwArmor);
	void ChangeWeapon(DWORD eWeapon);
	void ChangeHair(DWORD eHair);
#if defined(ENABLE_GUILD_LEADER_GRADE_NAME)
	void ChangeGuild(DWORD dwGuildID, BYTE bGuildLeaderGrade);
#else
	void ChangeGuild(DWORD dwGuildID);
#endif

	void SetLanguage(BYTE bLang) { m_bLanguage = bLang; }
	BYTE GetLanguage() const { return m_bLanguage; }

#if defined(ENABLE_REFINE_ELEMENT)
	void SetRefineElementType(BYTE bRefineElementType) { m_bRefineElementType = bRefineElementType; }
	BYTE GetRefineElementType() const { return m_bRefineElementType; }
#endif

	DWORD GetWeaponType();

	void SetComboType(UINT uComboType);
	void SetAttackSpeed(UINT uAtkSpd);
	void SetMoveSpeed(UINT uMovSpd);
	void SetRotationSpeed(float fRotSpd);

	const char* GetNameString();
	int GetLevel();
#if defined(ENABLE_CONQUEROR_LEVEL)
	int GetConquerorLevel();
#endif
	int GetInstanceType();
	DWORD GetPart(CRaceData::EParts part);
	DWORD GetShape();
	DWORD GetRace();
	DWORD GetVirtualID();
	DWORD GetVirtualNumber();
	DWORD GetEmpireID();
#if defined(WJ_SHOW_MOB_INFO)
	DWORD GetAIFlag();
#endif
	DWORD GetGuildID();
#if defined(ENABLE_GUILD_LEADER_GRADE_NAME)
	BYTE GetGuildLeaderGrade();
	BYTE GetGuildLeaderGradeType();
#endif
	int GetAlignment();
	UINT GetAlignmentGrade();
	int GetAlignmentType();
	BYTE GetPKMode();
	bool IsKiller();
	bool IsPartyMember();

	void ActDualEmotion(CInstanceBase& rkDstInst, WORD dwMotionNumber1, WORD dwMotionNumber2);
	void ActEmotion(DWORD dwMotionNumber);
	void LevelUp();
	void SkillUp();
	void UseSpinTop();
	void Revive();
	void Stun();
	void Die();
	void Hide();
	void Show();

	bool CanAct();
	bool CanMove();
	bool CanAttack();
	bool CanUseSkill();
	bool CanFishing();
	bool IsConflictAlignmentInstance(CInstanceBase& rkInstVictim);
	bool IsAttackableInstance(CInstanceBase& rkInstVictim);
	bool IsTargetableInstance(CInstanceBase& rkInstVictim);
	bool IsPVPInstance(CInstanceBase& rkInstVictim);
	bool CanChangeTarget();
	bool CanPickInstance();
	bool CanViewTargetHP(CInstanceBase& rkInstVictim);

	// Movement
	BOOL IsGoing();
	bool NEW_Goto(const TPixelPosition& c_rkPPosDst, float fDstRot);
	void EndGoing();

	void SetRunMode();
	void SetWalkMode();

	bool IsAffect(UINT uAffect);
	BOOL IsInvisibility();
	BOOL IsStealth();
	BOOL IsParalysis();
	BOOL IsGameMaster();
	BOOL IsSameEmpire(CInstanceBase& rkInstDst);
	BOOL IsBowMode();
	BOOL IsHandMode();
	BOOL IsFishingMode();
	BOOL IsFishing();

	BOOL IsWearingDress();
	BOOL IsHoldingPickAxe();
	BOOL IsMountingHorse();
	BOOL IsNewMount();
	BOOL IsForceVisible();
	BOOL IsInSafe();
	BOOL IsEnemy();
	BOOL IsStone();
	BOOL IsResource();
	BOOL IsNPC();
	BOOL IsPC();
	BOOL IsPoly();
	BOOL IsWarp();
	BOOL IsGoto();
	BOOL IsObject();
	BOOL IsDoor();
	BOOL IsBuilding();
	BOOL IsWoodenDoor();
	BOOL IsStoneDoor();
	BOOL IsFlag();
#if defined(ENABLE_EVENT_BANNER_FLAG)
	BOOL IsBannerFlag();
#endif
	BOOL IsGuildWall();
#if defined(ENABLE_GROWTH_PET_SYSTEM)
	BOOL IsGrowthPet();
#endif
	BOOL IsHorse();
	BOOL IsPetPay();
	BOOL IsShop();

	BOOL IsDead();
	BOOL IsStun();
	BOOL IsSleep();
	BOOL __IsSyncing();
	BOOL IsWaiting();
	BOOL IsWalking();
	BOOL IsPushing();
	BOOL IsAttacking();
	BOOL IsActingTargetEmotion();
	BOOL IsActingEmotion();
	BOOL IsAttacked();
	BOOL IsKnockDown();
	BOOL IsUsingSkill();
	BOOL IsUsingMovingSkill();
	BOOL CanCancelSkill();
	BOOL CanAttackHorseLevel();

#ifdef __MOVIE_MODE__
	BOOL IsMovieMode();
#endif
	bool NEW_CanMoveToDestPixelPosition(const TPixelPosition& c_rkPPosDst);

	void NEW_SetAdvancingRotationFromPixelPosition(const TPixelPosition& c_rkPPosSrc, const TPixelPosition& c_rkPPosDst);
	void NEW_SetAdvancingRotationFromDirPixelPosition(const TPixelPosition& c_rkPPosDir);
	bool NEW_SetAdvancingRotationFromDestPixelPosition(const TPixelPosition& c_rkPPosDst);
	void SetAdvancingRotation(float fRotation);

	void EndWalking(float fBlendingTime = 0.15f);
	void EndWalkingWithoutBlending();

	// Battle
	void SetEventHandler(CActorInstance::IEventHandler* pkEventHandler);

	void PushUDPState(DWORD dwCmdTime, const TPixelPosition& c_rkPPosDst, float fDstRot, UINT eFunc, UINT uArg);
	void PushTCPState(DWORD dwCmdTime, const TPixelPosition& c_rkPPosDst, float fDstRot, UINT eFunc, UINT uArg);
	void PushTCPStateExpanded(DWORD dwCmdTime, const TPixelPosition& c_rkPPosDst, float fDstRot, UINT eFunc, UINT uArg, UINT uTargetVID);

	void NEW_Stop();

	bool NEW_UseSkill(UINT uSkill, UINT uMot, UINT uMotLoopCount, bool isMovingSkill);
	void NEW_Attack();
	void NEW_Attack(float fDirRot);
	void NEW_AttackToDestPixelPositionDirection(const TPixelPosition& c_rkPPosDst);
	bool NEW_AttackToDestInstanceDirection(CInstanceBase& rkInstDst, IFlyEventHandler* pkFlyHandler);
	bool NEW_AttackToDestInstanceDirection(CInstanceBase& rkInstDst);

	bool NEW_MoveToDestPixelPositionDirection(const TPixelPosition& c_rkPPosDst);
	void NEW_MoveToDestInstanceDirection(CInstanceBase& rkInstDst);
	void NEW_MoveToDirection(float fDirRot);

	float NEW_GetDistanceFromDirPixelPosition(const TPixelPosition& c_rkPPosDir);
	float NEW_GetDistanceFromDestPixelPosition(const TPixelPosition& c_rkPPosDst);
	float NEW_GetDistanceFromDestInstance(CInstanceBase& rkInstDst);

	float NEW_GetRotation();
	float NEW_GetRotationFromDestPixelPosition(const TPixelPosition& c_rkPPosDst);
	float NEW_GetRotationFromDirPixelPosition(const TPixelPosition& c_rkPPosDir);
	float NEW_GetRotationFromDestInstance(CInstanceBase& rkInstDst);

	float NEW_GetAdvancingRotationFromDirPixelPosition(const TPixelPosition& c_rkPPosDir);
	float NEW_GetAdvancingRotationFromDestPixelPosition(const TPixelPosition& c_rkPPosDst);
	float NEW_GetAdvancingRotationFromPixelPosition(const TPixelPosition& c_rkPPosSrc, const TPixelPosition& c_rkPPosDst);

	BOOL NEW_IsClickableDistanceDestPixelPosition(const TPixelPosition& c_rkPPosDst);
	BOOL NEW_IsClickableDistanceDestInstance(CInstanceBase& rkInstDst);

	bool NEW_GetFrontInstance(CInstanceBase** ppoutTargetInstance, float fDistance);
	void NEW_GetRandomPositionInFanRange(CInstanceBase& rkInstTarget, TPixelPosition* pkPPosDst);
	bool NEW_GetInstanceVectorInFanRange(float fSkillDistance, CInstanceBase& rkInstTarget, std::vector<CInstanceBase*>* pkVct_pkInst);
	bool NEW_GetInstanceVectorInCircleRange(float fSkillDistance, std::vector<CInstanceBase*>* pkVct_pkInst);

	void NEW_SetOwner(DWORD dwOwnerVID);
	void NEW_SyncPixelPosition(long& nPPosX, long& nPPosY);
	void NEW_SyncCurrentPixelPosition();

	void NEW_SetPixelPosition(const TPixelPosition& c_rkPPosDst);

	bool NEW_IsLastPixelPosition();
	const TPixelPosition& NEW_GetLastPixelPositionRef();

	// Battle
	BOOL isNormalAttacking();
	BOOL isComboAttacking();
	MOTION_KEY GetNormalAttackIndex();
	DWORD GetComboIndex();
	float GetAttackingElapsedTime();
	void InputNormalAttack(float fAtkDirRot);
	void InputComboAttack(float fAtkDirRot);

	void RunNormalAttack(float fAtkDirRot);
	void RunComboAttack(float fAtkDirRot, DWORD wMotionIndex);

	CInstanceBase* FindNearestVictim();
	BOOL CheckAdvancing();

	bool AvoidObject(const CGraphicObjectInstance& c_rkBGObj);
	bool IsBlockObject(const CGraphicObjectInstance& c_rkBGObj);
	void BlockMovement();

public:
	BOOL CheckAttacking(CInstanceBase& rkInstVictim);
	void ProcessHitting(DWORD dwMotionKey, CInstanceBase* pVictimInstance);
	void ProcessHitting(DWORD dwMotionKey, BYTE byEventIndex, CInstanceBase* pVictimInstance);
	void GetBlendingPosition(TPixelPosition* pPixelPosition);
	void SetBlendingPosition(const TPixelPosition& c_rPixelPosition);

	// Fishing
	void StartFishing(float frot);
	void StopFishing();
	void ReactFishing();
	void CatchSuccess();
	void CatchFail();
	BOOL GetFishingRot(int* pirot);

	// Render Mode
	void RestoreRenderMode();
	void SetAddRenderMode();
	void SetModulateRenderMode();
	void SetRenderMode(int iRenderMode);
	void SetAddColor(const D3DXCOLOR& c_rColor);

	// Position
	void SCRIPT_SetPixelPosition(float fx, float fy);
	void NEW_GetPixelPosition(TPixelPosition* pPixelPosition);

	// Rotation
	void NEW_LookAtFlyTarget();
	void NEW_LookAtDestInstance(CInstanceBase& rkInstDst);
	void NEW_LookAtDestPixelPosition(const TPixelPosition& c_rkPPosDst);

	float GetRotation();
	float GetAdvancingRotation();
	void SetRotation(float fRotation);
	void BlendRotation(float fRotation, float fBlendTime = 0.1f);

	void SetDirection(int dir);
	void BlendDirection(int dir, float blendTime);
	float GetDegreeFromDirection(int dir);

	// Motion
	// Motion Deque
	BOOL isLock();

	void SetMotionMode(int iMotionMode);
	int GetMotionMode(DWORD dwMotionIndex);

	// Motion
	// Pushing Motion
	void ResetLocalTime();
	void SetLoopMotion(WORD wMotion, float fBlendTime = 0.1f, float fSpeedRatio = 1.0f);
	void PushOnceMotion(WORD wMotion, float fBlendTime = 0.1f, float fSpeedRatio = 1.0f);
	void PushLoopMotion(WORD wMotion, float fBlendTime = 0.1f, float fSpeedRatio = 1.0f);
	void SetEndStopMotion();

	// Intersect
	bool IntersectDefendingSphere();
	bool IntersectBoundingBox();

	// Part
	//void SetParts(const WORD* c_pParts);
	void Refresh(DWORD dwMotIndex, bool isLoop);

	//void AttachEffectByID(DWORD dwParentPartIndex, const char* c_pszBoneName, DWORD dwEffectID, int dwLife = CActorInstance::EFFECT_LIFE_INFINITE); // 수명은 ms단위입니다.
	//void AttachEffectByName(DWORD dwParentPartIndex, const char* c_pszBoneName, const char* c_pszEffectName, int dwLife = CActorInstance::EFFECT_LIFE_INFINITE); // 수명은 ms단위입니다.

	float GetDistance(CInstanceBase* pkTargetInst);
	float GetDistance(const TPixelPosition& c_rPixelPosition);

	float GetBaseHeight();

	// ETC
	CActorInstance& GetGraphicThingInstanceRef();
	CActorInstance* GetGraphicThingInstancePtr();

	bool __Background_IsWaterPixelPosition(const TPixelPosition& c_rkPPos);
	bool __Background_GetWaterHeight(const TPixelPosition& c_rkPPos, float* pfHeight);

	/////////////////////////////////////////////////////////////
	void __ClearAffectFlagContainer();
	void __ClearAffects();
	/////////////////////////////////////////////////////////////

	void __SetAffect(UINT eAffect, bool isVisible);

	void SetAffectFlagContainer(const CAffectFlagContainer& c_rkAffectFlagContainer);

	void __SetNormalAffectFlagContainer(const CAffectFlagContainer& c_rkAffectFlagContainer);
	void __SetStoneSmokeFlagContainer(const CAffectFlagContainer& c_rkAffectFlagContainer);

	void SetEmoticon(UINT eEmoticon);
	void SetFishEmoticon();
#if defined(ENABLE_FISHING_RENEWAL)
	void SetFishingFailEmoticon();
#endif
	bool IsPossibleEmoticon();

protected:
	UINT __LessRenderOrder_GetLODLevel();
	void __Initialize();
	void __InitializeRotationSpeed();

	void __Create_SetName(const SCreateData& c_rkCreateData);
	void __Create_SetWarpName(const SCreateData& c_rkCreateData);

	CInstanceBase* __GetMainInstancePtr();
	CInstanceBase* __FindInstancePtr(DWORD dwVID);

	bool __FindRaceType(DWORD dwRace, BYTE* pbType);
	DWORD __GetRaceType();

	bool __IsShapeAnimalWear();
	BOOL __IsChangableWeapon(int iWeaponID);

	void __EnableSkipCollision();
	void __DisableSkipCollision();

	void __ClearMainInstance();

	void __Shaman_SetParalysis(bool isParalysis);
	void __Warrior_SetGeomgyeongAffect(bool isVisible);
	void __Assassin_SetEunhyeongAffect(bool isVisible);
	void __SetReviveInvisibilityAffect(bool isVisible);

	BOOL __CanProcessNetworkStatePacket();

	bool __IsInDustRange();

	// Emotion
	void __ProcessFunctionEmotion(DWORD dwMotionNumber, DWORD dwTargetVID, const TPixelPosition& c_rkPosDst);
	void __EnableChangingTCPState();
	void __DisableChangingTCPState();
	BOOL __IsEnableTCPProcess(UINT eCurFunc);

	bool __CanRender();
	bool __IsInViewFrustum();

	// HORSE
	void __AttachHorseSaddle();
	void __DetachHorseSaddle();

	// SOUL
#if defined(ENABLE_SOUL_SYSTEM)
	void __SetSoulAffect(UINT eAffect, bool isVisible);
#endif

	struct SHORSE
	{
		bool m_isMounting;
		CActorInstance* m_pkActor;

		SHORSE();
		~SHORSE();

		void Destroy();
		void Create(const TPixelPosition& c_rkPPos, UINT eRace, UINT eHitEffect);

		void SetAttackSpeed(UINT uAtkSpd);
		void SetMoveSpeed(UINT uMovSpd);
		void Deform();
		void Render();
		CActorInstance& GetActorRef();
		CActorInstance* GetActorPtr();

		bool IsMounting();
		bool CanAttack();
		bool CanUseSkill();

		UINT GetLevel();
		bool IsNewMount();

		void __Initialize();
	} m_kHorse;

protected:
	// Blend Mode
	void __SetBlendRenderingMode();
	void __SetAlphaValue(float fAlpha);
	float __GetAlphaValue();

	void __ComboProcess();
	void MovementProcess();
	void TodoProcess();
	void StateProcess();
	void AttackProcess();
#if defined(ENABLE_OPTIMIZATION)
	bool IsMainInstance() const; // also in __BL_GRAPHIC_ON_OFF__
	void AttackProcessOnlySelf();
#endif

	void StartWalking();
	float GetLocalTime();

	void RefreshState(DWORD dwMotIndex, bool isLoop);
	void RefreshActorInstance();

protected:
	void OnSyncing();
	void OnWaiting();
	void OnMoving();

	void NEW_SetCurPixelPosition(const TPixelPosition& c_rkPPosDst);
	void NEW_SetSrcPixelPosition(const TPixelPosition& c_rkPPosDst);
	void NEW_SetDstPixelPosition(const TPixelPosition& c_rkPPosDst);
	void NEW_SetDstPixelPositionZ(FLOAT z);

	const TPixelPosition& NEW_GetCurPixelPositionRef();
	const TPixelPosition& NEW_GetSrcPixelPositionRef();

public:
	const TPixelPosition& NEW_GetDstPixelPositionRef();

protected:
	BOOL m_isTextTail;

	// Instance Data
	std::string m_stName;

	DWORD m_awPart[CRaceData::PART_MAX_NUM];

	DWORD m_dwLevel;
#if defined(ENABLE_CONQUEROR_LEVEL)
	DWORD m_dwConquerorLevel;
#endif
#if defined(WJ_SHOW_MOB_INFO)
	DWORD m_dwAIFlag;
#endif
	DWORD m_dwEmpireID;
	DWORD m_dwGuildID;
#if defined(ENABLE_GUILD_LEADER_GRADE_NAME)
	BYTE m_bGuildLeaderGrade;
#endif
	BYTE m_bLanguage;
#if defined(ENABLE_REFINE_ELEMENT)
	BYTE m_bRefineElementType;
#endif

protected:
	CAffectFlagContainer m_kAffectFlagContainer;
	DWORD m_adwCRCAffectEffect[AFFECT_NUM];

	UINT __GetRefinedEffect(CItemData* pItem);
	void __ClearWeaponRefineEffect();
	void __ClearArmorRefineEffect();
#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
	void __ClearAcceRefineEffect();
#endif

protected:
	void __AttachSelectEffect();
	void __DetachSelectEffect();

	void __AttachTargetEffect();
	void __DetachTargetEffect();

	void __AttachEmpireEffect(DWORD eEmpire);

protected:
	struct SEffectContainer
	{
		typedef std::map<DWORD, DWORD> Dict;
		Dict m_kDct_dwEftID;
	} m_kEffectContainer;

	void __EffectContainer_Initialize();
	void __EffectContainer_Destroy();

	DWORD __EffectContainer_AttachEffect(DWORD eEffect);
	void __EffectContainer_DetachEffect(DWORD eEffect);

	SEffectContainer::Dict& __EffectContainer_GetDict();

protected:
	struct SStoneSmoke
	{
		DWORD m_dwEftID;
	} m_kStoneSmoke;

	void __StoneSmoke_Inialize();
	void __StoneSmoke_Destroy();
	void __StoneSmoke_Create(DWORD eSmoke);

protected:
	// Emoticon
	//DWORD m_adwCRCEmoticonEffect[EMOTICON_NUM];

	BYTE m_eType;
	BYTE m_eRaceType;
	DWORD m_eShape;
	DWORD m_dwRace;
	DWORD m_dwVirtualNumber;
	short m_sAlignment;
	BYTE m_byPKMode;
	bool m_isKiller;
	bool m_isPartyMember;

	// Movement
	int m_iRotatingDirection;

	DWORD m_dwAdvActorVID;
	DWORD m_dwLastDmgActorVID;

	LONG m_nAverageNetworkGap;
	DWORD m_dwNextUpdateHeightTime;

	bool m_isGoing;
	bool m_bStoneDeformedOnce;

	TPixelPosition m_kPPosDust;

	DWORD m_dwLastComboIndex;

	DWORD m_swordRefineEffectRight;
	DWORD m_swordRefineEffectLeft;
	DWORD m_armorRefineEffect;
#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
	DWORD m_acceRefineEffect;
#endif
#if defined(ENABLE_AURA_COSTUME_SYSTEM)
	DWORD m_auraRefineEffect;
#endif

	struct SMoveAfterFunc
	{
		UINT eFunc;
		UINT uArg;

		// For Emotion Function
		UINT uArgExpanded;
		TPixelPosition kPosDst;
	};

	SMoveAfterFunc m_kMovAfterFunc;

	float m_fDstRot;
	float m_fAtkPosTime;
	float m_fRotSpd;
	float m_fMaxRotSpd;

	BOOL m_bEnableTCPState;

	// Graphic Instance
	CActorInstance m_GraphicThingInstance;

protected:
	struct SCommand
	{
		DWORD m_dwChkTime;
		DWORD m_dwCmdTime;
		float m_fDstRot;
		UINT m_eFunc;
		UINT m_uArg;
		UINT m_uTargetVID;
		TPixelPosition m_kPPosDst;
	};

	typedef std::list<SCommand> CommandQueue;

	DWORD m_dwBaseChkTime;
	DWORD m_dwBaseCmdTime;

	DWORD m_dwSkipTime;

	CommandQueue m_kQue_kCmdNew;

	BOOL m_bDamageEffectType;

	struct SEffectDamage
	{
		DWORD damage;
		BYTE flag;
		BOOL bSelf;
		BOOL bTarget;
	};

	typedef std::list<SEffectDamage> CommandDamageQueue;
	CommandDamageQueue m_DamageQueue;

	void ProcessDamage();

public:
	void AddDamageEffect(DWORD damage, BYTE flag, BOOL bSelf, BOOL bTarget);

protected:
	struct SWarrior
	{
		DWORD m_dwGeomgyeongEffect;
	};

	SWarrior m_kWarrior;

	void __Warrior_Initialize();

public:
	static void ClearPVPKeySystem();

	static void InsertPVPKey(DWORD dwSrcVID, DWORD dwDstVID);
	static void InsertPVPReadyKey(DWORD dwSrcVID, DWORD dwDstVID);
	static void RemovePVPKey(DWORD dwSrcVID, DWORD dwDstVID);

	static void InsertGVGKey(DWORD dwSrcGuildVID, DWORD dwDstGuildVID);
	static void RemoveGVGKey(DWORD dwSrcGuildVID, DWORD dwDstGuildVID);

	static void InsertDUELKey(DWORD dwSrcVID, DWORD dwDstVID);

	UINT GetNameColorIndex();

	const D3DXCOLOR& GetNameColor();
	const D3DXCOLOR& GetTitleColor();

protected:
	static DWORD __GetPVPKey(DWORD dwSrcVID, DWORD dwDstVID);
	static bool __FindPVPKey(DWORD dwSrcVID, DWORD dwDstVID);
	static bool __FindPVPReadyKey(DWORD dwSrcVID, DWORD dwDstVID);
	static bool __FindGVGKey(DWORD dwSrcGuildID, DWORD dwDstGuildID);
	static bool __FindDUELKey(DWORD dwSrcGuildID, DWORD dwDstGuildID);

protected:
	CActorInstance::IEventHandler* GetEventHandlerPtr();
	CActorInstance::IEventHandler& GetEventHandlerRef();

protected:
	static float __GetBackgroundHeight(float x, float y);
	static DWORD __GetShadowMapColor(float x, float y);

public:
	static void ResetPerformanceCounter();
	static void GetInfo(std::string* pstInfo);

public:
	static CInstanceBase* New();
	static void Delete(CInstanceBase* pkInst);

	static CDynamicPool<CInstanceBase>	ms_kPool;

protected:
	static DWORD ms_dwUpdateCounter;
	static DWORD ms_dwRenderCounter;
	static DWORD ms_dwDeformCounter;

public:
	DWORD GetDuelMode();
	void SetDuelMode(DWORD type);

protected:
	DWORD m_dwDuelMode;
	DWORD m_dwEmoticonTime;

#if defined(RENDER_TARGET)
protected:
	bool m_IsAlwaysRender;

public:
	bool IsAlwaysRender();
	void SetAlwaysRender(bool val);
#endif

};

inline int RaceToJob(int race)
{
	if (race == 8)
		return 4;

	const int JOB_NUM = 4;
	return race % JOB_NUM;
}

inline int RaceToSex(int race)
{
	switch (race)
	{
	case 0:
	case 2:
	case 5:
	case 7:
	case 8:
		return 1;
	case 1:
	case 3:
	case 4:
	case 6:
		return 0;

	}
	return 0;
}
