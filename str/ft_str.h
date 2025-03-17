#ifndef FT_STR_H
# define FT_STR_H

# include <stdlib.h>

size_t	ft_strlen(char *str, int c);
char	*ft_strchr(char *str, size_t size, int c);
int		ft_strcmp(char *s1, char *s2, size_t size);
void	ft_strfill(char	*str, int c, size_t size);
void	ft_strcpy(char *s1, char *s2, size_t size);
char	*ft_strdup(char *str, size_t size);
char	*ft_strjoin(char *s1, char *s2, size_t s1_size, size_t s2_size);
char	*ft_strstr(char *haystack, char *needle, size_t h_size, size_t n_size);
char	**ft_split(char *str, char target, char *addon);
void	ft_free(char **words);

#endif