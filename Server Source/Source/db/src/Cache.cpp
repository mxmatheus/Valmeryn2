#include "stdafx.h"
#include "Cache.h"

#include "QID.h"
#include "ClientManager.h"
#include "Main.h"

extern CPacketInfo g_item_info;
extern int g_iPlayerCacheFlushSeconds;
extern int g_iItemCacheFlushSeconds;
extern int g_test_server;
// MYSHOP_PRICE_LIST
extern int g_iItemPriceListTableCacheFlushSeconds;
// END_OF_MYSHOP_PRICE_LIST

extern int g_item_count;

CItemCache::CItemCache()
{
	m_expireTime = MIN(1800, g_iItemCacheFlushSeconds);
}

CItemCache::~CItemCache()
{
}

void CItemCache::Delete()
{
	if (m_data.vnum == 0)
		return;

	// char szQuery[QUERY_MAX_LEN];
	// szQuery[QUERY_MAX_LEN] = '\0';
	if (g_test_server)
		sys_log(0, "ItemCache::Delete : DELETE %u", m_data.id);

	m_data.vnum = 0;
	m_bNeedQuery = true;
	m_lastUpdateTime = time(0);
	OnFlush();

	// m_bNeedQuery = false;
	// m_lastUpdateTime = time(0) - m_expireTime;
}

