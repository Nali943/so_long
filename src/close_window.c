/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   close_window.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idjakovi <idjakovi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/19 18:53:18 by idjakovi          #+#    #+#             */
/*   Updated: 2024/10/22 16:57:03 by idjakovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	close_window(t_vars *vars)
{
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

void	ft_free_tab(char **tab)
{
	size_t	i;

	i = 0;
	if (!tab)
		return ;
	while (tab[i])
	{
		if (tab[i] != NULL)
			free(tab[i]);
		i++;
	}
	free(tab);
}

int	unknown_character(char c)
{
	if (c != COLLECT && c != START && c != EXIT && c != WALL && c != FLOOR)
		return (1);
	return (0);
}
