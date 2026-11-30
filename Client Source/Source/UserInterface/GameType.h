#pragma once
#include "../GameLib/ItemData.h"
#include "../GameLib//ItemUtil.h"

struct SAffects
{
	enum
	{
		AFFECT_MAX_NUM = 32,
	};

	SAffects() : dwAffects(0) {}
	SAffects(const DWORD& c_rAffects)
	{
		__SetAffects(c_rAffects);
	}
	int operator = (const DWORD& c_rAffects)
	{
		__SetAffects(c_rAffects);
	}

	BOOL IsAffect(BYTE byIndex)
	{
		return dwAffects & (1 << byIndex);
	}

	void __SetAffects(const DWORD& c_rAffects)
	{
		dwAffects = c_rAffects;
	}

	DWORD dwAffects;

};

extern std::string g_strGuildSymbolPathName;

const DWORD c_Name_Max_Length = 64;
const DWORD c_FileName_Max_Length = 128;
const DWORD c_Short_Name_Max_Length = 32;

const DWORD c_Inventory_Page_Size = 5 * 9; // x*y
#if defined(ENABLE_EXTEND_INVEN_SYSTEM)
const DWORD c_Inventory_Page_Count = 4;
#else
const DWORD c_Inventory_Page_Count = 2;
#endif
#if defined(ENABLE_SPECIAL_INVENTORY_SYSTEM)
const DWORD c_Special_Inventory_Page_Size = 5 * 9; // x*y
const DWORD c_Special_Inventory_Page_Count = 4;
const DWORD c_Special_ItemSlot_Count = c_Special_Inventory_Page_Size * c_Special_Inventory_Page_Count;
#endif
const DWORD c_ItemSlot_Count = c_Inventory_Page_Size * c_Inventory_Page_Count;
const DWORD c_Equipment_Count = 12;

const DWORD c_Equipment_Start = c_ItemSlot_Count;

#if defined(ENABLE_EXTEND_INVEN_SYSTEM)
const DWORD INVENTORY_OPEN_KEY_VNUM = 72319;
const DWORD INVENTORY_OPEN_KEY_VNUM2 = 72320;

const DWORD c_Inventory_Open_Page_Count = 2;
const DWORD c_Inventory_Locked_Page_Count = c_Inventory_Page_Count-c_Inventory_Open_Page_Count;
const DWORD c_Inventory_Need_Key_Start = 2;
const DWORD c_Inventory_Need_Key_Increase = 3;
#endif

const DWORD c_Equipment_Body = c_Equipment_Start + 0;
const DWORD c_Equipment_Head = c_Equipment_Start + 1;
const DWORD c_Equipment_Shoes = c_Equipment_Start + 2;
const DWORD c_Equipment_Wrist = c_Equipment_Start + 3;
const DWORD c_Equipment_Weapon = c_Equipment_Start + 4;
const DWORD c_Equipment_Neck = c_Equipment_Start + 5;
const DWORD c_Equipment_Ear = c_Equipment_Start + 6;
const DWORD c_Equipment_Unique1 = c_Equipment_Start + 7;
const DWORD c_Equipment_Unique2 = c_Equipment_Start + 8;
const DWORD c_Equipment_Arrow = c_Equipment_Start + 9;
const DWORD c_Equipment_Shield = c_Equipment_Start + 10;

#if defined(ENABLE_NEW_EQUIPMENT_SYSTEM)
///#if defined(ENABLE_MOUNT_COSTUME_SYSTEM) && defined(ENABLE_ACCE_COSTUME_SYSTEM) && defined(ENABLE_WEAPON_COSTUME_SYSTEM) && defined(ENABLE_AURA_COSTUME_SYSTEM) 
const DWORD c_New_Equipment_Start = c_Equipment_Start + 25;
///#if defined(ENABLE_PENDANT) && defined(ENABLE_GLOVE_SYSTEM)
const DWORD c_New_Equipment_Count = 6;

const DWORD c_Equipment_Ring1 = c_New_Equipment_Start + 0;
const DWORD c_Equipment_Ring2 = c_New_Equipment_Start + 1;
const DWORD c_Equipment_Belt = c_New_Equipment_Start + 2;
#if defined(ENABLE_PENDANT)
const DWORD c_Equipment_Pendant = c_New_Equipment_Start + 3;
#endif
#if defined(ENABLE_GLOVE_SYSTEM)
const DWORD c_Equipment_Glove = c_New_Equipment_Start + 4;
#endif
#endif

enum limits : long long
{
	CHEQUE_MAX = 3000,
	GOLD_MAX = 200000000000,
};

#if defined(ENABLE_CONQUEROR_LEVEL)
enum ELevelTypes
{
	LEVEL_TYPE_BASE,
	LEVEL_TYPE_CONQUEROR,
	LEVEL_TYPE_MAX
};
#endif

#if defined(WJ_ENABLE_TRADABLE_ICON)
enum ETopWindowTypes
{
	ON_TOP_WND_NONE, // 0
	ON_TOP_WND_SHOP, // 1
	ON_TOP_WND_EXCHANGE, // 1
	ON_TOP_WND_SAFEBOX, // 3
	ON_TOP_WND_PRIVATE_SHOP, // 4
	ON_TOP_WND_ITEM_COMB, // 5
	ON_TOP_WND_PET_FEED, // 6
	ON_TOP_WND_FISH_EVENT, // 7
	ON_TOP_WND_MAILBOX, // 8
	ON_TOP_WND_PET_ATTR_CHANGE, // 9
	ON_TOP_WND_LUCKY_BOX, // 10
	ON_TOP_WND_ATTR67, // 11
	ON_TOP_WND_ACCE_COMBINE, // 12
	ON_TOP_WND_ACCE_ABSORB, // 13
	ON_TOP_WND_CHANGE_LOOK, // 14
	ON_TOP_WND_AURA, // 15
	ON_TOP_WND_PET_PREMIUM_FEEDSTUFF, // 16
	ON_TOP_WND_MAX,
};
#endif

