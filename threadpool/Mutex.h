// $Id: Mutex.h,v 23b46739a27e 2009/02/27 15:25:22 oliver $
// Copyright (c) 2009 Oliver Lau <oliver@von-und-fuer-lau.de>
// Alle Rechte vorbehalten.


#ifndef __THREADPOOL_MUTEX_H_
#define __THREADPOOL_MUTEX_H_

#include <pthread.h>
#include <cerrno>


class Mutex {
    friend class WaitCondition;

public:
    inline explicit Mutex(void)
    {
        pthread_mutex_init(&mtx, NULL);
    }

    inline ~Mutex()
    {
        int rc = tryLock();
        while (rc == EBUSY)
            rc = tryLock();
        if (rc == 0)
            pthread_mutex_unlock(&mtx);
        pthread_mutex_destroy(&mtx);
    }

    inline void lock(void)
    {
        pthread_mutex_lock(&mtx);
    }

    inline void unlock(void)
    {
        pthread_mutex_unlock(&mtx);
    }

    inline int tryLock(void)
    {
        return pthread_mutex_trylock(&mtx);
    }

private:
    pthread_mutex_t mtx;
};

#endif // __THREADPOOL_MUTEX_H_
