import ui
import systemSetting
import net
import chat
import app
import localeInfo
import constInfo
import player
import uiPrivateShopBuilder
if app.ENABLE_GUILD_DRAGONLAIR_SYSTEM:
	import background

blockMode = 0
viewChatMode = 0

class OptionDialog(ui.ScriptWindow):
	def __init__(self):
		ui.ScriptWindow.__init__(self)
		self.__Initialize()
		self.__Load()
		self.RefreshViewChat()
		self.RefreshAlwaysShowName()
		self.RefreshShowDamage()
		self.RefreshShowSalesText()
		if app.WJ_SHOW_MOB_INFO:
			self.RefreshShowMobInfo()

	def __del__(self):
		ui.ScriptWindow.__del__(self)
		#print " -------------------------------------- DELETE GAME OPTION DIALOG"

	def __Initialize(self):
		self.titleBar = None
		self.nameColorModeButtonList = []
		self.viewTargetBoardButtonList = []
		self.pvpModeButtonDict = {}
		self.blockButtonList = []
		self.viewChatButtonList = []
		self.alwaysShowNameButtonList = []
		self.showDamageButtonList = []
		self.showsalesTextButtonList = []
		if app.WJ_SHOW_MOB_INFO:
			self.showMobInfoButtonList = []
		if app.ENABLE_LOOTING_SYSTEM:
			self.interface = None
			self.looting_system_button = None
		if app.ENABLE_LEFT_SEAT:
			self.leftSeatWaitButtonList = []
			self.leftSeatLogoutButtonList = []
			self.leftSeatWaitIndex = 0
			self.leftSeatLogoutIndex = 0

		self.IsShow = False

	def Destroy(self):
		self.ClearDictionary()

		self.__Initialize()
		#print " -------------------------------------- DESTROY GAME OPTION DIALOG"

	def __Load(self):
		self.__Load_LoadScript("UIScript/GameOptionDialog.py")
		self.__Load_BindObject()
		self.SetCenterPosition()

		# GÃ¼venli titlebar kontrolÃ¼
		if hasattr(self, 'titleBar') and self.titleBar:
			self.titleBar.SetCloseEvent(ui.__mem_func__(self.Close))

		if len(self.nameColorModeButtonList) >= 2:
			self.nameColorModeButtonList[0].SAFE_SetEvent(self.__OnClickNameColorModeNormalButton)
			self.nameColorModeButtonList[1].SAFE_SetEvent(self.__OnClickNameColorModeEmpireButton)
			self.__ClickRadioButton(self.nameColorModeButtonList, constInfo.GET_CHRNAME_COLOR_INDEX())

		if len(self.viewTargetBoardButtonList) >= 2:
			self.viewTargetBoardButtonList[0].SAFE_SetEvent(self.__OnClickTargetBoardNoViewButton)
			self.viewTargetBoardButtonList[1].SAFE_SetEvent(self.__OnClickTargetBoardViewButton)
			self.__ClickRadioButton(self.viewTargetBoardButtonList, constInfo.GET_VIEW_OTHER_EMPIRE_PLAYER_TARGET_BOARD())

		if self.pvpModeButtonDict:
			self.pvpModeButtonDict[player.PK_MODE_PEACE].SAFE_SetEvent(self.__OnClickPvPModePeaceButton)
			self.pvpModeButtonDict[player.PK_MODE_REVENGE].SAFE_SetEvent(self.__OnClickPvPModeRevengeButton)
			self.pvpModeButtonDict[player.PK_MODE_GUILD].SAFE_SetEvent(self.__OnClickPvPModeGuildButton)
			self.pvpModeButtonDict[player.PK_MODE_FREE].SAFE_SetEvent(self.__OnClickPvPModeFreeButton)

		if len(self.blockButtonList) >= 6:
			self.blockButtonList[0].SetToggleUpEvent(self.__OnClickBlockExchangeButton)
			self.blockButtonList[1].SetToggleUpEvent(self.__OnClickBlockPartyButton)
			self.blockButtonList[2].SetToggleUpEvent(self.__OnClickBlockGuildButton)
			self.blockButtonList[3].SetToggleUpEvent(self.__OnClickBlockWhisperButton)
			self.blockButtonList[4].SetToggleUpEvent(self.__OnClickBlockFriendButton)
			self.blockButtonList[5].SetToggleUpEvent(self.__OnClickBlockPartyRequestButton)
			self.blockButtonList[0].SetToggleDownEvent(self.__OnClickBlockExchangeButton)
			self.blockButtonList[1].SetToggleDownEvent(self.__OnClickBlockPartyButton)
			self.blockButtonList[2].SetToggleDownEvent(self.__OnClickBlockGuildButton)
			self.blockButtonList[3].SetToggleDownEvent(self.__OnClickBlockWhisperButton)
			self.blockButtonList[4].SetToggleDownEvent(self.__OnClickBlockFriendButton)
			self.blockButtonList[5].SetToggleDownEvent(self.__OnClickBlockPartyRequestButton)

		if len(self.viewChatButtonList) >= 2:
			self.viewChatButtonList[0].SAFE_SetEvent(self.__OnClickViewChatOnButton)
			self.viewChatButtonList[1].SAFE_SetEvent(self.__OnClickViewChatOffButton)
		if len(self.alwaysShowNameButtonList) >= 2:
			self.alwaysShowNameButtonList[0].SAFE_SetEvent(self.__OnClickAlwaysShowNameOnButton)
			self.alwaysShowNameButtonList[1].SAFE_SetEvent(self.__OnClickAlwaysShowNameOffButton)
		if len(self.showDamageButtonList) >= 2:
			self.showDamageButtonList[0].SAFE_SetEvent(self.__OnClickShowDamageOnButton)
			self.showDamageButtonList[1].SAFE_SetEvent(self.__OnClickShowDamageOffButton)
		if len(self.showsalesTextButtonList) >= 2:
			self.showsalesTextButtonList[0].SAFE_SetEvent(self.__OnClickShowSalesTextOnButton)
			self.showsalesTextButtonList[1].SAFE_SetEvent(self.__OnClickShowSalesTextOffButton)

		if app.WJ_SHOW_MOB_INFO and len(self.showMobInfoButtonList) >= 2:
			self.showMobInfoButtonList[0].SAFE_SetEvent(self.__OnClickShowMobInfoLevelButton)
			self.showMobInfoButtonList[1].SAFE_SetEvent(self.__OnClickShowMobInfoAIButton)

		if app.ENABLE_LOOTING_SYSTEM and self.looting_system_button:
			self.looting_system_button.SAFE_SetEvent(self.__OnClickLootingSystemButton)

		if app.ENABLE_LEFT_SEAT:
			for idx, btn in enumerate(self.leftSeatWaitButtonList):
				if btn:
					btn.SAFE_SetEvent(self.__OnClickLeftSeatWaitTimeButton, idx)
			if self.leftSeatWaitButtonList:
				self.__ClickRadioButton(self.leftSeatWaitButtonList, self.leftSeatWaitIndex)

			logoutIndices = [0, 1, 2, 4]
			for i, btn in enumerate(self.leftSeatLogoutButtonList):
				if btn:
					btn.SAFE_SetEvent(self.__OnClickLeftSeatLogoutTimeButton, i, logoutIndices[i])
			if self.leftSeatLogoutButtonList:
				self.__ClickRadioButton(self.leftSeatLogoutButtonList, self.leftSeatLogoutIndex)

	def __Load_LoadScript(self, fileName):
		try:
			pyScriptLoader = ui.PythonScriptLoader()
			pyScriptLoader.LoadScriptFile(self, fileName)

		except:
			import exception
			exception.Abort("OptionDialog.__Load_LoadScript")

	def __Load_BindObject(self):
		try:
			GetObject = self.GetChild
			
			# GÃ¼venli eleman alma fonksiyonu
			def get_optional_object(name):
				try:
					return GetObject(name)
				except:
					return None

			self.titleBar = get_optional_object("titlebar")
			
			self.nameColorModeButtonList.append(GetObject("name_color_normal"))
			self.nameColorModeButtonList.append(GetObject("name_color_empire"))
			
			self.viewTargetBoardButtonList.append(GetObject("target_board_no_view"))
			self.viewTargetBoardButtonList.append(GetObject("target_board_view"))
			
			self.pvpModeButtonDict[player.PK_MODE_PEACE] = GetObject("pvp_peace")
			self.pvpModeButtonDict[player.PK_MODE_REVENGE] = GetObject("pvp_revenge")
			self.pvpModeButtonDict[player.PK_MODE_GUILD] = GetObject("pvp_guild")
			self.pvpModeButtonDict[player.PK_MODE_FREE] = GetObject("pvp_free")
			
			self.blockButtonList.append(GetObject("block_exchange_button"))
			self.blockButtonList.append(GetObject("block_party_button"))
			self.blockButtonList.append(GetObject("block_guild_button"))
			self.blockButtonList.append(GetObject("block_whisper_button"))
			self.blockButtonList.append(GetObject("block_friend_button"))
			self.blockButtonList.append(GetObject("block_party_request_button"))
			
			self.viewChatButtonList.append(GetObject("view_chat_on_button"))
			self.viewChatButtonList.append(GetObject("view_chat_off_button"))
			
			self.alwaysShowNameButtonList.append(GetObject("always_show_name_on_button"))
			self.alwaysShowNameButtonList.append(GetObject("always_show_name_off_button"))
			
			self.showDamageButtonList.append(GetObject("show_damage_on_button"))
			self.showDamageButtonList.append(GetObject("show_damage_off_button"))
			
			self.showsalesTextButtonList.append(GetObject("salestext_on_button"))
			self.showsalesTextButtonList.append(GetObject("salestext_off_button"))
			
			if app.WJ_SHOW_MOB_INFO:
				self.showMobInfoButtonList.append(GetObject("show_mob_level_button"))
				self.showMobInfoButtonList.append(GetObject("show_mob_AI_flag_button"))
			
			if app.ENABLE_KEYCHANGE_SYSTEM:
				GetObject("key_setting_show_button").SetEvent(ui.__mem_func__(self.OpenKeyChangeWindow))
			
			if app.ENABLE_LOOTING_SYSTEM:
				self.looting_system_button = GetObject("looting_system_button")

			if app.ENABLE_LEFT_SEAT:
				self.leftSeatWaitButtonList.append(get_optional_object("left_seat_wait_10"))
				self.leftSeatWaitButtonList.append(get_optional_object("left_seat_wait_30"))
				self.leftSeatWaitButtonList.append(get_optional_object("left_seat_wait_90"))

				self.leftSeatLogoutButtonList.append(get_optional_object("left_seat_logout_30"))
				self.leftSeatLogoutButtonList.append(get_optional_object("left_seat_logout_60"))
				self.leftSeatLogoutButtonList.append(get_optional_object("left_seat_logout_120"))
				self.leftSeatLogoutButtonList.append(get_optional_object("left_seat_logout_off"))

		except:
			# Eksik UI elemanlarinda pencereyi tamamen dusurme.
			pass

	# DiÄŸer tÃ¼m metodlar aynen kalacak ...
	def __ClickRadioButton(self, buttonList, buttonIndex):
		try:
			selButton = buttonList[buttonIndex]
		except:
			return

		for eachButton in buttonList:
			try:
				eachButton.SetUp()
			except:
				pass

		try:
			selButton.Down()
		except:
			pass

	def __SetPKMode(self, mode):
		for btn in self.pvpModeButtonDict.values():
			try:
				btn.SetUp()
			except:
				pass

		if self.pvpModeButtonDict.has_key(mode):
			try:
				self.pvpModeButtonDict[mode].Down()
			except:
				pass

	def __SetPeacePKMode(self):
		self.__SetPKMode(player.PK_MODE_PEACE)

	def __RefreshPVPButtonList(self):
		self.__SetPKMode(player.GetPKMode())

	def __SetNameColorMode(self, index):
		constInfo.SET_CHRNAME_COLOR_INDEX(index)
		self.__ClickRadioButton(self.nameColorModeButtonList, index)

	def __SetTargetBoardViewMode(self, flag):
		constInfo.SET_VIEW_OTHER_EMPIRE_PLAYER_TARGET_BOARD(flag)
		self.__ClickRadioButton(self.viewTargetBoardButtonList, flag)

	def __OnClickNameColorModeNormalButton(self):
		self.__SetNameColorMode(0)

	def __OnClickNameColorModeEmpireButton(self):
		self.__SetNameColorMode(1)

	def __OnClickTargetBoardNoViewButton(self):
		self.__SetTargetBoardViewMode(0)

	def __OnClickTargetBoardViewButton(self):
		self.__SetTargetBoardViewMode(1)

	def __CheckPvPProtectedLevelPlayer(self):
		if player.GetStatus(player.LEVEL) < constInfo.PVPMODE_PROTECTED_LEVEL:
			self.__SetPeacePKMode()
			chat.AppendChat(chat.CHAT_TYPE_INFO, localeInfo.OPTION_PVPMODE_PROTECT % (constInfo.PVPMODE_PROTECTED_LEVEL))
			return 1
		return 0

	def __SendPkMode(self, mode_value):
		self.__RefreshPVPButtonList()
		if constInfo.PVPMODE_ENABLE:
			net.SendChatPacket("/pkmode %d" % mode_value, chat.CHAT_TYPE_TALKING)
		else:
			chat.AppendChat(chat.CHAT_TYPE_INFO, localeInfo.OPTION_PVPMODE_NOT_SUPPORT)

	def __OnClickPvPModePeaceButton(self):
		if self.__CheckPvPProtectedLevelPlayer():
			return
		self.__SendPkMode(0)

	def __OnClickPvPModeRevengeButton(self):
		if self.__CheckPvPProtectedLevelPlayer():
			return
		self.__SendPkMode(1)

	def __OnClickPvPModeFreeButton(self):
		if self.__CheckPvPProtectedLevelPlayer():
			return
		self.__SendPkMode(2)

	def __OnClickPvPModeGuildButton(self):
		if self.__CheckPvPProtectedLevelPlayer():
			return
		if 0 == player.GetGuildID():
			chat.AppendChat(chat.CHAT_TYPE_INFO, localeInfo.OPTION_PVPMODE_CANNOT_SET_GUILD_MODE)
			return
		self.__SendPkMode(4)

	def __OnClickBlockToggle(self, bit_mask):
		global blockMode
		self.RefreshBlock()
		net.SendChatPacket("/setblockmode " + str(blockMode ^ bit_mask))

	def __OnClickBlockExchangeButton(self):
		self.__OnClickBlockToggle(player.BLOCK_EXCHANGE)

	def __OnClickBlockPartyButton(self):
		self.__OnClickBlockToggle(player.BLOCK_PARTY)

	def __OnClickBlockGuildButton(self):
		self.__OnClickBlockToggle(player.BLOCK_GUILD)

	def __OnClickBlockWhisperButton(self):
		self.__OnClickBlockToggle(player.BLOCK_WHISPER)

	def __OnClickBlockFriendButton(self):
		self.__OnClickBlockToggle(player.BLOCK_FRIEND)

	def __OnClickBlockPartyRequestButton(self):
		if hasattr(player, "BLOCK_PARTY_REQUEST"):
			self.__OnClickBlockToggle(player.BLOCK_PARTY_REQUEST)
		else:
			self.RefreshBlock()

	def __SetBinaryToggle(self, buttonList, enabled):
		index = 1
		if enabled:
			index = 0
		self.__ClickRadioButton(buttonList, index)

	def RefreshViewChat(self):
		global viewChatMode
		try:
			viewChatMode = int(systemSetting.IsViewChat())
		except:
			viewChatMode = 1
		self.__SetBinaryToggle(self.viewChatButtonList, viewChatMode)

	def __OnClickViewChatOnButton(self):
		try:
			systemSetting.SetViewChatFlag(1)
		except:
			pass
		self.RefreshViewChat()

	def __OnClickViewChatOffButton(self):
		try:
			systemSetting.SetViewChatFlag(0)
		except:
			pass
		self.RefreshViewChat()

	def RefreshAlwaysShowName(self):
		try:
			flag = int(systemSetting.IsAlwaysShowName())
		except:
			flag = 1
		self.__SetBinaryToggle(self.alwaysShowNameButtonList, flag)

	def __OnClickAlwaysShowNameOnButton(self):
		try:
			systemSetting.SetAlwaysShowNameFlag(1)
		except:
			pass
		self.RefreshAlwaysShowName()

	def __OnClickAlwaysShowNameOffButton(self):
		try:
			systemSetting.SetAlwaysShowNameFlag(0)
		except:
			pass
		self.RefreshAlwaysShowName()

	def RefreshShowDamage(self):
		try:
			flag = int(systemSetting.IsShowDamage())
		except:
			flag = 1
		self.__SetBinaryToggle(self.showDamageButtonList, flag)

	def __OnClickShowDamageOnButton(self):
		try:
			systemSetting.SetShowDamageFlag(1)
		except:
			pass
		self.RefreshShowDamage()

	def __OnClickShowDamageOffButton(self):
		try:
			systemSetting.SetShowDamageFlag(0)
		except:
			pass
		self.RefreshShowDamage()

	def RefreshShowSalesText(self):
		try:
			flag = int(systemSetting.IsShowSalesText())
		except:
			flag = 1
		self.__SetBinaryToggle(self.showsalesTextButtonList, flag)

	def __OnClickShowSalesTextOnButton(self):
		try:
			systemSetting.SetShowSalesTextFlag(1)
		except:
			pass
		self.RefreshShowSalesText()

	def __OnClickShowSalesTextOffButton(self):
		try:
			systemSetting.SetShowSalesTextFlag(0)
		except:
			pass
		self.RefreshShowSalesText()

	if app.WJ_SHOW_MOB_INFO:
		def RefreshShowMobInfo(self):
			try:
				flag = int(systemSetting.IsShowMobInfo())
			except:
				flag = 0
			self.__SetBinaryToggle(self.showMobInfoButtonList, flag)

		def __OnClickShowMobInfoLevelButton(self):
			try:
				systemSetting.SetShowMobInfoFlag(1)
			except:
				pass
			self.RefreshShowMobInfo()

		def __OnClickShowMobInfoAIButton(self):
			try:
				systemSetting.SetShowMobInfoFlag(0)
			except:
				pass
			self.RefreshShowMobInfo()

	if app.ENABLE_LOOTING_SYSTEM:
		def __OnClickLootingSystemButton(self):
			if self.interface:
				try:
					self.interface.ToggleLootingSystemDialog()
				except:
					pass

	def RefreshBlock(self):
		global blockMode
		for i in range(len(self.blockButtonList)):
			try:
				if 0 != (blockMode & (1 << i)):
					self.blockButtonList[i].Down()
				else:
					self.blockButtonList[i].SetUp()
			except:
				pass

	def OnBlockMode(self, mode):
		global blockMode
		blockMode = mode
		self.RefreshBlock()

	def OnChangePKMode(self):
		self.__RefreshPVPButtonList()

	def OpenKeyChangeWindow(self):
		try:
			import uikeysetting
			dlg = uikeysetting.KeySettingWindow()
			dlg.Show()
		except:
			pass

	def BindInterface(self, interface):
		from _weakref import proxy
		try:
			self.interface = proxy(interface)
		except:
			self.interface = interface

	def Show(self):
		self.RefreshBlock()
		self.__RefreshPVPButtonList()
		ui.ScriptWindow.Show(self)
		self.IsShow = True

	def Close(self):
		self.Hide()
		self.IsShow = False

	def IsShowWindow(self):
		return self.IsShow

	def OnPressEscapeKey(self):
		self.Close()
		return True

	if app.ENABLE_LEFT_SEAT:
		def LoadLeftSeatWaitTimeIndexData(self):
			net.SendLeftSeatWaitTimeIndexPacket(self.leftSeatWaitIndex)
			logoutIndices = [0, 1, 2, 4]
			net.SendLeftSeatOffPacket(logoutIndices[self.leftSeatLogoutIndex])

		def __OnClickLeftSeatWaitTimeButton(self, idx):
			self.leftSeatWaitIndex = idx
			self.__ClickRadioButton(self.leftSeatWaitButtonList, idx)
			net.SendLeftSeatWaitTimeIndexPacket(idx)

		def __OnClickLeftSeatLogoutTimeButton(self, btnIdx, packetIdx):
			self.leftSeatLogoutIndex = btnIdx
			self.__ClickRadioButton(self.leftSeatLogoutButtonList, btnIdx)
			net.SendLeftSeatOffPacket(packetIdx)