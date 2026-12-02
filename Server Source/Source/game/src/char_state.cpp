#include "stdafx.h"
#if defined(__TREASURE_HUNT__)
#include "treasure_hunt_manager.h"
#include "../../common/treasure_hunt.h"
#endif
#include "config.h"
#include "utils.h"
#include "vector.h"
#include "char.h"
#include "battle.h"
#include "char_manager.h"
#include "packet.h"
#include "motion.h"
#include "party.h"
#include "affect.h"
#include "buffer_manager.h"
#include "questmanager.h"
#include "p2p.h"
#include "item_manager.h"
#include "mob_manager.h"
#include "exchange.h"
#include "sectree_manager.h"
#include "xmas_event.h"
#include "guild_manager.h"
#include "war_map.h"
#include "locale_service.h"
#include "BlueDragon.h"
#if defined(__GUILD_DRAGONLAIR__)
#	include "MeleyLair.h"
#endif
#if defined(__MT_THUNDER_DUNGEON__)
#	include "TempleOchao.h"
#endif
#include "unique_mob.h"

#include "../../common/VnumHelper.h"

BOOL g_test_server;
extern LPCHARACTER FindVictim(LPCHARACTER pkChr, int iMaxDistance);

namespace
{
	class FuncFindChrForFlag
	{
	public:
		FuncFindChrForFlag(LPCHARACTER pkChr) :
			m_pkChr(pkChr), m_pkChrFind(NULL), m_iMinDistance(INT_MAX)
		{
		}

		void operator () (LPENTITY ent)
		{
			if (!ent->IsType(ENTITY_CHARACTER))
				return;

			if (ent->IsObserverMode())
				return;

			LPCHARACTER pkChr = (LPCHARACTER)ent;

			if (!pkChr->IsPC())
				return;

			if (!pkChr->GetGuild())
				return;

			if (pkChr->IsDead())
				return;

			int iDist = DISTANCE_APPROX(pkChr->GetX() - m_pkChr->GetX(), pkChr->GetY() - m_pkChr->GetY());

			if (iDist <= 500 && m_iMinDistance > iDist &&
				!pkChr->IsAffectFlag(AFF_WAR_FLAG1) &&
				!pkChr->IsAffectFlag(AFF_WAR_FLAG2) &&
				!pkChr->IsAffectFlag(AFF_WAR_FLAG3))
			{
				if ((DWORD)m_pkChr->GetPoint(POINT_STAT) == pkChr->GetGuild()->GetID())
				{
					CWarMap* pMap = pkChr->GetWarMap();
					BYTE idx;

					if (!pMap || !pMap->GetTeamIndex(pkChr->GetGuild()->GetID(), idx))
						return;
					if (!pMap->IsFlagOnBase(idx))
					{
						m_pkChrFind = pkChr;
						m_iMinDistance = iDist;
					}
				}
				else
				{
					m_pkChrFind = pkChr;
					m_iMinDistance = iDist;
				}
			}
		}

		LPCHARACTER m_pkChr;
		LPCHARACTER m_pkChrFind;
		int m_iMinDistance;
	};

	class FuncFindChrForFlagBase
	{
	public:
		FuncFindChrForFlagBase(LPCHARACTER pkChr) : m_pkChr(pkChr)
		{
		}

		void operator () (LPENTITY ent)
		{
			if (!ent->IsType(ENTITY_CHARACTER))
				return;

			if (ent->IsObserverMode())
				return;

			LPCHARACTER pkChr = (LPCHARACTER)ent;

			if (!pkChr->IsPC())
				return;

			CGuild* pkGuild = pkChr->GetGuild();

			if (!pkGuild)
				return;

			int iDist = DISTANCE_APPROX(pkChr->GetX() - m_pkChr->GetX(), pkChr->GetY() - m_pkChr->GetY());

			if (iDist <= 500 &&
				(pkChr->IsAffectFlag(AFF_WAR_FLAG1) ||
					pkChr->IsAffectFlag(AFF_WAR_FLAG2) ||
					pkChr->IsAffectFlag(AFF_WAR_FLAG3)))
			{
				CAffect* pkAff = pkChr->FindAffect(AFFECT_WAR_FLAG);

				sys_log(0, "FlagBase %s dist %d aff %p flag gid %d chr gid %u",
					pkChr->GetName(), iDist, pkAff, m_pkChr->GetPoint(POINT_STAT),
					pkChr->GetGuild()->GetID());

				if (pkAff)
				{
					if ((DWORD)m_pkChr->GetPoint(POINT_STAT) == pkGuild->GetID() &&
						m_pkChr->GetPoint(POINT_STAT) != pkAff->lApplyValue)
					{
						CWarMap* pMap = pkChr->GetWarMap();
						BYTE idx;

						if (!pMap || !pMap->GetTeamIndex(pkGuild->GetID(), idx))
							return;

						//if (pMap->IsFlagOnBase(idx))
						{
							BYTE idx_opp = idx == 0 ? 1 : 0;

							SendGuildWarScore(m_pkChr->GetPoint(POINT_STAT), pkAff->lApplyValue, 1);
							//SendGuildWarScore(pkAff->lApplyValue, m_pkChr->GetPoint(POINT_STAT), -1);

							pMap->ResetFlag();
							//pMap->AddFlag(idx_opp);
							//pkChr->RemoveAffect(AFFECT_WAR_FLAG);

							char buf[256];
							snprintf(buf, sizeof(buf), LC_TEXT("%s has captured the flag of %s!"), pMap->GetGuild(idx)->GetName(), pMap->GetGuild(idx_opp)->GetName());
							pMap->Notice(buf);
						}
					}
				}
			}
		}

		LPCHARACTER m_pkChr;
	};

	class FuncFindGuardVictim
	{
	public:
		FuncFindGuardVictim(LPCHARACTER pkChr, int iMaxDistance) :
			m_pkChr(pkChr),
			m_iMinDistance(INT_MAX),
			m_iMaxDistance(iMaxDistance),
			m_lx(pkChr->GetX()),
			m_ly(pkChr->GetY()),
			m_pkChrVictim(NULL)
		{
		};

