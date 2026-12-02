#include "StdAfx.h"
#include "PythonPlayer.h"
#include "PythonApplication.h"
#include "Locale_inc.h"

extern const DWORD c_iSkillIndex_Tongsol = 121;
extern const DWORD c_iSkillIndex_Combo = 122;
extern const DWORD c_iSkillIndex_Fishing = 123;
extern const DWORD c_iSkillIndex_Mining = 124;
extern const DWORD c_iSkillIndex_Making = 125;
extern const DWORD c_iSkillIndex_Language1 = 126;
extern const DWORD c_iSkillIndex_Language2 = 127;
extern const DWORD c_iSkillIndex_Language3 = 128;
extern const DWORD c_iSkillIndex_Polymorph = 129;
extern const DWORD c_iSkillIndex_Riding = 130;
extern const DWORD c_iSkillIndex_Summon = 131;
#if defined(ENABLE_PARTY_PROFICY)
extern const DWORD c_iSkillIndex_RoleProficiency = 133;
#endif
#if defined(ENABLE_PARTY_INSIGHT)
extern const DWORD c_iSkillIndex_Insight = 134;
#endif
#if defined(ENABLE_CONQUEROR_LEVEL)
extern const DWORD c_iSkillIndex_Hit = 246;
#endif

#if defined(ENABLE_REFINE_MSG_ADD)
enum ERefineFailType
{
	REFINE_FAIL_GRADE_DOWN,
	REFINE_FAIL_DEL_ITEM,
	REFINE_FAIL_KEEP_GRADE,
	REFINE_FAIL_MAX,
};
#endif

enum
{
	EMOTION_CLAP = 1,
	EMOTION_CHEERS_1,
	EMOTION_CHEERS_2,
	EMOTION_DANCE_1,
	EMOTION_DANCE_2,
	EMOTION_DANCE_3,
	EMOTION_DANCE_4,
	EMOTION_DANCE_5,
	EMOTION_DANCE_6,
	EMOTION_CONGRATULATION,
	EMOTION_FORGIVE,
	EMOTION_ANGRY,

	EMOTION_ATTRACTIVE,
	EMOTION_SAD,
	EMOTION_SHY,
	EMOTION_CHEERUP,
	EMOTION_BANTER,
	EMOTION_JOY,

	EMOTION_KISS = 51,
	EMOTION_FRENCH_KISS,
	EMOTION_SLAP,

};

std::map<int, CGraphicImage*> m_kMap_iEmotionIndex_pkIconImage;

extern int TWOHANDED_WEWAPON_ATT_SPEED_DECREASE_VALUE;

#if defined(ENABLE_NEW_EQUIPMENT_SYSTEM)
class CBeltInventoryHelper
{
public:
	typedef BYTE TGradeUnit;

	static TGradeUnit GetBeltGradeByRefineLevel(int refineLevel)
	{
		static TGradeUnit beltGradeByLevelTable[] =
		{
			0, // +0
			1, // +1
			1, // +2
			2, // +3
			2, // +4
			3, // +5
			4, // +6
			5, // +7
			6, // +8
			7, // +9
		};

		return beltGradeByLevelTable[refineLevel];
	}

	static const TGradeUnit* GetAvailableRuleTableByGrade()
	{
#if defined(ENABLE_BELT_INVENTORY_RENEWAL)
		static TGradeUnit availableRuleByGrade[c_Belt_Inventory_Slot_Count] = {
			1, 2, 4, 6, 8, 10,
			3, 3, 4, 6, 8, 10,
			5, 5, 5, 6, 8, 10,
			7, 7, 7, 7, 8, 10,
			9, 9, 9, 9, 9, 10,
			11, 11, 11, 11, 11, 11,
		};
#else
		static TGradeUnit availableRuleByGrade[c_Belt_Inventory_Slot_Count] = {
			1, 2, 4, 6,
			3, 3, 4, 6,
			5, 5, 5, 6,
			7, 7, 7, 7
		};
#endif

		return availableRuleByGrade;
	}

	static bool IsAvailableCell(WORD cell, int beltGrade /*int beltLevel*/)
	{
		//const TGradeUnit beltGrade = GetBeltGradeByRefineLevel(beltLevel);
		const TGradeUnit* ruleTable = GetAvailableRuleTableByGrade();

		return ruleTable[cell] <= beltGrade;
	}

};
#endif

PyObject* playerPickCloseItem(PyObject* poSelf, PyObject* poArgs)
{
	CPythonPlayer::Instance().PickCloseItem();
	return Py_BuildNone();
}

PyObject* playerPickAllCloseItems(PyObject* poSelf, PyObject* poArgs)
{
	CPythonPlayer::Instance().PickAllCloseItems();
	return Py_BuildNone();
}

PyObject* playerSetGameWindow(PyObject* poSelf, PyObject* poArgs)
{
	PyObject* pyHandle;
	if (!PyTuple_GetObject(poArgs, 0, &pyHandle))
		return Py_BadArgument();

	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();
	rkPlayer.SetGameWindow(pyHandle);
	return Py_BuildNone();
}

PyObject* playerSetQuickCameraMode(PyObject* poSelf, PyObject* poArgs)
{
	int nIsEnable;
	if (!PyTuple_GetInteger(poArgs, 0, &nIsEnable))
		return Py_BadArgument();

	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();
	rkPlayer.SetQuickCameraMode(nIsEnable ? true : false);

	return Py_BuildNone();
}

// Test Code
PyObject* playerSetMainCharacterIndex(PyObject* poSelf, PyObject* poArgs)
{
	int iVID;
	if (!PyTuple_GetInteger(poArgs, 0, &iVID))
		return Py_BuildException();

	CPythonPlayer::Instance().SetMainCharacterIndex(iVID);
	CPythonCharacterManager::Instance().SetMainInstance(iVID);

	return Py_BuildNone();
}
// Test Code

PyObject* playerGetMainCharacterIndex(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().GetMainCharacterIndex());
}

PyObject* playerGetMainCharacterName(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("s", CPythonPlayer::Instance().GetName());
}

PyObject* playerGetMainCharacterPosition(PyObject* poSelf, PyObject* poArgs)
{
	TPixelPosition kPPosMainActor;
	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();
	rkPlayer.NEW_GetMainActorPosition(&kPPosMainActor);
	return Py_BuildValue("fff", kPPosMainActor.x, kPPosMainActor.y, kPPosMainActor.z);
}

PyObject* playerIsMainCharacterIndex(PyObject* poSelf, PyObject* poArgs)
{
	int iVID;
	if (!PyTuple_GetInteger(poArgs, 0, &iVID))
		return Py_BuildException();

	return Py_BuildValue("i", CPythonPlayer::Instance().IsMainCharacterIndex(iVID));
}

PyObject* playerCanAttackInstance(PyObject* poSelf, PyObject* poArgs)
{
	int iVID;
	if (!PyTuple_GetInteger(poArgs, 0, &iVID))
		return Py_BuildException();

	CInstanceBase* pMainInstance = CPythonPlayer::Instance().NEW_GetMainActorPtr();
	CInstanceBase* pTargetInstance = CPythonCharacterManager::Instance().GetInstancePtr(iVID);
	if (!pMainInstance)
		return Py_BuildValue("i", 0);
	if (!pTargetInstance)
		return Py_BuildValue("i", 0);

	return Py_BuildValue("i", pMainInstance->IsAttackableInstance(*pTargetInstance));
}

PyObject* playerIsActingTargetEmotion(PyObject* poSelf, PyObject* poArgs)
{
	CInstanceBase* pMainInstance = CPythonPlayer::Instance().NEW_GetMainActorPtr();
	if (!pMainInstance)
		return Py_BuildValue("i", 0);

	return Py_BuildValue("i", pMainInstance->IsActingTargetEmotion());
}

PyObject* playerIsActingEmotion(PyObject* poSelf, PyObject* poArgs)
{
	CInstanceBase* pMainInstance = CPythonPlayer::Instance().NEW_GetMainActorPtr();
	if (!pMainInstance)
		return Py_BuildValue("i", 0);

	return Py_BuildValue("i", pMainInstance->IsActingEmotion());
}

PyObject* playerIsPVPInstance(PyObject* poSelf, PyObject* poArgs)
{
	int iVID;
	if (!PyTuple_GetInteger(poArgs, 0, &iVID))
		return Py_BuildException();

	CInstanceBase* pMainInstance = CPythonPlayer::Instance().NEW_GetMainActorPtr();
	CInstanceBase* pTargetInstance = CPythonCharacterManager::Instance().GetInstancePtr(iVID);
	if (!pMainInstance)
		return Py_BuildValue("i", 0);
	if (!pTargetInstance)
		return Py_BuildValue("i", 0);

	return Py_BuildValue("i", pMainInstance->IsPVPInstance(*pTargetInstance));
}

PyObject* playerIsSameEmpire(PyObject* poSelf, PyObject* poArgs)
{
	int iVID;
	if (!PyTuple_GetInteger(poArgs, 0, &iVID))
		return Py_BuildException();

	CInstanceBase* pMainInstance = CPythonPlayer::Instance().NEW_GetMainActorPtr();
	CInstanceBase* pTargetInstance = CPythonCharacterManager::Instance().GetInstancePtr(iVID);
	if (!pMainInstance)
		return Py_BuildValue("i", FALSE);
	if (!pTargetInstance)
		return Py_BuildValue("i", FALSE);

	return Py_BuildValue("i", pMainInstance->IsSameEmpire(*pTargetInstance));
}

PyObject* playerIsChallengeInstance(PyObject* poSelf, PyObject* poArgs)
{
	int iVID;
	if (!PyTuple_GetInteger(poArgs, 0, &iVID))
		return Py_BuildException();

	return Py_BuildValue("i", CPythonPlayer::Instance().IsChallengeInstance(iVID));
}

PyObject* playerIsRevengeInstance(PyObject* poSelf, PyObject* poArgs)
{
	int iVID;
	if (!PyTuple_GetInteger(poArgs, 0, &iVID))
		return Py_BuildException();

	return Py_BuildValue("i", CPythonPlayer::Instance().IsRevengeInstance(iVID));
}

PyObject* playerIsCantFightInstance(PyObject* poSelf, PyObject* poArgs)
{
	int iVID;
	if (!PyTuple_GetInteger(poArgs, 0, &iVID))
		return Py_BuildException();

	return Py_BuildValue("i", CPythonPlayer::Instance().IsCantFightInstance(iVID));
}

PyObject* playerGetCharacterDistance(PyObject* poSelf, PyObject* poArgs)
{
	int iVID;
	if (!PyTuple_GetInteger(poArgs, 0, &iVID))
		return Py_BuildException();

	CInstanceBase* pMainInstance = CPythonPlayer::Instance().NEW_GetMainActorPtr();
	CInstanceBase* pTargetInstance = CPythonCharacterManager::Instance().GetInstancePtr(iVID);
	if (!pMainInstance)
		return Py_BuildValue("f", -1.0f);
	if (!pTargetInstance)
		return Py_BuildValue("f", -1.0f);

	return Py_BuildValue("f", pMainInstance->GetDistance(pTargetInstance));
}

PyObject* playerIsInSafeArea(PyObject* poSelf, PyObject* poArgs)
{
	CInstanceBase* pMainInstance = CPythonPlayer::Instance().NEW_GetMainActorPtr();
	if (!pMainInstance)
		return Py_BuildValue("i", FALSE);

	return Py_BuildValue("i", pMainInstance->IsInSafe());
}

PyObject* playerIsMountingHorse(PyObject* poSelf, PyObject* poArgs)
{
	CInstanceBase* pMainInstance = CPythonPlayer::Instance().NEW_GetMainActorPtr();
	if (!pMainInstance)
		return Py_BuildValue("i", FALSE);

	return Py_BuildValue("i", pMainInstance->IsMountingHorse());
}

PyObject* playerIsObserverMode(PyObject* poSelf, PyObject* poArgs)
{
	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();
	return Py_BuildValue("i", rkPlayer.IsObserverMode());
}

PyObject* playerActEmotion(PyObject* poSelf, PyObject* poArgs)
{
	int iVID;
	if (!PyTuple_GetInteger(poArgs, 0, &iVID))
		return Py_BuildException();

	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();
	rkPlayer.ActEmotion(iVID);
	return Py_BuildNone();
}

PyObject* playerShowPlayer(PyObject* poSelf, PyObject* poArgs)
{
	CInstanceBase* pMainInstance = CPythonPlayer::Instance().NEW_GetMainActorPtr();
	if (pMainInstance)
		pMainInstance->GetGraphicThingInstanceRef().Show();
	return Py_BuildNone();
}

PyObject* playerHidePlayer(PyObject* poSelf, PyObject* poArgs)
{
	CInstanceBase* pMainInstance = CPythonPlayer::Instance().NEW_GetMainActorPtr();
	if (pMainInstance)
		pMainInstance->GetGraphicThingInstanceRef().Hide();
	return Py_BuildNone();
}

PyObject* playerComboAttack(PyObject* poSelf, PyObject* poArgs)
{
	CPythonPlayer::Instance().NEW_Attack();
	return Py_BuildNone();
}

PyObject* playerRegisterEffect(PyObject* poSelf, PyObject* poArgs)
{
	int iEft;
	if (!PyTuple_GetInteger(poArgs, 0, &iEft))
		return Py_BadArgument();

	char* szFileName;
	if (!PyTuple_GetString(poArgs, 1, &szFileName))
		return Py_BadArgument();

	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();
	if (!rkPlayer.RegisterEffect(iEft, szFileName, false))
		return Py_BuildException("CPythonPlayer::RegisterEffect(eEft=%d, szFileName=%s", iEft, szFileName);

	return Py_BuildNone();
}

PyObject* playerRegisterCacheEffect(PyObject* poSelf, PyObject* poArgs)
{
	int iEft;
	if (!PyTuple_GetInteger(poArgs, 0, &iEft))
		return Py_BadArgument();

	char* szFileName;
	if (!PyTuple_GetString(poArgs, 1, &szFileName))
		return Py_BadArgument();

	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();
	if (!rkPlayer.RegisterEffect(iEft, szFileName, true))
		return Py_BuildException("CPythonPlayer::RegisterEffect(eEft=%d, szFileName=%s", iEft, szFileName);

	return Py_BuildNone();
}

PyObject* playerSetAttackKeyState(PyObject* poSelf, PyObject* poArgs)
{
	int isPressed;
	if (!PyTuple_GetInteger(poArgs, 0, &isPressed))
		return Py_BuildException("playerSetAttackKeyState(isPressed) - There is no first argument");

	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();
	rkPlayer.SetAttackKeyState(isPressed ? true : false);
	return Py_BuildNone();
}

PyObject* playerSetSingleDIKKeyState(PyObject* poSelf, PyObject* poArgs)
{
	int eDIK;
	if (!PyTuple_GetInteger(poArgs, 0, &eDIK))
		return Py_BuildException("playerSetSingleDIKKeyState(eDIK, isPressed) - There is no first argument");

	int isPressed;
	if (!PyTuple_GetInteger(poArgs, 1, &isPressed))
		return Py_BuildException("playerSetSingleDIKKeyState(eDIK, isPressed) - There is no second argument");

	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();
	rkPlayer.NEW_SetSingleDIKKeyState(eDIK, isPressed ? true : false);
	return Py_BuildNone();
}

PyObject* playerEndKeyWalkingImmediately(PyObject* poSelf, PyObject* poArgs)
{
	CPythonPlayer::Instance().NEW_Stop();
	return Py_BuildNone();
}

PyObject* playerStartMouseWalking(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildNone();
}

PyObject* playerEndMouseWalking(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildNone();
}

PyObject* playerResetCameraRotation(PyObject* poSelf, PyObject* poArgs)
{
	CPythonPlayer::Instance().NEW_ResetCameraRotation();
	return Py_BuildNone();
}

PyObject* playerSetAutoCameraRotationSpeed(PyObject* poSelf, PyObject* poArgs)
{
	float fCmrRotSpd;
	if (!PyTuple_GetFloat(poArgs, 0, &fCmrRotSpd))
		return Py_BuildException();

	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();
	rkPlayer.NEW_SetAutoCameraRotationSpeed(fCmrRotSpd);
	return Py_BuildNone();
}

PyObject* playerSetMouseState(PyObject* poSelf, PyObject* poArgs)
{
	int eMBT;
	if (!PyTuple_GetInteger(poArgs, 0, &eMBT))
		return Py_BuildException();

	int eMBS;
	if (!PyTuple_GetInteger(poArgs, 1, &eMBS))
		return Py_BuildException();

	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();
	rkPlayer.NEW_SetMouseState(eMBT, eMBS);

	return Py_BuildNone();
}

PyObject* playerSetMouseFunc(PyObject* poSelf, PyObject* poArgs)
{
	int eMBT;
	if (!PyTuple_GetInteger(poArgs, 0, &eMBT))
		return Py_BuildException();

	int eMBS;
	if (!PyTuple_GetInteger(poArgs, 1, &eMBS))
		return Py_BuildException();

	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();
	rkPlayer.NEW_SetMouseFunc(eMBT, eMBS);

	return Py_BuildNone();
}

PyObject* playerGetMouseFunc(PyObject* poSelf, PyObject* poArgs)
{
	int eMBT;
	if (!PyTuple_GetInteger(poArgs, 0, &eMBT))
		return Py_BuildException();

	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();
	return Py_BuildValue("i", rkPlayer.NEW_GetMouseFunc(eMBT));
}

PyObject* playerSetMouseMiddleButtonState(PyObject* poSelf, PyObject* poArgs)
{
	int eMBS;
	if (!PyTuple_GetInteger(poArgs, 0, &eMBS))
		return Py_BuildException();

	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();
	rkPlayer.NEW_SetMouseMiddleButtonState(eMBS);

	return Py_BuildNone();
}

///////////////////////////////////////////////////////////////////////////////////////////////////

PyObject* playerGetName(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("s", CPythonPlayer::Instance().GetName());
}

PyObject* playerGetRace(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().GetRace());
}

PyObject* playerGetJob(PyObject* poSelf, PyObject* poArgs)
{
	int race = CPythonPlayer::Instance().GetRace();
	int job = RaceToJob(race);
	return Py_BuildValue("i", job);
}

PyObject* playerGetPlayTime(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().GetPlayTime());
}

PyObject* playerSetPlayTime(PyObject* poSelf, PyObject* poArgs)
{
	int iTime;
	if (!PyTuple_GetInteger(poArgs, 0, &iTime))
		return Py_BuildException();

	CPythonPlayer::Instance().SetPlayTime(iTime);
	return Py_BuildNone();
}

PyObject* playerIsSkillCoolTime(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
		return Py_BuildException();

	return Py_BuildValue("i", CPythonPlayer::Instance().IsSkillCoolTime(iSlotIndex));
}

PyObject* playerGetSkillCoolTime(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
		return Py_BuildException();

	float fCoolTime = CPythonPlayer::Instance().GetSkillCoolTime(iSlotIndex);
	float fElapsedCoolTime = CPythonPlayer::Instance().GetSkillElapsedCoolTime(iSlotIndex);
	return Py_BuildValue("ff", fCoolTime, fElapsedCoolTime);
}

PyObject* playerIsSkillActive(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
		return Py_BuildException();

	return Py_BuildValue("i", CPythonPlayer::Instance().IsSkillActive(iSlotIndex));
}

PyObject* playerUseGuildSkill(PyObject* poSelf, PyObject* poArgs)
{
	int iSkillSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iSkillSlotIndex))
		return Py_BuildException();

	CPythonPlayer::Instance().UseGuildSkill(iSkillSlotIndex);
	return Py_BuildNone();
}

PyObject* playerAffectIndexToSkillIndex(PyObject* poSelf, PyObject* poArgs)
{
	int iAffectIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iAffectIndex))
		return Py_BuildException();

	DWORD dwSkillIndex;
	if (!CPythonPlayer::Instance().AffectIndexToSkillIndex(iAffectIndex, &dwSkillIndex))
		return Py_BuildValue("i", 0);

	return Py_BuildValue("i", dwSkillIndex);
}

PyObject* playerGetEXP(PyObject* poSelf, PyObject* poArgs)
{
	DWORD dwEXP = CPythonPlayer::Instance().GetStatus(POINT_EXP);
	return Py_BuildValue("l", dwEXP);
}

PyObject* playerGetStatus(PyObject* poSelf, PyObject* poArgs)
{
	int iType;
	if (!PyTuple_GetInteger(poArgs, 0, &iType))
		return Py_BuildException();

	long iValue = CPythonPlayer::Instance().GetStatus(iType);

	if (POINT_ATT_SPEED == iType)
	{
		CInstanceBase* pInstance = CPythonPlayer::Instance().NEW_GetMainActorPtr();
		if (pInstance && (CItemData::WEAPON_TWO_HANDED == pInstance->GetWeaponType()))
		{
			iValue -= TWOHANDED_WEWAPON_ATT_SPEED_DECREASE_VALUE;
		}
	}

	return Py_BuildValue("i", iValue);
}

PyObject* playerSetStatus(PyObject* poSelf, PyObject* poArgs)
{
	int iType;
	if (!PyTuple_GetInteger(poArgs, 0, &iType))
		return Py_BuildException();

	int iValue;
	if (!PyTuple_GetInteger(poArgs, 1, &iValue))
		return Py_BuildException();

	CPythonPlayer::Instance().SetStatus(iType, iValue);
	return Py_BuildNone();
}

PyObject* playerGetElk(PyObject* poSelf, PyObject* poArgs)
{
	long long llGold = CPythonPlayer::Instance().GetStatus(POINT_GOLD);
	return PyLong_FromLongLong(llGold);
}

#if defined(ENABLE_CHEQUE_SYSTEM)
PyObject* playerGetCheque(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().GetStatus(POINT_CHEQUE));
}
#endif

#if defined(ENABLE_GEM_SYSTEM)
PyObject* playerGetGem(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().GetStatus(POINT_GEM));
}

PyObject* playerGetGemShopItemID(PyObject* poSelf, PyObject* poArgs)
{
	int iPos;
	if (!PyTuple_GetInteger(poArgs, 0, &iPos))
		return Py_BadArgument();

	const TGemShopItem* pItemData;
	CPythonPlayer::Instance().GetGemShopItemData(iPos, &pItemData);

	return Py_BuildValue("iiii", pItemData->vnum, pItemData->price, pItemData->status, pItemData->count);
}

PyObject* playerGetGemShopOpenSlotCount(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().GetGemShopOpenSlotCount());
}

PyObject* playerGetGemShopOpenSlotItemCount(PyObject* poSelf, PyObject* poArgs)
{
	int iPos;
	if (!PyTuple_GetInteger(poArgs, 0, &iPos))
		return Py_BadArgument();

	return Py_BuildValue("i", CPythonPlayer::Instance().GetGemShopOpenSlotItemCount(iPos));
}

PyObject* playerGetGemShopRefreshTime(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().GetGemShopRefreshTime());
}

PyObject* playerIsGemShopWindowOpen(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().IsOpenGemShopWindow());
}

PyObject* playerSetGemShopWindowOpen(PyObject* poSelf, PyObject* poArgs)
{
	bool bisOpenGemShopWindow = false;
	if (!PyTuple_GetBoolean(poArgs, 0, &bisOpenGemShopWindow))
		return Py_BadArgument();

	CPythonPlayer::Instance().SetOpenGemShopWindow(bisOpenGemShopWindow);

	return Py_BuildNone();
}
#endif

PyObject* playerGetGuildID(PyObject* poSelf, PyObject* poArgs)
{
	CInstanceBase* pInstance = CPythonPlayer::Instance().NEW_GetMainActorPtr();
	if (!pInstance)
		return Py_BuildValue("i", 0);
	return Py_BuildValue("i", pInstance->GetGuildID());
}

PyObject* playerGetGuildName(PyObject* poSelf, PyObject* poArgs)
{
	CInstanceBase* pInstance = CPythonPlayer::Instance().NEW_GetMainActorPtr();
	if (pInstance)
	{
		DWORD dwID = pInstance->GetGuildID();
		std::string strName;
		if (CPythonGuild::Instance().GetGuildName(dwID, &strName))
			return Py_BuildValue("s", strName.c_str());
	}
	return Py_BuildValue("s", "");
}

PyObject* playerGetAlignmentData(PyObject* poSelf, PyObject* poArgs)
{
	CInstanceBase* pInstance = CPythonPlayer::Instance().NEW_GetMainActorPtr();
	int iAlignmentPoint = 0;
	int iAlignmentGrade = 4;
	if (pInstance)
	{
		iAlignmentPoint = pInstance->GetAlignment();
		iAlignmentGrade = pInstance->GetAlignmentGrade();
	}
	return Py_BuildValue("ii", iAlignmentPoint, iAlignmentGrade);
}

PyObject* playerSetSkill(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
		return Py_BuildException();

	int iSkillIndex;
	if (!PyTuple_GetInteger(poArgs, 1, &iSkillIndex))
		return Py_BuildException();

	CPythonPlayer::Instance().SetSkill(iSlotIndex, iSkillIndex);
	return Py_BuildNone();
}

PyObject* playerGetSkillIndex(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
		return Py_BuildException();

	return Py_BuildValue("i", CPythonPlayer::Instance().GetSkillIndex(iSlotIndex));
}

PyObject* playerGetSkillSlotIndex(PyObject* poSelf, PyObject* poArgs)
{
	int iSkillIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iSkillIndex))
		return Py_BuildException();

	DWORD dwSlotIndex;
	if (!CPythonPlayer::Instance().GetSkillSlotIndex(iSkillIndex, &dwSlotIndex))
		return Py_BuildException();

	return Py_BuildValue("i", dwSlotIndex);
}

PyObject* playerGetSkillGrade(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
		return Py_BuildException();

	return Py_BuildValue("i", CPythonPlayer::Instance().GetSkillGrade(iSlotIndex));
}

PyObject* playerGetSkillLevel(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
		return Py_BuildException();

	return Py_BuildValue("i", CPythonPlayer::Instance().GetSkillLevel(iSlotIndex));
}

PyObject* playerGetSkillCurrentEfficientPercentage(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
		return Py_BuildException();

	return Py_BuildValue("f", CPythonPlayer::Instance().GetSkillCurrentEfficientPercentage(iSlotIndex));
}
PyObject* playerGetSkillNextEfficientPercentage(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
		return Py_BuildException();

	return Py_BuildValue("f", CPythonPlayer::Instance().GetSkillNextEfficientPercentage(iSlotIndex));
}

PyObject* playerClickSkillSlot(PyObject* poSelf, PyObject* poArgs)
{
	int iSkillSlot;
	if (!PyTuple_GetInteger(poArgs, 0, &iSkillSlot))
		return Py_BadArgument();

	CPythonPlayer::Instance().ClickSkillSlot(iSkillSlot);

	return Py_BuildNone();
}

PyObject* playerChangeCurrentSkillNumberOnly(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
		return Py_BadArgument();

	CPythonPlayer::Instance().ChangeCurrentSkillNumberOnly(iSlotIndex);

	return Py_BuildNone();
}

PyObject* playerClearSkillDict(PyObject* poSelf, PyObject* poArgs)
{
	CPythonPlayer::Instance().ClearSkillDict();
	return Py_BuildNone();
}

PyObject* playerMoveItem(PyObject* poSelf, PyObject* poArgs)
{
	TItemPos srcCell;
	TItemPos dstCell;
	switch (PyTuple_Size(poArgs))
	{
	case 2:
		//int iSourceSlotIndex;
		if (!PyTuple_GetInteger(poArgs, 0, &srcCell.cell))
			return Py_BuildException();
		if (!PyTuple_GetInteger(poArgs, 1, &dstCell.cell))
			return Py_BuildException();
		break;
	case 4:
		if (!PyTuple_GetByte(poArgs, 0, &srcCell.window_type))
			return Py_BuildException();
		if (!PyTuple_GetInteger(poArgs, 1, &srcCell.cell))
			return Py_BuildException();
		if (!PyTuple_GetByte(poArgs, 2, &dstCell.window_type))
			return Py_BuildException();
		if (!PyTuple_GetInteger(poArgs, 3, &dstCell.cell))
			return Py_BuildException();
	default:
		return Py_BuildException();
	}

	CPythonPlayer::Instance().MoveItemData(srcCell, dstCell);
	return Py_BuildNone();
}

PyObject* playerSendClickItemPacket(PyObject* poSelf, PyObject* poArgs)
{
	int ivid;
	if (!PyTuple_GetInteger(poArgs, 0, &ivid))
		return Py_BuildException();

	CPythonPlayer::Instance().SendClickItemPacket(ivid);
	return Py_BuildNone();
}

