import app
import constInfo
import background
import shop

if app.ENABLE_GENDER_ALIGNMENT:
	import chr, net
	GENDER_FEMALE = 0
	GENDER_MALE = 1

MAP_TRENT02 = "MAP_TRENT02"
MAP_WL = "MAP_WL"
MAP_NUSLUCK = "MAP_NUSLUCK" 
MAP_TREE2 = "MAP_TREE2"

BLEND_POTION_NO_TIME = "BLEND_POTION_NO_TIME"
BLEND_POTION_NO_INFO = "BLEND_POTION_NO_INFO"

APP_TITLE = "Valmeryn2"

GUILD_HEADQUARTER = "Main Building"
GUILD_FACILITY = "Facility"
GUILD_OBJECT = "Object"
GUILD_MEMBER_COUNT_INFINITY = "INFINITY"

LOGIN_FAILURE_WEB_BLOCK = "BLOCK_LOGIN(WEB)"
LOGIN_FAILURE_BLOCK_LOGIN = "BLOCK_LOGIN"
CHANNEL_NOTIFY_FULL = "CHANNEL_NOTIFY_FULL"

GUILD_BUILDING_LIST_TXT = app.GetLocalePath() + "/GuildBuildingList.txt"

GUILD_MARK_MIN_LEVEL = "3"
GUILD_MARK_NOT_ENOUGH_LEVEL = "±ÊµÂ∑π∫ß 3¿ÃªÛ ∫Œ≈Õ ∞°¥…«’¥œ¥Ÿ."

ERROR_MARK_UPLOAD_NEED_RECONNECT = "UploadMark: Reconnect to game"
ERROR_MARK_CHECK_NEED_RECONNECT = "CheckMark: Reconnect to game"

VIRTUAL_KEY_ALPHABET_LOWERS = r"[1234567890]/qwertyuiop\=asdfghjkl;`'zxcvbnm.,"
VIRTUAL_KEY_ALPHABET_UPPERS = r'{1234567890}?QWERTYUIOP|+ASDFGHJKL:~"ZXCVBNM<>'
VIRTUAL_KEY_SYMBOLS = '!@#$%^&*()_+|{}:"<>?~'
VIRTUAL_KEY_NUMBERS = "1234567890-=\[];',./`"
VIRTUAL_KEY_SYMBOLS_BR = '!@#$%^&*()_+|{}:"<>?~·‡„‚ÈËÍÌÏÛÚÙı˙˘Á'

__IS_ENGLISH = "ENGLISH" == app.GetLocaleServiceName()
__IS_HONGKONG = "HONGKONG" == app.GetLocaleServiceName()
__IS_NEWCIBN = "locale/newcibn" == app.GetLocalePath()
__IS_EUROPE = "EUROPE" == app.GetLocaleServiceName()
__IS_CANADA = "locale/ca" == app.GetLocalePath()
__IS_BRAZIL = "locale/br" == app.GetLocalePath()
__IS_SINGAPORE = "locale/sg" == app.GetLocalePath()
__IS_VIETNAM = "locale/vn" == app.GetLocalePath()
__IS_ARABIC = "locale/ae" == app.GetLocalePath()
__IS_CIBN10 = "locale/cibn10" == app.GetLocalePath()
__IS_WE_KOREA = "locale/we_korea" == app.GetLocalePath()
__IS_TAIWAN = "locale/taiwan" == app.GetLocalePath()
__IS_JAPAN = "locale/japan" == app.GetLocalePath()
LOGIN_FAILURE_WRONG_SOCIALID = "ASDF"
LOGIN_FAILURE_SHUTDOWN_TIME = "ASDF"

if __IS_CANADA:
	__IS_EUROPE = True

def IsYMIR():
	return "locale/ymir" == app.GetLocalePath()

def IsJAPAN():
	return "locale/japan" == app.GetLocalePath()

def IsENGLISH():
	global __IS_ENGLISH
	return __IS_ENGLISH

def IsHONGKONG():
	global __IS_HONGKONG
	return __IS_HONGKONG

def IsTAIWAN():
	return "locale/taiwan" == app.GetLocalePath()

def IsNEWCIBN():
	return "locale/newcibn" == app.GetLocalePath()

def IsCIBN10():
	global __IS_CIBN10
	return __IS_CIBN10

def IsEUROPE():
	global __IS_EUROPE
	return __IS_EUROPE

def IsCANADA():
	global __IS_CANADA
	return __IS_CANADA

def IsBRAZIL():
	global __IS_BRAZIL
	return __IS_BRAZIL

def IsVIETNAM():
	global __IS_VIETNAM
	return __IS_VIETNAM

def IsSINGAPORE():
	global __IS_SINGAPORE
	return __IS_SINGAPORE

def IsARABIC():
	global __IS_ARABIC
	return __IS_ARABIC

def IsWE_KOREA():
	return "locale/we_korea" == app.GetLocalePath()

# SUPPORT_NEW_KOREA_SERVER
def LoadLocaleData():
	if IsYMIR():
		import net
		SERVER = "ƒËµµ º≠πˆ"
		if SERVER == net.GetServerInfo()[:len(SERVER)]:
			app.SetCHEONMA(0)
			app.LoadLocaleData("locale/we_korea")
			constInfo.ADD_DEF_BONUS_ENABLE = 0
		else:
			app.SetCHEONMA(1)
			app.LoadLocaleData("locale/ymir")
			constInfo.ADD_DEF_BONUS_ENABLE = 1
	else:
		app.LoadLocaleData(app.GetLocalePath())

def IsCHEONMA():
	return IsYMIR()

# END_OF_SUPPORT_NEW_KOREA_SERVER

def mapping(**kwargs): return kwargs

def SNA(text):
	def f(x):
		return text
	return f

def SA(text):
	def f(x):
		return text % x
	return f

def SAN(text):
	def f(x1, x2):
		return text % x1
	return f

def SAA(text):
	def f(x1, x2):
		return text % (x1, x2)
	return f

def SAAAA(text):
	def f(x1, x2, x3, x4):
		return text % (x1, x2, x3, x4)
	return f

def LoadLocaleFile(srcFileName, localeDict):
	funcDict = {"SA":SA, "SNA":SNA, "SAA":SAA, "SAN":SAN, "SAAAA":SAAAA,}

	lineIndex = 1

	try:
		lines = open(srcFileName, "r").readlines()
	except IOError:
		import dbg
		dbg.LogBox("LoadLocaleError(%(srcFileName)s)" % locals())
		app.Abort()

	for line in lines:
		try:
			tokens = line[:-1].split("\t")
			if len(tokens) == 2:
				localeDict[tokens[0]] = tokens[1]
			elif len(tokens) >= 3:
				type = tokens[2].strip()
				if type:
					localeDict[tokens[0]] = funcDict[type](tokens[1])
				else:
					localeDict[tokens[0]] = tokens[1]
			else:
				raise RuntimeError, "Unknown TokenSize"

			lineIndex += 1
		except:
			import dbg
			dbg.LogBox("%s: line(%d): %s" % (srcFileName, lineIndex, line), "Error")
			raise

all = ["locale", "error"]

