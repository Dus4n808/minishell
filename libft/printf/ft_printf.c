/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 13:18:36 by marguima          #+#    #+#             */
/*   Updated: 2025/10/13 09:32:10 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printargs(char a, va_list *args)
{
	if (a == 'c')
		return (ft_print_char(va_arg(*args, int)));
	else if (a == 's')
		return (ft_print_str(va_arg(*args, char *)));
	else if (a == 'i' || a == 'd')
		return (ft_print_nbr(va_arg(*args, int)));
	else if (a == 'u')
		return (ft_print_unsigned(va_arg(*args, unsigned int)));
	else if (a == 'x' || a == 'X')
		return (ft_print_hex(va_arg(*args, unsigned int), a));
	else if (a == 'p')
		return (ft_print_ptr(va_arg(*args, void *)));
	else if (a == '%')
		return (write(1, "%", 1));
	return (0);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		i;
	int		len;

	i = 0;
	len = 0;
	va_start(args, format);
	while (format[i])
	{
		if (format[i] == '%')
		{
			i++;
			len += ft_printargs(format[i], &args);
		}
		else
			len += write(1, &format[i], 1);
		i++;
	}
	va_end(args);
	return (len);
}
