#include "mesh.h"
#include "display.h"
#include "exercises.h"
#include "globals.h"
#include "parser.h"
#include "matrix.h"
#include "vector.h"
#include "triangle.h"

mesh_t mesh = {
    .vertices = NULL, 
    .faces = NULL, 
    .rotation = {0.0, 0.0, 0.0},
    .location = {0.0, 0.0, 0.0},
    .scale = {1.0, 1.0, 1.0} };
dynarray_t *triangles_to_render = NULL;

bool create_mesh(char *filename)
{
    triangles_to_render = dynArray_create(sizeof(triangle_t));
    if (triangles_to_render == NULL)
    {
        fprintf(stderr, "Create Mesh: failed to load obj file\n");
        return false;
    }
    const char *file = "assets/cube.obj";
    // loading obj
    if (filename != NULL)
    {
        file = filename;
    }

    bool bsuccess = start_parsing(file, &mesh);
    return bsuccess;
}
void update_mesh(vec2_t position, float FOV, vec3_t rot_speed, vec3_t camera)
{
    int faces_num = (int)dynArray_get_size(mesh.faces);
    mesh.rotation.x += rot_speed.x;
    mesh.rotation.y += rot_speed.y;
    mesh.rotation.z += rot_speed.z;
    mesh.scale.x += 0.001;
    mesh.scale.y += 0.001;
    mesh.location.z = camera.z + 10;
    
    mat4_t matrix_scale = mat4_scale(mesh.scale.x,mesh.scale.y,mesh.scale.z);
    mat4_t matrix_translation = mat4_translation(mesh.location.x,mesh.location.y,mesh.location.z);
    mat4_t matrix_rotation_x = mat4_rotation_x(mesh.rotation.x);
    mat4_t matrix_rotation_y = mat4_rotation_y(mesh.rotation.y);
    mat4_t matrix_rotation_z = mat4_rotation_z(mesh.rotation.z);

    for (int i = 0; i < faces_num; i++)
    {
        face_t *current_face = dynArray_get_item(mesh.faces, i);
        vec3_t *face_vertices[3];
        face_vertices[0] = dynArray_get_item(mesh.vertices, current_face->a - 1);
        face_vertices[1] = dynArray_get_item(mesh.vertices, current_face->b - 1);
        face_vertices[2] = dynArray_get_item(mesh.vertices, current_face->c - 1);

        triangle_t projected_triangle;
        // Transform vertex
        vec4_t transformed_vertices[3];
        for (int j = 0; j < 3; j++)
        {
            vec4_t transformed_vertex = vec3_to_vec4(*face_vertices[j]);
            transformed_vertex = mat4_mult_vec4(matrix_scale,transformed_vertex);
            transformed_vertex = mat4_mult_vec4(matrix_rotation_x,transformed_vertex);
            transformed_vertex = mat4_mult_vec4(matrix_rotation_y,transformed_vertex);
            transformed_vertex = mat4_mult_vec4(matrix_rotation_z,transformed_vertex);
            transformed_vertex = mat4_mult_vec4(matrix_translation,transformed_vertex);
            transformed_vertices[j] = transformed_vertex;
        }
        float tmp_avg_depth = (transformed_vertices[0].x + transformed_vertices[1].z + transformed_vertices[2].z )/3.0;
        // backface culling check
        if (turn_culling_on)
        {
            vec3_t vecA = vec4_to_vec3(transformed_vertices[0]);
            vec3_t vecB = vec4_to_vec3(transformed_vertices[1]);
            vec3_t vecC = vec4_to_vec3(transformed_vertices[2]);
            // phase 1 : find vec B-A an C-A
            vec3_t diffBA = vec3_sub(vecB, vecA);
            vec3_normalized(&diffBA);
            vec3_t diffCA = vec3_sub(vecC, vecA);
            vec3_normalized(&diffCA);
            // phase 2 : thake their cross product and find the perpendicular normal N
            vec3_t normal = vec3_cross_product(diffBA, diffCA);
            vec3_normalized(&normal);
            // phase 3 : find the cam ray vector by substracting the cam position from vecA
            vec3_t cam_ray = vec3_sub(camera, vecA);
            vec3_normalized(&cam_ray);
            // phase 4 : take the dot product between the normal and the cam_ray
            float facing = vec3_dot3D(normal, cam_ray);
            // phase 5 : if the dot product < 0 return false;
            if (facing < 0)
            {
                continue;
            }
        }
        ///////////////////////////////////////////
        // Project them only if not being culled
        for (int j = 0; j < 3; j++)
        {
            vec2_t projected_point = project2D(FOV, vec4_to_vec3(transformed_vertices[j]));
            projected_point.x += position.x;
            projected_point.y += position.y;
            projected_triangle.points[j] = projected_point;
            projected_triangle.avg_depth = tmp_avg_depth;
        }
        uint8_t bSuccess = dynArray_push_back(triangles_to_render, &projected_triangle);
        if (bSuccess != 0)
        {
            exit(EXIT_FAILURE);
        }
    }
    // Sorting triangles
    int triangle_nums = dynArray_get_size(triangles_to_render);
    for(int i = 1; i < triangle_nums;i++)
    {
        if(dynArray_is_empty(triangles_to_render))
        {
            printf("triangles_to_render is empty\n");
            return;
        }
        triangle_t* itemA = dynArray_get_item(triangles_to_render,i-1);
        triangle_t* itemB = dynArray_get_item(triangles_to_render,i);
        if(itemA == NULL || itemB == NULL) 
        {
            continue;
        }
        if( itemA->avg_depth > itemB->avg_depth )
        {
            dynArray_swap(triangles_to_render,i-1,i);
        }
    }
}

void draw_mesh(void)
{
    int triangle_length = (int)dynArray_get_size(triangles_to_render);
    for (int i = 0; i < triangle_length; i++)
    {
        triangle_t *triangle = dynArray_get_item(triangles_to_render, i);
        if(show_vertex)
        {
            draw_rect(triangle->points[0].x, triangle->points[0].y, 3, 3, 0xFFFF00FF);
            draw_rect(triangle->points[1].x, triangle->points[1].y, 3, 3, 0xFFFF00FF);
            draw_rect(triangle->points[2].x, triangle->points[2].y, 3, 3, 0xFFFF00FF);
        }

        if (show_faces)
        {
            draw_filled_triangle(triangle->points[0].x,
                                 triangle->points[0].y,
                                 triangle->points[1].x,
                                 triangle->points[1].y,
                                 triangle->points[2].x,
                                 triangle->points[2].y,
                                 0xFF00FF00);
        }
        if (show_wireframe)
        {
            draw_triangle(triangle->points[0].x,
                          triangle->points[0].y,
                          triangle->points[1].x,
                          triangle->points[1].y,
                          triangle->points[2].x,
                          triangle->points[2].y,
                          0xFFFF0000);
        }
    }
    dynArray_clear(triangles_to_render);
}
