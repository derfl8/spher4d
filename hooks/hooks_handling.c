/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks_handling.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldecour <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 17:58:06 by aldecour          #+#    #+#             */
/*   Updated: 2026/12/01 17:58:25 by aldecour         ###   ########.fr       */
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
	if (!data->is_button_pressed)
		return ;
	if (data->key_table[SDL_SCANCODE_ESCAPE] == true)
	{
		printf("bye!\n");		//TODO unpolite that shit
		mlx_loop_end(data->mlx);
	}
	else if (data->key_table[SDL_SCANCODE_LEFT] == true)
		rotate_view(data, ROT_SPEED);
	else if (data->key_table[SDL_SCANCODE_RIGHT] == true)
		rotate_view(data, -ROT_SPEED);
	if (data->key_table[SDL_SCANCODE_W] == true)
		return ;
	else if (data->key_table[SDL_SCANCODE_S] == true)
		return ;
}
