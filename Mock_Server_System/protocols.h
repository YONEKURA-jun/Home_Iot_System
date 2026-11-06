#pragma once
#define _CRT_SECURE_NO_WARNINGS

#include <time.h>

#define SUCCESS_RESPONSE "HTTP/1.1 200 OK\r\n" \
                         "Content-Type: text/plain; charset=utf-8\r\n" \
                         "Content-Length: %d\r\n" \
                         "Connection: close\r\n" \
                         "\r\n" \
                         "%s"

#define TEXT_BASE_COMM 4096 //4キロバイトで余剰を取る
#define REQUEST_SIZE 16      //既定の文字数、念の為２の倍数で大き目に
#define FILE_SIZE 255       //unsigned char の最大値


typedef struct {
	int sens_val;
	int data_handling;
	int count;
}temp_recode;

enum data_handling_mode {
	LOG_DISPLAY,
	LOG_IMPORT,
};

int  HTTP_parser(char* rx_buf, temp_recode* temp_log);             //送信されてきた情報がHTTP通信かどうかの判定を行う
void HTTP_responder(char* tx_msg, temp_recode* temp_log);          //送信する前にプロトコルをHTTPに修正する。
void HTTP_get_request_body(char* rx_buf, temp_recode* temp_log);   //受信したHTTPプロトコルのリクエストに付随する、ボディのテキストデータを表示する。
