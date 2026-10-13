#include"protocols.h"
#include <stdio.h>


int  HTTP_perser(char* rx_buf);    //受信した情報がHTTP通信かどうかの判定を行う
void HTTP_responder(char* tx_msg); //送信する前にプロトコルをHTTPに修正する。




int HTTP_perser(char* rx_buf) {
	char request[REQUEST_SIZE] = { 0 };
	char target[FILE_SIZE] = { 0 };
	int  success = 0;


	success = sscanf(rx_buf, "%7s  %254s", request, target);
	if (success != 2) {
		return 1;
	}
	else   return  success;
}

void HTTP_responder(char* tx_msg) {
	char test[] = "InTopForm";
	sprintf(tx_msg,SUCCESS_RESPONSE,9/*渡す文字数*/, test);///todo:文字数の割り出し方が力技
}

