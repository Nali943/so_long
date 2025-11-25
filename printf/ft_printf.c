/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idjakovi <idjakovi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/06 14:56:43 by idjakovi          #+#    #+#             */
/*   Updated: 2024/06/12 14:59:14 by idjakovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		len;

	if (format == NULL)
		return (-1);
	va_start(args, format);
	len = ft_print_formats(format, args);
	va_end(args);
	return (len);
}
/*
#include <stdio.h>

int	main(void)
{
	void			*ptr;
	unsigned int	tmp_ptr;

	ptr = &tmp_ptr;
	ft_printf("%p\n", ptr);
	printf("%p\n", ptr);
}
*/
