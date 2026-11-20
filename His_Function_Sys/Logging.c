
#include "Macro_Group.h"
#include "Structure_Group.h"
#include "Logging_mec.h"

#include <time.h>
#include <stdio.h>

void write_log_file(log_datas* temp); //対象の情報を外部フォルダに書き込む。
void get_time(log_datas* temp);       //現在時刻を取得する


//対象の情報を外部フォルダに書き込む。
void write_log_file(log_datas* temp) {
	FILE* fp;

	if (temp == NULL) { return; }

	fp = fopen("Error_Log.txt", "a");
	if (fp == NULL) {
		return;
	}
	get_time(temp);
	fprintf(fp, "%02d-%02d %02d:%02d:%02d, sensor=%d\n",
		temp->time.tm_mon+1, 
		temp->time.tm_mday, 
		temp->time.tm_hour,
		temp->time.tm_min,
		temp->time.tm_sec,
		temp->sensor_param);
	fclose(fp);
}

//現在時刻を取得する
void get_time(log_datas* temp) {
	if (temp == NULL) { return; }
	time_t now = time(NULL);
	struct tm* tm_ptr = localtime(&now);
	if (tm_ptr != NULL) {
		temp->time = *tm_ptr;
	}
}