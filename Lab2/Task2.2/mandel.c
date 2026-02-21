/*
 * mandel.c
 *
 * A program to draw the Mandelbrot Set on a 256-color xterm.
 *
 */
#include <stdio.h>
#include <unistd.h>
#include <assert.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <errno.h>

#include "mandel-lib.h"

#define MANDEL_MAX_ITERATION 100000

/***************************
 * Compile-time parameters *
 ***************************/

#define perror_pthread(ret,msg)\
        do{ errno=ret; perror(msg);}while(0)

//orismos
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t* cond = NULL;
int ready = 0;

//Struct me arithmo threads & deikti
struct args {
        int index;
        int num;
};

volatile int cnt = 0;

/*
 * Output at the terminal is is x_chars wide by y_chars long
 */
int y_chars = 50;
int x_chars = 90;

/*
 * The part of the complex plane to be drawn:
 * upper left corner is (xmin, ymax), lower right corner is (xmax, ymin)
 */
double xmin = -1.8, xmax = 1.0;
double ymin = -1.0, ymax = 1.0;

/*
 * Every character in the final output is
 * xstep x ystep units wide on the complex plane.
 */
double xstep;
double ystep;

/* 
* This function computes a line of output
 * as an array of x_char color values.
 */
void compute_mandel_line(int line, int color_val[])
{
        /*
         * x and y traverse the complex plane.
         */
        double x, y;

        int n;
        int val;

        /* Find out the y value corresponding to this line */
        y = ymax - ystep * line;

        /* and iterate for all points on this line */
        for (x = xmin, n = 0; n < x_chars; x+= xstep, n++) {

                /* Compute the point's color value */
                val = mandel_iterations_at_point(x, y, MANDEL_MAX_ITERATION);
                if (val > 255)
                        val = 255;

                /* And store it in the color_val[] array */
                val = xterm_color(val);
                color_val[n] = val;
        }
}

/*
 * This function outputs an array of x_char color values
 * to a 256-color xterm.
 */
void output_mandel_line(int fd, int color_val[])
{
        int i;

        char point ='@';
        char newline='\n';

        for (i = 0; i < x_chars; i++) {
                /* Set the current color, then output the point */
                set_xterm_color(fd, color_val[i]);
                if (write(fd, &point, 1) != 1) {
                        perror("compute_and_output_mandel_line: write point");
                        exit(1);
                }
        }

        /* Now that the line is done, output a newline character */
        if (write(fd, &newline, 1) != 1) {
                perror("compute_and_output_mandel_line: write newline");
                exit(1);
        }
}

void compute_and_output_mandel_line(int fd, int line)
{
        /*
         * A temporary array, used to hold color values for the line being drawn
         */
        int color_val[x_chars];

        compute_mandel_line(line, color_val);
        output_mandel_line(fd, color_val);
}

void *thread_compute(void *thr) {
        struct args *th = (struct args *)thr;
        int color_val[x_chars];
        int k = th->index;
        int n = th->num;
        int i;


        int turn =k;

    for (i = k; i < y_chars; i+=n) {
        pthread_mutex_lock(&mutex);


        compute_mandel_line(i, color_val);
        // cnt is used to determine which thread should
        // enter into critical section(printf() statement)
        output_mandel_line(1,color_val);
                printf("k=%d and i=%d  turn=%d \n",k,i,turn);
        if (turn != cnt) {

            // put all thread except one thread in waiting
            // state
            pthread_cond_wait(&cond[k], &mutex);
        }

        // determine which thread need to be scheduled now
        if (cnt < n - 1) {
            cnt++;
        }
        else {
            cnt = 0;
        }

        // wake up next thread
        pthread_cond_signal(&cond[cnt]);
        pthread_mutex_unlock(&mutex);


                }

/*
                for (i = k; i < y_chars; i+=n) {
                        printf("k=%d and i=%d \n",k,i);
                        compute_mandel_line(i, color_val);
                        //output_mandel_line(1, color_val);
                        /sem_wait(&semaphore[k]);
                        output_mandel_line(1, color_val);
                        sem_post(&semaphore[((k + 1) % n)]);
                       /
                //compute_and_output_mandel_line(1, i);
                                        //output_mandel_line(1, color_val);
                // Lock mutex and set ready flag

                pthread_mutex_lock(&mutex);

                ready = 1;
                pthread_cond_signal(&cond); // Signal main thread
                output_mandel_line(1, color_val);
                pthread_mutex_unlock(&mutex);
                //output_mandel_line(1,color_val);
                // Wait for main thread to signal
                pthread_mutex_lock(&mutex);
                while(!ready) {
                pthread_cond_wait(&cond, &mutex);
                }
                pthread_mutex_unlock(&mutex);
                }*/
                return NULL;
}

void intHandler(int sig) {
        printf("\nWrong Color \n");
        reset_xterm_color(1);
        printf("No more Wrong Color \n");
        exit(1);
}

int main(int argc, char **argv)
{
        if(argc!=2){
                printf("Wrong number of args\n");
                exit(1);
        }
        signal(SIGINT,intHandler);

        //int line;
        pthread_t *tid;
        struct args *item_args;
        int n = atoi(argv[1]);

        cond = (pthread_cond_t*)calloc(n,sizeof(pthread_cond_t));
        //cond = (pthread_cond_t*)malloc(sizeof(pthread_cond_t)*n);
        tid = (pthread_t *)calloc(n, sizeof(pthread_t));
        item_args = (struct args *)calloc(n, sizeof(struct args));
        //      semaphore = (sem_t *)calloc(n, sizeof(sem_t));

        xstep = (xmax - xmin) / x_chars;
        ystep = (ymax - ymin) / y_chars;


for (int i = 0; i < n; i++) {
        if (pthread_cond_init(&cond[i], NULL) != 0) {
            perror("pthread_cond_init() error");
            exit(1);
        }
    }

        for (int i = 0; i < n; i++) {
                tid[i] = i;
                item_args[i].num = n;
                item_args[i].index = i;
int ret = pthread_create(&tid[i], NULL, thread_compute, &item_args[i]);
                if (ret) {
                        perror_pthread(ret, "pthread_create");
                        exit(10);
                }
        }

        for (int i = 0; i < n; i++) {
                int ret = pthread_join(tid[i], NULL);
                if (ret) {
                        perror_pthread(ret, "pthread_join");
                        exit(1);
                }
        }

        reset_xterm_color(1);
        return 0;
}