		void operator () (LPENTITY ent)
		{
			if (!ent->IsType(ENTITY_CHARACTER))
				return;

			LPCHARACTER pkChr = (LPCHARACTER)ent;

			if (pkChr->IsPC())
				return;

			if (pkChr->IsNPC() && !pkChr->IsMonster())
				return;

			if (pkChr->IsDead())
				return;

			if (pkChr->IsAffectFlag(AFF_EUNHYUNG) ||
				pkChr->IsAffectFlag(AFF_INVISIBILITY) ||
				pkChr->IsAffectFlag(AFF_REVIVE_INVISIBLE))
				return;

			if (pkChr->GetRaceNum() == 5001)
				return;

			int iDistance = DISTANCE_APPROX(m_lx - pkChr->GetX(), m_ly - pkChr->GetY());

			if (iDistance < m_iMinDistance && iDistance <= m_iMaxDistance)
			{
				m_pkChrVictim = pkChr;
				m_iMinDistance = iDistance;
			}
		}

		LPCHARACTER GetVictim()
		{
			return (m_pkChrVictim);
		}

	private:
		LPCHARACTER m_pkChr;

		int m_iMinDistance;
		int m_iMaxDistance;
		long m_lx;
		long m_ly;

		LPCHARACTER m_pkChrVictim;
	};

}

bool CHARACTER::IsAggressive() const
{
	return IS_SET(m_pointsInstant.dwAIFlag, AIFLAG_AGGRESSIVE);
}

void CHARACTER::SetAggressive()
{
	SET_BIT(m_pointsInstant.dwAIFlag, AIFLAG_AGGRESSIVE);
}

bool CHARACTER::IsCoward() const
{
	return IS_SET(m_pointsInstant.dwAIFlag, AIFLAG_COWARD);
}

void CHARACTER::SetCoward()
{
	SET_BIT(m_pointsInstant.dwAIFlag, AIFLAG_COWARD);
}

bool CHARACTER::IsBerserker() const
{
	return IS_SET(m_pointsInstant.dwAIFlag, AIFLAG_BERSERK);
}

bool CHARACTER::IsStoneSkinner() const
{
	return IS_SET(m_pointsInstant.dwAIFlag, AIFLAG_STONESKIN);
}

bool CHARACTER::IsGodSpeeder() const
{
	return IS_SET(m_pointsInstant.dwAIFlag, AIFLAG_GODSPEED);
}

bool CHARACTER::IsDeathBlower() const
{
	return IS_SET(m_pointsInstant.dwAIFlag, AIFLAG_DEATHBLOW);
}

bool CHARACTER::IsReviver() const
{
	return IS_SET(m_pointsInstant.dwAIFlag, AIFLAG_REVIVE);
}

bool CHARACTER::IsHealer() const
{
	return IS_SET(m_pointsInstant.dwAIFlag, AIFLAG_HEALER);
}

void CHARACTER::CowardEscape()
{
	int iDist[4] = { 500, 1000, 3000, 5000 };

	for (int iDistIdx = 2; iDistIdx >= 0; --iDistIdx)
		for (int iTryCount = 0; iTryCount < 8; ++iTryCount)
		{
			SetRotation(number(0, 359));

			float fx, fy;
			float fDist = number(iDist[iDistIdx], iDist[iDistIdx + 1]);

			GetDeltaByDegree(GetRotation(), fDist, &fx, &fy);

			bool bIsWayBlocked = false;
			for (int j = 1; j <= 100; ++j)
			{
				if (!SECTREE_MANAGER::instance().IsMovablePosition(GetMapIndex(), GetX() + (int)fx * j / 100, GetY() + (int)fy * j / 100))
				{
					bIsWayBlocked = true;
					break;
				}
			}

			if (bIsWayBlocked)
				continue;

			m_dwStateDuration = PASSES_PER_SEC(1);

			int iDestX = GetX() + (int)fx;
			int iDestY = GetY() + (int)fy;

			if (Goto(iDestX, iDestY))
				SendMovePacket(FUNC_WAIT, 0, 0, 0, 0);

			sys_log(0, "WAEGU move to %d %d (far)", iDestX, iDestY);
			return;
		}
}

void CHARACTER::SetNoAttackShinsu()
{
	SET_BIT(m_pointsInstant.dwAIFlag, AIFLAG_NOATTACKSHINSU);
}
bool CHARACTER::IsNoAttackShinsu() const
{
	return IS_SET(m_pointsInstant.dwAIFlag, AIFLAG_NOATTACKSHINSU);
}

void CHARACTER::SetNoAttackChunjo()
{
	SET_BIT(m_pointsInstant.dwAIFlag, AIFLAG_NOATTACKCHUNJO);
}

bool CHARACTER::IsNoAttackChunjo() const
{
	return IS_SET(m_pointsInstant.dwAIFlag, AIFLAG_NOATTACKCHUNJO);
}

void CHARACTER::SetNoAttackJinno()
{
	SET_BIT(m_pointsInstant.dwAIFlag, AIFLAG_NOATTACKJINNO);
}

bool CHARACTER::IsNoAttackJinno() const
{
	return IS_SET(m_pointsInstant.dwAIFlag, AIFLAG_NOATTACKJINNO);
}

void CHARACTER::SetAttackMob()
{
	SET_BIT(m_pointsInstant.dwAIFlag, AIFLAG_ATTACKMOB);
}

bool CHARACTER::IsAttackMob() const
{
	return IS_SET(m_pointsInstant.dwAIFlag, AIFLAG_ATTACKMOB);
}

// STATE_IDLE_REFACTORING
void CHARACTER::SetNoMove()
{
	SET_BIT(m_pointsInstant.dwAIFlag, AIFLAG_NOMOVE);
}

