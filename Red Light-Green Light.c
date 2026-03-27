#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <semaphore.h>

int Is_Green = 0;  
int score = 0;
int gameOver = 0;

sem_t sem;  // Binary semaphore

void *toggleLight(void *arg) 
{
    while (gameOver != 1) 
    {
        sleep(rand() % 3 + 2);  

        sem_wait(&sem);             
        Is_Green = rand() % 2;      
        sem_post(&sem);              
    }
    return NULL;
}

void *print(void *arg)
{
    while (gameOver != 1)
    {
        sem_wait(&sem);
        int lightStatus = Is_Green;
        sem_post(&sem);

        if (lightStatus)
            printf("Green Light!\n");
        else
            printf("Red Light!\n");

        fflush(stdout);
        sleep(1);  
    }
    return NULL;
}

void *userInput(void *arg) 
{
    while (gameOver != 1) 
    {
        getchar();  

        sem_wait(&sem);
        int lightStatus = Is_Green;
        sem_post(&sem);

        if (lightStatus) 
        {
            score++;
            printf("Correct!\nScore: %d\n", score);
        } 
        else 
        {
            printf("\nOops! You moved on Red Light So Game Over :(\n");
            printf("Final Score: %d\n", score);
            gameOver = 1;
        }
    }
    return NULL;
}

int main()
{
    srand(time(NULL));

    sem_init(&sem, 0, 1);

    pthread_t t1, t2, t3;
    pthread_create(&t1, NULL, toggleLight, NULL);
    pthread_create(&t2, NULL, print, NULL);
    pthread_create(&t3, NULL, userInput, NULL);

    pthread_join(t3, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Thanks for playing.\n");

    sem_destroy(&sem); 
    return 0;
}

