#pragma once

#include "../GameLib/ItemData.h"
#include "../EterBase/Poly/Poly.h"

class CInstanceBase;

class CPythonSkill : public CSingleton<CPythonSkill>
{
public:
	enum
	{
		SKILL_TYPE_NONE,
		SKILL_TYPE_ACTIVE,
		SKILL_TYPE_SUPPORT,
		SKILL_TYPE_GUILD,
		SKILL_TYPE_HORSE,
		SKILL_TYPE_MAX_NUM,
	};

	enum ESkillIndexes
	{
		SKILL_RESERVED = 0,

		// A
		SKILL_SAMYEON = 1,
		SKILL_PALBANG,
		// S
		SKILL_JEONGWI,
		SKILL_GEOMKYUNG,
		SKILL_TANHWAN,

		// A
		SKILL_GIGONGCHAM = 16,
		SKILL_GYOKSAN,
		SKILL_DAEJINGAK,
		// S
		SKILL_CHUNKEON,
		SKILL_GEOMPUNG,

		// A
		SKILL_AMSEOP = 31,
		SKILL_GUNGSIN,
		SKILL_CHARYUN,
		// S
		SKILL_EUNHYUNG,
		SKILL_SANGONG,

		// A
		SKILL_YEONSA = 46,
		SKILL_KWANKYEOK,
		SKILL_HWAJO,
		// S
		SKILL_GYEONGGONG,
		SKILL_GIGUNG,

		// A
		SKILL_SWAERYUNG = 61,
		SKILL_YONGKWON,
		// S
		SKILL_GWIGEOM,
		SKILL_TERROR,
		SKILL_JUMAGAP,
		SKILL_PABEOB,

		// A
		SKILL_MARYUNG = 76,
		SKILL_HWAYEOMPOK,
		SKILL_MUYEONG,
		// S
		SKILL_MANASHILED,
		SKILL_TUSOK,
		SKILL_MAHWAN,

		// A
		SKILL_BIPABU = 91,
		SKILL_YONGBI,
		SKILL_PAERYONG,
		// S
		// SKILL_BUDONG,
		SKILL_HOSIN,
		SKILL_REFLECT,
		SKILL_GICHEON,

		// A
		SKILL_NOEJEON = 106,
		SKILL_BYEURAK,
		SKILL_CHAIN,
		// S
		SKILL_JEONGEOP,
		SKILL_KWAESOK,
		SKILL_JEUNGRYEOK,

		// 7
		SKILL_7_A_ANTI_TANHWAN = 112,
		SKILL_7_B_ANTI_AMSEOP,
		SKILL_7_C_ANTI_SWAERYUNG,
		SKILL_7_D_ANTI_YONGBI,

		// 8
		SKILL_8_A_ANTI_GIGONGCHAM,
		SKILL_8_B_ANTI_YEONSA,
		SKILL_8_C_ANTI_MAHWAN,
		SKILL_8_D_ANTI_BYEURAK,

		SKILL_LEADERSHIP = 121,
		SKILL_COMBO = 122,
		SKILL_CREATE = 123,
		SKILL_MINING = 124,

		SKILL_LANGUAGE1 = 126,
		SKILL_LANGUAGE2 = 127,
		SKILL_LANGUAGE3 = 128,
		SKILL_POLYMORPH = 129,

		SKILL_HORSE = 130,
		SKILL_HORSE_SUMMON = 131,
		SKILL_HORSE_WILDATTACK = 137,
		SKILL_HORSE_CHARGE = 138,
		SKILL_HORSE_ESCAPE = 139,
		SKILL_HORSE_WILDATTACK_RANGE = 140,

#if defined(ENABLE_PARTY_PROFICY)
		SKILL_ROLE_PROFICIENCY = 133,
#endif
#if defined(ENABLE_PARTY_INSIGHT)
		SKILL_INSIGHT = 134,
#endif

