#include "stdafx.h"
#if defined(__TREASURE_HUNT__)

#include "questlua.h"
#include "questmanager.h"
#include "treasure_hunt_manager.h"
#include "char.h"

namespace quest
{
	int treasure_hunt_begin_buff_phase(lua_State* L)
	{
		LPCHARACTER ch = CQuestManager::instance().GetCurrentCharacterPtr();
		if (ch)
			CTreasureHuntManager::instance().BeginBuffPhase(ch);
		return 0;
	}

	int treasure_hunt_begin_escort_phase(lua_State* L)
	{
		LPCHARACTER ch = CQuestManager::instance().GetCurrentCharacterPtr();
		if (ch)
			CTreasureHuntManager::instance().BeginEscortPhase(ch);
		return 0;
	}

	int treasure_hunt_apply_goblin_buff(lua_State* L)
	{
		if (!lua_isnumber(L, 1))
		{
			lua_pushnumber(L, TREASURE_HUNT_BUFF_INVALID);
			return 1;
		}

		LPCHARACTER ch = CQuestManager::instance().GetCurrentCharacterPtr();
		if (!ch)
		{
			lua_pushnumber(L, TREASURE_HUNT_BUFF_INVALID);
			return 1;
		}

		const int iResult = CTreasureHuntManager::instance().ApplyGoblinBuff(
			ch, static_cast<BYTE>(lua_tonumber(L, 1)));
		lua_pushnumber(L, iResult);
		return 1;
	}

	int treasure_hunt_has_goblin_buff(lua_State* L)
	{
		if (!lua_isnumber(L, 1))
		{
			lua_pushboolean(L, 0);
			return 1;
		}

		LPCHARACTER ch = CQuestManager::instance().GetCurrentCharacterPtr();
		if (!ch)
		{
			lua_pushboolean(L, 0);
			return 1;
		}

		lua_pushboolean(L, CTreasureHuntManager::instance().HasGoblinBuff(
			ch, static_cast<BYTE>(lua_tonumber(L, 1))) ? 1 : 0);
		return 1;
	}

	int treasure_hunt_get_goblin_buff_mask(lua_State* L)
	{
		LPCHARACTER ch = CQuestManager::instance().GetCurrentCharacterPtr();
		if (!ch)
		{
			lua_pushnumber(L, 0);
			return 1;
		}

		lua_pushnumber(L, CTreasureHuntManager::instance().GetGoblinBuffMask(ch));
		return 1;
	}

	int treasure_hunt_is_chest_correct(lua_State* L)
	{
		LPCHARACTER ch = CQuestManager::instance().GetCurrentCharacterPtr();
		if (!ch)
		{
			lua_pushboolean(L, 0);
			return 1;
		}

		lua_pushboolean(L, CTreasureHuntManager::instance().IsChestCorrect(ch) ? 1 : 0);
		return 1;
	}

	int treasure_hunt_confirm_chest_fail(lua_State* L)
	{
		LPCHARACTER ch = CQuestManager::instance().GetCurrentCharacterPtr();
		if (ch)
			CTreasureHuntManager::instance().OnChestFailConfirm(ch);
		return 0;
	}

	int treasure_hunt_confirm_chest_success(lua_State* L)
	{
		LPCHARACTER ch = CQuestManager::instance().GetCurrentCharacterPtr();
		if (ch)
			CTreasureHuntManager::instance().OnChestSuccessConfirm(ch);
		return 0;
	}

	int treasure_hunt_claim_chest_reward(lua_State* L)
	{
		LPCHARACTER ch = CQuestManager::instance().GetCurrentCharacterPtr();
		if (!ch)
		{
			lua_pushnumber(L, 0);
			return 1;
		}

		lua_pushnumber(L, CTreasureHuntManager::instance().ClaimChestReward(ch));
		return 1;
	}

	int treasure_hunt_finish_dungeon_success(lua_State* L)
	{
		LPCHARACTER ch = CQuestManager::instance().GetCurrentCharacterPtr();
		if (ch)
			CTreasureHuntManager::instance().FinishDungeonSuccess(ch);
		return 0;
	}

	int treasure_hunt_get_protection_count(lua_State* L)
	{
		LPCHARACTER ch = CQuestManager::instance().GetCurrentCharacterPtr();
		if (!ch)
		{
			lua_pushnumber(L, 0);
			return 1;
		}

		lua_pushnumber(L, CTreasureHuntManager::instance().GetProtectionCount(ch));
		return 1;
	}

	int treasure_hunt_get_goblin_key_count(lua_State* L)
	{
		LPCHARACTER ch = CQuestManager::instance().GetCurrentCharacterPtr();
		if (!ch)
		{
			lua_pushnumber(L, 0);
			return 1;
		}

		lua_pushnumber(L, CTreasureHuntManager::instance().GetGoblinKeyCount(ch));
		return 1;
	}

	void RegisterTreasureHuntFunctionTable()
	{
		luaL_reg functions[] =
		{
			{ "begin_buff_phase", treasure_hunt_begin_buff_phase },
			{ "begin_escort_phase", treasure_hunt_begin_escort_phase },
			{ "apply_goblin_buff", treasure_hunt_apply_goblin_buff },
			{ "has_goblin_buff", treasure_hunt_has_goblin_buff },
			{ "get_goblin_buff_mask", treasure_hunt_get_goblin_buff_mask },
			{ "is_chest_correct", treasure_hunt_is_chest_correct },
			{ "confirm_chest_fail", treasure_hunt_confirm_chest_fail },
			{ "confirm_chest_success", treasure_hunt_confirm_chest_success },
			{ "claim_chest_reward", treasure_hunt_claim_chest_reward },
			{ "finish_dungeon_success", treasure_hunt_finish_dungeon_success },
			{ "get_protection_count", treasure_hunt_get_protection_count },
			{ "get_goblin_key_count", treasure_hunt_get_goblin_key_count },
			{ NULL, NULL }
		};

		CQuestManager::instance().AddLuaFunctionTable("treasure_hunt", functions);
	}
}

#endif
