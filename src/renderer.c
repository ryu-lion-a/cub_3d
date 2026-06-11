#include "cub3d.h"

static int	is_walkable(t_config *cfg, double x, double y)
{
	int	map_x;
	int	map_y;

	map_x = (int)x;
	map_y = (int)y;
	if (map_y < 0 || map_y >= cfg->map_h || map_x < 0)
		return (0);
	if (map_x >= (int)strlen(cfg->map[map_y]))
		return (0);
	return (cfg->map[map_y][map_x] == '0');
}

static void	move_player(t_config *cfg, double x, double y)
{
	if (is_walkable(cfg, cfg->posx + x, cfg->posy))
		cfg->posx += x;
	if (is_walkable(cfg, cfg->posx, cfg->posy + y))
		cfg->posy += y;
}

int render_frame(t_app *app)
{
    int x, y;
    if (!app->frame.img)
    {
        app->frame.img = mlx_new_image(app->mlx, app->width, app->height);
        app->frame.addr = mlx_get_data_addr(app->frame.img, &app->frame.bits_per_pixel, &app->frame.line_length, &app->frame.endian);
        app->frame.width = app->width; app->frame.height = app->height;
    }

    /* handle movement */
    double moveSpeed = 0.08;
    double rotSpeed = 0.06;
    if (app->key_w)
        move_player(&app->cfg, app->cfg.dirx * moveSpeed,
            app->cfg.diry * moveSpeed);
    if (app->key_s)
        move_player(&app->cfg, -app->cfg.dirx * moveSpeed,
            -app->cfg.diry * moveSpeed);
    if (app->key_a)
        move_player(&app->cfg, app->cfg.diry * moveSpeed,
            -app->cfg.dirx * moveSpeed);
    if (app->key_d)
        move_player(&app->cfg, -app->cfg.diry * moveSpeed,
            app->cfg.dirx * moveSpeed);
    if (app->key_left)
    {
        double oldDirX = app->cfg.dirx;
        app->cfg.dirx = app->cfg.dirx * cos(rotSpeed) - app->cfg.diry * sin(rotSpeed);
        app->cfg.diry = oldDirX * sin(rotSpeed) + app->cfg.diry * cos(rotSpeed);
        double oldPlaneX = app->cfg.planex;
        app->cfg.planex = app->cfg.planex * cos(rotSpeed) - app->cfg.planey * sin(rotSpeed);
        app->cfg.planey = oldPlaneX * sin(rotSpeed) + app->cfg.planey * cos(rotSpeed);
    }
    if (app->key_right)
    {
        double oldDirX = app->cfg.dirx;
        app->cfg.dirx = app->cfg.dirx * cos(-rotSpeed) - app->cfg.diry * sin(-rotSpeed);
        app->cfg.diry = oldDirX * sin(-rotSpeed) + app->cfg.diry * cos(-rotSpeed);
        double oldPlaneX = app->cfg.planex;
        app->cfg.planex = app->cfg.planex * cos(-rotSpeed) - app->cfg.planey * sin(-rotSpeed);
        app->cfg.planey = oldPlaneX * sin(-rotSpeed) + app->cfg.planey * cos(-rotSpeed);
    }

    /* draw ceiling and floor as background */
    int ceil_col = app->cfg.ceil_color;
    int floor_col = app->cfg.floor_color;
    for (y = 0; y < app->height / 2; ++y)
        for (x = 0; x < app->width; ++x)
            put_pixel(&app->frame, x, y, ceil_col);
    for (y = app->height / 2; y < app->height; ++y)
        for (x = 0; x < app->width; ++x)
            put_pixel(&app->frame, x, y, floor_col);

    /* Raycasting per vertical stripe */
    for (x = 0; x < app->width; ++x)
    {
        double cameraX = 2 * x / (double)app->width - 1;
        double rayDirX = app->cfg.dirx + app->cfg.planex * cameraX;
        double rayDirY = app->cfg.diry + app->cfg.planey * cameraX;
        int mapX = (int)app->cfg.posx;
        int mapY = (int)app->cfg.posy;
        double sideDistX, sideDistY;
        double deltaDistX = (rayDirX == 0) ? 1e30 : fabs(1 / rayDirX);
        double deltaDistY = (rayDirY == 0) ? 1e30 : fabs(1 / rayDirY);
        int stepX, stepY;
        int hit = 0;
        int side = 0;
        if (rayDirX < 0)
        {
            stepX = -1;
            sideDistX = (app->cfg.posx - mapX) * deltaDistX;
        }
        else
        {
            stepX = 1;
            sideDistX = (mapX + 1.0 - app->cfg.posx) * deltaDistX;
        }
        if (rayDirY < 0)
        {
            stepY = -1;
            sideDistY = (app->cfg.posy - mapY) * deltaDistY;
        }
        else
        {
            stepY = 1;
            sideDistY = (mapY + 1.0 - app->cfg.posy) * deltaDistY;
        }
        while (!hit)
        {
            if (sideDistX < sideDistY)
            {
                sideDistX += deltaDistX;
                mapX += stepX;
                side = 0;
            }
            else
            {
                sideDistY += deltaDistY;
                mapY += stepY;
                side = 1;
            }
            if (mapY >= 0 && mapY < app->cfg.map_h && mapX >= 0 && mapX < app->cfg.map_w)
            {
                char c = '1';
                if ((int)strlen(app->cfg.map[mapY]) > mapX) c = app->cfg.map[mapY][mapX];
                if (c == '1') hit = 1;
            }
            else
                hit = 1;
        }
        double perpWallDist;
        if (side == 0)
            perpWallDist = (mapX - app->cfg.posx + (1 - stepX) / 2.0) / rayDirX;
        else
            perpWallDist = (mapY - app->cfg.posy + (1 - stepY) / 2.0) / rayDirY;
        if (perpWallDist <= 0) perpWallDist = 0.0001;
        int lineHeight = (int)(app->height / perpWallDist);
        int drawStart = -lineHeight / 2 + app->height / 2;
        if (drawStart < 0) drawStart = 0;
        int drawEnd = lineHeight / 2 + app->height / 2;
        if (drawEnd >= app->height) drawEnd = app->height - 1;

        /* determine texture index: 0=NO,1=SO,2=WE,3=EA */
        int texNum = 0;
        if (side == 0)
        {
            if (rayDirX > 0) texNum = 2; else texNum = 3;
        }
        else
        {
            if (rayDirY > 0) texNum = 1; else texNum = 0;
        }

        /* calculate exact hit position on wall */
        double wallX;
        if (side == 0) wallX = app->cfg.posy + perpWallDist * rayDirY;
        else wallX = app->cfg.posx + perpWallDist * rayDirX;
        wallX -= floor(wallX);

        int texWidth = app->tex[texNum].width;
        int texHeight = app->tex[texNum].height;
        int texX = (int)(wallX * (double)texWidth);
        if (side == 0 && rayDirX > 0) texX = texWidth - texX - 1;
        if (side == 1 && rayDirY < 0) texX = texWidth - texX - 1;

        double step = 1.0 * texHeight / lineHeight;
        double texPos = (drawStart - app->height / 2.0 + lineHeight / 2.0) * step;
        for (y = drawStart; y <= drawEnd; ++y)
        {
            int texY = (int)texPos;
            texPos += step;
            unsigned int color = get_tex_pixel(&app->tex[texNum], texX, texY % texHeight);
            if (side == 1) color = (color >> 1) & 0x7F7F7F; /* simple shading */
            put_pixel(&app->frame, x, y, color);
        }
    }

    mlx_put_image_to_window(app->mlx, app->win, app->frame.img, 0, 0);
    return 0;
}
