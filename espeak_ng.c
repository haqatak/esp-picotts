#include "espeak_ng.h"
#include "speak_lib.h"
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static espeak_ng_output_fn g_output_cb;
static TaskHandle_t g_espeak_task;

static int synth_callback(short *wav, int num_samples, espeak_EVENT *events) {
    if (num_samples > 0 && g_output_cb) {
        g_output_cb(wav, num_samples);
    }
    return 0;
}

static void espeak_task(void *arg) {
    char *text = (char *)arg;
    espeak_Synth(text, strlen(text) + 1, 0, POS_CHARACTER, 0, espeakCHARS_UTF8, NULL, NULL);
    vTaskDelete(NULL);
}

bool espeak_ng_init(espeak_ng_output_fn output_cb) {
    g_output_cb = output_cb;
    if (espeak_Initialize(AUDIO_OUTPUT_RETRIEVAL, 0, "espeak-ng-data", 0) < 0) {
        return false;
    }
    espeak_SetSynthCallback(synth_callback);
    espeak_SetVoiceByName("no"); // Use Norwegian voice
    return true;
}

void espeak_ng_add(const char *txt) {
    xTaskCreate(espeak_task, "espeak_task", 4096, (void *)txt, 5, &g_espeak_task);
}

void espeak_ng_shutdown() {
    espeak_Terminate();
}
