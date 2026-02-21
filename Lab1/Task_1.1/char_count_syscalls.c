#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

int main(int argc, char *argv[]) {

        pid_t child_pid = fork();

        if (child_pid == -1) {
                perror("Fork failed");
                return 1;
        }
        else {
        
         pid_t child_pid = fork();

                if (child_pid == -1) {
                        perror("Fork failed");
                        return 1;
                }

                if (child_pid == 0) {
                        printf("in second child");
                
                 int fdr = open(argv[1], O_RDONLY);
                if (fdr == -1) {
                        perror("Error opening file");
                        return 1;
                }

                int fdw = open(argv[2],O_WRONLY);
                if (fdw == -1) {
                        perror("Error opening file");
                        return 1;
                }


                char cc, c2c = 'a';
                int count = 0;

                /* character to search for (third parameter in command line) */

                c2c = argv[3][0];

                /* count the occurences of the given character */

                for (;;) {
                        ssize_t characterRead = read(fdr, &cc, 1);
                        if(characterRead == -1){
                                perror("Error reading Character");
                                return 1;
                        }
                        if(characterRead == 0){
                                break;
                        }

                        if(cc == c2c){
                                count++;
                        }
                }	
                /* close the file for reading */
                close(fdr);

                /* write the result in the output file */
                char buffer[60];
                sprintf(buffer,"The character '%c' appears %d times in file %s.\n", c2c, count, argv[1]);
                ssize_t messageWrite = write(fdw, buffer, sizeof(buffer)-1);

                /* close the output file */
                close(fdw);

                return 0;
        }
}

