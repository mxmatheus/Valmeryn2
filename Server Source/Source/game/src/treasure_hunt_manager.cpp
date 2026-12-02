#include "stdafx.h"
#if defined(__TREASURE_HUNT__)

#include "treasure_hunt_manager.h"

#include "../../common/length.h"

#include "buffer_manager.h"
#include "char.h"
#include "char_manager.h"
#include "config.h"
#include "desc_client.h"
#include "desc_manager.h"
#include "item.h"
#include "packet.h"
#include "p2p.h"
#include "questmanager.h"
#include "sectree_manager.h"
#include "target.h"
#include "utils.h"
#include "vector.h"
#include "motion.h"
#include "event.h"
#include "text_file_loader.h"
#include "locale_service.h"

#include <fstream>

#if defined(__RANKING_SYSTEM__)
#include "Ranking.h"
#endif

#ifdef ENABLE_EVENT_SYSTEM
#include "auto_event_list.h"
#endif

namespace
{
	std::string GetLocaleParentPath(const std::string& stBase)
	{
		if (stBase.empty())
			return std::string();

		const std::size_t slash = stBase.find_last_of("/\\");
		if (slash == std::string::npos)
			return std::string();

		return stBase.substr(0, slash);
	}

	void AppendLocalePathCandidate(std::vector<std::string>& out, const std::string& stDir, const char* szFilename)
	{
		if (stDir.empty() || !szFilename || !*szFilename)
			return;

		out.push_back(stDir + "/" + szFilename);
		out.push_back(std::string("share/") + stDir + "/" + szFilename);
	}

	// LocaleService_GetBasePath() hangi dil klasorunu verirse versin (uk, turkey, de, ...)
	// yalnizca <base>/<subdir>/ ve gerekiyorsa <parent>/common/ (global common) aranir.
	void AppendLocaleSubdirCandidates(std::vector<std::string>& out, const char* szSubdir, const char* szFilename)
	{
		const std::string base = LocaleService_GetBasePath();
		if (base.empty() || !szSubdir || !*szSubdir || !szFilename || !*szFilename)
			return;

		AppendLocalePathCandidate(out, base + "/" + szSubdir, szFilename);

		if (strcmp(szSubdir, "common") == 0)
		{
			// locale/<service>/../common  ==  locale/common  (dil bagimsiz ortak klasor)
			AppendLocalePathCandidate(out, base + "/../common", szFilename);

			const std::string parent = GetLocaleParentPath(base);
			if (!parent.empty())
				AppendLocalePathCandidate(out, parent + "/common", szFilename);
		}
	}

	void AppendTreasureHuntCommonCandidates(std::vector<std::string>& out, const char* szFilename)
	{
		AppendLocaleSubdirCandidates(out, "common", szFilename);
	}

	std::string TrimLine(const std::string& stLine)
	{
		size_t begin = 0;
		while (begin < stLine.size() && (stLine[begin] == ' ' || stLine[begin] == '\t' || stLine[begin] == '\r'))
			++begin;

		size_t end = stLine.size();
		while (end > begin && (stLine[end - 1] == ' ' || stLine[end - 1] == '\t' || stLine[end - 1] == '\r'))
			--end;

		return stLine.substr(begin, end - begin);
	}

	bool LoadTreasureHuntTxtLines(const char* szFilename, std::string& outPath, std::vector<std::string>& outLines)
	{
		std::vector<std::string> candidates;
		AppendTreasureHuntCommonCandidates(candidates, szFilename);

		for (size_t i = 0; i < candidates.size(); ++i)
		{
			std::ifstream ifs(candidates[i].c_str());
			if (!ifs.is_open())
				continue;

			outPath = candidates[i];
			outLines.clear();
			std::string stLine;
			while (std::getline(ifs, stLine))
				outLines.push_back(stLine);
			return !outLines.empty();
		}

		if (!candidates.empty())
			outPath = candidates[0];
		return false;
	}

	struct TLocalRewardEntry
	{
		DWORD dwVnum;
		WORD wCount;
	};

	struct TLocalRoundRewardCfg
	{
		DWORD dwVnum;
		WORD wCount;
		bool bGuaranteed;
		int iGlobalLimit;
		int iProbability;
		bool bIsAffect;
		int iFirstCome;
		DWORD dwAffectType;
		int iPointType;
		int iApplyPoint;
		int iFlag;
		int iDuration;
	};

	struct TLocalRoundCfg
	{
		int iRandomPick;
		std::vector<TLocalRoundRewardCfg> vecRewards;
	};

	bool ParseEventRewardGroup(const std::vector<std::string>& lines, TLocalRewardEntry* outTable)
	{
		bool bInGroup = false;
		bool bParsedAny = false;

		for (size_t i = 0; i < lines.size(); ++i)
		{
			const std::string stLine = TrimLine(lines[i]);
			if (stLine.empty() || stLine[0] == '#')
				continue;

			if (!bInGroup)
			{
				if (stLine.find("Group") != std::string::npos && stLine.find("event_reward") != std::string::npos)
					bInGroup = true;
				continue;
			}

			if (stLine == "}")
				break;

			int iIndex = 0;
			DWORD dwVnum = 0;
			int iCount = 0;
			if (sscanf(stLine.c_str(), "%d %u %d", &iIndex, &dwVnum, &iCount) < 3)
				continue;
			if (iIndex < 0 || iIndex >= TREASURE_HUNT_REWARD_LIST_COUNT)
				continue;
			if (iCount < 1)
				iCount = 1;

			outTable[iIndex].dwVnum = dwVnum;
			outTable[iIndex].wCount = static_cast<WORD>(iCount);
			bParsedAny = true;
		}

		return bParsedAny;
	}

	bool ParseAccumulatedRewardGroup(const std::vector<std::string>& lines, TLocalRoundCfg* outRounds)
	{
		bool bInRoot = false;
		bool bInRound = false;
		bool bInRandom = false;
		bool bInAffect = false;
		int iRoundIndex = -1;

		for (size_t i = 0; i < lines.size(); ++i)
		{
			const std::string stLine = TrimLine(lines[i]);
			if (stLine.empty() || stLine[0] == '#')
				continue;

			if (!bInRoot)
			{
				if (stLine.find("Group") != std::string::npos && stLine.find("event_accumulated_reward_list") != std::string::npos)
					bInRoot = true;
				continue;
			}

			if (stLine == "}")
			{
				if (bInRandom || bInAffect)
				{
					bInRandom = false;
					bInAffect = false;
					continue;
				}
				if (bInRound)
				{
					bInRound = false;
					iRoundIndex = -1;
					continue;
				}
				break;
			}

			if (stLine.find("Group random_reward") != std::string::npos)
			{
				bInRandom = true;
				bInAffect = false;
				continue;
			}

			if (stLine.find("Group affect_reward") != std::string::npos)
			{
				bInAffect = true;
				bInRandom = false;
				continue;
			}

			if (!bInRound && stLine.find("Group") != std::string::npos)
			{
				int iRoundNo = 0;
				if (sscanf(stLine.c_str(), "Group %d", &iRoundNo) == 1)
				{
					iRoundIndex = iRoundNo - 1;
					if (iRoundIndex >= 0 && iRoundIndex < TREASURE_HUNT_MAX_ROUND)
					{
						outRounds[iRoundIndex].iRandomPick = 1;
						outRounds[iRoundIndex].vecRewards.clear();
						bInRound = true;
					}
				}
				continue;
			}

			if (!bInRound || iRoundIndex < 0 || iRoundIndex >= TREASURE_HUNT_MAX_ROUND)
				continue;

			TLocalRoundCfg& cfg = outRounds[iRoundIndex];
			if (cfg.vecRewards.size() >= TREASURE_HUNT_ROUND_REWARD_MAX)
				continue;

			if (bInAffect)
			{
				int iDummy = 0;
				TLocalRoundRewardCfg entry;
				memset(&entry, 0, sizeof(entry));
				entry.bIsAffect = true;
				entry.bGuaranteed = true;
				if (sscanf(stLine.c_str(), "%d %d %u %d %d %d %d",
					&iDummy,
					&entry.iFirstCome,
					&entry.dwAffectType,
					&entry.iPointType,
					&entry.iApplyPoint,
					&entry.iFlag,
					&entry.iDuration) >= 7)
				{
					cfg.vecRewards.push_back(entry);
				}
				continue;
			}

			if (bInRandom)
			{
				int iDummy = 0;
				DWORD dwVnum = 0;
				int iCount = 0;
				int iProbability = 0;
				TLocalRoundRewardCfg entry;
				memset(&entry, 0, sizeof(entry));
				if (sscanf(stLine.c_str(), "%d %u %d %d", &iDummy, &dwVnum, &iCount, &iProbability) >= 4)
				{
					entry.dwVnum = dwVnum;
					entry.wCount = static_cast<WORD>(iCount < 1 ? 1 : iCount);
					entry.iProbability = iProbability;
					if (entry.dwVnum)
						cfg.vecRewards.push_back(entry);
				}
			}
		}

		return true;
	}

	static const DWORD s_defaultWaveMobPool[] =
	{
		3001, 3002, 3003, 3004, 3005,
		3101, 3102, 3103, 3104, 3105,
		3201, 3202, 3203, 3204, 3205,
		3301, 3302, 3303, 3304, 3305,
		3390, 3391,
		3401, 3402, 3403, 3404, 3405,
		3501, 3502, 3503, 3504, 3505,
		3551, 3552, 3553, 3554, 3555,
		3601, 3602, 3603, 3604, 3605,
		3701, 3702, 3703, 3704, 3705,
		3801, 3802, 3803, 3804, 3805,
		3890, 3891,
	};

	BYTE ParseWaypointType(const std::string& stType, const std::string& stNodeName, int iCount)
	{
		if (stType == "turn" || stNodeName.find("turn_") == 0)
			return TREASURE_HUNT_WP_TURN;
		if (stType == "chest" || stType == "arrival" || stNodeName.find("arrival") != std::string::npos)
			return TREASURE_HUNT_WP_CHEST;
		if (stType == "mob" || iCount > 0)
			return TREASURE_HUNT_WP_MOB;
		return TREASURE_HUNT_WP_TURN;
	}


	const char* QUEST_FLAG_GOLD = "treasure_hunt.gold";
	const char* QUEST_FLAG_ROUND = "treasure_hunt.round";
	const char* QUEST_FLAG_TOTAL_ROUND = "treasure_hunt.total_round";
	const char* QUEST_FLAG_IN_DUNGEON = "treasure_hunt.in_dungeon";
	const char* QUEST_FLAG_PENDING = "treasure_hunt.pending_enter";
	const char* QUEST_FLAG_INTRO_DONE = "treasure_hunt.intro_done";
	const char* QUEST_FLAG_ESCORT_STARTED = "treasure_hunt.escort_started";
	const char* QUEST_FLAG_PROTECTION = "treasure_hunt.protection";
	const char* QUEST_FLAG_GOBLIN_KEY = "treasure_hunt.goblins_key";
	const char* QUEST_FLAG_CHEST_CLAIM_READY = "treasure_hunt.chest_claim_ready";
	const char* QUEST_FLAG_CLAIM_COUNT = "treasure_hunt.claim_count";
	const char* QUEST_FLAG_CLAIMED_MASK = "treasure_hunt.claimed_mask";
	const char* QUEST_FLAG_REWARD_REVEALED = "treasure_hunt.reward_revealed";
	const char* QUEST_FLAG_ACCUMULATED_CLAIMED = "treasure_hunt.acc_claimed";
	const char* QUEST_FLAG_MAX_TUR_ACCUMULATED_DONE = "treasure_hunt.max_tur_acc_done";
	const char* QUEST_FLAG_EVENT_GEN = "treasure_hunt.event_gen";
	const char* EVENT_FLAG_GENERATION = "treasure_hunt_event_generation";
	const char* EVENT_FLAG_LAST_CLOSED_GEN = "treasure_hunt_last_closed_generation";
	const char* QUEST_TARGET_GOBLIN = "treasure_goblin";
	const char* QUEST_NAME_DUNGEON = "minigame_treasure_hunt";
	const char* QUEST_STATE_START = "start";
	const char* QUEST_STATE_AT_CHEST = "at_chest";

	// cp1254 goblin speech bubbles (locale_quest.txt 14271-14301; client expects cp1254)
	const char TREASURE_HUNT_CHAT_START_ESCORT[] =
		"Pekala, o zaman beni takip et!";
	const char TREASURE_HUNT_CHAT_FIGHT_HELP[] =
		"Ahhh! Yard\375m et!";
	const char TREASURE_HUNT_CHAT_FIGHT_THANKS[] =
		"Te\376ekk\374rler! Tamam, devam edelim.";
	const char TREASURE_HUNT_CHAT_FIGHT_DISAPPOINTED[] =
		"Uff. Senin daha g\374\376l\374 oldu\360unu san\375yordum.";
	const char TREASURE_HUNT_CHAT_FIGHT_PLEAD[] =
		"Hay\375r, hay\375r, yard\375m et bana! Yard\375m...";
	const char TREASURE_HUNT_CHAT_WRONG_KEY[] =
		"Anahtar\375m uymuyor. Aramaya devam edelim!";
	const char TREASURE_HUNT_CHAT_CORRECT_CHEST[] =
		"Te\376ekk\374rler! Sonunda sand\375\360\375 bulduk.";
	const char TREASURE_HUNT_CHAT_WRONG_CHEST[] =
		"Bu yanl\375\376 sand\375kt\375. Aramaya devam edelim!";
	const char TREASURE_HUNT_CHAT_ESCORT_CONTINUE[] =
		"Haydi, devam edelim!";

	const DWORD TREASURE_HUNT_VIEW_RESYNC_COOLDOWN_MS = 2500;

	// GF OPEN_SLOT_DATA_BY_REWARD_TYPE as bitmasks (slot index = bit)
	static const DWORD s_openSlotMaskByType[TREASURE_HUNT_REWARD_LIST_TYPE_MAX] =
	{
		0x00001CE7UL, // normal:    0,1,2,5,6,7,10,11,12
		0x0007BDEFUL, // rare:      + 3,8,13,15,16,17,18
		0x01F7BDEFUL, // ancient:   + 20,21,22,23,24
		0x01FFFFFFUL, // legendary: all 25
	};

	int GetMaxUnlockedAccumulatedRound(int iCompletedRound)
	{
		if (iCompletedRound >= 10)
			return TREASURE_HUNT_MAX_ROUND - 1;
		if (iCompletedRound >= 5)
			return 4;
		if (iCompletedRound >= 3)
			return 2;
		return 0;
	}

	BYTE GetRewardListTypeByCompletedRound(int iCompletedRound)
	{
		if (iCompletedRound >= 10)
			return TREASURE_HUNT_REWARD_LIST_LEGENDARY;
		if (iCompletedRound >= 5)
			return TREASURE_HUNT_REWARD_LIST_ANCIENT;
		if (iCompletedRound >= 3)
			return TREASURE_HUNT_REWARD_LIST_RARE;
		return TREASURE_HUNT_REWARD_LIST_NORMAL;
	}

	int GetTotalCompletedRound(LPCHARACTER ch)
	{
		if (!ch)
			return 0;

		int iTotal = ch->GetQuestFlag(QUEST_FLAG_TOTAL_ROUND);
		if (iTotal <= 0)
		{
			const int iLegacy = ch->GetQuestFlag(QUEST_FLAG_ROUND);
			if (iLegacy > 0)
			{
				iTotal = iLegacy;
				ch->SetQuestFlag(QUEST_FLAG_TOTAL_ROUND, iTotal);
			}
		}

		return iTotal < 0 ? 0 : iTotal;
	}

	void AdvanceTotalCompletedRound(LPCHARACTER ch)
	{
		if (!ch)
			return;

		const int iNext = GetTotalCompletedRound(ch) + 1;
		ch->SetQuestFlag(QUEST_FLAG_TOTAL_ROUND, iNext);
		ch->SetQuestFlag(QUEST_FLAG_ROUND, iNext);
	}

	int GetAccumulatedRewardTier(LPCHARACTER ch)
	{
		const int iTotal = GetTotalCompletedRound(ch);
		if (iTotal >= TREASURE_HUNT_MAX_ROUND)
			return TREASURE_HUNT_MAX_ROUND - 1;
		return iTotal;
	}

	EVENTINFO(treasure_hunt_finish_leave_info)
	{
		DynamicCharacterPtr ch;

		treasure_hunt_finish_leave_info()
		: ch()
		{
		}
	};

	EVENTINFO(treasure_hunt_goblin_arrive_info)
	{
		DWORD dwOwnerPID;
		BYTE bPath;
		BYTE bWaypointIndex;

		treasure_hunt_goblin_arrive_info()
			: dwOwnerPID(0)
			, bPath(0)
			, bWaypointIndex(0)
		{
		}
	};

	EVENTFUNC(treasure_hunt_goblin_arrive_event)
	{
		treasure_hunt_goblin_arrive_info* info = dynamic_cast<treasure_hunt_goblin_arrive_info*>(event->info);
		if (!info)
			return 0;

		CTreasureHuntManager::instance().OnScheduledGoblinArrival(
			info->dwOwnerPID, info->bPath, info->bWaypointIndex);
		return 0;
	}

	EVENTFUNC(treasure_hunt_finish_leave_event)
	{
		treasure_hunt_finish_leave_info* info = dynamic_cast<treasure_hunt_finish_leave_info*>(event->info);

		if (!info)
			return 0;

		LPCHARACTER ch = info->ch;
		if (!ch)
			return 0;

		CTreasureHuntManager::instance().LeaveDungeon(ch, true);
		return 0;
	}

	EVENTINFO(treasure_hunt_fail_leave_info)
	{
		DWORD dwOwnerPID;

		treasure_hunt_fail_leave_info()
			: dwOwnerPID(0)
		{
		}
	};

	EVENTFUNC(treasure_hunt_fail_leave_event)
	{
		treasure_hunt_fail_leave_info* info = dynamic_cast<treasure_hunt_fail_leave_info*>(event->info);
		if (!info)
			return 0;

		LPCHARACTER ch = CHARACTER_MANAGER::instance().FindByPID(info->dwOwnerPID);
		if (ch)
			CTreasureHuntManager::instance().LeaveDungeon(ch, false);

		return 0;
	}

	void FireQuestEnterState(LPCHARACTER ch, const char* szStateName)
	{
		if (!ch || !szStateName || !*szStateName)
			return;

		const unsigned int dwQuestIndex = quest::CQuestManager::instance().GetQuestIndexByName(QUEST_NAME_DUNGEON);
		if (!dwQuestIndex)
			return;

		const int iState = quest::CQuestManager::instance().GetQuestStateIndex(QUEST_NAME_DUNGEON, szStateName);
		if (iState == 0 && strcmp(szStateName, QUEST_STATE_START) != 0)
		{
			sys_err("TreasureHunt: unknown quest state %s for %s", szStateName, QUEST_NAME_DUNGEON);
			return;
		}

		sys_log(0, "TreasureHunt: quest enter state=%s idx=%d owner=%u",
			szStateName, iState, ch->GetPlayerID());
		quest::CQuestManager::instance().EnterState(ch->GetPlayerID(), dwQuestIndex, iState);
	}

	struct FTreasureHuntSendInfo
	{
		void operator()(LPDESC d)
		{
			if (!d || !d->GetCharacter())
				return;

			CTreasureHuntManager::instance().SendInfo(d->GetCharacter());
		}
	};

	LPCHARACTER SpawnTreasureNpc(DWORD dwVnum, long lMapIndex, long lLocalX, long lLocalY)
	{
		static const int s_offsets[] = { 0, 1, -1, 2, -2, 3, -3, 4, -4, 5, -5 };

		LPSECTREE_MAP pkMap = SECTREE_MANAGER::instance().GetMap(lMapIndex);
		if (!pkMap)
		{
			sys_err("TreasureHunt: spawn failed, no map data map=%ld", lMapIndex);
			return NULL;
		}

		const long lBasePixelX = pkMap->m_setting.iBaseX;
		const long lBasePixelY = pkMap->m_setting.iBaseY;

		for (size_t i = 0; i < sizeof(s_offsets) / sizeof(s_offsets[0]); ++i)
		{
			for (size_t j = 0; j < sizeof(s_offsets) / sizeof(s_offsets[0]); ++j)
			{
				const long lCellX = lLocalX + s_offsets[i];
				const long lCellY = lLocalY + s_offsets[j];
				const long lPixelX = lBasePixelX + lCellX * 100;
				const long lPixelY = lBasePixelY + lCellY * 100;

				LPCHARACTER pkNpc = CHARACTER_MANAGER::instance().SpawnMob(
					dwVnum,
					lMapIndex,
					lPixelX,
					lPixelY,
					0,
					false,
					0,
					true);

				if (!pkNpc)
					continue;

				if (lCellX != lLocalX || lCellY != lLocalY)
				{
					sys_log(0, "TreasureHunt: spawn vnum %u adjusted local %ld,%ld -> %ld,%ld map=%ld",
						dwVnum, lLocalX, lLocalY, lCellX, lCellY, lMapIndex);
				}

				return pkNpc;
			}
		}

		sys_err("TreasureHunt: spawn failed vnum %u local %ld,%ld map=%ld", dwVnum, lLocalX, lLocalY, lMapIndex);
		return NULL;
	}

