#include <kinc/graphics4/vertexbuffer.h>
#include <kinc/graphics4/vertexstructure.h>

#include <hl.h>

HL_PRIM vbyte *HL_NAME(kinc_create_vertexstructure)(bool instanced) {
	kinc_g4_vertex_structure_t *struc = (kinc_g4_vertex_structure_t *)malloc(sizeof(kinc_g4_vertex_structure_t));
	kinc_g4_vertex_structure_init(struc);
	struc->instanced = instanced;
	return (vbyte *)struc;
}

HL_PRIM void HL_NAME(kinc_vertexstructure_add)(vbyte *structure, vbyte *name, int data) {
	kinc_g4_vertex_structure_t *struc = (kinc_g4_vertex_structure_t *)structure;
	kinc_g4_vertex_structure_add(struc, (char *)name, (kinc_g4_vertex_data_t)data);
}

HL_PRIM vbyte *HL_NAME(kinc_create_vertexbuffer)(int vertexCount, vbyte *structure, int usage, int stepRate) {
	kinc_g4_vertex_structure_t *struc = (kinc_g4_vertex_structure_t *)structure;
	kinc_g4_vertex_buffer_t *buffer = (kinc_g4_vertex_buffer_t *)malloc(sizeof(kinc_g4_vertex_buffer_t));
	kinc_g4_vertex_buffer_init(buffer, vertexCount, struc, (kinc_g4_usage_t)usage, stepRate);
	return (vbyte *)buffer;
}

HL_PRIM void HL_NAME(kinc_delete_vertexbuffer)(vbyte *buffer) {
	kinc_g4_vertex_buffer_t *buf = (kinc_g4_vertex_buffer_t *)buffer;
	kinc_g4_vertex_buffer_destroy(buf);
	free(buf);
}

HL_PRIM vbyte *HL_NAME(kinc_vertexbuffer_lock)(vbyte *buffer, int start, int count) {
	kinc_g4_vertex_buffer_t *buf = (kinc_g4_vertex_buffer_t *)buffer;
	return (vbyte *)kinc_g4_vertex_buffer_lock(buf, start, count);
}

HL_PRIM void HL_NAME(kinc_vertexbuffer_unlock)(vbyte *buffer, int count) {
	kinc_g4_vertex_buffer_t *buf = (kinc_g4_vertex_buffer_t *)buffer;
	kinc_g4_vertex_buffer_unlock(buf, count);
}

HL_PRIM int HL_NAME(kinc_vertexbuffer_count)(vbyte *buffer) {
	kinc_g4_vertex_buffer_t *buf = (kinc_g4_vertex_buffer_t *)buffer;
	return kinc_g4_vertex_buffer_count(buf);
}

HL_PRIM int HL_NAME(kinc_vertexbuffer_stride)(vbyte *buffer) {
	kinc_g4_vertex_buffer_t *buf = (kinc_g4_vertex_buffer_t *)buffer;
	return kinc_g4_vertex_buffer_stride(buf);
}

DEFINE_PRIM(_BYTES, kinc_create_vertexstructure, _BOOL);
DEFINE_PRIM(_VOID, kinc_vertexstructure_add, _BYTES _BYTES _I32);
DEFINE_PRIM(_BYTES, kinc_create_vertexbuffer, _I32 _BYTES _I32 _I32);
DEFINE_PRIM(_VOID, kinc_delete_vertexbuffer, _BYTES);
DEFINE_PRIM(_BYTES, kinc_vertexbuffer_lock, _BYTES _I32 _I32);
DEFINE_PRIM(_VOID, kinc_vertexbuffer_unlock, _BYTES _I32);
DEFINE_PRIM(_I32, kinc_vertexbuffer_count, _BYTES);
DEFINE_PRIM(_I32, kinc_vertexbuffer_stride, _BYTES);
