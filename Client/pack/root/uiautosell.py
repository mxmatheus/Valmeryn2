#author: dracaryS

#static
import ui, cPickle, uiCommon

#dynamic
import player, grp, item, chat, net

IMG_DIR = "auto_sell/"

autosellData = {
	"items" : [],
	"3_bonus" : False,
	"status" : False,
}

class Window(ui.BoardWithTitleBar):
	def __init__(self):
		ui.BoardWithTitleBar.__init__(self)
		self.__LoadWindow()
	def Destroy(self):
		self.__children = {}
	def __LoadWindow(self):
		self.Destroy()
		windowSize = [300, 300]

		self.SetTitleName("[TEST] Auto Sell")
		self.SetCloseEvent(ui.__mem_func__(self.Close))
		self.AddFlag("movable")
		self.AddFlag("attach")
		self.AddFlag("float")
		self.SetSize(*windowSize)
		self.SetCenterPosition()

		editlineBg = CreateWindow(ui.ThinBoardCircle(), self, (8, 35), "", "", (windowSize[0] - 16, 22))
		self.__children["editlineBg"] = editlineBg

		editline = CreateWindow(ui.EditLine(), editlineBg, (5, 3), "", "", (editlineBg.GetWidth() - 10, editlineBg.GetHeight() - 6))
		editline.SetInfoMessage("Item Name")
		editline.SetMax(46)
		editline.OnPressEscapeKey = ui.__mem_func__(self.Close)
		editline.OnIMEUpdate = ui.__mem_func__(self.Refresh)
		self.__children["editline"] = editline

		clearBtn = CreateWindow(ui.Button(), editline, (editline.GetWidth() - 25, 4))
		clearBtn.SetUpVisual(IMG_DIR+"clear_btn_0.png")
		clearBtn.SetOverVisual(IMG_DIR+"clear_btn_1.png")
		clearBtn.SetDownVisual(IMG_DIR+"clear_btn_2.png")
		clearBtn.SAFE_SetEvent(self.__ClearEditline)
		self.__children["clearBtn"] = clearBtn

		resultBg = CreateWindow(ui.ThinBoardCircle(), self, (8, 35 + editlineBg.GetHeight() + 5), "", "", (windowSize[0] - 16, 200))
		self.__children["resultBg"] = resultBg

		renderWindow = CreateWindow(ui.Window(), resultBg, (2, 2), "", "", (resultBg.GetWidth() - 19, resultBg.GetHeight()-4))
		renderWindow.AddFlag("not_pick")
		self.__children["renderWindow"] = renderWindow

		scrollBar = CreateWindow(ui.ScrollBar(), resultBg, (resultBg.GetWidth()-15, 0))
		scrollBar.SetScrollBarSize(resultBg.GetHeight())
		scrollBar.SetScrollEvent(ui.__mem_func__(self.__OnScroll))
		self.__children["scrollBar"] = scrollBar

		statusBtn = CreateWindow(ui.ToggleButton(), self, (self.GetWidth() - 75, self.GetHeight() - 35))
		statusBtn.SetUpVisual("d:/ymir work/ui/public/Middle_Button_01.sub")
		statusBtn.SetOverVisual("d:/ymir work/ui/public/Middle_Button_02.sub")
		statusBtn.SetDownVisual("d:/ymir work/ui/public/Middle_Button_03.sub")
		statusBtn.SetToggleUpEvent(ui.__mem_func__(self.__ClickStatus))
		statusBtn.SetToggleDownEvent(ui.__mem_func__(self.__ClickStatus))
		self.__children["statusBtn"] = statusBtn

		resetBtn = CreateWindow(ui.Button(), self, (self.GetWidth() - 140, self.GetHeight() - 35))
		resetBtn.SetUpVisual("d:/ymir work/ui/public/Middle_Button_01.sub")
		resetBtn.SetOverVisual("d:/ymir work/ui/public/Middle_Button_02.sub")
		resetBtn.SetDownVisual("d:/ymir work/ui/public/Middle_Button_03.sub")
		resetBtn.SetText("Reset")
		resetBtn.SetEvent(ui.__mem_func__(self.__ResetBtn))
		self.__children["resetBtn"] = resetBtn

		checkBox = CreateWindow(ui.ToggleButton(), self, (20, self.GetHeight() - 30))
		checkBox.SetUpVisual(IMG_DIR+"unselected.tga")
		checkBox.SetOverVisual(IMG_DIR+"unselected.tga")
		checkBox.SetDownVisual(IMG_DIR+"selected.tga")
		checkBox.SetToggleUpEvent(ui.__mem_func__(self.__Click3Bonus))
		checkBox.SetToggleDownEvent(ui.__mem_func__(self.__Click3Bonus))
		checkBox.SetListText("Not sell over 3 bonus", 20)
		self.__children["checkBox"] = checkBox

		self.LoadData()

	def ClearInventorys(self, idx = -1):
		global autosellData
		if not autosellData["status"]:
			return
		items = autosellData["items"]
		bonus3 = "1" if autosellData["3_bonus"] == True else "0"
		cmd = ""
		if idx != -1:
			itemIdx = player.GetItemIndex(idx)
			if itemIdx in items:
				cmd = "{}?{}?{}".format(itemIdx, player.INVENTORY, idx)
		else:
			for i in xrange(player.INVENTORY_SLOT_COUNT):
				itemIdx = player.GetItemIndex(i)
				if itemIdx in items:
					if cmd != "":
						cmd += "#"
					cmd += "{}?{}?{}".format(itemIdx, player.INVENTORY, i)
					if len(cmd) > 200:
						net.SendChatPacket("/autosell "+bonus3+" "+cmd)
						cmd = ""
		if cmd != "":
			net.SendChatPacket("/autosell "+bonus3+" "+cmd)

	def __ClearAll(self):
		global autosellData
		autosellData["items"] = []
		self.__CloseQuestionDialog()
		self.Refresh()

	def __Click3Bonus(self):
		global autosellData
		autosellData["3_bonus"] = not autosellData["3_bonus"]
		self.Refresh(False)
		self.SaveData()
		self.ClearInventorys()

	def __ClickStatus(self):
		global autosellData
		if len(autosellData["items"]) == 0:
			chat.AppendChat(chat.CHAT_TYPE_INFO, "You don't have saved item..")
			autosellData["status"] = False
		else:
			autosellData["status"] = not autosellData["status"]
		self.Refresh(False)
		self.SaveData()
		self.ClearInventorys()

	def __ClearEditline(self):
		self.__children["editline"].SetText("")
		self.Refresh()

	def __OnScroll(self):
		itemImgList = self.__children["itemImgList"] if self.__children.has_key("itemImgList") else []
		scrollLen = self.__children["scrollLen"] if self.__children.has_key("scrollLen") else 0
		renderH = self.__children["renderWindow"].GetHeight()
		if scrollLen != 0:
			scrollLen = int(self.__children["scrollBar"].GetPos()*float(scrollLen))
		for child in itemImgList:
			(ex, ey) = child.exPos
			ny = ey - scrollLen
			child.SetPosition(ex, ny)
			if ny + child.GetHeight() <= 0 or ny >= renderH:
				child.Hide()
			else:
				child.Show()

	def Refresh(self, refreshScrollBarPos = True):
		global autosellData
		editline = self.__children["editline"]
		ui.EditLine.OnIMEUpdate(editline)
		if len(editline.GetText()) > 0:
			editline.backgroundText.Hide()
		else:
			editline.backgroundText.Show()

		editLineText = editline.GetText().lower()

		if autosellData["3_bonus"] == True:
			self.__children["checkBox"].Down()
		else:
			self.__children["checkBox"].SetUp()

		dataItems = autosellData["items"]

		if autosellData["status"] == True:
			if len(dataItems) == 0:
				autosellData["status"] = False
				self.Refresh()
				return
			self.__children["statusBtn"].Down()
			self.__children["statusBtn"].SetText("Deactive")
		else:
			self.__children["statusBtn"].SetText("Active")
			self.__children["statusBtn"].SetUp()

		showItemList = []
		if len(editLineText) > 0:
			self.__children["clearBtn"].Show()
			showItemList = item.GetItemsByName(editLineText)
		else:
			self.__children["clearBtn"].Hide()
			showItemList = dataItems

		renderWindow = self.__children["renderWindow"]

		itemImgList = []
		yPos = 0
		i = 0
		for itemData in showItemList:
			if yPos != 0:
				yPos += 4
			subItem = CreateWindow(SubItem(itemData, self.RemoveItem if itemData in dataItems else self.AddItem, True if itemData in dataItems else False), renderWindow, (0, yPos, True))
			if hasattr(subItem, "SetClippingMaskWindow"):
				subItem.SetClippingMaskWindow(renderWindow)
			if yPos >= renderWindow.GetHeight():
				subItem.Hide()
			itemImgList.append(subItem)
			yPos += subItem.GetHeight()
			if len(editLineText) > 0:
				i+=1
				if i == 25:
					break
		self.__children["itemImgList"] = itemImgList

		if refreshScrollBarPos:
			scrollBar = self.__children["scrollBar"]
			windowHeight = renderWindow.GetHeight()
			scrollBar.SetPos(0)
			if yPos > windowHeight:
				scrollBar.SetMiddleBarSize(float(windowHeight)/float(yPos))
				scrollLen = yPos-windowHeight
			else:
				scrollLen = 0
				scrollBar.SetMiddleBarSize(1.0)
			self.__children["scrollLen"] = scrollLen
		else:
			self.__OnScroll()

	def AddItem(self, itemIdx):
		global autosellData
		items = autosellData["items"]
		if not itemIdx in items:
			autosellData["items"].append(itemIdx)
			self.Refresh(False)
			self.SaveData()
			self.ClearInventorys()

	def RemoveItem(self, itemIdx):
		global autosellData
		items = autosellData["items"]
		if itemIdx in items:
			del autosellData["items"][items.index(itemIdx)]
			self.Refresh(False if len(self.__children["editline"].GetText()) > 1 else True)
			self.SaveData()

	def LoadData(self):
		global autosellData
		try:
			f = open("lib/{}_autosell".format(player.GetName()), "rb")
			autosellData = cPickle.load(f)
			f.close()
		except:
			autosellData = {
				"items" : [],
				"3_bonus" : False,
			}
		if not autosellData.has_key("items"):
			autosellData["items"] = []
		if not autosellData.has_key("3_bonus"):
			autosellData["3_bonus"] = False
		if not autosellData.has_key("status"):
			autosellData["status"] = False

		if len(autosellData["items"]) == 0:
			autosellData["status"] = False

	def SaveData(self):
		global autosellData
		with open("lib/{}_autosell".format(player.GetName()), 'wb') as f:
			cPickle.dump(autosellData, f)
	def __CloseQuestionDialog(self):
		questionDialog = self.__children["questionDialog"]
		questionDialog.Close()
		questionDialog.Destroy()
		del self.__children["questionDialog"]
	
	def __ResetBtn(self):
		global autosellData
		if len(autosellData["items"]) == 0:
			chat.AppendChat(chat.CHAT_TYPE_INFO, "You don't have saved item..")
			return
		questionDialog = uiCommon.QuestionDialog()
		questionDialog.SetText("Do you want clear all item?")
		questionDialog.SetAcceptEvent(ui.__mem_func__(self.__ClearAll))
		questionDialog.SetCancelEvent(ui.__mem_func__(self.__CloseQuestionDialog))
		questionDialog.Open()
		self.__children["questionDialog"] = questionDialog
	def OnMouseWheel(self, nLen):
		scrollBar = self.__children["scrollBar"] if self.__children.has_key("scrollBar") else None
		if scrollBar:
			if scrollBar.IsShow():
				if nLen > 0:
					scrollBar.OnUp()
				else:
					scrollBar.OnDown()
				return True
		return False
	def Open(self):
		self.Show()
		self.SetTop()
		self.Refresh()
	def Close(self):
		self.Hide()
	def OnPressEscapeKey(self):
		self.Close()
		return True

