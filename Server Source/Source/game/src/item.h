#ifndef __INC_ITEM_H__
#define __INC_ITEM_H__

#include "entity.h"
#include "../common/VnumHelper.h"

class CItem : public CEntity
{
protected:
	// override methods from ENTITY class
	virtual void EncodeInsertPacket(LPENTITY entity);
	virtual void EncodeRemovePacket(LPENTITY entity);

public:
	CItem(DWORD dwVnum);
	virtual ~CItem();

	int GetLevelLimit();

	bool CheckItemUseLevel(int nLevel);

	bool IsPCBangItem();

	long FindApplyValue(WORD wApplyType);

	// bool IsStackable() { return (GetFlag() & ITEM_FLAG_STACKABLE) ? true : false; }
	bool IsStackable();

	void Initialize();
	void Destroy();

	void Save();

	void SetWindow(BYTE b) { m_bWindow = b; }
	BYTE GetWindow() { return m_bWindow; }

	void SetID(DWORD id) { m_dwID = id; }
	DWORD GetID() { return m_dwID; }

	void SetProto(const TItemTable* table);
	TItemTable const* GetProto() { return m_pProto; }

	int GetShopBuyPrice();
	int GetShopSellPrice();
	const char* GetLocaleName();
	const char* GetName(); /*{ return m_pProto ? m_pProto->szLocaleName : NULL; }*/
	const char* GetBaseName() { return m_pProto ? m_pProto->szName : NULL; }
	BYTE GetSize() { return m_pProto ? m_pProto->bSize : 0; }

	void SetFlag(long flag) { m_lFlag = flag; }
	long GetFlag() { return m_lFlag; }

	void AddFlag(long bit);
	void RemoveFlag(long bit);

	DWORD GetWearFlag() { return m_pProto ? m_pProto->dwWearFlags : 0; }
	uint64_t GetAntiFlag() { return m_pProto ? m_pProto->ullAntiFlags : 0; }
	DWORD GetImmuneFlag() { return m_pProto ? m_pProto->dwImmuneFlag : 0; }

	void SetVID(DWORD vid) { m_dwVID = vid; }
	DWORD GetVID() { return m_dwVID; }

	bool SetCount(DWORD count);
	int GetCount();

#if defined(__REFINE_ELEMENT_SYSTEM__)
	void SetRefineElement(DWORD);
	DWORD GetRefineElement() { return m_dwRefineElement; }
	BYTE GetRefineElementType() { return (!m_dwRefineElement) ? 0 : ((BYTE)(m_dwRefineElement / 100000000)); }
	BYTE GetRefineElementPlus() { return (!m_dwRefineElement) ? 0 : ((BYTE)(m_dwRefineElement / 10000000 % 10)); }
	BYTE GetRefineElementBonusValue() { return (!m_dwRefineElement) ? 0 : ((BYTE)(m_dwRefineElement / 100000 % 100)); }
	BYTE GetRefineElementAttackValue() { return (!m_dwRefineElement) ? 0 : ((BYTE)(m_dwRefineElement / 1000 % 100)); }
	BYTE GetRefineElementLastIncBonus() { return (!m_dwRefineElement) ? 0 : ((BYTE)(m_dwRefineElement / 100 % 10)); }
	BYTE GetRefineElementLastIncAttack() { return (!m_dwRefineElement) ? 0 : ((BYTE)(m_dwRefineElement % 100)); }
#endif

#if defined(__SET_ITEM__)
protected:
	uint8_t set_value;

public:
	uint8_t GetItemSetValue() const { return set_value; }
	void SetItemSetValue(uint8_t iSet);
#endif

	DWORD GetVnum() const { return m_dwMaskVnum ? m_dwMaskVnum : m_dwVnum; }
	int GetOriginalVnum() const { return m_dwVnum; }
	BYTE GetType() const { return m_pProto ? m_pProto->bType : 0; }
	BYTE GetSubType() const { return m_pProto ? m_pProto->bSubType : 0; }
	BYTE GetLimitType(DWORD idx) const { return m_pProto ? m_pProto->aLimits[idx].bType : 0; }
	long GetLimitValue(DWORD idx) const { return m_pProto ? m_pProto->aLimits[idx].lValue : 0; }

#if defined(__CHANGE_LOOK_SYSTEM__)
	void SetTransmutationVnum(DWORD blVnum);
	DWORD GetTransmutationVnum() const;
#endif

