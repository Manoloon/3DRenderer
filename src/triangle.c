#include "triangle.h"
#include "vector.h"

void draw_filled_triangle(vec2_t v0, vec2_t v1, vec2_t v2, uint32_t color)
{
    // sort vectors by y
    if(v0.y > v1.y)
    {
        vec2_swap(&v0,&v1);
    }
    if(v1.y > v2.y)
    {
        vec2_swap(&v1,&v2);
    }
    if(v0.y > v1.y)
    {
        vec2_swap(&v0,&v1);
    }
    // calc middle X and Y
    int mY = v1.y;
    int mX = (((v2.x - v0.x)*(v1.y - v0.y))/(v2.y - v0.y))+v0.x; 
    // draw flat-bottom triangle

    // draw flat-top triangle
}

void draw_flat_bottom_triangle(vec2_t v0, vec2_t v1, vec2_t v2, uint32_t color)
{
    // start with v0 
    // calc the slopes 
    // loop from y0 to y2
        // based on the slopes, calculate the new x_start and x_end
        // draw a line from x_start to x_end
        // increment x_start and x_end for the next scanline
}

void draw_flat_top_triangle(vec2_t v0, vec2_t v1, vec2_t v2, uint32_t color)
{
}
