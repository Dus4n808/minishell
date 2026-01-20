/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expension_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 13:10:04 by marguima          #+#    #+#             */
/*   Updated: 2026/01/02 13:10:50 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Fonction qui sers a trouver un dollar dans la value d'un token word.
 * 
 * @param value La value du token
 * @return true Dollar trouvé
 * @return false Aucun dollar trouvé
 */
bool	find_dollar(char *value)
{
	char	*dollar_sign;

	dollar_sign = ft_strchr(value, '$');
	if (dollar_sign != NULL)
		return (true);
	return (false);
}

/**
 * @brief Fonction utilisée pour trouver et stocker le nom complet de la variable
 * dans la value du TOKEN.
 * La fonction va analyser str, jusqu'à trouver la fin du nom de la variable.
 * La fin est quand il tombe sur un whitespace, un char non alpha numérique
 * (excepté "_" qui est autorisé dans la syntaxe des variables) ou '\0'.
 * 
 * 
 * @param str On lui passe exp->dollar + 1 ( $[(V)][A][R] )
 * @return char* Le nom de la variable.
 */
char	*get_var(char *str)
{
	int		i;
	char	*var;

	i = 0;
	var = malloc(sizeof(char) * (ft_strlen(str) + 1));
	while (str[i] && !is_whitespace(str[i]) && (ft_isalnum(str[i])
			|| str[i] == '_'))
	{
		var[i] = str[i];
		i++;
	}
	var[i] = '\0';
	return (var);
}

/**
 * @brief Initialise la structure avec les informations nécéssaires.
 * exp->dollar: On cherche le dollar dans la value du token avec strchr.
 * exp->key: On appelle la fonction get_var pour avoir le nom de la variable.
 * exp->key_len: Taille de la key, pour strdup la suite de la string dans after
 * exp->before: Début de la string jusqu'au exp->dollar.
 * exp->after: Duplication de tout ce qui est après la KEY. ($VAR[(e)][x])
 * exp->var_value: La value de la variable qu'on cherche. NULL pour commencer.
 * 
 * @param exp La structure expension.
 * @param value La value du token.
 */
void	init_exp(t_expension *exp, char *value)
{
	exp->dollar = ft_strchr(value, '$');
	exp->key = get_var(exp->dollar + 1);
	exp->key_len = ft_strlen(exp->key);
	exp->before = ft_substr(value, 0, exp->dollar - value);
	exp->after = ft_strdup(exp->dollar + 1 + exp->key_len);
	exp->var_value = NULL;
}

/**
 * @brief Fonction pour la liberation des valeurs allouées dans la structure.
 * 
 * @param exp La structure expension.
 */
void	free_exp(t_expension *exp)
{
	if (exp->key)
		free (exp->key);
	if (exp->before)
		free (exp->before);
	if (exp->after)
		free (exp->after);
}

/**
 * @brief Cette fonction est la fonction cerveau de l'expension. C'est elle qui
 * sers a remplacer un $USER par "root". Gere aussi le cas ou on veut print la
 * derniere sortie d'erreur, on verifie si apres exp.dollar il y a un '?'
 * Si oui : Le var_value deviens exit_status. On va ensuite join ce qu'il y avait
 * avant avec la nouvelle value et free exp.var_value car ITOA alloue.
 * 
 * Si c'est une autre variable, on utilise get_env_value disponible dans le
 * dossier src/env/create_env_list.c - Elle va trouver la value d'une variable
 * en recherchant le nom de la key. Cette value deviendra notre exp.var_value.
 * 
 * Si pas de KEY correspondante le var value doit être retourné VIDE.
 * 
 * Temp va join le début de la string avec notre variable expend.
 * Result va join temp (donc le début et notre variable ensemble) avec la fin.
 * 
 * On free tout et on retourne result.
 * 
 * @param token Structure de token, pour avoir la value.
 * @param env Environnement.
 * @param exit_status Exit status.
 * @return char* La phrase complète avec la variable expended.
 */
char	*replace_value(t_token *token, t_env *env, int exit_status)
{
	t_expension	exp;
	char		*temp;
	char		*result;

	init_exp(&exp, token->value);
	if (exp.dollar[1] == '?')
	{
		exp.var_value = ft_itoa(exit_status);
		temp = ft_strjoin(exp.before, exp.var_value);
		result = ft_strjoin(temp, exp.after + 1);
		free (exp.var_value);
		free (temp);
	}
	else
	{
		exp.var_value = get_env_value(env, exp.key);
		if (!exp.var_value)
			exp.var_value = "";
		temp = ft_strjoin(exp.before, exp.var_value);
		result = ft_strjoin(temp, exp.after);
		free(temp);
	}
	free_exp(&exp);
	return (result);
}