	bool IsSocketModifyingItem()
	{
		return GetType() == ITEM_USE && (GetSubType() == USE_PUT_INTO_BELT_SOCKET
			|| GetSubType() == USE_PUT_INTO_RING_SOCKET
			|| GetSubType() == USE_PUT_INTO_ACCESSORY_SOCKET
			|| GetSubType() == USE_ADD_ACCESSORY_SOCKET
			|| GetSubType() == USE_CLEAN_SOCKET);
	}

	// Weapon
	bool IsWeapon() { return GetType() == ITEM_WEAPON; }
	bool IsMainWeapon()
	{
		return GetType() == ITEM_WEAPON && (
			GetSubType() == WEAPON_SWORD
			|| GetSubType() == WEAPON_DAGGER
			|| GetSubType() == WEAPON_BOW
			|| GetSubType() == WEAPON_TWO_HANDED
			|| GetSubType() == WEAPON_BELL
			|| GetSubType() == WEAPON_FAN
			|| GetSubType() == WEAPON_CLAW
			);
	}
	bool IsSword() { return GetType() == ITEM_WEAPON && GetSubType() == WEAPON_SWORD; }
	bool IsDagger() { return GetType() == ITEM_WEAPON && GetSubType() == WEAPON_DAGGER; }
	bool IsBow() { return GetType() == ITEM_WEAPON && GetSubType() == WEAPON_BOW; }
	bool IsTwoHandSword() { return GetType() == ITEM_WEAPON && GetSubType() == WEAPON_TWO_HANDED; }
	bool IsBell() { return GetType() == ITEM_WEAPON && GetSubType() == WEAPON_BELL; }
	bool IsFan() { return GetType() == ITEM_WEAPON && GetSubType() == WEAPON_FAN; }
	bool IsArrow() { return GetType() == ITEM_WEAPON && GetSubType() == WEAPON_ARROW; }
	bool IsMountSpear() { return GetType() == ITEM_WEAPON && GetSubType() == WEAPON_MOUNT_SPEAR; }
#if defined(__QUIVER_SYSTEM__)
	bool IsQuiver() { return GetType() == ITEM_WEAPON && GetSubType() == WEAPON_QUIVER; }
#endif
	bool IsClaw() { return GetType() == ITEM_WEAPON && GetSubType() == WEAPON_CLAW; }

	// Armor
	bool IsArmor() { return GetType() == ITEM_ARMOR; }
	bool IsArmorBody() { return GetType() == ITEM_ARMOR && GetSubType() == ARMOR_BODY; }
	bool IsHelmet() { return GetType() == ITEM_ARMOR && GetSubType() == ARMOR_HEAD; }
	bool IsShield() { return GetType() == ITEM_ARMOR && GetSubType() == ARMOR_SHIELD; }
	bool IsWrist() { return GetType() == ITEM_ARMOR && GetSubType() == ARMOR_WRIST; }
	bool IsShoe() { return GetType() == ITEM_ARMOR && GetSubType() == ARMOR_FOOTS; }
	bool IsNecklace() { return GetType() == ITEM_ARMOR && GetSubType() == ARMOR_NECK; }
	bool IsEarRing() { return GetType() == ITEM_ARMOR && GetSubType() == ARMOR_EAR; }

