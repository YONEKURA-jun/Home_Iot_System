#pragma once

#define  SENNS_COM 1000
#define  ONE_DAY 864000000000ULL
enum TIMER_ID {
	AIR_CON = 1,
	ALERT = 2,
};


bool make_massage_window(HINSTANCE hInst);                        //ＯＳタイマーの通知を受け取る為のウインドウを作る。
HWND setup_massage_window(HINSTANCE hInst, functions* st_thread); //作成したウィンドウのセットアップを行う。
void message_waiting();                                           //タイマーが検出されるまでの動作を定めている。
void set_timer_monitoring(functions* st_thread);                  //検出の要請から待機状態までが格納されている。
void init_thread(functions* st_thread);                           //サブスレッド・サブウィンドウセットアップ用のラッパー関数
void close_thread(functions* st_thread);                          //未実装　作成中