if IsEUROPE() and IsBRAZIL():
	FN_GM_MARK = "locale/common/effect/gm.mse"
	LOCALE_FILE_NAME = "%s/locale_game.txt" % app.GetLocalePath()
	NEW_LOCALE_FILE_NAME = "%s/new_locale_game.txt" % app.GetLocalePath()

	constInfo.IN_GAME_SHOP_ENABLE = 0
elif IsSINGAPORE():
	FN_GM_MARK = "locale/common/effect/gm.mse"
	LOCALE_FILE_NAME = "%s/locale_game.txt" % app.GetLocalePath()
	NEW_LOCALE_FILE_NAME = "%s/new_locale_game.txt" % app.GetLocalePath()

	constInfo.IN_GAME_SHOP_ENABLE = 0
elif IsNEWCIBN():
	##∞‘¿”∏Ì¿Ã±˙¡¯¥Ÿ.
	APP_TITLE = "–¬“–ÃÏ2"
	FN_GM_MARK = "locale/common/effect/gm.mse"
	LOCALE_FILE_NAME = "%s/locale_game.txt" % app.GetLocalePath()
	NEW_LOCALE_FILE_NAME = "%s/new_locale_game.txt" % app.GetLocalePath()

	constInfo.IN_GAME_SHOP_ENABLE = 1
elif IsTAIWAN():
	APP_TITLE = "∞´III∞Í"
	FN_GM_MARK = "locale/common/effect/gm.mse"
	LOCALE_FILE_NAME = "%s/locale_game.txt" % app.GetLocalePath()
	NEW_LOCALE_FILE_NAME = "%s/new_locale_game.txt" % app.GetLocalePath()

	constInfo.IN_GAME_SHOP_ENABLE = 1
else:
	FN_GM_MARK = "locale/common/effect/gm.mse"
	LOCALE_FILE_NAME = "%s/locale_game.txt" % app.GetLocalePath()
	NEW_LOCALE_FILE_NAME = "%s/new_locale_game.txt" % app.GetLocalePath()

	constInfo.IN_GAME_SHOP_ENABLE = 1

LoadLocaleFile(LOCALE_FILE_NAME, locals())
LoadLocaleFile(NEW_LOCALE_FILE_NAME, locals())

dictSingleWord = {
	"m":1, "n":1, "r":1, "M":1, "N":1, "R":1, "l":1, "L":1, "1":1, "3":1, "6":1, "7":1, "8":1, "0":1,
}

dictDoubleWord = {
	"∞°":1, "∞º":1, "∞≈":1, "∞‹":1, "∞Ì":1, "±≥":1, "±∏":1, "±‘":1, "±◊":1, "±‚":1, "∞≥":1, "∞¬":1, "∞‘":1, "∞Ë":1, "∞˙":1, "±•":1, "±≈":1, "±À":1, "±´":1, "±Õ":1, "±·":1,
	"±Ó":1, "≤•":1, "≤®":1, "≤∏":1, "≤ø":1, "≤ÿ":1, "≤Ÿ":1, "≤Û":1, "≤Ù":1, "≥¢":1, "±˙":1, "É∆":1, "≤≤":1, "≤æ":1, "≤ ":1, "≤œ":1, "≤„":1, "≤Á":1, "≤“":1, "≤Ó":1, "Ö ":1,
	"≥™":1, "≥ƒ":1, "≥ ":1, "≥‡":1, "≥Î":1, "¥¢":1, "¥©":1, "¥∫":1, "¥¿":1, "¥œ":1, "≥ª":1, "Üv":1, "≥◊":1, "≥È":1, "≥ˆ":1, "áR":1, "¥≤":1, "¥¥":1, "≥˙":1, "¥µ":1, "¥Ã":1,
	"¥Ÿ":1, "¥Ù":1, "¥ı":1, "µÆ":1, "µµ":1, "µÕ":1, "µŒ":1, "µ‡":1, "µÂ":1, "µ":1, "¥Î":1, "à€":1, "µ•":1, "µ≥":1, "µ¬":1, "µ≈":1, "µ÷":1, "µÿ":1, "µ«":1, "µ⁄":1, "µÔ":1,
	"µ˚":1, "ãx":1, "∂∞":1, "∂≈":1, "∂«":1, "å√":1, "∂—":1, "çè":1, "∂ﬂ":1, "∂Ï":1, "∂ß":1, "ãö":1, "∂º":1, "ãÛ":1, "∂Ã":1, "∂Œ":1, "åÙ":1, "∂ÿ":1, "∂œ":1, "∂Ÿ":1, "∂Á":1,
	"∂Û":1, "∑™":1, "∑Ø":1, "∑¡":1, "∑Œ":1, "∑·":1, "∑Á":1, "∑˘":1, "∏£":1, "∏Æ":1, "∑°":1, "ém":1, "∑π":1, "∑ ":1, "∑÷":1, "èO":1, "∑Ô":1, "∑Ò":1, "∑⁄":1, "∑Ú":1, "êl":1,
	"∏∂":1, "∏œ":1, "∏”":1, "∏Á":1, "∏":1, "π¶":1, "π´":1, "π¬":1, "π«":1, "πÃ":1, "∏≈":1, "êŸ":1, "∏ﬁ":1, "∏Ô":1, "∏˙":1, "ë¿":1, "ππ":1, "πæ":1, "∏˛":1, "πø":1, "íﬁ":1,
	"πŸ":1, "πÚ":1, "πˆ":1, "∫≠":1, "∫∏":1, "∫Ã":1, "∫Œ":1, "∫‰":1, "∫Í":1, "∫Ò":1, "πË":1, "ìé":1, "∫£":1, "∫∂":1, "∫¡":1, "∫ƒ":1, "∫€":1, "∫ﬁ":1, "∫∆":1, "∫ﬂ":1, "ïë":1,
	"∫¸":1, "ª≤":1, "ªµ":1, "ª¿":1, "ª«":1, "ªœ":1, "ª—":1, "ªÿ":1, "ª⁄":1, "ªﬂ":1, "ª©":1, "ï˚":1, "ªæ":1, "ñß":1, "ñÿ":1, "ñÙ":1, "ó®":1, "óƒ":1, "ªŒ":1, "ó‡":1, "òu":1,
	"ªÁ":1, "ª˛":1, "º≠":1, "º≈":1, "º“":1, "ºÓ":1, "ºˆ":1, "Ω¥":1, "Ω∫":1, "Ω√":1, "ªı":1, "º®":1, "ºº":1, "ºŒ":1, "º›":1, "º‚":1, "Ω§":1, "Ω¶":1, "ºË":1, "Ω¨":1, "ö√":1,
	"ΩŒ":1, "õX":1, "Ω·":1, "õ«":1, "ΩÓ":1, "æ§":1, "æ•":1, "ùo":1, "æ≤":1, "ææ":1, "Ωÿ":1, "õy":1, "ΩÍ":1, "õ„":1, "Ω˜":1, "Ω˚":1, "æ¨":1, "æÆ":1, "Ω˝":1, "æØ":1, "æ∫":1,
	"æ∆":1, "æﬂ":1, "æÓ":1, "ø©":1, "ø¿":1, "ø‰":1, "øÏ":1, "¿Ø":1, "¿∏":1, "¿Ã":1, "æ÷":1, "æÍ":1, "ø°":1, "øπ":1, "øÕ":1, "ø÷":1, "øˆ":1, "ø˛":1, "ø‹":1, "¿ß":1, "¿«":1,
	"¿⁄":1, "¿":1, "¿˙":1, "¡Æ":1, "¡∂":1, "¡“":1, "¡÷":1, "¡Í":1, "¡Ó":1, "¡ˆ":1, "¿Á":1, "¿˜":1, "¡¶":1, "¡µ":1, "¡¬":1, "¡»":1, "¡‡":1, "¡‚":1, "¡À":1, "¡„":1, "£p":1,
	"¬•":1, "¬π":1, "¬º":1, "¬«":1, "¬…":1, "ßc":1, "¬ﬁ":1, "¬È":1, "¬Í":1, "¬Ó":1, "¬∞":1, "§ä":1, "¬≈":1, "•ô":1, "¬“":1, "¬÷":1, "¬Â":1, "®R":1, "¬ÿ":1, "¬Ë":1, "©n":1,
	"¬˜":1, "√≠":1, "√≥":1, "√ƒ":1, "√ ":1, "√›":1, "√ﬂ":1, "√Ú":1, "√˜":1, "ƒ°":1, "√§":1, "™â":1, "√º":1, "√«":1, "√“":1, "¨Ç":1, "√Á":1, "√È":1, "√÷":1, "√Î":1, "ØM":1,
	"ƒ´":1, "ƒº":1, "ƒø":1, "ƒ—":1, "ƒ⁄":1, "ƒÏ":1, "ƒÌ":1, "≈•":1, "≈©":1, "≈∞":1, "ƒ≥":1, "∞m":1, "ƒ…":1, "ƒŸ":1, "ƒ‚":1, "ƒË":1, "ƒı":1, "ƒ˘":1, "ƒÍ":1, "ƒ˚":1, "¥î":1,
	"≈∏":1, "≈À":1, "≈Õ":1, "≈ﬂ":1, "≈‰":1, "≈Ù":1, "≈ı":1, "∆©":1, "∆Æ":1, "∆º":1, "≈¬":1, "∂O":1, "≈◊":1, "≈‚":1, "≈Ì":1, "≈Ô":1, "≈˝":1, "∆°":1, "≈":1, "∆¢":1, "∆∑":1,
	"∆ƒ":1, "∆Ÿ":1, "∆€":1, "∆Ï":1, "∆˜":1, "«•":1, "«™":1, "«ª":1, "«¡":1, "««":1, "∆–":1, "ªó":1, "∆‰":1, "∆Û":1, "«°":1, "Ωç":1, "«¥":1, "øR":1, "«£":1, "«∂":1, "¿c":1,
	"«œ":1, "«·":1, "«„":1, "«Ù":1, "»£":1, "»ø":1, "»ƒ":1, "»ﬁ":1, "»Â":1, "»˜":1, "«ÿ":1, "¡Ö":1, "«Ï":1, "«˝":1, "»≠":1, "»≥":1, "»Ã":1, "»—":1, "»∏":1, "»÷":1, "»Ò":1,
}

