#include "vector.h"
#include <math.h>

float vec2_length(vec2_t v)
{
    return sqrt(v.x * v.x + v.y * v.y);
}

float vec2_length_squared(vec2_t v)
{
    return v.x * v.x + v.y * v.y;
}

vec2_t vec2_add(vec2_t a, vec2_t b)
{
    vec2_t new_vec = {a.x + b.x, a.y + b.y};

    return new_vec;
}

vec2_t vec2_sub(vec2_t a, vec2_t b)
{
    vec2_t new_vec = {a.x - b.x, a.y - b.y};
    return new_vec;
}

vec2_t vec2_mult(vec2_t a, float factor)
{
    vec2_t new_vec = {a.x * factor, a.y * factor};
    return new_vec;
}

vec2_t vec2_div(vec2_t a, float factor)
{
    if (factor <= 0.0)
    {
        return a;
    }
    vec2_t new_vec = {a.x / factor, a.y / factor};
    return new_vec;
}

float vec2_dot_product(vec2_t a, vec2_t b)
{
    vec2_t norm_a = vec2_normalized(a);
    vec2_t norm_b = vec2_normalized(b);
    return (norm_a.x * norm_a.x) + (norm_a.y * norm_a.y);
}

vec2_t vec2_normalized(vec2_t vec)
{
    float magnitud = vec2_length(vec);
    if(magnitud == 0)
    {
        return vec;
    }
    vec2_t new_vec = 
    {
        .x = vec.x /= magnitud,
        .y = vec.y /= magnitud
    };
    return new_vec;
}

float vec3_length(vec3_t v)
{
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

float vec3_length_squared(vec3_t v)
{
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

vec3_t vec3_add(vec3_t a, vec3_t b)
{
    vec3_t new_vec = {a.x + b.x, a.y + b.y, a.z + b.z};
    return new_vec;
}

vec3_t vec3_sub(vec3_t a, vec3_t b)
{
    vec3_t new_vec = {a.x - b.x, a.y - b.y, a.z - b.z};
    return new_vec;
}

vec3_t vec3_mult(vec3_t a, float factor)
{
    vec3_t new_vec = {a.x * factor, a.y * factor, a.z * factor};
    return new_vec;
}

vec3_t vec3_div(vec3_t a, float factor)
{
    if (factor <= 0.0)
    {
        return a;
    }
    vec3_t new_vec = {a.x / factor, a.y / factor, a.z / factor};
    return new_vec;
}

vec3_t vec3_projection(vec3_t v)
{
    if (v.z < 1.0)
    {
        vec3_t result = {v.x, v.y, 1};
        return result;
    }
    const float Rz = 1.f / v.z;
    vec3_t result = {v.x * Rz, v.y * Rz, 1};
    return result;
}

vec3_t vec3_cross_product(vec3_t a, vec3_t b)
{
    vec3_t new_vec = {.x = a.y * b.z - a.z * b.y,
                      .y = a.z * b.x - a.x * b.z,
                      .z = a.x * b.y - a.y * b.x};
    return new_vec;
}

float vec3_dot3D(vec3_t a, vec3_t b)
{
    vec3_t norm_a = vec3_normalized(a);
    vec3_t norm_b = vec3_normalized(b);
    return (norm_a.x * norm_a.x) + (norm_a.y * norm_a.y) + (norm_a.z * norm_b.z);
}

float vec3_dot2D(vec3_t a, vec3_t b)
{
    vec3_t norm_a = vec3_normalized(a);
    vec3_t norm_b = vec3_normalized(b);
    return (norm_a.x * norm_a.x) + (norm_a.y * norm_a.y);
}

vec3_t vec3_normalized(vec3_t vec)
{
    float magnitud = vec3_length(vec);
    if(magnitud == 0)
    {
        return vec;
    }
    vec3_t new_vec = 
    {
        .x = vec.x /= magnitud,
        .y = vec.y /= magnitud,
        .z = vec.z /= magnitud
    };
    return new_vec;
}

float vec3_dot_product(vec3_t a, vec3_t b)
{
    return 0.0;
}

vec3_t vec3_rotate_z(vec3_t vec, float angle)
{
    vec3_t rotated = {vec.x * cos(angle) - vec.y * sin(angle), vec.y * cos(angle) + vec.x * sin(angle), vec.z};
    return rotated;
}

vec3_t vec3_rotate_x(vec3_t vec, float angle)
{
    vec3_t rotated = {.x = vec.x,
                      .y = vec.y * cos(angle) - vec.z * sin(angle),
                      .z = vec.z * cos(angle) + vec.y * sin(angle)};
    return rotated;
}

vec3_t vec3_rotate_y(vec3_t vec, float angle)
{
    vec3_t rotated = {.x = vec.x * cos(angle) - vec.z * sin(angle),
                      .y = vec.y,
                      .z = vec.z * cos(angle) + vec.x * sin(angle)};
    return rotated;
}
