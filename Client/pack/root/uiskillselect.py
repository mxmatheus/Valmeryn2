import ui
import net
import player

ROOT_PATH = "d:/ymir work/ui/skillselect/"

class SkillSelectWindow(ui.ScriptWindow):
	def __init__(self):
		ui.ScriptWindow.__init__(self)
		
		self.LoadWindow()
		
	def LoadWindow(self):
		try:
			PythonScriptLoader = ui.PythonScriptLoader()
			PythonScriptLoader.LoadScriptFile(self, "UIScript/skill_select.py")
		except:
			import exception
			exception.Abort("SkillSelectWindow.LoadWindow.LoadObject")
		try:
			self.titleBar = self.GetChild("titlebar")
			self.SkillGroup_1 = self.GetChild("SkillGroup_1")
			self.SkillGroup_2 = self.GetChild("SkillGroup_2")
			self.LaterButton = self.GetChild("LaterButton")
		except:
			import exception
			exception.Abort("SkillSelectWindow.LoadWindow.BindObject")

		self.titleBar.SetCloseEvent(ui.__mem_func__(self.Close))

		self.SkillGroup_1.SetEvent(lambda button_skill_group = player.SKILL_GROUP_1: self.SkillSelectButton(button_skill_group))
		self.SkillGroup_2.SetEvent(lambda button_skill_group = player.SKILL_GROUP_2: self.SkillSelectButton(button_skill_group))

		self.LaterButton.SetEvent(ui.__mem_func__(self.Close))

	def SkillSelectButton(self, skill_group):
		if skill_group == player.SKILL_GROUP_NONE or skill_group > player.SKILL_GROUP_2:
			return

		net.SendSkillSelect(skill_group)
		self.Close()

	def Show(self):
		ui.ScriptWindow.Show(self)

	def Open(self, get_job):
		button_images = {
			0: ("warrior_group_1_default.png", "warrior_group_1_over.png", "warrior_group_1_default.png",
				"warrior_group_2_default.png", "warrior_group_2_over.png", "warrior_group_2_default.png"),
			1: ("assassin_group_1_default.png", "assassin_group_1_over.png", "assassin_group_1_default.png",
				"assassin_group_2_default.png", "assassin_group_2_over.png", "assassin_group_2_default.png"),
			2: ("sura_group_1_default.png", "sura_group_1_over.png", "sura_group_1_default.png",
				"sura_group_2_default.png", "sura_group_2_over.png", "sura_group_2_default.png"),
			3: ("shaman_group_1_default.png", "shaman_group_1_over.png", "shaman_group_1_default.png",
				"shaman_group_2_default.png", "shaman_group_2_over.png", "shaman_group_2_default.png")
		}

		if get_job in button_images:
			skill_1_images, skill_2_images = button_images[get_job][:3], button_images[get_job][3:]
			self.ButtonImage(self.SkillGroup_1, *skill_1_images)
			self.ButtonImage(self.SkillGroup_2, *skill_2_images)

		self.Show()

	def ButtonImage(self, button, UpVisual, OverVisual, DownVisual):
		button.SetUpVisual(ROOT_PATH + UpVisual)
		button.SetOverVisual(ROOT_PATH + OverVisual)
		button.SetDownVisual(ROOT_PATH + DownVisual)

	def OnPressEscapeKey(self):
		self.Close()
		return True

	def Close(self):
		self.Hide()
