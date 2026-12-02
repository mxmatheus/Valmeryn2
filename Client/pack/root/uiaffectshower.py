import ui
import localeInfo
import chr
import app
import skill
import player
import uiToolTip
import math
import m2Info

# WEDDING
class LovePointImage(ui.ExpandedImageBox):
	FILE_PATH = "d:/ymir work/ui/pattern/LovePoint/"
	FILE_DICT = {
		0 : FILE_PATH + "01.dds",
		1 : FILE_PATH + "02.dds",
		2 : FILE_PATH + "02.dds",
		3 : FILE_PATH + "03.dds",
		4 : FILE_PATH + "04.dds",
		5 : FILE_PATH + "05.dds",
	}

	def __init__(self):
		ui.ExpandedImageBox.__init__(self)

		self.loverName = ""
		self.lovePoint = 0

		self.toolTip = uiToolTip.ToolTip(100)
		self.toolTip.HideToolTip()

	def __del__(self):
		ui.ExpandedImageBox.__del__(self)

	def SetLoverInfo(self, name, lovePoint):
		self.loverName = name
		self.lovePoint = lovePoint
		self.__Refresh()

	def OnUpdateLovePoint(self, lovePoint):
		self.lovePoint = lovePoint
		self.__Refresh()

	def __Refresh(self):
		self.lovePoint = max(0, self.lovePoint)
		self.lovePoint = min(100, self.lovePoint)

		if 0 == self.lovePoint:
			loveGrade = 0
		else:
			loveGrade = self.lovePoint / 25 + 1
		fileName = self.FILE_DICT.get(loveGrade, self.FILE_PATH + "00.dds")

		try:
			self.LoadImage(fileName)
		except:
			import dbg
			dbg.TraceError("LovePointImage.SetLoverInfo(lovePoint=%d) - LoadError %s" % (self.lovePoint, fileName))

		self.SetScale(0.7, 0.7)

		self.toolTip.ClearToolTip()
		self.toolTip.SetTitle(self.loverName)
		self.toolTip.AppendTextLine(localeInfo.AFF_LOVE_POINT % (self.lovePoint))
		self.toolTip.ResizeToolTip()

	def OnMouseOverIn(self):
		self.toolTip.ShowToolTip()

	def OnMouseOverOut(self):
		self.toolTip.HideToolTip()
# END_OF_WEDDING

if app.ENABLE_CONQUEROR_LEVEL:
	class SungMaAffectImage(ui.ExpandedImageBox):
		TITLE_COLOR = 0xffF1E6C0
		FONT_COLOR = 0xffC1C1C1

		def __init__(self):
			ui.ExpandedImageBox.__init__(self)

			self.toolTip = uiToolTip.ToolTip(200)
			self.toolTip.HideToolTip()

		def __del__(self):
			ui.ExpandedImageBox.__del__(self)

		def SetSungmaValue(self, str, hp, move, immune):
			self.str = str
			self.hp = hp
			self.move = move
			self.immune = immune

			try:
				self.LoadImage("d:/ymir work/ui/skill/common/affect/sungma_buff.sub")
			except:
				import dbg
				dbg.TraceError("SungMaAffectImage.SetSungmaValue(str=%d, hp=%d, move=%d, immune=%d) - LoadError %s" % (str, hp, move, immune, fileName))

			self.SetScale(0.7, 0.7)

			self.toolTip.ClearToolTip()

			self.toolTip.AppendTextLine(localeInfo.TOOLTIP_AFFECT_SUNGMA_DESC, self.TITLE_COLOR, False)
			self.toolTip.AppendTextLine((localeInfo.TOOLTIP_AFFECT_SUNGMA_STR % self.str), self.FONT_COLOR, False)
			self.toolTip.AppendTextLine((localeInfo.TOOLTIP_AFFECT_SUNGMA_HP % self.hp), self.FONT_COLOR, False)
			self.toolTip.AppendTextLine((localeInfo.TOOLTIP_AFFECT_SUNGMA_MOVE % self.move), self.FONT_COLOR, False)
			self.toolTip.AppendTextLine((localeInfo.TOOLTIP_AFFECT_SUNGMA_IMMUNE % self.immune), self.FONT_COLOR, False)

		def OnMouseOverIn(self):
			self.toolTip.ShowToolTip()

		def OnMouseOverOut(self):
			self.toolTip.HideToolTip()

class HorseImage(ui.ExpandedImageBox):
	FILE_PATH = "d:/ymir work/ui/pattern/HorseState/"
	FILE_DICT = {
		00 : FILE_PATH + "00.dds",
		01 : FILE_PATH + "00.dds",
		02 : FILE_PATH + "00.dds",
		03 : FILE_PATH + "00.dds",
		10 : FILE_PATH + "10.dds",
		11 : FILE_PATH + "11.dds",
		12 : FILE_PATH + "12.dds",
		13 : FILE_PATH + "13.dds",
		20 : FILE_PATH + "20.dds",
		21 : FILE_PATH + "21.dds",
		22 : FILE_PATH + "22.dds",
		23 : FILE_PATH + "23.dds",
		30 : FILE_PATH + "30.dds",
		31 : FILE_PATH + "31.dds",
		32 : FILE_PATH + "32.dds",
		33 : FILE_PATH + "33.dds",
	}

	def __init__(self):
		ui.ExpandedImageBox.__init__(self)

		self.toolTip = uiToolTip.ToolTip(100)
		self.toolTip.HideToolTip()

	def __del__(self):
		ui.ExpandedImageBox.__del__(self)

	def __GetHorseGrade(self, level):
		if 0 == level:
			return 0

		return (level - 1) / 10 + 1

	def SetState(self, level, health, battery):
		self.toolTip.ClearToolTip()

		if level > 0:
			try:
				grade = self.__GetHorseGrade(level)
				self.__AppendText(localeInfo.LEVEL_LIST[grade])
			except IndexError:
				print "HorseImage.SetState(level=%d, health=%d, battery=%d) - Unknown Index" % (level, health, battery)
				return

			try:
				healthName = localeInfo.HEALTH_LIST[health]
				if len(healthName) > 0:
					self.__AppendText(healthName)
			except IndexError:
				print "HorseImage.SetState(level=%d, health=%d, battery=%d) - Unknown Index" % (level, health, battery)
				return

			if health > 0:
				if battery == 0:
					self.__AppendText(localeInfo.NEEFD_REST)

			try:
				fileName = self.FILE_DICT[health * 10 + battery]
			except KeyError:
				print "HorseImage.SetState(level=%d, health=%d, battery=%d) - KeyError" % (level, health, battery)

			try:
				self.LoadImage(fileName)
			except:
				print "HorseImage.SetState(level=%d, health=%d, battery=%d) - LoadError %s" % (level, health, battery, fileName)

		self.SetScale(0.7, 0.7)

	def __AppendText(self, text):
		self.toolTip.AppendTextLine(text)
		self.toolTip.ResizeToolTip()

	def OnMouseOverIn(self):
		self.toolTip.ShowToolTip()

	def OnMouseOverOut(self):
		self.toolTip.HideToolTip()

