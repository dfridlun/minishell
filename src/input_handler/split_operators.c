/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_operators.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meevan-d <meevan-d@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 00:20:19 by meevan-d          #+#    #+#             */
/*   Updated: 2025/08/12 14:33:45 by meevan-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	ft_isvalidoperator(char *word, int i)
{
	int		j;
	char	operator;

	j = 0;
	operator = word[i];
	while (word[i + j] && ft_strchr("<|>", word[i + j]) && j < 4)
	{
		if (word[i + j] == '|' && ft_strchr("<|>", word[i + j + 1])
			&& word[i + j + 1] != '\0')
			return (-1);
		else if (word[i + j] != operator)
			return (-1);
		j++;
	}
	if (j > 2)
		return (-1);
	return (i + j - 1);
}

static int	find_newlength(char *word)
{
	int	i;
	int	count;
	int	inword;

	count = 0;
	i = -1;
	inword = 0;
	while (word[++i])
	{
		if (ft_strchr("<|>", word[i]))
		{
			i = ft_isvalidoperator(word, i);
			if (i == -1)
				return (-1);
			count++;
			inword = 0;
		}
		else if (!inword)
		{
			count++;
			inword = 1;
		}
		i = find_nextquote(i, word);
	}
	return (count);
}

static int	find_newtokenlength(char *token, int i)
{
	int	length;

	length = 0;
	while (token[i + length] && !ft_strchr("<|>", token[i + length]))
	{
		if (token[i + length] == '\"' || token[i + length] == '\'')
			length = find_nextquote(i + length, token) - i;
		length++;
	}
	return (length);
}

static int	split_token(char **tokens, char *word, int *i)
{
	int	j;
	int	length;

	j = 0;
	while (word[j])
	{
		if (ft_strchr("<|>", word[j]) && ft_strchr("<|>", word[j + 1])
			&& word[j + 1] != '\0')
			length = 2;
		else if (ft_strchr("<|>", word[j]))
			length = 1;
		else
			length = find_newtokenlength(word, j);
		tokens[*i] = ft_substr(word, j, length);
		if (!tokens[*i])
			return (0);
		(*i)++;
		j += length;
	}
	return (1);
}

char	**split_operator(t_data *shell, char **array)
{
	char	**tokens;
	int		new_length;
	int		i;
	int		j;

	i = -1;
	j = 0;
	new_length = 0;
	while (array[++i])
	{
		if (find_newlength(array[i]) == -1)
			return (shell->xstat = INV_OPERATOR, NULL);
		new_length += find_newlength(array[i]);
	}
	tokens = ft_calloc(new_length + 1, sizeof(char *));
	if (!tokens)
		return (shell->xstat = NO_MEM, NULL);
	i = -1;
	while (array[++i])
	{
		if (!split_token(tokens, array[i], &j))
			return (shell->xstat = NO_MEM, free_array(tokens), NULL);
	}
	return (tokens);
}
