import app
import dbg

OTHER_CHAR_ATTACKED = False

def IsOtherCharAttacked():
    global OTHER_CHAR_ATTACKED
    return OTHER_CHAR_ATTACKED

def SetOtherCharAttackedFlag(flag):
    global OTHER_CHAR_ATTACKED
    OTHER_CHAR_ATTACKED = flag