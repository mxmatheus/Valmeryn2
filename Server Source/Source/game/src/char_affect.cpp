#include "stdafx.h"

#include "config.h"
#include "char.h"
#include "char_manager.h"
#include "affect.h"
#include "packet.h"
#include "buffer_manager.h"
#include "desc_client.h"
#include "battle.h"
#include "guild.h"
#include "utils.h"
#include "locale_service.h"
#include "lua_incl.h"
#include "arena.h"
#include "horsename_manager.h"
#include "item.h"
#include "DragonSoul.h"
#if defined(__MESSENGER_RENEWAL__)
#	include "messenger_manager.h"
#endif

#define IS_NO_SAVE_AFFECT(type) ((type) == AFFECT_WAR_FLAG || (type) == AFFECT_REVIVE_INVISIBLE || ((type) >= AFFECT_PREMIUM_START && (type) <= AFFECT_PREMIUM_END) || (type) == AFFECT_MOUNT_BONUS)
#define IS_NO_CLEAR_ON_DEATH_AFFECT(type) ((type) == AFFECT_BLOCK_CHAT || ((type) >= 500 && (type) < 600))

void SendAffectRemovePacket(LPDESC d, DWORD pid, DWORD type, WORD point)
{
	TPacketGCAffectRemove ptoc;
	ptoc.bHeader = HEADER_GC_AFFECT_REMOVE;
	ptoc.dwType = type;
	ptoc.wApplyOn = point;
	d->Packet(&ptoc, sizeof(TPacketGCAffectRemove));

	TPacketGDRemoveAffect ptod;
	ptod.dwPID = pid;
	ptod.dwType = type;
	ptod.wApplyOn = point;
	db_clientdesc->DBPacket(HEADER_GD_REMOVE_AFFECT, 0, &ptod, sizeof(ptod));
}

void SendAffectAddPacket(LPDESC d, CAffect* pkAff)
{
	TPacketGCAffectAdd ptoc;
	ptoc.bHeader = HEADER_GC_AFFECT_ADD;
	ptoc.elem.dwType = pkAff->dwType;
	ptoc.elem.wApplyOn = pkAff->wApplyOn;
	ptoc.elem.lApplyValue = pkAff->lApplyValue;
	ptoc.elem.dwFlag = pkAff->dwFlag;
	ptoc.elem.lDuration = pkAff->lDuration;
	ptoc.elem.lSPCost = pkAff->lSPCost;
	d->Packet(&ptoc, sizeof(TPacketGCAffectAdd));
}

////////////////////////////////////////////////////////////////////
// Affect
CAffect* CHARACTER::FindAffect(DWORD dwType, WORD wApply) const
{
	itertype(m_list_pkAffect) it = m_list_pkAffect.begin();

	while (it != m_list_pkAffect.end())
	{
		CAffect* pkAffect = *it++;

		if (pkAffect->dwType == dwType && (wApply == APPLY_NONE || wApply == pkAffect->wApplyOn))
			return pkAffect;
	}

	return NULL;
}

EVENTFUNC(affect_event)
{
	char_event_info* info = dynamic_cast<char_event_info*>(event->info);

	if (info == NULL)
	{
		sys_err("affect_event> <Factor> Null pointer");
		return 0;
	}

	LPCHARACTER ch = info->ch;

	if (ch == NULL) // <Factor>
		return 0;

	if (!ch->UpdateAffect())
		return 0;
	else
		return passes_per_sec; // 1
}