	bool IsBelt() { return GetType() == ITEM_BELT; }
#if defined(__PENDANT_SYSTEM__)
	bool IsPendant() { return GetType() == ITEM_ARMOR && GetSubType() == ARMOR_PENDANT; }
#endif
#if defined(__GLOVE_SYSTEM__)
	bool IsGlove() { return GetType() == ITEM_ARMOR && GetSubType() == ARMOR_GLOVE; }
#endif
	bool IsRing() { return GetType() == ITEM_RING; }
	bool IsUnique() { return GetType() == ITEM_UNIQUE; }
#if defined(__GROWTH_PET_SYSTEM__)
	bool IsPetUpbringing() { return GetType() == ITEM_PET && GetSubType() == PET_UPBRINGING; }
	bool IsPetBag() { return GetType() == ITEM_PET && GetSubType() == PET_BAG; }
#endif
	bool IsCostume() { return GetType() == ITEM_COSTUME; }
	bool IsCostumeHair() { return GetType() == ITEM_COSTUME && GetSubType() == COSTUME_HAIR; }
	bool IsCostumeBody() { return GetType() == ITEM_COSTUME && GetSubType() == COSTUME_BODY; }
#if defined(__MOUNT_COSTUME_SYSTEM__)
	bool IsCostumeMount() { return GetType() == ITEM_COSTUME && GetSubType() == COSTUME_MOUNT; }
#endif
#if defined(__ACCE_COSTUME_SYSTEM__)
	bool IsCostumeAcce() { return GetType() == ITEM_COSTUME && GetSubType() == COSTUME_ACCE; }
	bool IsAcceReverseScroll() { return GetVnum() == 39046 || GetVnum() == 90000; }
#endif
#if defined(__WEAPON_COSTUME_SYSTEM__)
	bool IsCostumeWeapon() { return GetType() == ITEM_COSTUME && GetSubType() == COSTUME_WEAPON; }
#endif
#if defined(__AURA_COSTUME_SYSTEM__)
	bool IsCostumeAura() { return GetType() == ITEM_COSTUME && GetSubType() == COSTUME_AURA; }
#endif
#if defined(__MOVE_COSTUME_ATTR__)
	bool IsCostumeModifyItem() { return GetType() == ITEM_USE && (GetSubType() == USE_CHANGE_COSTUME_ATTR || GetSubType() == USE_RESET_COSTUME_ATTR); }
#endif
	bool IsPet() { return GetType() == ITEM_PET && (GetSubType() == PET_PAY || GetSubType() == PET_UPBRINGING); }
#if defined(__EXPRESSING_EMOTIONS__)
	bool IsEmotionPack() { return GetType() == ITEM_USE && GetSubType() == USE_EMOTION_PACK; }
#endif
	bool IsOldHair() { return GetVnum() >= 74001 && GetVnum() <= 75620; }

	DWORD GetRealImmuneFlag();

	long GetValue(DWORD idx);

	void SetCell(LPCHARACTER ch, WORD pos) { m_pOwner = ch, m_wCell = pos; }
	WORD GetCell() { return m_wCell; }

	LPITEM RemoveFromCharacter();
#if defined(__WJ_PICKUP_ITEM_EFFECT__)
	bool AddToCharacter(LPCHARACTER ch, const TItemPos& Cell, bool isHighLight = true);
#else
	bool AddToCharacter(LPCHARACTER ch, TItemPos Cell);
#endif
	LPCHARACTER GetOwner() { return m_pOwner; }

	LPITEM RemoveFromGround();
	bool AddToGround(long lMapIndex, const PIXEL_POSITION& pos, bool skipOwnerCheck = false);

	int FindEquipCell(LPCHARACTER ch, int bCandidateCell = -1);
	bool IsEquipped() const { return m_bEquipped; }
	bool EquipTo(LPCHARACTER ch, BYTE bWearCell);
	bool IsEquipable() const;

	bool CanUsedBy(LPCHARACTER ch);

	bool DistanceValid(LPCHARACTER ch);

	void UpdatePacket();
	void UsePacketEncode(LPCHARACTER ch, LPCHARACTER victim, struct packet_item_use* packet);

	void SetExchanging(bool isOn = true);
	bool IsExchanging() { return m_bExchanging; }

	bool IsTwohanded();

	bool IsPolymorphItem();

#if defined(__ATTR_6TH_7TH__)
	long FirstAttribute(long sValue, int i);
#endif

#if defined(__LOOT_FILTER_SYSTEM__)
	long GetWearingLevelLimit() const;
	bool IsHairDye() const;
#endif

	void ModifyPoints(bool bAdd);

	bool CreateSocket(BYTE bSlot, BYTE bGold);
	const long* GetSockets() { return &m_alSockets[0]; }
	long GetSocket(int i) { return m_alSockets[i]; }

	void SetSockets(const long* al);
	void SetSocket(int i, long v, bool bLog = true);

	int GetSocketCount();
	bool AddSocket();