locale = mapping(
)

def GetAuxiliaryWordType(text):
	textLength = len(text)

	if textLength > 1:
		singleWord = text[-1]

		if (singleWord >= '0' and singleWord <= '9') or\
			(singleWord >= 'a' and singleWord <= 'z') or\
			(singleWord >= 'A' and singleWord <= 'Z'):
			if not dictSingleWord.has_key(singleWord):
				return 1

		elif dictDoubleWord.has_key(text[-2:]):
			return 1

	return 0

def CutMoneyString(sourceText, startIndex, endIndex, insertingText, backText):
	sourceLength = len(sourceText)

	if sourceLength < startIndex:
		return backText

	text = sourceText[max(0, sourceLength-endIndex):sourceLength-startIndex]

	if not text:
		return backText

	if int(text) <= 0:
		return backText

	text = str(int(text))

	if backText:
		backText = " " + backText

	return text + insertingText + backText

if app.ENABLE_GEM_SYSTEM:
	def SecondToHMGolbal(time):
		if time < 60:
			return "00:01"

		minute = int((time / 60) % 60)
		hour = int((time / 60) / 60)

		text = ""

		if hour > 0:
			if hour >= 10:
				text += str(hour) + ":"
			else:
				text += "0" + str(hour) + ":"
		else:
			text += "00:"

		if minute > 0:
			if minute >= 10:
				text += str(minute)
			else:
				text += "0" + str(minute)

		return text

def SecondToDHMS(time):
	if time < 60:
		if IsARABIC():
			return "%.2f %s" % (time, SECOND)
		else:
			return "%.2f %s" % (time, SECOND)

	second = int(time % 60)
	minute = int((time / 60) % 60)
	hour = int((time / 60) / 60) % 24
	day = int(int((time / 60) / 60) / 24)

	text = ""

	if day > 0:
		text += str(day) + DAY
		text += " "

	if hour > 0:
		text += str(hour) + HOUR
		text += " "

	if minute > 0:
		text += str(minute) + MINUTE

	if second > 0:
		text += str(second) + SECOND

	return text

def SecondToDHM(time):
	if time < 60:
		if IsARABIC():
			return "%.2f %s" % (time, SECOND)
		else:
			return "0" + MINUTE

	second = int(time % 60)
	minute = int((time / 60) % 60)
	hour = int((time / 60) / 60) % 24
	day = int(int((time / 60) / 60) / 24)

	text = ""

	if day > 0:
		text += str(day) + DAY
		text += " "

	if hour > 0:
		text += str(hour) + HOUR
		text += " "

	if minute > 0:
		text += str(minute) + MINUTE

	return text

def SecondToHM(time):
	if time < 60:
		if IsARABIC():
			return "%.2f %s" % (time, SECOND)
		else:
			return "0" + MINUTE

	second = int(time % 60)
	minute = int((time / 60) % 60)
	hour = int((time / 60) / 60)

	text = ""

	if hour > 0:
		text += str(hour) + HOUR
		if hour > 0:
			text += " "

	if minute > 0:
		text += str(minute) + MINUTE

	return text

def SecondToDay(time):
	if time < 60:
		return "1" + DAY

	second = int(time % 60)
	minute = int((time / 60) % 60)
	hour = int((time / 60) / 60) % 24
	day = int(int((time / 60) / 60) / 24)

	if day < 1:
		day = 1

	if day > 9999:
		day = 9999

	text = str(day) + DAY
	return text

def SecondToDayNumber(time):
	if time < 60:
		return 1

	second = int(time % 60)
	minute = int((time / 60) % 60)
	hour = int((time / 60) / 60) % 24
	day = int(int((time / 60) / 60) / 24)

	if day < 1:
		day = 1

	if day > 9999:
		day = 9999

	return day

def SecondToH(time):
	hour = int((time / 60) / 60)

	text = ""
	hour = max(0, hour)
	text += str(hour)

	return text

