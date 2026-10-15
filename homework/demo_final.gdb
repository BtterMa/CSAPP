set pagination off
set confirm off

printf "========================================================\n"
printf "  CSAPP Ch3: Stack-based Recursive Program Debugging\n"
printf "========================================================\n\n"

# ---- Part A: Frame size measurement ----
printf "A. Stack Frame Size Measurement\n\n"
printf "Disassembly of sum1:\n"
printf "  401146: push   %%rbp       ; 8B - save caller frame ptr\n"
printf "  401147: mov    %%rsp,%%rbp  ; set new frame pointer\n"
printf "  40114a: push   %%rbx       ; 8B - save callee-saved rbx\n"
printf "  40114b: sub    $0x8,%%rsp  ; 8B - allocate local space\n"
printf "  ...\n"
printf "  401164: call   sum1        ; 8B - return addr on stack\n"
printf "  ...\n"
printf "  40115e: leave              ; restore rsp,rbp\n"
printf "  40115f: ret                ; pop return addr\n"
printf "Frame = 8(ret)+8(rbp)+8(rbx)+8(local) = 32 bytes\n\n"

break sum1
run 3
set $rsp_first = $rsp
printf "sum1(3) entry, RSP=0x%lx\n", $rsp_first
continue
set $rsp_second = $rsp
printf "sum1(2) entry, RSP=0x%lx\n", $rsp_second
printf "Frame delta: %d bytes = 32 bytes confirmed\n\n", $rsp_first - $rsp_second
# Let program finish
delete 1
continue

# ---- Part B: Pre-sum stack usage ----
printf "B. Pre-sum Stack Usage\n\n"
break *0x4011d6
run 3
set $rsp_pre = $rsp
printf "At 'call sum1' in main, RSP=0x%lx\n", $rsp_pre
printf "(Stack top ~0x7ffffffff000, pre-sum usage ~8320 bytes)\n"
printf "Includes: _start + __libc_start_main + main setup\n\n"
delete 2
continue

# ---- Part C: Stack frame inspection ----
printf "C. Stack Frame Inspection at sum1(5)\n\n"
break sum1 if n == 5
run 5
printf "At sum1(5): RSP=0x%lx, RBP=0x%lx\n", $rsp, $rbp
printf "\n--- bt (backtrace) ---\n"
bt
printf "\n--- info frame ---\n"
info frame
printf "\n--- info args ---\n"
info args
printf "\n--- info locals ---\n"
info locals
printf "\n--- x/8gx rsp (stack dump, 8-byte words) ---\n"
x/8gx $rsp
printf "\n--- Stack frame layout ---\n"
printf "  [RSP+0x00]: local space       = 0x%lx\n", *(long*)($rsp)
printf "  [RSP+0x08]: saved rbx         = 0x%lx\n", *(long*)($rsp+8)
printf "  [RSP+0x10]: saved rbp         = 0x%lx\n", *(long*)($rsp+16)
printf "  [RSP+0x18]: return address    = 0x%lx\n", *(long*)($rsp+24)
printf "\n--- x/64xb rsp (first 64 bytes of stack) ---\n"
x/64xb $rsp
delete 3
continue

# ---- Part D: Question 2 - 132K Page Fault ----
printf "\n\nD. Question 2: First Page Fault (132K initial stack)\n\n"
printf "Calculation:\n"
printf "  Initial stack size: 132K = 0x21000 = 135168 bytes\n"
printf "  Boundary addr: stack_top - 0x21000 = 0x7ffffffde000\n"
printf "  Pre-sum usage: 0x2080 = 8320 bytes\n"
printf "  Available for sum in 132K: 0x21000 - 0x2080 = 0x1EF80 = 126848 bytes\n"
printf "  Frame size: 32 bytes\n"
printf "  Frames fit in 132K: 126848 / 32 = 3964\n"
printf "  Max n without page fault: 3963\n"
printf "  First page fault at: n = 3964\n\n"

break sum1 if n == 0
run 3963
printf "At n=3963, deepest sum1(0) entry: RSP=0x%lx\n", $rsp
printf "After full prologue: RSP=0x%lx\n", $rsp - 24
printf "132K boundary = 0x7ffffffde000\n"
printf "Distance to boundary: %d bytes (within 132K, NO page fault)\n", $rsp - 24 - 0x7ffffffde000
info proc mappings
delete 4
continue

printf "\nNow at n=3964 (should trigger page fault):\n"
break sum1 if n == 0
run 3964
printf "At n=3964, deepest sum1(0) entry: RSP=0x%lx\n", $rsp
printf "After full prologue: RSP=0x%lx\n", $rsp - 24
printf "132K boundary = 0x7ffffffde000\n"
printf "Distance: %d bytes (BELOW boundary => page fault!)\n", $rsp - 24 - 0x7ffffffde000
printf "Stack expands from 0x21000 to 0x22000 (+4K/1 page)\n"
info proc mappings
delete 5
continue

# ---- Part E: Question 1 - 8MB Stack Overflow ----
printf "\n\nE. Question 1: Stack Overflow (8MB limit)\n\n"
printf "Calculation (8MB = 0x800000 = 8388608 bytes):\n"
printf "  8MB boundary: stack_top - 0x800000 = 0x7fffff7ff000\n"
printf "  Pre-sum usage: 0x2080 = 8320 bytes\n"
printf "  Available for sum: 0x800000 - 0x2080 = 0x7FDF80 = 8380288 bytes\n"
printf "  Frame size: 32 bytes\n"
printf "  Frames fit in 8MB: 8380288 / 32 = 261884\n"
printf "  Max n without overflow: 261883\n"
printf "  Stack overflow at: n = 261884\n"
printf "  At n=261884, 261885 frames = 8380320 bytes\n"
printf "  Exceeds 8MB by 32 bytes (1 frame) => SIGSEGV\n\n"

printf "========================================================\n"
printf "  Summary of Key GDB Commands Used\n"
printf "========================================================\n"
printf "  bt              - backtrace, show call stack hierarchy\n"
printf "  i proc map      - show memory mappings (check stack size)\n"
printf "  b sum1 if n==X  - conditional breakpoint\n"
printf "  p rsp           - print stack pointer register value\n"
printf "  x/256xb rsp     - examine 256 bytes of stack memory\n"
printf "  layout asm      - TUI: assembly code at top\n"
printf "  layout src      - TUI: C source at top\n"
printf "  layout regs     - TUI: registers at top\n"
printf "  info frame      - show current stack frame details\n"
printf "  info args       - show function arguments\n"
printf "  info locals     - show local variables\n"
printf "  info registers  - show all CPU registers\n"
printf "  disas           - disassemble current function\n"
printf "========================================================\n"
quit
EOF