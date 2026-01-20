/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_unsigned.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 15:25:57 by marguima          #+#    #+#             */
/*   Updated: 2025/10/12 06:01:35 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_unsigned(unsigned int n)
{
	unsigned char		c;
	unsigned long int	nb;
	int					len;

	nb = (unsigned long int)n;
	len = 0;
	if (nb > 9)
		len += ft_print_unsigned(nb / 10);
	c = (nb % 10) + '0';
	len += write(1, &c, 1);
	return (len);
}
