LIBS = -lm -fopenmp
INCS = -Iinc
CFLAGS = -O3 -Wall -Wno-unused-variable -Werror -fno-exceptions            \
-fstack-protector -Wl,-z,relro -Wl,-z,now -Wformat-security -Wpointer-arith \
-Winit-self -Wl,-O1 -Wl,--no-undefined -g -fopenmp
CC = gcc

SRCS = src/main.c src/mm.c src/mst.c src/heap/binary.c src/set/union_find.c src/mst/prim.c src/mst/kruskal.c src/mst/sollin.c src/mst/sollin_parallel.c
OBJS = src/main.o src/mm.o src/mst.o src/heap/binary.o src/set/union_find.o src/mst/prim.o src/mst/kruskal.o src/mst/sollin.o src/mst/sollin_parallel.o
TARGET = msthw2

# Default rule
default: $(TARGET)

# Linking rule
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDIR) $(LIBS)
ifdef NO_OBJS
	rm -f src/*.o
endif

# Compilation rules
src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@ $(INCS)

src/heap/%.o: src/heap/%.c
	$(CC) $(CFLAGS) -c $< -o $@ $(INCS)

src/mst/%.o: src/mst/%.c
	$(CC) $(CFLAGS) -c $< -o $@ $(INCS)

src/set/%.o: src/set/%.c
	$(CC) $(CFLAGS) -c $< -o $@ $(INCS)


# Clean rule
clean:
	rm -f $(OBJS) $(TARGET)

# Dependency generation
depend: $(SRCS)
	makedepend -- $(SRCS)


