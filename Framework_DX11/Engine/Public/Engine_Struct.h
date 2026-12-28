#pragma once

namespace Engine
{
	// 엔진을 만들 때 실행 파일이 건네는 것
	typedef struct tagEngineDesc
	{
		HINSTANCE		hInstance	= { nullptr };		// 실행 파일의 인스턴스 핸들
		HICON			hIcon		= { nullptr };		// 창의 아이콘 ( nullptr 이면 Windows 기본 아이콘 )
		const _tchar*	pTitle		= { nullptr };		// 제목 표시줄에 보일 글자
		_uint			iWinSizeX	= {};				// 처음 뜰 때의 클라이언트 영역의 너비 ( 배율 100% 일 때의 점의 수 )
		_uint			iWinSizeY	= {};				// 처음 뜰 때의 클라이언트 영역의 높이 ( 배율 100% 일 때의 점의 수 )
	} ENGINE_DESC;
}
