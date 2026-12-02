#pragma once

#include "AbstractPlayer.h"
#include "Packet.h"
#include "PythonSkill.h"

class CInstanceBase;

class CPythonPlayer : public CSingleton<CPythonPlayer>, public IAbstractPlayer
{
public:
	enum
	{
		CATEGORY_NONE = 0,
		CATEGORY_ACTIVE = 1,
		CATEGORY_PASSIVE = 2,
		CATEGORY_MAX_NUM = 3,

		STATUS_INDEX_ST = 1,
		STATUS_INDEX_DX = 2,
		STATUS_INDEX_IQ = 3,
		STATUS_INDEX_HT = 4,
	};

	enum
	{
		MBT_LEFT,
		MBT_RIGHT,
		MBT_MIDDLE,
		MBT_NUM,
	};

	enum
	{
		MBF_SMART,
		MBF_MOVE,
		MBF_CAMERA,
		MBF_ATTACK,
		MBF_SKILL,
		MBF_AUTO,
	};

	enum
	{
		MBS_CLICK,
		MBS_PRESS,
	};

	enum EMode
	{
		MODE_NONE,
		MODE_CLICK_POSITION,
		MODE_CLICK_ITEM,
		MODE_CLICK_ACTOR,
		MODE_USE_SKILL,
#if defined(ENABLE_PREMIUM_PRIVATE_SHOP)
		MODE_CLICK_PRIVATE_SHOP,
#endif
	};

	enum EEffect
	{
		EFFECT_PICK,
		EFFECT_NUM,
	};

	enum EMetinSocketType
	{
		METIN_SOCKET_TYPE_NONE,
		METIN_SOCKET_TYPE_SILVER,
		METIN_SOCKET_TYPE_GOLD,
	};

	typedef struct SSkillInstance
	{
		DWORD dwIndex;
		int iType;
		int iGrade;
		int iLevel;
		float fcurEfficientPercentage;
		float fnextEfficientPercentage;
		BOOL isCoolTime;

		float fCoolTime;
		float fLastUsedTime;
		BOOL bActive;
	} TSkillInstance;

	enum EKeyBoard_UD
	{
		KEYBOARD_UD_NONE,
		KEYBOARD_UD_UP,
		KEYBOARD_UD_DOWN,
	};

	enum EKeyBoard_LR
	{
		KEYBOARD_LR_NONE,
		KEYBOARD_LR_LEFT,
		KEYBOARD_LR_RIGHT,
	};

	enum
	{
		DIR_UP,
		DIR_DOWN,
		DIR_LEFT,
		DIR_RIGHT,
	};

	typedef struct SPlayerStatus
	{
		TItemData aItem[c_Inventory_Count];
		TItemData aDSItem[c_DragonSoul_Inventory_Count];
#ifdef ENABLE_SWITCHBOT
		TItemData aSwitchbotItem[SWITCHBOT_SLOT_COUNT];
#endif
#if defined(ENABLE_ATTR_6TH_7TH)
		TItemData aAttr67AddItem;
#endif
		TQuickSlot aQuickSlot[QUICKSLOT_MAX_NUM];
		TSkillInstance aSkill[SKILL_MAX_NUM];
		long long m_alPoint[POINT_MAX_NUM];
		long lQuickPageIndex;
#ifdef ENABLE_QUICKSLOT_IMPROVE
		bool bQuickSlotExpanded;
#endif

		void SetPoint(UINT ePoint, long long llPoint);
		long long GetPoint(UINT ePoint);
	} TPlayerStatus;

	typedef struct SPartyMemberInfo
	{
		SPartyMemberInfo(DWORD _dwPID, const char* c_szName) : dwPID(_dwPID), strName(c_szName), dwVID(0) {}

		DWORD dwVID;
		DWORD dwPID;
		std::string strName;
		BYTE byState;
		BYTE byHPPercentage;
		short sAffects[PARTY_AFFECT_SLOT_MAX_NUM];
	} TPartyMemberInfo;

	enum EPartyRole
	{
		PARTY_ROLE_NORMAL,
		PARTY_ROLE_LEADER,
		PARTY_ROLE_ATTACKER,
		PARTY_ROLE_TANKER,
		PARTY_ROLE_BUFFER,
		PARTY_ROLE_SKILL_MASTER,
		PARTY_ROLE_BERSERKER,
		PARTY_ROLE_DEFENDER,
		PARTY_ROLE_MAX_NUM,
	};

	enum
	{
		SKILL_NORMAL,
		SKILL_MASTER,
		SKILL_GRAND_MASTER,
		SKILL_PERFECT_MASTER,
	};

	struct SAutoPotionInfo
	{
		SAutoPotionInfo() : bActivated(false), totalAmount(0), currentAmount(0) {}

		bool bActivated;
		long currentAmount;
		long totalAmount;
		long inventorySlotIndex;
	};

	enum EAutoPotionType
	{
		AUTO_POTION_TYPE_HP = 0,
		AUTO_POTION_TYPE_SP = 1,
		AUTO_POTION_TYPE_NUM
	};

#if defined(ENABLE_MOVE_COSTUME_ATTR)
	typedef std::map<int, int> TMoveCostumeAttrs;
#endif

public:
	CPythonPlayer(void);
	virtual ~CPythonPlayer(void);