		SKILL_ADD_HP = 141,
		SKILL_RESIST_PENETRATE = 142,

		GUILD_SKILL_START = 151,
		GUILD_SKILL_EYE = 151,
		GUILD_SKILL_BLOOD = 152,
		GUILD_SKILL_BLESS = 153,
		GUILD_SKILL_SEONGHWI = 154,
		GUILD_SKILL_ACCEL = 155,
		GUILD_SKILL_BUNNO = 156,
		GUILD_SKILL_JUMUN = 157,
		GUILD_SKILL_TELEPORT = 158,
		GUILD_SKILL_DOOR = 159,
		GUILD_SKILL_END = 162,

		GUILD_SKILL_COUNT = GUILD_SKILL_END - GUILD_SKILL_START + 1,

		SKILL_CHAYEOL = 170,
		SKILL_SALPOONG = 171,
		SKILL_GONGDAB = 172,
		SKILL_PASWAE = 173,
		SKILL_JEOKRANG = 174,
		SKILL_CHEONGRANG = 175,

#if defined(ENABLE_9TH_SKILL)
		SKILL_FINISH = 176,
		SKILL_ILGWANGPYO = 177,
		SKILL_PUNGLOEPO = 178,
		SKILL_GEOMAGGWI = 179,
		SKILL_MABEOBAGGWI = 180,
		SKILL_METEO = 181,
		SKILL_CHEONUN = 182,
		SKILL_ILIPUNGU = 183,
#endif

#if defined(ENABLE_678TH_SKILL)
		SKILL_ANTI_PALBANG = 221,
		SKILL_ANTI_AMSEOP = 222,
		SKILL_ANTI_SWAERYUNG = 223,
		SKILL_ANTI_YONGBI = 224,
		SKILL_ANTI_GIGONGCHAM = 225,
		SKILL_ANTI_HWAJO = 226,
		SKILL_ANTI_MARYUNG = 227,
		SKILL_ANTI_BYEURAK = 228,
		SKILL_ANTI_SALPOONG = 229,
		SKILL_HELP_PALBANG = 236,
		SKILL_HELP_AMSEOP = 237,
		SKILL_HELP_SWAERYUNG = 238,
		SKILL_HELP_YONGBI = 239,
		SKILL_HELP_GIGONGCHAM = 240,
		SKILL_HELP_HWAJO = 241,
		SKILL_HELP_MARYUNG = 242,
		SKILL_HELP_BYEURAK = 243,
		SKILL_HELP_SALPOONG = 244,
#endif

#if defined(ENABLE_CONQUEROR_LEVEL)
		SKILL_HIT = 246,
#endif
	};

	enum ESkillTableTokenType
	{
		TABLE_TOKEN_TYPE_VNUM,
		TABLE_TOKEN_TYPE_NAME,
		TABLE_TOKEN_TYPE_TYPE,
		TABLE_TOKEN_TYPE_LEVEL_STEP,
		TABLE_TOKEN_TYPE_MAX_LEVEL,
		TABLE_TOKEN_TYPE_LEVEL_LIMIT,
		TABLE_TOKEN_TYPE_POINT_ON,
		TABLE_TOKEN_TYPE_POINT_POLY,
		TABLE_TOKEN_TYPE_SP_COST_POLY,
		TABLE_TOKEN_TYPE_DURATION_POLY,
		TABLE_TOKEN_TYPE_DURATION_SP_COST_POLY,
		TABLE_TOKEN_TYPE_COOLDOWN_POLY,
		TABLE_TOKEN_TYPE_MASTER_BONUS_POLY,
		TABLE_TOKEN_TYPE_ATTACK_GRADE_POLY,
		TABLE_TOKEN_TYPE_FLAG,
		TABLE_TOKEN_TYPE_AFFECT_FLAG,
		TABLE_TOKEN_TYPE_POINT_ON2,
		TABLE_TOKEN_TYPE_POINT_POLY2,
		TABLE_TOKEN_TYPE_DURATION_POLY2,
		TABLE_TOKEN_TYPE_AFFECT_FLAG2,
		TABLE_TOKEN_TYPE_PREREQUISITE_SKILL_VNUM,
		TABLE_TOKEN_TYPE_PREREQUISITE_SKILL_LEVEL,
		TABLE_TOKEN_TYPE_SKILL_TYPE,
		TABLE_TOKEN_TYPE_MAX_HIT,
		TABLE_TOKEN_TYPE_SPLASH_AROUND_DAMAGE_ADJUST_POLY,
		TABLE_TOKEN_TYPE_TARGET_RANGE,
		TABLE_TOKEN_TYPE_SPLASH_RANGE,
		TABLE_TOKEN_TYPE_MAX_NUM,
	};

