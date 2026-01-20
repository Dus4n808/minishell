/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 23:47:00 by marguima          #+#    #+#             */
/*   Updated: 2025/10/10 10:21:33 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
 * > Copie n octets de src vers dst en gérant le chevauchement.
 * Si dst est avant src → je copie normal vers l’avant.
 * Si dst est après src → je copie en partant de la fin.
 * Je renvoie dst à la fin.
 */

#include "libft.h"

void	*ft_memmove(void *dst, const void *src, size_t n)
{
	unsigned char		*d;
	const unsigned char	*s;

	d = (unsigned char *)dst;
	s = (const unsigned char *)src;
	if (d < s)
		while (n--)
			*d++ = *s++;
	else if (d > s)
		while (n--)
			d[n] = s[n];
	return (dst);
}
