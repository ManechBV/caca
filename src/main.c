#include "raylib.h"
#include "raymath.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define OUT_W 750
#define OUT_H 600
#define MAX_ITERATIONS 32

#include "utils.h"
#include "intMap.h"

typedef struct  s_player
{
    double  x;
    double  y;
    double  dir_x;
    double  dir_y;
    double  plane_x;
    double  plane_y;
    double  plane_dist;
    double  fov;
    double  ratio;
}   t_player;

double  abs_d(double i)
{
    if (i < 0)
        return (i * -1);
    return (i);
}

double  dist(double x1, double y1, double x2, double y2)
{
    return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

t_player    *create_player(double x, double y, double fov, double ratio)
{
    t_player    *p;

    p = malloc(sizeof(t_player));
    if (!p)
    {
        printf("ERROR failed to malloc player\n");
        return (NULL);
    }
    p->x = x;
    p->y = y;
    p->fov = deg_to_rad(fov);
    p->dir_x = 0.0f;
    p->dir_y = 1.0f;
    p->plane_x = ratio / 2;
    p->plane_y = 0.0f;
    p->plane_dist = (ratio / 2) / tan(p->fov / 2);
    p->ratio = ratio;
    return (p);
}

void    player_fov_set(t_player *p, double fov)
{
    p->fov = fov;
    p->plane_dist = (p->ratio / 2) / tan(p->fov / 2);
    printf("new player fov: %f\n", rad_to_deg(p->fov));
}

void    draw_player(t_player *p, float scale)
{
    DrawCircle(p->x * scale, p->y * scale, 6.0f, RED);
    DrawLine(p->x * scale, p->y * scale,
            (p->x * scale) + p->dir_x * p->plane_dist * scale,
            (p->y * scale) + p->dir_y * p->plane_dist * scale,
            BLUE);
    DrawLine(
            ((p->x + p->plane_x) * scale) + (p->dir_x * p->plane_dist * scale),
            ((p->y + p->plane_y) * scale) + (p->dir_y * p->plane_dist * scale),
            ((p->x - p->plane_x) * scale) + (p->dir_x * p->plane_dist * scale),
            ((p->y - p->plane_y) * scale) + (p->dir_y * p->plane_dist * scale),
            DARKGREEN);
}

void    raycast_to_img(t_intMap *m, t_player *p, Image *img)
{
    double  dir;
    double  dir_step;
    double  dir_x;
    double  dir_y;

    double  v_length;
    double  h_length;
    double  ray_length;

    double  v_side_dist_x;
    double  v_side_dist_y;
    double  h_side_dist_x;
    double  h_side_dist_y;

    double  v_delta_dist_x;
    double  v_delta_dist_y;
    double  h_delta_dist_x;
    double  h_delta_dist_y;

    int     v_map_x;
    int     v_map_y;
    int     h_map_x;
    int     h_map_y;

    int     side;

    int     i;

    dir = atan2(p->dir_x, p->dir_y) + p->fov / 2;
    dir_step = p->fov / (double)img->width;
    for (int x = 0; x < img->width; x++)
    {
        dir_x = sin(dir);
        dir_y = cos(dir);

        v_length = -1;
        h_length = -1;
        ray_length = -1;

        v_side_dist_x = (double)((int)p->x + (dir_x > 0)) - p->x;
        v_side_dist_y = (dir_y * v_side_dist_x) / dir_x;
        h_side_dist_y = (double)((int)p->y + (dir_y > 0)) - p->y;
        h_side_dist_x = (dir_x * h_side_dist_y) / dir_y;

        v_delta_dist_x = 1.0f - (2.0f * (dir_x < 0));
        v_delta_dist_y = dir_y / abs_d(dir_x);
        h_delta_dist_y = 1.0f - (2.0f * (dir_y < 0));
        h_delta_dist_x = dir_x / abs_d(dir_y);

        v_map_x = (int)(p->x + v_side_dist_x + (0.00001f - (0.00002f * (dir_x < 0))));
        v_map_y = (int)(p->y + v_side_dist_y + (0.00001f - (0.00002f * (dir_y < 0))));
        h_map_x = (int)(p->x + h_side_dist_x + (0.00001f - (0.00002f * (dir_x < 0))));
        h_map_y = (int)(p->y + h_side_dist_y + (0.00001f - (0.00002f * (dir_y < 0))));

        i = 0;
        while (i < MAX_ITERATIONS)
        {
            if (v_map_x < m->w && v_map_y < m->h && v_map_x >= 0 && v_map_y >= 0)
            {
                if (m->map[v_map_y][v_map_x] != 0)
                {
                    v_length = dist(p->x, p->y, p->x + v_side_dist_x, p->y + v_side_dist_y);
                    //v_length = v_side_dist_y - v_delta_dist_y;
                    break ;
                }
            }

            v_side_dist_x += v_delta_dist_x;
            v_side_dist_y += v_delta_dist_y;

            v_map_x = (int)(p->x + v_side_dist_x + (0.00001f - (0.00002f * (dir_x < 0))));
            v_map_y = (int)(p->y + v_side_dist_y + (0.00001f - (0.00002f * (dir_y < 0))));
            i++;
        }

        i = 0;
        while (i < MAX_ITERATIONS)
        {
            if (h_map_x < m->w && h_map_y < m->h && h_map_x >= 0 && h_map_y >= 0)
            {
                if (m->map[h_map_y][h_map_x] != 0)
                {
                    //h_length = h_side_dist_x - h_delta_dist_x;
                    h_length = dist(p->x, p->y, p->x + h_side_dist_x, p->y + h_side_dist_y);
                    break ;
                }
            }

            h_side_dist_x += h_delta_dist_x;
            h_side_dist_y += h_delta_dist_y;

            h_map_x = (int)(p->x + h_side_dist_x + (0.00001f - (0.00002f * (dir_x < 0))));
            h_map_y = (int)(p->y + h_side_dist_y + (0.00001f - (0.00002f * (dir_y < 0))));
            i++;
        }

        if (v_length == -1)
        {
            ray_length = h_length;
            side = 1;
        }
        else if (h_length == -1) 
        {
            ray_length = v_length;
            side = 0;
        }
        else if (v_length < h_length)
        {
            ray_length = v_length;
            side = 0;
        }
        else
        {
            ray_length = h_length;
            side = 1;
        }

        DrawLine(p->x * 30, p->y * 30,
                (p->x * 30) + (dir_x * ray_length * 30),
                (p->y * 30) + (dir_y * ray_length * 30), RED);

        double  diff_ang = atan2(p->dir_x, p->dir_y) - dir;
        ray_length *= cos(diff_ang);

        double  height = (p->plane_dist * (img->height / 2)) / ray_length;
        for (int y = 0; y < img->height; y++)
        {
            Color   col = WHITE;

            if (side == 1)
            {
                col.r -= 20;
                col.g -= 20;
                col.b -= 20;
            }

            if (y > ((img->height / 2) - height) && y < ((img->height / 2) + height))
                ImageDrawPixel(img, x, y, col);
            else
                ImageDrawPixel(img, x, y, BLACK);
        }

        dir -= dir_step;
    }
}

void    update_player(t_player *p)
{
    float   dt = GetFrameTime();
    float   speed = 4.0f;
    float   rot_speed = 3.0f;

    if (IsKeyPressed(KEY_O))
        player_fov_set(p, p->fov + deg_to_rad(2.0));
    if (IsKeyPressed(KEY_P))
        player_fov_set(p, p->fov - deg_to_rad(2.0));
    if (IsKeyDown(KEY_W))
    {
        p->x += p->dir_x * (speed * dt);
        p->y += p->dir_y * (speed * dt);
    }
    if (IsKeyDown(KEY_S))
    {
        p->x -= p->dir_x * (speed * dt);
        p->y -= p->dir_y * (speed * dt);
    }
    if (IsKeyDown(KEY_A))
    {
        double  dir = atan2(p->dir_x, p->dir_y) + (rot_speed * dt);
        p->dir_x = sin(dir);
        p->dir_y = cos(dir);

        double  plane_dir = atan2(p->dir_x, p->dir_y) - (PI / 2);
        p->plane_x = sin(plane_dir) * (p->ratio / 2);
        p->plane_y = cos(plane_dir) * (p->ratio / 2);
    }
    if (IsKeyDown(KEY_D))
    {
        double  dir = atan2(p->dir_x, p->dir_y) - (rot_speed * dt);
        p->dir_x = sin(dir);
        p->dir_y = cos(dir);

        double  plane_dir = atan2(p->dir_x, p->dir_y) - (PI / 2);
        p->plane_x = sin(plane_dir) * (p->ratio / 2);
        p->plane_y = cos(plane_dir) * (p->ratio / 2);
    }
}

int main(void)
{
    InitWindow(1280, 720, "Raycaster by Namek");

    t_intMap    *Map;
    Map = create_intMap(16, 16);
    if (!Map)   return (-1);

    t_player    *Player;
    Player = create_player(4.5f, 4.5f, 80.0f, (double)OUT_W / (double)OUT_H);
    if (!Player)   return (-1);

    generate_random_intMap(Map, 1, 4);
    generate_border_walls(Map);

    Image       out_img = GenImageColor(OUT_W, OUT_H, BLACK);
    Texture2D   render_texture = LoadTextureFromImage(out_img);

    Image   wall_imgs[7] = {
        LoadImage("res/backrooms_texture_0.png"),
        LoadImage("res/backrooms_texture_1.png"),
        LoadImage("res/backrooms_texture_2.png"),
        LoadImage("res/backrooms_texture_3.png"),
        LoadImage("res/backrooms_texture_4.png"),
        LoadImage("res/backrooms_texture_5.png"),
        LoadImage("res/backrooms_texture_6.png")
    };

    while (!WindowShouldClose())
    {
        update_player(Player);
        raycast_to_img(Map, Player, &out_img);
        UpdateTexture(render_texture, out_img.data);

        BeginDrawing();
            ClearBackground(GRAY);
            DrawTextureEx(render_texture, (Vector2){500, 0}, 0.0, 1.0, WHITE);
            draw_intMap(Map, 30.0);
            draw_player(Player, 30.0);
            DrawText(TextFormat("CURRENT FPS: %i", GetFPS()), 0, 0, 20, GREEN);
        EndDrawing();
    }

    UnloadTexture(render_texture);
    UnloadImage(out_img);

    free_intMap(Map);

    CloseWindow();

    return 0;
}
