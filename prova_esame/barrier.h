#ifndef BARRIER_H
#define BARRIER_H

void barrier_init(int count);
void barrier_wait();
void barrier_destroy();

#endif
