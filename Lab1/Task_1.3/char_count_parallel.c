#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <sys/stat.h>

#define P 10
int total_processes = 10, countTotal=0;;
pid_t childPid[P];

void sigint_handler(int sig) {
        int flag=1;
        for(int i=0; i<P;i++){
                if(childPid[i]==0)
                        flag=0;
        }


        if (flag){
                printf("\nTotal number of child processes searching the file: %d\n", total_processes);}
}


int main(int argc, char *argv[]) {
        //Open file
        int fdr = open(argv[1], O_RDONLY);
        if (fdr == -1) {
                perror("Error opening file");
                return 1;
        }

        //Get file size
        struct stat file_stat;
        if (fstat(fdr, &file_stat) == -1) {
                perror("Error getting file size");
                close(fdr);
                return 1;
        }


        //Setting segmennt size
        off_t file_size = file_stat.st_size;
        off_t segment_size = (file_size + P -1) / P;


        //Build pipe
        int fd[3][2];
        for(int j=0; j<3;j++)
                if(pipe(fd[j])<0) {
                        perror("pipe");
                        exit(-1);
                }
        struct sigaction sa;
        sa.sa_handler = sigint_handler;
        sigemptyset(&sa.sa_mask);
        sa.sa_flags = SA_RESTART;


        if (sigaction(SIGINT, &sa, NULL) == -1) {
                perror("Sigaction failed");
                return 1;
        }

        char cc, c2c = 'a';
        // character to search for
        c2c = argv[3][0];

        for(int i=0; i < P; i++){
                childPid[i] = fork(); //Child creation

                if (childPid[i] == -1) {
                        perror("Fork failed");
                        return 1;
                }

                if (childPid[i] == 0) {
                        int p=1;

                        if(write(fd[1][1], &p, sizeof(p)) != sizeof(p)) {
                                perror("error writing");
                                exit(-1);
                        }

                        //Offset based on segment size
                        off_t start_offset = i * segment_size;

                        off_t end_offset = (i + 1) * segment_size;

/*                        if (lseek(fdr, start_offset, SEEK_SET) == -1) {  //Not needed
                                close(fdr);
                                return 1;
                        }
*/
                        char buffer[segment_size];

                        //Putting the segment in the buffer
                        ssize_t bytes_read = pread(fdr, buffer, segment_size, start_offset);
                        int count=0;

                        //Finding the letter
                        for (int i=0; i<bytes_read;i++) {

                                if(buffer[i] == c2c){
                                        count++ ;
                                }
                                sleep(1); //delete
                        }



                        if(write(fd[0][1], &count, sizeof(count)) != sizeof(count)) {
                                perror("error writing");
                                exit(-1);
                        }

                        exit(1);  }
                        
                        
                        
        }

        int value, status;

        for(int i=0; i<P; i++){
                waitpid(childPid[i],&status,0);
                total_processes--;
        }


        //Get and add the total each child found
        for(int i = 0; i < P; i++){
                if(read(fd[0][0], &value,sizeof(value))!=sizeof(value)){
                        perror("error reading");
                        exit(-1);
                }

                countTotal+=value;
        }


        printf("Count Total= %d \n",countTotal); //Finished

        int fdw = open(argv[2],O_WRONLY);
        if (fdw == -1) {
                perror("Error opening file");
                return 1;
        }



        /* close the file for reading */
        close(fdr);

        /* write the result in the output file */
        char buffer[60];
        sprintf(buffer,"The character '%c' appears %d times in file %s.\n", c2c, countTotal, argv[1]);
        ssize_t messageWrite = write(fdw, buffer, sizeof(buffer)-1);

        /* close the output file */
        close(fdw);

        return 0;
}
