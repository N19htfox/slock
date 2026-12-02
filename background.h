#ifndef BACKGROUND_H
#define BACKGROUND_H

#include <stdint.h>

/*
 * Process an ARGB32 pixel buffer in place.
 *
 * Pixels must use the format 0xAARRGGBB.
 * Returns 0 on success, -1 on failure.
 */
int process_background(
    uint32_t *pixels,
    int width,
    int height,
    float scale,
    float sigma,
    float saturation,
    const char *tint,
    float tint_opacity
);

#endif
