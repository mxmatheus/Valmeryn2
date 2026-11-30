#include "stdafx.h"
#include "utils.h"
#include "config.h"
#include "desc.h"
#include "char.h"
#include "char_manager.h"
#include "battle.h"
#include "item.h"
#include "item_manager.h"
#include "mob_manager.h"
#include "vector.h"
#include "packet.h"
#include "pvp.h"
#include "profiler.h"
#include "guild.h"
#include "affect.h"
#include "unique_item.h"
#include "lua_incl.h"
#include "arena.h"
#include "castle.h"
#include "sectree.h"
#include "ani.h"
#include "locale_service.h"

#if defined(__SHIP_DEFENSE__)
#	include "ShipDefense.h"
#endif

int battle_hit(LPCHARACTER ch, LPCHARACTER victim, int& iRetDam);

bool battle_distance_valid_by_xy(const CHARACTER* ch, const CHARACTER * victim)
{
	if (!ch || !victim)
		return false;

	const auto distance = DISTANCE_APPROX(ch->GetX() - victim->GetX(), ch->GetY() - victim->GetY());
	float fHitRange = 300;
	fHitRange += static_cast<int>(victim->GetMonsterHitRange());

	if (distance > fHitRange)
		return false;

	return true;
}

bool battle_distance_valid(const CHARACTER* ch, const CHARACTER* victim)
{
	if (!ch || !victim)
		return false;

	return battle_distance_valid_by_xy(ch, victim);
}

bool timed_event_cancel(LPCHARACTER ch)
{
	if (ch->m_pkTimedEvent)
	{
		event_cancel(&ch->m_pkTimedEvent);
		return true;
	}

	// RECALL_DELAY
	/*
	if (ch->m_pk_RecallEvent)
	{
		event_cancel(&ch->m_pkRecallEvent);
		return true;
	}
	*/
	// END_OF_RECALL_DELAY 

	return false;
}

bool battle_is_attackable(LPCHARACTER ch, LPCHARACTER victim)
{
	if (!ch || !victim)
		return false;

	// If the opponent dies, stop.
	if (victim->IsDead() || victim->IsObserverMode())
		return false;

	// Stop in safe zone
	{
		SECTREE* sectree = NULL;

		sectree = ch->GetSectree();
		if (sectree && sectree->IsAttr(ch->GetX(), ch->GetY(), ATTR_BANPK))
			return false;

		sectree = victim->GetSectree();
		if (sectree && sectree->IsAttr(victim->GetX(), victim->GetY(), ATTR_BANPK))
			return false;
	}

	// Abort if i die
	if (ch->IsStun() || ch->IsDead() || ch->IsObserverMode())
		return false;

	if (ch->IsPC() && victim->IsPC())
	{
		CGuild* g1 = ch->GetGuild();
		CGuild* g2 = victim->GetGuild();

		if (g1 && g2)
		{
			if (g1->UnderWar(g2->GetID()))
				return true;
		}
	}

	if (IS_CASTLE_MAP(ch->GetMapIndex()) && !castle_can_attack(ch, victim))
		return false;

	if (CArenaManager::instance().CanAttack(ch, victim))
		return true;

#if defined(__SHIP_DEFENSE__)
	if (CShipDefenseManager::Instance().CanAttack(ch, victim))
		return true;

	if (CShipDefenseManager::Instance().IsFakeHydra(victim->GetRaceNum()))
		return false;
#endif

	return CPVPManager::instance().CanAttack(ch, victim);
}

int battle_melee_attack(LPCHARACTER ch, LPCHARACTER victim)
{
	if (!ch || !victim)
		return BATTLE_NONE;

	if (ch->IsPC())
	{
		const bool bAttacking = (get_dword_time() - ch->GetLastAttackTime()) < ch->IsRiding() ? 800 : 750;

		if (!bAttacking)
			return BATTLE_NONE;

		// if (test_server&&ch->IsPC())
			// ch->ChatPacket(CHAT_TYPE_INFO, "Melee Attack: %d", get_dword_time() - ch->GetLastAttackTime());

		if (!battle_distance_valid(ch, victim))
			return BATTLE_NONE;
	}

	if (test_server && ch->IsPC())
		sys_log(0, "battle_melee_attack : [%s] attack to [%s]", ch->GetName(), victim->GetName());

	if (!victim || ch == victim)
		return BATTLE_NONE;

	if (test_server && ch->IsPC())
		sys_log(0, "battle_melee_attack : [%s] attack to [%s]", ch->GetName(), victim->GetName());

	if (!battle_is_attackable(ch, victim))
		return BATTLE_NONE;

	if (test_server && ch->IsPC())
		sys_log(0, "battle_melee_attack : [%s] attack to [%s]", ch->GetName(), victim->GetName());

	// Check distance
	const auto distance = DISTANCE_APPROX(ch->GetX() - victim->GetX(), ch->GetY() - victim->GetY());

	if (!victim->IsBuilding())
	{
		int max = battle_get_max_distance(ch, victim);

		if (!ch->IsPC())
		{
			// For monsters, use the monster attack distance
			max = static_cast<int>(ch->GetMobAttackRange() * 1.15f);
		}
		else
		{
			// On PC, if the opponent is a melee mob, the mob's attack distance is the maximum attack distance
			if (!victim->IsPC() && BATTLE_TYPE_MELEE == victim->GetMobBattleType())
				max = MAX(max, (int)(victim->GetMobAttackRange() * 1.15f));
		}

#if defined(__SHIP_DEFENSE__)
		// PC melee attack on HUGE_RACE Hydra
		if (ch->IsPC() && CShipDefenseManager::Instance().IsHydra(victim->GetRaceNum()))
			max += 600;
#endif

		if (distance > max)
		{
			if (test_server)
				sys_log(0, "VICTIM_FAR: %s distance: %d max: %d", ch->GetName(), distance, max);

			return BATTLE_NONE;
		}
	}

	if (timed_event_cancel(ch))
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Action cancelled. You have entered a battle."));

	if (timed_event_cancel(victim))
		victim->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Action cancelled. You have entered a battle."));

	ch->SetPosition(POS_FIGHTING);
	ch->SetVictim(victim);

	const PIXEL_POSITION& vpos = victim->GetXYZ();
	ch->SetRotationToXY(vpos.x, vpos.y);

	int dam;
	int ret = battle_hit(ch, victim, dam);
	return (ret);
}

int battle_get_max_distance(const LPCHARACTER& ch, const LPCHARACTER& victim)
{
	int max = 300;

	if (!ch || !victim)
		return max;

	if (victim->IsMonster() || victim->IsStone())
		max = (max / 100) * static_cast<int>(victim->GetMonsterHitRange());

	if (ch->IsRiding())
		max += 100;

	return max;
}

// Make the actual GET_BATTLE_VICTIM NULL and cancel the event.
void battle_end_ex(LPCHARACTER ch)
{
	if (ch->IsPosition(POS_FIGHTING))
		ch->SetPosition(POS_STANDING);
}

void battle_end(LPCHARACTER ch)
{
	if (!ch)
		return;

#if defined(__ATTR_6TH_7TH__)
	ch->StopHitBuffElementEvent();
#endif
	battle_end_ex(ch);
}