void CHARACTER::RemoveNoMove()
{
	REMOVE_BIT(m_pointsInstant.dwAIFlag, AIFLAG_NOMOVE);
}

bool CHARACTER::IsNoMove() const
{
	return IS_SET(m_pointsInstant.dwAIFlag, AIFLAG_NOMOVE);
}

void CHARACTER::StateIdle()
{
	if (IsStone())
	{
		__StateIdle_Stone();
		return;
	}
	else if (IsWarp() || IsGoto())
	{
		m_dwStateDuration = 60 * passes_per_sec;
		return;
	}

	if (IsPC())
		return;

	// NPC
	if (!IsMonster())
	{
		__StateIdle_NPC();
		return;
	}

	__StateIdle_Monster();
}

void CHARACTER::__StateIdle_Stone()
{
	m_dwStateDuration = PASSES_PER_SEC(1);

	int iPercent = 0;
	if (GetMaxHP() >= 0)
		iPercent = (GetHP() * 100) / GetMaxHP();

	DWORD dwVnum = number(MIN(GetMobTable().sAttackSpeed, GetMobTable().sMovingSpeed), MAX(GetMobTable().sAttackSpeed, GetMobTable().sMovingSpeed));

	if (iPercent <= 10 && GetMaxSP() < 10)
	{
		SetMaxSP(10);
		SendMovePacket(FUNC_ATTACK, 0, GetX(), GetY(), 0);

		CHARACTER_MANAGER::instance().SelectStone(this);
		CHARACTER_MANAGER::instance().SpawnGroup(dwVnum, GetMapIndex(), GetX() - 500, GetY() - 500, GetX() + 500, GetY() + 500);
		CHARACTER_MANAGER::instance().SpawnGroup(dwVnum, GetMapIndex(), GetX() - 1000, GetY() - 1000, GetX() + 1000, GetY() + 1000);
		CHARACTER_MANAGER::instance().SpawnGroup(dwVnum, GetMapIndex(), GetX() - 1500, GetY() - 1500, GetX() + 1500, GetY() + 1500);
		CHARACTER_MANAGER::instance().SelectStone(NULL);
	}
	else if (iPercent <= 20 && GetMaxSP() < 9)
	{
		SetMaxSP(9);
		SendMovePacket(FUNC_ATTACK, 0, GetX(), GetY(), 0);

		CHARACTER_MANAGER::instance().SelectStone(this);
		CHARACTER_MANAGER::instance().SpawnGroup(dwVnum, GetMapIndex(), GetX() - 500, GetY() - 500, GetX() + 500, GetY() + 500);
		CHARACTER_MANAGER::instance().SpawnGroup(dwVnum, GetMapIndex(), GetX() - 1000, GetY() - 1000, GetX() + 1000, GetY() + 1000);
		CHARACTER_MANAGER::instance().SpawnGroup(dwVnum, GetMapIndex(), GetX() - 1500, GetY() - 1500, GetX() + 1500, GetY() + 1500);
		CHARACTER_MANAGER::instance().SelectStone(NULL);
	}
	else if (iPercent <= 30 && GetMaxSP() < 8)
	{
		SetMaxSP(8);
		SendMovePacket(FUNC_ATTACK, 0, GetX(), GetY(), 0);

		CHARACTER_MANAGER::instance().SelectStone(this);
		CHARACTER_MANAGER::instance().SpawnGroup(dwVnum, GetMapIndex(), GetX() - 500, GetY() - 500, GetX() + 500, GetY() + 500);
		CHARACTER_MANAGER::instance().SpawnGroup(dwVnum, GetMapIndex(), GetX() - 1000, GetY() - 1000, GetX() + 1000, GetY() + 1000);
		CHARACTER_MANAGER::instance().SpawnGroup(dwVnum, GetMapIndex(), GetX() - 1000, GetY() - 1000, GetX() + 1000, GetY() + 1000);
		CHARACTER_MANAGER::instance().SelectStone(NULL);
	}
	else if (iPercent <= 40 && GetMaxSP() < 7)
	{
		SetMaxSP(7);
		SendMovePacket(FUNC_ATTACK, 0, GetX(), GetY(), 0);

		CHARACTER_MANAGER::instance().SelectStone(this);
		CHARACTER_MANAGER::instance().SpawnGroup(dwVnum, GetMapIndex(), GetX() - 1000, GetY() - 1000, GetX() + 1000, GetY() + 1000);
		CHARACTER_MANAGER::instance().SpawnGroup(dwVnum, GetMapIndex(), GetX() - 1000, GetY() - 1000, GetX() + 1000, GetY() + 1000);
		CHARACTER_MANAGER::instance().SpawnGroup(dwVnum, GetMapIndex(), GetX() - 1000, GetY() - 1000, GetX() + 1000, GetY() + 1000);
		CHARACTER_MANAGER::instance().SelectStone(NULL);
	}
	else if (iPercent <= 50 && GetMaxSP() < 6)
	{
		SetMaxSP(6);
		SendMovePacket(FUNC_ATTACK, 0, GetX(), GetY(), 0);

		CHARACTER_MANAGER::instance().SelectStone(this);
		CHARACTER_MANAGER::instance().SpawnGroup(dwVnum, GetMapIndex(), GetX() - 1000, GetY() - 1000, GetX() + 1000, GetY() + 1000);
		CHARACTER_MANAGER::instance().SpawnGroup(dwVnum, GetMapIndex(), GetX() - 1000, GetY() - 1000, GetX() + 1000, GetY() + 1000);
		CHARACTER_MANAGER::instance().SelectStone(NULL);
	}
	else if (iPercent <= 60 && GetMaxSP() < 5)
	{
		SetMaxSP(5);
		SendMovePacket(FUNC_ATTACK, 0, GetX(), GetY(), 0);

		CHARACTER_MANAGER::instance().SelectStone(this);
		CHARACTER_MANAGER::instance().SpawnGroup(dwVnum, GetMapIndex(), GetX() - 1000, GetY() - 1000, GetX() + 1000, GetY() + 1000);
		CHARACTER_MANAGER::instance().SpawnGroup(dwVnum, GetMapIndex(), GetX() - 500, GetY() - 500, GetX() + 500, GetY() + 500);
		CHARACTER_MANAGER::instance().SelectStone(NULL);
	}
	else if (iPercent <= 70 && GetMaxSP() < 4)
	{
		SetMaxSP(4);
		SendMovePacket(FUNC_ATTACK, 0, GetX(), GetY(), 0);

		CHARACTER_MANAGER::instance().SelectStone(this);
		CHARACTER_MANAGER::instance().SpawnGroup(dwVnum, GetMapIndex(), GetX() - 500, GetY() - 500, GetX() + 500, GetY() + 500);
		CHARACTER_MANAGER::instance().SpawnGroup(dwVnum, GetMapIndex(), GetX() - 1000, GetY() - 1000, GetX() + 1000, GetY() + 1000);
		CHARACTER_MANAGER::instance().SelectStone(NULL);
	}
	else if (iPercent <= 80 && GetMaxSP() < 3)
	{
		SetMaxSP(3);
		SendMovePacket(FUNC_ATTACK, 0, GetX(), GetY(), 0);

		CHARACTER_MANAGER::instance().SelectStone(this);
		CHARACTER_MANAGER::instance().SpawnGroup(dwVnum, GetMapIndex(), GetX() - 1000, GetY() - 1000, GetX() + 1000, GetY() + 1000);
		CHARACTER_MANAGER::instance().SpawnGroup(dwVnum, GetMapIndex(), GetX() - 1000, GetY() - 1000, GetX() + 1000, GetY() + 1000);
		CHARACTER_MANAGER::instance().SelectStone(NULL);
	}
	else if (iPercent <= 90 && GetMaxSP() < 2)
	{
		SetMaxSP(2);
		SendMovePacket(FUNC_ATTACK, 0, GetX(), GetY(), 0);

		CHARACTER_MANAGER::instance().SelectStone(this);
		CHARACTER_MANAGER::instance().SpawnGroup(dwVnum, GetMapIndex(), GetX() - 500, GetY() - 500, GetX() + 500, GetY() + 500);
		CHARACTER_MANAGER::instance().SelectStone(NULL);
	}
	else if (iPercent <= 99 && GetMaxSP() < 1)
	{
		SetMaxSP(1);
		SendMovePacket(FUNC_ATTACK, 0, GetX(), GetY(), 0);

		CHARACTER_MANAGER::instance().SelectStone(this);
		CHARACTER_MANAGER::instance().SpawnGroup(dwVnum, GetMapIndex(), GetX() - 1000, GetY() - 1000, GetX() + 1000, GetY() + 1000);
		CHARACTER_MANAGER::instance().SelectStone(NULL);
	}
	else
		return;

	UpdatePacket();
	return;
}

