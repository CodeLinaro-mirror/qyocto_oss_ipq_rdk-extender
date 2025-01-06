/*
 * Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: ISC
 */

#include "queue.h"
#include <stdlib.h>
#include "map_logger.h"

Queue_t* queue_init(void)
{
    Queue_t* q = malloc(sizeof(Queue_t));
    if(q == NULL) {
        EXTSVC_LOGE("Memory allocation failed");
        return NULL;
    }
    q->size = 0;
    q->head = NULL;
    q->tail = NULL;
    return q;
}

int queue_is_empty(const Queue_t* q)
{
    return q->size == 0;
}

void queue_push(Queue_t* q, void* data)
{
    QueueNode_t* newNode = malloc(sizeof(QueueNode_t));
    if (newNode == NULL) {
        EXTSVC_LOGE("Memory allocation failed");
        return;
    }

    newNode->data = data;
    newNode->next = NULL;

    if (q->tail == NULL) {
        q->head = newNode;
        q->tail = newNode;
    } else {
        q->tail->next = newNode;
        q->tail = newNode;
    }

    q->size++;
    EXTSVC_LOGD("head: %p tail: %p size: %d", q->head, q->tail, q->size);
}

void* queue_pop(Queue_t* q)
{
    QueueNode_t* temp;
    void* data;

    if(queue_is_empty(q))
        return NULL;

    temp = q->head;
    data = temp->data;
    q->head = temp->next;
    free(temp);
    q->size--;
    if (q->head == NULL) {
        q->tail = NULL; // Update the tail pointer when the queue becomes empty
    }
    EXTSVC_LOGD("head: %p tail: %p size: %d", q->head, q->tail, q->size);
    return data;
}

int queue_count(const Queue_t* q)
{
    return q->size;
}

void queue_destroy(Queue_t* q)
{
    QueueNode_t* temp;
    while(!queue_is_empty(q)) {
        temp = queue_pop(q);
        if(temp != NULL) {
            free(temp);
        }
    }
    free(q);
}

void* queue_peek(const Queue_t* q)
{
    if(queue_is_empty(q))
        return NULL;

    return q->head->data;
}

void queue_clear(Queue_t* q)
{
    QueueNode_t* temp;
    while(!queue_is_empty(q)) {
        temp = queue_pop(q);
        if(temp != NULL) {
            free(temp);
        }
    }
    q->size = 0;
    q->head = NULL;
    q->tail = NULL;
}
