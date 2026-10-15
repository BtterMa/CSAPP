set pagination off
set confirm off

printf "========================================================\n"
printf "  Stack Overflow Analysis (8MB limit)\n"
printf "========================================================\n\n"

# Break at sum1 when n is small to see deep recursion via bt
break sum1 if n == 261880
run 261884
printf "At sum1(261880) - 4 frames before overflow boundary:\n"
printf "RSP=0x%lx\n", $rsp
printf "\n--- bt 10 (top 10 frames) ---\n"
bt 10
printf "\n--- info proc mappings (check stack size) ---\n"
info proc mappings
quit
