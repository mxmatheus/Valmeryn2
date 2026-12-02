#if defined(__TREASURE_HUNT__)

#include "../../common/treasure_hunt.h"
#include "../../common/singleton.h"
#include "event.h"

#include <map>
#include <string>
#include <vector>

class CHARACTER;
typedef CHARACTER* LPCHARACTER;
class CItem;
typedef CItem* LPITEM;

class CTreasureHuntManager : public singleton<CTreasureHuntManager>
{
public:
	CTreasureHuntManager();
	virtual ~CTreasureHuntManager();

	bool Initialize();
	void Destroy();

	int ProcessPacket(LPCHARACTER ch, const char* data, size_t uiBytes);
	void ProcessP2PPacket(const TPacketGGTreasureHunt* p);

	void SendInfo(LPCHARACTER ch);
	void SendEventUIInfo(LPCHARACTER ch);
	void SendDungeonState(LPCHARACTER ch);
	void SendMessage(LPCHARACTER ch, BYTE bChatType, BYTE bMessageType, DWORD dwData = 0);

	void RequestRewardListSetting(LPCHARACTER ch);
	void RequestRewardReset(LPCHARACTER ch);
	void RequestTreasureHuntClaim(LPCHARACTER ch);

	void InitializeTreasureHunt(int iEnable);
	bool IsEnabled() const;
	bool IsEventFlagEnabled() const;

	bool TryEnterDungeon(LPCHARACTER ch, LPITEM pkTicket);
	void LeaveDungeon(LPCHARACTER ch, bool bSuccess = false);
	void OnPlayerDisconnect(LPCHARACTER ch);
	void OnPlayerDead(LPCHARACTER ch);
	void OnGoblinDead(LPCHARACTER pkGoblin);
	void OnGoblinMoveEnd(LPCHARACTER pkGoblin);
	bool OnGoblinMoving(LPCHARACTER pkGoblin);
	void NotifyGoblinHPChanged(LPCHARACTER pkGoblin);
	void OnClientGoblinArrived(LPCHARACTER ch);
	void OnScheduledGoblinArrival(DWORD dwOwnerPID, BYTE bPath, BYTE bWaypointIndex);
	void OnWaveMobDead(LPCHARACTER pkMob);
	void OnPlayerWarpOut(LPCHARACTER ch);
	void OnPlayerWarpEnd(LPCHARACTER ch);
	void OnPlayerWarpLeftDungeonMap(LPCHARACTER ch);
	void PrepareDungeonQuestFlags(LPCHARACTER ch);
	void BeginBuffPhase(LPCHARACTER ch);
	void BeginEscortPhase(LPCHARACTER ch);
	int ApplyGoblinBuff(LPCHARACTER ch, BYTE bBuff);
	bool HasGoblinBuff(LPCHARACTER ch, BYTE bBuff) const;
	BYTE GetGoblinBuffMask(LPCHARACTER ch) const;
	bool IsChestCorrect(LPCHARACTER ch) const;
	void OnChestFailConfirm(LPCHARACTER ch);
	void OnChestSuccessConfirm(LPCHARACTER ch);
	int ClaimChestReward(LPCHARACTER ch);
	void FinishDungeonSuccess(LPCHARACTER ch);
	int GetProtectionCount(LPCHARACTER ch) const;
	int GetGoblinKeyCount(LPCHARACTER ch) const;
	void Process();
	bool ForceGoblinFail(LPCHARACTER ch);
	void ReloadMetaConfig();
	void ResetPlayerProgress(LPCHARACTER ch);
	BYTE GetWaveMobPoolSize() const { return m_waveMobPoolSize; }
	DWORD GetWaveMobPoolVnum(BYTE bIndex) const;
	bool IsDungeonTxtLoaded() const { return m_bDungeonTxtLoaded; }
	const char* GetDungeonTxtPath() const;

	bool IsInDungeon(LPCHARACTER ch) const;
	bool IsInTreasureHuntMap(LPCHARACTER ch) const;
	bool IsDungeonChannel() const;

