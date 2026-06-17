CC = gcc
NVCC = nvcc

SRCDIR = src

CFLAGS = -Wall -Wextra -O2 
PTHREAD_FLAGS = -pthread
OPENMP_FLAGS = -fopenmp 

TARGETS = pthreads cuda openmp sequencial checkerSimilarity checkerPSNR

all: $(TARGETS)

pthreads:
	$(CC) $(CFLAGS) -o $@ $(SRCDIR)/with_pthreads.c $(SRCDIR)/filters.c $(SRCDIR)/config.c $(SRCDIR)/image.c $(SRCDIR)/filtersforpthreads.c $(PTHREAD_FLAGS)

cuda:
	$(NVCC) -o $@ $(SRCDIR)/with_cuda.cu $(SRCDIR)/image.c $(SRCDIR)/config.c $(SRCDIR)/filtersforcuda.cu

openmp:
	$(CC) $(CFLAGS) $(OPENMP_FLAGS) -o $@ $(SRCDIR)/with_openmp.c $(SRCDIR)/filters.c $(SRCDIR)/config.c $(SRCDIR)/image.c $(SRCDIR)/filtersforopenmp.c

sequencial:
	$(CC) $(CFLAGS) -o $@ $(SRCDIR)/main.c $(SRCDIR)/image.c $(SRCDIR)/config.c $(SRCDIR)/filters.c

checkerSimilarity:
	$(CC) $(CFLAGS) -o $@ $(SRCDIR)/checker_similarity.c $(SRCDIR)/image.c

checkerPSNR:
	$(CC) $(CFLAGS) -o $@ $(SRCDIR)/checkerPSNR.c $(SRCDIR)/image.c

clean:
	rm -f $(TARGETS)

.PHONY: all clean