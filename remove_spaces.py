word="   You cant do  nothing to     me, I will   make u straight      !"
word_n=""
count=0
start=True
print(word)
def remove_extraspaces(words):
    global word_n
    global count
    global start
    for i,char in enumerate(words): 
        
        if char == " " and start:
          count+=1
          start=False
          
        if char == " " and not start:
          count+=1
          if count <= 1:  
           word_n+=char
           

        if char != " ":
           word_n+=char
           count=0
          

remove_extraspaces(word)
print(word_n)