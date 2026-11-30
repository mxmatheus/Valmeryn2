#include "stdafx.h"
#include "start_position.h"

char g_nation_name[4][32] =
{
	"",
	"신수국", // Shinsoo
	"천조국", // Chunjo
	"진노국", // Jinno
};

// LC_TEXT("Shinsoo Kingdom")
// LC_TEXT("Chunjo Kingdom")
// LC_TEXT("Jinno Kingdom")

long g_start_map[4] =
{
	0, // Reserved
	1, // Shinsoo Kingdom
	21, // Chunjo Kingdom
	41 // Jinno Kingdom
};

DWORD g_start_position[4][2] =
{
	{ 0, 0 }, // Reserved
	{ 469300, 964200 }, // Shinsoo Kingdom
	{ 55700, 157900 }, // Chunjo Kingdom
	{ 969600, 278400 } // Jinno Kingdom
};

DWORD arena_return_position[4][2] =
{
	{ 0, 0 },
	{ 347600, 882700 }, // Shinsoo Kingdom
	{ 138600, 236600 }, // Chunjo Kingdom
	{ 857200, 251800 } // Jinno Kingdom
};

DWORD g_create_position[4][2] =
{
	{ 0, 0 }, // Reserved
	{ 474800, 966000 }, // Shinsoo Kingdom
	{ 60000, 155700 }, // Chunjo Kingdom
	{ 963700, 278400 }, // Jinno Kingdom
};

DWORD g_create_position_canada[4][2] =
{
	{ 0, 0 }, // Reserved
	{ 457100, 946900 }, // Shinsoo Kingdom
	{ 45700, 166500 }, // Chunjo Kingdom
	{ 966300, 288300 }, // Jinno Kingdom
};

DWORD g_wolfman_create_position[4][2] =
{
	{ 0, 0 }, // Reserved
	{ 808500, 936000 }, // Shinsoo Kingdom
	{ 859700, 936000 }, // Chunjo Kingdom
	{ 910900, 936000 }, // Jinno Kingdom
};
