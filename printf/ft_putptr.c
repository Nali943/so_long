/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putptr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idjakovi <idjakovi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/10 14:20:41 by idjakovi          #+#    #+#             */
/*   Updated: 2024/06/12 14:49:38 by idjakovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putptr(void *ptr)
{
	unsigned long	addr;
	int				count;

	count = 0;
	if (!ptr)
		count += write(1, "(nil)", 5);
	else
	{
		addr = (unsigned long)ptr;
		count += write(1, "0x", 2);
		count += ft_putnbr_hexa_lower(addr);
	}
	return (count);
}
/*
int	main(void)
{
	void			*ptr;
	unsigned int	tmp_ptr;

	ptr = &tmp_ptr;
	ft_putptr(ptr);
	// printf("/n%d/n", ft_putptr(ptr));
}
*/
