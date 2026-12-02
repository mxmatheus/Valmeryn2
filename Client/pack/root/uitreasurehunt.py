import ui
import uiScriptLocale
import localeInfo
import net
import app
import wndMgr
import item
import constInfo
import uiCommon
import uiToolTip
import chat
import event
import chr

try:
	import treasureHunt
except ImportError:
	class treasureHunt(object):
		ITEM_TICKET = 70617
		ITEM_GOBLIN_KEY = 70618
		ITEM_GOBLIN_KEY_BOX = 70619

		GOLD_MAX = 999
		GOLD_PANEL_OPEN_COST = 90
		GOLD_ENTER_LIMIT = 900
		GET_MAX_REWARD_COUNT = 9
		REWARD_LIST_COUNT = 25
		REWARD_SLOT_COUNT = 25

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
			3: tuple(xrange(25)),
		}

		_DEFAULT_REWARD_TABLE = (
			(27209, 1), (27212, 1), (70618, 1), (72050, 1), (76044, 1),
			(76029, 1), (50261, 1), (76019, 1), (71027, 1), (83074, 1),
			(72061, 1), (70003, 1), (70043, 1), (71028, 1), (76013, 1),
			(71030, 1), (71083, 1), (71018, 1), (76040, 1), (76014, 1),
			(79026, 1), (70058, 1), (51504, 1), (72348, 1), (55031, 1),
		)

		REWARD_TABLE = []

		@classmethod
		def __OpenTextFile(cls, path):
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

		@classmethod
		def __BuildRewardPathCandidates(cls):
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

		@classmethod
		def __ParseEventRewardGroup(cls, handle):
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
			for index in xrange(cls.REWARD_LIST_COUNT):
				table.append(entries.get(index, (0, 0)))
			return table

		@classmethod
		def ReloadRewardTable(cls):
			for path in cls.__BuildRewardPathCandidates():
				handle = cls.__OpenTextFile(path)
				if not handle:
					continue
				table = cls.__ParseEventRewardGroup(handle)
				if table:
					cls.REWARD_TABLE = table
					return
			cls.REWARD_TABLE = list(cls._DEFAULT_REWARD_TABLE)

		@classmethod
		def GetRewardItemList(cls):
			return [entry[0] for entry in cls.REWARD_TABLE]

		@classmethod
		def GetRewardVnum(cls, slotIndex):
			if 0 <= slotIndex < len(cls.REWARD_TABLE):
				return cls.REWARD_TABLE[slotIndex][0]
			return 0

		@classmethod
		def GetRewardCount(cls, slotIndex):
			if 0 <= slotIndex < len(cls.REWARD_TABLE):
				return cls.REWARD_TABLE[slotIndex][1]
			return 0

		@classmethod
		def GetSlotRewardType(cls, slotIndex):
			for rewardType, slotList in cls.SLOT_REWARD_TYPE_DATA.iteritems():
				if slotIndex in slotList:
					return rewardType
			return cls.REWARD_LIST_TYPE_NORMAL

		@classmethod
		def IsRewardListEnableSlot(cls, rewardListType, slotIndex):
			slotList = cls.OPEN_SLOT_DATA_BY_REWARD_TYPE.get(rewardListType)
			if not slotList:
				return False
			return slotIndex in slotList

		@classmethod
		def IsUnOpenedSlot(cls, rewardListType, slotIndex):
			if cls.IsRewardListEnableSlot(rewardListType, slotIndex):
				return False
			return cls.GetSlotRewardType(slotIndex) > rewardListType

	treasureHunt.ReloadRewardTable()

GC_MESSAGE = 0

MSG_EVENT_OFF = 1
MSG_CANNOT_ENTER_DUNGEON_MAX_GOLD = 6
MSG_DUNGEON_REMAINING_TIME = 7
MSG_DUNGEON_OVER_TIME = 8
MSG_DUNGEON_FIND_TREASURE_BOX = 9
MSG_DUNGEON_GIVE_REWARD_GOLD = 10
MSG_DUNGEON_ESCORT_START_1 = 11
MSG_DUNGEON_ESCORT_START_2 = 12
MSG_DUNGEON_GET_GOLD_IN_DUNGEON_WHEN_MOB_KILL = 13
MSG_DUNGEON_CANNOT_GET_GOLD_IN_DUNGEON = 14
MSG_DUNGEON_REPLAY_ESCORT = 15
MSG_DUNGEON_GIVEUP_1 = 16
MSG_DUNGEON_GIVEUP_2 = 17
MSG_EVENT_CANNOT_ENTER_DUNGEON_LEVEL = 18
MSG_EVENT_CANNOT_ENTER_DUNGEON_PARTY = 19
MSG_EVENT_CANNOT_RESET_REWARD_LIST = 20
MSG_EVENT_CANNOT_REWARD_RESET = 21
MSG_EVENT_GET_ACCUMULATED_REWARD_BUTTON_TOOLTIP = 22
MSG_EVENT_INCREASE_ACCUMULATED_COUNT = 23
MSG_EVENT_NOT_ENOUGH_GOLD = 24
MSG_EVENT_NOT_ENOUGH_INVENTORY_SPACE = 25
MSG_EVENT_NOT_ENOUGH_MASTER_KEY = 26
MSG_EVENT_REWARD_BUTTON_TOOLTIP_2 = 27
MSG_EVENT_CANNOT_INCREASE_ACCUMULATED_COUNT = 28
MSG_EVENT_CANNOT_USE_DUNGEON_TICKET = 29
MSG_NOTICE_CAN_GET_ACCUMULATED_REWARD = 2
MSG_NOTICE_REMAIN_BUFF = 3
MSG_NOTICE_EXHAUSTED_BUFF = 4

class TreasureHuntUtil(object):
	SECOND_TIME_MESSAGE_TYPE = (MSG_DUNGEON_REMAINING_TIME,)
	GOLD_STRING_MESSAGE_TYPE = (MSG_CANNOT_ENTER_DUNGEON_MAX_GOLD,)

	@classmethod
	def InitializeLoca(cls):
		cls.MESSAGE_LOCA = {
			MSG_EVENT_OFF: localeInfo.TREASURE_HUNT_EVENT_OFF,
			MSG_CANNOT_ENTER_DUNGEON_MAX_GOLD: localeInfo.TREASURE_HUNT_EVENT_CANNOT_ENTER_DUNGEON_MAX_GOLD,
			MSG_EVENT_CANNOT_ENTER_DUNGEON_LEVEL: localeInfo.TREASURE_HUNT_EVENT_CANNOT_ENTER_DUNGEON_LEVEL,
			MSG_EVENT_CANNOT_ENTER_DUNGEON_PARTY: localeInfo.TREASURE_HUNT_EVENT_CANNOT_ENTER_DUNGEON_PARTY,
			MSG_EVENT_CANNOT_RESET_REWARD_LIST: localeInfo.TREASURE_HUNT_EVENT_CANNOT_RESET_REWARD_LIST,
			MSG_EVENT_CANNOT_REWARD_RESET: localeInfo.TREASURE_HUNT_EVENT_CANNOT_REWARD_RESET,
			MSG_EVENT_GET_ACCUMULATED_REWARD_BUTTON_TOOLTIP: localeInfo.TREASURE_HUNT_EVENT_GET_ACCUMULATED_REWARD_BUTTON_TOOLTIP,
			MSG_EVENT_INCREASE_ACCUMULATED_COUNT: localeInfo.TREASURE_HUNT_EVENT_INCREASE_ACCUMULATED_COUNT,
			MSG_EVENT_NOT_ENOUGH_GOLD: localeInfo.TREASURE_HUNT_EVENT_NOT_ENOUGH_GOLD,
			MSG_EVENT_NOT_ENOUGH_INVENTORY_SPACE: localeInfo.TREASURE_HUNT_EVENT_NOT_ENOUGH_INVENTORY_SPACE,
			MSG_EVENT_NOT_ENOUGH_MASTER_KEY: localeInfo.TREASURE_HUNT_EVENT_NOT_ENOUGH_MASTER_KEY,
			MSG_EVENT_REWARD_BUTTON_TOOLTIP_2: localeInfo.TREASURE_HUNT_EVENT_REWARD_BUTTON_TOOLTIP_2,
			MSG_EVENT_CANNOT_INCREASE_ACCUMULATED_COUNT: localeInfo.TREASURE_HUNT_EVENT_CANNOT_INCREASE_ACCUMULATED_COUNT,
			MSG_EVENT_CANNOT_USE_DUNGEON_TICKET: localeInfo.TREASURE_HUNT_EVENT_CANNOT_USE_DUNGEON_TICKET_PLACE,
			MSG_NOTICE_CAN_GET_ACCUMULATED_REWARD: localeInfo.TREASURE_HUNT_EVENT_NOTICE_CAN_GET_ACCUMULATED_REWARD,
			MSG_NOTICE_REMAIN_BUFF: localeInfo.TREASURE_HUNT_EVENT_NOTICE_REMAIN_BUFF,
			MSG_NOTICE_EXHAUSTED_BUFF: localeInfo.TREASURE_HUNT_EVENT_NOTICE_EXHAUSTED_BUFF,
			MSG_DUNGEON_REMAINING_TIME: localeInfo.TREASURE_HUNT_DUNGEON_REMAINING_TIME,
			MSG_DUNGEON_OVER_TIME: localeInfo.TREASURE_HUNT_DUNGEON_OVER_TIME,
			MSG_DUNGEON_FIND_TREASURE_BOX: localeInfo.TREASURE_HUNT_DUNGEON_FIND_TREASURE_BOX,
			MSG_DUNGEON_GIVE_REWARD_GOLD: localeInfo.TREASURE_HUNT_DUNGEON_GIVE_REWARD_GOLD,
			MSG_DUNGEON_ESCORT_START_1: localeInfo.TREASURE_HUNT_DUNGEON_ESCORT_START_1,
			MSG_DUNGEON_ESCORT_START_2: localeInfo.TREASURE_HUNT_DUNGEON_ESCORT_START_2,
			MSG_DUNGEON_GET_GOLD_IN_DUNGEON_WHEN_MOB_KILL: localeInfo.TREASURE_HUNT_DUNGEON_GET_GOLD_IN_DUNGEON_WHEN_MOB_KILL,
			MSG_DUNGEON_CANNOT_GET_GOLD_IN_DUNGEON: localeInfo.TREASURE_HUNT_DUNGEON_CANNOT_GET_GOLD_IN_DUNGEON,
			MSG_DUNGEON_REPLAY_ESCORT: localeInfo.TREASURE_HUNT_DUNGEON_REPLAY_ESCORT,
			MSG_DUNGEON_GIVEUP_1: localeInfo.TREASURE_HUNT_DUNGEON_GIVEUP_1,
			MSG_DUNGEON_GIVEUP_2: localeInfo.TREASURE_HUNT_DUNGEON_GIVEUP_2,
		}

	@classmethod
	def AppendChat(cls, chat_type, message_type, data=0, interface=None):
		if not hasattr(cls, "MESSAGE_LOCA"):
			cls.InitializeLoca()

		message = cls.MESSAGE_LOCA.get(message_type)
		if not message:
			return

		if message_type in cls.SECOND_TIME_MESSAGE_TYPE and data:
			minute = int(data) // 60
			second = int(data) % 60
			message = message % ("%02d:%02d" % (minute, second))
		elif message_type in cls.GOLD_STRING_MESSAGE_TYPE and data:
			message = message % str(int(data))
		elif message_type == MSG_NOTICE_REMAIN_BUFF and data:
			roundNo = int(data) >> 16
			remain = int(data) & 0xFFFF
			message = message % (roundNo, remain)
		elif data and "%" in message:
			message = message % data

		if chat_type == chat.CHAT_TYPE_BIG_NOTICE:
			if interface and interface.bigBoard:
				interface.bigBoard.SetTip(message)
			else:
				chat.AppendChat(chat_type, message)
		else:
			chat.AppendChat(chat_type, message)

