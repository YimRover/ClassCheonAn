#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
// #include <unistd.h>

// #define NUM_THREAD 100


int sum = 0;

void * thread_sum (void * arg)
{
    int start = ((int*)arg)[0];
    int end = ((int*)arg)[1];

    while (start <= end)
    {
        sum += start;
        ++start;
    }
    return NULL;

}

int main (int argc, char *argv[])
{
    pthread_t t_id1, t_id2;
    int range1[] = {1,100};
    int range2[] = {101, 1000};

    pthread_create (&t_id1, NULL, thread_sum, (void*)range1);
    pthread_create (&t_id2, NULL, thread_sum, (void*)range2);

    pthread_join(t_id1, NULL);
    pthread_join(t_id2, NULL);
    
    printf ("1~1000 + all Result : %d \r\n", sum);

    return 0;
}