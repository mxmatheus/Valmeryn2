#if app.ENABLE_MESSENGER_RENEWAL:

import uiScriptLocale

ROOT_PATH						= "d:/ymir work/ui/game/windows/"
PATTERN_PATH					= "d:/ymir work/ui/pattern/"

WINDOW_WIDTH					= 302
WINDOW_HEIGHT					= 424

UPPER_OUTLINE_WIDTH				= 280
UPPER_OUTLINE_HEIGHT			= 76

MEMBER_INFO_WINDOW_WIDTH		= 266
MEMBER_INFO_WINDOW_HEIGHT		= 255

MAIN_WINDOW_POS_X				= 0
MAIN_WINDOW_POS_Y				= 30

LOWER_MAIN_TAB_IMAGE_HEIGHT		= 68

window = {
	"name"		: "community_window",
	"style"		: ("movable", "float",),

	"x"			: SCREEN_WIDTH / 2 - WINDOW_WIDTH / 2,
	"y"			: SCREEN_HEIGHT / 2 - WINDOW_HEIGHT / 2,

	"width"		: WINDOW_WIDTH,
	"height"	: WINDOW_HEIGHT,

	"children" :
	(
		## ë©”ì¸ bg 1
		{
			"name"		: "main_bg",
			"type"		: "board_with_titlebar",

			"x"			: 0,
			"y"			: 0,

			"width"		: WINDOW_WIDTH,
			"height"	: WINDOW_HEIGHT,

			"title"		: uiScriptLocale.COMMUNITY_MAIN_TITLE,				# ì»¤ë®¤ë‹ˆí‹°

			"children"	:
			(
				## my info bg
				{
					"name"				: "my_info_bg",
					"type"				: "image",

					"x"					: 11,
					"y"					: UPPER_OUTLINE_HEIGHT / 2 - 3,

					"image"				: ROOT_PATH + "community_info_bar_player.sub",
					"arabic_reverse"	: True, 

					"children"	:
					(
						## my info ë“œë¡­ ë²„íŠ¼
						{
							"name"					: "my_info_state_drop_list_button",
							"type"					: "button",

							"x"						: 26,
							"y"						: 9,

							"default_image"			: ROOT_PATH + "community_drop_button_default.sub",
							"over_image"			: ROOT_PATH + "community_drop_button_mouse_over.sub",
							"down_image"			: ROOT_PATH + "community_drop_button_click.sub",
						},

						## my info ë‚´ ê¸¸ë“œ text
						{
							"name"					: "my_info_main_player_guild_name",
							"type"					: "text",

							"x"						: 95,
							"y"						: 0,

							"vertical_align"		: "center",
							"horizontal_align"		: "left",
							"text_vertical_align"	: "center",
							"text_horizontal_align"	: "center",

							"text"					: uiScriptLocale.COMMUNITY_NO_GUILD,			# ê¸¸ë“œ ì—†ìŒ
						},

						## my info ë‚´ ID text
						{
							"name"					: "my_info_main_player_name",
							"type"					: "text",
							"style"					: ("not_pick",),

							"x"						: 205,
							"y"						: 0,

							"vertical_align"		: "center",
							"horizontal_align"		: "left",
							"text_vertical_align"	: "center",
							"text_horizontal_align"	: "center",

							"text"					: uiScriptLocale.COMMUNITY_ERROR,				# ì•Œ ìˆ˜ ì—†ìŒ
						},

						## my info ë‚´ ID Over ì‹œ ì„ ì•…ì¹˜ í‘œê¸°ìš© ìœˆë„ìš° 
						{
							"name"					: "my_info_main_player_name_collision",
							"type"					: "window",

							"x"						: 150,
							"y"						: 8,

							"width"					: 110, 
							"height"				: 17, 
						}, 

						## my info ìƒíƒœ ë©”ì‹œì§€ ë²„íŠ¼
						{
							"name"					: "my_info_my_message_button",
							"type"					: "button",

							"x"						: 259,
							"y"						: 8,

							"default_image"			: ROOT_PATH + "community_icon_my_message_default.sub",
							"over_image"			: ROOT_PATH + "community_icon_my_message_mouse_over.sub",
							"down_image"			: ROOT_PATH + "community_icon_my_message_click.sub",

							"outline_tooltip_text"	: uiScriptLocale.COMMUNITY_MOUSE_OVER_IN_STATUS_MESSAGE_BUTTON,			# í´ë¦­ ì‹œ, ìƒíƒœë©”ì‹œì§€ ì…ë ¥ ê°€ëŠ¥ 
							"outline_tooltip_width"	: 100, 
						},
					),
				},

				## 1. ë©”ì‹ ì € íƒ­ ëˆ„ë¥´ë©´ ë³´ì—¬ì¤„ ìœˆë„ìš°
				{
					"name"		: "messenger_view_window",
					"type"		: "window",

					"x"			: MAIN_WINDOW_POS_X,
					"y"			: MAIN_WINDOW_POS_Y,
					
					"width"		: WINDOW_WIDTH,
					"height"	: WINDOW_HEIGHT,

					"children"	:
					(
						### upper outline window
						{
							"name"		: "messenger_upper_outline_window",
							"type"		: "outline_window",

							"x"			: 11,
							"y"			: 4,

							"width"		: UPPER_OUTLINE_WIDTH,
							"height"	: UPPER_OUTLINE_HEIGHT,
						},

						## [ë©”ì‹ ì €] íƒ­ ë©”ë‰´ ë²„íŠ¼ (ì´ë¯¸ì§€) - ì¹œêµ¬ ëª©ë¡
						{
							"name"				: "messenger_friend_member_tab_image",
							"type"				: "image",

							"x"					: 10,
							"y"					: 82,

							"image"				: ROOT_PATH + "community_friend_member.sub", 
							"arabic_reverse"	: True, 
						},

						## [ë©”ì‹ ì €] íƒ­ ë©”ë‰´ ë²„íŠ¼ (ì´ë¯¸ì§€) - ì°¨ë‹¨ ëª©ë¡
						{
							"name"				: "messenger_block_member_tab_image",
							"type"				: "image",

							"x"					: 10,
							"y"					: 82,

							"image"				: ROOT_PATH + "community_friend_block.sub",
							"arabic_reverse"	: True, 
						},

						## [ë©”ì‹ ì €] íƒ­ ë©”ë‰´ ë²„íŠ¼ (ì´ë¯¸ì§€) - ìš”ì²­ ëª©ë¡
						{
							"name"				: "messenger_request_member_tab_image",
							"type"				: "image",

							"x"					: 10,
							"y"					: 82,

							"image"				: ROOT_PATH + "community_friend_request.sub",
							"arabic_reverse"	: True, 
						},

						## [ë©”ì‹ ì €] íƒ­ ë©”ë‰´ ë²„íŠ¼ (ë¼ë””ì˜¤ ë²„íŠ¼) - ì¹œêµ¬ ëª©ë¡
						{
							"name"					: "messenger_friend_member_tab_button",
							"type"					: "radio_button",

							"x"						: 13,
							"y"						: 88,

							"width"					: 46,
							"height"				: 20, 

							"outline_tooltip_text"	: uiScriptLocale.COMMUNITY_MESSENGER_SUB_TAB_FRIEND,	# ì¹œêµ¬ ëª©ë¡ 
							"outline_tooltip_width"	: 65, 
						},

						## [ë©”ì‹ ì €] íƒ­ ë©”ë‰´ ë²„íŠ¼ (ë¼ë””ì˜¤ ë²„íŠ¼) - ì°¨ë‹¨ ëª©ë¡
						{
							"name"					: "messenger_block_member_tab_button",
							"type"					: "radio_button",

							"x"						: 58,
							"y"						: 88,

							"width"					: 46,
							"height"				: 20, 

							"outline_tooltip_text"	: uiScriptLocale.COMMUNITY_MESSENGER_SUB_TAB_BLOCK,		# ì°¨ë‹¨ ëª©ë¡ 
							"outline_tooltip_width"	: 65, 
						},

						## [ë©”ì‹ ì €] íƒ­ ë©”ë‰´ ë²„íŠ¼ (ë¼ë””ì˜¤ ë²„íŠ¼) - ìš”ì²­ ëª©ë¡
						{
							"name"					: "messenger_request_member_tab_button",
							"type"					: "radio_button",

							"x"						: 103,
							"y"						: 88,

							"width"					: 46,
							"height"				: 20, 

							"outline_tooltip_text"	: uiScriptLocale.COMMUNITY_MESSENGER_SUB_TAB_REQUEST,	# ì¹œêµ¬ ìš”ì²­ ëª©ë¡ 
							"outline_tooltip_width"	: 65, 
						},

						## [ë©”ì‹ ì €] íƒ­ ë©”ë‰´ ë²„íŠ¼ ìš”ì²­ ëª©ë¡ ê¹œë¹¡ì„ íš¨ê³¼ 
						{
							"name"					: "community_request_button_twinkle", 
							"type"					: "image",
							"style"					: ("not_pick",),

							"x"						: 104,
							"y"						: 89,

							"image"					: ROOT_PATH + "community_request_button_twinkle.sub", 
						},

						## [ë©”ì‹ ì €] ì¹œêµ¬ ì´ˆëŒ€ ë²„íŠ¼
						{
							"name"					: "friend_invite",
							"type"					: "button",

							"x"						: 160,
							"y"						: 112 - MAIN_WINDOW_POS_Y,
							
							"default_image"			: ROOT_PATH + "community_icon_friend_invite_default.sub",
							"over_image"			: ROOT_PATH + "community_icon_friend_invite_mouse_over.sub",
							"down_image"			: ROOT_PATH + "community_icon_friend_invite_click.sub",

							"outline_tooltip_text"	: uiScriptLocale.MESSENGER_ADD_FRIEND,					# ì¹œêµ¬ ì¶”ê°€
							"outline_tooltip_width"	: 100, 
						},

						## [ë©”ì‹ ì €] ì¹œêµ¬ ì°¨ë‹¨ ë²„íŠ¼
						{
							"name"					: "friend_block",
							"type"					: "button",

							"x"						: 160 + 30,
							"y"						: 112 - MAIN_WINDOW_POS_Y,
							
							"default_image"			: ROOT_PATH + "community_icon_block_default.sub",
							"over_image"			: ROOT_PATH + "community_icon_block_mouse_over.sub",
							"down_image"			: ROOT_PATH + "community_icon_block_click.sub",

							"outline_tooltip_text"	: uiScriptLocale.MESSENGER_BLOCK,						# ì°¨ë‹¨
							"outline_tooltip_width"	: 100, 
						},

						## [ë©”ì‹ ì €] ê·“ì†ë§ ë²„íŠ¼
						{
							"name"					: "friend_whisper",
							"type"					: "button",

							"x"						: 160 + 60,
							"y"						: 112 - MAIN_WINDOW_POS_Y,
							
							"default_image"			: ROOT_PATH + "community_icon_whisper_default.sub",
							"over_image"			: ROOT_PATH + "community_icon_whisper_mouse_over.sub",
							"down_image"			: ROOT_PATH + "community_icon_whisper_click.sub",

							"outline_tooltip_text"	: uiScriptLocale.COMMUNITY_MESSENGER_WHISPER,			# ê·“ì†ë§
							"outline_tooltip_width"	: 100, 
						},

						## [ë©”ì‹ ì €] ì‚­ì œ ë²„íŠ¼
						{
							"name"					: "friend_delete",
							"type"					: "button",

							"x"						: 160 + 90,
							"y"						: 112 - MAIN_WINDOW_POS_Y,
							
							"default_image"			: ROOT_PATH + "community_icon_delete_default.sub",
							"over_image"			: ROOT_PATH + "community_icon_delete_mouse_over.sub",
							"down_image"			: ROOT_PATH + "community_icon_delete_click.sub",

							"outline_tooltip_text"	: uiScriptLocale.COMMUNITY_MESSENGER_FRIEND_DELETE,		# ì‚­ì œ
							"outline_tooltip_width"	: 100, 
						},

						## [ë©”ì‹ ì €] ì¹œêµ¬ ëª©ë¡ ìŠ¤í¬ë¡¤ ë°”
						{
							"name"					: "messenger_scroll_bar",
							"type"					: "scrollbar",

							"x"						: 278,
							"y"						: 109,

							"size"					: 253,
						},
					),
				},

				## 2. ê¸¸ë“œ íƒ­ ëˆ„ë¥´ë©´ ë³´ì—¬ì¤„ ìœˆë„ìš°
				{
					"name"		: "guild_view_window",
					"type"		: "window",

					"x"			: MAIN_WINDOW_POS_X,
					"y"			: MAIN_WINDOW_POS_Y,
					
					"width"		: WINDOW_WIDTH,
					"height"	: WINDOW_HEIGHT,

					"children"	:
					(
						### [ê¸¸ë“œ] ìºë¦­í„°ê°€ ê¸¸ë“œì— ì†í•´ìˆì„ ê²½ìš°ì˜ ìœˆë„ìš°
						## [ê¸¸ë“œ] ì¤‘ë‹¨ë¶€í„° í•˜ë‹¨ê¹Œì§€ì˜ member info bg
						{
							"name"		: "guild_player_has_guild_window",
							"type"		: "window",

							"x"			: 10,
							"y"			: 45,

							"width"		: UPPER_OUTLINE_WIDTH,
							"height"	: MEMBER_INFO_WINDOW_HEIGHT + LOWER_MAIN_TAB_IMAGE_HEIGHT,

							"children"	:
							(
								## [ê¸¸ë“œ] íƒ­ ë©”ë‰´ ë²„íŠ¼ (ì´ë¯¸ì§€) - ê¸¸ë“œì› ëª©ë¡
								{
									"name"					: "guild_member_tab_image",
									"type"					: "image",

									"x"						: 0,
									"y"						: 0,

									"image"					: ROOT_PATH + "community_guild_member.sub",
									"arabic_reverse"		: True, 
								}, 

								## [ê¸¸ë“œ] íƒ­ ë©”ë‰´ ë²„íŠ¼ (ë¼ë””ì˜¤ ë²„íŠ¼) - ê¸¸ë“œì› ëª©ë¡
								{
									"name"					: "guild_member_tab_button",
									"type"					: "radio_button",

									"x"						: 3,
									"y"						: 5,

									"width"					: 46,
									"height"				: 20, 

									"outline_tooltip_text"	: uiScriptLocale.COMMUNITY_MESSENGER_SUB_TAB_GUILD_MEMBER,			# ê¸¸ë“œì› 
									"outline_tooltip_width"	: 65, 
								},

								## [ê¸¸ë“œ] ì¹œêµ¬ ì´ˆëŒ€ ë²„íŠ¼
								{
									"name"					: "guild_invite",
									"type"					: "button",

									"x"						: 150,
									"y"						: 0,
									
									"default_image"			: ROOT_PATH + "community_icon_friend_invite_default.sub",
									"over_image"			: ROOT_PATH + "community_icon_friend_invite_mouse_over.sub",
									"down_image"			: ROOT_PATH + "community_icon_friend_invite_click.sub",

									"outline_tooltip_text"	: uiScriptLocale.MESSENGER_ADD_FRIEND,								# ì¹œêµ¬ ì¶”ê°€
									"outline_tooltip_width"	: 100, 
								},

								## [ê¸¸ë“œ] ì¹œêµ¬ ì°¨ë‹¨ ë²„íŠ¼
								{
									"name"					: "guild_block",
									"type"					: "button",

									"x"						: 150 + 30,
									"y"						: 0,
									
									"default_image"			: ROOT_PATH + "community_icon_block_default.sub",
									"over_image"			: ROOT_PATH + "community_icon_block_mouse_over.sub",
									"down_image"			: ROOT_PATH + "community_icon_block_click.sub", 

									"outline_tooltip_text"	: uiScriptLocale.MESSENGER_BLOCK,									# ì°¨ë‹¨
									"outline_tooltip_width"	: 100, 
								},

								## [ê¸¸ë“œ] ê·“ì†ë§ ë²„íŠ¼
								{
									"name"					: "guild_whisper",
									"type"					: "button",

									"x"						: 150 + 60,
									"y"						: 0,
									
									"default_image"			: ROOT_PATH + "community_icon_whisper_default.sub",
									"over_image"			: ROOT_PATH + "community_icon_whisper_mouse_over.sub",
									"down_image"			: ROOT_PATH + "community_icon_whisper_click.sub",

									"outline_tooltip_text"	: uiScriptLocale.COMMUNITY_MESSENGER_WHISPER,						# ê·“ì†ë§
									"outline_tooltip_width"	: 100, 
								},

								## [ê¸¸ë“œ] ì‚­ì œ ë²„íŠ¼
								{
									"name"					: "guild_delete",
									"type"					: "button",

									"x"						: 150 + 90,
									"y"						: 0,
									
									"default_image"			: ROOT_PATH + "community_icon_delete_default.sub",
									"over_image"			: ROOT_PATH + "community_icon_delete_mouse_over.sub",
									"down_image"			: ROOT_PATH + "community_icon_delete_click.sub",

									"outline_tooltip_text"	: uiScriptLocale.COMMUNITY_MESSENGER_FRIEND_DELETE,					# ì‚­ì œ
									"outline_tooltip_width"	: 100, 
								},

								## [ê¸¸ë“œ] ê¸¸ë“œ ì •ë³´ ë²„íŠ¼
								{
									"name"					: "guild_info_button",
									"type"					: "button",

									"x"						: 165,
									"y"						: 295,

									"default_image"			: ROOT_PATH + "community_button_default.sub",
									"over_image"			: ROOT_PATH + "community_button_mouse_over.sub",
									"down_image"			: ROOT_PATH + "community_button_click.sub",

									"text"					: uiScriptLocale.COMMUNITY_GUILD_INFO,			# ê¸¸ë“œ ì •ë³´
								},
							),
						},

						### [ê¸¸ë“œ] ìºë¦­í„°ê°€ ê¸¸ë“œì— ì†í•´ìˆì§€ ì•Šì„ ê²½ìš°ì˜ ìœˆë„ìš°
						{
							"name"		: "guild_player_no_guild_window",
							"type"		: "outline_window",

							"x"			: 10,
							"y"			: 72,

							"width"		: MEMBER_INFO_WINDOW_WIDTH + 15,
							"height"	: MEMBER_INFO_WINDOW_HEIGHT,

							"children"	:
							(
								## [ê¸¸ë“œ] ê°€ì…ëœ ê¸¸ë“œê°€ ì—†ìŠµë‹ˆë‹¤.
								{
									"name"					: "guild_has_no_guild_text",
									"type"					: "text",

									"x"						: 140,
									"y"						: -35,

									"horizontal_align"		: "left",
									"vertical_align"		: "center",
									"text_vertical_align"	: "center",
									"text_horizontal_align"	: "center",

									"text"					: uiScriptLocale.COMMUNITY_HAS_NO_GUILD,		# ê°€ì…ëœ ê¸¸ë“œê°€ ì—†ìŠµë‹ˆë‹¤.
								},

								## [ê¸¸ë“œ] ê°€ì… ê°€ëŠ¥í•œ ê¸¸ë“œ ë³´ëŸ¬ê°€ê¸°
								{
									"name"					: "guild_has_no_guild_text_2",
									"type"					: "text",

									"x"						: 140,
									"y"						: 0,

									"horizontal_align"		: "left",
									"vertical_align"		: "center",
									"text_vertical_align"	: "center",
									"text_horizontal_align"	: "center",

									"text"					: uiScriptLocale.COMMUNITY_HAS_NO_GUILD_2,		# ê°€ì… ê°€ëŠ¥í•œ ê¸¸ë“œ ë³´ëŸ¬ê°€ê¸°
								},

								## [ê¸¸ë“œ] ê°€ì… ê°€ëŠ¥í•œ ê¸¸ë“œ ë³´ëŠ” ë²„íŠ¼
								{
									"name"					: "guild_view_guild_list_button",
									"type"					: "button",

									"x"						: 95,
									"y"						: 165,

									"default_image"			: "d:/ymir work/ui/game/guild/guildbuttons/infopage/GuildListButton00.sub",
									"over_image"			: "d:/ymir work/ui/game/guild/guildbuttons/infopage/GuildListButton01.sub",
									"down_image"			: "d:/ymir work/ui/game/guild/guildbuttons/infopage/GuildListButton02.sub",
								},
							),
						},
					),
				},

				## 3. ì„¤ì • íƒ­ì„ ëˆŒë €ì„ ë•Œ, ë³´ì´ëŠ” ìœˆë„ìš°
				{
					"name"		: "config_view_window",
					"type"		: "window",

					"x"			: MAIN_WINDOW_POS_X,
					"y"			: MAIN_WINDOW_POS_Y,
					
					"width"		: WINDOW_WIDTH,
					"height"	: WINDOW_HEIGHT,

					"children"	:
					(
						## [ì„¤ì •] config_info_bg
						{
							"name"		: "config_info_bg",
							"type"		: "outline_window",

							"x"			: 11,
							"y"			: 1,

							"width"		: 266,
							"height"	: 325,
						},

						## [ì„¤ì •] ìš°ì¸¡ ìŠ¤í¬ë¡¤ ë°”
						{
							"name"					: "config_scroll_bar",
							"type"					: "scrollbar",

							"x"						: 278,
							"y"						: 10,

							"size"					: 335,
						},

						## [ì„¤ì •] ì €ì¥ ë²„íŠ¼
						{
							"name"					: "config_setting_save_button",
							"type"					: "button",

							"x"						: 175,
							"y"						: 335,

							"default_image"			: ROOT_PATH + "community_button_default.sub",
							"over_image"			: ROOT_PATH + "community_button_mouse_over.sub",
							"down_image"			: ROOT_PATH + "community_button_click.sub",

							"text"					: uiScriptLocale.COMMUNITY_CONFIG_SAVE,			# ì €ì¥
						},

						## [ì„¤ì •] ì´ˆê¸°í™” ë²„íŠ¼
						{
							"name"					: "config_setting_init_button",
							"type"					: "button",

							"x"						: 12,
							"y"						: 335,

							"default_image"			: ROOT_PATH + "community_button_default.sub",
							"over_image"			: ROOT_PATH + "community_button_mouse_over.sub",
							"down_image"			: ROOT_PATH + "community_button_click.sub",

							"text"					: uiScriptLocale.COMMUNITY_CONFIG_INIT,			# ì´ˆê¸°í™”
						},
					),
				},

				## í•˜ë‹¨ ì¹œêµ¬ íƒ­ ë©”ë‰´ (ì´ë¯¸ì§€)
				{
					"name"				: "community_messenger_tab_image",
					"type"				: "image",

					"x"					: 0.5,
					"y"					: 396,

					"image"				: ROOT_PATH + "community_lower_tab_friend.sub",
					"arabic_reverse"	: True, 
				},

				## í•˜ë‹¨ ê¸¸ë“œ íƒ­ ë©”ë‰´ (ì´ë¯¸ì§€)
				{
					"name"				: "community_guild_tab_image",
					"type"				: "image",

					"x"					: 0.5,
					"y"					: 396,

					"image"				: ROOT_PATH + "community_lower_tab_guild.sub",
					"arabic_reverse"	: True, 
				},

				## í•˜ë‹¨ ì„¤ì • íƒ­ ë©”ë‰´ (ì´ë¯¸ì§€)
				{
					"name"				: "community_config_tab_image",
					"type"				: "image",

					"x"					: 0.5,
					"y"					: 396,

					"image"				: ROOT_PATH + "community_lower_tab_config.sub",
					"arabic_reverse"	: True, 
				},

				## í•˜ë‹¨ ì¹œêµ¬ íƒ­ ë©”ë‰´ (ë¼ë””ì˜¤ ë²„íŠ¼)
				{
					"name"					: "community_messenger_tab_button",
					"type"					: "radio_button",

					"x"						: 10,
					"y"						: 400,

					"width"					: 95,
					"height"				: 90,

					"outline_tooltip_text"	: uiScriptLocale.COMMUNITY_MAIN_TAB_FRIEND,				# ì¹œêµ¬
					"outline_tooltip_width"	: 65, 
				},

				## í•˜ë‹¨ ê¸¸ë“œ íƒ­ ë©”ë‰´ (ë¼ë””ì˜¤ ë²„íŠ¼)
				{
					"name"					: "community_guild_tab_button",
					"type"					: "radio_button",

					"x"						: 105,
					"y"						: 400,

					"width"					: 95,
					"height"				: 90,

					"outline_tooltip_text"	: uiScriptLocale.COMMUNITY_MAIN_TAB_GUILD,				# ê¸¸ë“œ
					"outline_tooltip_width"	: 65, 
				},

				## í•˜ë‹¨ ì„¤ì • íƒ­ ë©”ë‰´ (ë¼ë””ì˜¤ ë²„íŠ¼)
				{
					"name"					: "community_config_tab_button",
					"type"					: "radio_button",

					"x"						: 200,
					"y"						: 400,

					"width"					: 95,
					"height"				: 90,

					"outline_tooltip_text"	: uiScriptLocale.COMMUNITY_MAIN_TAB_CONFIG,				# ì„¤ì •
					"outline_tooltip_width"	: 65, 
				},
			),
		},
	),
}