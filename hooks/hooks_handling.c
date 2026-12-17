/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks_handling.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldecour <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 17:58:06 by aldecour          #+#    #+#             */
/*   Updated: 2026/12/17 21:15:27 by aldecour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/hooks.h"

void	rotate_view(t_data *data, double rot_speed)
{
	vec_rotate(data->player.dir, rot_speed);
	vec_rotate(data->player.plane, rot_speed);
}

void	hook_handler(t_data *data)
{
	if (!data->buttons_pressed)
		return ;
	if (data->key_table[MLX_KEY_ESCAPE] == true)
	{
		printf("bye!\n");
		mlx_loop_end(data->mlx);
	}
	if (data->key_table[MLX_KEY_LEFT] == true)
		rotate_view(data, ROT_SPEED);
	if (data->key_table[MLX_KEY_RIGHT] == true)
		rotate_view(data, -ROT_SPEED);
	if (data->key_table[MLX_KEY_W] == true)
		move_player(data, DIR_FORWARD);
	if (data->key_table[MLX_KEY_S] == true)
		move_player(data, DIR_BACKWARD);
	if (data->key_table[MLX_KEY_A] == true)
		move_player(data, DIR_LEFT);
	if (data->key_table[MLX_KEY_D] == true)
		move_player(data, DIR_RIGHT);
	if (data->map.map[(int) data->player.coords->x]
		[(int) data->player.coords->y] == '1')
		printf("player.pos\n");
	if (data->key_table[MLX_KEY_SPACE] == true)
	{
		mlx_play_sound(data->mlx, data->channel, data->wololo);
	}
}
