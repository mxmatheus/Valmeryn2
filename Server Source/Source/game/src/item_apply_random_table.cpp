/**
* Title: Apply Random
* Description: Generate a random bonus path.
* Author: Owsap
* Date: 2022.03.25
**/

#include "stdafx.h"

#if defined(__ITEM_APPLY_RANDOM__)
#include "group_text_parse_tree.h"
#include "item_apply_random_table.h"
#include "constants.h"

const std::string c_stApplyRandomTypeGroupName = "applyrandomtype";

bool CApplyRandomTable::ReadApplyRandomTableFile(const char* c_pszFileName)
{
	m_pLoader = new CGroupTextParseTreeLoader;
	CGroupTextParseTreeLoader& rkLoader = *m_pLoader;

	if (rkLoader.Load(c_pszFileName) == false)
		return false;

	if (!ReadApplyRandomMapper())
		return false;

	if (!ReadApplyRandomTypes())
		return false;

	m_pApplyRandomValueTableNode = rkLoader.GetGroup("applyrandomvalues");
	if (m_pApplyRandomValueTableNode)
		return true;

	return false;
}

bool CApplyRandomTable::ReadApplyRandomMapper()
{
	CGroupNode* pGroupNode = m_pLoader->GetGroup("applyrandommapper");
	if (pGroupNode == nullptr)
	{
		sys_err(0, "Group ApplyRandomMapper not found.");
		return false;
	}

	{
		std::size_t nSize = pGroupNode->GetRowCount();
		if (nSize == 0)
		{
			sys_err(0, "Group ApplyRandomMapper is Empty.");
			return false;
		}

		for (std::size_t n = 0; n < nSize; n++)
		{
			const CGroupNode::CGroupNodeRow* c_pRow;
			pGroupNode->GetRow(n, &c_pRow);

			std::string stGroupName;
			if (!c_pRow->GetValue("group_name", stGroupName))
			{
				sys_err(0, "In Group ApplyRandomMapper, Column Group_Name not found.");
				return false;
			}

			std::transform(stGroupName.begin(), stGroupName.end(), stGroupName.begin(), ::tolower);
			m_vecApplyRandomGroups.emplace_back(stGroupName);
		}
	}
	return true;
}

bool CApplyRandomTable::ReadApplyRandomTypes()
{
	CGroupNode* pGroupNode = m_pLoader->GetGroup("applyrandomtypes");
	if (pGroupNode == nullptr)
	{
		sys_err(0, "Table needs ApplyRandomTypes.");
		return false;
	}

	for (std::size_t n = 0; n < m_vecApplyRandomGroups.size(); n++)
	{
		CGroupNode* pChild;
		if (nullptr == (pChild = pGroupNode->GetChildNode(m_vecApplyRandomGroups[n])))
		{
			sys_err(0, "In Group ApplyRandomTypes, %s group is not defined.", m_vecApplyRandomGroups[n].c_str());
			return false;
		}

		ApplyRandomVector vecApplyRandom;
		std::size_t nSize = pChild->GetRowCount();
		for (int32_t j = 1; j <= nSize; j++)
		{
			std::stringstream stStream;
			stStream << j;
			const CGroupNode::CGroupNodeRow* c_pRow = nullptr;

			pChild->GetRow(stStream.str(), &c_pRow);
			if (c_pRow == nullptr)
			{
				sys_err(0, "In Group ApplyRandomTypes, No %d row.", j);
				return false;
			}

			std::string stTypeName;
			if (!c_pRow->GetValue("apply_type", stTypeName))
			{
				sys_err(0, "In Group ApplyRandomTypes, %s group's Apply_Type is empty.", m_vecApplyRandomGroups[n].c_str());
				return false;
			}

			EApplyTypes ApplyType;
			if (!(ApplyType = (EApplyTypes)FN_get_apply_type(stTypeName.c_str())))
			{
				sys_err(0, "In Group ApplyRandomTypes, %s group's Apply_Type %s is invalid.", m_vecApplyRandomGroups[n].c_str(), stTypeName.c_str());
				return false;
			}

			std::string stApplyValueGroupName;
			if (!c_pRow->GetValue("apply_value_group_name", stApplyValueGroupName))
			{
				sys_err(0, "In Group ApplyRandomTypes, %s group's Apply_Value_Group_Name is empty.", m_vecApplyRandomGroups[n].c_str());
				return false;
			}

			vecApplyRandom.push_back(SApplyRandom(ApplyType, stApplyValueGroupName));
		}
		m_mapApplyRandomGroup.insert(ApplyRandomGroupMap::value_type(m_vecApplyRandomGroups[n].c_str(), vecApplyRandom));
	}
	return true;
}

