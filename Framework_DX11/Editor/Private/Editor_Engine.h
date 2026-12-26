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

public:
	static CEditor_Engine*		Create(const ENGINE_DESC& EngineDesc);
	virtual void				Free() override;
};