if app.ENABLE_GENDER_ALIGNMENT:
	def GetAlignmentTitleName(currentAlignment):
		titleNameTuple = TITLE_NAME_DICT.get(chr.RaceToSex(net.GetMainActorRace()), ('UNKNOWN_GENDER',))

		for alignmentIndex, alignmentValue in enumerate((12000, 8000, 4000, 1000, 0, -4000, -8000, -12000)):
			if currentAlignment >= alignmentValue:
				return titleNameTuple[alignmentIndex]

		return titleNameTuple[-1]
else:
	def GetAlignmentTitleName(alignment):
		if alignment >= 12000:
			return TITLE_NAME_LIST[0]
		elif alignment >= 8000:
			return TITLE_NAME_LIST[1]
		elif alignment >= 4000:
			return TITLE_NAME_LIST[2]
		elif alignment >= 1000:
			return TITLE_NAME_LIST[3]
		elif alignment >= 0:
			return TITLE_NAME_LIST[4]
		elif alignment > -4000:
			return TITLE_NAME_LIST[5]
		elif alignment > -8000:
			return TITLE_NAME_LIST[6]
		elif alignment > -12000:
			return TITLE_NAME_LIST[7]

		return TITLE_NAME_LIST[8]

OPTION_PVPMODE_MESSAGE_DICT = {
	0 : PVP_MODE_NORMAL,
	1 : PVP_MODE_REVENGE,
	2 : PVP_MODE_KILL,
	3 : PVP_MODE_PROTECT,
	4 : PVP_MODE_GUILD,
}

error = mapping(
	CREATE_WINDOW = GAME_INIT_ERROR_MAIN_WINDOW,
	CREATE_CURSOR = GAME_INIT_ERROR_CURSOR,
	CREATE_NETWORK = GAME_INIT_ERROR_NETWORK,
	CREATE_ITEM_PROTO = GAME_INIT_ERROR_ITEM_PROTO,
	CREATE_MOB_PROTO = GAME_INIT_ERROR_MOB_PROTO,
	CREATE_NO_DIRECTX = GAME_INIT_ERROR_DIRECTX,
	CREATE_DEVICE = GAME_INIT_ERROR_GRAPHICS_NOT_EXIST,
	CREATE_NO_APPROPRIATE_DEVICE = GAME_INIT_ERROR_GRAPHICS_BAD_PERFORMANCE,
	CREATE_FORMAT = GAME_INIT_ERROR_GRAPHICS_NOT_SUPPORT_32BIT,
	NO_ERROR = ""
)

GUILDWAR_NORMAL_DESCLIST = [GUILD_WAR_USE_NORMAL_MAP, GUILD_WAR_LIMIT_30MIN, GUILD_WAR_WIN_CHECK_SCORE]
GUILDWAR_WARP_DESCLIST = [GUILD_WAR_USE_BATTLE_MAP, GUILD_WAR_WIN_WIPE_OUT_GUILD, GUILD_WAR_REWARD_POTION]
GUILDWAR_CTF_DESCLIST = [GUILD_WAR_USE_BATTLE_MAP, GUILD_WAR_WIN_TAKE_AWAY_FLAG1, GUILD_WAR_WIN_TAKE_AWAY_FLAG2, GUILD_WAR_REWARD_POTION]