	// Spawn using ABSOLUTE PIXEL coordinates (waypoints come from /get_warp).
	LPCHARACTER SpawnTreasureNpcPixel(DWORD dwVnum, long lMapIndex, long lPixelX, long lPixelY, int iRot = -1)
	{
		static const int s_offsets[] = { 0, 100, -100, 200, -200, 300, -300, 400, -400 };

		for (size_t i = 0; i < sizeof(s_offsets) / sizeof(s_offsets[0]); ++i)
		{
			for (size_t j = 0; j < sizeof(s_offsets) / sizeof(s_offsets[0]); ++j)
			{
				LPCHARACTER pkNpc = CHARACTER_MANAGER::instance().SpawnMob(
					dwVnum, lMapIndex, lPixelX + s_offsets[i], lPixelY + s_offsets[j], 0, false, iRot, true);

				if (pkNpc)
					return pkNpc;
			}
		}

		sys_err("TreasureHunt: pixel spawn failed vnum %u pixel %ld,%ld map=%ld", dwVnum, lPixelX, lPixelY, lMapIndex);
		return NULL;
	}
}

CTreasureHuntManager::CTreasureHuntManager()
	: m_bConfigLoaded(false)
	, m_bDungeonTxtLoaded(false)
	, m_bMetaConfigLoaded(false)
	, m_waveMobPoolSize(0)
{
	memset(m_paths, 0, sizeof(m_paths));
	memset(m_rewardTable, 0, sizeof(m_rewardTable));
	memset(m_waveMobPool, 0, sizeof(m_waveMobPool));
	m_bRoundRewardsLoaded = false;
}

CTreasureHuntManager::~CTreasureHuntManager()
{
	Destroy();
}

bool CTreasureHuntManager::Initialize()
{
	// Legacy single-core flag: dungeon instances must run only on CH99.
	quest::CQuestManager::instance().SetEventFlag("treasure_hunt_single_core", 0);
	quest::CQuestManager::instance().RequestSetEventFlag("treasure_hunt_single_core", 0);

	return LoadDungeonConfig() && LoadMetaConfig() && LoadRoundRewardConfig();
}

void CTreasureHuntManager::Destroy()
{
	CleanupAllInstances();
}

void CTreasureHuntManager::ApplyBuiltinDungeonLayout()
{
	memset(m_paths, 0, sizeof(m_paths));

	{
		SPathLayout& path = m_paths[TREASURE_HUNT_PATH_LEFT];
		path.waypoints[0].lX = 551030; path.waypoints[0].lY = 1248945;
		path.waypoints[0].bType = TREASURE_HUNT_WP_MOB; path.waypoints[0].bMobCount = 6; path.waypoints[0].dwMobVnum = 0;
		path.waypoints[1].lX = 550948; path.waypoints[1].lY = 1252456;
		path.waypoints[1].bType = TREASURE_HUNT_WP_TURN;
		path.waypoints[2].lX = 552359; path.waypoints[2].lY = 1256590;
		path.waypoints[2].bType = TREASURE_HUNT_WP_MOB; path.waypoints[2].bMobCount = 8; path.waypoints[2].dwMobVnum = 0;
		path.waypoints[3].lX = 553661; path.waypoints[3].lY = 1258130;
		path.waypoints[3].bType = TREASURE_HUNT_WP_MOB; path.waypoints[3].bMobCount = 10; path.waypoints[3].dwMobVnum = 0;
		path.waypoints[4].lX = 556946; path.waypoints[4].lY = 1260797;
		path.waypoints[4].bType = TREASURE_HUNT_WP_CHEST;
		path.bWaypointCount = 5;
		path.lChestX = 557171;
		path.lChestY = 1260999;
	}

	{
		SPathLayout& path = m_paths[TREASURE_HUNT_PATH_MID];
		path.waypoints[0].lX = 544539; path.waypoints[0].lY = 1235880;
		path.waypoints[0].bType = TREASURE_HUNT_WP_MOB; path.waypoints[0].bMobCount = 6; path.waypoints[0].dwMobVnum = 0;
		path.waypoints[1].lX = 541168; path.waypoints[1].lY = 1233473;
		path.waypoints[1].bType = TREASURE_HUNT_WP_MOB; path.waypoints[1].bMobCount = 8; path.waypoints[1].dwMobVnum = 0;
		path.waypoints[2].lX = 536669; path.waypoints[2].lY = 1233450;
		path.waypoints[2].bType = TREASURE_HUNT_WP_MOB; path.waypoints[2].bMobCount = 10; path.waypoints[2].dwMobVnum = 0;
		path.waypoints[3].lX = 533130; path.waypoints[3].lY = 1233318;
		path.waypoints[3].bType = TREASURE_HUNT_WP_CHEST;
		path.bWaypointCount = 4;
		path.lChestX = 532575;
		path.lChestY = 1233381;
	}

	{
		SPathLayout& path = m_paths[TREASURE_HUNT_PATH_RIGHT];
		path.waypoints[0].lX = 555903; path.waypoints[0].lY = 1235225;
		path.waypoints[0].bType = TREASURE_HUNT_WP_MOB; path.waypoints[0].bMobCount = 6; path.waypoints[0].dwMobVnum = 0;
		path.waypoints[1].lX = 558152; path.waypoints[1].lY = 1233310;
		path.waypoints[1].bType = TREASURE_HUNT_WP_TURN;
		path.waypoints[2].lX = 558352; path.waypoints[2].lY = 1231819;
		path.waypoints[2].bType = TREASURE_HUNT_WP_MOB; path.waypoints[2].bMobCount = 8; path.waypoints[2].dwMobVnum = 0;
		path.waypoints[3].lX = 558546; path.waypoints[3].lY = 1227574;
		path.waypoints[3].bType = TREASURE_HUNT_WP_MOB; path.waypoints[3].bMobCount = 10; path.waypoints[3].dwMobVnum = 0;
		path.waypoints[4].lX = 558794; path.waypoints[4].lY = 1223860;
		path.waypoints[4].bType = TREASURE_HUNT_WP_CHEST;
		path.bWaypointCount = 5;
		path.lChestX = 558785;
		path.lChestY = 1223165;
	}
}

void CTreasureHuntManager::ApplyDefaultMobPool()
{
	m_waveMobPoolSize = 0;
	for (size_t i = 0; i < sizeof(s_defaultWaveMobPool) / sizeof(s_defaultWaveMobPool[0]); ++i)
	{
		if (m_waveMobPoolSize >= TREASURE_HUNT_MONSTER_POOL_MAX)
			break;
		m_waveMobPool[m_waveMobPoolSize++] = s_defaultWaveMobPool[i];
	}
}

const char* CTreasureHuntManager::GetDungeonTxtPath() const
{
	return m_stDungeonTxtPath.empty() ? "locale/<service>/common/treasure_hunt_dungeon.txt" : m_stDungeonTxtPath.c_str();
}

DWORD CTreasureHuntManager::GetWaveMobPoolVnum(BYTE bIndex) const
{
	if (bIndex >= m_waveMobPoolSize)
		return 0;

	return m_waveMobPool[bIndex];
}

bool CTreasureHuntManager::LoadDungeonConfig()
{
	m_bDungeonTxtLoaded = false;
	ApplyBuiltinDungeonLayout();
	ApplyDefaultMobPool();

	m_stDungeonTxtPath.clear();
	{
		std::vector<std::string> candidates;
		AppendTreasureHuntCommonCandidates(candidates, "treasure_hunt_dungeon.txt");
		if (!candidates.empty())
			m_stDungeonTxtPath = candidates[0];
	}

	CTextFileLoader loader;
	bool bTxtOpen = false;
	{
		std::vector<std::string> candidates;
		AppendTreasureHuntCommonCandidates(candidates, "treasure_hunt_dungeon.txt");
		for (size_t i = 0; i < candidates.size(); ++i)
		{
			if (loader.Load(candidates[i].c_str()))
			{
				m_stDungeonTxtPath = candidates[i];
				bTxtOpen = true;
				break;
			}
		}
	}

	if (!bTxtOpen)
	{
		sys_log(0, "CTreasureHuntManager::LoadDungeonConfig no %s (locale=%s), using built-in layout (pool=%u)",
			m_stDungeonTxtPath.c_str(), LocaleService_GetBasePath().c_str(), m_waveMobPoolSize);
		m_bConfigLoaded = true;
		return true;
	}

	if (!loader.SetChildNode("dungeon_layout"))
	{
		sys_err("CTreasureHuntManager::LoadDungeonConfig %s: missing Group dungeon_layout", m_stDungeonTxtPath.c_str());
		m_bConfigLoaded = true;
		return true;
	}

	m_bDungeonTxtLoaded = true;

	bool bMobPoolFromTxt = false;
	TTokenVector* pTok = NULL;
	if (loader.GetTokenVector("mob_pool", &pTok) && pTok && !pTok->empty())
	{
		m_waveMobPoolSize = 0;
		for (size_t i = 0; i < pTok->size() && m_waveMobPoolSize < TREASURE_HUNT_MONSTER_POOL_MAX; ++i)
		{
			DWORD dwVnum = 0;
			str_to_number(dwVnum, pTok->at(i).c_str());
			if (dwVnum)
				m_waveMobPool[m_waveMobPoolSize++] = dwVnum;
		}
		bMobPoolFromTxt = (m_waveMobPoolSize > 0);
	}

	if (m_waveMobPoolSize == 0)
		ApplyDefaultMobPool();

	static const char* s_pathKeys[TREASURE_HUNT_PATH_MAX] = { "path_0", "path_1", "path_2" };

	for (int iPath = 0; iPath < TREASURE_HUNT_PATH_MAX; ++iPath)
	{
		if (!loader.SetChildNode(s_pathKeys[iPath]))
			continue;

		SPathLayout& path = m_paths[iPath];
		memset(&path, 0, sizeof(path));

		int iChestX = 0;
		int iChestY = 0;
		if (loader.GetTokenInteger("chest_x", &iChestX))
			path.lChestX = iChestX;
		if (loader.GetTokenInteger("chest_y", &iChestY))
			path.lChestY = iChestY;

		BYTE bWpIndex = 0;
		const DWORD dwChildCount = loader.GetChildNodeCount();
		for (DWORD c = 0; c < dwChildCount && bWpIndex < TREASURE_HUNT_WAYPOINT_MAX; ++c)
		{
			if (!loader.SetChildNode(c))
				continue;

			std::string stNodeName;
			loader.GetCurrentNodeName(&stNodeName);

			if (stNodeName.find("checkpoint_") != 0
				&& stNodeName.find("waypoint_") != 0
				&& stNodeName.find("turn_") != 0
				&& stNodeName.find("arrival") != 0)
			{
				loader.SetParentNode();
				continue;
			}

			SWaypoint& wp = path.waypoints[bWpIndex];
			memset(&wp, 0, sizeof(wp));

			int iX = 0;
			int iY = 0;
			int iCount = 0;
			int iMobVnum = 0;
			std::string stType;

			loader.GetTokenInteger("x", &iX);
			loader.GetTokenInteger("y", &iY);
			loader.GetTokenInteger("count", &iCount);
			loader.GetTokenInteger("mob_vnum", &iMobVnum);
			loader.GetTokenString("type", &stType);

			wp.lX = iX;
			wp.lY = iY;
			wp.bMobCount = static_cast<BYTE>(iCount);
			wp.dwMobVnum = static_cast<DWORD>(iMobVnum);
			wp.bType = ParseWaypointType(stType, stNodeName, iCount);

			++bWpIndex;
			loader.SetParentNode();
		}

		path.bWaypointCount = bWpIndex;
		loader.SetParentNode();
	}

	loader.SetParentNode();

	m_bConfigLoaded = true;
	sys_log(0, "CTreasureHuntManager::LoadDungeonConfig %s loaded=%d mob_pool_txt=%d pool=%u v0=%u v1=%u v2=%u LEFT=%u MID=%u RIGHT=%u locale=%s",
		m_stDungeonTxtPath.c_str(), m_bDungeonTxtLoaded ? 1 : 0, bMobPoolFromTxt ? 1 : 0,
		m_waveMobPoolSize,
		m_waveMobPoolSize > 0 ? m_waveMobPool[0] : 0,
		m_waveMobPoolSize > 1 ? m_waveMobPool[1] : 0,
		m_waveMobPoolSize > 2 ? m_waveMobPool[2] : 0,
		m_paths[TREASURE_HUNT_PATH_LEFT].bWaypointCount,
		m_paths[TREASURE_HUNT_PATH_MID].bWaypointCount,
		m_paths[TREASURE_HUNT_PATH_RIGHT].bWaypointCount,
		LocaleService_GetBasePath().c_str());
	return true;
}

bool CTreasureHuntManager::LoadMetaConfig()
{
	if (m_bMetaConfigLoaded)
		return true;

	static const STreasureHuntRewardEntry s_defaultTable[TREASURE_HUNT_REWARD_LIST_COUNT] =
	{
		{ 27209, 1 }, { 27212, 1 }, { 70618, 1 }, { 72050, 1 }, { 76044, 1 },
		{ 76029, 1 }, { 50261, 1 }, { 76019, 1 }, { 71027, 1 }, { 83074, 1 },
		{ 72061, 1 }, { 70003, 1 }, { 70043, 1 }, { 71028, 1 }, { 76013, 1 },
		{ 71030, 1 }, { 71083, 1 }, { 71018, 1 }, { 76040, 1 }, { 76014, 1 },
		{ 79026, 1 }, { 70058, 1 }, { 51504, 1 }, { 72348, 1 }, { 55031, 1 },
	};

	memcpy(m_rewardTable, s_defaultTable, sizeof(m_rewardTable));

	m_stTreasureHuntTxtPath.clear();
	std::vector<std::string> lines;
	if (LoadTreasureHuntTxtLines("treasure_hunt.txt", m_stTreasureHuntTxtPath, lines))
	{
		TLocalRewardEntry localTable[TREASURE_HUNT_REWARD_LIST_COUNT];
		memcpy(localTable, s_defaultTable, sizeof(localTable));
		if (ParseEventRewardGroup(lines, localTable))
		{
			for (int i = 0; i < TREASURE_HUNT_REWARD_LIST_COUNT; ++i)
			{
				m_rewardTable[i].dwVnum = localTable[i].dwVnum;
				m_rewardTable[i].wCount = localTable[i].wCount;
			}
			sys_log(0, "CTreasureHuntManager::LoadMetaConfig loaded event_reward from %s",
				m_stTreasureHuntTxtPath.c_str());
		}
		else
		{
			sys_err("CTreasureHuntManager::LoadMetaConfig %s: event_reward group missing, using defaults",
				m_stTreasureHuntTxtPath.c_str());
		}
	}
	else
	{
		sys_log(0, "CTreasureHuntManager::LoadMetaConfig no treasure_hunt.txt (locale=%s), using built-in defaults",
			LocaleService_GetBasePath().c_str());
	}

	m_bMetaConfigLoaded = true;
	sys_log(0, "CTreasureHuntManager::LoadMetaConfig loaded %u reward slots", TREASURE_HUNT_REWARD_LIST_COUNT);
	return true;
}

DWORD CTreasureHuntManager::PickRandomWaveMobVnum() const
{
	if (m_waveMobPoolSize == 0)
		return 0;

	return m_waveMobPool[number(0, m_waveMobPoolSize - 1)];
}

void CTreasureHuntManager::ReloadMetaConfig()
{
	m_bMetaConfigLoaded = false;
	LoadMetaConfig();
	m_bConfigLoaded = false;
	LoadDungeonConfig();
	m_bRoundRewardsLoaded = false;
	LoadRoundRewardConfig();
}

bool CTreasureHuntManager::LoadRoundRewardConfig()
{
	for (int r = 0; r < TREASURE_HUNT_MAX_ROUND; ++r)
	{
		m_roundRewards[r].iRandomPick = 1;
		m_roundRewards[r].vecRewards.clear();
	}

	std::vector<std::string> lines;
	std::string stTxtPath;
	if (!LoadTreasureHuntTxtLines("treasure_hunt.txt", stTxtPath, lines))
	{
		sys_log(0, "CTreasureHuntManager::LoadRoundRewardConfig no treasure_hunt.txt (locale=%s)",
			LocaleService_GetBasePath().c_str());
		m_bRoundRewardsLoaded = true;
		return true;
	}

	TLocalRoundCfg localRounds[TREASURE_HUNT_MAX_ROUND];
	for (int r = 0; r < TREASURE_HUNT_MAX_ROUND; ++r)
	{
		localRounds[r].iRandomPick = 1;
		localRounds[r].vecRewards.clear();
	}

	if (ParseAccumulatedRewardGroup(lines, localRounds))
	{
		for (int r = 0; r < TREASURE_HUNT_MAX_ROUND; ++r)
		{
			m_roundRewards[r].iRandomPick = localRounds[r].iRandomPick;
			m_roundRewards[r].vecRewards.clear();

			for (size_t i = 0; i < localRounds[r].vecRewards.size(); ++i)
			{
				const TLocalRoundRewardCfg& src = localRounds[r].vecRewards[i];
				STreasureHuntRoundRewardCfg dst;
				memset(&dst, 0, sizeof(dst));
				dst.dwVnum = src.dwVnum;
				dst.wCount = src.wCount;
				dst.bGuaranteed = src.bGuaranteed;
				dst.iGlobalLimit = src.iGlobalLimit;
				dst.iProbability = src.iProbability;
				dst.bIsAffect = src.bIsAffect;
				dst.iFirstCome = src.iFirstCome;
				dst.dwAffectType = src.dwAffectType;
				dst.iPointType = src.iPointType;
				dst.iApplyPoint = src.iApplyPoint;
				dst.iFlag = src.iFlag;
				dst.iDuration = src.iDuration;
				m_roundRewards[r].vecRewards.push_back(dst);
			}
		}

		sys_log(0, "CTreasureHuntManager::LoadRoundRewardConfig loaded event_accumulated_reward_list from %s",
			stTxtPath.c_str());
	}
	else
	{
		sys_err("CTreasureHuntManager::LoadRoundRewardConfig %s: event_accumulated_reward_list missing",
			stTxtPath.c_str());
	}

	m_bRoundRewardsLoaded = true;
	return true;
}

int CTreasureHuntManager::GetGlobalPoolRemaining(DWORD dwVnum, int iGlobalLimit) const
{
	if (iGlobalLimit <= 0)
		return -1; // unlimited

	char flag[64];
	snprintf(flag, sizeof(flag), "th_round_pool_%u", dwVnum);
	int iGiven = quest::CQuestManager::instance().GetEventFlag(flag);
	int iRem = iGlobalLimit - iGiven;
	return iRem < 0 ? 0 : iRem;
}

void CTreasureHuntManager::ConsumeGlobalPool(DWORD dwVnum, int iCount)
{
	char flag[64];
	snprintf(flag, sizeof(flag), "th_round_pool_%u", dwVnum);
	int iGiven = quest::CQuestManager::instance().GetEventFlag(flag) + iCount;
	quest::CQuestManager::instance().SetEventFlag(flag, iGiven);
	quest::CQuestManager::instance().RequestSetEventFlag(flag, iGiven);
}

