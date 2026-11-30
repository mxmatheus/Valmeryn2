#pragma once

#include "../UserInterface/Locale_inc.h"

#include "ItemData.h"
#include "DragonSoulTable.h"

#include <unordered_map>

#if defined(ENABLE_PREMIUM_PRIVATE_SHOP)
#	include <map>
#endif

class CItemManager : public CSingleton<CItemManager>
{
public:
	enum EItemDescCol
	{
		ITEMDESC_COL_VNUM,
		ITEMDESC_COL_NAME,
		ITEMDESC_COL_DESC,
		ITEMDESC_COL_SUMM,
		ITEMDESC_COL_NUM,
	};

#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
	enum EItemScaleCol
	{
		ITEMSCALE_COL_VNUM,
		ITEMSCALE_COL_JOB,
		ITEMSCALE_COL_SEX,
		ITEMSCALE_COL_SCALE_X,
		ITEMSCALE_COL_SCALE_Y,
		ITEMSCALE_COL_SCALE_Z,
		ITEMSCALE_COL_PARTICLE_SCALE,
	};
#endif

#if defined(ENABLE_AURA_COSTUME_SYSTEM)
	enum EAuraScaleCol
	{
		AURA_SCALE_COL_VNUM,
		AURA_SCALE_COL_JOB,
		AURA_SCALE_COL_SEX,
		AURA_SCALE_COL_MESH_SCALE_X,
		AURA_SCALE_COL_MESH_SCALE_Y,
		AURA_SCALE_COL_MESH_SCALE_Z,
		AURA_SCALE_COL_PARTICLE_SCALE,
		AURA_SCALE_COL_NUM,
	};
#endif

public:
	typedef std::map<DWORD, CItemData*> TItemMap;
	typedef std::map<std::string, CItemData*> TItemNameMap;

public:
	CItemManager();
	virtual ~CItemManager();

	void Destroy();

	BOOL SelectItemData(DWORD dwIndex);
	CItemData * GetSelectedItemDataPointer();

	BOOL GetItemDataPointer(DWORD dwItemID, CItemData ** ppItemData);
	const TItemMap& GetItems() const { return m_ItemMap; }

#if defined(ENABLE_PREMIUM_PRIVATE_SHOP)
	bool GetItemByName(const char* c_szInput, CItemData** ppItemData);
	void GetItemListByName(const char* c_szInput, std::vector<std::pair<DWORD, std::string>>& r_vec_itemName);
#endif

	/////
	bool LoadItemDesc(const char* c_szFileName);
	bool LoadItemList(const char* c_szFileName);
	bool LoadItemTable(const char* c_szFileName);
	CItemData * MakeItemData(DWORD dwIndex);
#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
	bool LoadItemScale(const char* c_szFileName);
#endif
#if defined(ENABLE_AURA_COSTUME_SYSTEM)
	bool LoadAuraScale(const char* c_szFileName);
#endif

protected:
	TItemMap m_ItemMap;
	std::vector<CItemData*>  m_vec_ItemRange;
	CItemData* m_pSelectedItemData;
#if defined(ENABLE_PREMIUM_PRIVATE_SHOP)
	std::multimap<std::string, CItemData*>	m_NameItemMap;
#endif

public:
	bool LoadDragonSoulTable(const char* c_szFileName);
	float GetDSSetWeight(BYTE bDSType, BYTE bDSGrade) const;
	int GetDSBasicApplyCount(BYTE bDSType, BYTE bDSGrade) const;
	int GetDSBasicApplyValue(BYTE bDSType, WORD wApplyType) const;
	int GetDSAdditionalApplyValue(BYTE bDSType, WORD wApplyType) const;

protected:
	CDragonSoulTable * m_pDSTable;
};
