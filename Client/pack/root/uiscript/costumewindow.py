import uiScriptLocale
import item
import app

COSTUME_START_INDEX = item.COSTUME_SLOT_START

window = {
	"name" : "CostumeWindow",

	"x" : SCREEN_WIDTH - 175 - 147,
	"y" : SCREEN_HEIGHT - 37 - 662,

	"style" : ("movable", "float",),

	"width" : 137,
	"height" : (180 + 41),

	"children" :
	(
		{
			"name" : "board",
			"type" : "board",
			"style" : ("attach",),

			"x" : 0,
			"y" : 0,

			"width" : 137,
			"height" : (180 + 41),

			"children" :
			(
				## Title
				{
					"name" : "TitleBar",
					"type" : "titlebar",
					"style" : ("attach",),

					"x" : 6,
					"y" : 6,

					"width" : 124,
					"color" : "yellow",

					"children" :
					(
						{
							"name":"TitleName", 
							"type":"text", 
							
							"x":61, 
							"y":3, 
							
							"text":uiScriptLocale.COSTUME_WINDOW_TITLE, 

							"text_horizontal_align":"center"
						},
					),
				},

				## Equipment Slot
				{
					"name" : "Costume_Base",
					"type" : "image",

					"x" : 11,
					"y" : 32,

					"image" : uiScriptLocale.LOCALE_UISCRIPT_PATH + "costume/new_costume_bg.jpg",

					"children" :
					(
						{
							"name" : "CostumeSlot",
							"type" : "slot",

							"x" : 3,
							"y" : 3,

							"width" : 127,
							"height" : 155,

							"slot" : (
								{ "index":COSTUME_START_INDEX+0, "x":62, "y":45, "width":32, "height":64 }, # Costume
								{ "index":COSTUME_START_INDEX+1, "x":62, "y": 9, "width":32, "height":32 }, # Hair
								{ "index":COSTUME_START_INDEX+2, "x":5, "y":127, "width":32, "height":32 }, # Mount
								{ "index":COSTUME_START_INDEX+3, "x":70, "y":127, "width":32, "height":32 }, # Acce
								{ "index":COSTUME_START_INDEX+4, "x":13, "y":14, "width":32, "height":94 }, # Weapon
								{ "index":COSTUME_START_INDEX+5, "x":38, "y":127, "width":32, "height":32 }, # Aura
							),
						},

						## ENABLE_HIDE_COSTUME_SYSTEM
						{ "name" : "VisibleBodySlotImg", "type" : "expanded_image", "x" : 62+3, "y" : 45+3, "image" : "d:/ymir work/ui/game/costume/hideslot_02.tga" },
						{ "name" : "VisibleHairSlotImg", "type" : "expanded_image", "x" : 62+3, "y" : 9+3, "image" : "d:/ymir work/ui/game/costume/hideslot_01.tga" },
						{ "name" : "VisibleAcceSlotImg", "type" : "expanded_image", "x" : 62+11, "y" : 126+4, "image" : "d:/ymir work/ui/game/costume/hideslot_01.tga" },
						{ "name" : "VisibleWeaponSlotImg", "type" : "expanded_image", "x" : 13+3, "y" : 13+4, "image" : "d:/ymir work/ui/game/costume/hideslot_03.tga" },
						{ "name" : "VisibleAuraSlotImg", "type" : "expanded_image", "x" : 30+11, "y" : 126+4, "image" : "d:/ymir work/ui/game/costume/hideslot_01.tga" },

						## ENABLE_HIDE_COSTUME_SYSTEM
						{
							"name" : "BodyToolTipButton",
							"type" : "toggle_button",

							"x" : 32 + 32,
							"y" : 45,
							"tooltip_text" : uiScriptLocale.HIDE_COSTUME,

							"default_image" : "d:/ymir work/ui/game/costume/eye_normal_01.tga",
							"over_image" : "d:/ymir work/ui/game/costume/eye_normal_02.tga",
							"down_image" : "d:/ymir work/ui/game/costume/eye_normal_02.tga",
						},
						{
							"name" : "HairToolTipButton",
							"type" : "toggle_button",

							"x" : 32 + 30,
							"y" : 9,
							"tooltip_text" : uiScriptLocale.HIDE_COSTUME,

							"default_image" : "d:/ymir work/ui/game/costume/eye_normal_01.tga",
							"over_image" : "d:/ymir work/ui/game/costume/eye_normal_02.tga",
							"down_image" : "d:/ymir work/ui/game/costume/eye_normal_02.tga",
						},
						{
							"name" : "AcceToolTipButton",
							"type" : "toggle_button",

							"x" : 32 + 36,
							"y" : 126,
							"tooltip_text" : uiScriptLocale.HIDE_COSTUME,

							"default_image" : "d:/ymir work/ui/game/costume/eye_normal_01.tga",
							"over_image" : "d:/ymir work/ui/game/costume/eye_normal_02.tga",
							"down_image" : "d:/ymir work/ui/game/costume/eye_normal_02.tga",
						},
						{
							"name" : "WeaponToolTipButton",
							"type" : "toggle_button",

							"x" : 12,
							"y" : 13,
							"tooltip_text" : uiScriptLocale.HIDE_COSTUME,

							"default_image" : "d:/ymir work/ui/game/costume/eye_normal_01.tga",
							"over_image" : "d:/ymir work/ui/game/costume/eye_normal_02.tga",
							"down_image" : "d:/ymir work/ui/game/costume/eye_normal_02.tga",
						},
						{
							"name" : "AuraToolTipButton",
							"type" : "toggle_button",

							"x" : 36,
							"y" : 126,
							"tooltip_text" : uiScriptLocale.HIDE_COSTUME,

							"default_image" : "d:/ymir work/ui/game/costume/eye_normal_01.tga",
							"over_image" : "d:/ymir work/ui/game/costume/eye_normal_02.tga",
							"down_image" : "d:/ymir work/ui/game/costume/eye_normal_02.tga",
						},
						## END_ENABLE_HIDE_COSTUME_SYSTEM
					),
				},
			),
		},
	),
}