#include "StdAfx.h"
#include "PythonNetworkStream.h"
#include "NetworkActorManager.h"
#include "PythonBackground.h"

#include "PythonApplication.h"
#include "AbstractPlayer.h"
#include "../GameLib/ActorInstance.h"

#include "InstanceBase.h"

void CPythonNetworkStream::__GlobalPositionToLocalPosition(LONG& rGlobalX, LONG& rGlobalY)
{
	CPythonBackground& rkBgMgr = CPythonBackground::Instance();
	rkBgMgr.GlobalPositionToLocalPosition(rGlobalX, rGlobalY);
}

void CPythonNetworkStream::__LocalPositionToGlobalPosition(LONG& rLocalX, LONG& rLocalY)
{
	CPythonBackground& rkBgMgr = CPythonBackground::Instance();
	rkBgMgr.LocalPositionToGlobalPosition(rLocalX, rLocalY);
}

bool CPythonNetworkStream::__CanActMainInstance()
{
	CPythonCharacterManager& rkChrMgr = CPythonCharacterManager::Instance();
	CInstanceBase* pkInstMain = rkChrMgr.GetMainInstancePtr();
	if (!pkInstMain)
		return false;

	return pkInstMain->CanAct();
}

void CPythonNetworkStream::__ClearNetworkActorManager()
{
	m_rokNetActorMgr->Destroy();
}

void __SetWeaponPower(IAbstractPlayer& rkPlayer, DWORD dwWeaponID)
{
	DWORD minPower = 0;
	DWORD maxPower = 0;
	DWORD minMagicPower = 0;
	DWORD maxMagicPower = 0;
	DWORD addPower = 0;

	CItemData* pkWeapon;
	if (CItemManager::Instance().GetItemDataPointer(CPythonPlayer::Instance().GetItemIndex(TItemPos(INVENTORY, c_Equipment_Weapon)), &pkWeapon))
	{
		if (pkWeapon->GetType() == CItemData::ITEM_TYPE_WEAPON)
		{
#if defined(ENABLE_ITEM_VALUE10)
			if (pkWeapon->GetNewSocketValue(0) != 0 && pkWeapon->GetNewSocketValue(1) != 0 && pkWeapon->GetNewSocketValue(2) != 0 && pkWeapon->GetNewSocketValue(3) != 0)
			{
				minPower = CPythonPlayer::Instance().GetItemMinMaxValue(TItemPos(INVENTORY, c_Equipment_Weapon), 2);
				maxPower = CPythonPlayer::Instance().GetItemMinMaxValue(TItemPos(INVENTORY, c_Equipment_Weapon), 3);
				minMagicPower = CPythonPlayer::Instance().GetItemMinMaxValue(TItemPos(INVENTORY, c_Equipment_Weapon), 0);
				maxMagicPower = CPythonPlayer::Instance().GetItemMinMaxValue(TItemPos(INVENTORY, c_Equipment_Weapon), 1);
			}
			else if (pkWeapon->GetNewSocketValue(0) != 0 && pkWeapon->GetNewSocketValue(1))
			{
				minPower = pkWeapon->GetValue(3);
				maxPower = pkWeapon->GetValue(4);
				minMagicPower = CPythonPlayer::Instance().GetItemMinMaxValue(TItemPos(INVENTORY, c_Equipment_Weapon), 0);
				maxMagicPower = CPythonPlayer::Instance().GetItemMinMaxValue(TItemPos(INVENTORY, c_Equipment_Weapon), 1);

			}
			else if (pkWeapon->GetNewSocketValue(2) != 0 && pkWeapon->GetNewSocketValue(3))
			{
				minPower = CPythonPlayer::Instance().GetItemMinMaxValue(TItemPos(INVENTORY, c_Equipment_Weapon), 2);
				maxPower = CPythonPlayer::Instance().GetItemMinMaxValue(TItemPos(INVENTORY, c_Equipment_Weapon), 3);
				minMagicPower = pkWeapon->GetValue(1);
				maxMagicPower = pkWeapon->GetValue(2);
			}
			else
			{
				minPower = pkWeapon->GetValue(3);
				maxPower = pkWeapon->GetValue(4);
				minMagicPower = pkWeapon->GetValue(1);
				maxMagicPower = pkWeapon->GetValue(2);
			}
#else
			minPower = pkWeapon->GetValue(3);
			maxPower = pkWeapon->GetValue(4);
			minMagicPower = pkWeapon->GetValue(1);
			maxMagicPower = pkWeapon->GetValue(2);
#endif
			addPower = pkWeapon->GetValue(5);
		}
#if defined(ENABLE_WEAPON_COSTUME_SYSTEM)
		else if (pkWeapon->GetType() == CItemData::ITEM_TYPE_COSTUME)
		{
			dwWeaponID = rkPlayer.GetItemIndex(TItemPos(INVENTORY, c_Equipment_Weapon));

			CItemData* pkWeaponReal;
			if (CItemManager::Instance().GetItemDataPointer(dwWeaponID, &pkWeaponReal))
			{
				if (pkWeaponReal->GetType() == CItemData::ITEM_TYPE_WEAPON)
				{
					minPower = pkWeaponReal->GetValue(3);
					maxPower = pkWeaponReal->GetValue(4);
					minMagicPower = pkWeaponReal->GetValue(1);
					maxMagicPower = pkWeaponReal->GetValue(2);
					addPower = pkWeaponReal->GetValue(5);
				}
			}
		}
#endif
	}

	rkPlayer.SetWeaponPower(minPower, maxPower, minMagicPower, maxMagicPower, addPower);
}

