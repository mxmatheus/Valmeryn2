import ui
import mouseModule
import net
import app
import snd
import item
import player
import chat
import uiAttachMetin
import uiPrivateShopBuilder
import localeInfo
import constInfo
import m2Info
import ime
import wndMgr
import uiToolTip

if app.ENABLE_PREMIUM_PRIVATE_SHOP:
	import uiPrivateShop
	import privateShop

if app.ENABLE_SPECIAL_INVENTORY_SYSTEM:
	import uiSpecialInventory

ITEM_FLAG_APPLICABLE = 1 << 14

class CostumeWindow(ui.ScriptWindow):
	def __init__(self, wndEquip):
		import exception

		if not wndEquip:
			exception.Abort("wndEquip parameter must be set to InventoryWindow")
			return

		ui.ScriptWindow.__init__(self)

		self.isLoaded = 0
		self.wndEquip = wndEquip;

		if app.ENABLE_HIDE_COSTUME_SYSTEM:
			self.visibleBtnList = []
			self.visibleSlotList = []

		self.__LoadWindow()

	def __del__(self):
		ui.ScriptWindow.__del__(self)

	def Show(self):
		self.__LoadWindow()
		self.RefreshCostumeSlot()

		ui.ScriptWindow.Show(self)

	def Close(self):
		self.Hide()

	def __LoadWindow(self):
		if self.isLoaded == 1:
			return

		self.isLoaded = 1

		try:
			pyScrLoader = ui.PythonScriptLoader()
			pyScrLoader.LoadScriptFile(self, "UIScript/CostumeWindow.py")
		except:
			import exception
			exception.Abort("CostumeWindow.LoadWindow.LoadObject")

		try:
			wndEquip = self.GetChild("CostumeSlot")
			self.GetChild("TitleBar").SetCloseEvent(ui.__mem_func__(self.Close))

			if app.ENABLE_HIDE_COSTUME_SYSTEM:
				self.visibleBtnList.append(self.GetChild("BodyToolTipButton")) ## 0
				self.visibleBtnList.append(self.GetChild("HairToolTipButton")) ## 1
				self.visibleBtnList.append(self.GetChild("AcceToolTipButton")) ## 2
				self.visibleBtnList.append(self.GetChild("WeaponToolTipButton")) ## 3
				self.visibleBtnList.append(self.GetChild("AuraToolTipButton")) ## 4

				self.visibleSlotList.append(self.GetChild("VisibleBodySlotImg")) ## 0
				self.visibleSlotList.append(self.GetChild("VisibleHairSlotImg")) ## 1
				self.visibleSlotList.append(self.GetChild("VisibleAcceSlotImg")) ## 2
				self.visibleSlotList.append(self.GetChild("VisibleWeaponSlotImg")) ## 3
				self.visibleSlotList.append(self.GetChild("VisibleAuraSlotImg")) ## 4

		except:
			import exception
			exception.Abort("CostumeWindow.LoadWindow.BindObject")

		## Equipment
		wndEquip.SetOverInItemEvent(ui.__mem_func__(self.wndEquip.OverInItem))
		wndEquip.SetOverOutItemEvent(ui.__mem_func__(self.wndEquip.OverOutItem))
		wndEquip.SetUnselectItemSlotEvent(ui.__mem_func__(self.wndEquip.UseItemSlot))
		wndEquip.SetUseSlotEvent(ui.__mem_func__(self.wndEquip.UseItemSlot))
		wndEquip.SetSelectEmptySlotEvent(ui.__mem_func__(self.wndEquip.SelectEmptySlot))
		wndEquip.SetSelectItemSlotEvent(ui.__mem_func__(self.wndEquip.SelectItemSlot))

		self.wndEquip = wndEquip

		if app.ENABLE_HIDE_COSTUME_SYSTEM:
			self.visibleBtnList[0].SetToggleUpEvent(ui.__mem_func__(self.VisibleCostume), 1, 0)
			self.visibleBtnList[0].SetToggleDownEvent(ui.__mem_func__(self.VisibleCostume), 1, 1)

			self.visibleBtnList[1].SetToggleUpEvent(ui.__mem_func__(self.VisibleCostume), 2, 0)
			self.visibleBtnList[1].SetToggleDownEvent(ui.__mem_func__(self.VisibleCostume), 2, 1)

			if app.ENABLE_ACCE_COSTUME_SYSTEM:
				self.visibleBtnList[2].SetToggleUpEvent(ui.__mem_func__(self.VisibleCostume), 3, 0)
				self.visibleBtnList[2].SetToggleDownEvent(ui.__mem_func__(self.VisibleCostume), 3, 1)

			if app.ENABLE_WEAPON_COSTUME_SYSTEM:
				self.visibleBtnList[3].SetToggleUpEvent(ui.__mem_func__(self.VisibleCostume), 4, 0)
				self.visibleBtnList[3].SetToggleDownEvent(ui.__mem_func__(self.VisibleCostume), 4, 1)

			if app.ENABLE_AURA_COSTUME_SYSTEM:
				self.visibleBtnList[4].SetToggleUpEvent(ui.__mem_func__(self.VisibleCostume), 5, 0)
				self.visibleBtnList[4].SetToggleDownEvent(ui.__mem_func__(self.VisibleCostume), 5, 1)

			for slot in range(5):
				self.visibleSlotList[slot].Hide()

	def RefreshCostumeSlot(self):
		getItemVNum = player.GetItemIndex

		for i in range(2):
			slotNumber = player.NEW_EQUIPMENT_SLOT_START + i
			self.wndEquip.SetItemSlot(slotNumber, getItemVNum(slotNumber), 0)

		for i in range(6):
			slotNumber = item.COSTUME_SLOT_START + i
			self.wndEquip.SetItemSlot(slotNumber, getItemVNum(slotNumber), 0)

			if app.ENABLE_CHANGE_LOOK_SYSTEM:
				if not player.GetChangeLookVnum(player.EQUIPMENT, slotNumber) == 0:
					self.wndEquip.SetSlotCoverImage(slotNumber, "icon/item/ingame_convert_mark.tga")
				else:
					self.wndEquip.EnableSlotCoverImage(slotNumber, False)

		if app.ENABLE_WEAPON_COSTUME_SYSTEM:
			self.wndEquip.SetItemSlot(item.COSTUME_SLOT_WEAPON, getItemVNum(item.COSTUME_SLOT_WEAPON), 0)

			if app.ENABLE_CHANGE_LOOK_SYSTEM:
				if not player.GetChangeLookVnum(player.EQUIPMENT, item.COSTUME_SLOT_WEAPON) == 0:
					self.wndEquip.SetSlotCoverImage(item.COSTUME_SLOT_WEAPON, "icon/item/ingame_convert_mark.tga")
				else:
					self.wndEquip.EnableSlotCoverImage(item.COSTUME_SLOT_WEAPON, False)

		self.wndEquip.RefreshSlot()

	if app.ENABLE_HIDE_COSTUME_SYSTEM:
		def RefreshVisibleCostume(self):
			body = m2Info.HIDDEN_BODY_COSTUME
			self.SetHideEvent(0, body)

			hair = m2Info.HIDDEN_HAIR_COSTUME
			self.SetHideEvent(1, hair)

			if app.ENABLE_ACCE_COSTUME_SYSTEM:
				acce = m2Info.HIDDEN_ACCE_COSTUME
				self.SetHideEvent(2, acce)

			if app.ENABLE_WEAPON_COSTUME_SYSTEM:
				weapon = m2Info.HIDDEN_WEAPON_COSTUME
				self.SetHideEvent(3, weapon)

			if app.ENABLE_AURA_COSTUME_SYSTEM:
				aura = m2Info.HIDDEN_AURA_COSTUME
				self.SetHideEvent(4, aura)

		def SetHideEvent(self, slot, hide = False):
			if hide:
				self.visibleBtnList[slot].SetToolTipText(localeInfo.SHOW_COSTUME)
				self.visibleBtnList[slot].SetUpVisual("d:/ymir work/ui/game/costume/eye_closed_01.tga")
				self.visibleBtnList[slot].SetOverVisual("d:/ymir work/ui/game/costume/eye_closed_02.tga")
				self.visibleBtnList[slot].SetDownVisual("d:/ymir work/ui/game/costume/eye_closed_02.tga")
				self.visibleSlotList[slot].Show()
			else:
				self.visibleBtnList[slot].SetToolTipText(localeInfo.HIDE_COSTUME)
				self.visibleBtnList[slot].SetUpVisual("d:/ymir work/ui/game/costume/eye_normal_01.tga")
				self.visibleBtnList[slot].SetOverVisual("d:/ymir work/ui/game/costume/eye_normal_02.tga")
				self.visibleBtnList[slot].SetDownVisual("d:/ymir work/ui/game/costume/eye_normal_02.tga")
				self.visibleSlotList[slot].Hide()

		def VisibleCostume(self, part, hidden):
			net.SendChatPacket("/hide_costume %d %d" % (part, hidden))

