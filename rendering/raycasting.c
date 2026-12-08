/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldecour <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 14:46:08 by aldecour          #+#    #+#             */
/*   Updated: 2026/12/08 20:35:20 by aldecour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/rendering.h"

/*static void	draw_sky(t_data *data)
{
	mlx_set_image_rectangle(data->mlx, data->img, 0, 0,
		SWIDTH, SHEIGHT / 2, data->texture.sky);
}

static void	draw_floor(t_data *data)
{
	mlx_set_image_rectangle(data->mlx, data->img, 0, SHEIGHT / 2,
		SWIDTH, SHEIGHT / 2, data->texture.floor);
}*/

static void	draw_to_buffer(t_data *data, int tex_x, double line_height, double step, mlx_color *color)
{
	int			pix_start;
	int			pix_end;
	int			i;
	double		tex_pos;
	
	pix_start = (line_height * -1) / 2 + SHEIGHT / 2;
	if (pix_start < 0)
		pix_start = 0;
	tex_pos = (pix_start - SHEIGHT / 2 + line_height / 2) * step;
	pix_end = line_height / 2 + SHEIGHT / 2;
	if (pix_end >= SHEIGHT)
		pix_end = SHEIGHT;
	i = 0;
	while (i < pix_start)
	{
		color[i] = data->texture.sky;
		i++;
	}
	while (i < pix_end)
	{
		color[i] = mlx_get_image_pixel(data->mlx, data->texture.no.img,
				tex_x, (int)tex_pos);
		if (data->side_hit == SIDE_EW)
		{
			color[i].r = color[i].r / 2;
			color[i].g = color[i].g / 2;
			color[i].b = color[i].b / 2;
		}
		tex_pos += step;
		i++;
	}
	while (i <= SHEIGHT)
	{
		color[i] = data->texture.floor;
		i++;
	}
}

static void draw_from_texture(t_data *data, int scr_x, int tex_x, int line_height)
{
	double		step;
	mlx_color	color[SHEIGHT];

	step = 1.0 * data->texture.no.y / line_height;
	draw_to_buffer(data, tex_x, line_height, step, &color[0]);
	mlx_set_image_region(data->mlx, data->img, scr_x, 0, 1, SHEIGHT, &color[0]);
}

static void	draw_column(t_data *data, double wall_dist, int x, t_vec ray_dir)
{
	int		line_height;
	double	wall_x;
	int		tex_x;

	line_height = (int)(SHEIGHT / wall_dist);
	if (data->side_hit == SIDE_NS)
		wall_x = data->player.coords->y + wall_dist * ray_dir.y;
	else
		wall_x = data->player.coords->x + wall_dist * ray_dir.x;
	wall_x -= (int) wall_x;
	tex_x = (int)(wall_x * (float)data->texture.no.x);
	if ((data->side_hit == SIDE_NS && ray_dir.x > 0)
		|| (data->side_hit == SIDE_EW && ray_dir.y < 0))
		tex_x = data->texture.no.x - tex_x - 1;
	draw_from_texture(data, x, tex_x, line_height);
}

static void	ray_loop(t_data *data)
{
	int			x;
	double		camera_x;
	double		wall_dist;
	t_vec		ray_dir;
	t_vec		res;

	x = 0;
	//draw_floor(data);
	//draw_sky(data);
	while (x < SWIDTH)
	{
		camera_x = (2 * x / (double)SWIDTH) - 1;
		res = vec_mult(*data->player.plane, camera_x);
		ray_dir = vec_add(res, *data->player.dir);
		wall_dist = dda_start(data, ray_dir);
		draw_column(data, wall_dist, x, ray_dir);
		x++;
	}
}

#include <sys/time.h>
void	raycasting(void *arg)
{
	t_data		*data;
	mlx_color	color;
	//struct timeval	time;
	//struct timeval	old_time;

	data = (t_data *)arg;
	//gettimeofday(&old_time, NULL);
	color.rgba = BLACK;
	hook_handler(data);
	mlx_clear_image(data->mlx, data->img, color);
	ray_loop(data);
	mlx_clear_window(data->mlx, data->win, color);
	mlx_put_image_to_window(data->mlx, data->win, data->img, 0, 0);
	//gettimeofday(&time, NULL);
}
