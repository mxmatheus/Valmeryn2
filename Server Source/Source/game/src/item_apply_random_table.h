#ifndef __INC_ITEM_APPLY_RANDOM_H__
#define __INC_ITEM_APPLY_RANDOM_H__

/**
* Title: Apply Random (Base Bonus)
* Author: Owsap
* Date: 2022.03.25
**/

#if defined(__ITEM_APPLY_RANDOM__)
enum EApplyRandom
{
	APPLY_RANDOM_PATH1 = 1,
	APPLY_RANDOM_PATH2,
	APPLY_RANDOM_MAX_PATHS,
	ITEM_REFINE_MAX_LEVEL = 15,
};

struct SApplyRandom
{
	SApplyRandom(EApplyTypes _ApplyType, std::string _ApplyValueGroupName) : ApplyType(_ApplyType), ApplyValueGroupName(_ApplyValueGroupName) {}
	EApplyTypes ApplyType;
	std::string ApplyValueGroupName;
};

class CGroupNode;
class CGroupTextParseTreeLoader;

class CApplyRandomTable
{
public:
	enum EGetType
	{
		GET_CURRENT,
		GET_PREVIOUS,
		GET_NEXT
	};

public:
	CApplyRandomTable();
	virtual ~CApplyRandomTable();

	bool ReadApplyRandomTableFile(const char* c_pszFileName);
	bool GetApplyRandom(uint8_t uiIndex, uint8_t uiLevel, uint16_t& uiApplyType, int32_t& iApplyValue, uint8_t& uiPath);
	int32_t GetApplyRandomValue(uint8_t uiIndex, uint8_t uiLevel, uint8_t uiPath, uint16_t uiApplyType);

public:
	using ApplyRandomVector = std::vector<SApplyRandom>;
	using ApplyRandomGroupMap = std::map<std::string, ApplyRandomVector>;

private:
	bool ReadApplyRandomMapper();
	bool ReadApplyRandomTypes();

	uint8_t GetApplyRandomPath(std::string stApplyValueGroupName) const;
	int32_t GetApplyRandomRowValue(std::string stApplyValueGroupName, uint8_t uiLevel, uint8_t uiPath) const;

private:
	CGroupTextParseTreeLoader* m_pLoader;
	std::string stFileName;

	CGroupNode* m_pApplyRandomValueTableNode;

	std::vector<std::string> m_vecApplyRandomGroups;
	ApplyRandomGroupMap m_mapApplyRandomGroup;
};

#endif // __INC_ITEM_APPLY_RANDOM_H__
#endif // __ITEM_APPLY_RANDOM__
