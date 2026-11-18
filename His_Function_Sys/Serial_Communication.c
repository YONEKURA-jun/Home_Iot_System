#include "Structure_Group.h"
#include "Macro_Group.h"
#include "Serial_Comm_Function.h"
#include "Thread_Function.h"

void init_connection(functions* handles);                         //シリアル通信機能のセットを行う。
void send_order(seri_comms* temp);                                //設定に従い指定したデータを送信する。
void receive_data(seri_comms* temp, sensor_datas* temp_data);        //データを受信する。
void close_connection(functions* handles);                        //送受信バッファの情報を消去し、ハンドルを開放する。
void reset_client(functions* handles);                            //接続されているクライアントに再起動の信号を送る


//シリアル通信機能のセットを行う。
void init_connection(functions* handles) {
	HANDLE client;

	client = CreateFileA(
		"COM9",
		GENERIC_READ | GENERIC_WRITE,
		0,
		NULL,
		OPEN_EXISTING,
		0,
		NULL
	);
	if (client == INVALID_HANDLE_VALUE) {
		return;
	}

	DCB dcb = { 0 };
	dcb.DCBlength = sizeof(DCB);
	GetCommState(client, &dcb);
	dcb.BaudRate = CBR_9600;
	dcb.ByteSize = 8;
	dcb.StopBits = ONESTOPBIT;
	dcb.fDtrControl = DTR_CONTROL_DISABLE;//この一文で明示的に指示されないDTRに対する動作を停止
	SetCommState(client, &dcb);

	EscapeCommFunction(client, CLRDTR);//ポートに待機状態を明示的に指示する事で安定

	COMMTIMEOUTS time_out = { 0 };
	GetCommTimeouts(client, &time_out);
	time_out.ReadIntervalTimeout = 50;
	time_out.ReadTotalTimeoutMultiplier = 1;
	time_out.ReadTotalTimeoutConstant = 1000;

	time_out.WriteTotalTimeoutMultiplier = 0;
	time_out.WriteTotalTimeoutConstant = 1000;

	SetCommTimeouts(client, &time_out);

	handles->seri_comm_func.seri_commhandle = client;
}


// 設定に従い指定したデータを送信する。
void send_order(seri_comms* temp) {
	uint8_t order[1] = { temp->mode };
	DWORD result = 0;


	if (temp->seri_commhandle != NULL &&
		temp->seri_commhandle != INVALID_HANDLE_VALUE) {
		WriteFile(temp->seri_commhandle, order, 1, &result, NULL);
		if (result == 1) {
			printf("\n");
		}
		else {
			printf("エラー: %d\n", GetLastError());
		}
	}
	else printf("エラー: ハンドル取得失敗");;


}

//データを受信する。
void receive_data(seri_comms* temp, sensor_datas* temp_data) {
	DWORD result = 0;
	char answer[LOG_SIZE];
	answer[LOG_SIZE - 1] = '\0';

	float humid = 0;
	float temper = 0;

	memset(answer, 0, sizeof(answer));

	if (temp->seri_commhandle != NULL &&
		temp->seri_commhandle != INVALID_HANDLE_VALUE) {

		if (ReadFile(temp->seri_commhandle, answer, sizeof(answer), &result, NULL) != 0) {
			if (result > 0) {

				switch (temp->mode) {
				case AIR_CON:
					if (sscanf(answer, "humid:%f-temper:%f", &humid, &temper) == 2) {
						printf("受信データ -> 湿度: %.1f, 温度: %.1f\n", humid, temper);
						temp_data->temphum.humid = ((uint16_t)(humid*10));
						temp_data->temphum.temper = ((uint16_t)(temper*10));
					}
					else { printf("失敗. 受信生データ: %s\n", answer); }
					break;
				case ALERT:
					temp_data->motion.motion_sens_param = (int)answer[0];
					break;
				}
			}
			else printf("エラー番号: %d\n", GetLastError());
		}
	}
}

//送受信バッファの情報を消去した後、構造体に保持されている情報を初期化する。
void close_connection(functions* handles) {
	if (handles->seri_comm_func.seri_commhandle != NULL &&
		handles->seri_comm_func.seri_commhandle != INVALID_HANDLE_VALUE) {

		reset_client(handles);
		PurgeComm(handles->seri_comm_func.seri_commhandle, PURGE_RXCLEAR);
		PurgeComm(handles->seri_comm_func.seri_commhandle, PURGE_TXCLEAR);
		CloseHandle(handles->seri_comm_func.seri_commhandle);
	}
}

//接続されているクライアントに再起動の信号を送る
void reset_client(functions* handles) {
	if (handles == NULL ||
		handles->seri_comm_func.seri_commhandle == NULL ||
		handles->seri_comm_func.seri_commhandle == INVALID_HANDLE_VALUE) {
		return;
	}
	HANDLE client = handles->seri_comm_func.seri_commhandle;

	EscapeCommFunction(client, SETDTR);
	Sleep(100);
	EscapeCommFunction(client, CLRDTR);
	Sleep(1500);
}