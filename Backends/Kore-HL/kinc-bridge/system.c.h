#include <kinc/input/acceleration.h>
#include <kinc/input/gamepad.h>
#include <kinc/input/keyboard.h>
#include <kinc/input/mouse.h>
#include <kinc/input/pen.h>
#include <kinc/input/rotation.h>
#include <kinc/input/surface.h>
#include <kinc/log.h>
#include <kinc/system.h>
#include <kinc/video.h>
#include <kinc/window.h>

#include <hl.h>

HL_PRIM void HL_NAME(kinc_log)(vbyte *v) {
	kinc_log(KINC_LOG_LEVEL_INFO, (char *)v);
}

HL_PRIM double HL_NAME(kinc_get_time)(void) {
	return kinc_time();
}

HL_PRIM int HL_NAME(kinc_get_window_width)(int window) {
	return kinc_window_width(window);
}

HL_PRIM int HL_NAME(kinc_get_window_height)(int window) {
	return kinc_window_height(window);
}

HL_PRIM vbyte *HL_NAME(kinc_get_system_id)(void) {
	return (vbyte *)kinc_system_id();
}

HL_PRIM void HL_NAME(kinc_vibrate)(int ms) {
	kinc_vibrate(ms);
}

HL_PRIM vbyte *HL_NAME(kinc_get_language)(void) {
	return (vbyte *)kinc_language();
}

HL_PRIM void HL_NAME(kinc_request_shutdown)(void) {
	kinc_stop();
}

HL_PRIM void HL_NAME(kinc_mouse_lock)(int windowId) {
	kinc_mouse_lock(windowId);
}

HL_PRIM void HL_NAME(kinc_mouse_unlock)(void) {
	kinc_mouse_unlock();
}

HL_PRIM bool HL_NAME(kinc_can_lock_mouse)(void) {
	return kinc_mouse_can_lock();
}

HL_PRIM bool HL_NAME(kinc_is_mouse_locked)(void) {
	return kinc_mouse_is_locked();
}

HL_PRIM void HL_NAME(kinc_show_mouse)(bool show) {
	if (show) {
		kinc_mouse_show();
	}
	else {
		kinc_mouse_hide();
	}
}

HL_PRIM bool HL_NAME(kinc_system_is_fullscreen)(void) {
	return false; // kinc_is_fullscreen();
}

HL_PRIM void HL_NAME(kinc_system_request_fullscreen)(void) {
	// kinc_change_resolution(display_width(), display_height(), true);
}

HL_PRIM void HL_NAME(kinc_system_exit_fullscreen)(int previousWidth, int previousHeight) {
	// kinc_change_resolution(previousWidth, previousHeight, false);
}

HL_PRIM void HL_NAME(kinc_system_change_resolution)(int width, int height) {
	// kinc_change_resolution(width, height, false);
}

HL_PRIM void HL_NAME(kinc_system_set_keepscreenon)(bool on) {
	kinc_set_keep_screen_on(on);
}

HL_PRIM void HL_NAME(kinc_system_load_url)(vbyte *url) {
	kinc_load_url((char *)url);
}

HL_PRIM vbyte *HL_NAME(kinc_get_gamepad_id)(int index) {
	return (vbyte *)kinc_gamepad_product_name(index);
}

HL_PRIM vbyte *HL_NAME(kinc_get_gamepad_vendor)(int index) {
	return (vbyte *)kinc_gamepad_vendor(index);
}

HL_PRIM bool HL_NAME(kinc_gamepad_connected)(int index) {
	return kinc_gamepad_connected(index);
}

typedef void (*FN_KEY_DOWN)(int, void *);
typedef void (*FN_KEY_UP)(int, void *);
typedef void (*FN_KEY_PRESS)(unsigned int, void *);

HL_PRIM void HL_NAME(kinc_register_keyboard)(vclosure *keyDown, vclosure *keyUp, vclosure *keyPress) {
	kinc_keyboard_set_key_down_callback(*((FN_KEY_DOWN *)(&keyDown->fun)), NULL);
	kinc_keyboard_set_key_up_callback(*((FN_KEY_UP *)(&keyUp->fun)), NULL);
	kinc_keyboard_set_key_press_callback(*((FN_KEY_PRESS *)(&keyPress->fun)), NULL);
}

typedef void (*FN_MOUSE_DOWN)(int, int, int, int, void *);
typedef void (*FN_MOUSE_UP)(int, int, int, int, void *);
typedef void (*FN_MOUSE_MOVE)(int, int, int, int, int, void *);
typedef void (*FN_MOUSE_WHEEL)(int, int, void *);

