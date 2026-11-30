#ifndef __INC_BUFF_ON_ATTRIBUTES_H__
#define __INC_BUFF_ON_ATTRIBUTES_H__

class CHARACTER;

class CBuffOnAttributes
{
public:
	CBuffOnAttributes(LPCHARACTER pOwner, WORD m_point_type, std::vector <BYTE>* vec_buff_targets);
	~CBuffOnAttributes();

	void RemoveBuffFromItem(LPITEM pItem);
	void AddBuffFromItem(LPITEM pItem);
	void ChangeBuffValue(BYTE bNewValue);
	void GiveAllAttributes();

	bool On(BYTE bValue);
	void Off();

	void Initialize();
private:
	LPCHARACTER m_pBuffOwner;
	WORD m_wPointType;
	BYTE m_bBuffValue;
	std::vector <BYTE>* m_p_vec_buff_wear_targets;

	typedef std::map <BYTE, int> TMapAttr;
	TMapAttr m_map_additional_attrs;
};

#endif // __INC_BUFF_ON_ATTRIBUTES_H__
