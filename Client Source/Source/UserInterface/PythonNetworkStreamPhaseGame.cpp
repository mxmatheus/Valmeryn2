#include "StdAfx.h"
#include "PythonNetworkStream.h"
#include "Packet.h"

#include "PythonGuild.h"
#include "PythonCharacterManager.h"
#include "PythonPlayer.h"
#include "PythonBackground.h"
#include "PythonMiniMap.h"
#include "PythonTextTail.h"
#include "PythonItem.h"
#include "PythonChat.h"
#include "PythonShop.h"
#include "PythonExchange.h"
#include "PythonQuest.h"
#include "PythonEventManager.h"
#include "PythonMessenger.h"
#if defined(ENABLE_MESSENGER_RENEWAL)
#	include "PythonCommunity.h"
#endif
#include "PythonApplication.h"

#include "../EterPack/EterPackManager.h"
#include "../GameLib/ItemManager.h"
#include "../GameLib/ItemData.h"

#include "AbstractApplication.h"
#include "AbstractCharacterManager.h"
#include "InstanceBase.h"

#include "ProcessCRC.h"

#if defined(ENABLE_MAILBOX)
#	include "PythonMailBox.h"
#endif

#if defined(ENABLE_CUBE_RENEWAL)
#	include "PythonCubeRenewal.h"
#endif

#if defined(ENABLE_RIDING_EXTENDED)
#	include "PythonMountUpGrade.h"
#endif

BOOL gs_bEmpireLanuageEnable = TRUE;

#if defined(ENABLE_DISCORD_RPC)
#include "discord_rpc.h"
#ifdef _DEBUG
#pragma comment(lib, "DiscordRPCd.lib")
#else
#pragma comment(lib, "DiscordRPC.lib")
#endif

static int64_t StartTime;
void CPythonNetworkStream::Discord_Start()
{
	auto DiscordClientID = "838040861048176670"; // Add your DiscordRPC ID
	
	StartTime = time(0);
	DiscordEventHandlers handlers;
	memset(&handlers, 0, sizeof(handlers));
	Discord_Initialize(DiscordClientID, &handlers, 1, nullptr);
	Discord_Update(false);
}

void CPythonNetworkStream::Discord_Close()
{
	Discord_Shutdown();
}

void CPythonNetworkStream::Discord_Update(int PHASE_STATE)
{
	DiscordRichPresence discordPresence;
	memset(&discordPresence, 0, sizeof(discordPresence));
	discordPresence.startTimestamp = StartTime;

	std::string state("ZodiacMT2");
	std::string details("En cours de developpement");

	auto pInstance = CPythonCharacterManager::Instance().GetMainInstancePtr();
	switch(PHASE_STATE)
	{
	case DISCORD_NOSTATE:
		{
			state = "Accueil";
		}
		break;
	
	case DISCORD_LOGIN:
		{
			state = "Connexion en cours..";
		}
		break;
	
	case DISCORD_SELECTPHASE:
		{
			state = "Selection de caractere..";
		}
		break;
	
	case DISCORD_LOADINGPHASE:
		{
			state = "Chargement..";
		}
		break;
	
	case DISCORD_GAMEPHASE:
		{
			if (!pInstance)
				break;
	
			auto PlayerLevel = pInstance->GetLevel();
			auto PlayerConquerorLevel = pInstance->GetConquerorLevel();

			if (PlayerConquerorLevel)
				state = "CLv " + (std::to_string(PlayerConquerorLevel));
			else
				state = "Lv " + (std::to_string(PlayerLevel));

			details = " " + (std::string(CPythonPlayer::Instance().GetName()));
		}
		break;
	}
	
	discordPresence.state = state.c_str();
	discordPresence.details = details.c_str();

	discordPresence.largeImageKey = "logo";
	discordPresence.largeImageText = "M2_Project";

	Discord_UpdatePresence(&discordPresence);
}
#endif

void CPythonNetworkStream::__RefreshAlignmentWindow()
{
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshAlignment", Py_BuildValue("()"));
}

void CPythonNetworkStream::__RefreshTargetBoardByVID(DWORD dwVID)
{
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshTargetBoardByVID", Py_BuildValue("(i)", dwVID));
}

void CPythonNetworkStream::__RefreshTargetBoardByName(const char* c_szName)
{
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshTargetBoardByName", Py_BuildValue("(s)", c_szName));
}

void CPythonNetworkStream::__RefreshTargetBoard()
{
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshTargetBoard", Py_BuildValue("()"));
}

void CPythonNetworkStream::__RefreshGuildWindowGradePage()
{
	m_isRefreshGuildWndGradePage = true;
}

void CPythonNetworkStream::__RefreshGuildWindowSkillPage()
{
	m_isRefreshGuildWndSkillPage = true;
}

void CPythonNetworkStream::__RefreshGuildWindowMemberPageGradeComboBox()
{
	m_isRefreshGuildWndMemberPageGradeComboBox = true;
}

void CPythonNetworkStream::__RefreshGuildWindowMemberPage()
{
	m_isRefreshGuildWndMemberPage = true;
}

void CPythonNetworkStream::__RefreshGuildWindowBoardPage()
{
	m_isRefreshGuildWndBoardPage = true;
}

void CPythonNetworkStream::__RefreshGuildWindowInfoPage()
{
	m_isRefreshGuildWndInfoPage = true;
}

void CPythonNetworkStream::__RefreshMessengerWindow()
{
	m_isRefreshMessengerWnd = true;
}

void CPythonNetworkStream::__RefreshSafeboxWindow()
{
	m_isRefreshSafeboxWnd = true;
}

void CPythonNetworkStream::__RefreshMallWindow()
{
	m_isRefreshMallWnd = true;
}

void CPythonNetworkStream::__RefreshSkillWindow()
{
	m_isRefreshSkillWnd = true;
}

void CPythonNetworkStream::__RefreshExchangeWindow()
{
	m_isRefreshExchangeWnd = true;
}

void CPythonNetworkStream::__RefreshStatus()
{
	m_isRefreshStatus = true;
}

void CPythonNetworkStream::__RefreshCharacterWindow()
{
	m_isRefreshCharacterWnd = true;
}

void CPythonNetworkStream::__RefreshInventoryWindow()
{
	m_isRefreshInventoryWnd = true;
}

void CPythonNetworkStream::__RefreshEquipmentWindow()
{
	m_isRefreshEquipmentWnd = true;
}

void CPythonNetworkStream::__SetGuildID(DWORD id)
{
	if (m_dwGuildID != id)
	{
		m_dwGuildID = id;
		IAbstractPlayer& rkPlayer = IAbstractPlayer::GetSingleton();

		for (int i = 0; i < PLAYER_PER_ACCOUNT4; ++i)
			if (!strncmp(m_akSimplePlayerInfo[i].szName, rkPlayer.GetName(), CHARACTER_NAME_MAX_LEN))
			{
				m_adwGuildID[i] = id;

				std::string guildName;
				if (CPythonGuild::Instance().GetGuildName(id, &guildName))
				{
					m_astrGuildName[i] = guildName;
				}
				else
				{
					m_astrGuildName[i] = "";
				}
			}
	}
}

struct PERF_PacketInfo
{
	DWORD dwCount;
	DWORD dwTime;

	PERF_PacketInfo()
	{
		dwCount = 0;
		dwTime = 0;
	}
};

#if defined(__PERFORMANCE_CHECK__)

class PERF_PacketTimeAnalyzer
{
public:
	~PERF_PacketTimeAnalyzer()
	{
		FILE* fp = fopen("perf_dispatch_packet_result.txt", "w");

		for (std::map<DWORD, PERF_PacketInfo>::iterator i = m_kMap_kPacketInfo.begin(); i != m_kMap_kPacketInfo.end(); ++i)
		{
			if (i->second.dwTime > 0)
				fprintf(fp, "header %d: count %d, time %d, tpc %d\n", i->first, i->second.dwCount, i->second.dwTime, i->second.dwTime / i->second.dwCount);
		}
		fclose(fp);
	}

public:
	std::map<DWORD, PERF_PacketInfo> m_kMap_kPacketInfo;
};

PERF_PacketTimeAnalyzer gs_kPacketTimeAnalyzer;

#endif

// Game Phase ---------------------------------------------------------------------------
void CPythonNetworkStream::GamePhase()
{
	if (!m_kQue_stHack.empty())
	{
		__SendHack(m_kQue_stHack.front().c_str());
		m_kQue_stHack.pop_front();
	}

	TPacketHeader header = 0;
	bool ret = true;

#if defined(__PERFORMANCE_CHECK__)
	DWORD timeBeginDispatch = timeGetTime();

	static std::map<DWORD, PERF_PacketInfo> kMap_kPacketInfo;
	kMap_kPacketInfo.clear();
#endif

#if defined(__DOUBLE_RECV_BUFFER__)
	const DWORD MAX_RECV_COUNT = 16 * 2;
	const DWORD SAFE_RECV_BUFSIZE = 8192 * 2;
#else
	const DWORD MAX_RECV_COUNT = 4;
	const DWORD SAFE_RECV_BUFSIZE = 8192;
#endif
	DWORD dwRecvCount = 0;

	while (ret)
	{
		if (dwRecvCount++ >= MAX_RECV_COUNT - 1 && GetRecvBufferSize() < SAFE_RECV_BUFSIZE
			&& m_strPhase == "Game") // phase_game
			break;

		if (!CheckPacket(&header))
			break;

#if defined(__PERFORMANCE_CHECK__)
		DWORD timeBeginPacket = timeGetTime();
#endif

		switch (header)
		{
		case HEADER_GC_OBSERVER_ADD:
			ret = RecvObserverAddPacket();
			break;

		case HEADER_GC_OBSERVER_REMOVE:
			ret = RecvObserverRemovePacket();
			break;

		case HEADER_GC_OBSERVER_MOVE:
			ret = RecvObserverMovePacket();
			break;

		case HEADER_GC_WARP:
			ret = RecvWarpPacket();
			break;

		case HEADER_GC_PHASE:
			ret = RecvPhasePacket();
			return;

		case HEADER_GC_PVP:
			ret = RecvPVPPacket();
			break;

		case HEADER_GC_DUEL_START:
			ret = RecvDuelStartPacket();
			break;

		case HEADER_GC_CHARACTER_ADD:
			ret = RecvCharacterAppendPacket();
			break;

		case HEADER_GC_CHAR_ADDITIONAL_INFO:
			ret = RecvCharacterAdditionalInfo();
			break;

		case HEADER_GC_CHARACTER_ADD2:
			ret = RecvCharacterAppendPacketNew();
			break;

		case HEADER_GC_CHARACTER_UPDATE:
			ret = RecvCharacterUpdatePacket();
			break;

		case HEADER_GC_CHARACTER_UPDATE2:
			ret = RecvCharacterUpdatePacketNew();
			break;

		case HEADER_GC_CHARACTER_DEL:
			ret = RecvCharacterDeletePacket();
			break;

		case HEADER_GC_CHAT:
			ret = RecvChatPacket();
			break;

		case HEADER_GC_SYNC_POSITION:
			ret = RecvSyncPositionPacket();
			break;

		case HEADER_GC_OWNERSHIP:
			ret = RecvOwnerShipPacket();
			break;

		case HEADER_GC_WHISPER:
			ret = RecvWhisperPacket();
			break;

		case HEADER_GC_CHARACTER_MOVE:
			ret = RecvCharacterMovePacket();
			break;

			// Position
		case HEADER_GC_CHARACTER_POSITION:
			ret = RecvCharacterPositionPacket();
			break;

			// Battle Packet
		case HEADER_GC_STUN:
			ret = RecvStunPacket();
			break;

		case HEADER_GC_DEAD:
			ret = RecvDeadPacket();
			break;

		case HEADER_GC_PLAYER_POINT_CHANGE:
			ret = RecvPointChange();
			break;

			// Item packet
		case HEADER_GC_ITEM_SET_EMPTY:
			ret = RecvItemSetEmptyPacket();
			break;

		case HEADER_GC_ITEM_SET:
			ret = RecvItemSetPacket();
			break;

		case HEADER_GC_ITEM_USE:
			ret = RecvItemUsePacket();
			break;

		case HEADER_GC_ITEM_UPDATE:
			ret = RecvItemUpdatePacket();
			break;

		case HEADER_GC_ITEM_GROUND_ADD:
			ret = RecvItemGroundAddPacket();
			break;

		case HEADER_GC_ITEM_GROUND_DEL:
			ret = RecvItemGroundDelPacket();
			break;

		case HEADER_GC_ITEM_OWNERSHIP:
			ret = RecvItemOwnership();
			break;

		case HEADER_GC_QUICKSLOT_ADD:
			ret = RecvQuickSlotAddPacket();
			break;

		case HEADER_GC_QUICKSLOT_DEL:
			ret = RecvQuickSlotDelPacket();
			break;

		case HEADER_GC_QUICKSLOT_SWAP:
			ret = RecvQuickSlotMovePacket();
			break;

		case HEADER_GC_MOTION:
			ret = RecvMotionPacket();
			break;

		case HEADER_GC_SHOP:
			ret = RecvShopPacket();
			break;

		case HEADER_GC_SHOP_SIGN:
			ret = RecvShopSignPacket();
			break;

		case HEADER_GC_EXCHANGE:
			ret = RecvExchangePacket();
			break;

		case HEADER_GC_QUEST_INFO:
			ret = RecvQuestInfoPacket();
			break;

		case HEADER_GC_REQUEST_MAKE_GUILD:
			ret = RecvRequestMakeGuild();
			break;

		case HEADER_GC_PING:
			ret = RecvPingPacket();
			break;

		case HEADER_GC_SCRIPT:
			ret = RecvScriptPacket();
			break;

		case HEADER_GC_QUEST_CONFIRM:
			ret = RecvQuestConfirmPacket();
			break;

		case HEADER_GC_TARGET:
			ret = RecvTargetPacket();
			break;

		case HEADER_GC_DAMAGE_INFO:
			ret = RecvDamageInfoPacket();
			break;

		case HEADER_GC_MOUNT:
			ret = RecvMountPacket();
			break;

		case HEADER_GC_CHANGE_SPEED:
			ret = RecvChangeSpeedPacket();
			break;

		case HEADER_GC_PLAYER_POINTS:
			ret = __RecvPlayerPoints();
			break;

		case HEADER_GC_CREATE_FLY:
			ret = RecvCreateFlyPacket();
			break;

		case HEADER_GC_FLY_TARGETING:
			ret = RecvFlyTargetingPacket();
			break;

		case HEADER_GC_ADD_FLY_TARGETING:
			ret = RecvAddFlyTargetingPacket();
			break;

		case HEADER_GC_SKILL_LEVEL:
			ret = RecvSkillLevel();
			break;

		case HEADER_GC_SKILL_LEVEL_NEW:
			ret = RecvSkillLevelNew();
			break;

		case HEADER_GC_MESSENGER:
			ret = RecvMessenger();
			break;

		case HEADER_GC_GUILD:
			ret = RecvGuild();
			break;

		case HEADER_GC_PARTY_INVITE:
			ret = RecvPartyInvite();
			break;

		case HEADER_GC_PARTY_ADD:
			ret = RecvPartyAdd();
			break;

		case HEADER_GC_PARTY_UPDATE:
			ret = RecvPartyUpdate();
			break;

		case HEADER_GC_PARTY_REMOVE:
			ret = RecvPartyRemove();
			break;

		case HEADER_GC_PARTY_LINK:
			ret = RecvPartyLink();
			break;

		case HEADER_GC_PARTY_UNLINK:
			ret = RecvPartyUnlink();
			break;

		case HEADER_GC_PARTY_PARAMETER:
			ret = RecvPartyParameter();
			break;

#if defined(WJ_SHOW_PARTY_ON_MINIMAP)
		case HEADER_GC_PARTY_POSITION_INFO:
			ret = RecvPartyPositionInfo();
			break;
#endif

		case HEADER_GC_SAFEBOX_SET:
			ret = RecvSafeBoxSetPacket();
			break;

		case HEADER_GC_SAFEBOX_DEL:
			ret = RecvSafeBoxDelPacket();
			break;

		case HEADER_GC_SAFEBOX_WRONG_PASSWORD:
			ret = RecvSafeBoxWrongPasswordPacket();
			break;

		case HEADER_GC_SAFEBOX_SIZE:
			ret = RecvSafeBoxSizePacket();
			break;

		case HEADER_GC_FISHING:
			ret = RecvFishing();
			break;

		case HEADER_GC_DUNGEON:
			ret = RecvDungeon();
			break;

		case HEADER_GC_TIME:
			ret = RecvTimePacket();
			break;

		case HEADER_GC_WALK_MODE:
			ret = RecvWalkModePacket();
			break;

		case HEADER_GC_CHANGE_SKILL_GROUP:
			ret = RecvChangeSkillGroupPacket();
			break;

		case HEADER_GC_REFINE_INFORMATION:
			ret = RecvRefineInformationPacket();
			break;

		case HEADER_GC_REFINE_INFORMATION_NEW:
			ret = RecvRefineInformationPacketNew();
			break;

		case HEADER_GC_SEPCIAL_EFFECT:
			ret = RecvSpecialEffect();
			break;

		case HEADER_GC_NPC_POSITION:
			ret = RecvNPCList();
			break;

		case HEADER_GC_CHANNEL:
			ret = RecvChannelPacket();
			break;

#if defined(__ENABLE_SKILL_SELECT__)
		case HEADER_GC_SKILL_SELECT:
			ret = RecvOpenSkillSelectPacket();
			break;
#endif

		case HEADER_GC_VIEW_EQUIP:
			ret = RecvViewEquipPacket();
			break;

		case HEADER_GC_LAND_LIST:
			ret = RecvLandPacket();
			break;

			//case HEADER_GC_TARGET_CREATE:
			//	ret = RecvTargetCreatePacket();
			//	break;

		case HEADER_GC_TARGET_CREATE_NEW:
			ret = RecvTargetCreatePacketNew();
			break;

		case HEADER_GC_TARGET_UPDATE:
			ret = RecvTargetUpdatePacket();
			break;

		case HEADER_GC_TARGET_DELETE:
			ret = RecvTargetDeletePacket();
			break;

		case HEADER_GC_AFFECT_ADD:
			ret = RecvAffectAddPacket();
			break;

		case HEADER_GC_AFFECT_REMOVE:
			ret = RecvAffectRemovePacket();
			break;

		case HEADER_GC_MALL_OPEN:
			ret = RecvMallOpenPacket();
			break;

		case HEADER_GC_MALL_SET:
			ret = RecvMallItemSetPacket();
			break;

		case HEADER_GC_MALL_DEL:
			ret = RecvMallItemDelPacket();
			break;

		case HEADER_GC_LOVER_INFO:
			ret = RecvLoverInfoPacket();
			break;

		case HEADER_GC_LOVE_POINT_UPDATE:
			ret = RecvLovePointUpdatePacket();
			break;

		case HEADER_GC_DIG_MOTION:
			ret = RecvDigMotionPacket();
			break;

		case HEADER_GC_HANDSHAKE:
			RecvHandshakePacket();
			return;

		case HEADER_GC_HANDSHAKE_OK:
			RecvHandshakeOKPacket();
			return;

		case HEADER_GC_HYBRIDCRYPT_KEYS:
			RecvHybridCryptKeyPacket();
			return;

		case HEADER_GC_HYBRIDCRYPT_SDB:
			RecvHybridCryptSDBPacket();
			return;

#if defined(__IMPROVED_PACKET_ENCRYPTION__)
		case HEADER_GC_KEY_AGREEMENT:
			RecvKeyAgreementPacket();
			return;

		case HEADER_GC_KEY_AGREEMENT_COMPLETED:
			RecvKeyAgreementCompletedPacket();
			return;
#endif

		case HEADER_GC_SPECIFIC_EFFECT:
			ret = RecvSpecificEffect();
			break;

#if defined(ENABLE_LUCKY_BOX)
		case HEADER_GC_LUCKY_BOX:
			ret = RecvLuckyBoxPacket();
			break;
#endif

		case HEADER_GC_DRAGON_SOUL_REFINE:
			ret = RecvDragonSoulRefine();
			break;

#ifdef ENABLE_EVENT_MANAGER
		case HEADER_GC_EVENT_INFO:
			ret = RecvEventInformation();
			break;

		case HEADER_GC_EVENT_RELOAD:
			ret = RecvEventReload();
			break;
#endif

#if defined(ENABLE_TREASURE_HUNT)
		case HEADER_GC_TREASURE_HUNT:
			ret = RecvTreasureHuntPacket();
			break;
#endif

#ifdef ENABLE_SHOW_CHEST_DROP
		case HEADER_GC_CHEST_DROP_INFO:
			ret = RecvChestDropInfo();
			break;
#endif

#ifdef ENABLE_SWITCHBOT
		case HEADER_GC_SWITCHBOT:
			ret = RecvSwitchbotPacket();
			break;
#endif

#if defined(ENABLE_SEND_TARGET_INFO)
		case HEADER_GC_TARGET_INFO:
			ret = RecvTargetInfoPacket();
			break;
#endif

#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
		case HEADER_GC_ACCE:
			ret = RecvAccePacket();
			break;
#endif

#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
		case HEADER_GC_CHANGE_LOOK_SET:
			ret = RecvChangeLookItemSetPacket();
			break;

		case HEADER_GC_CHANGE_LOOK_DEL:
			ret = RecvChangeLookItemDelPacket();
			break;

		case HEADER_GC_CHANGE_LOOK_FREE_SET:
			ret = RecvChangeLookFreeItemSetPacket();
			break;

		case HEADER_GC_CHANGE_LOOK_FREE_DEL:
			ret = RecvChangeLookFreeItemDelPacket();
			break;
#endif

		case HEADER_GC_REQUEST_CHANGE_LANGUAGE:
			ret = RecvRequestChangeLanguage();
			break;

		case HEADER_GC_WHISPER_DETAILS:
			ret = RecvWhisperDetails();
			break;

#if defined(ENABLE_MAILBOX)
		case HEADER_GC_MAILBOX_PROCESS:
			ret = RecvMailboxProcess();
			break;

		case HEADER_GC_MAILBOX:
			ret = RecvMailbox();
			break;

		case HEADER_GC_MAILBOX_ADD_DATA:
			ret = RecvMailboxAddData();
			break;

		case HEADER_GC_MAILBOX_ALL:
			ret = RecvMailboxAll();
			break;

		case HEADER_GC_MAILBOX_UNREAD:
			ret = RecvMailboxUnread();
			break;
#endif

#if defined(ENABLE_AURA_COSTUME_SYSTEM)
		case HEADER_GC_AURA:
			ret = RecvAuraPacket();
			break;
#endif

#if defined(ENABLE_DROP_DESTROY_TIME)
		case HEADER_GC_ITEM_DESTROY_TIME:
			ret = RecvItemDestroyTime();
			break;
#endif

#if defined(ENABLE_REFINE_ELEMENT)
		case HEADER_GC_REFINE_ELEMENT:
			ret = RecvRefineElementPacket();
			break;
#endif

#if defined(ENABLE_LOOTING_SYSTEM)
		case HEADER_GC_LOOT_FILTER:
			ret = RecvLootFilterPacket();
			break;
#endif

#if defined(ENABLE_GROWTH_PET_SYSTEM)
		case HEADER_GC_GROWTH_PET:
			ret = RecvGrowthPetPacket();
			break;
		case HEADER_GC_GROWTH_PET_INFO:
			ret = RecvGrowthPetInfoPacket();
			break;
		case HEADER_GC_GROWTH_PET_HATCHING:
			ret = RecvGrowthPetHatching();
			break;
		case HEADER_GC_GROWTH_PET_UPGRADE_SKILL_REQUEST:
			ret = RecvGrowthPetSkillUpgradeRequest();
			break;
		case HEADER_GC_GROWTH_PET_FEED_RESULT:
			ret = RecvGrowthPetFeedItemResult();
			break;
		case HEADER_GC_GROWTH_PET_NAME_CHANGE_RESULT:
			ret = RecvGrowthPetNameChangeResult();
			break;
		case HEADER_GC_GROWTH_ATTR_DETERMINE_RESULT:
			ret = RecvGrowthPetAttrDetermineResult();
			break;
		case HEADER_GC_GROWTH_ATTR_CHANGE_RESULT:
			ret = RecvGrowthPetAttrChangeResult();
			break;
		case HEADER_GC_GROWTH_PET_REVIVE_RESULT:
			ret = RecvGrowthPetReviveItemResult();
			break;
#endif

#if defined(ENABLE_PREMIUM_PRIVATE_SHOP)
		case HEADER_GC_PRIVATE_SHOP:
			ret = RecvPrivateShop();
			break;
#endif

#if defined(ENABLE_GEM_SYSTEM)
		case HEADER_GC_GEM_SHOP_OPEN:
			ret = RecvGemShopOpen();
			break;

		case HEADER_GC_GEM_SHOP_REFRESH:
			ret = RecvRefreshGemShopWIndow();
			break;

		case HEADER_GC_GEM_SHOP_BUY:
			ret = RecvGemShopSlotBuy();
			break;

		case HEADER_GC_GEM_SHOP_ADD:
			ret = RecvGemShopSlotAdd();
			break;
#endif

#if defined(ENABLE_CUBE_RENEWAL)
		case HEADER_GC_CUBE_RENEWAL:
			ret = RecvCubeRenewalPacket();
			break;
#endif

#if defined(ENABLE_ENTITY_PRELOADING)
		case HEADER_GC_PRELOAD_ENTITIES:
			ret = RecvPreloadEntitiesPacket();
			break;
#endif

#if defined(ENABLE_RIDING_EXTENDED)
		case HEADER_GC_MOUNT_UP_GRADE:
			ret = RecvMountUpGrade();
			break;
		
		case HEADER_GC_MOUNT_UP_GRADE_CHAT:
			ret = RecvMountUpGradeChat();
			break;
#endif

		default:
			ret = RecvDefaultPacket(header);
			break;
		}

#if defined(__PERFORMANCE_CHECK__)
		DWORD timeEndPacket = timeGetTime();

		{
			PERF_PacketInfo& rkPacketInfo = kMap_kPacketInfo[header];
			rkPacketInfo.dwCount++;
			rkPacketInfo.dwTime += timeEndPacket - timeBeginPacket;
		}

		{
			PERF_PacketInfo& rkPacketInfo = gs_kPacketTimeAnalyzer.m_kMap_kPacketInfo[header];
			rkPacketInfo.dwCount++;
			rkPacketInfo.dwTime += timeEndPacket - timeBeginPacket;
		}
#endif
	}

#if defined(__PERFORMANCE_CHECK__)
	DWORD timeEndDispatch = timeGetTime();

	if (timeEndDispatch - timeBeginDispatch > 2)
	{
		static FILE* fp = fopen("perf_dispatch_packet.txt", "w");

		fprintf(fp, "delay %d\n", timeEndDispatch - timeBeginDispatch);
		for (std::map<DWORD, PERF_PacketInfo>::iterator i = kMap_kPacketInfo.begin(); i != kMap_kPacketInfo.end(); ++i)
		{
			if (i->second.dwTime > 0)
				fprintf(fp, "header %d: count %d, time %d\n", i->first, i->second.dwCount, i->second.dwTime);
		}
		fputs("=====================================================\n", fp);
		fflush(fp);
	}
#endif

	if (!ret)
		RecvErrorPacket(header);

	static DWORD s_nextRefreshTime = ELTimer_GetMSec();

	DWORD curTime = ELTimer_GetMSec();
	if (s_nextRefreshTime > curTime)
		return;

	if (m_isRefreshCharacterWnd)
	{
		m_isRefreshCharacterWnd = false;
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshCharacter", Py_BuildValue("()"));
		s_nextRefreshTime = curTime + 300;
	}

	if (m_isRefreshEquipmentWnd)
	{
		m_isRefreshEquipmentWnd = false;
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshEquipment", Py_BuildValue("()"));
		s_nextRefreshTime = curTime + 300;
	}

	if (m_isRefreshInventoryWnd)
	{
		m_isRefreshInventoryWnd = false;
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshInventory", Py_BuildValue("()"));
		s_nextRefreshTime = curTime + 300;
	}

	if (m_isRefreshExchangeWnd)
	{
		m_isRefreshExchangeWnd = false;
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshExchange", Py_BuildValue("()"));
		s_nextRefreshTime = curTime + 300;
	}

	if (m_isRefreshSkillWnd)
	{
		m_isRefreshSkillWnd = false;
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshSkill", Py_BuildValue("()"));
		s_nextRefreshTime = curTime + 300;
	}

	if (m_isRefreshSafeboxWnd)
	{
		m_isRefreshSafeboxWnd = false;
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshSafebox", Py_BuildValue("()"));
		s_nextRefreshTime = curTime + 300;
	}

	if (m_isRefreshMallWnd)
	{
		m_isRefreshMallWnd = false;
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshMall", Py_BuildValue("()"));
		s_nextRefreshTime = curTime + 300;
	}

	if (m_isRefreshStatus)
	{
		m_isRefreshStatus = false;
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshStatus", Py_BuildValue("()"));
		s_nextRefreshTime = curTime + 300;
	}

	if (m_isRefreshMessengerWnd)
	{
		m_isRefreshMessengerWnd = false;
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshMessenger", Py_BuildValue("()"));
		s_nextRefreshTime = curTime + 300;
	}

	if (m_isRefreshGuildWndInfoPage)
	{
		m_isRefreshGuildWndInfoPage = false;
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshGuildInfoPage", Py_BuildValue("()"));
		s_nextRefreshTime = curTime + 300;
	}

	if (m_isRefreshGuildWndBoardPage)
	{
		m_isRefreshGuildWndBoardPage = false;
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshGuildBoardPage", Py_BuildValue("()"));
		s_nextRefreshTime = curTime + 300;
	}

	if (m_isRefreshGuildWndMemberPage)
	{
		m_isRefreshGuildWndMemberPage = false;
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshGuildMemberPage", Py_BuildValue("()"));
		s_nextRefreshTime = curTime + 300;
	}

	if (m_isRefreshGuildWndMemberPageGradeComboBox)
	{
		m_isRefreshGuildWndMemberPageGradeComboBox = false;
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshGuildMemberPageGradeComboBox", Py_BuildValue("()"));
		s_nextRefreshTime = curTime + 300;
	}

	if (m_isRefreshGuildWndSkillPage)
	{
		m_isRefreshGuildWndSkillPage = false;
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshGuildSkillPage", Py_BuildValue("()"));
		s_nextRefreshTime = curTime + 300;
	}

	if (m_isRefreshGuildWndGradePage)
	{
		m_isRefreshGuildWndGradePage = false;
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshGuildGradePage", Py_BuildValue("()"));
		s_nextRefreshTime = curTime + 300;
	}
	
#if defined(ENABLE_PREMIUM_PRIVATE_SHOP)
	if (m_isRefreshPrivateShopWindow)
	{
		m_isRefreshPrivateShopWindow = false;
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshPrivateShopWindow", Py_BuildValue("()"));
		s_nextRefreshTime = curTime + 300;
	}
#endif
}

void CPythonNetworkStream::__InitializeGamePhase()
{
	__ServerTimeSync_Initialize();

	m_isRefreshStatus = false;
	m_isRefreshCharacterWnd = false;
	m_isRefreshEquipmentWnd = false;
	m_isRefreshInventoryWnd = false;
	m_isRefreshExchangeWnd = false;
	m_isRefreshSkillWnd = false;
	m_isRefreshSafeboxWnd = false;
	m_isRefreshMallWnd = false;
	m_isRefreshMessengerWnd = false;
	m_isRefreshGuildWndInfoPage = false;
	m_isRefreshGuildWndBoardPage = false;
	m_isRefreshGuildWndMemberPage = false;
	m_isRefreshGuildWndMemberPageGradeComboBox = false;
	m_isRefreshGuildWndSkillPage = false;
	m_isRefreshGuildWndGradePage = false;

	m_EmoticonStringVector.clear();

	m_pInstTarget = NULL;
}

void CPythonNetworkStream::Warp(LONG lGlobalX, LONG lGlobalY)
{
	CPythonBackground& rkBgMgr = CPythonBackground::Instance();
	rkBgMgr.SetShadowLevel(CPythonBackground::SHADOW_NONE);
	rkBgMgr.Destroy();

	rkBgMgr.Create();
	rkBgMgr.Warp(lGlobalX, lGlobalY);
	rkBgMgr.RefreshShadowLevel();

	LONG lLocalX = lGlobalX;
	LONG lLocalY = lGlobalY;
	__GlobalPositionToLocalPosition(lLocalX, lLocalY);
	float fHeight = CPythonBackground::Instance().GetHeight(float(lLocalX), float(lLocalY));

	IAbstractApplication& rkApp = IAbstractApplication::GetSingleton();
	rkApp.SetCenterPosition(float(lLocalX), float(lLocalY), fHeight);

	__ShowMapName(lLocalX, lLocalY);
}

void CPythonNetworkStream::__ShowMapName(LONG lLocalX, LONG lLocalY)
{
	const std::string& c_rstrMapFileName = CPythonBackground::Instance().GetWarpMapName();
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "ShowMapName", Py_BuildValue("(sii)", c_rstrMapFileName.c_str(), lLocalX, lLocalY));
}

void CPythonNetworkStream::__LeaveGamePhase()
{
	CInstanceBase::ClearPVPKeySystem();

	__ClearNetworkActorManager();

	m_bComboSkillFlag = FALSE;

	IAbstractCharacterManager& rkChrMgr = IAbstractCharacterManager::GetSingleton();
	rkChrMgr.Destroy();

	CPythonItem& rkItemMgr = CPythonItem::Instance();
	rkItemMgr.Destroy();
}

void CPythonNetworkStream::SetGamePhase()
{
	if ("Game" != m_strPhase)
		m_phaseLeaveFunc.Run();

	Tracen("");
	Tracen("## Network - Game Phase ##");
	Tracen("");

	m_strPhase = "Game";

	m_dwChangingPhaseTime = ELTimer_GetMSec();
	m_phaseProcessFunc.Set(this, &CPythonNetworkStream::GamePhase);
	m_phaseLeaveFunc.Set(this, &CPythonNetworkStream::__LeaveGamePhase);

	// Main Character

	IAbstractPlayer& rkPlayer = IAbstractPlayer::GetSingleton();
	rkPlayer.SetMainCharacterIndex(GetMainActorVID());

	__RefreshStatus();
}

bool CPythonNetworkStream::RecvObserverAddPacket()
{
	TPacketGCObserverAdd kObserverAddPacket;
	if (!Recv(sizeof(kObserverAddPacket), &kObserverAddPacket))
		return false;

	CPythonMiniMap::Instance().AddObserver(
		kObserverAddPacket.vid,
		kObserverAddPacket.x * 100.0f,
		kObserverAddPacket.y * 100.0f);

	return true;
}

#if defined(ENABLE_SEND_TARGET_INFO)
bool CPythonNetworkStream::SendTargetInfoPacket(DWORD dwVID)
{
	TPacketCGTargetInfo TargetInfoPacket;
	TargetInfoPacket.bHeader = HEADER_CG_TARGET_INFO;
	TargetInfoPacket.dwVID = dwVID;

	if (!Send(sizeof(TargetInfoPacket), &TargetInfoPacket))
		return false;

	return SendSequence();
}
#endif


bool CPythonNetworkStream::RecvObserverRemovePacket()
{
	TPacketGCObserverAdd kObserverRemovePacket;
	if (!Recv(sizeof(kObserverRemovePacket), &kObserverRemovePacket))
		return false;

	CPythonMiniMap::Instance().RemoveObserver(
		kObserverRemovePacket.vid
	);

	return true;
}

bool CPythonNetworkStream::RecvObserverMovePacket()
{
	TPacketGCObserverMove kObserverMovePacket;
	if (!Recv(sizeof(kObserverMovePacket), &kObserverMovePacket))
		return false;

	CPythonMiniMap::Instance().MoveObserver(
		kObserverMovePacket.vid,
		kObserverMovePacket.x * 100.0f,
		kObserverMovePacket.y * 100.0f);

	return true;
}

bool CPythonNetworkStream::RecvWarpPacket()
{
	TPacketGCWarp kWarpPacket;

	if (!Recv(sizeof(kWarpPacket), &kWarpPacket))
		return false;

#if defined(ENABLE_LOADING_PERFORMANCE) && defined(__WARP_SHOWER__)
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OpenWarpShowerWindow", Py_BuildValue("()"));
#endif

	__DirectEnterMode_Set(m_dwSelectedCharacterIndex);

	CNetworkStream::Connect((DWORD)kWarpPacket.lAddr, kWarpPacket.wPort);

	return true;
}

bool CPythonNetworkStream::RecvDuelStartPacket()
{
	TPacketGCDuelStart kDuelStartPacket;
	if (!Recv(sizeof(kDuelStartPacket), &kDuelStartPacket))
		return false;

	DWORD count = (kDuelStartPacket.wSize - sizeof(kDuelStartPacket)) / sizeof(DWORD);

	CPythonCharacterManager& rkChrMgr = CPythonCharacterManager::Instance();

	CInstanceBase* pkInstMain = rkChrMgr.GetMainInstancePtr();
	if (!pkInstMain)
	{
		TraceError("CPythonNetworkStream::RecvDuelStartPacket - MainCharacter is NULL");
		return false;
	}
	DWORD dwVIDSrc = pkInstMain->GetVirtualID();
	DWORD dwVIDDest;

	for (DWORD i = 0; i < count; i++)
	{
		Recv(sizeof(dwVIDDest), &dwVIDDest);
		CInstanceBase::InsertDUELKey(dwVIDSrc, dwVIDDest);
	}

	if (count == 0)
		pkInstMain->SetDuelMode(CInstanceBase::DUEL_CANNOTATTACK);
	else
		pkInstMain->SetDuelMode(CInstanceBase::DUEL_START);

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "CloseTargetBoard", Py_BuildValue("()"));

	rkChrMgr.RefreshAllPCTextTail();

	return true;
}

