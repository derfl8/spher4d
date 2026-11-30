/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldecour <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 14:46:08 by aldecour          #+#    #+#             */
/*   Updated: 2026/11/30 20:46:48 by aldecour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/rendering.h"

#define GREEN 0x00FF00FF
#define BLACK 0x00000000

static void	draw_column(t_data *data, double wall_dist, int x)
{
	int			line_height;
	int			pix_start;
	int			pix_end;
	mlx_color	color;

	color = (mlx_color){ .rgba = GREEN};
	line_height = (int)(SHEIGHT / wall_dist);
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

static void	ray_loop(t_vec *p_coords, t_vec *dir, t_vec *plane, t_data *data)
{
	int			x;
	double		camera_x;
	double		wall_dist;
	t_vec		ray_dir;

	x = 0;
	while (x < SWIDTH)
	{
		camera_x = (2 * x / (double)SWIDTH) - 1; 
		ray_dir = vec_add(vec_mult(*plane, camera_x), *dir);
		wall_dist = dda_start(p_coords, ray_dir, data->map);
		draw_column(data, wall_dist, x);
		x++;
	}
}

void	raycasting(void *arg)
{
	t_vec	*p_coords;
	t_vec	*dir;
	t_vec	*plane;
	t_data	*data;

	data = (t_data*)arg;
	if (data->is_button_pressed)
		hook_handler(data);
	p_coords = vec_init(5.0, 5.0);
	dir = vec_init(-1, 0);
	plane = vec_init(0, 0.66);
	if (!p_coords || !dir || !plane)
		return ;
	ray_loop(p_coords, dir, plane, data);
	mlx_clear_window(data->mlx, data->win, (mlx_color){ .rgba = BLACK});
	mlx_put_image_to_window(data->mlx, data->win, data->img, 0, 0);

	free(p_coords);
	free(dir);
	free(plane);
}
