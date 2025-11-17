#ifndef ESPEAK_NG_H
#define ESPEAK_NG_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*espeak_ng_output_fn)(int16_t *samples, unsigned count);

bool espeak_ng_init(espeak_ng_output_fn output_cb);
void espeak_ng_add(const char *txt);
void espeak_ng_shutdown();

#ifdef __cplusplus
}
#endif
#endif
