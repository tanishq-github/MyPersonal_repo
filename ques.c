#include "stdio.h"
#include "stdlib.h"
#include "string.h"
int array[10]={3,2,4,4,1,2,4,7,7,10};// 2 3 4 5 6 7 8
int array1[10]; // 3 2 4 4 1 2 4 7 7 10
                // 3 2 4 4 1 4
              
                int found=0;
int main() {
   
   
    for(int i=0;i<1;i++) // ONLY FOR 1ST NUMBER
    {   
        if(i==0){
          array1[i]=array[i];
        }
        
         for(int j=i+1;j<10-found;j++)
         {
             if(array1[i]==array[j])
             {
                 found++;
                  for(int k=j+1;k<10;k++){
                   array1[j]=array1[k];
             }
              
              continue;
                 
             }
             else
             {
                 array1[j]=array[j];
             }
         }
        }


      for(int i=1;i<10-found;i++){ //For rest of the numbers
       for(int j=i+1;j<10-found;j++)
        {
          
         if(array1[i]==array1[j])
           {
             int x=j;
             for(int k=j+1;k<10-found;k++){
                array1[x++]=array1[k];
             }
              found++;
              j=j-1;
              
          }
          else
          {
              
              continue;
          }
                
            
        }
    
      }
    
    for(int i=0;i<10-found;i++)
    {
        printf("%d ",array1[i]);
    }
     printf("%d ",found);
    return 0;
}