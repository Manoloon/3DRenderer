#ifndef VECTOR_H
#define VECTOR_H

typedef struct
{
    float x;
    float y;
}vec2_t;

typedef struct
{
    float x;
    float y;
    float z;
}vec3_t;

typedef struct
{
    float x;
    float y;
    float z;
    float w;
}vec4_t;

/// Vector2D
float vec2_length(vec2_t v);
float vec2_length_squared(vec2_t v);
void vec2_swap(int* x0,int* y0,int* x1,int* y1);
vec2_t vec2_add(vec2_t a,vec2_t b);
vec2_t vec2_sub(vec2_t a,vec2_t b);
vec2_t vec2_mult(vec2_t a, float factor);
vec2_t vec2_div(vec2_t a, float factor);
void vec2_normalized(vec2_t* vec);
float vec2_dot_product(vec2_t a, vec2_t b);

/// Vector3D 
float vec3_length(vec3_t v);
float vec3_length_squared(vec3_t v);
vec3_t vec3_add(vec3_t a , vec3_t b);
vec3_t vec3_sub(vec3_t a , vec3_t b);
vec3_t vec3_mult(vec3_t a , float factor);
vec3_t vec3_div(vec3_t a , float factor);
vec3_t vec3_projection(vec3_t v);
vec3_t vec3_cross_product(vec3_t a , vec3_t b);
void vec3_normalized(vec3_t* vec);
float vec3_dot3D(vec3_t a , vec3_t b);
float vec3_dot2D(vec3_t a , vec3_t b);
vec3_t vec3_rotate_x(vec3_t vec,float angle);
vec3_t vec3_rotate_y(vec3_t vec,float angle);
vec3_t vec3_rotate_z(vec3_t vec,float angle);

vec3_t vec4_to_vec3(vec4_t vec4);
// Vector 4D
vec4_t vec3_to_vec4(vec3_t in_vec);

#endif
