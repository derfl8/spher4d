/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldecour <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 14:46:08 by aldecour          #+#    #+#             */
/*   Updated: 2026/12/03 14:19:59 by aldecour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/rendering.h"

static void	draw_sky(t_data *data)
{
	mlx_set_image_rectangle(data->mlx, data->img, 0, 0,
		SWIDTH, SHEIGHT / 2, data->texture.sky);
}

static void	draw_floor(t_data *data)
{
	mlx_set_image_rectangle(data->mlx, data->img, 0, SHEIGHT / 2,
		SWIDTH, SHEIGHT / 2, data->texture.floor);
}

static void	draw_column(t_data *data, double wall_dist, int x)
{
	int			line_height;
	int			pix_start;
	int			pix_end;
	mlx_color	color;

	line_height = (int)(SHEIGHT / wall_dist);
	color.rgba = GREEN;
	if (data->side_hit == SIDE_EW)
		color.g = color.g / 2;
	pix_start = (line_height * -1) / 2 + SHEIGHT / 2;
	if (pix_start < 0)
		pix_start = 0;
	pix_end = line_height / 2 + SHEIGHT / 2;
	if (pix_end >= SHEIGHT)
		pix_end = SHEIGHT - 1;
	while (pix_start < pix_end)
	{
		mlx_set_image_pixel(data->mlx, data->img, x, pix_start, color);
		pix_start++;
	}
}

static void	ray_loop(t_data *data)
{
	int			x;
	double		camera_x;
	double		wall_dist;
	t_vec		ray_dir;
	t_vec		res;

	x = 0;
	draw_floor(data);
	draw_sky(data);
	while (x < SWIDTH)
	{
		camera_x = (2 * x / (double)SWIDTH) - 1;
		res = vec_mult(*data->player.plane, camera_x);
		ray_dir = vec_add(res, *data->player.dir);
		wall_dist = dda_start(data, ray_dir);
		draw_column(data, wall_dist, x);
		x++;
	}
}

void	raycasting(void *arg)
{
	t_data		*data;
	mlx_color	color;

	data = (t_data *)arg;
	color.rgba = BLACK;
	hook_handler(data);
	mlx_clear_image(data->mlx, data->img, color);
	ray_loop(data);
	mlx_clear_window(data->mlx, data->win, color);
	mlx_put_image_to_window(data->mlx, data->win, data->img, 0, 0);
}