bool CPythonNetworkStream::RecvPVPPacket()
{
	TPacketGCPVP kPVPPacket;
	if (!Recv(sizeof(kPVPPacket), &kPVPPacket))
		return false;

	CPythonCharacterManager& rkChrMgr = CPythonCharacterManager::Instance();
	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();

	switch (kPVPPacket.bMode)
	{
	case PVP_MODE_AGREE:
		rkChrMgr.RemovePVPKey(kPVPPacket.dwVIDSrc, kPVPPacket.dwVIDDst);

		// 상대가 나(Dst)에게 동의를 구했을때
		if (rkPlayer.IsMainCharacterIndex(kPVPPacket.dwVIDDst))
			rkPlayer.RememberChallengeInstance(kPVPPacket.dwVIDSrc);

		// 상대에게 동의를 구한 동안에는 대결 불능
		if (rkPlayer.IsMainCharacterIndex(kPVPPacket.dwVIDSrc))
			rkPlayer.RememberCantFightInstance(kPVPPacket.dwVIDDst);
		break;
	case PVP_MODE_REVENGE:
	{
		rkChrMgr.RemovePVPKey(kPVPPacket.dwVIDSrc, kPVPPacket.dwVIDDst);

		DWORD dwKiller = kPVPPacket.dwVIDSrc;
		DWORD dwVictim = kPVPPacket.dwVIDDst;

		// 내(victim)가 상대에게 복수할 수 있을때
		if (rkPlayer.IsMainCharacterIndex(dwVictim))
			rkPlayer.RememberRevengeInstance(dwKiller);

		// 상대(victim)가 나에게 복수하는 동안에는 대결 불능
		if (rkPlayer.IsMainCharacterIndex(dwKiller))
			rkPlayer.RememberCantFightInstance(dwVictim);
		break;
	}

	case PVP_MODE_FIGHT:
		rkChrMgr.InsertPVPKey(kPVPPacket.dwVIDSrc, kPVPPacket.dwVIDDst);
		rkPlayer.ForgetInstance(kPVPPacket.dwVIDSrc);
		rkPlayer.ForgetInstance(kPVPPacket.dwVIDDst);
		break;
	case PVP_MODE_NONE:
		rkChrMgr.RemovePVPKey(kPVPPacket.dwVIDSrc, kPVPPacket.dwVIDDst);
		rkPlayer.ForgetInstance(kPVPPacket.dwVIDSrc);
		rkPlayer.ForgetInstance(kPVPPacket.dwVIDDst);
		break;
	}

	// NOTE : PVP 토글시 TargetBoard 를 업데이트 합니다.
	__RefreshTargetBoardByVID(kPVPPacket.dwVIDSrc);
	__RefreshTargetBoardByVID(kPVPPacket.dwVIDDst);

	return true;
}

// DELETEME
/*
void CPythonNetworkStream::__SendWarpPacket()
{
	TPacketCGWarp kWarpPacket;
	kWarpPacket.bHeader=HEADER_GC_WARP;
	if (!Send(sizeof(kWarpPacket), &kWarpPacket))
	{
		return;
	}
}
*/
void CPythonNetworkStream::NotifyHack(const char* c_szMsg)
{
	if (!m_kQue_stHack.empty())
		if (c_szMsg == m_kQue_stHack.back())
			return;

	m_kQue_stHack.push_back(c_szMsg);
}

bool CPythonNetworkStream::__SendHack(const char* c_szMsg)
{
	Tracen(c_szMsg);

	TPacketCGHack kPacketHack;
	kPacketHack.bHeader = HEADER_CG_HACK;
	strncpy(kPacketHack.szBuf, c_szMsg, sizeof(kPacketHack.szBuf) - 1);

	if (!Send(sizeof(kPacketHack), &kPacketHack))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendMessengerAddByVIDPacket(DWORD vid)
{
	TPacketCGMessenger packet;
	packet.header = HEADER_CG_MESSENGER;
	packet.subheader = MESSENGER_SUBHEADER_CG_ADD_BY_VID;
	if (!Send(sizeof(packet), &packet))
		return false;
	if (!Send(sizeof(vid), &vid))
		return false;
	return SendSequence();
}

bool CPythonNetworkStream::SendMessengerAddByNamePacket(const char* c_szName)
{
	TPacketCGMessenger packet;
	packet.header = HEADER_CG_MESSENGER;
	packet.subheader = MESSENGER_SUBHEADER_CG_ADD_BY_NAME;
	if (!Send(sizeof(packet), &packet))
		return false;
	char szName[CHARACTER_NAME_MAX_LEN];
	strncpy(szName, c_szName, CHARACTER_NAME_MAX_LEN - 1);
	szName[CHARACTER_NAME_MAX_LEN - 1] = '\0'; // #720: 메신저 이름 관련 버퍼 오버플로우 버그 수정

	if (!Send(sizeof(szName), &szName))
		return false;
	Tracef(" SendMessengerAddByNamePacket : %s\n", c_szName);
	return SendSequence();
}

bool CPythonNetworkStream::SendMessengerRemovePacket(const char* c_szKey, const char* c_szName)
{
	TPacketCGMessenger packet;
	packet.header = HEADER_CG_MESSENGER;
	packet.subheader = MESSENGER_SUBHEADER_CG_REMOVE;
	if (!Send(sizeof(packet), &packet))
		return false;
	char szKey[CHARACTER_NAME_MAX_LEN];
	strncpy(szKey, c_szKey, CHARACTER_NAME_MAX_LEN - 1);
	if (!Send(sizeof(szKey), &szKey))
		return false;
	__RefreshTargetBoardByName(c_szName);
	return SendSequence();
}

#if defined(ENABLE_MESSENGER_RENEWAL)
void CPythonNetworkStream::RequestMessengerRefresh()
{
}

bool CPythonNetworkStream::SendMessengerSetConnectionStatePacket(BYTE bConnectionState)
{
	TPacketCGMessenger packet;
	packet.header = HEADER_CG_MESSENGER;
	packet.subheader = MESSENGER_SUBHEADER_CG_SET_CONNECTION_STATE;
	if (!Send(sizeof(packet), &packet))
		return false;

	TPacketCGMessengerSetConnectionState statePacket;
	statePacket.bConnectionState = bConnectionState;
	if (!Send(sizeof(statePacket), &statePacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendMessengerSetStatusMessagePacket(const char* c_szMessage)
{
	TPacketCGMessenger packet;
	packet.header = HEADER_CG_MESSENGER;
	packet.subheader = MESSENGER_SUBHEADER_CG_SET_STATUS_MESSAGE;
	if (!Send(sizeof(packet), &packet))
		return false;

	TPacketCGMessengerSetStatusMessage msgPacket;
	memset(&msgPacket, 0, sizeof(msgPacket));
	if (c_szMessage)
		strncpy_s(msgPacket.szStatusMessage, sizeof(msgPacket.szStatusMessage), c_szMessage, _TRUNCATE);

	if (!Send(sizeof(msgPacket), &msgPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendMessengerDeleteStatusMessagePacket()
{
	TPacketCGMessenger packet;
	packet.header = HEADER_CG_MESSENGER;
	packet.subheader = MESSENGER_SUBHEADER_CG_DELETE_STATUS_MESSAGE;
	if (!Send(sizeof(packet), &packet))
		return false;

	return SendSequence();
}
#endif


#if defined(ENABLE_MESSENGER_BLOCK)
bool CPythonNetworkStream::SendMessengerBlockAddByVIDPacket(DWORD vid)
{
	TPacketCGMessenger packet;
	packet.header = HEADER_CG_MESSENGER;
	packet.subheader = MESSENGER_SUBHEADER_CG_BLOCK_ADD_BY_VID;
	if (!Send(sizeof(packet), &packet))
		return false;
	if (!Send(sizeof(vid), &vid))
		return false;
	return SendSequence();
}

bool CPythonNetworkStream::SendMessengerBlockAddByNamePacket(const char* c_szName)
{
	TPacketCGMessenger packet;
	packet.header = HEADER_CG_MESSENGER;
	packet.subheader = MESSENGER_SUBHEADER_CG_BLOCK_ADD_BY_NAME;
	if (!Send(sizeof(packet), &packet))
		return false;
	char szName[CHARACTER_NAME_MAX_LEN];
	strncpy(szName, c_szName, CHARACTER_NAME_MAX_LEN - 1);
	szName[CHARACTER_NAME_MAX_LEN - 1] = '\0';

	if (!Send(sizeof(szName), &szName))
		return false;
	Tracef(" SendMessengerBlockAddByNamePacket : %s\n", c_szName);
	return SendSequence();
}

bool CPythonNetworkStream::SendMessengerBlockRemoveByVIDPacket(const char* c_szKey, const char* c_szName)
{
	TPacketCGMessenger packet;
	packet.header = HEADER_CG_MESSENGER;
	packet.subheader = MESSENGER_SUBHEADER_CG_BLOCK_REMOVE;
	if (!Send(sizeof(packet), &packet))
		return false;
	char szKey[CHARACTER_NAME_MAX_LEN];
	strncpy(szKey, c_szKey, CHARACTER_NAME_MAX_LEN - 1);
	if (!Send(sizeof(szKey), &szKey))
		return false;
	__RefreshTargetBoardByName(c_szName);
	return SendSequence();
}
#endif


bool CPythonNetworkStream::SendCharacterStatePacket(const TPixelPosition& c_rkPPosDst, float fDstRot, UINT eFunc, UINT uArg)
{
	NANOBEGIN
		if (!__CanActMainInstance())
			return true;

	if (fDstRot < 0.0f)
		fDstRot = 360 + fDstRot;
	else if (fDstRot > 360.0f)
		fDstRot = fmodf(fDstRot, 360.0f);

	// TODO: 나중에 패킷이름을 바꾸자
	TPacketCGMove kStatePacket;
	kStatePacket.bHeader = HEADER_CG_CHARACTER_MOVE;
	kStatePacket.bFunc = eFunc;
	kStatePacket.bArg = uArg;
	kStatePacket.bRot = fDstRot / 5.0f;
	kStatePacket.lX = long(c_rkPPosDst.x);
	kStatePacket.lY = long(c_rkPPosDst.y);
	kStatePacket.dwTime = ELTimer_GetServerMSec();

	assert(kStatePacket.lX >= 0 && kStatePacket.lX < 204800);

	__LocalPositionToGlobalPosition(kStatePacket.lX, kStatePacket.lY);

	if (!Send(sizeof(kStatePacket), &kStatePacket))
	{
		Tracenf("CPythonNetworkStream::SendCharacterStatePacket(dwCmdTime=%u, fDstPos=(%f, %f), fDstRot=%f, eFunc=%d uArg=%d) - PACKET SEND ERROR",
			kStatePacket.dwTime,
			float(kStatePacket.lX),
			float(kStatePacket.lY),
			fDstRot,
			kStatePacket.bFunc,
			kStatePacket.bArg);
		return false;
	}
	NANOEND
		return SendSequence();
}

// NOTE : SlotIndex는 임시
bool CPythonNetworkStream::SendUseSkillPacket(DWORD dwSkillIndex, DWORD dwTargetVID)
{
	TPacketCGUseSkill UseSkillPacket;
	UseSkillPacket.bHeader = HEADER_CG_USE_SKILL;
	UseSkillPacket.dwVnum = dwSkillIndex;
	UseSkillPacket.dwTargetVID = dwTargetVID;

	if (!Send(sizeof(TPacketCGUseSkill), &UseSkillPacket))
	{
		Tracen("CPythonNetworkStream::SendUseSkillPacket - SEND PACKET ERROR");
		return false;
	}

	return SendSequence();
}

bool CPythonNetworkStream::SendChatPacket(const char* c_szChat, BYTE byType)
{
	if (strlen(c_szChat) == 0)
		return true;

	if (strlen(c_szChat) >= 512)
		return true;

	if (c_szChat[0] == '/')
	{
		if (1 == strlen(c_szChat))
		{
			if (!m_strLastCommand.empty())
				c_szChat = m_strLastCommand.c_str();
		}
		else
		{
			m_strLastCommand = c_szChat;
		}
	}

	if (ClientCommand(c_szChat))
		return true;

	int iTextLen = strlen(c_szChat) + 1;
	TPacketCGChat ChatPacket;
	ChatPacket.header = HEADER_CG_CHAT;
	ChatPacket.length = sizeof(ChatPacket) + iTextLen;
	ChatPacket.type = byType;

	if (!Send(sizeof(ChatPacket), &ChatPacket))
		return false;

	if (!Send(iTextLen, c_szChat))
		return false;

	return SendSequence();
}

//////////////////////////////////////////////////////////////////////////
// Emoticon
void CPythonNetworkStream::RegisterEmoticonString(const char* pcEmoticonString)
{
	if (m_EmoticonStringVector.size() >= CInstanceBase::EMOTICON_NUM)
	{
		TraceError("Can't register emoticon string... vector is full (size:%d)", m_EmoticonStringVector.size());
		return;
	}
	m_EmoticonStringVector.push_back(pcEmoticonString);
}

bool CPythonNetworkStream::ParseEmoticon(const char* pChatMsg, DWORD* pdwEmoticon)
{
	for (DWORD dwEmoticonIndex = 0; dwEmoticonIndex < m_EmoticonStringVector.size(); ++dwEmoticonIndex)
	{
		if (strlen(pChatMsg) > m_EmoticonStringVector[dwEmoticonIndex].size())
			continue;

		const char* pcFind = strstr(pChatMsg, m_EmoticonStringVector[dwEmoticonIndex].c_str());

		if (pcFind != pChatMsg)
			continue;

		*pdwEmoticon = dwEmoticonIndex;

		return true;
	}

	return false;
}
// Emoticon
//////////////////////////////////////////////////////////////////////////

void CPythonNetworkStream::__ConvertEmpireText(DWORD dwEmpireID, char* szText)
{
	if (dwEmpireID < 1 || dwEmpireID>3)
		return;

	UINT uHanPos;

	STextConvertTable& rkTextConvTable = m_aTextConvTable[dwEmpireID - 1];

	BYTE* pbText = (BYTE*)szText;
	while (*pbText)
	{
		if (*pbText & 0x80)
		{
			if (pbText[0] >= 0xb0 && pbText[0] <= 0xc8 && pbText[1] >= 0xa1 && pbText[1] <= 0xfe)
			{
				uHanPos = (pbText[0] - 0xb0) * (0xfe - 0xa1 + 1) + (pbText[1] - 0xa1);
				pbText[0] = rkTextConvTable.aacHan[uHanPos][0];
				pbText[1] = rkTextConvTable.aacHan[uHanPos][1];
			}
			pbText += 2;
		}
		else
		{
			if (*pbText >= 'a' && *pbText <= 'z')
			{
				*pbText = rkTextConvTable.acLower[*pbText - 'a'];
			}
			else if (*pbText >= 'A' && *pbText <= 'Z')
			{
				*pbText = rkTextConvTable.acUpper[*pbText - 'A'];
			}
			pbText++;
		}
	}
}

static std::string SBS(const std::string& c_str, const std::string& c_strStartDelim, const std::string& c_strEndDelim)
{
	unsigned u_strFirstDelimPos = c_str.find(c_strStartDelim);
	unsigned u_strEndPosFirstDelim = u_strFirstDelimPos + c_strStartDelim.length();
	unsigned u_strLastDelimPos = c_str.find_first_of(c_strEndDelim, u_strEndPosFirstDelim);
	return c_str.substr(u_strEndPosFirstDelim, u_strLastDelimPos - u_strEndPosFirstDelim);
}

const char* FilterChat(const char* c_pszBuffer)
{
	std::string strChatBuf = c_pszBuffer;

	std::string strHyperItemLink = "|cffffc700|H";
	std::string strNHyperItemLink = "|cfff1e6c0|H";

	/// HyperLink w/ Attr
	std::string::size_type xPos1 = 0;
	while ((xPos1 = strChatBuf.find(strHyperItemLink, xPos1)) != std::string::npos)
	{
		xPos1 += strHyperItemLink.length();

		std::string strElement = strChatBuf.substr(xPos1, strChatBuf.length());

		if (strElement.find("[") != std::string::npos && strElement.find("]") != std::string::npos)
		{
			std::string strItemLink = SBS(strElement, "", "|h"); // ITEM
			std::string strItemVnum = SBS(strElement, "item:", ":");
			DWORD dwItemVnum = htoi(strItemVnum.c_str()); // VNUM
			std::string strItemName = SBS(strElement, "[", "]").c_str(); // ITEM NAME

			CItemManager::Instance().SelectItemData(dwItemVnum);
			CItemData* pItemData = CItemManager::Instance().GetSelectedItemDataPointer();

			const char* c_pszItemName = pItemData->GetName();

			{
				char szSearchBuf[1024 + 1];
				snprintf(szSearchBuf, sizeof(szSearchBuf), "[%s]", strItemName.c_str());
				std::string strReplace(szSearchBuf);

				char szReplaceBuf[1024 + 1];
				snprintf(szReplaceBuf, sizeof(szReplaceBuf), "[%s]", c_pszItemName); // Replace VNUM w/ NAME

				std::string::size_type zReplacePos = strChatBuf.find(strReplace);
				strChatBuf.replace(zReplacePos, strReplace.length(), szReplaceBuf);
			}
		}

	}

	// Normal HyperLink
	std::string::size_type xPos2 = 0;
	while ((xPos2 = strChatBuf.find(strNHyperItemLink, xPos2)) != std::string::npos)
	{
		xPos2 += strNHyperItemLink.length();

		std::string strElement = strChatBuf.substr(xPos2, strChatBuf.length());

		if (strElement.find("[") != std::string::npos && strElement.find("]") != std::string::npos)
		{
			std::string strItemLink = SBS(strElement, "", "|h"); // ITEM
			std::string strItemVnum = SBS(strElement, "item:", ":");
			int32_t dwItemVnum = htoi(strItemVnum.c_str()); // VNUM
			std::string strItemName = SBS(strElement, "[", "]").c_str(); // ITEM NAME

			CItemManager::Instance().SelectItemData(dwItemVnum);
			CItemData* pItemData = CItemManager::Instance().GetSelectedItemDataPointer();

			const char* c_pszItemName = pItemData->GetName();

			{
				char szSearchBuf[1024 + 1];
				snprintf(szSearchBuf, sizeof(szSearchBuf), "[%s]", strItemName.c_str());
				std::string strReplace(szSearchBuf);

				char szReplaceBuf[1024 + 1];
				snprintf(szReplaceBuf, sizeof(szReplaceBuf), "[%s]", c_pszItemName); // Replace VNUM w/ NAME

				std::string::size_type zReplacePos = strChatBuf.find(strReplace);
				strChatBuf.replace(zReplacePos, strReplace.length(), szReplaceBuf);
			}
		}
	}

	static char szTmpBuf[1024 + 1] = {};
	const char* c_szpFilterBuf = strChatBuf.c_str();
	snprintf(szTmpBuf, sizeof(szTmpBuf), "%s", c_szpFilterBuf);

	return szTmpBuf;
}

bool CPythonNetworkStream::RecvChatPacket()
{
	TPacketGCChat kChat;
	char buf[1024 + 1];
	char line[1024 + 1];

	if (!Recv(sizeof(kChat), &kChat))
		return false;

	UINT uChatSize = kChat.size - sizeof(kChat);

	if (!Recv(uChatSize, buf))
		return false;

	buf[uChatSize] = '\0';

	if (LocaleService_IsEUROPE() && GetDefaultCodePage() == 1256)
	{
		char* p = strchr(buf, ':');
		if (p && p[1] == ' ')
			p[1] = 0x08;
	}

	if (kChat.type >= CHAT_TYPE_MAX_NUM)
		return true;

	if (CHAT_TYPE_COMMAND == kChat.type)
	{
		ServerCommand(buf);
		return true;
	}
#if defined(ENABLE_12ZI)
	else if (CHAT_TYPE_MISSION == kChat.type)
	{
		if (uChatSize)
			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_SetMissionMessage", Py_BuildValue("(s)", buf));
		else
			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_CleanMissionMessage", Py_BuildValue("()"));

		return true;
	}
	else if (CHAT_TYPE_SUB_MISSION == kChat.type)
	{
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_SetSubMissionMessage", Py_BuildValue("(s)", buf));
		return true;
	}
#endif

	if (kChat.dwVID != 0)
	{
		CPythonCharacterManager& rkChrMgr = CPythonCharacterManager::Instance();
		CInstanceBase* pkInstChatter = rkChrMgr.GetInstancePtr(kChat.dwVID);

		if (NULL == pkInstChatter)
			return true;

		switch (kChat.type)
		{
		case CHAT_TYPE_TALKING:
		case CHAT_TYPE_PARTY:
		case CHAT_TYPE_GUILD:
		case CHAT_TYPE_SHOUT:
		case CHAT_TYPE_WHISPER: // Only Client Enum
		{
			char* p = strchr(buf, ':');

			if (p)
				p += 2;
			else
				p = buf;

			DWORD dwEmoticon;

#if defined(ENABLE_MESSENGER_BLOCK)
			if (CPythonMessenger::Instance().IsBlockFriendByName(pkInstChatter->GetNameString()))
				return true;
#endif

			if (ParseEmoticon(p, &dwEmoticon))
			{
				pkInstChatter->SetEmoticon(dwEmoticon);
				return true;
			}
			else
			{
				if (gs_bEmpireLanuageEnable)
				{
					CInstanceBase* pkInstMain = rkChrMgr.GetMainInstancePtr();
					if (pkInstMain)
						if (!pkInstMain->IsSameEmpire(*pkInstChatter))
							__ConvertEmpireText(pkInstChatter->GetEmpireID(), p);
				}

				if (m_isEnableChatInsultFilter)
				{
					if (false == pkInstChatter->IsNPC() && false == pkInstChatter->IsEnemy())
					{
						__FilterInsult(p, strlen(p));
					}
				}

				if (pkInstChatter->IsNPC() || pkInstChatter->IsEnemy())
				{
					std::string strChat(buf, sizeof(buf));

					unsigned uFirstDelim = strChat.find("[");
					unsigned uLastDelim = strChat.find("]");

					std::string strFilter = strChat.substr(uFirstDelim + 1, uLastDelim - uFirstDelim);
					DWORD dwVnum = atoi(strFilter.c_str());

					const char* c_szMobChat = GetLocaleQuestVnum(dwVnum);

					_snprintf(line, sizeof(line), "%s", c_szMobChat);
					break; return true;
				}

				_snprintf(line, sizeof(line), "%s", p);
			}
		}
		break;

		case CHAT_TYPE_COMMAND: /* 명령 */
		case CHAT_TYPE_INFO: /* 정보 (아이템을 집었다, 경험치를 얻었다. 등) */
		case CHAT_TYPE_NOTICE: /* 공지사항 */
		case CHAT_TYPE_BIG_NOTICE:
		case CHAT_TYPE_BIG_CONTROL_NOTICE:
#if defined(ENABLE_DICE_SYSTEM)
		case CHAT_TYPE_DICE_INFO:
#endif
#if defined(ENABLE_CHATTING_WINDOW_RENEWAL)
		case CHAT_TYPE_EXP_INFO:
		case CHAT_TYPE_ITEM_INFO:
		case CHAT_TYPE_MONEY_INFO:
#endif
		case CHAT_TYPE_MAX_NUM:
		default:
			_snprintf(line, sizeof(line), "%s", buf);
			break;
		}

		if (CHAT_TYPE_SHOUT != kChat.type)
		{
			CPythonTextTail::Instance().RegisterChatTail(kChat.dwVID, FilterChat(line));
		}

		if (pkInstChatter->IsPC())
		{
#if defined(ENABLE_MESSENGER_BLOCK)
			if (CPythonMessenger::Instance().IsBlockFriendByName(pkInstChatter->GetNameString()))
				return true;
#endif

			CPythonChat::Instance().AppendChat(kChat.type, FilterChat(buf));
		}
	}
	else
	{
		if (CHAT_TYPE_NOTICE == kChat.type)
		{
			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_SetTipMessage", Py_BuildValue("(s)", buf));
		}
		else if (CHAT_TYPE_BIG_NOTICE == kChat.type)
		{
			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_SetBigMessage", Py_BuildValue("(s)", buf));
		}
		else if (CHAT_TYPE_SHOUT == kChat.type)
		{
			char* p = strchr(buf, ':');

			if (p)
			{
				if (m_isEnableChatInsultFilter)
					__FilterInsult(p, strlen(p));
			}
		}

		CPythonChat::Instance().AppendChat(kChat.type, FilterChat(buf));
	}

	return true;
}

bool CPythonNetworkStream::RecvWhisperPacket()
{
	TPacketGCWhisper whisperPacket;
	char buf[512 + 1];

	if (!Recv(sizeof(whisperPacket), &whisperPacket))
		return false;

	assert(whisperPacket.wSize - sizeof(whisperPacket) < 512);

	if (!Recv(whisperPacket.wSize - sizeof(whisperPacket), &buf))
		return false;

	buf[whisperPacket.wSize - sizeof(whisperPacket)] = '\0';

	static char line[256];
	if (CPythonChat::WHISPER_TYPE_CHAT == whisperPacket.bType || CPythonChat::WHISPER_TYPE_GM == whisperPacket.bType)
	{
		_snprintf(line, sizeof(line), "%s : %s", whisperPacket.szNameFrom, FilterChat(buf));
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OnRecvWhisper", Py_BuildValue("(iss)", (int)whisperPacket.bType, whisperPacket.szNameFrom, line));
	}
	else if (CPythonChat::WHISPER_TYPE_SYSTEM == whisperPacket.bType || CPythonChat::WHISPER_TYPE_ERROR == whisperPacket.bType)
	{
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OnRecvWhisperSystemMessage", Py_BuildValue("(iss)", (int)whisperPacket.bType, whisperPacket.szNameFrom, buf));
	}
	else
	{
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OnRecvWhisperError", Py_BuildValue("(iss)", (int)whisperPacket.bType, whisperPacket.szNameFrom, buf));
	}

	return true;
}

bool CPythonNetworkStream::SendWhisperPacket(const char* name, const char* c_szChat)
{
	if (strlen(c_szChat) >= 255)
		return true;

	int iTextLen = strlen(c_szChat) + 1;
	TPacketCGWhisper WhisperPacket;
	WhisperPacket.bHeader = HEADER_CG_WHISPER;
	WhisperPacket.wSize = sizeof(WhisperPacket) + iTextLen;

	strncpy(WhisperPacket.szNameTo, name, sizeof(WhisperPacket.szNameTo) - 1);

	if (!Send(sizeof(WhisperPacket), &WhisperPacket))
		return false;

	if (!Send(iTextLen, c_szChat))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::RecvPointChange()
{
	TPacketGCPointChange PointChange;

	if (!Recv(sizeof(TPacketGCPointChange), &PointChange))
	{
		Tracen("Recv Point Change Packet Error");
		return false;
	}

	CPythonCharacterManager& rkChrMgr = CPythonCharacterManager::Instance();
	rkChrMgr.ShowPointEffect(PointChange.wType, PointChange.dwVID);

	CInstanceBase* pInstance = CPythonCharacterManager::Instance().GetMainInstancePtr();

	// Point
	if (pInstance)
	{
		if (PointChange.dwVID == pInstance->GetVirtualID())
		{
			CPythonPlayer& rkPlayer = CPythonPlayer::Instance();
			rkPlayer.SetStatus(PointChange.wType, PointChange.value);

			switch (PointChange.wType)
			{
			case POINT_STAT_RESET_COUNT:
				__RefreshStatus();
				break;
#if defined(ENABLE_IMPROVED_LOGOUT_POINTS)
			case POINT_PLAYTIME:
				m_akSimplePlayerInfo[m_dwSelectedCharacterIndex].dwPlayMinutes = PointChange.value;
				break;
#endif
			case POINT_LEVEL:
#if defined(ENABLE_IMPROVED_LOGOUT_POINTS)
				m_akSimplePlayerInfo[m_dwSelectedCharacterIndex].byLevel = PointChange.value;
				__RefreshStatus();
				__RefreshSkillWindow();
				break;
#endif
			case POINT_ST:
#if defined(ENABLE_IMPROVED_LOGOUT_POINTS)
				m_akSimplePlayerInfo[m_dwSelectedCharacterIndex].byST = PointChange.value;
				__RefreshStatus();
				__RefreshSkillWindow();
				break;
#endif
			case POINT_DX:
#if defined(ENABLE_IMPROVED_LOGOUT_POINTS)
				m_akSimplePlayerInfo[m_dwSelectedCharacterIndex].byDX = PointChange.value;
				__RefreshStatus();
				__RefreshSkillWindow();
				break;
#endif
			case POINT_HT:
#if defined(ENABLE_IMPROVED_LOGOUT_POINTS)
				m_akSimplePlayerInfo[m_dwSelectedCharacterIndex].byHT = PointChange.value;
				__RefreshStatus();
				__RefreshSkillWindow();
				break;
#endif
			case POINT_IQ:
#if defined(ENABLE_IMPROVED_LOGOUT_POINTS)
				m_akSimplePlayerInfo[m_dwSelectedCharacterIndex].byIQ = PointChange.value;
				__RefreshStatus();
				__RefreshSkillWindow();
				break;
#else
				__RefreshStatus();
				__RefreshSkillWindow();
				break;
#endif

#if defined(ENABLE_CONQUEROR_LEVEL)
			case POINT_CONQUEROR_LEVEL:
	#if defined(ENABLE_IMPROVED_LOGOUT_POINTS)
			{
				m_akSimplePlayerInfo[m_dwSelectedCharacterIndex].byConquerorLevel = PointChange.value;
				__RefreshStatus();
				__RefreshSkillWindow();
			} break;
	#endif
			case POINT_SUNGMA_STR:
	#if defined(ENABLE_IMPROVED_LOGOUT_POINTS)
			{
				m_akSimplePlayerInfo[m_dwSelectedCharacterIndex].bySungmaStr = PointChange.value;
				__RefreshStatus();
				__RefreshSkillWindow();
			} break;
	#endif
			case POINT_SUNGMA_HP:
	#if defined(ENABLE_IMPROVED_LOGOUT_POINTS)
			{
				m_akSimplePlayerInfo[m_dwSelectedCharacterIndex].bySungmaHp = PointChange.value;
				__RefreshStatus();
				__RefreshSkillWindow();
			} break;
	#endif
			case POINT_SUNGMA_MOVE:
	#if defined(ENABLE_IMPROVED_LOGOUT_POINTS)
			{
				m_akSimplePlayerInfo[m_dwSelectedCharacterIndex].bySungmaMove = PointChange.value;
				__RefreshStatus();
				__RefreshSkillWindow();
			} break;
	#endif
			case POINT_SUNGMA_IMMUNE:
	#if defined(ENABLE_IMPROVED_LOGOUT_POINTS)
			{
				m_akSimplePlayerInfo[m_dwSelectedCharacterIndex].bySungmaImmune = PointChange.value;
				__RefreshStatus();
				__RefreshSkillWindow();
			} break;
	#else
			{
				__RefreshStatus();
				__RefreshSkillWindow();
			} break;
	#endif
#endif

			case POINT_SKILL:
			case POINT_SUB_SKILL:
			case POINT_HORSE_SKILL:
				__RefreshSkillWindow();
				break;
			case POINT_ENERGY:
				if (PointChange.value == 0)
				{
					rkPlayer.SetStatus(POINT_ENERGY_END_TIME, 0);
				}
				__RefreshStatus();
				break;
			default:
				__RefreshStatus();
				break;
			}

			if (POINT_GOLD == PointChange.wType)
			{
				if (PointChange.amount > 0)
				{
					PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OnPickMoney", Py_BuildValue("(i)", PointChange.amount));
				}
			}

#if defined(ENABLE_CHEQUE_SYSTEM)
			if (POINT_CHEQUE == PointChange.wType)
			{
				if (PointChange.amount > 0)
				{
					PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OnPickCheque", Py_BuildValue("(i)", PointChange.amount));
				}
			}
#endif

#if defined(ENABLE_GEM_SYSTEM)
			if (POINT_GEM == PointChange.wType)
			{
				if (PointChange.amount > 0)
				{
					PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OnPickGem", Py_BuildValue("(i)", PointChange.amount));
				}
			}
#endif
		}
	}
	else
	{
		pInstance = CPythonCharacterManager::Instance().GetInstancePtr(PointChange.dwVID);
		if (pInstance && PointChange.wType == POINT_LEVEL)
		{
			pInstance->SetLevel(PointChange.value);
			pInstance->UpdateTextTailLevel(PointChange.value);
		}
#if defined(ENABLE_CONQUEROR_LEVEL)
		if (pInstance && PointChange.wType == POINT_CONQUEROR_LEVEL)
		{
			pInstance->SetConquerorLevelText(PointChange.value);
			pInstance->UpdateTextTailLevel(PointChange.value);
		}
#endif
	}

	return true;
}

#if defined(ENABLE_GEM_SYSTEM)
bool CPythonNetworkStream::RecvGemShopOpen()
{
	TPacketGCGemShopItems p_gemshop_refresh;
	if (!Recv(sizeof(p_gemshop_refresh), &p_gemshop_refresh))
		return false;

	CPythonPlayer::Instance().ClearGemShopItemVector();
	for (BYTE i = 0; i < GEM_SHOP_HOST_ITEM_MAX_NUM; ++i)
	{
		TGemShopItem packet_gemshop_item{};
		packet_gemshop_item.display_pos = p_gemshop_refresh.gemShopItems[i].display_pos;
		packet_gemshop_item.status = p_gemshop_refresh.gemShopItems[i].status;
		packet_gemshop_item.unlocked = p_gemshop_refresh.gemShopItems[i].unlocked;

		packet_gemshop_item.vnum = p_gemshop_refresh.gemShopItems[i].vnum;
		packet_gemshop_item.count = p_gemshop_refresh.gemShopItems[i].count;
		packet_gemshop_item.price = p_gemshop_refresh.gemShopItems[i].price;

		CPythonPlayer::Instance().SetGemShopOpenSlotItemCount(i, p_gemshop_refresh.bGemShopOpenSlotItemCount[i]);

		CPythonPlayer::Instance().SetGemShopItemData(p_gemshop_refresh.gemShopItems[i].display_pos, packet_gemshop_item);
	}

	CPythonPlayer::Instance().SetGemShopRefreshTime(p_gemshop_refresh.nextRefreshTime);
	CPythonPlayer::Instance().SetGemShopOpenSlotCount(p_gemshop_refresh.bGemShopOpenSlotCount);

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OpenGemShop", Py_BuildValue("()"));
	return true;
}

bool CPythonNetworkStream::RecvRefreshGemShopWIndow()
{
	TPacketGCGemShopItems p_gemshop_refresh;
	if (!Recv(sizeof(p_gemshop_refresh), &p_gemshop_refresh))
		return false;

	CPythonPlayer::Instance().ClearGemShopItemVector();
	for (BYTE i = 0; i < GEM_SHOP_HOST_ITEM_MAX_NUM; ++i)
	{
		TGemShopItem packet_gemshop_item{};
		packet_gemshop_item.display_pos = p_gemshop_refresh.gemShopItems[i].display_pos;
		packet_gemshop_item.status = p_gemshop_refresh.gemShopItems[i].status;
		packet_gemshop_item.unlocked = p_gemshop_refresh.gemShopItems[i].unlocked;

		packet_gemshop_item.vnum = p_gemshop_refresh.gemShopItems[i].vnum;
		packet_gemshop_item.count = p_gemshop_refresh.gemShopItems[i].count;
		packet_gemshop_item.price = p_gemshop_refresh.gemShopItems[i].price;

		CPythonPlayer::Instance().SetGemShopOpenSlotItemCount(i, p_gemshop_refresh.bGemShopOpenSlotItemCount[i]);

		CPythonPlayer::Instance().SetGemShopItemData(p_gemshop_refresh.gemShopItems[i].display_pos, packet_gemshop_item);
	}

	CPythonPlayer::Instance().SetGemShopRefreshTime(p_gemshop_refresh.nextRefreshTime);
	CPythonPlayer::Instance().SetGemShopOpenSlotCount(p_gemshop_refresh.bGemShopOpenSlotCount);

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshGemShopWIndow", Py_BuildValue("()"));
	return true;
}

bool CPythonNetworkStream::RecvGemShopSlotBuy()
{
	TPacketGCGemShopBuy p_gemshop_buy;
	if (!Recv(sizeof(p_gemshop_buy), &p_gemshop_buy))
		return false;

	CPythonPlayer::Instance().SetGemShopSlotAdd(p_gemshop_buy.bSlotIndex, p_gemshop_buy.bEnable);
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "GemShopSlotBuy", Py_BuildValue("(ii)", p_gemshop_buy.bSlotIndex, p_gemshop_buy.bEnable));

	return true;
}

bool CPythonNetworkStream::RecvGemShopSlotAdd()
{
	TPacketGCGemShopAdd p_gemshop_add;
	if (!Recv(sizeof(p_gemshop_add), &p_gemshop_add))
		return false;

	const BYTE bGemShopOpenSlotCount = CPythonPlayer::Instance().GetGemShopOpenSlotCount() + 1;
	CPythonPlayer::Instance().SetGemShopOpenSlotCount(bGemShopOpenSlotCount);
	CPythonPlayer::Instance().SetGemShopSlotAdd(p_gemshop_add.bSlotIndex, p_gemshop_add.bEnable);
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "GemShopSlotAdd", Py_BuildValue("(ii)", p_gemshop_add.bSlotIndex, p_gemshop_add.bEnable));

	return true;
}

bool CPythonNetworkStream::SendSelectmetinstone(DWORD dwItemPos)
{
	TPacketCGScriptSelectItemEx kScriptSelectItemEx{};
	kScriptSelectItemEx.header = HEADER_CG_SCRIPT_SELECT_ITEM_EX;
	kScriptSelectItemEx.selection = dwItemPos;

	if (!Send(sizeof(kScriptSelectItemEx), &kScriptSelectItemEx))
		return false;

	return SendSequence();
}
#endif


bool CPythonNetworkStream::RecvStunPacket()
{
	TPacketGCStun StunPacket;

	if (!Recv(sizeof(StunPacket), &StunPacket))
	{
		Tracen("CPythonNetworkStream::RecvStunPacket Error");
		return false;
	}

	//Tracef("RecvStunPacket %d\n", StunPacket.vid);

	CPythonCharacterManager& rkChrMgr = CPythonCharacterManager::Instance();
	CInstanceBase* pkInstSel = rkChrMgr.GetInstancePtr(StunPacket.vid);

	if (pkInstSel)
	{
		if (CPythonCharacterManager::Instance().GetMainInstancePtr() == pkInstSel)
			pkInstSel->Die();
		else
			pkInstSel->Stun();
	}

	return true;
}

bool CPythonNetworkStream::RecvDeadPacket()
{
	TPacketGCDead DeadPacket;
	if (!Recv(sizeof(DeadPacket), &DeadPacket))
	{
		Tracen("CPythonNetworkStream::RecvDeadPacket Error");
		return false;
	}

	CPythonCharacterManager& rkChrMgr = CPythonCharacterManager::Instance();
	CInstanceBase* pkChrInstSel = rkChrMgr.GetInstancePtr(DeadPacket.vid);
	if (pkChrInstSel)
	{
		CInstanceBase* pkInstMain = rkChrMgr.GetMainInstancePtr();
		if (pkInstMain == pkChrInstSel)
		{
			Tracenf("On MainActor");

			if (!pkInstMain->GetDuelMode())
			{
				PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OnGameOver", Py_BuildValue("()"));
			}
			CPythonPlayer::Instance().NotifyDeadMainCharacter();
#if defined(ENABLE_SKILL_COOLTIME_UPDATE)
			CPythonPlayer::Instance().ResetSkillCoolTimes();
#endif
		}

		pkChrInstSel->Die();
	}

	return true;
}

bool CPythonNetworkStream::SendCharacterPositionPacket(BYTE iPosition)
{
	TPacketCGPosition PositionPacket;

	PositionPacket.header = HEADER_CG_CHARACTER_POSITION;
	PositionPacket.position = iPosition;

	if (!Send(sizeof(TPacketCGPosition), &PositionPacket))
	{
		Tracen("Send Character Position Packet Error");
		return false;
	}

	return SendSequence();
}

#if defined(ENABLE_EXTEND_INVEN_SYSTEM)
bool CPythonNetworkStream::SendInventoryUnlockSlot()
{
	if (!__CanActMainInstance())
		return true;

	TPacketCGInventory InventoryUnlockSlotPacket;
	InventoryUnlockSlotPacket.header = HEADER_CG_INVENTORY_UNLOCK;

	if (!Send(sizeof(TPacketCGInventory), &InventoryUnlockSlotPacket))
	{
		Tracen("Send Inventory Unlock Slot Packet Error");
		return false;
	}

	return SendSequence();
}
#endif


bool CPythonNetworkStream::SendOnClickPacket(DWORD vid)
{
	TPacketCGOnClick OnClickPacket;
	OnClickPacket.header = HEADER_CG_ON_CLICK;
	OnClickPacket.vid = vid;

	if (!Send(sizeof(OnClickPacket), &OnClickPacket))
	{
		Tracen("Send On_Click Packet Error");
		return false;
	}

	Tracef("SendOnClickPacket\n");
	return SendSequence();
}

bool CPythonNetworkStream::RecvCharacterPositionPacket()
{
	TPacketGCPosition PositionPacket;

	if (!Recv(sizeof(TPacketGCPosition), &PositionPacket))
		return false;

	CInstanceBase* pChrInstance = CPythonCharacterManager::Instance().GetInstancePtr(PositionPacket.vid);

	if (!pChrInstance)
		return true;

	//pChrInstance->UpdatePosition(PositionPacket.position);

	return true;
}

bool CPythonNetworkStream::RecvMotionPacket()
{
	TPacketGCMotion MotionPacket;

	if (!Recv(sizeof(TPacketGCMotion), &MotionPacket))
		return false;

	CInstanceBase* pMainInstance = CPythonCharacterManager::Instance().GetInstancePtr(MotionPacket.vid);
	CInstanceBase* pVictimInstance = NULL;

	if (0 != MotionPacket.victim_vid)
		pVictimInstance = CPythonCharacterManager::Instance().GetInstancePtr(MotionPacket.victim_vid);

	if (!pMainInstance)
		return false;

	return true;
}

bool CPythonNetworkStream::RecvShopPacket()
{
	std::vector<char> vecBuffer;
	vecBuffer.clear();

	TPacketGCShop packet_shop;
	if (!Recv(sizeof(packet_shop), &packet_shop))
		return false;

	int iSize = packet_shop.size - sizeof(packet_shop);
	if (iSize > 0)
	{
		vecBuffer.resize(iSize);
		if (!Recv(iSize, &vecBuffer[0]))
			return false;
	}

	switch (packet_shop.subheader)
	{
	case SHOP_SUBHEADER_GC_START:
	{
		CPythonShop::Instance().Clear();

		DWORD dwVID = *(DWORD*)&vecBuffer[0];

		TPacketGCShopStart* pShopStartPacket = (TPacketGCShopStart*)&vecBuffer[4];
#if defined(ENABLE_MYSHOP_DECO)
		BYTE shop_tab_count = pShopStartPacket->shop_tab_count;
		CPythonShop::instance().SetTabCount(shop_tab_count);
	#if defined(ENABLE_SHOPEX_RENEWAL)
			CPythonShop::Instance().SetShopExLoading(false);
	#endif
#endif
		for (BYTE iItemIndex = 0; iItemIndex < SHOP_HOST_ITEM_MAX_NUM; ++iItemIndex)
		{
			CPythonShop::Instance().SetItemData(iItemIndex, pShopStartPacket->items[iItemIndex]);
		}
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "StartShop", Py_BuildValue("(i)", dwVID));
	}
	break;

	case SHOP_SUBHEADER_GC_START_EX:
	{
		CPythonShop::Instance().Clear();

		TPacketGCShopStartEx* pShopStartPacket = (TPacketGCShopStartEx*)&vecBuffer[0];
		size_t read_point = sizeof(TPacketGCShopStartEx);

		DWORD dwVID = pShopStartPacket->owner_vid;
		BYTE shop_tab_count = pShopStartPacket->shop_tab_count;

		CPythonShop::instance().SetTabCount(shop_tab_count);

		for (BYTE i = 0; i < shop_tab_count; i++)
		{
			TPacketGCShopStartEx::TSubPacketShopTab* pPackTab = (TPacketGCShopStartEx::TSubPacketShopTab*)&vecBuffer[read_point];
			read_point += sizeof(TPacketGCShopStartEx::TSubPacketShopTab);

			CPythonShop::instance().SetTabCoinType(i, pPackTab->coin_type);
			CPythonShop::instance().SetTabName(i, pPackTab->name);

			struct packet_shop_item* item = &pPackTab->items[0];

			for (BYTE j = 0; j < SHOP_HOST_ITEM_MAX_NUM; j++)
			{
				TShopItemData* itemData = (item + j);
#if defined(ENABLE_SHOPEX_RENEWAL)
				CPythonShop::Instance().SetShopExLoading(true);
#endif
				CPythonShop::Instance().SetItemData(i, j, *itemData);
			}
		}

		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "StartShop", Py_BuildValue("(i)", dwVID));
	}
	break;

	case SHOP_SUBHEADER_GC_END:
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "EndShop", Py_BuildValue("()"));
		break;

	case SHOP_SUBHEADER_GC_UPDATE_ITEM:
	{
		TPacketGCShopUpdateItem* pShopUpdateItemPacket = (TPacketGCShopUpdateItem*)&vecBuffer[0];
		CPythonShop::Instance().SetItemData(pShopUpdateItemPacket->pos, pShopUpdateItemPacket->item);
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshShop", Py_BuildValue("()"));
	}
	break;

	case SHOP_SUBHEADER_GC_UPDATE_PRICE:
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "SetShopSellingPrice", Py_BuildValue("(i)", *(int*)&vecBuffer[0]));
		break;

	case SHOP_SUBHEADER_GC_NOT_ENOUGH_MONEY:
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OnShopError", Py_BuildValue("(s)", "NOT_ENOUGH_MONEY"));
		break;

	case SHOP_SUBHEADER_GC_NOT_ENOUGH_MONEY_EX:
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OnShopError", Py_BuildValue("(s)", "NOT_ENOUGH_MONEY_EX"));
		break;

#if defined(ENABLE_CHEQUE_SYSTEM)
	case SHOP_SUBHEADER_GC_NOT_ENOUGH_CHEQUE:
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OnShopError", Py_BuildValue("(s)", "NOT_ENOUGH_MONEY"));
		break;

	case SHOP_SUBHEADER_GC_NOT_ENOUGH_CHEQUE_EX:
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OnShopError", Py_BuildValue("(s)", "NOT_ENOUGH_MONEY"));
		break;
#endif

	case SHOP_SUBHEADER_GC_SOLDOUT:
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OnShopError", Py_BuildValue("(s)", "SOLDOUT"));
		break;

	case SHOP_SUBHEADER_GC_INVENTORY_FULL:
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OnShopError", Py_BuildValue("(s)", "INVENTORY_FULL"));
		break;

	case SHOP_SUBHEADER_GC_INVALID_POS:
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OnShopError", Py_BuildValue("(s)", "INVALID_POS"));
		break;

#if defined(ENABLE_SHOPEX_RENEWAL)
	case SHOP_SUBHEADER_GC_NOT_ENOUGH_ITEM:
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OnShopError", Py_BuildValue("(s)", "NOT_ENOUGH_ITEM"));
		break;

	case SHOP_SUBHEADER_GC_NOT_ENOUGH_EXP:
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OnShopError", Py_BuildValue("(s)", "NOT_ENOUGH_EXP"));
		break;
#endif

	default:
		TraceError("CPythonNetworkStream::RecvShopPacket: Unknown subheader\n");
		break;
	}

	return true;
}

bool CPythonNetworkStream::RecvExchangePacket()
{
	TPacketGCExchange exchange_packet;

	if (!Recv(sizeof(exchange_packet), &exchange_packet))
		return false;

	switch (exchange_packet.subheader)
	{
	case EXCHANGE_SUBHEADER_GC_START:
		CPythonExchange::Instance().Clear();
		CPythonExchange::Instance().Start();
		CPythonExchange::Instance().SetSelfName(CPythonPlayer::Instance().GetName());
#ifdef ENABLE_NEW_EXCHANGE_WINDOW
		CPythonExchange::Instance().SetSelfRace(CPythonPlayer::Instance().GetRace());
		CPythonExchange::Instance().SetSelfLevel(CPythonPlayer::Instance().GetStatus(POINT_LEVEL));
#endif

		{
			CInstanceBase* pCharacterInstance = CPythonCharacterManager::Instance().GetInstancePtr(exchange_packet.arg1);

			if (pCharacterInstance)
			{
				CPythonExchange::Instance().SetTargetName(pCharacterInstance->GetNameString());
#ifdef ENABLE_NEW_EXCHANGE_WINDOW
				CPythonExchange::Instance().SetTargetRace(pCharacterInstance->GetRace());
				CPythonExchange::Instance().SetTargetLevel(pCharacterInstance->GetLevel());
#endif
				CPythonExchange::Instance().SetLevelToTarget(pCharacterInstance->GetLevel());
			}
		}

		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "StartExchange", Py_BuildValue("()"));
		break;

	case EXCHANGE_SUBHEADER_GC_ITEM_ADD:
		if (exchange_packet.is_me)
		{
			int iSlotIndex = exchange_packet.arg2.cell;
			CPythonExchange::Instance().SetItemToSelf(iSlotIndex, exchange_packet.arg1, (WORD)exchange_packet.arg3);

			for (int i = 0; i < ITEM_SOCKET_SLOT_MAX_NUM; ++i)
				CPythonExchange::Instance().SetItemMetinSocketToSelf(iSlotIndex, i, exchange_packet.alValues[i]);
#if defined(ENABLE_APPLY_RANDOM)
			for (int j = 0; j < ITEM_APPLY_RANDOM_SLOT_MAX_NUM; ++j)
				CPythonExchange::Instance().SetItemApplyRandomToSelf(iSlotIndex, j, exchange_packet.aApplyRandom[j].wType, exchange_packet.aApplyRandom[j].sValue);
#endif
#if defined(ENABLE_ITEM_VALUE10)
			for (int k = 0; k < ITEM_MIN_MAX_VALUE_MAX_NUM; ++k)
				CPythonExchange::Instance().SetItemMinMaxValueToSelf(iSlotIndex, k, exchange_packet.alMinMaxValue[k]);
#endif
			for (int j = 0; j < ITEM_ATTRIBUTE_SLOT_MAX_NUM; ++j)
				CPythonExchange::Instance().SetItemAttributeToSelf(iSlotIndex, j, exchange_packet.aAttr[j].wType, exchange_packet.aAttr[j].sValue);
#if defined(ENABLE_GROWTH_PET_SYSTEM)
			CPythonPlayer::Instance().SetPetInfo(exchange_packet.aPetInfo);
#endif
#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
			CPythonExchange::Instance().SetItemChangeLookVnumToSelf(iSlotIndex, exchange_packet.dwTransmutationVnum);
#endif
#if defined(ENABLE_REFINE_ELEMENT)
			CPythonExchange::Instance().SetItemRefineElementToSelf(iSlotIndex, exchange_packet.dwRefineElement);
#endif
#if defined(ENABLE_SET_ITEM)
			CPythonExchange::Instance().SetItemSetValue(iSlotIndex, exchange_packet.set_value, true);
#endif
#if defined(WJ_ENABLE_TRADABLE_ICON)
			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "AddExchangeItemSlotIndex", Py_BuildValue("(i)", exchange_packet.arg4.cell));
#endif
		}
		else
		{
			int iSlotIndex = exchange_packet.arg2.cell;
			CPythonExchange::Instance().SetItemToTarget(iSlotIndex, exchange_packet.arg1, (WORD)exchange_packet.arg3);

			for (int i = 0; i < ITEM_SOCKET_SLOT_MAX_NUM; ++i)
				CPythonExchange::Instance().SetItemMetinSocketToTarget(iSlotIndex, i, exchange_packet.alValues[i]);
#if defined(ENABLE_APPLY_RANDOM)
			for (int j = 0; j < ITEM_APPLY_RANDOM_SLOT_MAX_NUM; ++j)
				CPythonExchange::Instance().SetItemApplyRandomToTarget(iSlotIndex, j, exchange_packet.aApplyRandom[j].wType, exchange_packet.aApplyRandom[j].sValue);
#endif
#if defined(ENABLE_ITEM_VALUE10)
			for (int k = 0; k < ITEM_MIN_MAX_VALUE_MAX_NUM; ++k)
				CPythonExchange::Instance().SetItemMinMaxValueToSelf(iSlotIndex, k, exchange_packet.alMinMaxValue[k]);
#endif
			for (int j = 0; j < ITEM_ATTRIBUTE_SLOT_MAX_NUM; ++j)
				CPythonExchange::Instance().SetItemAttributeToTarget(iSlotIndex, j, exchange_packet.aAttr[j].wType, exchange_packet.aAttr[j].sValue);
#if defined(ENABLE_GROWTH_PET_SYSTEM)
			CPythonPlayer::Instance().SetPetInfo(exchange_packet.aPetInfo);
#endif
#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
			CPythonExchange::Instance().SetItemChangeLookVnumToTarget(iSlotIndex, exchange_packet.dwTransmutationVnum);
#endif
#if defined(ENABLE_REFINE_ELEMENT)
			CPythonExchange::Instance().SetItemRefineElementToTarget(iSlotIndex, exchange_packet.dwRefineElement);
#endif
#if defined(ENABLE_SET_ITEM)
			CPythonExchange::Instance().SetItemSetValue(iSlotIndex, exchange_packet.set_value, false);
#endif
		}

		__RefreshExchangeWindow();
		__RefreshInventoryWindow();
		break;

	case EXCHANGE_SUBHEADER_GC_ITEM_DEL:
		if (exchange_packet.is_me)
		{
			CPythonExchange::Instance().DelItemOfSelf((WORD)exchange_packet.arg1);
		}
		else
		{
			CPythonExchange::Instance().DelItemOfTarget((WORD)exchange_packet.arg1);
		}
		__RefreshExchangeWindow();
		__RefreshInventoryWindow();
		break;

	case EXCHANGE_SUBHEADER_GC_ELK_ADD:
		if (exchange_packet.is_me)
			CPythonExchange::Instance().SetElkToSelf(exchange_packet.arg1);
		else
			CPythonExchange::Instance().SetElkToTarget(exchange_packet.arg1);

		__RefreshExchangeWindow();
		break;

#if defined(ENABLE_CHEQUE_SYSTEM)
	case EXCHANGE_SUBHEADER_GC_CHEQUE_ADD:
		if (exchange_packet.is_me)
			CPythonExchange::Instance().SetChequeToSelf(exchange_packet.arg1);
		else
			CPythonExchange::Instance().SetChequeToTarget(exchange_packet.arg1);

		__RefreshExchangeWindow();
		break;
#endif

	case EXCHANGE_SUBHEADER_GC_ACCEPT:
		if (exchange_packet.is_me)
		{
			CPythonExchange::Instance().SetAcceptToSelf((BYTE)exchange_packet.arg1);
		}
		else
		{
			CPythonExchange::Instance().SetAcceptToTarget((BYTE)exchange_packet.arg1);
		}
		__RefreshExchangeWindow();
		break;

	case EXCHANGE_SUBHEADER_GC_END:
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "EndExchange", Py_BuildValue("()"));
		__RefreshInventoryWindow();
		CPythonExchange::Instance().End();
		break;

	case EXCHANGE_SUBHEADER_GC_ALREADY:
		Tracef("trade_already");
		break;

	case EXCHANGE_SUBHEADER_GC_LESS_ELK:
		Tracef("trade_less_elk");
		break;
	};

	return true;
}