void CItemCache::OnFlush()
{
	if (m_data.vnum == 0) // vnum
	{
		char szQuery[QUERY_MAX_LEN];
		snprintf(szQuery, sizeof(szQuery), "DELETE FROM item%s WHERE `id` = %u", GetTablePostfix(), m_data.id);
		CDBManager::instance().ReturnQuery(szQuery, QID_ITEM_DESTROY, 0, NULL);

		if (g_test_server)
			sys_log(0, "ItemCache::Flush : DELETE %u %s", m_data.id, szQuery);
	}
	else
	{
		long alSockets[ITEM_SOCKET_MAX_NUM];
		TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_MAX_NUM];
#if defined(__ITEM_APPLY_RANDOM__)
		TPlayerItemAttribute aApplyRandom[ITEM_APPLY_MAX_NUM];
		bool isApplyRandom = false;
#endif
#if defined(__ITEM_VALUE10__)
		long alMinMaxValue[ITEM_MIN_MAX_VALUE_MAX_NUM];
		bool isMinMaxValue = false;
#endif
		bool isSocket = false, isAttr = false;

		memset(&alSockets, 0, sizeof(long) * ITEM_SOCKET_MAX_NUM);
		memset(&aAttr, 0, sizeof(TPlayerItemAttribute) * ITEM_ATTRIBUTE_MAX_NUM);
#if defined(__ITEM_APPLY_RANDOM__)
		memset(&aApplyRandom, 0, sizeof(TPlayerItemAttribute) * ITEM_APPLY_MAX_NUM);
#endif
#if defined(__ITEM_VALUE10__)
		memset(&alMinMaxValue, 0, sizeof(long) * ITEM_MIN_MAX_VALUE_MAX_NUM);
#endif

		TPlayerItem* p = &m_data;

		if (memcmp(alSockets, p->alSockets, sizeof(long) * ITEM_SOCKET_MAX_NUM))
			isSocket = true;

		if (memcmp(aAttr, p->aAttr, sizeof(TPlayerItemAttribute) * ITEM_ATTRIBUTE_MAX_NUM))
			isAttr = true;

#if defined(__ITEM_APPLY_RANDOM__)
		if (memcmp(aApplyRandom, p->aApplyRandom, sizeof(TPlayerItemAttribute) * ITEM_APPLY_MAX_NUM))
			isApplyRandom = true;
#endif

#if defined(__ITEM_VALUE10__)
		if (memcmp(alMinMaxValue, p->alMinMaxValue, sizeof(long) * ITEM_MIN_MAX_VALUE_MAX_NUM))
			isMinMaxValue = true;
#endif

		char szColumns[QUERY_MAX_LEN];
		char szValues[QUERY_MAX_LEN];
		char szUpdate[QUERY_MAX_LEN];

		int iLen = snprintf(szColumns, sizeof(szColumns),
			"`id`, `owner_id`, `window`, `pos`, `count`, `vnum`"
#if defined(__SOUL_BIND_SYSTEM__)
			", `soulbind`"
#endif
#if defined(__CHANGE_LOOK_SYSTEM__)
			", `transmutation`"
#endif
#if defined(__REFINE_ELEMENT_SYSTEM__)
			", `refine_element`"
#endif
#if defined(__SET_ITEM__)
			", `setItem`"
#endif
		);

		int iValueLen = snprintf(szValues, sizeof(szValues),
			"%u, %u, %d, %d, %u, %u"
#if defined(__SOUL_BIND_SYSTEM__)
			", %ld"
#endif
#if defined(__CHANGE_LOOK_SYSTEM__)
			", %u"
#endif
#if defined(__REFINE_ELEMENT_SYSTEM__)
			", %u"
#endif
#if defined(__SET_ITEM__)
			", %d"
#endif
			, p->id, p->owner, p->window, p->pos, p->count, p->vnum
#if defined(__SOUL_BIND_SYSTEM__)
			, p->soulbind
#endif
#if defined(__CHANGE_LOOK_SYSTEM__)
			, p->dwTransmutationVnum
#endif
#if defined(__REFINE_ELEMENT_SYSTEM__)
			, p->dwRefineElement
#endif
#if defined(__SET_ITEM__)
			, p->set_value
#endif
		);

		int iUpdateLen = snprintf(szUpdate, sizeof(szUpdate),
			"`owner_id` = %u, `window` = %d, `pos` = %d, `count` = %u, `vnum` = %u"
#if defined(__SOUL_BIND_SYSTEM__)
			", `soulbind` = %ld"
#endif
#if defined(__CHANGE_LOOK_SYSTEM__)
			", `transmutation` = %u"
#endif
#if defined(__REFINE_ELEMENT_SYSTEM__)
			", `refine_element` = %u"
#endif
#if defined(__SET_ITEM__)
			", `setItem` = %d"
#endif
			, p->owner, p->window, p->pos, p->count, p->vnum
#if defined(__SOUL_BIND_SYSTEM__)
			, p->soulbind
#endif
#if defined(__CHANGE_LOOK_SYSTEM__)
			, p->dwTransmutationVnum
#endif
#if defined(__REFINE_ELEMENT_SYSTEM__)
			, p->dwRefineElement
#endif
#if defined(__SET_ITEM__)
			, p->set_value
#endif
		);

		if (isSocket)
		{
			iLen += snprintf(szColumns + iLen, sizeof(szColumns) - iLen,
				", `socket0`"
				", `socket1`"
				", `socket2`"
#if defined(__ITEM_SOCKET6__)
				", `socket3`"
				", `socket4`"
				", `socket5`"
#endif
			);
			iValueLen += snprintf(szValues + iValueLen, sizeof(szValues) - iValueLen,
				", %lu"
				", %lu"
				", %lu"
#if defined(__ITEM_SOCKET6__)
				", %lu"
				", %lu"
				", %lu"
#endif
				, p->alSockets[0]
				, p->alSockets[1]
				, p->alSockets[2]
#if defined(__ITEM_SOCKET6__)
				, p->alSockets[3]
				, p->alSockets[4]
				, p->alSockets[5]
#endif
			);
			iUpdateLen += snprintf(szUpdate + iUpdateLen, sizeof(szUpdate) - iUpdateLen,
				", `socket0` = %lu"
				", `socket1` = %lu"
				", `socket2` = %lu"
#if defined(__ITEM_SOCKET6__)
				", `socket3` = %lu"
				", `socket4` = %lu"
				", `socket5` = %lu"
#endif
				, p->alSockets[0]
				, p->alSockets[1]
				, p->alSockets[2]
#if defined(__ITEM_SOCKET6__)
				, p->alSockets[3]
				, p->alSockets[4]
				, p->alSockets[5]
#endif
			);
		}

#if defined(__ITEM_APPLY_RANDOM__)
		if (isApplyRandom)
		{
			iLen += snprintf(szColumns + iLen, sizeof(szColumns) - iLen,
				", `apply_type0`, `apply_value0`, `apply_path0`"
				", `apply_type1`, `apply_value1`, `apply_path1`"
				", `apply_type2`, `apply_value2`, `apply_path2`"
				", `apply_type3`, `apply_value3`, `apply_path3`"
			);

			iValueLen += snprintf(szValues + iValueLen, sizeof(szValues) - iValueLen,
				", %d, %d, %d"
				", %d, %d, %d"
				", %d, %d, %d"
				", %d, %d, %d"
				, p->aApplyRandom[0].wType, p->aApplyRandom[0].sValue, p->aApplyRandom[0].bPath
				, p->aApplyRandom[1].wType, p->aApplyRandom[1].sValue, p->aApplyRandom[1].bPath
				, p->aApplyRandom[2].wType, p->aApplyRandom[2].sValue, p->aApplyRandom[2].bPath
				, p->aApplyRandom[3].wType, p->aApplyRandom[3].sValue, p->aApplyRandom[3].bPath
			);

			iUpdateLen += snprintf(szUpdate + iUpdateLen, sizeof(szUpdate) - iUpdateLen,
				", `apply_type0` = %d, `apply_value0` = %d, `apply_path0` = %d"
				", `apply_type1` = %d, `apply_value1` = %d, `apply_path1` = %d"
				", `apply_type2` = %d, `apply_value2` = %d, `apply_path2` = %d"
				", `apply_type3` = %d, `apply_value3` = %d, `apply_path3` = %d"
				, p->aApplyRandom[0].wType, p->aApplyRandom[0].sValue, p->aApplyRandom[3].bPath
				, p->aApplyRandom[1].wType, p->aApplyRandom[1].sValue, p->aApplyRandom[3].bPath
				, p->aApplyRandom[2].wType, p->aApplyRandom[2].sValue, p->aApplyRandom[3].bPath
				, p->aApplyRandom[3].wType, p->aApplyRandom[3].sValue, p->aApplyRandom[3].bPath
			);
		}
#endif

		if (isAttr)
		{
			iLen += snprintf(szColumns + iLen, sizeof(szColumns) - iLen,
				", `attrtype0`, `attrvalue0`"
				", `attrtype1`, `attrvalue1`"
				", `attrtype2`, `attrvalue2`"
				", `attrtype3`, `attrvalue3`"
				", `attrtype4`, `attrvalue4`"
				", `attrtype5`, `attrvalue5`"
				", `attrtype6`, `attrvalue6`"
			);

			iValueLen += snprintf(szValues + iValueLen, sizeof(szValues) - iValueLen,
				", %d, %d"
				", %d, %d"
				", %d, %d"
				", %d, %d"
				", %d, %d"
				", %d, %d"
				", %d, %d"
				, p->aAttr[0].wType, p->aAttr[0].sValue
				, p->aAttr[1].wType, p->aAttr[1].sValue
				, p->aAttr[2].wType, p->aAttr[2].sValue
				, p->aAttr[3].wType, p->aAttr[3].sValue
				, p->aAttr[4].wType, p->aAttr[4].sValue
				, p->aAttr[5].wType, p->aAttr[5].sValue
				, p->aAttr[6].wType, p->aAttr[6].sValue
			);

			iUpdateLen += snprintf(szUpdate + iUpdateLen, sizeof(szUpdate) - iUpdateLen,
				", `attrtype0` = %d, `attrvalue0` = %d"
				", `attrtype1` = %d, `attrvalue1` = %d"
				", `attrtype2` = %d, `attrvalue2` = %d"
				", `attrtype3` = %d, `attrvalue3` = %d"
				", `attrtype4` = %d, `attrvalue4` = %d"
				", `attrtype5` = %d, `attrvalue5` = %d"
				", `attrtype6` = %d, `attrvalue6` = %d"
				, p->aAttr[0].wType, p->aAttr[0].sValue
				, p->aAttr[1].wType, p->aAttr[1].sValue
				, p->aAttr[2].wType, p->aAttr[2].sValue
				, p->aAttr[3].wType, p->aAttr[3].sValue
				, p->aAttr[4].wType, p->aAttr[4].sValue
				, p->aAttr[5].wType, p->aAttr[5].sValue
				, p->aAttr[6].wType, p->aAttr[6].sValue
			);
		}

#if defined(__ITEM_VALUE10__)
		if (isMinMaxValue)
		{
			iLen += snprintf(szColumns + iLen, sizeof(szColumns) - iLen,
				", `magic_value_min`, `magic_value_max`, `attack_value_min`"
				", `attack_value_max`, `unused_value_min`, `unused_value_max`"
			);

			iValueLen += snprintf(szValues + iValueLen, sizeof(szValues) - iValueLen,
				", %lu, %lu, %lu"
				", %lu, %lu, %lu"
				, p->alMinMaxValue[0], p->alMinMaxValue[1], p->alMinMaxValue[2]
				, p->alMinMaxValue[3], p->alMinMaxValue[4], p->alMinMaxValue[5]
			);

			iUpdateLen += snprintf(szUpdate + iUpdateLen, sizeof(szUpdate) - iUpdateLen,
				", `magic_value_min` = %lu, `magic_value_max` = %lu, `attack_value_min` = %lu"
				", `attack_value_max` = %lu, `unused_value_min` = %lu, `unused_value_max` = %lu"
				, p->alMinMaxValue[0], p->alMinMaxValue[1], p->alMinMaxValue[2]
				, p->alMinMaxValue[3], p->alMinMaxValue[4], p->alMinMaxValue[5]
			);
		}
#endif

#if defined(__GROWTH_PET_SYSTEM__)
		const TItemTable* item_table = CClientManager::Instance().GetItemTableByVnum(m_data.vnum);
		if (item_table && item_table->bType == ITEM_PET && ((item_table->bSubType == PET_UPBRINGING) || (item_table->bSubType == PET_BAG)))
			//if (item_table)
		{
			if (p->aPetInfo.pet_id)
			{
				char szGrowthPetQuery[QUERY_MAX_LEN], szGrowthPetColumns[QUERY_MAX_LEN], szGrowthPetValues[QUERY_MAX_LEN];

				snprintf(szGrowthPetColumns, sizeof(szGrowthPetColumns),
					"id, pet_vnum, pet_nick, pet_level, evol_level, pet_type, pet_hp, pet_def, pet_sp, "
					"pet_duration, pet_birthday, exp_monster, exp_item, skill_count, "
					"pet_skill1, pet_skill_level1, pet_skill_spec1, pet_skill_cool1, "
					"pet_skill2, pet_skill_level2, pet_skill_spec2, pet_skill_cool2, "
					"pet_skill3, pet_skill_level3, pet_skill_spec3, pet_skill_cool3");

				snprintf(szGrowthPetValues, sizeof(szGrowthPetValues),
					"%d, %d, '%s', %d, %d, %d, %.1f, %.1f, %.1f, %d, %d, %d, %d, %d, "
					"%d, %d, %.1f, %d, %d, %d, %.1f, %d, %d, %d, %.1f, %d",
					p->aPetInfo.pet_id, p->aPetInfo.pet_vnum, p->aPetInfo.pet_nick, p->aPetInfo.pet_level, p->aPetInfo.evol_level, p->aPetInfo.pet_type,
					p->aPetInfo.pet_hp, p->aPetInfo.pet_def, p->aPetInfo.pet_sp, p->aPetInfo.pet_max_time,
					p->aPetInfo.pet_birthday, p->aPetInfo.exp_monster, p->aPetInfo.exp_item, p->aPetInfo.skill_count,
					p->aPetInfo.skill_vnum[0], p->aPetInfo.skill_level[0], p->aPetInfo.skill_spec[0], p->aPetInfo.skill_cool[0],
					p->aPetInfo.skill_vnum[1], p->aPetInfo.skill_level[1], p->aPetInfo.skill_spec[1], p->aPetInfo.skill_cool[1],
					p->aPetInfo.skill_vnum[2], p->aPetInfo.skill_level[2], p->aPetInfo.skill_spec[2], p->aPetInfo.skill_cool[2]
				);

				snprintf(szGrowthPetQuery, sizeof(szGrowthPetQuery),
					"REPLACE INTO pet%s (%s) VALUES(%s);", GetTablePostfix(), szGrowthPetColumns, szGrowthPetValues);

				// sys_err("Cache: |%s|", szGrowthPetQuery);
				// sys_err("Cache type: |%d|", item_table->bType);
				// sys_err("Cache subtype: |%d|", item_table->bSubType);

				CDBManager::Instance().ReturnQuery(szGrowthPetQuery, QID_ITEM_SAVE, 0, nullptr);
			}
		}
#endif

		char szItemQuery[QUERY_MAX_LEN + QUERY_MAX_LEN];
		snprintf(szItemQuery, sizeof(szItemQuery), "REPLACE INTO item%s (%s) VALUES(%s)", GetTablePostfix(), szColumns, szValues);

		if (g_test_server)
			sys_log(0, "ItemCache::Flush :REPLACE (%s)", szItemQuery);

		CDBManager::instance().ReturnQuery(szItemQuery, QID_ITEM_SAVE, 0, NULL);

		// g_item_info.Add(p->vnum);
		++g_item_count;
	}

	m_bNeedQuery = false;
}