	enum ESkillDescTokenType
	{
		DESC_TOKEN_TYPE_VNUM,
		DESC_TOKEN_TYPE_JOB,
		DESC_TOKEN_TYPE_NAME1,
		DESC_TOKEN_TYPE_NAME2,
		DESC_TOKEN_TYPE_NAME3,
		DESC_TOKEN_TYPE_DESCRIPTION,
		DESC_TOKEN_TYPE_CONDITION1,
		DESC_TOKEN_TYPE_CONDITION2,
		DESC_TOKEN_TYPE_CONDITION3,
		DESC_TOKEN_TYPE_CONDITION4,
		DESC_TOKEN_TYPE_ATTRIBUTE,
		DESC_TOKEN_TYPE_WEAPON,
		DESC_TOKEN_TYPE_ICON_NAME,
		DESC_TOKEN_TYPE_MOTION_INDEX,
		DESC_TOKEN_TYPE_MOTION_INDEX_GRADE_NUM,
		DESC_TOKEN_TYPE_TARGET_COUNT_FORMULA,
		DESC_TOKEN_TYPE_MOTION_LOOP_COUNT_FORMULA,
		DESC_TOKEN_TYPE_AFFECT_DESCRIPTION_1,
		DESC_TOKEN_TYPE_AFFECT_MIN_1,
		DESC_TOKEN_TYPE_AFFECT_MAX_1,
		DESC_TOKEN_TYPE_AFFECT_DESCRIPTION_2,
		DESC_TOKEN_TYPE_AFFECT_MIN_2,
		DESC_TOKEN_TYPE_AFFECT_MAX_2,
		DESC_TOKEN_TYPE_AFFECT_DESCRIPTION_3,
		DESC_TOKEN_TYPE_AFFECT_MIN_3,
		DESC_TOKEN_TYPE_AFFECT_MAX_3,
		DESC_TOKEN_TYPE_AFFECT_DESCRIPTION_4,
		DESC_TOKEN_TYPE_AFFECT_MIN_4,
		DESC_TOKEN_TYPE_AFFECT_MAX_4,
		DESC_TOKEN_TYPE_LEVEL_LIMIT,
		DESC_TOKEN_TYPE_MAX_LEVEL,
		DESC_TOKEN_TYPE_MAX_NUM,

		CONDITION_COLUMN_COUNT = 4,
		AFFECT_COLUMN_COUNT = 4,
		AFFECT_STEP_COUNT = 3,
	};

