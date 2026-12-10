/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abegou <abegou@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 21:28:31 by abegou            #+#    #+#             */
/*   Updated: 2026/12/10 18:41:17 by abegou           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/parsing.h"

int	line_map_start(t_data *data, int i)
{
	while (data->lines[i] && is_empty_line(data->lines[i]))
		i++;
	if (!data->lines[i])
		err_exit(data, "empty map");
	return (i);
}

void	map_height(t_data *data, int i)
{
	int start;

	start = i;
	while (data->lines[i] && !is_empty_line(data->lines[i]))
		i++;
	data->map.height = i - start;
	while (is_empty_line(data->lines[i]))
		i++;
	if (data->lines[i])
		err_exit(data, "Content after map");
}

void    map_width(t_data *data)
{
    int i;
    int max;
    int len;

    i = 0;
    max = 0;
    while (i < data->map.height)
    {
        len = ft_strlen(data->lines[data->map.start]);
        if (len > max)
            max = len;
        i++;
    }
    data->map.width = max;
}