PyObject* playerGetItemIndex(PyObject* poSelf, PyObject* poArgs)
{
	switch (PyTuple_Size(poArgs))
	{
	case 1:
	{
		int iSlotIndex;
		if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
			return Py_BuildException();

		int ItemIndex = CPythonPlayer::Instance().GetItemIndex(TItemPos(INVENTORY, iSlotIndex));
		return Py_BuildValue("i", ItemIndex);
	}
	case 2:
	{
		TItemPos Cell;
		if (!PyTuple_GetByte(poArgs, 0, &Cell.window_type))
			return Py_BuildException();
		if (!PyTuple_GetInteger(poArgs, 1, &Cell.cell))
			return Py_BuildException();

		int ItemIndex = CPythonPlayer::Instance().GetItemIndex(Cell);
		return Py_BuildValue("i", ItemIndex);
	}
	default:
		return Py_BuildException();

	}
}

PyObject* playerGetItemFlags(PyObject* poSelf, PyObject* poArgs)
{
	switch (PyTuple_Size(poArgs))
	{
	case 1:
	{
		int iSlotIndex;
		if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
			return Py_BuildException();

		DWORD flags = CPythonPlayer::Instance().GetItemFlags(TItemPos(INVENTORY, iSlotIndex));
		return Py_BuildValue("i", flags);
	}
	case 2:
	{
		TItemPos Cell;
		if (!PyTuple_GetByte(poArgs, 0, &Cell.window_type))
			return Py_BuildException();

		if (!PyTuple_GetInteger(poArgs, 1, &Cell.cell))
			return Py_BuildException();

		DWORD flags = CPythonPlayer::Instance().GetItemFlags(Cell);
		return Py_BuildValue("i", flags);
	}
	default:
		return Py_BuildException();
	}
}

PyObject* playerIsAntiFlagBySlot(PyObject* poSelf, PyObject* poArgs)
{
	TItemPos Cell;
	int antiflag;
	switch (PyTuple_Size(poArgs))
	{
	case 2:
		if (!PyTuple_GetInteger(poArgs, 0, &Cell.cell))
			return Py_BadArgument();
		if (!PyTuple_GetInteger(poArgs, 1, &antiflag))
			return Py_BadArgument();
		break;

	case 3:
		if (!PyTuple_GetInteger(poArgs, 0, &Cell.window_type))
			return Py_BadArgument();
		if (!PyTuple_GetInteger(poArgs, 1, &Cell.cell))
			return Py_BadArgument();
		if (!PyTuple_GetInteger(poArgs, 2, &antiflag))
			return Py_BadArgument();
		break;
	default:
		return Py_BuildException();
	}

	DWORD itemAntiFlags = CPythonPlayer::Instance().GetItemAntiFlags(Cell);
	return Py_BuildValue("i", IS_SET(itemAntiFlags, antiflag) != 0 ? TRUE : FALSE);
}

PyObject* playerGetItemTypeBySlot(PyObject* poSelf, PyObject* poArgs)
{
	TItemPos Cell;
	switch (PyTuple_Size(poArgs))
	{
	case 1:
		if (!PyTuple_GetInteger(poArgs, 0, &Cell.cell))
			return Py_BadArgument();
		break;
	case 2:
		if (!PyTuple_GetByte(poArgs, 0, &Cell.window_type))
			return Py_BadArgument();
		if (!PyTuple_GetInteger(poArgs, 1, &Cell.cell))
			return Py_BadArgument();
		break;
	default:
		return Py_BuildException();
	}

	return Py_BuildValue("i", CPythonPlayer::Instance().GetItemTypeBySlot(Cell));
}

PyObject* playerGetItemSubTypeBySlot(PyObject* poSelf, PyObject* poArgs)
{
	TItemPos Cell;
	switch (PyTuple_Size(poArgs))
	{
	case 1:
		if (!PyTuple_GetInteger(poArgs, 0, &Cell.cell))
			return Py_BadArgument();
		break;
	case 2:
		if (!PyTuple_GetByte(poArgs, 0, &Cell.window_type))
			return Py_BadArgument();
		if (!PyTuple_GetInteger(poArgs, 1, &Cell.cell))
			return Py_BadArgument();
		break;
	default:
		return Py_BuildException();
	}

	return Py_BuildValue("i", CPythonPlayer::Instance().GetItemSubTypeBySlot(Cell));
}

PyObject* playerIsSameItemVnum(PyObject* poSelf, PyObject* poArgs)
{
	TItemPos Cell;
	int iItemVNum;
	switch (PyTuple_Size(poArgs))
	{
	case 2:
		if (!PyTuple_GetInteger(poArgs, 0, &iItemVNum))
			return Py_BadArgument();
		if (!PyTuple_GetInteger(poArgs, 1, &Cell.cell))
			return Py_BadArgument();
		break;
	case 3:
		if (!PyTuple_GetInteger(poArgs, 0, &iItemVNum))
			return Py_BadArgument();
		if (!PyTuple_GetInteger(poArgs, 1, &Cell.window_type))
			return Py_BadArgument();
		if (!PyTuple_GetInteger(poArgs, 2, &Cell.cell))
			return Py_BadArgument();
		break;
	default:
		return Py_BuildException();
	}

	return Py_BuildValue("i", (iItemVNum == CPythonPlayer::Instance().GetItemIndex(Cell)) ? TRUE : FALSE);
}

PyObject* playerGetItemCount(PyObject* poSelf, PyObject* poArgs)
{
	switch (PyTuple_Size(poArgs))
	{
	case 1:
	{
		int iSlotIndex;
		if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
			return Py_BuildException();

		int ItemNum = CPythonPlayer::Instance().GetItemCount(TItemPos(INVENTORY, iSlotIndex));
		return Py_BuildValue("i", ItemNum);
	}
	case 2:
	{
		TItemPos Cell;
		if (!PyTuple_GetByte(poArgs, 0, &Cell.window_type))
			return Py_BuildException();

		if (!PyTuple_GetInteger(poArgs, 1, &Cell.cell))
			return Py_BuildException();

		int ItemNum = CPythonPlayer::Instance().GetItemCount(Cell);

		return Py_BuildValue("i", ItemNum);
	}
	default:
		return Py_BuildException();

	}
}

PyObject* playerSetItemCount(PyObject* poSelf, PyObject* poArgs)
{
	switch (PyTuple_Size(poArgs))
	{
	case 2:
	{
		int iSlotIndex;
		if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
			return Py_BuildException();

		WORD wCount;
		if (!PyTuple_GetInteger(poArgs, 1, &wCount))
			return Py_BuildException();

		if (0 == wCount)
			return Py_BuildException();

		CPythonPlayer::Instance().SetItemCount(TItemPos(INVENTORY, iSlotIndex), wCount);
		return Py_BuildNone();
	}
	case 3:
	{
		TItemPos Cell;
		if (!PyTuple_GetByte(poArgs, 0, &Cell.window_type))
			return Py_BuildException();

		if (!PyTuple_GetInteger(poArgs, 1, &Cell.cell))
			return Py_BuildException();

		WORD wCount;
		if (!PyTuple_GetInteger(poArgs, 2, &wCount))
			return Py_BuildException();

		CPythonPlayer::Instance().SetItemCount(Cell, wCount);

		return Py_BuildNone();
	}
	default:
		return Py_BuildException();

	}
}

PyObject* playerGetItemCountByVnum(PyObject* poSelf, PyObject* poArgs)
{
	int ivnum;
	if (!PyTuple_GetInteger(poArgs, 0, &ivnum))
		return Py_BuildException();

#if defined(ENABLE_CUBE_RENEWAL) && defined(ENABLE_SET_ITEM)
	int ignore_set_value;
	if (!PyTuple_GetInteger(poArgs, 1, &ignore_set_value))
		ignore_set_value = 0;

	int ItemNum = CPythonPlayer::Instance().GetItemCountByVnum(ivnum, ignore_set_value);
#else
	int ItemNum = CPythonPlayer::Instance().GetItemCountByVnum(ivnum);
#endif
	return Py_BuildValue("i", ItemNum);
}

PyObject* playerGetItemMetinSocket(PyObject* poSelf, PyObject* poArgs)
{
	TItemPos Cell;
	int iMetinSocketIndex;

	switch (PyTuple_Size(poArgs))
	{
	case 2:
		if (!PyTuple_GetInteger(poArgs, 0, &Cell.cell))
			return Py_BuildException();

		if (!PyTuple_GetInteger(poArgs, 1, &iMetinSocketIndex))
			return Py_BuildException();

		break;
	case 3:
		if (!PyTuple_GetByte(poArgs, 0, &Cell.window_type))
			return Py_BuildException();
		if (!PyTuple_GetInteger(poArgs, 1, &Cell.cell))
			return Py_BuildException();
		if (!PyTuple_GetInteger(poArgs, 2, &iMetinSocketIndex))
			return Py_BuildException();

		break;

	default:
		return Py_BuildException();

	}
	int nMetinSocketValue = CPythonPlayer::Instance().GetItemMetinSocket(Cell, iMetinSocketIndex);
	return Py_BuildValue("i", nMetinSocketValue);
}

#if defined(ENABLE_APPLY_RANDOM)
PyObject* playerGetItemApplyRandom(PyObject* poSelf, PyObject* poArgs)
{
	TItemPos Cell;
	int iApplySlotIndex;
	switch (PyTuple_Size(poArgs))
	{
	case 2:
		if (!PyTuple_GetInteger(poArgs, 0, &Cell.cell))
			return Py_BuildException();

		if (!PyTuple_GetInteger(poArgs, 1, &iApplySlotIndex))
			return Py_BuildException();

		break;
	case 3:
		if (!PyTuple_GetByte(poArgs, 0, &Cell.window_type))
			return Py_BuildException();

		if (!PyTuple_GetInteger(poArgs, 1, &Cell.cell))
			return Py_BuildException();

		if (!PyTuple_GetInteger(poArgs, 2, &iApplySlotIndex))
			return Py_BuildException();
		break;
	default:
		return Py_BuildException();
	}

	WORD wType;
	short sValue;
	CPythonPlayer::Instance().GetItemApplyRandom(Cell, iApplySlotIndex, &wType, &sValue);
	return Py_BuildValue("ii", wType, sValue);
}
#endif

#if defined(ENABLE_ITEM_VALUE10)
PyObject* playerGetItemMinMaxValue(PyObject* poSelf, PyObject* poArgs)
{
	TItemPos Cell;
	int iSlotIndex;
	switch (PyTuple_Size(poArgs))
	{
	case 2:
		if (!PyTuple_GetInteger(poArgs, 0, &Cell.cell))
			return Py_BuildException();

		if (!PyTuple_GetInteger(poArgs, 1, &iSlotIndex))
			return Py_BuildException();

		break;
	case 3:
		if (!PyTuple_GetByte(poArgs, 0, &Cell.window_type))
			return Py_BuildException();

		if (!PyTuple_GetInteger(poArgs, 1, &Cell.cell))
			return Py_BuildException();

		if (!PyTuple_GetInteger(poArgs, 2, &iSlotIndex))
			return Py_BuildException();
		break;
	default:
		return Py_BuildException();
	}
	long iSocPos = CPythonPlayer::Instance().GetItemMinMaxValue(Cell, iSlotIndex);
	return Py_BuildValue("l", iSocPos);
}
#endif

PyObject* playerGetItemAttribute(PyObject* poSelf, PyObject* poArgs)
{
	TItemPos Cell;
	//int iSlotPos;
	int iAttributeSlotIndex;
	switch (PyTuple_Size(poArgs))
	{
	case 2:
		if (!PyTuple_GetInteger(poArgs, 0, &Cell.cell))
			return Py_BuildException();

		if (!PyTuple_GetInteger(poArgs, 1, &iAttributeSlotIndex))
			return Py_BuildException();

		break;
	case 3:
		if (!PyTuple_GetByte(poArgs, 0, &Cell.window_type))
			return Py_BuildException();

		if (!PyTuple_GetInteger(poArgs, 1, &Cell.cell))
			return Py_BuildException();

		if (!PyTuple_GetInteger(poArgs, 2, &iAttributeSlotIndex))
			return Py_BuildException();
		break;
	default:
		return Py_BuildException();
	}

	WORD wType;
	short sValue;
	CPythonPlayer::Instance().GetItemAttribute(Cell, iAttributeSlotIndex, &wType, &sValue);

	return Py_BuildValue("ii", wType, sValue);
}

PyObject* playerGetItemLink(PyObject* poSelf, PyObject* poArgs)
{
	TItemPos Cell;

	switch (PyTuple_Size(poArgs))
	{
	case 1:
		if (!PyTuple_GetInteger(poArgs, 0, &Cell.cell))
			return Py_BuildException();
		break;
	case 2:
		if (!PyTuple_GetByte(poArgs, 0, &Cell.window_type))
			return Py_BuildException();
		if (!PyTuple_GetInteger(poArgs, 1, &Cell.cell))
			return Py_BuildException();
		break;
	default:
		return Py_BuildException();
	}

	const TItemData* pPlayerItem = CPythonPlayer::Instance().GetItemData(Cell);
	CItemData* pItemData = NULL;
	char buf[1024] = { 0 };

	if (pPlayerItem && CItemManager::Instance().GetItemDataPointer(pPlayerItem->vnum, &pItemData))
	{
		char itemlink[512];
		int len;
		bool isAttr = false;

		len = snprintf(itemlink, sizeof(itemlink), "item:%x:%x:%x:%x:%x:%x:%x:%x",
			pPlayerItem->vnum, pPlayerItem->flags,
			pPlayerItem->alSockets[0], pPlayerItem->alSockets[1], pPlayerItem->alSockets[2],
			pPlayerItem->alSockets[3], pPlayerItem->alSockets[4], pPlayerItem->alSockets[5]
		);
#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
		len += snprintf(itemlink + len, sizeof(itemlink) - len, ":%x", pPlayerItem->dwTransmutationVnum);
#endif
#if defined(ENABLE_SOUL_BIND_SYSTEM)
		len += snprintf(itemlink + len, sizeof(itemlink) - len, ":%x", pPlayerItem->soulbind);
#endif
#if defined(ENABLE_SET_ITEM)
		len += snprintf(itemlink + len, sizeof(itemlink) - len, ":%x", pPlayerItem->set_value);
#endif
#if defined(ENABLE_REFINE_ELEMENT)
		len += snprintf(itemlink + len, sizeof(itemlink) - len, ":%x", pPlayerItem->dwRefineElement);
#endif

#if defined(ENABLE_APPLY_RANDOM)
		for (int i = 0; i < ITEM_APPLY_RANDOM_SLOT_MAX_NUM; ++i)
		{
			len += snprintf(itemlink + len, sizeof(itemlink) - len, ":%x:%d",
				pPlayerItem->aApplyRandom[i].wType, pPlayerItem->aApplyRandom[i].sValue);
		}
#endif

#if defined(ENABLE_ITEM_VALUE10)
		for (int i = 0; i < ITEM_MIN_MAX_VALUE_MAX_NUM; ++i)
		{
			len += snprintf(itemlink + len, sizeof(itemlink) - len, ":%x",
				pPlayerItem->alMinMaxValue[i]);
		}
#endif

		for (int i = 0; i < ITEM_ATTRIBUTE_SLOT_MAX_NUM; ++i)
		{
			if (pPlayerItem->aAttr[i].wType != 0)
			{
				len += snprintf(itemlink + len, sizeof(itemlink) - len, ":%x:%d",
					pPlayerItem->aAttr[i].wType, pPlayerItem->aAttr[i].sValue);
				isAttr = true;
			}
		}

		if (GetDefaultCodePage() == CP_ARABIC)
		{
			if (isAttr)
				// "item:number:flag:socket0:socket1:socket2"
				snprintf(buf, sizeof(buf), " |h|r[%s]|cffffc700|H%s|h", pItemData->GetName(), itemlink);
			else
				snprintf(buf, sizeof(buf), " |h|r[%s]|cfff1e6c0|H%s|h", pItemData->GetName(), itemlink);
		}
		else
		{
			if (isAttr)
				// "item:number:flag:socket0:socket1:socket2"
				snprintf(buf, sizeof(buf), "|cffffc700|H%s|h[%s]|h|r", itemlink, pItemData->GetName());
			else
				snprintf(buf, sizeof(buf), "|cfff1e6c0|H%s|h[%s]|h|r", itemlink, pItemData->GetName());
		}
	}
	else
		buf[0] = '\0';

	return Py_BuildValue("s", buf);
}

PyObject* playerGetISellItemPrice(PyObject* poSelf, PyObject* poArgs)
{
	TItemPos Cell;

	switch (PyTuple_Size(poArgs))
	{
	case 1:
		if (!PyTuple_GetInteger(poArgs, 0, &Cell.cell))
			return Py_BuildException();
		break;
	case 2:
		if (!PyTuple_GetByte(poArgs, 0, &Cell.window_type))
			return Py_BuildException();
		if (!PyTuple_GetInteger(poArgs, 1, &Cell.cell))
			return Py_BuildException();
		break;
	default:
		return Py_BuildException();
	}
	CItemData* pItemData;

	if (!CItemManager::Instance().GetItemDataPointer(CPythonPlayer::Instance().GetItemIndex(Cell), &pItemData))
		return Py_BuildValue("i", 0);

	int iPrice;

	if (pItemData->IsFlag(CItemData::ITEM_FLAG_COUNT_PER_1GOLD))
		iPrice = CPythonPlayer::Instance().GetItemCount(Cell) / pItemData->GetISellItemPrice();
	else
		iPrice = pItemData->GetISellItemPrice() * CPythonPlayer::Instance().GetItemCount(Cell);

	iPrice /= 5;
	return Py_BuildValue("i", iPrice);
}

PyObject* playerGetQuickPage(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().GetQuickPage());
}

PyObject* playerSetQuickPage(PyObject* poSelf, PyObject* poArgs)
{
	int iPageIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iPageIndex))
		return Py_BuildException();

	CPythonPlayer::Instance().SetQuickPage(iPageIndex);
	return Py_BuildNone();
}

PyObject* playerLocalQuickSlotIndexToGlobalQuickSlotIndex(PyObject* poSelf, PyObject* poArgs)
{
	int iLocalSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iLocalSlotIndex))
		return Py_BuildException();

	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();
	return Py_BuildValue("i", rkPlayer.LocalQuickSlotIndexToGlobalQuickSlotIndex(iLocalSlotIndex));
}

PyObject* playerGetLocalQuickSlot(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
		return Py_BuildException();

	BYTE bWndType;
	WORD wWndItemPos;

	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();
	rkPlayer.GetLocalQuickSlotData(iSlotIndex, &bWndType, &wWndItemPos);

	return Py_BuildValue("ii", bWndType, wWndItemPos);
}

PyObject* playerGetGlobalQuickSlot(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
		return Py_BuildException();

	BYTE bWndType;
	WORD wWndItemPos;

	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();
	rkPlayer.GetGlobalQuickSlotData(iSlotIndex, &bWndType, &wWndItemPos);

	return Py_BuildValue("ii", bWndType, wWndItemPos);
}

PyObject* playerRequestAddLocalQuickSlot(PyObject* poSelf, PyObject* poArgs)
{
	int nSlotIndex;
	int nWndType;
	int nWndItemPos;

	if (!PyTuple_GetInteger(poArgs, 0, &nSlotIndex))
		return Py_BuildException();

	if (!PyTuple_GetInteger(poArgs, 1, &nWndType))
		return Py_BuildException();

	if (!PyTuple_GetInteger(poArgs, 2, &nWndItemPos))
		return Py_BuildException();

	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();
	rkPlayer.RequestAddLocalQuickSlot(nSlotIndex, nWndType, nWndItemPos);

	return Py_BuildNone();
}

PyObject* playerRequestAddToEmptyLocalQuickSlot(PyObject* poSelf, PyObject* poArgs)
{
	int nWndType;
	if (!PyTuple_GetInteger(poArgs, 0, &nWndType))
		return Py_BuildException();

	int nWndItemPos;
	if (!PyTuple_GetInteger(poArgs, 1, &nWndItemPos))
		return Py_BuildException();

	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();
	rkPlayer.RequestAddToEmptyLocalQuickSlot(nWndType, nWndItemPos);

	return Py_BuildNone();
}

PyObject* playerRequestDeleteGlobalQuickSlot(PyObject* poSelf, PyObject* poArgs)
{
	int nGlobalSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &nGlobalSlotIndex))
		return Py_BuildException();

	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();
	rkPlayer.RequestDeleteGlobalQuickSlot(nGlobalSlotIndex);
	return Py_BuildNone();
}

PyObject* playerRequestMoveGlobalQuickSlotToLocalQuickSlot(PyObject* poSelf, PyObject* poArgs)
{
	int nGlobalSrcSlotIndex;
	int nLocalDstSlotIndex;

	if (!PyTuple_GetInteger(poArgs, 0, &nGlobalSrcSlotIndex))
		return Py_BuildException();

	if (!PyTuple_GetInteger(poArgs, 1, &nLocalDstSlotIndex))
		return Py_BuildException();

	CPythonPlayer& rkPlayer = CPythonPlayer::Instance();
	rkPlayer.RequestMoveGlobalQuickSlotToLocalQuickSlot(nGlobalSrcSlotIndex, nLocalDstSlotIndex);
	return Py_BuildNone();
}

PyObject* playerRequestUseLocalQuickSlot(PyObject* poSelf, PyObject* poArgs)
{
	int iLocalPosition;
	if (!PyTuple_GetInteger(poArgs, 0, &iLocalPosition))
		return Py_BuildException();

	CPythonPlayer::Instance().RequestUseLocalQuickSlot(iLocalPosition);

	return Py_BuildNone();
}

PyObject* playerRemoveQuickSlotByValue(PyObject* poSelf, PyObject* poArgs)
{
	int iType;
	if (!PyTuple_GetInteger(poArgs, 0, &iType))
		return Py_BuildException();

	int iPosition;
	if (!PyTuple_GetInteger(poArgs, 1, &iPosition))
		return Py_BuildException();

	CPythonPlayer::Instance().RemoveQuickSlotByValue(iType, iPosition);

	return Py_BuildNone();
}

#ifdef ENABLE_QUICKSLOT_IMPROVE
PyObject* playerIsQuickSlotExpanded(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().IsQuickSlotExpanded());
}

PyObject* playerSetQuickSlotExpanded(PyObject* poSelf, PyObject* poArgs)
{
	int isExpanded;
	if (!PyTuple_GetInteger(poArgs, 0, &isExpanded))
		return Py_BuildException();

	CPythonPlayer::Instance().SetQuickSlotExpanded(isExpanded != 0);
	return Py_BuildNone();
}

PyObject* playerRequestAddGlobalQuickSlot(PyObject* poSelf, PyObject* poArgs)
{
	int nSlotIndex, nWndType, nWndItemPos;
	if (!PyTuple_GetInteger(poArgs, 0, &nSlotIndex) ||
		!PyTuple_GetInteger(poArgs, 1, &nWndType) ||
		!PyTuple_GetInteger(poArgs, 2, &nWndItemPos))
		return Py_BuildException();

	CPythonPlayer::Instance().RequestAddGlobalQuickSlot(nSlotIndex, nWndType, nWndItemPos);
	return Py_BuildNone();
}

PyObject* playerRequestMoveGlobalQuickSlot(PyObject* poSelf, PyObject* poArgs)
{
	int nSource, nTarget;
	if (!PyTuple_GetInteger(poArgs, 0, &nSource) || !PyTuple_GetInteger(poArgs, 1, &nTarget))
		return Py_BuildException();

	CPythonPlayer::Instance().RequestMoveGlobalQuickSlot(nSource, nTarget);
	return Py_BuildNone();
}

PyObject* playerRequestUseGlobalQuickSlot(PyObject* poSelf, PyObject* poArgs)
{
	int iGlobalPosition;
	if (!PyTuple_GetInteger(poArgs, 0, &iGlobalPosition))
		return Py_BuildException();

	CPythonPlayer::Instance().RequestUseGlobalQuickSlot(iGlobalPosition);
	return Py_BuildNone();
}
#endif

PyObject* playerisItem(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
		return Py_BuildException();

	char Flag = CPythonPlayer::Instance().IsItem(TItemPos(INVENTORY, iSlotIndex));

	return Py_BuildValue("i", Flag);
}

#if defined(ENABLE_NEW_EQUIPMENT_SYSTEM)
PyObject* playerIsBeltInventorySlot(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
		return Py_BuildException();

	char Flag = CPythonPlayer::Instance().IsBeltInventorySlot(TItemPos(INVENTORY, iSlotIndex));

	return Py_BuildValue("i", Flag);
}
#endif

#if defined(ENABLE_SPECIAL_INVENTORY_SYSTEM)
PyObject* playerIsSkillBookInventorySlot(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
		return Py_BuildException();

	char Flag = CPythonPlayer::Instance().IsSkillBookInventorySlot(TItemPos(INVENTORY, iSlotIndex));

	return Py_BuildValue("i", Flag);
}

PyObject* playerIsUpgradeItemsInventorySlot(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
		return Py_BuildException();

	char Flag = CPythonPlayer::Instance().IsUpgradeItemsInventorySlot(TItemPos(INVENTORY, iSlotIndex));

	return Py_BuildValue("i", Flag);
}

PyObject* playerIsStoneInventorySlot(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
		return Py_BuildException();

	char Flag = CPythonPlayer::Instance().IsStoneInventorySlot(TItemPos(INVENTORY, iSlotIndex));

	return Py_BuildValue("i", Flag);
}

PyObject* playerIsGiftBoxInventorySlot(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
		return Py_BuildException();

	char Flag = CPythonPlayer::Instance().IsGiftBoxInventorySlot(TItemPos(INVENTORY, iSlotIndex));

	return Py_BuildValue("i", Flag);
}
#endif

PyObject* playerIsEquipmentSlot(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
		return Py_BuildException();

	if (iSlotIndex >= c_Equipment_Start)
		if (iSlotIndex <= c_DragonSoul_Equip_End)
			return Py_BuildValue("i", 1);

	return Py_BuildValue("i", 0);
}

PyObject* playerIsDSEquipmentSlot(PyObject* poSelf, PyObject* poArgs)
{
	BYTE bWindowType;
	if (!PyTuple_GetInteger(poArgs, 0, &bWindowType))
		return Py_BuildException();
	int iSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 1, &iSlotIndex))
		return Py_BuildException();

	if (INVENTORY == bWindowType)
		if (iSlotIndex >= c_DragonSoul_Equip_Start)
			if (iSlotIndex <= c_DragonSoul_Equip_End)
				return Py_BuildValue("i", 1);

	return Py_BuildValue("i", 0);
}

PyObject* playerIsCostumeSlot(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
		return Py_BuildException();

#if defined(ENABLE_COSTUME_SYSTEM)
	if (iSlotIndex >= c_Costume_Slot_Start)
		if (iSlotIndex <= c_Costume_Slot_End)
			return Py_BuildValue("i", 1);
#endif

	return Py_BuildValue("i", 0);
}

PyObject* playerIsOpenPrivateShop(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().IsOpenPrivateShop());
}

PyObject* playerIsValuableItem(PyObject* poSelf, PyObject* poArgs)
{
	TItemPos SlotIndex;

	switch (PyTuple_Size(poArgs))
	{
	case 1:
		if (!PyTuple_GetInteger(poArgs, 0, &SlotIndex.cell))
			return Py_BuildException();
		break;
	case 2:
		if (!PyTuple_GetInteger(poArgs, 0, &SlotIndex.window_type))
			return Py_BuildException();
		if (!PyTuple_GetInteger(poArgs, 1, &SlotIndex.cell))
			return Py_BuildException();
		break;
	default:
		return Py_BuildException();
	}

	DWORD dwItemIndex = CPythonPlayer::Instance().GetItemIndex(SlotIndex);
	CItemManager::Instance().SelectItemData(dwItemIndex);
	CItemData* pItemData = CItemManager::Instance().GetSelectedItemDataPointer();
	if (!pItemData)
		return Py_BuildException("Can't find item data");

	BOOL hasMetinSocket = false;
	BOOL isHighPrice = false;

	for (int i = 0; i < METIN_SOCKET_COUNT; ++i)
		if (CPythonPlayer::METIN_SOCKET_TYPE_NONE != CPythonPlayer::Instance().GetItemMetinSocket(SlotIndex, i))
			hasMetinSocket = true;

	DWORD dwValue = pItemData->GetISellItemPrice();
	if (dwValue > 5000)
		isHighPrice = true;

	return Py_BuildValue("i", hasMetinSocket | isHighPrice);
}

int GetItemGrade(const char* c_szItemName)
{
	std::string strName = c_szItemName;
	if (strName.empty())
		return 0;

	char chGrade = strName[strName.length() - 1];
	if (chGrade < '0' || chGrade > '9')
		chGrade = '0';

	int iGrade = chGrade - '0';
	return iGrade;
}

