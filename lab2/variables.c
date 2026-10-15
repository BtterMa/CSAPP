//gcc -g -no-pie variables.c -o var
//objdump -DxsS var > var.d
//check the content of var.d
//objdump option: s, --full-contents;-S, --source;-D, --disassemble-all; -x, --all-headers
//run the prog:./var 1 a 2 b  3cd  4bd 567
#include<stdio.h>

char cstr[100]="学号-姓名"; // replace with your school id  and chinese  name
char *pstr= "学号-姓名";// replace with your school id  and  chinese name
int x=-2024111997;//use your school id number学号. If there is alphebat, replace it with 9
long x2= -2025118899; //use your resident id card number 身份证号

int main(int argc,char* argv[]){
	float y = -2024111997;//use your school id number学号. If there is alphebat, replace it with 9
	double y2=131102200603071014;//use your resident id card number 身份证号
	static char z[]="2024111997-徐康睿";// replace with your ID and chinese name
	printf("&x =%p, x =%d\n",&x,x);
	printf("&x2=%p, x2=%ld\n",&x2,x2);
	printf("&y =%p, y =%f\n",&y,y);
	printf("&y2=%p, y2=%lf\n",&y2,y2);
	printf("&z =%p, z =%s\n",&z,z);
	int i;
	
	//print cmd-line parameters input by user
	printf("argv[ ] addr:%p\n",argv);
	for(i=0;i<argc;i++)
		printf("&argv[%d]=%p, argv[%d]=%p, *argv[%d]=\"%s\"\n",i,argv+i,i,argv[i],i,argv[i]);
	printf("&argv[%d]=%p, argv[%d]=%p\n",i,argv+i,i,argv[i]);

	//As the Lab PPT said, do something to try 
	//...
	return 0;
}
//gcc -g -no-pie variables.c -o var
// gdb ./var
// b main
// r
// p &y
// x/4xb &y
// p y
// info reg rdi
// # 或
// p $rdi
// tui disable
// disass /mr main
// p z+11
// x/3tb z+11

//tui enable/disable
//layout src     # 只看源码（上课常用）
// layout asm     # 只看汇编
// layout split    # 源码 + 汇编 分屏

//set args 1 a 2 b 3cd 4bd 567