import app

ITEM_TICKET = 70617
ITEM_GOBLIN_KEY = 70618
ITEM_GOBLIN_KEY_BOX = 70619

GOLD_MAX = 999
GOLD_PANEL_OPEN_COST = 90
GOLD_ENTER_LIMIT = 900
GET_MAX_REWARD_COUNT = 9
REWARD_LIST_COUNT = 25
REWARD_SLOT_COUNT = REWARD_LIST_COUNT

REWARD_LIST_TYPE_NORMAL = 0
REWARD_LIST_TYPE_RARE = 1
REWARD_LIST_TYPE_ANCIENT = 2
REWARD_LIST_TYPE_LEGENDARY = 3

SLOT_REWARD_TYPE_DATA = {
	0: (0, 1, 2, 5, 6, 7, 10, 11, 12),
	1: (3, 8, 13, 15, 16, 17, 18),
	2: (20, 21, 22, 23, 24),
	3: (4, 9, 14, 19),
}

OPEN_SLOT_DATA_BY_REWARD_TYPE = {
	0: (0, 1, 2, 5, 6, 7, 10, 11, 12),
	1: (0, 1, 2, 3, 5, 6, 7, 8, 10, 11, 12, 13, 15, 16, 17, 18),
	2: (0, 1, 2, 3, 5, 6, 7, 8, 10, 11, 12, 13, 15, 16, 17, 18, 20, 21, 22, 23, 24),
	3: tuple(xrange(REWARD_LIST_COUNT)),
}

_DEFAULT_REWARD_TABLE = (
	(27209, 1), (27212, 1), (70618, 1), (72050, 1), (76044, 1),
	(76029, 1), (50261, 1), (76019, 1), (71027, 1), (83074, 1),
	(72061, 1), (70003, 1), (70043, 1), (71028, 1), (76013, 1),
	(71030, 1), (71083, 1), (71018, 1), (76040, 1), (76014, 1),
	(79026, 1), (70058, 1), (51504, 1), (72348, 1), (55031, 1),
)

REWARD_TABLE = []


def __OpenTextFile(path):
	try:
		handle = app.OpenTextFile(path)
	except:
		return 0
	if not handle:
		return 0
	try:
		if app.GetTextFileLineCount(handle) <= 0:
			return 0
	except:
		return 0
	return handle


def __BuildRewardPathCandidates():
	candidates = [
		"locale/locale/common/treasure_hunt.txt",
		"locale/common/treasure_hunt.txt",
	]
	try:
		localePath = app.GetLocalePath()
		if localePath:
			candidates.insert(0, "%s/../common/treasure_hunt.txt" % localePath)
			candidates.insert(0, "%s/common/treasure_hunt.txt" % localePath)
	except:
		pass
	return candidates


def __ParseEventRewardGroup(handle):
	lineCount = app.GetTextFileLineCount(handle)
	inGroup = False
	entries = {}

	for lineIndex in xrange(lineCount):
		line = app.GetTextFileLine(handle, lineIndex)
		if not line:
			continue
		line = line.strip()
		if not line or line.startswith("#"):
			continue

		if line.startswith("Group") and "event_reward" in line:
			inGroup = True
			continue

		if line == "}":
			if inGroup:
				break
			continue

		if not inGroup:
			continue

		tokens = line.split()
		if len(tokens) < 3 or not tokens[0].isdigit():
			continue

		index = int(tokens[0])
		vnum = int(tokens[1])
		count = int(tokens[2])
		entries[index] = (vnum, count)

	if not entries:
		return None

	table = []
	for index in xrange(REWARD_LIST_COUNT):
		table.append(entries.get(index, (0, 0)))
	return table


def __LoadRewardTable():
	global REWARD_TABLE

	for path in __BuildRewardPathCandidates():
		handle = __OpenTextFile(path)
		if not handle:
			continue
		table = __ParseEventRewardGroup(handle)
		if table:
			REWARD_TABLE = table
			return

	REWARD_TABLE = list(_DEFAULT_REWARD_TABLE)


def ReloadRewardTable():
	__LoadRewardTable()


__LoadRewardTable()


def GetRewardItemList():
	return [entry[0] for entry in REWARD_TABLE]


def GetRewardVnum(slotIndex):
	if 0 <= slotIndex < len(REWARD_TABLE):
		return REWARD_TABLE[slotIndex][0]
	return 0


def GetRewardCount(slotIndex):
	if 0 <= slotIndex < len(REWARD_TABLE):
		return REWARD_TABLE[slotIndex][1]
	return 0


def GetSlotRewardType(slotIndex):
	for rewardType, slotList in SLOT_REWARD_TYPE_DATA.iteritems():
		if slotIndex in slotList:
			return rewardType
	return REWARD_LIST_TYPE_NORMAL


def IsRewardListEnableSlot(rewardListType, slotIndex):
	slotList = OPEN_SLOT_DATA_BY_REWARD_TYPE.get(rewardListType)
	if not slotList:
		return False
	return slotIndex in slotList


def IsUnOpenedSlot(rewardListType, slotIndex):
	if IsRewardListEnableSlot(rewardListType, slotIndex):
		return False
	return GetSlotRewardType(slotIndex) > rewardListType