#if defined(ENABLE_KEYCHANGE_SYSTEM)
enum EKeySettings
{
	KEY_NONE,
	KEY_MOVE_UP_1,
	KEY_MOVE_DOWN_1,
	KEY_MOVE_LEFT_1,
	KEY_MOVE_RIGHT_1,
	KEY_MOVE_UP_2,
	KEY_MOVE_DOWN_2,
	KEY_MOVE_LEFT_2,
	KEY_MOVE_RIGHT_2,
	KEY_CAMERA_ROTATE_POSITIVE_1,
	KEY_CAMERA_ROTATE_NEGATIVE_1,
	KEY_CAMERA_ZOOM_POSITIVE_1,
	KEY_CAMERA_ZOOM_NEGATIVE_1,
	KEY_CAMERA_PITCH_POSITIVE_1,
	KEY_CAMERA_PITCH_NEGATIVE_1,
	KEY_CAMERA_ROTATE_POSITIVE_2,
	KEY_CAMERA_ROTATE_NEGATIVE_2,
	KEY_CAMERA_ZOOM_POSITIVE_2,
	KEY_CAMERA_ZOOM_NEGATIVE_2,
	KEY_CAMERA_PITCH_POSITIVE_2,
	KEY_CAMERA_PITCH_NEGATIVE_2,
	KEY_ROOTING_1,
	KEY_ROOTING_2,
	KEY_ATTACK,
	KEY_RIDEMYHORS,
	KEY_FEEDMYHORS,
	KEY_BYEMYHORS,
	KEY_RIDEHORS,
	KEY_EMOTION1,
	KEY_EMOTION2,
	KEY_EMOTION3,
	KEY_EMOTION4,
	KEY_EMOTION5,
	KEY_EMOTION6,
	KEY_EMOTION7,
	KEY_EMOTION8,
	KEY_EMOTION9,
	KEY_SLOT_1,
	KEY_SLOT_2,
	KEY_SLOT_3,
	KEY_SLOT_4,
	KEY_SLOT_5,
	KEY_SLOT_6,
	KEY_SLOT_7,
	KEY_SLOT_8,
	KEY_SLOT_CHANGE_1,
	KEY_SLOT_CHANGE_2,
	KEY_SLOT_CHANGE_3,
	KEY_SLOT_CHANGE_4,
	KEY_OPEN_STATE,
	KEY_OPEN_SKILL,
	KEY_OPEN_QUEST,
	KEY_OPEN_INVENTORY,
	KEY_OPEN_DDS,
	KEY_OPEN_MINIMAP,
	KEY_OPEN_LOGCHAT,
	KEY_OPEN_PET,
	KEY_OPEN_GUILD,
	KEY_OPEN_MESSENGER,
	KEY_OPEN_HELP,
	KEY_OPEN_ACTION,
	KEY_SCROLL_ONOFF,
	KEY_PLUS_MINIMAP,
	KEY_MIN_MINIMAP,
	KEY_SCREENSHOT,
	KEY_SHOW_NAME,
	KEY_OPEN_AUTO,
	KEY_AUTO_RUN,
	KEY_NEXT_TARGET,
	KEY_MONSTER_CARD,
	KEY_PARTY_MATCH,
	KEY_SELECT_DSS_1,
	KEY_SELECT_DSS_2,
	KEY_PASSIVE_ATTR1,
	KEY_PASSIVE_ATTR2,
#if defined(ENABLE_SPECIAL_INVENTORY_SYSTEM)
	KEY_SPECIAL_INVENTORY,
#endif

	KEY_ADDKEYBUFFERCONTROL = 100,
	KEY_ADDKEYBUFFERALT = 300,
	KEY_ADDKEYBUFFERSHIFT = 500,
};
#endif

#if defined(ENABLE_SKILLBOOK_COMB_SYSTEM)
const DWORD c_SkillBook_Comb_Size = 10;
enum ESkillBookComb
{
	SKILLBOOK_COMB_SLOT_MAX = c_SkillBook_Comb_Size
};
#endif

#if defined(ENABLE_COSTUME_SYSTEM)
const DWORD c_Costume_Slot_Start = c_Equipment_Start + 19;
const DWORD c_Costume_Slot_Body = c_Costume_Slot_Start + 0;
const DWORD c_Costume_Slot_Hair = c_Costume_Slot_Start + 1;
#if defined(ENABLE_MOUNT_COSTUME_SYSTEM)
const DWORD c_Costume_Slot_Mount = c_Costume_Slot_Start + 2;
#endif

#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
const DWORD c_Costume_Slot_Acce = c_Costume_Slot_Start + 3;
#endif

#if defined(ENABLE_WEAPON_COSTUME_SYSTEM)
const DWORD c_Costume_Slot_Weapon = c_Costume_Slot_Start + 4;
#endif

#if defined(ENABLE_AURA_COSTUME_SYSTEM)
const DWORD c_Costume_Slot_Aura = c_Costume_Slot_Start + 5;
#endif

