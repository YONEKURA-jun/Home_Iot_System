#include "Function_Handle_Group.h"
#include "Macro_group.h"
#include "Serial_Comm_Function.h"
#include "Thread_Function.h"

#include <stdbool.h>



bool make_message_window(HINSTANCE hInst, int window_mode);                                 //ＯＳタイマーの通知を受け取る為のウインドウを作る。
HWND setup_message_window(HINSTANCE  hInst, int window_mode, int function_mode, int timer); //作成したウィンドウのセットアップを行う。
void message_waiting();                                                                     //タイマーが検出されるまでの動作を定めている。
void init_windows(functions* st_thread);                                                    //ウィンドウの作成から待機状態までが格納されている。
void init_thread(functions* st_thread);                                                     //サブスレッド・サブウィンドウセットアップ用のラッパー関数
void close_thread(functions* st_thread);                                                    //サブスレッド・サブウィンドウ安全終了用のラッパー関数

//タイマー通知を行うスレッドのセットアップ
DWORD WINAPI make_timer_monitoring_window(LPVOID pParam);


//OSタイマー通知によるクライアントとのシリアル通信スレッド
LRESULT CALLBACK os_timer_watch_proc(HWND timer_hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
	static functions temp = { NULL };
	static bool flag = false;
	int motion_sensor_resp = 0;

	if (!flag) {
		init_connection(&temp);
		flag == true;
	}


	switch (msg) {
	
	case WM_TIMER: {
		if (wParam == AIR_CON) {
			printf("AIR_CON_ANNOUNCE\n");

		}
		else if (wParam == ALERT) {
			send_order(&temp.seri_comm_func, wParam);
			receive_data(&temp.seri_comm_func, &motion_sensor_resp);
			printf("test:%d\n", motion_sensor_resp);
			if (motion_sensor_resp == 0) {
				PostMessage(temp.thread_inf.server_windowhnd, WM_APP + 2, 0, 0);
			}

		}
		break;
	}
	
	case WM_SERVER_HWND_REGISTER:{
		temp.thread_inf.server_windowhnd = (HWND)wParam;
		break;
	}
	
	case WM_CLOSE_CONNECTION: {
		close_connection(&temp);
		break;
	}
	
	case WM_NOTIFY_SERVER: {////test
		PostMessage(temp.thread_inf.server_windowhnd, WM_APP + 2, 0, 0);
		break;
	}
	
	}
	return DefWindowProc(timer_hwnd, msg, wParam, lParam);
}


//イベント駆動方式のサーバー通信スレッド
LRESULT CALLBACK ev_drive_server_comm_proc(HWND timer_hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
	if (msg == WM_APP + 2) {
		printf("testsubThlead: ev_drive_server_comm_proc\n");
	}
	return DefWindowProc(timer_hwnd, msg, wParam, lParam);
}

//ＯＳタイマーの通知を受け取る為のウインドウを作る。
bool make_message_window(HINSTANCE hInst, int window_mode) {

	BOOL InitWindowClass(HINSTANCE  hwnd);
	WNDCLASSEX wc = { 0 };
	TCHAR class_name[64] = { 0 };

	wc.cbSize = sizeof(WNDCLASSEX);
	wc.hInstance = hInst;

	switch (window_mode) {

	case SERVER_COMM:
		wc.lpfnWndProc = ev_drive_server_comm_proc;
		break;

	case GET_SENSOR_VALUE:
		wc.lpfnWndProc = os_timer_watch_proc;
		break;
	}


	wsprintf(class_name, TEXT("lighthouce_%d"), window_mode);///////////
	wc.lpszClassName = class_name;

	if (!RegisterClassEx(&wc)) {
		DWORD err = GetLastError();
		printf("Error: %lu\n", err);
		return FALSE;
	}
	return TRUE;
}


//作成したウィンドウのセットアップを行う。
HWND setup_message_window(HINSTANCE  hInst, int window_mode, int function_mode, int timer) {
	TCHAR class_name[64] = { 0 };
	wsprintf(class_name, TEXT("lighthouce_%d"), window_mode);


	HWND hwnd = CreateWindowEx(
		0,
		class_name,
		NULL,
		0,
		0, 0, 0, 0,
		HWND_MESSAGE,
		NULL,
		hInst,
		NULL
	);
	if (hwnd == NULL) {
		return NULL;
	}

	if (window_mode == GET_SENSOR_VALUE) {
		SetTimer(hwnd, function_mode, timer, NULL);
	}
	return hwnd;
}

//タイマーが検出されるまでの動作を定めている。
void message_waiting() {
	MSG msg = { 0 };
	while (GetMessage(&msg, NULL, 0, 0) > 0) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
}

//ウィンドウの作成から待機状態までが格納されている。
void init_windows(functions* st_thread) {
	HINSTANCE hinst = GetModuleHandle(NULL);
	HWND hwnd = { NULL };
	if (!make_message_window(hinst, st_thread->window_conf.window_mode)) {
		return;
	}

	hwnd = setup_message_window(hinst, st_thread->window_conf.window_mode, st_thread->window_conf.function_mode, st_thread->window_conf.timer);
	if (hwnd == NULL) {
		return;
	}

	switch (st_thread->window_conf.window_mode) {
	case SERVER_COMM:
		st_thread->thread_inf.server_windowhnd = hwnd;
		PostThreadMessage(st_thread->thread_inf.main_threadid, WM_APP + 1, 0, 0);
		break;

	case GET_SENSOR_VALUE:
		st_thread->thread_inf.windowhnd = hwnd;
		PostThreadMessage(st_thread->thread_inf.main_threadid, WM_APP + 1, 0, 0);
		break;
	}

	message_waiting();
}

//タイマー通知を行うスレッドのセットアップ
DWORD WINAPI make_timer_monitoring_window(LPVOID pParam) {
	functions* st_thread = (functions*)pParam;
	init_windows(st_thread);
	return 0;
}

//サブスレッド・サブウィンドウセットアップ用のラッパー関数
void init_thread(functions* st_thread) {
	HINSTANCE hinst = GetModuleHandle(NULL);
	HANDLE hThread = CreateThread(NULL, 0, make_timer_monitoring_window, (LPVOID)st_thread, 0, NULL);
	if (hThread == NULL) {
		printf("CreateThread失敗 Error=%lu\n", GetLastError());
	}

}

//サブスレッド・サブウィンドウ安全終了用のラッパー関数
void close_thread(functions* st_thread) {
	reset_client(st_thread);
	DestroyWindow(st_thread->thread_inf.windowhnd);
	DestroyWindow(st_thread->thread_inf.server_windowhnd);
	st_thread->thread_inf.windowhnd = NULL;
	st_thread->thread_inf.server_windowhnd = NULL;
}






