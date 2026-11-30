import uiScriptLocale


window = {
	"name" : "ChestDropWindow",

	"x" : 0,
	"y" : 0,

	"style" : ("movable", "float",),

	"width" : 345,
	"height" : 300,

	"children" :
	(
		{
			"name" : "board",
			"type" : "board",
			"style" : ("attach",),

			"x" : 0,
			"y" : 0,

			"width" : 345,
			"height" : 300,

			"children" :
			(
				{
					"name" : "TitleBar",
					"type" : "titlebar",
					"style" : ("attach",),

					"x" : 6,
					"y" : 6,

					"width" : 332,
					"color" : "yellow",

					"children" :
					(
						{ "name":"TitleName", "type":"text", "x": 165, "y":3, "text": uiScriptLocale.CHEST_SEARCH_TITLE, "text_horizontal_align":"center" },
					),
				},
				{ 
					"name" : "SlotBG", 
					"type" : "expanded_image", 
					"style" : ("attach",), 
					
					"x" : 10, 
					"y" : 30, 
					
					"image" : "d:/ymir work/ui/chestinfo/biletframeback.png",
					
					"children" :
					(
						{
							"name" : "OpenItemSlot",
							"type" : "slot",
								
							"x" : 14,
							"y" : 14,
							"width" : 32,
							"height" : 32,
		
							"slot" : (
								{"index":0, "x":0, "y":0, "width":32, "height":32,},
							),
						},
					),
				},
				{
					"name" : "openButton1",
					"type" : "button",

					"x" : 75,
					"y" : 30,

					"text" : uiScriptLocale.CHEST_WINDOW_OPEN_BAR_1,

					"default_image" : "d:/ymir work/ui/chestinfo/buton1.png",
					"over_image" : "d:/ymir work/ui/chestinfo/buton2.png",
					"down_image" : "d:/ymir work/ui/chestinfo/buton3.png",
				},
				{
					"name" : "openButton2",
					"type" : "button",

					"x" : 210,
					"y" : 30,

					"text" : uiScriptLocale.CHEST_WINDOW_OPEN_BAR_2,

					"default_image" : "d:/ymir work/ui/chestinfo/buton1.png",
					"over_image" : "d:/ymir work/ui/chestinfo/buton2.png",
					"down_image" : "d:/ymir work/ui/chestinfo/buton3.png",
				},
				{
					"name" : "openButton3",
					"type" : "button",

					"x" : 75,
					"y" : 65,

					"text" : uiScriptLocale.CHEST_WINDOW_OPEN_BAR_3,

					"default_image" : "d:/ymir work/ui/chestinfo/buton1.png",
					"over_image" : "d:/ymir work/ui/chestinfo/buton2.png",
					"down_image" : "d:/ymir work/ui/chestinfo/buton3.png",
				},
				{
					"name" : "openButton4",
					"type" : "button",

					"x" : 210,
					"y" : 65,

					"text" : uiScriptLocale.CHEST_WINDOW_OPEN_BAR_4,

					"default_image" : "d:/ymir work/ui/chestinfo/buton1.png",
					"over_image" : "d:/ymir work/ui/chestinfo/buton2.png",
					"down_image" : "d:/ymir work/ui/chestinfo/buton3.png",
				},
				{
					"name" : "prev_button",
					"type" : "button",

					"x" : 140,
					"y" : 270,

					"default_image" : "d:/ymir work/ui/chestinfo/previous1.png",
					"over_image" 	: "d:/ymir work/ui/chestinfo/previous1.png",
					"down_image" 	: "d:/ymir work/ui/chestinfo/previous2.png",
				},

				{
					"name" : "next_button",
					"type" : "button",

					"x" : 210,
					"y" : 270,

					"default_image" : "d:/ymir work/ui/chestinfo/next1.png",
					"over_image" 	: "d:/ymir work/ui/chestinfo/next1.png",
					"down_image" 	: "d:/ymir work/ui/chestinfo/next2.png",
				},
			),
		},
	),
}

