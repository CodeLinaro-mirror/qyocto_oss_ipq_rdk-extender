/*
 * Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: ISC
 */

#ifndef  __QUEUE_H__
#define  __QUEUE_H__

typedef struct QueueNode {
    void *data;
    struct QueueNode* next;
} QueueNode_t;

typedef struct {
    int size;
    QueueNode_t* head;
    QueueNode_t* tail;
} Queue_t;

Queue_t* queue_init(void);
int queue_is_empty(const Queue_t* q);
void queue_push(Queue_t* q, void* data);
void* queue_pop(Queue_t* q);
int queue_count(const Queue_t* q);
void queue_destroy(Queue_t* q);
void* queue_peek(const Queue_t* q);
void queue_clear(Queue_t* q);

#endif // __QUEUE_H__