bool CHARACTER::UpdateAffect()
{
	// Remove SKILL_GWIGEOM & SKILL_GEOMKYUNG if not using weapon
	{
		if (!GetWear(WEAR_WEAPON))
		{
			if (IsAffectFlag(AFF_GWIGUM))
				RemoveAffect(SKILL_GWIGEOM);

			if (IsAffectFlag(AFF_GEOMGYEONG))
				RemoveAffect(SKILL_GEOMKYUNG);
		}
	}

	if (GetPoint(POINT_HP_RECOVERY) > 0)
	{
		if (GetMaxHP() <= GetHP())
		{
			PointChange(POINT_HP_RECOVERY, -GetPoint(POINT_HP_RECOVERY));
		}
		else
		{
			int iVal = MIN(GetPoint(POINT_HP_RECOVERY), GetMaxHP() * 9 / 100);

			PointChange(POINT_HP, iVal);
			PointChange(POINT_HP_RECOVERY, -iVal);
		}
	}

	if (GetPoint(POINT_SP_RECOVERY) > 0)
	{
		if (GetMaxSP() <= GetSP())
		{
			PointChange(POINT_SP_RECOVERY, -GetPoint(POINT_SP_RECOVERY));
		}
		else
		{
			int iVal = MIN(GetPoint(POINT_SP_RECOVERY), GetMaxSP() * 7 / 100);

			PointChange(POINT_SP, iVal);
			PointChange(POINT_SP_RECOVERY, -iVal);
		}
	}

	if (GetPoint(POINT_HP_RECOVER_CONTINUE) > 0)
	{
		PointChange(POINT_HP, GetPoint(POINT_HP_RECOVER_CONTINUE));
	}

	if (GetPoint(POINT_SP_RECOVER_CONTINUE) > 0)
	{
		PointChange(POINT_SP, GetPoint(POINT_SP_RECOVER_CONTINUE));
	}

	AutoRecoveryItemProcess(AFFECT_AUTO_HP_RECOVERY);
	AutoRecoveryItemProcess(AFFECT_AUTO_SP_RECOVERY);

	if (GetMaxStamina() > GetStamina())
	{
		int iSec = (get_dword_time() - GetStopTime()) / 3000;
		if (iSec)
			PointChange(POINT_STAMINA, GetMaxStamina() / 1);
	}

	// ProcessAffect
	if (ProcessAffect())
		if (GetPoint(POINT_HP_RECOVERY) == 0 && GetPoint(POINT_SP_RECOVERY) == 0 && GetStamina() == GetMaxStamina())
		{
			m_pkAffectEvent = NULL;
			return false;
		}

	return true;
}

void CHARACTER::StartAffectEvent()
{
	if (m_pkAffectEvent)
		return;

	char_event_info* info = AllocEventInfo<char_event_info>();
	info->ch = this;
	m_pkAffectEvent = event_create(affect_event, info, passes_per_sec);
	sys_log(1, "StartAffectEvent %s %p %p", GetName(), this, get_pointer(m_pkAffectEvent));
}

void CHARACTER::ClearAffect(bool bSave)
{
	TAffectFlag afOld = m_afAffectFlag;
	WORD wMovSpd = GetPoint(POINT_MOV_SPEED);
	WORD wAttSpd = GetPoint(POINT_ATT_SPEED);

	itertype(m_list_pkAffect) it = m_list_pkAffect.begin();

	while (it != m_list_pkAffect.end())
	{
		CAffect* pkAff = *it;

		if (bSave)
		{
			if (IS_NO_CLEAR_ON_DEATH_AFFECT(pkAff->dwType) || IS_NO_SAVE_AFFECT(pkAff->dwType))
			{
				++it;
				continue;
			}

#if defined(__SOUL_SYSTEM__)
			if (pkAff->dwType == AFFECT_SOUL)
			{
				++it;
				continue;
			}
#endif

#if defined(__GROWTH_PET_SYSTEM__)
			if (pkAff->dwType == AFFECT_GROWTH_PET)
			{
				++it;
				continue;
			}
#endif

#if defined(__CONQUEROR_LEVEL__)
			if (pkAff->dwType == AFFECT_SUNGMA_MAP_INFO && SetSungMaWill())
			{
				it++;
				continue;
			}
#endif

			if (IsPC())
			{
				SendAffectRemovePacket(GetDesc(), GetPlayerID(), pkAff->dwType, pkAff->wApplyOn);
			}
		}

		ComputeAffect(pkAff, false);

		it = m_list_pkAffect.erase(it);
		ClearAffectStack(pkAff);
		CAffect::Release(pkAff);
	}

	if (afOld != m_afAffectFlag ||
		wMovSpd != GetPoint(POINT_MOV_SPEED) ||
		wAttSpd != GetPoint(POINT_ATT_SPEED))
		UpdatePacket();

	CheckMaximumPoints();

	if (m_list_pkAffect.empty())
		event_cancel(&m_pkAffectEvent);
}