//
// CPlayerTableCache
//
CPlayerTableCache::CPlayerTableCache()
{
	m_expireTime = MIN(1800, g_iPlayerCacheFlushSeconds);
}

CPlayerTableCache::~CPlayerTableCache()
{
}

void CPlayerTableCache::OnFlush()
{
	if (g_test_server)
		sys_log(0, "PlayerTableCache::Flush : %s", m_data.name);

	char szQuery[QUERY_MAX_LEN];
	CreatePlayerSaveQuery(szQuery, sizeof(szQuery), &m_data);
	CDBManager::instance().ReturnQuery(szQuery, QID_PLAYER_SAVE, 0, NULL);
}

// MYSHOP_PRICE_LIST
//
// CItemPriceListTableCache class implementation
//

const int CItemPriceListTableCache::s_nMinFlushSec = 1800;

CItemPriceListTableCache::CItemPriceListTableCache()
{
	m_expireTime = MIN(s_nMinFlushSec, g_iItemPriceListTableCacheFlushSeconds);
}

CItemPriceListTableCache::~CItemPriceListTableCache()
{
}

void CItemPriceListTableCache::UpdateList(const TItemPriceListTable* pUpdateList)
{
	std::vector<TItemPriceInfo> tmpvec;

	for (uint idx = 0; idx < m_data.byCount; ++idx)
	{
		const TItemPriceInfo* pos = pUpdateList->aPriceInfo;
		for (; pos != pUpdateList->aPriceInfo + pUpdateList->byCount && m_data.aPriceInfo[idx].dwVnum != pos->dwVnum; ++pos);

		if (pos == pUpdateList->aPriceInfo + pUpdateList->byCount)
			tmpvec.push_back(m_data.aPriceInfo[idx]);
	}

	if (pUpdateList->byCount > SHOP_PRICELIST_MAX_NUM)
	{
		sys_err("Count overflow!");
		return;
	}

	m_data.byCount = pUpdateList->byCount;

	thecore_memcpy(m_data.aPriceInfo, pUpdateList->aPriceInfo, sizeof(TItemPriceInfo) * pUpdateList->byCount);

	int nDeletedNum;

	if (pUpdateList->byCount < SHOP_PRICELIST_MAX_NUM)
	{
		size_t sizeAddOldDataSize = SHOP_PRICELIST_MAX_NUM - pUpdateList->byCount;

		if (tmpvec.size() < sizeAddOldDataSize)
			sizeAddOldDataSize = tmpvec.size();

		thecore_memcpy(m_data.aPriceInfo + pUpdateList->byCount, &tmpvec[0], sizeof(TItemPriceInfo) * sizeAddOldDataSize);
		m_data.byCount += static_cast<BYTE>(sizeAddOldDataSize);

		nDeletedNum = static_cast<int>(tmpvec.size() - sizeAddOldDataSize);
	}
	else
		nDeletedNum = tmpvec.size();

	m_bNeedQuery = true;

	sys_log(0, "ItemPriceListTableCache::UpdateList : OwnerID[%u] Update [%u] Items, Delete [%u] Items, Total [%u] Items",
		m_data.dwOwnerID, pUpdateList->byCount, nDeletedNum, m_data.byCount);
}

