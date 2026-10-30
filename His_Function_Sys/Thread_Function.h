#pragma once

enum FUNCTION_ID {
	AIR_CON = 1,
	ALERT = 2,
};
enum WINDOW_MODE {
	SERVER_COMM,
	GET_SENSOR_VALUE,
};


bool make_message_window(HINSTANCE hInst ,int window_mode);                                  //ＯＳタイマーの通知を受け取る為のウインドウを作る。
HWND setup_message_window(HINSTANCE  hInst ,int window_mode ,int function_mode ,int timer);  //作成したウィンドウのセットアップを行う。
void message_waiting();                                                                      //タイマーが検出されるまでの動作を定めている。
void init_windows(functions* st_thread);                                                     //検出の要請から待機状態までが格納されている。
void init_thread(functions* st_thread);                                                      //サブスレッド・サブウィンドウセットアップ用のラッパー関数
void close_thread(functions* st_thread);                                                     //サブスレッド・サブウィンドウ安全終了用のラッパー関数