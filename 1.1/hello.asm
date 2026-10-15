section .data
    msg db  'Hello World!', 0xA  ; 字符串 + 换行
    len equ $ - msg              ; 字符串长度

section .text
    global _start

_start:
    ; 输出字符串
    mov eax, 4      ; 系统调用号 write
    mov ebx, 1      ; 标准输出
    mov ecx, msg    ; 字符串地址
    mov edx, len    ; 长度
    int 0x80        ; 调用内核

    ; 退出程序
    mov eax, 1
    mov ebx, 0
    int 0x80