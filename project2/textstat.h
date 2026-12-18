/*
 * textstat.h
 * COMP 205 - Project 2: Command-Line Text Analysis Tool (textstat)
 *
 * Argument checking and the five commands of the tool (-c, -f, -t, -r, -h).
 * Their definitions are in textstat.cpp.
 */
#ifndef TEXTSTAT_H
#define TEXTSTAT_H

#include <cstdio>
#include "strtools.h"

const int MAX_LINE  = 1024;          /* fgets buffer: lines up to 1023 chars are read whole */
const int OUT_SIZE  = 2 * MAX_LINE;  /* output buffer of the -r command */
const int MAX_WORDS = 1000;          /* capacity of the word table */
const int MIN_TOP   = 1;             /* allowed range for -t N */
const int MAX_TOP   = 50;
const int LETTERS   = 26;            /* a..z */
const int BAR_WIDTH = 50;            /* longest histogram bar, in '*' characters */
const int ROW_SIZE  = 128;           /* one histogram row built with sprintf */
const int COLS_SIZE = 64;            /* list of column numbers printed by -f */

/* ---------- command line ---------- */
void print_usage(const char *program);
int  check_arguments(int argc, char *argv[], int *top_n);

/* ---------- commands ---------- */
int count_stats(FILE *fp);
int find_word_lines(FILE *fp, const char *word);
int top_words(FILE *fp, int top_n);
int replace_word(FILE *fp, const char *old_word, const char *new_word);
int letter_histogram(FILE *fp);

/* ---------- word table (parallel arrays) ---------- */
int  find_word(char words[][MAX_WORD], int n_words, const char *word);
int  add_word(char words[][MAX_WORD], int counts[], int *n_words, const char *word);
void flush_word(char words[][MAX_WORD], int counts[], int *n_words,
                char current[], int *current_len, int *ignored);
int  comes_before(int count_a, const char *word_a, int count_b, const char *word_b);
void sort_by_frequency(char words[][MAX_WORD], int counts[], int n_words);

/* ---------- output helper for -r ---------- */
void append_or_flush(char *out, int out_size, const char *src, int n);

#endif /* TEXTSTAT_H */