MINIMAP_ZONE_NAME_DICT = {
	"metin2_map_treasure_hunt" : "Hazine Av\xfd",
	"metin2_map_a1" : MAP_A1,
	"map_a2" : MAP_A2,
	"metin2_map_a3" : MAP_A3,
	"metin2_map_guild_01" : MAP_A3,
	"metin2_map_monkey_dungeon_11" : MAP_MONKEY_DUNGEON_11,
	"metin2_guild_village_01" : GUILD_VILLAGE_01,
	"metin2_map_b1" : MAP_B1,
	"map_b2" : MAP_B2,
	"metin2_map_b3" : MAP_B3,
	"metin2_map_guild_02" : MAP_GUILD_02,
	"metin2_map_monkey_dungeon_12" : MAP_MONKEY_DUNGEON_12,
	"metin2_guild_village_02" : GUILD_VILLAGE_02,
	"metin2_map_c1" : MAP_C1,
	"map_c2" : MAP_C2,
	"metin2_map_c3" : MAP_C3,
	"metin2_map_guild_03" : MAP_GUILD_03,
	"metin2_map_monkey_dungeon_13" : MAP_MONKEY_DUNGEON_13,
	"metin2_guild_village_03" : GUILD_VILLAGE_03,
	"map_n_snowm_01" : MAP_N_SNOWM_01,
	"metin2_map_n_flame_01" : MAP_N_FLAME_01,
	"metin2_map_n_desert_01" : MAP_N_DESERT_01,
	"map_n_threeway" : MAP_N_THREEWAY,
	"metin2_map_milgyo" : MAP_MILGYO,
	"metin2_map_deviltower1" : MAP_DEVILTOWER1,
	"metin2_map_trent" : MAP_TRENT,
	"metin2_map_trent02" : MAP_TRENT02,
	"metin2_map_wl_01" : MAP_WL_01,
	"metin2_map_nusluck01" : MAP_NUSLUCK01,
	"metin2_map_spiderdungeon_02" : MAP_SPIDERDUNGEON_02,
	"metin2_map_skipia_dungeon_01" : MAP_SKIPIA_DUNGEON_01,
	"metin2_map_skipia_dungeon_02" : MAP_SKIPIA_DUNGEON_02,
	"metin2_map_wedding_01" : MAP_WEDDING_01,
	"metin2_map_e1_01" : MAP_E,
	"metin2_map_e1_02" : MAP_E,
	"metin2_map_e1_03" : MAP_E,
	"metin2_map_t1" : MAP_T1,
	"metin2_map_spiderdungeon" : MAP_SPIDERDUNGEON,
	"metin2_map_t2" : MAP_T2,
	"metin2_map_monkeydungeon" : MAP_MONKEY_DUNGEON,
	"metin2_map_monkeydungeon_02" : MAP_MONKEY_DUNGEON2,
	"metin2_map_monkeydungeon_03" : MAP_MONKEY_DUNGEON3,
	"metin2_map_t3" : MAP_T3,
	"metin2_map_t4" : MAP_T4,
	"metin2_map_duel" : MAP_DUEL,
	"season1/metin2_map_oxevent" : MAP_OXEVENT,
	"metin2_map_sungzi" : MAP_SUNGZI,
	"metin2_map_sungzi_flame_hill_01" : MAP_SUNGZI_FLAME_HILL_01,
	"metin2_map_sungzi_flame_hill_02" : MAP_SUNGZI_FLAME_HILL_02,
	"metin2_map_sungzi_flame_hill_03" : MAP_SUNGZI_FLAME_HILL_03,
	"metin2_map_sungzi_snow" : MAP_SUNGZI_SNOW,
	"metin2_map_sungzi_snow_pass01" : MAP_SUNGZI_SNOW_PASS01,
	"metin2_map_sungzi_snow_pass02" : MAP_SUNGZI_SNOW_PASS02,
	"metin2_map_sungzi_snow_pass03" : MAP_SUNGZI_SNOW_PASS03,
	"metin2_map_sungzi_desert_01" : MAP_SUNGZI_DESERT_01,
	"metin2_map_sungzi_desert_hill_01" : MAP_SUNGZI_DESERT_HILL_01,
	"metin2_map_sungzi_desert_hill_02" : MAP_SUNGZI_DESERT_HILL_02,
	"metin2_map_sungzi_desert_hill_03" : MAP_SUNGZI_DESERT_HILL_03,
	"metin2_guild_war1" : GUILD_WAR1,
	"metin2_guild_war2" : GUILD_WAR2,
	"metin2_guild_war3" : GUILD_WAR3,
	"metin2_guild_war4" : GUILD_WAR4,
	"metin2_map_empirewar01" : MAP_EMPIREWAR01,
	"metin2_map_empirewar02" : MAP_EMPIREWAR02,
	"metin2_map_empirewar03" : MAP_EMPIREWAR03,
	"gm_guild_build" : MAP_PATHWAY_ICE_02,
	"metin2_map_pvp_arena" : MAP_PATHWAY_ICE_03,
	"metin2_map_skipia_dungeon_boss" : MAP_SKIPIA_DUNGEON_BOSS,
	"metin2_map_devilscatacomb" : MAP_DEVILCATACOMB,
	"metin2_map_spiderdungeon_03" : MAP_SPIDERDUNGEON_03,
	"Metin2_map_CapeDragonHead" : MAP_CAPEDRAGONHEAD,
	"metin2_map_dawnmistwood" : MAP_DAWNMISTWOOD,
	"metin2_map_bayblacksand" : MAP_BAYBLACKSAND,
	"metin2_map_mt_thunder" : MAP_MT_THUNDER,
	"metin2_map_n_flame_dungeon_01" : MAP_N_FLAME_DUNGEON_01,
	"metin2_map_n_snow_dungeon_01" : MAP_N_SNOW_DUNGEON_01,
	"metin2_map_dawnmist_dungeon_01" : MAP_DAWNMIST_DUNGEON_01,
	"metin2_map_Mt_Th_dungeon_01" : MAP_MT_TH_DUNGEON_01,
	"metin2_12zi_stage" : MAP_CZ_DUNGEON,
	"metin2_map_n_flame_dragon" : MAP_N_FLAME_DRAGON,
	"metin2_map_battlefied" : MAP_BATTLE_FIELD,
	"metin2_map_defensewave" : MAP_DEFENSE_WAVE,
	"metin2_map_defensewave_port" : MAP_DEFENSE_WAVE_PORT,
	"metin2_map_mists_of_island" : MAP_MISTS_OF_ISLAND,
	"metin2_map_miniboss_01" : MAP_MINIBOSS_01,
	"metin2_map_miniboss_02" : MAP_MINIBOSS_02,
	"metin2_map_labyrinth" : MAP_BOSS_LABYRINTH,
	"metin2_map_boss_crack_skipia" : MAP_BOSS_CRACK_SKIPIA,
	"metin2_map_boss_crack_flame" : MAP_BOSS_CRACK_FLAME,
	"metin2_map_boss_crack_snow" : MAP_BOSS_CRACK_SNOW,
	"metin2_map_boss_crack_dawnmist" : MAP_BOSS_CRACK_DAWNMIST,
	"metin2_map_boss_awaken_skipia" : MAP_BOSS_AWAKEN_SKIPIA,
	"metin2_map_boss_awaken_flame" : MAP_BOSS_AWAKEN_FLAME,
	"metin2_map_boss_awaken_snow" : MAP_BOSS_AWAKEN_SNOW,
	"metin2_map_boss_awaken_dawnmist" : MAP_BOSS_AWAKEN_DAWNMIST,
	"metin2_guild_pve" : MAP_GUILD_PVE,
	"metin2_map_eastplain_01" : MAP_EASTPLAIN_01,
	"metin2_map_empirecastle" : MAP_EMPIRECASTLE,
	"metin2_map_battleroyale" : MAP_BATTLE_ROYALE,
	"metin2_map_eastplain_02" : MAP_EASTPLAIN_02,
	"metin2_map_eastplain_03" : MAP_EASTPLAIN_03,
	"metin2_map_elemental_01" : MAP_ELEMENTAL_DUNGEON,
	"metin2_map_elemental_02" : MAP_ELEMENTAL_DUNGEON,
	"metin2_map_elemental_03" : MAP_ELEMENTAL_DUNGEON,
	"metin2_map_elemental_04" : MAP_ELEMENTAL_DUNGEON,
	"metin2_map_maze_dungeon1" : MAP_MAZE_DUNGEON_01, 
	"metin2_map_maze_dungeon2" : MAP_MAZE_DUNGEON_02, 
	"metin2_map_maze_dungeon3" : MAP_MAZE_DUNGEON_03, 
	"metin2_map_snakevalley" : MAP_SNAKE_VALLEY,
	"metin2_map_smhdungeon_01" : MAP_SUNGMAHEE_TOWER_WAIT,
	"metin2_map_smhdungeon_02" : MAP_SUNGMAHEE_TOWER_WAIT,
	"metin2_map_icecrystalcave" : MAP_ICE_CRYSTALS_CAVE,
	"metin2_map_whitdragonvalley" : MAP_WHITE_DRAGON_VALLEY,
	"metin2_map_snake_temple_01" : MAP_SNAKE_TEMPLE_1,
	"metin2_map_snake_temple_02" : MAP_SNAKE_TEMPLE_2,
	"metin2_map_privateshop" : MAP_PRIVATE_SHOP_MAP,
	"metin2_map_whitedragoncave_01" : MAP_WHITE_DRAGON_CAVE_01,
	"metin2_map_whitedragoncave_02" : MAP_WHITE_DRAGON_CAVE_02,
	"metin2_map_whitedragoncave_boss" : MAP_WHITE_DRAGON_CAVE_BOSS,
	"metin2_map_anglar_dungeon_01" : MAP_FARMING_DUNGEON,
	"metin2_map_secretdungeon_01" : MAP_SECRET_DUNGEON,
	"metin2_map_otherworld_01" : MAP_OTHER_WORLD_01,
	"metin2_map_otherworld_02" : MAP_OTHER_WORLD_02,
	"metin2_map_otherworld_03" : MAP_OTHER_WORLD_03,
	"metin2_map_otherworld_04" : MAP_OTHER_WORLD_04,
}

JOBINFO_TITLE = [
	[JOB_WARRIOR0, JOB_WARRIOR1, JOB_WARRIOR2,],
	[JOB_ASSASSIN0, JOB_ASSASSIN1, JOB_ASSASSIN2,],
	[JOB_SURA0, JOB_SURA1, JOB_SURA2,],
	[JOB_SHAMAN0, JOB_SHAMAN1, JOB_SHAMAN2,],
	[JOB_WOLFMAN0, JOB_WOLFMAN1, JOB_WOLFMAN1,],
]

