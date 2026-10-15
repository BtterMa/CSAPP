set pagination off
set confirm off

# 在 sum 入口处设置断点
break sum1
run 261884
# 查看栈指针和帧指针
info registers rsp rbp
# 查看当前栈映射
info proc mappings
# 继续执行到结束
continue
quit
