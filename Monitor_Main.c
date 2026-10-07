#define _CRT_SECURE_NO_WARNINGS


#include "Function_Handle_Group.h"
#include "Thread_Function.h"

#include <stdio.h>
#include <stdbool.h>

#define INPUT_CHECK -1
#define MORNING 0
#define AFTERNOON 2400



void use_function_setup(functions* handles); //機能の準備をさせるラッパー関数
int input_check(int lowest, int highest);    //上下限のある入力の際に入力内容が範囲内かチェックする。


void main(void) {
	int choice = 0;
	functions temp_handles = { 0 };


	printf("1:温湿定刻アナウンス\n");
	printf("2:人感アラート機能\n");
	printf("その他:終了\n");

	choice = input_check(AIR_CON, ALERT);
	if (choice == INPUT_CHECK) {
		printf("不正入力\n");//通信操作導入時は処理を追加
		return;
	}
	rewind(stdin);
	if (choice == AIR_CON) {
		printf("アナウンス時刻を２４時間標記四桁で設定\n");
		printf("午前零時：００００　・　午後零時１２００\n"); ///////////////////////////////todo:時間系の設定は暫定、サーバが仕上がってから取り掛かる事とす
		int set_timer = 0;
		set_timer = input_check(MORNING, AFTERNOON);
		if (choice == INPUT_CHECK) {
			printf("不正入力\n");//通信操作導入時は処理を追加
			return;
		}
		else temp_handles.thread_func.timer = set_timer;
	}
	else  temp_handles.thread_func.mode = choice;

	use_function_setup(&temp_handles);


	bool end_flag = false;

	while (end_flag == false) {
		printf("キーボードを押すと終了\n");
		(void)getchar();
		end_flag = true;
	};

	printf("hello");
	return;
}

//各種機能系の準備関数を走らせる。
void use_function_setup(functions* handles) {
	init_thread(handles);
}

//上下限のある入力の際に入力内容が範囲内かチェックする。
int input_check(int lowest, int highest) {
	int button;
	int input_check;

	input_check = scanf_s("%d", &button);
	rewind(stdin);
	int scan_check = (input_check != 1);
	int numbers_check = (button < lowest || highest < button);


	if (scan_check || numbers_check) {
		button = INPUT_CHECK;
	}
	return(button);
}
