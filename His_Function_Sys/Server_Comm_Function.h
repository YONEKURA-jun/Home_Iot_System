#pragma once


#include "Macro_Group.h"
#include "Structure_Group.h"
#include "Thread_Function.h"
#pragma comment(lib, "Ws2_32.lib")
#include <stdio.h>


int  init_web_comm(SOCKET* stream);                                        //サーバーとの通信を確立し、渡された引数にソケットを格納する。
int  format_HTTP_message(char* send_data, char* send_text);                //HTTPプロトコルに適応する形にデータを成型する。
int  send_alarms(SOCKET* stream, char* send_data, sensor_datas data);      //設定した送信先にデータを送信する。                 
int  setup_send_data(int total_len, char* send_data, sensor_datas data);   //送信するデータをモードに対応する形に変更させる。