// AG = Attack Grade
// AL = Attack Limit
int CalcBattleDamage(int iDam, int iAttackerLev, int iVictimLev)
{
	if (iDam < 3)
		iDam = number(1, 5);

	//return CALCULATE_DAMAGE_LVDELTA(iAttackerLev, iVictimLev, iDam);
	return iDam;
}

int CalcMagicDamageWithValue(int iDam, LPCHARACTER pkAttacker, LPCHARACTER pkVictim)
{
	if (!pkAttacker || !pkVictim)
		return 0;

	return CalcBattleDamage(iDam, pkAttacker->GetLevel(), pkVictim->GetLevel());
}

int CalcMagicDamage(LPCHARACTER pkAttacker, LPCHARACTER pkVictim)
{
	if (!pkAttacker)
		return 0;

	int iDam = 0;

	if (pkAttacker->IsNPC())
	{
		iDam = CalcMeleeDamage(pkAttacker, pkVictim, false, false);
	}

	iDam += pkAttacker->GetPoint(POINT_PARTY_ATTACKER_BONUS);

	return CalcMagicDamageWithValue(iDam, pkAttacker, pkVictim);
}

float CalcAttackRating(LPCHARACTER pkAttacker, LPCHARACTER pkVictim, bool bIgnoreTargetRating)
{
	if (!pkAttacker || !pkVictim)
		return 0.0f;

	int iARSrc;
	int iERSrc;

	if (LC_IsYMIR())
	{
		iARSrc = MIN(gPlayerMaxLevelStats, pkAttacker->GetPolymorphPoint(POINT_DX));
		iERSrc = MIN(gPlayerMaxLevelStats, pkVictim->GetPolymorphPoint(POINT_DX));
	}
	else
	{
		int attacker_dx = pkAttacker->GetPolymorphPoint(POINT_DX);
		int attacker_lv = pkAttacker->GetLevel();

		int victim_dx = pkVictim->GetPolymorphPoint(POINT_DX);
		int victim_lv = pkAttacker->GetLevel();

		iARSrc = MIN(gPlayerMaxLevelStats, (attacker_dx * 4 + attacker_lv * 2) / 6);
		iERSrc = MIN(gPlayerMaxLevelStats, (victim_dx * 4 + victim_lv * 2) / 6);
	}

	float fAR = ((float)iARSrc + 210.0f) / 300.0f; // fAR = 0.7 ~ 1.0

	if (bIgnoreTargetRating)
		return fAR;

	// ((Edx * 2 + 20) / (Edx + 110)) * 0.3
	float fER = ((float)(iERSrc * 2 + 5) / (iERSrc + 95)) * 3.0f / 10.0f;

	return fAR - fER;
}

