/*
 * textstat.cpp
 * COMP 205 - Project 2: Command-Line Text Analysis Tool (textstat)
 *
 * Definitions of the functions declared in textstat.h. Every command reads
 * the file line by line with fgets and works only on char arrays.
 */
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "textstat.h"

/* ======================================================================
 * Command line
 * ====================================================================== */

/*
 * print_usage - prints how to use the program (to stderr, since it is
 *               shown when the arguments are wrong).
 * Parameters: program - argv[0], the name the program was started with
 * Returns   : nothing
 */
void print_usage(const char *program)
{
    fprintf(stderr, "Usage: %s <file> <option>\n", program);
    fprintf(stderr, "Options:\n");
    fprintf(stderr, "  -c              character, word and line counts\n");
    fprintf(stderr, "  -f <word>       lines containing the word, with line numbers\n");
    fprintf(stderr, "  -t <N>          the N most frequent words (N = %d..%d)\n", MIN_TOP, MAX_TOP);
    fprintf(stderr, "  -r <old> <new>  replace a word and print the text\n");
    fprintf(stderr, "  -h              letter frequency histogram\n");
}

/*
 * check_arguments - checks argc/argv: the option must be known and must have
 *                   the right number of arguments; words must be valid and
 *                   the number for -t is converted with atoi and must be in
 *                   1..50. An error message is printed for each problem.
 * Parameters: argc, argv - the arguments of main
 *             top_n      - receives N when the option is -t
 * Returns   : the option letter ('c', 'f', 't', 'r' or 'h'),
 *             or 0 if the arguments are wrong
 */
int check_arguments(int argc, char *argv[], int *top_n)
{
    const char *option;
    int n;

    if (argc < 3)
        return 0;
    option = argv[2];

    if (strcmp(option, "-c") == 0 || strcmp(option, "-h") == 0) {
        if (argc != 3)
            return 0;
        return option[1];
    }

    if (strcmp(option, "-f") == 0) {
        if (argc != 4)
            return 0;
        if (!is_valid_word(argv[3])) {
            fprintf(stderr, "Error: the word must be 1-%d letters/digits, "
                            "without spaces or punctuation.\n", MAX_WORD - 1);
            return 0;
        }
        return 'f';
    }

    if (strcmp(option, "-t") == 0) {
        if (argc != 4)
            return 0;
        n = is_all_digits(argv[3]) ? atoi(argv[3]) : 0;
        if (n < MIN_TOP || n > MAX_TOP) {
            fprintf(stderr, "Error: N must be a number between %d and %d.\n", MIN_TOP, MAX_TOP);
            return 0;
        }
        *top_n = n;
        return 't';
    }

    if (strcmp(option, "-r") == 0) {
        if (argc != 5)
            return 0;
        if (!is_valid_word(argv[3])) {
            fprintf(stderr, "Error: the old word must be 1-%d letters/digits, "
                            "without spaces or punctuation.\n", MAX_WORD - 1);
            return 0;
        }
        if (strlen(argv[4]) > (size_t)(MAX_WORD - 1)) {
            fprintf(stderr, "Error: the new word can be at most %d characters.\n", MAX_WORD - 1);
            return 0;
        }
        return 'r';
    }

    fprintf(stderr, "Error: unknown option '%s'.\n", option);
    return 0;
}

/* ======================================================================
 * -c : character, word and line counts
 * ====================================================================== */

/*
 * count_stats - counts lines, words and characters like the Unix wc command:
 *               a word is a run of non-white-space characters and every
 *               byte read is a character. A last line without '\n' is
 *               still counted as a line.
 * Parameters: fp - file opened for reading
 * Returns   : 0 on success, 1 on a read error
 */
int count_stats(FILE *fp)
{
    char line[MAX_LINE];
    long lines = 0, words = 0, chars = 0;
    int in_word = 0;         /* kept between fgets calls, so long lines work too */
    char last = '\n';
    int len, i;

    while (fgets(line, MAX_LINE, fp) != NULL) {
        len = (int)strlen(line);
        chars += len;
        for (i = 0; i < len; i++) {
            if (line[i] == '\n')
                lines++;
            if (is_space(line[i])) {
                in_word = 0;
            } else if (!in_word) {
                in_word = 1;
                words++;
            }
        }
        if (len > 0)
            last = line[len - 1];
    }
    if (ferror(fp)) {
        fprintf(stderr, "Error: the file could not be read.\n");
        return 1;
    }
    if (chars > 0 && last != '\n')
        lines++;

    printf("Lines: %ld Words: %ld Characters: %ld\n", lines, words, chars);
    return 0;
}