void CHARACTER::__StateIdle_NPC()
{
	MonsterChat(MONSTER_CHAT_WAIT);
	m_dwStateDuration = PASSES_PER_SEC(5);

	// Idle processing of the pet system is handled by CPetActor::Update, not the state machine shared by almost all types of characters.
	if (IsPet() || IsPetPay()
#if defined(__GROWTH_PET_SYSTEM__)
		|| IsGrowthPet()
#endif
		)
	{
		return;
	}

	else if (IsGuardNPC())
	{
		if (!quest::CQuestManager::instance().GetEventFlag("noguard"))
		{
			FuncFindGuardVictim f(this, 50000);

			if (GetSectree())
				GetSectree()->ForEachAround(f);

			LPCHARACTER victim = f.GetVictim();

			if (victim)
			{
				m_dwStateDuration = passes_per_sec / 2;

				if (CanBeginFight())
					BeginFight(victim);
			}
		}
	}
	else
	{
		if (GetRaceNum() == xmas::MOB_SANTA_VNUM)
		{
			if (get_dword_time() > m_dwPlayStartTime)
			{
				int next_warp_time = 2 * 1000; // 2

				m_dwPlayStartTime = get_dword_time() + next_warp_time;

				/*
				const int WARP_MAP_INDEX_NUM = 4;
				static const long c_lWarpMapIndexs[WARP_MAP_INDEX_NUM] = { 61, 62, 63, 64 };
				*/
				const int WARP_MAP_INDEX_NUM = 7;
				static const long c_lWarpMapIndexs[WARP_MAP_INDEX_NUM] = { 61, 62, 63, 64, 3, 23, 43 };
				long lNextMapIndex;
				lNextMapIndex = c_lWarpMapIndexs[number(1, WARP_MAP_INDEX_NUM) - 1];

				if (map_allow_find(lNextMapIndex))
				{
					M2_DESTROY_CHARACTER(this);
					int iNextSpawnDelay = 0;
					if (LC_IsYMIR())
						iNextSpawnDelay = 20 * 60;
					else
						iNextSpawnDelay = 50 * 60;

					xmas::SpawnSanta(lNextMapIndex, iNextSpawnDelay);
				}
				else
				{
					TPacketGGXmasWarpSanta p;
					p.bHeader = HEADER_GG_XMAS_WARP_SANTA;
					p.bChannel = g_bChannel;
					p.lMapIndex = lNextMapIndex;
					P2P_MANAGER::instance().Send(&p, sizeof(TPacketGGXmasWarpSanta));
				}
				return;
			}
		}

		if (!IS_SET(m_pointsInstant.dwAIFlag, AIFLAG_NOMOVE))
		{
			LPCHARACTER pkChrProtege = GetProtege();

			if (pkChrProtege)
			{
				if (DISTANCE_APPROX(GetX() - pkChrProtege->GetX(), GetY() - pkChrProtege->GetY()) > 500)
				{
					if (Follow(pkChrProtege, number(100, 300)))
						return;
				}
			}

			if (!number(0, 6))
			{
				SetRotation(number(0, 359));

				float fx, fy;
				float fDist = number(200, 400);

				GetDeltaByDegree(GetRotation(), fDist, &fx, &fy);

				if (!(SECTREE_MANAGER::instance().IsMovablePosition(GetMapIndex(), GetX() + (int)fx, GetY() + (int)fy)
					&& SECTREE_MANAGER::instance().IsMovablePosition(GetMapIndex(), GetX() + (int)fx / 2, GetY() + (int)fy / 2)))
					return;

				SetNowWalking(true);

				if (Goto(GetX() + (int)fx, GetY() + (int)fy))
					SendMovePacket(FUNC_WAIT, 0, 0, 0, 0);

				return;
			}
		}
	}
}