int CalcAttBonus(LPCHARACTER pkAttacker, LPCHARACTER pkVictim, int iAtk)
{
	if (!pkAttacker || !pkVictim)
		return 0;

	if (!pkVictim->IsPC())
		iAtk += pkAttacker->GetMarriageBonus(UNIQUE_ITEM_MARRIAGE_ATTACK_BONUS);

	if (!pkAttacker->IsPC())
	{
		int iReduceDamagePct = pkVictim->GetMarriageBonus(UNIQUE_ITEM_MARRIAGE_TRANSFER_DAMAGE);
		iAtk = iAtk * (100 + iReduceDamagePct) / 100;
	}

	if (pkAttacker->IsNPC() && pkVictim->IsPC())
	{
		iAtk = (iAtk * CHARACTER_MANAGER::instance().GetMobDamageRate(pkAttacker)) / 100;
	}

#if defined(__REFINE_ELEMENT_SYSTEM__)
	if (pkAttacker->IsPC())
		iAtk = iAtk * (100 + ((pkAttacker->GetPointElementSum() / 10) / 2)) / 100;
#endif

#if defined(__ATTR_6TH_7TH__)
	/*
	* NOTE : This was changed following the last wiki information:
	* https://fr-wiki.metin2.gameforge.com/index.php/Si_vous_avez_plus_de_90%25_de_PV,_les_d%C3%A9g%C3%A2ts_que_vous_subissez_sont_r%C3%A9duits_(-1%25,_-2%25,_-3%25,_-4%25,_-5%25)
	*/
	if (pkVictim->IsPC() && (pkVictim->GetHP() >= (pkVictim->GetMaxHP() * 0.9)))
		iAtk -= (iAtk * pkVictim->GetPoint(POINT_MORE_THEN_HP90_DAMAGE_REDUCE)) / 100;
#endif

	if (pkVictim->IsNPC())
	{
		if (pkVictim->IsRaceFlag(RACE_FLAG_ANIMAL))
		{
			int iAttAnimalTotal = pkAttacker->GetPoint(POINT_ATTBONUS_ANIMAL);
#if defined(__ATTR_6TH_7TH__)
			// Strong against Animals (+x% of total value)
			if (pkAttacker->GetPoint(POINT_ATTBONUS_PER_ANIMAL) > 0)
				iAttAnimalTotal = iAttAnimalTotal + (iAttAnimalTotal * pkAttacker->GetPoint(POINT_ATTBONUS_PER_ANIMAL)) / 100;
#endif
			iAtk += (iAtk * iAttAnimalTotal) / 100;
		}
		if (pkVictim->IsRaceFlag(RACE_FLAG_UNDEAD))
		{
			int iAttUndeadTotal = pkAttacker->GetPoint(POINT_ATTBONUS_UNDEAD);
#if defined(__ATTR_6TH_7TH__)
			// Strong against Undead (+x% of total value)
			if (pkAttacker->GetPoint(POINT_ATTBONUS_PER_UNDEAD) > 0)
				iAttUndeadTotal = iAttUndeadTotal + (iAttUndeadTotal * pkAttacker->GetPoint(POINT_ATTBONUS_PER_UNDEAD)) / 100;
#endif
			iAtk += (iAtk * iAttUndeadTotal) / 100;
		}
		if (pkVictim->IsRaceFlag(RACE_FLAG_DEVIL))
		{
			int iAttDevilTotal = pkAttacker->GetPoint(POINT_ATTBONUS_DEVIL);
#if defined(__ATTR_6TH_7TH__)
			// Strong against Devils (+x% of total value)
			if (pkAttacker->GetPoint(POINT_ATTBONUS_PER_DEVIL) > 0)
				iAttDevilTotal = iAttDevilTotal + (iAttDevilTotal * pkAttacker->GetPoint(POINT_ATTBONUS_PER_DEVIL)) / 100;
#endif
			iAtk += (iAtk * iAttDevilTotal) / 100;
		}
		if (pkVictim->IsRaceFlag(RACE_FLAG_HUMAN))
		{
			int iAttHumanTotal = pkAttacker->GetPoint(POINT_ATTBONUS_HUMAN);
#if defined(__ATTR_6TH_7TH__)
			// Strong against Half Humans (+x% of total value)
			if (pkAttacker->GetPoint(POINT_ATTBONUS_PER_HUMAN) > 0)
				iAttHumanTotal = iAttHumanTotal + (iAttHumanTotal * pkAttacker->GetPoint(POINT_ATTBONUS_PER_HUMAN)) / 100;
#endif
			iAtk += (iAtk * iAttHumanTotal) / 100;
		}
		if (pkVictim->IsRaceFlag(RACE_FLAG_ORC))
		{
			int iAttOrcTotal = pkAttacker->GetPoint(POINT_ATTBONUS_ORC);
#if defined(__ATTR_6TH_7TH__)
			// Strong against Orcs (+x% of total value)
			if (pkAttacker->GetPoint(POINT_ATTBONUS_PER_ORC) > 0)
				iAttOrcTotal = iAttOrcTotal + (iAttOrcTotal * pkAttacker->GetPoint(POINT_ATTBONUS_PER_ORC)) / 100;
#endif
			iAtk += (iAtk * iAttOrcTotal) / 100;
		}
		if (pkVictim->IsRaceFlag(RACE_FLAG_MILGYO))
		{
			int iAttMilgyoTotal = pkAttacker->GetPoint(POINT_ATTBONUS_MILGYO);
#if defined(__ATTR_6TH_7TH__)
			// Strong against Mystics (+x% of total value)
			if (pkAttacker->GetPoint(POINT_ATTBONUS_PER_MILGYO) > 0)
				iAttMilgyoTotal = iAttMilgyoTotal + (iAttMilgyoTotal * pkAttacker->GetPoint(POINT_ATTBONUS_PER_MILGYO)) / 100;
#endif
			iAtk += (iAtk * iAttMilgyoTotal) / 100;
		}
		if (pkVictim->IsRaceFlag(RACE_FLAG_INSECT))
		{
			int iAttInsectTotal = pkAttacker->GetPoint(POINT_ATTBONUS_INSECT);
#if defined(__ATTR_6TH_7TH__)
			// Strong against Insects (+x% of total value)
			if (pkAttacker->GetPoint(POINT_ATTBONUS_PER_INSECT) > 0)
				iAttInsectTotal = iAttInsectTotal + (iAttInsectTotal * pkAttacker->GetPoint(POINT_ATTBONUS_PER_INSECT)) / 100;
#endif
			iAtk += (iAtk * iAttInsectTotal) / 100;
		}
		if (pkVictim->IsRaceFlag(RACE_FLAG_DESERT))
		{
			int iAttDesertTotal = pkAttacker->GetPoint(POINT_ATTBONUS_DESERT);
#if defined(__ATTR_6TH_7TH__)
			// Strong against Desert Monsters (+x% of total value)
			if (pkAttacker->GetPoint(POINT_ATTBONUS_PER_DESERT) > 0)
				iAttDesertTotal = iAttDesertTotal + (iAttDesertTotal * pkAttacker->GetPoint(POINT_ATTBONUS_PER_DESERT)) / 100;
#endif
			iAtk += (iAtk * iAttDesertTotal) / 100;
		}
		if (pkVictim->IsRaceFlag(RACE_FLAG_TREE))
			iAtk += (iAtk * pkAttacker->GetPoint(POINT_ATTBONUS_TREE)) / 100;

#if defined(__ELEMENT_SYSTEM__)
		if (pkVictim->IsRaceFlag(RACE_FLAG_ATT_CZ))
		{
			int iAttZodiacTotal = pkAttacker->GetPoint(POINT_ATTBONUS_CZ);
	#if defined(__ATTR_6TH_7TH__)
			// Strong against Zodiac Monsters (+x% of total value)
			if (pkAttacker->GetPoint(POINT_ATTBONUS_PER_CZ) > 0)
				iAttZodiacTotal = iAttZodiacTotal + (iAttZodiacTotal * pkAttacker->GetPoint(POINT_ATTBONUS_PER_CZ)) / 100;
	#endif
			iAtk += (iAtk * iAttZodiacTotal) / 100;
		}
#endif

#if defined(__ATTR_6TH_7TH__)
		if (pkVictim->IsStone())
		{
			// +x% strength against Metin stones
			int iAttStoneTotal = pkAttacker->GetPoint(POINT_ATTBONUS_STONE);

			// Strong against Metin Stones (+x% of total value)
			if (pkAttacker->GetPoint(POINT_ATTBONUS_PER_STONE) > 0)
				iAttStoneTotal = iAttStoneTotal + (iAttStoneTotal * pkAttacker->GetPoint(POINT_ATTBONUS_PER_STONE)) / 100;

			iAtk += (iAtk * iAttStoneTotal) / 100;
		}

		// +x% attack damage against bosses
		if ((pkVictim->GetMobRank() >= MOB_RANK_BOSS) && (!pkVictim->IsStone()))
			iAtk += (iAtk * pkAttacker->GetPoint(POINT_NORMAL_HIT_DAMAGE_BONUS_BOSS_OR_MORE)) / 100;
#endif

		int iAttMonsterTotal = pkAttacker->GetPoint(POINT_ATTBONUS_MONSTER);
#if defined(__ATTR_6TH_7TH__)
		// Strength against Monsters (+x% of total value)
		if (pkAttacker->GetPoint(POINT_ATTBONUS_PER_MONSTER) > 0)
			iAttMonsterTotal = iAttMonsterTotal + (iAttMonsterTotal * pkAttacker->GetPoint(POINT_ATTBONUS_PER_MONSTER)) / 100;
#endif
		iAtk += (iAtk * iAttMonsterTotal) / 100;
	}
	else if (pkVictim->IsPC())
	{
#if defined(__ELEMENT_SYSTEM__)
		int iResistHuman = pkVictim->GetPoint(POINT_RESIST_HUMAN);
	#if defined(__ATTR_6TH_7TH__)
		// Resistance to Half Humans (+x% of total value)
		if (pkVictim->GetPoint(POINT_RESIST_PER_HUMAN) > 0)
			iResistHuman = iResistHuman + (iResistHuman * pkVictim->GetPoint(POINT_RESIST_PER_HUMAN)) / 100;
	#endif

		iAtk += (iAtk * (pkAttacker->GetPoint(POINT_ATTBONUS_HUMAN) - iResistHuman)) / 100;
#else
		iAtk += (iAtk * pkAttacker->GetPoint(POINT_ATTBONUS_HUMAN)) / 100;
#endif

		switch (pkVictim->GetJob())
		{
		case JOB_WARRIOR:
			iAtk += (iAtk * pkAttacker->GetPoint(POINT_ATTBONUS_WARRIOR)) / 100;
			break;

		case JOB_ASSASSIN:
			iAtk += (iAtk * pkAttacker->GetPoint(POINT_ATTBONUS_ASSASSIN)) / 100;
			break;

		case JOB_SURA:
			iAtk += (iAtk * pkAttacker->GetPoint(POINT_ATTBONUS_SURA)) / 100;
			break;

		case JOB_SHAMAN:
			iAtk += (iAtk * pkAttacker->GetPoint(POINT_ATTBONUS_SHAMAN)) / 100;
			break;

		case JOB_WOLFMAN:
			iAtk += (iAtk * pkAttacker->GetPoint(POINT_ATTBONUS_WOLFMAN)) / 100;
			break;
		}
	}

	if (pkAttacker->IsPC())
	{
#if defined(__ATTR_6TH_7TH__)
		/*
		* NOTE : This was changed following the last wiki information:
		* https://fr-wiki.metin2.gameforge.com/index.php/Avec_un_nombre_de_points_de_grade_plus_faible,_les_d%C3%A9g%C3%A2ts_inflig%C3%A9s_sont_augment%C3%A9s
		*/
		if ((pkAttacker->GetPoint(POINT_ALIGNMENT_DAMAGE_BONUS) > 0) && (pkAttacker->GetAlignRank() > PVP_LEVEL_NEUTRAL))
		{
			uint8_t iAlignmentDamage = 0;
			switch (pkAttacker->GetAlignRank())
			{
			case PVP_LEVEL_AGGRESSIVE:
				iAlignmentDamage = 1; // 1% Damage
				break;

			case PVP_LEVEL_FRAUDULENT:
				iAlignmentDamage = 2; // 2% Damage
				break;

			case PVP_LEVEL_MALICIOUS:
				iAlignmentDamage = 3; // 3% Damage
				break;

			case PVP_LEVEL_CRUEL:
				iAlignmentDamage = 5; // 5% Damage
				break;

			default:
				break;
			}

			iAtk += (iAtk * iAlignmentDamage) / 100;
		}
#endif

		switch (pkAttacker->GetJob())
		{
		case JOB_WARRIOR:
			iAtk -= (iAtk * pkVictim->GetPoint(POINT_RESIST_WARRIOR)) / 100;
			break;

		case JOB_ASSASSIN:
			iAtk -= (iAtk * pkVictim->GetPoint(POINT_RESIST_ASSASSIN)) / 100;
			break;

		case JOB_SURA:
			iAtk -= (iAtk * pkVictim->GetPoint(POINT_RESIST_SURA)) / 100;
			break;

		case JOB_SHAMAN:
			iAtk -= (iAtk * pkVictim->GetPoint(POINT_RESIST_SHAMAN)) / 100;
			break;

		case JOB_WOLFMAN:
			iAtk -= (iAtk * pkVictim->GetPoint(POINT_RESIST_WOLFMAN)) / 100;
			break;
		}
	}

	if (pkAttacker->IsNPC() && pkVictim->IsPC())
	{
#if defined(__ATTR_6TH_7TH__)
		// Attack damage from bosses reduce
		if ((pkAttacker->GetMobRank() >= MOB_RANK_BOSS) && (!pkAttacker->IsStone()))
			iAtk -= (iAtk * pkVictim->GetPoint(POINT_NORMAL_HIT_DEFEND_BONUS_BOSS_OR_MORE)) / 100;

		// Resistance to monster attacks
		iAtk -= (iAtk * pkVictim->GetPoint(POINT_MONSTER_DEFEND_BONUS)) / 100;
#endif

		/* [mob -> PC] Elemental property resistance applied
		* 2021/05/08
		* Resistance is applied from mob_proto (att_xxx -> gameforge tables)
		* Resistance is applied only to a value equal to bPercDmgVal% of the monster attack damage */
		constexpr uint8_t bPercDmgVal = 75; // Tested and is like 99% similar in gameforge!

		int iResistElec = pkVictim->GetPoint(POINT_RESIST_ELEC);
		int iResistFire = pkVictim->GetPoint(POINT_RESIST_FIRE);
		int iResistIce = pkVictim->GetPoint(POINT_RESIST_ICE);
		int iResistWind = pkVictim->GetPoint(POINT_RESIST_WIND);
		int iResistEarth = pkVictim->GetPoint(POINT_RESIST_EARTH);
		int iResistDark = pkVictim->GetPoint(POINT_RESIST_DARK);

#if defined(__ATTR_6TH_7TH__)
		// Lightning Resistance (+x% of total value)
		if (pkVictim->GetPoint(POINT_RESIST_PER_ELEC) > 0)
			iResistElec = iResistElec + (iResistElec * pkVictim->GetPoint(POINT_RESIST_PER_ELEC)) / 100;

		// Fire Resistance (+x% of total value)
		if (pkVictim->GetPoint(POINT_RESIST_PER_FIRE) > 0)
			iResistFire = iResistFire + (iResistFire * pkVictim->GetPoint(POINT_RESIST_PER_FIRE)) / 100;

		// Ice Resistance (+x% of total value)
		if (pkVictim->GetPoint(POINT_RESIST_PER_ICE) > 0)
			iResistIce = iResistIce + (iResistIce * pkVictim->GetPoint(POINT_RESIST_PER_ICE)) / 100;

		// Wind Resistance (+x% of total value)
		if (pkVictim->GetPoint(POINT_RESIST_PER_WIND) > 0)
			iResistWind = iResistWind + (iResistWind * pkVictim->GetPoint(POINT_RESIST_PER_WIND)) / 100;

		// Earth Resistance (+x% of total value)
		if (pkVictim->GetPoint(POINT_RESIST_PER_EARTH) > 0)
			iResistEarth = iResistEarth + (iResistEarth * pkVictim->GetPoint(POINT_RESIST_PER_EARTH)) / 100;

		// Darkness Resistance (+x% of total value)
		if (pkVictim->GetPoint(POINT_RESIST_PER_DARK) > 0)
			iResistDark = iResistDark + (iResistDark * pkVictim->GetPoint(POINT_RESIST_PER_DARK)) / 100;
#endif

		if (pkAttacker->GetMobElement(MOB_ELEMENT_ELECT))
			iAtk -= (iAtk * bPercDmgVal * iResistElec) / 10000;
		else if (pkAttacker->GetMobElement(MOB_ELEMENT_FIRE))
			iAtk -= (iAtk * bPercDmgVal * iResistFire) / 10000;
		else if (pkAttacker->GetMobElement(MOB_ELEMENT_ICE))
			iAtk -= (iAtk * bPercDmgVal * iResistIce) / 10000;
		else if (pkAttacker->GetMobElement(MOB_ELEMENT_WIND))
			iAtk -= (iAtk * bPercDmgVal * iResistWind) / 10000;
		else if (pkAttacker->GetMobElement(MOB_ELEMENT_EARTH))
			iAtk -= (iAtk * bPercDmgVal * iResistEarth) / 10000;
		else if (pkAttacker->GetMobElement(MOB_ELEMENT_DARK))
			iAtk -= (iAtk * bPercDmgVal * iResistDark) / 10000;
	}

	return iAtk;
}

