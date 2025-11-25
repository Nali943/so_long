/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idjakovi <idjakovi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/12 16:18:12 by idjakovi          #+#    #+#             */
/*   Updated: 2024/10/22 16:46:12 by idjakovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	main(int ac, char *av[])
{
	t_vars	vars;

	if (ac == 1)
		map_error("No map specified");
	else if (ac > 2)
		map_error("Type only one map");
	else if (ac == 2 && check_map_ber(av[1]))
		vars.map.map_path = av[1];
	main_bis(&vars);
	vars.mlx = mlx_init();
	vars.win = mlx_new_window(vars.mlx, vars.map.map_w * SIZE_TILE,
			vars.map.map_h * SIZE_TILE, WIN_NAME);
	vars.img = mlx_new_image(vars.mlx, vars.map.map_w * SIZE_TILE,
			vars.map.map_h * SIZE_TILE);
	vars.addr = mlx_get_data_addr(vars.img, &vars.bits_per_pixel,
			&vars.line_length, &vars.endian);
	load_sprites(&vars);
	draw_background(&vars);
	draw_map(&vars);
	mlx_hook(vars.win, 2, 1L << 0, key_handler, &vars);
	mlx_hook(vars.win, 17, 1L << 0, close_window, &vars);
	mlx_loop_hook(vars.mlx, render, &vars);
	mlx_loop(vars.mlx);
}

void	main_bis(t_vars *vars)
{
	init_game(vars, vars->map.map_path);
	map_parser(&vars->map, vars);
	fill_grid(vars);
	free_tiles(vars);
	ft_printf("Number of moves : ");
}

int	render(t_vars *vars)
{
	if (!vars->won)
		draw_player(vars);
	else
	{
		ft_printf("You win !\n");
		ft_free_tab(vars->map.grid);
		mlx_destroy_image(vars->mlx, vars->f_sp.img);
		mlx_destroy_image(vars->mlx, vars->p_sp.img);
		mlx_destroy_image(vars->mlx, vars->e_sp.img);
		mlx_destroy_image(vars->mlx, vars->c_sp.img);
		mlx_destroy_image(vars->mlx, vars->w_sp.img);
		mlx_destroy_image(vars->mlx, vars->img);
		mlx_destroy_window(vars->mlx, vars->win);
		mlx_destroy_display(vars->mlx);
		free(vars->mlx);
		exit(0);
	}
	return (0);
}