void CItemPriceListTableCache::OnFlush()
{
	char szQuery[QUERY_MAX_LEN];

	snprintf(szQuery, sizeof(szQuery), "DELETE FROM myshop_pricelist%s WHERE `owner_id` = %u", GetTablePostfix(), m_data.dwOwnerID);
	CDBManager::instance().ReturnQuery(szQuery, QID_ITEMPRICE_DESTROY, 0, NULL);

	for (int idx = 0; idx < m_data.byCount; ++idx)
	{
		snprintf(szQuery, sizeof(szQuery), "REPLACE myshop_pricelist%s (`owner_id`, `item_vnum`, `price`) VALUES(%u, %u, %u)",
			GetTablePostfix(), m_data.dwOwnerID, m_data.aPriceInfo[idx].dwVnum, m_data.aPriceInfo[idx].dwPrice);
		CDBManager::instance().ReturnQuery(szQuery, QID_ITEMPRICE_SAVE, 0, NULL);
	}

	sys_log(0, "ItemPriceListTableCache::Flush : OwnerID[%u] Update [%u]Items", m_data.dwOwnerID, m_data.byCount);

	m_bNeedQuery = false;
}
// END_OF_MYSHOP_PRICE_LIST

#if defined(__PREMIUM_PRIVATE_SHOP__)
CPrivateShopCache::CPrivateShopCache()
{
	m_expireTime = MIN(1800, g_iItemCacheFlushSeconds);
}

