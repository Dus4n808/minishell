/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/03 02:27:23 by marguima          #+#    #+#             */
/*   Updated: 2025/10/10 10:20:26 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
 * Convertit un entier en une chaîne de caractères allouée dynamiquement.
 *
 * - Calcule la longueur nécessaire avec ft_nblen.
 * - Alloue len + 1 octets initialisés à 0 via ft_calloc.
 * - Gère la valeur 0 et les nombres négatifs (y compris INT_MIN) en travaillant
 *   sur un long, puis remplit la chaîne en base 10.
 *
 * Retourne un pointeur vers la chaîne nul-terminée ou
 * NULL si l'allocation échoue.
 */

#include "libft.h"

size_t	ft_nblen(long nb)
{
	size_t	len;

	len = 0;
	if (nb == 0)
		return (1);
	if (nb < 0)
	{
		len = 1;
		nb = -nb;
	}
	while (nb != 0)
	{
		nb = nb / 10;
		len++;
	}
	return (len);
}

char	*ft_itoa(int n)
{
	long	nb;
	size_t	len;
	char	*dst;

	nb = n;
	len = ft_nblen(nb);
	dst = ft_calloc(len + 1, sizeof(char));
	if (!dst)
		return (NULL);
	if (nb == 0)
	{
		dst[0] = '0';
		return (dst);
	}
	if (nb < 0)
	{
		dst[0] = '-';
		nb = -nb;
	}
	while (nb != 0)
	{
		dst[len-- - 1] = nb % 10 + '0';
		nb = nb / 10;
	}
	return (dst);
}