TreasureHuntUtil.InitializeLoca()

GC_UI_INFO = 1
GC_DUNGEON_STATE = 2
GC_OPEN_ACCUMULATED_REWARD_LIST = 3
GC_REWARD_SETTING_SUCCESS = 4
GC_GET_REWARD_SUCCESS = 5
GC_RESET_REWARD_LIST_SUCCESS = 6

ROUND_REWARD_SLOT_COUNT = 15
DISPLAY_MAX_ROUND = 10
MAX_ROUND_INDEX = DISPLAY_MAX_ROUND - 1
ROUND_LABEL = getattr(localeInfo, "TREASURE_HUNT_EVENT_ACCUMULATE_COUNT", "Tur")
REMAINING_LABEL = "Kalan"


def _GetTurPanelDisplayNumber(viewRoundIndex):
	# Resmi: Tur odulleri paneli 1 tabanli (en dusuk 1); ana panel 0 tabanli.
	return max(1, int(viewRoundIndex) + 1)
TREASURE_HUNT_REFINE_BUFF_IMAGE = "d:/ymir work/ui/skill/common/affect/treasure_hunt_refine_buff.sub"
AFFECT_VNUM_INCREASE_REFINE_PCT = getattr(chr, "AFFECT_INCREASE_REFINE_PCT", 668)
AFFECT_VNUM_REFINE_FREE_MATERIAL = getattr(chr, "AFFECT_REFINE_FREE_MATERIAL", 669)


def _IsTreasureHuntRefineAffectVnum(vnum):
	return vnum in (668, 669, AFFECT_VNUM_INCREASE_REFINE_PCT, AFFECT_VNUM_REFINE_FREE_MATERIAL)


def _SetTreasureHuntRefineBuffSlot(rewardSlot, slotIndex):
	# SetSlot expects a CGraphicImage handle, not a path string — use SetSlotImage instead.
	if getattr(app, "ENABLE_SLOT_SCALE", False) and hasattr(rewardSlot, "SetSlotImage"):
		rewardSlot.SetSlotImage(slotIndex, TREASURE_HUNT_REFINE_BUFF_IMAGE)


def _ResolveLocaleText(localeValue, *args):
	# locale_game.txt SA/SNA entries become callables, not plain strings.
	if callable(localeValue):
		if args:
			return localeValue(*args)
		return localeValue(0)
	if args:
		return localeValue % args
	return localeValue

REWARD_LIST_COUNT = treasureHunt.REWARD_LIST_COUNT
GET_MAX_REWARD_COUNT = treasureHunt.GET_MAX_REWARD_COUNT
NEED_GOLD_FOR_SET_REWARD = treasureHunt.GOLD_PANEL_OPEN_COST
GOLD_MAX = treasureHunt.GOLD_MAX
ENTER_DUNGEON_LIMIT_GOLD = treasureHunt.GOLD_ENTER_LIMIT

REWARD_LIST_TYPE_NORMAL = treasureHunt.REWARD_LIST_TYPE_NORMAL
REWARD_LIST_TYPE_RARE = treasureHunt.REWARD_LIST_TYPE_RARE
REWARD_LIST_TYPE_ANCIENT = treasureHunt.REWARD_LIST_TYPE_ANCIENT
REWARD_LIST_TYPE_LEGENDARY = treasureHunt.REWARD_LIST_TYPE_LEGENDARY

SLOT_TIER_IMAGE = {
	REWARD_LIST_TYPE_NORMAL: "d:/ymir work/ui/game/treasure_hunt/event/slot_normal.sub",
	REWARD_LIST_TYPE_RARE: "d:/ymir work/ui/game/treasure_hunt/event/slot_rare.sub",
	REWARD_LIST_TYPE_ANCIENT: "d:/ymir work/ui/game/treasure_hunt/event/slot_ancient.sub",
	REWARD_LIST_TYPE_LEGENDARY: "d:/ymir work/ui/game/treasure_hunt/event/slot_legendary.sub",
}

SLOT_BASE_IMAGE = "d:/ymir work/ui/public/slot_base.sub"
LOCKED_SLOT_DIFFUSE = (0.4, 0.4, 0.4, 1.0)

EVENT_PATH = "d:/ymir work/ui/game/treasure_hunt/event/"
# Button "glow" overlay frames (the lit/over frame of each button). These are
# rendered as non-pickable images on top of the always-clickable buttons, so
# the pulsing flash never blocks a click (fixes the "hard to press" issue).
GLOW_REVEAL_IMAGE = EVENT_PATH + "reward_set_bt_over.sub"
GLOW_CLAIM_IMAGE = EVENT_PATH + "reward_bt_over.sub"
GLOW_RESET_IMAGE = EVENT_PATH + "reset_bt_over.sub"
GLOW_TUR_IMAGE = EVENT_PATH + "reward_list_bt_over.sub"
FLASH_PERIOD = 30
GOLD_TOOLTIP_PICK_X = 205
GOLD_TOOLTIP_PICK_Y = 62
GOLD_TOOLTIP_PICK_W = 72
GOLD_TOOLTIP_PICK_H = 28
GET_REWARD_CHECK_IMAGE = "d:/ymir work/ui/game/treasure_hunt/event/get_reward_check.sub"
SLOT_COVER_TRANSPARENT = "d:/ymir work/ui/game/quest/slot_button_00.sub"
MAIN_EVENT_WINDOW_WIDTH = 314
MAIN_EVENT_WINDOW_HEIGHT = 272
SIDE_PANEL_GAP = -5

