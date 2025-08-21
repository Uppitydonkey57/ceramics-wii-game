#include "input.h"

struct WiiInput controller1;
struct WiiInput controller2;
struct WiiInput controller3;
struct WiiInput controller4;

void init_input() {
	WPAD_Init();
	WPAD_SetDataFormat(WPAD_CHAN_0, WPAD_FMT_BTNS_ACC_IR);
	WPAD_SetDataFormat(WPAD_CHAN_1, WPAD_FMT_BTNS_ACC_IR);
	WPAD_SetDataFormat(WPAD_CHAN_2, WPAD_FMT_BTNS_ACC_IR);
	WPAD_SetDataFormat(WPAD_CHAN_3, WPAD_FMT_BTNS_ACC_IR);
	controller1.cont_num = 0;
	controller2.cont_num = 1;
	controller3.cont_num = 2;
	controller4.cont_num = 3;
	
}

void update_input() {
	WPAD_ScanPads();
	update_controller(&controller1);
	update_controller(&controller2);
	update_controller(&controller3);
	update_controller(&controller4);
}

void update_controller(struct WiiInput *controller) {
	u16 buttons		= WPAD_ButtonsDown(controller->cont_num);
	u16 buttonsUp	= WPAD_ButtonsUp(controller->cont_num);
	if (buttons & WPAD_BUTTON_UP) {
		controller->up = 1;
	}
	if (buttonsUp & WPAD_BUTTON_UP) {
		controller->up = 0;
	}
	if (buttons & WPAD_BUTTON_DOWN) {
		controller->down = true;
	}
	if (buttonsUp & WPAD_BUTTON_DOWN) {
		controller->down = false;
	}
	if (buttons & WPAD_BUTTON_LEFT) {
		controller->left = true;
	}
	if (buttonsUp & WPAD_BUTTON_LEFT) {
		controller->left = false;
	}
	if (buttons & WPAD_BUTTON_RIGHT) {
		controller->right = true;
	}
	if (buttonsUp & WPAD_BUTTON_RIGHT) {
		controller->right = false;
	}
	if (buttons & WPAD_BUTTON_HOME) {
		controller->home = true;
	}
	if (buttonsUp & WPAD_BUTTON_HOME) {
		controller->home = false;
	}
	if (buttons & WIIMOTE_BUTTON_A) {
		controller->a = true;
	}
	if (buttonsUp & WIIMOTE_BUTTON_A) {
		controller->a = false;
	}
	if (buttons & WIIMOTE_BUTTON_B) {
		controller->a = true;
	}
	if (buttonsUp & WIIMOTE_BUTTON_B) {
		controller->b = false;
	}
	if (buttons & WIIMOTE_BUTTON_PLUS) {
		controller->plus = true;
	}
	if (buttonsUp & WIIMOTE_BUTTON_PLUS) {
		controller->plus = false;
	}
	if (buttons & WIIMOTE_BUTTON_MINUS) {
		controller->minus = true;
	}
	if (buttonsUp & WIIMOTE_BUTTON_MINUS) {
		controller->minus = false;
	}

	ir_t ir;
	WPAD_Data(0);
	WPAD_IR(controller->cont_num, &ir);
	controller->ir_screen_x = ir.sx-150;
	controller->ir_screen_y = ir.sy-150;
	struct vec3w_t accel_vec;
	WPAD_Accel(controller->cont_num, &accel_vec);
	controller->accel_x = accel_vec.x;
	controller->accel_y = accel_vec.y;
	controller->accel_z = accel_vec.z;
}
