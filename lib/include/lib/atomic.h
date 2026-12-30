#ifndef _AMAO_ATOMIC_H_
#define _AMAO_ATOMIC_H_

#define ATOMIC_LOAD(p)     __atomic_load_n((p), __ATOMIC_RELAXED)
#define ATOMIC_STORE(p, v) __atomic_store_n((p), (v), __ATOMIC_RELAXED)

#endif