	void PickCloseMoney();
	void PickCloseItem();
	void PickAllCloseItems();
#if defined(ENABLE_CLOSE_ITEM_TEXT_TAIL_COLOR)
	DWORD __GetPickableDistance();
#endif

	void SetGameWindow(PyObject* ppyObject);

	void SetObserverMode(bool isEnable);
	bool IsObserverMode();

	void SetQuickCameraMode(bool isEnable);

	void SetAttackKeyState(bool isPress);

	void NEW_GetMainActorPosition(TPixelPosition* pkPPosActor);

	bool RegisterEffect(DWORD dwEID, const char* c_szEftFileName, bool isCache);

	bool NEW_SetMouseState(int eMBType, int eMBState);
	bool NEW_SetMouseFunc(int eMBType, int eMBFunc);
	int NEW_GetMouseFunc(int eMBT);
	void NEW_SetMouseMiddleButtonState(int eMBState);

	void NEW_SetAutoCameraRotationSpeed(float fRotSpd);
	void NEW_ResetCameraRotation();

	void NEW_SetSingleDirKeyState(int eDirKey, bool isPress);
	void NEW_SetSingleDIKKeyState(int eDIKKey, bool isPress);
	void NEW_SetMultiDirKeyState(bool isLeft, bool isRight, bool isUp, bool isDown);

	void NEW_Attack();
	void NEW_Fishing();
	bool NEW_CancelFishing();

	void NEW_LookAtFocusActor();
	bool NEW_IsAttackableDistanceFocusActor();

	bool NEW_MoveToDestPixelPositionDirection(const TPixelPosition& c_rkPPosDst);
	bool NEW_MoveToMousePickedDirection();
	bool NEW_MoveToMouseScreenDirection();
	bool NEW_MoveToDirection(float fDirRot);
	void NEW_Stop();

	// Reserved
	bool NEW_IsEmptyReservedDelayTime(float fElapsedtime);

	// Dungeon
	void SetDungeonDestinationPosition(int ix, int iy);
	void AlarmHaveToGo();

	CInstanceBase* NEW_FindActorPtr(DWORD dwVID);
	CInstanceBase* NEW_GetMainActorPtr();

	// flying target set
	void Clear();
	void ClearSkillDict();
	void NEW_ClearSkillData(bool bAll = false);

	void Update();

	// Play Time
	DWORD GetPlayTime();
	void SetPlayTime(DWORD dwPlayTime);

	// System
	void SetMainCharacterIndex(int iIndex);

	DWORD GetMainCharacterIndex();
	bool IsMainCharacterIndex(DWORD dwIndex);
	DWORD GetGuildID();
	void NotifyDeletingCharacterInstance(DWORD dwVID);
	void NotifyCharacterDead(DWORD dwVID);
	void NotifyCharacterUpdate(DWORD dwVID);
	void NotifyDeadMainCharacter();
	void NotifyChangePKMode();
#if defined(ENABLE_SKILL_COOLTIME_UPDATE)
	void ResetSkillCoolTimes();
#endif

	// Player Status
	const char* GetName();
	void SetName(const char* name);

	void SetRace(DWORD dwRace);
	DWORD GetRace();

	void SetWeaponPower(DWORD dwMinPower, DWORD dwMaxPower, DWORD dwMinMagicPower, DWORD dwMaxMagicPower, DWORD dwAddPower);
	void SetStatus(DWORD dwType, long long llValue);
	long long GetStatus(DWORD dwType);

	// Item
	void MoveItemData(TItemPos SrcCell, TItemPos DstCell);
	void SetItemData(TItemPos Cell, const TItemData& c_rkItemInst);
	const TItemData* GetItemData(TItemPos Cell) const;
	void SetItemCount(TItemPos Cell, WORD wCount);
#if defined(ENABLE_SET_ITEM)
	void SetItemSetValue(TItemPos Cell, uint8_t set_value);
	uint8_t GetItemSetValue(TItemPos Cell);
#endif
#if defined(ENABLE_SOUL_BIND_SYSTEM)
	void SetItemUnbindTime(TItemPos Cell, DWORD dwUnbindSecondsLeft);
	int GetItemUnbindTime(TItemPos Cell);
#endif