bool CApplyRandomTable::GetApplyRandom(uint8_t uiIndex, uint8_t uiLevel, uint16_t& uiApplyType, int32_t& iApplyValue, uint8_t& uiPath)
{
	std::string stApplyRandomTypeGroupName(c_stApplyRandomTypeGroupName + std::to_string(uiIndex));
	std::transform(stApplyRandomTypeGroupName.begin(), stApplyRandomTypeGroupName.end(), stApplyRandomTypeGroupName.begin(), ::tolower);

	ApplyRandomGroupMap::const_iterator it = m_mapApplyRandomGroup.find(stApplyRandomTypeGroupName);
	if (m_mapApplyRandomGroup.end() != it)
	{
		if (uiLevel >= ITEM_REFINE_MAX_LEVEL)
			uiLevel = ITEM_REFINE_MAX_LEVEL;

		ApplyRandomVector vecApplyRandom = it->second;
		int32_t iRandom = number(0, vecApplyRandom.size() - 1);
		uiApplyType = vecApplyRandom[iRandom].ApplyType;

		const uint8_t bRandomPath = GetApplyRandomPath(vecApplyRandom[iRandom].ApplyValueGroupName);
		iApplyValue = GetApplyRandomRowValue(vecApplyRandom[iRandom].ApplyValueGroupName, uiLevel, bRandomPath);
		uiPath = bRandomPath;

		return true;
	}
	else
	{
		uiApplyType = APPLY_NONE;
		iApplyValue = 0;
		uiPath = 0;
	}

	return false;
}

int32_t CApplyRandomTable::GetApplyRandomValue(uint8_t uiIndex, uint8_t uiLevel, uint8_t uiPath, uint16_t uiApplyType)
{
	std::string stApplyRandomTypeGroupName(c_stApplyRandomTypeGroupName + std::to_string(uiIndex));
	std::transform(stApplyRandomTypeGroupName.begin(), stApplyRandomTypeGroupName.end(), stApplyRandomTypeGroupName.begin(), ::tolower);

	ApplyRandomGroupMap::const_iterator it = m_mapApplyRandomGroup.find(stApplyRandomTypeGroupName.c_str());
	if (m_mapApplyRandomGroup.end() != it)
	{
		for (const SApplyRandom& vecApplyRandom : it->second)
		{
			if (vecApplyRandom.ApplyType == uiApplyType)
			{
				return GetApplyRandomRowValue(vecApplyRandom.ApplyValueGroupName, uiLevel, uiPath);
			}
		}
	}
	return 0;
}

uint8_t CApplyRandomTable::GetApplyRandomPath(std::string stApplyValueGroupName) const
{
	std::transform(stApplyValueGroupName.begin(), stApplyValueGroupName.end(), stApplyValueGroupName.begin(), ::tolower);

	CGroupNode* pChildNode = m_pApplyRandomValueTableNode->GetChildNode(stApplyValueGroupName);
	if (pChildNode == nullptr)
		return 0;

	const uint8_t uiPath = number(0, pChildNode->GetRowCount() - 1);
	printf("path choosen : %d (max:%d)", uiPath, pChildNode->GetRowCount() - 1);

	return uiPath;
}

int32_t CApplyRandomTable::GetApplyRandomRowValue(std::string stApplyValueGroupName, uint8_t uiLevel, uint8_t uiPath) const
{
	std::transform(stApplyValueGroupName.begin(), stApplyValueGroupName.end(), stApplyValueGroupName.begin(), ::tolower);

	CGroupNode* pChildNode = m_pApplyRandomValueTableNode->GetChildNode(stApplyValueGroupName);
	if (pChildNode == nullptr)
		return 0;

	long lValue = 0;
	if (uiPath < pChildNode->GetRowCount())
	{
		const CGroupNode::CGroupNodeRow* pRow;
		pChildNode->GetRow(uiPath, &pRow);

		if (!pRow->GetValue(uiLevel, lValue))
		{
			sys_err(0, "In Group %s, Level %d not found.", pChildNode->GetNodeName().c_str(), uiLevel);
			return 0;
		}
	}

	return lValue;
}

CApplyRandomTable::CApplyRandomTable() : m_pLoader(nullptr), m_pApplyRandomValueTableNode(nullptr) {}
CApplyRandomTable::~CApplyRandomTable()
{
	if (m_pLoader)
		delete m_pLoader;
}
#endif