void CTreasureHuntManager::SendAccumulatedRewardList(LPCHARACTER ch)
{
	if (!ch || !ch->GetDesc())
		return;

	TPacketGCTreasureHuntAccumulatedList packet;
	memset(&packet, 0, sizeof(packet));
	packet.bHeader = HEADER_GC_TREASURE_HUNT;
	packet.wSize = sizeof(packet);
	packet.bSubHeader = TREASURE_HUNT_GC_OPEN_ACCUMULATED_REWARD_LIST;
	packet.bCurrentRound = static_cast<BYTE>(GetAccumulatedRewardTier(ch));
	packet.bCanClaim = (IsRewardRevealed(ch) && GetClaimCount(ch) >= TREASURE_HUNT_GET_MAX_REWARD_COUNT && !IsAccumulatedClaimed(ch)) ? 1 : 0;

	for (int r = 0; r < TREASURE_HUNT_MAX_ROUND; ++r)
	{
		const STreasureHuntRoundCfg& cfg = m_roundRewards[r];
		TTreasureHuntRoundInfo& info = packet.rounds[r];
		info.bRandomPick = static_cast<BYTE>(cfg.iRandomPick);

		BYTE n = 0;
		for (size_t i = 0; i < cfg.vecRewards.size() && n < TREASURE_HUNT_ROUND_REWARD_MAX; ++i)
		{
			const STreasureHuntRoundRewardCfg& src = cfg.vecRewards[i];
			TTreasureHuntRoundRewardEntry& dst = info.rewards[n];

			if (src.bIsAffect)
			{
				char szFlag[64];
				snprintf(szFlag, sizeof(szFlag), "th_fc_r%d_a%u", r, src.dwAffectType);
				const int iGiven = quest::CQuestManager::instance().GetEventFlag(szFlag);
				int iRemain = 0;
				if (src.iFirstCome > 0)
					iRemain = src.iFirstCome - iGiven;
				if (iRemain < 0)
					iRemain = 0;

				dst.dwVnum = src.dwAffectType;
				dst.wCount = static_cast<WORD>(src.iApplyPoint);
				dst.bGuaranteed = 1;
				dst.bGlobalLimited = (src.iFirstCome > 0) ? 1 : 0;
				dst.iRemaining = iRemain;
				++n;
				continue;
			}

			dst.dwVnum = src.dwVnum;
			dst.wCount = src.wCount;
			dst.bGuaranteed = src.bGuaranteed ? 1 : 0;
			dst.bGlobalLimited = (src.iGlobalLimit > 0) ? 1 : 0;
			dst.iRemaining = GetGlobalPoolRemaining(src.dwVnum, src.iGlobalLimit);
			++n;
		}
		info.bRewardCount = n;
	}

	ch->GetDesc()->Packet(&packet, sizeof(packet));
}

void CTreasureHuntManager::BroadcastAccumulatedRewardList()
{
	if (!IsEnabled())
		return;

	struct FBroadcastAccumulatedList
	{
		void operator()(LPDESC d)
		{
			if (!d || !d->GetCharacter())
				return;

			CTreasureHuntManager::instance().SendAccumulatedRewardList(d->GetCharacter());
		}
	};

	const DESC_MANAGER::DESC_SET& descSet = DESC_MANAGER::instance().GetClientSet();
	std::for_each(descSet.begin(), descSet.end(), FBroadcastAccumulatedList());
}

void CTreasureHuntManager::RequestGetAccumulatedReward(LPCHARACTER ch)
{
	if (!ch)
		return;

	if (!IsEnabled())
		return;

	if (IsInDungeon(ch) || IsInTreasureHuntMap(ch))
	{
		SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_EVENT_GET_ACCUMULATED_REWARD_BUTTON_TOOLTIP);
		SendEventUIInfo(ch);
		SendAccumulatedRewardList(ch);
		return;
	}

	if (!IsRewardRevealed(ch) || GetClaimCount(ch) < TREASURE_HUNT_GET_MAX_REWARD_COUNT)
	{
		SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_EVENT_GET_ACCUMULATED_REWARD_BUTTON_TOOLTIP);
		SendEventUIInfo(ch);
		SendAccumulatedRewardList(ch);
		return;
	}

	if (IsAccumulatedClaimed(ch))
	{
		SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_EVENT_CANNOT_REWARD_RESET);
		SendEventUIInfo(ch);
		SendAccumulatedRewardList(ch);
		return;
	}

	int iRound = GetTotalCompletedRound(ch);
	const int idx = GetAccumulatedRewardTier(ch);

	const STreasureHuntRoundCfg& cfg = m_roundRewards[idx];

	std::vector<size_t> vecGiven;
	std::vector<size_t> vecRandomPool;

	for (size_t i = 0; i < cfg.vecRewards.size(); ++i)
	{
		const STreasureHuntRoundRewardCfg& e = cfg.vecRewards[i];
		if (e.bIsAffect)
		{
			char szFlag[64];
			snprintf(szFlag, sizeof(szFlag), "th_fc_r%d_a%u", idx, e.dwAffectType);
			int iGiven = quest::CQuestManager::instance().GetEventFlag(szFlag);
			if (e.iFirstCome <= 0 || iGiven < e.iFirstCome)
			{
				ch->AddAffect(e.dwAffectType, static_cast<BYTE>(e.iPointType), e.iApplyPoint,
					static_cast<DWORD>(e.iFlag), e.iDuration, 0, true);
				if (e.iFirstCome > 0)
				{
					++iGiven;
					quest::CQuestManager::instance().SetEventFlag(szFlag, iGiven);
					quest::CQuestManager::instance().RequestSetEventFlag(szFlag, iGiven);

					const int iRemain = e.iFirstCome - iGiven;
					if (iRemain > 0 && iRemain <= 10)
					{
						const DWORD dwPacked = (static_cast<DWORD>(idx + 1) << 16) | static_cast<DWORD>(iRemain);
						SendMessage(ch, CHAT_TYPE_NOTICE, TREASURE_HUNT_MSG_NOTICE_REMAIN_BUFF, dwPacked);
					}
				}
			}
			else
			{
				SendMessage(ch, CHAT_TYPE_NOTICE, TREASURE_HUNT_MSG_NOTICE_EXHAUSTED_BUFF, static_cast<DWORD>(idx + 1));
			}
			continue;
		}

		const bool bExhausted = (e.iGlobalLimit > 0 && GetGlobalPoolRemaining(e.dwVnum, e.iGlobalLimit) <= 0);
		if (bExhausted)
			continue;
		if (e.bGuaranteed)
			vecGiven.push_back(i);
		else
			vecRandomPool.push_back(i);
	}

	int iPicks = cfg.iRandomPick;
	while (iPicks > 0 && !vecRandomPool.empty())
	{
		int iTotal = 0;
		for (size_t k = 0; k < vecRandomPool.size(); ++k)
		{
			const STreasureHuntRoundRewardCfg& e = cfg.vecRewards[vecRandomPool[k]];
			iTotal += (e.iProbability > 0) ? e.iProbability : 1;
		}

		const int iRoll = number(1, iTotal > 0 ? iTotal : 1);
		int iAccum = 0;
		size_t iChosenPool = 0;
		for (size_t k = 0; k < vecRandomPool.size(); ++k)
		{
			const STreasureHuntRoundRewardCfg& e = cfg.vecRewards[vecRandomPool[k]];
			iAccum += (e.iProbability > 0) ? e.iProbability : 1;
			if (iRoll <= iAccum)
			{
				iChosenPool = k;
				break;
			}
		}

		vecGiven.push_back(vecRandomPool[iChosenPool]);
		vecRandomPool.erase(vecRandomPool.begin() + iChosenPool);
		--iPicks;
	}

	// Minimum 1 reward per round: if everything was exhausted, fall back to the
	// first configured reward (ignoring the global limit) so the player is never
	// left empty-handed.
	if (vecGiven.empty())
	{
		for (size_t i = 0; i < cfg.vecRewards.size(); ++i)
		{
			if (!cfg.vecRewards[i].bIsAffect)
			{
				vecGiven.push_back(i);
				break;
			}
		}
	}

	if (vecGiven.empty())
	{
		AdvanceTotalCompletedRound(ch);
		SetAccumulatedClaimed(ch, true);
		UpdateTreasureHuntRanking(ch);
		SendEventUIInfo(ch);
		SendAccumulatedRewardList(ch);
		return;
	}

	bool bGlobalPoolChanged = false;
	for (size_t k = 0; k < vecGiven.size(); ++k)
	{
		const STreasureHuntRoundRewardCfg& e = cfg.vecRewards[vecGiven[k]];
		GiveMetaReward(ch, e.dwVnum, e.wCount);
		if (e.iGlobalLimit > 0)
		{
			ConsumeGlobalPool(e.dwVnum, 1);
			bGlobalPoolChanged = true;
		}
	}

	SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_EVENT_INCREASE_ACCUMULATED_COUNT);

	// Toplam tur sayaci sinirsiz; tur odul havuzu Tur 10'da sabitlenir.
	AdvanceTotalCompletedRound(ch);
	SetAccumulatedClaimed(ch, true);

	UpdateTreasureHuntRanking(ch);

	SendEventUIInfo(ch);
	SendAccumulatedRewardList(ch);
	if (bGlobalPoolChanged)
		BroadcastAccumulatedRewardList();
}

int CTreasureHuntManager::GetVirtualKeyCount(LPCHARACTER ch) const
{
	if (!ch)
		return 0;
	return ch->GetQuestFlag(QUEST_FLAG_GOBLIN_KEY);
}

void CTreasureHuntManager::SetVirtualKeyCount(LPCHARACTER ch, int iCount)
{
	if (!ch)
		return;
	if (iCount < 0)
		iCount = 0;
	ch->SetQuestFlag(QUEST_FLAG_GOBLIN_KEY, iCount);
}

void CTreasureHuntManager::AddVirtualKeyCount(LPCHARACTER ch, int iDelta)
{
	if (!ch || iDelta == 0)
		return;
	SetVirtualKeyCount(ch, GetVirtualKeyCount(ch) + iDelta);
}

DWORD CTreasureHuntManager::GetClaimedMask(LPCHARACTER ch) const
{
	if (!ch)
		return 0;
	return static_cast<DWORD>(ch->GetQuestFlag(QUEST_FLAG_CLAIMED_MASK));
}

void CTreasureHuntManager::SetClaimedMask(LPCHARACTER ch, DWORD dwMask)
{
	if (!ch)
		return;
	ch->SetQuestFlag(QUEST_FLAG_CLAIMED_MASK, static_cast<int>(dwMask));
}

bool CTreasureHuntManager::IsSlotClaimed(LPCHARACTER ch, BYTE bSlotIndex) const
{
	if (bSlotIndex >= TREASURE_HUNT_REWARD_LIST_COUNT)
		return false;
	return (GetClaimedMask(ch) & (1UL << bSlotIndex)) != 0;
}

void CTreasureHuntManager::SetSlotClaimed(LPCHARACTER ch, BYTE bSlotIndex, bool bClaimed)
{
	if (bSlotIndex >= TREASURE_HUNT_REWARD_LIST_COUNT)
		return;

	DWORD dwMask = GetClaimedMask(ch);
	if (bClaimed)
		dwMask |= (1UL << bSlotIndex);
	else
		dwMask &= ~(1UL << bSlotIndex);

	SetClaimedMask(ch, dwMask);
}

int CTreasureHuntManager::GetClaimCount(LPCHARACTER ch) const
{
	if (!ch)
		return 0;
	return ch->GetQuestFlag(QUEST_FLAG_CLAIM_COUNT);
}

void CTreasureHuntManager::SetClaimCount(LPCHARACTER ch, int iCount)
{
	if (!ch)
		return;
	if (iCount < 0)
		iCount = 0;
	if (iCount > TREASURE_HUNT_GET_MAX_REWARD_COUNT)
		iCount = TREASURE_HUNT_GET_MAX_REWARD_COUNT;
	ch->SetQuestFlag(QUEST_FLAG_CLAIM_COUNT, iCount);
}

bool CTreasureHuntManager::IsRewardRevealed(LPCHARACTER ch) const
{
	if (!ch)
		return false;
	return ch->GetQuestFlag(QUEST_FLAG_REWARD_REVEALED) != 0;
}

void CTreasureHuntManager::SetRewardRevealed(LPCHARACTER ch, bool bRevealed)
{
	if (!ch)
		return;
	ch->SetQuestFlag(QUEST_FLAG_REWARD_REVEALED, bRevealed ? 1 : 0);
}

bool CTreasureHuntManager::IsAccumulatedClaimed(LPCHARACTER ch) const
{
	if (!ch)
		return false;
	return ch->GetQuestFlag(QUEST_FLAG_ACCUMULATED_CLAIMED) != 0;
}

void CTreasureHuntManager::SetAccumulatedClaimed(LPCHARACTER ch, bool bClaimed)
{
	if (!ch)
		return;
	ch->SetQuestFlag(QUEST_FLAG_ACCUMULATED_CLAIMED, bClaimed ? 1 : 0);
}

BYTE CTreasureHuntManager::GetRewardListType(LPCHARACTER ch) const
{
	if (!ch)
		return TREASURE_HUNT_REWARD_LIST_NORMAL;

	const int iCompletedRound = GetTotalCompletedRound(ch);
	return GetRewardListTypeByCompletedRound(iCompletedRound);
}

bool CTreasureHuntManager::IsRewardSlotEnabled(BYTE bListType, BYTE bSlotIndex) const
{
	if (bSlotIndex >= TREASURE_HUNT_REWARD_LIST_COUNT)
		return false;
	if (bListType >= TREASURE_HUNT_REWARD_LIST_TYPE_MAX)
		return false;
	return (s_openSlotMaskByType[bListType] & (1UL << bSlotIndex)) != 0;
}

bool CTreasureHuntManager::GiveMetaReward(LPCHARACTER ch, DWORD dwVnum, WORD wCount)
{
	if (!ch || !wCount)
		return false;

	if (dwVnum == TREASURE_HUNT_ITEM_GOBLIN_KEY)
	{
		AddVirtualKeyCount(ch, static_cast<int>(wCount));
		return true;
	}

	LPITEM pkItem = ch->AutoGiveItem(dwVnum, wCount);
	return pkItem != NULL;
}

void CTreasureHuntManager::SendGetRewardSuccess(LPCHARACTER ch, BYTE bSlotIndex, DWORD dwVnum, WORD wCount)
{
	if (!ch || !ch->GetDesc())
		return;

	TPacketGCTreasureHuntGetRewardSuccess packet;
	memset(&packet, 0, sizeof(packet));
	packet.bHeader = HEADER_GC_TREASURE_HUNT;
	packet.wSize = sizeof(packet);
	packet.bSubHeader = TREASURE_HUNT_GC_GET_REWARD_SUCCESS;
	packet.bSlotIndex = bSlotIndex;
	packet.dwVnum = dwVnum;
	packet.wCount = wCount;
	packet.bVirtualKeyCount = static_cast<BYTE>(MIN(255, GetVirtualKeyCount(ch) + ch->CountSpecifyItem(TREASURE_HUNT_ITEM_GOBLIN_KEY)));
	ch->GetDesc()->Packet(&packet, sizeof(packet));
}

void CTreasureHuntManager::SendEventUIInfo(LPCHARACTER ch)
{
	if (!ch || !ch->GetDesc())
		return;

	TPacketGCTreasureHuntUIInfo packet;
	memset(&packet, 0, sizeof(packet));

	packet.bHeader = HEADER_GC_TREASURE_HUNT;
	packet.wSize = sizeof(packet);
	packet.bSubHeader = TREASURE_HUNT_GC_UI_INFO;
	packet.bIsEnable = IsEnabled() ? 1 : 0;
	packet.dwGold = static_cast<DWORD>(GetPlayerGold(ch));
	packet.dwRound = static_cast<DWORD>(GetTotalCompletedRound(ch));
	packet.bVirtualKeyCount = static_cast<BYTE>(MIN(255, GetVirtualKeyCount(ch) + ch->CountSpecifyItem(TREASURE_HUNT_ITEM_GOBLIN_KEY)));
	packet.bClaimCount = static_cast<BYTE>(GetClaimCount(ch));
	packet.bRewardListType = GetRewardListType(ch);
	packet.bIsRewardRevealed = IsRewardRevealed(ch) ? 1 : 0;
	packet.dwClaimedMask = GetClaimedMask(ch);

	const bool bRevealed = IsRewardRevealed(ch);
	const BYTE bListType = packet.bRewardListType;
	packet.bCanGetReward = (bRevealed && packet.bClaimCount < TREASURE_HUNT_GET_MAX_REWARD_COUNT) ? 1 : 0;
	// Round complete (9 claims taken): the round reward is ready -> the "Tur"
	// and reset buttons flash on the client and the claim button locks.
	packet.bCanGetAccumulatedReward = (bRevealed && packet.bClaimCount >= TREASURE_HUNT_GET_MAX_REWARD_COUNT && !IsAccumulatedClaimed(ch)) ? 1 : 0;

	for (BYTE i = 0; i < TREASURE_HUNT_REWARD_LIST_COUNT; ++i)
	{
		packet.slots[i].dwVnum = m_rewardTable[i].dwVnum;
		packet.slots[i].wCount = m_rewardTable[i].wCount;
		packet.slots[i].bClaimed = IsSlotClaimed(ch, i) ? 1 : 0;
		packet.slots[i].bEnabled = (bRevealed && IsRewardSlotEnabled(bListType, i)) ? 1 : 0;
	}

	ch->GetDesc()->Packet(&packet, sizeof(packet));

	int iEndTime = 0;
	if (IsEnabled())
		iEndTime = quest::CQuestManager::instance().GetEventFlag("treasure_hunt_event_end_day");
	ch->ChatPacket(CHAT_TYPE_COMMAND, "treasure_hunt_event %d", iEndTime);
}

void CTreasureHuntManager::RequestRewardListSetting(LPCHARACTER ch)
{
	if (!ch)
		return;

	if (!IsEnabled())
	{
		SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_EVENT_OFF);
		return;
	}

	if (IsInDungeon(ch) || IsInTreasureHuntMap(ch))
	{
		return;
	}

	if (IsRewardRevealed(ch))
	{
		SendEventUIInfo(ch);
		return;
	}

	if (GetPlayerGold(ch) < TREASURE_HUNT_NEED_GOLD_COUNT_FOR_SET_REWARD)
	{
		SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_EVENT_NOT_ENOUGH_GOLD);
		return;
	}

	if (GetClaimCount(ch) == 0 && GetClaimedMask(ch) != 0)
		SetClaimedMask(ch, 0);

	SetPlayerGold(ch, GetPlayerGold(ch) - TREASURE_HUNT_NEED_GOLD_COUNT_FOR_SET_REWARD);
	SetRewardRevealed(ch, true);
	SendEventUIInfo(ch);
}

void CTreasureHuntManager::RequestRewardReset(LPCHARACTER ch)
{
	if (!ch)
		return;

	if (!IsEnabled())
		return;

	if (IsInDungeon(ch) || IsInTreasureHuntMap(ch))
		return;

	if (!IsRewardRevealed(ch))
		return;

	const int iClaimCount = GetClaimCount(ch);
	const DWORD dwClaimedMask = GetClaimedMask(ch);
	if (iClaimCount <= 0 && dwClaimedMask == 0)
	{
		SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_EVENT_CANNOT_RESET_REWARD_LIST);
		return;
	}

	if (iClaimCount >= TREASURE_HUNT_GET_MAX_REWARD_COUNT && !IsAccumulatedClaimed(ch))
	{
		SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_EVENT_CANNOT_REWARD_RESET);
		return;
	}

	if (GetPlayerGold(ch) < TREASURE_HUNT_NEED_GOLD_COUNT_FOR_SET_REWARD)
	{
		SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_EVENT_NOT_ENOUGH_GOLD);
		return;
	}

	SetPlayerGold(ch, GetPlayerGold(ch) - TREASURE_HUNT_NEED_GOLD_COUNT_FOR_SET_REWARD);
	SetClaimedMask(ch, 0);
	SetClaimCount(ch, 0);
	SetRewardRevealed(ch, false);

	for (BYTE i = 0; i < TREASURE_HUNT_REWARD_LIST_COUNT; ++i)
		SetSlotClaimed(ch, i, false);

	// Tur odulu alindiktan sonra yeni 9'lu donguye izin ver.
	if (IsAccumulatedClaimed(ch))
		SetAccumulatedClaimed(ch, false);

	SendEventUIInfo(ch);
}

