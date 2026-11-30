#ifndef __INC_DRAGON_SOUL_H__
#define __INC_DRAGON_SOUL_H__

#include "../../common/length.h"

class CHARACTER;
class CItem;

class DragonSoulTable;

class DSManager : public singleton<DSManager>
{
public:
	DSManager();
	~DSManager();
	bool ReadDragonSoulTableFile(const char* c_pszFileName);

	void GetDragonSoulInfo(DWORD dwVnum, OUT BYTE& bType, OUT BYTE& bGrade, OUT BYTE& bStep, OUT BYTE& bRefine) const;
	WORD GetBasePosition(const LPITEM pItem) const;
	bool IsValidCellForThisItem(const LPITEM pItem, const TItemPos& Cell) const;
	int GetDuration(const LPITEM pItem) const;

	bool ExtractDragonHeart(LPCHARACTER ch, LPITEM pItem, LPITEM pExtractor = NULL);
	bool PullOut(LPCHARACTER ch, TItemPos DestCell, IN OUT LPITEM& pItem, LPITEM pExtractor = NULL);

	bool DoRefineGrade(LPCHARACTER ch, TItemPos(&aItemPoses)[DRAGON_SOUL_REFINE_GRID_SIZE]);
	bool DoRefineStep(LPCHARACTER ch, TItemPos(&aItemPoses)[DRAGON_SOUL_REFINE_GRID_SIZE]);
	bool DoRefineStrength(LPCHARACTER ch, TItemPos(&aItemPoses)[DRAGON_SOUL_REFINE_GRID_SIZE]);
#if defined(__DS_CHANGE_ATTR__)
	bool DoChangeAttribute(LPCHARACTER lpCh, TItemPos(&arItemPos)[DRAGON_SOUL_REFINE_GRID_SIZE]);
#endif

	bool DragonSoulItemInitialize(LPITEM pItem);
	bool HasActivedAllSlotsByPage(const LPCHARACTER ch, const BYTE bPageIndex = DRAGON_SOUL_DECK_0) const;

	bool IsTimeLeftDragonSoul(LPITEM pItem) const;
	int LeftTime(LPITEM pItem) const;
	bool ActivateDragonSoul(LPITEM pItem);
	bool DeactivateDragonSoul(LPITEM pItem, bool bSkipRefreshOwnerActiveState = false);
	bool IsActiveDragonSoul(LPITEM pItem) const;

#if defined(__DS_SET__)
	bool GetDSSetGrade(LPCHARACTER ch, uint8_t& iSetGrade);
	int GetDSSetValue(uint8_t iAttributeIndex, uint16_t iApplyType, uint32_t iVnum, uint8_t iSetGrade);
#endif

private:
	void SendRefineResultPacket(LPCHARACTER ch, BYTE bSubHeader, const TItemPos& pos);

	void RefreshDragonSoulState(LPCHARACTER ch);

	DWORD MakeDragonSoulVnum(BYTE bType, BYTE grade, BYTE step, BYTE refine);
	bool PutAttributes(LPITEM pDS);
	bool RefreshItemAttributes(LPITEM pItem);

	DragonSoulTable* m_pTable;
};

#endif // __INC_DRAGON_SOUL_H__