bool CPythonNetworkStream::RecvQuestInfoPacket()
{
	TPacketGCQuestInfo QuestInfo;

	if (!Peek(sizeof(TPacketGCQuestInfo), &QuestInfo))
	{
		Tracen("Recv Quest Info Packet Error #1");
		return false;
	}

	if (!Peek(QuestInfo.size))
	{
		Tracen("Recv Quest Info Packet Error #2");
		return false;
	}

	Recv(sizeof(TPacketGCQuestInfo));

	const BYTE& c_rFlag = QuestInfo.flag;

	enum
	{
		QUEST_PACKET_TYPE_NONE,
		QUEST_PACKET_TYPE_BEGIN,
		QUEST_PACKET_TYPE_UPDATE,
		QUEST_PACKET_TYPE_END,
	};

	enum EQuestLen
	{
		QUEST_TITLE_NAME_LEN = 32, // 32 (client)
		QUEST_CLOCK_NAME_LEN = 16,
		QUEST_COUNTER_NAME_LEN = 16,
		QUEST_ICON_FILE_NAME_LEN = 24,
	};

	BYTE byQuestPacketType = QUEST_PACKET_TYPE_NONE;

	if (0 != (c_rFlag & QUEST_SEND_IS_BEGIN))
	{
		BYTE isBegin;
		if (!Recv(sizeof(isBegin), &isBegin))
			return false;

		if (isBegin)
			byQuestPacketType = QUEST_PACKET_TYPE_BEGIN;
		else
			byQuestPacketType = QUEST_PACKET_TYPE_END;
	}
	else
	{
		byQuestPacketType = QUEST_PACKET_TYPE_UPDATE;
	}

	// Recv Data Start
	char szTitle[QUEST_TITLE_NAME_LEN + 1] = "";
	char szClockName[QUEST_CLOCK_NAME_LEN + 1] = "";
	int iClockValue = 0;
	char szCounterName[QUEST_COUNTER_NAME_LEN + 1] = "";
	int iCounterValue = 0;
	char szIconFileName[QUEST_ICON_FILE_NAME_LEN + 1] = "";

	if (0 != (c_rFlag & QUEST_SEND_TITLE))
	{
		if (!Recv(sizeof(szTitle), &szTitle))
			return false;

		szTitle[QUEST_TITLE_NAME_LEN] = '\0';
	}
	if (0 != (c_rFlag & QUEST_SEND_CLOCK_NAME))
	{
		if (!Recv(sizeof(szClockName), &szClockName))
			return false;

		szClockName[QUEST_CLOCK_NAME_LEN] = '\0';
	}
	if (0 != (c_rFlag & QUEST_SEND_CLOCK_VALUE))
	{
		if (!Recv(sizeof(iClockValue), &iClockValue))
			return false;
	}
	if (0 != (c_rFlag & QUEST_SEND_COUNTER_NAME))
	{
		if (!Recv(sizeof(szCounterName), &szCounterName))
			return false;

		szCounterName[QUEST_COUNTER_NAME_LEN] = '\0';
	}
	if (0 != (c_rFlag & QUEST_SEND_COUNTER_VALUE))
	{
		if (!Recv(sizeof(iCounterValue), &iCounterValue))
			return false;
	}
	if (0 != (c_rFlag & QUEST_SEND_ICON_FILE))
	{
		if (!Recv(sizeof(szIconFileName), &szIconFileName))
			return false;

		szIconFileName[QUEST_ICON_FILE_NAME_LEN] = '\0';
	}
	// Recv Data End

	CPythonQuest& rkQuest = CPythonQuest::Instance();

	// Process Start
	if (QUEST_PACKET_TYPE_END == byQuestPacketType)
	{
		rkQuest.DeleteQuestInstance(QuestInfo.index);
#if defined(ENABLE_QUEST_RENEWAL)
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "DeleteQuest", Py_BuildValue("(ii)", QuestInfo.type, QuestInfo.index));
#endif
	}
	else if (QUEST_PACKET_TYPE_UPDATE == byQuestPacketType)
	{
		if (!rkQuest.IsQuest(QuestInfo.index))
		{
#if defined(ENABLE_QUEST_RENEWAL)
			rkQuest.MakeQuest(QuestInfo.index, QuestInfo.type, QuestInfo.is_confirmed);
#else
			rkQuest.MakeQuest(QuestInfo.index);
#endif
		}

		if (strlen(szTitle) > 0)
			rkQuest.SetQuestTitle(QuestInfo.index, szTitle);
		if (strlen(szClockName) > 0)
			rkQuest.SetQuestClockName(QuestInfo.index, szClockName);
		if (strlen(szCounterName) > 0)
			rkQuest.SetQuestCounterName(QuestInfo.index, szCounterName);
		if (strlen(szIconFileName) > 0)
			rkQuest.SetQuestIconFileName(QuestInfo.index, szIconFileName);

		if (c_rFlag & QUEST_SEND_CLOCK_VALUE)
			rkQuest.SetQuestClockValue(QuestInfo.index, iClockValue);
		if (c_rFlag & QUEST_SEND_COUNTER_VALUE)
			rkQuest.SetQuestCounterValue(QuestInfo.index, iCounterValue);

#if defined(ENABLE_QUEST_RENEWAL)
		rkQuest.SetQuestIsConfirmed(QuestInfo.index, QuestInfo.is_confirmed);
#endif
	}
	else if (QUEST_PACKET_TYPE_BEGIN == byQuestPacketType)
	{
		CPythonQuest::SQuestInstance QuestInstance;
		QuestInstance.dwIndex = QuestInfo.index;
		QuestInstance.strTitle = szTitle;
		QuestInstance.strClockName = szClockName;
		QuestInstance.iClockValue = iClockValue;
		QuestInstance.strCounterName = szCounterName;
		QuestInstance.iCounterValue = iCounterValue;
		QuestInstance.strIconFileName = szIconFileName;
		//CPythonQuest::Instance().RegisterQuestInstance(QuestInstance);
		rkQuest.RegisterQuestInstance(QuestInstance);
	}
	// Process Start End

#if defined(ENABLE_QUEST_RENEWAL)
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshQuest", Py_BuildValue("(ii)", QuestInfo.type, QuestInfo.index));
#else
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshQuest", Py_BuildValue("()"));
#endif
	return true;
}

bool CPythonNetworkStream::RecvQuestConfirmPacket()
{
	TPacketGCQuestConfirm kQuestConfirmPacket;
	if (!Recv(sizeof(kQuestConfirmPacket), &kQuestConfirmPacket))
	{
		Tracen("RecvQuestConfirmPacket Error");
		return false;
	}

	PyObject* poArg = Py_BuildValue("(sii)", kQuestConfirmPacket.msg, kQuestConfirmPacket.timeout, kQuestConfirmPacket.requestPID);
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_OnQuestConfirm", poArg);
	return true;
}

bool CPythonNetworkStream::RecvRequestMakeGuild()
{
	TPacketGCBlank blank;
	if (!Recv(sizeof(blank), &blank))
	{
		Tracen("RecvRequestMakeGuild Packet Error");
		return false;
	}

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "AskGuildName", Py_BuildValue("()"));

	return true;
}

void CPythonNetworkStream::ToggleGameDebugInfo()
{
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "ToggleDebugInfo", Py_BuildValue("()"));
}

bool CPythonNetworkStream::SendExchangeStartPacket(DWORD vid)
{
	if (!__CanActMainInstance())
		return true;

	TPacketCGExchange	packet;

	packet.header = HEADER_CG_EXCHANGE;
	packet.subheader = EXCHANGE_SUBHEADER_CG_START;
	packet.arg1 = vid;

	if (!Send(sizeof(packet), &packet))
	{
		Tracef("send_trade_start_packet Error\n");
		return false;
	}

	Tracef("send_trade_start_packet vid %d \n", vid);
	return SendSequence();
}

bool CPythonNetworkStream::SendExchangeElkAddPacket(DWORD elk)
{
	if (!__CanActMainInstance())
		return true;

	TPacketCGExchange	packet;

	packet.header = HEADER_CG_EXCHANGE;
	packet.subheader = EXCHANGE_SUBHEADER_CG_ELK_ADD;
	packet.arg1 = elk;

	if (!Send(sizeof(packet), &packet))
	{
		Tracef("send_trade_elk_add_packet Error\n");
		return false;
	}

	return SendSequence();
}

#if defined(ENABLE_CHEQUE_SYSTEM)
bool CPythonNetworkStream::SendExchangeChequeAddPacket(DWORD cheque)
{
	if (!__CanActMainInstance())
		return true;

	TPacketCGExchange	packet;

	packet.header = HEADER_CG_EXCHANGE;
	packet.subheader = EXCHANGE_SUBHEADER_CG_CHEQUE_ADD;
	packet.arg1 = cheque;

	if (!Send(sizeof(packet), &packet))
	{
		Tracef("send_trade_cheque_add_packet Error\n");
		return false;
	}

	return SendSequence();
}
#endif


#if defined(ENABLE_SAFEBOX_IMPROVING)
bool CPythonNetworkStream::SendExchangeItemAddPacket(TItemPos ItemPos, BYTE byDisplayPos, bool SelectPosAuto)
#else
bool CPythonNetworkStream::SendExchangeItemAddPacket(TItemPos ItemPos, BYTE byDisplayPos)
#endif
{
	if (!__CanActMainInstance())
		return true;

	TPacketCGExchange packet;

	packet.header = HEADER_CG_EXCHANGE;
	packet.subheader = EXCHANGE_SUBHEADER_CG_ITEM_ADD;
	packet.Pos = ItemPos;
	packet.arg2 = byDisplayPos;
#if defined(ENABLE_SAFEBOX_IMPROVING)
	packet.SelectPosAuto = SelectPosAuto;
#endif

	if (!Send(sizeof(packet), &packet))
	{
		Tracef("send_trade_item_add_packet Error\n");
		return false;
	}

	return SendSequence();
}

bool CPythonNetworkStream::SendExchangeItemDelPacket(BYTE pos)
{
	assert(!"Can't be called function - CPythonNetworkStream::SendExchangeItemDelPacket");
	return true;

	if (!__CanActMainInstance())
		return true;

	TPacketCGExchange	packet;

	packet.header = HEADER_CG_EXCHANGE;
	packet.subheader = EXCHANGE_SUBHEADER_CG_ITEM_DEL;
	packet.arg1 = pos;

	if (!Send(sizeof(packet), &packet))
	{
		Tracef("send_trade_item_del_packet Error\n");
		return false;
	}

	return SendSequence();
}

bool CPythonNetworkStream::SendExchangeAcceptPacket()
{
	if (!__CanActMainInstance())
		return true;

	TPacketCGExchange	packet;

	packet.header = HEADER_CG_EXCHANGE;
	packet.subheader = EXCHANGE_SUBHEADER_CG_ACCEPT;

	if (!Send(sizeof(packet), &packet))
	{
		Tracef("send_trade_accept_packet Error\n");
		return false;
	}

	return SendSequence();
}

bool CPythonNetworkStream::SendExchangeExitPacket()
{
	if (!__CanActMainInstance())
		return true;

	TPacketCGExchange	packet;

	packet.header = HEADER_CG_EXCHANGE;
	packet.subheader = EXCHANGE_SUBHEADER_CG_CANCEL;

	if (!Send(sizeof(packet), &packet))
	{
		Tracef("send_trade_exit_packet Error\n");
		return false;
	}

	return SendSequence();
}

// PointReset
bool CPythonNetworkStream::SendPointResetPacket()
{
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "StartPointReset", Py_BuildValue("()"));
	return true;
}

bool CPythonNetworkStream::__IsPlayerAttacking()
{
	CPythonCharacterManager& rkChrMgr = CPythonCharacterManager::Instance();
	CInstanceBase* pkInstMain = rkChrMgr.GetMainInstancePtr();

	if (!pkInstMain)
		return false;

	if (!pkInstMain->IsAttacking())
		return false;

	return true;
}

bool CPythonNetworkStream::RecvScriptPacket()
{
	TPacketGCScript ScriptPacket;

	if (!Recv(sizeof(TPacketGCScript), &ScriptPacket))
	{
		TraceError("RecvScriptPacket_RecvError");
		return false;
	}

	if (ScriptPacket.size < sizeof(TPacketGCScript))
	{
		TraceError("RecvScriptPacket_SizeError");
		return false;
	}

	ScriptPacket.size -= sizeof(TPacketGCScript);

	static std::string str;
	str = "";
	str.resize(ScriptPacket.size + 1);

	if (!Recv(ScriptPacket.size, &str[0]))
		return false;

	str[str.size() - 1] = '\0';

	int iIndex = CPythonEventManager::Instance().RegisterEventSetFromString(str);

	if (-1 != iIndex)
	{
		CPythonEventManager::Instance().SetVisibleLineCount(iIndex, 30);
		CPythonNetworkStream::Instance().OnScriptEventStart(ScriptPacket.skin, iIndex);
	}

	return true;
}

bool CPythonNetworkStream::SendScriptAnswerPacket(int iAnswer)
{
	TPacketCGScriptAnswer ScriptAnswer;

	ScriptAnswer.header = HEADER_CG_SCRIPT_ANSWER;
	ScriptAnswer.answer = (BYTE)iAnswer;
	if (!Send(sizeof(TPacketCGScriptAnswer), &ScriptAnswer))
	{
		Tracen("Send Script Answer Packet Error");
		return false;
	}

	return SendSequence();
}

bool CPythonNetworkStream::SendScriptButtonPacket(unsigned int iIndex)
{
	TPacketCGScriptButton ScriptButton;

	ScriptButton.header = HEADER_CG_SCRIPT_BUTTON;
	ScriptButton.idx = iIndex;
	if (!Send(sizeof(TPacketCGScriptButton), &ScriptButton))
	{
		Tracen("Send Script Button Packet Error");
		return false;
	}

	return SendSequence();
}

bool CPythonNetworkStream::SendAnswerMakeGuildPacket(const char* c_szName)
{
	TPacketCGAnswerMakeGuild Packet;

	Packet.header = HEADER_CG_ANSWER_MAKE_GUILD;
	strncpy(Packet.guild_name, c_szName, GUILD_NAME_MAX_LEN);
	Packet.guild_name[GUILD_NAME_MAX_LEN] = '\0';

	if (!Send(sizeof(Packet), &Packet))
	{
		Tracen("SendAnswerMakeGuild Packet Error");
		return false;
	}

	//Tracef("SendAnswerMakeGuildPacket : %s", c_szName);
	return SendSequence();
}

bool CPythonNetworkStream::SendQuestInputStringPacket(const char* c_szString)
{
	TPacketCGQuestInputString Packet;
	Packet.bHeader = HEADER_CG_QUEST_INPUT_STRING;
	strncpy(Packet.szString, c_szString, QUEST_INPUT_STRING_MAX_NUM);

	if (!Send(sizeof(Packet), &Packet))
	{
		Tracen("SendQuestInputStringPacket Error");
		return false;
	}

	return SendSequence();
}

bool CPythonNetworkStream::SendQuestConfirmPacket(BYTE byAnswer, DWORD dwPID)
{
	TPacketCGQuestConfirm kPacket;
	kPacket.header = HEADER_CG_QUEST_CONFIRM;
	kPacket.answer = byAnswer;
	kPacket.requestPID = dwPID;

	if (!Send(sizeof(kPacket), &kPacket))
	{
		Tracen("SendQuestConfirmPacket Error");
		return false;
	}

	Tracenf("SendQuestConfirmPacket : %d, %d", byAnswer, dwPID);
	return SendSequence();
}

bool CPythonNetworkStream::SendRequestEventQuest(const char* c_szString)
{
	TPacketCGRequestEventQuest Packet;
	Packet.bHeader = HEADER_CG_REQUEST_EVENT_QUEST;
	strncpy(Packet.szName, c_szString, QUEST_NAME_MAX_NUM);

	if (!Send(sizeof(Packet), &Packet))
	{
		Tracen("SendRequestEventQuest Error");
		return false;
	}

	return SendSequence();
}

#ifdef ENABLE_EVENT_MANAGER
bool CPythonNetworkStream::SendRequestEventData(int iMonth)
{
	if (InGameEventManager::Instance().GetRequestEventData())
		return false;

	SPacketCGRequestEventData p;
	p.bHeader = HEADER_CG_REQUEST_EVENT_DATA;
	p.bMonth = BYTE(iMonth);

	if (!Send(sizeof(p), &p))
	{
		Tracen("Send SendRequestEventData Packet Error");
		return false;
	}

	Tracef("SendRequestEventData\n");
	return SendSequence();
}

bool CPythonNetworkStream::RecvEventInformation()
{
	TPacketGCEventInfo p;

	if (!Recv(sizeof(TPacketGCEventInfo), &p))
	{
		TraceError("CPythonNetworkStream::RecvEventInformation TPacketGCEventInfo Error");
		return false;
	}

	std::vector<InGameEventManager::TEventTable> eventVec;

	int iPacketSize = (p.iSize - sizeof(TPacketGCEventInfo));
	for (; iPacketSize > 0; iPacketSize -= sizeof(TPacketEventData))
	{
		TPacketEventData kElement;
		if (!Recv(sizeof(TPacketEventData), &kElement))
		{
			TraceError("CPythonNetworkStream::RecvEventInformation TPacketEventData Error");
			return false;
		}

		InGameEventManager::TEventTable table;
		table.dwID = kElement.dwID;
		table.bType = kElement.bType;
		table.startTime = kElement.startTime;
		table.endTime = kElement.endTime;
		table.iValue0 = kElement.iValue0;
		table.iValue1 = kElement.iValue1;
		table.bCompleted = kElement.bCompleted;

		eventVec.push_back(table);
	}

	InGameEventManager::Instance().SetRequestEventData(true);
	InGameEventManager::Instance().AddEventData(eventVec);

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_OpenInGameEvent", Py_BuildValue("()"));

	return true;
}

bool CPythonNetworkStream::RecvEventReload()
{
	TPacketGCEventReload p;

	if (!Recv(sizeof(TPacketGCEventReload), &p))
	{
		TraceError("CPythonNetworkStream::RecvEventReload TPacketGCEventReload Error");
		return false;
	}

	InGameEventManager::Instance().SetRequestEventData(false);
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_CloseInGameEvent", Py_BuildValue("()"));
	return true;
}
#endif

