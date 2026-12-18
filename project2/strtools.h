
#ifndef STRTOOLS_H
#define STRTOOLS_H


const int MAX_WORD = 32;

char to_lower(char c);
void str_to_lower(char *dst, const char *src, int dst_size);
int  is_space(char c);
int  is_word_char(char c);
int  is_all_digits(const char *s);
int  is_valid_word(const char *s);
int  is_whole_word(const char *text, int start, int end);
void strip_newline(char *s);
int  append_text(char *dst, int dst_size, const char *src, int n);

#endif 
