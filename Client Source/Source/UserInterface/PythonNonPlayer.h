#pragma once

#include "StdAfx.h"

/*
* NPC
*/
#include <unordered_map>

class CPythonNonPlayer : public CSingleton<CPythonNonPlayer>
{
public:
	enum EClickEvent
	{
		ON_CLICK_EVENT_NONE = 0,
		ON_CLICK_EVENT_BATTLE = 1,
		ON_CLICK_EVENT_SHOP = 2,
		ON_CLICK_EVENT_TALK = 3,
		ON_CLICK_EVENT_VEHICLE = 4,

		ON_CLICK_EVENT_MAX_NUM,
	};

#if defined(WJ_SHOW_MOB_INFO)
	enum EMobAIFlags
	{
		AIFLAG_AGGRESSIVE = (1 << 0),
		AIFLAG_NOMOVE = (1 << 1),
		AIFLAG_COWARD = (1 << 2),
		AIFLAG_NOATTACKSHINSU = (1 << 3),
		AIFLAG_NOATTACKCHUNJO = (1 << 4),
		AIFLAG_NOATTACKJINNO = (1 << 5),
		AIFLAG_ATTACKMOB = (1 << 6),
		AIFLAG_BERSERK = (1 << 7),
		AIFLAG_STONESKIN = (1 << 8),
		AIFLAG_GODSPEED = (1 << 9),
		AIFLAG_DEATHBLOW = (1 << 10),
		AIFLAG_REVIVE = (1 << 11),
		AIFLAG_HEALER = (1 << 12),
		AIFLAG_COUNT = (1 << 13),
		AIFLAG_NORECOVERY = (1 << 14),
		AIFLAG_REFLECT = (1 << 15),
		AIFLAG_FALL = (1 << 16),
		AIFLAG_VIT = (1 << 17),
		AIFLAG_RATTSPEED = (1 << 18),
		AIFLAG_RCASTSPEED = (1 << 19),
		AIFLAG_RHP_REGEN = (1 << 20),
		AIFLAG_TIMEVIT = (1 << 21),
		UNKNOWN_MOB_AIFLAG1 = (1 << 22),
		UNKNOWN_MOB_AIFLAG2 = (1 << 23),
		UNKNOWN_MOB_AIFLAG3 = (1 << 24),
		UNKNOWN_MOB_AIFLAG4 = (1 << 25),
	};
#endif

	enum EMobRanks
	{
		MOB_RANK_PAWN,
		MOB_RANK_S_PAWN,
		MOB_RANK_KNIGHT,
		MOB_RANK_S_KNIGHT,
		MOB_RANK_BOSS,
		MOB_RANK_KING,
		MOB_RANK_MAX_NUM
	};

	enum EMobImmuneFlags
	{
		IMMUNE_STUN = (1 << 0),
		IMMUNE_SLOW = (1 << 1),
		IMMUNE_FALL = (1 << 2),
		IMMUNE_CURSE = (1 << 3),
		IMMUNE_POISON = (1 << 4),
		IMMUNE_TERROR = (1 << 5),
		IMMUNE_REFLECT = (1 << 6),
		UNK_IMMUNE_FLAG = (1 << 7),
		UNK_IMMUNE_FLAG1 = (1 << 8),
		UNK_IMMUNE_FLAG2 = (1 << 9),
		UNK_IMMUNE_FLAG3 = (1 << 10),
		UNK_IMMUNE_FLAG4 = (1 << 11),
		UNK_IMMUNE_FLAG5 = (1 << 12),
		UNK_IMMUNE_FLAG6 = (1 << 13),
		UNK_IMMUNE_FLAG7 = (1 << 14),
		UNK_IMMUNE_FLAG8 = (1 << 15),
		UNK_IMMUNE_FLAG9 = (1 << 16),
	};

