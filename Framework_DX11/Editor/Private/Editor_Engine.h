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
	void						Update_Scale();				// 모니터의 배율이 바뀌었으면 글자와 여백을 맞춘다.
	void						Draw_StatsPanel();			// 통계 패널 하나를 적는다. ( Render 가 한 장에 한 번 부른다. )

private:
	_float						m_fScale			= {};	// 지금 ImGui에 넣어 둔 배율, 0 이면 아직 넣지 않았다.
	_double						m_dSampleSeconds	= {};	// 이번 0.5초 구간에 모은 간격의 합 ( 초 )
	_uint						m_iSampleCount		= {};	// 이번 구간에 모은 장 수
	_double						m_dAverageSeconds	= {};	// 마지막으로 낸 한 장의 평균 ( 초 ). 0이면 아직 낸 적이 없음.

public:
	static CEditor_Engine*		Create(const ENGINE_DESC& EngineDesc);

protected:
	virtual void				Free() override;
};

