
var:     file format elf64-x86-64


Disassembly of section .init:

0000000000401000 <_init>:
  401000:	f3 0f 1e fa          	endbr64
  401004:	48 83 ec 08          	sub    $0x8,%rsp
  401008:	48 8b 05 d1 2f 00 00 	mov    0x2fd1(%rip),%rax        # 403fe0 <__gmon_start__@Base>
  40100f:	48 85 c0             	test   %rax,%rax
  401012:	74 02                	je     401016 <_init+0x16>
  401014:	ff d0                	call   *%rax
  401016:	48 83 c4 08          	add    $0x8,%rsp
  40101a:	c3                   	ret

Disassembly of section .plt:

0000000000401020 <.plt>:
  401020:	ff 35 ca 2f 00 00    	push   0x2fca(%rip)        # 403ff0 <_GLOBAL_OFFSET_TABLE_+0x8>
  401026:	ff 25 cc 2f 00 00    	jmp    *0x2fcc(%rip)        # 403ff8 <_GLOBAL_OFFSET_TABLE_+0x10>
  40102c:	0f 1f 40 00          	nopl   0x0(%rax)
  401030:	f3 0f 1e fa          	endbr64
  401034:	68 00 00 00 00       	push   $0x0
  401039:	e9 e2 ff ff ff       	jmp    401020 <_init+0x20>
  40103e:	66 90                	xchg   %ax,%ax
  401040:	f3 0f 1e fa          	endbr64
  401044:	68 01 00 00 00       	push   $0x1
  401049:	e9 d2 ff ff ff       	jmp    401020 <_init+0x20>
  40104e:	66 90                	xchg   %ax,%ax

Disassembly of section .plt.sec:

0000000000401050 <__stack_chk_fail@plt>:
  401050:	f3 0f 1e fa          	endbr64
  401054:	ff 25 a6 2f 00 00    	jmp    *0x2fa6(%rip)        # 404000 <__stack_chk_fail@GLIBC_2.4>
  40105a:	66 0f 1f 44 00 00    	nopw   0x0(%rax,%rax,1)

0000000000401060 <printf@plt>:
  401060:	f3 0f 1e fa          	endbr64
  401064:	ff 25 9e 2f 00 00    	jmp    *0x2f9e(%rip)        # 404008 <printf@GLIBC_2.2.5>
  40106a:	66 0f 1f 44 00 00    	nopw   0x0(%rax,%rax,1)

Disassembly of section .text:

0000000000401070 <_start>:
  401070:	f3 0f 1e fa          	endbr64
  401074:	31 ed                	xor    %ebp,%ebp
  401076:	49 89 d1             	mov    %rdx,%r9
  401079:	5e                   	pop    %rsi
  40107a:	48 89 e2             	mov    %rsp,%rdx
  40107d:	48 83 e4 f0          	and    $0xfffffffffffffff0,%rsp
  401081:	50                   	push   %rax
  401082:	54                   	push   %rsp
  401083:	45 31 c0             	xor    %r8d,%r8d
  401086:	31 c9                	xor    %ecx,%ecx
  401088:	48 c7 c7 56 11 40 00 	mov    $0x401156,%rdi
  40108f:	ff 15 43 2f 00 00    	call   *0x2f43(%rip)        # 403fd8 <__libc_start_main@GLIBC_2.34>
  401095:	f4                   	hlt
  401096:	66 2e 0f 1f 84 00 00 	cs nopw 0x0(%rax,%rax,1)
  40109d:	00 00 00 

00000000004010a0 <_dl_relocate_static_pie>:
  4010a0:	f3 0f 1e fa          	endbr64
  4010a4:	c3                   	ret
  4010a5:	66 2e 0f 1f 84 00 00 	cs nopw 0x0(%rax,%rax,1)
  4010ac:	00 00 00 
  4010af:	90                   	nop

