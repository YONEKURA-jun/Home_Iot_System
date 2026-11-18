#include "Server_Comm_Function.h"
#include "Thread_Function.h"
#include "Structure_Group.h"


int  init_web_comm(SOCKET* stream);                                        //サーバーとの通信を確立し、渡された引数にソケットを格納する。
int  format_HTTP_message(char* send_data, char* send_text);                //HTTPプロトコルに適応する形にデータを成型する。
int  send_alarms(SOCKET* stream, char* send_data, sensor_datas data);      //設定した送信先にデータを送信する。                 
int  setup_send_data(int total_len, char* send_data, sensor_datas data);   //送信するデータをモードに対応する形に変更させる。


//サーバーとの通信を確立し、渡された引数に加工後のソケットを格納する。
int init_web_comm(SOCKET* stream) {
	WSADATA wsaData;
	struct sockaddr_in socket_data_box;           //ソケット入れる用の構造体宣言・IPv4専用の構造体
	struct sockaddr_in client_data_box;           //接続したクライアントの情報を入れておく用の構造体
	int client_box_len = sizeof(client_data_box);
	int error_code = 0;


	if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
		error_code = WSAGetLastError();
		printf("OSへの要請に失敗 エラーコード: %d\n", error_code);
		return INPUT_CHECK;
	}

	*stream = socket(AF_INET, SOCK_STREAM, 0);
	if (*stream == INVALID_SOCKET) {
		error_code = WSAGetLastError();
		printf("ソケット作成失敗 エラーコード: %d\n", error_code);
		WSACleanup();
		return INPUT_CHECK;
	}



	socket_data_box.sin_family = AF_INET;   //構造体の中にセットアップしている・AF_INET==IPv4使う宣言
	socket_data_box.sin_port = htons(8080); //htonsポート番号のやつ、エンディアンをビッグエンディアンにしてる　　　


	//32ビットの整数型に関数で変換してる    maybe : 外部のフォルダから参照できる様にする。
	socket_data_box.sin_addr.s_addr = inet_addr("127.0.0.1"); //ここにアドレスを書く


	if (connect(*stream, (struct sockaddr*)&socket_data_box, sizeof(socket_data_box)) != 0) {
		error_code = WSAGetLastError();
		printf("ハンドシェイクに失敗 エラーコード: %d\n", error_code);
		closesocket(*stream);
		WSACleanup();
		return INPUT_CHECK;
	}

	return 0;
}



//HTTPプロトコルに適応する形にデータを成型する。
int format_HTTP_message(char* send_data, char* send_text) {
	
	int total_len = snprintf(send_data, TEXT_BASE_COMM, HTTP_REQUEST, "POST",MOCK_SERVER, send_text);
	return total_len;
}

//送信するデータを成型する。
int setup_send_data(int total_len, char* send_data, sensor_datas data) {
	char  send_text[FILE_SIZE] = { 0 };
	float f_temper = 0;
	float f_humid = 0;

	if (data.mode == ALERT) {
		snprintf(send_text, sizeof(send_text), "%d", data.motion.motion_sens_param);
	}
	else {
		f_temper = (float)data.temphum.temper / 10;
		f_humid = (float)data.temphum.humid / 10;
		snprintf(send_text, sizeof(send_text), "%.1f-%.1f", f_temper, f_humid);
	}

	total_len = format_HTTP_message(send_data, send_text);

	return total_len;
}


//設定した送信先にデータを送信する。
int  send_alarms(SOCKET* stream, char* send_data, sensor_datas data) {
	int total_len = 0;


	total_len = setup_send_data(total_len, send_data, data);

	if (send(*stream, send_data, total_len, 0) == SOCKET_ERROR) {
		int error_code = WSAGetLastError();
		printf("データの送信に失敗 エラーコード: %d\n", error_code);
		closesocket(*stream);
		WSACleanup();
		return INPUT_CHECK;
	}
	return 0;
}

