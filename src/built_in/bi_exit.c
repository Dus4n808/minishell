/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bi_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dufama <dufama@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 13:06:49 by marguima          #+#    #+#             */
/*   Updated: 2026/01/06 15:11:55 by dufama           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Vérifie si une chaîne est un nombre valide (avec signe optionnel).
 *
 * @param str Chaîne à valider
 * @return true si c'est un nombre valide, false sinon
 */
bool	is_numeric(char *str)
{
	int	i;

	i = 0;
	if (!str || !str[0])
		return (false);
	if (str[i] == '+' || str[i] == '-')
		i++;
	if (!str[i])
		return (false);
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (false);
		i++;
	}
	return (true);
}

/**
 * @brief Built-in exit : termine le shell avec un code de sortie.
 * Sans argument : utilise le code de la dernière commande (status).
 * Avec un argument numérique : utilise cet argument comme code.
 * Avec un argument non numérique : erreur, termine avec code 2.
 * Avec plusieurs arguments : erreur, ne termine PAS.
 *
 * @param args Tableau d'arguments (args[0]="exit", args[1]=code optionnel)
 * @param env Double pointeur vers la liste d'environnement (pour libération)
 * @param status Code de sortie de la dernière commande exécutée
 * @return Code de sortie (mais n'est jamais utilisé car exit termine)
 */
int	bi_exit(char **args, t_env **env)
{
	int	exit_code;

	printf("exit\n");
	if (is_numeric(args[1]) && args[1] && args[2])
	{
		ft_putstr_fd("exit: too many arguments\n", 2);
		return (1);
	}
	if (!args[1])
		exit_code = (*env)->last_status;
	else if (!is_numeric(args[1]))
	{
		ft_putstr_fd("exit: ", 2);
		ft_putstr_fd(args[1], 2);
		ft_putstr_fd(": numeric argument required\n", 2);
		exit_code = 255;
	}
	else
		exit_code = ft_atoi(args[1]);
	free_env_list(*env);
	garbage_collector(NULL, NULL, 1);
	rl_clear_history();
	exit(exit_code);
}
