#include "stdio.h"
#include "stdlib.h"
#include "string.h"
// C program to remove 0s from odd positions. 

char str[30]="he000000ll00o0001230@000!!";
//EXTRACT '110' and write rest of chars.

int arr[20]={1,1,1,0,0,0,1,1,1,0,0,0,1,1,1,0,0,0,1,1}; 
        //   1,0,0,1,1,1,0,0,0,1,1,1,0,0,0,1,1,0,0,0

// Shortest path in a 2D array using to maximum value.        
int T_arr[10][10] = {
    {83, 86, 77, 15, 93, 35, 86, 92, 49, 21},
    {62, 27, 90, 59, 63, 26, 40, 26, 72, 36},
    {11, 68, 67, 29, 82, 30, 62, 23, 67, 35},
    {29,  2, 22, 58, 69, 67, 93, 56, 11, 42},
    {29, 73, 21, 19, 84, 37, 98, 24, 15, 70},
    {13, 26, 91, 80, 56, 73, 62, 70, 96, 81},
    { 5, 25, 84, 27, 36,  5, 46, 29, 13, 57},
    {24, 95, 82, 45, 14, 67, 34, 64, 43, 50},
    {87,  8, 76, 78, 88, 84,  3, 51, 54, 99},
    {32, 60, 76, 68, 39, 12, 26, 86, 94, 39}
};
        
int main(){
    for(int i=0;i<strlen(str);i++){
          
       if(str[i]=='0' && i%2!=0){
           str[i]=' ';      }
           
    else{
        continue;
      }
  }
   printf("String is:");
    for(int i=0;i<strlen(str);i++){
                 
            printf("%c",str[i]);
    }
   
    for(int i=0;i<20;i++){
        
    if( arr[i]==1 && arr[i+1]==1 && arr[i+2]==0){
           
        for(int j=i;j<20;j++){
                if(j+3==19){
                    arr[j]=arr[j+3];
                    arr[j+1]=0;
                    arr[j+2]=0;
                    arr[j+3]=0;
                    break;
                }
                else{
                 arr[j]=arr[j+3];
                }
            }
       }
    }
    printf("\n");
    printf("Binary array is:");
      for(int i=0;i<20;i++){
        printf("%d",arr[i]);
    }
    int max=T_arr[0][0];
    int cord1=0;
    int cord2=0;
  for(int i=0;i<10;i++){
      for(int j=0;j<10;j++){

          if(max >= T_arr[i][j]){
             max=max;
          }
         else if(max < T_arr[i][j]){
             max=T_arr[i][j];
             cord1=i;
             cord2=j;
         }
      }
    }
      printf("\n");
      printf("Max value in 2D array: %d",max);
      printf("\nCoordinates of max value: (%d, %d)", cord1, cord2);
    return 0;
 }  
