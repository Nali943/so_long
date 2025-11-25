/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idjakovi <idjakovi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/10 14:58:15 by idjakovi          #+#    #+#             */
/*   Updated: 2024/06/11 16:07:22 by idjakovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_equal_zero(void)
{
	write(1, "0", 1);
	return (1);
}

int	ft_putnbr(long n)
{
	char	c[50];
	int		i;
	int		j;

	i = 0;
	j = 0;
	if (n == 0)
		return (ft_equal_zero());
	if (n < 0)
	{
		n *= -1;
		write(1, "-", 1);
		j++;
	}
	while (n)
	{
		c[i++] = (n % 10) + 48;
		n /= 10;
		j++;
	}
	while (i > 0)
		write(1, &c[--i], 1);
	return (j);
}
