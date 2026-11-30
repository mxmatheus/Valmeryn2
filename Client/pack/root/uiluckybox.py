import app
import uiCommon
import player
import ui
import localeInfo
import wndMgr
import item

if app.WJ_ENABLE_TRADABLE_ICON:
	INVENTORY_PAGE_SIZE = player.INVENTORY_PAGE_SIZE
	if app.ENABLE_SPECIAL_INVENTORY_SYSTEM:
		SPECIAL_INVENTORY_PAGE_SIZE = player.SPECIAL_INVENTORY_PAGE_SIZE

class LuckyBoxWindow(ui.ScriptWindow):
	def __init__(self):
		ui.ScriptWindow.__init__(self)

		self.isLoaded = 0
		self.tooltipItem = None
		self.questionDialog = None

		self.vnum = 0
		self.slotIndex = -1

		if app.WJ_ENABLE_TRADABLE_ICON:
			self.interface = None
			self.inven = None
			if app.ENABLE_SPECIAL_INVENTORY_SYSTEM:
				self.invenSpecial = None

		self.__LoadWindow()

	def __del__(self):
		ui.ScriptWindow.__del__(self)

	def __LoadWindow(self):
		if self.isLoaded == 1:
			return

		self.isLoaded = 1

		try:
			pyScrLoader = ui.PythonScriptLoader()
			pyScrLoader.LoadScriptFile(self, "UIScript/LuckyBoxWindow.py")
		except:
			import exception
			exception.Abort("LuckyBoxWindow.__LoadWindow.LoadScript")

		try:
			self.TitleBar = self.GetChild("LuckyBox_TitleBar")
			self.TitleBar.CloseButtonHide()

			self.RewardItemSlot = self.GetChild("RewardItemSlot")
			self.RetryButton = self.GetChild("RetryButton")
			self.RecvButton = self.GetChild("RecvButton")
			self.NeedMoneySlot = self.GetChild("NeedMoneySlot")
			self.NeedMoneySlot.SetScale(1.9, 1.0)
			self.NeedMoney = self.GetChild("NeedMoney")

			self.RewardItemSlot.SetOverInItemEvent(ui.__mem_func__(self.OverInItem))
			self.RewardItemSlot.SetOverOutItemEvent(ui.__mem_func__(self.OverOutItem))

			self.RecvButton.SetEvent(ui.__mem_func__(self.OnRecv))
			self.RetryButton.SetEvent(ui.__mem_func__(self.OnRetry))

		except:
			import exception
			exception.Abort("LuckyBoxWindow.__LoadWindow.BindObject")

	def Destroy(self):
		self.ClearDictionary()

		self.tooltipItem = None
		self.questionDialog = None

		self.TitleBar = None
		self.RewardItemSlot = None
		self.RetryButton = None
		self.RecvButton = None
		self.NeedMoneySlot = None
		self.NeedMoney = None

		if app.WJ_ENABLE_TRADABLE_ICON:
			self.interface = None
			self.inven = None
			if app.ENABLE_SPECIAL_INVENTORY_SYSTEM:
				self.invenSpecial = None

	def Close(self):
		self.Hide()

		if self.tooltipItem:
			self.tooltipItem.HideToolTip()

		if app.WJ_ENABLE_TRADABLE_ICON:
			if self.interface:
				self.interface.SetOnTopWindow(player.ON_TOP_WND_NONE)
				self.interface.RefreshMarkInventoryBag()

			if self.inven:
				self.inven.wndItem.SetCanMouseEventSlot(self.slotIndex)

			if app.ENABLE_SPECIAL_INVENTORY_SYSTEM:
				if self.invenSpecial:
					self.invenSpecial.wndItem.SetCanMouseEventSlot(self.slotIndex)

	def OnPressEscapeKey(self):
		return True

	def OnUpdate(self):
		if app.WJ_ENABLE_TRADABLE_ICON:
			if app.ENABLE_SPECIAL_INVENTORY_SYSTEM:
				if not self.inven or not self.invenSpecial:
					return
			else:
				if not self.inven:
					return

			lock_idx = self.slotIndex
			page = self.inven.GetInventoryPageIndex()
			if app.ENABLE_SPECIAL_INVENTORY_SYSTEM:
				special_page = self.invenSpecial.GetInventoryPageIndex()

			if (page * player.INVENTORY_PAGE_SIZE) <= lock_idx < ((page + 1) * player.INVENTORY_PAGE_SIZE):
				lock_idx = lock_idx - (page * player.INVENTORY_PAGE_SIZE)

			if app.ENABLE_SPECIAL_INVENTORY_SYSTEM:
				if self.invenSpecial.GetInventoryType() == 0:
					if (item.SKILL_BOOK_INVENTORY_SLOT_START + (special_page * SPECIAL_INVENTORY_PAGE_SIZE)) <= lock_idx < (item.SKILL_BOOK_INVENTORY_SLOT_START + (((special_page + 1) * SPECIAL_INVENTORY_PAGE_SIZE))):
						lock_idx = lock_idx - (item.SKILL_BOOK_INVENTORY_SLOT_START + (special_page * SPECIAL_INVENTORY_PAGE_SIZE))
						self.invenSpecial.wndItem.SetCantMouseEventSlot(lock_idx)

				if self.invenSpecial.GetInventoryType() == 1:
					if (item.UPGRADE_ITEMS_INVENTORY_SLOT_START + (special_page * SPECIAL_INVENTORY_PAGE_SIZE)) <= lock_idx < (item.UPGRADE_ITEMS_INVENTORY_SLOT_START + (((special_page + 1) * SPECIAL_INVENTORY_PAGE_SIZE))):
						lock_idx = lock_idx - (item.UPGRADE_ITEMS_INVENTORY_SLOT_START + (special_page * SPECIAL_INVENTORY_PAGE_SIZE))
						self.invenSpecial.wndItem.SetCantMouseEventSlot(lock_idx)

				if self.invenSpecial.GetInventoryType() == 2:
					if (item.STONE_INVENTORY_SLOT_START + (special_page * SPECIAL_INVENTORY_PAGE_SIZE)) <= lock_idx < (item.STONE_INVENTORY_SLOT_START + (((special_page + 1) * SPECIAL_INVENTORY_PAGE_SIZE))):
						lock_idx = lock_idx - (item.STONE_INVENTORY_SLOT_START + (special_page * SPECIAL_INVENTORY_PAGE_SIZE))
						self.invenSpecial.wndItem.SetCantMouseEventSlot(lock_idx)

				if self.invenSpecial.GetInventoryType() == 3:
					if (item.GIFT_BOX_INVENTORY_SLOT_START + (special_page * SPECIAL_INVENTORY_PAGE_SIZE)) <= lock_idx < (item.GIFT_BOX_INVENTORY_SLOT_START + (((special_page + 1) * SPECIAL_INVENTORY_PAGE_SIZE))):
						lock_idx = lock_idx - (item.GIFT_BOX_INVENTORY_SLOT_START + (special_page * SPECIAL_INVENTORY_PAGE_SIZE))
						self.invenSpecial.wndItem.SetCantMouseEventSlot(lock_idx)

			self.inven.wndItem.SetCantMouseEventSlot(self.slotIndex)
			if app.ENABLE_SPECIAL_INVENTORY_SYSTEM:
				self.invenSpecial.wndItem.SetCantMouseEventSlot(self.slotIndex)
		else:
			pass

	def OnRecv(self):
		if self.questionDialog:
			return

		questionDialog = uiCommon.QuestionDialog()
		questionDialog.SetText(localeInfo.LUCKY_BOX_DIALOG_RECV_TEXT)
		questionDialog.SetAcceptEvent(ui.__mem_func__(self.__popUpDialogAccept))
		questionDialog.SetCancelEvent(ui.__mem_func__(self.__popUpDialogCancel))
		questionDialog.type = player.LUCKY_BOX_ACTION_RECEIVE
		questionDialog.Open()
		self.questionDialog = questionDialog

	def OnRetry(self):
		if self.questionDialog:
			return

		questionDialog = uiCommon.QuestionDialog()
		questionDialog.SetText(localeInfo.LUCKY_BOX_DIALOG_RETRY_TEXT)
		questionDialog.SetAcceptEvent(ui.__mem_func__(self.__popUpDialogAccept))
		questionDialog.SetCancelEvent(ui.__mem_func__(self.__popUpDialogCancel))
		questionDialog.type = player.LUCKY_BOX_ACTION_RETRY
		questionDialog.Open()
		self.questionDialog = questionDialog

	def OverInItem(self):
		if self.tooltipItem:
			self.tooltipItem.ClearToolTip()

			metinSlot = [0 for i in range(player.METIN_SOCKET_MAX_NUM)]
			attrSlot = [(0, 0) for i in range(player.ATTRIBUTE_SLOT_MAX_NUM)]

			apply_random_list = []
			if app.ENABLE_APPLY_RANDOM:
				for i in range(player.APPLY_RANDOM_SLOT_MAX_NUM):
					apply_random_list.append((0, 0))

			minmax_list = []
			if app.ENABLE_ITEM_VALUE10:
				for i in range(player.MIN_MAX_VALUE_MAX_NUM):
					minmax_list.append(0)

			if app.ENABLE_SET_ITEM:
				setValue = 0

			if app.ENABLE_REFINE_ELEMENT:
				refine_element = 0

			self.tooltipItem.AddItemData(self.vnum, metinSlot, attrSlot, 0, 0, player.INVENTORY, -1, apply_random_list = apply_random_list, minmax_list = minmax_list, set_value = setValue, refine_element = refine_element)

	def OverOutItem(self):
		if self.tooltipItem:
			self.tooltipItem.HideToolTip()

	def SetItemToolTip(self, tooltip):
		self.tooltipItem = tooltip

	if app.WJ_ENABLE_TRADABLE_ICON:
		def BindInterface(self, interface):
			from _weakref import proxy
			self.interface = proxy(interface)

		def SetInven(self, inven):
			self.inven = inven

		if app.ENABLE_SPECIAL_INVENTORY_SYSTEM:
			def SetSpecialInven(self, invenSpecial):
				self.invenSpecial = invenSpecial

		def SetTop(self):
			if not self.interface:
				return

			self.interface.SetOnTopWindow(player.ON_TOP_WND_LUCKY_BOX)
			self.interface.RefreshMarkInventoryBag()

	def ShowLuckyBoxWindow(self, dwItemVnum, byItemCount, iNeedMoney, wSlotIndex):
		self.vnum = dwItemVnum
		self.slotIndex = wSlotIndex

		self.RewardItemSlot.SetItemSlot(0, dwItemVnum, byItemCount)
		self.NeedMoney.SetText(localeInfo.NumberToMoneyString(iNeedMoney))

		self.__ShowDialog()

	def __popUpDialogAccept(self):
		if self.questionDialog:
			player.SendLuckyBoxAction(self.questionDialog.type)

			if self.questionDialog.type == player.LUCKY_BOX_ACTION_RECEIVE:
				self.Close()

			self.__popUpDialogCancel()

	def __popUpDialogCancel(self):
		if self.questionDialog:
			self.questionDialog.Close()
			self.questionDialog = None

	def __ShowDialog(self):
		ui.ScriptWindow.Show(self)
		self.SetTop()
