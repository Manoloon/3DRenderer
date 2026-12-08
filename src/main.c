#include <SDL2/sdl.h>
#include "display.h"
#include "exercises.h"
#include "mesh.h"
#include "globals.h"
#include "vector.h"
#include "gui.h"

// the best approach to get the length dynamically
// use for(int i = 0 ; i < ARRAY_LENGTH(arr); i++)
#define ARRAY_LENGTH(x) (sizeof(x)/sizeof(x[0]))

float fov_factor = 640.0;
int fov_acc = 2;
vec3_t rotation_speed = {0.0,0.0,0.0};
vec2_t world_position ={150,240};
static int mouse_x;
static int mouse_y;
static bool left_click;
uint32_t prev_frame_time = 0;

vec3_t camera ={0.0,0.0,0.0};

// remember 0xFFEE1100 -> 0xAA-RR-GG-BB
bool begin_play(char* _filename)
{
    color_buffer = (uint32_t*)malloc(sizeof(uint32_t) * window_width * window_height);
    if(color_buffer == NULL)
    {;
        fprintf(stderr,"Failed to allocate memory for the color buffer\n");
        return false;
    }
    color_buffer_texture = SDL_CreateTexture(renderer,
                                SDL_PIXELFORMAT_ARGB8888,
                                SDL_TEXTUREACCESS_STREAMING,
                                window_width,window_height);
    if(color_buffer_texture == NULL)
    {
        fprintf(stderr,"FAILED to construct the color buffer texture\n");
        return false;
    }
    // cube
    create_vertex_cube();
    return create_mesh(_filename);
}

int process_input(void)
{
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        // Gui
        gui_process_event(&event);

        switch (event.type)
        {
        case SDL_QUIT:
            is_app_running = false;
            return 0;
        case SDL_KEYDOWN:
            switch (event.key.keysym.sym)
            {
                case SDLK_ESCAPE:
                    is_app_running = false;
                    return 0;
                case SDLK_w:
                    camera.z += 0.1;
                    return 0;
                case SDLK_s:
                    camera.z -= 0.1;
                    return 0;
                case SDLK_a:
                    if(world_position.x > 0)
                        world_position.x-=1;
                    return 0;
                case SDLK_d:
                    if(world_position.x < window_width)
                        world_position.x +=1;
                    return 0;
                case SDLK_UP:
                    if(rotation_speed.x < 0.1)
                        rotation_speed.x +=0.001;
                    return 0;
                case SDLK_DOWN:
                    if(rotation_speed.x > -0.1)
                        rotation_speed.x -=0.001;
                    return 0;
                case SDLK_RIGHT:
                    if(rotation_speed.y < 0.1)
                        rotation_speed.y +=0.001;
                    return 0;
                case SDLK_LEFT:
                    if(rotation_speed.y > -0.1)
                        rotation_speed.y -=0.001;
                    return 0;
                case SDLK_b:
                    show_vertex = !show_vertex;
                    return 0;
                case SDLK_n:
                    show_wireframe = !show_wireframe;
                    return 0;
                case SDLK_m:
                    show_faces = !show_faces;
                    return 0;
                case SDLK_c:
                    turn_culling_on = !turn_culling_on;
                    return 0;
                case SDLK_SPACE:
                    rotation_speed.z = rotation_speed.z == 0.0 ? 0.005 : 0.0; 
                    return 0;
                case SDL_MOUSEMOTION:
                    mouse_x = event.motion.x;
                    mouse_y = event.motion.y;
                    return 0;
                case SDL_MOUSEBUTTONDOWN:
                    left_click = true;
                    if(fov_factor < 3000)
                        fov_factor +=fov_acc;
                    return 0;
                case SDL_MOUSEBUTTONUP:
                    left_click = false;
                    return 0;
                default:
                    return 0;
            }
        }
    }
    return 0;
}

void draw(void)
{
    draw_grid(0xFF646464,8);
    vec2_t newPos = {window_width-200,window_height/2};
    draw_vertex_cube(newPos);
    //draw_filled_triangle(300,50,50,300,500,600,0xFF34FFFF);
    //draw_minsky_circle(window_width/2,window_height/2,1000,0xFF34FFFF);
    draw_mesh();
    renderColorBuffer();
    // Gui
    gui_end();

    clearColorBuffer(0xFF000000);
    SDL_RenderPresent(renderer);
}

void update(void)
{  
    prev_frame_time = SDL_GetTicks();
    update_vertex_cube(fov_factor,rotation_speed,camera);
    update_mesh(world_position,fov_factor,rotation_speed,camera);
}

void free_resources(void)
{
    free(color_buffer);
    free(mesh.vertices);
    free(mesh.faces);
}

int main(int argc, char* argv[])
{
    char* filename = NULL;
    if(argc > 1)
    {
        filename = argv[1];
    }
    is_app_running = init_window();
    if(!begin_play(filename))
    {
        is_app_running = false;
    }
    gui_init(window,renderer);
    while(is_app_running)
    {
        int time_to_wait = FRAME_TARGET_TIME - (SDL_GetTicks() + prev_frame_time);
        if(time_to_wait > 0 && time_to_wait <= FRAME_TARGET_TIME)
        {
            SDL_Delay(time_to_wait);
        }
        // GUi
        gui_begin();

        process_input();
        gui_build();
        update();
        draw();
    }
    destroy_window();
    gui_shutdown();
    free_resources();
    return 0;
}
