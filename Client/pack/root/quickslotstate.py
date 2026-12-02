import os
import sys
import app
import player


FILE_NAME = 'quickslot_%d.cfg'
_characterID = 0
_page = 0


def Activate(characterID):
	global _characterID, _page
	_characterID = max(0, int(characterID))
	player.SetQuickSlotExpanded(0)
	_page = 0
	if not _characterID:
		return
	try:
		file = open(FILE_NAME % _characterID, 'rb')
		try:
			parts = file.read(32).split()
		finally:
			file.close()
		if len(parts) in (1, 2):
			page = int(parts[-1])
			if 0 <= page < 4:
				_page = page
	except (IOError, OSError, ValueError):
		pass


def IsExpanded():
	return player.IsQuickSlotExpanded()


def GetPage():
	return _page


def _Save():
	if not _characterID:
		return False
	try:
		path = os.path.abspath(FILE_NAME % _characterID)
		encoding = sys.getfilesystemencoding() or 'mbcs'
		return bool(app.AtomicWriteFile(unicode(path, encoding), '%d\n' % _page))
	except (IOError, OSError, UnicodeError):
		return False


def SetExpanded(expanded):
	expanded = bool(expanded)
	if IsExpanded() != expanded:
		player.SetQuickSlotExpanded(expanded)


def SetPage(page):
	global _page
	if 0 <= page < 4 and _page != page:
		_page = page
		_Save()