	const TPlayerItemAttribute* GetAttributes() { return m_aAttr; }
	const TPlayerItemAttribute& GetAttribute(int i) { return m_aAttr[i]; }

#if defined(__ITEM_APPLY_RANDOM__)
	const TPlayerItemAttribute* GetRandomApplies() { return m_aApplyRandom; }
	const TPlayerItemAttribute& GetRandomApply(uint8_t i) { return m_aApplyRandom[i]; }
	TPlayerItemAttribute* GetNextRandomApplies();

	void SetRandomApplies(const TPlayerItemAttribute* c_pApplyRandom);

	uint16_t GetRandomApplyType(uint8_t i) { return m_aApplyRandom[i].wType; }
	uint32_t GetRandomApplyValue(uint8_t i) { return m_aApplyRandom[i].sValue; }
	uint8_t GetRandomApplyPath(uint8_t i) { return m_aApplyRandom[i].bPath; }
#endif

#if defined(__ITEM_VALUE10__)
	const long* GetMinMaxValues() { return &m_alMinMaxValue[0]; }
	long GetMinMaxValue(int i) { return m_alMinMaxValue[i]; }

	void SetMinMaxValues(const long* al);
	void SetMinMaxValue(int i, long v, bool bLog = true);
#endif

	WORD GetAttributeType(int i) { return m_aAttr[i].wType; }
	short GetAttributeValue(int i) { return m_aAttr[i].sValue; }
#if defined(__GLOVE_SYSTEM__)
	uint16_t GetSungmaUniqueRandomSocket();
#endif

	void SetAttributes(const TPlayerItemAttribute* c_pAttribute);

	int FindAttribute(WORD wType);
	bool RemoveAttributeAt(int index);
	bool RemoveAttributeType(WORD wType);

	bool HasAttr(WORD wApply);
	bool HasApply(WORD wApply);
	bool HasRareAttr(WORD wApply);

	void SetDestroyEvent(LPEVENT pkEvent);
	void StartDestroyEvent(int iSec = 300);

	DWORD GetRefinedVnum() { return m_pProto ? m_pProto->dwRefinedVnum : 0; }
	DWORD GetRefineFromVnum();
	int GetRefineLevel();
#if defined(__ATTR_6TH_7TH__)
	DWORD GetAttr67MaterialVnum();
#endif

	void SetSkipSave(bool b) { m_bSkipSave = b; }
	bool GetSkipSave() { return m_bSkipSave; }

	bool IsOwnership(LPCHARACTER ch);
	void SetOwnership(LPCHARACTER ch, int iSec = 10);
	void SetOwnershipEvent(LPEVENT pkEvent);

	DWORD GetLastOwnerPID() { return m_dwLastOwnerPID; }

	int GetAttributeSetIndex();
	void AlterToMagicItem(int iSecondPct = 0, int iThirdPct = 0);
	void AlterToSocketItem(int iSocketCount);

	WORD GetRefineSet() { return m_pProto ? m_pProto->wRefineSet : 0; }

	void StartUniqueExpireEvent();
	void SetUniqueExpireEvent(LPEVENT pkEvent);

	void StartTimerBasedOnWearExpireEvent();
	void SetTimerBasedOnWearExpireEvent(LPEVENT pkEvent);
	void StartRealTimeExpireEvent();

	bool IsRealTimeItem();
	bool IsUsedTimeItem();

	void StopUniqueExpireEvent();
	void StopTimerBasedOnWearExpireEvent();
	void StopAccessorySocketExpireEvent();

	int GetDuration();

	int GetAttributeCount();
	void ClearAttribute();
	void ClearAllAttribute();
	void ChangeAttribute(const int* aiChangeProb = NULL);
	void ChangeAttributeValue();
	void AddAttribute();
	void AddAttribute(WORD wType, short sValue);
	void ApplyAddon(int iAddonType);

	int GetSpecialGroup() const;
	bool IsSameSpecialGroup(const LPITEM item) const;

	// ACCESSORY_REFINE
	bool IsAccessoryForSocket();

	int GetAccessorySocketGrade();
	int GetAccessorySocketMaxGrade();
	int GetAccessorySocketDownGradeTime();

	void SetAccessorySocketGrade(int iGrade);
	void SetAccessorySocketMaxGrade(int iMaxGrade);
	void SetAccessorySocketDownGradeTime(DWORD time);

