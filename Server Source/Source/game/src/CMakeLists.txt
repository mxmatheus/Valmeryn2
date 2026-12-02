set(PROJECT_NAME game)

################################################################################
# Source groups
################################################################################
set(no_group_source_files
    "any_function.inc"
)
source_group("" FILES ${no_group_source_files})

set(Headers
    "affect.h"
    "affect_flag.h"
    "ani.h"
    "any_function.h"
    "arena.h"
    "auth_brazil.h"
    "banword.h"
    "battle.h"
    "BattleArena.h"
    "belt_inventory_helper.h"
    "blend_item.h"
    "block_country.h"
    "BlueDragon.h"
    "BlueDragon_Binder.h"
    "BlueDragon_Skill.h"
    "buff_on_attributes.h"
    "buffer_manager.h"
    "building.h"
    "castle.h"
    "char.h"
    "char_manager.h"
    "check_server.h"
    "cipher.h"
    "ClientPackageCryptInfo.h"
    "cmd.h"
    "config.h"
    "constants.h"
    "crc32.h"
    "CsvReader.h"
    "cube.h"
    "db.h"
    "debug_allocator.h"
    "debug_allocator_adapter.h"
    "debug_ptr.h"
    "desc.h"
    "desc_client.h"
    "desc_manager.h"
    "desc_p2p.h"
    "dev_log.h"
    "dragon_soul_table.h"
    "DragonLair.h"
    "DragonSoul.h"
    "dungeon.h"
    "empire_text_convert.h"
    "entity.h"
    "event.h"
    "event_queue.h"
    "exchange.h"
    "fifo_allocator.h"
    "file_loader.h"
    "FileMonitor_FreeBSD.h"
    "fishing.h"
    "FSM.h"
    "gm.h"
    "group_text_parse_tree.h"
    "guild.h"
    "guild_manager.h"
    "horse_rider.h"
    "horsename_manager.h"
    "IFileMonitor.h"
    "input.h"
    "ip_ban.h"
    "item.h"
    "item_addon.h"
    "item_manager.h"
    "item_manager_private_types.h"
    "locale.hpp"
    "locale_service.h"
    "log.h"
    "login_data.h"
    "login_sim.h"
    "lua_incl.h"
    "lzo_manager.h"
    "malloc_allocator.h"
    "map_location.h"
    "MarkImage.h"
    "MarkManager.h"
    "marriage.h"
    "MeleyLair.h"
    "messenger_manager.h"
    "minigame.h"
    "minilzo.h"
    "mining.h"
    "mob_manager.h"
    "monarch.h"
    "motion.h"
    "object_allocator.h"
    "over9refine.h"
    "OXEvent.h"
    "p2p.h"
    "packet.h"
    "packet_info.h"
    "panama.h"
    "party.h"
    "pcbang.h"
    "PetSystem.h"
    "polymorph.h"
    "pool.h"
    "priv_manager.h"
    "profiler.h"
    "protocol.h"
    "pvp.h"
    "quest.h"
    "questevent.h"
    "questlua.h"
    "questmanager.h"
    "questnpc.h"
    "questpc.h"
    "refine.h"
    "regen.h"
    "safebox.h"
    "sectree.h"
    "sectree_manager.h"
    "sequence.h"
    "shop.h"
    "shop_manager.h"
    "shopEx.h"
    "skill.h"
    "skill_power.h"
    "spam.h"
    "SpeedServer.h"
    "stable_priority_queue.h"
    "start_position.h"
    "state.h"
    "stdafx.h"
    "target.h"
    "TempleOchao.h"
    "text_file_loader.h"
    "threeway_war.h"
    "TrafficProfiler.h"
    "typedef.h"
    "unique_item.h"
    "unique_mob.h"
    "utils.h"
    "vector.h"
    "vid.h"
    "war_map.h"
    "wedding.h"
    "xmas_event.h"
)
source_group("Headers" FILES ${Headers})