CPrivateShopCache::~CPrivateShopCache()
{
}

void CPrivateShopCache::Delete()
{
	if (m_data.dwVnum == 0)
		return;

	if (g_test_server)
		sys_log(0, "CPrivateShopCache::Delete : DELETE %u", m_data.dwOwner);

	m_data.dwVnum = 0;
	m_bNeedQuery = true;
	m_lastUpdateTime = time(0);
	OnFlush();
}

void CPrivateShopCache::OnFlush()
{
	char szQuery[1024];

	if (m_data.dwVnum == 0)
	{
		snprintf(szQuery, sizeof(szQuery), "DELETE FROM private_shop%s WHERE owner_id = %u", GetTablePostfix(), m_data.dwOwner);
		CDBManager::instance().ReturnQuery(szQuery, QID_PRIVATE_SHOP_DELETE, 0, NULL);

		if (g_test_server)
			sys_log(0, "CPrivateShopCache::Flush : DELETE %u %s", m_data.dwOwner, szQuery);
	}
	else
	{
		char szEscapedTitle[TITLE_MAX_LEN * 2 + 1] { 0 };
		CDBManager::instance().EscapeString(szEscapedTitle, m_data.szTitle, strlen(m_data.szTitle));

		size_t queryLen;
		queryLen = snprintf(szQuery, sizeof(szQuery),
			"REPLACE INTO private_shop%s SET "
			"owner_id = %u, "
			"owner_name = '%s', "
			"state = %u, "
			"title = '%s', "
			"title_type = %u, "
			"vnum = %u, "
			"x = %ld, "
			"y = %ld, "
			"map_index = %lu, "
			"channel = %u, "
			"port = %u, "
			"gold = %lld, "
			"cheque = %u, "
			"page_count = %u, "
			"premium_time = %u ",

			GetTablePostfix(),
			m_data.dwOwner,
			m_data.szOwnerName,
			m_data.bState,
			szEscapedTitle,
			m_data.bTitleType,
			m_data.dwVnum,
			m_data.lX,
			m_data.lY,
			m_data.lMapIndex,
			m_data.bChannel,
			m_data.wPort,
			m_data.llGold,
			m_data.dwCheque,
			m_data.bPageCount,
			m_data.tPremiumTime
		);

		CDBManager::instance().ReturnQuery(szQuery, QID_PRIVATE_SHOP_SAVE, 0, NULL);
		m_bNeedQuery = false;
	}
}

