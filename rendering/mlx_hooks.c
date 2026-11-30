/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_hooks.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldecour <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 20:35:07 by aldecour          #+#    #+#             */
/*   Updated: 2026/11/30 22:19:07 by aldecour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/hooks.h"

void	key_down_hook(int key, void *param)
{
	t_data	*data;

	data = (t_data*)param;
	data->key_table[key] = true;
	data->is_button_pressed = true;
}

void	key_up_hook(int key, void *param)
{
	t_data	*data;

	data = (t_data*)param;
	data->key_table[key] = false;
	data->is_button_pressed = false;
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
	{
		printf("moving left askip\n");
		return;
	}
}