	void SetItemMetinSocket(TItemPos Cell, DWORD dwMetinSocketIndex, DWORD dwMetinNumber);
#if defined(ENABLE_APPLY_RANDOM)
	void SetItemApplyRandom(TItemPos Cell, DWORD dwApplyIndex, WORD wType, short sValue);
#endif
#if defined(ENABLE_ITEM_VALUE10)
	void SetItemMinMaxValue(TItemPos Cell, DWORD dwApplyIndex, long iSocValue);
#endif
	void SetItemAttribute(TItemPos Cell, DWORD dwAttrIndex, WORD wType, short sValue);
	DWORD GetItemIndex(TItemPos Cell);
	int GetItemSlotIndex(DWORD dwVnum);
	DWORD GetItemFlags(TItemPos Cell);
	DWORD GetItemAntiFlags(TItemPos Cell);
	BYTE GetItemTypeBySlot(TItemPos Cell);
	BYTE GetItemSubTypeBySlot(TItemPos Cell);
	DWORD GetItemCount(TItemPos Cell);
#if defined(ENABLE_CUBE_RENEWAL) && defined(ENABLE_SET_ITEM)
	DWORD GetItemCountByVnum(DWORD dwVnum, bool bIgnoreSetValue);
#else
	DWORD GetItemCountByVnum(DWORD dwVnum);
#endif
	DWORD GetItemMetinSocket(TItemPos Cell, DWORD dwMetinSocketIndex);
#if defined(ENABLE_APPLY_RANDOM)
	void GetItemApplyRandom(TItemPos Cell, DWORD dwApplySlotIndex, WORD* pwType, short* psValue);
#endif
#if defined(ENABLE_ITEM_VALUE10)
	long GetItemMinMaxValue(TItemPos Cell, DWORD dwSlotIndex);
#endif
	void GetItemAttribute(TItemPos Cell, DWORD dwAttrSlotIndex, WORD* pwType, short* psValue);
#if defined(ENABLE_REFINE_ELEMENT)
	void SetItemRefineElement(TItemPos itemPos, DWORD dwRefineElement);
	DWORD GetItemRefineElement(TItemPos itemPos);
#endif
	void SendClickItemPacket(DWORD dwIID);

	void RequestAddLocalQuickSlot(BYTE bLocalSlotIndex, BYTE bWndType, WORD wWndItemPos);
	void RequestAddToEmptyLocalQuickSlot(BYTE bWndType, WORD wWndItemPos);
	void RequestMoveGlobalQuickSlotToLocalQuickSlot(BYTE bGlobalSrcSlotIndex, BYTE bLocalDstSlotIndex);
	void RequestDeleteGlobalQuickSlot(BYTE bGlobalSlotIndex);
	void RequestUseLocalQuickSlot(BYTE bLocalSlotIndex);
	BYTE LocalQuickSlotIndexToGlobalQuickSlotIndex(BYTE bLocalSlotIndex);

	void GetGlobalQuickSlotData(BYTE bGlobalSlotIndex, BYTE* pbWndType, WORD* pwWndItemPos);
#ifdef ENABLE_QUICKSLOT_IMPROVE
	void RequestAddGlobalQuickSlot(DWORD dwGlobalSlotIndex, DWORD dwWndType, DWORD dwWndItemPos);
	void RequestMoveGlobalQuickSlot(DWORD dwGlobalSrcSlotIndex, DWORD dwGlobalDstSlotIndex);
	void RequestUseGlobalQuickSlot(DWORD dwGlobalSlotIndex);
#endif
	void GetLocalQuickSlotData(BYTE bSlotPos, BYTE* pbWndType, WORD* pwWndItemPos);
	void RemoveQuickSlotByValue(BYTE bType, WORD wPosition);

	char IsItem(TItemPos SlotIndex);

#if defined(ENABLE_NEW_EQUIPMENT_SYSTEM)
	bool IsBeltInventorySlot(TItemPos Cell);
#endif
#if defined(ENABLE_SPECIAL_INVENTORY_SYSTEM)
	bool IsSkillBookInventorySlot(TItemPos Cell);
	bool IsUpgradeItemsInventorySlot(TItemPos Cell);
	bool IsStoneInventorySlot(TItemPos Cell);
	bool IsGiftBoxInventorySlot(TItemPos Cell);
#endif
	bool IsInventorySlot(TItemPos SlotIndex);
	bool IsEquipmentSlot(TItemPos SlotIndex);

	bool IsEquipItemInSlot(TItemPos iSlotIndex);

#if defined(ENABLE_MOVE_COSTUME_ATTR)
	void SetItemCombinationWindowActivedItemSlot(int selectSlot, int slotIndex);
	int GetInvenSlotAttachedToConbWindowSlot(int selectSlot);
	int GetConbWindowSlotByAttachedInvenSlot(int slotIndex);
#endif

	// Quickslot
	int GetQuickPage();
	void SetQuickPage(BYTE nPageIndex);
#ifdef ENABLE_QUICKSLOT_IMPROVE
	bool IsQuickSlotExpanded() const;
	void SetQuickSlotExpanded(bool isExpanded);
#endif
	void AddQuickSlot(BYTE QuickslotIndex, BYTE IconType, WORD IconPosition);
	void DeleteQuickSlot(BYTE QuickslotIndex);
	void MoveQuickSlot(BYTE Source, BYTE Target);

	// Skill
	void SetSkill(DWORD dwSlotIndex, DWORD dwSkillIndex);
	bool GetSkillSlotIndex(DWORD dwSkillIndex, DWORD* pdwSlotIndex);
	int GetSkillIndex(DWORD dwSlotIndex);
	int GetSkillGrade(DWORD dwSlotIndex);
	int GetSkillLevel(DWORD dwSlotIndex);
	float GetSkillCurrentEfficientPercentage(DWORD dwSlotIndex);
	float GetSkillNextEfficientPercentage(DWORD dwSlotIndex);
	void SetSkillLevel(DWORD dwSlotIndex, DWORD dwSkillLevel);
	void SetSkillLevel_(DWORD dwSkillIndex, DWORD dwSkillGrade, DWORD dwSkillLevel);
	BOOL IsToggleSkill(DWORD dwSlotIndex);
	void ClickSkillSlot(DWORD dwSlotIndex);
	void ChangeCurrentSkillNumberOnly(DWORD dwSlotIndex);
	bool FindSkillSlotIndexBySkillIndex(DWORD dwSkillIndex, DWORD* pdwSkillSlotIndex);

