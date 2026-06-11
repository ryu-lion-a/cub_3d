#include "mlx_stub.h"
#include <string.h>
#include <stdio.h>
#include <time.h>

void *mlx_init(void)
{
    return (void*)0x1;
}

void *mlx_new_window(void *mlx, int w, int h, char *title)
{
    (void)mlx; (void)w; (void)h; (void)title;
    return (void*)0x1;
}

void *mlx_new_image(void *mlx, int w, int h)
{
    (void)mlx;
    t_mlx_image *img = malloc(sizeof(t_mlx_image));
    img->width = w; img->height = h; img->bpp = 32; img->line_len = w * 4; img->endian = 0;
    img->data = malloc(w * h * 4);
    memset(img->data, 0, w * h * 4);
    return img;
}

char *mlx_get_data_addr(void *imgp, int *bits_per_pixel, int *size_line, int *endian)
{
    t_mlx_image *img = (t_mlx_image*)imgp;
    if (!img) return NULL;
    if (bits_per_pixel) *bits_per_pixel = img->bpp;
    if (size_line) *size_line = img->line_len;
    if (endian) *endian = img->endian;
    return img->data;
}

int mlx_put_image_to_window(void *mlx, void *win, void *img, int x, int y)
{
    (void)mlx; (void)win; (void)img; (void)x; (void)y;
    return 0;
}

int mlx_destroy_image(void *mlx, void *img)
{
    (void)mlx;
    if (!img) return 0;
    t_mlx_image *i = (t_mlx_image*)img;
    free(i->data);
    free(i);
    return 0;
}

int mlx_destroy_window(void *mlx, void *win)
{
    (void)mlx; (void)win; return 0;
}

int mlx_hook(void *win, int x_event, int x_mask, int (*f)(), void *param)
{
    (void)win; (void)x_event; (void)x_mask; (void)f; (void)param; return 0;
}

int mlx_loop_hook(void *mlx, int (*f)(), void *param)
{
    (void)mlx; (void)f; (void)param; return 0;
}

int mlx_loop(void *mlx)
{
    (void)mlx; return 0;
}

void *mlx_xpm_file_to_image(void *mlx, const char *file, int *w, int *h)
{
    FILE *stream;

    stream = fopen(file, "rb");
    if (!stream)
        return NULL;
    fclose(stream);
    if (w) *w = 64;
    if (h) *h = 64;
    return mlx_new_image(mlx, 64, 64);
}
