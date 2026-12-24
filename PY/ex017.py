list_test:list = [1,2,1,2,1,2,1,2,1,2]
value = 2
print (list_test)
while value in list_test :
    list_test.remove(value)
print (list_test)
print ("\n")

list_test1:list = [1,2,1,2,1,2,1,2,1,2]
for value in list_test1:
    list_test1.remove(value)
# for 구문에서 value는 로컬 속성이라, index에 대해서 value값은 +1 , 여기서 list_test1의 인덱스가 줄어듬에 따라서 [0],[1],[2]값들이 빠지게 되면서 값 2만 남게됨.
print (list_test1)