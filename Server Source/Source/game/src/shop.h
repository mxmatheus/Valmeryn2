#ifndef __INC_SHOP_H__
#define __INC_SHOP_H__

enum
{
	SHOP_MAX_DISTANCE = 1000,
};

class CGrid;

/* ---------------------------------------------------------------------------------- */
class CShop
{
public:
	typedef struct shop_item
	{
		DWORD vnum;
		long price;
#if defined(__CHEQUE_SYSTEM__)
		long price_cheque;
#endif
		WORD count;

		int itemid;
		LPITEM pkItem;

		shop_item()
		{
			vnum = 0;
			price = 0;
#if defined(__CHEQUE_SYSTEM__)
			price_cheque = 0;
#endif
			count = 0;
			itemid = 0;
			pkItem = NULL;
		}
	} SHOP_ITEM;

	CShop();
	virtual ~CShop();

	bool Create(DWORD dwVnum, DWORD dwNPCVnum, TShopItemTable* pItemTable);
	void SetShopItems(TShopItemTable* pTable, WORD wItemCount);

	virtual void SetPCShop(LPCHARACTER ch);
	virtual bool IsPCShop() { return m_pkPC ? true : false; }

	virtual bool AddGuest(LPCHARACTER ch, DWORD owner_vid, bool bOtherEmpire);
	void RemoveGuest(LPCHARACTER ch);
	virtual int Buy(LPCHARACTER ch, BYTE pos);

	void BroadcastUpdateItem(BYTE pos);
	int GetNumberByVnum(DWORD dwVnum);

	virtual bool IsSellingItem(DWORD itemID);

	DWORD GetVnum() { return m_dwVnum; }
	DWORD GetNPCVnum() { return m_dwNPCVnum; }
	bool IsSoldOut() const;

protected:
	void Broadcast(const void* data, int bytes);

protected:
	DWORD m_dwVnum;
	DWORD m_dwNPCVnum;

	CGrid* m_pGrid;

	typedef TR1_NS::unordered_map<LPCHARACTER, bool> GuestMapType;
	GuestMapType m_map_guest;
	std::vector<SHOP_ITEM> m_itemVector;

	LPCHARACTER m_pkPC;
};

#endif // __INC_SHOP_H__