void CTreasureHuntManager::RequestTreasureHuntClaim(LPCHARACTER ch)
{
	if (!ch)
		return;

	if (!IsEnabled())
		return;

	if (IsInDungeon(ch) || IsInTreasureHuntMap(ch))
		return;

	if (!IsRewardRevealed(ch))
	{
		SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_EVENT_REWARD_BUTTON_TOOLTIP_2);
		return;
	}

	const int iClaimCount = GetClaimCount(ch);
	if (iClaimCount >= TREASURE_HUNT_GET_MAX_REWARD_COUNT)
	{
		SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_EVENT_CANNOT_INCREASE_ACCUMULATED_COUNT);
		return;
	}

	// First claim of the round is always free. Afterwards a Goblin Key is
	// required: run-won virtual keys are spent first, then physical keys from
	// the inventory (item 70618).
	bool bUsedVirtualKey = false;
	bool bUsedInventoryKey = false;
	if (iClaimCount > 0)
	{
		if (GetVirtualKeyCount(ch) > 0)
		{
			AddVirtualKeyCount(ch, -1);
			bUsedVirtualKey = true;
		}
		else if (ch->CountSpecifyItem(TREASURE_HUNT_ITEM_GOBLIN_KEY) >= 1)
		{
			ch->RemoveSpecifyItem(TREASURE_HUNT_ITEM_GOBLIN_KEY, 1);
			bUsedInventoryKey = true;
		}
		else
		{
			SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_EVENT_NOT_ENOUGH_MASTER_KEY);
			return;
		}
	}

	const BYTE bListType = GetRewardListType(ch);
	std::vector<BYTE> vecCandidates;
	vecCandidates.reserve(TREASURE_HUNT_REWARD_LIST_COUNT);

	for (BYTE i = 0; i < TREASURE_HUNT_REWARD_LIST_COUNT; ++i)
	{
		if (!IsRewardSlotEnabled(bListType, i))
			continue;
		if (IsSlotClaimed(ch, i))
			continue;
		vecCandidates.push_back(i);
	}

	if (vecCandidates.empty())
	{
		if (bUsedVirtualKey)
			AddVirtualKeyCount(ch, 1);
		else if (bUsedInventoryKey)
			ch->AutoGiveItem(TREASURE_HUNT_ITEM_GOBLIN_KEY, 1);
		return;
	}

	const BYTE bSlotIndex = vecCandidates[number(0, vecCandidates.size() - 1)];
	const STreasureHuntRewardEntry& reward = m_rewardTable[bSlotIndex];

	if (!GiveMetaReward(ch, reward.dwVnum, reward.wCount))
	{
		SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_EVENT_NOT_ENOUGH_INVENTORY_SPACE);
		if (bUsedVirtualKey)
			AddVirtualKeyCount(ch, 1);
		else if (bUsedInventoryKey)
			ch->AutoGiveItem(TREASURE_HUNT_ITEM_GOBLIN_KEY, 1);
		return;
	}

	SetSlotClaimed(ch, bSlotIndex, true);
	const int iNewClaimCount = iClaimCount + 1;
	SetClaimCount(ch, iNewClaimCount);

	// Completing the round (9 claims) does NOT auto-advance any more: the claim
	// button locks (claimCount == MAX -> bCanGetReward 0) and the round-reward
	// becomes available (bCanGetAccumulatedReward). The actual round advance
	// happens when the player takes the round reward (accumulated reward window)
	// or via the GM round command; until then reset re-rolls the same round.
	if (iNewClaimCount >= TREASURE_HUNT_GET_MAX_REWARD_COUNT)
		SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_NOTICE_CAN_GET_ACCUMULATED_REWARD);

	SendGetRewardSuccess(ch, bSlotIndex, reward.dwVnum, reward.wCount);
	SendEventUIInfo(ch);
}

bool CTreasureHuntManager::IsEventFlagEnabled() const
{
	return quest::CQuestManager::instance().GetEventFlag("enable_treasure_hunt_event") != 0
		|| quest::CQuestManager::instance().GetEventFlag("ex_enable_treasure_hunt_event") != 0;
}

bool CTreasureHuntManager::IsEnabled() const
{
	return IsEventFlagEnabled();
}

bool CTreasureHuntManager::IsDungeonChannel() const
{
	return g_bChannel == TREASURE_HUNT_DUNGEON_CHANNEL;
}

void CTreasureHuntManager::SendP2PPacket(const TPacketGGTreasureHunt& pack)
{
	P2P_MANAGER::instance().Send(&pack, sizeof(pack));
}

void CTreasureHuntManager::ClearDungeonQuestFlags(LPCHARACTER ch)
{
	if (!ch)
		return;

	ch->SetQuestFlag(QUEST_FLAG_IN_DUNGEON, 0);
	ch->SetQuestFlag(QUEST_FLAG_PENDING, 0);
	ch->SetQuestFlag(QUEST_FLAG_INTRO_DONE, 0);
	ch->SetQuestFlag(QUEST_FLAG_ESCORT_STARTED, 0);
}

void CTreasureHuntManager::ResetPlayerEventState(LPCHARACTER ch)
{
	if (!ch)
		return;

	ClearDungeonQuestFlags(ch);

	ch->SetQuestFlag(QUEST_FLAG_GOLD, 0);
	ch->SetQuestFlag(QUEST_FLAG_ROUND, 0);
	ch->SetQuestFlag(QUEST_FLAG_TOTAL_ROUND, 0);
	ch->SetQuestFlag(QUEST_FLAG_PROTECTION, 0);
	ch->SetQuestFlag(QUEST_FLAG_GOBLIN_KEY, 0);
	ch->SetQuestFlag(QUEST_FLAG_CHEST_CLAIM_READY, 0);
	ch->SetQuestFlag(QUEST_FLAG_CLAIM_COUNT, 0);
	ch->SetQuestFlag(QUEST_FLAG_CLAIMED_MASK, 0);
	ch->SetQuestFlag(QUEST_FLAG_REWARD_REVEALED, 0);
	ch->SetQuestFlag(QUEST_FLAG_ACCUMULATED_CLAIMED, 0);
	ch->SetQuestFlag(QUEST_FLAG_MAX_TUR_ACCUMULATED_DONE, 0);
	ch->SetQuestFlag("minigame_treasure_hunt.__status", 0);
}

void CTreasureHuntManager::ResetPlayerProgress(LPCHARACTER ch)
{
	if (!ch)
		return;

	if (FindInstance(ch->GetPlayerID()) || IsInTreasureHuntMap(ch) || ch->GetQuestFlag(QUEST_FLAG_IN_DUNGEON))
		LeaveDungeon(ch, false);

	ResetPlayerEventState(ch);

#if defined(__RANKING_SYSTEM__)
	CRanking::DeleteByPID(ch->GetPlayerID(), CRanking::TYPE_RK_SOLO, CRanking::SOLO_RK_CATEGORY_TREASURE_HUNT);
#endif

	if (!ch->GetDesc())
		return;

	SendInfo(ch);
	SendAccumulatedRewardList(ch);
}

void CTreasureHuntManager::UpdateTreasureHuntRanking(LPCHARACTER ch)
{
#if defined(__RANKING_SYSTEM__)
	if (!ch)
		return;

	const int iCompletedRound = GetTotalCompletedRound(ch);
	if (iCompletedRound <= 0)
		return;

	TRankingData RankingData = {};
	strlcpy(RankingData.Member[0].szName, ch->GetName(), sizeof(RankingData.Member[0].szName));
	RankingData.dwRecord0 = static_cast<DWORD>(iCompletedRound);
	RankingData.dwStartTime = get_global_time();
	RankingData.bEmpire = ch->GetEmpire();

	CRanking::Register(ch->GetPlayerID(), CRanking::TYPE_RK_SOLO, CRanking::SOLO_RK_CATEGORY_TREASURE_HUNT, RankingData);
#endif
}

void CTreasureHuntManager::ResetGlobalRewardPools()
{
	if (!m_bRoundRewardsLoaded)
		LoadRoundRewardConfig();

	for (int r = 0; r < TREASURE_HUNT_MAX_ROUND; ++r)
	{
		const STreasureHuntRoundCfg& cfg = m_roundRewards[r];
		for (size_t i = 0; i < cfg.vecRewards.size(); ++i)
		{
			const STreasureHuntRoundRewardCfg& e = cfg.vecRewards[i];
			if (e.iGlobalLimit <= 0)
				continue;

			char flag[64];
			snprintf(flag, sizeof(flag), "th_round_pool_%u", e.dwVnum);
			quest::CQuestManager::instance().SetEventFlag(flag, 0);
			quest::CQuestManager::instance().RequestSetEventFlag(flag, 0);
		}
	}
}

int CTreasureHuntManager::GetEventGeneration() const
{
	return quest::CQuestManager::instance().GetEventFlag(EVENT_FLAG_GENERATION);
}

int CTreasureHuntManager::GetLastClosedGeneration() const
{
	return quest::CQuestManager::instance().GetEventFlag(EVENT_FLAG_LAST_CLOSED_GEN);
}

bool CTreasureHuntManager::HasTreasureHuntProgress(LPCHARACTER ch) const
{
	if (!ch)
		return false;

	if (GetPlayerGold(ch) > 0)
		return true;
	if (GetTotalCompletedRound(ch) > 0)
		return true;
	if (GetClaimCount(ch) > 0)
		return true;
	if (IsRewardRevealed(ch))
		return true;
	if (IsAccumulatedClaimed(ch))
		return true;
	if (ch->GetQuestFlag(QUEST_FLAG_MAX_TUR_ACCUMULATED_DONE) != 0)
		return true;
	if (GetClaimedMask(ch) != 0)
		return true;
	if (GetVirtualKeyCount(ch) > 0)
		return true;

	return false;
}

void CTreasureHuntManager::SyncPlayerEventGeneration(LPCHARACTER ch)
{
	if (!ch)
		return;

	if (!IsEnabled())
	{
		ResetPlayerEventState(ch);
		ch->SetQuestFlag(QUEST_FLAG_EVENT_GEN, 0);
		return;
	}

	const int iCurrentGen = GetEventGeneration();
	const int iPlayerGen = ch->GetQuestFlag(QUEST_FLAG_EVENT_GEN);
	if (iPlayerGen == iCurrentGen)
		return;

	if (iPlayerGen != 0)
	{
		ResetPlayerEventState(ch);
	}
	else if (HasTreasureHuntProgress(ch) && GetLastClosedGeneration() > 0)
	{
		// Offline through event close without ever syncing event_gen.
		ResetPlayerEventState(ch);
	}

	ch->SetQuestFlag(QUEST_FLAG_EVENT_GEN, iCurrentGen);
}

void CTreasureHuntManager::KillInstanceGoblin(DWORD dwGoblinVID)
{
	if (!dwGoblinVID)
		return;

	LPCHARACTER pkGoblin = CHARACTER_MANAGER::instance().Find(dwGoblinVID);
	if (pkGoblin && !pkGoblin->IsDead())
		pkGoblin->Dead();
}

void CTreasureHuntManager::KillInstanceChests(const STreasureHuntInstance& inst)
{
	for (int iPath = 0; iPath < TREASURE_HUNT_PATH_MAX; ++iPath)
	{
		if (!inst.dwChestVID[iPath])
			continue;

		LPCHARACTER pkChest = CHARACTER_MANAGER::instance().Find(inst.dwChestVID[iPath]);
		if (pkChest && !pkChest->IsDead())
			M2_DESTROY_CHARACTER(pkChest);
	}
}

void CTreasureHuntManager::QueueDestroyPrivateMap(long lMapIndex, int iDelayPulse)
{
	if (lMapIndex < 10000)
		return;

	for (size_t i = 0; i < m_vecPendingDestroyMaps.size(); ++i)
	{
		if (m_vecPendingDestroyMaps[i].lMapIndex == lMapIndex)
			return;
	}

	SPendingMapDestroy entry;
	entry.lMapIndex = lMapIndex;
	entry.iDestroyPulse = thecore_pulse() + iDelayPulse;
	m_vecPendingDestroyMaps.push_back(entry);

	sys_log(0, "TreasureHunt: queued private map destroy map=%ld pulse=%d", lMapIndex, entry.iDestroyPulse);
}

void CTreasureHuntManager::ProcessPendingDestroyMaps()
{
	if (m_vecPendingDestroyMaps.empty())
		return;

	const int iNowPulse = thecore_pulse();

	for (size_t i = 0; i < m_vecPendingDestroyMaps.size(); )
	{
		const SPendingMapDestroy& entry = m_vecPendingDestroyMaps[i];
		if (iNowPulse < entry.iDestroyPulse)
		{
			++i;
			continue;
		}

		if (SECTREE_MANAGER::instance().GetMap(entry.lMapIndex))
			SECTREE_MANAGER::instance().DestroyPrivateMap(entry.lMapIndex);

		m_vecPendingDestroyMaps.erase(m_vecPendingDestroyMaps.begin() + i);
	}
}

void CTreasureHuntManager::Process()
{
	if (!IsDungeonChannel())
		return;

	ProcessPendingDestroyMaps();
	ProcessEscort();
	ProcessDungeonUISync();
}

void CTreasureHuntManager::DestroyInstance(DWORD dwPID)
{
	STreasureHuntInstance* pInst = FindInstance(dwPID);
	if (pInst)
	{
		EscortCancelArrivalEvent(*pInst);
		CancelFailLeaveEvent(*pInst);
	}

	m_mapInstances.erase(dwPID);
}

void CTreasureHuntManager::CleanupAllInstances()
{
	for (std::map<DWORD, STreasureHuntInstance>::iterator it = m_mapInstances.begin();
		it != m_mapInstances.end(); ++it)
	{
		KillInstanceGoblin(it->second.dwGoblinVID);
		KillInstanceChests(it->second);
		QueueDestroyPrivateMap(it->second.lMapIndex, 0);
	}

	m_mapInstances.clear();
}

void CTreasureHuntManager::KickAllFromInstances(bool bSuccess)
{
	std::vector<DWORD> vecPIDs;
	vecPIDs.reserve(m_mapInstances.size());

	for (std::map<DWORD, STreasureHuntInstance>::const_iterator it = m_mapInstances.begin();
		it != m_mapInstances.end(); ++it)
	{
		vecPIDs.push_back(it->first);
	}

	for (size_t i = 0; i < vecPIDs.size(); ++i)
	{
		LPCHARACTER ch = CHARACTER_MANAGER::instance().FindByPID(vecPIDs[i]);
		if (ch)
			LeaveDungeon(ch, bSuccess);
	}

	while (!m_mapInstances.empty())
	{
		std::map<DWORD, STreasureHuntInstance>::iterator it = m_mapInstances.begin();
		KillInstanceGoblin(it->second.dwGoblinVID);
		KillInstanceChests(it->second);
		QueueDestroyPrivateMap(it->second.lMapIndex, PASSES_PER_SEC(2));
		m_mapInstances.erase(it);
	}
}

void CTreasureHuntManager::InitializeTreasureHunt(int iEnable)
{
	if (iEnable)
	{
		const int iNewGen = GetEventGeneration() + 1;
		quest::CQuestManager::instance().SetEventFlag(EVENT_FLAG_GENERATION, iNewGen);
		quest::CQuestManager::instance().RequestSetEventFlag(EVENT_FLAG_GENERATION, iNewGen);
		sys_log(0, "Treasure Hunt event enabled (generation %d)", iNewGen);
#if defined(__RANKING_SYSTEM__)
		CRanking::Delete(CRanking::TYPE_RK_SOLO, CRanking::SOLO_RK_CATEGORY_TREASURE_HUNT);
#endif
		ResetGlobalRewardPools();
	}
	else
	{
		sys_log(0, "Treasure Hunt event disabled");

		const int iClosedGen = GetEventGeneration();
		quest::CQuestManager::instance().SetEventFlag(EVENT_FLAG_LAST_CLOSED_GEN, iClosedGen);
		quest::CQuestManager::instance().RequestSetEventFlag(EVENT_FLAG_LAST_CLOSED_GEN, iClosedGen);

		if (IsDungeonChannel())
			KickAllFromInstances(false);
		else
		{
			TPacketGGTreasureHunt pack;
			memset(&pack, 0, sizeof(pack));
			pack.bHeader = HEADER_GG_TREASURE_HUNT;
			pack.bSubHeader = TREASURE_HUNT_GG_FORCE_CLOSE;
			SendP2PPacket(pack);
		}

		ResetGlobalRewardPools();

		const DESC_MANAGER::DESC_SET& descSet = DESC_MANAGER::instance().GetClientSet();
		for (DESC_MANAGER::DESC_SET::const_iterator it = descSet.begin(); it != descSet.end(); ++it)
		{
			LPDESC d = *it;
			if (!d || !d->GetCharacter())
				continue;

			ResetPlayerEventState(d->GetCharacter());
			d->GetCharacter()->SetQuestFlag(QUEST_FLAG_EVENT_GEN, 0);
		}
	}

	const DESC_MANAGER::DESC_SET& descSet = DESC_MANAGER::instance().GetClientSet();
	std::for_each(descSet.begin(), descSet.end(), FTreasureHuntSendInfo());
}

void CTreasureHuntManager::DungeonCore_HandleForceClose()
{
	if (!IsDungeonChannel())
		return;

	KickAllFromInstances(false);
}

int CTreasureHuntManager::GetPlayerGold(LPCHARACTER ch) const
{
	if (!ch)
		return 0;

	const int iGold = ch->GetQuestFlag(QUEST_FLAG_GOLD);
	if (iGold < 0)
		return 0;

	return MIN(iGold, TREASURE_HUNT_GOLD_MAX);
}

void CTreasureHuntManager::SetPlayerGold(LPCHARACTER ch, int iGold)
{
	if (!ch)
		return;

	if (iGold < 0)
		iGold = 0;

	if (iGold > TREASURE_HUNT_GOLD_MAX)
		iGold = TREASURE_HUNT_GOLD_MAX;

	ch->SetQuestFlag(QUEST_FLAG_GOLD, iGold);
}

CTreasureHuntManager::STreasureHuntInstance* CTreasureHuntManager::FindInstance(DWORD dwPID)
{
	std::map<DWORD, STreasureHuntInstance>::iterator it = m_mapInstances.find(dwPID);
	if (it == m_mapInstances.end())
		return NULL;

	return &it->second;
}

const CTreasureHuntManager::STreasureHuntInstance* CTreasureHuntManager::FindInstance(DWORD dwPID) const
{
	std::map<DWORD, STreasureHuntInstance>::const_iterator it = m_mapInstances.find(dwPID);
	if (it == m_mapInstances.end())
		return NULL;

	return &it->second;
}

CTreasureHuntManager::STreasureHuntInstance* CTreasureHuntManager::FindInstanceByMap(long lMapIndex)
{
	for (std::map<DWORD, STreasureHuntInstance>::iterator it = m_mapInstances.begin();
		it != m_mapInstances.end(); ++it)
	{
		if (it->second.lMapIndex == lMapIndex)
			return &it->second;
	}

	return NULL;
}

CTreasureHuntManager::STreasureHuntInstance* CTreasureHuntManager::FindInstanceByGoblinVID(DWORD dwGoblinVID)
{
	if (!dwGoblinVID)
		return NULL;

	for (std::map<DWORD, STreasureHuntInstance>::iterator it = m_mapInstances.begin();
		it != m_mapInstances.end(); ++it)
	{
		if (it->second.dwGoblinVID == dwGoblinVID)
			return &it->second;
	}

	return NULL;
}

bool CTreasureHuntManager::IsInDungeon(LPCHARACTER ch) const
{
	if (!ch)
		return false;

	if (IsDungeonChannel())
		return FindInstance(ch->GetPlayerID()) != NULL;

	if (IsInTreasureHuntMap(ch))
		return true;

	return ch->GetQuestFlag(QUEST_FLAG_IN_DUNGEON) != 0;
}

bool CTreasureHuntManager::IsInTreasureHuntMap(LPCHARACTER ch) const
{
	if (!ch)
		return false;

	return TreasureHuntIsTreasureHuntMap(ch->GetMapIndex());
}

bool CTreasureHuntManager::SpawnGoblin(STreasureHuntInstance& inst)
{
	LPSECTREE_MAP pkMap = SECTREE_MANAGER::instance().GetMap(inst.lMapIndex);
	if (!pkMap)
		return false;

	LPCHARACTER pkGoblin = SpawnTreasureNpc(
		TREASURE_HUNT_MOB_GOBLIN,
		inst.lMapIndex,
		TREASURE_HUNT_GOBLIN_SPAWN_X,
		TREASURE_HUNT_GOBLIN_SPAWN_Y);

	if (!pkGoblin)
	{
		sys_err("CTreasureHuntManager::SpawnGoblin failed map=%ld owner=%u local=%d,%d",
			inst.lMapIndex, inst.dwOwnerPID, TREASURE_HUNT_GOBLIN_SPAWN_X, TREASURE_HUNT_GOBLIN_SPAWN_Y);
		return false;
	}

	pkGoblin->SetNoMove();
	pkGoblin->Stop();
	pkGoblin->SetRotationToXY(pkMap->m_setting.posSpawn.x, pkMap->m_setting.posSpawn.y);

	{
		pkGoblin->SetPoint(POINT_MAX_HP, 0);
		pkGoblin->SetRealPoint(POINT_MAX_HP, TREASURE_HUNT_GOBLIN_BASE_HP);
		pkGoblin->PointChange(POINT_MAX_HP, 0);
		pkGoblin->SetHP(pkGoblin->GetMaxHP());
		pkGoblin->UpdatePacket();
	}

	inst.dwGoblinVID = pkGoblin->GetVID();
	inst.bPhase = TREASURE_HUNT_PHASE_INTRO;
	sys_log(0, "TreasureHunt: goblin spawned vnum=%u vid=%u map=%ld (base %ld) local=%d,%d pixel=%ld,%ld owner=%u",
		TREASURE_HUNT_MOB_GOBLIN, static_cast<DWORD>(pkGoblin->GetVID()),
		inst.lMapIndex, TreasureHuntGetBaseMapIndex(inst.lMapIndex),
		TREASURE_HUNT_GOBLIN_SPAWN_X, TREASURE_HUNT_GOBLIN_SPAWN_Y,
		pkGoblin->GetX(), pkGoblin->GetY(), inst.dwOwnerPID);
	return true;
}

