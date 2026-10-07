#pragma once
#include <Windows.h>
#include <stdbool.h>


typedef struct thread_function {
	int mode;
	int timer;
	HWND windowhnd;
}thread;


typedef struct function_struct {
	thread thread_func;
}functions;