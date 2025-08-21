#ifndef INPUT
#include <ogcsys.h>
#include <wiiuse/wpad.h>
#include <wiiuse/wiiuse.h>
#define INPUT
struct WiiInput {
	u8 cont_num;
	bool a;
	bool b;
	bool b1;
	bool b2;
	bool up;
	bool home;
	bool down;
	bool left;
	bool right;
	bool plus;
	bool minus;
	int ir_screen_x;
	int ir_screen_y;
	f32 accel_x;
	f32 accel_y;
	f32 accel_z;
};

extern struct WiiInput controller1;
extern struct WiiInput controller2;
extern struct WiiInput controller3;
extern struct WiiInput controller4;
void init_input();
void update_input();
void update_controller(struct WiiInput *controller);
#endif
