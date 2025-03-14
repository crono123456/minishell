#ifndef WILDCARD_H
# define WILDCARD_H

# include <dirent.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/stat.h>
# include <limits.h>

size_t	ft_strlen(char *str, int c);
char	*ft_strchr(char *str, size_t size, int c);
int		ft_strcmp(char *s1, char *s2, size_t size);
void	ft_strfill(char	*str, int c, size_t size);
void	ft_strcpy(char *s1, char *s2, size_t size);
char	*ft_strdup(char *str, size_t size);
char	*ft_strjoin(char *s1, char *s2, size_t s1_size, size_t s2_size);
char	*ft_strstr(char *haystack, char *needle, size_t h_size, size_t n_size);
char	*ft_mix(char *s1, char *s2);

char	*ft_get_check_name(char *name);
size_t	ft_getlastslash(char *pattern, size_t size);
size_t	ft_getfirstslash(char *pattern, size_t size);
int		ft_has_slasha(char *name, char *pattern,
			char **result, unsigned char isdir);
int		ft_has_slashb(char *name, char *pattern,
			char **result, unsigned char isdir);
int		ft_check_for_end(char *name, char *pattern, size_t p_size);
char	*ft_add_dir_end(char *name, char *pattern, size_t size);
int		ft_choose_visibilty(char *pattern);
int		ft_check_for_visibility(char *name,
			unsigned char isdir, int visibility);

int		ft_check_pattern(char *name[2],
			char *pattern, char **result, unsigned char isdir);

int		ft_get_wildcard(char *path, char *pattern, char **result);

#endif