	int GetPlayerGold(LPCHARACTER ch) const;
	void SetPlayerGold(LPCHARACTER ch, int iGold);
	int GetVirtualKeyCount(LPCHARACTER ch) const;
	void SetVirtualKeyCount(LPCHARACTER ch, int iCount);
	void AddVirtualKeyCount(LPCHARACTER ch, int iDelta);

private:
	struct STreasureHuntRewardEntry
	{
		DWORD dwVnum;
		WORD wCount;
	};

	struct STreasureHuntRoundRewardCfg
	{
		DWORD dwVnum;
		WORD wCount;
		bool bGuaranteed;
		int iGlobalLimit;   // 0 = unlimited (per-event shared pool otherwise)
		int iProbability;   // locale/common/treasure_hunt.txt random_reward weight
		bool bIsAffect;
		int iFirstCome;
		DWORD dwAffectType;
		int iPointType;
		int iApplyPoint;
		int iFlag;
		int iDuration;
	};

	struct STreasureHuntRoundCfg
	{
		int iRandomPick;    // how many of the non-guaranteed rewards are given
		std::vector<STreasureHuntRoundRewardCfg> vecRewards;
	};

	bool LoadMetaConfig();
	bool LoadRoundRewardConfig();
	DWORD PickRandomWaveMobVnum() const;
	void SendAccumulatedRewardList(LPCHARACTER ch);
	void BroadcastAccumulatedRewardList();
	void RequestGetAccumulatedReward(LPCHARACTER ch);
	int GetGlobalPoolRemaining(DWORD dwVnum, int iGlobalLimit) const;
	void ConsumeGlobalPool(DWORD dwVnum, int iCount);
	BYTE GetRewardListType(LPCHARACTER ch) const;
	bool IsRewardSlotEnabled(BYTE bListType, BYTE bSlotIndex) const;
	DWORD GetClaimedMask(LPCHARACTER ch) const;
	void SetClaimedMask(LPCHARACTER ch, DWORD dwMask);
	bool IsSlotClaimed(LPCHARACTER ch, BYTE bSlotIndex) const;
	void SetSlotClaimed(LPCHARACTER ch, BYTE bSlotIndex, bool bClaimed);
	int GetClaimCount(LPCHARACTER ch) const;
	void SetClaimCount(LPCHARACTER ch, int iCount);
	bool IsRewardRevealed(LPCHARACTER ch) const;
	void SetRewardRevealed(LPCHARACTER ch, bool bRevealed);
	bool IsAccumulatedClaimed(LPCHARACTER ch) const;
	void SetAccumulatedClaimed(LPCHARACTER ch, bool bClaimed);
	bool GiveMetaReward(LPCHARACTER ch, DWORD dwVnum, WORD wCount);
	void SendGetRewardSuccess(LPCHARACTER ch, BYTE bSlotIndex, DWORD dwVnum, WORD wCount);

private:
	struct STreasureHuntInstance
	{
		DWORD dwOwnerPID;
		long lMapIndex;
		DWORD dwGoblinVID;
		DWORD dwChestVID[TREASURE_HUNT_PATH_MAX];
		long lReturnMapIndex;
		long lReturnX;
		long lReturnY;
		BYTE bReturnChannel;
		BYTE bPhase;
		BYTE bCorrectChestPath;
		BYTE bCurrentPath;
		BYTE bPathsAttempted;
		BYTE bGoblinBuffsTaken;
		int iCheckpointCleared;

		// Escort runtime state (Phase 2C-2). POD-only: instance is memset/copied.
		BYTE bEscortState;       // ETreasureHuntEscortState
		BYTE bWaypointIndex;     // current waypoint along the path
		BYTE bPathOrder[TREASURE_HUNT_PATH_MAX]; // randomized walk order
		BYTE bPathOrderIndex;    // index into bPathOrder
		DWORD dwWaveMobVID[TREASURE_HUNT_WAVE_MAX_MOBS];
		BYTE bWaveMobCount;      // live entries in dwWaveMobVID
		DWORD dwLastFearMotionTime;
		DWORD dwEscortFightStartTime;
		BYTE bEscortFightSlowChatSent;
		long lLastGoblinX;       // walk progress tracking (anti-teleport)
		long lLastGoblinY;
		BYTE bStuckTicks;        // consecutive ticks without movement
		DWORD dwLastUISyncTime;  // 1Hz goblin HP bar refresh
		BYTE bOwnerOutOfView;    // owner was beyond goblin view range (AFK chase desync)
		DWORD dwLastViewResyncTime; // cooldown for re-enter view hard sync
		DWORD dwGoblinWalkStartTime; // last FUNC_MOVE issue time (client-synced arrival)
		DWORD dwGoblinWalkDuration;  // duration from SendMovePacket / ResyncMoveDuration
		LPEVENT pkArrivalEvent;      // one-shot mob/chest spawn timer (matches FUNC_MOVE duration)
		LPEVENT pkFailLeaveEvent;    // goblin fail: delayed warp out
		BYTE bArrivalHandledWp;      // TREASURE_HUNT_ARRIVAL_WP_NONE until current CP spawn is committed
	};

