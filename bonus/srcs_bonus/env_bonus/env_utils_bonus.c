/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pzinurov <pzinurov@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/10 22:29:47 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:17:45 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/minishell_bonus.h"

// In key=value return the length of the value
// size is the size of the key(str)
int	size_env_value(char *str, int size, char **envp)
{
	int	idx;

	idx = -1;
	while (envp[++idx])
	{
		if (!ft_strncmp(&str[1], envp[idx], size) && envp[idx][size] == '=')
			return (ft_strlen(envp[idx] + size + 1));
	}
	return (0);
}

// calculate key=value key
// at the last idx is pointer after parameter so -1
int	size_env_key(char *str)
{
	int	idx;

	idx = 0;
	if (ft_isdigit(str[1]))
		return (1);
	while (str[++idx])
	{
		if (!(ft_isalnum(str[idx]) || str[idx] == '_'))
			return (idx - 1);
	}
	return (idx - 1);
}

// a '$' only starts an expansion before '?' or a variable name
int	is_expandable(char next)
{
	return (next == '?' || next == '_' || ft_isalnum(next));
}

// add the expanded length of the parameter at str to size
// return how many characters follow the '$' in its name
int	env_cnt(char *str, int *size, t_env *env)
{
	int		idx;
	char	*status;

	if (str[1] == '?')
	{
		status = ft_itoa(env->sts);
		*size += ft_strlen(status);
		free(status);
		return (1);
	}
	if (!is_expandable(str[1]))
		return (*size += 1, 0);
	idx = size_env_key(str);
	*size += size_env_value(str, idx, env->environ);
	return (idx);
}

// length of the expanded string, it must follow the same steps as copy_strings
int	get_env_parse_len(char *str, t_env *env)
{
	int	idx;
	int	size;

	idx = -1;
	size = 0;
	while (str[++idx])
	{
		if (str[idx] == '\'' && check_unclosed_quote(&str[idx], '\''))
			idx += single_quote_cnt(&str[idx], &size);
		else if (str[idx] == '\"' && check_unclosed_quote(&str[idx], '\"'))
			idx += double_quote_cnt(&str[idx], &size, env);
		else if (str[idx] == '$' && is_quote(str[idx + 1]))
			continue ;
		else if (str[idx] == '$')
			idx += env_cnt(&str[idx], &size, env);
		else
			size++;
	}
	return (size);
}
