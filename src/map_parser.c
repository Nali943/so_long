/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idjakovi <idjakovi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/12 15:53:22 by idjakovi          #+#    #+#             */
/*   Updated: 2024/10/22 16:55:19 by idjakovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	map_parser(t_map *map, t_vars *vars)
{
	int		fd;
	char	*line;

	if (access(map->map_path, F_OK) == -1)
		map_error("Map not found.");
	fd = open(map->map_path, O_RDONLY);
	map->map_h = 0;
	map->map_w = 0;
	line = get_next_line(fd);
	while (line)
	{
		map->map_h++;
		if (map->map_h == 1)
			map->map_w = get_len_map_w(line);
		if (get_len_map_w(line) != map->map_w)
			vars->flag = 1;
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	if (vars->flag == 1)
		map_error("Map not rectangular.");
	if (map->map_h == 0)
		map_error("Empty map file.");
	return (0);
}

int	fill_grid(t_vars *vars)
{
	t_point	g_pos;
	char	*line;

	initiate_map_filling(vars, &g_pos);
	line = get_next_line(vars->map.fd);
	while (line)
	{
		allocate_line(vars, g_pos);
		while (g_pos.x < vars->map.map_w)
		{
			if (fill_tiles(vars, line, g_pos) == 1)
				vars->flag = 1;
			check_s_e_and_c(vars, vars->map.grid[g_pos.y][g_pos.x], g_pos);
			g_pos.x++;
		}
		g_pos.x = 0;
		g_pos.y++;
		free(line);
		line = get_next_line(vars->map.fd);
	}
	close(vars->map.fd);
	fill_grid_2(vars);
	return (1);
}

void	fill_grid_2(t_vars *vars)
{
	if (vars->flag == 1)
	{
		ft_free_tab(vars->map.grid);
		free_tiles(vars);
		map_error("Unrecognized character in map file.");
	}
	if (check_walls(vars))
	{
		ft_free_tab(vars->map.grid);
		free_tiles(vars);
		map_error("Map not enclosed in walls.");
	}
	check_path(vars->player.pos, vars);
	check_map(vars);
	check_map2(vars);
}

void	allocate_line(t_vars *vars, t_point grid_pos)
{
	vars->map.grid[grid_pos.y] = malloc((vars->map.map_w) * sizeof(char));
	vars->map.tiles[grid_pos.y] = malloc((vars->map.map_w) * sizeof(t_tile));
}

int	fill_tiles(t_vars *vars, char *line, t_point grid_pos)
{
	vars->map.grid[grid_pos.y][grid_pos.x] = line[grid_pos.x];
	vars->map.tiles[grid_pos.y][grid_pos.x].type = line[grid_pos.x];
	vars->map.tiles[grid_pos.y][grid_pos.x].value = 0;
	if (unknown_character(vars->map.tiles[grid_pos.y][grid_pos.x].type))
		return (1);
	return (0);
}
