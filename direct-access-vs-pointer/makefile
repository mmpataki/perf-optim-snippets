perf: all
	perf stat ./with_pointer
	perf stat ./with_object

debug: perf
	objdump --disassemble=bench ./with_pointer
	objdump --disassemble=bench ./with_object

all: with_pointer with_object

with_pointer: with_pointer_lib
	gcc -o with_pointer -DWITH_POINTER with_pointer.o common.c

with_object: with_object_lib
	gcc -o with_object  -DWITH_OBJECT  with_object.o  common.c

with_pointer_lib:
	gcc -c -O3 with_pointer.c

with_object_lib:
	gcc -c -O3 with_object.c
