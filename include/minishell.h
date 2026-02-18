/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meevan-d <meevan-d@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 18:53:07 by meevan-d          #+#    #+#             */
/*   Updated: 2025/09/18 15:43:25 by meevan-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdarg.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <termios.h>
#include <errno.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <sys/wait.h>
#include <sys/ioctl.h>
#include "../libft/head/libft.h"
#include "struct.h"

extern volatile sig_atomic_t	g_signal;

// General functions
void	init_shell(t_data *shell, char **envp);
int		input_handler(t_data *shell, char *input);

// Create commands
int		fill_command_list(t_data *shell, char **tokens);
void	set_redir_type(t_redir *redirnode, char *token);
int		dequote_commands(t_list *cmds);

// Parsing utils
int		ft_isspace(char c);
int		ft_isquote(char c);
int		find_nextquote(int j, char *input);

// Tokenizer
char	**tokenizer(t_data *shell, char *input);
char	**split_quotations(char *input);
char	**split_words(t_data *shell, char *input);
char	**split_operator(t_data *shell, char **array);

//Expander
int		expander(t_data *shell, char **tokens);
int		expand_exitcode(int xstat, int *i, int *j, char *newtoken);
int		findendvarname(char *token, int i);
int		is_var_expandable(char c, char inquote);

// Env
t_env	*create_envnode(t_data *shell, char *env);
t_env	*find_env(char *var, t_env *head, int length);
t_env	*setup_env(t_data *shell, char **envp);
t_env	*ft_envlst_last(t_env *lst);
void	ft_envlst_addafter(t_env *target, t_env *node);
void	ft_envlstadd_back(t_env **lst, t_env *new);
void	ft_envlstadd_front(t_env **lst, t_env *new);
int		ft_envlstadd_sorted(t_env **list, t_env *node);

// Builtins
int		mini_echo(t_scmd cmds);
int		mini_exit(char **args, t_data *shell);
int		mini_cd(char **args, t_env **env, t_data *shell);
int		is_builtin(const char *str);
int		builtins_redirect(t_data *shell, t_scmd cmds);
int		mini_pwd(void);
int		mini_env(t_env **env, t_data *shell, char **args);
int		mini_export(char **args, t_data *shell);
int		mini_unset(char **args, t_env **env);
int		mini_history(t_data *shell);
void	add_to_history(t_data *shell, char *command);

// Builtins utils
char	*get_env_val(const char *name, t_env **env);
void	set_env_var(const char *name, const char *val, t_env **env);
size_t	ft_strcat(char *dst, const char *src);

// Execution utils
int		init_cmd_fds(t_list *cmd_list);

//Env exec utils
char	*get_env_val_from_list(char	*var_name, t_env *env);
char	**convert_env_to_array(t_env *env);
int		count_env_vars(t_env *env);
char	*create_env_string(char *var, char *value);
void	free_partial_array(char **array, int count);

//exec init utils
int		init_exec(t_data *shell);
void	cleanup_exec(t_data *shell);

//path utils
char	*build_full_path(char *dir, char *cmd);
char	*search_directories(char *cmd, char **paths);
char	*find_executable(char *cmd, t_env **env);
char	*build_path_strjoin(char const *str1, char const *str2);

// pipe utils
void	setup_pipe_child_fds(t_data *shell, int is_last_cmd);
int		init_pipes(t_data *shell);
void	close_all_pipes_parent(t_data *shell);
void	close_child_pipes_unused(t_data *shell, int index);

// process utils
void	execute_child_p(t_scmd *cmd, char *cmd_path, t_data *shell);
void	exec_pipe_child(t_data *shell, t_scmd *cmd);
int		wait_for_child(pid_t pid, char *cmd_path);
int		handle_fork_err(char *cmd_path);
int		wait_for_pipe_completion(t_data *shell, int last_cmd);
int		execute_pipeline_cmd(t_data *shell, t_scmd *cmd, int index);
int		execute_pipeline(t_list *cmd_list, t_data *shell);
int		wait_for_all(t_data *shell, int last_cmd);
int		handle_last_cmd(t_data *shell, pid_t pid, int status, int last_cmd);
void	cleanup_pipe_resources(t_data *shell);

//redirect utils
int		setup_redirects(t_data *shell, t_scmd *cmd, int flag);

//signals
void	setup_signals_interactive(void);
void	setup_signals_heredoc(void);
void	setup_signals_exec(void);
void	set_signal(int sig, void (*handler), int flags);
void	setup_signal_exec_parent(void);
void	setup_signal_pipe(void);

//heredoc
int		preproc_heredoc(t_list *cmd_list, t_data *shell);

// Error 
int		set_error_msg(t_data *shell, char *cmd, char *arg, t_err type);
int		fork_with_err_pipe_indexed(t_data *shell, int index);
int		fork_with_err_pipe(t_data *shell);
void	read_child_err(t_data *shell);
t_err	set_errtype(void);
int		init_error_fds(t_data *shell);
void	read_single_cmd_err(t_data *shell);
void	print_err_msg(t_data *shell);
void	syntax_error_message(t_shell_err xstat);

// Cleanup
void	cleanup_child_process(t_data *shell);
void	cleanup_scmd(void *content);
void	cleanup_shell(t_data *shell);
void	clean_and_exit(t_data *shell, char *cmd_path, int status);
void	exec_child_builtin(t_data *shell, t_scmd *cmd, char *path);
void	free_redir_node(void *content);
void	free_cmd_node(void *content);
void	free_array(char **array);
void	free_envlist(t_env *lst);
void	cleanup_cmd_fds(t_data *shell);
void	cleanup_pipe_fds(t_data *shell);
void	cleanup_error_fds(t_data *shell);
