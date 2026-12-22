#include <kinc/graphics4/compute.h>
#include <kinc/graphics4/texture.h>

#include <hl.h>

HL_PRIM vbyte *HL_NAME(kinc_g4_compute_create_shader)(vbyte *data, int length) {
	kinc_g4_compute_shader *shader = (kinc_g4_compute_shader *)malloc(sizeof(kinc_g4_compute_shader));
	kinc_g4_compute_shader_init(shader, data, length);
	return (vbyte *)shader;
}

HL_PRIM void HL_NAME(kinc_g4_compute_delete_shader)(vbyte *shader) {
	kinc_g4_compute_shader *sh = (kinc_g4_compute_shader *)shader;
	kinc_g4_compute_shader_destroy(sh);
	free(sh);
}

HL_PRIM vbyte *HL_NAME(kinc_g4_compute_get_constantlocation)(vbyte *shader, vbyte *name) {
	kinc_g4_compute_shader *sh = (kinc_g4_compute_shader *)shader;
	kinc_g4_constant_location_t *location = (kinc_g4_constant_location_t *)malloc(sizeof(kinc_g4_constant_location_t));
	*location = kinc_g4_compute_shader_get_constant_location(sh, (char *)name), sizeof(kinc_g4_constant_location_t);
	return (vbyte *)location;
}

HL_PRIM vbyte *HL_NAME(kinc_g4_compute_get_textureunit)(vbyte *shader, vbyte *name) {
	kinc_g4_compute_shader *sh = (kinc_g4_compute_shader *)shader;
	kinc_g4_texture_unit_t *unit = (kinc_g4_texture_unit_t *)malloc(sizeof(kinc_g4_texture_unit_t));
	*unit = kinc_g4_compute_shader_get_texture_unit(sh, (char *)name), sizeof(kinc_g4_texture_unit_t);
	return (vbyte *)unit;
}

HL_PRIM void HL_NAME(kinc_g4_set_compute_shader)(vbyte *shader) {
	kinc_g4_set_compute_shader((kinc_g4_compute_shader *)shader);
}

HL_PRIM void HL_NAME(kinc_g4_compute)(int x, int y, int z) {
	kinc_g4_compute(x, y, z);
}

DEFINE_PRIM(_BYTES, kinc_g4_compute_create_shader, _BYTES _I32);
DEFINE_PRIM(_VOID, kinc_g4_compute_delete_shader, _BYTES);
DEFINE_PRIM(_BYTES, kinc_g4_compute_get_constantlocation, _BYTES _BYTES);
DEFINE_PRIM(_BYTES, kinc_g4_compute_get_textureunit, _BYTES _BYTES);
DEFINE_PRIM(_VOID, kinc_g4_set_compute_shader, _BYTES);
DEFINE_PRIM(_VOID, kinc_g4_compute, _I32 _I32 _I32);
