#include "stdafx.h"
#include "PythonExchange.h"

void CPythonExchange::SetSelfName(const char* name)
{
	strncpy(m_self.name, name, CHARACTER_NAME_MAX_LEN);
}

void CPythonExchange::SetTargetName(const char* name)
{
	strncpy(m_victim.name, name, CHARACTER_NAME_MAX_LEN);
}

char* CPythonExchange::GetNameFromSelf()
{
	return m_self.name;
}

char* CPythonExchange::GetNameFromTarget()
{
	return m_victim.name;
}

void CPythonExchange::SetLevelToTarget(int level)
{
	m_victim.level = level;
}

int CPythonExchange::GetLevelFromTarget()
{
	return m_victim.level;
}

void CPythonExchange::SetElkToTarget(DWORD elk)
{
	m_victim.elk = elk;
}

void CPythonExchange::SetElkToSelf(DWORD elk)
{
	m_self.elk = elk;
}

DWORD CPythonExchange::GetElkFromTarget()
{
	return m_victim.elk;
}

DWORD CPythonExchange::GetElkFromSelf()
{
	return m_self.elk;
}

#if defined(ENABLE_CHEQUE_SYSTEM)
void CPythonExchange::SetChequeToTarget(DWORD cheque)
{
	m_victim.cheque = cheque;
}

void CPythonExchange::SetChequeToSelf(DWORD cheque)
{
	m_self.cheque = cheque;
}

DWORD CPythonExchange::GetChequeFromTarget()
{
	return m_victim.cheque;
}

DWORD CPythonExchange::GetChequeFromSelf()
{
	return m_self.cheque;
}
#endif

#if defined(ENABLE_SET_ITEM)
void CPythonExchange::SetItemSetValue(int iPos, uint8_t bSetItem, bool bSelf)
{
	if (iPos >= EXCHANGE_ITEM_MAX_NUM)
		return;

	if (bSelf)
		m_self.set_value[iPos] = bSetItem;
	else
		m_victim.set_value[iPos] = bSetItem;
}

uint32_t CPythonExchange::GetItemSetValueFromTarget(uint8_t pos)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return 0;

	return m_victim.set_value[pos];
}

uint32_t CPythonExchange::GetItemSetValueFromSelf(uint8_t pos)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return 0;

	return m_self.set_value[pos];
}
#endif

#ifdef ENABLE_NEW_EXCHANGE_WINDOW
void CPythonExchange::SetSelfRace(DWORD race)
{
	m_self.race = race;
}
void CPythonExchange::SetTargetRace(DWORD race)
{
	m_victim.race = race;
}
DWORD CPythonExchange::GetRaceFromSelf()
{
	return m_self.race;
}
DWORD CPythonExchange::GetRaceFromTarget()
{
	return m_victim.race;
}
void CPythonExchange::SetSelfLevel(DWORD level)
{
	m_self.level = level;
}
void CPythonExchange::SetTargetLevel(DWORD level)
{
	m_victim.level = level;
}
DWORD CPythonExchange::GetLevelFromSelf()
{
	return m_self.level;
}
#endif

void CPythonExchange::SetItemToTarget(DWORD pos, DWORD vnum, WORD count)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return;

	m_victim.item_vnum[pos] = vnum;
	m_victim.item_count[pos] = count;
}

void CPythonExchange::SetItemToSelf(DWORD pos, DWORD vnum, WORD count)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return;

	m_self.item_vnum[pos] = vnum;
	m_self.item_count[pos] = count;
}

void CPythonExchange::SetItemMetinSocketToTarget(int pos, int imetinpos, DWORD vnum)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return;

	m_victim.item_metin[pos][imetinpos] = vnum;
}

void CPythonExchange::SetItemMetinSocketToSelf(int pos, int imetinpos, DWORD vnum)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return;

	m_self.item_metin[pos][imetinpos] = vnum;
}