	void SetSkillCoolTime(DWORD dwSkillIndex);
	void EndSkillCoolTime(DWORD dwSkillIndex);

	float GetSkillCoolTime(DWORD dwSlotIndex);
	float GetSkillElapsedCoolTime(DWORD dwSlotIndex);
	BOOL IsSkillActive(DWORD dwSlotIndex);
	BOOL IsSkillCoolTime(DWORD dwSlotIndex);
	void UseGuildSkill(DWORD dwSkillSlotIndex);
	bool AffectIndexToSkillSlotIndex(UINT uAffect, DWORD* pdwSkillSlotIndex);
	bool AffectIndexToSkillIndex(DWORD dwAffectIndex, DWORD* pdwSkillIndex);

	void SetAffect(UINT uAffect);
	void ResetAffect(UINT uAffect);
	void ClearAffects();

	// Target
	void SetTarget(DWORD dwVID, BOOL bForceChange = TRUE);
	void OpenCharacterMenu(DWORD dwVictimActorID);
	DWORD GetTargetVID();
#if defined(ENABLE_TAB_NEXT_TARGET)
	void SelectNearTarget();
#endif

	// Party
	void ExitParty();
	void AppendPartyMember(DWORD dwPID, const char* c_szName);
	void LinkPartyMember(DWORD dwPID, DWORD dwVID);
	void UnlinkPartyMember(DWORD dwPID);
	void UpdatePartyMemberInfo(DWORD dwPID, BYTE byState, BYTE byHPPercentage);
	void UpdatePartyMemberAffect(DWORD dwPID, BYTE byAffectSlotIndex, short sAffectNumber);
	void RemovePartyMember(DWORD dwPID);
	bool IsPartyMemberByVID(DWORD dwVID);
	bool IsPartyMemberByName(const char* c_szName);
	bool GetPartyMemberPtr(DWORD dwPID, TPartyMemberInfo** ppPartyMemberInfo);
	bool PartyMemberPIDToVID(DWORD dwPID, DWORD* pdwVID);
	bool PartyMemberVIDToPID(DWORD dwVID, DWORD* pdwPID);
	bool IsSamePartyMember(DWORD dwVID1, DWORD dwVID2);

	// Fight
	void RememberChallengeInstance(DWORD dwVID);
	void RememberRevengeInstance(DWORD dwVID);
	void RememberCantFightInstance(DWORD dwVID);
	void ForgetInstance(DWORD dwVID);
	bool IsChallengeInstance(DWORD dwVID);
	bool IsRevengeInstance(DWORD dwVID);
	bool IsCantFightInstance(DWORD dwVID);

	// Private Shop
	void OpenPrivateShop();
	void ClosePrivateShop();
	bool IsOpenPrivateShop();

	// Escape Option
	bool IsDead();
	bool IsPoly();

#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
	// Acce
	void SetAcceRefineWindowOpen(BYTE bSet) { m_isOpenAcceRefineWindow = bSet; };
	BOOL GetAcceRefineWindowOpen() { return m_isOpenAcceRefineWindow; }
#endif

#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
	// Change Look
public:
	void ClearChangeLook(const bool bClearEffect = false);

	void SetItemTransmutationVnum(TItemPos& Cell, const DWORD blVnum);
	DWORD GetItemChangeLookVnum(TItemPos& Cell) const;

	void SetChangeLookWindowOpen(const bool c_bOpen);
	bool GetChangeLookWindowOpen() const;

	void SetChangeLookWindowType(const BYTE c_bType);
	BYTE GetChangeLookWindowType() const;

	void SetChangeLookItemData(TPacketGCChangeLookSet& rData);
	TPacketGCChangeLookSet* GetChangeLookItemData(const BYTE c_bSlotIndex);
	void DelChangeLookItemData(const BYTE c_bSlotIndex, const bool c_bClearEffect = false);

	void SetChangeLookFreeItemData(TPacketGCChangeLookSet& rData);
	TPacketGCChangeLookSet* GetChangeLookFreeItemData();
	void DelChangeLookFreeItemData(const bool c_bClearEffect = false);

protected:
	bool m_bIsChangeLookWindowOpen;
	BYTE m_bChangeLookWindowType;
	TPacketGCChangeLookSet m_ChangeLookSlot[static_cast<BYTE>(EChangeLookSlots::CHANGE_LOOK_SLOT_MAX)];
	TPacketGCChangeLookSet m_ChangeLookFreeYangItemSlot;
public:
#endif

#if defined(ENABLE_KEYCHANGE_SYSTEM)
	// Keyboard Controls
public:
	void OpenKeyChangeWindow();
	void IsOpenKeySettingWindow(BOOL bSet) { m_isOpenKeySettingWindow = bSet; };