class BeltInventoryWindow(ui.ScriptWindow):
	def __init__(self, wndEquip):
		import exception

		if not wndEquip:
			exception.Abort("wndEquip parameter must be set to InventoryWindow")
			return

		ui.ScriptWindow.__init__(self)

		self.isLoaded = 0
		self.wndEquip = wndEquip;

		self.wndBeltInventoryLayer = None
		self.wndBeltInventorySlot = None
		self.expandBtn = None
		if not app.ENABLE_BELT_INVENTORY_RENEWAL:
			self.minBtn = None

		self.__LoadWindow()

	def __del__(self):
		ui.ScriptWindow.__del__(self)

	def Show(self, openBeltSlot = False):
		self.__LoadWindow()
		self.RefreshSlot()

		ui.ScriptWindow.Show(self)

		if app.ENABLE_BELT_INVENTORY_RENEWAL:
			if not self.IsOpeningInventory():
				self.CloseInventory()
		else:
			if openBeltSlot:
				self.OpenInventory()
			else:
				self.CloseInventory()

		self.SetTop()

	def Close(self):
		if app.ENABLE_BELT_INVENTORY_RENEWAL:
			self.expandBtn.Hide()
		else:
			self.Hide()

	def IsOpeningInventory(self):
		return self.wndBeltInventoryLayer.IsShow()

	def OpenInventory(self):
		if app.ENABLE_BELT_INVENTORY_RENEWAL:
			self.AddFlag("movable")
			bx, by = self.GetBasePosition()
			self.SetPosition(bx, by)

		self.wndBeltInventoryLayer.Show()
		self.expandBtn.Hide()

		if localeInfo.IsARABIC() == 0:
			self.AdjustPositionAndSize()
		else:
			self.AdjustPositionAndSizeAE()

	def CloseInventory(self):
		self.wndBeltInventoryLayer.Hide()
		if app.ENABLE_BELT_INVENTORY_RENEWAL:
			self.AddFlag("not_move")
			if self.wndEquip.IsShow():
				self.expandBtn.Show()
		else:
			self.expandBtn.Show()

		if localeInfo.IsARABIC() == 0:
			self.AdjustPositionAndSize()
		else:
			self.AdjustPositionAndSizeAE()

	def GetBasePosition(self):
		x, y = self.wndEquip.GetGlobalPosition()
		if app.ENABLE_BELT_INVENTORY_RENEWAL:
			return x - 212, y + 51
		else:
			return x - 148, y + 65

	if localeInfo.IsARABIC():
		def AdjustPositionAndSizeAE(self):
			bx, by = self.GetBasePosition()

			if self.IsOpeningInventory():
				self.SetPosition(bx, by);
				self.wndBeltInventoryLayer.SetPosition(self.ORIGINAL_WIDTH-5, 0)
			else:
				self.SetPosition(bx + 140, by);
				self.wndBeltInventoryLayer.SetPosition(self.ORIGINAL_WIDTH - 10, 0)
				self.expandBtn.SetPosition(self.ORIGINAL_WIDTH + 1, 15);

	def AdjustPositionAndSize(self):
		bx, by = self.GetBasePosition()

		if self.IsOpeningInventory():
			if not app.ENABLE_BELT_INVENTORY_RENEWAL:
				self.SetPosition(bx, by)
			self.SetSize(self.ORIGINAL_WIDTH, self.GetHeight())

		else:
			if app.ENABLE_BELT_INVENTORY_RENEWAL:
				self.SetPosition(bx + 202, by);
			else:
				self.SetPosition(bx + 138, by);
			self.SetSize(10, self.GetHeight())

	def __LoadWindow(self):
		if self.isLoaded == 1:
			return

		self.isLoaded = 1

		try:
			pyScrLoader = ui.PythonScriptLoader()
			pyScrLoader.LoadScriptFile(self, "UIScript/BeltInventoryWindow.py")
		except:
			import exception
			exception.Abort("CostumeWindow.LoadWindow.LoadObject")

		try:
			self.ORIGINAL_WIDTH = self.GetWidth()
			wndBeltInventorySlot = self.GetChild("BeltInventorySlot")
			self.wndBeltInventoryLayer = self.GetChild("BeltInventoryLayer")
			self.expandBtn = self.GetChild("ExpandBtn")
			if app.ENABLE_BELT_INVENTORY_RENEWAL:
				self.AddFlag("limit")
				self.wndBeltInventoryLayer.Hide()
			else:
				self.minBtn = self.GetChild("MinimizeBtn")

			self.expandBtn.SetEvent(ui.__mem_func__(self.OpenInventory))
			if app.ENABLE_BELT_INVENTORY_RENEWAL:
				self.wndBeltInventoryLayer.SetCloseEvent(ui.__mem_func__(self.CloseInventory))
			else:
				self.minBtn.SetEvent(ui.__mem_func__(self.CloseInventory))

			for i in range(item.BELT_INVENTORY_SLOT_COUNT):
				slotNumber = item.BELT_INVENTORY_SLOT_START + i
				wndBeltInventorySlot.SetCoverButton(slotNumber,
					"d:/ymir work/ui/game/quest/slot_button_01.sub",\
					"d:/ymir work/ui/game/quest/slot_button_01.sub",\
					"d:/ymir work/ui/game/quest/slot_button_01.sub",\
					"d:/ymir work/ui/game/belt_inventory/slot_disabled.tga", False, False)

		except:
			import exception
			exception.Abort("CostumeWindow.LoadWindow.BindObject")

		## Equipment
		wndBeltInventorySlot.SetOverInItemEvent(ui.__mem_func__(self.wndEquip.OverInItem))
		wndBeltInventorySlot.SetOverOutItemEvent(ui.__mem_func__(self.wndEquip.OverOutItem))
		wndBeltInventorySlot.SetUnselectItemSlotEvent(ui.__mem_func__(self.wndEquip.UseItemSlot))
		wndBeltInventorySlot.SetUseSlotEvent(ui.__mem_func__(self.wndEquip.UseItemSlot))
		wndBeltInventorySlot.SetSelectEmptySlotEvent(ui.__mem_func__(self.wndEquip.SelectEmptySlot))
		wndBeltInventorySlot.SetSelectItemSlotEvent(ui.__mem_func__(self.wndEquip.SelectItemSlot))

		## MT-436 slot bug fix
		self.wndBeltInventorySlot = wndBeltInventorySlot

	def RefreshSlot(self):
		getItemVNum = player.GetItemIndex

		for i in range(item.BELT_INVENTORY_SLOT_COUNT):
			slotNumber = item.BELT_INVENTORY_SLOT_START + i
			if app.ENABLE_BELT_INVENTORY_RENEWAL:
				count = player.GetItemCount(slotNumber)
				if count <= 1:
					count = 0
				self.wndBeltInventorySlot.SetItemSlot(slotNumber, getItemVNum(slotNumber), count)
			else:
				self.wndBeltInventorySlot.SetItemSlot(slotNumber, getItemVNum(slotNumber), player.GetItemCount(slotNumber))
			self.wndBeltInventorySlot.SetAlwaysRenderCoverButton(slotNumber, True)

			avail = "0"

			if player.IsAvailableBeltInventoryCell(slotNumber):
				self.wndBeltInventorySlot.EnableCoverButton(slotNumber)
			else:
				self.wndBeltInventorySlot.DisableCoverButton(slotNumber)

		self.wndBeltInventorySlot.RefreshSlot()

	def OnTop(self):
		if self.wndEquip:
			self.wndEquip.SetClickBeltInventory(True)
			self.wndEquip.SetTop()

