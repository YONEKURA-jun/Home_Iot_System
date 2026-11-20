#pragma once
#include "Macro_Group.h"

#include <Windows.h>
#include <stdbool.h>
#include <stdint.h>
#include <time.h>


typedef struct window_config {
	int function_mode;
	int window_mode;
	int timer;
}config;

typedef struct thlead_Info {
	HWND logging_windohnd;
	HWND sensor_windowhnd;
	HWND server_windowhnd;
	HWND management_windowhnd;
}th_infos;



typedef struct serial_communication_function {
	int    mode;
	HANDLE seri_commhandle;
}seri_comms;


typedef struct {
	int motion_sens_param;
} motion_sens_data;


 typedef struct {
	 uint16_t temper;
	 uint16_t humid;
} temp_hum_sens_data;

 typedef struct {
	 int sensor_param;
	 struct tm time;
 }log_datas;


typedef struct {
	int mode;
	motion_sens_data motion;
	temp_hum_sens_data temphum;
}sensor_datas;


typedef struct function_struct {
	config window_conf;
	seri_comms  seri_comm_func;
	th_infos thread_inf;
}functions;