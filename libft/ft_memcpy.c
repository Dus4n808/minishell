/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 21:22:26 by marguima          #+#    #+#             */
/*   Updated: 2025/10/10 10:21:28 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
 * > Copie n octets de src vers dst (ne gère pas le chevauchement).
 * Je copie octet par octet et je renvoie dst à la fin.
 */

#include "libft.h"

void	*ft_memcpy(void *dst, const void *src, size_t n)
{
	unsigned char	*d;
	unsigned char	*s;

	if (!dst && !src)
		return (NULL);
	d = (unsigned char *)dst;
	s = (unsigned char *)src;
	while (n--)
		*d++ = *s++;
	return (dst);
}
