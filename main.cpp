// Write a Program to Check Whether a Character is a Vowel or Consonant
#include<iostream>
#include<cstring>
using namespace std;
int counter=0;
int main(){
   char vowels[10]={'a','e','i','o','u','A','E','I','O','U'};
   char str[100];
   cin.getline(str, 110);
   for(int i=0;i<strlen(str);i++){
    static int j=0; 
    cout<<i<<","<<j<<endl;
    if(str[i]==vowels[j]){
       cout<<"The character is a vowel :"<<vowels[j]<<endl;
       cout<<vowels[j]<<endl;
       ++counter;
       j=0;
      
       
       continue;
     } 
     else{
       
       j++;
       i=i-1;
       cout<<"Loop is still running...... and the character is a consonant :"<<str[i]<<endl;
     }
   
      if(j==strlen(vowels)){
        j=0;
        i++;   
      }
      
   
     
    
   } 
   
    cout<<"Total number of vowels in the string are :"<<counter<<endl;
    return 0;
}