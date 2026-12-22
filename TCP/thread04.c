#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREAD 100

void * thread_inc(void * arg);
void * thread_des(void * arg);
pthread_mutex_t mutex;

long long num = 0;

int main (int argc, char *argv[])
{
    pthread_t thread_id[NUM_THREAD];
    
    printf ("sizeof longlong : %d\r\n", sizeof(long long));
    pthread_mutex_init(&mutex, NULL);
    for (int i = 0; i < NUM_THREAD; ++i )
    {
        if (i % 2 == 1)
        {
            pthread_create (&(thread_id[i]), NULL, thread_inc, NULL);
        }
        else 
            pthread_create (&(thread_id[i]), NULL, thread_des, NULL);
    }

    for (int i = 0; i < NUM_THREAD; ++i)
    {
        pthread_join (thread_id[i], NULL);
    }

    printf ("result : %lld \r\n", num);
    return 0;
}

void * thread_inc(void * arg)
{
    for (int i = 0; i < 50000000; ++i)
    {
        pthread_mutex_lock(&mutex);
        num+=1;
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void * thread_des(void * arg)
{
    for (int i = 0; i < 50000000; ++i)
    {
        pthread_mutex_lock(&mutex);
        num-=1;
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}