void CPythonExchange::SetItemAttributeToTarget(int pos, int iattrpos, WORD wType, short sValue)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return;

	m_victim.item_attr[pos][iattrpos].wType = wType;
	m_victim.item_attr[pos][iattrpos].sValue = sValue;
}

void CPythonExchange::SetItemAttributeToSelf(int pos, int iattrpos, WORD wType, short sValue)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return;

	m_self.item_attr[pos][iattrpos].wType = wType;
	m_self.item_attr[pos][iattrpos].sValue = sValue;
}

void CPythonExchange::DelItemOfTarget(BYTE pos)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return;

	m_victim.item_vnum[pos] = 0;
	m_victim.item_count[pos] = 0;
}

void CPythonExchange::DelItemOfSelf(BYTE pos)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return;

	m_self.item_vnum[pos] = 0;
	m_self.item_count[pos] = 0;
}

DWORD CPythonExchange::GetItemVnumFromTarget(BYTE pos)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return 0;

	return m_victim.item_vnum[pos];
}

DWORD CPythonExchange::GetItemVnumFromSelf(BYTE pos)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return 0;

	return m_self.item_vnum[pos];
}

WORD CPythonExchange::GetItemCountFromTarget(BYTE pos)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return 0;

	return m_victim.item_count[pos];
}

WORD CPythonExchange::GetItemCountFromSelf(BYTE pos)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return 0;

	return m_self.item_count[pos];
}

DWORD CPythonExchange::GetItemMetinSocketFromTarget(BYTE pos, int iMetinSocketPos)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return 0;

	return m_victim.item_metin[pos][iMetinSocketPos];
}

DWORD CPythonExchange::GetItemMetinSocketFromSelf(BYTE pos, int iMetinSocketPos)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return 0;

	return m_self.item_metin[pos][iMetinSocketPos];
}

void CPythonExchange::GetItemAttributeFromTarget(BYTE pos, int iAttrPos, WORD* pwType, short* psValue)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return;

	*pwType = m_victim.item_attr[pos][iAttrPos].wType;
	*psValue = m_victim.item_attr[pos][iAttrPos].sValue;
}

#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
void CPythonExchange::SetItemChangeLookVnumToSelf(const int pos, const DWORD blVnum)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return;

	m_self.dwTransmutationVnum[pos] = blVnum;
}

void CPythonExchange::SetItemChangeLookVnumToTarget(const int pos, const DWORD blVnum)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return;

	m_victim.dwTransmutationVnum[pos] = blVnum;
}

DWORD CPythonExchange::GetItemChangeLookVnumToSelf(const BYTE pos) const
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return 0;

	return m_self.dwTransmutationVnum[pos];
}

DWORD CPythonExchange::GetItemChangeLookVnumToTarget(const BYTE pos) const
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return 0;

	return m_victim.dwTransmutationVnum[pos];
}
#endif

void CPythonExchange::GetItemAttributeFromSelf(BYTE pos, int iAttrPos, WORD* pwType, short* psValue)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return;

	*pwType = m_self.item_attr[pos][iAttrPos].wType;
	*psValue = m_self.item_attr[pos][iAttrPos].sValue;
}

#if defined(ENABLE_REFINE_ELEMENT)
void CPythonExchange::SetItemRefineElementToSelf(BYTE bPos, DWORD dwRefineElement)
{
	if (bPos >= EXCHANGE_ITEM_MAX_NUM)
		return;

	m_self.dwRefineElement[bPos] = dwRefineElement;
}

void CPythonExchange::SetItemRefineElementToTarget(BYTE bPos, DWORD dwRefineElement)
{
	if (bPos >= EXCHANGE_ITEM_MAX_NUM)
		return;
	
	m_victim.dwRefineElement[bPos] = dwRefineElement;
}

DWORD CPythonExchange::GetItemRefineElementFromSelf(BYTE bPos)
{
	if (bPos >= EXCHANGE_ITEM_MAX_NUM)
		return 0;

	return m_self.dwRefineElement[bPos];
}

