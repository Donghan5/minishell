/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset_utils_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pzinurov <pzinurov@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/16 11:33:38 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:22:49 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/minishell_bonus.h"

// get key and return the length of the key
int	getenv_key(char *src, char **key)
{
	int	key_len;

	key_len = size_env_key(src);
	*key = ft_substr(src, 1, key_len);
	return (key_len);
}

// to get the value
char	*getenv_value(char *key, char **envp)
{
	int		key_size;
	int		i;

	i = 0;
	key_size = ft_strlen(key);
	while (envp[i])
	{
		if (!ft_strncmp(envp[i], key, key_size) && envp[i][key_size] == '=')
			return (envp[i] + key_size + 1);
		i++;
	}
	return (NULL);
}

// to search the key(name)
char	*get_key_from_env(char *env_str)
{
	int		key_size;
	char	*key;

	key_size = 0;
	while (env_str[key_size] && env_str[key_size] != '=')
		key_size++;
	key = ft_substr(env_str, 0, key_size);
	return (key);
}
