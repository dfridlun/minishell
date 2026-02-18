/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bi_history.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfridlun <dfridlun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 19:22:33 by dfridlun          #+#    #+#             */
/*   Updated: 2025/08/10 22:46:09 by dfridlun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	add_to_history(t_data *shell, char *command)
{
	t_list	*new_node;
	char	*cmd_copy;

	if (!command || !*command)
		return ;
	add_history(command);
	cmd_copy = ft_strdup(command);
	if (!cmd_copy)
		return ;
	new_node = ft_lstnew(cmd_copy);
	if (!new_node)
	{
		free(cmd_copy);
		return ;
	}
	ft_lstadd_back(&shell->history, new_node);
}

int	mini_history(t_data *shell)
{
	t_list	*current;
	int		i;

	if (!shell || !shell->history)
		return (0);
	current = shell->history;
	i = 1;
	while (current)
	{
		ft_putnbr_fd(i, STDOUT_FILENO);
		ft_putstr_fd("  ", STDOUT_FILENO);
		ft_putstr_fd((char *)current->content, STDOUT_FILENO);
		ft_putchar_fd('\n', STDOUT_FILENO);
		current = current->next;
		i++;
	}
	return (1);
}

void	free_history_node(void *content)
{
	if (content)
		free(content);
}
