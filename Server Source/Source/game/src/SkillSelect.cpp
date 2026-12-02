#include "stdafx.h"
#include "char.h"
#include "desc_client.h"

#include "skill.h"

#include "../../common/length.h"

#if defined(__ENABLE_SKILL_SELECT__)
#	include <unordered_map>
#	include <initializer_list>

void CHARACTER::OpenSkillSelect()
{
	if (GetDesc() == nullptr || !IsPC())
		return;

	TPacketOpenSkillSelect p =
	{
		static_cast<uint8_t>(HEADER_GC_SKILL_SELECT),
		static_cast<uint8_t>(GetJob()),
	};

	GetDesc()->Packet(&p, sizeof(p));
}

void CHARACTER::SelectSkill_ForJob(std::initializer_list<uint8_t> skillList)
{
	for (auto skill : skillList)
	{
		SetSkillLevel(skill, 20);
	}
}

void CHARACTER::SelectSkill_JobSkillIndex(uint8_t skill_group)
{
	std::unordered_map<uint8_t, std::pair<std::initializer_list<uint8_t>, std::initializer_list<uint8_t>>> skillMap = {

				/* JOB */		/* SKILL_GROUP_1 */					/* SKILL_GROUP_2 */
		{EJobs::JOB_WARRIOR,	{{1, 2, 3, 4, 5, 6},				{16, 17, 18, 19, 20, 21}}},
		{EJobs::JOB_ASSASSIN,	{{31, 32, 33, 34, 35, 36},			{46, 47, 48, 49, 50, 51}}},
		{EJobs::JOB_SURA,		{{61, 62, 63, 64, 65, 66},			{76, 77, 78, 79, 80, 81}}},
		{EJobs::JOB_SHAMAN,		{{91, 92, 93, 94, 95, 96},			{106, 107, 108, 109, 110, 111}}},
#if defined(ENABLE_WOLFMAN_CHARACTER)
		{EJobs::JOB_WOLFMAN,	{{170, 171, 172, 173, 174, 175},	{}}}
#endif
	};

	uint8_t job = GetJob();
	if (auto it = skillMap.find(job); it != skillMap.end())
	{
		const auto& skillList = (skill_group == 1) ? it->second.first : it->second.second;
		SelectSkill_ForJob(skillList);
	}

	skillMap.clear();
}

void CHARACTER::SelectSkillGroup(uint8_t skill_group)
{
	if (GetDesc() == nullptr)
		return;

	if (GetSkillGroup() > 0)
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You can't learn a skill again."));
		return;
	}

	// Skill Group
	SetSkillGroup(skill_group);

	// Define Common Skills
	std::unordered_map<uint8_t, uint8_t> commonSkillLevels = {
		
		// SKILL_MAX_LEVEL = 40 (Length.h) -> Perfect
		// HORSE_MAX_LEVEL = 30 (        ) -> Grand
		
		{SKILL_LEADERSHIP, SKILL_MAX_LEVEL},
		{SKILL_COMBO, 2},
		{SKILL_MINING, SKILL_MAX_LEVEL},
		{SKILL_POLYMORPH, SKILL_MAX_LEVEL},
		{SKILL_HORSE_SUMMON, 10},
		{SKILL_HORSE, HORSE_MAX_LEVEL},
	};

	std::unordered_map<uint8_t, uint8_t> horseSkillLevels = {
		{SKILL_HORSE_WILDATTACK, 20},
		{SKILL_HORSE_CHARGE, 20},
		{SKILL_HORSE_ESCAPE, 20},
	};

	// Set Job Skill
	SelectSkill_JobSkillIndex(skill_group);

	// Set Common Skill
	for (uint16_t i = 0; i < SKILL_MAX_NUM; ++i)
	{
		if (CanUseSkill(i))
		{
			if (commonSkillLevels.find(i) != commonSkillLevels.end())
			{
				SetSkillLevel(i, commonSkillLevels.at(i));
			}

			else if (horseSkillLevels.find(i) != horseSkillLevels.end())
			{
				SetSkillLevel(i, horseSkillLevels.at(i));
			}
		}
	}

	if (GetJob() == EJobs::JOB_ASSASSIN)
	{
		SetSkillLevel(ESkillIndexes::SKILL_HORSE_WILDATTACK_RANGE, 20);
	}

	// Language
	switch (GetEmpire())
	{
		case EEmpire::SHINSOO_EMPIRE: // Empire 1 (Shinsoo)
			SetSkillLevel(SKILL_LANGUAGE2, 20);
			SetSkillLevel(SKILL_LANGUAGE3, 20);
			break;

		case EEmpire::CHUNJO_EMPIRE: // Empire 2 (Chunjo)
			SetSkillLevel(SKILL_LANGUAGE1, 20);
			SetSkillLevel(SKILL_LANGUAGE3, 20);
			break;

		case EEmpire::JINNO_EMPIRE: // Empire 3 (Jinno)
			SetSkillLevel(SKILL_LANGUAGE1, 20);
			SetSkillLevel(SKILL_LANGUAGE2, 20);
			break;

		default:
			break;
	}

	SetHorseLevel(HORSE_MAX_LEVEL);
	ComputePoints();
	SkillLevelPacket();
	
	commonSkillLevels.clear();
	horseSkillLevels.clear();
}
#endif

