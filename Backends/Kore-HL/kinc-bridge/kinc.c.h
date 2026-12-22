#include <kinc/audio2/audio.h>
#include <kinc/graphics4/graphics.h>
#include <kinc/io/filereader.h>
#include <kinc/log.h>
#include <kinc/system.h>
#include <kinc/window.h>

#include <hl.h>

static void (*frameCallback)(void);

static bool visible = true;
static bool paused = false;

typedef void (*FN_AUDIO_CALL_CALLBACK)(int);
typedef float (*FN_AUDIO_READ_SAMPLE)(void);

void (*audioCallCallback)(int);
float (*audioReadSample)(void);

static void update(void *data) {
	if (paused) {
		return;
	}

	kinc_a2_update();

	int windowCount = kinc_count_windows();

	for (int windowIndex = 0; windowIndex < windowCount; ++windowIndex) {
		if (visible) {
			kinc_g4_begin(windowIndex);
			frameCallback();
			kinc_g4_end(windowIndex);
		}
	}

	if (!kinc_g4_swap_buffers()) {
		kinc_log(KINC_LOG_LEVEL_ERROR, "Graphics context lost.");
	}
}

static bool mixThreadregistered = false;

static void mix(kinc_a2_buffer_t *buffer, uint32_t samples, void *userdata) {
#ifdef KINC_MULTITHREADED_AUDIO
	if (!mixThreadregistered) {
		vdynamic *ret;
		hl_register_thread(&ret);
		mixThreadregistered = true;
	}
	hl_blocking(true);
#endif

	audioCallCallback(samples * 2);

	for (uint32_t i = 0; i < samples; ++i) {
		float left_value = audioReadSample();
		float right_value = audioReadSample();
		*(float *)&buffer->channels[0][buffer->write_location] = left_value;
		*(float *)&buffer->channels[1][buffer->write_location] = right_value;
		buffer->write_location += 1;
		if (buffer->write_location >= buffer->data_size) {
			buffer->write_location = 0;
		}
	}

#ifdef KINC_MULTITHREADED_AUDIO
	hl_blocking(false);
#endif
}

HL_PRIM void HL_NAME(init_kore)(vbyte *title, int width, int height, int samplesPerPixel, bool vSync, int windowMode, int windowFeatures) {
	kinc_log(KINC_LOG_LEVEL_INFO, "Starting KincHL");

	kinc_window_options_t win;
	kinc_window_options_set_defaults(&win);
	win.title = (char *)title;
	win.width = width;
	win.height = height;
	win.x = -1;
	win.y = -1;
	win.mode = (kinc_window_mode_t)windowMode;
	win.window_features = windowFeatures;
	kinc_framebuffer_options_t frame;
	kinc_framebuffer_options_set_defaults(&frame);
	frame.vertical_sync = vSync;
	frame.samples_per_pixel = samplesPerPixel;
	kinc_init((char *)title, width, height, &win, &frame);

	kinc_set_update_callback(update, NULL);
}

HL_PRIM void HL_NAME(kinc_init_audio)(vclosure *callCallback, vclosure *readSample, int *outSamplesPerSecond) {
	audioCallCallback = *((FN_AUDIO_CALL_CALLBACK *)(&callCallback->fun));
	audioReadSample = *((FN_AUDIO_READ_SAMPLE *)(&readSample->fun));
	kinc_a2_init();
	kinc_a2_set_callback(mix, NULL);
	*outSamplesPerSecond = kinc_a2_samples_per_second();
}

HL_PRIM void HL_NAME(run_kore)(vclosure *frame) {
	frameCallback = *((void (**)(void))(&frame->fun));
	kinc_start();
}

HL_PRIM vbyte *HL_NAME(kinc_file_contents)(vbyte *name, int *size) {
	int len;
	int p = 0;
	vbyte *content;
	kinc_file_reader_t file;
	if (!kinc_file_reader_open(&file, (char *)name, KINC_FILE_TYPE_ASSET)) {
		return NULL;
	}
	hl_blocking(true);
	len = (int)kinc_file_reader_size(&file);
	if (size) {
		*size = len;
	}
	hl_blocking(false);
	content = (vbyte *)hl_gc_alloc_noptr(size ? len : len + 1);
	hl_blocking(true);
	if (!size) {
		content[len] = 0; // final 0 for UTF8
	}
	kinc_file_reader_read(&file, content, len);
	kinc_file_reader_close(&file);
	hl_blocking(false);
	return content;
}

DEFINE_PRIM(_VOID, init_kore, _BYTES _I32 _I32 _I32 _BOOL _I32 _I32);
DEFINE_PRIM(_VOID, kinc_init_audio, _FUN(_VOID, _I32) _FUN(_F32, _NO_ARG) _REF(_I32));
DEFINE_PRIM(_VOID, run_kore, _FUN(_VOID, _NO_ARG));
DEFINE_PRIM(_BYTES, kinc_file_contents, _BYTES _REF(_I32));
