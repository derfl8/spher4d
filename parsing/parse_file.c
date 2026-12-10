/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_file.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abegou <abegou@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 18:15:17 by abegou            #+#    #+#             */
/*   Updated: 2026/12/10 19:11:06 by abegou           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/parsing.h"

static int	check_texture_format(char *path)
{
	char	*tmp;
	int		i;

	i = ft_strlen(path);
	if (i <= 4)
		return (0);
	tmp = path + i - 4;
	if (!ft_strncmp(tmp, ".png", 4) || !ft_strncmp(tmp, ".jpg", 4)
		|| !ft_strncmp(tmp, ".bmp", 4) || !ft_strncmp(tmp, ".tga", 4)
		|| !ft_strncmp(tmp, ".gif", 4) || !ft_strncmp(tmp, ".psd", 4)
		|| !ft_strncmp(tmp, ".pic", 4) || !ft_strncmp(tmp, ".ppm", 4)
		|| !ft_strncmp(tmp, ".pgm", 4))
		return (1);
	return (0);
}

static void	parse_texture(t_data *data, char **dst, char *str)
{
	char	*path;
	int		fd;

	if (*dst)
		err_exit(data, "Duplicate");
	path = ft_strtrim(str, " ");
	if (!path || ft_strchr(path, ' ') != NULL)
	{
		free(path);
		err_exit(data, "Wrong path");
	}
	if (!check_texture_format(path))
	{
		free(path);
		err_exit(data, "Wrong path");
	}
	fd = open(path, O_RDONLY);
	if (fd == -1)
	{
		free(path);
		err_exit(data, "Open failed");
	}
	close(fd);
	*dst = path;
}

static void	parse_color(t_data *data, mlx_color *dst, char *str)
{
	char	**color;

	if (dst->rgba != 0)
		err_exit(data, "Already read");
	if (dot_count(str, ',') != 2)
		err_exit(data, "Wrong color argument");
	color = ft_split(str, ',');
	if (!color)
		err_exit(data, "Malloc failed");
	if (!color[0] || !color[1] || !color[2])
	{
		free_tab(color);
		err_exit(data, "Wrong color arugment");
	}
	if (get_number(color[0]) == -1 || get_number(color[1]) == -1
		|| get_number(color[2]) == -1)
	{
		free_tab(color);
		err_exit(data, "Wrong color argument");
	}
	dst->r = get_number(color[0]);
	dst->g = get_number(color[1]);
	dst->b = get_number(color[2]);
	dst->a = 255;
	free_tab(color);
}

static void	parse_line(t_data *data, char *line)
{
	if (!ft_strncmp(line, "NO ", 3))
		parse_texture(data, &data->texture.no.path, line + 3);
	else if (!ft_strncmp(line, "SO ", 3))
		parse_texture(data, &data->texture.so.path, line + 3);
	else if (!ft_strncmp(line, "EA ", 3))
		parse_texture(data, &data->texture.ea.path, line + 3);
	else if (!ft_strncmp(line, "WE ", 3))
		parse_texture(data, &data->texture.we.path, line + 3);
	else if (!ft_strncmp(line, "F ", 2))
		parse_color(data, &data->texture.floor, line + 2);
	else if (!ft_strncmp(line, "C ", 2))
		parse_color(data, &data->texture.sky, line + 2);
	else
		err_exit(data, "Unknown or missing element");
}

int	parse_data(t_data *data)
{
	int	i;
	int	line_index;

	i = 0;
	line_index = 0;
	while (i < 6)
	{
		if (!data->lines[line_index])
			err_exit(data, "Missing data");
		else if (!is_empty_line(data->lines[line_index]))
		{
			parse_line(data, data->lines[line_index]);
			i++;
		}
		line_index++;
	}
	return (line_index);
}
