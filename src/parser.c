#include "cub3d.h"
#include <ctype.h>

static char	*read_file(const char *path)
{
	FILE	*f;
	char	*buf;
	long	size;

	f = fopen(path, "rb");
	if (!f)
		return (NULL);
	if (fseek(f, 0, SEEK_END) != 0)
		return (fclose(f), NULL);
	size = ftell(f);
	if (size < 0 || fseek(f, 0, SEEK_SET) != 0)
		return (fclose(f), NULL);
	buf = malloc((size_t)size + 1);
	if (!buf)
		return (fclose(f), NULL);
	if (fread(buf, 1, (size_t)size, f) != (size_t)size)
		return (free(buf), fclose(f), NULL);
	buf[size] = '\0';
	fclose(f);
	return (buf);
}

static char	*skip_space(char *s)
{
	while (*s == ' ' || *s == '\t')
		s++;
	return (s);
}

static char	*dup_value(char *s)
{
	char	*end;
	char	*out;
	size_t	len;

	s = skip_space(s);
	end = s + strlen(s);
	while (end > s && isspace((unsigned char)end[-1]))
		end--;
	len = (size_t)(end - s);
	if (len == 0)
		return (NULL);
	out = malloc(len + 1);
	if (!out)
		return (NULL);
	memcpy(out, s, len);
	out[len] = '\0';
	return (out);
}

static int	parse_number(char **s, int *value)
{
	int	n;

	*s = skip_space(*s);
	if (!isdigit((unsigned char)**s))
		return (0);
	n = 0;
	while (isdigit((unsigned char)**s))
	{
		n = n * 10 + **s - '0';
		if (n > 255)
			return (0);
		(*s)++;
	}
	*value = n;
	*s = skip_space(*s);
	return (1);
}

static int	parse_color(char *s, int *out)
{
	int	r;
	int	g;
	int	b;

	if (!parse_number(&s, &r) || *s++ != ',')
		return (0);
	if (!parse_number(&s, &g) || *s++ != ',')
		return (0);
	if (!parse_number(&s, &b))
		return (0);
	s = skip_space(s);
	if (*s != '\0')
		return (0);
	*out = color_from_rgb(r, g, b);
	return (1);
}

static int	is_map_line(const char *s)
{
	int	has_content;

	has_content = 0;
	while (*s)
	{
		if (*s != ' ' && *s != '0' && *s != '1' && *s != 'N'
			&& *s != 'S' && *s != 'E' && *s != 'W')
			return (0);
		if (*s != ' ')
			has_content = 1;
		s++;
	}
	return (has_content);
}

static int	set_path(char **dst, char *value)
{
	if (*dst)
		return (0);
	*dst = dup_value(value);
	return (*dst != NULL);
}

static int	parse_element(t_config *cfg, char *line)
{
	char	*t;

	t = skip_space(line);
	if (!strncmp(t, "NO", 2) && isspace((unsigned char)t[2]))
		return (set_path(&cfg->no, t + 2));
	if (!strncmp(t, "SO", 2) && isspace((unsigned char)t[2]))
		return (set_path(&cfg->so, t + 2));
	if (!strncmp(t, "WE", 2) && isspace((unsigned char)t[2]))
		return (set_path(&cfg->we, t + 2));
	if (!strncmp(t, "EA", 2) && isspace((unsigned char)t[2]))
		return (set_path(&cfg->ea, t + 2));
	if (t[0] == 'F' && isspace((unsigned char)t[1])
		&& !cfg->floor_set && parse_color(t + 1, &cfg->floor_color))
		return (cfg->floor_set = 1);
	if (t[0] == 'C' && isspace((unsigned char)t[1])
		&& !cfg->ceil_set && parse_color(t + 1, &cfg->ceil_color))
		return (cfg->ceil_set = 1);
	return (0);
}

static char	**split_lines(char *txt, int *count)
{
	char	**lines;
	char	*start;
	char	*end;
	int		i;
	int		ends_newline;

	ends_newline = (txt[0] && txt[strlen(txt) - 1] == '\n');
	*count = 1;
	end = txt;
	while (*end)
		if (*end++ == '\n')
			(*count)++;
	lines = calloc((size_t)*count, sizeof(*lines));
	if (!lines)
		return (NULL);
	start = txt;
	i = 0;
	while (i < *count)
	{
		end = strchr(start, '\n');
		if (end)
			*end = '\0';
		if (start[0] && start[strlen(start) - 1] == '\r')
			start[strlen(start) - 1] = '\0';
		lines[i++] = start;
		if (!end)
			break ;
		start = end + 1;
	}
	if (ends_newline && i > 0 && lines[i - 1][0] == '\0')
		i--;
	*count = i;
	return (lines);
}

static int	copy_map(t_config *cfg, char **lines, int start, int count)
{
	int	i;
	int	len;

	cfg->map_h = count - start;
	cfg->map = calloc((size_t)cfg->map_h + 1, sizeof(*cfg->map));
	if (!cfg->map)
		return (0);
	i = 0;
	while (i < cfg->map_h)
	{
		if (!is_map_line(lines[start + i]))
			return (0);
		cfg->map[i] = strdup(lines[start + i]);
		if (!cfg->map[i])
			return (0);
		len = (int)strlen(cfg->map[i]);
		if (len > cfg->map_w)
			cfg->map_w = len;
		i++;
	}
	return (1);
}

static int	parse_lines(t_config *cfg, char **lines, int count)
{
	int	i;
	int	map_start;

	i = 0;
	map_start = -1;
	while (i < count)
	{
		if (*skip_space(lines[i]) == '\0')
			i++;
		else if (is_map_line(lines[i]))
		{
			map_start = i;
			break ;
		}
		else if (!parse_element(cfg, lines[i]))
			return (0);
		else
			i++;
	}
	if (map_start < 0 || !cfg->no || !cfg->so || !cfg->we || !cfg->ea
		|| !cfg->floor_set || !cfg->ceil_set)
		return (0);
	return (copy_map(cfg, lines, map_start, count) && validate_map(cfg));
}

static int	has_cub_extension(const char *path)
{
	size_t	len;

	len = strlen(path);
	return (len > 4 && strcmp(path + len - 4, ".cub") == 0);
}

int	parse_cub(const char *path, t_config *cfg)
{
	char	*txt;
	char	**lines;
	int		count;
	int		ok;

	if (!has_cub_extension(path))
		return (0);
	memset(cfg, 0, sizeof(*cfg));
	txt = read_file(path);
	if (!txt)
		return (0);
	lines = split_lines(txt, &count);
	if (!lines)
		return (free(txt), 0);
	ok = parse_lines(cfg, lines, count);
	free(lines);
	free(txt);
	if (!ok)
		free_config(cfg);
	return (ok);
}

void	free_config(t_config *cfg)
{
	int	i;

	if (!cfg)
		return ;
	free(cfg->no);
	free(cfg->so);
	free(cfg->we);
	free(cfg->ea);
	i = 0;
	while (cfg->map && i < cfg->map_h)
		free(cfg->map[i++]);
	free(cfg->map);
	memset(cfg, 0, sizeof(*cfg));
}