void Item_GetDamage(LPITEM pkItem, int* pdamMin, int* pdamMax)
{
	if (!pdamMin || !pdamMax)
		return;

	*pdamMin = 0;
	*pdamMax = 1;

	if (!pkItem)
		return;

	switch (pkItem->GetType())
	{
	case ITEM_ROD:
	case ITEM_PICK:
		return;
	}

	if (pkItem->GetType() != ITEM_WEAPON)
		sys_err("Item_GetDamage - !ITEM_WEAPON vnum=%d, type=%d", pkItem->GetOriginalVnum(), pkItem->GetType());

#if defined(__ITEM_VALUE10__)
	if ((pkItem->GetMinMaxValue(2) != 0) && (pkItem->GetMinMaxValue(3) != 0))
	{
		*pdamMin = pkItem->GetMinMaxValue(2);
		*pdamMax = pkItem->GetMinMaxValue(3);
	}
	else
	{
		*pdamMin = pkItem->GetValue(3);
		*pdamMax = pkItem->GetValue(4);
	}
#else
	*damMin = pkItem->GetValue(3);
	*damMax = pkItem->GetValue(4);
#endif
}

int CalcMeleeDamage(LPCHARACTER pkAttacker, LPCHARACTER pkVictim, bool bIgnoreDefense, bool bIgnoreTargetRating)
{
	LPITEM pWeapon = pkAttacker->GetWear(WEAR_WEAPON);
	bool bPolymorphed = pkAttacker->IsPolymorphed();

	if (pWeapon && !(bPolymorphed && !pkAttacker->IsPolyMaintainStat()))
	{
		if (pWeapon->GetType() != ITEM_WEAPON)
			return 0;

		switch (pWeapon->GetSubType())
		{
		case WEAPON_SWORD:
		case WEAPON_DAGGER:
		case WEAPON_TWO_HANDED:
		case WEAPON_BELL:
		case WEAPON_FAN:
		case WEAPON_MOUNT_SPEAR:
		case WEAPON_CLAW:
			break;

		case WEAPON_BOW:
			sys_err("CalcMeleeDamage should not handle bows (name: %s)", pkAttacker->GetName());
			return 0;

		default:
			return 0;
		}
	}

	int iDam = 0;
	float fAR = CalcAttackRating(pkAttacker, pkVictim, bIgnoreTargetRating);
	int iDamMin = 0, iDamMax = 0;

	// TESTSERVER_SHOW_ATTACKINFO
	int DEBUG_iDamCur = 0;
	int DEBUG_iDamBonus = 0;
	// END_OF_TESTSERVER_SHOW_ATTACKINFO

	if (bPolymorphed && !pkAttacker->IsPolyMaintainStat())
	{
		// MONKEY_ROD_ATTACK_BUG_FIX
		Item_GetDamage(pWeapon, &iDamMin, &iDamMax);
		// END_OF_MONKEY_ROD_ATTACK_BUG_FIX

		DWORD dwMobVnum = pkAttacker->GetPolymorphVnum();
		const CMob* pMob = CMobManager::instance().Get(dwMobVnum);

		if (pMob)
		{
			int iPower = pkAttacker->GetPolymorphPower();
			iDamMin += pMob->m_table.dwDamageRange[0] * iPower / 100;
			iDamMax += pMob->m_table.dwDamageRange[1] * iPower / 100;
		}
	}
	else if (pWeapon)
	{
		// MONKEY_ROD_ATTACK_BUG_FIX
		Item_GetDamage(pWeapon, &iDamMin, &iDamMax);
		// END_OF_MONKEY_ROD_ATTACK_BUG_FIX
	}
	else if (pkAttacker->IsNPC())
	{
		iDamMin = pkAttacker->GetMobDamageMin();
		iDamMax = pkAttacker->GetMobDamageMax();
	}

	iDam = number(iDamMin, iDamMax) * 2;

	// TESTSERVER_SHOW_ATTACKINFO
	DEBUG_iDamCur = iDam;
	// END_OF_TESTSERVER_SHOW_ATTACKINFO

	int iAtk = 0;

	// level must be ignored when multiply by fAR, so subtract it before calculation.
	iAtk = pkAttacker->GetPoint(POINT_ATT_GRADE) + iDam - (pkAttacker->GetLevel() * 2);
	iAtk = (int)(iAtk * fAR);
	iAtk += pkAttacker->GetLevel() * 2; // and add again

	if (pWeapon)
	{
		iAtk += pWeapon->GetValue(5) * 2;

		DEBUG_iDamBonus = pWeapon->GetValue(5) * 2;
		///////////////////////////////////////////////
	}

	iAtk += pkAttacker->GetPoint(POINT_PARTY_ATTACKER_BONUS); // party attacker role bonus
	iAtk = (int)(iAtk * (100 + (pkAttacker->GetPoint(POINT_ATT_BONUS) + pkAttacker->GetPoint(POINT_MELEE_MAGIC_ATT_BONUS_PER))) / 100);

	iAtk = CalcAttBonus(pkAttacker, pkVictim, iAtk);

	int iDef = 0;

	if (!bIgnoreDefense)
	{
		iDef = (pkVictim->GetPoint(POINT_DEF_GRADE) * (100 + pkVictim->GetPoint(POINT_DEF_BONUS)) / 100);

		if (!pkAttacker->IsPC())
			iDef += pkVictim->GetMarriageBonus(UNIQUE_ITEM_MARRIAGE_DEFENSE_BONUS);
	}

	if (pkAttacker->IsNPC())
		iAtk = (int)(iAtk * pkAttacker->GetMobDamageMultiply());

	iDam = MAX(0, iAtk - iDef);
	
#if defined(__CONQUEROR_LEVEL__)
	if (pkAttacker->GetSungMaWill(POINT_SUNGMA_STR) > pkAttacker->GetPoint(POINT_SUNGMA_STR))
		if (iDam > 0)
			iDam /= 2;
#endif

	if (test_server)
	{
		int DEBUG_iLV = pkAttacker->GetLevel() * 2;
		int DEBUG_iST = int((pkAttacker->GetPoint(POINT_ATT_GRADE) - DEBUG_iLV) * fAR);
		int DEBUG_iPT = pkAttacker->GetPoint(POINT_PARTY_ATTACKER_BONUS);
		int DEBUG_iWP = 0;
		int DEBUG_iPureAtk = 0;
		int DEBUG_iPureDam = 0;
		char szRB[32] = "";
		char szGradeAtkBonus[32] = "";

		DEBUG_iWP = int(DEBUG_iDamCur * fAR);
		DEBUG_iPureAtk = DEBUG_iLV + DEBUG_iST + DEBUG_iWP + DEBUG_iDamBonus;
		DEBUG_iPureDam = iAtk - iDef;

		if (pkAttacker->IsNPC())
		{
			snprintf(szGradeAtkBonus, sizeof(szGradeAtkBonus), "=%d*%.1f", DEBUG_iPureAtk, pkAttacker->GetMobDamageMultiply());
			DEBUG_iPureAtk = int(DEBUG_iPureAtk * pkAttacker->GetMobDamageMultiply());
		}

		if (DEBUG_iDamBonus != 0)
			snprintf(szRB, sizeof(szRB), "+RB(%d)", DEBUG_iDamBonus);

		char szPT[32] = "";

		if (DEBUG_iPT != 0)
			snprintf(szPT, sizeof(szPT), ", PT=%d", DEBUG_iPT);

		char szUnknownAtk[32] = "";

		if (iAtk != DEBUG_iPureAtk)
			snprintf(szUnknownAtk, sizeof(szUnknownAtk), "+?(%d)", iAtk - DEBUG_iPureAtk);

		char szUnknownDam[32] = "";

		if (iDam != DEBUG_iPureDam)
			snprintf(szUnknownDam, sizeof(szUnknownDam), "+?(%d)", iDam - DEBUG_iPureDam);

		char szMeleeAttack[128];

		snprintf(szMeleeAttack, sizeof(szMeleeAttack),
			"%s(%d)-%s(%d)=%d%s, ATK=LV(%d)+ST(%d)+WP(%d)%s%s%s, AR=%.3g%s",
			pkAttacker->GetName(),
			iAtk,
			pkVictim->GetName(),
			iDef,
			iDam,
			szUnknownDam,
			DEBUG_iLV,
			DEBUG_iST,
			DEBUG_iWP,
			szRB,
			szUnknownAtk,
			szGradeAtkBonus,
			fAR,
			szPT);

		pkAttacker->ChatPacket(CHAT_TYPE_TALKING, "%s", szMeleeAttack);
		pkVictim->ChatPacket(CHAT_TYPE_TALKING, "%s", szMeleeAttack);
	}

	return CalcBattleDamage(iDam, pkAttacker->GetLevel(), pkVictim->GetLevel());
}

