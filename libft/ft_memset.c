/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 03:01:42 by marguima          #+#    #+#             */
/*   Updated: 2025/10/10 10:21:38 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
 * > Remplit une zone mémoire avec la valeur c.
 * J’écris c dans chaque octet, pendant n octets,
 * puis je renvoie l’adresse de départ.
 */

#include "libft.h"

void	*ft_memset(void *s, int c, size_t n)
{
	unsigned char	*dst;

	dst = (unsigned char *)s;
	while (n--)
		*dst++ = (unsigned char)c;
	return (s);
}