PyObject* playerGetItemGrade(PyObject* poSelf, PyObject* poArgs)
{
	TItemPos SlotIndex;
	switch (PyTuple_Size(poArgs))
	{
	case 1:
		if (!PyTuple_GetInteger(poArgs, 0, &SlotIndex.cell))
			return Py_BuildException();
		break;
	case 2:
		if (!PyTuple_GetInteger(poArgs, 0, &SlotIndex.window_type))
			return Py_BuildException();
		if (!PyTuple_GetInteger(poArgs, 1, &SlotIndex.cell))
			return Py_BuildException();
		break;
	default:
		return Py_BuildException();
	}

	int iItemIndex = CPythonPlayer::Instance().GetItemIndex(SlotIndex);
	CItemManager::Instance().SelectItemData(iItemIndex);
	CItemData* pItemData = CItemManager::Instance().GetSelectedItemDataPointer();
	if (!pItemData)
		return Py_BuildException("Can't find item data");

	return Py_BuildValue("i", GetItemGrade(pItemData->GetName()));
}

enum
{
	REFINE_SCROLL_TYPE_MAKE_SOCKET = 1,
	REFINE_SCROLL_TYPE_UP_GRADE = 2,
};

enum
{
	REFINE_CANT,
	REFINE_OK,
	REFINE_ALREADY_MAX_SOCKET_COUNT,
	REFINE_NEED_MORE_GOOD_SCROLL,
	REFINE_CANT_MAKE_SOCKET_ITEM,
	REFINE_NOT_NEXT_GRADE_ITEM,
	REFINE_CANT_REFINE_METIN_TO_EQUIPMENT,
	REFINE_CANT_REFINE_ROD,
#if defined(ENABLE_AURA_COSTUME_SYSTEM)
	REFINE_CANT_REFINE_AURA_ITEM,
#endif
};

PyObject* playerCanRefine(PyObject* poSelf, PyObject* poArgs)
{
	int iScrollItemIndex;
	TItemPos TargetSlotIndex;

	switch (PyTuple_Size(poArgs))
	{
	case 2:
		if (!PyTuple_GetInteger(poArgs, 0, &iScrollItemIndex))
			return Py_BadArgument();
		if (!PyTuple_GetInteger(poArgs, 1, &TargetSlotIndex.cell))
			return Py_BadArgument();
		break;
	case 3:
		if (!PyTuple_GetInteger(poArgs, 0, &iScrollItemIndex))
			return Py_BadArgument();
		if (!PyTuple_GetInteger(poArgs, 1, &TargetSlotIndex.window_type))
			return Py_BadArgument();
		if (!PyTuple_GetInteger(poArgs, 2, &TargetSlotIndex.cell))
			return Py_BadArgument();
		break;
	default:
		return Py_BadArgument();
	}

	if (CPythonPlayer::Instance().IsEquipmentSlot(TargetSlotIndex))
		return Py_BuildValue("i", REFINE_CANT_REFINE_METIN_TO_EQUIPMENT);

	// Scroll
	CItemManager::Instance().SelectItemData(iScrollItemIndex);
	CItemData* pScrollItemData = CItemManager::Instance().GetSelectedItemDataPointer();
	if (!pScrollItemData)
		return Py_BuildValue("i", REFINE_CANT);

	int iScrollType = pScrollItemData->GetType();
	int iScrollSubType = pScrollItemData->GetSubType();

	if (iScrollType != CItemData::ITEM_TYPE_USE)
		return Py_BuildValue("i", REFINE_CANT);

	if (iScrollSubType != CItemData::USE_TUNING)
		return Py_BuildValue("i", REFINE_CANT);

	// Target Item
	int iTargetItemIndex = CPythonPlayer::Instance().GetItemIndex(TargetSlotIndex);
	CItemManager::Instance().SelectItemData(iTargetItemIndex);
	CItemData* pTargetItemData = CItemManager::Instance().GetSelectedItemDataPointer();
	if (!pTargetItemData)
		return Py_BuildValue("i", REFINE_CANT);

	int iTargetType = pTargetItemData->GetType();
	//int iTargetSubType = pTargetItemData->GetSubType();

	if (CItemData::ITEM_TYPE_ROD == iTargetType)
		return Py_BuildValue("i", REFINE_CANT_REFINE_ROD);

#if defined(ENABLE_STONE_OF_BLESS)
	if ((pScrollItemData->GetValue(0) == 7) && (pTargetItemData->GetLevelLimit() <= 80))
		return Py_BuildValue("i", REFINE_CANT);
#endif

#if defined(ENABLE_AURA_COSTUME_SYSTEM)
	if (pTargetItemData->GetType() == CItemData::ITEM_TYPE_COSTUME && pTargetItemData->GetSubType() == CItemData::COSTUME_AURA)
		return Py_BuildValue("i", REFINE_CANT_REFINE_AURA_ITEM);
#endif

#if defined(ENABLE_SOUL_SYSTEM)
	if ((pScrollItemData->GetValue(0) == 8 || pScrollItemData->GetValue(0) == 9) && (CItemData::ITEM_TYPE_SOUL != iTargetType))
		return Py_BuildValue("i", REFINE_CANT);

	if ((pScrollItemData->GetValue(0) != 8 && pScrollItemData->GetValue(0) != 9) && (CItemData::ITEM_TYPE_SOUL == iTargetType))
		return Py_BuildValue("i", REFINE_CANT);
#endif

	if (pTargetItemData->HasNextGrade())
		return Py_BuildValue("i", REFINE_OK);
	else
		return Py_BuildValue("i", REFINE_NOT_NEXT_GRADE_ITEM);

	return Py_BuildValue("i", REFINE_CANT);
}

enum
{
	ATTACH_METIN_CANT,
	ATTACH_METIN_OK,
	ATTACH_METIN_NOT_MATCHABLE_ITEM,
	ATTACH_METIN_NO_MATCHABLE_SOCKET,
	ATTACH_METIN_NOT_EXIST_GOLD_SOCKET,
	ATTACH_METIN_CANT_ATTACH_TO_EQUIPMENT,
};

PyObject* playerCanAttachMetin(PyObject* poSelf, PyObject* poArgs)
{
	int iMetinItemID;
	TItemPos TargetSlotIndex;

	switch (PyTuple_Size(poArgs))
	{
	case 2:
		if (!PyTuple_GetInteger(poArgs, 0, &iMetinItemID))
			return Py_BuildException();
		if (!PyTuple_GetInteger(poArgs, 1, &TargetSlotIndex.cell))
			return Py_BuildException();
		break;
	case 3:
		if (!PyTuple_GetInteger(poArgs, 0, &iMetinItemID))
			return Py_BuildException();
		if (!PyTuple_GetInteger(poArgs, 1, &TargetSlotIndex.window_type))
			return Py_BuildException();
		if (!PyTuple_GetInteger(poArgs, 2, &TargetSlotIndex.cell))
			return Py_BuildException();
		break;
	default:
		return Py_BuildException();
	}
	if (CPythonPlayer::Instance().IsEquipmentSlot(TargetSlotIndex))
	{
		return Py_BuildValue("i", ATTACH_METIN_CANT_ATTACH_TO_EQUIPMENT);
	}

	CItemData* pMetinItemData;
	if (!CItemManager::Instance().GetItemDataPointer(iMetinItemID, &pMetinItemData))
		return Py_BuildException("can't find item data");

	DWORD dwTargetItemIndex = CPythonPlayer::Instance().GetItemIndex(TargetSlotIndex);
	CItemData* pTargetItemData;
	if (!CItemManager::Instance().GetItemDataPointer(dwTargetItemIndex, &pTargetItemData))
		return Py_BuildException("can't find item data");

	DWORD dwMetinWearFlags = pMetinItemData->GetWearFlags();
	DWORD dwTargetWearFlags = pTargetItemData->GetWearFlags();
	if (0 == (dwMetinWearFlags & dwTargetWearFlags))
		return Py_BuildValue("i", ATTACH_METIN_NOT_MATCHABLE_ITEM);
	if (CItemData::ITEM_TYPE_ROD == pTargetItemData->GetType())
		return Py_BuildValue("i", ATTACH_METIN_CANT);

	BOOL bNotExistGoldSocket = FALSE;

	int iSubType = pMetinItemData->GetSubType();
#if defined(ENABLE_ITEM_SOCKET6)
	for (int i = 0; i < METIN_SOCKET_MAX_NUM; ++i)
#else
	for (int i = 0; i < ITEM_SOCKET_SLOT_MAX_NUM; ++i)
#endif
	{
		DWORD dwSocketType = CPythonPlayer::Instance().GetItemMetinSocket(TargetSlotIndex, i);
		if (CItemData::METIN_NORMAL == iSubType)
		{
			if (CPythonPlayer::METIN_SOCKET_TYPE_SILVER == dwSocketType ||
				CPythonPlayer::METIN_SOCKET_TYPE_GOLD == dwSocketType)
			{
				return Py_BuildValue("i", ATTACH_METIN_OK);
			}
		}
		else if (CItemData::METIN_GOLD == iSubType)
		{
			if (CPythonPlayer::METIN_SOCKET_TYPE_GOLD == dwSocketType)
			{
				return Py_BuildValue("i", ATTACH_METIN_OK);
			}
			else if (CPythonPlayer::METIN_SOCKET_TYPE_SILVER == dwSocketType)
			{
				bNotExistGoldSocket = TRUE;
			}
		}
#if defined(ENABLE_GLOVE_SYSTEM)
		else if (CItemData::METIN_SUNGMA == iSubType)
		{
			if (CPythonPlayer::METIN_SOCKET_TYPE_SILVER == dwSocketType || CPythonPlayer::METIN_SOCKET_TYPE_GOLD == dwSocketType)
				return Py_BuildValue("i", ATTACH_METIN_OK);
		}
#endif
	}

	if (bNotExistGoldSocket)
	{
		return Py_BuildValue("i", ATTACH_METIN_NOT_EXIST_GOLD_SOCKET);
	}

	return Py_BuildValue("i", ATTACH_METIN_NO_MATCHABLE_SOCKET);
}

enum
{
	DETACH_METIN_CANT,
	DETACH_METIN_OK,
};

PyObject* playerCanDetach(PyObject* poSelf, PyObject* poArgs)
{
	int iScrollItemIndex;
	TItemPos TargetSlotIndex;

	switch (PyTuple_Size(poArgs))
	{
	case 2:
		if (!PyTuple_GetInteger(poArgs, 0, &iScrollItemIndex))
			return Py_BadArgument();
		if (!PyTuple_GetInteger(poArgs, 1, &TargetSlotIndex.cell))
			return Py_BadArgument();
		break;
	case 3:
		if (!PyTuple_GetInteger(poArgs, 0, &iScrollItemIndex))
			return Py_BadArgument();
		if (!PyTuple_GetInteger(poArgs, 1, &TargetSlotIndex.window_type))
			return Py_BadArgument();
		if (!PyTuple_GetInteger(poArgs, 2, &TargetSlotIndex.cell))
			return Py_BadArgument();
		break;
	default:
		return Py_BadArgument();
	}

	// Scroll
	CItemManager::Instance().SelectItemData(iScrollItemIndex);
	CItemData* pScrollItemData = CItemManager::Instance().GetSelectedItemDataPointer();
	if (!pScrollItemData)
		return Py_BuildException("Can't find item data");

	int iScrollType = pScrollItemData->GetType();
	int iScrollSubType = pScrollItemData->GetSubType();

	if (iScrollType != CItemData::ITEM_TYPE_USE)
		return Py_BuildValue("i", DETACH_METIN_CANT);

#if defined(ENABLE_SET_ITEM)
	if (pScrollItemData->GetIndex() == 39115)
	{
		const TItemData* pPlayerItem = CPythonPlayer::Instance().GetItemData(TargetSlotIndex);
		if (pPlayerItem)
		{
			if (pPlayerItem->set_value == 0)
				return Py_BuildValue("i", DETACH_METIN_CANT);
			else
				return Py_BuildValue("i", DETACH_METIN_OK);
		}
		else
			return Py_BuildValue("i", DETACH_METIN_OK);
	}
#endif

	// Target Item
	int iTargetItemIndex = CPythonPlayer::Instance().GetItemIndex(TargetSlotIndex);
	CItemManager::Instance().SelectItemData(iTargetItemIndex);
	CItemData* pTargetItemData = CItemManager::Instance().GetSelectedItemDataPointer();
	if (!pTargetItemData)
		return Py_BuildException("Can't find item data");

	int iTargetType = pTargetItemData->GetType();
	int iTargetSubType = pTargetItemData->GetSubType();

#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
	// Acce Reverse Scroll
	if (CPythonAcce::Instance().IsCleanScroll(iScrollItemIndex) != FALSE)
	{
		if (CPythonPlayer::Instance().IsEquipmentSlot(TargetSlotIndex))
			return Py_BuildValue("i", DETACH_METIN_CANT);

		if (iTargetType != CItemData::ITEM_TYPE_COSTUME || iTargetSubType != CItemData::COSTUME_ACCE)
			return Py_BuildValue("i", DETACH_METIN_CANT);

		const TItemData* pPlayerItem = CPythonPlayer::Instance().GetItemData(TargetSlotIndex);
		if (pPlayerItem)
		{
			if (pPlayerItem->alSockets[CPythonAcce::ABSORBED_SOCKET] > 0)
				return Py_BuildValue("i", DETACH_METIN_OK);
			else
				return Py_BuildValue("i", DETACH_METIN_CANT);
		}
		else
			return Py_BuildValue("i", DETACH_METIN_CANT);
	}
#endif

	if (iScrollItemIndex == 71109)
	{
		if (CPythonPlayer::Instance().IsEquipmentSlot(TargetSlotIndex))
			return Py_BuildValue("i", DETACH_METIN_CANT);

		if (iTargetType != CItemData::ITEM_TYPE_ARMOR && iTargetType != CItemData::ITEM_TYPE_WEAPON)
			return Py_BuildValue("i", DETACH_METIN_CANT);

		const TItemData* pPlayerItem = CPythonPlayer::Instance().GetItemData(TargetSlotIndex);
		if (pPlayerItem)
		{
			for (int iSlotCount = 0; iSlotCount < METIN_SOCKET_COUNT; ++iSlotCount)
			{
				DWORD dwItemMetinSocket = CPythonPlayer::Instance().GetItemMetinSocket(TargetSlotIndex, iSlotCount);
				if (dwItemMetinSocket > 2 && dwItemMetinSocket != 28960 /* ERROR_METIN_STONE */)
				{
					return Py_BuildValue("i", DETACH_METIN_OK);
				}
			}
		}
		else
			return Py_BuildValue("i", DETACH_METIN_CANT);
	}

	// Detach Scroll
	// NOTE: Keep these conditions below Acce & Changelook
	if (iScrollSubType != CItemData::USE_DETACHMENT)
		return Py_BuildValue("i", DETACH_METIN_CANT);

	if (pTargetItemData->IsFlag(CItemData::ITEM_FLAG_REFINEABLE))
	{
		for (int iSlotCount = 0; iSlotCount < METIN_SOCKET_COUNT; ++iSlotCount)
			if (CPythonPlayer::Instance().GetItemMetinSocket(TargetSlotIndex, iSlotCount) > 2
#if defined(ENABLE_GLOVE_SYSTEM)
				&& CPythonPlayer::Instance().GetItemMetinSocket(TargetSlotIndex, iSlotCount) != 28960
#endif
				)
				return Py_BuildValue("i", DETACH_METIN_OK);
	}

	return Py_BuildValue("i", DETACH_METIN_CANT);
}

PyObject* playerCanUnlock(PyObject* poSelf, PyObject* poArgs)
{
	int iKeyItemIndex;
	TItemPos TargetSlotIndex;

	switch (PyTuple_Size(poArgs))
	{
	case 2:
		if (!PyTuple_GetInteger(poArgs, 0, &iKeyItemIndex))
			return Py_BadArgument();
		if (!PyTuple_GetInteger(poArgs, 1, &TargetSlotIndex.cell))
			return Py_BadArgument();
		break;
	case 3:
		if (!PyTuple_GetInteger(poArgs, 0, &iKeyItemIndex))
			return Py_BadArgument();
		if (!PyTuple_GetInteger(poArgs, 1, &TargetSlotIndex.window_type))
			return Py_BadArgument();
		if (!PyTuple_GetInteger(poArgs, 2, &TargetSlotIndex.cell))
			return Py_BadArgument();
		break;
	default:
		return Py_BadArgument();
	}

	// Key
	CItemManager::Instance().SelectItemData(iKeyItemIndex);
	CItemData* pKeyItemData = CItemManager::Instance().GetSelectedItemDataPointer();
	if (!pKeyItemData)
		return Py_BuildException("Can't find item data");
	int iKeyType = pKeyItemData->GetType();
	if (iKeyType != CItemData::ITEM_TYPE_TREASURE_KEY)
		return Py_BuildValue("i", FALSE);

	// Target Item
	int iTargetItemIndex = CPythonPlayer::Instance().GetItemIndex(TargetSlotIndex);
	CItemManager::Instance().SelectItemData(iTargetItemIndex);
	CItemData* pTargetItemData = CItemManager::Instance().GetSelectedItemDataPointer();
	if (!pTargetItemData)
		return Py_BuildException("Can't find item data");
	int iTargetType = pTargetItemData->GetType();
	if (iTargetType != CItemData::ITEM_TYPE_TREASURE_BOX)
		return Py_BuildValue("i", FALSE);

	return Py_BuildValue("i", TRUE);
}

PyObject* playerIsRefineGradeScroll(PyObject* poSelf, PyObject* poArgs)
{
	TItemPos ScrollSlotIndex;
	switch (PyTuple_Size(poArgs))
	{
	case 1:
		if (!PyTuple_GetInteger(poArgs, 0, &ScrollSlotIndex.cell))
			return Py_BuildException();
	case 2:
		if (!PyTuple_GetInteger(poArgs, 0, &ScrollSlotIndex.window_type))
			return Py_BuildException();
		if (!PyTuple_GetInteger(poArgs, 1, &ScrollSlotIndex.cell))
			return Py_BuildException();
	default:
		return Py_BuildException();
	}

	int iScrollItemIndex = CPythonPlayer::Instance().GetItemIndex(ScrollSlotIndex);
	CItemManager::Instance().SelectItemData(iScrollItemIndex);
	CItemData* pScrollItemData = CItemManager::Instance().GetSelectedItemDataPointer();
	if (!pScrollItemData)
		return Py_BuildException("Can't find item data");

	return Py_BuildValue("i", REFINE_SCROLL_TYPE_UP_GRADE == pScrollItemData->GetValue(0));
}

PyObject* playerUpdate(PyObject* poSelf, PyObject* poArgs)
{
	CPythonPlayer::Instance().Update();
	return Py_BuildNone();
}

PyObject* playerRender(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildNone();
}

PyObject* playerClear(PyObject* poSelf, PyObject* poArgs)
{
	CPythonPlayer::Instance().Clear();
	return Py_BuildNone();
}

PyObject* playerClearTarget(PyObject* poSelf, PyObject* poArgs)
{
	CPythonPlayer::Instance().SetTarget(0);
	return Py_BuildNone();
}

PyObject* playerSetTarget(PyObject* poSelf, PyObject* poArgs)
{
	int iVID;
	if (!PyTuple_GetInteger(poArgs, 0, &iVID))
		return Py_BuildException();

	CPythonPlayer::Instance().SetTarget(iVID);
	return Py_BuildNone();
}

PyObject* playerOpenCharacterMenu(PyObject* poSelf, PyObject* poArgs)
{
	int iVID;
	if (!PyTuple_GetInteger(poArgs, 0, &iVID))
		return Py_BuildException();

	CPythonPlayer::Instance().OpenCharacterMenu(iVID);
	return Py_BuildNone();
}

PyObject* playerIsPartyMember(PyObject* poSelf, PyObject* poArgs)
{
	int iVID;
	if (!PyTuple_GetInteger(poArgs, 0, &iVID))
		return Py_BuildException();

	return Py_BuildValue("i", CPythonPlayer::Instance().IsPartyMemberByVID(iVID));
}

PyObject* playerIsPartyLeader(PyObject* poSelf, PyObject* poArgs)
{
	int iVID;
	if (!PyTuple_GetInteger(poArgs, 0, &iVID))
		return Py_BuildException();

	DWORD dwPID;
	if (!CPythonPlayer::Instance().PartyMemberVIDToPID(iVID, &dwPID))
		return Py_BuildValue("i", FALSE);

	CPythonPlayer::TPartyMemberInfo* pPartyMemberInfo;
	if (!CPythonPlayer::Instance().GetPartyMemberPtr(dwPID, &pPartyMemberInfo))
		return Py_BuildValue("i", FALSE);

	return Py_BuildValue("i", CPythonPlayer::PARTY_ROLE_LEADER == pPartyMemberInfo->byState);
}

PyObject* playerIsPartyLeaderByPID(PyObject* poSelf, PyObject* poArgs)
{
	int iPID;
	if (!PyTuple_GetInteger(poArgs, 0, &iPID))
		return Py_BuildException();

	CPythonPlayer::TPartyMemberInfo* pPartyMemberInfo;
	if (!CPythonPlayer::Instance().GetPartyMemberPtr(iPID, &pPartyMemberInfo))
		return Py_BuildValue("i", FALSE);

	return Py_BuildValue("i", CPythonPlayer::PARTY_ROLE_LEADER == pPartyMemberInfo->byState);
}

PyObject* playerGetPartyMemberHPPercentage(PyObject* poSelf, PyObject* poArgs)
{
	int iPID;
	if (!PyTuple_GetInteger(poArgs, 0, &iPID))
		return Py_BuildException();

	CPythonPlayer::TPartyMemberInfo* pPartyMemberInfo;
	if (!CPythonPlayer::Instance().GetPartyMemberPtr(iPID, &pPartyMemberInfo))
		return Py_BuildValue("i", FALSE);

	return Py_BuildValue("i", pPartyMemberInfo->byHPPercentage);
}

PyObject* playerGetPartyMemberState(PyObject* poSelf, PyObject* poArgs)
{
	int iPID;
	if (!PyTuple_GetInteger(poArgs, 0, &iPID))
		return Py_BuildException();

	CPythonPlayer::TPartyMemberInfo* pPartyMemberInfo;
	if (!CPythonPlayer::Instance().GetPartyMemberPtr(iPID, &pPartyMemberInfo))
		return Py_BuildValue("i", FALSE);

	return Py_BuildValue("i", pPartyMemberInfo->byState);
}

PyObject* playerGetPartyMemberAffects(PyObject* poSelf, PyObject* poArgs)
{
	int iPID;
	if (!PyTuple_GetInteger(poArgs, 0, &iPID))
		return Py_BuildException();

	CPythonPlayer::TPartyMemberInfo* pPartyMemberInfo;
	if (!CPythonPlayer::Instance().GetPartyMemberPtr(iPID, &pPartyMemberInfo))
		return Py_BuildValue("i", FALSE);

	return Py_BuildValue("iiiiiii", pPartyMemberInfo->sAffects[0],
		pPartyMemberInfo->sAffects[1],
		pPartyMemberInfo->sAffects[2],
		pPartyMemberInfo->sAffects[3],
		pPartyMemberInfo->sAffects[4],
		pPartyMemberInfo->sAffects[5],
		pPartyMemberInfo->sAffects[6]);
}

PyObject* playerRemovePartyMember(PyObject* poSelf, PyObject* poArgs)
{
	int iPID;
	if (!PyTuple_GetInteger(poArgs, 0, &iPID))
		return Py_BuildException();

	CPythonPlayer::Instance().RemovePartyMember(iPID);
	return Py_BuildNone();
}

PyObject* playerPartyMemberVIDToPID(PyObject* poSelf, PyObject* poArgs)
{
	int iVID;
	if (!PyTuple_GetInteger(poArgs, 0, &iVID))
		return Py_BuildException();

	DWORD dwPID;
	if (!CPythonPlayer::Instance().PartyMemberVIDToPID(iVID, &dwPID))
		return Py_BuildValue("i", FALSE);

	return Py_BuildValue("i", dwPID);
}

PyObject* playerExitParty(PyObject* poSelf, PyObject* poArgs)
{
	CPythonPlayer::Instance().ExitParty();
	return Py_BuildNone();
}

PyObject* playerGetPKMode(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().GetPKMode());
}

PyObject* playerSetWeaponAttackBonusFlag(PyObject* poSelf, PyObject* poArgs)
{
	int iFlag;
	if (!PyTuple_GetInteger(poArgs, 0, &iFlag))
		return Py_BuildException();

	return Py_BuildNone();
}

PyObject* playerToggleCoolTime(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().__ToggleCoolTime());
}

PyObject* playerToggleLevelLimit(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().__ToggleLevelLimit());
}

PyObject* playerGetTargetVID(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().GetTargetVID());
}

PyObject* playerRegisterEmotionIcon(PyObject* poSelf, PyObject* poArgs)
{
	int iIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iIndex))
		return Py_BuildException();
	char* szFileName;
	if (!PyTuple_GetString(poArgs, 1, &szFileName))
		return Py_BuildException();

	CGraphicImage* pImage = (CGraphicImage*)CResourceManager::Instance().GetResourcePointer(szFileName);
	m_kMap_iEmotionIndex_pkIconImage.insert(std::make_pair(iIndex, pImage));

	return Py_BuildNone();
}

PyObject* playerClearEmotionIcon(PyObject* poSelf, PyObject* poArgs)
{
	int iIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iIndex))
		return Py_BuildException();

	m_kMap_iEmotionIndex_pkIconImage.erase(iIndex);

	return Py_BuildNone();
}

PyObject* playerGetEmotionIconImage(PyObject* poSelf, PyObject* poArgs)
{
	int iIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iIndex))
		return Py_BuildException();

	if (m_kMap_iEmotionIndex_pkIconImage.end() == m_kMap_iEmotionIndex_pkIconImage.find(iIndex))
		return Py_BuildValue("i", 0);

	return Py_BuildValue("i", m_kMap_iEmotionIndex_pkIconImage[iIndex]);
}

PyObject* playerSetItemData(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
		return Py_BuildException();

	int iVirtualID;
	if (!PyTuple_GetInteger(poArgs, 1, &iVirtualID))
		return Py_BuildException();

	int iNum;
	if (!PyTuple_GetInteger(poArgs, 2, &iNum))
		return Py_BuildException();

	TItemData kItemInst;
	ZeroMemory(&kItemInst, sizeof(kItemInst));
	kItemInst.vnum = iVirtualID;
	kItemInst.count = iNum;
	CPythonPlayer::Instance().SetItemData(TItemPos(INVENTORY, iSlotIndex), kItemInst);
	return Py_BuildNone();
}

PyObject* playerSetItemMetinSocket(PyObject* poSelf, PyObject* poArgs)
{
	TItemPos ItemPos;
	int iMetinSocketNumber;
	int iNum;

	switch (PyTuple_Size(poArgs))
	{
	case 3:
		if (!PyTuple_GetInteger(poArgs, 0, &ItemPos.cell))
			return Py_BuildException();

		if (!PyTuple_GetInteger(poArgs, 1, &iMetinSocketNumber))
			return Py_BuildException();

		if (!PyTuple_GetInteger(poArgs, 2, &iNum))
			return Py_BuildException();

		break;
	case 4:
		if (!PyTuple_GetInteger(poArgs, 0, &ItemPos.window_type))
			return Py_BuildException();
		if (!PyTuple_GetInteger(poArgs, 1, &ItemPos.cell))
			return Py_BuildException();
		if (!PyTuple_GetInteger(poArgs, 2, &iMetinSocketNumber))
			return Py_BuildException();
		if (!PyTuple_GetInteger(poArgs, 3, &iNum))
			return Py_BuildException();

		break;
	default:
		return Py_BuildException();
	}

	CPythonPlayer::Instance().SetItemMetinSocket(ItemPos, iMetinSocketNumber, iNum);
	return Py_BuildNone();
}

PyObject* playerSetItemAttribute(PyObject* poSelf, PyObject* poArgs)
{
	TItemPos ItemPos;
	int iAttributeSlotIndex;
	int iAttributeType;
	int iAttributeValue;

	switch (PyTuple_Size(poArgs))
	{
	case 4:
		if (!PyTuple_GetInteger(poArgs, 0, &ItemPos.cell))
			return Py_BuildException();

		if (!PyTuple_GetInteger(poArgs, 1, &iAttributeSlotIndex))
			return Py_BuildException();

		if (!PyTuple_GetInteger(poArgs, 2, &iAttributeType))
			return Py_BuildException();

		if (!PyTuple_GetInteger(poArgs, 3, &iAttributeValue))
			return Py_BuildException();
		break;
	case 5:
		if (!PyTuple_GetInteger(poArgs, 0, &ItemPos.window_type))
			return Py_BuildException();

		if (!PyTuple_GetInteger(poArgs, 1, &ItemPos.cell))
			return Py_BuildException();

		if (!PyTuple_GetInteger(poArgs, 2, &iAttributeSlotIndex))
			return Py_BuildException();

		if (!PyTuple_GetInteger(poArgs, 3, &iAttributeType))
			return Py_BuildException();

		if (!PyTuple_GetInteger(poArgs, 4, &iAttributeValue))
			return Py_BuildException();
		break;
	}

	CPythonPlayer::Instance().SetItemAttribute(ItemPos, iAttributeSlotIndex, iAttributeType, iAttributeValue);
	return Py_BuildNone();
}