#if defined(ENABLE_TREASURE_HUNT)
bool CPythonNetworkStream::SendTreasureHuntRequestInfo()
{
	if (!__CanActMainInstance())
		return true;

	TPacketCGTreasureHunt packet;
	packet.bHeader = HEADER_CG_TREASURE_HUNT;
	packet.bSubHeader = TREASURE_HUNT_CG_REQUEST_INFO;

	if (!Send(sizeof(packet), &packet))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendTreasureHuntLeaveDungeon()
{
	if (!__CanActMainInstance())
		return true;

	TPacketCGTreasureHunt packet;
	packet.bHeader = HEADER_CG_TREASURE_HUNT;
	packet.bSubHeader = TREASURE_HUNT_CG_LEAVE_DUNGEON;

	if (!Send(sizeof(packet), &packet))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendTreasureHuntGoblinArrived()
{
	static DWORD s_dwLastSendMs = 0;
	const DWORD dwNow = ELTimer_GetMSec();
	if (dwNow - s_dwLastSendMs < 800)
		return true;

	s_dwLastSendMs = dwNow;

	TPacketCGTreasureHunt packet;
	packet.bHeader = HEADER_CG_TREASURE_HUNT;
	packet.bSubHeader = TREASURE_HUNT_CG_GOBLIN_ARRIVED;

	if (!Send(sizeof(packet), &packet))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendTreasureHuntRewardSetting()
{
	if (!__CanActMainInstance())
		return true;

	TPacketCGTreasureHunt packet;
	packet.bHeader = HEADER_CG_TREASURE_HUNT;
	packet.bSubHeader = TREASURE_HUNT_CG_REQUEST_REWARD_SETTING;

	if (!Send(sizeof(packet), &packet))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendTreasureHuntRewardReset()
{
	if (!__CanActMainInstance())
		return true;

	TPacketCGTreasureHunt packet;
	packet.bHeader = HEADER_CG_TREASURE_HUNT;
	packet.bSubHeader = TREASURE_HUNT_CG_REQUEST_REWARD_RESET;

	if (!Send(sizeof(packet), &packet))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendTreasureHuntClaim()
{
	if (!__CanActMainInstance())
		return true;

	TPacketCGTreasureHunt packet;
	packet.bHeader = HEADER_CG_TREASURE_HUNT;
	packet.bSubHeader = TREASURE_HUNT_CG_REQUEST_TREASURE_HUNT;

	if (!Send(sizeof(packet), &packet))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendTreasureHuntRequestAccumulatedInfo()
{
	if (!__CanActMainInstance())
		return true;

	TPacketCGTreasureHunt packet;
	packet.bHeader = HEADER_CG_TREASURE_HUNT;
	packet.bSubHeader = TREASURE_HUNT_CG_REQUEST_ACCUMULATED_REWARD_INFO;

	if (!Send(sizeof(packet), &packet))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendTreasureHuntGetAccumulatedReward()
{
	if (!__CanActMainInstance())
		return true;

	TPacketCGTreasureHunt packet;
	packet.bHeader = HEADER_CG_TREASURE_HUNT;
	packet.bSubHeader = TREASURE_HUNT_CG_REQUEST_GET_ACCUMULATED_REWARD;

	if (!Send(sizeof(packet), &packet))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendTreasureHuntRequestRanking()
{
	if (!__CanActMainInstance())
		return true;

	TPacketCGTreasureHunt packet;
	packet.bHeader = HEADER_CG_TREASURE_HUNT;
	packet.bSubHeader = TREASURE_HUNT_CG_REQUEST_RANKING;

	if (!Send(sizeof(packet), &packet))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::RecvTreasureHuntPacket()
{
	TDynamicSizePacketHeader dynHeader;
	if (!Peek(sizeof(dynHeader), &dynHeader))
		return false;

	const WORD wSize = dynHeader.size;
	char buffer[sizeof(TPacketGCTreasureHuntAccumulatedList)];

	if (wSize < sizeof(dynHeader) || wSize > sizeof(buffer))
	{
		TraceError("RecvTreasureHuntPacket invalid size %u", wSize);
		const int iDrain = (wSize > 0 && wSize <= sizeof(buffer)) ? wSize : (int)sizeof(buffer);
		Recv(iDrain, buffer);
		return true;
	}

	if (!Recv(wSize, buffer))
		return false;

	const BYTE bSubHeader = reinterpret_cast<const TPacketGCTreasureHuntUIInfo*>(buffer)->bSubHeader;

	if (bSubHeader == TREASURE_HUNT_GC_MESSAGE)
	{
		const TPacketGCTreasureHuntMessage* packet = reinterpret_cast<const TPacketGCTreasureHuntMessage*>(buffer);

		PyCallClassMemberFunc(
			m_apoPhaseWnd[PHASE_WINDOW_GAME],
			"TreasureHuntProcess",
			Py_BuildValue("(i(iii))",
				packet->bSubHeader,
				packet->bChatType,
				packet->bMessageType,
				packet->dwData));
	}
	else if (bSubHeader == TREASURE_HUNT_GC_UI_INFO)
	{
		const TPacketGCTreasureHuntUIInfo* packet = reinterpret_cast<const TPacketGCTreasureHuntUIInfo*>(buffer);

		PyObject* poSlotList = PyList_New(TREASURE_HUNT_REWARD_LIST_COUNT);
		for (int i = 0; i < TREASURE_HUNT_REWARD_LIST_COUNT; ++i)
		{
			const TTreasureHuntUISlotEntry& slot = packet->slots[i];
			PyList_SetItem(poSlotList, i, Py_BuildValue("(iiii)",
				slot.dwVnum, slot.wCount, slot.bClaimed, slot.bEnabled));
		}

		PyCallClassMemberFunc(
			m_apoPhaseWnd[PHASE_WINDOW_GAME],
			"TreasureHuntProcess",
			Py_BuildValue("(i(iiiiiiiiiiO))",
				packet->bSubHeader,
				packet->bIsEnable,
				packet->dwGold,
				packet->dwRound,
				packet->bVirtualKeyCount,
				packet->bClaimCount,
				packet->bRewardListType,
				packet->bIsRewardRevealed,
				packet->bCanGetReward,
				packet->bCanGetAccumulatedReward,
				packet->dwClaimedMask,
				poSlotList));
		Py_DECREF(poSlotList);
	}
	else if (bSubHeader == TREASURE_HUNT_GC_DUNGEON_STATE)
	{
		const TPacketGCTreasureHuntDungeonState* packet = reinterpret_cast<const TPacketGCTreasureHuntDungeonState*>(buffer);

		PyCallClassMemberFunc(
			m_apoPhaseWnd[PHASE_WINDOW_GAME],
			"TreasureHuntProcess",
			Py_BuildValue("(i(iiiiiiiiii))",
				packet->bSubHeader,
				packet->bIsEnable,
				packet->bInDungeon,
				packet->bDungeonPhase,
				packet->dwGold,
				packet->dwRound,
				packet->bCurrentPath,
				packet->iCheckpointCleared,
				packet->bGoblinBuffMask,
				packet->dwGoblinHP,
				packet->dwGoblinMaxHP));
	}
	else if (bSubHeader == TREASURE_HUNT_GC_GET_REWARD_SUCCESS)
	{
		const TPacketGCTreasureHuntGetRewardSuccess* packet = reinterpret_cast<const TPacketGCTreasureHuntGetRewardSuccess*>(buffer);

		PyCallClassMemberFunc(
			m_apoPhaseWnd[PHASE_WINDOW_GAME],
			"TreasureHuntProcess",
			Py_BuildValue("(i(iiii))",
				packet->bSubHeader,
				packet->bSlotIndex,
				packet->dwVnum,
				packet->wCount,
				packet->bVirtualKeyCount));
	}
	else if (bSubHeader == TREASURE_HUNT_GC_OPEN_ACCUMULATED_REWARD_LIST)
	{
		const TPacketGCTreasureHuntAccumulatedList* packet = reinterpret_cast<const TPacketGCTreasureHuntAccumulatedList*>(buffer);

		PyObject* poRoundList = PyList_New(TREASURE_HUNT_MAX_ROUND);
		for (int r = 0; r < TREASURE_HUNT_MAX_ROUND; ++r)
		{
			const TTreasureHuntRoundInfo& round = packet->rounds[r];

			int iRewardCount = round.bRewardCount;
			if (iRewardCount < 0)
				iRewardCount = 0;
			if (iRewardCount > TREASURE_HUNT_ROUND_REWARD_MAX)
				iRewardCount = TREASURE_HUNT_ROUND_REWARD_MAX;

			PyObject* poRewardList = PyList_New(iRewardCount);
			for (int k = 0; k < iRewardCount; ++k)
			{
				const TTreasureHuntRoundRewardEntry& e = round.rewards[k];
				PyList_SetItem(poRewardList, k, Py_BuildValue("(iiiii)",
					e.dwVnum, e.wCount, e.bGuaranteed, e.bGlobalLimited, e.iRemaining));
			}

			PyList_SetItem(poRoundList, r, Py_BuildValue("(iO)",
				round.bRandomPick, poRewardList));
			Py_DECREF(poRewardList);
		}

		PyCallClassMemberFunc(
			m_apoPhaseWnd[PHASE_WINDOW_GAME],
			"TreasureHuntProcess",
			Py_BuildValue("(i(iiO))",
				packet->bSubHeader,
				packet->bCurrentRound,
				packet->bCanClaim,
				poRoundList));
		Py_DECREF(poRoundList);
	}

	return true;
}
#endif

bool CPythonNetworkStream::RecvSkillCoolTimeEnd()
{
	TPacketGCSkillCoolTimeEnd kPacketSkillCoolTimeEnd;
	if (!Recv(sizeof(kPacketSkillCoolTimeEnd), &kPacketSkillCoolTimeEnd))
	{
		Tracen("CPythonNetworkStream::RecvSkillCoolTimeEnd - RecvError");
		return false;
	}

	CPythonPlayer::Instance().EndSkillCoolTime(kPacketSkillCoolTimeEnd.bSkill);

	return true;
}

bool CPythonNetworkStream::RecvSkillLevel()
{
	assert(!"CPythonNetworkStream::RecvSkillLevel - 사용하지 않는 함수");
	TPacketGCSkillLevel packet;
	if (!Recv(sizeof(TPacketGCSkillLevel), &packet))
	{
		Tracen("CPythonNetworkStream::RecvSkillLevel - RecvError");
		return false;
	}

	DWORD dwSlotIndex;

	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();
	for (int i = 0; i < SKILL_MAX_NUM; ++i)
	{
		if (rkPlayer.GetSkillSlotIndex(i, &dwSlotIndex))
			rkPlayer.SetSkillLevel(dwSlotIndex, packet.abSkillLevels[i]);
	}

	__RefreshSkillWindow();
	__RefreshStatus();
	Tracef(" >> RecvSkillLevel\n");
	return true;
}

bool CPythonNetworkStream::RecvSkillLevelNew()
{
	TPacketGCSkillLevelNew packet;

	if (!Recv(sizeof(TPacketGCSkillLevelNew), &packet))
	{
		Tracen("CPythonNetworkStream::RecvSkillLevelNew - RecvError");
		return false;
	}

	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();

	rkPlayer.SetSkill(7, 0);
	rkPlayer.SetSkill(8, 0);

	for (int i = 0; i < SKILL_MAX_NUM; ++i)
	{
		TPlayerSkill& rPlayerSkill = packet.skills[i];

		if (i >= 112 && i <= 115 && rPlayerSkill.bLevel)
			rkPlayer.SetSkill(7, i);

		if (i >= 116 && i <= 119 && rPlayerSkill.bLevel)
			rkPlayer.SetSkill(8, i);

#if defined(ENABLE_678TH_SKILL)
		if (i >= 221 && i <= 229 && rPlayerSkill.bLevel)
			rkPlayer.SetSkill(7, i);

		if (i >= 236 && i <= 244 && rPlayerSkill.bLevel)
			rkPlayer.SetSkill(8, i);
#endif

		rkPlayer.SetSkillLevel_(i, rPlayerSkill.bMasterType, rPlayerSkill.bLevel);
	}

	__RefreshSkillWindow();
	__RefreshStatus();
	//Tracef(" >> RecvSkillLevelNew\n");
	return true;
}

bool CPythonNetworkStream::RecvDamageInfoPacket()
{
	TPacketGCDamageInfo DamageInfoPacket;

	if (!Recv(sizeof(TPacketGCDamageInfo), &DamageInfoPacket))
	{
		Tracen("Recv Target Packet Error");
		return false;
	}

	CInstanceBase* pInstTarget = CPythonCharacterManager::Instance().GetInstancePtr(DamageInfoPacket.dwVID);
	bool bSelf = (pInstTarget == CPythonCharacterManager::Instance().GetMainInstancePtr());
	bool bTarget = (pInstTarget == m_pInstTarget);
	if (pInstTarget)
	{
		if (DamageInfoPacket.damage >= 0)
			pInstTarget->AddDamageEffect(DamageInfoPacket.damage, DamageInfoPacket.flag, bSelf, bTarget);
		else
			TraceError("Damage is equal or below 0.");
	}

	return true;
}

bool CPythonNetworkStream::RecvTargetPacket()
{
	TPacketGCTarget TargetPacket;

	if (!Recv(sizeof(TPacketGCTarget), &TargetPacket))
	{
		Tracen("Recv Target Packet Error");
		return false;
	}

#if defined(ENABLE_SHIP_DEFENSE)
	if (TargetPacket.bAlliance)
	{
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "SetHPAllianceTargetBoard", Py_BuildValue("(iLL)", TargetPacket.dwVID, TargetPacket.iAllianceMinHP, TargetPacket.iAllianceMaxHP));
		return true;
	}
#endif

	CInstanceBase* pInstPlayer = CPythonCharacterManager::Instance().GetMainInstancePtr();
	CInstanceBase* pInstTarget = CPythonCharacterManager::Instance().GetInstancePtr(TargetPacket.dwVID);
	if (pInstPlayer && pInstTarget)
	{
		if (!pInstTarget->IsDead())
		{
#if defined(ENABLE_VIEW_TARGET_DECIMAL_HP)
			if (pInstTarget->IsBuilding())
#else
			if (pInstTarget->IsPC() || pInstTarget->IsBuilding())
#endif
			{
				PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "CloseTargetBoardIfDifferent", Py_BuildValue("(i)", TargetPacket.dwVID));
			}
			else if (pInstPlayer->CanViewTargetHP(*pInstTarget))
			{
#if defined(ENABLE_VIEW_TARGET_DECIMAL_HP)
				PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "SetHPTargetBoard", Py_BuildValue("(iiLL)", TargetPacket.dwVID, TargetPacket.bHPPercent, TargetPacket.iMinHP, TargetPacket.iMaxHP));
#else
				PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "SetHPTargetBoard", Py_BuildValue("(ii)", TargetPacket.dwVID, TargetPacket.bHPPercent));
#endif

#if defined(ENABLE_ELEMENT_ADD)
				PyObject* poDict = PyDict_New();
				for (uint8_t uiElementIndex = 0; uiElementIndex < CPythonNonPlayer::MOB_ELEMENT_MAX_NUM; ++uiElementIndex)
					PyDict_SetItem(poDict, Py_BuildValue("i", uiElementIndex), Py_BuildValue("i", TargetPacket.bElement[uiElementIndex]));
				PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "ShowTargetElementEnchant", Py_BuildValue("(O)", poDict));
#endif
			}
			else
			{
				PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "CloseTargetBoard", Py_BuildValue("()"));
			}

			m_pInstTarget = pInstTarget;
		}
	}
	else
	{
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "CloseTargetBoard", Py_BuildValue("()"));
	}

	return true;
}

#if defined(ENABLE_SEND_TARGET_INFO)
bool CPythonNetworkStream::RecvTargetInfoPacket()
{
	TPacketGCTargetInfo TargetInfoPacket;
	if (!Recv(sizeof(TPacketGCTargetInfo), &TargetInfoPacket))
	{
		Tracen("Recv TargetInfo Packet Error");
		return false;
	}

	CPythonNonPlayer::Instance().ClearItemDrop();

	CInstanceBase* pInstance = CPythonCharacterManager::Instance().GetInstancePtr(TargetInfoPacket.dwVID);
	if (pInstance && (pInstance->IsEnemy() || pInstance->IsStone()) && !pInstance->IsDead())
	{
		UINT uiPacketSize = (TargetInfoPacket.wSize - sizeof(TPacketGCTargetInfo));
		for (; uiPacketSize > 0; uiPacketSize -= sizeof(TPacketGCTargetDropInfo))
		{
			TPacketGCTargetDropInfo TargetDropInfoPacket;
			if (!Recv(sizeof(TargetDropInfoPacket), &TargetDropInfoPacket))
				return false;

			CPythonNonPlayer::Instance().AddItemDrop(
				TargetInfoPacket.dwRaceVnum,
				TargetDropInfoPacket.dwVnum,
				TargetDropInfoPacket.bCount
			);
		}

		CPythonNonPlayer::Instance().SetDropMetinStone(TargetInfoPacket.bDropMetinStone);
	}
	else
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "CloseTargetBoard", Py_BuildValue("()"));

	return true;
}
#endif

bool CPythonNetworkStream::RecvMountPacket()
{
	TPacketGCMount MountPacket;

	if (!Recv(sizeof(TPacketGCMount), &MountPacket))
	{
		Tracen("Recv Mount Packet Error");
		return false;
	}

	CInstanceBase* pInstance = CPythonCharacterManager::Instance().GetInstancePtr(MountPacket.vid);

	if (pInstance)
	{
		// Mount
		if (0 != MountPacket.mount_vid)
		{
			//pInstance->Ride(MountPacket.pos, MountPacket.mount_vid);
		}
		// Unmount
		else
		{
			//pInstance->Unride(MountPacket.pos, MountPacket.x, MountPacket.y);
		}
	}

	if (CPythonPlayer::Instance().IsMainCharacterIndex(MountPacket.vid))
	{
		//CPythonPlayer::Instance().SetRidingVehicleIndex(MountPacket.mount_vid);
	}

	return true;
}

bool CPythonNetworkStream::RecvChangeSpeedPacket()
{
	TPacketGCChangeSpeed SpeedPacket;

	if (!Recv(sizeof(TPacketGCChangeSpeed), &SpeedPacket))
	{
		Tracen("Recv Speed Packet Error");
		return false;
	}

	CInstanceBase* pInstance = CPythonCharacterManager::Instance().GetInstancePtr(SpeedPacket.vid);

	if (!pInstance)
		return true;

	//pInstance->SetWalkSpeed(SpeedPacket.walking_speed);
	//pInstance->SetRunSpeed(SpeedPacket.running_speed);
	return true;
}

///////////////////////////////////////////////////////////////////////////////////////////////////
// Recv
bool CPythonNetworkStream::SendAttackPacket(UINT uMotAttack, DWORD dwVIDVictim)
{
	if (!__CanActMainInstance())
		return true;

#ifdef ATTACK_TIME_LOG
	static DWORD prevTime = timeGetTime();
	DWORD curTime = timeGetTime();
	TraceError("TIME: %.4f(%.4f) ATTACK_PACKET: %d TARGET: %d", curTime / 1000.0f, (curTime - prevTime) / 1000.0f, uMotAttack, dwVIDVictim);
	prevTime = curTime;
#endif

	TPacketCGAttack kPacketAtk;
	kPacketAtk.header = HEADER_CG_ATTACK;
	kPacketAtk.bType = uMotAttack;
	kPacketAtk.dwVictimVID = dwVIDVictim;

	if (!SendSpecial(sizeof(kPacketAtk), &kPacketAtk))
	{
		Tracen("Send Battle Attack Packet Error");
		return false;
	}

	return SendSequence();
}

bool CPythonNetworkStream::SendSpecial(int nLen, void* pvBuf)
{
	BYTE bHeader = *(BYTE*)pvBuf;

	switch (bHeader)
	{
	case HEADER_CG_ATTACK:
	{
		TPacketCGAttack* pkPacketAtk = (TPacketCGAttack*)pvBuf;
		pkPacketAtk->bCRCMagicCubeProcPiece = GetProcessCRCMagicCubePiece();
		pkPacketAtk->bCRCMagicCubeFilePiece = GetProcessCRCMagicCubePiece();
		return Send(nLen, pvBuf);
	}
	break;
	}

	return Send(nLen, pvBuf);
}

bool CPythonNetworkStream::RecvAddFlyTargetingPacket()
{
	TPacketGCFlyTargeting kPacket;
	if (!Recv(sizeof(kPacket), &kPacket))
		return false;

	__GlobalPositionToLocalPosition(kPacket.lX, kPacket.lY);

	Tracef("VID [%d]가 타겟을 추가 설정\n", kPacket.dwShooterVID);

	CPythonCharacterManager& rpcm = CPythonCharacterManager::Instance();

	CInstanceBase* pShooter = rpcm.GetInstancePtr(kPacket.dwShooterVID);

	if (!pShooter)
	{
#ifndef _DEBUG
		TraceError("CPythonNetworkStream::RecvFlyTargetingPacket() - dwShooterVID[%d] NOT EXIST", kPacket.dwShooterVID);
#endif
		return true;
	}

	CInstanceBase* pTarget = rpcm.GetInstancePtr(kPacket.dwTargetVID);

	if (kPacket.dwTargetVID && pTarget)
	{
		pShooter->GetGraphicThingInstancePtr()->AddFlyTarget(pTarget->GetGraphicThingInstancePtr());
	}
	else
	{
		float h = CPythonBackground::Instance().GetHeight(kPacket.lX, kPacket.lY) + 60.0f; // TEMPORARY HEIGHT
		pShooter->GetGraphicThingInstancePtr()->AddFlyTarget(D3DXVECTOR3(kPacket.lX, kPacket.lY, h));
		//pShooter->GetGraphicThingInstancePtr()->SetFlyTarget(kPacket.kPPosTarget.x,kPacket.kPPosTarget.y,);
	}

	return true;
}

bool CPythonNetworkStream::RecvFlyTargetingPacket()
{
	TPacketGCFlyTargeting kPacket;
	if (!Recv(sizeof(kPacket), &kPacket))
		return false;

	__GlobalPositionToLocalPosition(kPacket.lX, kPacket.lY);

	//Tracef("CPythonNetworkStream::RecvFlyTargetingPacket - VID [%d]\n",kPacket.dwShooterVID);

	CPythonCharacterManager& rpcm = CPythonCharacterManager::Instance();

	CInstanceBase* pShooter = rpcm.GetInstancePtr(kPacket.dwShooterVID);

	if (!pShooter)
	{
#ifdef _DEBUG
		TraceError("CPythonNetworkStream::RecvFlyTargetingPacket() - dwShooterVID[%d] NOT EXIST", kPacket.dwShooterVID);
#endif
		return true;
	}

	CInstanceBase* pTarget = rpcm.GetInstancePtr(kPacket.dwTargetVID);

	if (kPacket.dwTargetVID && pTarget)
	{
		pShooter->GetGraphicThingInstancePtr()->SetFlyTarget(pTarget->GetGraphicThingInstancePtr());
	}
	else
	{
		float h = CPythonBackground::Instance().GetHeight(kPacket.lX, kPacket.lY) + 60.0f; // TEMPORARY HEIGHT
		pShooter->GetGraphicThingInstancePtr()->SetFlyTarget(D3DXVECTOR3(kPacket.lX, kPacket.lY, h));
		//pShooter->GetGraphicThingInstancePtr()->SetFlyTarget(kPacket.kPPosTarget.x,kPacket.kPPosTarget.y,);
	}

	return true;
}

bool CPythonNetworkStream::SendShootPacket(UINT uSkill)
{
	TPacketCGShoot kPacketShoot;
	kPacketShoot.bHeader = HEADER_CG_SHOOT;
	kPacketShoot.bType = uSkill;

	if (!Send(sizeof(kPacketShoot), &kPacketShoot))
	{
		Tracen("SendShootPacket Error");
		return false;
	}

	return SendSequence();
}

bool CPythonNetworkStream::SendAddFlyTargetingPacket(DWORD dwTargetVID, const TPixelPosition& kPPosTarget)
{
	TPacketCGFlyTargeting packet;

	//CPythonCharacterManager & rpcm = CPythonCharacterManager::Instance();

	packet.bHeader = HEADER_CG_ADD_FLY_TARGETING;
	packet.dwTargetVID = dwTargetVID;
	packet.lX = kPPosTarget.x;
	packet.lY = kPPosTarget.y;

	__LocalPositionToGlobalPosition(packet.lX, packet.lY);

	if (!Send(sizeof(packet), &packet))
	{
		Tracen("Send FlyTargeting Packet Error");
		return false;
	}

	return SendSequence();
}

bool CPythonNetworkStream::SendFlyTargetingPacket(DWORD dwTargetVID, const TPixelPosition& kPPosTarget)
{
	TPacketCGFlyTargeting packet;

	//CPythonCharacterManager & rpcm = CPythonCharacterManager::Instance();

	packet.bHeader = HEADER_CG_FLY_TARGETING;
	packet.dwTargetVID = dwTargetVID;
	packet.lX = kPPosTarget.x;
	packet.lY = kPPosTarget.y;

	__LocalPositionToGlobalPosition(packet.lX, packet.lY);

	if (!Send(sizeof(packet), &packet))
	{
		Tracen("Send FlyTargeting Packet Error");
		return false;
	}

	return SendSequence();
}

bool CPythonNetworkStream::RecvCreateFlyPacket()
{
	TPacketGCCreateFly kPacket;
	if (!Recv(sizeof(TPacketGCCreateFly), &kPacket))
		return false;

	CFlyingManager& rkFlyMgr = CFlyingManager::Instance();
	CPythonCharacterManager& rkChrMgr = CPythonCharacterManager::Instance();

	CInstanceBase* pkStartInst = rkChrMgr.GetInstancePtr(kPacket.dwStartVID);
	CInstanceBase* pkEndInst = rkChrMgr.GetInstancePtr(kPacket.dwEndVID);
	if (!pkStartInst || !pkEndInst)
		return true;

	rkFlyMgr.CreateIndexedFly(kPacket.bType, pkStartInst->GetGraphicThingInstancePtr(), pkEndInst->GetGraphicThingInstancePtr());

	return true;
}

bool CPythonNetworkStream::SendTargetPacket(DWORD dwVID)
{
	TPacketCGTarget packet;
	packet.header = HEADER_CG_TARGET;
	packet.dwVID = dwVID;

	if (!Send(sizeof(packet), &packet))
	{
		Tracen("Send Target Packet Error");
		return false;
	}

	return SendSequence();
}

bool CPythonNetworkStream::SendSyncPositionElementPacket(DWORD dwVictimVID, DWORD dwVictimX, DWORD dwVictimY)
{
	TPacketCGSyncPositionElement kSyncPos;
	kSyncPos.dwVID = dwVictimVID;
	kSyncPos.lX = dwVictimX;
	kSyncPos.lY = dwVictimY;

	__LocalPositionToGlobalPosition(kSyncPos.lX, kSyncPos.lY);

	if (!Send(sizeof(kSyncPos), &kSyncPos))
	{
		Tracen("CPythonNetworkStream::SendSyncPositionElementPacket - ERROR");
		return false;
	}

	return true;
}

bool CPythonNetworkStream::RecvMessenger()
{
	TPacketGCMessenger p;
	if (!Recv(sizeof(p), &p))
		return false;

	int iSize = p.size - sizeof(p);
	char char_name[CHARACTER_NAME_MAX_LEN + 1];

	switch (p.subheader)
	{
	case MESSENGER_SUBHEADER_GC_LIST:
	{
		TPacketGCMessengerListOnline on;
		while (iSize)
		{
			if (!Recv(sizeof(TPacketGCMessengerListOffline), &on))
				return false;

			if (!Recv(on.length, char_name))
				return false;

			char_name[on.length] = 0;

			if (on.connected & MESSENGER_CONNECTED_STATE_ONLINE)
				CPythonMessenger::Instance().OnFriendLogin(char_name);
			else
				CPythonMessenger::Instance().OnFriendLogout(char_name);

			iSize -= sizeof(TPacketGCMessengerListOffline);
			iSize -= on.length;
		}
		break;
	}

	case MESSENGER_SUBHEADER_GC_LOGIN:
	{
		TPacketGCMessengerLogin p;
		if (!Recv(sizeof(p), &p))
			return false;
		if (!Recv(p.length, char_name))
			return false;
		char_name[p.length] = 0;
		CPythonMessenger::Instance().OnFriendLogin(char_name);
		__RefreshTargetBoardByName(char_name);
		break;
	}

	case MESSENGER_SUBHEADER_GC_LOGOUT:
	{
		TPacketGCMessengerLogout logout;
		if (!Recv(sizeof(logout), &logout))
			return false;
		if (!Recv(logout.length, char_name))
			return false;
		char_name[logout.length] = 0;
		CPythonMessenger::Instance().OnFriendLogout(char_name);
		break;
	}

#if defined(ENABLE_MESSENGER_GM)
	case MESSENGER_SUBHEADER_GC_GM_LIST:
	{
		TPacketGCMessengerGMListOnline gm_on;
		while (iSize)
		{
			if (!Recv(sizeof(TPacketGCMessengerGMListOffline), &gm_on))
				return false;

			if (!Recv(gm_on.length, char_name))
				return false;

			char_name[gm_on.length] = 0;

			if (gm_on.connected & MESSENGER_CONNECTED_STATE_ONLINE)
				CPythonMessenger::Instance().OnGMLogin(char_name);
			else
				CPythonMessenger::Instance().OnGMLogout(char_name);

			iSize -= sizeof(TPacketGCMessengerGMListOffline);
			iSize -= gm_on.length;
		}
		break;
	}

	case MESSENGER_SUBHEADER_GC_GM_LOGIN:
	{
		TPacketGCMessengerLogin gm_p;
		if (!Recv(sizeof(gm_p), &gm_p))
			return false;
		if (!Recv(gm_p.length, char_name))
			return false;
		char_name[gm_p.length] = 0;
		CPythonMessenger::Instance().OnGMLogin(char_name);
		__RefreshTargetBoardByName(char_name);
		break;
	}

	case MESSENGER_SUBHEADER_GC_GM_LOGOUT:
	{
		TPacketGCMessengerLogout gm_logout;
		if (!Recv(sizeof(gm_logout), &gm_logout))
			return false;
		if (!Recv(gm_logout.length, char_name))
			return false;
		char_name[gm_logout.length] = 0;
		CPythonMessenger::Instance().OnGMLogout(char_name);
		break;
	}
#endif

#if defined(ENABLE_MESSENGER_BLOCK)
	case MESSENGER_SUBHEADER_GC_BLOCK_LIST:
	{
		TPacketGCMessengerBlockListOnline block_on;
		while (iSize)
		{
			if (!Recv(sizeof(TPacketGCMessengerBlockListOffline), &block_on))
				return false;

			if (!Recv(block_on.length, char_name))
				return false;

			char_name[block_on.length] = 0;

			if (block_on.connected & MESSENGER_CONNECTED_STATE_ONLINE)
				CPythonMessenger::Instance().OnBlockLogin(char_name);
			else
				CPythonMessenger::Instance().OnBlockLogout(char_name);

			iSize -= sizeof(TPacketGCMessengerBlockListOffline);
			iSize -= block_on.length;
		}
		break;
	}

	case MESSENGER_SUBHEADER_GC_BLOCK_LOGIN:
	{
		TPacketGCMessengerLogin block_p;
		if (!Recv(sizeof(block_p), &block_p))
			return false;
		if (!Recv(block_p.length, char_name))
			return false;
		char_name[block_p.length] = 0;
		CPythonMessenger::Instance().OnBlockLogin(char_name);
		__RefreshTargetBoardByName(char_name);
		break;
	}

	case MESSENGER_SUBHEADER_GC_BLOCK_LOGOUT:
	{
		TPacketGCMessengerLogout block_logout;
		if (!Recv(sizeof(block_logout), &block_logout))
			return false;
		if (!Recv(block_logout.length, char_name))
			return false;
		char_name[block_logout.length] = 0;
		CPythonMessenger::Instance().OnBlockLogout(char_name);
		break;
	}
#endif

#if defined(ENABLE_MESSENGER_RENEWAL)
	case MESSENGER_SUBHEADER_GC_CONNECTION_STATE:
	{
		TPacketGCMessengerRenewalInfo info;
		if (!Recv(sizeof(info), &info))
			return false;

		if (info.bConnected)
			CPythonCommunity::Instance().OnFriendOnline(info.szName);
		else
			CPythonCommunity::Instance().OnFriendOffline(info.szName);

		CPythonCommunity::Instance().OnFriendRenewalDetails(
			info.szName, info.bLevel, info.bIsConqueror, info.bChannel, info.lMapIndex);
		CPythonCommunity::Instance().OnFriendConnectionState(info.szName, info.bConnectionState);
		CPythonCommunity::Instance().OnFriendStatusMessage(info.szName, info.szStatusMessage);
		break;
	}

	case MESSENGER_SUBHEADER_GC_MY_STATUS_MESSAGE:
	{
		TPacketGCMessengerMyStatusMessage MyStatusPacket;
		if (!Recv(sizeof(MyStatusPacket), &MyStatusPacket))
			return false;

		CPythonCommunity::Instance().NotifyMyStatusMessage(MyStatusPacket.szStatusMessage);
		break;
	}

	case MESSENGER_SUBHEADER_GC_STATUS_MESSAGE:
	{
		TPacketGCMessengerStatusMessage StatusPacket;
		if (!Recv(sizeof(StatusPacket), &StatusPacket))
			return false;

		CPythonCommunity::Instance().OnFriendStatusMessage(StatusPacket.szName, StatusPacket.szStatusMessage);
		break;
	}

	case MESSENGER_SUBHEADER_GC_RENEWAL_DETAILS:
	{
		TPacketGCMessengerRenewalInfo info;
		if (!Recv(sizeof(info), &info))
			return false;

		if (info.bConnected)
			CPythonCommunity::Instance().OnFriendOnline(info.szName);
		else
			CPythonCommunity::Instance().OnFriendOffline(info.szName);

		CPythonCommunity::Instance().OnFriendRenewalDetails(
			info.szName, info.bLevel, info.bIsConqueror, info.bChannel, info.lMapIndex);
		CPythonCommunity::Instance().OnFriendConnectionState(info.szName, info.bConnectionState);
		CPythonCommunity::Instance().OnFriendStatusMessage(info.szName, info.szStatusMessage);
		break;
	}
#endif
	}
	return true;
}

//////////////////////////////////////////////////////////////////////////
// Party

bool CPythonNetworkStream::SendPartyInvitePacket(DWORD dwVID)
{
	TPacketCGPartyInvite kPartyInvitePacket;
	kPartyInvitePacket.header = HEADER_CG_PARTY_INVITE;
	kPartyInvitePacket.vid = dwVID;

	if (!Send(sizeof(kPartyInvitePacket), &kPartyInvitePacket))
	{
		Tracenf("CPythonNetworkStream::SendPartyInvitePacket [%ud] - PACKET SEND ERROR", dwVID);
		return false;
	}

	Tracef(" << SendPartyInvitePacket : %d\n", dwVID);
	return SendSequence();
}

bool CPythonNetworkStream::SendPartyInviteAnswerPacket(DWORD dwLeaderVID, BYTE byAnswer)
{
	TPacketCGPartyInviteAnswer kPartyInviteAnswerPacket;
	kPartyInviteAnswerPacket.header = HEADER_CG_PARTY_INVITE_ANSWER;
	kPartyInviteAnswerPacket.leader_pid = dwLeaderVID;
	kPartyInviteAnswerPacket.accept = byAnswer;

	if (!Send(sizeof(kPartyInviteAnswerPacket), &kPartyInviteAnswerPacket))
	{
		Tracenf("CPythonNetworkStream::SendPartyInviteAnswerPacket [%ud %ud] - PACKET SEND ERROR", dwLeaderVID, byAnswer);
		return false;
	}

	Tracef(" << SendPartyInviteAnswerPacket : %d, %d\n", dwLeaderVID, byAnswer);
	return SendSequence();
}

bool CPythonNetworkStream::SendPartyRemovePacket(DWORD dwPID)
{
	TPacketCGPartyRemove kPartyInviteRemove;
	kPartyInviteRemove.header = HEADER_CG_PARTY_REMOVE;
	kPartyInviteRemove.pid = dwPID;

	if (!Send(sizeof(kPartyInviteRemove), &kPartyInviteRemove))
	{
		Tracenf("CPythonNetworkStream::SendPartyRemovePacket [%ud] - PACKET SEND ERROR", dwPID);
		return false;
	}

	Tracef(" << SendPartyRemovePacket : %d\n", dwPID);
	return SendSequence();
}

bool CPythonNetworkStream::SendPartySetStatePacket(DWORD dwVID, BYTE byState, BYTE byFlag)
{
	TPacketCGPartySetState kPartySetState;
	kPartySetState.byHeader = HEADER_CG_PARTY_SET_STATE;
	kPartySetState.dwVID = dwVID;
	kPartySetState.byState = byState;
	kPartySetState.byFlag = byFlag;

	if (!Send(sizeof(kPartySetState), &kPartySetState))
	{
		Tracenf("CPythonNetworkStream::SendPartySetStatePacket(%ud, %ud) - PACKET SEND ERROR", dwVID, byState);
		return false;
	}

	Tracef(" << SendPartySetStatePacket : %d, %d, %d\n", dwVID, byState, byFlag);
	return SendSequence();
}

bool CPythonNetworkStream::SendPartyUseSkillPacket(BYTE bySkillIndex, DWORD dwVID)
{
	TPacketCGPartyUseSkill kPartyUseSkill;
	kPartyUseSkill.byHeader = HEADER_CG_PARTY_USE_SKILL;
	kPartyUseSkill.bySkillIndex = bySkillIndex;
	kPartyUseSkill.dwTargetVID = dwVID;

	if (!Send(sizeof(kPartyUseSkill), &kPartyUseSkill))
	{
		Tracenf("CPythonNetworkStream::SendPartyUseSkillPacket(%ud, %ud) - PACKET SEND ERROR", bySkillIndex, dwVID);
		return false;
	}

	Tracef(" << SendPartyUseSkillPacket : %d, %d\n", bySkillIndex, dwVID);
	return SendSequence();
}

bool CPythonNetworkStream::SendPartyParameterPacket(BYTE byDistributeMode)
{
	TPacketCGPartyParameter kPartyParameter;
	kPartyParameter.bHeader = HEADER_CG_PARTY_PARAMETER;
	kPartyParameter.bDistributeMode = byDistributeMode;

	if (!Send(sizeof(kPartyParameter), &kPartyParameter))
	{
		Tracenf("CPythonNetworkStream::SendPartyParameterPacket(%d) - PACKET SEND ERROR", byDistributeMode);
		return false;
	}

	Tracef(" << SendPartyParameterPacket : %d\n", byDistributeMode);
	return SendSequence();
}

bool CPythonNetworkStream::RecvPartyInvite()
{
	TPacketGCPartyInvite kPartyInvitePacket;
	if (!Recv(sizeof(kPartyInvitePacket), &kPartyInvitePacket))
		return false;

	CInstanceBase* pInstance = CPythonCharacterManager::Instance().GetInstancePtr(kPartyInvitePacket.leader_pid);
	if (!pInstance)
	{
		TraceError(" CPythonNetworkStream::RecvPartyInvite - Failed to find leader instance [%d]\n", kPartyInvitePacket.leader_pid);
		return true;
	}

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RecvPartyInviteQuestion", Py_BuildValue("(is)", kPartyInvitePacket.leader_pid, pInstance->GetNameString()));
	Tracef(" >> RecvPartyInvite : %d, %s\n", kPartyInvitePacket.leader_pid, pInstance->GetNameString());

	return true;
}

bool CPythonNetworkStream::RecvPartyAdd()
{
	TPacketGCPartyAdd kPartyAddPacket;
	if (!Recv(sizeof(kPartyAddPacket), &kPartyAddPacket))
		return false;

	CPythonPlayer::Instance().AppendPartyMember(kPartyAddPacket.pid, kPartyAddPacket.name);

#if defined(WJ_SHOW_PARTY_ON_MINIMAP)
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "AddPartyMember", Py_BuildValue("(isii)", kPartyAddPacket.pid, kPartyAddPacket.name, kPartyAddPacket.mapIdx, kPartyAddPacket.channel));
	Tracef(" >> RecvPartyAdd : %d, %s, %d, %d\n", kPartyAddPacket.pid, kPartyAddPacket.name, kPartyAddPacket.mapIdx, kPartyAddPacket.channel);
#else
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "AddPartyMember", Py_BuildValue("(is)", kPartyAddPacket.pid, kPartyAddPacket.name));
	Tracef(" >> RecvPartyAdd : %d, %s\n", kPartyAddPacket.pid, kPartyAddPacket.name);
