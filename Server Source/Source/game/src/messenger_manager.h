#ifndef __INC_MESSENGER_MANAGER_H__
#define __INC_MESSENGER_MANAGER_H__

#include "db.h"

typedef std::string keyT;
typedef const std::string& keyA;

typedef std::set<std::string> KeyTSet;
typedef std::map<std::string, KeyTSet> KeyTRelation;

#if defined(__MESSENGER_GM__)
typedef std::string keyG;
typedef std::set<std::string> KeyGSet;
typedef std::map<std::string, KeyGSet> KeyGRelation;
#endif

#if defined(__MESSENGER_BLOCK_SYSTEM__)
typedef std::string keyB;
typedef std::set<std::string> KeyBSet;
typedef std::map<std::string, KeyBSet> KeyBRelation;
#endif

class MessengerManager : public singleton<MessengerManager>
{
public:
	MessengerManager();
	virtual ~MessengerManager();

public:
	void P2PLogin(const std::string& account);
	void P2PLogout(const std::string& account);

	void Login(const std::string& account);
	void Logout(const std::string& account);

	void RequestToAdd(LPCHARACTER ch, LPCHARACTER target);
	void AuthToAdd(const std::string& account, const std::string& companion, bool bDeny);

	void __AddToList(const std::string& account, const std::string& companion); // ½ÇÁ¦ m_Relation, m_InverseRelation ¼öÁ¤ÇÏ´Â ¸Þ¼Òµå
	void AddToList(const std::string& account, const std::string& companion);

	void __RemoveFromList(const std::string& account, const std::string& companion); // ½ÇÁ¦ m_Relation, m_InverseRelation ¼öÁ¤ÇÏ´Â ¸Þ¼Òµå
	bool IsInList(const std::string& account, const std::string& companion);
	bool IsFriend(const char* c_szAccount /* Me */, const char* c_szName);
	void RemoveFromList(const std::string& account, const std::string& companion);
	void RemoveAllList(const std::string& account);

#if defined(__MESSENGER_RENEWAL__)
	void SetConnectionState(LPCHARACTER c_lpChar, BYTE bConnectionState);
	void SetStatusMessage(LPCHARACTER c_lpChar, const char* c_szMessage);
	void DeleteStatusMessage(LPCHARACTER c_lpChar);
#endif

#if defined(__MESSENGER_BLOCK_SYSTEM__)
	void __AddToBlockList(const std::string& account, const std::string& companion);
	void AddToBlockList(const std::string& account, const std::string& companion);

	void __RemoveFromBlockList(const std::string& account, const std::string& companion);
	bool IsBlocked(const char* c_szAccount /* Me */, const char* c_szName);
	void RemoveFromBlockList(const std::string& account, const std::string& companion);
	void RemoveAllBlockList(const std::string& account);
#endif

	void Initialize();

private:
	void SendList(const std::string& account);
	void SendLogin(const std::string& account, const std::string& companion);
	void SendLogout(const std::string& account, const std::string& companion);

#if defined(__MESSENGER_RENEWAL__)
	void __SendRenewalDetails(const std::string& c_strAccount, const std::string& c_strCompanion);
	void __SendConnectionState(const std::string& c_strAccount, const std::string& c_strCompanion, BYTE bConnectionState);
	void __BroadcastConnectionState(const std::string& c_strCompanion, BYTE bConnectionState);
	void __SendMyStatusMessage(LPCHARACTER c_lpChar);
	void __SendStatusMessage(const std::string& c_strAccount, const char* c_szCompanionName, const char* c_szMessage);
	void __BroadcastStatusMessage(const std::string& c_strCompanion, const char* c_szMessage);
	void __LoadMyStatusMessage(SQLMsg* pMsg);
	void __SaveStatusMessageToDB(const char* c_szName, const char* c_szMessage);
	const char* __GetStatusMessage(const char* c_szName);
#endif

	void LoadList(SQLMsg* pmsg);

#if defined(__MESSENGER_GM__)
	void SendGMList(const std::string& account);
	void SendGMLogin(const std::string& account, const std::string& companion);
	void SendGMLogout(const std::string& account, const std::string& companion);

	void LoadGMList(SQLMsg* pmsg);
#endif

#if defined(__MESSENGER_BLOCK_SYSTEM__)
	void SendBlockList(const std::string& account);
	void SendBlockLogin(const std::string& account, const std::string& companion);
	void SendBlockLogout(const std::string& account, const std::string& companion);

	void LoadBlockList(SQLMsg* pmsg);
#endif

	void Destroy();

	KeyTSet m_set_loginAccount;
	KeyTRelation m_Relation;
	KeyTRelation m_InverseRelation;
	std::set<DWORD> m_set_requestToAdd;

#if defined(__MESSENGER_GM__)
	KeyGRelation m_GMRelation;
	KeyGRelation m_InverseGMRelation;
#endif

#if defined(__MESSENGER_BLOCK_SYSTEM__)
	KeyBRelation m_BlockRelation;
	KeyBRelation m_InverseBlockRelation;
	std::set<DWORD> m_set_requestToBlockAdd;
#endif
#if defined(__MESSENGER_RENEWAL__)
	std::map<std::string, std::string> m_map_strStatusMessage;
#endif
};

#endif // __INC_MESSENGER_MANAGER_H__
