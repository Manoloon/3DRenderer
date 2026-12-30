#include <math.h>
#include "matrix.h"

mat4_t mat4_scale(float scale_x, float scale_y, float scale_z)
{
    /*
    | sx,0,0,0 |
    | 0,sy,0,0 |
    | 0,0,sz,0 |
    | 0,0,0,1 |
    */
    mat4_t result = mat4_get_identity();
    result.m[0][0] = scale_x;
    result.m[1][1] = scale_y;
    result.m[2][2] = scale_z;
    result.m[3][3] = 1;
    return result;
}

mat4_t mat4_translation(float tx, float ty, float tz)
{
    /*
    | 1,0,0,tx |
    | 0,1,0,ty |
    | 0,0,1,tz |
    | 0,0,0,1  |
    */
   mat4_t result = mat4_get_identity();
   result.m[0][3] = tx;
   result.m[1][3] = ty;
   result.m[2][3] = tz;
   result.m[3][3] = 1; 
return result;
}

mat4_t mat4_rotation_x(float angle)
{
    /*
    | 1  0     0   0 |
    | 0 cosA -sinA 0 |
    | 0 sinA  cosA 0 |
    | 0  0     0   1 |
    */
    float sin_angle = sin(angle);
    float cos_angle = cos(angle);
    mat4_t m = mat4_get_identity();
    m.m[1][1] = cos_angle;
    m.m[1][2] = -sin_angle;
    m.m[2][1] = sin_angle;
    m.m[2][2] = cos_angle;
    return m;
}

mat4_t mat4_rotation_y(float angle)
{
    /*
    | cosA  0 sinA 0 |
    | 0     1  0   0 |
    | -sinA 0 cosA 0 |
    | 0     0  0   1 |
    */
    float sin_angle = sin(angle);
    float cos_angle = cos(angle);
    mat4_t m = mat4_get_identity();
    m.m[0][0] = cos_angle;
    m.m[0][2] = sin_angle;
    m.m[2][0] = -sin_angle;
    m.m[2][2] = cos_angle;
    return m;
}

mat4_t mat4_rotation_z(float angle)
{
    /*
    | cosA -sinA 0  0 |
    | sinA cosA  0  0 |
    | 0     0    1  0 |
    | 0     0    0  1 |
    */
   float sin_angle = sin(angle);
   float cos_angle = cos(angle);
   mat4_t m = mat4_get_identity();
   m.m[0][0] = cos_angle;
   m.m[0][1] = -sin_angle;
   m.m[1][0] = sin_angle;
   m.m[1][1] = cos_angle;
    return m;
}

mat4_t mat4_get_identity()
{
    mat4_t identity_mat = {{
        {1,0,0,0},
        {0,1,0,0},
        {0,0,1,0},
        {0,0,0,1}
    }};
    return identity_mat;
}

vec4_t mat4_mult_vec4(mat4_t m, vec4_t v)
{
    vec4_t result;
    result.x = m.m[0][0] * v.x + m.m[0][1] * v.y + m.m[0][2] * v.z + m.m[0][3] * v.w;
    result.y = m.m[1][0] * v.x + m.m[1][1] * v.y + m.m[1][2] * v.z + m.m[1][3] * v.w;
    result.z = m.m[2][0] * v.x + m.m[2][1] * v.y + m.m[2][2] * v.z + m.m[2][3] * v.w;
    result.w = m.m[3][0] * v.x + m.m[3][1] * v.y + m.m[3][2] * v.z + m.m[3][3] * v.w;
    return result;
}
