#pragma once
#include "Macro_group.h"

#include <Windows.h>
#include <stdbool.h>


typedef struct window_config {
	int function_mode;
	int window_mode;
	int timer;
}config;

typedef struct thlead_Info {
	HWND sensor_windowhnd;
	HWND server_windowhnd;
	HWND management_windowhnd;
}th_infos;



typedef struct serial_communication_function {
	int    mode;
	HANDLE seri_commhandle;
}seri_comms;

typedef struct {
	int sens_param;
	int mode;
} sens_data;

typedef struct function_struct {
	config window_conf;
	seri_comms  seri_comm_func;
	th_infos thread_inf;
}functions;