bool IsInvisibleRace(WORD raceNum)
{
	switch (raceNum)
	{
	case 20025:
	case 20038:
	case 20039:
		return true;
	default:
		return false;
	}
}

// NPC Types
bool IsNPCType(BYTE bType)
{
	switch (bType)
	{
	case CActorInstance::TYPE_NPC:
	case CActorInstance::TYPE_HORSE:
#if defined(ENABLE_GROWTH_PET_SYSTEM)
	case CActorInstance::TYPE_PET:
#endif
	case CActorInstance::TYPE_PET_PAY:
		return true;
	default:
		return false;
	}
}


static SNetworkActorData s_kNetActorData;

bool CPythonNetworkStream::RecvCharacterAppendPacket()
{
	TPacketGCCharacterAdd chrAddPacket;
	if (!Recv(sizeof(chrAddPacket), &chrAddPacket))
		return false;

	__GlobalPositionToLocalPosition(chrAddPacket.x, chrAddPacket.y);

	SNetworkActorData kNetActorData;
	kNetActorData.m_bType = chrAddPacket.bType;
	kNetActorData.m_dwMovSpd = chrAddPacket.bMovingSpeed;
	kNetActorData.m_dwAtkSpd = chrAddPacket.bAttackSpeed;
	kNetActorData.m_dwRace = chrAddPacket.wRaceNum;

	kNetActorData.m_dwStateFlags = chrAddPacket.bStateFlag;
	kNetActorData.m_dwVID = chrAddPacket.dwVID;
	kNetActorData.m_fRot = chrAddPacket.angle;

	kNetActorData.m_stName = "";

	kNetActorData.m_kAffectFlags.CopyData(0, sizeof(chrAddPacket.dwAffectFlag[0]), &chrAddPacket.dwAffectFlag[0]);
	kNetActorData.m_kAffectFlags.CopyData(32, sizeof(chrAddPacket.dwAffectFlag[1]), &chrAddPacket.dwAffectFlag[1]);

	kNetActorData.SetPosition(chrAddPacket.x, chrAddPacket.y);

	kNetActorData.m_sAlignment = 0; /*chrAddPacket.sAlignment*/
	kNetActorData.m_byPKMode = 0; /*chrAddPacket.bPKMode*/
	kNetActorData.m_dwGuildID = 0; /*chrAddPacket.dwGuild*/
	kNetActorData.m_dwEmpireID = 0; /*chrAddPacket.bEmpire*/
	kNetActorData.m_dwArmor = 0; /*chrAddPacket.awPart[CHR_EQUIPPART_ARMOR]*/
	kNetActorData.m_dwWeapon = 0; /*chrAddPacket.awPart[CHR_EQUIPPART_WEAPON]*/
	kNetActorData.m_dwHair = 0; /*chrAddPacket.awPart[CHR_EQUIPPART_HAIR]*/
#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
	kNetActorData.m_dwAcce = 0; /*chrAddPacket.awPart[CHR_EQUIPPART_ACCE]*/
#endif
#if defined(ENABLE_AURA_COSTUME_SYSTEM)
	kNetActorData.m_dwAura = 0; /*chrAddPacket.awPart[CHR_EQUIPPART_AURA]*/
#endif
	kNetActorData.m_dwMountVnum = 0; /*chrAddPacket.dwMountVnum*/
#if defined(ENABLE_QUIVER_SYSTEM)
	kNetActorData.m_dwArrow = 0; /*chrAddPacket.dwArrow*/
#endif
#if defined(ENABLE_GUILD_LEADER_GRADE_NAME)
	kNetActorData.m_bGuildLeaderGrade = 0;
#endif
	kNetActorData.m_bLanguage = 0;
#if defined(ENABLE_REFINE_ELEMENT)
	kNetActorData.m_bRefineElementType = 0;
#endif

#if defined(WJ_SHOW_MOB_INFO)
	kNetActorData.m_dwLevel = chrAddPacket.dwLevel;
	kNetActorData.m_dwAIFlag = chrAddPacket.dwAIFlag;
#else
	kNetActorData.m_dwLevel = 0;
#endif

	if (kNetActorData.m_bType != CActorInstance::TYPE_PC && !IsNPCType(kNetActorData.m_bType))
	{
		const char* c_szName;
		CPythonNonPlayer& rkNonPlayer = CPythonNonPlayer::Instance();
		if (rkNonPlayer.GetName(kNetActorData.m_dwRace, &c_szName))
			kNetActorData.m_stName = c_szName;
		// else
			// kNetActorData.m_stName=chrAddPacket.name;

		__RecvCharacterAppendPacket(&kNetActorData);
	}
	else
	{
		s_kNetActorData = kNetActorData;
	}

	return true;
}