int CalcArrowDamage(LPCHARACTER pkAttacker, LPCHARACTER pkVictim, LPITEM pkBow, LPITEM pkArrow, bool bIgnoreDefense)
{
	if (!pkAttacker || !pkVictim)
		return 0;

	if (!pkBow || pkBow->GetType() != ITEM_WEAPON || pkBow->GetSubType() != WEAPON_BOW)
		return 0;

	if (!pkArrow)
		return 0;

	int iDist = (int)(DISTANCE_SQRT(pkAttacker->GetX() - pkVictim->GetX(), pkAttacker->GetY() - pkVictim->GetY()));
	//int iGap = (iDist / 100) - 5 - pkBow->GetValue(5) - pkAttacker->GetPoint(POINT_BOW_DISTANCE);
	int iGap = (iDist / 100) - 5 - pkAttacker->GetPoint(POINT_BOW_DISTANCE);
	int iPercent = 100 - (iGap * 5);

#if defined(__QUIVER_SYSTEM__)
	if (pkArrow->GetSubType() == WEAPON_QUIVER)
		iPercent = 100;
#endif

	if (iPercent <= 0)
		return 0;
	else if (iPercent > 100)
		iPercent = 100;

	int iDam = 0;

	float fAR = CalcAttackRating(pkAttacker, pkVictim, false);
	iDam = number(pkBow->GetValue(3), pkBow->GetValue(4)) * 2 + pkArrow->GetValue(3);
	int iAtk;

	// level must be ignored when multiply by fAR, so subtract it before calculation.
	iAtk = pkAttacker->GetPoint(POINT_ATT_GRADE) + iDam - (pkAttacker->GetLevel() * 2);
	iAtk = (int)(iAtk * fAR);
	iAtk += pkAttacker->GetLevel() * 2; // and add again

	// Refine Grade
	iAtk += pkBow->GetValue(5) * 2;

	iAtk += pkAttacker->GetPoint(POINT_PARTY_ATTACKER_BONUS);
	iAtk = (int)(iAtk * (100 + (pkAttacker->GetPoint(POINT_ATT_BONUS) + pkAttacker->GetPoint(POINT_MELEE_MAGIC_ATT_BONUS_PER))) / 100);

	iAtk = CalcAttBonus(pkAttacker, pkVictim, iAtk);

	int iDef = 0;

	if (!bIgnoreDefense)
		iDef = (pkVictim->GetPoint(POINT_DEF_GRADE) * (100 + pkAttacker->GetPoint(POINT_DEF_BONUS)) / 100);

	if (pkAttacker->IsNPC())
		iAtk = (int)(iAtk * pkAttacker->GetMobDamageMultiply());

	iDam = MAX(0, iAtk - iDef);

	int iPureDam = iDam;

	iPureDam = (iPureDam * iPercent) / 100;

	if (test_server)
	{
		pkAttacker->ChatPacket(CHAT_TYPE_INFO, "ARROW %s -> %s, DAM %d DIST %d GAP %d %% %d",
			pkAttacker->GetName(),
			pkVictim->GetName(),
			iPureDam,
			iDist, iGap, iPercent);
	}

	return iPureDam;
	//return iDam;
}