bool CTreasureHuntManager::SpawnChestForPath(STreasureHuntInstance& inst, BYTE bPath)
{
	if (bPath >= TREASURE_HUNT_PATH_MAX)
		return false;

	if (inst.dwChestVID[bPath])
		return true;

	const SPathLayout& path = m_paths[bPath];
	if (path.lChestX == 0 && path.lChestY == 0)
		return false; // path not configured yet

	int iChestRot = -1;
	if (path.bWaypointCount > 0)
	{
		const SWaypoint& finalWp = path.waypoints[path.bWaypointCount - 1];
		// Face the approach point (final CP) where the goblin stops.
		iChestRot = static_cast<int>(GetDegreeFromPositionXY(
			static_cast<float>(path.lChestX),
			static_cast<float>(path.lChestY),
			static_cast<float>(finalWp.lX),
			static_cast<float>(finalWp.lY)));
	}

	LPCHARACTER pkChest = SpawnTreasureNpcPixel(
		TREASURE_HUNT_MOB_CHEST,
		inst.lMapIndex,
		path.lChestX,
		path.lChestY,
		iChestRot);

	if (!pkChest)
	{
		sys_err("CTreasureHuntManager::SpawnChestForPath failed path=%u map=%ld owner=%u x=%ld y=%ld",
			bPath, inst.lMapIndex, inst.dwOwnerPID, path.lChestX, path.lChestY);
		return false;
	}

	pkChest->SetNoMove();
	pkChest->Stop();
	inst.dwChestVID[bPath] = pkChest->GetVID();
	return true;
}

bool CTreasureHuntManager::SpawnDungeonEntities(STreasureHuntInstance& inst)
{
	if (!SpawnGoblin(inst))
		return false;

	// GF: chests spawn when escort starts on the chosen path (Phase 2C-2), not at instance create.
	return true;
}

void CTreasureHuntManager::PrepareDungeonQuestFlags(LPCHARACTER ch)
{
	if (!ch)
		return;

	ch->SetQuestFlag(QUEST_FLAG_IN_DUNGEON, 1);
	ch->SetQuestFlag(QUEST_FLAG_INTRO_DONE, 0);
	ch->SetQuestFlag(QUEST_FLAG_ESCORT_STARTED, 0);
	ch->SetQuestFlag("minigame_treasure_hunt.__status", 0);
}

void CTreasureHuntManager::OnPlayerWarpEnd(LPCHARACTER ch)
{
	if (!ch || !TreasureHuntIsTreasureHuntMap(ch->GetMapIndex()))
		return;

	STreasureHuntInstance* pInst = FindInstance(ch->GetPlayerID());
	if (!pInst)
		return;

	if (ch->GetMapIndex() != pInst->lMapIndex)
	{
		sys_err("TreasureHunt: player map %ld != instance %ld (pid=%u), correcting Show",
			ch->GetMapIndex(), pInst->lMapIndex, ch->GetPlayerID());

		LPSECTREE_MAP pkMap = SECTREE_MANAGER::instance().GetMap(pInst->lMapIndex);
		if (pkMap)
			ch->Show(pInst->lMapIndex, pkMap->m_setting.posSpawn.x, pkMap->m_setting.posSpawn.y, 0);
	}

	PrepareDungeonQuestFlags(ch);

	// Instance create spawns the goblin before the owner warps in (P2P path).
	// Re-spawn on warp end so the client always gets INSERT while the player is on-map.
	if (pInst->dwGoblinVID)
	{
		LPCHARACTER pkOld = CHARACTER_MANAGER::instance().Find(pInst->dwGoblinVID);
		if (pkOld)
			M2_DESTROY_CHARACTER(pkOld);
		pInst->dwGoblinVID = 0;
	}

	if (!SpawnGoblin(*pInst))
	{
		sys_err("TreasureHunt: goblin spawn on warp failed owner=%u map=%ld",
			ch->GetPlayerID(), pInst->lMapIndex);
	}
	else if (ch->GetDesc())
	{
		LPCHARACTER pkGoblin = CHARACTER_MANAGER::instance().Find(pInst->dwGoblinVID);
		if (pkGoblin)
		{
			ch->ViewInsert(pkGoblin);
			pkGoblin->ViewInsert(ch);
		}
	}

	FireQuestEnterState(ch, QUEST_STATE_START);
	SendDungeonState(ch);
#if defined(__ENTITY_PRELOADING__)
	SendWaveMobPreload(ch);
#endif
}

void CTreasureHuntManager::OnPlayerWarpLeftDungeonMap(LPCHARACTER ch)
{
	if (!ch || !ch->GetDesc())
		return;

	if (FindInstance(ch->GetPlayerID()))
		return;

	SendDungeonClearState(ch);
}

void CTreasureHuntManager::BeginBuffPhase(LPCHARACTER ch)
{
	if (!ch)
		return;

	STreasureHuntInstance* pInst = FindInstance(ch->GetPlayerID());
	if (!pInst)
		return;

	pInst->bPhase = TREASURE_HUNT_PHASE_BUFF;
	SendDungeonState(ch);
}

void CTreasureHuntManager::BeginEscortPhase(LPCHARACTER ch)
{
	if (!ch)
		return;

	STreasureHuntInstance* pInst = FindInstance(ch->GetPlayerID());
	if (!pInst)
		return;

	pInst->bPhase = TREASURE_HUNT_PHASE_ESCORT;
	ch->SetQuestFlag(QUEST_FLAG_ESCORT_STARTED, 1);

	for (int i = 0; i < TREASURE_HUNT_PATH_MAX; ++i)
		pInst->bPathOrder[i] = static_cast<BYTE>(i);

	for (int i = TREASURE_HUNT_PATH_MAX - 1; i > 0; --i)
	{
		const int j = number(0, i);
		const BYTE t = pInst->bPathOrder[i];
		pInst->bPathOrder[i] = pInst->bPathOrder[j];
		pInst->bPathOrder[j] = t;
	}

	pInst->bPathOrderIndex = 0;

	LPCHARACTER pkGoblin = pInst->dwGoblinVID
		? CHARACTER_MANAGER::instance().Find(pInst->dwGoblinVID)
		: NULL;

	EscortStartPath(*pInst, pkGoblin);

	if (pkGoblin && !pkGoblin->IsDead())
		GoblinChat(pkGoblin, TREASURE_HUNT_CHAT_START_ESCORT);

	SendDungeonState(ch);
}

void CTreasureHuntManager::EscortStartPath(STreasureHuntInstance& inst, LPCHARACTER pkGoblin)
{
	inst.bCurrentPath = inst.bPathOrder[inst.bPathOrderIndex];
	inst.bWaypointIndex = 0;
	inst.bWaveMobCount = 0;
	inst.dwLastFearMotionTime = 0;
	inst.dwGoblinWalkStartTime = 0;
	inst.dwGoblinWalkDuration = 0;
	inst.bArrivalHandledWp = TREASURE_HUNT_ARRIVAL_WP_NONE;
	inst.bEscortState = TREASURE_HUNT_ESCORT_WALKING;

	const SPathLayout& path = m_paths[inst.bCurrentPath];
	if (path.bWaypointCount == 0)
	{
		sys_err("TreasureHunt: escort path=%u has no waypoints (owner=%u)", inst.bCurrentPath, inst.dwOwnerPID);
		return;
	}

	// Only the chosen path's chest spawns (green marker on minimap).
	SpawnChestForPath(inst, inst.bCurrentPath);

	if (pkGoblin && !pkGoblin->IsDead())
		EscortWalkToCurrentWaypoint(inst, pkGoblin);

	sys_log(0, "TreasureHunt: escort start owner=%u path=%u correct=%u waypoints=%u",
		inst.dwOwnerPID, inst.bCurrentPath, inst.bCorrectChestPath, path.bWaypointCount);
}

const CTreasureHuntManager::SWaypoint* CTreasureHuntManager::GetCurrentWaypoint(const STreasureHuntInstance& inst) const
{
	const SPathLayout& path = m_paths[inst.bCurrentPath];
	if (inst.bWaypointIndex >= path.bWaypointCount)
		return NULL;

	return &path.waypoints[inst.bWaypointIndex];
}

void CTreasureHuntManager::GoblinChat(LPCHARACTER pkGoblin, const char* szMsg) const
{
	if (!pkGoblin || !szMsg || !*szMsg)
		return;

	const size_t len = strlen(szMsg);

	struct packet_chat pack_chat;
	pack_chat.header = HEADER_GC_CHAT;
	pack_chat.size = static_cast<WORD>(sizeof(struct packet_chat) + len + 1);
	pack_chat.type = CHAT_TYPE_TALKING;
	pack_chat.id = pkGoblin->GetVID();
	pack_chat.bEmpire = 0;

	TEMP_BUFFER buf;
	buf.write(&pack_chat, sizeof(struct packet_chat));
	buf.write(szMsg, len + 1);
	pkGoblin->PacketAround(buf.read_peek(), buf.size());
}

void CTreasureHuntManager::EscortGoblinPlayWait(LPCHARACTER pkGoblin) const
{
	if (!pkGoblin)
		return;

	pkGoblin->Motion(MOTION_WAIT);
}

void CTreasureHuntManager::EscortGoblinPlayWait1(LPCHARACTER pkGoblin) const
{
	if (!pkGoblin)
		return;

	pkGoblin->Motion(MOTION_SPECIAL_1);
}

void CTreasureHuntManager::EscortGoblinStopSynced(LPCHARACTER pkGoblin) const
{
	if (!pkGoblin)
		return;

	// Client and server arrive together (walk duration == client animation time),
	// so a plain FUNC_WAIT halts both at the same pixel with no teleport.
	pkGoblin->Stop();
	pkGoblin->SetNoMove();
	pkGoblin->SendMovePacket(FUNC_WAIT, 0, 0, 0, 0);
}

// Real walk.msa accumulation (px/s) loaded server-side == client render speed.
// Falls back to the constant only if the WALK motion is missing.
float CTreasureHuntManager::EscortGetWalkPxps(LPCHARACTER pkGoblin) const
{
	if (!pkGoblin)
		return static_cast<float>(TREASURE_HUNT_GOBLIN_WALK_MOTION_PXPS);

	// NPC GetMoveMotionSpeed() uses RUN; escort must match client walk.msa.
	const CMotion* pkMotion = CMotionManager::instance().GetMotion(
		pkGoblin->GetRaceNum(),
		MAKE_MOTION_KEY(pkGoblin->GetMotionMode(), MOTION_WALK));

	if (pkMotion)
	{
		const float fPxps = -pkMotion->GetAccumVector().y / pkMotion->GetDuration();
		if (fPxps >= 1.0f)
			return fPxps;
	}

	return static_cast<float>(TREASURE_HUNT_GOBLIN_WALK_MOTION_PXPS);
}

void CTreasureHuntManager::EscortCancelArrivalEvent(STreasureHuntInstance& inst)
{
	if (inst.pkArrivalEvent)
	{
		event_cancel(&inst.pkArrivalEvent);
		inst.pkArrivalEvent = NULL;
	}
}

void CTreasureHuntManager::CancelFailLeaveEvent(STreasureHuntInstance& inst)
{
	if (inst.pkFailLeaveEvent)
	{
		event_cancel(&inst.pkFailLeaveEvent);
		inst.pkFailLeaveEvent = NULL;
	}
}

void CTreasureHuntManager::ScheduleGoblinFailLeave(LPCHARACTER ch, STreasureHuntInstance& inst)
{
	if (!ch || !ch->GetDesc())
		return;

	if (inst.pkFailLeaveEvent)
		return;

	EscortPurgeWaveMobs(inst);
	EscortCancelArrivalEvent(inst);

	SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_DUNGEON_GIVEUP_1);
	SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_DUNGEON_GIVEUP_2);
	SendDungeonClearState(ch);

	treasure_hunt_fail_leave_info* info = AllocEventInfo<treasure_hunt_fail_leave_info>();
	info->dwOwnerPID = ch->GetPlayerID();
	inst.pkFailLeaveEvent = event_create(
		treasure_hunt_fail_leave_event,
		info,
		PASSES_PER_SEC(TREASURE_HUNT_GOBLIN_FAIL_LEAVE_SEC));

	sys_log(0, "TreasureHunt: goblin fail scheduled owner=%u leave_in=%u sec",
		ch->GetPlayerID(), TREASURE_HUNT_GOBLIN_FAIL_LEAVE_SEC);
}

#if defined(__ENTITY_PRELOADING__)
void CTreasureHuntManager::SendWaveMobPreload(LPCHARACTER ch)
{
	if (!ch || !ch->GetDesc() || m_waveMobPoolSize == 0)
		return;

	TEMP_BUFFER buf;
	TPacketGCPreloadEntities pack{};
	pack.header = HEADER_GC_PRELOAD_ENTITIES;
	pack.count = m_waveMobPoolSize;

	for (BYTE i = 0; i < m_waveMobPoolSize; ++i)
	{
		const uint32_t dwRace = static_cast<uint32_t>(m_waveMobPool[i]);
		buf.write(&dwRace, sizeof(uint32_t));
	}

	pack.size = sizeof(pack) + buf.size();

	ch->GetDesc()->BufferedPacket(&pack, sizeof(TPacketGCPreloadEntities));
	ch->GetDesc()->Packet(buf.read_peek(), buf.size());
}
#endif

void CTreasureHuntManager::EscortScheduleArrivalEvent(STreasureHuntInstance& inst, DWORD dwDurationMs)
{
	// Timer-based arrival removed: it fired without position checks and desynced from
	// the client walk animation (late spawn + wrong-checkpoint spam).
	(void)inst;
	(void)dwDurationMs;
	EscortCancelArrivalEvent(inst);
}

bool CTreasureHuntManager::EscortTriggerWaypointArrival(STreasureHuntInstance& inst, LPCHARACTER pkGoblin, DWORD dwNow)
{
	const SWaypoint* pWp = GetCurrentWaypoint(inst);
	if (!pWp || !pkGoblin || pkGoblin->IsDead())
		return false;

	if (pWp->bType == TREASURE_HUNT_WP_MOB || pWp->bType == TREASURE_HUNT_WP_CHEST)
	{
		pkGoblin->Stop();
		pkGoblin->Move(pWp->lX, pWp->lY);
		inst.dwGoblinWalkStartTime = 0;
		inst.dwGoblinWalkDuration = 0;
		EscortCancelArrivalEvent(inst);
	}

	return EscortProcessArrival(inst, pkGoblin, dwNow);
}

void CTreasureHuntManager::OnScheduledGoblinArrival(DWORD dwOwnerPID, BYTE bPath, BYTE bWaypointIndex)
{
	STreasureHuntInstance* pInst = FindInstance(dwOwnerPID);
	if (!pInst || pInst->bPhase != TREASURE_HUNT_PHASE_ESCORT)
		return;

	if (pInst->bEscortState != TREASURE_HUNT_ESCORT_WALKING)
		return;

	if (pInst->bCurrentPath != bPath || pInst->bWaypointIndex != bWaypointIndex)
		return;

	if (pInst->bArrivalHandledWp == bWaypointIndex)
		return;

	pInst->pkArrivalEvent = NULL;

	LPCHARACTER pkGoblin = pInst->dwGoblinVID
		? CHARACTER_MANAGER::instance().Find(pInst->dwGoblinVID)
		: NULL;
	if (!pkGoblin || pkGoblin->IsDead())
		return;

	const SWaypoint* pWp = GetCurrentWaypoint(*pInst);
	if (!pWp || (pWp->bType != TREASURE_HUNT_WP_MOB && pWp->bType != TREASURE_HUNT_WP_CHEST))
		return;

	const long lDx = pWp->lX - pkGoblin->GetX();
	const long lDy = pWp->lY - pkGoblin->GetY();
	const long lStopDist = static_cast<long>(TREASURE_HUNT_ARRIVE_STOP_DIST);
	if ((lDx * lDx + lDy * lDy) > lStopDist * lStopDist)
		return;

	EscortTriggerWaypointArrival(*pInst, pkGoblin, get_dword_time());
}

void CTreasureHuntManager::EscortEnterFight(STreasureHuntInstance& inst, LPCHARACTER pkGoblin, DWORD dwNow)
{
	if (!pkGoblin)
		return;

	if (inst.bEscortState == TREASURE_HUNT_ESCORT_FIGHT)
		return;

	EscortCancelArrivalEvent(inst);
	EscortGoblinStopSynced(pkGoblin);
	EscortGoblinPlayWait1(pkGoblin);
	GoblinChat(pkGoblin, TREASURE_HUNT_CHAT_FIGHT_HELP);
	inst.dwLastFearMotionTime = dwNow;
	inst.dwEscortFightStartTime = dwNow;
	inst.bEscortFightSlowChatSent = 0;
	inst.bEscortState = TREASURE_HUNT_ESCORT_FIGHT;
}

void CTreasureHuntManager::EscortRedirectSeamless(STreasureHuntInstance& inst, LPCHARACTER pkGoblin)
{
	const SWaypoint* pWp = GetCurrentWaypoint(inst);
	if (!pWp || !pkGoblin || pkGoblin->IsDead())
		return;

	// Corner pass-through: retarget without Stop() so walk animation continues.
	pkGoblin->RemoveNoMove();
	pkGoblin->SetNowWalking(true);
	pkGoblin->SetRotationToXY(pWp->lX, pWp->lY);

	if (!pkGoblin->Goto(pWp->lX, pWp->lY) && !pkGoblin->IsStateMove())
		pkGoblin->Goto(pWp->lX, pWp->lY);

	pkGoblin->ResyncMoveDuration(EscortGetWalkPxps(pkGoblin));

	const DWORD dwDuration = pkGoblin->GetCurrentMoveDuration();
	const DWORD dwNow = get_dword_time();
	pkGoblin->SendMovePacket(FUNC_MOVE, 0, pWp->lX, pWp->lY, dwDuration, dwNow);
	pkGoblin->StartStateMachine(1);

	inst.dwGoblinWalkStartTime = dwNow;
	inst.dwGoblinWalkDuration = dwDuration;
	inst.lLastGoblinX = pkGoblin->GetX();
	inst.lLastGoblinY = pkGoblin->GetY();
	inst.bStuckTicks = 0;
	inst.bEscortState = TREASURE_HUNT_ESCORT_WALKING;
}

bool CTreasureHuntManager::EscortTryWaypointArrival(STreasureHuntInstance& inst, LPCHARACTER pkGoblin, DWORD dwNow, bool bMoveLegFinished)
{
	const SWaypoint* pWp = GetCurrentWaypoint(inst);
	if (!pWp || !pkGoblin || pkGoblin->IsDead())
		return false;

	if (inst.bEscortState != TREASURE_HUNT_ESCORT_WALKING)
		return false;

	const long lDx = pWp->lX - pkGoblin->GetX();
	const long lDy = pWp->lY - pkGoblin->GetY();
	const long lDistSq = lDx * lDx + lDy * lDy;

	const long lArriveDist = static_cast<long>(TREASURE_HUNT_ARRIVE_DIST);
	const long lStopDist = static_cast<long>(TREASURE_HUNT_ARRIVE_STOP_DIST);
	const long lArriveDistSq = lArriveDist * lArriveDist;
	const long lStopDistSq = lStopDist * lStopDist;

	bool bReached = false;

	if (pWp->bType == TREASURE_HUNT_WP_TURN)
	{
		bReached = (lDistSq <= lStopDistSq);
	}
	else if (pWp->bType == TREASURE_HUNT_WP_MOB || pWp->bType == TREASURE_HUNT_WP_CHEST)
	{
		// Server fallback only when the goblin is actually at the checkpoint pixel.
		(void)bMoveLegFinished;
		bReached = (lDistSq <= lStopDistSq);
	}
	else
	{
		bReached = (lDistSq <= lArriveDistSq);
	}

	if (!bReached)
		return false;

	return EscortTriggerWaypointArrival(inst, pkGoblin, dwNow);
}

