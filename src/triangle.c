#include "triangle.h"
#include "display.h"
#include "vector.h"

void single_swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void draw_filled_triangle(int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color)
{
    // sort vectors by y
    if(y0 > y1)
    {
        //vec2_swap(&x0,&y0,&x1,&y1);
        single_swap(&x0,&x1);
        single_swap(&y0,&y1);
    }
    if(y1 > y2)
    {
        //vec2_swap(&x1,&y1,&x2,&y2);
        single_swap(&x1,&x2);
        single_swap(&y1,&y2);
    }
    if(y0 > y1)
    {
        //vec2_swap(&x0,&y0,&x1,&y1);
        single_swap(&x0,&x1);
        single_swap(&y0,&y1);
    }
    if(y1 == y2)
    {
        draw_flat_bottom_triangle(x0,y0,x1,y1,x2,y2,color);
    }
    else if (y0 == y1)
    {
        draw_flat_top_triangle(x0,y0,x1,y1,x2,y2,color);
    }
    else
    {
        // calc middle X and Y
        int my = y1;
        int mx = (int)x0 + (float)((x2 - x0) * (y1 - y0)) / (y2 - y0);
        draw_flat_bottom_triangle(x0, y0, x1, y1, mx, my, color);
        draw_flat_top_triangle(x1, y1, mx, my, x2, y2, color);
    }
}

void draw_flat_bottom_triangle(int x0,int y0,int x1,int y1,int x2,int y2, uint32_t color)
{
    // start with v0 
    // calc the inverse slopes m = deltaX/deltY
    float inv_slope_left = (float)(x1 - x0) / (y1 - y0);
    float inv_slope_right =(float)(x2 - x0) / (y2 - y0);
    float x_start = x0;
    float x_end = x0;
    // loop from y0 to y2
    for(int i = y0; i <= y2;i++)
    {
        // draw a line from x_start to x_end
        //draw_line_DDA(x_start,i,x_end,i,color);
        if(x_start > x_end)
        {
            for(int j = x_end; j <= x_start;j++)
            {
                draw_pixel(j,i,color);
            }
        }
        else
        {
            for(int j = x_start; j <= x_end;j++)
            {
                draw_pixel(j,i,color);
            }
        }
        // based on the slopes, calculate the new x_start and x_end
        // increment x_start and x_end for the next scanline
        x_start += inv_slope_left;
        x_end += inv_slope_right;
    }
}

void draw_flat_top_triangle(int x0,int y0,int x1,int y1,int x2,int y2, uint32_t color)
{
    // calc the inverse slopes m = deltaX/deltY
    float inv_slope_left = (float)(x2 - x0) / (y2 - y0);
    float inv_slope_right = (float)(x2 - x1) / (y2 - y1);
    float x_start = x2;
    float x_end = x2;
    // loop from y2 to y0
    for(int i = y2; i >= y0;i--)
    {
        // draw a line from x_start to x_end
        //draw_line_DDA(x_start,i,x_end,i,color);
        if(x_start > x_end)
        {
            for(int j = x_end; j <= x_start;j++)
            {
                draw_pixel(j,i,color|0xFF33AA33);
            }
        }
        else
        {
            for(int j = x_start; j <= x_end;j++)
            {
                draw_pixel(j,i,color|0xFF33AA33);
            }
        }
        // based on the slopes, calculate the new x_start and x_end
        // Decrement x_start and x_end for the next scanline
        x_start -= inv_slope_left;
        x_end -= inv_slope_right;
    }
}
