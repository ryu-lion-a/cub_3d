/* Minimal stub of mlx functions for local non-GUI builds/tests */
#ifndef MLX_STUB_H
#define MLX_STUB_H

#include <stdlib.h>
#include <stdint.h>

typedef struct s_mlx_image {
    void *mlx;
    int width;
    int height;
    char *data;
    int bpp;
    int line_len;
    int endian;
} t_mlx_image;

void *mlx_init(void);
void *mlx_new_window(void *mlx, int w, int h, char *title);
void *mlx_new_image(void *mlx, int w, int h);
char *mlx_get_data_addr(void *img, int *bits_per_pixel, int *size_line, int *endian);
int mlx_put_image_to_window(void *mlx, void *win, void *img, int x, int y);
int mlx_destroy_image(void *mlx, void *img);
int mlx_destroy_window(void *mlx, void *win);
int mlx_hook(void *win, int x_event, int x_mask, int (*f)(), void *param);
int mlx_loop_hook(void *mlx, int (*f)(), void *param);
int mlx_loop(void *mlx);
void *mlx_xpm_file_to_image(void *mlx, const char *file, int *w, int *h);

#endif
