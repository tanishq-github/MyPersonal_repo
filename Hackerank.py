
string="IIAMTAAAANISHQGODOOOFTEA"
k=3
temp_str=[]
strf=[]

def merge_the_tools(string, k):
    # your code goes here
    for i in range(0,len(string),3):
        str=string[i:i+k]
        
        #print(i)
        for a,char in enumerate(str):
            if char in temp_str:
               pass 

            else:
                temp_str.append(char)
                
        strf.append(''.join(temp_str))
        temp_str.clear()   
       
        
    print(strf)                
 
if __name__ == '__main__':
    
    merge_the_tools(string, k)