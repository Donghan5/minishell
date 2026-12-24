/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pzinurov <pzinurov@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/12 16:47:06 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 01:58:39 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/minishell_bonus.h"

// to delete key in the environ value
// please sure of the double free
static void	remove_env_var(char *key, t_env *env)
{
	int		key_size;
	int		i;
	int		j;

	key_size = ft_strlen(key);
	i = 0;
	while (env->environ[i])
	{
		if (!ft_strncmp(env->environ[i], key, key_size)
			&& (env->environ[i][key_size] == '='
			|| env->environ[i][key_size] == '\0'))
		{
			free(env->environ[i]);
			env->environ[i] = NULL;
			j = i;
			while (env->environ[j + 1])
			{
				env->environ[j] = env->environ[j + 1];
				j++;
			}
			env->environ[j] = NULL;
			break ;
		}
		i++;
	}
}

// goal --> delete value
int	unset(t_glob_pipe *cmd, t_env *env)
{
	int	i;

	i = 1;
	while (cmd->args[i])
	{
		remove_env_var(cmd->args[i], env);
		i++;
	}
	return (SUCCESS);
}

// to check run cond and run func
void	unset_check(t_glob_pipe *cmd, t_env *env)
{
	env->sts = 0;
	if (unset(cmd, env) == FAIL)
		env->sts = 1;
}
