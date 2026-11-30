import app
import dbg

OTHER_CHAR_ATTACKED = False
VIEW_CHAT = True
ALWAYS_SHOW_NAME = True
SHOW_DAMAGE = True
SHOW_SALES_TEXT = True

if app.WJ_SHOW_MOB_INFO:
    SHOW_MOB_LEVEL = True
    SHOW_MOB_AI_FLAG = True

def IsOtherCharAttacked():
    global OTHER_CHAR_ATTACKED
    return OTHER_CHAR_ATTACKED

def SetOtherCharAttackedFlag(flag):
    global OTHER_CHAR_ATTACKED
    OTHER_CHAR_ATTACKED = flag

def IsViewChat():
    global VIEW_CHAT
    return VIEW_CHAT

def SetViewChatFlag(flag):
    global VIEW_CHAT
    VIEW_CHAT = flag

def IsAlwaysShowName():
    global ALWAYS_SHOW_NAME
    return ALWAYS_SHOW_NAME

def SetAlwaysShowNameFlag(flag):
    global ALWAYS_SHOW_NAME
    ALWAYS_SHOW_NAME = flag

def IsShowDamage():
    global SHOW_DAMAGE
    return SHOW_DAMAGE

def SetShowDamageFlag(flag):
    global SHOW_DAMAGE
    SHOW_DAMAGE = flag

def IsShowSalesText():
    global SHOW_SALES_TEXT
    return SHOW_SALES_TEXT

def SetShowSalesTextFlag(flag):
    global SHOW_SALES_TEXT
    SHOW_SALES_TEXT = flag

if app.WJ_SHOW_MOB_INFO:
    def IsShowMobLevel():
        global SHOW_MOB_LEVEL
        return SHOW_MOB_LEVEL

    def SetShowMobLevel(flag):
        global SHOW_MOB_LEVEL
        SHOW_MOB_LEVEL = flag

    def IsShowMobAIFlag():
        global SHOW_MOB_AI_FLAG
        return SHOW_MOB_AI_FLAG

    def SetShowMobAIFlag(flag):
        global SHOW_MOB_AI_FLAG
        SHOW_MOB_AI_FLAG = flag

def SaveCharConfig():
    try:
        with open("system.cfg", "w") as config:
            config.write("%d\t%d\t%d\t%d\t%d\n" % (int(VIEW_CHAT), int(ALWAYS_SHOW_NAME), int(SHOW_DAMAGE), int(SHOW_SALES_TEXT), int(OTHER_CHAR_ATTACKED)))
            if app.WJ_SHOW_MOB_INFO:
                config.write("%d\t%d\n" % (int(SHOW_MOB_LEVEL), int(SHOW_MOB_AI_FLAG)))
    except IOError:
        dbg.LogBox("SaveCharConfig - Error!")
        return 0

def LoadCharConfig():
    try:
        with open("system.cfg") as config:
            lines = config.readlines()
            if lines:
                tokens = lines[0].split()
                global VIEW_CHAT, ALWAYS_SHOW_NAME, SHOW_DAMAGE, SHOW_SALES_TEXT, OTHER_CHAR_ATTACKED
                VIEW_CHAT = bool(int(tokens[0]))
                ALWAYS_SHOW_NAME = bool(int(tokens[1]))
                SHOW_DAMAGE = bool(int(tokens[2]))
                SHOW_SALES_TEXT = bool(int(tokens[3]))
                OTHER_CHAR_ATTACKED = bool(int(tokens[4]))

                if app.WJ_SHOW_MOB_INFO and len(lines) > 1:
                    mob_tokens = lines[1].split()
                    global SHOW_MOB_LEVEL, SHOW_MOB_AI_FLAG
                    SHOW_MOB_LEVEL = bool(int(mob_tokens[0]))
                    SHOW_MOB_AI_FLAG = bool(int(mob_tokens[1]))
    except IOError:
        dbg.LogBox("LoadCharConfig - Error!")
        return 0