class TreasureHuntWindow(ui.ScriptWindow):
	def __init__(self):
		ui.ScriptWindow.__init__(self)
		self.isLoaded = 0
		self.interface = None
		self.tooltipItem = None
		self.__Initialize()

	def __del__(self):
		ui.ScriptWindow.__del__(self)

	def __Initialize(self):
		self.board = None
		self.rewardSlot = None
		self.goldCountText = None
		self.accumulateCountText = None
		self.keyCountText = None
		self.rewardButton = None
		self.rewardOffButton = None
		self.rewardSetButton = None
		self.rewardSetOffButton = None
		self.resetButton = None
		self.resetOffButton = None
		self.accumulateRewardListButton = None
		self.rankingButton = None
		self.resetPopup = None
		self.accumulatedWindow = None
		self.rankingWindow = None
		self.accumulateHelpButton = None
		self.goldIconPick = None
		self.thinToolTip = None

		self.revealGlow = None
		self.claimGlow = None
		self.resetGlow = None
		self.turGlow = None

		self.goldCount = 0
		self.roundCount = 0
		self.virtualKeyCount = 0
		self.claimCount = 0
		self.rewardListType = REWARD_LIST_TYPE_NORMAL
		self.isRewardRevealed = False
		self.canGetReward = False
		self.canGetAccumulatedReward = False
		self.claimedMask = 0
		self.slotData = []
		self.isRequestInfo = False

		self.flashCounter = 0
		self.flashOn = False
		self._lastAccumulatedListData = None

	def BindInterface(self, interface):
		self.interface = interface

	def BindTooltip(self, tooltip):
		self.tooltipItem = tooltip

	def Destroy(self):
		self.__Initialize()
		self.ClearDictionary()

	def Open(self):
		treasureHunt.ReloadRewardTable()
		self.__LoadWindow()
		self.Show()
		self.SetTop()
		net.SendTreasureHuntRequestInfo()
		self.isRequestInfo = True

	def Close(self):
		self.__HideThinToolTip()
		self.__ClosePopup()
		if self.accumulatedWindow:
			self.accumulatedWindow.Close()
		self.Hide()

	def IsOpened(self):
		return self.IsShow()

	def OnPressEscapeKey(self):
		self.Close()
		return True

	def __PlaceSideWindowAtAnchor(self, sideWindow, anchorX, anchorY, anchorW):
		if not sideWindow or not sideWindow.IsShow():
			return

		sideW = sideWindow.GetWidth()
		sideH = sideWindow.GetHeight()
		if sideW <= 0:
			sideW = MAIN_EVENT_WINDOW_WIDTH
		if sideH <= 0:
			sideH = MAIN_EVENT_WINDOW_HEIGHT
		if anchorW <= 0:
			anchorW = MAIN_EVENT_WINDOW_WIDTH

		screenW = wndMgr.GetScreenWidth()
		screenH = wndMgr.GetScreenHeight()

		x = anchorX + anchorW + SIDE_PANEL_GAP
		y = anchorY

		if x + sideW > screenW:
			x = anchorX - sideW - SIDE_PANEL_GAP
		if x < 0:
			x = 0
		if y + sideH > screenH:
			y = max(0, screenH - sideH)

		sideWindow.SetPosition(x, y)

	def _RefreshSideWindowPositions(self):
		try:
			anchorX, anchorY = self.GetGlobalPosition()
		except:
			return

		anchorW = self.GetWidth()
		if anchorW <= 0:
			anchorW = MAIN_EVENT_WINDOW_WIDTH

		# Ana panel -> Tur odulleri -> Siralama (yan yana zincir; ust uste binmez)
		if self.accumulatedWindow and self.accumulatedWindow.IsOpened():
			self.__PlaceSideWindowAtAnchor(
				self.accumulatedWindow, anchorX, anchorY, anchorW)
			anchorX, anchorY = self.accumulatedWindow.GetGlobalPosition()
			anchorW = self.accumulatedWindow.GetWidth()
			if anchorW <= 0:
				anchorW = MAIN_EVENT_WINDOW_WIDTH

		if self.rankingWindow and self.rankingWindow.IsShow():
			self.__PlaceSideWindowAtAnchor(
				self.rankingWindow, anchorX, anchorY, anchorW)

	def __CreateGoldIconTooltipPick(self):
		# gold_icon_bg sits under gold_count_bg in script z-order and ImageBox
		# only picks opaque pixels; a pick-always hover window restores tooltips.
		try:
			pick = ui.Window()
			pick.SetParent(self.board if self.board else self)
			pick.SetPosition(GOLD_TOOLTIP_PICK_X, GOLD_TOOLTIP_PICK_Y)
			pick.SetSize(GOLD_TOOLTIP_PICK_W, GOLD_TOOLTIP_PICK_H)
			pick.SetPickAlways()
			pick.AddFlag("float")
			self.__BindThinToolTipHover(pick, self.__OverInGoldIcon)
			pick.Show()
			pick.SetTop()
			return pick
		except:
			return None

	def __CreateGlow(self, imageName, x, y):
		# Parent the glow to the same board as the buttons (sibling) and flag it
		# not_pick, so the pulsing image never intercepts a click - the button
		# right under it always receives the press.
		try:
			glow = ui.ImageBox()
			glow.SetParent(self.board if self.board else self)
			glow.AddFlag("not_pick")
			glow.LoadImage(imageName)
			glow.SetPosition(x, y)
			glow.Hide()
			return glow
		except:
			return None

	def __SetGlow(self, glow, visible):
		if not glow:
			return
		if visible:
			glow.Show()
		else:
			glow.Hide()

	def __HideThinToolTip(self):
		if self.thinToolTip:
			self.thinToolTip.HideToolTip()
			self.thinToolTip = None

	def __ShowThinToolTip(self, lines, useTitleFirstLine=False):
		self.__HideThinToolTip()
		if not lines:
			return

		tooltip = uiToolTip.ToolTip()
		for index, line in enumerate(lines):
			if not line:
				continue
			if useTitleFirstLine and index == 0 and len(lines) > 1:
				tooltip.AutoAppendTextLine(line, uiToolTip.ToolTip.TITLE_COLOR)
			else:
				tooltip.AutoAppendTextLine(line)
		tooltip.AlignTextLineHorizonalCenter()
		tooltip.ShowToolTip()
		self.thinToolTip = tooltip

	def __BindThinToolTipHover(self, widget, overInEvent):
		if not widget:
			return
		if hasattr(widget, "SetOverEvent"):
			widget.SetOverEvent(ui.__mem_func__(overInEvent))
			widget.SetOverOutEvent(ui.__mem_func__(self.__HideThinToolTip))
		else:
			widget.OnMouseOverIn = ui.__mem_func__(overInEvent)
			widget.OnMouseOverOut = ui.__mem_func__(self.__HideThinToolTip)

	def __OverInGoldIcon(self):
		self.__ShowThinToolTip((
			localeInfo.TREASURE_HUNT_EVENT_GOLD_ICON_TOOLTIP_1,
			localeInfo.TREASURE_HUNT_EVENT_GOLD_ICON_TOOLTIP_2 % GOLD_MAX,
		))

	def __OverInRewardSetButton(self):
		self.__ShowThinToolTip((
			localeInfo.TREASURE_HUNT_EVENT_SET_REWARD_BUTTON_TOOLTIP_1,
			localeInfo.TREASURE_HUNT_EVENT_SET_REWARD_BUTTON_TOOLTIP_2 % NEED_GOLD_FOR_SET_REWARD,
		), useTitleFirstLine=True)

	def __OverInAccumulateHelpButton(self):
		self.__ShowThinToolTip((
			localeInfo.TREASURE_HUNT_EVENT_ACCUMULATE_COUNT_TOOLTIP,
		))

	def __OverInAccumulateRewardListButton(self):
		self.__ShowThinToolTip((
			localeInfo.TREASURE_HUNT_EVENT_SHOW_ACCUMULATE_REWARD_BUTTON_TOOLTIP,
		))

	def __OverInRewardButton(self):
		self.__ShowThinToolTip((
			localeInfo.TREASURE_HUNT_EVENT_REWARD_BUTTON_TOOLTIP_1,
			localeInfo.TREASURE_HUNT_EVENT_REWARD_BUTTON_TOOLTIP_2,
		), useTitleFirstLine=True)

	def __OverInResetButton(self):
		self.__ShowThinToolTip((
			localeInfo.TREASURE_HUNT_EVENT_RESET_BUTTON_TOOLTIP,
		))

	def __OverInRankingButton(self):
		self.__ShowThinToolTip((
			localeInfo.TREASURE_HUNT_EVENT_ACCUMULATE_COUNT_RANKING_BUTTON,
		))

	def OnUpdate(self):
		# Pulse the glow overlays of whichever actions are currently available.
		# The buttons themselves are always shown and clickable underneath, so
		# the flash never blocks a click. One timer drives all glows in sync.
		if not self.isLoaded:
			return

		if self.thinToolTip and self.thinToolTip.IsShow():
			self.thinToolTip.OnUpdate()

		self.flashCounter += 1
		if self.flashCounter < FLASH_PERIOD:
			return
		self.flashCounter = 0
		self.flashOn = not self.flashOn

		on = self.flashOn
		# Reveal flashes while it can be used. Claim flashes only while the
		# first (free) reward is still available (claimCount == 0). Tur + reset
		# flash once the round is complete (9 taken).
		self.__SetGlow(self.revealGlow, on and self.CanReveal())
		self.__SetGlow(self.claimGlow, on and self.isRewardRevealed and self.canGetReward and self.claimCount == 0)
		self.__SetGlow(self.turGlow, on and self.canGetAccumulatedReward)
		self.__SetGlow(self.resetGlow, on and self.CanReset())

	def __LoadWindow(self):
		if self.isLoaded:
			return

		try:
			pyLoader = ui.PythonScriptLoader()
			pyLoader.LoadScriptFile(self, "uiscript/treasurehuntwindow.py")
		except:
			import exception
			exception.Abort("TreasureHuntWindow.__LoadWindow")

		try:
			self.board = self.GetChild("board")
			self.board.SetCloseEvent(ui.__mem_func__(self.Close))

			self.rewardSlot = self.GetChild("reward_slot")
			self.rewardSlot.SetOverInItemEvent(ui.__mem_func__(self.__OnOverInItem))
			self.rewardSlot.SetOverOutItemEvent(ui.__mem_func__(self.__OnOverOutItem))
			# No SetSlotBaseImage: the reward_slot.sub grid art already provides the
			# dark slot wells + tier-coloured borders. Adding slot_base.sub would
			# overlay a reddish Public.dds octagon (the unwanted "red" look).

			self.goldCountText = self.GetChild("gold_count_text")
			self.accumulateCountText = self.GetChild("accumulate_count_text")
			self.keyCountText = self.GetChild("key_count_text")

			self.rewardButton = self.GetChild("reward_button")
			self.rewardOffButton = self.GetChild("reward_off_button")
			self.rewardSetButton = self.GetChild("reward_set_button")
			self.rewardSetOffButton = self.GetChild("reward_set_button_off")
			self.resetButton = self.GetChild("reset_button")
			self.resetOffButton = self.GetChild("reset_off_button")
			self.accumulateRewardListButton = self.GetChild("accumulate_reward_list_button")
			self.rankingButton = self.GetChild("ranking_button")

			# The action buttons stay always-visible and clickable; their click
			# handlers validate against server state. The *_off buttons are unused
			# now (hidden in __RefreshButtons); the flash is a glow image overlay.
			self.rewardButton.SetEvent(ui.__mem_func__(self.__ClickRewardButton))
			self.rewardSetButton.SetEvent(ui.__mem_func__(self.__ClickRewardSettingButton))
			self.resetButton.SetEvent(ui.__mem_func__(self.__ClickRewardResetButton))
			self.accumulateRewardListButton.SetEvent(ui.__mem_func__(self.__ClickAccumulatedRewardButton))
			self.rankingButton.SetEvent(ui.__mem_func__(self.__ClickRankingButton))

			# Glow overlays (non-pickable images over the buttons). Positions
			# match the button coordinates in uiscript/treasurehuntwindow.py.
			self.revealGlow = self.__CreateGlow(GLOW_REVEAL_IMAGE, 208, 97)
			self.claimGlow = self.__CreateGlow(GLOW_CLAIM_IMAGE, 12, 238)
			self.resetGlow = self.__CreateGlow(GLOW_RESET_IMAGE, 151, 239)
			self.turGlow = self.__CreateGlow(GLOW_TUR_IMAGE, 208, 197)

			self.goldIconPick = self.__CreateGoldIconTooltipPick()
			self.__BindThinToolTipHover(self.rewardSetButton, self.__OverInRewardSetButton)
			self.__BindThinToolTipHover(self.rewardButton, self.__OverInRewardButton)
			self.__BindThinToolTipHover(self.resetButton, self.__OverInResetButton)
			self.__BindThinToolTipHover(self.accumulateRewardListButton, self.__OverInAccumulateRewardListButton)
			self.__BindThinToolTipHover(self.rankingButton, self.__OverInRankingButton)

			try:
				self.accumulateHelpButton = self.GetChild("accumulate_count_help_button")
				self.accumulateHelpButton.SetEvent(ui.__mem_func__(self.__ClickAccumulateHelp))
				self.__BindThinToolTipHover(self.accumulateHelpButton, self.__OverInAccumulateHelpButton)
			except:
				self.accumulateHelpButton = None

			self.__RefreshAll()
			self.isLoaded = 1
		except:
			import exception
			exception.Abort("TreasureHuntWindow.__LoadWindow.Bind")

	def __ClosePopup(self):
		if self.resetPopup:
			self.resetPopup.Close()
			self.resetPopup = None

	def __ClickRewardSettingButton(self):
		net.SendTreasureHuntRewardSetting()

	def __ClickRewardResetButton(self):
		if self.resetPopup:
			return

		popup = uiCommon.QuestionDialog2()
		popup.SetText1(localeInfo.TREASURE_HUNT_EVENT_REWARD_RESET_POPUP_1)
		popup.SetText2(localeInfo.TREASURE_HUNT_EVENT_REWARD_RESET_POPUP_2)
		popup.SetAcceptEvent(ui.__mem_func__(self.__ConfirmRewardReset))
		popup.SetCancelEvent(ui.__mem_func__(self.__ClosePopup))
		popup.Open()
		self.resetPopup = popup

	def __ConfirmRewardReset(self):
		self.__ClosePopup()
		self.claimedMask = 0
		self.claimCount = 0
		self.isRewardRevealed = False
		self.canGetReward = False
		self.canGetAccumulatedReward = False
		self.slotData = []
		self.__ResetRewardListDisplay()
		self.__RefreshAll()
		net.SendTreasureHuntRewardReset()

	def __ClickRewardButton(self):
		if not self.canGetReward:
			return
		net.SendTreasureHuntClaim()

	def __ClickAccumulatedRewardButton(self):
		if not self.accumulatedWindow:
			self.accumulatedWindow = AccumulatedRewardListWindow()
			self.accumulatedWindow.BindTooltip(self.tooltipItem)
		if self.accumulatedWindow.IsOpened():
			self.accumulatedWindow.Close()
			return
		self.accumulatedWindow.Open()
		self.__ApplyAccumulatedListToWindow(forceMainSync=True)
		self._RefreshSideWindowPositions()

	def __ResolveAccumulatedCanClaim(self, serverCanClaim):
		if serverCanClaim:
			return 1
		if (self.canGetAccumulatedReward
				and self.isRewardRevealed
				and self.claimCount >= GET_MAX_REWARD_COUNT):
			return 1
		return 0

	def __ApplyAccumulatedListToWindow(self, data=None, forceMainSync=False):
		if data is None:
			data = self._lastAccumulatedListData
		if not data or len(data) < 3:
			if forceMainSync and self.accumulatedWindow:
				self.accumulatedWindow.SyncFromMainWindow(
					self.canGetAccumulatedReward,
					self.claimCount)
			return
		if not self.accumulatedWindow:
			return
		currentRound, canClaim, roundList = data[0], data[1], data[2]
		canClaim = self.__ResolveAccumulatedCanClaim(int(canClaim))
		self.accumulatedWindow.SetData(
			int(currentRound), canClaim, roundList)

	def __ClickRankingButton(self):
		if not self.rankingWindow:
			self.rankingWindow = AccumultedCountRankingWindow()
		if self.rankingWindow.IsShow():
			self.rankingWindow.Close()
			return
		self.rankingWindow.Open()
		self._RefreshSideWindowPositions()
		net.SendTreasureHuntRequestRanking()

	def __ClickAccumulateHelp(self):
		self.__ClickAccumulatedRewardButton()

	def __GetSlotItemInfo(self, slotIndex):
		if slotIndex < 0 or slotIndex >= REWARD_LIST_COUNT:
			return (0, 0, False, False)

		if not self.isRewardRevealed:
			return (0, 0, False, False)

		vnum = 0
		count = 0
		enabled = treasureHunt.IsRewardListEnableSlot(self.rewardListType, slotIndex)

		if slotIndex < len(self.slotData):
			entry = self.slotData[slotIndex]
			if len(entry) > 0:
				vnum = int(entry[0])
			if len(entry) > 1:
				count = int(entry[1])
			if len(entry) > 3:
				enabled = (int(entry[3]) == 1)

		if not vnum:
			vnum = treasureHunt.GetRewardVnum(slotIndex)
		if not count:
			count = treasureHunt.GetRewardCount(slotIndex)

		if not vnum:
			return (0, 0, False, False)

		claimed = self.__IsSlotClaimed(slotIndex)
		return (vnum, count, claimed, enabled)

	def __OnOverInItem(self, slotIndex):
		if not self.tooltipItem:
			return
		vnum, count, claimed, enabled = self.__GetSlotItemInfo(slotIndex)
		if not vnum:
			return
		self.tooltipItem.SetItemToolTip(vnum)
		self.tooltipItem.ShowToolTip()

	def __OnOverOutItem(self):
		if self.tooltipItem:
			self.tooltipItem.HideToolTip()

	def ProcessPacket(self, packetType, data):
		if packetType == GC_UI_INFO:
			self.__ApplyUIInfo(data)
		elif packetType == GC_GET_REWARD_SUCCESS:
			self.__ApplyClaimSuccess(data)
		elif packetType == GC_OPEN_ACCUMULATED_REWARD_LIST:
			self.__ApplyAccumulatedList(data)
		elif packetType in (GC_REWARD_SETTING_SUCCESS, GC_RESET_REWARD_LIST_SUCCESS):
			net.SendTreasureHuntRequestInfo()

	def __ApplyAccumulatedList(self, data):
		if not data or len(data) < 3:
			return
		self._lastAccumulatedListData = data
		self.__ApplyAccumulatedListToWindow(data)

	def __ApplyUIInfo(self, data):
		if not data or len(data) < 11:
			return

		self.isRequestInfo = False
		eventEnabled = (data[0] == 1)
		constInfo.IS_ENABLE_TREASURE_HUNT_EVENT = eventEnabled

		if not eventEnabled:
			self.__ResetEventState()
			self.Close()
			return

		prevRevealed = self.isRewardRevealed
		prevClaimedMask = self.claimedMask

		self.goldCount = int(data[1])
		self.roundCount = int(data[2])
		self.virtualKeyCount = int(data[3])
		self.claimCount = int(data[4])
		self.rewardListType = int(data[5])
		self.isRewardRevealed = (data[6] == 1)
		self.canGetReward = (data[7] == 1)
		self.canGetAccumulatedReward = (data[8] == 1)
		self.claimedMask = int(data[9])
		self.slotData = data[10] if len(data) > 10 else []
		self.__SyncSlotDataClaimedFlags()

		if (prevRevealed and not self.isRewardRevealed) or (prevClaimedMask and self.claimedMask == 0):
			self.__ResetRewardListDisplay()

		if self.rankingWindow:
			self.rankingWindow.SetAccumulatedCount(self.__GetDisplayRoundCount())
		self.__RefreshAll()
		if self.accumulatedWindow and self.accumulatedWindow.IsOpened():
			self.accumulatedWindow.SyncFromMainWindow(
				self.canGetAccumulatedReward,
				self.claimCount)
			net.SendTreasureHuntRequestAccumulatedInfo()

	def __ResetEventState(self):
		self.goldCount = 0
		self.roundCount = 0
		self.virtualKeyCount = 0
		self.claimCount = 0
		self.rewardListType = REWARD_LIST_TYPE_NORMAL
		self.isRewardRevealed = False
		self.canGetReward = False
		self.canGetAccumulatedReward = False
		self.claimedMask = 0
		self.slotData = []
		self.isRequestInfo = False
		self.flashCounter = 0
		self.flashOn = False
		if self.accumulatedWindow:
			self.accumulatedWindow.Close()
		self.__RefreshAll()

	def __ApplyClaimSuccess(self, data):
		if not data or len(data) < 4:
			return
		slotIndex, vnum, count, keyCount = data
		slotIndex = int(slotIndex)
		self.virtualKeyCount = int(keyCount)
		if slotIndex >= 0:
			self.claimedMask |= (1 << slotIndex)
		self.__SyncSlotDataClaimedFlags()
		net.SendTreasureHuntRequestInfo()

	def __RefreshAll(self):
		self.__RefreshCounters()
		self.__RefreshRewardGrid()
		self.__RefreshButtons()

	def __GetDisplayRoundCount(self):
		# dwRound = toplam tamamlanan tur (sinirsiz, etkinlik boyunca).
		return max(0, int(self.roundCount))

	def __RefreshCounters(self):
		if self.goldCountText:
			self.goldCountText.SetText(str(self.goldCount))
		if self.accumulateCountText:
			self.accumulateCountText.SetText(str(self.__GetDisplayRoundCount()))
		if self.keyCountText:
			self.keyCountText.SetText(str(self.virtualKeyCount))

	def __IsSlotClaimed(self, slotIndex):
		if slotIndex < 0 or slotIndex >= REWARD_LIST_COUNT:
			return False
		if not self.isRewardRevealed:
			return False
		return (self.claimedMask & (1 << slotIndex)) != 0

	def __NeutralizeSlotCover(self, slotIndex):
		# Legacy SetCoverButton checks are force-rendered by the slot window even
		# after ClearSlot; blank the cover so SetItemSlot cannot revive the tick.
		if not self.rewardSlot:
			return
		try:
			self.rewardSlot.SetCoverButton(
				slotIndex,
				SLOT_COVER_TRANSPARENT, SLOT_COVER_TRANSPARENT, SLOT_COVER_TRANSPARENT,
				SLOT_COVER_TRANSPARENT, False, False)
		except:
			pass
		self.rewardSlot.SetAlwaysRenderCoverButton(slotIndex, False)
		self.rewardSlot.DisableCoverButton(slotIndex)

	def __ClearSlotClaimOverlay(self, slotIndex):
		if not self.rewardSlot:
			return
		self.rewardSlot.ClearSlot(slotIndex)
		self.__NeutralizeSlotCover(slotIndex)

	def __SyncSlotDataClaimedFlags(self):
		synced = []
		for i in xrange(REWARD_LIST_COUNT):
			if i < len(self.slotData):
				entry = self.slotData[i]
				vnum = int(entry[0]) if len(entry) > 0 else 0
				count = int(entry[1]) if len(entry) > 1 else 0
				enabled = int(entry[3]) if len(entry) > 3 else 1
			else:
				vnum, count, enabled = 0, 0, 1
			claimed = 1 if self.__IsSlotClaimed(i) else 0
			synced.append((vnum, count, claimed, enabled))
		self.slotData = synced

	def __ResetRewardListDisplay(self):
		# Drop stale check overlays; counters come from the latest server packet.
		self.__SyncSlotDataClaimedFlags()
		if not self.rewardSlot:
			return
		for i in xrange(REWARD_LIST_COUNT):
			self.__ClearSlotClaimOverlay(i)

	def __RefreshRewardGrid(self):
		if not self.rewardSlot:
			return

		# GF: all 25 rewards stay visible after reveal. Current-tier slots are
		# bright; higher-tier (locked) slots use a dim diffuse colour only.
		for i in xrange(REWARD_LIST_COUNT):
			self.__ClearSlotClaimOverlay(i)
			self.rewardSlot.EnableSlot(i)

			if not self.isRewardRevealed:
				continue

			vnum, count, claimed, enabled = self.__GetSlotItemInfo(i)
			if not vnum:
				continue

			if not enabled:
				self.rewardSlot.SetItemSlot(i, vnum, count, LOCKED_SLOT_DIFFUSE)
			else:
				self.rewardSlot.SetItemSlot(i, vnum, count)

			if claimed:
				self.__MarkSlotClaimed(i)
			else:
				# SetItemSlot re-shows any existing cover button in C++; strip it.
				self.__NeutralizeSlotCover(i)

		self.rewardSlot.RefreshSlot()

	def __MarkSlotClaimed(self, slotIndex):
		self.rewardSlot.SetCoverButton(
			slotIndex,
			SLOT_COVER_TRANSPARENT, SLOT_COVER_TRANSPARENT, SLOT_COVER_TRANSPARENT,
			GET_REWARD_CHECK_IMAGE, False, False)
		self.rewardSlot.SetAlwaysRenderCoverButton(slotIndex, True)
		self.rewardSlot.DisableCoverButton(slotIndex)

	def __SetButtonPair(self, onButton, offButton, active):
		if onButton and offButton:
			if active:
				onButton.Show()
				offButton.Hide()
			else:
				onButton.Hide()
				offButton.Show()

	def CanReveal(self):
		# Reveal (doblon) button is usable only before the rewards are shown.
		return (not self.isRewardRevealed) and (self.goldCount >= NEED_GOLD_FOR_SET_REWARD)

	def CanReset(self):
		if not self.isRewardRevealed:
			return False
		if self.claimCount <= 0 and self.claimedMask == 0:
			return False
		if self.canGetAccumulatedReward:
			return False
		return self.goldCount >= NEED_GOLD_FOR_SET_REWARD

	def __RefreshButtons(self):
		# Active button shown when usable; otherwise the sunken/disabled *_off
		# frame (ice gomulu). The pulsing highlight is a glow overlay driven by
		# OnUpdate; reset glows here so a stale one never sticks.
		# Reveal/doblon: usable only before reveal AND with enough doblon.
		self.__SetButtonPair(self.rewardSetButton, self.rewardSetOffButton, self.CanReveal())

		# Claim: usable after reveal while a reward is claimable (server keeps
		# canGetReward=0 once 9 are taken -> claim shows sunken/disabled).
		self.__SetButtonPair(self.rewardButton, self.rewardOffButton,
			self.isRewardRevealed and self.canGetReward)

		# Reset: at least one reward taken, tur reward not pending, 90 doblon.
		self.__SetButtonPair(self.resetButton, self.resetOffButton, self.CanReset())

		# Tur button has no off frame; keep it visible.
		if self.accumulateRewardListButton:
			self.accumulateRewardListButton.Show()

		for glow in (self.revealGlow, self.claimGlow, self.turGlow, self.resetGlow):
			if glow:
				glow.Hide()
		self.flashOn = False
		self.flashCounter = 0