bool CPythonNetworkStream::RecvCharacterAdditionalInfo()
{
	TPacketGCCharacterAdditionalInfo chrInfoPacket;
	if (!Recv(sizeof(chrInfoPacket), &chrInfoPacket))
		return false;

	SNetworkActorData kNetActorData = s_kNetActorData;
	if (IsInvisibleRace(kNetActorData.m_dwRace))
		return true;

	if (kNetActorData.m_dwVID == chrInfoPacket.dwVID)
	{
		const char* c_szName;
		if (IsNPCType(kNetActorData.m_bType) && kNetActorData.m_dwRace != 30000 && kNetActorData.m_bType != CActorInstance::TYPE_PET)
		{
			if (kNetActorData.m_bType == CActorInstance::TYPE_HORSE || kNetActorData.m_bType == CActorInstance::TYPE_PET_PAY)
			{
				char szName[255 + 1];
				if (CPythonNonPlayer::Instance().GetName(kNetActorData.m_dwRace, &c_szName))
					sprintf(szName, "%s - %s", chrInfoPacket.name, c_szName);
				else
					sprintf(szName, "%s", chrInfoPacket.name);
				kNetActorData.m_stName = szName;
			}
			else
			{
				if (CPythonNonPlayer::Instance().GetName(kNetActorData.m_dwRace, &c_szName))
					kNetActorData.m_stName = c_szName;
				else
					kNetActorData.m_stName = chrInfoPacket.name;
			}
		}
		else
			kNetActorData.m_stName = chrInfoPacket.name;
		kNetActorData.m_dwGuildID = chrInfoPacket.dwGuildID;
		kNetActorData.m_dwLevel = chrInfoPacket.dwLevel;
#if defined(ENABLE_CONQUEROR_LEVEL)
		kNetActorData.m_dwConquerorLevel = chrInfoPacket.dwConquerorLevel;
#endif
		kNetActorData.m_sAlignment = chrInfoPacket.sAlignment;
		kNetActorData.m_byPKMode = chrInfoPacket.bPKMode;
		kNetActorData.m_dwGuildID = chrInfoPacket.dwGuildID;
		kNetActorData.m_dwEmpireID = chrInfoPacket.bEmpire;
		kNetActorData.m_dwArmor = chrInfoPacket.awPart[CHR_EQUIPPART_ARMOR];
		kNetActorData.m_dwWeapon = chrInfoPacket.awPart[CHR_EQUIPPART_WEAPON];
		kNetActorData.m_dwHair = chrInfoPacket.awPart[CHR_EQUIPPART_HAIR];
#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
		kNetActorData.m_dwAcce = chrInfoPacket.awPart[CHR_EQUIPPART_ACCE];
#endif
#if defined(ENABLE_AURA_COSTUME_SYSTEM)
		kNetActorData.m_dwAura = chrInfoPacket.awPart[CHR_EQUIPPART_AURA];
#endif
#if defined(ENABLE_QUIVER_SYSTEM)
		kNetActorData.m_dwArrow = chrInfoPacket.dwArrow;
#endif
		kNetActorData.m_dwMountVnum = chrInfoPacket.dwMountVnum;
#if defined(ENABLE_GUILD_LEADER_GRADE_NAME)
		kNetActorData.m_bGuildLeaderGrade = chrInfoPacket.bGuildLeaderGrade;
#endif
#if defined(ENABLE_GENDER_ALIGNMENT)
		kNetActorData.m_bJob = chrInfoPacket.bJob;
#endif

		kNetActorData.m_bLanguage = chrInfoPacket.bLanguage;
#if defined(ENABLE_REFINE_ELEMENT)
		kNetActorData.m_bRefineElementType = chrInfoPacket.bRefineElementType;
#endif

		__RecvCharacterAppendPacket(&kNetActorData);
	}
	else
	{
		TraceError("TPacketGCCharacterAdditionalInfo name=%s vid=%d race=%d Error", chrInfoPacket.name, chrInfoPacket.dwVID, kNetActorData.m_dwRace);
	}
	return true;
}

