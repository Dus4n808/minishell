/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_striteri.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/03 01:16:42 by marguima          #+#    #+#             */
/*   Updated: 2025/10/10 10:24:54 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
 * > Parcourt la chaîne s et applique la fonction f à chaque caractère.
 *
 * - Pour chaque caractère non nul de s, appelle f(index, &s[index]).
 * - Si s ou f est NULL, la fonction ne fait rien.
 * Ne retourne rien.
 */

#include "libft.h"

void	ft_striteri(char *s, void (*f)(unsigned int, char*))
{
	int	i;

	i = 0;
	if (!s || !f)
		return ;
	while (s[i])
	{
		f(i, &s[i]);
		i++;
	}
}