#endif

	return true;
}

bool CPythonNetworkStream::RecvPartyUpdate()
{
	TPacketGCPartyUpdate kPartyUpdatePacket;
	if (!Recv(sizeof(kPartyUpdatePacket), &kPartyUpdatePacket))
		return false;

	CPythonPlayer::TPartyMemberInfo* pPartyMemberInfo;
	if (!CPythonPlayer::Instance().GetPartyMemberPtr(kPartyUpdatePacket.pid, &pPartyMemberInfo))
		return true;

	BYTE byOldState = pPartyMemberInfo->byState;

	CPythonPlayer::Instance().UpdatePartyMemberInfo(kPartyUpdatePacket.pid, kPartyUpdatePacket.state, kPartyUpdatePacket.percent_hp);
	for (int i = 0; i < PARTY_AFFECT_SLOT_MAX_NUM; ++i)
	{
		CPythonPlayer::Instance().UpdatePartyMemberAffect(kPartyUpdatePacket.pid, i, kPartyUpdatePacket.affects[i]);
	}

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "UpdatePartyMemberInfo", Py_BuildValue("(i)", kPartyUpdatePacket.pid));

	// 만약 리더가 바뀌었다면, TargetBoard 의 버튼을 업데이트 한다.
	DWORD dwVID;
	if (CPythonPlayer::Instance().PartyMemberPIDToVID(kPartyUpdatePacket.pid, &dwVID))
		if (byOldState != kPartyUpdatePacket.state)
		{
			__RefreshTargetBoardByVID(dwVID);
		}

	// 	Tracef(" >> RecvPartyUpdate : %d, %d, %d\n", kPartyUpdatePacket.pid, kPartyUpdatePacket.state, kPartyUpdatePacket.percent_hp);

	return true;
}

bool CPythonNetworkStream::RecvPartyRemove()
{
	TPacketGCPartyRemove kPartyRemovePacket;
	if (!Recv(sizeof(kPartyRemovePacket), &kPartyRemovePacket))
		return false;

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RemovePartyMember", Py_BuildValue("(i)", kPartyRemovePacket.pid));
	Tracef(" >> RecvPartyRemove : %d\n", kPartyRemovePacket.pid);

	return true;
}

bool CPythonNetworkStream::RecvPartyLink()
{
	TPacketGCPartyLink kPartyLinkPacket;
	if (!Recv(sizeof(kPartyLinkPacket), &kPartyLinkPacket))
		return false;

	CPythonPlayer::Instance().LinkPartyMember(kPartyLinkPacket.pid, kPartyLinkPacket.vid);

#if defined(WJ_SHOW_PARTY_ON_MINIMAP)
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "LinkPartyMember", Py_BuildValue("(iiii)", kPartyLinkPacket.pid, kPartyLinkPacket.vid, kPartyLinkPacket.mapIdx, kPartyLinkPacket.channel));
	Tracef(" >> RecvPartyLink : %d, %d, %d, %d\n", kPartyLinkPacket.pid, kPartyLinkPacket.vid, kPartyLinkPacket.mapIdx, kPartyLinkPacket.channel);
#else
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "LinkPartyMember", Py_BuildValue("(ii)", kPartyLinkPacket.pid, kPartyLinkPacket.vid));
	Tracef(" >> RecvPartyLink : %d, %d\n", kPartyLinkPacket.pid, kPartyLinkPacket.vid);
#endif

	return true;
}

bool CPythonNetworkStream::RecvPartyUnlink()
{
	TPacketGCPartyUnlink kPartyUnlinkPacket;
	if (!Recv(sizeof(kPartyUnlinkPacket), &kPartyUnlinkPacket))
		return false;

	CPythonPlayer::Instance().UnlinkPartyMember(kPartyUnlinkPacket.pid);

	if (CPythonPlayer::Instance().IsMainCharacterIndex(kPartyUnlinkPacket.vid))
	{
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "UnlinkAllPartyMember", Py_BuildValue("()"));
	}
	else
	{
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "UnlinkPartyMember", Py_BuildValue("(i)", kPartyUnlinkPacket.pid));
	}

	Tracef(" >> RecvPartyUnlink : %d, %d\n", kPartyUnlinkPacket.pid, kPartyUnlinkPacket.vid);

	return true;
}

bool CPythonNetworkStream::RecvPartyParameter()
{
	TPacketGCPartyParameter kPartyParameterPacket;
	if (!Recv(sizeof(kPartyParameterPacket), &kPartyParameterPacket))
		return false;

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "ChangePartyParameter", Py_BuildValue("(i)", kPartyParameterPacket.bDistributeMode));
	Tracef(" >> RecvPartyParameter : %d\n", kPartyParameterPacket.bDistributeMode);

	return true;
}

#if defined(WJ_SHOW_PARTY_ON_MINIMAP)
bool CPythonNetworkStream::RecvPartyPositionInfo()
{
	TPacketGCPartyPosition Packet;
	if (!Recv(sizeof(Packet), &Packet))
	{
		Tracen("RecvPartyPositionInfo Error");
		return false;
	}

	for (auto iPacketSize = Packet.wSize - sizeof(Packet); iPacketSize > 0; iPacketSize -= sizeof(SPartyPosition))
	{
		SPartyPosition PositionInfo;
		if (Recv(sizeof(PositionInfo), &PositionInfo))
			CPythonMiniMap::Instance().AddPartyPositionInfo(PositionInfo);
	}

	return true;
}
#endif
// Party
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
// Guild
bool CPythonNetworkStream::SendGuildAddMemberPacket(DWORD dwVID)
{
	TPacketCGGuild GuildPacket;
	GuildPacket.byHeader = HEADER_CG_GUILD;
	GuildPacket.bySubHeader = GUILD_SUBHEADER_CG_ADD_MEMBER;
	if (!Send(sizeof(GuildPacket), &GuildPacket))
		return false;
	if (!Send(sizeof(dwVID), &dwVID))
		return false;

	Tracef(" SendGuildAddMemberPacket\n", dwVID);
	return SendSequence();
}

bool CPythonNetworkStream::SendGuildRemoveMemberPacket(DWORD dwPID)
{
	TPacketCGGuild GuildPacket;
	GuildPacket.byHeader = HEADER_CG_GUILD;
	GuildPacket.bySubHeader = GUILD_SUBHEADER_CG_REMOVE_MEMBER;
	if (!Send(sizeof(GuildPacket), &GuildPacket))
		return false;
	if (!Send(sizeof(dwPID), &dwPID))
		return false;

	Tracef(" SendGuildRemoveMemberPacket %d\n", dwPID);
	return SendSequence();
}

bool CPythonNetworkStream::SendGuildChangeGradeNamePacket(BYTE byGradeNumber, const char* c_szName)
{
	TPacketCGGuild GuildPacket;
	GuildPacket.byHeader = HEADER_CG_GUILD;
	GuildPacket.bySubHeader = GUILD_SUBHEADER_CG_CHANGE_GRADE_NAME;
	if (!Send(sizeof(GuildPacket), &GuildPacket))
		return false;
	if (!Send(sizeof(byGradeNumber), &byGradeNumber))
		return false;

	char szName[GUILD_GRADE_NAME_MAX_LEN + 1];
	strncpy(szName, c_szName, GUILD_GRADE_NAME_MAX_LEN);
	szName[GUILD_GRADE_NAME_MAX_LEN] = '\0';

	if (!Send(sizeof(szName), &szName))
		return false;

	Tracef(" SendGuildChangeGradeNamePacket %d, %s\n", byGradeNumber, c_szName);
	return SendSequence();
}

bool CPythonNetworkStream::SendGuildChangeGradeAuthorityPacket(BYTE byGradeNumber, BYTE byAuthority)
{
	TPacketCGGuild GuildPacket;
	GuildPacket.byHeader = HEADER_CG_GUILD;
	GuildPacket.bySubHeader = GUILD_SUBHEADER_CG_CHANGE_GRADE_AUTHORITY;
	if (!Send(sizeof(GuildPacket), &GuildPacket))
		return false;
	if (!Send(sizeof(byGradeNumber), &byGradeNumber))
		return false;
	if (!Send(sizeof(byAuthority), &byAuthority))
		return false;

	Tracef(" SendGuildChangeGradeAuthorityPacket %d, %d\n", byGradeNumber, byAuthority);
	return SendSequence();
}

bool CPythonNetworkStream::SendGuildOfferPacket(DWORD dwExperience)
{
	TPacketCGGuild GuildPacket;
	GuildPacket.byHeader = HEADER_CG_GUILD;
	GuildPacket.bySubHeader = GUILD_SUBHEADER_CG_OFFER;
	if (!Send(sizeof(GuildPacket), &GuildPacket))
		return false;
	if (!Send(sizeof(dwExperience), &dwExperience))
		return false;

	Tracef(" SendGuildOfferPacket %d\n", dwExperience);
	return SendSequence();
}

bool CPythonNetworkStream::SendGuildPostCommentPacket(const char* c_szMessage)
{
	TPacketCGGuild GuildPacket;
	GuildPacket.byHeader = HEADER_CG_GUILD;
	GuildPacket.bySubHeader = GUILD_SUBHEADER_CG_POST_COMMENT;
	if (!Send(sizeof(GuildPacket), &GuildPacket))
		return false;

	BYTE bySize = BYTE(strlen(c_szMessage)) + 1;
	if (!Send(sizeof(bySize), &bySize))
		return false;
	if (!Send(bySize, c_szMessage))
		return false;

	Tracef(" SendGuildPostCommentPacket %d, %s\n", bySize, c_szMessage);
	return SendSequence();
}

bool CPythonNetworkStream::SendGuildDeleteCommentPacket(DWORD dwIndex)
{
	TPacketCGGuild GuildPacket;
	GuildPacket.byHeader = HEADER_CG_GUILD;
	GuildPacket.bySubHeader = GUILD_SUBHEADER_CG_DELETE_COMMENT;
	if (!Send(sizeof(GuildPacket), &GuildPacket))
		return false;

	if (!Send(sizeof(dwIndex), &dwIndex))
		return false;

	Tracef(" SendGuildDeleteCommentPacket %d\n", dwIndex);
	return SendSequence();
}

bool CPythonNetworkStream::SendGuildRefreshCommentsPacket(DWORD dwHighestIndex)
{
	static DWORD s_LastTime = timeGetTime() - 1001;

	if (timeGetTime() - s_LastTime < 1000)
		return true;
	s_LastTime = timeGetTime();

	TPacketCGGuild GuildPacket;
	GuildPacket.byHeader = HEADER_CG_GUILD;
	GuildPacket.bySubHeader = GUILD_SUBHEADER_CG_REFRESH_COMMENT;
	if (!Send(sizeof(GuildPacket), &GuildPacket))
		return false;

	Tracef(" SendGuildRefreshCommentPacket %d\n", dwHighestIndex);
	return SendSequence();
}

bool CPythonNetworkStream::SendGuildChangeMemberGradePacket(DWORD dwPID, BYTE byGrade)
{
	TPacketCGGuild GuildPacket;
	GuildPacket.byHeader = HEADER_CG_GUILD;
	GuildPacket.bySubHeader = GUILD_SUBHEADER_CG_CHANGE_MEMBER_GRADE;
	if (!Send(sizeof(GuildPacket), &GuildPacket))
		return false;

	if (!Send(sizeof(dwPID), &dwPID))
		return false;
	if (!Send(sizeof(byGrade), &byGrade))
		return false;

	Tracef(" SendGuildChangeMemberGradePacket %d, %d\n", dwPID, byGrade);
	return SendSequence();
}

bool CPythonNetworkStream::SendGuildUseSkillPacket(DWORD dwSkillID, DWORD dwTargetVID)
{
	TPacketCGGuild GuildPacket;
	GuildPacket.byHeader = HEADER_CG_GUILD;
	GuildPacket.bySubHeader = GUILD_SUBHEADER_CG_USE_SKILL;
	if (!Send(sizeof(GuildPacket), &GuildPacket))
		return false;

	if (!Send(sizeof(dwSkillID), &dwSkillID))
		return false;
	if (!Send(sizeof(dwTargetVID), &dwTargetVID))
		return false;

	Tracef(" SendGuildUseSkillPacket %d, %d\n", dwSkillID, dwTargetVID);
	return SendSequence();
}

bool CPythonNetworkStream::SendGuildChangeMemberGeneralPacket(DWORD dwPID, BYTE byFlag)
{
	TPacketCGGuild GuildPacket;
	GuildPacket.byHeader = HEADER_CG_GUILD;
	GuildPacket.bySubHeader = GUILD_SUBHEADER_CG_CHANGE_MEMBER_GENERAL;
	if (!Send(sizeof(GuildPacket), &GuildPacket))
		return false;

	if (!Send(sizeof(dwPID), &dwPID))
		return false;
	if (!Send(sizeof(byFlag), &byFlag))
		return false;

	Tracef(" SendGuildChangeMemberGeneralFlagPacket %d, %d\n", dwPID, byFlag);
	return SendSequence();
}

bool CPythonNetworkStream::SendGuildInviteAnswerPacket(DWORD dwGuildID, BYTE byAnswer)
{
	TPacketCGGuild GuildPacket;
	GuildPacket.byHeader = HEADER_CG_GUILD;
	GuildPacket.bySubHeader = GUILD_SUBHEADER_CG_GUILD_INVITE_ANSWER;
	if (!Send(sizeof(GuildPacket), &GuildPacket))
		return false;

	if (!Send(sizeof(dwGuildID), &dwGuildID))
		return false;
	if (!Send(sizeof(byAnswer), &byAnswer))
		return false;

	Tracef(" SendGuildInviteAnswerPacket %d, %d\n", dwGuildID, byAnswer);
	return SendSequence();
}

bool CPythonNetworkStream::SendGuildChargeGSPPacket(DWORD dwMoney)
{
	TPacketCGGuild GuildPacket;
	GuildPacket.byHeader = HEADER_CG_GUILD;
	GuildPacket.bySubHeader = GUILD_SUBHEADER_CG_CHARGE_GSP;
	if (!Send(sizeof(GuildPacket), &GuildPacket))
		return false;

	if (!Send(sizeof(dwMoney), &dwMoney))
		return false;

	Tracef(" SendGuildChargeGSPPacket %d\n", dwMoney);
	return SendSequence();
}

bool CPythonNetworkStream::SendGuildDepositMoneyPacket(DWORD dwMoney)
{
	TPacketCGGuild GuildPacket;
	GuildPacket.byHeader = HEADER_CG_GUILD;
	GuildPacket.bySubHeader = GUILD_SUBHEADER_CG_DEPOSIT_MONEY;
	if (!Send(sizeof(GuildPacket), &GuildPacket))
		return false;
	if (!Send(sizeof(dwMoney), &dwMoney))
		return false;

	Tracef(" SendGuildDepositMoneyPacket %d\n", dwMoney);
	return SendSequence();
}

bool CPythonNetworkStream::SendGuildWithdrawMoneyPacket(DWORD dwMoney)
{
	TPacketCGGuild GuildPacket;
	GuildPacket.byHeader = HEADER_CG_GUILD;
	GuildPacket.bySubHeader = GUILD_SUBHEADER_CG_WITHDRAW_MONEY;
	if (!Send(sizeof(GuildPacket), &GuildPacket))
		return false;
	if (!Send(sizeof(dwMoney), &dwMoney))
		return false;

	Tracef(" SendGuildWithdrawMoneyPacket %d\n", dwMoney);
	return SendSequence();
}

bool CPythonNetworkStream::RecvGuild()
{
	TPacketGCGuild GuildPacket;
	if (!Recv(sizeof(GuildPacket), &GuildPacket))
		return false;

	switch (GuildPacket.subheader)
	{
	case GUILD_SUBHEADER_GC_LOGIN:
	{
		DWORD dwPID;
		if (!Recv(sizeof(DWORD), &dwPID))
			return false;

		// Messenger
		CPythonGuild::TGuildMemberData* pGuildMemberData;
		if (CPythonGuild::Instance().GetMemberDataPtrByPID(dwPID, &pGuildMemberData))
			if (0 != pGuildMemberData->strName.compare(CPythonPlayer::Instance().GetName()))
				CPythonMessenger::Instance().LoginGuildMember(pGuildMemberData->strName.c_str());

		//Tracef(" <Login> %d\n", dwPID);
		break;
	}
	case GUILD_SUBHEADER_GC_LOGOUT:
	{
		DWORD dwPID;
		if (!Recv(sizeof(DWORD), &dwPID))
			return false;

		// Messenger
		CPythonGuild::TGuildMemberData* pGuildMemberData;
		if (CPythonGuild::Instance().GetMemberDataPtrByPID(dwPID, &pGuildMemberData))
			if (0 != pGuildMemberData->strName.compare(CPythonPlayer::Instance().GetName()))
				CPythonMessenger::Instance().LogoutGuildMember(pGuildMemberData->strName.c_str());

		//Tracef(" <Logout> %d\n", dwPID);
		break;
	}
	case GUILD_SUBHEADER_GC_REMOVE:
	{
		DWORD dwPID;
		if (!Recv(sizeof(dwPID), &dwPID))
			return false;

		// Main Player 일 경우 DeleteGuild
		if (CPythonGuild::Instance().IsMainPlayer(dwPID))
		{
			CPythonGuild::Instance().Destroy();
			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "DeleteGuild", Py_BuildValue("()"));
			CPythonMessenger::Instance().RemoveAllGuildMember();
			__SetGuildID(0);
			__RefreshMessengerWindow();
			__RefreshTargetBoard();
			__RefreshCharacterWindow();
		}
		else
		{
			// Get Member Name
			std::string strMemberName = "";
			CPythonGuild::TGuildMemberData* pData;
			if (CPythonGuild::Instance().GetMemberDataPtrByPID(dwPID, &pData))
			{
				strMemberName = pData->strName;
				CPythonMessenger::Instance().RemoveGuildMember(pData->strName.c_str());
			}

			CPythonGuild::Instance().RemoveMember(dwPID);

			// Refresh
			__RefreshTargetBoardByName(strMemberName.c_str());
			__RefreshGuildWindowMemberPage();
		}

		Tracef(" <Remove> %d\n", dwPID);
		break;
	}
	case GUILD_SUBHEADER_GC_LIST:
	{
		int iPacketSize = int(GuildPacket.size) - sizeof(GuildPacket);

		for (; iPacketSize > 0;)
		{
			TPacketGCGuildSubMember memberPacket;
			if (!Recv(sizeof(memberPacket), &memberPacket))
				return false;

			char szName[CHARACTER_NAME_MAX_LEN + 1] = "";
			if (memberPacket.byNameFlag)
			{
				if (!Recv(sizeof(szName), &szName))
					return false;

				iPacketSize -= CHARACTER_NAME_MAX_LEN + 1;
			}
			else
			{
				CPythonGuild::TGuildMemberData* pMemberData;
				if (CPythonGuild::Instance().GetMemberDataPtrByPID(memberPacket.pid, &pMemberData))
				{
					strncpy(szName, pMemberData->strName.c_str(), CHARACTER_NAME_MAX_LEN);
				}
			}

			//Tracef(" <List> %d : %s, %d (%d, %d, %d)\n", memberPacket.pid, szName, memberPacket.byGrade, memberPacket.byJob, memberPacket.byLevel, memberPacket.dwOffer);

			CPythonGuild::SGuildMemberData GuildMemberData;
			GuildMemberData.dwPID = memberPacket.pid;
			GuildMemberData.byGrade = memberPacket.byGrade;
			GuildMemberData.strName = szName;
			GuildMemberData.byJob = memberPacket.byJob;
			GuildMemberData.byLevel = memberPacket.byLevel;
			GuildMemberData.dwOffer = memberPacket.dwOffer;
			GuildMemberData.byGeneralFlag = memberPacket.byIsGeneral;
			CPythonGuild::Instance().RegisterMember(GuildMemberData);

			// Messenger
			if (strcmp(szName, CPythonPlayer::Instance().GetName()))
				CPythonMessenger::Instance().AppendGuildMember(szName);

			__RefreshTargetBoardByName(szName);

			iPacketSize -= sizeof(memberPacket);
		}

		__RefreshGuildWindowInfoPage();
		__RefreshGuildWindowMemberPage();
		__RefreshMessengerWindow();
		__RefreshCharacterWindow();
		break;
	}
	case GUILD_SUBHEADER_GC_GRADE:
	{
		BYTE byCount;
		if (!Recv(sizeof(byCount), &byCount))
			return false;

		for (BYTE i = 0; i < byCount; ++i)
		{
			BYTE byIndex;
			if (!Recv(sizeof(byCount), &byIndex))
				return false;
			TPacketGCGuildSubGrade GradePacket;
			if (!Recv(sizeof(GradePacket), &GradePacket))
				return false;

			auto aGradeData = CPythonGuild::SGuildGradeData(GradePacket.auth_flag, GradePacket.grade_name);
			CPythonGuild::Instance().SetGradeData(byIndex, aGradeData);
			//Tracef(" <Grade> [%d/%d] : %s, %d\n", byIndex, byCount, GradePacket.grade_name, GradePacket.auth_flag);
		}
		__RefreshGuildWindowGradePage();
		__RefreshGuildWindowMemberPageGradeComboBox();
		break;
	}
	case GUILD_SUBHEADER_GC_GRADE_NAME:
	{
		BYTE byGradeNumber;
		if (!Recv(sizeof(byGradeNumber), &byGradeNumber))
			return false;

		char szGradeName[GUILD_GRADE_NAME_MAX_LEN + 1] = "";
		if (!Recv(sizeof(szGradeName), &szGradeName))
			return false;

		CPythonGuild::Instance().SetGradeName(byGradeNumber, szGradeName);
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshGuildGrade", Py_BuildValue("()"));

		Tracef(" <Change Grade Name> %d, %s\n", byGradeNumber, szGradeName);
		__RefreshGuildWindowGradePage();
		__RefreshGuildWindowMemberPageGradeComboBox();
		break;
	}
	case GUILD_SUBHEADER_GC_GRADE_AUTH:
	{
		BYTE byGradeNumber;
		if (!Recv(sizeof(byGradeNumber), &byGradeNumber))
			return false;
		BYTE byAuthorityFlag;
		if (!Recv(sizeof(byAuthorityFlag), &byAuthorityFlag))
			return false;

		CPythonGuild::Instance().SetGradeAuthority(byGradeNumber, byAuthorityFlag);
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshGuildGrade", Py_BuildValue("()"));

		Tracef(" <Change Grade Authority> %d, %d\n", byGradeNumber, byAuthorityFlag);
		__RefreshGuildWindowGradePage();
		break;
	}
	case GUILD_SUBHEADER_GC_INFO:
	{
		TPacketGCGuildInfo GuildInfo;
		if (!Recv(sizeof(GuildInfo), &GuildInfo))
			return false;

		CPythonGuild::Instance().EnableGuild();
		CPythonGuild::TGuildInfo& rGuildInfo = CPythonGuild::Instance().GetGuildInfoRef();
		strncpy(rGuildInfo.szGuildName, GuildInfo.name, GUILD_NAME_MAX_LEN);
		rGuildInfo.szGuildName[GUILD_NAME_MAX_LEN] = '\0';

		rGuildInfo.dwGuildID = GuildInfo.guild_id;
		rGuildInfo.dwMasterPID = GuildInfo.master_pid;
		rGuildInfo.dwGuildLevel = GuildInfo.level;
		rGuildInfo.dwCurrentExperience = GuildInfo.exp;
		rGuildInfo.dwCurrentMemberCount = GuildInfo.member_count;
		rGuildInfo.dwMaxMemberCount = GuildInfo.max_member_count;
		rGuildInfo.dwGuildMoney = GuildInfo.gold;
		rGuildInfo.bHasLand = GuildInfo.hasLand;

		//Tracef(" <Info> %s, %d, %d : %d\n", GuildInfo.name, GuildInfo.master_pid, GuildInfo.level, rGuildInfo.bHasLand);
		__RefreshGuildWindowInfoPage();
		break;
	}
	case GUILD_SUBHEADER_GC_COMMENTS:
	{
		BYTE byCount;
		if (!Recv(sizeof(byCount), &byCount))
			return false;

		CPythonGuild::Instance().ClearComment();
		//Tracef(" >>> Comments Count : %d\n", byCount);

		for (BYTE i = 0; i < byCount; ++i)
		{
			DWORD dwCommentID;
			if (!Recv(sizeof(dwCommentID), &dwCommentID))
				return false;

			char szName[CHARACTER_NAME_MAX_LEN + 1] = "";
			if (!Recv(sizeof(szName), &szName))
				return false;

			char szComment[GULID_COMMENT_MAX_LEN + 1] = "";
			if (!Recv(sizeof(szComment), &szComment))
				return false;

			//Tracef(" [Comment-%d] : %s, %s\n", dwCommentID, szName, szComment);
			CPythonGuild::Instance().RegisterComment(dwCommentID, szName, szComment);
		}

		__RefreshGuildWindowBoardPage();
		break;
	}
	case GUILD_SUBHEADER_GC_CHANGE_EXP:
	{
		BYTE byLevel;
		if (!Recv(sizeof(byLevel), &byLevel))
			return false;
		DWORD dwEXP;
		if (!Recv(sizeof(dwEXP), &dwEXP))
			return false;
		CPythonGuild::Instance().SetGuildEXP(byLevel, dwEXP);
		Tracef(" <ChangeEXP> %d, %d\n", byLevel, dwEXP);
		__RefreshGuildWindowInfoPage();
		break;
	}
	case GUILD_SUBHEADER_GC_CHANGE_MEMBER_GRADE:
	{
		DWORD dwPID;
		if (!Recv(sizeof(dwPID), &dwPID))
			return false;
		BYTE byGrade;
		if (!Recv(sizeof(byGrade), &byGrade))
			return false;
		CPythonGuild::Instance().ChangeGuildMemberGrade(dwPID, byGrade);
		Tracef(" <ChangeMemberGrade> %d, %d\n", dwPID, byGrade);
		__RefreshGuildWindowMemberPage();
		break;
	}
	case GUILD_SUBHEADER_GC_SKILL_INFO:
	{
		CPythonGuild::TGuildSkillData& rSkillData = CPythonGuild::Instance().GetGuildSkillDataRef();
		if (!Recv(sizeof(rSkillData.bySkillPoint), &rSkillData.bySkillPoint))
			return false;
		if (!Recv(sizeof(rSkillData.bySkillLevel), rSkillData.bySkillLevel))
			return false;
		if (!Recv(sizeof(rSkillData.wGuildPoint), &rSkillData.wGuildPoint))
			return false;
		if (!Recv(sizeof(rSkillData.wMaxGuildPoint), &rSkillData.wMaxGuildPoint))
			return false;

		Tracef(" <SkillInfo> %d / %d, %d\n", rSkillData.bySkillPoint, rSkillData.wGuildPoint, rSkillData.wMaxGuildPoint);
		__RefreshGuildWindowSkillPage();
		break;
	}
	case GUILD_SUBHEADER_GC_CHANGE_MEMBER_GENERAL:
	{
		DWORD dwPID;
		if (!Recv(sizeof(dwPID), &dwPID))
			return false;
		BYTE byFlag;
		if (!Recv(sizeof(byFlag), &byFlag))
			return false;

		CPythonGuild::Instance().ChangeGuildMemberGeneralFlag(dwPID, byFlag);
		Tracef(" <ChangeMemberGeneralFlag> %d, %d\n", dwPID, byFlag);
		__RefreshGuildWindowMemberPage();
		break;
	}
	case GUILD_SUBHEADER_GC_GUILD_INVITE:
	{
		DWORD dwGuildID;
		if (!Recv(sizeof(dwGuildID), &dwGuildID))
			return false;
		char szGuildName[GUILD_NAME_MAX_LEN + 1];
		if (!Recv(GUILD_NAME_MAX_LEN, &szGuildName))
			return false;

		szGuildName[GUILD_NAME_MAX_LEN] = 0;

		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RecvGuildInviteQuestion", Py_BuildValue("(is)", dwGuildID, szGuildName));
		Tracef(" <Guild Invite> %d, %s\n", dwGuildID, szGuildName);
		break;
	}
	case GUILD_SUBHEADER_GC_WAR:
	{
		TPacketGCGuildWar kGuildWar;
		if (!Recv(sizeof(kGuildWar), &kGuildWar))
			return false;

		switch (kGuildWar.bWarState)
		{
		case GUILD_WAR_SEND_DECLARE:
			Tracef(" >> GUILD_SUBHEADER_GC_WAR : GUILD_WAR_SEND_DECLARE\n");
			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME],
				"BINARY_GuildWar_OnSendDeclare",
				Py_BuildValue("(i)", kGuildWar.dwGuildOpp)
			);
			break;
		case GUILD_WAR_RECV_DECLARE:
			Tracef(" >> GUILD_SUBHEADER_GC_WAR : GUILD_WAR_RECV_DECLARE\n");
			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME],
				"BINARY_GuildWar_OnRecvDeclare",
				Py_BuildValue("(ii)", kGuildWar.dwGuildOpp, kGuildWar.bType)
			);
			break;
		case GUILD_WAR_ON_WAR:
			Tracef(" >> GUILD_SUBHEADER_GC_WAR : GUILD_WAR_ON_WAR : %d, %d\n", kGuildWar.dwGuildSelf, kGuildWar.dwGuildOpp);
			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME],
				"BINARY_GuildWar_OnStart",
				Py_BuildValue("(ii)", kGuildWar.dwGuildSelf, kGuildWar.dwGuildOpp)
			);
			CPythonGuild::Instance().StartGuildWar(kGuildWar.dwGuildOpp);
			break;
		case GUILD_WAR_END:
			Tracef(" >> GUILD_SUBHEADER_GC_WAR : GUILD_WAR_END\n");
			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME],
				"BINARY_GuildWar_OnEnd",
				Py_BuildValue("(ii)", kGuildWar.dwGuildSelf, kGuildWar.dwGuildOpp)
			);
			CPythonGuild::Instance().EndGuildWar(kGuildWar.dwGuildOpp);
			break;
		}
		break;
	}
	case GUILD_SUBHEADER_GC_GUILD_NAME:
	{
		DWORD dwID;
		char szGuildName[GUILD_NAME_MAX_LEN + 1];

		int iPacketSize = int(GuildPacket.size) - sizeof(GuildPacket);

		int nItemSize = sizeof(dwID) + GUILD_NAME_MAX_LEN;

		assert(iPacketSize % nItemSize == 0 && "GUILD_SUBHEADER_GC_GUILD_NAME");

		for (; iPacketSize > 0;)
		{
			if (!Recv(sizeof(dwID), &dwID))
				return false;

			if (!Recv(GUILD_NAME_MAX_LEN, &szGuildName))
				return false;

			szGuildName[GUILD_NAME_MAX_LEN] = 0;

			//Tracef(" >> GulidName [%d : %s]\n", dwID, szGuildName);
			CPythonGuild::Instance().RegisterGuildName(dwID, szGuildName);
			iPacketSize -= nItemSize;
		}
		break;
	}
	case GUILD_SUBHEADER_GC_GUILD_WAR_LIST:
	{
		DWORD dwSrcGuildID;
		DWORD dwDstGuildID;

		int iPacketSize = int(GuildPacket.size) - sizeof(GuildPacket);
		int nItemSize = sizeof(dwSrcGuildID) + sizeof(dwDstGuildID);

		assert(iPacketSize % nItemSize == 0 && "GUILD_SUBHEADER_GC_GUILD_WAR_LIST");

		for (; iPacketSize > 0;)
		{
			if (!Recv(sizeof(dwSrcGuildID), &dwSrcGuildID))
				return false;

			if (!Recv(sizeof(dwDstGuildID), &dwDstGuildID))
				return false;

			Tracef(" >> GulidWarList [%d vs %d]\n", dwSrcGuildID, dwDstGuildID);
			CInstanceBase::InsertGVGKey(dwSrcGuildID, dwDstGuildID);
			CPythonCharacterManager::Instance().ChangeGVG(dwSrcGuildID, dwDstGuildID);
			iPacketSize -= nItemSize;
		}
		break;
	}
	case GUILD_SUBHEADER_GC_GUILD_WAR_END_LIST:
	{
		DWORD dwSrcGuildID;
		DWORD dwDstGuildID;

		int iPacketSize = int(GuildPacket.size) - sizeof(GuildPacket);
		int nItemSize = sizeof(dwSrcGuildID) + sizeof(dwDstGuildID);

		assert(iPacketSize % nItemSize == 0 && "GUILD_SUBHEADER_GC_GUILD_WAR_END_LIST");

		for (; iPacketSize > 0;)
		{
			if (!Recv(sizeof(dwSrcGuildID), &dwSrcGuildID))
				return false;

			if (!Recv(sizeof(dwDstGuildID), &dwDstGuildID))
				return false;

			Tracef(" >> GulidWarEndList [%d vs %d]\n", dwSrcGuildID, dwDstGuildID);
			CInstanceBase::RemoveGVGKey(dwSrcGuildID, dwDstGuildID);
			CPythonCharacterManager::Instance().ChangeGVG(dwSrcGuildID, dwDstGuildID);
			iPacketSize -= nItemSize;
		}
		break;
	}
	case GUILD_SUBHEADER_GC_WAR_POINT:
	{
		TPacketGuildWarPoint GuildWarPoint;
		if (!Recv(sizeof(GuildWarPoint), &GuildWarPoint))
			return false;

		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME],
			"BINARY_GuildWar_OnRecvPoint",
			Py_BuildValue("(iii)", GuildWarPoint.dwGainGuildID, GuildWarPoint.dwOpponentGuildID, GuildWarPoint.lPoint)
		);
		break;
	}
	case GUILD_SUBHEADER_GC_MONEY_CHANGE:
	{
		DWORD dwMoney;
		if (!Recv(sizeof(dwMoney), &dwMoney))
			return false;

		CPythonGuild::Instance().SetGuildMoney(dwMoney);

		__RefreshGuildWindowInfoPage();
		Tracef(" >> Guild Money Change : %d\n", dwMoney);
		break;
	}
	}

	return true;
}
// Guild
//////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////
// Fishing
#if defined(ENABLE_FISHING_RENEWAL)
bool CPythonNetworkStream::SendFishingPacket(int32_t iRotation, int32_t success)
{
	TPacketCGFishing pack{};
	pack.header = HEADER_CG_FISHING;
	pack.dir = iRotation / 5;
	pack.fgSuccess = success;

	if (!Send(sizeof(TPacketCGFishing), &pack))
		return false;

	return true;
}
#else
bool CPythonNetworkStream::SendFishingPacket(int iRotation)
{
	BYTE byHeader = HEADER_CG_FISHING;
	if (!Send(sizeof(byHeader), &byHeader))
		return false;
	BYTE byPacketRotation = iRotation / 5;
	if (!Send(sizeof(BYTE), &byPacketRotation))
		return false;

	return SendSequence();
}
#endif


