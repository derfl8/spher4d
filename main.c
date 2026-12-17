/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abegou <abegou@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 14:16:01 by aldecour          #+#    #+#             */
/*   Updated: 2026/12/17 21:15:00 by aldecour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header/parsing.h"
#include "header/spher4d.h"

void	cleanup(t_data *data)
{
	if (data->mlx)
	{
		if (data->win)
			mlx_destroy_window(data->mlx, data->win);
		if (data->img)
			mlx_destroy_image(data->mlx, data->img);
		if (data->texture.no.img)
			mlx_destroy_image(data->mlx, data->texture.no.img);
		if (data->texture.so.img)
			mlx_destroy_image(data->mlx, data->texture.so.img);
		if (data->texture.ea.img)
			mlx_destroy_image(data->mlx, data->texture.ea.img);
		if (data->texture.we.img)
			mlx_destroy_image(data->mlx, data->texture.we.img);
		if (data->channel)
			mlx_destroy_audio_channel(data->mlx, data->channel);
		if (data->wololo)
			mlx_destroy_sound(data->mlx, data->wololo);
		mlx_destroy_context(data->mlx);
	}
	free(data->texture.no.path);
	free(data->texture.so.path);
	free(data->texture.we.path);
	free(data->texture.ea.path);
	free(data->player.coords);
	free(data->player.dir);
	free(data->player.plane);
	free_tab(data->lines);
	free_tab(data->map.map);
}

void	mlx_setup(t_data *data)
{
	mlx_window_create_info	info;

	data->mlx = mlx_init();
	info = (mlx_window_create_info){
		.title = "spher4d",
		.width = SWIDTH,
		.height = SHEIGHT,
	};
	data->win = mlx_new_window(data->mlx, &info);
	data->img = mlx_new_image(data->mlx, SWIDTH, SHEIGHT);
	data->texture.no.img = mlx_new_image_from_file(data->mlx,
			data->texture.no.path, &data->texture.no.x, &data->texture.no.y);
	data->texture.so.img = mlx_new_image_from_file(data->mlx,
			data->texture.so.path, &data->texture.so.x, &data->texture.so.y);
	data->texture.ea.img = mlx_new_image_from_file(data->mlx,
			data->texture.ea.path, &data->texture.ea.x, &data->texture.ea.y);
	data->texture.we.img = mlx_new_image_from_file(data->mlx,
			data->texture.we.path, &data->texture.we.x, &data->texture.we.y);
	if (!data->texture.no.img || !data->texture.so.img
		|| !data->texture.we.img || !data->texture.ea.img)
		err_exit(data, "Invalid Texture");
	mlx_set_fps_goal(data->mlx, FPS_GOAL);
	data->channel = mlx_new_audio_channel(data->mlx);	//err not handled
	data->wololo =mlx_new_sound_from_wav(data->mlx, "wololo.wav", NULL);	//err not handled
	if (!data->channel || !data->wololo)
		err_exit(data, "Sound Errror");
	mlx_set_channel_speed(data->mlx, data->channel, 1);
	mlx_set_channel_volume(data->mlx, data->channel, 1, 1);
}

void	set_direction(t_data *data)
{
	double	dx;
	double	dy;

	dx = 0;
	dy = 0;
	if (data->player.spawn_dir == 'N')
		dx = -1;
	else if (data->player.spawn_dir == 'S')
		dx = 1;
	else if (data->player.spawn_dir == 'E')
		dy = 1;
	else if (data->player.spawn_dir == 'W')
		dy = -1;
	data->player.dir = vec_init(dx, dy);
	data->player.plane = vec_init(dy, -dx * 0.66);
	if (!data->player.dir || !data->player.plane)
		err_exit(data, "Malloc failed");
}

int	main(int ac, char **av)
{
	t_data	data;

	ft_bzero(&data, sizeof(t_data));
	parsing(&data, ac, av);
	set_direction(&data);
	mlx_setup(&data);
	mlx_add_loop_hook(data.mlx, raycasting, &data);
	mlx_on_event(data.mlx, data.win, MLX_KEYDOWN, key_down_hook, &data);
	mlx_on_event(data.mlx, data.win, MLX_KEYUP, key_up_hook, &data);
	mlx_on_event(data.mlx, data.win, MLX_WINDOW_EVENT, window_hook, &data);
	mlx_loop(data.mlx);
	cleanup(&data);
	return (0);
}