PyObject* playerSetAutoPotionInfo(PyObject* poSelf, PyObject* poArgs)
{
	int potionType = 0;
	if (!PyTuple_GetInteger(poArgs, 0, &potionType))
		return Py_BadArgument();

	CPythonPlayer* player = CPythonPlayer::InstancePtr();

	CPythonPlayer::SAutoPotionInfo& potionInfo = player->GetAutoPotionInfo(potionType);

	if (!PyTuple_GetBoolean(poArgs, 1, &potionInfo.bActivated))
		return Py_BadArgument();

	if (!PyTuple_GetLong(poArgs, 2, &potionInfo.currentAmount))
		return Py_BadArgument();

	if (!PyTuple_GetLong(poArgs, 3, &potionInfo.totalAmount))
		return Py_BadArgument();

	if (!PyTuple_GetLong(poArgs, 4, &potionInfo.inventorySlotIndex))
		return Py_BadArgument();

	return Py_BuildNone();
}

PyObject* playerGetAutoPotionInfo(PyObject* poSelf, PyObject* poArgs)
{
	CPythonPlayer* player = CPythonPlayer::InstancePtr();

	int potionType = 0;
	if (!PyTuple_GetInteger(poArgs, 0, &potionType))
		return Py_BadArgument();

	CPythonPlayer::SAutoPotionInfo& potionInfo = player->GetAutoPotionInfo(potionType);

	return Py_BuildValue("biii", potionInfo.bActivated, int(potionInfo.currentAmount), int(potionInfo.totalAmount), int(potionInfo.inventorySlotIndex));
}

PyObject* playerSlotTypeToInvenType(PyObject* poSelf, PyObject* poArgs)
{
	int slotType = 0;
	if (!PyTuple_GetInteger(poArgs, 0, &slotType))
		return Py_BadArgument();

	return Py_BuildValue("i", SlotTypeToInvenType((BYTE)slotType));
}

#if defined(ENABLE_NEW_EQUIPMENT_SYSTEM)
PyObject* playerIsEquippingBelt(PyObject* poSelf, PyObject* poArgs)
{
	const CPythonPlayer* player = CPythonPlayer::InstancePtr();
	bool bEquipping = false;

	const TItemData* data = player->GetItemData(TItemPos(EQUIPMENT, c_Equipment_Belt));

	if (NULL != data)
		bEquipping = 0 < data->count;

	return Py_BuildValue("b", bEquipping);
}

PyObject* playerIsAvailableBeltInventoryCell(PyObject* poSelf, PyObject* poArgs)
{
	const CPythonPlayer* player = CPythonPlayer::InstancePtr();
	const TItemData* pData = player->GetItemData(TItemPos(EQUIPMENT, c_Equipment_Belt));

	if (NULL == pData || 0 == pData->count)
		return Py_BuildValue("b", false);

	CItemManager::Instance().SelectItemData(pData->vnum);
	CItemData* pItem = CItemManager::Instance().GetSelectedItemDataPointer();

	long beltGrade = pItem->GetValue(0);

	int pos = 0;
	if (!PyTuple_GetInteger(poArgs, 0, &pos))
		return Py_BadArgument();

	//return Py_BuildValue("b", CBeltInventoryHelper::IsAvailableCell(pos - c_Belt_Inventory_Slot_Start, GetItemGrade(pItem->GetName())));
	return Py_BuildValue("b", CBeltInventoryHelper::IsAvailableCell(pos - c_Belt_Inventory_Slot_Start, beltGrade));
}
#endif

PyObject* playerSendDragonSoulRefine(PyObject* poSelf, PyObject* poArgs)
{
	BYTE bSubHeader;
	PyObject* pDic;
	TItemPos RefineItemPoses[DS_REFINE_WINDOW_MAX_NUM];
	if (!PyTuple_GetByte(poArgs, 0, &bSubHeader))
		return Py_BuildException();
	switch (bSubHeader)
	{
	case DS_SUB_HEADER_CLOSE:
		break;
	case DS_SUB_HEADER_DO_UPGRADE:
	case DS_SUB_HEADER_DO_IMPROVEMENT:
	case DS_SUB_HEADER_DO_REFINE:
#if defined(ENABLE_DS_CHANGE_ATTR)
	case DS_SUB_HEADER_DO_CHANGE_ATTR:
#endif
	{
		if (!PyTuple_GetObject(poArgs, 1, &pDic))
			return Py_BuildException();
		int pos = 0;
		PyObject* key, * value;
		int size = PyDict_Size(pDic);

		while (PyDict_Next(pDic, &pos, &key, &value))
		{
			int i = PyInt_AsLong(key);
			if (i > DS_REFINE_WINDOW_MAX_NUM)
				return Py_BuildException();

			if (!PyTuple_GetByte(value, 0, &RefineItemPoses[i].window_type)
				|| !PyTuple_GetInteger(value, 1, &RefineItemPoses[i].cell))
			{
				return Py_BuildException();
			}
		}
	}
	break;
	}

	CPythonNetworkStream& rns = CPythonNetworkStream::Instance();
	rns.SendDragonSoulRefinePacket(bSubHeader, RefineItemPoses);

	return Py_BuildNone();
}

#if defined(ENABLE_REFINE_ELEMENT)
PyObject* playerGetItemRefineElement(PyObject* poSelf, PyObject* poArgs)
{
	switch (PyTuple_Size(poArgs))
	{
		case 1:
		{
			int iSlotIndex;
			if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
				return Py_BuildException();
			
			DWORD dwRefineElement = CPythonPlayer::Instance().GetItemRefineElement(TItemPos(INVENTORY, iSlotIndex));
			return Py_BuildValue("i", dwRefineElement);
		}
		case 2:
		{
			TItemPos Cell;
			if (!PyTuple_GetByte(poArgs, 0, &Cell.window_type))
				return Py_BuildException();
			
			if (!PyTuple_GetInteger(poArgs, 1, &Cell.cell))
				return Py_BuildException();
			
			DWORD dwRefineElement = CPythonPlayer::Instance().GetItemRefineElement(Cell);
			return Py_BuildValue("i", dwRefineElement);
		}
		default:
			return Py_BuildException();
	}
}
#endif

#if defined(ENABLE_SOUL_BIND_SYSTEM)
PyObject* playerGetItemUnSealLeftTime(PyObject* poSelf, PyObject* poArgs)
{
	TItemPos Cell;
	if (!PyTuple_GetByte(poArgs, 0, &Cell.window_type))
		return Py_BuildException();
	if (!PyTuple_GetInteger(poArgs, 1, &Cell.cell))
		return Py_BuildException();

	TItemData* pPlayerItem = NULL;
	if (Cell.window_type == SAFEBOX)
		CPythonSafeBox::Instance().GetItemDataPtr(Cell.cell, &pPlayerItem);
	else
		pPlayerItem = const_cast<TItemData*>(CPythonPlayer::Instance().GetItemData(Cell));

	if (!pPlayerItem)
		return Py_BuildException("Cell(%d, %d) item is null", Cell.window_type, Cell.cell);

	long sealTime = pPlayerItem->soulbind;
	if (sealTime != -1 && sealTime != 0 && sealTime > CPythonApplication::Instance().GetServerTimeStamp())
		return Py_BuildValue("ii", ((sealTime - CPythonApplication::Instance().GetServerTimeStamp()) / 3600), (sealTime - CPythonApplication::Instance().GetServerTimeStamp()) % 3600 / 60);
	else
		return Py_BuildValue("ii", 0, 0);
}

PyObject* playerCanSealItem(PyObject* poSelf, PyObject* poArgs)
{
	int iSealItemID;
	TItemPos TargetSlotIndex;

	switch (PyTuple_Size(poArgs))
	{
	case 2:
		if (!PyTuple_GetInteger(poArgs, 0, &iSealItemID))
			return Py_BuildException();
		if (!PyTuple_GetInteger(poArgs, 1, &TargetSlotIndex.cell))
			return Py_BuildException();
		break;
	case 3:
		if (!PyTuple_GetInteger(poArgs, 0, &iSealItemID))
			return Py_BuildException();
		if (!PyTuple_GetInteger(poArgs, 1, &TargetSlotIndex.window_type))
			return Py_BuildException();
		if (!PyTuple_GetInteger(poArgs, 2, &TargetSlotIndex.cell))
			return Py_BuildException();
		break;
	default:
		return Py_BuildException();
	}

	if (CPythonPlayer::Instance().IsEquipmentSlot(TargetSlotIndex))
		return Py_BuildValue("i", ATTACH_METIN_CANT_ATTACH_TO_EQUIPMENT);

	CItemData* pSealItemData;
	if (!CItemManager::Instance().GetItemDataPointer(iSealItemID, &pSealItemData))
		return Py_BuildException("can't find item data");

	DWORD dwTargetItemIndex = CPythonPlayer::Instance().GetItemIndex(TargetSlotIndex);
	CItemData* pTargetItemData;
	if (!CItemManager::Instance().GetItemDataPointer(dwTargetItemIndex, &pTargetItemData))
		return Py_BuildException("can't find item data");

	if (pTargetItemData->IsSealAbleItem())
	{
		if (pSealItemData->GetIndex() == CItemData::SEAL_ITEM_BINDING_VNUM)
		{
			if (!CPythonPlayer::Instance().GetItemUnbindTime(TargetSlotIndex))
				return Py_BuildValue("i", ATTACH_METIN_OK);
		}

		if (pSealItemData->GetIndex() == CItemData::SEAL_ITEM_UNBINDING_VNUM)
		{
			if (CPythonPlayer::Instance().GetItemUnbindTime(TargetSlotIndex))
				return Py_BuildValue("i", ATTACH_METIN_OK);
		}
	}

	return Py_BuildValue("i", ATTACH_METIN_CANT);
}

PyObject* playerGetItemSealDate(PyObject* poSelf, PyObject* poArgs)
{
	TItemPos Cell;

	if (!PyTuple_GetByte(poArgs, 0, &Cell.window_type))
		return Py_BuildException();
	if (!PyTuple_GetInteger(poArgs, 1, &Cell.cell))
		return Py_BuildException();

	TItemData* pPlayerItem = NULL;
	if (Cell.window_type == SAFEBOX)
		CPythonSafeBox::Instance().GetItemDataPtr(Cell.cell, &pPlayerItem);
	else
		pPlayerItem = const_cast<TItemData*>(CPythonPlayer::Instance().GetItemData(Cell));

	if (!pPlayerItem)
	{
		//return Py_BuildException("Cell(%d, %d) item is null", Cell.window_type, Cell.cell);
		return Py_BuildValue("i", CItemData::SEAL_DATE_DEFAULT_TIMESTAMP);
	}

	long sealTime = pPlayerItem->soulbind;

	return Py_BuildValue("i", sealTime);
}
#endif

#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
PyObject* playerGetChangeLookVnum(PyObject* poSelf, PyObject* poArgs)
{
	TItemPos Cell;
	if (!PyTuple_GetByte(poArgs, 0, &Cell.window_type))
		return Py_BuildException();
	if (!PyTuple_GetInteger(poArgs, 1, &Cell.cell))
		return Py_BuildException();

	return Py_BuildValue("i", CPythonPlayer::Instance().GetItemChangeLookVnum(Cell));
}

PyObject* playerSetChangeLookWindow(PyObject* poSelf, PyObject* poArgs)
{
	bool bOpen;
	if (!PyTuple_GetBoolean(poArgs, 0, &bOpen))
		return Py_BadArgument();

	CPythonPlayer::Instance().SetChangeLookWindowOpen(bOpen);
	return Py_BuildNone();
}

PyObject* playerGetChangeLookWindowOpen(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("b", CPythonPlayer::Instance().GetChangeLookWindowOpen());
}

PyObject* playerSetChangeLookWindowType(PyObject* poSelf, PyObject* poArgs)
{
	BYTE bType;
	if (!PyTuple_GetInteger(poArgs, 0, &bType))
		return Py_BadArgument();

	CPythonPlayer::Instance().SetChangeLookWindowType(bType);

	return Py_BuildNone();
}

PyObject* playerGetChangeLookItemID(PyObject* poSelf, PyObject* poArgs)
{
	BYTE bSlotIndex;
	if (!PyTuple_GetByte(poArgs, 0, &bSlotIndex))
		return Py_BadArgument();

	if (bSlotIndex >= static_cast<BYTE>(EChangeLookSlots::CHANGE_LOOK_SLOT_MAX))
		return Py_BuildException();

	const TPacketGCChangeLookSet* c_pData = CPythonPlayer::Instance().GetChangeLookItemData(bSlotIndex);
	if (!c_pData)
		return Py_BuildValue("i", 0);

	const TItemData* c_pItemData = CPythonPlayer::Instance().GetItemData(TItemPos(INVENTORY, c_pData->wCell));
	if (!c_pItemData)
		return Py_BuildValue("i", 0);

	return Py_BuildValue("i", c_pItemData->vnum);
}

PyObject* playerGetChangeLookItemInvenSlot(PyObject* poSelf, PyObject* poArgs)
{
	BYTE bSlotIndex;
	if (!PyTuple_GetByte(poArgs, 0, &bSlotIndex))
		return Py_BadArgument();

	if (bSlotIndex >= static_cast<BYTE>(EChangeLookSlots::CHANGE_LOOK_SLOT_MAX))
		return Py_BuildException();

	const TPacketGCChangeLookSet* c_pData = CPythonPlayer::Instance().GetChangeLookItemData(bSlotIndex);
	if (c_pData)
		return Py_BuildValue("i", c_pData->wCell);

	return Py_BuildValue("i", 0);
}

PyObject* playerGetChangeLookFreeYangItemID(PyObject* poSelf, PyObject* poArgs)
{
	const TPacketGCChangeLookSet* c_pData = CPythonPlayer::Instance().GetChangeLookFreeItemData();
	if (!c_pData)
		return Py_BuildValue("i", 0);

	const TItemData* c_pItemData = CPythonPlayer::Instance().GetItemData(TItemPos(INVENTORY, c_pData->wCell));
	if (!c_pItemData)
		return Py_BuildValue("i", 0);

	return Py_BuildValue("i", c_pItemData->vnum);
}

PyObject* playerGetChangeLookFreeYangInvenSlotPos(PyObject* poSelf, PyObject* poArgs)
{
	const TPacketGCChangeLookSet* c_pData = CPythonPlayer::Instance().GetChangeLookFreeItemData();
	if (c_pData)
		return Py_BuildValue("i", c_pData->wCell);

	return Py_BuildValue("i", 0);
}

PyObject* playerCanChangeLookClearItem(PyObject* poSelf, PyObject* poArgs)
{
	int iItemVID;
	if (!PyTuple_GetInteger(poArgs, 0, &iItemVID))
		return Py_BadArgument();

	TItemPos Cell;
	if (!PyTuple_GetByte(poArgs, 1, &Cell.window_type))
		return Py_BuildException();
	if (!PyTuple_GetInteger(poArgs, 2, &Cell.cell))
		return Py_BuildException();

	CItemManager::Instance().SelectItemData(iItemVID);
	CItemData* pItemData = CItemManager::Instance().GetSelectedItemDataPointer();

	if (!pItemData)
		return Py_BuildException("Can't find select item data");

	const TItemData* c_pItemData = CPythonPlayer::Instance().GetItemData(Cell);
	if (c_pItemData)
		return Py_BuildValue("b", c_pItemData->dwTransmutationVnum != 0);

	return Py_BuildValue("b", false);
}

PyObject* playerGetChangeWIndowChangeLookVnum(PyObject* poSelf, PyObject* poArgs)
{
	BYTE bSlotIndex;
	if (!PyTuple_GetByte(poArgs, 0, &bSlotIndex))
		return Py_BadArgument();

	if (bSlotIndex >= static_cast<BYTE>(EChangeLookSlots::CHANGE_LOOK_SLOT_MAX))
		return Py_BuildException();

	const TPacketGCChangeLookSet* c_pData = CPythonPlayer::Instance().GetChangeLookItemData(bSlotIndex);
	if (!c_pData)
		return Py_BuildValue("i", 0);

	const TItemData* c_pItemData = CPythonPlayer::Instance().GetItemData(TItemPos(INVENTORY, c_pData->wCell));
	if (!c_pItemData)
		return Py_BuildValue("i", 0);

	return Py_BuildValue("i", c_pItemData->dwTransmutationVnum);
}

PyObject* playerGetChangeChangeLookPrice(PyObject* poSelf, PyObject* poArgs)
{
	const BYTE c_bType = CPythonPlayer::Instance().GetChangeLookWindowType();
	switch (static_cast<EChangeLookType>(c_bType))
	{
	case EChangeLookType::CHANGE_LOOK_TYPE_ITEM:
		return Py_BuildValue("i", static_cast<DWORD>(EChangeLookPrice::CHANGE_LOOK_ITEM_PRICE));
	case EChangeLookType::CHANGE_LOOK_TYPE_MOUNT:
		return Py_BuildValue("i", static_cast<DWORD>(EChangeLookPrice::CHANGE_LOOK_MOUNT_PRICE));
	}
	return Py_BuildValue("i", 0);
}
#endif

#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
PyObject* playerSetAcceRefineWindowOpen(PyObject* poSelf, PyObject* poArgs)
{
	int iType = 0;
	if (!PyTuple_GetInteger(poArgs, 0, &iType))
		return Py_BadArgument();

	CPythonPlayer::Instance().SetAcceRefineWindowOpen(iType);
	return Py_BuildNone();
}

PyObject* playerGetAcceRefineWindowOpen(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().GetAcceRefineWindowOpen());
}
#endif

PyObject* playerGetLevel(PyObject* poSelf, PyObject* poArgs)
{
	DWORD dwLevel = CPythonPlayer::Instance().GetStatus(POINT_LEVEL);
	return Py_BuildValue("l", dwLevel);
}

#if defined(ENABLE_CONQUEROR_LEVEL)
PyObject* playerGetConquerorLevel(PyObject* poSelf, PyObject* poArgs)
{
	DWORD dwLevel = CPythonPlayer::Instance().GetStatus(POINT_CONQUEROR_LEVEL);
	return Py_BuildValue("l", dwLevel);
}

PyObject* playerGetConquerorEXP(PyObject* poSelf, PyObject* poArgs)
{
	DWORD dwSungMaExp = CPythonPlayer::Instance().GetStatus(POINT_CONQUEROR_EXP);
	return Py_BuildValue("l", dwSungMaExp);
}
#endif

#if defined(ENABLE_LOADING_TIP)
PyObject* playerGetLoadingTip(PyObject* poSelf, PyObject* poArgs)
{
	const char* szLoadingTip;
	long lMapIndex;

	lMapIndex = CPythonNetworkStream::Instance().GetMapIndex();
	szLoadingTip = CPythonNetworkStream::Instance().GetLoadingTipVnum(lMapIndex);

	return Py_BuildValue("s", szLoadingTip);
}
#endif

PyObject* playerCheckAffect(PyObject* poSelf, PyObject* poArgs)
{
	DWORD dwType;
	if (!PyTuple_GetUnsignedLong(poArgs, 0, &dwType))
		return Py_BadArgument();

	WORD wApplyOn;
	if (!PyTuple_GetInteger(poArgs, 1, &wApplyOn))
		return Py_BadArgument();

	int iAffIndex = CPythonPlayer::Instance().GetAffectDataIndex(dwType, wApplyOn);
	return Py_BuildValue("b", iAffIndex != -1);
}

PyObject* playerSetParalysis(PyObject* poSelf, PyObject* poArgs)
{
	int isParalysis;
	if (!PyTuple_GetInteger(poArgs, 0, &isParalysis))
		return Py_BuildException();

	CInstanceBase* pMainInstance = CPythonPlayer::Instance().NEW_GetMainActorPtr();
	if (pMainInstance)
		pMainInstance->GetGraphicThingInstanceRef().SetParalysis(isParalysis ? true : false);

	return Py_BuildNone();
}

#if defined(ENABLE_KEYCHANGE_SYSTEM)
PyObject* playerOpenKeyChangeWindow(PyObject* poSelf, PyObject* poArgs)
{
	CPythonPlayer::Instance().OpenKeyChangeWindow();
	return Py_BuildNone();
}

PyObject* playerIsOpenKeySettingWindow(PyObject* poSelf, PyObject* poArgs)
{
	BOOL bSet = 0;
	if (!PyTuple_GetInteger(poArgs, 0, &bSet))
		return Py_BadArgument();

	CPythonPlayer::Instance().IsOpenKeySettingWindow(bSet);
	return Py_BuildNone();
}

PyObject* playerKeySettingClear(PyObject* poSelf, PyObject* poArgs)
{
	CPythonPlayer::Instance().KeySettingClear();
	return Py_BuildNone();
}

PyObject* playerKeySetting(PyObject* poSelf, PyObject* poArgs)
{
	int iKey = 0;
	if (!PyTuple_GetInteger(poArgs, 0, &iKey))
		return Py_BadArgument();

	int iKeyFunction = 0;
	if (!PyTuple_GetInteger(poArgs, 1, &iKeyFunction))
		return Py_BadArgument();

	CPythonPlayer::Instance().KeySetting(iKey, iKeyFunction);
	return Py_BuildNone();
}

PyObject* playerOnKeyDown(PyObject* poSelf, PyObject* poArgs)
{
	int iKey = 0;
	if (!PyTuple_GetInteger(poArgs, 0, &iKey))
		return Py_BadArgument();

	CPythonPlayer::Instance().OnKeyDown(iKey);
	return Py_BuildNone();
}

PyObject* playerOnKeyUp(PyObject* poSelf, PyObject* poArgs)
{
	int iKey = 0;
	if (!PyTuple_GetInteger(poArgs, 0, &iKey))
		return Py_BadArgument();

	CPythonPlayer::Instance().OnKeyUp(iKey);
	return Py_BuildNone();
}
#endif

#if defined(ENABLE_AURA_COSTUME_SYSTEM)
PyObject* playerGetAuraItemID(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotPos;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotPos))
		return Py_BadArgument();

	TItemData* pAuraItemInstance;
	if (!CPythonPlayer::Instance().GetAuraItemDataPtr(iSlotPos, &pAuraItemInstance))
		return Py_BuildException();

	return Py_BuildValue("i", pAuraItemInstance->vnum);
}

PyObject* playerGetAuraItemCount(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotPos;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotPos))
		return Py_BadArgument();

	TItemData* pAuraItemInstance;
	if (!CPythonPlayer::Instance().GetAuraItemDataPtr(iSlotPos, &pAuraItemInstance))
		return Py_BuildException();

	return Py_BuildValue("i", pAuraItemInstance->count);
}

PyObject* playerGetAuraItemMetinSocket(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotPos;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotPos))
		return Py_BadArgument();
	int iMetinSocketIndex;
	if (!PyTuple_GetInteger(poArgs, 1, &iMetinSocketIndex))
		return Py_BadArgument();

	TItemData* pAuraItemInstance;
	if (!CPythonPlayer::Instance().GetAuraItemDataPtr(iSlotPos, &pAuraItemInstance))
		return Py_BuildException();

	if (iMetinSocketIndex >= ITEM_SOCKET_SLOT_MAX_NUM || iMetinSocketIndex < 0)
		return Py_BuildException();

	return Py_BuildValue("i", pAuraItemInstance->alSockets[iMetinSocketIndex]);
}

PyObject* playerGetAuraItemAttribute(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotPos;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotPos))
		return Py_BadArgument();
	int iAttributeSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 1, &iAttributeSlotIndex))
		return Py_BadArgument();

	TItemData* pAuraItemInstance;
	if (!CPythonPlayer::Instance().GetAuraItemDataPtr(iSlotPos, &pAuraItemInstance) || (iAttributeSlotIndex >= ITEM_ATTRIBUTE_SLOT_MAX_NUM || iAttributeSlotIndex < 0))
		return Py_BuildValue("ii", 0, 0);

	TPlayerItemAttribute kAttr = pAuraItemInstance->aAttr[iAttributeSlotIndex];
	return Py_BuildValue("ii", kAttr.wType, kAttr.sValue);
}

#if defined(ENABLE_APPLY_RANDOM)
PyObject* playerGetAuraItemApplyRandom(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotPos;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotPos))
		return Py_BadArgument();
	int iApplyRandom;
	if (!PyTuple_GetInteger(poArgs, 1, &iApplyRandom))
		return Py_BadArgument();

	TItemData* pAuraItemInstance;
	if (!CPythonPlayer::Instance().GetAuraItemDataPtr(iSlotPos, &pAuraItemInstance) || (iApplyRandom >= ITEM_APPLY_RANDOM_SLOT_MAX_NUM || iApplyRandom < 0))
		return Py_BuildValue("ii", 0, 0);

	TPlayerItemAttribute kApply= pAuraItemInstance->aApplyRandom[iApplyRandom];
	return Py_BuildValue("ii", kApply.wType, kApply.sValue);
}
#endif

#if defined(ENABLE_ITEM_VALUE10)
PyObject* playerGetAuraItemMinMaxValue(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotPos;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotPos))
		return Py_BadArgument();
	int iMinMaxValue;
	if (!PyTuple_GetInteger(poArgs, 1, &iMinMaxValue))
		return Py_BadArgument();

	TItemData* pAuraItemInstance;
	if (!CPythonPlayer::Instance().GetAuraItemDataPtr(iSlotPos, &pAuraItemInstance))
		return Py_BuildException();

	if (iMinMaxValue >= ITEM_MIN_MAX_VALUE_MAX_NUM || iMinMaxValue < 0)
		return Py_BuildException();

	return Py_BuildValue("i", pAuraItemInstance->alMinMaxValue[iMinMaxValue]);
}
#endif

PyObject* playerIsAuraRefineWindowEmpty(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().IsAuraRefineWindowEmpty());
}

PyObject* playerGetAuraCurrentItemSlotCount(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().GetAuraCurrentItemSlotCount());
}

PyObject* playerIsAuraRefineWindowOpen(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().IsAuraRefineWindowOpen());
}

PyObject* playerGetAuraRefineWindowType(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().GetAuraRefineWindowType());
}

PyObject* playerFineMoveAuraItemSlot(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().FineMoveAuraItemSlot());
}

PyObject* playerSetAuraActivatedItemSlot(PyObject* poSelf, PyObject* poArgs)
{
	BYTE bAuraSlotPos;
	if (!PyTuple_GetByte(poArgs, 0, &bAuraSlotPos))
		return Py_BuildException();

	TItemPos ItemCell;
	if (!PyTuple_GetByte(poArgs, 1, &ItemCell.window_type))
		return Py_BuildException();
	if (!PyTuple_GetInteger(poArgs, 2, &ItemCell.cell))
		return Py_BuildException();

	CPythonPlayer::Instance().SetActivatedAuraSlot(bAuraSlotPos, ItemCell);
	return Py_BuildNone();
}

PyObject* playerFindActivatedAuraSlot(PyObject* poSelf, PyObject* poArgs)
{
	TItemPos ItemCell;
	if (!PyTuple_GetByte(poArgs, 0, &ItemCell.window_type))
		return Py_BuildException();
	if (!PyTuple_GetInteger(poArgs, 1, &ItemCell.cell))
		return Py_BuildException();

	return Py_BuildValue("i", CPythonPlayer::Instance().FindActivatedAuraSlot(ItemCell));
}

PyObject* playerFindUsingAuraSlot(PyObject* poSelf, PyObject* poArgs)
{
	BYTE bAuraSlotPos;
	if (!PyTuple_GetInteger(poArgs, 0, &bAuraSlotPos))
		return Py_BuildException();

	TItemPos ItemCell = CPythonPlayer::Instance().FindUsingAuraSlot(bAuraSlotPos);
	return Py_BuildValue("(ii)", ItemCell.window_type, ItemCell.cell);
}

PyObject* playerGetAuraRefineInfo(PyObject* poSelf, PyObject* poArgs)
{
	BYTE bLevel;
	if (!PyTuple_GetByte(poArgs, 0, &bLevel))
		return Py_BuildException();

	BYTE bRefineInfoIndex;
	if (!PyTuple_GetByte(poArgs, 1, &bRefineInfoIndex))
		return Py_BuildException();

	const int* info = GetAuraRefineInfo(bLevel);
	if (!info || bRefineInfoIndex < AURA_REFINE_INFO_STEP || bRefineInfoIndex >= AURA_REFINE_INFO_MAX)
		return Py_BuildValue("i", 0);

	return Py_BuildValue("i", info[bRefineInfoIndex]);
}