	void KeySetting(int iKey, int iKeyFunction) { m_keySettingMap[iKey] = iKeyFunction; }
	void KeySettingClear() { m_keySettingMap.clear(); }

	void OnKeyDown(int iKey);
	void OnKeyUp(int iKey);

	using KeySettingMap = std::map<int, int>;
private:
	int m_iKeyBuffer;
	BOOL m_isOpenKeySettingWindow;
	KeySettingMap m_keySettingMap;
public:
#endif

	// Stamina
	void StartStaminaConsume(DWORD dwConsumePerSec, DWORD dwCurrentStamina);
	void StopStaminaConsume(DWORD dwCurrentStamina);

	// PK Mode
	DWORD GetPKMode();

	// Combo
	void SetComboSkillFlag(BOOL bFlag);

	// System
	void SetMovableGroundDistance(float fDistance);

	// Emotion
	void ActEmotion(DWORD dwEmotionID);
	void StartEmotionProcess();
	void EndEmotionProcess();

#if defined(ENABLE_FISHING_RENEWAL)
	void SetFishingGameConfirmationKey(uint32_t key)
	{
		m_fishingConfirmationKey = key;
	}

	uint32_t GetFishingGameConfirmationKey() const
	{
		return m_fishingConfirmationKey;
	}
#endif

	// Dragon Soul
	bool IsDSPageFull(BYTE page);

#if defined(ENABLE_GEM_SYSTEM)
public:
	void ClearGemShopItemVector() noexcept { m_GemItemsMap.clear(); }
	void SetGemShopItemData(BYTE slotIndex, const TGemShopItem& rItemInstance);
	bool GetGemShopItemData(BYTE slotIndex, const TGemShopItem** ppGemItemInfo);

	void SetGemShopRefreshTime(int refreshTime) noexcept { m_pRefreshTime = refreshTime; }
	int GetGemShopRefreshTime() noexcept { return m_pRefreshTime; }

	void SetOpenGemShopWindow(bool isOpen);
	bool IsOpenGemShopWindow();

	void SetGemShopOpenSlotCount(BYTE count) noexcept { bGemShopOpenSlotCount = count; };
	BYTE GetGemShopOpenSlotCount() noexcept { return bGemShopOpenSlotCount; };

	void SetGemShopOpenSlotItemCount(BYTE slot, BYTE count) noexcept { bGemShopOpenSlotItemCount[slot] = count; };
	BYTE GetGemShopOpenSlotItemCount(BYTE slot) noexcept { return bGemShopOpenSlotItemCount[slot]; };

	void SetGemShopSlotAdd(BYTE slotIndex, BYTE status);

protected:
	std::map<BYTE, TGemShopItem> m_GemItemsMap;
	int m_pRefreshTime;
	bool m_isOpenGemShopWindow;

	uint8_t bGemShopOpenSlotCount;
	uint8_t bGemShopOpenSlotItemCount[GEM_SHOP_HOST_ITEM_MAX_NUM];
#endif

public:
	// Function Only For Console System
	BOOL __ToggleCoolTime();
	BOOL __ToggleLevelLimit();

	__inline const SAutoPotionInfo& GetAutoPotionInfo(int type) const { return m_kAutoPotionInfo[type]; }
	__inline SAutoPotionInfo& GetAutoPotionInfo(int type) { return m_kAutoPotionInfo[type]; }
	__inline void SetAutoPotionInfo(int type, const SAutoPotionInfo& info) { m_kAutoPotionInfo[type] = info; }

protected:
	TQuickSlot& __RefLocalQuickSlot(BYTE SlotIndex);
	TQuickSlot& __RefGlobalQuickSlot(BYTE SlotIndex);

	DWORD __GetLevelAtk();
	DWORD __GetStatAtk();
	DWORD __GetWeaponAtk(DWORD dwWeaponPower);
	DWORD __GetTotalAtk(DWORD dwWeaponPower, DWORD dwRefineBonus);
	DWORD __GetRaceStat();
	DWORD __GetHitRate();
	DWORD __GetEvadeRate();

	void __UpdateBattleStatus();

	void __DeactivateSkillSlot(DWORD dwSlotIndex);
	void __ActivateSkillSlot(DWORD dwSlotIndex);

	void __OnPressSmart(CInstanceBase& rkInstMain, bool isAuto);
	void __OnClickSmart(CInstanceBase& rkInstMain, bool isAuto);

	void __OnPressItem(CInstanceBase& rkInstMain, DWORD dwPickedItemID);
	void __OnPressActor(CInstanceBase& rkInstMain, DWORD dwPickedActorID, bool isAuto);
	void __OnPressGround(CInstanceBase& rkInstMain, const TPixelPosition& c_rkPPosPickedGround);
	void __OnPressScreen(CInstanceBase& rkInstMain);

	void __OnClickActor(CInstanceBase& rkInstMain, DWORD dwPickedActorID, bool isAuto);
	void __OnClickItem(CInstanceBase& rkInstMain, DWORD dwPickedItemID);
	void __OnClickGround(CInstanceBase& rkInstMain, const TPixelPosition& c_rkPPosPickedGround);

