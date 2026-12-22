list_a = [1,2,3]
list_b = [4,5,6]
list_c = [0,0,0]
list_d = []

# for _ in list_c:
#     list_a[0] + list_b[0]
#     list_a[1] + list_b[1]
#     list_a[2] + list_b[2]
    
# print (list_c)

for i in range(len(list_a)):
    list_c[i] = (list_a[i] + list_b[i])
    list_d.append(list_a[i] + list_b[i])
    
print (list_c)
print (list_d)