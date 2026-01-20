/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bi_export.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 13:07:17 by marguima          #+#    #+#             */
/*   Updated: 2026/01/02 13:07:18 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Affiche toutes les variables d'environnement au format bash export.
 * Format: declare -x KEY="VALUE" ou declare -x KEY (si pas de valeur)
 *
 * @param env Pointeur vers la liste d'environnement
 */
void	print_export_list(t_env *env)
{
	t_env	*tmp;

	tmp = env;
	while (tmp)
	{
		if (tmp->value)
			printf("declare -x %s=\"%s\"\n", tmp->key, tmp->value);
		else
			printf("declare -x %s\n", tmp->key);
		tmp = tmp->next;
	}
}

/**
 * @brief Traite un seul argument de la commande `export` et crée ou met à jour
 * la variable d'environnement correspondante.
 *
 * Analyse l'argument au format "KEY=VALUE" ou "KEY", valide le nom de la
 * clé avec `syntax_ok`. Si la clé est valide, appelle `set_env_value` pour
 * ajouter ou mettre à jour la variable ; sinon affiche un message d'erreur
 * sur stderr et n'effectue pas la modification.
 *
 * @param env Double pointeur vers la tête de la liste d'environnement
 * @param arg Chaîne au format "KEY=VALUE" ou "KEY"
 */
void	export_one(t_env **env, char *arg)
{
	char	*equal_sign;
	char	*key;
	char	*value;

	equal_sign = ft_strchr(arg, '=');
	if (equal_sign)
	{
		key = ft_substr(arg, 0, equal_sign - arg);
		value = ft_strdup(equal_sign + 1);
	}
	else
	{
		key = ft_strdup(arg);
		value = ft_strdup("");
	}
	if (!syntax_ok(key))
	{
		ft_putstr_fd("export: `", 2);
		ft_putstr_fd(arg, 2);
		ft_putstr_fd("': not a valid identifier\n", 2);
	}
	else
		set_env_value(env, key, value);
	free(key);
	free(value);
}

/**
 * @brief crée ou modifie des variables d'environnement.
 * Sans argument : affiche toutes les variables au format declare -x.
 * Avec arguments : parse chaque argument au format KEY=VALUE ou KEY,
 * puis crée ou modifie la variable dans l'environnement.
 *
 * @param args Tableau d'arguments (args[0]="export", args[1+]=variables)
 * @param env Double pointeur vers la liste d'environnement
 * @return 0 = succès
 */
int	bi_export(char **args, t_env **env)
{
	int	i;

	i = 0;
	if (!args[1])
		return (print_export_list(*env), 0);
	while (args[++i])
		export_one(env, args[i]);
	return (0);
}
