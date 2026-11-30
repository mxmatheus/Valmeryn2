#pragma once
#include "stdafx.h"
#include "ClientManager.h"
#include "Main.h"

static const char* GetPrivateShopQuery(DWORD dwOwner)
{
	static char szQuery[QUERY_MAX_LEN]{};
	snprintf(szQuery, sizeof(szQuery),
		"SELECT owner_id, owner_name, state+0, title, title_type, vnum, x, y, "
		"map_index, channel, port, gold, cheque, page_count, premium_time "
		"FROM private_shop%s "
		"WHERE owner_id = %u ",
		GetTablePostfix(), dwOwner);

	return szQuery;
}

static const char* GetPrivateShopItemQuery(DWORD dwOwner)
{
	static char szQuery[QUERY_MAX_LEN] {};
	snprintf(szQuery, sizeof(szQuery),
		"SELECT id, pos, count, vnum, gold, cheque, checkin, "
#if defined(__CHANGE_LOOK_SYSTEM__)
        "transmutation, "
#endif
#if defined(__REFINE_ELEMENT_SYSTEM__)
        "refine_element, "
#endif
#if defined(__SET_ITEM__)
        "setItem, "
#endif
		"socket0, "
		"socket1, "
		"socket2, "
#if defined(__ITEM_SOCKET6__)
        "socket3, "
		"socket4, "
		"socket5, "
#endif
#if defined(__ITEM_APPLY_RANDOM__)
        "apply_type0, apply_value0, apply_path0, "
        "apply_type1, apply_value1, apply_path1, "
        "apply_type2, apply_value2, apply_path2, "
        "apply_type3, apply_value3, apply_path3, "
#endif
		"attrtype0, attrvalue0, "
		"attrtype1, attrvalue1, "
		"attrtype2, attrvalue2, "
		"attrtype3, attrvalue3, "
		"attrtype4, attrvalue4, "
		"attrtype5, attrvalue5, "
		"attrtype6, attrvalue6, "
#if defined(__ITEM_VALUE10__)
		"magic_value_min, magic_value_max, attack_value_min, "
		"attack_value_max, unused_value_min, unused_value_max "
#endif
        "FROM private_shop_item%s WHERE owner_id = %d",
		GetTablePostfix(), dwOwner);

	return szQuery;
}

inline bool CreatePrivateShopTableFromRes(MYSQL_RES* pRes, TPrivateShop& rTable)
{
	if (!pRes)
		return false;

	auto iRow = mysql_num_rows(pRes);
	if (iRow <= 0)
		return false;

	MYSQL_ROW row = mysql_fetch_row(pRes);
	int col = 0;

	str_to_number(rTable.dwOwner, row[col++]);
	strlcpy(rTable.szOwnerName, row[col++], sizeof(rTable.szOwnerName));
	str_to_number(rTable.bState, row[col++]);
	strlcpy(rTable.szTitle, row[col++], sizeof(rTable.szTitle));
	str_to_number(rTable.bTitleType, row[col++]);
	str_to_number(rTable.dwVnum, row[col++]);
	str_to_number(rTable.lX, row[col++]);
	str_to_number(rTable.lY, row[col++]);
	str_to_number(rTable.lMapIndex, row[col++]);
	str_to_number(rTable.bChannel, row[col++]);
	str_to_number(rTable.wPort, row[col++]);
	str_to_number(rTable.llGold, row[col++]);
	str_to_number(rTable.dwCheque, row[col++]);
	str_to_number(rTable.bPageCount, row[col++]);
	str_to_number(rTable.tPremiumTime, row[col++]);

	return true;
}