if app.WJ_SHOW_PARTY_ON_MINIMAP:
	MINIMAP_ZONE_NAME_DICT_BY_IDX = {
		0 : "",
		1 : MAP_A1,
		3 : MAP_A3,
		4 : MAP_GUILD_01,
		5 : MAP_MONKEY_DUNGEON_11,
		6 : GUILD_VILLAGE_01,
		21 : MAP_B1,
		23 : MAP_B3,
		24 : MAP_GUILD_02,
		25 : MAP_MONKEY_DUNGEON_12,
		26 : GUILD_VILLAGE_02,
		41 : MAP_C1,
		43 : MAP_C3,
		44 : MAP_GUILD_03,
		45 : MAP_MONKEY_DUNGEON_13,
		46 : GUILD_VILLAGE_03,
		61 : MAP_N_SNOWM_01,
		62 : MAP_N_FLAME_01,
		63 : MAP_N_DESERT_01,
		64 : MAP_N_THREEWAY,
		65 : MAP_MILGYO,
		66 : MAP_DEVILTOWER1,
		67 : MAP_TRENT,
		68 : MAP_TRENT02,
		69 : MAP_WL_01,
		70 : MAP_NUSLUCK01,
		71 : MAP_SPIDERDUNGEON_02,
		72 : MAP_SKIPIA_DUNGEON_01,
		73 : MAP_SKIPIA_DUNGEON_02,
		74 : MAP_N_SNOWM_02,
		75 : MAP_N_FLAME_02,
		76 : MAP_N_DESERT_02,
		77 : MAP_A2_1,
		78 : MAP_MILGYO_A,
		79 : MAP_TRENT_A,
		80 : MAP_TRENT02_A,
		81 : MAP_WEDDING_01,
		91 : MAP_E,
		92 : MAP_E,
		93 : MAP_E,
		103 : MAP_T1,
		104 : MAP_SPIDERDUNGEON,
		105 : MAP_T2,
		107 : MAP_MONKEY_DUNGEON,
		108 : MAP_MONKEY_DUNGEON2,
		109 : MAP_MONKEY_DUNGEON3,
		110 : MAP_T3,
		111 : MAP_T4,
		112 : MAP_DUEL,
		113 : MAP_OXEVENT,
		114 : MAP_SUNGZI,
		118 : MAP_SUNGZI_FLAME_HILL_01,
		119 : MAP_SUNGZI_FLAME_HILL_02,
		120 : MAP_SUNGZI_FLAME_HILL_03,
		121 : MAP_SUNGZI_SNOW,
		122 : MAP_SUNGZI_SNOW_PASS01,
		123 : MAP_SUNGZI_SNOW_PASS02,
		124 : MAP_SUNGZI_SNOW_PASS03,
		125 : MAP_SUNGZI_DESERT_01,
		126 : MAP_SUNGZI_DESERT_HILL_01,
		127 : MAP_SUNGZI_DESERT_HILL_02,
		128 : MAP_SUNGZI_DESERT_HILL_03,
		130 : GUILD_WAR1,
		131 : GUILD_WAR2,
		132 : GUILD_WAR3,
		133 : GUILD_WAR4,
		180 : METIN_TEST,
		181 : MAP_EMPIREWAR01,
		182 : MAP_EMPIREWAR02,
		183 : MAP_EMPIREWAR03,
		184 : MAP_SKIPIA_DUNGEON_011,
		185 : MAP_SKIPIA_DUNGEON_021,
		186 : MAP_SKIPIA_DUNGEON_012,
		187 : MAP_SKIPIA_DUNGEON_022,
		188 : MAP_SKIPIA_DUNGEON_013,
		189 : MAP_SKIPIA_DUNGEON_023,
		193 : MAP_SPIDERDUNGEON_02_1,
		194 : MAP_HOLYPLACE_FLAME,
		195 : MAP_PATHWAY_FLAME_01,
		196 : MAP_PATHWAY_FLAME_02,
		197 : MAP_PATHWAY_FLAME_03,
		198 : MAP_HOLYPLACE_ICE,
		199 : MAP_PATHWAY_ICE_01,
		200 : MAP_PATHWAY_ICE_02,
		201 : MAP_PATHWAY_ICE_03,
		202 : MAP_HOLYPLACE_DESERT,
		203 : MAP_PATHWAY_DESERT_01,
		204 : MAP_PATHWAY_DESERT_02,
		205 : MAP_PATHWAY_DESERT_03,
		208 : MAP_SKIPIA_DUNGEON_BOSS,
		209 : MAP_SKIPIA_DUNGEON_BOSS_1,
		210 : MAP_SKIPIA_DUNGEON_BOSS_2,
		211 : MAP_SKIPIA_DUNGEON_BOSS_3,
		216 : MAP_DEVILCATACOMB,
		217 : MAP_SPIDERDUNGEON_03,
		301 : MAP_CAPEDRAGONHEAD,
		302 : MAP_DAWNMISTWOOD,
		303 : MAP_BAYBLACKSAND,
		304 : MAP_MT_THUNDER,
		351 : MAP_N_FLAME_DUNGEON_01,
		352 : MAP_N_SNOW_DUNGEON_01,
		358 : MAP_DEFENSE_WAVE,
		359 : MAP_DEFENSE_WAVE_PORT,
		360 : MAP_MISTS_OF_ISLAND,
		361 : MAP_MINIBOSS_01,
		362 : MAP_MINIBOSS_02,
		363 : MAP_BOSS_LABYRINTH,
		364 : MAP_BOSS_CRACK_SKIPIA,
		365 : MAP_BOSS_CRACK_FLAME,
		366 : MAP_BOSS_CRACK_SNOW,
		367 : MAP_BOSS_CRACK_DAWNMIST,
		368 : MAP_BOSS_AWAKEN_SKIPIA,
		369 : MAP_BOSS_AWAKEN_FLAME,
		370 : MAP_BOSS_AWAKEN_SNOW,
		371 : MAP_BOSS_AWAKEN_DAWNMIST,
		372 : MAP_GUILD_PVE,
		373 : MAP_EASTPLAIN_01,
		374 : MAP_EMPIRECASTLE,
		375 : MAP_BATTLE_ROYALE,
		376 : MAP_EASTPLAIN_02,
		377 : MAP_EASTPLAIN_03,
		378 : MAP_ELEMENTAL_DUNGEON,
		379 : MAP_ELEMENTAL_DUNGEON,
		380 : MAP_ELEMENTAL_DUNGEON,
		381 : MAP_ELEMENTAL_DUNGEON,
		382 : MAP_MAZE_DUNGEON_01,
		383 : MAP_MAZE_DUNGEON_02,
		384 : MAP_MAZE_DUNGEON_03,
		385 : MAP_SNAKE_VALLEY,
		386 : MAP_SUNGMAHEE_TOWER_WAIT,
		387 : MAP_SUNGMAHEE_TOWER_DUNGEON,
		388 : MAP_ICE_CRYSTALS_CAVE,
		389 : MAP_WHITE_DRAGON_VALLEY,
		390 : MAP_SNAKE_TEMPLE_1,
		391 : MAP_SNAKE_TEMPLE_2,
		392 : MAP_PRIVATE_SHOP_MAP,
		393 : MAP_WHITE_DRAGON_CAVE_01,
		394 : MAP_WHITE_DRAGON_CAVE_02,
		395 : MAP_WHITE_DRAGON_CAVE_BOSS,
		396 : MAP_FARMING_DUNGEON,
		399 : MAP_SECRET_DUNGEON,
		400 : MAP_OTHER_WORLD_01,
		401 : MAP_OTHER_WORLD_02,
		402 : MAP_OTHER_WORLD_03,
		403 : MAP_OTHER_WORLD_04,
	}
	#if background.IsMapInfoByMapName("metin2_map_dawnmist_dungeon_01"):
	MINIMAP_ZONE_NAME_DICT_BY_IDX[353] = MAP_DAWNMIST_DUNGEON_01
	#if background.IsMapInfoByMapName("metin2_map_Mt_Th_dungeon_01"):
	MINIMAP_ZONE_NAME_DICT_BY_IDX[354] = MAP_MT_TH_DUNGEON_01
	#if background.IsMapInfoByMapName("metin2_map_n_flame_dragon"):
	MINIMAP_ZONE_NAME_DICT_BY_IDX[356] = MAP_N_FLAME_DRAGON
	#if background.IsMapInfoByMapName("metin2_map_battlefied"):
	MINIMAP_ZONE_NAME_DICT_BY_IDX[357] = MAP_BATTLE_FIELD
	#if background.IsMapInfoByMapName("metin2_12zi_stage"):
	MINIMAP_ZONE_NAME_DICT_BY_IDX[355] = MAP_CZ_DUNGEON

