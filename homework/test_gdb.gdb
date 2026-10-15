set pagination off
set confirm off

# Break at sum1 entry to see initial rsp
break sum1
run 5

# Print rsp to understand frame size
info registers rsp rbp

# Step through one recursive call to measure frame delta
# Record rsp at n=5
set $rsp_at_5 = $rsp
continue
# Now at n=4
set $rsp_at_4 = $rsp
printf "Frame delta: %d (0x%x)\n", $rsp_at_5 - $rsp_at_4, $rsp_at_5 - $rsp_at_4

# Also break at main to see rsp before sum1 call
delete 1
break *0x4011d6
continue
info registers rsp rbp
printf "RSP before call sum1: 0x%lx\n", $rsp
quit
