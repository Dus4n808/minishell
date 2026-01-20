/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_hex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 17:10:55 by marguima          #+#    #+#             */
/*   Updated: 2025/10/11 17:50:40 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_hex(unsigned int nb, char format)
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
		len += ft_print_hex(nb / 16, format);
	reste = nb % 16;
	if (reste <= 9)
		c = reste + '0';
	else
	{
		if (format == 'x')
			c = 'a' + (reste - 10);
		else
			c = 'A' + (reste - 10);
	}
	len += write(1, &c, 1);
	return (len);
}
