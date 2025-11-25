/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idjakovi <idjakovi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/13 17:55:03 by idjakovi          #+#    #+#             */
/*   Updated: 2024/10/22 16:56:30 by idjakovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	initiate_map_filling(t_vars *vars, t_point *p)
{
	size_t	i;

	i = 0;
	vars->map.fd = open(vars->map.map_path, O_RDONLY);
	if (!vars->map.fd)
	{
		map_error("error fd\n");
		exit(1);
	}
	vars->map.grid = malloc((vars->map.map_h + 1) * sizeof(char *));
	vars->map.tiles = malloc((vars->map.map_h + 1) * sizeof(t_tile *));
	while (i <= vars->map.map_h)
	{
		vars->map.grid[i] = NULL;
		vars->map.tiles[i] = NULL;
		i++;
	}
	p->x = 0;
	p->y = 0;
}

void	check_s_e_and_c(t_vars *vars, char c, t_point cursor)
{
	if (c == START)
	{
		vars->start_found++;
		vars->player.pos = cursor;
		vars->player.start_pos = cursor;
	}
	else if (c == EXIT)
		vars->exit_found++;
	else if (c == COLLECT)
		vars->collectibles++;
}

int	check_walls(t_vars *vars)
{
	size_t	y;
	size_t	x;

	y = 0;
	x = 0;
	while (x < vars->map.map_w)
	{
		if (vars->map.grid[y][x] != WALL)
			return (1);
		else if (vars->map.grid[vars->map.map_h - 1][x] != WALL)
			return (1);
		x++;
	}
	x = 0;
	while (y < vars->map.map_h)
	{
		if (vars->map.grid[y][x] != WALL)
			return (1);
		else if (vars->map.grid[y][vars->map.map_w - 1] != WALL)
			return (1);
		y++;
	}
	return (0);
}

void	check_map(t_vars *vars)
{
	if (vars->exit_found <= 0)
	{
		ft_free_tab(vars->map.grid);
		free_tiles(vars);
		map_error("No exit found on map.");
	}
	if (vars->exit_found > 1)
	{
		ft_free_tab(vars->map.grid);
		free_tiles(vars);
		map_error("Multiple exit found.");
	}
	if (vars->start_found <= 0)
	{
		ft_free_tab(vars->map.grid);
		free_tiles(vars);
		map_error("No start position found on the map.");
	}
}

void	check_map2(t_vars *vars)
{
	if (vars->start_found > 1)
	{
		ft_free_tab(vars->map.grid);
		free_tiles(vars);
		map_error("Multiple start positions.");
	}
	if (vars->collectibles <= 0)
	{
		ft_free_tab(vars->map.grid);
		free_tiles(vars);
		map_error("No collectibles found on the map.");
	}
	if (vars->map.accessible_exit != 1)
	{
		ft_free_tab(vars->map.grid);
		free_tiles(vars);
		map_error("Exit is not reachable.");
	}
	if (vars->map.accessible_collectibles != vars->collectibles)
	{
		ft_free_tab(vars->map.grid);
		free_tiles(vars);
		map_error("At least one collectible is not reachable.");
	}
}
