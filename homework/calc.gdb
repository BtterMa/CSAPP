set pagination off
set confirm off

break *0x4011d6
run 5
# rsp before sum1 call
set $rsp_pre = $rsp
printf "RSP before sum1 call: 0x%lx\n", $rsp_pre
printf "Stack top: 0x7ffffffff000\n"
set $used = 0x7ffffffff000 - $rsp_pre
printf "Pre-sum stack usage: %d bytes (0x%lx)\n", $used, $used
printf "\n"
printf "=== Frame size = 32 bytes ===\n"
printf "\n"
printf "--- Question 2: 132K initial stack ---\n"
set $avail_132k = 0x21000 - $used
printf "Available in 132K for sum: %d bytes (0x%lx)\n", $avail_132k, $avail_132k
set $frames_132k = $avail_132k / 32
printf "Complete frames that fit: %d\n", $frames_132k
printf "n = frames - 1 = %d (max n without page fault)\n", $frames_132k - 1
printf "n = %d triggers first page fault\n", $frames_132k
printf "\n"
printf "--- Question 1: 8MB total stack ---\n"
set $avail_8m = 0x800000 - $used
printf "Available in 8MB for sum: %d bytes (0x%lx, %d KB)\n", $avail_8m, $avail_8m, $avail_8m / 1024
set $frames_8m = $avail_8m / 32
printf "Complete frames that fit: %d\n", $frames_8m
printf "n = frames - 1 = %d (max n without overflow)\n", $frames_8m - 1
printf "n = %d triggers stack overflow\n", $frames_8m
quit