set(Sources
    "affect.cpp"
    "ani.cpp"
    "arena.cpp"
    "auth_brazil.cpp"
    "banword.cpp"
    "battle.cpp"
    "BattleArena.cpp"
    "blend_item.cpp"
    "block_country.cpp"
    "BlueDragon.cpp"
    "BlueDragon_Binder.cpp"
    "buff_on_attributes.cpp"
    "buffer_manager.cpp"
    "building.cpp"
    "castle.cpp"
    "char.cpp"
    "char_affect.cpp"
    "char_battle.cpp"
    "char_cards.cpp"
    "char_change_empire.cpp"
    "char_dragonsoul.cpp"
    "char_gem.cpp"
    "char_horse.cpp"
    "char_item.cpp"
    "char_manager.cpp"
    "char_quickslot.cpp"
    "char_resist.cpp"
    "char_skill.cpp"
    "char_state.cpp"
    "check_server.cpp"
    "cipher.cpp"
    "ClientPackageCryptInfo.cpp"
    "cmd.cpp"
    "cmd_emotion.cpp"
    "cmd_general.cpp"
    "cmd_gm.cpp"
    "cmd_oxevent.cpp"
    "config.cpp"
    "constants.cpp"
    "crc32.cpp"
    "CsvReader.cpp"
    "cube.cpp"
    "db.cpp"
    "desc.cpp"
    "desc_client.cpp"
    "desc_manager.cpp"
    "desc_p2p.cpp"
    "dev_log.cpp"
    "dragon_soul_table.cpp"
    "DragonLair.cpp"
    "DragonSoul.cpp"
    "dungeon.cpp"
    "empire_text_convert.cpp"
    "entity.cpp"
    "entity_view.cpp"
    "event.cpp"
    "event_queue.cpp"
    "exchange.cpp"
    "file_loader.cpp"
    "FileMonitor_FreeBSD.cpp"
    "fishing.cpp"
    "FSM.cpp"
    "gm.cpp"
    "group_text_parse_tree.cpp"
    "guild.cpp"
    "guild_manager.cpp"
    "guild_war.cpp"
    "horse_rider.cpp"
    "horsename_manager.cpp"
    "input.cpp"
    "input_auth.cpp"
    "input_db.cpp"
    "input_login.cpp"
    "input_main.cpp"
    "input_p2p.cpp"
    "input_udp.cpp"
    "ip_ban.cpp"
    "item.cpp"
    "item_addon.cpp"
    "item_attribute.cpp"
    "item_manager.cpp"
    "item_manager_idrange.cpp"
    "item_manager_read_tables.cpp"
    "locale.cpp"
    "locale_service.cpp"
    "log.cpp"
    "login_data.cpp"
    "lzo_manager.cpp"
    "main.cpp"
    "map_location.cpp"
    "MarkConvert.cpp"
    "MarkImage.cpp"
    "MarkManager.cpp"
    "marriage.cpp"
    "MeleyLair.cpp"
    "messenger_manager.cpp"
    "minigame.cpp"
    "minigame_catch_king.cpp"
    "minilzo.c"
    "mining.cpp"
    "mob_manager.cpp"
    "monarch.cpp"
    "motion.cpp"
    "over9refine.cpp"
    "OXEvent.cpp"
    "p2p.cpp"
    "packet_info.cpp"
    "panama.cpp"
    "party.cpp"
    "pcbang.cpp"
    "PetSystem.cpp"
    "polymorph.cpp"
    "priv_manager.cpp"
    "pvp.cpp"
    "questevent.cpp"
    "questlua.cpp"
    "questlua_affect.cpp"
    "questlua_arena.cpp"
    "questlua_ba.cpp"
    "questlua_building.cpp"
    "questlua_danceevent.cpp"
    "questlua_dragonlair.cpp"
    "questlua_dragonsoul.cpp"
    "questlua_dungeon.cpp"
    "questlua_forked.cpp"
    "questlua_game.cpp"
    "questlua_global.cpp"
    "questlua_guild.cpp"
    "questlua_horse.cpp"
    "questlua_item.cpp"
    "questlua_marriage.cpp"
    "questlua_meleylair.cpp"
    "questlua_mgmt.cpp"
    "questlua_monarch.cpp"
    "questlua_npc.cpp"
    "questlua_oxevent.cpp"
    "questlua_party.cpp"
    "questlua_pc.cpp"
    "questlua_pet.cpp"
    "questlua_quest.cpp"
    "questlua_speedserver.cpp"
    "questlua_target.cpp"
    "questlua_templeochao.cpp"
    "questmanager.cpp"
    "questnpc.cpp"
    "questpc.cpp"
    "refine.cpp"
    "regen.cpp"
    "safebox.cpp"
    "sectree.cpp"
    "sectree_manager.cpp"
    "sequence.cpp"
    "shop.cpp"
    "shop_manager.cpp"
    "shopEx.cpp"
    "skill.cpp"
    "skill_power.cpp"
    "SpeedServer.cpp"
    "start_position.cpp"
    "target.cpp"
    "TempleOchao.cpp"
    "text_file_loader.cpp"
    "threeway_war.cpp"
    "TrafficProfiler.cpp"
    "trigger.cpp"
    "utils.cpp"
    "vector.cpp"
    "version.cpp"
    "war_map.cpp"
    "wedding.cpp"
    "xmas_event.cpp"
)
source_group("Sources" FILES ${Sources})