const DWORD c_Costume_Slot_Count = 6;
const DWORD c_Costume_Slot_End = c_Costume_Slot_Start + c_Costume_Slot_Count;
#endif

const DWORD c_Wear_Max = 32;
const DWORD c_DragonSoul_Equip_Start = c_ItemSlot_Count + c_Wear_Max;
#if defined(ENABLE_DS_7_SLOT)
const DWORD c_DragonSoul_Equip_Slot_Max = 7;
#else
const DWORD c_DragonSoul_Equip_Slot_Max = 6;
#endif
const DWORD c_DragonSoul_Equip_End = c_DragonSoul_Equip_Start + c_DragonSoul_Equip_Slot_Max * DS_DECK_MAX_NUM;

const DWORD c_DragonSoul_Equip_Reserved_Count = c_DragonSoul_Equip_Slot_Max * 3;

#if defined(ENABLE_NEW_EQUIPMENT_SYSTEM)
const DWORD c_Belt_Inventory_Slot_Start = c_DragonSoul_Equip_End + c_DragonSoul_Equip_Reserved_Count;
#if defined(ENABLE_BELT_INVENTORY_RENEWAL)
const DWORD c_Belt_Inventory_Width = 6;
const DWORD c_Belt_Inventory_Height = 6;
#else
const DWORD c_Belt_Inventory_Width = 4;
const DWORD c_Belt_Inventory_Height = 4;
#endif
const DWORD c_Belt_Inventory_Slot_Count = c_Belt_Inventory_Width * c_Belt_Inventory_Height;
const DWORD c_Belt_Inventory_Slot_End = c_Belt_Inventory_Slot_Start + c_Belt_Inventory_Slot_Count;

#if defined(ENABLE_SPECIAL_INVENTORY_SYSTEM)
const DWORD c_Skill_Book_Inventory_Slot_Start = c_Belt_Inventory_Slot_End;
const DWORD c_Skill_Book_Inventory_Slot_Count = c_Special_ItemSlot_Count;
const DWORD c_Skill_Book_Inventory_Slot_End = c_Skill_Book_Inventory_Slot_Start + c_Skill_Book_Inventory_Slot_Count;

const DWORD c_Upgrade_Items_Inventory_Slot_Start = c_Skill_Book_Inventory_Slot_End;
const DWORD c_Upgrade_Items_Inventory_Slot_Count = c_Special_ItemSlot_Count;
const DWORD c_Upgrade_Items_Inventory_Slot_End = c_Upgrade_Items_Inventory_Slot_Start + c_Upgrade_Items_Inventory_Slot_Count;

const DWORD c_Stone_Inventory_Slot_Start = c_Upgrade_Items_Inventory_Slot_End;
const DWORD c_Stone_Inventory_Slot_Count = c_Special_ItemSlot_Count;
const DWORD c_Stone_Inventory_Slot_End = c_Stone_Inventory_Slot_Start + c_Stone_Inventory_Slot_Count;

const DWORD c_GiftBox_Inventory_Slot_Start = c_Stone_Inventory_Slot_End;
const DWORD c_GiftBox_Inventory_Slot_Count = c_Special_ItemSlot_Count;
const DWORD c_GiftBox_Inventory_Slot_End = c_GiftBox_Inventory_Slot_Start + c_GiftBox_Inventory_Slot_Count;
#endif

#if defined(ENABLE_SPECIAL_INVENTORY_SYSTEM)
const DWORD c_Inventory_Count = c_GiftBox_Inventory_Slot_End;
#else
const DWORD c_Inventory_Count = c_Belt_Inventory_Slot_End;
#endif
#else
const DWORD c_Inventory_Count = c_DragonSoul_Equip_End;
#endif

const DWORD c_DragonSoul_Inventory_Start = 0;
const DWORD c_DragonSoul_Inventory_Box_Size = 32;
const DWORD c_DragonSoul_Inventory_Count = CItemData::DS_SLOT_NUM_TYPES * DRAGON_SOUL_GRADE_MAX * c_DragonSoul_Inventory_Box_Size;
const DWORD c_DragonSoul_Inventory_End = c_DragonSoul_Inventory_Start + c_DragonSoul_Inventory_Count;

#if defined(ENABLE_LOOTING_SYSTEM)
enum ELootFilter
{
	WEAPON_SELECT_DATA_MAX = 5,
	ARMOR_SELECT_DATA_MAX = 5,
	HEAD_SELECT_DATA_MAX = 5,
	COMMON_SELECT_DATA_MAX = 10,
	COSTUME_SELECT_DATA_MAX = 6,
	DS_SELECT_DATA_MAX = 2,
	UNIQUE_SELECT_DATA_MAX = 2,
	REFINE_SELECT_DATA_MAX = 3,
	POTION_SELECT_DATA_MAX = 3,
	FISH_MINING_SELECT_DATA_MAX = 3,
	MOUNT_PET_SELECT_DATA_MAX = 4,
	SKILL_BOOK_SELECT_DATA_MAX = 6,
	ETC_SELECT_DATA_MAX = 8,
	EVENT_SELECT_DATA_MAX = 0, //NOT USING

	WEAPON_ON_OFF = 0,
	WEAPON_REFINE_MIN,
	WEAPON_REFINE_MAX,
	WEAPON_WEARING_LEVEL_MIN,
	WEAPON_WEARING_LEVEL_MAX,
	WEAPON_SELECT_DATA_JOB_WARRIOR,
	WEAPON_SELECT_DATA_JOB_SURA,
	WEAPON_SELECT_DATA_JOB_ASSASSIN,
	WEAPON_SELECT_DATA_JOB_SHAMAN,
	WEAPON_SELECT_DATA_JOB_LYCAN,

