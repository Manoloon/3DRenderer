#ifndef TRIANGLE_H
#define TRIANGLE_H
#include "vector.h"
#include <stdint.h>

typedef struct
{
    int a;
    int b;
    int c;
}face_t;
typedef struct
{
    int a;
    int b;
    int c;
} texture_t;
typedef struct
{
    int a;
    int b;
    int c;
} normal_t;
typedef struct
{
    vec2_t points[3];
}triangle_t;

void draw_filled_triangle(vec2_t v0,vec2_t v1, vec2_t v2, uint32_t color);
void draw_flat_bottom_triangle(vec2_t v0,vec2_t v1, vec2_t v2, uint32_t color);
void draw_flat_top_triangle(vec2_t v0,vec2_t v1, vec2_t v2, uint32_t color);
#endif
