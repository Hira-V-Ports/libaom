/*
 * hirav/include/pthread.h -- the threads, mutexes and condition variables libaom uses, on Hira-V's (README.hira-v.md,
 * "Threads"). Found before the C library's <pthread.h> (hirav/include is first on the include path), so
 * aom_util/aom_pthread.h and aom_ports/aom_once.h take these unchanged.
 *
 * A Hira-V library cannot start a thread (a thread's entry must be in the program's own memory), so the embedder does:
 * its program hands the library a set of helper threads, and pthread_create() gives one of them libaom's worker loop
 * (aom_hirav_thread_create, the embedder's). Mutexes and condition variables are futex words, the embedder's functions
 * too. Everything here is hidden inside the library.
 *
 * Copyright (c) 2026 the Hira-V authors; under libaom's licence (BSD-2-Clause).
 */
#ifndef AOM_HIRAV_PTHREAD_H
#define AOM_HIRAV_PTHREAD_H

#include <stddef.h>

/* our own names, so that a C library's <pthread.h> types (the host's, in the tests) never meet these */
#undef PTHREAD_MUTEX_INITIALIZER
#undef PTHREAD_ONCE_INIT
#define pthread_t aom_hirav_pthread_t
#define pthread_attr_t aom_hirav_pthread_attr_t
#define pthread_mutex_t aom_hirav_pthread_mutex_t
#define pthread_cond_t aom_hirav_pthread_cond_t
#define pthread_once_t aom_hirav_pthread_once_t
#define pthread_attr_init aom_hirav_pthread_attr_init
#define pthread_attr_destroy aom_hirav_pthread_attr_destroy
#define pthread_attr_getstacksize aom_hirav_pthread_attr_getstacksize
#define pthread_attr_setstacksize aom_hirav_pthread_attr_setstacksize
#define pthread_create aom_hirav_pthread_create
#define pthread_join aom_hirav_pthread_join
#define pthread_mutex_init aom_hirav_pthread_mutex_init
#define pthread_mutex_destroy aom_hirav_pthread_mutex_destroy
#define pthread_mutex_lock aom_hirav_pthread_mutex_lock
#define pthread_mutex_unlock aom_hirav_pthread_mutex_unlock
#define pthread_cond_init aom_hirav_pthread_cond_init
#define pthread_cond_destroy aom_hirav_pthread_cond_destroy
#define pthread_cond_wait aom_hirav_pthread_cond_wait
#define pthread_cond_signal aom_hirav_pthread_cond_signal
#define pthread_cond_broadcast aom_hirav_pthread_cond_broadcast
#define pthread_once aom_hirav_pthread_once

typedef struct { void *handle; } pthread_t;
typedef struct { size_t stack_size; } pthread_attr_t;
typedef struct { volatile unsigned word; } pthread_mutex_t;   /* 0 free, 1 held, 2 held and waited for */
typedef struct { volatile unsigned seq; } pthread_cond_t;
typedef struct { volatile unsigned done; } pthread_once_t;

#define PTHREAD_MUTEX_INITIALIZER { 0 }
#define PTHREAD_ONCE_INIT { 0 }

/* the embedder's (Hira-V: software/lib/av1-dec/threads.cpp, built into av1.lib too) */
int  aom_hirav_thread_create(pthread_t *thread, size_t stack_size, void *(*func)(void *), void *arg);
int  aom_hirav_thread_join(pthread_t *thread);
void aom_hirav_mutex_lock(pthread_mutex_t *mutex);
void aom_hirav_mutex_unlock(pthread_mutex_t *mutex);
void aom_hirav_cond_wait(pthread_cond_t *cond, pthread_mutex_t *mutex);
void aom_hirav_cond_wake(pthread_cond_t *cond, int all);

static inline int pthread_attr_init(pthread_attr_t *const attr) { attr->stack_size = 0; return 0; }
static inline int pthread_attr_destroy(pthread_attr_t *const attr) { (void)attr; return 0; }
static inline int pthread_attr_getstacksize(const pthread_attr_t *const attr, size_t *const stack_size) {
    *stack_size = attr->stack_size ? attr->stack_size : 256 * 1024;   /* (the helpers' stacks are the program's) */
    return 0;
}
static inline int pthread_attr_setstacksize(pthread_attr_t *const attr, const size_t stack_size) {
    attr->stack_size = stack_size;
    return 0;
}
static inline int pthread_create(pthread_t *const thread, const pthread_attr_t *const attr,
                                 void *(*const func)(void *), void *const arg)
{
    return aom_hirav_thread_create(thread, attr ? attr->stack_size : 0, func, arg);
}
static inline int pthread_join(const pthread_t thread, void **const res) {
    pthread_t t = thread;
    if (res) *res = NULL;
    return aom_hirav_thread_join(&t);
}

static inline int pthread_mutex_init(pthread_mutex_t *const mutex, const void *const attr) {
    (void)attr;
    mutex->word = 0;
    return 0;
}
static inline int pthread_mutex_destroy(pthread_mutex_t *const mutex) { (void)mutex; return 0; }
static inline int pthread_mutex_lock(pthread_mutex_t *const mutex) { aom_hirav_mutex_lock(mutex); return 0; }
static inline int pthread_mutex_unlock(pthread_mutex_t *const mutex) { aom_hirav_mutex_unlock(mutex); return 0; }

static inline int pthread_cond_init(pthread_cond_t *const cond, const void *const attr) {
    (void)attr;
    cond->seq = 0;
    return 0;
}
static inline int pthread_cond_destroy(pthread_cond_t *const cond) { (void)cond; return 0; }
static inline int pthread_cond_wait(pthread_cond_t *const cond, pthread_mutex_t *const mutex) {
    aom_hirav_cond_wait(cond, mutex);
    return 0;
}
static inline int pthread_cond_signal(pthread_cond_t *const cond) { aom_hirav_cond_wake(cond, 0); return 0; }
static inline int pthread_cond_broadcast(pthread_cond_t *const cond) { aom_hirav_cond_wake(cond, 1); return 0; }

/* (aom_ports/aom_once.h's, where it is not Hira-V's: hirav keeps no once flag -- README.hira-v.md, "Pure") */
static inline int pthread_once(pthread_once_t *const once, void (*const fn)(void)) {
    if (!once->done) { fn(); once->done = 1; }
    return 0;
}

#endif /* AOM_HIRAV_PTHREAD_H */
