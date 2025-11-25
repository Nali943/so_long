/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_formats.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idjakovi <idjakovi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/10 19:12:49 by idjakovi          #+#    #+#             */
/*   Updated: 2024/09/06 17:28:57 by idjakovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_formats(const char *str, va_list args)
{
	int	i;
	int	len;

	i = 0;
	len = 0;
	while (str[i])
	{
		if (str[i] == '%' && str[i + 1])
		{
			i++;
			if (ft_strchr2("cspdiuxX", str[i]))
				len += ft_find_args(str[i], args);
			else
			{
				len += ft_putchar('%');
				if (str[i] != '%')
					len += ft_putchar(str[i]);
			}
		}
		else
			len += ft_putchar(str[i]);
		i++;
	}
	return (len);
}
