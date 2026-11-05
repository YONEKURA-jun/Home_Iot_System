#include"protocols.h"
#include <stdio.h>
#include <string.h>

int  HTTP_parser(char* rx_buf);                //受信した情報がHTTP通信かどうかの判定を行う
void HTTP_responder(char* tx_msg);             //送信する前にプロトコルをHTTPに修正する。
void HTTP_get_request_body(char* rx_buf); //受信したHTTPプロトコルのリクエストに付随する、ボディのテキストデータを表示する。



int HTTP_parser(char* rx_buf) {
	char request[REQUEST_SIZE] = { 0 };
	char target[FILE_SIZE] = { 0 };
	int  success = 0;


	success = sscanf(rx_buf, "%15s  %254s", request, target);
	if (success != 2) {
		return 1;
	}
	else   return  success;
}

void HTTP_get_request_body(char* rx_buf) {
	char* body = strstr(rx_buf, "\r\n\r\n");
	if(body == NULL) {
		printf("受信データにボディが確認できませんでした\n");
		return;
	}else{
		body += 4;
		printf("受信: %s\n", body);
	}

}


void HTTP_responder(char* tx_msg) {
	char test[] = "InTopForm";
	int len = (int)strlen(test);
	sprintf(tx_msg,SUCCESS_RESPONSE,len, test);///todo:文字数の割り出し方が力技
}

