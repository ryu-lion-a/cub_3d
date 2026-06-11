#include "cub3d.h"

int key_press(int keycode, t_app *app)
{
    if (keycode == 65307 || keycode == 53) /* ESC */
        close_window(app);
    if (keycode == 'w' || keycode == 119) app->key_w = 1;
    if (keycode == 'a' || keycode == 97) app->key_a = 1;
    if (keycode == 's' || keycode == 115) app->key_s = 1;
    if (keycode == 'd' || keycode == 100) app->key_d = 1;
    if (keycode == 65361 || keycode == 123) app->key_left = 1;
    if (keycode == 65363 || keycode == 124) app->key_right = 1;
    return 0;
}

int key_release(int keycode, t_app *app)
{
    if (keycode == 'w' || keycode == 119) app->key_w = 0;
    if (keycode == 'a' || keycode == 97) app->key_a = 0;
    if (keycode == 's' || keycode == 115) app->key_s = 0;
    if (keycode == 'd' || keycode == 100) app->key_d = 0;
    if (keycode == 65361 || keycode == 123) app->key_left = 0;
    if (keycode == 65363 || keycode == 124) app->key_right = 0;
    return 0;
}

int close_window(t_app *app)
{
    if (app->frame.img) mlx_destroy_image(app->mlx, app->frame.img);
    destroy_textures(app);
    if (app->win) mlx_destroy_window(app->mlx, app->win);
    free_config(&app->cfg);
    exit(0);
    return 0;
}