// Shared arrival handler. Called by the position fallback AND by the client-arrival
// trigger. Assumes the decision to "arrive at the current waypoint" is already made.
bool CTreasureHuntManager::EscortProcessArrival(STreasureHuntInstance& inst, LPCHARACTER pkGoblin, DWORD dwNow)
{
	const SWaypoint* pWp = GetCurrentWaypoint(inst);
	if (!pWp || !pkGoblin || pkGoblin->IsDead())
		return false;

	if (inst.bEscortState != TREASURE_HUNT_ESCORT_WALKING)
		return false;

	if (pWp->bType == TREASURE_HUNT_WP_MOB)
	{
		if (inst.bArrivalHandledWp == inst.bWaypointIndex)
			return inst.bEscortState == TREASURE_HUNT_ESCORT_FIGHT;

		inst.bArrivalHandledWp = inst.bWaypointIndex;
		EscortCancelArrivalEvent(inst);
		inst.dwGoblinWalkStartTime = 0;
		inst.dwGoblinWalkDuration = 0;

		if (inst.bWaveMobCount == 0)
			EscortSpawnWave(inst, pkGoblin);

		if (inst.bWaveMobCount > 0)
		{
			EscortEnterFight(inst, pkGoblin, dwNow);
			return true;
		}

		sys_err("TreasureHunt: wave spawn failed owner=%u path=%u wp=%u (skip CP)",
			inst.dwOwnerPID, inst.bCurrentPath, inst.bWaypointIndex);
		inst.bArrivalHandledWp = TREASURE_HUNT_ARRIVAL_WP_NONE;
		++inst.bWaypointIndex;
		EscortAdvance(inst, pkGoblin);
		return true;
	}

	if (pWp->bType == TREASURE_HUNT_WP_TURN)
	{
		if (inst.bArrivalHandledWp == inst.bWaypointIndex)
			return true;

		inst.bArrivalHandledWp = inst.bWaypointIndex;
		++inst.bWaypointIndex;
		inst.bArrivalHandledWp = TREASURE_HUNT_ARRIVAL_WP_NONE;
		EscortRedirectSeamless(inst, pkGoblin);
		return true;
	}

	if (pWp->bType == TREASURE_HUNT_WP_CHEST)
	{
		if (inst.bArrivalHandledWp == inst.bWaypointIndex)
			return inst.bEscortState == TREASURE_HUNT_ESCORT_AT_CHEST;

		inst.bArrivalHandledWp = inst.bWaypointIndex;
		LPCHARACTER pkOwner = CHARACTER_MANAGER::instance().FindByPID(inst.dwOwnerPID);
		EscortHandoffChestPhase(inst, pkGoblin, pkOwner);
		return true;
	}

	return false;
}

// Client reports its rendered goblin reached the current waypoint. This is the
// authoritative VISUAL arrival; the server snaps the goblin onto the waypoint (so the
// ambush spawns exactly on it and the client does not teleport) then processes arrival.
// Anti-cheat: only honored in ESCORT/WALKING and only if the server goblin is already
// within CLIENT_ARRIVE_RADIUS of the waypoint (cannot skip checkpoints or teleport).
void CTreasureHuntManager::OnClientGoblinArrived(LPCHARACTER ch)
{
	if (!ch || !IsDungeonChannel())
		return;

	STreasureHuntInstance* pInst = FindInstance(ch->GetPlayerID());
	if (!pInst || pInst->bPhase != TREASURE_HUNT_PHASE_ESCORT)
		return;

	if (pInst->bEscortState != TREASURE_HUNT_ESCORT_WALKING)
		return;

	LPCHARACTER pkGoblin = pInst->dwGoblinVID
		? CHARACTER_MANAGER::instance().Find(pInst->dwGoblinVID)
		: NULL;
	if (!pkGoblin || pkGoblin->IsDead())
		return;

	const SWaypoint* pWp = GetCurrentWaypoint(*pInst);
	if (!pWp)
		return;

	// Client visual arrival is authoritative: snap server goblin to the checkpoint.
	EscortTriggerWaypointArrival(*pInst, pkGoblin, get_dword_time());
}

void CTreasureHuntManager::EscortHandoffChestPhase(STreasureHuntInstance& inst, LPCHARACTER pkGoblin, LPCHARACTER pkOwner)
{
	if (!pkGoblin)
		return;

	const SPathLayout& path = m_paths[inst.bCurrentPath];
	if (path.lChestX != 0 || path.lChestY != 0)
		pkGoblin->SetRotationToXY(path.lChestX, path.lChestY);

	EscortGoblinStopSynced(pkGoblin);
	inst.bEscortState = TREASURE_HUNT_ESCORT_AT_CHEST;
	inst.dwLastFearMotionTime = get_dword_time();

	EscortGoblinPlayWait(pkGoblin);

	if (pkOwner)
	{
		const bool bCorrect = (inst.bCurrentPath == inst.bCorrectChestPath);
		inst.bPhase = bCorrect ? TREASURE_HUNT_PHASE_CHEST_SUCCESS : TREASURE_HUNT_PHASE_CHEST_FAIL;
		pkOwner->SetQuestFlag(QUEST_FLAG_CHEST_CLAIM_READY, 0);

		if (bCorrect)
		{
			RecordChestProtection(pkOwner);
			PlayChestGlowEffect(inst);
			GoblinChat(pkGoblin, TREASURE_HUNT_CHAT_CORRECT_CHEST);
		}
		else
		{
			GoblinChat(pkGoblin, TREASURE_HUNT_CHAT_WRONG_CHEST);
		}

		FireQuestEnterState(pkOwner, QUEST_STATE_AT_CHEST);

		SendDungeonState(pkOwner);
	}

	sys_log(0, "TreasureHunt: goblin reached final CP owner=%u path=%u correct=%u chest handoff",
		inst.dwOwnerPID, inst.bCurrentPath, inst.bCorrectChestPath);
}

void CTreasureHuntManager::RecordChestProtection(LPCHARACTER ch)
{
	if (!ch)
		return;

	const int iCount = ch->GetQuestFlag(QUEST_FLAG_PROTECTION) + 1;
	ch->SetQuestFlag(QUEST_FLAG_PROTECTION, iCount);

	SendEventUIInfo(ch);

	if (iCount > 0 && (iCount % 5) == 0)
	{
		const int iKeys = ch->GetQuestFlag(QUEST_FLAG_GOBLIN_KEY) + 1;
		ch->SetQuestFlag(QUEST_FLAG_GOBLIN_KEY, iKeys);
	}
}

bool CTreasureHuntManager::EscortAdvanceToNextPath(STreasureHuntInstance& inst)
{
	inst.bPathsAttempted |= (1 << inst.bCurrentPath);

	BYTE bNextPath = TREASURE_HUNT_PATH_MAX;
	BYTE bNextOrderIndex = 0;

	for (int i = 0; i < TREASURE_HUNT_PATH_MAX; ++i)
	{
		const BYTE bPath = inst.bPathOrder[i];
		if (inst.bPathsAttempted & (1 << bPath))
			continue;

		bNextPath = bPath;
		bNextOrderIndex = static_cast<BYTE>(i);
		break;
	}

	if (bNextPath >= TREASURE_HUNT_PATH_MAX)
		return false;

	inst.bPathOrderIndex = bNextOrderIndex;
	inst.bCurrentPath = bNextPath;
	inst.bWaypointIndex = 0;
	inst.bWaveMobCount = 0;
	inst.bEscortState = TREASURE_HUNT_ESCORT_WALKING;
	inst.bPhase = TREASURE_HUNT_PHASE_ESCORT;

	SpawnChestForPath(inst, inst.bCurrentPath);
	return true;
}

void CTreasureHuntManager::TeleportPlayerAndGoblinToSpawn(
	STreasureHuntInstance& inst, LPCHARACTER pkOwner, LPCHARACTER pkGoblin)
{
	LPSECTREE_MAP pkMap = SECTREE_MANAGER::instance().GetMap(inst.lMapIndex);
	if (!pkMap)
		return;

	// Same as GM /goto <x> <y>: local coords -> Show + Stop on current map (no WarpSet reload).
	const long lX = pkMap->m_setting.iBaseX + TREASURE_HUNT_GOBLIN_SPAWN_X * 100;
	const long lY = pkMap->m_setting.iBaseY + TREASURE_HUNT_GOBLIN_SPAWN_Y * 100;

	if (pkOwner)
	{
		pkOwner->Show(inst.lMapIndex, lX, lY, 0);
		pkOwner->Stop();
	}

	if (pkGoblin)
	{
		pkGoblin->Show(inst.lMapIndex, lX, lY, 0);
		pkGoblin->Stop();
	}

	sys_log(0, "TreasureHunt: teleport spawn (goto-style) owner=%u map=%ld pos=%ld,%ld",
		inst.dwOwnerPID, inst.lMapIndex, lX, lY);
}

void CTreasureHuntManager::EscortGoblinResyncAfterWarp(LPCHARACTER pkGoblin) const
{
	if (!pkGoblin || pkGoblin->IsDead())
		return;

	// Chest handoff leaves FUNC_WAIT + SetNoMove on the client. After a goto-style
	// Show(), snap server/client to spawn before the next FUNC_MOVE.
	pkGoblin->RemoveNoMove();
	pkGoblin->Stop();
	pkGoblin->RestartAtSamePos();
	pkGoblin->SyncPacket();
	pkGoblin->SendMovePacket(FUNC_WAIT, 0, 0, 0, 0);
	pkGoblin->SetNowWalking(false);
	pkGoblin->SetNowWalking(true);
}

void CTreasureHuntManager::EscortTryOwnerViewResync(
	STreasureHuntInstance& inst, LPCHARACTER pkOwner, LPCHARACTER pkGoblin, DWORD dwNow)
{
	if (!pkOwner || !pkOwner->GetDesc() || !pkGoblin || pkGoblin->IsDead())
		return;

	const long lDx = pkOwner->GetX() - pkGoblin->GetX();
	const long lDy = pkOwner->GetY() - pkGoblin->GetY();
	const long lViewRange = VIEW_RANGE + VIEW_BONUS_RANGE;
	const long lDistSq = lDx * lDx + lDy * lDy;
	const bool bInView = lDistSq <= lViewRange * lViewRange;

	if (bInView)
	{
		if (inst.bOwnerOutOfView && inst.bEscortState == TREASURE_HUNT_ESCORT_WALKING)
		{
			const bool bWalkLegActive = (inst.dwGoblinWalkStartTime > 0 && inst.dwGoblinWalkDuration > 0
				&& dwNow < inst.dwGoblinWalkStartTime + inst.dwGoblinWalkDuration);

			if (!bWalkLegActive
				&& (inst.dwLastViewResyncTime == 0
					|| dwNow - inst.dwLastViewResyncTime >= TREASURE_HUNT_VIEW_RESYNC_COOLDOWN_MS))
			{
				inst.dwLastViewResyncTime = dwNow;
				EscortGoblinResyncAfterWarp(pkGoblin);
				EscortWalkToCurrentWaypoint(inst, pkGoblin);
				sys_log(0, "TreasureHunt: owner re-enter view resync owner=%u goblin=%u",
					inst.dwOwnerPID, static_cast<DWORD>(pkGoblin->GetVID()));
			}
		}

		inst.bOwnerOutOfView = 0;
	}
	else
	{
		inst.bOwnerOutOfView = 1;
	}
}

void CTreasureHuntManager::EscortResumeAfterChestFail(
	STreasureHuntInstance& inst, LPCHARACTER pkOwner, LPCHARACTER pkGoblin)
{
	TeleportPlayerAndGoblinToSpawn(inst, pkOwner, pkGoblin);

	if (pkOwner)
		pkOwner->SyncPacket();

	if (!pkGoblin || pkGoblin->IsDead())
		return;

	EscortPurgeWaveMobs(inst);

	inst.bPhase = TREASURE_HUNT_PHASE_ESCORT;
	inst.bEscortState = TREASURE_HUNT_ESCORT_WALKING;
	inst.bWaveMobCount = 0;
	inst.bStuckTicks = 0;
	inst.dwLastFearMotionTime = 0;
	inst.dwGoblinWalkStartTime = 0;
	inst.dwGoblinWalkDuration = 0;
	inst.bArrivalHandledWp = TREASURE_HUNT_ARRIVAL_WP_NONE;
	EscortCancelArrivalEvent(inst);

	EscortGoblinResyncAfterWarp(pkGoblin);
	EscortWalkToCurrentWaypoint(inst, pkGoblin);

	sys_log(0, "TreasureHunt: escort resume after chest fail owner=%u path=%u wp=%u",
		inst.dwOwnerPID, inst.bCurrentPath, inst.bWaypointIndex);
}

void CTreasureHuntManager::PlayChestGlowEffect(STreasureHuntInstance& inst)
{
	if (inst.bCurrentPath >= TREASURE_HUNT_PATH_MAX)
		return;

	const DWORD dwChestVID = inst.dwChestVID[inst.bCurrentPath];
	if (!dwChestVID)
		return;

	LPCHARACTER pkChest = CHARACTER_MANAGER::instance().Find(dwChestVID);
	if (!pkChest)
		return;

	pkChest->SpecificEffectPacket("d:/ymir work/effect/background/metinstone_loop_yellow.mse");
}

bool CTreasureHuntManager::IsChestCorrect(LPCHARACTER ch) const
{
	if (!ch)
		return false;

	const STreasureHuntInstance* pInst = FindInstance(ch->GetPlayerID());
	if (!pInst)
		return false;

	return pInst->bCurrentPath == pInst->bCorrectChestPath;
}

void CTreasureHuntManager::OnChestFailConfirm(LPCHARACTER ch)
{
	if (!ch)
		return;

	STreasureHuntInstance* pInst = FindInstance(ch->GetPlayerID());
	if (!pInst || pInst->bPhase != TREASURE_HUNT_PHASE_CHEST_FAIL)
		return;

	LPCHARACTER pkGoblin = pInst->dwGoblinVID
		? CHARACTER_MANAGER::instance().Find(pInst->dwGoblinVID)
		: NULL;

	if (!EscortAdvanceToNextPath(*pInst))
	{
		sys_err("TreasureHunt: EscortAdvanceToNextPath exhausted owner=%u attempted=%u correct=%u - forcing correct path",
			pInst->dwOwnerPID, pInst->bPathsAttempted, pInst->bCorrectChestPath);

		pInst->bCurrentPath = pInst->bCorrectChestPath;
		pInst->bWaypointIndex = 0;
		pInst->bWaveMobCount = 0;
		pInst->bEscortState = TREASURE_HUNT_ESCORT_WALKING;
		pInst->bPhase = TREASURE_HUNT_PHASE_ESCORT;
		SpawnChestForPath(*pInst, pInst->bCurrentPath);
	}

	EscortResumeAfterChestFail(*pInst, ch, pkGoblin);

	if (pkGoblin)
		GoblinChat(pkGoblin, TREASURE_HUNT_CHAT_WRONG_KEY);

	SendMessage(ch, CHAT_TYPE_BIG_NOTICE, TREASURE_HUNT_MSG_DUNGEON_REPLAY_ESCORT);

	SendDungeonState(ch);
}

void CTreasureHuntManager::OnChestSuccessConfirm(LPCHARACTER ch)
{
	if (!ch)
		return;

	STreasureHuntInstance* pInst = FindInstance(ch->GetPlayerID());
	if (!pInst || pInst->bPhase != TREASURE_HUNT_PHASE_CHEST_SUCCESS)
		return;

	ch->SetQuestFlag(QUEST_FLAG_CHEST_CLAIM_READY, 1);

	SendDungeonState(ch);
}

int CTreasureHuntManager::ClaimChestReward(LPCHARACTER ch)
{
	if (!ch)
		return TREASURE_HUNT_CLAIM_FAIL;

	STreasureHuntInstance* pInst = FindInstance(ch->GetPlayerID());
	if (!pInst || pInst->bPhase != TREASURE_HUNT_PHASE_CHEST_SUCCESS)
		return TREASURE_HUNT_CLAIM_FAIL;

	if (!ch->GetQuestFlag(QUEST_FLAG_CHEST_CLAIM_READY))
		return TREASURE_HUNT_CLAIM_FAIL;

	if (ch->GetEmptyInventory(1) == -1)
		return TREASURE_HUNT_CLAIM_INVENTORY_FULL;

	ch->SetQuestFlag(QUEST_FLAG_CHEST_CLAIM_READY, 0);
	pInst->bPhase = TREASURE_HUNT_PHASE_REWARD;

	SetPlayerGold(ch, GetPlayerGold(ch) + 100);
	SendMessage(ch, CHAT_TYPE_BIG_NOTICE, TREASURE_HUNT_MSG_DUNGEON_FIND_TREASURE_BOX);
	SendMessage(ch, CHAT_TYPE_MONEY_INFO, TREASURE_HUNT_MSG_DUNGEON_GIVE_REWARD_GOLD);
	SendInfo(ch);

	return GetProtectionCount(ch);
}

void CTreasureHuntManager::FinishDungeonSuccess(LPCHARACTER ch)
{
	if (!ch)
		return;

	treasure_hunt_finish_leave_info* info = AllocEventInfo<treasure_hunt_finish_leave_info>();
	info->ch = ch;
	event_create(treasure_hunt_finish_leave_event, info, PASSES_PER_SEC(5));
}

int CTreasureHuntManager::GetProtectionCount(LPCHARACTER ch) const
{
	if (!ch)
		return 0;

	const int iCount = ch->GetQuestFlag(QUEST_FLAG_PROTECTION);
	return iCount < 0 ? 0 : iCount;
}

int CTreasureHuntManager::GetGoblinKeyCount(LPCHARACTER ch) const
{
	if (!ch)
		return 0;

	const int iCount = ch->GetQuestFlag(QUEST_FLAG_GOBLIN_KEY);
	return iCount < 0 ? 0 : iCount;
}

void CTreasureHuntManager::OnGoblinMoveEnd(LPCHARACTER pkGoblin)
{
	if (!pkGoblin || !IsDungeonChannel())
		return;

	STreasureHuntInstance* pInst = FindInstanceByGoblinVID(pkGoblin->GetVID());
	if (!pInst || pInst->bPhase != TREASURE_HUNT_PHASE_ESCORT)
		return;

	EscortTryWaypointArrival(*pInst, pkGoblin, get_dword_time(), true);
}

bool CTreasureHuntManager::OnGoblinMoving(LPCHARACTER pkGoblin)
{
	if (!pkGoblin || !IsDungeonChannel())
		return false;

	STreasureHuntInstance* pInst = FindInstanceByGoblinVID(pkGoblin->GetVID());
	if (!pInst || pInst->bPhase != TREASURE_HUNT_PHASE_ESCORT)
		return false;

	return EscortTryWaypointArrival(*pInst, pkGoblin, get_dword_time());
}

void CTreasureHuntManager::EscortWalkToCurrentWaypoint(STreasureHuntInstance& inst, LPCHARACTER pkGoblin)
{
	const SWaypoint* pWp = GetCurrentWaypoint(inst);
	if (!pWp || !pkGoblin || pkGoblin->IsDead())
		return;

	if (inst.bArrivalHandledWp == inst.bWaypointIndex)
		return;

	const DWORD dwNow = get_dword_time();

	if (inst.dwGoblinWalkStartTime > 0 && inst.dwGoblinWalkDuration > 0
		&& dwNow < inst.dwGoblinWalkStartTime + inst.dwGoblinWalkDuration)
		return;

	if (EscortTryWaypointArrival(inst, pkGoblin, dwNow))
		return;

	pkGoblin->Stop();
	pkGoblin->RemoveNoMove();
	// treasure_hunt_goblin motlist: WALK only (no RUN). Run mode = idle slide.
	pkGoblin->SetNowWalking(true);
	pkGoblin->SetRotationToXY(pWp->lX, pWp->lY);
	if (!pkGoblin->Goto(pWp->lX, pWp->lY))
	{
		// Same destination but FSM idle: re-enter move state.
		if (!pkGoblin->IsStateMove())
		{
			pkGoblin->Goto(pWp->lX, pWp->lY);
		}
	}

	// Server Goto uses RUN motion speed (~300 default) for NPCs. Re-sync the move
	// duration to the goblin's REAL walk.msa accumulation (same asset the client
	// renders), so server arrival time == client animation time -> perfect sync.
	pkGoblin->ResyncMoveDuration(EscortGetWalkPxps(pkGoblin));

	const DWORD dwDuration = pkGoblin->GetCurrentMoveDuration();
	pkGoblin->SendMovePacket(FUNC_MOVE, 0, pWp->lX, pWp->lY, dwDuration, dwNow);
	pkGoblin->StartStateMachine(1);

	inst.dwGoblinWalkStartTime = dwNow;
	inst.dwGoblinWalkDuration = dwDuration;
	inst.lLastGoblinX = pkGoblin->GetX();
	inst.lLastGoblinY = pkGoblin->GetY();
	inst.bStuckTicks = 0;
	inst.bEscortState = TREASURE_HUNT_ESCORT_WALKING;

	sys_log(0, "TreasureHunt: goto owner=%u wp=%u type=%u dest=%ld,%ld dur=%u walk=1",
		inst.dwOwnerPID, inst.bWaypointIndex, pWp->bType, pWp->lX, pWp->lY,
		dwDuration);
}

