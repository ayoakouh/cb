/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoakouh <ayoakouh@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/18 17:56:36 by ayoakouh          #+#    #+#             */
/*   Updated: 2025/11/23 11:31:32 by ayoakouh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

bool is_door_blocking(t_mlx_helper *mlx,int x, int y, int type);
void rotate_right(t_mlx_helper *mlx, t_player *player)
{
    double old_dirx;
    double old_planex;
    double speed_rot;
    int drawEnd;
    int drawStart;

    speed_rot = -0.1; // Negative for right rotation
    old_dirx = player->dir_x;
    old_planex = player->plane_x;

    player->dir_x = player->dir_x * cos(speed_rot) - player->dir_y * sin(speed_rot);
    player->dir_y = old_dirx * sin(speed_rot) + player->dir_y * cos(speed_rot);

    player->plane_x = player->plane_x * cos(speed_rot) - player->plane_y * sin(speed_rot);
    player->plane_y = old_planex * sin(speed_rot) + player->plane_y * cos(speed_rot);
}

int get_color(mlx_texture_t **texture, int side, double raydir_y, double raydir_x,
              int x, int y, double dist_to_wall, double pos_x, double pos_y, int lineHeight, int drawStart, int drawEnd, int did_we_hit_a_door)
{
    int texture_index;
    double wx;
    int tx;
    int ty;
    double step_size;
    int color;

    if (side == 1)
    {
        wx = pos_x + dist_to_wall * raydir_x;
        if (did_we_hit_a_door == 1)
            texture_index = 4;
        else if (raydir_y > 0)
            texture_index = 0;
        else
            texture_index = 1;
    }
    else
    {
        wx = pos_y + dist_to_wall * raydir_y;
        if (did_we_hit_a_door == 1)
            texture_index = 4;
        else if (raydir_x > 0)
            texture_index = 3;
        else
            texture_index = 2;
    }
    wx -= floor(wx);
    tx = (int)(wx * (double)texture[texture_index]->width);
    step_size = (double)texture[texture_index]->height / (double)lineHeight;
    ty = (int)((y - drawStart) * step_size);

    tx = tx % texture[texture_index]->width;
    ty = ty % texture[texture_index]->height;
    uint32_t *pixels_32bit = (uint32_t *)texture[texture_index]->pixels;

    color = pixels_32bit[ty * texture[texture_index]->width + tx];

    return color;
}

void raycast(t_mlx_helper *mlx_utils, t_utils *utils, t_player *player)
{
    int x = 0;
    int y = 0;
    int side = 0;
    clear_img(mlx_utils);

    while (x < SCREEN_WIDTH)
    {
        player->camera_x = 2 * x / (double)SCREEN_WIDTH - 1;
        player->raydir_x = player->dir_x + player->plane_x * player->camera_x;
        player->raydir_y = player->dir_y + player->plane_y * player->camera_x;
        player->mapX = (int)player->pos_x;
        player->mapY = (int)player->pos_y;
        if (player->raydir_x == 0)
            player->deltaX = 999999999999999999;
        else
            player->deltaX = fabs(1.0 / player->raydir_x);

        if (player->raydir_y == 0)
            player->deltaY = 999999999999999999;
        else
            player->deltaY = fabs(1.0 / player->raydir_y);
        if (player->raydir_x < 0)
        {
            mlx_utils->stepX = -1;
            mlx_utils->dist_rayX = (player->pos_x - player->mapX) * player->deltaX;
        }
        else if (player->raydir_x >= 0)
        {
            mlx_utils->stepX = 1;
            mlx_utils->dist_rayX = (player->mapX + 1.0 - player->pos_x) * player->deltaX;
        }
        if (player->raydir_y < 0)
        {
            mlx_utils->stepY = -1;
            mlx_utils->dist_rayY = (player->pos_y - player->mapY) * player->deltaY;
        }
        else if (player->raydir_y >= 0)
        {
            mlx_utils->stepY = +1;
            mlx_utils->dist_rayY = (player->mapY + 1.0 - player->pos_y) * player->deltaY;
        }
        int did_we_hit_a_door = 0; // 0 
        side = check_hit(mlx_utils, &did_we_hit_a_door);
        if (side == 0)
            mlx_utils->dist_to_wall = mlx_utils->dist_rayX - player->deltaX;
        else
            mlx_utils->dist_to_wall = mlx_utils->dist_rayY - player->deltaY;
        int lineHeight = (int)(SCREEN_HEIGHT / mlx_utils->dist_to_wall);
        int drawStart = -lineHeight / 2 + SCREEN_HEIGHT / 2;
        int drawEnd = lineHeight / 2 + SCREEN_HEIGHT / 2;
        int real_drawStart = drawStart;
        int real_drawEnd = drawEnd;
        if (drawStart < 0)
            drawStart = 0;
        if (drawEnd >= SCREEN_HEIGHT)
            drawEnd = SCREEN_HEIGHT - 1;

        for (int y = drawStart; y < drawEnd; y++)
        {
            // 0xFFFFFF
            mlx_put_pixel(mlx_utils->img, x, y, get_color(mlx_utils->texture, side, player->raydir_y, player->raydir_x, x, y, mlx_utils->dist_to_wall, player->pos_x, player->pos_y, lineHeight, real_drawStart, real_drawEnd, did_we_hit_a_door));
        }
        for (int y = drawEnd; y < SCREEN_HEIGHT; y++)
        { // draw floor;
            mlx_put_pixel(mlx_utils->img, x, y, 0xFF000080);
        }
        // draw celing
        for (int y = 0; y < drawStart; y++)
        {
            mlx_put_pixel(mlx_utils->img, x, y, 0xFFF0000);
        }
        x++;
    }
    // printf("%f\n", mlx_utils->dist_to_wall);
}

void rotate_left(t_mlx_helper *mlx, t_player *player)
{
    double old_dirx;
    double old_planex;
    double speed_rot;

    speed_rot = 0.1;
    old_dirx = player->dir_x;
    old_planex = player->plane_x;

    player->dir_x = player->dir_x * cos(speed_rot) - player->dir_y * sin(speed_rot);
    player->dir_y = old_dirx * sin(speed_rot) + player->dir_y * cos(speed_rot);

    player->plane_x = player->plane_x * cos(speed_rot) - player->plane_y * sin(speed_rot);
    player->plane_y = old_planex * sin(speed_rot) + player->plane_y * cos(speed_rot);
}

void move_left(t_player *player, char **map, t_mlx_helper *mlx)
{
    double new_x = player->pos_x - player->dir_y * player->move_speed;
    double new_y = player->pos_y + player->dir_x * player->move_speed;

    if (map[(int)player->pos_y][(int)new_x] != '1' && !is_door_blocking(mlx, (int)new_x, (int)player->pos_y, 0))
        player->pos_x = new_x;
    if (map[(int)new_y][(int)player->pos_x] != '1' && !is_door_blocking(mlx, (int)player->pos_x, (int)new_y, 0))
        player->pos_y = new_y;

}

void move_right(t_player *player, char **map, t_mlx_helper *mlx)
{
    double new_x = player->pos_x + player->dir_y * player->move_speed;
    double new_y = player->pos_y - player->dir_x * player->move_speed;

    if (map[(int)player->pos_y][(int)new_x] != '1' && !is_door_blocking(mlx, (int)new_x, (int)player->pos_y, 0))
        player->pos_x = new_x;
    if (map[(int)new_y][(int)player->pos_x] != '1' && !is_door_blocking(mlx, (int)player->pos_x, (int)new_y, 0))
        player->pos_y = new_y;
}

char find_player(char **map, int *player_place)
{
    int i = 0;
    int j = 0;

    while (map[i])
    {
        j = 0;
        while (map[i][j])
        {
            if (map[i][j] == 'N' || map[i][j] == 'S' || map[i][j] == 'E' || map[i][j] == 'W')
            {
                player_place[0] = j;
                player_place[1] = i;
                return (map[i][j]);
            }
            j++;
        }
        i++;
    }
    return 0;
}

void find_h_w_for_map(char **map, int *map_h_w)
{
    int i = lent(map) - 1;
    int j = 0;
    int r = 0;

    while (map[j])
    {
        r = 0;
        while (map[j][r])
        {
            r++;
        }
        j++;
    }
    map_h_w[0] = i;
    map_h_w[1] = r - 1;
}


void draw_map_(t_utils *util, t_mlx_helper *mlx_utils)
{
    int color = 0;
    int map_height = lent(util->map);
    int map_y = 0;

    while (map_y < map_height)
    {
        int map_width = strlen(util->map[map_y]);
        int map_x = 0;
        while (map_x < map_width)
        {
            int py = 0;
            while (py < mlx_utils->tail - 1)
            {
                int px = 0;
                while (px < mlx_utils->tail - 1)
                {
                    int screen_x = map_x * mlx_utils->tail + px;
                    int screen_y = map_y * mlx_utils->tail + py;

                    if (screen_x < SCREEN_WIDTH && screen_y < SCREEN_HEIGHT)
                    {
                        if (util->map[map_y][map_x] == '1')
                        {
                            color = 0x8D5557;
                        }
                        if (util->map[map_y][map_x] == '0')
                        {
                            color = 0x00b025;
                        }
                        if (util->map[map_y][map_x] == 'D')
                            color = 0x00FF55;
                        mlx_put_pixel(mlx_utils->mini_map_img, screen_x, screen_y, color);
                    }
                    px++;
                }
                py++;
            }
            map_x++;
        }
        map_y++;
    }
}

void check_derction_player(t_player *player, char der)
{
    if (der == 'N')
    {
        player->dir_x = 0;
        player->dir_y = -1;
        player->plane_x = 0.66;
        player->plane_y = 0;
    }

    if (der == 'E')
    {
        player->dir_x = 1;
        player->dir_y = 0;
        player->plane_x = 0;
        player->plane_y = 0.66;
    }

    if (der == 'S')
    {
        player->dir_x = 0;
        player->dir_y = 1;
        player->plane_x = -0.66;
        player->plane_y = 0;
    }

    if (der == 'W')
    {
        player->dir_x = -1;
        player->dir_y = 0;
        player->plane_x = 0;
        player->plane_y = -0.66;
    }
}

void draw_player(t_mlx_helper *mlx, int player_x, int player_y, int min_x, int min_y)
{
    int player_size = 5; // Size of player dot
    float player_screen_x = mlx->minimap_x + ((player_x - min_x) * mlx->minimap_scale);
    float player_screen_y = mlx->minimap_y + ((player_y - min_y) * mlx->minimap_scale);

    
    int py = 0;
    while (py <= player_size)
    {
        int px = 0;
        while (px <= player_size)
        {
            int screen_x = player_screen_x + px;
            int screen_y = player_screen_y + py;
            if (screen_x >= 0 && screen_x < mlx->minimap_size && 
                screen_y >= 0 && screen_y < mlx->minimap_size)
            {
                mlx_put_pixel(mlx->mini_map_img, screen_x, screen_y,0x43ff64cf);
            }
            px++;
        }
        py++;
    }
}
void clear_img(t_mlx_helper *mlx)
{
    int x = 0;
    int y = 0;
    while (y < SCREEN_HEIGHT)
    {
        x = 0;
        while (x < SCREEN_WIDTH)
        {
            mlx_put_pixel(mlx->img, x, y, 0x000000);
            x++;
        }
        y++;
    }
}


void clear_img_mini_map(t_mlx_helper *mlx)
{
    int x = 0;
    int y = 0;
    while (y < mlx->minimap_size)
    {
        x = 0;
        while (x < mlx->minimap_size)
        {
            mlx_put_pixel(mlx->mini_map_img, x, y, 0x000000);
            x++;
        }
        y++;
    }
}
bool check_blocking_by_door(t_mlx_helper *mlx, int x, int y, float threshold)
{
    int i = 0;

    if (mlx->utils->map[y][x] == 'D')
    {
        while (i < mlx->utils->total_doors)
        {
            if (mlx->utils->doors[i].map_x == x && mlx->utils->doors[i].map_y == y)
            {
                if (mlx->utils->doors[i].animation_progress < threshold)
                  return true;
                else
                    return false;
            }
            i++;
        }
        return true;
    }
    else
        return false;
}

bool is_door_blocking(t_mlx_helper *mlx,int x, int y, int type) //0 == check for movemint 1 == check for ray 
{
    float threshold_for_ray = 0.95;
    float threshold_for_movement = 0.4;

    if (type == 0)
         return(check_blocking_by_door(mlx, x, y, threshold_for_movement));
    else if (type == 1)
       return(check_blocking_by_door(mlx, x, y, threshold_for_ray));
    return false;
}

void move_forward(t_player *player, char **map, t_mlx_helper *mlx)
{
    double new_x;
    double new_y;

    player->move_speed = 0.5;

    new_x = player->pos_x + player->dir_x * player->move_speed;
    new_y = player->pos_y + player->dir_y * player->move_speed;

    if (map[(int)player->pos_y][(int)new_x] != '1' && !is_door_blocking(mlx, (int)new_x, (int)player->pos_y, 0))
        player->pos_x = new_x;
    if (map[(int)new_y][(int)player->pos_x] != '1' && !is_door_blocking(mlx, (int)player->pos_x, (int)new_y, 0))
        player->pos_y = new_y;
}

void move_back(t_player *player, char **map, t_mlx_helper *mlx)
{
    double new_x = player->pos_x - player->dir_x * player->move_speed;
    double new_y = player->pos_y - player->dir_y * player->move_speed;

    if (map[(int)player->pos_y][(int)new_x] != '1' && !is_door_blocking(mlx, (int)new_x, (int)player->pos_y, 0))
        player->pos_x = new_x;

    if (map[(int)new_y][(int)player->pos_x] != '1' && !is_door_blocking(mlx, (int)player->pos_x, (int)new_y, 0))
        player->pos_y = new_y;
}

void update_doors_info(t_mlx_helper *mlx)
{

    float door_x;
    float door_y;

    float diff_x;
    float diff_y;

    float distance;

    int i = 0;

    while(i < mlx->utils->total_doors)
    {
        door_x = mlx->utils->doors[i].map_x + 0.5;
        door_y = mlx->utils->doors[i].map_y + 0.5;

        diff_x = mlx->player->pos_x - door_x;
        diff_y = mlx->player->pos_y - door_y;

        distance = sqrt(diff_x * diff_x + diff_y * diff_y);

        if (distance > mlx->utils->doors[i].activation_distance && mlx->utils->doors[i].state == 2)
        {
                mlx->utils->doors[i].state = 0;
                mlx->utils->doors[i].animation_progress = 0.0;

        }
        else if (mlx->utils->doors[i].state == 2)
        {
            i++;
            continue;
        }

        if (distance < mlx->utils->doors[i].activation_distance)
        {
            if (mlx->utils->doors[i].state == 0)
            {
                mlx->utils->doors[i].state = 1;
                mlx->utils->doors[i].animation_progress = 0.0;
            }            
        }
        if (mlx->utils->doors[i].state == 1)
        {
            mlx->utils->doors[i].animation_progress += 0.5;
            if (mlx->utils->doors[i].animation_progress >= 1.0)
            {
                mlx->utils->doors[i].animation_progress = 1.0;
                mlx->utils->doors[i].state = 2; 
            }
        }

        i++;
    }

}



void mini_map(t_mlx_helper *mlx)
{
    clear_img_mini_map(mlx);
    int map_player_x = (int)mlx->player->pos_x;
    int map_player_y = (int)mlx->player->pos_y;
    int min_x = map_player_x - mlx->minimap_zone;
    int max_x = map_player_x + mlx->minimap_zone ;
    int min_y = map_player_y - mlx->minimap_zone;
    int max_y = map_player_y + mlx->minimap_zone;



if (min_x < 0)
    min_x = 0;
if (min_y < 0)
    min_y = 0;
    int total_rows = 0;
    while (mlx->utils->map[total_rows])
        total_rows++;
    
    if (max_y > total_rows)
        max_y = total_rows;



    int color = 0;
    int map_y = min_y;

    while (map_y < max_y)
    {
               // Safety check: ensure row exists
        if (!mlx->utils->map[map_y])
            break;
        
        // Calculate THIS row's actual length
        int row_length = 0;
        while (mlx->utils->map[map_y][row_length])
            row_length++;
        
        // Clamp max_x to THIS row's length
        int current_max_x = max_x;
        if (current_max_x > row_length)
            current_max_x = row_length;

        int map_x = min_x;
        while (map_x < max_x)
        {
            int py = 0;
            while (py <= (int)mlx->minimap_scale -  1)
            {
                int px = 0;
                while (px <= (int)mlx->minimap_scale - 1)
                {
                    
                    int screen_x = mlx->minimap_x + ((map_x - min_x) * mlx->minimap_scale) + px;
                    int screen_y = mlx->minimap_y + ((map_y - min_y) * mlx->minimap_scale) + py;
                    if (screen_x >= 0 && screen_x < mlx->minimap_size && screen_y >= 0 && screen_y < mlx->minimap_size)
                    {
                        //printf("[%c]\n", mlx->utils->map[map_y][map_x]);;
                        if (mlx->utils->map[map_y][map_x] == '1')
                            color = 0x8D5557;
                        else if (mlx->utils->map[map_y][map_x] == '0' || mlx->utils->map[map_y][map_x] == 'N' 
                            || mlx->utils->map[map_y][map_x] == 'S' 
                            || mlx->utils->map[map_y][map_x] == 'W' || mlx->utils->map[map_y][map_x] == 'E')
                            color = 0x00b025;
                        else if (mlx->utils->map[map_y][map_x] == 'D')
                            color = 0x00FF55;
                        else
                            color = 0x000000;
                        mlx_put_pixel(mlx->mini_map_img, screen_x, screen_y, color);
                    }
                    px++;
                }
                py++;
            }
            map_x++;
        }
        map_y++;
    }
    draw_player(mlx, map_player_x, map_player_y, min_x, min_y);
}


void handel_key(mlx_key_data_t keydata, void *param)
{
    t_mlx_helper *mlx = (t_mlx_helper *)param;

    if (keydata.action == MLX_PRESS)
    {
        if (keydata.key == MLX_KEY_W)
            move_forward(mlx->player, mlx->utils->map, mlx);
        if (keydata.key == MLX_KEY_S)
            move_back(mlx->player, mlx->utils->map, mlx);
        if (keydata.key == MLX_KEY_A)
            move_left(mlx->player, mlx->utils->map, mlx);
        if (keydata.key == MLX_KEY_D)
            move_right(mlx->player, mlx->utils->map, mlx);

        if (keydata.key == MLX_KEY_LEFT)
            rotate_left(mlx, mlx->player);
        if (keydata.key == MLX_KEY_RIGHT)
            rotate_right(mlx, mlx->player);
        if (keydata.key == MLX_KEY_ESCAPE)
            exit(0);

        update_doors_info(mlx);
        //draw_map(mlx->utils, mlx);

        raycast(mlx, mlx->utils, mlx->player);
        mini_map(mlx);
       
    }
}

int check_hit(t_mlx_helper *mlx, int *did_we_hit_a_door)
{
    int hit = 0;
    int side = 0;
    while (hit == 0)
    {
        if (mlx->dist_rayX < mlx->dist_rayY)
        {
            mlx->dist_rayX += mlx->player->deltaX;
            mlx->player->mapX += mlx->stepX;
            side = 0;
        }
        else
        {
            mlx->dist_rayY += mlx->player->deltaY;
            mlx->player->mapY += mlx->stepY;
            side = 1;
        }
        if (mlx->utils->map[mlx->player->mapY][mlx->player->mapX] == '1')
            hit = 1;
        else if (mlx->utils->map[mlx->player->mapY][mlx->player->mapX] == 'D')
        {
            if (is_door_blocking(mlx, mlx->player->mapX, mlx->player->mapY, 1))
            {
                *did_we_hit_a_door = 1;
                hit = 1;
            }
        }
    }
    return (side);
}

void game_loop(void *param)
{
    t_mlx_helper *mlx = (t_mlx_helper *)param;

    clear_img(mlx);
    raycast(mlx, mlx->utils, mlx->player);
}

void update_animation(t_sprite *anim)
{
    if (!anim)
        return;

    double now = mlx_get_time();
    if (now - anim->last_frame_time >= 0.2) // 0.2 sec per frame
    {
        anim->current_frame++;
        if (anim->current_frame >= FIRE_FRAMES)
            anim->current_frame = 0;
        anim->last_frame_time = now;
    }
}

void animation_loop(void *param)
{
    t_mlx_helper *mlx = (t_mlx_helper *)param;

    update_animation(mlx->sprit);
    // if(mlx->sprit->current_frame != 0)
    //     mlx_delete_image(mlx->mlx_ptr, mlx->sprit->images[mlx->sprit->current_frame]);

    
    mlx_image_to_window(mlx->mlx_ptr,
        mlx->sprit->images[mlx->sprit->current_frame],
        (SCREEN_WIDTH - mlx->sprit->images[0]->width) / 2,
        SCREEN_HEIGHT - mlx->sprit->images[0]->height);
        
        
        
}
mlx_texture_t **texture_loader(t_mlx_helper *mlx_utils)
{

    mlx_texture_t **texture;
    texture = malloc(sizeof(mlx_texture_t *) * 5);
    texture[0] = mlx_load_png(mlx_utils->utils->no_path);
    texture[1] = mlx_load_png(mlx_utils->utils->so_path);
    texture[2] = mlx_load_png(mlx_utils->utils->ea_path);
    texture[3] = mlx_load_png(mlx_utils->utils->we_path);
    texture[4] = mlx_load_png("/mnt/homes/ayoakouh/Desktop/Cub3d/doors.png");
    return (texture);
}
int main(int argc, char *argv[])
{

    t_utils *util;
    t_mlx_helper *mlx_utils;
    t_player player;
    char helper;
    t_sprite    *sprit;
    puts("kkkkkkkkkkkkkkkkk");
    mlx_utils = malloc(sizeof(t_mlx_helper));
    // player = malloc(sizeof(t_player));
    mlx_utils->player = &player;
    mlx_utils->mlx_ptr = mlx_init(SCREEN_WIDTH, SCREEN_HEIGHT, "ayoub", true);

    if (!mlx_utils->mlx_ptr)
        return (puts("11111111111111111111"), 1);
    mlx_utils->mini_map_img = mlx_new_image(mlx_utils->mlx_ptr, 250, 250);
    mlx_utils->img = mlx_new_image(mlx_utils->mlx_ptr, SCREEN_WIDTH, SCREEN_HEIGHT);
    mlx_utils->tail = 32;
    mlx_utils->player_place = malloc(2 * sizeof(int));
    mlx_utils->map_h_w = malloc(2 * sizeof(int));
    util = parser(argv[1]);
    //    print_config(util);
    if (!mlx_utils->mlx_ptr)
        return (write(2, "mlx_init failed\n", 17));
    mlx_utils->utils = util;
    mlx_utils->minimap_size = 250;
    mlx_utils->minimap_x = 10;
    mlx_utils->minimap_y = 10;
    mlx_utils->minimap_zone = 10;
    mlx_utils->minimap_scale = (float)mlx_utils->minimap_size / (2.0 * mlx_utils->minimap_zone + 1.0);
    helper = find_player(util->map, mlx_utils->player_place);
    find_h_w_for_map(util->map, mlx_utils->map_h_w);
    player.pos_x = mlx_utils->player_place[0] + 0.5;
    player.pos_y = mlx_utils->player_place[1] + 0.5;
    mlx_utils->mlx_img = mlx_new_image(mlx_utils->mlx_ptr, 16, 16);
    mlx_image_to_window(mlx_utils->mlx_ptr, mlx_utils->mlx_img,
                        (int)player.pos_x * mlx_utils->tail,
                      (int)player.pos_y * mlx_utils->tail);
    mlx_utils->texture = texture_loader(mlx_utils);
    check_derction_player(&player, helper);
    update_doors_info(mlx_utils);
    raycast(mlx_utils, util, &player);
    sprit = malloc(sizeof(t_sprite));
    mlx_utils->sprit = sprit;
    sprit->frame_delay = 10;
    sprit->frame_counter = 0;
    sprit->current_frame = 0;
    sprit->last_frame_time = mlx_get_time();
    sprit->frames[0] = mlx_load_xpm42("parsing/1.xpm42");
    sprit->frames[1] = mlx_load_xpm42("parsing/2.xpm42");
    sprit->frames[2] = mlx_load_xpm42("parsing/3.xpm42");
    sprit->frames[3] = mlx_load_xpm42("parsing/4.xpm42");
    sprit->frames[4] = mlx_load_xpm42("parsing/5.xpm42");
    sprit->frames[5] = mlx_load_xpm42("parsing/6.xpm42");
    sprit->frames[6] = mlx_load_xpm42("parsing/7.xpm42");
    sprit->frames[7] = mlx_load_xpm42("parsing/8.xpm42");
    int i = 0;
    while(i < FIRE_FRAMES)
    {
        sprit->images[i] = mlx_texture_to_image(mlx_utils->mlx_ptr, &sprit->frames[i]->texture);
        i++;
    }
    mlx_image_to_window(mlx_utils->mlx_ptr, mlx_utils->mini_map_img, 0, 0);
    // update_animation(mlx_utils->sprit);
    mlx_image_to_window(mlx_utils->mlx_ptr, mlx_utils->img, 0, 0);
    mini_map(mlx_utils);
    mlx_key_hook(mlx_utils->mlx_ptr, handel_key, mlx_utils);
    mlx_loop_hook(mlx_utils->mlx_ptr, animation_loop, mlx_utils);
    mlx_loop(mlx_utils->mlx_ptr);
    
}

    // int x = 0;
    // int y = 0;
    // while (y < mlx->minimap_size)
    // {
    //     x = 0;
    //     while (x < mlx->minimap_size)
    //     {
    //         mlx_put_pixel(mlx->mini_map_img, x, y, 0x000000);
    //         x++;
    //     }
    //     y++;
    // }