void NormalAttackAffect(LPCHARACTER pkAttacker, LPCHARACTER pkVictim)
{
	if (!pkAttacker || !pkVictim)
		return;

	if (pkAttacker->GetPoint(POINT_POISON_PCT) && !pkVictim->IsAffectFlag(AFF_POISON))
	{
#if defined(__CONQUEROR_LEVEL__)
		BYTE bPoisonPct = pkAttacker->GetPoint(POINT_POISON_PCT);
		if (pkAttacker->GetSungMaWill(POINT_SUNGMA_IMMUNE) > pkAttacker->GetPoint(POINT_SUNGMA_IMMUNE))
			bPoisonPct /= 2;

		if (number(1, 100) <= bPoisonPct)
			pkVictim->AttackedByPoison(pkAttacker);
#else
		if (number(1, 100) <= pkAttacker->GetPoint(POINT_POISON_PCT))
			pkVictim->AttackedByPoison(pkAttacker);
#endif
	}

	if (pkAttacker->GetPoint(POINT_BLEEDING_PCT) && !pkVictim->IsAffectFlag(AFF_BLEEDING))
	{
#if defined(__CONQUEROR_LEVEL__)
		BYTE bBleedPct = pkAttacker->GetPoint(POINT_BLEEDING_PCT);
		if (pkAttacker->GetSungMaWill(POINT_SUNGMA_IMMUNE) > pkAttacker->GetPoint(POINT_SUNGMA_IMMUNE))
			bBleedPct /= 2;

		if (number(1, 100) <= bBleedPct)
			pkVictim->AttackedByBleeding(pkAttacker);
#else
		if (number(1, 100) <= pkAttacker->GetPoint(POINT_BLEEDING_PCT))
			pkVictim->AttackedByBleeding(pkAttacker);
#endif
	}

	int iStunDuration = 2;
	if (pkAttacker->IsPC() && !pkVictim->IsPC())
		iStunDuration = 4;

	AttackAffect(pkAttacker, pkVictim, POINT_STUN_PCT, IMMUNE_STUN, AFFECT_STUN, POINT_NONE, 0, AFF_STUN, iStunDuration, "STUN");
	AttackAffect(pkAttacker, pkVictim, POINT_SLOW_PCT, IMMUNE_SLOW, AFFECT_SLOW, POINT_MOV_SPEED, -30, AFF_SLOW, 20, "SLOW");
}

