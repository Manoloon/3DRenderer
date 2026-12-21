#include "matrix.h"

mat4_t mat4_scale(float scale_x, float scale_y, float scale_z)
{
    mat4_t result = mat4_get_identity();
    result.m[0][0] = scale_x;
    result.m[1][1] = scale_y;
    result.m[2][2] = scale_z;
    result.m[4][4] = 1;
    return result;
}

mat4_t mat4_get_identity()
{
    mat4_t identity_mat = {};
    return identity_mat;
}