# AUTO_POTION
class AutoPotionImage(ui.ExpandedImageBox):
	FILE_PATH_HP = "d:/ymir work/ui/pattern/auto_hpgauge/"
	FILE_PATH_SP = "d:/ymir work/ui/pattern/auto_spgauge/"

	def __init__(self):
		ui.ExpandedImageBox.__init__(self)

		self.loverName = ""
		self.lovePoint = 0
		self.potionType = player.AUTO_POTION_TYPE_HP
		self.filePath = ""

		self.toolTip = uiToolTip.ToolTip(100)
		self.toolTip.HideToolTip()

	def __del__(self):
		ui.ExpandedImageBox.__del__(self)

	def SetPotionType(self, type):
		self.potionType = type

		if player.AUTO_POTION_TYPE_HP == type:
			self.filePath = self.FILE_PATH_HP
		elif player.AUTO_POTION_TYPE_SP == type:
			self.filePath = self.FILE_PATH_SP

	def OnUpdateAutoPotionImage(self):
		self.__Refresh()

	def __Refresh(self):
		# print "__Refresh"

		isActivated, currentAmount, totalAmount, slotIndex = player.GetAutoPotionInfo(self.potionType)

		amountPercent = (float(currentAmount) / totalAmount) * 100.0
		grade = math.ceil(amountPercent / 20)

		if 5.0 > amountPercent:
			grade = 0

		if 80.0 < amountPercent:
			grade = 4
			if 90.0 < amountPercent:
				grade = 5

		fmt = self.filePath + "%.2d.dds"
		fileName = fmt % grade

		print self.potionType, amountPercent, fileName

		try:
			self.LoadImage(fileName)
		except:
			import dbg
			dbg.TraceError("AutoPotionImage.__Refresh(potionType=%d) - LoadError %s" % (self.potionType, fileName))

		self.SetScale(0.7, 0.7)

		self.toolTip.ClearToolTip()

		if player.AUTO_POTION_TYPE_HP == type:
			self.toolTip.SetTitle(localeInfo.TOOLTIP_AUTO_POTION_HP)
		else:
			self.toolTip.SetTitle(localeInfo.TOOLTIP_AUTO_POTION_SP)

		self.toolTip.AppendTextLine(localeInfo.TOOLTIP_AUTO_POTION_REST % (amountPercent))
		self.toolTip.ResizeToolTip()

	def OnMouseOverIn(self):
		self.toolTip.ShowToolTip()

	def OnMouseOverOut(self):
		self.toolTip.HideToolTip()
# END_OF_AUTO_POTION

if app.ENABLE_GROWTH_PET_SYSTEM:
	class GrowthPetImage(ui.ExpandedImageBox):
		def __init__(self):
			ui.ExpandedImageBox.__init__(self)

			self.toolTipText = None
			self.description = None

		def __del__(self):
			ui.ExpandedImageBox.__del__(self)

		def SetToolTipText(self, text, x = 0, y = -19):
			if not self.toolTipText:
				textLine = ui.TextLine()
				textLine.SetParent(self)
				textLine.SetSize(0, 0)
				textLine.SetOutline()
				textLine.Hide()
				self.toolTipText = textLine

			self.toolTipText.SetText(text)
			w, h = self.toolTipText.GetTextSize()
			self.toolTipText.SetPosition(max(0, x + self.GetWidth() / 2 - w / 2), y)

		def SetDescription(self, description):
			self.description = description

		def OnMouseOverIn(self):
			if self.toolTipText:
				self.toolTipText.Show()

		def OnMouseOverOut(self):
			if self.toolTipText:
				self.toolTipText.Hide()