bool CPythonNetworkStream::RecvCharacterAppendPacketNew()
{
	TraceError("TPacketGCCharacterAdd2");
	TPacketGCCharacterAdd2 chrAddPacket;
	if (!Recv(sizeof(chrAddPacket), &chrAddPacket))
		return false;
	if (IsInvisibleRace(chrAddPacket.wRaceNum))
		return true;

	__GlobalPositionToLocalPosition(chrAddPacket.x, chrAddPacket.y);

	SNetworkActorData kNetActorData;
	kNetActorData.m_dwLevel = 0;
	kNetActorData.m_bType = chrAddPacket.bType;
	kNetActorData.m_dwGuildID = chrAddPacket.dwGuild;
	kNetActorData.m_dwEmpireID = chrAddPacket.bEmpire;
	kNetActorData.m_dwMovSpd = chrAddPacket.bMovingSpeed;
	kNetActorData.m_dwAtkSpd = chrAddPacket.bAttackSpeed;
	kNetActorData.m_dwRace = chrAddPacket.wRaceNum;
	kNetActorData.m_dwArmor = chrAddPacket.awPart[CHR_EQUIPPART_ARMOR];
	kNetActorData.m_dwWeapon = chrAddPacket.awPart[CHR_EQUIPPART_WEAPON];
	kNetActorData.m_dwHair = chrAddPacket.awPart[CHR_EQUIPPART_HAIR];
#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
	kNetActorData.m_dwAcce = chrAddPacket.awPart[CHR_EQUIPPART_ACCE];
#endif
#if defined(ENABLE_QUIVER_SYSTEM)
	kNetActorData.m_dwArrow = chrAddPacket.dwArrow;
#endif
	kNetActorData.m_dwStateFlags = chrAddPacket.bStateFlag;
	kNetActorData.m_dwVID = chrAddPacket.dwVID;
	kNetActorData.m_dwMountVnum = chrAddPacket.dwMountVnum;
#if defined(ENABLE_GUILD_LEADER_GRADE_NAME)
	kNetActorData.m_bGuildLeaderGrade = chrAddPacket.bGuildLeaderGrade;
#endif
	kNetActorData.m_fRot = chrAddPacket.angle;
	kNetActorData.m_kAffectFlags.CopyData(0, sizeof(chrAddPacket.dwAffectFlag[0]), &chrAddPacket.dwAffectFlag[0]);
	kNetActorData.m_kAffectFlags.CopyData(32, sizeof(chrAddPacket.dwAffectFlag[1]), &chrAddPacket.dwAffectFlag[1]);
	kNetActorData.SetPosition(chrAddPacket.x, chrAddPacket.y);
	kNetActorData.m_sAlignment = chrAddPacket.sAlignment;
	kNetActorData.m_byPKMode = chrAddPacket.bPKMode;
	kNetActorData.m_stName = chrAddPacket.name;
	__RecvCharacterAppendPacket(&kNetActorData);

	return true;
}