	void AccessorySocketDegrade();

	void StartAccessorySocketExpireEvent();
	void SetAccessorySocketExpireEvent(LPEVENT pkEvent);

	bool CanPutInto(LPITEM item);
	// END_OF_ACCESSORY_REFINE

	void CopyAttributeTo(LPITEM pItem);
	void CopySocketTo(LPITEM pItem);

	int GetRareAttrCount();
	bool AddRareAttribute();
	bool ChangeRareAttribute();

	void AttrLog();

	void Lock(bool f) { m_isLocked = f; }
	bool isLocked() const { return m_isLocked; }

#if defined(__PREMIUM_PRIVATE_SHOP__)
	void BindPrivateShop(LPPRIVATE_SHOP pPrivateShop) { m_pPrivateShop = pPrivateShop; }
	LPPRIVATE_SHOP GetPrivateShop() { return m_pPrivateShop; }

	void SetGoldPrice(long long llGoldPrice) { m_llGoldPrice = llGoldPrice; }
	long long GetGoldPrice() { return m_llGoldPrice; }

	void SetChequePrice(DWORD dwChequePrice) { m_dwChequePrice = dwChequePrice; }
	DWORD GetChequePrice() { return m_dwChequePrice; }
	
	void SetCheckinTime(time_t tCheckin) { m_tPrivateShopCheckin = tCheckin; }
	time_t GetCheckinTime() { return m_tPrivateShopCheckin; }
#endif

private:
	void SetAttribute(int i, WORD wType, short sValue);
#if defined(__ITEM_APPLY_RANDOM__)
	void SetRandomApply(uint8_t slot, uint16_t type, int32_t value, uint8_t path);
#endif
public:
	void SetForceAttribute(int i, WORD wType, short sValue);
#if defined(__ITEM_APPLY_RANDOM__)
	void SetForceRandomApply(uint8_t slot, uint16_t type, int32_t value, uint8_t path);
	void CopyAppliesRandomTo(LPITEM pItem);
#endif

protected:
	bool EquipEx(bool is_equip);
	bool Unequip();

	void AddAttr(WORD wApply, WORD wLevel);
	void PutAttributeWithLevel(WORD wLevel);
	void PutAttribute(const int* aiAttrPercentTable);

protected:
	friend class CInputDB;
	friend class CHARACTER; // REAL_TIME_FIRST_USE items not being expired in the safebox
#if defined(__PREMIUM_PRIVATE_SHOP__)
	friend class CPrivateShop;
	friend class CPrivateShopManager;
#endif
	bool OnAfterCreatedItem();

public:
	bool IsRideItem();
	bool IsRamadanRing();

	void ClearMountAttributeAndAffect();
	bool IsNewMountItem();
#if defined(__MOUNT_COSTUME_SYSTEM__)
	DWORD GetMountVnum();
#endif

	void SetMaskVnum(DWORD vnum) { m_dwMaskVnum = vnum; }
	DWORD GetMaskVnum() { return m_dwMaskVnum; }
	bool IsMaskedItem() { return m_dwMaskVnum != 0; }

	bool IsDragonSoul();
#if defined(__SPECIAL_INVENTORY_SYSTEM__)
	bool IsSkillBook();
	bool IsUpgradeItem();
	bool IsStone();
	bool IsGiftBox();
#endif

	int GiveMoreTime_Per(float fPercent);
	int GiveMoreTime_Fix(DWORD dwTime);

private:
	TItemTable const* m_pProto;

	DWORD m_dwVnum;
#if defined(__CHANGE_LOOK_SYSTEM__)
	DWORD m_dwTransmutationVnum;
#endif
	LPCHARACTER m_pOwner;

	BYTE m_bWindow;
	DWORD m_dwID;
	bool m_bEquipped;
	DWORD m_dwVID;
	WORD m_wCell;
	DWORD m_dwCount;
	long m_lFlag;
	DWORD m_dwLastOwnerPID;
#if defined(__REFINE_ELEMENT_SYSTEM__)
	DWORD m_dwRefineElement;
#endif

	bool m_bExchanging;

