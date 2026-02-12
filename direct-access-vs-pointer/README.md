```bash
$ make debug
gcc -c -O3 with_pointer.c
gcc -o with_pointer -DWITH_POINTER with_pointer.o common.c
gcc -c -O3 with_object.c
gcc -o with_object  -DWITH_OBJECT  with_object.o  common.c
perf stat ./with_pointer

 Performance counter stats for './with_pointer':

          4,439.96 msec task-clock                       #    0.999 CPUs utilized             
                83      context-switches                 #   18.694 /sec                      
                 1      cpu-migrations                   #    0.225 /sec                      
                54      page-faults                      #   12.162 /sec                      
    23,032,931,262      instructions                     #    2.00  insn per cycle            
    11,516,130,938      cycles                           #    2.594 GHz                       
     5,005,531,913      branches                         #    1.127 G/sec                     
           111,329      branch-misses                    #    0.00% of all branches           

       4.442886526 seconds time elapsed

       4.439736000 seconds user
       0.000999000 seconds sys


perf stat ./with_object

 Performance counter stats for './with_object':

          3,682.67 msec task-clock                       #    1.000 CPUs utilized             
                13      context-switches                 #    3.530 /sec                      
                 0      cpu-migrations                   #    0.000 /sec                      
                54      page-faults                      #   14.663 /sec                      
    22,025,027,847      instructions                     #    2.31  insn per cycle            
     9,552,511,375      cycles                           #    2.594 GHz                       
     5,004,168,694      branches                         #    1.359 G/sec                     
            76,469      branch-misses                    #    0.00% of all branches           

       3.683377486 seconds time elapsed

       3.682325000 seconds user
       0.001000000 seconds sys


objdump --disassemble=bench ./with_pointer

./with_pointer:     file format elf64-x86-64


Disassembly of section .init:

Disassembly of section .plt:

Disassembly of section .plt.got:

Disassembly of section .plt.sec:

Disassembly of section .text:

0000000000001150 <bench>:
    1150:	f3 0f 1e fa          	endbr64
    1154:	48 83 ec 08          	sub    $0x8,%rsp
    1158:	48 8b 17             	mov    (%rdi),%rdx
    115b:	31 c0                	xor    %eax,%eax
    115d:	ff 52 08             	call   *0x8(%rdx)
    1160:	48 98                	cltq
    1162:	48 01 05 af 2e 00 00 	add    %rax,0x2eaf(%rip)        # 4018 <sum>
    1169:	48 83 c4 08          	add    $0x8,%rsp
    116d:	c3                   	ret

Disassembly of section .fini:
objdump --disassemble=bench ./with_object

./with_object:     file format elf64-x86-64


Disassembly of section .init:

Disassembly of section .plt:

Disassembly of section .plt.got:

Disassembly of section .plt.sec:

Disassembly of section .text:

0000000000001150 <bench>:
    1150:	f3 0f 1e fa          	endbr64
    1154:	48 83 ec 08          	sub    $0x8,%rsp
    1158:	31 c0                	xor    %eax,%eax
    115a:	ff 57 08             	call   *0x8(%rdi)
    115d:	48 98                	cltq
    115f:	48 01 05 b2 2e 00 00 	add    %rax,0x2eb2(%rip)        # 4018 <sum>
    1166:	48 83 c4 08          	add    $0x8,%rsp
    116a:	c3                   	ret

Disassembly of section .fini:
```
