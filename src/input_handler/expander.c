/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meevan-d <meevan-d@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 17:12:08 by meevan-d          #+#    #+#             */
/*   Updated: 2025/08/12 16:06:11 by meevan-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	calc_lengthdif(t_data *shell, int *j, int *lengthdiff, char *token)
{
	int		i;
	t_env	*temp;

	i = 0;
	if (token[i + 1] == '?')
		*lengthdiff += 1 + (shell->xstat >= 10) + (shell->xstat >= 100);
	*j = i;
	i = findendvarname(token, i);
	temp = find_env(&token[*j + 1], shell->env, i - *j);
	if (!temp || !temp->value || !temp->value[0])
		*lengthdiff += *j - i - 1;
	else
		*lengthdiff += *j - i + 1 + ft_strlen(temp->value);
	return (i);
}

int	find_expandedtokenlength(char *token, int *j, t_data *shell)
{
	int		i;
	int		lengthdiff;
	char	inquote;

	inquote = 0;
	i = -1;
	lengthdiff = 0;
	while (token[++i])
	{
		if (token[i] == '\"' && !inquote)
			inquote = token[i];
		else if (token[i] == inquote)
			inquote = 0;
		if (token[i] == '\'' && !inquote)
			i = find_nextquote(i, token);
		else if (token[i] == '$' && is_var_expandable(token[i + 1], inquote))
			i += calc_lengthdif(shell, j, &lengthdiff, &token[i]);
	}
	return (i + lengthdiff);
}

int	expand_variable(t_data *shell, int *j, char *newtoken, char *token)
{
	int		i;
	int		n;
	t_env	*temp;

	i = 0;
	if (token[i + 1] == '?')
	{
		if (!expand_exitcode(shell->xstat, &i, j, newtoken))
			return (*j = -1, 0);
	}
	else
	{
		temp = find_env(&token[i + 1], shell->env, findendvarname(token, i));
		i = findendvarname(token, i);
		n = -1;
		if (temp && temp->value && temp->value[0])
		{
			newtoken[(*j)++] = '\"';
			while (temp->value[++n])
				newtoken[(*j)++] = temp->value[n];
			newtoken[(*j)++] = '\"';
		}
	}
	return (i);
}

char	*fill_newtoken(char *token, char *newtoken, t_data *shell)
{
	int		i;
	int		j;
	char	inquote;

	i = -1;
	inquote = 0;
	j = 0;
	while (token[++i])
	{
		if (ft_isquote(token[i]) && !inquote)
			inquote = token[i];
		else if (token[i] == inquote)
			inquote = 0;
		if (token[i] == '$' && is_var_expandable(token[i + 1], inquote))
			i += expand_variable(shell, &j, newtoken, &token[i]);
		else
			newtoken[j++] = token[i];
		if (j == -1)
			return (free(token), free(newtoken), NULL);
	}
	free(token);
	return (newtoken);
}

int	expander(t_data *shell, char **tokens)
{
	int		i;
	int		j;
	int		newlength;
	char	*newtoken;

	i = -1;
	while (tokens[++i])
	{
		j = -1;
		newlength = find_expandedtokenlength(tokens[i], &j, shell);
		if (ft_strcmp(tokens[i], "<<") == 0 && tokens[i + 1])
			i++;
		else if (j != -1)
		{
			newtoken = ft_calloc(newlength + 1, sizeof(char));
			if (!newtoken)
				return (shell->xstat = NO_MEM, 0);
			tokens[i] = fill_newtoken(tokens[i], newtoken, shell);
			if (!tokens[i])
				return (shell->xstat = NO_MEM, 0);
		}
	}
	return (1);
}
