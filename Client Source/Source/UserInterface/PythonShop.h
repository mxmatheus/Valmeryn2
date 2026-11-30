#pragma once

#include "Packet.h"

typedef enum
{
	SHOP_COIN_TYPE_GOLD, // DEFAULT VALUE
	SHOP_COIN_TYPE_SECONDARY_COIN,
#if defined(ENABLE_SHOPEX_RENEWAL)
	SHOP_COINT_TYPE_ITEM,
	SHOP_COINT_TYPE_EXP,
#endif
} EShopCoinType;

class CPythonShop : public CSingleton<CPythonShop>
{
public:
	CPythonShop(void);
	virtual ~CPythonShop(void);

	void Clear();

	void SetItemData(DWORD dwIndex, const TShopItemData& c_rShopItemData);
	BOOL GetItemData(DWORD dwIndex, const TShopItemData** c_ppItemData);

	void SetItemData(BYTE tabIdx, DWORD dwSlotPos, const TShopItemData& c_rShopItemData);
	BOOL GetItemData(BYTE tabIdx, DWORD dwSlotPos, const TShopItemData** c_ppItemData);

	void SetTabCount(BYTE bTabCount) { m_bTabCount = bTabCount; }
	BYTE GetTabCount() { return m_bTabCount; }

#if defined(ENABLE_SHOPEX_RENEWAL)
	void SetShopExLoading(const bool bShopExLoad) { bShopExLoading = bShopExLoad; }
	uint8_t GetShopExLoading();
#endif

	void SetTabCoinType(BYTE tabIdx, BYTE coinType);
	BYTE GetTabCoinType(BYTE tabIdx);

	void SetTabName(BYTE tabIdx, const char* name);
	const char* GetTabName(BYTE tabIdx);

	void SetNameDialogOpen(bool bOpen) { m_isNameDialogOpen = bOpen; }
	bool GetNameDialogOpen() { return m_isNameDialogOpen; }

	//BOOL GetSlotItemID(DWORD dwSlotPos, DWORD* pdwItemID);

	void Open(BOOL isPrivateShop, BOOL isMainPrivateShop);
	void Close();
	BOOL IsOpen();
	BOOL IsPrivateShop();
	BOOL IsMainPlayerPrivateShop();

	void ClearPrivateShopStock();
#if defined(ENABLE_CHEQUE_SYSTEM)
	void AddPrivateShopItemStock(TItemPos ItemPos, BYTE byDisplayPos, DWORD dwPrice, DWORD dwPriceCheque);
#else
	void AddPrivateShopItemStock(TItemPos ItemPos, BYTE byDisplayPos, DWORD dwPrice);
#endif
	void DelPrivateShopItemStock(TItemPos ItemPos);
	int GetPrivateShopItemPrice(TItemPos ItemPos);
#if defined(ENABLE_CHEQUE_SYSTEM)
	int GetPrivateShopItemPriceCheque(TItemPos ItemPos);
#endif
	void BuildPrivateShop(const char* c_szName);

protected:
	BOOL CheckSlotIndex(DWORD dwIndex);

protected:
	BOOL m_isShoping;
	BOOL m_isPrivateShop;
	BOOL m_isMainPlayerPrivateShop;
	bool m_isNameDialogOpen;

	struct ShopTab
	{
		ShopTab()
		{
			coinType = SHOP_COIN_TYPE_GOLD;
		}
		BYTE coinType;
		std::string name;
		TShopItemData items[SHOP_HOST_ITEM_MAX_NUM];
	};

	BYTE m_bTabCount;
	ShopTab m_aShoptabs[SHOP_TAB_COUNT_MAX];

	typedef std::map<TItemPos, TShopItemTable> TPrivateShopItemStock;
	TPrivateShopItemStock m_PrivateShopItemStock;

#if defined(ENABLE_SHOPEX_RENEWAL)
private:
	bool bShopExLoading;
#endif
};