00000000004010b0 <deregister_tm_clones>:
  4010b0:	b8 d0 40 40 00       	mov    $0x4040d0,%eax
  4010b5:	48 3d d0 40 40 00    	cmp    $0x4040d0,%rax
  4010bb:	74 13                	je     4010d0 <deregister_tm_clones+0x20>
  4010bd:	b8 00 00 00 00       	mov    $0x0,%eax
  4010c2:	48 85 c0             	test   %rax,%rax
  4010c5:	74 09                	je     4010d0 <deregister_tm_clones+0x20>
  4010c7:	bf d0 40 40 00       	mov    $0x4040d0,%edi
  4010cc:	ff e0                	jmp    *%rax
  4010ce:	66 90                	xchg   %ax,%ax
  4010d0:	c3                   	ret
  4010d1:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
  4010d8:	00 00 00 00 
  4010dc:	0f 1f 40 00          	nopl   0x0(%rax)

00000000004010e0 <register_tm_clones>:
  4010e0:	be d0 40 40 00       	mov    $0x4040d0,%esi
  4010e5:	48 81 ee d0 40 40 00 	sub    $0x4040d0,%rsi
  4010ec:	48 89 f0             	mov    %rsi,%rax
  4010ef:	48 c1 ee 3f          	shr    $0x3f,%rsi
  4010f3:	48 c1 f8 03          	sar    $0x3,%rax
  4010f7:	48 01 c6             	add    %rax,%rsi
  4010fa:	48 d1 fe             	sar    $1,%rsi
  4010fd:	74 11                	je     401110 <register_tm_clones+0x30>
  4010ff:	b8 00 00 00 00       	mov    $0x0,%eax
  401104:	48 85 c0             	test   %rax,%rax
  401107:	74 07                	je     401110 <register_tm_clones+0x30>
  401109:	bf d0 40 40 00       	mov    $0x4040d0,%edi
  40110e:	ff e0                	jmp    *%rax
  401110:	c3                   	ret
  401111:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
  401118:	00 00 00 00 
  40111c:	0f 1f 40 00          	nopl   0x0(%rax)

0000000000401120 <__do_global_dtors_aux>:
  401120:	f3 0f 1e fa          	endbr64
  401124:	80 3d a5 2f 00 00 00 	cmpb   $0x0,0x2fa5(%rip)        # 4040d0 <__TMC_END__>
  40112b:	75 13                	jne    401140 <__do_global_dtors_aux+0x20>
  40112d:	55                   	push   %rbp
  40112e:	48 89 e5             	mov    %rsp,%rbp
  401131:	e8 7a ff ff ff       	call   4010b0 <deregister_tm_clones>
  401136:	c6 05 93 2f 00 00 01 	movb   $0x1,0x2f93(%rip)        # 4040d0 <__TMC_END__>
  40113d:	5d                   	pop    %rbp
  40113e:	c3                   	ret
  40113f:	90                   	nop
  401140:	c3                   	ret
  401141:	66 66 2e 0f 1f 84 00 	data16 cs nopw 0x0(%rax,%rax,1)
  401148:	00 00 00 00 
  40114c:	0f 1f 40 00          	nopl   0x0(%rax)

0000000000401150 <frame_dummy>:
  401150:	f3 0f 1e fa          	endbr64
  401154:	eb 8a                	jmp    4010e0 <register_tm_clones>

0000000000401156 <main>:
char cstr[100]="学号-姓名"; // replace with your school id  and chinese  name
char *pstr= "学号-姓名";// replace with your school id  and  chinese name
int x=-2024118899;//use your school id number学号. If there is alphebat, replace it with 9
long x2= -2025118899; //use your resident id card number 身份证号

