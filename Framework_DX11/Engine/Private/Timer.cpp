#include "Timer.h"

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

CTimer* CTimer::Create()
{
	return new CTimer();
}

void CTimer::Free()
{
	__super::Free();
}
