#!/bin/sh

echo -e "Restarting Server"

sh stop.sh

if [ "$1" = "clear" ]
then
	sh start.sh clear
else
	sh start.sh
fi
