#include <stdio.h>
#include <semaphore.h>
#include <pthread.h>

void * read (void *arg);
void * accu (void *arg);
static sem_t sem01;
static sem_t sem02;
static int num;

int main (int arg, char argv[])
{
    pthread_t t_id1, t_id2;
    sem_init(&sem01, 0, 0);
    sem_init(&sem02, 0, 1);

    pthread_create(&t_id1, NULL, read, NULL);
    pthread_create(&t_id2, NULL, accu, NULL);

    pthread_join(t_id1, NULL);
    pthread_join(t_id2, NULL);

    sem_destroy(&sem01);
    sem_destroy(&sem02);

    return 0;
}

void* read(void *arg)
{
    for (int i = 0; i < 5; ++i)
    {
        fputs("INPUT num : ", stdout);

        sem_wait(&sem02);
        scanf ("%d", &num);
        sem_post(&sem01);
    }
    return NULL;
}

void* accu (void *arg)
{
    int sum = 0;
    for (int i = 0; i < 5; ++i)
    {
        sem_wait(&sem01);
        sum+=num;
        sem_post(&sem02);
    }
    printf ("Result : %d \r\n", sum);
    return NULL;
}