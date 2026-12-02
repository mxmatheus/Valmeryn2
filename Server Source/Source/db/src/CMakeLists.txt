set(PROJECT_NAME db)

################################################################################
# Source groups
################################################################################
set(Headers
    "BlockCountry.h"
    "Cache.h"
    "ClientManager.h"
    "Config.h"
    "CsvReader.h"
    "DBManager.h"
    "grid.h"
    "GuildManager.h"
    "HB.h"
    "ItemAwardManager.h"
    "ItemIDRangeManager.h"
    "Lock.h"
    "LoginData.h"
    "Main.h"
    "Marriage.h"
    "Monarch.h"
    "MoneyLog.h"
    "NetBase.h"
    "Peer.h"
    "PeerBase.h"
    "PrivManager.h"
    "ProtoReader.h"
    "QID.h"
    "stdafx.h"
)
source_group("Headers" FILES ${Headers})

set(Sources
    "BlockCountry.cpp"
    "Cache.cpp"
    "ClientManager.cpp"
    "ClientManagerBoot.cpp"
    "ClientManagerEventFlag.cpp"
    "ClientManagerGuild.cpp"
    "ClientManagerHorseName.cpp"
    "ClientManagerLogin.cpp"
    "ClientManagerParty.cpp"
    "ClientManagerPlayer.cpp"
    "Config.cpp"
    "CsvReader.cpp"
    "DBManager.cpp"
    "grid.cpp"
    "GuildManager.cpp"
    "HB.cpp"
    "ItemAwardManager.cpp"
    "ItemIDRangeManager.cpp"
    "Lock.cpp"
    "LoginData.cpp"
    "Main.cpp"
    "Marriage.cpp"
    "Monarch.cpp"
    "MoneyLog.cpp"
    "NetBase.cpp"
    "Peer.cpp"
    "PeerBase.cpp"
    "PrivManager.cpp"
    "ProtoReader.cpp"
    "version.cpp"
)
source_group("Sources" FILES ${Sources})

set(ALL_FILES
    ${Headers}
    ${Sources}
)

################################################################################
# Target
################################################################################
add_executable(${PROJECT_NAME} ${ALL_FILES})
set_target_properties(${PROJECT_NAME} PROPERTIES FOLDER "Servers")

use_props(${PROJECT_NAME} "${CMAKE_CONFIGURATION_TYPES}" "${DEFAULT_CXX_PROPS}")
set(ROOT_NAMESPACE db)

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
        OUTPUT_DIRECTORY_DEBUG "${CMAKE_CURRENT_SOURCE_DIR}/../../db"
    )
elseif("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
    set_target_properties(${PROJECT_NAME} PROPERTIES
        OUTPUT_DIRECTORY_DEBUG "${CMAKE_CURRENT_SOURCE_DIR}/../../db"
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
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../External/MySQL/6.0.2/win32;"
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../External/include"
    )
elseif("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
    target_include_directories(${PROJECT_NAME} PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../External/MySQL/6.0.2/win32;"
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../External/include"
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
            /std:c++latest;
            /Gm-;
            /Od;
            /RTC1;
            /W3;
            /ZI;
            ${DEFAULT_CXX_EXCEPTION_HANDLING}
        )
    elseif("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
        target_compile_options(${PROJECT_NAME} PRIVATE
            /std:c++latest;
            /Gm-;
            /Od;
            /RTC1;
            /W3;
            /ZI;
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
    libsql
    libthecore
)

if("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "Win32")
    set(ADDITIONAL_LIBRARY_DEPENDENCIES
        "mysqlclient"
    )
elseif("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
    set(ADDITIONAL_LIBRARY_DEPENDENCIES
        "mysqlclient"
    )
endif()
target_link_libraries(${PROJECT_NAME} PRIVATE "${ADDITIONAL_LIBRARY_DEPENDENCIES}")

if("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "Win32")
    target_link_directories(${PROJECT_NAME} PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../External/MySQL/6.0.2/win32/lib;"
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../External/library/win32"
    )
elseif("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
    target_link_directories(${PROJECT_NAME} PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../External/MySQL/6.0.2/win32/lib;"
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../External/library/win32"
    )
endif()

