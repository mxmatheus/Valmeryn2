#pragma once

#include "../EterGrnLib/ThingInstance.h"

#if defined(ENABLE_LOOTING_SYSTEM)
#	include <unordered_set>
#endif

class CItemData;

class CPythonItem : public CSingleton<CPythonItem>
{
public:
	enum
	{
		INVALID_ID = 0xffffffff,
	};

	enum
	{
		VNUM_MONEY = 1,
	};

	enum
	{
		USESOUND_NONE,
		USESOUND_DEFAULT,
		USESOUND_ARMOR,
		USESOUND_WEAPON,
		USESOUND_BOW,
		USESOUND_ACCESSORY,
		USESOUND_POTION,
		USESOUND_PORTAL,
		USESOUND_NUM,
	};

	enum
	{
		DROPSOUND_DEFAULT,
		DROPSOUND_ARMOR,
		DROPSOUND_WEAPON,
		DROPSOUND_BOW,
		DROPSOUND_ACCESSORY,
		DROPSOUND_NUM
	};

	typedef struct SGroundItemInstance
	{
		DWORD dwVirtualNumber;
		D3DXVECTOR3 v3EndPosition;

		D3DXVECTOR3 v3RotationAxis;
		D3DXQUATERNION qEnd;
		D3DXVECTOR3 v3Center;
		CGraphicThingInstance ThingInstance;
		DWORD dwStartTime;
		DWORD dwEndTime;

		DWORD eDropSoundType;

		bool bAnimEnded;
		bool Update();
		void Clear();

		DWORD dwEffectInstanceIndex;
		std::string stOwnership;
#if defined(ENABLE_DROP_DESTROY_TIME)
		time_t tDestroyTime;
#endif

		static void	__PlayDropSound(DWORD eItemType, const D3DXVECTOR3& c_rv3Pos);
		static std::string ms_astDropSoundFileName[DROPSOUND_NUM];

		SGroundItemInstance() {}
		virtual ~SGroundItemInstance() {}
	} TGroundItemInstance;

	typedef std::map<DWORD, TGroundItemInstance*> TGroundItemInstanceMap;

public:
	CPythonItem(void);
	virtual ~CPythonItem(void);

	// Initialize
	void Destroy();
	void Create();

	void PlayUseSound(DWORD dwItemID);
	void PlayDropSound(DWORD dwItemID);
	void PlayUsePotionSound();

	void SetUseSoundFileName(DWORD eItemType, const std::string& c_rstFileName);
	void SetDropSoundFileName(DWORD eItemType, const std::string& c_rstFileName);

	void GetInfo(std::string* pstInfo);

	void DeleteAllItems();

	void Render();
	void Update(const POINT& c_rkPtMouse);

#if defined(ENABLE_ITEM_DROP_RENEWAL)
	void CreateItem(DWORD dwVirtualID, DWORD dwVirtualNumber, float x, float y, float z, bool bDrop = true, long alSockets[ITEM_SOCKET_SLOT_MAX_NUM] = {}, TPlayerItemAttribute aAttrs[ITEM_ATTRIBUTE_SLOT_MAX_NUM] = {});
#else
	void CreateItem(DWORD dwVirtualID, DWORD dwVirtualNumber, float x, float y, float z, bool bDrop = true);
#endif
	void DeleteItem(DWORD dwVirtualID);
	void SetOwnership(DWORD dwVID, const char* c_pszName);
	bool GetOwnership(DWORD dwVID, const char** c_pszName);
#if defined(ENABLE_MOVE_COSTUME_ATTR)
	const char* GetItemNameByVnum(int itemVnum);
#endif
#if defined(ENABLE_DROP_DESTROY_TIME)
	void SetDestroyTime(DWORD dwVID, time_t tDestroyTime);
#endif

	BOOL GetGroundItemPosition(DWORD dwVirtualID, TPixelPosition* pPosition);
#if defined(ENABLE_CLOSE_ITEM_TEXT_TAIL_COLOR)
	bool CanPickGroundItem(DWORD dwVirtualID) const;
#endif
	bool GetPickedItemID(DWORD* pdwPickedItemID);

	bool GetCloseItem(const TPixelPosition& c_rPixelPosition, DWORD* pdwItemID, DWORD dwDistance = 1000);
	bool GetAllCloseItems(const std::string& myName, const TPixelPosition& c_rPixelPosition, std::vector<DWORD>& itemVidList);
	bool GetCloseMoney(const TPixelPosition& c_rPixelPosition, DWORD* dwItemID, DWORD dwDistance = 1000);

	DWORD GetVirtualNumberOfGroundItem(DWORD dwVID);

	void BuildNoGradeNameData(int iType);
	DWORD GetNoGradeNameDataCount();
	CItemData* GetNoGradeNameDataPtr(DWORD dwIndex);

#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
	bool CanAddChangeLookItem(const CItemData* c_pLeftItemData, const CItemData* c_pRightItemData) const;
	bool CanAddChangeLookFreeItem(const DWORD c_dwVnum) const;
	bool IsChangeLookClearScrollItem(const DWORD c_dwVnum) const;
#endif

#if defined(ENABLE_LOOTING_SYSTEM)
	bool IsLootFilteredItem(DWORD dwVID) const;
	void InsertLootFilteredItem(DWORD dwVID);
	void EraseLootFilteredItem(DWORD dwVID);
	void ClearLootFilteredItems();
#endif

protected:
	DWORD __Pick(const POINT& c_rkPtMouse);

	DWORD __GetUseSoundType(const CItemData& c_rkItemData);
	DWORD __GetDropSoundType(const CItemData& c_rkItemData);

protected:
	TGroundItemInstanceMap m_GroundItemInstanceMap;
	CDynamicPool<TGroundItemInstance> m_GroundItemInstancePool;

	DWORD m_dwDropItemEffectID;
	DWORD m_dwPickedItemID;

	int m_nMouseX;
	int m_nMouseY;

	std::string m_astUseSoundFileName[USESOUND_NUM];

	std::vector<CItemData*> m_NoGradeNameItemData;
#if defined(ENABLE_LOOTING_SYSTEM)
	std::unordered_set<DWORD> m_LootFilteredItemsSet;
#endif
};