HL_PRIM void HL_NAME(kinc_register_mouse)(vclosure *mouseDown, vclosure *mouseUp, vclosure *mouseMove, vclosure *mouseWheel) {
	kinc_mouse_set_press_callback(*((FN_MOUSE_DOWN *)(&mouseDown->fun)), NULL);
	kinc_mouse_set_release_callback(*((FN_MOUSE_UP *)(&mouseUp->fun)), NULL);
	kinc_mouse_set_move_callback(*((FN_MOUSE_MOVE *)(&mouseMove->fun)), NULL);
	kinc_mouse_set_scroll_callback(*((FN_MOUSE_WHEEL *)(&mouseWheel->fun)), NULL);
}

typedef void (*FN_PEN_DOWN)(int, int, int, float);
typedef void (*FN_PEN_UP)(int, int, int, float);
typedef void (*FN_PEN_MOVE)(int, int, int, float);

HL_PRIM void HL_NAME(kinc_register_pen)(vclosure *penDown, vclosure *penUp, vclosure *penMove) {
	kinc_pen_set_press_callback(*((FN_PEN_DOWN *)(&penDown->fun)));
	kinc_pen_set_release_callback(*((FN_PEN_UP *)(&penUp->fun)));
	kinc_pen_set_move_callback(*((FN_PEN_MOVE *)(&penMove->fun)));
}

typedef void (*FN_GAMEPAD_AXIS)(int, int, float, void *);
typedef void (*FN_GAMEPAD_BUTTON)(int, int, float, void *);

HL_PRIM void HL_NAME(kinc_register_gamepad)(vclosure *gamepadAxis, vclosure *gamepadButton) {
	kinc_gamepad_set_axis_callback(*((FN_GAMEPAD_AXIS *)(&gamepadAxis->fun)), NULL);
	kinc_gamepad_set_button_callback(*((FN_GAMEPAD_BUTTON *)(&gamepadButton->fun)), NULL);
}

typedef void (*FN_TOUCH_START)(int, int, int);
typedef void (*FN_TOUCH_END)(int, int, int);
typedef void (*FN_TOUCH_MOVE)(int, int, int);

HL_PRIM void HL_NAME(kinc_register_surface)(vclosure *touchStart, vclosure *touchEnd, vclosure *touchMove) {
	kinc_surface_set_touch_start_callback(*((FN_TOUCH_START *)(&touchStart->fun)));
	kinc_surface_set_touch_end_callback(*((FN_TOUCH_END *)(&touchEnd->fun)));
	kinc_surface_set_move_callback(*((FN_TOUCH_MOVE *)(&touchMove->fun)));
}

typedef void (*FN_SENSOR_ACCELEROMETER)(float, float, float);
typedef void (*FN_SENSOR_GYROSCOPE)(float, float, float);

HL_PRIM void HL_NAME(kinc_register_sensor)(vclosure *accelerometerChanged, vclosure *gyroscopeChanged) {
	kinc_acceleration_set_callback(*((FN_SENSOR_ACCELEROMETER *)(&accelerometerChanged->fun)));
	kinc_rotation_set_callback(*((FN_SENSOR_GYROSCOPE *)(&gyroscopeChanged->fun)));
}

// typedef void(*FN_CB_ORIENTATION)(int);
typedef void (*FN_CB_FOREGROUND)(void *);
typedef void (*FN_CB_RESUME)(void *);
typedef void (*FN_CB_PAUSE)(void *);
typedef void (*FN_CB_BACKGROUND)(void *);
typedef void (*FN_CB_SHUTDOWN)(void *);

HL_PRIM void HL_NAME(kinc_register_callbacks)(vclosure *foreground, vclosure *resume, vclosure *pause, vclosure *background, vclosure *shutdown) {
	// kinc_set_orientation_callback(orientation);
	kinc_set_foreground_callback(*((FN_CB_FOREGROUND *)(&foreground->fun)), NULL);
	kinc_set_resume_callback(*((FN_CB_RESUME *)(&resume->fun)), NULL);
	kinc_set_pause_callback(*((FN_CB_PAUSE *)(&pause->fun)), NULL);
	kinc_set_background_callback(*((FN_CB_BACKGROUND *)(&background->fun)), NULL);
	kinc_set_shutdown_callback(*((FN_CB_SHUTDOWN *)(&shutdown->fun)), NULL);
}

typedef void (*FN_CB_DROPFILES)(wchar_t *);

HL_PRIM void HL_NAME(kinc_register_dropfiles)(vclosure *dropFiles) {
	// todo: string convert
	// kinc_set_drop_files_callback(*((FN_CB_DROPFILES*)(&dropFiles->fun)));
}

