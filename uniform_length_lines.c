/*
  Operating Systems
  Semester 1 5784
  Kinneret College on the Sea of Galilee
  Michael J. May
  
  Assignment 2:
  Find lines with uniform word length.

*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>

/* the maximum length of each word in a file */
#define MAX_LINE_LEN 2000


/* word_length - Given a word, returns its length.
 * Input: const char* word - A pointer to the word to be measured.
 * Output: int - The length of the word.
 */
int word_length(const char* word) {
	// strip non-alphabetic characters from the beginning
    int length = 0;
    while (*word) {
        if (isalpha(*word)) {
            
            length++;
        }
        word++;
    }

    return length;
}


/* line_uniform_length - Given a line, checks if all words have the same length.
 * Input: const char* line - A pointer to the line to be checked.
 * Output: int - The length of each word in the line if uniform, -1 otherwise.
 */
int line_uniform_length (char* line) {
    // the function checks if all words in the line have the same length.
    const char *delimiters = " \t\n"; // words are delimited by spaces, tabs, and newlines
    int totalWordLength = 0,flag = 0, counter = 0;;
    char *token = strtok((char*)line, delimiters);
    
    while (token != NULL)
    {
        if((word_length(token) != -1)&& word_length(token)>1){
            flag++;//the line is not empty but could start with anything
        }
        if(totalWordLength<word_length(token)){
            totalWordLength = word_length(token);
            counter++;

        }else if(totalWordLength> word_length(token) && word_length(token) != 0){
            counter++;
        }
        token = strtok(NULL, delimiters);
    }
    
    if(counter == 1 && flag>1)
    	return totalWordLength;
    else
        return -1;
}



/* print_uniform_length_words - Reads lines from a file, checks and prints lines with uniform word length.
 * Input: FILE* inFile - A pointer to the file to be processed, char* fileName - The name of the file.
 * Output: int - The number of lines with uniform word length in the file.
 */

int print_uniform_length_words(FILE* inFile, char* fileName) {
    char line[MAX_LINE_LEN];
 
    int uniformLines = 0, lineNumber = 0;
    char charline[MAX_LINE_LEN];
    while (fgets(line, sizeof(line), inFile) != NULL) {
        int hasLetter = 0;
         for (int i = 0; line[i] != '\0'; i++) {
            if (isalpha(line[i])) {
                hasLetter = 1;
                break;  // If a letter is found, break the loop
            }
        }

        // Skip lines with no alphabetic characters
        if (!hasLetter) {
            continue;
        }
        strcpy(charline,line);
        lineNumber++;
        int wordLen = line_uniform_length(line);
         if (wordLen != -1) {
            // Output the line in the specified format
			if(fileName[0]=='\0')
				fileName="STDIN";
            printf("%s:    %d: Length %d: %s\n", fileName, lineNumber, wordLen, charline);
			 uniformLines++;
        }
    }
    
    return uniformLines;
}