WHISPER_ERROR = {
	1 : CANNOT_WHISPER_NOT_LOGON,
	2 : CANNOT_WHISPER_DEST_REFUSE,
	3 : CANNOT_WHISPER_SELF_REFUSE,
}

NOTIFY_MESSAGE = {
	"CANNOT_EQUIP_SHOP" : CANNOT_EQUIP_IN_SHOP,
	"CANNOT_EQUIP_EXCHANGE" : CANNOT_EQUIP_IN_EXCHANGE,
}

ATTACK_ERROR_TAIL_DICT = {
	"IN_SAFE" : CANNOT_ATTACK_SELF_IN_SAFE,
	"DEST_IN_SAFE" : CANNOT_ATTACK_DEST_IN_SAFE,
}

SHOT_ERROR_TAIL_DICT = {
	"EMPTY_ARROW" : CANNOT_SHOOT_EMPTY_ARROW,
	"IN_SAFE" : CANNOT_SHOOT_SELF_IN_SAFE,
	"DEST_IN_SAFE" : CANNOT_SHOOT_DEST_IN_SAFE,
}

USE_SKILL_ERROR_TAIL_DICT = {
	"IN_SAFE" : CANNOT_SKILL_SELF_IN_SAFE,
	"NEED_TARGET" : CANNOT_SKILL_NEED_TARGET,
	"NEED_EMPTY_BOTTLE" : CANNOT_SKILL_NEED_EMPTY_BOTTLE,
	"NEED_POISON_BOTTLE" : CANNOT_SKILL_NEED_POISON_BOTTLE,
	"REMOVE_FISHING_ROD" : CANNOT_SKILL_REMOVE_FISHING_ROD,
	"NOT_YET_LEARN" : CANNOT_SKILL_NOT_YET_LEARN,
	"NOT_MATCHABLE_WEAPON" : CANNOT_SKILL_NOT_MATCHABLE_WEAPON,
	"WAIT_COOLTIME" : CANNOT_SKILL_WAIT_COOLTIME,
	"NOT_ENOUGH_HP" : CANNOT_SKILL_NOT_ENOUGH_HP,
	"NOT_ENOUGH_SP" : CANNOT_SKILL_NOT_ENOUGH_SP,
	"CANNOT_USE_SELF" : CANNOT_SKILL_USE_SELF,
	"ONLY_FOR_ALLIANCE" : CANNOT_SKILL_ONLY_FOR_ALLIANCE,
	"CANNOT_ATTACK_ENEMY_IN_SAFE_AREA" : CANNOT_SKILL_DEST_IN_SAFE,
	"CANNOT_APPROACH" : CANNOT_SKILL_APPROACH,
	"CANNOT_ATTACK" : CANNOT_SKILL_ATTACK,
	"ONLY_FOR_CORPSE" : CANNOT_SKILL_ONLY_FOR_CORPSE,
	"EQUIP_FISHING_ROD" : CANNOT_SKILL_EQUIP_FISHING_ROD, 
	"NOT_HORSE_SKILL" : CANNOT_SKILL_NOT_HORSE_SKILL,
	"HAVE_TO_RIDE" : CANNOT_SKILL_HAVE_TO_RIDE,
}

if app.ENABLE_RIDING_EXTENDED:
	LEVEL_LIST = ["", HORSE_LEVEL1, HORSE_LEVEL2, HORSE_LEVEL3, HORSE_LEVEL4]
else:
	LEVEL_LIST = ["", HORSE_LEVEL1, HORSE_LEVEL2, HORSE_LEVEL3]

HEALTH_LIST = [
	HORSE_HEALTH0,
	HORSE_HEALTH1,
	HORSE_HEALTH2,
	HORSE_HEALTH3,
]

USE_SKILL_ERROR_CHAT_DICT = {
	"NEED_EMPTY_BOTTLE" : SKILL_NEED_EMPTY_BOTTLE,
	"NEED_POISON_BOTTLE" : SKILL_NEED_POISON_BOTTLE,
	"ONLY_FOR_GUILD_WAR" : SKILL_ONLY_FOR_GUILD_WAR,
}

SHOP_ERROR_DICT = {
	"NOT_ENOUGH_MONEY" : SHOP_NOT_ENOUGH_MONEY,
	"SOLDOUT" : SHOP_SOLDOUT,
	"INVENTORY_FULL" : SHOP_INVENTORY_FULL,
	"INVALID_POS" : SHOP_INVALID_POS,
	"NOT_ENOUGH_MONEY_EX" : SHOP_NOT_ENOUGH_MONEY_EX,
}

if app.ENABLE_SHOPEX_RENEWAL:
	SHOP_ERROR_DICT["NOT_ENOUGH_ITEM"] = SHOP_NOT_ENOUGH_ITEM
	SHOP_ERROR_DICT["NOT_ENOUGH_EXP"] = SHOP_NOT_ENOUGH_EXP

STAT_MINUS_DESCRIPTION = {
	"HTH-" : STAT_MINUS_CON,
	"INT-" : STAT_MINUS_INT,
	"STR-" : STAT_MINUS_STR,
	"DEX-" : STAT_MINUS_DEX,
}

MODE_NAME_LIST = (PVP_OPTION_NORMAL, PVP_OPTION_REVENGE, PVP_OPTION_KILL, PVP_OPTION_PROTECT,)
if app.ENABLE_GENDER_ALIGNMENT:
	TITLE_NAME_DICT = {
		GENDER_FEMALE : (PVP_LEVEL0_F, PVP_LEVEL1_F, PVP_LEVEL2_F, PVP_LEVEL3_F, PVP_LEVEL4_F, PVP_LEVEL5_F, PVP_LEVEL6_F, PVP_LEVEL7_F, PVP_LEVEL8_F,),
		GENDER_MALE : (PVP_LEVEL0_M, PVP_LEVEL1_M, PVP_LEVEL2_M, PVP_LEVEL3_M, PVP_LEVEL4_M, PVP_LEVEL5_M, PVP_LEVEL6_M, PVP_LEVEL7_M, PVP_LEVEL8_M,),
	}
