/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_words.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meevan-d <meevan-d@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 20:43:37 by meevan-d          #+#    #+#             */
/*   Updated: 2025/08/12 14:34:46 by meevan-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_isspace(char c)
{
	if (c == ' ' || c == '\f' || c == '\r' || c == '\t' || c == '\v')
		return (1);
	return (0);
}

int	ft_isquote(char c)
{
	return (c == '\'' || c == '\"');
}

static int	count_words(char *input)
{
	int	count;
	int	i;
	int	inword;

	i = 0;
	inword = 0;
	count = 0;
	while (input[i])
	{
		if (ft_isspace(input[i]) && inword)
			inword = 0;
		else if (!inword && !ft_isspace(input[i]))
		{
			inword = 1;
			count++;
		}
		if (ft_isquote(input[i]))
			i = find_nextquote(i, input);
		if (i == -1)
			return (-1);
		i++;
	}
	return (count);
}

static char	*find_word(char *input, int *i)
{
	int		j;
	char	*word;

	while (input[*i] && ft_isspace(input[*i]))
		(*i)++;
	j = *i;
	while (input[j] && !ft_isspace(input[j]) && input[j] != '\n')
	{
		if (ft_isquote(input[j]))
			j = find_nextquote(j, input) + 1;
		else
			j++;
	}
	word = ft_substr(input, *i, j - *i);
	*i = j;
	return (word);
}

char	**split_words(t_data *shell, char *input)
{
	int		wordcount;
	char	**array;
	int		i;
	int		j;

	i = 0;
	j = 0;
	wordcount = count_words(input);
	if (wordcount == -1)
		return (shell->xstat = UNQUOTE, NULL);
	array = ft_calloc(wordcount + 1, sizeof(char *));
	if (!array)
		return (shell->xstat = NO_MEM, NULL);
	while (j < wordcount)
	{
		array[j] = find_word(input, &i);
		if (!array[j])
			return (shell->xstat = NO_MEM, free_array(array), NULL);
		j++;
	}
	return (array);
}
