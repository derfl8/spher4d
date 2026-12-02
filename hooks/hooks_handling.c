/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks_handling.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldecour <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 17:58:06 by aldecour          #+#    #+#             */
/*   Updated: 2026/12/02 21:12:44 by aldecour         ###   ########.fr       */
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

t_intmap	handle_side_dir(t_data *data, t_direction direction, t_vec tmp_dir)
{
	t_intmap	new_pos;

	vec_rotate(&tmp_dir, M_PI / 2);
	if (direction == DIR_LEFT)
	{
		new_pos.x = (int) (data->player.coords->x + tmp_dir.x * MOV_SPEED);
		new_pos.y = (int) (data->player.coords->y + tmp_dir.y * MOV_SPEED);
	}
	else
	{
		new_pos.x = (int) (data->player.coords->x - tmp_dir.x * MOV_SPEED);
		new_pos.y = (int) (data->player.coords->y - tmp_dir.y * MOV_SPEED);
	}
	return (new_pos);
}

t_intmap	pick_direction(t_data *data, t_direction direction, t_vec *tmp_dir)
{
	t_intmap	new_pos;

	if (direction == DIR_FORWARD)
	{
		new_pos.x = (int) (data->player.coords->x + tmp_dir->x * MOV_SPEED);
		new_pos.y = (int) (data->player.coords->y + tmp_dir->y * MOV_SPEED);
	}
	else if (direction == DIR_BACKWARD)
	{
		new_pos.x = (int) (data->player.coords->x - tmp_dir->x * MOV_SPEED);
		new_pos.y = (int) (data->player.coords->y - tmp_dir->y * MOV_SPEED);
	}
	else
		new_pos = handle_side_dir(data, direction, *tmp_dir);
	return (new_pos);
}

void	move_player(t_data *data, t_direction direction)
{
	t_intmap	new;
	t_intmap	current;
	t_vec		tmp_dir;

	tmp_dir.x = data->player.dir->x;
	tmp_dir.y = data->player.dir->y;
	new = pick_direction(data, direction, &tmp_dir);
	current.x = (int) data->player.coords->x;
	current.y = (int) data->player.coords->y;
	if (direction == DIR_FORWARD)
	{
		if (data->map.map[new.x][current.y] != '1')
			data->player.coords->x += data->player.dir->x * MOV_SPEED;
		if (data->map.map[current.x][new.y] != '1')
			data->player.coords->y += data->player.dir->y * MOV_SPEED;
	}
	else if (direction == DIR_BACKWARD)
	{
		if (data->map.map[new.x][current.y] != '1')
			data->player.coords->x -= data->player.dir->x * MOV_SPEED;
		if (data->map.map[current.x][new.y] != '1')
			data->player.coords->y -= data->player.dir->y * MOV_SPEED;
	}
	vec_rotate(&tmp_dir, M_PI / 2);
	if (direction == DIR_LEFT)
	{
		if (data->map.map[new.x][current.y] != '1')
			data->player.coords->x += tmp_dir.x * MOV_SPEED;
		if (data->map.map[current.x][new.y] != '1')
			data->player.coords->y += tmp_dir.y * MOV_SPEED;
	}
	else if (direction == DIR_RIGHT)
	{
		if (data->map.map[new.x][current.y] != '1')
			data->player.coords->x -= tmp_dir.x * MOV_SPEED;
		if (data->map.map[current.x][new.y] != '1')
			data->player.coords->y -= tmp_dir.y * MOV_SPEED;
	}
}

void	hook_handler(t_data *data)
{
	if (!data->buttons_pressed)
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
		move_player(data, DIR_FORWARD);
	else if (data->key_table[SDL_SCANCODE_S] == true)
		move_player(data, DIR_BACKWARD);
	else if (data->key_table[SDL_SCANCODE_A] == true)
		move_player(data, DIR_LEFT);
	else if (data->key_table[SDL_SCANCODE_D] == true)
		move_player(data, DIR_RIGHT);
}