set(ALL_FILES
    ${no_group_source_files}
    ${Headers}
    ${Sources}
)

################################################################################
# Target
################################################################################
add_executable(${PROJECT_NAME} ${ALL_FILES})
set_target_properties(${PROJECT_NAME} PROPERTIES FOLDER "Servers")

use_props(${PROJECT_NAME} "${CMAKE_CONFIGURATION_TYPES}" "${DEFAULT_CXX_PROPS}")
set(ROOT_NAMESPACE game)

set_target_properties(${PROJECT_NAME} PROPERTIES
    VS_GLOBAL_KEYWORD "Win32Proj"
)
################################################################################
# Target name
################################################################################
if("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "Win32")
    set_target_properties(${PROJECT_NAME} PROPERTIES
        TARGET_NAME_DEBUG "${PROJECT_NAME}_d"
    )
elseif("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
    set_target_properties(${PROJECT_NAME} PROPERTIES
        TARGET_NAME_DEBUG "${PROJECT_NAME}_d"
    )
endif()
################################################################################
# Output directory
################################################################################
if("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "Win32")
    set_target_properties(${PROJECT_NAME} PROPERTIES
        OUTPUT_DIRECTORY_DEBUG "${CMAKE_CURRENT_SOURCE_DIR}/.."
    )
elseif("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
    set_target_properties(${PROJECT_NAME} PROPERTIES
        OUTPUT_DIRECTORY_DEBUG "${CMAKE_CURRENT_SOURCE_DIR}/.."
    )
endif()
################################################################################
# MSVC runtime library
################################################################################
get_property(MSVC_RUNTIME_LIBRARY_DEFAULT TARGET ${PROJECT_NAME} PROPERTY MSVC_RUNTIME_LIBRARY)
if("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "Win32")
    string(CONCAT "MSVC_RUNTIME_LIBRARY_STR"
        MultiThreadedDebug
    )
elseif("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
    string(CONCAT "MSVC_RUNTIME_LIBRARY_STR"
        MultiThreadedDebug
    )
endif()
set_target_properties(${PROJECT_NAME} PROPERTIES MSVC_RUNTIME_LIBRARY ${MSVC_RUNTIME_LIBRARY_STR})

################################################################################
# Include directories
################################################################################
if("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "Win32")
    target_include_directories(${PROJECT_NAME} PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/../../libserverkey;"
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../External/include/devil;"
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../External/include;"
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../External/MySQL/6.0.2/win32;"
        "${CMAKE_CURRENT_SOURCE_DIR}/../../liblua/include"
    )
elseif("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
    target_include_directories(${PROJECT_NAME} PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/../../libserverkey;"
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../External/include/devil;"
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../External/include;"
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../External/MySQL/6.0.2/win32;"
        "${CMAKE_CURRENT_SOURCE_DIR}/../../liblua/include"
    )
endif()

################################################################################
# Compile definitions
################################################################################
if("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "Win32")
    target_compile_definitions(${PROJECT_NAME} PRIVATE
        "_WINSOCK_DEPRECATED_NO_WARNINGS;"
        "WIN32;"
        "_DEBUG;"
        "_CONSOLE;"
        "__WIN32__;"
        "_CRT_SECURE_NO_WARNINGS;"
        "_USE_32BIT_TIME_T;"
        "_WIN32;"
        "_MBCS"
    )
elseif("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
    target_compile_definitions(${PROJECT_NAME} PRIVATE
        "_WINSOCK_DEPRECATED_NO_WARNINGS;"
        "WIN32;"
        "_DEBUG;"
        "_CONSOLE;"
        "__WIN32__;"
        "_CRT_SECURE_NO_WARNINGS;"
        "_USE_32BIT_TIME_T;"
        "_WIN32;"
        "_MBCS"
    )
endif()

################################################################################
# Compile and link options
################################################################################
if(MSVC)
    if("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "Win32")
        target_compile_options(${PROJECT_NAME} PRIVATE
            /MP;
            /std:c++latest;
            /Gm-;
            /Od;
            /RTC1;
            /W3;
            /Zi;
            ${DEFAULT_CXX_EXCEPTION_HANDLING}
        )
    elseif("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
        target_compile_options(${PROJECT_NAME} PRIVATE
            /MP;
            /std:c++latest;
            /Gm-;
            /Od;
            /RTC1;
            /W3;
            /Zi;
            ${DEFAULT_CXX_EXCEPTION_HANDLING}
        )
    endif()
    if("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "Win32")
        target_link_options(${PROJECT_NAME} PRIVATE
            /DEBUG;
            /MACHINE:X86;
            /SUBSYSTEM:CONSOLE;
            /INCREMENTAL
        )
    elseif("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
        target_link_options(${PROJECT_NAME} PRIVATE
            /DEBUG;
            /MACHINE:X86;
            /SUBSYSTEM:CONSOLE;
            /INCREMENTAL
        )
    endif()
endif()

################################################################################
# Dependencies
################################################################################
# Link with other targets.
target_link_libraries(${PROJECT_NAME} PRIVATE
    libgame
    liblua
    libpoly
    libserverkey
    libsql
    libthecore
)

if("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "Win32")
    set(ADDITIONAL_LIBRARY_DEPENDENCIES
        "libosp_d;"
        "cryptlibd;"
        "mysqlclient;"
        "ws2_32;"
        "DevIL-1.7.8d;"
        "DevILU-1.7.8d;"
        "DevILUT-1.7.8d"
    )
elseif("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
    set(ADDITIONAL_LIBRARY_DEPENDENCIES
        "libosp_d;"
        "cryptlibd;"
        "mysqlclient;"
        "ws2_32;"
        "DevIL-1.7.8d;"
        "DevILU-1.7.8d;"
        "DevILUT-1.7.8d"
    )
endif()
target_link_libraries(${PROJECT_NAME} PRIVATE "${ADDITIONAL_LIBRARY_DEPENDENCIES}")

if("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "Win32")
    target_link_directories(${PROJECT_NAME} PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../External/library/win32;"
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../External/MySQL/6.0.2/win32/lib;"
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../External/OpenSSL/lib;"
        "${CMAKE_CURRENT_SOURCE_DIR}/../../libosp/win32;"
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../External/library"
    )
elseif("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
    target_link_directories(${PROJECT_NAME} PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../External/library/win32;"
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../External/MySQL/6.0.2/win32/lib;"
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../External/OpenSSL/lib;"
        "${CMAKE_CURRENT_SOURCE_DIR}/../../libosp/win32;"
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../External/library"
    )
endif()

