import app
import localeInfo
from ip import IP


CHINA_PORT = 50000

def BuildServerList(orderList):
	retMarkAddrDict = {}
	retAuthAddrDict = {}
	retRegion0 = {}

	ridx = 1
	for region, auth, mark, channels in orderList:
		cidx = 1
		channelDict = {}
		for channel in channels:
			key = ridx * 10 + cidx
			channel["key"] = key
			channelDict[cidx] = channel
			cidx += 1

		region["channel"] = channelDict

		retRegion0[ridx] = region
		retAuthAddrDict[ridx] = auth
		retMarkAddrDict[ridx*10] = mark
		ridx += 1

	return retRegion0, retAuthAddrDict, retMarkAddrDict

app.ServerName = None

if app.ENABLE_SERVER_SELECT_RENEWAL:
	STATE_NONE = localeInfo.CHANNEL_STATUS_OFFLINE
	STATE_DICT = {
		0 : localeInfo.CHANNEL_STATUS_OFFLINE,
		1 : localeInfo.CHANNEL_STATUS_VACANT,
		2 : localeInfo.CHANNEL_STATUS_RECOMMENDED,
		3 : localeInfo.CHANNEL_STATUS_BUSY,
		4 : localeInfo.CHANNEL_STATUS_FULL,
	}

	STATE_REVERSE_DICT = {}
	STATE_COLOR_DICT = { "..." : 0xffdadada}
	STATE_COLOR_LIST = [ 0xffffffff, 0xffdadada, 0xff00ff00, 0xffffc000, 0xffff0000 ]

	idx = 0
	for key, value in STATE_DICT.items():
		STATE_REVERSE_DICT[value] = key
		STATE_COLOR_DICT[value] = STATE_COLOR_LIST[idx%len(STATE_COLOR_LIST)]
		idx += 1

	SERVER_STATE_DICT = {
		"NONE" : 0,
		"NEW" : 1,
		"SPECIAL" : 2,
		"CLOSE" : 3
	}

if not app.ENABLE_SERVER_SELECT_RENEWAL:
	STATE_NONE = "..."

	STATE_DICT = {
		0 : "....",
		1 : "NORM",
		2 : "BUSY",
		3 : "FULL"
	}

SERVER01_CHANNEL_DICT = {
	1 : {
		"key" : 11,
		"name" : "CH-1   ",
		"ip" : "84.46.254.107",
		"tcp_port" : 12101,
		"udp_port" : 12101,
		"state" : STATE_NONE,
		'count' : 0,
	},
	2 : {
		"key" : 12,
		"name" : "CH-2   ",
		"ip" : "84.46.254.107",
		"tcp_port" : 12201,
		"udp_port" : 12201,
		"state" : STATE_NONE,
		'count' : 0,
	},
	3 : {
		"key" : 13,
		"name" : "CH-3   ",
		"ip" : "84.46.254.107",
		"tcp_port" : 12301,
		"udp_port" : 12301,
		"state" : STATE_NONE,
		'count' : 0,
	},
	4 : {
		"key" : 14,
		"name" : "CH-4   ",
		"ip" : "84.46.254.107",
		"tcp_port" : 12401,
		"udp_port" : 12401,
		"state" : STATE_NONE,
		'count' : 0,
	},
}

SERVER02_CHANNEL_DICT = {
	1 : {
		"key" : 11,
		"name" : "CH-1   ",
		"ip" : IP,
		"tcp_port" : 12101,
		"udp_port" : 12101,
		"state" : STATE_NONE,
		'count' : 0,
	},
	2 : {
		"key" : 12,
		"name" : "CH-2   ",
		"ip" : IP,
		"tcp_port" : 12201,
		"udp_port" : 12201,
		"state" : STATE_NONE,
		'count' : 0,
	},
	3 : {
		"key" : 13,
		"name" : "CH-3   ",
		"ip" : IP,
		"tcp_port" : 12301,
		"udp_port" : 12301,
		"state" : STATE_NONE,
		'count' : 0,
	},
	4 : {
		"key" : 14,
		"name" : "CH-4   ",
		"ip" : IP,
		"tcp_port" : 12401,
		"udp_port" : 12401,
		"state" : STATE_NONE,
		'count' : 0,
	},
}

SERVER03_CHANNEL_DICT = {
	1 : {
		"key" : 11,
		"name" : "CH-1   ",
		"ip" : "localhost",
		"tcp_port" : 12101,
		"udp_port" : 12101,
		"state" : STATE_NONE,
		'count' : 0,
	},
	2 : {
		"key" : 12,
		"name" : "CH-2   ",
		"ip" : "localhost",
		"tcp_port" : 12201,
		"udp_port" : 12201,
		"state" : STATE_NONE,
		'count' : 0,
	},
	3 : {
		"key" : 13,
		"name" : "CH-3   ",
		"ip" : "localhost",
		"tcp_port" : 12301,
		"udp_port" : 12301,
		"state" : STATE_NONE,
		'count' : 0,
	},
	4 : {
		"key" : 14,
		"name" : "CH-4   ",
		"ip" : "localhost",
		"tcp_port" : 12401,
		"udp_port" : 12401,
		"state" : STATE_NONE,
		'count' : 0,
	},
}

REGION_NAME_DICT = {
	0 : "Europe",
}

REGION_AUTH_SERVER_DICT = {
	0 : {
		1 : {
			"ip" : "84.46.254.107",
			"port" : 11150,
		},
		2 : {
			"ip" : IP,
			"port" : 11150,
		},
		3 : {
			"ip" : "localhost",
			"port" : 11150,
		},
	}
}

REGION_DICT = {
	0 : {
		1 : {
			"name" : "Test Server",
			"channel" : SERVER01_CHANNEL_DICT,
			"state" : "NEW",
		},
		2 : {
			"name" : "Dev. FreeBSD",
			"channel" : SERVER02_CHANNEL_DICT,
			"state" : "SPECIAL",
		},
		3 : {
			"name" : "Valmeryn2",
			"channel" : SERVER03_CHANNEL_DICT,
			"state" : "SPECIAL",
		},
	},
}

MARKADDR_DICT = {
	10 : {
		"ip" : "84.46.254.107",
		"tcp_port" : 12101,
		"mark" : "10.tga",
		"symbol_path" : "10",
	},
	20 : {
		"ip" : IP,
		"tcp_port" : 12101,
		"mark" : "20.tga",
		"symbol_path" : "20",
	},
	30 : {
		"ip" : "localhost",
		"tcp_port" : 12101,
		"mark" : "30.tga",
		"symbol_path" : "30",
	},
}

TESTADDR = {
	"ip" : "localhost",
	"tcp_port" : 50000,
	"udp_port" : 50000,
}
