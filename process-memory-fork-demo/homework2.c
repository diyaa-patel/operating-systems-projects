#include <stdio.h>       
#include <unistd.h>     
#include <sys/types.h>  
#include <sys/wait.h> 
#include <stdlib.h> 
  
int global = 5;  
void foo();  
  
int main() {  
  
 int id = -2; printf("main(): global = %d\n" , global) ;  
 foo();  
 foo();  
  
 id = fork();  
 if (id != 0)  
{  
 global++;  
 wait(NULL);  
 }  
  
 global++; printf( "main(): global = %d\n" , global) ; 
 
 exit(EXIT_SUCCESS);
}  
  
void foo() {  
  
 static int staticInt = 3; int localInt = 1;  
printf("foo(): staticInt = %d \n" , staticInt) ;  
printf("foo(): localInt = %d \n" , localInt) ;  
staticInt++;  
 localInt++;  
  
}  