	enum
	{
		SKILL_ATTRIBUTE_NEED_TARGET = (1 << 0),
		SKILL_ATTRIBUTE_TOGGLE = (1 << 1),
		SKILL_ATTRIBUTE_WEAPON_LIMITATION = (1 << 2),
		SKILL_ATTRIBUTE_MELEE_ATTACK = (1 << 3),
		SKILL_ATTRIBUTE_USE_HP = (1 << 4),
		SKILL_ATTRIBUTE_CAN_CHANGE_DIRECTION = (1 << 5),
		SKILL_ATTRIBUTE_STANDING_SKILL = (1 << 6),
		SKILL_ATTRIBUTE_ONLY_FOR_ALLIANCE = (1 << 7),
		SKILL_ATTRIBUTE_CAN_USE_FOR_ME = (1 << 8),
		SKILL_ATTRIBUTE_NEED_CORPSE = (1 << 9),
		SKILL_ATTRIBUTE_FAN_RANGE = (1 << 10),
		SKILL_ATTRIBUTE_CAN_USE_IF_NOT_ENOUGH = (1 << 11),
		SKILL_ATTRIBUTE_NEED_EMPTY_BOTTLE = (1 << 12),
		SKILL_ATTRIBUTE_NEED_POISON_BOTTLE = (1 << 13),
		SKILL_ATTRIBUTE_ATTACK_SKILL = (1 << 14),
		SKILL_ATTRIBUTE_TIME_INCREASE_SKILL = (1 << 15), // 증지술 전용 attribute
		SKILL_ATTRIBUTE_CHARGE_ATTACK = (1 << 16),
		SKILL_ATTRIBUTE_PASSIVE = (1 << 17),
		SKILL_ATTRIBUTE_CANNOT_LEVEL_UP = (1 << 18),
		SKILL_ATTRIBUTE_ONLY_FOR_GUILD_WAR = (1 << 19),
		SKILL_ATTRIBUTE_MOVING_SKILL = (1 << 20),
		SKILL_ATTRIBUTE_HORSE_SKILL = (1 << 21),
		SKILL_ATTRIBUTE_CIRCLE_RANGE = (1 << 22),
		SKILL_ATTRIBUTE_SEARCH_TARGET = (1 << 23),
		SKILL_ATTRIBUTE_IGNORE_BLOCK = (1 << 24),
	};

	enum
	{
		SKILL_NEED_WEAPON_SWORD = (1 << CItemData::WEAPON_SWORD),
		SKILL_NEED_WEAPON_DAGGER = (1 << CItemData::WEAPON_DAGGER),
		SKILL_NEED_WEAPON_BOW = (1 << CItemData::WEAPON_BOW),
		SKILL_NEED_WEAPON_TWO_HANDED = (1 << CItemData::WEAPON_TWO_HANDED),
		SKILL_NEED_WEAPON_DOUBLE_SWORD = (1 << CItemData::WEAPON_DAGGER),
		SKILL_NEED_WEAPON_BELL = (1 << CItemData::WEAPON_BELL),
		SKILL_NEED_WEAPON_FAN = (1 << CItemData::WEAPON_FAN),
		SKILL_NEED_WEAPON_ARROW = (1 << CItemData::WEAPON_ARROW),
		SKILL_NEED_WEAPON_MOUNT_SPEAR = (1 << CItemData::WEAPON_MOUNT_SPEAR),
		SKILL_NEED_WEAPON_CLAW = (1 << CItemData::WEAPON_CLAW),
		SKILL_NEED_WEAPON_EMPTY_HAND = (1 << CItemData::WEAPON_NONE),
	};

	enum
	{
		VALUE_TYPE_FREE,
		VALUE_TYPE_MIN,
		VALUE_TYPE_MAX,
	};

	enum
	{
		SKILL_GRADE_COUNT = 3,
		SKILL_EFFECT_COUNT = 4, // 스킬은 초,중,고급 이외에 마스터일때 이펙트 추가.
		SKILL_GRADE_STEP_COUNT = 20,
		SKILL_GRADEGAP = 25,
	};

