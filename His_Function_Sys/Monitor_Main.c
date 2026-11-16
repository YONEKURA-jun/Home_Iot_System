#include "Macro_group.h"
#include "Function_Handle_Group.h"

#include "Thread_Function.h"
#include "Serial_Comm_Function.h"
#include "Server_Comm_Function.h"

#include <stdio.h>
#include <stdbool.h>



void use_function_setup(functions* handles);     //各サブスレッドの準備関数を走らせる。
void use_function_close(functions* handles);     ////確保した機能の停止・開放の指示を送る。
int input_check(int lowest, int highest);        //上下限のある入力の際に入力内容が範囲内かチェックする。
DWORD calculate_wait_time_ms(int set_time);      //タイマー設定の値を計算する関数



int main(void) {
	int choice = 0;
	functions temp_handles = { 0 };
	temp_handles.window_conf.window_mode = THREAD_MANAGER;
	use_function_setup(&temp_handles);


	
	
	printf("1:温湿定刻アナウンス\n");
	printf("2:人感アラート機能\n");
	printf("その他:終了\n");

	choice = input_check(AIR_CON, ALERT);
	if (choice == INPUT_CHECK) {
		printf("不正入力\n");
		return 0;
	}
	rewind(stdin);
	temp_handles.window_conf.function_mode = choice;
	


	if (choice == AIR_CON) {
		printf("アナウンス時刻を２４時間標記四桁で設定\n");
		printf("午前零時：００００　・　午後零時１２００\n");

		int set_time = 0;
		int processed_time = 0;

		set_time = input_check(MORNING, AFTERNOON);
		if (set_time == INPUT_CHECK) {
			printf("不正入力\n");
			return 0;
		}
		else {
			processed_time = calculate_wait_time_ms(set_time);
			if (processed_time == INPUT_CHECK) {
				return 0;
			}
			temp_handles.window_conf.timer = processed_time;
			temp_handles.window_conf.window_mode = GET_SENSOR_VALUE;
		}
	}
	else if (choice == ALERT) {
		temp_handles.window_conf.timer = SENNS_COM;
		temp_handles.window_conf.window_mode = GET_SENSOR_VALUE;
	}

	use_function_setup(&temp_handles);
	
	bool end_flag = false;
	while (end_flag == false) {
		printf("エンターを押すと終了\n");
		(void)getchar();
		end_flag = true;
	};
	
	printf("テスト表示timer%d\n", (temp_handles.window_conf.timer / 1000));//試験用
	use_function_close(&temp_handles);
	reset_client(&temp_handles);
	return 0;
}

//各機能に合わせたサブスレッドの準備関数を走らせる。
void use_function_setup(functions* handles) {
	init_thread(handles);
}

//確保した機能の停止・開放の指示を送る。
void use_function_close(functions* handles) {
	PostMessage(handles->thread_inf.management_windowhnd, CLOSE_CONNECTION, handles->thread_inf.management_windowhnd, 0);
	PostMessage(handles->thread_inf.server_windowhnd, CLOSE_CONNECTION, handles->thread_inf.server_windowhnd, 0);
	PostMessage(handles->thread_inf.sensor_windowhnd, CLOSE_CONNECTION, handles->thread_inf.sensor_windowhnd, 0);
}

//上下限のある入力の際に入力内容が範囲内かチェックする。
int input_check(int lowest, int highest) {
	int button;
	int input_check;

	input_check = scanf_s("%d", &button);
	rewind(stdin);
	int scan_check = (input_check != 1);
	int numbers_check = (button < lowest || highest < button);


	if (scan_check || numbers_check) {
		button = INPUT_CHECK;
	}
	return(button);
}

//タイマー設定の値を計算する関数
DWORD calculate_wait_time_ms(int target_time) {
	SYSTEMTIME st_now, st_target;
	FILETIME ft_now, ft_target;
	ULARGE_INTEGER ui_now, ui_target;


	WORD hour = (WORD)(target_time / 100);
	WORD minute = (WORD)(target_time % 100);


	GetLocalTime(&st_now);

	st_target = st_now;
	st_target.wHour = hour;
	st_target.wMinute = minute;
	st_target.wSecond = 0;
	st_target.wMilliseconds = 0;

	if (!SystemTimeToFileTime(&st_now, &ft_now) ||
		!SystemTimeToFileTime(&st_target, &ft_target)) {
		return 0;
	}

	ui_now.LowPart = ft_now.dwLowDateTime;
	ui_now.HighPart = ft_now.dwHighDateTime;
	ui_target.LowPart = ft_target.dwLowDateTime;
	ui_target.HighPart = ft_target.dwHighDateTime;

	if (ui_target.QuadPart > ui_now.QuadPart) {
		ULONGLONG diff100ns = ui_target.QuadPart - ui_now.QuadPart;
		target_time = (DWORD)(diff100ns / 10000);
		return target_time;
	}
	else {
		ULONGLONG diff100ns = (ui_target.QuadPart + ONE_DAY) - ui_now.QuadPart;
		target_time = (DWORD)(diff100ns / 10000);
		printf("明日のアラームとして設定しました\n");
		return target_time;
	}


	return INPUT_CHECK;
}

