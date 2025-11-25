/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idjakovi <idjakovi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/16 19:15:28 by idjakovi          #+#    #+#             */
/*   Updated: 2024/10/19 19:55:10 by idjakovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	draw_background(t_vars *vars)
{
	t_point	start;
	t_point	end;

	start.x = 0;
	start.y = 0;
	end.x = vars->map.map_w * SIZE_TILE;
	end.y = vars->map.map_h * SIZE_TILE;
	while (start.y < end.y)
	{
		while (start.x < end.x)
		{
			mlx_put_image_to_window(vars->mlx, vars->win, vars->f_sp.img,
				start.x, start.y);
			start.x += SIZE_TILE;
		}
		start.x = 0;
		start.y += SIZE_TILE;
	}
}

void	draw_map(t_vars *vars)
{
	t_point	start;
	int		s;

	s = SIZE_TILE;
	start.x = 0;
	start.y = 0;
	while (start.y < vars->map.map_h * s)
	{
		while (start.x < vars->map.map_w * s)
		{
			if (vars->map.grid[start.y / s][start.x / s] == WALL)
				put_sp(vars, start, WALL);
			else if (vars->map.grid[start.y / s][start.x / s] == COLLECT)
				put_sp(vars, start, COLLECT);
			else if (vars->map.grid[start.y / s][start.x / s] == START)
				put_sp(vars, start, START);
			else if (vars->map.grid[start.y / s][start.x / s] == EXIT)
				put_sp(vars, start, EXIT);
			else if (vars->map.grid[start.y / s][start.x / s] == FLOOR)
				put_sp(vars, start, FLOOR);
			start.x += s;
		}
		start.x = 0;
		start.y += s;
	}
}

void	draw_player(t_vars *vars)
{
	mlx_put_image_to_window(vars->mlx, vars->win, vars->p_sp.img,
		vars->player.pos.x * SIZE_TILE, vars->player.pos.y * SIZE_TILE);
	np_pos(vars, vars->player.pos);
	if ((vars->player.pos.x * SIZE_TILE != vars->player.start_pos.x * SIZE_TILE)
		|| (vars->player.pos.y * SIZE_TILE != vars->player.start_pos.y
			* SIZE_TILE))
		mlx_put_image_to_window(vars->mlx, vars->win, vars->f_sp.img,
			vars->player.start_pos.x * SIZE_TILE, vars->player.start_pos.y
			* SIZE_TILE);
}

void	put_sp(t_vars *vars, t_point start, char type)
{
	if (type == WALL)
		mlx_put_image_to_window(vars->mlx, vars->win, vars->w_sp.img, start.x,
			start.y);
	else if (type == COLLECT)
		mlx_put_image_to_window(vars->mlx, vars->win, vars->c_sp.img, start.x,
			start.y);
	else if (type == START)
		mlx_put_image_to_window(vars->mlx, vars->win, vars->p_sp.img, start.x,
			start.y);
	else if (type == EXIT)
		mlx_put_image_to_window(vars->mlx, vars->win, vars->e_sp.img, start.x,
			start.y);
	else if (type == FLOOR)
		mlx_put_image_to_window(vars->mlx, vars->win, vars->f_sp.img, start.x,
			start.y);
}

void	print_moves(t_vars *vars)
{
	vars->moves++;
	ft_printf("%d\n", vars->moves);
}
