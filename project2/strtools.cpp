/*
 * strtools.cpp
 * COMP 205 - Project 2: Command-Line Text Analysis Tool (textstat)
 *
 * Definitions of the string helpers declared in strtools.h.
 */
#include <cstring>
#include "strtools.h"

/*
 * to_lower - converts one ASCII uppercase letter to lowercase
 *            (written by hand instead of using tolower from <cctype>).
 * Parameters: c - any character
 * Returns   : the lowercase letter if c is 'A'..'Z', otherwise c unchanged
 */
char to_lower(char c)
{
    if (c >= 'A' && c <= 'Z')
        return (char)(c - 'A' + 'a');
    return c;
}

/*
 * str_to_lower - copies src into dst while converting it to lowercase.
 *                At most dst_size - 1 characters are copied, so dst can
 *                never overflow; dst is always '\0'-terminated.
 * Parameters: dst      - destination array
 *             src      - source string
 *             dst_size - size of dst in bytes
 * Returns   : nothing
 */
void str_to_lower(char *dst, const char *src, int dst_size)
{
    int i;

    if (dst_size <= 0)
        return;
    for (i = 0; src[i] != '\0' && i < dst_size - 1; i++)
        dst[i] = to_lower(src[i]);
    dst[i] = '\0';
}

/*
 * is_space - checks for a white-space character (same set as isspace:
 *            space, tab, newline, carriage return, vertical tab, form feed).
 * Parameters: c - any character
 * Returns   : 1 if c is white space, 0 otherwise
 */
int is_space(char c)
{
    return (c == ' ' || c == '\t' || c == '\n' ||
            c == '\r' || c == '\v' || c == '\f') ? 1 : 0;
}

/*
 * is_word_char - checks whether c can be part of a word: an ASCII letter,
 *                a digit, or a byte >= 128 (part of a UTF-8 letter such as
 *                'ç' or 'ş', so Turkish words are not split apart).
 * Parameters: c - any character
 * Returns   : 1 if c belongs to a word, 0 if it is a separator
 */
int is_word_char(char c)
{
    unsigned char u = (unsigned char)c;

    return ((u >= 'a' && u <= 'z') || (u >= 'A' && u <= 'Z') ||
            (u >= '0' && u <= '9') || u >= 128) ? 1 : 0;
}

/*
 * is_all_digits - checks that a string is non-empty and contains only
 *                 the digits 0-9 (used before calling atoi).
 * Parameters: s - the string to check
 * Returns   : 1 if s is a non-empty string of digits, 0 otherwise
 */
int is_all_digits(const char *s)
{
    int i;

    if (s[0] == '\0')
        return 0;
    for (i = 0; s[i] != '\0'; i++) {
        if (s[i] < '0' || s[i] > '9')
            return 0;
    }
    return 1;
}

/*
 * is_valid_word - checks that a command-line word is 1..31 characters long
 *                 and contains only word characters (no spaces/punctuation).
 * Parameters: s - the string to check
 * Returns   : 1 if s is a valid word, 0 otherwise
 */
int is_valid_word(const char *s)
{
    int len = (int)strlen(s);
    int i;

    if (len < 1 || len > MAX_WORD - 1)
        return 0;
    for (i = 0; i < len; i++) {
        if (!is_word_char(s[i]))
            return 0;
    }
    return 1;
}

/*
 * is_whole_word - checks that text[start..end-1] is a whole word, i.e. the
 *                 character before it and the character after it are not
 *                 word characters (so "the" does not match inside "other").
 * Parameters: text  - the line being searched
 *             start - index of the first character of the match
 *             end   - index just after the match (may point to '\0')
 * Returns   : 1 if the match is a whole word, 0 otherwise
 */
int is_whole_word(const char *text, int start, int end)
{
    if (start > 0 && is_word_char(text[start - 1]))
        return 0;
    if (is_word_char(text[end]))
        return 0;
    return 1;
}

/*
 * strip_newline - removes the line ending read by fgets: the string is cut
 *                 at the first '\n' or '\r' found with strchr.
 * Parameters: s - the string to modify in place
 * Returns   : nothing
 */
void strip_newline(char *s)
{
    char *p;

    p = strchr(s, '\n');
    if (p != NULL)
        *p = '\0';
    p = strchr(s, '\r');
    if (p != NULL)
        *p = '\0';
}

/*
 * append_text - appends the first n characters of src to dst, but only if
 *               they fit: this is a bounds-checked strncat.
 * Parameters: dst      - '\0'-terminated destination array
 *             dst_size - size of dst in bytes
 *             src      - characters to append
 *             n        - how many characters of src to append
 * Returns   : 1 if the text was appended, 0 if there was not enough room
 *             (dst is left unchanged in that case)
 */
int append_text(char *dst, int dst_size, const char *src, int n)
{
    int used = (int)strlen(dst);

    if (n < 0 || used + n >= dst_size)   /* n chars + '\0' must fit */
        return 0;
    strncat(dst, src, (size_t)n);
    return 1;
}
