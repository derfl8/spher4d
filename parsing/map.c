/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abegou <abegou@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 21:28:31 by abegou            #+#    #+#             */
/*   Updated: 2026/12/10 19:03:52 by abegou           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/parsing.h"
#include "libft.h"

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
        len = ft_strlen(data->lines[data->map.start + i]);
        if (len > max)
            max = len;
        i++;
    }
    data->map.width = max;
}

static char    *copy_paste_line(char *s, int width)
{
    char    *line;

    line = malloc(width + 1);
    if (!line)
        return (NULL);
    ft_memset(line, ' ', width);
    ft_memcpy(line, s, ft_strlen(s));
    line[width] = '\0';
    return (line);
}

void    copy_paste_map(t_data *data)
{
    int i;

    data->map.map = ft_calloc(data->map.height + 1, sizeof(char *));
    if (!data->map.map)
        err_exit(data, "Malloc failed");
    i = 0;
    while (i < data->map.height)
    {
        data->map.map[i] = copy_paste_line(data->lines[data->map.start + i], data->map.width);
        if (!data->map.map[i])
            err_exit(data, "Malloc failed");
        i++;
    }    
}