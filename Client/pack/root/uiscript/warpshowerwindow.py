import uiScriptLocale

window = {
	"name" : "WarpShowerWindow",
	"sytle" : ("float", "ltr",),

	"x" : 0,
	"y" : 0,

	"width" : SCREEN_WIDTH,
	"height" : SCREEN_HEIGHT,

	"children" :
	[
		{
			"name" : "BackgroundBar",
			"type" : "bar",

			"x" : 0,
			"y" : 0,

			"width" : SCREEN_WIDTH,
			"height" : SCREEN_HEIGHT,

			"color" : 0x66000000,

			"children" :
			[
				{
					"name" : "LoadingWindow",
					"type" : "window",

					"x" : 0,
					"y" : 0,

					"width" : 380,
					"height": 380,

					"horizontal_align" : "center",
					"vertical_align" : "center",

					"children" :
					[
						{
							"name" : "LoadingAniImage",
							"type" : "ani_image",

							"x" : 0,
							"y" : 0,

							"delay" : 1,

							"images" :
							(
								uiScriptLocale.LOCALE_UISCRIPT_PATH + "loading/load/10.png",
								uiScriptLocale.LOCALE_UISCRIPT_PATH + "loading/load/11.png",
								uiScriptLocale.LOCALE_UISCRIPT_PATH + "loading/load/12.png",
								uiScriptLocale.LOCALE_UISCRIPT_PATH + "loading/load/13.png",
								uiScriptLocale.LOCALE_UISCRIPT_PATH + "loading/load/14.png",
								uiScriptLocale.LOCALE_UISCRIPT_PATH + "loading/load/15.png",
								uiScriptLocale.LOCALE_UISCRIPT_PATH + "loading/load/16.png",
								uiScriptLocale.LOCALE_UISCRIPT_PATH + "loading/load/17.png",
								uiScriptLocale.LOCALE_UISCRIPT_PATH + "loading/load/18.png",
								uiScriptLocale.LOCALE_UISCRIPT_PATH + "loading/load/19.png",
								uiScriptLocale.LOCALE_UISCRIPT_PATH + "loading/load/10.png",
								uiScriptLocale.LOCALE_UISCRIPT_PATH + "loading/load/11.png",
								uiScriptLocale.LOCALE_UISCRIPT_PATH + "loading/load/12.png",
								uiScriptLocale.LOCALE_UISCRIPT_PATH + "loading/load/13.png",
								uiScriptLocale.LOCALE_UISCRIPT_PATH + "loading/load/14.png",
								uiScriptLocale.LOCALE_UISCRIPT_PATH + "loading/load/15.png",
								uiScriptLocale.LOCALE_UISCRIPT_PATH + "loading/load/16.png",
								uiScriptLocale.LOCALE_UISCRIPT_PATH + "loading/load/17.png",
								uiScriptLocale.LOCALE_UISCRIPT_PATH + "loading/load/18.png",
								uiScriptLocale.LOCALE_UISCRIPT_PATH + "loading/load/19.png",
								uiScriptLocale.LOCALE_UISCRIPT_PATH + "loading/load/20.png",
								uiScriptLocale.LOCALE_UISCRIPT_PATH + "loading/load/21.png",
								uiScriptLocale.LOCALE_UISCRIPT_PATH + "loading/load/22.png",
							)
						},
					],
				},
			],
		}
	],
}
