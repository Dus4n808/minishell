/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_nbr.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/11 15:00:18 by marguima          #+#    #+#             */
/*   Updated: 2025/10/11 22:19:34 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_nbr(int n)
{
	unsigned char	c;
	long			nb;
	int				len;

	nb = (long)n;
	len = 0;
	if (nb < 0)
	{
		len += write(1, "-", 1);
		nb = -nb;
	}
	if (nb > 9)
	{
		len += ft_print_nbr(nb / 10);
	}
	c = (nb % 10) + '0';
	len += write(1, &c, 1);
	return (len);
}