	ARMOR_ON_OFF,
	ARMOR_REFINE_MIN,
	ARMOR_REFINE_MAX,
	ARMOR_WEARING_LEVEL_MIN,
	ARMOR_WEARING_LEVEL_MAX,
	ARMOR_SELECT_DATA_JOB_WARRIOR,
	ARMOR_SELECT_DATA_JOB_SURA,
	ARMOR_SELECT_DATA_JOB_ASSASSIN,
	ARMOR_SELECT_DATA_JOB_SHAMAN,
	ARMOR_SELECT_DATA_JOB_LYCAN,

	HEAD_ON_OFF,
	HEAD_REFINE_MIN,
	HEAD_REFINE_MAX,
	HEAD_WEARING_LEVEL_MIN,
	HEAD_WEARING_LEVEL_MAX,
	HEAD_SELECT_DATA_JOB_WARRIOR,
	HEAD_SELECT_DATA_JOB_SURA,
	HEAD_SELECT_DATA_JOB_ASSASSIN,
	HEAD_SELECT_DATA_JOB_SHAMAN,
	HEAD_SELECT_DATA_JOB_LYCAN,

	COMMON_ON_OFF,
	COMMON_REFINE_MIN,
	COMMON_REFINE_MAX,
	COMMON_WEARING_LEVEL_MIN,
	COMMON_WEARING_LEVEL_MAX,
	COMMON_SELECT_DATA_SHOE,
	COMMON_SELECT_DATA_BELT,
	COMMON_SELECT_DATA_BRACELET,
	COMMON_SELECT_DATA_NECKLACE,
	COMMON_SELECT_DATA_EARRING,
	COMMON_SELECT_DATA_SHIELD,
	COMMON_SELECT_DATA_GLOVE,
	COMMON_SELECT_DATA_TALISMAN,
	COMMON_SELECT_DATA_FISHING_ROD,
	COMMON_SELECT_DATA_PICKAXE,

	COSTUME_ON_OFF,
	COSTUME_SELECT_DATA_WEAPON,
	COSTUME_SELECT_DATA_ARMOR,
	COSTUME_SELECT_DATA_HAIR,
	COSTUME_SELECT_DATA_ACCE,
	COSTUME_SELECT_DATA_AURA,
	COSTUME_SELECT_DATA_ETC,

	DS_ON_OFF,
	DS_SELECT_DATA_DS,
	DS_SELECT_DATA_ETC,

	UNIQUE_ON_OFF,
	UNIQUE_SELECT_DATA_ABILITY,
	UNIQUE_SELECT_DATA_ETC,

	REFINE_ON_OFF,
	REFINE_SELECT_DATA_MATERIAL,
	REFINE_SELECT_DATA_STONE,
	REFINE_SELECT_DATA_ETC,

	POTION_ON_OFF,
	POTION_SELECT_DATA_ABILITY,
	POTION_SELECT_DATA_HAIRDYE,
	POTION_SELECT_DATA_ETC,

	FISH_MINING_ON_OFF,
	FISH_MINING_SELECT_DATA_FOOD,
	FISH_MINING_SELECT_DATA_STONE,
	FISH_MINING_SELECT_DATA_ETC,

	MOUNT_PET_ON_OFF,
	MOUNT_PET_SELECT_DATA_CHARGED_PET,
	MOUNT_PET_SELECT_DATA_MOUNT,
	MOUNT_PET_SELECT_DATA_FREE_PET,
	MOUNT_PET_SELECT_DATA_EGG,

	SKILL_BOOK_ON_OFF,
	SKILL_BOOK_SELECT_DATA_JOB_WARRIOR,
	SKILL_BOOK_SELECT_DATA_JOB_SURA,
	SKILL_BOOK_SELECT_DATA_JOB_ASSASSIN,
	SKILL_BOOK_SELECT_DATA_JOB_SHAMAN,
	SKILL_BOOK_SELECT_DATA_JOB_LYCAN,
	SKILL_BOOK_SELECT_DATA_JOB_PUBLIC,

	ETC_ON_OFF,
	ETC_SELECT_DATA_GIFTBOX,
	ETC_SELECT_DATA_MATRIMONY,
	ETC_SELECT_DATA_SEAL,
	ETC_SELECT_DATA_PARTY,
	ETC_SELECT_DATA_POLYMORPH,
	ETC_SELECT_DATA_RECIPE,
	ETC_SELECT_DATA_WEAPON_ARROW,
	ETC_SELECT_DATA_ETC,

	EVENT_ON_OFF,

	LOOT_FILTER_SETTINGS_MAX
};
#endif