void CTreasureHuntManager::EscortAdvance(STreasureHuntInstance& inst, LPCHARACTER pkGoblin)
{
	EscortWalkToCurrentWaypoint(inst, pkGoblin);
}

bool CTreasureHuntManager::EscortTryCompleteFight(STreasureHuntInstance& inst, LPCHARACTER pkGoblin)
{
	if (!pkGoblin || inst.bEscortState != TREASURE_HUNT_ESCORT_FIGHT)
		return false;

	LPCHARACTER pkOwner = CHARACTER_MANAGER::instance().FindByPID(inst.dwOwnerPID);
	if (!EscortPollWave(inst, pkOwner))
		return false;

	EscortPurgeWaveMobs(inst);
	const int iClearedBefore = inst.iCheckpointCleared;
	++inst.iCheckpointCleared;
	++inst.bWaypointIndex;
	inst.dwGoblinWalkStartTime = 0;
	inst.dwGoblinWalkDuration = 0;
	inst.dwEscortFightStartTime = 0;
	inst.bEscortFightSlowChatSent = 0;
	inst.bArrivalHandledWp = TREASURE_HUNT_ARRIVAL_WP_NONE;
	EscortCancelArrivalEvent(inst);
	if (iClearedBefore <= 0)
		GoblinChat(pkGoblin, TREASURE_HUNT_CHAT_FIGHT_THANKS);
	else
		GoblinChat(pkGoblin, TREASURE_HUNT_CHAT_ESCORT_CONTINUE);
	pkGoblin->RemoveNoMove();
	pkGoblin->SetPosition(POS_STANDING);
	EscortAdvance(inst, pkGoblin);
	return true;
}

void CTreasureHuntManager::OnWaveMobDead(LPCHARACTER pkMob)
{
	if (!pkMob || !IsDungeonChannel())
		return;

	const DWORD dwVID = pkMob->GetVID();

	for (std::map<DWORD, STreasureHuntInstance>::iterator it = m_mapInstances.begin();
		it != m_mapInstances.end(); ++it)
	{
		STreasureHuntInstance& inst = it->second;
		if (inst.bPhase != TREASURE_HUNT_PHASE_ESCORT || inst.bEscortState != TREASURE_HUNT_ESCORT_FIGHT)
			continue;

		bool bWaveMob = false;
		for (BYTE i = 0; i < inst.bWaveMobCount; ++i)
		{
			if (inst.dwWaveMobVID[i] == dwVID)
			{
				bWaveMob = true;
				break;
			}
		}

		if (!bWaveMob)
			continue;

		LPCHARACTER pkGoblin = inst.dwGoblinVID
			? CHARACTER_MANAGER::instance().Find(inst.dwGoblinVID)
			: NULL;

		if (pkGoblin)
			EscortTryCompleteFight(inst, pkGoblin);

		return;
	}
}

void CTreasureHuntManager::EscortPurgeWaveMobs(STreasureHuntInstance& inst)
{
	for (BYTE i = 0; i < inst.bWaveMobCount; ++i)
	{
		const DWORD dwVID = inst.dwWaveMobVID[i];
		if (!dwVID)
			continue;

		LPCHARACTER pkMob = CHARACTER_MANAGER::instance().Find(dwVID);
		if (pkMob)
			M2_DESTROY_CHARACTER(pkMob);

		inst.dwWaveMobVID[i] = 0;
	}

	inst.bWaveMobCount = 0;
}

void CTreasureHuntManager::EscortSpawnWave(STreasureHuntInstance& inst, LPCHARACTER pkGoblin)
{
	const SWaypoint* pWp = GetCurrentWaypoint(inst);
	if (!pWp || pWp->bType != TREASURE_HUNT_WP_MOB)
		return;

	for (BYTE i = 0; i < inst.bWaveMobCount; ++i)
	{
		const DWORD dwOldVID = inst.dwWaveMobVID[i];
		if (!dwOldVID)
			continue;

		LPCHARACTER pkOld = CHARACTER_MANAGER::instance().Find(dwOldVID);
		if (pkOld && !pkOld->IsDead())
			return;
	}

	int iCount = static_cast<int>(pWp->bMobCount);
	if (iCount <= 0)
		iCount = 6;
	if (iCount > TREASURE_HUNT_WAVE_MAX_MOBS)
		iCount = TREASURE_HUNT_WAVE_MAX_MOBS;

	inst.bWaveMobCount = 0;

	const long lBaseX = pWp->lX;
	const long lBaseY = pWp->lY;

	for (int i = 0; i < iCount; ++i)
	{
		DWORD dwMobVnum = pWp->dwMobVnum;
		if (dwMobVnum == 0)
			dwMobVnum = PickRandomWaveMobVnum();
		if (!dwMobVnum)
			continue;

		// Spread around the goblin (1-cell offsets) so mobs are in attack range.
		const long lPixelX = lBaseX + ((i % 4) - 1) * 100;
		const long lPixelY = lBaseY + ((i / 4) - 1) * 100;

		LPCHARACTER pkMob = SpawnTreasureNpcPixel(dwMobVnum, inst.lMapIndex, lPixelX, lPixelY);
		if (!pkMob)
			continue;

		// Mobs target the goblin first; aggro switches to the player on hit.
		if (pkGoblin && !pkGoblin->IsDead())
		{
			pkMob->SetAggressive();
			pkMob->BeginFight(pkGoblin);
			pkMob->StartStateMachine(1);
		}

		if (inst.bWaveMobCount < TREASURE_HUNT_WAVE_MAX_MOBS)
			inst.dwWaveMobVID[inst.bWaveMobCount++] = pkMob->GetVID();
	}

	sys_log(0, "TreasureHunt: wave spawn owner=%u path=%u wp=%u wave=%d count=%u pool=%u",
		inst.dwOwnerPID, inst.bCurrentPath, inst.bWaypointIndex,
		inst.iCheckpointCleared + 1, inst.bWaveMobCount, m_waveMobPoolSize);
}

bool CTreasureHuntManager::EscortPollWave(STreasureHuntInstance& inst, LPCHARACTER pkOwner)
{
	BYTE bRemaining = 0;

	for (BYTE i = 0; i < inst.bWaveMobCount; ++i)
	{
		const DWORD dwVID = inst.dwWaveMobVID[i];
		if (!dwVID)
			continue;

		LPCHARACTER pkMob = CHARACTER_MANAGER::instance().Find(dwVID);
		if (!pkMob || pkMob->IsDead())
		{
			// Mob died (or vanished): award 1 Doblon and clear the slot.
			inst.dwWaveMobVID[i] = 0;
			if (pkOwner)
			{
				SetPlayerGold(pkOwner, GetPlayerGold(pkOwner) + 1);
				SendMessage(pkOwner, CHAT_TYPE_MONEY_INFO,
					TREASURE_HUNT_MSG_DUNGEON_GET_GOLD_IN_DUNGEON_WHEN_MOB_KILL);
				SendEventUIInfo(pkOwner);
			}
		}
		else
		{
			++bRemaining;
		}
	}

	return bRemaining == 0;
}

void CTreasureHuntManager::ProcessEscort()
{
	const DWORD dwNow = get_dword_time();

	for (std::map<DWORD, STreasureHuntInstance>::iterator it = m_mapInstances.begin();
		it != m_mapInstances.end(); ++it)
	{
		STreasureHuntInstance& inst = it->second;
		if (inst.bPhase != TREASURE_HUNT_PHASE_ESCORT)
			continue;

		LPCHARACTER pkGoblin = inst.dwGoblinVID
			? CHARACTER_MANAGER::instance().Find(inst.dwGoblinVID)
			: NULL;
		if (!pkGoblin || pkGoblin->IsDead())
			continue;

		LPCHARACTER pkOwner = CHARACTER_MANAGER::instance().FindByPID(inst.dwOwnerPID);

		if (inst.bEscortState == TREASURE_HUNT_ESCORT_WALKING)
		{
			if (EscortTryWaypointArrival(inst, pkGoblin, dwNow))
				continue;

			// FUNC_MOVE duration still running: do not restart Goto (that reset the spawn timer).
			if (inst.dwGoblinWalkStartTime > 0 && inst.dwGoblinWalkDuration > 0
				&& dwNow < inst.dwGoblinWalkStartTime + inst.dwGoblinWalkDuration)
				continue;

			if (inst.bArrivalHandledWp == inst.bWaypointIndex)
				continue;

			if (!pkGoblin->IsStateMove())
			{
				const SWaypoint* pWp = GetCurrentWaypoint(inst);
				if (!pWp)
					continue;

				const long lDx = pWp->lX - pkGoblin->GetX();
				const long lDy = pWp->lY - pkGoblin->GetY();
				const long lDistSq = lDx * lDx + lDy * lDy;

				const long lStopDist = static_cast<long>(TREASURE_HUNT_ARRIVE_STOP_DIST);
				const long lStopDistSq = lStopDist * lStopDist;

				if (pkGoblin->GetX() == inst.lLastGoblinX && pkGoblin->GetY() == inst.lLastGoblinY)
				{
					if (inst.bStuckTicks < 255)
						++inst.bStuckTicks;
				}
				else
				{
					inst.bStuckTicks = 0;
					inst.lLastGoblinX = pkGoblin->GetX();
					inst.lLastGoblinY = pkGoblin->GetY();
				}

				if (lDistSq > lStopDistSq && inst.bStuckTicks >= 5)
					EscortWalkToCurrentWaypoint(inst, pkGoblin);
			}
		}
		else if (inst.bEscortState == TREASURE_HUNT_ESCORT_FIGHT)
		{
			if (!EscortTryCompleteFight(inst, pkGoblin))
			{
				if (!inst.bEscortFightSlowChatSent
					&& inst.dwEscortFightStartTime > 0
					&& dwNow - inst.dwEscortFightStartTime >= 30000)
				{
					inst.bEscortFightSlowChatSent = 1;
					GoblinChat(pkGoblin, TREASURE_HUNT_CHAT_FIGHT_DISAPPOINTED);
				}

				if (dwNow - inst.dwLastFearMotionTime >= static_cast<DWORD>(TREASURE_HUNT_FEAR_MOTION_SEC) * 1000)
				{
					inst.dwLastFearMotionTime = dwNow;
					EscortGoblinPlayWait1(pkGoblin);
					GoblinChat(pkGoblin, TREASURE_HUNT_CHAT_FIGHT_PLEAD);
				}
			}
		}
		else if (inst.bEscortState == TREASURE_HUNT_ESCORT_AT_CHEST)
		{
			if (dwNow - inst.dwLastFearMotionTime >= 2000)
			{
				inst.dwLastFearMotionTime = dwNow;
				EscortGoblinPlayWait(pkGoblin);
			}
		}

		if (pkOwner && pkOwner->GetDesc())
		{
			EscortTryOwnerViewResync(inst, pkOwner, pkGoblin, dwNow);

			if (inst.dwLastUISyncTime == 0 || dwNow - inst.dwLastUISyncTime >= 1000)
			{
				inst.dwLastUISyncTime = dwNow;
				SendInfo(pkOwner);
			}
		}
	}
}

void CTreasureHuntManager::ProcessDungeonUISync()
{
	const DWORD dwNow = get_dword_time();

	for (std::map<DWORD, STreasureHuntInstance>::iterator it = m_mapInstances.begin();
		it != m_mapInstances.end(); ++it)
	{
		STreasureHuntInstance& inst = it->second;
		if (inst.bPhase != TREASURE_HUNT_PHASE_BUFF)
			continue;

		LPCHARACTER pkOwner = CHARACTER_MANAGER::instance().FindByPID(inst.dwOwnerPID);
		if (!pkOwner || !pkOwner->GetDesc())
			continue;

		if (inst.dwLastUISyncTime == 0 || dwNow - inst.dwLastUISyncTime >= 1000)
		{
			inst.dwLastUISyncTime = dwNow;
			SendInfo(pkOwner);
		}
	}
}

bool CTreasureHuntManager::ApplyGoblinBuffInternal(STreasureHuntInstance& inst, LPCHARACTER pkGoblin, BYTE bBuff)
{
	if (!pkGoblin || bBuff >= TREASURE_HUNT_BUFF_MAX)
		return false;

	switch (bBuff)
	{
		case TREASURE_HUNT_BUFF_HP:
		{
			const int iCurMax = pkGoblin->GetMaxHP();
			const int iTargetMax = TREASURE_HUNT_GOBLIN_MAX_HP;
			if (iCurMax < iTargetMax)
			{
				const int iDelta = iTargetMax - iCurMax;
				pkGoblin->PointChange(POINT_MAX_HP, iDelta);
				pkGoblin->PointChange(POINT_HP, iDelta);
			}
			break;
		}

		case TREASURE_HUNT_BUFF_DEF:
			pkGoblin->PointChange(POINT_DEF_GRADE, 50);
			break;

		case TREASURE_HUNT_BUFF_POISON:
		{
			DWORD dwImmune = IMMUNE_POISON | pkGoblin->GetMobTable().dwImmuneFlag;
			pkGoblin->SetImmuneFlag(dwImmune);
			break;
		}

		case TREASURE_HUNT_BUFF_SPEED:
			pkGoblin->PointChange(POINT_MOV_SPEED, 100);
			if (inst.bPhase == TREASURE_HUNT_PHASE_ESCORT
				&& inst.bEscortState == TREASURE_HUNT_ESCORT_WALKING)
			{
				EscortWalkToCurrentWaypoint(inst, pkGoblin);
			}
			break;

		default:
			return false;
	}

	pkGoblin->UpdatePacket();
	return true;
}

int CTreasureHuntManager::ApplyGoblinBuff(LPCHARACTER ch, BYTE bBuff)
{
	if (!ch || bBuff >= TREASURE_HUNT_BUFF_MAX)
		return TREASURE_HUNT_BUFF_INVALID;

	STreasureHuntInstance* pInst = FindInstance(ch->GetPlayerID());
	if (!pInst || pInst->bPhase != TREASURE_HUNT_PHASE_BUFF)
		return TREASURE_HUNT_BUFF_INVALID;

	const BYTE bMask = static_cast<BYTE>(1 << bBuff);
	if (pInst->bGoblinBuffsTaken & bMask)
		return TREASURE_HUNT_BUFF_ALREADY;

	const int iCost = (bBuff == TREASURE_HUNT_BUFF_SPEED)
		? TREASURE_HUNT_BUFF_COST_SPEED
		: TREASURE_HUNT_BUFF_COST_STANDARD;

	if (static_cast<long long>(ch->GetGold()) < iCost)
		return TREASURE_HUNT_BUFF_NO_GOLD;

	LPCHARACTER pkGoblin = CHARACTER_MANAGER::instance().Find(pInst->dwGoblinVID);
	if (!pkGoblin)
		return TREASURE_HUNT_BUFF_INVALID;

	ch->PointChange(POINT_GOLD, -iCost);

	if (!ApplyGoblinBuffInternal(*pInst, pkGoblin, bBuff))
	{
		ch->PointChange(POINT_GOLD, iCost);
		return TREASURE_HUNT_BUFF_INVALID;
	}

	pInst->bGoblinBuffsTaken |= bMask;
	SendDungeonState(ch);
	return TREASURE_HUNT_BUFF_OK;
}

bool CTreasureHuntManager::HasGoblinBuff(LPCHARACTER ch, BYTE bBuff) const
{
	if (!ch || bBuff >= TREASURE_HUNT_BUFF_MAX)
		return false;

	const STreasureHuntInstance* pInst = FindInstance(ch->GetPlayerID());
	if (!pInst)
		return false;

	return (pInst->bGoblinBuffsTaken & static_cast<BYTE>(1 << bBuff)) != 0;
}

BYTE CTreasureHuntManager::GetGoblinBuffMask(LPCHARACTER ch) const
{
	const STreasureHuntInstance* pInst = FindInstance(ch->GetPlayerID());
	if (!pInst)
		return 0;

	return pInst->bGoblinBuffsTaken;
}

void CTreasureHuntManager::DungeonCore_HandleEnterRequest(const TPacketGGTreasureHunt* p)
{
	if (!IsDungeonChannel() || !p)
		return;

	TPacketGGTreasureHunt reply;
	memset(&reply, 0, sizeof(reply));
	reply.bHeader = HEADER_GG_TREASURE_HUNT;
	reply.dwPID = p->dwPID;
	reply.lReturnMapIndex = p->lReturnMapIndex;
	reply.lReturnX = p->lReturnX;
	reply.lReturnY = p->lReturnY;
	reply.bReturnChannel = p->bReturnChannel;

	if (!IsEnabled())
	{
		reply.bSubHeader = TREASURE_HUNT_GG_ENTER_FAIL;
		reply.bFailReason = TREASURE_HUNT_FAIL_DISABLED;
		SendP2PPacket(reply);
		return;
	}

	if (FindInstance(p->dwPID))
	{
		reply.bSubHeader = TREASURE_HUNT_GG_ENTER_FAIL;
		reply.bFailReason = TREASURE_HUNT_FAIL_ALREADY;
		SendP2PPacket(reply);
		return;
	}

	const long lPrivateMapIndex = SECTREE_MANAGER::instance().CreatePrivateMap(TREASURE_HUNT_MAP_INDEX);
	if (!lPrivateMapIndex)
	{
		reply.bSubHeader = TREASURE_HUNT_GG_ENTER_FAIL;
		reply.bFailReason = TREASURE_HUNT_FAIL_MAP;
		SendP2PPacket(reply);
		return;
	}

	LPSECTREE_MAP pkSectreeMap = SECTREE_MANAGER::instance().GetMap(lPrivateMapIndex);
	if (!pkSectreeMap)
	{
		SECTREE_MANAGER::instance().DestroyPrivateMap(lPrivateMapIndex);
		reply.bSubHeader = TREASURE_HUNT_GG_ENTER_FAIL;
		reply.bFailReason = TREASURE_HUNT_FAIL_MAP;
		SendP2PPacket(reply);
		return;
	}

	STreasureHuntInstance inst;
	memset(&inst, 0, sizeof(inst));
	inst.dwOwnerPID = p->dwPID;
	inst.lMapIndex = lPrivateMapIndex;
	inst.lReturnMapIndex = p->lReturnMapIndex;
	inst.lReturnX = p->lReturnX;
	inst.lReturnY = p->lReturnY;
	inst.bReturnChannel = p->bReturnChannel;
	inst.bCorrectChestPath = static_cast<BYTE>(number(0, TREASURE_HUNT_PATH_MAX - 1));
	inst.bCurrentPath = TREASURE_HUNT_PATH_RIGHT;
	inst.bPhase = TREASURE_HUNT_PHASE_NONE;

	if (!SpawnDungeonEntities(inst))
	{
		SECTREE_MANAGER::instance().DestroyPrivateMap(lPrivateMapIndex);
		reply.bSubHeader = TREASURE_HUNT_GG_ENTER_FAIL;
		reply.bFailReason = TREASURE_HUNT_FAIL_SPAWN;
		SendP2PPacket(reply);
		return;
	}

	m_mapInstances.insert(std::make_pair(inst.dwOwnerPID, inst));

	reply.bSubHeader = TREASURE_HUNT_GG_ENTER_SUCCESS;
	reply.lPrivateMapIndex = lPrivateMapIndex;
	reply.lSpawnX = pkSectreeMap->m_setting.posSpawn.x;
	reply.lSpawnY = pkSectreeMap->m_setting.posSpawn.y;
	SendP2PPacket(reply);

	sys_log(0, "TreasureHunt: instance created pid=%u map=%ld dungeon_ch=%u", p->dwPID, lPrivateMapIndex, g_bChannel);
}

void CTreasureHuntManager::DungeonCore_HandleCleanup(const TPacketGGTreasureHunt* p)
{
	if (!IsDungeonChannel() || !p)
		return;

	STreasureHuntInstance* pInst = FindInstance(p->dwPID);
	if (!pInst)
		return;

	const long lMapIndex = pInst->lMapIndex;
	const STreasureHuntInstance instCopy = *pInst;
	KillInstanceGoblin(instCopy.dwGoblinVID);
	KillInstanceChests(instCopy);
	DestroyInstance(p->dwPID);
	QueueDestroyPrivateMap(lMapIndex, 0);
}

