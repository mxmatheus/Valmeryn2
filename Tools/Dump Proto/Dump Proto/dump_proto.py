import os, shutil, subprocess

DUMP_PROTO = "dump_proto.exe"
ITEM_PROTO = "item_proto.txt"
MOB_PROTO = "mob_proto.txt"

LOCALE_PATH = "locale"
ITEM_PROTO_PATH = "{}/{}".format(LOCALE_PATH, ITEM_PROTO)
MOB_PROTO_PATH = "{}/{}".format(LOCALE_PATH, MOB_PROTO)

LOCALE_LIST = ["cz", "de", "en", "es", "fr", "hu", "it", "pl", "pt", "ro", "tr"]

class DumpProto():
	def __init__(self):
		self.UpdateProtos()
		self.RunDumpProto()

	""" Step 1 """
	# Copy "item_proto.txt", "mob_proto.txt" to all locale folders.
	def UpdateProtos(self):
		for locale in LOCALE_LIST:
			localePath = "{}/{}".format(LOCALE_PATH, locale)
			shutil.copy(ITEM_PROTO_PATH, localePath)
			shutil.copy(MOB_PROTO_PATH, localePath)

	""" Step 2 """
	# Run "dump_proto.exe" for all locale folders.
	def RunDumpProto(self):
		for locale in LOCALE_LIST:
			localePath = "{}/{}".format(LOCALE_PATH, locale)
			subprocess.Popen(DUMP_PROTO, cwd = r"{}".format(localePath))

if __name__ == "__main__":
	DumpProto()
