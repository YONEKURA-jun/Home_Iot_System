#pragma once


#include "Macro_group.h"
#include "Function_Handle_Group.h"
#include "Thread_Function.h"
#pragma comment(lib, "Ws2_32.lib")
#include <stdio.h>


void init_web_comm();//通信を確立し、HTTPプロトコルで情報を送信する