/* ======================================================================
 * -f : lines containing a word
 * ====================================================================== */

/*
 * find_word_lines - prints every line that contains the word (whole word,
 *                   case-insensitive) with its line number and the column
 *                   of each occurrence. Matches are found with strstr on a
 *                   lowercase copy of the line; the column is the pointer
 *                   returned by strstr minus the start of the line, plus 1.
 * Parameters: fp   - file opened for reading
 *             word - the word to look for
 * Returns   : 0 on success, 1 on a read error
 */
int find_word_lines(FILE *fp, const char *word)
{
    char line[MAX_LINE];
    char lower[MAX_LINE];
    char key[MAX_WORD];
    char cols[COLS_SIZE];
    char number[16];
    const char *p;
    int key_len, len, pos, hits, cols_full;
    int line_no = 0, at_line_start = 1, warned = 0;
    int offset = 0;              /* columns already read from the current line */
    int matching_lines = 0, total_hits = 0, last_counted_line = 0;

    str_to_lower(key, word, MAX_WORD);
    key_len = (int)strlen(key);

    while (fgets(line, MAX_LINE, fp) != NULL) {
        if (at_line_start) {
            line_no++;
            offset = 0;
        }
        len = (int)strlen(line);
        at_line_start = (len > 0 && line[len - 1] == '\n');
        if (!at_line_start && len == MAX_LINE - 1 && !warned) {
            fprintf(stderr, "Warning: line %d is longer than %d characters; "
                            "it is searched and printed in parts.\n", line_no, MAX_LINE - 1);
            warned = 1;
        }

        strip_newline(line);
        str_to_lower(lower, line, MAX_LINE);

        hits = 0;
        cols_full = 0;
        cols[0] = '\0';
        p = strstr(lower, key);
        while (p != NULL) {
            pos = (int)(p - lower);          /* index = pointer difference */
            if (is_whole_word(lower, pos, pos + key_len)) {
                sprintf(number, "%s%d", (hits == 0) ? "" : ", ", offset + pos + 1);
                if (!cols_full && !append_text(cols, COLS_SIZE, number, (int)strlen(number))) {
                    append_text(cols, COLS_SIZE, ", ...", 5);
                    cols_full = 1;
                }
                hits++;
            }
            p = strstr(p + 1, key);
        }

        if (hits > 0) {
            if (line_no != last_counted_line) {   /* a long line is counted once */
                matching_lines++;
                last_counted_line = line_no;
            }
            total_hits += hits;
            printf("Line %d (col %s): %s\n", line_no, cols, line);
        }
        if (!at_line_start)
            offset += len;               /* the next piece continues this line */
    }
    if (ferror(fp)) {
        fprintf(stderr, "Error: the file could not be read.\n");
        return 1;
    }

    if (total_hits == 0)
        printf("\"%s\" was not found.\n", word);
    else
        printf("\n\"%s\" found %d time(s) on %d line(s).\n", word, total_hits, matching_lines);
    return 0;
}

/* ======================================================================
 * -t : most frequent words
 * ====================================================================== */

/*
 * find_word - linear search for a word in the word table.
 * Parameters: words   - the table (lowercase words)
 *             n_words - number of words in use
 *             word    - lowercase word to look for
 * Returns   : index of the word, or -1 if it is not in the table
 */
int find_word(char words[][MAX_WORD], int n_words, const char *word)
{
    int i;

    for (i = 0; i < n_words; i++) {
        if (strcmp(words[i], word) == 0)
            return i;
    }
    return -1;
}

/*
 * add_word - counts one occurrence of a word: increments its counter if
 *            it is already in the table, otherwise stores it as a new word.
 * Parameters: words   - the table of words
 *             counts  - parallel array of counters
 *             n_words - number of words in use (updated)
 *             word    - lowercase word, at most MAX_WORD - 1 characters
 * Returns   : 1 if the occurrence was counted,
 *             0 if it is a new word and the table is already full
 */
int add_word(char words[][MAX_WORD], int counts[], int *n_words, const char *word)
{
    int index = find_word(words, *n_words, word);

    if (index >= 0) {
        counts[index]++;
        return 1;
    }
    if (*n_words >= MAX_WORDS)
        return 0;

    strcpy(words[*n_words], word);    /* safe: word is shorter than MAX_WORD */
    counts[*n_words] = 1;
    (*n_words)++;
    return 1;
}

/*
 * flush_word - ends the word that is being collected (if any): terminates
 *              it with '\0', adds it to the table and resets it.
 * Parameters: words, counts, n_words - the word table
 *             current     - the word being collected
 *             current_len - its length (set back to 0)
 *             ignored     - incremented when the table is full
 * Returns   : nothing
 */