bool CPythonNetworkStream::RecvCharacterUpdatePacket()
{
	TPacketGCCharacterUpdate chrUpdatePacket;
	if (!Recv(sizeof(chrUpdatePacket), &chrUpdatePacket))
		return false;

	SNetworkUpdateActorData kNetUpdateActorData;
	kNetUpdateActorData.m_dwGuildID = chrUpdatePacket.dwGuildID;
	kNetUpdateActorData.m_dwMovSpd = chrUpdatePacket.bMovingSpeed;
	kNetUpdateActorData.m_dwAtkSpd = chrUpdatePacket.bAttackSpeed;
	kNetUpdateActorData.m_dwArmor = chrUpdatePacket.awPart[CHR_EQUIPPART_ARMOR];
	kNetUpdateActorData.m_dwWeapon = chrUpdatePacket.awPart[CHR_EQUIPPART_WEAPON];
	kNetUpdateActorData.m_dwHair = chrUpdatePacket.awPart[CHR_EQUIPPART_HAIR];
#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
	kNetUpdateActorData.m_dwAcce = chrUpdatePacket.awPart[CHR_EQUIPPART_ACCE];
#endif
#if defined(ENABLE_AURA_COSTUME_SYSTEM)
	kNetUpdateActorData.m_dwAura = chrUpdatePacket.awPart[CHR_EQUIPPART_AURA];
#endif
#if defined(ENABLE_QUIVER_SYSTEM)
	kNetUpdateActorData.m_dwArrow = chrUpdatePacket.dwArrow;
#endif
	kNetUpdateActorData.m_dwVID = chrUpdatePacket.dwVID;
	kNetUpdateActorData.m_kAffectFlags.CopyData(0, sizeof(chrUpdatePacket.dwAffectFlag[0]), &chrUpdatePacket.dwAffectFlag[0]);
	kNetUpdateActorData.m_kAffectFlags.CopyData(32, sizeof(chrUpdatePacket.dwAffectFlag[1]), &chrUpdatePacket.dwAffectFlag[1]);
	kNetUpdateActorData.m_sAlignment = chrUpdatePacket.sAlignment;
	kNetUpdateActorData.m_byPKMode = chrUpdatePacket.bPKMode;
	kNetUpdateActorData.m_dwStateFlags = chrUpdatePacket.bStateFlag;
	kNetUpdateActorData.m_dwMountVnum = chrUpdatePacket.dwMountVnum;
#if defined(ENABLE_GUILD_LEADER_GRADE_NAME)
	kNetUpdateActorData.m_bGuildLeaderGrade = chrUpdatePacket.bGuildLeaderGrade;
#endif
	kNetUpdateActorData.m_dwLevel = chrUpdatePacket.dwLevel;
#if defined(ENABLE_CONQUEROR_LEVEL)
	kNetUpdateActorData.m_dwConquerorLevel = chrUpdatePacket.dwConquerorLevel;
#endif

	kNetUpdateActorData.m_bLanguage = chrUpdatePacket.bLanguage;
#if defined(ENABLE_REFINE_ELEMENT)
	kNetUpdateActorData.m_bRefineElementType = chrUpdatePacket.bRefineElementType;
#endif

	__RecvCharacterUpdatePacket(&kNetUpdateActorData);

	return true;
}

