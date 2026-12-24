/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pre_parsing_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pzinurov <pzinurov@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/18 18:52:46 by pzinurov          #+#    #+#             */
/*   Updated: 2026/12/24 13:22:49 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes_bonus/minishell_bonus.h"

static int	is_literal(char *str)
{
	int	i;
	int	quote;

	i = 0;
	quote = 0;
	while (str[i] != '\0')
	{
		if (!quote && is_quote(str[i]))
			quote = str[i];
		else if (quote && is_quote(str[i]) == quote)
			return (1);
		i++;
	}
	return (0);
}

static int	count_tokens(char **tokens)
{
	int	i;

	i = 0;
	while (tokens[i])
		i++;
	return (i);
}

/*
	Removes quotes without expanding '$', as needed for a heredoc delimiter.
*/
static char	*strip_quotes(char *word)
{
	char	*stripped;
	int		quote;
	int		i;
	int		j;

	stripped = ft_strdup(word);
	if (!stripped)
		return (NULL);
	quote = 0;
	i = -1;
	j = 0;
	while (word[++i])
	{
		if (!quote && is_quote(word[i]))
			quote = word[i];
		else if (quote && word[i] == quote)
			quote = 0;
		else
			stripped[j++] = word[i];
	}
	stripped[j] = '\0';
	return (stripped);
}

static char	**new_token(char *word, int is_delimiter, t_env *env)
{
	char	**token;

	token = ft_calloc(2, sizeof(char *));
	if (!token)
		return (NULL);
	if (is_delimiter)
		token[0] = strip_quotes(word);
	else
		token[0] = expander(word, env);
	token[1] = malloc(1);
	if (!token[0] || !token[1])
		return (free(token[0]), free(token[1]), free(token), NULL);
	*token[1] = is_literal(word);
	return (token);
}

/*
	Returns char ***tokens, which is structured as:

	tokens[i]	 - double array of two strings;
	tokens[i][0] - content of a token (string);
	tokens[i][1] - string with one character, indicating complete quoting,
		tokens[i][1][0]	== 1	if tokens[i][0] was quoted before expansion,
		tokens[i][1][0] == 0	otherwise.
*/
char	***pre_parsing(char *line, t_env *env)
{
	char	***tokens;
	char	**words;
	int		i;
	int		is_delimiter;

	words = tokenizer(line);
	if (!words)
		return (env->sts = 2, NULL);
	if (!words[0])
		return (free(words), NULL);
	tokens = ft_calloc(count_tokens(words) + 1, sizeof(char **));
	if (!tokens)
		return (handle_errors_tokens(words, NULL, "malloc"), NULL);
	i = 0;
	while (words[i])
	{
		is_delimiter = (i > 0 && !ft_strncmp(words[i - 1], "<<", 3));
		tokens[i] = new_token(words[i], is_delimiter, env);
		if (!tokens[i])
			return (handle_errors_tokens(words, tokens, "malloc"), NULL);
		i++;
	}
	return (free_doub_array(words), tokens);
}
