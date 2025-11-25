/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_find_args.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idjakovi <idjakovi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/10 19:04:35 by idjakovi          #+#    #+#             */
/*   Updated: 2024/06/11 16:08:00 by idjakovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_find_args(char type, va_list args)
{
	int	count;

	count = 0;
	if (type == 'c')
		count += ft_putchar(va_arg(args, int));
	else if (type == 'p')
		count += ft_putptr(va_arg(args, void *));
	else if (type == 's')
		count += ft_print_string(va_arg(args, char *));
	else if (type == 'd' || type == 'i')
		count += ft_putnbr(va_arg(args, int));
	else if (type == 'u')
		count += ft_putunsigned_int(va_arg(args, unsigned int));
	else if (type == 'x')
		count += ft_putnbr_hexa_lower(va_arg(args, unsigned int));
	else if (type == 'X')
		count += ft_putnbr_hexa_upper(va_arg(args, unsigned int));
	return (count);
}