void CHARACTER::__StateIdle_Monster()
{
	if (IsStun())
		return;

	if (!CanMove())
		return;

	if (IsCoward())
	{
		if (!IsDead())
			CowardEscape();

		return;
	}

	if (IsBerserker())
		if (IsBerserk())
			SetBerserk(false);

	if (IsGodSpeeder())
		if (IsGodSpeed())
			SetGodSpeed(false);

	LPCHARACTER victim = GetVictim();

	if (!victim || victim->IsDead())
	{
		SetVictim(NULL);
		victim = NULL;
		m_dwStateDuration = PASSES_PER_SEC(1);
	}

	if (!victim || victim->IsBuilding())
	{
		if (m_pkChrStone)
		{
			victim = m_pkChrStone->GetNearestVictim(m_pkChrStone);
		}
		else if (!no_wander && IsAggressive())
		{
			if (GetMapIndex() == 61 && quest::CQuestManager::instance().GetEventFlag("xmas_tree"));
			else
			{
				victim = FindVictim(this, m_pkMobData->m_table.wAggressiveSight);
#if defined(__GUILD_DRAGONLAIR__)
				if ((!victim) && (GetRaceNum() == (WORD)(MeleyLair::BOSS_VNUM)))
					victim = FindVictim(this, 40000);
#endif
			}
		}
	}

	if (victim && !victim->IsDead())
	{
		if (CanBeginFight())
			BeginFight(victim);

		return;
	}

	if (IsAggressive() && !victim)
		m_dwStateDuration = PASSES_PER_SEC(number(1, 3));
	else
		m_dwStateDuration = PASSES_PER_SEC(number(3, 5));

	LPCHARACTER pkChrProtege = GetProtege();

	if (pkChrProtege)
	{
		if (DISTANCE_APPROX(GetX() - pkChrProtege->GetX(), GetY() - pkChrProtege->GetY()) > 1000)
		{
			if (Follow(pkChrProtege, number(150, 400)))
			{
				MonsterLog("[IDLE] ¸®´õ·ÎºÎÅÍ ³Ê¹« ¸Ö¸® ¶³¾îÁ³´Ù! º¹±ÍÇÑ´Ù.");
				return;
			}
		}
	}

	if (!no_wander && !IS_SET(m_pointsInstant.dwAIFlag, AIFLAG_NOMOVE))
	{
		if (!number(0, 6))
		{
			SetRotation(number(0, 359));

			float fx, fy;
			float fDist = number(300, 700);

			GetDeltaByDegree(GetRotation(), fDist, &fx, &fy);

			if (!(SECTREE_MANAGER::instance().IsMovablePosition(GetMapIndex(), GetX() + (int)fx, GetY() + (int)fy)
				&& SECTREE_MANAGER::instance().IsMovablePosition(GetMapIndex(), GetX() + (int)fx / 2, GetY() + (int)fy / 2)))
				return;

			// NOTE: When a monster wanders around in IDLE state, it currently runs unconditionally. (Never walk)
			// The graphics team wants to see the monsters walking, so they temporarily walk or run with a certain probability.
			{
				// Aggressive monsters will always run.
				if (IsAggressive())
					SetNowWalking(false);
				else
				{
					// Given the probability, monsters will walk or run depending on their fight state.
					if ((number(0, 100) < 60) || CanFight())
						SetNowWalking(false);
					else
						SetNowWalking(true);
				}
			}

			if (Goto(GetX() + (int)fx, GetY() + (int)fy))
				SendMovePacket(FUNC_WAIT, 0, 0, 0, 0);

			return;
		}
	}

	MonsterChat(MONSTER_CHAT_WAIT);
}
// END_OF_STATE_IDLE_REFACTORING

bool __CHARACTER_GotoNearTarget(LPCHARACTER self, LPCHARACTER victim)
{
	if (IS_SET(self->GetAIFlag(), AIFLAG_NOMOVE))
		return false;

	switch (self->GetMobBattleType())
	{
	case BATTLE_TYPE_RANGE:
	case BATTLE_TYPE_MAGIC:
		if (self->Follow(victim, self->GetMobAttackRange() * 8 / 10))
			return true;
		break;

	default:
		if (self->Follow(victim, self->GetMobAttackRange() * 9 / 10))
			return true;
	}

	return false;
}