int CHARACTER::ProcessAffect()
{
	bool bDiff = false;
	CAffect* pkAff = NULL;

	for (int i = 0; i <= PREMIUM_MAX_NUM; ++i)
	{
		int aff_idx = i + AFFECT_PREMIUM_START;

		pkAff = FindAffect(aff_idx);

		if (!pkAff)
			continue;

		int remain = GetPremiumRemainSeconds(i);

		if (remain < 0)
		{
			RemoveAffect(aff_idx);
			bDiff = true;
		}
		else
			pkAff->lDuration = remain + 1;
	}

	////////// HAIR_AFFECT
	pkAff = FindAffect(AFFECT_HAIR);
	if (pkAff)
	{
		// IF HAIR_LIMIT_TIME() < CURRENT_TIME()
		if (this->GetQuestFlag("hair.limit_time") < get_global_time())
		{
			// SET HAIR NORMAL
			this->SetPart(PART_HAIR, 0);
			// REMOVE HAIR AFFECT
			RemoveAffect(AFFECT_HAIR);
		}
		else
		{
			// INCREASE AFFECT DURATION
			++(pkAff->lDuration);
		}
	}
	////////// HAIR_AFFECT

	CHorseNameManager::instance().Validate(this);

	TAffectFlag afOld = m_afAffectFlag;
	long lMovSpd = GetPoint(POINT_MOV_SPEED);
	long lAttSpd = GetPoint(POINT_ATT_SPEED);

	itertype(m_list_pkAffect) it;

	it = m_list_pkAffect.begin();

	while (it != m_list_pkAffect.end())
	{
		pkAff = *it;

		bool bEnd = false;

		if (pkAff->dwType >= GUILD_SKILL_START && pkAff->dwType <= GUILD_SKILL_END)
		{
			if (!GetGuild() || !GetGuild()->UnderAnyWar())
				bEnd = true;
		}

		if (pkAff->lSPCost > 0)
		{
			if (GetSP() < pkAff->lSPCost)
				bEnd = true;
			else
				PointChange(POINT_SP, -pkAff->lSPCost);
		}

		// AFFECT_DURATION_BUG_FIX
		if (--pkAff->lDuration <= 0)
		{
			bEnd = true;
		}
		// END_AFFECT_DURATION_BUG_FIX

		if (bEnd)
		{
			it = m_list_pkAffect.erase(it);
			ComputeAffect(pkAff, false);
			bDiff = true;
			if (IsPC())
			{
				SendAffectRemovePacket(GetDesc(), GetPlayerID(), pkAff->dwType, pkAff->wApplyOn);
			}

			ClearAffectStack(pkAff);
			CAffect::Release(pkAff);

			continue;
		}

		++it;
	}

	if (bDiff)
	{
		if (afOld != m_afAffectFlag ||
			lMovSpd != GetPoint(POINT_MOV_SPEED) ||
			lAttSpd != GetPoint(POINT_ATT_SPEED))
		{
			UpdatePacket();
		}

		CheckMaximumPoints();
	}

	if (m_list_pkAffect.empty())
		return true;

	return false;
}

void CHARACTER::SaveAffect()
{
	TPacketGDAddAffect p;

	itertype(m_list_pkAffect) it = m_list_pkAffect.begin();

	while (it != m_list_pkAffect.end())
	{
		CAffect* pkAff = *it++;

		if (IS_NO_SAVE_AFFECT(pkAff->dwType))
			continue;

#if defined(__GROWTH_PET_SYSTEM__)
		if (pkAff->dwType == AFFECT_GROWTH_PET)
			continue;
#endif

		sys_log(1, "AFFECT_SAVE: %u %u %d %d", pkAff->dwType, pkAff->wApplyOn, pkAff->lApplyValue, pkAff->lDuration);

		p.dwPID = GetPlayerID();
		p.elem.dwType = pkAff->dwType;
		p.elem.wApplyOn = pkAff->wApplyOn;
		p.elem.lApplyValue = pkAff->lApplyValue;
		p.elem.dwFlag = pkAff->dwFlag;
		p.elem.lDuration = pkAff->lDuration;
		p.elem.lSPCost = pkAff->lSPCost;
		db_clientdesc->DBPacket(HEADER_GD_ADD_AFFECT, 0, &p, sizeof(p));
	}
}

