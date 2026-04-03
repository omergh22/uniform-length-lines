/*
  Operating Systems
  Semester 1 5784
  Kinneret College on the Sea of Galilee
  Michael J. May
  
  Assignment 2:
  Find lines with uniform word length.

*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
#include "uniform_length_lines.h"
#define MAX_LINE_LEN 2000


/*
 * main - Handle command line flags and arguments.
 *  Input: If there are mulitple files provided, each file is handled by a different child.
 *  if no files are provided, reads from STDIN.
 *  Waits for all children to finish and then outputs the total number of children created and the total number
 *  of uniform length lines in the files.
 *  
 *  Output: Prints a completion message when all children are done. 
 *  Example:
 *  4 children finished.  Total 130 lines found  
 */
int main (int argc, char *argv[]) {

	int childrenCount = 0,linesCount = 0;

    if (argc == 1) {
    // if no files provided, then read from STDIN
    linesCount += print_uniform_length_words(stdin, "STDIN");
    childrenCount++;
} else {
    // Files provided, create child processes
         for (int i = 1; i < argc; i++) {
         pid_t childPid = fork();

         if (childPid == -1) {
         perror("fork");
         exit(EXIT_FAILURE);
     }

         if (childPid == 0) {
            // Child process
             FILE *file = fopen(argv[i], "r");
           if (file == NULL) {
               perror("fopen");
               exit(EXIT_FAILURE);
           }

             int linesInFile = print_uniform_length_words(file, argv[i]);
             //printf(" %d lines found\n",  linesInFile);
             fclose(file);
             exit(linesInFile);  // Return the number of lines found as the exit status
    }    else {
        // Parent process
        childrenCount++;
    }
}


         // Wait for all child processes to finish
         int status;
         pid_t terminatedPid;
       
        for (int i = 0; i < childrenCount; i++) {
         terminatedPid = wait(&status);

         if (terminatedPid == -1) {
             perror("wait");
             exit(EXIT_FAILURE);
         }

         if (WIFEXITED(status)) {

          linesCount += WEXITSTATUS(status);
       
          } else {
              fprintf(stderr, "Child process did not exit normally\n");
          }
        }
}

// Output completion message
printf("%d children finished. Total %d lines found\n", childrenCount, linesCount);
  return 0;
}
