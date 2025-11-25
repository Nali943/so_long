/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putunsigned_int.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idjakovi <idjakovi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/10 14:47:30 by idjakovi          #+#    #+#             */
/*   Updated: 2024/06/11 15:59:19 by idjakovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putunsigned_int(unsigned int n)
{
	char	c[50];
	int		i;
	int		j;

	j = 0;
	i = 0;
	if (0 == n)
	{
		write(1, "0", 1);
		return (1);
	}
	while (n)
	{
		c[i++] = (n % 10) + 48;
		n /= 10;
	}
	while (i > 0)
	{
		write(1, &c[--i], 1);
		j++;
	}
	return (j);
}
