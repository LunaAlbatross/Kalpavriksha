#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

typedef struct Buffer{
    int *buffer;
    int capacity;
    int front;
    int rear;
    int count;
    pthread_mutex_t mutex;
    pthread_cond_t not_full;
    pthread_cond_t not_empty;
}Buffer;

typedef struct ProducerArgs {
    Buffer *b;
    int *input;
    int start;
    int end;
} ProducerArgs;

typedef struct ConsumerArgs {
    Buffer *b;
    int *total;
    long long *sum;
    pthread_mutex_t *resultMutex;
} ConsumerArgs;

int initializeBuffer(Buffer *b, int capacity){
    if (b==NULL || capacity<1) return 0;
    b->buffer=malloc(capacity*sizeof(int));
    if (b->buffer==NULL) return 0;
    b->capacity=capacity;
    b->front=0;
    b->rear=0;
    b->count=0;

    pthread_mutex_init(&b->mutex,NULL);
    pthread_cond_init(&b->not_empty,NULL);
    pthread_cond_init(&b->not_full,NULL);

    return 1;
}

void insert(Buffer *b, int value){
    if (b == NULL) return;
    pthread_mutex_lock(&b->mutex);
    while (b->count == b->capacity){
        pthread_cond_wait(&b->not_full, &b->mutex);
    }
    b->buffer[b->rear] = value;
    b->rear = (b->rear + 1) % b->capacity;
    b->count++;
    pthread_cond_signal(&b->not_empty);
    pthread_mutex_unlock(&b->mutex);
}

int removeItem(Buffer *b){
    if (b==NULL) return -1;
    pthread_mutex_lock(&b->mutex);
    while (b->count==0)
    {
        pthread_cond_wait(&b->not_empty,&b->mutex);
    }
    int value = b->buffer[b->front];
    b->front = (b->front + 1) % b->capacity;
    (b->count)--;
    pthread_cond_signal(&b->not_full);
    pthread_mutex_unlock(&b->mutex);
    return value;
}

void *produce(void *arg) {
    ProducerArgs *data = (ProducerArgs *)arg;
    for (int i = data->start; i < data->end; i++) {
        insert(data->b, data->input[i]);
    }
    return NULL;
}

void *consume(void *arg) {
    ConsumerArgs *data = (ConsumerArgs *)arg;

    while (1) {
        int value = removeItem(data->b);

        if (value == -1) {
            break;
        }

        pthread_mutex_lock(data->resultMutex);

        (*(data->total))++;
        *(data->sum) += value;

        pthread_mutex_unlock(data->resultMutex);
    }

    return NULL;
}

int main() {
    int N, P, C, S;
    scanf("%d %d %d %d", &N, &P, &C, &S);
    int input[N];
    for (int i = 0; i < N; i++) {
        scanf("%d", &input[i]);
    }
    Buffer b;
    if (!initializeBuffer(&b, S))   return 1;

    int total = 0;
    long long sum = 0;

    pthread_mutex_t resultMutex;
    pthread_mutex_init(&resultMutex, NULL);


    pthread_t producers[P];
    pthread_t consumers[C];

    ProducerArgs producerArgs[P];
    ConsumerArgs consumerArgs[C];
    int base = N / P;
    int extra = N % P;
    int index = 0;
    for (int i = 0; i < P; i++) {
        int count = base;
        if (i < extra) {
            count++;
        }
        producerArgs[i].b = &b;
        producerArgs[i].input = input;
        producerArgs[i].start = index;
        producerArgs[i].end = index + count;

        index += count;
    }
    for (int i = 0; i < C; i++) {
        consumerArgs[i].b = &b;
        consumerArgs[i].total = &total;
        consumerArgs[i].sum = &sum;
        consumerArgs[i].resultMutex = &resultMutex;
    }
    for (int i = 0; i < C; i++) {
        pthread_create(&consumers[i], NULL, consume, &consumerArgs[i]);
    }

    for (int i = 0; i < P; i++) {
        pthread_create(&producers[i], NULL, produce, &producerArgs[i]);
    }

    for (int i = 0; i < P; i++) {
        pthread_join(producers[i], NULL);
    }

    for (int i = 0; i < C; i++) {
        insert(&b, -1);
    }

    for (int i = 0; i < C; i++) {
        pthread_join(consumers[i], NULL);
    }

    printf("Total elements consumed: %d\n", total);
    printf("Sum of elements: %lld\n", sum);

    pthread_mutex_destroy(&resultMutex);

    pthread_cond_destroy(&b.not_full);
    pthread_cond_destroy(&b.not_empty);
    pthread_mutex_destroy(&b.mutex);

    free(b.buffer);

    return 0;
}