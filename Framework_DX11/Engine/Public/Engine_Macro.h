#pragma once

// 1. Namespace를 여닫는다.
#define NS_BEGIN(NAMESPACE)		namespace NAMESPACE {
#define NS_END								}

// 2. DLL 내보내기 / 기져오기
// Engine 프로젝트는 ENGINE_EXPORTS 가 정의되어 있어 내보내고, 가져다 쓰는 쪽은 가져온다.
#ifdef ENGINE_EXPORTS
#define ENGINE_DLL			__declspec(dllexport)
#else
#define ENGINE_DLL			__declspec(dllimport)
#endif

// 3. 메시지 상자 (문자열 리터럴만 넣는다.)
#define MSG_BOX(MESSAGE)	MessageBox(nullptr, TEXT(MESSAGE), TEXT("System Message"), MB_OK)

// 4. 복사 금지 ( 이 뒤에 오는 멤버는 private이 된다. )
#define NO_COPY(CLASSNAME)								\
		private:										\
		CLASSNAME(const CLASSNAME&) = delete;					\
		CLASSNAME& operator = (const CLASSNAME&) = delete;	


