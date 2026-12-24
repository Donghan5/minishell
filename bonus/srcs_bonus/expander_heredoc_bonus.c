/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_heredoc_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pzinurov <pzinurov@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 14:15:16 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:17:45 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell_bonus.h"

/*
	Inside a heredoc quotes are ordinary characters, only '$' is special.
*/
static int	expanded_len(char *line, t_env *env)
{
	int	idx;
	int	size;

	idx = -1;
	size = 0;
	while (line[++idx])
	{
		if (line[idx] == '$')
			idx += env_cnt(&line[idx], &size, env);
		else
			size++;
	}
	return (size);
}

char	*expander_heredoc(char *line, t_env *env)
{
	char	*expanded;
	char	*dest_end;
	int		idx;

	expanded = ft_calloc(expanded_len(line, env) + 1, sizeof(char));
	if (!expanded)
		return (NULL);
	idx = -1;
	dest_end = expanded;
	while (line[++idx])
	{
		if (line[idx] == '$')
			idx += env_copy_cnt(&line[idx], &dest_end, env);
		else
			*dest_end++ = line[idx];
	}
	return (expanded);
}