class SubItem(ui.ExpandedImageBox):
	def __init__(self, itemIdx, func, isHas):
		ui.ExpandedImageBox.__init__(self)
		self.__Load(itemIdx, func, isHas)
	def Destroy(self):
		self.__children = {}
	def __Load(self, itemIdx, func, isHas):
		self.Destroy()
		self.LoadImage(IMG_DIR+"item.png")

		item.SelectItem(itemIdx)

		text = CreateWindow(ui.TextLine(), self, (3, 2), item.GetItemName())
		text.AddFlag("not_pick")
		self.__children["text"] = text

		btn = CreateWindow(ui.Button(), self, (self.GetWidth() - 25, 4 if isHas else 1))
		btn.SetUpVisual(IMG_DIR+"clear_btn_0.png" if isHas else IMG_DIR + "unselected.tga")
		btn.SetOverVisual(IMG_DIR+"clear_btn_1.png" if isHas else IMG_DIR + "selected.tga")
		btn.SetDownVisual(IMG_DIR+"clear_btn_2.png" if isHas else IMG_DIR + "selected.tga")
		btn.SAFE_SetEvent(func, itemIdx)
		self.__children["btn"] = btn

def CreateWindow(window, parent, windowPos, windowArgument = "", windowPositionRule = "", windowSize = (-1, -1), windowFontName = -1):
	window.SetParent(parent)
	window.SetPosition(*windowPos)
	if windowSize != (-1, -1):
		window.SetSize(*windowSize)
	if windowPositionRule:
		splitList = windowPositionRule.split(":")
		if len(splitList) == 2:
			(type, mode) = (splitList[0], splitList[1])
			if type == "horizontal":
				if isinstance(window, ui.TextLine):
					if mode == "center":
						window.SetHorizontalAlignCenter()
					elif mode == "right":
						window.SetHorizontalAlignRight()
					elif mode == "left":
						window.SetHorizontalAlignLeft()
				else:
					if mode == "center":
						window.SetWindowHorizontalAlignCenter()
					elif mode == "right":
						window.SetWindowHorizontalAlignRight()
					elif mode == "left":
						window.SetWindowHorizontalAlignLeft()
			elif type == "vertical":
				if isinstance(window, ui.TextLine):
					if mode == "center":
						window.SetVerticalAlignCenter()
					elif mode == "top":
						window.SetVerticalAlignTop()
					elif mode == "bottom":
						window.SetVerticalAlignBottom()
				else:
					if mode == "top":
						window.SetWindowVerticalAlignTop()
					elif mode == "center":
						window.SetWindowVerticalAlignCenter()
					elif mode == "bottom":
						window.SetWindowVerticalAlignBottom()
	if windowArgument:
		if isinstance(window, ui.TextLine):
			if windowFontName != -1:
				window.SetFontName(windowFontName)
			window.SetText(windowArgument)
		elif isinstance(window, ui.NumberLine):
			window.SetNumber(windowArgument)
		elif isinstance(window, ui.ExpandedImageBox) or isinstance(window, ui.ImageBox):
			window.LoadImage(windowArgument if windowArgument.find("gr2") == -1 else "icon/item/27995.tga")
	window.Show()
	return window
