import uiScriptLocale
import app

if app.ENABLE_SORT_INVENTORY:
	SORT_X_ADJUST = 38
	SORT_TITLE_X_ADJUST = 20
else:
	SORT_X_ADJUST = 0
	SORT_TITLE_X_ADJUST = 0

window = {
	"name" : "SpecialInventoryWindow",

	# "x" : 100,
	# "y" : 20,

	"x" : SCREEN_WIDTH - 394,
	"y" : SCREEN_HEIGHT - 80 - 525,

	"style" : ("movable", "float",),

	"width" : 195,
	"height" : 399,

	"children" :
	(
		{
			"name" : "board",
			"type" : "board",

			"x" : 0,
			"y" : 0,

			"width" : 195,
			"height" : 399,

			"children" :
			(
				{
					"name" : "thinboard",
					"type" : "thinboard",

					"x" : 8,
					"y" : 52,

					"width" : 179,
					"height" : 338,
				},

				## Separate
				{
					"name" : "SeparateBaseImage",
					"type" : "image",
					"style" : ("attach",),
				
					"x" : 8,
					"y" : 7,
				
					"image" : "d:/ymir work/ui/pattern/titlebar_inv_refresh_baseframe.tga",
				
					"children" :
					(
						## Separate Button (38x24)
						{
							"name" : "SortInventoryButton",
							"type" : "button",
				
							"x" : 11,
							"y" : 3,

							"default_image" : "d:/ymir work/ui/game/inventory/refresh_small_button_01.sub",
							"over_image" : "d:/ymir work/ui/game/inventory/refresh_small_button_02.sub",
							"down_image" : "d:/ymir work/ui/game/inventory/refresh_small_button_03.sub",
							"disable_image" : "d:/ymir work/ui/game/inventory/refresh_small_button_04.sub",
						},
					),
				},

				## Title
				{
					"name" : "TitleBar",
					"type" : "titlebar",
					"style" : ("attach",),

					"x" : 8 + SORT_X_ADJUST,
					"y" : 7,

					"width" : 180 - SORT_X_ADJUST,
					"color" : "yellow",

					"children" :
					(
						{
							"name" : "TitleName",
							"type" : "text",

							"x" : 87 - SORT_TITLE_X_ADJUST,
							"y" : 3,

							"text" : uiScriptLocale.SPECIAL_INVENTORY_TITLE,
							"text_horizontal_align" : "center"
						},
					),
				},

				## Item Slot
				{
					"name" : "ItemSlot",
					"type" : "grid_table",

					"x" : 17,
					"y" : 56,

					"start_index" : 0,
					"x_count" : 5,
					"y_count" : 9,
					"x_step" : 32,
					"y_step" : 32,

					"image" : "d:/ymir work/ui/public/Slot_Base.sub"
				},

				{
					"name" : "Inventory_Tab_01",
					"type" : "radio_button",

					"x" : 20,
					"y" : 33,

					"default_image" : "d:/ymir work/ui/game/windows/tab_button_large_half_01.sub",
					"over_image" : "d:/ymir work/ui/game/windows/tab_button_large_half_02.sub",
					"down_image" : "d:/ymir work/ui/game/windows/tab_button_large_half_03.sub",
					"tooltip_text" : uiScriptLocale.INVENTORY_PAGE_BUTTON_TOOLTIP_1,

					"children" :
					(
						{
							"name" : "Inventory_Tab_01_Print",
							"type" : "text",

							"x" : 0,
							"y" : 0,

							"all_align" : "center",

							"text" : "I",
						},
					),
				},
				{
					"name" : "Inventory_Tab_02",
					"type" : "radio_button",

					"x" : 20 + 39,
					"y" : 33,

					"default_image" : "d:/ymir work/ui/game/windows/tab_button_large_half_01.sub",
					"over_image" : "d:/ymir work/ui/game/windows/tab_button_large_half_02.sub",
					"down_image" : "d:/ymir work/ui/game/windows/tab_button_large_half_03.sub",
					"tooltip_text" : uiScriptLocale.INVENTORY_PAGE_BUTTON_TOOLTIP_2,

					"children" :
					(
						{
							"name" : "Inventory_Tab_02_Print",
							"type" : "text",

							"x" : 0,
							"y" : 0,

							"all_align" : "center",

							"text" : "II",
						},
					),
				},
				{
					"name" : "Inventory_Tab_03",
					"type" : "radio_button",

					"x" : 20 + 39 + 39,
					"y" : 33,

					"default_image" : "d:/ymir work/ui/game/windows/tab_button_large_half_01.sub",
					"over_image" : "d:/ymir work/ui/game/windows/tab_button_large_half_02.sub",
					"down_image" : "d:/ymir work/ui/game/windows/tab_button_large_half_03.sub",
					"tooltip_text" : uiScriptLocale.INVENTORY_PAGE_BUTTON_TOOLTIP_3,

					"children" :
					(
						{
							"name" : "Inventory_Tab_03_Print",
							"type" : "text",

							"x" : 0,
							"y" : 0,

							"all_align" : "center",

							"text" : "III",
						},
					),
				},
				{
					"name" : "Inventory_Tab_04",
					"type" : "radio_button",

					"x" : 20 + 39 + 39 + 39,
					"y" : 33,

					"default_image" : "d:/ymir work/ui/game/windows/tab_button_large_half_01.sub",
					"over_image" : "d:/ymir work/ui/game/windows/tab_button_large_half_02.sub",
					"down_image" : "d:/ymir work/ui/game/windows/tab_button_large_half_03.sub",
					"tooltip_text" : uiScriptLocale.INVENTORY_PAGE_BUTTON_TOOLTIP_4,

					"children" :
					(
						{
							"name" : "Inventory_Tab_04_Print",
							"type" : "text",

							"x" : 0,
							"y" : 0,

							"all_align" : "center",

							"text" : "IV",
						},
					),
				},

				## Button
				{
					"name" : "SkillBookButton",
					"type" : "radio_button",

					"x" : 20,
					"y" : 50,

					"tooltip_text" : uiScriptLocale.SPECIAL_INVENTORY_SKILL_BOOK_TOOLTIP,
					"vertical_align" : "bottom",

					"default_image" : "d:/ymir work/ui/game/special_inventory/skill_book_1.tga",
					"over_image" : "d:/ymir work/ui/game/special_inventory/skill_book_2.tga",
					"down_image" : "d:/ymir work/ui/game/special_inventory/skill_book_3.tga",
				},

				{
					"name" : "UpgradeItemsButton",
					"type" : "radio_button",

					"x" : 60,
					"y" : 50,

					"tooltip_text" : uiScriptLocale.SPECIAL_INVENTORY_MATERIAL_TOOLTIP,
					"vertical_align" : "bottom",

					"default_image" : "d:/ymir work/ui/game/special_inventory/material_1.tga",
					"over_image" : "d:/ymir work/ui/game/special_inventory/material_2.tga",
					"down_image" : "d:/ymir work/ui/game/special_inventory/material_3.tga",
				},

				{
					"name" : "StoneButton",
					"type" : "radio_button",

					"x" : 100,
					"y" : 50,

					"tooltip_text" : uiScriptLocale.SPECIAL_INVENTORY_STONE_TOOLTIP,
					"vertical_align" : "bottom",

					"default_image" : "d:/ymir work/ui/game/special_inventory/stone_1.tga",
					"over_image" : "d:/ymir work/ui/game/special_inventory/stone_2.tga",
					"down_image" : "d:/ymir work/ui/game/special_inventory/stone_3.tga",
				},

				{
					"name" : "GiftBoxButton",
					"type" : "radio_button",

					"x" : 140,
					"y" : 50,

					"tooltip_text" : uiScriptLocale.SPECIAL_INVENTORY_CHEST_TOOLTIP,
					"vertical_align" : "bottom",

					"default_image" : "d:/ymir work/ui/game/special_inventory/chest_1.tga",
					"over_image" : "d:/ymir work/ui/game/special_inventory/chest_2.tga",
					"down_image" : "d:/ymir work/ui/game/special_inventory/chest_3.tga",
				},
			),
		},
	),
}