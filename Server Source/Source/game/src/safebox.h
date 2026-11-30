#ifndef __INC_SAFEBOX_H__
#define __INC_SAFEBOX_H__

class CHARACTER;
class CItem;
class CGrid;

class CSafebox
{
public:
	CSafebox(LPCHARACTER pkChrOwner, int iSize, DWORD dwGold);
	~CSafebox();

	bool Add(DWORD dwPos, LPITEM pkItem);
	LPITEM Get(DWORD dwPos);
	LPITEM Remove(DWORD dwPos);
	void ChangeSize(int iSize);

#if defined(__EXTEND_SAFEBOX__)
	bool MoveItem(DWORD bCell, DWORD bDestCell, WORD count);
	LPITEM GetItem(DWORD bCell);
#else
	bool MoveItem(BYTE bCell, BYTE bDestCell, WORD count);
	LPITEM GetItem(BYTE bCell);
#endif

	void Save();

#if defined(__EXTEND_SAFEBOX__)
	bool IsEmpty(DWORD dwPos, DWORD bSize);
#else
	bool IsEmpty(DWORD dwPos, BYTE bSize);
#endif
#if defined(__SAFEBOX_IMPROVING__)
	int GetEmptySafebox(DWORD size);
#endif
	bool IsValidPosition(DWORD dwPos);

	void SetWindowMode(BYTE bWindowMode);
	unsigned int GetGridTotalSize() const;

protected:
	void __Destroy();

	LPCHARACTER m_pkChrOwner;
	LPITEM m_pkItems[SAFEBOX_MAX_NUM];
	CGrid* m_pkGrid;
	int m_iSize;
	long m_lGold;

	BYTE m_bWindowMode;
	std::vector<std::shared_ptr<CGrid>> v_Grid;
};

#endif // __INC_SAFEBOX_H__