	// A single point on a path. Coordinates are ABSOLUTE PIXELS (as reported by
	// /get_warp); all map 419 private instances share the same base so absolute
	// pixels are stable across instances.
	struct SWaypoint
	{
		long lX;
		long lY;
		BYTE bType;       // ETreasureHuntWaypointType
		BYTE bMobCount;   // wave size (treasure_hunt_dungeon.txt count)
		DWORD dwMobVnum;  // 0 = random from mob_pool in dungeon txt
	};

	struct SPathLayout
	{
		long lChestX;     // chest NPC spawn (absolute pixel)
		long lChestY;
		BYTE bWaypointCount;
		SWaypoint waypoints[TREASURE_HUNT_WAYPOINT_MAX];
	};

	bool ApplyGoblinBuffInternal(STreasureHuntInstance& inst, LPCHARACTER pkGoblin, BYTE bBuff);

	bool LoadDungeonConfig();
	void ApplyBuiltinDungeonLayout();
	void ApplyDefaultMobPool();
	void DestroyInstance(DWORD dwPID);
	void KillInstanceGoblin(DWORD dwGoblinVID);
	void KillInstanceChests(const STreasureHuntInstance& inst);
	void CleanupAllInstances();
	void QueueDestroyPrivateMap(long lMapIndex, int iDelayPulse);
	void ProcessPendingDestroyMaps();
	void KickAllFromInstances(bool bSuccess);
	STreasureHuntInstance* FindInstance(DWORD dwPID);
	const STreasureHuntInstance* FindInstance(DWORD dwPID) const;
	STreasureHuntInstance* FindInstanceByMap(long lMapIndex);
	STreasureHuntInstance* FindInstanceByGoblinVID(DWORD dwGoblinVID);
	bool SpawnGoblin(STreasureHuntInstance& inst);
	bool SpawnChestForPath(STreasureHuntInstance& inst, BYTE bPath);
	bool SpawnDungeonEntities(STreasureHuntInstance& inst);

