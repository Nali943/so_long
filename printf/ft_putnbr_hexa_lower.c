/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_hexa_lower.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idjakovi <idjakovi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/10 15:08:16 by idjakovi          #+#    #+#             */
/*   Updated: 2024/06/11 15:52:00 by idjakovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_equal_zero(void)
{
	write(1, "0", 1);
	return (1);
}

int	ft_putnbr_hexa_lower(unsigned long n)
{
	char	c[50];
	char	*base;
	int		i;
	int		j;

	base = "0123456789abcdef";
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
	printf(" len : %d\n", ft_putnbr_hexa_lower(-99));
}
*/