typedef char *(*FN_CB_COPY)(void *);
typedef char *(*FN_CB_CUT)(void *);
typedef void (*FN_CB_PASTE)(char *, void *);

HL_PRIM void HL_NAME(kinc_register_copycutpaste)(vclosure *copy, vclosure *cut, vclosure *paste) {
	kinc_set_copy_callback(*((FN_CB_COPY *)(&copy->fun)), NULL);
	kinc_set_cut_callback(*((FN_CB_CUT *)(&cut->fun)), NULL);
	kinc_set_paste_callback(*((FN_CB_PASTE *)(&paste->fun)), NULL);
}

HL_PRIM const char *HL_NAME(kinc_video_format)(void) {
	return kinc_video_formats()[0];
}

DEFINE_PRIM(_VOID, kinc_log, _BYTES);
DEFINE_PRIM(_F64, kinc_get_time, _NO_ARG);
DEFINE_PRIM(_I32, kinc_get_window_width, _I32);
DEFINE_PRIM(_I32, kinc_get_window_height, _I32);
DEFINE_PRIM(_BYTES, kinc_get_system_id, _NO_ARG);
DEFINE_PRIM(_VOID, kinc_vibrate, _I32);
DEFINE_PRIM(_BYTES, kinc_get_language, _NO_ARG);
DEFINE_PRIM(_VOID, kinc_request_shutdown, _NO_ARG);
DEFINE_PRIM(_VOID, kinc_mouse_lock, _I32);
DEFINE_PRIM(_VOID, kinc_mouse_unlock, _I32);
DEFINE_PRIM(_BOOL, kinc_can_lock_mouse, _I32);
DEFINE_PRIM(_BOOL, kinc_is_mouse_locked, _I32);
DEFINE_PRIM(_VOID, kinc_show_mouse, _BOOL);
DEFINE_PRIM(_BOOL, kinc_system_is_fullscreen, _NO_ARG);
DEFINE_PRIM(_VOID, kinc_system_request_fullscreen, _NO_ARG);
DEFINE_PRIM(_VOID, kinc_system_exit_fullscreen, _I32 _I32);
DEFINE_PRIM(_VOID, kinc_system_change_resolution, _I32 _I32);
DEFINE_PRIM(_VOID, kinc_system_set_keepscreenon, _BOOL);
DEFINE_PRIM(_VOID, kinc_system_load_url, _BYTES);
DEFINE_PRIM(_BYTES, kinc_get_gamepad_id, _I32);
DEFINE_PRIM(_BYTES, kinc_get_gamepad_vendor, _I32);
DEFINE_PRIM(_BOOL, kinc_gamepad_connected, _I32);
DEFINE_PRIM(_VOID, kinc_register_keyboard, _FUN(_VOID, _I32) _FUN(_VOID, _I32) _FUN(_VOID, _I32));
DEFINE_PRIM(_VOID, kinc_register_mouse, _FUN(_VOID, _I32 _I32 _I32 _I32) _FUN(_VOID, _I32 _I32 _I32 _I32) _FUN(_VOID, _I32 _I32 _I32 _I32 _I32) _FUN(_VOID, _I32 _I32));
DEFINE_PRIM(_VOID, kinc_register_pen, _FUN(_VOID, _I32 _I32 _I32 _F64) _FUN(_VOID, _I32 _I32 _I32 _F64) _FUN(_VOID, _I32 _I32 _I32 _F64));
DEFINE_PRIM(_VOID, kinc_register_gamepad, _FUN(_VOID, _I32 _I32 _F32) _FUN(_VOID, _I32 _I32 _F32));
DEFINE_PRIM(_VOID, kinc_register_surface, _FUN(_VOID, _I32 _I32 _I32) _FUN(_VOID, _I32 _I32 _I32) _FUN(_VOID, _I32 _I32 _I32));
DEFINE_PRIM(_VOID, kinc_register_sensor, _FUN(_VOID, _F64 _F64 _F64) _FUN(_VOID, _F64 _F64 _F64));
DEFINE_PRIM(_VOID, kinc_register_callbacks, _FUN(_VOID, _NO_ARG) _FUN(_VOID, _NO_ARG) _FUN(_VOID, _NO_ARG) _FUN(_VOID, _NO_ARG) _FUN(_VOID, _NO_ARG));
DEFINE_PRIM(_VOID, kinc_register_dropfiles, _FUN(_VOID, _STRING));
DEFINE_PRIM(_VOID, kinc_register_copycutpaste, _FUN(_BYTES, _NO_ARG) _FUN(_BYTES, _NO_ARG) _FUN(_VOID, _BYTES));
DEFINE_PRIM(_BYTES, kinc_video_format, _NO_ARG);
