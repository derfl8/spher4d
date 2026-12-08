/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldecour <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 21:41:58 by aldecour          #+#    #+#             */
/*   Updated: 2026/12/02 20:28:19 by aldecour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HOOKS_H
# define HOOKS_H

# include "spher4d.h"

struct s_data;

typedef enum	e_direction
{
	DIR_FORWARD,
	DIR_BACKWARD,
	DIR_LEFT,
	DIR_RIGHT,
}				t_direction;

void	key_up_hook(int key, void *param);
void	key_down_hook(int key, void *param);
void	window_hook(int event, void *param);
void	hook_handler(struct s_data *data);

#endif