DWORD CPythonExchange::GetItemRefineElementFromTarget(BYTE bPos)
{
	if (bPos >= EXCHANGE_ITEM_MAX_NUM)
		return 0;

	return m_victim.dwRefineElement[bPos];
}
#endif

#if defined(ENABLE_APPLY_RANDOM)
void CPythonExchange::SetItemApplyRandomToTarget(int pos, int iApplyPos, WORD wType, short sValue)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return;

	m_victim.item_apply_random[pos][iApplyPos].wType = wType;
	m_victim.item_apply_random[pos][iApplyPos].sValue = sValue;
}

void CPythonExchange::SetItemApplyRandomToSelf(int pos, int iApplyPos, WORD wType, short sValue)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return;

	m_self.item_apply_random[pos][iApplyPos].wType = wType;
	m_self.item_apply_random[pos][iApplyPos].sValue = sValue;
}

void CPythonExchange::GetItemApplyRandomFromTarget(BYTE pos, int iApplyPos, WORD* pwType, short* psValue)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return;

	*pwType = m_victim.item_apply_random[pos][iApplyPos].wType;
	*psValue = m_victim.item_apply_random[pos][iApplyPos].sValue;
}

void CPythonExchange::GetItemApplyRandomFromSelf(BYTE pos, int iApplyPos, WORD* pwType, short* psValue)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return;

	*pwType = m_self.item_apply_random[pos][iApplyPos].wType;
	*psValue = m_self.item_apply_random[pos][iApplyPos].sValue;
}
#endif

#if defined(ENABLE_ITEM_VALUE10)
void CPythonExchange::SetItemMinMaxValueToTarget(int pos, int iMinMaxPos, long lValue)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return;

	m_victim.item_min_max_value[pos][iMinMaxPos] = lValue;
}

void CPythonExchange::SetItemMinMaxValueToSelf(int pos, int iMinMaxPos, long lValue)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return;

	m_self.item_min_max_value[pos][iMinMaxPos] = lValue;
}

long CPythonExchange::GetItemMinMaxValueFromTarget(int pos, int iMinMaxPos)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return 0;

	return m_victim.item_min_max_value[pos][iMinMaxPos];
}

long CPythonExchange::GetItemMinMaxValueFromSelf(int pos, int iMinMaxPos)
{
	if (pos >= EXCHANGE_ITEM_MAX_NUM)
		return 0;

	return m_self.item_min_max_value[pos][iMinMaxPos];
}
#endif

void CPythonExchange::SetAcceptToTarget(BYTE Accept)
{
	m_victim.accept = Accept ? true : false;
}

void CPythonExchange::SetAcceptToSelf(BYTE Accept)
{
	m_self.accept = Accept ? true : false;
}

bool CPythonExchange::GetAcceptFromTarget()
{
	return m_victim.accept ? true : false;
}

bool CPythonExchange::GetAcceptFromSelf()
{
	return m_self.accept ? true : false;
}

bool CPythonExchange::GetElkMode()
{
	return m_elk_mode;
}

void CPythonExchange::SetElkMode(bool value)
{
	m_elk_mode = value;
}

void CPythonExchange::Start()
{
	m_isTrading = true;
}

void CPythonExchange::End()
{
	m_isTrading = false;
}

bool CPythonExchange::isTrading()
{
	return m_isTrading;
}

void CPythonExchange::Clear()
{
	memset(&m_self, 0, sizeof(m_self));
	memset(&m_victim, 0, sizeof(m_victim));
	/*
	m_self.item_vnum[0] = 30;
	m_victim.item_vnum[0] = 30;
	m_victim.item_vnum[1] = 40;
	m_victim.item_vnum[2] = 50;
	*/
}

CPythonExchange::CPythonExchange()
{
	Clear();
	m_isTrading = false;
	m_elk_mode = false;
}

CPythonExchange::~CPythonExchange()
{
}