enum ESlotType
{
	SLOT_TYPE_NONE,
	SLOT_TYPE_INVENTORY,
	SLOT_TYPE_SKILL,
	SLOT_TYPE_EMOTION,
	SLOT_TYPE_SHOP,
	SLOT_TYPE_EXCHANGE_OWNER,
	SLOT_TYPE_EXCHANGE_TARGET,
	SLOT_TYPE_QUICK_SLOT,
	SLOT_TYPE_SAFEBOX,
	SLOT_TYPE_PRIVATE_SHOP,
	SLOT_TYPE_MALL,
	SLOT_TYPE_DRAGON_SOUL_INVENTORY,
	SLOT_TYPE_EQUIPMENT,
	SLOT_TYPE_BELT_INVENTORY,
#ifdef ENABLE_SWITCHBOT
	SLOT_TYPE_SWITCHBOT,
#endif
#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
	SLOT_TYPE_CHANGE_LOOK,
#endif
#if defined(ENABLE_AURA_COSTUME_SYSTEM)
	SLOT_TYPE_AURA,
#endif
#if defined(ENABLE_GROWTH_PET_SYSTEM)
	SLOT_TYPE_PET_FEED_WINDOW,
#endif
#if defined(ENABLE_SPECIAL_INVENTORY_SYSTEM)
	SLOT_TYPE_SKILL_BOOK_INVENTORY,
	SLOT_TYPE_UPGRADE_ITEMS_INVENTORY,
	SLOT_TYPE_STONE_INVENTORY,
	SLOT_TYPE_GIFT_BOX_INVENTORY,
#endif
	SLOT_TYPE_MAX,
};

enum EWindows
{
	RESERVED_WINDOW,
	INVENTORY,
	EQUIPMENT,
	SAFEBOX,
	MALL,
	DRAGON_SOUL_INVENTORY,
	BELT_INVENTORY,
#ifdef ENABLE_SWITCHBOT
	SWITCHBOT,
#endif
#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
	CHANGELOOK,
#endif
#if defined(ENABLE_AURA_COSTUME_SYSTEM)
	AURA_REFINE,
#endif
#if defined(ENABLE_GROWTH_PET_SYSTEM)
	PET_FEED,
#endif
#if defined(ENABLE_ATTR_6TH_7TH)
	NPC_STORAGE,
#endif
#if defined(ENABLE_SPECIAL_INVENTORY_SYSTEM)
	SKILL_BOOK_INVENTORY,
	UPGRADE_ITEMS_INVENTORY,
	STONE_INVENTORY,
	GIFT_BOX_INVENTORY,
#endif
	GROUND,

	WINDOW_TYPE_MAX,
};

enum EDSInventoryMaxNum
{
	DS_INVENTORY_MAX_NUM = c_DragonSoul_Inventory_Count,
	DS_REFINE_WINDOW_MAX_NUM = 15,
};

#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
enum class EChangeLookType : BYTE
{
	CHANGE_LOOK_TYPE_ITEM,
	CHANGE_LOOK_TYPE_MOUNT
};

enum class EChangeLookSlots : BYTE
{
	CHANGE_LOOK_SLOT_LEFT,
	CHANGE_LOOK_SLOT_RIGHT,
	CHANGE_LOOK_SLOT_MAX
};

enum class EChangeLookPrice : DWORD
{
	CHANGE_LOOK_ITEM_PRICE = 50000000,
	CHANGE_LOOK_MOUNT_PRICE = 30000000,
};

enum class EChangeLookItems : DWORD
{
	CHANGE_LOOK_TICKET_1 = 72326,
	CHANGE_LOOK_TICKET_2 = 72341,
	CHANGE_LOOK_CLEAR_SCROLL = 72325,
};
#endif

#if defined(ENABLE_REFINE_ELEMENT)
enum ERefineElement
{
	REFINE_ELEMENT_MAX = 3,
	ELEMENT_MIN_REFINE_LEVEL = 7,
	REFINE_ELEMENT_UPGRADE_YANG = 3000000,
	REFINE_ELEMENT_DOWNGRADE_YANG = 10000000,
	REFINE_ELEMENT_CHANGE_YANG = 10000000,
	
	REFINE_ELEMENT_TYPE_UPGRADE = 0,
	REFINE_ELEMENT_TYPE_DOWNGRADE = 1,
	REFINE_ELEMENT_TYPE_CHANGE = 2,
	REFINE_ELEMENT_TYPE_UPGRADE_SUCCES = 10,
	REFINE_ELEMENT_TYPE_UPGRADE_FAIL = 11,
	REFINE_ELEMENT_TYPE_DOWNGRADE_SUCCES = 12,
	REFINE_ELEMENT_TYPE_CHANGE_SUCCES = 13,

	REFINE_ELEMENT_RANDOM_VALUE_MIN = 1,
	REFINE_ELEMENT_RANDOM_VALUE_MAX = 8,
	REFINE_ELEMENT_RANDOM_BONUS_VALUE_MIN = 2,
	REFINE_ELEMENT_RANDOM_BONUS_VALUE_MAX = 12,
};
#endif

#if defined(ENABLE_AURA_COSTUME_SYSTEM)
const BYTE c_AuraMaxLevel = 250;

enum EAuraRefineInfoSlot
{
	AURA_REFINE_INFO_SLOT_CURRENT,
	AURA_REFINE_INFO_SLOT_NEXT,
	AURA_REFINE_INFO_SLOT_EVOLVED,
	AURA_REFINE_INFO_SLOT_MAX
};

enum EAuraWindowType
{
	AURA_WINDOW_TYPE_ABSORB,
	AURA_WINDOW_TYPE_GROWTH,
	AURA_WINDOW_TYPE_EVOLVE,
	AURA_WINDOW_TYPE_MAX,
};

enum EAuraSlotType
{
	AURA_SLOT_MAIN,
	AURA_SLOT_SUB,
	AURA_SLOT_RESULT,
	AURA_SLOT_MAX
};

