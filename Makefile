CC = gcc
CFLAGS = -fopenmp
TARGETS = 01_hello_world 02_parallel_for 03_sections 04_reduction 05_synchronization

all: $(TARGETS)

01_hello_world: 01_hello_world.c
	$(CC) $(CFLAGS) -o 01_hello_world 01_hello_world.c

02_parallel_for: 02_parallel_for.c
	$(CC) $(CFLAGS) -o 02_parallel_for 02_parallel_for.c

03_sections: 03_sections.c
	$(CC) $(CFLAGS) -o 03_sections 03_sections.c

04_reduction: 04_reduction.c
	$(CC) $(CFLAGS) -o 04_reduction 04_reduction.c

05_synchronization: 05_synchronization.c
	$(CC) $(CFLAGS) -o 05_synchronization 05_synchronization.c

clean:
	rm -f $(TARGETS)
