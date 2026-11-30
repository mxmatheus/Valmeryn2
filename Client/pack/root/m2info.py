import app
import item

DEBUG_MODE = False # Debug mode (debug info and console)

USE_NEW_WHISPER_LETTER_CATEGORY = True # Use the new letter category for normal and gm players
ENABLE_AUTOSAVE = True # Save account

WHISPER_ON_CHAT_LINE = True # Show whisper in chat line
PAST_HEALTH_ON_TARGET = True # Show past health on target (yellow gauge)
SHOW_LOADING_PROGRESS = True # Show loading progress
EXTENDED_LOADING_GUAGE = True # Loading guage extended with description
ALIGN_AFFECT_IMG_LIST = True # Align affect image list
FILTER_EMOJI_NOTICE = True # Filter emojis on tip notice or big notice to chat line

SHOW_EMOJI_IN_CHAT_LINE = True # Show emoji in chat line
SHOW_EMOJI_IN_WHISPER_LINE = True # Show emoji in whisper line
SHOW_USE_IMAGE_TEXT_LINE = True # Show use item image text line in tooltip
SHOW_SELL_IMAGE_TEXT_LINE = False # Show sell item image text line in tooltip

SHOW_REFINE_ITEM_DESC = True # Show refine item description
ENABLE_OLD_QUEST_LETTER_LIST = True # Enable the old quest letter list

EVENT_BANNER = True # Show event banner instead of mini-game rumi button
SHOW_REFINE_PERCENTAGE = True # Show refine success percentage

MOUNT_ITEM_ATTR_TOOLTIP = True # Show quest item attributes on tooltip
PET_ITEM_ATTR_TOOLTIP = True # Show quest item attributes on tooltip

LOGIN_UI_MODIFY = False # Login countdown
NEW_SELECT_UI = True # New select character interface
NEW_CREATE_UI = True # New create character interface
SELECT_CHARACTER_ROTATION = False # Enables character rotation in select phase
ENABLE_SORT_AFFECTS = True # Max affects per line = 30
##################################################################################

if app.ENABLE_EXPRESSING_EMOTION:
	import emotion
	EXPRESSING_EMOTIONS = {}

if app.ENABLE_HIDE_COSTUME_SYSTEM:
	HIDDEN_BODY_COSTUME = 0
	HIDDEN_HAIR_COSTUME = 0
	if app.ENABLE_ACCE_COSTUME_SYSTEM:
		HIDDEN_ACCE_COSTUME = 0
	if app.ENABLE_WEAPON_COSTUME_SYSTEM:
		HIDDEN_WEAPON_COSTUME = 0
	if app.ENABLE_AURA_COSTUME_SYSTEM:
		HIDDEN_AURA_COSTUME = 0

if app.ENABLE_MESSENGER_BLOCK:
	MESSENGER_KEY = 0

GOLD_MAX = 200000000000
CHEQUE_MAX = 3000

INPUT_IGNORE = 0

if app.ENABLE_AUTO_REFINE:
	AUTO_REFINE = False
	IS_AUTO_REFINE = False
	AUTO_REFINE_TYPE = 0
	AUTO_REFINE_DATA = {
		"ITEM" : [-1, -1],
		"NPC" : [0, -1, -1, 0]
	}

def IsDebugMode():
	return DEBUG_MODE

def IS_ANTI_EXP_RING(itemVnum):
	return itemVnum == 72321

if app.ENABLE_GROWTH_PET_SYSTEM:
	## Growth Pet
	def IS_PET_ITEM(itemVnum):
		if itemVnum == 0:
			return 0

		item.SelectItem(itemVnum)
		itemType = item.GetItemType()

		if itemType == item.ITEM_TYPE_PET:
			return 1

		return 0

if app.ENABLE_EXPRESSING_EMOTION:
	def GET_SPECIAL_EMOTION_NAME(idx):
		if idx >= app.SPECIAL_ACTION_START_INDEX and idx <= emotion.EMOTION_WHIRL:
			return emotion.SPECIAL_EMOTION_DICT[idx]["name"]

def StripColor(text):
	import re

	regex = '\|c([a-zA-Z0-9]){0,8}|'
	search = re.search(regex, text)
	if search:
		text = re.sub(regex, '', text)

	return text

def IsEmojiFilter(text):
	import re

	regex = '\|I.*\|i'
	search = re.search(regex, text)
	if search:
		return True

	return False

def IsHyperLinkFilter(text):
	import re

	regex = '\|H.*\|h'
	search = re.search(regex, text)
	if search:
		return True

	return False

def EmojiFilter(text):
	import re

	EMOJI_DIC = {
		':o' : 'emoji/amazed',
		':)' : 'emoji/happiness',
		':D' : 'emoji/happy',
		':\\' : 'emoji/indifferent',
		':p' : 'emoji/tongue',
		':P' : 'emoji/tongue',
		'xP' : 'emoji/dead',
		':X' : 'emoji/muted',
		':x' : 'emoji/muted',
		'>:D' : 'emoji/evil',
		':3' : 'emoji/in-love',
		'<3' : 'emoji/heart',
		':*' : 'emoji/kiss',
		':O' : 'emoji/surprised',
		'>:(' : 'emoji/angry',
		':||' : 'emoji/quiet',
	}

	for emoji_str, emoji_img in EMOJI_DIC.iteritems():
		text = text.replace(emoji_str, "|I" + emoji_img + "|i")

	return text
