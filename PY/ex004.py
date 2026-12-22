list1:list = [" Hello ", 1, 2.0, False]
print (list1)
value1 = list1[0]
value2 = list1[1]
print (value1)
print (value2 + 3)
print (value1 * 3)
list1.append ("tiger")
print (list1)
for _ in range (len(list1)):
    print (list1[-1])
    print (list1.pop())

print (list1)
list2:list = [i + 1 for i in range(45)]

for _ in range(6):
    print (list2[-1])
    list2.pop()