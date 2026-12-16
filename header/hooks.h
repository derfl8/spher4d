/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abegou <abegou@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 21:41:58 by aldecour          #+#    #+#             */
/*   Updated: 2026/12/15 18:07:17 by aldecour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HOOKS_H
# define HOOKS_H

# include "spher4d.h"

struct	s_data;

typedef enum e_direction
{
	DIR_FORWARD,
	DIR_BACKWARD,
	DIR_LEFT,
	DIR_RIGHT,
}		t_direction;

//events handling
void	key_up_hook(int key, void *param);
void	key_down_hook(int key, void *param);
void	window_hook(int event, void *param);

void	hook_handler(struct s_data *data);

//movement
void	move_player(struct s_data *data, t_direction direction);

#endif