int battle_hit(LPCHARACTER pkAttacker, LPCHARACTER pkVictim, int& iRetDam)
{
	if (!pkAttacker || !pkVictim)
		return 0;

	if (pkAttacker->IsPC())
	{
		const bool bAttacking = (get_dword_time() - pkAttacker->GetLastAttackTime()) < pkAttacker->IsRiding() ? 800 : 750;

		if (!bAttacking)
			return BATTLE_NONE;

		// if (test_server&&pkAttacker->IsPC())
			// pkAttacker->ChatPacket(CHAT_TYPE_INFO, "Melee Attack: %d", get_dword_time() - pkAttacker->GetLastAttackTime());

		if (!battle_distance_valid(pkAttacker, pkVictim))
			return BATTLE_NONE;
	}

	//PROF_UNIT puHit("Hit");
	if (test_server)
		sys_log(0, "battle_hit : [%s] attack to [%s] : dam :%d type :%d", pkAttacker->GetName(), pkVictim->GetName(), iRetDam);

	int iDam = CalcMeleeDamage(pkAttacker, pkVictim);

	if (iDam <= 0)
		return (BATTLE_DAMAGE);

	NormalAttackAffect(pkAttacker, pkVictim);

	//iDam = iDam * (100 - pkVictim->GetPoint(POINT_RESIST)) / 100;

#if defined(__ELEMENT_SYSTEM__)
	if (pkAttacker->IsPC() && pkVictim->IsNPC())
	{
		if (pkVictim->GetMobElement(MOB_ELEMENT_ELECT) || (pkVictim->GetPoint(POINT_RESIST_ELEC) != 0))
		{
			int iPCAttElec = 0;
#if defined(__REFINE_ELEMENT_SYSTEM__)
			iPCAttElec += pkAttacker->GetPoint(POINT_ENCHANT_ELECT);
#endif
#if defined(__ATTR_6TH_7TH__)
			// Power of Lightning(+x% of total value)
			if (pkAttacker->GetPoint(POINT_ENCHANT_PER_ELECT) > 0)
				iPCAttElec = iPCAttElec + (iPCAttElec * pkAttacker->GetPoint(POINT_ENCHANT_PER_ELECT)) / 100;
#endif
			const int iVictimResistElec = pkVictim->GetPoint(POINT_RESIST_ELEC);
			const int iDamageElec = iPCAttElec - ((iPCAttElec > 0) ? iVictimResistElec : 0);
			iDam = iDam * (100 + (iDamageElec / 2)) / 100;
		}

		if (pkVictim->GetMobElement(MOB_ELEMENT_FIRE) || (pkVictim->GetPoint(POINT_RESIST_FIRE) != 0))
		{
			int iPCAttFire = 0;
#if defined(__REFINE_ELEMENT_SYSTEM__)
			iPCAttFire += pkAttacker->GetPoint(POINT_ENCHANT_FIRE);
#endif
#if defined(__ATTR_6TH_7TH__)
			// Power of Fire (+x% of total value)
			if (pkAttacker->GetPoint(POINT_ENCHANT_PER_FIRE) > 0)
				iPCAttFire = iPCAttFire + (iPCAttFire * pkAttacker->GetPoint(POINT_ENCHANT_PER_FIRE)) / 100;
#endif
			const int iVictimResistFire = pkVictim->GetPoint(POINT_RESIST_FIRE);
			const int iDamageFire = iPCAttFire - ((iPCAttFire > 0) ? iVictimResistFire : 0);
			iDam = iDam * (100 + (iDamageFire / 2)) / 100;
		}

		if (pkVictim->GetMobElement(MOB_ELEMENT_ICE) || (pkVictim->GetPoint(POINT_RESIST_ICE) != 0))
		{
			int iPCAttIce = 0;
#if defined(__REFINE_ELEMENT_SYSTEM__)
			iPCAttIce += pkAttacker->GetPoint(POINT_ENCHANT_ICE);
#endif
#if defined(__ATTR_6TH_7TH__)
			// Power of Ice (+x% of total value)
			if (pkAttacker->GetPoint(POINT_ENCHANT_PER_ICE) > 0)
				iPCAttIce = iPCAttIce + (iPCAttIce * pkAttacker->GetPoint(POINT_ENCHANT_PER_ICE)) / 100;
#endif
			const int iVictimResistIce = pkVictim->GetPoint(POINT_RESIST_ICE);
			const int iDamageIce = iPCAttIce - ((iPCAttIce > 0) ? iVictimResistIce : 0);
			iDam = iDam * (100 + (iDamageIce / 2)) / 100;
		}

		if (pkVictim->GetMobElement(MOB_ELEMENT_WIND) || (pkVictim->GetPoint(POINT_RESIST_WIND) != 0))
		{
			int iPCAttWind = 0;
#if defined(__REFINE_ELEMENT_SYSTEM__)
			iPCAttWind += pkAttacker->GetPoint(POINT_ENCHANT_WIND);
#endif
#if defined(__ATTR_6TH_7TH__)
			// Power of Wind (+x% of total value)
			if (pkAttacker->GetPoint(POINT_ENCHANT_PER_WIND) > 0)
				iPCAttWind = iPCAttWind + (iPCAttWind * pkAttacker->GetPoint(POINT_ENCHANT_PER_WIND)) / 100;
#endif
			const int iVictimResistWind = pkVictim->GetPoint(POINT_RESIST_WIND);
			const int iDamageWind = iPCAttWind - ((iPCAttWind > 0) ? iVictimResistWind : 0);
			iDam = iDam * (100 + (iDamageWind / 2)) / 100;
		}

		if (pkVictim->GetMobElement(MOB_ELEMENT_EARTH) || (pkVictim->GetPoint(POINT_RESIST_EARTH) != 0))
		{
			int iPCAttEarth = 0;
#if defined(__REFINE_ELEMENT_SYSTEM__)
			iPCAttEarth += pkAttacker->GetPoint(POINT_ENCHANT_EARTH);
#endif
#if defined(__ATTR_6TH_7TH__)
			// Power of Earth (+x% of total value)
			if (pkAttacker->GetPoint(POINT_ENCHANT_PER_EARTH) > 0)
				iPCAttEarth = iPCAttEarth + (iPCAttEarth * pkAttacker->GetPoint(POINT_ENCHANT_PER_EARTH)) / 100;
#endif
			const int iVictimResistEarth = pkVictim->GetPoint(POINT_RESIST_EARTH);
			const int iDamageEarth = iPCAttEarth - ((iPCAttEarth > 0) ? iVictimResistEarth : 0);
			iDam = iDam * (100 + (iDamageEarth / 2)) / 100;
		}

		if (pkVictim->GetMobElement(MOB_ELEMENT_DARK) || (pkVictim->GetPoint(POINT_RESIST_DARK) != 0))
		{
			int iPCAttDark = 0;
#if defined(__REFINE_ELEMENT_SYSTEM__)
			iPCAttDark += pkAttacker->GetPoint(POINT_ENCHANT_DARK);
#endif
#if defined(__ATTR_6TH_7TH__)
			// Power of Darkness (+x% of total value)
			if (pkAttacker->GetPoint(POINT_ENCHANT_PER_DARK) > 0)
				iPCAttDark = iPCAttDark + (iPCAttDark * pkAttacker->GetPoint(POINT_ENCHANT_PER_DARK)) / 100;
#endif
			const int iVictimResistDark = pkVictim->GetPoint(POINT_RESIST_DARK);
			const int iDamageDark = iPCAttDark - ((iPCAttDark > 0) ? iVictimResistDark : 0);
			iDam = iDam * (100 + (iDamageDark / 2)) / 100;
		}
	}
#endif

	const CItem* pkWeapon = pkAttacker->GetWear(WEAR_WEAPON);
	if (pkWeapon)
	{
		switch (pkWeapon->GetSubType())
		{
		case WEAPON_SWORD:
		{
			int iResistSword = pkVictim->GetPoint(POINT_RESIST_SWORD);
#if defined(__PENDANT_SYSTEM__)
			iResistSword -= pkAttacker->GetPoint(POINT_ATTBONUS_SWORD);
#endif
			iDam = iDam * (100 - iResistSword) / 100;
		}
		break;

		case WEAPON_TWO_HANDED:
		{
			int iResistTwoHand = pkVictim->GetPoint(POINT_RESIST_TWOHAND);
#if defined(__PENDANT_SYSTEM__)
			iResistTwoHand -= pkAttacker->GetPoint(POINT_ATTBONUS_TWOHAND);
#endif
			iDam = iDam * (100 - iResistTwoHand) / 100;
		}
		break;

		case WEAPON_DAGGER:
		{
			int iResistDagger = pkVictim->GetPoint(POINT_RESIST_DAGGER);
#if defined(__PENDANT_SYSTEM__)
			iResistDagger -= pkAttacker->GetPoint(POINT_ATTBONUS_DAGGER);
#endif
			iDam = iDam * (100 - iResistDagger) / 100;
		}
		break;

		case WEAPON_BELL:
		{
			int iResistBell = pkVictim->GetPoint(POINT_RESIST_BELL);
#if defined(__PENDANT_SYSTEM__)
			iResistBell -= pkAttacker->GetPoint(POINT_ATTBONUS_BELL);
#endif
			iDam = iDam * (100 - iResistBell) / 100;
		}
		break;

		case WEAPON_FAN:
		{
			int iResistFan = pkVictim->GetPoint(POINT_RESIST_FAN);
#if defined(__PENDANT_SYSTEM__)
			iResistFan -= pkAttacker->GetPoint(POINT_ATTBONUS_FAN);
#endif
			iDam = iDam * (100 - iResistFan) / 100;
		}
		break;

		case WEAPON_BOW:
		{
			int iResistBow = pkVictim->GetPoint(POINT_RESIST_BOW);
#if defined(__PENDANT_SYSTEM__)
			iResistBow -= pkAttacker->GetPoint(POINT_ATTBONUS_BOW);
#endif
			iDam = iDam * (100 - iResistBow) / 100;
		}
		break;

		case WEAPON_CLAW:
		{
			int iResistClaw = pkVictim->GetPoint(POINT_RESIST_CLAW);
#if defined(__PENDANT_SYSTEM__)
			iResistClaw -= pkAttacker->GetPoint(POINT_ATTBONUS_CLAW);
#endif
			iDam = iDam * (100 - iResistClaw) / 100;
		}
		break;

		default:
			break;
		}
	}
	else
	{
		if (pkAttacker->IsPC())
			iDam = iDam * (100 - pkVictim->GetPoint(POINT_RESIST_FIST)) / 100;
	}

	float attMul = pkAttacker->GetAttMul();
	float tempIDam = iDam;
	iDam = attMul * tempIDam + 0.5f;

	iRetDam = iDam;

	//PROF_UNIT puDam("Dam");
	if (pkVictim->Damage(pkAttacker, iDam, EDamageType::DAMAGE_TYPE_NORMAL))
		return (BATTLE_DEAD);

	return (BATTLE_DAMAGE);
}