class AffectImage(ui.ExpandedImageBox):
	def __init__(self):
		ui.ExpandedImageBox.__init__(self)

		self.toolTipText = None
		self.isSkillAffect = True
		self.description = None
		self.endTime = 0
		self.affect = None
		self.isClocked = True
		if app.ENABLE_SET_ITEM:
			self.tooltipItem = uiToolTip.ItemToolTip()
			self.tooltipItem.Hide()

	if app.ENABLE_SET_ITEM:
		def __del__(self):
			ui.ExpandedImageBox.__del__(self)
			del self.tooltipItem

	def SetAffect(self, affect):
		self.affect = affect

	if app.ENABLE_TREASURE_HUNT:
		def UpdateTreasureHuntRefineBuffDescription(self):
			if not self.description:
				return

			toolTip = localeInfo.TREASURE_HUNT_EVENT_BUFF_TITLE
			toolTip += "\n"
			toolTip += self.description
			if self.endTime > 0:
				leftTime = localeInfo.SecondToDHM(self.endTime - app.GetGlobalTimeStamp())
				toolTip += " (%s : %s)" % (localeInfo.LEFT_TIME, leftTime)

			self.SetToolTipText(toolTip, 0, 40)

	def GetAffect(self):
		return self.affect

	def FormatTime(self, time):
		text = ""

		d = time // (24 * 3600)
		time = time % (24 * 3600)
		h = time // 3600
		time %= 3600
		m = time // 60
		time %= 60
		s = time

		if d:
			text += "%dj " % d
		if text or h:
			text += "%dh " % h
		if text or m:
			text += "%dm " % m
		if text or s:
			text += "%ds " % s

		return text[:-1]

	if app.ENABLE_SET_ITEM:
		def SetToolTipText(self, text, x = 0, y = -19, adjust_line_height = False, line_height_distance = 20):
			if not self.toolTipText:
				textLine = ui.TextLine()
				textLine.SetParent(self)
				textLine.SetSize(0, 0)
				textLine.SetOutline()
				textLine.Hide()
				self.toolTipText = textLine

				if adjust_line_height:
					line_height = self.toolTipText.GetLineHeight()
					self.toolTipText.SetLineHeight(line_height + line_height_distance)

			self.toolTipText.SetText(text)
			w, h = self.toolTipText.GetTextSize()
			self.toolTipText.SetPosition(max(0, x + self.GetWidth() / 2 - w / 2), y)
	else:
		def SetToolTipText(self, text, x = 0, y = -19):
			if not self.toolTipText:
				textLine = ui.TextLine()
				textLine.SetParent(self)
				textLine.SetSize(0, 0)
				textLine.SetOutline()
				textLine.Hide()
				self.toolTipText = textLine

			self.toolTipText.SetText(text)
			w, h = self.toolTipText.GetTextSize()
			self.toolTipText.SetPosition(max(0, x + self.GetWidth() / 2 - w / 2), y)

	def SetDescription(self, description):
		self.description = description

	def SetDuration(self, duration):
		self.endTime = 0
		if duration > 0:
			self.endTime = app.GetGlobalTimeStamp() + duration

	def UpdateAutoPotionDescription(self):
		potionType = 0
		if self.affect == chr.NEW_AFFECT_AUTO_HP_RECOVERY:
			potionType = player.AUTO_POTION_TYPE_HP
		else:
			potionType = player.AUTO_POTION_TYPE_SP

		isActivated, currentAmount, totalAmount, slotIndex = player.GetAutoPotionInfo(potionType)

		#print "UpdateAutoPotionDescription ", isActivated, currentAmount, totalAmount, slotIndex

		amountPercent = 0.0

		try:
			amountPercent = (float(currentAmount) / totalAmount) * 100.0
		except:
			amountPercent = 100.0

		self.SetToolTipText(self.description % amountPercent, 0, 40)

	def SetClock(self, isClocked):
		self.isClocked = isClocked
		self.SetDescription(self.description)
		
	def UpdateDescription(self):
		if not self.isClocked:
			self.__UpdateDescription2()
			return

		if not self.description:
			return

		toolTip = self.description
		if self.endTime > 0:
			leftTime = localeInfo.SecondToDHM(self.endTime - app.GetGlobalTimeStamp())
			toolTip += " (%s : %s)" % (localeInfo.LEFT_TIME, leftTime)
		self.SetToolTipText(toolTip, 0, 40)

	def __UpdateDescription2(self):
		if not self.description:
			return

		toolTip = self.description
		self.SetToolTipText(toolTip, 0, 40)

	if app.ENABLE_SET_ITEM:
		def UpdateSetItemDescription(self, affect_type = chr.NEW_AFFECT_SET_ITEM):
			if not self.description:
				return

			if not self.tooltipItem:
				toolTip = self.description
			else:
				toolTip = self.description
				toolTip += "\\n"
				setitem_effect_dict = player.GetSetItemEffect(affect_type)

				if type(setitem_effect_dict) is dict:
					if len(setitem_effect_dict) > 0:
						for k in setitem_effect_dict.keys():
							toolTip += self.tooltipItem.GetAffectString(k, setitem_effect_dict[k])
							toolTip += "\\n"

			self.SetToolTipText(toolTip, 0, 30, True, 15)

	def SetSkillAffectFlag(self, flag):
		self.isSkillAffect = flag

	def IsSkillAffect(self):
		return self.isSkillAffect

	def OnMouseOverIn(self):
		if self.toolTipText:
			if app.ENABLE_SET_ITEM and self.affect == chr.NEW_AFFECT_SET_ITEM:
				self.UpdateSetItemDescription()
			self.toolTipText.Show()

	def OnMouseOverOut(self):
		if self.toolTipText:
			self.toolTipText.Hide()

