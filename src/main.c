#include "cub3d.h"

int main(int argc, char **argv)
{
    t_app app;

    if (argc != 2)
    {
        fprintf(stderr, "Error\nUsage: %s map.cub\n", argv[0]);
        return (1);
    }
    memset(&app, 0, sizeof(app));
    app.width = WIN_W;
    app.height = WIN_H;
    if (!parse_cub(argv[1], &app.cfg))
        error_exit("Failed to parse .cub file");
    app.mlx = mlx_init();
    if (!app.mlx)
    {
        free_config(&app.cfg);
        error_exit("Failed to initialize MiniLibX");
    }
    app.win = mlx_new_window(app.mlx, app.width, app.height, "cub3d");
    if (!app.win)
    {
        free_config(&app.cfg);
        error_exit("Failed to create window");
    }
    if (!load_textures(&app))
    {
        mlx_destroy_window(app.mlx, app.win);
        free_config(&app.cfg);
        error_exit("Failed to load textures");
    }
    mlx_hook(app.win, 2, 1L<<0, key_press, &app);
    mlx_hook(app.win, 3, 1L<<1, key_release, &app);
    mlx_hook(app.win, 17, 0, close_window, &app);
    mlx_loop_hook(app.mlx, (int (*)())render_frame, &app);
    mlx_loop(app.mlx);
    close_window(&app);
    return (0);
}
