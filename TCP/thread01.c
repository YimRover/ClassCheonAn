#include <unistd.h>
#include <stdio.h>
#include <pthread.h>
void *thread1(void *arg)
{
    int fd =*((int*)arg);
    for (int i = 0; i <fd; ++i)
    {
        printf ("Thread1 is running\r\n");
        sleep(1);
        // sleep(1); puts("running thread");
    }
    return NULL;
}

int main ()
{
    pthread_t id = 0ul;
    int sending_fd = 8;

    int thread_state = pthread_create(&id, NULL, thread1, (void*)&sending_fd);
    if (thread_state != 0)
    {
        printf ("%s\r\n", "Thread is failed.");
        return 1;
    }
    sleep(10); // 10sec wait /쓰레드가 돌기 위한 시간을 위해
    puts ("end of main");

    return 0;
}