#ifndef __INC_SHOP_MANAGER_H__
#define __INC_SHOP_MANAGER_H__

class CShop;
typedef class CShop* LPSHOP;

class CShopManager : public singleton<CShopManager>
{
public:
	typedef std::map<DWORD, CShop*> TShopMap;

public:
	CShopManager();
	virtual ~CShopManager();

	bool Initialize(TShopTable* table, int size);
	void Destroy();

	LPSHOP Get(DWORD dwVnum);
	LPSHOP GetByNPCVnum(DWORD dwVnum);

	bool StartShopping(LPCHARACTER pkChr, LPCHARACTER pkShopKeeper, int iShopVnum = 0);
	void StopShopping(LPCHARACTER ch);

	void Buy(LPCHARACTER ch, BYTE pos);
	void Sell(LPCHARACTER ch, WORD wCell, WORD wCount = 0, BYTE bType = 0);

	LPSHOP CreatePCShop(LPCHARACTER ch, TShopItemTable* pTable, WORD wItemCount);
	LPSHOP FindPCShop(DWORD dwVID);
	void DestroyPCShop(LPCHARACTER ch);

private:
	TShopMap m_map_pkShop;
	TShopMap m_map_pkShopByNPCVnum;
	TShopMap m_map_pkShopByPC;

	bool ReadShopTableEx(const char* stFileName);

#if defined(__GEM_SYSTEM__)
public:
	bool InitializeGemShop(TGemShopTable* table, int size);
	DWORD GemShopGetRandomId(DWORD dwRow);
	DWORD GemShopGetVnumById(int id);
	BYTE GemShopGetCountById(int id);
	DWORD GemShopGetPriceById(int id);

private:
	int m_iGemShopTableSize;
	TGemShopTable* m_pGemShopTable;
#endif
};

#endif // __INC_SHOP_MANAGER_H__