	enum ERaceFlags
	{
		RACE_FLAG_ANIMAL = (1 << 0),
		RACE_FLAG_UNDEAD = (1 << 1),
		RACE_FLAG_DEVIL = (1 << 2),
		RACE_FLAG_HUMAN = (1 << 3),
		RACE_FLAG_ORC = (1 << 4),
		RACE_FLAG_MILGYO = (1 << 5),
		RACE_FLAG_INSECT = (1 << 6),
		RACE_FLAG_DESERT = (1 << 7),
		RACE_FLAG_TREE = (1 << 8),
		RACE_FLAG_DECO = (1 << 9),
		RACE_FLAG_HIDE = (1 << 10),
#if defined(ENABLE_ELEMENT_ADD)
		RACE_FLAG_ATT_CZ = (1 << 11),
#endif
		RACE_FLAG_AWEAKEN = (1 << 12),
		RACE_FLAG_SUNGMAHEE = (1 << 13),
		RACE_FLAG_OUTPOST = (1 << 14),
		RACE_FLAG_UNKNOWN_1 = (1 << 15),
		RACE_FLAG_UNKNOWN_2 = (1 << 16),
	};

	enum EMobEnchants
	{
		MOB_ENCHANT_CURSE,
		MOB_ENCHANT_SLOW,
		MOB_ENCHANT_POISON,
		MOB_ENCHANT_STUN,
		MOB_ENCHANT_CRITICAL,
		MOB_ENCHANT_PENETRATE,
		MOB_ENCHANTS_MAX_NUM
	};

	enum EMobResists
	{
		MOB_RESIST_FIST,
		MOB_RESIST_SWORD,
		MOB_RESIST_TWOHAND,
		MOB_RESIST_DAGGER,
		MOB_RESIST_BELL,
		MOB_RESIST_FAN,
		MOB_RESIST_BOW,
		MOB_RESIST_CLAW,

		MOB_RESIST_FIRE,
		MOB_RESIST_ELECT,
		MOB_RESIST_MAGIC,
		MOB_RESIST_WIND,
		MOB_RESIST_POISON,
		MOB_RESIST_BLEEDING,

		MOB_RESISTS_MAX_NUM
	};

#if defined(ENABLE_ELEMENT_ADD)
	enum EMobElements
	{
		MOB_ELEMENT_ELECT,
		MOB_ELEMENT_FIRE,
		MOB_ELEMENT_ICE,
		MOB_ELEMENT_EARTH,
		MOB_ELEMENT_WIND,
		MOB_ELEMENT_DARK,
		MOB_ELEMENT_MAX_NUM
	};
#endif


	enum EMobMaxNum
	{
		MOB_ATTRIBUTE_MAX_NUM = 12,
		MOB_SKILL_MAX_NUM = 5
	};

#pragma pack(push)
#pragma pack(1)
	typedef struct SMobSkillLevel
	{
		DWORD dwVnum;
		BYTE bLevel;
	} TMobSkillLevel;

	typedef struct SMobTable
	{
		DWORD dwVnum;
		char szName[CHARACTER_NAME_MAX_LEN + 1];
		char szLocaleName[CHARACTER_NAME_MAX_LEN + 1];

		BYTE bType; // Monster, NPC
		BYTE bRank; // PAWN, KNIGHT, KING
		BYTE bBattleType; // MELEE, etc..
		BYTE bLevel; // Level
		BYTE bScale; // Scale
		BYTE bSize;

		DWORD dwGoldMin;
		DWORD dwGoldMax;
		DWORD dwExp;
		DWORD dwSungMaExp;
		uint64_t dwMaxHP;
		BYTE bRegenCycle;
		BYTE bRegenPercent;
		WORD wDef;

		DWORD dwAIFlag;
		DWORD dwRaceFlag;
		DWORD dwImmuneFlag;

		BYTE bStr, bDex, bCon, bInt;
		BYTE bSungMaSt, bSungMaDx, bSungMaHt, bSungMaIq;
		DWORD dwDamageRange[2];

		short sAttackSpeed;
		short sMovingSpeed;
		BYTE bAggresiveHPPct;
		WORD wAggressiveSight;
		WORD wAttackRange;

		char cEnchants[MOB_ENCHANTS_MAX_NUM];
		char cResists[MOB_RESISTS_MAX_NUM];
		char cElements[MOB_ELEMENT_MAX_NUM];
		char cResistDark, cResistIce, cResistEarth;

		DWORD dwResurrectionVnum;
		DWORD dwDropItemVnum;

		BYTE bMountCapacity;
		BYTE bOnClickType;

		BYTE bEmpire;
		char szFolder[64 + 1];

		float fDamMultiply;

		DWORD dwSummonVnum;
		DWORD dwDrainSP;
		DWORD dwMonsterColor;
		DWORD dwPolymorphItemVnum;

		TMobSkillLevel Skills[MOB_SKILL_MAX_NUM];

		BYTE bBerserkPoint;
		BYTE bStoneSkinPoint;
		BYTE bGodSpeedPoint;
		BYTE bDeathBlowPoint;
		BYTE bRevivePoint;

		BYTE bHealPoint;
		BYTE bRAttSpeedPoint;
		BYTE bRCastSpeedPoint;
		BYTE bRHPRegenPoint;
		float fHitRange;
	} TMobTable;
#pragma pack(pop)