void CTreasureHuntManager::DungeonCore_HandleLeaveRequest(const TPacketGGTreasureHunt* p)
{
	if (!IsDungeonChannel() || !p)
		return;

	LPCHARACTER ch = CHARACTER_MANAGER::instance().FindByPID(p->dwPID);
	if (ch)
		LeaveDungeon(ch, false);
	else
		DungeonCore_HandleCleanup(p);
}

void CTreasureHuntManager::NormalCore_HandleEnterReply(const TPacketGGTreasureHunt* p)
{
	if (IsDungeonChannel() || !p)
		return;

	LPCHARACTER ch = CHARACTER_MANAGER::instance().FindByPID(p->dwPID);
	if (!ch)
		return;

	ch->SetQuestFlag(QUEST_FLAG_PENDING, 0);

	if (p->bSubHeader == TREASURE_HUNT_GG_ENTER_SUCCESS)
	{
		if (ch->CountSpecifyItem(TREASURE_HUNT_ITEM_TICKET) < 1)
		{
			TPacketGGTreasureHunt cleanup;
			memset(&cleanup, 0, sizeof(cleanup));
			cleanup.bHeader = HEADER_GG_TREASURE_HUNT;
			cleanup.bSubHeader = TREASURE_HUNT_GG_CLEANUP;
			cleanup.dwPID = p->dwPID;
			SendP2PPacket(cleanup);

			SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_EVENT_CANNOT_USE_DUNGEON_TICKET);
			return;
		}

		ch->RemoveSpecifyItem(TREASURE_HUNT_ITEM_TICKET, 1);
		PrepareDungeonQuestFlags(ch);
		ch->SaveExitLocation();
		if (!ch->WarpSet(p->lSpawnX, p->lSpawnY, p->lPrivateMapIndex, TREASURE_HUNT_MAP_INDEX))
		{
			return;
		}
		SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_DUNGEON_ESCORT_START_1);
		SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_DUNGEON_ESCORT_START_2);
		SendDungeonState(ch);
		return;
	}

	if (p->bSubHeader == TREASURE_HUNT_GG_ENTER_FAIL)
	{
		switch (p->bFailReason)
		{
			case TREASURE_HUNT_FAIL_ALREADY:
				break;
			case TREASURE_HUNT_FAIL_DISABLED:
				SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_EVENT_OFF);
				break;
			case TREASURE_HUNT_FAIL_SPAWN:
				break;
			case TREASURE_HUNT_FAIL_MAP:
			default:
				break;
		}
	}
}

void CTreasureHuntManager::ProcessP2PPacket(const TPacketGGTreasureHunt* p)
{
	if (!p)
		return;

	switch (p->bSubHeader)
	{
		case TREASURE_HUNT_GG_ENTER_REQUEST:
			DungeonCore_HandleEnterRequest(p);
			break;

		case TREASURE_HUNT_GG_ENTER_SUCCESS:
		case TREASURE_HUNT_GG_ENTER_FAIL:
			NormalCore_HandleEnterReply(p);
			break;

		case TREASURE_HUNT_GG_LEAVE_REQUEST:
			DungeonCore_HandleLeaveRequest(p);
			break;

		case TREASURE_HUNT_GG_CLEANUP:
			DungeonCore_HandleCleanup(p);
			break;

		case TREASURE_HUNT_GG_FORCE_CLOSE:
			DungeonCore_HandleForceClose();
			break;

		default:
			sys_err("CTreasureHuntManager::ProcessP2PPacket unknown subheader %u", p->bSubHeader);
			break;
	}
}

bool CTreasureHuntManager::TryEnterDungeon(LPCHARACTER ch, LPITEM pkTicket)
{
	if (!ch || !pkTicket)
		return false;

	if (!IsEnabled())
	{
		SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_EVENT_OFF);
		return false;
	}

	if (ch->GetLevel() < TREASURE_HUNT_REFERENCE_LEVEL)
	{
		SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_EVENT_CANNOT_ENTER_DUNGEON_LEVEL);
		return false;
	}

	if (ch->GetParty())
	{
		SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_EVENT_CANNOT_ENTER_DUNGEON_PARTY);
		return false;
	}

	if (GetPlayerGold(ch) >= TREASURE_HUNT_ENTER_DUNGEON_LIMIT_GOLD)
	{
		SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_CANNOT_ENTER_DUNGEON_MAX_GOLD,
			static_cast<DWORD>(GetPlayerGold(ch)));
		return false;
	}

	if (ch->GetQuestFlag(QUEST_FLAG_PENDING))
	{
		return false;
	}

	if (IsInTreasureHuntMap(ch))
	{
		return false;
	}

	if (IsInDungeon(ch))
	{
		if (!IsDungeonChannel())
		{
			TPacketGGTreasureHunt cleanup;
			memset(&cleanup, 0, sizeof(cleanup));
			cleanup.bHeader = HEADER_GG_TREASURE_HUNT;
			cleanup.bSubHeader = TREASURE_HUNT_GG_CLEANUP;
			cleanup.dwPID = ch->GetPlayerID();
			SendP2PPacket(cleanup);
			ClearDungeonQuestFlags(ch);
		}
		else
		{
			return false;
		}
	}

	if (IsDungeonChannel())
	{
		if (FindInstance(ch->GetPlayerID()))
		{
			return false;
		}

		const long lPrivateMapIndex = SECTREE_MANAGER::instance().CreatePrivateMap(TREASURE_HUNT_MAP_INDEX);
		if (!lPrivateMapIndex)
		{
			return false;
		}

		LPSECTREE_MAP pkSectreeMap = SECTREE_MANAGER::instance().GetMap(lPrivateMapIndex);
		if (!pkSectreeMap)
		{
			SECTREE_MANAGER::instance().DestroyPrivateMap(lPrivateMapIndex);
			return false;
		}

		STreasureHuntInstance inst;
		memset(&inst, 0, sizeof(inst));
		inst.dwOwnerPID = ch->GetPlayerID();
		inst.lMapIndex = lPrivateMapIndex;
		inst.lReturnMapIndex = ch->GetMapIndex();
		inst.lReturnX = ch->GetX();
		inst.lReturnY = ch->GetY();
		inst.bReturnChannel = g_bChannel;
		inst.bCorrectChestPath = static_cast<BYTE>(number(0, TREASURE_HUNT_PATH_MAX - 1));
		inst.bCurrentPath = TREASURE_HUNT_PATH_RIGHT;
		inst.bPhase = TREASURE_HUNT_PHASE_NONE;

		if (!SpawnDungeonEntities(inst))
		{
			SECTREE_MANAGER::instance().DestroyPrivateMap(lPrivateMapIndex);
			return false;
		}

		m_mapInstances.insert(std::make_pair(inst.dwOwnerPID, inst));
		PrepareDungeonQuestFlags(ch);
		ch->SaveExitLocation();
		ch->WarpSet(pkSectreeMap->m_setting.posSpawn.x, pkSectreeMap->m_setting.posSpawn.y, lPrivateMapIndex);
		pkTicket->SetCount(pkTicket->GetCount() - 1);
		SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_DUNGEON_ESCORT_START_1);
		SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_DUNGEON_ESCORT_START_2);
		SendDungeonState(ch);
		return true;
	}

	TPacketGGTreasureHunt pack;
	memset(&pack, 0, sizeof(pack));
	pack.bHeader = HEADER_GG_TREASURE_HUNT;
	pack.bSubHeader = TREASURE_HUNT_GG_ENTER_REQUEST;
	pack.dwPID = ch->GetPlayerID();
	pack.lReturnMapIndex = ch->GetMapIndex();
	pack.lReturnX = ch->GetX();
	pack.lReturnY = ch->GetY();
	pack.bReturnChannel = g_bChannel;
	SendP2PPacket(pack);

	ch->SetQuestFlag(QUEST_FLAG_PENDING, 1);
	return true;
}

void CTreasureHuntManager::LeaveDungeon(LPCHARACTER ch, bool bSuccess)
{
	if (!ch)
		return;

	STreasureHuntInstance* pInst = FindInstance(ch->GetPlayerID());
	if (!pInst)
	{
		if (IsInTreasureHuntMap(ch) || ch->GetQuestFlag(QUEST_FLAG_IN_DUNGEON))
		{
			ClearDungeonQuestFlags(ch);
			if (ch->GetDesc())
			{
				SendDungeonClearState(ch);
				SendEventUIInfo(ch);
			}
		}
		return;
	}

	const long lReturnX = pInst->lReturnX;
	const long lReturnY = pInst->lReturnY;
	const long lReturnMapIndex = pInst->lReturnMapIndex;
	const long lMapIndex = pInst->lMapIndex;
	STreasureHuntInstance instCopy = *pInst;

	EscortPurgeWaveMobs(instCopy);
	DestroyInstance(ch->GetPlayerID());
	ClearDungeonQuestFlags(ch);
	KillInstanceGoblin(instCopy.dwGoblinVID);
	KillInstanceChests(instCopy);

	if (bSuccess && ch->GetDesc())
		SendMessage(ch, CHAT_TYPE_BIG_NOTICE, TREASURE_HUNT_MSG_DUNGEON_FIND_TREASURE_BOX);

	if (ch->GetDesc())
	{
		SendDungeonClearState(ch);
		ch->WarpSet(lReturnX, lReturnY, lReturnMapIndex);
		SendDungeonClearState(ch);
		SendEventUIInfo(ch);
	}

	QueueDestroyPrivateMap(lMapIndex, PASSES_PER_SEC(1));
}

void CTreasureHuntManager::OnPlayerDisconnect(LPCHARACTER ch)
{
	if (!ch)
		return;

	if (!IsDungeonChannel())
	{
		if (ch->GetQuestFlag(QUEST_FLAG_PENDING))
			ch->SetQuestFlag(QUEST_FLAG_PENDING, 0);
		return;
	}

	STreasureHuntInstance* pInst = FindInstance(ch->GetPlayerID());
	if (!pInst)
		return;

	const long lMapIndex = pInst->lMapIndex;
	STreasureHuntInstance instCopy = *pInst;

	EscortPurgeWaveMobs(instCopy);
	DestroyInstance(ch->GetPlayerID());
	ClearDungeonQuestFlags(ch);
	KillInstanceGoblin(instCopy.dwGoblinVID);
	KillInstanceChests(instCopy);

	// Do not DestroyPrivateMap/WarpSet here: disconnect is already in progress.
	QueueDestroyPrivateMap(lMapIndex, PASSES_PER_SEC(5));
}

void CTreasureHuntManager::OnPlayerDead(LPCHARACTER ch)
{
	if (!ch || !IsDungeonChannel())
		return;

	if (!FindInstance(ch->GetPlayerID()))
		return;

	SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_DUNGEON_GIVEUP_1);
	SendMessage(ch, CHAT_TYPE_INFO, TREASURE_HUNT_MSG_DUNGEON_GIVEUP_2);
	LeaveDungeon(ch, false);
}

void CTreasureHuntManager::NotifyGoblinHPChanged(LPCHARACTER pkGoblin)
{
	if (!pkGoblin || pkGoblin->IsDead() || !IsDungeonChannel())
		return;

	const STreasureHuntInstance* pInst = FindInstanceByGoblinVID(pkGoblin->GetVID());
	if (!pInst || pInst->bPhase != TREASURE_HUNT_PHASE_ESCORT)
		return;

	LPCHARACTER pkOwner = CHARACTER_MANAGER::instance().FindByPID(pInst->dwOwnerPID);
	if (pkOwner && pkOwner->GetDesc())
		SendInfo(pkOwner);
}

void CTreasureHuntManager::OnGoblinDead(LPCHARACTER pkGoblin)
{
	if (!pkGoblin || !IsDungeonChannel())
		return;

	STreasureHuntInstance* pInst = FindInstanceByGoblinVID(pkGoblin->GetVID());
	if (!pInst)
		return;

	LPCHARACTER ch = CHARACTER_MANAGER::instance().FindByPID(pInst->dwOwnerPID);
	if (ch)
	{
		ScheduleGoblinFailLeave(ch, *pInst);
		return;
	}

	const long lMapIndex = pInst->lMapIndex;
	const STreasureHuntInstance instCopy = *pInst;
	DestroyInstance(pInst->dwOwnerPID);
	KillInstanceGoblin(instCopy.dwGoblinVID);
	KillInstanceChests(instCopy);
	QueueDestroyPrivateMap(lMapIndex, PASSES_PER_SEC(2));
}

bool CTreasureHuntManager::ForceGoblinFail(LPCHARACTER ch)
{
	if (!ch)
		return false;

	if (!IsDungeonChannel())
	{
		ch->ChatPacket(CHAT_TYPE_INFO, "[Hazine Avi] Bu komut sadece hazine adasi gorevinde calisir.");
		return false;
	}

	STreasureHuntInstance* pInst = FindInstance(ch->GetPlayerID());
	if (!pInst)
	{
		ch->ChatPacket(CHAT_TYPE_INFO, "[Hazine Avi] Aktif bir Hazine Avi gorevin yok.");
		return false;
	}

	if (pInst->dwGoblinVID)
	{
		LPCHARACTER pkGoblin = CHARACTER_MANAGER::instance().Find(pInst->dwGoblinVID);
		if (pkGoblin && !pkGoblin->IsDead())
		{
			pkGoblin->Dead();
			return true;
		}
	}

	ScheduleGoblinFailLeave(ch, *pInst);
	return true;
}

void CTreasureHuntManager::OnPlayerWarpOut(LPCHARACTER ch)
{
	if (!ch || !IsDungeonChannel())
		return;

	STreasureHuntInstance* pInst = FindInstance(ch->GetPlayerID());
	if (!pInst)
		return;

	const long lMapIndex = pInst->lMapIndex;
	STreasureHuntInstance instCopy = *pInst;

	EscortPurgeWaveMobs(instCopy);
	DestroyInstance(ch->GetPlayerID());
	ClearDungeonQuestFlags(ch);
	KillInstanceGoblin(instCopy.dwGoblinVID);
	KillInstanceChests(instCopy);
	QueueDestroyPrivateMap(lMapIndex, PASSES_PER_SEC(2));

	if (ch->GetDesc())
		SendInfo(ch);
}

void CTreasureHuntManager::SendInfo(LPCHARACTER ch)
{
	if (!ch || !ch->GetDesc())
		return;

	SyncPlayerEventGeneration(ch);

	SendEventUIInfo(ch);

	const STreasureHuntInstance* pInst = FindInstance(ch->GetPlayerID());
	if (pInst || IsInTreasureHuntMap(ch) || ch->GetQuestFlag(QUEST_FLAG_IN_DUNGEON))
		SendDungeonState(ch);
}

void CTreasureHuntManager::SendMessage(LPCHARACTER ch, BYTE bChatType, BYTE bMessageType, DWORD dwData)
{
	if (!ch || !ch->GetDesc())
		return;

	TPacketGCTreasureHuntMessage packet;
	memset(&packet, 0, sizeof(packet));

	packet.bHeader = HEADER_GC_TREASURE_HUNT;
	packet.wSize = sizeof(packet);
	packet.bSubHeader = TREASURE_HUNT_GC_MESSAGE;
	packet.bChatType = bChatType;
	packet.bMessageType = bMessageType;
	packet.dwData = dwData;

	ch->GetDesc()->Packet(&packet, sizeof(packet));
}

void CTreasureHuntManager::SendDungeonState(LPCHARACTER ch)
{
	if (!ch || !ch->GetDesc())
		return;

	TPacketGCTreasureHuntDungeonState packet;
	memset(&packet, 0, sizeof(packet));

	packet.bHeader = HEADER_GC_TREASURE_HUNT;
	packet.wSize = sizeof(packet);
	packet.bSubHeader = TREASURE_HUNT_GC_DUNGEON_STATE;
	packet.bIsEnable = IsEnabled() ? 1 : 0;
	packet.dwGold = static_cast<DWORD>(GetPlayerGold(ch));
	packet.dwRound = static_cast<DWORD>(GetTotalCompletedRound(ch));
	packet.bDungeonPhase = TREASURE_HUNT_PHASE_NONE;
	packet.bInDungeon = 0;

	const STreasureHuntInstance* pInst = FindInstance(ch->GetPlayerID());
	if (pInst)
	{
		packet.bInDungeon = 1;
		packet.bDungeonPhase = pInst->bPhase;
		packet.bCurrentPath = pInst->bCurrentPath;
		packet.bCorrectChestPath = pInst->bCorrectChestPath;
		packet.iCheckpointCleared = pInst->iCheckpointCleared;
		packet.bGoblinBuffMask = pInst->bGoblinBuffsTaken;

		LPCHARACTER pkGoblin = pInst->dwGoblinVID
			? CHARACTER_MANAGER::instance().Find(pInst->dwGoblinVID)
			: NULL;
		if (pkGoblin && !pkGoblin->IsDead())
		{
			packet.dwGoblinHP = static_cast<DWORD>(pkGoblin->GetHP());
			packet.dwGoblinMaxHP = static_cast<DWORD>(pkGoblin->GetMaxHP());
		}
	}
	else if (IsInTreasureHuntMap(ch) || ch->GetQuestFlag(QUEST_FLAG_IN_DUNGEON))
	{
		packet.bInDungeon = 1;
	}

	ch->GetDesc()->Packet(&packet, sizeof(packet));
}

void CTreasureHuntManager::SendDungeonClearState(LPCHARACTER ch)
{
	if (!ch || !ch->GetDesc())
		return;

	TPacketGCTreasureHuntDungeonState packet;
	memset(&packet, 0, sizeof(packet));

	packet.bHeader = HEADER_GC_TREASURE_HUNT;
	packet.wSize = sizeof(packet);
	packet.bSubHeader = TREASURE_HUNT_GC_DUNGEON_STATE;
	packet.bIsEnable = IsEnabled() ? 1 : 0;
	packet.dwGold = static_cast<DWORD>(GetPlayerGold(ch));
	packet.dwRound = static_cast<DWORD>(GetTotalCompletedRound(ch));
	packet.bInDungeon = 0;
	packet.bDungeonPhase = TREASURE_HUNT_PHASE_NONE;

	ch->GetDesc()->Packet(&packet, sizeof(packet));
}

int CTreasureHuntManager::ProcessPacket(LPCHARACTER ch, const char* data, size_t uiBytes)
{
	if (!ch || uiBytes < sizeof(TPacketCGTreasureHunt))
		return -1;

	const TPacketCGTreasureHunt* p = reinterpret_cast<const TPacketCGTreasureHunt*>(data);

	switch (p->bSubHeader)
	{
		case TREASURE_HUNT_CG_REQUEST_INFO:
			SendInfo(ch);
			break;

		case TREASURE_HUNT_CG_REQUEST_REWARD_SETTING:
			RequestRewardListSetting(ch);
			break;

		case TREASURE_HUNT_CG_REQUEST_REWARD_RESET:
			RequestRewardReset(ch);
			break;

		case TREASURE_HUNT_CG_REQUEST_TREASURE_HUNT:
			RequestTreasureHuntClaim(ch);
			break;

		case TREASURE_HUNT_CG_REQUEST_ACCUMULATED_REWARD_INFO:
			SendAccumulatedRewardList(ch);
			break;

		case TREASURE_HUNT_CG_REQUEST_GET_ACCUMULATED_REWARD:
			RequestGetAccumulatedReward(ch);
			break;

		case TREASURE_HUNT_CG_REQUEST_RANKING:
#if defined(__RANKING_SYSTEM__)
			UpdateTreasureHuntRanking(ch);
			CRanking::Open(ch, CRanking::TYPE_RK_SOLO, CRanking::SOLO_RK_CATEGORY_TREASURE_HUNT);
#else
			SendEventUIInfo(ch);
#endif
			break;

		case TREASURE_HUNT_CG_GOBLIN_ARRIVED:
			OnClientGoblinArrived(ch);
			break;

		case TREASURE_HUNT_CG_LEAVE_DUNGEON:
			if (IsDungeonChannel())
			{
				if (ch->GetDesc())
					SendDungeonClearState(ch);
				LeaveDungeon(ch, false);
			}
			else
			{
				TPacketGGTreasureHunt pack;
				memset(&pack, 0, sizeof(pack));
				pack.bHeader = HEADER_GG_TREASURE_HUNT;
				pack.bSubHeader = TREASURE_HUNT_GG_LEAVE_REQUEST;
				pack.dwPID = ch->GetPlayerID();
				SendP2PPacket(pack);
				ClearDungeonQuestFlags(ch);
				SendInfo(ch);
			}
			break;

		default:
			sys_err("CTreasureHuntManager::ProcessPacket unknown subheader %u (%s)", p->bSubHeader, ch->GetName());
			return -1;
	}

	return 0;
}

#endif
