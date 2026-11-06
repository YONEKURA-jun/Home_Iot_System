
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#include <time.h>

#include "protocols.h"

#pragma comment(lib, "ws2_32.lib")




int main() {
	WSADATA wsaData;
	SOCKET mock_stream;                           //生ソケット
	struct sockaddr_in socket_data_box;           //ソケット入れる用の構造体宣言・IPv4専用の構造体
	struct sockaddr_in client_data_box;           //接続したクライアントの情報を入れておく用の構造体
	int client_box_len = sizeof(client_data_box);


	if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
		return 1;
	}
	mock_stream = socket(AF_INET, SOCK_STREAM, 0);
	if (mock_stream == INVALID_SOCKET) {
		int error_code = WSAGetLastError();
		printf("ソケット作成失敗 エラーコード: %d\n", error_code);
		WSACleanup();
		return 1;
	}
	socket_data_box.sin_family = AF_INET;//構造体の中にセットアップしている・AF_INET==IPv4使う宣言
	socket_data_box.sin_port = htons(8080);//htonsポート番号のやつ、エンディアンをビッグエンディアンにしてる
	socket_data_box.sin_addr.s_addr = INADDR_ANY;//なんでも受け入れる設定

	bind(mock_stream, (struct sockaddr*)&socket_data_box, sizeof(socket_data_box));//第二引数で基本的な構造体にキャストする。

	listen(mock_stream, SOMAXCONN);//ソケットを受信状態に


	printf("ーーーー待機開始ーーーー\n");
	while (1) {


		/*個別通信用ハンドルの獲得*/
		SOCKET client_stream = accept(mock_stream, (struct sockaddr*)&client_data_box, &client_box_len);

		if (client_stream == INVALID_SOCKET) {
			int error_code = WSAGetLastError();
			printf("accept失敗 エラーコード: %d\n", error_code);
			closesocket(mock_stream);
			WSACleanup();
			return 1;
		}
		printf("接続が確立\n");


		int character_count = 0;
		char rx_buf[TEXT_BASE_COMM] = { 0 };


		character_count = recv(client_stream, rx_buf, sizeof(rx_buf) - 1, 0);//先ずこれでデータを受信する
		if (character_count > 0) {//成功数で安全チェック
			rx_buf[character_count] = '\0';//改行付け足し
		}
		else {
			printf("受信失敗\n");
			closesocket(client_stream);
			WSACleanup();
			return 1;
		}

		char tx_msg[TEXT_BASE_COMM] = { 0 };
		int success_count = 0;


		///////////////////////////
		static temp_recode temp_log[10] = { 0 };

		success_count = HTTP_parser(rx_buf, temp_log);
		if (success_count != 2) {
			closesocket(client_stream);
			printf("試験表示　：HTTP形式での受信関数が失敗\n");
			WSACleanup();
			return 1;
		}

		HTTP_get_request_body(rx_buf,temp_log);



		HTTP_responder(tx_msg, temp_log);
		if (send(client_stream, tx_msg, strlen(tx_msg), 0) == -1) {
			printf("送信失敗\n");
		}
		else printf("送信確立\n");


		////////////////////////////


		closesocket(client_stream);
		//closesocket(mock_stream);
		//WSACleanup();
	}
	return 0;
}
