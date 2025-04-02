link: https://downloads.openwrt.org/releases/23.05.3/targets/bcm27xx/bcm2711/openwrt-sdk-23.05.3-bcm27xx-bcm2711_gcc-12.3.0_musl.Linux-x86_64.tar.xz
feed config src-link skps /home/student-pl/Pulpit/lab/WZ_W03_przyklady/demo1_owrt_pkg
./scripts/remote-gdb 10.42.0.188:9000 ./build_dir/target-aarch64_cortex-a72_musl/buggy-1.0/.pkgdir/buggy/user/bin/bug1

(gdb) watch i
Watchpoint 2: i
(gdb) display i
1: i = 3
(gdb) step
Single stepping until exit from function main,
which has no line number information.

Program received signal SIGSEGV, Segmentation fault.
0x00000000004004bc in main ()
1: i = 3
(gdb) backtrace

(gdb) next
8	in buggy/bug2.c
(gdb) next
7	in buggy/bug2.c
(gdb) next
8	in buggy/bug2.c
(gdb) print table
$1 = {0 <repeats 1000 times>}
(gdb) next
7	in buggy/bug2.c
(gdb) next
8	in buggy/bug2.c
(gdb) next
7	in buggy/bug2.c
(gdb) next
8	in buggy/bug2.c
(gdb) pritn table
Undefined command: "pritn".  Try "help".
(gdb) print table
$2 = {0, 1, 2, 0 <repeats 997 times>}
(gdb) display table
1: table = {0, 1, 2, 0 <repeats 997 times>}
(gdb) next
7	in buggy/bug2.c
1: table = {0, 1, 2, 3, 0 <repeats 996 times>}
(gdb) next
8	in buggy/bug2.c
1: table = {0, 1, 2, 3, 0 <repeats 996 times>}
(gdb) nexr
Undefined command: "nexr".  Try "help".
(gdb) nexr
Undefined command: "nexr".  Try "help".
(gdb) next
7	in buggy/bug2.c
1: table = {0, 1, 2, 3, 4, 0 <repeats 995 times>}
(gdb) next
8	in buggy/bug2.c
1: table = {0, 1, 2, 3, 4, 0 <repeats 995 times>}
(gdb) next
7	in buggy/bug2.c
1: table = {0, 1, 2, 3, 4, 5, 0 <repeats 994 times>}
(gdb) next
8	in buggy/bug2.c
1: table = {0, 1, 2, 3, 4, 5, 0 <repeats 994 times>}
(gdb) backtrace
#0  main () at buggy/bug2.c:8
(gdb) continue
Continuing.

Program received signal SIGSEGV, Segmentation fault.
main () at buggy/bug2.c:8
8	in buggy/bug2.c
1: table = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197, 198, 199...}
(gdb) backtrace
#0  main () at buggy/bug2.c:8
(gdb) info
List of info subcommands:

(gdb) brea 8    
Breakpoint 2 at 0x4004c4: file buggy/bug2.c, line 8.
(gdb) continue 
Continuing.

Breakpoint 2, main () at buggy/bug2.c:8
8	in buggy/bug2.c
(gdb) continue 
Continuing.

Breakpoint 2, main () at buggy/bug2.c:8
8	in buggy/bug2.c
(gdb) continue 
Continuing.

Breakpoint 2, main () at buggy/bug2.c:8
8	in buggy/bug2.c
(gdb) print table
$1 = {0, 1, 0 <repeats 998 times>}

(gdb) watch s1
Watchpoint 2: s1
(gdb) watch s2
Watchpoint 3: s2
(gdb) continue
Continuing.

Watchpoint 2: s1

Old value = "012345678"
New value = "@12345678"
main () at buggy/bug3.c:12
12	in buggy/bug3.c
(gdb) continue
Continuing.

Watchpoint 2: s1

Old value = "@12345678"
New value = "@A2345678"
main () at buggy/bug3.c:12
12	in buggy/bug3.c
(gdb) continue
Continuing.

Watchpoint 2: s1

Old value = "@A2345678"
New value = "@AB345678"
main () at buggy/bug3.c:12
12	in buggy/bug3.c
(gdb) continue
Continuing.

Watchpoint 2: s1

Old value = "@AB345678"
New value = "@ABC45678"
main () at buggy/bug3.c:12
12	in buggy/bug3.c
(gdb) continue
Continuing.

Watchpoint 2: s1

Old value = "@ABC45678"
New value = "@ABCD5678"
main () at buggy/bug3.c:12
12	in buggy/bug3.c
(gdb) continue
Continuing.

Watchpoint 2: s1

Old value = "@ABCD5678"
New value = "@ABCDE678"
main () at buggy/bug3.c:12
12	in buggy/bug3.c
(gdb) continue
Continuing.

Watchpoint 2: s1

Old value = "@ABCDE678"
New value = "@ABCDEF78"
main () at buggy/bug3.c:12
12	in buggy/bug3.c
(gdb) continue
Continuing.

Watchpoint 2: s1

Old value = "@ABCDEF78"
New value = "@ABCDEFG8"
main () at buggy/bug3.c:12
12	in buggy/bug3.c
(gdb) continue
Continuing.

Watchpoint 2: s1

Old value = "@ABCDEFG8"
New value = "@ABCDEFGH"
main () at buggy/bug3.c:12
12	in buggy/bug3.c
(gdb) continue
Continuing.

Watchpoint 2: s1

Old value = "@ABCDEFGH"
New value = "@ABCDEFGHI"
main () at buggy/bug3.c:12
12	in buggy/bug3.c


(gdb) info frame 
Stack level 0, frame at 0x7ffffffd60:
 pc = 0x40051c in main (buggy/bug3.c:12); saved pc = 0x7ff7f822d8
 source language c.
 Arglist at 0x7ffffffd50, args: 
 Locals at 0x7ffffffd50, Previous frame's sp is 0x7ffffffd60
 Saved registers:
  x29 at 0x7ffffffd50, x30 at 0x7ffffffd58
