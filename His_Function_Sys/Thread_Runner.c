#include "Structure_Group.h"
#include "Macro_Group.h"

#include "Serial_Comm_Function.h"
#include "Server_Comm_Function.h"
#include "Logging_Mec.h"

#include "Thread_Function.h"


#include <stdbool.h>



bool make_message_window(HINSTANCE hInst, int window_mode);     //ＯＳタイマーの通知を受け取る為のウインドウを作る。
//作成したウィンドウのセットアップを行う。
HWND setup_message_window(HINSTANCE  hInst, int window_mode, int function_mode, int timer, HWND serv);
void message_waiting();                                         //タイマーが検出されるまでの動作を定めている。
void init_windows(functions* st_thread);                        //ウィンドウの作成から待機状態までが格納されている。
void init_thread(functions* st_thread);                         //サブスレッド・サブウィンドウセットアップ用のラッパー関数
void close_thread(HWND handle);                                 //サブスレッド・サブウィンドウ安全終了用のラッパー関数

//タイマー通知を行うスレッドのセットアップ
DWORD WINAPI make_timer_monitoring_window(LPVOID pParam);


//労働スレッド管理用の、中央管理スレッド
LRESULT CALLBACK os_timer_watch_proc(HWND timer_hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
	//貰った値の判定、サーバースレッドへの発報
	static functions temp = { NULL };
	static int base_param = 0;
	sensor_datas temp_data ;
	HWND temp_handle;
	int motion_sensor_resp = 0;
	LPARAM data_pac = 0;
	WPARAM sub_data_pac = 0;

	switch (msg) {

	case WM_CREATE: {
		temp.window_conf.window_mode = USER_COMM;
		init_thread(&temp);
		break;
	}

	case ROOM_TH_ANNOUNCE:

		temp_data.temphum.humid = (uint16_t)lParam;
		temp_data.temphum.temper = (uint16_t)wParam;

		memcpy(&data_pac, &temp_data.temphum.humid, sizeof(temp_data.temphum.humid));
		memcpy(&sub_data_pac, &temp_data.temphum.temper, sizeof(temp_data.temphum.temper));

		printf("テスト表示湿度%d\n", temp_data.temphum.humid);
		printf("テスト表示温度%d\n", temp_data.temphum.temper);

		PostMessage(temp.thread_inf.server_windowhnd, ROOM_TH_ANNOUNCE, sub_data_pac, data_pac);
		break;

	case USER_ALERT:
		temp_data.motion.motion_sens_param = (uint16_t)lParam;
		printf("テスト表示距離%d\n", temp_data.motion.motion_sens_param);
		if (base_param == 0) {
			base_param = temp_data.motion.motion_sens_param;
			temp.window_conf.window_mode = ERROR_ROGGING;
			init_thread(&temp);
		}
		memcpy(&data_pac, &temp_data.motion.motion_sens_param, sizeof(temp_data.motion.motion_sens_param));

		if (temp_data.motion.motion_sens_param < base_param) {
			PostMessage(temp.thread_inf.server_windowhnd, USER_ALERT, 0, data_pac);
			PostMessage(temp.thread_inf.logging_windohnd, SYSTEM_ALERT, 0, data_pac);
		}
		else if (temp_data.motion.motion_sens_param == base_param) {
			PostMessage(temp.thread_inf.logging_windohnd, BACKUP_FOR_LOG, 0, data_pac);
		}


		break;

	case CLOSE_CONNECTION:
		temp_handle = (HWND)wParam;
		PostMessage(temp.thread_inf.server_windowhnd, CLOSE_CONNECTION, temp.thread_inf.server_windowhnd, 0);
		close_thread(&temp_handle);
		break;
	}
return DefWindowProc(timer_hwnd, msg, wParam, lParam);
}


//イベント駆動方式のサーバー通信労働スレッド
LRESULT CALLBACK ev_drive_server_comm_proc(HWND timer_hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
	HWND temp_handle;
	sensor_datas data;
	SOCKET stream = 0;
	char send_data[FILE_SIZE] = { 0 };



	switch (msg) {
	case USER_ALERT:
		data.mode = ALERT;
		data.motion.motion_sens_param = (int)lParam;

		if (init_web_comm(&stream) == INPUT_CHECK) { return 0; }
		if (send_alarms(&stream, send_data, data) == INPUT_CHECK) { return 0; }
		break;

	case ROOM_TH_ANNOUNCE:
		data.mode = AIR_CON;
		data.temphum.humid = (uint16_t)lParam;
		data.temphum.temper = (uint16_t)wParam;

		if (init_web_comm(&stream) == INPUT_CHECK) { return 0; }
		if (send_alarms(&stream, send_data, data) == INPUT_CHECK) { return 0; }

		break;

	case CLOSE_CONNECTION:
		temp_handle = (HWND)wParam;
		close_thread(temp_handle);
		break;

	}
	return DefWindowProc(timer_hwnd, msg, wParam, lParam);
}