void CHARACTER::StateMove()
{
	const DWORD dwElapsedTime = get_dword_time() - m_dwMoveStartTime;
	int x;
	int y;
	bool bMovementFinished = false; // Indicates if character moved and has reached destination

	if (!dwElapsedTime || !m_dwMoveDuration)
	{
		x = GetX();
		y = GetY();
	}
	else
	{
		float fRate = (float)dwElapsedTime / (float)m_dwMoveDuration;

		if (fRate >= 1.0f)
		{
			bMovementFinished = true;
			fRate = 1.0f;
		}

		x = (int)((float)(m_posDest.x - m_posStart.x) * fRate + m_posStart.x);
		y = (int)((float)(m_posDest.y - m_posStart.y) * fRate + m_posStart.y);
	}

	Move(x, y);

	if (IsPC() && (thecore_pulse() & 15) == 0)
	{
		UpdateSectree();

		if (GetExchange())
		{
			LPCHARACTER victim = GetExchange()->GetCompany()->GetOwner();
			int iDist = DISTANCE_APPROX(GetX() - victim->GetX(), GetY() - victim->GetY());

			if (iDist >= EXCHANGE_MAX_DISTANCE)
			{
				GetExchange()->Cancel();
			}
		}
	}

	if (IsPC())
	{
		if (IsWalking() && GetStamina() < GetMaxStamina())
		{
			if (get_dword_time() - GetWalkStartTime() > 5000)
				PointChange(POINT_STAMINA, GetMaxStamina() / 1);
		}

		if (!IsWalking() && !IsRiding())
			if ((get_dword_time() - GetLastAttackTime()) < 20000)
			{
				StartAffectEvent();

				PointChange(POINT_STAMINA, -STAMINA_PER_STEP);

				StartStaminaConsume();

				if (GetStamina() <= 0)
				{
					SetStamina(0);
					SetNowWalking(true);
					StopStaminaConsume();
				}
			}
			else if (IsStaminaConsume())
			{
				StopStaminaConsume();
			}
	}
	else
	{
		// XXX AGGRO
		if (IsMonster() && GetVictim())
		{
			LPCHARACTER victim = GetVictim();
			if (victim && !victim->IsInSafezone())
				UpdateAggrPoint(victim, EDamageType::DAMAGE_TYPE_NORMAL, -(victim->GetLevel() / 3 + 1));

			if (g_test_server)
			{
				SetNowWalking(false);
			}
		}

		if (IsMonster() && GetMobRank() >= MOB_RANK_BOSS && GetVictim())
		{
			LPCHARACTER victim = GetVictim();

			if ((GetRaceNum() == 2191 || GetRaceNum() == 2192) && number(1, 20) == 1 && get_dword_time() - m_pkMobInst->m_dwLastWarpTime > 1000)
			{
				float fx, fy;
				GetDeltaByDegree(victim->GetRotation(), 400, &fx, &fy);
				long new_x = victim->GetX() + (long)fx;
				long new_y = victim->GetY() + (long)fy;
				SetRotation(GetDegreeFromPositionXY(new_x, new_y, victim->GetX(), victim->GetY()));
				Show(victim->GetMapIndex(), new_x, new_y, 0, true);
				GotoState(m_stateBattle);
				m_dwStateDuration = 1;
				ResetMobSkillCooltime();
				m_pkMobInst->m_dwLastWarpTime = get_dword_time();
				return;
			}

			if (number(0, 3) == 0 && (victim && !victim->IsInSafezone()))
			{
				if (__CHARACTER_GotoNearTarget(this, victim))
					return;
			}
		}
	}

	if (bMovementFinished)
	{
#if defined(__TREASURE_HUNT__)
		if (!IsPC() && GetRaceNum() == TREASURE_HUNT_MOB_GOBLIN)
			CTreasureHuntManager::instance().OnGoblinMoveEnd(this);
#endif
		if (IsPC())
		{
			sys_log(1, "%s %d %d", GetName(), x, y);
			GotoState(m_stateIdle);
			StopStaminaConsume();
		}
		else
		{
			if (GetVictim() && !IsCoward())
			{
				if (!IsState(m_stateBattle))
					MonsterLog("[BATTLE] %s", GetVictim()->GetName());

				GotoState(m_stateBattle);
				m_dwStateDuration = 1;
			}
			else
			{
				if (!IsState(m_stateIdle))
					MonsterLog("[IDLE]");

				GotoState(m_stateIdle);

				//LPCHARACTER rider = GetRider();

				m_dwStateDuration = PASSES_PER_SEC(number(1, 3));
			}
		}
	}
}

