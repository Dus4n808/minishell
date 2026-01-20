/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 20:42:17 by marguima          #+#    #+#             */
/*   Updated: 2025/09/28 17:28:40 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
 * Remplit une zone mémoire avec des '\0'.
 * Ici j’utilise ft_memset pour écrire des zéros sur n octets.
 */

#include "libft.h"

void	ft_bzero(void *s, size_t n)
{
	ft_memset(s, '\0', n);
}
