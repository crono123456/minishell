#ifndef SIGNAL_H
# define SIGNAL_H

# include <signal.h>
# include "../execution/execution.h"

int 	ft_signal_event(int signal, void (*handler) (int));
void	ft_main_handler(int sig);
void	ft_parenthesis_handler(int sig);

#endif