void flush_word(char words[][MAX_WORD], int counts[], int *n_words,
                char current[], int *current_len, int *ignored)
{
    if (*current_len == 0)
        return;
    current[*current_len] = '\0';
    if (!add_word(words, counts, n_words, current))
        (*ignored)++;
    *current_len = 0;
}

/*
 * comes_before - ordering rule of the -t list: higher count first; equal
 *                counts are ordered alphabetically with strcmp.
 * Parameters: count_a, word_a - first entry
 *             count_b, word_b - second entry
 * Returns   : 1 if entry a must be listed before entry b, 0 otherwise
 */
int comes_before(int count_a, const char *word_a, int count_b, const char *word_b)
{
    if (count_a != count_b)
        return (count_a > count_b) ? 1 : 0;
    return (strcmp(word_a, word_b) < 0) ? 1 : 0;
}

/*
 * sort_by_frequency - insertion sort on the parallel arrays: each word is
 *                     taken out (copied with strcpy), larger entries are
 *                     shifted one place to the right, and the word is put
 *                     into the gap. Words and counts always move together.
 * Parameters: words   - the table of words
 *             counts  - parallel array of counters
 *             n_words - number of words in use
 * Returns   : nothing
 */
void sort_by_frequency(char words[][MAX_WORD], int counts[], int n_words)
{
    char key_word[MAX_WORD];
    int key_count;
    int i, j;

    for (i = 1; i < n_words; i++) {
        strcpy(key_word, words[i]);
        key_count = counts[i];
        j = i - 1;
        while (j >= 0 && comes_before(key_count, key_word, counts[j], words[j])) {
            strcpy(words[j + 1], words[j]);
            counts[j + 1] = counts[j];
            j--;
        }
        strcpy(words[j + 1], key_word);
        counts[j + 1] = key_count;
    }
}

/*
 * top_words - splits the text into words (runs of letters/digits), counts
 *             them case-insensitively in words[1000][32] + counts[1000],
 *             sorts them and prints the N most frequent ones. Words longer
 *             than 31 characters are cut to 31. If the table fills up, a
 *             warning is printed instead of crashing.
 * Parameters: fp    - file opened for reading
 *             top_n - how many words to print (1..50)
 * Returns   : 0 on success, 1 on a read error
 */
int top_words(FILE *fp, int top_n)
{
    char words[MAX_WORDS][MAX_WORD];
    int counts[MAX_WORDS];
    char line[MAX_LINE];
    char current[MAX_WORD];
    int n_words = 0, current_len = 0, ignored = 0;
    int i, shown, width, len;

    while (fgets(line, MAX_LINE, fp) != NULL) {
        for (i = 0; line[i] != '\0'; i++) {
            if (is_word_char(line[i])) {
                if (current_len < MAX_WORD - 1)     /* bounds check: cut long words */
                    current[current_len++] = to_lower(line[i]);
            } else {
                flush_word(words, counts, &n_words, current, &current_len, &ignored);
            }
        }
    }
    flush_word(words, counts, &n_words, current, &current_len, &ignored);   /* last word */

    if (ferror(fp)) {
        fprintf(stderr, "Error: the file could not be read.\n");
        return 1;
    }
    if (n_words == 0) {
        printf("No words found.\n");
        return 0;
    }

    sort_by_frequency(words, counts, n_words);

    shown = (top_n < n_words) ? top_n : n_words;
    width = 0;
    for (i = 0; i < shown; i++) {
        len = (int)strlen(words[i]);
        if (len > width)
            width = len;
    }
    for (i = 0; i < shown; i++)
        printf("%2d. %-*s %d\n", i + 1, width, words[i], counts[i]);

    if (shown < top_n)
        printf("(the file has only %d distinct words)\n", n_words);
    fflush(stdout);
    if (ignored > 0)
        fprintf(stderr, "Warning: the word table is full (%d distinct words); "
                        "%d occurrence(s) of other words were not counted.\n",
                MAX_WORDS, ignored);
    return 0;
}

/* ======================================================================
 * -r : replace a word
 * ====================================================================== */

/*
 * append_or_flush - appends n characters of src to the output buffer; if
 *                   they do not fit, the buffer is printed and emptied
 *                   first. This way the buffer can never overflow.
 * Parameters: out      - output buffer ('\0'-terminated)
 *             out_size - size of out in bytes
 *             src      - characters to append
 *             n        - how many characters (n < out_size)
 * Returns   : nothing
 */