/*
EVENTINFO(load_affect_login_event_info)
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

EVENTFUNC(load_affect_login_event)
{
	load_affect_login_event_info* info = dynamic_cast<load_affect_login_event_info*>(event->info);

	if (info == NULL)
	{
		sys_err("load_affect_login_event_info> <Factor> Null pointer");
		return 0;
	}

	DWORD dwPID = info->pid;
	LPCHARACTER ch = CHARACTER_MANAGER::instance().FindByPID(dwPID);

	if (!ch)
	{
		M2_DELETE_ARRAY(info->data);
		return 0;
	}

	LPDESC d = ch->GetDesc();

	if (!d)
	{
		M2_DELETE_ARRAY(info->data);
		return 0;
	}

	if (d->IsPhase(PHASE_HANDSHAKE) ||
			d->IsPhase(PHASE_LOGIN) ||
			d->IsPhase(PHASE_SELECT) ||
			d->IsPhase(PHASE_DEAD) ||
			d->IsPhase(PHASE_LOADING))
	{
		return PASSES_PER_SEC(1);
	}
	else if (d->IsPhase(PHASE_CLOSE))
	{
		M2_DELETE_ARRAY(info->data);
		return 0;
	}
	else if (d->IsPhase(PHASE_GAME))
	{
		sys_log(1, "Affect Load by Event");
		ch->LoadAffect(info->count, (TPacketAffectElement*)info->data);
		M2_DELETE_ARRAY(info->data);
		return 0;
	}
	else
	{
		sys_err("input_db.cpp:quest_login_event INVALID PHASE pid %d", ch->GetPlayerID());
		M2_DELETE_ARRAY(info->data);
		return 0;
	}
}
*/

void CHARACTER::LoadAffect(DWORD dwCount, TPacketAffectElement* pElements)
{
	m_bIsLoadedAffect = false;

	if (!GetDesc()->IsPhase(PHASE_GAME))
	{
		if (test_server)
			sys_log(0, "LOAD_AFFECT: Storing", GetName(), dwCount);

		affectInfo = M2_NEW load_affect_login_event_info;
		affectInfo->pid = GetPlayerID();
		affectInfo->count = dwCount;
		affectInfo->data = M2_NEW char[sizeof(TPacketAffectElement) * dwCount];
		thecore_memcpy(affectInfo->data, pElements, sizeof(TPacketAffectElement) * dwCount);
		return;
	}

	ClearAffect(true);

	if (test_server)
		sys_log(0, "LOAD_AFFECT: %s count %d", GetName(), dwCount);

	TAffectFlag afOld = m_afAffectFlag;

	long lMovSpd = GetPoint(POINT_MOV_SPEED);
	long lAttSpd = GetPoint(POINT_ATT_SPEED);

	for (DWORD i = 0; i < dwCount; ++i, ++pElements)
	{
#if defined(__CONQUEROR_LEVEL__)
		if (pElements->dwType == AFFECT_SUNGMA_MAP_INFO)
			continue;
#endif

		if (pElements->dwType == SKILL_MUYEONG)
			continue;

#if defined(__9TH_SKILL__)
		if (pElements->dwType == SKILL_CHEONUN)
			continue;
#endif

		if (AFFECT_AUTO_HP_RECOVERY == pElements->dwType || AFFECT_AUTO_SP_RECOVERY == pElements->dwType)
		{
			LPITEM item = FindItemByID(pElements->dwFlag);

			if (NULL == item)
				continue;

			item->Lock(true);
		}

#if defined(__LOOT_FILTER_SYSTEM__)
		if (AFFECT_LOOTING_SYSTEM == pElements->dwType)
		{
			SetLootFilter();
		}
#endif

#if defined(__SOUL_SYSTEM__)
		if (pElements->dwType == AFFECT_SOUL)
		{
			if (pElements->wApplyOn != AFF_SOUL_MIX)
			{
				const auto& item = FindItemByID(pElements->lApplyValue);
				if (item == nullptr)
					continue;

				item->Lock(true);
			}
		}
#endif

#ifdef ENABLE_ANTI_EXP
		if (pElements->dwType == AFFECT_ANTI_EXP)
			SetAffectAntiExp(true);
#endif

		if (pElements->wApplyOn >= POINT_MAX_NUM)
		{
			sys_err("invalid affect data %s ApplyOn %u ApplyValue %d",
				GetName(), pElements->wApplyOn, pElements->lApplyValue);
			continue;
		}

		if (test_server)
		{
			sys_log(0, "Load Affect : Affect %s %d %d", GetName(), pElements->dwType, pElements->wApplyOn);
		}

		CAffect* pkAff = CAffect::Acquire();
		m_list_pkAffect.push_back(pkAff);

		pkAff->dwType = pElements->dwType;
		pkAff->wApplyOn = pElements->wApplyOn;
		pkAff->lApplyValue = pElements->lApplyValue;
		pkAff->dwFlag = pElements->dwFlag;
		pkAff->lDuration = pElements->lDuration;
		pkAff->lSPCost = pElements->lSPCost;

		SendAffectAddPacket(GetDesc(), pkAff);

		ComputeAffect(pkAff, true);
	}

	if (CArenaManager::instance().IsArenaMap(GetMapIndex()))
	{
		RemoveGoodAffect();
	}

	if (afOld != m_afAffectFlag || lMovSpd != GetPoint(POINT_MOV_SPEED) || lAttSpd != GetPoint(POINT_ATT_SPEED))
	{
		UpdatePacket();
	}

	StartAffectEvent();

	m_bIsLoadedAffect = true;

	DragonSoul_Initialize();

	// @fixme118 (regain affect hp/mp)
	if (!IsDead())
	{
		PointChange(POINT_HP, GetMaxHP() - GetHP());
		PointChange(POINT_SP, GetMaxSP() - GetSP());
	}
}

