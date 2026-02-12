```bash
$ make debug

gcc -c -O3 with_pointer.c
gcc -o with_pointer -DWITH_POINTER with_pointer.o common.c
gcc -c -O3 with_object.c
gcc -o with_object  -DWITH_OBJECT  with_object.o  common.c
perf stat ./with_pointer

 Performance counter stats for './with_pointer':

          3,978.11 msec task-clock                       #    1.000 CPUs utilized             
                12      context-switches                 #    3.017 /sec                      
                 0      cpu-migrations                   #    0.000 /sec                      
                54      page-faults                      #   13.574 /sec                      
    23,027,406,065      instructions                     #    2.24  insn per cycle            
    10,301,259,578      cycles                           #    2.589 GHz                       
     5,004,543,024      branches                         #    1.258 G/sec                     
            83,451      branch-misses                    #    0.00% of all branches           

       3.978852702 seconds time elapsed

       3.977789000 seconds user
       0.000999000 seconds sys


perf stat ./with_object

 Performance counter stats for './with_object':

          3,704.24 msec task-clock                       #    0.997 CPUs utilized             
               460      context-switches                 #  124.182 /sec                      
                 0      cpu-migrations                   #    0.000 /sec                      
                54      page-faults                      #   14.578 /sec                      
    22,044,753,041      instructions                     #    2.30  insn per cycle            
     9,603,724,449      cycles                           #    2.593 GHz                       
     5,007,782,389      branches                         #    1.352 G/sec                     
           170,236      branch-misses                    #    0.00% of all branches           

       3.715733971 seconds time elapsed

       3.702549000 seconds user
       0.001994000 seconds sys


objdump --disassemble=main ./with_pointer

./with_pointer:     file format elf64-x86-64


Disassembly of section .init:

Disassembly of section .plt:

Disassembly of section .plt.got:

Disassembly of section .plt.sec:

Disassembly of section .text:

000000000000118a <main>:
    118a:	f3 0f 1e fa          	endbr64
    118e:	55                   	push   %rbp
    118f:	48 89 e5             	mov    %rsp,%rbp
    1192:	48 83 ec 40          	sub    $0x40,%rsp
    1196:	64 48 8b 04 25 28 00 	mov    %fs:0x28,%rax
    119d:	00 00 
    119f:	48 89 45 f8          	mov    %rax,-0x8(%rbp)
    11a3:	31 c0                	xor    %eax,%eax
    11a5:	66 0f ef c0          	pxor   %xmm0,%xmm0
    11a9:	0f 29 45 e0          	movaps %xmm0,-0x20(%rbp)
    11ad:	66 0f d6 45 f0       	movq   %xmm0,-0x10(%rbp)
    11b2:	48 8d 05 b5 ff ff ff 	lea    -0x4b(%rip),%rax        # 116e <summer>
    11b9:	48 89 45 e8          	mov    %rax,-0x18(%rbp)
    11bd:	48 8d 45 e0          	lea    -0x20(%rbp),%rax
    11c1:	48 89 45 d0          	mov    %rax,-0x30(%rbp)
    11c5:	c7 45 d8 0c 00 00 00 	movl   $0xc,-0x28(%rbp)
    11cc:	48 c7 45 c8 00 00 00 	movq   $0x0,-0x38(%rbp)
    11d3:	00 
    11d4:	eb 11                	jmp    11e7 <main+0x5d>
    11d6:	48 8d 45 d0          	lea    -0x30(%rbp),%rax
    11da:	48 89 c7             	mov    %rax,%rdi
    11dd:	e8 6e ff ff ff       	call   1150 <bench>
    11e2:	48 83 45 c8 01       	addq   $0x1,-0x38(%rbp)
    11e7:	48 81 7d c8 ff c9 9a 	cmpq   $0x3b9ac9ff,-0x38(%rbp)
    11ee:	3b 
    11ef:	7e e5                	jle    11d6 <main+0x4c>
    11f1:	b8 00 00 00 00       	mov    $0x0,%eax
    11f6:	48 8b 55 f8          	mov    -0x8(%rbp),%rdx
    11fa:	64 48 2b 14 25 28 00 	sub    %fs:0x28,%rdx
    1201:	00 00 
    1203:	74 05                	je     120a <main+0x80>
    1205:	e8 46 fe ff ff       	call   1050 <__stack_chk_fail@plt>
    120a:	c9                   	leave
    120b:	c3                   	ret

Disassembly of section .fini:
objdump --disassemble=main ./with_object

./with_object:     file format elf64-x86-64


Disassembly of section .init:

Disassembly of section .plt:

Disassembly of section .plt.got:

Disassembly of section .plt.sec:

Disassembly of section .text:

0000000000001187 <main>:
    1187:	f3 0f 1e fa          	endbr64
    118b:	55                   	push   %rbp
    118c:	48 89 e5             	mov    %rsp,%rbp
    118f:	48 83 ec 60          	sub    $0x60,%rsp
    1193:	64 48 8b 04 25 28 00 	mov    %fs:0x28,%rax
    119a:	00 00 
    119c:	48 89 45 f8          	mov    %rax,-0x8(%rbp)
    11a0:	31 c0                	xor    %eax,%eax
    11a2:	66 0f ef c0          	pxor   %xmm0,%xmm0
    11a6:	0f 29 45 b0          	movaps %xmm0,-0x50(%rbp)
    11aa:	66 0f d6 45 c0       	movq   %xmm0,-0x40(%rbp)
    11af:	48 8d 05 b5 ff ff ff 	lea    -0x4b(%rip),%rax        # 116b <summer>
    11b6:	48 89 45 b8          	mov    %rax,-0x48(%rbp)
    11ba:	48 8b 45 b0          	mov    -0x50(%rbp),%rax
    11be:	48 8b 55 b8          	mov    -0x48(%rbp),%rdx
    11c2:	48 89 45 d0          	mov    %rax,-0x30(%rbp)
    11c6:	48 89 55 d8          	mov    %rdx,-0x28(%rbp)
    11ca:	48 8b 45 c0          	mov    -0x40(%rbp),%rax
    11ce:	48 89 45 e0          	mov    %rax,-0x20(%rbp)
    11d2:	c7 45 e8 0c 00 00 00 	movl   $0xc,-0x18(%rbp)
    11d9:	48 c7 45 a8 00 00 00 	movq   $0x0,-0x58(%rbp)
    11e0:	00 
    11e1:	eb 11                	jmp    11f4 <main+0x6d>
    11e3:	48 8d 45 d0          	lea    -0x30(%rbp),%rax
    11e7:	48 89 c7             	mov    %rax,%rdi
    11ea:	e8 61 ff ff ff       	call   1150 <bench>
    11ef:	48 83 45 a8 01       	addq   $0x1,-0x58(%rbp)
    11f4:	48 81 7d a8 ff c9 9a 	cmpq   $0x3b9ac9ff,-0x58(%rbp)
    11fb:	3b 
    11fc:	7e e5                	jle    11e3 <main+0x5c>
    11fe:	b8 00 00 00 00       	mov    $0x0,%eax
    1203:	48 8b 55 f8          	mov    -0x8(%rbp),%rdx
    1207:	64 48 2b 14 25 28 00 	sub    %fs:0x28,%rdx
    120e:	00 00 
    1210:	74 05                	je     1217 <main+0x90>
    1212:	e8 39 fe ff ff       	call   1050 <__stack_chk_fail@plt>
    1217:	c9                   	leave
    1218:	c3                   	ret

Disassembly of section .fini:
```