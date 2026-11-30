import net
import app
import item
import player
import chat
import uiCommon
import snd
import wndMgr
import mouseModule
import localeInfo
import constInfo
import ui
import uiScriptLocale
import uiToolTip

class ChestDropWindow(ui.ScriptWindow):
	def __init__(self):
		ui.ScriptWindow.__init__(self)

		self.tooltipItem = None

		self.currentChest = 0
		self.currentPage = 1
		self.openAmount = 1
		self.invItemPos = (-1, -1)
		self.chestDrop = { }
		self.__LoadWindow()

	def __del__(self):
		ui.ScriptWindow.__del__(self)

	def __LoadWindow(self):
		try:
			PythonScriptLoader = ui.PythonScriptLoader()
			PythonScriptLoader.LoadScriptFile(self, "UIScript/chestdropwindow.py")
		except:
			import exception
			exception.Abort("ChestDropWindow.__LoadWindow.LoadObject")

		try:
			self.openItemSlot = self.GetChild("OpenItemSlot")
			self.SlotBG = self.GetChild("SlotBG")
			self.prevButton = self.GetChild("prev_button")
			self.nextButton = self.GetChild("next_button")
			self.openButton1 = self.GetChild("openButton1")
			self.openButton2 = self.GetChild("openButton2")
			self.openButton3 = self.GetChild("openButton3")
			self.openButton4 = self.GetChild("openButton4")

			self.closeButton = self.GetChild("TitleBar")
		except:
			import exception
			exception.Abort("ChestDropWindow.__LoadWindow.BindObject")

		self.prevButton.SetEvent(ui.__mem_func__(self.OnClickPrevPage))
		self.nextButton.SetEvent(ui.__mem_func__(self.OnClickNextPage))

		self.openButton1.SetEvent(ui.__mem_func__(self.OnClickOpenButton), 1)
		self.openButton2.SetEvent(ui.__mem_func__(self.OnClickOpenButton), 2)
		self.openButton3.SetEvent(ui.__mem_func__(self.OnClickOpenButton), 3)
		self.openButton4.SetEvent(ui.__mem_func__(self.OnClickOpenButton), 4)

		self.closeButton.SetCloseEvent(ui.__mem_func__(self.Close))

		wndItem = ui.GridSlotWindow()
		wndItem.SetParent(self)
		wndItem.SetPosition(10, 100)
		wndItem.SetSlotStyle(wndMgr.SLOT_STYLE_NONE)
		wndItem.SetOverInItemEvent(ui.__mem_func__(self.OverInItem))
		wndItem.SetOverOutItemEvent(ui.__mem_func__(self.OverOutItem))
		wndItem.ArrangeSlot(0, 10, 5, 32, 32, 0, 0)
		wndItem.RefreshSlot()
		wndItem.SetSlotBaseImage("d:/ymir work/ui/public/Slot_Base.sub", 1.0, 1.0, 1.0, 1.0)
		wndItem.Show()

		self.wndItem = wndItem

	def Close(self):
		self.Hide()

	def Destroy(self):
		self.ClearDictionary()

		self.tooltipItem = None
		self.wndItem = None

		self.currentChest = 0
		self.currentPage = 1
		self.invItemPos = (-1, -1)
		self.chestDrop = {}

	def Open(self, invItemPos = -1):
		constInfo.CHEST_DROP_INFO_DATA[self.currentChest] = 0
		self.currentChest = 0
		self.currentPage = 1
		self.chestDrop = { }

		self.SetTop()
		self.SetCenterPosition()
		self.Show()
		self.RefreshItemSlot()

	def SetItemToolTip(self, tooltip):
		self.tooltipItem = tooltip

	def AddChestDropItem(self, chestVnum, pos_window, pos_cell, pageIndex, slotIndex, itemVnum, itemCount):
		if not self.chestDrop.has_key(chestVnum):
			self.chestDrop[chestVnum] = {}

		if not self.chestDrop[chestVnum].has_key(pageIndex):
			self.chestDrop[chestVnum][pageIndex] = {}

		if self.chestDrop[chestVnum].has_key(pageIndex):
			if self.chestDrop[chestVnum][pageIndex].has_key(slotIndex):
				if self.chestDrop[chestVnum][pageIndex][slotIndex][0] == itemVnum and self.chestDrop[chestVnum][pageIndex][slotIndex][1] == itemCount:
					return

		self.chestDrop[chestVnum][pageIndex][slotIndex] = [itemVnum, itemCount]
		self.SetInvItemSlot(pos_window, pos_cell)

	def OnClickPrevPage(self):
		if not self.chestDrop.has_key(self.currentChest):
			return

		if self.chestDrop[self.currentChest].has_key(self.currentPage - 1):
			self.currentPage = self.currentPage - 1
			self.RefreshItemSlot()

	def OnClickNextPage(self):
		if not self.chestDrop.has_key(self.currentChest):
			return

		if self.chestDrop[self.currentChest].has_key(self.currentPage + 1):
			self.currentPage = self.currentPage + 1
			self.RefreshItemSlot()

	def OnRunMouseWheel(self, a):
		if a > 0:
			if not self.chestDrop.has_key(self.currentChest):
				return

			if self.chestDrop[self.currentChest].has_key(self.currentPage - 1):
				self.currentPage = self.currentPage - 1
				self.RefreshItemSlot()
		else:
			if not self.chestDrop.has_key(self.currentChest):
				return

			if self.chestDrop[self.currentChest].has_key(self.currentPage + 1):
				self.currentPage = self.currentPage + 1
				self.RefreshItemSlot()

	def OnClickOpenButton(self, arg):
		itemCount = 1
		(window_type, cell) = self.invItemPos
		itemVnum = player.GetItemIndex(window_type, cell)
		item.SelectItem(itemVnum)
		isGacha = (app.ENABLE_GACHA and item.GetItemType() == item.ITEM_TYPE_GACHA and item.GetItemSubType() == item.USE_GACHA)

		if isGacha:
			itemCountCheck = player.GetItemMetinSocket(window_type, cell, 0)
			if arg >= 2:
				itemCount = itemCountCheck
		else:
			if arg == 2:
				itemCount = 10
			elif arg == 3:
				itemCount = 50
			elif arg == 4:
				itemCount = 100
			itemCountCheck = player.GetItemCount(window_type, cell)

		itemCount = min(itemCount, itemCountCheck)

		for i in xrange(itemCount):
			net.SendItemUsePacket(window_type, cell)

		if itemCountCheck <= itemCount:
			self.Close()

	def EnableMultiPage(self):
		self.prevButton.Show()
		self.nextButton.Show()

	def EnableSinglePage(self):
		self.prevButton.Hide()
		self.nextButton.Hide()

	def SetInvItemSlot(self, window_type, cell):
		self.invItemPos = (window_type, cell)
		itemVnum = player.GetItemIndex(window_type, cell)
		itemCount = player.GetItemCount(window_type, cell)
		if window_type != 0 and itemVnum != 0:
			item.SelectItem(itemVnum)
			isGacha = (app.ENABLE_GACHA and item.GetItemType() == item.ITEM_TYPE_GACHA and item.GetItemSubType() == item.USE_GACHA)
			if isGacha:
				itemCount = player.GetItemMetinSocket(window_type, cell, 0)
			self.openItemSlot.SetItemSlot(0, itemVnum, itemCount)
			self.SetInvSlot(isGacha)
		else:
			self.SetNonInvSlot()
			self.openItemSlot.SetItemSlot(0, 0, 0)

	def SetInvSlot(self, isGacha = False):
		self.SlotBG.Show()
		self.openItemSlot.Show()
		self.openButton1.Show()
		self.openButton2.Show()
		if isGacha:
			self.openButton2.SetText(localeInfo.CHEST_OPEN_ALL)
			self.openButton3.Hide()
			self.openButton4.Hide()
		else:
			self.openButton2.SetText(uiScriptLocale.CHEST_WINDOW_OPEN_BAR_2)
			self.openButton3.Show()
			self.openButton4.Show()

	def SetNonInvSlot(self):
		self.SlotBG.Hide()
		self.openItemSlot.Hide()
		self.openButton1.Hide()
		self.openButton2.Hide()
		self.openButton3.Hide()
		self.openButton4.Hide()

	def RefreshItems(self, chestVnum):
		if chestVnum:
			self.currentChest = chestVnum

		if not self.chestDrop.has_key(self.currentChest):
			#self.Close()
			return

		if self.chestDrop[self.currentChest].has_key(2):
			self.EnableMultiPage()
		else:
			self.EnableSinglePage()

		self.RefreshItemSlot()

	def RefreshItemSlot(self):
		for i in xrange(10 * 5):
			self.wndItem.ClearSlot(i)

		if not self.chestDrop.has_key(self.currentChest):
			return

		if not self.chestDrop[self.currentChest].has_key(self.currentPage):
			return

		for key, value in self.chestDrop[self.currentChest][self.currentPage].iteritems():
			itemVnum = value[0]
			itemCount = value[1]

			if itemCount <= 1:
				itemCount = 0

			self.wndItem.SetItemSlot(key, itemVnum, itemCount)

		wndMgr.RefreshSlot(self.wndItem.GetWindowHandle())

	def OverInItem(self, slotIndex):
		if mouseModule.mouseController.isAttached():
			return

		if not self.chestDrop.has_key(self.currentChest):
			return

		if not self.chestDrop[self.currentChest].has_key(self.currentPage):
			return

		if 0 != self.tooltipItem:
			item.SelectItem(self.chestDrop[self.currentChest][self.currentPage][slotIndex][0])
			if item.GetItemType() == item.ITEM_TYPE_METIN:
				self.tooltipItem.isStone = True
				self.tooltipItem.isBook = False
				self.tooltipItem.isBook2 = False
			else:
				self.tooltipItem.isStone = False
				self.tooltipItem.isBook = True
				self.tooltipItem.isBook2 = True
			self.tooltipItem.SetItemToolTip(self.chestDrop[self.currentChest][self.currentPage][slotIndex][0])

	def OverOutItem(self):
		if 0 != self.tooltipItem:
			self.tooltipItem.isStone = False
			self.tooltipItem.isBook = False
			self.tooltipItem.isBook2 = False
			self.tooltipItem.HideToolTip()

	def OnPressEscapeKey(self):
		self.Close()
		return True