bool CPythonNetworkStream::RecvCharacterUpdatePacketNew()
{
	TPacketGCCharacterUpdate2 chrUpdatePacket;
	if (!Recv(sizeof(chrUpdatePacket), &chrUpdatePacket))
		return false;

	SNetworkUpdateActorData kNetUpdateActorData;
	kNetUpdateActorData.m_dwGuildID = chrUpdatePacket.dwGuildID;
	kNetUpdateActorData.m_dwMovSpd = chrUpdatePacket.bMovingSpeed;
	kNetUpdateActorData.m_dwAtkSpd = chrUpdatePacket.bAttackSpeed;
	kNetUpdateActorData.m_dwArmor = chrUpdatePacket.awPart[CHR_EQUIPPART_ARMOR];
	kNetUpdateActorData.m_dwWeapon = chrUpdatePacket.awPart[CHR_EQUIPPART_WEAPON];
	kNetUpdateActorData.m_dwHair = chrUpdatePacket.awPart[CHR_EQUIPPART_HAIR];
#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
	kNetUpdateActorData.m_dwAcce = chrUpdatePacket.awPart[CHR_EQUIPPART_ACCE];
#endif
#if defined(ENABLE_QUIVER_SYSTEM)
	kNetUpdateActorData.m_dwArrow = chrUpdatePacket.dwArrow;
#endif
	kNetUpdateActorData.m_dwVID = chrUpdatePacket.dwVID;
	kNetUpdateActorData.m_kAffectFlags.CopyData(0, sizeof(chrUpdatePacket.dwAffectFlag[0]), &chrUpdatePacket.dwAffectFlag[0]);
	kNetUpdateActorData.m_kAffectFlags.CopyData(32, sizeof(chrUpdatePacket.dwAffectFlag[1]), &chrUpdatePacket.dwAffectFlag[1]);
	kNetUpdateActorData.m_sAlignment = chrUpdatePacket.sAlignment;
	kNetUpdateActorData.m_byPKMode = chrUpdatePacket.bPKMode;
	kNetUpdateActorData.m_dwStateFlags = chrUpdatePacket.bStateFlag;
	kNetUpdateActorData.m_dwMountVnum = chrUpdatePacket.dwMountVnum;
#if defined(ENABLE_GUILD_LEADER_GRADE_NAME)
	kNetUpdateActorData.m_bGuildLeaderGrade = chrUpdatePacket.bGuildLeaderGrade;
#endif
	kNetUpdateActorData.m_dwLevel = chrUpdatePacket.dwLevel;
#if defined(ENABLE_CONQUEROR_LEVEL)
	// Unused struct
	//kNetUpdateActorData.m_dwConquerorLevel = chrUpdatePacket.dwConquerorLevel;
#endif

	__RecvCharacterUpdatePacket(&kNetUpdateActorData);

	return true;
}

void CPythonNetworkStream::__RecvCharacterAppendPacket(SNetworkActorData* pkNetActorData)
{
	IAbstractPlayer& rkPlayer = IAbstractPlayer::GetSingleton();
	if (rkPlayer.IsMainCharacterIndex(pkNetActorData->m_dwVID))
	{
		rkPlayer.SetRace(pkNetActorData->m_dwRace);

		__SetWeaponPower(rkPlayer, pkNetActorData->m_dwWeapon);

		if (rkPlayer.NEW_GetMainActorPtr())
		{
			CPythonBackground::Instance().Update(pkNetActorData->m_lCurX, pkNetActorData->m_lCurY, 0.0f);
			CPythonCharacterManager::Instance().Update();
			{
				std::string strMapName = CPythonBackground::Instance().GetWarpMapName();
				if (strMapName == "metin2_map_deviltower1")
					__ShowMapName(pkNetActorData->m_lCurX, pkNetActorData->m_lCurY);
			}
		}
		else
		{
			__ShowMapName(pkNetActorData->m_lCurX, pkNetActorData->m_lCurY);
#if defined(ENABLE_SUNGMA_ATTR)
			__SungMaAttrInfoProcess();
#endif
		}
	}

	m_rokNetActorMgr->AppendActor(*pkNetActorData);

	if (GetMainActorVID() == pkNetActorData->m_dwVID)
	{
		rkPlayer.SetTarget(0);
		if (m_bComboSkillFlag)
			rkPlayer.SetComboSkillFlag(m_bComboSkillFlag);

		__SetGuildID(pkNetActorData->m_dwGuildID);
		//CPythonApplication::Instance().SkipRenderBuffering(10000);
	}
}

