/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 17:19:16 by marguima          #+#    #+#             */
/*   Updated: 2025/10/10 10:21:24 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
 * > Compare deux zones mémoire sur n octets.
 * Si tout est pareil je renvoie 0,
 * sinon je renvoie la différence du premier octet qui change.
 */

#include "libft.h"

int	ft_memcmp(const void *s1, const void *s2, size_t n)
{
	const unsigned char	*st1;
	const unsigned char	*st2;

	st1 = (const unsigned char *)s1;
	st2 = (const unsigned char *)s2;
	while (n--)
	{
		if (*st1 != *st2)
			return (*st1 - *st2);
		st1++;
		st2++;
	}
	return (0);
}