	typedef struct SAffectData
	{
		std::string strAffectDescription;
		std::string strAffectMinFormula;
		std::string strAffectMaxFormula;
	} TAffectData;
	typedef struct SAffectDataNew
	{
		std::string strPointType;
		std::string strPointPoly;
	} TAffectDataNew;
	typedef struct SRequireStatData
	{
		BYTE byPoint;
		BYTE byLevel;
	} TRequireStatData;
	typedef struct SGradeData
	{
		std::string strName;
		CGraphicImage* pImage;
		WORD wMotionIndex;
	} TGradeData;
	typedef struct SSkillData
	{
		static DWORD MELEE_SKILL_TARGET_RANGE;
		// Functions
		SSkillData();
		DWORD GetTargetRange() const;
		BOOL CanChangeDirection();
		BOOL IsFanRange();
		BOOL IsCircleRange();
		BOOL IsAutoSearchTarget();
		BOOL IsNeedTarget();
		BOOL IsNeedCorpse();
		BOOL IsToggleSkill();
		BOOL IsUseHPSkill();
		BOOL IsStandingSkill();
		BOOL CanUseWeaponType(DWORD dwWeaponType);
		BOOL IsOnlyForAlliance();
		BOOL CanUseForMe();
		BOOL CanUseIfNotEnough();
		BOOL IsNeedEmptyBottle();
		BOOL IsNeedPoisonBottle();
		BOOL IsNeedBow();
		BOOL IsAttackSkill();
		BOOL IsHorseSkill();
		BOOL IsMovingSkill();
		BOOL IsTimeIncreaseSkill();
		BOOL IsIgnoreBlock();
		BOOL IsMeleeSkill();
		BOOL IsChargeSkill();
		BOOL IsOnlyForGuildWar();

		bool GetState(const char* c_szStateName, int* piState, int iMinMaxType = VALUE_TYPE_FREE);
		float ProcessFormula(CPoly* pPoly, float fSkillLevel = 0.0f, int iMinMaxType = VALUE_TYPE_FREE);
		const char* GetAffectDescription(DWORD dwIndex, float fSkillLevel);
		DWORD GetSkillCoolTime(float fSkillPoint);
		int GetNeedSP(float fSkillPoint);
		DWORD GetContinuationSP(float fSkillPoint);
		DWORD GetMotionLoopCount(float fSkillPoint);
		DWORD GetTargetCount(float fSkillPoint);
		DWORD GetDuration(float fSkillPoint);
		DWORD GetSkillMotionIndex(int iGrade = -1);
		BYTE GetMaxLevel();
		BYTE GetLevelUpPoint();
		bool IsCanUseSkill();
		BOOL IsNoMotion();

		const std::string GetName() const;
		BYTE GetType() const;

		///////////////////////////////////////////////////////////////////////////////////////
		///////////////////////////////////////////////////////////////////////////////////////

		// Variable
		BYTE byType;
		DWORD dwSkillIndex;
		BYTE byMaxLevel;
		BYTE byLevelUpPoint;
		BYTE byLevelLimit;
		BOOL bNoMotion;

		std::string strName;
		std::string strIconFileName;
		std::string strDescription;
		std::string strMotionScriptFileName;

		std::vector<std::string> ConditionDataVector;
		std::vector<TAffectData> AffectDataVector;
		std::vector<TAffectDataNew> AffectDataNewVector;
		std::vector<TRequireStatData> RequireStatDataVector;
		std::string strCoolTimeFormula;
		std::string strTargetCountFormula;
		std::string strMotionLoopCountFormula;
		std::string strNeedSPFormula;
		std::string strContinuationSPFormula;
		std::string strDuration;

		DWORD dwSkillAttribute;
		DWORD dwNeedWeapon;
		DWORD dwTargetRange;
		WORD wMotionIndex; // 없어질 변수
		WORD wMotionIndexForMe; // 없어질 변수

		BOOL isRequirement;
		std::string strRequireSkillName;
		BYTE byRequireSkillLevel;

		TGradeData GradeData[SKILL_EFFECT_COUNT];

		CGraphicImage* pImage;

		/////

		static std::map<std::string, DWORD> ms_StatusNameMap;
		static std::map<std::string, DWORD> ms_NewMinStatusNameMap;
		static std::map<std::string, DWORD> ms_NewMaxStatusNameMap;
		static DWORD ms_dwTimeIncreaseSkillNumber;
	} TSkillData;

