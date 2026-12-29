#pragma once

#include "Engine.h"

// 에디터용 엔진. 엔진의 한 프레임 위에 ImGui 를 얹는다.
class CEditor_Engine final : public CEngine
{
private:
	CEditor_Engine()			= default;
	virtual ~CEditor_Engine()	= default;

public:
	HRESULT						Initialize(const ENGINE_DESC& EngineDesc);

protected:
	virtual _bool				Handle_Message(HWND hWnd, UINT iMessage, WPARAM wParam, LPARAM lParam) override;
	virtual void				Render() override;

private:
	HRESULT						Ready_ImGui();
	void						Update_Scale();			// 모니터의 배율이 바뀌었으면 글자와 여백을 맞춘다.
	void						Draw_StatsPanel();		// 통계 패널 하나를 적는다. ( Render 가 한 장에 한 번 부른다. )

private:
	_float						m_fScale = {};			// 지금 ImGui에 넣어 둔 배율, 0 이면 아직 넣지 않았다.

public:
	static CEditor_Engine*		Create(const ENGINE_DESC& EngineDesc);
	virtual void				Free() override;
};