void CPythonNetworkStream::__RecvCharacterUpdatePacket(SNetworkUpdateActorData* pkNetUpdateActorData)
{
	m_rokNetActorMgr->UpdateActor(*pkNetUpdateActorData);

	IAbstractPlayer& rkPlayer = IAbstractPlayer::GetSingleton();
	if (rkPlayer.IsMainCharacterIndex(pkNetUpdateActorData->m_dwVID))
	{
		__SetGuildID(pkNetUpdateActorData->m_dwGuildID);
		__SetWeaponPower(rkPlayer, pkNetUpdateActorData->m_dwWeapon);

		__RefreshStatus();
		__RefreshAlignmentWindow();
		__RefreshEquipmentWindow();
		__RefreshInventoryWindow();

#if defined(ENABLE_IMPROVED_LOGOUT_POINTS)
		m_akSimplePlayerInfo[m_dwSelectedCharacterIndex].wHairPart = pkNetUpdateActorData->m_dwHair;
		m_akSimplePlayerInfo[m_dwSelectedCharacterIndex].wMainPart = pkNetUpdateActorData->m_dwArmor;
	#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
		m_akSimplePlayerInfo[m_dwSelectedCharacterIndex].wAccePart = pkNetUpdateActorData->m_dwAcce;
	#endif
	#if defined(ENABLE_AURA_COSTUME_SYSTEM)
		m_akSimplePlayerInfo[m_dwSelectedCharacterIndex].wAuraPart = pkNetUpdateActorData->m_dwAura;
	#endif
#endif
	}
	else
	{
		rkPlayer.NotifyCharacterUpdate(pkNetUpdateActorData->m_dwVID);
	}
}

bool CPythonNetworkStream::RecvCharacterDeletePacket()
{
	TPacketGCCharacterDelete chrDelPacket;

	if (!Recv(sizeof(chrDelPacket), &chrDelPacket))
	{
		TraceError("CPythonNetworkStream::RecvCharacterDeletePacket - Recv Error");
		return false;
	}

	m_rokNetActorMgr->RemoveActor(chrDelPacket.dwVID);

	PyCallClassMemberFunc(m_apoPhaseWnd[PHASE_WINDOW_GAME],
		"BINARY_PrivateShop_Disappear",
		Py_BuildValue("(i)", chrDelPacket.dwVID)
	);

	return true;
}

bool CPythonNetworkStream::RecvCharacterMovePacket()
{
	TPacketGCMove kMovePacket;
	if (!Recv(sizeof(TPacketGCMove), &kMovePacket))
	{
		Tracen("CPythonNetworkStream::RecvCharacterMovePacket - PACKET READ ERROR");
		return false;
	}

	__GlobalPositionToLocalPosition(kMovePacket.lX, kMovePacket.lY);

	SNetworkMoveActorData kNetMoveActorData;
	kNetMoveActorData.m_dwArg = kMovePacket.bArg;
	kNetMoveActorData.m_dwFunc = kMovePacket.bFunc;
	kNetMoveActorData.m_dwTime = kMovePacket.dwTime;
	kNetMoveActorData.m_dwVID = kMovePacket.dwVID;
	kNetMoveActorData.m_fRot = kMovePacket.bRot * 5.0f;
	kNetMoveActorData.m_lPosX = kMovePacket.lX;
	kNetMoveActorData.m_lPosY = kMovePacket.lY;
	kNetMoveActorData.m_dwDuration = kMovePacket.dwDuration;

	m_rokNetActorMgr->MoveActor(kNetMoveActorData);

	return true;
}

