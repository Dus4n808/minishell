/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 13:32:28 by marguima          #+#    #+#             */
/*   Updated: 2025/10/10 14:14:43 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Convertit une chaîne de caractères en entier (int).
** - Ignore d'abord les espaces blancs ASCII (tab, espace, etc.).
** - Gère ensuite le signe ('+' ou '-').
** - Lit les chiffres tant qu'il y en a et construit le nombre.
** - S'arrête dès qu'un caractère n'est pas un chiffre.
** Renvoie l'entier obtenu.
*/

#include "libft.h"

int	ft_atoi(const char *nptr)
{
	size_t	i;
	int		sign;
	long	stock;

	i = 0;
	sign = 1;
	stock = 0;
	while (nptr[i] == 32 || (nptr[i] >= 9 && nptr[i] <= 13))
		i++;
	if (nptr[i] == '-' || nptr[i] == '+')
	{
		if (nptr[i] == '-')
			sign = -1;
		i++;
	}
	while (ft_isdigit(nptr[i]))
		stock = stock * 10 + (nptr[i++] - '0');
	return (stock * sign);
}
