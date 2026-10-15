set pagination off
set confirm off

# Break at main, just before calling sum1
break *0x4011d6
run 5
info registers rsp rbp
printf "RSP before call sum1: 0x%lx\n", $rsp

# Now check stack info
info proc mappings
printf "\nStack top (high addr): 0x7ffffffff000\n"
printf "RSP before sum1: 0x%lx\n", $rsp
printf "Pre-sum stack usage: %d bytes (0x%x)\n", 0x7ffffffff000 - $rsp, 0x7ffffffff000 - $rsp
printf "Stack remaining to 8MB limit (approx): %d bytes (%d KB)\n", 0x800000 - (0x7ffffffff000 - $rsp), (0x800000 - (0x7ffffffff000 - $rsp)) / 1024
printf "Stack remaining in initial 132K: %d bytes\n", 0x21000 - (0x7ffffffff000 - $rsp)

# Now calculate frames
set $avail_8m = 0x800000 - (0x7ffffffff000 - $rsp)
set $avail_132k = 0x21000 - (0x7ffffffff000 - $rsp)
printf "Frames that fit in 8MB: %d\n", $avail_8m / 32
printf "Frames that fit in 132K: %d\n", $avail_132k / 32
printf "n for 8MB overflow (approx): %d\n", ($avail_8m / 32) - 1
printf "n for 132K page fault (approx): %d\n", ($avail_132k / 32) - 1

quit
