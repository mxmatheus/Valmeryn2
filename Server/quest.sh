#!/bin/sh

echo -e "Making quests"

# Quest
if [ $# -eq 0 ]
then
	cd share/locale/europe/quest/ && python2 make_quest.py
else
	cd share/locale/europe/quest/ && ./pre_qc "$1"
fi
