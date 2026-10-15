set pagination off
set confirm off

break sum1
run 10
# At n=10
set $rsp_10 = $rsp
printf "n=10, rsp=0x%lx\n", $rsp_10
continue
# At n=9
set $rsp_9 = $rsp
printf "n=9, rsp=0x%lx\n", $rsp_9
printf "Delta (10->9): %d bytes\n", $rsp_10 - $rsp_9
continue
# At n=8
set $rsp_8 = $rsp
printf "n=8, rsp=0x%lx\n", $rsp_8
printf "Delta (9->8): %d bytes\n", $rsp_9 - $rsp_8
quit