PyObject* playerGetAuraRefineInfoExpPer(PyObject* poSelf, PyObject* poArgs)
{
	BYTE bAuraRefineInfoSlot;
	if (!PyTuple_GetInteger(poArgs, 0, &bAuraRefineInfoSlot))
		return Py_BuildException();

	return Py_BuildValue("i", CPythonPlayer::Instance().GetAuraRefineInfoExpPct(bAuraRefineInfoSlot));
}

PyObject* playerGetAuraRefineInfoLevel(PyObject* poSelf, PyObject* poArgs)
{
	BYTE bAuraRefineInfoSlot;
	if (!PyTuple_GetInteger(poArgs, 0, &bAuraRefineInfoSlot))
		return Py_BuildException();

	return Py_BuildValue("i", CPythonPlayer::Instance().GetAuraRefineInfoLevel(bAuraRefineInfoSlot));
}
#endif

PyObject* playerNPOS(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("(ii)", NPOS.window_type, NPOS.cell);
}

#if defined(ENABLE_GROWTH_PET_SYSTEM)
PyObject* playerGetPetItem(PyObject* poSelf, PyObject* poArgs)
{
	int pet_item_id;
	if (!PyTuple_GetInteger(poArgs, 0, &pet_item_id))
		return Py_BadArgument();

	const auto petInfo = CPythonPlayer::Instance().GetPetInfo(pet_item_id);
	if (!petInfo.pet_id)
		return Py_BadArgument();

	char szPetName[CItemData::PET_NAME_MAX_SIZE + 1];
	strncpy(szPetName, petInfo.pet_nick, sizeof(szPetName));

	char szPetHP[10];
	sprintf(szPetHP, "%.1f", petInfo.pet_hp);

	char szPetDEF[10];
	sprintf(szPetDEF, "%.1f", petInfo.pet_def);

	char szPetSP[10];
	sprintf(szPetSP, "%.1f", petInfo.pet_sp);

	return Py_BuildValue("iiisssss", petInfo.pet_level, petInfo.evol_level, petInfo.pet_birthday,
		szPetName, szPetHP, szPetDEF, szPetSP, "");
}

PyObject* playerGetActivePetItemId(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().GetActivePetItemID());
}

PyObject* playerGetActivePetItemVNum(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().GetActivePetItemVnum());
}

PyObject* playerGetPetExpPoints(PyObject* poSelf, PyObject* poArgs)
{
	int pet_item_id;
	if (!PyTuple_GetInteger(poArgs, 0, &pet_item_id))
		return Py_BadArgument();

	const auto petInfo = CPythonPlayer::Instance().GetPetInfo(pet_item_id);
	if (!petInfo.pet_id)
		return Py_BadArgument();

	const int curExp = petInfo.exp_monster;
	const int nextEXP = petInfo.next_exp_monster;

	const int itemEXP = petInfo.exp_item;
	const int itemMaxExp = petInfo.next_exp_item;

	return Py_BuildValue("iiii", curExp, nextEXP, itemEXP, itemMaxExp);
}

PyObject* playerGetPetItemVNumInBag(PyObject* poSelf, PyObject* poArgs)
{
	int pet_item_id;
	if (!PyTuple_GetInteger(poArgs, 0, &pet_item_id))
		return Py_BadArgument();

	const auto petInfo = CPythonPlayer::Instance().GetPetInfo(pet_item_id);
	if (!petInfo.pet_id)
		return Py_BadArgument();

	return Py_BuildValue("i", petInfo.pet_vnum);
}

PyObject* playerGetPetSkill(PyObject* poSelf, PyObject* poArgs)
{
	int pet_item_id;
	if (!PyTuple_GetInteger(poArgs, 0, &pet_item_id))
		return Py_BadArgument();

	const auto petInfo = CPythonPlayer::Instance().GetPetInfo(pet_item_id);
	if (!petInfo.pet_id)
		return Py_BadArgument();

	return Py_BuildValue("iiiiiiiiii", petInfo.skill_count,
		petInfo.skill_vnum[0], petInfo.skill_level[0], petInfo.skill_cool[0],
		petInfo.skill_vnum[1], petInfo.skill_level[1], petInfo.skill_cool[1],
		petInfo.skill_vnum[2], petInfo.skill_level[2], petInfo.skill_cool[2]);
}

PyObject* playerGetPetLifeTime(PyObject* poSelf, PyObject* poArgs)
{
	int pet_item_id;
	if (!PyTuple_GetInteger(poArgs, 0, &pet_item_id))
		return Py_BadArgument();

	const auto petInfo = CPythonPlayer::Instance().GetPetInfo(pet_item_id);
	if (!petInfo.pet_id)
		return Py_BadArgument();

	return Py_BuildValue("ii", petInfo.pet_end_time, petInfo.pet_max_time);
}

PyObject* playerGetPetSkillByIndex(PyObject* poSelf, PyObject* poArgs)
{
	int pet_item_id;
	if (!PyTuple_GetInteger(poArgs, 0, &pet_item_id))
		return Py_BadArgument();

	int pet_skill_slot;
	if (!PyTuple_GetInteger(poArgs, 1, &pet_skill_slot))
		return Py_BadArgument();

	if (pet_skill_slot < 0 || pet_skill_slot >= 3)
		return Py_BuildException();

	const auto petInfo = CPythonPlayer::Instance().GetPetInfo(pet_item_id);
	if (!petInfo.pet_id)
		return Py_BadArgument();

	const auto pet_skill_vnum = petInfo.skill_vnum[pet_skill_slot];
	const auto pet_skill_level = petInfo.skill_level[pet_skill_slot];

	CPythonSkillPet::SSkillDataPet* c_pSkillData;
	if (!CPythonSkillPet::Instance().GetSkillData(pet_skill_vnum, &c_pSkillData))
		return Py_BuildException();

	const int formula1 = petInfo.skill_formula1[pet_skill_slot];
	const int next_formula1 = petInfo.next_skill_formula1[pet_skill_slot];

	const float formula2 = petInfo.skill_formula2[pet_skill_slot];
	const float next_formula2 = petInfo.next_skill_formula2[pet_skill_slot];

	const bool bonus_value = (pet_skill_level == 20) ? true : false; // need rework

	return Py_BuildValue("iiififi", pet_skill_vnum, pet_skill_level, formula1, formula2, next_formula1, next_formula2, bonus_value);
}

PyObject* playerCanUsePetCoolTimeCheck(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", 1);
}

PyObject* playerSetOpenPetHatchingWindow(PyObject* poSelf, PyObject* poArgs)
{
	bool bisOpenPetHatchingWindow = false;
	if (!PyTuple_GetBoolean(poArgs, 0, &bisOpenPetHatchingWindow))
		return Py_BadArgument();

	CPythonPlayer::Instance().SetOpenPetHatchingWindow(bisOpenPetHatchingWindow);

	return Py_BuildNone();
}

PyObject* playerIsOpenPetHatchingWindow(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().IsOpenPetHatchingWindow());
}

PyObject* playerSetOpenPetFeedWindow(PyObject* poSelf, PyObject* poArgs)
{
	bool bisOpenPetFeedWindow = false;
	if (!PyTuple_GetBoolean(poArgs, 0, &bisOpenPetFeedWindow))
		return Py_BadArgument();

	CPythonPlayer::Instance().SetOpenPetFeedWindow(bisOpenPetFeedWindow);

	return Py_BuildNone();
}

PyObject* playerIsOpenPetFeedWindow(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().IsOpenPetFeedWindow());
}

PyObject* playerCanUseGrowthPetQuickSlot(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", 1);
}

PyObject* playerSetOpenPetNameChangeWindow(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildNone();
}

PyObject* playerCanAttachToPetAttrChangeSlot(PyObject* poSelf, PyObject* poArgs)
{
	if (PyTuple_Size(poArgs) != 3)
		return Py_BuildException();

	int selectedSlotPos;
	if (!PyTuple_GetInteger(poArgs, 0, &selectedSlotPos))
		return Py_BuildException();

	int attachedSlotType;
	if (!PyTuple_GetInteger(poArgs, 1, &attachedSlotType))
		return Py_BuildException();

	int attachedSlotPos;
	if (!PyTuple_GetInteger(poArgs, 2, &attachedSlotPos))
		return Py_BuildException();

	if (selectedSlotPos < 0 || selectedSlotPos > 1)
		return Py_BuildException("SlotIndex Error");

	TItemPos Cell;
	if (!PyTuple_GetByte(poArgs, 1, &Cell.window_type))
		return Py_BadArgument();

	if (!PyTuple_GetInteger(poArgs, 2, &Cell.cell))
		return Py_BadArgument();

	const int ItemType = CPythonPlayer::Instance().GetItemTypeBySlot(Cell);
	const int ItemSubType = CPythonPlayer::Instance().GetItemSubTypeBySlot(Cell);

	if (CItemData::ITEM_TYPE_PET != ItemType || (CItemData::PET_UPBRINGING != ItemSubType && CItemData::PET_ATTR_CHANGE != ItemSubType))
		return Py_BuildValue("i", FALSE);

	if (selectedSlotPos == 0)
	{
		if (CItemData::PET_UPBRINGING != ItemSubType)
			return Py_BuildValue("i", FALSE);
	}
	else if (selectedSlotPos == 1)
	{
		if (CPythonPlayer::Instance().GetAttrChangeWindowSlotByAttachedInvenSlot(0) < 0)
			return Py_BuildValue("i", FALSE);

		if (CItemData::PET_ATTR_CHANGE != ItemSubType)
			return Py_BuildValue("i", FALSE);
	}

	const int iValue = CPythonPlayer::Instance().GetAttrChangeWindowSlotByAttachedInvenSlot(selectedSlotPos);
	if (iValue < 0)
		return Py_BuildValue("i", TRUE);

	return Py_BuildValue("i", FALSE);
}

PyObject* playerGetInvenSlotAttachedToPetAttrChangeWindowSlot(PyObject* poSelf, PyObject* poArgs)
{
	int attachedSlotPos;
	if (!PyTuple_GetInteger(poArgs, 0, &attachedSlotPos))
		return Py_BuildException();

	const int iValue = CPythonPlayer::Instance().GetAttrChangeWindowSlotByAttachedInvenSlot(attachedSlotPos);
	if (iValue < 0)
		return Py_BuildValue("i", -1);

	return Py_BuildValue("i", iValue);
}

PyObject* playerGetPetAttrChangeWindowSlotByAttachedInvenSlot(PyObject* poSelf, PyObject* poArgs)
{
	int attachedSlotPos;
	if (!PyTuple_GetInteger(poArgs, 0, &attachedSlotPos))
		return Py_BuildException();

	for (int i = 0; i < PET_WND_SLOT_ATTR_CHANGE_MAX; ++i)
	{
		const int selectedSlotPos = CPythonPlayer::Instance().GetAttrChangeWindowSlotByAttachedInvenSlot(i);
		if (attachedSlotPos == selectedSlotPos)
			return Py_BuildValue("i", 0);
	}

	return Py_BuildValue("i", PET_WND_SLOT_ATTR_CHANGE_MAX);
}

PyObject* playerSetItemPetAttrChangeWindowActivedItemSlot(PyObject* poSelf, PyObject* poArgs)
{
	int iSlot;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlot))
		return Py_BuildException();

	int iIndex;
	if (!PyTuple_GetInteger(poArgs, 1, &iIndex))
		return Py_BuildException();

	CPythonPlayer::Instance().SetItemAttrChangeWindowActivedItemSlot(iSlot, iIndex);
	return Py_BuildNone();
}
#endif

PyObject* playerIsOpenSafeBox(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().IsOpenSafeBox());
}

PyObject* playerSetOpenSafeBox(PyObject* poSelf, PyObject* poArgs)
{
	int openState;
	if (!PyTuple_GetInteger(poArgs, 0, &openState))
		return Py_BadArgument();

	CPythonPlayer::Instance().SetOpenSafeBox(openState);
	return Py_BuildValue("i", 0);
}

PyObject* playerIsOpenMall(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().IsOpenMall());
}

PyObject* playerSetOpenMall(PyObject* poSelf, PyObject* poArgs)
{
	int openState;
	if (!PyTuple_GetInteger(poArgs, 0, &openState))
		return Py_BadArgument();

	CPythonPlayer::Instance().SetOpenMall(openState);
	return Py_BuildValue("i", 0);
}

#if defined(ENABLE_LUCKY_BOX)
PyObject* playerSendLuckyBoxAction(PyObject* poSelf, PyObject* poArgs)
{
	BYTE bAction;
	if (!PyTuple_GetByte(poArgs, 0, &bAction))
		return Py_BuildException();

	CPythonNetworkStream::Instance().SendLuckyBoxActionPacket(bAction);
	return Py_BuildNone();
}
#endif

PyObject* playerGetItemSlotIndex(PyObject* poSelf, PyObject* poArgs)
{
	int iVnum;
	if (!PyTuple_GetInteger(poArgs, 0, &iVnum))
		return Py_BuildException();

	int slotIndex = CPythonPlayer::Instance().GetItemSlotIndex(iVnum);
	return Py_BuildValue("i", slotIndex);
}

PyObject* playerGetMaxGold(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("L", (long long)GOLD_MAX);
}

PyObject* playerGetMaxCheque(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CHEQUE_MAX);
}

#if defined(ENABLE_EXTEND_INVEN_SYSTEM)
PyObject* playerGetInventory(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().GetStatus(POINT_INVENTORY_UNLOCK));
}

PyObject* playerIsExInvenKey(PyObject* poSelf, PyObject* poArgs)
{
	int vnum;
	if (!PyTuple_GetInteger(poArgs, 0,&vnum))
		return Py_BuildException();

	if (vnum == INVENTORY_OPEN_KEY_VNUM || vnum == INVENTORY_OPEN_KEY_VNUM2)
		return Py_BuildValue("i", TRUE);

	return Py_BuildValue("i", FALSE);
}
#endif

#if defined(ENABLE_GAME_OPTION_ESCAPE)
PyObject* playerCanEscapeState(PyObject* poSelf, PyObject* poArgs)
{
	if (CPythonPlayer::Instance().IsDead() || CPythonPlayer::Instance().IsPoly())
		return Py_BuildValue("b", false);

	return Py_BuildValue("b", true);
}
#endif

#if defined(ENABLE_CUBE_RENEWAL)
PyObject* playerIsCubeRenewalOpen(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().IsOpenCubeRenewal());
}
#endif

#if defined(ENABLE_SET_ITEM)
PyObject* playerGetSetItemEffect(PyObject* poSelf, PyObject* poArgs)
{
	int iAffectType;
	if (!PyTuple_GetInteger(poArgs, 0, &iAffectType))
		return Py_BadArgument();

	PyObject* poDict = PyDict_New();
	for (const auto& it : CPythonPlayer::Instance().GetAffectDataVector(iAffectType))
		PyDict_SetItem(poDict, Py_BuildValue("i", PointTypeToApplyType(it.wApplyOn)), Py_BuildValue("i", it.lApplyValue));

	return Py_BuildValue("O", poDict);
}

PyObject* playerEmptySetItemEffect(PyObject* poSelf, PyObject* poArgs)
{
	int iAffectType;
	if (!PyTuple_GetInteger(poArgs, 0, &iAffectType))
		return Py_BadArgument();

	return Py_BuildValue("b", CPythonPlayer::Instance().GetAffectDataIndex(iAffectType, 0) == -1);
}

PyObject* playerGetItemSetValue(PyObject * poSelf, PyObject* poArgs)
{
	switch (PyTuple_Size(poArgs))
	{
		case 1:
		{
			int iSlotIndex;
			if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
				return Py_BuildException();

			uint8_t bSetItem = CPythonPlayer::Instance().GetItemSetValue(TItemPos(INVENTORY, iSlotIndex));
			return Py_BuildValue("i", bSetItem);
		}
		case 2:
		{
			TItemPos Cell;
			if (!PyTuple_GetByte(poArgs, 0, &Cell.window_type))
				return Py_BuildException();

			if (!PyTuple_GetInteger(poArgs, 1, &Cell.cell))
				return Py_BuildException();

			uint8_t bSetItem = CPythonPlayer::Instance().GetItemSetValue(Cell);
			return Py_BuildValue("i", bSetItem);
		}
		default:
			return Py_BuildException();
	}	
}

PyObject* playerCanSetItemClearItem(PyObject* poSelf, PyObject* poArgs)
{
	int iScrollVNum;
	TItemPos Cell;
	switch (PyTuple_Size(poArgs))
	{
	case 2:
		if (!PyTuple_GetInteger(poArgs, 0, &iScrollVNum))
			return Py_BadArgument();
		if (!PyTuple_GetInteger(poArgs, 1, &Cell.cell))
			return Py_BadArgument();
		break;

	case 3:
		if (!PyTuple_GetInteger(poArgs, 0, &iScrollVNum))
			return Py_BadArgument();
		if (!PyTuple_GetInteger(poArgs, 1, &Cell.window_type))
			return Py_BadArgument();
		if (!PyTuple_GetInteger(poArgs, 2, &Cell.cell))
			return Py_BadArgument();
		break;

	default:
		return Py_BuildException();
	}

	// Scroll
	CItemManager::Instance().SelectItemData(iScrollVNum);
	CItemData* pSealScrollItemData = CItemManager::Instance().GetSelectedItemDataPointer();
	if (!pSealScrollItemData)
		return Py_BuildException("Can't find item data");

	// Destination ItemData
	CItemManager::Instance().SelectItemData(CPythonPlayer::Instance().GetItemIndex(Cell));
	CItemData* pDestItemData = CItemManager::Instance().GetSelectedItemDataPointer();
	if (!pDestItemData)
		return Py_BuildException("Can't find item data");

	// Destination Item
	const TItemData* pDestItem = CPythonPlayer::Instance().GetItemData(Cell);
	if (!pDestItem)
		return Py_BuildException("Cell(%d, %d) item is null", Cell.window_type, Cell.cell);

	// Bind-Item
	if ((pSealScrollItemData->GetType() == CItemData::ITEM_TYPE_USE) || (pSealScrollItemData->GetSubType() == CItemData::USE_SPECIAL) || (pSealScrollItemData->GetIndex() == 39115))
	{
		if (pDestItem->set_value)
			return Py_BuildValue("i", TRUE);
	}

	return Py_BuildValue("i", FALSE);
}
#endif

#if defined(ENABLE_FISHING_RENEWAL)
PyObject* playerQuitFishing(PyObject* poSelf, PyObject* poArgs)
{
	int iSuccess = 0;
	if (!PyTuple_GetInteger(poArgs, 0, &iSuccess))
		return Py_BadArgument();

	CPythonNetworkStream::Instance().SendFishingPacket(0, iSuccess);

	return Py_BuildNone();
}
#endif

#if defined(ENABLE_MOVE_COSTUME_ATTR)
PyObject* playerSetItemCombinationWindowActivedItemSlot(PyObject* poSelf, PyObject* poArgs)
{
	BYTE bSlotType;
	if (!PyTuple_GetByte(poArgs, 0, &bSlotType))
		return Py_BadArgument();

	int iSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 1, &iSlotIndex))
		return Py_BadArgument();

	if (bSlotType >= ECombSlotType::COMB_WND_SLOT_MAX)
		return Py_BuildException();

	CPythonPlayer::Instance().SetItemCombinationWindowActivedItemSlot(bSlotType, iSlotIndex);

	return Py_BuildNone();
}

PyObject* playerGetInvenSlotAttachedToConbWindowSlot(PyObject* poSelf, PyObject* poArgs)
{
	BYTE bSlotType;
	if (!PyTuple_GetByte(poArgs, 0, &bSlotType))
		return Py_BadArgument();

	if (bSlotType >= ECombSlotType::COMB_WND_SLOT_MAX)
		return Py_BuildException();

	return Py_BuildValue("i", CPythonPlayer::Instance().GetInvenSlotAttachedToConbWindowSlot(bSlotType));
}

PyObject* playerGetConbWindowSlotByAttachedInvenSlot(PyObject* poSelf, PyObject* poArgs)
{
	int iSlotIndex;
	if (!PyTuple_GetInteger(poArgs, 0, &iSlotIndex))
		return Py_BadArgument();

	BYTE bRet = 0;
	while (bRet < ECombSlotType::COMB_WND_SLOT_MAX 
		&& CPythonPlayer::Instance().GetInvenSlotAttachedToConbWindowSlot(bRet) != iSlotIndex)
		bRet++;

	return Py_BuildValue("i", bRet);
}

PyObject* playerCanAttachToCombMediumSlot(PyObject* poSelf, PyObject* poArgs)
{
	BYTE bSlotType;
	if (!PyTuple_GetByte(poArgs, 0, &bSlotType))
		return Py_BadArgument();

	TItemPos Cell;
	if (!PyTuple_GetByte(poArgs, 1, &Cell.window_type))
		return Py_BuildException();
	if (!PyTuple_GetInteger(poArgs, 2, &Cell.cell))
		return Py_BuildException();

	if (bSlotType != ECombSlotType::COMB_WND_SLOT_MEDIUM || Cell.window_type != INVENTORY)
		return Py_BuildValue("b", false);

	const TItemData* pItem = CPythonPlayer::Instance().GetItemData(Cell);
	if (pItem == nullptr)
		return Py_BuildValue("b", false);

	CItemData* pItemData = nullptr;
	if (!CItemManager::Instance().GetItemDataPointer(pItem->vnum, &pItemData))
		return Py_BuildValue("b", false);

	const bool bRet = pItemData->GetType() == CItemData::EItemType::ITEM_TYPE_MEDIUM 
		&& (pItemData->GetSubType() == CItemData::EItemMediumSubTypes::MEDIUM_MOVE_COSTUME_ATTR || pItemData->GetSubType() == CItemData::EItemMediumSubTypes::MEDIUM_MOVE_ACCE_ATTR);

	return Py_BuildValue("b", bRet);
}

PyObject* playerCanAttachToCombItemSlot(PyObject* poSelf, PyObject* poArgs)
{
	BYTE bSlotType;
	if (!PyTuple_GetByte(poArgs, 0, &bSlotType))
		return Py_BadArgument();

	TItemPos Cell;
	if (!PyTuple_GetByte(poArgs, 1, &Cell.window_type))
		return Py_BuildException();
	if (!PyTuple_GetInteger(poArgs, 2, &Cell.cell))
		return Py_BuildException();

	if ((bSlotType != ECombSlotType::COMB_WND_SLOT_BASE && bSlotType != ECombSlotType::COMB_WND_SLOT_MATERIAL) 
		|| Cell.window_type != INVENTORY)
		return Py_BuildValue("b", false);

	const TItemData* pItem = CPythonPlayer::Instance().GetItemData(Cell);
	if (pItem == nullptr)
		return Py_BuildValue("b", false);

	CItemData* pItemData = nullptr;
	if (!CItemManager::Instance().GetItemDataPointer(pItem->vnum, &pItemData))
		return Py_BuildValue("b", false);

	if (pItemData->GetType() != CItemData::EItemType::ITEM_TYPE_COSTUME)
		return Py_BuildValue("b", false);

	// Check for bonus
	bool bHasAttr = false;
	for (BYTE i = 0; i < ITEM_ATTRIBUTE_SLOT_MAX_NUM; i++)
	{
		if (pItem->aAttr[i].wType != 0)
		{
			bHasAttr = true;
			break;
		}
	}
	for (BYTE i = 0; i < ITEM_APPLY_RANDOM_SLOT_MAX_NUM; i++)
	{
		if (pItem->aApplyRandom[i].wType != 0)
		{
			bHasAttr = true;
			break;
		}
	}
	if (pItem->dwRefineElement)
		bHasAttr = true;

	if (
		bSlotType == ECombSlotType::COMB_WND_SLOT_BASE && 
		// If it's an acce, left item must hasn't any attr, if it's other costum, he must has attr
		(bHasAttr && pItemData->GetSubType() == CItemData::COSTUME_ACCE || !bHasAttr && pItemData->GetSubType() != CItemData::COSTUME_ACCE)
	)
		return Py_BuildValue("b", false);
	else if (bSlotType == ECombSlotType::COMB_WND_SLOT_MATERIAL && !bHasAttr)
		return Py_BuildValue("b", false);


	const short sTransferTypeSlot = CPythonPlayer::Instance().GetInvenSlotAttachedToConbWindowSlot(ECombSlotType::COMB_WND_SLOT_MEDIUM);
	const short sDestSlot = CPythonPlayer::Instance().GetInvenSlotAttachedToConbWindowSlot(ECombSlotType::COMB_WND_SLOT_BASE);


	// No item in midle slot
	if (sTransferTypeSlot == -1)
		return Py_BuildValue("b", false);


	// Get Item in transfertype slot
	TItemPos TransferCell;
	TransferCell.window_type = INVENTORY;
	TransferCell.cell = sTransferTypeSlot;

	// Costum
	if (
		CPythonPlayer::Instance().GetItemSubTypeBySlot(TransferCell) == CItemData::EItemMediumSubTypes::MEDIUM_MOVE_COSTUME_ATTR
		&& pItemData->GetSubType() == CItemData::COSTUME_ACCE
	)
		return Py_BuildValue("b", false);

	// Acce
	else{
		// Can't put other thing except acce
		if (pItemData->GetSubType() != CItemData::COSTUME_ACCE)
			return Py_BuildValue("b", false);
		// If it's Material, acce must has the same first metinSlot (absorption)
		if (sDestSlot != -1) {
			TItemPos slotIndex;
			slotIndex.window_type = INVENTORY;
			slotIndex.cell = sDestSlot;
			DWORD d = CPythonPlayer::Instance().GetItemMetinSocket(slotIndex, 0);
			DWORD dd = CPythonPlayer::Instance().GetItemMetinSocket(Cell, 0);
			bool sameAbsorptionRate = CPythonPlayer::Instance().GetItemMetinSocket(slotIndex, 0) == CPythonPlayer::Instance().GetItemMetinSocket(Cell, 0);
			return Py_BuildValue("b", sameAbsorptionRate);
		}
	}

	return Py_BuildValue("b", true);
}
#endif

#if defined(ENABLE_TREASURE_HUNT)
PyObject* playerSetTreasureHuntEnable(PyObject* poSelf, PyObject* poArgs)
{
	bool bEnable;
	if (!PyTuple_GetBoolean(poArgs, 0, &bEnable))
		return Py_BuildException();

	CPythonPlayer::Instance().SetTreasureHuntEnable(bEnable ? 1 : 0);
	return Py_BuildNone();
}

PyObject* playerGetTreasureHuntEnable(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonPlayer::Instance().GetTreasureHuntEnable());
}
#endif