bool CHARACTER::AddAffect(DWORD dwType, WORD wApplyOn, long lApplyValue, DWORD dwFlag, long lDuration, long lSPCost, bool bOverride, bool IsCube)
{
	// CHAT_BLOCK
	if (dwType == AFFECT_BLOCK_CHAT && lDuration > 1)
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Your chat has been temporary blocked for spam."));
	}
	// END_OF_CHAT_BLOCK

	if (IsDead())
		return false;

#if defined(__LOOT_FILTER_SYSTEM__)
	if (dwType == AFFECT_LOOTING_SYSTEM)
	{
		SetLootFilter();
	}
#endif

	if (lDuration == 0)
	{
		sys_err("Character::AddAffect lDuration == 0 type %d", lDuration, dwType);
		lDuration = 1;
	}

	CAffect* pkAff = NULL;

	if (IsCube)
		pkAff = FindAffect(dwType, wApplyOn);
	else
		pkAff = FindAffect(dwType);

	if (dwFlag == AFF_STUN)
	{
		if (m_posDest.x != GetX() || m_posDest.y != GetY())
		{
			m_posDest.x = m_posStart.x = GetX();
			m_posDest.y = m_posStart.y = GetY();
			battle_end(this);

			SyncPacket();
		}
	}

	if (pkAff && bOverride)
	{
		ComputeAffect(pkAff, false);

		if (GetDesc())
			SendAffectRemovePacket(GetDesc(), GetPlayerID(), pkAff->dwType, pkAff->wApplyOn);
	}
	else
	{
		pkAff = CAffect::Acquire();
		m_list_pkAffect.push_back(pkAff);
	}

	sys_log(1, "AddAffect %s type %d apply %d %d flag %u duration %d", GetName(), dwType, wApplyOn, lApplyValue, dwFlag, lDuration);
	// sys_log(0, "AddAffect %s type %d apply %d %d flag %u duration %d", GetName(), dwType, wApplyOn, lApplyValue, dwFlag, lDuration); // Duplicated

	pkAff->dwType = dwType;
	pkAff->wApplyOn = wApplyOn;
	pkAff->lApplyValue = lApplyValue;
	pkAff->dwFlag = dwFlag;
	pkAff->lDuration = lDuration;
	pkAff->lSPCost = lSPCost;

	SetAffectStack(pkAff, GetAffectStack(pkAff) + 1);

	//WORD wMovSpd = GetPoint(POINT_MOV_SPEED);
	//WORD wAttSpd = GetPoint(POINT_ATT_SPEED);

	ComputeAffect(pkAff, true);

	UpdatePacket();

	StartAffectEvent();

	if (IsPC())
	{
		SendAffectAddPacket(GetDesc(), pkAff);

		if (IS_NO_SAVE_AFFECT(pkAff->dwType))
			return true;

#if defined(__GROWTH_PET_SYSTEM__)
		if (pkAff->dwType == AFFECT_GROWTH_PET)
			return true;
#endif

		TPacketGDAddAffect p;
		p.dwPID = GetPlayerID();
		p.elem.dwType = pkAff->dwType;
		p.elem.wApplyOn = pkAff->wApplyOn;
		p.elem.lApplyValue = pkAff->lApplyValue;
		p.elem.dwFlag = pkAff->dwFlag;
		p.elem.lDuration = pkAff->lDuration;
		p.elem.lSPCost = pkAff->lSPCost;
		db_clientdesc->DBPacket(HEADER_GD_ADD_AFFECT, 0, &p, sizeof(p));
	}

	return true;
}

