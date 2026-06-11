#include "cub3d.h"

void	destroy_textures(t_app *app)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		if (app->tex[i].img)
			mlx_destroy_image(app->mlx, app->tex[i].img);
		app->tex[i].img = NULL;
		i++;
	}
}

static int	load_texture(t_app *app, t_img *tex, const char *path)
{
	int	width;
	int	height;

	width = 0;
	height = 0;
	tex->img = mlx_xpm_file_to_image(app->mlx, (char *)path, &width, &height);
	if (!tex->img || width <= 0 || height <= 0)
		return (0);
	tex->addr = mlx_get_data_addr(tex->img, &tex->bits_per_pixel,
			&tex->line_length, &tex->endian);
	if (!tex->addr)
		return (0);
	tex->width = width;
	tex->height = height;
	return (1);
}

int	load_textures(t_app *app)
{
	const char	*paths[4];
	int			i;

	paths[0] = app->cfg.no;
	paths[1] = app->cfg.so;
	paths[2] = app->cfg.we;
	paths[3] = app->cfg.ea;
	i = 0;
	while (i < 4)
	{
		if (!load_texture(app, &app->tex[i], paths[i]))
		{
			destroy_textures(app);
			return (0);
		}
		i++;
	}
	return (1);
}
