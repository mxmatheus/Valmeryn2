import app
import ui
import net
import localeInfo
import uiCommon
import nonplayer

if app.ENABLE_TREASURE_HUNT:
	TREASURE_HUNT_GOBLIN_VNUM = 20856

	PHASE_ESCORT = 3
	PHASE_CHEST_FAIL = 4
	PHASE_CHEST_SUCCESS = 5

	SHOW_GOBLIN_UI_PHASES = (
		PHASE_ESCORT,
		PHASE_CHEST_FAIL,
		PHASE_CHEST_SUCCESS,
	)

	BUFF_LOCALE = {
		0: localeInfo.TREASURE_HUNT_DUNGEON_GOBLIN_INCREASE_HP_BUFF_TOOLTIP,
		1: localeInfo.TREASURE_HUNT_DUNGEON_GOBLIN_INCREASE_DEF_BUFF_TOOLTIP,
		2: localeInfo.TREASURE_HUNT_DUNGEON_GOBLIN_IMMUNE_POISON_BUFF_TOOLTIP,
		3: localeInfo.TREASURE_HUNT_DUNGEON_GOBLIN_INCREASE_SPEED_BUFF_TOOLTIP,
	}

	class AllianceTargetBoard(ui.ThinBoard):
		BOARD_WIDTH = 116
		BOARD_HEIGHT = 43
		GAUGE_WIDTH = 87
		NAME_LEFT_X = 13
		NAME_Y = 11
		NAME_LINE_HEIGHT = 12
		NAME_GAUGE_GAP = 1
		GAUGE_Y_OFFSET = 3
		TOOLTIP_HP_TOP_PAD = 10
		TOOLTIP_HP_Y_ADJUST = 3
		TOOLTIP_BONUS_Y_ADJUST = -1
		TOOLTIP_BLANK_LINE_HEIGHT = 8
		TOOLTIP_TITLE_LINE_HEIGHT = 16
		TOOLTIP_TITLE_Y_ADJUST = -4
		TOOLTIP_TITLE_BUFF_GAP = 8
		TOOLTIP_BUFF_LINE_HEIGHT = 14
		TOOLTIP_SIDE_EXTRA = 4
		TOOLTIP_PADDING = 6

		def __init__(self):
			ui.ThinBoard.__init__(self, "UI_BOTTOM")
			self.AddFlag("float")

			self.targetVID = 0
			self.curHP = 0
			self.maxHP = 0
			self.buffMask = 0
			self.detailTooltip = None
			self.detailTooltipLines = []
			self.isDetailTooltipVisible = False
			self.tooltipParentWindow = None
			self.tooltipBottomOffset = 0

			self.nameText = ui.TextLine()
			self.nameText.SetParent(self)
			self.nameText.SetHorizontalAlignLeft()
			self.nameText.SetPosition(self.NAME_LEFT_X, self.NAME_Y)
			self.nameText.SetOutline()
			self.nameText.Show()

			self.hpGauge = ui.Gauge()
			self.hpGauge.SetParent(self)
			self.hpGauge.MakeGauge(self.GAUGE_WIDTH, "red")
			self.hpGauge.SetPosition(
				self.NAME_LEFT_X,
				self.NAME_Y + self.NAME_LINE_HEIGHT + self.NAME_GAUGE_GAP + self.GAUGE_Y_OFFSET,
			)
			self.hpGauge.Show()

			self.hoverArea = ui.Window()
			self.hoverArea.SetParent(self)
			self.hoverArea.SetSize(self.BOARD_WIDTH, self.BOARD_HEIGHT)
			self.hoverArea.SetPosition(0, 0)
			self.hoverArea.SetPickAlways()
			self.hoverArea.OnMouseOverIn = ui.__mem_func__(self.__ShowDetailTooltip)
			self.hoverArea.OnMouseOverOut = ui.__mem_func__(self.__HideDetailTooltip)
			self.hoverArea.Show()

			self.SetSize(self.BOARD_WIDTH, self.BOARD_HEIGHT)
			self.Hide()

		def __del__(self):
			ui.ThinBoard.__del__(self)

		def Destroy(self):
			self.__HideDetailTooltip()
			self.__ClearDetailTooltipLines()
			self.nameText = None
			self.hpGauge = None
			self.hoverArea = None
			self.detailTooltip = None
			self.targetVID = 0
			self.curHP = 0
			self.maxHP = 0
			self.buffMask = 0
			self.isDetailTooltipVisible = False
			self.tooltipParentWindow = None
			self.tooltipBottomOffset = 0

		def SetTooltipAnchor(self, parentWindow, bottomOffset):
			self.tooltipParentWindow = parentWindow
			self.tooltipBottomOffset = int(bottomOffset)
			if self.detailTooltip and self.tooltipParentWindow:
				self.detailTooltip.SetParent(self.tooltipParentWindow)

		def SetTargetVID(self, vid):
			self.targetVID = vid

		def SetTargetName(self, name):
			if self.nameText:
				self.nameText.SetText(name)

		def SetHP(self, hp, hpMax):
			newCurHP = max(0, int(hp))
			newMaxHP = max(1, int(hpMax))
			if newCurHP == self.curHP and newMaxHP == self.maxHP:
				if self.isDetailTooltipVisible:
					self.__RefreshDetailTooltip()
				return

			self.curHP = newCurHP
			self.maxHP = newMaxHP
			if self.hpGauge:
				hpPercent = int(max(0, min(100, (self.curHP * 100) // self.maxHP)))
				self.hpGauge.SetPercentage(hpPercent, 100)
			if self.isDetailTooltipVisible:
				self.__RefreshDetailTooltip()

		def SetBuffMask(self, buffMask):
			self.buffMask = int(buffMask)
			if self.isDetailTooltipVisible:
				self.__RefreshDetailTooltip()

		def __FormatHPValue(self, value):
			return localeInfo.NumberToDecimal(int(value))

		def __GetGoblinBuffTitle(self):
			title = getattr(
				localeInfo,
				"TREASURE_HUNT_DUNGEON_GOBLIN_BUFF_TOOLTIP_TITLE",
				"Goblin kutsamasi",
			)
			return title.lstrip("\n").strip()

		def __BuildDetailTooltipLines(self):
			entries = [(
				"HP : %s / %s" % (
					self.__FormatHPValue(self.curHP),
					self.__FormatHPValue(self.maxHP),
				),
				"hp",
			)]

			activeBuffs = []
			for buffType in (0, 1, 2, 3):
				if self.buffMask & (1 << buffType):
					activeBuffs.append(BUFF_LOCALE[buffType])

			if activeBuffs:
				entries.append(("", self.TOOLTIP_BLANK_LINE_HEIGHT))
				entries.append(("", self.TOOLTIP_BLANK_LINE_HEIGHT))
				entries.append((self.__GetGoblinBuffTitle(), "title"))
				for buffText in activeBuffs:
					entries.append((buffText, "buff"))

			return entries

		def __ClearDetailTooltipLines(self):
			for textLine in self.detailTooltipLines:
				textLine.Hide()
			self.detailTooltipLines = []

		def __EnsureDetailTooltip(self):
			if self.detailTooltip:
				return

			parentWindow = self.tooltipParentWindow if self.tooltipParentWindow else self
			self.detailTooltip = ui.ThinBoard("UI_BOTTOM")
			self.detailTooltip.SetParent(parentWindow)
			self.detailTooltip.AddFlag("float")
			self.detailTooltip.AddFlag("not_pick")
			self.detailTooltipLines = []

		def __RefreshDetailTooltip(self):
			if not self.detailTooltip or not self.isDetailTooltipVisible:
				return

			entries = self.__BuildDetailTooltipLines()
			self.__ClearDetailTooltipLines()

			maxTextWidth = 0
			pendingLines = []
			yPos = self.TOOLTIP_HP_TOP_PAD
			for text, lineKind in entries:
				if not text:
					yPos += lineKind
					continue

				textLine = ui.TextLine()
				textLine.SetParent(self.detailTooltip)
				textLine.SetOutline()
				textLine.SetHorizontalAlignCenter()
				textLine.SetText(text)
				textLine.Show()
				textWidth, textHeight = textLine.GetTextSize()
				if textWidth > maxTextWidth:
					maxTextWidth = textWidth

				lineY = yPos
				if lineKind == "hp":
					lineY += self.TOOLTIP_HP_Y_ADJUST
				elif lineKind == "title":
					lineY += self.TOOLTIP_TITLE_Y_ADJUST + self.TOOLTIP_BONUS_Y_ADJUST
				elif lineKind == "buff":
					lineY += self.TOOLTIP_BONUS_Y_ADJUST

				pendingLines.append((textLine, lineY))

				if lineKind == "hp":
					yPos += max(self.TOOLTIP_TITLE_LINE_HEIGHT, textHeight + 1)
				elif lineKind == "title":
					yPos += max(
						self.TOOLTIP_TITLE_LINE_HEIGHT,
						textHeight + self.TOOLTIP_TITLE_BUFF_GAP,
					)
				else:
					yPos += max(self.TOOLTIP_BUFF_LINE_HEIGHT, textHeight + 1)

			width = max(
				self.TOOLTIP_PADDING * 2 + 1,
				maxTextWidth + self.TOOLTIP_PADDING * 2 + self.TOOLTIP_SIDE_EXTRA * 2,
			)
			height = yPos + self.TOOLTIP_PADDING

			for textLine, lineY in pendingLines:
				textLine.SetPosition(width // 2, lineY)
				self.detailTooltipLines.append(textLine)

			self.detailTooltip.SetSize(width, height)

			if self.tooltipParentWindow:
				posX = max(0, (self.BOARD_WIDTH - width) // 2)
				posY = self.tooltipBottomOffset
				self.detailTooltip.SetPosition(posX, posY)
				self.tooltipParentWindow.SetSize(
					max(self.BOARD_WIDTH, width),
					posY + height + 4,
				)
			else:
				(gx, gy) = self.GetGlobalPosition()
				self.detailTooltip.SetPosition(gx, gy + self.BOARD_HEIGHT + 6)

		def __ShowDetailTooltip(self):
			self.__EnsureDetailTooltip()
			self.isDetailTooltipVisible = True
			self.__RefreshDetailTooltip()
			self.detailTooltip.Show()
			if self.tooltipParentWindow:
				self.tooltipParentWindow.SetTop()
			self.detailTooltip.SetTop()

		def __HideDetailTooltip(self):
			self.isDetailTooltipVisible = False
			if self.detailTooltip:
				self.detailTooltip.Hide()
			if self.tooltipParentWindow:
				self.tooltipParentWindow.SetSize(
					self.BOARD_WIDTH,
					self.tooltipBottomOffset + 4,
				)

		def ShowBoard(self):
			self.__HideDetailTooltip()
			self.Show()

		def HideBoard(self):
			self.__HideDetailTooltip()
			self.Hide()

	class TreasureIsland(object):
		GIVE_UP_BUTTON_WIDTH = 79
		GIVE_UP_BUTTON_HEIGHT = 26
		PANEL_WIDTH = AllianceTargetBoard.BOARD_WIDTH
		MINIMAP_SERVER_INFO_GAP = 17
		MINIMAP_X_OFFSET = 7

		def __init__(self):
			self.interface = None
			self.isActive = False
			self.giveUpDialog = None

			self.boardWindow = ui.Window()
			self.boardWindow.AddFlag("float")

			self.allianceTarget = AllianceTargetBoard()
			self.allianceTarget.SetParent(self.boardWindow)
			self.allianceTarget.SetPosition(0, 0)
			self.allianceTarget.Show()

			self.boardWindow.SetSize(
				self.PANEL_WIDTH,
				self.allianceTarget.BOARD_HEIGHT + self.GIVE_UP_BUTTON_HEIGHT + 8,
			)

			self.giveUpButton = ui.Button()
			self.giveUpButton.SetParent(self.boardWindow)
			self.giveUpButton.SetUpVisual("d:/ymir work/ui/public/large_button_01.sub")
			self.giveUpButton.SetOverVisual("d:/ymir work/ui/public/large_button_02.sub")
			self.giveUpButton.SetDownVisual("d:/ymir work/ui/public/large_button_03.sub")
			self.giveUpButton.SetText(localeInfo.TREASURE_HUNT_DUNGEON_GIVE_UP_BUTTON)
			self.giveUpButton.SetEvent(ui.__mem_func__(self.__OnClickGiveUp))
			self.giveUpButton.SetPosition(
				(self.PANEL_WIDTH - self.GIVE_UP_BUTTON_WIDTH) // 2,
				self.allianceTarget.BOARD_HEIGHT + 4,
			)
			self.giveUpButton.Show()

			self.allianceTarget.SetTooltipAnchor(
				self.boardWindow,
				self.allianceTarget.BOARD_HEIGHT + self.GIVE_UP_BUTTON_HEIGHT + 4,
			)

			self.boardWindow.Hide()

		def __del__(self):
			pass

		def Destroy(self):
			self.__CloseGiveUpDialog()
			if self.allianceTarget:
				self.allianceTarget.Destroy()
				self.allianceTarget = None
			self.giveUpButton = None
			self.boardWindow = None
			self.interface = None
			self.isActive = False

		def BindInterface(self, interface):
			from _weakref import proxy
			self.interface = proxy(interface)

		def __GetGoblinName(self):
			try:
				return nonplayer.GetMonsterName(TREASURE_HUNT_GOBLIN_VNUM)
			except:
				return "Hazine Goblini"

		def __UpdatePosition(self):
			if not self.interface or not self.interface.wndMiniMap:
				return

			minimap = self.interface.wndMiniMap
			if not minimap.OpenWindow:
				return

			(x, y) = minimap.OpenWindow.GetGlobalPosition()
			posX = x + (minimap.OpenWindow.GetWidth() - self.PANEL_WIDTH) // 2
			posX += self.MINIMAP_X_OFFSET

			serverInfo = getattr(minimap, "serverInfo", None)
			if serverInfo:
				(_, serverY) = serverInfo.GetGlobalPosition()
				posY = serverY + serverInfo.GetHeight() + self.MINIMAP_SERVER_INFO_GAP
			else:
				posY = y + 162

			self.boardWindow.SetPosition(posX, posY)

		def ActivateDungeonUI(self):
			self.isActive = True
			self.__UpdatePosition()
			self.allianceTarget.SetTargetName(self.__GetGoblinName())
			self.allianceTarget.ShowBoard()
			self.boardWindow.Show()
			self.boardWindow.SetTop()

		def Hide(self):
			self.isActive = False
			self.__CloseGiveUpDialog()
			if self.allianceTarget:
				self.allianceTarget.HideBoard()
			if self.boardWindow:
				self.boardWindow.Hide()

		def Show(self):
			if self.isActive:
				self.ActivateDungeonUI()

		def SetHPAllianceTargetBoard(self, vid, hp, maxHP, npcName=None):
			if not self.allianceTarget:
				return

			self.allianceTarget.SetTargetVID(vid)
			self.allianceTarget.SetHP(hp, maxHP)
			if npcName:
				self.allianceTarget.SetTargetName(npcName)

		def SetGoblinBuffTooltip(self, buffMask):
			if self.allianceTarget:
				self.allianceTarget.SetBuffMask(buffMask)

		def __CloseGiveUpDialog(self):
			if self.giveUpDialog:
				self.giveUpDialog.Close()
				self.giveUpDialog = None

		def __OnClickGiveUp(self):
			self.__CloseGiveUpDialog()
			dialog = uiCommon.QuestionDialog()
			dialog.SetText(localeInfo.TREASURE_HUNT_DUNGEON_GIVE_UP_POPUP)
			dialog.SetAcceptEvent(ui.__mem_func__(self.__ConfirmGiveUp))
			dialog.SetCancelEvent(ui.__mem_func__(self.__CloseGiveUpDialog))
			dialog.Open()
			self.giveUpDialog = dialog

		def __ConfirmGiveUp(self):
			self.__CloseGiveUpDialog()
			self.Hide()
			net.SendTreasureHuntLeaveDungeon()

		def ProcessDungeonState(self, inDungeon, dungeonPhase, goblinHP, goblinMaxHP, buffMask):
			if not inDungeon or goblinMaxHP <= 0:
				self.Hide()
				return

			if dungeonPhase in SHOW_GOBLIN_UI_PHASES:
				if not self.isActive:
					self.ActivateDungeonUI()
				else:
					self.__UpdatePosition()

				self.SetHPAllianceTargetBoard(0, goblinHP, goblinMaxHP, self.__GetGoblinName())
				self.SetGoblinBuffTooltip(buffMask)
			else:
				self.Hide()
