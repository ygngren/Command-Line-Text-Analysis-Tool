
#ifndef TEXTSTAT_H
#define TEXTSTAT_H

#include <cstdio>
#include "strtools.h"

const int MAX_LINE  = 1024;          
const int OUT_SIZE  = 2 * MAX_LINE;  
const int MAX_WORDS = 1000;         
const int MIN_TOP   = 1;           
const int MAX_TOP   = 50;
const int LETTERS   = 26;          
const int BAR_WIDTH = 50;            
const int ROW_SIZE  = 128;           
const int COLS_SIZE = 64;         


void print_usage(const char *program);
int  check_arguments(int argc, char *argv[], int *top_n);


int count_stats(FILE *fp);
int find_word_lines(FILE *fp, const char *word);
int top_words(FILE *fp, int top_n);
int replace_word(FILE *fp, const char *old_word, const char *new_word);
int letter_histogram(FILE *fp);


int  find_word(char words[][MAX_WORD], int n_words, const char *word);
int  add_word(char words[][MAX_WORD], int counts[], int *n_words, const char *word);
void flush_word(char words[][MAX_WORD], int counts[], int *n_words,
                char current[], int *current_len, int *ignored);
int  comes_before(int count_a, const char *word_a, int count_b, const char *word_b);
void sort_by_frequency(char words[][MAX_WORD], int counts[], int n_words);


void append_or_flush(char *out, int out_size, const char *src, int n);

#endif 
