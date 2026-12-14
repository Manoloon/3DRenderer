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
    float avg_depth;
}triangle_t;

void single_swap(int* a,int* b);
void draw_filled_triangle(int x0,int y0,int x1,int y1,int x2,int y2, uint32_t color);
void draw_flat_bottom_triangle(int x0,int y0,int x1,int y1,int x2,int y2, uint32_t color);
void draw_flat_top_triangle(int x0,int y0,int x1,int y1,int x2,int y2, uint32_t color);
#endif
