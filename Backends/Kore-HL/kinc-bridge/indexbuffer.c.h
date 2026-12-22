#include <kinc/graphics4/indexbuffer.h>

#include <hl.h>

HL_PRIM vbyte *HL_NAME(kinc_create_indexbuffer)(int count) {
	kinc_g4_index_buffer_t *buffer = (kinc_g4_index_buffer_t *)malloc(sizeof(kinc_g4_index_buffer_t));
	kinc_g4_index_buffer_init(buffer, count, KINC_G4_INDEX_BUFFER_FORMAT_32BIT, KINC_G4_USAGE_STATIC);
	return (vbyte *)buffer;
}

HL_PRIM void HL_NAME(kinc_delete_indexbuffer)(vbyte *buffer) {
	kinc_g4_index_buffer_t *buf = (kinc_g4_index_buffer_t *)buffer;
	kinc_g4_index_buffer_destroy(buf);
	free(buf);
}

HL_PRIM vbyte *HL_NAME(kinc_indexbuffer_lock)(vbyte *buffer, int start, int count) {
	kinc_g4_index_buffer_t *buf = (kinc_g4_index_buffer_t *)buffer;
	return (vbyte *)kinc_g4_index_buffer_lock(buf, start, count);
}

HL_PRIM void HL_NAME(kinc_indexbuffer_unlock)(vbyte *buffer, int count) {
	kinc_g4_index_buffer_t *buf = (kinc_g4_index_buffer_t *)buffer;
	kinc_g4_index_buffer_unlock(buf, count);
}

DEFINE_PRIM(_BYTES, kinc_create_indexbuffer, _I32);
DEFINE_PRIM(_VOID, kinc_delete_indexbuffer, _BYTES);
DEFINE_PRIM(_BYTES, kinc_indexbuffer_lock, _BYTES _I32 _I32);
DEFINE_PRIM(_VOID, kinc_indexbuffer_unlock, _BYTES _I32);
