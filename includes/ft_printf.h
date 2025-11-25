/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idjakovi <idjakovi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/06 19:08:21 by idjakovi          #+#    #+#             */
/*   Updated: 2024/09/06 17:27:26 by idjakovi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <stdlib.h>
# include <unistd.h>

int		ft_putstr(char *str);
int		ft_putnbr_hexa_lower(unsigned long n);
int		ft_putunsigned_int(unsigned int n);
int		ft_putptr(void *ptr);
int		ft_putnbr(long n);
int		ft_putnbr_hexa_upper(unsigned int n);
int		ft_putchar(char c);
char	*ft_strchr2(const char *s, int c);
int		ft_print_formats(const char *format, va_list args);
int		ft_find_args(char type, va_list args);
int		ft_printf(const char *format, ...);
int		ft_print_string(char *str);

#endif
