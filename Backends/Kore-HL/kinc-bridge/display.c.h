#include <kinc/display.h>

HL_PRIM void HL_NAME(kinc_display_init)(void) {
	kinc_display_init();
}

HL_PRIM int HL_NAME(kinc_display_count)(void) {
	return kinc_count_displays();
}

HL_PRIM int HL_NAME(kinc_display_width)(int index) {
	return kinc_display_current_mode(index).width;
}

HL_PRIM int HL_NAME(kinc_display_height)(int index) {
	return kinc_display_current_mode(index).height;
}

HL_PRIM int HL_NAME(kinc_display_x)(int index) {
	return kinc_display_current_mode(index).x;
}

HL_PRIM int HL_NAME(kinc_display_y)(int index) {
	return kinc_display_current_mode(index).y;
}

HL_PRIM bool HL_NAME(kinc_display_is_primary)(int index) {
	return kinc_primary_display() == index;
}

HL_PRIM int HL_NAME(kinc_display_ppi)(void) {
	return kinc_display_current_mode(kinc_primary_display()).pixels_per_inch;
}

DEFINE_PRIM(_I32, kinc_display_init, _NO_ARG);
DEFINE_PRIM(_I32, kinc_display_count, _NO_ARG);
DEFINE_PRIM(_I32, kinc_display_width, _I32);
DEFINE_PRIM(_I32, kinc_display_height, _I32);
DEFINE_PRIM(_I32, kinc_display_x, _I32);
DEFINE_PRIM(_I32, kinc_display_y, _I32);
DEFINE_PRIM(_BOOL, kinc_display_is_primary, _I32);
DEFINE_PRIM(_I32, kinc_display_ppi, _NO_ARG);