void CHARACTER::StateBattle()
{
	if (IsStone())
	{
		sys_err("Stone must not use battle state (name %s)", GetName());
		return;
	}

	if (IsPC())
		return;

	if (!CanMove())
		return;

	if (IsStun())
		return;

	LPCHARACTER victim = GetVictim();

	if (IsCoward())
	{
		if (IsDead())
			return;

		SetVictim(NULL);

		if (number(1, 50) != 1)
		{
			GotoState(m_stateIdle);
			m_dwStateDuration = 1;
		}
		else
			CowardEscape();

		return;
	}

	if (!victim || (victim->IsStun() && IsGuardNPC()) || victim->IsDead())
	{
		if (victim && victim->IsDead() &&
			!no_wander && IsAggressive() && (!GetParty() || GetParty()->GetLeader() == this))
		{
			LPCHARACTER new_victim = FindVictim(this, m_pkMobData->m_table.wAggressiveSight);

#if defined(__GUILD_DRAGONLAIR__)
			if ((!new_victim) && (GetRaceNum() == (WORD)(MeleyLair::BOSS_VNUM)))
				new_victim = FindVictim(this, 40000);
#endif

			SetVictim(new_victim);
			m_dwStateDuration = PASSES_PER_SEC(1);

			if (!new_victim)
			{
				switch (GetMobBattleType())
				{
				case BATTLE_TYPE_MELEE:
				case BATTLE_TYPE_SUPER_POWER:
				case BATTLE_TYPE_SUPER_TANKER:
				case BATTLE_TYPE_POWER:
				case BATTLE_TYPE_TANKER:
				{
					float fx, fy;
					float fDist = number(400, 1500);

					GetDeltaByDegree(number(0, 359), fDist, &fx, &fy);

					if (SECTREE_MANAGER::instance().IsMovablePosition(victim->GetMapIndex(),
						victim->GetX() + (int)fx,
						victim->GetY() + (int)fy) &&
						SECTREE_MANAGER::instance().IsMovablePosition(victim->GetMapIndex(),
							victim->GetX() + (int)fx / 2,
							victim->GetY() + (int)fy / 2))
					{
						float dx = victim->GetX() + fx;
						float dy = victim->GetY() + fy;

						SetRotation(GetDegreeFromPosition(dx, dy));

						if (Goto((long)dx, (long)dy))
						{
							sys_log(0, "KILL_AND_GO: %s distance %.1f", GetName(), fDist);
							SendMovePacket(FUNC_WAIT, 0, 0, 0, 0);
						}
					}
				}
				}
			}
			return;
		}

		SetVictim(NULL);

		if (IsGuardNPC())
			Return();

		m_dwStateDuration = PASSES_PER_SEC(1);
		return;
	}

	if (CanSummonMonster() && !IsDead() && !IsStun())
	{
		if (!GetParty())
		{
			CPartyManager::instance().CreateParty(this);
		}

		LPPARTY pParty = GetParty();
		bool bPct = !number(0, 3);

		if (bPct)
		{
			if (pParty->CountMemberByVnum(GetSummonVnum()) < SUMMON_MONSTER_COUNT)
			{
				MonsterLog("ºÎÇÏ ¸ó½ºÅÍ ¼ÒÈ¯!");

				int sx = GetX() - 300;
				int sy = GetY() - 300;
				int ex = GetX() + 300;
				int ey = GetY() + 300;

				LPCHARACTER tch = CHARACTER_MANAGER::instance().SpawnMobRange(GetSummonVnum(), GetMapIndex(), sx, sy, ex, ey, true, true);

				if (tch)
				{
					pParty->Join(tch->GetVID());
					pParty->Link(tch);
				}
			}
			else
				MarkSummonedMonster();
		}

#if defined(__DAWNMIST_DUNGEON__)
		if (GetRaceNum() == THUNDER_BOSS)
		{
			if (pParty->CountMemberByVnum(THUNDER_HEALER) < SUMMON_HEALER_COUNT)
			{
				int iPercent = GetMaxHP() >= 0 ? (GetHP() * 100) / GetMaxHP() : 0;

				BYTE bRespawnCount = SUMMON_HEALER_COUNT - pParty->CountMemberByVnum(THUNDER_HEALER);
				if (bRespawnCount > 0 && bRespawnCount <= SUMMON_HEALER_COUNT)
				{
					bool bSpawn = false;

					for (const SErebusHealers& it : vErebusHealers)
					{
						if (iPercent < it.iHealthPCT && GetMaxStamina() == it.iStaminaPCT)
						{
							SetMaxStamina(GetMaxStamina() - 1);
							bSpawn = true;
							break;
						}
					}

					if (bSpawn && (iPercent > 0 && iPercent < vErebusHealers.at(0).iHealthPCT))
					{
						for (BYTE bPos = 0; bPos < bRespawnCount; ++bPos)
						{
							LPCHARACTER pkHealer = CHARACTER_MANAGER::instance().SpawnMobRange(THUNDER_HEALER, GetMapIndex(),
								dwHealerPos[bPos][0], dwHealerPos[bPos][1],
								dwHealerPos[bPos][0], dwHealerPos[bPos][1],
								true, true
							);
					
							if (pkHealer)
							{
								pParty->Join(pkHealer->GetVID());
								pParty->Link(pkHealer);
							}
						}
					}

					m_iLastHealerSummonDelay = bSpawn ? thecore_pulse() + PASSES_PER_SEC(3) : 0;
				}
			}
		}
#endif
	}

	LPCHARACTER pkChrProtege = GetProtege();

	float fDist = DISTANCE_APPROX(GetX() - victim->GetX(), GetY() - victim->GetY());

	if (fDist >= 4000.0f) // 40
	{
#if defined(__GUILD_DRAGONLAIR__)
		bool bPass = true;
		if (GetRaceNum() == (WORD)(MeleyLair::BOSS_VNUM) && (fDist < 16000))
			bPass = false;

		if (bPass)
		{
			MonsterLog("Giving up because the target is too far");
			SetVictim(NULL);

			if (pkChrProtege)
				if (DISTANCE_APPROX(GetX() - pkChrProtege->GetX(), GetY() - pkChrProtege->GetY()) > 1000)
					Follow(pkChrProtege, number(150, 400));

			return;
		}
#else
		MonsterLog("Giving up because the target is too far");
		SetVictim(NULL);

		if (pkChrProtege && !pkChrProtege->IsInSafezone())
			if (DISTANCE_APPROX(GetX() - pkChrProtege->GetX(), GetY() - pkChrProtege->GetY()) > 1000)
				Follow(pkChrProtege, (float)number(150, 400));

		return;
#endif
	}

	if (fDist >= (GetMobAttackRange() * 1.15) && !victim->IsInSafezone())
	{
		__CHARACTER_GotoNearTarget(this, victim);
		return;
	}

	if (m_pkParty)
		m_pkParty->SendMessage(this, PM_ATTACKED_BY, 0, 0);

	if (2493 == m_pkMobData->m_table.dwVnum)
	{
		m_dwStateDuration = BlueDragon_StateBattle(this);
		return;
	}

	DWORD dwCurTime = get_dword_time();
	DWORD dwDuration = CalculateDuration(GetLimitPoint(POINT_ATT_SPEED), 2000);

	if ((dwCurTime - m_dwLastAttackTime) < dwDuration) // 2
	{
		m_dwStateDuration = MAX(1, (passes_per_sec * (dwDuration - (dwCurTime - m_dwLastAttackTime)) / 1000));
		return;
	}

	if (IsBerserker())
		if (GetHPPct() < m_pkMobData->m_table.bBerserkPoint)
			if (IsBerserk() != true)
				SetBerserk(true);

	if (IsGodSpeeder())
		if (GetHPPct() < m_pkMobData->m_table.bGodSpeedPoint)
			if (IsGodSpeed() != true)
				SetGodSpeed(true);

	if (HasMobSkill())
	{
		if (!victim || (victim && !victim->IsInSafezone()) || (pkChrProtege && !pkChrProtege->IsInSafezone()))
		{
			for (unsigned int iSkillIdx = 0; iSkillIdx < MOB_SKILL_MAX_NUM; ++iSkillIdx)
			{
				if (CanUseMobSkill(iSkillIdx))
				{
					SetRotationToXY(victim->GetX(), victim->GetY());

#if defined(__GUILD_DRAGONLAIR__)
					if ((GetRaceNum() == (WORD)(MeleyLair::BOSS_VNUM)) && (MeleyLair::CMgr::instance().IsMeleyMap(victim->GetMapIndex())))
					{
						PIXEL_POSITION pos = MeleyLair::CMgr::instance().GetXYZ();
						if (pos.x)
							SetRotationToXY(pos.x, pos.y);
					}
#endif

					if (UseMobSkill(iSkillIdx))
					{
						SendMovePacket(FUNC_MOB_SKILL, iSkillIdx, GetX(), GetY(), 0, dwCurTime);

						float fDuration = CMotionManager::instance().GetMotionDuration(GetRaceNum(), MAKE_MOTION_KEY(MOTION_MODE_GENERAL, MOTION_SPECIAL_1 + iSkillIdx));
						m_dwStateDuration = (DWORD)(fDuration == 0.0f ? PASSES_PER_SEC(2) : PASSES_PER_SEC(fDuration));

						if (test_server)
							sys_log(0, "USE_MOB_SKILL: %s idx %u motion %u duration %.0f", GetName(), iSkillIdx, MOTION_SPECIAL_1 + iSkillIdx, fDuration);

						return;
					}
				}
			}
		}
	}

	if (!victim->IsInSafezone() && !Attack(victim))
		m_dwStateDuration = passes_per_sec / 2;
	else
	{
		if (!victim->IsInSafezone())
		{
			SetRotationToXY(victim->GetX(), victim->GetY());

			SendMovePacket(FUNC_ATTACK, 0, GetX(), GetY(), 0, dwCurTime);

			float fDuration = CMotionManager::instance().GetMotionDuration(GetRaceNum(), MAKE_MOTION_KEY(MOTION_MODE_GENERAL, MOTION_NORMAL_ATTACK));
			m_dwStateDuration = (DWORD)(fDuration == 0.0f ? PASSES_PER_SEC(2) : PASSES_PER_SEC(fDuration));
		}
	}
}