class AffectShower(ui.Window):
	MALL_DESC_IDX_START = 1000
	IMAGE_STEP = 25
	AFFECT_MAX_NUM = 32

	INFINITE_AFFECT_DURATION = 0x1FFFFFFF

	AFFECT_DATA_DICT = {
		chr.AFFECT_POISON : (localeInfo.SKILL_TOXICDIE, "d:/ymir work/ui/skill/common/affect/poison.sub"),
		chr.AFFECT_BLEEDING : (localeInfo.SKILL_BLEEDING, "d:/ymir work/ui/skill/common/affect/poison.sub"),
		chr.AFFECT_SLOW : (localeInfo.SKILL_SLOW, "d:/ymir work/ui/skill/common/affect/slow.sub"),
		chr.AFFECT_STUN : (localeInfo.SKILL_STUN, "d:/ymir work/ui/skill/common/affect/stun.sub"),

		chr.AFFECT_ATT_SPEED_POTION : (localeInfo.SKILL_INC_ATKSPD, "d:/ymir work/ui/skill/common/affect/Increase_Attack_Speed.sub"),
		chr.AFFECT_MOV_SPEED_POTION : (localeInfo.SKILL_INC_MOVSPD, "d:/ymir work/ui/skill/common/affect/Increase_Move_Speed.sub"),
		chr.AFFECT_FISH_MIND : (localeInfo.SKILL_FISHMIND, "d:/ymir work/ui/skill/common/affect/fishmind.sub"),

		chr.AFFECT_JEONGWI : (localeInfo.SKILL_JEONGWI, "d:/ymir work/ui/skill/warrior/jeongwi_03.sub",),
		chr.AFFECT_GEOMGYEONG : (localeInfo.SKILL_GEOMGYEONG, "d:/ymir work/ui/skill/warrior/geomgyeong_03.sub",),
		chr.AFFECT_CHEONGEUN : (localeInfo.SKILL_CHEONGEUN, "d:/ymir work/ui/skill/warrior/cheongeun_03.sub",),
		chr.AFFECT_GYEONGGONG : (localeInfo.SKILL_GYEONGGONG, "d:/ymir work/ui/skill/assassin/gyeonggong_03.sub",),
		chr.AFFECT_EUNHYEONG : (localeInfo.SKILL_EUNHYEONG, "d:/ymir work/ui/skill/assassin/eunhyeong_03.sub",),
		chr.AFFECT_GWIGEOM : (localeInfo.SKILL_GWIGEOM, "d:/ymir work/ui/skill/sura/gwigeom_03.sub",),
		chr.AFFECT_GONGPO : (localeInfo.SKILL_GONGPO, "d:/ymir work/ui/skill/sura/gongpo_03.sub",),
		chr.AFFECT_JUMAGAP : (localeInfo.SKILL_JUMAGAP, "d:/ymir work/ui/skill/sura/jumagap_03.sub"),
		chr.AFFECT_HOSIN : (localeInfo.SKILL_HOSIN, "d:/ymir work/ui/skill/shaman/hosin_03.sub",),
		chr.AFFECT_BOHO : (localeInfo.SKILL_BOHO, "d:/ymir work/ui/skill/shaman/boho_03.sub",),
		chr.AFFECT_KWAESOK : (localeInfo.SKILL_KWAESOK, "d:/ymir work/ui/skill/shaman/kwaesok_03.sub",),
		chr.AFFECT_HEUKSIN : (localeInfo.SKILL_HEUKSIN, "d:/ymir work/ui/skill/sura/heuksin_03.sub",),
		chr.AFFECT_MUYEONG : (localeInfo.SKILL_MUYEONG, "d:/ymir work/ui/skill/sura/muyeong_03.sub",),
		chr.AFFECT_GICHEON : (localeInfo.SKILL_GICHEON, "d:/ymir work/ui/skill/shaman/gicheon_03.sub",),
		chr.AFFECT_JEUNGRYEOK : (localeInfo.SKILL_JEUNGRYEOK, "d:/ymir work/ui/skill/shaman/jeungryeok_03.sub",),
		chr.AFFECT_PABEOP : (localeInfo.SKILL_PABEOP, "d:/ymir work/ui/skill/sura/pabeop_03.sub",),
		chr.AFFECT_FALLEN_CHEONGEUN : (localeInfo.SKILL_CHEONGEUN, "d:/ymir work/ui/skill/warrior/cheongeun_03.sub",),
		28 : (localeInfo.SKILL_FIRE, "d:/ymir work/ui/skill/sura/hwayeom_03.sub",),
		chr.AFFECT_CHINA_FIREWORK : (localeInfo.SKILL_POWERFUL_STRIKE, "d:/ymir work/ui/skill/common/affect/powerfulstrike.sub",),
		chr.AFFECT_RED_POSSESSION : (localeInfo.SKILL_GWIGEOM, "d:/ymir work/ui/skill/wolfman/red_possession_03.sub",),
		chr.AFFECT_BLUE_POSSESSION : (localeInfo.SKILL_CHEONGEUN, "d:/ymir work/ui/skill/wolfman/blue_possession_03.sub",),

		#64 - END
		chr.NEW_AFFECT_EXP_BONUS : (localeInfo.TOOLTIP_MALL_EXPBONUS_STATIC, "d:/ymir work/ui/skill/common/affect/exp_bonus.sub",),

		chr.NEW_AFFECT_ITEM_BONUS : (localeInfo.TOOLTIP_MALL_ITEMBONUS_STATIC, "d:/ymir work/ui/skill/common/affect/item_bonus.sub",),
		chr.NEW_AFFECT_SAFEBOX : (localeInfo.TOOLTIP_MALL_SAFEBOX, "d:/ymir work/ui/skill/common/affect/safebox.sub",),
		chr.NEW_AFFECT_AUTOLOOT : (localeInfo.TOOLTIP_MALL_AUTOLOOT, "d:/ymir work/ui/skill/common/affect/autoloot.sub",),
		chr.NEW_AFFECT_FISH_MIND : (localeInfo.TOOLTIP_MALL_FISH_MIND, "d:/ymir work/ui/skill/common/affect/fishmind.sub",),
		chr.NEW_AFFECT_MARRIAGE_FAST : (localeInfo.TOOLTIP_MALL_MARRIAGE_FAST, "d:/ymir work/ui/skill/common/affect/marriage_fast.sub",),
		chr.NEW_AFFECT_GOLD_BONUS : (localeInfo.TOOLTIP_MALL_GOLDBONUS_STATIC, "d:/ymir work/ui/skill/common/affect/gold_bonus.sub",),

		chr.NEW_AFFECT_NO_DEATH_PENALTY : (localeInfo.TOOLTIP_APPLY_NO_DEATH_PENALTY, "d:/ymir work/ui/skill/common/affect/gold_premium.sub"),
		chr.NEW_AFFECT_SKILL_BOOK_BONUS : (localeInfo.TOOLTIP_APPLY_SKILL_BOOK_BONUS, "d:/ymir work/ui/skill/common/affect/gold_premium.sub"),
		chr.NEW_AFFECT_SKILL_BOOK_NO_DELAY : (localeInfo.TOOLTIP_APPLY_SKILL_BOOK_NO_DELAY, "d:/ymir work/ui/skill/common/affect/gold_premium.sub"),

		# hp, sp
		chr.NEW_AFFECT_AUTO_HP_RECOVERY : (localeInfo.TOOLTIP_AUTO_POTION_REST, "d:/ymir work/ui/pattern/auto_hpgauge/05.dds"),
		chr.NEW_AFFECT_AUTO_SP_RECOVERY : (localeInfo.TOOLTIP_AUTO_POTION_REST, "d:/ymir work/ui/pattern/auto_spgauge/05.dds"),
		#chr.NEW_AFFECT_AUTO_HP_RECOVERY : (localeInfo.TOOLTIP_AUTO_POTION_REST, "d:/ymir work/ui/skill/common/affect/gold_premium.sub"),
		#chr.NEW_AFFECT_AUTO_SP_RECOVERY : (localeInfo.TOOLTIP_AUTO_POTION_REST, "d:/ymir work/ui/skill/common/affect/gold_bonus.sub"),

		MALL_DESC_IDX_START + player.POINT_MALL_ATTBONUS : (localeInfo.TOOLTIP_MALL_ATTBONUS_STATIC, "d:/ymir work/ui/skill/common/affect/att_bonus.sub",),
		MALL_DESC_IDX_START + player.POINT_MALL_DEFBONUS : (localeInfo.TOOLTIP_MALL_DEFBONUS_STATIC, "d:/ymir work/ui/skill/common/affect/def_bonus.sub",),
		MALL_DESC_IDX_START + player.POINT_MALL_EXPBONUS : (localeInfo.TOOLTIP_MALL_EXPBONUS, "d:/ymir work/ui/skill/common/affect/exp_bonus.sub",),
		MALL_DESC_IDX_START + player.POINT_MALL_ITEMBONUS : (localeInfo.TOOLTIP_MALL_ITEMBONUS, "d:/ymir work/ui/skill/common/affect/item_bonus.sub",),
		MALL_DESC_IDX_START + player.POINT_MALL_GOLDBONUS : (localeInfo.TOOLTIP_MALL_GOLDBONUS, "d:/ymir work/ui/skill/common/affect/gold_bonus.sub",),
		MALL_DESC_IDX_START + player.POINT_CRITICAL_PCT : (localeInfo.TOOLTIP_APPLY_CRITICAL_PCT,"d:/ymir work/ui/skill/common/affect/critical.sub"),
		MALL_DESC_IDX_START + player.POINT_PENETRATE_PCT : (localeInfo.TOOLTIP_APPLY_PENETRATE_PCT, "d:/ymir work/ui/skill/common/affect/gold_premium.sub"),
		MALL_DESC_IDX_START + player.POINT_MAX_HP_PCT : (localeInfo.TOOLTIP_MAX_HP_PCT, "d:/ymir work/ui/skill/common/affect/gold_premium.sub"),
		MALL_DESC_IDX_START + player.POINT_MAX_SP_PCT : (localeInfo.TOOLTIP_MAX_SP_PCT, "d:/ymir work/ui/skill/common/affect/gold_premium.sub"),

		MALL_DESC_IDX_START + player.POINT_PC_BANG_EXP_BONUS : (localeInfo.TOOLTIP_MALL_EXPBONUS_P_STATIC, "d:/ymir work/ui/skill/common/affect/EXP_Bonus_p_on.sub",),
		MALL_DESC_IDX_START + player.POINT_PC_BANG_DROP_BONUS: (localeInfo.TOOLTIP_MALL_ITEMBONUS_P_STATIC, "d:/ymir work/ui/skill/common/affect/Item_Bonus_p_on.sub",),
		MALL_DESC_IDX_START + player.POINT_MELEE_MAGIC_ATT_BONUS_PER : (localeInfo.TOOLTIP_MALL_ATTBONUS_STATIC, "d:/ymir work/ui/skill/common/affect/att_bonus.sub",),
	}

	if app.ENABLE_DRAGON_SOUL_SYSTEM:
		AFFECT_DATA_DICT[chr.NEW_AFFECT_DRAGON_SOUL_DECK1] = (localeInfo.TOOLTIP_DRAGON_SOUL_DECK1, "d:/ymir work/ui/game/dragonsoul/buff_ds_sky1.tga")
		AFFECT_DATA_DICT[chr.NEW_AFFECT_DRAGON_SOUL_DECK2] = (localeInfo.TOOLTIP_DRAGON_SOUL_DECK2, "d:/ymir work/ui/game/dragonsoul/buff_ds_land1.tga")

	if app.ENABLE_DS_SET:
		AFFECT_DATA_DICT[chr.NEW_AFFECT_DS_SET] = (localeInfo.TOOLTIP_DS_SET, "d:/ymir work/ui/skill/common/affect/ds_set_bonus.sub")

	if app.ENABLE_SET_ITEM:
		AFFECT_DATA_DICT[chr.NEW_AFFECT_SET_ITEM] = (localeInfo.TOOLTIP_SET_ITEM, "d:/ymir work/ui/skill/common/affect/set_bonus.sub")

	if app.ENABLE_CONQUEROR_LEVEL:
		AFFECT_DATA_DICT[chr.AFFECT_CHEONUN] = (localeInfo.TOOLTIP_AFFECT_CHEONUN, "d:/ymir work/ui/skill/shaman/cheonun_03.sub")
		AFFECT_DATA_DICT[chr.NEW_AFFECT_SUNGMA_BONUS] = (localeInfo.TOOLTIP_SUNGMA_ATTR_PRIMIUM, "d:/ymir work/ui/skill/common/affect/sungma_premium_buff.sub")
		AFFECT_DATA_DICT[chr.NEW_AFFECT_SUNGMA_HP] = (localeInfo.TOOLTIP_AFFECT_SUNGMA_HP_BUFF, "d:/ymir work/ui/skill/common/affect/sungma_hp_buff.sub")
		AFFECT_DATA_DICT[chr.NEW_AFFECT_SUNGMA_IMMUNE] = (localeInfo.TOOLTIP_AFFECT_SUNGMA_IMMUNE_BUFF, "d:/ymir work/ui/skill/common/affect/sungma_immune_buff.sub")
		AFFECT_DATA_DICT[chr.NEW_AFFECT_SUNGMA_MOVE] = (localeInfo.TOOLTIP_AFFECT_SUNGMA_MOVE_BUFF, "d:/ymir work/ui/skill/common/affect/sungma_move_buff.sub")
		AFFECT_DATA_DICT[chr.NEW_AFFECT_SUNGMA_STR] = (localeInfo.TOOLTIP_AFFECT_SUNGMA_STR_BUFF, "d:/ymir work/ui/skill/common/affect/sungma_str_buff.sub")

	AFFECT_DATA_DICT[chr.AFFECT_RESEARCHER_ELIXIR] = (localeInfo.TOOLTIP_AFFECT_RESEARCHER_ELIXIR, "d:/ymir work/ui/skill/common/affect/researcher_elixir.sub")

	if app.ENABLE_LOOTING_SYSTEM:
		AFFECT_DATA_DICT[chr.NEW_AFFECT_LOOTING_SYSTEM] = (localeInfo.TOOLTIP_AFFECT_LOOTING_SYSTEM, "d:/ymir work/ui/skill/common/affect/looting_system.sub")

	if app.ENABLE_PREMIUM_PRIVATE_SHOP:
		AFFECT_DATA_DICT[chr.NEW_AFFECT_PREMIUM_PRIVATE_SHOP] = (localeInfo.TOOLTIP_AFFECT_PREMIUM_PRIVATE_SHOP, "d:/ymir work/ui/skill/common/affect/premium_private_shop.sub")

	if app.ENABLE_TREASURE_HUNT:
		TREASURE_HUNT_REFINE_BUFF_IMAGE = "d:/ymir work/ui/skill/common/affect/treasure_hunt_refine_buff.sub"
		AFFECT_DATA_DICT[chr.AFFECT_INCREASE_REFINE_PCT] = (localeInfo.TOOLTIP_AFFECT_INCREASE_REFINE_PCT, TREASURE_HUNT_REFINE_BUFF_IMAGE)
		AFFECT_DATA_DICT[chr.AFFECT_REFINE_FREE_MATERIAL] = (localeInfo.TOOLTIP_AFFECT_REFINE_FREE_MATERIAL, TREASURE_HUNT_REFINE_BUFF_IMAGE)

	def __init__(self):
		ui.Window.__init__(self)

		self.serverPlayTime = 0
		self.clientPlayTime = 0

		self.lastUpdateTime = 0
		self.affectImageDict = {}
		self.horseImage = None
		self.lovePointImage = None
		if app.ENABLE_CONQUEROR_LEVEL:
			self.sungmaImage = None
		self.autoPotionImageHP = AutoPotionImage()
		self.autoPotionImageSP = AutoPotionImage()
		self.SetPosition(10, 10)
		self.Show()

		if app.ENABLE_GROWTH_PET_SYSTEM:
			self.petSkillaffectImageDict = {}

		if app.ENABLE_SET_ITEM:
			self.SetItemAffectCheck()

	def __del__(self):
		ui.Window.__del__(self)

	if app.ENABLE_SET_ITEM:
		def SetItemAffectCheck(self):
			if player.EmptySetItemEffect(chr.NEW_AFFECT_SET_ITEM):
				self.BINARY_NEW_RemoveAffect(chr.NEW_AFFECT_SET_ITEM, 0)
			else:
				self.BINARY_NEW_RemoveAffect(chr.NEW_AFFECT_SET_ITEM, 0)
				self.BINARY_NEW_AddAffect(chr.NEW_AFFECT_SET_ITEM, 0, 0, self.INFINITE_AFFECT_DURATION)

	def ClearAllAffects(self):
		self.horseImage = None
		self.lovePointImage = None
		if app.ENABLE_CONQUEROR_LEVEL:
			self.sungmaImage = None
		self.affectImageDict = {}

		if app.ENABLE_GROWTH_PET_SYSTEM:
			self.petSkillaffectImageDict = {}

		self.__ArrangeImageList()

	def ClearAffects(self):
		self.living_affectImageDict = {}
		for key, image in self.affectImageDict.items():
			if not image.IsSkillAffect():
				self.living_affectImageDict[key] = image

		self.affectImageDict = self.living_affectImageDict
		self.__ArrangeImageList()

	def BINARY_NEW_AddAffect(self, type, pointIdx, value, duration):
		if type < 500 and not type == chr.AFFECT_RESEARCHER_ELIXIR:
			return

		if type == chr.NEW_AFFECT_MALL:
			affect = self.MALL_DESC_IDX_START + pointIdx
		else:
			affect = type

		if self.affectImageDict.has_key(affect):
			if app.ENABLE_SET_ITEM and affect == chr.NEW_AFFECT_SET_ITEM:
				self.affectImageDict[affect].UpdateSetItemDescription(affect)
			if app.ENABLE_TREASURE_HUNT and affect in (chr.AFFECT_INCREASE_REFINE_PCT, chr.AFFECT_REFINE_FREE_MATERIAL):
				self.affectImageDict[affect].UpdateTreasureHuntRefineBuffDescription()
			return

		if not self.AFFECT_DATA_DICT.has_key(affect):
			return

		## The blessing of the dragon god, the lesson of the good man sets the Duration to 0.
		if affect == chr.NEW_AFFECT_NO_DEATH_PENALTY or\
			affect == chr.NEW_AFFECT_SKILL_BOOK_BONUS or\
			affect == chr.NEW_AFFECT_AUTO_SP_RECOVERY or\
			affect == chr.NEW_AFFECT_AUTO_HP_RECOVERY or\
			affect == chr.NEW_AFFECT_SKILL_BOOK_NO_DELAY:
			duration = 0

		affectData = self.AFFECT_DATA_DICT[affect]
		description = affectData[0]
		filename = affectData[1]

		"""
		if pointIdx == player.POINT_MALL_ITEMBONUS or\
			pointIdx == player.POINT_MALL_GOLDBONUS:
			value = float(value) * 100.0 / 100.0 # 1 + float(value) / 100.0
		"""

		if affect != chr.NEW_AFFECT_AUTO_SP_RECOVERY and affect != chr.NEW_AFFECT_AUTO_HP_RECOVERY:
			description = description(float(value))
		
		try:
			# print "Add affect %s" % affect
			image = AffectImage()
			image.SetParent(self)
			image.LoadImage(filename)
			image.SetDescription(description)
			image.SetDuration(duration)
			image.SetAffect(affect)
		
			if affect == chr.NEW_AFFECT_EXP_BONUS_EURO_FREE or\
				affect == chr.NEW_AFFECT_EXP_BONUS_EURO_FREE_UNDER_15 or\
				self.INFINITE_AFFECT_DURATION < duration:
				image.SetClock(False)
				image.UpdateDescription()
			elif affect == chr.NEW_AFFECT_AUTO_SP_RECOVERY or affect == chr.NEW_AFFECT_AUTO_HP_RECOVERY:
				image.UpdateAutoPotionDescription()
			elif app.ENABLE_SET_ITEM and affect == chr.NEW_AFFECT_SET_ITEM:
				image.SetClock(False)
				image.UpdateSetItemDescription(affect)
			elif affect == chr.AFFECT_RESEARCHER_ELIXIR:
				image.SetClock(False)
				image.UpdateDescription()
			elif app.ENABLE_TREASURE_HUNT and affect in (chr.AFFECT_INCREASE_REFINE_PCT, chr.AFFECT_REFINE_FREE_MATERIAL):
				image.SetClock(True)
				image.UpdateTreasureHuntRefineBuffDescription()
			else:
				image.UpdateDescription()
		
			if affect == chr.NEW_AFFECT_DRAGON_SOUL_DECK1 or affect == chr.NEW_AFFECT_DRAGON_SOUL_DECK2:
				image.SetScale(1, 1)
			else:
				image.SetScale(0.7, 0.7)
		
			image.SetSkillAffectFlag(False)
			image.Show()
			self.affectImageDict[affect] = image
			self.__ArrangeImageList()
		
		except Exception, e:
			print "except Aff affect ", e
			pass

	def BINARY_NEW_RemoveAffect(self, type, pointIdx):
		if type == chr.NEW_AFFECT_MALL:
			affect = self.MALL_DESC_IDX_START + pointIdx
		else:
			affect = type

		# print "Remove Affect %s %s" % (type, pointIdx)
		self.__RemoveAffect(affect)
		self.__ArrangeImageList()

	def SetAffect(self, affect):
		self.__AppendAffect(affect)
		self.__ArrangeImageList()

	def ResetAffect(self, affect):
		self.__RemoveAffect(affect)
		self.__ArrangeImageList()

	def SetLoverInfo(self, name, lovePoint):
		image = LovePointImage()
		image.SetParent(self)
		image.SetLoverInfo(name, lovePoint)
		self.lovePointImage = image
		self.__ArrangeImageList()

	def ShowLoverState(self):
		if self.lovePointImage:
			self.lovePointImage.Show()
			self.__ArrangeImageList()

	def HideLoverState(self):
		if self.lovePointImage:
			self.lovePointImage.Hide()
			self.__ArrangeImageList()

	def ClearLoverState(self):
		self.lovePointImage = None
		self.__ArrangeImageList()

	def OnUpdateLovePoint(self, lovePoint):
		if self.lovePointImage:
			self.lovePointImage.OnUpdateLovePoint(lovePoint)

	def SetHorseState(self, level, health, battery):
		if level == 0:
			self.horseImage = None
		else:
			image = HorseImage()
			image.SetParent(self)
			image.SetState(level, health, battery)
			image.Show()

			self.horseImage=image
		self.__ArrangeImageList()

	def SetPlayTime(self, playTime):
		self.serverPlayTime = playTime
		self.clientPlayTime = app.GetTime()

		if localeInfo.IsVIETNAM():
			image = PlayTimeImage()
			image.SetParent(self)
			image.SetPlayTime(playTime)
			image.Show()

			self.playTimeImage=image
			self.__ArrangeImageList()

	if app.ENABLE_CONQUEROR_LEVEL:
		def SetSungMaAffectImage(self, str, hp, move, immune):
			image = SungMaAffectImage()
			image.SetParent(self)
			image.SetSungmaValue(str, hp, move, immune)
			image.Show()

			self.sungmaImage = image
			self.__ArrangeImageList()

	def __AppendAffect(self, affect):
		if self.affectImageDict.has_key(affect):
			return

		try:
			affectData = self.AFFECT_DATA_DICT[affect]
		except KeyError:
			return

		name = affectData[0]
		filename = affectData[1]

		skillIndex = player.AffectIndexToSkillIndex(affect)
		if 0 != skillIndex:
			name = skill.GetSkillName(skillIndex)

		image = AffectImage()
		image.SetParent(self)
		image.SetSkillAffectFlag(TRUE)

		try:
			image.LoadImage(filename)
		except:
			pass

		image.SetToolTipText(name, 0, 40)
		image.SetScale(0.7, 0.7)
		image.Show()
		self.affectImageDict[affect] = image

	def __RemoveAffect(self, affect):
		"""
		if affect == chr.NEW_AFFECT_AUTO_SP_RECOVERY:
			self.autoPotionImageSP.Hide()

		if affect == chr.NEW_AFFECT_AUTO_HP_RECOVERY:
			self.autoPotionImageHP.Hide()
		"""

		if not self.affectImageDict.has_key(affect):
			#print "__RemoveAffect %s ( No Affect )" % affect
			return

		#print "__RemoveAffect %s ( Affect )" % affect
		del self.affectImageDict[affect]

		self.__ArrangeImageList()

	def __ArrangeImageList(self):
		if not m2Info.ENABLE_SORT_AFFECTS:
			width = len(self.affectImageDict) * self.IMAGE_STEP

			if self.lovePointImage:
				width += self.IMAGE_STEP

			if self.horseImage:
				width += self.IMAGE_STEP

			if app.ENABLE_CONQUEROR_LEVEL and self.sungmaImage:
				width += self.IMAGE_STEP

			if app.ENABLE_GROWTH_PET_SYSTEM:
				width += len(self.petSkillaffectImageDict) * self.IMAGE_STEP

			self.SetSize(width, 26)

		xPos = 0

		if app.ENABLE_GROWTH_PET_SYSTEM:
			tempDict = {}
			for value in self.petSkillaffectImageDict.values():
				tempDict[value[0]] = value[1]

			for value in range(1,4):
				if tempDict.has_key(value):
					tempDict[value].SetPosition(xPos, 0)
					xPos += self.IMAGE_STEP

		if m2Info.ENABLE_SORT_AFFECTS:
			yPos = 0
			AffectCount = 0

		if self.lovePointImage:
			if self.lovePointImage.IsShow():
				self.lovePointImage.SetPosition(xPos, 0)
				xPos += self.IMAGE_STEP
				if m2Info.ENABLE_SORT_AFFECTS:
					AffectCount += 1

		if self.horseImage:
			self.horseImage.SetPosition(xPos, 0)
			xPos += self.IMAGE_STEP
			if m2Info.ENABLE_SORT_AFFECTS:
				AffectCount += 1

		if app.ENABLE_CONQUEROR_LEVEL and self.sungmaImage:
			self.sungmaImage.SetPosition(xPos, 0)
			xPos += self.IMAGE_STEP
			if m2Info.ENABLE_SORT_AFFECTS:
				AffectCount += 1

		for image in self.affectImageDict.values():
			if m2Info.ENABLE_SORT_AFFECTS:
				image.SetPosition(xPos, yPos)
			else:
				image.SetPosition(xPos, 0)

			xPos += self.IMAGE_STEP

			if m2Info.ENABLE_SORT_AFFECTS:
				AffectCount += 1
				if AffectCount % 30 == 0:
					yPos += self.IMAGE_STEP
					xPos = 0

		if m2Info.ENABLE_SORT_AFFECTS:
			self.SetSize(32 * self.IMAGE_STEP, yPos + self.IMAGE_STEP)

	def OnUpdate(self):
		try:
			if app.GetGlobalTimeStamp() > self.lastUpdateTime:
			#if app.GetGlobalTime() - self.lastUpdateTime > 500:
			#if 0 < app.GetGlobalTime():
				#self.lastUpdateTime = app.GetGlobalTime()
				self.lastUpdateTime = app.GetGlobalTimeStamp()

				for image in self.affectImageDict.values():
					if image.GetAffect() == chr.NEW_AFFECT_AUTO_HP_RECOVERY or image.GetAffect() == chr.NEW_AFFECT_AUTO_SP_RECOVERY:
						image.UpdateAutoPotionDescription()
						continue

					if app.ENABLE_SET_ITEM:
						if image.GetAffect() == chr.NEW_AFFECT_SET_ITEM:
							continue

					if app.ENABLE_TREASURE_HUNT:
						if image.GetAffect() in (chr.AFFECT_INCREASE_REFINE_PCT, chr.AFFECT_REFINE_FREE_MATERIAL):
							image.UpdateTreasureHuntRefineBuffDescription()
							continue

					if not image.IsSkillAffect():
						image.UpdateDescription()

		except Exception, e:
			print "AffectShower::OnUpdate error : ", e

	if app.ENABLE_GROWTH_PET_SYSTEM:
		def SetPetSkillAffect(self, index, affect):
			if self.__AppendPetSkillAffect(index, affect):
				self.__ArrangeImageList()

		def ClearPetSkillAffect(self):
			self.petSkillaffectImageDict.clear()
			self.__ArrangeImageList()

		def __AppendPetSkillAffect(self, index, affect):
			if self.petSkillaffectImageDict.has_key(affect):
				return False

			filename = skill.GetPetSkillIconPath(affect)
			if "" == filename:
				return False

			(pet_skill_name, pet_skill_desc, pet_skill_use_type, pet_skill_cool_time) = skill.GetPetSkillInfo(affect)

			image = GrowthPetImage()
			image.SetParent(self)

			try:
				image.LoadImage(filename)
			except:
				print "LoadImage Except nn"
				return False

			image.SetToolTipText(pet_skill_name, 0, 40)
			image.SetDescription(pet_skill_desc)
			image.SetScale(0.7, 0.7)
			image.Show()

			self.petSkillaffectImageDict[affect] = [index, image]
			return True
