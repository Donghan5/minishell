/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_bonus.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pzinurov <pzinurov@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/29 15:39:51 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:22:49 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/minishell_bonus.h"

/*
	Names exported without a value are not part of the environment.
*/
void	ft_env(t_env *env)
{
	int	i;

	sort_env_array(env->environ);
	i = 0;
	while (env->environ[i])
	{
		if (ft_strchr(env->environ[i], '='))
			ft_putendl_fd(env->environ[i], STDOUT_FILENO);
		i++;
	}
}

/*
	Print the error message for the unexpected option and arguments
*/
void	check_env(t_env *env, char **cmds)
{
	if (cmds[1] != NULL)
	{
		ft_putendl_fd("minishell: env: don't take option and arguments", 2);
		return ;
	}
	ft_env(env);
}