void CHARACTER::StateFlag()
{
	m_dwStateDuration = (DWORD)PASSES_PER_SEC(0.5);

	CWarMap* pMap = GetWarMap();

	if (!pMap)
		return;

	FuncFindChrForFlag f(this);
	GetSectree()->ForEachAround(f);

	if (!f.m_pkChrFind)
		return;

	if (NULL == f.m_pkChrFind->GetGuild())
		return;

	char buf[256];
	BYTE idx;

	if (!pMap->GetTeamIndex(GetPoint(POINT_STAT), idx))
		return;

	f.m_pkChrFind->AddAffect(AFFECT_WAR_FLAG, POINT_NONE, GetPoint(POINT_STAT), idx == 0 ? AFF_WAR_FLAG1 : AFF_WAR_FLAG2, INFINITE_AFFECT_DURATION, 0, false);
	f.m_pkChrFind->AddAffect(AFFECT_WAR_FLAG, POINT_MOV_SPEED, 50 - f.m_pkChrFind->GetPoint(POINT_MOV_SPEED), 0, INFINITE_AFFECT_DURATION, 0, false);

	pMap->RemoveFlag(idx);

	snprintf(buf, sizeof(buf), LC_TEXT("The guild %s's flag has been stolen by player %s."), pMap->GetGuild(idx)->GetName(), f.m_pkChrFind->GetName());
	pMap->Notice(buf);
}

void CHARACTER::StateFlagBase()
{
	m_dwStateDuration = (DWORD)PASSES_PER_SEC(0.5);

	FuncFindChrForFlagBase f(this);
	GetSectree()->ForEachAround(f);
}

void CHARACTER::StateHorse()
{
	float START_FOLLOW_DISTANCE = 400.0f;
	float START_RUN_DISTANCE = 700.0f;
	int MIN_APPROACH = 150;
	int MAX_APPROACH = 300;

	DWORD STATE_DURATION = (DWORD)PASSES_PER_SEC(0.5);

	bool bDoMoveAlone = true;
	bool bRun = true;

	if (IsDead())
		return;

	if (!IsHorse())
		return;

	m_dwStateDuration = STATE_DURATION;

	LPCHARACTER victim = GetRider();

	if (!victim)
	{
		M2_DESTROY_CHARACTER(this);
		return;
	}

	m_pkMobInst->m_posLastAttacked = GetXYZ();

	float fDist = DISTANCE_APPROX(GetX() - victim->GetX(), GetY() - victim->GetY());

	if (fDist >= START_FOLLOW_DISTANCE)
	{
		if (fDist > START_RUN_DISTANCE)
			SetNowWalking(!bRun);

		Follow(victim, number(MIN_APPROACH, MAX_APPROACH));

		m_dwStateDuration = STATE_DURATION;
	}
	else if (bDoMoveAlone && (get_dword_time() > m_dwLastAttackTime))
	{
		// wondering
		m_dwLastAttackTime = get_dword_time() + number(5000, 12000);

		SetRotation(number(0, 359));

		float fx, fy;
		float fDist = number(200, 400);

		GetDeltaByDegree(GetRotation(), fDist, &fx, &fy);

		if (!(SECTREE_MANAGER::instance().IsMovablePosition(GetMapIndex(), GetX() + (int)fx, GetY() + (int)fy)
			&& SECTREE_MANAGER::instance().IsMovablePosition(GetMapIndex(), GetX() + (int)fx / 2, GetY() + (int)fy / 2)))
			return;

		SetNowWalking(true);

		if (Goto(GetX() + (int)fx, GetY() + (int)fy))
			SendMovePacket(FUNC_WAIT, 0, 0, 0, 0);
	}
}
