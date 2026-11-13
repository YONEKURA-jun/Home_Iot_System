#pragma once
#include <stdint.h>
#include <stdio.h>

void init_connection(functions* handles);                          //シリアル通信機能のセットを行う。
void send_order( seri_comms* temp, WPARAM wParam);                 //設定に従い指定したデータを送信する。
void receive_data(seri_comms* temp, uint8_t* motion_sensor_resp);  //データを受信する。
void close_connection(functions* handles);                         //送受信バッファの情報を消去し、ハンドルを開放する。
void reset_client(functions* handles);                             //接続されているクライアントに再起動の信号を送る
