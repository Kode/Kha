#include <kinc/video.h>

#include <hl.h>

HL_PRIM vbyte *HL_NAME(kinc_video_create)(vbyte *filename) {
	kinc_video_t *video = (kinc_video_t *)malloc(sizeof(kinc_video_t));
	kinc_video_init(video, (char *)filename);
	return (vbyte *)video;
}

HL_PRIM void HL_NAME(kinc_video_play)(vbyte *video) {
	kinc_video_t *vid = (kinc_video_t *)video;
	kinc_video_play(vid, false);
}

HL_PRIM void HL_NAME(kinc_video_pause)(vbyte *video) {
	kinc_video_t *vid = (kinc_video_t *)video;
	kinc_video_pause(vid);
}

HL_PRIM void HL_NAME(kinc_video_stop)(vbyte *video) {
	kinc_video_t *vid = (kinc_video_t *)video;
	kinc_video_stop(vid);
}

HL_PRIM int HL_NAME(kinc_video_get_duration)(vbyte *video) {
	kinc_video_t *vid = (kinc_video_t *)video;
	return (int)(kinc_video_duration(vid) * 1000.0);
}

HL_PRIM int HL_NAME(kinc_video_get_position)(vbyte *video) {
	kinc_video_t *vid = (kinc_video_t *)video;
	return (int)(kinc_video_position(vid) * 1000.0);
}

HL_PRIM void HL_NAME(kinc_video_set_position)(vbyte *video, int value) {
	kinc_video_t *vid = (kinc_video_t *)video;
	kinc_video_update(vid, value / 1000.0);
}

HL_PRIM bool HL_NAME(kinc_video_is_finished)(vbyte *video) {
	kinc_video_t *vid = (kinc_video_t *)video;
	return kinc_video_finished(vid);
}

HL_PRIM int HL_NAME(kinc_video_width)(vbyte *video) {
	kinc_video_t *vid = (kinc_video_t *)video;
	return kinc_video_width(vid);
}

HL_PRIM int HL_NAME(kinc_video_height)(vbyte *video) {
	kinc_video_t *vid = (kinc_video_t *)video;
	return kinc_video_height(vid);
}

HL_PRIM void HL_NAME(kinc_video_unload)(vbyte *video) {
	kinc_video_t *vid = (kinc_video_t *)video;
	kinc_video_destroy(vid);
	free(vid);
}

DEFINE_PRIM(_BYTES, kinc_video_create, _BYTES);
DEFINE_PRIM(_VOID, kinc_video_play, _BYTES);
DEFINE_PRIM(_VOID, kinc_video_pause, _BYTES);
DEFINE_PRIM(_VOID, kinc_video_stop, _BYTES);
DEFINE_PRIM(_I32, kinc_video_get_duration, _BYTES);
DEFINE_PRIM(_I32, kinc_video_get_position, _BYTES);
DEFINE_PRIM(_I32, kinc_video_set_position, _BYTES _I32);
DEFINE_PRIM(_BOOL, kinc_video_is_finished, _BYTES);
DEFINE_PRIM(_I32, kinc_video_width, _BYTES);
DEFINE_PRIM(_I32, kinc_video_height, _BYTES);
DEFINE_PRIM(_VOID, kinc_video_unload, _BYTES);