	bool __IsMovableGroundDistance(CInstanceBase& rkInstMain, const TPixelPosition& c_rkPPosPickedGround);

	bool __GetPickedActorPtr(CInstanceBase** pkInstPicked);

	bool __GetPickedActorID(DWORD* pdwActorID);
	bool __GetPickedItemID(DWORD* pdwItemID);
	bool __GetPickedGroundPos(TPixelPosition* pkPPosPicked);

	void __ClearReservedAction();
	void __ReserveClickItem(DWORD dwItemID);
	void __ReserveClickActor(DWORD dwActorID);
	void __ReserveClickGround(const TPixelPosition& c_rkPPosPickedGround);
	void __ReserveUseSkill(DWORD dwActorID, DWORD dwSkillSlotIndex, DWORD dwRange);

	void __ReserveProcess_ClickActor();

	void __ShowPickedEffect(const TPixelPosition& c_rkPPosPickedGround);
	void __SendClickActorPacket(CInstanceBase& rkInstVictim);

	void __ClearAutoAttackTargetActorID();
	void __SetAutoAttackTargetActorID(DWORD dwActorID);

	void NEW_ShowEffect(int dwEID, TPixelPosition kPPosDst);

	void NEW_SetMouseSmartState(int eMBS, bool isAuto);
	void NEW_SetMouseMoveState(int eMBS);
	void NEW_SetMouseCameraState(int eMBS);
	void NEW_GetMouseDirRotation(float fScrX, float fScrY, float* pfDirRot);
	void NEW_GetMultiKeyDirRotation(bool isLeft, bool isRight, bool isUp, bool isDown, float* pfDirRot);

	float GetDegreeFromDirection(int iUD, int iLR);
	float GetDegreeFromPosition(int ix, int iy, int iHalfWidth, int iHalfHeight);

	bool CheckCategory(int iCategory);
	bool CheckAbilitySlot(int iSlotIndex);

	void RefreshKeyWalkingDirection();
	void NEW_RefreshMouseWalkingDirection();

	// Instances
	void RefreshInstances();

	bool __CanShot(CInstanceBase& rkInstMain, CInstanceBase& rkInstTarget);
	bool __CanUseSkill();

	bool __CanMove();

	bool __CanAttack();
	bool __CanChangeTarget();

	bool __CheckSkillUsable(DWORD dwSlotIndex);
	void __UseCurrentSkill();
	void __UseChargeSkill(DWORD dwSkillSlotIndex);
	bool __UseSkill(DWORD dwSlotIndex);
	bool __CheckSpecialSkill(DWORD dwSkillIndex);

	bool __CheckRestSkillCoolTime(DWORD dwSkillSlotIndex);
	bool __CheckShortLife(TSkillInstance& rkSkillInst, CPythonSkill::TSkillData& rkSkillData);
	bool __CheckShortMana(TSkillInstance& rkSkillInst, CPythonSkill::TSkillData& rkSkillData);
	bool __CheckShortArrow(TSkillInstance& rkSkillInst, CPythonSkill::TSkillData& rkSkillData);
	bool __CheckDashAffect(CInstanceBase& rkInstMain);

	void __SendUseSkill(DWORD dwSkillSlotIndex, DWORD dwTargetVID);
	void __RunCoolTime(DWORD dwSkillSlotIndex);

	BYTE __GetSkillType(DWORD dwSkillSlotIndex);

	bool __IsReservedUseSkill(DWORD dwSkillSlotIndex);
	bool __IsMeleeSkill(CPythonSkill::TSkillData& rkSkillData);
	bool __IsChargeSkill(CPythonSkill::TSkillData& rkSkillData);
	DWORD __GetSkillTargetRange(CPythonSkill::TSkillData& rkSkillData);
	bool __SearchNearTarget();
	bool __IsUsingChargeSkill();

	bool __ProcessEnemySkillTargetRange(CInstanceBase& rkInstMain, CInstanceBase& rkInstTarget, CPythonSkill::TSkillData& rkSkillData, DWORD dwSkillSlotIndex);

	// Item
	bool __HasEnoughArrow();
	bool __HasItem(DWORD dwItemID);
#if !defined(ENABLE_CLOSE_ITEM_TEXT_TAIL_COLOR)
	DWORD __GetPickableDistance();
#endif

	// Target
	CInstanceBase* __GetTargetActorPtr();
	void __ClearTarget();
	DWORD __GetTargetVID();
	void __SetTargetVID(DWORD dwVID);
	bool __IsSameTargetVID(DWORD dwVID);
	bool __IsTarget();
	bool __ChangeTargetToPickedInstance();

	CInstanceBase* __GetSkillTargetInstancePtr(CPythonSkill::TSkillData& rkSkillData);
	CInstanceBase* __GetAliveTargetInstancePtr();
	CInstanceBase* __GetDeadTargetInstancePtr();

	BOOL __IsRightButtonSkillMode();

	// Update
	void __Update_AutoAttack();
	void __Update_NotifyGuildAreaEvent();