ACC_REWARD_LIST_ROOT = "d:/ymir work/ui/game/treasure_hunt/event/reward_list/"
ACC_CLAIM_GLOW_IMAGE = ACC_REWARD_LIST_ROOT + "reward_on_btn_over.sub"
# 4 gorunur satir = 2 [ENTER] cumlesi (resmi: dar sarim, sag ok alani bos).
ACCUMULATED_DESC_VISIBLE_LINE_COUNT = 4
ACCUMULATED_DESC_TOP_OFFSET = 35
ACCUMULATED_DESC_BOTTOM_Y = 133
ACCUMULATED_DESC_EVENT_X_OFFSET = 7
ACCUMULATED_DESC_TEXT_RIGHT_MARGIN = 8
# Resmi satir kirilimi: "Listelenen odullerden birini alir" / "sin." (~33 karakter).
ACCUMULATED_DESC_RESTRICTED_COUNT = 33


def _OpenTreasureHuntDescTextFile(path):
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


def _ReadTreasureHuntDescScript(handle):
	try:
		lineCount = app.GetTextFileLineCount(handle)
		if lineCount <= 0:
			return ""
		lines = []
		for lineIndex in xrange(lineCount):
			lines.append(app.GetTextFileLine(handle, lineIndex))
		return "\n".join(lines)
	except:
		return ""