inline bool CreatePrivateShopItemTableFromRes(MYSQL_RES* pRes, std::vector<TPlayerPrivateShopItem>* pVec, DWORD dwPID)
{
	if (!pRes)
	{
		pVec->clear();
		return false;
	}

	auto iRow = mysql_num_rows(pRes);
	if (iRow <= 0)
	{
		pVec->clear();
		return false;
	}

	pVec->resize(iRow);

	for (int i = 0; i < iRow; ++i)
	{
		MYSQL_ROW row = mysql_fetch_row(pRes);
		TPlayerPrivateShopItem& item = pVec->at(i);

		int cur = 0;

		str_to_number(item.dwID, row[cur++]);
		str_to_number(item.wPos, row[cur++]);
		str_to_number(item.dwCount, row[cur++]);
		str_to_number(item.dwVnum, row[cur++]);
		str_to_number(item.TPrice.llGold, row[cur++]);
		str_to_number(item.TPrice.dwCheque, row[cur++]);
		str_to_number(item.tCheckin, row[cur++]);
#if defined(__CHANGE_LOOK_SYSTEM__)
        str_to_number(item.dwTransmutationVnum, row[cur++]);
#endif
#if defined(__REFINE_ELEMENT_SYSTEM__)
        str_to_number(item.dwRefineElement, row[cur++]);
#endif
#if defined(__SET_ITEM__)
		str_to_number(item.set_value, row[cur++]);
#endif
		str_to_number(item.alSockets[0], row[cur++]);
		str_to_number(item.alSockets[1], row[cur++]);
		str_to_number(item.alSockets[2], row[cur++]);
#if defined(__ITEM_SOCKET6__)
		str_to_number(item.alSockets[3], row[cur++]);
		str_to_number(item.alSockets[4], row[cur++]);
		str_to_number(item.alSockets[5], row[cur++]);
#endif

#if defined(__ITEM_APPLY_RANDOM__)
        for (int j = 0; j < ITEM_APPLY_MAX_NUM; j++)
        {
            str_to_number(item.aApplyRandom[j].wType, row[cur++]);
            str_to_number(item.aApplyRandom[j].sValue, row[cur++]);
            str_to_number(item.aApplyRandom[j].bPath, row[cur++]);
        }
#endif

		for (int j = 0; j < ITEM_ATTRIBUTE_MAX_NUM; j++)
		{
			str_to_number(item.aAttr[j].wType, row[cur++]);
			str_to_number(item.aAttr[j].sValue, row[cur++]);
		}

#if defined(__ITEM_VALUE10__)
		for (int j = 0; j < ITEM_MIN_MAX_VALUE_MAX_NUM; j++)
		{
			str_to_number(item.alMinMaxValue[j], row[cur++]);
		}
#endif

		item.dwOwner = dwPID;
	}

	return true;
}

/* TPlayerItem -> TPlayerPrivateShopItem */
inline void CopyItemData(const TPlayerPrivateShopItem& rSourceTable, TPlayerItem rTargetTable)
{
	rTargetTable.id = rSourceTable.dwID;
	rTargetTable.pos = rSourceTable.wPos;
	rTargetTable.count = rSourceTable.dwCount;
	rTargetTable.vnum = rSourceTable.dwVnum;
	rTargetTable.owner = rSourceTable.dwOwner;
#if defined(__CHANGE_LOOK_SYSTEM__)
    rTargetTable.dwTransmutationVnum = rSourceTable.dwTransmutationVnum;
#endif
#if defined(__REFINE_ELEMENT_SYSTEM__)
    rTargetTable.dwRefineElement = rSourceTable.dwRefineElement;
#endif
#if defined(__SET_ITEM__)
	rTargetTable.set_value = rSourceTable.set_value;
#endif
	thecore_memcpy(rTargetTable.alSockets, rSourceTable.alSockets, sizeof(rTargetTable.alSockets));
#if defined(__ITEM_APPLY_RANDOM__)
    thecore_memcpy(rTargetTable.aApplyRandom, rSourceTable.aApplyRandom, sizeof(rTargetTable.aApplyRandom));
#endif
	thecore_memcpy(rTargetTable.aAttr, rSourceTable.aAttr, sizeof(rTargetTable.aAttr));
#if defined(__ITEM_VALUE10__)
    thecore_memcpy(rTargetTable.alMinMaxValue, rSourceTable.alMinMaxValue, sizeof(rTargetTable.alMinMaxValue));
#endif
}