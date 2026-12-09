/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abegou <abegou@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 21:28:31 by abegou            #+#    #+#             */
/*   Updated: 2026/12/09 22:20:15 by abegou           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/parsing.h"

int line_map_start(t_data *data, int i)
{
    while (data->lines[i] && is_empty_line(data->lines[i]))
    {
        if (!data->lines[i])
            err_exit(data, "empty map");
        i++;
    }
    return (i);
}

int map_height(t_data *data, int i)
{
    
}