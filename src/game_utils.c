/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idjakovi <idjakovi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/13 15:07:47 by idjakovi          #+#    #+#             */
/*   Updated: 2024/10/22 16:52:12 by idjakovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	init_game(t_vars *vars, char *map_path)
{
	vars->map.map_path = map_path;
	vars->collected = 0;
	vars->exit_unlocked = FALSE;
	vars->collectibles = 0;
	vars->won = FALSE;
	vars->moves = 0;
	vars->exit_found = 0;
	vars->start_found = 0;
	vars->map.accessible_exit = 0;
	vars->map.accessible_collectibles = 0;
	vars->flag = 0;
}

void	load_sprites(t_vars *vars)
{
	vars->p_sp.img = mlx_xpm_file_to_image(vars->mlx, "img/p_sp.xpm",
			&vars->p_sp.sprite_w, &vars->p_sp.sprite_h);
	vars->w_sp.img = mlx_xpm_file_to_image(vars->mlx, "img/w_sp.xpm",
			&vars->w_sp.sprite_w, &vars->w_sp.sprite_h);
	vars->c_sp.img = mlx_xpm_file_to_image(vars->mlx, "img/c_sp.xpm",
			&vars->c_sp.sprite_w, &vars->c_sp.sprite_h);
	vars->e_sp.img = mlx_xpm_file_to_image(vars->mlx, "img/e_sp.xpm",
			&vars->e_sp.sprite_w, &vars->e_sp.sprite_h);
	vars->f_sp.img = mlx_xpm_file_to_image(vars->mlx, "img/f_sp.xpm",
			&vars->f_sp.sprite_w, &vars->f_sp.sprite_h);
}

int	key_handler(int keycode, t_vars *vars)
{
	if (keycode == 53 || keycode == 65307)
		close_window(vars);
	else if (keycode == 'd' && !vars->won)
	{
		if (np_pos(vars, (t_point){vars->player.pos.x + 1, vars->player.pos.y}))
			draw_moves(vars, (t_move){1, 0, 0, 0});
	}
	else if (keycode == 'a' && !vars->won)
	{
		if (np_pos(vars, (t_point){vars->player.pos.x - 1, vars->player.pos.y}))
			draw_moves(vars, (t_move){0, 1, 0, 0});
	}
	else if (keycode == 'w' && !vars->won)
	{
		if (np_pos(vars, (t_point){vars->player.pos.x, vars->player.pos.y - 1}))
			draw_moves(vars, (t_move){0, 0, 0, 1});
	}
	else if (keycode == 's' && !vars->won)
	{
		if (np_pos(vars, (t_point){vars->player.pos.x, vars->player.pos.y + 1}))
			draw_moves(vars, (t_move){0, 0, 1, 0});
	}
	return (0);
}

void	draw_moves(t_vars *vars, t_move move)
{
	print_moves(vars);
	if (vars->map.grid[vars->player.pos.y + move.plus_y
			- move.minus_y][vars->player.pos.x + move.plus_x
		- move.minus_x] == EXIT)
		mlx_put_image_to_window(vars->mlx, vars->win, vars->e_sp.img,
			(vars->player.pos.x + move.plus_x - move.minus_x) * SIZE_TILE,
			(vars->player.pos.y + move.plus_y - move.minus_y) * SIZE_TILE);
	else
		mlx_put_image_to_window(vars->mlx, vars->win, vars->f_sp.img,
			(vars->player.pos.x + move.plus_x - move.minus_x) * SIZE_TILE,
			(vars->player.pos.y + move.plus_y - move.minus_y) * SIZE_TILE);
}

int	np_pos(t_vars *vars, t_point np)
{
	if (np.x < vars->map.map_w && np.y < vars->map.map_h)
	{
		if (vars->map.grid[np.y][np.x] == COLLECT)
		{
			vars->collected++;
			vars->map.grid[np.y][np.x] = FLOOR;
			if (vars->collected == vars->collectibles)
				vars->exit_unlocked = 1;
			vars->player.pos = np;
			return (1);
		}
		else if (vars->map.grid[np.y][np.x] == EXIT && vars->exit_unlocked)
		{
			vars->player.pos = np;
			vars->won = 1;
			return (1);
		}
		else if (vars->map.grid[np.y][np.x] != WALL)
		{
			vars->player.pos = np;
			return (1);
		}
	}
	return (0);
}
