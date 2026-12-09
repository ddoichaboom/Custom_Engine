#pragma once

#include "Engine_Defines.h"

// DLL 내보내기 / 가져오기 
// Game 프로젝트는 GAME_EXPORTS 가 정의되어 있어 내보내고, 가져다 쓰는 쪽은 가져온다.
#ifdef GAME_EXPORTS
#define GAME_DLL		__declspec(dllexport)
#else
#define GAME_DLL		__declspec(dllimport)
#endif

namespace Game
{
	// 창 크기
	const unsigned int g_iWinSizeX = { 1280 };
	const unsigned int g_iWinSizeY = { 720 };
}

using namespace Game;
