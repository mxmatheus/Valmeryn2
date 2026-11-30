#pragma once

#include "../EterBase/Singleton.h"

class CPythonTextTail : public CSingleton<CPythonTextTail>
{
public:
	typedef struct STextTail
	{
		CGraphicTextInstance* pTextInstance;
		CGraphicTextInstance* pOwnerTextInstance;
#if defined(ENABLE_DROP_DESTROY_TIME)
		CGraphicTextInstance* pDestroyTimeTextInstance;
#endif

		CGraphicMarkInstance* pMarkInstance;
		CGraphicTextInstance* pGuildNameTextInstance;

		CGraphicTextInstance* pTitleTextInstance;
		CGraphicTextInstance* pLevelTextInstance;
#if defined(WJ_SHOW_MOB_INFO)
		CGraphicTextInstance* pAIFlagTextInstance;
#endif
		CGraphicImageInstance* pLanguageInstance;
		CGraphicObjectInstance* pOwner;

		DWORD dwVirtualID;

		float x, y, z;
		float fDistanceFromPlayer;
		D3DXCOLOR Color;
		BOOL bNameFlag;

		float xStart, yStart;
		float xEnd, yEnd;

		DWORD LivingTime;

		float fHeight;

#if defined(WJ_SHOW_MOB_INFO)
		BOOL bIsPC;
#endif

		STextTail(){}
		virtual ~STextTail(){}
	} TTextTail;

	typedef std::map<DWORD, TTextTail*> TTextTailMap;
	typedef std::list<TTextTail*> TTextTailList;
	typedef TTextTailMap TChatTailMap;

public:
	CPythonTextTail(void);
	virtual ~CPythonTextTail(void);

	void GetInfo(std::string* pstInfo);

	void Initialize();
	void Destroy();
	void Clear();

	void UpdateAllTextTail();
	void UpdateShowingTextTail();
	void Render();

	void ArrangeTextTail();
	void HideAllTextTail();
	void ShowAllTextTail();
	void ShowCharacterTextTail(DWORD VirtualID);
	void ShowItemTextTail(DWORD VirtualID);

#if defined(ENABLE_GUILD_LEADER_GRADE_NAME)
	void RegisterCharacterTextTail(DWORD dwGuildID, const char* c_szGuildLeaderGradeName, DWORD dwVirtualID, const D3DXCOLOR& c_rColor, float fAddHeight = 10.0f);
#else
	void RegisterCharacterTextTail(DWORD dwGuildID, DWORD dwVirtualID, const D3DXCOLOR& c_rColor, float fAddHeight = 10.0f);
#endif
#if defined(ENABLE_ITEM_DROP_RENEWAL)
	void RegisterItemTextTail(DWORD VirtualID, const char* c_szText, CGraphicObjectInstance* pOwner, bool bHasAttr = false);
#else
	void RegisterItemTextTail(DWORD VirtualID, const char* c_szText, CGraphicObjectInstance* pOwner);
#endif

	void RegisterChatTail(DWORD VirtualID, const char* c_szChat);
	void RegisterInfoTail(DWORD VirtualID, const char* c_szChat);
	void SetCharacterTextTailColor(DWORD VirtualID, const D3DXCOLOR& c_rColor);
	void SetItemTextTailOwner(DWORD dwVID, const char* c_szName);
#if defined(ENABLE_DROP_DESTROY_TIME)
	void SetItemTextTailDestroyTime(DWORD dwVID, time_t tDestroyTime);
#endif
	void DeleteCharacterTextTail(DWORD VirtualID);
	void DeleteItemTextTail(DWORD VirtualID);

	int Pick(int ixMouse, int iyMouse);
	void SelectItemName(DWORD dwVirtualID);

	bool GetTextTailPosition(DWORD dwVID, float* px, float* py, float* pz);
	bool IsChatTextTail(DWORD dwVID);

	void EnablePKTitle(BOOL bFlag);
	void AttachTitle(DWORD dwVID, const char* c_szName, const D3DXCOLOR& c_rColor);
	void DetachTitle(DWORD dwVID);

	void AttachLevel(DWORD dwVID, const char* c_szText, const D3DXCOLOR& c_rColor);
#if defined(ENABLE_CONQUEROR_LEVEL)
	void AttachConquerorLevel(DWORD dwVID, const char* c_szText);
#endif
	void DetachLevel(DWORD dwVID);
	
#if defined(ENABLE_PREMIUM_PRIVATE_SHOP)
public:
	void ShowPrivateShopTextTail(DWORD dwVirtualID);
	void RegisterPrivateShopTextTail(DWORD dwVirtualID);
	void DeletePrivateShopTextTail(DWORD dwVirtualID);

protected:
	TTextTailMap m_PrivateShopTextTailMap;
	TTextTailList m_PrivateShopTextTailList;
#endif

protected:
	TTextTail* RegisterTextTail(DWORD dwVirtualID, const char* c_szText, CGraphicObjectInstance* pOwner, float fHeight, const D3DXCOLOR& c_rColor);
	void DeleteTextTail(TTextTail* pTextTail);

	void UpdateTextTail(TTextTail* pTextTail);
	void RenderTextTailBox(TTextTail* pTextTail);
	void RenderTextTailName(TTextTail* pTextTail);
	void UpdateDistance(const TPixelPosition& c_rCenterPosition, TTextTail* pTextTail);

	bool isIn(TTextTail* pSource, TTextTail* pTarget);

protected:
	TTextTailMap m_CharacterTextTailMap;
	TTextTailMap m_ItemTextTailMap;
	TChatTailMap m_ChatTailMap;

	TTextTailList m_CharacterTextTailList;
	TTextTailList m_ItemTextTailList;

private:
	CDynamicPool<STextTail> m_TextTailPool;
};
