/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks_handling.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldecour <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 17:58:06 by aldecour          #+#    #+#             */
/*   Updated: 2026/12/01 19:29:48 by aldecour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/hooks.h"

# define FORWARD 1
# define BACKWARD 0

void	rotate_view(t_data *data, double rot_speed)
{
	vec_rotate(data->player.dir, rot_speed);
	vec_rotate(data->player.plane, rot_speed);
}

t_intmap	pick_direction(t_data *data, bool is_forward)
{
	t_intmap	p;

	if (is_forward)
	{
		p.x = (int) (data->player.coords->x + data->player.dir->x * MOV_SPEED);
		p.y = (int) (data->player.coords->y + data->player.dir->y * MOV_SPEED);
	}
	else
	{
		p.x = (int) (data->player.coords->x - data->player.dir->x * MOV_SPEED);
		p.y = (int) (data->player.coords->y - data->player.dir->y * MOV_SPEED);
	}
	return (p);
}

void	move_player(t_data *data, bool is_forward)
{
	t_intmap	new;
	t_intmap	current;

	new = pick_direction(data, is_forward);
	current.x = (int) data->player.coords->x;
	current.y = (int) data->player.coords->y;
	if (is_forward)
	{
		if (data->map.map[new.x][current.y] != '1')
			data->player.coords->x += data->player.dir->x * MOV_SPEED;
		if (data->map.map[current.x][new.y] != '1')
			data->player.coords->y += data->player.dir->y * MOV_SPEED;
	}
	else
	{
		if (data->map.map[new.x][current.y] != '1')
			data->player.coords->x -= data->player.dir->x * MOV_SPEED;
		if (data->map.map[current.x][new.y] != '1')
			data->player.coords->y -= data->player.dir->y * MOV_SPEED;
	}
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
		move_player(data, FORWARD);
	else if (data->key_table[SDL_SCANCODE_S] == true)
		move_player(data, BACKWARD);
}