	typedef std::list<TMobTable*> TMobTableList;
	typedef std::map<DWORD, TMobTable*> TNonPlayerDataMap;

public:
	CPythonNonPlayer(void);
	virtual ~CPythonNonPlayer(void);

	void Clear();
	void Destroy();

	bool LoadNonPlayerData(const char* c_szFileName);

	const TMobTable* GetTable(DWORD dwVnum);
	bool GetName(DWORD dwVnum, const char** c_pszName);
	bool GetInstanceType(DWORD dwVnum, BYTE* pbType);
	BYTE GetEventType(DWORD dwVnum);
	BYTE GetEventTypeByVID(DWORD dwVID);
	DWORD GetMonsterColor(DWORD dwVnum);
	const char* GetMonsterName(DWORD dwVnum);
	DWORD GetMobAIFlag(DWORD dwVnum);
	DWORD GetMobLevel(DWORD dwVnum);
	DWORD GetMobRank(DWORD dwVnum);
	DWORD GetMobType(DWORD dwVnum);
	float GetMonsterHitRange(DWORD dwVnum);
	BYTE GetMonsterRank(DWORD dwVnum);
	
	bool IsImmuneFlagByVnum(DWORD dwVnum, DWORD dwImmuneFlag);


	BYTE GetMonsterScalePercent(DWORD dwVnum);

	// Function for outer
	void GetMatchableMobList(int iLevel, int iInterval, TMobTableList* pMobTableList);

protected:
	TNonPlayerDataMap m_NonPlayerDataMap;
#if defined(ENABLE_SEND_TARGET_INFO)
public:
	enum EMonsterItemDrop
	{
		MAX_MOB_ITEM_DROP_GRID_SLOT_X = 5,
		MAX_MOB_ITEM_DROP_GRID_SLOT_Y = 8,
		MAX_MOB_ITEM_DROP_GRID_SIZE = MAX_MOB_ITEM_DROP_GRID_SLOT_X * MAX_MOB_ITEM_DROP_GRID_SLOT_Y,
	};

	struct SMobItemDrop
	{
		DWORD dwVnum;
		WORD wCount;
	};

	using TMobDropItemVec = std::vector<SMobItemDrop>;
	using TMobDropItemMap = std::unordered_map<DWORD, TMobDropItemVec>;

public:
	BOOL SelectMobData(DWORD dwRaceVnum);
	const TMobTable* GetSelectedMobDataPointer();

	void AddItemDrop(const DWORD dwRaceVnum, const DWORD dwVnum, const WORD wCount);
	void ClearItemDrop();

	TMobDropItemVec* GetItemDropVec(const DWORD dwVnum);

	void SetDropMetinStone(bool bDropMetinStone) { m_bDropMetinStone = bDropMetinStone; }
	bool GetDropMetinStone() const { return m_bDropMetinStone; }

protected:
	const TMobTable* m_pSelectedMobData;
	TMobDropItemMap m_MobItemDropMap;
	bool m_bDropMetinStone;
#endif
};
