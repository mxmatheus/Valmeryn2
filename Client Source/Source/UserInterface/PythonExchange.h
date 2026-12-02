#pragma once

#include "Packet.h"

class CPythonExchange : public CSingleton<CPythonExchange>
{
public:
	enum
	{
#ifdef ENABLE_NEW_EXCHANGE_WINDOW
		EXCHANGE_ITEM_MAX_NUM = 24,
#else
		EXCHANGE_ITEM_MAX_NUM = 12,
#endif
	};

	typedef struct trade
	{
		char name[CHARACTER_NAME_MAX_LEN + 1];

		DWORD item_vnum[EXCHANGE_ITEM_MAX_NUM];
		WORD item_count[EXCHANGE_ITEM_MAX_NUM];
		DWORD item_metin[EXCHANGE_ITEM_MAX_NUM][ITEM_SOCKET_SLOT_MAX_NUM];
#if defined(ENABLE_APPLY_RANDOM)
		TPlayerItemAttribute item_apply_random[EXCHANGE_ITEM_MAX_NUM][ITEM_APPLY_RANDOM_SLOT_MAX_NUM];
#endif
#if defined(ENABLE_ITEM_VALUE10)
		long item_min_max_value[EXCHANGE_ITEM_MAX_NUM][ITEM_MIN_MAX_VALUE_MAX_NUM];
#endif
		TPlayerItemAttribute item_attr[EXCHANGE_ITEM_MAX_NUM][ITEM_ATTRIBUTE_SLOT_MAX_NUM];

		BYTE accept;
		DWORD elk;
		int level;
#if defined(ENABLE_CHEQUE_SYSTEM)
		DWORD cheque;
#endif
#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
		DWORD dwTransmutationVnum[EXCHANGE_ITEM_MAX_NUM];
#endif
#if defined(ENABLE_REFINE_ELEMENT)
		DWORD dwRefineElement[EXCHANGE_ITEM_MAX_NUM];
#endif
#if defined(ENABLE_SET_ITEM)
		uint8_t set_value[EXCHANGE_ITEM_MAX_NUM];
#endif
#ifdef ENABLE_NEW_EXCHANGE_WINDOW
		DWORD race;
#endif
	} TExchangeData;

public:
	CPythonExchange();
	virtual ~CPythonExchange();

	void Clear();

	void Start();
	void End();
	bool isTrading();

	// Interface

	void SetSelfName(const char* name);
	void SetTargetName(const char* name);

	char* GetNameFromSelf();
	char* GetNameFromTarget();

	void SetLevelToTarget(int level);
	int GetLevelFromTarget();

	void SetElkToTarget(DWORD elk);
	void SetElkToSelf(DWORD elk);

	DWORD GetElkFromTarget();
	DWORD GetElkFromSelf();

#if defined(ENABLE_CHEQUE_SYSTEM)
	void SetChequeToTarget(DWORD cheque);
	void SetChequeToSelf(DWORD cheque);

	DWORD GetChequeFromTarget();
	DWORD GetChequeFromSelf();
#endif

#if defined(ENABLE_SET_ITEM)
	void SetItemSetValue(int iPos, uint8_t bSetItem, bool bSelf);
	uint32_t GetItemSetValueFromTarget(uint8_t pos);
	uint32_t GetItemSetValueFromSelf(uint8_t pos);
#endif

#ifdef ENABLE_NEW_EXCHANGE_WINDOW
	void SetSelfRace(DWORD race);
	void SetTargetRace(DWORD race);
	DWORD GetRaceFromSelf();
	DWORD GetRaceFromTarget();
	void SetSelfLevel(DWORD level);
	void SetTargetLevel(DWORD level);
	DWORD GetLevelFromSelf();
#endif
	void SetItemToTarget(DWORD pos, DWORD vnum, WORD count);
	void SetItemToSelf(DWORD pos, DWORD vnum, WORD count);

	void SetItemMetinSocketToTarget(int pos, int imetinpos, DWORD vnum);
	void SetItemMetinSocketToSelf(int pos, int imetinpos, DWORD vnum);

	void SetItemAttributeToTarget(int pos, int iattrpos, WORD wType, short sValue);
	void SetItemAttributeToSelf(int pos, int iattrpos, WORD wType, short sValue);

	void DelItemOfTarget(BYTE pos);
	void DelItemOfSelf(BYTE pos);

	DWORD GetItemVnumFromTarget(BYTE pos);
	DWORD GetItemVnumFromSelf(BYTE pos);

	WORD GetItemCountFromTarget(BYTE pos);
	WORD GetItemCountFromSelf(BYTE pos);

	DWORD GetItemMetinSocketFromTarget(BYTE pos, int iMetinSocketPos);
	DWORD GetItemMetinSocketFromSelf(BYTE pos, int iMetinSocketPos);

#if defined(ENABLE_APPLY_RANDOM)
	void SetItemApplyRandomToTarget(int pos, int iApplyPos, WORD wType, short sValue);
	void SetItemApplyRandomToSelf(int pos, int iApplyPos, WORD wType, short sValue);

	void GetItemApplyRandomFromTarget(BYTE pos, int iApplyPos, WORD* pwType, short* psValue);
	void GetItemApplyRandomFromSelf(BYTE pos, int iApplyPos, WORD* pwType, short* psValue);
#endif

#if defined(ENABLE_ITEM_VALUE10)
	void SetItemMinMaxValueToTarget(int pos, int iMinMaxPos, long lValue);
	void SetItemMinMaxValueToSelf(int pos, int iMinMaxPos, long lValue);

	long GetItemMinMaxValueFromTarget(int pos, int iMinMaxPos);
	long GetItemMinMaxValueFromSelf(int pos, int iMinMaxPos);
#endif

	void GetItemAttributeFromTarget(BYTE pos, int iAttrPos, WORD* pwType, short* psValue);
	void GetItemAttributeFromSelf(BYTE pos, int iAttrPos, WORD* pwType, short* psValue);

#if defined(ENABLE_REFINE_ELEMENT)
	void SetItemRefineElementToSelf(BYTE bPos, DWORD dwRefineElement);
	void SetItemRefineElementToTarget(BYTE bPos, DWORD dwRefineElement);
	DWORD GetItemRefineElementFromSelf(BYTE bPos);
	DWORD GetItemRefineElementFromTarget(BYTE bPos);
#endif

#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
	void SetItemChangeLookVnumToSelf(const int pos, const DWORD blVnum);
	void SetItemChangeLookVnumToTarget(const int pos, const DWORD blVnum);

	DWORD GetItemChangeLookVnumToSelf(const BYTE pos) const;
	DWORD GetItemChangeLookVnumToTarget(const BYTE pos) const;
#endif

	void SetAcceptToTarget(BYTE Accept);
	void SetAcceptToSelf(BYTE Accept);

	bool GetAcceptFromTarget();
	bool GetAcceptFromSelf();

	bool GetElkMode();
	void SetElkMode(bool value);

protected:
	bool m_isTrading;

	bool m_elk_mode;
	TExchangeData m_self;
	TExchangeData m_victim;
};