enum EAuraRefineInfoType
{
	AURA_REFINE_INFO_STEP,
	AURA_REFINE_INFO_LEVEL_MIN,
	AURA_REFINE_INFO_LEVEL_MAX,
	AURA_REFINE_INFO_NEED_EXP,
	AURA_REFINE_INFO_MATERIAL_VNUM,
	AURA_REFINE_INFO_MATERIAL_COUNT,
	AURA_REFINE_INFO_NEED_GOLD,
	AURA_REFINE_INFO_EVOLVE_PCT,
	AURA_REFINE_INFO_MAX
};
#endif

#if defined(ENABLE_SET_ITEM)
enum ESetItemType
{
	SET_ITEM_SET_VALUE_NONE,
	SET_ITEM_SET_VALUE_1,
	SET_ITEM_SET_VALUE_2,
	SET_ITEM_SET_VALUE_3,
	SET_ITEM_SET_VALUE_4,
	SET_ITEM_SET_VALUE_5,
	SET_ITEM_SET_VALUE_MAX
};
#endif

#if defined(ENABLE_MOVE_COSTUME_ATTR)
enum ECombSlotType
{
	COMB_WND_SLOT_MEDIUM,
	COMB_WND_SLOT_BASE,
	COMB_WND_SLOT_MATERIAL,
	COMB_WND_SLOT_RESULT,

	COMB_WND_SLOT_MAX
};
#endif

#if defined(ENABLE_DS_CHANGE_ATTR)
enum EDSRefineType
{
	DS_REFINE_TYPE_GRADE,
	DS_REFINE_TYPE_STEP,
	DS_REFINE_TYPE_STRENGTH,
	DS_REFINE_TYPE_CHANGE_ATTR,
	DS_REFINE_TYPE_MAX,
};
#endif

#if defined(ENABLE_ATTR_6TH_7TH)
enum EAttr67
{
	NPC_STORAGE_ADD_SLOT_MAX = 1,
};
#endif

#pragma pack (push, 1)
#define WORD_MAX 0xffff

#ifdef ENABLE_SWITCHBOT
enum ESwitchbotValues
{
	SWITCHBOT_SLOT_COUNT = 5,
	SWITCHBOT_ALTERNATIVE_COUNT = 2,
	MAX_NORM_ATTR_NUM = 5,
};

enum EAttributeSet
{
	ATTRIBUTE_SET_WEAPON,
	ATTRIBUTE_SET_BODY,
	ATTRIBUTE_SET_WRIST,
	ATTRIBUTE_SET_FOOTS,
	ATTRIBUTE_SET_NECK,
	ATTRIBUTE_SET_HEAD,
	ATTRIBUTE_SET_SHIELD,
	ATTRIBUTE_SET_EAR,
	ATTRIBUTE_SET_MAX_NUM,
};
#endif

typedef struct SItemPos
{
	BYTE window_type;
	WORD cell;
	SItemPos()
	{
		window_type = INVENTORY;
		cell = WORD_MAX;
	}

	SItemPos(BYTE _window_type, WORD _cell)
	{
		window_type = _window_type;
		cell = _cell;
	}

	/*
	int operator=(const int _cell)
	{
		window_type = INVENTORY;
		cell = _cell;
		return cell;
	}
	*/
	bool IsValidCell()
	{
		switch (window_type)
		{
		case INVENTORY:
			return cell < c_Inventory_Count;
		case EQUIPMENT:
			return cell < c_DragonSoul_Equip_End;
		case DRAGON_SOUL_INVENTORY:
			return cell < (DS_INVENTORY_MAX_NUM);
#ifdef ENABLE_SWITCHBOT
		case SWITCHBOT:
			return cell < SWITCHBOT_SLOT_COUNT;
#endif
#if defined(ENABLE_ATTR_6TH_7TH)
		case NPC_STORAGE:
			return cell < NPC_STORAGE_ADD_SLOT_MAX;
#endif
		default:
			return false;
		}
	}
	bool IsEquipCell()
	{
		switch (window_type)
		{
		case INVENTORY:
		case EQUIPMENT:
			return (c_Equipment_Start + c_Wear_Max > cell) && (c_Equipment_Start <= cell);

		case BELT_INVENTORY:
		case DRAGON_SOUL_INVENTORY:
			return false;

		default:
			return false;
		}
	}

#if defined(ENABLE_NEW_EQUIPMENT_SYSTEM)
	bool IsBeltInventoryCell()
	{
		bool bResult = c_Belt_Inventory_Slot_Start <= cell && c_Belt_Inventory_Slot_End > cell;
		return bResult;
	}
#endif

#if defined(ENABLE_SPECIAL_INVENTORY_SYSTEM)
	bool IsSkillBookInventoryCell()
	{
		bool bResult = c_Skill_Book_Inventory_Slot_Start <= cell && c_Skill_Book_Inventory_Slot_End > cell;
		return bResult;
	}

	bool IsUpgradeItemsInventoryCell()
	{
		bool bResult = c_Upgrade_Items_Inventory_Slot_Start <= cell && c_Upgrade_Items_Inventory_Slot_End > cell;
		return bResult;
	}

	bool IsStoneInventoryCell()
	{
		bool bResult = c_Stone_Inventory_Slot_Start <= cell && c_Stone_Inventory_Slot_End > cell;
		return bResult;
	}

	bool IsGiftBoxInventoryCell()
	{
		bool bResult = c_GiftBox_Inventory_Slot_Start <= cell && c_GiftBox_Inventory_Slot_End > cell;
		return bResult;
	}
#endif

	bool IsNPOS()
	{
		return (window_type == RESERVED_WINDOW && cell == WORD_MAX);
	}
	bool operator==(const struct SItemPos& rhs) const
	{
		return (window_type == rhs.window_type) && (cell == rhs.cell);
	}
	bool operator!=(const struct SItemPos& rhs) const
	{
		return (window_type != rhs.window_type) || (cell != rhs.cell);
	}
	bool operator<(const struct SItemPos& rhs) const
	{
		return (window_type < rhs.window_type) || ((window_type == rhs.window_type) && (cell < rhs.cell));
	}
} TItemPos;
const TItemPos NPOS(RESERVED_WINDOW, WORD_MAX);
#pragma pack(pop)

