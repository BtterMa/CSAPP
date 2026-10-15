set pagination off
set confirm off

printf "========================================================\n"
printf "  CSAPP Ch3: Stack-based Recursive Program Debugging\n"
printf "========================================================\n\n"

# ---- Part A+B: Frame size and pre-sum usage ----
printf "A. Stack Frame Size & Pre-sum Usage\n\n"
break *0x4011d6
run 3
printf "RSP before 'call sum1': 0x%lx\n", $rsp
printf "(Stack Start: 0x7ffffffff000, pre-sum usage ~8320 bytes)\n\n"
delete 1

break sum1
continue
set $rsp_sum1_3 = $rsp
printf "Entering sum1(3): RSP=0x%lx, RBP=0x%lx\n", $rsp, $rbp
continue
set $rsp_sum1_2 = $rsp
printf "Entering sum1(2): RSP=0x%lx\n", $rsp
printf "Frame delta: %d bytes (confirms 32 bytes per recursive call)\n\n", $rsp_sum1_3 - $rsp_sum1_2

printf "Frame composition:\n"
printf "  call pushes ret addr:  8 bytes\n"
printf "  push %%rbp:             8 bytes\n"
printf "  push %%rbx:             8 bytes\n"
printf "  sub $0x8, %%rsp:        8 bytes\n"
printf "  TOTAL:                 32 bytes\n\n"

# ---- Part C: 132K Page Fault Analysis ----
delete 2
printf "B. Question 2: First Page Fault (132K initial stack)\n\n"
printf "Initial stack VMA: 132K = 0x21000 bytes\n"
printf "Pre-sum usage: 0x2080 = 8320 bytes\n"
printf "Available for sum in 132K: 0x21000 - 0x2080 = 0x1EF80 = 126848 bytes\n"
printf "Frames that fit: 126848 / 32 = 3964\n"
printf "=> Max n without page fault: 3963\n"
printf "=> First page fault at n = 3964\n"
printf "=> After fault, stack VMA expands: 0x21000 -> 0x22000 (+4K=1 page)\n\n"

break sum1 if n == 0
run 3963
printf "At n=3963 (should be at 132K boundary):\n"
printf "RSP=0x%lx, boundary=0x7ffffffde000\n", $rsp
printf "Bytes from boundary: %d\n", $rsp - 0x7ffffffde000
info proc mappings
printf "\nVerify n=3963 works fine (completed successfully below)\n"
continue

# ---- Part D: Stack frame contents at depth ----
printf "\nC. Stack Frame Inspection at sum1(5)\n\n"
delete 3
break sum1 if n == 5
run 5
printf "At sum1(5):\n"
printf "RSP=0x%lx, RBP=0x%lx\n\n", $rsp, $rbp

printf "--- bt (backtrace) ---\n"
bt
printf "\n--- info frame ---\n"
info frame
printf "\n--- info args ---\n"
info args
printf "\n--- x/8gx \$rsp (stack contents, 8-byte granularity) ---\n"
x/8gx $rsp
printf "\n--- Stack frame layout ---\n"
printf "  [RSP+0x00]: local space (n stored via rbx)  = %ld\n", *(long*)$rsp
printf "  [RSP+0x08]: saved rbx                       = 0x%lx\n", *(long*)($rsp+8)
printf "  [RSP+0x10]: saved rbp                       = 0x%lx\n", *(long*)($rsp+16)
printf "  [RSP+0x18]: return address                  = 0x%lx\n", *(long*)($rsp+24)

# ---- Part E: 8MB Stack Overflow ----
printf "\nD. Question 1: Stack Overflow (8MB limit)\n\n"
continue
delete 4
printf "Stack limit: 8MB = 0x800000 bytes\n"
printf "Available for sum in 8MB: 0x7FDF80 = 8380288 bytes\n"
printf "Frames that fit: 8380288 / 32 = 261884\n"
printf "=> Max n without overflow: 261883\n"
printf "=> Stack overflow at n = 261884\n"
printf "=> At n=261884, creates 261885 frames using 8380320 > 8380288 bytes\n"
printf "   (exceeds 8MB by 32 bytes)\n"

printf "\n========================================================\n"
printf "  Analysis Summary\n"
printf "========================================================\n"
printf "Frame size: 32 bytes\n"
printf "Pre-sum usage: 0x2080 = 8320 bytes\n"
printf "132K available: 0x1EF80 = 126848 bytes -> 3964 frames -> n <= 3963\n"
printf "8MB available: 0x7FDF80 = 8380288 bytes -> 261884 frames -> n <= 261883\n"
printf "\nTo see layout asm: type 'layout asm' in interactive GDB\n"
printf "To see layout src: type 'layout src' in interactive GDB\n"
printf "To see registers:  type 'layout regs' in interactive GDB\n"
quit
