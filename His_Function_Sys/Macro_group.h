#pragma once

#define _CRT_SECURE_NO_WARNINGS

#define INPUT_CHECK -1
#define MORNING 0
#define AFTERNOON 2359


#define LOG_SIZE 64

#define SENNS_COM 2000         //test speed
#define ONE_DAY 864000000000ULL

#define ROOM_TH_ANNOUNCE       (WM_APP + 1)
#define USER_ALERT             (WM_APP + 2)
#define CLOSE_CONNECTION       (WM_APP + 3)
#define BACKUP_FOR_LOG         (WM_APP + 4)
#define SYSTEM_ALERT           (WM_APP + 5)


#define HTTP_RESPONSE    "HTTP/1.1 200 OK\r\n" \
                         "Content-Type: text/plain; charset=utf-8\r\n" \
                         "Content-Length: %d\r\n" \
                         "Connection: close\r\n" \
                         "\r\n" \
                         "%s"

#define HTTP_REQUEST     "%s /index.html HTTP/1.1\r\n"\
                         "HOST: %s\r\n"\
                         "User-Agent: Mozilla/5.0\r\n"\
                         "\r\n" \
                         "%s"
                          
#define MOCK_SERVER      "127.0.0.1"


#define TEXT_BASE_COMM 4096 //4キロバイトで余剰を取る
#define REQUEST_SIZE 8      //既定の文字数、念の為２の倍数で大き目に
#define FILE_SIZE 255       //unsigned char の最大値

#define CLASS_NAME 64       //２の倍数で余裕を持ったバッファ設定のサイズ

#define TH_DATA_BUF_SIZE 5  //三桁から小数点一桁まで
#define LOG_DATA_LENGTH 10  //暫定、センサや使用想定により変更する


