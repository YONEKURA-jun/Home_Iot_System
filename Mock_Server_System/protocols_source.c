#include"protocols.h"
#include <stdio.h>
#include <string.h>

int  HTTP_parser(char* rx_buf ,temp_recode* temp_log);            //受信した情報がHTTP通信かどうかの判定を行う
void HTTP_responder(char* tx_msg ,temp_recode* temp_log);        //送信する前にプロトコルをHTTPに修正する。
void HTTP_get_request_body(char* rx_buf ,temp_recode* temp_log); //受信したHTTPプロトコルのリクエストに付随する、ボディのテキストデータを表示する。



int HTTP_parser(char* rx_buf, temp_recode* temp_log) {
	char request[REQUEST_SIZE] = { 0 };
	char target[FILE_SIZE] = { 0 };
	int  success = 0;


	success = sscanf(rx_buf, "%15s  %254s", request, target);
	if (success != 2) {
		return 1;
	}
	else {
		if (request[0] == 'G') {
			temp_log[0].data_handling = LOG_DISPLAY;
		}
		else if (request[0] == 'P') {
			temp_log[0].data_handling = LOG_IMPORT;
		}
	
	}   return  success;
}

void HTTP_get_request_body(char* rx_buf, temp_recode* temp_log) {
	char* body = strstr(rx_buf, "\r\n\r\n");
	if(body == NULL) {
		printf("受信データにボディが確認できませんでした\n");
		return;
	}else{
		body += 4;
		printf("受信: %s\n", body);
		temp_log[temp_log[0].count].sens_val = atoi(body);
		temp_log[0].count =(temp_log[0].count + 1) % 10;
	}
}


void HTTP_responder(char* tx_msg, temp_recode* temp_log) {
	char answer[TEXT_BASE_COMM] = { 0 };
	char temp_buf[TEXT_BASE_COMM] = { 0 };
	int len = 0;

	if (temp_log->data_handling == LOG_IMPORT) {
		sprintf(answer, " %d", temp_log->sens_val);
		int len = (int)strlen(answer);
		sprintf(tx_msg, SUCCESS_RESPONSE, len, answer);
	}
	else {
		for (int i = 0; i < temp_log[0].count; i++) {
			sprintf(temp_buf, " %d", temp_log[i].sens_val);
			strncat(answer, temp_buf, sizeof(answer) - strlen(answer) - 1);
		}
		len = (int)strlen(answer);
		sprintf(tx_msg, SUCCESS_RESPONSE, len, answer);
	}
}

