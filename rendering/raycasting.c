/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abegou <abegou@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 14:46:08 by aldecour          #+#    #+#             */
/*   Updated: 2026/12/11 20:35:41 by abegou           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/rendering.h"

static mlx_color	get_pixel(t_data *data, int tex_x, double tex_pos)
{
	mlx_color	color;

	color.rgba = GREEN;
	if (data->side_hit == SIDE_N)
		color = mlx_get_image_pixel(data->mlx, data->texture.no.img, tex_x,
				(int)tex_pos);
	else if (data->side_hit == SIDE_S)
		color = mlx_get_image_pixel(data->mlx, data->texture.so.img, tex_x,
				(int)tex_pos);
	else if (data->side_hit == SIDE_E)
		color = mlx_get_image_pixel(data->mlx, data->texture.ea.img, tex_x,
				(int)tex_pos);
	else if (data->side_hit == SIDE_W)
		color = mlx_get_image_pixel(data->mlx, data->texture.we.img, tex_x,
				(int)tex_pos);
	return (color);
}

static void	draw_to_buffer(t_data *data, int tex_x, double step,
		t_render_data *render)
{
	int			pix_start;
	int			pix_end;
	double		tex_pos;
	static int	i;

	i = 0;
	pix_start = (render->line_height * -1) / 2 + SHEIGHT / 2;
	if (pix_start < 0)
		pix_start = 0;
	tex_pos = (pix_start - SHEIGHT / 2 + render->line_height / 2) * step;
	pix_end = render->line_height / 2 + SHEIGHT / 2;
	if (pix_end >= SHEIGHT)
		pix_end = SHEIGHT;
	i = 0;
	while (i < pix_start)
	{
		render->color[i] = data->texture.sky;
		i++;
	}
	while (i < pix_end)
	{
		render->color[i] = get_pixel(data, tex_x, tex_pos);
		if (data->side_hit == SIDE_E || data->side_hit == SIDE_W)
		{
			render->color[i].r = render->color[i].r / 2;
			render->color[i].g = render->color[i].g / 2;
			render->color[i].b = render->color[i].b / 2;
		}
		tex_pos += step;
		i++;
	}
	while (i < SHEIGHT)
	{
		render->color[i] = data->texture.floor;
		i++;
	}
}

static void	draw_from_texture(t_data *data, int tex_x, t_render_data *render)
{
	double	step;

	if (data->side_hit == SIDE_N)
		step = 1.0 * data->texture.no.y / render->line_height;
	else if (data->side_hit == SIDE_S)
		step = 1.0 * data->texture.so.y / render->line_height;
	else if (data->side_hit == SIDE_E)
		step = 1.0 * data->texture.ea.y / render->line_height;
	else
		step = 1.0 * data->texture.we.y / render->line_height;
	draw_to_buffer(data, tex_x, step, render);
}

static void	draw_column(t_data *data, t_render_data *render)
{
	double	wall_x;
	int		tex_x;

	render->line_height = (int)(SHEIGHT / render->wall_dist);
	if (data->side_hit == SIDE_N || data->side_hit == SIDE_S)
		wall_x = data->player.coords->y + render->wall_dist * render->ray_dir.y;
	else
		wall_x = data->player.coords->x + render->wall_dist * render->ray_dir.x;
	wall_x -= (int)wall_x;
	if (data->side_hit == SIDE_N)
		tex_x = (int)(wall_x * (float)data->texture.no.x);
	else if (data->side_hit == SIDE_S)
		tex_x = (int)(wall_x * (float)data->texture.so.x);
	else if (data->side_hit == SIDE_E)
		tex_x = (int)(wall_x * (float)data->texture.ea.x);
	else if (data->side_hit == SIDE_W)
		tex_x = (int)(wall_x * (float)data->texture.we.x);
	if (data->side_hit == SIDE_N)
		tex_x = data->texture.no.x - tex_x - 1;
	else if (data->side_hit == SIDE_S)
		tex_x = data->texture.so.x - tex_x - 1;
	else if (data->side_hit == SIDE_E)
		tex_x = data->texture.ea.x - tex_x - 1;
	else if (data->side_hit == SIDE_W)
		tex_x = data->texture.we.x - tex_x - 1;
	draw_from_texture(data, tex_x, render);
}

static void	ray_loop(t_data *data)
{
	int				x;
	double			camera_x;
	t_vec			res;
	t_render_data	render;

	x = 0;
	while (x < SWIDTH)
	{
		camera_x = (2 * x / (double)SWIDTH) - 1;
		res = vec_mult(*data->player.plane, camera_x);
		render.ray_dir = vec_add(res, *data->player.dir);
		render.wall_dist = dda_start(data, render.ray_dir);
		if (render.wall_dist < 0.0001)
			render.wall_dist = 0.0001;
		draw_column(data, &render);
		x++;
		mlx_set_image_region(data->mlx, data->img, x, 0, 1, SHEIGHT,
			render.color);
	}
}

void	raycasting(void *arg)
{
	t_data		*data;
	mlx_color	color;

	data = (t_data *)arg;
	color.rgba = BLACK;
	mlx_clear_window(data->mlx, data->win, color);
	mlx_clear_image(data->mlx, data->img, color);
	hook_handler(data);
	ray_loop(data);
	mlx_put_image_to_window(data->mlx, data->win, data->img, 0, 0);
}