	// Emotion
	BOOL __IsProcessingEmotion();
	
#if defined(ENABLE_PREMIUM_PRIVATE_SHOP)
public:
	void __OnClickPrivateShop(DWORD dwPickedPrivateShopID);
	void __OnPressPrivateShop(CInstanceBase& rkInstMain, DWORD dwPickedPrivateShopID);
	void SendClickPrivateShopPacket(DWORD dwPrivateShopID);

	bool __GetPickedPrivateShopID(DWORD* pdwPrivateShopID);
	void __ReserveClickPrivateShop(DWORD dwPrivateShopID);
private:
	DWORD m_dwPSIDReserved;
#endif

protected:
	PyObject* m_ppyGameWindow;

	// Client Player Data
	std::map<DWORD, DWORD> m_skillSlotDict;
	std::string m_stName;
	DWORD m_dwMainCharacterIndex;
	DWORD m_dwRace;
	DWORD m_dwWeaponMinPower;
	DWORD m_dwWeaponMaxPower;
	DWORD m_dwWeaponMinMagicPower;
	DWORD m_dwWeaponMaxMagicPower;
	DWORD m_dwWeaponAddPower;

	// Todo
	DWORD m_dwSendingTargetVID;
	float m_fTargetUpdateTime;

	// Attack
	DWORD m_dwAutoAttackTargetVID;

	// NEW_Move
	EMode m_eReservedMode;
	float m_fReservedDelayTime;

	float m_fMovDirRot;

	bool m_isUp;
	bool m_isDown;
	bool m_isLeft;
	bool m_isRight;
	bool m_isAtkKey;
	bool m_isDirKey;
	bool m_isCmrRot;
	bool m_isSmtMov;
	bool m_isDirMov;

	float m_fCmrRotSpd;

	TPlayerStatus m_playerStatus;

	UINT m_iComboOld;
	DWORD m_dwVIDReserved;
	DWORD m_dwIIDReserved;

	DWORD m_dwcurSkillSlotIndex;
	DWORD m_dwSkillSlotIndexReserved;
	DWORD m_dwSkillRangeReserved;

	TPixelPosition m_kPPosInstPrev;
	TPixelPosition m_kPPosReserved;

	// Emotion
	BOOL m_bisProcessingEmotion;

	// Dungeon
	BOOL m_isDestPosition;
	int m_ixDestPos;
	int m_iyDestPos;
	int m_iLastAlarmTime;

	// Party
	std::map<DWORD, TPartyMemberInfo> m_PartyMemberMap;

	// PVP
	std::set<DWORD> m_ChallengeInstanceSet;
	std::set<DWORD> m_RevengeInstanceSet;
	std::set<DWORD> m_CantFightInstanceSet;

	// Private Shop
	bool m_isOpenPrivateShop;
	bool m_isObserverMode;

#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
	// Acce
	bool m_isOpenAcceRefineWindow;
#endif

	// Stamina
	BOOL m_isConsumingStamina;
	float m_fCurrentStamina;
	float m_fConsumeStaminaPerSec;

	// Guild
	DWORD m_inGuildAreaID;

	// System
	BOOL m_sysIsCoolTime;
	BOOL m_sysIsLevelLimit;

#if defined(ENABLE_MOVE_COSTUME_ATTR)
	// ItemComb
	TMoveCostumeAttrs m_tMoveCostumeAttrs;
#endif

protected:
	// Game Cursor Data
	TPixelPosition m_MovingCursorPosition;
	float m_fMovingCursorSettingTime;
	DWORD m_adwEffect[EFFECT_NUM];

	DWORD m_dwVIDPicked;
	DWORD m_dwIIDPicked;
	int m_aeMBFButton[MBT_NUM];

	DWORD m_dwTargetVID;
	DWORD m_dwTargetEndTime;
	DWORD m_dwPlayTime;

	SAutoPotionInfo m_kAutoPotionInfo[AUTO_POTION_TYPE_NUM];

protected:
	float MOVABLE_GROUND_DISTANCE;

private:
#if defined(ENABLE_FISHING_RENEWAL)
	uint32_t m_fishingConfirmationKey{0};
#endif
	std::map<DWORD, DWORD> m_kMap_dwAffectIndexToSkillIndex;

protected:
	bool m_isOpenSafeBox; // Safebox
	bool m_isOpenMall; // Mall

public:
	// Safebox
	void SetOpenSafeBox(bool isOpen) noexcept { m_isOpenSafeBox = isOpen; };
	bool IsOpenSafeBox() const noexcept { return m_isOpenSafeBox; };

	// Mall
	void SetOpenMall(bool isOpen) noexcept { m_isOpenMall = isOpen; };
	bool IsOpenMall() const noexcept { return m_isOpenMall; };

public:
	void AddAffect(DWORD dwType, TPacketAffectElement kElem);
	void RemoveAffect(DWORD dwType, DWORD dwApplyOn);

	int GetAffectDataIndex(DWORD dwType, DWORD dwApplyOn);
	long GetAffectDuration(DWORD dwType);

	using TAffectDataVector = std::vector<TPacketAffectElement>;
	TAffectDataVector GetAffectDataVector(DWORD dwType);

protected:
	TAffectDataVector m_vecAffectData;

#if defined(ENABLE_AURA_COSTUME_SYSTEM)
public:
	enum EItemAuraSockets
	{
		ITEM_SOCKET_AURA_DRAIN_ITEM_VNUM,
		ITEM_SOCKET_AURA_CURRENT_LEVEL,
		ITEM_SOCKET_AURA_BOOST,
	};

