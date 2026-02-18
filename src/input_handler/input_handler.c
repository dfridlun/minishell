/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_handler.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meevan-d <meevan-d@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 19:28:59 by meevan-d          #+#    #+#             */
/*   Updated: 2025/08/12 15:42:39 by meevan-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**tokenizer(t_data *shell, char *input)
{
	char	**words;
	char	**tokens;

	words = split_words(shell, input);
	if (!words)
		return (NULL);
	tokens = split_operator(shell, words);
	free_array(words);
	if (!tokens)
		return (NULL);
	return (tokens);
}

int	input_handler(t_data *shell, char *input)
{
	char	**tokens;

	tokens = tokenizer(shell, input);
	if (!tokens)
		return (0);
	if (!expander(shell, tokens))
		return (free_array(tokens), 0);
	if (!fill_command_list(shell, tokens))
		return (free_array(tokens), 0);
	if (!dequote_commands(shell->cmds))
		return (shell->xstat = NO_MEM, free_array(tokens), 0);
	free_array(tokens);
	return (1);
}