void CHARACTER::RefreshAffect()
{
	itertype(m_list_pkAffect) it = m_list_pkAffect.begin();

	while (it != m_list_pkAffect.end())
	{
		CAffect* pkAff = *it++;
		ComputeAffect(pkAff, true);
	}
}

void CHARACTER::ComputeAffect(CAffect* pkAff, bool bAdd)
{
	if (bAdd && pkAff->dwType >= GUILD_SKILL_START && pkAff->dwType <= GUILD_SKILL_END)
	{
		if (!GetGuild())
			return;

		if (!GetGuild()->UnderAnyWar())
			return;
	}

	if (pkAff->dwFlag)
	{
		if (!bAdd)
			m_afAffectFlag.Reset(pkAff->dwFlag);
		else
			m_afAffectFlag.Set(pkAff->dwFlag);
	}

#if defined(__SOUL_SYSTEM__)
	if (pkAff->dwType == AFFECT_SOUL)
		return;
#endif

	if (bAdd)
		PointChange(pkAff->wApplyOn, pkAff->lApplyValue);
	else
		PointChange(pkAff->wApplyOn, -pkAff->lApplyValue);

	if (pkAff->dwType == SKILL_MUYEONG)
	{
		if (bAdd)
			StartMuyeongEvent();
		else
			StopMuyeongEvent();
	}

#if defined(__9TH_SKILL__)
	if (pkAff->dwType == SKILL_CHEONUN)
	{
		if (bAdd)
			StartCheonunEvent(pkAff->lApplyValue);
		else
			StopCheonunEvent();
	}
#endif
}

bool CHARACTER::RemoveAffect(CAffect* pkAff, bool single)
{
	if (!pkAff)
		return false;

	// AFFECT_BUF_FIX
	m_list_pkAffect.remove(pkAff);
	// END_OF_AFFECT_BUF_FIX

	ComputeAffect(pkAff, false);

	// Bug fix for revive invisibility.
	// This bug occurred when using a buff skill, disguising, and then using a revive (AFFECT_REVIVE_INVISIBLE),
	// followed by immediate attacking. The issue was caused by ignoring buff effects during disguise.
	// When the revive was removed, both the disguise and buff effects would be applied.
	// To avoid unintended side effects, the fix ensures that ComputePoints is only called when necessary.
	if (single)
		if (AFFECT_REVIVE_INVISIBLE != pkAff->dwType)
			ComputePoints();
		else
			UpdatePacket();
	else
		UpdatePacket();

	CheckMaximumPoints();

#if defined(__LOOT_FILTER_SYSTEM__)
	if (pkAff->dwType == AFFECT_LOOTING_SYSTEM)
	{
		ClearLootFilter();
	}
#endif

	if (test_server)
		sys_log(0, "AFFECT_REMOVE: %s (flag %u apply: %u)", GetName(), pkAff->dwFlag, pkAff->wApplyOn);

	if (IsPC())
	{
		SendAffectRemovePacket(GetDesc(), GetPlayerID(), pkAff->dwType, pkAff->wApplyOn);
	}

	ClearAffectStack(pkAff);
	CAffect::Release(pkAff);
	return true;
}