void append_or_flush(char *out, int out_size, const char *src, int n)
{
    if (!append_text(out, out_size, src, n)) {
        fputs(out, stdout);
        out[0] = '\0';
        append_text(out, out_size, src, n);
    }
}

/*
 * replace_word - prints the text with every whole-word, case-insensitive
 *                occurrence of old_word replaced by new_word. The rest of
 *                the text is printed unchanged. A summary goes to stderr,
 *                so "./textstat in.txt -r a b > out.txt" saves clean text.
 * Parameters: fp       - file opened for reading
 *             old_word - word to replace
 *             new_word - replacement text (at most 31 characters)
 * Returns   : 0 on success, 1 on a read error
 */
int replace_word(FILE *fp, const char *old_word, const char *new_word)
{
    char line[MAX_LINE];
    char lower[MAX_LINE];
    char key[MAX_WORD];
    char out[OUT_SIZE];
    const char *p;
    int key_len, new_len, pos, copied, replaced = 0;

    str_to_lower(key, old_word, MAX_WORD);
    key_len = (int)strlen(key);
    new_len = (int)strlen(new_word);

    while (fgets(line, MAX_LINE, fp) != NULL) {
        str_to_lower(lower, line, MAX_LINE);
        out[0] = '\0';
        copied = 0;                       /* characters of line already handled */

        p = strstr(lower, key);
        while (p != NULL) {
            pos = (int)(p - lower);
            if (is_whole_word(lower, pos, pos + key_len)) {
                append_or_flush(out, OUT_SIZE, line + copied, pos - copied);  /* text before */
                append_or_flush(out, OUT_SIZE, new_word, new_len);            /* replacement */
                copied = pos + key_len;
                replaced++;
                p = strstr(lower + copied, key);
            } else {
                p = strstr(p + 1, key);
            }
        }
        append_or_flush(out, OUT_SIZE, line + copied, (int)strlen(line + copied));  /* rest */
        fputs(out, stdout);
    }
    if (ferror(fp)) {
        fprintf(stderr, "Error: the file could not be read.\n");
        return 1;
    }

    fflush(stdout);    /* print the text before the summary on stderr */
    fprintf(stderr, "\n[%d occurrence(s) of \"%s\" replaced with \"%s\"]\n",
            replaced, old_word, new_word);
    return 0;
}

/* ======================================================================
 * -h : letter frequency histogram
 * ====================================================================== */

/*
 * letter_histogram - counts the letters a-z (case-insensitive) in a
 *                    26-element array and draws one horizontal bar of '*'
 *                    per letter. Bars are scaled so that the longest one has
 *                    BAR_WIDTH stars. Each row is built with sprintf.
 * Parameters: fp - file opened for reading
 * Returns   : 0 on success, 1 on a read error
 */
int letter_histogram(FILE *fp)
{
    int counts[LETTERS] = {0};    /* every element starts at 0 */
    char line[MAX_LINE];
    char bar[BAR_WIDTH + 1];
    char row[ROW_SIZE];           /* 1 + 3 + 50 + 3 + 11 + 9 chars at most: fits */
    long total = 0;
    int max = 0;
    int i, k, stars;
    char c;

    while (fgets(line, MAX_LINE, fp) != NULL) {
        for (i = 0; line[i] != '\0'; i++) {
            c = to_lower(line[i]);
            if (c >= 'a' && c <= 'z') {
                counts[c - 'a']++;
                total++;
            }
        }
    }
    if (ferror(fp)) {
        fprintf(stderr, "Error: the file could not be read.\n");
        return 1;
    }
    if (total == 0) {
        printf("No letters (a-z) found.\n");
        return 0;
    }

    for (i = 0; i < LETTERS; i++) {
        if (counts[i] > max)
            max = counts[i];
    }

    printf("Letter frequencies (%ld letters", total);
    if (max > BAR_WIDTH)
        printf(", bars scaled: %d stars = %d letters", BAR_WIDTH, max);
    printf(")\n\n");

    for (i = 0; i < LETTERS; i++) {
        stars = (int)((long long)counts[i] * BAR_WIDTH / max);
        if (counts[i] > 0 && stars == 0)
            stars = 1;                    /* a letter that occurs gets at least one star */
        for (k = 0; k < stars; k++)
            bar[k] = '*';
        bar[stars] = '\0';

        sprintf(row, "%c | %-*s | %6d %5.1f%%",
                'a' + i, BAR_WIDTH, bar, counts[i], 100.0 * counts[i] / (double)total);
        puts(row);
    }
    return 0;
}
