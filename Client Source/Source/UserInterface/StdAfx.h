#pragma once

#pragma warning(disable:4702)
#pragma warning(disable:4100)
#pragma warning(disable:4201)
#pragma warning(disable:4511)
#pragma warning(disable:4663)
#pragma warning(disable:4018)
#pragma warning(disable:4245)

#if _MSC_VER >= 1400
//if don't use below, time_t is 64bit
#define _USE_32BIT_TIME_T
#endif
#include <iterator>
#include "../EterLib/StdAfx.h"
#include "../EterPythonLib/StdAfx.h"
#include "../GameLib/StdAfx.h"
#include "../ScriptLib/StdAfx.h"
#include "../MilesLib/StdAfx.h"
#include "../EffectLib/StdAfx.h"
#include "../PRTerrainLib/StdAfx.h"
#include "../SpeedTreeLib/StdAfx.h"

#ifndef __D3DRM_H__
#define __D3DRM_H__
#endif

#include <dshow.h>
#include <qedit.h>

#include "Locale.h"

#include "GameType.h"
extern DWORD __DEFAULT_CODE_PAGE__;

#define APP_NAME "Metin 2"

enum
{
#if defined(ENABLE_ATTR_6TH_7TH)
	POINT_MAX_NUM = 1000,
#else
	POINT_MAX_NUM = 255,
#endif
	CHARACTER_NAME_MAX_LEN = 24,
	PLAYER_NAME_MAX_LEN = 12,
	CHARACTER_FOLDER_MAX_LEN = 64,
#if defined(ENABLE_GROWTH_PET_SYSTEM)
	GROWTH_EVO_NAME_LENGTH = 20,
#endif
};

void initudp();
void initapp();
void initime();
#if defined(ENABLE_CYTHON)
void initsystemSetting();
#else
void initsystem();
#endif
void initchr();
void initchrmgr();
void initChat();
void initTextTail();
void initime();
void initItem();
void initNonPlayer();
void initnet();
void initPlayer();
void initSectionDisplayer();
void initServerStateChecker();
#if defined(RENDER_TARGET)
void initRenderTarget();
#endif
void initTrade();
void initMiniMap();
void initProfiler();
void initEvent();
void initeffect();
void initsnd();
void initeventmgr();
void initBackground();
void initwndMgr();
void initshop();
void initpack();
void initskill();
void initfly();
void initquest();
#if defined(ENABLE_MAILBOX)
void initmail();
#endif
void initsafebox();
void initguild();
void initMessenger();
#if defined(ENABLE_MESSENGER_RENEWAL)
void initCommunity();
#endif
#ifdef ENABLE_SWITCHBOT
void initSwitchbot();
#endif
#if defined(ENABLE_ACCE_COSTUME_SYSTEM)
void initAcce();
#endif
#if defined(ENABLE_CONFIG_MODULE)
void initcfg();
#endif
#if defined(ENABLE_CYTHON)
void initrootlibManager();
#endif
#if defined(ENABLE_PREMIUM_PRIVATE_SHOP)
void initPrivateShop();
#endif
#if defined(ENABLE_CUBE_RENEWAL)
void initcuberenewal();
#endif
#if defined(ENABLE_LOADING_PERFORMANCE)
void initLoading();
#endif
#if defined(ENABLE_RIDING_EXTENDED)
void initmountupgrade();
#endif

extern const std::string& ApplicationStringTable_GetString(DWORD dwID);
extern const std::string& ApplicationStringTable_GetString(DWORD dwID, LPCSTR szKey);

extern const char* ApplicationStringTable_GetStringz(DWORD dwID);
extern const char* ApplicationStringTable_GetStringz(DWORD dwID, LPCSTR szKey);

extern void ApplicationSetErrorString(const char* szErrorString);