DWORD GET_ATTACK_SPEED(LPCHARACTER ch)
{
	if (NULL == ch)
		return 1000;

	LPITEM item = ch->GetWear(WEAR_WEAPON);
	DWORD default_bonus = SPEEDHACK_LIMIT_BONUS * 3;
	DWORD riding_bonus = 0;

	if (ch->IsRiding())
	{
		riding_bonus = 50;
	}

	DWORD ani_speed = ani_attack_speed(ch);
	DWORD real_speed = (ani_speed * 100) / (default_bonus + ch->GetPoint(POINT_ATT_SPEED) + riding_bonus);

	if (item && item->GetSubType() == WEAPON_DAGGER)
		real_speed /= 2;
	else if (item && item->GetSubType() == WEAPON_CLAW)
		real_speed /= 2;

	return real_speed;
}

void SET_ATTACK_TIME(LPCHARACTER ch, LPCHARACTER victim, DWORD current_time)
{
	if (NULL == ch || NULL == victim)
		return;

	if (!ch->IsPC())
		return;

	ch->m_kAttackLog.dwVID = victim->GetVID();
	ch->m_kAttackLog.dwTime = current_time;
}

void SET_ATTACKED_TIME(LPCHARACTER ch, LPCHARACTER victim, DWORD current_time)
{
	if (NULL == ch || NULL == victim)
		return;

	if (!ch->IsPC())
		return;

	victim->m_AttackedLog.dwPID = ch->GetPlayerID();
	victim->m_AttackedLog.dwAttackedTime = current_time;
}

bool IS_SPEED_HACK(LPCHARACTER ch, LPCHARACTER victim, DWORD current_time)
{
	if (!gHackCheckEnable)
		return false;

	if (ch->m_kAttackLog.dwVID == victim->GetVID())
	{
		if (current_time - ch->m_kAttackLog.dwTime < GET_ATTACK_SPEED(ch))
		{
			INCREASE_SPEED_HACK_COUNT(ch);

			if (test_server)
			{
				sys_log(0, "%s attack hack! time (delta, limit)=(%u, %u) hack_count %d",
					ch->GetName(),
					current_time - ch->m_kAttackLog.dwTime,
					GET_ATTACK_SPEED(ch),
					ch->m_speed_hack_count);

				ch->ChatPacket(CHAT_TYPE_INFO, "%s attack hack! time (delta, limit)=(%u, %u) hack_count %d",
					ch->GetName(),
					current_time - ch->m_kAttackLog.dwTime,
					GET_ATTACK_SPEED(ch),
					ch->m_speed_hack_count);
			}

			SET_ATTACK_TIME(ch, victim, current_time);
			SET_ATTACKED_TIME(ch, victim, current_time);
			return true;
		}
	}

	SET_ATTACK_TIME(ch, victim, current_time);

	if (victim->m_AttackedLog.dwPID == ch->GetPlayerID())
	{
		if (current_time - victim->m_AttackedLog.dwAttackedTime < GET_ATTACK_SPEED(ch))
		{
			INCREASE_SPEED_HACK_COUNT(ch);

			if (test_server)
			{
				sys_log(0, "%s Attack Speed HACK! time (delta, limit)=(%u, %u), hack_count = %d",
					ch->GetName(),
					current_time - victim->m_AttackedLog.dwAttackedTime,
					GET_ATTACK_SPEED(ch),
					ch->m_speed_hack_count);

				ch->ChatPacket(CHAT_TYPE_INFO, "Attack Speed Hack(%s), (delta, limit)=(%u, %u)",
					ch->GetName(),
					current_time - victim->m_AttackedLog.dwAttackedTime,
					GET_ATTACK_SPEED(ch));
			}

			SET_ATTACKED_TIME(ch, victim, current_time);
			return true;
		}
	}

	SET_ATTACKED_TIME(ch, victim, current_time);
	return false;
}
