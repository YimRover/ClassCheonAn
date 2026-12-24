spells = input ("문자를 입력해주세요 : ")
print (spells)
len_spells = len(spells)

for number in range(-1, -(len_spells) -1 , -1) :
    print (spells[number], end=" ")

print ("\n")

# string:str = input("문자열 입력 :")
# for _str in string:
#     print (_str, end=" ")

# print ("\n")
# for number in range(-1, -6, -1):
#     print (string[number], end = " ")

for renumber in reversed(spells):
    print (renumber, end=" ")