def _NormalizeTreasureHuntDescScript(script):
	# Orijinal dosyada son satir bazen [ENTER] siz; event son cumleyi atlar.
	# Dosyaya dokunmadan pack icinden okunan metni duzeltir.
	if not script:
		return script
	lines = script.split("\n")
	while lines and not lines[-1].strip():
		lines.pop()
	if not lines:
		return script
	last = lines[-1].rstrip("\r")
	stripped = last.strip()
	if stripped and not stripped.endswith("[ENTER]"):
		lines[-1] = last.rstrip() + "[ENTER]"
	return "\n".join(lines)


def _GetTreasureHuntDescPathCandidates():
	candidates = []
	try:
		descPath = getattr(uiScriptLocale, "TREASURE_HUNT_DESC_FILE", "")
		if descPath:
			candidates.append(descPath.replace("\\", "/"))
	except:
		pass
	try:
		localePath = app.GetLocalePath()
		if localePath:
			localePath = localePath.replace("\\", "/")
			lang = localePath.split("/")[-1]
			candidates.append("%s/treasure_hunt_desc.txt" % localePath)
			candidates.append("locale/%s/treasure_hunt_desc.txt" % lang)
			candidates.append("locale/locale/%s/treasure_hunt_desc.txt" % lang)
	except:
		pass
	candidates.extend((
		"locale/tr/treasure_hunt_desc.txt",
		"locale/locale/tr/treasure_hunt_desc.txt",
	))
	seen = set()
	ordered = []
	for path in candidates:
		if path and path not in seen:
			seen.add(path)
			ordered.append(path)
	return ordered