bool CPythonNetworkStream::RecvOwnerShipPacket()
{
	TPacketGCOwnership kPacketOwnership;

	if (!Recv(sizeof(kPacketOwnership), &kPacketOwnership))
		return false;

	m_rokNetActorMgr->SetActorOwner(kPacketOwnership.dwOwnerVID, kPacketOwnership.dwVictimVID);

	return true;
}

bool CPythonNetworkStream::RecvSyncPositionPacket()
{
	TPacketGCSyncPosition kPacketSyncPos;
	if (!Recv(sizeof(kPacketSyncPos), &kPacketSyncPos))
		return false;

	TPacketGCSyncPositionElement kSyncPos;

	UINT uSyncPosCount = (kPacketSyncPos.wSize - sizeof(kPacketSyncPos)) / sizeof(kSyncPos);
	for (UINT iSyncPos = 0; iSyncPos < uSyncPosCount; ++iSyncPos)
	{
		if (!Recv(sizeof(TPacketGCSyncPositionElement), &kSyncPos))
			return false;

#ifdef __MOVIE_MODE__
		return true;
#endif __MOVIE_MODE__

		//Tracenf("CPythonNetworkStream::RecvSyncPositionPacket %d (%d, %d)", kSyncPos.dwVID, kSyncPos.lX, kSyncPos.lY);

		__GlobalPositionToLocalPosition(kSyncPos.lX, kSyncPos.lY);
		m_rokNetActorMgr->SyncActor(kSyncPos.dwVID, kSyncPos.lX, kSyncPos.lY);

		/*
		CPythonCharacterManager & rkChrMgr = CPythonCharacterManager::Instance();
		CInstanceBase * pkChrInst = rkChrMgr.GetInstancePtr(kSyncPos.dwVID);

		if (pkChrInst)
		{
			pkChrInst->NEW_SyncPixelPosition(kSyncPos.lX, kSyncPos.lY);
		}
		*/
	}

	return true;
}

/*
bool CPythonNetworkStream::RecvCharacterAppendPacket()
{
	TPacketGCCharacterAdd chrAddPacket;

	if (!Recv(sizeof(chrAddPacket), &chrAddPacket))
		return false;

	__GlobalPositionToLocalPosition(chrAddPacket.lX, chrAddPacket.lY);

	SNetworkActorData kNetActorData;
	kNetActorData.m_dwGuildID=chrAddPacket.dwGuild;
	kNetActorData.m_dwEmpireID=chrAddPacket.bEmpire;
	kNetActorData.m_dwMovSpd=chrAddPacket.bMovingSpeed;
	kNetActorData.m_dwAtkSpd=chrAddPacket.bAttackSpeed;
	kNetActorData.m_dwRace=chrAddPacket.wRaceNum;
	kNetActorData.m_dwShape=chrAddPacket.parts[CRaceData::PART_MAIN];
	kNetActorData.m_dwStateFlags=chrAddPacket.bStateFlag;
	kNetActorData.m_dwVID=chrAddPacket.dwVID;
	kNetActorData.m_dwWeapon=chrAddPacket.parts[CRaceData::PART_WEAPON];
	kNetActorData.m_fRot=chrAddPacket.angle;
	kNetActorData.m_kAffectFlags.CopyData(0, sizeof(chrAddPacket.dwAffectFlag[0]), &chrAddPacket.dwAffectFlag[0]);
	kNetActorData.m_kAffectFlags.CopyData(32, sizeof(chrAddPacket.dwAffectFlag[1]), &chrAddPacket.dwAffectFlag[1]);
	kNetActorData.SetPosition(chrAddPacket.lX, chrAddPacket.lY);
	kNetActorData.m_stName=chrAddPacket.name;
	__RecvCharacterAppendPacket(&kNetActorData);
	return true;
}
*/
