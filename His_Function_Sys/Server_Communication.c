#include "Server_Comm_Function.h"


void init_web_comm();//通信を確立し、HTTPプロトコルで情報を送信する


void init_web_comm() {
		WSADATA wsaData;
		SOCKET mock_stream;                           //生ソケット
		struct sockaddr_in socket_data_box;           //ソケット入れる用の構造体宣言・IPv4専用の構造体
		struct sockaddr_in client_data_box;           //接続したクライアントの情報を入れておく用の構造体
		int client_box_len = sizeof(client_data_box);
		int error_code = 0;

		if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
			error_code = WSAGetLastError();
			printf("OSへの要請に失敗 エラーコード: %d\n", error_code);
			return;
		}
		mock_stream = socket(AF_INET, SOCK_STREAM, 0);
		if (mock_stream == INVALID_SOCKET) {
			error_code = WSAGetLastError();
			printf("ソケット作成失敗 エラーコード: %d\n", error_code);
			WSACleanup();
			return;
		}

		socket_data_box.sin_family = AF_INET;//構造体の中にセットアップしている・AF_INET==IPv4使う宣言
		socket_data_box.sin_port = htons(8080);//htonsポート番号のやつ、エンディアンをビッグエンディアンにしてる　　　　　　　　　　　　　　　　　　
		socket_data_box.sin_addr.s_addr = inet_addr("127.0.0.1"); //ここにアドレスを書く,32ビットの整数型に関数で変換してるmaybe : ここを手入力か外部のフォルダから参照できる様にする。

		
		if (connect(mock_stream, (struct sockaddr*)&socket_data_box, sizeof(socket_data_box)) != 0) {
			error_code = WSAGetLastError();
			printf("ハンドシェイクに失敗 エラーコード: %d\n", error_code);
			closesocket(mock_stream);
			WSACleanup();
			return;
		}


		
		//////////////////////////
		char test[255] = { 0 };
		char body[] = "temp\n";
		int len = (int)strlen(body);
		snprintf(test, sizeof(test), HTTP_HEADER,len, body);	


		int body_len = (int)strlen(body);
		int total_len = snprintf(test, sizeof(test), HTTP_HEADER, body_len, body);
		///////////////////////////

		if (send(mock_stream, test, total_len, 0) ==SOCKET_ERROR) {
			error_code = WSAGetLastError();
			printf("データの送信に失敗 エラーコード: %d\n", error_code);
			closesocket(mock_stream);
			WSACleanup();
			return;
		}
		closesocket(mock_stream);
		WSACleanup();
	}


