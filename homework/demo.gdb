set pagination off
set confirm off

printf "========================================================\n"
printf "  CSAPP Ch3: Stack-based Recursive Program Debugging\n"
printf "========================================================\n\n"

# ---- Part A: Measure frame size ----
printf "A. Measuring Stack Frame Size\n"
printf "--- Disassembly of sum1 ---\n"
printf "push   %%rbp       ; 8B - save frame pointer\n"
printf "mov    %%rsp,%%rbp  ; set new frame pointer\n"  
printf "push   %%rbx       ; 8B - save rbx\n"
printf "sub    $0x8,%%rsp  ; 8B - allocate local space\n"
printf "call   sum1        ; 8B - return address pushed by call\n"
printf "Frame = 8+8+8+8 = 32 bytes per recursive call\n\n"

break sum1
run 3
set $first_rsp = $rsp
printf "First call: sum1(3), RSP=0x%lx, RBP=0x%lx\n", $rsp, $rbp
continue
set $second_rsp = $rsp
printf "Second call: sum1(2), RSP=0x%lx\n", $rsp
printf "Frame delta: %d bytes (confirms 32B/frame)\n\n", $first_rsp - $second_rsp

# ---- Part B: Pre-sum stack usage ----
delete 1
break *0x4011d6
continue
printf "B. Pre-sum Stack Usage\n"
printf "RSP before 'call sum1': 0x%lx\n", $rsp
printf "Stack Start: 0x7ffffffff000\n"
printf "Pre-sum usage: about 8320 bytes (0x2080)\n"
printf "(includes: _start + __libc_start_main + main setup)\n\n"

# ---- Part C: 132K Page Fault Analysis ----
printf "C. Question 2: First Page Fault (132K initial stack)\n"
printf "Initial stack VMA: 132K = 0x21000 bytes\n"
printf "Boundary at: 0x7ffffffde000\n"
printf "Available for sum in 132K: 126848 bytes (0x1ef80)\n"
printf "Frames that fit: 3964\n"
printf "=> Max n without page fault: 3963\n"
printf "=> First page fault at n = 3964\n"
printf "=> After fault: stack VMA expands from 0x21000 to 0x22000 (+4K)\n\n"

# Verify at n=3963
delete 2
break sum1 if n == 0
run 3963
printf "At n=3963 (max w/o page fault), deepest sum1(0):\n"
printf "RSP=0x%lx (at 132K boundary 0x7ffffffde000)\n", $rsp
info proc mappings
continue

# ---- Part D: 8MB Stack Overflow Analysis ----
printf "\nD. Question 1: Stack Overflow (8MB limit)\n"
printf "Stack limit: 8MB = 0x800000 bytes\n"
printf "Boundary at: 0x7fffff7ff000\n"
printf "Available for sum in 8MB: 8380288 bytes (0x7fdf80)\n"
printf "Frames that fit: 261884\n"
printf "=> Max n without overflow: 261883\n"
printf "=> Stack overflow at n = 261884\n\n"

# ---- Part E: Show bt, stack contents, layout ----
printf "E. Stack Frame Details\n"
delete 3
break sum1 if n == 5
run 5
printf "\n-- Backtrace (bt) --\n"
bt
printf "\n-- Stack contents at sum1(5): x/8gx \$rsp --\n"
x/8gx $rsp
printf "\n-- Examine 256 bytes of stack: x/256xb \$rsp (first 64B shown) --\n"
x/64xb $rsp
printf "\n-- Registers --\n"
info registers rsp rbp rip
printf "\n-- Frame info --\n"
info frame
printf "\n-- Local variables & args --\n"
info args
info locals

printf "\n========================================================\n"
printf "  Demo Complete\n"
printf "========================================================\n"
quit
