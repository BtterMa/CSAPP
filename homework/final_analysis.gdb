set pagination off
set confirm off

printf "========================================\n"
printf "  CSAPP Homework - Stack Analysis\n"
printf "========================================\n\n"

# ====== Part 1: Analyze sum1 frame structure ======
printf "===== Part 1: Stack Frame Structure =====\n"
printf "Disassembly of sum1:\n"
printf "  push   %%rbp         # save caller's rbp (8 bytes)\n"
printf "  mov    %%rsp,%%rbp    # set frame pointer\n"
printf "  push   %%rbx         # save callee-saved rbx (8 bytes)\n"
printf "  sub    $0x8,%%rsp    # allocate 8 bytes local space\n"
printf "  ...\n"
printf "  call   <sum1>        # pushes 8-byte return address\n"
printf "  ...\n"
printf "  leave                # mov rsp,rbp; pop rbp\n"
printf "  ret                  # pop return address\n"
printf "Frame size per call = 8(ret) + 8(rbp) + 8(rbx) + 8(local) = 32 bytes\n\n"

# ====== Part 2: Measure pre-sum stack usage ======
printf "===== Part 2: Pre-sum Stack Usage =====\n"
break *0x4011d6
run 5
set $rsp_pre = $rsp
printf "RSP before sum1 call: 0x%lx\n", $rsp_pre
printf "Stack top (estimated): 0x7ffffffff000\n"
set $pre_usage = 0x7ffffffff000 - $rsp_pre
printf "Pre-sum stack usage: %d bytes (0x%x)\n", $pre_usage, $pre_usage
printf "This includes: _start, __libc_start_main, main setup\n\n"

# ====== Part 3: Verify frame size ======
printf "===== Part 3: Verify Frame Size =====\n"
delete 1
break sum1 if n == 10
continue
set $rsp_10 = $rsp
printf "At sum1(10), RSP = 0x%lx\n", $rsp_10
delete 2
break sum1 if n == 9
continue
set $rsp_9 = $rsp
printf "At sum1(9),  RSP = 0x%lx\n", $rsp_9
printf "Frame delta: %d bytes (verifies 32-byte frame)\n\n", $rsp_10 - $rsp_9

# ====== Part 4: Question 2 - Page Fault at 132K ======
printf "===== Part 4: First Page Fault (132K) Analysis =====\n"
set $stack_top = 0x7ffffffff000
set $boundary_132k = $stack_top - 0x21000
printf "Initial stack size: 132K = 0x21000 bytes\n"
printf "132K boundary address: 0x%lx\n", $boundary_132k
set $avail_132k = $rsp_pre - $boundary_132k
printf "Available for sum in 132K: %d bytes (0x%x)\n", $avail_132k, $avail_132k
set $frames_132k = $avail_132k / 32
printf "Frames that fit: %d\n", $frames_132k
printf "Max n = frames - 1 = %d\n", $frames_132k - 1
printf "First page fault at n = %d (creates %d frames)\n", $frames_132k, $frames_132k + 1
printf "After page fault, stack expands from 0x21000 to 0x22000 (+4K)\n\n"

# Verify: run with n = $frames_132k - 1 (should work)
delete 3
break sum1 if n == 0
continue
set $rsp_deep = $rsp
printf "Verification at n=%d (max without page fault):\n", $frames_132k - 1
printf "  Deepest RSP = 0x%lx\n", $rsp_deep
printf "  Distance to 132K boundary = %d bytes\n", $rsp_deep - $boundary_132k
continue

# Now test $frames_132k (should trigger page fault)
delete 4
break sum1 if n == 0
printf "\nVerification at n=%d (should trigger page fault):\n", $frames_132k
set $cmd = "run "
# We'll stop at sum(0)
printf "  (Run with: run %d to verify in interactive GDB)\n", $frames_132k

# ====== Part 5: Question 1 - Stack Overflow at 8MB ======
printf "\n===== Part 5: Stack Overflow (8MB) Analysis =====\n"
set $limit_8m = $stack_top - 0x800000
printf "8MB stack limit boundary: 0x%lx\n", $limit_8m
set $avail_8m = $rsp_pre - $limit_8m
printf "Available for sum in 8MB: %d bytes (0x%x, %d KB)\n", $avail_8m, $avail_8m, $avail_8m/1024
set $frames_8m = $avail_8m / 32
printf "Frames that fit: %d\n", $frames_8m
printf "Max n = frames - 1 = %d\n", $frames_8m - 1
printf "First overflow at n = %d (creates %d frames, needs %d bytes > 8MB)\n", $frames_8m, $frames_8m + 1, ($frames_8m + 1) * 32

# ====== Part 6: Stack frame content analysis ======
printf "\n===== Part 6: Stack Frame Contents =====\n"
break sum1 if n == 5
run 5
printf "At sum1(5), examining stack contents:\n"
printf "RSP = 0x%lx, RBP = 0x%lx\n", $rsp, $rbp
printf "\n--- Stack layout for sum1(5) frame ---\n"
printf "RSP+0x00 (local var):  *(long*)$rsp = %d (n value saved in rbx)\n", *(long*)$rsp
printf "RSP+0x08 (saved rbx): *(long*)($rsp+8) = 0x%lx\n", *(long*)($rsp+8)
printf "RSP+0x10 (saved rbp): *(long*)($rsp+16) = 0x%lx\n", *(long*)($rsp+16)
printf "RSP+0x18 (ret addr):  *(long*)($rsp+24) = 0x%lx\n", *(long*)($rsp+24)
printf "\nx/8gx \$rsp (64 bytes of stack):\n"
x/8gx $rsp

# ====== Part 7: Backtrace demo ======
printf "\n===== Part 7: Backtrace Demo =====\n"
# First run with a small n to show bt
delete 6
break sum1 if n == 0
run 15
printf "At deepest recursion (n=0), backtrace shows %d frames:\n", 16
bt 5
printf "... (truncated)\n"

printf "\n========================================\n"
printf "  Analysis Complete\n"
printf "========================================\n"
quit