def _RegisterTreasureHuntDescEventSet():
	import dbg
	for path in _GetTreasureHuntDescPathCandidates():
		script = ""
		handle = _OpenTreasureHuntDescTextFile(path)
		if handle:
			script = _NormalizeTreasureHuntDescScript(
				_ReadTreasureHuntDescScript(handle))
		if script:
			try:
				descIndex = event.RegisterEventSetFromString(script)
				if descIndex >= 0:
					return descIndex, path
			except:
				pass
		try:
			descIndex = event.RegisterEventSet(path)
			if descIndex >= 0:
				return descIndex, path
		except:
			pass
	dbg.TraceError(
		"AccumulatedRewardListWindow: treasure_hunt_desc.txt not in pack (%s)" % (
			", ".join(_GetTreasureHuntDescPathCandidates()),))
	return -1, ""


class AccumulatedRewardListWindow(ui.ScriptWindow):
	class DescriptionBox(ui.Window):
		def __init__(self):
			ui.Window.__init__(self)
			self.descIndex = -1
			self.AddFlag("not_pick")

		def __del__(self):
			ui.Window.__del__(self)

		def SetIndex(self, index):
			self.descIndex = index

		def OnRender(self):
			if self.descIndex >= 0:
				event.RenderEventSet(self.descIndex)

	def __init__(self):
		ui.ScriptWindow.__init__(self)
		self.isLoaded = 0
		self.tooltipItem = None
		self.__Initialize()

	def __del__(self):
		ui.ScriptWindow.__del__(self)

	def __Initialize(self):
		self.board = None
		self.rewardSlot = None
		self.countText = None
		self.prevButton = None
		self.nextButton = None
		self.rewardButton = None
		self.rewardOffButton = None
		self.descBoard = None
		self.descriptionBox = None
		self.descIndex = -1
		self.descPrevButton = None
		self.descNextButton = None
		self.descY = ACCUMULATED_DESC_TOP_OFFSET
		self.descTextWidth = 0
		self.descRestrictedCount = ACCUMULATED_DESC_RESTRICTED_COUNT
		self.thinToolTip = None

		self.currentRound = 0
		self.viewRound = 0
		self.maxRound = 0
		self.canClaim = False
		self.canClaimNow = False
		self.roundList = []
		self.rewardData = []
		self.completedRound = 0

		self.rewardGlow = None
		self.flashCounter = 0
		self.flashOn = False

	def BindTooltip(self, tooltip):
		self.tooltipItem = tooltip

	def Destroy(self):
		self.__Initialize()
		self.ClearDictionary()

	def Open(self):
		self.__LoadWindow()
		if not self.isLoaded:
			return
		self.Show()
		self.SetTop()
		self.__SetupDescription()
		net.SendTreasureHuntRequestAccumulatedInfo()

	def Close(self):
		self.__HideAllToolTips()
		if self.descIndex >= 0:
			event.ClearEventSet(self.descIndex)
			self.descIndex = -1
		if self.descriptionBox:
			self.descriptionBox.Hide()
		self.Hide()

	def IsOpened(self):
		return self.IsShow()

	def OnPressEscapeKey(self):
		self.Close()
		return True

	def __LoadWindow(self):
		if self.isLoaded:
			return
		# Graceful load: if the reward_list assets are not packed yet, do not
		# Abort the whole client - just log and leave the window unloaded.
		try:
			pyLoader = ui.PythonScriptLoader()
			pyLoader.LoadScriptFile(self, "uiscript/treasurehuntrewardlistwindow.py")
		except:
			import dbg
			dbg.TraceError("AccumulatedRewardListWindow.__LoadWindow failed")
			return

		try:
			self.board = self.GetChild("board")
			self.board.SetCloseEvent(ui.__mem_func__(self.Close))

			self.rewardSlot = self.GetChild("reward_slots")
			self.rewardSlot.SetOverInItemEvent(ui.__mem_func__(self.__OnOverInItem))
			self.rewardSlot.SetOverOutItemEvent(ui.__mem_func__(self.__OnOverOutItem))

			self.countText = self.GetChild("accumulate_count_text")
			self.prevButton = self.GetChild("accumulate_prev_bt")
			self.nextButton = self.GetChild("accumulate_next_bt")
			self.rewardButton = self.GetChild("accumulate_reward_bt")
			self.rewardOffButton = self.GetChild("accumulate_reward_off_bt")

			self.prevButton.SetEvent(ui.__mem_func__(self.__ClickPrev))
			self.nextButton.SetEvent(ui.__mem_func__(self.__ClickNext))
			self.rewardButton.SetEvent(ui.__mem_func__(self.__ClickClaim))

			self.descBoard = self.GetChild("desc_background_window")
			self.descriptionBox = self.DescriptionBox()
			# Parent to board and draw last; nested outline children render
			# before later board widgets and would hide event text.
			self.descriptionBox.SetParent(self.board)
			self.descriptionBox.Show()

			self.descPrevButton = self.GetChild("desc_prev_bt")
			self.descNextButton = self.GetChild("desc_next_bt")
			self.descPrevButton.SetEvent(ui.__mem_func__(self.__ClickDescPrev))
			self.descNextButton.SetEvent(ui.__mem_func__(self.__ClickDescNext))
			self.__ApplyDescriptionLayout()

			self.__BindThinToolTipHover(self.rewardButton, self.__OverInGetRewardButton)
			self.__BindThinToolTipHover(self.rewardOffButton, self.__OverInGetRewardButton)

			try:
				self.rewardGlow = ui.ImageBox()
				self.rewardGlow.SetParent(self.board)
				self.rewardGlow.AddFlag("not_pick")
				self.rewardGlow.LoadImage(ACC_CLAIM_GLOW_IMAGE)
				self.rewardGlow.SetPosition(19, 135)
				self.rewardGlow.Hide()
			except:
				self.rewardGlow = None

			if self.rewardButton:
				self.rewardButton.SetTop()
			if self.rewardOffButton:
				self.rewardOffButton.SetTop()

			self.isLoaded = 1
		except:
			import dbg
			dbg.TraceError("AccumulatedRewardListWindow.__LoadWindow.Bind failed")
			return

	def SyncFromMainWindow(self, canGetAccumulated, claimCount):
		if canGetAccumulated and claimCount >= GET_MAX_REWARD_COUNT:
			self.canClaim = True
		elif claimCount < GET_MAX_REWARD_COUNT:
			self.canClaim = False
		if self.isLoaded:
			self.__Refresh()

	def __RecalcMaxRound(self):
		configuredMaxRound = 0
		for r in xrange(min(len(self.roundList), MAX_ROUND_INDEX + 1)):
			info = self.roundList[r]
			if len(info) >= 2 and len(info[1]) > 0:
				configuredMaxRound = r
		self.maxRound = min(configuredMaxRound, MAX_ROUND_INDEX)

	def __ApplyDescriptionLayout(self):
		if not self.descBoard or not self.descriptionBox:
			return
		(dbx, dby) = self.descBoard.GetLocalPosition()
		padX = ACCUMULATED_DESC_EVENT_X_OFFSET
		textX = dbx + padX
		textY = dby + ACCUMULATED_DESC_TOP_OFFSET
		descPrevX = 158
		if self.descPrevButton:
			descPrevX = self.descPrevButton.GetLocalPosition()[0]
		textW = max(
			80, descPrevX - textX - ACCUMULATED_DESC_TEXT_RIGHT_MARGIN)
		textH = max(40, ACCUMULATED_DESC_BOTTOM_Y - textY)
		self.descriptionBox.SetPosition(textX, textY)
		self.descriptionBox.SetSize(textW, textH)
		self.descTextWidth = textW
		self.descRestrictedCount = ACCUMULATED_DESC_RESTRICTED_COUNT
		self.descY = ACCUMULATED_DESC_TOP_OFFSET

	def __RefreshDescEventPosition(self):
		if self.descIndex < 0 or not self.descriptionBox or not self.descBoard:
			return
		(xposEventSet, yposEventSet) = self.descBoard.GetGlobalPosition()
		event.UpdateEventSet(
			self.descIndex,
			xposEventSet + ACCUMULATED_DESC_EVENT_X_OFFSET,
			-(yposEventSet + self.descY))
		self.descriptionBox.SetIndex(self.descIndex)
		self.descriptionBox.SetTop()

	def __SetupDescription(self):
		import dbg
		if self.descIndex >= 0:
			event.ClearEventSet(self.descIndex)
			self.descIndex = -1

		loadedPath = ""
		self.descIndex, loadedPath = _RegisterTreasureHuntDescEventSet()
		if self.descIndex < 0:
			if self.descPrevButton:
				self.descPrevButton.Hide()
			if self.descNextButton:
				self.descNextButton.Hide()
			return

		try:
			self.__ApplyDescriptionLayout()
			event.SetFontColor(self.descIndex, 0.7843, 0.7843, 0.7843)
			event.SetVisibleLineCount(
				self.descIndex, ACCUMULATED_DESC_VISIBLE_LINE_COUNT)
			descWidth = self.descTextWidth
			if descWidth <= 0:
				descWidth = max(80, self.descBoard.GetWidth() - 90)
			restrictedCount = self.descRestrictedCount
			if restrictedCount <= 0:
				restrictedCount = ACCUMULATED_DESC_RESTRICTED_COUNT
			if localeInfo.IsARABIC():
				event.SetEventSetWidth(
					self.descIndex, self.descBoard.GetWidth() - 20)
			else:
				event.SetEventSetWidth(self.descIndex, descWidth)
			event.SetRestrictedCount(self.descIndex, restrictedCount)
			if hasattr(event, "AllProcessEventSet"):
				event.AllProcessEventSet(self.descIndex)
			else:
				event.Skip(self.descIndex)

			if self.descriptionBox:
				self.descriptionBox.SetIndex(self.descIndex)
				self.descriptionBox.Show()

			event.SetVisibleStartLine(self.descIndex, 0)
			self.__RefreshDescEventPosition()

			totalLine = self.__GetDescTotalLineCount()
			if ACCUMULATED_DESC_VISIBLE_LINE_COUNT >= totalLine:
				if self.descPrevButton:
					self.descPrevButton.Hide()
				if self.descNextButton:
					self.descNextButton.Hide()
			else:
				if self.descPrevButton:
					self.descPrevButton.Show()
				if self.descNextButton:
					self.descNextButton.Show()
		except:
			dbg.TraceError(
				"AccumulatedRewardListWindow.__SetupDescription failed path=%s" % (
					loadedPath,))
			self.descIndex = -1
			if self.descPrevButton:
				self.descPrevButton.Hide()
			if self.descNextButton:
				self.descNextButton.Hide()

	def __HideThinToolTip(self):
		if self.thinToolTip:
			self.thinToolTip.HideToolTip()
			self.thinToolTip = None

	def __HideAllToolTips(self):
		self.__HideThinToolTip()
		if self.tooltipItem:
			self.tooltipItem.HideToolTip()

	def __ShowThinToolTip(self, lines, useTitleFirstLine=False):
		self.__HideAllToolTips()
		if not lines:
			return
		tooltip = uiToolTip.ToolTip()
		for index, line in enumerate(lines):
			if not line:
				continue
			if useTitleFirstLine and index == 0 and len(lines) > 1:
				tooltip.AutoAppendTextLine(line, uiToolTip.ToolTip.TITLE_COLOR)
			else:
				tooltip.AutoAppendTextLine(line)
		tooltip.AlignTextLineHorizonalCenter()
		tooltip.ShowToolTip()
		self.thinToolTip = tooltip

	def __BuildRefineAffectTooltipLines(self, vnum, count, globalLimited, remaining):
		lines = []
		if hasattr(localeInfo, "TREASURE_HUNT_EVENT_BUFF_TITLE"):
			lines.append(localeInfo.TREASURE_HUNT_EVENT_BUFF_TITLE)
		if vnum == AFFECT_VNUM_INCREASE_REFINE_PCT or vnum == 668:
			applyPct = count if count > 0 else 10
			if hasattr(localeInfo, "TOOLTIP_AFFECT_INCREASE_REFINE_PCT"):
				lines.append(_ResolveLocaleText(
					localeInfo.TOOLTIP_AFFECT_INCREASE_REFINE_PCT, applyPct))
		elif vnum == AFFECT_VNUM_REFINE_FREE_MATERIAL or vnum == 669:
			if hasattr(localeInfo, "TOOLTIP_AFFECT_REFINE_FREE_MATERIAL"):
				lines.append(_ResolveLocaleText(
					localeInfo.TOOLTIP_AFFECT_REFINE_FREE_MATERIAL))
		if globalLimited:
			lines.append("%s: %d" % (REMAINING_LABEL, remaining))
		return lines

	def __BindThinToolTipHover(self, widget, overInEvent):
		if not widget:
			return
		if hasattr(widget, "SetOverEvent"):
			widget.SetOverEvent(ui.__mem_func__(overInEvent))
			widget.SetOverOutEvent(ui.__mem_func__(self.__HideThinToolTip))
		else:
			widget.OnMouseOverIn = ui.__mem_func__(overInEvent)
			widget.OnMouseOverOut = ui.__mem_func__(self.__HideThinToolTip)

	def __OverInGetRewardButton(self):
		self.__ShowThinToolTip((
			localeInfo.TREASURE_HUNT_EVENT_GET_ACCUMULATED_REWARD_BUTTON_TOOLTIP,
		))

	def __ClickDescPrev(self):
		if self.descIndex < 0:
			return
		lineHeight = event.GetLineHeight(self.descIndex) + 4
		curStartLine = event.GetVisibleStartLine(self.descIndex)
		decreaseCount = ACCUMULATED_DESC_VISIBLE_LINE_COUNT
		if curStartLine - decreaseCount < 0:
			return
		event.SetVisibleStartLine(self.descIndex, curStartLine - decreaseCount)
		self.descY += (lineHeight * decreaseCount)

	def __GetDescTotalLineCount(self):
		if self.descIndex < 0:
			return 0
		totalLine = event.GetProcessedLineCount(self.descIndex)
		if totalLine <= 0:
			totalLine = event.GetTotalLineCount(self.descIndex)
		return totalLine

	def __ClickDescNext(self):
		if self.descIndex < 0:
			return
		lineHeight = event.GetLineHeight(self.descIndex) + 4
		totalLineCount = self.__GetDescTotalLineCount()
		curStartLine = event.GetVisibleStartLine(self.descIndex)
		increaseCount = ACCUMULATED_DESC_VISIBLE_LINE_COUNT
		if curStartLine + increaseCount >= totalLineCount:
			increaseCount = totalLineCount - curStartLine
		if increaseCount <= 0 or curStartLine + increaseCount >= totalLineCount:
			return
		event.SetVisibleStartLine(self.descIndex, curStartLine + increaseCount)
		self.descY -= (lineHeight * increaseCount)

	def OnUpdate(self):
		if self.thinToolTip and self.thinToolTip.IsShow():
			self.thinToolTip.OnUpdate()

		if self.descIndex >= 0:
			self.__RefreshDescEventPosition()

		if not self.isLoaded or not self.rewardGlow:
			return
		if not self.canClaimNow:
			if self.flashOn:
				self.rewardGlow.Hide()
				self.flashOn = False
			return
		self.flashCounter += 1
		if self.flashCounter < FLASH_PERIOD:
			return
		self.flashCounter = 0
		self.flashOn = not self.flashOn
		if self.flashOn:
			self.rewardGlow.Show()
		else:
			self.rewardGlow.Hide()

	def SetData(self, currentRound, canClaim, roundList):
		self.__LoadWindow()
		if not self.isLoaded:
			return
		prevTier = self.currentRound
		tierRound = int(currentRound)
		if tierRound < 0:
			tierRound = 0
		if tierRound > MAX_ROUND_INDEX:
			tierRound = MAX_ROUND_INDEX
		self.currentRound = tierRound
		self.completedRound = tierRound
		self.canClaim = (canClaim == 1)
		if roundList:
			self.roundList = roundList
		self.__RecalcMaxRound()

		if tierRound > prevTier:
			self.viewRound = tierRound
		if self.viewRound > MAX_ROUND_INDEX:
			self.viewRound = MAX_ROUND_INDEX
		if self.viewRound > self.maxRound:
			self.viewRound = self.maxRound
		if self.viewRound < 0:
			self.viewRound = 0

		self.__Refresh()
		if self.IsShow():
			self.SetTop()

	def __ClickPrev(self):
		if self.viewRound > 0:
			self.viewRound -= 1
			self.__Refresh()

	def __ClickNext(self):
		limit = min(self.maxRound, MAX_ROUND_INDEX)
		if self.viewRound < limit:
			self.viewRound += 1
			self.__Refresh()

	def __Refresh(self):
		self.__HideAllToolTips()
		if self.countText:
			self.countText.SetText(str(_GetTurPanelDisplayNumber(self.viewRound)))

		self.rewardData = []
		if 0 <= self.viewRound < len(self.roundList):
			info = self.roundList[self.viewRound]
			if len(info) >= 2:
				self.rewardData = info[1]

		if self.rewardSlot:
			for i in xrange(ROUND_REWARD_SLOT_COUNT):
				self.rewardSlot.ClearSlot(i)
				self.rewardSlot.EnableSlot(i)
				if i < len(self.rewardData):
					vnum = int(self.rewardData[i][0])
					count = int(self.rewardData[i][1])
					if _IsTreasureHuntRefineAffectVnum(vnum):
						_SetTreasureHuntRefineBuffSlot(self.rewardSlot, i)
					elif vnum:
						self.rewardSlot.SetItemSlot(i, vnum, count)

		# Claim is only possible for the player's actual current round once the
		# round is complete (canClaim). Browsing other rounds is preview-only.
		self.canClaimNow = self.canClaim and (self.viewRound == self.currentRound)
		if self.rewardButton and self.rewardOffButton:
			if self.canClaimNow:
				self.rewardButton.Show()
				self.rewardOffButton.Hide()
			else:
				self.rewardButton.Hide()
				self.rewardOffButton.Show()

		# Reset the flash so a stale glow never sticks when paging rounds.
		if self.rewardGlow and not self.canClaimNow:
			self.rewardGlow.Hide()
		self.flashOn = False
		self.flashCounter = 0

	def __ClickClaim(self):
		if not self.canClaimNow:
			return
		if self.rewardGlow:
			self.rewardGlow.Hide()
		net.SendTreasureHuntGetAccumulatedReward()

	def __OnOverInItem(self, slotIndex):
		self.__HideAllToolTips()
		if slotIndex < 0 or slotIndex >= len(self.rewardData):
			return
		entry = self.rewardData[slotIndex]
		vnum = int(entry[0])
		count = int(entry[1])
		globalLimited = int(entry[3]) if len(entry) > 3 else 0
		remaining = int(entry[4]) if len(entry) > 4 else 0

		if _IsTreasureHuntRefineAffectVnum(vnum):
			lines = self.__BuildRefineAffectTooltipLines(
				vnum, count, globalLimited, remaining)
			self.__ShowThinToolTip(lines, useTitleFirstLine=True)
			return

		if not vnum or not self.tooltipItem:
			return
		self.tooltipItem.SetItemToolTip(vnum)

		if globalLimited:
			self.tooltipItem.AppendSpace(6)
			oldFont = self.tooltipItem.defFontName
			if hasattr(localeInfo, "UI_DEF_FONT_LARGE"):
				self.tooltipItem.SetDefaultFontName(localeInfo.UI_DEF_FONT_LARGE)
			self.tooltipItem.AppendTextLine(
				"%s: %d" % (REMAINING_LABEL, remaining),
				0xffffd200)
			self.tooltipItem.SetDefaultFontName(oldFont)
		self.tooltipItem.ShowToolTip()

	def __OnOverOutItem(self):
		self.__HideAllToolTips()