bool CHARACTER::RemoveAffect(DWORD dwType)
{
	// CHAT_BLOCK
	if (dwType == AFFECT_BLOCK_CHAT)
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Your chat block has been lifted."));
	}
	// END_OF_CHAT_BLOCK

	bool flag = false;

	CAffect* pkAff;

	while ((pkAff = FindAffect(dwType)))
	{
		RemoveAffect(pkAff, false);
		flag = true;
	}

	return flag;
}

#if defined(__SOUL_SYSTEM__)
void CHARACTER::RemoveAffect(DWORD dwType, WORD wApplyType)
{
	const CAffect* affect = nullptr;
	for (const auto& it : m_list_pkAffect)
	{
		affect = it;

		if (affect->dwType == dwType)
			if (affect->wApplyOn == wApplyType || affect->wApplyOn == APPLY_NONE)
				break;

		affect = nullptr;
	}

	if (affect != nullptr)
		RemoveAffect(const_cast<CAffect*>(affect));
}
#endif

bool CHARACTER::IsAffectFlag(DWORD dwAff) const
{
	return m_afAffectFlag.IsSet(dwAff);
}

const std::vector<DWORD> GetGoodAffects() noexcept
{
    static const std::vector<DWORD> vGoodAffect = {
    AFFECT_MOV_SPEED, AFFECT_ATT_SPEED,
    AFFECT_STR, AFFECT_DEX, AFFECT_INT, AFFECT_CON,
    AFFECT_CHINA_FIREWORK,
    SKILL_JEONGWI, SKILL_GEOMKYUNG, SKILL_CHUNKEON,
    SKILL_EUNHYUNG, SKILL_GYEONGGONG, SKILL_GWIGEOM,
    SKILL_TERROR, SKILL_JUMAGAP, SKILL_MANASHILED,
    SKILL_HOSIN, SKILL_REFLECT, SKILL_KWAESOK,
    SKILL_JEUNGRYEOK, SKILL_GICHEON,
    SKILL_JEOKRANG, SKILL_CHEONGRANG,
#if defined(__9TH_SKILL__)
	SKILL_CHEONUN
#endif
    };
    return vGoodAffect;
}

void CHARACTER::RemoveGoodAffect()
{
    for (const auto& affect : GetGoodAffects())
        RemoveAffect(affect, true);

    ComputePoints();
}

bool CHARACTER::IsGoodAffect(const DWORD& dwAffectType) const noexcept
{
    for (const auto& affType : GetGoodAffects())
        if (affType == dwAffectType)
            return true;
    
    return false;
}

void CHARACTER::RemoveBadAffect()
{
	sys_log(0, "RemoveBadAffect %s", GetName());

	RemovePoison();
	RemoveFire();
	RemoveBleeding();
	RemoveAffect(AFFECT_STUN);
	RemoveAffect(AFFECT_SLOW);
	RemoveAffect(SKILL_TUSOK);
	//RemoveAffect(SKILL_CURSE);
	//RemoveAffect(SKILL_PABUP);
	//RemoveAffect(AFFECT_FAINT);
	//RemoveAffect(AFFECT_WEB);
	//RemoveAffect(AFFECT_SLEEP);
	//RemoveAffect(AFFECT_CURSE);
	//RemoveAffect(AFFECT_PARALYZE);
	//RemoveAffect(SKILL_BUDONG);
}

void CHARACTER::SetAffectStack(CAffect* pkAff, BYTE value)
{
	AffectStackMap::iterator it = m_map_affectStack.find(pkAff->dwType);
	if (!GetAffectStack(pkAff))
	{
		m_map_affectStack.insert(std::make_pair(pkAff->dwType, value));
		return;
	}

	m_map_affectStack[pkAff->dwType] = value;
}

BYTE CHARACTER::GetAffectStack(CAffect* pkAff)
{
	AffectStackMap::iterator it = m_map_affectStack.find(pkAff->dwType);
	if (it == m_map_affectStack.end())
		return 0;

	return m_map_affectStack[pkAff->dwType];
}

void CHARACTER::ClearAffectStack(CAffect* pkAff)
{
	if (!GetAffectStack(pkAff))
		return;

	m_map_affectStack.erase(pkAff->dwType);
}
