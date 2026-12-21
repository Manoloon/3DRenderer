#ifndef MATRIX_H
#define MATRIX_H
#include "vector.h"
typedef struct mat4_t
{
    float m[4][4];
}mat4_t;

mat4_t mat4_scale(float scale_x, float scale_y, float scale_z);
mat4_t mat4_get_identity();
#endif