//センサとのシリアル通信を行う労働スレッド
LRESULT CALLBACK serial_comm_proc(HWND timer_hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
	static functions temp = { NULL };
	static bool flag = false;
	sensor_datas temp_data;
	HWND temp_handle;

	LPARAM data_pac = 0;
	WPARAM sub_data_pac = 0;


	if (!flag) {
		init_connection(&temp);
		flag = true;
	}


	switch (msg) {

	case WM_CREATE: {
		CREATESTRUCT* temp_st = (CREATESTRUCT*)lParam;
		temp.thread_inf.management_windowhnd = (HWND)temp_st->lpCreateParams;
		break;
	}

	case WM_TIMER:
		if (wParam == AIR_CON) {
			temp_data.mode = AIR_CON;
			temp.seri_comm_func.mode = AIR_CON;

			send_order(&temp.seri_comm_func);
			receive_data(&temp.seri_comm_func, &temp_data);

			memcpy(&data_pac, &temp_data.temphum.humid, sizeof(temp_data.temphum.humid));
			memcpy(&sub_data_pac, &temp_data.temphum.temper, sizeof(temp_data.temphum.temper));



			PostMessage(temp.thread_inf.management_windowhnd, ROOM_TH_ANNOUNCE, sub_data_pac, data_pac);
		}
		else if (wParam == ALERT) {
			temp_data.mode = ALERT;
			temp.seri_comm_func.mode = ALERT;

			send_order(&temp.seri_comm_func);
			receive_data(&temp.seri_comm_func, &temp_data);

			memcpy(&data_pac, &temp_data.motion.motion_sens_param, sizeof(temp_data.motion.motion_sens_param));

			PostMessage(temp.thread_inf.management_windowhnd, USER_ALERT, 0, data_pac);
		}
		break;

	case CLOSE_CONNECTION:
		temp_handle = (HWND)wParam;
		close_thread(temp_handle);
		break;
	}
	return DefWindowProc(timer_hwnd, msg, wParam, lParam);
}




//エラー発生時に一次保存していたセンサ値の情報をログ化労働スレッド。
LRESULT CALLBACK logging_thread_proc(HWND timer_hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
	static log_datas temp_storage[LOG_DATA_LENGTH] = { 0 };
	static int log_count = 0;

	switch (msg) {
	case SYSTEM_ALERT:
		write_log_file(temp_storage);
		break;
	case BACKUP_FOR_LOG:
		temp_storage[0].sensor_param = lParam;
		get_time(&temp_storage[0].time);
			log_count++;
	}
	return DefWindowProc(timer_hwnd, msg, wParam, lParam);
}









//ＯＳタイマーの通知を受け取る為のウインドウを作る。
bool make_message_window(HINSTANCE hInst, int window_mode) {

	BOOL InitWindowClass(HINSTANCE  hwnd);
	WNDCLASSEX wc = { 0 };
	TCHAR class_name[CLASS_NAME] = { 0 };

	wc.cbSize = sizeof(WNDCLASSEX);
	wc.hInstance = hInst;

	switch (window_mode) {

	case USER_COMM:
		wc.lpfnWndProc = ev_drive_server_comm_proc;
		break;

	case THREAD_MANAGER:
		wc.lpfnWndProc = os_timer_watch_proc;
		break;

	case GET_SENSOR_VALUE:
		wc.lpfnWndProc = serial_comm_proc;
		break;

	case ERROR_ROGGING:
		wc.lpfnWndProc = logging_thread_proc;
		break;
	}

	wsprintf(class_name, TEXT("lighthouce_%d"), window_mode);
	wc.lpszClassName = class_name;

	if (!RegisterClassEx(&wc)) {
		DWORD err = GetLastError();
		printf("Error: %lu\n", err);
		return FALSE;
	}
	return TRUE;
}


//作成したウィンドウのセットアップを行う。
HWND setup_message_window(HINSTANCE  hInst, int window_mode, int function_mode, int timer, HWND handle) {
	TCHAR class_name[CLASS_NAME] = { 0 };
	wsprintf(class_name, TEXT("lighthouce_%d"), window_mode);
	void* param = NULL;

	if (window_mode == GET_SENSOR_VALUE) {
		param = handle;
	}

	HWND hwnd = CreateWindowExW(
		0,
		class_name,
		NULL,
		0,
		0, 0, 0, 0,
		HWND_MESSAGE,
		NULL,
		hInst,
		param
	);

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
	HWND temp_hwnd = { NULL };


	if (!make_message_window(hinst, st_thread->window_conf.window_mode)) {
		return;
	}

	if (st_thread->window_conf.window_mode == GET_SENSOR_VALUE) {
		temp_hwnd = st_thread->thread_inf.management_windowhnd;
	}

	hwnd = setup_message_window(hinst, st_thread->window_conf.window_mode, st_thread->window_conf.function_mode, st_thread->window_conf.timer, temp_hwnd);
	if (hwnd == NULL) {
		return;
	}

	switch (st_thread->window_conf.window_mode) {
	case THREAD_MANAGER:
		st_thread->thread_inf.management_windowhnd = hwnd;
		break;

	case GET_SENSOR_VALUE:
		st_thread->thread_inf.sensor_windowhnd = hwnd;
		break;

	case USER_COMM:
		st_thread->thread_inf.server_windowhnd = hwnd;
		break;

	case ERROR_ROGGING:
		st_thread->thread_inf.logging_windohnd = hwnd;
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
void close_thread(HWND handle) {
	DestroyWindow(handle);
	PostQuitMessage(0);
}