int main(int argc,char* argv[]){
  401156:	f3 0f 1e fa          	endbr64
  40115a:	55                   	push   %rbp
  40115b:	48 89 e5             	mov    %rsp,%rbp
  40115e:	48 83 ec 30          	sub    $0x30,%rsp
  401162:	89 7d dc             	mov    %edi,-0x24(%rbp)
  401165:	48 89 75 d0          	mov    %rsi,-0x30(%rbp)
  401169:	64 48 8b 04 25 28 00 	mov    %fs:0x28,%rax
  401170:	00 00 
  401172:	48 89 45 f8          	mov    %rax,-0x8(%rbp)
  401176:	31 c0                	xor    %eax,%eax
	float y = -2024118899;//use your school id number学号. If there is alphebat, replace it with 9
  401178:	f3 0f 10 05 40 0f 00 	movss  0xf40(%rip),%xmm0        # 4020c0 <_IO_stdin_used+0xc0>
  40117f:	00 
  401180:	f3 0f 11 45 e8       	movss  %xmm0,-0x18(%rbp)
	double y2=340303200410228899;//use your resident id card number 身份证号
  401185:	f2 0f 10 05 3b 0f 00 	movsd  0xf3b(%rip),%xmm0        # 4020c8 <_IO_stdin_used+0xc8>
  40118c:	00 
  40118d:	f2 0f 11 45 f0       	movsd  %xmm0,-0x10(%rbp)
	static char z[]="2024111997-徐康睿";// replace with your ID and chinese name
	printf("&x =%p, x =%d\n",&x,x);
  401192:	8b 05 0c 2f 00 00    	mov    0x2f0c(%rip),%eax        # 4040a4 <x>
  401198:	89 c2                	mov    %eax,%edx
  40119a:	48 8d 05 03 2f 00 00 	lea    0x2f03(%rip),%rax        # 4040a4 <x>
  4011a1:	48 89 c6             	mov    %rax,%rsi
  4011a4:	48 8d 05 6b 0e 00 00 	lea    0xe6b(%rip),%rax        # 402016 <_IO_stdin_used+0x16>
  4011ab:	48 89 c7             	mov    %rax,%rdi
  4011ae:	b8 00 00 00 00       	mov    $0x0,%eax
  4011b3:	e8 a8 fe ff ff       	call   401060 <printf@plt>
	printf("&x2=%p, x2=%ld\n",&x2,x2);
  4011b8:	48 8b 05 e9 2e 00 00 	mov    0x2ee9(%rip),%rax        # 4040a8 <x2>
  4011bf:	48 89 c2             	mov    %rax,%rdx
  4011c2:	48 8d 05 df 2e 00 00 	lea    0x2edf(%rip),%rax        # 4040a8 <x2>
  4011c9:	48 89 c6             	mov    %rax,%rsi
  4011cc:	48 8d 05 52 0e 00 00 	lea    0xe52(%rip),%rax        # 402025 <_IO_stdin_used+0x25>
  4011d3:	48 89 c7             	mov    %rax,%rdi
  4011d6:	b8 00 00 00 00       	mov    $0x0,%eax
  4011db:	e8 80 fe ff ff       	call   401060 <printf@plt>
	printf("&y =%p, y =%f\n",&y,y);
  4011e0:	f3 0f 10 45 e8       	movss  -0x18(%rbp),%xmm0
  4011e5:	66 0f ef c9          	pxor   %xmm1,%xmm1
  4011e9:	f3 0f 5a c8          	cvtss2sd %xmm0,%xmm1
  4011ed:	66 48 0f 7e ca       	movq   %xmm1,%rdx
  4011f2:	48 8d 45 e8          	lea    -0x18(%rbp),%rax
  4011f6:	66 48 0f 6e c2       	movq   %rdx,%xmm0
  4011fb:	48 89 c6             	mov    %rax,%rsi
  4011fe:	48 8d 05 30 0e 00 00 	lea    0xe30(%rip),%rax        # 402035 <_IO_stdin_used+0x35>
  401205:	48 89 c7             	mov    %rax,%rdi
  401208:	b8 01 00 00 00       	mov    $0x1,%eax
  40120d:	e8 4e fe ff ff       	call   401060 <printf@plt>
	printf("&y2=%p, y2=%lf\n",&y2,y2);
  401212:	48 8b 55 f0          	mov    -0x10(%rbp),%rdx
  401216:	48 8d 45 f0          	lea    -0x10(%rbp),%rax
  40121a:	66 48 0f 6e c2       	movq   %rdx,%xmm0
  40121f:	48 89 c6             	mov    %rax,%rsi
  401222:	48 8d 05 1b 0e 00 00 	lea    0xe1b(%rip),%rax        # 402044 <_IO_stdin_used+0x44>
  401229:	48 89 c7             	mov    %rax,%rdi
  40122c:	b8 01 00 00 00       	mov    $0x1,%eax
  401231:	e8 2a fe ff ff       	call   401060 <printf@plt>
	printf("&z =%p, z =%s\n",&z,z);
  401236:	48 8d 05 73 2e 00 00 	lea    0x2e73(%rip),%rax        # 4040b0 <z.0>
  40123d:	48 89 c2             	mov    %rax,%rdx
  401240:	48 8d 05 69 2e 00 00 	lea    0x2e69(%rip),%rax        # 4040b0 <z.0>
  401247:	48 89 c6             	mov    %rax,%rsi
  40124a:	48 8d 05 03 0e 00 00 	lea    0xe03(%rip),%rax        # 402054 <_IO_stdin_used+0x54>
  401251:	48 89 c7             	mov    %rax,%rdi
  401254:	b8 00 00 00 00       	mov    $0x0,%eax
  401259:	e8 02 fe ff ff       	call   401060 <printf@plt>
	int i;
	
	//print cmd-line parameters input by user
	printf("argv[ ] addr:%p\n",argv);
  40125e:	48 8b 45 d0          	mov    -0x30(%rbp),%rax
  401262:	48 89 c6             	mov    %rax,%rsi
  401265:	48 8d 05 f7 0d 00 00 	lea    0xdf7(%rip),%rax        # 402063 <_IO_stdin_used+0x63>
  40126c:	48 89 c7             	mov    %rax,%rdi
  40126f:	b8 00 00 00 00       	mov    $0x0,%eax
  401274:	e8 e7 fd ff ff       	call   401060 <printf@plt>
	for(i=0;i<argc;i++)
  401279:	c7 45 ec 00 00 00 00 	movl   $0x0,-0x14(%rbp)
  401280:	eb 7b                	jmp    4012fd <main+0x1a7>
		printf("&argv[%d]=%p, argv[%d]=%p, *argv[%d]=\"%s\"\n",i,argv+i,i,argv[i],i,argv[i]);
  401282:	8b 45 ec             	mov    -0x14(%rbp),%eax
  401285:	48 98                	cltq
  401287:	48 8d 14 c5 00 00 00 	lea    0x0(,%rax,8),%rdx
  40128e:	00 
  40128f:	48 8b 45 d0          	mov    -0x30(%rbp),%rax
  401293:	48 01 d0             	add    %rdx,%rax
  401296:	48 8b 08             	mov    (%rax),%rcx
  401299:	8b 45 ec             	mov    -0x14(%rbp),%eax
  40129c:	48 98                	cltq
  40129e:	48 8d 14 c5 00 00 00 	lea    0x0(,%rax,8),%rdx
  4012a5:	00 
  4012a6:	48 8b 45 d0          	mov    -0x30(%rbp),%rax
  4012aa:	48 01 d0             	add    %rdx,%rax
  4012ad:	48 8b 38             	mov    (%rax),%rdi
  4012b0:	8b 45 ec             	mov    -0x14(%rbp),%eax
  4012b3:	48 98                	cltq
  4012b5:	48 8d 14 c5 00 00 00 	lea    0x0(,%rax,8),%rdx
  4012bc:	00 
  4012bd:	48 8b 45 d0          	mov    -0x30(%rbp),%rax
  4012c1:	48 8d 34 02          	lea    (%rdx,%rax,1),%rsi
  4012c5:	44 8b 45 ec          	mov    -0x14(%rbp),%r8d
  4012c9:	8b 55 ec             	mov    -0x14(%rbp),%edx
  4012cc:	8b 45 ec             	mov    -0x14(%rbp),%eax
  4012cf:	48 83 ec 08          	sub    $0x8,%rsp
  4012d3:	51                   	push   %rcx
  4012d4:	45 89 c1             	mov    %r8d,%r9d
  4012d7:	49 89 f8             	mov    %rdi,%r8
  4012da:	89 d1                	mov    %edx,%ecx
  4012dc:	48 89 f2             	mov    %rsi,%rdx
  4012df:	89 c6                	mov    %eax,%esi
  4012e1:	48 8d 05 90 0d 00 00 	lea    0xd90(%rip),%rax        # 402078 <_IO_stdin_used+0x78>
  4012e8:	48 89 c7             	mov    %rax,%rdi
  4012eb:	b8 00 00 00 00       	mov    $0x0,%eax
  4012f0:	e8 6b fd ff ff       	call   401060 <printf@plt>
  4012f5:	48 83 c4 10          	add    $0x10,%rsp
	for(i=0;i<argc;i++)
  4012f9:	83 45 ec 01          	addl   $0x1,-0x14(%rbp)
  4012fd:	8b 45 ec             	mov    -0x14(%rbp),%eax
  401300:	3b 45 dc             	cmp    -0x24(%rbp),%eax
  401303:	0f 8c 79 ff ff ff    	jl     401282 <main+0x12c>
	printf("&argv[%d]=%p, argv[%d]=%p\n",i,argv+i,i,argv[i]);
  401309:	8b 45 ec             	mov    -0x14(%rbp),%eax
  40130c:	48 98                	cltq
  40130e:	48 8d 14 c5 00 00 00 	lea    0x0(,%rax,8),%rdx
  401315:	00 
  401316:	48 8b 45 d0          	mov    -0x30(%rbp),%rax
  40131a:	48 01 d0             	add    %rdx,%rax
  40131d:	48 8b 08             	mov    (%rax),%rcx
  401320:	8b 45 ec             	mov    -0x14(%rbp),%eax
  401323:	48 98                	cltq
  401325:	48 8d 14 c5 00 00 00 	lea    0x0(,%rax,8),%rdx
  40132c:	00 
  40132d:	48 8b 45 d0          	mov    -0x30(%rbp),%rax
  401331:	48 8d 34 02          	lea    (%rdx,%rax,1),%rsi
  401335:	8b 55 ec             	mov    -0x14(%rbp),%edx
  401338:	8b 45 ec             	mov    -0x14(%rbp),%eax
  40133b:	49 89 c8             	mov    %rcx,%r8
  40133e:	89 d1                	mov    %edx,%ecx
  401340:	48 89 f2             	mov    %rsi,%rdx
  401343:	89 c6                	mov    %eax,%esi
  401345:	48 8d 05 57 0d 00 00 	lea    0xd57(%rip),%rax        # 4020a3 <_IO_stdin_used+0xa3>
  40134c:	48 89 c7             	mov    %rax,%rdi
  40134f:	b8 00 00 00 00       	mov    $0x0,%eax
  401354:	e8 07 fd ff ff       	call   401060 <printf@plt>

	//As the Lab PPT said, do something to try 
	//...
	return 0;
  401359:	b8 00 00 00 00       	mov    $0x0,%eax
}
  40135e:	48 8b 55 f8          	mov    -0x8(%rbp),%rdx
  401362:	64 48 2b 14 25 28 00 	sub    %fs:0x28,%rdx
  401369:	00 00 
  40136b:	74 05                	je     401372 <main+0x21c>
  40136d:	e8 de fc ff ff       	call   401050 <__stack_chk_fail@plt>
  401372:	c9                   	leave
  401373:	c3                   	ret

Disassembly of section .fini:

0000000000401374 <_fini>:
  401374:	f3 0f 1e fa          	endbr64
  401378:	48 83 ec 08          	sub    $0x8,%rsp
  40137c:	48 83 c4 08          	add    $0x8,%rsp
  401380:	c3                   	ret