CPrivateShopItemCache::CPrivateShopItemCache()
{
	m_expireTime = MIN(1800, g_iItemCacheFlushSeconds);
}

CPrivateShopItemCache::~CPrivateShopItemCache()
{
}

void CPrivateShopItemCache::Delete()
{
	if (m_data.dwVnum == 0)
		return;

	if (g_test_server)
		sys_log(0, "CPrivateShopItemCache::Delete : DELETE %u", m_data.dwOwner);

	m_data.dwVnum = 0;
	m_bNeedQuery = true;
	m_lastUpdateTime = time(0);
	OnFlush();
}

void CPrivateShopItemCache::OnFlush()
{
	if (m_data.dwVnum == 0)
	{
		char szQuery[QUERY_MAX_LEN];
		snprintf(szQuery, sizeof(szQuery), "DELETE FROM private_shop_item%s WHERE id = %u", GetTablePostfix(), m_data.dwID);
		CDBManager::instance().ReturnQuery(szQuery, QID_PRIVATE_SHOP_ITEM_DELETE, 0, NULL);

		if (g_test_server)
			sys_log(0, "CPrivateShopItemCache::Flush : DELETE %u %s", m_data.dwOwner, szQuery);
	}
	else
	{
		long alSockets[ITEM_SOCKET_MAX_NUM];
		TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_MAX_NUM];
#if defined(__ITEM_APPLY_RANDOM__)
		TPlayerItemAttribute aApplyRandom[ITEM_APPLY_MAX_NUM];
		bool isApplyRandom = false;
#endif
#if defined(__ITEM_VALUE10__)
		long alMinMaxValue[ITEM_MIN_MAX_VALUE_MAX_NUM];
		bool isMinMaxValue = false;
#endif
		bool isSocket = false, isAttr = false;

		memset(&alSockets, 0, sizeof(long) * ITEM_SOCKET_MAX_NUM);
		memset(&aAttr, 0, sizeof(TPlayerItemAttribute) * ITEM_ATTRIBUTE_MAX_NUM);
#if defined(__ITEM_APPLY_RANDOM__)
		memset(&aApplyRandom, 0, sizeof(TPlayerItemAttribute) * ITEM_APPLY_MAX_NUM);
#endif
#if defined(__ITEM_VALUE10__)
		memset(&alMinMaxValue, 0, sizeof(long) * ITEM_MIN_MAX_VALUE_MAX_NUM);
#endif

		TPlayerPrivateShopItem* p = &m_data;

		if (memcmp(alSockets, p->alSockets, sizeof(long) * ITEM_SOCKET_MAX_NUM))
			isSocket = true;

		if (memcmp(aAttr, p->aAttr, sizeof(TPlayerItemAttribute) * ITEM_ATTRIBUTE_MAX_NUM))
			isAttr = true;

#if defined(__ITEM_APPLY_RANDOM__)
		if (memcmp(aApplyRandom, p->aApplyRandom, sizeof(TPlayerItemAttribute) * ITEM_APPLY_MAX_NUM))
			isApplyRandom = true;
#endif

#if defined(__ITEM_VALUE10__)
		if (memcmp(alMinMaxValue, p->alMinMaxValue, sizeof(long) * ITEM_MIN_MAX_VALUE_MAX_NUM))
			isMinMaxValue = true;
#endif

		char szColumns[QUERY_MAX_LEN];
		char szValues[QUERY_MAX_LEN];

		int iLen = snprintf(szColumns, sizeof(szColumns), 
			"id, owner_id, pos, count, vnum, gold, cheque, checkin"
#if defined(__CHANGE_LOOK_SYSTEM__)
			", transmutation"
#endif
#if defined(__REFINE_ELEMENT_SYSTEM__)
			", refine_element"
#endif
#if defined(__SET_ITEM__)
			", setItem"
#endif
		);

		int iValueLen = snprintf(szValues, sizeof(szValues), 
			"%u, %u, %u, %u, %u, %lld, %u, %u"
#if defined(__CHANGE_LOOK_SYSTEM__)
			", %u"
#endif
#if defined(__REFINE_ELEMENT_SYSTEM__)
			", %u"
#endif
#if defined(__SET_ITEM__)
			", %d"
#endif
			, p->dwID, p->dwOwner, p->wPos, p->dwCount, p->dwVnum, p->TPrice.llGold, p->TPrice.dwCheque, p->tCheckin
#if defined(__CHANGE_LOOK_SYSTEM__)
			, p->dwTransmutationVnum
#endif
#if defined(__REFINE_ELEMENT_SYSTEM__)
			, p->dwRefineElement
#endif
#if defined(__SET_ITEM__)
			, p->set_value
#endif
		);

		if (isSocket)
		{
			iLen += snprintf(szColumns + iLen, sizeof(szColumns) - iLen,
				", socket0"
				", socket1"
				", socket2"
#if defined(__ITEM_SOCKET6__)
				", socket3"
				", socket4"
				", socket5"
#endif
			);
			iValueLen += snprintf(szValues + iValueLen, sizeof(szValues) - iValueLen,
				", %lu"
				", %lu"
				", %lu"
#if defined(__ITEM_SOCKET6__)
				", %lu"
				", %lu"
				", %lu"
#endif
				, p->alSockets[0]
				, p->alSockets[1]
				, p->alSockets[2]
#if defined(__ITEM_SOCKET6__)
				, p->alSockets[3]
				, p->alSockets[4]
				, p->alSockets[5]
#endif
			);
		}

#if defined(__ITEM_APPLY_RANDOM__)
		if (isApplyRandom)
		{
			iLen += snprintf(szColumns + iLen, sizeof(szColumns) - iLen,
				", apply_type0, apply_value0, apply_path0"
				", apply_type1, apply_value1, apply_path1"
				", apply_type2, apply_value2, apply_path2"
				", apply_type3, apply_value3, apply_path3"
			);

			iValueLen += snprintf(szValues + iValueLen, sizeof(szValues) - iValueLen,
				", %d, %d, %d"
				", %d, %d, %d"
				", %d, %d, %d"
				", %d, %d, %d"
				, p->aApplyRandom[0].wType, p->aApplyRandom[0].sValue, p->aApplyRandom[0].bPath
				, p->aApplyRandom[1].wType, p->aApplyRandom[1].sValue, p->aApplyRandom[1].bPath
				, p->aApplyRandom[2].wType, p->aApplyRandom[2].sValue, p->aApplyRandom[2].bPath
				, p->aApplyRandom[3].wType, p->aApplyRandom[3].sValue, p->aApplyRandom[3].bPath
			);
		}
#endif

		if (isAttr)
		{
			iLen += snprintf(szColumns + iLen, sizeof(szColumns) - iLen,
				", attrtype0, attrvalue0"
				", attrtype1, attrvalue1"
				", attrtype2, attrvalue2"
				", attrtype3, attrvalue3"
				", attrtype4, attrvalue4"
				", attrtype5, attrvalue5"
				", attrtype6, attrvalue6"
			);

			iValueLen += snprintf(szValues + iValueLen, sizeof(szValues) - iValueLen,
				", %d, %d"
				", %d, %d"
				", %d, %d"
				", %d, %d"
				", %d, %d"
				", %d, %d"
				", %d, %d"
				, p->aAttr[0].wType, p->aAttr[0].sValue
				, p->aAttr[1].wType, p->aAttr[1].sValue
				, p->aAttr[2].wType, p->aAttr[2].sValue
				, p->aAttr[3].wType, p->aAttr[3].sValue
				, p->aAttr[4].wType, p->aAttr[4].sValue
				, p->aAttr[5].wType, p->aAttr[5].sValue
				, p->aAttr[6].wType, p->aAttr[6].sValue
			);
		}

#if defined(__ITEM_VALUE10__)
		if (isMinMaxValue)
		{
			iLen += snprintf(szColumns + iLen, sizeof(szColumns) - iLen,
				", magic_value_min, magic_value_max, attack_value_min"
				", attack_value_max, unused_value_min, unused_value_max"
			);

			iValueLen += snprintf(szValues + iValueLen, sizeof(szValues) - iValueLen,
				", %lu, %lu, %lu"
				", %lu, %lu, %lu"
				, p->alMinMaxValue[0], p->alMinMaxValue[1], p->alMinMaxValue[2]
				, p->alMinMaxValue[3], p->alMinMaxValue[4], p->alMinMaxValue[5]
			);
		}
#endif

		char szItemQuery[QUERY_MAX_LEN + QUERY_MAX_LEN];
		snprintf(szItemQuery, sizeof(szItemQuery), "REPLACE INTO private_shop_item%s (%s) VALUES(%s)", GetTablePostfix(), szColumns, szValues);

		if (g_test_server)
			sys_log(0, "ItemCache::Flush :REPLACE  (%s)", szItemQuery);

		CDBManager::instance().ReturnQuery(szItemQuery, QID_PRIVATE_SHOP_ITEM_SAVE, 0, NULL);
		m_bNeedQuery = false;
	}
}
#endif