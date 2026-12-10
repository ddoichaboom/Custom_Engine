#pragma once

// 1. DLL로 내보내는 클래스가 STL 멤버를 가질 때 나오는 경고를 끈다.
#pragma warning(disable : 4251)

// 2. Windows 와 수학
// d3d11.h 는 여기에 넣지 않는다. 이 헤더는 EngineSDK 로 복사되어 Engine 밖에서도 포함하기 때문이다.
#include <Windows.h>
#include <DirectXMath.h>

// 3. 표준 라이브러리
#include <string>
#include <vector>
#include <list>
#include <map>
#include <unordered_map>
#include <algorithm>
#include <functional>

// 4. 엔진 공통 헤더 ( 순서가 있다 : Typedef 가 먼저 )
#include "Engine_Typedef.h"
#include "Engine_Enum.h"
#include "Engine_Macro.h"
#include "Engine_Struct.h"
#include "Engine_Function.h"

// 5. 디버그 빌드에서 메모리 누수를 파일과 줄 번호로 알려 준다.
#ifdef _DEBUG

#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>

#ifndef DBG_NEW
#define DBG_NEW new (_NORMAL_BLOCK, __FILE__, __LINE__)
#define new DBG_NEW
#endif

#endif

using namespace std;
using namespace DirectX;
using namespace Engine;
