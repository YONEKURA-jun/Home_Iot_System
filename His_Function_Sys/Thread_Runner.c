#include "Function_Handle_Group.h"
#include <stdbool.h>

#define  SENNS_COM 1000

enum FUNCTION {
	AIR_CON_ANNOUNCE,
	MOTION_ALERT,
};

enum TIMER_ID {
	AIR_CON = 1,
	ALERT = 2,
};


bool make_massage_window(HINSTANCE hInst);                        //ＯＳタイマーの通知を受け取る為のウインドウを作る。
HWND setup_massage_window(HINSTANCE hInst, functions* st_thread); //作成したウィンドウのセットアップを行う。
void message_waiting();                                           //タイマーが検出されるまでの動作を定めている。
void set_timer_monitoring(functions* st_thread);                  //検出の要請から待機状態までが格納されている。
void init_thread(functions* st_thread);                           //サブスレッド・サブウィンドウセットアップ用のラッパー関数
void close_thread(functions* st_thread);                          //サブスレッド・サブウィンドウ安全終了用のラッパー関数


DWORD WINAPI make_timer_monitoring_window(LPVOID pParam);

LRESULT CALLBACK os_timer_watch_proc(HWND timer_hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
	if (msg == WM_TIMER) {

		switch (wParam) {

		case AIR_CON:// 定刻お部屋温度通知
			printf("AIR_CON_ANNOUNCE\n");
			break;

		case ALERT:    // 人感センサ
			printf("MOTION_ALERT\n");
			break;
		}


	}

	return DefWindowProc(timer_hwnd, msg, wParam, lParam);
}



bool make_massage_window(HINSTANCE hInst) {

	BOOL InitWindowClass(HINSTANCE  hwnd);
	WNDCLASSEX wc = { 0 };

	wc.cbSize = sizeof(WNDCLASSEX);
	wc.lpfnWndProc = os_timer_watch_proc;
	wc.hInstance = hInst;
	wc.lpszClassName = TEXT("lighthouce");

	if (!RegisterClassEx(&wc)) {
		return FALSE;
	}
	return TRUE;
}

HWND setup_massage_window(HINSTANCE  hInst, functions* st_thread) {

	HWND hwnd = CreateWindowEx(
		0,
		TEXT("lighthouce"),
		NULL,
		0,
		0, 0, 0, 0,
		HWND_MESSAGE,
		NULL,
		hInst,
		NULL
	);

	if (hwnd == NULL) {
		return;
	}
	if (st_thread->thread_func.mode == ALERT) {
		SetTimer(hwnd, ALERT, SENNS_COM, NULL);
	}
	else SetTimer(hwnd, AIR_CON, st_thread->thread_func.timer, NULL);
	return hwnd;
}

void message_waiting() {
	MSG msg = { 0 };
	while (GetMessage(&msg, NULL, 0, 0) > 0) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
}

void set_timer_monitoring(functions* st_thread) {
	HINSTANCE hinst = GetModuleHandle(NULL);
	HWND hwnd = { 0 };

	if (!make_massage_window(hinst)) {
		return;
	}
	hwnd = setup_massage_window(hinst, st_thread);

	if (hwnd == NULL) {
		return;
	}
	st_thread->thread_func.windowhnd = hwnd;
	message_waiting();
}

DWORD WINAPI make_timer_monitoring_window(LPVOID pParam) {
	functions* st_thread = (functions*)pParam;
	set_timer_monitoring(st_thread);
	return 0;
}

void init_thread(functions* st_thread) {
	HINSTANCE hinst = GetModuleHandle(NULL);
	HANDLE hThread = CreateThread(NULL, 0, make_timer_monitoring_window, (LPVOID)st_thread, 0, NULL);
}

void close_thread(functions* st_thread) {
	DestroyWindow(st_thread->thread_func.windowhnd);
	st_thread->thread_func.windowhnd = NULL;
}






