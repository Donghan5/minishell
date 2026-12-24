/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pzinurov <pzinurov@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/12 16:46:51 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:22:49 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/minishell_bonus.h"

static int	is_valid_identifier(char *key)
{
	int	i;

	if (!ft_isalpha(key[0]) && key[0] != '_')
		return (0);
	i = 1;
	while (key[i])
	{
		if (!ft_isalnum(key[i]) && key[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

/*
	arg is "NAME=value", or only "NAME", which keeps an existing value.
*/
static int	export_variable(char *arg, t_env *env)
{
	char	*key;
	int		status;

	key = get_key_from_env(arg);
	if (!key)
		return (FAIL);
	status = SUCCESS;
	if (!is_valid_identifier(key))
	{
		ft_putstr_fd("minishell: export: ", 2);
		ft_putstr_fd(arg, 2);
		ft_putstr_fd(": not a valid identifier\n", 2);
		status = FAIL;
	}
	else if (ft_strchr(arg, '=')
		|| find_key_index(env->environ, key) == NOT_FOUND)
		status = update_env_array(env, arg);
	free(key);
	return (status);
}

// without arguments, print every exported variable
void	export(t_glob_pipe *cmd, t_env *env)
{
	int	i;

	env->sts = SUCCESS;
	if (!cmd->args[1])
		return (print_export(env));
	i = 1;
	while (cmd->args[i])
	{
		if (export_variable(cmd->args[i], env) == FAIL)
			env->sts = FAIL;
		i++;
	}
}
