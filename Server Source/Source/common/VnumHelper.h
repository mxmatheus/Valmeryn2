#ifndef __INC_COMMON_VNUM_HELPER_H__
#define __INC_COMMON_VNUM_HELPER_H__

#include "service.h"

class CItemVnumHelper
{
public:
	static const bool IsPhoenix(DWORD vnum) { return 53001 == vnum; }
	static const bool IsRamadanMoonRing(DWORD vnum) { return 71135 == vnum; }
	static const bool IsHalloweenCandy(DWORD vnum) { return 71136 == vnum; }
	static const bool IsHappinessRing(DWORD vnum) { return 71143 == vnum; }
	static const bool IsLovePendant(DWORD vnum) { return 71145 == vnum; }

	/// Magic Ring
	static const bool IsMagicRing(DWORD vnum) { return 71148 == vnum || 71149 == vnum; }
	/// Easter Candy
	static const bool IsEasterCandy(DWORD vnum) { return 71188 == vnum; }
	/// Chocolate Pendant
	static const bool IsChocolatePendant(DWORD vnum) { return 71199 == vnum; }
	/// Nazar Pendant
	static const bool IsNazarPendant(DWORD vnum) { return 71202 == vnum; }
	/// Guardian Pendant
	static const bool IsGuardianPendant(DWORD vnum) { return 72054 == vnum; }
	/// Gem Pendant
	static const bool IsGemCandy(DWORD vnum) { return 76030 == vnum || 76047 == vnum; }
	/// Heromedal
	static const bool IsHeromedal(DWORD vnum) { return 71158 == vnum; }
	/// SpeedBoots
	static const bool IsSpeedBoots(DWORD vnum) { return 72701 == vnum; }
	/// EmotionMask
	static const bool IsEmotionMask(DWORD vnum) { return 71011 == vnum; }

	// Unique Items
	static const bool IsUniqueItem(DWORD vnum)
	{
		switch (vnum)
		{
		case 71135: // IsRamadanMoonRing
		case 71136: // IsHalloweenCandy
		case 71143: // IsHappinessRing
		case 71145: // IsLovePendant

		case 71148: // IsMagicRing
		case 71149: // IsMagicRing

		case 71188: // IsEasterCandy
		case 71199: // IsChocolatePendant
		case 71202: // IsNazarPendant
		case 72054: // IsGuardianPendant

		case 76030: // IsGemCandy
		case 76047: // IsGemCandy
			return true;
		}
		return false;
	}

	static const bool IsDragonSoul(DWORD vnum)
	{
#if defined(__DS_7_SLOT__)
		return (vnum >= 110000 && vnum <= 175400);
#else
		return (vnum >= 110000 && vnum <= 165400);
#endif
	}
};

class CMobVnumHelper
{
public:
	static const bool IsPhoenix(DWORD vnum) { return 34001 == vnum; }
	static const bool IsIcePhoenix(DWORD vnum) { return 34003 == vnum; }
	static const bool IsPetUsingPetSystem(DWORD vnum) { return (IsPhoenix(vnum) || IsReindeerYoung(vnum)) || IsIcePhoenix(vnum); }
	static const bool IsReindeerYoung(DWORD vnum) { return 34002 == vnum; }
	static const bool IsRamadanBlackHorse(DWORD vnum) { return 20119 == vnum || 20219 == vnum || 22022 == vnum; }

	/// NPC Types
	static const bool IsNPCType(BYTE type)
	{
		switch (type)
		{
		case CHAR_TYPE_NPC:
		case CHAR_TYPE_HORSE:
		case CHAR_TYPE_PET:
		case CHAR_TYPE_PET_PAY:
			return true;
		default:
			return false;
		}
	}
};

class CVnumHelper
{
};

#endif // __INC_COMMON_VNUM_HELPER_H__