RANKING_ROOT_PATH = "d:/ymir work/ui/game/treasure_hunt/event/ranking/"

class AccumultedCountRankingWindow(ui.ScriptWindow):
	HIGH_RANKER_MAX_COUNT = 10
	MY_RANKING_MAX_COUNT = 1

	class RankInfo(ui.ListBoxEx.Item):
		HIGH_RANK_IMG = RANKING_ROOT_PATH + "high_ranking_bg.sub"
		CUR_PLAYER_RANK_IMG = RANKING_ROOT_PATH + "my_ranking_bg.sub"

		def __init__(self, rank, name, accumulated_count, is_high_ranker):
			ui.ListBoxEx.Item.__init__(self)
			self.__MakeUI(rank, name, accumulated_count, is_high_ranker)

		def __MakeUI(self, rank, name, accumulated_count, is_high_ranker):
			bgPath = self.HIGH_RANK_IMG if is_high_ranker else self.CUR_PLAYER_RANK_IMG
			self.background_img = ui.ImageBox()
			self.background_img.SetParent(self)
			self.background_img.LoadImage(bgPath)
			self.background_img.SetPosition(0, 0)
			self.background_img.Show()

			self.rank_text_window = ui.Window()
			self.rank_text_window.SetParent(self)
			self.rank_text_window.SetPosition(33, 2)
			self.rank_text_window.SetSize(26, 28)
			self.rank_text_window.Show()

			self.rank_text = ui.TextLine()
			self.rank_text.SetParent(self.rank_text_window)
			self.rank_text.SetPosition(0, 7)
			self.rank_text.SetHorizontalAlignCenter()
			self.rank_text.SetVerticalAlignCenter()
			self.rank_text.SetText(str(rank))
			self.rank_text.Show()

			self.name_text_window = ui.Window()
			self.name_text_window.SetParent(self)
			self.name_text_window.SetPosition(120, 2)
			self.name_text_window.SetSize(90, 28)
			self.name_text_window.Show()

			self.name_text = ui.TextLine()
			self.name_text.SetParent(self.name_text_window)
			self.name_text.SetPosition(0, 7)
			self.name_text.SetHorizontalAlignCenter()
			self.name_text.SetVerticalAlignCenter()
			self.name_text.SetText(name)
			self.name_text.Show()

			self.accumulated_count_window = ui.Window()
			self.accumulated_count_window.SetParent(self)
			self.accumulated_count_window.SetPosition(213, 2)
			self.accumulated_count_window.SetSize(28, 28)
			self.accumulated_count_window.Show()

			self.accumulated_count_text = ui.TextLine()
			self.accumulated_count_text.SetParent(self.accumulated_count_window)
			self.accumulated_count_text.SetPosition(0, 7)
			self.accumulated_count_text.SetHorizontalAlignCenter()
			self.accumulated_count_text.SetVerticalAlignCenter()
			self.accumulated_count_text.SetText(str(accumulated_count))
			self.accumulated_count_text.Show()

			self.SetSize(248, 28)

	def __init__(self):
		ui.ScriptWindow.__init__(self)
		self.isLoaded = 0
		self.isRequestRankingInfo = False
		self.board = None
		self.highRankerList = None
		self.curPlayerRank = None
		self.curPlayerRankValue = 0
		self.curPlayerAccumulatedCount = 0

	def __del__(self):
		ui.ScriptWindow.__del__(self)

	def __LoadWindow(self):
		if self.isLoaded:
			return
		try:
			pyLoader = ui.PythonScriptLoader()
			pyLoader.LoadScriptFile(self, "uiscript/treasurehuntrankingwindow.py")
		except:
			import dbg
			dbg.TraceError("AccumultedCountRankingWindow.__LoadWindow failed")
			return

		try:
			self.board = self.GetChild("board")
			self.board.SetCloseEvent(ui.__mem_func__(self.Close))
			self.highRankerList = self.GetChild("high_ranking_list")
			self.curPlayerRank = self.GetChild("cur_player_rank")
			self.highRankerList.SetItemSize(248, 28)
			self.highRankerList.SetItemStep(28)
			self.highRankerList.SetViewItemCount(self.HIGH_RANKER_MAX_COUNT)
			self.curPlayerRank.SetItemSize(248, 28)
			self.curPlayerRank.SetItemStep(28)
			self.curPlayerRank.SetViewItemCount(self.MY_RANKING_MAX_COUNT)
			self.isLoaded = 1
		except:
			import dbg
			dbg.TraceError("AccumultedCountRankingWindow.__LoadWindow.Bind failed")

	def Open(self):
		self.__LoadWindow()
		if not self.isLoaded:
			return
		self.Show()
		self.SetTop()

	def Close(self):
		self.Hide()

	def OnPressEscapeKey(self):
		self.Close()
		return True

	def SetAccumulatedCount(self, count):
		self.curPlayerAccumulatedCount = count

	def RefreshRankingList(self):
		if not getattr(app, "ENABLE_RANKING_SYSTEM", 0):
			return

		self.__LoadWindow()
		if not self.isLoaded:
			return

		import ranking

		category = ranking.SOLO_RK_CATEGORY_TREASURE_HUNT
		self.highRankerList.RemoveAllItems()
		self.curPlayerRank.RemoveAllItems()

		size = ranking.GetRankingInfoSoloSize(category)
		displayCount = min(size, self.HIGH_RANKER_MAX_COUNT)
		for i in xrange(displayCount):
			name, record0, record1, startTime, empire, guildName = ranking.GetHighRankingInfoSolo(category, i)
			if not name:
				continue
			self.highRankerList.AppendItem(self.RankInfo(i + 1, name, record0, True))

		myRank, myName, myRecord0, myRecord1, myStartTime, myEmpire, myGuildName = ranking.GetMyRankingInfoSolo(category)
		if myRank > 0 and myName:
			self.curPlayerRankValue = myRank
			self.curPlayerAccumulatedCount = myRecord0
			self.curPlayerRank.AppendItem(self.RankInfo(myRank, myName, myRecord0, False))
		elif self.curPlayerAccumulatedCount > 0:
			import player
			self.curPlayerRank.AppendItem(
				self.RankInfo("-", player.GetName(), self.curPlayerAccumulatedCount, False))

class TreasureHuntEvent(object):
	def __init__(self):
		self.window = TreasureHuntWindow()

	def BindInterface(self, interface):
		self.window.BindInterface(interface)

	def BindTooltip(self, tooltip):
		self.window.BindTooltip(tooltip)

	def Destroy(self):
		if self.window:
			if self.window.rankingWindow:
				self.window.rankingWindow.Close()
			self.window.Destroy()
			self.window = None

	def Open(self):
		if self.window:
			self.window.Open()

	def Close(self):
		if self.window:
			self.window.Close()

	def IsOpened(self):
		if not self.window:
			return False
		return self.window.IsOpened()

	def ProcessPacket(self, packetType, data):
		if self.window:
			self.window.ProcessPacket(packetType, data)

	def OnRankingBoard(self, boardType, category):
		if not self.window:
			return
		if not self.window.rankingWindow:
			self.window.rankingWindow = AccumultedCountRankingWindow()
		if not self.window.rankingWindow.IsShow():
			self.window.rankingWindow.Open()
		self.window._RefreshSideWindowPositions()
		self.window.rankingWindow.RefreshRankingList()

	def InGameEventProcess(self, packetType, data=None):
		self.ProcessPacket(packetType, data)
