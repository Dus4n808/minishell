/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_ptr.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 22:00:41 by marguima          #+#    #+#             */
/*   Updated: 2025/10/13 09:31:12 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printptr(unsigned long long int nb)
{
	unsigned char		reste;
	unsigned char		c;
	int					len;

	len = 0;
	if (nb == 0)
	{
		write(1, "0", 1);
		return (1);
	}
	if (nb > 15)
		len += ft_printptr(nb / 16);
	reste = nb % 16;
	if (reste <= 9)
		c = reste + '0';
	else
		c = 'a' + (reste - 10);
	len += write(1, &c, 1);
	return (len);
}

int	ft_print_ptr(void *ptr)
{
	int						len;
	unsigned long long int	p;

	len = 0;
	p = (unsigned long long int)ptr;
	if (!p)
	{
		len += write(1, "(nil)", 5);
		return (len);
	}
	len += write(1, "0x", 2);
	len += ft_printptr(p);
	return (len);
}
