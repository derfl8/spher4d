/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_file.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abegou <abegou@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 18:15:17 by abegou            #+#    #+#             */
/*   Updated: 2026/11/29 23:17:12 by abegou           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/parsing.h"
#include "libft.h"

int	check_texture_format(char *path)
{
	char	*tmp;
	int		i;

	i = ft_strlen(path);
	if (i <= 4)
		return (0);
	tmp = path + i - 4;
	if (!ft_strncmp(tmp, ".png", 4) || !ft_strncmp(tmp, ".jpg", 4)
		|| !ft_strncmp(tmp, ".bmp", 4) || !ft_strncmp(tmp, ".tga", 4)
		|| !ft_strncmp(tmp, ".gif", 4) || !ft_strncmp(tmp, ".psd", 4)
		|| !ft_strncmp(tmp, ".pic", 4) || !ft_strncmp(tmp, ".ppm", 4)
		|| !ft_strncmp(tmp, ".pgm", 4))
		return (1);
	return (0);
}

void	parse_texture(t_data *data, char **dst, char *str)
{
    char    *path;
    int     fd;

    if (*dst)
        err_exit(data, "Duplicate");
    path = ft_strtrim(str, " ");
    if (!path || ft_strchr(path, ' ') != NULL)
    {
        free(path);
        err_exit(data, "Wrong path");
    }
    if (!check_texture_format(path))
    {
        free(path);
        err_exit(data, "Wrong path");
    }
    fd = open(path, O_RDONLY);
    if (fd == -1)
    {
        free(path);
        err_exit(data, "Open failed");
    }
    close(fd);
    *dst = path;
}
