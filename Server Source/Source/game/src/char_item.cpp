#include "stdafx.h"
#if defined(__TREASURE_HUNT__)
#include "treasure_hunt_manager.h"
#endif

#include <stack>

#include "utils.h"
#include "config.h"
#include "char.h"
#include "char_manager.h"
#include "item_manager.h"
#include "desc.h"
#include "desc_client.h"
#include "desc_manager.h"
#include "packet.h"
#include "affect.h"
#include "skill.h"
#include "start_position.h"
#include "mob_manager.h"
#include "db.h"
#include "log.h"
#include "vector.h"
#include "buffer_manager.h"
#include "questmanager.h"
#include "fishing.h"
#include "party.h"
#include "dungeon.h"
#include "refine.h"
#include "unique_item.h"
#include "war_map.h"
#include "xmas_event.h"
#include "marriage.h"
#include "monarch.h"
#include "polymorph.h"
#include "blend_item.h"
#include "castle.h"
#include "BattleArena.h"
#include "arena.h"
#include "dev_log.h"
#include "pcbang.h"
#include "threeway_war.h"

#include "safebox.h"
#include "shop.h"

#include "../../common/VnumHelper.h"
#ifdef ENABLE_SWITCHBOT
#include "new_switchbot.h"
#endif

#include "DragonSoul.h"
#include "buff_on_attributes.h"
#include "belt_inventory_helper.h"

#if defined(__GUILD_DRAGONLAIR__)
#	include "MeleyLair.h"
#endif

#if defined(__EXPRESSING_EMOTIONS__)
#	include <random>
#endif

#if defined(__LOOT_FILTER_SYSTEM__)
#	include "loot_filter.h"
#endif

#if defined(__GROWTH_PET_SYSTEM__)
#	include "GrowthPetSystem.h"
#endif

const int ITEM_BROKEN_METIN_VNUM = 28960;

// CHANGE_ITEM_ATTRIBUTES
const DWORD CHARACTER::msc_dwDefaultChangeItemAttrCycle = 10;
const char CHARACTER::msc_szLastChangeItemAttrFlag[] = "Item.LastChangeItemAttr";
const char CHARACTER::msc_szChangeItemAttrCycleFlag[] = "change_itemattr_cycle";
// END_OF_CHANGE_ITEM_ATTRIBUTES
const WORD g_aBuffOnAttrPoints[] = { POINT_ENERGY, POINT_COSTUME_ATTR_BONUS };

struct FFindStone
{
	std::map<DWORD, LPCHARACTER> m_mapStone;

	void operator()(LPENTITY pEnt)
	{
		if (pEnt->IsType(ENTITY_CHARACTER))
		{
			LPCHARACTER pChar = (LPCHARACTER)pEnt;

			if (pChar->IsStone())
			{
				m_mapStone[(DWORD)pChar->GetVID()] = pChar;
			}
		}
	}
};

// Find Mob Vnum
struct FFindMobVnum
{
	DWORD dwMobVnum;
	FFindMobVnum(DWORD dwMobVnum) : dwMobVnum(dwMobVnum)
	{}

	std::map<DWORD, LPCHARACTER> m_mapVID;
	void operator()(LPENTITY pEnt)
	{
		if (pEnt && pEnt->IsType(ENTITY_CHARACTER))
		{
			LPCHARACTER pChar = dynamic_cast<LPCHARACTER>(pEnt);

			if (pChar && pChar->GetRaceNum() == dwMobVnum)
			{
				m_mapVID[(DWORD)pChar->GetVID()] = pChar;
			}
		}
	}
};

// Changed like GameForge
bool IS_SUMMON_ITEM(LPITEM item, int map_index)
{
	if (item->GetVnum() == ITEM_MARRIAGE_RING)
		return true;

	switch (item->GetType())
	{
	case ITEM_QUEST:
	{
		if (item->GetSubType() == QUEST_WARP)
		{
			if (item->GetSpecialGroup() == UNIQUE_GROUP_WARP_RING)
			{
				switch (map_index)
				{
				case 72:
					return false;
				default:
					return true;
				}
			}
			return true;
		}
	}
	break;
	case ITEM_USE:
	{
		if (item->GetSubType() == USE_TALISMAN)
			return true;
	}
	break;
	}

	return false;
}

bool IS_MONKEY_DUNGEON(int map_index)
{
	switch (map_index)
	{
	case 5:
	case 25:
	case 45:
	case 108:
	case 109:
		return true;
	}

	return false;
}

bool IS_MAZE_DUNGEON(int map_index)
{
	switch (map_index)
	{
	case 382:
	case 383:
	case 384:
		return true;
	}

	return false;
}

bool IS_SUMMONABLE_ZONE(int map_index)
{
	if (IS_MONKEY_DUNGEON(map_index))
		return false;

	if (IS_MAZE_DUNGEON(map_index))
		return false;

	if (IS_CASTLE_MAP(map_index))
		return false;

	switch (map_index)
	{
	case 66:
	case 71:
	case 72:
	case 73:
	case 193:
#if 0
	case 184:
	case 185:
	case 186:
	case 187:
	case 188:
	case 189:
#endif
	// case 206:
	case 216:
	case 217:
	case 208:

	case 113: // OX Event
		return false;
	}

	if (CBattleArena::IsBattleArenaMap(map_index)) return false;

	if (map_index > 10000) return false;

	return true;
}

bool IS_BOTARYABLE_ZONE(int nMapIndex)
{
	if (LC_IsYMIR() == false && LC_IsKorea() == false) return true;

	switch (nMapIndex)
	{
	case 1:
	case 3:
	case 21:
	case 23:
	case 41:
	case 43:
		return true;
	}

	return false;
}

// item socket
static bool FN_check_item_socket(LPITEM item)
{
	for (int i = 0; i < ITEM_SOCKET_MAX_NUM; ++i)
	{
		if (item->GetSocket(i) != item->GetProto()->alSockets[i])
			return false;
	}

	return true;
}

// item socket
static void FN_copy_item_socket(LPITEM dest, LPITEM src)
{
	for (int i = 0; i < ITEM_SOCKET_MAX_NUM; ++i)
	{
		dest->SetSocket(i, src->GetSocket(i));
	}
}

// Little Fix About AutoGiveItem
static bool FN_compare_item_socket(const LPITEM pkItemSrc, const LPITEM pkItemDest)
{
	if (!pkItemSrc || !pkItemDest)
		return false;

	return memcmp(pkItemSrc->GetSockets(), pkItemDest->GetSockets(), sizeof(long) * ITEM_SOCKET_MAX_NUM) == 0;
}

static bool FN_check_item_sex(LPCHARACTER ch, LPITEM item)
{
	if (IS_SET(item->GetAntiFlag(), ITEM_ANTIFLAG_MALE))
	{
		if (SEX_MALE == GET_SEX(ch))
			return false;
	}

	if (IS_SET(item->GetAntiFlag(), ITEM_ANTIFLAG_FEMALE))
	{
		if (SEX_FEMALE == GET_SEX(ch))
			return false;
	}

	return true;
}

/////////////////////////////////////////////////////////////////////////////
// ITEM HANDLING
/////////////////////////////////////////////////////////////////////////////
bool CHARACTER::CanHandleItem(bool bSkipCheckRefine, bool bSkipObserver)
{
	if (!bSkipObserver)
		if (m_bIsObserver)
			return false;

	if (GetMyShop())
		return false;

	if (!bSkipCheckRefine)
		if (IsUnderRefine())
			return false;

	if (IsCubeOpen() || NULL != DragonSoul_RefineWindow_GetOpener())
		return false;

#if defined(__CHANGE_LOOK_SYSTEM__)
	if (GetChangeLook())
		return false;
#endif

#if defined(__MAILBOX__)
	if (GetMailBox())
		return false;
#endif

	if (IsWarping())
		return false;

#if defined(__ACCE_COSTUME_SYSTEM__)
	if ((m_bAcceCombination) || (m_bAcceAbsorption))
		return false;
#endif

#if defined(__AURA_COSTUME_SYSTEM__)
	if (IsAuraRefineWindowOpen() || NULL != GetAuraRefineWindowOpener())
		return false;
#endif

#if defined(__GROWTH_PET_SYSTEM__)
	if (IsGrowthPetDetermineWindow())
		return false;

	if (IsGrowthPetPremiumFeedWindow())
		return false;
#endif

#if defined(__LUCKY_BOX__)
	if (IsLuckyBoxOpen())
		return false;
#endif

	return true;
}

LPITEM CHARACTER::GetInventoryItem(WORD wCell) const
{
	return GetItem(TItemPos(INVENTORY, wCell));
}

#if defined(__SPECIAL_INVENTORY_SYSTEM__)
LPITEM CHARACTER::GetSkillBookInventoryItem(WORD wCell) const
{
	return GetItem(TItemPos(INVENTORY, wCell));
}

LPITEM CHARACTER::GetUpgradeItemsInventoryItem(WORD wCell) const
{
	return GetItem(TItemPos(INVENTORY, wCell));
}

LPITEM CHARACTER::GetStoneInventoryItem(WORD wCell) const
{
	return GetItem(TItemPos(INVENTORY, wCell));
}

LPITEM CHARACTER::GetGiftBoxInventoryItem(WORD wCell) const
{
	return GetItem(TItemPos(INVENTORY, wCell));
}
#endif

LPITEM CHARACTER::GetDragonSoulItem(const WORD& wCell) const
{
	return GetItem(TItemPos(DRAGON_SOUL_INVENTORY, wCell));
}

#if defined(__GROWTH_PET_SYSTEM__)
LPITEM CHARACTER::GetInventoryFeedItem(uint16_t wCell) const
{
	return GetItem(TItemPos(PET_FEED, wCell));
}
#endif

LPITEM CHARACTER::GetItem(TItemPos Cell) const
{
	if (!m_PlayerSlots)
		return nullptr;

	if (!IsValidItemPosition(Cell))
		return NULL;

	WORD wCell = Cell.cell;
	BYTE window_type = Cell.window_type;

	switch (window_type)
	{
	case INVENTORY:
	case EQUIPMENT:
	{
		if (wCell >= INVENTORY_AND_EQUIP_SLOT_MAX)
		{
			sys_err("CHARACTER::GetInventoryItem: invalid item cell %d", wCell);
			return NULL;
		}

		return m_PlayerSlots->pItems[wCell];
	}

	case DRAGON_SOUL_INVENTORY:
	{
		if (wCell >= DRAGON_SOUL_INVENTORY_MAX_NUM)
		{
			sys_err("CHARACTER::GetInventoryItem: invalid DS item cell %d", wCell);
			return NULL;
		}

		return m_PlayerSlots->pDSItems[wCell];
	}

#ifdef ENABLE_SWITCHBOT
	case SWITCHBOT:
		if (wCell >= SWITCHBOT_SLOT_COUNT)
		{
			sys_err("CHARACTER::GetInventoryItem: invalid switchbot item cell %d", wCell);
			return NULL;
		}
		return m_PlayerSlots->pSwitchbotItems[wCell];
#endif

#if defined(__ATTR_6TH_7TH__)
	case NPC_STORAGE:
	{
		if (wCell >= NPC_STORAGE_SLOT_MAX)
		{
			sys_err("CHARACTER::GetItem: invalid NPC_STORAGE item cell %d", wCell);
			return NULL;
		}

		return m_pointsInstant.pAttr67AddItem;
	}
#endif

	default:
		return NULL;
	}

	return NULL;
}

#if defined(__WJ_PICKUP_ITEM_EFFECT__)
void CHARACTER::SetItem(TItemPos Cell, LPITEM pItem, bool isHighLight)
#else
void CHARACTER::SetItem(TItemPos Cell, LPITEM pItem)
#endif
{
	if (!m_PlayerSlots)
		return;

	WORD wCell = Cell.cell;
	BYTE window_type = Cell.window_type;

	if ((unsigned long)((CItem*)pItem) == 0xff || (unsigned long)((CItem*)pItem) == 0xffffffff)
	{
		sys_err("!!! FATAL ERROR !!! item == 0xff (char: %s cell: %u)", GetName(), wCell);
		core_dump();
		return;
	}

	if (pItem && pItem->GetOwner())
	{
		assert(!"GetOwner exist");
		return;
	}

	switch (window_type)
	{
	case INVENTORY:
	case EQUIPMENT:
	{
		if (wCell >= INVENTORY_AND_EQUIP_SLOT_MAX)
		{
			sys_err("CHARACTER::SetItem: invalid item cell %d", wCell);
			return;
		}

		LPITEM pOld = m_PlayerSlots->pItems[wCell];

		if (pOld)
		{
#if defined(__EXTEND_INVEN_SYSTEM__)
			if (wCell < InventorySize())
#else
			if (wCell < INVENTORY_MAX_NUM)
#endif
			{
				for (int i = 0; i < pOld->GetSize(); ++i)
				{
					int p = wCell + (i * 5);

#if defined(__EXTEND_INVEN_SYSTEM__)
					if (p >= InventorySize())
						continue;
#else
					if (p >= INVENTORY_MAX_NUM)
						continue;
#endif

					if (m_PlayerSlots->pItems[p] && m_PlayerSlots->pItems[p] != pOld)
						continue;

					m_PlayerSlots->wItemGrid[p] = 0;
				}
			}
			else
				m_PlayerSlots->wItemGrid[wCell] = 0;
		}

		if (pItem)
		{
#if defined(__EXTEND_INVEN_SYSTEM__)
			if (wCell < InventorySize())
#else
			if (wCell < INVENTORY_MAX_NUM)
#endif
			{
				for (int i = 0; i < pItem->GetSize(); ++i)
				{
					int p = wCell + (i * 5);

#if defined(__EXTEND_INVEN_SYSTEM__)
					if (p >= InventorySize())
						continue;
#else
					if (p >= INVENTORY_MAX_NUM)
						continue;
#endif

					m_PlayerSlots->wItemGrid[p] = wCell + 1;
				}
			}
			else
				m_PlayerSlots->wItemGrid[wCell] = wCell + 1;
		}

		m_PlayerSlots->pItems[wCell] = pItem;
	}
	break;

	case DRAGON_SOUL_INVENTORY:
	{
		LPITEM pOld = m_PlayerSlots->pDSItems[wCell];

		if (pOld)
		{
			if (wCell < DRAGON_SOUL_INVENTORY_MAX_NUM)
			{
				for (int i = 0; i < pOld->GetSize(); ++i)
				{
					int p = wCell + (i * DRAGON_SOUL_BOX_COLUMN_NUM);

					if (p >= DRAGON_SOUL_INVENTORY_MAX_NUM)
						continue;

					if (m_PlayerSlots->pDSItems[p] && m_PlayerSlots->pDSItems[p] != pOld)
						continue;

					m_PlayerSlots->wDSItemGrid[p] = 0;
				}
			}
			else
				m_PlayerSlots->wDSItemGrid[wCell] = 0;
		}

		if (pItem)
		{
			if (wCell >= DRAGON_SOUL_INVENTORY_MAX_NUM)
			{
				sys_err("CHARACTER::SetItem: invalid DS item cell %d", wCell);
				return;
			}

			if (wCell < DRAGON_SOUL_INVENTORY_MAX_NUM)
			{
				for (int i = 0; i < pItem->GetSize(); ++i)
				{
					int p = wCell + (i * DRAGON_SOUL_BOX_COLUMN_NUM);

					if (p >= DRAGON_SOUL_INVENTORY_MAX_NUM)
						continue;

					m_PlayerSlots->wDSItemGrid[p] = wCell + 1;
				}
			}
			else
				m_PlayerSlots->wDSItemGrid[wCell] = wCell + 1;
		}

		m_PlayerSlots->pDSItems[wCell] = pItem;
	}
	break;

#ifdef ENABLE_SWITCHBOT
	case SWITCHBOT:
	{
		LPITEM pOld = m_PlayerSlots->pSwitchbotItems[wCell];
		if (pItem && pOld)
		{
			return;
		}

		if (wCell >= SWITCHBOT_SLOT_COUNT)
		{
			sys_err("CHARACTER::SetItem: invalid switchbot item cell %d", wCell);
			return;
		}

		if (pItem)
		{
			CSwitchbotManager::Instance().RegisterItem(GetPlayerID(), pItem->GetID(), wCell);
		}
		else
		{
			CSwitchbotManager::Instance().UnregisterItem(GetPlayerID(), wCell);
		}

		m_PlayerSlots->pSwitchbotItems[wCell] = pItem;
	}
	break;
#endif

#if defined(__ATTR_6TH_7TH__)
	case NPC_STORAGE:
	{
		if (wCell >= NPC_STORAGE_SLOT_MAX)
		{
			sys_err("CHARACTER::SetItem: invalid NPC_STORAGE item cell %d", wCell);
			return;
		}
		m_pointsInstant.pAttr67AddItem = pItem;
	}
	break;
#endif

	default:
		sys_err("Invalid Inventory type %d", window_type);
		return;
	}

	if (GetDesc())
	{
		if (pItem)
		{
			TPacketGCItemSet pack;
			pack.header = HEADER_GC_ITEM_SET;
			pack.Cell = Cell;
			pack.count = pItem->GetCount();
#if defined(__SOUL_BIND_SYSTEM__)
			pack.soulbind = pItem->GetSealedTime();
#endif
#if defined(__REFINE_ELEMENT_SYSTEM__)
			pack.dwRefineElement = pItem->GetRefineElement();
#endif
#if defined(__SET_ITEM__)
			pack.set_value = pItem->GetItemSetValue();
#endif
			pack.vnum = pItem->GetVnum();
			pack.flags = pItem->GetFlag();
			pack.anti_flags = pItem->GetAntiFlag();
#if defined(__WJ_PICKUP_ITEM_EFFECT__)
			pack.highlight = isHighLight;
#else
			pack.highlight = (Cell.window_type == DRAGON_SOUL_INVENTORY);
#endif

			thecore_memcpy(pack.alSockets, pItem->GetSockets(), sizeof(pack.alSockets));
#if defined(__ITEM_APPLY_RANDOM__)
			thecore_memcpy(pack.aApplyRandom, pItem->GetRandomApplies(), sizeof(pack.aApplyRandom));
#endif
#if defined(__ITEM_VALUE10__)
			thecore_memcpy(pack.alMinMaxValue, pItem->GetMinMaxValues(), sizeof(pack.alMinMaxValue));
#endif
			thecore_memcpy(pack.aAttr, pItem->GetAttributes(), sizeof(pack.aAttr));
#if defined(__CHANGE_LOOK_SYSTEM__)
			pack.dwTransmutationVnum = pItem->GetTransmutationVnum();
#endif

			GetDesc()->Packet(&pack, sizeof(TPacketGCItemSet));
		}
		else
		{
			TPacketGCItemSetEmpty pack;
			pack.header = HEADER_GC_ITEM_DEL;
			pack.Cell = Cell;
			pack.count = 0;
#if defined(__REFINE_ELEMENT_SYSTEM__)
			pack.dwRefineElement = 0;
#endif
#if defined(__SET_ITEM__)
			pack.set_value = 0;
#endif
			pack.vnum = 0;
			memset(pack.alSockets, 0, sizeof(pack.alSockets));
#if defined(__ITEM_APPLY_RANDOM__)
			memset(pack.aApplyRandom, 0, sizeof(pack.aApplyRandom));
#endif
#if defined(__ITEM_VALUE10__)
			memset(pack.alMinMaxValue, 0, sizeof(pack.alMinMaxValue));
#endif
			memset(pack.aAttr, 0, sizeof(pack.aAttr));
#if defined(__CHANGE_LOOK_SYSTEM__)
			pack.dwTransmutationVnum = 0;
#endif

			GetDesc()->Packet(&pack, sizeof(TPacketGCItemSetEmpty));
		}
	}

	if (pItem)
	{
		pItem->SetCell(this, wCell);
		switch (window_type)
		{
		case INVENTORY:
		case EQUIPMENT:
#if defined(__SPECIAL_INVENTORY_SYSTEM__)
			if ((wCell < INVENTORY_MAX_NUM) || (BELT_INVENTORY_SLOT_START <= wCell && BELT_INVENTORY_SLOT_END > wCell) || (SKILL_BOOK_INVENTORY_SLOT_START <= wCell && SKILL_BOOK_INVENTORY_SLOT_END > wCell) || (UPGRADE_ITEMS_INVENTORY_SLOT_START <= wCell && UPGRADE_ITEMS_INVENTORY_SLOT_END > wCell) || (STONE_INVENTORY_SLOT_START <= wCell && STONE_INVENTORY_SLOT_END > wCell) || (GIFT_BOX_INVENTORY_SLOT_START <= wCell && GIFT_BOX_INVENTORY_SLOT_END > wCell))
#else
			if ((wCell < INVENTORY_MAX_NUM) || (BELT_INVENTORY_SLOT_START <= wCell && BELT_INVENTORY_SLOT_END > wCell))
#endif
				pItem->SetWindow(INVENTORY);
			else
				pItem->SetWindow(EQUIPMENT);
			break;

	case DRAGON_SOUL_INVENTORY:
			pItem->SetWindow(DRAGON_SOUL_INVENTORY);
			break;

#ifdef ENABLE_SWITCHBOT
		case SWITCHBOT:
			pItem->SetWindow(SWITCHBOT);
			break;
#endif

#if defined(__ATTR_6TH_7TH__)
		case NPC_STORAGE:
			pItem->SetWindow(NPC_STORAGE);
			break;
#endif

		default:
			sys_err("Trying to set window %d, non determined behaviour!", window_type);
		}
	}
}

LPITEM CHARACTER::GetWear(UINT bCell) const
{
	if (!m_PlayerSlots)
		return nullptr;

	if (bCell >= WEAR_MAX_NUM + DRAGON_SOUL_DECK_MAX_NUM * DS_SLOT_MAX)
	{
		sys_err("CHARACTER::GetWear: invalid wear cell %d", bCell);
		return NULL;
	}

	return m_PlayerSlots->pItems[INVENTORY_MAX_NUM + bCell];
}

void CHARACTER::SetWear(UINT bCell, LPITEM item)
{
	if (bCell >= WEAR_MAX_NUM + DRAGON_SOUL_DECK_MAX_NUM * DS_SLOT_MAX)
	{
		sys_err("CHARACTER::SetItem: invalid item cell %d", bCell);
		return;
	}

	SetItem(TItemPos(INVENTORY, INVENTORY_MAX_NUM + bCell), item);

	/*
	if (!item && bCell == WEAR_WEAPON)
	{
		if (IsAffectFlag(AFF_GWIGUM))
			RemoveAffect(SKILL_GWIGEOM);

		if (IsAffectFlag(AFF_GEOMGYEONG))
			RemoveAffect(SKILL_GEOMKYUNG);
	}
	*/
}

void CHARACTER::ClearItem()
{
	int i;
	LPITEM item;

	for (i = 0; i < INVENTORY_AND_EQUIP_SLOT_MAX; ++i)
	{
		if ((item = GetInventoryItem(i)))
		{
			item->SetSkipSave(true);
			ITEM_MANAGER::instance().FlushDelayedSave(item);

			item->RemoveFromCharacter();
			M2_DESTROY_ITEM(item);

			SyncQuickslot(QUICKSLOT_TYPE_ITEM, i, WORD_MAX);
		}
	}

	for (i = 0; i < DRAGON_SOUL_INVENTORY_MAX_NUM; ++i)
	{
		if ((item = GetItem(TItemPos(DRAGON_SOUL_INVENTORY, i))))
		{
			item->SetSkipSave(true);
			ITEM_MANAGER::instance().FlushDelayedSave(item);

			item->RemoveFromCharacter();
			M2_DESTROY_ITEM(item);
		}
	}

#ifdef ENABLE_SWITCHBOT
	for (i = 0; i < SWITCHBOT_SLOT_COUNT; ++i)
	{
		if ((item = GetItem(TItemPos(SWITCHBOT, i))))
		{
			item->SetSkipSave(true);
			ITEM_MANAGER::instance().FlushDelayedSave(item);

			item->RemoveFromCharacter();
			M2_DESTROY_ITEM(item);
		}
	}
#endif

#if defined(__ATTR_6TH_7TH__)
	if ((item = GetAttr67AddItem()))
	{
		item->SetSkipSave(true);
		ITEM_MANAGER::instance().FlushDelayedSave(item);

		item->RemoveFromCharacter();
		M2_DESTROY_ITEM(item);
	}
#endif
}

bool CHARACTER::IsEmptyItemGrid(TItemPos Cell, BYTE bSize, int iExceptionCell) const
{
	if (!m_PlayerSlots)
		return false;

	switch (Cell.window_type)
	{
	case INVENTORY:
	{
		UINT bCell = Cell.cell;

		++iExceptionCell;

		if (Cell.IsBeltInventoryPosition())
		{
			LPITEM beltItem = GetWear(WEAR_BELT);

			if (NULL == beltItem)
				return false;

			if (!CBeltInventoryHelper::IsAvailableCell(bCell - BELT_INVENTORY_SLOT_START, beltItem->GetValue(0)))
				return false;

#if defined(__BELT_INVENTORY_RENEWAL__)
			if (m_PlayerSlots->wItemGrid[bCell])
			{
				if (m_PlayerSlots->wItemGrid[bCell] == (UINT)iExceptionCell)
				{
					if (bSize == 1)
						return true;

					int j = 1;

					do
					{
						const WORD globalSlot = bCell + (BELT_INVENTORY_SLOT_WIDTH * j);
						const WORD localSlot = globalSlot - BELT_INVENTORY_SLOT_START;

						if (localSlot >= BELT_INVENTORY_SLOT_COUNT)
							return false;

						if (!CBeltInventoryHelper::IsAvailableCell(localSlot, beltItem->GetValue(0)))
							return false;

						if (m_PlayerSlots->wItemGrid[globalSlot])
							if (m_PlayerSlots->wItemGrid[globalSlot] != iExceptionCell)
								return false;
					}
					while (++j < bSize);

					return true;
				}
				else
					return false;
			}

			if (1 == bSize)
				return true;
			else
			{
				int j = 1;

				do
				{
					const WORD globalSlot = bCell + (BELT_INVENTORY_SLOT_WIDTH * j);
					const WORD localSlot = globalSlot - BELT_INVENTORY_SLOT_START;

					if (localSlot >= BELT_INVENTORY_SLOT_COUNT)
						return false;

					if (!CBeltInventoryHelper::IsAvailableCell(localSlot, beltItem->GetValue(0)))
						return false;

					if (m_PlayerSlots->wItemGrid[globalSlot])
						if (m_PlayerSlots->wItemGrid[globalSlot] != iExceptionCell)
							return false;
				} while (++j < bSize);

				return true;
			}
#else
			if (m_PlayerSlots->wItemGrid[bCell])
			{
				if (m_PlayerSlots->wItemGrid[bCell] == (UINT)iExceptionCell)
					return true;

				return false;
			}

			if (bSize == 1)
				return true;
#endif
		}
#if defined(__SPECIAL_INVENTORY_SYSTEM__)
		else if (Cell.IsSkillBookInventoryPosition())
		{
			if (bCell < SKILL_BOOK_INVENTORY_SLOT_START)
				return false;

			if (bCell > SKILL_BOOK_INVENTORY_SLOT_END)
				return false;

			if (m_PlayerSlots->wItemGrid[bCell] == (UINT)iExceptionCell)
			{
				if (bSize == 1)
					return true;

				int j = 1;
				BYTE bPage = bCell / (SPECIAL_INVENTORY_MAX_NUM / SPECIAL_INVENTORY_PAGE_COUNT);

				do
				{
					UINT p = bCell + (5 * j);

					if (p >= SPECIAL_INVENTORY_MAX_NUM)
						return false;

					if (p / (SPECIAL_INVENTORY_MAX_NUM / SPECIAL_INVENTORY_PAGE_COUNT) != bPage)
						return false;

					if (m_PlayerSlots->wItemGrid[p])
						if (m_PlayerSlots->wItemGrid[p] != iExceptionCell)
							return false;
				} while (++j < bSize);

				return true;
			}
		}
		else if (Cell.IsUpgradeItemsInventoryPosition())
		{
			if (bCell < UPGRADE_ITEMS_INVENTORY_SLOT_START)
				return false;

			if (bCell > UPGRADE_ITEMS_INVENTORY_SLOT_END)
				return false;

			if (m_PlayerSlots->wItemGrid[bCell] == (UINT)iExceptionCell)
			{
				if (bSize == 1)
					return true;

				int j = 1;
				BYTE bPage = bCell / (SPECIAL_INVENTORY_MAX_NUM / SPECIAL_INVENTORY_PAGE_COUNT);

				do
				{
					UINT p = bCell + (5 * j);

					if (p >= SPECIAL_INVENTORY_MAX_NUM)
						return false;

					if (p / (SPECIAL_INVENTORY_MAX_NUM / SPECIAL_INVENTORY_PAGE_COUNT) != bPage)
						return false;

					if (m_PlayerSlots->wItemGrid[p])
						if (m_PlayerSlots->wItemGrid[p] != iExceptionCell)
							return false;
				} while (++j < bSize);

				return true;
			}
		}
		else if (Cell.IsStoneInventoryPosition())
		{
			if (bCell < STONE_INVENTORY_SLOT_START)
				return false;

			if (bCell > STONE_INVENTORY_SLOT_END)
				return false;

			if (m_PlayerSlots->wItemGrid[bCell] == (UINT)iExceptionCell)
			{
				if (bSize == 1)
					return true;

				int j = 1;
				BYTE bPage = bCell / (SPECIAL_INVENTORY_MAX_NUM / SPECIAL_INVENTORY_PAGE_COUNT);

				do
				{
					UINT p = bCell + (5 * j);

					if (p >= SPECIAL_INVENTORY_MAX_NUM)
						return false;

					if (p / (SPECIAL_INVENTORY_MAX_NUM / SPECIAL_INVENTORY_PAGE_COUNT) != bPage)
						return false;

					if (m_PlayerSlots->wItemGrid[p])
						if (m_PlayerSlots->wItemGrid[p] != iExceptionCell)
							return false;
				} while (++j < bSize);

				return true;
			}
		}
		else if (Cell.IsGiftBoxInventoryPosition())
		{
			if (bCell < GIFT_BOX_INVENTORY_SLOT_START)
				return false;

			if (bCell > GIFT_BOX_INVENTORY_SLOT_END)
				return false;

			if (m_PlayerSlots->wItemGrid[bCell] == (UINT)iExceptionCell)
			{
				if (bSize == 1)
					return true;

				int j = 1;
				BYTE bPage = bCell / (SPECIAL_INVENTORY_MAX_NUM / SPECIAL_INVENTORY_PAGE_COUNT);

				do
				{
					UINT p = bCell + (5 * j);

					if (p >= SPECIAL_INVENTORY_MAX_NUM)
						return false;

					if (p / (SPECIAL_INVENTORY_MAX_NUM / SPECIAL_INVENTORY_PAGE_COUNT) != bPage)
						return false;

					if (m_PlayerSlots->wItemGrid[p])
						if (m_PlayerSlots->wItemGrid[p] != iExceptionCell)
							return false;
				} while (++j < bSize);

				return true;
			}
		}
#endif
#if defined(__EXTEND_INVEN_SYSTEM__)
		else if (bCell >= InventorySize())
			return false;
#else
		else if (bCell >= INVENTORY_MAX_NUM)
			return false;
#endif

		if (m_PlayerSlots->wItemGrid[bCell])
		{
			if (m_PlayerSlots->wItemGrid[bCell] == (UINT)iExceptionCell)
			{
				if (bSize == 1)
					return true;

				int j = 1;
#if defined(__EXTEND_INVEN_SYSTEM__)
				BYTE bPage = bCell / (INVENTORY_PAGE_SIZE);
#else
				BYTE bPage = bCell / (INVENTORY_MAX_NUM / INVENTORY_PAGE_COUNT);
#endif
				do
				{
					UINT p = bCell + (5 * j);

#if defined(__EXTEND_INVEN_SYSTEM__)
					if (p >= InventorySize())
						return false;
				
					if (p / (INVENTORY_PAGE_SIZE) != bPage)
						return false;
#else
					if (p >= INVENTORY_MAX_NUM)
						return false;

					if (p / (INVENTORY_MAX_NUM / INVENTORY_PAGE_COUNT) != bPage)
						return false;
#endif

					if (m_PlayerSlots->wItemGrid[p])
						if (m_PlayerSlots->wItemGrid[p] != iExceptionCell)
							return false;
				} while (++j < bSize);

				return true;
			}
			else
				return false;
		}

		if (1 == bSize)
			return true;
		else
		{
			int j = 1;
#if defined(__EXTEND_INVEN_SYSTEM__)
			BYTE bPage = bCell / (INVENTORY_PAGE_SIZE);
#else
			BYTE bPage = bCell / (INVENTORY_MAX_NUM / INVENTORY_PAGE_COUNT);
#endif
			do
			{
				UINT p = bCell + (5 * j);

#if defined(__EXTEND_INVEN_SYSTEM__)
				if (p >= InventorySize())
					return false;
				
				if (p / (INVENTORY_PAGE_SIZE) != bPage)
					return false;
#else
				if (p >= INVENTORY_MAX_NUM)
					return false;

				if (p / (INVENTORY_MAX_NUM / INVENTORY_PAGE_COUNT) != bPage)
					return false;
#endif
				if (m_PlayerSlots->wItemGrid[p])
					if (m_PlayerSlots->wItemGrid[p] != iExceptionCell)
						return false;
			} while (++j < bSize);

			return true;
		}
	}
	break;

#ifdef ENABLE_SWITCHBOT
	case SWITCHBOT:
	{
		WORD wCell = Cell.cell;
		if (wCell >= SWITCHBOT_SLOT_COUNT)
		{
			return false;
		}

		if (m_PlayerSlots->pSwitchbotItems[wCell])
		{
			return false;
		}

		return true;
	}
#endif

	case DRAGON_SOUL_INVENTORY:
	{
		WORD wCell = Cell.cell;
		if (wCell >= DRAGON_SOUL_INVENTORY_MAX_NUM)
			return false;

		iExceptionCell++;

		if (m_PlayerSlots->wDSItemGrid[wCell])
		{
			if (m_PlayerSlots->wDSItemGrid[wCell] == iExceptionCell)
			{
				if (bSize == 1)
					return true;

				int j = 1;

				do
				{
					WORD p = wCell + (DRAGON_SOUL_BOX_COLUMN_NUM * j);

					if (p >= DRAGON_SOUL_INVENTORY_MAX_NUM)
						return false;

					if (m_PlayerSlots->wDSItemGrid[p])
						if (m_PlayerSlots->wDSItemGrid[p] != iExceptionCell)
							return false;
				} while (++j < bSize);

				return true;
			}
			else
				return false;
		}

		if (1 == bSize)
			return true;
		else
		{
			int j = 1;

			do
			{
				WORD p = wCell + (DRAGON_SOUL_BOX_COLUMN_NUM * j);

				if (p >= DRAGON_SOUL_INVENTORY_MAX_NUM)
					return false;

				if (m_PlayerSlots->wDSItemGrid[p])
					if (m_PlayerSlots->wDSItemGrid[p] != iExceptionCell)
						return false;
			} while (++j < bSize);

			return true;
		}
	}
	break;
	}

	return false;
}

bool CHARACTER::IsEmptyItemGridSpecial(TItemPos Cell, BYTE bSize, int iExceptionCell, std::vector<WORD>& vec) const
{
	if (!m_PlayerSlots)
		return false;

	if (std::find(vec.begin(), vec.end(), Cell.cell) != vec.end())
	{
		return false;
	}

	switch (Cell.window_type)
	{
	case INVENTORY:
	{
		WORD bCell = (WORD)Cell.cell;

		++iExceptionCell;

		if (Cell.IsBeltInventoryPosition())
		{
			LPITEM beltItem = GetWear(WEAR_BELT);

			if (NULL == beltItem)
				return false;

			if (!CBeltInventoryHelper::IsAvailableCell(bCell - BELT_INVENTORY_SLOT_START, beltItem->GetValue(0)))
				return false;

#if defined(__BELT_INVENTORY_RENEWAL__)
			if (m_PlayerSlots->wItemGrid[bCell])
			{
				if (m_PlayerSlots->wItemGrid[bCell] == iExceptionCell)
				{
					if (bSize == 1)
						return true;

					int j = 1;

					do
					{
						const WORD globalSlot = bCell + (BELT_INVENTORY_SLOT_WIDTH * j);
						const WORD localSlot = globalSlot - BELT_INVENTORY_SLOT_START;

						if (localSlot >= BELT_INVENTORY_SLOT_COUNT)
							return false;

						if (!CBeltInventoryHelper::IsAvailableCell(localSlot, beltItem->GetValue(0)))
							return false;

						if (m_PlayerSlots->wItemGrid[globalSlot])
							if (m_PlayerSlots->wItemGrid[globalSlot] != iExceptionCell)
								return false;
					}
					while (++j < bSize);

					return true;
				}
				else
					return false;
			}

			if (1 == bSize)
				return true;
			else
			{
				int j = 1;

				do
				{
					const WORD globalSlot = bCell + (BELT_INVENTORY_SLOT_WIDTH * j);
					const WORD localSlot = globalSlot - BELT_INVENTORY_SLOT_START;

					if (localSlot >= BELT_INVENTORY_SLOT_COUNT)
						return false;

					if (!CBeltInventoryHelper::IsAvailableCell(localSlot, beltItem->GetValue(0)))
						return false;

					if (m_PlayerSlots->wItemGrid[globalSlot])
						if (m_PlayerSlots->wItemGrid[globalSlot] != iExceptionCell)
							return false;
				} while (++j < bSize);

				return true;
			}
#else
			if (m_PlayerSlots->wItemGrid[bCell])
			{
				if (m_PlayerSlots->wItemGrid[bCell] == iExceptionCell)
					return true;

				return false;
			}

			if (bSize == 1)
				return true;
#endif
		}
#if defined(__EXTEND_INVEN_SYSTEM__)
		else if (bCell >= InventorySize())
			return false;
#else
		else if (bCell >= INVENTORY_MAX_NUM)
			return false;
#endif

		if (m_PlayerSlots->wItemGrid[bCell])
		{
			if (m_PlayerSlots->wItemGrid[bCell] == iExceptionCell)
			{
				if (bSize == 1)
					return true;

				int j = 1;
				WORD bPage = bCell / (INVENTORY_PAGE_SIZE);

				do
				{
					WORD p = bCell + (5 * j);

#if defined(__EXTEND_INVEN_SYSTEM__)
					if (p >= InventorySize())
						return false;
#else
					if (p >= INVENTORY_MAX_NUM)
						return false;
#endif
					if (p / (INVENTORY_PAGE_SIZE) != bPage)
						return false;

					if (m_PlayerSlots->wItemGrid[p])
						if (m_PlayerSlots->wItemGrid[p] != iExceptionCell)
							return false;
				} while (++j < bSize);

				return true;
			}
			else
				return false;
		}

		if (1 == bSize)
			return true;
		else
		{
			int j = 1;
			WORD bPage = bCell / (INVENTORY_PAGE_SIZE);

			do
			{
				WORD p = bCell + (5 * j);

#if defined(__EXTEND_INVEN_SYSTEM__)
				if (p >= InventorySize())
					return false;
#else
				if (p >= INVENTORY_MAX_NUM)
					return false;
#endif

				if (p / (INVENTORY_PAGE_SIZE) != bPage)
					return false;

				if (m_PlayerSlots->wItemGrid[p])
					if (m_PlayerSlots->wItemGrid[p] != iExceptionCell)
						return false;
			} while (++j < bSize);

			return true;
		}
	}
	break;

#ifdef ENABLE_SWITCHBOT
	case SWITCHBOT:
	{
		WORD wCell = Cell.cell;
		if (wCell >= SWITCHBOT_SLOT_COUNT)
		{
			return false;
		}

		if (m_PlayerSlots->pSwitchbotItems[wCell])
		{
			return false;
		}

		return true;
	}
#endif

	case DRAGON_SOUL_INVENTORY:
	{
		WORD wCell = Cell.cell;
		if (wCell >= DRAGON_SOUL_INVENTORY_MAX_NUM)
			return false;

		iExceptionCell++;

		if (m_PlayerSlots->wDSItemGrid[wCell])
		{
			if (m_PlayerSlots->wDSItemGrid[wCell] == iExceptionCell)
			{
				if (bSize == 1)
					return true;

				int j = 1;

				do
				{
					WORD p = wCell + (DRAGON_SOUL_BOX_COLUMN_NUM * j);

					if (p >= DRAGON_SOUL_INVENTORY_MAX_NUM)
						return false;

					if (m_PlayerSlots->wDSItemGrid[p])
						if (m_PlayerSlots->wDSItemGrid[p] != iExceptionCell)
							return false;
				} while (++j < bSize);

				return true;
			}
			else
				return false;
		}

		if (1 == bSize)
			return true;
		else
		{
			int j = 1;

			do
			{
				WORD p = wCell + (DRAGON_SOUL_BOX_COLUMN_NUM * j);

				if (p >= DRAGON_SOUL_INVENTORY_MAX_NUM)
					return false;

				if (m_PlayerSlots->wDSItemGrid[p])
					if (m_PlayerSlots->wDSItemGrid[p] != iExceptionCell)
						return false;
			} while (++j < bSize);

			return true;
		}
	}
	break;

	}

	return false;
}

int CHARACTER::GetEmptyInventory(BYTE size) const
{
#if defined(__EXTEND_INVEN_SYSTEM__)
	for (int i = 0; i < InventorySize(); ++i)
#else
	for (int i = 0; i < INVENTORY_MAX_NUM; ++i)
#endif
		if (IsEmptyItemGrid(TItemPos(INVENTORY, i), size))
			return i;

	return -1;
}

int CHARACTER::GetEmptyInventoryCount(BYTE size) const
{
	int emptyCount = 0;
#if defined(__EXTEND_INVEN_SYSTEM__)
	for (int i = 0; i < InventorySize(); ++i)
#else
	for (int i = 0; i < INVENTORY_MAX_NUM; ++i)
#endif
	{
		if (IsEmptyItemGrid(TItemPos(INVENTORY, i), size))
			++emptyCount;
	}

	return emptyCount;
}

int CHARACTER::GetEmptyDragonSoulInventory(LPITEM pItem) const
{
	if (NULL == pItem || !pItem->IsDragonSoul())
		return -1;
	if (!DragonSoul_IsQualified())
	{
		return -1;
	}
	BYTE bSize = pItem->GetSize();
	WORD wBaseCell = DSManager::instance().GetBasePosition(pItem);

	if (WORD_MAX == wBaseCell)
		return -1;

	for (int i = 0; i < DRAGON_SOUL_BOX_SIZE; ++i)
		if (IsEmptyItemGrid(TItemPos(DRAGON_SOUL_INVENTORY, i + wBaseCell), bSize))
			return i + wBaseCell;

	return -1;
}

int CHARACTER::GetEmptyDragonSoulInventoryWithExceptions(LPITEM pItem, std::vector<WORD>& vec /*= -1*/) const
{
	if (NULL == pItem || !pItem->IsDragonSoul())
		return -1;

	if (!DragonSoul_IsQualified())
	{
		return -1;
	}

	BYTE bSize = pItem->GetSize();
	WORD wBaseCell = DSManager::instance().GetBasePosition(pItem);

	if (WORD_MAX == wBaseCell)
		return -1;

	for (int i = 0; i < DRAGON_SOUL_BOX_SIZE; ++i)
		if (IsEmptyItemGridSpecial(TItemPos(DRAGON_SOUL_INVENTORY, i + wBaseCell), bSize, -1, vec))
			return i + wBaseCell;

	return -1;
}

#if defined(__SPECIAL_INVENTORY_SYSTEM__)
int CHARACTER::GetEmptySkillBookInventory(BYTE size) const
{
	for (int i = SKILL_BOOK_INVENTORY_SLOT_START; i < SKILL_BOOK_INVENTORY_SLOT_END; ++i)
		if (IsEmptyItemGrid(TItemPos(INVENTORY, i), size))
			return i;

	return -1;
}

int CHARACTER::GetEmptyUpgradeItemsInventory(BYTE size) const
{
	for (int i = UPGRADE_ITEMS_INVENTORY_SLOT_START; i < UPGRADE_ITEMS_INVENTORY_SLOT_END; ++i)
		if (IsEmptyItemGrid(TItemPos(INVENTORY, i), size))
			return i;

	return -1;
}

int CHARACTER::GetEmptyStoneInventory(BYTE size) const
{
	for (int i = STONE_INVENTORY_SLOT_START; i < STONE_INVENTORY_SLOT_END; ++i)
		if (IsEmptyItemGrid(TItemPos(INVENTORY, i), size))
			return i;

	return -1;
}

int CHARACTER::GetEmptyGiftBoxInventory(BYTE size) const
{
	for (int i = GIFT_BOX_INVENTORY_SLOT_START; i < GIFT_BOX_INVENTORY_SLOT_END; ++i)
		if (IsEmptyItemGrid(TItemPos(INVENTORY, i), size))
			return i;

	return -1;
}
#endif

void CHARACTER::CopyDragonSoulItemGrid(std::vector<WORD>& vDragonSoulItemGrid) const
{
	vDragonSoulItemGrid.resize(DRAGON_SOUL_INVENTORY_MAX_NUM);

	std::copy(m_PlayerSlots->wDSItemGrid.data(), m_PlayerSlots->wDSItemGrid.data() + DRAGON_SOUL_INVENTORY_MAX_NUM, vDragonSoulItemGrid.begin());
}

int CHARACTER::CountEmptyInventory() const
{
	int count = 0;
#if defined(__EXTEND_INVEN_SYSTEM__)
	for (int i = 0; i < InventorySize(); ++i)
#else
	for (int i = 0; i < INVENTORY_MAX_NUM; ++i)
#endif
		if (GetInventoryItem(i))
			count += GetInventoryItem(i)->GetSize();

#if defined(__EXTEND_INVEN_SYSTEM__)
	return (InventorySize() - count);
#else
	return (INVENTORY_MAX_NUM - count);
#endif
}

void TransformRefineItem(LPITEM pkOldItem, LPITEM pkNewItem)
{
	// ACCESSORY_REFINE
	if (pkOldItem->IsAccessoryForSocket())
	{
#if defined(__ITEM_SOCKET6__)
		for (int i = 0; i < METIN_SOCKET_MAX_NUM; ++i)
#else
		for (int i = 0; i < ITEM_SOCKET_MAX_NUM; ++i)
#endif
		{
			pkNewItem->SetSocket(i, pkOldItem->GetSocket(i));
		}
		//pkNewItem->StartAccessorySocketExpireEvent();
	}
	// END_OF_ACCESSORY_REFINE
	else
	{
#if defined(__ITEM_SOCKET6__)
		for (int i = 0; i < METIN_SOCKET_MAX_NUM; ++i)
#else
		for (int i = 0; i < ITEM_SOCKET_MAX_NUM; ++i)
#endif
		{
			if (!pkOldItem->GetSocket(i))
				break;
			else
				pkNewItem->SetSocket(i, 1);
		}

		int slot = 0;

#if defined(__ITEM_SOCKET6__)
		for (int i = 0; i < METIN_SOCKET_MAX_NUM; ++i)
#else
		for (int i = 0; i < ITEM_SOCKET_MAX_NUM; ++i)
#endif
		{
			long socket = pkOldItem->GetSocket(i);

			if (socket > 2 && socket != ITEM_BROKEN_METIN_VNUM)
				pkNewItem->SetSocket(slot++, socket);
		}

#if defined(__GLOVE_SYSTEM__)
		// Here, the broken stone is automatically cleaned
		for (int s = 3; s < ITEM_SOCKET_MAX_NUM; ++s)
		{
			if (!pkOldItem->GetSocket(s))
				break;
			else
				pkNewItem->SetSocket(s, 1);
		}

		// Sungma socket setup
		int socketRandomSlot = 3;

		for (int s = 3; s < ITEM_SOCKET_MAX_NUM; ++s)
		{
			const long socketRandom = pkOldItem->GetSocket(s);
			if (socketRandom > 5 && socketRandom != ITEM_BROKEN_METIN_VNUM)
			{
				pkNewItem->SetSocket(socketRandomSlot++, socketRandom);
			}
		}
#endif
	}

	pkOldItem->CopyAttributeTo(pkNewItem);
}

void NotifyRefineSuccess(LPCHARACTER ch, LPITEM item, const char* way)
{
	if (NULL != ch && item != NULL)
	{
		ch->ChatPacket(CHAT_TYPE_COMMAND, "RefineSuceeded");

		LogManager::instance().RefineLog(ch->GetPlayerID(), item->GetName(), item->GetID(), item->GetRefineLevel(), 1, way);
	}
}

void NotifyRefineFail(LPCHARACTER ch, LPITEM item, const char* way, int success = 0)
{
	if (NULL != ch && NULL != item)
	{
		ch->ChatPacket(CHAT_TYPE_COMMAND, "RefineFailed");

		LogManager::instance().RefineLog(ch->GetPlayerID(), item->GetName(), item->GetID(), item->GetRefineLevel(), success, way);
	}
}

#if defined(__REFINE_MSG_ADD__)
void NotifyRefineFailType(const LPCHARACTER pkChr, const LPITEM pkItem, const BYTE bType, const std::string stRefineType, const BYTE bSuccess = 0)
{
	if (pkChr && pkItem)
	{
		pkChr->ChatPacket(CHAT_TYPE_COMMAND, "RefineFailedType %d", bType);
		LogManager::instance().RefineLog(pkChr->GetPlayerID(), pkItem->GetName(), pkItem->GetID(), pkItem->GetRefineLevel(), bSuccess, stRefineType.c_str());
	}
}
#endif

void CHARACTER::SetRefineNPC(LPCHARACTER ch)
{
	if (ch != NULL)
	{
		m_dwRefineNPCVID = ch->GetVID();
	}
	else
	{
		m_dwRefineNPCVID = 0;
	}
}

#if defined(__TREASURE_HUNT__)
static int GetTreasureHuntRefineProbBonus(LPCHARACTER ch)
{
	if (!ch)
		return 0;

	const CAffect* pkAff = ch->FindAffect(AFFECT_INCREASE_REFINE_PCT);
	if (!pkAff)
		return 0;

	return pkAff->lApplyValue;
}

static bool HasTreasureHuntRefineFreeMaterial(LPCHARACTER ch)
{
	return ch && ch->FindAffect(AFFECT_REFINE_FREE_MATERIAL);
}

static void ConsumeTreasureHuntRefineAffects(LPCHARACTER ch, bool bUsedProbBonus, bool bUsedFreeMaterial)
{
	if (!ch)
		return;

	if (bUsedProbBonus)
		ch->RemoveAffect(AFFECT_INCREASE_REFINE_PCT);

	if (bUsedFreeMaterial)
		ch->RemoveAffect(AFFECT_REFINE_FREE_MATERIAL);
}
#endif

bool CHARACTER::DoRefine(LPITEM item, bool bMoneyOnly)
{
	if (!CanHandleItem(true))
	{
		ClearRefineMode();
		return false;
	}

	if (quest::CQuestManager::instance().GetEventFlag("update_refine_time") != 0)
	{
		if (get_global_time() < quest::CQuestManager::instance().GetEventFlag("update_refine_time") + (60 * 5))
		{
			sys_log(0, "can't refine %d %s", GetPlayerID(), GetName());
			return false;
		}
	}

	const TRefineTable* prt = CRefineManager::instance().GetRefineRecipe(item->GetRefineSet());

	if (!prt)
		return false;

	DWORD result_vnum = item->GetRefinedVnum();

	// REFINE_COST
	int cost = ComputeRefineFee(prt->cost);

	int RefineChance = GetQuestFlag("main_quest_lv7.refine_chance");

	if (RefineChance > 0)
	{
		if (!item->CheckItemUseLevel(20) || item->GetType() != ITEM_WEAPON)
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The free weapon improvements can only be used on weapons up to level 20."));
			return false;
		}
		cost = 0;
		SetQuestFlag("main_quest_lv7.refine_chance", RefineChance - 1);
	}
	// END_OF_REFINE_COST

	if (result_vnum == 0)
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("No further improvements possible."));
		return false;
	}

	if (item->GetType() == ITEM_USE && item->GetSubType() == USE_TUNING)
		return false;

	TItemTable* pProto = ITEM_MANAGER::instance().GetTable(item->GetRefinedVnum());

	if (!pProto)
	{
		sys_err("DoRefine NOT GET ITEM PROTO %d", item->GetRefinedVnum());
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This item cannot be improved."));
		return false;
	}

	// Check level limit in korea only
	if (!g_iUseLocale)
	{
		for (int i = 0; i < ITEM_LIMIT_MAX_NUM; ++i)
		{
			long limit = pProto->aLimits[i].lValue;

			switch (pProto->aLimits[i].bType)
			{
			case LIMIT_LEVEL:
				if (GetLevel() < limit)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Your level is too low to use this item."));
					return false;
				}
				break;
			}
		}
	}

	// REFINE_COST
	if (GetGold() < (long long)cost)
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Not enough Yang for an upgrade."));
		return false;
	}

	if (!bMoneyOnly && !RefineChance)
	{
#if defined(__TREASURE_HUNT__)
		const bool bTreasureHuntFreeMaterial = HasTreasureHuntRefineFreeMaterial(this);
#else
		const bool bTreasureHuntFreeMaterial = false;
#endif
		if (!bTreasureHuntFreeMaterial)
		{
			for (int i = 0; i < prt->material_count; ++i)
			{
				if (CountSpecifyItem(prt->materials[i].vnum, item->GetCell()) < prt->materials[i].count)
				{
					if (test_server)
					{
						ChatPacket(CHAT_TYPE_INFO, "Find %d, count %d, require %d", prt->materials[i].vnum, CountSpecifyItem(prt->materials[i].vnum), prt->materials[i].count);
					}

					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Not the right material for an upgrade."));
					return false;
				}
			}

			for (int i = 0; i < prt->material_count; ++i)
				RemoveSpecifyItem(prt->materials[i].vnum, prt->materials[i].count, item->GetCell());
		}
	}

#if defined(__TREASURE_HUNT__)
	const bool bUsedTreasureHuntFreeMaterial = HasTreasureHuntRefineFreeMaterial(this);
	const int iTreasureHuntProbBonus = GetTreasureHuntRefineProbBonus(this);
	const bool bUsedTreasureHuntProbBonus = (iTreasureHuntProbBonus > 0);
#else
	const bool bUsedTreasureHuntFreeMaterial = false;
	const int iTreasureHuntProbBonus = 0;
	const bool bUsedTreasureHuntProbBonus = false;
#endif

	int prob = number(1, 100);
	int iSuccessProb = prt->prob;

#if defined(__TREASURE_HUNT__)
	if (iTreasureHuntProbBonus > 0)
	{
		iSuccessProb += iTreasureHuntProbBonus;
		if (iSuccessProb > 100)
			iSuccessProb = 100;
	}
#endif

	if (IsRefineThroughGuild() || bMoneyOnly)
		prob -= 10;

	// END_OF_REFINE_COST

	if (prob <= iSuccessProb)
	{
		LPITEM pkNewItem = ITEM_MANAGER::instance().CreateItem(result_vnum, 1, 0, false);

		if (pkNewItem)
		{
			ITEM_MANAGER::CopyAllAttrTo(item, pkNewItem);
			LogManager::instance().ItemLog(this, pkNewItem, "REFINE SUCCESS", pkNewItem->GetName());

			UINT bCell = item->GetCell();

			// DETAIL_REFINE_LOG
			NotifyRefineSuccess(this, item, IsRefineThroughGuild() ? "GUILD" : "POWER");
			DBManager::instance().SendMoneyLog(MONEY_LOG_REFINE, item->GetVnum(), -cost);
			ITEM_MANAGER::instance().RemoveItem(item, "REMOVE (REFINE SUCCESS)");
			// END_OF_DETAIL_REFINE_LOG

			pkNewItem->AddToCharacter(this, TItemPos(INVENTORY, bCell));
			ITEM_MANAGER::instance().FlushDelayedSave(pkNewItem);

			sys_log(0, "Refine Success %d", cost);
			pkNewItem->AttrLog();
			//PointChange(POINT_GOLD, -cost);
			sys_log(0, "PayPee %d", cost);
			PayRefineFee(cost);
			sys_log(0, "PayPee End %d", cost);
		}
		else
		{
			// DETAIL_REFINE_LOG
			sys_err("cannot create item %u", result_vnum);
#if defined(__REFINE_MSG_ADD__)
			NotifyRefineFailType(this, item, REFINE_FAIL_KEEP_GRADE, IsRefineThroughGuild() ? "GUILD" : "POWER");
#else
			NotifyRefineFail(this, item, IsRefineThroughGuild() ? "GUILD" : "POWER");
#endif
			// END_OF_DETAIL_REFINE_LOG
		}
	}
	else
	{
		DBManager::instance().SendMoneyLog(MONEY_LOG_REFINE, item->GetVnum(), -cost);
#if defined(__REFINE_MSG_ADD__)
		NotifyRefineFailType(this, item, REFINE_FAIL_DEL_ITEM, IsRefineThroughGuild() ? "GUILD" : "POWER");
#else
		NotifyRefineFail(this, item, IsRefineThroughGuild() ? "GUILD" : "POWER");
#endif
		item->AttrLog();
		ITEM_MANAGER::instance().RemoveItem(item, "REMOVE (REFINE FAIL)");

		//PointChange(POINT_GOLD, -cost);
		PayRefineFee(cost);
	}

#if defined(__TREASURE_HUNT__)
	if (bUsedTreasureHuntProbBonus || bUsedTreasureHuntFreeMaterial)
		ConsumeTreasureHuntRefineAffects(this, bUsedTreasureHuntProbBonus, bUsedTreasureHuntFreeMaterial);
#endif

	return true;
}

enum enum_RefineScrolls
{
	CHUKBOK_SCROLL = 0,
	HYUNIRON_CHN = 1,
	YONGSIN_SCROLL = 2,
	MUSIN_SCROLL = 3,
	YAGONG_SCROLL = 4,
	MEMO_SCROLL = 5,
	BDRAGON_SCROLL = 6,
#if defined(__STONE_OF_BLESS__)
	STONE_OF_BLESS = 7,
#endif
#if defined(__SOUL_SYSTEM__)
	SOUL_AWAKE_SCROLL = 8,
	SOUL_EVOLVE_SCROLL = 9,
#endif
};

#if defined(__SOUL_SYSTEM__)
bool CHARACTER::DoRefineSoul(LPITEM item)
{
	if (!CanHandleItem(true))
	{
		ClearRefineMode();
		return false;
	}

	ClearRefineMode();

	const TRefineTable* prt = CRefineManager::instance().GetRefineRecipe(item->GetRefineSet());
	if (!prt)
		return false;

	if (m_iRefineAdditionalCell < 0)
		return false;

	LPITEM item_scroll = GetInventoryItem(m_iRefineAdditionalCell);
	if (item_scroll == nullptr)
		return false;

	if (!(item_scroll->GetType() == ITEM_USE && item_scroll->GetSubType() == USE_TUNING))
		return false;

	if (item_scroll->GetVnum() == item->GetVnum())
		return false;

	DWORD result_vnum = item->GetRefinedVnum();
	if (result_vnum == 0)
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("No further improvements possible."));
		return false;
	}

	TItemTable* pProto = ITEM_MANAGER::instance().GetTable(item->GetRefinedVnum());
	if (!pProto)
	{
		sys_err("DoRefineSoul NOT GET ITEM PROTO %d", item->GetRefinedVnum());
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This item cannot be improved."));
		return false;
	}

	int prob = number(1, 100);
	int success_prob = prt->prob;

	switch (item_scroll->GetValue(0))
	{
		case SOUL_AWAKE_SCROLL:
			success_prob = 100;
			break;

		case SOUL_EVOLVE_SCROLL:
			success_prob = soul_refine_prob[MINMAX(0, item->GetValue(1), SOUL_GRADE_MAX)];
			break;
	}

	item_scroll->SetCount(item_scroll->GetCount() - 1);

	if (prob <= success_prob)
	{
		LPITEM new_item = ITEM_MANAGER::instance().CreateItem(result_vnum, 1, 0, false);
		if (new_item)
		{
			WORD wCell = item->GetCell();

			LogManager::instance().ItemLog(this, new_item, "SOUL REFINE FAIL", new_item->GetName());
			ChatPacket(CHAT_TYPE_COMMAND, "RefineSoulSuceeded");

			ITEM_MANAGER::instance().RemoveItem(item, "REMOVE (SOUL REFINE FAIL)");

			new_item->AddToCharacter(this, TItemPos(INVENTORY, wCell));
			ITEM_MANAGER::instance().FlushDelayedSave(new_item);
		}
		else
		{
			sys_err("cannot create item %u", result_vnum);
			ChatPacket(CHAT_TYPE_COMMAND, "RefineSoulFailed");
		}
	}
	else
	{
		ChatPacket(CHAT_TYPE_COMMAND, "RefineSoulFailed");
	}

	return true;
}
#endif

bool CHARACTER::DoRefineWithScroll(LPITEM item)
{
	if (!CanHandleItem(true))
	{
		ClearRefineMode();
		return false;
	}

	ClearRefineMode();

	if (quest::CQuestManager::instance().GetEventFlag("update_refine_time") != 0)
	{
		if (get_global_time() < quest::CQuestManager::instance().GetEventFlag("update_refine_time") + (60 * 5))
		{
			sys_log(0, "can't refine %d %s", GetPlayerID(), GetName());
			return false;
		}
	}

	const TRefineTable* prt = CRefineManager::instance().GetRefineRecipe(item->GetRefineSet());

	if (!prt)
		return false;

	LPITEM pkItemScroll;

	if (m_iRefineAdditionalCell < 0)
		return false;

	pkItemScroll = GetInventoryItem(m_iRefineAdditionalCell);

	if (!pkItemScroll)
		return false;

	if (!(pkItemScroll->GetType() == ITEM_USE && pkItemScroll->GetSubType() == USE_TUNING))
		return false;

	if (pkItemScroll->GetVnum() == item->GetVnum())
		return false;

	DWORD result_vnum = item->GetRefinedVnum();
	DWORD result_fail_vnum = item->GetRefineFromVnum();

	if (result_vnum == 0)
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("No further improvements possible."));
		return false;
	}

	// MUSIN_SCROLL
	if (pkItemScroll->GetValue(0) == MUSIN_SCROLL)
	{
		if (item->GetRefineLevel() >= 4)
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The Scroll of War does not work on items with +4 or above."));
			return false;
		}
	}
	// END_OF_MUSIC_SCROLL

	else if (pkItemScroll->GetValue(0) == MEMO_SCROLL)
	{
		if (item->GetRefineLevel() != pkItemScroll->GetValue(1))
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot upgrade items with this Scroll."));
			return false;
		}
	}
	else if (pkItemScroll->GetValue(0) == BDRAGON_SCROLL)
	{
		if (item->GetType() != ITEM_METIN || item->GetRefineLevel() != 4)
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot upgrade this item."));
			return false;
		}
	}

	TItemTable* pProto = ITEM_MANAGER::instance().GetTable(item->GetRefinedVnum());

	if (!pProto)
	{
		sys_err("DoRefineWithScroll NOT GET ITEM PROTO %d", item->GetRefinedVnum());
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This item cannot be improved."));
		return false;
	}

	// Check level limit in korea only
	if (!g_iUseLocale)
	{
		for (int i = 0; i < ITEM_LIMIT_MAX_NUM; ++i)
		{
			long limit = pProto->aLimits[i].lValue;

			switch (pProto->aLimits[i].bType)
			{
			case LIMIT_LEVEL:
				if (GetLevel() < limit)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Your level is too low to use this item."));
					return false;
				}
				break;
			}
		}
	}

	long long llCost = prt->cost;

	if (GetGold() < llCost)
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Not enough Yang for an upgrade."));
		return false;
	}

	for (int i = 0; i < prt->material_count; ++i)
	{
#if defined(__TREASURE_HUNT__)
		if (HasTreasureHuntRefineFreeMaterial(this))
			break;
#endif
		if (CountSpecifyItem(prt->materials[i].vnum, item->GetCell()) < prt->materials[i].count)
		{
			if (test_server)
			{
				ChatPacket(CHAT_TYPE_INFO, "Find %d, count %d, require %d", prt->materials[i].vnum, CountSpecifyItem(prt->materials[i].vnum), prt->materials[i].count);
			}

			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Not the right material for an upgrade."));
			return false;
		}
	}

#if defined(__TREASURE_HUNT__)
	const bool bUsedTreasureHuntFreeMaterialScroll = HasTreasureHuntRefineFreeMaterial(this);
	if (!bUsedTreasureHuntFreeMaterialScroll)
#endif
	for (int i = 0; i < prt->material_count; ++i)
		RemoveSpecifyItem(prt->materials[i].vnum, prt->materials[i].count, item->GetCell());

#if defined(__TREASURE_HUNT__)
	const int iTreasureHuntProbBonusScroll = GetTreasureHuntRefineProbBonus(this);
	const bool bUsedTreasureHuntProbBonusScroll = (iTreasureHuntProbBonusScroll > 0);
#else
	const int iTreasureHuntProbBonusScroll = 0;
	const bool bUsedTreasureHuntProbBonusScroll = false;
#endif

	int prob = number(1, 100);
	int success_prob = prt->prob;

#if defined(__TREASURE_HUNT__)
	if (iTreasureHuntProbBonusScroll > 0)
	{
		success_prob += iTreasureHuntProbBonusScroll;
		if (success_prob > 100)
			success_prob = 100;
	}
#endif
	bool bDestroyWhenFail = false;

	const char* szRefineType = "SCROLL";

	if (pkItemScroll->GetValue(0) == HYUNIRON_CHN ||
		pkItemScroll->GetValue(0) == YONGSIN_SCROLL ||
		pkItemScroll->GetValue(0) == YAGONG_SCROLL
#if defined(__STONE_OF_BLESS__)
		|| pkItemScroll->GetValue(0) == STONE_OF_BLESS
#endif
		)
	{
		const char hyuniron_prob[9] = { 100, 75, 65, 55, 45, 40, 35, 25, 20 };
		const char hyuniron_prob_euckr[9] = { 100, 75, 65, 55, 45, 40, 35, 30, 25 };

		const char yagong_prob[9] = { 100, 100, 90, 80, 70, 60, 50, 30, 20 };
		const char yagong_prob_euckr[9] = { 100, 100, 90, 80, 70, 60, 50, 40, 30 };

#if defined(__STONE_OF_BLESS__)
		const char stoneofbless[9] = { 100, 100, 95, 90, 85, 80, 80, 60, 40 };
#endif

		if (pkItemScroll->GetValue(0) == YONGSIN_SCROLL)
		{
			if (LC_IsYMIR() || LC_IsKorea())
				success_prob = hyuniron_prob_euckr[MINMAX(0, item->GetRefineLevel(), 8)];
			else
				success_prob = hyuniron_prob[MINMAX(0, item->GetRefineLevel(), 8)];
		}
		else if (pkItemScroll->GetValue(0) == YAGONG_SCROLL)
		{
			if (LC_IsYMIR() || LC_IsKorea())
				success_prob = yagong_prob_euckr[MINMAX(0, item->GetRefineLevel(), 8)];
			else
				success_prob = yagong_prob[MINMAX(0, item->GetRefineLevel(), 8)];
		}
		else if (pkItemScroll->GetValue(0) == HYUNIRON_CHN) {}
#if defined(__STONE_OF_BLESS__)
		else if (pkItemScroll->GetValue(0) == STONE_OF_BLESS)
		{
			success_prob = stoneofbless[MINMAX(0, item->GetRefineLevel(), 8)];
		}
#endif
		else
		{
			sys_err("REFINE : Unknown refine scroll item. Value0: %d", pkItemScroll->GetValue(0));
		}

		if (test_server)
			ChatPacket(CHAT_TYPE_INFO, "[Only Test] Success_Prob %d, RefineLevel %d ", success_prob, item->GetRefineLevel());

		if (pkItemScroll->GetValue(0) == HYUNIRON_CHN)
			bDestroyWhenFail = true;

		// DETAIL_REFINE_LOG
		if (pkItemScroll->GetValue(0) == HYUNIRON_CHN)
		{
			szRefineType = "HYUNIRON";
		}
		else if (pkItemScroll->GetValue(0) == YONGSIN_SCROLL)
		{
			szRefineType = "GOD_SCROLL";
		}
		else if (pkItemScroll->GetValue(0) == YAGONG_SCROLL)
		{
			szRefineType = "YAGONG_SCROLL";
		}
#if defined(__STONE_OF_BLESS__)
		else if (pkItemScroll->GetValue(0) == STONE_OF_BLESS)
		{
			szRefineType = "STONE_OF_BLESS";
		}
#endif
		// END_OF_DETAIL_REFINE_LOG
	}

	// DETAIL_REFINE_LOG
	if (pkItemScroll->GetValue(0) == MUSIN_SCROLL)
	{
		success_prob = 100;
		szRefineType = "MUSIN_SCROLL";
	}
	// END_OF_DETAIL_REFINE_LOG
	else if (pkItemScroll->GetValue(0) == MEMO_SCROLL)
	{
		success_prob = 100;
		szRefineType = "MEMO_SCROLL";
	}
	else if (pkItemScroll->GetValue(0) == BDRAGON_SCROLL)
	{
		success_prob = 80;
		szRefineType = "BDRAGON_SCROLL";
	}

	pkItemScroll->SetCount(pkItemScroll->GetCount() - 1);

	if (prob <= success_prob)
	{
		LPITEM pkNewItem = ITEM_MANAGER::instance().CreateItem(result_vnum, 1, 0, false);

		if (pkNewItem)
		{
			ITEM_MANAGER::CopyAllAttrTo(item, pkNewItem);
			LogManager::instance().ItemLog(this, pkNewItem, "REFINE SUCCESS", pkNewItem->GetName());

			UINT bCell = item->GetCell();

			NotifyRefineSuccess(this, item, szRefineType);
			DBManager::instance().SendMoneyLog(MONEY_LOG_REFINE, item->GetVnum(), -prt->cost);
			ITEM_MANAGER::instance().RemoveItem(item, "REMOVE (REFINE SUCCESS)");

			pkNewItem->AddToCharacter(this, TItemPos(INVENTORY, bCell));
			ITEM_MANAGER::instance().FlushDelayedSave(pkNewItem);
			pkNewItem->AttrLog();

			//PointChange(POINT_GOLD, -prt->cost);
			PayRefineFee(prt->cost);
		}
		else
		{
			sys_err("cannot create item %u", result_vnum);
#if defined(__REFINE_MSG_ADD__)
			NotifyRefineFailType(this, item, REFINE_FAIL_KEEP_GRADE, szRefineType);
#else
			NotifyRefineFail(this, item, szRefineType);
#endif
		}
	}
	else if (!bDestroyWhenFail && result_fail_vnum)
	{
		LPITEM pkNewItem = ITEM_MANAGER::instance().CreateItem(result_fail_vnum, 1, 0, false);

		if (pkNewItem)
		{
			ITEM_MANAGER::CopyAllAttrTo(item, pkNewItem);
			LogManager::instance().ItemLog(this, pkNewItem, "REFINE FAIL", pkNewItem->GetName());

			UINT bCell = item->GetCell();

			DBManager::instance().SendMoneyLog(MONEY_LOG_REFINE, item->GetVnum(), -prt->cost);
#if defined(__REFINE_MSG_ADD__)
			NotifyRefineFailType(this, item, REFINE_FAIL_GRADE_DOWN, szRefineType, -1);
#else
			NotifyRefineFail(this, item, szRefineType, -1);
#endif
			ITEM_MANAGER::instance().RemoveItem(item, "REMOVE (REFINE FAIL)");

			pkNewItem->AddToCharacter(this, TItemPos(INVENTORY, bCell));
			ITEM_MANAGER::instance().FlushDelayedSave(pkNewItem);

			pkNewItem->AttrLog();

			//PointChange(POINT_GOLD, -prt->cost);
			PayRefineFee(prt->cost);
		}
		else
		{
			sys_err("cannot create item %u", result_fail_vnum);
#if defined(__REFINE_MSG_ADD__)
			NotifyRefineFailType(this, item, REFINE_FAIL_KEEP_GRADE, szRefineType);
#else
			NotifyRefineFail(this, item, szRefineType);
#endif
		}
	}
	else
	{
#if defined(__REFINE_MSG_ADD__)
		NotifyRefineFailType(this, item, REFINE_FAIL_KEEP_GRADE, szRefineType);
#else
		NotifyRefineFail(this, item, szRefineType);
#endif
		PayRefineFee(prt->cost);
	}

#if defined(__TREASURE_HUNT__)
	if (bUsedTreasureHuntProbBonusScroll || bUsedTreasureHuntFreeMaterialScroll)
		ConsumeTreasureHuntRefineAffects(this, bUsedTreasureHuntProbBonusScroll, bUsedTreasureHuntFreeMaterialScroll);
#endif

	return true;
}

bool CHARACTER::RefineInformation(BYTE bCell, BYTE bType, int iAdditionalCell)
//bool CHARACTER::RefineInformation(UINT bCell, BYTE bType, int iAdditionalCell)
{
#if defined(__SPECIAL_INVENTORY_SYSTEM__)
	if (bCell > INVENTORY_MAX_NUM + SPECIAL_INVENTORY_MAX_PAGE_NUM)
		return false;
#else
	if (bCell > INVENTORY_MAX_NUM)
		return false;
#endif

	LPITEM item = GetInventoryItem(bCell);

	if (!item)
		return false;

	// REFINE_COST
	if (bType == REFINE_TYPE_MONEY_ONLY && !GetQuestFlag("deviltower_zone.can_refine"))
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You can only be rewarded once for the Demon Tower Quest."));
		return false;
	}
	// END_OF_REFINE_COST

	TPacketGCRefineInformation p;

	p.header = HEADER_GC_REFINE_INFORMATION;
	p.pos = bCell;
	p.src_vnum = item->GetVnum();
	p.result_vnum = item->GetRefinedVnum();
	p.type = bType;
#if defined(__ITEM_APPLY_RANDOM__)
	thecore_memcpy(&p.aApplyRandom, item->GetNextRandomApplies(), sizeof(p.aApplyRandom));
#endif

	if (p.result_vnum == 0)
	{
		sys_err("RefineInformation p.result_vnum == 0");
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This item cannot be improved."));
		return false;
	}

	if (item->GetType() == ITEM_USE && item->GetSubType() == USE_TUNING)
	{
		if (bType == 0)
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This item cannot be advanced this way."));
			return false;
		}
		else
		{
			LPITEM itemScroll = GetInventoryItem(iAdditionalCell);
			if (!itemScroll || item->GetVnum() == itemScroll->GetVnum())
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot combine identical Advancement Scrolls."));
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You can combine the Blessing Scroll with the Magic Iron Ore."));
				return false;
			}
		}
	}

#if defined(__SOUL_SYSTEM__)
	if (item->GetType() == ITEM_SOUL)
	{
		if (bType == REFINE_TYPE_SOUL_AWAKE || bType == REFINE_TYPE_SOUL_EVOLVE)
		{
			p.cost = 0;
			p.prob = bType == REFINE_TYPE_SOUL_AWAKE ? 100 : soul_refine_prob[MINMAX(0, item->GetValue(1), SOUL_GRADE_MAX)];
			p.material_count = 0;
			std::memset(p.materials, 0, sizeof(p.materials));

			GetDesc()->Packet(&p, sizeof(TPacketGCRefineInformation));

			SetRefineMode(iAdditionalCell);
			return true;
		}
	}
#endif

	CRefineManager& rm = CRefineManager::instance();
	const TRefineTable* prt = rm.GetRefineRecipe(item->GetRefineSet());

	if (!prt)
	{
		sys_err("RefineInformation NOT GET REFINE SET %d", item->GetRefineSet());
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This item cannot be improved."));
		return false;
	}

	// REFINE_COST

	// MAIN_QUEST_LV7
	if (GetQuestFlag("main_quest_lv7.refine_chance") > 0)
	{
		if (!item->CheckItemUseLevel(20) || item->GetType() != ITEM_WEAPON)
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The free weapon improvements can only be used on weapons up to level 20."));
			return false;
		}
		p.cost = 0;
	}
	else
		p.cost = ComputeRefineFee(prt->cost);
	// END_MAIN_QUEST_LV7

	p.prob = prt->prob;

#if defined(__TREASURE_HUNT__)
	{
		const int iTreasureHuntProbBonus = GetTreasureHuntRefineProbBonus(this);
		if (iTreasureHuntProbBonus > 0)
		{
			p.prob += iTreasureHuntProbBonus;
			if (p.prob > 100)
				p.prob = 100;
		}
	}
#endif

	if (bType == REFINE_TYPE_MONEY_ONLY)
	{
		p.material_count = 0;
		memset(p.materials, 0, sizeof(p.materials));
	}
#if defined(__TREASURE_HUNT__)
	else if (HasTreasureHuntRefineFreeMaterial(this))
	{
		p.material_count = 0;
		memset(p.materials, 0, sizeof(p.materials));
	}
#endif
	else
	{
		p.material_count = prt->material_count;
		thecore_memcpy(&p.materials, prt->materials, sizeof(prt->materials));
	}
	// END_OF_REFINE_COST

	GetDesc()->Packet(&p, sizeof(TPacketGCRefineInformation));

	SetRefineMode(iAdditionalCell);
	return true;
}

bool CHARACTER::RefineItem(LPITEM pkItem, LPITEM pkTarget)
{
	if (!CanHandleItem())
		return false;

	if (!(pkItem || pkTarget))
		return false;

  	// MUSIN_SCROLL
	if (pkItem->GetValue(0) == MUSIN_SCROLL)
		RefineInformation(pkTarget->GetCell(), REFINE_TYPE_MUSIN, pkItem->GetCell());
	// END_OF_MUSIN_SCROLL
	else if (pkItem->GetValue(0) == HYUNIRON_CHN)
		RefineInformation(pkTarget->GetCell(), REFINE_TYPE_HYUNIRON, pkItem->GetCell());
	else if (pkItem->GetValue(0) == BDRAGON_SCROLL)
	{
		if (pkTarget->GetRefineSet() != 702) return false;
		RefineInformation(pkTarget->GetCell(), REFINE_TYPE_BDRAGON, pkItem->GetCell());
	}
#if defined(__STONE_OF_BLESS__)
	else if (pkItem->GetValue(0) == STONE_OF_BLESS)
	{
		if (pkTarget->GetLevelLimit() <= 80) return false;
		RefineInformation(pkTarget->GetCell(), REFINE_TYPE_STONE_OF_BLESS, pkItem->GetCell());
	}
#endif
#if defined(__SOUL_SYSTEM__)
	else if (pkItem->GetValue(0) == SOUL_AWAKE_SCROLL)
	{
		if (pkTarget->GetValue(0) >= SOUL_GRADE_ILUMINED) return false;
		RefineInformation(pkTarget->GetCell(), REFINE_TYPE_SOUL_AWAKE, pkItem->GetCell());
	}
	else if (pkItem->GetValue(0) == SOUL_EVOLVE_SCROLL)
	{
		if (pkTarget->GetValue(0) >= SOUL_GRADE_ILUMINED) return false;
		RefineInformation(pkTarget->GetCell(), REFINE_TYPE_SOUL_EVOLVE, pkItem->GetCell());
	}
#endif
	else
	{
		if (pkTarget->GetRefineSet() == 501) return false;
		RefineInformation(pkTarget->GetCell(), REFINE_TYPE_SCROLL, pkItem->GetCell());
	}

	return false;
}

bool CHARACTER::DetachMetin(LPITEM pkItem, LPITEM pkTarget)
{
	if (!(pkItem || pkTarget))
		return false;

	LogManager::instance().ItemLog(this, pkTarget, "USE_DETACHMENT", pkTarget->GetName());

	bool bHasMetinStone = false;
#if defined(__ITEM_SOCKET6__)
	for (int i = 0; i < METIN_SOCKET_MAX_NUM; ++i)
#else
	for (int i = 0; i < ITEM_SOCKET_MAX_NUM; ++i)
#endif
	{
		long socket = pkTarget->GetSocket(i);
		if (socket > 2 && socket != ITEM_BROKEN_METIN_VNUM)
		{
			bHasMetinStone = true;
			break;
		}
	}

	if (bHasMetinStone)
	{
#if defined(__ITEM_SOCKET6__)
		for (int i = 0; i < METIN_SOCKET_MAX_NUM; ++i)
#else
		for (int i = 0; i < ITEM_SOCKET_MAX_NUM; ++i)
#endif
		{
			long socket = pkTarget->GetSocket(i);
			if (socket > 2 && socket != ITEM_BROKEN_METIN_VNUM)
			{
				AutoGiveItem(socket);

				// Replace it with a broken stone
				pkTarget->SetSocket(i, ITEM_BROKEN_METIN_VNUM);
			}
		}

#if defined(__GLOVE_SYSTEM__)
		bool bHasSocketRandom = false;

		for (int s = 3; s < ITEM_SOCKET_MAX_NUM; s++)
		{
			const long socketRandom = pkTarget->GetSocket(s);
			if (socketRandom > 5 && socketRandom != ITEM_BROKEN_METIN_VNUM)
			{
				bHasSocketRandom = true;
				break;
			}
		}

		if (bHasSocketRandom)
		{
			for (int s = 3; s < ITEM_SOCKET_MAX_NUM; ++s)
			{
				const long socketRandom = pkTarget->GetSocket(s);
				if (socketRandom > 5 && socketRandom != ITEM_BROKEN_METIN_VNUM)
				{
					// Replace with empty bonus
					pkTarget->SetSocket(s, ITEM_BROKEN_METIN_VNUM);
				}
			}
		}
#endif

		pkItem->SetCount(pkItem->GetCount() - 1);
		return true;
	}
	else
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("There is no Stone available to take out."));
		return false;
	}
}

EVENTFUNC(kill_campfire_event)
{
	char_event_info* info = dynamic_cast<char_event_info*>(event->info);

	if (info == NULL)
	{
		sys_err("kill_campfire_event> <Factor> Null pointer");
		return 0;
	}

	LPCHARACTER ch = info->ch;

	if (ch == NULL) // <Factor>
		return 0;

	ch->m_pkMiningEvent = NULL;
	M2_DESTROY_CHARACTER(ch);
	return 0;
}

bool CHARACTER::GiveRecallItem(LPITEM item)
{
	int idx = GetMapIndex();
	int iEmpireByMapIndex = -1;

	if (idx < 20)
		iEmpireByMapIndex = 1;
	else if (idx < 40)
		iEmpireByMapIndex = 2;
	else if (idx < 60)
		iEmpireByMapIndex = 3;
	else if (idx < 10000)
		iEmpireByMapIndex = 0;

	switch (idx)
	{
	case 66:
	case 216:
		iEmpireByMapIndex = -1;
		break;
	}

	if (iEmpireByMapIndex && GetEmpire() != iEmpireByMapIndex)
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot store this location."));
		return false;
	}

	int pos;

	if (item->GetCount() == 1)
	{
		item->SetSocket(0, GetX());
		item->SetSocket(1, GetY());
	}
	else if ((pos = GetEmptyInventory(item->GetSize())) != -1)
	{
		LPITEM item2 = ITEM_MANAGER::instance().CreateItem(item->GetVnum(), 1);

		if (NULL != item2)
		{
			item2->SetSocket(0, GetX());
			item2->SetSocket(1, GetY());
			item2->AddToCharacter(this, TItemPos(INVENTORY, pos));

			item->SetCount(item->GetCount() - 1);
		}
	}
	else
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("There isn't enough space in your inventory."));
		return false;
	}

	return true;
}

void CHARACTER::ProcessRecallItem(LPITEM item)
{
	int idx;

	if ((idx = SECTREE_MANAGER::instance().GetMapIndex(item->GetSocket(0), item->GetSocket(1))) == 0)
		return;

	int iEmpireByMapIndex = -1;

	if (idx < 20)
		iEmpireByMapIndex = 1;
	else if (idx < 40)
		iEmpireByMapIndex = 2;
	else if (idx < 60)
		iEmpireByMapIndex = 3;
	else if (idx < 10000)
		iEmpireByMapIndex = 0;

	switch (idx)
	{
	case 66:
	case 216:
		iEmpireByMapIndex = -1;
		break;
	case 301:
	case 302:
	case 303:
	case 304:
		if (GetLevel() < 90)
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Your level is too low to use this item."));
			return;
		}
		else
			break;
	}

	if (iEmpireByMapIndex && GetEmpire() != iEmpireByMapIndex)
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot teleport to a safe position in a foreign Kingdom."));
		item->SetSocket(0, 0);
		item->SetSocket(1, 0);
	}
	else
	{
		sys_log(1, "Recall: %s %d %d -> %d %d", GetName(), GetX(), GetY(), item->GetSocket(0), item->GetSocket(1));
		WarpSet(item->GetSocket(0), item->GetSocket(1));
		item->SetCount(item->GetCount() - 1);
	}
}

void CHARACTER::__OpenPrivateShop()
{
/* Unnecessary check IsActivePet
#if defined(__GROWTH_PET_SYSTEM__)
	if (GetGrowthPetSystem()->IsActivePet())
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot open a private shop whilst summoning your pet."));
		return;
	}
#endif
*/

#if defined(__MYSHOP_DECO__)
	ChatPacket(CHAT_TYPE_COMMAND, "MyPrivShopOpen %d %d", 0, 1);
#else
	ChatPacket(CHAT_TYPE_COMMAND, "OpenPrivateShop");
#endif
	return;
}

// MYSHOP_PRICE_LIST
#if defined(__CHEQUE_SYSTEM__)
void CHARACTER::SendMyShopPriceListCmd(DWORD dwItemVnum, DWORD dwItemPrice, DWORD dwItemPriceCheque)
#else
void CHARACTER::SendMyShopPriceListCmd(DWORD dwItemVnum, DWORD dwItemPrice)
#endif
{
	char szLine[256];
#if defined(__CHEQUE_SYSTEM__)
	snprintf(szLine, sizeof(szLine), "MyShopPriceList %u %u %u", dwItemVnum, dwItemPrice, dwItemPriceCheque);
#else
	snprintf(szLine, sizeof(szLine), "MyShopPriceList %u %u", dwItemVnum, dwItemPrice);
#endif
	ChatPacket(CHAT_TYPE_COMMAND, szLine);
	sys_log(0, szLine);
}

//
// DB
//
void CHARACTER::UseSilkBotaryReal(const TPacketMyshopPricelistHeader* p)
{
	const TItemPriceInfo* pInfo = (const TItemPriceInfo*)(p + 1);

#if defined(__CHEQUE_SYSTEM__)
	if (!p->byCount)
		SendMyShopPriceListCmd(1, 0, 0);
	else
	{
		for (int idx = 0; idx < p->byCount; idx++)
			SendMyShopPriceListCmd(pInfo[idx].dwVnum, pInfo[idx].dwPrice, pInfo[idx].dwPriceCheque);
	}
#else
	if (!p->byCount)
		SendMyShopPriceListCmd(1, 0);
	else {
		for (int idx = 0; idx < p->byCount; idx++)
			SendMyShopPriceListCmd(pInfo[idx].dwVnum, pInfo[idx].dwPrice);
	}
#endif

	__OpenPrivateShop();
}

void CHARACTER::UseSilkBotary(void)
{
	if (m_bNoOpenedShop)
	{
		DWORD dwPlayerID = GetPlayerID();
		db_clientdesc->DBPacket(HEADER_GD_MYSHOP_PRICELIST_REQ, GetDesc()->GetHandle(), &dwPlayerID, sizeof(DWORD));
		m_bNoOpenedShop = false;
	}
	else
	{
		__OpenPrivateShop();
	}
}

#if defined(__MYSHOP_DECO__)
void CHARACTER::__OpenMyShopDeco()
{
	ChatPacket(CHAT_TYPE_COMMAND, "OpenMyShopDecoWnd");
	return;
}

void CHARACTER::UseDecoBundle(void)
{
	if (m_bNoOpenedShop)
	{
		DWORD dwPlayerID = GetPlayerID();
		db_clientdesc->DBPacket(HEADER_GD_MYSHOP_PRICELIST_REQ, GetDesc()->GetHandle(), &dwPlayerID, sizeof(DWORD));
		m_bNoOpenedShop = false;
	}
	else
	{
		__OpenMyShopDeco();
	}
}
#endif
// END_OF_MYSHOP_PRICE_LIST

int CalculateConsume(LPCHARACTER ch)
{
	static const int WARP_NEED_LIFE_PERCENT = 30;
	static const int WARP_MIN_LIFE_PERCENT = 10;
	// CONSUME_LIFE_WHEN_USE_WARP_ITEM
	int consumeLife = 0;
	{
		// CheckNeedLifeForWarp
		const int curLife = ch->GetHP();
		const int needPercent = WARP_NEED_LIFE_PERCENT;
		const int needLife = ch->GetMaxHP() * needPercent / 100;
		if (curLife < needLife)
		{
			ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You don't have enough HP."));
			return -1;
		}

		consumeLife = needLife;

		// CheckMinLifeForWarp
		const int minPercent = WARP_MIN_LIFE_PERCENT;
		const int minLife = ch->GetMaxHP() * minPercent / 100;
		if (curLife - needLife < minLife)
			consumeLife = curLife - minLife;

		if (consumeLife < 0)
			consumeLife = 0;
	}
	// END_OF_CONSUME_LIFE_WHEN_USE_WARP_ITEM
	return consumeLife;
}

int CalculateConsumeSP(LPCHARACTER lpChar)
{
	static const int NEED_WARP_SP_PERCENT = 30;

	const int curSP = lpChar->GetSP();
	const int needSP = lpChar->GetMaxSP() * NEED_WARP_SP_PERCENT / 100;

	if (curSP < needSP)
	{
		lpChar->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You don't have enough Spell Points (SP) to use this."));
		return -1;
	}

	return needSP;
}

bool CHARACTER::UseItemEx(LPITEM item, TItemPos DestCell)
{
	int iLimitRealtimeStartFirstUseFlagIndex = -1;
	int iLimitTimerBasedOnWearFlagIndex = -1;

	WORD wDestCell = DestCell.cell;
	BYTE bDestInven = DestCell.window_type;

	for (int i = 0; i < ITEM_LIMIT_MAX_NUM; ++i)
	{
		long limitValue = item->GetProto()->aLimits[i].lValue;

		switch (item->GetProto()->aLimits[i].bType)
		{
		case LIMIT_LEVEL:
			if (GetLevel() < limitValue)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Your level is too low to use this item."));
				return false;
			}
			break;

		case LIMIT_REAL_TIME_START_FIRST_USE:
			iLimitRealtimeStartFirstUseFlagIndex = i;
			break;

		case LIMIT_TIMER_BASED_ON_WEAR:
			iLimitTimerBasedOnWearFlagIndex = i;
			break;
		}
	}

	if (test_server)
	{
		sys_log(0, "USE_ITEM %s, Inven %d, Cell %d, ItemType %d, SubType %d", item->GetName(), bDestInven, wDestCell, item->GetType(), item->GetSubType());
	}

	if (CArenaManager::instance().IsLimitedItem(GetMapIndex(), item->GetVnum()))
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use this item in a duel."));
		return false;
	}

#if defined(__PET_SYSTEM__)
	if (item->IsPet() && IS_BLOCKED_PET_SUMMON_MAP(GetMapIndex()))
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot summon your pet right now."));
		return false;
	}
#endif

#if defined(__MOUNT_COSTUME_SYSTEM__)
	if (!IS_MOUNTABLE_ZONE(GetMapIndex()))
	{
		if (item->IsCostumeMount())
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot summon your mount right now."));
			return false;
		}
	}
#endif

	// After the initial use of an item, time is deducted even if it is not used.
	if (-1 != iLimitRealtimeStartFirstUseFlagIndex
#if defined(__GROWTH_PET_SYSTEM__)
		&& item->GetType() != ITEM_PET
#endif
		)
	{
		if (0 == item->GetSocket(1))
		{
			long duration = (0 != item->GetSocket(0)) ? item->GetSocket(0) : item->GetProto()->aLimits[iLimitRealtimeStartFirstUseFlagIndex].lValue;

			if (0 == duration)
				duration = 60 * 60 * 24 * 7;

			item->SetSocket(0, time(0) + duration);
			item->StartRealTimeExpireEvent();
		}

		if (!item->IsEquipped())
			item->SetSocket(1, item->GetSocket(1) + 1);
	}

	switch (item->GetType())
	{
	case ITEM_HAIR:
		return ItemProcess_Hair(item, wDestCell);

	case ITEM_POLYMORPH:
		return ItemProcess_Polymorph(item);

	case ITEM_QUEST:
		if (GetArena() != NULL || IsObserverMode())
		{
			if (item->GetVnum() == 50051 || item->GetVnum() == 50052 || item->GetVnum() == 50053)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use this item in a duel."));
				return false;
			}
		}

		// Can't use Soul Stone when u are Polymorphed (Use Bug for Skill (P))
		if (IsPolymorphed())
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot read a book while you are transformed."));
			return false;
		}

		if (!IS_SET(item->GetFlag(), ITEM_FLAG_QUEST_USE | ITEM_FLAG_QUEST_USE_MULTIPLE))
		{
			if (item->GetSIGVnum() == 0)
			{
				quest::CQuestManager::instance().UseItem(GetPlayerID(), item, false);
			}
			else
			{
				quest::CQuestManager::instance().SIGUse(GetPlayerID(), item->GetSIGVnum(), item, false);
			}
		}

#if defined(__MAILBOX__)
		if (item->GetVnum() == MOBILE_MAILBOX)
			CMailBox::Open(this);
#endif
		break;

	case ITEM_CAMPFIRE:
	{
		float fx, fy;
		GetDeltaByDegree(GetRotation(), 100.0f, &fx, &fy);

		LPSECTREE tree = SECTREE_MANAGER::instance().Get(GetMapIndex(), (long)(GetX() + fx), (long)(GetY() + fy));

		if (!tree)
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot build a campfire here."));
			return false;
		}

		if (tree->IsAttr((long)(GetX() + fx), (long)(GetY() + fy), ATTR_WATER))
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot build a campfire under water."));
			return false;
		}

		LPCHARACTER campfire = CHARACTER_MANAGER::instance().SpawnMob(fishing::CAMPFIRE_MOB, GetMapIndex(), (long)(GetX() + fx), (long)(GetY() + fy), 0, false, number(0, 359));

		char_event_info* info = AllocEventInfo<char_event_info>();

		info->ch = campfire;

		campfire->m_pkMiningEvent = event_create(kill_campfire_event, info, PASSES_PER_SEC(40));

		item->SetCount(item->GetCount() - 1);
	}
	break;

	case ITEM_UNIQUE:
	{
		switch (item->GetSubType())
		{
#if defined(__MYSHOP_DECO__)
		case UNIQUE_BUNDLE:
		{
			if (IS_BOTARYABLE_ZONE(GetMapIndex()))
				__OpenMyShopDeco();
			else
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot open a warehouse in this area."));
		}
		break;
#endif

		case USE_ABILITY_UP:
		{
			switch (item->GetValue(0))
			{
			case APPLY_MOV_SPEED:
				AddAffect(AFFECT_UNIQUE_ABILITY, POINT_MOV_SPEED, item->GetValue(2), AFF_MOV_SPEED_POTION, item->GetValue(1), 0, true, true);
				break;

			case APPLY_ATT_SPEED:
				AddAffect(AFFECT_UNIQUE_ABILITY, POINT_ATT_SPEED, item->GetValue(2), AFF_ATT_SPEED_POTION, item->GetValue(1), 0, true, true);
				break;

			case APPLY_STR:
				AddAffect(AFFECT_UNIQUE_ABILITY, POINT_ST, item->GetValue(2), 0, item->GetValue(1), 0, true, true);
				break;

			case APPLY_DEX:
				AddAffect(AFFECT_UNIQUE_ABILITY, POINT_DX, item->GetValue(2), 0, item->GetValue(1), 0, true, true);
				break;

			case APPLY_CON:
				AddAffect(AFFECT_UNIQUE_ABILITY, POINT_HT, item->GetValue(2), 0, item->GetValue(1), 0, true, true);
				break;

			case APPLY_INT:
				AddAffect(AFFECT_UNIQUE_ABILITY, POINT_IQ, item->GetValue(2), 0, item->GetValue(1), 0, true, true);
				break;

			case APPLY_CAST_SPEED:
				AddAffect(AFFECT_UNIQUE_ABILITY, POINT_CASTING_SPEED, item->GetValue(2), 0, item->GetValue(1), 0, true, true);
				break;

			case APPLY_RESIST_MAGIC:
				AddAffect(AFFECT_UNIQUE_ABILITY, POINT_RESIST_MAGIC, item->GetValue(2), 0, item->GetValue(1), 0, true, true);
				break;

			case APPLY_ATT_GRADE_BONUS:
				AddAffect(AFFECT_UNIQUE_ABILITY, POINT_ATT_GRADE_BONUS, item->GetValue(2), 0, item->GetValue(1), 0, true, true);
				break;

			case APPLY_DEF_GRADE_BONUS:
				AddAffect(AFFECT_UNIQUE_ABILITY, POINT_DEF_GRADE_BONUS, item->GetValue(2), 0, item->GetValue(1), 0, true, true);
				break;
			}
		}

		if (GetDungeon())
			GetDungeon()->UsePotion(this);

		if (GetWarMap())
			GetWarMap()->UsePotion(this, item);

		item->SetCount(item->GetCount() - 1);
		break;

		default:
		{
			if (item->GetSubType() == USE_SPECIAL)
			{
				sys_log(0, "ITEM_UNIQUE: USE_SPECIAL %u", item->GetVnum());

				switch (item->GetVnum())
				{
				case 71049:
					if (LC_IsYMIR() || LC_IsKorea())
					{
						if (IS_BOTARYABLE_ZONE(GetMapIndex()))
						{
							UseSilkBotary();
						}
						else
						{
							ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot open a warehouse in this area."));
						}
					}
					else
					{
						UseSilkBotary();
					}
					break;
				}
			}
			else
			{
				if (!item->IsEquipped())
					EquipItem(item);
				else
					UnequipItem(item);
			}
		}
		break;
		}
	}
	break;

	case ITEM_COSTUME:
	case ITEM_WEAPON:
	case ITEM_ARMOR:
	case ITEM_ROD:
	case ITEM_RING:
	case ITEM_BELT:
	// MINING
	case ITEM_PICK:
	// END_OF_MINING
	{
		if (!item->IsEquipped())
			EquipItem(item);
		else
			UnequipItem(item);
	}
	break;

	/*
	* Dragon Spirit Stones that are not worn cannot be used.
	* If it's a normal cla, you can't send an item use packet about Dragon Spirit
	* Wearing Dragon Spirit Stone is done by item move packet.
	* Extract the worn dragon spirit stone.
	*/
	case ITEM_DS:
	{
		if (!item->IsEquipped())
			return false;

		return DSManager::instance().PullOut(this, NPOS, item);
	}
	break;
	
	case ITEM_SPECIAL_DS:
	{
		if (!item->IsEquipped())
			EquipItem(item);
		else
			UnequipItem(item);
	}
	break;

	case ITEM_FISH:
	{
		if (CArenaManager::instance().IsArenaMap(GetMapIndex()))
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use this item in a duel."));
			return false;
		}

		if (item->GetSubType() == FISH_ALIVE)
			fishing::UseFish(this, item);
	}
	break;

	case ITEM_TREASURE_BOX:
	{
		return false;
		//ChatPacket(CHAT_TYPE_TALKING, LC_TEXT("Closed. You should look for the key."));
	}
	break;

	case ITEM_TREASURE_KEY:
	{
		LPITEM item2;

		if (!GetItem(DestCell) || !(item2 = GetItem(DestCell)))
			return false;

		if (item2->IsExchanging())
			return false;

		if (item2->GetType() != ITEM_TREASURE_BOX)
		{
			ChatPacket(CHAT_TYPE_TALKING, LC_TEXT("This item cannot be opened with a key."));
			return false;
		}

		if (item->GetValue(0) == item2->GetValue(0))
		{
			//ChatPacket(CHAT_TYPE_TALKING, LC_TEXT("That's the right key."));

			if (GiveItemFromSpecialItemGroup(item2->GetVnum()))
			{
				ITEM_MANAGER::instance().RemoveItem(item);
				ITEM_MANAGER::instance().RemoveItem(item2);
			}
			else
			{
				ChatPacket(CHAT_TYPE_TALKING, LC_TEXT("This key does not seem to fit the lock."));
				return false;
			}
		}
		else
		{
			ChatPacket(CHAT_TYPE_TALKING, LC_TEXT("This key does not seem to fit the lock."));
			return false;
		}
	}
	break;

	case ITEM_GIFTBOX:
	{
		DWORD dwBoxVnum = item->GetVnum();

		if (dwBoxVnum == 50033 && LC_IsYMIR())
		{
			if (GetLevel() < 15)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Not available at level 15 and below."));
				return false;
			}
		}

		if ((dwBoxVnum > 51500 && dwBoxVnum < 52000) || (dwBoxVnum >= 50255 && dwBoxVnum <= 50260))
		{
			if (!(this->DragonSoul_IsQualified()))
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Before you open the Cor Draconis, you have to complete the Dragon Stone quest and activate the Dragon Stone Alchemy."));
				return false;
			}
		}

		if (!GiveItemFromSpecialItemGroup(dwBoxVnum))
		{
			ChatPacket(CHAT_TYPE_TALKING, LC_TEXT("You have not received anything."));
			return false;
		}

		item->SetCount(item->GetCount() - 1);
	}
	break;

	case ITEM_SKILLFORGET:
	{
		if (!item->GetSocket(0))
		{
			ITEM_MANAGER::instance().RemoveItem(item);
			return false;
		}

		DWORD dwVnum = item->GetSocket(0);

		if (SkillLevelDown(dwVnum))
		{
			ITEM_MANAGER::instance().RemoveItem(item);
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have lowered your Skill Level."));
		}
		else
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot lower your Skill Level."));
	}
	break;

	case ITEM_SKILLBOOK:
	{
		if (IsPolymorphed())
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot read a book while you are transformed."));
			return false;
		}

		DWORD dwVnum = 0;

		if (item->GetVnum() == ITEM_SKILLBOOK_VNUM)
		{
			dwVnum = item->GetSocket(0);
		}
		else
		{
			dwVnum = item->GetValue(0);
		}

		if (0 == dwVnum)
		{
			ITEM_MANAGER::instance().RemoveItem(item);
			return false;
		}

		if ( LearnSkillByBook(dwVnum))
		{
			item->SetCount(item->GetCount() - 1);

			int iReadDelay = number(SKILLBOOK_DELAY_MIN, SKILLBOOK_DELAY_MAX);

			if (distribution_test_server)
				iReadDelay /= 3;

			if (LC_IsKorea())
				iReadDelay = 86400;

			SetSkillNextReadTime(dwVnum, get_global_time() + iReadDelay);
		}
	}
	break;

	case ITEM_USE:
	{
#if defined(__SOUL_BIND_SYSTEM__)
		if (item->IsSealed())
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use a soulbound item."));
			return false;
		}
#endif

#if defined(__ACCE_COSTUME_SYSTEM__)
		if (item->IsAcceReverseScroll())
		{
			LPITEM item2 = GetItem(DestCell);
			if (item2)
			{
				if (item2->IsExchanging())
					return false;

				if (item2->IsEquipped())
					return false;

				// NOTE : Acce Reverse Scroll
				// Return here while the scroll (pointer) exists.
				if (CleanAcceAttr(item, item2))
					return true;
			}
		}
#endif

#if defined(__TREASURE_HUNT__)
		if (item->GetVnum() == TREASURE_HUNT_ITEM_TICKET)
		{
			if (CTreasureHuntManager::instance().TryEnterDungeon(this, item))
				return true;
			return false;
		}
#endif

		if (item->GetVnum() > 50800 && item->GetVnum() <= 50820)
		{
			if (test_server)
				sys_log(0, "ADD addtional effect : vnum(%d) subtype(%d)", item->GetOriginalVnum(), item->GetSubType());

			int affect_type = AFFECT_EXP_BONUS_EURO_FREE;
			int apply_type = aApplyInfo[item->GetValue(0)].wPointType;
			int apply_value = item->GetValue(2);
			int apply_duration = item->GetValue(1);

			switch (item->GetSubType())
			{
			case USE_ABILITY_UP:
				if (FindAffect(affect_type, apply_type))
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This effect is already activated."));
					return false;
				}

				{
					switch (item->GetValue(0))
					{
					case APPLY_MOV_SPEED:
					{
						AddAffect(affect_type, apply_type, apply_value, AFF_MOV_SPEED_POTION, apply_duration, 0, true, true);
						break;
					}

					case APPLY_ATT_SPEED:
					{
						AddAffect(affect_type, apply_type, apply_value, AFF_ATT_SPEED_POTION, apply_duration, 0, true, true);
						break;
					}

					case APPLY_STR:
					case APPLY_DEX:
					case APPLY_CON:
					case APPLY_INT:
					case APPLY_CAST_SPEED:
					case APPLY_CRITICAL_PCT:
					case APPLY_PENETRATE_PCT:
					case APPLY_RESIST_MAGIC:
					case APPLY_ATT_GRADE_BONUS:
					case APPLY_DEF_GRADE_BONUS:
#if defined(__CONQUEROR_LEVEL__)
					case APPLY_SUNGMA_STR:
					case APPLY_SUNGMA_HP:
					case APPLY_SUNGMA_MOVE:
					case APPLY_SUNGMA_IMMUNE:
#endif
						AddAffect(affect_type, apply_type, apply_value, 0, apply_duration, 0, true, true);
						break;

					default:
						break;
					}
				}

				if (GetDungeon())
					GetDungeon()->UsePotion(this);

				if (GetWarMap())
					GetWarMap()->UsePotion(this, item);

				item->SetCount(item->GetCount() - 1);
				break;

			case USE_AFFECT:
			{
				if (FindAffect(AFFECT_EXP_BONUS_EURO_FREE, aApplyInfo[item->GetValue(1)].wPointType))
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This effect is already activated."));
				}
				else
				{
					// PC_BANG_ITEM_ADD
					if (item->IsPCBangItem())
					{
						// PC
						if (!CPCBangManager::instance().IsPCBangIP(GetDesc()->GetHostName()))
						{
							// PC
							ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This item can only be used in an Internet cafe."));
							return false;
						}
					}
					// END_PC_BANG_ITEM_ADD

					AddAffect(AFFECT_EXP_BONUS_EURO_FREE, aApplyInfo[item->GetValue(1)].wPointType, item->GetValue(2), 0, item->GetValue(3), 0, false, true);
					item->SetCount(item->GetCount() - 1);
				}
			}
			break;

			case USE_POTION_NODELAY:
			{
				if (CArenaManager::instance().IsArenaMap(GetMapIndex()))
				{
					if (quest::CQuestManager::instance().GetEventFlag("arena_potion_limit") > 0)
					{
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use this in the duel arena."));
						return false;
					}

					switch (item->GetVnum())
					{
					case 70020:
					case 71018:
					case 71019:
					case 71020:
						if (quest::CQuestManager::instance().GetEventFlag("arena_potion_limit_count") < 10000)
						{
							if (m_nPotionLimit <= 0)
							{
								ChatPacket(CHAT_TYPE_INFO, LC_TEXT("That is over the limit."));
								return false;
							}
						}
						break;

					default:
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use this in the duel arena."));
						return false;
						break;
					}
				}

				bool used = false;

				if (item->GetValue(0) != 0) // HP
				{
					if (GetHP() < GetMaxHP())
					{
						PointChange(POINT_HP, item->GetValue(0) * (100 + GetPoint(POINT_POTION_BONUS)) / 100);
						EffectPacket(SE_HPUP_RED);
						used = TRUE;
					}
				}

				if (item->GetValue(1) != 0) // SP
				{
					if (GetSP() < GetMaxSP())
					{
						PointChange(POINT_SP, item->GetValue(1) * (100 + GetPoint(POINT_POTION_BONUS)) / 100);
						EffectPacket(SE_SPUP_BLUE);
						used = TRUE;
					}
				}

				if (item->GetValue(3) != 0) // HP
				{
					if (GetHP() < GetMaxHP())
					{
						PointChange(POINT_HP, item->GetValue(3) * GetMaxHP() / 100);
						EffectPacket(SE_HPUP_RED);
						used = TRUE;
					}
				}

				if (item->GetValue(4) != 0) // SP
				{
					if (GetSP() < GetMaxSP())
					{
						PointChange(POINT_SP, item->GetValue(4) * GetMaxSP() / 100);
						EffectPacket(SE_SPUP_BLUE);
						used = TRUE;
					}
				}

				if (used)
				{
					if (item->GetVnum() == 50085 || item->GetVnum() == 50086)
					{
						if (test_server)
							ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Used Moon Cake or Seed."));
						SetUseSeedOrMoonBottleTime();
					}
					if (GetDungeon())
						GetDungeon()->UsePotion(this);

					if (GetWarMap())
						GetWarMap()->UsePotion(this, item);

					m_nPotionLimit--;

					// RESTRICT_USE_SEED_OR_MOONBOTTLE
					item->SetCount(item->GetCount() - 1);
					// END_RESTRICT_USE_SEED_OR_MOONBOTTLE
				}
			}
			break;
			}

			return true;
		}

		if (item->GetVnum() >= 27863 && item->GetVnum() <= 27883)
		{
			if (CArenaManager::instance().IsArenaMap(GetMapIndex()))
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use this item in a duel."));
				return false;
			}
		}

		if (test_server)
		{
			sys_log(0, "USE_ITEM %s Type %d SubType %d vnum %d", item->GetName(), item->GetType(), item->GetSubType(), item->GetOriginalVnum());
		}

		switch (item->GetSubType())
		{
#if defined(__EXPRESSING_EMOTIONS__)
		case USE_EMOTION_PACK:
		{
			std::random_device rd;
			std::mt19937 gen(rd());
			std::uniform_real_distribution<> dis(60, 77);
			int iSpecialActionID = dis(gen);

			DWORD dwExpireTime = 60 * 60 * 12; // 12h
			DWORD dwDuration = get_global_time() + dwExpireTime;

			char szQuestFlag[20] = "0";
			snprintf(szQuestFlag, sizeof(szQuestFlag), "emotions.expire_%d", iSpecialActionID);

			DWORD dwActionTime = GetQuestFlag(szQuestFlag);
			if (dwActionTime != 0)
				dwDuration = dwActionTime + dwExpireTime;

			SetQuestFlag(szQuestFlag, dwDuration);

			ChatPacket(CHAT_TYPE_COMMAND, "RegisterSpecialEmotion %d %d 1", iSpecialActionID, dwDuration);
			item->SetCount(item->GetCount() - 1);
		}
		break;
#endif

		case USE_TIME_CHARGE_PER:
		{
			LPITEM pDestItem = GetItem(DestCell);
			if (NULL == pDestItem)
				return false;

			if (pDestItem->IsDragonSoul())
			{
				int ret;
				char buf[128];
				if (item->GetVnum() == DRAGON_HEART_VNUM)
				{
					ret = pDestItem->GiveMoreTime_Per((float)item->GetSocket(ITEM_SOCKET_CHARGING_AMOUNT_IDX));
				}
				else
				{
					ret = pDestItem->GiveMoreTime_Per((float)item->GetValue(ITEM_VALUE_CHARGING_AMOUNT_IDX));
				}
				if (ret > 0)
				{
					if (item->GetVnum() == DRAGON_HEART_VNUM)
					{
						sprintf(buf, "Inc %ds by item{VN:%d SOC%d:%d}", ret, item->GetVnum(), ITEM_SOCKET_CHARGING_AMOUNT_IDX, item->GetSocket(ITEM_SOCKET_CHARGING_AMOUNT_IDX));
					}
					else
					{
						sprintf(buf, "Inc %ds by item{VN:%d VAL%d:%d}", ret, item->GetVnum(), ITEM_VALUE_CHARGING_AMOUNT_IDX, item->GetValue(ITEM_VALUE_CHARGING_AMOUNT_IDX));
					}

					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("%d seconds have been added."), ret);
					item->SetCount(item->GetCount() - 1);
					LogManager::instance().ItemLog(this, item, "DS_CHARGING_SUCCESS", buf);
					return true;
				}
				else
				{
					if (item->GetVnum() == DRAGON_HEART_VNUM)
					{
						sprintf(buf, "No change by item{VN:%d SOC%d:%d}", item->GetVnum(), ITEM_SOCKET_CHARGING_AMOUNT_IDX, item->GetSocket(ITEM_SOCKET_CHARGING_AMOUNT_IDX));
					}
					else
					{
						sprintf(buf, "No change by item{VN:%d VAL%d:%d}", item->GetVnum(), ITEM_VALUE_CHARGING_AMOUNT_IDX, item->GetValue(ITEM_VALUE_CHARGING_AMOUNT_IDX));
					}

					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot recharge this Dragon Stone."));
					LogManager::instance().ItemLog(this, item, "DS_CHARGING_FAILED", buf);
					return false;
				}
			}
			else
				return false;
		}
		break;

		case USE_TIME_CHARGE_FIX:
		{
			LPITEM pDestItem = GetItem(DestCell);
			if (NULL == pDestItem)
				return false;

			if (pDestItem->IsDragonSoul())
			{
				int ret = pDestItem->GiveMoreTime_Fix(item->GetValue(ITEM_VALUE_CHARGING_AMOUNT_IDX));
				char buf[128];
				if (ret)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("%d seconds have been added."), ret);
					sprintf(buf, "Increase %ds by item{VN:%d VAL%d:%d}", ret, item->GetVnum(), ITEM_VALUE_CHARGING_AMOUNT_IDX, item->GetValue(ITEM_VALUE_CHARGING_AMOUNT_IDX));
					LogManager::instance().ItemLog(this, item, "DS_CHARGING_SUCCESS", buf);
					item->SetCount(item->GetCount() - 1);
					return true;
				}
				else
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot recharge this Dragon Stone."));
					sprintf(buf, "No change by item{VN:%d VAL%d:%d}", item->GetVnum(), ITEM_VALUE_CHARGING_AMOUNT_IDX, item->GetValue(ITEM_VALUE_CHARGING_AMOUNT_IDX));
					LogManager::instance().ItemLog(this, item, "DS_CHARGING_FAILED", buf);
					return false;
				}
			}
			else
				return false;
		}
		break;

#if defined(__REFINE_ELEMENT_SYSTEM__)
		case USE_ELEMENT_UPGRADE:
		{
			LPITEM pDestItem;
			if (!IsValidItemPosition(DestCell) || !(pDestItem = GetItem(DestCell)))
				return false;
			
			if (pDestItem->IsExchanging() || pDestItem->IsEquipped())
				return false;
			
			if (item->GetValue(0) <= REFINE_ELEMENT_CATEGORY_NONE || item->GetValue(0) >= REFINE_ELEMENT_CATEGORY_MAX)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Cannot be used with this item."));
				return false;
			}

			if (pDestItem->GetType() != ITEM_WEAPON)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Cannot be used with this item."));
				return false;
			}

#if defined(__SOUL_BIND_SYSTEM__)
			if (item->IsSealed())
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use a soulbound item."));
				return false;
			}
#endif
			
			if (pDestItem->GetRefineLevel() < ELEMENT_MIN_REFINE_LEVEL)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The elemental enchantment is only available for +7 weapons or higher."));
				return false;
			}
			
			if (pDestItem->GetRefineElementPlus() == REFINE_ELEMENT_MAX)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The maximum elemental enchantment level has already been reached."));
				return false;
			}
			
			if (pDestItem->GetRefineElementType() > 0 && pDestItem->GetRefineElementType() != item->GetValue(0))
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The item already has another element."));
				return false;
			}
			
			if (GetGold() < REFINE_ELEMENT_UPGRADE_YANG)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Not enough Yang."));
				return false;
			}
			
			if (!CanHandleItem() || IsUnderRefine())
				return false;
			
			RefineElementInformation(item->GetCell(), pDestItem->GetCell(), REFINE_ELEMENT_TYPE_UPGRADE);
			return true;
		}
		break;
			
		case USE_ELEMENT_DOWNGRADE:
		{
			LPITEM pDestItem;
			if (!IsValidItemPosition(DestCell) || !(pDestItem = GetItem(DestCell)))
				return false;
			
			if (pDestItem->IsExchanging() || pDestItem->IsEquipped())
				return false;

			if (pDestItem->GetType() != ITEM_WEAPON)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Cannot be used with this item."));
				return false;
			}

#if defined(__SOUL_BIND_SYSTEM__)
			if (item->IsSealed())
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use a soulbound item."));
				return false;
			}
#endif

			if (!pDestItem->GetRefineElementPlus())
				return false;
			
			if (GetGold() < REFINE_ELEMENT_DOWNGRADE_YANG)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Not enough Yang."));
				return false;
			}
			
			if (!CanHandleItem() || IsUnderRefine())
				return false;
			
			RefineElementInformation(item->GetCell(), pDestItem->GetCell(), REFINE_ELEMENT_TYPE_DOWNGRADE);
			return true;
		}
		break;
			
		case USE_ELEMENT_CHANGE:
		{
			LPITEM pDestItem;
			if (!IsValidItemPosition(DestCell) || !(pDestItem = GetItem(DestCell)))
				return false;
			
			if (pDestItem->IsExchanging() || pDestItem->IsEquipped())
				return false;

			if (pDestItem->GetType() != ITEM_WEAPON)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Cannot be used with this item."));
				return false;
			}

#if defined(__SOUL_BIND_SYSTEM__)
			if (item->IsSealed())
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use a soulbound item."));
				return false;
			}
#endif

			if (!pDestItem->GetRefineElementPlus())
				return false;
			
			if (GetGold() < REFINE_ELEMENT_CHANGE_YANG)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Not enough Yang."));
				return false;
			}
			
			if (!CanHandleItem() || IsUnderRefine())
				return false;
			
			RefineElementInformation(item->GetCell(), pDestItem->GetCell(), REFINE_ELEMENT_TYPE_CHANGE);
			return true;
		}
		break;
#endif

		case USE_SPECIAL:
			switch (item->GetVnum())
			{
#if defined(__CHANGE_LOOK_SYSTEM__)
			case CHANGE_LOOK_REVERSAL:
				LPITEM item2;
				if (!IsValidItemPosition(DestCell) || !(item2 = GetItem(DestCell)))
					return false;

				if (item2->IsExchanging())
					return false;

				if (item2->isLocked())
					return false;

				if (item2->GetTransmutationVnum() == 0)
					return false;

				item2->SetTransmutationVnum(0);
				item2->UpdatePacket();

				item->SetCount(item->GetCount() - 1);
				break;
#endif
#if defined(__RESEARCHER_ELIXIR__)
			// RESEARCHER_ELIXIR
			case 39023:
			case 71035:
			case 76020:
			{
				if (FindAffect(AFFECT_RESEARCHER_ELIXIR))
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This effect is already activated."));
					return false;
				}

				AddAffect(AFFECT_RESEARCHER_ELIXIR, APPLY_NONE, 0, AFF_NONE, INFINITE_AFFECT_DURATION, 0, true);
				item->SetCount(item->GetCount() - 1);
				return true;
			}
			break;
			// END_RESEARCHER_ELIXIR
#endif
#if defined(__SOUL_BIND_SYSTEM__)
			case 50263:
			{
				if (!g_bSoulBind)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot soulbind items on this server."));
					return false;
				}

				LPITEM item2;
				if (!IsValidItemPosition(DestCell) || !(item2 = GetItem(DestCell)))
					return false;

				if (item2->IsEquipped() || item2->IsExchanging())
					return false;

				if (item2->IsSealed())
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This item is already soulbound."));
					return false;
				}

				if (item2->GetType() != ITEM_WEAPON &&
					item2->GetType() != ITEM_ARMOR &&
					item2->GetType() != ITEM_COSTUME &&
					item2->GetType() != ITEM_RING &&
					item2->GetType() != ITEM_BELT &&
					item2->GetType() != ITEM_DS)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot bind this item to your soul."));
					return false;
				}

				item2->SetSoulBind();
				//ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Item binded."));
				{
					char buf[21];
					snprintf(buf, sizeof(buf), "%u", item2->GetID());
					LogManager::instance().ItemLog(this, item, "ITEM_BIND_SUCCESS", buf);
				}
				item->SetCount(item->GetCount() - 1);
			}
			break;

			case 50264:
			{
				LPITEM item2;
				if (!IsValidItemPosition(DestCell) || !(item2 = GetItem(DestCell)))
					return false;

				if (item2->isLocked() || item2->IsEquipped())
					return false;

				if (item2->GetSealedTime() >= 0)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The soulbind on this item is already in the process of being removed."));
					return false;
				}

				long duration = 72 * 60 * 60;
				item2->SetSoulBind(time(0) + duration);
				item2->StartUnbindTimerExpireEvent();
				//ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Item unbinded."));
				{
					char buf[21];
					snprintf(buf, sizeof(buf), "%u", item2->GetID());
					LogManager::instance().ItemLog(this, item, "ITEM_UNBIND_SUCCESS", buf);
				}
				item->SetCount(item->GetCount() - 1);
			}
			break;
#endif

			case ITEM_NOG_POCKET:
			{
				if (FindAffect(AFFECT_NOG_ABILITY))
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This effect is already activated."));
					return false;
				}
				long time = item->GetValue(0);
				long moveSpeedPer = item->GetValue(1);
				long attPer = item->GetValue(2);
				long expPer = item->GetValue(3);
				AddAffect(AFFECT_NOG_ABILITY, POINT_MOV_SPEED, moveSpeedPer, AFF_MOV_SPEED_POTION, time, 0, true, true);
				AddAffect(AFFECT_NOG_ABILITY, POINT_MALL_ATTBONUS, attPer, AFF_NONE, time, 0, true, true);
				AddAffect(AFFECT_NOG_ABILITY, POINT_MALL_EXPBONUS, expPer, AFF_NONE, time, 0, true, true);
				item->SetCount(item->GetCount() - 1);
			}
			break;

			case ITEM_RAMADAN_CANDY:
			{
				long time = item->GetValue(0);
				long moveSpeedPer = item->GetValue(1);
				long attPer = item->GetValue(2);
				long expPer = item->GetValue(3);
				AddAffect(AFFECT_RAMADAN_ABILITY, POINT_MOV_SPEED, moveSpeedPer, AFF_MOV_SPEED_POTION, time, 0, true, true);
				AddAffect(AFFECT_RAMADAN_ABILITY, POINT_MALL_ATTBONUS, attPer, AFF_NONE, time, 0, true, true);
				AddAffect(AFFECT_RAMADAN_ABILITY, POINT_MALL_EXPBONUS, expPer, AFF_NONE, time, 0, true, true);
				item->SetCount(item->GetCount() - 1);
			}
			break;

			case ITEM_MARRIAGE_RING:
			{
				marriage::TMarriage* pMarriage = marriage::CManager::instance().Get(GetPlayerID());
				if (pMarriage)
				{
					if (pMarriage->ch1 != NULL)
					{
						if (CArenaManager::instance().IsArenaMap(pMarriage->ch1->GetMapIndex()))
						{
							ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use this item in a duel."));
							break;
						}
					}

					if (pMarriage->ch2 != NULL)
					{
						if (CArenaManager::instance().IsArenaMap(pMarriage->ch2->GetMapIndex()))
						{
							ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use this item in a duel."));
							break;
						}
					}

					int consumeSP = CalculateConsumeSP(this);

					if (consumeSP < 0)
						return false;

					PointChange(POINT_SP, -consumeSP, false);

					WarpToPID(pMarriage->GetOther(GetPlayerID()));
				}
				else
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot wear a Wedding Ring if you are not married."));
			}
			break;

			case UNIQUE_ITEM_CAPE_OF_COURAGE:
			case 70057:
			case REWARD_BOX_UNIQUE_ITEM_CAPE_OF_COURAGE:
				AggregateMonster();
				if (!g_bUnlimitedCapeOfCourage)
					item->SetCount(item->GetCount() - 1);
				break;

			case UNIQUE_ITEM_WHITE_FLAG:
				ForgetMyAttacker();
				item->SetCount(item->GetCount() - 1);
				break;

			case UNIQUE_ITEM_TREASURE_BOX:
				break;

			case 30093:
			case 30094:
			case 30095:
			case 30096:
			{
				const int MAX_BAG_INFO = 26;
				static struct LuckyBagInfo
				{
					DWORD count;
					int prob;
					DWORD vnum;
				} b1[MAX_BAG_INFO] =
				{
					{ 1000, 302, 1 },
					{ 10, 150, 27002 },
					{ 10, 75, 27003 },
					{ 10, 100, 27005 },
					{ 10, 50, 27006 },
					{ 10, 80, 27001 },
					{ 10, 50, 27002 },
					{ 10, 80, 27004 },
					{ 10, 50, 27005 },
					{ 1, 10, 50300 },
					{ 1, 6, 92 },
					{ 1, 2, 132 },
					{ 1, 6, 1052 },
					{ 1, 2, 1092 },
					{ 1, 6, 2082 },
					{ 1, 2, 2122 },
					{ 1, 6, 3082 },
					{ 1, 2, 3122 },
					{ 1, 6, 5052 },
					{ 1, 2, 5082 },
					{ 1, 6, 7082 },
					{ 1, 2, 7122 },
					{ 1, 1, 11282 },
					{ 1, 1, 11482 },
					{ 1, 1, 11682 },
					{ 1, 1, 11882 },
				};

				struct LuckyBagInfo b2[MAX_BAG_INFO] =
				{
					{ 1000, 302, 1 },
					{ 10, 150, 27002 },
					{ 10, 75, 27002 },
					{ 10, 100, 27005 },
					{ 10, 50, 27005 },
					{ 10, 80, 27001 },
					{ 10, 50, 27002 },
					{ 10, 80, 27004 },
					{ 10, 50, 27005 },
					{ 1, 10, 50300 },
					{ 1, 6, 92 },
					{ 1, 2, 132 },
					{ 1, 6, 1052 },
					{ 1, 2, 1092 },
					{ 1, 6, 2082 },
					{ 1, 2, 2122 },
					{ 1, 6, 3082 },
					{ 1, 2, 3122 },
					{ 1, 6, 5052 },
					{ 1, 2, 5082 },
					{ 1, 6, 7082 },
					{ 1, 2, 7122 },
					{ 1, 1, 11282 },
					{ 1, 1, 11482 },
					{ 1, 1, 11682 },
					{ 1, 1, 11882 },
				};

				LuckyBagInfo* bi = NULL;
				if (LC_IsHongKong())
					bi = b2;
				else
					bi = b1;

				int pct = number(1, 1000);

				int i;
				for (i = 0; i < MAX_BAG_INFO; i++)
				{
					if (pct <= bi[i].prob)
						break;
					pct -= bi[i].prob;
				}
				if (i >= MAX_BAG_INFO)
					return false;

				if (bi[i].vnum == ITEM_SKILLBOOK_VNUM)
				{
					GiveRandomSkillBook();
				}
				else if (bi[i].vnum == 1)
				{
					PointChange(POINT_GOLD, 1000, true);
				}
				else
				{
					AutoGiveItem(bi[i].vnum, bi[i].count);
				}
				ITEM_MANAGER::instance().RemoveItem(item);
			}
			break;

			case 50004:
			{
				if (item->GetSocket(0))
				{
					item->SetSocket(0, item->GetSocket(0) + 1);
				}
				else
				{
					int iMapIndex = GetMapIndex();

					PIXEL_POSITION pos;

					if (SECTREE_MANAGER::instance().GetRandomLocation(iMapIndex, pos, 700))
					{
						item->SetSocket(0, 1);
						item->SetSocket(1, pos.x);
						item->SetSocket(2, pos.y);
					}
					else
					{
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use the Event Detector from this position."));
						return false;
					}
				}

				int dist = 0;
				float distance = (DISTANCE_SQRT(GetX() - item->GetSocket(1), GetY() - item->GetSocket(2)));

				if (distance < 1000.0f)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The Event Detector vanished in a mysterious light."));

					struct TEventStoneInfo
					{
						DWORD dwVnum;
						int count;
						int prob;
					};
					const int EVENT_STONE_MAX_INFO = 15;
					TEventStoneInfo info_10[EVENT_STONE_MAX_INFO] =
					{
						{ 27001, 10, 8 },
						{ 27004, 10, 6 },
						{ 27002, 10, 12 },
						{ 27005, 10, 12 },
						{ 27100, 1, 9 },
						{ 27103, 1, 9 },
						{ 27101, 1, 10 },
						{ 27104, 1, 10 },
						{ 27999, 1, 12 },

						{ 25040, 1, 4 },

						{ 27410, 1, 0 },
						{ 27600, 1, 0 },
						{ 25100, 1, 0 },

						{ 50001, 1, 0 },
						{ 50003, 1, 1 },
					};
					TEventStoneInfo info_7[EVENT_STONE_MAX_INFO] =
					{
						{ 27001, 10, 1 },
						{ 27004, 10, 1 },
						{ 27004, 10, 9 },
						{ 27005, 10, 9 },
						{ 27100, 1, 5 },
						{ 27103, 1, 5 },
						{ 27101, 1, 10 },
						{ 27104, 1, 10 },
						{ 27999, 1, 14 },

						{ 25040, 1, 5 },

						{ 27410, 1, 5 },
						{ 27600, 1, 5 },
						{ 25100, 1, 5 },

						{ 50001, 1, 0 },
						{ 50003, 1, 5 },

					};
					TEventStoneInfo info_4[EVENT_STONE_MAX_INFO] =
					{
						{ 27001, 10, 0 },
						{ 27004, 10, 0 },
						{ 27002, 10, 0 },
						{ 27005, 10, 0 },
						{ 27100, 1, 0 },
						{ 27103, 1, 0 },
						{ 27101, 1, 0 },
						{ 27104, 1, 0 },
						{ 27999, 1, 25 },

						{ 25040, 1, 0 },

						{ 27410, 1, 0 },
						{ 27600, 1, 0 },
						{ 25100, 1, 15 },

						{ 50001, 1, 10 },
						{ 50003, 1, 50 },

					};

					{
						TEventStoneInfo* info;
						if (item->GetSocket(0) <= 4)
							info = info_4;
						else if (item->GetSocket(0) <= 7)
							info = info_7;
						else
							info = info_10;

						int prob = number(1, 100);

						for (int i = 0; i < EVENT_STONE_MAX_INFO; ++i)
						{
							if (!info[i].prob)
								continue;

							if (prob <= info[i].prob)
							{
								if (info[i].dwVnum == 50001)
								{
									DWORD* pdw = M2_NEW DWORD[2];

									pdw[0] = info[i].dwVnum;
									pdw[1] = info[i].count;

									DBManager::instance().ReturnQuery(QID_LOTTO, GetPlayerID(), pdw,
										"INSERT INTO lotto_list VALUES(0, 'server%s', %u, NOW())",
										get_table_postfix(), GetPlayerID());
								}
								else
									AutoGiveItem(info[i].dwVnum, info[i].count);

								break;
							}
							prob -= info[i].prob;
						}
					}

					char chatbuf[CHAT_MAX_LEN + 1];
					int len = snprintf(chatbuf, sizeof(chatbuf), "StoneDetect %u 0 0", (DWORD)GetVID());

					if (len < 0 || len >= (int)sizeof(chatbuf))
						len = sizeof(chatbuf) - 1;

					++len;

					TPacketGCChat pack_chat;
					pack_chat.header = HEADER_GC_CHAT;
					pack_chat.size = sizeof(TPacketGCChat) + len;
					pack_chat.type = CHAT_TYPE_COMMAND;
					pack_chat.id = 0;
					pack_chat.bEmpire = GetDesc()->GetEmpire();
					//pack_chat.id = vid;

					TEMP_BUFFER buf;
					buf.write(&pack_chat, sizeof(TPacketGCChat));
					buf.write(chatbuf, len);

					PacketAround(buf.read_peek(), buf.size());

					ITEM_MANAGER::instance().RemoveItem(item, "REMOVE (DETECT_EVENT_STONE) 1");
					return true;
				}
				else if (distance < 20000)
					dist = 1;
				else if (distance < 70000)
					dist = 2;
				else
					dist = 3;

				const int STONE_DETECT_MAX_TRY = 10;
				if (item->GetSocket(0) >= STONE_DETECT_MAX_TRY)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The Event Detector has vanished."));
					ITEM_MANAGER::instance().RemoveItem(item, "REMOVE (DETECT_EVENT_STONE) 0");
					AutoGiveItem(27002);
					return true;
				}

				if (dist)
				{
					char chatbuf[CHAT_MAX_LEN + 1];
					int len = snprintf(chatbuf, sizeof(chatbuf),
						"StoneDetect %u %d %d",
						(DWORD)GetVID(), dist, (int)GetDegreeFromPositionXY(GetX(), item->GetSocket(2), item->GetSocket(1), GetY()));

					if (len < 0 || len >= (int)sizeof(chatbuf))
						len = sizeof(chatbuf) - 1;

					++len;

					TPacketGCChat pack_chat;
					pack_chat.header = HEADER_GC_CHAT;
					pack_chat.size = sizeof(TPacketGCChat) + len;
					pack_chat.type = CHAT_TYPE_COMMAND;
					pack_chat.id = 0;
					pack_chat.bEmpire = GetDesc()->GetEmpire();
					//pack_chat.id = vid;

					TEMP_BUFFER buf;
					buf.write(&pack_chat, sizeof(TPacketGCChat));
					buf.write(chatbuf, len);

					PacketAround(buf.read_peek(), buf.size());
				}
			}
			break;

			case 27989:
			case 76006:
			{
				LPSECTREE_MAP pMap = SECTREE_MANAGER::instance().GetMap(GetMapIndex());

				if (pMap != NULL)
				{
					item->SetSocket(0, item->GetSocket(0) + 1);

					FFindStone f;

					// <Factor> SECTREE::for_each -> SECTREE::for_each_entity
					pMap->for_each(f);

					if (f.m_mapStone.size() > 0)
					{
						std::map<DWORD, LPCHARACTER>::iterator stone = f.m_mapStone.begin();

						DWORD max = UINT_MAX;
						LPCHARACTER pTarget = stone->second;

						while (stone != f.m_mapStone.end())
						{
							DWORD dist = (DWORD)DISTANCE_SQRT(GetX() - stone->second->GetX(), GetY() - stone->second->GetY());

							if (dist != 0 && max > dist)
							{
								max = dist;
								pTarget = stone->second;
							}
							++stone;
						}

						if (pTarget != NULL)
						{
							int val = 3;

							if (max < 10000) val = 2;
							else if (max < 70000) val = 1;

							ChatPacket(CHAT_TYPE_COMMAND, "StoneDetect %u %d %d", (DWORD)GetVID(), val,
								(int)GetDegreeFromPositionXY(GetX(), pTarget->GetY(), pTarget->GetX(), GetY()));
						}
						else
						{
							ChatPacket(CHAT_TYPE_INFO, LC_TEXT("There is currently no Metin Stone on this map."));
						}
					}
					else
					{
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("There is currently no Metin Stone on this map."));
					}

					if (item->GetSocket(0) >= 6)
					{
						ChatPacket(CHAT_TYPE_COMMAND, "StoneDetect %u 0 0", (DWORD)GetVID());
						ITEM_MANAGER::instance().RemoveItem(item);
					}
				}
				break;
			}
			break;

#if defined(__DAWNMIST_DUNGEON__)
			// Guard Compass
			case 79602:
			{
				if (GetMapIndex() != 354)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This action is not possible on this map."));
					return false;
				}

				LPSECTREE_MAP pMap = SECTREE_MANAGER::Instance().GetMap(GetMapIndex());

				if (pMap != nullptr)
				{
					item->SetSocket(0, item->GetSocket(0) + 1);

					FFindMobVnum f(6405);

					// <Factor> SECTREE::for_each -> SECTREE::for_each_entity
					pMap->for_each(f);

					if (f.m_mapVID.size() > 0)
					{
						std::map<DWORD, LPCHARACTER>::iterator mapList = f.m_mapVID.begin();

						DWORD max = UINT_MAX;
						LPCHARACTER pTarget = mapList->second;

						while (mapList != f.m_mapVID.end())
						{
							const DWORD dist = (DWORD)DISTANCE_SQRT(GetX() - mapList->second->GetX(), GetY() - mapList->second->GetY());

							if (dist != 0 && max > dist)
							{
								max = dist;
								pTarget = mapList->second;
							}
							mapList++;
						}

						if (pTarget != nullptr)
						{
							int val = 3;

							if (max < 10000)
								val = 2;
							else if (max < 70000)
								val = 1;

							ChatPacket(CHAT_TYPE_COMMAND, "StoneDetect %u %d %d", (DWORD)GetVID(), val,
								(int)GetDegreeFromPositionXY(GetX(), pTarget->GetY(), pTarget->GetX(), GetY()));
						}
						else
						{
							ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The Compass was used, but the Guard wasn’t found."));
						}
					}
					else
					{
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The Compass was used, but the Guard wasn’t found."));
					}

					if (item->GetSocket(0) >= 6)
					{
						ChatPacket(CHAT_TYPE_COMMAND, "StoneDetect %u 0 0", (DWORD)GetVID());

						// Remove Item
						item->SetCount(item->GetCount() - 1);
						item->SetSocket(0, item->GetSocket(0) - 6);
						// ITEM_MANAGER::Instance().RemoveItem(item);
					}
				}
				break;
			}
			break;
#endif

			case 27996: // Giftflasche
			{
				item->SetCount(item->GetCount() - 1);
				AttackedByPoison(nullptr);
			}
			break;

			case fishing::SHELLFISH_VNUM:
			{
				item->SetCount(item->GetCount() - 1);

				int r = number(1, 100);

				if (r <= 50)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You find a simple Piece of Stone in the Clam."));
					AutoGiveItem(fishing::STONEPIECE_VNUM);
				}
				else
				{
					const int prob_table[] =
					{
						95, 97, 99, 99
					};

					if (r <= prob_table[0])
					{
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The Clam has vanished."));
					}
					else if (r <= prob_table[1])
					{
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("There is a White Pearl inside the Clam."));
						AutoGiveItem(fishing::WHITE_PEARL_VNUM);
					}
					else if (r <= prob_table[2])
					{
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("There is a Blue Pearl inside the Clam."));
						AutoGiveItem(fishing::BLUE_PEARL_VNUM);
					}
					else if (r <= prob_table[3])
					{
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("There is a Blood-Red Pearl inside the Clam."));
						AutoGiveItem(fishing::RED_PEARL_VNUM);
					}
					else
					{
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("There is a Blood-Red Pearl inside the Clam."));
						AutoGiveItem(fishing::RED_PEARL_VNUM);
					}
				}
			}
			break;

			case 71013:
				CreateFly(number(FLY_FIREWORK1, FLY_FIREWORK6), this);
				item->SetCount(item->GetCount() - 1);
				break;

#if defined(__CONQUEROR_LEVEL__)
			case 38020: // SungMa Premium Buff
			{
				const DWORD dwAccID = GetDesc()->GetAccountTable().id;
				db_clientdesc->DBPacket(HEADER_GD_REQUEST_SUNGMA_PREMIUM, GetDesc()->GetHandle(), &dwAccID, sizeof(DWORD));
				item->SetCount(item->GetCount() - 1);
			}
			break;
#endif

			case 50100:
			case 50101:
			case 50102:
			case 50103:
			case 50104:
			case 50105:
			case 50106:
				CreateFly(item->GetVnum() - 50100 + FLY_FIREWORK1, this);
				item->SetCount(item->GetCount() - 1);
				break;

			case 50200:
				if (LC_IsYMIR() || LC_IsKorea())
				{
					if (IS_BOTARYABLE_ZONE(GetMapIndex()))
					{
#if defined(__PREMIUM_PRIVATE_SHOP__)
						if (IsPrivateShopOwner())
						{
							ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Close your current personal shop before opening a new one."));
							return false;
						}

						OpenPrivateShopPanel();
#else
						__OpenPrivateShop();
#endif
					}
					else
					{
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot open a warehouse in this area."));
					}
				}
				else
				{
#if defined(__PREMIUM_PRIVATE_SHOP__)
				if (IsPrivateShopOwner())
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Close your current personal shop before opening a new one."));
					return false;
				}

				OpenPrivateShopPanel();
#else
				__OpenPrivateShop();
#endif
				}
				break;
				
#if defined(__PREMIUM_PRIVATE_SHOP__)
			case 71221:
			{
				if (IsPrivateShopOwner())
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Close your current personal shop before opening a new one."));
					return false;
				}

				OpenPrivateShopPanel();
				ChatPacket(CHAT_TYPE_COMMAND, "SetPrivateShopPremiumBuild");
			} break;

			case 60004:
			{
				OpenShopSearch(MODE_LOOKING);
			} break;

			case 60005:
			{
				OpenShopSearch(MODE_TRADING);
			} break;
#endif

			case fishing::FISH_MIND_PILL_VNUM:
				AddAffect(AFFECT_FISH_MIND_PILL, POINT_NONE, 0, AFF_FISH_MIND, 20 * 60, 0, true);
				item->SetCount(item->GetCount() - 1);
				break;

			case 50301:
			case 50302:
			case 50303:
			{
				if (IsPolymorphed())
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot change your status while you are transformed."));
					return false;
				}

				int lv = GetSkillLevel(SKILL_LEADERSHIP);

				if (lv < item->GetValue(0))
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("It isn't easy to understand this book."));
					return false;
				}

				if (lv >= item->GetValue(1))
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This book will not help you."));
					return false;
				}

				if (LearnSkillByBook(SKILL_LEADERSHIP))
				{
					item->SetCount(item->GetCount() - 1);

					int iReadDelay = number(SKILLBOOK_DELAY_MIN, SKILLBOOK_DELAY_MAX);
					if (distribution_test_server) iReadDelay /= 3;

					SetSkillNextReadTime(SKILL_LEADERSHIP, get_global_time() + iReadDelay);
				}
			}
			break;

			case 50304:
			case 50305:
			case 50306:
			{
				if (IsPolymorphed())
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot read a book while you are transformed."));
					return false;
				}

				if (GetSkillLevel(SKILL_COMBO) == 0 && GetLevel() < 30)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You need to have a minimum level of 30 to understand this book."));
					return false;
				}

				if (GetSkillLevel(SKILL_COMBO) == 1 && GetLevel() < 50)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You need a minimum level of 50 to understand this book."));
					return false;
				}

				if (GetSkillLevel(SKILL_COMBO) >= 2)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You can't train any more Combos."));
					return false;
				}

				int iPct = item->GetValue(0);

				if (LearnSkillByBook(SKILL_COMBO, iPct))
				{
					item->SetCount(item->GetCount() - 1);

					int iReadDelay = number(SKILLBOOK_DELAY_MIN, SKILLBOOK_DELAY_MAX);
					if (distribution_test_server) iReadDelay /= 3;

					SetSkillNextReadTime(SKILL_COMBO, get_global_time() + iReadDelay);
				}
			}
			break;
			case 50311:
			case 50312:
			case 50313:
			{
				if (IsPolymorphed())
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot read a book while you are transformed."));
					return false;
				}

				DWORD dwSkillVnum = item->GetValue(0);
				int iPct = MINMAX(0, item->GetValue(1), 100);
				if (GetSkillLevel(dwSkillVnum) >= 20 || dwSkillVnum - SKILL_LANGUAGE1 + 1 == GetEmpire())
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You already understand this language."));
					return false;
				}

				if (LearnSkillByBook(dwSkillVnum, iPct))
				{
					item->SetCount(item->GetCount() - 1);

					int iReadDelay = number(SKILLBOOK_DELAY_MIN, SKILLBOOK_DELAY_MAX);
					if (distribution_test_server) iReadDelay /= 3;

					SetSkillNextReadTime(dwSkillVnum, get_global_time() + iReadDelay);
				}
			}
			break;

			case 50061:
			{
				if (IsPolymorphed())
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot read a book while you are transformed."));
					return false;
				}

				DWORD dwSkillVnum = item->GetValue(0);
				int iPct = MINMAX(0, item->GetValue(1), 100);

				if (GetSkillLevel(dwSkillVnum) >= 10)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot improve this skill any further."));
					return false;
				}

				if (LearnSkillByBook(dwSkillVnum, iPct))
				{
					item->SetCount(item->GetCount() - 1);

					int iReadDelay = number(SKILLBOOK_DELAY_MIN, SKILLBOOK_DELAY_MAX);
					if (distribution_test_server) iReadDelay /= 3;

					SetSkillNextReadTime(dwSkillVnum, get_global_time() + iReadDelay);
				}
			}
			break;

			case 50314: case 50315: case 50316:
			case 50323: case 50324:
			case 50325: case 50326:
			{
				if (IsPolymorphed())
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot change your status while you are transformed."));
					return false;
				}

				int iSkillLevelLowLimit = item->GetValue(0);
				int iSkillLevelHighLimit = item->GetValue(1);
				int iPct = MINMAX(0, item->GetValue(2), 100);
				int iLevelLimit = item->GetValue(3);
				DWORD dwSkillVnum = 0;

				switch (item->GetVnum())
				{
				case 50314: case 50315: case 50316:
					dwSkillVnum = SKILL_POLYMORPH;
					break;

				case 50323: case 50324:
					dwSkillVnum = SKILL_ADD_HP;
					break;

				case 50325: case 50326:
					dwSkillVnum = SKILL_RESIST_PENETRATE;
					break;

				default:
					return false;
				}

				if (0 == dwSkillVnum)
					return false;

				if (GetLevel() < iLevelLimit)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have to improve your Level to read this Book."));
					return false;
				}

				if (GetSkillLevel(dwSkillVnum) >= 40)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot improve this skill any further."));
					return false;
				}

				if (GetSkillLevel(dwSkillVnum) < iSkillLevelLowLimit)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("It isn't easy to understand this book."));
					return false;
				}

				if (GetSkillLevel(dwSkillVnum) >= iSkillLevelHighLimit)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot train with this Book any more."));
					return false;
				}

				if (LearnSkillByBook(dwSkillVnum, iPct))
				{
					item->SetCount(item->GetCount() - 1);

					int iReadDelay = number(SKILLBOOK_DELAY_MIN, SKILLBOOK_DELAY_MAX);
					if (distribution_test_server) iReadDelay /= 3;

					SetSkillNextReadTime(dwSkillVnum, get_global_time() + iReadDelay);
				}
			}
			break;

			case 50902:
			case 50903:
			case 50904:
			{
				if (IsPolymorphed())
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot read a book while you are transformed."));
					return false;
				}

				DWORD dwSkillVnum = SKILL_CREATE;
				int iPct = MINMAX(0, item->GetValue(1), 100);

				if (GetSkillLevel(dwSkillVnum) >= 40)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot improve this skill any further."));
					return false;
				}

				if (LearnSkillByBook(dwSkillVnum, iPct))
				{
					item->SetCount(item->GetCount() - 1);

					int iReadDelay = number(SKILLBOOK_DELAY_MIN, SKILLBOOK_DELAY_MAX);
					if (distribution_test_server) iReadDelay /= 3;

					SetSkillNextReadTime(dwSkillVnum, get_global_time() + iReadDelay);

					if (test_server)
					{
						ChatPacket(CHAT_TYPE_INFO, "[TEST_SERVER] Success to learn skill ");
					}
				}
				else
				{
					if (test_server)
					{
						ChatPacket(CHAT_TYPE_INFO, "[TEST_SERVER] Failed to learn skill ");
					}
				}
			}
			break;

			// MINING
			case ITEM_MINING_SKILL_TRAIN_BOOK:
			{
				if (IsPolymorphed())
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot read a book while you are transformed."));
					return false;
				}

				DWORD dwSkillVnum = SKILL_MINING;
				int iPct = MINMAX(0, item->GetValue(1), 100);

				if (GetSkillLevel(dwSkillVnum) >= 40)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot improve this skill any further."));
					return false;
				}

				if (LearnSkillByBook(dwSkillVnum, iPct))
				{
					item->SetCount(item->GetCount() - 1);

					int iReadDelay = number(SKILLBOOK_DELAY_MIN, SKILLBOOK_DELAY_MAX);
					if (distribution_test_server) iReadDelay /= 3;

					SetSkillNextReadTime(dwSkillVnum, get_global_time() + iReadDelay);
				}
			}
			break;
			// END_OF_MINING

			case ITEM_HORSE_SKILL_TRAIN_BOOK:
			{
				if (IsPolymorphed())
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot read a book while you are transformed."));
					return false;
				}

				DWORD dwSkillVnum = SKILL_HORSE;
				int iPct = MINMAX(0, item->GetValue(1), 100);

				if (GetLevel() < 50)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You need a minimum level of 50 to get riding training."));
					return false;
				}

				if (!test_server && get_global_time() < GetSkillNextReadTime(dwSkillVnum))
				{
					if (FindAffect(AFFECT_SKILL_NO_BOOK_DELAY))
					{
						RemoveAffect(AFFECT_SKILL_NO_BOOK_DELAY);
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have escaped the evil ghost curse with the help of an Exorcism Scroll."));
					}
					else
					{
						SkillLearnWaitMoreTimeMessage(GetSkillNextReadTime(dwSkillVnum) - get_global_time());
						return false;
					}
				}

				if (GetPoint(POINT_HORSE_SKILL) >= 20 ||
					GetSkillLevel(SKILL_HORSE_WILDATTACK) + GetSkillLevel(SKILL_HORSE_CHARGE) + GetSkillLevel(SKILL_HORSE_ESCAPE) >= 60 ||
					GetSkillLevel(SKILL_HORSE_WILDATTACK_RANGE) + GetSkillLevel(SKILL_HORSE_CHARGE) + GetSkillLevel(SKILL_HORSE_ESCAPE) >= 60)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot read any more Riding Guides."));
					return false;
				}

				if (number(1, 100) <= iPct)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You read the Horse Riding Manual and received a Riding Point."));
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You can use this point to improve your riding skill!"));
					PointChange(POINT_HORSE_SKILL, 1);

					int iReadDelay = number(SKILLBOOK_DELAY_MIN, SKILLBOOK_DELAY_MAX);
					if (distribution_test_server) iReadDelay /= 3;

					if (!test_server)
						SetSkillNextReadTime(dwSkillVnum, get_global_time() + iReadDelay);
				}
				else
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You did not understand the riding guide."));
				}

				ITEM_MANAGER::instance().RemoveItem(item);
			}
			break;

			case 70102:
			case 70103:
			{
				if (GetAlignment() >= 0)
					return false;

				int delta = MIN(-GetAlignment(), item->GetValue(0));

				sys_log(0, "%s ALIGNMENT ITEM %d", GetName(), delta);

				UpdateAlignment(delta);
				item->SetCount(item->GetCount() - 1);

				if (delta / 10 > 0)
				{
					ChatPacket(CHAT_TYPE_TALKING, LC_TEXT("Your mind is clear. You can concentrate really well now."));
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Your rank has increased by %d points."), delta / 10);
				}
			}
			break;

			case 71107:
			{
				int val = item->GetValue(0);
				int interval = item->GetValue(1);
				quest::PC* pPC = quest::CQuestManager::instance().GetPC(GetPlayerID());
				int last_use_time = pPC->GetFlag("mythical_peach.last_use_time");

				if (get_global_time() - last_use_time < interval * 60 * 60)
				{
					if (test_server == false)
					{
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Cannot be used yet."));
						return false;
					}
					else
					{
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The time limit on the test server has been exceeded."));
					}
				}

				if (GetAlignment() == 200000)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The rank points cannot be increased further."));
					return false;
				}

				if (200000 - GetAlignment() < val * 10)
				{
					val = (200000 - GetAlignment()) / 10;
				}

				int old_alignment = GetAlignment() / 10;

				UpdateAlignment(val * 10);

				item->SetCount(item->GetCount() - 1);
				pPC->SetFlag("mythical_peach.last_use_time", get_global_time());

				ChatPacket(CHAT_TYPE_TALKING, LC_TEXT("Your mind is clear. You can concentrate really well now."));
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Your rank has increased by %d points."), val);

				char buf[256 + 1];
				snprintf(buf, sizeof(buf), "%d %d", old_alignment, GetAlignment() / 10);
				LogManager::instance().CharLog(this, val, "MYTHICAL_PEACH", buf);
			}
			break;

			case 71109:
			case 72719:
			{
				LPITEM item2;

				if (!IsValidItemPosition(DestCell) || !(item2 = GetItem(DestCell)))
					return false;

				if (item2->IsExchanging())
					return false;

				if (item2->GetSocketCount() == 0)
					return false;

				if (item2->IsEquipped())
					return false;

				switch (item2->GetType())
				{
				case ITEM_WEAPON:
					break;
				case ITEM_ARMOR:
					switch (item2->GetSubType())
					{
					case ARMOR_EAR:
					case ARMOR_WRIST:
					case ARMOR_NECK:
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("There is no stone available for removal."));
						return false;
					}
					break;

				default:
					return false;
				}

				std::stack<long> socket;

#if defined(__ITEM_SOCKET6__)
				for (int i = 0; i < METIN_SOCKET_MAX_NUM; ++i)
					socket.push(item2->GetSocket(i));
	
				int idx = METIN_SOCKET_MAX_NUM - 1;
#else
				for (int i = 0; i < ITEM_SOCKET_MAX_NUM; ++i)
					socket.push(item2->GetSocket(i));

				int idx = ITEM_SOCKET_MAX_NUM - 1;
#endif

				while (socket.size() > 0)
				{
					if (socket.top() > 2 && socket.top() != ITEM_BROKEN_METIN_VNUM)
						break;

					idx--;
					socket.pop();
				}

				if (socket.size() == 0)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("There is no stone available for removal."));
					return false;
				}

				LPITEM pItemReward = AutoGiveItem(socket.top());

				if (pItemReward != NULL)
				{
					item2->SetSocket(idx, 1);
#if defined(__GLOVE_SYSTEM__)
					if (item2->GetType() == ITEM_ARMOR && item2->GetSubType() == ARMOR_GLOVE)
						item2->SetSocket(idx + 3, 1);
#endif

					char buf[256 + 1];
					snprintf(buf, sizeof(buf), "%s(%u) %s(%u)",
						item2->GetName(), item2->GetID(), pItemReward->GetName(), pItemReward->GetID());
					LogManager::instance().ItemLog(this, item, "USE_DETACHMENT_ONE", buf);

					item->SetCount(item->GetCount() - 1);
				}
			}
			break;

			case 70201:
			case 70202:
			case 70203:
			case 70204:
			case 70205:
			case 70206:
			{
				// NEW_HAIR_STYLE_ADD
				if (GetPart(PART_HAIR) >= 1001)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot dye or bleach your current hairstyle."));
				}
				// END_NEW_HAIR_STYLE_ADD
				else
				{
					quest::CQuestManager& q = quest::CQuestManager::instance();
					quest::PC* pPC = q.GetPC(GetPlayerID());

					if (pPC)
					{
						int last_dye_level = pPC->GetFlag("dyeing_hair.last_dye_level");

						if (last_dye_level == 0 ||
							last_dye_level + 3 <= GetLevel() ||
							item->GetVnum() == 70201)
						{
							SetPart(PART_HAIR, item->GetVnum() - 70201);

							if (item->GetVnum() == 70201)
								pPC->SetFlag("dyeing_hair.last_dye_level", 0);
							else
								pPC->SetFlag("dyeing_hair.last_dye_level", GetLevel());

							item->SetCount(item->GetCount() - 1);
							UpdatePacket();
						}
						else
						{
							ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You need to have reached level %d to be able to dye your hair again."), last_dye_level + 3);
						}
					}
				}
			}
			break;

			case ITEM_NEW_YEAR_GREETING_VNUM:
			{
				if (GiveItemFromSpecialItemGroup(ITEM_NEW_YEAR_GREETING_VNUM))
					item->SetCount(item->GetCount() - 1);
			}
			break;

			case ITEM_VALENTINE_ROSE:
			case ITEM_VALENTINE_CHOCOLATE:
			{
				if (item->GetVnum() == ITEM_VALENTINE_ROSE && SEX_MALE == GET_SEX(this) ||
					item->GetVnum() == ITEM_VALENTINE_CHOCOLATE && SEX_FEMALE == GET_SEX(this))
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This item can only be opened by the another gender."));
					return false;
				}

				if (GiveItemFromSpecialItemGroup(item->GetVnum()))
					item->SetCount(item->GetCount() - 1);
			}
			break;

			case ITEM_WHITEDAY_CANDY:
			case ITEM_WHITEDAY_ROSE:
			{
				if (item->GetVnum() == ITEM_WHITEDAY_CANDY && SEX_MALE == GET_SEX(this) ||
					item->GetVnum() == ITEM_WHITEDAY_ROSE && SEX_FEMALE == GET_SEX(this))
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This item can only be opened by the another gender."));
					return false;
				}

				if (GiveItemFromSpecialItemGroup(item->GetVnum()))
					item->SetCount(item->GetCount() - 1);
			}
			break;

			case 50011:
			{
				if (!GiveItemFromSpecialItemGroup(50011))
				{
					ChatPacket(CHAT_TYPE_TALKING, LC_TEXT("You have not received anything."));
					return false;
				}

				item->SetCount(item->GetCount() - 1);
			}
			break;

			case ITEM_GIVE_STAT_RESET_COUNT_VNUM:
			{
				//PointChange(POINT_GOLD, -iCost);
				PointChange(POINT_STAT_RESET_COUNT, 1);
				item->SetCount(item->GetCount() - 1);
			}
			break;

			case 50107:
			{
				EffectPacket(SE_CHINA_FIREWORK);

				AddAffect(AFFECT_CHINA_FIREWORK, POINT_STUN_PCT, 30, AFF_CHINA_FIREWORK, 5 * 60, 0, true);
				item->SetCount(item->GetCount() - 1);
			}
			break;

			case 50108:
			{
				if (CArenaManager::instance().IsArenaMap(GetMapIndex()))
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use this item in a duel."));
					return false;
				}

				EffectPacket(SE_SPIN_TOP);

				AddAffect(AFFECT_CHINA_FIREWORK, POINT_STUN_PCT, 30, AFF_CHINA_FIREWORK, 5 * 60, 0, true);
				item->SetCount(item->GetCount() - 1);
			}
			break;

			case ITEM_WONSO_BEAN_VNUM:
				PointChange(POINT_HP, GetMaxHP() - GetHP());
				item->SetCount(item->GetCount() - 1);
				break;

			case ITEM_WONSO_SUGAR_VNUM:
				PointChange(POINT_SP, GetMaxSP() - GetSP());
				item->SetCount(item->GetCount() - 1);
				break;

			case ITEM_WONSO_FRUIT_VNUM:
				PointChange(POINT_STAMINA, GetMaxStamina() - GetStamina());
				item->SetCount(item->GetCount() - 1);
				break;

			case ITEM_ELK_VNUM:
			{
				int iGold = item->GetSocket(0);
				ITEM_MANAGER::instance().RemoveItem(item);
#if defined(__CHATTING_WINDOW_SETTINGS__)
				ChatPacket(CHAT_TYPE_MONEY_INFO, LC_TEXT("You have received %d Yang."), iGold);
#else
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have received %d Yang."), iGold);
#endif
				PointChange(POINT_GOLD, iGold);
			}
			break;

			case 70021:
			{
				int HealPrice = quest::CQuestManager::instance().GetEventFlag("MonarchHealGold");
				if (HealPrice == 0)
					HealPrice = 2000000;

				if (CMonarch::instance().HealMyEmpire(this, HealPrice))
				{
					SendNoticeMap("MonarchHealGold", GetMapIndex(), false, EMPIRE_NAME(GetEmpire()));
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The Emperor Blessing is activated."));
				}
			}
			break;

			case 27995:
			{
			}
			break;

			case 71092:
			{
				if (m_pkChrTarget != NULL)
				{
					if (m_pkChrTarget->IsPolymorphed())
					{
						m_pkChrTarget->SetPolymorph(0);
						m_pkChrTarget->RemoveAffect(AFFECT_POLYMORPH);
					}
				}
				else
				{
					if (IsPolymorphed())
					{
						SetPolymorph(0);
						RemoveAffect(AFFECT_POLYMORPH);
					}
				}
			}
			break;

			case ITEM_AUTO_HP_RECOVERY_S:
			case ITEM_AUTO_HP_RECOVERY_M:
			case ITEM_AUTO_HP_RECOVERY_L:
			case ITEM_AUTO_HP_RECOVERY_X:
			case ITEM_AUTO_SP_RECOVERY_S:
			case ITEM_AUTO_SP_RECOVERY_M:
			case ITEM_AUTO_SP_RECOVERY_L:
			case ITEM_AUTO_SP_RECOVERY_X:

			case REWARD_BOX_ITEM_AUTO_SP_RECOVERY_XS:
			case REWARD_BOX_ITEM_AUTO_SP_RECOVERY_S:
			case REWARD_BOX_ITEM_AUTO_HP_RECOVERY_XS:
			case REWARD_BOX_ITEM_AUTO_HP_RECOVERY_S:
			case FUCKING_BRAZIL_ITEM_AUTO_SP_RECOVERY_S:
			case FUCKING_BRAZIL_ITEM_AUTO_HP_RECOVERY_S:
			{
				if (CArenaManager::instance().IsArenaMap(GetMapIndex()))
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use this in the duel arena."));
					return false;
				}

				EAffectTypes type = AFFECT_NONE;
				bool isSpecialPotion = false;

				switch (item->GetVnum())
				{
				case ITEM_AUTO_HP_RECOVERY_X:
					isSpecialPotion = true;

				case ITEM_AUTO_HP_RECOVERY_S:
				case ITEM_AUTO_HP_RECOVERY_M:
				case ITEM_AUTO_HP_RECOVERY_L:
				case REWARD_BOX_ITEM_AUTO_HP_RECOVERY_XS:
				case REWARD_BOX_ITEM_AUTO_HP_RECOVERY_S:
				case FUCKING_BRAZIL_ITEM_AUTO_HP_RECOVERY_S:
					type = AFFECT_AUTO_HP_RECOVERY;
					break;

				case ITEM_AUTO_SP_RECOVERY_X:
					isSpecialPotion = true;

				case ITEM_AUTO_SP_RECOVERY_S:
				case ITEM_AUTO_SP_RECOVERY_M:
				case ITEM_AUTO_SP_RECOVERY_L:
				case REWARD_BOX_ITEM_AUTO_SP_RECOVERY_XS:
				case REWARD_BOX_ITEM_AUTO_SP_RECOVERY_S:
				case FUCKING_BRAZIL_ITEM_AUTO_SP_RECOVERY_S:
					type = AFFECT_AUTO_SP_RECOVERY;
					break;
				}

				if (AFFECT_NONE == type)
					break;

				if (item->GetCount() > 1)
				{
					int pos = GetEmptyInventory(item->GetSize());

					if (-1 == pos)
					{
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("There isn't enough space in your inventory."));
						break;
					}

					item->SetCount(item->GetCount() - 1);

					LPITEM item2 = ITEM_MANAGER::instance().CreateItem(item->GetVnum(), 1);
					item2->AddToCharacter(this, TItemPos(INVENTORY, pos));

					if (item->GetSocket(1) != 0)
					{
						item2->SetSocket(1, item->GetSocket(1));
					}

					item = item2;
				}

				CAffect* pAffect = FindAffect(type);

				if (NULL == pAffect)
				{
					EPointTypes bonus = POINT_NONE;

					if (isSpecialPotion)
					{
						if (type == AFFECT_AUTO_HP_RECOVERY)
						{
							bonus = POINT_MAX_HP_PCT;
						}
						else if (type == AFFECT_AUTO_SP_RECOVERY)
						{
							bonus = POINT_MAX_SP_PCT;
						}
					}

					AddAffect(type, bonus, 4, item->GetID(), INFINITE_AFFECT_DURATION, 0, true, false);

					if (type == AFFECT_AUTO_HP_RECOVERY)
						EffectPacket(SE_AUTO_HPUP);
					else if (type == AFFECT_AUTO_SP_RECOVERY)
						EffectPacket(SE_AUTO_SPUP);

					item->Lock(true);
					item->SetSocket(0, true);

					AutoRecoveryItemProcess(type);
				}
				else
				{
					if (item->GetID() == pAffect->dwFlag)
					{
						RemoveAffect(pAffect);

						item->Lock(false);
						item->SetSocket(0, false);
					}
					else
					{
						LPITEM old = FindItemByID(pAffect->dwFlag);

						if (NULL != old)
						{
							old->Lock(false);
							old->SetSocket(0, false);
						}

						RemoveAffect(pAffect);

						EPointTypes bonus = POINT_NONE;

						if ( isSpecialPotion)
						{
							if (type == AFFECT_AUTO_HP_RECOVERY)
							{
								bonus = POINT_MAX_HP_PCT;
							}
							else if (type == AFFECT_AUTO_SP_RECOVERY)
							{
								bonus = POINT_MAX_SP_PCT;
							}
						}

						AddAffect(type, bonus, 4, item->GetID(), INFINITE_AFFECT_DURATION, 0, true, false);

						item->Lock(true);
						item->SetSocket(0, true);

						AutoRecoveryItemProcess(type);
					}
				}
			}
			break;
			
#if defined(__AURA_COSTUME_SYSTEM__)
			case ITEM_AURA_BOOST_ITEM_VNUM_BASE + ITEM_AURA_BOOST_ERASER:
			{
				LPITEM item2;
				if (!IsValidItemPosition(DestCell) || !(item2 = GetItem(DestCell)))
					return false;

				if (item2->IsExchanging() || item2->IsEquipped())
					return false;

#if defined(__SOUL_BIND_SYSTEM__)
				if (item2->IsSealed())
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot change the attributes of a soulbound item."));
					return false;
				}
#endif

				if (item2->GetSocket(ITEM_SOCKET_AURA_BOOST) == 0)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("<Aura> Aura costumes do not have a boost."));
					return false;
				}

				if (IS_SET(item->GetFlag(), ITEM_FLAG_STACKABLE) && !IS_SET(item->GetAntiFlag(), ITEM_ANTIFLAG_STACK) && item->GetCount() > 1)
					item->SetCount(item->GetCount() - 1);
				else
					ITEM_MANAGER::instance().RemoveItem(item);

				item2->SetSocket(ITEM_SOCKET_AURA_BOOST, 0);
			}
			break;
#endif

#if defined(__GLOVE_SYSTEM__)
			case 72352:
			{
				if (GetQuestFlag("glove_system.can_equip_glove") != 0)
					return false;

				SetQuestFlag("glove_system.can_equip_glove", 1);
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You can now wear gloves."));
				ITEM_MANAGER::Instance().RemoveItem(item);
				return true;
			}
			break;
#endif

#if defined(__SET_ITEM__)
			case ITEM_DELETE_SET_EFFECT:
			{
				LPITEM item2;
				if (!IsValidItemPosition(DestCell) || !(item2 = GetItem(DestCell)))
					return false;
			
				if (item->IsExchanging() || item2->IsExchanging() || item2->IsEquipped())
					return false;
			
				if (item->isLocked() || item2->isLocked())
					return false;
			
				item2->SetItemSetValue(0);
				item2->UpdatePacket();
				item->SetCount(item->GetCount() -1);
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You've deleted your SetEffect!"));
			}
			break;
#endif
			}
			break;

		case USE_CLEAR:
		{
			switch (item->GetVnum())
			{
			case 27124: // Bandage
				RemoveBleeding();
				break;
			case 27874: // Grilled Perch
			default:
				RemoveBadAffect();
				break;
			}
			item->SetCount(item->GetCount() - 1);
		}
		break;

		case USE_INVISIBILITY:
		{
			if (item->GetVnum() == 70026)
			{
				quest::CQuestManager& q = quest::CQuestManager::instance();
				quest::PC* pPC = q.GetPC(GetPlayerID());

				if (pPC != NULL)
				{
					int last_use_time = pPC->GetFlag("mirror_of_disapper.last_use_time");

					if (get_global_time() - last_use_time < 10 * 60)
					{
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Cannot be used yet."));
						return false;
					}

					pPC->SetFlag("mirror_of_disapper.last_use_time", get_global_time());
				}
			}

			AddAffect(AFFECT_INVISIBILITY, POINT_NONE, 0, AFF_INVISIBILITY, 300, 0, true);
			item->SetCount(item->GetCount() - 1);
		}
		break;

		case USE_POTION_NODELAY:
		{
			if (CArenaManager::instance().IsArenaMap(GetMapIndex()))
			{
				if (quest::CQuestManager::instance().GetEventFlag("arena_potion_limit") > 0)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use this in the duel arena."));
					return false;
				}

				switch (item->GetVnum())
				{
				case 70020:
				case 71018:
				case 71019:
				case 71020:
					if (quest::CQuestManager::instance().GetEventFlag("arena_potion_limit_count") < 10000)
					{
						if (m_nPotionLimit <= 0)
						{
							ChatPacket(CHAT_TYPE_INFO, LC_TEXT("That is over the limit."));
							return false;
						}
					}
					break;

				default:
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use this in the duel arena."));
					return false;
				}
			}

			bool used = false;

			if (item->GetValue(0) != 0) // HP
			{
				if (GetHP() < GetMaxHP())
				{
					PointChange(POINT_HP, item->GetValue(0) * (100 + GetPoint(POINT_POTION_BONUS)) / 100);
					EffectPacket(SE_HPUP_RED);
					used = TRUE;
				}
			}

			if (item->GetValue(1) != 0) // SP
			{
				if (GetSP() < GetMaxSP())
				{
					PointChange(POINT_SP, item->GetValue(1) * (100 + GetPoint(POINT_POTION_BONUS)) / 100);
					EffectPacket(SE_SPUP_BLUE);
					used = TRUE;
				}
			}

			if (item->GetValue(3) != 0) // HP
			{
				if (GetHP() < GetMaxHP())
				{
					PointChange(POINT_HP, item->GetValue(3) * GetMaxHP() / 100);
					EffectPacket(SE_HPUP_RED);
					used = TRUE;
				}
			}

			if (item->GetValue(4) != 0) // SP
			{
				if (GetSP() < GetMaxSP())
				{
					PointChange(POINT_SP, item->GetValue(4) * GetMaxSP() / 100);
					EffectPacket(SE_SPUP_BLUE);
					used = TRUE;
				}
			}

			if (used)
			{
				if (item->GetVnum() == 50085 || item->GetVnum() == 50086)
				{
					if (test_server)
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Used Moon Cake or Seed."));
					SetUseSeedOrMoonBottleTime();
				}
				if (GetDungeon())
					GetDungeon()->UsePotion(this);

				if (GetWarMap())
					GetWarMap()->UsePotion(this, item);

				m_nPotionLimit--;

				// RESTRICT_USE_SEED_OR_MOONBOTTLE
				item->SetCount(item->GetCount() - 1);
				// END_RESTRICT_USE_SEED_OR_MOONBOTTLE
			}
		}
		break;

		case USE_POTION:
		{
			if (CArenaManager::instance().IsArenaMap(GetMapIndex()))
			{
				if (quest::CQuestManager::instance().GetEventFlag("arena_potion_limit") > 0)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use this in the duel arena."));
					return false;
				}

				switch (item->GetVnum())
				{
				case 27001:
				case 27002:
				case 27003:
				case 27004:
				case 27005:
				case 27006:
					if (quest::CQuestManager::instance().GetEventFlag("arena_potion_limit_count") < 10000)
					{
						if (m_nPotionLimit <= 0)
						{
							ChatPacket(CHAT_TYPE_INFO, LC_TEXT("That is over the limit."));
							return false;
						}
					}
					break;

				default:
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use this in the duel arena."));
					return false;
				}
			}

			if (item->GetValue(1) != 0)
			{
				if (GetPoint(POINT_SP_RECOVERY) + GetSP() >= GetMaxSP())
					return false;

				PointChange(POINT_SP_RECOVERY, item->GetValue(1) * MIN(200, (100 + GetPoint(POINT_POTION_BONUS))) / 100);
				StartAffectEvent();
				EffectPacket(SE_SPUP_BLUE);
			}

			if (item->GetValue(0) != 0)
			{
				if (GetPoint(POINT_HP_RECOVERY) + GetHP() >= GetMaxHP())
					return false;

				PointChange(POINT_HP_RECOVERY, item->GetValue(0) * MIN(200, (100 + GetPoint(POINT_POTION_BONUS))) / 100);
				StartAffectEvent();
				EffectPacket(SE_HPUP_RED);
			}

			if (GetDungeon())
				GetDungeon()->UsePotion(this);

			if (GetWarMap())
				GetWarMap()->UsePotion(this, item);

			item->SetCount(item->GetCount() - 1);
			m_nPotionLimit--;
		}
		break;

		case USE_POTION_CONTINUE:
		{
			if (item->GetValue(0) != 0)
			{
				AddAffect(AFFECT_HP_RECOVER_CONTINUE, POINT_HP_RECOVER_CONTINUE, item->GetValue(0), 0, item->GetValue(2), 0, true);
			}
			else if (item->GetValue(1) != 0)
			{
				AddAffect(AFFECT_SP_RECOVER_CONTINUE, POINT_SP_RECOVER_CONTINUE, item->GetValue(1), 0, item->GetValue(2), 0, true);
			}
			else
				return false;
		}

		if (GetDungeon())
			GetDungeon()->UsePotion(this);

		if (GetWarMap())
			GetWarMap()->UsePotion(this, item);

		item->SetCount(item->GetCount() - 1);
		break;

		case USE_ABILITY_UP:
		{
			switch (item->GetValue(0))
			{
			case APPLY_MOV_SPEED:
				if (FindAffect(AFFECT_MOV_SPEED))
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This effect is already activated."));
					return false;
				}

				EffectPacket(SE_DXUP_PURPLE);
				AddAffect(AFFECT_MOV_SPEED, POINT_MOV_SPEED, item->GetValue(2), AFF_MOV_SPEED_POTION, item->GetValue(1), 0, true);
				break;

			case APPLY_ATT_SPEED:
				if (FindAffect(AFFECT_ATT_SPEED))
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This effect is already activated."));
					return false;
				}

				EffectPacket(SE_SPEEDUP_GREEN);
				AddAffect(AFFECT_ATT_SPEED, POINT_ATT_SPEED, item->GetValue(2), AFF_ATT_SPEED_POTION, item->GetValue(1), 0, true);
				break;

			case APPLY_STR:
				AddAffect(AFFECT_STR, POINT_ST, item->GetValue(2), 0, item->GetValue(1), 0, true);
				break;

			case APPLY_DEX:
				AddAffect(AFFECT_DEX, POINT_DX, item->GetValue(2), 0, item->GetValue(1), 0, true);
				break;

			case APPLY_CON:
				AddAffect(AFFECT_CON, POINT_HT, item->GetValue(2), 0, item->GetValue(1), 0, true);
				break;

			case APPLY_INT:
				AddAffect(AFFECT_INT, POINT_IQ, item->GetValue(2), 0, item->GetValue(1), 0, true);
				break;

			case APPLY_CAST_SPEED:
				AddAffect(AFFECT_CAST_SPEED, POINT_CASTING_SPEED, item->GetValue(2), 0, item->GetValue(1), 0, true);
				break;

			case APPLY_ATT_GRADE_BONUS:
				AddAffect(AFFECT_ATT_GRADE, POINT_ATT_GRADE_BONUS, item->GetValue(2), 0, item->GetValue(1), 0, true);
				break;

			case APPLY_DEF_GRADE_BONUS:
				AddAffect(AFFECT_DEF_GRADE, POINT_DEF_GRADE_BONUS, item->GetValue(2), 0, item->GetValue(1), 0, true);
				break;
			}
		}

		if (GetDungeon())
			GetDungeon()->UsePotion(this);

		if (GetWarMap())
			GetWarMap()->UsePotion(this, item);

		item->SetCount(item->GetCount() - 1);
		break;

		case USE_TALISMAN:
		{
			const int TOWN_PORTAL = 1;
			const int MEMORY_PORTAL = 2;

			// gm_guild_build, oxevent
			if (GetMapIndex() == 200 || GetMapIndex() == 113)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use this from your current position."));
				return false;
			}

			if (CArenaManager::instance().IsArenaMap(GetMapIndex()))
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use this item in a duel."));
				return false;
			}

			if (m_pkWarpEvent)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You are ready to warp, so you cannot use the Scroll of the Location."));
				return false;
			}

			// CONSUME_LIFE_WHEN_USE_WARP_ITEM
			int consumeLife = CalculateConsume(this);

			if (consumeLife < 0)
				return false;
			// END_OF_CONSUME_LIFE_WHEN_USE_WARP_ITEM

			if (item->GetValue(0) == TOWN_PORTAL)
			{
				if (item->GetSocket(0) == 0)
				{
					if (!GetDungeon())
						if (!GiveRecallItem(item))
							return false;

					PIXEL_POSITION posWarp;

					if (SECTREE_MANAGER::instance().GetRecallPositionByEmpire(GetMapIndex(), GetEmpire(), posWarp))
					{
						// CONSUME_LIFE_WHEN_USE_WARP_ITEM
						PointChange(POINT_HP, -consumeLife, false);
						// END_OF_CONSUME_LIFE_WHEN_USE_WARP_ITEM

						WarpSet(posWarp.x, posWarp.y);
					}
					else
					{
						sys_err("CHARACTER::UseItem : cannot find spawn position (name %s, %d x %d)", GetName(), GetX(), GetY());
					}
				}
				else
				{
					if (test_server)
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You are being brought back to the place of origin."));

					ProcessRecallItem(item);
				}
			}
			else if (item->GetValue(0) == MEMORY_PORTAL)
			{
				if (item->GetSocket(0) == 0)
				{
					if (GetDungeon())
					{
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("%s%s cannot be used in a dungeon."), item->GetLocaleName(),
							g_iUseLocale ? "" : (under_han(item->GetName()) ? LC_TEXT("the") : LC_TEXT("the")));
						return false;
					}

					if (!GiveRecallItem(item))
						return false;
				}
				else
				{
					// CONSUME_LIFE_WHEN_USE_WARP_ITEM
					PointChange(POINT_HP, -consumeLife, false);
					// END_OF_CONSUME_LIFE_WHEN_USE_WARP_ITEM

					ProcessRecallItem(item);
				}
			}
		}
		break;

		case USE_TUNING:
		{
			LPITEM item2 = nullptr;
			if (!IsValidItemPosition(DestCell) || !(item2 = GetItem(DestCell)))
				return false;
		
			if (item2->IsExchanging() || item2->IsEquipped())
				return false;

			if (PreventTradeWindow(WND_ALL))
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot upgrade anything while another window is open."));
				return false;
			}

#if defined(__STONE_OF_BLESS__)
			if (item->GetValue(0) == STONE_OF_BLESS)
			{
				if (item2->GetLevelLimit() <= 80)
					return false;
			}
#endif

#if defined(__SOUL_SYSTEM__)
			if (item->GetValue(0) == SOUL_AWAKE_SCROLL || item->GetValue(0) == SOUL_EVOLVE_SCROLL)
			{
				if (item2->GetValue(0) >= SOUL_GRADE_ILUMINED)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("[Soul System] %s is already at the highest level."), item2->GetName());
					return false;
				}
			}
#endif

			if (item2->GetVnum() >= 28330 && item2->GetVnum() <= 28343)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("+3 spirit stones can not be upgraded by this item."));
				return false;
			}

			if (item2->GetVnum() >= 28430 && item2->GetVnum() <= 28443)
			{
				if (item->GetVnum() == 71056)
				{
					RefineItem(item, item2);
				}
				else
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The spirit stone can not be advanced by this item."));
				}
			}
			else
			{
				RefineItem(item, item2);
			}
		}
		break;
		
		// DETACH_METIN_REFACTORING
		case USE_DETACHMENT:
		{
			LPITEM item2 = nullptr;
			if (!IsValidItemPosition(DestCell) || !(item2 = GetItem(DestCell)))
				return false;
		
			if (item2->IsExchanging() || item2->IsEquipped())
				return false;
		
			DetachMetin(item, item2);
		}
		break;
		// END_OF_DETACH_METIN_REFACTORING

		// ACCESSORY_REFINE & ADD/CHANGE_ATTRIBUTES
		case USE_PUT_INTO_BELT_SOCKET:
		case USE_PUT_INTO_RING_SOCKET:
		case USE_PUT_INTO_ACCESSORY_SOCKET:
		case USE_ADD_ACCESSORY_SOCKET:
		case USE_CLEAN_SOCKET:
		case USE_CHANGE_ATTRIBUTE:
		case USE_CHANGE_ATTRIBUTE2:
		case USE_ADD_ATTRIBUTE:
		case USE_ADD_ATTRIBUTE2:
#if defined(__MOVE_COSTUME_ATTR__)
		case USE_RESET_COSTUME_ATTR:
		case USE_CHANGE_COSTUME_ATTR:
#endif
#if defined(__AURA_COSTUME_SYSTEM__)
		case USE_PUT_INTO_AURA_SOCKET:
#endif
		{
			LPITEM item2;
			if (!IsValidItemPosition(DestCell) || !(item2 = GetItem(DestCell)))
				return false;

			if (item2->IsEquipped())
			{
				BuffOnAttr_RemoveBuffsFromItem(item2);
				// return false;
			}

#if defined(__SOUL_BIND_SYSTEM__)
			if (item2->IsSealed())
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot change the attributes of a soulbound item."));
				return false;
			}
#endif

			/*
			if (IS_SET(item2->GetAntiFlag(), ITEM_ANTIFLAG_CHANGE_ATTRIBUTE) && !item->IsSocketModifyingItem())
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot change the upgrade of this item."));
				return false;
			}
			*/

#if defined(__MOVE_COSTUME_ATTR__)				
			if (ITEM_COSTUME == item2->GetType() && item->GetSubType() != USE_RESET_COSTUME_ATTR && item->GetSubType() != USE_CHANGE_COSTUME_ATTR)
#else
			if (ITEM_COSTUME == item2->GetType())
#endif
#if defined(__AURA_COSTUME_SYSTEM__)
			if (item->GetSubType() != USE_PUT_INTO_AURA_SOCKET)
#endif
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot change the upgrade of this item."));
				return false;
			}

			if (item2->IsOldHair() && item->IsCostumeModifyItem())
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot change the upgrade of this item."));
				return false;
			}

#if defined(__SOUL_BIND_SYSTEM__)
			if (item2->IsSealed())
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot change the attributes of a soulbound item."));
				return false;
			}
#endif

			if (item2->IsExchanging())
				return false;

			switch (item->GetSubType())
			{
			case USE_CLEAN_SOCKET:
			{
				int i;
#if defined(__ITEM_SOCKET6__)
				for (i = 0; i < METIN_SOCKET_MAX_NUM; ++i)
#else
				for (i = 0; i < ITEM_SOCKET_MAX_NUM; ++i)
#endif
				{
					if (item2->GetSocket(i) == ITEM_BROKEN_METIN_VNUM)
						break;
				}

#if defined(__ITEM_SOCKET6__)
				if (i == METIN_SOCKET_MAX_NUM)
#else
				if (i == ITEM_SOCKET_MAX_NUM)
#endif
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("There aren't any Pieces of Broken Stone available for removal."));
					return false;
				}

				int j = 0;

#if defined(__ITEM_SOCKET6__)
				for (i = 0; i < METIN_SOCKET_MAX_NUM; ++i)
#else
				for (i = 0; i < ITEM_SOCKET_MAX_NUM; ++i)
#endif
				{
					if (item2->GetSocket(i) != ITEM_BROKEN_METIN_VNUM && item2->GetSocket(i) != 0)
						item2->SetSocket(j++, item2->GetSocket(i));
				}

#if defined(__ITEM_SOCKET6__)
				for (; j < METIN_SOCKET_MAX_NUM; ++j)
#else
				for (; j < ITEM_SOCKET_MAX_NUM; ++j)
#endif
				{
					if (item2->GetSocket(j) > 0)
						item2->SetSocket(j, 1);
				}

				{
					char buf[21];
					snprintf(buf, sizeof(buf), "%u", item2->GetID());
					LogManager::instance().ItemLog(this, item, "CLEAN_SOCKET", buf);
				}

#if defined(__GLOVE_SYSTEM__)
				if (item2->GetType() == ITEM_ARMOR && item2->GetSubType() == ARMOR_GLOVE)
				{
					int s;
					for (s = 3; s < ITEM_SOCKET_MAX_NUM; ++s)
					{
						if (item2->GetSocket(s) == ITEM_BROKEN_METIN_VNUM)
							break;
					}

					if (s == ITEM_SOCKET_MAX_NUM)
						return false;

					int k = 3;

					for (s = 3; s < ITEM_SOCKET_MAX_NUM; ++s)
					{
						if (item2->GetSocket(s) != ITEM_BROKEN_METIN_VNUM && item2->GetSocket(s) != 0)
							item2->SetSocket(k++, item2->GetSocket(s));
					}

					for (; k < ITEM_SOCKET_MAX_NUM; ++k)
					{
						if (item2->GetSocket(k) > 0)
							item2->SetSocket(k, 1);
					}

					{
						char buf[50];
						snprintf(buf, sizeof(buf), "%u", item2->GetID());
						LogManager::Instance().ItemLog(this, item, "CLEAN_SOCKET_RANDOM", buf);
					}
				}
#endif

				if (!g_bUnlimitedCleanSocket)
					item->SetCount(item->GetCount() - 1);
			}
			break;

#if defined(__MOVE_COSTUME_ATTR__)
			case USE_RESET_COSTUME_ATTR:
			{
				if (item2->GetAttributeSetIndex() == -1)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot change the upgrade of this item."));
					return false;
				}
			
				if (item2->IsEquipped())
					return false;
			
				if (item2->GetType() != EItemTypes::ITEM_COSTUME)
					return false;
			
				if (item2->GetAttributeCount() < 1) // (costume+ have at least 1 bonus)
					return false;
			
				item2->ClearAttribute();
			
				const int iRandCostume = number(1, 100);
				static BYTE arrCostumeAttrChance[] = { 100, 30, 5 };
			
				for (BYTE bl = 0; bl < _countof(arrCostumeAttrChance); bl++)
					if (iRandCostume <= arrCostumeAttrChance[bl])
						item2->AddAttribute();
			
				item->SetCount(item->GetCount() -1);
				// ChatPacket(CHAT_TYPE_INFO, "You have changed the upgrade.");
			}
			break;
			
			case USE_CHANGE_COSTUME_ATTR:
			{	
				if (item2->GetAttributeSetIndex() == -1)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot change the upgrade of this item."));
					return false;
				}
			
				if (item2->IsEquipped())
					return false;
			
				if (item2->GetType() != EItemTypes::ITEM_COSTUME)
					return false;
			
				if (item2->GetAttributeCount() < 1) // (costume+ have at least 1 bonus)
					return false;
			
				item2->ChangeAttribute();
			
				item->SetCount(item->GetCount() -1);
				// ChatPacket(CHAT_TYPE_INFO, "You have changed the upgrade.");
			}
			break;
#endif

			case USE_CHANGE_ATTRIBUTE:
			{
#if defined(__SOUL_BIND_SYSTEM__)
				if (item2->IsSealed())
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot change the attributes of a soulbound item."));
					return false;
				}
#endif

				// Block item attribute enchant.
				if (IS_SET(item2->GetAntiFlag(), ITEM_ANTIFLAG_ENCHANT))
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Enchant Item cannot be used on this item."));
					return false;
				}

				if (item2->GetAttributeSetIndex() == -1)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot change the upgrade of this item."));
					return false;
				}

				if (item2->GetAttributeCount() == 0)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("There is no upgrade that you can change."));
					return false;
				}

				if (g_bChangeItemAttrCycle)
				{
					if (GM_PLAYER == GetGMLevel() && !test_server)
					{
						DWORD dwChangeItemAttrCycle = quest::CQuestManager::instance().GetEventFlag(msc_szChangeItemAttrCycleFlag);
						if (dwChangeItemAttrCycle < msc_dwDefaultChangeItemAttrCycle)
							dwChangeItemAttrCycle = msc_dwDefaultChangeItemAttrCycle;

						quest::PC* pPC = quest::CQuestManager::instance().GetPC(GetPlayerID());

						if (pPC)
						{
							DWORD dwNowMin = get_global_time() / 60;

							DWORD dwLastChangeItemAttrMin = pPC->GetFlag(msc_szLastChangeItemAttrFlag);

							if (dwLastChangeItemAttrMin + dwChangeItemAttrCycle > dwNowMin)
							{
								ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You can only do this %d minutes after an upgrade. (%d minutes left)"),
									dwChangeItemAttrCycle, dwChangeItemAttrCycle - (dwNowMin - dwLastChangeItemAttrMin));
								return false;
							}

							pPC->SetFlag(msc_szLastChangeItemAttrFlag, dwNowMin);
						}
					}
				}

				if (item->GetSubType() == USE_CHANGE_ATTRIBUTE2)
				{
					int aiChangeProb[ITEM_ATTRIBUTE_MAX_LEVEL] =
					{
						0, 0, 30, 40, 3
					};

					item2->ChangeAttribute(aiChangeProb);
				}
				else if (item->GetVnum() == 76014)
				{
					int aiChangeProb[ITEM_ATTRIBUTE_MAX_LEVEL] =
					{
						0, 10, 50, 39, 1
					};

					item2->ChangeAttribute(aiChangeProb);
				}
				else
				{
					if (item->GetVnum() == 71151 || item->GetVnum() == 76023)
					{
						if ((item2->GetType() == ITEM_WEAPON) || (item2->GetType() == ITEM_ARMOR && item2->GetSubType() == ARMOR_BODY))
						{
							bool bCanUse = true;
							for (int i = 0; i < ITEM_LIMIT_MAX_NUM; ++i)
							{
								if (item2->GetLimitType(i) == LIMIT_LEVEL && item2->GetLimitValue(i) > 40)
								{
									bCanUse = false;
									break;
								}
							}
							if (!bCanUse)
							{
								ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The level of your item is too high."));
								break;
							}
						}
						else
						{
							ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Can only be used on weapons and armour."));
							break;
						}
					}
					item2->ChangeAttribute();
				}

				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have changed the upgrade."));
				{
					char buf[21];
					snprintf(buf, sizeof(buf), "%u", item2->GetID());
					LogManager::instance().ItemLog(this, item, "CHANGE_ATTRIBUTE", buf);
				}

				if (!g_bUnlimitedChangeAttributes)
					item->SetCount(item->GetCount() - 1);
			}
			break;

			case USE_ADD_ATTRIBUTE:
			{
				// Block item attribute reinforce.
				if (IS_SET(item2->GetAntiFlag(), ITEM_ANTIFLAG_REINFORCE))
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Reinforce Item cannot be used on this item."));
					return false;
				}

				if (item2->GetAttributeSetIndex() == -1)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot change the upgrade of this item."));
					return false;
				}

				if (item2->GetAttributeCount() < 4)
				{
					if (item->GetVnum() == 71152 || item->GetVnum() == 76024)
					{
						if ((item2->GetType() == ITEM_WEAPON) || (item2->GetType() == ITEM_ARMOR && item2->GetSubType() == ARMOR_BODY))
						{
							bool bCanUse = true;
							for (int i = 0; i < ITEM_LIMIT_MAX_NUM; ++i)
							{
								if (item2->GetLimitType(i) == LIMIT_LEVEL && item2->GetLimitValue(i) > 40)
								{
									bCanUse = false;
									break;
								}
							}
							if (!bCanUse)
							{
								ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The level of your item is too high."));
								break;
							}
						}
						else
						{
							ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Can only be used on weapons and armour."));
							break;
						}
					}

					char buf[21];
					snprintf(buf, sizeof(buf), "%u", item2->GetID());

					if (number(1, 100) <= aiItemAttributeAddPercent[item2->GetAttributeCount()] || g_bNeverFailAddAttributes)
					{
						item2->AddAttribute();
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Upgrade successfully added."));

						int iAddedIdx = item2->GetAttributeCount() - 1;
						LogManager::instance().ItemLog(
							GetPlayerID(),
							item2->GetAttributeType(iAddedIdx),
							item2->GetAttributeValue(iAddedIdx),
							item->GetID(),
							"ADD_ATTRIBUTE_SUCCESS",
							buf,
							GetDesc()->GetHostName(),
							item->GetOriginalVnum()
						);
					}
					else
					{
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("No upgrade added."));
						LogManager::instance().ItemLog(this, item, "ADD_ATTRIBUTE_FAIL", buf);
					}

					if (!g_bUnlimitedAddAttributes)
						item->SetCount(item->GetCount() - 1);
				}
				else
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You must use the Blessing Marble in order to add another bonus to this item."));
				}
			}
			break;

			case USE_ADD_ATTRIBUTE2:
			{
				// Block item attribute reinforce.
				if (IS_SET(item2->GetAntiFlag(), ITEM_ANTIFLAG_REINFORCE))
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Reinforce Item cannot be used on this item."));
					return false;
				}

				if (item2->GetAttributeSetIndex() == -1)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot change the upgrade of this item."));
					return false;
				}

				if (item2->GetAttributeCount() == 4)
				{
					char buf[21];
					snprintf(buf, sizeof(buf), "%u", item2->GetID());

					if (number(1, 100) <= aiItemAttributeAddPercent[item2->GetAttributeCount()] || g_bNeverFailAddAttributes)
					{
						item2->AddAttribute();
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Upgrade successfully added."));

						int iAddedIdx = item2->GetAttributeCount() - 1;
						LogManager::instance().ItemLog(
							GetPlayerID(),
							item2->GetAttributeType(iAddedIdx),
							item2->GetAttributeValue(iAddedIdx),
							item->GetID(),
							"ADD_ATTRIBUTE2_SUCCESS",
							buf,
							GetDesc()->GetHostName(),
							item->GetOriginalVnum()
						);
					}
					else
					{
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("No upgrade added."));
						LogManager::instance().ItemLog(this, item, "ADD_ATTRIBUTE2_FAIL", buf);
					}

					if (!g_bUnlimitedAddAttributes)
						item->SetCount(item->GetCount() - 1);
				}
				else if (item2->GetAttributeCount() == 5)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This item can no longer be improved. The maximum number of bonuses has been reached."));
				}
				else if (item2->GetAttributeCount() < 4)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You can only use the Blessing Marble with an item which already has 4 bonuses."));
				}
				else
				{
					sys_err("ADD_ATTRIBUTE2 : Item has wrong AttributeCount(%d)", item2->GetAttributeCount());
				}
			}
			break;

#if defined(__ATTR_6TH_7TH__)
			case USE_CHANGE_ATTRIBUTE2:
			{
				if (item2->GetAttributeSetIndex() == -1)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot change the upgrade of this item."));
					return false;
				}

				if (item2->GetAttributeCount() == 0)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("There is no upgrade that you can change."));
					return false;
				}

				if (item2->GetAttributeCount() > ITEM_MANAGER::MAX_NORM_ATTR_NUM)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("An item whose properties cannot be changed."));
					return false;
				}

				if (number(1, 100) <= item->GetValue(0))
				{
					if (item2->ChangeRareAttribute())
					{
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Attribute of the property was changed."));
						{
							char szBuff[21];
							snprintf(szBuff, sizeof(szBuff), "%u", item2->GetID());
							LogManager::instance().ItemLog(this, item, "CHANGE_ATTRIBUTE2", szBuff);
						}
					}
				}
				else
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Upgrade change failed."));
				}

				item->SetCount(item->GetCount() - 1);
			}
			break;
#endif

			case USE_ADD_ACCESSORY_SOCKET:
			{
				char buf[21];
				snprintf(buf, sizeof(buf), "%u", item2->GetID());

				if (item2->IsAccessoryForSocket())
				{
					if (item2->GetAccessorySocketMaxGrade() < ITEM_ACCESSORY_SOCKET_MAX_NUM)
					{
						if (number(1, 100) <= 50 || g_bNeverFailAccessorySocket)
						{
							item2->SetAccessorySocketMaxGrade(item2->GetAccessorySocketMaxGrade() + 1);
							ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Socket successfully added."));
							LogManager::instance().ItemLog(this, item, "ADD_SOCKET_SUCCESS", buf);
						}
						else
						{
							ChatPacket(CHAT_TYPE_INFO, LC_TEXT("No socket added."));
							LogManager::instance().ItemLog(this, item, "ADD_SOCKET_FAIL", buf);
						}

						if (!g_bUnlimitedAddAccessorySocket)
							item->SetCount(item->GetCount() - 1);
					}
					else
					{
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("No additional sockets could be added to this item."));
					}
				}
				else
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot add a socket to this item."));
				}
			}
			break;

			case USE_PUT_INTO_BELT_SOCKET:
			case USE_PUT_INTO_ACCESSORY_SOCKET:
			{
				if (item2->IsAccessoryForSocket() && item->CanPutInto(item2))
				{
					char buf[21];
					snprintf(buf, sizeof(buf), "%u", item2->GetID());

					if (item2->GetAccessorySocketGrade() < item2->GetAccessorySocketMaxGrade())
					{
						if (number(1, 100) <= aiAccessorySocketPutPct[item2->GetAccessorySocketGrade()] || g_bNeverFailAccessory)
						{
							item2->SetAccessorySocketGrade(item2->GetAccessorySocketGrade() + 1);
							ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Arming successful."));
							LogManager::instance().ItemLog(this, item, "PUT_SOCKET_SUCCESS", buf);
						}
						else
						{
							ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Arming has failed."));
							LogManager::instance().ItemLog(this, item, "PUT_SOCKET_FAIL", buf);
						}

						if (!g_bUnlimitedAddAccessory)
							item->SetCount(item->GetCount() - 1);
					}
					else
					{
						if (item2->GetAccessorySocketMaxGrade() == 0)
							ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have to add a socket first. Use a diamond in order to do this."));
						else if (item2->GetAccessorySocketMaxGrade() < ITEM_ACCESSORY_SOCKET_MAX_NUM)
						{
							ChatPacket(CHAT_TYPE_INFO, LC_TEXT("There are no sockets for gemstones in this item."));
							ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have to add a socket if you want to use a Diamond."));
						}
						else
							ChatPacket(CHAT_TYPE_INFO, LC_TEXT("No more gems can be added to this item."));
					}
				}
				else
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("These items cannot be used together."));
				}
			}
			break;
			
#if defined(__AURA_COSTUME_SYSTEM__)
			case USE_PUT_INTO_AURA_SOCKET:
			{
				if (item2->IsAuraBoosterForSocket() && item->CanPutInto(item2))
				{
					char buf[21];
					snprintf(buf, sizeof(buf), "%lu", item2->GetID());

					const BYTE c_bAuraBoostIndex = item->GetOriginalVnum() - ITEM_AURA_BOOST_ITEM_VNUM_BASE;
					item2->SetSocket(ITEM_SOCKET_AURA_BOOST, c_bAuraBoostIndex * 100000000 + item->GetValue(ITEM_AURA_BOOST_TIME_VALUE));

					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("<Aura> Aura booster has been successfully connected."));

					LogManager::instance().ItemLog(this, item, "PUT_AURA_SOCKET", buf);

					if (IS_SET(item->GetFlag(), ITEM_FLAG_STACKABLE) && !IS_SET(item->GetAntiFlag(), ITEM_ANTIFLAG_STACK) && item->GetCount() > 1)
						item->SetCount(item->GetCount() - 1);
					else
						ITEM_MANAGER::instance().RemoveItem(item, "PUT_AURA_SOCKET_REMOVE");
				}
				else
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("<Aura> Aura boost cannot be added to this item."));
			}
			break;
#endif
			}

			if (item2->IsEquipped())
			{
				BuffOnAttr_AddBuffsFromItem(item2);
			}
		}
		break;

		// END_OF_ACCESSORY_REFINE & END_OF_ADD_ATTRIBUTES & END_OF_CHANGE_ATTRIBUTES

		case USE_CALL:
			AggregateMonster();
			if (!g_bUnlimitedCapeOfCourage)
				item->SetCount(item->GetCount() - 1);
			break;

		case USE_BAIT:
		{
			if (m_pkFishingEvent)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot change the Bait whilst fishing."));
				return false;
			}

			LPITEM weapon = GetWear(WEAR_WEAPON);

			if (!weapon || weapon->GetType() != ITEM_ROD)
				return false;

			if (weapon->GetSocket(2))
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You are exchanging the current Bait for %s."), item->GetLocaleName());
			}
			else
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You attached %s to the hook as bait."), item->GetLocaleName());
			}

			weapon->SetSocket(2, item->GetValue(0));
			item->SetCount(item->GetCount() - 1);
		}
		break;

		case USE_MOVE:
		case USE_TREASURE_BOX:
		case USE_MONEYBAG:
			break;

		case USE_AFFECT:
		{
#if defined(__PREMIUM_PRIVATE_SHOP__)
			if (item->GetValue(0) == AFFECT_PREMIUM_PRIVATE_SHOP)
			{
				if (SetPremiumPrivateShopBonus(item->GetValue(3)))
					item->SetCount(item->GetCount() - 1);
				return true;
			}
#endif

#if defined(__LOOT_FILTER_SYSTEM__)
			if (item->GetValue(0) == AFFECT_LOOTING_SYSTEM)
			{
				CAffect* pkAff = FindAffect(AFFECT_LOOTING_SYSTEM);
				long lDur = item->GetValue(3);

				if (pkAff)
				{
					if (lDur > 0)
					{
						if (pkAff->lDuration > LONG_MAX - lDur)
						{
							ChatPacket(CHAT_TYPE_NOTICE, "The duration of the affect cannot be increased any more.");
							return false;
						}
					}
					else
					{
						sys_err("AFFECT_LOOTING_SYSTEM, lDur not a positive value.");
						return false;
					}

					lDur += pkAff->lDuration;

					RemoveAffect(pkAff);
					ChatPacket(CHAT_TYPE_NOTICE, "Loot filter duration extended.");
				}
				else
				{
					ChatPacket(CHAT_TYPE_NOTICE, "Loot filter activated.");
				}

				AddAffect(AFFECT_LOOTING_SYSTEM, POINT_NONE, 0, AFF_NONE, lDur, 0, false);
				item->SetCount(item->GetCount() - 1);
				return true;
			}
#endif

			if (FindAffect(item->GetValue(0), aApplyInfo[item->GetValue(1)].wPointType))
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This effect is already activated."));
			}
			else
			{
				// PC_BANG_ITEM_ADD
				if (item->IsPCBangItem())
				{
					// PC
					if (CPCBangManager::instance().IsPCBangIP(GetDesc()->GetHostName()) == false)
					{
						// PC
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This item can only be used in an Internet cafe."));
						return false;
					}
				}
				// END_PC_BANG_ITEM_ADD

				AddAffect(item->GetValue(0), aApplyInfo[item->GetValue(1)].wPointType, item->GetValue(2), 0, item->GetValue(3), 0, false);
				item->SetCount(item->GetCount() - 1);
			}
		}
		break;

		case USE_CREATE_STONE:
		{
			AutoGiveItem(number(28000, 28012));
			item->SetCount(item->GetCount() - 1);
		}
		break;

		case USE_RECIPE:
		{
			LPITEM pSource1 = FindSpecifyItem(item->GetValue(1));
			int dwSourceCount1 = item->GetValue(2);

			LPITEM pSource2 = FindSpecifyItem(item->GetValue(3));
			int dwSourceCount2 = item->GetValue(4);

			if (dwSourceCount1 != 0)
			{
				if (pSource1 == NULL)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You are missing some ingredients to make the potion."));
					return false;
				}
			}

			if (dwSourceCount2 != 0)
			{
				if (pSource2 == NULL)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You are missing some ingredients to make the potion."));
					return false;
				}
			}

			if (pSource1 != NULL)
			{
				if (pSource1->GetCount() < dwSourceCount1)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You do not have enough material (%s)."), pSource1->GetLocaleName());
					return false;
				}

				pSource1->SetCount(pSource1->GetCount() - dwSourceCount1);
			}

			if (pSource2 != NULL)
			{
				if (pSource2->GetCount() < dwSourceCount2)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You do not have enough material (%s)."), pSource2->GetLocaleName());
					return false;
				}

				pSource2->SetCount(pSource2->GetCount() - dwSourceCount2);
			}

			LPITEM pBottle = FindSpecifyItem(50901);

			if (!pBottle || pBottle->GetCount() < 1)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You do not have enough empty bottles."));
				return false;
			}

			pBottle->SetCount(pBottle->GetCount() - 1);

			if (number(1, 100) > item->GetValue(5))
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The potion production has failed."));
				return false;
			}

			AutoGiveItem(item->GetValue(0));
		}
		break;
		}
	}
	break;

	case ITEM_METIN:
	{
		LPITEM item2;

		if (!IsValidItemPosition(DestCell) || !(item2 = GetItem(DestCell)))
			return false;

		if (item2->IsExchanging())
			return false;

		if (item2->IsEquipped())
			return false;

		// Block item add metin sock.
		if (IS_SET(item2->GetAntiFlag(), ITEM_ANTIFLAG_APPLY))
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This Spirit Stone cannot be attached to this type of item."));
			return false;
		}

		if (item2->GetType() == ITEM_PICK) return false;
		if (item2->GetType() == ITEM_ROD) return false;

		int i;

#if defined(__ITEM_SOCKET6__)
		for (i = 0; i < METIN_SOCKET_MAX_NUM; ++i)
#else
		for (i = 0; i < ITEM_SOCKET_MAX_NUM; ++i)
#endif
		{
			DWORD dwVnum;

			if ((dwVnum = item2->GetSocket(i)) <= 2)
				continue;

			TItemTable* p = ITEM_MANAGER::instance().GetTable(dwVnum);

			if (!p)
				continue;

			if (item->GetValue(5) == p->alValues[5]
#if defined(__GLOVE_SYSTEM__)
				&& (item->GetSubType() != METIN_SUNGMA)
#endif
				)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot attach several stones of the same type."));
				return false;
			}
		}

		if (item2->GetType() == ITEM_ARMOR)
		{
			if (IS_SET(item->GetWearFlag(), WEARABLE_BODY)) {
				if(!IS_SET(item->GetWearFlag(), WEARABLE_BODY)) {
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This Spirit Stone cannot be attached to this type of item."));
					return false;
				}
			}
#if defined(__GLOVE_SYSTEM__)
			if (IS_SET(item->GetWearFlag(), WEARABLE_GLOVE)) {
				if(!IS_SET(item->GetWearFlag(), WEARABLE_GLOVE)) {
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This Spirit Stone cannot be attached to this type of item."));
					return false;
				}
			}
#endif
		}
		else if (item2->GetType() == ITEM_WEAPON)
		{
			if (!IS_SET(item->GetWearFlag(), WEARABLE_WEAPON))
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot attach this Spirit Stone to a weapon."));
				return false;
			}
		}
		else
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("No slot free."));
			return false;
		}

#if defined(__ITEM_SOCKET6__)
		for (i = 0; i < METIN_SOCKET_MAX_NUM; ++i)
#else
		for (i = 0; i < ITEM_SOCKET_MAX_NUM; ++i)
#endif
		{
			if (item2->GetSocket(i) >= 1 && item2->GetSocket(i) <= 2 && item2->GetSocket(i) >= item->GetValue(2))
			{
				if (number(1, 100) <= 50 || g_bNeverFailMetin) // 50% for succes
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have attached the Spirit Stone successfully."));
					item2->SetSocket(i, item->GetVnum());
#if defined(__GLOVE_SYSTEM__)
					if (item->GetSubType() == METIN_SUNGMA)
					{
						int iRandomType = item2->GetSungmaUniqueRandomSocket();
						// You have a small percentage of the bonus being doubled if the spiritStone you added is TYPE_GOLD 
						if (item->GetValue(5) == 2 && number(1, 100) <= 80 || g_bNeverFailMetin) // 80% for double stat bonus succes
						{
							ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Perfect! You have attached the Spirit Stone successfully and you even receive a double stat bonus."));
							iRandomType *= 10;
						}

						item2->SetSocket(i + 3, iRandomType);
					}
#endif
				}
				else
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The Spirit Stone broke while being attached."));
					item2->SetSocket(i, ITEM_BROKEN_METIN_VNUM);
#if defined(__GLOVE_SYSTEM__)
					if (item->GetSubType() == METIN_SUNGMA)
						item2->SetSocket(i + 3, ITEM_BROKEN_METIN_VNUM);
#endif
				}

				LogManager::instance().ItemLog(this, item2, "SOCKET", item->GetName());
				// ITEM_MANAGER::instance().RemoveItem(item, "REMOVE (METIN)");
				item->SetCount(item->GetCount() - 1); // Metin Stone stackable
				break;
			}
		}

#if defined(__ITEM_SOCKET6__)
		if (i == METIN_SOCKET_MAX_NUM)
#else
		if (i == ITEM_SOCKET_MAX_NUM)
#endif
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("No slot free."));
	}
	break;

	case ITEM_AUTOUSE:
	case ITEM_MATERIAL:
	case ITEM_SPECIAL:
	case ITEM_TOOL:
	case ITEM_LOTTERY:
		break;

	case ITEM_TOTEM:
	{
		if (!item->IsEquipped())
			EquipItem(item);
	}
	break;

	case ITEM_BLEND:
	{
		sys_log(0, "ITEM_BLEND!!");

		if (Blend_Item_find(item->GetVnum()))
		{
			int affect_type = AFFECT_BLEND;
			int apply_type = aApplyInfo[item->GetSocket(0)].wPointType;
			int apply_value = item->GetSocket(1);
			int apply_duration = item->GetSocket(2);

			if (FindAffect(affect_type, apply_type))
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This effect is already activated."));
			}
			else
			{
				if (FindAffect(AFFECT_EXP_BONUS_EURO_FREE, POINT_RESIST_MAGIC))
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This effect is already activated."));
				}
				else
				{
					AddAffect(affect_type, apply_type, apply_value, 0, apply_duration, 0, false);
					item->SetCount(item->GetCount() - 1);
				}
			}
		}
	}
	break;

	case ITEM_EXTRACT:
	{
		LPITEM pDestItem = GetItem(DestCell);
		if (NULL == pDestItem)
			return false;

		switch (item->GetSubType())
		{
		case EXTRACT_DRAGON_SOUL:
		{
			if (pDestItem->IsDragonSoul())
				return DSManager::instance().PullOut(this, NPOS, pDestItem, item);
			return false;
		}
		case EXTRACT_DRAGON_HEART:
		{
			if (pDestItem->IsDragonSoul())
				return DSManager::instance().ExtractDragonHeart(this, pDestItem, item);
			return false;
		}
		default:
			return false;
		}
	}
	break;

	case ITEM_PET:
	{
		switch (item->GetSubType())
		{
#if defined(__GROWTH_PET_SYSTEM__)
		case PET_EGG:
		{
			if (PreventTradeWindow(WND_EXCHANGE | WND_MYSHOP | WND_SHOPOWNER | WND_SAFEBOX | WND_CUBE))
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use the Incubator whilst trading or whilst you have your storeroom or private shop open."));
				return false;
			}
		}
		break;

		case PET_UPBRINGING:
		{
			if (m_pkFishingEvent)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot carry out this action while fishing."));
				return false;
			}

			if (GetExchange())
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot summon your pet whilst trading."));
				return false;
			}

			CGrowthPetSystem* petSystem = GetGrowthPetSystem();
			if (!petSystem)
				return false;

			// Check pet evolution
			const uint32_t dwPetCurrentVnum = GetQuestFlag("growthpet_system.growthpet_summoned");
			uint32_t dwPetMobVnum = item->GetValue(0);
			const uint8_t dwPetEvolution = item->GetGrowthPetItemInfo().evol_level;
			if (dwPetEvolution >= 4)
				dwPetMobVnum = item->GetValue(3);

			// Check Pet Dead
			if (static_cast<long>((item->GetSocket(0) - get_global_time()) / 60) <= 0)
				return false;

			const auto petLevel = static_cast<int>(item->GetGrowthPetItemInfo().pet_level);
			if (petLevel > GetLevel())
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Your level is too low to summon the pet."));
				return false;
			}

			if (petSystem->IsActivePet())
			{
				petSystem->Dismiss();
				if (dwPetMobVnum != dwPetCurrentVnum)
				{
					petSystem->Summon(dwPetMobVnum, item, "", false);
					SetQuestFlag("growthpet_system.growthpet_summoned", dwPetMobVnum);
					SetQuestFlag("growthpet_system.growthpet_id", item->GetID());
				}
				return false;
			}
			else
			{
				if (petSystem->CountSummoned() >= 1)
					return false;

				petSystem->Summon(dwPetMobVnum, item, "", false);
				SetQuestFlag("growthpet_system.growthpet_summoned", dwPetMobVnum);
				SetQuestFlag("growthpet_system.growthpet_id", item->GetID());
				return true;
			}
			return false;
		}
		break;

		case PET_BAG:
		{
			const long GetPetBagTime = (item->GetSocket(0) - get_global_time()) / 60;

			// Bagging
			if (GetPetBagTime <= 0)
			{
				LPITEM item2 = GetItem(DestCell);
				if (!item2)
					return false;
				if (item2->IsExchanging())
					return false;
				if (item2->GetType() != ITEM_PET)
					return false;
				if (item2->isLocked())
					return false;

				const long lExpireTime = time(0) + item->GetLimitValue(0);
				item->SetSocket(0, lExpireTime);
				item->SetSocket(1, item2->GetSocket(1));
				item->SetSocket(2, item2->GetSocket(2));

				item->SetGrowthPetItemInfo(item2->GetGrowthPetItemInfo());

				item->StartRealTimeExpireEvent();

				item->UpdatePacket();
				item->Save();

				ITEM_MANAGER::Instance().RemoveItem(item2, "PET_BAGGING");

				// Send Message
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("%s is now in a Transport Box."), item2->GetName());

				return true;
			}

			// Unbagging
			if (GetPetBagTime > 0)
			{
				if (item->isLocked())
					return false;

				if (item->IsExchanging())
					return false;

				const uint16_t wCell = item->GetCell();
				const uint32_t dwVnum = item->GetGrowthPetItemInfo().pet_vnum;
				if (!dwVnum)
					return false;

				LPITEM item2 = ITEM_MANAGER::Instance().CreateItem(dwVnum, 1, 0, true);
				if (!item2)
				{
					sys_err("<GrowthPet> there was an error removing the pet from the bag vnum: %d.", dwVnum);
					return false;
				}

				// Check Pet Dead
				if (static_cast<long>((item->GetSocket(0) - get_global_time()) / 60) <= 0)
					return false;

				const long lExpireTime = time(0) + item->GetGrowthPetItemInfo().pet_max_time;
				item2->SetSocket(0, lExpireTime);
				item2->SetSocket(1, item->GetSocket(1));
				item2->SetSocket(2, item->GetSocket(2));

				item2->SetGrowthPetItemInfo(item->GetGrowthPetItemInfo());

				item2->UpdatePacket();
				item2->Save();

				// Remove Bag
				ITEM_MANAGER::Instance().RemoveItem(item, "PET_UNBAGGING");

				// Add Pet to Character
				item2->AddToCharacter(this, TItemPos(INVENTORY, wCell));

				// Send Message
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("%s emerges from the Transport Box."), item2->GetName());

				return true;
			}
		}
		break;

		case PET_FEEDSTUFF:
		{
			LPITEM item2 = GetItem(DestCell);

			if (!item2)
				return false;

			if (item2->IsExchanging())
				return false;

			if (!((item2->GetType() == ITEM_PET) && (item2->GetSubType() == PET_UPBRINGING)))
				return false;

			bool isDead = false;
			const long duration = (item2->GetSocket(0) - get_global_time()) / 60;
			if (duration < 0)
				isDead = true;

			TGrowthPetInfo petInfo = item2->GetGrowthPetItemInfo();

			time_t pet_duration = petInfo.pet_max_time;
			if (isDead)
			{
				pet_duration /= 2;
				petInfo.pet_birthday = time(0);
			}

			item2->SetSocket(0, time(0) + pet_duration);
			item2->SetGrowthPetItemInfo(petInfo);

			item->SetCount(item->GetCount() - 1);

			if (isDead)
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("%s wakes up and dives into the tasty meal."), item2->GetName());
			else
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Your pet enthusiastically tucks into the Protein Snack."));

			return true;
		}
		break;
#endif

		default:
			quest::CQuestManager::Instance().UseItem(GetPlayerID(), item, false);
			break;
		}
	}
	break;

#if defined(__GACHA_SYSTEM__)
	case ITEM_GACHA:
	{
		switch (item->GetSubType())
		{
			case USE_GACHA:
			{
				/*
				DWORD dwBoxVNum = item->GetVnum();
				std::vector<DWORD> vVNum;
				std::vector<DWORD> vCount;
				std::vector<LPITEM> vItems(0);
				int iCount = 0;
				if (GiveItemFromSpecialItemGroup(dwBoxVnum, vVNum, vCount, vItems, iCount))
				*/
				if (GiveItemFromSpecialItemGroup(item->GetVnum()))
				{
					if (item->GetSocket(0) > 1)
						item->SetSocket(0, item->GetSocket(0) - 1);
					else
						ITEM_MANAGER::instance().RemoveItem(item, "REMOVE (ITEM_GACHA)");
				}
			}
			break;

#if defined(__LUCKY_BOX__)
			case GEM_LUCKY_BOX_GACHA:
			case SPECIAL_LUCKY_BOX_GACHA:
				SetLuckyBoxSrcItem(item);
				break;
#endif
		}
	}
	break;
#endif

#if defined(__SOUL_SYSTEM__)
	case ITEM_SOUL:
	{
		struct SoulData
		{
			WORD point_type;
			DWORD affect_flag;
		};
		std::unordered_map<BYTE, SoulData> soul_map
		{
			{ SOUL_RED, { AFF_SOUL_RED, AFF_SOUL_RED }, },
			{ SOUL_BLUE, { AFF_SOUL_BLUE, AFF_SOUL_BLUE }, },
		};
	
		const auto& it = soul_map.find(item->GetSubType());
		if (it == soul_map.end())
		{
			sys_err("ITEM_SOUL: Unknown SubType");
			return false;
		}
	
		const auto& soul = it->second;
	
		CAffect* affect = nullptr;
		for (auto const& it : GetAffectContainer())
		{
			if (it != nullptr && it->dwType == AFFECT_SOUL)
			{
				if (it->wApplyOn == soul.point_type)
					if (item->GetSocket(1) != TRUE)
						return false;
	
				affect = it;
				continue;
			}
		}
	
		if (item->GetSocket(1) != TRUE)
		{
			AddAffect(AFFECT_SOUL, soul.point_type, item->GetID(), affect ? AFF_NONE : soul.affect_flag, item->GetSocket(0), 0, false /* override */);
	
			if (affect)
			{
				std::vector<CAffect> tmp_affects;
				std::vector<CAffect*> to_remove;
				for (const auto& [k, v] : soul_map)
				{
					CAffect* affect = FindAffect(AFFECT_SOUL, v.point_type);
					if (affect)
					{
						tmp_affects.emplace_back(*affect);
						to_remove.emplace_back(affect);
					}
				}
	
				if (!to_remove.empty())
				{
					for (const auto& it : to_remove)
						RemoveAffect(it);
				}
	
				if (!tmp_affects.empty())
				{
					for (const auto& it : tmp_affects)
						AddAffect(it.dwType, it.wApplyOn, it.lApplyValue, AFF_NONE, it.lDuration, 0, false /* override */);
				}
	
				AddAffect(AFFECT_SOUL, AFF_SOUL_MIX, 0, AFF_SOUL_MIX, item->GetSocket(0), 0, false /* override */);
			}
	
			item->SetSocket(1, TRUE);
			item->Lock(true);
		}
		else
		{
			RemoveAffect(AFFECT_SOUL, soul.point_type);
			RemoveAffect(AFFECT_SOUL, AFF_SOUL_MIX); // AFF_SOUL_MIX
	
			std::vector<CAffect> tmp_affects;
			std::vector<CAffect*> to_remove;
			for (const auto& affect : GetAffectContainer())
			{
				if (affect != nullptr && affect->dwType == AFFECT_SOUL)
				{
					tmp_affects.emplace_back(*affect);
					to_remove.emplace_back(affect);
				}
			}
	
			for (const auto& affect : to_remove)
				RemoveAffect(affect);
	
			if (!tmp_affects.empty())
			{
				for (const auto& affect : tmp_affects)
				{
					auto it = std::find_if(soul_map.begin(), soul_map.end(), [&](const auto& kv_pair) {
						return kv_pair.second.point_type == affect.wApplyOn;
						});
			
					if (it != soul_map.end())
						AddAffect(affect.dwType, affect.wApplyOn, affect.lApplyValue, it->second.affect_flag, affect.lDuration, 0, false/*override*/);
				}
			}
	
			item->SetSocket(1, FALSE);
			item->Lock(false);
		}
	}
	break;
#endif

	case ITEM_NONE:
		sys_err("Item type NONE %s", item->GetName());
		break;

	default:
		sys_log(0, "UseItemEx: Unknown type %s %d", item->GetName(), item->GetType());
		return false;
	}

	return true;
}

int g_nPortalLimitTime = 10;

bool CHARACTER::UseItem(TItemPos Cell, TItemPos DestCell)
{
	WORD wCell = Cell.cell;
	BYTE window_type = Cell.window_type;

	//WORD wDestCell = DestCell.cell;
	//BYTE bDestInven = DestCell.window_type;

	LPITEM item;

	if (!CanHandleItem())
	{
#if defined(__GROWTH_PET_SYSTEM__)
		if (IsGrowthPetDetermineWindow())
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use items while modifying your pet's stats."));
#endif
		return false;
	}
	
#if defined(__PREMIUM_PRIVATE_SHOP__)
	if (IsEditingPrivateShop())
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use items while editing your personal shop."));
		return false;
	}
#endif

	if (!IsValidItemPosition(Cell) || !(item = GetItem(Cell)))
		return false;

	// We don't want to use it if we are dragging it over another item of the same type...
	LPITEM destItem = GetItem(DestCell);
	if (destItem && item != destItem && destItem->IsStackable() && !IS_SET(destItem->GetAntiFlag(), ITEM_ANTIFLAG_STACK) && destItem->GetVnum() == item->GetVnum())
	{
		if (MoveItem(Cell, DestCell, 0))
			return false;
	}

	sys_log(0, "%s: USE_ITEM %s (inven %d, cell: %d)", GetName(), item->GetName(), window_type, wCell);

	if (item->IsExchanging())
		return false;

#ifdef ENABLE_SWITCHBOT
	if (Cell.IsSwitchbotPosition())
	{
		CSwitchbot* pkSwitchbot = CSwitchbotManager::Instance().FindSwitchbot(GetPlayerID());
		if (pkSwitchbot && pkSwitchbot->IsActive(Cell.cell))
		{
			return false;
		}

		int iEmptyCell = GetEmptyInventory(item->GetSize());

		if (iEmptyCell == -1)
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Cannot remove item from switchbot. Inventory is full."));
			return false;
		}

		MoveItem(Cell, TItemPos(INVENTORY, iEmptyCell), item->GetCount());
		return true;
	}
#endif

	if (!item->CanUsedBy(this))
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use this item because you do not fulfil all the requirements."));
		return false;
	}

	if (IsStun())
		return false;

	if (!FN_check_item_sex(this, item))
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You are not able to use that item because you do not have the right gender."));
		return false;
	}

#if defined(__CHANGE_LOOK_SYSTEM__)
	DWORD dwTransmutationVnum = item->GetTransmutationVnum();
	if (dwTransmutationVnum != 0)
	{
		TItemTable* pItemTable = ITEM_MANAGER::instance().GetTable(dwTransmutationVnum);

		if (!pItemTable->CanUseByJob(GetJob()))
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("[Transmutation] You cannot equip the transmuted item as it does not match your class."));
			return false;
		}

	#if defined(__COSTUME_SYSTEM__)
		if (pItemTable && pItemTable->IsCostume())
		{
			if ((IS_SET(pItemTable->GetAntiFlags(), ITEM_ANTIFLAG_MALE) && SEX_MALE == GET_SEX(this)) ||
				(IS_SET(pItemTable->GetAntiFlags(), ITEM_ANTIFLAG_FEMALE) && SEX_FEMALE == GET_SEX(this)))
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("[Transmutation] You cannot equip the transmuted item as it does not match your gender."));
				return false;
			}
		}
	}
	#endif
#endif

	// PREVENT_TRADE_WINDOW
	if (IS_SUMMON_ITEM(item, GetMapIndex()))
	{
		if (!IS_SUMMONABLE_ZONE(GetMapIndex()))
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This function is not available right now."));
			return false;
		}

		if (CThreeWayWar::instance().IsThreeWayWarMapIndex(GetMapIndex()))
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use a Scroll of the Location whilst taking part in a kingdom battle."));
			return false;
		}

		int iPulse = thecore_pulse();

		if (iPulse - GetSafeboxLoadTime() < PASSES_PER_SEC(g_nPortalLimitTime))
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("After opening the Storeroom you cannot use a Scroll of the Location for %d seconds."), g_nPortalLimitTime);

			if (test_server)
				ChatPacket(CHAT_TYPE_INFO, "[TestOnly]Pulse %d LoadTime %d PASS %d", iPulse, GetSafeboxLoadTime(), PASSES_PER_SEC(g_nPortalLimitTime));
			return false;
		}

		if (PreventTradeWindow(WND_ALL))
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use a Scroll of the Location while another window is open."));
			return false;
		}

		// PREVENT_REFINE_HACK
		{
			if (iPulse - GetRefineTime() < PASSES_PER_SEC(g_nPortalLimitTime))
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("After a trade, you cannot use a scroll for another %d seconds."), g_nPortalLimitTime);
				return false;
			}
		}
		// END_PREVENT_REFINE_HACK

		// PREVENT_ITEM_COPY
		{
			if (iPulse - GetMyShopTime() < PASSES_PER_SEC(g_nPortalLimitTime))
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("After opening a storeroom you cannot use a Scroll of the Location for another %d seconds."), g_nPortalLimitTime);
				return false;
			}

#if defined(__MAILBOX__)
			if (iPulse - GetMyMailBoxTime() < PASSES_PER_SEC(g_nPortalLimitTime))
			{
				ChatPacket(CHAT_TYPE_INFO, "You cannot use a Return Scroll %d seconds after opening a mailbox.", g_nPortalLimitTime);
				return false;
			}
#endif
		}
		// END_PREVENT_ITEM_COPY

		// if (item->GetVnum() != 70302)
		if (item->GetType() == ITEM_USE && item->GetSubType() == USE_TALISMAN)
		{
			PIXEL_POSITION posWarp;

			int x = 0;
			int y = 0;

			double nDist = 0;
			const double nDistant = 5000.0;

			if (item->GetVnum() == 22010)
			{
				x = item->GetSocket(0) - GetX();
				y = item->GetSocket(1) - GetY();
			}
			else if (item->GetVnum() == 22000)
			{
				SECTREE_MANAGER::instance().GetRecallPositionByEmpire(GetMapIndex(), GetEmpire(), posWarp);

				if (item->GetSocket(0) == 0)
				{
					x = posWarp.x - GetX();
					y = posWarp.y - GetY();
				}
				else
				{
					x = item->GetSocket(0) - GetX();
					y = item->GetSocket(1) - GetY();
				}
			}

			nDist = sqrt(pow((float)x, 2) + pow((float)y, 2));

			if (nDistant > nDist)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use the Scroll of the Location because the distance is too small."));
				if (test_server)
					ChatPacket(CHAT_TYPE_INFO, "PossibleDistant %f nNowDist %f", nDistant, nDist);
				return false;
			}
		}

		// PREVENT_PORTAL_AFTER_EXCHANGE
		if (iPulse - GetExchangeTime() < PASSES_PER_SEC(g_nPortalLimitTime))
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("After a trade you cannot use a Scroll of the Location for %d seconds."), g_nPortalLimitTime);
			return false;
		}
		// END_PREVENT_PORTAL_AFTER_EXCHANGE
	}

	if ((item->GetVnum() == 50200) || (item->GetVnum() == 71049))
	{
		if (PreventTradeWindow(WND_ALL))
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot open the Storeroom if another window is already open."));
			return false;
		}
	}
	// END_PREVENT_TRADE_WINDOW

	// Prevent item usage while running quest.
	if (quest::CQuestManager::instance().GetPCForce(GetPlayerID())->IsRunning())
		return false;

	if (IS_SET(item->GetFlag(), ITEM_FLAG_LOG))
	{
		DWORD vid = item->GetVID();
		int oldCount = item->GetCount();
		DWORD vnum = item->GetVnum();

		char hint[ITEM_NAME_MAX_LEN + 32 + 1];
		int len = snprintf(hint, sizeof(hint) - 32, "%s", item->GetName());

		if (len < 0 || len >= (int)sizeof(hint) - 32)
			len = (sizeof(hint) - 32) - 1;

		bool ret = UseItemEx(item, DestCell);

		if (NULL == ITEM_MANAGER::instance().FindByVID(vid)) // UseItemEx
		{
			LogManager::instance().ItemLog(this, vid, vnum, "REMOVE", hint);
		}
		else if (oldCount != item->GetCount())
		{
			snprintf(hint + len, sizeof(hint) - len, " %u", oldCount - 1);
			LogManager::instance().ItemLog(this, vid, vnum, "USE_ITEM", hint);
		}
		return (ret);
	}
	else
		return UseItemEx(item, DestCell);
}

bool CHARACTER::DropItem(TItemPos Cell, WORD wCount)
{
	LPITEM item = NULL;

	if (!CanHandleItem())
	{
		if (NULL != DragonSoul_RefineWindow_GetOpener())
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot move the item within the refinement window."));

#if defined(__GROWTH_PET_SYSTEM__)
		if (IsGrowthPetDetermineWindow())
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot move the item within the refinement window."));
#endif
		return false;
	}

	if (IsDead())
		return false;

	if (!IsValidItemPosition(Cell) || !(item = GetItem(Cell)))
		return false;

	if (item->IsExchanging())
		return false;

	if (item->isLocked())
		return false;

#if defined(__SOUL_BIND_SYSTEM__)
	if (item->IsSealed())
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot drop a soulbound item."));
		return false;
	}
#endif

	if (quest::CQuestManager::instance().GetPCForce(GetPlayerID())->IsRunning())
		return false;

	if (IS_SET(item->GetAntiFlag(), ITEM_ANTIFLAG_DROP | ITEM_ANTIFLAG_GIVE))
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot drop this item."));
		return false;
	}

	if (wCount == 0 || wCount > item->GetCount())
		wCount = item->GetCount();

	SyncQuickslot(QUICKSLOT_TYPE_ITEM, Cell.cell, WORD_MAX); // Quickslot

	LPITEM pkItemToDrop;

	if (wCount == item->GetCount())
	{
		item->RemoveFromCharacter();
		pkItemToDrop = item;
	}
	else
	{
		if (wCount == 0)
		{
			if (test_server)
				sys_log(0, "[DROP_ITEM] drop item count == 0");
			return false;
		}

		item->SetCount(item->GetCount() - wCount);
		ITEM_MANAGER::instance().FlushDelayedSave(item);

		pkItemToDrop = ITEM_MANAGER::instance().CreateItem(item->GetVnum(), wCount);

		// Copy item socket -- by mhh
		FN_copy_item_socket(pkItemToDrop, item);

		char szBuf[51 + 1];
		snprintf(szBuf, sizeof(szBuf), "%u %u", pkItemToDrop->GetID(), pkItemToDrop->GetCount());
		LogManager::instance().ItemLog(this, item, "ITEM_SPLIT", szBuf);
	}

	PIXEL_POSITION pxPos = GetXYZ();

	if (pkItemToDrop->AddToGround(GetMapIndex(), pxPos))
	{
		if (LC_IsYMIR())
			item->AttrLog();

		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The dropped item will vanish in 5 minutes."));
		pkItemToDrop->StartDestroyEvent();

		ITEM_MANAGER::instance().FlushDelayedSave(pkItemToDrop);

		char szHint[32 + 1];
		snprintf(szHint, sizeof(szHint), "%s %u %u", pkItemToDrop->GetName(), pkItemToDrop->GetCount(), pkItemToDrop->GetOriginalVnum());
		LogManager::instance().ItemLog(this, pkItemToDrop, "DROP", szHint);
		//Motion(MOTION_PICKUP);
	}

	return true;
}

#if defined(__NEW_DROP_DIALOG__)
bool CHARACTER::RemoveItem(TItemPos Cell)
{
	LPITEM item = NULL;

	if (!CanHandleItem())
	{
		if (NULL != DragonSoul_RefineWindow_GetOpener())
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot move the item within the refinement window."));

#if defined(__GROWTH_PET_SYSTEM__)
		if (IsGrowthPetDetermineWindow())
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot move the item within the refinement window."));
#endif
		return false;
	}

	if (IsDead())
		return false;

	if (!IsValidItemPosition(Cell) || !(item = GetItem(Cell)))
		return false;

	if (IS_SET(item->GetAntiFlag(), ITEM_ANTIFLAG_DESTROY))
		return false;

	if (item->IsExchanging())
		return false;

	if (item->isLocked())
		return false;

#if defined(__SOUL_BIND_SYSTEM__)
	if (item->IsSealed())
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot destroy a soulbound item."));
		return false;
	}
#endif

	if (quest::CQuestManager::instance().GetPCForce(GetPlayerID())->IsRunning())
		return false;

	if (item->GetCount() <= 0)
		return false;

	if (item->GetType() == ITEM_ARMOR || item->GetType() == ITEM_WEAPON)
	{
		if (item->GetSubType() != 6)
		{
			if (item->GetLimitType(0) == LIMIT_LEVEL && item->GetLimitValue(0) > 40)
			{
				int Success = number(1, 2);
				if (Success == 1)
				{
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You did not receive any fragments."));
				}
				else
				{
					int Fragments = 0;
					Fragments = number(5, 25);
					AutoGiveItem(51001, Fragments);
					ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have received %d fragments."), Fragments);
				}
			}
		}
	}

	SyncQuickslot(QUICKSLOT_TYPE_ITEM, Cell.cell, WORD_MAX);
	ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have deleted %s."), item->GetLocaleName());
#if defined(__GROWTH_PET_SYSTEM__)
	if (item->GetType() == ITEM_PET && item->GetSubType() == PET_UPBRINGING)
		ITEM_MANAGER::Instance().RemoveItem(item, "DESTROYED BY PLAYER");
	else
		ITEM_MANAGER::Instance().RemoveItem(item, "DESTROYED BY PLAYER");
#else
	ITEM_MANAGER::instance().RemoveItem(item, "DESTROYED BY PLAYER");
#endif

	return true;
}
#endif

bool CHARACTER::DropGold(int gold)
{
	if (gold <= 0 || (long long)gold > GetGold())
		return false;

	if (!CanHandleItem())
		return false;

	if (0 != g_GoldDropTimeLimitValue)
	{
		if (get_dword_time() < m_dwLastGoldDropTime + g_GoldDropTimeLimitValue)
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot throw the Gold away yet."));
			return false;
		}
	}

	m_dwLastGoldDropTime = get_dword_time();

	LPITEM item = ITEM_MANAGER::instance().CreateItem(1, gold);

	if (item)
	{
		PIXEL_POSITION pos = GetXYZ();

		if (item->AddToGround(GetMapIndex(), pos))
		{
			//Motion(MOTION_PICKUP);
			PointChange(POINT_GOLD, -gold, true);

			if (LC_IsBrazil())
			{
				if (gold >= 213)
					LogManager::instance().CharLog(this, gold, "DROP_GOLD", "");
			}
			else
			{
				if (gold > 1000)
					LogManager::instance().CharLog(this, gold, "DROP_GOLD", "");
			}

			if (!LC_IsBrazil())
			{
				item->StartDestroyEvent(150);
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The dropped item will disappear after %d minutes."), 150 / 60);
			}
			else
			{
				item->StartDestroyEvent(60);
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The dropped item will disappear after %d minutes."), 1);
			}
		}

		Save();
		return true;
	}

	return false;
}

#if defined(__CHEQUE_SYSTEM__)
bool CHARACTER::DropCheque(int cheque)
{
	if (cheque <= 0 || (long long)cheque > GetCheque())
		return false;

	if (!CanHandleItem())
		return false;

	if (0 != g_ChequeDropTimeLimitValue)
	{
		if (get_dword_time() < m_dwLastChequeDropTime + g_ChequeDropTimeLimitValue)
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot throw the Gold away yet."));
			return false;
		}
	}

	m_dwLastChequeDropTime = get_dword_time();

	LPITEM item = ITEM_MANAGER::instance().CreateItem(80020, cheque);

	if (item)
	{
		PIXEL_POSITION pos = GetXYZ();

		if (item->AddToGround(GetMapIndex(), pos))
		{
			PointChange(POINT_CHEQUE, -cheque, true);

			if (cheque > 1000)
				LogManager::instance().CharLog(this, cheque, "DROP_CHEQUE", "");

			if (!LC_IsBrazil())
			{
				item->StartDestroyEvent(150);
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The dropped item will disappear after %d minutes."), 150 / 60);
			}
			else
			{
				item->StartDestroyEvent(60);
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The dropped item will disappear after %d minutes."), 1);
			}
		}

		Save();
		return true;
	}

	return false;
}
#endif

bool CHARACTER::MoveItem(TItemPos Cell, TItemPos DestCell, WORD count)
{
	// ItemMove dupe exploit fix.
	{
		TItemPos tempSrc = Cell;
		TItemPos tempDst = DestCell;
		if (tempSrc.window_type == EQUIPMENT)
			tempSrc.window_type = INVENTORY;
	
		if (tempDst.window_type == EQUIPMENT)
			tempDst.window_type = INVENTORY;
	
		if (tempSrc == tempDst)
			return false;
	}

	LPITEM item = NULL;

	// NOTE : Prevent the item from being moved to the original slot.
	if (Cell.cell == DestCell.cell)
		return false;

	if (!IsValidItemPosition(Cell))
		return false;

	if (!(item = GetItem(Cell)))
		return false;

	if (item->IsExchanging())
		return false;

	if (item->GetCount() < count)
		return false;

	if (INVENTORY == Cell.window_type && Cell.cell >= INVENTORY_MAX_NUM && IS_SET(item->GetFlag(), ITEM_FLAG_IRREMOVABLE))
		return false;

	if (item->isLocked())
		return false;

	if (!IsValidItemPosition(DestCell))
		return false;

	if (!CanHandleItem())
	{
		if (NULL != DragonSoul_RefineWindow_GetOpener())
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot move the item within the refinement window."));
#if defined(__AURA_COSTUME_SYSTEM__)
		if (IsAuraRefineWindowOpen())
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot move the item within the refinement window."));
#endif
#if defined(__GROWTH_PET_SYSTEM__)
		if (IsGrowthPetDetermineWindow())
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot move the item within the refinement window."));
#endif
		return false;
	}

	if (DestCell.window_type != DRAGON_SOUL_INVENTORY && DestCell.IsBeltInventoryPosition() && !CBeltInventoryHelper::CanMoveIntoBeltInventory(item))
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot equip this item in your belt inventory."));
		return false;
	}

#ifdef ENABLE_SWITCHBOT
	if (Cell.IsSwitchbotPosition() && CSwitchbotManager::Instance().IsActive(GetPlayerID(), Cell.cell))
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Cannot move active switchbot item."));
		return false;
	}

	if (DestCell.IsSwitchbotPosition() && !SwitchbotHelper::IsValidItem(item))
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Invalid item type for switchbot."));
		return false;
	}
#endif

#if defined(__SPECIAL_INVENTORY_SYSTEM__)
	if (DestCell.IsSkillBookInventoryPosition() && (item->IsEquipped() || Cell.IsBeltInventoryPosition()))
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You can't move this item into this inventory."));
		return false;
	}

	if (DestCell.IsUpgradeItemsInventoryPosition() && (item->IsEquipped() || Cell.IsBeltInventoryPosition()))
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You can't move this item into this inventory."));
		return false;
	}

	if (DestCell.IsStoneInventoryPosition() && (item->IsEquipped() || Cell.IsBeltInventoryPosition()))
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You can't move this item into this inventory."));
		return false;
	}

	if (DestCell.IsGiftBoxInventoryPosition() && (item->IsEquipped() || Cell.IsBeltInventoryPosition()))
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You can't move this item into this inventory."));
		return false;
	}

	if ((Cell.IsSkillBookInventoryPosition() && !DestCell.IsSkillBookInventoryPosition() && !DestCell.IsDefaultInventoryPosition()))
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You can't move this item into this inventory."));
		return false;
	}

	if (Cell.IsUpgradeItemsInventoryPosition() && !DestCell.IsUpgradeItemsInventoryPosition() && !DestCell.IsDefaultInventoryPosition())
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You can't move this item into this inventory."));
		return false;
	}

	if (Cell.IsStoneInventoryPosition() && !DestCell.IsStoneInventoryPosition() && !DestCell.IsDefaultInventoryPosition())
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You can't move this item into this inventory."));
		return false;
	}

	if (Cell.IsGiftBoxInventoryPosition() && !DestCell.IsGiftBoxInventoryPosition() && !DestCell.IsDefaultInventoryPosition())
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You can't move this item into this inventory."));
		return false;
	}

	if (Cell.IsDefaultInventoryPosition() && DestCell.IsSkillBookInventoryPosition())
	{
		if (!item->IsSkillBook())
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You can only move skill books into this inventory."));
			return false;
		}
	}

	if (Cell.IsDefaultInventoryPosition() && DestCell.IsUpgradeItemsInventoryPosition())
	{
		if (!item->IsUpgradeItem())
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You can only move upgrade items into this inventory."));
			return false;
		}
	}

	if (Cell.IsDefaultInventoryPosition() && DestCell.IsStoneInventoryPosition())
	{
		if (!item->IsStone())
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You can only move stones into this inventory."));
			return false;
		}
	}

	if (Cell.IsDefaultInventoryPosition() && DestCell.IsGiftBoxInventoryPosition())
	{
		if (!item->IsGiftBox())
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You can only move chests into this inventory."));
			return false;
		}
	}
#endif

#if defined(__PREMIUM_PRIVATE_SHOP__)
	if (IsEditingPrivateShop())
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot move items while your personal shop window is open."));
		return false;
	}
#endif

	if (Cell.IsEquipPosition())
	{
		if (!CanUnequipNow(item))
			return false;

#if defined(__WEAPON_COSTUME_SYSTEM__)
		int iWearCell = item->FindEquipCell(this);
		if (iWearCell == WEAR_WEAPON)
		{
			LPITEM pkCostumeWeapon = GetWear(WEAR_COSTUME_WEAPON);
			if (pkCostumeWeapon)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("If you want to change weapons, you must remove the weapon skin first."));
				return false;
			}
		}
#endif
	}

	if (item->IsBelt() && item->IsEquipped() && CBeltInventoryHelper::IsExistItemInBeltInventory(this))
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You can only discard the belt when there are no longer any items in its inventory."));
		return false;

		/*
		if (item->IsEquipped())
			UnequipItem(item);

		if (!CBeltInventoryHelper::ClearBelt(this))
			return false;
		*/
	}

	if (DestCell.IsEquipPosition())
	{
		if (GetItem(DestCell))
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have already equipped this kind of Dragon Stone."));
			return false;
		}

		EquipItem(item, DestCell.cell - INVENTORY_MAX_NUM);
	}
	else
	{
		if (item->IsDragonSoul())
		{
			if (item->IsEquipped())
			{
				return DSManager::instance().PullOut(this, DestCell, item);
			}
			else
			{
				if (DestCell.window_type != DRAGON_SOUL_INVENTORY)
				{
					return false;
				}

				if (!DSManager::instance().IsValidCellForThisItem(item, DestCell))
					return false;
			}
		}
		else if (DRAGON_SOUL_INVENTORY == DestCell.window_type)
			return false;

		LPITEM item2;

		if ((item2 = GetItem(DestCell)) && item != item2 && item2->IsStackable() &&
			!IS_SET(item2->GetAntiFlag(), ITEM_ANTIFLAG_STACK) &&
			item2->GetVnum() == item->GetVnum() && !item2->IsExchanging())
		{
			for (int i = 0; i < ITEM_SOCKET_MAX_NUM; ++i)
				if (item2->GetSocket(i) != item->GetSocket(i))
					return false;

			if (count == 0)
				count = item->GetCount();

			sys_log(0, "%s: ITEM_STACK %s (window: %d, cell : %d) -> (window:%d, cell %d) count %d", GetName(), item->GetName(), Cell.window_type, Cell.cell,
				DestCell.window_type, DestCell.cell, count);

			count = MIN(gMaxItemCount - item2->GetCount(), count);

			item->SetCount(item->GetCount() - count);
			item2->SetCount(item2->GetCount() + count);
			return true;
		}

		if (!IsEmptyItemGrid(DestCell, item->GetSize(), Cell.cell))
		{
			return false;
		}

		if (count == 0 || count >= item->GetCount() || !item->IsStackable() || IS_SET(item->GetAntiFlag(), ITEM_ANTIFLAG_STACK))
		{
			sys_log(0, "%s: ITEM_MOVE %s (window: %d, cell : %d) -> (window:%d, cell %d) count %d", GetName(), item->GetName(), Cell.window_type, Cell.cell,
				DestCell.window_type, DestCell.cell, count);

			item->RemoveFromCharacter();
			SetItem(DestCell, item);

			if (INVENTORY == Cell.window_type && INVENTORY == DestCell.window_type)
				SyncQuickslot(QUICKSLOT_TYPE_ITEM, Cell.cell, DestCell.cell);
		}
		else if (count < item->GetCount())
		{
			sys_log(0, "%s: ITEM_SPLIT %s (window: %d, cell : %d) -> (window:%d, cell %d) count %d", GetName(), item->GetName(), Cell.window_type, Cell.cell, DestCell.window_type, DestCell.cell, count);

			item->SetCount(item->GetCount() - count);
			LPITEM item2 = ITEM_MANAGER::instance().CreateItem(item->GetVnum(), count);

			// Copy socket -- by mhh
			FN_copy_item_socket(item2, item);

			item2->AddToCharacter(this, DestCell);

			char szBuf[51 + 1];
			snprintf(szBuf, sizeof(szBuf), "%u %u %u %u ", item2->GetID(), item2->GetCount(), item->GetCount(), item->GetCount() + item2->GetCount());
			LogManager::instance().ItemLog(this, item, "ITEM_SPLIT", szBuf);
		}
	}

	return true;
}

namespace NPartyPickupDistribute
{
	struct FFindOwnership
	{
		LPITEM item;
		LPCHARACTER owner;

		FFindOwnership(LPITEM item)
			: item(item), owner(NULL)
		{
		}

		void operator () (LPCHARACTER ch)
		{
			if (item->IsOwnership(ch))
				owner = ch;
		}
	};

	struct FCountNearMember
	{
		int total;
		int x, y;

		FCountNearMember(LPCHARACTER center)
			: total(0), x(center->GetX()), y(center->GetY())
		{
		}

		void operator () (LPCHARACTER ch)
		{
			if (DISTANCE_APPROX(ch->GetX() - x, ch->GetY() - y) <= PARTY_DEFAULT_RANGE)
				total += 1;
		}
	};

	struct FMoneyDistributor
	{
		int total;
		LPCHARACTER c;
		int x, y;
		long long llMoney;

		FMoneyDistributor(LPCHARACTER center, long long llMoney)
			: total(0), c(center), x(center->GetX()), y(center->GetY()), llMoney(llMoney)
		{
		}

		void operator ()(LPCHARACTER ch)
		{
			if (ch != c)
				if (DISTANCE_APPROX(ch->GetX() - x, ch->GetY() - y) <= PARTY_DEFAULT_RANGE)
				{
					ch->PointChange(POINT_GOLD, llMoney, true);

					if (llMoney > 1000)
						LogManager::instance().CharLog(ch, llMoney, "GET_GOLD", "");
				}
		}
	};

#if defined(__CHEQUE_SYSTEM__)
	struct FChequeDistributor
	{
		int total;
		LPCHARACTER c;
		int x, y;
		int iCheque;

		FChequeDistributor(LPCHARACTER center, int iCheque)
			: total(0), c(center), x(center->GetX()), y(center->GetY()), iCheque(iCheque)
		{
		}

		void operator ()(LPCHARACTER ch)
		{
			if (ch != c)
				if (DISTANCE_APPROX(ch->GetX() - x, ch->GetY() - y) <= PARTY_DEFAULT_RANGE)
				{
					ch->PointChange(POINT_CHEQUE, iCheque, true);

					if (iCheque > 1000)
						LogManager::instance().CharLog(ch, iCheque, "GET_CHEQUE", "");
				}
		}
	};
#endif
}

void CHARACTER::GiveGold(long long llAmount)
{
	if (llAmount <= 0)
		return;

	sys_log(0, "GIVE_GOLD: %s %lld", GetName(), llAmount);

	if (GetParty())
	{
		LPPARTY pParty = GetParty();

		long long llTotal = llAmount;
		long long llMyAmount = llTotal;

		NPartyPickupDistribute::FCountNearMember funcCountNearMember(this);
		pParty->ForEachOnlineMember(funcCountNearMember);

		if (funcCountNearMember.total > 1)
		{
			long long llShare = llTotal / funcCountNearMember.total;
			llMyAmount -= llShare * (funcCountNearMember.total - 1);

			NPartyPickupDistribute::FMoneyDistributor funcMoneyDist(this, llShare);

			pParty->ForEachOnlineMember(funcMoneyDist);
		}

		PointChange(POINT_GOLD, llMyAmount, true);

		if (llMyAmount > 1000)
			LogManager::instance().CharLog(this, llMyAmount, "GET_GOLD", "");
	}
	else
	{
		PointChange(POINT_GOLD, llAmount, true);

		if (LC_IsBrazil())
		{
			if (llAmount >= 213)
				LogManager::instance().CharLog(this, llAmount, "GET_GOLD", "");
		}
		else
		{
			if (llAmount > 1000)
				LogManager::instance().CharLog(this, llAmount, "GET_GOLD", "");
		}
	}
}

#if defined(__CHEQUE_SYSTEM__)
void CHARACTER::GiveCheque(int iAmount)
{
	if (iAmount <= 0)
		return;

	sys_log(0, "GIVE_CHEQUE: %s %lld", GetName(), iAmount);

	if (GetParty())
	{
		LPPARTY pParty = GetParty();

		DWORD dwTotal = iAmount;
		DWORD dwMyAmount = dwTotal;

		NPartyPickupDistribute::FCountNearMember funcCountNearMember(this);
		pParty->ForEachOnlineMember(funcCountNearMember);

		if (funcCountNearMember.total > 1)
		{
			DWORD dwShare = dwTotal / funcCountNearMember.total;
			dwMyAmount -= dwShare * (funcCountNearMember.total - 1);

			NPartyPickupDistribute::FChequeDistributor funcChequeDist(this, dwShare);

			pParty->ForEachOnlineMember(funcChequeDist);
		}

		PointChange(POINT_CHEQUE, dwMyAmount, true);

		if (dwMyAmount > 1000)
			LogManager::instance().CharLog(this, dwMyAmount, "GET_CHEQUE", "");
	}
	else
	{
		PointChange(POINT_CHEQUE, iAmount, true);

		if (LC_IsBrazil())
		{
			if (iAmount >= 213)
				LogManager::instance().CharLog(this, iAmount, "GET_CHEQUE", "");
		}
		else
		{
			if (iAmount > 1000)
				LogManager::instance().CharLog(this, iAmount, "GET_CHEQUE", "");
		}
	}
}
#endif

bool CHARACTER::PickupItem(DWORD dwVID)
{
	LPITEM item = ITEM_MANAGER::instance().FindByVID(dwVID);

	if (IsObserverMode())
		return false;

	if (!item || !item->GetSectree())
		return false;

	if (item->DistanceValid(this))
	{
		if (item->GetType() == ITEM_QUEST || IS_SET(item->GetFlag(), ITEM_FLAG_QUEST_USE | ITEM_FLAG_QUEST_USE_MULTIPLE))
		{
			if (quest::CQuestManager::instance().GetPCForce(GetPlayerID())->IsRunning())
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot pickup this item if you're using quests"));
				return false;
			}
		}
		if (item->IsOwnership(this))
		{
#if defined(__LOOT_FILTER_SYSTEM__)
			if (GetLootFilter() && !GetLootFilter()->CanPickUpItem(item))
			{
				if (!GetLootFilter()->IsLootFilteredItem(dwVID))
				{
					GetLootFilter()->InsertLootFilteredItem(dwVID);

					if (GetDesc())
					{
						TPacketGCLootFilter p;
						p.header = HEADER_GC_LOOT_FILTER;
						p.enable = false;
						p.vid = dwVID;
						GetDesc()->Packet(&p, sizeof(p));
					}
				}
				
				ChatPacket(CHAT_TYPE_INFO, "No loot will be collected as the loot filter is deactivated.");
				return false;
			}
#endif

			if (item->GetType() == ITEM_ELK)
			{
				GiveGold(item->GetCount());
				item->RemoveFromGround();

				M2_DESTROY_ITEM(item);

				Save();
			}
			else
			{
				if (item->IsStackable() && !IS_SET(item->GetAntiFlag(), ITEM_ANTIFLAG_STACK))
				{
					WORD wCount = item->GetCount();

#if defined(__EXTEND_INVEN_SYSTEM__)
					for (int i = 0; i < InventorySize(); ++i)
#else
					for (int i = 0; i < INVENTORY_MAX_NUM; ++i)
#endif
					{
						LPITEM item2 = GetInventoryItem(i);

						if (!item2)
							continue;

						if (item2->GetVnum() == item->GetVnum())
						{
							int j;

							for (j = 0; j < ITEM_SOCKET_MAX_NUM; ++j)
							{
								if (item2->GetSocket(j) != item->GetSocket(j))
									break;
							}

							if (j != ITEM_SOCKET_MAX_NUM)
								continue;

							WORD wCount2 = MIN(gMaxItemCount - item2->GetCount(), wCount);
							wCount -= wCount2;

							item2->SetCount(item2->GetCount() + wCount2);

							if (wCount == 0)
							{
#if defined(__CHATTING_WINDOW_SETTINGS__)
								ChatPacket(CHAT_TYPE_ITEM_INFO, LC_TEXT("%s received"), item2->GetLocaleName());
#else
								ChatPacket(CHAT_TYPE_INFO, LC_TEXT("%s received"), item2->GetLocaleName());
#endif
								M2_DESTROY_ITEM(item);

								//if (item2->GetType() == ITEM_QUEST)
								quest::CQuestManager::instance().PickupItem(GetPlayerID(), item2);
								return true;
							}
						}
					}

					item->SetCount(wCount);
				}
#if defined(__SPECIAL_INVENTORY_SYSTEM__)
				if ((item->IsSkillBook() || item->IsUpgradeItem() || item->IsStone() || item->IsGiftBox()) && item->IsStackable() && !IS_SET(item->GetAntiFlag(), ITEM_ANTIFLAG_STACK))
				{
					WORD wCount = item->GetCount();

					for (int i = SKILL_BOOK_INVENTORY_SLOT_START; i < GIFT_BOX_INVENTORY_SLOT_END; ++i)
					{
						LPITEM item2 = GetInventoryItem(i);

						if (!item2)
							continue;

						if (item2->GetVnum() == item->GetVnum())
						{
							int j;

							for (j = 0; j < ITEM_SOCKET_MAX_NUM; ++j)
								if (item2->GetSocket(j) != item->GetSocket(j))
									break;

							if (j != ITEM_SOCKET_MAX_NUM)
								continue;

							WORD wCount2 = MIN(gMaxItemCount - item2->GetCount(), wCount);
							wCount -= wCount2;

							item2->SetCount(item2->GetCount() + wCount2);

							if (wCount == 0)
							{
#if defined(__CHATTING_WINDOW_RENEWAL__)
								ChatPacket(CHAT_TYPE_ITEM_INFO, LC_TEXT("%s received"), item2->GetLocaleName());
#else
								ChatPacket(CHAT_TYPE_INFO, LC_TEXT("%s received"), item2->GetLocaleName());
#endif
								M2_DESTROY_ITEM(item);

								//if (item2->GetType() == ITEM_QUEST)
								quest::CQuestManager::instance().PickupItem(GetPlayerID(), item2);
								return true;
							}
						}
					}

					item->SetCount(wCount);
				}
#endif
				int iEmptyCell;
				if (item->IsDragonSoul())
				{
					if ((iEmptyCell = GetEmptyDragonSoulInventory(item)) == -1)
					{
						sys_log(0, "No empty ds inventory pid %u size %ud itemid %u", GetPlayerID(), item->GetSize(), item->GetID());
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have too many items in your inventory."));
						return false;
					}
				}
#if defined(__SPECIAL_INVENTORY_SYSTEM__)
				else if (item->IsSkillBook())
				{
					if ((iEmptyCell = GetEmptySkillBookInventory(item->GetSize())) == -1)
					{
						sys_log(0, "No empty skill book inventory pid %u size %ud itemid %u", GetPlayerID(), item->GetSize(), item->GetID());
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have too many items in your special inventory."));
						return false;
					}
				}
				else if (item->IsUpgradeItem())
				{
					if ((iEmptyCell = GetEmptyUpgradeItemsInventory(item->GetSize())) == -1)
					{
						sys_log(0, "No empty refine inventory pid %u size %ud itemid %u", GetPlayerID(), item->GetSize(), item->GetID());
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have too many items in your special inventory."));
						return false;
					}
				}
				else if (item->IsStone())
				{
					if ((iEmptyCell = GetEmptyStoneInventory(item->GetSize())) == -1)
					{
						sys_log(0, "No empty stone inventory pid %u size %ud itemid %u", GetPlayerID(), item->GetSize(), item->GetID());
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have too many items in your special inventory."));
						return false;
					}
				}
				else if (item->IsGiftBox())
				{
					if ((iEmptyCell = GetEmptyGiftBoxInventory(item->GetSize())) == -1)
					{
						sys_log(0, "No empty gift box inventory pid %u size %ud itemid %u", GetPlayerID(), item->GetSize(), item->GetID());
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have too many items in your special inventory."));
						return false;
					}
				}
#endif
				else
				{
					if ((iEmptyCell = GetEmptyInventory(item->GetSize())) == -1)
					{
						sys_log(0, "No empty inventory pid %u size %ud itemid %u", GetPlayerID(), item->GetSize(), item->GetID());
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have too many items in your inventory."));
						return false;
					}
				}

				item->RemoveFromGround();

				if (item->IsDragonSoul())
					item->AddToCharacter(this, TItemPos(DRAGON_SOUL_INVENTORY, iEmptyCell));
#if defined(__SPECIAL_INVENTORY_SYSTEM__)
				else if (item->IsSkillBook())
				{
					int iOpenCount = GetQuestFlag("special_inventory.open_count");
					if (iOpenCount < 3)
					{
						ChatPacket(CHAT_TYPE_NOTICE, LC_TEXT("%s was added to your special inventory."), item->GetLocaleName());
						ChatPacket(CHAT_TYPE_COMMAND, "OpenSpecialInventoryWindow 0");
						SetQuestFlag("special_inventory.open_count", iOpenCount + 1);
					}
					item->AddToCharacter(this, TItemPos(INVENTORY, iEmptyCell));
				}
				else if (item->IsUpgradeItem())
				{
					int iOpenCount = GetQuestFlag("special_inventory.open_count");
					if (iOpenCount < 3)
					{
						ChatPacket(CHAT_TYPE_NOTICE, LC_TEXT("%s was added to your special inventory."), item->GetLocaleName());
						ChatPacket(CHAT_TYPE_COMMAND, "OpenSpecialInventoryWindow 1");
						SetQuestFlag("special_inventory.open_count", iOpenCount + 1);
					}
					item->AddToCharacter(this, TItemPos(INVENTORY, iEmptyCell));
				}
				else if (item->IsStone())
				{
					int iOpenCount = GetQuestFlag("special_inventory.open_count");
					if (iOpenCount < 3)
					{
						ChatPacket(CHAT_TYPE_NOTICE, LC_TEXT("%s was added to your special inventory."), item->GetLocaleName());
						ChatPacket(CHAT_TYPE_COMMAND, "OpenSpecialInventoryWindow 2");
						SetQuestFlag("special_inventory.open_count", iOpenCount + 1);
					}
					item->AddToCharacter(this, TItemPos(INVENTORY, iEmptyCell));
				}
				else if (item->IsGiftBox())
				{
					int iOpenCount = GetQuestFlag("special_inventory.open_count");
					if (iOpenCount < 3)
					{
						ChatPacket(CHAT_TYPE_NOTICE, LC_TEXT("%s was added to your special inventory."), item->GetLocaleName());
						ChatPacket(CHAT_TYPE_COMMAND, "OpenSpecialInventoryWindow 3");
						SetQuestFlag("special_inventory.open_count", iOpenCount + 1);
					}
					item->AddToCharacter(this, TItemPos(INVENTORY, iEmptyCell));
				}
#endif
				else
					item->AddToCharacter(this, TItemPos(INVENTORY, iEmptyCell));

				char szHint[32 + 1];
				snprintf(szHint, sizeof(szHint), "%s %u %u", item->GetName(), item->GetCount(), item->GetOriginalVnum());
				LogManager::instance().ItemLog(this, item, "GET", szHint);
#if defined(__CHATTING_WINDOW_SETTINGS__)
				ChatPacket(CHAT_TYPE_ITEM_INFO, LC_TEXT("%s received"), item->GetLocaleName());
#else
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("%s received"), item->GetLocaleName());
#endif

				//if (item->GetType() == ITEM_QUEST)
				if (item->GetType() == ITEM_QUEST || IS_SET(item->GetFlag(), ITEM_FLAG_QUEST_USE | ITEM_FLAG_QUEST_USE_MULTIPLE))
					quest::CQuestManager::instance().PickupItem(GetPlayerID(), item);
			}

			//Motion(MOTION_PICKUP);
			return true;
		}
		// Suppressed the inability to pickup items from the party that are within the anti flags.
		else if (/*!IS_SET(item->GetAntiFlag(), ITEM_ANTIFLAG_GIVE | ITEM_ANTIFLAG_DROP) &&*/ GetParty())
		{
			NPartyPickupDistribute::FFindOwnership funcFindOwnership(item);
			GetParty()->ForEachOnlineMember(funcFindOwnership);

			LPCHARACTER owner = funcFindOwnership.owner;
			if (!owner)
				return false;

			int iEmptyCell;

			if (item->IsDragonSoul())
			{
				if (!(owner && (iEmptyCell = owner->GetEmptyDragonSoulInventory(item)) != -1))
				{
					owner = this;

					if ((iEmptyCell = GetEmptyDragonSoulInventory(item)) == -1)
					{
						owner->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have too many items in your inventory."));
						return false;
					}
				}
			}
#if defined(__SPECIAL_INVENTORY_SYSTEM__)
			else if (item->IsSkillBook())
			{
				if (!(owner && (iEmptyCell = owner->GetEmptySkillBookInventory(item->GetSize())) != -1))
				{
					owner = this;

					if ((iEmptyCell = GetEmptySkillBookInventory(item->GetSize())) == -1)
					{
						owner->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have too many items in your book inventory."));
						return false;
					}
				}
			}
			else if (item->IsUpgradeItem())
			{
				if (!(owner && (iEmptyCell = owner->GetEmptyUpgradeItemsInventory(item->GetSize())) != -1))
				{
					owner = this;

					if ((iEmptyCell = GetEmptyUpgradeItemsInventory(item->GetSize())) == -1)
					{
						owner->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have too many items in your upgrade inventory."));
						return false;
					}
				}
			}
			else if (item->IsStone())
			{
				if (!(owner && (iEmptyCell = owner->GetEmptyStoneInventory(item->GetSize())) != -1))
				{
					owner = this;

					if ((iEmptyCell = GetEmptyStoneInventory(item->GetSize())) == -1)
					{
						owner->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have too many items in your stone inventory."));
						return false;
					}
				}
			}
			else if (item->IsGiftBox())
			{
				if (!(owner && (iEmptyCell = owner->GetEmptyGiftBoxInventory(item->GetSize())) != -1))
				{
					owner = this;

					if ((iEmptyCell = GetEmptyGiftBoxInventory(item->GetSize())) == -1)
					{
						owner->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have too many items in your gift inventory."));
						return false;
					}
				}
			}
#endif
			else
			{
				if (!(owner && (iEmptyCell = owner->GetEmptyInventory(item->GetSize())) != -1))
				{
					owner = this;

					if ((iEmptyCell = GetEmptyInventory(item->GetSize())) == -1)
					{
						owner->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have too many items in your inventory."));
						return false;
					}
				}
			}

#if defined(__LOOT_FILTER_SYSTEM__)
			if (owner->GetLootFilter() && !owner->GetLootFilter()->CanPickUpItem(item))
			{
				if (owner == this)
				{
					if (!owner->GetLootFilter()->IsLootFilteredItem(dwVID))
					{
						owner->GetLootFilter()->InsertLootFilteredItem(dwVID);

						if (owner->GetDesc())
						{
							TPacketGCLootFilter p;
							p.header = HEADER_GC_LOOT_FILTER;
							p.enable = false;
							p.vid = dwVID;
							owner->GetDesc()->Packet(&p, sizeof(p));
						}
					}

					ChatPacket(CHAT_TYPE_INFO, "No loot will be collected as the loot filter is deactivated.");
				}
				else
				{
					ChatPacket(CHAT_TYPE_INFO, "No loot will be collected as a party member's loot filter is deactivated.");
				}

				return false;
			}
#endif

			item->RemoveFromGround();

			if (item->IsDragonSoul())
				item->AddToCharacter(owner, TItemPos(DRAGON_SOUL_INVENTORY, iEmptyCell));
#if defined(__SPECIAL_INVENTORY_SYSTEM__)
			else if (item->IsSkillBook())
				item->AddToCharacter(owner, TItemPos(INVENTORY, iEmptyCell));
			else if (item->IsUpgradeItem())
				item->AddToCharacter(owner, TItemPos(INVENTORY, iEmptyCell));
			else if (item->IsStone())
				item->AddToCharacter(owner, TItemPos(INVENTORY, iEmptyCell));
			else if (item->IsGiftBox())
				item->AddToCharacter(owner, TItemPos(INVENTORY, iEmptyCell));
#endif
			else
				item->AddToCharacter(owner, TItemPos(INVENTORY, iEmptyCell));

			char szHint[32 + 1];
			snprintf(szHint, sizeof(szHint), "%s %u %u", item->GetName(), item->GetCount(), item->GetOriginalVnum());
			LogManager::instance().ItemLog(owner, item, "GET", szHint);

			if (owner == this)
#if defined(__CHATTING_WINDOW_SETTINGS__)
				ChatPacket(CHAT_TYPE_ITEM_INFO, LC_TEXT("%s received"), item->GetLocaleName());
#else
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("%s received"), item->GetLocaleName());
#endif
			else
			{
#if defined(__CHATTING_WINDOW_SETTINGS__)
				owner->ChatPacket(CHAT_TYPE_ITEM_INFO, LC_TEXT("%s receives %s."), GetName(), item->GetLocaleName());
				ChatPacket(CHAT_TYPE_ITEM_INFO, LC_TEXT("Item Trade: %s, %s"), owner->GetName(), item->GetLocaleName());
#else
				owner->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("%s receives %s."), GetName(), item->GetLocaleName());
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Item Trade: %s, %s"), owner->GetName(), item->GetLocaleName());
#endif
			}

			//if (item->GetType() == ITEM_QUEST)
			if (item->GetType() == ITEM_QUEST || IS_SET(item->GetFlag(), ITEM_FLAG_QUEST_USE | ITEM_FLAG_QUEST_USE_MULTIPLE))
				quest::CQuestManager::instance().PickupItem(owner->GetPlayerID(), item);

			return true;
		}
	}

	return false;
}

#define VERIFY_MSG(exp, msg) \
	if ( (exp)) \
	{ \
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT(msg)); \
		return false; \
	}

bool CHARACTER::SwapItem(UINT bCell, UINT bDestCell)
{
	if (!CanHandleItem())
		return false;

	TItemPos srcCell(INVENTORY, bCell), destCell(INVENTORY, bDestCell);

	//if (bCell >= INVENTORY_MAX_NUM + WEAR_MAX_NUM || bDestCell >= INVENTORY_MAX_NUM + WEAR_MAX_NUM)
	if (srcCell.IsDragonSoulEquipPosition() || destCell.IsDragonSoulEquipPosition())
		return false;

	if (bCell == bDestCell)
		return false;

	if (srcCell.IsEquipPosition() && destCell.IsEquipPosition())
		return false;

	LPITEM item1, item2;

	if (srcCell.IsEquipPosition())
	{
		item1 = GetInventoryItem(bDestCell);
		item2 = GetInventoryItem(bCell);
	}
	else
	{
		item1 = GetInventoryItem(bCell);
		item2 = GetInventoryItem(bDestCell);
	}

	if (!item1 || !item2)
		return false;

	if (item1 == item2)
	{
		sys_log(0, "[WARNING][WARNING][HACK USER!] : %s %d %d", m_stName.c_str(), bCell, bDestCell);
		return false;
	}

	if (ITEM_BELT == item1->GetType() || ITEM_BELT == item2->GetType())
	{
		if (!CBeltInventoryHelper::ClearBelt(this))
			return false;
	}

	if (!IsEmptyItemGrid(TItemPos (INVENTORY, item1->GetCell()), item2->GetSize(), item1->GetCell()))
		return false;

	if (TItemPos(EQUIPMENT, item2->GetCell()).IsEquipPosition())
	{
		int bEquipCell = item2->GetCell() - INVENTORY_MAX_NUM;
		UINT bInvenCell = item1->GetCell();

		if (!CanUnequipNow(item2, TItemPos(INVENTORY, bInvenCell)) || !CanEquipNow(item1))
			return false;

		if (item2->IsDragonSoul() || item2->GetType() == ITEM_BELT)
		{
			if (!CanUnequipNow(item2) || !CanEquipNow(item1))
				return false;
		}

		if (item2->GetType() == ITEM_BELT && item2->IsEquipped() && CBeltInventoryHelper::IsExistItemInBeltInventory(this))
		{
			if (!CBeltInventoryHelper::ClearBelt(this))
				return false;
		}

		if (item1->GetType() == ITEM_BELT && item1->IsEquipped() && CBeltInventoryHelper::IsExistItemInBeltInventory(this))
		{
			if (!CBeltInventoryHelper::ClearBelt(this))
				return false;
		}

		if (bEquipCell != item1->FindEquipCell(this))
			return false;

		item2->RemoveFromCharacter();

		if (item1->EquipTo(this, bEquipCell))
#if defined(__WJ_PICKUP_ITEM_EFFECT__)
			item2->AddToCharacter(this, TItemPos(INVENTORY, bInvenCell), false);
#else
			item2->AddToCharacter(this, TItemPos(INVENTORY, bInvenCell));
#endif
		else
			sys_err("SwapItem cannot equip %s! item1 %s", item2->GetName(), item1->GetName());
	}
	else
	{
		UINT bCell1 = item1->GetCell();
		UINT bCell2 = item2->GetCell();

		item1->RemoveFromCharacter();
		item2->RemoveFromCharacter();

#if defined(__WJ_PICKUP_ITEM_EFFECT__)
		item1->AddToCharacter(this, TItemPos(INVENTORY, bCell2), false);
		item2->AddToCharacter(this, TItemPos(INVENTORY, bCell1), false);
#else
		item1->AddToCharacter(this, TItemPos(INVENTORY, bCell2));
		item2->AddToCharacter(this, TItemPos(INVENTORY, bCell1));
#endif
	}

	return true;
}

bool CHARACTER::UnequipItem(LPITEM item)
{
#if defined(__WEAPON_COSTUME_SYSTEM__)
	if (item->FindEquipCell(this) == WEAR_WEAPON)
	{
		LPITEM pCostumeWeapon = GetWear(WEAR_COSTUME_WEAPON);
		if (pCostumeWeapon)
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("If you want to change weapons, you must remove the weapon skin first."));
			return false;
		}
	}
#endif

	if (!CanUnequipNow(item))
		return false;

	if (item->IsDragonSoul() && DragonSoul_IsDeckActivated())
	{
		ChatPacket(CHAT_TYPE_INFO, "Simya aktifken simya cikaramazsiniz.");
		return false;
	}

	if (item->GetType() == ITEM_BELT && item->IsEquipped() && CBeltInventoryHelper::IsExistItemInBeltInventory(this))
	{
		if (!CBeltInventoryHelper::ClearBelt(this))
			return false;
	}

#if defined(__MOUNT_COSTUME_SYSTEM__)
	if (item->IsCostumeMount() && item->IsEquipped())
		UnMount();
#endif

	int pos;
	if (item->IsDragonSoul())
		pos = GetEmptyDragonSoulInventory(item);
#if defined(__SPECIAL_INVENTORY_SYSTEM__)
	else if (item->IsSkillBook())
		pos = GetEmptySkillBookInventory(item->GetSize());
	else if (item->IsUpgradeItem())
		pos = GetEmptyUpgradeItemsInventory(item->GetSize());
	else if (item->IsStone())
		pos = GetEmptyStoneInventory(item->GetSize());
	else if (item->IsGiftBox())
		pos = GetEmptyGiftBoxInventory(item->GetSize());
#endif
	else
		pos = GetEmptyInventory(item->GetSize());

	// HARD CODING
	if (item->GetVnum() == UNIQUE_ITEM_HIDE_ALIGNMENT_TITLE)
		ShowAlignment(true);

	item->RemoveFromCharacter();
	if (item->IsDragonSoul())
#if defined(__WJ_PICKUP_ITEM_EFFECT__)
		item->AddToCharacter(this, TItemPos(DRAGON_SOUL_INVENTORY, pos), false);
#else
		item->AddToCharacter(this, TItemPos(DRAGON_SOUL_INVENTORY, pos));
#endif
#if defined(__SPECIAL_INVENTORY_SYSTEM__)
	else if (item->IsSkillBook())
	#if defined(__WJ_PICKUP_ITEM_EFFECT__)
		item->AddToCharacter(this, TItemPos(INVENTORY, pos), false);
	#else
		item->AddToCharacter(this, TItemPos(INVENTORY, pos));
	#endif
	else if (item->IsUpgradeItem())
	#if defined(__WJ_PICKUP_ITEM_EFFECT__)
		item->AddToCharacter(this, TItemPos(INVENTORY, pos), false);
	#else
		item->AddToCharacter(this, TItemPos(INVENTORY, pos));
	#endif
	else if (item->IsStone())
	#if defined(__WJ_PICKUP_ITEM_EFFECT__)
		item->AddToCharacter(this, TItemPos(INVENTORY, pos), false);
	#else
		item->AddToCharacter(this, TItemPos(INVENTORY, pos));
	#endif
	else if (item->IsGiftBox())
	#if defined(__WJ_PICKUP_ITEM_EFFECT__)
		item->AddToCharacter(this, TItemPos(INVENTORY, pos), false);
	#else
		item->AddToCharacter(this, TItemPos(INVENTORY, pos));
	#endif
#endif
	else
#if defined(__WJ_PICKUP_ITEM_EFFECT__)
		item->AddToCharacter(this, TItemPos(INVENTORY, pos), false);
#else
		item->AddToCharacter(this, TItemPos(INVENTORY, pos));
#endif

	CheckMaximumPoints();

	return true;
}

bool CHARACTER::EquipItem(LPITEM item, int iCandidateCell)
{
	if (item->IsExchanging())
		return false;

	if (!item->IsEquipable())
		return false;

	if (!CanEquipNow(item))
		return false;

	int iWearCell = item->FindEquipCell(this, iCandidateCell);

	if (iWearCell < 0)
		return false;

	if (iWearCell == WEAR_BODY && IsRiding() && (item->GetVnum() >= 11901 && item->GetVnum() <= 11904))
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use it whilst riding a Horse."));
		return false;
	}

	if (iWearCell != WEAR_ARROW && IsPolymorphed())
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot change the equipped item while you are transformed."));
		return false;
	}

	if (FN_check_item_sex(this, item) == false)
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You are not able to use that item because you do not have the right gender."));
		return false;
	}

#if defined(__CHANGE_LOOK_SYSTEM__)
	DWORD dwTransmutationVnum = item->GetTransmutationVnum();
	if (dwTransmutationVnum != 0)
	{
		TItemTable* pItemTable = ITEM_MANAGER::instance().GetTable(dwTransmutationVnum);

		if (!pItemTable->CanUseByJob(GetJob()))
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("[Transmutation] You cannot equip the transmuted item as it does not match your class."));
			return false;
		}

	#if defined(__COSTUME_SYSTEM__)
		if (pItemTable && pItemTable->IsCostume())
		{
			if ((IS_SET(pItemTable->GetAntiFlags(), ITEM_ANTIFLAG_MALE) && SEX_MALE == GET_SEX(this)) ||
				(IS_SET(pItemTable->GetAntiFlags(), ITEM_ANTIFLAG_FEMALE) && SEX_FEMALE == GET_SEX(this)))
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("[Transmutation] You cannot equip the transmuted item as it does not match your gender."));
				return false;
			}
		}
	}
	#endif
#endif

	if (item->IsRideItem())
	{
		if (IsRiding())
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You're already riding. Get off first."));
			return false;
		}

		if (IsPolymorphed())
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot ride a Horse while you are transformed."));
			return false;
		}

#if defined(__MOUNT_COSTUME_SYSTEM__)
		if (item->IsRideItem())
		{
			DWORD dwMountVnum = item->GetMountVnum();
			if (dwMountVnum > 0)
				MountVnum(dwMountVnum);
		}
#endif
	}

#if defined(__GLOVE_SYSTEM__)
	if ((item->GetType() == ITEM_ARMOR && item->GetSubType() == ARMOR_GLOVE) && (GetQuestFlag("glove_system.can_equip_glove") == 0))
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot wear gloves yet."));
		return false;
	}
#endif

	DWORD dwCurTime = get_dword_time();

#if defined(__MOUNT_COSTUME_SYSTEM__)
	if (iWearCell != WEAR_ARROW && iWearCell != WEAR_COSTUME_MOUNT
		&& (dwCurTime - GetLastAttackTime() <= 1500 || dwCurTime - m_dwLastSkillTime <= 1500))
#else
	if (iWearCell != WEAR_ARROW
		&& (dwCurTime - GetLastAttackTime() <= 1500 || dwCurTime - m_dwLastSkillTime <= 1500))
#endif
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have to stand still to equip the item."));
		return false;
	}

#if defined(__WEAPON_COSTUME_SYSTEM__)
	if (iWearCell == WEAR_WEAPON)
	{
		if (item->GetType() == ITEM_WEAPON)
		{
			LPITEM pkCostumeWeapon = GetWear(WEAR_COSTUME_WEAPON);
			if (pkCostumeWeapon && pkCostumeWeapon->GetValue(3) != item->GetSubType())
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("If you want to change weapons, you must remove the weapon skin first."));
				return false;
			}
		}
		else
		{
			LPITEM pkCostumeWeapon = GetWear(WEAR_COSTUME_WEAPON);
			if (pkCostumeWeapon)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("If you want to change weapons, you must remove the weapon skin first."));
				return false;
			}
		}
	}
	else if (iWearCell == WEAR_COSTUME_WEAPON)
	{
		if (item->GetType() == ITEM_COSTUME && item->GetSubType() == COSTUME_WEAPON)
		{
			LPITEM pkWeapon = GetWear(WEAR_WEAPON);
			if (!pkWeapon)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You need to equip a weapon first."));
				return false;
			}
			else if (pkWeapon->GetType() != ITEM_WEAPON || item->GetValue(3) != pkWeapon->GetSubType())
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use this costume for this weapon."));
				return false;
			}
		}
	}
#endif

	// Dragon Soul Stone Special Treatment
	if (item->IsDragonSoul())
	{
		if (DragonSoul_IsDeckActivated())
		{
			ChatPacket(CHAT_TYPE_INFO, "Simya aktifken baska simya takamazsiniz.");
			return false;
		}
		// It cannot be worn if the same type of dragon spirit stone is already in it.
		// Dragon Soul Stone should not support swap.
		if (GetInventoryItem(INVENTORY_MAX_NUM + iWearCell))
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You are already carrying a Dragon Stone of this type."));
			return false;
		}

		if (!item->EquipTo(this, iWearCell))
		{
			return false;
		}
	}
	else
	{
		if (GetWear(iWearCell) && !IS_SET(GetWear(iWearCell)->GetFlag(), ITEM_FLAG_IRREMOVABLE))
		{
			if (item->GetWearFlag() == WEARABLE_ABILITY)
				return false;

			if (!SwapItem((WORD)item->GetCell(), (WORD)(INVENTORY_MAX_NUM + iWearCell)))
				return false;
		}
		else
		{
			BYTE bOldCell = item->GetCell();

			if (item->EquipTo(this, iWearCell))
			{
				SyncQuickslot(QUICKSLOT_TYPE_ITEM, bOldCell, iWearCell);
			}
		}
	}

	if ( item->IsEquipped())
	{
		if (-1 != item->GetProto()->cLimitRealTimeFirstUseIndex)
		{
			if (0 == item->GetSocket(1))
			{
				long duration = (0 != item->GetSocket(0)) ? item->GetSocket(0) : item->GetProto()->aLimits[(BYTE)item->GetProto()->cLimitRealTimeFirstUseIndex].lValue;

				if (0 == duration)
					duration = 60 * 60 * 24 * 7;

				item->SetSocket(0, time(0) + duration);
				item->StartRealTimeExpireEvent();
			}

			item->SetSocket(1, item->GetSocket(1) + 1);
		}

		if (item->GetVnum() == UNIQUE_ITEM_HIDE_ALIGNMENT_TITLE)
			ShowAlignment(false);

		if (item->IsRing() || item->IsCostume() && !item->IsCostumeMount())
			ChatPacket(CHAT_TYPE_COMMAND, "OpenCostumeWindow");

		const DWORD& dwVnum = item->GetVnum();

		// (71135)
		if (CItemVnumHelper::IsRamadanMoonRing(dwVnum))
			this->EffectPacket(SE_EQUIP_RAMADAN_RING);
		// (71136)
		else if (CItemVnumHelper::IsHalloweenCandy(dwVnum))
			this->EffectPacket(SE_EQUIP_HALLOWEEN_CANDY);
		// (71143)
		else if (CItemVnumHelper::IsHappinessRing(dwVnum))
			this->EffectPacket(SE_EQUIP_HAPPINESS_RING);
		// (71145)
		else if (CItemVnumHelper::IsLovePendant(dwVnum))
			this->EffectPacket(SE_EQUIP_LOVE_PENDANT);
		// Magic Ring ( 71148 | 71149 )
		else if (CItemVnumHelper::IsMagicRing(dwVnum))
			this->EffectPacket(SE_EQUIP_MAGIC_RING);
		// Easter Candy (71188)
		else if (CItemVnumHelper::IsEasterCandy(dwVnum))
			this->EffectPacket(SE_EQUIP_EASTER_CANDY);
		// Chocolate Pendant (71199)
		else if (CItemVnumHelper::IsChocolatePendant(dwVnum))
			this->EffectPacket(SE_EQUIP_CHOCOLATE_PENDANT);
		// Nazar Pendant (71202)
		else if ( CItemVnumHelper::IsNazarPendant(dwVnum))
			this->EffectPacket(SE_EQUIP_NAZAR_PENDANT);
		// Guardian Pendant (72054)
		else if (CItemVnumHelper::IsGuardianPendant(dwVnum))
			this->EffectPacket(SE_EQUIP_GUARDIAN_PENDANT);
		// Gem Pendant (#) UNUSED
		else if (CItemVnumHelper::IsGemCandy(dwVnum))
			this->EffectPacket(SE_EQUIP_GEM_PENDANT);
		// Hero Medal (71158)
		else if (CItemVnumHelper::IsHeromedal(dwVnum))
			this->EffectPacket(SE_EQUIP_HEROMEDAL);
		// Speed Boots (72701)
		else if (CItemVnumHelper::IsSpeedBoots(dwVnum))
			this->EffectPacket(SE_EQUIP_BOOTS);
		// Emotion Mask (71011)
		else if (CItemVnumHelper::IsEmotionMask(dwVnum))
			this->EffectPacket(SE_EQUIP_EMOTION_MASK);

		// ITEM_UNIQUE, SpecialItemGroup, (item->GetSIGVnum() != NULL)
		else if ((ITEM_UNIQUE == item->GetType() || ITEM_RING == item->GetType()) && 0 != item->GetSIGVnum())
		{
			const CSpecialItemGroup* pGroup = ITEM_MANAGER::instance().GetSpecialItemGroup(item->GetSIGVnum());
			if (NULL != pGroup)
			{
				const CSpecialAttrGroup* pAttrGroup = ITEM_MANAGER::instance().GetSpecialAttrGroup(pGroup->GetAttrVnum(item->GetVnum()));
				if (NULL != pAttrGroup)
				{
					const std::string& std = pAttrGroup->m_stEffectFileName;
					SpecificEffectPacket(std.c_str());
				}
			}
		}
#if defined(__ACCE_COSTUME_SYSTEM__)
		else if ((item->GetType() == ITEM_COSTUME) && (item->GetSubType() == COSTUME_ACCE))
			this->EffectPacket(SE_EQUIP_ACCE);
#endif
#if defined(__AURA_COSTUME_SYSTEM__)
		else if ((item->GetType() == ITEM_COSTUME) && (item->GetSubType() == COSTUME_AURA))
			this->EffectPacket(SE_EQUIP_AURA);
#endif

		if (
			(ITEM_UNIQUE == item->GetType() && UNIQUE_SPECIAL_RIDE == item->GetSubType() && IS_SET(item->GetFlag(), ITEM_FLAG_QUEST_USE)) ||
			(ITEM_UNIQUE == item->GetType() && UNIQUE_SPECIAL_MOUNT_RIDE == item->GetSubType() && IS_SET(item->GetFlag(), ITEM_FLAG_QUEST_USE))
#if defined(__MOUNT_COSTUME_SYSTEM__)
			|| (ITEM_COSTUME == item->GetType() && COSTUME_MOUNT == item->GetSubType())
#endif
			)
		{
			quest::CQuestManager::instance().UseItem(GetPlayerID(), item, false);
		}
	}

	return true;
}

void CHARACTER::BuffOnAttr_AddBuffsFromItem(LPITEM pItem)
{
	for (int i = 0; i < sizeof(g_aBuffOnAttrPoints) / sizeof(g_aBuffOnAttrPoints[0]); i++)
	{
		TMapBuffOnAttrs::iterator it = m_map_buff_on_attrs.find(g_aBuffOnAttrPoints[i]);
		if (it != m_map_buff_on_attrs.end())
		{
			it->second->AddBuffFromItem(pItem);
		}
	}
}

void CHARACTER::BuffOnAttr_RemoveBuffsFromItem(LPITEM pItem)
{
	for (int i = 0; i < sizeof(g_aBuffOnAttrPoints) / sizeof(g_aBuffOnAttrPoints[0]); i++)
	{
		TMapBuffOnAttrs::iterator it = m_map_buff_on_attrs.find(g_aBuffOnAttrPoints[i]);
		if (it != m_map_buff_on_attrs.end())
		{
			it->second->RemoveBuffFromItem(pItem);
		}
	}
}

void CHARACTER::BuffOnAttr_ClearAll()
{
	for (TMapBuffOnAttrs::iterator it = m_map_buff_on_attrs.begin(); it != m_map_buff_on_attrs.end(); it++)
	{
		CBuffOnAttributes* pBuff = it->second;
		if (pBuff)
		{
			pBuff->Initialize();
		}
	}
}

void CHARACTER::BuffOnAttr_ValueChange(WORD wType, BYTE bOldValue, BYTE bNewValue)
{
	TMapBuffOnAttrs::iterator it = m_map_buff_on_attrs.find(wType);

	if (0 == bNewValue)
	{
		if (m_map_buff_on_attrs.end() == it)
			return;
		else
			it->second->Off();
	}
	else if (0 == bOldValue)
	{
		CBuffOnAttributes* pBuff;
		if (m_map_buff_on_attrs.end() == it)
		{
			switch (wType)
			{
			case POINT_ENERGY:
			{
				static BYTE abSlot[] = {
					WEAR_BODY,
					WEAR_HEAD,
					WEAR_FOOTS,
					WEAR_WRIST,
					WEAR_WEAPON,
					WEAR_NECK,
					WEAR_EAR,
					WEAR_SHIELD
#if defined(__PENDANT_SYSTEM__)
					, WEAR_PENDANT
#endif
#if defined(__GLOVE_SYSTEM__)
					, WEAR_GLOVE
#endif
				};
				static std::vector <BYTE> vec_slots(abSlot, abSlot + _countof(abSlot));
				pBuff = M2_NEW CBuffOnAttributes(this, wType, &vec_slots);
			}
			break;

			case POINT_COSTUME_ATTR_BONUS:
			{
				static BYTE abSlot[] = {
					WEAR_COSTUME_BODY,
					WEAR_COSTUME_HAIR,
#if defined(__WEAPON_COSTUME_SYSTEM__)
					WEAR_COSTUME_WEAPON,
#endif
				};
				static std::vector <BYTE> vec_slots(abSlot, abSlot + _countof(abSlot));
				pBuff = M2_NEW CBuffOnAttributes(this, wType, &vec_slots);
			}
			break;

			default:
				break;

			}
			m_map_buff_on_attrs.insert(TMapBuffOnAttrs::value_type(wType, pBuff));

		}
		else
			pBuff = it->second;

		pBuff->On(bNewValue);
	}
	else
	{
		if (m_map_buff_on_attrs.end() == it)
			return;
		else
			it->second->ChangeBuffValue(bNewValue);
	}
}

#if defined(__CUBE_RENEWAL__) && defined(__SET_ITEM__)
LPITEM CHARACTER::FindSpecifyItem(DWORD vnum, bool bIgnoreSetValue) const
#else
LPITEM CHARACTER::FindSpecifyItem(DWORD vnum) const
#endif
{
#if defined(__EXTEND_INVEN_SYSTEM__)
	for (int i = 0; i < InventorySize(); ++i)
#else
	for (int i = 0; i < INVENTORY_MAX_NUM; ++i)
#endif
	{
		if (GetInventoryItem(i) && GetInventoryItem(i)->GetVnum() == vnum)
		{
#if defined(__CUBE_RENEWAL__) && defined(__SET_ITEM__)
			if (bIgnoreSetValue && GetInventoryItem(i)->GetItemSetValue())
				continue;
#endif

			return GetInventoryItem(i);
		}
	}

#if defined(__SPECIAL_INVENTORY_SYSTEM__)
	for (int i = SKILL_BOOK_INVENTORY_SLOT_START; i < GIFT_BOX_INVENTORY_SLOT_END; ++i)
	{
		LPITEM item = GetInventoryItem(i);
		if (item && item->GetVnum() == vnum)
		{
#if defined(__CUBE_RENEWAL__) && defined(__SET_ITEM__)
			if (bIgnoreSetValue && item->GetItemSetValue())
				continue;
#endif
			if (m_pkMyShop && m_pkMyShop->IsSellingItem(item->GetID()))
				continue;

			return item;
		}
	}
#endif

	return NULL;
}

LPITEM CHARACTER::FindItemByID(DWORD id) const
{
#if defined(__EXTEND_INVEN_SYSTEM__)
	for (int i = 0; i < InventorySize(); ++i)
#else
	for (int i = 0; i < INVENTORY_MAX_NUM; ++i)
#endif
	{
		if (NULL != GetInventoryItem(i) && GetInventoryItem(i)->GetID() == id)
			return GetInventoryItem(i);
	}

	for (int i = BELT_INVENTORY_SLOT_START; i < BELT_INVENTORY_SLOT_END; ++i)
	{
		if (NULL != GetInventoryItem(i) && GetInventoryItem(i)->GetID() == id)
			return GetInventoryItem(i);
	}

	return NULL;
}

#if defined(__CUBE_RENEWAL__) && defined(__SET_ITEM__)
int CHARACTER::CountSpecifyItem(DWORD vnum, int iExceptionCell, bool bIgnoreSetValue) const
#else
int CHARACTER::CountSpecifyItem(DWORD vnum, int iExceptionCell) const
#endif
{
	int count = 0;
	LPITEM item;

#if defined(__EXTEND_INVEN_SYSTEM__)
	for (int i = 0; i < InventorySize(); ++i)
#else
	for (int i = 0; i < INVENTORY_MAX_NUM; ++i)
#endif
	{
		if (i == iExceptionCell)
			continue;

		item = GetInventoryItem(i);
		if (NULL != item && item->GetVnum() == vnum)
		{
#if defined(__CUBE_RENEWAL__) && defined(__SET_ITEM__)
			if (bIgnoreSetValue && item->GetItemSetValue())
				continue;
#endif

			if (m_pkMyShop && m_pkMyShop->IsSellingItem(item->GetID()))
			{
				continue;
			}
			else
			{
				count += item->GetCount();
			}
		}
	}

	for (int i = 0; i < DRAGON_SOUL_INVENTORY_MAX_NUM; ++i)
	{
		item = GetDragonSoulItem(i);
		if (item && item->GetVnum() == vnum)
		{
			count += item->GetCount();
		}
	}

#if defined(__SPECIAL_INVENTORY_SYSTEM__)
	for (int i = SKILL_BOOK_INVENTORY_SLOT_START; i < GIFT_BOX_INVENTORY_SLOT_END; ++i)
	{
		item = GetInventoryItem(i);
		if (NULL != item && item->GetVnum() == vnum)
		{
			if (m_pkMyShop && m_pkMyShop->IsSellingItem(item->GetID()))
			{
				continue;
			}
			else
			{
				count += item->GetCount();
			}
		}
	}
#endif

	return count;
}

#if defined(__CUBE_RENEWAL__) && defined(__SET_ITEM__)
void CHARACTER::RemoveSpecifyItem(DWORD vnum, DWORD count, int iExceptionCell, bool bIgnoreSetValue)
#else
void CHARACTER::RemoveSpecifyItem(DWORD vnum, DWORD count, int iExceptionCell)
#endif
{
	if (0 == count)
		return;

	for (UINT i = 0; i < INVENTORY_MAX_NUM; ++i)
	{
		if (i == iExceptionCell)
			continue;

		if (NULL == GetInventoryItem(i))
			continue;

		if (GetInventoryItem(i)->GetVnum() != vnum)
			continue;

#if defined(__CUBE_RENEWAL__) && defined(__SET_ITEM__)
		if (bIgnoreSetValue && GetInventoryItem(i)->GetItemSetValue())
			continue;
#endif

		if (m_pkMyShop)
		{
			bool isItemSelling = m_pkMyShop->IsSellingItem(GetInventoryItem(i)->GetID());
			if (isItemSelling)
				continue;
		}

		if (vnum >= 80003 && vnum <= 80007)
			LogManager::instance().GoldBarLog(GetPlayerID(), GetInventoryItem(i)->GetID(), QUEST, "RemoveSpecifyItem");

		if (count >= GetInventoryItem(i)->GetCount())
		{
			count -= GetInventoryItem(i)->GetCount();
			GetInventoryItem(i)->SetCount(0);

			if (0 == count)
				return;
		}
		else
		{
			GetInventoryItem(i)->SetCount(GetInventoryItem(i)->GetCount() - count);
			return;
		}
	}

	for (UINT i = 0; i < DRAGON_SOUL_INVENTORY_MAX_NUM; ++i)
	{
		if (NULL == GetDragonSoulItem(i))
			continue;

		if (GetDragonSoulItem(i)->GetVnum() != vnum)
			continue;

		if (count >= GetDragonSoulItem(i)->GetCount())
		{
			count -= GetDragonSoulItem(i)->GetCount();
			GetDragonSoulItem(i)->SetCount(0);

			if (0 == count)
				return;
		}
		else
		{
			GetDragonSoulItem(i)->SetCount(GetInventoryItem(i)->GetCount() - count);
			return;
		}
	}

#if defined(__SPECIAL_INVENTORY_SYSTEM__)
	for (UINT i = SKILL_BOOK_INVENTORY_SLOT_START; i < GIFT_BOX_INVENTORY_SLOT_END; ++i)
	{
		if (NULL == GetInventoryItem(i))
			continue;

		if (GetInventoryItem(i)->GetVnum() != vnum)
			continue;

		if (m_pkMyShop)
		{
			bool isItemSelling = m_pkMyShop->IsSellingItem(GetInventoryItem(i)->GetID());
			if (isItemSelling)
				continue;
		}

		if (vnum >= 80003 && vnum <= 80007)
			LogManager::instance().GoldBarLog(GetPlayerID(), GetInventoryItem(i)->GetID(), QUEST, "RemoveSpecifyItem");

		if (count >= GetInventoryItem(i)->GetCount())
		{
			count -= GetInventoryItem(i)->GetCount();
			GetInventoryItem(i)->SetCount(0);

			if (0 == count)
				return;
		}
		else
		{
			GetInventoryItem(i)->SetCount(GetInventoryItem(i)->GetCount() - count);
			return;
		}
	}
#endif

	if (count)
		sys_log(0, "CHARACTER::RemoveSpecifyItem cannot remove enough item vnum %u, still remain %d", vnum, count);
}

#if defined(__GROWTH_PET_SYSTEM__)
int CHARACTER::CountSpecifyPetFeedItem(uint32_t vnum, int iExceptionCell) const
{
	int	count = 0;
	LPITEM item;

	for (int i = 0; i < PET_MAX_FEED_SLOT; ++i)
	{
		if (i == iExceptionCell)
			continue;

		item = GetInventoryFeedItem(i);
		if (nullptr != item && item->GetVnum() == vnum)
		{
			if (m_pkMyShop && m_pkMyShop->IsSellingItem(item->GetID()))
			{
				continue;
			}
			else
			{
				count += item->GetCount();
			}
		}
	}

	return count;
}

void CHARACTER::RemoveSpecifyPetFeedItem(uint32_t vnum, uint32_t count, int iExceptionCell)
{
	if (0 == count)
		return;

	for (uint32_t i = 0; i < PET_MAX_FEED_SLOT; ++i)
	{
		if (i == iExceptionCell)
			continue;

		if (nullptr == GetInventoryFeedItem(i))
			continue;

		if (GetInventoryFeedItem(i)->GetVnum() != vnum)
			continue;

		if (m_pkMyShop)
		{
			bool isItemSelling = m_pkMyShop->IsSellingItem(GetInventoryFeedItem(i)->GetID());
			if (isItemSelling)
				continue;
		}

		if (count >= GetInventoryFeedItem(i)->GetCount())
		{
			count -= GetInventoryFeedItem(i)->GetCount();
			GetInventoryFeedItem(i)->SetCount(0);

			if (0 == count)
				return;
		}
		else
		{
			GetInventoryFeedItem(i)->SetCount(GetInventoryFeedItem(i)->GetCount() - count);
			return;
		}
	}

	if (count)
		sys_log(0, "CHARACTER::RemoveSpecifyPetFeedItem cannot remove enough item vnum %u, still remain %d", vnum, count);
}
#endif

int CHARACTER::CountSpecifyTypeItem(BYTE type) const
{
	int count = 0;

#if defined(__EXTEND_INVEN_SYSTEM__)
	for (int i = 0; i < InventorySize(); ++i)
#else
	for (int i = 0; i < INVENTORY_MAX_NUM; ++i)
#endif
	{
		LPITEM pItem = GetInventoryItem(i);
		if (pItem != NULL && pItem->GetType() == type)
		{
			count += pItem->GetCount();
		}
	}

	return count;
}

void CHARACTER::RemoveSpecifyTypeItem(BYTE type, int count)
{
	if (0 == count)
		return;

	for (UINT i = 0; i < INVENTORY_MAX_NUM; ++i)
	{
		if (NULL == GetInventoryItem(i))
			continue;

		if (GetInventoryItem(i)->GetType() != type)
			continue;

		if (m_pkMyShop)
		{
			bool isItemSelling = m_pkMyShop->IsSellingItem(GetInventoryItem(i)->GetID());
			if (isItemSelling)
				continue;
		}

		if (count >= GetInventoryItem(i)->GetCount())
		{
			count -= GetInventoryItem(i)->GetCount();
			GetInventoryItem(i)->SetCount(0);

			if (0 == count)
				return;
		}
		else
		{
			GetInventoryItem(i)->SetCount(GetInventoryItem(i)->GetCount() - count);
			return;
		}
	}

	for (UINT i = 0; i < DRAGON_SOUL_INVENTORY_MAX_NUM; ++i)
	{
		if (NULL == GetDragonSoulItem(i))
			continue;

		if (GetDragonSoulItem(i)->GetType() != type)
			continue;

		if (count >= GetDragonSoulItem(i)->GetCount())
		{
			count -= GetDragonSoulItem(i)->GetCount();
			GetDragonSoulItem(i)->SetCount(0);

			if (0 == count)
				return;
		}
		else
		{
			GetDragonSoulItem(i)->SetCount(GetInventoryItem(i)->GetCount() - count);
			return;
		}
	}

#if defined(__SPECIAL_INVENTORY_SYSTEM__)
	for (UINT i = SKILL_BOOK_INVENTORY_SLOT_START; i < GIFT_BOX_INVENTORY_SLOT_END; ++i)
	{
		if (NULL == GetInventoryItem(i))
			continue;

		if (GetInventoryItem(i)->GetType() != type)
			continue;

		if (m_pkMyShop)
		{
			bool isItemSelling = m_pkMyShop->IsSellingItem(GetInventoryItem(i)->GetID());
			if (isItemSelling)
				continue;
		}

		if (count >= GetInventoryItem(i)->GetCount())
		{
			count -= GetInventoryItem(i)->GetCount();
			GetInventoryItem(i)->SetCount(0);

			if (0 == count)
				return;
		}
		else
		{
			GetInventoryItem(i)->SetCount(GetInventoryItem(i)->GetCount() - count);
			return;
		}
	}
#endif
}

#if defined(__WJ_PICKUP_ITEM_EFFECT__)
void CHARACTER::AutoGiveItem(LPITEM item, bool longOwnerShip, bool isHighLight)
#else
void CHARACTER::AutoGiveItem(LPITEM item, bool longOwnerShip)
#endif
{
	if (NULL == item)
	{
		sys_err("NULL point.");
		return;
	}

	if (item->GetOwner())
	{
		sys_err("item %d 's owner exists!", item->GetID());
		return;
	}

	int cell;
	if (item->IsDragonSoul())
	{
		cell = GetEmptyDragonSoulInventory(item);
	}
#if defined(__SPECIAL_INVENTORY_SYSTEM__)
	else if (item->IsSkillBook())
	{
		cell = GetEmptySkillBookInventory(item->GetSize());
	}
	else if (item->IsUpgradeItem())
	{
		cell = GetEmptyUpgradeItemsInventory(item->GetSize());
	}
	else if (item->IsStone())
	{
		cell = GetEmptyStoneInventory(item->GetSize());
	}
	else if (item->IsGiftBox())
	{
		cell = GetEmptyGiftBoxInventory(item->GetSize());
	}
#endif
	else
	{
		cell = GetEmptyInventory(item->GetSize());
	}

	if (cell != -1)
	{
		if (item->IsDragonSoul())
			item->AddToCharacter(this, TItemPos(DRAGON_SOUL_INVENTORY, cell));
#if defined(__SPECIAL_INVENTORY_SYSTEM__)
		else if (item->IsSkillBook())
	#if defined(__WJ_PICKUP_ITEM_EFFECT__)
			item->AddToCharacter(this, TItemPos(INVENTORY, cell), isHighLight);
	#else
			item->AddToCharacter(this, TItemPos(INVENTORY, cell));
	#endif
		else if (item->IsUpgradeItem())
	#if defined(__WJ_PICKUP_ITEM_EFFECT__)
			item->AddToCharacter(this, TItemPos(INVENTORY, cell), isHighLight);
	#else
			item->AddToCharacter(this, TItemPos(INVENTORY, cell));
	#endif
		else if (item->IsStone())
	#if defined(__WJ_PICKUP_ITEM_EFFECT__)
			item->AddToCharacter(this, TItemPos(INVENTORY, cell), isHighLight);
	#else
			item->AddToCharacter(this, TItemPos(INVENTORY, cell));
	#endif
		else if (item->IsGiftBox())
	#if defined(__WJ_PICKUP_ITEM_EFFECT__)
			item->AddToCharacter(this, TItemPos(INVENTORY, cell), isHighLight);
	#else
			item->AddToCharacter(this, TItemPos(INVENTORY, cell));
	#endif
#endif
		else
#if defined(__WJ_PICKUP_ITEM_EFFECT__)
			item->AddToCharacter(this, TItemPos(INVENTORY, cell), isHighLight);
#else
			item->AddToCharacter(this, TItemPos(INVENTORY, cell));
#endif

		LogManager::instance().ItemLog(this, item, "SYSTEM", item->GetName());

		if (item->GetType() == ITEM_USE && item->GetSubType() == USE_POTION)
		{
			TQuickslot* pSlot;

			if (GetQuickslot(0, &pSlot) && pSlot->type == QUICKSLOT_TYPE_NONE)
			{
				TQuickslot slot;
				slot.type = QUICKSLOT_TYPE_ITEM;
				slot.pos = cell;
				SetQuickslot(0, slot);
			}
		}
	}
	else
	{
		item->AddToGround(GetMapIndex(), GetXYZ());
		item->StartDestroyEvent();

		if (longOwnerShip)
			item->SetOwnership(this, 300);
		else
			item->SetOwnership(this, 60);
		LogManager::instance().ItemLog(this, item, "SYSTEM_DROP", item->GetName());
	}
}

// Fix book stacking while sorting.
/* Removed
void CHARACTER::GiveSkillBook(DWORD dwSkillVnum, WORD wCount)
{
#if defined(__EXTEND_INVEN_SYSTEM__)
	for (int i = 0; i < InventorySize(); ++i)
#else
	for (int i = 0; i < INVENTORY_MAX_NUM; ++i)
#endif
	{
		LPITEM pkItem = GetInventoryItem(i);

		if (!pkItem)
			continue;

		if ((pkItem->GetType() == ITEM_SKILLBOOK || pkItem->GetType() == ITEM_SKILLFORGET) && pkItem->GetSocket(0) == dwSkillVnum)
		{
			WORD wCount2 = MIN(gMaxItemCount - pkItem->GetCount(), wCount);
			wCount -= wCount2;

			pkItem->SetCount(pkItem->GetCount() + wCount2);
			if (wCount == 0)
				return;
		}
	}

#if defined(__SPECIAL_INVENTORY_SYSTEM__)
	for (int i = SKILL_BOOK_INVENTORY_SLOT_START; i < SKILL_BOOK_INVENTORY_SLOT_END; ++i)
	{
		LPITEM pkItem = GetSkillBookInventoryItem(i);

		if (!pkItem)
			continue;

		if ((pkItem->GetType() == ITEM_SKILLBOOK || pkItem->GetType() == ITEM_SKILLFORGET) && pkItem->GetSocket(0) == dwSkillVnum)
		{
			WORD wCount2 = MIN(gMaxItemCount - pkItem->GetCount(), wCount);
			wCount -= wCount2;

			pkItem->SetCount(pkItem->GetCount() + wCount2);
			if (wCount == 0)
				return;
		}
	}
#endif

	LPITEM pkBookItem = AutoGiveItem(ITEM_SKILLBOOK_VNUM, wCount, false, false);
	if (NULL != pkBookItem)
		pkBookItem->SetSocket(0, dwSkillVnum);
} */

#if defined(__WJ_PICKUP_ITEM_EFFECT__)
LPITEM CHARACTER::AutoGiveItem(DWORD dwItemVnum, WORD wCount, int iRarePct, bool bMsg, bool isHighLight)
#else
LPITEM CHARACTER::AutoGiveItem(DWORD dwItemVnum, WORD wCount, int iRarePct, bool bMsg)
#endif
{
	TItemTable* p = ITEM_MANAGER::instance().GetTable(dwItemVnum);

	if (!p)
		return NULL;

	DBManager::instance().SendMoneyLog(MONEY_LOG_DROP, dwItemVnum, wCount);

	if (p->dwFlags & ITEM_FLAG_STACKABLE/* && p->bType != ITEM_BLEND*/)
	{
#if defined(__EXTEND_INVEN_SYSTEM__)
		for (int i = 0; i < InventorySize(); ++i)
#else
		for (int i = 0; i < INVENTORY_MAX_NUM; ++i)
#endif
		{
			LPITEM item = GetInventoryItem(i);

			if (!item)
				continue;

			if (item->GetVnum() == dwItemVnum && FN_check_item_socket(item))
			{
				if (IS_SET(p->dwFlags, ITEM_FLAG_MAKECOUNT))
				{
					if (wCount < p->alValues[1])
						wCount = p->alValues[1];
				}

				WORD wCount2 = MIN(gMaxItemCount - item->GetCount(), wCount);
				wCount -= wCount2;

				item->SetCount(item->GetCount() + wCount2);

				if (wCount == 0)
				{
					if (bMsg)
#if defined(__CHATTING_WINDOW_SETTINGS__)
						ChatPacket(CHAT_TYPE_ITEM_INFO, LC_TEXT("%s received"), item->GetLocaleName());
#else
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("%s received"), item->GetLocaleName());
#endif

					return item;
				}
			}
		}
#if defined(__SPECIAL_INVENTORY_SYSTEM__)
		for (int i = SKILL_BOOK_INVENTORY_SLOT_START; i < SKILL_BOOK_INVENTORY_SLOT_END; ++i)
		{
			LPITEM item = GetSkillBookInventoryItem(i);

			if (!item)
				continue;

			if (item->GetVnum() == dwItemVnum && FN_check_item_socket(item))
			{
				if (IS_SET(p->dwFlags, ITEM_FLAG_MAKECOUNT))
				{
					if (wCount < p->alValues[1])
						wCount = p->alValues[1];
				}

				WORD wCount2 = MIN(gMaxItemCount - item->GetCount(), wCount);
				wCount -= wCount2;

				item->SetCount(item->GetCount() + wCount2);

				if (wCount == 0)
				{
					if (bMsg)
#if defined(__CHATTING_WINDOW_RENEWAL__)
						ChatPacket(CHAT_TYPE_ITEM_INFO, LC_TEXT("%s received"), item->GetLocaleName());
#else
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("%s received"), item->GetLocaleName());
#endif

					return item;
				}
			}
		}

		for (int i = UPGRADE_ITEMS_INVENTORY_SLOT_START; i < UPGRADE_ITEMS_INVENTORY_SLOT_END; ++i)
		{
			LPITEM item = GetUpgradeItemsInventoryItem(i);

			if (!item)
				continue;

			if (item->GetVnum() == dwItemVnum && FN_check_item_socket(item))
			{
				if (IS_SET(p->dwFlags, ITEM_FLAG_MAKECOUNT))
				{
					if (wCount < p->alValues[1])
						wCount = p->alValues[1];
				}

				WORD wCount2 = MIN(gMaxItemCount - item->GetCount(), wCount);
				wCount -= wCount2;

				item->SetCount(item->GetCount() + wCount2);

				if (wCount == 0)
				{
					if (bMsg)
#if defined(__CHATTING_WINDOW_RENEWAL__)
						ChatPacket(CHAT_TYPE_ITEM_INFO, LC_TEXT("%s received"), item->GetLocaleName());
#else
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("%s received"), item->GetLocaleName());
#endif

					return item;
				}
			}
		}

		for (int i = STONE_INVENTORY_SLOT_START; i < STONE_INVENTORY_SLOT_END; ++i)
		{
			LPITEM item = GetStoneInventoryItem(i);

			if (!item)
				continue;

			if (item->GetVnum() == dwItemVnum && FN_check_item_socket(item))
			{
				if (IS_SET(p->dwFlags, ITEM_FLAG_MAKECOUNT))
				{
					if (wCount < p->alValues[1])
						wCount = p->alValues[1];
				}

				WORD wCount2 = MIN(gMaxItemCount - item->GetCount(), wCount);
				wCount -= wCount2;

				item->SetCount(item->GetCount() + wCount2);

				if (wCount == 0)
				{
					if (bMsg)
#if defined(__CHATTING_WINDOW_RENEWAL__)
						ChatPacket(CHAT_TYPE_ITEM_INFO, LC_TEXT("%s received"), item->GetLocaleName());
#else
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("%s received"), item->GetLocaleName());
#endif

					return item;
				}
			}
		}

		for (int i = GIFT_BOX_INVENTORY_SLOT_START; i < GIFT_BOX_INVENTORY_SLOT_END; ++i)
		{
			LPITEM item = GetGiftBoxInventoryItem(i);

			if (!item)
				continue;

			if (item->GetVnum() == dwItemVnum && FN_check_item_socket(item))
			{
				if (IS_SET(p->dwFlags, ITEM_FLAG_MAKECOUNT))
				{
					if (wCount < p->alValues[1])
						wCount = p->alValues[1];
				}

				WORD wCount2 = MIN(gMaxItemCount - item->GetCount(), wCount);
				wCount -= wCount2;

				item->SetCount(item->GetCount() + wCount2);

				if (wCount == 0)
				{
					if (bMsg)
#if defined(__CHATTING_WINDOW_RENEWAL__)
						ChatPacket(CHAT_TYPE_ITEM_INFO, LC_TEXT("%s received"), item->GetLocaleName());
#else
						ChatPacket(CHAT_TYPE_INFO, LC_TEXT("%s received"), item->GetLocaleName());
#endif

					return item;
				}
			}
		}
#endif
	}

	LPITEM item = ITEM_MANAGER::instance().CreateItem(dwItemVnum, wCount, 0, true);

	if (!item)
	{
		sys_err("cannot create item by vnum %u (name: %s)", dwItemVnum, GetName());
		return NULL;
	}

	if (item->GetType() == ITEM_BLEND)
	{
		for (int i = 0; i < INVENTORY_MAX_NUM; i++)
		{
			LPITEM inv_item = GetInventoryItem(i);

			if (inv_item == NULL) continue;

			// Little Fix About AutoGiveItem
			if (inv_item->GetType() == ITEM_BLEND && inv_item->GetVnum() == item->GetVnum())
			{
				const DWORD dwTotalCount = inv_item->GetCount() + item->GetCount();
				if (dwTotalCount <= gMaxItemCount && FN_compare_item_socket(inv_item, item))
				{
					inv_item->SetCount(dwTotalCount);
					M2_DESTROY_ITEM(item);
					return inv_item;
				}
			}
		}
	}

	int iEmptyCell;
	if (item->IsDragonSoul())
		iEmptyCell = GetEmptyDragonSoulInventory(item);
#if defined(__SPECIAL_INVENTORY_SYSTEM__)
	else if (item->IsSkillBook())
		iEmptyCell = GetEmptySkillBookInventory(item->GetSize());
	else if (item->IsUpgradeItem())
		iEmptyCell = GetEmptyUpgradeItemsInventory(item->GetSize());
	else if (item->IsStone())
		iEmptyCell = GetEmptyStoneInventory(item->GetSize());
	else if (item->IsGiftBox())
		iEmptyCell = GetEmptyGiftBoxInventory(item->GetSize());
#endif
	else
		iEmptyCell = GetEmptyInventory(item->GetSize());

	if (iEmptyCell != -1)
	{
		if (item->IsDragonSoul())
			item->AddToCharacter(this, TItemPos(DRAGON_SOUL_INVENTORY, iEmptyCell));
#if defined(__SPECIAL_INVENTORY_SYSTEM__)
		else if (item->IsSkillBook())
	#if defined(__WJ_PICKUP_ITEM_EFFECT__)
			item->AddToCharacter(this, TItemPos(INVENTORY, iEmptyCell), isHighLight);
	#else
			item->AddToCharacter(this, TItemPos(INVENTORY, iEmptyCell));
	#endif
		else if (item->IsUpgradeItem())
	#if defined(__WJ_PICKUP_ITEM_EFFECT__)
			item->AddToCharacter(this, TItemPos(INVENTORY, iEmptyCell), isHighLight);
	#else
			item->AddToCharacter(this, TItemPos(INVENTORY, iEmptyCell));
	#endif
		else if (item->IsStone())
	#if defined(__WJ_PICKUP_ITEM_EFFECT__)
			item->AddToCharacter(this, TItemPos(INVENTORY, iEmptyCell), isHighLight);
	#else
			item->AddToCharacter(this, TItemPos(INVENTORY, iEmptyCell));
	#endif
		else if (item->IsGiftBox())
	#if defined(__WJ_PICKUP_ITEM_EFFECT__)
			item->AddToCharacter(this, TItemPos(INVENTORY, iEmptyCell), isHighLight);
	#else
			item->AddToCharacter(this, TItemPos(INVENTORY, iEmptyCell));
	#endif
#endif
		else
#if defined(__WJ_PICKUP_ITEM_EFFECT__)
			item->AddToCharacter(this, TItemPos(INVENTORY, iEmptyCell), isHighLight);
#else
			item->AddToCharacter(this, TItemPos(INVENTORY, iEmptyCell));
#endif

		if (bMsg)
#if defined(__CHATTING_WINDOW_SETTINGS__)
			ChatPacket(CHAT_TYPE_ITEM_INFO, LC_TEXT("%s received"), item->GetLocaleName());
#else
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("%s received"), item->GetLocaleName());
#endif

		LogManager::instance().ItemLog(this, item, "SYSTEM", item->GetName());

		if (item->GetType() == ITEM_USE && item->GetSubType() == USE_POTION)
		{
			TQuickslot* pSlot;

			if (GetQuickslot(0, &pSlot) && pSlot->type == QUICKSLOT_TYPE_NONE)
			{
				TQuickslot slot;
				slot.type = QUICKSLOT_TYPE_ITEM;
				slot.pos = iEmptyCell;
				SetQuickslot(0, slot);
			}
		}
	}
	else
	{
		item->AddToGround(GetMapIndex(), GetXYZ());
		item->StartDestroyEvent();
		if (IS_SET(item->GetAntiFlag(), ITEM_ANTIFLAG_DROP))
			item->SetOwnership(this, 300);
		else
			item->SetOwnership(this, 60);
		LogManager::instance().ItemLog(this, item, "SYSTEM_DROP", item->GetName());
	}

	sys_log(0, "7: %d %d", dwItemVnum, wCount);
	return item;
}

bool CHARACTER::GiveItem(LPCHARACTER victim, TItemPos Cell)
{
	if (!CanHandleItem())
		return false;

	LPITEM item = GetItem(Cell);

	if (item && !item->IsExchanging())
	{
		if (victim->CanReceiveItem(this, item))
		{
			victim->ReceiveItem(this, item);
			return true;
		}
	}

	return false;
}

bool CHARACTER::CanReceiveItem(LPCHARACTER from, LPITEM item) const
{
	if (IsPC())
		return false;

	// TOO_LONG_DISTANCE_EXCHANGE_BUG_FIX
	if (DISTANCE_APPROX(GetX() - from->GetX(), GetY() - from->GetY()) > 2000)
		return false;
	// END_OF_TOO_LONG_DISTANCE_EXCHANGE_BUG_FIX

#if defined(__SOUL_BIND_SYSTEM__)
	if (item->IsSealed())
	{
		from->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot improve a soulbound item."));
		return false;
	}
#endif

	switch (GetRaceNum())
	{
	case fishing::CAMPFIRE_MOB:
		if (item->GetType() == ITEM_FISH && (item->GetSubType() == FISH_ALIVE || item->GetSubType() == FISH_DEAD))
			return true;
		break;

	case fishing::FISHER_MOB:
		if (item->GetType() == ITEM_ROD)
			return true;
		break;

	// BUILDING_NPC
	case BLACKSMITH_WEAPON_MOB:
	case DEVILTOWER_BLACKSMITH_WEAPON_MOB:
	{
		if (item->GetType() == ITEM_WEAPON && item->GetRefinedVnum())
			return true;
		else
			return false;
	}
	break;

	case BLACKSMITH_ARMOR_MOB:
	case DEVILTOWER_BLACKSMITH_ARMOR_MOB:
	{
		if (item->GetType() == ITEM_ARMOR &&
			(item->GetSubType() == ARMOR_BODY || item->GetSubType() == ARMOR_SHIELD || item->GetSubType() == ARMOR_HEAD) &&
			item->GetRefinedVnum())
			return true;
		else
			return false;
	}
	break;

	case BLACKSMITH_ACCESSORY_MOB:
	case DEVILTOWER_BLACKSMITH_ACCESSORY_MOB:
	{
		if (item->GetType() == ITEM_ARMOR &&
			!(item->GetSubType() == ARMOR_BODY || item->GetSubType() == ARMOR_SHIELD || item->GetSubType() == ARMOR_HEAD) &&
			item->GetRefinedVnum())
			return true;
		else
			return false;
	}
	break;
	// END_OF_BUILDING_NPC

	case BLACKSMITH_MOB:
	{
		if (item->GetRefinedVnum() && item->GetRefineSet() < 500)
			return true;
		else
			return false;
	}
	break;
	
	case BLACKSMITH2_MOB:
	{
		if (item->GetRefineSet() >= 500)
			return true;
		else
			return false;
	}
	break;
	
	case ALCHEMIST_MOB:
	{
		if (item->GetRefinedVnum())
			return true;
	}
	break;

	case 20101:
	case 20102:
	case 20103:
		if (item->GetVnum() == ITEM_REVIVE_HORSE_1)
		{
			if (!IsDead())
			{
				from->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Monkey Herbs cannot be fed to living horses. It is used to revive dead horses."));
				return false;
			}
			return true;
		}
		else if (item->GetVnum() == ITEM_HORSE_FOOD_1)
		{
			if (IsDead())
			{
				from->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot feed a dead Horse."));
				return false;
			}
			
			// Prevent Feeding The Horse When It Is Already Full
			unsigned char horselevel = from->GetHorseLevel();
			if (from->GetHorseHealth() >= c_aHorseStat[horselevel].iMaxHealth)
			{
				from->ChatPacket (CHAT_TYPE_INFO, LC_TEXT("Your horse's health has reached the maximum, you cannot feed it any more.."));
				return false;
			}
			return true;
		}
		else if (item->GetVnum() == ITEM_HORSE_FOOD_2 || item->GetVnum() == ITEM_HORSE_FOOD_3)
		{
			return false;
		}
		break;
	case 20104:
	case 20105:
	case 20106:
		if (item->GetVnum() == ITEM_REVIVE_HORSE_2)
		{
			if (!IsDead())
			{
				from->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Monkey Herbs cannot be fed to living horses. It is used to revive dead horses."));
				return false;
			}
			return true;
		}
		else if (item->GetVnum() == ITEM_HORSE_FOOD_2)
		{
			if (IsDead())
			{
				from->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot feed a dead Horse."));
				return false;
			}
			
			// Prevent Feeding The Horse When It Is Already Full
			unsigned char horselevel = from->GetHorseLevel();
			if (from->GetHorseHealth() >= c_aHorseStat[horselevel].iMaxHealth)
			{
				from->ChatPacket (CHAT_TYPE_INFO, LC_TEXT("Your horse's health has reached the maximum, you cannot feed it any more.."));
				return false;
			}
			return true;
		}
		else if (item->GetVnum() == ITEM_HORSE_FOOD_1 || item->GetVnum() == ITEM_HORSE_FOOD_3)
		{
			return false;
		}
		break;
	case 20107:
	case 20108:
	case 20109:
		if (item->GetVnum() == ITEM_REVIVE_HORSE_3)
		{
			if (!IsDead())
			{
				from->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Monkey Herbs cannot be fed to living horses. It is used to revive dead horses."));
				return false;
			}
			return true;
		}
		else if (item->GetVnum() == ITEM_HORSE_FOOD_3)
		{
			if (IsDead())
			{
				from->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot feed a dead Horse."));
				return false;
			}
			
			// Prevent Feeding The Horse When It Is Already Full
			unsigned char horselevel = from->GetHorseLevel();
			if (from->GetHorseHealth() >= c_aHorseStat[horselevel].iMaxHealth)
			{
				from->ChatPacket (CHAT_TYPE_INFO, LC_TEXT("Your horse's health has reached the maximum, you cannot feed it any more.."));
				return false;
			}
			return true;
		}
		else if (item->GetVnum() == ITEM_HORSE_FOOD_1 || item->GetVnum() == ITEM_HORSE_FOOD_2)
		{
			return false;
		}
		break;
#if defined(__RIDING_EXTENDED__)
	case 20149:
	case 20150:
	case 20151:
		if (item->GetVnum() == ITEM_REVIVE_HORSE_4)
		{
			if (!IsDead())
			{
				from->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Monkey Herbs cannot be fed to living horses. It is used to revive dead horses."));
				return false;
			}
			return true;
		}
		else if (item->GetVnum() == ITEM_HORSE_FOOD_4)
		{
			if (IsDead())
			{
				from->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot feed a dead Horse."));
				return false;
			}

			// Prevent Feeding The Horse When It Is Already Full
			unsigned char horselevel = from->GetHorseLevel();
			if (from->GetHorseHealth() >= c_aHorseStat[horselevel].iMaxHealth)
			{
				from->ChatPacket (CHAT_TYPE_INFO, LC_TEXT("Your horse's health has reached the maximum, you cannot feed it any more.."));
				return false;
			}
			return true;
		}
		break;
#endif
	}

	//if (IS_SET(item->GetFlag(), ITEM_FLAG_QUEST_GIVE))
	{
		return true;
	}

	return false;
}

void CHARACTER::ReceiveItem(LPCHARACTER from, LPITEM item)
{
	if (IsPC())
		return;

	switch (GetRaceNum())
	{
	case fishing::CAMPFIRE_MOB:
		if (item->GetType() == ITEM_FISH && (item->GetSubType() == FISH_ALIVE || item->GetSubType() == FISH_DEAD))
			fishing::Grill(from, item);
		else
		{
			// TAKE_ITEM_BUG_FIX
			from->SetQuestNPCID(GetVID());
			// END_OF_TAKE_ITEM_BUG_FIX
			quest::CQuestManager::instance().TakeItem(from->GetPlayerID(), GetRaceNum(), item);
		}
		break;

#if defined(__GUILD_DRAGONLAIR__)
	case MeleyLair::STATUE_VNUM:
	{
		if (MeleyLair::CMgr::instance().IsMeleyMap(from->GetMapIndex()))
			MeleyLair::CMgr::instance().OnKillStatue(item, from, this, from->GetGuild());
	}
	break;
#endif

	// DEVILTOWER_NPC
	case DEVILTOWER_BLACKSMITH_WEAPON_MOB:
	case DEVILTOWER_BLACKSMITH_ARMOR_MOB:
	case DEVILTOWER_BLACKSMITH_ACCESSORY_MOB:
		if (item->GetRefinedVnum() != 0 && item->GetRefineSet() != 0 && item->GetRefineSet() < 500)
		{
			from->SetRefineNPC(this);
			from->RefineInformation(item->GetCell(), REFINE_TYPE_MONEY_ONLY);
		}
		else
		{
			from->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This item cannot be improved."));
		}
		break;
		// END_OF_DEVILTOWER_NPC

	case BLACKSMITH_MOB:
	case BLACKSMITH2_MOB:
	case BLACKSMITH_WEAPON_MOB:
	case BLACKSMITH_ARMOR_MOB:
	case BLACKSMITH_ACCESSORY_MOB:
		if (item->GetRefinedVnum())
		{
			from->SetRefineNPC(this);
			from->RefineInformation(item->GetCell(), REFINE_TYPE_NORMAL);
		}
		else
		{
			from->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This item cannot be improved."));
		}
		break;

	case 20101:
	case 20102:
	case 20103:
	case 20104:
	case 20105:
	case 20106:
	case 20107:
	case 20108:
	case 20109:
		if (item->GetVnum() == ITEM_REVIVE_HORSE_1 ||
			item->GetVnum() == ITEM_REVIVE_HORSE_2 ||
			item->GetVnum() == ITEM_REVIVE_HORSE_3)
		{
			from->ReviveHorse();
			item->SetCount(item->GetCount() - 1);
			from->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You fed the Horse with Herbs."));
		}
		else if (item->GetVnum() == ITEM_HORSE_FOOD_1 ||
			item->GetVnum() == ITEM_HORSE_FOOD_2 ||
			item->GetVnum() == ITEM_HORSE_FOOD_3)
		{
			from->FeedHorse();
			from->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have fed the Horse."));
			item->SetCount(item->GetCount() - 1);
			EffectPacket(SE_HPUP_RED);
		}
		break;

#if defined(__RIDING_EXTENDED__)
	case 20149:
	case 20150:
	case 20151:
		if (item->GetVnum() == ITEM_REVIVE_HORSE_4)
		{
			from->ReviveHorse();
			item->SetCount(item->GetCount() - 1);
			from->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You fed the Horse with Herbs."));
		}
		else if (item->GetVnum() == ITEM_HORSE_FOOD_4)
		{
			from->FeedHorse();
			from->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have fed the Horse."));
			item->SetCount(item->GetCount() - 1);
			EffectPacket(SE_HPUP_RED);
		}
		break;
#endif

	default:
		sys_log(0, "TakeItem %s %d %s", from->GetName(), GetRaceNum(), item->GetName());
		from->SetQuestNPCID(GetVID());
		quest::CQuestManager::instance().TakeItem(from->GetPlayerID(), GetRaceNum(), item);
		break;
	}
}

bool CHARACTER::IsEquipUniqueItem(DWORD dwItemVnum) const
{
	{
		LPITEM u = GetWear(WEAR_UNIQUE1);

		if (u && u->GetVnum() == dwItemVnum)
			return true;
	}

	{
		LPITEM u = GetWear(WEAR_UNIQUE2);

		if (u && u->GetVnum() == dwItemVnum)
			return true;
	}

	if (dwItemVnum == UNIQUE_ITEM_RING_OF_LANGUAGE)
		return IsEquipUniqueItem(UNIQUE_ITEM_RING_OF_LANGUAGE_SAMPLE);

	return false;
}

// CHECK_UNIQUE_GROUP
bool CHARACTER::IsEquipUniqueGroup(DWORD dwGroupVnum) const
{
	{
		LPITEM u = GetWear(WEAR_UNIQUE1);

		if (u && u->GetSpecialGroup() == (int)dwGroupVnum)
			return true;
	}

	{
		LPITEM u = GetWear(WEAR_UNIQUE2);

		if (u && u->GetSpecialGroup() == (int)dwGroupVnum)
			return true;
	}

	return false;
}
// END_OF_CHECK_UNIQUE_GROUP

void CHARACTER::SetRefineMode(int iAdditionalCell)
{
	m_iRefineAdditionalCell = iAdditionalCell;
	SetUnderRefine(true);
}

void CHARACTER::ClearRefineMode()
{
	SetUnderRefine(false);
	SetRefineNPC(NULL);
}

//bool CHARACTER::GiveItemFromSpecialItemGroup(DWORD dwGroupNum, std::vector<DWORD>& dwItemVnums,
//	std::vector<DWORD>& dwItemCounts, std::vector <LPITEM>& item_gets, int& count)
bool CHARACTER::GiveItemFromSpecialItemGroup(DWORD dwGroupNum)
{
	const CSpecialItemGroup* pGroup = ITEM_MANAGER::instance().GetSpecialItemGroup(dwGroupNum);

	if (!pGroup)
	{
		sys_err("cannot find special item group %d", dwGroupNum);
		return false;
	}

	std::vector<int> idxes;
	int n = pGroup->GetMultiIndex(idxes);

	bool bSuccess = false;

	for (int i = 0; i < n; i++)
	{
		bSuccess = false;
		int idx = idxes[i];
		DWORD dwVnum = pGroup->GetVnum(idx);
		DWORD dwCount = pGroup->GetCount(idx);
		int iRarePct = pGroup->GetRarePct(idx);
		LPITEM item_get = NULL;
		switch (dwVnum)
		{
		case CSpecialItemGroup::GOLD:
		{
			PointChange(POINT_GOLD, dwCount);
#if defined(__CHATTING_WINDOW_SETTINGS__)
			ChatPacket(CHAT_TYPE_MONEY_INFO, LC_TEXT("You have received %d Yang."), dwCount);
#else
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have received %d Yang."), dwCount);
#endif
			LogManager::instance().CharLog(this, dwCount, "TREASURE_GOLD", "");
			bSuccess = true;
		}
		break;

		case CSpecialItemGroup::EXP:
		{
			PointChange(POINT_EXP, dwCount);
#if defined(__CHATTING_WINDOW_SETTINGS__)
			ChatPacket(CHAT_TYPE_EXP_INFO, LC_TEXT("You have received %d experience points."), dwCount);
#else
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have received %d experience points."), dwCount);
#endif
			LogManager::instance().CharLog(this, dwCount, "TREASURE_EXP", "");
			bSuccess = true;
		}
		break;

		case CSpecialItemGroup::MOB:
		{
			sys_log(0, "CSpecialItemGroup::MOB %d", dwCount);
			int x = GetX() + number(-500, 500);
			int y = GetY() + number(-500, 500);

			LPCHARACTER ch = CHARACTER_MANAGER::instance().SpawnMob(dwCount, GetMapIndex(), x, y, 0, true, -1);
			if (ch)
				ch->SetAggressive();
			else
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This doesn't seem to work here."));
				return false;
			}
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Look what came out of the box!"));
			bSuccess = true;
		}
		break;

		case CSpecialItemGroup::SLOW:
		{
			sys_log(0, "CSpecialItemGroup::SLOW %d", -(int)dwCount);
			AddAffect(AFFECT_SLOW, POINT_MOV_SPEED, -(int)dwCount, AFF_SLOW, 300, 0, true);
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("If you inhale the red smoke coming out of the box, your speed will increase!"));
			bSuccess = true;
		}
		break;

		case CSpecialItemGroup::DRAIN_HP:
		{
			int iDropHP = GetMaxHP() * dwCount / 100;
			sys_log(0, "CSpecialItemGroup::DRAIN_HP %d", -iDropHP);
			iDropHP = MIN(iDropHP, GetHP() - 1);
			sys_log(0, "CSpecialItemGroup::DRAIN_HP %d", -iDropHP);
			PointChange(POINT_HP, -iDropHP);
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("The box suddenly exploded! You have lost Hit Points (HP)."));
			bSuccess = true;
		}
		break;

		case CSpecialItemGroup::POISON:
		{
			AttackedByPoison(NULL);
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("If you inhale the green smoke that is coming out of the box, the poison will spread through your body!"));
			bSuccess = true;
		}
		break;

		case CSpecialItemGroup::BLEEDING:
		{
			AttackedByBleeding(NULL);
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("If you inhale the red smoke coming out of the box, your speed will increase!"));
			bSuccess = true;
		}
		break;

		case CSpecialItemGroup::MOB_GROUP:
		{
			int sx = GetX() - number(300, 500);
			int sy = GetY() - number(300, 500);
			int ex = GetX() + number(300, 500);
			int ey = GetY() + number(300, 500);
			LPCHARACTER ch = CHARACTER_MANAGER::instance().SpawnGroup(dwCount, GetMapIndex(), sx, sy, ex, ey, NULL, true);
			if (!ch)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This doesn't seem to work here."));
				return false;
			}
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Look what came out of the box!"));
			bSuccess = true;
		}
		break;

		default:
		{
#if defined(__WJ_PICKUP_ITEM_EFFECT__)
			item_get = AutoGiveItem(dwVnum, dwCount, iRarePct, true, true);
#else
			item_get = AutoGiveItem(dwVnum, dwCount, iRarePct);
#endif
			if (item_get)
				bSuccess = true;
		}
		break;
		}

		if (!bSuccess)
		{
			ChatPacket(CHAT_TYPE_TALKING, LC_TEXT("You have not received anything."));
			return false;
		}
	}
	return bSuccess;
}

// NEW_HAIR_STYLE_ADD
bool CHARACTER::ItemProcess_Hair(LPITEM item, int iDestCell)
{
	if (item->CheckItemUseLevel(GetLevel()) == false)
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Your level is too low to wear this Hairstyle."));
		return false;
	}

	DWORD hair = item->GetVnum();

	switch (GetJob())
	{
	case JOB_WARRIOR:
		hair -= 72000; // 73001 - 72000 = 1001
		break;

	case JOB_ASSASSIN:
		hair -= 71250;
		break;

	case JOB_SURA:
		hair -= 70500;
		break;

	case JOB_SHAMAN:
		hair -= 69750;
		break;

	case JOB_WOLFMAN:
		break;

	default:
		return false;
		break;
	}

	if (hair == GetPart(PART_HAIR))
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You already have this Hairstyle."));
		return true;
	}

	item->SetCount(item->GetCount() - 1);

	SetPart(PART_HAIR, hair);
	UpdatePacket();

	return true;
}
// END_NEW_HAIR_STYLE_ADD

bool CHARACTER::ItemProcess_Polymorph(LPITEM item)
{
	if (IsPolymorphed())
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have already transformed."));
		return false;
	}

	if ( IsRiding())
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot transform while you are riding."));
		return false;
	}

	DWORD dwVnum = item->GetSocket(0);

	if (dwVnum == 0)
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("That's the wrong trading item."));
		item->SetCount(item->GetCount() - 1);
		return false;
	}

	const CMob* pMob = CMobManager::instance().Get(dwVnum);

	if (pMob == NULL)
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("That's the wrong trading item."));
		item->SetCount(item->GetCount() - 1);
		return false;
	}

	switch (item->GetVnum())
	{
	case 70104:
	case 70105:
	case 70106:
	case 70107:
	case 71093:
	{
		sys_log(0, "USE_POLYMORPH_BALL PID(%d) vnum(%d)", GetPlayerID(), dwVnum);

		int iPolymorphLevelLimit = MAX(0, 20 - GetLevel() * 3 / 10);
		if (pMob->m_table.bLevel >= GetLevel() + iPolymorphLevelLimit)
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot transform into a monster who has a higher level than you."));
			return false;
		}

		int iDuration = GetSkillLevel(POLYMORPH_SKILL_ID) == 0 ? 5 : (5 + (5 + GetSkillLevel(POLYMORPH_SKILL_ID) / 40 * 25));
		iDuration *= 60;

		DWORD dwBonus = 0;

		if ( LC_IsYMIR() ||  LC_IsKorea())
		{
			dwBonus = GetSkillLevel(POLYMORPH_SKILL_ID) + 60;
		}
		else
		{
			dwBonus = (2 + GetSkillLevel(POLYMORPH_SKILL_ID) / 40) * 100;
		}

		AddAffect(AFFECT_POLYMORPH, POINT_POLYMORPH, dwVnum, AFF_POLYMORPH, iDuration, 0, true);
		AddAffect(AFFECT_POLYMORPH, POINT_ATT_BONUS, dwBonus, AFF_POLYMORPH, iDuration, 0, false);

		item->SetCount(item->GetCount() - 1);
	}
	break;

	case 50322:
	{
		sys_log(0, "USE_POLYMORPH_BOOK: %s(%u) vnum(%u)", GetName(), GetPlayerID(), dwVnum);

		if (CPolymorphUtils::instance().PolymorphCharacter(this, item, pMob))
		{
			CPolymorphUtils::instance().UpdateBookPracticeGrade(this, item);
		}
		else
		{
		}
	}
	break;

	default:
		sys_err("POLYMORPH invalid item passed PID(%d) vnum(%d)", GetPlayerID(), item->GetOriginalVnum());
		return false;
	}

	return true;
}

bool CHARACTER::CanDoCube() const
{
	if (m_bIsObserver) return false;
	if (GetShop()) return false;
	if (GetMyShop()) return false;
	if (IsUnderRefine()) return false;
	if (IsWarping()) return false;
#if defined(__AURA_COSTUME_SYSTEM__)
	if (IsAuraRefineWindowOpen()) return false;
#endif
#if defined(__PREMIUM_PRIVATE_SHOP__)
	if (IsEditingPrivateShop() || IsShopSearch() || GetMyPrivateShop()) return false;
#endif

	return true;
}

bool CHARACTER::UnEquipSpecialRideUniqueItem()
{
	LPITEM Unique1 = GetWear(WEAR_UNIQUE1);
	LPITEM Unique2 = GetWear(WEAR_UNIQUE2);
#if defined(__MOUNT_COSTUME_SYSTEM__)
	LPITEM MountCostume = GetWear(WEAR_COSTUME_MOUNT);
#endif

	if (NULL != Unique1)
	{
		if (UNIQUE_GROUP_SPECIAL_RIDE == Unique1->GetSpecialGroup())
		{
			return UnequipItem(Unique1);
		}
	}

	if (NULL != Unique2)
	{
		if (UNIQUE_GROUP_SPECIAL_RIDE == Unique2->GetSpecialGroup())
		{
			return UnequipItem(Unique2);
		}
	}

#if defined(__MOUNT_COSTUME_SYSTEM__)
	if (MountCostume)
		return UnequipItem(MountCostume);
#endif

	return true;
}

void CHARACTER::AutoRecoveryItemProcess(const EAffectTypes type)
{
	if ( IsDead() ||  IsStun())
		return;

	if (!IsPC())
		return;

	if (AFFECT_AUTO_HP_RECOVERY != type && AFFECT_AUTO_SP_RECOVERY != type)
		return;

	if (NULL != FindAffect(AFFECT_STUN))
		return;

	{
		const DWORD stunSkills[] = { SKILL_TANHWAN, SKILL_GEOMPUNG, SKILL_BYEURAK, SKILL_GIGUNG };

		for (size_t i = 0; i < sizeof(stunSkills) / sizeof(DWORD); ++i)
		{
			const CAffect* p = FindAffect(stunSkills[i]);

			if (NULL != p && AFF_STUN == p->dwFlag)
				return;
		}
	}

	const CAffect* pAffect = FindAffect(type);
	const size_t idx_of_amount_of_used = 1;
	const size_t idx_of_amount_of_full = 2;

	if (NULL != pAffect)
	{
		LPITEM pItem = FindItemByID(pAffect->dwFlag);

		if (NULL != pItem &&  pItem->GetSocket(0))
		{
			if (!CArenaManager::instance().IsArenaMap(GetMapIndex()))
			{
				const long amount_of_used = pItem->GetSocket(idx_of_amount_of_used);
				const long amount_of_full = pItem->GetSocket(idx_of_amount_of_full);

				const int32_t avail = amount_of_full - amount_of_used;

				int32_t amount = 0;

				if (AFFECT_AUTO_HP_RECOVERY == type)
				{
					amount = GetMaxHP() - (GetHP() + GetPoint(POINT_HP_RECOVERY));
				}
				else if (AFFECT_AUTO_SP_RECOVERY == type)
				{
					amount = GetMaxSP() - (GetSP() + GetPoint(POINT_SP_RECOVERY));
				}

				if (amount > 0)
				{
					if (avail > amount)
					{
						const int pct_of_used = amount_of_used * 100 / amount_of_full;
						const int pct_of_will_used = (amount_of_used + amount) * 100 / amount_of_full;

						bool bLog = false;

						if ((pct_of_will_used / 10) - (pct_of_used / 10) >= 1)
							bLog = true;
						pItem->SetSocket(idx_of_amount_of_used, amount_of_used + amount, bLog);
					}
					else
					{
						amount = avail;

						ITEM_MANAGER::instance().RemoveItem(pItem);
					}

					if (AFFECT_AUTO_HP_RECOVERY == type)
					{
						PointChange(POINT_HP_RECOVERY, amount);
						EffectPacket(SE_AUTO_HPUP);
					}
					else if (AFFECT_AUTO_SP_RECOVERY == type)
					{
						PointChange(POINT_SP_RECOVERY, amount);
						EffectPacket(SE_AUTO_SPUP);
					}
				}
			}
			else
			{
				pItem->Lock(false);
				pItem->SetSocket(0, false);
				RemoveAffect(const_cast<CAffect*>(pAffect));
			}
		}
		else
		{
			RemoveAffect(const_cast<CAffect*>(pAffect));
		}
	}
}

bool CHARACTER::IsValidItemPosition(TItemPos Pos) const
{
	BYTE window_type = Pos.window_type;
	WORD cell = Pos.cell;

	switch (window_type)
	{
	case RESERVED_WINDOW:
		return false;

	case INVENTORY:
	case EQUIPMENT:
		return cell < (INVENTORY_AND_EQUIP_SLOT_MAX);

	case DRAGON_SOUL_INVENTORY:
		return cell < (DRAGON_SOUL_INVENTORY_MAX_NUM);

	case SAFEBOX:
		if (NULL != m_pkSafebox)
			return m_pkSafebox->IsValidPosition(cell);
		else
			return false;

	case MALL:
		if (NULL != m_pkMall)
			return m_pkMall->IsValidPosition(cell);
		else
			return false;

#if defined(__ATTR_6TH_7TH__)
	case NPC_STORAGE:
		return cell < NPC_STORAGE_SLOT_MAX;
#endif

#ifdef ENABLE_SWITCHBOT
	case SWITCHBOT:
		return cell < SWITCHBOT_SLOT_COUNT;
#endif

	default:
		return false;
	}
}

bool CHARACTER::CanEquipNow(const LPITEM item, const TItemPos& srcCell, const TItemPos& destCell) /*const*/
{
	const TItemTable* itemTable = item->GetProto();
	//BYTE itemType = item->GetType();
	//BYTE itemSubType = item->GetSubType();

#if defined(__PET_SYSTEM__)
	if (item->IsPet() && IS_BLOCKED_PET_SUMMON_MAP(GetMapIndex()))
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot summon your pet right now."));
		return false;
	}
#endif

#if defined(__MOUNT_COSTUME_SYSTEM__)
	if (!IS_MOUNTABLE_ZONE(GetMapIndex()))
	{
		if (item->IsCostumeMount())
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot summon your mount right now."));
			return false;
		}
	}
#endif

	switch (GetJob())
	{
	case JOB_WARRIOR:
		if (item->GetAntiFlag() & ITEM_ANTIFLAG_WARRIOR)
			return false;
		break;

	case JOB_ASSASSIN:
		if (item->GetAntiFlag() & ITEM_ANTIFLAG_ASSASSIN)
			return false;
		break;

	case JOB_SHAMAN:
		if (item->GetAntiFlag() & ITEM_ANTIFLAG_SHAMAN)
			return false;
		break;

	case JOB_SURA:
		if (item->GetAntiFlag() & ITEM_ANTIFLAG_SURA)
			return false;
		break;

	case JOB_WOLFMAN:
		if (item->GetAntiFlag() & ITEM_ANTIFLAG_WOLFMAN)
			return false;
		break;

	}

	for (int i = 0; i < ITEM_LIMIT_MAX_NUM; ++i)
	{
		long limit = itemTable->aLimits[i].lValue;
		switch (itemTable->aLimits[i].bType)
		{
		case LIMIT_LEVEL:
			if (GetLevel() < limit)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Your level is too low to equip this item."));
				return false;
			}
			break;

		case LIMIT_STR:
			if (GetPoint(POINT_ST) < limit)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You are not strong enough to equip yourself with this item."));
				return false;
			}
			break;

		case LIMIT_INT:
			if (GetPoint(POINT_IQ) < limit)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Your intelligence is too low to equip yourself with this item."));
				return false;
			}
			break;

		case LIMIT_DEX:
			if (GetPoint(POINT_DX) < limit)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Your dexterity is too low to equip yourself with this item."));
				return false;
			}
			break;

		case LIMIT_CON:
			if (GetPoint(POINT_HT) < limit)
			{
				ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Your vitality is too low to equip yourself with this item."));
				return false;
			}
			break;
		}
	}

	if (item->GetWearFlag() & WEARABLE_UNIQUE)
	{
		if ((GetWear(WEAR_UNIQUE1) && GetWear(WEAR_UNIQUE1)->IsSameSpecialGroup(item)) ||
			(GetWear(WEAR_UNIQUE2) && GetWear(WEAR_UNIQUE2)->IsSameSpecialGroup(item)))
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot equip this item twice."));
			return false;
		}

		if (marriage::CManager::instance().IsMarriageUniqueItem(item->GetVnum()) &&
			!marriage::CManager::instance().IsMarried(GetPlayerID()))
		{
			ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use this item because you are not married."));
			return false;
		}
	}

	return true;
}

bool CHARACTER::CanUnequipNow(const LPITEM item, const TItemPos& srcCell, const TItemPos& destCell) /*const*/
//bool CHARACTER::CanUnequipNow(const LPITEM item, const TItemPos& swapCell) /*const*/
{
	if (IS_SET(item->GetFlag(), ITEM_FLAG_IRREMOVABLE))
		return false;

#if defined(__AURA_COSTUME_SYSTEM__)
	if (IsAuraRefineWindowOpen())
		return false;
#endif

	// Remove SKILL_GWIGEOM & SKILL_GEOMKYUNG if not using weapon
	{
		if (item->GetType() == ITEM_WEAPON)
		{
			if (IsAffectFlag(AFF_GWIGUM))
				RemoveAffect(SKILL_GWIGEOM);

			if (IsAffectFlag(AFF_GEOMGYEONG))
				RemoveAffect(SKILL_GEOMKYUNG);
		}
	}

	// unequip
	{
		int pos = -1;

		if (item->IsDragonSoul())
			pos = GetEmptyDragonSoulInventory(item);
#if defined(__SPECIAL_INVENTORY_SYSTEM__)
		else if (item->IsSkillBook())
			pos = GetEmptySkillBookInventory(item->GetSize());
		else if (item->IsUpgradeItem())
			pos = GetEmptyUpgradeItemsInventory(item->GetSize());
		else if (item->IsStone())
			pos = GetEmptyStoneInventory(item->GetSize());
		else if (item->IsGiftBox())
			pos = GetEmptyGiftBoxInventory(item->GetSize());
#endif
		else
			pos = GetEmptyInventory(item->GetSize());

		VERIFY_MSG(-1 == pos, "VERIFY_MSG CanUnequipNow");
	}

	return true;
}

#if defined(__REFINE_ELEMENT_SYSTEM__)
BYTE CHARACTER::GetRefineElementType()
{
	LPITEM pkWeapon = GetWear(WEAR_WEAPON);
	if (!pkWeapon)
		return 0;
	
	if (pkWeapon->GetRefineElementPlus() < 3)
		return 0;

	return pkWeapon->GetRefineElementType();
}

void CHARACTER::ClearRefineElement()
{
	m_sRefineElementSrcCell = -1;
	m_sRefineElementDstCell = -1;
	m_cRefineElementType = -1;
	m_bUnderRefine = false;
}

bool CHARACTER::DoRefineElement(BYTE bArg)
{
	if (!CanHandleItem(true))
	{
		ClearRefineElement();
		return false;
	}
	
	// Save the values local and clear them 
	// in case someone click multiple times
	// or a return false ocurs and the values need to be cleaned
	short sRefineElementSrcCell = m_sRefineElementSrcCell;
	short sRefineElementDstCell = m_sRefineElementDstCell;
	char  cRefineElementType = m_cRefineElementType;
	ClearRefineElement();
	
	if (sRefineElementSrcCell < 0 || sRefineElementDstCell < 0 || cRefineElementType < 0)
		return false;

	LPITEM srcItem = GetInventoryItem(sRefineElementSrcCell);
	LPITEM dstItem = GetInventoryItem(sRefineElementDstCell);

	if (!srcItem || !dstItem)
		return false;
	
	if (dstItem->IsExchanging() || dstItem->IsEquipped())
		return false;
	
	if (srcItem->GetType() != ITEM_USE)
		return false;
	
	if (dstItem->GetType() != ITEM_WEAPON)
		return false;
	
	if (dstItem->GetRefineLevel() < ELEMENT_MIN_REFINE_LEVEL)
		return false;
	
	if (srcItem->GetSubType() == USE_ELEMENT_UPGRADE)
	{
		if (cRefineElementType != REFINE_ELEMENT_TYPE_UPGRADE)
			return false;
		
		if (srcItem->GetValue(0) <= REFINE_ELEMENT_CATEGORY_NONE || srcItem->GetValue(0) >= REFINE_ELEMENT_CATEGORY_MAX)
			return false;
		
		if (dstItem->GetRefineElementPlus() == REFINE_ELEMENT_MAX)
			return false;
		
		if (dstItem->GetRefineElementType() > 0 && dstItem->GetRefineElementType() != srcItem->GetValue(0))
			return false;
	}
	else if (srcItem->GetSubType() == USE_ELEMENT_DOWNGRADE)
	{
		if (cRefineElementType != REFINE_ELEMENT_TYPE_DOWNGRADE)
			return false;
	}
	else if (srcItem->GetSubType() == USE_ELEMENT_CHANGE)
	{
		if (cRefineElementType != REFINE_ELEMENT_TYPE_CHANGE)
			return false;
		
		if (bArg <= REFINE_ELEMENT_CATEGORY_NONE || bArg >= REFINE_ELEMENT_CATEGORY_MAX)
			return false;
	}
	else // It's not a good subtype
		return false;

	long long llRefineCost = 10000000; // Default value in case some shit happen
	int iSuccessProb = 0;
	switch(cRefineElementType)
	{
		case REFINE_ELEMENT_TYPE_UPGRADE:
			llRefineCost = REFINE_ELEMENT_UPGRADE_YANG;
			iSuccessProb = REFINE_ELEMENT_UPGRADE_PROBABILITY;
			break;
			
		case REFINE_ELEMENT_TYPE_DOWNGRADE:
			llRefineCost = REFINE_ELEMENT_DOWNGRADE_YANG;
			iSuccessProb = REFINE_ELEMENT_DOWNGRADE_PROBABILITY;
			break;
			
		case REFINE_ELEMENT_TYPE_CHANGE:
			llRefineCost = REFINE_ELEMENT_CHANGE_YANG;
			iSuccessProb = REFINE_ELEMENT_DOWNGRADE_PROBABILITY;
			break;
			
		default:
			llRefineCost = 10000000;
			break;
	}

	if (GetGold() < llRefineCost)
		return false;
	
	// Save and delete after
	BYTE bElementType = srcItem->GetValue(0);
	srcItem->SetCount(srcItem->GetCount() - 1);
	PointChange(POINT_GOLD, -llRefineCost);
	
	int iRandomProb = number(1, 100);
	if (iRandomProb <= iSuccessProb)
	{
		// Succes
		// For upgrade / change
		BYTE bRefineElementType = dstItem->GetRefineElementType();
		BYTE bRefineElementPlus = dstItem->GetRefineElementPlus();
		BYTE bRefineElementBonusValue = dstItem->GetRefineElementBonusValue();
		BYTE bRefineElementAttackValue = dstItem->GetRefineElementAttackValue();
		
		// For downgrade
		BYTE bRefineElementLastIncBonus = dstItem->GetRefineElementLastIncBonus();
		BYTE bRefineElementLastIncAttack = dstItem->GetRefineElementLastIncAttack();
		
		if (cRefineElementType == REFINE_ELEMENT_TYPE_UPGRADE)
		{
			bRefineElementType = bElementType;
			bRefineElementPlus++;
			
			BYTE bIncreaseValue = number(REFINE_ELEMENT_RANDOM_VALUE_MIN, REFINE_ELEMENT_RANDOM_VALUE_MAX);
			bRefineElementBonusValue += bIncreaseValue;
			bRefineElementLastIncBonus = bIncreaseValue;
			
			BYTE bIncreaseAttackValue = number(REFINE_ELEMENT_RANDOM_BONUS_VALUE_MIN, REFINE_ELEMENT_RANDOM_BONUS_VALUE_MAX);
			bRefineElementAttackValue += bIncreaseAttackValue;
			bRefineElementLastIncAttack = bIncreaseAttackValue;
			
			char szRefineElement[10 + 1];
			snprintf(szRefineElement, sizeof(szRefineElement), "%d%d%02d%02d%d%02d", 
				bRefineElementType, bRefineElementPlus, 
				bRefineElementBonusValue, bRefineElementAttackValue, 
				bRefineElementLastIncBonus, bRefineElementLastIncAttack
			);
			
			DWORD dwRefineElement = atoi(szRefineElement);
			dstItem->SetRefineElement(dwRefineElement);
			
			SendRefineElementPacket(sRefineElementSrcCell, sRefineElementDstCell, REFINE_ELEMENT_TYPE_UPGRADE_SUCCES);
		}
		else if (cRefineElementType == REFINE_ELEMENT_TYPE_DOWNGRADE)
		{
			if (bRefineElementPlus == 1)
			{
				dstItem->SetRefineElement(0);
				SendRefineElementPacket(sRefineElementSrcCell, sRefineElementDstCell, REFINE_ELEMENT_TYPE_DOWNGRADE_SUCCES);
			}
			else
			{
				bRefineElementPlus--;
				bRefineElementBonusValue -= bRefineElementLastIncBonus;
				bRefineElementAttackValue -= bRefineElementLastIncAttack;
				bRefineElementLastIncBonus = MINMAX(0, bRefineElementLastIncBonus, bRefineElementBonusValue - 1);
				bRefineElementLastIncAttack = MINMAX(0, bRefineElementLastIncAttack, bRefineElementAttackValue - 1);
				
				char szRefineElement[10 + 1];
				snprintf(szRefineElement, sizeof(szRefineElement), "%d%d%02d%02d%d%02d", 
					bRefineElementType, bRefineElementPlus, 
					bRefineElementBonusValue, bRefineElementAttackValue, 
					bRefineElementLastIncBonus, bRefineElementLastIncAttack
				);
				
				DWORD dwRefineElement = atoi(szRefineElement);
				dstItem->SetRefineElement(dwRefineElement);
				
				SendRefineElementPacket(sRefineElementSrcCell, sRefineElementDstCell, REFINE_ELEMENT_TYPE_DOWNGRADE_SUCCES);
			}
		}
		else if (cRefineElementType == REFINE_ELEMENT_TYPE_CHANGE)
		{
			bRefineElementType = bArg;
				
			char szRefineElement[10 + 1];
			snprintf(szRefineElement, sizeof(szRefineElement), "%d%d%02d%02d%d%02d", 
				bRefineElementType, bRefineElementPlus, 
				bRefineElementBonusValue, bRefineElementAttackValue, 
				bRefineElementLastIncBonus, bRefineElementLastIncAttack
			);
			
			DWORD dwRefineElement = atoi(szRefineElement);
			dstItem->SetRefineElement(dwRefineElement);
			
			SendRefineElementPacket(sRefineElementSrcCell, sRefineElementDstCell, REFINE_ELEMENT_TYPE_CHANGE_SUCCES);
		}
	}
	else
	{
		// Fail
		// No change actually, 
		// but send a notification in client
		SendRefineElementPacket(sRefineElementSrcCell, sRefineElementDstCell, REFINE_ELEMENT_TYPE_UPGRADE_FAIL);
	}

	return true;
}

void CHARACTER::SendRefineElementPacket(WORD wSrcCell, WORD wDstCell, BYTE bType)
{
	if (!GetDesc())
		return;
	
	if (!GetDesc()->IsPhase(PHASE_GAME) && !GetDesc()->IsPhase(PHASE_DEAD))
		return;
	
	TPacketGCRefineElement pack;
	pack.bHeader = HEADER_GC_REFINE_ELEMENT;
	pack.wSrcCell = wSrcCell;
	pack.wDstCell = wDstCell;
	pack.bType = bType;
	GetDesc()->Packet(&pack, sizeof(TPacketGCRefineElement));
}

bool CHARACTER::RefineElementInformation(WORD wSrcCell, WORD wDstCell, BYTE bType)
{
	if (wSrcCell >= INVENTORY_MAX_NUM || wDstCell >= INVENTORY_MAX_NUM)
		return false;

	if (bType > REFINE_ELEMENT_TYPE_CHANGE)
		return false;

	LPITEM srcItem = GetInventoryItem(wSrcCell);
	LPITEM dstItem = GetInventoryItem(wDstCell);

	if (!srcItem || !dstItem)
		return false;

	SendRefineElementPacket(wSrcCell, wDstCell, bType);
	
	m_cRefineElementType = bType;
	m_sRefineElementSrcCell = wSrcCell;
	m_sRefineElementDstCell = wDstCell;
	m_bUnderRefine = true;
	return true;
}
#endif

#if defined(__LUCKY_BOX__)
void CHARACTER::SetLuckyBoxSrcItem(const LPITEM c_lpItem)
{
	if (c_lpItem == nullptr)
		return;

	if (PreventTradeWindow(WND_ALL))
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You have to close other windows."));
		return;
	}

	ResetLuckyBoxData();

	m_sLuckyBox.dwSrcItemVNum = c_lpItem->GetVnum();
	m_sLuckyBox.dwSrcItemID = c_lpItem->GetID();
	m_sLuckyBox.wSrcSlotIndex = c_lpItem->GetCell();

	SendLuckyBoxInfo();
}

void CHARACTER::SendLuckyBoxInfo()
{
	if (!IsLuckyBoxOpen())
		return;

	if (!GetDesc())
		return;

	CLuckyBoxGroup* pLuckyBox = ITEM_MANAGER::Instance().GetLuckyBoxGroup();
	if (!pLuckyBox)
		return;

	if (!pLuckyBox->ContainsItems(m_sLuckyBox.dwSrcItemVNum))
		return;

	m_sLuckyBox.bTryCount++;

	while (true)
	{
		const CLuckyBoxGroup::SLuckyBoxItemInfo& item = pLuckyBox->GetRandomItem(m_sLuckyBox.dwSrcItemVNum);
		if (pLuckyBox->GetItemCount(m_sLuckyBox.dwSrcItemVNum) > 1 && item.dwVNum == m_sLuckyBox.dwItemVNum)
			continue;

		m_sLuckyBox.dwItemVNum = item.dwVNum;
		m_sLuckyBox.bItemCount = item.bCount;
		break;
	}

	TPacketGCLuckyBox Packet;
	Packet.bHeader = HEADER_GC_LUCKY_BOX;
	Packet.dwVNum = m_sLuckyBox.dwItemVNum;
	Packet.bCount = m_sLuckyBox.bItemCount;
	Packet.iNeedMoney = GetLuckyBoxPrice();
	Packet.wSlotIndex = m_sLuckyBox.wSrcSlotIndex;
	GetDesc()->Packet(&Packet, sizeof(Packet));
}

void CHARACTER::LuckyBoxRetry()
{
	if (!IsLuckyBoxOpen())
		return;

	CLuckyBoxGroup* pLuckyBox = ITEM_MANAGER::Instance().GetLuckyBoxGroup();
	if (!pLuckyBox)
		return;

	if (m_sLuckyBox.bTryCount >= pLuckyBox->GetMaxTryCount())
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You can't do this anymore."));
		return;
	}

	const int c_iPrice = GetLuckyBoxPrice();
	if (c_iPrice > GetGold())
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You don't have enough money."));
		return;
	}

	PointChange(POINT_GOLD, -c_iPrice);
	ChatPacket(CHAT_TYPE_INFO, LC_TEXT("%d Yang has been deducted."), c_iPrice);
	SendLuckyBoxInfo();
}

void CHARACTER::LuckyBoxReceive()
{
	if (!IsLuckyBoxOpen())
		return;

	const LPITEM c_lpSrcItem = ITEM_MANAGER::Instance().Find(m_sLuckyBox.dwSrcItemID);
	if (c_lpSrcItem)
	{
		ITEM_MANAGER::Instance().RemoveItem(c_lpSrcItem);
		AutoGiveItem(m_sLuckyBox.dwItemVNum, m_sLuckyBox.bItemCount);
	}

	ResetLuckyBoxData();
}

int CHARACTER::GetLuckyBoxPrice() const
{
	CLuckyBoxGroup* pLuckyBox = ITEM_MANAGER::Instance().GetLuckyBoxGroup();
	if (!pLuckyBox)
		return 0;

	int iRet = pLuckyBox->GetPrice();
	for (int i = 1; i < m_sLuckyBox.bTryCount; i++)
		iRet *= 2;

	return iRet;
}

bool CHARACTER::IsLuckyBoxOpen() const
{
	return m_sLuckyBox.dwSrcItemID != 0;
}

void CHARACTER::ResetLuckyBoxData()
{
	memset(&m_sLuckyBox, 0, sizeof(m_sLuckyBox));
}
#endif

#if defined(__SOUL_SYSTEM__)
void CHARACTER::SoulItemProcess(ESoulSubType eSubType)
{
	LPITEM item = nullptr;
	for (const auto& it : GetAffectContainer())
	{
		if (it == nullptr || it->dwType != AFFECT_SOUL)
			continue;

		switch (eSubType)
		{
			case ESoulSubType::SOUL_RED:
			{
				if (it->wApplyOn == AFF_SOUL_RED)
					item = FindItemByID(it->lApplyValue);
			}
			break;

			case ESoulSubType::SOUL_BLUE:
			{
				if (it->wApplyOn == AFF_SOUL_BLUE)
					item = FindItemByID(it->lApplyValue);
			}
			break;
		}
	}

	if (item == nullptr)
		return;

	if (!item->isLocked() || item->GetSocket(1) != TRUE)
		return;

	auto data = item->GetSocket(2);
	auto keep_time = data / 10000;
	//auto max_time = item->GetLimitValue(1);
	auto min_time = 60;

	// Minimum use time.
	if (keep_time < min_time)
		return;

	/*
	* Since the `remain_count` is added after the `keep_time`
	* we can decrease `data` directly because the count
	* stays at the end of `data`.
	*/
	if (test_server)
		data -= 5;
	else
		--data; /* remain_count */;

	/*
	* If the remaining count is equal or below to zero
	* then set the socket data to 0 and start the soul
	* timer event.
	*/
	auto remain_count = data % 10000;
	if (remain_count <= 0)
	{
		item->SetSocket(2, 0);
		item->ResetSoulTimerUseEvent();
		return;
	}

	// Update the item with the new data (decreased count)
	item->SetSocket(2, data, false /* log */);
}

int CHARACTER::GetSoulDamage(ESoulSubType eSubType) const
{
	LPITEM item = nullptr;
	for (const auto& it : GetAffectContainer())
	{
		if (it == nullptr || it->dwType != AFFECT_SOUL)
			continue;

		switch (eSubType)
		{
			case ESoulSubType::SOUL_RED:
			{
				if (it->wApplyOn == AFF_SOUL_RED)
					item = FindItemByID(it->lApplyValue);
			}
			break;

			case ESoulSubType::SOUL_BLUE:
			{
				if (it->wApplyOn == AFF_SOUL_BLUE)
					item = FindItemByID(it->lApplyValue);
			}
			break;
		}
	}

	if (item == nullptr)
		return 0;

	if (item->GetSocket(1) != TRUE)
		return 0;

	auto value = 0;
	auto data = item->GetSocket(2);
	auto keep_time = data / 10000;

	auto max_time = item->GetLimitValue(1);
	auto min_time = 60;

	// Minimum use time.
	if (keep_time < min_time)
		return 0;

	if (keep_time >= max_time)
		return item->GetValue(5);

	// Damage values in value field (3, 4, 5)
	auto value_field = 3 + std::floor(keep_time / (max_time - min_time));
	if (value_field < ITEM_VALUES_MAX_NUM)
		value = item->GetValue(value_field);

	return value;
}
#endif

#if defined(__ATTR_6TH_7TH__)
LPITEM CHARACTER::GetAttr67AddItem(BYTE byCell) const
{
	return GetItem(TItemPos(NPC_STORAGE, byCell));
}

bool CHARACTER::Attr67Add(const TAttr67AddData kAttr67AddData)
{
	// Check if character exists.
	if (!IsPC())
		return false;

	// Check if any window that handles items are open.
	if (GetExchange() || GetShop() || GetMyShop() || IsOpenSafebox() || IsCubeOpen())
		return false;

	// Check if an item is already in the NPC_STORAGE (window).
	if (GetAttr67AddItem())
		return false;

	// Get the regist item.
	LPITEM pkRegistItem = GetItem(TItemPos(INVENTORY, kAttr67AddData.wRegistItemPos));
	if (!pkRegistItem)
		return false;

#if defined(__SOUL_BIND_SYSTEM__)
	// Check if the regist item is sealed.
	if (pkRegistItem->IsSealed())
		return false;
#endif

	// Check if the regist item is locked.
	if (pkRegistItem->isLocked())
		return false;

	// Check if the regist item is equipped.
	if (pkRegistItem->IsEquipped())
		return false;

	// Check the type of the regist item.
	if (pkRegistItem->GetType() != ITEM_ARMOR && pkRegistItem->GetType() != ITEM_WEAPON)
		return false;

	// Check if the regist item has at least 5 attributes.
	if (pkRegistItem->GetAttributeCount() < ITEM_MANAGER::MAX_NORM_ATTR_NUM)
		return false;

	////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Material Item (Based from the pkRegistItem LevelLimit)
	// @ item.h -> GetAttr67MaterialVnum (Repro.)
	// >

	// Get the material item based on the regist item.
	DWORD dwItemMaterialVnum = pkRegistItem->GetAttr67MaterialVnum();

	// Check if player has this item and the amount used.
	if (!CountSpecifyItem(dwItemMaterialVnum) >= kAttr67AddData.byMaterialCount)
		return false;

	// Remove all material items used from the player.
	RemoveSpecifyItem(dwItemMaterialVnum, kAttr67AddData.byMaterialCount);

	////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Support Item
	// >

	// Set the default support increase percent in case the support item doesn't exist or wasn't used.
	long lSupportIncreasePct = 0;
	LPITEM pSupportItem = NULL;
	{
		// Check if the support item exists.
		pSupportItem = GetItem(TItemPos(INVENTORY, kAttr67AddData.wSupportItemPos));
		if (pSupportItem)
		{
			// The TOTAL increase percent is set in value(1) of the item.
			lSupportIncreasePct = pSupportItem->GetValue(1);
		}
	}

	// Total success percent.
	float fMaterialPct = float(kAttr67AddData.byMaterialCount * ATTR67_SUCCESS_PER_MATERIAL);
	float fSupportPct = float(lSupportIncreasePct / ATTR67_SUPPORT_MAX_COUNT) * kAttr67AddData.bySupportItemCount;
	float fTotalSuccessPct = fMaterialPct + fSupportPct;

	// Check if support item was used.
	if (pSupportItem)
	{
		if (!CountSpecifyItem(pSupportItem->GetVnum()) >= kAttr67AddData.bySupportItemCount)
			return false;

		// Remove all support items used from player.
		RemoveSpecifyItem(pSupportItem->GetVnum(), kAttr67AddData.bySupportItemCount);
	}

	// Opting to use SetItem instead of MoveItem since moving it is limited within inventories.
	// Remove regist item from character and set item into NPC_STORAGE (window).
	pkRegistItem->RemoveFromCharacter();
	SetItem(TItemPos(NPC_STORAGE, 0), pkRegistItem);
	{
		// Get item from NPC_STORAGE (window).
		LPITEM pkAttr67Add = GetAttr67AddItem();
		if (!pkAttr67Add)
		{
			// TODO: Make a backup of the item in case something goes bad.
			sys_err("CHARACTER::Attr67Add: failed to get regist item from NPC_STORAGE (window).");
			return false;
		}

		// The success percentage is stored in the quest flag for later checking
		// in quest when collecting the item.
		// This way we can preview the result of the add in the quest before and after.
		SetQuestFlag("add_attr67.success", (number(1, 100) <= fTotalSuccessPct ? 1 : 0));
		// Set the wait time until the character can collect the item.
		SetQuestFlag("add_attr67.wait_time", get_global_time() + ATTR67_ADD_WAIT_TIME);
		// Set the control of adding the rare attribute to avoid adding it again.
		SetQuestFlag("add_attr67.add", 0);

		// @ attr67add_collect (handling)
	}

	return true;
}
#endif