	enum EItemAuraMaterialValues
	{
		ITEM_VALUE_AURA_MATERIAL_EXP,
	};

	enum EItemAuraBoostValues
	{
		ITEM_VALUE_AURA_BOOST_PERCENT,
		ITEM_VALUE_AURA_BOOST_TIME,
		ITEM_VALUE_AURA_BOOST_UNLIMITED,
	};

private:
	typedef struct SAuraRefineInfo
	{
		BYTE bAuraRefineInfoLevel;
		BYTE bAuraRefineInfoExpPercent;
	} TAuraRefineInfo;

	std::vector<TItemData> m_AuraItemInstanceVector;

protected:
	bool m_bAuraWindowOpen;
	BYTE m_bOpenedAuraWindowType;
	TItemPos m_AuraRefineActivatedCell[AURA_SLOT_MAX];
	TAuraRefineInfo m_bAuraRefineInfo[AURA_REFINE_INFO_SLOT_MAX];

	void __ClearAuraRefineWindow();

public:
	void SetAuraRefineWindowOpen(BYTE wndType);
	BYTE GetAuraRefineWindowType() const { return m_bOpenedAuraWindowType; };

	bool IsAuraRefineWindowOpen() const { return m_bAuraWindowOpen; }
	bool IsAuraRefineWindowEmpty();

	void SetAuraRefineInfo(BYTE bAuraRefineInfoSlot, BYTE bAuraRefineInfoLevel, BYTE bAuraRefineInfoExpPercent);
	BYTE GetAuraRefineInfoLevel(BYTE bAuraRefineInfoSlot);
	BYTE GetAuraRefineInfoExpPct(BYTE bAuraRefineInfoSlot);

	void SetAuraItemData(BYTE bSlotIndex, const TItemData& rItemInstance);
	void DelAuraItemData(BYTE bSlotIndex);

	BYTE FineMoveAuraItemSlot();
	BYTE GetAuraCurrentItemSlotCount();

	BOOL GetAuraItemDataPtr(BYTE bSlotIndex, TItemData** ppInstance);

	void SetActivatedAuraSlot(BYTE bSlotIndex, TItemPos ItemCell);
	BYTE FindActivatedAuraSlot(TItemPos ItemCell);
	TItemPos FindUsingAuraSlot(DWORD bSlotIndex);
#endif

#if defined(ENABLE_GROWTH_PET_SYSTEM)
protected:
	uint32_t PetAttrChangeSlot[3];

protected:
	bool m_isOpenPetHatchingWindow;
	bool m_isOpenPetFeedWindow;

public:
	// Growth Pet System
	void SetOpenPetHatchingWindow(bool isOpen);
	bool IsOpenPetHatchingWindow();

	void SetOpenPetFeedWindow(bool isOpen);
	bool IsOpenPetFeedWindow();

	// Pet Attr Determine
	void SetItemAttrChangeWindowActivedItemSlot(uint32_t iSlot, uint32_t iIndex);
	uint32_t GetAttrChangeWindowSlotByAttachedInvenSlot(uint32_t dwType);

public:
	void SetPetInfo(TGrowthPetInfo pet_info);
	TGrowthPetInfo GetPetInfo(uint32_t pet_id);

	void SetActivePetItemID(uint32_t dwActivePetItemID) noexcept { m_dwActivePetItemID = dwActivePetItemID; };
	uint32_t GetActivePetItemID() const noexcept { return m_dwActivePetItemID; };

	void SetActivePetItemVnum(uint32_t dwActivePetItemVnum) noexcept { m_dwActivePetItemVnum = dwActivePetItemVnum; };
	uint32_t GetActivePetItemVnum() const noexcept { return m_dwActivePetItemVnum; };

protected:
	std::unordered_map<uint32_t, TGrowthPetInfo> m_GrowthPetInfo;
	uint32_t m_dwActivePetItemID;
	uint32_t m_dwActivePetItemVnum;
#endif

#if defined(ENABLE_CUBE_RENEWAL)
protected:
	bool m_isOpenCubeRenewal;

public:
	// Safebox
	void SetOpenCubeRenewal(bool isOpen) { m_isOpenCubeRenewal = isOpen; };
	bool IsOpenCubeRenewal() const { return m_isOpenCubeRenewal; };
#endif

#if defined(ENABLE_TREASURE_HUNT)
public:
	void SetTreasureHuntEnable(DWORD dwEnable) { m_dwTreasureHuntEnable = dwEnable; }
	DWORD GetTreasureHuntEnable() const { return m_dwTreasureHuntEnable; }
protected:
	DWORD m_dwTreasureHuntEnable;
#endif
};

extern const int c_iFastestSendingCount;
extern const int c_iSlowestSendingCount;
extern const float c_fFastestSendingDelay;
extern const float c_fSlowestSendingDelay;
extern const float c_fRotatingStepTime;

extern const float c_fComboDistance;
extern const float c_fPickupDistance;
extern const float c_fClickDistance;
