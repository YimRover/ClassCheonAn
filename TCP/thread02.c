#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>
#include <stdlib.h>

void* thread01 (void *arg);

int main ()
{
    pthread_t t_id = 0ul;
    int th_param = 5;
    void *thread_return = NULL;

    if(pthread_create(&t_id, NULL, thread01, (void*)&th_param) != 0)
    {
        printf ("Thread is fail\r\n");
        return 1;
    }
    int join_status = pthread_join(t_id, &thread_return);

    if(join_status != 0 )
    {
        printf ("join() error \r\n");
        return 1;
    }

    printf ("Thread return message : %s\r\n", (char*)thread_return);
    free(thread_return);
    return 0;
}
void* thread01 (void *arg)
{
    int count = *((int*)arg);
    char *msg = (char *) malloc (sizeof(char)*50);
    strcpy (msg, "Hello, I'm a Thread~ \r\n");

    for (int i = 0; i< count; ++i)
    {
        printf ("WORNNING : Thread is Running \r\n");
        sleep(1);
    }
    return (void*)msg;
}