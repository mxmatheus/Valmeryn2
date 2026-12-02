ROOT_PATH = "d:/ymir work/ui/skillselect/"

window = {
	"name" : "SkillSelect",
	"style" : ("movable", "float",),

	"x" : SCREEN_WIDTH / 2 - 95,
	"y" : SCREEN_HEIGHT / 2 - 88,

	"width" : 190,
	"height" : 175,

	"children" :
	(
		{
			"name" : "board",
			"type" : "board",

			"x" : 0,
			"y" : 0,

			"width" : 190,
			"height" : 175,

			"children" :
			(
				## Title
				{
					"name" : "titlebar",
					"type" : "titlebar",
					"style" : ("attach",),

					"x" : 5,
					"y" : 6,

					"width" : 190-12,
					"color" : "gray",

					"children" :
					(
						{ "name":"titlename", "type":"text", "x":0, "y":3, 
						"text" : "Skill Penceresi", 
						"horizontal_align":"center", "text_horizontal_align":"center" },
					),
				},
				{
					"name" : "SkillGroup_1",
					"type" : "button",

					"x" : 20,
					"y" : 40,

					"default_image" : ROOT_PATH + "assassin_group_1_default.png",
					"over_image" : ROOT_PATH + "assassin_group_1_over.png",
					"down_image" : ROOT_PATH + "assassin_group_1_default.png",
				},

				{
					"name" : "SkillGroup_2",
					"type" : "button",

					"x" : 20,
					"y" : 80,

					"default_image" : ROOT_PATH + "assassin_group_2_default.png",
					"over_image" : ROOT_PATH + "assassin_group_2_over.png",
					"down_image" : ROOT_PATH + "assassin_group_2_default.png",
				},

				{
					"name" : "LaterButton",
					"type" : "button",

					"x" : 20,
					"y" : 120,

					"default_image" : ROOT_PATH + "later_default.png",
					"over_image" : ROOT_PATH + "later_over.png",
					"down_image" : ROOT_PATH + "later_default.png",
				},
			),
		},
	),
}