const DWORD c_QuickBar_Line_Count = 3;
const DWORD c_QuickBar_Slot_Count = 12;

const float c_Idle_WaitTime = 5.0f;

const int c_Monster_Race_Start_Number = 6;
const int c_Monster_Model_Start_Number = 20001;

const float c_fAttack_Delay_Time = 0.2f;
const float c_fHit_Delay_Time = 0.1f;
const float c_fCrash_Wave_Time = 0.2f;
const float c_fCrash_Wave_Distance = 3.0f;

const float c_fHeight_Step_Distance = 50.0f;

enum
{
	DISTANCE_TYPE_FOUR_WAY,
	DISTANCE_TYPE_EIGHT_WAY,
	DISTANCE_TYPE_ONE_WAY,
	DISTANCE_TYPE_MAX_NUM,
};

const int c_iShow_UI_Window_Limit_Range = 1000;

const float c_fMagic_Script_Version = 1.0f;
const float c_fSkill_Script_Version = 1.0f;
const float c_fMagicSoundInformation_Version = 1.0f;
const float c_fBattleCommand_Script_Version = 1.0f;
const float c_fEmotionCommand_Script_Version = 1.0f;
const float c_fActive_Script_Version = 1.0f;
const float c_fPassive_Script_Version = 1.0f;

// Used by PushMove
const float c_fWalkDistance = 175.0f;
const float c_fRunDistance = 310.0f;

#define FILE_MAX_LEN 128

#if defined(ENABLE_ITEM_VALUE10)
enum
{
	ITEM_MIN_MAX_VALUE_MAX_NUM = 6,
};
#endif

enum
{
#if defined(ENABLE_ITEM_SOCKET6)
	ITEM_SOCKET_SLOT_MAX_NUM = 6,
	METIN_SOCKET_MAX_NUM = 3,
#else
	ITEM_SOCKET_SLOT_MAX_NUM = 3,
#endif
	ITEM_ATTRIBUTE_SLOT_NORM_NUM = 5,
	ITEM_ATTRIBUTE_SLOT_RARE_NUM = 2,

	ITEM_ATTRIBUTE_SLOT_NORM_START = 0,
	ITEM_ATTRIBUTE_SLOT_NORM_END = ITEM_ATTRIBUTE_SLOT_NORM_START + ITEM_ATTRIBUTE_SLOT_NORM_NUM,

	ITEM_ATTRIBUTE_SLOT_RARE_START = ITEM_ATTRIBUTE_SLOT_NORM_END,
	ITEM_ATTRIBUTE_SLOT_RARE_END = ITEM_ATTRIBUTE_SLOT_RARE_START + ITEM_ATTRIBUTE_SLOT_RARE_NUM,

	ITEM_ATTRIBUTE_SLOT_MAX_NUM = ITEM_ATTRIBUTE_SLOT_RARE_END, // 7

#if defined(ENABLE_APPLY_RANDOM)
	ITEM_APPLY_RANDOM_SLOT_MAX_NUM = 4,
#endif
};

#pragma pack(push)
#pragma pack(1)

#if defined(ENABLE_ATTR_6TH_7TH)
typedef struct SAttr67AddData
{
	SAttr67AddData() : wRegistItemPos(0), byMaterialCount(0), wSupportItemPos(0), bySupportItemCount(0) {}
	WORD wRegistItemPos;
	BYTE byMaterialCount;
	WORD wSupportItemPos;
	BYTE bySupportItemCount;
} TAttr67AddData;
#endif

typedef struct SQuickSlot
{
	BYTE Type;
	WORD Position;
} TQuickSlot;

typedef struct TPlayerItemAttribute
{
	WORD wType;
	short sValue;
#if defined(ENABLE_APPLY_RANDOM)
	BYTE bPath;
#endif
} TPlayerItemAttribute;

#if defined(ENABLE_CHEQUE_SYSTEM)
typedef struct SItemPriceType
{
	SItemPriceType() { dwPrice = dwCheque = 0; }
	SItemPriceType(DWORD gold, DWORD cheque)
	{
		dwPrice = gold;
		dwCheque = cheque;
	}
	DWORD dwPrice;
	DWORD dwCheque;
} TItemPriceType;
#endif

typedef struct packet_item
{
	DWORD vnum;
	WORD count;
	DWORD flags;
	DWORD anti_flags;
	long alSockets[ITEM_SOCKET_SLOT_MAX_NUM];
#if defined(ENABLE_ITEM_VALUE10)
	long alMinMaxValue[ITEM_MIN_MAX_VALUE_MAX_NUM];
#endif
#if defined(ENABLE_APPLY_RANDOM)
	TPlayerItemAttribute aApplyRandom[ITEM_APPLY_RANDOM_SLOT_MAX_NUM];
#endif
	TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_SLOT_MAX_NUM];
#if defined(ENABLE_SOUL_BIND_SYSTEM)
	long soulbind;
#endif
#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
	DWORD dwTransmutationVnum;
