set pagination off
set confirm off

# Test with n=3963 - check stack size at deepest recursion
break sum1 if n == 0
run 3963
printf "n=3963, at sum1(0) - deepest point:\n"
info registers rsp
info proc mappings
continue

# Now test with n=3964
delete 1
break sum1 if n == 0
run 3964
printf "\nn=3964, at sum1(0) - deepest point:\n"
info registers rsp
info proc mappings
continue
quit