class EquipmentDialog(ui.ScriptWindow):
	tooltipItem = None
	wndCostume = None
	wndEquip = None
	wndBelt = None

	isLoaded = 0
	isOpenedCostumeWindowWhenClosingInventory = 0
	isOpenedBeltWindowWhenClosingInventory = 0

	interface = None

	if app.ENABLE_PREMIUM_PRIVATE_SHOP:
		wndPrivateShop = None
		wndPrivateShopSearch = None

	if app.ENABLE_SPECIAL_INVENTORY_SYSTEM:
		wndSpecialInventory = None

	def __init__(self):
		ui.ScriptWindow.__init__(self)

		self.inventoryPageIndex = 0
		self.isOpenedBeltWindowWhenClosingInventory = 0
		self.__LoadWindow()
		
		self.IsClickBeltInventory = False

	def __del__(self):
		ui.ScriptWindow.__del__(self)

	def SetClickBeltInventory(self, isclick):
		self.IsClickBeltInventory = isclick

	def Show(self):
		self.__LoadWindow()

		ui.ScriptWindow.Show(self)

		if self.isOpenedCostumeWindowWhenClosingInventory and self.wndCostume:
			self.wndCostume.Show()

		if self.wndBelt:
			self.wndBelt.Show(self.isOpenedBeltWindowWhenClosingInventory)

	def BindInterfaceClass(self, interface):
		from _weakref import proxy
		self.interface = proxy(interface)

	def __LoadWindow(self):
		if self.isLoaded == 1:
			return

		self.isLoaded = 1

		try:
			PythonScriptLoader = ui.PythonScriptLoader()
			PythonScriptLoader.LoadScriptFile(self, "UIScript/equipmentdialog.py")

			wndEquip = self.GetChild("equipment_slot")
			wndUnique = self.GetChild("unique_slot")
			self.board = self.GetChild("Board")
			page1 = self.GetChild("tab_btn_01")
			page2 = self.GetChild("tab_btn_02")
			self.mallButton = self.GetChild2("mall_button")
			self.DSSButton = self.GetChild2("dragon_soul_button")
			self.costumeButton = self.GetChild2("costume_button")
			if app.ENABLE_PREMIUM_PRIVATE_SHOP:
				self.InventoryShopButton = self.GetChild2("premium_private_shop_button")
			if app.ENABLE_SPECIAL_INVENTORY_SYSTEM:
				self.SpecialInventoryButton = self.GetChild2("special_inventory_button")

			self.toolTip = uiToolTip.ToolTip()
			self.toolTip.ClearToolTip()

			self.equipmentTab = []
			self.equipmentTab.append(self.GetChild("tab_btn_01"))
			self.equipmentTab.append(self.GetChild("tab_btn_02"))

			# Belt Inventory Window
			self.wndBelt = None

			if app.ENABLE_NEW_EQUIPMENT_SYSTEM:
				self.wndBelt = BeltInventoryWindow(self)

		except:
			import exception
			exception.Abort("EquipmentDialog.LoadDialog.BindObject")

		wndEquip.SetOverInItemEvent(ui.__mem_func__(self.OverInItem))
		wndEquip.SetOverOutItemEvent(ui.__mem_func__(self.OverOutItem))
		wndEquip.SetSelectEmptySlotEvent(ui.__mem_func__(self.SelectEmptySlot))
		wndEquip.SetSelectItemSlotEvent(ui.__mem_func__(self.SelectItemSlot))
		wndEquip.SetUnselectItemSlotEvent(ui.__mem_func__(self.UseItemSlot))
		wndEquip.SetUseSlotEvent(ui.__mem_func__(self.UseItemSlot))

		wndUnique.SetOverInItemEvent(ui.__mem_func__(self.OverInItem))
		wndUnique.SetOverOutItemEvent(ui.__mem_func__(self.OverOutItem))
		wndUnique.SetSelectEmptySlotEvent(ui.__mem_func__(self.SelectEmptySlot))
		wndUnique.SetSelectItemSlotEvent(ui.__mem_func__(self.SelectItemSlot))
		wndUnique.SetUnselectItemSlotEvent(ui.__mem_func__(self.UseItemSlot))
		wndUnique.SetUseSlotEvent(ui.__mem_func__(self.UseItemSlot))

		self.board.SetCloseEvent(ui.__mem_func__(self.Close))

		## AttachMetinDialog
		self.attachMetinDialog = uiAttachMetin.AttachMetinDialog()
		self.attachMetinDialog.Hide()

		self.wndEquip = wndEquip
		self.wndUnique = wndUnique
		self.page1 = page1
		self.page2 = page2

		self.equipmentTab[0].SetEvent(lambda arg=0: self.SetEquipmentPage(arg))
		self.equipmentTab[1].SetEvent(lambda arg=1: self.SetEquipmentPage(arg))
		self.equipmentTab[0].Down()
		self.equipmentTab[0].Hide()
		self.equipmentTab[1].Hide()
		self.equipmentPageIndex = 0

		## MallButton
		if self.mallButton:
			self.mallButton.SetEvent(ui.__mem_func__(self.ClickMallButton))

		## DSSButton
		if self.DSSButton:
			self.DSSButton.SetEvent(ui.__mem_func__(self.ClickDSSButton))

		## CostumeButton
		if self.costumeButton:
			self.costumeButton.SetEvent(ui.__mem_func__(self.ClickCostumeButton))

		## PrivateShopButton
		if app.ENABLE_PREMIUM_PRIVATE_SHOP:
			if self.InventoryShopButton:
				self.InventoryShopButton.SetEvent(ui.__mem_func__(self.TogglePrivateShopPanelWindow))

		## SpecialInventoryButton
		if app.ENABLE_SPECIAL_INVENTORY_SYSTEM:
			if self.SpecialInventoryButton:
				self.SpecialInventoryButton.SetEvent(ui.__mem_func__(self.ToggleSpecialInventoryWindow))

		self.wndCostume = None

		self.SetEquipmentPage(0)
		self.RefreshItemSlot()

	def Destroy(self):
		self.ClearDictionary()

		self.attachMetinDialog.Destroy()
		self.attachMetinDialog = 0

		self.board = None
		self.wndUnique = None
		self.wndEquip = 0
		self.mallButton = None
		self.DSSButton = None
		self.interface = None
		self.tooltipItem = None
		self.page1 = 0
		self.page2 = 0
		if app.ENABLE_PREMIUM_PRIVATE_SHOP:
			self.InventoryShopButton = None

		if app.ENABLE_SPECIAL_INVENTORY_SYSTEM:
			self.SpecialInventoryButton = None

		if self.wndCostume:
			self.wndCostume.Destroy()
			self.wndCostume = 0

		if self.wndBelt:
			self.wndBelt.Destroy()
			self.wndBelt = None

		self.equipmentTab = []

	def Hide(self):
		if None != self.tooltipItem:
			self.tooltipItem.HideToolTip()

		if self.wndCostume:
			self.isOpenedCostumeWindowWhenClosingInventory = self.wndCostume.IsShow()
			self.wndCostume.Close()

		if self.wndBelt:
			self.isOpenedBeltWindowWhenClosingInventory = self.wndBelt.IsOpeningInventory()
			self.wndBelt.Close()

		wndMgr.Hide(self.hWnd)

	def Close(self):
		self.Hide()

	def SetEquipmentPage(self, page):
		self.equipmentTab[self.equipmentPageIndex].SetUp()
		self.equipmentPageIndex = page
		self.equipmentTab[self.equipmentPageIndex].Down()
		if page == 0:
			self.page1.Show()
		elif page == 1:
			self.page2.Show()
		else:
			self.page1.Hide()
			self.page2.Hide()

		self.RefreshEquipSlotWindow()

	def ClickMallButton(self):
		if self.interface.dlgPassword.IsShow():
			self.interface.dlgPassword.CloseDialog()
		else:
			net.SendChatPacket("/click_mall")

	## DSSButton
	def ClickDSSButton(self):
		self.interface.ToggleDragonSoulWindow()

	if app.ENABLE_PREMIUM_PRIVATE_SHOP:
		def TogglePrivateShopPanelWindow(self):
			if not player.IsObserverMode():
				if not self.wndPrivateShop.RequestOpen():
					self.wndPrivateShop.Close()

	if app.ENABLE_SPECIAL_INVENTORY_SYSTEM:
		def ToggleSpecialInventoryWindow(self):
			if not player.IsObserverMode():
				if not self.interface.wndSpecialInventory.IsShow():
					self.interface.wndSpecialInventory.Show()
					self.interface.wndSpecialInventory.SetTop()
				else:
					self.interface.wndSpecialInventory.OverOutItem()
					self.interface.wndSpecialInventory.Close()

		def OpenSpecialInventoryWindow(self, category = 0):
			if not player.IsObserverMode():
				if not self.interface.wndSpecialInventory.IsShow():
					self.interface.wndSpecialInventory.Show()
					self.interface.wndSpecialInventory.SetTop()
					self.interface.wndSpecialInventory.SetInventoryType(category)

	def ClickCostumeButton(self):
		if self.wndCostume:
			if self.wndCostume.IsShow():
				self.wndCostume.Hide()
			else:
				self.wndCostume.Show()
		else:
			self.wndCostume = CostumeWindow(self)
			self.wndCostume.Show()

	def ShowCostumeInventory(self):
		if self.wndCostume:
			if not self.wndCostume.IsShow():
				self.wndCostume.Show()
		else:
			self.wndCostume = CostumeWindow(self)
			self.wndCostume.Show()

	def __InventoryLocalSlotPosToGlobalSlotPos(self, local):
		if player.IsEquipmentSlot(local) or player.IsCostumeSlot(local) or (player.IsBeltInventorySlot(local)):
			return local

		return self.inventoryPageIndex * player.INVENTORY_PAGE_SIZE + local

	def GetInventoryPageIndex(self):
		return self.inventoryPageIndex

	def RefreshEquipSlotWindow(self):
		getItemVNum = player.GetItemIndex
		getItemCount = player.GetItemCount
		setItemVNum = self.wndEquip.SetItemSlot
		for i in range(player.EQUIPMENT_PAGE_COUNT):
			slotNumber = player.EQUIPMENT_SLOT_START + i
			itemCount = getItemCount(slotNumber)
			if itemCount <= 1:
				itemCount = 0
			setItemVNum(slotNumber, getItemVNum(slotNumber), itemCount)
			self.wndUnique.SetItemSlot(slotNumber, getItemVNum(slotNumber), 0)

			if app.ENABLE_CHANGE_LOOK_SYSTEM:
				if not player.GetChangeLookVnum(player.EQUIPMENT, slotNumber) == 0:
					self.wndEquip.SetSlotCoverImage(slotNumber, "icon/item/ingame_convert_mark.tga")
				else:
					self.wndEquip.EnableSlotCoverImage(slotNumber, False)

		if app.ENABLE_NEW_EQUIPMENT_SYSTEM:
			for i in range(player.NEW_EQUIPMENT_SLOT_COUNT):
				slotNumber = player.NEW_EQUIPMENT_SLOT_START + i
				itemCount = getItemCount(slotNumber)
				if itemCount <= 1:
					itemCount = 0
				setItemVNum(slotNumber, getItemVNum(slotNumber), itemCount)

		self.wndUnique.RefreshSlot()
		self.wndEquip.RefreshSlot()

		if self.wndBelt:
			self.wndBelt.RefreshSlot()

		if self.wndCostume:
			self.wndCostume.RefreshCostumeSlot()

	def RefreshItemSlot(self):
		self.RefreshEquipSlotWindow()

	def SetEquipmentToolTip(self, tooltipItem):
		self.tooltipItem = tooltipItem

	def SetItemToolTip(self, tooltipItem):
		self.tooltipItem = tooltipItem

	## Slot Event
	def SelectEmptySlot(self, selectedSlotPos):
		if constInfo.GET_ITEM_QUESTION_DIALOG_STATUS() == 1:
			return

		selectedSlotPos = self.__InventoryLocalSlotPosToGlobalSlotPos(selectedSlotPos)

		if mouseModule.mouseController.isAttached():
			attachedSlotType = mouseModule.mouseController.GetAttachedType()
			attachedSlotPos = mouseModule.mouseController.GetAttachedSlotNumber()
			attachedItemCount = mouseModule.mouseController.GetAttachedItemCount()
			attachedItemIndex = mouseModule.mouseController.GetAttachedItemIndex()

			if player.SLOT_TYPE_INVENTORY == attachedSlotType:
				if attachedSlotPos >= player.DRAGON_SOUL_EQUIPMENT_SLOT_START and attachedSlotPos < player.DRAGON_SOUL_EQUIPMENT_SLOT_END:
					mouseModule.mouseController.DeattachObject()
					return

				self.__SendMoveItemPacket(attachedSlotPos, selectedSlotPos, attachedItemCount)

			mouseModule.mouseController.DeattachObject()

	def SelectItemSlot(self, itemSlotIndex):
		if constInfo.GET_ITEM_QUESTION_DIALOG_STATUS() == 1:
			return

		## 2021.02.01 - Prevent unequipping an item while acting emotion.
		if player.IsActingEmotion():
			return

		itemSlotIndex = self.__InventoryLocalSlotPosToGlobalSlotPos(itemSlotIndex)

		if mouseModule.mouseController.isAttached():
			attachedSlotType = mouseModule.mouseController.GetAttachedType()
			attachedSlotPos = mouseModule.mouseController.GetAttachedSlotNumber()
			attachedItemVID = mouseModule.mouseController.GetAttachedItemIndex()

			if player.SLOT_TYPE_INVENTORY == attachedSlotType:
				self.__DropSrcItemToDestItemInInventory(attachedItemVID, attachedSlotPos, itemSlotIndex)

			mouseModule.mouseController.DeattachObject()
		else:
			curCursorNum = app.GetCursor()

			if app.IsPressed(app.DIK_LALT):
				link = player.GetItemLink(itemSlotIndex)
				ime.PasteString(link)

			elif app.IsPressed(app.DIK_LCONTROL):
				itemIndex = player.GetItemIndex(itemSlotIndex)

				if item.CanAddToQuickSlotItem(itemIndex):
					player.RequestAddToEmptyLocalQuickSlot(player.SLOT_TYPE_INVENTORY, itemSlotIndex)
				else:
					chat.AppendChat(chat.CHAT_TYPE_INFO, localeInfo.QUICKSLOT_REGISTER_DISABLE_ITEM)
			else:
				selectedItemVNum = player.GetItemIndex(itemSlotIndex)
				itemCount = player.GetItemCount(itemSlotIndex)

				selectedItemVNum = player.GetItemIndex(itemSlotIndex)
				itemCount = player.GetItemCount(itemSlotIndex)

				mouseModule.mouseController.AttachObject(self, player.SLOT_TYPE_INVENTORY, itemSlotIndex, selectedItemVNum, itemCount)

				if self.__IsUsableItemToItem(selectedItemVNum, itemSlotIndex):
					self.interface.SetUseItemMode(True)
				else:
					self.interface.SetUseItemMode(False)

				snd.PlaySound("sound/ui/pick.wav")

	def __DropSrcItemToDestItemInInventory(self, srcItemVID, srcItemSlotPos, dstItemSlotPos):
		if srcItemSlotPos == dstItemSlotPos:
			return

		player.GetItemIndex(srcItemSlotPos)
		if player.GetItemIndex(srcItemSlotPos) == player.GetItemIndex(dstItemSlotPos) \
			and (player.GetItemFlags(srcItemSlotPos) & item.ITEM_FLAG_STACKABLE) \
			and player.IsEquipmentSlot(dstItemSlotPos) == False:
			self.__SendMoveItemPacket(srcItemSlotPos, dstItemSlotPos, 0)
			return

		elif (player.GetItemFlags(srcItemSlotPos) & ITEM_FLAG_APPLICABLE) == ITEM_FLAG_APPLICABLE:
			self.__SendUseItemToItemPacket(srcItemSlotPos, dstItemSlotPos)
		else:
			if player.IsEquipmentSlot(dstItemSlotPos):
				if item.IsEquipmentVID(srcItemVID):
					self.__UseItem(srcItemSlotPos)
			else:
				self.__SendMoveItemPacket(srcItemSlotPos, dstItemSlotPos, 0)
				# net.SendItemMovePacket(srcItemSlotPos, dstItemSlotPos, 0)

	def __OnClosePopupDialog(self):
		self.pop = None

	def OverOutItem(self):
		self.wndEquip.SetUsableItem(False)
		if None != self.tooltipItem:
			self.tooltipItem.HideToolTip()

	def OverInItem(self, overSlotPos):
		overInvenSlotPos = self.__InventoryLocalSlotPosToGlobalSlotPos(overSlotPos)
		self.wndEquip.SetUsableItem(False)

		getItemVNum = player.GetItemIndex
		itemVnum = getItemVNum(overInvenSlotPos)

		if mouseModule.mouseController.isAttached():
			attachedItemType = mouseModule.mouseController.GetAttachedType()
			if player.SLOT_TYPE_INVENTORY == attachedItemType:

				attachedSlotPos = mouseModule.mouseController.GetAttachedSlotNumber()
				attachedItemVNum = mouseModule.mouseController.GetAttachedItemIndex()

				if self.__CanUseSrcItemToDstItem(attachedItemVNum, attachedSlotPos, overInvenSlotPos):
					self.wndEquip.SetUsableItem(True)
					self.ShowToolTip(overInvenSlotPos)
					return

		self.ShowToolTip(overInvenSlotPos)

	def __IsUsableItemToItem(self, srcItemVNum, srcSlotPos):
		if (player.GetItemFlags(srcSlotPos) & ITEM_FLAG_APPLICABLE) == ITEM_FLAG_APPLICABLE:
			return True

		return False

	def __CanUseSrcItemToDstItem(self, srcItemVNum, srcSlotPos, dstSlotPos):
		if srcSlotPos == dstSlotPos:
			return False

		if (player.GetItemFlags(srcSlotPos) & ITEM_FLAG_APPLICABLE) == ITEM_FLAG_APPLICABLE:
			return True

		return False

	def ShowToolTip(self, slotIndex):
		if None != self.tooltipItem:
			self.tooltipItem.SetInventoryItem(slotIndex)

	def OnTop(self):
		if None != self.tooltipItem:
			self.tooltipItem.SetTop()

		if self.wndBelt:
			if self.IsClickBeltInventory == False:
				self.wndBelt.SetTop()
			else:
				self.IsClickBeltInventory = False

	def OnPressEscapeKey(self):
		self.Close()
		return True

	def UseItemSlot(self, slotIndex):
		curCursorNum = app.GetCursor()

		if constInfo.GET_ITEM_QUESTION_DIALOG_STATUS():
			return

		## Prevent unequipping an item while acting emotion.
		if player.IsActingEmotion():
			return

		slotIndex = self.__InventoryLocalSlotPosToGlobalSlotPos(slotIndex)

		self.__UseItem(slotIndex)
		mouseModule.mouseController.DeattachObject()
		self.OverOutItem()

	def __UseItem(self, slotIndex):
		ItemVNum = player.GetItemIndex(slotIndex)
		item.SelectItem(ItemVNum)

		self.__SendUseItemPacket(slotIndex)
		# net.SendItemUsePacket(slotIndex)

	def __SendUseItemToItemPacket(self, srcSlotPos, dstSlotPos):
		if uiPrivateShopBuilder.IsBuildingPrivateShop():
			chat.AppendChat(chat.CHAT_TYPE_INFO, localeInfo.USE_ITEM_FAILURE_PRIVATE_SHOP)
			return

		if self.interface.IsShowDlgQuestionWindow():
			chat.AppendChat(chat.CHAT_TYPE_INFO, localeInfo.DONT_USE_ITEM_WHEN_SHOW_CONFIRM)
			return

		net.SendItemUseToItemPacket(srcSlotPos, dstSlotPos)

	def __SendUseItemPacket(self, slotPos):
		if uiPrivateShopBuilder.IsBuildingPrivateShop():
			chat.AppendChat(chat.CHAT_TYPE_INFO, localeInfo.USE_ITEM_FAILURE_PRIVATE_SHOP)
			return

		if self.interface.IsShowDlgQuestionWindow():
			chat.AppendChat(chat.CHAT_TYPE_INFO, localeInfo.DONT_USE_ITEM_WHEN_SHOW_CONFIRM)
			return

		net.SendItemUsePacket(slotPos)

	def __SendMoveItemPacket(self, srcSlotPos, dstSlotPos, srcItemCount):
		if uiPrivateShopBuilder.IsBuildingPrivateShop():
			chat.AppendChat(chat.CHAT_TYPE_INFO, localeInfo.MOVE_ITEM_FAILURE_PRIVATE_SHOP)
			return

		if self.interface.IsShowDlgQuestionWindow():
			chat.AppendChat(chat.CHAT_TYPE_INFO, localeInfo.DONT_USE_ITEM_WHEN_SHOW_CONFIRM)
			return

		net.SendItemMovePacket(srcSlotPos, dstSlotPos, srcItemCount)

	def SetDragonSoulRefineWindow(self, DragonSoulRefine):
		from _weakref import proxy
		self.wndDragonSoulRefine = proxy(DragonSoulRefine)

	def OnMoveWindow(self, x, y):
		if self.wndBelt:
			self.wndBelt.AdjustPositionAndSize()

	if app.ENABLE_PREMIUM_PRIVATE_SHOP:
		def BindPrivateShopClass(self, window):
			self.wndPrivateShop = window
			
		def BindPrivateShopSearchClass(self, window):
			self.wndPrivateShopSearch = window

	if app.ENABLE_HIDE_COSTUME_SYSTEM:
		def RefreshVisibleCostume(self):
			if self.wndCostume:
				self.wndCostume.RefreshVisibleCostume()
			else:
				self.wndCostume = CostumeWindow(self)
				self.wndCostume.RefreshVisibleCostume()
