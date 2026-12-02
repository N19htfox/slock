#include <math.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "background.h"

static float
clamp(float value, float min, float max)
{
    if (value < min)
        return min;
    if (value > max)
        return max;
    return value;
}

static int
parse_color(const char *color, float rgb[3])
{
    unsigned int r, g, b;

    if (!color || strlen(color) != 7 || color[0] != '#')
        return -1;

    if (sscanf(color + 1, "%2x%2x%2x", &r, &g, &b) != 3)
        return -1;

    rgb[0] = (float)r;
    rgb[1] = (float)g;
    rgb[2] = (float)b;

    return 0;
}

static void
blur(float *pixels, float *temp, int width, int height,
     const float *kernel, int radius)
{
    int x, y, k, c;
    int index, sample;
    int channels = 3;

    /* Horizontal pass */
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            for (c = 0; c < channels; c++) {
                float value = 0.0f;

                for (k = -radius; k <= radius; k++) {
                    sample = x + k;

                    if (sample < 0)
                        sample = 0;
                    else if (sample >= width)
                        sample = width - 1;

                    index = (y * width + sample) * channels + c;
                    value += pixels[index] * kernel[k + radius];
                }

                temp[(y * width + x) * channels + c] = value;
            }
        }
    }

    /* Vertical pass */
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            for (c = 0; c < channels; c++) {
                float value = 0.0f;

                for (k = -radius; k <= radius; k++) {
                    sample = y + k;

                    if (sample < 0)
                        sample = 0;
                    else if (sample >= height)
                        sample = height - 1;

                    index = (sample * width + x) * channels + c;
                    value += temp[index] * kernel[k + radius];
                }

                pixels[(y * width + x) * channels + c] = value;
            }
        }
    }
}

int
process_background(uint32_t *pixels, int width, int height,
                   float scale, float sigma, float saturation,
                   const char *tint, float tint_opacity)
{
    int x, y, c;
    int small_width, small_height;
    int sx, sy, x0, x1, y0, y1;
    int radius = 0;
    size_t count;
    float *small = NULL, *temp = NULL, *kernel = NULL;
    float tint_rgb[3];
    float total, weight;
    float fx, fy, tx, ty;
    float r, g, b, luminance;
    float rgb[3];

    if (!pixels || width <= 0 || height <= 0 ||
        !isfinite(scale) || !isfinite(sigma) ||
        !isfinite(saturation) || !isfinite(tint_opacity) ||
        scale <= 0.0f || scale > 1.0f || sigma < 0.0f ||
        parse_color(tint, tint_rgb) < 0)
        return -1;

    saturation = clamp(saturation, 0.0f, 1.0f);
    tint_opacity = clamp(tint_opacity, 0.0f, 1.0f);

    small_width = (int)ceilf(width * scale);
    small_height = (int)ceilf(height * scale);

    if (small_width < 1)
        small_width = 1;
    if (small_height < 1)
        small_height = 1;

    count = (size_t)small_width * small_height;

    if (count > SIZE_MAX / (3 * sizeof(float)))
        return -1;

    small = malloc(count * 3 * sizeof(float));
    temp = malloc(count * 3 * sizeof(float));

    if (!small || !temp)
        goto fail;

    /*
     * Downsample using area averaging. Each reduced pixel represents
     * the average color of its corresponding source rectangle.
     */
    for (y = 0; y < small_height; y++) {
        y0 = y * height / small_height;
        y1 = (y + 1) * height / small_height;

        for (x = 0; x < small_width; x++) {
            x0 = x * width / small_width;
            x1 = (x + 1) * width / small_width;

            rgb[0] = rgb[1] = rgb[2] = 0.0f;
            total = 0.0f;

            for (sy = y0; sy < y1; sy++) {
                for (sx = x0; sx < x1; sx++) {
                    uint32_t pixel = pixels[sy * width + sx];

                    rgb[0] += (pixel >> 16) & 0xff;
                    rgb[1] += (pixel >> 8) & 0xff;
                    rgb[2] += pixel & 0xff;
                    total++;
                }
            }

            for (c = 0; c < 3; c++)
                small[(y * small_width + x) * 3 + c] =
                    rgb[c] / total;
        }
    }

    /* Generate and apply the Gaussian kernel. */
    if (sigma > 0.0f) {
        radius = (int)ceilf(3.0f * sigma);

        if (radius > 0) {
            kernel = malloc((size_t)(radius * 2 + 1) * sizeof(float));

            if (!kernel)
                goto fail;

            total = 0.0f;

            for (x = -radius; x <= radius; x++) {
                weight = expf(-(float)(x * x) /
                              (2.0f * sigma * sigma));

                kernel[x + radius] = weight;
                total += weight;
            }

            for (x = 0; x <= radius * 2; x++)
                kernel[x] /= total;

            blur(small, temp, small_width, small_height,
                 kernel, radius);
        }
    }

    /*
     * Reduce saturation and blend the tint into the blurred image.
     */
    for (y = 0; y < small_height; y++) {
        for (x = 0; x < small_width; x++) {
            float *pixel = &small[(y * small_width + x) * 3];

            r = pixel[0];
            g = pixel[1];
            b = pixel[2];

            luminance = 0.2126f * r + 0.7152f * g + 0.0722f * b;

            pixel[0] = luminance + (r - luminance) * saturation;
            pixel[1] = luminance + (g - luminance) * saturation;
            pixel[2] = luminance + (b - luminance) * saturation;

            for (c = 0; c < 3; c++) {
                pixel[c] = pixel[c] * (1.0f - tint_opacity)
                         + tint_rgb[c] * tint_opacity;
            }
        }
    }

    /*
     * Bilinearly upscale into the original buffer.
     * Preserve the original alpha channel.
     */
    for (y = 0; y < height; y++) {
        fy = ((float)y + 0.5f) * small_height / height - 0.5f;
        fy = clamp(fy, 0.0f, (float)(small_height - 1));

        y0 = (int)floorf(fy);
        y1 = y0 + 1 < small_height ? y0 + 1 : y0;
        ty = fy - y0;

        for (x = 0; x < width; x++) {
            fx = ((float)x + 0.5f) * small_width / width - 0.5f;
            fx = clamp(fx, 0.0f, (float)(small_width - 1));

            x0 = (int)floorf(fx);
            x1 = x0 + 1 < small_width ? x0 + 1 : x0;
            tx = fx - x0;

            for (c = 0; c < 3; c++) {
                float a = small[(y0 * small_width + x0) * 3 + c];
                float b = small[(y0 * small_width + x1) * 3 + c];
                float d = small[(y1 * small_width + x0) * 3 + c];
                float e = small[(y1 * small_width + x1) * 3 + c];

                rgb[c] = (a * (1.0f - tx) + b * tx) * (1.0f - ty)
                       + (d * (1.0f - tx) + e * tx) * ty;

                rgb[c] = clamp(rgb[c], 0.0f, 255.0f);
            }

            pixels[y * width + x] =
                (pixels[y * width + x] & 0xff000000) |
                ((uint32_t)rgb[0] << 16) |
                ((uint32_t)rgb[1] << 8) |
                (uint32_t)rgb[2];
        }
    }

    free(kernel);
    free(temp);
    free(small);
    return 0;

fail:
    free(kernel);
    free(temp);
    free(small);
    return -1;
}
