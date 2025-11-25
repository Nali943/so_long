/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_hexa_upper.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idjakovi <idjakovi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/10 16:46:54 by idjakovi          #+#    #+#             */
/*   Updated: 2024/06/12 15:04:13 by idjakovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_equal_zero(void)
{
	write(1, "0", 1);
	return (1);
}

int	ft_putnbr_hexa_upper(unsigned int n)
{
	char	c[50];
	char	*base;
	int		i;
	int		j;

	base = "0123456789ABCDEF";
	i = 0;
	j = 0;
	if (n == 0)
		return (ft_equal_zero());
	while (n)
	{
		c[i++] = base[n % 16];
		n /= 16;
		j++;
	}
	while (i > 0)
		write(1, &c[--i], 1);
	return (j);
}
/*
int	main(void)
{
	printf(" len : %d\n", ft_putnbr_hexa_upper(745));
	ft_printf("");
}
*/