	long m_alSockets[ITEM_SOCKET_MAX_NUM];
#if defined(__ITEM_VALUE10__)
	long m_alMinMaxValue[ITEM_NEW_SOCKET_MAX_NUM];
#endif
#if defined(__ITEM_APPLY_RANDOM__)
	TPlayerItemAttribute m_aApplyRandom[ITEM_APPLY_MAX_NUM];
#endif
	TPlayerItemAttribute m_aAttr[ITEM_ATTRIBUTE_MAX_NUM];

	LPEVENT m_pkDestroyEvent;
	LPEVENT m_pkExpireEvent;
	LPEVENT m_pkUniqueExpireEvent;
	LPEVENT m_pkTimerBasedOnWearExpireEvent;
	LPEVENT m_pkRealTimeExpireEvent;
	LPEVENT m_pkAccessorySocketExpireEvent;
#if defined(__AURA_COSTUME_SYSTEM__)
	LPEVENT m_pkAuraBoostSocketExpireEvent;
#endif
	LPEVENT m_pkOwnershipEvent;

	DWORD m_dwOwnershipPID;

	bool m_bSkipSave;

	bool m_isLocked;

	DWORD m_dwMaskVnum;
	DWORD m_dwSIGVnum;

#if defined(__PREMIUM_PRIVATE_SHOP__)
	LPPRIVATE_SHOP m_pPrivateShop;
	long long m_llGoldPrice;
	DWORD m_dwChequePrice;
	time_t m_tPrivateShopCheckin;
#endif

#if defined(__DROP_DESTROY_TIME__)
	time_t tDestroyTime;
#endif

#if defined(__SOUL_BIND_SYSTEM__)
public:
	long GetSealedTime() const { return m_lSoulbind; }
	void SetSoulBind(long sb = -1);
	bool IsSealed() const { return m_lSoulbind != 0; }
	void StartUnbindTimerExpireEvent();

private:
	long m_lSoulbind;
	LPEVENT m_pkUnbindTimerExpireEvent;
#endif

#if defined(__AURA_COSTUME_SYSTEM__)
public:
	bool IsAuraBoosterForSocket();

	void StartAuraBoosterSocketExpireEvent();
	void StopAuraBoosterSocketExpireEvent();
	void SetAuraBoosterSocketExpireEvent(LPEVENT pkEvent);
#endif

#if defined(__GROWTH_PET_SYSTEM__)
private:
	TGrowthPetInfo m_dwPetInfo;

public:
	const TGrowthPetInfo GetGrowthPetItemInfo() noexcept { return m_dwPetInfo; }
	void SetGrowthPetItemInfo(TGrowthPetInfo petInfo) noexcept { m_dwPetInfo = petInfo; }
#endif

#if defined(__SOUL_SYSTEM__)
public:
	void StartSoulTimerUseEvent();
	void ResetSoulTimerUseEvent();

private:
	LPEVENT m_pkSoulTimerUseEvent;
#endif

public:
	void SetSIGVnum(DWORD dwSIG)
	{
		m_dwSIGVnum = dwSIG;
	}
	DWORD GetSIGVnum() const
	{
		return m_dwSIGVnum;
	}

#if defined(__ACCE_COSTUME_SYSTEM__)
	public:
		int32_t CalcAcceBonus(int32_t value) {
			return CalcAcceBonus(value, GetSocket(ACCE_ABSORPTION_SOCKET));
		}
		static int32_t CalcAcceBonus(int32_t value, uint32_t pct) {
			if (!pct || pct > 100)
				return 0;
			auto ret = (double)value * (double(pct) / 100.0);
			if (value > 0) {
				ret += 0.5;
				if (ret < 1)
					ret = 1;
			} else if (value < 0) {
				ret -= 0.5;
				if (ret > -1)
					ret = -1;
			}
			return (int32_t)ret;
		}
#endif
};

EVENTINFO(item_event_info)
{
	LPITEM item;
	char szOwnerName[CHARACTER_NAME_MAX_LEN];

	item_event_info()
		: item(0)
	{
		::memset(szOwnerName, 0, CHARACTER_NAME_MAX_LEN);
	}
};

EVENTINFO(item_vid_event_info)
{
	DWORD item_vid;

	item_vid_event_info()
		: item_vid(0)
	{
	}
};

#endif // __INC_ITEM_H__
