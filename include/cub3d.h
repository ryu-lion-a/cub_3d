/* cub3d.h - minimal cub3D project header */
#ifndef CUB3D_H
# define CUB3D_H

# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>
# include <math.h>
# include <string.h>
# include <fcntl.h>
# ifdef USE_MLX_STUB
#  include "mlx_stub.h"
# else
#  include "mlx.h"
# endif

# define WIN_W 1024
# define WIN_H 768

typedef struct s_img
{
    void    *img;
    char    *addr;
    int     bits_per_pixel;
    int     line_length;
    int     endian;
    int     width;
    int     height;
}   t_img;

typedef struct s_config
{
    char    *no;
    char    *so;
    char    *we;
    char    *ea;
    int     floor_color;
    int     ceil_color;
    int     floor_set;
    int     ceil_set;
    char    **map;
    int     map_w;
    int     map_h;
    double  posx;
    double  posy;
    double  dirx;
    double  diry;
    double  planex;
    double  planey;
}   t_config;

typedef struct s_app
{
    void        *mlx;
    void        *win;
    t_img       frame;
    t_img       tex[4];
    t_config    cfg;
    int         width;
    int         height;
    int         key_w;
    int         key_a;
    int         key_s;
    int         key_d;
    int         key_left;
    int         key_right;
}   t_app;

/* parse.c */
int     parse_cub(const char *path, t_config *cfg);
void    free_config(t_config *cfg);
int     validate_map(t_config *cfg);

/* textures */
int     load_textures(t_app *app);
void    destroy_textures(t_app *app);

/* render.c */
int     render_frame(t_app *app);

/* hooks */
int     key_press(int keycode, t_app *app);
int     key_release(int keycode, t_app *app);
int     close_window(t_app *app);

/* utils */
void    error_exit(const char *msg);
void    put_pixel(t_img *img, int x, int y, int color);
int     color_from_rgb(int r, int g, int b);
unsigned int get_tex_pixel(t_img *tex, int x, int y);

#endif