	typedef std::map<DWORD, TSkillData> TSkillDataMap;
	typedef std::map<DWORD, DWORD> TSkillMotionIndexMap;
	typedef std::map<std::string, std::string> TPathNameMap;

public:
	CPythonSkill();
	virtual ~CPythonSkill();

	void Destroy();
	bool RegisterSkill(DWORD dwSkillIndex, const char* c_szFileName);
	bool RegisterSkillTable(const char* c_szFileName);
	bool RegisterSkillDesc(const char* c_szFileName);
	BOOL GetSkillData(DWORD dwSkillIndex, TSkillData** ppSkillData);
	bool GetSkillDataByName(const char* c_szName, TSkillData** ppSkillData);

	void SetPathName(const char* c_szFileName);
	const char* GetPathName();

	void TEST();

protected:
	void __RegisterGradeIconImage(TSkillData& rData, const char* c_szHeader, const char* c_szImageName);
	void __RegisterNormalIconImage(TSkillData& rData, const char* c_szHeader, const char* c_szImageName);

protected:
	TSkillDataMap m_SkillDataMap;

	std::string m_strPathName;

	std::map<std::string, DWORD> m_SkillTypeIndexMap;
	std::map<std::string, DWORD> m_SkillAttributeIndexMap;
	std::map<std::string, DWORD> m_SkillNeedWeaponIndexMap;
	std::map<std::string, DWORD> m_SkillWeaponTypeIndexMap;
	TPathNameMap m_PathNameMap;
};

#if defined(ENABLE_GROWTH_PET_SYSTEM)
class CPythonSkillPet : public CSingleton<CPythonSkillPet>
{
public:
	enum
	{
		SKILLPET_TYPE_NONE,
		SKILLPET_TYPE_PASSIVE,
		SKILLPET_TYPE_AUTO,
		SKILLPET_TYPE_MAX_NUM,
	};

	enum ESkillPetDescTokenType
	{
		DESCPET_TOKEN_TYPE_VNUM,
		DESCPET_TOKEN_TYPE_NAME,
		DESCPET_TOKEN_TYPE_ICON_NAME,
		DESCPET_TOKEN_TYPE,
		DESCPET_TOKEN_TYPE_DESCRIPTION,
		DESCPET_TOKEN_TYPE_DELAY,
		DESCPET_TOKEN_TYPE_MAX_NUM,

		CONDITIONPET_COLUMN_COUNT = 3,
		AFFECTPET_COLUMN_COUNT = 3,
		AFFECTPET_STEP_COUNT = 3,
	};

	int petslot[3];

typedef struct SSkillDataPet
{
	// Functions
	SSkillDataPet();
	///////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////

	// Variable
	uint32_t dwSkillIndex;
	std::string strName;
	std::string strIconFileName;
	uint8_t byType;
	std::string strDescription;
	uint32_t dwskilldelay;

	CGraphicImage* pImage;
	/////

} TSkillDataPet;

typedef std::map<uint32_t, TSkillDataPet> TSkillDataPetMap;

public:
	CPythonSkillPet();
	virtual ~CPythonSkillPet();

	void SetSkillbySlot(int slot, int skillIndex);


	BOOL GetSkillIndex(int slot, int* skillIndex);
	BOOL GetSkillData(uint32_t dwSkillIndex, TSkillDataPet** ppSkillData);
	void Destroy();
	bool RegisterSkillPet(const char* c_szFileName);

protected:
	//void __RegisterGradeIconImage(TSkillDataPet & rData, const char * c_szHeader, const char * c_szImageName);
	void __RegisterNormalIconImage(TSkillDataPet& rData, const char* c_szHeader, const char* c_szImageName);

protected:
	TSkillDataPetMap m_SkillDataPetMap;
	std::map<std::string, uint32_t> m_SkillPetTypeIndexMap;
};
#endif
