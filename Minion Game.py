# Question link : https://www.hackerrank.com/challenges/the-minion-game/problem


print("                        HACKER RANK CODE  :")
print("\n=====================X X X X X X X X X X X X X X X X X X========================")

vowels="aeiouAEIOU"
indices=[]
str="BANANA"



def find_vowels(word):
   indexes = [i for i, char in enumerate(word) if char in vowels]
   return indexes



def print_substrings_1(word):
    global indices
    if indices == []:
       print("no vowels found")
       return 0
    i=indices[0]
    substring=""
    score_1=0
    j=0
    k=0
    l=i
    all_substr=[]
    while i<len(word):
         
          
         if i != len(word)-1:
           substring=substring+word[l:len(word)-j]
           print(substring)
           score_1=score_1+1
           all_substr.append(substring)
           substring=""
           j=j+1
           i=i+1
           print(l)
           print(k)
         if i == len(word)-1:
            substring=substring+word[l:l+1]
            print(substring)
            all_substr.append(substring)
            print(all_substr)
            
            score_1=score_1+1
            k=k+1
            print(l)
            print(k)
            print(score_1)
            if k > len(indices)-1:
             print("returning")
             return
            i=indices[k]
            print(i)
            
            l=i
            substring=""
            j=0
           
            
            
          
def print_substrings_2(word):
    global indices
    
    if indices == []:
       print("no vowels found")
       
       i=0
       substring=""
       score_1=0
       j=0
       k=0
       l=i
       all_substr=[]
       while i<len(word):
         
          
         if i != len(word)-1:
          substring=substring+word[l:len(word)-j]
          print(substring)
          score_1=score_1+1
          all_substr.append(substring)
          substring=""
          j=j+1
          i=i+1
          print(l)
          print(k)
         if i == len(word)-1:
            substring=substring+word[l:l+1]
            print(substring)
            all_substr.append(substring)
            print(all_substr)
            
            score_1=score_1+1
            k=k+1
            print(l)
            
            if k > len(word)-1:
             print("returning")
             return
            print(k)
            i=k
            print(i)
            print(score_1)
            
            l=i
            substring=""
            j=0
    if indices != []:
       print("vowels found")
       
       i=0
       substring=""
       score_1=0
       j=0
       k=0
       l=i
       all_substr=[]
       while i<len(word):
         
          
         if i != len(word)-1:
          substring=substring+word[l:len(word)-j]
          print(substring)
          score_1=score_1+1
          all_substr.append(substring)
          substring=""
          j=j+1
          i=i+1
          print(l)
          print(k)
         if i == len(word)-1:
            substring=substring+word[l:l+1]
            print(substring)
            all_substr.append(substring)
            print(all_substr)
            
            score_1=score_1+1
            k=k+1
            print(l)
            
            if k > len(word)-1:
             print("returning")
             return
            print(k)
            i=k
            print(i)
            print(score_1)
            
            l=i
            substring=""
            j=0         
                         


indices=find_vowels(str)
print(indices)          

print_substrings_1(str)             
str="SDSDSDRTRR"
indices=find_vowels(str)
print(indices)
print_substrings_2(str)  