	// Escort (Phase 2C-2) - waypoint based
	void ProcessEscort();
	void ProcessDungeonUISync();
	void EscortStartPath(STreasureHuntInstance& inst, LPCHARACTER pkGoblin);
	void EscortWalkToCurrentWaypoint(STreasureHuntInstance& inst, LPCHARACTER pkGoblin);
	void EscortRedirectSeamless(STreasureHuntInstance& inst, LPCHARACTER pkGoblin);
	void EscortEnterFight(STreasureHuntInstance& inst, LPCHARACTER pkGoblin, DWORD dwNow);
	bool EscortTryWaypointArrival(STreasureHuntInstance& inst, LPCHARACTER pkGoblin, DWORD dwNow, bool bMoveLegFinished = false);
	bool EscortProcessArrival(STreasureHuntInstance& inst, LPCHARACTER pkGoblin, DWORD dwNow);
	bool EscortTriggerWaypointArrival(STreasureHuntInstance& inst, LPCHARACTER pkGoblin, DWORD dwNow);
	void EscortCancelArrivalEvent(STreasureHuntInstance& inst);
	void CancelFailLeaveEvent(STreasureHuntInstance& inst);
	void ScheduleGoblinFailLeave(LPCHARACTER ch, STreasureHuntInstance& inst);
	void SendDungeonClearState(LPCHARACTER ch);
#if defined(__ENTITY_PRELOADING__)
	void SendWaveMobPreload(LPCHARACTER ch);
#endif
	void EscortScheduleArrivalEvent(STreasureHuntInstance& inst, DWORD dwDurationMs);
	void EscortHandoffChestPhase(STreasureHuntInstance& inst, LPCHARACTER pkGoblin, LPCHARACTER pkOwner);
	void RecordChestProtection(LPCHARACTER ch);
	bool EscortAdvanceToNextPath(STreasureHuntInstance& inst);
	void TeleportPlayerAndGoblinToSpawn(STreasureHuntInstance& inst, LPCHARACTER pkOwner, LPCHARACTER pkGoblin);
	void EscortResumeAfterChestFail(STreasureHuntInstance& inst, LPCHARACTER pkOwner, LPCHARACTER pkGoblin);
	void EscortGoblinResyncAfterWarp(LPCHARACTER pkGoblin) const;
	void EscortTryOwnerViewResync(STreasureHuntInstance& inst, LPCHARACTER pkOwner, LPCHARACTER pkGoblin, DWORD dwNow);
	void PlayChestGlowEffect(STreasureHuntInstance& inst);
	void EscortGoblinPlayWait(LPCHARACTER pkGoblin) const;
	void EscortGoblinPlayWait1(LPCHARACTER pkGoblin) const;
	void EscortGoblinStopSynced(LPCHARACTER pkGoblin) const;
	float EscortGetWalkPxps(LPCHARACTER pkGoblin) const;
	void EscortAdvance(STreasureHuntInstance& inst, LPCHARACTER pkGoblin);
	bool EscortTryCompleteFight(STreasureHuntInstance& inst, LPCHARACTER pkGoblin);
	void EscortSpawnWave(STreasureHuntInstance& inst, LPCHARACTER pkGoblin);
	void EscortPurgeWaveMobs(STreasureHuntInstance& inst);
	bool EscortPollWave(STreasureHuntInstance& inst, LPCHARACTER pkOwner);
	void GoblinChat(LPCHARACTER pkGoblin, const char* szMsg) const;
	const SWaypoint* GetCurrentWaypoint(const STreasureHuntInstance& inst) const;

	void SendP2PPacket(const TPacketGGTreasureHunt& pack);
	void DungeonCore_HandleEnterRequest(const TPacketGGTreasureHunt* p);
	void DungeonCore_HandleLeaveRequest(const TPacketGGTreasureHunt* p);
	void DungeonCore_HandleCleanup(const TPacketGGTreasureHunt* p);
	void DungeonCore_HandleForceClose();
	void NormalCore_HandleEnterReply(const TPacketGGTreasureHunt* p);
	void ClearDungeonQuestFlags(LPCHARACTER ch);
	void ResetPlayerEventState(LPCHARACTER ch);
	void ResetGlobalRewardPools();
	void UpdateTreasureHuntRanking(LPCHARACTER ch);
	void SyncPlayerEventGeneration(LPCHARACTER ch);
	int GetEventGeneration() const;
	int GetLastClosedGeneration() const;
	bool HasTreasureHuntProgress(LPCHARACTER ch) const;

private:
	std::map<DWORD, STreasureHuntInstance> m_mapInstances;

	SPathLayout m_paths[TREASURE_HUNT_PATH_MAX];
	bool m_bConfigLoaded;
	bool m_bDungeonTxtLoaded;
	std::string m_stDungeonTxtPath;
	std::string m_stTreasureHuntTxtPath;

	DWORD m_waveMobPool[TREASURE_HUNT_MONSTER_POOL_MAX];
	BYTE m_waveMobPoolSize;

	STreasureHuntRewardEntry m_rewardTable[TREASURE_HUNT_REWARD_LIST_COUNT];
	bool m_bMetaConfigLoaded;

	STreasureHuntRoundCfg m_roundRewards[TREASURE_HUNT_MAX_ROUND];
	bool m_bRoundRewardsLoaded;

	struct SPendingMapDestroy
	{
		long lMapIndex;
		int iDestroyPulse;
	};

	std::vector<SPendingMapDestroy> m_vecPendingDestroyMaps;
};

#endif
