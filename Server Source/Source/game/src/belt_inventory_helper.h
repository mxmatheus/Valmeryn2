#ifndef __INC_BELT_INVENTORY_HELPER_H__
#define __INC_BELT_INVENTORY_HELPER_H__

#include "char.h"
#include "item.h"

class CBeltInventoryHelper
{
public:
	typedef BYTE TGradeUnit;

	static TGradeUnit GetBeltGradeByRefineLevel(int level)
	{
		static TGradeUnit beltGradeByLevelTable[] =
		{
			0, // +0
			1, // +1
			1, // +2
			2, // +3
			2, // +4,
			3, // +5
			4, // +6,
			5, // +7,
			6, // +8,
			7, // +9
		};

		int countOf = _countof(beltGradeByLevelTable);
		if (level >= countOf)
		{
			sys_err("CBeltInventoryHelper::GetBeltGradeByRefineLevel - Overflow level (%d", level);
			return 0;
		}

		return beltGradeByLevelTable[level];
	}

	static const TGradeUnit* GetAvailableRuleTableByGrade()
	{
#if defined(__BELT_INVENTORY_RENEWAL__)
		static TGradeUnit availableRuleByGrade[BELT_INVENTORY_SLOT_COUNT] = {
			1, 2, 4, 6, 8, 10,
			3, 3, 4, 6, 8, 10,
			5, 5, 5, 6, 8, 10,
			7, 7, 7, 7, 8, 10,
			9, 9, 9, 9, 9, 10,
			11, 11, 11, 11, 11, 11,
		};
#else
		static TGradeUnit availableRuleByGrade[BELT_INVENTORY_SLOT_COUNT] = {
			1, 2, 4, 6,
			3, 3, 4, 6,
			5, 5, 5, 6,
			7, 7, 7, 7
		};
#endif

		return availableRuleByGrade;
	}

	static bool IsAvailableCell(WORD cell, int beltGrade /* int beltLevel */)
	{
		//const TGradeUnit beltGrade = GetBeltGradeByRefineLevel(beltLevel);
		const TGradeUnit* ruleTable = GetAvailableRuleTableByGrade();

		return ruleTable[cell] <= beltGrade;
	}

	static bool IsExistItemInBeltInventory(LPCHARACTER pc)
	{
		for (WORD i = BELT_INVENTORY_SLOT_START; i < BELT_INVENTORY_SLOT_END; ++i)
		{
			LPITEM beltInventoryItem = pc->GetInventoryItem(i);

			if (NULL != beltInventoryItem)
				return true;
		}

		return false;
	}

	static int GetItemCount(LPCHARACTER pc)
	{
		DWORD count = 0;
		for (WORD i = BELT_INVENTORY_SLOT_START; i < BELT_INVENTORY_SLOT_END; ++i)
		{
			LPITEM beltInventoryItem = pc->GetInventoryItem(i);
			if (beltInventoryItem)
				count++;
		}
		return count;
	}

	static bool ClearBelt(LPCHARACTER pc)
	{
		int EmptySlotCount = pc->GetEmptyInventoryCount(1);
		int BeltItemCount = GetItemCount(pc);

		if (EmptySlotCount - 1 < BeltItemCount)
		{
			pc->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("NOT_ENOUGH_SPACE_FOR_BELT_ITEMS"));
			return false;
		}

		for (WORD i = BELT_INVENTORY_SLOT_START; i < BELT_INVENTORY_SLOT_END; ++i)
		{
			LPITEM beltInventoryItem = pc->GetInventoryItem(i);

			if (NULL != beltInventoryItem)
			{
				int NewPos = pc->GetEmptyInventory(1);
				if (NewPos != -1)
				{
					beltInventoryItem->RemoveFromCharacter();
					beltInventoryItem->AddToCharacter(pc, TItemPos(INVENTORY, NewPos));
				}
				else
				{
					pc->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("NOT_ENOUGH_SPACE_FOR_BELT_ITEMS"));
					return false;
				}
			}
		}
		return true;
	}

	static bool CanMoveIntoBeltInventory(LPITEM item)
	{
#if defined(__BELT_INVENTORY_RENEWAL__)
		if (item->GetType() == ITEM_BELT && item->IsEquipped())
			return false;

		return true;
#else
		if (item->GetType() == ITEM_BLEND)
			return true;

		if (item->GetType() == ITEM_USE)
		{
			switch (item->GetSubType())
			{
			case USE_POTION:
			case USE_POTION_NODELAY:
			case USE_ABILITY_UP:
			case USE_AFFECT:
			case USE_BAIT:
			case USE_TALISMAN:
			case USE_SPECIAL:
				return true;
				break;
			}
		}

		return false;
#endif
	}
};

#endif // __INC_BELT_INVENTORY_HELPER_H__