else:
	TITLE_NAME_LIST = (PVP_LEVEL0, PVP_LEVEL1, PVP_LEVEL2, PVP_LEVEL3, PVP_LEVEL4, PVP_LEVEL5, PVP_LEVEL6, PVP_LEVEL7, PVP_LEVEL8,)

if app.ENABLE_GUILD_LEADER_GRADE_NAME:
	GUILD_LEADER_GRADE_NAME_LIST = (GUILD_LEADER_GRADE0, GUILD_LEADER_GRADE1)

def GetLetterImageName():
	return "icon/item/scroll_close.tga"
def GetLetterOpenImageName():
	return "icon/item/scroll_open.tga"
def GetLetterCloseImageName():
	return "icon/item/scroll_close.tga"

if app.ENABLE_QUEST_RENEWAL:
	def GetBlueLetterImageName():
		return "icon/item/scroll_close_blue.tga"
	def GetBlueLetterOpenImageName():
		return "icon/item/scroll_open_blue.tga"
	def GetBlueLetterCloseImageName():
		return "icon/item/scroll_close_blue.tga"

def DO_YOU_SELL_ITEM(sellItemName, sellItemCount, sellItemPrice):
	if sellItemCount > 1:
		return DO_YOU_SELL_ITEM2 % (sellItemName, sellItemCount, NumberToMoneyString(sellItemPrice))
	else:
		return DO_YOU_SELL_ITEM1 % (sellItemName, NumberToMoneyString(sellItemPrice))

if app.ENABLE_CHEQUE_SYSTEM:
	def DO_YOU_BUY_ITEM(buyItemName, buyItemCount, buyItemPrice, sellItemCheque = 0):
		if sellItemCheque > 0:
			if buyItemCount > 1:
				return DO_YOU_BUY_ITEM4 % (buyItemName, buyItemCount, sellItemCheque, buyItemPrice)
			else:
				return DO_YOU_BUY_ITEM3 % (buyItemName, sellItemCheque, buyItemPrice)
		else:
			if buyItemCount > 1:
				return DO_YOU_BUY_ITEM2 % (buyItemName, buyItemCount, buyItemPrice)
			else:
				return DO_YOU_BUY_ITEM1 % (buyItemName, buyItemPrice)
else:
	def DO_YOU_BUY_ITEM(buyItemName, buyItemCount, buyItemPrice):
		if buyItemCount > 1:
			return DO_YOU_BUY_ITEM2 % (buyItemName, buyItemCount, buyItemPrice)
		else:
			return DO_YOU_BUY_ITEM1 % (buyItemName, buyItemPrice)

def REFINE_FAILURE_CAN_NOT_ATTACH(attachedItemName):
	return REFINE_FAILURE_CAN_NOT_ATTACH0 % (attachedItemName)

def REFINE_FAILURE_NO_SOCKET(attachedItemName):
	return REFINE_FAILURE_NO_SOCKET0 % (attachedItemName)

def REFINE_FAILURE_NO_GOLD_SOCKET(attachedItemName):
	return REFINE_FAILURE_NO_GOLD_SOCKET0 % (attachedItemName)

def HOW_MANY_ITEM_DO_YOU_DROP(dropItemName, dropItemCount):
	if dropItemCount > 1:
		return HOW_MANY_ITEM_DO_YOU_DROP2 % (dropItemName, dropItemCount)
	else:
		return HOW_MANY_ITEM_DO_YOU_DROP1 % (dropItemName)

def FISHING_NOTIFY(isFish, fishName):
	if isFish:
		return FISHING_NOTIFY1 % (fishName)
	else:
		return FISHING_NOTIFY2 % (fishName)

def FISHING_SUCCESS(isFish, fishName):
	if isFish:
		return FISHING_SUCCESS1 % (fishName)
	else:
		return FISHING_SUCCESS2 % (fishName)

if app.ENABLE_CHEQUE_SYSTEM:
	def NumberToMoneyString(n):
		if n <= 0:
			return "0"
		return "%s" % ('.'.join([ i-3<0 and str(n)[:i] or str(n)[i-3:i] for i in range(len(str(n))%3, len(str(n))+1, 3) if i ]))
else:
	def NumberToMoneyString(n):
		if n <= 0:
			return "0 %s" % (MONETARY_UNIT0)
		return "%s %s" % ('.'.join([ i-3<0 and str(n)[:i] or str(n)[i-3:i] for i in range(len(str(n))%3, len(str(n))+1, 3) if i ]), MONETARY_UNIT0)

if app.ENABLE_SHOPEX_RENEWAL:
	def NumberToSecondaryCoinString(n, coinType):
		if n <= 0:
			n = 0
		coinTypeString = ""
		if coinType == shop.SHOP_COIN_TYPE_SECONDARY_COIN:
			coinTypeString = MONETARY_UNIT_JUN
		elif coinType == shop.SHOP_COINT_TYPE_EXP:
			coinTypeString = MONETARY_UNIT_EXP
		else:
			return "Not Valied"
		return "%s %s" % ('.'.join([ i-3<0 and str(n)[:i] or str(n)[i-3:i] for i in range(len(str(n))%3, len(str(n))+1, 3) if i ]), coinTypeString)
else:
	def NumberToSecondaryCoinString(n):
		if n <= 0:
			return "0 %s" % (MONETARY_UNIT_JUN)
		return "%s %s" % ('.'.join([ i-3<0 and str(n)[:i] or str(n)[i-3:i] for i in range(len(str(n))%3, len(str(n))+1, 3) if i ]), MONETARY_UNIT_JUN)

def NumberToMoneyStringEx(n):
	if n <= 0 :
		return "0"
	return "%s" % ('.'.join([ i-3<0 and str(n)[:i] or str(n)[i-3:i] for i in range(len(str(n))%3, len(str(n))+1, 3) if i ]))

def NumberToDisplayedCount(n):
	if n <= 0 :
		return "0 %s" % (MONETARY_UNIT0)
	return "%s %s" % ('.'.join([ i-3<0 and str(n)[:i] or str(n)[i-3:i] for i in range(len(str(n))%3, len(str(n))+1, 3) if i ]), MONETARY_UNIT0)

def NumberToDecimal(n):
	return "%s" % ('.'.join([ i-3<0 and str(n)[:i] or str(n)[i-3:i] for i in range(len(str(n))%3, len(str(n))+1, 3) if i ]))

def FormatVersion(n):
	return "Ver. %s" % ('.'.join([ i-1<0 and str(n)[:i] or str(n)[i-1:i] for i in range(len(str(n))%1, len(str(n))+1, 1) if i ]))

def NumberToMoneyWA(n):
	if n <= 0 :
		return "0"
	return "%s" % ('.'.join([ i-3<0 and str(n)[:i] or str(n)[i-3:i] for i in range(len(str(n))%3, len(str(n))+1, 3) if i ]))

if app.ENABLE_PREMIUM_PRIVATE_SHOP:
	def NumberToMoneyStringNoUnit(n):
		if n <= 0 :
			return "0"
		return "%s" % ('.'.join([ i-3<0 and str(n)[:i] or str(n)[i-3:i] for i in range(len(str(n))%3, len(str(n))+1, 3) if i ])) 