void initPlayer()
{
	static PyMethodDef s_methods[] =
	{
		{ "GetAutoPotionInfo", playerGetAutoPotionInfo, METH_VARARGS },
		{ "SetAutoPotionInfo", playerSetAutoPotionInfo, METH_VARARGS },

		{ "PickCloseItem", playerPickCloseItem, METH_VARARGS },
		{ "PickAllCloseItems", playerPickAllCloseItems, METH_VARARGS },
		{ "SetGameWindow", playerSetGameWindow, METH_VARARGS },
		{ "RegisterEffect", playerRegisterEffect, METH_VARARGS },
		{ "RegisterCacheEffect", playerRegisterCacheEffect, METH_VARARGS },
		{ "SetMouseState", playerSetMouseState, METH_VARARGS },
		{ "SetMouseFunc", playerSetMouseFunc, METH_VARARGS },
		{ "GetMouseFunc", playerGetMouseFunc, METH_VARARGS },
		{ "SetMouseMiddleButtonState", playerSetMouseMiddleButtonState, METH_VARARGS },
		{ "SetMainCharacterIndex", playerSetMainCharacterIndex, METH_VARARGS },
		{ "GetMainCharacterIndex", playerGetMainCharacterIndex, METH_VARARGS },
		{ "GetMainCharacterName", playerGetMainCharacterName, METH_VARARGS },
		{ "GetMainCharacterPosition", playerGetMainCharacterPosition, METH_VARARGS },
		{ "IsMainCharacterIndex", playerIsMainCharacterIndex, METH_VARARGS },
		{ "CanAttackInstance", playerCanAttackInstance, METH_VARARGS },
		{ "IsActingTargetEmotion", playerIsActingTargetEmotion, METH_VARARGS },
		{ "IsActingEmotion", playerIsActingEmotion, METH_VARARGS },
		{ "IsPVPInstance", playerIsPVPInstance, METH_VARARGS },
		{ "IsSameEmpire", playerIsSameEmpire, METH_VARARGS },
		{ "IsChallengeInstance", playerIsChallengeInstance, METH_VARARGS },
		{ "IsRevengeInstance", playerIsRevengeInstance, METH_VARARGS },
		{ "IsCantFightInstance", playerIsCantFightInstance, METH_VARARGS },
		{ "GetCharacterDistance", playerGetCharacterDistance, METH_VARARGS },
		{ "IsInSafeArea", playerIsInSafeArea, METH_VARARGS },
		{ "IsMountingHorse", playerIsMountingHorse, METH_VARARGS },
		{ "IsObserverMode", playerIsObserverMode, METH_VARARGS },
		{ "ActEmotion", playerActEmotion, METH_VARARGS },

		{ "ShowPlayer", playerShowPlayer, METH_VARARGS },
		{ "HidePlayer", playerHidePlayer, METH_VARARGS },

		{ "ComboAttack", playerComboAttack, METH_VARARGS },

		{ "SetAutoCameraRotationSpeed", playerSetAutoCameraRotationSpeed, METH_VARARGS },
		{ "SetAttackKeyState", playerSetAttackKeyState, METH_VARARGS },
		{ "SetSingleDIKKeyState", playerSetSingleDIKKeyState, METH_VARARGS },
		{ "EndKeyWalkingImmediately", playerEndKeyWalkingImmediately, METH_VARARGS },
		{ "StartMouseWalking", playerStartMouseWalking, METH_VARARGS },
		{ "EndMouseWalking", playerEndMouseWalking, METH_VARARGS },
		{ "ResetCameraRotation", playerResetCameraRotation, METH_VARARGS },
		{ "SetQuickCameraMode", playerSetQuickCameraMode, METH_VARARGS },

		///////////////////////////////////////////////////////////////////////////////////////////

		{ "SetSkill", playerSetSkill, METH_VARARGS },
		{ "GetSkillIndex", playerGetSkillIndex, METH_VARARGS },
		{ "GetSkillSlotIndex", playerGetSkillSlotIndex, METH_VARARGS },
		{ "GetSkillGrade", playerGetSkillGrade, METH_VARARGS },
		{ "GetSkillLevel", playerGetSkillLevel, METH_VARARGS },
		{ "GetSkillCurrentEfficientPercentage", playerGetSkillCurrentEfficientPercentage, METH_VARARGS },
		{ "GetSkillNextEfficientPercentage", playerGetSkillNextEfficientPercentage, METH_VARARGS },
		{ "ClickSkillSlot", playerClickSkillSlot, METH_VARARGS },
		{ "ChangeCurrentSkillNumberOnly", playerChangeCurrentSkillNumberOnly, METH_VARARGS },
		{ "ClearSkillDict", playerClearSkillDict, METH_VARARGS },

		{ "GetItemIndex", playerGetItemIndex, METH_VARARGS },
		{ "GetItemFlags", playerGetItemFlags, METH_VARARGS },
		{ "IsAntiFlagBySlot", playerIsAntiFlagBySlot, METH_VARARGS },
		{ "GetItemTypeBySlot", playerGetItemTypeBySlot, METH_VARARGS },
		{ "GetItemSubTypeBySlot", playerGetItemSubTypeBySlot, METH_VARARGS },
		{ "IsSameItemVnum", playerIsSameItemVnum, METH_VARARGS },
		{ "GetItemCount", playerGetItemCount, METH_VARARGS },
		{ "GetItemCountByVnum", playerGetItemCountByVnum, METH_VARARGS },
		{ "GetItemMetinSocket", playerGetItemMetinSocket, METH_VARARGS },
#if defined(ENABLE_APPLY_RANDOM)
		{ "GetItemApplyRandom", playerGetItemApplyRandom, METH_VARARGS },
#endif
#if defined(ENABLE_ITEM_VALUE10)
		{ "GetItemMinMaxValue", playerGetItemMinMaxValue, METH_VARARGS },
#endif
		{ "GetItemAttribute", playerGetItemAttribute, METH_VARARGS },
		{ "GetISellItemPrice", playerGetISellItemPrice, METH_VARARGS },
		{ "MoveItem", playerMoveItem, METH_VARARGS },
		{ "SendClickItemPacket", playerSendClickItemPacket, METH_VARARGS },

#if defined(ENABLE_SOUL_BIND_SYSTEM)
		{ "CanSealItem", playerCanSealItem, METH_VARARGS },
		{ "GetItemSealDate", playerGetItemSealDate, METH_VARARGS },
		{ "GetItemUnSealLeftTime", playerGetItemUnSealLeftTime, METH_VARARGS },
#endif

#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
		// Change Look
		{ "GetChangeLookVnum", playerGetChangeLookVnum, METH_VARARGS },

		{ "SetChangeLookWindow", playerSetChangeLookWindow, METH_VARARGS },
		{ "GetChangeLookWindowOpen", playerGetChangeLookWindowOpen, METH_VARARGS },

		{ "SetChangeLookWindowType", playerSetChangeLookWindowType, METH_VARARGS },

		{ "GetChangeLookItemID", playerGetChangeLookItemID, METH_VARARGS },
		{ "GetChangeLookItemInvenSlot", playerGetChangeLookItemInvenSlot, METH_VARARGS },

		{ "GetChangeLookFreeYangItemID", playerGetChangeLookFreeYangItemID, METH_VARARGS },
		{ "GetChangeLookFreeYangInvenSlotPos", playerGetChangeLookFreeYangInvenSlotPos, METH_VARARGS },

		{ "CanChangeLookClearItem", playerCanChangeLookClearItem, METH_VARARGS },
		{ "GetChangeWIndowChangeLookVnum", playerGetChangeWIndowChangeLookVnum, METH_VARARGS },
		{ "GetChangeChangeLookPrice", playerGetChangeChangeLookPrice, METH_VARARGS },
#endif

#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
		{ "SetAcceRefineWindowOpen", playerSetAcceRefineWindowOpen, METH_VARARGS },
		{ "GetAcceRefineWindowOpen", playerGetAcceRefineWindowOpen, METH_VARARGS },
#endif

		///////////////////////////////////////////////////////////////////////////////////////////

		{ "GetName", playerGetName, METH_VARARGS },
		{ "GetJob", playerGetJob, METH_VARARGS },
		{ "GetRace", playerGetRace, METH_VARARGS },
		{ "GetPlayTime", playerGetPlayTime, METH_VARARGS },
		{ "SetPlayTime", playerSetPlayTime, METH_VARARGS },

		{ "IsSkillCoolTime", playerIsSkillCoolTime, METH_VARARGS },
		{ "GetSkillCoolTime", playerGetSkillCoolTime, METH_VARARGS },
		{ "IsSkillActive", playerIsSkillActive, METH_VARARGS },
		{ "UseGuildSkill", playerUseGuildSkill, METH_VARARGS },
		{ "AffectIndexToSkillIndex", playerAffectIndexToSkillIndex, METH_VARARGS },
		{ "GetEXP", playerGetEXP, METH_VARARGS },
		{ "GetStatus", playerGetStatus, METH_VARARGS },
		{ "SetStatus", playerSetStatus, METH_VARARGS },
		{ "GetElk", playerGetElk, METH_VARARGS },
#if defined(ENABLE_CHEQUE_SYSTEM)
		{ "GetCheque", playerGetCheque, METH_VARARGS },
#endif
#if defined(ENABLE_GEM_SYSTEM)
		{ "GetGem", playerGetGem, METH_VARARGS },
		{ "GetGemShopItemID", playerGetGemShopItemID, METH_VARARGS },
		{ "GetGemShopOpenSlotCount", playerGetGemShopOpenSlotCount, METH_VARARGS },
		{ "GetGemShopOpenSlotItemCount", playerGetGemShopOpenSlotItemCount, METH_VARARGS },
		{ "GetGemShopRefreshTime", playerGetGemShopRefreshTime, METH_VARARGS },
		{ "IsGemShopWindowOpen", playerIsGemShopWindowOpen, METH_VARARGS },
		{ "SetGemShopWindowOpen", playerSetGemShopWindowOpen, METH_VARARGS },
#endif
		{ "GetMoney", playerGetElk, METH_VARARGS },
		{ "GetGuildID", playerGetGuildID, METH_VARARGS },
		{ "GetGuildName", playerGetGuildName, METH_VARARGS },
		{ "GetAlignmentData", playerGetAlignmentData, METH_VARARGS },
		{ "RequestAddLocalQuickSlot", playerRequestAddLocalQuickSlot, METH_VARARGS },
		{ "RequestAddToEmptyLocalQuickSlot", playerRequestAddToEmptyLocalQuickSlot, METH_VARARGS },
		{ "RequestDeleteGlobalQuickSlot", playerRequestDeleteGlobalQuickSlot, METH_VARARGS },
		{ "RequestMoveGlobalQuickSlotToLocalQuickSlot", playerRequestMoveGlobalQuickSlotToLocalQuickSlot, METH_VARARGS },
		{ "RequestUseLocalQuickSlot", playerRequestUseLocalQuickSlot, METH_VARARGS },
		{ "LocalQuickSlotIndexToGlobalQuickSlotIndex", playerLocalQuickSlotIndexToGlobalQuickSlotIndex, METH_VARARGS },

		{ "GetQuickPage", playerGetQuickPage, METH_VARARGS },
		{ "SetQuickPage", playerSetQuickPage, METH_VARARGS },
		{ "GetLocalQuickSlot", playerGetLocalQuickSlot, METH_VARARGS },
		{ "GetGlobalQuickSlot", playerGetGlobalQuickSlot, METH_VARARGS },
		{ "RemoveQuickSlotByValue", playerRemoveQuickSlotByValue, METH_VARARGS },
#ifdef ENABLE_QUICKSLOT_IMPROVE
		{ "IsQuickSlotExpanded", playerIsQuickSlotExpanded, METH_VARARGS },
		{ "SetQuickSlotExpanded", playerSetQuickSlotExpanded, METH_VARARGS },
		{ "RequestAddGlobalQuickSlot", playerRequestAddGlobalQuickSlot, METH_VARARGS },
		{ "RequestMoveGlobalQuickSlot", playerRequestMoveGlobalQuickSlot, METH_VARARGS },
		{ "RequestUseGlobalQuickSlot", playerRequestUseGlobalQuickSlot, METH_VARARGS },
#endif

		{ "isItem", playerisItem, METH_VARARGS },
		{ "IsEquipmentSlot", playerIsEquipmentSlot, METH_VARARGS },
		{ "IsDSEquipmentSlot", playerIsDSEquipmentSlot, METH_VARARGS },
		{ "IsCostumeSlot", playerIsCostumeSlot, METH_VARARGS },
		{ "IsValuableItem", playerIsValuableItem, METH_VARARGS },
		{ "IsOpenPrivateShop", playerIsOpenPrivateShop, METH_VARARGS },

#if defined(ENABLE_NEW_EQUIPMENT_SYSTEM)
		{ "IsBeltInventorySlot", playerIsBeltInventorySlot, METH_VARARGS },
		{ "IsEquippingBelt", playerIsEquippingBelt, METH_VARARGS },
		{ "IsAvailableBeltInventoryCell", playerIsAvailableBeltInventoryCell, METH_VARARGS },
#endif

#if defined(ENABLE_SPECIAL_INVENTORY_SYSTEM)
		{ "IsSkillBookInventorySlot", playerIsSkillBookInventorySlot, METH_VARARGS },
		{ "IsUpgradeItemsInventorySlot", playerIsUpgradeItemsInventorySlot, METH_VARARGS },
		{ "IsStoneInventorySlot", playerIsStoneInventorySlot, METH_VARARGS },
		{ "IsGiftBoxInventorySlot", playerIsGiftBoxInventorySlot, METH_VARARGS },
#endif

		// Refine
		{ "GetItemGrade", playerGetItemGrade, METH_VARARGS },
		{ "CanRefine", playerCanRefine, METH_VARARGS },
		{ "CanDetach", playerCanDetach, METH_VARARGS },
		{ "CanUnlock", playerCanUnlock, METH_VARARGS },
		{ "CanAttachMetin", playerCanAttachMetin, METH_VARARGS },
		{ "IsRefineGradeScroll", playerIsRefineGradeScroll, METH_VARARGS },

		{ "ClearTarget", playerClearTarget, METH_VARARGS },
		{ "SetTarget", playerSetTarget, METH_VARARGS },
		{ "OpenCharacterMenu", playerOpenCharacterMenu, METH_VARARGS },

		{ "Update", playerUpdate, METH_VARARGS },
		{ "Render", playerRender, METH_VARARGS },
		{ "Clear", playerClear, METH_VARARGS },

		// Party
		{ "IsPartyMember", playerIsPartyMember, METH_VARARGS },
		{ "IsPartyLeader", playerIsPartyLeader, METH_VARARGS },
		{ "IsPartyLeaderByPID", playerIsPartyLeaderByPID, METH_VARARGS },
		{ "GetPartyMemberHPPercentage",	playerGetPartyMemberHPPercentage, METH_VARARGS },
		{ "GetPartyMemberState", playerGetPartyMemberState, METH_VARARGS },
		{ "GetPartyMemberAffects", playerGetPartyMemberAffects, METH_VARARGS },
		{ "RemovePartyMember", playerRemovePartyMember, METH_VARARGS },
		{ "ExitParty", playerExitParty, METH_VARARGS },
		{ "PartyMemberVIDToPID", playerPartyMemberVIDToPID, METH_VARARGS },

		// PK Mode
		{ "GetPKMode", playerGetPKMode, METH_VARARGS },

		// Emotion
		{ "RegisterEmotionIcon", playerRegisterEmotionIcon, METH_VARARGS },
		{ "GetEmotionIconImage", playerGetEmotionIconImage, METH_VARARGS },
		{ "ClearEmotionIcon", playerClearEmotionIcon, METH_VARARGS },

		// For System
		{ "SetWeaponAttackBonusFlag", playerSetWeaponAttackBonusFlag, METH_VARARGS },
		{ "ToggleCoolTime", playerToggleCoolTime, METH_VARARGS },
		{ "ToggleLevelLimit", playerToggleLevelLimit, METH_VARARGS },
		{ "GetTargetVID", playerGetTargetVID, METH_VARARGS },

		{ "SetItemData", playerSetItemData, METH_VARARGS },
		{ "SetItemMetinSocket", playerSetItemMetinSocket, METH_VARARGS },
		{ "SetItemAttribute", playerSetItemAttribute, METH_VARARGS },
		{ "SetItemCount", playerSetItemCount, METH_VARARGS },

		{ "GetItemLink", playerGetItemLink, METH_VARARGS },
		{ "SlotTypeToInvenType", playerSlotTypeToInvenType, METH_VARARGS },
		{ "SendDragonSoulRefine", playerSendDragonSoulRefine, METH_VARARGS },
#if defined(ENABLE_REFINE_ELEMENT)
		{ "GetItemRefineElement", playerGetItemRefineElement, METH_VARARGS },
#endif
		{ "GetLevel", playerGetLevel, METH_VARARGS },
#if defined(ENABLE_CONQUEROR_LEVEL)
		{ "GetConquerorLevel", playerGetConquerorLevel, METH_VARARGS },
		{ "GetConquerorEXP", playerGetConquerorEXP, METH_VARARGS },
#endif

#if defined(ENABLE_LOADING_TIP)
		{ "GetLoadingTip", playerGetLoadingTip, METH_VARARGS },
#endif

		{ "CheckAffect", playerCheckAffect, METH_VARARGS },

		{ "SetParalysis", playerSetParalysis, METH_VARARGS },

#if defined(ENABLE_KEYCHANGE_SYSTEM)
		// Keyboard Controls
		{ "OpenKeyChangeWindow", playerOpenKeyChangeWindow , METH_VARARGS },
		{ "IsOpenKeySettingWindow", playerIsOpenKeySettingWindow, METH_VARARGS },
		{ "KeySettingClear", playerKeySettingClear, METH_VARARGS },
		{ "KeySetting", playerKeySetting, METH_VARARGS },
		{ "OnKeyDown", playerOnKeyDown, METH_VARARGS },
		{ "OnKeyUp", playerOnKeyUp, METH_VARARGS },
#endif

#if defined(ENABLE_AURA_COSTUME_SYSTEM)
		// Aura
		{ "GetAuraItemID", playerGetAuraItemID, METH_VARARGS },
		{ "GetAuraItemCount", playerGetAuraItemCount, METH_VARARGS },
		{ "GetAuraItemMetinSocket", playerGetAuraItemMetinSocket, METH_VARARGS },
		{ "GetAuraItemAttribute", playerGetAuraItemAttribute, METH_VARARGS },
	#if defined(ENABLE_APPLY_RANDOM)
		{ "GetAuraItemApplyRandom", playerGetAuraItemApplyRandom, METH_VARARGS },
	#endif
	#if defined(ENABLE_ITEM_VALUE10)
		{ "GetAuraItemMinMaxValue", playerGetAuraItemMinMaxValue, METH_VARARGS },
	#endif
	
		{ "IsAuraRefineWindowEmpty", playerIsAuraRefineWindowEmpty, METH_VARARGS },
		{ "GetAuraCurrentItemSlotCount", playerGetAuraCurrentItemSlotCount, METH_VARARGS },
		{ "IsAuraRefineWindowOpen", playerIsAuraRefineWindowOpen, METH_VARARGS },
		{ "GetAuraRefineWindowType", playerGetAuraRefineWindowType, METH_VARARGS },
		{ "FineMoveAuraItemSlot", playerFineMoveAuraItemSlot, METH_VARARGS },
		{ "SetAuraActivatedItemSlot", playerSetAuraActivatedItemSlot, METH_VARARGS },
		{ "FindActivatedAuraSlot", playerFindActivatedAuraSlot, METH_VARARGS },
		{ "FindUsingAuraSlot", playerFindUsingAuraSlot, METH_VARARGS },

		{ "GetAuraRefineInfo", playerGetAuraRefineInfo, METH_VARARGS },
		{ "GetAuraRefineInfoExpPer", playerGetAuraRefineInfoExpPer, METH_VARARGS },
		{ "GetAuraRefineInfoLevel", playerGetAuraRefineInfoLevel, METH_VARARGS },
#endif
		{ "NPOS", playerNPOS, METH_VARARGS },

#if defined(ENABLE_GROWTH_PET_SYSTEM)
		{ "GetPetItem", playerGetPetItem, METH_VARARGS },
		{ "GetActivePetItemId", playerGetActivePetItemId, METH_VARARGS },
		{ "GetActivePetItemVNum", playerGetActivePetItemVNum, METH_VARARGS },
		{ "GetPetExpPoints", playerGetPetExpPoints, METH_VARARGS },
		{ "GetPetItemVNumInBag", playerGetPetItemVNumInBag, METH_VARARGS },
		{ "GetPetSkill", playerGetPetSkill, METH_VARARGS },
		{ "GetPetLifeTime", playerGetPetLifeTime, METH_VARARGS },
		{ "GetPetSkillByIndex", playerGetPetSkillByIndex, METH_VARARGS },
		{ "CanUsePetCoolTimeCheck", playerCanUsePetCoolTimeCheck, METH_VARARGS },
		{ "SetOpenPetHatchingWindow", playerSetOpenPetHatchingWindow, METH_VARARGS },
		{ "IsOpenPetHatchingWindow", playerIsOpenPetHatchingWindow, METH_VARARGS },
		{ "SetOpenPetFeedWindow", playerSetOpenPetFeedWindow, METH_VARARGS },
		{ "IsOpenPetFeedWindow", playerIsOpenPetFeedWindow, METH_VARARGS },
		{ "CanUseGrowthPetQuickSlot", playerCanUseGrowthPetQuickSlot, METH_VARARGS },
		{ "SetOpenPetNameChangeWindow", playerSetOpenPetNameChangeWindow, METH_VARARGS },
		{ "CanAttachToPetAttrChangeSlot", playerCanAttachToPetAttrChangeSlot, METH_VARARGS },
		{ "GetInvenSlotAttachedToPetAttrChangeWindowSlot", playerGetInvenSlotAttachedToPetAttrChangeWindowSlot, METH_VARARGS },
		{ "GetPetAttrChangeWindowSlotByAttachedInvenSlot", playerGetPetAttrChangeWindowSlotByAttachedInvenSlot, METH_VARARGS },
		{ "SetItemPetAttrChangeWindowActivedItemSlot", playerSetItemPetAttrChangeWindowActivedItemSlot, METH_VARARGS },
#endif

		{ "IsOpenSafeBox", playerIsOpenSafeBox, METH_VARARGS },
		{ "SetOpenSafeBox", playerSetOpenSafeBox, METH_VARARGS },
		{ "IsOpenMall", playerIsOpenMall, METH_VARARGS },
		{ "SetOpenMall", playerSetOpenMall, METH_VARARGS },

#if defined(ENABLE_LUCKY_BOX)
		{ "SendLuckyBoxAction", playerSendLuckyBoxAction, METH_VARARGS },
#endif

		{ "GetItemSlotIndex", playerGetItemSlotIndex, METH_VARARGS },
		{ "GetMaxGold", playerGetMaxGold, METH_VARARGS },
		{ "GetMaxCheque", playerGetMaxCheque, METH_VARARGS },

#if defined(ENABLE_EXTEND_INVEN_SYSTEM)
		{ "GetExtendInvenStage", playerGetInventory, METH_VARARGS },
		{ "IsExtendInvenKey", playerIsExInvenKey, METH_VARARGS },
#endif

#if defined(ENABLE_GAME_OPTION_ESCAPE)
		{ "CanEscapeState", playerCanEscapeState, METH_VARARGS },
#endif

#if defined(ENABLE_CUBE_RENEWAL)
		{ "IsCubeRenewalOpen", playerIsCubeRenewalOpen, METH_VARARGS },
#endif

#if defined(ENABLE_SET_ITEM)
		{ "GetSetItemEffect", playerGetSetItemEffect, METH_VARARGS },
		{ "EmptySetItemEffect", playerEmptySetItemEffect, METH_VARARGS },
		{ "GetItemSetValue", playerGetItemSetValue, METH_VARARGS },
		{ "CanSetItemClearItem", playerCanSetItemClearItem, METH_VARARGS },
#endif

#if defined(ENABLE_FISHING_RENEWAL)
		{ "QuitFishing", playerQuitFishing, METH_VARARGS },
#endif

#if defined(ENABLE_MOVE_COSTUME_ATTR)
		{ "SetItemCombinationWindowActivedItemSlot", playerSetItemCombinationWindowActivedItemSlot, METH_VARARGS },
		{ "GetInvenSlotAttachedToConbWindowSlot", playerGetInvenSlotAttachedToConbWindowSlot, METH_VARARGS },
		{ "GetConbWindowSlotByAttachedInvenSlot", playerGetConbWindowSlotByAttachedInvenSlot, METH_VARARGS },
		{ "CanAttachToCombMediumSlot", playerCanAttachToCombMediumSlot, METH_VARARGS },
		{ "CanAttachToCombItemSlot", playerCanAttachToCombItemSlot, METH_VARARGS },
#endif
#if defined(ENABLE_TREASURE_HUNT)
		{ "SetTreasureHuntEnable", playerSetTreasureHuntEnable, METH_VARARGS },
		{ "GetTreasureHuntEnable", playerGetTreasureHuntEnable, METH_VARARGS },
#endif

		{ NULL, NULL, NULL },
	};

	PyObject* poModule = Py_InitModule("player", s_methods);
	PyModule_AddIntConstant(poModule, "LEVEL", POINT_LEVEL);
	PyModule_AddIntConstant(poModule, "VOICE", POINT_VOICE);
	PyModule_AddIntConstant(poModule, "EXP", POINT_EXP);
	PyModule_AddIntConstant(poModule, "NEXT_EXP", POINT_NEXT_EXP);
	PyModule_AddIntConstant(poModule, "HP", POINT_HP);
	PyModule_AddIntConstant(poModule, "MAX_HP", POINT_MAX_HP);
	PyModule_AddIntConstant(poModule, "SP", POINT_SP);
	PyModule_AddIntConstant(poModule, "MAX_SP", POINT_MAX_SP);
	PyModule_AddIntConstant(poModule, "STAMINA", POINT_STAMINA);
	PyModule_AddIntConstant(poModule, "MAX_STAMINA", POINT_MAX_STAMINA);
	PyModule_AddIntConstant(poModule, "ELK", POINT_GOLD);
	PyModule_AddIntConstant(poModule, "ST", POINT_ST);
	PyModule_AddIntConstant(poModule, "HT", POINT_HT);
	PyModule_AddIntConstant(poModule, "DX", POINT_DX);
	PyModule_AddIntConstant(poModule, "IQ", POINT_IQ);
	PyModule_AddIntConstant(poModule, "ATT_POWER", POINT_ATT_POWER);
	PyModule_AddIntConstant(poModule, "ATT_MIN", POINT_MIN_ATK);
	PyModule_AddIntConstant(poModule, "ATT_MAX", POINT_MAX_ATK);
	PyModule_AddIntConstant(poModule, "MIN_MAGIC_WEP", POINT_MIN_MAGIC_WEP);
	PyModule_AddIntConstant(poModule, "MAX_MAGIC_WEP", POINT_MAX_MAGIC_WEP);
	PyModule_AddIntConstant(poModule, "ATT_SPEED", POINT_ATT_SPEED);
	PyModule_AddIntConstant(poModule, "ATT_BONUS", POINT_ATT_GRADE_BONUS);
	PyModule_AddIntConstant(poModule, "EVADE_RATE", POINT_EVADE_RATE);
	PyModule_AddIntConstant(poModule, "MOVING_SPEED", POINT_MOV_SPEED);
	PyModule_AddIntConstant(poModule, "DEF_GRADE", POINT_DEF_GRADE);
	PyModule_AddIntConstant(poModule, "DEF_BONUS", POINT_DEF_GRADE_BONUS);
	PyModule_AddIntConstant(poModule, "CASTING_SPEED", POINT_CASTING_SPEED);
	PyModule_AddIntConstant(poModule, "MAG_ATT", POINT_MAGIC_ATT_GRADE);
	PyModule_AddIntConstant(poModule, "MAG_DEF", POINT_MAGIC_DEF_GRADE);
	PyModule_AddIntConstant(poModule, "EMPIRE_POINT", POINT_EMPIRE_POINT);
	PyModule_AddIntConstant(poModule, "STAT", POINT_STAT);
	PyModule_AddIntConstant(poModule, "SKILL_PASSIVE", POINT_SUB_SKILL);
	PyModule_AddIntConstant(poModule, "SKILL_SUPPORT", POINT_SUB_SKILL);
	PyModule_AddIntConstant(poModule, "SKILL_ACTIVE", POINT_SKILL);
	PyModule_AddIntConstant(poModule, "SKILL_HORSE", POINT_HORSE_SKILL);
	PyModule_AddIntConstant(poModule, "PLAYTIME", POINT_PLAYTIME);
	PyModule_AddIntConstant(poModule, "BOW_DISTANCE", POINT_BOW_DISTANCE);
	PyModule_AddIntConstant(poModule, "HP_RECOVERY", POINT_HP_RECOVERY);
	PyModule_AddIntConstant(poModule, "SP_RECOVERY", POINT_SP_RECOVERY);
	PyModule_AddIntConstant(poModule, "ATTACKER_BONUS", POINT_PARTY_ATT_GRADE);
	PyModule_AddIntConstant(poModule, "MAX_NUM", POINT_MAX_NUM);
	////
	PyModule_AddIntConstant(poModule, "POINT_CRITICAL_PCT", POINT_CRITICAL_PCT);
	PyModule_AddIntConstant(poModule, "POINT_PENETRATE_PCT", POINT_PENETRATE_PCT);
	PyModule_AddIntConstant(poModule, "POINT_MALL_ATTBONUS", POINT_MALL_ATTBONUS);
	PyModule_AddIntConstant(poModule, "POINT_MALL_DEFBONUS", POINT_MALL_DEFBONUS);
	PyModule_AddIntConstant(poModule, "POINT_MALL_EXPBONUS", POINT_MALL_EXPBONUS);
	PyModule_AddIntConstant(poModule, "POINT_MALL_ITEMBONUS", POINT_MALL_ITEMBONUS);
	PyModule_AddIntConstant(poModule, "POINT_MALL_GOLDBONUS", POINT_MALL_GOLDBONUS);
	PyModule_AddIntConstant(poModule, "POINT_MAX_HP_PCT", POINT_MAX_HP_PCT);
	PyModule_AddIntConstant(poModule, "POINT_MAX_SP_PCT", POINT_MAX_SP_PCT);

	PyModule_AddIntConstant(poModule, "POINT_SKILL_DAMAGE_BONUS", POINT_SKILL_DAMAGE_BONUS);
	PyModule_AddIntConstant(poModule, "POINT_NORMAL_HIT_DAMAGE_BONUS", POINT_NORMAL_HIT_DAMAGE_BONUS);
	PyModule_AddIntConstant(poModule, "POINT_SKILL_DEFEND_BONUS", POINT_SKILL_DEFEND_BONUS);
	PyModule_AddIntConstant(poModule, "POINT_NORMAL_HIT_DEFEND_BONUS", POINT_NORMAL_HIT_DEFEND_BONUS);
	PyModule_AddIntConstant(poModule, "POINT_PC_BANG_EXP_BONUS", POINT_PC_BANG_EXP_BONUS);
	PyModule_AddIntConstant(poModule, "POINT_PC_BANG_DROP_BONUS", POINT_PC_BANG_DROP_BONUS);
	PyModule_AddIntConstant(poModule, "POINT_MELEE_MAGIC_ATT_BONUS_PER", POINT_MELEE_MAGIC_ATT_BONUS_PER);

#if defined(ENABLE_CONQUEROR_LEVEL)
	PyModule_AddIntConstant(poModule, "POINT_SUNGMA_STR", POINT_SUNGMA_STR);
	PyModule_AddIntConstant(poModule, "POINT_SUNGMA_HP", POINT_SUNGMA_HP);
	PyModule_AddIntConstant(poModule, "POINT_SUNGMA_MOVE", POINT_SUNGMA_MOVE);
	PyModule_AddIntConstant(poModule, "POINT_SUNGMA_IMMUNE", POINT_SUNGMA_IMMUNE);

	PyModule_AddIntConstant(poModule, "POINT_CONQUEROR_LEVEL", POINT_CONQUEROR_LEVEL);
	PyModule_AddIntConstant(poModule, "POINT_CONQUEROR_LEVEL_STEP", POINT_CONQUEROR_LEVEL_STEP);
	PyModule_AddIntConstant(poModule, "POINT_CONQUEROR_EXP", POINT_CONQUEROR_EXP);
	PyModule_AddIntConstant(poModule, "POINT_CONQUEROR_NEXT_EXP", POINT_CONQUEROR_NEXT_EXP);
	PyModule_AddIntConstant(poModule, "POINT_CONQUEROR_POINT", POINT_CONQUEROR_POINT);
#endif

	PyModule_AddIntConstant(poModule, "ENERGY", POINT_ENERGY);
	PyModule_AddIntConstant(poModule, "ENERGY_END_TIME", POINT_ENERGY_END_TIME);

#if defined(ENABLE_CHEQUE_SYSTEM)
	PyModule_AddIntConstant(poModule, "ITEM_CHEQUE", -1);
	PyModule_AddIntConstant(poModule, "CHEQUE", POINT_CHEQUE);
#endif
#if defined(ENABLE_GEM_SYSTEM)
	PyModule_AddIntConstant(poModule, "GEM", POINT_GEM);
#endif

	PyModule_AddIntConstant(poModule, "SKILL_GRADE_NORMAL", CPythonPlayer::SKILL_NORMAL);
	PyModule_AddIntConstant(poModule, "SKILL_GRADE_MASTER", CPythonPlayer::SKILL_MASTER);
	PyModule_AddIntConstant(poModule, "SKILL_GRADE_GRAND_MASTER", CPythonPlayer::SKILL_GRAND_MASTER);
	PyModule_AddIntConstant(poModule, "SKILL_GRADE_PERFECT_MASTER", CPythonPlayer::SKILL_PERFECT_MASTER);

	PyModule_AddIntConstant(poModule, "CATEGORY_ACTIVE", CPythonPlayer::CATEGORY_ACTIVE);
	PyModule_AddIntConstant(poModule, "CATEGORY_PASSIVE", CPythonPlayer::CATEGORY_PASSIVE);
	
	PyModule_AddIntConstant(poModule, "SHOW_UI_WINDOW_LIMIT_RANGE", c_iShow_UI_Window_Limit_Range);

	PyModule_AddIntConstant(poModule, "INVENTORY_PAGE_SIZE", c_Inventory_Page_Size);
	PyModule_AddIntConstant(poModule, "INVENTORY_PAGE_COUNT", c_Inventory_Page_Count);
	PyModule_AddIntConstant(poModule, "INVENTORY_SLOT_COUNT", c_Inventory_Count);
	PyModule_AddIntConstant(poModule, "ITEM_SLOT_COUNT", c_ItemSlot_Count);
	PyModule_AddIntConstant(poModule, "EQUIPMENT_SLOT_START", c_Equipment_Start);
	PyModule_AddIntConstant(poModule, "EQUIPMENT_PAGE_COUNT", c_Equipment_Count);

#if defined(ENABLE_SKILLBOOK_COMB_SYSTEM)
	PyModule_AddIntConstant(poModule, "SKILLBOOK_COMB_SLOT_MAX", c_SkillBook_Comb_Size);
#endif

#if defined(ENABLE_NEW_EQUIPMENT_SYSTEM)
	PyModule_AddIntConstant(poModule, "NEW_EQUIPMENT_SLOT_START", c_New_Equipment_Start);
	PyModule_AddIntConstant(poModule, "NEW_EQUIPMENT_SLOT_COUNT", c_New_Equipment_Count);
#endif

#if defined(ENABLE_SPECIAL_INVENTORY_SYSTEM)
	PyModule_AddIntConstant(poModule, "SPECIAL_ITEM_SLOT_COUNT", c_Special_ItemSlot_Count);
	PyModule_AddIntConstant(poModule, "SPECIAL_INVENTORY_PAGE_SIZE", c_Special_Inventory_Page_Size);
	PyModule_AddIntConstant(poModule, "SPECIAL_INVENTORY_PAGE_COUNT", c_Special_Inventory_Page_Count);

	PyModule_AddIntConstant(poModule, "SKILL_BOOK_INVENTORY_SLOT_COUNT", c_Skill_Book_Inventory_Slot_Count);
	PyModule_AddIntConstant(poModule, "UPGRADE_ITEMS_INVENTORY_SLOT_COUNT", c_Upgrade_Items_Inventory_Slot_Count);
	PyModule_AddIntConstant(poModule, "STONE_INVENTORY_SLOT_COUNT", c_Stone_Inventory_Slot_Count);
	PyModule_AddIntConstant(poModule, "GIFT_BOX_INVENTORY_SLOT_COUNT", c_GiftBox_Inventory_Slot_Count);
#endif

	PyModule_AddIntConstant(poModule, "MBF_SKILL", CPythonPlayer::MBF_SKILL);
	PyModule_AddIntConstant(poModule, "MBF_ATTACK", CPythonPlayer::MBF_ATTACK);
	PyModule_AddIntConstant(poModule, "MBF_CAMERA", CPythonPlayer::MBF_CAMERA);
	PyModule_AddIntConstant(poModule, "MBF_SMART", CPythonPlayer::MBF_SMART);
	PyModule_AddIntConstant(poModule, "MBF_MOVE", CPythonPlayer::MBF_MOVE);
	PyModule_AddIntConstant(poModule, "MBF_AUTO", CPythonPlayer::MBF_AUTO);
	PyModule_AddIntConstant(poModule, "MBS_PRESS", CPythonPlayer::MBS_PRESS);
	PyModule_AddIntConstant(poModule, "MBS_CLICK", CPythonPlayer::MBS_CLICK);
	PyModule_AddIntConstant(poModule, "MBT_RIGHT", CPythonPlayer::MBT_RIGHT);
	PyModule_AddIntConstant(poModule, "MBT_LEFT", CPythonPlayer::MBT_LEFT);

	// Public code with server
	PyModule_AddIntConstant(poModule, "SLOT_TYPE_NONE", SLOT_TYPE_NONE);
	PyModule_AddIntConstant(poModule, "SLOT_TYPE_INVENTORY", SLOT_TYPE_INVENTORY);
	PyModule_AddIntConstant(poModule, "SLOT_TYPE_SKILL", SLOT_TYPE_SKILL);
	// Special indecies for client
	PyModule_AddIntConstant(poModule, "SLOT_TYPE_SHOP", SLOT_TYPE_SHOP);
	PyModule_AddIntConstant(poModule, "SLOT_TYPE_EXCHANGE_OWNER", SLOT_TYPE_EXCHANGE_OWNER);
	PyModule_AddIntConstant(poModule, "SLOT_TYPE_EXCHANGE_TARGET", SLOT_TYPE_EXCHANGE_TARGET);
	PyModule_AddIntConstant(poModule, "SLOT_TYPE_QUICK_SLOT", SLOT_TYPE_QUICK_SLOT);
	PyModule_AddIntConstant(poModule, "SLOT_TYPE_SAFEBOX", SLOT_TYPE_SAFEBOX);
	PyModule_AddIntConstant(poModule, "SLOT_TYPE_PRIVATE_SHOP", SLOT_TYPE_PRIVATE_SHOP);
	PyModule_AddIntConstant(poModule, "SLOT_TYPE_MALL", SLOT_TYPE_MALL);
	PyModule_AddIntConstant(poModule, "SLOT_TYPE_EMOTION", SLOT_TYPE_EMOTION);
	PyModule_AddIntConstant(poModule, "SLOT_TYPE_DRAGON_SOUL_INVENTORY", SLOT_TYPE_DRAGON_SOUL_INVENTORY);
	PyModule_AddIntConstant(poModule, "SLOT_TYPE_BELT_INVENTORY", SLOT_TYPE_BELT_INVENTORY);
#if defined(ENABLE_CHANGE_LOOK_SYSTEM)
	PyModule_AddIntConstant(poModule, "SLOT_TYPE_CHANGE_LOOK", SLOT_TYPE_CHANGE_LOOK);

	PyModule_AddIntConstant(poModule, "CHANGE_LOOK_TYPE_ITEM", static_cast<BYTE>(EChangeLookType::CHANGE_LOOK_TYPE_ITEM));
	PyModule_AddIntConstant(poModule, "CHANGE_LOOK_TYPE_MOUNT", static_cast<BYTE>(EChangeLookType::CHANGE_LOOK_TYPE_MOUNT));
#endif
#if defined(ENABLE_AURA_COSTUME_SYSTEM)
	PyModule_AddIntConstant(poModule, "SLOT_TYPE_AURA", SLOT_TYPE_AURA);
#endif
#if defined(ENABLE_GROWTH_PET_SYSTEM)
	PyModule_AddIntConstant(poModule, "SLOT_TYPE_PET_FEED_WINDOW", SLOT_TYPE_PET_FEED_WINDOW);
#endif
#if defined(ENABLE_SPECIAL_INVENTORY_SYSTEM)
	PyModule_AddIntConstant(poModule, "SLOT_TYPE_SKILL_BOOK_INVENTORY", SLOT_TYPE_SKILL_BOOK_INVENTORY);
	PyModule_AddIntConstant(poModule, "SLOT_TYPE_UPGRADE_ITEMS_INVENTORY", SLOT_TYPE_UPGRADE_ITEMS_INVENTORY);
	PyModule_AddIntConstant(poModule, "SLOT_TYPE_STONE_INVENTORY", SLOT_TYPE_STONE_INVENTORY);
	PyModule_AddIntConstant(poModule, "SLOT_TYPE_GIFT_BOX_INVENTORY", SLOT_TYPE_GIFT_BOX_INVENTORY);
#endif

	PyModule_AddIntConstant(poModule, "RESERVED_WINDOW", RESERVED_WINDOW);
	PyModule_AddIntConstant(poModule, "INVENTORY", INVENTORY);
	PyModule_AddIntConstant(poModule, "EQUIPMENT", EQUIPMENT);
	PyModule_AddIntConstant(poModule, "SAFEBOX", SAFEBOX);
	PyModule_AddIntConstant(poModule, "MALL", MALL);
	PyModule_AddIntConstant(poModule, "DRAGON_SOUL_INVENTORY", DRAGON_SOUL_INVENTORY);
	PyModule_AddIntConstant(poModule, "BELT_INVENTORY", BELT_INVENTORY);
#if defined(ENABLE_AURA_COSTUME_SYSTEM)
	PyModule_AddIntConstant(poModule, "AURA_REFINE", AURA_REFINE);
#endif
#if defined(ENABLE_GROWTH_PET_SYSTEM)
	PyModule_AddIntConstant(poModule, "PET_FEED", PET_FEED);
#endif
	PyModule_AddIntConstant(poModule, "GROUND", GROUND);
#ifdef ENABLE_SWITCHBOT
	PyModule_AddIntConstant(poModule, "SWITCHBOT", SWITCHBOT);
	PyModule_AddIntConstant(poModule, "SLOT_TYPE_SWITCHBOT", SLOT_TYPE_SWITCHBOT);
#endif

	PyModule_AddIntConstant(poModule, "ITEM_MONEY", -1);

	PyModule_AddIntConstant(poModule, "SKILL_SLOT_COUNT", SKILL_MAX_NUM);

	PyModule_AddIntConstant(poModule, "EFFECT_PICK", CPythonPlayer::EFFECT_PICK);

	PyModule_AddIntConstant(poModule, "METIN_SOCKET_TYPE_NONE", CPythonPlayer::METIN_SOCKET_TYPE_NONE);
	PyModule_AddIntConstant(poModule, "METIN_SOCKET_TYPE_SILVER", CPythonPlayer::METIN_SOCKET_TYPE_SILVER);
	PyModule_AddIntConstant(poModule, "METIN_SOCKET_TYPE_GOLD", CPythonPlayer::METIN_SOCKET_TYPE_GOLD);
	PyModule_AddIntConstant(poModule, "METIN_SOCKET_MAX_NUM", ITEM_SOCKET_SLOT_MAX_NUM);
	PyModule_AddIntConstant(poModule, "ITEM_METIN_SOCKET_MAX", METIN_SOCKET_MAX_NUM);

	PyModule_AddIntConstant(poModule, "ATTRIBUTE_SLOT_NORM_NUM", ITEM_ATTRIBUTE_SLOT_NORM_NUM);
	PyModule_AddIntConstant(poModule, "ATTRIBUTE_SLOT_RARE_NUM", ITEM_ATTRIBUTE_SLOT_RARE_NUM);
	PyModule_AddIntConstant(poModule, "ATTRIBUTE_SLOT_NORM_START", ITEM_ATTRIBUTE_SLOT_NORM_START);
	PyModule_AddIntConstant(poModule, "ATTRIBUTE_SLOT_NORM_END", ITEM_ATTRIBUTE_SLOT_NORM_END);
	PyModule_AddIntConstant(poModule, "ATTRIBUTE_SLOT_RARE_START", ITEM_ATTRIBUTE_SLOT_RARE_START);
	PyModule_AddIntConstant(poModule, "ATTRIBUTE_SLOT_RARE_END", ITEM_ATTRIBUTE_SLOT_RARE_END);
	PyModule_AddIntConstant(poModule, "ATTRIBUTE_SLOT_MAX_NUM", ITEM_ATTRIBUTE_SLOT_MAX_NUM);
#if defined(ENABLE_APPLY_RANDOM)
	PyModule_AddIntConstant(poModule, "APPLY_RANDOM_SLOT_MAX_NUM", ITEM_APPLY_RANDOM_SLOT_MAX_NUM);
#endif
#if defined(ENABLE_ITEM_VALUE10)
	PyModule_AddIntConstant(poModule, "MIN_MAX_VALUE_MAX_NUM", ITEM_MIN_MAX_VALUE_MAX_NUM);
#endif

	PyModule_AddIntConstant(poModule, "REFINE_CANT", REFINE_CANT);
	PyModule_AddIntConstant(poModule, "REFINE_OK", REFINE_OK);
	PyModule_AddIntConstant(poModule, "REFINE_ALREADY_MAX_SOCKET_COUNT", REFINE_ALREADY_MAX_SOCKET_COUNT);
	PyModule_AddIntConstant(poModule, "REFINE_NEED_MORE_GOOD_SCROLL", REFINE_NEED_MORE_GOOD_SCROLL);
	PyModule_AddIntConstant(poModule, "REFINE_CANT_MAKE_SOCKET_ITEM", REFINE_CANT_MAKE_SOCKET_ITEM);
	PyModule_AddIntConstant(poModule, "REFINE_NOT_NEXT_GRADE_ITEM", REFINE_NOT_NEXT_GRADE_ITEM);
	PyModule_AddIntConstant(poModule, "REFINE_CANT_REFINE_METIN_TO_EQUIPMENT", REFINE_CANT_REFINE_METIN_TO_EQUIPMENT);
	PyModule_AddIntConstant(poModule, "REFINE_CANT_REFINE_ROD", REFINE_CANT_REFINE_ROD);
	PyModule_AddIntConstant(poModule, "ATTACH_METIN_CANT", ATTACH_METIN_CANT);
	PyModule_AddIntConstant(poModule, "ATTACH_METIN_OK", ATTACH_METIN_OK);
	PyModule_AddIntConstant(poModule, "ATTACH_METIN_NOT_MATCHABLE_ITEM", ATTACH_METIN_NOT_MATCHABLE_ITEM);
	PyModule_AddIntConstant(poModule, "ATTACH_METIN_NO_MATCHABLE_SOCKET", ATTACH_METIN_NO_MATCHABLE_SOCKET);
	PyModule_AddIntConstant(poModule, "ATTACH_METIN_NOT_EXIST_GOLD_SOCKET", ATTACH_METIN_NOT_EXIST_GOLD_SOCKET);
	PyModule_AddIntConstant(poModule, "ATTACH_METIN_CANT_ATTACH_TO_EQUIPMENT", ATTACH_METIN_CANT_ATTACH_TO_EQUIPMENT);
	PyModule_AddIntConstant(poModule, "DETACH_METIN_CANT", DETACH_METIN_CANT);
	PyModule_AddIntConstant(poModule, "DETACH_METIN_OK", DETACH_METIN_OK);

#if defined(ENABLE_REFINE_MSG_ADD)
	PyModule_AddIntConstant(poModule, "REFINE_FAIL_GRADE_DOWN", REFINE_FAIL_GRADE_DOWN);
	PyModule_AddIntConstant(poModule, "REFINE_FAIL_DEL_ITEM", REFINE_FAIL_DEL_ITEM);
	PyModule_AddIntConstant(poModule, "REFINE_FAIL_KEEP_GRADE", REFINE_FAIL_KEEP_GRADE);
	PyModule_AddIntConstant(poModule, "REFINE_FAIL_MAX", REFINE_FAIL_MAX);
#endif

	// Party
	PyModule_AddIntConstant(poModule, "PARTY_STATE_NORMAL", CPythonPlayer::PARTY_ROLE_NORMAL);
	PyModule_AddIntConstant(poModule, "PARTY_STATE_LEADER", CPythonPlayer::PARTY_ROLE_LEADER);
	PyModule_AddIntConstant(poModule, "PARTY_STATE_ATTACKER", CPythonPlayer::PARTY_ROLE_ATTACKER);
	PyModule_AddIntConstant(poModule, "PARTY_STATE_TANKER", CPythonPlayer::PARTY_ROLE_TANKER);
	PyModule_AddIntConstant(poModule, "PARTY_STATE_BUFFER", CPythonPlayer::PARTY_ROLE_BUFFER);
	PyModule_AddIntConstant(poModule, "PARTY_STATE_SKILL_MASTER", CPythonPlayer::PARTY_ROLE_SKILL_MASTER);
	PyModule_AddIntConstant(poModule, "PARTY_STATE_BERSERKER", CPythonPlayer::PARTY_ROLE_BERSERKER);
	PyModule_AddIntConstant(poModule, "PARTY_STATE_DEFENDER", CPythonPlayer::PARTY_ROLE_DEFENDER);
	PyModule_AddIntConstant(poModule, "PARTY_STATE_MAX_NUM", CPythonPlayer::PARTY_ROLE_MAX_NUM);

	// Skill Index
	PyModule_AddIntConstant(poModule, "SKILL_INDEX_TONGSOL", c_iSkillIndex_Tongsol);
	PyModule_AddIntConstant(poModule, "SKILL_INDEX_FISHING", c_iSkillIndex_Fishing);
	PyModule_AddIntConstant(poModule, "SKILL_INDEX_MINING", c_iSkillIndex_Mining);
	PyModule_AddIntConstant(poModule, "SKILL_INDEX_MAKING", c_iSkillIndex_Making);
	PyModule_AddIntConstant(poModule, "SKILL_INDEX_COMBO", c_iSkillIndex_Combo);
	PyModule_AddIntConstant(poModule, "SKILL_INDEX_LANGUAGE1", c_iSkillIndex_Language1);
	PyModule_AddIntConstant(poModule, "SKILL_INDEX_LANGUAGE2", c_iSkillIndex_Language2);
	PyModule_AddIntConstant(poModule, "SKILL_INDEX_LANGUAGE3", c_iSkillIndex_Language3);
	PyModule_AddIntConstant(poModule, "SKILL_INDEX_POLYMORPH", c_iSkillIndex_Polymorph);
	PyModule_AddIntConstant(poModule, "SKILL_INDEX_RIDING", c_iSkillIndex_Riding);
	PyModule_AddIntConstant(poModule, "SKILL_INDEX_SUMMON", c_iSkillIndex_Summon);
#if defined(ENABLE_PARTY_PROFICY)
	PyModule_AddIntConstant(poModule, "SKILL_INDEX_ROLE_PROFICIENCY", c_iSkillIndex_RoleProficiency);
#endif
#if defined(ENABLE_PARTY_INSIGHT)
	PyModule_AddIntConstant(poModule, "SKILL_INDEX_INSIGHT", c_iSkillIndex_Insight);
#endif
#if defined(ENABLE_CONQUEROR_LEVEL)
	PyModule_AddIntConstant(poModule, "SKILL_INDEX_HIT", c_iSkillIndex_Hit);
#endif

	// PK Mode
	PyModule_AddIntConstant(poModule, "PK_MODE_PEACE", PK_MODE_PEACE);
	PyModule_AddIntConstant(poModule, "PK_MODE_REVENGE", PK_MODE_REVENGE);
	PyModule_AddIntConstant(poModule, "PK_MODE_FREE", PK_MODE_FREE);
	PyModule_AddIntConstant(poModule, "PK_MODE_PROTECT", PK_MODE_PROTECT);
	PyModule_AddIntConstant(poModule, "PK_MODE_GUILD", PK_MODE_GUILD);
	PyModule_AddIntConstant(poModule, "PK_MODE_MAX_NUM", PK_MODE_MAX_NUM);

	// Block Mode
	PyModule_AddIntConstant(poModule, "BLOCK_EXCHANGE", BLOCK_EXCHANGE);
	PyModule_AddIntConstant(poModule, "BLOCK_PARTY", BLOCK_PARTY_INVITE);
	PyModule_AddIntConstant(poModule, "BLOCK_GUILD", BLOCK_GUILD_INVITE);
	PyModule_AddIntConstant(poModule, "BLOCK_WHISPER", BLOCK_WHISPER);
	PyModule_AddIntConstant(poModule, "BLOCK_FRIEND", BLOCK_MESSENGER_INVITE);
	PyModule_AddIntConstant(poModule, "BLOCK_PARTY_REQUEST", BLOCK_PARTY_REQUEST);

	// Party
	PyModule_AddIntConstant(poModule, "PARTY_EXP_NON_DISTRIBUTION", PARTY_EXP_DISTRIBUTION_NON_PARITY);
	PyModule_AddIntConstant(poModule, "PARTY_EXP_DISTRIBUTION_PARITY", PARTY_EXP_DISTRIBUTION_PARITY);

	// Emotion
	PyModule_AddIntConstant(poModule, "EMOTION_CLAP", EMOTION_CLAP);
	PyModule_AddIntConstant(poModule, "EMOTION_CHEERS_1", EMOTION_CHEERS_1);
	PyModule_AddIntConstant(poModule, "EMOTION_CHEERS_2", EMOTION_CHEERS_2);
	PyModule_AddIntConstant(poModule, "EMOTION_DANCE_1", EMOTION_DANCE_1);
	PyModule_AddIntConstant(poModule, "EMOTION_DANCE_2", EMOTION_DANCE_2);
	PyModule_AddIntConstant(poModule, "EMOTION_DANCE_3", EMOTION_DANCE_3);
	PyModule_AddIntConstant(poModule, "EMOTION_DANCE_4", EMOTION_DANCE_4);
	PyModule_AddIntConstant(poModule, "EMOTION_DANCE_5", EMOTION_DANCE_5);
	PyModule_AddIntConstant(poModule, "EMOTION_DANCE_6", EMOTION_DANCE_6); // PSY
	PyModule_AddIntConstant(poModule, "EMOTION_CONGRATULATION", EMOTION_CONGRATULATION);
	PyModule_AddIntConstant(poModule, "EMOTION_FORGIVE", EMOTION_FORGIVE);
	PyModule_AddIntConstant(poModule, "EMOTION_ANGRY", EMOTION_ANGRY);
	PyModule_AddIntConstant(poModule, "EMOTION_ATTRACTIVE", EMOTION_ATTRACTIVE);
	PyModule_AddIntConstant(poModule, "EMOTION_SAD", EMOTION_SAD);
	PyModule_AddIntConstant(poModule, "EMOTION_SHY", EMOTION_SHY);
	PyModule_AddIntConstant(poModule, "EMOTION_CHEERUP", EMOTION_CHEERUP);
	PyModule_AddIntConstant(poModule, "EMOTION_BANTER", EMOTION_BANTER);
	PyModule_AddIntConstant(poModule, "EMOTION_JOY", EMOTION_JOY);

	PyModule_AddIntConstant(poModule, "EMOTION_KISS", EMOTION_KISS);
	PyModule_AddIntConstant(poModule, "EMOTION_FRENCH_KISS", EMOTION_FRENCH_KISS);
	PyModule_AddIntConstant(poModule, "EMOTION_SLAP", EMOTION_SLAP);

	PyModule_AddIntConstant(poModule, "AUTO_POTION_TYPE_HP", CPythonPlayer::AUTO_POTION_TYPE_HP);
	PyModule_AddIntConstant(poModule, "AUTO_POTION_TYPE_SP", CPythonPlayer::AUTO_POTION_TYPE_SP);

	PyModule_AddIntConstant(poModule, "DRAGON_SOUL_PAGE_SIZE", c_DragonSoul_Inventory_Box_Size);
	PyModule_AddIntConstant(poModule, "DRAGON_SOUL_PAGE_COUNT", DRAGON_SOUL_GRADE_MAX);
	PyModule_AddIntConstant(poModule, "DRAGON_SOUL_SLOT_COUNT", c_DragonSoul_Inventory_Count);
	PyModule_AddIntConstant(poModule, "DRAGON_SOUL_EQUIPMENT_SLOT_START", c_DragonSoul_Equip_Start);
	PyModule_AddIntConstant(poModule, "DRAGON_SOUL_EQUIPMENT_SLOT_END", c_DragonSoul_Equip_End);
	PyModule_AddIntConstant(poModule, "DRAGON_SOUL_EQUIPMENT_PAGE_COUNT", DS_DECK_MAX_NUM);
	PyModule_AddIntConstant(poModule, "DRAGON_SOUL_EQUIPMENT_FIRST_SIZE", c_DragonSoul_Equip_Slot_Max);

	PyModule_AddIntConstant(poModule, "DRAGON_SOUL_REFINE_CLOSE", DS_SUB_HEADER_CLOSE);
	PyModule_AddIntConstant(poModule, "DS_SUB_HEADER_DO_UPGRADE", DS_SUB_HEADER_DO_UPGRADE);
	PyModule_AddIntConstant(poModule, "DS_SUB_HEADER_DO_IMPROVEMENT", DS_SUB_HEADER_DO_IMPROVEMENT);
	PyModule_AddIntConstant(poModule, "DS_SUB_HEADER_DO_REFINE", DS_SUB_HEADER_DO_REFINE);
#if defined(ENABLE_DS_CHANGE_ATTR)
	PyModule_AddIntConstant(poModule, "DS_SUB_HEADER_DO_CHANGE_ATTR", DS_SUB_HEADER_DO_CHANGE_ATTR);
#endif
#if defined(ENABLE_RIDING_EXTENDED)
	PyModule_AddIntConstant(poModule, "HORSE_MAX_LEVEL", HORSE_MAX_LEVEL);
#endif
#if defined(WJ_ENABLE_TRADABLE_ICON)
	PyModule_AddIntConstant(poModule, "ON_TOP_WND_NONE", ON_TOP_WND_NONE);
	PyModule_AddIntConstant(poModule, "ON_TOP_WND_SHOP", ON_TOP_WND_SHOP);
	PyModule_AddIntConstant(poModule, "ON_TOP_WND_EXCHANGE", ON_TOP_WND_EXCHANGE);
	PyModule_AddIntConstant(poModule, "ON_TOP_WND_SAFEBOX", ON_TOP_WND_SAFEBOX);
	PyModule_AddIntConstant(poModule, "ON_TOP_WND_PRIVATE_SHOP", ON_TOP_WND_PRIVATE_SHOP);
	PyModule_AddIntConstant(poModule, "ON_TOP_WND_ITEM_COMB", ON_TOP_WND_ITEM_COMB);
	PyModule_AddIntConstant(poModule, "ON_TOP_WND_PET_FEED", ON_TOP_WND_PET_FEED); // ENABLE_GROWTH_PET_SYSTEM
	PyModule_AddIntConstant(poModule, "ON_TOP_WND_FISH_EVENT", ON_TOP_WND_FISH_EVENT);
	PyModule_AddIntConstant(poModule, "ON_TOP_WND_MAILBOX", ON_TOP_WND_MAILBOX);
	PyModule_AddIntConstant(poModule, "ON_TOP_WND_PET_ATTR_CHANGE", ON_TOP_WND_PET_ATTR_CHANGE); // ENABLE_GROWTH_PET_SYSTEM
	PyModule_AddIntConstant(poModule, "ON_TOP_WND_LUCKY_BOX", ON_TOP_WND_LUCKY_BOX);
	PyModule_AddIntConstant(poModule, "ON_TOP_WND_ATTR67", ON_TOP_WND_ATTR67);
	PyModule_AddIntConstant(poModule, "ON_TOP_WND_ACCE_COMBINE", ON_TOP_WND_ACCE_COMBINE);
	PyModule_AddIntConstant(poModule, "ON_TOP_WND_ACCE_ABSORB", ON_TOP_WND_ACCE_ABSORB);
	PyModule_AddIntConstant(poModule, "ON_TOP_WND_CHANGE_LOOK", ON_TOP_WND_CHANGE_LOOK);
	PyModule_AddIntConstant(poModule, "ON_TOP_WND_AURA", ON_TOP_WND_AURA);
	PyModule_AddIntConstant(poModule, "ON_TOP_WND_PET_PREMIUM_FEEDSTUFF", ON_TOP_WND_PET_PREMIUM_FEEDSTUFF); // ENABLE_GROWTH_PET_SYSTEM
#endif

#if defined(ENABLE_KEYCHANGE_SYSTEM)
	PyModule_AddIntConstant(poModule, "KEY_MOVE_UP_1", KEY_MOVE_UP_1);
	PyModule_AddIntConstant(poModule, "KEY_MOVE_DOWN_1", KEY_MOVE_DOWN_1);
	PyModule_AddIntConstant(poModule, "KEY_MOVE_LEFT_1", KEY_MOVE_LEFT_1);
	PyModule_AddIntConstant(poModule, "KEY_MOVE_RIGHT_1", KEY_MOVE_RIGHT_1);
	PyModule_AddIntConstant(poModule, "KEY_MOVE_UP_2", KEY_MOVE_UP_2);
	PyModule_AddIntConstant(poModule, "KEY_MOVE_DOWN_2", KEY_MOVE_DOWN_2);
	PyModule_AddIntConstant(poModule, "KEY_MOVE_LEFT_2", KEY_MOVE_LEFT_2);
	PyModule_AddIntConstant(poModule, "KEY_MOVE_RIGHT_2", KEY_MOVE_RIGHT_2);
	PyModule_AddIntConstant(poModule, "KEY_CAMERA_ROTATE_POSITIVE_1", KEY_CAMERA_ROTATE_POSITIVE_1);
	PyModule_AddIntConstant(poModule, "KEY_CAMERA_ROTATE_NEGATIVE_1", KEY_CAMERA_ROTATE_NEGATIVE_1);
	PyModule_AddIntConstant(poModule, "KEY_CAMERA_ZOOM_POSITIVE_1", KEY_CAMERA_ZOOM_POSITIVE_1);
	PyModule_AddIntConstant(poModule, "KEY_CAMERA_ZOOM_NEGATIVE_1", KEY_CAMERA_ZOOM_NEGATIVE_1);
	PyModule_AddIntConstant(poModule, "KEY_CAMERA_PITCH_POSITIVE_1", KEY_CAMERA_PITCH_POSITIVE_1);
	PyModule_AddIntConstant(poModule, "KEY_CAMERA_PITCH_NEGATIVE_1", KEY_CAMERA_PITCH_NEGATIVE_1);
	PyModule_AddIntConstant(poModule, "KEY_CAMERA_ROTATE_POSITIVE_2", KEY_CAMERA_ROTATE_POSITIVE_2);
	PyModule_AddIntConstant(poModule, "KEY_CAMERA_ROTATE_NEGATIVE_2", KEY_CAMERA_ROTATE_NEGATIVE_2);
	PyModule_AddIntConstant(poModule, "KEY_CAMERA_ZOOM_POSITIVE_2", KEY_CAMERA_ZOOM_POSITIVE_2);
	PyModule_AddIntConstant(poModule, "KEY_CAMERA_ZOOM_NEGATIVE_2", KEY_CAMERA_ZOOM_NEGATIVE_2);
	PyModule_AddIntConstant(poModule, "KEY_CAMERA_PITCH_POSITIVE_2", KEY_CAMERA_PITCH_POSITIVE_2);
	PyModule_AddIntConstant(poModule, "KEY_CAMERA_PITCH_NEGATIVE_2", KEY_CAMERA_PITCH_NEGATIVE_2);
	PyModule_AddIntConstant(poModule, "KEY_ROOTING_1", KEY_ROOTING_1);
	PyModule_AddIntConstant(poModule, "KEY_ROOTING_2", KEY_ROOTING_2);
	PyModule_AddIntConstant(poModule, "KEY_ATTACK", KEY_ATTACK);
	PyModule_AddIntConstant(poModule, "KEY_RIDEMYHORS", KEY_RIDEMYHORS);
	PyModule_AddIntConstant(poModule, "KEY_FEEDMYHORS", KEY_FEEDMYHORS);
	PyModule_AddIntConstant(poModule, "KEY_BYEMYHORS", KEY_BYEMYHORS);
	PyModule_AddIntConstant(poModule, "KEY_RIDEHORS", KEY_RIDEHORS);
	PyModule_AddIntConstant(poModule, "KEY_EMOTION1", KEY_EMOTION1);
	PyModule_AddIntConstant(poModule, "KEY_EMOTION2", KEY_EMOTION2);
	PyModule_AddIntConstant(poModule, "KEY_EMOTION3", KEY_EMOTION3);
	PyModule_AddIntConstant(poModule, "KEY_EMOTION4", KEY_EMOTION4);
	PyModule_AddIntConstant(poModule, "KEY_EMOTION5", KEY_EMOTION5);
	PyModule_AddIntConstant(poModule, "KEY_EMOTION6", KEY_EMOTION6);
	PyModule_AddIntConstant(poModule, "KEY_EMOTION7", KEY_EMOTION7);
	PyModule_AddIntConstant(poModule, "KEY_EMOTION8", KEY_EMOTION8);
	PyModule_AddIntConstant(poModule, "KEY_EMOTION9", KEY_EMOTION9);
	PyModule_AddIntConstant(poModule, "KEY_SLOT_1", KEY_SLOT_1);
	PyModule_AddIntConstant(poModule, "KEY_SLOT_2", KEY_SLOT_2);
	PyModule_AddIntConstant(poModule, "KEY_SLOT_3", KEY_SLOT_3);
	PyModule_AddIntConstant(poModule, "KEY_SLOT_4", KEY_SLOT_4);
	PyModule_AddIntConstant(poModule, "KEY_SLOT_5", KEY_SLOT_5);
	PyModule_AddIntConstant(poModule, "KEY_SLOT_6", KEY_SLOT_6);
	PyModule_AddIntConstant(poModule, "KEY_SLOT_7", KEY_SLOT_7);
	PyModule_AddIntConstant(poModule, "KEY_SLOT_8", KEY_SLOT_8);
	PyModule_AddIntConstant(poModule, "KEY_SLOT_CHANGE_1", KEY_SLOT_CHANGE_1);
	PyModule_AddIntConstant(poModule, "KEY_SLOT_CHANGE_2", KEY_SLOT_CHANGE_2);
	PyModule_AddIntConstant(poModule, "KEY_SLOT_CHANGE_3", KEY_SLOT_CHANGE_3);
	PyModule_AddIntConstant(poModule, "KEY_SLOT_CHANGE_4", KEY_SLOT_CHANGE_4);
	PyModule_AddIntConstant(poModule, "KEY_OPEN_STATE", KEY_OPEN_STATE);
	PyModule_AddIntConstant(poModule, "KEY_OPEN_SKILL", KEY_OPEN_SKILL);
	PyModule_AddIntConstant(poModule, "KEY_OPEN_QUEST", KEY_OPEN_QUEST);
	PyModule_AddIntConstant(poModule, "KEY_OPEN_INVENTORY", KEY_OPEN_INVENTORY);
	PyModule_AddIntConstant(poModule, "KEY_OPEN_DDS", KEY_OPEN_DDS);
	PyModule_AddIntConstant(poModule, "KEY_OPEN_MINIMAP", KEY_OPEN_MINIMAP);
	PyModule_AddIntConstant(poModule, "KEY_OPEN_LOGCHAT", KEY_OPEN_LOGCHAT);
	PyModule_AddIntConstant(poModule, "KEY_OPEN_PET", KEY_OPEN_PET);
	PyModule_AddIntConstant(poModule, "KEY_OPEN_GUILD", KEY_OPEN_GUILD);
	PyModule_AddIntConstant(poModule, "KEY_OPEN_MESSENGER", KEY_OPEN_MESSENGER);
	PyModule_AddIntConstant(poModule, "KEY_OPEN_HELP", KEY_OPEN_HELP);
	PyModule_AddIntConstant(poModule, "KEY_OPEN_ACTION", KEY_OPEN_ACTION);
	PyModule_AddIntConstant(poModule, "KEY_SCROLL_ONOFF", KEY_SCROLL_ONOFF);
	PyModule_AddIntConstant(poModule, "KEY_PLUS_MINIMAP", KEY_PLUS_MINIMAP);
	PyModule_AddIntConstant(poModule, "KEY_MIN_MINIMAP", KEY_MIN_MINIMAP);
	PyModule_AddIntConstant(poModule, "KEY_SCREENSHOT", KEY_SCREENSHOT);
	PyModule_AddIntConstant(poModule, "KEY_SHOW_NAME", KEY_SHOW_NAME);
	PyModule_AddIntConstant(poModule, "KEY_OPEN_AUTO", KEY_OPEN_AUTO);
	PyModule_AddIntConstant(poModule, "KEY_AUTO_RUN", KEY_AUTO_RUN);
	PyModule_AddIntConstant(poModule, "KEY_NEXT_TARGET", KEY_NEXT_TARGET);
	PyModule_AddIntConstant(poModule, "KEY_MONSTER_CARD", KEY_MONSTER_CARD);
	PyModule_AddIntConstant(poModule, "KEY_PARTY_MATCH", KEY_PARTY_MATCH);
	PyModule_AddIntConstant(poModule, "KEY_SELECT_DSS_1", KEY_SELECT_DSS_1);
	PyModule_AddIntConstant(poModule, "KEY_SELECT_DSS_2", KEY_SELECT_DSS_2);
	PyModule_AddIntConstant(poModule, "KEY_PASSIVE_ATTR1", KEY_PASSIVE_ATTR1);
	PyModule_AddIntConstant(poModule, "KEY_PASSIVE_ATTR2", KEY_PASSIVE_ATTR2);
#if defined(ENABLE_SPECIAL_INVENTORY_SYSTEM)
	PyModule_AddIntConstant(poModule, "KEY_SPECIAL_INVENTORY", KEY_SPECIAL_INVENTORY);
#endif

	PyModule_AddIntConstant(poModule, "KEY_ADDKEYBUFFERCONTROL", KEY_ADDKEYBUFFERCONTROL);
	PyModule_AddIntConstant(poModule, "KEY_ADDKEYBUFFERALT", KEY_ADDKEYBUFFERALT);
	PyModule_AddIntConstant(poModule, "KEY_ADDKEYBUFFERSHIFT", KEY_ADDKEYBUFFERSHIFT);
#endif

#if defined(ENABLE_CONQUEROR_LEVEL)
	PyModule_AddIntConstant(poModule, "LEVEL_TYPE_BASE", LEVEL_TYPE_BASE);
	PyModule_AddIntConstant(poModule, "LEVEL_TYPE_CONQUEROR", LEVEL_TYPE_CONQUEROR);
	PyModule_AddIntConstant(poModule, "LEVEL_TYPE_MAX", LEVEL_TYPE_MAX);
#endif

#if defined(ENABLE_AURA_COSTUME_SYSTEM)
	PyModule_AddIntConstant(poModule, "REFINE_CANT_REFINE_AURA_ITEM", REFINE_CANT_REFINE_AURA_ITEM);
	PyModule_AddIntConstant(poModule, "AURA_MAX_LEVEL", c_AuraMaxLevel);
	PyModule_AddIntConstant(poModule, "AURA_SLOT_MAIN", AURA_SLOT_MAIN);
	PyModule_AddIntConstant(poModule, "AURA_SLOT_SUB", AURA_SLOT_SUB);
	PyModule_AddIntConstant(poModule, "AURA_SLOT_RESULT", AURA_SLOT_RESULT);
	PyModule_AddIntConstant(poModule, "AURA_SLOT_MAX", AURA_SLOT_MAX);
	PyModule_AddIntConstant(poModule, "AURA_WINDOW_TYPE_ABSORB", AURA_WINDOW_TYPE_ABSORB);
	PyModule_AddIntConstant(poModule, "AURA_WINDOW_TYPE_GROWTH", AURA_WINDOW_TYPE_GROWTH);
	PyModule_AddIntConstant(poModule, "AURA_WINDOW_TYPE_EVOLVE", AURA_WINDOW_TYPE_EVOLVE);
	PyModule_AddIntConstant(poModule, "AURA_WINDOW_TYPE_MAX", AURA_WINDOW_TYPE_MAX);
	PyModule_AddIntConstant(poModule, "AURA_REFINE_INFO_SLOT_CURRENT", AURA_REFINE_INFO_SLOT_CURRENT);
	PyModule_AddIntConstant(poModule, "AURA_REFINE_INFO_SLOT_NEXT", AURA_REFINE_INFO_SLOT_NEXT);
	PyModule_AddIntConstant(poModule, "AURA_REFINE_INFO_SLOT_EVOLVED", AURA_REFINE_INFO_SLOT_EVOLVED);
	PyModule_AddIntConstant(poModule, "AURA_REFINE_INFO_STEP", AURA_REFINE_INFO_STEP);
	PyModule_AddIntConstant(poModule, "AURA_REFINE_INFO_LEVEL_MIN", AURA_REFINE_INFO_LEVEL_MIN);
	PyModule_AddIntConstant(poModule, "AURA_REFINE_INFO_LEVEL_MAX", AURA_REFINE_INFO_LEVEL_MAX);
	PyModule_AddIntConstant(poModule, "AURA_REFINE_INFO_NEED_EXP", AURA_REFINE_INFO_NEED_EXP);
	PyModule_AddIntConstant(poModule, "AURA_REFINE_INFO_MATERIAL_VNUM", AURA_REFINE_INFO_MATERIAL_VNUM);
	PyModule_AddIntConstant(poModule, "AURA_REFINE_INFO_MATERIAL_COUNT", AURA_REFINE_INFO_MATERIAL_COUNT);
	PyModule_AddIntConstant(poModule, "AURA_REFINE_INFO_NEED_GOLD", AURA_REFINE_INFO_NEED_GOLD);
	PyModule_AddIntConstant(poModule, "AURA_REFINE_INFO_EVOLVE_PCT", AURA_REFINE_INFO_EVOLVE_PCT);
	PyModule_AddIntConstant(poModule, "ITEM_SOCKET_AURA_DRAIN_ITEM_VNUM", CPythonPlayer::ITEM_SOCKET_AURA_DRAIN_ITEM_VNUM);
	PyModule_AddIntConstant(poModule, "ITEM_SOCKET_AURA_CURRENT_LEVEL", CPythonPlayer::ITEM_SOCKET_AURA_CURRENT_LEVEL);
	PyModule_AddIntConstant(poModule, "ITEM_SOCKET_AURA_BOOST", CPythonPlayer::ITEM_SOCKET_AURA_BOOST);
	PyModule_AddIntConstant(poModule, "ITEM_VALUE_AURA_MATERIAL_EXP", CPythonPlayer::ITEM_VALUE_AURA_MATERIAL_EXP);
	PyModule_AddIntConstant(poModule, "ITEM_VALUE_AURA_BOOST_PERCENT", CPythonPlayer::ITEM_VALUE_AURA_BOOST_PERCENT);
	PyModule_AddIntConstant(poModule, "ITEM_VALUE_AURA_BOOST_TIME", CPythonPlayer::ITEM_VALUE_AURA_BOOST_TIME);
	PyModule_AddIntConstant(poModule, "ITEM_VALUE_AURA_BOOST_UNLIMITED", CPythonPlayer::ITEM_VALUE_AURA_BOOST_UNLIMITED);
#endif

#if defined(ENABLE_GROWTH_PET_SYSTEM)
	PyModule_AddIntConstant(poModule, "PET_FEED_SLOT_MAX", PET_FEED_SLOT_MAX);
	PyModule_AddIntConstant(poModule, "FEED_LIFE_TIME_EVENT", FEED_LIFE_TIME_EVENT);
	PyModule_AddIntConstant(poModule, "FEED_EVOL_EVENT", FEED_EVOL_EVENT);
	PyModule_AddIntConstant(poModule, "FEED_EXP_EVENT", FEED_EXP_EVENT);
	PyModule_AddIntConstant(poModule, "FEED_BUTTON_MAX", FEED_BUTTON_MAX);
	PyModule_AddIntConstant(poModule, "PET_GROWTH_EVOL_MAX", PET_GROWTH_EVOL_MAX);
	PyModule_AddIntConstant(poModule, "PET_GROWTH_SKILL_OPEN_EVOL_LEVEL", PET_GROWTH_SKILL_OPEN_EVOL_LEVEL);
	PyModule_AddIntConstant(poModule, "PET_GROWTH_SKILL_LEVEL_MAX", PET_GROWTH_SKILL_LEVEL_MAX);
	PyModule_AddIntConstant(poModule, "SPECIAL_EVOL_MIN_AGE", SPECIAL_EVOL_MIN_AGE);
	PyModule_AddIntConstant(poModule, "LIFE_TIME_FLASH_MIN_TIME", LIFE_TIME_FLASH_MIN_TIME);
	PyModule_AddIntConstant(poModule, "PET_SKILL_COUNT_MAX", PET_SKILL_COUNT_MAX);

	PyModule_AddIntConstant(poModule, "QUICK_SLOT_POS_ERROR", QUICK_SLOT_POS_ERROR);
	PyModule_AddIntConstant(poModule, "QUICK_SLOT_ITEM_USE_SUCCESS", QUICK_SLOT_ITEM_USE_SUCCESS);
	PyModule_AddIntConstant(poModule, "QUICK_SLOT_IS_NOT_ITEM", QUICK_SLOT_IS_NOT_ITEM);
	PyModule_AddIntConstant(poModule, "QUICK_SLOT_PET_ITEM_USE_SUCCESS", QUICK_SLOT_PET_ITEM_USE_SUCCESS);
	PyModule_AddIntConstant(poModule, "QUICK_SLOT_PET_ITEM_USE_FAILED", QUICK_SLOT_PET_ITEM_USE_FAILED);
	PyModule_AddIntConstant(poModule, "QUICK_SLOT_CAN_NOT_USE_PET_ITEM", QUICK_SLOT_CAN_NOT_USE_PET_ITEM);

	PyModule_AddIntConstant(poModule, "PET_WND_SLOT_ATTR_CHANGE", PET_WND_SLOT_ATTR_CHANGE); // PET_WND_SLOT_ATTR_CHANGE
	PyModule_AddIntConstant(poModule, "PET_WND_SLOT_ATTR_CHANGE_ITEM", PET_WND_SLOT_ATTR_CHANGE_ITEM); // PET_WND_SLOT_ATTR_CHANGE_ITEM
	PyModule_AddIntConstant(poModule, "PET_WND_SLOT_ATTR_CHANGE_RESULT", PET_WND_SLOT_ATTR_CHANGE_RESULT); // PET_WND_SLOT_ATTR_CHANGE_RESULT
	PyModule_AddIntConstant(poModule, "PET_WND_SLOT_ATTR_CHANGE_MAX", PET_WND_SLOT_ATTR_CHANGE_MAX); // PET_WND_SLOT_ATTR_CHANGE_MAX

	PyModule_AddIntConstant(poModule, "PET_WINDOW_INFO", PET_WINDOW_INFO);
	PyModule_AddIntConstant(poModule, "PET_WINDOW_ATTR_CHANGE", PET_WINDOW_ATTR_CHANGE);
	PyModule_AddIntConstant(poModule, "PET_WINDOW_PREMIUM_FEEDSTUFF", PET_WINDOW_PREMIUM_FEEDSTUFF);

	PyModule_AddIntConstant(poModule, "PET_REVIVE_MATERIAL_SLOT_MAX", PET_REVIVE_MATERIAL_SLOT_MAX);
#endif

#if defined(ENABLE_LUCKY_BOX)
	PyModule_AddIntConstant(poModule, "LUCKY_BOX_ACTION_RETRY", ELUCKY_BOX_ACTION::LUCKY_BOX_ACTION_RETRY);
	PyModule_AddIntConstant(poModule, "LUCKY_BOX_ACTION_RECEIVE", ELUCKY_BOX_ACTION::LUCKY_BOX_ACTION_RECEIVE);
#endif

#if defined(ENABLE_PREMIUM_PRIVATE_SHOP)
	PyModule_AddIntConstant(poModule, "CHARACTER_NAME_MAX_LEN", CHARACTER_NAME_MAX_LEN);
	PyModule_AddIntConstant(poModule, "DRAGON_SOUL_GRADE_NORMAL", DRAGON_SOUL_GRADE_NORMAL);
	PyModule_AddIntConstant(poModule, "DRAGON_SOUL_GRADE_BRILLIANT", DRAGON_SOUL_GRADE_BRILLIANT);
	PyModule_AddIntConstant(poModule, "DRAGON_SOUL_GRADE_RARE", DRAGON_SOUL_GRADE_RARE);
	PyModule_AddIntConstant(poModule, "DRAGON_SOUL_GRADE_ANCIENT", DRAGON_SOUL_GRADE_ANCIENT);
	PyModule_AddIntConstant(poModule, "DRAGON_SOUL_GRADE_LEGENDARY", DRAGON_SOUL_GRADE_LEGENDARY);
	PyModule_AddIntConstant(poModule, "DRAGON_SOUL_GRADE_MYTH", DRAGON_SOUL_GRADE_MYTH);
	PyModule_AddIntConstant(poModule, "DRAGON_SOUL_GRADE_MAX", DRAGON_SOUL_GRADE_MAX);

	PyModule_AddIntConstant(poModule, "DRAGON_SOUL_STEP_LOWEST", DRAGON_SOUL_STEP_LOWEST);
	PyModule_AddIntConstant(poModule, "DRAGON_SOUL_STEP_LOW", DRAGON_SOUL_STEP_LOW);
	PyModule_AddIntConstant(poModule, "DRAGON_SOUL_STEP_MID", DRAGON_SOUL_STEP_MID);
	PyModule_AddIntConstant(poModule, "DRAGON_SOUL_STEP_HIGH", DRAGON_SOUL_STEP_HIGH);
	PyModule_AddIntConstant(poModule, "DRAGON_SOUL_STEP_HIGHEST", DRAGON_SOUL_STEP_HIGHEST);
	PyModule_AddIntConstant(poModule, "DRAGON_SOUL_STEP_MAX", DRAGON_SOUL_STEP_MAX);
#endif

#if defined(ENABLE_EXTEND_INVEN_SYSTEM)
	PyModule_AddIntConstant(poModule, "INVENTORY_OPEN_PAGE_COUNT",	c_Inventory_Open_Page_Count);
	PyModule_AddIntConstant(poModule, "INVENTORY_LOCKED_PAGE_COUNT", c_Inventory_Locked_Page_Count);
	PyModule_AddIntConstant(poModule, "INVENTORY_NEED_KEY_START", c_Inventory_Need_Key_Start);
	PyModule_AddIntConstant(poModule, "INVENTORY_NEED_KEY_INCREASE", c_Inventory_Need_Key_Increase);
#endif	

#if defined(ENABLE_CUBE_RENEWAL)
	PyModule_AddIntConstant(poModule, "ARMOR", CItemData::ECubeRenewalCategory::CUBE_ARMOR);
	PyModule_AddIntConstant(poModule, "WEAPON", CItemData::ECubeRenewalCategory::CUBE_WEAPON);
	PyModule_AddIntConstant(poModule, "ACCESSORY", CItemData::ECubeRenewalCategory::CUBE_ACCESSORY);
	PyModule_AddIntConstant(poModule, "BELT", CItemData::ECubeRenewalCategory::CUBE_BELT);
	PyModule_AddIntConstant(poModule, "EVENT", CItemData::ECubeRenewalCategory::CUBE_EVENT);
	PyModule_AddIntConstant(poModule, "ETC", CItemData::ECubeRenewalCategory::CUBE_ETC);
	PyModule_AddIntConstant(poModule, "JOB", CItemData::ECubeRenewalCategory::CUBE_JOB);
	PyModule_AddIntConstant(poModule, "SETADD_WEAPON", CItemData::ECubeRenewalCategory::CUBE_SETADD_WEAPON);
	PyModule_AddIntConstant(poModule, "SETADD_ARMOR_BODY", CItemData::ECubeRenewalCategory::CUBE_SETADD_ARMOR_BODY);
	PyModule_AddIntConstant(poModule, "SETADD_ARMOR_HELMET", CItemData::ECubeRenewalCategory::CUBE_SETADD_ARMOR_HELMET);
	PyModule_AddIntConstant(poModule, "PET", CItemData::ECubeRenewalCategory::CUBE_PET);
	PyModule_AddIntConstant(poModule, "SKILL_BOOK", CItemData::ECubeRenewalCategory::CUBE_SKILL_BOOK);
	PyModule_AddIntConstant(poModule, "GLOVE", CItemData::ECubeRenewalCategory::CUBE_GLOVE);
	PyModule_AddIntConstant(poModule, "CUBE_CATEGORY_MAX", CItemData::ECubeRenewalCategory::CUBE_CATEGORY_MAX);
#endif

#if defined(ENABLE_SET_ITEM)
	PyModule_AddIntConstant(poModule, "SET_ITEM_SET_VALUE_NONE", SET_ITEM_SET_VALUE_NONE);
	PyModule_AddIntConstant(poModule, "SET_ITEM_SET_VALUE_1", SET_ITEM_SET_VALUE_1);
	PyModule_AddIntConstant(poModule, "SET_ITEM_SET_VALUE_2", SET_ITEM_SET_VALUE_2);
	PyModule_AddIntConstant(poModule, "SET_ITEM_SET_VALUE_3", SET_ITEM_SET_VALUE_3);
	PyModule_AddIntConstant(poModule, "SET_ITEM_SET_VALUE_4", SET_ITEM_SET_VALUE_4);
	PyModule_AddIntConstant(poModule, "SET_ITEM_SET_VALUE_5", SET_ITEM_SET_VALUE_5);
	PyModule_AddIntConstant(poModule, "SET_ITEM_SET_VALUE_MAX", SET_ITEM_SET_VALUE_MAX);
#endif

#if defined(ENABLE_MOVE_COSTUME_ATTR)
	PyModule_AddIntConstant(poModule, "COMB_WND_SLOT_MEDIUM", COMB_WND_SLOT_MEDIUM);
	PyModule_AddIntConstant(poModule, "COMB_WND_SLOT_BASE", COMB_WND_SLOT_BASE);
	PyModule_AddIntConstant(poModule, "COMB_WND_SLOT_MATERIAL", COMB_WND_SLOT_MATERIAL);
	PyModule_AddIntConstant(poModule, "COMB_WND_SLOT_RESULT", COMB_WND_SLOT_RESULT);
	PyModule_AddIntConstant(poModule, "COMB_WND_SLOT_MAX", COMB_WND_SLOT_MAX);
#endif

#if defined(__ENABLE_SKILL_SELECT__)
	PyModule_AddIntConstant(poModule, "SKILL_GROUP_NONE", static_cast<uint8_t>(EPacketSkillSelectSkillGroup::SKILL_GROUP_NONE));
	PyModule_AddIntConstant(poModule, "SKILL_GROUP_1", static_cast<uint8_t>(EPacketSkillSelectSkillGroup::SKILL_GROUP_1));
	PyModule_AddIntConstant(poModule, "SKILL_GROUP_2", static_cast<uint8_t>(EPacketSkillSelectSkillGroup::SKILL_GROUP_2));
#endif
}
