/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idjakovi <idjakovi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/13 16:22:54 by idjakovi          #+#    #+#             */
/*   Updated: 2024/10/22 13:28:19 by idjakovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

size_t	get_len_map_w(char *line_map)
{
	size_t	l;

	l = 0;
	while (line_map[l] && line_map[l] != '\n')
		l++;
	return (l);
}

void	free_tiles(t_vars *vars)
{
	size_t	i;

	i = 0;
	while (i < vars->map.map_h)
	{
		free(vars->map.tiles[i]);
		vars->map.tiles[i] = NULL;
		i++;
	}
	free(vars->map.tiles);
	vars->map.tiles = NULL;
}

int	check_map_ber(char *s)
{
	size_t	l;

	l = ft_strlen(s);
	if (s[l - 1] != 'r' || s[l - 2] != 'e' || s[l - 3] != 'b' || s[l - 4] != '.'
		|| s[l - 5] == '/')
		map_error("File must be a .ber");
	return (1);
}

void	check_path(t_point p, t_vars *vars)
{
	size_t	map_width;
	size_t	map_height;

	map_width = vars->map.map_w;
	map_height = vars->map.map_h;
	if (vars->map.grid[p.y][p.x] == WALL || vars->map.tiles[p.y][p.x].value == 1
		|| p.x < 0 || p.y < 0 || p.x > map_width || p.y > map_height)
		return ;
	vars->map.tiles[p.y][p.x].value = 1;
	if (vars->map.grid[p.y][p.x] == EXIT)
		vars->map.accessible_exit = 1;
	if (vars->map.grid[p.y][p.x] == COLLECT)
		vars->map.accessible_collectibles++;
	check_path((t_point){p.x - 1, p.y}, vars);
	check_path((t_point){p.x + 1, p.y}, vars);
	check_path((t_point){p.x, p.y - 1}, vars);
	check_path((t_point){p.x, p.y + 1}, vars);
	return ;
}

void	map_error(char *str)
{
	ft_printf("Error\n");
	ft_printf("%s\n", str);
	exit(1);
}