#endif
#if defined(ENABLE_REFINE_ELEMENT)
	DWORD dwRefineElement;
#endif
#if defined(ENABLE_SET_ITEM)
	uint8_t set_value;
#endif
} TItemData;

typedef struct packet_shop_item
{
	DWORD vnum;
#if defined(ENABLE_CHEQUE_SYSTEM)
	TItemPriceType price;
#else
	DWORD price;
#endif
	WORD count;
	BYTE display_pos;
	long alSockets[ITEM_SOCKET_SLOT_MAX_NUM];
#if defined(ENABLE_ITEM_VALUE10)
	long alMinMaxValue[ITEM_MIN_MAX_VALUE_MAX_NUM];
#endif
#if defined(ENABLE_APPLY_RANDOM)
	TPlayerItemAttribute aApplyRandom[ITEM_APPLY_RANDOM_SLOT_MAX_NUM];
#endif
	TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_SLOT_MAX_NUM];
#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
	DWORD dwTransmutationVnum;
#endif
#if defined(ENABLE_REFINE_ELEMENT)
	DWORD dwRefineElement;
#endif
#if defined(ENABLE_SET_ITEM)
	uint8_t set_value;
#endif
} TShopItemData;

#if defined(ENABLE_GROWTH_PET_SYSTEM)
typedef struct SGrowthPetInfo
{
	uint32_t pet_id;
	uint32_t pet_vnum;
	bool is_summoned;
	uint8_t flash_event;
	char pet_nick[25]; //CHARACTER_NAME_MAX_LEN + 1
	uint8_t pet_level;
	uint8_t evol_level;
	uint8_t pet_type;
	float pet_hp;
	float pet_def;
	float pet_sp;
	time_t pet_birthday;
	time_t pet_end_time;
	time_t pet_max_time;
	uint32_t exp_monster;
	uint32_t exp_item;
	uint32_t next_exp_monster;
	uint32_t next_exp_item;
	uint8_t skill_count;
	uint8_t skill_vnum[3];
	uint8_t skill_level[3];
	float skill_spec[3];
	time_t skill_cool[3];
	float skill_formula1[3];
	float next_skill_formula1[3];
	float skill_formula2[3];
	float next_skill_formula2[3];
} TGrowthPetInfo;
#endif

#if defined(ENABLE_GROWTH_PET_SYSTEM)
enum EPetFeedEventType
{
	FEED_LIFE_TIME_EVENT,
	FEED_EVOL_EVENT,
	FEED_EXP_EVENT,
	FEED_BUTTON_MAX = 3,
	PET_GROWTH_EVOL_MAX = 4,
	PET_GROWTH_SKILL_OPEN_EVOL_LEVEL = 4,
	PET_GROWTH_SKILL_LEVEL_MAX = 20,
	SPECIAL_EVOL_MIN_AGE = 2592000,
	LIFE_TIME_FLASH_MIN_TIME = 3600,
	PET_SKILL_COUNT_MAX = 3,
	PET_FEED_SLOT_MAX = 9,
	PET_REVIVE_MATERIAL_SLOT_MAX = 10,
};

enum EPetQuickSlot
{
	QUICK_SLOT_POS_ERROR,
	QUICK_SLOT_ITEM_USE_SUCCESS,
	QUICK_SLOT_IS_NOT_ITEM,
	QUICK_SLOT_PET_ITEM_USE_SUCCESS,
	QUICK_SLOT_PET_ITEM_USE_FAILED,
	QUICK_SLOT_CAN_NOT_USE_PET_ITEM
};

enum EPetAttrChangeInfo
{
	PET_WND_SLOT_ATTR_CHANGE,
	PET_WND_SLOT_ATTR_CHANGE_ITEM,
	PET_WND_SLOT_ATTR_CHANGE_RESULT,
	PET_WND_SLOT_ATTR_CHANGE_MAX,
};

enum EPetPageType
{
	PET_WINDOW_INFO,
	PET_WINDOW_ATTR_CHANGE,
	PET_WINDOW_PREMIUM_FEEDSTUFF
};
#endif

#if defined(ENABLE_GEM_SYSTEM)
typedef struct packet_gemshop_item
{
	DWORD vnum;
	DWORD price;
	BYTE count;
	BYTE display_pos;

	BYTE status;
	BYTE unlocked;
} TGemShopItem;
#endif

#pragma pack(pop)

inline float GetSqrtDistance(int ix1, int iy1, int ix2, int iy2) // By sqrt
{
	float dx, dy;

	dx = float(ix1 - ix2);
	dy = float(iy1 - iy2);

	return sqrtf(dx * dx + dy * dy);
}

// DEFAULT_FONT
void DefaultFont_Startup();
void DefaultFont_Cleanup();
void DefaultFont_SetName(const char* c_szFontName);
CResource* DefaultFont_GetResource();
CResource* DefaultItalicFont_GetResource();
// END_OF_DEFAULT_FONT

void SetGuildSymbolPath(const char* c_szPathName);
const char* GetGuildSymbolFileName(DWORD dwGuildID);
BYTE SlotTypeToInvenType(BYTE bSlotType);
BYTE WindowTypeToSlotType(BYTE bWndType);
#if defined(ENABLE_DETAILS_UI)
WORD ApplyTypeToPointType(WORD wApplyType);
WORD PointTypeToApplyType(WORD wPointType);
#endif
#if defined(ENABLE_AURA_COSTUME_SYSTEM)
int* GetAuraRefineInfo(BYTE bLevel);
#endif