bool CPythonNetworkStream::SendGiveItemPacket(DWORD dwTargetVID, TItemPos ItemPos, int iItemCount)
{
	TPacketCGGiveItem GiveItemPacket;
	GiveItemPacket.byHeader = HEADER_CG_GIVE_ITEM;
	GiveItemPacket.dwTargetVID = dwTargetVID;
	GiveItemPacket.ItemPos = ItemPos;
	GiveItemPacket.byItemCount = iItemCount;

	if (!Send(sizeof(GiveItemPacket), &GiveItemPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::RecvFishing()
{
	TPacketGCFishing FishingPacket;
	if (!Recv(sizeof(FishingPacket), &FishingPacket))
		return false;

	CInstanceBase* pFishingInstance = NULL;
	if (FISHING_SUBHEADER_GC_FISH != FishingPacket.subheader)
	{
		pFishingInstance = CPythonCharacterManager::Instance().GetInstancePtr(FishingPacket.info);
		if (!pFishingInstance)
			return true;
	}

	switch (FishingPacket.subheader)
	{
	case FISHING_SUBHEADER_GC_START:
		pFishingInstance->StartFishing(float(FishingPacket.dir) * 5.0f);
#if defined(ENABLE_FISHING_RENEWAL)
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OnFishingGameStart", Py_BuildValue("()"));
#endif
		break;
	case FISHING_SUBHEADER_GC_STOP:
#if defined(ENABLE_FISHING_RENEWAL)
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OnFishingStopGame", Py_BuildValue("()"));
#endif
		if (pFishingInstance->IsFishing())
			pFishingInstance->StopFishing();
		break;
	case FISHING_SUBHEADER_GC_REACT:
#if !defined(ENABLE_FISHING_RENEWAL)
		if (pFishingInstance->IsFishing())
		{
			pFishingInstance->SetFishEmoticon(); // Fish Emoticon
			pFishingInstance->ReactFishing();
		}
#endif
		break;
	case FISHING_SUBHEADER_GC_SUCCESS:
#if defined(ENABLE_FISHING_RENEWAL)
		pFishingInstance->SetFishEmoticon(); // Fishing success Emoticon
#endif
		pFishingInstance->CatchSuccess();
		break;
	case FISHING_SUBHEADER_GC_FAIL:
#if defined(ENABLE_FISHING_RENEWAL)
		pFishingInstance->SetFishingFailEmoticon(); // Fishing fail(empty hook) Emoticon
#endif
		pFishingInstance->CatchFail();
		if (pFishingInstance == CPythonCharacterManager::Instance().GetMainInstancePtr())
		{
			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OnFishingFailure", Py_BuildValue("()"));
		}
		break;
	case FISHING_SUBHEADER_GC_FISH:
	{
		DWORD dwFishID = FishingPacket.info;

		if (0 == FishingPacket.info)
		{
			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OnFishingNotifyUnknown", Py_BuildValue("()"));
			return true;
		}

		CItemData* pItemData;
		if (!CItemManager::Instance().GetItemDataPointer(dwFishID, &pItemData))
			return true;

		CInstanceBase* pMainInstance = CPythonCharacterManager::Instance().GetMainInstancePtr();
		if (!pMainInstance)
			return true;

		if (pMainInstance->IsFishing())
		{
			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OnFishingNotify", Py_BuildValue("(is)", CItemData::ITEM_TYPE_FISH == pItemData->GetType(), pItemData->GetName()));
		}
		else
		{
			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OnFishingSuccess", Py_BuildValue("(is)", CItemData::ITEM_TYPE_FISH == pItemData->GetType(), pItemData->GetName()));
		}
		break;
	}
	}

	return true;
}
// Fishing
/////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////
// Dungeon
bool CPythonNetworkStream::RecvDungeon()
{
	TPacketGCDungeon DungeonPacket;
	if (!Recv(sizeof(DungeonPacket), &DungeonPacket))
		return false;

	switch (DungeonPacket.subheader)
	{
	case DUNGEON_SUBHEADER_GC_TIME_ATTACK_START:
	{
		break;
	}
	case DUNGEON_SUBHEADER_GC_DESTINATION_POSITION:
	{
		unsigned long ulx, uly;
		if (!Recv(sizeof(ulx), &ulx))
			return false;
		if (!Recv(sizeof(uly), &uly))
			return false;

		CPythonPlayer::Instance().SetDungeonDestinationPosition(ulx, uly);
		break;
	}
	}

	return true;
}
// Dungeon
/////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////
// MyShop
bool CPythonNetworkStream::SendBuildPrivateShopPacket(const char* c_szName, const std::vector<TShopItemTable>& c_rSellingItemStock)
{
	TPacketCGMyShop packet;
	packet.bHeader = HEADER_CG_MYSHOP;
	strncpy(packet.szSign, c_szName, SHOP_SIGN_MAX_LEN);
	packet.wCount = static_cast<WORD>(c_rSellingItemStock.size());

	if (!Send(sizeof(packet), &packet))
		return false;

	for (std::vector<TShopItemTable>::const_iterator itor = c_rSellingItemStock.begin(); itor < c_rSellingItemStock.end(); ++itor)
	{
		const TShopItemTable& c_rItem = *itor;
		if (!Send(sizeof(c_rItem), &c_rItem))
			return false;
	}

	return SendSequence();
}

#if defined(ENABLE_MYSHOP_DECO)
bool CPythonNetworkStream::SendMyShopDecoSet(BYTE bType, DWORD dwPolyVnum)
{
	SPacketCGMyShopDeco pkDecoShop;
	pkDecoShop.bHeader = HEADER_CG_MYSHOP_DECO;
	pkDecoShop.bType = bType;
	pkDecoShop.dwPolyVnum = dwPolyVnum;

	if (!Send(sizeof(pkDecoShop), &pkDecoShop))
	{
		Tracef("SendMyShopDecoSet Error\n");
		return false;
	}

	return SendSequence();
}
#endif


bool CPythonNetworkStream::RecvShopSignPacket()
{
	TPacketGCShopSign p;
	if (!Recv(sizeof(TPacketGCShopSign), &p))
		return false;

	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();

	if (0 == strlen(p.szSign))
	{
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_PrivateShop_Disappear", Py_BuildValue("(i)", p.dwVID));

		if (rkPlayer.IsMainCharacterIndex(p.dwVID))
			rkPlayer.ClosePrivateShop();
	}
	else
	{
#if defined(ENABLE_MYSHOP_DECO)
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_PrivateShop_Appear", Py_BuildValue("(isi)", p.dwVID, p.szSign, p.bType));
#else
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_PrivateShop_Appear", Py_BuildValue("(is)", p.dwVID, p.szSign));
#endif

		if (rkPlayer.IsMainCharacterIndex(p.dwVID))
			rkPlayer.OpenPrivateShop();
	}

	return true;
}
/////////////////////////////////////////////////////////////////////////

bool CPythonNetworkStream::RecvTimePacket()
{
	TPacketGCTime TimePacket;
	if (!Recv(sizeof(TimePacket), &TimePacket))
		return false;

	IAbstractApplication& rkApp = IAbstractApplication::GetSingleton();
	rkApp.SetServerTime(TimePacket.time);

	return true;
}

bool CPythonNetworkStream::RecvWalkModePacket()
{
	TPacketGCWalkMode WalkModePacket;
	if (!Recv(sizeof(WalkModePacket), &WalkModePacket))
		return false;

	CInstanceBase* pInstance = CPythonCharacterManager::Instance().GetInstancePtr(WalkModePacket.vid);
	if (pInstance)
	{
		if (WALKMODE_RUN == WalkModePacket.mode)
		{
			pInstance->SetRunMode();
		}
		else
		{
			pInstance->SetWalkMode();
		}
	}

	return true;
}

bool CPythonNetworkStream::RecvChangeSkillGroupPacket()
{
	TPacketGCChangeSkillGroup ChangeSkillGroup;
	if (!Recv(sizeof(ChangeSkillGroup), &ChangeSkillGroup))
		return false;

	m_dwMainActorSkillGroup = ChangeSkillGroup.skill_group;

	CPythonPlayer::Instance().NEW_ClearSkillData();
	__RefreshCharacterWindow();
	return true;
}

void CPythonNetworkStream::__TEST_SetSkillGroupFake(int iIndex)
{
	m_dwMainActorSkillGroup = DWORD(iIndex);

	CPythonPlayer::Instance().NEW_ClearSkillData();
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshCharacter", Py_BuildValue("()"));
}

bool CPythonNetworkStream::SendRefinePacket(BYTE byPos, BYTE byType)
{
	TPacketCGRefine kRefinePacket;
	kRefinePacket.header = HEADER_CG_REFINE;
	kRefinePacket.pos = byPos;
	kRefinePacket.type = byType;

	if (!Send(sizeof(kRefinePacket), &kRefinePacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendSelectItemPacket(DWORD dwItemPos)
{
	TPacketCGScriptSelectItem kScriptSelectItem;
	kScriptSelectItem.header = HEADER_CG_SCRIPT_SELECT_ITEM;
	kScriptSelectItem.selection = dwItemPos;

	if (!Send(sizeof(kScriptSelectItem), &kScriptSelectItem))
		return false;

	return SendSequence();
}

#if defined(ENABLE_LOOTING_SYSTEM)
bool CPythonNetworkStream::SendLootFilterPacket(BYTE(&settings)[ELootFilter::LOOT_FILTER_SETTINGS_MAX])
{
	TPacketCGLootFilter p;
	p.header = HEADER_CG_LOOT_FILTER;
	memcpy(p.settings, settings, sizeof(p.settings));

	if (!Send(sizeof(p), &p))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::RecvLootFilterPacket()
{
	TPacketGCLootFilter p;
	if (!Recv(sizeof(p), &p))
		return false;

	if (p.enable)
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "LootingSystemProcess", Py_BuildValue("()"));
	else
		CPythonItem::Instance().InsertLootFilteredItem(p.vid);

	return true;
}
#endif

bool CPythonNetworkStream::RecvRefineInformationPacket()
{
	TPacketGCRefineInformation kRefineInfoPacket;
	if (!Recv(sizeof(kRefineInfoPacket), &kRefineInfoPacket))
		return false;

	TRefineTable& rkRefineTable = kRefineInfoPacket.refine_table;
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME],
		"OpenRefineDialog",
		Py_BuildValue("(iiii)",
			kRefineInfoPacket.pos,
			kRefineInfoPacket.refine_table.result_vnum,
			rkRefineTable.cost,
			rkRefineTable.prob));

	for (int i = 0; i < rkRefineTable.material_count; ++i)
	{
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "AppendMaterialToRefineDialog", Py_BuildValue("(ii)", rkRefineTable.materials[i].vnum, rkRefineTable.materials[i].count));
	}

#ifdef _DEBUG
	Tracef(" >> RecvRefineInformationPacket(pos=%d, result_vnum=%d, cost=%d, prob=%d)\n",
		kRefineInfoPacket.pos,
		kRefineInfoPacket.refine_table.result_vnum,
		rkRefineTable.cost,
		rkRefineTable.prob);
#endif

	return true;
}

bool CPythonNetworkStream::RecvRefineInformationPacketNew()
{
	TPacketGCRefineInformationNew kRefineInfoPacket;
	if (!Recv(sizeof(kRefineInfoPacket), &kRefineInfoPacket))
		return false;

	TRefineTable& rkRefineTable = kRefineInfoPacket.refine_table;
#if defined(ENABLE_APPLY_RANDOM)
	PyObject* poList = PyList_New(0);
	for (uint8_t uiApplySlot = 0; uiApplySlot < ITEM_APPLY_RANDOM_SLOT_MAX_NUM; ++uiApplySlot)
	{
		PyList_Append(poList, Py_BuildValue("(ii)", kRefineInfoPacket.aApplyRandom[uiApplySlot].wType, kRefineInfoPacket.aApplyRandom[uiApplySlot].sValue));
	}
#endif

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME],
		"OpenRefineDialog",
#if defined(ENABLE_APPLY_RANDOM)
		Py_BuildValue("(iiiiiOi)",
			kRefineInfoPacket.pos,
			kRefineInfoPacket.refine_table.result_vnum,
			rkRefineTable.cost,
			rkRefineTable.prob,
			kRefineInfoPacket.type,
			poList,
			rkRefineTable.src_vnum)
#else
		Py_BuildValue("(iiiii)",
			kRefineInfoPacket.pos,
			kRefineInfoPacket.refine_table.result_vnum,
			rkRefineTable.cost,
			rkRefineTable.prob,
			kRefineInfoPacket.type)
#endif
	);

	for (int i = 0; i < rkRefineTable.material_count; ++i)
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "AppendMaterialToRefineDialog", Py_BuildValue("(ii)", rkRefineTable.materials[i].vnum, rkRefineTable.materials[i].count));

#ifdef _DEBUG
	Tracef(" >> RecvRefineInformationPacketNew(pos=%d, result_vnum=%d, cost=%d, prob=%d, type=%d, src_vnum=%d)\n",
		kRefineInfoPacket.pos,
		kRefineInfoPacket.refine_table.result_vnum,
		rkRefineTable.cost,
		rkRefineTable.prob,
		kRefineInfoPacket.type
	);
#endif

	return true;
}

bool CPythonNetworkStream::RecvNPCList()
{
	TPacketGCNPCPosition kNPCPosition;
	if (!Recv(sizeof(kNPCPosition), &kNPCPosition))
		return false;

	assert(int(kNPCPosition.size) - sizeof(kNPCPosition) == kNPCPosition.count * sizeof(TNPCPosition) && "HEADER_GC_NPC_POSITION");

	CPythonMiniMap::Instance().ClearAtlasMarkInfo();

	for (int i = 0; i < kNPCPosition.count; ++i)
	{
		TNPCPosition NPCPosition;
		if (!Recv(sizeof(TNPCPosition), &NPCPosition))
			return false;

		CPythonMiniMap::Instance().RegisterAtlasMark(NPCPosition.bType, NPCPosition.name, NPCPosition.x, NPCPosition.y);
	}

	return true;
}

bool CPythonNetworkStream::__SendCRCReportPacket()
{
	/*
	DWORD dwProcessCRC = 0;
	DWORD dwFileCRC = 0;
	CFilename exeFileName;
	//LPCVOID c_pvBaseAddress = NULL;

	GetExeCRC(dwProcessCRC, dwFileCRC);

	CFilename strRootPackFileName = CEterPackManager::Instance().GetRootPacketFileName();
	strRootPackFileName.ChangeDosPath();

	TPacketCGCRCReport kReportPacket;

	kReportPacket.header = HEADER_CG_CRC_REPORT;
	kReportPacket.byPackMode = CEterPackManager::Instance().GetSearchMode();
	kReportPacket.dwBinaryCRC32 = dwFileCRC;
	kReportPacket.dwProcessCRC32 = dwProcessCRC;
	kReportPacket.dwRootPackCRC32 = GetFileCRC32(strRootPackFileName.c_str());

	if (!Send(sizeof(kReportPacket), &kReportPacket))
		Tracef("SendClientReportPacket Error");

	return SendSequence();
	*/
	return true;
}

bool CPythonNetworkStream::SendClientVersionPacket()
{
	std::string filename;

	GetExcutedFileName(filename);

	filename = CFileNameHelper::NoPath(filename);
	CFileNameHelper::ChangeDosPath(filename);

	if (LocaleService_IsEUROPE() && false == LocaleService_IsYMIR())
	{
		TPacketCGClientVersion2 kVersionPacket;
		kVersionPacket.header = HEADER_CG_CLIENT_VERSION2;
		strncpy(kVersionPacket.filename, filename.c_str(), sizeof(kVersionPacket.filename) - 1);
		strncpy(kVersionPacket.timestamp, "1215955205", sizeof(kVersionPacket.timestamp) - 1); // # python time.time 앞자리
		//strncpy(kVersionPacket.timestamp, __TIMESTAMP__, sizeof(kVersionPacket.timestamp)-1); // old_string_ver
		//strncpy(kVersionPacket.timestamp, "1218055205", sizeof(kVersionPacket.timestamp)-1); // new_future
		//strncpy(kVersionPacket.timestamp, "1214055205", sizeof(kVersionPacket.timestamp)-1); // old_past

		if (!Send(sizeof(kVersionPacket), &kVersionPacket))
			Tracef("SendClientReportPacket Error");
	}
	else
	{
		TPacketCGClientVersion kVersionPacket;
		kVersionPacket.header = HEADER_CG_CLIENT_VERSION;
		strncpy(kVersionPacket.filename, filename.c_str(), sizeof(kVersionPacket.filename) - 1);
		strncpy(kVersionPacket.timestamp, __TIMESTAMP__, sizeof(kVersionPacket.timestamp) - 1);

		if (!Send(sizeof(kVersionPacket), &kVersionPacket))
			Tracef("SendClientReportPacket Error");
	}
	return SendSequence();
}

bool CPythonNetworkStream::RecvAffectAddPacket()
{
	TPacketGCAffectAdd kAffectAdd;
	if (!Recv(sizeof(kAffectAdd), &kAffectAdd))
		return false;

	TPacketAffectElement& rkElement = kAffectAdd.elem;
	if (rkElement.wApplyOn == POINT_ENERGY)
	{
		CPythonPlayer::instance().SetStatus(POINT_ENERGY_END_TIME, CPythonApplication::Instance().GetServerTimeStamp() + rkElement.lDuration);
		__RefreshStatus();
	}

	CPythonPlayer::instance().AddAffect(rkElement.dwType, kAffectAdd.elem);

#if defined(ENABLE_PREMIUM_PRIVATE_SHOP)
	if (rkElement.dwType == CInstanceBase::NEW_AFFECT_PREMIUM_PRIVATE_SHOP)
	{
		CPythonPrivateShop::Instance().SetPremiumTime(CPythonApplication::Instance().GetServerTimeStamp() + rkElement.lDuration);
		__RefreshPrivateShopWindow();
	}
#endif

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_NEW_AddAffect", Py_BuildValue("(iiii)", rkElement.dwType, rkElement.wApplyOn, rkElement.lApplyValue, rkElement.lDuration));

	return true;
}

bool CPythonNetworkStream::RecvAffectRemovePacket()
{
	TPacketGCAffectRemove kAffectRemove;
	if (!Recv(sizeof(kAffectRemove), &kAffectRemove))
		return false;

	CPythonPlayer::instance().RemoveAffect(kAffectRemove.dwType, kAffectRemove.wApplyOn);

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_NEW_RemoveAffect", Py_BuildValue("(ii)", kAffectRemove.dwType, kAffectRemove.wApplyOn));

	return true;
}

bool CPythonNetworkStream::RecvChannelPacket()
{
	TPacketGCChannel kChannelPacket;
	if (!Recv(sizeof(kChannelPacket), &kChannelPacket))
		return false;

	// Tracef(" >> CPythonNetworkStream::RecvChannelPacket(channel=%d)\n", kChannelPacket.channel);

	return true;
}

bool CPythonNetworkStream::RecvViewEquipPacket()
{
	TPacketGCViewEquip kViewEquipPacket;
	if (!Recv(sizeof(kViewEquipPacket), &kViewEquipPacket))
		return false;

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OpenEquipmentDialog", Py_BuildValue("(i)", kViewEquipPacket.dwVID));

	for (int i = 0; i < WEAR_MAX_NUM; ++i)
	{
		TEquipmentItemSet& rItemSet = kViewEquipPacket.equips[i];
#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "SetEquipmentDialogItem", Py_BuildValue("(iiiii)", kViewEquipPacket.dwVID, i, rItemSet.vnum, rItemSet.count, rItemSet.dwTransmutationVnum));
#else
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "SetEquipmentDialogItem", Py_BuildValue("(iiii)", kViewEquipPacket.dwVID, i, rItemSet.vnum, rItemSet.count));
#endif

		for (int j = 0; j < ITEM_SOCKET_SLOT_MAX_NUM; ++j)
			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "SetEquipmentDialogSocket", Py_BuildValue("(iiii)", kViewEquipPacket.dwVID, i, j, rItemSet.alSockets[j]));

		for (int k = 0; k < ITEM_ATTRIBUTE_SLOT_MAX_NUM; ++k)
			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "SetEquipmentDialogAttr", Py_BuildValue("(iiiii)", kViewEquipPacket.dwVID, i, k, rItemSet.aAttr[k].wType, rItemSet.aAttr[k].sValue));
	}

	return true;
}

bool CPythonNetworkStream::RecvLandPacket()
{
	TPacketGCLandList kLandList;
	if (!Recv(sizeof(kLandList), &kLandList))
		return false;

	std::vector<DWORD> kVec_dwGuildID;

	CPythonMiniMap& rkMiniMap = CPythonMiniMap::Instance();
	CPythonBackground& rkBG = CPythonBackground::Instance();
	CInstanceBase* pMainInstance = CPythonPlayer::Instance().NEW_GetMainActorPtr();

	rkMiniMap.ClearGuildArea();
	rkBG.ClearGuildArea();

	int iPacketSize = (kLandList.size - sizeof(TPacketGCLandList));
	for (; iPacketSize > 0; iPacketSize -= sizeof(TLandPacketElement))
	{
		TLandPacketElement kElement;
		if (!Recv(sizeof(TLandPacketElement), &kElement))
			return false;

		rkMiniMap.RegisterGuildArea(kElement.dwID,
			kElement.dwGuildID,
			kElement.x,
			kElement.y,
			kElement.width,
			kElement.height);

		if (pMainInstance)
			if (kElement.dwGuildID == pMainInstance->GetGuildID())
			{
				rkBG.RegisterGuildArea(kElement.x,
					kElement.y,
					kElement.x + kElement.width,
					kElement.y + kElement.height);
			}

		if (0 != kElement.dwGuildID)
			kVec_dwGuildID.push_back(kElement.dwGuildID);
	}

	// "SEQUENCE mismatch 0xaf != 0x64 header 254" fix
	if (!kVec_dwGuildID.empty())
		__DownloadSymbol(kVec_dwGuildID);

	return true;
}

bool CPythonNetworkStream::RecvTargetCreatePacket()
{
	TPacketGCTargetCreate kTargetCreate;
	if (!Recv(sizeof(kTargetCreate), &kTargetCreate))
		return false;

	CPythonMiniMap& rkpyMiniMap = CPythonMiniMap::Instance();
	rkpyMiniMap.CreateTarget(kTargetCreate.lID, kTargetCreate.szTargetName);

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_OpenAtlasWindow", Py_BuildValue("()"));
	return true;
}

bool CPythonNetworkStream::RecvTargetCreatePacketNew()
{
	TPacketGCTargetCreateNew kTargetCreate;
	if (!Recv(sizeof(kTargetCreate), &kTargetCreate))
		return false;

	CPythonMiniMap& rkpyMiniMap = CPythonMiniMap::Instance();
	CPythonBackground& rkpyBG = CPythonBackground::Instance();
	if (CREATE_TARGET_TYPE_LOCATION == kTargetCreate.byType)
	{
		rkpyMiniMap.CreateTarget(kTargetCreate.lID, kTargetCreate.szTargetName);
	}
	else
	{
		rkpyMiniMap.CreateTarget(kTargetCreate.lID, kTargetCreate.szTargetName, kTargetCreate.dwVID);
		rkpyBG.CreateTargetEffect(kTargetCreate.lID, kTargetCreate.dwVID);
	}

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_OpenAtlasWindow", Py_BuildValue("()"));
	return true;
}

bool CPythonNetworkStream::RecvTargetUpdatePacket()
{
	TPacketGCTargetUpdate kTargetUpdate;
	if (!Recv(sizeof(kTargetUpdate), &kTargetUpdate))
		return false;

	CPythonMiniMap& rkpyMiniMap = CPythonMiniMap::Instance();
	rkpyMiniMap.UpdateTarget(kTargetUpdate.lID, kTargetUpdate.lX, kTargetUpdate.lY);

	CPythonBackground& rkpyBG = CPythonBackground::Instance();
	rkpyBG.CreateTargetEffect(kTargetUpdate.lID, kTargetUpdate.lX, kTargetUpdate.lY);
	return true;
}

bool CPythonNetworkStream::RecvTargetDeletePacket()
{
	TPacketGCTargetDelete kTargetDelete;
	if (!Recv(sizeof(kTargetDelete), &kTargetDelete))
		return false;

	CPythonMiniMap& rkpyMiniMap = CPythonMiniMap::Instance();
	rkpyMiniMap.DeleteTarget(kTargetDelete.lID);

	CPythonBackground& rkpyBG = CPythonBackground::Instance();
	rkpyBG.DeleteTargetEffect(kTargetDelete.lID);

	return true;
}

bool CPythonNetworkStream::RecvLoverInfoPacket()
{
	TPacketGCLoverInfo kLoverInfo;
	if (!Recv(sizeof(kLoverInfo), &kLoverInfo))
		return false;

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_LoverInfo", Py_BuildValue("(si)", kLoverInfo.szName, kLoverInfo.byLovePoint));
#ifdef _DEBUG
	Tracef("RECV LOVER INFO : %s, %d\n", kLoverInfo.szName, kLoverInfo.byLovePoint);
#endif
	return true;
}

bool CPythonNetworkStream::RecvLovePointUpdatePacket()
{
	TPacketGCLovePointUpdate kLovePointUpdate;
	if (!Recv(sizeof(kLovePointUpdate), &kLovePointUpdate))
		return false;

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_UpdateLovePoint", Py_BuildValue("(i)", kLovePointUpdate.byLovePoint));
#ifdef _DEBUG
	Tracef("RECV LOVE POINT UPDATE : %d\n", kLovePointUpdate.byLovePoint);
#endif
	return true;
}

bool CPythonNetworkStream::RecvDigMotionPacket()
{
	TPacketGCDigMotion kDigMotion;
	if (!Recv(sizeof(kDigMotion), &kDigMotion))
		return false;

#ifdef _DEBUG
	Tracef(" Dig Motion [%d/%d]\n", kDigMotion.vid, kDigMotion.count);
#endif

	IAbstractCharacterManager& rkChrMgr = IAbstractCharacterManager::GetSingleton();
	CInstanceBase* pkInstMain = rkChrMgr.GetInstancePtr(kDigMotion.vid);
	CInstanceBase* pkInstTarget = rkChrMgr.GetInstancePtr(kDigMotion.target_vid);
	if (NULL == pkInstMain)
		return true;

	if (pkInstTarget)
		pkInstMain->NEW_LookAtDestInstance(*pkInstTarget);

	for (int i = 0; i < kDigMotion.count; ++i)
		pkInstMain->PushOnceMotion(CRaceMotionData::NAME_DIG);

	return true;
}

#if defined(ENABLE_GROWTH_PET_SYSTEM)
bool CPythonNetworkStream::RecvGrowthPetPacket()
{
	TPacketGCGrowthPet kGrowthPetPacket;
	if (!Recv(sizeof(TPacketGCGrowthPet), &kGrowthPetPacket))
	{
		Tracef("GrowthPetPacket Error SubHeader %u\n", kGrowthPetPacket.bSubHeader);
		return false;
	}

	int iPacketSize = int(kGrowthPetPacket.wSize) - sizeof(TPacketGCGrowthPet);

	switch (kGrowthPetPacket.bSubHeader)
	{
	case GROWTHPET_SUBHEADER_GC_WINDOW:
	{
		if (iPacketSize > 0)
		{
			TSubPacketCGGrowthPetWindowType kSubPacket;
			assert(iPacketSize % sizeof(TSubPacketCGGrowthPetWindowType) == 0 && "GROWTHPET_SUBHEADER_GC_WINDOW");
			if (!Recv(sizeof(TSubPacketCGGrowthPetWindowType), &kSubPacket))
				return false;

			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "SetPetWindowType", Py_BuildValue("(i)", kSubPacket.bPetWindowType));
		}
		else
			TraceError(" RecvGrowthPetPacket Error 0x04100%u0F", kGrowthPetPacket.bSubHeader);

		break;
	}
	}

	return true;
}

