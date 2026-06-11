#include "cub3d.h"

void error_exit(const char *msg)
{
    fprintf(stderr, "Error\n%s\n", msg);
    exit(1);
}

void put_pixel(t_img *img, int x, int y, int color)
{
    char *dst;

    if (x < 0 || x >= img->width || y < 0 || y >= img->height)
        return;
    dst = img->addr + (y * img->line_length + x * (img->bits_per_pixel / 8));
    *(unsigned int*)dst = color;
}

int color_from_rgb(int r, int g, int b)
{
    return ((r & 0xFF) << 16) | ((g & 0xFF) << 8) | (b & 0xFF);
}

unsigned int get_tex_pixel(t_img *tex, int x, int y)
{
    char *dst;
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (x >= tex->width) x = tex->width - 1;
    if (y >= tex->height) y = tex->height - 1;
    dst = tex->addr + (y * tex->line_length + x * (tex->bits_per_pixel / 8));
    return *(unsigned int*)dst;
}
