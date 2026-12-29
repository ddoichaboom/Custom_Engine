#include "Timer.h"

#include <timeapi.h>
#pragma comment(lib, "winmm.lib")			//  timeBeginPeriod · timeEndPeriod

_double CTimer::Measure_FrameDelta()
{
	LARGE_INTEGER Frequency = {};
	LARGE_INTEGER CurrentCounter = {};

	// 1. 1초가 몇 틱인지, 지금이 몇 틱째인지 읽는다. 
	QueryPerformanceFrequency(&Frequency);
	QueryPerformanceCounter(&CurrentCounter);

	// 2. 앞 장의 시각을 꺼내 두고, 이번 시각을 다음 장을 위해 적어 둔다.
	const LARGE_INTEGER PreviousCounter = m_PreviousCounter;
	m_PreviousCounter = CurrentCounter;

	// 3. 첫 장은 견줄 앞 장이 없다.
	if (0 == PreviousCounter.QuadPart)
		return 0.0;

	// 4. 틱의 차이를 초로 바꾼다. ( 정수끼리 먼저 빼고, 실수로 바꿔서 나눈다. )
	return (_double)(CurrentCounter.QuadPart - PreviousCounter.QuadPart) / Frequency.QuadPart;
}

void CTimer::Wait_FrameInterval(_double dSeconds)
{
	LARGE_INTEGER Frequency = {}, CurrentCounter = {};

	QueryPerformanceFrequency(&Frequency);

	while (true)
	{
		// 1. dSeconds 에서 이번 장을 시작한 뒤로 지난 시간을 빼 남은 시간을 구한다.
		QueryPerformanceCounter(&CurrentCounter);

		const _double dRemain = dSeconds - (_double)(CurrentCounter.QuadPart - m_PreviousCounter.QuadPart) / Frequency.QuadPart;

		if (0.0 >= dRemain)
			return;

		// 2. 2ms 넘게 남았으면 1ms  씩 쉰다. 그 안쪽은 쉬지 않고 시계만 다시 본다. ( Sleep 은 늦게 깰 수 있다. )
		if (0.002 < dRemain)
			Sleep(1);
	}
}

CTimer* CTimer::Create()
{
	// Sleep 이 1ms 가까이에서 깨게 한다. ( Free 에서 같은 값으로 되돌린다. )
	timeBeginPeriod(1);

	return new CTimer();
}

void CTimer::Free()
{
	__super::Free();

	timeEndPeriod(1);
}