// Send ----------------------------------------
bool CPythonNetworkStream::SendPetWindowType(uint8_t pet_window_type)
{
	TPacketCGGrowthPet kPacket;
	kPacket.wSize = sizeof(TPacketCGGrowthPet) + sizeof(TSubPacketCGGrowthPetWindowType);
	kPacket.bSubHeader = GROWTHPET_SUBHEADER_CG_WINDOW_TYPE;

	TSubPacketCGGrowthPetWindowType kSubPacket;
	kSubPacket.bPetWindowType = pet_window_type;

	if (!Send(sizeof(TPacketCGGrowthPet), &kPacket))
		return false;

	if (!Send(sizeof(TSubPacketCGGrowthPetWindowType), &kSubPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendPetHatchingWindowPacket(bool bisOpenPetHatchingWindow)
{
	TPacketCGGrowthPet kPacket;
	kPacket.wSize = sizeof(TPacketCGGrowthPet) + sizeof(TSubPacketCGGrowthPetHatchWindow);
	kPacket.bSubHeader = GROWTHPET_SUBHEADER_CG_HATCHING_WINDOW;

	TSubPacketCGGrowthPetHatchWindow kSubPacket;
	kSubPacket.isOpen = bisOpenPetHatchingWindow;

	if (!Send(sizeof(TPacketCGGrowthPet), &kPacket))
		return false;

	if (!Send(sizeof(TSubPacketCGGrowthPetHatchWindow), &kSubPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendPetHatchingPacket(char* sGrowthPetName, uint8_t bPos)
{
	TPacketCGGrowthPetHatching pPacket;

	pPacket.bHeader = HEADER_CG_GROWTH_PET_HATCHING;
	pPacket.bPos = bPos;

	strncpy(pPacket.sGrowthPetName, sGrowthPetName, CItemData::PET_NAME_MAX_SIZE);
	pPacket.sGrowthPetName[CItemData::PET_NAME_MAX_SIZE] = '\0';

	if (!Send(sizeof(pPacket), &pPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendPetLearnSkillPacket(uint8_t bSkillBookSlotIndex, uint8_t bSkillBookInvenIndex)
{
	TPacketCGGrowthPetLearnSkill pPacket;

	pPacket.bHeader = HEADER_CG_GROWTH_PET_LEARN_SKILL;

	pPacket.bSkillBookSlotIndex = bSkillBookSlotIndex;
	pPacket.bSkillBookInvenIndex = bSkillBookInvenIndex;

	if (!Send(sizeof(pPacket), &pPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendPetSkillUpgradePacket(uint8_t bslotPos, uint8_t bslotIndex)
{
	TPacketCGGrowthPetSkillUpgrade pPacket;

	pPacket.bHeader = HEADER_CG_GROWTH_PET_SKILL_UPGRADE;

	pPacket.bslotPos = bslotPos;
	pPacket.bslotIndex = bslotIndex;

	if (!Send(sizeof(pPacket), &pPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendPetSkillUpgradeRequestPacket(uint8_t bslotPos, uint8_t bslotIndex)
{
	TPacketCGGrowthPetSkillUpgradeRequest pPacket;

	pPacket.bHeader = HEADER_CG_GROWTH_PET_SKILL_UPGRADE_REQUEST;

	pPacket.bslotPos = bslotPos;
	pPacket.bslotIndex = bslotIndex;

	if (!Send(sizeof(pPacket), &pPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendPetFeedPacket(uint8_t feedIndex, PyObject* poFeedItemsList, PyObject* poFeedItemsCount)
{
	__int16 iFeedItemsCubePos[9];
	for (signed int i = 0; i < 9; ++i)
		iFeedItemsCubePos[i] = -1;

	TPacketCGGrowthPetFeedRequest pPacket;

	pPacket.bHeader = HEADER_CG_GROWTH_PET_FEED_REQUEST;
	pPacket.bIndex = feedIndex;

	int iPetFeedTotalItems = PyList_Size(poFeedItemsList);
	if (iPetFeedTotalItems <= 0)
		return false;

	pPacket.iFeedItemsCount = iPetFeedTotalItems;

	for (int j = 0; j < iPetFeedTotalItems; ++j)
	{
		// Item Inventory Slot Pos
		PyObject* poFeedItemSlotPos = PyList_GetItem(poFeedItemsList, j);
		int iItemSlotPos = PyInt_AsLong(poFeedItemSlotPos);
		if (iItemSlotPos == -1)
			return false;

		// Item Count
		PyObject* poFeedItemCount = PyList_GetItem(poFeedItemsCount, j);
		int iFeedItemCount = PyInt_AsLong(poFeedItemCount);
		if (!iFeedItemCount)
			return false;

		iFeedItemsCubePos[j] = iItemSlotPos;

		// Set to Packet
		pPacket.iFeedItemsCubeSlot[j] = iItemSlotPos;
	}

	if (!Send(sizeof(pPacket), &pPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendPetDeleteSkill(uint8_t bSkillBookDelSlotIndex, uint8_t bSkillBookDelInvenIndex)
{
	TPacketCGGrowthPetDeleteSkill pPacket;

	pPacket.bHeader = HEADER_CG_GROWTH_PET_DELETE_SKILL;
	pPacket.bSkillBookDelSlotIndex = bSkillBookDelSlotIndex;
	pPacket.bSkillBookDelInvenIndex = bSkillBookDelInvenIndex;

	if (!Send(sizeof(pPacket), &pPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendPetDeleteAllSkill(uint8_t bPetSkillAllDelBookIndex)
{
	TPacketCGGrowthPetDeleteAllSkill pPacket;

	pPacket.bHeader = HEADER_CG_GROWTH_PET_ALL_DEL_SKILL;
	pPacket.bPetSkillAllDelBookIndex = bPetSkillAllDelBookIndex;

	if (!Send(sizeof(pPacket), &pPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendPetNameChange(char* sPetName, uint8_t bItemWindowType, uint16_t bItemWindowCell, uint8_t bPetWindowType, uint16_t bPetWindowCell)
{
	TPacketCGGrowthPetNameChange pPacket;

	pPacket.bHeader = HEADER_CG_GROWTH_PET_NAME_CHANGE;

	strncpy(pPacket.sPetName, sPetName, CItemData::PET_NAME_MAX_SIZE);
	pPacket.sPetName[CItemData::PET_NAME_MAX_SIZE] = '\0';

	pPacket.bItemWindowType = bItemWindowType;
	pPacket.bItemWindowCell = bItemWindowCell;
	pPacket.bPetWindowType = bPetWindowType;
	pPacket.bPetWindowCell = bPetWindowCell;

	if (!Send(sizeof(pPacket), &pPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendPetAttrDetermine()
{
	TPacketCGGrowthPetAttrDetermine pPacket;

	pPacket.bHeader = HEADER_CG_GROWTH_PET_ATTR_DETERMINE;

	if (!Send(sizeof(pPacket), &pPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendChangePetPacket(uint8_t bSkillBookDebPetSlotIndexlSlotIndex, uint8_t bMaterialSlotIndex)
{
	TPacketCGGrowthPetAttrChange pPacket;

	pPacket.bHeader = HEADER_CG_GROWTH_PET_ATTR_CHANGE;
	pPacket.bPetSlotIndex = bSkillBookDebPetSlotIndexlSlotIndex;
	pPacket.bMaterialSlotIndex = bMaterialSlotIndex;

	if (!Send(sizeof(pPacket), &pPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendPetRevive(TItemPos upBringingPos, const std::vector<std::pair<uint16_t, uint16_t>>& itemVec)
{
	TPacketCGGrowthPetReviveRequest packet;
	packet.bHeader = HEADER_CG_GROWTH_PET_REVIVE_REQUEST;
	packet.upBringingPos = upBringingPos;
	memset(packet.pos, 0, sizeof(packet.pos));
	memset(packet.count, 0, sizeof(packet.count));

	for (int i = 0; i < itemVec.size(); i++)
	{
		packet.pos[i] = itemVec.at(i).first;
		packet.count[i] = itemVec.at(i).second;
	}

	if (!Send(sizeof(packet), &packet))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::RecvGrowthPetInfoPacket()
{
	TPacketGCGrowthPetInfo packet;
	if (!Recv(sizeof(TPacketGCGrowthPetInfo), &packet))
	{
		Tracef("GrowthPetInfo Packet Error\n");
		return false;
	}

	CPythonPlayer::Instance().SetActivePetItemID(0);
	CPythonPlayer::Instance().SetActivePetItemVnum(0);

	packet.wSize -= sizeof(packet);
	while (packet.wSize > 0)
	{
		TGrowthPetInfo kGrowthPetInfo;
		if (!Recv(sizeof(kGrowthPetInfo), &kGrowthPetInfo))
			return false;

		TGrowthPetInfo petInfo = {};
		petInfo.pet_id = kGrowthPetInfo.pet_id;
		petInfo.pet_vnum = kGrowthPetInfo.pet_vnum;
		petInfo.pet_level = kGrowthPetInfo.pet_level;
		petInfo.evol_level = kGrowthPetInfo.evol_level;
		petInfo.pet_birthday = kGrowthPetInfo.pet_birthday;
		strncpy(petInfo.pet_nick, kGrowthPetInfo.pet_nick, sizeof(petInfo.pet_nick));
		petInfo.pet_hp = kGrowthPetInfo.pet_hp;
		petInfo.pet_def = kGrowthPetInfo.pet_def;
		petInfo.pet_sp = kGrowthPetInfo.pet_sp;
		petInfo.exp_monster = kGrowthPetInfo.exp_monster;
		petInfo.next_exp_monster = kGrowthPetInfo.next_exp_monster;
		petInfo.exp_item = kGrowthPetInfo.exp_item;
		petInfo.next_exp_item = kGrowthPetInfo.next_exp_item;

		petInfo.pet_end_time = kGrowthPetInfo.pet_end_time;
		petInfo.pet_max_time = kGrowthPetInfo.pet_max_time;

		petInfo.skill_count = kGrowthPetInfo.skill_count;

		for (int i = 0; i < 3; i++)
		{
			petInfo.skill_vnum[i] = kGrowthPetInfo.skill_vnum[i];
			petInfo.skill_level[i] = kGrowthPetInfo.skill_level[i];
			petInfo.skill_spec[i] = kGrowthPetInfo.skill_spec[i];
			petInfo.skill_cool[i] = kGrowthPetInfo.skill_cool[i];

			petInfo.next_skill_formula1[i] = kGrowthPetInfo.skill_formula1[i];
			petInfo.next_skill_formula1[i] = kGrowthPetInfo.next_skill_formula1[i];

			petInfo.skill_formula2[i] = kGrowthPetInfo.skill_formula2[i];
			petInfo.next_skill_formula2[i] = kGrowthPetInfo.next_skill_formula2[i];
		}

		if (kGrowthPetInfo.is_summoned)
		{
			CPythonPlayer::Instance().SetActivePetItemID(kGrowthPetInfo.pet_id);
			CPythonPlayer::Instance().SetActivePetItemVnum(kGrowthPetInfo.pet_vnum);

			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "PetFlashEvent", Py_BuildValue("(i)",
				kGrowthPetInfo.flash_event));

			const uint8_t evolInfo_index = kGrowthPetInfo.evol_level - 1;
			uint8_t evolInfo_value = 0;
			switch (evolInfo_index)
			{
			case 0:
				evolInfo_value = 40; // level
				break;
			case 1:
				evolInfo_value = 80; // level
				break;
			case 2:
				evolInfo_value = 30; // days for evolve
				break;
			default:
				break;
			}

			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "PetEvolInfo", Py_BuildValue("(ii)", evolInfo_index, evolInfo_value));
		}

		CPythonPlayer::Instance().SetPetInfo(petInfo);

		packet.wSize -= sizeof(kGrowthPetInfo);
	}

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshInventory", Py_BuildValue("()"));
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshStatus", Py_BuildValue("()"));

	return true;
}

bool CPythonNetworkStream::RecvGrowthPetHatching()
{
	TPacketGCGrowthPetHatching sPacket;
	if (!Recv(sizeof(sPacket), &sPacket))
		return false;

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "PetHatchingWindowCommand", Py_BuildValue("(iii)", sPacket.bResult, INVENTORY, sPacket.bPos));

	return true;
}

bool CPythonNetworkStream::RecvGrowthPetSkillUpgradeRequest()
{
	TPacketGCGrowthPetSkillUpgradeRequest sPacket;
	if (!Recv(sizeof(sPacket), &sPacket))
		return false;

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "PetSkillUpgradeDlgOpen", Py_BuildValue("(iii)", sPacket.bSkillSlot, sPacket.bSkillIndex, sPacket.iPrice));

	return true;
}

bool CPythonNetworkStream::RecvGrowthPetFeedItemResult()
{
	TPacketGCGrowthPetFeedResult sPacket;
	if (!Recv(sizeof(sPacket), &sPacket))
		return false;

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "PetFeedReuslt", Py_BuildValue("(i)", sPacket.bResult));

	return true;
}

bool CPythonNetworkStream::RecvGrowthPetNameChangeResult()
{
	TPacketGCGrowthPetNameChangeResult sPacket;
	if (!Recv(sizeof(sPacket), &sPacket))
		return false;

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "PetNameChangeWindowCommand", Py_BuildValue("(iiiii)", sPacket.bResult, 0, 0, 0, 0));

	return true;
}

bool CPythonNetworkStream::RecvGrowthPetAttrDetermineResult()
{
	TPacketGCGrowthPetAttrDetermineResult sPacket;
	if (!Recv(sizeof(sPacket), &sPacket))
		return false;

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "PetAttrDetermineResult", Py_BuildValue("(i)", sPacket.bResult));

	return true;
}

bool CPythonNetworkStream::RecvGrowthPetAttrChangeResult()
{
	TPacketGCGrowthPetAttrChangeResult sPacket;
	if (!Recv(sizeof(sPacket), &sPacket))
		return false;

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "PetAttrChangeResult", Py_BuildValue("(i)", sPacket.bResult));

	return true;
}

bool CPythonNetworkStream::RecvGrowthPetReviveItemResult()
{
	TPacketGCGrowthPetReviveResult sPacket;
	if (!Recv(sizeof(sPacket), &sPacket))
		return false;

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "PetReviveResult", Py_BuildValue("(i)", sPacket.bResult));

	return true;
}
#endif

bool CPythonNetworkStream::SendDragonSoulRefinePacket(BYTE bRefineType, TItemPos* pos)
{
	TPacketCGDragonSoulRefine pk;
	pk.header = HEADER_CG_DRAGON_SOUL_REFINE;
	pk.bSubType = bRefineType;
	memcpy(pk.ItemGrid, pos, sizeof(TItemPos) * DS_REFINE_WINDOW_MAX_NUM);
	if (!Send(sizeof(pk), &pk))
	{
		return false;
	}
	return true;
}

#if defined(ENABLE_MOVE_COSTUME_ATTR)
bool CPythonNetworkStream::SendItemCombinationPacket(TItemPos slotMedium, TItemPos slotBase, TItemPos slotMaterial)
{
	if (!__CanActMainInstance())
		return true;

	TMoveCostumeAttr moveCostume;
	moveCostume.header = HEADER_CG_MOVE_COSTUME_ATTR;
	moveCostume.slotMedium = slotMedium;
	moveCostume.slotBase = slotBase;
	moveCostume.slotMaterial = slotMaterial;

	if (!Send(sizeof(moveCostume), &moveCostume))
		return false;

	return SendSequence();
}
#endif


#if defined(ENABLE_SKILLBOOK_COMB_SYSTEM)
bool CPythonNetworkStream::SendSkillBookCombinationPacket(TItemPos* pPos, BYTE bAction)
{
	TPacketCGSkillBookCombination SkillBookCombCGPacket;
	SkillBookCombCGPacket.bHeader = HEADER_CG_SKILLBOOK_COMB;
	SkillBookCombCGPacket.bAction = bAction;
	memcpy(SkillBookCombCGPacket.CombItemGrid, pPos, sizeof(TItemPos) * SKILLBOOK_COMB_SLOT_MAX);

	if (!Send(sizeof(SkillBookCombCGPacket), &SkillBookCombCGPacket))
		return false;

	return true;
}
#endif

#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
bool CPythonNetworkStream::RecvAccePacket(bool bReturn)
{
	TPacketAcce sPacket;
	if (!Recv(sizeof(sPacket), &sPacket))
		return bReturn;

	bReturn = true;
	switch (sPacket.subheader)
	{
	case ACCE_SUBHEADER_GC_OPEN:
	{
		CPythonAcce::Instance().Clear();
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "ActAcce", Py_BuildValue("(ib)", 1, sPacket.bWindow));
	}
	break;
	case ACCE_SUBHEADER_GC_CLOSE:
	{
		CPythonAcce::Instance().Clear();
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "ActAcce", Py_BuildValue("(ib)", 2, sPacket.bWindow));
	}
	break;
	case ACCE_SUBHEADER_GC_ADDED:
	{
		CPythonAcce::Instance().AddMaterial(sPacket.dwPrice, sPacket.bPos, sPacket.tPos);
		if (sPacket.bPos == 1)
		{
			CPythonAcce::Instance().AddResult(sPacket.dwItemVnum, sPacket.dwMinAbs, sPacket.dwMaxAbs);
			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "AlertAcce", Py_BuildValue("(b)", sPacket.bWindow));
		}

		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "ActAcce", Py_BuildValue("(ib)", 3, sPacket.bWindow));
	}
	break;
	case ACCE_SUBHEADER_GC_REMOVED:
	{
		CPythonAcce::Instance().RemoveMaterial(sPacket.dwPrice, sPacket.bPos);
		if (sPacket.bPos == 0)
			CPythonAcce::Instance().RemoveMaterial(sPacket.dwPrice, 1);

		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "ActAcce", Py_BuildValue("(ib)", 4, sPacket.bWindow));
	}
	break;
	case ACCE_SUBHEADER_CG_REFINED:
	{
		if (sPacket.dwMaxAbs == 0)
			CPythonAcce::Instance().RemoveMaterial(sPacket.dwPrice, 1);
		else
		{
			CPythonAcce::Instance().RemoveMaterial(sPacket.dwPrice, 0);
			CPythonAcce::Instance().RemoveMaterial(sPacket.dwPrice, 1);
		}

		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "ActAcce", Py_BuildValue("(ib)", 4, sPacket.bWindow));
	}
	break;
	default:
		TraceError("CPythonNetworkStream::RecvAccePacket: unknown subheader %d\n.", sPacket.subheader);
		break;
	}

	return bReturn;
}

bool CPythonNetworkStream::SendAcceClosePacket()
{
	if (!__CanActMainInstance())
		return true;

	TItemPos tPos;
	tPos.window_type = INVENTORY;
	tPos.cell = 0;

	TPacketAcce sPacket;
	sPacket.header = HEADER_CG_ACCE;
	sPacket.subheader = ACCE_SUBHEADER_CG_CLOSE;
	sPacket.dwPrice = 0;
	sPacket.bPos = 0;
	sPacket.tPos = tPos;
	sPacket.dwItemVnum = 0;
	sPacket.dwMinAbs = 0;
	sPacket.dwMaxAbs = 0;
	if (!Send(sizeof(sPacket), &sPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendAcceAddPacket(TItemPos tPos, BYTE bPos)
{
	if (!__CanActMainInstance())
		return true;

	TPacketAcce sPacket;
	sPacket.header = HEADER_CG_ACCE;
	sPacket.subheader = ACCE_SUBHEADER_CG_ADD;
	sPacket.dwPrice = 0;
	sPacket.bPos = bPos;
	sPacket.tPos = tPos;
	sPacket.dwItemVnum = 0;
	sPacket.dwMinAbs = 0;
	sPacket.dwMaxAbs = 0;
	if (!Send(sizeof(sPacket), &sPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendAcceRemovePacket(BYTE bPos)
{
	if (!__CanActMainInstance())
		return true;

	TItemPos tPos;
	tPos.window_type = INVENTORY;
	tPos.cell = 0;

	TPacketAcce sPacket;
	sPacket.header = HEADER_CG_ACCE;
	sPacket.subheader = ACCE_SUBHEADER_CG_REMOVE;
	sPacket.dwPrice = 0;
	sPacket.bPos = bPos;
	sPacket.tPos = tPos;
	sPacket.dwItemVnum = 0;
	sPacket.dwMinAbs = 0;
	sPacket.dwMaxAbs = 0;
	if (!Send(sizeof(sPacket), &sPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendAcceRefinePacket()
{
	if (!__CanActMainInstance())
		return true;

	TItemPos tPos;
	tPos.window_type = INVENTORY;
	tPos.cell = 0;

	TPacketAcce sPacket;
	sPacket.header = HEADER_CG_ACCE;
	sPacket.subheader = ACCE_SUBHEADER_CG_REFINE;
	sPacket.dwPrice = 0;
	sPacket.bPos = 0;
	sPacket.tPos = tPos;
	sPacket.dwItemVnum = 0;
	sPacket.dwMinAbs = 0;
	sPacket.dwMaxAbs = 0;
	if (!Send(sizeof(sPacket), &sPacket))
		return false;

	return SendSequence();
}
#endif


#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
#define ChangeLookPacket(x) TPacketCGChangeLook Packet(static_cast<std::underlying_type_t<EPacketCGChangeLookSubHeader>>(EPacketCGChangeLookSubHeader::x))

bool CPythonNetworkStream::SendChangeLookCheckInPacket(const TItemPos& c_rItemPos, const BYTE c_bSlotIndex)
{
	ChangeLookPacket(ITEM_CHECK_IN);
	Packet.bSlotIndex = c_bSlotIndex;
	Packet.ItemPos = c_rItemPos;
	if (!Send(sizeof(Packet), &Packet))
	{
		Tracef("CPythonNetworkStream::SendChangeLookCheckInPacket Error\n");
		return false;
	}
	return SendSequence();
}

bool CPythonNetworkStream::SendChangeLookCheckOutPacket(const BYTE c_bSlotIndex)
{
	ChangeLookPacket(ITEM_CHECK_OUT);
	Packet.bSlotIndex = c_bSlotIndex;
	if (!Send(sizeof(Packet), &Packet))
	{
		Tracef("CPythonNetworkStream::SendChangeLookCheckOutPacket Error\n");
		return false;
	}
	return SendSequence();
}

bool CPythonNetworkStream::SendChangeLookCheckInFreeYangItemPacket(const TItemPos& c_rItemPos)
{
	ChangeLookPacket(FREE_ITEM_CHECK_IN);
	Packet.ItemPos = c_rItemPos;
	if (!Send(sizeof(Packet), &Packet))
	{
		Tracef("CPythonNetworkStream::SendChangeLookCheckInFreeYangItemPacket Error\n");
		return false;
	}
	return SendSequence();
}

bool CPythonNetworkStream::SendChangeLookCheckOutFreeYangItemPacket()
{
	ChangeLookPacket(FREE_ITEM_CHECK_OUT);
	if (!Send(sizeof(Packet), &Packet))
	{
		Tracef("CPythonNetworkStream::SendChangeLookCheckOutFreeYangItemPacket Error\n");
		return false;
	}
	return SendSequence();
}

bool CPythonNetworkStream::SendChangeLookAcceptPacket()
{
	ChangeLookPacket(ACCEPT);
	if (!Send(sizeof(Packet), &Packet))
	{
		Tracef("CPythonNetworkStream::SendChangeLookAcceptPacket Error\n");
		return false;
	}
	return SendSequence();
}

bool CPythonNetworkStream::SendChangeLookCancelPacket()
{
	ChangeLookPacket(CANCEL);
	if (!Send(sizeof(Packet), &Packet))
	{
		Tracef("CPythonNetworkStream::SendChangeLookCancelPacket Error\n");
		return false;
	}
	return SendSequence();
}

bool CPythonNetworkStream::RecvChangeLookItemSetPacket()
{
	TPacketGCChangeLookSet kItemSet;
	if (!Recv(sizeof(kItemSet), &kItemSet))
		return false;

	if (kItemSet.bSlotIndex >= static_cast<BYTE>(EChangeLookSlots::CHANGE_LOOK_SLOT_MAX))
		return true;

	CPythonPlayer::Instance().SetChangeLookItemData(kItemSet);
	__RefreshInventoryWindow();

	return true;
}

bool CPythonNetworkStream::RecvChangeLookItemDelPacket()
{
	TPacketGCChangeLookDel kItemDel;
	if (!Recv(sizeof(kItemDel), &kItemDel))
		return false;

	CPythonPlayer::Instance().DelChangeLookItemData(kItemDel.bSlotIndex, true);
	__RefreshInventoryWindow();

	return true;
}

bool CPythonNetworkStream::RecvChangeLookFreeItemSetPacket()
{
	TPacketGCChangeLookSet kItemSet;
	if (!Recv(sizeof(kItemSet), &kItemSet))
		return false;

	CPythonPlayer::Instance().SetChangeLookFreeItemData(kItemSet);
	__RefreshInventoryWindow();

	return true;
}

bool CPythonNetworkStream::RecvChangeLookFreeItemDelPacket()
{
	TPacketGCChangeLookDel kItemDel;
	if (!Recv(sizeof(kItemDel), &kItemDel))
		return false;

	CPythonPlayer::Instance().DelChangeLookFreeItemData(true);
	__RefreshInventoryWindow();

	return true;
}
#endif

#if defined(ENABLE_AURA_COSTUME_SYSTEM)
bool CPythonNetworkStream::RecvAuraPacket()
{
	TPacketGCAura kAuraPacket;
	if (!Recv(sizeof(TPacketGCAura), &kAuraPacket))
	{
		Tracef("Aura Packet Error SubHeader %u\n", kAuraPacket.bSubHeader);
		return false;
	}

	int iPacketSize = int(kAuraPacket.wSize) - sizeof(TPacketGCAura);

	switch (kAuraPacket.bSubHeader)
	{
	case AURA_SUBHEADER_GC_OPEN:
	case AURA_SUBHEADER_GC_CLOSE:
	{
		if (iPacketSize > 0)
		{
			TSubPacketGCAuraOpenClose kSubPacket;
			assert(iPacketSize % sizeof(TSubPacketGCAuraOpenClose) == 0 && "AURA_SUBHEADER_GC_OPENCLOSE");
			if (!Recv(sizeof(TSubPacketGCAuraOpenClose), &kSubPacket))
				return false;

			if (kAuraPacket.bSubHeader == AURA_SUBHEADER_GC_OPEN)
				PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "AuraWindowOpen", Py_BuildValue("(i)", kSubPacket.bAuraWindowType));

			else if (kAuraPacket.bSubHeader == AURA_SUBHEADER_GC_CLOSE)
			{
				PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "AuraWindowClose", Py_BuildValue("()"));
				CPythonPlayer::instance().DelAuraItemData(AURA_SLOT_MAIN);
				CPythonPlayer::instance().DelAuraItemData(AURA_SLOT_SUB);
				CPythonPlayer::instance().DelAuraItemData(AURA_SLOT_RESULT);
			}

			CPythonPlayer::instance().SetAuraRefineWindowOpen(kSubPacket.bAuraWindowType);
		}
		else
			TraceError(" RecvAuraPacket Error 0x04100%u0F", kAuraPacket.bSubHeader);

		break;
	}
	case AURA_SUBHEADER_GC_SET_ITEM:
	{
		if (iPacketSize > 0)
		{
			TSubPacketGCAuraSetItem kSubPacket;
			assert(iPacketSize % sizeof(TSubPacketGCAuraSetItem) == 0 && "AURA_SUBHEADER_GC_SET_ITEM");
			if (!Recv(sizeof(TSubPacketGCAuraSetItem), &kSubPacket))
				return false;

			TItemData kItemData;
			kItemData.vnum = kSubPacket.pItem.vnum;
			kItemData.count = kSubPacket.pItem.count;
			for (int iSocket = 0; iSocket < ITEM_SOCKET_SLOT_MAX_NUM; ++iSocket)
				kItemData.alSockets[iSocket] = kSubPacket.pItem.alSockets[iSocket];
#if defined(ENABLE_APPLY_RANDOM)
			for (int iApply = 0; iApply < ITEM_APPLY_RANDOM_SLOT_MAX_NUM; ++iApply)
				kItemData.aApplyRandom[iApply] = kSubPacket.pItem.aApplyRandom[iApply];
#endif
#if defined(ENABLE_ITEM_VALUE10)
			for (int iMinMaxApply = 0; iMinMaxApply < ITEM_MIN_MAX_VALUE_MAX_NUM; ++iMinMaxApply)
				kItemData.alMinMaxValue[iMinMaxApply] = kSubPacket.pItem.alMinMaxValue[iMinMaxApply];
#endif
			for (int iAttr = 0; iAttr < ITEM_ATTRIBUTE_SLOT_MAX_NUM; ++iAttr)
				kItemData.aAttr[iAttr] = kSubPacket.pItem.aAttr[iAttr];

			if (kSubPacket.Cell.IsValidCell() && !kSubPacket.Cell.IsEquipCell())
				CPythonPlayer::instance().SetActivatedAuraSlot(BYTE(kSubPacket.AuraCell.cell), kSubPacket.Cell);

			CPythonPlayer::instance().SetAuraItemData(BYTE(kSubPacket.AuraCell.cell), kItemData);
		}
		else
			TraceError(" RecvAuraPacket Error 0x040%uBABE", kAuraPacket.bSubHeader);

		break;
	}
	case AURA_SUBHEADER_GC_CLEAR_SLOT:
	{
		if (iPacketSize > 0)
		{
			TSubPacketGCAuraClearSlot kSubPacket;
			assert(iPacketSize % sizeof(TSubPacketGCAuraClearSlot) == 0 && "AURA_SUBHEADER_GC_CLEAR_SLOT");
			if (!Recv(sizeof(TSubPacketGCAuraClearSlot), &kSubPacket))
				return false;

			CPythonPlayer::instance().DelAuraItemData(kSubPacket.bAuraSlotPos);
		}
		else
			TraceError(" RecvAuraPacket Error 0x04FF0%uAA", kAuraPacket.bSubHeader);

		break;
	}
	case AURA_SUBHEADER_GC_CLEAR_ALL:
	{
		CPythonPlayer::instance().DelAuraItemData(AURA_SLOT_MAIN);
		CPythonPlayer::instance().DelAuraItemData(AURA_SLOT_SUB);
		CPythonPlayer::instance().DelAuraItemData(AURA_SLOT_RESULT);
		break;
	}
	case AURA_SUBHEADER_GC_CLEAR_RIGHT:
	{
		if (iPacketSize == 0)
			CPythonPlayer::instance().DelAuraItemData(AURA_SLOT_SUB);
		else
			TraceError("invalid packet size %d", iPacketSize);
		break;
	}
	case AURA_SUBHEADER_GC_REFINE_INFO:
	{
		if (iPacketSize > 0)
		{
			for (size_t i = 0; iPacketSize > 0; ++i)
			{
				assert(iPacketSize % sizeof(TSubPacketGCAuraRefineInfo) == 0 && "AURA_SUBHEADER_GC_REFINE_INFO");
				TSubPacketGCAuraRefineInfo kSubPacket;
				if (!Recv(sizeof(TSubPacketGCAuraRefineInfo), &kSubPacket))
					return false;

				CPythonPlayer::instance().SetAuraRefineInfo(kSubPacket.bAuraRefineInfoType, kSubPacket.bAuraRefineInfoLevel, kSubPacket.bAuraRefineInfoExpPercent);
				iPacketSize -= sizeof(TSubPacketGCAuraRefineInfo);
			}

		}
		else
			TraceError(" RecvAuraPacket Error 0x04000%FF", kAuraPacket.bSubHeader);

		break;
	}
	}

	__RefreshInventoryWindow();
	return true;
}

bool CPythonNetworkStream::SendAuraRefineCheckIn(TItemPos InventoryCell, TItemPos AuraCell, BYTE byAuraRefineWindowType)
{
	__PlayInventoryItemDropSound(InventoryCell);

	TPacketCGAura kAuraPacket;
	kAuraPacket.wSize = sizeof(TPacketCGAura) + sizeof(TSubPacketCGAuraRefineCheckIn);
	kAuraPacket.bSubHeader = AURA_SUBHEADER_CG_REFINE_CHECKIN;

	TSubPacketCGAuraRefineCheckIn kAuraSubPacket;
	kAuraSubPacket.ItemCell = InventoryCell;
	kAuraSubPacket.AuraCell = AuraCell;
	kAuraSubPacket.byAuraRefineWindowType = byAuraRefineWindowType;

	if (!Send(sizeof(TPacketCGAura), &kAuraPacket))
		return false;

	if (!Send(sizeof(TSubPacketCGAuraRefineCheckIn), &kAuraSubPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendAuraRefineCheckOut(TItemPos AuraCell, BYTE byAuraRefineWindowType)
{
	TPacketCGAura kAuraPacket;
	kAuraPacket.wSize = sizeof(TPacketCGAura) + sizeof(TSubPacketCGAuraRefineCheckOut);
	kAuraPacket.bSubHeader = AURA_SUBHEADER_CG_REFINE_CHECKOUT;

	TSubPacketCGAuraRefineCheckOut kAuraSubPacket;
	kAuraSubPacket.AuraCell = AuraCell;
	kAuraSubPacket.byAuraRefineWindowType = byAuraRefineWindowType;

	if (!Send(sizeof(TPacketCGAura), &kAuraPacket))
		return false;

	if (!Send(sizeof(TSubPacketCGAuraRefineCheckOut), &kAuraSubPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendAuraRefineAccept(BYTE byAuraRefineWindowType)
{
	TPacketCGAura kAuraPacket;
	kAuraPacket.wSize = sizeof(TPacketCGAura) + sizeof(TSubPacketCGAuraRefineAccept);
	kAuraPacket.bSubHeader = AURA_SUBHEADER_CG_REFINE_ACCEPT;

	TSubPacketCGAuraRefineAccept kAuraSubPacket;
	kAuraSubPacket.byAuraRefineWindowType = byAuraRefineWindowType;

	if (!Send(sizeof(TPacketCGAura), &kAuraPacket))
		return false;

	if (!Send(sizeof(TSubPacketCGAuraRefineAccept), &kAuraSubPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendAuraRefineCancel()
{
	TPacketCGAura kAuraPacket;
	kAuraPacket.wSize = sizeof(TPacketCGAura);
	kAuraPacket.bSubHeader = AURA_SUBHEADER_CG_REFINE_CANCEL;

	if (!Send(sizeof(TPacketCGAura), &kAuraPacket))
		return false;

	return SendSequence();
}
#endif


bool CPythonNetworkStream::SendChangeLanguagePacket(BYTE bLanguage)
{
	if (!__CanActMainInstance())
		return true;

	if (m_bLanguageSet != FALSE)
		return true;

	TPacketChangeLanguage packet;
	packet.bHeader = HEADER_CG_CHANGE_LANGUAGE;
	packet.bLanguage = bLanguage;

	m_bLanguageSet = TRUE;

	if (!Send(sizeof(packet), &packet))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::RecvRequestChangeLanguage()
{
	TPacketChangeLanguage packet;
	if (!Recv(sizeof(packet), &packet))
		return false;

	CPythonCharacterManager& rkChrMgr = CPythonCharacterManager::Instance();
	CInstanceBase* pkInstMain = rkChrMgr.GetMainInstancePtr();

	if (!pkInstMain)
	{
		TraceError("CPythonNetworkStream::RecvRequestChangeLanguage - MainCharacter is NULL");
		return false;
	}

	pkInstMain->SetLanguage(packet.bLanguage);
	pkInstMain->Update();

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_RequestChangeLanguage", Py_BuildValue("(i)", packet.bLanguage));

	return true;
}

bool CPythonNetworkStream::SendWhisperDetails(const char* name)
{
	TPacketCGWhisperDetails packet;
	packet.header = HEADER_CG_WHISPER_DETAILS;
	strncpy(packet.name, name, sizeof(packet.name) - 1);
	if (!Send(sizeof(packet), &packet))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::RecvWhisperDetails()
{
	TPacketGCWhisperDetails packet;
	if (!Recv(sizeof(packet), &packet))
		return false;

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_RecieveWhisperDetails", Py_BuildValue("(si)", packet.name, packet.bLanguage));
	return true;
}

#if defined(ENABLE_MAILBOX)
bool CPythonNetworkStream::RecvMailboxProcess()
{
	TPacketMailboxProcess p;

	if (!Recv(sizeof(p), &p))
		return false;

	switch (p.bSubHeader)
	{
	case CPythonMailBox::EMAILBOX_GC::MAILBOX_GC_CLOSE:
		CPythonMailBox::Instance().Destroy();
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "MailBoxProcess", Py_BuildValue("(ii)", p.bSubHeader, p.bArg1));
		break;
	case CPythonMailBox::EMAILBOX_GC::MAILBOX_GC_OPEN:
	case CPythonMailBox::EMAILBOX_GC::MAILBOX_GC_POST_WRITE_CONFIRM:
	case CPythonMailBox::EMAILBOX_GC::MAILBOX_GC_POST_WRITE:
	case CPythonMailBox::EMAILBOX_GC::MAILBOX_GC_POST_ALL_DELETE:
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "MailBoxProcess", Py_BuildValue("(ii)", p.bSubHeader, p.bArg1));
		break;
	case CPythonMailBox::EMAILBOX_GC::MAILBOX_GC_ADD_DATA:
	case CPythonMailBox::EMAILBOX_GC::MAILBOX_GC_POST_DELETE:
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "MailBoxProcess", Py_BuildValue("(i(ii))", p.bSubHeader, p.bArg1, p.bArg2));
		break;
	case CPythonMailBox::EMAILBOX_GC::MAILBOX_GC_POST_GET_ITEMS:
		CPythonMailBox::Instance().ResetAddData(p.bArg1);
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "MailBoxProcess", Py_BuildValue("(i(ii))", p.bSubHeader, p.bArg1, p.bArg2));
		break;
	default:
		TraceError("CPythonNetworkStream::RecvMailboxProcess: Unknown subheader: %d\n", p.bSubHeader);
		break;
	}

	return true;
}

bool CPythonNetworkStream::RecvMailbox()
{
	TPacketGCMailBox p;
	if (!Recv(sizeof(p), &p))
		return false;

	CPythonMailBox::Instance().Destroy();
	
	unsigned int iPacketSize = (p.wSize - sizeof(TPacketGCMailBox));
	for (; iPacketSize > 0; iPacketSize -= sizeof(TPacketGCMailBoxMessage))
	{
		TPacketGCMailBoxMessage Message;
		if (!Recv(sizeof(Message), &Message))
			return false;

		CPythonMailBox::Instance().AddMail(new CPythonMailBox::SMailBox(Message.SendTime, Message.DeleteTime, Message.szTitle, Message.bIsGMPost, Message.bIsItemExist, Message.bIsConfirm));
	}

	return true;
}

bool CPythonNetworkStream::RecvMailboxAddData()
{
	TPacketGCMailBoxAddData p;

	if (!Recv(sizeof(p), &p))
		return false;

	CPythonMailBox::SMailBox* _Data = CPythonMailBox::Instance().GetMail(p.Index);
	if (_Data == nullptr)
	{
		Tracef("RecvMailboxAddData Error: SMailBox is null.\n");
		return true;
	}

	CPythonMailBox::SMailBoxAddData*& _AddData = _Data->AddData;
	if (_AddData != nullptr)
	{
		Tracef("RecvMailboxAddData Error: SMailBoxAddData is not null.\n");
		return true;
	}

	_Data->bIsConfirm = true;
	_AddData = new CPythonMailBox::SMailBoxAddData(p.szFrom, p.szMessage, p.iYang, p.iWon, p.ItemVnum, p.ItemCount
#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
	, p.ChangeLookVnum
#endif
#if defined(ENABLE_REFINE_ELEMENT)
	, p.RefineElement
#endif
#if defined(ENABLE_SET_ITEM)
	, p.set_value
#endif
	, p.alSockets
#if defined(ENABLE_APPLY_RANDOM)
	, p.aApplyRandom
#endif
#if defined(ENABLE_ITEM_VALUE10)
	, p.alMinMaxValue
#endif
	, p.aAttr);
	return true;
}

bool CPythonNetworkStream::RecvMailboxAll()
{
	TPacketGCMailBox p;
	if (!Recv(sizeof(p), &p))
		return false;

	PyObject* list = PyList_New(0);

	unsigned int iPacketSize = (p.wSize - sizeof(TPacketGCMailBox));
	for (; iPacketSize > 0; iPacketSize -= sizeof(TPacketGCMailboxProcessAll))
	{
		TPacketGCMailboxProcessAll Index;
		if (!Recv(sizeof(Index), &Index))
			return false;

		CPythonMailBox::Instance().ResetAddData(Index.Index);
		PyList_Append(list, Py_BuildValue("i", Index.Index));
	}

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "MailBoxProcess", Py_BuildValue("i(iO)",
		CPythonMailBox::EMAILBOX_GC::MAILBOX_GC_POST_ALL_GET_ITEMS, CPythonMailBox::EMAILBOX_POST_ALL_GET_ITEMS::POST_ALL_GET_ITEMS_OK, list));

	Py_DECREF(list);
	return true;
}

bool CPythonNetworkStream::RecvMailboxUnread()
{
	TMailBoxRespondUnreadData p;

	if (!Recv(sizeof(p), &p))
		return false;

	const bool bFlash = p.bItemMessageCount > 0;
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "MailBoxProcess", Py_BuildValue("i(iiiii)", CPythonMailBox::EMAILBOX_GC::MAILBOX_GC_UNREAD_DATA, 
		bFlash, (p.bItemMessageCount + p.bCommonMessageCount), p.bItemMessageCount, p.bCommonMessageCount, p.bGMVisible));

	return true;
}

bool CPythonNetworkStream::SendPostWriteConfirm(const char* szName)
{
	TPacketCGMailboxWriteConfirm p;
	p.bHeader = HEADER_CG_MAILBOX_WRITE_CONFIRM;
	std::strcpy(p.szName, szName);

	if (!Send(sizeof(p), &p))
	{
		Tracef("SendPostWriteConfirm Error\n");
		return false;
	}

	return SendSequence();
}

bool CPythonNetworkStream::SendMailBoxClose()
{
	TPacketMailboxProcess p;
	p.bHeader = HEADER_CG_MAILBOX_PROCESS;
	p.bSubHeader = CPythonMailBox::EMAILBOX_CG::MAILBOX_CG_CLOSE;

	if (!Send(sizeof(p), &p))
	{
		Tracef("SendMailBoxClose Error\n");
		return false;
	}

	return SendSequence();
}

bool CPythonNetworkStream::SendPostDelete(const BYTE Index)
{
	TPacketMailboxProcess p;
	p.bHeader = HEADER_CG_MAILBOX_PROCESS;
	p.bSubHeader = CPythonMailBox::EMAILBOX_CG::MAILBOX_CG_DELETE;
	p.bArg1 = Index;

	if (!Send(sizeof(p), &p))
	{
		Tracef("SendPostDelete Error\n");
		return false;
	}

	return SendSequence();
}

bool CPythonNetworkStream::SendPostAllDelete()
{
	TPacketMailboxProcess p;
	p.bHeader = HEADER_CG_MAILBOX_PROCESS;
	p.bSubHeader = CPythonMailBox::EMAILBOX_CG::MAILBOX_CG_ALL_DELETE;

	if (!Send(sizeof(p), &p))
	{
		Tracef("SendPostAllDelete Error\n");
		return false;
	}

	return SendSequence();
}

bool CPythonNetworkStream::SendPostGetItems(const BYTE Index)
{
	TPacketMailboxProcess p;
	p.bHeader = HEADER_CG_MAILBOX_PROCESS;
	p.bSubHeader = CPythonMailBox::EMAILBOX_CG::MAILBOX_CG_GET_ITEMS;
	p.bArg1 = Index;

	if (!Send(sizeof(p), &p))
	{
		Tracef("SendPostGetItems Error\n");
		return false;
	}

	return SendSequence();
}

bool CPythonNetworkStream::SendPostAllGetItems()
{
	TPacketMailboxProcess p;
	p.bHeader = HEADER_CG_MAILBOX_PROCESS;
	p.bSubHeader = CPythonMailBox::EMAILBOX_CG::MAILBOX_CG_ALL_GET_ITEMS;

	if (!Send(sizeof(p), &p))
	{
		Tracef("SendPostAllGetItems Error\n");
		return false;
	}

	return SendSequence();
}

bool CPythonNetworkStream::RequestPostAddData(const BYTE ButtonIndex, const BYTE DataIndex)
{
	TPacketMailboxProcess p;
	p.bHeader = HEADER_CG_MAILBOX_PROCESS;
	p.bSubHeader = CPythonMailBox::EMAILBOX_CG::MAILBOX_CG_ADD_DATA;
	p.bArg1 = ButtonIndex;
	p.bArg2 = DataIndex;

	if (!Send(sizeof(p), &p))
	{
		Tracef("RequestPostAddData Error\n");
		return false;
	}

	return SendSequence();
}

bool CPythonNetworkStream::SendPostWrite(const char* szName, const char* szTitle, const char* szMessage, const TItemPos& pos, const int iYang, const int iWon)
{
	TPacketCGMailboxWrite p;
	p.bHeader = HEADER_CG_MAILBOX_WRITE;
	std::strcpy(p.szName, szName);
	std::strcpy(p.szTitle, szTitle);
	std::strcpy(p.szMessage, szMessage);
	p.pos = pos;
	p.iYang = iYang;
	p.iWon = iWon;

	if (!Send(sizeof(p), &p))
	{
		Tracef("SendPostWrite Error\n");
		return false;
	}

	return SendSequence();
}
#endif


#if defined(ENABLE_REFINE_ELEMENT)
bool CPythonNetworkStream::RecvRefineElementPacket()
{
	TPacketGCRefineElement packet;
	if (!Recv(sizeof(packet), &packet))
		return false;

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], 
		"BINARY_RefineElementProcess", 
		Py_BuildValue("(iii)", 
		packet.bType, packet.wSrcCell, packet.wDstCell));
	
	return true;
}

bool CPythonNetworkStream::SendRefineElementPacket(BYTE bArg)
{
	if (!__CanActMainInstance())
		return true;
	
	TPacketCGRefineElement packet;
	packet.bHeader = HEADER_CG_REFINE_ELEMENT;
	packet.bArg = bArg;

	if (!Send(sizeof(TPacketCGRefineElement), &packet))
	{
		TraceError("SendRefineElementPacket Error - Arg %d", bArg);
		return false;
	}

	return true;
}
#endif

#if defined(ENABLE_PREMIUM_PRIVATE_SHOP)
bool CPythonNetworkStream::SendBuildPrivateShopPacket(const char* c_szTitle, DWORD dwPolyVnum, BYTE bTitleType, BYTE bPageCount, const std::vector<TPrivateShopItem>& c_vec_itemStock)
{
	TPacketCGPrivateShop mainPacket{};
	mainPacket.bHeader = HEADER_CG_PRIVATE_SHOP;
	mainPacket.bSubHeader = SUBHEADER_CG_PRIVATE_SHOP_BUILD;

	TPacketCGPrivateShopBuild subPacket{};
	strncpy(subPacket.szTitle, c_szTitle, TITLE_MAX_LEN);
	subPacket.dwPolyVnum = dwPolyVnum;
	subPacket.bTitleType = bTitleType;
	subPacket.bPageCount = bPageCount;
	subPacket.wItemCount = static_cast<WORD>(c_vec_itemStock.size());

	if (!Send(sizeof(mainPacket), &mainPacket))
		return false;

	if (!Send(sizeof(subPacket), &subPacket))
		return false;

	for (const auto& c_rShopItem : c_vec_itemStock)
	{
		if (!Send(sizeof(c_rShopItem), &c_rShopItem))
			return false;
	}

	return SendSequence();
}

bool CPythonNetworkStream::SendClosePrivateShopPacket()
{
	TPacketCGPrivateShop mainPacket{};
	mainPacket.bHeader = HEADER_CG_PRIVATE_SHOP;
	mainPacket.bSubHeader = SUBHEADER_CG_PRIVATE_SHOP_CLOSE;

	if (!Send(sizeof(mainPacket), &mainPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendOpenPrivateShopPanelPacket()
{
	TPacketCGPrivateShop mainPacket{};
	mainPacket.bHeader = HEADER_CG_PRIVATE_SHOP;
	mainPacket.bSubHeader = SUBHEADER_CG_PRIVATE_SHOP_PANEL_OPEN;

	if (!Send(sizeof(mainPacket), &mainPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendClosePrivateShopPanelPacket()
{
	TPacketCGPrivateShop mainPacket{};
	mainPacket.bHeader = HEADER_CG_PRIVATE_SHOP;
	mainPacket.bSubHeader = SUBHEADER_CG_PRIVATE_SHOP_PANEL_CLOSE;

	if (!Send(sizeof(mainPacket), &mainPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendPrivateShopStartPacket(DWORD dwVID)
{
	TPacketCGPrivateShop mainPacket{};
	mainPacket.bHeader = HEADER_CG_PRIVATE_SHOP;
	mainPacket.bSubHeader = SUBHEADER_CG_PRIVATE_SHOP_START;

	if (!Send(sizeof(mainPacket), &mainPacket))
		return false;

	if (!Send(sizeof(dwVID), &dwVID))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendPrivateShopEndPacket()
{
	TPacketCGPrivateShop mainPacket{};
	mainPacket.bHeader = HEADER_CG_PRIVATE_SHOP;
	mainPacket.bSubHeader = SUBHEADER_CG_PRIVATE_SHOP_END;

	if (!Send(sizeof(mainPacket), &mainPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendPrivateShopBuyPacket(WORD wPos)
{
	TPacketCGPrivateShop mainPacket{};
	mainPacket.bHeader = HEADER_CG_PRIVATE_SHOP;
	mainPacket.bSubHeader = SUBHEADER_CG_PRIVATE_SHOP_BUY;

	if (!Send(sizeof(mainPacket), &mainPacket))
		return false;

	if (!Send(sizeof(wPos), &wPos))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendWithdrawPrivateShopPacket()
{
	TPacketCGPrivateShop mainPacket{};
	mainPacket.bHeader = HEADER_CG_PRIVATE_SHOP;
	mainPacket.bSubHeader = SUBHEADER_CG_PRIVATE_SHOP_WITHDRAW;

	if (!Send(sizeof(mainPacket), &mainPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendModifyPrivateShopPacket()
{
	TPacketCGPrivateShop mainPacket{};
	mainPacket.bHeader = HEADER_CG_PRIVATE_SHOP;
	mainPacket.bSubHeader = SUBHEADER_CG_PRIVATE_SHOP_MODIFY;

	if (!Send(sizeof(mainPacket), &mainPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendItemPriceChangePrivateShopPacket(WORD wPos, long long llGold, DWORD dwCheque)
{
	TPacketCGPrivateShop mainPacket{};
	mainPacket.bHeader = HEADER_CG_PRIVATE_SHOP;
	mainPacket.bSubHeader = SUBHEADER_CG_PRIVATE_SHOP_ITEM_PRICE_CHANGE;

	TPacketCGPrivateShopItemPriceChange subPacket{};
	subPacket.wPos = wPos;
	subPacket.TPrice.llGold = llGold;
	subPacket.TPrice.dwCheque = dwCheque;

	if (!Send(sizeof(mainPacket), &mainPacket))
		return false;

	if (!Send(sizeof(subPacket), &subPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendItemMovePrivateShopPacket(WORD wPos, WORD wChangePos)
{
	TPacketCGPrivateShop mainPacket{};
	mainPacket.bHeader = HEADER_CG_PRIVATE_SHOP;
	mainPacket.bSubHeader = SUBHEADER_CG_PRIVATE_SHOP_ITEM_MOVE;

	TPacketCGPrivateShopItemMove subPacket{};
	subPacket.wPos = wPos;
	subPacket.wChangePos = wChangePos;

	if (!Send(sizeof(mainPacket), &mainPacket))
		return false;

	if (!Send(sizeof(subPacket), &subPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendItemCheckinPrivateShopPacket(WORD wSrcPos, WORD wSrcWindow, long long llGold, DWORD dwCheque, int iDstPos /* = -1 */)
{
	TPacketCGPrivateShop mainPacket{};
	mainPacket.bHeader = HEADER_CG_PRIVATE_SHOP;
	mainPacket.bSubHeader = SUBHEADER_CG_PRIVATE_SHOP_ITEM_CHECKIN;

	TPacketCGPrivateShopItemCheckin subPacket{};
	subPacket.TSrcPos.cell = wSrcPos;
	subPacket.TSrcPos.window_type = wSrcWindow;
	subPacket.TPrice.llGold = llGold;
	subPacket.TPrice.dwCheque = dwCheque;
	subPacket.iDstPos = iDstPos;

	if (!Send(sizeof(mainPacket), &mainPacket))
		return false;

	if (!Send(sizeof(subPacket), &subPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendItemCheckoutPrivateShopPacket(WORD wSrcPos, int iDstPos/* = -1 */)
{
	TPacketCGPrivateShop mainPacket{};
	mainPacket.bHeader = HEADER_CG_PRIVATE_SHOP;
	mainPacket.bSubHeader = SUBHEADER_CG_PRIVATE_SHOP_ITEM_CHECKOUT;

	TPacketCGPrivateShopItemCheckout subPacket{};
	subPacket.wSrcPos = wSrcPos;
	subPacket.iDstPos = iDstPos;

	if (!Send(sizeof(mainPacket), &mainPacket))
		return false;

	if (!Send(sizeof(subPacket), &subPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendTitleChangePrivateShopPacket(const char* c_szTitle)
{
	TPacketCGPrivateShop mainPacket{};
	mainPacket.bHeader = HEADER_CG_PRIVATE_SHOP;
	mainPacket.bSubHeader = SUBHEADER_CG_PRIVATE_SHOP_TITLE_CHANGE;

	char szTitle[TITLE_MAX_LEN + 1];
	strncpy(szTitle, c_szTitle, TITLE_MAX_LEN);

	if (!Send(sizeof(mainPacket), &mainPacket))
		return false;

	if (!Send(sizeof(szTitle), &szTitle))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendPrivateShopWarpRequest()
{
	TPacketCGPrivateShop mainPacket{};
	mainPacket.bHeader = HEADER_CG_PRIVATE_SHOP;
	mainPacket.bSubHeader = SUBHEADER_CG_PRIVATE_SHOP_WARP_REQUEST;

	if (!Send(sizeof(mainPacket), &mainPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendClosePrivateShopSearchPacket()
{
	TPacketCGPrivateShop mainPacket{};
	mainPacket.bHeader = HEADER_CG_PRIVATE_SHOP;
	mainPacket.bSubHeader = SUBHEADER_CG_PRIVATE_SHOP_SEARCH_CLOSE;

	if (!Send(sizeof(mainPacket), &mainPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendPrivateShopSearchPacket(TPacketCGPrivateShopSearch* pPacket)
{
	TPacketCGPrivateShop mainPacket{};
	mainPacket.bHeader = HEADER_CG_PRIVATE_SHOP;
	mainPacket.bSubHeader = SUBHEADER_CG_PRIVATE_SHOP_SEARCH;

	if (!Send(sizeof(mainPacket), &mainPacket))
		return false;

	if (!Send(sizeof(TPacketCGPrivateShopSearch), pPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendPrivateShopSearchBuyPacket(int* pSelectedItem)
{
	TPacketCGPrivateShop mainPacket{};
	mainPacket.bHeader = HEADER_CG_PRIVATE_SHOP;
	mainPacket.bSubHeader = SUBHEADER_CG_PRIVATE_SHOP_SEARCH_BUY;

	TPacketCGPrivateShopSearchBuy subPacket{};

	for (int i = 0; i < SELECTED_ITEM_MAX_NUM; ++i, ++pSelectedItem)
	{
		if (*pSelectedItem < 0)
			break;

		const TPrivateShopSearchData* c_pItemData;
		if (!CPythonPrivateShop::Instance().GetSearchItemData(*pSelectedItem, &c_pItemData))
			return true;

		subPacket.aSelectedItems[i].dwShopID = c_pItemData->dwShopID;
		subPacket.aSelectedItems[i].wPos = c_pItemData->wPos;
		subPacket.aSelectedItems[i].TPrice.llGold = c_pItemData->TPrice.llGold;
		subPacket.aSelectedItems[i].TPrice.dwCheque = c_pItemData->TPrice.dwCheque;
	}

	if (!Send(sizeof(mainPacket), &mainPacket))
		return false;

	if (!Send(sizeof(subPacket), &subPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::RecvPrivateShop()
{
	TPacketGCPrivateShop mainPacket{};
	if (!Recv(sizeof(mainPacket), &mainPacket))
		return false;

	switch (mainPacket.bSubHeader)
	{
		case SUBHEADER_GC_PRIVATE_SHOP_ADD_ENTITY:
		{
			TPacketGCPrivateShopAddEntity subPacket{};
			if (!Recv(sizeof(TPacketGCPrivateShopAddEntity), &subPacket))
				return false;

			CPythonPrivateShop::TPrivateShopInstance* pPrivateShopInstance = CPythonPrivateShop::Instance().CreatePrivateShopInstance(
				subPacket.dwVID, subPacket.dwVnum,
				subPacket.szName, subPacket.lX, subPacket.lY, subPacket.lZ);

			if (!pPrivateShopInstance)
				return true;

			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME],
				"AddPrivateShopTitleBoard",
				Py_BuildValue("(isi)", subPacket.dwVID, subPacket.szTitle, subPacket.bTitleType)
			);

		} break;

		case SUBHEADER_GC_PRIVATE_SHOP_DEL_ENTITY:
		{
			TPacketGCPrivateShopDelEntity subPacket{};
			if (!Recv(sizeof(TPacketGCPrivateShopDelEntity), &subPacket))
				return false;

			CPythonPrivateShop::Instance().DeletePrivateShopInstance(subPacket.dwVID);

			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME],
				"RemovePrivateShopTitleBoard",
				Py_BuildValue("(i)", subPacket.dwVID)
			);
		} break;

		case SUBHEADER_GC_PRIVATE_SHOP_TITLE:
		{
			TPacketGCPrivateShopTitle subPacket{};
			if (!Recv(sizeof(TPacketGCPrivateShopTitle), &subPacket))
				return false;

			CPythonPlayer& rkPlayer = CPythonPlayer::Instance();

			if (0 == strlen(subPacket.szTitle))
			{
				PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME],
					"RemovePrivateShopTitleBoard",
					Py_BuildValue("(i)", subPacket.dwVID)
				);
			}
			else
			{
				PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME],
					"AddPrivateShopTitleBoard",
					Py_BuildValue("(isi)", subPacket.dwVID, subPacket.szTitle, subPacket.bTitleType)
				);
			}
		} break;

		case SUBHEADER_GC_PRIVATE_SHOP_LOAD:
		{
			TPacketGCPrivateShopLoad subPacket{};
			if (!Recv(sizeof(TPacketGCPrivateShopLoad), &subPacket))
				return false;

			// Clear the stock if we were building a private shop
			CPythonPrivateShop::Instance().ClearPrivateShopStock();

			CPythonPrivateShop::Instance().SetGold(subPacket.llGold);
			CPythonPrivateShop::Instance().SetCheque(subPacket.dwCheque);
			CPythonPrivateShop::Instance().SetLocation(subPacket.lX, subPacket.lY, subPacket.bChannel);
			CPythonPrivateShop::Instance().SetMyTitle(subPacket.szTitle);
			CPythonPrivateShop::Instance().SetMyState(subPacket.bState);
			CPythonPrivateShop::Instance().SetMyPageCount(subPacket.bPageCount);
		} break;

		case SUBHEADER_GC_PRIVATE_SHOP_SET_ITEM:
		{
			TPrivateShopItemData subPacket{};
			if (!Recv(sizeof(TPrivateShopItemData), &subPacket))
				return false;

			CPythonPrivateShop::Instance().SetItemData(subPacket, true);
			__RefreshPrivateShopWindow();
		} break;

		case SUBHEADER_GC_PRIVATE_SHOP_BALANCE_UPDATE:
		{
			TPacketGCPrivateShopBalanceUpdate subPacket{};
			if (!Recv(sizeof(TPacketGCPrivateShopBalanceUpdate), &subPacket))
				return false;

			CPythonPrivateShop::Instance().ChangeGold(subPacket.TPrice.llGold);
			CPythonPrivateShop::Instance().ChangeCheque(subPacket.TPrice.dwCheque);

			__RefreshPrivateShopWindow();
		} break;

		case SUBHEADER_GC_PRIVATE_SHOP_OPEN_PANEL:
		{
			CPythonPrivateShop::Instance().SetMainPlayerPrivateShop(true);
			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OpenPrivateShopPanel", Py_BuildValue("()"));
		} break;

		case SUBHEADER_GC_PRIVATE_SHOP_CLOSE_PANEL:
		{
			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "ClosePrivateShopPanel", Py_BuildValue("()"));
		} break;

		case SUBHEADER_GC_PRIVATE_SHOP_CLOSE:
		{
			CPythonPrivateShop::Instance().ClearMyPrivateShop();
			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "ClosePrivateShopPanel", Py_BuildValue("()"));
		} break;

		case SUBHEADER_GC_PRIVATE_SHOP_START:
		{
			TPacketGCPrivateShopOpen subPacket{};
			if (!Recv(sizeof(TPacketGCPrivateShopOpen), &subPacket))
				return false;

			CPythonPrivateShop::Instance().Clear();
			CPythonPrivateShop::Instance().SetTitle(subPacket.szTitle);
			CPythonPrivateShop::Instance().SetState(subPacket.bState);
			CPythonPrivateShop::Instance().SetPageCount(subPacket.bPageCount);
			CPythonPrivateShop::Instance().SetMainPlayerPrivateShop(false);

			for (WORD i = 0; i < PRIVATE_SHOP_HOST_ITEM_MAX_NUM; ++i)
			{
				if (subPacket.aItems[i].dwVnum)
					CPythonPrivateShop::Instance().SetItemData(subPacket.aItems[i], false);
			}

			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OpenPrivateShopPanel", Py_BuildValue("()"));
		} break;

		case SUBHEADER_GC_PRIVATE_SHOP_END:
		{
			CPythonPrivateShop::Instance().Clear();
			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "ClosePrivateShopPanel", Py_BuildValue("()"));
		} break;

		case SUBHEADER_GC_PRIVATE_SHOP_REMOVE_ITEM:
		{
			WORD wPos;
			if (!Recv(sizeof(WORD), &wPos))
				return false;

			CPythonPrivateShop::Instance().RemoveItemData(wPos, false);
			__RefreshPrivateShopWindow();
		} break;

		case SUBHEADER_GC_PRIVATE_SHOP_REMOVE_MY_ITEM:
		{
			WORD wPos;
			if (!Recv(sizeof(WORD), &wPos))
				return false;

			CPythonPrivateShop::Instance().RemoveItemData(wPos, true);
			__RefreshPrivateShopWindow();
		} break;

		case SUBHEADER_GC_PRIVATE_SHOP_STATE_UPDATE:
		{
			TPacketGCPrivateStateUpdate subPacket{};
			if (!Recv(sizeof(TPacketGCPrivateStateUpdate), &subPacket))
				return false;

			if (subPacket.bIsMainPlayerPrivateShop)
				CPythonPrivateShop::Instance().SetMyState(subPacket.bState);
			else
				CPythonPrivateShop::Instance().SetState(subPacket.bState);

			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "PrivateShopStateUpdate", Py_BuildValue("()"));
			__RefreshPrivateShopWindow();
		} break;

		case SUBHEADER_GC_PRIVATE_SHOP_WITHDRAW:
		{
			CPythonPrivateShop::Instance().SetGold(0);
			CPythonPrivateShop::Instance().SetCheque(0);

			__RefreshPrivateShopWindow();
		} break;

		case SUBHEADER_GC_PRIVATE_SHOP_ITEM_PRICE_CHANGE:
		{
			TPacketGCPrivateShopItemPriceChange subPacket{};
			if (!Recv(sizeof(TPacketGCPrivateShopItemPriceChange), &subPacket))
				return false;

			CPythonPrivateShop::Instance().ChangeItemPrice(subPacket.wPos, subPacket.TPrice.llGold, subPacket.TPrice.dwCheque);
			__RefreshPrivateShopWindow();
		} break;

		case SUBHEADER_GC_PRIVATE_SHOP_ITEM_MOVE:
		{
			TPacketGCPrivateShopItemMove subPacket{};
			if (!Recv(sizeof(TPacketGCPrivateShopItemMove), &subPacket))
				return false;

			CPythonPrivateShop::Instance().MoveItem(subPacket.wPos, subPacket.wChangePos);
			__RefreshPrivateShopWindow();
		} break;

		case SUBHEADER_GC_PRIVATE_SHOP_ADD_ITEM:
		{
			TPrivateShopItemData subPacket{};
			if (!Recv(sizeof(TPrivateShopItemData), &subPacket))
				return false;

			CPythonPrivateShop::Instance().SetItemData(subPacket, false);
			__RefreshPrivateShopWindow();
		} break;

		case SUBHEADER_GC_PRIVATE_SHOP_TITLE_CHANGE:
		{
			char szTitle[TITLE_MAX_LEN + 1] = { 0 };
			if (!Recv(sizeof(szTitle), &szTitle))
				return false;

			CPythonPrivateShop::Instance().SetMyTitle(szTitle);
			__RefreshPrivateShopWindow();
		}break;

		case SUBHEADER_GC_PRIVATE_SHOP_SEARCH_OPEN_LOOK_MODE:
		{
			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OpenPrivateShopSearch", Py_BuildValue("(i)", MODE_LOOK));
		} break;

		case SUBHEADER_GC_PRIVATE_SHOP_SEARCH_OPEN_TRADE_MODE:
		{
			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OpenPrivateShopSearch", Py_BuildValue("(i)", MODE_TRADE));
		} break;

		case SUBHEADER_GC_PRIVATE_SHOP_SEARCH_RESULT:
		{
			WORD wSize = mainPacket.wSize - sizeof(mainPacket);
			if (!wSize)
				break;

			DWORD dwCurrentResult = CPythonPrivateShop::Instance().GetResultMaxCount();
			while (wSize)
			{
				TPrivateShopSearchData subPacket{};
				if (!Recv(sizeof(subPacket), &subPacket))
					return false;

				CPythonPrivateShop::Instance().SetSearchItemData(subPacket);

				wSize -= sizeof(TPrivateShopSearchData);
			}

			if (!CPythonPrivateShop::Instance().GetResultPage())
				CPythonPrivateShop::Instance().SetResultPage(1);

			CPythonPrivateShop::Instance().SortSearchResult();

			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "PrivateShopSearchRefresh", Py_BuildValue("()"));
		} break;

		case SUBHEADER_GC_PRIVATE_SHOP_SEARCH_UPDATE:
		{
			TPacketGCPrivateShopSearchUpdate subPacket;
			if (!Recv(sizeof(subPacket), &subPacket))
				return false;

			if (subPacket.iSpecificItemPos < 0)
			{
				std::vector<WORD> vec_itemPositions;
				CPythonPrivateShop::Instance().GetSearchItemDataPos(subPacket.dwShopID, vec_itemPositions);
				CPythonPrivateShop::Instance().SetSearchItemDataState(subPacket.dwShopID, subPacket.bState);

				for (const auto& wPos : vec_itemPositions)
				{
					PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "PrivateShopSearchUpdate", Py_BuildValue("(ii)", wPos, subPacket.bState));
				}
			}
			else
			{
				int iPos = CPythonPrivateShop::Instance().GetSearchItemDataPos(subPacket.dwShopID, subPacket.iSpecificItemPos);

				if (iPos != -1)
				{
					CPythonPrivateShop::Instance().SetSearchItemDataState(subPacket.dwShopID, subPacket.bState, subPacket.iSpecificItemPos);
					PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "PrivateShopSearchUpdate", Py_BuildValue("(ii)", iPos, subPacket.bState));
				}
			}
		} break;
	}

	return true;
}
#endif

#if defined(ENABLE_ATTR_6TH_7TH)
bool CPythonNetworkStream::SendAttr67AddPacket(const TAttr67AddData* pkAttr67AddData, bool bAddPacket)
{
	TPacketCGAttr67Add packet;
	packet.byHeader = HEADER_CG_ATTR67_ADD;
	if (bAddPacket)
	{
		packet.bySubHeader = SUBHEADER_CG_ATTR67_ADD_REGIST;
		memcpy(&packet.Attr67AddData, pkAttr67AddData, sizeof(TAttr67AddData));
	}
	else
	{
		packet.bySubHeader = SUBHEADER_CG_ATTR67_ADD_OPEN;
		memset(&packet.Attr67AddData, 0, sizeof(TAttr67AddData));
	}

	if (!Send(sizeof(packet), &packet))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendAttr67ClosePacket()
{
	TPacketCGAttr67Add packet;
	packet.byHeader = HEADER_CG_ATTR67_ADD;
	packet.bySubHeader = SUBHEADER_CG_ATTR67_ADD_CLOSE;
	memset(&packet.Attr67AddData, 0, sizeof(TAttr67AddData));

	if (!Send(sizeof(packet), &packet))
		return false;

	return SendSequence();
}
#endif


#if defined(ENABLE_CUBE_RENEWAL)
bool CPythonNetworkStream::SendCubeRefinePacket(int vnum, int multiplier, int indexImprove, int itemReq[5])
{
	TPacketCGCubeRenewal kCubeRenewalPacket;
	kCubeRenewalPacket.wSize = sizeof(TPacketCGCubeRenewal) + sizeof(TSubPacketCGCubeRenwalMake);
	kCubeRenewalPacket.bSubHeader = CUBE_RENEWAL_MAKE;

	TSubPacketCGCubeRenwalMake kCubeRenewalSubPacket;
	kCubeRenewalSubPacket.vnum = vnum;
	kCubeRenewalSubPacket.multiplier = multiplier;
	kCubeRenewalSubPacket.indexImprove = indexImprove;
	for (int i = 0; i < 5; ++i) {
		kCubeRenewalSubPacket.itemReq[i] = itemReq[i];
		TraceError("%d = %d", i, itemReq[i]);
	}

	if (!Send(sizeof(TPacketCGCubeRenewal), &kCubeRenewalPacket))
		return false;

	if (!Send(sizeof(TSubPacketCGCubeRenwalMake), &kCubeRenewalSubPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::SendCubeRenewalClosePacket()
{
	TPacketCGCubeRenewal kCubeRenewalPacket;
	kCubeRenewalPacket.wSize = sizeof(TPacketCGCubeRenewal) + sizeof(TSubPacketCGCubeRenwalClose);
	kCubeRenewalPacket.bSubHeader = CUBE_RENEWAL_CLOSE_STATE;

	TSubPacketCGCubeRenwalClose kCubeRenewalSubPacket;
	kCubeRenewalSubPacket.close_state = 0;

	if (!Send(sizeof(TPacketCGCubeRenewal), &kCubeRenewalPacket))
		return false;

	if (!Send(sizeof(TSubPacketCGCubeRenwalClose), &kCubeRenewalSubPacket))
		return false;

	return SendSequence();
}

bool CPythonNetworkStream::RecvCubeRenewalPacket()
{
	TPacketGCCubeRenewal kCubeRenewalPacket;
	if (!Recv(sizeof(TPacketGCCubeRenewal), &kCubeRenewalPacket))
	{
		Tracef("CubeRenewal Packet Error SubHeader %u\n", kCubeRenewalPacket.bSubHeader);
		return false;
	}

	int iPacketSize = int(kCubeRenewalPacket.wSize) - sizeof(TPacketGCCubeRenewal);

	switch (kCubeRenewalPacket.bSubHeader)
	{
		case CUBE_RENEWAL_OPEN:
		case CUBE_RENEWAL_CLOSE:
		{
			if (iPacketSize > 0)
			{
				TSubPacketGCCubeRenewalOpenClose kSubPacket;
				assert(iPacketSize % sizeof(TSubPacketGCCubeRenewalOpenClose) == 0 && "CUBE_RENEWAL_OPENCLOSE");
				if (!Recv(sizeof(TSubPacketGCCubeRenewalOpenClose), &kSubPacket))
					return false;

				if (kCubeRenewalPacket.bSubHeader == CUBE_RENEWAL_OPEN)
				{
					CPythonPlayer::Instance().SetOpenCubeRenewal(kSubPacket.open_state);
					PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_CUBE_RENEWAL_OPEN", Py_BuildValue("(i)", kSubPacket.npc_vnum));
				}

				if (kCubeRenewalPacket.bSubHeader == CUBE_RENEWAL_CLOSE)
				{
					CPythonPlayer::Instance().SetOpenCubeRenewal(kSubPacket.open_state);
					//PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_CUBE_RENEWAL_CLOSE", Py_BuildValue("()"));
				}
			}
			else
				TraceError(" RecvCubeRenewalPacket Error 0x04100%u0F", kCubeRenewalPacket.bSubHeader);

			break;
		}
	}

	return true;
}
#endif

#if defined(ENABLE_ENTITY_PRELOADING)
bool CPythonNetworkStream::RecvPreloadEntitiesPacket()
{
	TPacketGCPreloadEntities pack{};
	if (!Recv(sizeof(pack), &pack))
		return false;

	assert(int32_t(pack.size) - sizeof(pack) == pack.count * sizeof(uint32_t) && "HEADER_GC_PRELOAD_ENTITIES");

	uint32_t dwEntityRace = 0;
	CInstanceBase::SCreateData d{};
	CPythonCharacterManager& rkChrMgr = CPythonCharacterManager::Instance();

	for (uint16_t i = 0; i < pack.count; i++)
	{
		if (!Recv(sizeof(uint32_t), &dwEntityRace))
			return false;

		if (rkChrMgr.GetInstancePtr(dwEntityRace))
			continue;

		CRaceData* pRaceData = nullptr;
		if (!CRaceManager::Instance().GetRaceDataPointer(dwEntityRace, &pRaceData) || !pRaceData)
			continue;

		d.m_dwRace = dwEntityRace;
		d.m_dwVID = dwEntityRace;

		if (rkChrMgr.CreateInstance(d)) // create the entity, force it to load absolutely everything
			rkChrMgr.DeleteInstance(dwEntityRace); // now get rid of it
	}

	return true;
}
#endif

#if defined(ENABLE_SUNGMA_ATTR)
void CPythonNetworkStream::__SungMaAttrInfoProcess() const
{
	CPythonBackground& rkBg = CPythonBackground::Instance();
	if (!rkBg.HasSungMaAttr())
		return;

	const CMapBase::SSungmaAttr& data = rkBg.GetSungMaAttrData();
	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_SungMaAttr", Py_BuildValue("(iiii)", data.str, data.hp, data.move, data.immune));
}
#endif

#if defined(ENABLE_RIDING_EXTENDED)
bool CPythonNetworkStream::MountUpGrade(const uint8_t iSubHeader)
{
	if (!__CanActMainInstance())
		return true;

	TPacketCGMountUpGrade p =
	{
		static_cast<uint8_t>(HEADER_CG_MOUNT_UP_GRADE),
		static_cast<uint8_t>(iSubHeader),
	};

	if (!Send(sizeof(p), &p))
	{
		Tracen("CPythonNetworkStream::MountUpGrade Error");
		return false;
	}

	return SendSequence();
}

bool CPythonNetworkStream::RecvMountUpGrade()
{
	TPacketGCMountUpGrade p;
	if (!Recv(sizeof(p), &p))
	{
		Tracen("RecvOpenMountUpGrade Error");
		return false;
	}

	CPythonMountUpGrade::Instance().SetHorseLevel(p.horse_level);
	CPythonMountUpGrade::Instance().SetMountUpGradeFail(p.is_fail);
	CPythonMountUpGrade::Instance().SetMountUpGradeExistingExp(p.existing_exp);

	switch (p.subheader)
	{
		case CPythonMountUpGrade::EMountUpGradeGCSubheaderType::SUBHEADER_GC_MOUNT_UP_GRADE_OPEN:
			PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OpenMountUpGrade", Py_BuildValue("()"));
			break;

		case CPythonMountUpGrade::EMountUpGradeGCSubheaderType::SUBHEADER_GC_MOUNT_UP_GRADE_REFRESH:
			CPythonMountUpGrade::Instance().Refresh();
			break;

		default:
		{
			TraceError("CPythonNetworkStream::RecvMountUpGrade invalid subHeader: %d", p.subheader);
			break;
		}
	}

	return true;
}

bool CPythonNetworkStream::RecvMountUpGradeChat()
{
	TPacketGCMountUpGradeChat p;
	if (!Recv(sizeof(p), &p))
	{
		Tracen("RecvMountUpGradeChat Error");
		return false;
	}

	CPythonMountUpGrade::Instance().Chat(p.type, p.value);

	return true;
}
#endif

#ifdef ENABLE_SWITCHBOT
bool CPythonNetworkStream::RecvSwitchbotPacket()
{
	TPacketGCSwitchbot pack;
	if (!Recv(sizeof(pack), &pack))
	{
		return false;
	}

	size_t packet_size = int(pack.size) - sizeof(TPacketGCSwitchbot);
	if (pack.subheader == SUBHEADER_GC_SWITCHBOT_UPDATE)
	{
		if (packet_size != sizeof(CPythonSwitchbot::TSwitchbotTable))
		{
			return false;
		}

		CPythonSwitchbot::TSwitchbotTable table;
		if (!Recv(sizeof(table), &table))
		{
			return false;
		}

		CPythonSwitchbot::Instance().Update(table);
		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshSwitchbotWindow", Py_BuildValue("()"));
	}
	else if (pack.subheader == SUBHEADER_GC_SWITCHBOT_UPDATE_ITEM)
	{
		if (packet_size != sizeof(TSwitchbotUpdateItem))
		{
			return false;
		}

		TSwitchbotUpdateItem update;
		if (!Recv(sizeof(update), &update))
		{
			return false;
		}

		TItemPos pos(SWITCHBOT, update.slot);

		IAbstractPlayer& rkPlayer = IAbstractPlayer::GetSingleton();
		rkPlayer.SetItemCount(pos, update.count);

		for (int i = 0; i < ITEM_SOCKET_SLOT_MAX_NUM; ++i)
		{
			rkPlayer.SetItemMetinSocket(pos, i, update.alSockets[i]);
		}

		for (int j = 0; j < ITEM_ATTRIBUTE_SLOT_MAX_NUM; ++j)
		{
			rkPlayer.SetItemAttribute(pos, j, update.aAttr[j].wType, update.aAttr[j].sValue);
		}

		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "RefreshSwitchbotItem", Py_BuildValue("(i)", update.slot));
		return true;
	}
	else if (pack.subheader == SUBHEADER_GC_SWITCHBOT_SEND_ATTRIBUTE_INFORMATION)
	{
		CPythonSwitchbot::Instance().ClearAttributeMap();

		size_t table_size = sizeof(CPythonSwitchbot::TSwitchbottAttributeTable);
		while (packet_size >= table_size)
		{
			CPythonSwitchbot::TSwitchbottAttributeTable table;
			if (!Recv(table_size, &table))
			{
				return false;
			}

			CPythonSwitchbot::Instance().AddAttributeToMap(table);
			packet_size -= table_size;
		}
	}

	return true;
}

bool CPythonNetworkStream::SendSwitchbotStartPacket(BYTE slot, std::vector<CPythonSwitchbot::TSwitchbotAttributeAlternativeTable> alternatives)
{
	TPacketCGSwitchbot pack;
	pack.header = HEADER_CG_SWITCHBOT;
	pack.subheader = SUBHEADER_CG_SWITCHBOT_START;
	pack.size = sizeof(TPacketCGSwitchbot) + sizeof(CPythonSwitchbot::TSwitchbotAttributeAlternativeTable) * SWITCHBOT_ALTERNATIVE_COUNT;
	pack.slot = slot;

	if (!Send(sizeof(pack), &pack))
	{
		return false;
	}

	for (const auto& it : alternatives)
	{
		if (!Send(sizeof(it), &it))
		{
			return false;
		}
	}

	return SendSequence();
}

bool CPythonNetworkStream::SendSwitchbotStopPacket(BYTE slot)
{
	TPacketCGSwitchbot pack;
	pack.header = HEADER_CG_SWITCHBOT;
	pack.subheader = SUBHEADER_CG_SWITCHBOT_STOP;
	pack.size = sizeof(TPacketCGSwitchbot);
	pack.slot = slot;

	if (!Send(sizeof(pack), &pack))
	{
		return false;
	}

	return SendSequence();
}
#endif


#ifdef ENABLE_SHOW_CHEST_DROP
bool CPythonNetworkStream::SendChestDropInfo(DWORD dwChestVnum, TItemPos pos)
{
	TPacketCGChestDropInfo packet;
	packet.header = HEADER_CG_CHEST_DROP_INFO;
	packet.dwChestVnum = dwChestVnum;
	packet.pos = pos;

	if (!Send(sizeof(packet), &packet))
		return false;

	return true;
}

bool CPythonNetworkStream::RecvChestDropInfo()
{
	TPacketGCChestDropInfo packet;
	if (!Recv(sizeof(packet), &packet))
		return false;

	packet.wSize -= sizeof(packet);
	while (packet.wSize > 0)
	{
		TChestDropInfoTable kTab;
		if (!Recv(sizeof(kTab), &kTab))
			return false;

		PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_AddChestDropInfo", Py_BuildValue("(iiiiiii)", packet.dwChestVnum, packet.pos.window_type, packet.pos.cell, kTab.bPageIndex, kTab.bSlotIndex, kTab.dwItemVnum, kTab.bItemCount));

		packet.wSize -= sizeof(kTab);
	}

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "BINARY_RefreshChestDropInfo", Py_BuildValue("(i)", packet.dwChestVnum));

	return true;
}
#endif

#if defined(ENABLE_LEFT_SEAT)
bool CPythonNetworkStream::SendLeftSeatWaitTimeIndexPacket(BYTE bIndex)
{
	TPacketCGLeftSeat Packet;
	Packet.bHeader = HEADER_CG_LEFT_SEAT;
	Packet.bSubHeader = LEFT_SEAT_SET_WAIT_TIME_INDEX;
	Packet.bIndex = bIndex;

	if (!Send(sizeof(Packet), &Packet))
	{
		Tracef("SendLeftSeatWaitTimeIndexPacket Error\n");
		return false;
	}

	return SendSequence();
}

bool CPythonNetworkStream::SendLeftSeatOffPacket(BYTE bIndex)
{
	TPacketCGLeftSeat Packet;
	Packet.bHeader = HEADER_CG_LEFT_SEAT;
	Packet.bSubHeader = LEFT_SEAT_SET_LOGOUT_TIME_INDEX;
	Packet.bIndex = bIndex;

	if (!Send(sizeof(Packet), &Packet))
	{
		Tracef("SendLeftSeatOffPacket Error\n");
		return false;
	}

	return SendSequence();
}

bool CPythonNetworkStream::DisableLeftSeatLogOutState()
{
	TPacketCGLeftSeat Packet;
	Packet.bHeader = HEADER_CG_LEFT_SEAT;
	Packet.bSubHeader = LEFT_SEAT_DISABLE_LOGOUT_STATE;
	Packet.bIndex = 0;

	if (!Send(sizeof(Packet), &Packet))
	{
		Tracef("DisableLeftSeatLogOutState Error\n");
		return false;
	}

	return SendSequence();
}
#endif

#if defined(__ENABLE_SKILL_SELECT__)
bool CPythonNetworkStream::SendSkillSelect(uint8_t skill_group)
{
	if (!__CanActMainInstance())
		return true;

	TPacketCGSkillSelect p =
	{
		static_cast<uint8_t>(HEADER_CG_SKILL_SELECT),
		static_cast<uint8_t>(skill_group),
	};

	if (!Send(sizeof(p), &p))
	{
		TraceError("CPythonNetworkStream::SendSkillSelect Error");
		return false;
	}

	return SendSequence();
}

bool CPythonNetworkStream::RecvOpenSkillSelectPacket()
{
	TPacketOpenSkillSelect p;
	if (!Recv(sizeof(p), &p))
		return false;

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME], "OpenSkillSelect", Py_BuildValue("(i)", p.bJob));

	return true;
}
#endif
