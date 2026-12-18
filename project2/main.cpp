/*
 * main.cpp
 * COMP 205 - Project 2: Command-Line Text Analysis Tool (textstat)
 *
 *   ./textstat <file> -c                 character, word and line counts
 *   ./textstat <file> -f <word>          lines containing the word
 *   ./textstat <file> -t <N>             the N most frequent words
 *   ./textstat <file> -r <old> <new>     replace a word and print the text
 *   ./textstat <file> -h                 letter frequency histogram
 */
#include <cstdio>
#include "textstat.h"

/*
 * main - checks the arguments, opens the file and runs the chosen command.
 * Parameters: argc - number of command-line arguments
 *             argv - the arguments (argv[1] = file, argv[2] = option, ...)
 * Returns   : 0 on success, 1 on wrong usage or when the file cannot be read
 */
int main(int argc, char *argv[])
{
    FILE *fp;
    int top_n = 0;
    int option;
    int status = 0;

    option = check_arguments(argc, argv, &top_n);
    if (option == 0) {
        print_usage(argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: cannot open file '%s'.\n", argv[1]);
        return 1;
    }

    switch (option) {
    case 'c':
        status = count_stats(fp);
        break;
    case 'f':
        status = find_word_lines(fp, argv[3]);
        break;
    case 't':
        status = top_words(fp, top_n);
        break;
    case 'r':
        status = replace_word(fp, argv[3], argv[4]);
        break;
    case 'h':
        status = letter_histogram(fp);
        break;
    }

    fclose(fp);
    return status;
}
