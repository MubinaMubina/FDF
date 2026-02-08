/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   resize.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmubina <mmubina@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/15 10:00:00 by mmubina           #+#    #+#             */
/*   Updated: 2026/02/09 00:16:43 by mmubina          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/fdf.h"

void	resize_hook(int32_t width, int32_t height, void *param)
{
	t_fdf	*f;

	f = (t_fdf *)param;
	if (width <= 0 || height <= 0)
		return ;
	mlx_delete_image(f->mlx, f->img);
	f->img = mlx_new_image(f->mlx, width, height);
	if (!f->img)
		return ;
	mlx_image_to_window(f->mlx, f->img, 0, 0);
	f->cam.offset_x = width / 2;
	f->cam.offset_y = height / 2;
	draw_map(f);
}

int	is_hexdigit(char c)
{
	return ((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A'
			&& c <= 'F'));
}

int	skip_hex_color(const char *str, int i)
{
	if (str[i] != ',')
		return (i);
	i++;
	if (str[i] == '0' && (str[i + 1] == 'x' || str[i + 1] == 'X'))
		i += 2;
	else
		return (-1);
	if (!is_hexdigit(str[i]))
		return (-1);
	while (is_hexdigit(str[i]))
		i++;
	return (i);
}

t_map	parse_map(const char *filename)
{
	t_map	map;
	int		fd;

	ft_memset(&map, 0, sizeof(t_map));
	fd = open_and_allocate(filename, &map);
	if (fd < 0)
		return (map);
	if (!read_map_lines(fd, &map))
	{
		close(fd);
		return (map);
	}
	close(fd);
	return (map);
}
